/**
 * @file panic_reporter.c
 * @brief Tektronix 11801 Executive Processor — Bank 1 Fatal Crash Screen
 *        Reporter & Display IPC Error Banner (ROM U620/U720, seg 847E, 951B).
 *
 * Physical ROM Region : 0x847E0 .. 0x84FFF (U620 even / U720 odd, Bank 1)
 *                       0x950EA .. 0x95BBD (Measurement/Error string tables)
 * Architecture        : Intel 80286 Real Mode + VRTX/86 Rev. 3.04 RTOS
 * Compiler            : Intel iC-86 (large memory model)
 *
 * When the Executive Processor encounters an unrecoverable internal software
 * fault (e.g., VRTX syscall error, invalid command ID > 0x16C, or corrupted
 * state), control transfers to panic_report_internal_error() (847E:0347).
 * It locks the RTOS, unmasks the Display IPC interrupt path, formats a
 * 4-row x 55-column (220-byte) diagnostic banner containing:
 *   Row 0: "INTERNAL SOFTWARE ERROR - CYCLE POWER OFF/ON"  (ROM 0x84CDC)
 *   Row 1: "Report this information to field service:"     (ROM 0x84D09)
 *   Row 2: First half of diagnostic hex words (5-char stride @ +0x6E)
 *   Row 3: Second half of diagnostic hex words (5-char stride @ +0xA5)
 * and transmits the banner over IPC to Display Subsystem queue 0xF004.
 */

#include <stdint.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common ROM Prototypes (0xE0000..0xFFFFF)
 * ============================================================================ */
extern uint16_t vrtx_enter_critical_panic(void);                    /* EFEB:04A9 (F0359) */
extern uint32_t pic_unmask_irqs(uint16_t mask_m_s1, uint8_t mask_s2); /* F7D0:0031 (F7D31) */
extern int16_t  ipc_send(uint16_t dest_q, const void *msg, ...);    /* F2EB:029D (F314D) */
extern void     diag_alt_panic_output(uint16_t mode, const void *msg); /* E082:0000 (E0820) */
extern char    *sprintf_endptr(char *dst, const char *fmt, ...);    /* F8BE:006C (F8C4C) */
extern uint16_t event_log_error(uint16_t err_code, ...);            /* E63A:0000 (E63A0) */

/* ============================================================================
 * ROM String Constants (Bank 1 — U620/U720)
 * ============================================================================ */
#define PANIC_BANNER_COLS       55U     /* 0x37 characters per row */
#define PANIC_BANNER_ROWS       4U      /* 4 rows total */
#define PANIC_BANNER_BYTES      220U    /* 0xDC = 4 * 55 bytes */

/* Physical 0x84CDC & 0x84D09 */
static const char STR_PANIC_HEADER[] =
    "INTERNAL SOFTWARE ERROR - CYCLE POWER OFF/ON";
static const char STR_PANIC_SUBTITLE[] =
    "Report this information to field service:";

/* Physical 0x950EA .. 0x95126 — Readout / Measurement Fault Strings */
static const char STR_ERR_BAD_RANGE[] = " bad range";   /* 0x950EA */
static const char STR_ERR_NOT_FOUND[] = " not found";   /* 0x950F6 */
static const char STR_ERR_GENERIC[]   = "   error  ";   /* 0x95102 */
static const char STR_ERR_UNDEFINED[] = " undefined";   /* 0x9511A */
static const char STR_ERR_OVERFLOW[]  = "xxxxxxxxxx";   /* 0x95126 */
static const char STR_NO_DATA[]       = "no data";      /* 0x878B8 */

/* ============================================================================
 * Display Subsystem IPC Packet Structures
 * ============================================================================ */
#define IPC_DEST_DISPLAY_MAIN   0xF004U /* Display Subsystem primary command queue */
#define IPC_DEST_DISPLAY_CTRL   0xF00CU /* Display Subsystem control/status queue */
#define IPC_SRC_PANIC_BANNER    0xF00BU /* Source tag for fatal crash banner */

typedef struct {
    uint16_t seq_id;        /* +0x00: Current display sequence/window handle */
    uint16_t reply_q;       /* +0x02: 0xF004 (Display Subsystem) */
    uint16_t cmd_id;        /* +0x04: 9 = Display panel sync/clear command */
    uint16_t param;         /* +0x06: 4 = Command sub-parameter */
} dsy_sync_cmd_t;

typedef struct {
    uint16_t src_id;        /* +0x00: 0xF00B */
    uint16_t dst_id;        /* +0x02: 0xF004 */
    uint16_t msg_type;      /* +0x04: 0x0011 (normal IPC) or 0x02FE (alt diag) */
    uint16_t window_x;      /* +0x06: 0xFFFF (fullscreen / centered) */
    uint16_t window_y;      /* +0x08: 0xFFFF */
    uint16_t border_attr;   /* +0x0A: 0x00FE */
    uint16_t num_rows;      /* +0x0C: 4 */
    uint16_t origin_row;    /* +0x0E: 0 */
    uint16_t origin_col;    /* +0x10: 0 */
    uint16_t fg_color;      /* +0x12: 0x000F (highlight) */
    uint16_t bg_color;      /* +0x14: 0x0005 */
    uint8_t  total_len;     /* +0x16: 0xDC (220 bytes) */
    uint8_t  row_width;     /* +0x17: 0x37 (55 chars/row) */
    char     text[PANIC_BANNER_BYTES]; /* +0x18..+0xF3: 4 x 55 space-padded text */
} dsy_panic_banner_pkt_t;

/* Segment 0x8000-anchored RAM globals referenced by seg 847E */
extern uint16_t g_dsy_active_seq_id;    /* *puRam000804de */
extern int16_t  g_panic_use_alt_output; /* *piRam000804f2 */

/* ============================================================================
 * 847E:012C (phys 0x8490C, calls=4) — Send Display Control Sync Command
 * ============================================================================ */
void ipc_send_display_sync(void)
{
    dsy_sync_cmd_t pkt;

    pkt.seq_id  = g_dsy_active_seq_id;
    pkt.reply_q = IPC_DEST_DISPLAY_MAIN;
    pkt.cmd_id  = 9U;
    pkt.param   = 4U;

    ipc_send(IPC_DEST_DISPLAY_CTRL, &pkt);
}

/* ============================================================================
 * 847E:0347 (phys 0x84B27, calls=1) — Fatal Internal Software Error Reporter
 * ============================================================================
 * Called on unrecoverable firmware trap/assertion. Formats a 4-row x 55-col
 * crash banner with diagnostic hex words and delivers it to the Display
 * Subsystem so the user can report the fault code to Tektronix field service.
 *
 * @param diag_words  Pointer to array of 16-bit diagnostic words (CS:IP,
 *                    error code, VRTX TID, stack/register snapshot)
 * @param word_count  Number of 16-bit words to format across rows 2 and 3
 */
void panic_report_internal_error(const uint16_t *diag_words, uint16_t word_count)
{
    dsy_panic_banner_pkt_t pkt;
    uint16_t i;
    uint16_t half_count;
    int16_t  col_offset;
    char    *end_ptr;

    /* 1. Freeze VRTX task scheduling, unmask Display/IPC IRQs, enable INTs */
    vrtx_enter_critical_panic();
    pic_unmask_irqs(0x0502U, 0x00U);    /* Keep IPC & Display IRQs active */
    int_enable();

    /* 2. Populate Display Subsystem panic banner packet header */
    pkt.src_id      = IPC_SRC_PANIC_BANNER;
    pkt.dst_id      = IPC_DEST_DISPLAY_MAIN;
    pkt.msg_type    = 0x0011U;
    pkt.window_x    = 0xFFFFU;
    pkt.window_y    = 0xFFFFU;
    pkt.border_attr = 0x00FEU;
    pkt.num_rows    = PANIC_BANNER_ROWS;
    pkt.origin_row  = 0U;
    pkt.origin_col  = 0U;
    pkt.fg_color    = 0x000FU;
    pkt.bg_color    = 0x0005U;
    pkt.total_len   = (uint8_t)PANIC_BANNER_BYTES;  /* 0xDC = 220 */
    pkt.row_width   = (uint8_t)PANIC_BANNER_COLS;   /* 0x37 = 55  */

    /* 3. Blank-fill the 4x55 character grid with ASCII spaces (0x20) */
    for (i = 0U; i < PANIC_BANNER_BYTES; i++) {
        pkt.text[i] = ' ';
    }

    /* 4. Format Row 0 (+0x00) and Row 1 (+0x37 = 55) banner strings.
     *    sprintf_endptr() returns a pointer to the NUL terminator, which is
     *    overwritten with ' ' so the fixed-width 220-byte grid has no NULs. */
    end_ptr = sprintf_endptr(&pkt.text[0], "%s", STR_PANIC_HEADER);
    *end_ptr = ' ';

    end_ptr = sprintf_endptr(&pkt.text[PANIC_BANNER_COLS], "%s", STR_PANIC_SUBTITLE);
    *end_ptr = ' ';

    /* 5. Format first half of diagnostic words on Row 2 (offset 0x6E = 110) */
    half_count = word_count >> 1;
    col_offset = 0x6E;  /* 2 * 55 */
    for (i = 0U; i < half_count; i++) {
        end_ptr = sprintf_endptr(&pkt.text[col_offset], "%04X", diag_words[i]);
        *end_ptr = ' ';
        col_offset += 5;    /* 4 hex digits + 1 space */
    }

    /* 6. Format remaining diagnostic words on Row 3 (offset 0xA5 = 165) */
    col_offset = 0xA5;  /* 3 * 55 */
    for (i = half_count; i < word_count; i++) {
        end_ptr = sprintf_endptr(&pkt.text[col_offset], "%04X", diag_words[i]);
        *end_ptr = ' ';
        col_offset += 5;
    }

    /* 7. Transmit crash banner to Display Subsystem (spin until accepted) */
    if (g_panic_use_alt_output == 0) {
        while (ipc_send(IPC_DEST_DISPLAY_MAIN, &pkt) == 0) {
            /* Retry until Display IPC queue accepts the panic banner */
        }
    } else {
        pkt.msg_type = 0x02FEU;
        diag_alt_panic_output(2U, &pkt);
    }
}

/* ============================================================================
 * Fault String Lookup Helper (maps Bank 1 readout status codes to ROM strings)
 * ============================================================================ */
const char *panic_get_readout_fault_str(uint16_t status_code)
{
    switch (status_code) {
    case 0U: return STR_NO_DATA;
    case 1U: return STR_ERR_BAD_RANGE;
    case 2U: return STR_ERR_NOT_FOUND;
    case 3U: return STR_ERR_GENERIC;
    case 4U: return STR_ERR_UNDEFINED;
    default: return STR_ERR_OVERFLOW;
    }
}

/* ==================== FULL-COVERAGE BANK 1 DECOMPILATION ==================== */
#include "bank1_internal.h"

/* ============================================================================
 * 83AA:0000 (phys 0x83AA0..0x83CB0, size=529B)
 * Display state synchronization: init_fields
 * ============================================================================ */
uint16_t disp_sync_init_fields(void)
{
    uint16_t acc = 0U;
    mem_wr16(0x1ECBU, 0x0036U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0038U, (uint16_t)(0x1U));
    mem_wr16(0x1ECBU, 0x003EU, (uint16_t)(0xDU));
    mem_wr16(0x1ECBU, 0x0040U, (uint16_t)(0x5U));
    mem_wr16(0x1ECBU, 0x0042U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0044U, (uint16_t)(0xFFF5U));
    mem_wr16(0x1ECBU, 0x0048U, (uint16_t)(0x8U));
    mem_wr16(0x1ECBU, 0x004AU, (uint16_t)(0xFFFFU));
    mem_wr16(0x1ECBU, 0x004EU, (uint16_t)(0x1BU));
    mem_wr16(0x1ECBU, 0x004CU, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0054U, (uint16_t)(0x7U));
    mem_wr16(0x1ECBU, 0x0056U, (uint16_t)(0x5U));
    mem_wr16(0x1ECBU, 0x0058U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x005EU, (uint16_t)(0x8U));
    mem_wr16(0x1ECBU, 0x0060U, (uint16_t)(0x5U));
    mem_wr16(0x1ECBU, 0x0062U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0064U, (uint16_t)(0xFFF5U));
    mem_wr16(0x1ECBU, 0x000EU, (uint16_t)(0xFU));
    mem_wr16(0x1ECBU, 0x0010U, (uint16_t)(0x3U));
    mem_wr16(0x1ECBU, 0x0012U, (uint16_t)(0x64U));
    mem_wr16(0x1ECBU, 0x001EU, (uint16_t)(0xBU));
    mem_wr16(0x1ECBU, 0x001CU, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0014U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0018U, (uint16_t)(0x8U));
    mem_wr16(0x1ECBU, 0x001AU, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0024U, (uint16_t)(0xFU));
    mem_wr16(0x1ECBU, 0x0026U, (uint16_t)(0x3U));
    mem_wr16(0x1ECBU, 0x0028U, (uint16_t)(0x65U));
    mem_wr16(0x1ECBU, 0x0034U, (uint16_t)(0xCU));
    mem_wr16(0x1ECBU, 0x0032U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x002AU, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x002EU, (uint16_t)(0x8U));
    mem_wr16(0x1ECBU, 0x0030U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0004U, (uint16_t)(0x7U));
    mem_wr16(0x1ECBU, 0x0006U, (uint16_t)(0x3U));
    mem_wr16(0x1ECBU, 0x0008U, (uint16_t)(0x65U));
    mem_wr16(0x1ECBU, 0x006CU, (uint16_t)(0x11U));
    mem_wr16(0x1ECBU, 0x006EU, (uint16_t)(0x5U));
    mem_wr16(0x1ECBU, 0x0070U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0072U, (uint16_t)(0xFEU));
    mem_wr16(0x1ECBU, 0x0074U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x0076U, (uint16_t)(0x3U));
    mem_wr16(0x1ECBU, 0x0078U, (uint16_t)(0x2U));
    mem_wr16(0x1ECBU, 0x007AU, (uint16_t)(0x8U));
    mem_wr16(0x1ECBU, 0x007CU, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x007EU, (uint16_t)(0x1U));
    mem_wr8(0x1ECBU, 0x0080U, (uint8_t)(0xE1U));
    mem_wr16(0x1ECBU, 0x00BCU, (uint16_t)(0x11U));
    mem_wr16(0x1ECBU, 0x00BEU, (uint16_t)(0x5U));
    mem_wr16(0x1ECBU, 0x00C0U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x00C2U, (uint16_t)(0xFEU));
    mem_wr16(0x1ECBU, 0x00C4U, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x00C6U, (uint16_t)(0x3U));
    mem_wr16(0x1ECBU, 0x00C8U, (uint16_t)(0x25U));
    mem_wr16(0x1ECBU, 0x00CAU, (uint16_t)(0x8U));
    mem_wr16(0x1ECBU, 0x00CCU, (uint16_t)(0x0U));
    mem_wr16(0x1ECBU, 0x00CEU, (uint16_t)(0x1U));
    mem_wr8(0x1ECBU, 0x00D0U, (uint8_t)(0xE0U));
    return acc;
}

/* ============================================================================
 * 83AA:0211 (phys 0x83CB1..0x83D85, size=213B)
 * Synchronize display state with Display Subsystem
 * ============================================================================ */
void display_sync_state(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    acc = param_inst_master_get(0U, 0x1U, frame_bp - 2, 0x1130U);
    if ((status) != (0x1U)) { goto L_0247; }
    mem_wr16(0x1ECBU, 0x0016U, (uint16_t)(0x140U));
    mem_wr16(0x1ECBU, 0x002CU, (uint16_t)(0x150U));
    goto L_0284;
L_0247:;
    acc = param_inst_master_get(acc, 0U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x1U)) { goto L_0272; }
    mem_wr16(0x1ECBU, 0x0016U, (uint16_t)(0x200U));
    mem_wr16(0x1ECBU, 0x002CU, (uint16_t)(0x210U));
    goto L_0284;
L_0272:;
    mem_wr16(0x1ECBU, 0x0016U, (uint16_t)(0xE0U));
    mem_wr16(0x1ECBU, 0x002CU, (uint16_t)(0xF0U));
L_0284:;
    acc = (uint16_t)(mem_rd16(0x26C3U, 0x0000U));
    if ((acc) != (0x1U)) { goto L_02a4; }
    goto L_02b6;
L_02a4:;
L_02b6:;
    acc = rom_ipc_send(1U, 0xF004U);
    acc = rom_ipc_send(5U, 0xF004U, mem_rd16(0x83AAU, (uint16_t)(0x3e2)), mem_rd16(0x83AAU, (uint16_t)(0x3e4)), 0x16U, 0x1U);
    return;
}

/* ============================================================================
 * 83E9:0000 (phys 0x83E90..0x83F42, size=179B)
 * Executive command opcode 20 handler: Display region & window state (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_020_disp_region_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x83E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_scale = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    acc = cursor_pos_fpu_calc();
    fp_val = (fp_acc);
    fp_acc = fp_val;
    fp_acc = -(fp_val);
    cmp_lhs = ((fp_acc) < (fp_scale)) ? 0U : (((fp_acc) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0037; }
    fp_acc = fp_val;
    fp_acc = -(fp_val);
    goto L_004a;
L_0037:;
    fp_acc = fp_scale;
    cmp_lhs = ((fp_scale) < (fp_val)) ? 0U : (((fp_scale) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0063; }
    fp_acc = fp_val;
L_004a:;
    fp_scale = (fp_acc);
    acc = rom_report_instrument_error(5U, 0x1394U, acc, 0U, acc, 0xFFFFU);
L_0063:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(0x23e)));
    fp_acc = (fp_val / mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(0x23e))));
    fp_val = (fp_acc);
    fp_acc = fp_scale;
    fp_acc = (fp_scale / fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_002F(0U);
    status = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * fp_val);
    fp_scale = (fp_acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x4U, 0U, frame_bp - 0x10); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 83E9:00B3 (phys 0x83F43..0x8402D, size=235B)
 * Executive command opcode 21 handler: Display region & window state (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_021_disp_region_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_offset = 0.0;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x83E9U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x265EU, 0x00AEU));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x18E6U);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x18E6U);
    cmp_lhs = ((mem_fpu_rd64(0x3C00U, 0x18E6U)) < (mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(0x24e))))) ? 0U : (((mem_fpu_rd64(0x3C00U, 0x18E6U)) > (mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(0x24e))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_00e3; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(0x256)));
    goto L_00e9;
L_00e3:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(0x25e)));
L_00e9:;
    fp_offset = (fp_acc);
    acc = cursor_pos_fpu_calc();
    fp_scale = (fp_acc);
    src_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(0x18E6U);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x18E6U);
    fp_acc = (mem_fpu_rd64(0x3C00U, 0x18E6U) / mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(src_reg + 0x26a))));
    fp_acc = (fp_acc + fp_offset);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(data_reg);
    src_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    src_reg = (uint16_t)(((uint16_t)(src_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) + (cur_val));
    data_reg = (uint16_t)((data_reg) + (slot_idx));
    acc = rom_fpu_load_i32(2U, acc, data_reg);
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(src_reg + 0x26a))));
    fp_acc = (fp_acc * fp_scale);
    fp_val = (fp_acc);
    fp_acc = fp_scale;
    fp_acc = -(fp_scale);
    cmp_lhs = ((fp_acc) < (fp_val)) ? 0U : (((fp_acc) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0169; }
    fp_acc = fp_scale;
    fp_acc = -(fp_scale);
    goto L_017c;
L_0169:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (fp_scale)) ? 0U : (((fp_val) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0180; }
    fp_acc = fp_scale;
L_017c:;
    fp_val = (fp_acc);
L_0180:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x4U, 0U, frame_bp - 0xa); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 83E9:019E (phys 0x8402E..0x840CC, size=159B)
 * Display region & window state: query_param (80287 FPU)
 * ============================================================================ */
uint16_t disp_region_query_param(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x83E9U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    if ((pos_x) != (0x1U)) { goto L_01b7; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    goto L_0237;
L_01b7:;
    dst_reg = (uint16_t)(pos_x);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    acc = cursor_pos_fpu_calc();
    fp_acc = (fp_acc * mem_fpu_rd64_bits(mem_rd64(0x83E9U, (uint16_t)(dst_reg + 0x26a))));
    fp_val = (fp_acc);
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x5U, 0x1BU, mem_rd16(0x3C00U, 0x0158U), frame_bp - 4); /* param_db_get */
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x15U, 0x2U, slot_idx, frame_bp - 2); /* param_db_get */
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, win_id, elem_id, 0x282U, 0x83E9U);
    win_id = (uint16_t)(acc);
    elem_id = (uint16_t)(data_reg);
    acc = param_acq_ctrl_get(status, 0x3U, acc, data_reg);
    acc = (uint16_t)(0x1U);
L_0237:;
    return acc;
}

/* ============================================================================
 * 8412:0000 (phys 0x84120..0x84196, size=119B)
 * Display cursor attribute helper: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t disp_cursor_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_tmp;
    acc = param_cursor_pos_get(0U, 0xCU, frame_bp - 2, 0x1130U);
    acc = param_cursor_pos_get(0U, 0xDU, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - (cur_val));
    acc = rom_fpu_load_u16(1U, acc);
    fp_val = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8412U, (uint16_t)(0x104)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x8412U, (uint16_t)(0x104))) / fp_val);
    acc = rom_fpu_check_exception(0U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8412U, (uint16_t)(0xfc)));
    acc = rom_fpu_check_exception(1U, status);
    fp_acc = (double)(int16_t)(meas_id);
    acc = rom_fpu_check_exception(0U);
    acc = step125_fpu_scale(0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 8412:0077 (phys 0x84197..0x8421A, size=132B)
 * Display cursor attribute helper: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t disp_cursor_fpu_scale_2(uint16_t meas_id)
{
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    acc = param_cursor_pos_get(0U, 0xCU, frame_bp - 2, 0x1130U);
    acc = param_cursor_pos_get(0U, 0xDU, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) - (slot_idx));
    acc = rom_fpu_load_u16(1U, acc);
    fp_scale = (fp_acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8412U, (uint16_t)(0x10c)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x8412U, (uint16_t)(0x10c))) / fp_scale);
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(status);
    acc = (uint16_t)(0U - (acc));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8412U, (uint16_t)(0xfc)));
    acc = rom_fpu_check_exception(1U, acc);
    acc = (uint16_t)(meas_id);
    acc = (uint16_t)(0U - (acc));
    acc = step125_fpu_scale_2(acc, 0U, 0U, 0U, 0U, 0U, 0U);
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0x8412U, (uint16_t)(0xfc))));
    acc = cursor_pos_fpu_calc();
    fp_acc = (fp_acc * fp_val);
    return acc;
}

/* ============================================================================
 * 8424:0000 (phys 0x84240..0x84333, size=244B)
 * Initialize trace manager state table
 * ============================================================================ */
void trace_mgr_init(void)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8424U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)fp_val; (void)limit_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_acc; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    status = (uint16_t)(0x1U);
    slot_idx = (uint16_t)(0x1U);
    cur_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
    fp_acc = 0.0;
    fp_val = (0.0);
    step_cnt = (uint16_t)(0x7FFU);
    acc = disp_sync_init_fields();
    fp_acc = 0.0;
    dst_reg = (uint16_t)(0x18E6U);
    data_seg = 0x3C00U;
    mem_fpu_wr64(0x3C00U, 0x18E6U, (0.0));
    acc = param_cursor_pos_set(acc, 0U, frame_bp - 2, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x5U, frame_bp - 4, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x3U, frame_bp - 6, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x8U, frame_bp - 6, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x6U, frame_bp - 8, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x7U, frame_bp - 0xa, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x9U, frame_bp - 0xa, 0x1130U);
    acc = param_cursor_pos_set(0U, 0x4U, frame_bp - 0x12, 0x1130U);
    acc = param_cursor_pos_set(0U, 0xBU, frame_bp - 0x14, 0x1130U);
    return;
}

/* ============================================================================
 * 8434:0000 (phys 0x84340..0x8436B, size=44B)
 * Display attribute helper: apply_param
 * ============================================================================ */
uint16_t disp_attr_apply_param(uint16_t win_id, uint16_t elem_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8434U;
    (void)win_id; (void)elem_id; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 8434:002C (phys 0x8436C..0x843B6, size=75B)
 * Executive command opcode 261 handler: Display attribute helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_261_disp_attr_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8434U;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0x9U)) { goto L_0051; }
    acc = rom_report_instrument_error(4U, 0x9DU, acc, 0U, acc);
    goto L_006e;
L_0051:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, frame_bp - 2); /* param_db_set */
L_006e:;
    return acc;
}

/* ============================================================================
 * 843C:0000 (phys 0x843C0..0x843EC, size=45B)
 * Executive command opcode 23 handler: Display flag helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_023_disp_flag_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x843CU;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x6U, 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 843C:002D (phys 0x843ED..0x84428, size=60B)
 * Executive command opcode 24 handler: Display flag helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_024_disp_flag_apply_param(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18F0U));
    if ((acc) != (0x1U)) { goto L_0046; }
    status = (uint16_t)(0x0U);
    goto L_004b;
L_0046:;
    status = (uint16_t)(0x1U);
L_004b:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x6U, 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 8443:0000 (phys 0x84430..0x8447A, size=75B)
 * Executive command opcode 15 handler: Display mode helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_015_disp_mode_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8443U;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    if ((acc) != (0x8U)) { goto L_002b; }
    acc = rom_report_instrument_error(4U, 0x9DU, acc, 0U, acc);
    goto L_0042;
L_002b:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, mem_rd16(data_seg, (uint16_t)(dst_reg + 6)), 0U, frame_bp - 2); /* param_db_set */
L_0042:;
    return acc;
}

/* ============================================================================
 * 8448:0000 (phys 0x84480..0x844AC, size=45B)
 * Executive command opcode 22 handler: Display clear helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_022_disp_clear_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8448U;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x5U, 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 844B:0000 (phys 0x844B0..0x844DC, size=45B)
 * Executive command opcode 223 handler: Display control helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_223_disp_ctrl_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x844BU;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x1U, 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 844B:002D (phys 0x844DD..0x84509, size=45B)
 * Executive command opcode 222 handler: Display control helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_222_disp_ctrl_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x844BU;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x2U, 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 844B:005A (phys 0x8450A..0x845FA, size=241B)
 * Executive command opcode 78 handler: Display control helper (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_078_disp_ctrl_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x844BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cur_val;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x18)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) + (slot_idx));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(0x4U)) { goto L_0088; }
    goto L_0145;
L_0088:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0130;
    case 1U: goto L_0130;
    case 2U: goto L_00b0;
    case 3U: goto L_009b;
    case 4U: goto L_009b;
    default: break;
    }
L_009b:;
    acc = rom_report_instrument_error(4U, 0x9DU, acc, 0U, acc);
    goto L_0142;
L_00b0:;
    if ((uint16_t)(tmp_val) < (uint16_t)(0x1U)) { goto L_009b; }
    if ((uint16_t)(tmp_val) > (uint16_t)(0x88U)) { goto L_009b; }
    acc = rom_sub_FAD2_0728(2U, tmp_val, 0x6CU);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_009b; }
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x1CU, 0x19U, 0U, frame_bp - 4); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x1CU, 0x1AU, 0U, frame_bp - 6); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x1U, 0U, frame_bp - 4); /* param_db_set */
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0x2U, 0U, frame_bp - 6); /* param_db_set */
L_0130:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, acc, 0U, frame_bp - 2); /* param_db_set */
L_0142:;
L_0145:;
    return acc;
}

/* ============================================================================
 * 8460:0000 (phys 0x84600..0x84686, size=135B)
 * Executive command opcode 265 handler: Display frame buffer helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_265_disp_frame_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8460U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    acc = param_cursor_pos_get(0U, 0x10U, frame_bp - 6, 0x1130U);
    acc = param_cursor_pos_get(0U, 0x11U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) >= (uint16_t)(cur_val)) { goto L_0046; }
    acc = (uint16_t)(cur_val);
    goto L_0051;
L_0046:;
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(slot_idx)) { goto L_0069; }
    acc = (uint16_t)(slot_idx);
L_0051:;
    status = (uint16_t)(acc);
    acc = rom_report_instrument_error(5U, 0x1389U, acc, 0U, acc, 0xFFFFU);
L_0069:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0xBU, 0U, frame_bp - 2); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 8460:0087 (phys 0x84687..0x8477B, size=245B)
 * Executive command opcode 266 handler: Display frame buffer helper (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_266_disp_frame_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8460U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    acc = (uint16_t)(mem_rd16(0x265EU, 0x017EU));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x18F8U);
    data_seg = 0x3C00U;
    fp_acc = (double)(int16_t)mem_rd16(0x3C00U, 0x18F8U);
    cmp_lhs = (((double)(int16_t)mem_rd16(0x3C00U, 0x18F8U)) < (mem_fpu_rd64_bits(mem_rd64(0x8460U, (uint16_t)(0x1b2))))) ? 0U : ((((double)(int16_t)mem_rd16(0x3C00U, 0x18F8U)) > (mem_fpu_rd64_bits(mem_rd64(0x8460U, (uint16_t)(0x1b2))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_00b8; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8460U, (uint16_t)(0x1ba)));
    goto L_00be;
L_00b8:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8460U, (uint16_t)(0x1c2)));
L_00be:;
    fp_val = (fp_acc);
    src_reg = (uint16_t)(status);
    src_reg = (uint16_t)(((uint16_t)(src_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x18F8U));
    { int16_t divisor = (int16_t)(mem_rd16(0x8460U, (uint16_t)(src_reg + 0x1ca))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    acc = rom_fpu_load_i16(1U, acc);
    fp_acc = (fp_acc + fp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F9CA_00C9(0U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8460U, (uint16_t)(dst_reg + 0x1ca)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    acc = (uint16_t)((acc) + (step_cnt));
    data_reg = (uint16_t)((data_reg) + (limit_val));
    acc = rom_sub_F9A4_0040(4U, acc, data_reg, acc, data_reg);
    slot_idx = (uint16_t)(acc);
    acc = param_cursor_pos_get(0U, 0x10U, frame_bp - 8, 0x1130U);
    acc = param_cursor_pos_get(0U, 0x11U, frame_bp - 6, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((int16_t)(acc) >= (int16_t)(tmp_val)) { goto L_0150; }
    acc = (uint16_t)(tmp_val);
    goto L_015b;
L_0150:;
    acc = (uint16_t)(slot_idx);
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_015e; }
    acc = (uint16_t)(cur_val);
L_015b:;
    slot_idx = (uint16_t)(acc);
L_015e:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x22U, 0xBU, 0U, frame_bp - 4); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 8460:017C (phys 0x8477C..0x847A9, size=46B)
 * Display frame buffer helper: eval
 * ============================================================================ */
uint16_t disp_frame_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t acc = 0U, dst_reg = 0U;
    dst_reg = (uint16_t)(pos_x);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = rom_sprintf_endptr(5U, win_id, elem_id, 0x1D0U, 0x8460U, mem_rd16(0x8460U, (uint16_t)(dst_reg + 0x1ca)));
    win_id = (uint16_t)(acc);
    elem_id = (uint16_t)(0x0U);
    return acc;
}

/* ============================================================================
 * 847E:0000 (phys 0x847E0..0x84875, size=150B)
 * Executive command opcode 168 handler: Fatal crash screen reporter & IPC banner (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_168_panic_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x847EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = (double)(int16_t)(mem_rd16(0x847EU, (uint16_t)(0x4da)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x847EU, (uint16_t)(0x4da)))) < (fp_val)) ? 0U : ((((double)(int16_t)(mem_rd16(0x847EU, (uint16_t)(0x4da)))) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_002b; }
    status = (uint16_t)(0x31U);
    goto L_0054;
L_002b:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0040; }
    status = (uint16_t)(0x0U);
    goto L_0054;
L_0040:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
L_0054:;
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < (fp_val)) ? 0U : ((((double)(int16_t)(status)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0078; }
    acc = rom_report_instrument_error(5U, 0x13A2U, acc, 0U, acc, 0xFFFFU);
L_0078:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x1CU, 0x11U, 0U, frame_bp - 0xa); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 847E:0096 (phys 0x84876..0x8490B, size=150B)
 * Executive command opcode 169 handler: Fatal crash screen reporter & IPC banner (apply_param)
 * ============================================================================ */
uint16_t exec_cmd_169_panic_apply_param(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x847EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = (double)(int16_t)(mem_rd16(0x847EU, (uint16_t)(0x4dc)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x847EU, (uint16_t)(0x4dc)))) < (fp_val)) ? 0U : ((((double)(int16_t)(mem_rd16(0x847EU, (uint16_t)(0x4dc)))) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_00c1; }
    status = (uint16_t)(0x1FU);
    goto L_00ea;
L_00c1:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_00d6; }
    status = (uint16_t)(0x0U);
    goto L_00ea;
L_00d6:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
L_00ea:;
    fp_acc = (double)(int16_t)(status);
    cmp_lhs = (((double)(int16_t)(status)) < (fp_val)) ? 0U : ((((double)(int16_t)(status)) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_010e; }
    acc = rom_report_instrument_error(5U, 0x13A3U, acc, 0U, acc, 0xFFFFU);
L_010e:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x1CU, 0x12U, 0U, frame_bp - 0xa); /* param_db_set */
    return acc;
}

/* ============================================================================
 * 847E:016C (phys 0x8494C..0x84B26, size=475B)
 * Executive command opcode 167 handler: Fatal crash screen reporter & IPC banner (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_167_panic_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x847EU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cfg_word; (void)chan_idx; (void)col_idx; (void)dst_idx; (void)entry_id; (void)err_code; (void)mask_bits; (void)mode_val; (void)range_hi; (void)range_lo; (void)row_idx; (void)src_idx;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0162U));
    if ((acc) != (0x1U)) { goto L_0198; }
    acc = rom_report_instrument_error(5U, 0x123U, acc, 0U, acc, 0xFFFFU);
    goto L_0341;
L_0198:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) > (int16_t)(cmp_rhs)) { goto L_01a8; }
    goto L_0341;
L_01a8:;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    col_idx = (uint16_t)(acc);
    row_idx = (uint16_t)(0xF004U);
    dst_idx = (uint16_t)(0x11U);
    src_idx = (uint16_t)(0x4U);
    cfg_word = (uint16_t)(0xFEU);
    entry_id = (uint16_t)(0x1U);
    mode_val = (uint16_t)(0x0U);
    rec_off = (uint16_t)(0x8U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    data_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) - (acc));
    cur_val = (uint16_t)(acc);
    src_reg = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x0U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0164U));
    limit_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0166U));
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x0144U));
    if ((acc) != (0x2U)) { goto L_021a; }
    if ((int16_t)(step_cnt) >= (int16_t)(0x10U)) { goto L_021a; }
    step_cnt = (uint16_t)((step_cnt) - (0x2U));
L_021a:;
    acc = (uint16_t)(step_cnt);
    acc = (uint16_t)((acc) + (0x3U));
    range_hi = (uint16_t)(acc);
    mask_bits = (uint16_t)(acc);
L_0226:;
    dst_reg = (uint16_t)(cur_val);
    cur_val = (uint16_t)((cur_val) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (flags));
    data_seg = (uint16_t)(attr_val);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    tag_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    if ((tag_val) != (0x1BU)) { goto L_02a6; }
    dst_reg = (uint16_t)(cur_val);
    cur_val = (uint16_t)((cur_val) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (flags));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    tag_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(tag_val) & 0xFFU));
    acc = (uint16_t)((acc) - (0x20U));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0294; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0266;
    case 1U: goto L_0266;
    case 2U: goto L_0266;
    default: break;
    }
L_0266:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(tag_val) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) - (0x20U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x847EU, (uint16_t)(dst_reg + 0x4f6)));
    rec_seg = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    if ((acc) == (rec_seg)) { goto L_02b5; }
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_028c; }
    slot_idx = (uint16_t)(0x1U);
    goto L_02b5;
L_028c:;
    acc = (uint16_t)(rec_seg);
    rec_off = (uint16_t)(acc);
    goto L_02b5;
L_0294:;
    cnt_reg = (uint16_t)(src_reg);
    src_reg = (uint16_t)((src_reg) + 1U);
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(tag_val) & 0xFFU));
    acc = (uint16_t)((acc) | (0x80U));
    goto L_02b2;
L_02a6:;
    cnt_reg = (uint16_t)(src_reg);
    src_reg = (uint16_t)((src_reg) + 1U);
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (cnt_reg));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(tag_val) & 0xFFU));
L_02b2:;
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x4c), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_02b5:;
    acc = (uint16_t)(cur_val);
    if ((int16_t)(acc) >= (int16_t)(tmp_val)) { goto L_02c2; }
    if ((int16_t)(src_reg) < (int16_t)(0x38U)) { goto L_02c7; }
L_02c2:;
    acc = (uint16_t)(0x1U);
    goto L_02c9;
L_02c7:;
    acc = (uint16_t)((acc) - (acc));
L_02c9:;
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_02d6; }
    if ((slot_idx) == (0x0U)) { goto L_032e; }
L_02d6:;
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + (limit_val));
    if ((int16_t)(acc) <= (int16_t)(0x31U)) { goto L_02e9; }
    acc = (uint16_t)(0x31U);
    acc = (uint16_t)((acc) - (limit_val));
    acc = (uint16_t)((acc) + 1U);
    src_reg = (uint16_t)(acc);
L_02e9:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) <= (int16_t)(cmp_rhs)) { goto L_031b; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)((acc) + (0x5U));
    err_code = (uint16_t)(acc);
    acc = (uint16_t)(rec_off);
    range_lo = (uint16_t)(acc);
    chan_idx = (uint16_t)(src_reg);
    acc = rom_ipc_send(5U, 0xF00CU, frame_bp - 0x64, 0x1130U, 0x50U, 0x1U);
    limit_val = (uint16_t)((limit_val) + (src_reg));
L_031b:;
    src_reg = (uint16_t)((src_reg) - (src_reg));
    if ((slot_idx) == (0x0U)) { goto L_032e; }
    acc = (uint16_t)(rec_seg);
    rec_off = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x0U);
L_032e:;
    if ((status) != (0x0U)) { goto L_0337; }
    goto L_0226;
L_0337:;
    dst_reg = (uint16_t)(0x0164U);
    data_seg = 0x3C00U;
    acc = (uint16_t)(limit_val);
    mem_wr16(0x3C00U, 0x0164U, (uint16_t)(acc));
L_0341:;
    return acc;
}

/* ============================================================================
 * 84D4:0000 (phys 0x84D40..0x84EB6, size=375B)
 * Executive command opcode 90 handler: Panic diagnostic word formatter (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_090_panic_fmt_ipc_send(uint16_t msg_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)msg_off; (void)slot_idx; (void)status; (void)tmp_val;
    tmp_val = (uint16_t)(0x0U);
    mem_wr16(0x264BU, 0x001EU, (uint16_t)(0x0U));
    mem_wr16(0x264BU, 0x0020U, (uint16_t)(0x0U));
    acc = wfm_fpu_ipc_send();
    acc = acq_record_query_param();
    acc = call_bank1_api(0x8AADU, 0x0000U, frame_bp - 0x28, 0x1130U, 0U, 0U); /* display_panel_reconfigure */
    acc = acq_disp_ipc_send();
    acc = call_bank1_api(0x847EU, 0x012CU, frame_bp + 0xa, 0x1130U, 0U, 0U); /* ipc_send_display_sync */
    acc = trace_base_eval_3();
    acc = wfm_attr_eval_2();
    acc = channel_cfg_eval_2();
    acc = trig_src_process_3();
    acc = trace_desc_init_fields();
    acc = math_dep_process_3();
    acc = math_expr_init_fields();
    acc = trace_state_eval_3();
    acc = meas_slot_set_state();
    acc = meas_val_fpu_calc();
    acc = meas_limit_set_state();
    acc = meas_desc_fpu_calc();
    acc = meas_global_init_fields();
    acc = meas_aux1_process();
    acc = meas_aux2_fpu_calc();
    acc = meas_aux3_fpu_calc();
    acc = acq_unit_set_state();
    acc = timebase_eval_2();
    acc = acq_disp_init_fields();
    acc = acq_ext_process();
    acc = param_inst_master_set(0U, 0x2CU, frame_bp - 0x2a, 0x1130U);
    acc = inst_master_ipc_send();
    scale_table_init();
    cursor_mgr_init();
    acq_ctrl_init();
    acc = readout_mgr_get_state();
    trig_ctrl_init();
    acc = rom_sub_F706_0179(0U);
    meas_db_init();
    trace_mgr_init();
    acc = tdr_units_ipc_send();
    acc = ui_menu_update_param();
    acc = rom_sub_FAD2_0C38(0U);
    slot_idx = (uint16_t)(0xF000U);
    status = (uint16_t)(0x4U);
    acc = rom_ipc_send(5U, mem_rd16(0x1897U, 0x0490U), frame_bp - 6, 0x1130U, 0x6U, 0x1U);
    acc = rom_ipc_send(5U, 0xF004U, 0x184U, 0x84D4U, 0xAU, 0x1U);
    acc = rom_sub_E539_0131(0U);
    mem_wr16(0x264BU, 0x001EU, (uint16_t)(0x1U));
    mem_wr16(0x264BU, 0x0020U, (uint16_t)(0x1U));
    acc = ui_refresh_all_primary();
    acc = ui_refresh_all_secondary();
    acc = rom_report_instrument_error(5U, 0x1C4U, acc, 0U, acc, 0xFFFFU);
    return acc;
}

/* ============================================================================
 * 84ED:0000 (phys 0x84ED0..0x84EF1, size=34B)
 * Executive command opcode 175 handler: Display status query A (get_state)
 * ============================================================================ */
uint16_t exec_cmd_175_disp_query_a_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_inst_master_set(0U, 0x15U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 84F0:0000 (phys 0x84F00..0x84F50, size=81B)
 * Executive command opcode 164 handler: Display status query B (process)
 * ============================================================================ */
uint16_t exec_cmd_164_disp_query_b_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x84F0U;
    if ((mem_rd16(0x3C00U, 0x016EU)) != (0x0U)) { goto L_0032; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    if ((acc) != (0x2U)) { goto L_0032; }
    acc = rom_report_instrument_error(5U, 0xF7U, acc, 0U, acc, 0xFFFFU);
    goto L_004b;
L_0032:;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_inst_master_set(0U, 0xEU, acc, msg_seg);
L_004b:;
    return acc;
}

/* ============================================================================
 * 84F6:0000 (phys 0x84F60..0x84FBE, size=95B)
 * Executive command opcode 321 handler: Display status query C (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_321_disp_query_c_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x84F6U;
    (void)slot_idx; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_0023; }
    slot_idx = (uint16_t)(0x28U);
    acc = (uint16_t)(frame_bp - 4);
    goto L_0033;
L_0023:;
    status = (uint16_t)(0x27U);
    acc = (uint16_t)(frame_bp - 2);
L_0033:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_inst_master_set(0U, 0x2EU, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 84FC:0000 (phys 0x84FC0..0x8503F, size=128B)
 * Executive command opcode 298 handler: Display status query D (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_298_disp_query_d_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x84FCU;
    (void)slot_idx; (void)status;
    if ((mem_rd16(0x264BU, 0x002EU)) != (0x0U)) { goto L_0029; }
    acc = rom_report_instrument_error(5U, 0xF3U, acc, 0U, acc, 0xFFFFU);
    goto L_007a;
L_0029:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) != (0x0U)) { goto L_0044; }
    slot_idx = (uint16_t)(0x5BU);
    acc = (uint16_t)(frame_bp - 4);
    goto L_0054;
L_0044:;
    status = (uint16_t)(0x5AU);
    acc = (uint16_t)(frame_bp - 2);
L_0054:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_inst_master_set(0U, 0x2FU, acc, msg_seg);
L_007a:;
    return acc;
}

/* ============================================================================
 * 8505:0000 (phys 0x85050..0x850D9, size=138B)
 * Display status query E: ipc_send
 * ============================================================================ */
uint16_t disp_query_e_ipc_send(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx; (void)status; (void)tmp_val;
    acc = rom_mmu_pulse_strobe(0U);
    slot_idx = (uint16_t)(0x61U);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 4, 0x1130U, 0x4U, 0x1U);
    tmp_val = (uint16_t)(0x59U);
L_003a:;
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 8, 0x1130U, 0x4U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0065; }
    acc = rom_vrtx_task_yield(0U);
    acc = rom_mmu_pulse_strobe(0U);
    goto L_003a;
L_0065:;
    if ((cur_val) != (0x4U)) { goto L_003a; }
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0xa, 0x1130U, 0x2U, 0x1U);
    return acc;
}

/* ============================================================================
 * 850E:0000 (phys 0x850E0..0x85163, size=132B)
 * Executive command opcode 55 handler: Display status query F (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_055_disp_query_f_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x850EU, ext_seg = 0x850EU;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)slot_idx; (void)status; (void)tmp_val;
    if ((mem_rd16(0x264BU, 0x002EU)) != (0x0U)) { goto L_0026; }
    acc = (uint16_t)(0xF3U);
L_001e:;
    acc = rom_report_instrument_error(1U, acc);
    goto L_007b;
L_0026:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    if ((int16_t)(acc) > (int16_t)(0x3EU)) { goto L_0037; }
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa))) >= (int16_t)(0x0U)) { goto L_0045; }
L_0037:;
    acc = (uint16_t)(0x13BFU);
    goto L_001e;
L_0045:;
    tmp_val = (uint16_t)(0x2EU);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x18))));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xa)));
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xe)));
    status = (uint16_t)(acc);
    acc = rom_ipc_send(4U, 0xF00DU, frame_bp - 8, 0x1130U, 0x8U);
L_007b:;
    return acc;
}

/* ============================================================================
 * 8517:0000 (phys 0x85170..0x8520C, size=157B)
 * Executive command opcode 144 handler: Display status query G (copy_buf)
 * ============================================================================ */
uint16_t exec_cmd_144_disp_query_g_copy_buf(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, stack_sp = 0U, data_seg = 0x8517U;
    (void)msg_off; (void)msg_seg; (void)limit_val; (void)slot_idx; (void)step_cnt;
    if ((mem_rd16(0x264BU, 0x002EU)) != (0x0U)) { goto L_0026; }
    acc = rom_report_instrument_error(4U, 0xF3U, acc, 0U, acc);
    goto L_0094;
L_0026:;
    status = (uint16_t)(0x1U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp - 0x22);
    data_reg = (uint16_t)(0x1130U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = rom_str_ncopy(5U, mem_rd16(0x8517U, (uint16_t)(0xa2)), mem_rd16(0x8517U, (uint16_t)(0xa4)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)), 0xAU);
    mem_wr8(0x3C00U, 0x0022U, (uint8_t)(0x0U));
    slot_idx = (uint16_t)(0x0U);
    acc = (uint16_t)(0x2U);
    acc = (uint16_t)(stack_sp);
    acc = (uint16_t)((acc) + (0x8U));
    acc = rom_memcpy_ds(5U, acc, 0x1130U, frame_bp - 4, 0x1130U, acc);
    acc = hw_opt_process_2(status, cur_val, dst_reg, mem_rd16(0x8517U, (uint16_t)(0xa4)), 0U);
L_0094:;
    return acc;
}

/* ============================================================================
 * 8522:0000 (phys 0x85220..0x8534E, size=303B)
 * Executive command opcode 134 handler: Display status query H (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_134_disp_query_h_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8522U, ext_seg = 0x8522U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)tmp_val; (void)src_reg; (void)ext_seg;
    status = (uint16_t)(0x53U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 2, 0x1130U, 0x2U, 0x1U);
    cur_val = (uint16_t)(0x58U);
    slot_idx = (uint16_t)(0x0U);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 6, 0x1130U, 0x4U, 0x1U);
    tbc_wait_stop_ack();
    acc = rom_display_lock_update(0U);
    acc = rom_vrtx_tpriority(1U, 0x2U);
    acc = rom_int_disable(0U);
    acc = rom_outb(2U, 0x4106U, 0x18U);
    acc = rom_outb(2U, 0x410AU, 0x10U);
    acc = rom_int_enable(0U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    mem_wr8(0x1897U, 0x0002U, (uint8_t)((uint8_t)(acc & 0xFFU)));
    src_reg = (uint16_t)(0x0002U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) != (mem_rd16(0x264BU, 0x0002U))) { goto L_00b1; }
    mem_wr8(0x1897U, 0x0000U, (uint8_t)(0x33U));
    goto L_00d4;
L_00b1:;
    src_reg = (uint16_t)(0x0006U);
    ext_seg = 0x264BU;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    if ((acc) != (mem_rd16(0x264BU, 0x0006U))) { goto L_00cc; }
    mem_wr8(0x1897U, 0x0000U, (uint8_t)(0x32U));
    goto L_00d4;
L_00cc:;
    mem_wr8(0x1897U, 0x0000U, (uint8_t)(0x31U));
L_00d4:;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    tmp_val = (uint16_t)(acc);
    limit_val = (uint16_t)(0x14U);
    acc = rom_ipc_send(5U, 0xF00AU, frame_bp - 0x12, 0x1130U, 0xCU, 0x1U);
L_00fc:;
    acc = rom_ipc_recv(5U, mem_rd16(0x264BU, 0x0010U), frame_bp - 0x3a, 0x1130U, 0x28U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_00fc; }
    mem_wr16(0x1897U, 0x0004U, (uint16_t)(0x1U));
    acc = rom_kernel_start_vrtx(0U);
    return acc;
}

/* ============================================================================
 * 8537:0000 (phys 0x85370..0x853BC, size=77B)
 * Executive command opcode 184 handler: Graticule geometry & axis builder (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_184_graticule_geom_dispatch(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    (void)status;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C2AU));
    if ((uint16_t)(acc) > (uint16_t)(0x3U)) { goto L_0031; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0023;
    case 1U: goto L_0031;
    case 2U: goto L_0031;
    case 3U: goto L_002a;
    default: break;
    }
L_0023:;
    status = (uint16_t)(0x3U);
    goto L_0036;
L_002a:;
    status = (uint16_t)(0x1U);
    goto L_0036;
L_0031:;
    status = (uint16_t)(0x0U);
L_0036:;
    acc = param_tdr_cfg_set(acc, 0U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8537:004D (phys 0x853BD..0x85412, size=86B)
 * Executive command opcode 185 handler: Graticule geometry & axis builder (process)
 * ============================================================================ */
uint16_t exec_cmd_185_graticule_geom_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8537U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_0069; }
    status = (uint16_t)(0x0U);
    goto L_0074;
L_0069:;
    if ((int16_t)(status) <= (int16_t)(0x1EU)) { goto L_0089; }
    status = (uint16_t)(0x1EU);
L_0074:;
    acc = rom_report_instrument_error(5U, 0x13ACU, acc, 0U, acc, 0xFFFFU);
L_0089:;
    acc = param_tdr_cfg_set(0U, 0x1U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8537:00A3 (phys 0x85413..0x8545B, size=73B)
 * Executive command opcode 186 handler: Graticule geometry & axis builder (process)
 * ============================================================================ */
uint16_t exec_cmd_186_graticule_geom_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U, ext_seg = 0x8537U;
    (void)msg_off; (void)msg_seg;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C2CU));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 8))));
    status = (uint16_t)(acc);
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_00c7; }
    status = (uint16_t)(0x0U);
    goto L_00d2;
L_00c7:;
    if ((int16_t)(status) <= (int16_t)(0x1EU)) { goto L_00d2; }
    status = (uint16_t)(0x1EU);
L_00d2:;
    acc = param_tdr_cfg_set(0U, 0x1U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8537:00EC (phys 0x8545C..0x85493, size=56B)
 * Executive command opcode 187 handler: Graticule geometry & axis builder (process)
 * ============================================================================ */
uint16_t exec_cmd_187_graticule_geom_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C2EU));
    if ((acc) != (0x1U)) { goto L_0105; }
    status = (uint16_t)(0x0U);
    goto L_010a;
L_0105:;
    status = (uint16_t)(0x1U);
L_010a:;
    acc = param_tdr_cfg_set(0U, 0x2U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8537:0124 (phys 0x85494..0x854C7, size=52B)
 * Executive command opcode 188 handler: Graticule geometry & axis builder (process)
 * ============================================================================ */
uint16_t exec_cmd_188_graticule_geom_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    if ((mem_rd16(0x3C00U, 0x1C30U)) != (0x0U)) { goto L_013e; }
    status = (uint16_t)(0x1U);
L_013e:;
    acc = param_tdr_cfg_set(0U, 0x3U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8537:0158 (phys 0x854C8..0x854E9, size=34B)
 * Executive command opcode 191 handler: Graticule geometry & axis builder (get_state)
 * ============================================================================ */
uint16_t exec_cmd_191_graticule_geom_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_cfg_set(0U, 0x3U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8537:017A (phys 0x854EA..0x854FF, size=22B)
 * Initialize graticule geometry and overlay state
 * ============================================================================ */
void graticule_init(void)
{
    uint16_t status = 0U;
    (void)status;
    status = (uint16_t)(0x3U);
    return;
}

/* ============================================================================
 * 8550:0000 (phys 0x85500..0x85558, size=89B)
 * Graticule grid helper: process
 * ============================================================================ */
uint16_t graticule_grid_process(void)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)cur_val; (void)slot_idx; (void)status;
    acc = param_tdr_cfg_set(0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(0x0U);
    acc = param_tdr_cfg_set(0U, 0x2U, frame_bp - 8, 0x1130U);
    slot_idx = (uint16_t)(0x1U);
    acc = param_tdr_cfg_set(0U, 0x3U, frame_bp - 4, 0x1130U);
    status = (uint16_t)(0x1U);
    acc = param_tdr_cfg_set(0U, 0x1U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8557:0000 (phys 0x85570..0x855B4, size=69B)
 * Executive command opcode 118 handler: Graticule tick-mark helper (process)
 * ============================================================================ */
uint16_t exec_cmd_118_graticule_tick_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8557U;
    (void)msg_off; (void)msg_seg; (void)status;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    status = (uint16_t)(acc);
    acc = param_tdr_units_set(0U, 0x1U, frame_bp - 2, 0x1130U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0025:;
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_003f; }
    acc = param_channel_cfg_set(src_reg, 0x25U, frame_bp - 2, 0x1130U);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0025;
L_003f:;
    return acc;
}

/* ============================================================================
 * 8557:0045 (phys 0x855B5..0x855D6, size=34B)
 * Executive command opcode 119 handler: Graticule tick-mark helper (get_state)
 * ============================================================================ */
uint16_t exec_cmd_119_graticule_tick_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_units_set(0U, 0x2U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8557:0067 (phys 0x855D7..0x855F8, size=34B)
 * Executive command opcode 120 handler: Graticule tick-mark helper (get_state)
 * ============================================================================ */
uint16_t exec_cmd_120_graticule_tick_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_units_set(0U, 0x3U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8557:0089 (phys 0x855F9..0x85688, size=144B)
 * Executive command opcode 123 handler: Graticule tick-mark helper (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_123_graticule_tick_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, frame_bp = 0U, ext_seg = 0x8557U;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)cur_val; (void)limit_val; (void)slot_idx; (void)step_cnt; (void)tmp_val;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C34U));
    acc = (uint16_t)((acc) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 8))));
    status = (uint16_t)(acc);
    if ((int16_t)(status) <= (int16_t)(0x64U)) { goto L_00af; }
    status = (uint16_t)(0x64U);
    goto L_00ba;
L_00af:;
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_00ba; }
    status = (uint16_t)(0x0U);
L_00ba:;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(0xF004U);
    limit_val = (uint16_t)(0x5U);
    tmp_val = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
    acc = (uint16_t)(status);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x216))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    { int16_t divisor = (int16_t)(mem_rd16(0x8557U, (uint16_t)(0x218))); if (divisor != 0) { int32_t numer = ((int32_t)(int16_t)data_reg << 16) | acc; acc = (uint16_t)(numer / divisor); data_reg = (uint16_t)(numer % divisor); } }
    slot_idx = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0xe, 0x1130U, 0xCU, 0x1U);
    acc = param_tdr_units_set(acc, 0U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8557:0119 (phys 0x85689..0x8577D, size=245B)
 * Executive command opcode 124 handler: Graticule tick-mark helper (ipc_send)
 * ============================================================================ */
uint16_t exec_cmd_124_graticule_tick_ipc_send(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8557U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = (double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x218)));
    cmp_lhs = (((double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x218)))) < (fp_val)) ? 0U : ((((double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x218)))) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_015a; }
    acc = rom_report_instrument_error(5U, 0x13A0U, acc, 0U, acc, 0xFFFFU);
    fp_acc = (double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x218)));
    goto L_0180;
L_015a:;
    fp_acc = 0.0;
    cmp_lhs = ((0.0) < (fp_val)) ? 0U : (((0.0) > (fp_val)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0184; }
    acc = rom_report_instrument_error(5U, 0x13A0U, acc, 0U, acc, 0xFFFFU);
    fp_acc = 0.0;
L_0180:;
    fp_val = (fp_acc);
L_0184:;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0010U));
    attr_val = (uint16_t)(acc);
    step_cnt = (uint16_t)(0xF004U);
    limit_val = (uint16_t)(0x5U);
    tmp_val = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
    fp_acc = (double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x218)));
    fp_scale = ((double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x218))));
    fp_acc = (double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x216)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x8557U, (uint16_t)(0x216))) * fp_val);
    fp_acc = (fp_acc / fp_scale);
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    slot_idx = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x16, 0x1130U, 0xCU, 0x1U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
    acc = param_tdr_units_set(acc, 0U, frame_bp - 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:0000 (phys 0x85790..0x8581A, size=139B)
 * Executive command opcode 34 handler: Display list manager (process)
 * ============================================================================ */
uint16_t exec_cmd_034_disp_list_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8579U;
    (void)msg_off; (void)msg_seg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0xc)));
    status = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(mem_rd16(0x8579U, (uint16_t)(0x720)))) { goto L_0037; }
    acc = (uint16_t)(mem_rd16(0x8579U, (uint16_t)(0x720)));
L_001d:;
    status = (uint16_t)(acc);
    acc = rom_report_instrument_error(5U, 0x1397U, acc, 0U, acc, 0xFFFFU);
    goto L_0074;
L_0037:;
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(0x8579U, (uint16_t)(0x730)))) { goto L_0048; }
    acc = (uint16_t)(mem_rd16(0x8579U, (uint16_t)(0x730)));
    goto L_001d;
L_0048:;
    slot_idx = (uint16_t)(0x0U);
L_004d:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x9U)) { goto L_0067; }
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(status);
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(0x8579U, (uint16_t)(dst_reg + 0x720)))) { goto L_0067; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_004d;
L_0067:;
    dst_reg = (uint16_t)(slot_idx);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8579U, (uint16_t)(dst_reg + 0x720)));
    status = (uint16_t)(acc);
L_0074:;
    acc = param_tdr_cal_set(acc, 0U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:008B (phys 0x8581B..0x85880, size=102B)
 * Executive command opcode 35 handler: Display list manager (process)
 * ============================================================================ */
uint16_t exec_cmd_035_disp_list_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8579U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)msg_off; (void)msg_seg; (void)status;
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0093:;
    base_reg = (uint16_t)(src_reg);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C0AU));
    if ((uint16_t)(acc) <= (uint16_t)(mem_rd16(0x8579U, (uint16_t)(base_reg + 0x720)))) { goto L_00ad; }
    if ((int16_t)(src_reg) >= (int16_t)(0x8U)) { goto L_00ad; }
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0093;
L_00ad:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    src_reg = (uint16_t)((src_reg) + (mem_rd16(data_seg, (uint16_t)(dst_reg + 8))));
    acc = (uint16_t)(src_reg);
    if ((int16_t)(acc) <= (int16_t)(0x8U)) { goto L_00bf; }
    src_reg = (uint16_t)(0x8U);
    goto L_00c5;
L_00bf:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_00c5; }
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_00c5:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0x8579U, (uint16_t)(dst_reg + 0x720)));
    status = (uint16_t)(acc);
    if ((acc) == (mem_rd16(0x3C00U, 0x1C0AU))) { goto L_00eb; }
    acc = param_tdr_cal_set(acc, 0U, frame_bp - 2, 0x1130U);
L_00eb:;
    return acc;
}

/* ============================================================================
 * 8579:00F1 (phys 0x85881..0x85889, size=9B)
 * Executive command opcode 36 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_036_disp_list_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * 8579:00FA (phys 0x8588A..0x85892, size=9B)
 * Executive command opcode 37 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_037_disp_list_get_state(void)
{
    uint16_t acc = 0U;
    return acc;
}

/* ============================================================================
 * 8579:0103 (phys 0x85893..0x858B4, size=34B)
 * Executive command opcode 38 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_038_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_cal_set(0U, 0x8U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8579:0125 (phys 0x858B5..0x858E8, size=52B)
 * Executive command opcode 39 handler: Display list manager (process)
 * ============================================================================ */
uint16_t exec_cmd_039_disp_list_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    if ((mem_rd16(0x3C00U, 0x1C26U)) != (0x0U)) { goto L_013f; }
    status = (uint16_t)(0x1U);
L_013f:;
    acc = param_tdr_cal_set(0U, 0x8U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:0159 (phys 0x858E9..0x8595B, size=115B)
 * Executive command opcode 40 handler: Display list manager (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_040_disp_list_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8579U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6bc))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6bc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0185; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6bc)));
    goto L_0199;
L_0185:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6c4))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6c4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_01b2; }
    fp_acc = 0.0;
L_0199:;
    fp_val = (fp_acc);
    acc = rom_report_instrument_error(5U, 0x1399U, acc, 0U, acc, 0xFFFFU);
L_01b2:;
    acc = param_tdr_cal_set(0U, 0x5U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:01CC (phys 0x8595C..0x85A04, size=169B)
 * Executive command opcode 41 handler: Display list manager (fpu_scale)
 * ============================================================================ */
uint16_t exec_cmd_041_disp_list_fpu_scale(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8579U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(0x1C1AU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x1C1AU);
    fp_val = (mem_fpu_rd64(0x3C00U, 0x1C1AU));
    acc = (uint16_t)(mem_rd16(0x265EU, 0x00E2U));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_01f3; }
    if ((acc) == (0x2U)) { goto L_0202; }
    goto L_0217;
L_01f3:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6d4))));
    goto L_020f;
L_0202:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = (double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    fp_acc = ((double)(int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8))) * mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6dc))));
L_020f:;
    fp_acc = (fp_acc + fp_val);
    fp_val = (fp_acc);
L_0217:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6bc))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6bc))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0230; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6bc)));
    goto L_0244;
L_0230:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6c4))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6c4))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0248; }
    fp_acc = 0.0;
L_0244:;
    fp_val = (fp_acc);
L_0248:;
    dst_reg = (uint16_t)(0x1C1AU);
    data_seg = 0x3C00U;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64(0x3C00U, 0x1C1AU))) ? 0U : (((fp_val) > (mem_fpu_rd64(0x3C00U, 0x1C1AU))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) == (cmp_rhs)) { goto L_026f; }
    acc = param_tdr_cal_set(0U, 0x5U, frame_bp - 8, 0x1130U);
L_026f:;
    return acc;
}

/* ============================================================================
 * 8579:0275 (phys 0x85A05..0x85A26, size=34B)
 * Executive command opcode 42 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_042_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_cal_set(0U, 0x1U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8579:0297 (phys 0x85A27..0x85A5A, size=52B)
 * Executive command opcode 43 handler: Display list manager (process)
 * ============================================================================ */
uint16_t exec_cmd_043_disp_list_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x0U);
    if ((mem_rd16(0x3C00U, 0x1C0CU)) != (0x0U)) { goto L_02b1; }
    status = (uint16_t)(0x1U);
L_02b1:;
    acc = param_tdr_cal_set(0U, 0x1U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:02CB (phys 0x85A5B..0x85A7C, size=34B)
 * Executive command opcode 44 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_044_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_cal_set(0U, 0x6U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8579:02ED (phys 0x85A7D..0x85ACA, size=78B)
 * Executive command opcode 45 handler: Display list manager (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_045_disp_list_dispatch(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    (void)status;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C22U));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_030e; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_030e;
    case 1U: goto L_0315;
    case 2U: goto L_031c;
    default: break;
    }
L_030e:;
    status = (uint16_t)(0x1U);
    goto L_0321;
L_0315:;
    status = (uint16_t)(0x2U);
    goto L_0321;
L_031c:;
    status = (uint16_t)(0x0U);
L_0321:;
    acc = param_tdr_cal_set(0U, 0x6U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:033B (phys 0x85ACB..0x85AEC, size=34B)
 * Executive command opcode 46 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_046_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_cal_set(0U, 0x3U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8579:035D (phys 0x85AED..0x85B3A, size=78B)
 * Executive command opcode 47 handler: Display list manager (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_047_disp_list_dispatch(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, frame_bp = 0U;
    (void)status;
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C16U));
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_038c; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_037e;
    case 1U: goto L_0385;
    case 2U: goto L_038c;
    default: break;
    }
L_037e:;
    status = (uint16_t)(0x1U);
    goto L_0391;
L_0385:;
    status = (uint16_t)(0x2U);
    goto L_0391;
L_038c:;
    status = (uint16_t)(0x0U);
L_0391:;
    acc = param_tdr_cal_set(0U, 0x3U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:03AB (phys 0x85B3B..0x85C60, size=294B)
 * Executive command opcode 48 handler: Display list manager (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_048_disp_list_fpu_compare(uint16_t msg_off, uint16_t msg_seg)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8579U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)msg_seg; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x10))));
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_03ed; }
    acc = rom_report_instrument_error(5U, 0x1398U, acc, 0U, acc, 0xFFFFU);
L_03e4:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0)));
    goto L_04b3;
L_03ed:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_043d; }
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f8))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_043d; }
    acc = rom_report_instrument_error(5U, 0x1398U, acc, 0U, acc, 0xFFFFU);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x700))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x700))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) < (uint16_t)(cmp_rhs)) { goto L_03e4; }
L_0435:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f8)));
    goto L_04b3;
L_043d:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f8))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f8))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_0487; }
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x708))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x708))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0487; }
    acc = rom_report_instrument_error(5U, 0x1398U, acc, 0U, acc, 0xFFFFU);
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x710))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x710))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_04ad; }
    goto L_0435;
L_0487:;
    fp_acc = fp_val;
    cmp_lhs = ((fp_val) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x708))))) ? 0U : (((fp_val) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x708))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_04b7; }
    acc = rom_report_instrument_error(5U, 0x1398U, acc, 0U, acc, 0xFFFFU);
L_04ad:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x708)));
L_04b3:;
    fp_val = (fp_acc);
L_04b7:;
    acc = param_tdr_cal_set(0U, 0x2U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:04D1 (phys 0x85C61..0x85CC6, size=102B)
 * Executive command opcode 49 handler: Display list manager (fpu_compare)
 * ============================================================================ */
uint16_t exec_cmd_049_disp_list_fpu_compare(void)
{
    double fp_val = 0.0;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x8579U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)fp_tmp; (void)dst_reg; (void)data_seg;
    dst_reg = (uint16_t)(0x1C0EU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x1C0EU);
    cmp_lhs = ((mem_fpu_rd64(0x3C00U, 0x1C0EU)) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x700))))) ? 0U : (((mem_fpu_rd64(0x3C00U, 0x1C0EU)) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x700))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_04f6; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f8)));
    goto L_0519;
L_04f6:;
    dst_reg = (uint16_t)(0x1C0EU);
    data_seg = 0x3C00U;
    fp_acc = mem_fpu_rd64(0x3C00U, 0x1C0EU);
    cmp_lhs = ((mem_fpu_rd64(0x3C00U, 0x1C0EU)) < (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x710))))) ? 0U : (((mem_fpu_rd64(0x3C00U, 0x1C0EU)) > (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x710))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_0513; }
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x708)));
    goto L_0519;
L_0513:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0)));
L_0519:;
    fp_val = (fp_acc);
    acc = param_tdr_cal_set(0U, 0x2U, frame_bp - 8, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:0537 (phys 0x85CC7..0x85CE8, size=34B)
 * Executive command opcode 50 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_050_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_cal_set(0U, 0x4U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8579:0559 (phys 0x85CE9..0x85D1E, size=54B)
 * Executive command opcode 51 handler: Display list manager (process)
 * ============================================================================ */
uint16_t exec_cmd_051_disp_list_process(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)status;
    status = (uint16_t)(0x1U);
    acc = (uint16_t)(mem_rd16(0x3C00U, 0x1C18U));
    if ((acc) != (0x1U)) { goto L_0575; }
    status = (uint16_t)(0x0U);
L_0575:;
    acc = param_tdr_cal_set(0U, 0x4U, frame_bp - 2, 0x1130U);
    return acc;
}

/* ============================================================================
 * 8579:058F (phys 0x85D1F..0x85D40, size=34B)
 * Executive command opcode 63 handler: Display list manager (get_state)
 * ============================================================================ */
uint16_t exec_cmd_063_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(msg_off);
    acc = (uint16_t)((acc) + (0x8U));
    acc = param_tdr_cal_set(0U, 0x9U, acc, msg_seg);
    return acc;
}

/* ============================================================================
 * 8579:05B1 (phys 0x85D41..0x85E42, size=258B)
 * Initialize display list descriptor structures
 * ============================================================================ */
void display_list_init(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)cur_val; (void)fp_scale; (void)fp_val; (void)limit_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_acc; (void)fp_tmp;
    status = (uint16_t)(0x2580U);
    acc = param_tdr_cal_set(acc, 0U, frame_bp - 2, 0x1130U);
    slot_idx = (uint16_t)(0x1U);
    acc = param_tdr_cal_set(0U, 0x1U, frame_bp - 4, 0x1130U);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(0x8579U, (uint16_t)(0x6f0))));
    acc = param_tdr_cal_set(0U, 0x2U, frame_bp - 0xc, 0x1130U);
    cur_val = (uint16_t)(0x0U);
    acc = param_tdr_cal_set(0U, 0x3U, frame_bp - 0xe, 0x1130U);
    tmp_val = (uint16_t)(0x1U);
    acc = param_tdr_cal_set(0U, 0x4U, frame_bp - 0x10, 0x1130U);
    fp_acc = 0.0;
    fp_scale = (0.0);
    acc = param_tdr_cal_set(0U, 0x5U, frame_bp - 0x18, 0x1130U);
    limit_val = (uint16_t)(0x1U);
    acc = param_tdr_cal_set(0U, 0x6U, frame_bp - 0x1a, 0x1130U);
    step_cnt = (uint16_t)(0x1U);
    acc = param_tdr_cal_set(0U, 0x8U, frame_bp - 0x1c, 0x1130U);
    attr_val = (uint16_t)(0x2U);
    acc = param_tdr_cal_set(0U, 0x9U, frame_bp - 0x1e, 0x1130U);
    mem_wr16(0x265EU, 0x00DEU, (uint16_t)(0x0U));
    mem_wr16(0x265EU, 0x00E2U, (uint16_t)(0x0U));
    return;
}

/* ============================================================================
 * 85ED:0000 (phys 0x85ED0..0x85EEE, size=31B)
 * Executive command opcode 135 handler: Display element renderer (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_135_disp_elem_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = disp_elem_process_5(msg_off, msg_seg, 0x17U, acc, 0U);
    return acc;
}

/* ============================================================================
 * 85ED:001F (phys 0x85EEF..0x85F10, size=34B)
 * Executive command opcode 136 handler: Display element renderer (get_state)
 * ============================================================================ */
uint16_t exec_cmd_136_disp_elem_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = disp_elem_process_5(msg_off, msg_seg, 0x3BU, 0U, 0x1U);
    return acc;
}

/* ============================================================================
 * 85ED:0041 (phys 0x85F11..0x85F32, size=34B)
 * Executive command opcode 137 handler: Display element renderer (get_state)
 * ============================================================================ */
uint16_t exec_cmd_137_disp_elem_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = disp_elem_process_5(msg_off, msg_seg, 0x3BU, 0U, 0x2U);
    return acc;
}

/* ============================================================================
 * 85ED:0063 (phys 0x85F33..0x85F9B, size=105B)
 * Executive command opcode 138 handler: Display element renderer (dispatch)
 * ============================================================================ */
uint16_t exec_cmd_138_disp_elem_dispatch(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)msg_off; (void)fp_acc; (void)fp_tmp;
    acc = disp_elem_process_5(msg_seg, 0xCU, 0x1U, 0x3U, 0U);
    acc = rom_sub_F74C_0086(1U, 0x3U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = rom_sub_F74C_0086(1U, 0x4U);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x582)))) { goto L_00c8; }
    acc = rom_sub_F74C_0086(1U, 0x3U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    fp_acc = (double)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x582)));
    acc = rom_fpu_check_exception(0U);
    acc = disp_elem_process_3(0U, 0U, 0U, 0U);
L_00c8:;
    return acc;
}

/* ============================================================================
 * 85ED:00CC (phys 0x85F9C..0x85FCF, size=52B)
 * Executive command opcode 139 handler: Display element renderer (process)
 * ============================================================================ */
uint16_t exec_cmd_139_disp_elem_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U, dst_reg = 0U;
    acc = rom_sub_F74C_0086(1U, 0x3U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = disp_elem_process_5(msg_off, msg_seg, mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x582)), 0x1U, 0x4U);
    return acc;
}

/* ============================================================================
 * 85ED:0100 (phys 0x85FD0..0x85FF1, size=34B)
 * Executive command opcode 140 handler: Display element renderer (get_state)
 * ============================================================================ */
uint16_t exec_cmd_140_disp_elem_get_state(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t acc = 0U;
    acc = disp_elem_process_5(msg_off, msg_seg, 0x63U, 0U, 0x5U);
    return acc;
}

/* ============================================================================
 * 85ED:0122 (phys 0x85FF2..0x860D5, size=228B)
 * Executive command opcode 141 handler: Display element renderer (process)
 * ============================================================================ */
uint16_t exec_cmd_141_disp_elem_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t cur_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU, ext_seg = 0x85EDU;
    (void)msg_off; (void)msg_seg;
    status = (uint16_t)(0xFFFFU);
    slot_idx = (uint16_t)(0xFFFFU);
    cur_val = (uint16_t)(0xFFFFU);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x1c) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 2), (uint8_t)(0x0U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 5), (uint8_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = rom_sub_F818_0000(2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    acc = (uint16_t)((acc) + (0x3U));
    acc = rom_sub_F818_0000(2U, acc, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    acc = (uint16_t)((acc) + (0x6U));
    acc = rom_sub_F818_0000(2U, acc, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    cur_val = (uint16_t)(acc);
    if ((int16_t)(status) > (int16_t)(0x17U)) { goto L_01b0; }
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_01b0; }
    if ((int16_t)(slot_idx) > (int16_t)(0x3BU)) { goto L_01b0; }
    if ((int16_t)(slot_idx) < (int16_t)(0x0U)) { goto L_01b0; }
    if ((int16_t)(cur_val) > (int16_t)(0x3BU)) { goto L_01b0; }
    if ((int16_t)(cur_val) >= (int16_t)(0x0U)) { goto L_01c7; }
L_01b0:;
    acc = rom_report_instrument_error(5U, 0x109U, acc, 0U, acc, 0xFFFFU);
    goto L_0200;
L_01c7:;
    acc = param_graticule_set(acc, 0U, frame_bp - 2, 0x1130U);
    acc = param_graticule_set(0U, 0x1U, frame_bp - 4, 0x1130U);
    acc = param_graticule_set(0U, 0x2U, frame_bp - 6, 0x1130U);
L_0200:;
    return acc;
}

/* ============================================================================
 * 85ED:0206 (phys 0x860D6..0x861E6, size=273B)
 * Executive command opcode 142 handler: Display element renderer (process)
 * ============================================================================ */
uint16_t exec_cmd_142_disp_elem_process(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU, ext_seg = 0x85EDU;
    (void)msg_off; (void)msg_seg; (void)attr_val; (void)flags; (void)limit_val;
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg + 0x1c) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 2), (uint8_t)(0x0U));
    mem_wr8(data_seg, (uint16_t)(dst_reg + 6), (uint8_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = rom_sub_F818_0000(2U, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)), mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    slot_idx = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1c)));
    acc = (uint16_t)((acc) + (0x7U));
    acc = rom_sub_F818_0000(2U, acc, mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1e)));
    cur_val = (uint16_t)(acc);
    limit_val = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0x0U);
L_0252:;
    if ((int16_t)(tmp_val) >= (int16_t)(0x3U)) { goto L_0287; }
    acc = (uint16_t)(frame_bp);
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) + (tmp_val));
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    dst_reg = (uint16_t)(tmp_val);
    dst_reg = (uint16_t)((dst_reg) + (0x3U));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1c))));
    data_seg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg + 0x1e)));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    acc = (uint16_t)((acc) & (0x5FU));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0xe), (uint8_t)((uint8_t)(acc & 0xFFU)));
    tmp_val = (uint16_t)((tmp_val) + 1U);
    goto L_0252;
L_0287:;
    acc = disp_elem_eval(frame_bp - 0xe, 0x1130U);
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x1U)) { goto L_02be; }
    if ((int16_t)(slot_idx) < (int16_t)(0x1U)) { goto L_02be; }
    dst_reg = (uint16_t)(status);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(slot_idx);
    if ((int16_t)(acc) > (int16_t)(mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x582)))) { goto L_02be; }
    if ((int16_t)(cur_val) < (int16_t)(0x0U)) { goto L_02be; }
    if ((int16_t)(cur_val) <= (int16_t)(0x63U)) { goto L_02d5; }
L_02be:;
    acc = rom_report_instrument_error(5U, 0x109U, acc, 0U, acc, 0xFFFFU);
    goto L_0311;
L_02d5:;
    acc = param_graticule_set(0U, 0x3U, frame_bp - 2, 0x1130U);
    acc = param_graticule_set(0U, 0x4U, frame_bp - 4, 0x1130U);
    acc = param_graticule_set(0U, 0x5U, frame_bp - 6, 0x1130U);
L_0311:;
    return acc;
}

/* ============================================================================
 * 85ED:0317 (phys 0x861E7..0x86211, size=43B)
 * Executive command opcode 143 handler: Display element renderer (get_state)
 * ============================================================================ */
uint16_t exec_cmd_143_disp_elem_get_state(void)
{
    uint16_t acc = 0U;
    acc = rom_sub_F74C_0086(1U, 0x4U);
    acc = rom_fpu_load_i16(1U, acc);
    acc = rom_fpu_check_exception(0U);
    acc = disp_elem_process_3(0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * 85ED:0342 (phys 0x86212..0x8622F, size=30B)
 * Display element renderer: get_state
 * ============================================================================ */
uint16_t disp_elem_get_state(uint16_t win_id)
{
    uint16_t acc = 0U, frame_bp = 0U;
    (void)win_id;
    acc = disp_elem_fpu_calc_2(0x17U, acc, 0U, frame_bp + 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 85ED:0360 (phys 0x86230..0x86250, size=33B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process(uint16_t win_id)
{
    uint16_t acc = 0U, frame_bp = 0U;
    (void)win_id;
    acc = disp_elem_fpu_calc_2(0x3BU, 0U, 0x1U, frame_bp + 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 85ED:0381 (phys 0x86251..0x86271, size=33B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_2(uint16_t win_id)
{
    uint16_t acc = 0U, frame_bp = 0U;
    (void)win_id;
    acc = disp_elem_fpu_calc_2(0x3BU, 0U, 0x2U, frame_bp + 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 85ED:03A2 (phys 0x86272..0x862D9, size=104B)
 * Display element renderer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t disp_elem_fpu_calc(uint16_t wfm_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)wfm_id; (void)fp_acc; (void)fp_tmp;
    acc = disp_elem_fpu_calc_2(0xCU, 0x1U, 0x3U, frame_bp + 0xa, 0x1130U);
    acc = rom_sub_F74C_0086(1U, 0x3U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = rom_sub_F74C_0086(1U, 0x4U);
    if ((int16_t)(acc) <= (int16_t)(mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x582)))) { goto L_0406; }
    acc = rom_sub_F74C_0086(1U, 0x3U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    fp_acc = (double)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x582)));
    acc = rom_fpu_check_exception(0U);
    acc = disp_elem_process_3(0U, 0U, 0U, 0U);
L_0406:;
    return acc;
}

/* ============================================================================
 * 85ED:040A (phys 0x862DA..0x8630C, size=51B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)win_id; (void)elem_id; (void)pos_x; (void)pos_y;
    acc = rom_sub_F74C_0086(1U, 0x3U);
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = disp_elem_fpu_calc_2(mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x582)), 0x1U, 0x4U, frame_bp + 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 85ED:043D (phys 0x8630D..0x8632D, size=33B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_4(uint16_t win_id)
{
    uint16_t acc = 0U, frame_bp = 0U;
    (void)win_id;
    acc = disp_elem_fpu_calc_2(0x63U, 0U, 0x5U, frame_bp + 0xa, 0x1130U);
    return acc;
}

/* ============================================================================
 * 85ED:045E (phys 0x8632E..0x86386, size=89B)
 * Display element renderer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t disp_elem_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)sample_cnt; (void)scale_idx; (void)fp_acc; (void)fp_tmp;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg)));
    acc = rom_fpu_check_exception(1U, acc);
    acc = rom_fpu_round_to_int16(0U);
    status = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(buf_off)) { goto L_0484; }
    if ((int16_t)(acc) <= (int16_t)(wfm_id)) { goto L_049b; }
L_0484:;
    acc = rom_report_instrument_error(5U, 0x109U, acc, 0U, acc, 0xFFFFU);
    goto L_04b1;
L_049b:;
    acc = param_graticule_set(0U, buf_seg, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
L_04b1:;
    return acc;
}

/* ============================================================================
 * 85ED:04B7 (phys 0x86387..0x863DC, size=86B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_5(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    (void)win_id; (void)elem_id;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 8)));
    slot_idx = (uint16_t)(acc);
    acc = rom_sub_F74C_0086(1U, attr_val);
    acc = (uint16_t)((acc) + (slot_idx));
    status = (uint16_t)(acc);
    if ((int16_t)(acc) >= (int16_t)(pos_y)) { goto L_04e3; }
    acc = (uint16_t)(pos_x);
    goto L_04ee;
L_04e3:;
    acc = (uint16_t)(status);
    if ((int16_t)(acc) <= (int16_t)(pos_x)) { goto L_04f1; }
    acc = (uint16_t)(pos_y);
L_04ee:;
    status = (uint16_t)(acc);
L_04f1:;
    acc = param_graticule_set(0U, attr_val, frame_bp - 2, 0x1130U);
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 85ED:050D (phys 0x863DD..0x86421, size=69B)
 * Display element renderer: eval
 * ============================================================================ */
uint16_t disp_elem_eval(uint16_t win_id, uint16_t elem_id)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    status = (uint16_t)(0x0U);
L_0518:;
    if ((int16_t)(status) >= (int16_t)(0xCU)) { goto L_0549; }
    acc = (uint16_t)(status);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (0x552U));
    acc = rom_sub_F98B_0050(4U, win_id, elem_id, acc, 0x85EDU);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0544; }
    acc = (uint16_t)(status);
    acc = (uint16_t)((acc) + 1U);
    goto L_054c;
L_0544:;
    status = (uint16_t)((status) + 1U);
    goto L_0518;
L_0549:;
    acc = (uint16_t)(0xFFFFU);
L_054c:;
    return acc;
}

/* ============================================================================
 * 85ED:05A0 (phys 0x86470..0x864C4, size=85B)
 * Display element renderer: eval
 * ============================================================================ */
uint16_t disp_elem_eval_2(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    acc = (uint16_t)(pos_x);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_05ec; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    data_seg = (uint16_t)(0U);
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(src_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(src_reg))) + ((uint8_t)((data_reg >> 8) & 0xFFU))));
    cnt_reg = (uint16_t)((cnt_reg & 0x00FFU) | (((uint16_t)(((uint8_t)((cnt_reg >> 8) & 0xFFU)) + ((uint8_t)(acc & 0xFFU))) & 0xFFU) << 8));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    goto L_05e7;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    status = (uint16_t)(0x0U);
    goto L_05ec;
    acc = rom_str_copy(4U, win_id, elem_id, 0xBCU, 0x85EDU);
L_05e7:;
    status = (uint16_t)(0x1U);
L_05ec:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 85ED:05F5 (phys 0x864C5..0x8652B, size=103B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_6(void)
{
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    (void)src_reg; (void)dst_reg; (void)frame_bp;
    acc = ui_notify_init_fields(0x28U, 0xB0U, 0x9U, 0xBU, 0U, 0x9U, 0U, 0xFU);
    frame_bp = (uint16_t)(0x10U);
    dst_reg = (uint16_t)(0x2U);
    src_reg = (uint16_t)(0x0U);
    return acc;
}

/* ============================================================================
 * 85ED:0660 (phys 0x86530..0x8658E, size=95B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_7(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U;
    acc = param_scale_engine_get(mem_rd16(0x7E05U, 0x8285U), 0x6U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_0697; }
    acc = readout_volt_format_str(win_id, elem_id, pos_x);
    goto L_06b9;
L_0697:;
    dst_reg = (uint16_t)(pos_x);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = rom_str_copy(4U, win_id, elem_id, mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x3ec)), mem_rd16(0x85EDU, (uint16_t)(dst_reg + 0x3ee)));
    acc = (uint16_t)(0x1U);
L_06b9:;
    return acc;
}

/* ============================================================================
 * 85ED:06BF (phys 0x8658F..0x865D9, size=75B)
 * Display element renderer: eval
 * ============================================================================ */
uint16_t disp_elem_eval_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)base_reg;
    acc = (uint16_t)(pos_x);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_0701; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_06d8; }
L_06d8:;
    { uint16_t swap_tmp = (uint16_t)(src_reg); src_reg = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_wr8(0x1130U, (uint16_t)(frame_bp + 0xe00), (uint8_t)((mem_rd8(0x1130U, (uint16_t)(frame_bp + 0xe00))) + ((uint8_t)(data_reg & 0xFFU))));
    acc = rom_str_copy(3U, win_id, elem_id, 0x404U);
    status = (uint16_t)(0x1U);
    goto L_0701;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    status = (uint16_t)(0x0U);
L_0701:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 85ED:070A (phys 0x865DA..0x86624, size=75B)
 * Display element renderer: eval
 * ============================================================================ */
uint16_t disp_elem_eval_4(uint16_t win_id, uint16_t elem_id, uint16_t pos_x)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    acc = (uint16_t)(pos_x);
    if ((uint16_t)(acc) > (uint16_t)(0x2U)) { goto L_074c; }
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    mem_wr16(data_seg, (uint16_t)(base_reg + src_reg), (uint16_t)(0xE1U));
    if (--cnt_reg != 0U) { goto L_0727; }
L_0727:;
    acc = rom_str_copy(4U, win_id, elem_id, 0x406U, 0x85EDU);
    status = (uint16_t)(0x1U);
    goto L_074c;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    status = (uint16_t)(0x0U);
L_074c:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * 85ED:0755 (phys 0x86625..0x866E7, size=195B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_8(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    (void)data_reg;
    acc = param_trace_state_get(mem_rd16(0x7E05U, 0x8285U), 0x3U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0783; }
    acc = ui_menu_update_param();
    goto L_0812;
L_0783:;
    acc = (uint16_t)(mem_rd16(0x0003U, 0xB82BU));
    if ((acc) != (0xDU)) { goto L_0795; }
    if ((acc) == (0x2U)) { goto L_0812; }
L_0795:;
    acc = (uint16_t)(mem_rd16(0x7E05U, 0x8285U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3ea))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x85EDU, (uint16_t)(0x3e6))));
    data_seg = (uint16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3e8)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    status = (uint16_t)(acc);
    acc = ui_notify_init_fields(0x39U, 0x112U, 0x21U, 0x15U, status, 0x21U, status, 0x1AU);
L_0812:;
    return acc;
}

/* ============================================================================
 * 85ED:0818 (phys 0x866E8..0x86797, size=176B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_9(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    (void)data_reg;
    acc = param_trace_state_get(mem_rd16(0x7E05U, 0x8285U), 0x3U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_0845; }
    acc = ui_menu_update_param();
    goto L_08c2;
L_0845:;
    acc = (uint16_t)(mem_rd16(0x7E05U, 0x8285U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3ea))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x85EDU, (uint16_t)(0x3e6))));
    data_seg = (uint16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3e8)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    status = (uint16_t)(acc);
    acc = ui_notify_init_fields(0x39U, 0x112U, 0x21U, 0x15U, status, 0x21U, status, 0x1AU);
L_08c2:;
    return acc;
}

/* ============================================================================
 * 85ED:08C8 (phys 0x86798..0x86847, size=176B)
 * Display element renderer: process
 * ============================================================================ */
uint16_t disp_elem_process_10(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    (void)data_reg;
    acc = param_trace_state_get(mem_rd16(0x7E05U, 0x8285U), 0x3U, frame_bp - 4, 0x1130U);
    if ((slot_idx) != (0x0U)) { goto L_08f5; }
    acc = ui_menu_update_param();
    goto L_0972;
L_08f5:;
    acc = (uint16_t)(mem_rd16(0x7E05U, 0x8285U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3ea))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x85EDU, (uint16_t)(0x3e6))));
    data_seg = (uint16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3e8)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    status = (uint16_t)(acc);
    acc = ui_notify_init_fields(0x39U, 0x112U, 0x21U, 0x15U, status, 0x21U, status, 0x1AU);
L_0972:;
    return acc;
}

/* ============================================================================
 * 85ED:0978 (phys 0x86848..0x86889, size=66B)
 * Display element renderer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t disp_elem_fpu_calc_3(uint16_t wfm_id)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x7E05U, 0x8285U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3ea))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x85EDU, (uint16_t)(0x3e6))));
    data_seg = (uint16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3e8)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    acc = (uint16_t)((acc) + 1U);
    status = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    acc = exec_cmd_275_wfm_scale_fpu_fpu_compare(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * 85ED:09BA (phys 0x8688A..0x868CB, size=66B)
 * Display element renderer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t disp_elem_fpu_calc_4(uint16_t wfm_id)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x7E05U, 0x8285U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3ea))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x85EDU, (uint16_t)(0x3e6))));
    data_seg = (uint16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3e8)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    acc = (uint16_t)((acc) + 1U);
    status = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    acc = exec_cmd_293_wfm_scale_fpu_fpu_compare(frame_bp - 0x22, 0x1130U);
    return acc;
}

/* ============================================================================
 * 85ED:09FC (phys 0x868CC..0x8690D, size=66B)
 * Display element renderer: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t disp_elem_fpu_calc_5(uint16_t wfm_id)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x85EDU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_val; (void)status; (void)fp_acc; (void)fp_tmp; (void)data_reg;
    acc = (uint16_t)(mem_rd16(0x7E05U, 0x8285U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3ea))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x85EDU, (uint16_t)(0x3e6))));
    data_seg = (uint16_t)(mem_rd16(0x85EDU, (uint16_t)(0x3e8)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x20)));
    acc = (uint16_t)((acc) + 1U);
    status = (uint16_t)(acc);
    fp_acc = (double)(int16_t)(wfm_id);
    fp_val = ((double)(int16_t)(wfm_id));
    acc = exec_cmd_278_wfm_scale_fpu_fpu_compare(frame_bp - 0x22, 0x1130U);
    return acc;
}
