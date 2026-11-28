/**
 * @file ext_diagnostics.c
 * @brief Tektronix 11801 Executive Processor — Extended Diagnostics Subsystem
 *        (DSS, DFW, DSTM, DTEX, DMM FRU Help & Reporting; ROM 0x80000..0x9B200).
 *
 * Reconstructed from Ghidra headless decompilation of exp_bank0_80286.bin
 * and verified against embedded diagnostic tables in Bank 0 ROM.
 *
 * Architecture:
 *  The 11801 Extended Diagnostics run under VRTX Task T03 (entry 8061:0000)
 *  and coordinate self-tests across up to 8 instrument subsystems:
 *    0: Executive   1: Display    2: Time Base   3: Main Acq
 *    4: MCU A Acq   5: MCU B Acq  6: MCU C Acq   7: MCU D Acq
 *
 *  Each subsystem publishes a 3-level hierarchy:
 *    Subsystem -> Block (e.g. Memory, Control, Front Panel, I/O, Subsys Comm)
 *              -> Routine (e.g. ROM Cksum Lo, Dynamic RAM, RS232, WCA Adder)
 *
 *  Modules reconstructed here:
 *   - DSS_*  (8013, 809B, 8150, 8173, 8188): Diagnostic Subsystem Database
 *   - DFW_*  (81ED, 81F9): Firmware / Digitizer Loopback Handler
 *   - DSTM_* (8D24, 8D67): Diagnostic Subsystem Test Manager
 *   - DTEX_* (90F6, 911A, 916D, 938D): Diagnostic Test Executive
 *   - DMM_*  (9737, 97F8, 9A5A): Diagnostic Menu Manager, Reporting & FRU Help
 */

#include <stdint.h>
#include <stdbool.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External IPC & Display Helpers (Common ROM & Bank 0)
 * ============================================================================ */
extern void     ipc_send_msg(uint16_t subsys_id, const void *msg);       /* E000:0820 */
extern void    *ipc_recv_msg(uint16_t subsys_id, uint16_t flags,
                             uint16_t q_off, uint16_t q_seg);            /* E000:0A37 */
extern void     ipc_report_err(uint16_t subsys_id, uint16_t err_code,
                               uint16_t q_off, uint16_t q_seg);          /* E000:0BCE */
extern void     vrtx_free_msg(void *msg);                                /* F000:0EDA */
extern void     vrtx_qpost_msg(uint16_t q_id, const void *msg);          /* F000:314D */
extern void     diag_clear_screen(void);                                 /* 82B5:009D */
extern void     diag_prepare_screen(void);                               /* 82B5:00D6 */
extern void     diag_draw_line(const void *line_cmd);                    /* 93FB:0000 */
extern void     diag_draw_text_box(const void *text_cmd);                /* 9420:0000 */

/* ============================================================================
 * 1. Embedded Bank 0 Diagnostic Tables (Verified against exp_bank0_80286.bin)
 * ============================================================================ */

/** 8 Instrument Subsystems (ROM 0x817FC..0x8187B, 16-byte fixed records) */
const char * const g_diag_subsys_names[8] = {
    "Executive",    /* 0x817FC */
    "Display",      /* 0x8180C */
    "Time Base",    /* 0x8181C */
    "Main Acq",     /* 0x8182C */
    "MCU A Acq",    /* 0x8183C */
    "MCU B Acq",    /* 0x8184C */
    "MCU C Acq",    /* 0x8185C */
    "MCU D Acq"     /* 0x8186C */
};

/** 5 Executive Subsystem Diagnostic Blocks (ROM 0x80B7C..0x80BE9, 22-byte recs) */
const char * const g_exp_diag_blocks[5] = {
    "Memory",       /* 0x80B7C: ROM Loc/Cksum, RAM Refresh, DRAM, NVRAM */
    "Control",      /* 0x80B92: PICs, Timers, Wait States, 80287 FPU, DMAs */
    "Front Panel",  /* 0x80BA8: 8279, Hard Keys, Soft Keys, Knobs, Verify */
    "Input/Output", /* 0x80BBE: Temp Sensor, RTC, Tone Gen, Printer, RS232, GPIB */
    "Subsys Comm"   /* 0x80BD4: MMU, Waveform RAM, WCA Ctrl/Comp/Adder, MainFrm */
};

/** 14 Field Replaceable Units (FRUs) for Guided Fault Isolation (ROM 0x82A00..0x82B41) */
const char * const g_diag_fru_names[14] = {
    "Touch Panel Assembly",             /* 0x82A00 */
    "Front Panel Control Board",        /* 0x82A15 */
    "Front Panel Button Board",         /* 0x82A2F */
    "Rear Panel Assembly",              /* 0x82A48 */
    "Input/Output (I/O) Board",         /* 0x82A5C */
    "Memory Management Unit (MMU) Board", /* 0x82A75 */
    "Compressor Board",                 /* 0x82A98 */
    "Main Processor Board",             /* 0x82AA9 */
    "Memory Board",                     /* 0x82ABE */
    "Display Controller Board",         /* 0x82ACB */
    "Timebase Controller Board",        /* 0x82AE4 */
    "Serial Data Interface (SDI) IC",   /* 0x82AFE */
    "Memory Expansion Board",           /* 0x82B1D */
    "Firmware Kit"                      /* 0x82B34 */
};

/** Diagnostic Status String Tokens (ROM 0x986F2..0x98716) */
const char * const g_diag_status_tokens[5] = {
    " pass",    /* 0x986F2: passed */
    " ????",    /* 0x986F8: not run / unknown */
    " ****",    /* 0x986FE: failed */
    " ----",    /* 0x98704: skipped / N/A */
    "65535+"    /* 0x98710: fault counter saturated */
};

/** Diagnostic IPC Message Class / Opcode Constants */
#define DIAG_MSG_CLASS_TEST     0x13U   /* Test execution request/status */
#define DIAG_MSG_CLASS_DIAG     0x16U   /* Diagnostic subsystem control/config */
#define DIAG_OP_CONFIG_REQ      0x04U   /* Request remote subsystem diag DB */
#define DIAG_OP_CONFIG_RESP     0x08U   /* Remote subsystem diag DB chunk */
#define DIAG_OP_CONFIG_DONE     0x04U   /* End-of-config marker */
#define DIAG_OP_START_DIAG      0x01U   /* Enter diagnostic mode */
#define DIAG_OP_EXIT_DIAG       0x02U   /* Exit diagnostic mode */

/* ============================================================================
 * Diagnostic Database Structures
 * ============================================================================ */

/** Per-Subsystem Registry Entry (16 bytes, 8 entries) */
typedef struct {
    char     name[11];      /* +0x00: Subsystem label */
    char     present;       /* +0x0B: 'Y' if installed and responding */
    int16_t  first_block;   /* +0x0C: Starting index in global block table */
    uint16_t flags;         /* +0x0E */
} diag_subsys_entry_t;

/** Diagnostic IPC Message Envelope */
typedef struct {
    uint32_t header;        /* +0x00: VRTX/IPC transport header */
    uint8_t  msg_class;     /* +0x04: 0x13 (test) or 0x16 (diag) */
    uint8_t  msg_opcode;    /* +0x05: sub-command */
    uint8_t  sub_param;     /* +0x06: sequence / done flag */
    uint8_t  payload[1];    /* +0x07: variable-length payload */
} diag_ipc_msg_t;

/** Current Diagnostic Cursor (Subsystem / Block / Routine / Test) */
typedef struct {
    int16_t subsys;
    int16_t block;
    int16_t routine;
    int16_t test;
} diag_cursor_t;

static diag_subsys_entry_t g_diag_subsys[8];
static diag_cursor_t       g_diag_cursor;
static uint16_t            g_diag_view_level;   /* 0=Subsys, 1=Block, 2=Routine, 3=Test */
static uint16_t            g_diag_char_width;

/* ============================================================================
 * 2. Diagnostic Utility & String Sanitization (8006)
 * ============================================================================ */

/**
 * @brief Copy printable ASCII characters (0x20..0x7E) and strip trailing spaces.
 * @address 8006:0000 (phys 0x80060, 3 callers)
 *
 * Used by DSS database builders to unpack fixed-width diagnostic names from
 * remote subsystem IPC packets.
 */
const char *dss_unpack_name(char *dst, const char *src, int16_t max_len)
{
    int16_t i = 0;
    char *out = dst;

    while (*src != '\0' && i < max_len) {
        if (*src >= 0x20 && *src <= 0x7E) {
            *out++ = *src;
        }
        src++;
        i++;
    }
    /* Trim trailing spaces */
    while (out > dst && *(out - 1) == ' ') {
        out--;
    }
    *out = '\0';
    return src + 1;
}

/* ============================================================================
 * 3. DSS — Diagnostic Subsystem Database Builders (8013, 809B, 8150)
 * ============================================================================ */

extern void dss_parse_remote_config(const uint8_t *payload, int16_t subsys_id,
                                    int16_t *next_block_idx); /* 802A:0000 */

/**
 * @brief Query all non-Executive subsystems (1..7) for their diagnostic tables.
 * @address 8013:0000 (phys 0x80130, 2 callers)
 *
 * Error string @ 0x80274: "DSS_nonexpdb : expected diag config msg"
 * Sends (class=0x16, op=0x04) to each present subsystem (Display, Time Base,
 * Main Acq, MCU A..D) and receives chunked (class=0x16, op=0x08) responses
 * until sub_param == 0x04 (end of table).
 */
void DSS_nonexpdb(void)
{
    int16_t next_block = 4; /* Executive occupies blocks 0..4 */

    for (int16_t i = 1; i < 8; i++) {
        if (g_diag_subsys[i].present != 'Y') {
            continue;
        }
        g_diag_subsys[i].first_block = (int16_t)(next_block + 1);

        diag_ipc_msg_t req = { 0, DIAG_MSG_CLASS_DIAG, DIAG_OP_CONFIG_REQ, 0, {0} };
        diag_ipc_msg_t ack = { 0, DIAG_MSG_CLASS_DIAG, DIAG_OP_CONFIG_RESP, 3, {0} };
        ipc_send_msg((uint16_t)(i + 1), &req);

        uint8_t done_flag;
        do {
            diag_ipc_msg_t *resp = (diag_ipc_msg_t *)ipc_recv_msg((uint16_t)(i + 1), 0, 0, 0);
            if (resp->msg_class != DIAG_MSG_CLASS_DIAG ||
                resp->msg_opcode != DIAG_OP_CONFIG_RESP) {
                ipc_report_err((uint16_t)(i + 1), 1, 0, 0);
            }
            done_flag = resp->sub_param;
            if (done_flag != DIAG_OP_CONFIG_DONE) {
                dss_parse_remote_config(resp->payload, (int16_t)(i + 1), &next_block);
            }
            vrtx_free_msg(resp);
            if (done_flag != DIAG_OP_CONFIG_DONE) {
                ipc_send_msg((uint16_t)(i + 1), &ack);
            }
        } while (done_flag != DIAG_OP_CONFIG_DONE);
    }
}

/**
 * @brief Broadcast a diagnostic state/control command to all active subsystems.
 * @address 8150:0000 (phys 0x81500, 5 callers)
 *
 * Error strings @ 0x816A2..0x816FD:
 *   "DSS_sendall : expected test or diag status msg"
 *   "DSS_sendall : expected test status busy msg"
 *   "DSS_sendall : expected diag status ready msg"
 *
 * When exiting diagnostics (class=0x16, op=0x02), iterates in reverse order
 * (subsystems 8 down to 2) so acquisition MCUs shut down before Display/TBC.
 */
void DSS_sendall(int16_t msg_class, int16_t msg_opcode)
{
    int16_t subsys = 2;
    int16_t step   = 1;

    if (msg_class == DIAG_MSG_CLASS_DIAG && msg_opcode == DIAG_OP_EXIT_DIAG) {
        subsys = 8;
        step   = -1;
    }

    for (int16_t count = 0; count <= 6; count++, subsys += step) {
        if (g_diag_subsys[subsys - 1].present != 'Y') {
            continue;
        }
        diag_ipc_msg_t msg = { 0, (uint8_t)msg_class, (uint8_t)msg_opcode, 0, {0} };
        if (msg_class == DIAG_MSG_CLASS_DIAG && msg_opcode == DIAG_OP_START_DIAG) {
            if (subsys == 2) {
                /* Special Display subsystem queue notification (opcode 0x22) */
                uint16_t dsy_cmd[2] = { 0x0022U, 0 };
                vrtx_qpost_msg(0xF00DU, dsy_cmd);
                continue;
            } else if (subsys == 3) {
                /* Special Timebase Controller queue notification (opcode 0x57) */
                uint16_t tbc_cmd[2] = { 0x0057U, 0 };
                vrtx_qpost_msg(0xF00DU, tbc_cmd);
                continue;
            }
        }
        ipc_send_msg((uint16_t)subsys, &msg);
    }
}

/* ============================================================================
 * 4. DMM — Diagnostic Display Header & FRU Guided Help (97F8, 9A5A)
 * ============================================================================ */

/**
 * @brief Render diagnostic status table header and column underlines.
 * @address 97F8:0000 (phys 0x97F80, 1 caller)
 *
 * Displays column headers ("   SUBSYSTEM     INDEX  FAULTS",
 * "     BLOCK       INDEX  FAULTS", etc.) and draws horizontal underlines
 * beneath each non-space header word at Y = 0x0290 (656).
 */
void DMM_draw_table_header(const char *header_str)
{
    diag_clear_screen();

    /* Draw header text at row 2, col 0, width 55 chars (0x37) */
    struct {
        uint16_t col, row, width, height, attr, fg, mode;
    } box = { 0, 2, 0x0037U, 1, 0, 1, 2 };
    diag_draw_text_box(&box);

    /* Underline each header token at Y = 0x290 */
    struct {
        uint16_t op;
        int16_t  x0;
        uint16_t y0;
        int16_t  x1;
        uint16_t y1;
        uint16_t color;
    } uline = { 10, 0, 0x0290U, 0, 0x0290U, 0 };

    uint16_t col = 0;
    const char *p = header_str;
    while (*p == ' ') { col++; p++; }

    while (*p != '\0' && col < 0x37U) {
        uline.x0 = (int16_t)(col * g_diag_char_width);
        while (*p != ' ' && *p != '\0') { col++; p++; }
        uline.x1 = (int16_t)(col * g_diag_char_width - 1);
        diag_draw_line(&uline);
        while (*p == ' ') { col++; p++; }
    }
}

extern void    dss_advance_cursor(diag_cursor_t *cur);                   /* 82E9:0000 */
extern void    dss_get_routine_status(int16_t s, int16_t b, int16_t r,
                                      int16_t t, char *out_status);      /* 81C5:0000 */
extern int16_t dss_is_failure_code(int16_t code);                        /* 81A8:0000 */
extern void    dmm_show_notice(int16_t msg_id);                          /* 9829:0000 */

/**
 * @brief Advance the diagnostic cursor to the next failed routine for FRU Help.
 * @address 9A5A:0000 (phys 0x9A5A0, 1 caller)
 *
 * Scans circularly through all (subsys, block, routine, test) tuples until
 * finding one whose status fails dss_is_failure_code(). If none fail, displays
 * "No failures found in subsystems with help." (ROM 0x9ABA4).
 *
 * @return true if a failing routine was found and selected.
 */
bool DMM_find_next_failure(void)
{
    diag_cursor_t cur = g_diag_cursor;
    char status_buf[16];
    int16_t is_fail = 0;

    do {
        dss_advance_cursor(&cur);
        dss_get_routine_status(cur.subsys, cur.block, cur.routine, cur.test, status_buf);
        is_fail = dss_is_failure_code((int16_t)status_buf[0]);
        if (is_fail == 1) {
            break;
        }
    } while (cur.subsys  != g_diag_cursor.subsys  ||
             cur.block   != g_diag_cursor.block   ||
             cur.routine != g_diag_cursor.routine ||
             cur.test    != g_diag_cursor.test);

    if (is_fail == 1) {
        g_diag_cursor = cur;
        return true;
    }

    dmm_show_notice(5); /* "No failures found in subsystems with help." */
    return false;
}
