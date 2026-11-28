/**
 * @file gpib_rs232_ui.c
 * @brief Tektronix 11801 Executive Processor — GPIB (IEEE-488) & RS-232
 *        Command/Query Parser, ID Formatter, Event Queue & Storage Serialization
 *        (ROM 0x9B1A0..0xAF030, U240/U230 & U210/U220).
 *
 * Reconstructed from Ghidra headless decompilation of exp_bank0_80286.bin.
 *
 * Architecture & VRTX Tasks:
 *  - VRTX Task T14 (entry 9B20:0044): RS-232 interactive echo / verbose handler
 *    ("rs232 echo:on", "rs232 verbose:on" @ 0x9B886..0x9B8A8)
 *  - VRTX Task T12 (entry 9B8B:0044): GPIB / RS-232 remote command executive
 *  - Keyword Dictionary & A..Z Bucket Index (9BC4:07AB, 9BC4:08A8)
 *  - Event Reporting & Queueing (9E1C:0000, "<<EVENT %d>", "EVENT ")
 *  - RS-232 RX Framing/Parity/Overrun & Line Editor (A7C1:0892)
 *  - Instrument Identification Formatter (A86B:0000):
 *      "TEK/11801,V81.1,TBC/...,DSY/...,EXP/...,ACQM..."
 *  - Front Panel Setting (FPS) & Waveform Storage (STO) Serializer (AB0B:0170)
 *  - Measurement & Channel Parameter Query Formatters (AD2E:00D3, AE0E:09B8)
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common-ROM Database & Transport Helpers
 * ============================================================================ */
extern void     vrtx_free_mem(void *ptr);                                /* F000:0EDA */
extern int16_t  sys_db_get(uint16_t cls, uint16_t item, int16_t idx,
                           void *out_val);                               /* E000:EB50 */
extern void     gpib_format_id_fields(char **out_cursor);                /* E000:C4AB */
extern uint16_t gpib_tx_string(const char *str);                         /* E000:C400 */
extern int16_t  gpib_alloc_tx_buf(uint16_t len, void **out_buf);         /* E000:C390 */
extern void     gpib_append_tx_buf(void *ctx);                           /* E000:C3E0 */
extern void     gpib_format_storage_label(char *dst);                    /* E000:5D91 */
extern void     event_queue_push(const void *ev);                        /* E000:2DA0 */
extern void     event_queue_notify_srq(void);                            /* E000:2A5A */
extern int16_t  event_format_message(const void *ev);                    /* E000:6163 */
extern void     gpib_sprintf(char *dst, const char *fmt, ...);           /* F000:8BE0 */
extern int16_t  gpib_strlen(const char *s);                              /* F000:9996 */
extern void     gpib_strcpy(char *dst, const char *src);                 /* F000:9971 */
extern void     rs232_echo_char(int16_t ch);                             /* A7C1:03C3 */
extern void     rs232_flush_line(void);                                  /* A7C1:0794 */
extern void     rs232_dispatch_line(void *parser_ctx);                   /* A78E:0000 */
extern void     gpib_post_event_code(void *parser_ctx, uint16_t code);   /* 9E1C:02B2 */

/* ============================================================================
 * 1. Embedded GPIB / RS-232 Format Strings (ROM 0xA9358..0xABC35)
 * ============================================================================ */
const char g_gpib_id_prefix[]    = "TEK/11801";                  /* 0xA9358 */
const char g_gpib_id_fw_ver[]    = ",V81.1,TBC/";                /* 0xA9362 */
const char g_gpib_id_dsy_tag[]   = ",DSY/";                      /* 0xA936E */
const char g_gpib_id_exp_tag[]   = ",EXP/";                      /* 0xA9374 */
const char g_gpib_id_acqm_tag[]  = ",ACQM";                      /* 0xA937A */
const char g_gpib_fps_fmt[]      = "FPS%d:%d,%d";                /* 0xAB748 */
const char g_gpib_sto_fmt[]      = "STO%d";                      /* 0xAB75B */
const char g_gpib_bad_enum_str[] = "IMPROPER_INTERNAL_ENUMERATION"; /* 0xABC18 */

/* ============================================================================
 * Data Structures
 * ============================================================================ */

/** A..Z Bucket Range into Sorted GPIB Keyword Dictionary */
typedef struct {
    int16_t start_idx;      /* First keyword index starting with letter ('A'+i) */
    int16_t end_idx;        /* Last keyword index starting with letter ('A'+i) */
} gpib_alpha_bucket_t;

/** GPIB / RS-232 Command Parser Context */
typedef struct {
    int16_t  interface_id;      /* +0x00: 0 = GPIB, 1 = RS-232 */
    uint16_t reserved_02;       /* +0x02 */
    uint16_t state;             /* +0x04: 0x0A = EOL, 0x0B = EOI/CR complete */
    uint16_t reserved_06[2];    /* +0x06..0x09 */
    int16_t  suppress_sys_ev;   /* +0x0A: suppress 500..599 events if nonzero */
    uint16_t reserved_0C[5];    /* +0x0C..0x15 */
    int16_t  rx_pushback_idx;   /* +0x16: pushback buffer cursor */
    uint16_t rx_pushback[286];  /* +0x18..0x253 */
    uint16_t token_len;         /* +0x254: current keyword token length */
    char     token_buf[64];     /* +0x256: current keyword token string */
} gpib_parser_ctx_t;

/** GPIB Response Formatter Context (used by AB0B:0170) */
typedef struct {
    uint16_t reserved_00[3];    /* +0x00..0x05 */
    int16_t  is_direct_tx;      /* +0x06: 1 = transmit immediately via E000:C400 */
    uint16_t reserved_08[7];    /* +0x08..0x15 */
    char    *tail_ptr;          /* +0x16: pointer to closing quote position */
} gpib_resp_ctx_t;

/** RS-232 RX Word Error Bits (upper byte of 16-bit FIFO entry) */
#define RS232_RX_ERR_PARITY     0x0100U
#define RS232_RX_ERR_OVERRUN    0x0200U
#define RS232_RX_ERR_FRAMING    0x0400U
#define RS232_RX_ERR_BREAK      0x0800U

/** Tektronix 11801 Event Codes */
#define TEK_EV_RS232_OVERRUN    0x028DU /* 653: RS-232 receiver overrun */
#define TEK_EV_RS232_BREAK      0x028EU /* 654: RS-232 break / framing error */

/* Module Globals */
static gpib_alpha_bucket_t g_gpib_alpha_idx[26]; /* 9000:0B6E */
static int16_t  g_rs232_7bit_mode;               /* A000:0986 */
static int16_t  g_rs232_pushback_mode;           /* A000:0982 */
static int16_t  g_rs232_suppress_dispatch;       /* A000:099A */
static uint16_t g_rs232_col_pos;                 /* A000:097A */
static uint16_t g_rs232_line_len;                /* A000:0976 */
static int16_t  g_gpib_event_mask;               /* 9000:02E6 */
static void    *g_gpib_event_hook;               /* 9000:02E2 */
static int16_t  g_chan_query_mode;               /* A000:0BC0 */

/* ============================================================================
 * 2. Command Dictionary Indexing & Lookup (9BC4)
 * ============================================================================ */

/**
 * @brief Free both dynamic buffers attached to a parsed GPIB command node.
 * @address 9BC4:0420 (phys 0x9C060, 1 caller)
 */
void gpib_free_cmd_pair(void **pair)
{
    if (pair[0] != NULL) {
        vrtx_free_mem(pair[0]);
    }
    if (pair[1] != NULL) {
        vrtx_free_mem(pair[1]);
    }
}

/**
 * @brief Build A..Z bucket index over the sorted GPIB/RS-232 keyword table.
 * @address 9BC4:07AB (phys 0x9C3EB, 2 callers)
 *
 * Scans the sorted keyword dictionary once at initialization so command
 * lookup (9BC4:08A8) only searches entries sharing the same initial letter.
 */
void gpib_build_alpha_index(const char * const *keywords, int16_t kw_count)
{
    int16_t cur = 0;

    for (int16_t letter = 0; letter < 26; letter++) {
        char ch = (char)('A' + letter);
        if (cur < kw_count && keywords[cur][0] == ch) {
            int16_t start = cur;
            while (cur + 1 < kw_count && keywords[cur + 1][0] == ch) {
                cur++;
            }
            g_gpib_alpha_idx[letter].start_idx = start;
            g_gpib_alpha_idx[letter].end_idx   = cur;
            cur++;
        } else {
            g_gpib_alpha_idx[letter].start_idx = -1;
            g_gpib_alpha_idx[letter].end_idx   = -1;
        }
    }
}

/**
 * @brief Normalize incoming command token to uppercase and locate its A..Z bucket.
 * @address 9BC4:08A8 (phys 0x9C4E8, 1 caller)
 */
void gpib_uppercase_token(gpib_parser_ctx_t *ctx)
{
    for (uint16_t i = 0; i < ctx->token_len; i++) {
        char c = ctx->token_buf[i];
        if (c >= 'a' && c <= 'z') {
            ctx->token_buf[i] = (char)(c - 0x20);
        }
    }
}

/* ============================================================================
 * 3. Event Queue & Error Reporting (9E1C)
 * ============================================================================ */

/**
 * @brief Route a Tektronix 11801 event code to the GPIB/RS-232 event queue.
 * @address 9E1C:0000 (phys 0x9E1C0, 6 callers)
 *
 * Event code classes:
 *  - 100..299: Command / syntax / execution errors
 *  - 500..599: System / internal status events (suppressed on RS-232 if flagged)
 *  - Other:    Triggers SRQ notification (E000:2A5A) before queueing
 */
void gpib_report_event(gpib_parser_ctx_t *ctx, const int16_t *event_rec)
{
    int16_t code = *event_rec;
    bool is_sys_event = (code >= 500 && code <= 599);

    if ((code >= 100 && code <= 299) || is_sys_event) {
        if (ctx->interface_id != 1) {
            /* GPIB interface: push directly to event queue */
            event_queue_push(event_rec);
            return;
        }
        /* RS-232 interface: format verbose message if not suppressed */
        if ((!is_sys_event || ctx->suppress_sys_ev == 0) &&
            g_gpib_event_hook == NULL && g_gpib_event_mask != 1) {
            event_format_message(event_rec);
        }
    } else {
        event_queue_notify_srq();
        event_queue_push(event_rec);
        if (ctx->interface_id != 0 && g_gpib_event_hook == NULL &&
            g_gpib_event_mask == 0) {
            event_format_message(event_rec);
        }
    }
}

/* ============================================================================
 * 4. RS-232 RX Character / Error Processor (A7C1:0892)
 * ============================================================================ */

/**
 * @brief Process a 16-bit RS-232 receiver word (status flags in high byte, char in low).
 * @address A7C1:0892 (phys 0xA84A2, 4 callers)
 *
 * Checks hardware error bits (parity/framing/overrun/break), posts Tektronix
 * event codes 653/654, applies 7-bit masking if configured, and either pushes
 * the character back or echoes CR (0x0D) and dispatches the completed command line.
 */
uint16_t rs232_process_rx_word(uint16_t rx_word, gpib_parser_ctx_t *ctx)
{
    if ((rx_word & (RS232_RX_ERR_PARITY | RS232_RX_ERR_FRAMING)) != 0) {
        gpib_post_event_code(ctx, 0);
    }
    if ((rx_word & RS232_RX_ERR_OVERRUN) != 0) {
        gpib_post_event_code(ctx, TEK_EV_RS232_OVERRUN);
    }
    if ((rx_word & RS232_RX_ERR_BREAK) != 0) {
        gpib_post_event_code(ctx, TEK_EV_RS232_BREAK);
    }

    uint16_t ch = (g_rs232_7bit_mode == 0) ? (rx_word & 0x00FFU) : (rx_word & 0x007FU);

    if (g_rs232_pushback_mode == 1) {
        ctx->rx_pushback_idx--;
        ctx->rx_pushback[ctx->rx_pushback_idx] = ch;
        return 0xFFFEU;
    }

    rs232_echo_char('\r');
    if (g_rs232_suppress_dispatch == 0) {
        ctx->state = 0x000BU;
        rs232_dispatch_line(ctx);
    }
    g_rs232_col_pos  = 0;
    g_rs232_line_len = 0;
    rs232_flush_line();
    return ch;
}

/* ============================================================================
 * 5. ID?, FPS/STO Storage & Channel Query Formatters (A86B, AB0B, AE0E)
 * ============================================================================ */

/**
 * @brief Format and transmit the GPIB `ID?` response ("TEK/11801,V81.1,...").
 * @address A86B:0000 (phys 0xA86B0, 1 caller)
 */
void gpib_send_id_query(void)
{
    char id_buf[40];
    char *cursor = id_buf;

    gpib_format_id_fields(&cursor);
    *cursor = '\0';
    gpib_tx_string(id_buf);
}

/**
 * @brief Format a quoted storage/FPS query response into the GPIB TX buffer.
 * @address AB0B:0170 (phys 0xAB220, 1 caller)
 *
 * Appends `,"<label>"` to the formatted prefix (e.g. `FPS1:0,1,"..."`).
 * @return 0 on success, 3 on TX buffer allocation failure, or direct TX status.
 */
uint16_t gpib_format_fps_storage(gpib_resp_ctx_t *ctx, const char *prefix_fmt,
                                 int16_t slot, int16_t arg1, int16_t arg2)
{
    char buf[128];
    void *tx_buf = NULL;

    gpib_sprintf(buf, prefix_fmt, slot, arg1, arg2);
    if (ctx->is_direct_tx == 1) {
        return gpib_tx_string(buf);
    }

    int16_t len = gpib_strlen(buf);
    buf[len]     = ',';
    buf[len + 1] = '"';
    gpib_format_storage_label(buf + len + 2);

    uint16_t total_len = (uint16_t)gpib_strlen(buf);
    if (gpib_alloc_tx_buf(total_len, &tx_buf) != 0) {
        return 3;
    }

    gpib_strcpy((char *)tx_buf, buf);
    gpib_append_tx_buf(ctx);
    if (ctx->tail_ptr != NULL) {
        *ctx->tail_ptr = '"';
    }
    return 0;
}

/**
 * @brief Query a waveform channel or mainframe slot attribute from the system DB.
 * @address AE0E:09B8 (phys 0xAEA98, 6 callers)
 *
 * In channel mode (g_chan_query_mode != 0), validates 1..8 and queries
 * DB class 1, item 0x13 with 0-based channel index. Otherwise queries
 * DB class 4, item 0x15.
 */
uint16_t gpib_query_channel_slot(int16_t chan_num)
{
    uint16_t val = 0;
    uint16_t db_class;
    uint16_t db_item;

    if (g_chan_query_mode == 0) {
        db_class = 4;
        db_item  = 0x0015U;
    } else {
        if (chan_num > 8) {
            return 0;
        }
        chan_num -= 1;
        db_class = 1;
        db_item  = 0x0013U;
    }

    sys_db_get(db_class, db_item, chan_num, &val);
    return val;
}
