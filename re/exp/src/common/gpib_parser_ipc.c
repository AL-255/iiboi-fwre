/**
 * @file gpib_parser_ipc.c
 * @brief Tektronix 11801 Executive Processor — GPIB/RS-232 Command Keyword
 *        Lookup, Instrument Error/Event Code Mapper, and IPC Message Bus.
 *
 * Common ROM segments:
 *   - 0xE0F00..0xE16A0 : DSM / Acquisition / TBC IPC message diagnostics
 *   - 0xE3200..0xE4B00 : Parameter label & instrument error message tables
 *   - 0xE63A           : Unified error/event code reporter (214 callers)
 *   - 0xE64C           : High-priority Real-Time Task T05 (priority 2)
 *   - 0xE70F           : Remote I/O command stream reader & timeout loop
 *   - 0xEC000..0xEFFFF : IEEE-488.2 / Tektronix 11801 keyword table (~400 tokens)
 *   - 0xEC40           : Binary-search keyword matcher (106+ callers)
 *   - 0xF2EB           : Inter-task / Inter-processor message queue layer
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

extern uint16_t str_len(const char *s);                     /* F98B:00E6 */
extern void     gpib_poll_status(void);                     /* F576:023B */
extern int      comm_rx_char(uint16_t a, uint16_t b, uint16_t c, uint16_t d); /* E6E8:0000 */
extern void     comm_flush_tx(void);                        /* E70F:00A2 */

/* ============================================================================
 * 1. Unified Instrument Error / Event Code Reporter (E63A:0000)
 *    Called 214 times across Bank 1 & Common to log status/error codes into
 *    the instrument event queue (returned by GPIB `EVENT?` / `EVMSG?`).
 * ============================================================================ */
typedef struct {
    int16_t  event_code;    /* Normalized Tektronix 11801 event code */
    int16_t  sub_code;      /* Offset within 4000-series (0xCD) or 5000-series (0x226) */
    uint8_t  channel_id;
    uint16_t aux_param;
    uint8_t  severity;
} instrument_event_t;

extern void event_queue_enqueue(const instrument_event_t *ev);

/* report_instrument_error (E63A:0000) is defined in error_and_param_tables.c */

/* ============================================================================
 * 2. Remote Command Keyword Table (Common 0xEC000..0xEFFFF)
 *
 * Representative subset of the ~400 Tektronix 11801 GPIB / RS-232 command
 * headers and argument keywords stored alphabetically in Common ROM and
 * searched by EC40:0000 / EC40:00AB:
 *   ABBWFMPRE, ABORT, ABSLEVEL, ABSOLUTE, ABSTOUCH, ACCUMULATE, ACQNUM,
 *   ACQUISITION, ACTIVE, ADJTRACE, ALL, ALLFPS, ALLSTD, ALLSTO, ALLTRACE,
 *   ALL_WAVFRM, ALTERNATE, ALTINKJET, ASCII, ATTENUATION, AUTO, AUTOSET, AVG,
 *   BASELINE, BAUD, BCORRECTION, BINARY, BINHEX, BIT, BITMAP, BLOWBY, BOTH,
 *   BYPASSED, CALIBRATE, CCALCONSTANTS, CDELAY, CDSYNC, CENTER, CENTRONICS,
 *   CHKSM0, CLEAR, CMDERR, COLOR, COMPARE, CONDACQ, CONFIG, CONTINUOUS, ...,
 *   ZEROPOINT.
 * ============================================================================ */

/**
 * @brief comm_read_with_abort @ E70F:0000 (phys 0xE70F0, 162 B) — Blocking remote command char reader with abort check.
 *
 * Polls GPIB status (F576:023B), checks global Device Clear / Abort flag
 * (returns 3 on abort), and attempts to read the next byte via E6E8:0000.
 */
uint16_t comm_read_with_abort(uint16_t a, uint16_t b, uint16_t c, uint16_t d,
                              volatile int16_t *abort_flag,
                              volatile int16_t *dcl_flag,
                              volatile int16_t *tx_pending)
{
    for (;;) {
        gpib_poll_status();
        if (*dcl_flag != 0) {
            return 3; /* Aborted by GPIB DCL / SDC */
        }
        if (comm_rx_char(a, b, c, d) == 0) {
            return 0; /* Byte received */
        }
        if (*dcl_flag != 0) {
            return 3;
        }
        if (*abort_flag != 0) {
            return 1;
        }
        if (*tx_pending != 0) {
            comm_flush_tx();
        }
    }
}

/* ============================================================================
 * 3. Inter-Processor Subsystem IDs (Common 0xE0F80..0xE1010)
 *
 * The Executive communicates with up to 6 peer processors over the internal
 * instrument IPC bus:
 *   - DSY     : Display Subsystem (Intel 80186, dsy_80186.bin)
 *   - TBC     : Time Base Controller (Intel 80186, tbc_80186.bin)
 *   - MF ACQ  : Mainframe Acquisition MPU (Motorola 6809, acqm_6809.bin)
 *   - MUX A..D: Up to 4 Sampling Head / Multiplexer Acquisition MPUs
 * ============================================================================ */
typedef enum {
    IPC_NODE_MF_ACQ = 0,
    IPC_NODE_MUX_A  = 1,
    IPC_NODE_MUX_B  = 2,
    IPC_NODE_MUX_C  = 3,
    IPC_NODE_MUX_D  = 4,
    IPC_NODE_TBC    = 5,
    IPC_NODE_DSY    = 6
} ipc_node_id_t;


/* ============================================================================
 * Decompiled Common ROM Functions (92 functions)
 * Reconstructed from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief comm_read_nonspace_char @ E673:0000 (phys 0xE6730, 100 B, 39 insns)
 *        Read next non-whitespace character from remote I/O stream
 */
uint16_t comm_read_nonspace_char(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_b;
    dst = (uint16_t)(mem_read16(0xE673U, 0x6D0U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6D0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(1U, slot_a, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_003F; }
    acc = (uint16_t)(3U);
    goto L_005E;
L_003F:
    acc = (uint16_t)(0x4106U);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(0U));
    acc = (uint16_t)(8U);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(0U));
    mem_write16(seg_ds, dst, (uint16_t)(0xC007U));
    acc = (uint16_t)(acc - acc);
L_005E:
    return acc;
}

/**
 * @brief comm_read_delimited_token @ E673:0064 (phys 0xE6794, 191 B, 75 insns)
 *        Read delimited command token from remote I/O stream
 */
uint16_t comm_read_delimited_token(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    dst = (uint16_t)(mem_read16(0xE673U, 0x6D8U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6D8U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_004D; }
    acc = (uint16_t)comm_read_nonspace_char();
    if ((acc) == 0U) { goto L_0021; }
L_001B:
    acc = (uint16_t)(3U);
    goto L_00B9;
L_0021:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(1U, slot_a, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) != 0U) { goto L_001B; }
    acc = (uint16_t)(arg_a);
    dst = (uint16_t)(slot_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_00B7;
L_004D:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(2U, slot_a, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) != 0U) { goto L_001B; }
    dst = (uint16_t)(slot_a);
    seg_ds = seg_ds;
    slot_a = (uint16_t)(slot_a + 1U);
    acc = (uint16_t)(arg_a);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_a);
    slot_a = (uint16_t)(slot_a + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x0DU));
    acc = (uint16_t)comm_read_nonspace_char();
    if ((acc) != 0U) { goto L_001B; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(1U, slot_a, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_00B1; }
    goto L_001B;
L_00B1:
    dst = (uint16_t)(slot_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x0AU));
L_00B7:
    acc = (uint16_t)(acc - acc);
L_00B9:
    return acc;
}

/**
 * @brief comm_parse_command_line @ E673:0123 (phys 0xE6853, 1581 B, 339 insns)
 *        Parse incoming IEEE-488.2 / RS-232 command line and dispatch
 */
uint16_t comm_parse_command_line(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    bool carry_flag = false;
    (void)slot_c;
    (void)slot_i;
    (void)slot_l;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 5U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) { goto L_0018; }
    goto L_0302;
L_0018:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    acc = (uint16_t)(acc + 0x0504U + (uint16_t)carry_flag);
    cnt = (uint16_t)(cnt + data);
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + mem_read8(seg_ds, dst)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x50U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + base));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x2EU));
    acc = (uint16_t)(mem_read16(seg_ds, 0x6DCU));
    data = (uint16_t)(mem_read16(0xE673U, 0x6DEU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x6D0U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6D0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    base = (uint16_t)(mem_read16(0xE673U, 0x6D0U));
    seg_es = mem_read16(0xE673U, (uint16_t)(0x6D0U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0400U));
    acc = (uint16_t)(mem_read16(0xE673U, 0x6DCU));
    data = (uint16_t)(mem_read16(0xE673U, 0x6DEU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x6E0U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6E0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE673U, 0x6E8U));
    data = (uint16_t)(mem_read16(0xE673U, 0x6EAU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x6E4U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6E4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE673U, 0x6E8U));
    data = (uint16_t)(mem_read16(0xE673U, 0x6EAU));
    acc = (uint16_t)(acc + 0x0400U);
    dst = (uint16_t)(mem_read16(0xE673U, 0x6ECU));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6ECU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE673U, 0x6E8U));
    data = (uint16_t)(mem_read16(0xE673U, 0x6EAU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x6F0U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6F0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE673U, 0x6E8U));
    data = (uint16_t)(mem_read16(0xE673U, 0x6EAU));
    acc = (uint16_t)(acc + 1U);
    dst = (uint16_t)(mem_read16(0xE673U, 0x6F4U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6F4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE673U, 0x6DCU));
    data = (uint16_t)(mem_read16(0xE673U, 0x6DEU));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
L_00C5:
    acc = (uint16_t)(mem_read16(0xE673U, 0x6DCU));
    data = (uint16_t)(mem_read16(0xE673U, 0x6DEU));
    acc = (uint16_t)(acc + 0x0640U);
    if ((uint16_t)(acc) <= (uint16_t)(slot_d)) { goto L_00F5; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 12U), (uint16_t)(0U));
    acc = (uint16_t)(0x410EU);
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(0U));
    slot_d = (uint16_t)(slot_d + 0x0010U);
    goto L_00C5;
L_00F5:
    slot_d = (uint16_t)(slot_d - 0x0010U);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0x300FU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x6F8U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6F8U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_011E; }
    acc = (uint16_t)dsy_ipc_ring_pop_byte(mem_read16(0xE673U, 0x6DCU), mem_read16(0xE673U, 0x6DEU));
    goto L_0128;
L_011E:
    acc = (uint16_t)(mem_read16(0xE673U, 0x6DCU));
    data = (uint16_t)(mem_read16(0xE673U, 0x6DEU));
L_0128:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xE673U, 0x6FCU));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x6FCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(mem_read16(0xE673U, 0x704U));
    data = (uint16_t)(mem_read16(0xE673U, 0x706U));
    dst = (uint16_t)(mem_read16(0xE673U, 0x700U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x700U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE673U, 0x70CU));
    data = (uint16_t)(mem_read16(0xE673U, 0x70EU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x708U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x708U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE673U, 0x714U));
    data = (uint16_t)(mem_read16(0xE673U, 0x716U));
    dst = (uint16_t)(mem_read16(0xE673U, 0x710U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x710U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xE673U, 0x718U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x718U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(mem_read16(0xE673U, 0x720U));
    data = (uint16_t)(mem_read16(0xE673U, 0x722U));
    dst = (uint16_t)(mem_read16(0xE673U, 0x71CU));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x71CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xE673U, 0x724U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x724U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xE673U, 0x728U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x728U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    return acc;
    dst = (uint16_t)(mem_read16(0xE673U, 0x724U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x724U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xE673U, 0x728U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x728U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x72CU));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x72CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_01C1:
    dst = (uint16_t)(mem_read16(0xE673U, 0x720U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x720U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = (uint16_t)comm_read_delimited_token(acc);
    if ((uint16_t)(acc) != (uint16_t)(3U)) { goto L_01DA; }
    return acc;
L_01DA:
    acc = (uint16_t)gpib_proto_start_tx();
    return acc;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) != (uint16_t)(0U)) { goto L_0228; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(1U, slot_b, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_0219; }
L_020D:
    dst = (uint16_t)(mem_read16(0xE673U, 0x724U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x724U + 2U));
L_0212:
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    return acc;
L_0219:
    base = (uint16_t)(mem_read16(0xE673U, 0x720U));
    seg_es = mem_read16(0xE673U, (uint16_t)(0x720U + 2U));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_026C;
L_0228:
    dst = (uint16_t)(mem_read16(0xE673U, 0x724U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x724U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0271; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(2U, slot_b, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) != 0U) { goto L_020D; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    base = (uint16_t)(mem_read16(0xE673U, 0x720U));
    seg_es = mem_read16(0xE673U, (uint16_t)(0x720U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_b);
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
L_026C:
    acc = (uint16_t)gpib_proto_start_tx();
L_0271:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 14U)));
    acc = (uint16_t)(acc - 1U);
    src = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x12U)));
    slot_l = (uint16_t)(acc);
    slot_k = (uint16_t)(data);
    base = (uint16_t)(src);
    base = (uint16_t)(base + acc);
    seg_es = (uint16_t)(slot_k);
    dst = (uint16_t)(mem_read16(0xE673U, 0x720U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x720U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((int16_t)(src) <= 0) { goto L_02DA; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(src, slot_b, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_02BD; }
    goto L_020D;
L_02BD:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)memchr_far_index(slot_b, slot_a, mem_read16(seg_ds, (uint16_t)(dst + 0x10U)));
    acc = (uint16_t)gpib_proto_start_tx();
L_02DA:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U))) == (uint16_t)(0U)) { goto L_02E6; }
    return acc;
L_02E6:
    dst = (uint16_t)(mem_read16(0xE673U, 0x724U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x724U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_01C1;
    dst = (uint16_t)(mem_read16(0xE673U, 0x730U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x730U + 2U));
    goto L_0212;
    dst = (uint16_t)(mem_read16(0xE673U, 0x730U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x730U + 2U));
    return acc;
L_0302:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) != (uint16_t)(0U)) { goto L_031E; }
    dst = (uint16_t)(mem_read16(0xE673U, 0x728U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x728U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x2CU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x72CU));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x72CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_032F;
L_031E:
    dst = (uint16_t)(mem_read16(0xE673U, 0x728U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x728U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    dst = (uint16_t)(mem_read16(0xE673U, 0x72CU));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x72CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_032F:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE673U, 0x738U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xE673U, 0x734U));
    data = (uint16_t)(mem_read16(0xE673U, 0x736U));
    slot_j = (uint16_t)(acc);
    slot_i = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xE673U, 0x724U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x724U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_039C; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(2U, slot_b, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_037A; }
    goto L_020D;
L_037A:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    base = (uint16_t)(mem_read16(0xE673U, 0x720U));
    seg_es = mem_read16(0xE673U, (uint16_t)(0x720U + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    base = (uint16_t)(mem_read16(0xE673U, 0x728U));
    seg_es = mem_read16(0xE673U, (uint16_t)(0x728U + 2U));
    dst = (uint16_t)(slot_b);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)gpib_proto_start_tx();
L_039C:
    dst = (uint16_t)(mem_read16(0xE673U, 0x724U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x724U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_03B3; }
    dst = (uint16_t)(mem_read16(0xE673U, 0x728U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x728U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0x3BU)) { goto L_03B3; }
    return acc;
L_03B3:
    dst = (uint16_t)(mem_read16(0xE673U, 0x72CU));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x72CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)(slot_h);
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE673U, 0x730U));
    seg_ds = mem_read16(0xE673U, (uint16_t)(0x730U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_03F0; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE673U, 0x738U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE673U, 0x73AU));
    seg_ds = (uint16_t)(mem_read16(0xE673U, 0x73CU));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    goto L_0407;
L_03F0:
    acc = (uint16_t)(slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE673U, 0x738U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE673U, 0x73AU));
    seg_ds = (uint16_t)(mem_read16(0xE673U, 0x73CU));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
L_0407:
    acc = (uint16_t)(slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE673U, 0x738U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE673U, 0x73AU));
    seg_ds = (uint16_t)(mem_read16(0xE673U, 0x73CU));
    acc = (uint16_t)memchr_far_index(slot_g, slot_f, mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    acc = (uint16_t)(src);
    slot_g = (uint16_t)(slot_g + acc);
    dst = (uint16_t)(slot_j);
    seg_ds = seg_ds;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    base = (uint16_t)(0x057AU);
    cnt = (uint16_t)(4U);
L_044C:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_044C; }
    return acc;
}

/**
 * @brief comm_rx_ring_read_byte @ E6E8:0000 (phys 0xE6E80, 272 B, 91 insns)
 *        Read next byte from remote RX ring buffer with flow check
 */
uint16_t comm_rx_ring_read_byte(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_c;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xE6E8U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_c;
    dst = (uint16_t)(mem_read16(0xE6E8U, 0xFCU));
    seg_ds = mem_read16(0xE6E8U, (uint16_t)(0xFCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    slot_b = (uint16_t)(slot_b + 0x0010U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x300FU)) { goto L_0036; }
    acc = (uint16_t)(mem_read16(0xE6E8U, 0x100U));
    data = (uint16_t)(mem_read16(0xE6E8U, 0x102U));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_0036:
    dst = (uint16_t)(mem_read16(0xE6E8U, 0x104U));
    seg_ds = mem_read16(0xE6E8U, (uint16_t)(0x104U + 2U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_0050; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0050; }
L_004A:
    acc = (uint16_t)(1U);
    goto L_00F5;
L_0050:
    if ((uint16_t)(arg_d) != (uint16_t)(0U)) { goto L_006C; }
    acc = (uint16_t)comm_rx_ring_is_empty(arg_a, arg_b);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_004A; }
L_006C:
    src = (uint16_t)(mem_read16(0xE6E8U, 0xFCU));
    seg_es = mem_read16(0xE6E8U, (uint16_t)(0xFCU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x800DU));
    dst = (uint16_t)(mem_read16(0xE6E8U, 0x108U));
    seg_ds = mem_read16(0xE6E8U, (uint16_t)(0x108U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00AD; }
    dst = (uint16_t)(mem_read16(0xE6E8U, 0xFCU));
    seg_ds = mem_read16(0xE6E8U, (uint16_t)(0xFCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    acc = (uint16_t)dsy_ipc_ring_pop_byte(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(data));
    goto L_00C4;
L_00AD:
    dst = (uint16_t)(mem_read16(0xE6E8U, 0xFCU));
    seg_ds = mem_read16(0xE6E8U, (uint16_t)(0xFCU + 2U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    seg_es = mem_read16(seg_ds, (uint16_t)(dst + 2U));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    mem_write16(seg_es, (uint16_t)(src + 2U), (uint16_t)(acc));
    mem_write16(seg_es, (uint16_t)(src + 4U), (uint16_t)(data));
L_00C4:
    src = (uint16_t)(mem_read16(0xE6E8U, 0xFCU));
    seg_es = mem_read16(0xE6E8U, (uint16_t)(0xFCU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, (uint16_t)(dst + 10U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(0U));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0x0400U));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(0U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    dst = (uint16_t)(mem_read16(0xE6E8U, 0xFCU));
    seg_ds = mem_read16(0xE6E8U, (uint16_t)(0xFCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(acc - acc);
L_00F5:
    return acc;
    acc = indirect_far_call(seg_cs, mem_read16(seg_ds, src), 0U, 0U);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    return acc;
}

/**
 * @brief comm_rx_ring_push_byte @ E6F9:0000 (phys 0xE6F90, 352 B, 121 insns)
 *        Push incoming byte into remote RX ring buffer from ISR
 */
uint16_t comm_rx_ring_push_byte(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    bool carry_flag = false;
    slot_c = (uint16_t)(1U);
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x138U));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x138U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0072; }
    src = (uint16_t)(mem_read16(0xE6F9U, 0x13CU));
    seg_es = mem_read16(0xE6F9U, (uint16_t)(0x13CU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x140U));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x140U + 2U));
    if ((int16_t)(data) > (int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_003B; }
    if ((int16_t)(data) < (int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_0051; }
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0051; }
L_003B:
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x144U));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x144U + 2U));
    acc = (uint16_t)(slot_e);
    data = (uint16_t)(slot_d);
    if ((int16_t)(data) > (int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_0051; }
    if ((int16_t)(data) < (int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_0058; }
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0058; }
L_0051:
    slot_c = (uint16_t)(0U);
    goto L_0086;
L_0058:
    acc = (uint16_t)dsy_ipc_ring_push_byte(slot_e, slot_d, mem_read16(0xE6F9U, 0x148U), mem_read16(0xE6F9U, 0x14AU));
    goto L_0080;
L_0072:
    src = (uint16_t)(mem_read16(0xE6F9U, 0x13CU));
    seg_es = mem_read16(0xE6F9U, (uint16_t)(0x13CU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
L_0080:
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_0086:
    if ((uint16_t)(slot_c) == (uint16_t)(0U)) { goto L_00DB; }
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x14CU));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x14CU + 2U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, dst))) { goto L_00DB; }
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x150U));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x150U + 2U));
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_00DB; }
    src = (uint16_t)(mem_read16(0xE6F9U, 0x13CU));
    seg_es = mem_read16(0xE6F9U, (uint16_t)(0x13CU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 10U)));
    acc = (uint16_t)(acc + slot_b);
    acc = (uint16_t)(acc - 1U);
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x154U));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x154U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xE6F9U, 0x14CU));
    seg_es = mem_read16(0xE6F9U, (uint16_t)(0x14CU + 2U));
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_00DB; }
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x150U));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x150U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x154U));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x154U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
L_00DB:
    src = (uint16_t)(mem_read16(0xE6F9U, 0x13CU));
    seg_es = mem_read16(0xE6F9U, (uint16_t)(0x13CU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 12U), (uint16_t)(0U));
    acc = (uint16_t)(0x410EU);
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x13CU));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x13CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 0x0010U);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x300FU)) { goto L_0128; }
    acc = (uint16_t)(mem_read16(0xE6F9U, 0x158U));
    data = (uint16_t)(mem_read16(0xE6F9U, 0x15AU));
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x13CU));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x13CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
L_0128:
    dst = (uint16_t)(mem_read16(0xE6F9U, 0x15CU));
    seg_ds = mem_read16(0xE6F9U, (uint16_t)(0x15CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc) + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) ^ mem_read8(seg_ss, (uint16_t)(frame_bp + dst))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) ^ mem_read8(seg_ss, (uint16_t)(frame_bp + dst))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) ^ hi8(cnt)));
    return acc;
}

/**
 * @brief comm_parse_numeric_value @ E70F:00A2 (phys 0xE7192, 764 B, 44 insns)
 *        Parse IEEE-488.2 integer/floating-point numeric argument
 */
uint16_t comm_parse_numeric_value(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_a;
    (void)slot_b;
    base = (uint16_t)(mem_read16(0xE70FU, 0x4C8U));
    seg_es = mem_read16(0xE70FU, (uint16_t)(0x4C8U + 2U));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4C4U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4C4U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, base));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    base = (uint16_t)(mem_read16(0xE70FU, 0x4D0U));
    seg_es = mem_read16(0xE70FU, (uint16_t)(0x4D0U + 2U));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4CCU));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, base));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4D8U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4D8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4D4U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4D4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4E0U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4E0U + 2U));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    seg_es = mem_read16(seg_ds, (uint16_t)(dst + 2U));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4DCU));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4DCU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, base));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    slot_a = (uint16_t)(0U);
    slot_b = (uint16_t)(0U);
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4E4U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4E4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)comm_parse_digit_accumulate(slot_c);
    src = (uint16_t)(acc);
    acc = (uint16_t)(src);
    base = (uint16_t)(0x0125U);
    cnt = (uint16_t)(0x000BU);
L_0075:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0075; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(0xE70FU, base))) { goto L_0081; }
    return acc;
L_0081:
    return acc;
}

/**
 * @brief comm_parse_digit_accumulate @ E70F:039E (phys 0xE748E, 174 B, 59 insns)
 *        Accumulate base-10/hex digits during numeric parsing
 */
uint16_t comm_parse_digit_accumulate(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    (void)slot_b;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4DCU));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4DCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x011EU)) { goto L_0041; }
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4D4U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4D4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    base = (uint16_t)(mem_read16(0xE70FU, 0x4DCU));
    seg_es = mem_read16(0xE70FU, (uint16_t)(0x4DCU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    mem_write16(seg_es, base, (uint16_t)(mem_read16(seg_es, base) + 1U));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + acc);
    seg_ds = (uint16_t)(slot_a);
    src = (uint16_t)(mem_read16(seg_ds, dst));
    goto L_00A6;
L_0041:
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4E4U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4E4U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0054; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    src = (uint16_t)(0xFFFFU);
    goto L_00A6;
L_0054:
    acc = (uint16_t)crt_mul10_add_digit(mem_read16(0xE70FU, 0x4C4U), mem_read16(0xE70FU, 0x4C6U), 0x0100U, mem_read16(0xE70FU, 0x4E8U), mem_read16(0xE70FU, 0x4EAU));
    src = (uint16_t)(acc);
    if (((src) & (0x0100U)) == 0U) { goto L_008E; }
    src = (uint16_t)(src & 0x00FFU);
    if ((uint16_t)(src) == (uint16_t)(0x000AU)) { goto L_008E; }
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4E4U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4E4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_008E:
    base = (uint16_t)(mem_read16(0xE70FU, 0x4CCU));
    seg_es = mem_read16(0xE70FU, (uint16_t)(0x4CCU + 2U));
    dst = (uint16_t)(mem_read16(0xE70FU, 0x4C4U));
    seg_ds = mem_read16(0xE70FU, (uint16_t)(0x4C4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, base))) { goto L_00A6; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_00A6:
    acc = (uint16_t)(src);
    return acc;
}

/**
 * @brief comm_parse_scaled_float @ E70F:044C (phys 0xE753C, 164 B, 65 insns)
 *        Parse numeric argument with SI unit suffix scaling
 */
uint16_t comm_parse_scaled_float(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_b;
    (void)arg_d;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    src = (uint16_t)(arg_e);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_000F:
    if ((uint16_t)(src) != (uint16_t)(0x000DU)) { goto L_0026; }
    acc = (uint16_t)comm_parse_digit_accumulate(arg_a);
    src = (uint16_t)(acc);
    goto L_000F;
L_0026:
    if ((uint16_t)(src) == (uint16_t)(0x0020U)) { goto L_0030; }
    if ((uint16_t)(src) != (uint16_t)(0x002CU)) { goto L_0066; }
L_0030:
    acc = (uint16_t)comm_parse_digit_accumulate(arg_a);
    src = (uint16_t)(acc);
    if ((uint16_t)(src) == (uint16_t)(0x0020U)) { goto L_0030; }
    if ((uint16_t)(src) == (uint16_t)(0x000DU)) { goto L_0030; }
    if ((uint16_t)(src) != (uint16_t)(0x0025U)) { goto L_0066; }
    acc = (uint16_t)comm_parse_digit_accumulate(arg_a);
    src = (uint16_t)(acc);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_0066:
    acc = (uint16_t)(src);
    return acc;
    data = set_lo8(data, (uint8_t)(0x2AU));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(data)));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    acc = (uint16_t)(acc - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(data)));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ds, src));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    acc = (uint16_t)(acc - mem_read16(seg_ds, 0x3300U) - (uint16_t)carry_flag);
    src = (uint16_t)(src - mem_read16(seg_ss, (uint16_t)(frame_bp - 0x25D6U)));
    cnt = (uint16_t)(cnt - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(data)));
    dst = (uint16_t)(dst - mem_read16(seg_ss, (uint16_t)(frame_bp + src - 0x25D6U)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(data)));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    dst = (uint16_t)(dst - dst - (uint16_t)carry_flag);
    return acc;
}

/**
 * @brief comm_rx_ring_is_empty @ E75E:0000 (phys 0xE75E0, 176 B, 61 insns)
 *        Check if remote RX ring buffer is empty or aborted
 */
uint16_t comm_rx_ring_is_empty(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE75EU, 0x98U));
    seg_es = mem_read16(0xE75EU, (uint16_t)(0x98U + 2U));
    dst = (uint16_t)(mem_read16(0xE75EU, 0x94U));
    seg_ds = mem_read16(0xE75EU, (uint16_t)(0x94U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_0075; }
    src = (uint16_t)(mem_read16(0xE75EU, 0x9CU));
    seg_es = mem_read16(0xE75EU, (uint16_t)(0x9CU + 2U));
    acc = (uint16_t)(acc + arg_a);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_es, src))) { goto L_004D; }
L_0026:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xE75EU, 0x94U));
    seg_es = mem_read16(0xE75EU, (uint16_t)(0x94U + 2U));
L_0035:
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + mem_read16(seg_es, src));
    data = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 2U)));
    dst = (uint16_t)(mem_read16(0xE75EU, 0x94U));
    seg_ds = mem_read16(0xE75EU, (uint16_t)(0x94U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(acc - acc);
    goto L_008F;
L_004D:
    src = (uint16_t)(mem_read16(0xE75EU, 0x98U));
    seg_es = mem_read16(0xE75EU, (uint16_t)(0x98U + 2U));
    dst = (uint16_t)(mem_read16(0xE75EU, 0xA0U));
    seg_ds = mem_read16(0xE75EU, (uint16_t)(0xA0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + arg_a);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_es, src))) { goto L_008C; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xE75EU, 0xA0U));
    seg_es = mem_read16(0xE75EU, (uint16_t)(0xA0U + 2U));
    goto L_0035;
L_0075:
    src = (uint16_t)(mem_read16(0xE75EU, 0x98U));
    seg_es = mem_read16(0xE75EU, (uint16_t)(0x98U + 2U));
    dst = (uint16_t)(mem_read16(0xE75EU, 0x94U));
    seg_ds = mem_read16(0xE75EU, (uint16_t)(0x94U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + arg_a);
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_0026; }
L_008C:
    acc = (uint16_t)(1U);
L_008F:
    return acc;
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) - 1U));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, src));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    dst = (uint16_t)(dst - dst);
    return acc;
}

/**
 * @brief comm_rx_flow_ctrl_update @ E769:0000 (phys 0xE7690, 304 B, 97 insns)
 *        Update GPIB/RS-232 RX flow control handshake lines
 */
uint16_t comm_rx_flow_ctrl_update(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    bool carry_flag = false;
    acc = (uint16_t)int_disable();
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE769U, 0xFEU));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0xFEU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0033; }
    outb(IO_DSY_IPC_CTRL, (uint8_t)(0x001CU));
    dst = (uint16_t)(mem_read16(0xE769U, 0x102U));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x102U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0033:
    outb(IO_GPIB_AUXCR, (uint8_t)(5U));
    int_restore(slot_a);
L_004E:
    src = (uint16_t)(mem_read16(0xE769U, 0x10AU));
    seg_es = mem_read16(0xE769U, (uint16_t)(0x10AU + 2U));
    dst = (uint16_t)(mem_read16(0xE769U, 0x106U));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x106U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 2U)))) { goto L_0068; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(seg_es, src))) { goto L_006F; }
L_0068:
    acc = (uint16_t)comm_rx_ring_push_byte();
    goto L_004E;
L_006F:
    acc = (uint16_t)(mem_read16(0xE769U, 0x10EU));
    data = (uint16_t)(mem_read16(0xE769U, 0x110U));
    dst = (uint16_t)(mem_read16(0xE769U, 0x10AU));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x10AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xE769U, 0x10AU));
    seg_es = mem_read16(0xE769U, (uint16_t)(0x10AU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0400U));
    acc = (uint16_t)(mem_read16(0xE769U, 0x10EU));
    data = (uint16_t)(mem_read16(0xE769U, 0x110U));
    dst = (uint16_t)(mem_read16(0xE769U, 0x106U));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x106U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE769U, 0x116U));
    data = (uint16_t)(mem_read16(0xE769U, 0x118U));
    dst = (uint16_t)(mem_read16(0xE769U, 0x112U));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x112U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE769U, 0x116U));
    data = (uint16_t)(mem_read16(0xE769U, 0x118U));
    acc = (uint16_t)(acc + 0x0400U);
    dst = (uint16_t)(mem_read16(0xE769U, 0x11AU));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x11AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE769U, 0x116U));
    data = (uint16_t)(mem_read16(0xE769U, 0x118U));
    dst = (uint16_t)(mem_read16(0xE769U, 0x11EU));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x11EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(mem_read16(0xE769U, 0x116U));
    data = (uint16_t)(mem_read16(0xE769U, 0x118U));
    acc = (uint16_t)(acc + 1U);
    dst = (uint16_t)(mem_read16(0xE769U, 0x122U));
    seg_ds = mem_read16(0xE769U, (uint16_t)(0x122U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ds, src));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src + 6U)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ 0x2BU));
    return acc;
}

/**
 * @brief gpib_cmd_send_string_reply @ E77C:0000 (phys 0xE77C0, 68 B, 28 insns)
 *        Format and transmit GPIB string query response
 */
uint16_t gpib_cmd_send_string_reply(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    (void)slot_a;
    src = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    acc = (uint16_t)(acc + mem_read16(seg_es, (uint16_t)(src + 0x368U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    acc = (uint16_t)gpib_format_response_table(src);
    slot_a = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_003E; }
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
L_003E:
    return acc;
}

/**
 * @brief gpib_cmd_parse_header_args @ E77C:0044 (phys 0xE7804, 783 B, 267 insns)
 *        Parse GPIB command header and argument list
 */
uint16_t gpib_cmd_parse_header_args(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    bool carry_flag = false;
    (void)slot_e;
    (void)slot_g;
    (void)slot_k;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x368U)));
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    acc = (uint16_t)(acc - 0x0130U);
    if ((uint16_t)(acc) > (uint16_t)(6U)) { goto L_005B; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(seg_es));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(base)));
    mem_write8(seg_ds, (uint16_t)(dst - 0x6100U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 0x6100U)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src - 0x3900U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src - 0x3900U)) + lo8(base)));
    src = (uint16_t)(src + 1U);
    outb(0x0034U, (uint8_t)(lo8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + lo8(acc)));
    src = (uint16_t)(src + 1U);
    acc = set_lo8(acc, (uint8_t)(inb(0x0001U)));
    base = set_lo8(base, (uint8_t)(lo8(base) + hi8(cnt)));
    slot_l = (uint16_t)(0x0036U);
    return acc;
    slot_l = (uint16_t)(0x0047U);
L_004D:
    slot_m = (uint16_t)(0U);
    goto L_0060;
    slot_l = (uint16_t)(0x005AU);
    goto L_004D;
L_005B:
    fatal_panic_vector();
L_0060:
    if ((uint16_t)(slot_a) == (uint16_t)(0xFFFFU)) { goto L_00DF; }
    acc = (uint16_t)(slot_a);
    base = (uint16_t)(0x00BEU);
    cnt = (uint16_t)(4U);
L_006F:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_006F; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xE77CU, base))) { goto L_00AC; }
    return acc;
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(acc)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + lo8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) + lo8(data)));
    data = set_hi8(data, (uint8_t)(hi8(data) + lo8(base)));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + hi8(acc)));
    mem_write8(seg_ds, 0x3EC5U, (uint8_t)(mem_read8(seg_ds, 0x3EC5U) + hi8(cnt)));
    return acc;
    frame_bp = (uint16_t)(frame_bp + mem_read16(seg_ds, 0x3EC5U) + (uint16_t)carry_flag);
    frame_bp = (uint16_t)(frame_bp - base - (uint16_t)carry_flag);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0x2EU));
    dst = (uint16_t)(mem_read16(seg_ds, 0x1BD2U));
    seg_ds = mem_read16(seg_ds, (uint16_t)(0x1BD2U + 2U));
    goto L_00A6;
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BD6U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BD6U + 2U));
L_00A6:
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    slot_b = (uint16_t)(acc);
L_00AC:
    if ((uint16_t)(slot_b) != (uint16_t)(0x004EU)) { goto L_00DF; }
    slot_e = (uint16_t)(0U);
    slot_d = set_lo8(slot_d, (uint8_t)(0U));
    slot_f = (uint16_t)(0x0113U);
    acc = (uint16_t)(slot_a);
    slot_c = set_lo8(slot_c, (uint8_t)(lo8(acc)));
    acc = (uint16_t)bank0_gpib_parse_token(arg_a, arg_b, slot_f, seg_ss);
    acc = (uint16_t)(0x0113U);
    goto L_0309;
L_00DF:
    if ((uint16_t)(slot_a) != (uint16_t)(0xFFFFU)) { goto L_00EA; }
    acc = (uint16_t)(4U);
    goto L_00ED;
L_00EA:
    acc = (uint16_t)(0x0010U);
L_00ED:
    slot_g = (uint16_t)(acc);
    slot_h = (uint16_t)(acc);
L_00F3:
    if ((int16_t)(slot_h) <= (int16_t)(0U)) { goto L_012B; }
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    acc = (uint16_t)(acc - 1U);
    if ((int16_t)(acc) >= (int16_t)(0x0088U)) { goto L_0126; }
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    acc = (uint16_t)(acc - 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE77CU, 0x1BDEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE77CU, 0x1BDAU));
    seg_ds = (uint16_t)(mem_read16(0xE77CU, 0x1BDCU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_012B; }
L_0126:
    slot_h = (uint16_t)(slot_h - 1U);
    goto L_00F3;
L_012B:
    if ((uint16_t)(slot_h) != (uint16_t)(0U)) { goto L_015E; }
    slot_e = (uint16_t)(0U);
    slot_d = set_lo8(slot_d, (uint8_t)(0U));
    acc = (uint16_t)(slot_a);
    slot_c = set_lo8(slot_c, (uint8_t)(lo8(acc)));
    slot_f = (uint16_t)(0x0124U);
    acc = (uint16_t)bank0_gpib_parse_token(arg_a, arg_b, slot_f, seg_ss);
    acc = (uint16_t)(0x0124U);
    goto L_0309;
L_015E:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_i = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    slot_j = (uint16_t)(1U);
L_0173:
    acc = (uint16_t)(slot_j);
    if ((int16_t)(acc) < (int16_t)(slot_h)) { goto L_017E; }
    goto L_0265;
L_017E:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    acc = (uint16_t)(acc - 1U);
    if ((int16_t)(acc) < (int16_t)(0x0088U)) { goto L_018C; }
    goto L_025F;
L_018C:
    acc = (uint16_t)(slot_j);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    acc = (uint16_t)(acc - 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE77CU, 0x1BDEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE77CU, 0x1BDAU));
    seg_ds = (uint16_t)(mem_read16(0xE77CU, 0x1BDCU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_01AE; }
    goto L_025F;
L_01AE:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_l);
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    acc = (uint16_t)(slot_j);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_023E; }
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_cmd_send_string_reply(dst, arg_b);
    slot_k = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_01E4; }
    goto L_0309;
L_01E4:
    acc = (uint16_t)(slot_j);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    if ((int16_t)(acc) >= (int16_t)(0x0088U)) { goto L_025F; }
    acc = (uint16_t)(slot_j);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE77CU, 0x1BDEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE77CU, 0x1BDAU));
    seg_ds = (uint16_t)(mem_read16(0xE77CU, 0x1BDCU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_025F; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_l);
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)(slot_j);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)gpib_cmd_send_string_reply(dst, arg_b);
    slot_k = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_025F; }
    goto L_0309;
L_023E:
    acc = (uint16_t)gpib_cmd_parse_channel_spec(arg_a, arg_b);
    slot_k = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0256; }
    goto L_0309;
L_0256:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(0U));
L_025F:
    slot_j = (uint16_t)(slot_j + 1U);
    goto L_0173;
L_0265:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_l);
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_02F3; }
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    if ((int16_t)(acc) >= (int16_t)(0x0088U)) { goto L_02DE; }
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE77CU, 0x1BDEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE77CU, 0x1BDAU));
    seg_ds = (uint16_t)(mem_read16(0xE77CU, 0x1BDCU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_02DE; }
    acc = (uint16_t)gpib_cmd_send_string_reply(arg_a, arg_b);
    slot_k = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0309; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_l);
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
L_02DE:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_i);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(acc));
    acc = (uint16_t)gpib_cmd_send_string_reply(0U, 0U);
    goto L_0306;
L_02F3:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_i);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(acc));
    acc = (uint16_t)gpib_cmd_parse_channel_spec(dst, arg_b);
L_0306:
    stk_sp = (uint16_t)(stk_sp + 4U);
L_0309:
    return acc;
}

/**
 * @brief gpib_cmd_match_subkeyword @ E77C:0353 (phys 0xE7B13, 435 B, 22 insns)
 *        Match secondary GPIB keyword against sub-command table
 */
uint16_t gpib_cmd_match_subkeyword(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    (void)base;
    (void)slot_a;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_a = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    acc = (uint16_t)(acc - 0x0131U);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    { uint16_t swap_tmp = frame_bp; frame_bp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ss, (uint16_t)(frame_bp + dst - 0x5CFDU)));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ss, (uint16_t)(frame_bp + dst - 0x71FDU)));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ss, (uint16_t)(frame_bp + dst - 0x63FDU)));
    acc = (uint16_t)(acc + dst);
    src = (uint16_t)(src + 1U);
    return acc;
}

/**
 * @brief gpib_cmd_query_enum_param @ E77C:0506 (phys 0xE7CC6, 319 B, 120 insns)
 *        Handle GPIB query for enumerated parameter value
 */
uint16_t gpib_cmd_query_enum_param(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(1U)) { goto L_001F; }
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    if ((int16_t)(acc) <= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0037; }
L_001F:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00FBU);
    acc = (uint16_t)(0x00FBU);
    goto L_0139;
L_0037:
    acc = (uint16_t)gpib_fetch_param_entry(slot_a);
    if ((acc) == 0U) { goto L_005E; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010DU);
    acc = (uint16_t)(0x010DU);
    goto L_0139;
L_005E:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    base = (uint16_t)(0x057CU);
    cnt = (uint16_t)(0x000AU);
L_006B:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_006B; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xE77CU, base))) { goto L_00A0; }
    return acc;
    acc = (uint16_t)(acc | 0x0E00U);
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(data)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(data)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(data)));
    mem_write8(seg_ss, frame_bp, (uint8_t)(mem_read8(seg_ss, frame_bp) + hi8(cnt)));
    return acc;
    acc = (uint16_t)(acc + 0x05CFU);
    return acc;
    acc = (uint16_t)(acc + 0x05CFU);
    return acc;
    acc = (uint16_t)(acc + 0x05CFU);
    return acc;
    acc = (uint16_t)(acc + 0x05CFU);
    return acc;
    acc = (uint16_t)(acc + 0x05ECU);
L_00A0:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    if ((uint16_t)(acc) == (uint16_t)(0x006DU)) { goto L_00B9; }
    if ((uint16_t)(acc) == (uint16_t)(0x006EU)) { goto L_00B9; }
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
L_00B9:
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
    goto L_0139;
    if ((int16_t)(slot_a) <= (int16_t)(8U)) { goto L_00E6; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00E3U);
    acc = (uint16_t)(0x00E3U);
    goto L_0139;
L_00E6:
    if ((int16_t)(slot_a) <= (int16_t)(8U)) { goto L_00A0; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36CU)));
    acc = (uint16_t)(acc - 0x013DU);
    if ((uint16_t)(acc) > (uint16_t)(0x000FU)) { goto L_0124; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    rep_scasb_far(seg_es, &dst, lo8(acc), &cnt, false);
    acc = (uint16_t)(acc + 0x05A6U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, 0x62AU)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, 0x62AU)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, 0x62AU)));
    rep_scasb_far(seg_es, &dst, lo8(acc), &cnt, false);
    acc = (uint16_t)(acc + 0x05A6U);
    rep_scasb_far(seg_es, &dst, lo8(acc), &cnt, false);
    acc = (uint16_t)(acc + 0x05A6U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, 0x62AU)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, 0x5A6U)));
L_0124:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00E8U);
    acc = (uint16_t)(0x00E8U);
L_0139:
    return acc;
}

/**
 * @brief gpib_cmd_query_numeric_param @ E77C:0645 (phys 0xE7E05, 531 B, 171 insns)
 *        Handle GPIB query for numeric/FPU parameter value
 */
uint16_t gpib_cmd_query_numeric_param(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    double fpu_st[8] = { 0.0 };
    (void)slot_d;
    slot_b = (uint16_t)(0U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_c = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    acc = (uint16_t)(acc - 0x012DU);
    if ((uint16_t)(acc) > (uint16_t)(0x0015U)) { goto L_0094; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write16(seg_ds, 0xAA06U, (uint16_t)(acc));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, 0x6D9U));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, 0x6D9U));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, 0x6D9U));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, 0x6D9U));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, 0x6C6U));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, 0x6B1U));
    acc = (uint16_t)(0xD906U);
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, 0x6D9U));
    dst = (uint16_t)(0xD906U);
    acc = sw_interrupt(0x06U, acc, base, cnt, data);
    slot_e = (uint16_t)(0x000AU);
    goto L_0094;
    slot_e = (uint16_t)(0x000DU);
    goto L_0094;
    slot_e = (uint16_t)(0x00A9U);
    goto L_0094;
    slot_e = (uint16_t)(0x00AAU);
    goto L_0094;
    slot_e = (uint16_t)(0x00ABU);
    goto L_0094;
    slot_e = (uint16_t)(0x006DU);
    goto L_0094;
    slot_e = (uint16_t)(0x0140U);
    goto L_0094;
    slot_e = (uint16_t)(0x00F5U);
L_0094:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    if ((uint16_t)(acc) != (uint16_t)(0x0141U)) { goto L_00A7; }
    slot_f = (uint16_t)(9U);
    goto L_00AC;
L_00A7:
    slot_f = (uint16_t)(1U);
L_00AC:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    if ((uint16_t)(acc) != (uint16_t)(0x012EU)) { goto L_00BF; }
    slot_g = (uint16_t)(8U);
    goto L_00C9;
L_00BF:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_g = (uint16_t)(acc);
L_00C9:
    acc = (uint16_t)(slot_f);
    slot_a = (uint16_t)(acc);
L_00CF:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) >= (int16_t)(slot_g)) { goto L_0131; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    if ((uint16_t)(slot_e) == (uint16_t)(0x006DU)) { goto L_00F8; }
    if ((uint16_t)(slot_e) == (uint16_t)(0x006EU)) { goto L_00F8; }
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
L_00F8:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_e);
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    acc = (uint16_t)gpib_fetch_param_entry(slot_a);
    if ((acc) != 0U) { goto L_012C; }
    if ((uint16_t)(slot_e) == (uint16_t)(0x0140U)) { goto L_011B; }
    goto L_01E1;
L_011B:
    acc = (uint16_t)gpib_cmd_query_channel_attr(0U, 0U);
    goto L_0200;
L_0129:
    slot_b = (uint16_t)(slot_b + 1U);
L_012C:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_00CF;
L_0131:
    acc = (uint16_t)gpib_fetch_param_entry(slot_g);
    if ((acc) != 0U) { goto L_01AC; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)(slot_g);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    if ((uint16_t)(slot_e) == (uint16_t)(0x006DU)) { goto L_0164; }
    if ((uint16_t)(slot_e) == (uint16_t)(0x006EU)) { goto L_0164; }
    acc = (uint16_t)(slot_g);
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
L_0164:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_e);
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    acc = (uint16_t)(slot_c);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(acc));
    if ((uint16_t)(slot_e) != (uint16_t)(0x0140U)) { goto L_018B; }
    acc = (uint16_t)gpib_cmd_query_channel_attr(dst, arg_b);
L_0185:
    stk_sp = (uint16_t)(stk_sp + 4U);
    goto L_020D;
L_018B:
    if ((uint16_t)(slot_e) != (uint16_t)(0x00ABU)) { goto L_019F; }
    acc = (uint16_t)gpib_cmd_bank1_scale_query(0U, 0U);
    goto L_0185;
L_019F:
    acc = (uint16_t)gpib_write_response_bytes(0U, 0U);
    goto L_0185;
L_01AC:
    if ((uint16_t)(slot_b) != (uint16_t)(0U)) { goto L_01C9; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00FAU);
    acc = (uint16_t)(0x00FAU);
    goto L_020D;
L_01C9:
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_01DD; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_01DD:
    acc = (uint16_t)(acc - acc);
    goto L_020D;
L_01E1:
    if ((uint16_t)(slot_e) != (uint16_t)(0x00ABU)) { goto L_01F5; }
    acc = (uint16_t)gpib_cmd_bank1_scale_query(0U, 0U);
    goto L_0200;
L_01F5:
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
L_0200:
    stk_sp = (uint16_t)(stk_sp + 4U);
    slot_d = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_020D; }
    goto L_0129;
L_020D:
    return acc;
}

/**
 * @brief gpib_cmd_parse_channel_spec @ E77C:0858 (phys 0xE8018, 238 B, 53 insns)
 *        Parse GPIB channel/trace specifier argument
 */
uint16_t gpib_cmd_parse_channel_spec(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    (void)data;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x368U)));
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    slot_b = (uint16_t)(acc);
    if ((int16_t)(slot_b) < (int16_t)(1U)) { goto L_0032; }
    if ((uint16_t)(slot_a) != (uint16_t)(0xFFFFU)) { goto L_002A; }
    acc = (uint16_t)(8U);
    goto L_002D;
L_002A:
    acc = (uint16_t)(0x0020U);
L_002D:
    if ((int16_t)(acc) >= (int16_t)(slot_b)) { goto L_004A; }
L_0032:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x0107U);
    acc = (uint16_t)(0x0107U);
    return acc;
L_004A:
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc + slot_b);
    if ((int16_t)(acc) >= (int16_t)(0x0088U)) { goto L_0076; }
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc + slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE77CU, 0x1BDEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE77CU, 0x1BDAU));
    seg_ds = (uint16_t)(mem_read16(0xE77CU, 0x1BDCU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0076; }
    acc = (uint16_t)(1U);
    goto L_0078;
L_0076:
    acc = (uint16_t)(acc - acc);
L_0078:
    if ((uint16_t)(acc) == (uint16_t)(0U)) { goto L_0032; }
    acc = (uint16_t)(slot_a);
    base = (uint16_t)(0x08E9U);
    cnt = (uint16_t)(5U);
L_0086:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0086; }
    return acc;
}

/**
 * @brief gpib_cmd_dispatch_set_or_query @ E77C:0946 (phys 0xE8106, 359 B, 116 insns)
 *        Dispatch parsed GPIB command to set or query handler
 */
uint16_t gpib_cmd_dispatch_set_or_query(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_c;
    (void)slot_f;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_e = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0035U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(0x0044U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_f = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_003A; }
    goto L_0161;
L_003A:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(0U));
    slot_b = (uint16_t)(0U);
L_0048:
    if ((int16_t)(slot_b) >= (int16_t)(4U)) { goto L_0076; }
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    if ((int16_t)(acc) >= (int16_t)(0x0088U)) { goto L_0071; }
    acc = (uint16_t)(slot_b);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE77CU, 0x1BE0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE77CU, 0x1BDAU));
    seg_ds = (uint16_t)(mem_read16(0xE77CU, 0x1BDCU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0076; }
L_0071:
    slot_b = (uint16_t)(slot_b + 1U);
    goto L_0048;
L_0076:
    if ((int16_t)(slot_b) >= (int16_t)(4U)) { goto L_00A1; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0132U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x368U), (uint16_t)(0xFFFFU));
    acc = (uint16_t)gpib_cmd_parse_header_args(dst, arg_b);
    slot_f = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_00A1; }
    goto L_0161;
L_00A1:
    acc = (uint16_t)(mem_read16(0xE77CU, 0x1BCAU));
    data = (uint16_t)(mem_read16(0xE77CU, 0x1BCCU));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    slot_a = (uint16_t)(0U);
L_00B6:
    if ((int16_t)(slot_a) < (int16_t)(4U)) { goto L_00BF; }
    goto L_014B;
L_00BF:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x59U)) { goto L_0145; }
    slot_b = (uint16_t)(0U);
L_00CF:
    if ((int16_t)(slot_b) >= (int16_t)(0x0010U)) { goto L_0115; }
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xE77CU, (uint16_t)(dst + 0x1C08U)));
    acc = (uint16_t)(acc + 1U);
    if ((int16_t)(acc) >= (int16_t)(0x0088U)) { goto L_0110; }
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xE77CU, (uint16_t)(dst + 0x1C08U)));
    acc = (uint16_t)(acc + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE77CU, 0x1BDEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE77CU, 0x1BDAU));
    seg_ds = (uint16_t)(mem_read16(0xE77CU, 0x1BDCU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0115; }
L_0110:
    slot_b = (uint16_t)(slot_b + 1U);
    goto L_00CF;
L_0115:
    if ((int16_t)(slot_b) >= (int16_t)(0x0010U)) { goto L_0145; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0132U));
    src = (uint16_t)(slot_a);
    src = (uint16_t)(src << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE77CU, (uint16_t)(src + 0x1C08U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x368U), (uint16_t)(acc));
    acc = (uint16_t)gpib_cmd_parse_header_args(dst, arg_b);
    slot_f = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0161; }
L_0145:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_00B6;
L_014B:
    if ((uint16_t)(slot_e) != (uint16_t)(0U)) { goto L_015F; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_015F:
    acc = (uint16_t)(acc - acc);
L_0161:
    return acc;
}

/**
 * @brief gpib_cmd_bank1_param_action @ E77C:0AAD (phys 0xE826D, 264 B, 99 insns)
 *        Execute Bank 1 parameter action for GPIB command
 */
uint16_t gpib_cmd_bank1_param_action(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    (void)base;
    (void)slot_a;
    acc = (uint16_t)gpib_query_channel_state(arg_a, arg_b, 1U);
    slot_a = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0024; }
    goto L_0102;
L_0024:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    acc = (uint16_t)(acc + 0xFFFFU);
    slot_b = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    acc = (uint16_t)(acc - 0x0074U);
    if ((uint16_t)(acc) > (uint16_t)(0x000BU)) { goto L_0062; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) & lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) & lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) & lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) & lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) & lo8(cnt)));
L_0062:
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
    goto L_0102;
    if ((int16_t)(slot_b) < (int16_t)(8U)) { goto L_0062; }
    acc = (uint16_t)gpib_query_scale_unit_str(slot_b);
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0062; }
    acc = (uint16_t)switch_rom_bank(1U);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)bank1_gpib_param_action(slot_b, 2U, slot_d, seg_ss);
    acc = (uint16_t)bank1_gpib_param_action(slot_b, 7U, slot_e, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_c);
    if ((uint16_t)(slot_d) != (uint16_t)(0U)) { goto L_0062; }
    if ((uint16_t)(slot_e) != (uint16_t)(0U)) { goto L_0062; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0159U));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc + 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, 1U);
    slot_a = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0102; }
    goto L_0062;
L_0102:
    return acc;
}

/**
 * @brief gpib_cmd_query_param_wrapper @ E77C:0BB5 (phys 0xE8375, 267 B, 91 insns)
 *        Wrapper invoking GPIB Bank 1 parameter query action
 */
uint16_t gpib_cmd_query_param_wrapper(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_d;
    slot_b = (uint16_t)(0U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_c = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    slot_a = (uint16_t)(1U);
L_0022:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_007D; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_query_channel_state(dst, arg_b, acc);
    if ((acc) != 0U) { goto L_0078; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0074U));
    acc = (uint16_t)gpib_cmd_bank1_param_action(dst, arg_b);
    slot_d = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0075; }
    goto L_0105;
L_0075:
    slot_b = (uint16_t)(slot_b + 1U);
L_0078:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_0022;
L_007D:
    src = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_es = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_query_channel_state(dst, arg_b, acc);
    if ((acc) != 0U) { goto L_00D2; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - 1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0074U));
    acc = (uint16_t)(slot_c);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(acc));
    acc = (uint16_t)gpib_cmd_bank1_param_action(dst, arg_b);
    goto L_0105;
L_00D2:
    if ((uint16_t)(slot_b) != (uint16_t)(0U)) { goto L_00EF; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00E5U);
    acc = (uint16_t)(0x00E5U);
    goto L_0105;
L_00EF:
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_0103; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_0103:
    acc = (uint16_t)(acc - acc);
L_0105:
    return acc;
}

/**
 * @brief gpib_cmd_bank1_trig_query @ E77C:0CC0 (phys 0xE8480, 165 B, 63 insns)
 *        Query Bank 1 trigger subsystem parameter over GPIB
 */
uint16_t gpib_cmd_bank1_trig_query(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE8U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_002B; }
L_0014:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00CCU);
    acc = (uint16_t)(0x00CCU);
    goto L_009F;
L_002B:
    acc = (uint16_t)switch_rom_bank(1U);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank1_trig_param_query(acc, acc, slot_b, seg_ss);
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE8U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE8U + 2U));
    acc = (uint16_t)bank1_param_format_helper(mem_read16(seg_ds, dst), 0x0014U, slot_c, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_a);
    if ((uint16_t)(slot_b) == (uint16_t)(1U)) { goto L_008B; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x0116U);
    acc = (uint16_t)(0x0116U);
    goto L_009F;
L_008B:
    if ((uint16_t)(slot_c) == (uint16_t)(0xFFFFU)) { goto L_0014; }
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
L_009F:
    return acc;
}

/**
 * @brief gpib_cmd_bank1_acq_query @ E77C:0D65 (phys 0xE8525, 508 B, 176 insns)
 *        Query Bank 1 acquisition subsystem parameter over GPIB
 */
uint16_t gpib_cmd_bank1_acq_query(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    (void)slot_f;
    acc = (uint16_t)switch_rom_bank(1U);
    slot_g = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BECU));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BECU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF0U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_b = (uint16_t)(acc);
    slot_h = (uint16_t)(0U);
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF4U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF4U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_00B9; }
L_003A:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) > (int16_t)(slot_b)) { goto L_0061; }
    acc = (uint16_t)bank1_acq_param_query(slot_a, 0x000DU, slot_c, seg_ss);
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_0061; }
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_003A;
L_0061:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) <= (int16_t)(slot_b)) { goto L_008C; }
    acc = (uint16_t)switch_rom_bank(slot_g);
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010EU);
    acc = (uint16_t)(0x010EU);
    goto L_01F6;
L_008C:
    acc = (uint16_t)(slot_b);
    if ((int16_t)(acc) > (int16_t)(slot_a)) { goto L_0097; }
    goto L_0172;
L_0097:
    acc = (uint16_t)bank1_acq_param_query(slot_b, 0x000DU, slot_c, seg_ss);
    if ((uint16_t)(slot_c) == (uint16_t)(0U)) { goto L_00B4; }
    goto L_0172;
L_00B4:
    slot_b = (uint16_t)(slot_b - 1U);
    goto L_008C;
L_00B9:
    slot_a = (uint16_t)(slot_a - 1U);
    slot_b = (uint16_t)(slot_b - 1U);
L_00BF:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) > (int16_t)(slot_b)) { goto L_0101; }
    acc = (uint16_t)bank1_trace_attr_query(slot_a, 1U, slot_d, seg_ss);
    if ((uint16_t)(slot_d) != (uint16_t)(0U)) { goto L_00FC; }
    if ((int16_t)(slot_a) < (int16_t)(8U)) { goto L_0101; }
    acc = (uint16_t)gpib_query_scale_unit_str(slot_a);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_0101; }
    slot_h = (uint16_t)(1U);
L_00FC:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_00BF;
L_0101:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) <= (int16_t)(slot_b)) { goto L_0135; }
    acc = (uint16_t)switch_rom_bank(slot_g);
    if ((uint16_t)(slot_h) != (uint16_t)(0U)) { goto L_011D; }
    goto L_01E1;
L_011D:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x0107U);
    acc = (uint16_t)(0x0107U);
    goto L_01F6;
L_0135:
    acc = (uint16_t)(slot_b);
    if ((int16_t)(acc) <= (int16_t)(slot_a)) { goto L_0172; }
    acc = (uint16_t)bank1_trace_attr_query(slot_b, 1U, slot_d, seg_ss);
    if ((uint16_t)(slot_d) != (uint16_t)(0U)) { goto L_016D; }
    if ((int16_t)(slot_b) < (int16_t)(8U)) { goto L_0172; }
    acc = (uint16_t)gpib_query_scale_unit_str(slot_b);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_0172; }
L_016D:
    slot_b = (uint16_t)(slot_b - 1U);
    goto L_0135;
L_0172:
    acc = (uint16_t)switch_rom_bank(slot_g);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_e = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x0360U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x390U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x392U), (uint16_t)(data));
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0148U));
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    acc = (uint16_t)(slot_b);
    mem_write16(seg_ds, (uint16_t)(dst + 0x382U), (uint16_t)(acc));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, 1U);
    slot_f = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_01F6; }
    if ((uint16_t)(slot_e) != (uint16_t)(0U)) { goto L_01DD; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_01DD:
    acc = (uint16_t)(acc - acc);
    goto L_01F6;
L_01E1:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010DU);
    acc = (uint16_t)(0x010DU);
L_01F6:
    return acc;
}

/**
 * @brief gpib_cmd_bank1_scale_query @ E77C:0F61 (phys 0xE8721, 295 B, 104 insns)
 *        Query Bank 1 vertical/horizontal scale parameter over GPIB
 */
uint16_t gpib_cmd_bank1_scale_query(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    (void)slot_e;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    acc = (uint16_t)(acc + 0xFFFFU);
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(0U)) { goto L_0024; }
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    if ((int16_t)(acc) < (int16_t)(mem_read16(seg_ds, dst))) { goto L_003C; }
L_0024:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00FBU);
    acc = (uint16_t)(0x00FBU);
    goto L_0121;
L_003C:
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)gpib_fetch_param_entry(acc);
    if ((acc) == 0U) { goto L_0065; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010DU);
    acc = (uint16_t)(0x010DU);
    goto L_0121;
L_0065:
    acc = (uint16_t)switch_rom_bank(1U);
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)bank1_param_format_helper(slot_a, 7U, slot_c, seg_ss);
    acc = (uint16_t)bank1_param_format_helper(slot_a, 0x0015U, slot_d, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_b);
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_010B; }
    if ((uint16_t)(slot_d) != (uint16_t)(0U)) { goto L_010B; }
    if ((int16_t)(slot_a) < (int16_t)(8U)) { goto L_00C9; }
    acc = (uint16_t)gpib_query_scale_unit_str(slot_a);
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_010B; }
L_00C9:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x014AU));
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(dst + 0x382U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(0x014CU));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x0360U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x390U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x392U), (uint16_t)(data));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, 1U);
    slot_e = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0121; }
L_010B:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
L_0121:
    return acc;
}

/**
 * @brief gpib_cmd_bank1_trace_query @ E77C:1088 (phys 0xE8848, 699 B, 235 insns)
 *        Query Bank 1 trace descriptor parameter over GPIB
 */
uint16_t gpib_cmd_bank1_trace_query(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    (void)slot_e;
    slot_g = (uint16_t)(0U);
    slot_h = (uint16_t)(0U);
    acc = (uint16_t)switch_rom_bank(1U);
    slot_f = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x380U)));
    acc = (uint16_t)(acc + 0xFFFFU);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x382U)));
    acc = (uint16_t)(acc + 0xFFFFU);
    slot_b = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(0U)) { goto L_0057; }
    if ((int16_t)(slot_b) < (int16_t)(0U)) { goto L_0057; }
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0057; }
    acc = (uint16_t)(slot_b);
    if ((int16_t)(acc) < (int16_t)(mem_read16(seg_ds, dst))) { goto L_007A; }
L_0057:
    acc = (uint16_t)switch_rom_bank(slot_f);
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00FBU);
    acc = (uint16_t)(0x00FBU);
    goto L_02B5;
L_007A:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) > (int16_t)(slot_b)) { goto L_00E3; }
    acc = (uint16_t)bank1_trace_attr_query(slot_a, 1U, slot_c, seg_ss);
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_00B7; }
    if ((int16_t)(slot_a) < (int16_t)(8U)) { goto L_00BC; }
    acc = (uint16_t)gpib_query_scale_unit_str(slot_a);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_00BC; }
    slot_g = (uint16_t)(1U);
L_00B7:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_007A;
L_00BC:
    acc = (uint16_t)bank1_trace_get_slot_desc(slot_a, 1U, slot_i, seg_ss);
    if ((int16_t)(slot_a) >= (int16_t)(8U)) { goto L_00E3; }
    if ((uint16_t)(slot_i) == (uint16_t)(0U)) { goto L_00E3; }
    slot_h = (uint16_t)(1U);
    goto L_00B7;
L_00E3:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) > (int16_t)(slot_b)) { goto L_00EE; }
    goto L_01EE;
L_00EE:
    if ((uint16_t)(slot_g) == (uint16_t)(0U)) { goto L_0117; }
    acc = (uint16_t)switch_rom_bank(slot_f);
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x0107U);
    acc = (uint16_t)(0x0107U);
    goto L_02B5;
L_0117:
    if ((uint16_t)(slot_h) == (uint16_t)(0U)) { goto L_0140; }
    acc = (uint16_t)switch_rom_bank(slot_f);
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x011DU);
    acc = (uint16_t)(0x011DU);
    goto L_02B5;
L_0140:
    slot_a = (uint16_t)(0U);
L_0145:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x380U)));
    acc = (uint16_t)(acc + 0xFFFFU);
    if ((uint16_t)(acc) <= (uint16_t)(slot_a)) { goto L_0196; }
    acc = (uint16_t)bank1_trace_attr_query(slot_a, 1U, slot_c, seg_ss);
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_0191; }
L_016E:
    acc = (uint16_t)switch_rom_bank(slot_f);
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010DU);
    acc = (uint16_t)(0x010DU);
    goto L_02B5;
L_0191:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_0145;
L_0196:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x382U)));
    slot_b = (uint16_t)(acc);
L_01A0:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    acc = (uint16_t)(slot_b);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_01CB; }
    acc = (uint16_t)bank1_trace_attr_query(slot_b, 1U, slot_c, seg_ss);
    if ((uint16_t)(slot_c) == (uint16_t)(0U)) { goto L_016E; }
    slot_b = (uint16_t)(slot_b + 1U);
    goto L_01A0;
L_01CB:
    acc = (uint16_t)switch_rom_bank(slot_f);
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00FAU);
    acc = (uint16_t)(0x00FAU);
    goto L_02B5;
L_01EE:
    acc = (uint16_t)(slot_b);
    if ((int16_t)(acc) <= (int16_t)(slot_a)) { goto L_022B; }
    acc = (uint16_t)bank1_trace_attr_query(slot_b, 1U, slot_c, seg_ss);
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_0226; }
    if ((int16_t)(slot_b) < (int16_t)(8U)) { goto L_022B; }
    acc = (uint16_t)gpib_query_scale_unit_str(slot_b);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_022B; }
L_0226:
    slot_b = (uint16_t)(slot_b - 1U);
    goto L_01EE;
L_022B:
    acc = (uint16_t)switch_rom_bank(slot_f);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_d = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36CU)));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFEU)) { goto L_0257; }
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00CCU));
    goto L_0260;
L_0257:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00CBU));
L_0260:
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x0360U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x390U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x392U), (uint16_t)(data));
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0149U));
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    acc = (uint16_t)(slot_b);
    mem_write16(seg_ds, (uint16_t)(dst + 0x382U), (uint16_t)(acc));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, 1U);
    slot_e = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_02B5; }
    if ((uint16_t)(slot_d) != (uint16_t)(0U)) { goto L_02B3; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_02B3:
    acc = (uint16_t)(acc - acc);
L_02B5:
    return acc;
}

/**
 * @brief gpib_cmd_bank1_trace_list @ E77C:1343 (phys 0xE8B03, 230 B, 84 insns)
 *        Enumerate active Bank 1 traces for GPIB query
 */
uint16_t gpib_cmd_bank1_trace_list(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    (void)base;
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE8U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_0017; }
    goto L_00CB;
L_0017:
    acc = (uint16_t)switch_rom_bank(1U);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE8U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE8U + 2U));
    acc = (uint16_t)bank1_trace_get_slot_desc(mem_read16(seg_ds, dst), 1U, slot_a, seg_ss);
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE8U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE8U + 2U));
    acc = (uint16_t)bank1_param_format_helper(mem_read16(seg_ds, dst), 0x0011U, slot_b, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_c);
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_00CB; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36CU)));
    acc = (uint16_t)(acc - 0x013DU);
    if ((uint16_t)(acc) > (uint16_t)(0x000FU)) { goto L_00CB; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    acc = (uint16_t)rt_common_helper_ad();
    cnt = (uint16_t)(cnt + mem_read16(seg_ds, 0xE14U) + (uint16_t)carry_flag);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x0EU + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x0EU + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x0EU + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x0EU + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xE8U + (uint16_t)carry_flag));
    frame_bp = (uint16_t)(frame_bp + acc + (uint16_t)carry_flag);
    frame_bp = (uint16_t)(frame_bp + acc + (uint16_t)carry_flag);
    frame_bp = (uint16_t)(frame_bp + acc + (uint16_t)carry_flag);
    cnt = (uint16_t)(cnt + mem_read16(seg_ds, 0xE14U) + (uint16_t)carry_flag);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x0EU + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xE8U + (uint16_t)carry_flag));
    frame_bp = (uint16_t)(frame_bp + mem_read16(seg_ds, 0x3EC5U) + (uint16_t)carry_flag);
    acc = (uint16_t)rt_common_helper_ae();
    acc = (uint16_t)(acc + 0xC540U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    src = (uint16_t)(arg_a);
    seg_es = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 0x380U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x382U), (uint16_t)(acc));
    acc = (uint16_t)gpib_cmd_bank1_trace_query(0U, 0U);
    goto L_00DD;
L_00CB:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00F6U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
L_00DD:
    stk_sp = (uint16_t)(stk_sp + 4U);
    return acc;
}

/**
 * @brief gpib_cmd_query_param_db @ E77C:1429 (phys 0xE8BE9, 529 B, 176 insns)
 *        Query parameter database via trampoline and format GPIB reply
 */
uint16_t gpib_cmd_query_param_db(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    (void)slot_g;
    slot_h = (uint16_t)(0U);
    slot_a = (uint16_t)(0U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x360U)));
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_c = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    src = (uint16_t)(mem_read16(0xE77CU, 0x1BECU));
    seg_es = mem_read16(0xE77CU, (uint16_t)(0x1BECU + 2U));
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF0U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - mem_read16(seg_es, src));
    if ((int16_t)(acc) <= 0) { goto L_0060; }
    if ((uint16_t)(slot_b) == (uint16_t)(0x012CU)) { goto L_0060; }
    if ((uint16_t)(slot_b) == (uint16_t)(0x00DDU)) { goto L_0060; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00DCU);
    acc = (uint16_t)(0x00DCU);
    goto L_020B;
L_0060:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BECU));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BECU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_d = (uint16_t)(acc);
L_006A:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF0U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF0U + 2U));
    acc = (uint16_t)(slot_d);
    if ((int16_t)(acc) <= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0079; }
    goto L_019A;
L_0079:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF4U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF4U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_00A6; }
    acc = (uint16_t)call_bank1_param_db_get(4U, 0x000DU, slot_d, slot_f, seg_ss);
    if ((uint16_t)(slot_f) != (uint16_t)(0U)) { goto L_00E2; }
L_00A1:
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_006A;
L_00A6:
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
    acc = (uint16_t)call_bank1_param_db_get(acc, 1U, acc, slot_e, seg_ss);
    if ((uint16_t)(slot_e) == (uint16_t)(1U)) { goto L_00A1; }
    if ((int16_t)(slot_d) <= (int16_t)(8U)) { goto L_00E2; }
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
    acc = (uint16_t)gpib_query_scale_unit_str(acc);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_00E2; }
    slot_h = (uint16_t)(1U);
    goto L_00A1;
L_00E2:
    slot_a = (uint16_t)(1U);
    if ((uint16_t)(slot_b) == (uint16_t)(0x012CU)) { goto L_00F5; }
    if ((uint16_t)(slot_b) != (uint16_t)(0x00DDU)) { goto L_010A; }
L_00F5:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00DDU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0171U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
L_010A:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_d);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_g = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_012A; }
    goto L_020B;
L_012A:
    if ((uint16_t)(slot_b) == (uint16_t)(0x012CU)) { goto L_0134; }
    goto L_00A1;
L_0134:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0148U));
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF4U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF4U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_014C; }
    acc = (uint16_t)(slot_d);
    goto L_0150;
L_014C:
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
L_0150:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x382U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0059U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x003EU));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x0360U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x390U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x392U), (uint16_t)(data));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, 1U);
    slot_g = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0198; }
    goto L_00A1;
L_0198:
    goto L_020B;
L_019A:
    if ((uint16_t)(slot_a) == (uint16_t)(0U)) { goto L_01B8; }
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_01B4; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_01B4:
    acc = (uint16_t)(acc - acc);
    goto L_020B;
L_01B8:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF4U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF4U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_01D9; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010EU);
    acc = (uint16_t)(0x010EU);
    goto L_020B;
L_01D9:
    if ((uint16_t)(slot_h) == (uint16_t)(0U)) { goto L_01F6; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x0107U);
    acc = (uint16_t)(0x0107U);
    goto L_020B;
L_01F6:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010DU);
    acc = (uint16_t)(0x010DU);
L_020B:
    return acc;
}

/**
 * @brief gpib_cmd_bank1_wfm_query @ E77C:163A (phys 0xE8DFA, 375 B, 83 insns)
 *        Query Bank 1 waveform metadata over GPIB
 */
uint16_t gpib_cmd_bank1_wfm_query(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_d;
    slot_d = (uint16_t)(1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    acc = (uint16_t)(acc + 0xFFFFU);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(1U);
    slot_e = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(0U)) { goto L_003B; }
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) < (int16_t)(mem_read16(seg_ds, dst))) { goto L_0042; }
L_003B:
    slot_d = (uint16_t)(0x00FBU);
    goto L_0098;
L_0042:
    acc = (uint16_t)bank1_trace_attr_query(slot_a, 1U, slot_b, seg_ss);
    if ((uint16_t)(slot_b) != (uint16_t)(1U)) { goto L_0063; }
    slot_d = (uint16_t)(0x010DU);
    goto L_0098;
L_0063:
    if ((int16_t)(slot_a) >= (int16_t)(8U)) { goto L_008A; }
    acc = (uint16_t)bank1_trace_get_slot_desc(slot_a, 1U, slot_c, seg_ss);
    if ((uint16_t)(slot_c) == (uint16_t)(0U)) { goto L_0098; }
    slot_d = (uint16_t)(0x011DU);
    goto L_0098;
L_008A:
    acc = (uint16_t)gpib_query_scale_unit_str(slot_a);
    slot_d = (uint16_t)(acc);
L_0098:
    acc = (uint16_t)bank1_param_format_helper(slot_a, 0x0011U, slot_f, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_e);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x37AU)));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_00C9; }
    mem_write16(seg_ds, (uint16_t)(dst + 0x37AU), (uint16_t)(0xFFFEU));
L_00C9:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x37AU)));
    base = (uint16_t)(0x1727U);
    cnt = (uint16_t)(8U);
L_00E2:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_00E2; }
    return acc;
}

/**
 * @brief gpib_cmd_query_channel_attr @ E77C:17B1 (phys 0xE8F71, 329 B, 105 insns)
 *        Query channel attribute and format GPIB response
 */
uint16_t gpib_cmd_query_channel_attr(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_c;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(8U)) { goto L_0021; }
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE2U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE2U + 2U));
    if ((int16_t)(acc) <= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0039; }
L_0021:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00FBU);
    acc = (uint16_t)(0x00FBU);
    goto L_0143;
L_0039:
    acc = (uint16_t)gpib_fetch_param_entry(slot_a);
    if ((acc) == 0U) { goto L_0060; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x010DU);
    acc = (uint16_t)(0x010DU);
    goto L_0143;
L_0060:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_b = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x000AU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0152U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_c = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_00A0; }
    goto L_0143;
L_00A0:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_query_channel_state(arg_a, arg_b, acc);
    if ((acc) != 0U) { goto L_00DD; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0074U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0175U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_c = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0143; }
L_00DD:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00A9U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x00C2U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_c = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0143; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00ABU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x00C0U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_c = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_0143; }
    if ((uint16_t)(slot_b) != (uint16_t)(0U)) { goto L_0141; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_0141:
    acc = (uint16_t)(acc - acc);
L_0143:
    return acc;
}

/**
 * @brief gpib_cmd_emit_separator @ E77C:18FA (phys 0xE90BA, 30 B, 15 insns)
 *        Emit GPIB response field separator
 */
uint16_t gpib_cmd_emit_separator(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x009DU);
    acc = (uint16_t)(0x009DU);
    return acc;
}

/**
 * @brief gpib_cmd_emit_keyword_val @ E77C:1918 (phys 0xE90D8, 56 B, 23 insns)
 *        Emit GPIB keyword-value pair to response stream
 */
uint16_t gpib_cmd_emit_keyword_val(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BF8U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BF8U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0026; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00F3U);
    acc = (uint16_t)(0x00F3U);
    goto L_0034;
L_0026:
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
L_0034:
    return acc;
}

/**
 * @brief gpib_cmd_emit_terminator @ E77C:1950 (phys 0xE9110, 23 B, 12 insns)
 *        Emit GPIB response line terminator
 */
uint16_t gpib_cmd_emit_terminator(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
    return acc;
}

/**
 * @brief gpib_cmd_sync_exec_task @ E77C:1967 (phys 0xE9127, 51 B, 21 insns)
 *        Synchronize GPIB command with Bank 1 executive task via IPC
 */
uint16_t gpib_cmd_sync_exec_task(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0158U));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x0360U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x390U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x392U), (uint16_t)(data));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, 1U);
    return acc;
}

/**
 * @brief gpib_cmd_emit_quoted_string @ E77C:199A (phys 0xE915A, 81 B, 33 insns)
 *        Emit quoted ASCII string to GPIB response stream
 */
uint16_t gpib_cmd_emit_quoted_string(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x0256U);
    acc = (uint16_t)gpib_escape_quoted_string(acc, arg_b);
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(0U)) { goto L_0036; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    goto L_004B;
L_0036:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00DBU);
    acc = (uint16_t)(0x00DBU);
L_004B:
    return acc;
}

/**
 * @brief gpib_cmd_emit_indexed_param @ E77C:19EB (phys 0xE91AB, 146 B, 50 insns)
 *        Emit indexed parameter value to GPIB response stream
 */
uint16_t gpib_cmd_emit_indexed_param(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BFCU));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BFCU + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_0077; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_c = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00FCU));
    slot_b = (uint16_t)(0U);
L_002D:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BFCU));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BFCU + 2U));
    acc = (uint16_t)(slot_b);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_005E; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_a = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_008C; }
    slot_b = (uint16_t)(slot_b + 1U);
    goto L_002D;
L_005E:
    if ((uint16_t)(slot_c) != (uint16_t)(0U)) { goto L_0072; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_0072:
    acc = (uint16_t)(slot_a);
    goto L_008C;
L_0077:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00DAU);
    acc = (uint16_t)(0x00DAU);
L_008C:
    return acc;
}

/**
 * @brief gpib_cmd_emit_bool_state @ E77C:1A7D (phys 0xE923D, 61 B, 26 insns)
 *        Emit ON/OFF boolean state to GPIB response stream
 */
uint16_t gpib_cmd_emit_bool_state(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    if ((uint16_t)(acc) <= (uint16_t)(3U)) { goto L_0029; }
    acc = (uint16_t)bank0_gpib_emit_token(dst, arg_b, 0x00D7U);
    acc = (uint16_t)(slot_a);
    goto L_0037;
L_0029:
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
L_0037:
    return acc;
}

/**
 * @brief gpib_cmd_query_meas_value @ E77C:1ABA (phys 0xE927A, 202 B, 81 insns)
 *        Query Bank 0 measurement UI value and emit GPIB response
 */
uint16_t gpib_cmd_query_meas_value(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xE77CU;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    double fpu_st[8] = { 0.0 };
    (void)slot_e;
    src = (uint16_t)(arg_c);
    if ((uint16_t)(src) != (uint16_t)(0x13AFU)) { goto L_0042; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    fpu_push(fpu_st, mem_read_f64(seg_ds, (uint16_t)(dst + 0x384U)));
    fpu_push_double();
    acc = (uint16_t)fpu_trunc_to_int();
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_dispatch(acc, 2U, slot_d, seg_ss);
L_003D:
    acc = (uint16_t)(acc - acc);
    goto L_00C4;
L_0042:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_format_val(acc, 2U, slot_d, seg_ss);
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0070; }
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1C00U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1C00U + 2U));
    goto L_0075;
L_0070:
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1C04U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1C04U + 2U));
L_0075:
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x008CU, mem_read16(seg_ds, dst));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)sprintf_ret_buf(slot_b, slot_a, 0x1C10U, seg_cs, slot_d);
    acc = (uint16_t)gpib_write_cstr_response(arg_a, arg_b, slot_c, seg_ss);
    slot_e = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_00C4; }
    goto L_003D;
L_00C4:
    return acc;
}

/**
 * @brief gpib_cmd_emit_float_val @ E77C:1B84 (phys 0xE9344, 156 B, 55 insns)
 *        Format and emit FPU floating-point value to GPIB response
 */
uint16_t gpib_cmd_emit_float_val(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    double fpu_st[8] = { 0.0 };
    (void)slot_a;
    dst = (uint16_t)(mem_read16(0xE77CU, 0x1BE8U));
    seg_ds = mem_read16(0xE77CU, (uint16_t)(0x1BE8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) { goto L_002A; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    goto L_003F;
L_002A:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00FAU);
    acc = (uint16_t)(0x00FAU);
L_003F:
    return acc;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    mem_write8(seg_ds, (uint16_t)(base + 0xE18U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xE18U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + 0xF18U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xF18U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + 0x1018U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x1018U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + 0x18U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x18U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x4128U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x4128U)) + hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ds, 0x22BU, (uint8_t)(mem_read8(seg_ds, 0x22BU) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src + 1U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 1U)) + lo8(base)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(base)));
    acc = (uint16_t)(0x002BU);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    return acc;
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(acc)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + lo8(acc)));
    mem_write8(seg_ds, 0x64U, (uint8_t)(mem_read8(seg_ds, 0x64U) + hi8(acc)));
    return acc;
}

/**
 * @brief gpib_get_response_mode @ E93E:0000 (phys 0xE93E0, 28 B, 15 insns)
 *        Return current GPIB response formatting mode flags
 */
uint16_t gpib_get_response_mode(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB24U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB24U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_0016; }
    acc = (uint16_t)(1U);
    goto L_0018;
L_0016:
    acc = (uint16_t)(acc - acc);
L_0018:
    return acc;
}

/**
 * @brief gpib_fetch_param_entry @ E93E:001C (phys 0xE93FC, 48 B, 26 insns)
 *        Fetch parameter database entry via cross-bank trampoline
 */
uint16_t gpib_fetch_param_entry(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc - 1U);
    acc = (uint16_t)call_bank1_param_db_get(acc, 1U, acc, slot_a, seg_ss);
    if ((uint16_t)(slot_a) != (uint16_t)(1U)) { goto L_0028; }
    acc = (uint16_t)(1U);
    goto L_002A;
L_0028:
    acc = (uint16_t)(acc - acc);
L_002A:
    return acc;
}

/**
 * @brief gpib_write_response_bytes @ E93E:004C (phys 0xE942C, 139 B, 47 insns)
 *        Write response bytes to active GPIB or RS-232 output channel
 */
uint16_t gpib_write_response_bytes(uint16_t arg_a, uint16_t arg_b)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0048; }
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB28U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB28U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x0360U);
    acc = (uint16_t)comm_parse_command_line(acc);
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB28U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB28U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0044; }
    goto L_007D;
L_0044:
    acc = (uint16_t)(acc - acc);
    goto L_0087;
L_0048:
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB30U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB30U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x0360U);
    acc = (uint16_t)comm_format_and_send_reply(acc);
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB30U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB30U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0044; }
L_007D:
    acc = (uint16_t)bank0_gpib_flush_reply(mem_read16(seg_ds, dst), 0U, 0U, 0U, 0U);
L_0087:
    return acc;
}

/**
 * @brief gpib_ipc_exec_roundtrip @ E93E:00D7 (phys 0xE94B7, 182 B, 67 insns)
 *        Send IPC request to executive task and wait for reply
 */
uint16_t gpib_ipc_exec_roundtrip(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_acquire(mem_read16(seg_ds, dst));
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x0374U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, (uint16_t)(dst + 0x39EU)), acc, arg_b, 0x0022U, 1U);
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB38U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB38U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    vrtx_qwait(mem_read16(seg_ds, (uint16_t)(dst + 0x376U)));
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)ipc_recv_msg(mem_read16(seg_ds, (uint16_t)(dst + 0x374U)), slot_d, seg_ss, 0x0040U, acc);
    if ((acc) == 0U) { goto L_009B; }
    if ((uint16_t)(arg_c) == (uint16_t)(0U)) { goto L_0094; }
    acc = (uint16_t)bank0_gpib_flush_reply(slot_c, slot_b, seg_ss, arg_a, arg_b);
    slot_a = (uint16_t)(acc);
    goto L_00A0;
L_0094:
    slot_a = (uint16_t)(1U);
    goto L_00A0;
L_009B:
    slot_a = (uint16_t)(0U);
L_00A0:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_wait(mem_read16(seg_ds, dst));
    acc = (uint16_t)(slot_a);
    return acc;
}

/**
 * @brief gpib_query_head_slot_info @ E93E:018D (phys 0xE956D, 140 B, 55 insns)
 *        Query Bank 1 channel/sampling head slot descriptor
 */
uint16_t gpib_query_head_slot_info(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    acc = (uint16_t)switch_rom_bank(1U);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)bank1_head_slot_query(arg_a, 4U, slot_c, seg_ss);
    acc = (uint16_t)bank1_trace_get_slot_desc(arg_a, 0x0027U, slot_b, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_a);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)banked_svc_helper_af(acc);
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_0072; }
    acc = (uint16_t)(slot_b);
    if ((int16_t)(acc) < (int16_t)(slot_c)) { goto L_0075; }
L_0072:
    acc = (uint16_t)(slot_c);
L_0075:
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(slot_a);
    acc = (uint16_t)(slot_d);
    return acc;
}

/**
 * @brief gpib_write_cstr_response @ E93E:0219 (phys 0xE95F9, 71 B, 25 insns)
 *        Write NUL-terminated string to GPIB/RS-232 response stream
 */
uint16_t gpib_write_cstr_response(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0xFFFCU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(arg_d);
    mem_write16(seg_ds, (uint16_t)(dst + 0x370U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x372U), (uint16_t)(data));
    acc = (uint16_t)str_len_far(arg_c, arg_d);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x36EU), (uint16_t)(acc));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    return acc;
}

/**
 * @brief gpib_query_channel_state @ E93E:0260 (phys 0xE9640, 203 B, 77 insns)
 *        Query Bank 1 channel state for GPIB response
 */
uint16_t gpib_query_channel_state(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x36AU)));
    acc = (uint16_t)(acc + 0xFFFFU);
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) < (int16_t)(0U)) { goto L_0024; }
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB3CU));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB3CU + 2U));
    if ((int16_t)(acc) < (int16_t)(mem_read16(seg_ds, dst))) { goto L_0042; }
L_0024:
    if ((uint16_t)(arg_c) == (uint16_t)(0U)) { goto L_003C; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x00E6U);
L_003C:
    acc = (uint16_t)(0x00E6U);
    goto L_00C5;
L_0042:
    acc = (uint16_t)switch_rom_bank(1U);
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)bank1_channel_state_query(slot_a, 3U, slot_b, seg_ss);
    acc = (uint16_t)bank1_trace_attr_query(slot_a, 8U, slot_c, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_d);
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)gpib_fetch_param_entry(acc);
    if ((acc) == 0U) { goto L_00B2; }
    if ((uint16_t)(arg_c) == (uint16_t)(0U)) { goto L_00AD; }
    acc = (uint16_t)(0x00E7U);
L_009E:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, acc);
L_00AD:
    acc = (uint16_t)(0x00E7U);
    goto L_00C5;
L_00B2:
    if ((uint16_t)(slot_b) == (uint16_t)(1U)) { goto L_00C3; }
    if ((uint16_t)(arg_c) == (uint16_t)(0U)) { goto L_00AD; }
    acc = (uint16_t)(0x0105U);
    goto L_009E;
L_00C3:
    acc = (uint16_t)(acc - acc);
L_00C5:
    return acc;
}

/**
 * @brief gpib_format_response_table @ E93E:032B (phys 0xE970B, 1224 B, 15 insns)
 *        Format structured GPIB response from descriptor table
 */
uint16_t gpib_format_response_table(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x368U)));
    base = (uint16_t)(0x034BU);
    cnt = (uint16_t)(5U);
L_0015:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0015; }
    return acc;
}

/**
 * @brief gpib_query_scale_unit_str @ E93E:07F3 (phys 0xE9BD3, 214 B, 83 insns)
 *        Query Bank 1 scale factor and format unit string
 */
uint16_t gpib_query_scale_unit_str(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    acc = (uint16_t)switch_rom_bank(1U);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank1_scale_get_factor(arg_a, slot_d, seg_ss, acc);
    acc = (uint16_t)switch_rom_bank(slot_a);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_d)));
    acc = (uint16_t)(acc - 0x0041U);
    if ((uint16_t)(acc) > (uint16_t)(0x000CU)) { goto L_0085; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 8U)) | hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 8U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 8U)) | hi8(data)));
    if ((int8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 8U))) < 0) { goto L_005C; }
    if ((int8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 8U))) < 0) { goto L_005E; }
    if ((int8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 8U))) < 0) { goto L_0060; }
    if ((int8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 8U))) < 0) { goto L_0062; }
L_005C:
    if (true) { goto L_0066; }
L_005E:
L_0060:
L_0062:
    base = set_hi8(base, (uint8_t)(hi8(base) | lo8(acc)));
    src = (uint16_t)(src + 1U);
L_0066:
    return acc;
    goto L_0085;
    slot_e = (uint16_t)(7U);
    goto L_0085;
    slot_e = (uint16_t)(0x0027U);
    goto L_0085;
    slot_e = (uint16_t)(0x0047U);
    goto L_0085;
    slot_e = (uint16_t)(0x0067U);
L_0085:
    acc = set_lo8(acc, (uint8_t)(lo8(slot_c)));
    acc = (uint16_t)(acc - 0x0030U);
    slot_f = (uint16_t)(acc);
    if ((uint8_t)(lo8(slot_b)) == (uint8_t)(0U)) { goto L_00AB; }
    acc = set_lo8(acc, (uint8_t)(lo8(slot_b)));
    dst = (uint16_t)(acc);
    acc = (uint16_t)(slot_f);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE93EU, 0xB5AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + dst);
    acc = (uint16_t)(acc - 0x0030U);
    slot_f = (uint16_t)(acc);
L_00AB:
    acc = (uint16_t)(slot_f);
    acc = (uint16_t)(acc + slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE93EU, 0xB58U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE93EU, 0xB54U));
    seg_ds = (uint16_t)(mem_read16(0xE93EU, 0xB56U));
    if (((mem_read16(seg_ds, dst)) & (0x0100U)) == 0U) { goto L_00CD; }
    acc = (uint16_t)(1U);
    goto L_00D0;
L_00CD:
    acc = (uint16_t)(0x0107U);
L_00D0:
    return acc;
}

/**
 * @brief gpib_escape_quoted_string @ E93E:08C9 (phys 0xE9CA9, 552 B, 199 insns)
 *        Escape and format quoted string for IEEE-488.2 output
 */
uint16_t gpib_escape_quoted_string(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    (void)slot_e;
    slot_a = (uint16_t)(0U);
L_000E:
    acc = (uint16_t)str_len_far(arg_a, arg_b);
    if ((int16_t)(acc) < (int16_t)(slot_a)) { goto L_0041; }
    base = (uint16_t)(frame_bp);
    base = (uint16_t)(base + slot_a);
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst + arg_a);
    seg_ds = (uint16_t)(arg_b);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = (uint16_t)(acc & 0xFFDFU);
    mem_write8(seg_es, (uint16_t)(base - 0x8EU), (uint8_t)(lo8(acc)));
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_000E;
L_0041:
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8EU))));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst - 0x0041U);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE93EU, 0xB5CU));
    seg_ds = (uint16_t)(mem_read16(0xE93EU, 0xB5EU));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    src = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_0065; }
    goto L_021F;
L_0065:
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8EU))));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst - 0x0041U);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE93EU, 0xB5CU));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_d = (uint16_t)(0U);
    slot_c = (uint16_t)(1U);
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB60U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB60U + 2U));
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE93EU, 0xB64U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
L_009F:
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_c);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)))) { goto L_00D0; }
    base = (uint16_t)(frame_bp);
    base = (uint16_t)(base + acc);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, (uint16_t)(base - 0x8EU))));
    cnt = (uint16_t)(acc);
    base = (uint16_t)(slot_f);
    seg_es = seg_ds;
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    if ((uint8_t)(lo8(acc)) != (uint8_t)(mem_read8(seg_ds, dst))) { goto L_00D0; }
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_009F;
L_00D0:
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_c);
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)))) { goto L_00DE; }
    goto L_01A3;
L_00DE:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x94U), (uint16_t)(acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x92U), (uint16_t)(data));
    base = (uint16_t)(slot_f);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 8U)));
    dst = (uint16_t)(dst + acc);
    seg_ds = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x92U)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 1U))));
    mem_write8(seg_ss, (uint16_t)(frame_bp - 0x90U), (uint8_t)(lo8(acc)));
    dst = (uint16_t)(frame_bp);
    dst = (uint16_t)(dst + slot_c);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 0x8EU))));
    mem_write8(seg_ss, (uint16_t)(frame_bp - 0x8FU), (uint8_t)(lo8(acc)));
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8FU))) & (0x80U)) == 0U) { goto L_0118; }
    goto L_019B;
L_0118:
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8FU))));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + 1U);
    dst = (uint16_t)(dst + mem_read16(0xE93EU, 0xB66U));
    seg_ds = (uint16_t)(mem_read16(0xE93EU, 0xB68U));
    if (((mem_read8(seg_ds, dst)) & (8U)) != 0U) { goto L_0156; }
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8FU))));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + 1U);
    dst = (uint16_t)(dst + mem_read16(0xE93EU, 0xB66U));
    if (((mem_read8(seg_ds, dst)) & (3U)) != 0U) { goto L_0156; }
    if ((uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8FU))) == (uint8_t)(0x5FU)) { goto L_0156; }
    if ((uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8FU))) == (uint8_t)(0x2FU)) { goto L_0156; }
    if ((uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x8FU))) != (uint8_t)(0x2EU)) { goto L_019B; }
L_0156:
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp - 0x90U))) & (0x80U)) != 0U) { goto L_019B; }
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x90U))));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + 1U);
    dst = (uint16_t)(dst + mem_read16(0xE93EU, 0xB66U));
    seg_ds = (uint16_t)(mem_read16(0xE93EU, 0xB68U));
    if (((mem_read8(seg_ds, dst)) & (8U)) != 0U) { goto L_01A3; }
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x90U))));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + 1U);
    dst = (uint16_t)(dst + mem_read16(0xE93EU, 0xB66U));
    if (((mem_read8(seg_ds, dst)) & (3U)) != 0U) { goto L_01A3; }
    if ((uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x90U))) == (uint8_t)(0x5FU)) { goto L_01A3; }
    if ((uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x90U))) == (uint8_t)(0x2FU)) { goto L_01A3; }
    if ((uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp - 0x90U))) == (uint8_t)(0x2EU)) { goto L_01A3; }
L_019B:
    slot_d = (uint16_t)(1U);
    slot_g = (uint16_t)(src);
L_01A3:
    src = (uint16_t)(src + 1U);
    acc = (uint16_t)(src);
    if ((int16_t)(acc) > (int16_t)(slot_b)) { goto L_01CF; }
    dst = (uint16_t)(mem_read16(0xE93EU, 0xB60U));
    seg_ds = mem_read16(0xE93EU, (uint16_t)(0xB60U + 2U));
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE93EU, 0xB64U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_c);
    if ((int16_t)(acc) < (int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)))) { goto L_01D9; }
    goto L_0214;
L_01CF:
    if ((int16_t)(src) > (int16_t)(slot_b)) { goto L_01D7; }
    goto L_009F;
L_01D7:
    goto L_0214;
L_01D9:
    slot_a = (uint16_t)(0U);
L_01DE:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) >= (int16_t)(slot_c)) { goto L_020C; }
    base = (uint16_t)(frame_bp);
    base = (uint16_t)(base + acc);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, (uint16_t)(base - 0x8EU))));
    cnt = (uint16_t)(acc);
    base = (uint16_t)(slot_f);
    seg_es = seg_ds;
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    if ((uint8_t)(lo8(acc)) != (uint8_t)(mem_read8(seg_ds, dst))) { goto L_020C; }
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_01DE;
L_020C:
    acc = (uint16_t)(slot_a);
    if ((uint16_t)(acc) == (uint16_t)(slot_c)) { goto L_01CF; }
L_0214:
    if ((uint16_t)(slot_d) == (uint16_t)(0U)) { goto L_021F; }
    acc = (uint16_t)(slot_g);
    goto L_0222;
L_021F:
    acc = (uint16_t)(0xFFFFU);
L_0222:
    return acc;
}

/**
 * @brief gpib_query_cal_module_revs @ E93E:0AF1 (phys 0xE9ED1, 127 B, 47 insns)
 *        Query Bank 1 calibration module revision identifiers
 */
uint16_t gpib_query_cal_module_revs(void)
{
    uint16_t prev_bank = switch_rom_bank(1U);
    uint16_t result = cal_verify_module_revisions();
    switch_rom_bank(prev_bank);
    return result;
}

/**
 * @brief gpib_query_dispatch_engine @ E9F5:0000 (phys 0xE9F50, 2688 B, 927 insns)
 *        Main GPIB/RS-232 query response dispatch engine
 */
uint16_t gpib_query_dispatch_engine(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xE9F5U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    uint16_t slot_n = 0U;
    uint16_t slot_o = 0U;
    uint16_t slot_p = 0U;
    uint16_t slot_q = 0U;
    uint16_t slot_r = 0U;
    uint16_t slot_s = 0U;
    double fpu_st[8] = { 0.0 };
    (void)slot_f;
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCBAU));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCBAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_0018; }
    goto L_04AA;
L_0018:
    acc = (uint16_t)gpib_write_response_bytes(arg_a, arg_b);
    return acc;
    slot_d = (uint16_t)(1U);
L_002E:
    if ((int16_t)(slot_d) > (int16_t)(8U)) { goto L_0067; }
    acc = (uint16_t)gpib_fetch_param_entry(slot_d);
    if ((acc) != 0U) { goto L_0062; }
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
    acc = (uint16_t)gpib_query_format_suffix(acc, arg_a, arg_b);
    slot_r = (uint16_t)(acc);
    if ((uint16_t)(slot_r) == (uint16_t)(0U)) { goto L_0062; }
    return acc;
L_0062:
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_002E;
L_0067:
    slot_e = (uint16_t)(0U);
L_006C:
    acc = (uint16_t)(slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCF0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(0xE9F5U, (uint16_t)(dst + 0xD60U)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    if ((int16_t)(acc) <= 0) { goto L_00CD; }
    acc = (uint16_t)(slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCF0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(0xE9F5U, (uint16_t)(src + 0xD62U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(acc));
    acc = (uint16_t)(slot_e);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCF0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(0xE9F5U, (uint16_t)(src + 0xD64U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_00C8; }
    return acc;
L_00C8:
    slot_e = (uint16_t)(slot_e + 1U);
    goto L_006C;
L_00CD:
    slot_d = (uint16_t)(0U);
L_00D2:
    if ((int16_t)(slot_d) >= (int16_t)(8U)) { goto L_011E; }
    dst = (uint16_t)(slot_d);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE9F5U, 0xCF2U));
    seg_ds = (uint16_t)(mem_read16(0xE9F5U, 0xCF4U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0119; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0139U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0175U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_cmd_query_param_wrapper(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_011E; }
    return acc;
L_0119:
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_00D2;
L_011E:
    slot_e = (uint16_t)(1U);
L_0123:
    if ((int16_t)(slot_e) <= (int16_t)(8U)) { goto L_012C; }
    goto L_027F;
L_012C:
    acc = (uint16_t)(slot_e);
    acc = (uint16_t)(acc - 1U);
    slot_d = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCD4U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + frame_bp);
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst - 0xC0U))) != (uint16_t)(0U)) { goto L_0148; }
    goto L_0279;
L_0148:
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0122U, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0152U, slot_g);
    acc = (uint16_t)sprintf_ret_len(slot_b, slot_a, 0x0DB7U, seg_cs, slot_e);
    slot_b = (uint16_t)(slot_b + acc);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x005BU, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x00E6U, slot_g);
    acc = (uint16_t)(slot_d);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCD4U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    dst = (uint16_t)(frame_bp);
    dst = (uint16_t)(dst + src);
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, (uint16_t)(dst - 0xBEU)));
    fpu_push_double();
    acc = (uint16_t)sprintf_ret_len(slot_b, slot_a, 0x0DBBU, seg_cs, 0U, 0U, 0U, 0U);
    slot_b = (uint16_t)(slot_b + acc);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x005DU, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x00E6U, slot_g);
    acc = (uint16_t)(slot_d);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCD4U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    dst = (uint16_t)(frame_bp);
    dst = (uint16_t)(dst + src);
    fpu_push(fpu_st, (double)mem_read_f32(seg_ds, (uint16_t)(dst - 0xBAU)));
    fpu_push_double();
    acc = (uint16_t)sprintf_ret_buf(slot_b, slot_a, 0x0DC1U, seg_cs, 0U, 0U, 0U, 0U);
    acc = (uint16_t)gpib_write_cstr_response(arg_a, arg_b, slot_c, seg_ss);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0279; }
    return acc;
L_0279:
    slot_e = (uint16_t)(slot_e + 1U);
    goto L_0123;
L_027F:
    if ((uint16_t)(slot_k) != (uint16_t)(0xFFFFU)) { goto L_0288; }
    goto L_0319;
L_0288:
    slot_k = (uint16_t)(slot_k + 1U);
    acc = (uint16_t)(slot_k);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0038U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, acc);
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0122U, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0152U, slot_g);
    acc = (uint16_t)sprintf_ret_buf(slot_b, slot_a, 0x0DC6U, seg_cs, slot_k);
    acc = (uint16_t)gpib_write_cstr_response(arg_a, arg_b, slot_c, seg_ss);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0319; }
    return acc;
L_0319:
    if ((uint16_t)(slot_l) == (uint16_t)(0xFFFFU)) { goto L_034E; }
    acc = (uint16_t)(slot_l);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xDCU), (uint16_t)(acc));
    acc = (uint16_t)switch_rom_bank(1U);
    slot_h = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_ag((uint16_t)(frame_bp - 0xE2U), seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_h);
L_034E:
    acc = (uint16_t)switch_rom_bank(1U);
    slot_h = (uint16_t)(acc);
    acc = (uint16_t)(slot_m);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xDAU), (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_ah((uint16_t)(frame_bp - 0xE2U), seg_ss);
    acc = (uint16_t)banked_svc_helper_ai(slot_n);
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCE6U));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCE6U + 2U));
    acc = (uint16_t)(slot_p);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(slot_o);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xDAU), (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_aj((uint16_t)(frame_bp - 0xE2U), seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_h);
    slot_e = (uint16_t)(0U);
L_03AC:
    dst = (uint16_t)(slot_e);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE9F5U, (uint16_t)(dst + 0xD40U)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    if ((int16_t)(acc) <= 0) { goto L_03F4; }
    src = (uint16_t)(slot_e);
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE9F5U, (uint16_t)(src + 0xD42U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_03EF; }
    return acc;
L_03EF:
    slot_e = (uint16_t)(slot_e + 1U);
    goto L_03AC;
L_03F4:
    if ((uint16_t)(slot_j) == (uint16_t)(0U)) { goto L_0466; }
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x003DU, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x00FBU, slot_g);
    acc = (uint16_t)str_copy_far(slot_b, slot_a, 0x0DC9U, seg_cs);
    acc = (uint16_t)gpib_write_cstr_response(arg_a, arg_b, slot_c, seg_ss);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0466; }
    return acc;
L_0466:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0172U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00C6U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(0U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0491; }
    return acc;
L_0491:
    if ((uint16_t)(slot_i) != (uint16_t)(0U)) { goto L_04A5; }
    acc = (uint16_t)bank0_gpib_report_error(arg_a, arg_b);
L_04A5:
    acc = (uint16_t)(acc - acc);
    return acc;
L_04AA:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x366U)));
    slot_i = (uint16_t)(acc);
    mem_write16(seg_ds, (uint16_t)(dst + 0x366U), (uint16_t)(1U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_04C6; }
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCBEU));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCBEU + 2U));
    goto L_04CB;
L_04C6:
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCC2U));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCC2U + 2U));
L_04CB:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_g = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCC6U));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCC6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_k = (uint16_t)(acc);
    if ((uint16_t)(slot_k) == (uint16_t)(0xFFFFU)) { goto L_04F9; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCCEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE9F5U, 0xCCAU));
    seg_ds = (uint16_t)(mem_read16(0xE9F5U, 0xCCCU));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x3EU)));
    slot_l = (uint16_t)(acc);
    goto L_04FE;
L_04F9:
    slot_l = (uint16_t)(0xFFFFU);
L_04FE:
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCD0U));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCD0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_j = (uint16_t)(acc);
    slot_d = (uint16_t)(0U);
L_050D:
    if ((int16_t)(slot_d) >= (int16_t)(8U)) { goto L_052C; }
    acc = (uint16_t)(slot_d);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCD4U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + frame_bp);
    mem_write16(seg_ds, (uint16_t)(dst - 0xC0U), (uint16_t)(0U));
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_050D;
L_052C:
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xE8U), (uint16_t)(0xF000U));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xE6U), (uint16_t)(4U));
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCD6U));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCD6U + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), (uint16_t)(frame_bp - 0xE8U), seg_ss, 6U, 1U);
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x010FU, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x000FU, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)gpib_write_cstr_response(arg_a, arg_b, slot_c, seg_ss);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_05B4; }
    return acc;
L_05B4:
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCDAU));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCDAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_m = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCDEU));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCDEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_n = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCE2U));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCE2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_o = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE9F5U, 0xCE6U));
    seg_ds = mem_read16(0xE9F5U, (uint16_t)(0xCE6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_p = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(1U);
    slot_h = (uint16_t)(acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xDAU), (uint16_t)(7U));
    acc = (uint16_t)banked_svc_helper_ah((uint16_t)(frame_bp - 0xE2U), seg_ss);
    acc = (uint16_t)banked_svc_helper_ai(2U);
    acc = (uint16_t)switch_rom_bank(slot_h);
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0085U, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0185U, slot_g);
    acc = (uint16_t)str_copy_far(slot_b, slot_a, 0x0D9EU, seg_cs);
    acc = (uint16_t)str_len_far(0x0DA7U, seg_cs);
    slot_b = (uint16_t)(slot_b + acc);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2CU));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0190U, slot_g);
    acc = (uint16_t)str_copy_far(slot_b, slot_a, 0x0DB0U, seg_cs);
    acc = (uint16_t)gpib_write_cstr_response(arg_a, arg_b, slot_c, seg_ss);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_06C2; }
    return acc;
L_06C2:
    slot_d = (uint16_t)(0U);
L_06C7:
    if ((int16_t)(slot_d) >= (int16_t)(0x0088U)) { goto L_0718; }
    if ((int16_t)(slot_d) >= (int16_t)(0x0088U)) { goto L_0713; }
    acc = (uint16_t)(slot_d);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCEEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE9F5U, 0xCEAU));
    seg_ds = (uint16_t)(mem_read16(0xE9F5U, 0xCECU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0713; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0131U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x002BU));
    acc = (uint16_t)gpib_cmd_match_subkeyword(dst);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0718; }
    return acc;
L_0713:
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_06C7;
L_0718:
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0142U, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x00A4U, slot_g);
    acc = (uint16_t)str_copy_far(slot_b, slot_a, mem_read16(0xE9F5U, 0xCFEU), mem_read16(0xE9F5U, 0xD00U));
    slot_b = (uint16_t)(slot_b + 4U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0143U, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x00A4U, slot_g);
    acc = (uint16_t)str_copy_far(slot_b, slot_a, mem_read16(0xE9F5U, 0xCFEU), mem_read16(0xE9F5U, 0xD00U));
    slot_b = (uint16_t)(slot_b + 4U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2CU));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x014DU, slot_g);
    acc = (uint16_t)str_copy_far(slot_b, slot_a, mem_read16(0xE9F5U, 0xCF6U), mem_read16(0xE9F5U, 0xCF8U));
    slot_b = (uint16_t)(slot_b + 8U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x3BU));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0142U, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x014DU, slot_g);
    acc = (uint16_t)str_copy_far(slot_b, slot_a, mem_read16(0xE9F5U, 0xCFAU), mem_read16(0xE9F5U, 0xCFCU));
    acc = (uint16_t)gpib_write_cstr_response(arg_a, arg_b, slot_c, seg_ss);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_086E; }
    return acc;
L_086E:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x001CU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0052U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0899; }
    return acc;
L_0899:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0038U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0158U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(0U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_08CA; }
    return acc;
L_08CA:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00A2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0094U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_08F5; }
    return acc;
L_08F5:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x00FDU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0150U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_b);
    slot_r = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0920; }
    return acc;
L_0920:
    slot_d = (uint16_t)(1U);
L_0925:
    if ((int16_t)(slot_d) <= (int16_t)(8U)) { goto L_092E; }
    return acc;
L_092E:
    acc = (uint16_t)gpib_fetch_param_entry(slot_d);
    if ((acc) == 0U) { goto L_0942; }
L_093D:
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_0925;
L_0942:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0038U));
    acc = (uint16_t)(slot_d);
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, acc);
    slot_r = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_093D; }
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCD4U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + frame_bp);
    mem_write16(seg_ds, (uint16_t)(dst - 0xC0U), (uint16_t)(1U));
    acc = (uint16_t)switch_rom_bank(1U);
    slot_h = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_acquire(mem_read16(seg_ds, dst));
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCD4U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp);
    acc = (uint16_t)(acc + dst);
    acc = (uint16_t)(acc - 0x00BEU);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank1_wfm_fpu_eval(acc, acc, acc, 2U, acc, data, seg_ss, slot_s);
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9F5U, 0xCD4U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp);
    acc = (uint16_t)(acc + dst);
    acc = (uint16_t)(acc - 0x00BAU);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank1_wfm_fpu_eval(1U, acc, acc, 2U, acc, data, seg_ss, slot_s);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_wait(mem_read16(seg_ds, dst));
    acc = (uint16_t)switch_rom_bank(slot_h);
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)gpib_copy_keyword_name(slot_b, seg_ss, 0x0172U, slot_g);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
    acc = (uint16_t)switch_rom_bank(1U);
    slot_h = (uint16_t)(acc);
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - 1U);
    acc = (uint16_t)bank1_trace_get_slot_desc(acc, 0x0020U, slot_q, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_h);
    if ((uint16_t)(slot_q) == (uint16_t)(0U)) { goto L_0A71; }
    slot_f = (uint16_t)(0x007BU);
    goto L_0A76;
L_0A71:
    slot_f = (uint16_t)(0x00DDU);
L_0A76:
    acc = (uint16_t)(slot_b);
    return acc;
}

/**
 * @brief gpib_query_header_prefix @ E9B8:0E50 (phys 0xEA9D0, 397 B, 123 insns)
 *        Format GPIB query response header prefix
 */
uint16_t gpib_query_header_prefix(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    (void)data;
    acc = (uint16_t)gpib_copy_keyword_name(acc, 0U, 0U, 0U);
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 4U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp - 4U) + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)gpib_write_cstr_response(mem_read16(seg_ss, (uint16_t)(frame_bp + 10U)), mem_read16(seg_ss, (uint16_t)(frame_bp + 12U)), (uint16_t)(frame_bp - 0x50U), seg_ss);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x6EU), (uint16_t)(acc));
    if ((acc) == 0U) { goto L_002C; }
    goto L_0187;
L_002C:
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 10U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp + 10U) + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0152U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x000CU));
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x52U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x52U)));
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    acc = (uint16_t)gpib_write_response_bytes(dst, mem_read16(seg_ss, (uint16_t)(frame_bp + 12U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x6EU), (uint16_t)(acc));
    if ((acc) == 0U) { goto L_0066; }
    goto L_0187;
L_0066:
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x54U), (uint16_t)(0U));
L_006B:
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x54U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9B8U, 0xCF0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(0xE9B8U, (uint16_t)(dst + 0xD16U)));
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 10U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp + 10U) + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    if ((int16_t)(acc) <= 0) { goto L_00CC; }
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x54U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9B8U, 0xCF0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(0xE9B8U, (uint16_t)(src + 0xD18U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(acc));
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x54U)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE9B8U, 0xCF0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(0xE9B8U, (uint16_t)(src + 0xD1AU)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_write_response_bytes(dst, mem_read16(seg_ss, (uint16_t)(frame_bp + 12U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x6EU), (uint16_t)(acc));
    if ((acc) == 0U) { goto L_00C7; }
    goto L_0187;
L_00C7:
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x54U), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x54U)) + 1U));
    goto L_006B;
L_00CC:
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x54U), (uint16_t)(0U));
L_00D1:
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x54U)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE9B8U, (uint16_t)(dst + 0xD78U)));
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 10U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp + 10U) + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    if ((int16_t)(acc) > 0) { goto L_00EB; }
    return acc;
L_00EB:
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x52U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x52U)));
    acc = (uint16_t)(acc - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    src = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x54U)));
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE9B8U, (uint16_t)(src + 0xD7AU)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)gpib_cmd_query_enum_param(dst, mem_read16(seg_ss, (uint16_t)(frame_bp + 12U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x6EU), (uint16_t)(acc));
    if ((acc) != 0U) { goto L_0187; }
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x54U), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0x54U)) + 1U));
    goto L_00D1;
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 10U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp + 10U) + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0017U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0142U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(0U));
    acc = (uint16_t)gpib_write_response_bytes(dst, mem_read16(seg_ss, (uint16_t)(frame_bp + 12U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x6EU), (uint16_t)(acc));
    if ((acc) != 0U) { goto L_0187; }
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 10U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp + 10U) + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(0x0017U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x0143U));
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(1U));
    acc = (uint16_t)gpib_write_response_bytes(dst, mem_read16(seg_ss, (uint16_t)(frame_bp + 12U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x6EU), (uint16_t)(acc));
    if ((acc) != 0U) { goto L_0187; }
    return acc;
L_0187:
    return acc;
}

/**
 * @brief gpib_query_format_suffix @ E9F5:0C0D (phys 0xEAB5D, 451 B, 115 insns)
 *        Format GPIB query response suffix and trailer
 */
uint16_t gpib_query_format_suffix(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xE9F5U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    bool carry_flag = false;
    (void)slot_b;
    slot_a = (uint16_t)(0U);
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x364U), (uint16_t)(0x000AU));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36CU), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(1U));
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 0x36AU), (uint16_t)(acc));
L_002B:
    dst = (uint16_t)(slot_a);
    slot_a = (uint16_t)(slot_a + 1U);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE9F5U, (uint16_t)(dst + 0xD02U)));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    if ((int16_t)(acc) <= 0) { goto L_0061; }
    acc = (uint16_t)gpib_write_response_bytes(dst, arg_c);
    slot_b = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_00A7; }
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x362U), (uint16_t)(0U));
    goto L_002B;
L_0061:
    slot_a = (uint16_t)(0U);
L_0066:
    dst = (uint16_t)(slot_a);
    slot_a = (uint16_t)(slot_a + 1U);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE9F5U, (uint16_t)(dst + 0xD0AU)));
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x360U), (uint16_t)(acc));
    if ((int16_t)(acc) <= 0) { goto L_00A5; }
    acc = (uint16_t)bank0_gpib_format_suffix(arg_a, acc);
    if ((acc) == 0U) { goto L_0066; }
    acc = (uint16_t)gpib_write_response_bytes(arg_b, arg_c);
    slot_b = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0066; }
    goto L_00A7;
L_00A5:
    acc = (uint16_t)(acc - acc);
L_00A7:
    return acc;
    src = (uint16_t)(0x002BU);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + acc));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(base)));
    mem_write8(seg_ds, (uint16_t)(src + 1U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 1U)) + lo8(base)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 1U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 1U)) - lo8(acc) - (uint16_t)carry_flag));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + acc));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + acc));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = (uint16_t)(mem_read16(seg_ds, 0x4128U));
    mem_write8(seg_ds, 0x4800U, (uint8_t)(mem_read8(seg_ds, 0x4800U) + lo8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + acc));
    acc = (uint16_t)(acc | 0xE9F5U);
    { uint16_t swap_tmp = cnt; cnt = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    acc = (uint16_t)(acc | 0xE9F5U);
    acc = (uint16_t)(acc | 0xE9F5U);
    acc = (uint16_t)(acc + 0x1400U + (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    acc = indirect_far_call(seg_cs, mem_read16(seg_ss, (uint16_t)(frame_bp + src)), 0U, 0U);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(data)));
    mem_write8(seg_ds, 0xF00U, (uint8_t)(mem_read8(seg_ds, 0xF00U) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    mem_write16(seg_ds, (uint16_t)(base + dst + 0x3D00U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst + 0x3D00U)) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x3D00U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x3D00U)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst - 0x7800U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst - 0x7800U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(dst - 0x7700U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 0x7700U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + 0x6400U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x6400U)) + lo8(base)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + acc));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x6500U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x6500U)) + hi8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + acc));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief gpib_curve_transfer_cmd @ EAD2:0000 (phys 0xEAD20, 1172 B, 428 insns)
 *        Handle GPIB CURVE/WAVFRM binary and ASCII waveform transfer
 */
uint16_t gpib_curve_transfer_cmd(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    uint16_t slot_n = 0U;
    uint16_t slot_o = 0U;
    (void)slot_n;
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x3A2U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x3A4U)));
    slot_o = (uint16_t)(acc);
    slot_n = (uint16_t)(data);
    base = (uint16_t)(slot_o);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, base)) != (uint16_t)(0U)) { goto L_002F; }
    acc = (uint16_t)gpib_ipc_send_and_sync(arg_a, arg_b);
L_002F:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(base + 0x3A0U), (uint16_t)(1U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    slot_m = (uint16_t)(acc);
    slot_h = (uint16_t)(0U);
L_0042:
    if ((uint16_t)(slot_h) >= (uint16_t)(2U)) { goto L_00B6; }
    acc = (uint16_t)bank0_gpib_curve_init(arg_a, arg_b);
    src = (uint16_t)(acc);
    if ((uint16_t)(src) == (uint16_t)(0xFFFEU)) { goto L_0062; }
    if ((uint16_t)(src) != (uint16_t)(0xFFFFU)) { goto L_007F; }
L_0062:
    if ((uint16_t)(src) == (uint16_t)(0xFFFFU)) { goto L_006A; }
    goto L_0329;
L_006A:
L_0074:
    acc = (uint16_t)bank0_gpib_emit_token(0U, 0U, 0U);
    goto L_0329;
L_007F:
    base = (uint16_t)(slot_h);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + frame_bp);
    mem_write16(seg_ds, (uint16_t)(base - 8U), (uint16_t)(src));
    if ((uint16_t)(src) != (uint16_t)(0x000AU)) { goto L_00B1; }
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_00B1; }
    base = (uint16_t)(mem_read16(0xEAD2U, 0xAB0U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAB0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_00B1; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_proto_set_eoi_mode(acc, 1U);
L_00B1:
    slot_h = (uint16_t)(slot_h + 1U);
    goto L_0042;
L_00B6:
    acc = (uint16_t)(slot_c);
    slot_j = (uint16_t)(acc);
    acc = (uint16_t)(slot_d);
    cnt = set_lo8(cnt, (uint8_t)(8U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    slot_j = (uint16_t)(slot_j | acc);
    acc = (uint16_t)(slot_j);
    acc = (uint16_t)(acc + 0xFFFFU);
    slot_g = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_d)));
    cnt = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    slot_e = set_lo8(slot_e, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_c)));
    slot_e = set_lo8(slot_e, (uint8_t)(lo8(slot_e) + lo8(acc)));
    acc = (uint16_t)(mem_read16(0xEAD2U, 0xAB4U));
    data = (uint16_t)(mem_read16(0xEAD2U, 0xAB6U));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(dst - dst);
    slot_k = (uint16_t)(0U);
    slot_h = (uint16_t)(0U);
L_00FD:
    acc = (uint16_t)(slot_h);
    if ((uint16_t)(acc) < (uint16_t)(slot_g)) { goto L_0108; }
    goto L_0206;
L_0108:
    acc = (uint16_t)bank0_gpib_curve_init(arg_a, arg_b);
    src = (uint16_t)(acc);
    if ((uint16_t)(acc) == (uint16_t)(0xFFFEU)) { goto L_0125; }
    if ((uint16_t)(src) == (uint16_t)(0xFFFFU)) { goto L_0125; }
    goto L_01A7;
L_0125:
    if ((uint16_t)(src) == (uint16_t)(0xFFFFU)) { goto L_012D; }
    goto L_0329;
L_012D:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x378U)));
    if ((uint16_t)(acc) != (uint16_t)(0x007DU)) { goto L_0144; }
L_0139:
    acc = (uint16_t)(0x00A7U);
L_013C:
    goto L_0074;
L_0144:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x0227U);
    if ((int16_t)(dst) <= 0) { goto L_0190; }
L_015A:
    acc = (uint16_t)(dst);
    if ((int16_t)(mem_read16(0xEAD2U, 0xAB8U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xEAD2U, 0xAB8U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xEAD2U, 0xAB8U))); }
    if ((data) == 0U) { goto L_0167; }
    dst = (uint16_t)(dst - 1U);
L_0167:
    if ((int16_t)(dst) >= (int16_t)(2U)) { goto L_016F; }
    goto L_0329;
L_016F:
    acc = (uint16_t)gpib_curve_prepare_transfer(dst, arg_a, arg_b, slot_b, slot_a, slot_k, seg_ss, 1U);
    goto L_0329;
L_0190:
    if ((int16_t)(slot_k) > (int16_t)(0U)) { goto L_0199; }
    goto L_0329;
L_0199:
    acc = (uint16_t)gpib_curve_clear_buffer(slot_k);
    goto L_0329;
L_01A7:
    if ((uint16_t)(src) != (uint16_t)(0x000AU)) { goto L_01CD; }
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_01CD; }
    base = (uint16_t)(mem_read16(0xEAD2U, 0xAB0U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAB0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_01CD; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_proto_set_eoi_mode(acc, 1U);
L_01CD:
    if ((int16_t)(dst) < (int16_t)(0x2A00U)) { goto L_01E8; }
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x378U)));
    if ((uint16_t)(acc) == (uint16_t)(0x007DU)) { goto L_01E2; }
    goto L_02CA;
L_01E2:
    acc = (uint16_t)(0x006DU);
    goto L_013C;
L_01E8:
    base = (uint16_t)(dst);
    dst = (uint16_t)(dst + 1U);
    base = (uint16_t)(base + slot_b);
    seg_ds = (uint16_t)(slot_a);
    acc = (uint16_t)(src);
    cnt = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    mem_write8(seg_ds, base, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(src);
    slot_e = set_lo8(slot_e, (uint8_t)(lo8(slot_e) + lo8(acc)));
    slot_h = (uint16_t)(slot_h + 1U);
    goto L_00FD;
L_0206:
    acc = set_lo8(acc, (uint8_t)(lo8(slot_e)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEAD2U, 0xABAU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    slot_e = set_lo8(slot_e, (uint8_t)(lo8(acc)));
    acc = (uint16_t)bank0_gpib_curve_init(arg_a, arg_b);
    src = (uint16_t)(acc);
    if ((uint16_t)(src) == (uint16_t)(0xFFFEU)) { goto L_022C; }
    if ((uint16_t)(src) != (uint16_t)(0xFFFFU)) { goto L_025D; }
L_022C:
    if ((uint16_t)(src) == (uint16_t)(0xFFFFU)) { goto L_0234; }
    goto L_0329;
L_0234:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x378U)));
    if ((uint16_t)(acc) != (uint16_t)(0x007DU)) { goto L_0243; }
    goto L_0139;
L_0243:
    acc = (uint16_t)bank0_gpib_emit_token(base, arg_b, 0x0227U);
    if ((int16_t)(dst) > 0) { goto L_025A; }
    goto L_0329;
L_025A:
    goto L_015A;
L_025D:
    if ((uint16_t)(src) != (uint16_t)(0x000AU)) { goto L_0283; }
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_0283; }
    base = (uint16_t)(mem_read16(0xEAD2U, 0xAB0U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAB0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0283; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_proto_set_eoi_mode(acc, 1U);
L_0283:
    acc = (uint16_t)(src);
    cnt = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    slot_f = set_lo8(slot_f, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_f)));
    if ((uint8_t)(lo8(acc)) == (uint8_t)(lo8(slot_e))) { goto L_029A; }
    acc = (uint16_t)(1U);
    goto L_029C;
L_029A:
    acc = (uint16_t)(acc - acc);
L_029C:
    slot_i = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_02A6; }
    goto L_034D;
L_02A6:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x378U)));
    if ((uint16_t)(acc) == (uint16_t)(0x007DU)) { goto L_02B5; }
    goto L_033B;
L_02B5:
    acc = (uint16_t)bank0_gpib_emit_token(base, arg_b, 0x006CU);
    src = (uint16_t)(0xFFFEU);
    goto L_0329;
L_02CA:
    acc = (uint16_t)(dst);
    if ((int16_t)(mem_read16(0xEAD2U, 0xAB8U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xEAD2U, 0xAB8U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xEAD2U, 0xAB8U))); }
    if ((data) == 0U) { goto L_02DE; }
    dst = (uint16_t)(dst - 1U);
    slot_l = (uint16_t)(1U);
    goto L_02E3;
L_02DE:
    slot_l = (uint16_t)(0U);
L_02E3:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_curve_prepare_transfer(dst, arg_a, arg_b, slot_b, slot_a, slot_k, seg_ss, acc);
    if ((acc) != 0U) { goto L_0329; }
    if ((uint16_t)(slot_l) == (uint16_t)(0U)) { goto L_0324; }
    base = (uint16_t)(dst);
    base = (uint16_t)(base + slot_b);
    seg_ds = (uint16_t)(slot_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, base)));
    cnt = (uint16_t)(acc);
    base = (uint16_t)(slot_b);
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    mem_write8(seg_ds, base, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(1U);
    goto L_01E8;
L_0324:
    dst = (uint16_t)(dst - dst);
    goto L_01E8;
L_0329:
L_0330:
    acc = (uint16_t)gpib_curve_parse_encoding(0U, 0U, 0U);
    goto L_048E;
L_033B:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x0228U);
L_034D:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x378U)));
    if ((uint16_t)(acc) != (uint16_t)(0x007DU)) { goto L_0380; }
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(base + 0x390U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(base + 0x392U), (uint16_t)(data));
    acc = (uint16_t)(slot_g);
    mem_write16(seg_ds, (uint16_t)(base + 0x394U), (uint16_t)(acc));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(base, arg_b, 1U);
    goto L_03DF;
L_0380:
    if ((int16_t)(dst) <= 0) { goto L_03DF; }
    acc = (uint16_t)(dst);
    if ((int16_t)(mem_read16(0xEAD2U, 0xAB8U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xEAD2U, 0xAB8U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xEAD2U, 0xAB8U))); }
    if ((data) == 0U) { goto L_03A9; }
    dst = (uint16_t)(dst - 1U);
    if ((uint16_t)(slot_i) != (uint16_t)(0U)) { goto L_03A9; }
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x022BU);
L_03A9:
    if ((int16_t)(dst) < (int16_t)(2U)) { goto L_03CE; }
    acc = (uint16_t)gpib_curve_prepare_transfer(dst, arg_a, arg_b, slot_b, slot_a, slot_k, seg_ss, 1U);
    goto L_03DF;
L_03CE:
    if ((int16_t)(slot_k) <= (int16_t)(0U)) { goto L_03DF; }
    acc = (uint16_t)gpib_curve_clear_buffer(slot_k);
L_03DF:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(base + 0x3A0U), (uint16_t)(0U));
    acc = (uint16_t)bank0_gpib_wfmpre_init(base, arg_b, mem_read16(0xEAD2U, 0xABCU), mem_read16(0xEAD2U, 0xABEU));
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 4U)));
    if ((uint16_t)(acc) == (uint16_t)(0x000BU)) { goto L_042B; }
    if ((uint16_t)(acc) == (uint16_t)(0x000AU)) { goto L_042B; }
    acc = (uint16_t)bank0_gpib_emit_token(base, arg_b, 0x009DU);
    goto L_0330;
L_042B:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x3A2U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x3A4U)));
    slot_o = (uint16_t)(acc);
    slot_n = (uint16_t)(data);
    base = (uint16_t)(slot_o);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, base)) != (uint16_t)(0U)) { goto L_0480; }
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 4U)));
    if ((uint16_t)(acc) != (uint16_t)(0x000BU)) { goto L_046E; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_ipc_delay_retry(base, arg_b, acc);
    acc = (uint16_t)gpib_ipc_zero_reply_buf(arg_a, arg_b);
    goto L_0480;
L_046E:
    acc = (uint16_t)gpib_ipc_delay_retry(arg_a, arg_b, 1U);
L_0480:
    acc = (uint16_t)gpib_curve_report_syntax_err(arg_a, arg_b);
L_048E:
    return acc;
}

/**
 * @brief gpib_wfmpre_query_cmd @ EAD2:0494 (phys 0xEB1B4, 707 B, 234 insns)
 *        Handle GPIB WFMPRE waveform preamble query with FPU scaling
 */
uint16_t gpib_wfmpre_query_cmd(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    (void)slot_k;
    acc = (uint16_t)(mem_read16(0xEAD2U, 0xAB4U));
    data = (uint16_t)(mem_read16(0xEAD2U, 0xAB6U));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    slot_g = (uint16_t)(0x14FFU);
    slot_f = (uint16_t)(0U);
L_0028:
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAC0U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAC0U + 2U));
    acc = (uint16_t)(slot_f);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0066; }
    src = (uint16_t)(mem_read16(0xEAD2U, 0xAC4U));
    seg_es = mem_read16(0xEAD2U, (uint16_t)(0xAC4U + 2U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEAD2U, 0xAC8U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(seg_es, src));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 2U)));
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 2U))) != (uint8_t)(0x2CU)) { goto L_0061; }
    acc = (uint16_t)(slot_f);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEAD2U, 0xAC8U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(seg_es, src));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_e = (uint16_t)(acc);
    goto L_0066;
L_0061:
    slot_f = (uint16_t)(slot_f + 1U);
    goto L_0028;
L_0066:
    slot_j = (uint16_t)(0U);
    slot_i = (uint16_t)(0U);
L_0070:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    if ((uint16_t)(acc) == (uint16_t)(6U)) { goto L_007E; }
    goto L_0211;
L_007E:
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x254U)));
    if ((uint16_t)(acc) <= (uint16_t)(0x7FFEU)) { goto L_008D; }
    mem_write16(seg_ds, (uint16_t)(dst + 0x254U), (uint16_t)(0x7FFFU));
L_008D:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 2U);
    src = (uint16_t)(arg_a);
    seg_es = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 0x254U)));
L_009C:
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    slot_i = (uint16_t)(slot_i + 1U);
    acc = (uint16_t)(slot_i);
    if ((int16_t)(acc) < (int16_t)(slot_g)) { goto L_00E0; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_curve_lock_and_fetch(arg_a, arg_b, slot_d, slot_c, slot_j, seg_ss, slot_i, acc);
    if ((acc) == 0U) { goto L_00CF; }
    goto L_02AB;
L_00CF:
    slot_i = (uint16_t)(0U);
    acc = (uint16_t)(slot_d);
    data = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_00E0:
    acc = (uint16_t)bank0_gpib_wfmpre_init(arg_a, arg_b, mem_read16(0xEAD2U, 0xABCU), mem_read16(0xEAD2U, 0xABEU));
    src = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 0x3A2U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(src + 0x3A2U) + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0111; }
    acc = (uint16_t)gpib_ipc_send_and_sync(src, arg_b);
L_0111:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    if ((uint16_t)(acc) != (uint16_t)(slot_e)) { goto L_0135; }
    acc = (uint16_t)bank0_gpib_wfmpre_init(dst, arg_b, mem_read16(0xEAD2U, 0xABCU), mem_read16(0xEAD2U, 0xABEU));
    goto L_0070;
L_0135:
    if ((int16_t)(slot_i) <= (int16_t)(0U)) { goto L_0161; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_curve_lock_and_fetch(arg_a, arg_b, slot_d, slot_c, slot_j, seg_ss, slot_i, acc);
    if ((acc) == 0U) { goto L_0161; }
    goto L_02AB;
L_0161:
    if ((int16_t)(slot_j) <= (int16_t)(0U)) { goto L_019B; }
    acc = (uint16_t)gpib_curve_clear_buffer(slot_j);
    acc = (uint16_t)switch_rom_bank(1U);
    slot_h = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)banked_svc_helper_ak(mem_read16(seg_ds, dst));
    acc = (uint16_t)switch_rom_bank(slot_h);
L_019B:
    if ((uint16_t)(slot_j) != (uint16_t)(0U)) { goto L_01A4; }
    goto L_0299;
L_01A4:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    if ((uint16_t)(acc) == (uint16_t)(0x000BU)) { goto L_01B7; }
    if ((uint16_t)(acc) == (uint16_t)(0x000AU)) { goto L_01B7; }
    goto L_0299;
L_01B7:
    src = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 0x3A2U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(src + 0x3A2U) + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0200; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    if ((uint16_t)(acc) != (uint16_t)(0x000BU)) { goto L_01EE; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_ipc_delay_retry(src, arg_b, acc);
    acc = (uint16_t)gpib_ipc_zero_reply_buf(arg_a, arg_b);
    goto L_0200;
L_01EE:
    acc = (uint16_t)gpib_ipc_delay_retry(arg_a, arg_b, 1U);
L_0200:
    acc = (uint16_t)gpib_curve_report_syntax_err(arg_a, arg_b);
    goto L_02BD;
L_0211:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    if ((uint16_t)(acc) != (uint16_t)(4U)) { goto L_0299; }
    fpu_push(fpu_st, (double)(int16_t)mem_read16(0xEAD2U, 0xACAU));
    (void)fpu_compare(fpu_st[0], mem_read_f64(seg_ds, (uint16_t)(dst + 0x2D6U))); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (!carry_flag) { goto L_0236; }
    fpu_push(fpu_st, (double)(int16_t)mem_read16(0xEAD2U, 0xACCU));
    goto L_0266;
L_0236:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    fpu_push(fpu_st, (double)(int16_t)mem_read16(0xEAD2U, 0xACEU));
    (void)fpu_compare(fpu_st[0], mem_read_f64(seg_ds, (uint16_t)(dst + 0x2D6U))); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_026E; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    fpu_push(fpu_st, (double)(int16_t)mem_read16(0xEAD2U, 0xAD0U));
    (void)fpu_compare(fpu_st[0], mem_read_f64(seg_ds, (uint16_t)(dst + 0x2D6U))); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_026E; }
    fpu_push(fpu_st, (double)(int16_t)mem_read16(0xEAD2U, 0xAD2U));
L_0266:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write_f64(seg_ds, (uint16_t)(dst + 0x2D6U), fpu_pop(fpu_st));
L_026E:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_b = (uint16_t)(slot_b + 2U);
    slot_l = (uint16_t)(acc);
    slot_k = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    fpu_push(fpu_st, mem_read_f64(seg_ds, (uint16_t)(dst + 0x2D6U)));
    fpu_push_double();
    acc = (uint16_t)fpu_trunc_to_int();
    dst = (uint16_t)(slot_l);
    seg_ds = seg_ds;
    goto L_009C;
L_0299:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, 0x009DU);
L_02AB:
    acc = (uint16_t)gpib_curve_parse_encoding(0xFFFEU, arg_a, arg_b);
L_02BD:
    return acc;
}

/**
 * @brief gpib_curve_parse_encoding @ EAD2:0757 (phys 0xEB477, 72 B, 28 insns)
 *        Parse GPIB curve encoding/byte-order sub-options
 */
uint16_t gpib_curve_parse_encoding(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    if ((uint16_t)(arg_a) == (uint16_t)(0xFFFEU)) { goto L_0021; }
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x16U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x16U)) - 1U));
    src = (uint16_t)(arg_b);
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(src + 0x16U)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + src);
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, (uint16_t)(dst + 0x18U), (uint16_t)(acc));
L_0021:
    acc = (uint16_t)bank0_gpib_parse_encoding(arg_b, arg_c);
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x3A0U), (uint16_t)(0U));
    acc = (uint16_t)gpib_curve_report_syntax_err(dst, arg_c);
    return acc;
}

/**
 * @brief gpib_curve_lock_and_fetch @ EAD2:079F (phys 0xEB4BF, 398 B, 139 insns)
 *        Acquire VRTX lock and fetch Bank 1 waveform curve header
 */
uint16_t gpib_curve_lock_and_fetch(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h)
{
    (void)arg_f;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
L_0008:
    vrtx_lock();
    acc = (uint16_t)switch_rom_bank(1U);
    slot_d = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)bank1_param_db_get(4U, 0x000DU, mem_read16(seg_ds, dst), slot_a, seg_ss);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)bank1_param_db_get(4U, 1U, mem_read16(seg_ds, dst), slot_c, seg_ss);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)bank1_param_db_get(4U, 2U, mem_read16(seg_ds, dst), slot_g, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_d);
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_00CA; }
    vrtx_unlock();
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x378U), (uint16_t)(0x0091U));
    src = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_es = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, (uint16_t)(dst + 0x380U), (uint16_t)(acc));
    acc = (uint16_t)(mem_read16(0xEAD2U, 0xAD8U));
    data = (uint16_t)(mem_read16(0xEAD2U, 0xADAU));
    mem_write16(seg_ds, (uint16_t)(dst + 0x390U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x392U), (uint16_t)(data));
    acc = (uint16_t)gpib_ipc_exec_roundtrip(dst, arg_b, 1U);
    if ((acc) != 0U) { goto L_00C4; }
    goto L_0008;
L_00C4:
    acc = (uint16_t)(1U);
    goto L_0188;
L_00CA:
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_g);
    acc = (uint16_t)(acc + mem_read16(seg_ds, dst));
    if ((int16_t)(acc) > (int16_t)(slot_c)) { goto L_00E4; }
    acc = (uint16_t)(arg_g);
    slot_b = (uint16_t)(acc);
    slot_e = (uint16_t)(0U);
    goto L_00FF;
L_00E4:
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_c);
    if ((int16_t)(acc) <= (int16_t)(mem_read16(seg_ds, dst))) { goto L_00F5; }
    acc = (uint16_t)(acc - mem_read16(seg_ds, dst));
    slot_b = (uint16_t)(acc);
    goto L_00FA;
L_00F5:
    slot_b = (uint16_t)(0U);
L_00FA:
    slot_e = (uint16_t)(1U);
L_00FF:
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_g);
    memcpy_far_words(acc, slot_f, arg_c, arg_d, slot_b);
    vrtx_unlock();
    acc = (uint16_t)(slot_b);
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + acc));
    if ((uint16_t)(slot_e) == (uint16_t)(0U)) { goto L_0186; }
    if ((uint16_t)(arg_h) != (uint16_t)(0U)) { goto L_013D; }
    acc = (uint16_t)(0x00A2U);
    goto L_0140;
L_013D:
    acc = (uint16_t)(0x00A1U);
L_0140:
    acc = (uint16_t)bank0_gpib_emit_token(arg_a, arg_b, acc);
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) > (int16_t)(0U)) { goto L_015A; }
    goto L_00C4;
L_015A:
    acc = (uint16_t)switch_rom_bank(1U);
    slot_d = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)banked_svc_helper_ak(mem_read16(seg_ds, dst));
    acc = (uint16_t)switch_rom_bank(slot_d);
    goto L_00C4;
L_0186:
    acc = (uint16_t)(acc - acc);
L_0188:
    return acc;
}

/**
 * @brief gpib_curve_clear_buffer @ EAD2:092D (phys 0xEB64D, 180 B, 71 insns)
 *        Lock and clear GPIB waveform curve transfer buffer
 */
uint16_t gpib_curve_clear_buffer(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    vrtx_lock();
    acc = (uint16_t)switch_rom_bank(1U);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)bank1_param_db_get(4U, 0x000DU, mem_read16(seg_ds, dst), slot_a, seg_ss);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)bank1_param_db_get(4U, 1U, mem_read16(seg_ds, dst), slot_b, seg_ss);
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xAD4U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAD4U + 2U));
    acc = (uint16_t)bank1_param_db_get(4U, 2U, mem_read16(seg_ds, dst), slot_e, seg_ss);
    acc = (uint16_t)switch_rom_bank(slot_c);
    if ((uint16_t)(slot_a) == (uint16_t)(0U)) { goto L_00A9; }
    acc = (uint16_t)(arg_a);
    if ((int16_t)(acc) >= (int16_t)(slot_b)) { goto L_00A9; }
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - arg_a);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_e);
    memset_far_words(acc, slot_d, 0x8000U, acc);
L_00A9:
    vrtx_unlock();
    return acc;
}

/**
 * @brief gpib_curve_report_syntax_err @ EAD2:09E1 (phys 0xEB701, 69 B, 29 insns)
 *        Report GPIB curve command syntax error to parser
 */
uint16_t gpib_curve_report_syntax_err(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t stk_sp = 0U;
    dst = (uint16_t)(mem_read16(0xEAD2U, 0xADCU));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xADCU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0024; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0024; }
    acc = (uint16_t)bank0_gpib_syntax_err();
    goto L_003E;
L_0024:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    if ((uint16_t)(acc) != (uint16_t)(0x000BU)) { goto L_0041; }
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 14U))) <= (int16_t)(0U)) { goto L_0041; }
    acc = (uint16_t)bank0_gpib_report_error(dst, arg_b);
L_003E:
    stk_sp = (uint16_t)(stk_sp + 4U);
L_0041:
    return acc;
}

/**
 * @brief gpib_curve_prepare_transfer @ EAD2:0A26 (phys 0xEB746, 202 B, 65 insns)
 *        Prepare waveform buffer and header for GPIB curve transfer
 */
uint16_t gpib_curve_prepare_transfer(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    (void)slot_b;
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(((int16_t)(acc)) >> (1U & 0x1FU));
    dst = (uint16_t)(acc);
    base = (uint16_t)(mem_read16(0xEAD2U, 0xAE0U));
    seg_ds = mem_read16(0xEAD2U, (uint16_t)(0xAE0U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, base)) != (uint16_t)(0U)) { goto L_0045; }
    acc = (uint16_t)(arg_d);
    data = (uint16_t)(arg_e);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    src = (uint16_t)(src - src);
L_0027:
    if ((int16_t)(dst) <= (int16_t)(src)) { goto L_0045; }
    base = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, base)));
    slot_d = set_lo8(slot_d, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 1U))));
    slot_e = set_lo8(slot_e, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(slot_e);
    mem_write16(seg_ds, base, (uint16_t)(acc));
    slot_c = (uint16_t)(slot_c + 2U);
    src = (uint16_t)(src + 1U);
    goto L_0027;
L_0045:
    acc = (uint16_t)gpib_curve_lock_and_fetch(arg_b, arg_c, arg_d, arg_e, arg_f, arg_g, dst, 1U);
    slot_a = (uint16_t)(acc);
    if ((uint16_t)(arg_h) == (uint16_t)(0U)) { goto L_0080; }
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_0080; }
    base = (uint16_t)(arg_f);
    seg_ds = seg_ds;
    acc = (uint16_t)gpib_curve_clear_buffer(mem_read16(seg_ds, base));
L_0080:
    acc = (uint16_t)(slot_a);
    return acc;
    return 0U;
    data = set_lo8(data, (uint8_t)(lo8(data) + lo8(base)));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, 0x60A2U)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, 0x60BAU)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, 3U)));
    return acc;
}

/**
 * @brief gpib_binary_block_read @ EB81:0000 (phys 0xEB810, 244 B, 90 insns)
 *        Read IEEE-488.2 definite-length binary block into Bank 1
 */
uint16_t gpib_binary_block_read(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_a;
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    (void)slot_g;
    acc = (uint16_t)(mem_read16(0xEB81U, 0x13EU));
    data = (uint16_t)(mem_read16(0xEB81U, 0x140U));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    vrtx_lock();
    acc = (uint16_t)switch_rom_bank(1U);
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)bank1_binary_block_store(slot_c, slot_b);
    src = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(slot_d);
    vrtx_unlock();
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + 1U);
    slot_f = (uint16_t)(acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_drain_until_eoi(3U, slot_a, seg_ss, acc, arg_c, arg_d);
    if ((acc) == 0U) { goto L_0075; }
L_0070:
    acc = (uint16_t)(3U);
    goto L_00EE;
L_0075:
    dst = (uint16_t)(slot_a);
    seg_ds = seg_ds;
    slot_a = (uint16_t)(slot_a + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x25U));
    dst = (uint16_t)(slot_a);
    slot_a = (uint16_t)(slot_a + 1U);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_e)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_a);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_f)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)comm_reset_tx_channel(arg_c);
    acc = (uint16_t)comm_drain_until_eoi(src, slot_c, seg_ss, 1U, arg_c, arg_d);
    if ((acc) != 0U) { goto L_0070; }
    acc = (uint16_t)comm_reset_tx_channel(arg_c);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x16U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x18U)));
    slot_h = (uint16_t)(acc);
    slot_g = (uint16_t)(data);
    acc = (uint16_t)gpib_binary_block_checksum(slot_c, slot_b, src);
    dst = (uint16_t)(slot_h);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(acc - acc);
L_00EE:
    return acc;
}

/**
 * @brief gpib_binary_block_checksum @ EB81:00F4 (phys 0xEB904, 92 B, 37 insns)
 *        Compute checksum over GPIB binary data block
 */
uint16_t gpib_binary_block_checksum(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)data;
    src = (uint16_t)(arg_c);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + 1U);
    slot_b = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_b)));
    slot_c = set_lo8(slot_c, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    slot_c = set_lo8(slot_c, (uint8_t)(lo8(slot_c) + lo8(acc)));
    dst = (uint16_t)(dst - dst);
L_0020:
    if ((int16_t)(src) <= (int16_t)(dst)) { goto L_0033; }
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    arg_a = (uint16_t)(arg_a + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, base)));
    slot_c = set_lo8(slot_c, (uint8_t)(lo8(slot_c) + lo8(acc)));
    dst = (uint16_t)(dst + 1U);
    goto L_0020;
L_0033:
    acc = set_lo8(acc, (uint8_t)(lo8(slot_c)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEB81U, 0x142U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    slot_c = set_lo8(slot_c, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_c)));
    return acc;
    return 0U;
    dst = (uint16_t)(dst - dst);
    return acc;
}

/**
 * @brief gpib_lookup_and_emit_keyword @ EB96:0000 (phys 0xEB960, 70 B, 32 insns)
 *        Look up GPIB keyword token and emit formatted value
 */
uint16_t gpib_lookup_and_emit_keyword(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_a;
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 10U)));
    acc = (uint16_t)(acc + 0xFFFFU);
    acc = (uint16_t)gpib_format_param_by_type(slot_b, seg_ss, mem_read16(seg_ds, (uint16_t)(dst + 12U)), acc);
    acc = (uint16_t)gpib_keyword_lookup(slot_c, seg_ss, arg_c, arg_d);
    return acc;
}

/**
 * @brief gpib_query_meas_attr_reply @ EB96:0046 (phys 0xEB9A6, 275 B, 97 insns)
 *        Query measurement class attribute and emit GPIB keyword reply
 */
uint16_t gpib_query_meas_attr_reply(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)((uint16_t)(frame_bp - 0xC8U));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xCCU), (uint16_t)(acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xCAU), (uint16_t)(data));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 10U)));
    acc = (uint16_t)(acc + 0xFFFFU);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xD6U), (uint16_t)(acc));
    acc = (uint16_t)call_bank1_param_db_get(0x000FU, 0x0012U, mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD6U)), (uint16_t)(frame_bp - 0xD4U), seg_ss);
    if ((uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD4U))) != (uint16_t)(0U)) { goto L_0060; }
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)gpib_copy_keyword_name((uint16_t)(frame_bp - 0xCCU), seg_ss, 0x0066U, mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    goto L_00F2;
L_0060:
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xD0U), (uint16_t)(1U));
    src = (uint16_t)(src - src);
L_0068:
    if ((int16_t)(src) < (int16_t)(6U)) { goto L_0070; }
    goto L_00F2;
L_0070:
    acc = (uint16_t)call_bank1_meas_class_get_attr(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD6U)), src, 1U, (uint16_t)(frame_bp - 0xD2U), seg_ss);
    if ((uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD2U))) == (uint16_t)(0xFFFFU)) { goto L_00EE; }
    if ((uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD0U))) == (uint16_t)(0U)) { goto L_009D; }
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xD0U), (uint16_t)(0U));
    goto L_00A8;
L_009D:
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xCCU)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp - 0xCCU) + 2U));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xCCU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xCCU)) + 1U));
    mem_write8(seg_ds, dst, (uint8_t)(0x2CU));
L_00A8:
    acc = (uint16_t)bank0_gpib_meas_attr_fmt(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD2U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xCEU), (uint16_t)(acc));
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)gpib_copy_keyword_name((uint16_t)(frame_bp - 0xCCU), seg_ss, acc, mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xCCU)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp - 0xCCU) + 2U));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xCCU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xCCU)) + 1U));
    mem_write8(seg_ds, dst, (uint8_t)(0x3AU));
    acc = (uint16_t)gpib_format_param_by_type((uint16_t)(frame_bp - 0xCCU), seg_ss, mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD2U)), mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD6U)));
L_00EE:
    src = (uint16_t)(src + 1U);
    goto L_0068;
L_00F2:
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xCCU)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp - 0xCCU) + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)gpib_keyword_lookup((uint16_t)(frame_bp - 0xC8U), seg_ss, arg_c, arg_d);
    return acc;
}

/**
 * @brief gpib_format_param_by_type @ EB96:0159 (phys 0xEBAB9, 247 B, 104 insns)
 *        Format parameter database entry by type (int/float/enum)
 */
uint16_t gpib_format_param_by_type(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xEB96U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    double fpu_st[8] = { 0.0 };
    (void)slot_d;
    (void)slot_e;
    acc = (uint16_t)call_bank1_param_db_get(0x000CU, 2U, arg_c, slot_a, seg_ss);
    if ((uint16_t)(slot_a) != (uint16_t)(1U)) { goto L_0040; }
    acc = (uint16_t)(mem_read16(0xEB96U, 0x372U));
    data = (uint16_t)(mem_read16(0xEB96U, 0x374U));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    fpu_push(fpu_st, 0.0);
    slot_c = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    goto L_00AC;
L_0040:
    acc = (uint16_t)call_bank1_param_db_get(0x000CU, 3U, src, slot_f, seg_ss);
    dst = (uint16_t)(slot_f);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xEB96U, (uint16_t)(dst + 0x372U)));
    data = (uint16_t)(mem_read16(0xEB96U, (uint16_t)(dst + 0x374U)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank1_param_db_get(0x0010U, 0x000BU, acc, slot_b, seg_ss);
    if ((uint16_t)(slot_b) == (uint16_t)(0U)) { goto L_0096; }
    acc = (uint16_t)(0x000AU);
    goto L_009F;
L_0096:
    acc = (uint16_t)(9U);
L_009F:
    acc = (uint16_t)call_bank1_param_db_get(0x000CU, acc, 0U, 0U, 0U);
L_00AC:
    fpu_push(fpu_st, (double)(int16_t)slot_c);
    fpu_push_double();
    fpu_push(fpu_st, (double)(int16_t)slot_c);
    fpu_push_double();
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_format_enum_token(arg_d, src);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)sprintf_to_stream(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), 0x03FEU, seg_cs, acc, 0U, 0U, 0U, 0U, 0U, 0U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    return acc;
}

/**
 * @brief gpib_match_keyword_exact @ EBBB:0000 (phys 0xEBBB0, 28 B, 15 insns)
 *        Match exact GPIB keyword via binary search table
 */
uint16_t gpib_match_keyword_exact(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_a;
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t seg_cs = 0xEBBBU;
    acc = (uint16_t)gpib_keyword_lookup(0x0407U, seg_cs, arg_c, arg_d);
    return acc;
}

/**
 * @brief gpib_format_enum_token @ EB96:026C (phys 0xEBBCC, 436 B, 62 insns)
 *        Format enumerated parameter value to GPIB keyword token
 */
uint16_t gpib_format_enum_token(uint16_t arg_a, uint16_t arg_b)
{
    (void)arg_a;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)(arg_b);
    acc = (uint16_t)(acc - 0x013DU);
    if ((uint16_t)(acc) <= (uint16_t)(0x000FU)) { goto L_0016; }
    return acc;
L_0016:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    rep_stosw_far(seg_es, &dst, acc, &cnt, false);
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 3U))));
    rep_stosw_far(seg_es, &dst, acc, &cnt, false);
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst - 0x54FEU))));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x6302U))));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ss, (uint16_t)(frame_bp + dst + 3U)));
    rep_stosw_far(seg_es, &dst, acc, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0xA7EU))));
    mem_write8(seg_ds, (uint16_t)(dst + 0x11U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x11U)) | hi8(base)));
    acc = (uint16_t)(0x0023U);
    goto L_0065;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(0x001CU);
L_0065:
    acc = (uint16_t)call_bank1_param_db_get(acc, 0U, 0U, 0U, 0U);
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 4U);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + acc));
    dst = (uint16_t)(dst + data);
    data = set_lo8(data, (uint8_t)(lo8(data) + mem_read8(seg_ds, src)));
    cnt = (uint16_t)(cnt + mem_read16(seg_ds, (uint16_t)(base + src)));
    acc = (uint16_t)(acc + dst);
    src = (uint16_t)(src + 1U);
    return acc;
}

/**
 * @brief gpib_transfer_ieee_block @ EBD8:0000 (phys 0xEBD80, 631 B, 239 insns)
 *        Transfer IEEE-488.2 arbitrary block data over GPIB/RS-232
 */
uint16_t gpib_transfer_ieee_block(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xEBD8U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    (void)slot_j;
    acc = (uint16_t)sprintf_to_stream(slot_a, seg_ss, 0x0562U, seg_cs);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xEBD8U, 0x556U));
    seg_ds = mem_read16(0xEBD8U, (uint16_t)(0x556U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0031; }
    slot_d = (uint16_t)(0x0138U);
    goto L_003C;
L_0031:
    slot_d = (uint16_t)(0x0152U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 10U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 10U)) + 1U));
L_003C:
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)gpib_copy_keyword_name(slot_c, seg_ss, slot_d, mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)sprintf_to_stream(slot_c, slot_b, 0x0569U, seg_cs, mem_read16(seg_ds, (uint16_t)(dst + 10U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)str_len_far(slot_a, seg_ss);
    src = (uint16_t)(acc);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) == (uint16_t)(0U)) { goto L_008C; }
    goto L_01DC;
L_008C:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(src, slot_c, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_00A8; }
    goto L_026E;
L_00A8:
    acc = (uint16_t)memchr_far_index(slot_c, slot_b, slot_a);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_00CC; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_00D1;
L_00CC:
    acc = (uint16_t)rs232_tx_enable_irq();
L_00D1:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 14U)));
    slot_g = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x12U)));
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xEBD8U, 0x55AU));
    seg_ds = mem_read16(0xEBD8U, (uint16_t)(0x55AU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_010A; }
    acc = (uint16_t)gpib_send_block_header(slot_g, slot_f, data, arg_c, arg_d);
    goto L_0271;
L_010A:
    acc = (uint16_t)(slot_g);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    src = (uint16_t)(acc);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + 1U);
    slot_i = (uint16_t)(acc);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) == (uint16_t)(0U)) { goto L_0123; }
    goto L_01FC;
L_0123:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(3U, slot_c, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_0142; }
    goto L_026E;
L_0142:
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    slot_c = (uint16_t)(slot_c + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x25U));
    dst = (uint16_t)(slot_c);
    slot_c = (uint16_t)(slot_c + 1U);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_h)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_c);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_i)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_016E; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_0173;
L_016E:
    acc = (uint16_t)rs232_tx_enable_irq();
L_0173:
    dst = (uint16_t)(mem_read16(0xEBD8U, 0x55EU));
    seg_ds = mem_read16(0xEBD8U, (uint16_t)(0x55EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0180; }
    goto L_021F;
L_0180:
    acc = (uint16_t)gpib_send_block_payload(slot_g, slot_f, slot_e, arg_c, arg_d);
    if ((acc) == 0U) { goto L_019E; }
    goto L_026E;
L_019E:
    dst = (uint16_t)(mem_read16(0xEBD8U, 0x556U));
    seg_ds = mem_read16(0xEBD8U, (uint16_t)(0x556U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_01CD; }
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x16U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x18U)));
    slot_k = (uint16_t)(acc);
    slot_j = (uint16_t)(data);
    acc = (uint16_t)gpib_binary_block_checksum(slot_f, slot_e, src);
    dst = (uint16_t)(slot_k);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_01D7;
L_01CD:
    base = (uint16_t)(arg_c);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x16U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(base + 0x16U) + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
L_01D7:
    acc = (uint16_t)(acc - acc);
    goto L_0271;
L_01DC:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_c, seg_ss, acc, arg_c);
    if ((acc) != 0U) { goto L_01FA; }
    goto L_00A8;
L_01FA:
    goto L_026E;
L_01FC:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(3U, slot_c, seg_ss, acc, arg_c);
    if ((acc) != 0U) { goto L_021D; }
    goto L_0142;
L_021D:
    goto L_026E;
L_021F:
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_024A; }
    acc = (uint16_t)comm_read_with_abort(src, slot_f, seg_ss, 1U, NULL, NULL, NULL);
    if ((acc) != 0U) { goto L_026E; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_019E;
L_024A:
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_f, seg_ss, 1U, arg_c);
    if ((acc) != 0U) { goto L_026E; }
    acc = (uint16_t)rs232_tx_enable_irq();
    goto L_019E;
L_026E:
    acc = (uint16_t)(3U);
L_0271:
    return acc;
}

/**
 * @brief gpib_send_block_header @ EBD8:0277 (phys 0xEBFF7, 383 B, 157 insns)
 *        Format and transmit IEEE-488.2 #N<len> block header
 */
uint16_t gpib_send_block_header(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_c;
    (void)arg_e;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xEBD8U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    src = (uint16_t)(src - src);
    arg_a = (uint16_t)(arg_a - 1U);
    slot_a = (uint16_t)(0U);
L_0013:
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) < (int16_t)(arg_a)) { goto L_001E; }
    goto L_00A3;
L_001E:
    base = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    arg_b = (uint16_t)(arg_b + 2U);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + frame_bp);
    data = (uint16_t)(seg_ss);
    acc = (uint16_t)(acc - 0x00CEU);
    acc = (uint16_t)sprintf_ret_len(acc, data, 0x056EU, seg_cs, mem_read16(seg_ds, base));
    dst = (uint16_t)(acc);
    src = (uint16_t)(src + dst);
    if ((int16_t)(src) <= (int16_t)(0x00BCU)) { goto L_009D; }
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) == (uint16_t)(0U)) { goto L_0055; }
    goto L_013B;
L_0055:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(src, slot_c, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_0071; }
    goto L_0176;
L_0071:
    acc = (uint16_t)memchr_far_index(slot_c, slot_b, (uint16_t)(frame_bp - 0xCEU));
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0096; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_009B;
L_0096:
    acc = (uint16_t)rs232_tx_enable_irq();
L_009B:
    src = (uint16_t)(src - src);
L_009D:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_0013;
L_00A3:
    base = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + frame_bp);
    data = (uint16_t)(seg_ss);
    acc = (uint16_t)(acc - 0x00CEU);
    acc = (uint16_t)sprintf_ret_len(acc, data, 0x0572U, seg_cs, mem_read16(seg_ds, base));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst - 1U);
    src = (uint16_t)(src + dst);
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x16U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x18U)));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xD2U), (uint16_t)(acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0xD0U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp - 0xD2U)));
    seg_ds = mem_read16(seg_ss, (uint16_t)((uint16_t)(frame_bp - 0xD2U) + 2U));
    base = (uint16_t)(src);
    base = (uint16_t)(base + frame_bp);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, (uint16_t)(base - 0xCEU))));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((int16_t)(src) <= 0) { goto L_0137; }
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_015B; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(src, slot_c, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) != 0U) { goto L_0176; }
L_010D:
    acc = (uint16_t)memchr_far_index(slot_c, slot_b, (uint16_t)(frame_bp - 0xCEU));
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0132; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_0137;
L_0132:
    acc = (uint16_t)rs232_tx_enable_irq();
L_0137:
    acc = (uint16_t)(acc - acc);
    goto L_0179;
L_013B:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_c, seg_ss, acc, arg_d);
    if ((acc) != 0U) { goto L_0159; }
    goto L_0071;
L_0159:
    goto L_0176;
L_015B:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_c, seg_ss, acc, arg_d);
    if ((acc) == 0U) { goto L_010D; }
L_0176:
    acc = (uint16_t)(3U);
L_0179:
    return acc;
}

/**
 * @brief gpib_send_block_payload @ EBD8:03F6 (phys 0xEC176, 394 B, 158 insns)
 *        Transmit IEEE-488.2 binary block payload with flow control
 */
uint16_t gpib_send_block_payload(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_e;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_e;
    acc = (uint16_t)((uint16_t)(frame_bp - 0xD4U));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    src = (uint16_t)(src - src);
    acc = (uint16_t)(arg_b);
    data = (uint16_t)(arg_c);
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
L_0023:
    arg_a = (uint16_t)(arg_a - 1U);
    if ((int16_t)(arg_a) >= 0) { goto L_002B; }
    goto L_00B5;
L_002B:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    base = (uint16_t)(slot_f);
    seg_es = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, (uint16_t)(base + 1U))));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_d);
    slot_d = (uint16_t)(slot_d + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    slot_f = (uint16_t)(slot_f + 2U);
    src = (uint16_t)(src + 2U);
    if ((int16_t)(src) <= (int16_t)(0x00BCU)) { goto L_0023; }
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) == (uint16_t)(0U)) { goto L_005E; }
    goto L_011B;
L_005E:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(src, slot_b, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) == 0U) { goto L_007A; }
    goto L_0156;
L_007A:
    acc = (uint16_t)memchr_far_index(slot_b, slot_a, (uint16_t)(frame_bp - 0xD4U));
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_009F; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_00A4;
L_009F:
    acc = (uint16_t)rs232_tx_enable_irq();
L_00A4:
    src = (uint16_t)(src - src);
    acc = (uint16_t)((uint16_t)(frame_bp - 0xD4U));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    goto L_0023;
L_00B5:
    base = (uint16_t)(frame_bp);
    base = (uint16_t)(base - 0x00D4U);
    acc = (uint16_t)(slot_d);
    data = (uint16_t)(slot_c);
    if ((uint16_t)(data) != (uint16_t)(cnt)) { goto L_00CB; }
    if ((uint16_t)(acc) == (uint16_t)(base)) { goto L_0117; }
L_00CB:
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_013B; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(src, slot_b, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) != 0U) { goto L_0156; }
L_00ED:
    acc = (uint16_t)memchr_far_index(slot_b, slot_a, (uint16_t)(frame_bp - 0xD4U));
    dst = (uint16_t)(arg_d);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0112; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_0117;
L_0112:
    acc = (uint16_t)rs232_tx_enable_irq();
L_0117:
    acc = (uint16_t)(acc - acc);
    goto L_0159;
L_011B:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_b, seg_ss, acc, arg_d);
    if ((acc) != 0U) { goto L_0139; }
    goto L_007A;
L_0139:
    goto L_0156;
L_013B:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_b, seg_ss, acc, arg_d);
    if ((acc) == 0U) { goto L_00ED; }
L_0156:
    acc = (uint16_t)(3U);
L_0159:
    return acc;
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    cnt = (uint16_t)(cnt - 1U);
    stk_sp = (uint16_t)(stk_sp + 1U);
    acc = (uint16_t)(acc & 0x6431U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U));
    acc = (uint16_t)(acc & 0x2C64U);
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief comm_check_dcl_abort_flag @ EC30:0000 (phys 0xEC300, 144 B, 41 insns)
 *        Check GPIB Device Clear (DCL) or RS-232 abort status flag
 */
uint16_t comm_check_dcl_abort_flag(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_b;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) >= (int16_t)(6U)) { goto L_005F; }
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEC30U, 0x66U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + dst);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 4U);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_c);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(arg_d);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    acc = (uint16_t)(arg_e);
    mem_write8(seg_ds, (uint16_t)(dst + 8U), (uint8_t)(lo8(acc)));
    if ((uint16_t)(arg_f) == (uint16_t)(0xFFFFU)) { goto L_004A; }
    acc = (uint16_t)(arg_f);
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
L_004A:
    if ((uint16_t)(arg_g) == (uint16_t)(0xFFFFU)) { goto L_0059; }
    acc = (uint16_t)(arg_g);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    mem_write8(seg_ds, (uint16_t)(dst + 9U), (uint8_t)(lo8(acc)));
L_0059:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)) + 1U));
L_005F:
    return acc;
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - 1U));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief comm_drain_until_eoi @ EC39:0000 (phys 0xEC390, 80 B, 27 insns)
 *        Drain remaining remote input bytes until EOI/newline
 */
uint16_t comm_drain_until_eoi(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    (void)arg_f;
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t stk_sp = 0U;
    dst = (uint16_t)(arg_e);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0025; }
    acc = (uint16_t)comm_read_with_abort(0U, 0U, 0U, 0U, NULL, NULL, NULL);
    goto L_003C;
L_0025:
    acc = (uint16_t)comm_tx_flush_with_wait(arg_a, arg_b, arg_c, arg_d, arg_e);
L_003C:
    stk_sp = (uint16_t)(stk_sp + 0x000CU);
    return acc;
}

/**
 * @brief comm_reset_tx_channel @ EC3E:0000 (phys 0xEC3E0, 32 B, 14 insns)
 *        Reset GPIB/RS-232 transmit channel state
 */
uint16_t comm_reset_tx_channel(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0015; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_001A;
L_0015:
    acc = (uint16_t)rs232_tx_enable_irq();
L_001A:
    return acc;
}

/**
 * @brief gpib_keyword_lookup @ EC40:0000 (phys 0xEC400, 171 B, 70 insns)
 *        Binary-search Tektronix 11801 GPIB/RS-232 command keyword table
 */
uint16_t gpib_keyword_lookup(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_d;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_c;
    acc = (uint16_t)str_len_far(arg_a, arg_b);
    acc = (uint16_t)(acc - 1U);
    src = (uint16_t)(acc);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x16U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x18U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    base = (uint16_t)(src);
    base = (uint16_t)(base + arg_a);
    seg_es = (uint16_t)(arg_b);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((int16_t)(src) <= 0) { goto L_0083; }
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0087; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(0U, 0U, 0U, 0U, NULL, NULL, NULL);
    goto L_009B;
L_0059:
    acc = (uint16_t)memchr_far_index(slot_b, slot_a, arg_a);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_007E; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_0083;
L_007E:
    acc = (uint16_t)rs232_tx_enable_irq();
L_0083:
    acc = (uint16_t)(acc - acc);
    goto L_00A5;
L_0087:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(src, slot_b, seg_ss, acc, arg_c);
L_009B:
    stk_sp = (uint16_t)(stk_sp + 0x000CU);
    if ((acc) == 0U) { goto L_0059; }
    acc = (uint16_t)(3U);
L_00A5:
    return acc;
}

/**
 * @brief gpib_copy_keyword_name @ EC40:00AB (phys 0xEC4AB, 115 B, 40 insns)
 *        Copy matched GPIB keyword string into destination buffer
 */
uint16_t gpib_copy_keyword_name(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    (void)data;
    if ((uint16_t)(arg_d) != (uint16_t)(0U)) { goto L_0024; }
    acc = (uint16_t)(arg_c);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEC40U, 0x1CAU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xEC40U, 0x1C6U));
    seg_ds = (uint16_t)(mem_read16(0xEC40U, 0x1C8U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    goto L_003B;
L_0024:
    acc = (uint16_t)(arg_c);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEC40U, 0x1CAU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xEC40U, 0x1C6U));
    seg_ds = (uint16_t)(mem_read16(0xEC40U, 0x1C8U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
L_003B:
    acc = (uint16_t)(arg_c);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEC40U, 0x1CAU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xEC40U, 0x1C6U));
    seg_ds = (uint16_t)(mem_read16(0xEC40U, 0x1C8U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)memchr_far_index(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    acc = (uint16_t)(src);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + acc));
    return acc;
}

/**
 * @brief gpib_read_and_match_token @ EC40:011E (phys 0xEC51E, 178 B, 71 insns)
 *        Read token from remote stream and match against parser table
 */
uint16_t gpib_read_and_match_token(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_c;
    acc = (uint16_t)bank0_gpib_match_token(arg_a, arg_b, arg_c, arg_d);
    if ((acc) != 0U) { goto L_009F; }
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0081; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_read_with_abort(2U, slot_b, seg_ss, acc, NULL, NULL, NULL);
    if ((acc) != 0U) { goto L_009F; }
L_0045:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_b = (uint16_t)(slot_b + 1U);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    src = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x16U)));
    seg_es = mem_read16(seg_ds, (uint16_t)((uint16_t)(dst + 0x16U) + 2U));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, src)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x2CU));
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0078; }
    acc = (uint16_t)gpib_proto_start_tx();
    goto L_007D;
L_0078:
    acc = (uint16_t)rs232_tx_enable_irq();
L_007D:
    acc = (uint16_t)(acc - acc);
    goto L_00A2;
L_0081:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_tx_flush_with_wait(2U, slot_b, seg_ss, acc, arg_c);
    if ((acc) == 0U) { goto L_0045; }
L_009F:
    acc = (uint16_t)(3U);
L_00A2:
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    return acc;
}

/**
 * @brief gpib_query_cal_state_token @ EC5D:0000 (phys 0xEC5D0, 110 B, 45 insns)
 *        Query Bank 1 DSP cal state and format GPIB keyword reply
 */
uint16_t gpib_query_cal_state_token(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_a;
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_a;
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)switch_rom_bank(1U);
    slot_d = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEC5DU, 0x130U));
    seg_ds = mem_read16(0xEC5DU, (uint16_t)(0x130U + 2U));
    acc = (uint16_t)bank1_cal_dsp_query_state(mem_read16(seg_ds, dst));
    if ((acc) == 0U) { goto L_0039; }
    src = (uint16_t)(src - src);
    goto L_003C;
L_0039:
    src = (uint16_t)(1U);
L_003C:
    acc = (uint16_t)switch_rom_bank(slot_d);
    acc = (uint16_t)bank0_gpib_format_cal_reply(slot_b, seg_ss, src);
    acc = (uint16_t)gpib_keyword_lookup(slot_c, seg_ss, arg_c, arg_d);
    return acc;
}

/**
 * @brief gpib_query_cal_const_token @ EC40:023E (phys 0xEC63E, 110 B, 45 insns)
 *        Query Bank 1 DSP cal constant and format GPIB keyword reply
 */
uint16_t gpib_query_cal_const_token(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_a;
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_a;
    acc = (uint16_t)(slot_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)switch_rom_bank(1U);
    slot_d = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEC40U, 0x130U));
    seg_ds = mem_read16(0xEC40U, (uint16_t)(0x130U + 2U));
    acc = (uint16_t)bank1_cal_dsp_get_const(mem_read16(seg_ds, dst));
    if ((acc) == 0U) { goto L_0039; }
    src = (uint16_t)(src - src);
    goto L_003C;
L_0039:
    src = (uint16_t)(1U);
L_003C:
    acc = (uint16_t)switch_rom_bank(slot_d);
    acc = (uint16_t)bank0_gpib_format_cal_reply(slot_b, seg_ss, src);
    acc = (uint16_t)gpib_keyword_lookup(slot_c, seg_ss, arg_c, arg_d);
    return acc;
}

/**
 * @brief gpib_query_active_panel_token @ EC40:02AC (phys 0xEC6AC, 116 B, 45 insns)
 *        Query active DSY panel ID and format GPIB keyword reply
 */
uint16_t gpib_query_active_panel_token(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_a;
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xEC40U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_b;
    acc = (uint16_t)(slot_a);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)dsy_get_active_panel_id();
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)gpib_copy_keyword_name(slot_c, seg_ss, mem_read16(0xEC40U, (uint16_t)(dst + 0x134U)), 0U);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)gpib_keyword_lookup(slot_a, seg_ss, arg_c, arg_d);
    return acc;
    acc = indirect_far_call(seg_cs, mem_read16(seg_ds, (uint16_t)(base + src + 1U)), 0U, 0U);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(base)));
    acc = sw_interrupt(0x00U, acc, base, cnt, data);
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + data));
    mem_write8(seg_ds, (uint16_t)(base + src + 1U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 1U)) + lo8(base)));
    data = set_hi8(data, (uint8_t)(0U));
    mem_write16(seg_ds, (uint16_t)(frame_bp + dst + 1U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(frame_bp + dst + 1U)) + stk_sp));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief gpib_ipc_init_cmd_packet @ EC72:0000 (phys 0xEC720, 256 B, 97 insns)
 *        Initialize GPIB-to-Executive IPC command packet
 */
uint16_t gpib_ipc_init_cmd_packet(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(arg_c);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x0482U);
    if ((uint16_t)(data) == (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x486U)))) { goto L_001D; }
    goto L_00C8;
L_001D:
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)))) { goto L_0026; }
    goto L_00C8;
L_0026:
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x03DDU);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x03A6U);
    acc = (uint16_t)memchr_far_index(acc, data, acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x044BU);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x484U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x486U), (uint16_t)(data));
    memset_far_bytes(acc, data, acc, 0x0037U);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x03A6U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x488U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x48AU), (uint16_t)(data));
    base = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x484U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(base + 0x484U) + 2U));
    mem_write16(seg_es, (uint16_t)(base + 0x484U), (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x484U)) + 1U));
    acc = (uint16_t)(src);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_00A4; }
    if (((src) & (0x0100U)) == 0U) { goto L_00A4; }
    acc = (uint16_t)(0x04C6U);
    goto L_00EF;
L_00A4:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00B8; }
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4AAU));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4AAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_00FC; }
L_00B8:
    acc = (uint16_t)gpib_ipc_send_and_sync(arg_a, arg_b);
    goto L_00FC;
L_00C8:
    base = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x484U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(base + 0x484U) + 2U));
    mem_write16(seg_es, (uint16_t)(base + 0x484U), (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x484U)) + 1U));
    acc = (uint16_t)(src);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_00FC; }
    if (((src) & (0x0100U)) == 0U) { goto L_00FC; }
    acc = (uint16_t)(0x04CCU);
L_00EF:
    acc = (uint16_t)gpib_ipc_pack_string_arg(base, arg_b, acc, 0U, 0U);
L_00FC:
    return acc;
}

/**
 * @brief gpib_ipc_send_and_sync @ EC72:0100 (phys 0xEC820, 379 B, 121 insns)
 *        Send GPIB IPC packet to Bank 0/1 target and wait for completion
 */
uint16_t gpib_ipc_send_and_sync(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    (void)slot_a;
    (void)slot_b;
    (void)slot_c;
    (void)slot_e;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4AEU));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4AEU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0030; }
    acc = (uint16_t)bank0_touch_ipc_sync();
    dst = (uint16_t)(acc);
    seg_ds = (uint16_t)(data);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc | mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((acc) != 0U) { goto L_00A5; }
L_0030:
    slot_c = (uint16_t)(7U);
    slot_d = (uint16_t)(0xF000U);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x03A6U);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_acquire(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4B2U));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4B2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4B6U));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4B6U + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), slot_d, seg_ss, 8U, 1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_wait(mem_read16(seg_ds, dst));
L_0088:
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4B2U));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4B2U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0099; }
    vrtx_sleep_80ms();
    goto L_0088;
L_0099:
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4AEU));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4AEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_0159;
L_00A5:
    vrtx_lock();
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x03A6U);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x48AU)))) { goto L_00DB; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x488U)))) { goto L_00DB; }
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x03A6U);
    acc = (uint16_t)str_copy_far(0U, 0U, 0U, 0U);
    goto L_00F5;
L_00DB:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)rt_common_helper_al(mem_read16(0xEC72U, 0x4BAU), mem_read16(0xEC72U, 0x4BCU), mem_read16(seg_ds, (uint16_t)(dst + 0x488U)), mem_read16(seg_ds, (uint16_t)(dst + 0x48AU)));
L_00F5:
    stk_sp = (uint16_t)(stk_sp + 8U);
    vrtx_unlock();
    slot_e = (uint16_t)(3U);
    mem_write16(seg_ss, (uint16_t)(frame_bp - 0x82U), (uint16_t)(0xF000U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_acquire(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4B2U));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4B2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4B6U));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4B6U + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), (uint16_t)(frame_bp - 0x82U), seg_ss, 0x007AU, 1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)comm_ipc_mutex_wait(mem_read16(seg_ds, dst));
L_0148:
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4B2U));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4B2U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0159; }
    vrtx_sleep_80ms();
    goto L_0148;
L_0159:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x486U)));
    mem_write16(seg_ds, (uint16_t)(dst + 0x488U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x48AU), (uint16_t)(data));
    acc = (uint16_t)switch_rom_bank(src);
    return acc;
}

/**
 * @brief gpib_ipc_zero_reply_buf @ EC72:027B (phys 0xEC99B, 62 B, 26 insns)
 *        Zero-fill GPIB IPC reply buffer
 */
uint16_t gpib_ipc_zero_reply_buf(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x03A6U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x488U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x48AU), (uint16_t)(data));
    mem_write16(seg_ds, (uint16_t)(dst + 0x484U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x486U), (uint16_t)(data));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x03A6U);
    memset_far_words(acc, arg_b, acc, 0x006FU);
    return acc;
}

/**
 * @brief gpib_ipc_pack_string_arg @ EC72:02B9 (phys 0xEC9D9, 280 B, 101 insns)
 *        Pack string argument into GPIB IPC command packet
 */
uint16_t gpib_ipc_pack_string_arg(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)cnt;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x486U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x03A6U);
    if ((uint16_t)(data) != (uint16_t)(slot_b)) { goto L_002C; }
    if ((uint16_t)(acc) == (uint16_t)(slot_c)) { goto L_002F; }
L_002C:
    slot_c = (uint16_t)(slot_c - 1U);
L_002F:
    base = (uint16_t)(arg_a);
    cnt = (uint16_t)(arg_b);
    base = (uint16_t)(base + 0x03A6U);
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - base);
    if ((int16_t)(mem_read16(0xEC72U, 0x4BEU)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xEC72U, 0x4BEU))); data = (uint16_t)(num % (int16_t)(mem_read16(0xEC72U, 0x4BEU))); }
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(acc + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xEC72U, 0x4BEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + dst);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x03A6U);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(dst + 0x484U)));
    src = (uint16_t)(acc);
    if ((int16_t)(src) < (int16_t)(arg_e)) { goto L_0069; }
    goto L_00EC;
L_0069:
    if ((src) == 0U) { goto L_0082; }
    memset_far_bytes(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)), mem_read16(seg_ds, (uint16_t)(dst + 0x486U)), 0x0020U, src);
L_0082:
    if ((uint16_t)(slot_a) != (uint16_t)(3U)) { goto L_00E3; }
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x03DDU);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x03A6U);
    acc = (uint16_t)memchr_far_index(acc, arg_b, acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x044BU);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x484U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x486U), (uint16_t)(data));
    memset_far_bytes(acc, data, acc, 0x0037U);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 0x03A6U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x488U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x48AU), (uint16_t)(data));
    goto L_00EC;
L_00E3:
    acc = (uint16_t)(src);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x484U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)) + acc));
L_00EC:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)str_ncopy_far(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)), mem_read16(seg_ds, (uint16_t)(dst + 0x486U)), arg_c, arg_d, arg_e);
    acc = (uint16_t)(arg_e);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x484U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)) + acc));
    return acc;
}

/**
 * @brief gpib_ipc_reset_reply_buf @ EC72:03D1 (phys 0xECAF1, 23 B, 12 insns)
 *        Reset GPIB IPC reply buffer state
 */
uint16_t gpib_ipc_reset_reply_buf(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    acc = (uint16_t)gpib_ipc_zero_reply_buf(arg_a, arg_b);
    return acc;
}

/**
 * @brief gpib_ipc_delay_retry @ EC72:03E8 (phys 0xECB08, 47 B, 20 insns)
 *        Delay via VRTX sleep between GPIB IPC retries
 */
uint16_t gpib_ipc_delay_retry(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0019; }
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4AAU));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4AAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_002B; }
L_0019:
    dst = (uint16_t)(arg_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    vrtx_delay_ms(mem_read16(0xEC72U, (uint16_t)(dst + 0x4C0U)));
L_002B:
    return acc;
}

/**
 * @brief gpib_ipc_send_simple_cmd @ EC72:0417 (phys 0xECB37, 201 B, 74 insns)
 *        Send simple no-arg GPIB IPC command packet
 */
uint16_t gpib_ipc_send_simple_cmd(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x486U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_002A; }
    dst = (uint16_t)(mem_read16(0xEC72U, 0x4AAU));
    seg_ds = mem_read16(0xEC72U, (uint16_t)(0x4AAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0052; }
L_002A:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    src = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x16U)));
L_0030:
    if ((int16_t)(src) >= (int16_t)(0x011EU)) { goto L_0052; }
    base = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x488U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x48AU)));
    if ((uint16_t)(acc) >= (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x484U)))) { goto L_0052; }
    mem_write16(seg_ds, (uint16_t)(dst + 0x484U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x484U)) - 1U));
    src = (uint16_t)(src + 1U);
    goto L_0030;
L_0052:
    base = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x484U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(base + 0x484U) + 2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    slot_c = set_lo8(slot_c, (uint8_t)(lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)gpib_ipc_send_and_sync(base, arg_b);
    base = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x488U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(base + 0x488U) + 2U));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_c)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 0x484U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 0x486U), (uint16_t)(data));
    return acc;
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) - 1U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(src + 0x31U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x31U)) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write16(seg_ds, (uint16_t)(base + src - 0x68FCU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src - 0x68FCU)) ^ data));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - lo8(data) - (uint16_t)carry_flag));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src + 0x2FU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src + 0x2FU)) + cnt));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(cnt)));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ds, src));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) | hi8(base)));
    frame_bp = (uint16_t)(frame_bp + 1U);
    dst = (uint16_t)(dst - 1U);
    cnt = (uint16_t)(cnt - 1U);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(base)));
    frame_bp = (uint16_t)(frame_bp + 1U);
    dst = (uint16_t)(dst - 1U);
    cnt = (uint16_t)(cnt - 1U);
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief task13_comm_router_b @ ECC0:0000 (phys 0xECC00, 288 B, 92 insns)
 *        VRTX Task 13 (prio 80, Bank 1): Remote I/O queue router B
 */
uint16_t task13_comm_router_b(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    dst = (uint16_t)(mem_read16(0xECC0U, 0xF6U));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0xF6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xECC0U, 0xFAU));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0xFAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xECC0U, 0xFEU));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0xFEU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_0027:
    dst = (uint16_t)(mem_read16(0xECC0U, 0x102U));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0x102U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xECC0U, 0xF6U));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0xF6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    src = (uint16_t)(src - src);
L_0041:
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xECC0U, 0x106U));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0x106U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00A3; }
    int_enable();
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_dispatch(acc, 8U, slot_b, seg_ss);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_dispatch(acc, 5U, slot_a, seg_ss);
    if ((src) != 0U) { goto L_0095; }
    if ((uint16_t)(slot_a) != (uint16_t)(1U)) { goto L_0095; }
    if ((uint16_t)(slot_b) == (uint16_t)(0U)) { goto L_0095; }
    acc = (uint16_t)comm_router_forward_msg();
    src = (uint16_t)(1U);
L_0095:
    vrtx_delay_ms(0x0050U);
    goto L_0041;
L_00A3:
    vrtx_lock();
    acc = (uint16_t)pic_mask_irq_line(0U, 0x0010U);
    dst = (uint16_t)(mem_read16(0xECC0U, 0x10AU));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0x10AU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(1U));
    dst = (uint16_t)(mem_read16(0xECC0U, 0x10EU));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0x10EU + 2U));
    acc = (uint16_t)vrtx_restart_task(mem_read16(seg_ds, dst));
    acc = (uint16_t)rs232_tx_kick_start();
    acc = (uint16_t)rs232_tx_check_idle();
    int_enable();
    dst = (uint16_t)(mem_read16(0xECC0U, 0xF6U));
    seg_ds = mem_read16(0xECC0U, (uint16_t)(0xF6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    vrtx_unlock();
    goto L_0027;
    return acc;
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - 1U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xDAU));
    cnt = (uint16_t)(cnt - mem_read16(seg_ss, (uint16_t)(frame_bp + src - 0x68FCU)));
    mem_write8(seg_ds, (uint16_t)(src - 0x68FCU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x68FCU)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + 0x281AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x281AU)) + hi8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xDAU));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(cnt)));
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ds, (uint16_t)(src + 0x2CU)));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    return acc;
}

/**
 * @brief task10_comm_router_a @ ECD2:0000 (phys 0xECD20, 285 B, 95 insns)
 *        VRTX Task 10 (prio 80, Bank 1): Remote I/O queue router A
 */
uint16_t task10_comm_router_a(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    dst = (uint16_t)(mem_read16(0xECD2U, 0x160U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x160U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xECD2U, 0x164U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x164U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xECD2U, 0x168U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x168U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_0027:
    dst = (uint16_t)(mem_read16(0xECD2U, 0x16CU));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x16CU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xECD2U, 0x160U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x160U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    src = (uint16_t)(src - src);
L_0041:
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xECD2U, 0x170U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x170U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00A3; }
    int_enable();
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_dispatch(acc, 8U, slot_a, seg_ss);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_dispatch(acc, 5U, slot_b, seg_ss);
    if ((src) != 0U) { goto L_0095; }
    if ((uint16_t)(slot_b) != (uint16_t)(2U)) { goto L_0095; }
    if ((uint16_t)(slot_a) == (uint16_t)(0U)) { goto L_0095; }
    acc = (uint16_t)comm_router_forward_msg();
    src = (uint16_t)(1U);
L_0095:
    vrtx_delay_ms(0x0050U);
    goto L_0041;
L_00A3:
    vrtx_lock();
    dst = (uint16_t)(mem_read16(0xECD2U, 0x174U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x174U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00CB; }
    outb(IO_DSY_IPC_CTRL, (uint8_t)(0x001CU));
    acc = (uint16_t)(0x4000U);
    goto L_00D2;
L_00CB:
    acc = (uint16_t)(0U);
L_00D2:
    acc = (uint16_t)pic_mask_irq_line(acc, 0U);
    dst = (uint16_t)(mem_read16(0xECD2U, 0x178U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x178U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(1U));
    dst = (uint16_t)(mem_read16(0xECD2U, 0x17CU));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x17CU + 2U));
    acc = (uint16_t)vrtx_restart_task(mem_read16(seg_ds, dst));
    acc = (uint16_t)gpib_proto_get_state();
    acc = (uint16_t)gpib_proto_check_bus_ready();
    acc = (uint16_t)gpib_9914_set_talk_listen();
    int_enable();
    dst = (uint16_t)(mem_read16(0xECD2U, 0x160U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x160U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    vrtx_unlock();
    goto L_0027;
    return acc;
}

/**
 * @brief comm_router_forward_msg @ ECD2:011D (phys 0xECE3D, 115 B, 47 insns)
 *        Forward queued remote I/O message via IPC
 */
uint16_t comm_router_forward_msg(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    (void)slot_a;
    (void)slot_b;
    (void)slot_c;
    dst = (uint16_t)(mem_read16(0xECD2U, 0x180U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x180U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_d = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xECD2U, 0x184U));
    seg_ds = mem_read16(0xECD2U, (uint16_t)(0x184U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(6U);
    slot_a = (uint16_t)(0xFFFFU);
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), slot_d, seg_ss, 0x001CU, 1U);
    return acc;
    data = set_lo8(data, (uint8_t)(0x2AU));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, src)));
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ds, (uint16_t)(src - 0x68FCU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x68FCU)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    src = (uint16_t)(src - mem_read16(seg_ds, (uint16_t)(src - 0x25D6U)) - (uint16_t)carry_flag);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    dst = (uint16_t)(dst - src);
    base = set_lo8(base, (uint8_t)(lo8(base) - lo8(data)));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    { uint16_t swap_tmp = base; base = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    base = set_hi8(base, (uint8_t)(0U));
    return acc;
}

/**
 * @brief gpib_route_to_ipc_handler @ ECEB:0000 (phys 0xECEB0, 112 B, 38 insns)
 *        Route parsed Bank 0 GPIB command to Task 02 IPC handler
 */
uint16_t gpib_route_to_ipc_handler(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)bank0_gpib_route_cmd();
    slot_a = (uint16_t)(acc);
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_0032; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x37CU))) == (uint16_t)(0U)) { goto L_0032; }
    acc = (uint16_t)(acc - acc);
    goto L_0045;
L_0032:
    if ((uint16_t)(slot_a) != (uint16_t)(1U)) { goto L_0052; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x37CU))) != (uint16_t)(0U)) { goto L_0052; }
    acc = (uint16_t)(2U);
L_0045:
    acc = (uint16_t)ipc_send_remote_command(0x000BU, acc);
L_0052:
    acc = (uint16_t)switch_rom_bank(slot_b);
    return acc;
}

/**
 * @brief comm_ipc_mutex_acquire @ ECF2:0000 (phys 0xECF20, 41 B, 16 insns)
 *        Acquire remote comm IPC mutex via VRTX lock
 */
uint16_t comm_ipc_mutex_acquire(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    vrtx_lock();
    if ((uint16_t)(arg_a) != (uint16_t)(1U)) { goto L_0017; }
    dst = (uint16_t)(mem_read16(0xECF2U, 0x14EU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x14EU + 2U));
    goto L_001C;
L_0017:
    dst = (uint16_t)(mem_read16(0xECF2U, 0x152U));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x152U + 2U));
L_001C:
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    vrtx_unlock();
    return acc;
}

/**
 * @brief comm_ipc_mutex_wait @ ECF2:0029 (phys 0xECF49, 70 B, 23 insns)
 *        Wait for remote comm IPC mutex with 80 ms VRTX sleep
 */
uint16_t comm_ipc_mutex_wait(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    vrtx_lock();
    if ((uint16_t)(arg_a) != (uint16_t)(1U)) { goto L_0025; }
    dst = (uint16_t)(mem_read16(0xECF2U, 0x14EU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x14EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    vrtx_unlock();
    dst = (uint16_t)(mem_read16(0xECF2U, 0x156U));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x156U + 2U));
    goto L_0038;
L_0025:
    dst = (uint16_t)(mem_read16(0xECF2U, 0x152U));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x152U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    vrtx_unlock();
    dst = (uint16_t)(mem_read16(0xECF2U, 0x15AU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x15AU + 2U));
L_0038:
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0042; }
    vrtx_sleep_80ms();
L_0042:
    return acc;
}

/**
 * @brief comm_ipc_send_text_packet @ ECF2:006F (phys 0xECF8F, 63 B, 27 insns)
 *        Pack text payload and transmit over GPIB IPC channel
 */
uint16_t comm_ipc_send_text_packet(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t seg_cs = 0xECF2U;
    acc = (uint16_t)gpib_ipc_pack_string_arg(arg_a, arg_b, 0x017AU, seg_cs, 7U);
    acc = (uint16_t)gpib_ipc_send_and_sync(arg_a, arg_b);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_ipc_delay_retry(arg_a, arg_b, acc);
    return acc;
}

/**
 * @brief comm_ipc_parse_reply_code @ ECF2:00AE (phys 0xECFCE, 97 B, 35 insns)
 *        Extract status/reply code from IPC response packet
 */
uint16_t comm_ipc_parse_reply_code(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    src = (uint16_t)(mem_read16(0xECF2U, 0x162U));
    seg_es = mem_read16(0xECF2U, (uint16_t)(0x162U + 2U));
    dst = (uint16_t)(mem_read16(0xECF2U, 0x15EU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_0023; }
    dst = (uint16_t)(mem_read16(0xECF2U, 0x15AU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x15AU + 2U));
L_001C:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
    goto L_0058;
L_0023:
    src = (uint16_t)(mem_read16(0xECF2U, 0x166U));
    seg_es = mem_read16(0xECF2U, (uint16_t)(0x166U + 2U));
    dst = (uint16_t)(mem_read16(0xECF2U, 0x15EU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_003B; }
    dst = (uint16_t)(mem_read16(0xECF2U, 0x156U));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x156U + 2U));
    goto L_001C;
L_003B:
    src = (uint16_t)(mem_read16(0xECF2U, 0x16AU));
    seg_es = mem_read16(0xECF2U, (uint16_t)(0x16AU + 2U));
    dst = (uint16_t)(mem_read16(0xECF2U, 0x15EU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_0053; }
    dst = (uint16_t)(mem_read16(0xECF2U, 0x16EU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x16EU + 2U));
    goto L_001C;
L_0053:
    slot_a = (uint16_t)(0U);
L_0058:
    acc = (uint16_t)(slot_a);
    return acc;
}

/**
 * @brief gpib_parser_state_tables @ ECF2:010F (phys 0xED02F, 4096 B, 52 insns)
 *        GPIB/RS-232 parser dispatch and state transition helper
 */
uint16_t gpib_parser_state_tables(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    src = (uint16_t)(mem_read16(0xECF2U, 0x162U));
    seg_es = mem_read16(0xECF2U, (uint16_t)(0x162U + 2U));
    dst = (uint16_t)(mem_read16(0xECF2U, 0x15EU));
    seg_ds = mem_read16(0xECF2U, (uint16_t)(0x15EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_002A; }
    src = (uint16_t)(mem_read16(0xECF2U, 0x172U));
    seg_es = mem_read16(0xECF2U, (uint16_t)(0x172U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0400U)) { goto L_0039; }
L_0025:
    acc = (uint16_t)(1U);
    goto L_003B;
L_002A:
    src = (uint16_t)(mem_read16(0xECF2U, 0x176U));
    seg_es = mem_read16(0xECF2U, (uint16_t)(0x176U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0400U)) { goto L_0025; }
L_0039:
    acc = (uint16_t)(acc - acc);
L_003B:
    return acc;
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) - hi8(cnt)));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    acc = set_hi8(acc, (uint8_t)(0x2AU));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) | mem_read8(seg_ds, src)));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    data = set_lo8(data, (uint8_t)(0x2AU));
    fpu_st[0] = (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + dst)) - fpu_st[0];
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    base = (uint16_t)(base - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    base = (uint16_t)(base - 1U);
    mem_write8(seg_es, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_es, (uint16_t)(base + src)) | lo8(acc)));
    base = (uint16_t)(base - 1U);
    mem_write8(seg_es, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_es, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(src + 0x3C2EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x3C2EU)) + hi8(acc)));
    stk_sp = (uint16_t)(stk_sp + 1U);
    base = (uint16_t)(base + 1U);
    stk_sp = (uint16_t)(stk_sp - 1U);
    return acc;
}
