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

/**
 * @brief E63A:0000 — Normalize and enqueue a Tektronix 11801 status/error event.
 *
 * Code ranges:
 *   4000 .. 4999 -> mapped to base event 0x00CD (205: Timebase/Acq subsystem error)
 *                   with sub_code = code - 4000.
 *   5000 ..      -> mapped to base event 0x0226 (550: Calibration/Hardware error)
 *                   with sub_code = code - 5000.
 *   < 4000       -> recorded verbatim (standard Tektronix 11801 event codes).
 */
void report_instrument_error(int16_t code, int16_t param, uint8_t ch, uint16_t aux, uint8_t sev)
{
    instrument_event_t ev;
    ev.sub_code   = 0;
    ev.channel_id = ch;
    ev.aux_param  = aux;
    ev.severity   = sev;

    if (code >= 4000 && code <= 4999) {
        ev.event_code = 0x00CD; /* 205 */
        ev.sub_code   = (int16_t)(code - 4000);
    } else if (code >= 5000) {
        ev.event_code = 0x0226; /* 550 */
        ev.sub_code   = (int16_t)(code - 5000);
    } else {
        ev.event_code = code;
    }

    (void)param;
    event_queue_enqueue(&ev);
}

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
 * @brief E70F:0000 — Blocking remote command character reader with abort check.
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
 * Complete Instruction-Lifted Common ROM Functions (93 functions)
 * Reconstructed directly from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief sub_E673_0000 @ E673:0000 (phys 0xE6730, 100 B, 39 insns)
 * @calls comm_read_with_abort(E70F:0000)
 */
uint16_t sub_E673_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x6D0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_003f;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_005e;
L_003f:;
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xC007U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_005e:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E673_0064 @ E673:0064 (phys 0xE6794, 191 B, 75 insns)
 * @calls sub_E673_0000(E673:0000), comm_read_with_abort(E70F:0000)
 */
uint16_t sub_E673_0064(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x6D8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00b1;
    cmn_far_call(cpu, 0xE673U, 0x0000U); /* sub_E673_0000 */
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0085;
L_007f:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_011d;
L_0085:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_007f;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_011b;
L_00b1:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_007f;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0DU));
    cmn_far_call(cpu, 0xE673U, 0x0000U); /* sub_E673_0000 */
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_007f;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0115;
    goto L_007f;
L_0115:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
L_011b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_011d:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E673_0123 @ E673:0123 (phys 0xE6853, 1581 B, 339 insns)
 * @calls sub_F78E_030F(F78E:030F), sub_E673_0064(E673:0064), sub_F576_01DC(F576:01DC), comm_read_with_abort(E70F:0000), memcpy_bytes(F7DE:0037)
 */
uint16_t sub_E673_0123(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x003CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0005U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_013b;
    goto L_0425;
L_013b:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x144U)))); return cpu->ax;
    cpu->ax = (uint16_t)(cmn_adc16(cpu, cpu->ax, (uint16_t)0x0504U));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->dx));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x50U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->bx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x2EU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0x6DCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DEU)));
    { uint16_t _ea = (uint16_t)(0x6D0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x6D0U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0400U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DEU)));
    { uint16_t _ea = (uint16_t)(0x6E0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6EAU)));
    { uint16_t _ea = (uint16_t)(0x6E4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6EAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0400U));
    { uint16_t _ea = (uint16_t)(0x6ECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6EAU)));
    { uint16_t _ea = (uint16_t)(0x6F0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6E8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6EAU)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x6F4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_01e8:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DEU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0640U));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0218;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x410EU);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0010U)));
    goto L_01e8;
L_0218:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0010U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x300FU));
    { uint16_t _ea = (uint16_t)(0x6F8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0241;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DCU))));
    cmn_far_call(cpu, 0xF78EU, 0x030FU); /* sub_F78E_030F */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_024b;
L_0241:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6DEU)));
L_024b:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x6FCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x704U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x706U)));
    { uint16_t _ea = (uint16_t)(0x700U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x70CU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x70EU)));
    { uint16_t _ea = (uint16_t)(0x708U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x714U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x716U)));
    { uint16_t _ea = (uint16_t)(0x710U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x718U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x720U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x722U)));
    { uint16_t _ea = (uint16_t)(0x71CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x724U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x728U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    cmn_tail_jump(cpu, 0xE673U, 0x06C9U); return cpu->ax;
    { uint16_t _ea = (uint16_t)(0x724U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x728U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    { uint16_t _ea = (uint16_t)(0x72CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_02e4:;
    { uint16_t _ea = (uint16_t)(0x720U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE673U, 0x0064U); /* sub_E673_0064 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!CMN_ZF(cpu)) goto L_02fd;
    cmn_tail_jump(cpu, 0xE673U, 0x06C9U); return cpu->ax;
L_02fd:;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    cmn_tail_jump(cpu, 0xE673U, 0x06C9U); return cpu->ax;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_034b;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_033c;
L_0330:;
    { uint16_t _ea = (uint16_t)(0x724U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0335:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_tail_jump(cpu, 0xE673U, 0x06C9U); return cpu->ax;
L_033c:;
    { uint16_t _ea = (uint16_t)(0x720U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_038f;
L_034b:;
    { uint16_t _ea = (uint16_t)(0x724U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0394;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0330;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(0x720U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
L_038f:;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
L_0394:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cpu->es = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)));
    { uint16_t _ea = (uint16_t)(0x720U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_03fd;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_03e0;
    goto L_0330;
L_03e0:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
L_03fd:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0409;
    cmn_tail_jump(cpu, 0xE673U, 0x06C0U); return cpu->ax;
L_0409:;
    { uint16_t _ea = (uint16_t)(0x724U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_02e4;
    { uint16_t _ea = (uint16_t)(0x730U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0335;
    { uint16_t _ea = (uint16_t)(0x730U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_tail_jump(cpu, 0xE673U, 0x06C5U); return cpu->ax;
L_0425:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0441;
    { uint16_t _ea = (uint16_t)(0x728U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
    { uint16_t _ea = (uint16_t)(0x72CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_0452;
L_0441:;
    { uint16_t _ea = (uint16_t)(0x728U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    { uint16_t _ea = (uint16_t)(0x72CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_0452:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x738U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x734U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x736U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x724U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_04bf;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x6D4U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_049d;
    goto L_0330;
L_049d:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(0x720U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x728U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
L_04bf:;
    { uint16_t _ea = (uint16_t)(0x724U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_04d6;
    { uint16_t _ea = (uint16_t)(0x728U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x3BU);
    if (CMN_ZF(cpu)) goto L_04d6;
    cmn_tail_jump(cpu, 0xE673U, 0x062FU); return cpu->ax;
L_04d6:;
    { uint16_t _ea = (uint16_t)(0x72CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x730U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0513;
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x738U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x73AU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x73CU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    goto L_052a;
L_0513:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x738U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x73AU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x73CU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
L_052a:;
    cpu->si = (uint16_t)(cpu->ax);
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x738U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x73AU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x73CU)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x36U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE673U, 0x05B3U); return cpu->ax; }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cpu->bx = (uint16_t)((uint16_t)0x057AU);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_056f:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_056f;
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE673U, 0x05A4U); return cpu->ax; }
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x8U)))); return cpu->ax;
}

/**
 * @brief sub_E6E8_0000 @ E6E8:0000 (phys 0xE6E80, 272 B, 91 insns)
 * @calls sub_E75E_0000(E75E:0000), sub_F78E_030F(F78E:030F)
 */
uint16_t sub_E6E8_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0xFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x300FU);
    if (!CMN_ZF(cpu)) goto L_0036;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x100U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x102U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_0036:;
    { uint16_t _ea = (uint16_t)(0x104U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if (!CMN_ZF(cpu)) goto L_0050;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_ZF(cpu)) goto L_0050;
L_004a:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_00f5;
L_0050:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_006c;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE75EU, 0x0000U); /* sub_E75E_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_004a;
L_006c:;
    { uint16_t _ea = (uint16_t)(0xFCU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x800DU));
    { uint16_t _ea = (uint16_t)(0x108U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00ad;
    { uint16_t _ea = (uint16_t)(0xFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF78EU, 0x030FU); /* sub_F78E_030F */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->dx));
    goto L_00c4;
L_00ad:;
    { uint16_t _ea = (uint16_t)(0xFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si + 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si + 0x4U), (uint16_t)(cpu->dx));
L_00c4:;
    { uint16_t _ea = (uint16_t)(0xFCU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0400U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(0xFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_00f5:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E6F9_0000 @ E6F9:0000 (phys 0xE6F90, 352 B, 121 insns)
 * @calls sub_F78E_0349(F78E:0349)
 */
uint16_t sub_E6F9_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x138U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0072;
    { uint16_t _ea = (uint16_t)(0x13CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x140U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_003b;
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0051;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_0051;
L_003b:;
    { uint16_t _ea = (uint16_t)(0x144U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0051;
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0058;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0058;
L_0051:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    goto L_0086;
L_0058:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x14AU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x148U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xF78EU, 0x0349U); /* sub_F78E_0349 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_0080;
L_0072:;
    { uint16_t _ea = (uint16_t)(0x13CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
L_0080:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_0086:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00db;
    { uint16_t _ea = (uint16_t)(0x14CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_00db;
    { uint16_t _ea = (uint16_t)(0x150U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_00db;
    { uint16_t _ea = (uint16_t)(0x13CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x154U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x14CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_00db;
    { uint16_t _ea = (uint16_t)(0x150U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x154U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_00db:;
    { uint16_t _ea = (uint16_t)(0x13CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x410EU);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x13CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x300FU);
    if (!CMN_ZF(cpu)) goto L_0128;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x158U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x15AU)));
    { uint16_t _ea = (uint16_t)(0x13CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_0128:;
    { uint16_t _ea = (uint16_t)(0x15CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_xor8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_xor8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_push(cpu, (uint16_t)(cpu->es));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_xor8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CH(cpu))));
    return cpu->ax;
}

/**
 * @brief comm_read_with_abort @ E70F:0000 (phys 0xE70F0, 162 B, 58 insns)
 * @calls sub_F576_023B(F576:023B), sub_E6E8_0000(E6E8:0000), sub_E769_0000(E769:0000), sub_F576_01DC(F576:01DC), sub_EC30_0000(EC30:0000), sub_E70F_00A2(E70F:00A2), vrtx_sleep_80ms(EFEB:060D)
 */
uint16_t cmn_e70f_0000_comm_read_with_abort(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
L_0005:;
    cmn_far_call(cpu, 0xF576U, 0x023BU); /* sub_F576_023B */
    { uint16_t _ea = (uint16_t)(0x4B8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_001a;
L_0014:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_009e;
L_001a:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE6E8U, 0x0000U); /* sub_E6E8_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_009c;
    { uint16_t _ea = (uint16_t)(0x4B8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0014;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0071;
    cmn_far_call(cpu, 0xE769U, 0x0000U); /* sub_E769_0000 */
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x00CBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U))));
    cmn_far_call(cpu, 0xEC30U, 0x0000U); /* sub_EC30_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    goto L_009e;
L_0071:;
    { uint16_t _ea = (uint16_t)(0x4BCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_008f;
    { uint16_t _ea = (uint16_t)(0x4C0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_008f;
    cmn_far_call(cpu, 0xE70FU, 0x00A2U); /* sub_E70F_00A2 */
    goto L_0005;
L_008f:;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    cmn_far_call(cpu, 0xEFEBU, 0x060DU); /* vrtx_sleep_80ms */
    goto L_0005;
L_009c:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_009e:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E70F_00A2 @ E70F:00A2 (phys 0xE7192, 764 B, 44 insns)
 * @calls sub_E70F_039E(E70F:039E)
 */
uint16_t sub_E70F_00A2(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(0x4C8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x4C4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x4D0U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x4CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x4D8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x4D4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x4E0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x4DCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x4E4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x039EU); /* sub_E70F_039E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)((uint16_t)0x0125U);
    cpu->cx = (uint16_t)((uint16_t)0x000BU);
L_0117:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0117;
    if (CMN_ZF(cpu)) goto L_0123;
    cmn_tail_jump(cpu, 0xE70FU, 0x02B2U); return cpu->ax;
L_0123:;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x16U)))); return cpu->ax;
}

/**
 * @brief sub_E70F_039E @ E70F:039E (phys 0xE748E, 174 B, 59 insns)
 * @calls sub_F7F2_0029(F7F2:0029)
 */
uint16_t sub_E70F_039E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x4DCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x011EU);
    if (CMN_ZF(cpu)) goto L_03df;
    { uint16_t _ea = (uint16_t)(0x4D4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x4DCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->es, (uint16_t)(cpu->bx), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->es, (uint16_t)(cpu->bx)))));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    goto L_0444;
L_03df:;
    { uint16_t _ea = (uint16_t)(0x4E4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03f2;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)((uint16_t)0xFFFFU);
    goto L_0444;
L_03f2:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4EAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4E8U))));
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4C6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4C4U))));
    cmn_far_call(cpu, 0xF7F2U, 0x0029U); /* sub_F7F2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_and16(cpu, cpu->si, (uint16_t)0x0100U);
    if (CMN_ZF(cpu)) goto L_042c;
    cpu->si = (uint16_t)(cmn_and16(cpu, cpu->si, (uint16_t)0x00FFU));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (CMN_ZF(cpu)) goto L_042c;
    { uint16_t _ea = (uint16_t)(0x4E4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_042c:;
    { uint16_t _ea = (uint16_t)(0x4CCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x4C4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (!CMN_ZF(cpu)) goto L_0444;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0444:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E70F_044C @ E70F:044C (phys 0xE753C, 164 B, 65 insns)
 * @calls sub_E70F_039E(E70F:039E)
 */
uint16_t sub_E70F_044C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_045b:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (!CMN_ZF(cpu)) goto L_0472;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE70FU, 0x039EU); /* sub_E70F_039E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    goto L_045b;
L_0472:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0020U);
    if (CMN_ZF(cpu)) goto L_047c;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x002CU);
    if (!CMN_ZF(cpu)) goto L_04b2;
L_047c:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE70FU, 0x039EU); /* sub_E70F_039E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0020U);
    if (CMN_ZF(cpu)) goto L_047c;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (CMN_ZF(cpu)) goto L_047c;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0025U);
    if (!CMN_ZF(cpu)) goto L_04b2;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE70FU, 0x039EU); /* sub_E70F_039E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_04b2:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->dx, (uint8_t)((uint8_t)0x2AU));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x14U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_DH(cpu))));
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_DH(cpu))));
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(0x3300U))));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x25D6U))));
    cpu->cx = (uint16_t)(cmn_sub16(cpu, cpu->cx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_DH(cpu))));
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x25D6U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_DH(cpu))));
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->di = (uint16_t)(cmn_sbb16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_E75E_0000 @ E75E:0000 (phys 0xE75E0, 176 B, 61 insns)
 */
uint16_t sub_E75E_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x98U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x94U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0075;
    { uint16_t _ea = (uint16_t)(0x9CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_004d;
L_0026:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x94U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0035:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x94U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_008f;
L_004d:;
    { uint16_t _ea = (uint16_t)(0x98U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xA0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_008c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xA0U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0035;
L_0075:;
    { uint16_t _ea = (uint16_t)(0x98U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x94U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0026;
L_008c:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_008f:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->cx = (uint16_t)(cmn_sub16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_E769_0000 @ E769:0000 (phys 0xE7690, 304 B, 97 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_restore(F7DE:002F), sub_E6F9_0000(E6F9:0000)
 */
uint16_t sub_E769_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xFEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0033;
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x102U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0033:;
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_004e:;
    { uint16_t _ea = (uint16_t)(0x10AU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x106U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!CMN_ZF(cpu)) goto L_0068;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (CMN_ZF(cpu)) goto L_006f;
L_0068:;
    cmn_far_call(cpu, 0xE6F9U, 0x0000U); /* sub_E6F9_0000 */
    goto L_004e;
L_006f:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x110U)));
    { uint16_t _ea = (uint16_t)(0x10AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x10AU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0400U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x110U)));
    { uint16_t _ea = (uint16_t)(0x106U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x116U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x118U)));
    { uint16_t _ea = (uint16_t)(0x112U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x116U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x118U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0400U));
    { uint16_t _ea = (uint16_t)(0x11AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x116U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x118U)));
    { uint16_t _ea = (uint16_t)(0x11EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x116U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x118U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x122U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_misc_op(cpu, "pushaw");
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x6U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), (uint8_t)0x2BU)));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0000 @ E77C:0000 (phys 0xE77C0, 68 B, 28 insns)
 * @calls sub_E93E_032B(E93E:032B), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x368U))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE93EU, 0x032BU); /* sub_E93E_032B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_003e;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_003e:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0044 @ E77C:0044 (phys 0xE7804, 783 B, 267 insns)
 * @calls fatal_panic_vector(FFFF:0005), b1_9e1c_0000(9E1C:0000), sub_E77C_0000(E77C:0000), sub_E77C_0858(E77C:0858)
 */
uint16_t sub_E77C_0044(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x368U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0130U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_009f;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6BU)))); return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cpu->es));
    cmn_misc_op(cpu, "lahf");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_BH(cpu))));
    cmn_misc_op(cpu, "lahf");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di - 0x6100U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x6100U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x3900U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x3900U)), CMN_BL(cpu))));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cmn_out8((uint16_t)((uint8_t)0x34U), CMN_AL(cpu));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_AL(cpu))));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_in8((uint16_t)((uint8_t)0x01U))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_CH(cpu))));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0036U));
    cmn_tail_jump(cpu, 0xE77CU, 0x007EU); return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0047U));
L_0091:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    goto L_00a4;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x005AU));
    goto L_0091;
L_009f:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_00a4:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0123;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->bx = (uint16_t)((uint16_t)0x00BEU);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_00b3:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_00b3;
    if (!CMN_ZF(cpu)) goto L_00f0;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x8U)))); return cpu->ax;
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_DL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_DL(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_BL(cpu))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x3EC5U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x3EC5U)), CMN_CH(cpu))));
    cpu->sp = (uint16_t)(cpu->sp + 0xEB1BU); return cpu->ax;
    cpu->bp = (uint16_t)(cmn_adc16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(0x3EC5U))));
    cmn_misc_op(cpu, "into");
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cpu->bx));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x2EU)));
    { uint16_t _ea = (uint16_t)(0x1BD2U); cpu->di = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->ds = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    goto L_00ea;
    { uint16_t _ea = (uint16_t)(0x1BD6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_00ea:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
L_00f0:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x004EU);
    if (!CMN_ZF(cpu)) goto L_0123;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint8_t)((uint8_t)0x00U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0113U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x0000U); /* b1_9e1c_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0113U);
    goto L_034d;
L_0123:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_012e;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    goto L_0131;
L_012e:;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
L_0131:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
L_0137:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_016f;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_016a;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1BDEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1BDAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BDCU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_016f;
L_016a:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    goto L_0137;
L_016f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01a2;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(CMN_AL(cpu)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0124U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x0000U); /* b1_9e1c_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0124U);
    goto L_034d;
L_01a2:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0001U));
L_01b7:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01c2;
    goto L_02a9;
L_01c2:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01d0;
    goto L_02a3;
L_01d0:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1BDEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1BDAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BDCU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01f2;
    goto L_02a3;
L_01f2:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0282;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0000U); /* sub_E77C_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0228;
    goto L_034d;
L_0228:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_02a3;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1BDEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1BDAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BDCU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_02a3;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0000U); /* sub_E77C_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_02a3;
    goto L_034d;
L_0282:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE77CU, 0x0858U); /* sub_E77C_0858 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_029a;
    goto L_034d;
L_029a:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0000U));
L_02a3:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    goto L_01b7;
L_02a9:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0337;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0322;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1BDEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1BDAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BDCU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0322;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE77CU, 0x0000U); /* sub_E77C_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_034d;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
L_0322:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0000U); /* sub_E77C_0000 */
    goto L_034a;
L_0337:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0858U); /* sub_E77C_0858 */
L_034a:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_034d:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0353 @ E77C:0353 (phys 0xE7B13, 435 B, 22 insns)
 */
uint16_t sub_E77C_0353(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0131U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) { cmn_tail_jump(cpu, 0xE77CU, 0x03A3U); return cpu->ax; }
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x380U)))); return cpu->ax;
    { uint16_t _tmp = cpu->bp; cpu->bp = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x5CFDU))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x71FDU))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x63FDU))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0506 @ E77C:0506 (phys 0xE7CC6, 319 B, 120 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), sub_E93E_001C(E93E:001C), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_0506(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0525;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_053d;
L_0525:;
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    goto L_063f;
L_053d:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0564;
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    goto L_063f;
L_0564:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    cpu->bx = (uint16_t)((uint16_t)0x057CU);
    cpu->cx = (uint16_t)((uint16_t)0x000AU);
L_0571:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0571;
    if (!CMN_ZF(cpu)) goto L_05a6;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x14U)))); return cpu->ax;
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0x0E00U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp)), CMN_CH(cpu))));
    return cpu->ax;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05CFU));
    return cpu->ax;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05CFU));
    return cpu->ax;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05CFU));
    return cpu->ax;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05CFU));
    return cpu->ax;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05ECU));
L_05a6:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x006DU);
    if (CMN_ZF(cpu)) goto L_05bf;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x006EU);
    if (CMN_ZF(cpu)) goto L_05bf;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
L_05bf:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_063f;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_05ec;
    cpu->ax = (uint16_t)((uint16_t)0x00E3U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00E3U);
    goto L_063f;
L_05ec:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_05a6;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36CU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x013DU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_062a;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x60AU)))); return cpu->ax;
    cmn_str_op(cpu, "cmpsb byte ptr [si], byte ptr es:[di]");
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05A6U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x62AU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x62AU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x62AU)))));
    cmn_str_op(cpu, "cmpsb byte ptr [si], byte ptr es:[di]");
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05A6U));
    cmn_str_op(cpu, "cmpsb byte ptr [si], byte ptr es:[di]");
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x05A6U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x62AU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x5A6U)))));
L_062a:;
    cpu->ax = (uint16_t)((uint16_t)0x00E8U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00E8U);
L_063f:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0645 @ E77C:0645 (phys 0xE7E05, 531 B, 171 insns)
 * @calls sub_E93E_001C(E93E:001C), sub_E77C_17B1(E77C:17B1), sub_E77C_0F61(E77C:0F61), sub_E93E_004C(E93E:004C), gpib_9e1c_02b2(9E1C:02B2), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_E77C_0645(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x012DU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0015U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_06d9;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x677U)))); return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(0xAA06U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_fpu_op(cpu, "fld dword ptr [0x6d9]");
    cmn_fpu_op(cpu, "fld dword ptr [0x6d9]");
    cmn_fpu_op(cpu, "fld dword ptr [0x6d9]");
    cmn_fpu_op(cpu, "fld dword ptr [0x6d9]");
    cmn_fpu_op(cpu, "fld dword ptr [0x6c6]");
    cmn_fpu_op(cpu, "fld dword ptr [0x6b1]");
    cpu->ax = (uint16_t)((uint16_t)0xD906U);
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_fpu_op(cpu, "fld dword ptr [0x6d9]");
    cpu->di = (uint16_t)((uint16_t)0xD906U);
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_sw_int(cpu, 0x06U);
    cmn_misc_op(cpu, "aam 6");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x000AU));
    goto L_06d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x000DU));
    goto L_06d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x00A9U));
    goto L_06d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x00AAU));
    goto L_06d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x00ABU));
    goto L_06d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x006DU));
    goto L_06d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0140U));
    goto L_06d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x00F5U));
L_06d9:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0141U);
    if (!CMN_ZF(cpu)) goto L_06ec;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0009U));
    goto L_06f1;
L_06ec:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0001U));
L_06f1:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x012EU);
    if (!CMN_ZF(cpu)) goto L_0704;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0008U));
    goto L_070e;
L_0704:;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
L_070e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_0714:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0776;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x006DU);
    if (CMN_ZF(cpu)) goto L_073d;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x006EU);
    if (CMN_ZF(cpu)) goto L_073d;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
L_073d:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0771;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0140U);
    if (CMN_ZF(cpu)) goto L_0760;
    goto L_0826;
L_0760:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE77CU, 0x17B1U); /* sub_E77C_17B1 */
    goto L_0845;
L_076e:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_0771:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0714;
L_0776:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_07f1;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x006DU);
    if (CMN_ZF(cpu)) goto L_07a9;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x006EU);
    if (CMN_ZF(cpu)) goto L_07a9;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
L_07a9:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0140U);
    if (!CMN_ZF(cpu)) goto L_07d0;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x17B1U); /* sub_E77C_17B1 */
L_07ca:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0852;
L_07d0:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x00ABU);
    if (!CMN_ZF(cpu)) goto L_07e4;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE77CU, 0x0F61U); /* sub_E77C_0F61 */
    goto L_07ca;
L_07e4:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    goto L_07ca;
L_07f1:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_080e;
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    goto L_0852;
L_080e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0822;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0822:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0852;
L_0826:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x00ABU);
    if (!CMN_ZF(cpu)) goto L_083a;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE77CU, 0x0F61U); /* sub_E77C_0F61 */
    goto L_0845;
L_083a:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
L_0845:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0852;
    goto L_076e;
L_0852:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0858 @ E77C:0858 (phys 0xE8018, 238 B, 53 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2)
 */
uint16_t sub_E77C_0858(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x368U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_088a;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_0882;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    goto L_0885;
L_0882:;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
L_0885:;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_08a2;
L_088a:;
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    cmn_tail_jump(cpu, 0xE77CU, 0x0940U); return cpu->ax;
L_08a2:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_08ce;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1BDEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1BDAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BDCU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_08ce;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_08d0;
L_08ce:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_08d0:;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_088a;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->bx = (uint16_t)((uint16_t)0x08E9U);
    cpu->cx = (uint16_t)((uint16_t)0x0005U);
L_08de:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_08de;
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE77CU, 0x0920U); return cpu->ax; }
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAU)))); return cpu->ax;
}

/**
 * @brief sub_E77C_0946 @ E77C:0946 (phys 0xE8106, 359 B, 116 insns)
 * @calls sub_E93E_004C(E93E:004C), sub_E77C_0044(E77C:0044), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_E77C_0946(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0035U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)((uint16_t)0x0044U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0980;
    goto L_0aa7;
L_0980:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_098e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0004U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_09bc;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_09b7;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1BE0U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1BDAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BDCU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_09bc;
L_09b7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_098e;
L_09bc:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0004U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_09e7;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0132U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x368U), (uint16_t)((uint16_t)0xFFFFU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0044U); /* sub_E77C_0044 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_09e7;
    goto L_0aa7;
L_09e7:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BCAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BCCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_09fc:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0004U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0a05;
    goto L_0a91;
L_0a05:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (!CMN_ZF(cpu)) goto L_0a8b;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_0a15:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0a5b;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C08U))));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0a56;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1C08U))));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1BDEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1BDAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BDCU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0a5b;
L_0a56:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_0a15;
L_0a5b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0a8b;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0132U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0x1C08U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x368U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0044U); /* sub_E77C_0044 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0aa7;
L_0a8b:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_09fc;
L_0a91:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0aa5;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0aa5:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0aa7:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0AAD @ E77C:0AAD (phys 0xE826D, 264 B, 99 insns)
 * @calls sub_E93E_0260(E93E:0260), sub_E93E_004C(E93E:004C), sub_E93E_07F3(E93E:07F3), switch_rom_bank(EFEB:0638), b1_a55e_096b(A55E:096B), sub_E93E_00D7(E93E:00D7)
 */
uint16_t sub_E77C_0AAD(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0260U); /* sub_E93E_0260 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0ad1;
    goto L_0baf;
L_0ad1:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0074U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0b0f;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAF7U)))); return cpu->ax;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CL(cpu))));
    cmn_misc_op(cpu, "ud2");
    cmn_misc_op(cpu, "ud2");
    cmn_misc_op(cpu, "ud2");
    cmn_misc_op(cpu, "ud2");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CL(cpu))));
    cmn_misc_op(cpu, "ud2");
    cmn_misc_op(cpu, "ud2");
    cmn_misc_op(cpu, "ud2");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CL(cpu))));
L_0b0f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0baf;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0b0f;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0b0f;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xA55EU, 0x096BU); /* b1_a55e_096b */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xA55EU, 0x096BU); /* b1_a55e_096b */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0b0f;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0b0f;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0159U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0baf;
    goto L_0b0f;
L_0baf:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0BB5 @ E77C:0BB5 (phys 0xE8375, 267 B, 91 insns)
 * @calls sub_E93E_0260(E93E:0260), sub_E77C_0AAD(E77C:0AAD), gpib_9e1c_02b2(9E1C:02B2), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_E77C_0BB5(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_0bd7:;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0c32;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x0260U); /* sub_E93E_0260 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0c2d;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0074U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0AADU); /* sub_E77C_0AAD */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0c2a;
    goto L_0cba;
L_0c2a:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_0c2d:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0bd7;
L_0c32:;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x0260U); /* sub_E93E_0260 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0c87;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0074U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0AADU); /* sub_E77C_0AAD */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0cba;
L_0c87:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0ca4;
    cpu->ax = (uint16_t)((uint16_t)0x00E5U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00E5U);
    goto L_0cba;
L_0ca4:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0cb8;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0cb8:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0cba:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0CC0 @ E77C:0CC0 (phys 0xE8480, 165 B, 63 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), switch_rom_bank(EFEB:0638), b1_8006_00d1(8006:00D1), b1_828f_01ee(828F:01EE), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_0CC0(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1BE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_0ceb;
L_0cd4:;
    cpu->ax = (uint16_t)((uint16_t)0x00CCU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00CCU);
    goto L_0d5f;
L_0ceb:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x8006U, 0x00D1U); /* b1_8006_00d1 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0x828FU, 0x01EEU); /* b1_828f_01ee */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0d4b;
    cpu->ax = (uint16_t)((uint16_t)0x0116U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0116U);
    goto L_0d5f;
L_0d4b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0cd4;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0d5f:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0D65 @ E77C:0D65 (phys 0xE8525, 508 B, 176 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_a261_0000(A261:0000), gpib_9e1c_02b2(9E1C:02B2), b1_9e98_0000(9E98:0000), sub_E93E_07F3(E93E:07F3), sub_E93E_00D7(E93E:00D7), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_E77C_0D65(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BF0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1BF4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0e1e;
L_0d9f:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0dc6;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xA261U, 0x0000U); /* b1_a261_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0dc6;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0d9f;
L_0dc6:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0df1;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x010EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010EU);
    goto L_0f5b;
L_0df1:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0dfc;
    goto L_0ed7;
L_0dfc:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xA261U, 0x0000U); /* b1_a261_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0e19;
    goto L_0ed7;
L_0e19:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_0df1;
L_0e1e:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_0e24:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0e66;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0e61;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0e66;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0e66;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0001U));
L_0e61:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0e24;
L_0e66:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0e9a;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0e82;
    goto L_0f46;
L_0e82:;
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    goto L_0f5b;
L_0e9a:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0ed7;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0ed2;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0ed7;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0ed7;
L_0ed2:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_0e9a;
L_0ed7:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x390U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x392U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0148U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x382U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0f5b;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0f42;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0f42:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0f5b;
L_0f46:;
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
L_0f5b:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_0F61 @ E77C:0F61 (phys 0xE8721, 295 B, 104 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), sub_E93E_001C(E93E:001C), switch_rom_bank(EFEB:0638), b1_828f_01ee(828F:01EE), sub_E93E_07F3(E93E:07F3), sub_E93E_00D7(E93E:00D7), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_0F61(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0f85;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0f9d;
L_0f85:;
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    goto L_1082;
L_0f9d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0fc6;
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    goto L_1082;
L_0fc6:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x828FU, 0x01EEU); /* b1_828f_01ee */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x828FU, 0x01EEU); /* b1_828f_01ee */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_106c;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_106c;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_102a;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_106c;
L_102a:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x014AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x382U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)((uint16_t)0x014CU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x390U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x392U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_1082;
L_106c:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_1082:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1088 @ E77C:1088 (phys 0xE8848, 699 B, 235 insns)
 * @calls switch_rom_bank(EFEB:0638), gpib_9e1c_02b2(9E1C:02B2), b1_9e98_0000(9E98:0000), sub_E93E_07F3(E93E:07F3), b1_9cba_0023(9CBA:0023), sub_E93E_00D7(E93E:00D7), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_E77C_1088(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x380U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x382U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_10df;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_10df;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_10df;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_1102;
L_10df:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    goto L_133d;
L_1102:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_116b;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_113f;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_1144;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_1144;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
L_113f:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_1102;
L_1144:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9CBAU, 0x0023U); /* b1_9cba_0023 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_116b;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_116b;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0001U));
    goto L_113f;
L_116b:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_1176;
    goto L_1276;
L_1176:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_119f;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    goto L_133d;
L_119f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_11c8;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x011DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x011DU);
    goto L_133d;
L_11c8:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_11cd:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x380U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_121e;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_1219;
L_11f6:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    goto L_133d;
L_1219:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_11cd;
L_121e:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x382U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
L_1228:;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_1253;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_11f6;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_1228;
L_1253:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    goto L_133d;
L_1276:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_12b3;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_12ae;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_12b3;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_12b3;
L_12ae:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_1276;
L_12b3:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36CU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFEU);
    if (!CMN_ZF(cpu)) goto L_12df;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00CCU));
    goto L_12e8;
L_12df:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00CBU));
L_12e8:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x390U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x392U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0149U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x382U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_133d;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_133b;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_133b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_133d:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1343 @ E77C:1343 (phys 0xE8B03, 230 B, 84 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_9cba_0023(9CBA:0023), b1_828f_01ee(828F:01EE), sub_E77C_1088(E77C:1088), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_1343(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1BE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_135a;
    goto L_140e;
L_135a:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0x9CBAU, 0x0023U); /* b1_9cba_0023 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0x828FU, 0x01EEU); /* b1_828f_01ee */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_140e;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE77CU, 0x13E8U); return cpu->ax; }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36CU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x013DU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_140e;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x13C8U)))); return cpu->ax;
    cmn_near_call(cpu, 0xE77CU, 0xFBDEU); /* near_e77c_fbde */
    cpu->cx = (uint16_t)(cmn_adc16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(0xE14U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x0EU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x0EU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x0EU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x0EU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0xE8U)));
    cpu->bp = (uint16_t)(cmn_adc16(cpu, cpu->bp, cpu->ax));
    cpu->bp = (uint16_t)(cmn_adc16(cpu, cpu->bp, cpu->ax));
    cpu->bp = (uint16_t)(cmn_adc16(cpu, cpu->bp, cpu->ax));
    cpu->cx = (uint16_t)(cmn_adc16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(0xE14U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x0EU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0xE8U)));
    cpu->bp = (uint16_t)(cmn_adc16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(0x3EC5U))));
    cmn_near_call(cpu, 0xE77CU, 0x9F09U); /* near_e77c_9f09 */
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xC540U));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) { cmn_tail_jump(cpu, 0xE77CU, 0x13FDU); return cpu->ax; }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x380U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x382U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE77CU, 0x1088U); /* sub_E77C_1088 */
    goto L_1420;
L_140e:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00F6U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
L_1420:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1429 @ E77C:1429 (phys 0xE8BE9, 529 B, 176 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), trampoline_b1_aae8_0009(EEB5:0000), sub_E93E_07F3(E93E:07F3), sub_E93E_004C(E93E:004C), sub_E93E_00D7(E93E:00D7), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_E77C_1429(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x1BECU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1BF0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_1489;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x012CU);
    if (CMN_ZF(cpu)) goto L_1489;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x00DDU);
    if (CMN_ZF(cpu)) goto L_1489;
    cpu->ax = (uint16_t)((uint16_t)0x00DCU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00DCU);
    goto L_1634;
L_1489:;
    { uint16_t _ea = (uint16_t)(0x1BECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_1493:;
    { uint16_t _ea = (uint16_t)(0x1BF0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_14a2;
    goto L_15c3;
L_14a2:;
    { uint16_t _ea = (uint16_t)(0x1BF4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_14cf;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_150b;
L_14ca:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_1493;
L_14cf:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_14ca;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_150b;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_150b;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0001U));
    goto L_14ca;
L_150b:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x012CU);
    if (CMN_ZF(cpu)) goto L_151e;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x00DDU);
    if (!CMN_ZF(cpu)) goto L_1533;
L_151e:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00DDU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0171U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
L_1533:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_1553;
    goto L_1634;
L_1553:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x012CU);
    if (CMN_ZF(cpu)) goto L_155d;
    goto L_14ca;
L_155d:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0148U));
    { uint16_t _ea = (uint16_t)(0x1BF4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_1575;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    goto L_1579;
L_1575:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
L_1579:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x382U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0059U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x003EU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x390U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x392U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_15c1;
    goto L_14ca;
L_15c1:;
    goto L_1634;
L_15c3:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_15e1;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_15dd;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_15dd:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_1634;
L_15e1:;
    { uint16_t _ea = (uint16_t)(0x1BF4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_1602;
    cpu->ax = (uint16_t)((uint16_t)0x010EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010EU);
    goto L_1634;
L_1602:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_161f;
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
    goto L_1634;
L_161f:;
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
L_1634:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_163A @ E77C:163A (phys 0xE8DFA, 375 B, 83 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_9e98_0000(9E98:0000), b1_9cba_0023(9CBA:0023), sub_E93E_07F3(E93E:07F3), b1_828f_01ee(828F:01EE)
 */
uint16_t sub_E77C_163A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_1675;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_167c;
L_1675:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x00FBU));
    goto L_16d2;
L_167c:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_169d;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x010DU));
    goto L_16d2;
L_169d:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_16c4;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9CBAU, 0x0023U); /* b1_9cba_0023 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_16d2;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x011DU));
    goto L_16d2;
L_16c4:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xE93EU, 0x07F3U); /* sub_E93E_07F3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_16d2:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x828FU, 0x01EEU); /* b1_828f_01ee */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x37AU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_1703;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x37AU), (uint16_t)((uint16_t)0xFFFEU));
L_1703:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE77CU, 0x174EU); return cpu->ax; }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE77CU, 0x174EU); return cpu->ax; }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x37AU)));
    cpu->bx = (uint16_t)((uint16_t)0x1727U);
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_171c:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_171c;
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE77CU, 0x1749U); return cpu->ax; }
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x10U)))); return cpu->ax;
}

/**
 * @brief sub_E77C_17B1 @ E77C:17B1 (phys 0xE8F71, 329 B, 105 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), sub_E93E_001C(E93E:001C), sub_E93E_004C(E93E:004C), sub_E93E_0260(E93E:0260), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_E77C_17B1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_17d2;
    { uint16_t _ea = (uint16_t)(0x1BE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_17ea;
L_17d2:;
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    goto L_18f4;
L_17ea:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_1811;
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010DU);
    goto L_18f4;
L_1811:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x000AU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0152U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_1851;
    goto L_18f4;
L_1851:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0260U); /* sub_E93E_0260 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_188e;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0074U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0175U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_18f4;
L_188e:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00A9U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x00C2U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_18f4;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00ABU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x00C0U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_18f4;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_18f2;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_18f2:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_18f4:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_18FA @ E77C:18FA (phys 0xE90BA, 30 B, 15 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2)
 */
uint16_t sub_E77C_18FA(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x009DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x009DU);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1918 @ E77C:1918 (phys 0xE90D8, 56 B, 23 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_1918(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1BF8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_193e;
    cpu->ax = (uint16_t)((uint16_t)0x00F3U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00F3U);
    goto L_194c;
L_193e:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_194c:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1950 @ E77C:1950 (phys 0xE9110, 23 B, 12 insns)
 * @calls sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_1950(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1967 @ E77C:1967 (phys 0xE9127, 51 B, 21 insns)
 * @calls sub_E93E_00D7(E93E:00D7)
 */
uint16_t sub_E77C_1967(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0158U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x390U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x392U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_199A @ E77C:199A (phys 0xE915A, 81 B, 33 insns)
 * @calls sub_E93E_08C9(E93E:08C9), sub_E93E_004C(E93E:004C), gpib_9e1c_02b2(9E1C:02B2)
 */
uint16_t sub_E77C_199A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0256U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE93EU, 0x08C9U); /* sub_E93E_08C9 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_19d0;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_19e5;
L_19d0:;
    cpu->ax = (uint16_t)((uint16_t)0x00DBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00DBU);
L_19e5:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_19EB @ E77C:19EB (phys 0xE91AB, 146 B, 50 insns)
 * @calls sub_E93E_004C(E93E:004C), gpib_a619_02e2(A619:02E2), gpib_9e1c_02b2(9E1C:02B2)
 */
uint16_t sub_E77C_19EB(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1BFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_1a62;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00FCU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_1a18:;
    { uint16_t _ea = (uint16_t)(0x1BFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_1a49;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_1a77;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_1a18;
L_1a49:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_1a5d;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_1a5d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    goto L_1a77;
L_1a62:;
    cpu->ax = (uint16_t)((uint16_t)0x00DAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00DAU);
L_1a77:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1A7D @ E77C:1A7D (phys 0xE923D, 61 B, 26 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E77C_1A7D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_1aa6;
    cpu->ax = (uint16_t)((uint16_t)0x00D7U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    goto L_1ab4;
L_1aa6:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_1ab4:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1ABA @ E77C:1ABA (phys 0xE927A, 202 B, 81 insns)
 * @calls fpu_push_double(F9CA:0011), fpu_trunc_to_int(F9CA:0083), sub_EEB5_022E(EEB5:022E), sub_EEB5_0267(EEB5:0267), sub_EC40_00AB(EC40:00AB), sprintf_a(F8BE:0000), sub_E93E_0219(E93E:0219)
 */
uint16_t sub_E77C_1ABA(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0030U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x13AFU);
    if (!CMN_ZF(cpu)) goto L_1afc;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [di + 0x384]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x0083U); /* fpu_trunc_to_int */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x022EU); /* sub_EEB5_022E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_1af7:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_1b7e;
L_1afc:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0267U); /* sub_EEB5_0267 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_1b2a;
    { uint16_t _ea = (uint16_t)(0x1C00U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_1b2f;
L_1b2a:;
    { uint16_t _ea = (uint16_t)(0x1C04U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_1b2f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x1C10U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_1b7e;
    goto L_1af7;
L_1b7e:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E77C_1B84 @ E77C:1B84 (phys 0xE9344, 156 B, 55 insns)
 * @calls sub_E93E_004C(E93E:004C), gpib_9e1c_02b2(9E1C:02B2)
 */
uint16_t sub_E77C_1B84(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_1bae;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_1bc3;
L_1bae:;
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
L_1bc3:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xE18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xE18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xF18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xF18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x1018U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x1018U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x22BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x22BU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_BH(cpu))));
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xBAU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xB4U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x2EU);
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    if (CMN_PF(cpu)) goto L_1bfe;
L_1bfe:;
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    cpu->sp = (uint16_t)(cpu->sp + 0x002BU); return cpu->ax;
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xD8U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x07U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)0x0064U, (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)0x0064U), CMN_AH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E93E_0000 @ E93E:0000 (phys 0xE93E0, 28 B, 15 insns)
 */
uint16_t sub_E93E_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xB24U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_0016;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0018;
L_0016:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0018:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_001C @ E93E:001C (phys 0xE93FC, 48 B, 26 insns)
 * @calls trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t sub_E93E_001C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0044;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0046;
L_0044:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0046:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_004C @ E93E:004C (phys 0xE942C, 139 B, 47 insns)
 * @calls sub_E673_0123(E673:0123), sub_EF35_0000(EF35:0000), gpib_a619_034e(A619:034E)
 */
uint16_t sub_E93E_004C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0094;
    { uint16_t _ea = (uint16_t)(0xB28U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE673U, 0x0123U); /* sub_E673_0123 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xB28U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0090;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB2EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB2CU))));
    goto L_00c9;
L_0090:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_00d3;
L_0094:;
    { uint16_t _ea = (uint16_t)(0xB30U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEF35U, 0x0000U); /* sub_EF35_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xB30U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0090;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB36U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB34U))));
L_00c9:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xA619U, 0x034EU); /* gpib_a619_034e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_00d3:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_00D7 @ E93E:00D7 (phys 0xE94B7, 182 B, 67 insns)
 * @calls sub_ECF2_0000(ECF2:0000), ipc_send_msg(F2EB:029D), vrtx_qsignal(EFEB:0704), vrtx_qwait(EFEB:07A1), sub_F2EB_0000(F2EB:0000), gpib_a619_034e(A619:034E), sub_ECF2_0029(ECF2:0029)
 */
uint16_t sub_E93E_00D7(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0042U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0000U); /* sub_ECF2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0374U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x39EU))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xB38U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x376U))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x374U))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0172;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_016b;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x40U))));
    cmn_far_call(cpu, 0xA619U, 0x034EU); /* gpib_a619_034e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_0177;
L_016b:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    goto L_0177;
L_0172:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0177:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0029U); /* sub_ECF2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_018D @ E93E:018D (phys 0xE956D, 140 B, 55 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_a006_0000(A006:0000), b1_9cba_0023(9CBA:0023), Query(AE0E:09B8)
 */
uint16_t sub_E93E_018D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA006U, 0x0000U); /* b1_a006_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0027U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9CBAU, 0x0023U); /* b1_9cba_0023 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAE0EU, 0x09B8U); /* Query */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_01ff;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0202;
L_01ff:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
L_0202:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_0219 @ E93E:0219 (phys 0xE95F9, 71 B, 25 insns)
 * @calls str_len(F98B:00E6), sub_E93E_004C(E93E:004C)
 */
uint16_t sub_E93E_0219(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0xFFFCU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x370U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x372U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36EU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_0260 @ E93E:0260 (phys 0xE9640, 203 B, 77 insns)
 * @calls gpib_9e1c_02b2(9E1C:02B2), switch_rom_bank(EFEB:0638), b1_9be7_0000(9BE7:0000), b1_9e98_0000(9E98:0000), sub_E93E_001C(E93E:001C)
 */
uint16_t sub_E93E_0260(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x36AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0284;
    { uint16_t _ea = (uint16_t)(0xB3CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_02a2;
L_0284:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_029c;
    cpu->ax = (uint16_t)((uint16_t)0x00E6U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_029c:;
    cpu->ax = (uint16_t)((uint16_t)0x00E6U);
    goto L_0325;
L_02a2:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9BE7U, 0x0000U); /* b1_9be7_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0x9E98U, 0x0000U); /* b1_9e98_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0312;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_030d;
    cpu->ax = (uint16_t)((uint16_t)0x00E7U);
L_02fe:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_030d:;
    cpu->ax = (uint16_t)((uint16_t)0x00E7U);
    goto L_0325;
L_0312:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0323;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_030d;
    cpu->ax = (uint16_t)((uint16_t)0x0105U);
    goto L_02fe;
L_0323:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0325:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_032B @ E93E:032B (phys 0xE970B, 1224 B, 15 insns)
 */
uint16_t sub_E93E_032B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x368U)));
    cpu->bx = (uint16_t)((uint16_t)0x034BU);
    cpu->cx = (uint16_t)((uint16_t)0x0005U);
L_0340:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0340;
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE93EU, 0x0388U); return cpu->ax; }
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAU)))); return cpu->ax;
}

/**
 * @brief sub_E93E_07F3 @ E93E:07F3 (phys 0xE9BD3, 214 B, 83 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_bada_0145(BADA:0145)
 */
uint16_t sub_E93E_07F3(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0038U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x34U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xBADAU, 0x0145U); /* b1_bada_0145 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x34U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0041U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0878;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x83DU)))); return cpu->ax;
    cpu->si = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), CMN_AH(cpu))));
    cmn_misc_op(cpu, "insb byte ptr es:[di], dx");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x8U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x8U)), CMN_DH(cpu))));
    if (CMN_SF(cpu)) goto L_084f;
    if (CMN_SF(cpu)) goto L_0851;
    if (CMN_SF(cpu)) goto L_0853;
    if (CMN_SF(cpu)) goto L_0855;
    if (CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE93EU, 0x0857U); return cpu->ax; }
L_084f:;
    if (CMN_SF(cpu)) goto L_0859;
L_0851:;
    if (CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE93EU, 0x085BU); return cpu->ax; }
L_0853:;
    if (CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE93EU, 0x085DU); return cpu->ax; }
L_0855:;
    cmn_push(cpu, (uint16_t)(cpu->di));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_or8(cpu, CMN_BH(cpu), CMN_AL(cpu))));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
L_0859:;
    cpu->sp = (uint16_t)(cpu->sp + 0xFFFFU); return cpu->ax;
    goto L_0878;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)((uint16_t)0x0007U));
    goto L_0878;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)((uint16_t)0x0027U));
    goto L_0878;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)((uint16_t)0x0047U));
    goto L_0878;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)((uint16_t)0x0067U));
L_0878:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x33U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint16_t)(cpu->ax));
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_089e;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x32U))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB5AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint16_t)(cpu->ax));
L_089e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x36U))));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB58U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xB54U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB56U)));
    (void)cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0100U);
    if (CMN_ZF(cpu)) goto L_08c0;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_08c3;
L_08c0:;
    cpu->ax = (uint16_t)((uint16_t)0x0107U);
L_08c3:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_08C9 @ E93E:08C9 (phys 0xE9CA9, 552 B, 199 insns)
 * @calls str_len(F98B:00E6)
 */
uint16_t sub_E93E_08C9(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0094U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_08d7:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_090a;
    cpu->bx = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xFFDFU));
    cmn_wr8(cpu->es, (uint16_t)(cpu->bx - 0x8EU), (uint8_t)(CMN_AL(cpu)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_08d7;
L_090a:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8EU))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, (uint16_t)0x0041U));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xB5CU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB5EU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_092e;
    goto L_0ae8;
L_092e:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8EU))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, (uint16_t)0x0041U));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xB5CU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0xB60U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB64U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_0968:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0999;
    cpu->bx = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx - 0x8EU))));
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_ZF(cpu)) goto L_0999;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_0968;
L_0999:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if (CMN_ZF(cpu)) goto L_09a7;
    goto L_0a6c;
L_09a7:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x94U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x92U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x8U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x92U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x90U), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x8EU))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x8FU), (uint8_t)(CMN_AL(cpu)));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8FU)), (uint8_t)0x80U);
    if (CMN_ZF(cpu)) goto L_09e1;
    goto L_0a64;
L_09e1:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8FU))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xB66U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB68U)));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x08U);
    if (!CMN_ZF(cpu)) goto L_0a1f;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8FU))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xB66U))));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x03U);
    if (!CMN_ZF(cpu)) goto L_0a1f;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8FU)), (uint8_t)0x5FU);
    if (CMN_ZF(cpu)) goto L_0a1f;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8FU)), (uint8_t)0x2FU);
    if (CMN_ZF(cpu)) goto L_0a1f;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8FU)), (uint8_t)0x2EU);
    if (!CMN_ZF(cpu)) goto L_0a64;
L_0a1f:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x90U)), (uint8_t)0x80U);
    if (!CMN_ZF(cpu)) goto L_0a64;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x90U))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xB66U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB68U)));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x08U);
    if (!CMN_ZF(cpu)) goto L_0a6c;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x90U))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xB66U))));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x03U);
    if (!CMN_ZF(cpu)) goto L_0a6c;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x90U)), (uint8_t)0x5FU);
    if (CMN_ZF(cpu)) goto L_0a6c;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x90U)), (uint8_t)0x2FU);
    if (CMN_ZF(cpu)) goto L_0a6c;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x90U)), (uint8_t)0x2EU);
    if (CMN_ZF(cpu)) goto L_0a6c;
L_0a64:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->si));
L_0a6c:;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cpu->ax = (uint16_t)(cpu->si);
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0a98;
    { uint16_t _ea = (uint16_t)(0xB60U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB64U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0aa2;
    goto L_0add;
L_0a98:;
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0aa0;
    goto L_0968;
L_0aa0:;
    goto L_0add;
L_0aa2:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0aa7:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0ad5;
    cpu->bx = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx - 0x8EU))));
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_ZF(cpu)) goto L_0ad5;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0aa7;
L_0ad5:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (CMN_ZF(cpu)) goto L_0a98;
L_0add:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0ae8;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    goto L_0aeb;
L_0ae8:;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
L_0aeb:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E93E_0AF1 @ E93E:0AF1 (phys 0xE9ED1, 127 B, 47 insns)
 * @calls switch_rom_bank(EFEB:0638), cal_verify_module_revisions:(D1F6:029D)
 */
uint16_t sub_E93E_0AF1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD1F6U, 0x029DU); /* cal_verify_module_revisions: */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xC0U);
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sub8(cpu, CMN_BL(cpu), CMN_DL(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->dx));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sub8(cpu, CMN_BL(cpu), CMN_DL(cpu))));
    cpu->bp = (uint16_t)(cmn_sub16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->bp = (uint16_t)(cmn_sub16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)0xDA2CU)));
    cpu->cx = (uint16_t)(cmn_sub16(cpu, cpu->cx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x68FCU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0xC2BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0xC2BU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xD18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xD18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xE18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xE18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xF18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xF18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x1018U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x1018U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_BL(cpu))));
    cpu->bp = (uint16_t)(cmn_sub16(cpu, cpu->bp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_E9F5_0000 @ E9F5:0000 (phys 0xE9F50, 2688 B, 927 insns)
 * @calls sub_E93E_004C(E93E:004C), sub_E93E_001C(E93E:001C), sub_E9F5_0C0D(E9F5:0C0D), sub_E77C_0BB5(E77C:0BB5), sub_EC40_00AB(EC40:00AB), sprintf_len(F8BE:004A), fpu_push_double(F9CA:0011), sprintf_a(F8BE:0000), ... (+16 more)
 */
uint16_t sub_E9F5_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x00E8U));
    { uint16_t _ea = (uint16_t)(0xCBAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0018;
    goto L_04aa;
L_0018:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0001U));
L_002e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0008U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0067;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U))));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0062;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE9F5U, 0x0C0DU); /* sub_E9F5_0C0D */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0062;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0062:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_002e;
L_0067:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)((uint16_t)0x0000U));
L_006c:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCF0U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD60U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00cd;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCF0U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD62U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCF0U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD64U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_00c8;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_00c8:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    goto L_006c;
L_00cd:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0000U));
L_00d2:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_011e;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xCF2U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCF4U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0119;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0139U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0175U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0BB5U); /* sub_E77C_0BB5 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_011e;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0119:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_00d2;
L_011e:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)((uint16_t)0x0001U));
L_0123:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_012c;
    goto L_027f;
L_012c:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCD4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di - 0xC0U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0148;
    goto L_0279;
L_0148:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0122U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0152U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0DB7U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x004AU); /* sprintf_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x005BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x00E6U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCD4U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->si));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [di - 0xbe]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0DBBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x004AU); /* sprintf_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x005DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x00E6U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCD4U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->si));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [di - 0xba]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0DC1U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0279;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0279:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    goto L_0123;
L_027f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)), (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_0288;
    goto L_0319;
L_0288:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0038U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0122U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0152U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0DC6U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0319;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0319:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_034e;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xDCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAB45U, 0x064FU); /* b1_ab45_064f */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_034e:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xDAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCED3U, 0x0000U); /* b1_ced3_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U))));
    cmn_far_call(cpu, 0xCED3U, 0x00F7U); /* b1_ced3_00f7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xCE6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6AU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x68U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xDAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCEB7U, 0x0000U); /* b1_ceb7_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)((uint16_t)0x0000U));
L_03ac:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD40U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_03f4;
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD42U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_03ef;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_03ef:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    goto L_03ac;
L_03f4:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5EU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0466;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x003DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0DC9U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0466;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0466:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0172U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00C6U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0491;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0491:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_04a5;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_04a5:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_04aa:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x366U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_04c6;
    { uint16_t _ea = (uint16_t)(0xCBEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_04cb;
L_04c6:;
    { uint16_t _ea = (uint16_t)(0xCC2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_04cb:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xCC6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_04f9;
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCCEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xCCAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCCCU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3EU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint16_t)(cpu->ax));
    goto L_04fe;
L_04f9:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint16_t)((uint16_t)0xFFFFU));
L_04fe:;
    { uint16_t _ea = (uint16_t)(0xCD0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5EU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0000U));
L_050d:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_052c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCD4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0xC0U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_050d;
L_052c:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xE8U), (uint16_t)((uint16_t)0xF000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xE6U), (uint16_t)((uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xCD6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x010FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_05b4;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_05b4:;
    { uint16_t _ea = (uint16_t)(0xCDAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xCDEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xCE2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x68U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xCE6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xDAU), (uint16_t)((uint16_t)0x0007U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCED3U, 0x0000U); /* b1_ced3_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCED3U, 0x00F7U); /* b1_ced3_00f7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0085U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0185U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0D9EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0DA7U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0190U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0DB0U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_06c2;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_06c2:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0000U));
L_06c7:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0718;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0713;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCEEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xCEAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCECU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0713;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0131U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x002BU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0353U); /* sub_E77C_0353 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0718;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0713:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_06c7;
L_0718:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0142U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x00A4U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD00U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCFEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0004U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0143U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x00A4U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD00U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCFEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0004U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x014DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCF8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCF6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0142U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x014DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCFCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCFAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_086e;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_086e:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x001CU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0052U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0899;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0899:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0038U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0158U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_08ca;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_08ca:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00A2U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0094U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_08f5;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_08f5:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x00FDU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0150U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0920;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0C07U); return cpu->ax;
L_0920:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0001U));
L_0925:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_092e;
    cmn_tail_jump(cpu, 0xE9F5U, 0x0BA8U); return cpu->ax;
L_092e:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U))));
    cmn_far_call(cpu, 0xE93EU, 0x001CU); /* sub_E93E_001C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0942;
L_093d:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_0925;
L_0942:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0038U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_093d;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCD4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0xC0U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0000U); /* sub_ECF2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCD4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x00BEU));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x8B51U, 0x0CBCU); /* b1_8b51_0cbc */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x70U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCD4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x00BAU));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x8B51U, 0x0CBCU); /* b1_8b51_0cbc */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0029U); /* sub_ECF2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cpu->ax = (uint16_t)((uint16_t)0x0172U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9CBAU, 0x0023U); /* b1_9cba_0023 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6CU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0a71;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)((uint16_t)0x007BU));
    goto L_0a76;
L_0a71:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)((uint16_t)0x00DDU));
L_0a76:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    return cpu->ax;
}

/**
 * @brief sub_E9B8_0E50 @ E9B8:0E50 (phys 0xEA9D0, 397 B, 123 insns)
 * @calls sub_EC40_00AB(EC40:00AB), sub_E93E_0219(E93E:0219), sub_E93E_004C(E93E:004C), sub_E77C_0506(E77C:0506)
 */
uint16_t sub_E9B8_0E50(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE93EU, 0x0219U); /* sub_E93E_0219 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0e7c;
    goto L_0fd7;
L_0e7c:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0152U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0eb6;
    goto L_0fd7;
L_0eb6:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)((uint16_t)0x0000U));
L_0ebb:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCF0U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD16U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0f1c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCF0U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD18U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xCF0U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD1AU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0f17;
    goto L_0fd7;
L_0f17:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    goto L_0ebb;
L_0f1c:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)((uint16_t)0x0000U));
L_0f21:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD78U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0f3b;
    cmn_tail_jump(cpu, 0xE9B8U, 0x0D0DU); return cpu->ax;
L_0f3b:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD7AU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE77CU, 0x0506U); /* sub_E77C_0506 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0fd7;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    goto L_0f21;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0017U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0142U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0fd7;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0x0017U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x0143U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0fd7;
    cmn_tail_jump(cpu, 0xE9B8U, 0x03F9U); return cpu->ax;
L_0fd7:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E9F5_0C0D @ E9F5:0C0D (phys 0xEAB5D, 451 B, 115 insns)
 * @calls sub_E93E_004C(E93E:004C), b1_ad67_0620(AD67:0620)
 */
uint16_t sub_E9F5_0C0D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)((uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36AU), (uint16_t)(cpu->ax));
L_0c38:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD02U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0c6e;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0cb4;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0000U));
    goto L_0c38;
L_0c6e:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0c73:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD0AU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0cb2;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xAD67U, 0x0620U); /* b1_ad67_0620 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0c73;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xE93EU, 0x004CU); /* sub_E93E_004C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0c73;
    goto L_0cb4;
L_0cb2:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0cb4:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cpu->si = (uint16_t)((uint16_t)0x002BU);
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xC2U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xD8U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x58U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x06U);
    cmn_misc_op(cpu, "daa");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x1U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x1U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_BH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    /* nop */
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1U), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1U)), CMN_AL(cpu))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x88U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x94U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x52U);
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0x4128U)));
    cmn_wr8(cpu->ds, (uint16_t)(0x4800U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x4800U)), CMN_AL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x88U);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE9F5U));
    { uint16_t _tmp = cpu->cx; cpu->cx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE9F5U));
    cmn_misc_op(cpu, "cdq");
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0xE9F5U));
    cpu->ax = (uint16_t)(cmn_adc16(cpu, cpu->ax, (uint16_t)0x1400U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_DL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0xF00U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0xF00U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x3D00U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x3D00U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x3D00U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x3D00U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x7800U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x7800U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di - 0x7700U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x7700U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x6400U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x6400U)), CMN_BL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x6500U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x6500U)), CMN_AH(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_EAD2_0000 @ EAD2:0000 (phys 0xEAD20, 1172 B, 428 insns)
 * @calls sub_EC72_0100(EC72:0100), gpib_a7c1_0000(A7C1:0000), gpib_9e1c_02b2(9E1C:02B2), sub_F576_0302(F576:0302), sub_EAD2_0A26(EAD2:0A26), sub_EAD2_092D(EAD2:092D), sub_EAD2_0757(EAD2:0757), sub_E93E_00D7(E93E:00D7), ... (+4 more)
 */
uint16_t sub_EAD2_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x3A2U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x3A4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_002f;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x0100U); /* sub_EC72_0100 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_002f:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + 0x3A0U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
L_0042:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0002U);
    if (!CMN_CF(cpu)) goto L_00b6;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFEU);
    if (CMN_ZF(cpu)) goto L_0062;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_007f;
L_0062:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_006a;
    goto L_0329;
L_006a:;
    cpu->ax = (uint16_t)((uint16_t)0x009DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
L_0074:;
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_0329;
L_007f:;
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx - 0x8U), (uint16_t)(cpu->si));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!CMN_ZF(cpu)) goto L_00b1;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00b1;
    { uint16_t _ea = (uint16_t)(0xAB0U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_00b1;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF576U, 0x0302U); /* sub_F576_0302 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_00b1:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)))));
    goto L_0042;
L_00b6:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x08U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), cpu->ax)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x9U)), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xAB4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xAB6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
L_00fd:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if (CMN_CF(cpu)) goto L_0108;
    goto L_0206;
L_0108:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFEU);
    if (CMN_ZF(cpu)) goto L_0125;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0125;
    goto L_01a7;
L_0125:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_012d;
    goto L_0329;
L_012d:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x378U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x007DU);
    if (!CMN_ZF(cpu)) goto L_0144;
L_0139:;
    cpu->ax = (uint16_t)((uint16_t)0x00A7U);
L_013c:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    goto L_0074;
L_0144:;
    cpu->ax = (uint16_t)((uint16_t)0x0227U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(cmn_or16(cpu, cpu->di, cpu->di));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0190;
L_015a:;
    cpu->ax = (uint16_t)(cpu->di);
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAB8U)));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cpu->dx));
    if (CMN_ZF(cpu)) goto L_0167;
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
L_0167:;
    (void)cmn_sub16(cpu, cpu->di, (uint16_t)0x0002U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_016f;
    goto L_0329;
L_016f:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xEAD2U, 0x0A26U); /* sub_EAD2_0A26 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    goto L_0329;
L_0190:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0000U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0199;
    goto L_0329;
L_0199:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_far_call(cpu, 0xEAD2U, 0x092DU); /* sub_EAD2_092D */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0329;
L_01a7:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!CMN_ZF(cpu)) goto L_01cd;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01cd;
    { uint16_t _ea = (uint16_t)(0xAB0U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_01cd;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF576U, 0x0302U); /* sub_F576_0302 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_01cd:;
    (void)cmn_sub16(cpu, cpu->di, (uint16_t)0x2A00U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01e8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x378U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x007DU);
    if (CMN_ZF(cpu)) goto L_01e2;
    goto L_02ca;
L_01e2:;
    cpu->ax = (uint16_t)((uint16_t)0x006DU);
    goto L_013c;
L_01e8:;
    cpu->bx = (uint16_t)(cpu->di);
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x9U)), CMN_AL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)))));
    goto L_00fd;
L_0206:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x9U))));
    cmn_misc_op(cpu, "cwde");
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xABAU)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFEU);
    if (CMN_ZF(cpu)) goto L_022c;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_025d;
L_022c:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0234;
    goto L_0329;
L_0234:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x378U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x007DU);
    if (!CMN_ZF(cpu)) goto L_0243;
    goto L_0139;
L_0243:;
    cpu->ax = (uint16_t)((uint16_t)0x0227U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(cmn_or16(cpu, cpu->di, cpu->di));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_025a;
    goto L_0329;
L_025a:;
    goto L_015a;
L_025d:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!CMN_ZF(cpu)) goto L_0283;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0283;
    { uint16_t _ea = (uint16_t)(0xAB0U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0283;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF576U, 0x0302U); /* sub_F576_0302 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0283:;
    cpu->ax = (uint16_t)(cpu->si);
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x9U)));
    if (CMN_ZF(cpu)) goto L_029a;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_029c;
L_029a:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_029c:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_02a6;
    goto L_034d;
L_02a6:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x378U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x007DU);
    if (CMN_ZF(cpu)) goto L_02b5;
    goto L_033b;
L_02b5:;
    cpu->ax = (uint16_t)((uint16_t)0x006CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->si = (uint16_t)((uint16_t)0xFFFEU);
    goto L_0329;
L_02ca:;
    cpu->ax = (uint16_t)(cpu->di);
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAB8U)));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cpu->dx));
    if (CMN_ZF(cpu)) goto L_02de;
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0001U));
    goto L_02e3;
L_02de:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0000U));
L_02e3:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xEAD2U, 0x0A26U); /* sub_EAD2_0A26 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0329;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0324;
    cpu->bx = (uint16_t)(cpu->di);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)((uint16_t)0x0001U);
    goto L_01e8;
L_0324:;
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->di));
    goto L_01e8;
L_0329:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->si));
L_0330:;
    cmn_far_call(cpu, 0xEAD2U, 0x0757U); /* sub_EAD2_0757 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_048e;
L_033b:;
    cpu->ax = (uint16_t)((uint16_t)0x0228U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_034d:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x378U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x007DU);
    if (!CMN_ZF(cpu)) goto L_0380;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + 0x390U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + 0x392U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + 0x394U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_03df;
L_0380:;
    cpu->di = (uint16_t)(cmn_or16(cpu, cpu->di, cpu->di));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_03df;
    cpu->ax = (uint16_t)(cpu->di);
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAB8U)));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cpu->dx));
    if (CMN_ZF(cpu)) goto L_03a9;
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03a9;
    cpu->ax = (uint16_t)((uint16_t)0x022BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_03a9:;
    (void)cmn_sub16(cpu, cpu->di, (uint16_t)0x0002U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_03ce;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xEAD2U, 0x0A26U); /* sub_EAD2_0A26 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    goto L_03df;
L_03ce:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_03df;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_far_call(cpu, 0xEAD2U, 0x092DU); /* sub_EAD2_092D */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_03df:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + 0x3A0U), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xABEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xABCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0x9CD2U, 0x0000U); /* gpib_9cd2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (CMN_ZF(cpu)) goto L_042b;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if (CMN_ZF(cpu)) goto L_042b;
    cpu->ax = (uint16_t)((uint16_t)0x009DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)((uint16_t)0xFFFEU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    goto L_0330;
L_042b:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x3A2U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x3A4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0480;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!CMN_ZF(cpu)) goto L_046e;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0xEC72U, 0x03E8U); /* sub_EC72_03E8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x027BU); /* sub_EC72_027B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0480;
L_046e:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x03E8U); /* sub_EC72_03E8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_0480:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEAD2U, 0x09E1U); /* sub_EAD2_09E1 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_048e:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EAD2_0494 @ EAD2:0494 (phys 0xEB1B4, 707 B, 234 insns)
 * @calls sub_EAD2_079F(EAD2:079F), gpib_9cd2_0000(9CD2:0000), sub_EC72_0100(EC72:0100), sub_EAD2_092D(EAD2:092D), switch_rom_bank(EFEB:0638), b1_cc5b_053e(CC5B:053E), sub_EC72_03E8(EC72:03E8), sub_EC72_027B(EC72:027B), ... (+6 more)
 */
uint16_t sub_EAD2_0494(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xAB4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xAB6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x14FFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
L_04bc:;
    { uint16_t _ea = (uint16_t)(0xAC0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_04fa;
    { uint16_t _ea = (uint16_t)(0xAC4U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAC8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint8_t)0x2CU);
    if (!CMN_ZF(cpu)) goto L_04f5;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAC8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    goto L_04fa;
L_04f5:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    goto L_04bc;
L_04fa:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
L_0504:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if (CMN_ZF(cpu)) goto L_0512;
    goto L_06a5;
L_0512:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x254U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x7FFEU);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0521;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x254U), (uint16_t)((uint16_t)0x7FFFU));
L_0521:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x254U)));
L_0530:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0574;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEAD2U, 0x079FU); /* sub_EAD2_079F */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0563;
    goto L_073f;
L_0563:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_0574:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xABEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xABCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9CD2U, 0x0000U); /* gpib_9cd2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si + 0x3A2U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_05a5;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEC72U, 0x0100U); /* sub_EC72_0100 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_05a5:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!CMN_ZF(cpu)) goto L_05c9;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xABEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xABCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0x9CD2U, 0x0000U); /* gpib_9cd2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_0504;
L_05c9:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_05f5;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEAD2U, 0x079FU); /* sub_EAD2_079F */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_05f5;
    goto L_073f;
L_05f5:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_062f;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_far_call(cpu, 0xEAD2U, 0x092DU); /* sub_EAD2_092D */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xCC5BU, 0x053EU); /* b1_cc5b_053e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_062f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0638;
    goto L_072d;
L_0638:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (CMN_ZF(cpu)) goto L_064b;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if (CMN_ZF(cpu)) goto L_064b;
    goto L_072d;
L_064b:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si + 0x3A2U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0694;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!CMN_ZF(cpu)) goto L_0682;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEC72U, 0x03E8U); /* sub_EC72_03E8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x027BU); /* sub_EC72_027B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0694;
L_0682:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x03E8U); /* sub_EC72_03E8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_0694:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEAD2U, 0x09E1U); /* sub_EAD2_09E1 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0751;
L_06a5:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (!CMN_ZF(cpu)) goto L_072d;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr cs:[0xaca]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [di + 0x2d6]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if (!CMN_CF(cpu)) goto L_06ca;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr cs:[0xacc]");
    goto L_06fa;
L_06ca:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr cs:[0xace]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [di + 0x2d6]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if (CMN_ZF(cpu)) goto L_0702;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr cs:[0xad0]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [di + 0x2d6]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0702;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr cs:[0xad2]");
L_06fa:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [di + 0x2d6]");
L_0702:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [di + 0x2d6]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x0083U); /* fpu_trunc_to_int */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    goto L_0530;
L_072d:;
    cpu->ax = (uint16_t)((uint16_t)0x009DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_073f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)((uint16_t)0xFFFEU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEAD2U, 0x0757U); /* sub_EAD2_0757 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_0751:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EAD2_0757 @ EAD2:0757 (phys 0xEB477, 72 B, 28 insns)
 * @calls b1_9e1c_01b0(9E1C:01B0), sub_EAD2_09E1(EAD2:09E1)
 */
uint16_t sub_EAD2_0757(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0xFFFEU);
    if (CMN_ZF(cpu)) goto L_0778;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0x16U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->ax));
L_0778:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0x9E1CU, 0x01B0U); /* b1_9e1c_01b0 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xEAD2U, 0x09E1U); /* sub_EAD2_09E1 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EAD2_079F @ EAD2:079F (phys 0xEB4BF, 398 B, 139 insns)
 * @calls vrtx_lock(EFEB:07BD), switch_rom_bank(EFEB:0638), param_db_get:(AAE8:0009), vrtx_unlock(EFEB:07C3), sub_E93E_00D7(E93E:00D7), memcpy_words(F7DE:0053), gpib_9e1c_02b2(9E1C:02B2), b1_cc5b_053e(CC5B:053E)
 */
uint16_t sub_EAD2_079F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
L_07a7:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0869;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)((uint16_t)0x0091U));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x380U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xAD8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xADAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x390U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x392U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE93EU, 0x00D7U); /* sub_E93E_00D7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0863;
    goto L_07a7;
L_0863:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0927;
L_0869:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0883;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    goto L_089e;
L_0883:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0894;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    goto L_0899;
L_0894:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_0899:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
L_089e:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0925;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x18U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_08dc;
    cpu->ax = (uint16_t)((uint16_t)0x00A2U);
    goto L_08df;
L_08dc:;
    cpu->ax = (uint16_t)((uint16_t)0x00A1U);
L_08df:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_08f9;
    goto L_0863;
L_08f9:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xCC5BU, 0x053EU); /* b1_cc5b_053e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0863;
L_0925:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0927:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EAD2_092D @ EAD2:092D (phys 0xEB64D, 180 B, 71 insns)
 * @calls vrtx_lock(EFEB:07BD), switch_rom_bank(EFEB:0638), param_db_get:(AAE8:0009), memset_words(F7DE:008B), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_EAD2_092D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAD4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_09d6;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_09d6;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x008BU); /* memset_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_09d6:;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EAD2_09E1 @ EAD2:09E1 (phys 0xEB701, 69 B, 29 insns)
 * @calls gpib_a78e_0000(A78E:0000), gpib_a619_02e2(A619:02E2)
 */
uint16_t sub_EAD2_09E1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xADCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0a05;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0a05;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xA78EU, 0x0000U); /* gpib_a78e_0000 */
    goto L_0a1f;
L_0a05:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!CMN_ZF(cpu)) goto L_0a22;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0a22;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
L_0a1f:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0a22:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EAD2_0A26 @ EAD2:0A26 (phys 0xEB746, 202 B, 65 insns)
 * @calls sub_EAD2_079F(EAD2:079F), sub_EAD2_092D(EAD2:092D)
 */
uint16_t sub_EAD2_0A26(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0xAE0U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0a6b;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0a4d:;
    (void)cmn_sub16(cpu, cpu->di, cpu->si);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0a6b;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x7U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x1U))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U)));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0a4d;
L_0a6b:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xEAD2U, 0x079FU); /* sub_EAD2_079F */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x18U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0aa6;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0aa6;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x14U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_far_call(cpu, 0xEAD2U, 0x092DU); /* sub_EAD2_092D */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0aa6:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd32(cpu->ds, (uint16_t)(0x1CU)))); return cpu->ax;
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xACU);
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_BL(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x660U)))); return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(0x60A2U))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(0x60BAU))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(0x3U))));
    return cpu->ax;
}

/**
 * @brief sub_EB81_0000 @ EB81:0000 (phys 0xEB810, 244 B, 90 insns)
 * @calls vrtx_lock(EFEB:07BD), switch_rom_bank(EFEB:0638), b1_c11b_006d(C11B:006D), vrtx_unlock(EFEB:07C3), sub_EC39_0000(EC39:0000), sub_EC3E_0000(EC3E:0000), sub_EB81_00F4(EB81:00F4)
 */
uint16_t sub_EB81_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x13EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x140U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xC11BU, 0x006DU); /* b1_c11b_006d */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC39U, 0x0000U); /* sub_EC39_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0075;
L_0070:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_00ee;
L_0075:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x25U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xBU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEC3EU, 0x0000U); /* sub_EC3E_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEC39U, 0x0000U); /* sub_EC39_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0070;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEC3EU, 0x0000U); /* sub_EC3E_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xEB81U, 0x00F4U); /* sub_EB81_00F4 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_00ee:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EB81_00F4 @ EB81:00F4 (phys 0xEB904, 92 B, 37 insns)
 */
uint16_t sub_EB81_00F4(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U)), CMN_AL(cpu))));
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->di));
L_0114:;
    (void)cmn_sub16(cpu, cpu->si, cpu->di);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0127;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U)), CMN_AL(cpu))));
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    goto L_0114;
L_0127:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U))));
    cmn_misc_op(cpu, "cwde");
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x142U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U))));
    cmn_misc_op(cpu, "cwde");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd32(cpu->ds, (uint16_t)(cpu->si - 0x2600U)))); return cpu->ax;
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_EB96_0000 @ EB96:0000 (phys 0xEB960, 70 B, 32 insns)
 * @calls sub_EB96_0159(EB96:0159), gpib_keyword_lookup(EC40:0000)
 */
uint16_t sub_EB96_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEB96U, 0x0159U); /* sub_EB96_0159 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x0000U); /* gpib_keyword_lookup */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EB96_0046 @ EB96:0046 (phys 0xEB9A6, 275 B, 97 insns)
 * @calls trampoline_b1_aae8_0009(EEB5:0000), sub_EC40_00AB(EC40:00AB), sub_EEB5_0137(EEB5:0137), b1_ac72_0274(AC72:0274), sub_EB96_0159(EB96:0159), gpib_keyword_lookup(EC40:0000)
 */
uint16_t sub_EB96_0046(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x00D6U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC8U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xD6U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD6U))));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD4U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00a6;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_0138;
L_00a6:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_00ae:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0006U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_00b6;
    goto L_0138;
L_00b6:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD6U))));
    cmn_far_call(cpu, 0xEEB5U, 0x0137U); /* sub_EEB5_0137 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD2U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0134;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00e3;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U), (uint16_t)((uint16_t)0x0000U));
    goto L_00ee;
L_00e3:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCCU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCCU)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_00ee:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD2U))));
    cmn_far_call(cpu, 0xAC72U, 0x0274U); /* b1_ac72_0274 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCEU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCCU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCCU)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD2U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEB96U, 0x0159U); /* sub_EB96_0159 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_0134:;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_00ae;
L_0138:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xC8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x0000U); /* gpib_keyword_lookup */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EB96_0159 @ EB96:0159 (phys 0xEBAB9, 247 B, 104 insns)
 * @calls trampoline_b1_aae8_0009(EEB5:0000), fpu_push_double(F9CA:0011), sub_EB96_026C(EB96:026C), sub_F8BE_006C(F8BE:006C)
 */
uint16_t sub_EB96_0159(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0199;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x372U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x374U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldz");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0xc]");
    goto L_0205;
L_0199:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x372U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x374U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_01ef;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    goto L_01f8;
L_01ef:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
L_01f8:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_0205:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0xc]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0xc]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_far_call(cpu, 0xEB96U, 0x026CU); /* sub_EB96_026C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x03FEU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF8BEU, 0x006CU); /* sub_F8BE_006C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0016U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EBBB_0000 @ EBBB:0000 (phys 0xEBBB0, 28 B, 15 insns)
 * @calls gpib_keyword_lookup(EC40:0000)
 */
uint16_t sub_EBBB_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0407U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x0000U); /* gpib_keyword_lookup */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EB96_026C @ EB96:026C (phys 0xEBBCC, 436 B, 62 insns)
 * @calls trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t sub_EB96_026C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x013DU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0282;
    cmn_tail_jump(cpu, 0xEB96U, 0x0363U); return cpu->ax;
L_0282:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x28BU)))); return cpu->ax;
    cmn_str_op(cpu, "stosw word ptr es:[di], ax");
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x3U)))));
    cmn_misc_op(cpu, "arpl word ptr [bp + di], ax");
    cmn_misc_op(cpu, "arpl word ptr [bp + di], ax");
    cmn_misc_op(cpu, "arpl word ptr [bp + di], ax");
    cmn_misc_op(cpu, "arpl word ptr [bp + di], ax");
    cmn_misc_op(cpu, "arpl word ptr [bp + di], ax");
    cmn_misc_op(cpu, "arpl word ptr [bp + di], ax");
    cmn_str_op(cpu, "stosw word ptr es:[di], ax");
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x54FEU)))));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x6302U)))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x3U))));
    cmn_misc_op(cpu, "arpl word ptr [bp + di], ax");
    cmn_str_op(cpu, "stosw word ptr es:[di], ax");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0xA7EU)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x11U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x11U)), CMN_BH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    goto L_02d1;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
L_02d1:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0004U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) { cmn_tail_jump(cpu, 0xEB96U, 0x0314U); return cpu->ax; }
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2EEU)))); return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->ax)));
    cmn_misc_op(cpu, "lsl dx, word ptr [si]");
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->dx));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    return cpu->ax;
}

/**
 * @brief sub_EBD8_0000 @ EBD8:0000 (phys 0xEBD80, 631 B, 239 insns)
 * @calls sub_F8BE_006C(F8BE:006C), sub_EC40_00AB(EC40:00AB), str_len(F98B:00E6), comm_read_with_abort(E70F:0000), memcpy_bytes(F7DE:0037), sub_F576_01DC(F576:01DC), sub_F487_01B7(F487:01B7), sub_EBD8_0277(EBD8:0277), ... (+3 more)
 */
uint16_t sub_EBD8_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0562U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x006CU); /* sub_F8BE_006C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x556U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0031;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0138U));
    goto L_003c;
L_0031:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0152U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)))));
L_003c:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0569U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU))));
    cmn_far_call(cpu, 0xF8BEU, 0x006CU); /* sub_F8BE_006C */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_008c;
    goto L_01dc;
L_008c:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_00a8;
    goto L_026e;
L_00a8:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00cc;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_00d1;
L_00cc:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_00d1:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x55AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_010a;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    cmn_far_call(cpu, 0xEBD8U, 0x0277U); /* sub_EBD8_0277 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_0271;
L_010a:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0123;
    goto L_01fc;
L_0123:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0142;
    goto L_026e;
L_0142:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x25U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x23U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_016e;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_0173;
L_016e:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_0173:;
    { uint16_t _ea = (uint16_t)(0x55EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0180;
    goto L_021f;
L_0180:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    cmn_far_call(cpu, 0xEBD8U, 0x03F6U); /* sub_EBD8_03F6 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_019e;
    goto L_026e;
L_019e:;
    { uint16_t _ea = (uint16_t)(0x556U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01cd;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U))));
    cmn_far_call(cpu, 0xEB81U, 0x00F4U); /* sub_EB81_00F4 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x28U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_01d7;
L_01cd:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
L_01d7:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0271;
L_01dc:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_01fa;
    goto L_00a8;
L_01fa:;
    goto L_026e;
L_01fc:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_021d;
    goto L_0142;
L_021d:;
    goto L_026e;
L_021f:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_024a;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_026e;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_019e;
L_024a:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_026e;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
    goto L_019e;
L_026e:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_0271:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EBD8_0277 @ EBD8:0277 (phys 0xEBFF7, 383 B, 157 insns)
 * @calls sprintf_len(F8BE:004A), comm_read_with_abort(E70F:0000), memcpy_bytes(F7DE:0037), sub_F576_01DC(F576:01DC), sub_F487_01B7(F487:01B7), sub_EFC9_0000(EFC9:0000)
 */
uint16_t sub_EBD8_0277(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x00D2U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_028a:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0295;
    goto L_031a;
L_0295:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0002U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x056EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->bp));
    cpu->dx = (uint16_t)(cpu->ss);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x00CEU));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x004AU); /* sprintf_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cpu->di));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x00BCU);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0314;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_02cc;
    goto L_03b2;
L_02cc:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_02e8;
    goto L_03ed;
L_02e8:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_030d;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_0312;
L_030d:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_0312:;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0314:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_028a;
L_031a:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0572U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->bp));
    cpu->dx = (uint16_t)(cpu->ss);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x00CEU));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x004AU); /* sprintf_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cpu->di));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xD2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xD2U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx - 0xCEU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_03ae;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03d2;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_03ed;
L_0384:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03a9;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_03ae;
L_03a9:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_03ae:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_03f0;
L_03b2:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_03d0;
    goto L_02e8;
L_03d0:;
    goto L_03ed;
L_03d2:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0384;
L_03ed:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_03f0:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EBD8_03F6 @ EBD8:03F6 (phys 0xEC176, 394 B, 158 insns)
 * @calls comm_read_with_abort(E70F:0000), memcpy_bytes(F7DE:0037), sub_F576_01DC(F576:01DC), sub_F487_01B7(F487:01B7), sub_EFC9_0000(EFC9:0000)
 */
uint16_t sub_EBD8_03F6(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x00D4U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD4U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_0419:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0421;
    goto L_04ab;
L_0421:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx + 0x1U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x00BCU);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0419;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0454;
    goto L_0511;
L_0454:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0470;
    goto L_054c;
L_0470:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0495;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_049a;
L_0495:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_049a:;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD4U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    goto L_0419;
L_04ab:;
    cpu->bx = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->cx = (uint16_t)(cmn_pop(cpu));
    cpu->bx = (uint16_t)(cmn_sub16(cpu, cpu->bx, (uint16_t)0x00D4U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->dx, cpu->cx);
    if (!CMN_ZF(cpu)) goto L_04c1;
    (void)cmn_sub16(cpu, cpu->ax, cpu->bx);
    if (CMN_ZF(cpu)) goto L_050d;
L_04c1:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0531;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_054c;
L_04e3:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0508;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_050d;
L_0508:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_050d:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_054f;
L_0511:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_052f;
    goto L_0470;
L_052f:;
    goto L_054c;
L_0531:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_04e3;
L_054c:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_054f:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0x2BU))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xC0U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x88U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x43U);
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->cx = (uint16_t)(cmn_dec16(cpu, cpu->cx));
    cpu->sp = (uint16_t)(cmn_inc16(cpu, cpu->sp));
    (void)cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x6431U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x2C64U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_EC30_0000 @ EC30:0000 (phys 0xEC300, 144 B, 41 insns)
 */
uint16_t sub_EC30_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0006U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_005f;
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x66U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)(CMN_AL(cpu)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_004a;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
L_004a:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0059;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint8_t)(CMN_AL(cpu)));
L_0059:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)))));
L_005f:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_EC39_0000 @ EC39:0000 (phys 0xEC390, 80 B, 27 insns)
 * @calls comm_read_with_abort(E70F:0000), sub_EFC9_0000(EFC9:0000)
 */
uint16_t sub_EC39_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0025;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    goto L_003c;
L_0025:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
L_003c:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC3E_0000 @ EC3E:0000 (phys 0xEC3E0, 32 B, 14 insns)
 * @calls sub_F576_01DC(F576:01DC), sub_F487_01B7(F487:01B7)
 */
uint16_t sub_EC3E_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0015;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_001a;
L_0015:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_001a:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_keyword_lookup @ EC40:0000 (phys 0xEC400, 171 B, 70 insns)
 * @calls str_len(F98B:00E6), comm_read_with_abort(E70F:0000), memcpy_bytes(F7DE:0037), sub_F576_01DC(F576:01DC), sub_F487_01B7(F487:01B7), sub_EFC9_0000(EFC9:0000)
 */
uint16_t gpib_keyword_lookup(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0083;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0087;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    goto L_009b;
L_0059:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_007e;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_0083;
L_007e:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_0083:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_00a5;
L_0087:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
L_009b:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0059;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_00a5:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC40_00AB @ EC40:00AB (phys 0xEC4AB, 115 B, 40 insns)
 * @calls memcpy_bytes(F7DE:0037)
 */
uint16_t sub_EC40_00AB(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00cf;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1CAU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1C6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1C8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    goto L_00e6;
L_00cf:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1CAU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1C6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1C8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
L_00e6:;
    cpu->si = (uint16_t)(cpu->ax);
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1CAU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1C6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1C8U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cpu->si);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC40_011E @ EC40:011E (phys 0xEC51E, 178 B, 71 insns)
 * @calls b1_ab77_0000(AB77:0000), comm_read_with_abort(E70F:0000), sub_F576_01DC(F576:01DC), sub_F487_01B7(F487:01B7), sub_EFC9_0000(EFC9:0000)
 */
uint16_t sub_EC40_011E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xAB77U, 0x0000U); /* b1_ab77_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_01bd;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_019f;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE70FU, 0x0000U); /* comm_read_with_abort */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_01bd;
L_0163:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di + 0x16U); cpu->si = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0196;
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
    goto L_019b;
L_0196:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_019b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_01c0;
L_019f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0163;
L_01bd:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_01c0:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_or16(cpu, cpu->bp, cpu->bp));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    return cpu->ax;
}

/**
 * @brief sub_EC5D_0000 @ EC5D:0000 (phys 0xEC5D0, 110 B, 45 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_cd11_06bd(CD11:06BD), b1_acc7_00a2(ACC7:00A2), gpib_keyword_lookup(EC40:0000)
 */
uint16_t sub_EC5D_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x130U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xCD11U, 0x06BDU); /* b1_cd11_06bd */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0039;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    goto L_003c;
L_0039:;
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_003c:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xACC7U, 0x00A2U); /* b1_acc7_00a2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x0000U); /* gpib_keyword_lookup */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC40_023E @ EC40:023E (phys 0xEC63E, 110 B, 45 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_cd11_06d9(CD11:06D9), b1_acc7_00a2(ACC7:00A2), gpib_keyword_lookup(EC40:0000)
 */
uint16_t sub_EC40_023E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x130U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xCD11U, 0x06D9U); /* b1_cd11_06d9 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0277;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    goto L_027a;
L_0277:;
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_027a:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xACC7U, 0x00A2U); /* b1_acc7_00a2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x0000U); /* gpib_keyword_lookup */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC40_02AC @ EC40:02AC (phys 0xEC6AC, 116 B, 45 insns)
 * @calls sub_FAD2_0C28(FAD2:0C28), sub_EC40_00AB(EC40:00AB), gpib_keyword_lookup(EC40:0000)
 */
uint16_t sub_EC40_02AC(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_far_call(cpu, 0xFAD2U, 0x0C28U); /* sub_FAD2_0C28 */
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x134U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x00ABU); /* sub_EC40_00AB */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x22U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEC40U, 0x0000U); /* gpib_keyword_lookup */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd32(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_BH(cpu))));
    cmn_sw_int(cpu, 0x00U);
    cmn_misc_op(cpu, "outsb dx, byte ptr [si]");
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->dx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U)), CMN_BL(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)((uint8_t)0x00U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x1U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x1U)), cpu->sp)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x6800U);
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_EC72_0000 @ EC72:0000 (phys 0xEC720, 256 B, 97 insns)
 * @calls memcpy_bytes(F7DE:0037), memset_bytes(F7DE:006F), sub_EC72_0100(EC72:0100), sub_EC72_02B9(EC72:02B9)
 */
uint16_t sub_EC72_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0482U));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x486U)));
    if (CMN_ZF(cpu)) goto L_001d;
    goto L_00c8;
L_001d:;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U)));
    if (CMN_ZF(cpu)) goto L_0026;
    goto L_00c8;
L_0026:;
    cpu->ax = (uint16_t)((uint16_t)0x00A5U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03DDU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0037U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x044BU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x484U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x486U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x006FU); /* memset_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x488U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x48AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x484U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->es, (uint16_t)(cpu->bx + 0x484U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x484U)))));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00a4;
    (void)cmn_and16(cpu, cpu->si, (uint16_t)0x0100U);
    if (CMN_ZF(cpu)) goto L_00a4;
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x04C6U);
    goto L_00ef;
L_00a4:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00b8;
    { uint16_t _ea = (uint16_t)(0x4AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_00fc;
L_00b8:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x0100U); /* sub_EC72_0100 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_00fc;
L_00c8:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x484U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->es, (uint16_t)(cpu->bx + 0x484U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x484U)))));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00fc;
    (void)cmn_and16(cpu, cpu->si, (uint16_t)0x0100U);
    if (CMN_ZF(cpu)) goto L_00fc;
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x04CCU);
L_00ef:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0xEC72U, 0x02B9U); /* sub_EC72_02B9 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_00fc:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC72_0100 @ EC72:0100 (phys 0xEC820, 379 B, 121 insns)
 * @calls switch_rom_bank(EFEB:0638), touch_ui_cdcc_0ee2(CDCC:0EE2), sub_ECF2_0000(ECF2:0000), ipc_send_msg(F2EB:029D), sub_ECF2_0029(ECF2:0029), vrtx_sleep_80ms(EFEB:060D), vrtx_lock(EFEB:07BD), str_copy(F98B:00A0), ... (+2 more)
 */
uint16_t sub_EC72_0100(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0082U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0x4AEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0130;
    cmn_far_call(cpu, 0xCDCCU, 0x0EE2U); /* touch_ui_cdcc_0ee2 */
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ds = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!CMN_ZF(cpu)) goto L_01a5;
L_0130:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0007U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0xF000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0000U); /* sub_ECF2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x4B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x4B6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0029U); /* sub_ECF2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0188:;
    { uint16_t _ea = (uint16_t)(0x4B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0199;
    cmn_far_call(cpu, 0xEFEBU, 0x060DU); /* vrtx_sleep_80ms */
    goto L_0188;
L_0199:;
    { uint16_t _ea = (uint16_t)(0x4AEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_0259;
L_01a5:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x48AU)));
    if (!CMN_ZF(cpu)) goto L_01db;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x488U)));
    if (!CMN_ZF(cpu)) goto L_01db;
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4BCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4BAU))));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    goto L_01f5;
L_01db:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x48AU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x488U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4BCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4BAU))));
    cmn_far_call(cpu, 0xF98BU, 0x0000U); /* sub_F98B_0000 */
L_01f5:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x80U), (uint16_t)((uint16_t)0x0003U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x82U), (uint16_t)((uint16_t)0xF000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0000U); /* sub_ECF2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x4B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x007AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x82U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x4B6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xECF2U, 0x0029U); /* sub_ECF2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0248:;
    { uint16_t _ea = (uint16_t)(0x4B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0259;
    cmn_far_call(cpu, 0xEFEBU, 0x060DU); /* vrtx_sleep_80ms */
    goto L_0248;
L_0259:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x486U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x488U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x48AU), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC72_027B @ EC72:027B (phys 0xEC99B, 62 B, 26 insns)
 * @calls memset_words(F7DE:008B)
 */
uint16_t sub_EC72_027B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x488U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x48AU), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x484U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x486U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x006FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x008BU); /* memset_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC72_02B9 @ EC72:02B9 (phys 0xEC9D9, 280 B, 101 insns)
 * @calls memset_bytes(F7DE:006F), memcpy_bytes(F7DE:0037), str_ncopy(F98B:00C1)
 */
uint16_t sub_EC72_02B9(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x486U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (!CMN_ZF(cpu)) goto L_02e5;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (CMN_ZF(cpu)) goto L_02e8;
L_02e5:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
L_02e8:;
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, (uint16_t)0x03A6U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->bx));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x4BEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x4BEU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U))));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0322;
    goto L_03a5;
L_0322:;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (CMN_ZF(cpu)) goto L_033b;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x486U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U))));
    cmn_far_call(cpu, 0xF7DEU, 0x006FU); /* memset_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_033b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0003U);
    if (!CMN_ZF(cpu)) goto L_039c;
    cpu->ax = (uint16_t)((uint16_t)0x00A5U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03DDU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0037U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x044BU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x484U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x486U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x006FU); /* memset_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03A6U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x488U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x48AU), (uint16_t)(cpu->dx));
    goto L_03a5;
L_039c:;
    cpu->ax = (uint16_t)(cpu->si);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x484U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U)), cpu->ax)));
L_03a5:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x486U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U))));
    cmn_far_call(cpu, 0xF98BU, 0x00C1U); /* str_ncopy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x484U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U)), cpu->ax)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC72_03D1 @ EC72:03D1 (phys 0xECAF1, 23 B, 12 insns)
 * @calls sub_EC72_027B(EC72:027B)
 */
uint16_t sub_EC72_03D1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x027BU); /* sub_EC72_027B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC72_03E8 @ EC72:03E8 (phys 0xECB08, 47 B, 20 insns)
 * @calls vrtx_delay_ms(EFEB:069E)
 */
uint16_t sub_EC72_03E8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0401;
    { uint16_t _ea = (uint16_t)(0x4AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0413;
L_0401:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x4C0U))));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0413:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EC72_0417 @ EC72:0417 (phys 0xECB37, 201 B, 74 insns)
 * @calls sub_EC72_0100(EC72:0100)
 */
uint16_t sub_EC72_0417(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x486U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0441;
    { uint16_t _ea = (uint16_t)(0x4AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0469;
L_0441:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
L_0447:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x011EU);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0469;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x488U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x48AU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x484U)));
    if (!CMN_CF(cpu)) goto L_0469;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x484U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x484U)))));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0447;
L_0469:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x484U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(CMN_AL(cpu)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cmn_far_call(cpu, 0xEC72U, 0x0100U); /* sub_EC72_0100 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x488U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x484U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x486U), (uint16_t)(cpu->dx));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x00U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x31U)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->sp = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x68FCU), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x68FCU)), cpu->dx)));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AH(cpu), CMN_DL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU)), cpu->cx)));
    cmn_misc_op(cpu, "aaa");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_CH(cpu))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_BH(cpu))));
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->cx = (uint16_t)(cmn_dec16(cpu, cpu->cx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_BH(cpu))));
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->cx = (uint16_t)(cmn_dec16(cpu, cpu->cx));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief task13_comm_router_b @ ECC0:0000 (phys 0xECC00, 288 B, 92 insns)
 * @calls vrtx_qwait(EFEB:07A1), int_disable(F7DE:002B), int_enable(F7DE:0035), sub_EEB5_022E(EEB5:022E), sub_ECD2_011D(ECD2:011D), vrtx_delay_ms(EFEB:069E), vrtx_lock(EFEB:07BD), sub_F7D0_0000(F7D0:0000), ... (+4 more)
 */
uint16_t task13_comm_router_b(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xF6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xFAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0xFEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0027:;
    { uint16_t _ea = (uint16_t)(0x102U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xF6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0041:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x106U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00a3;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x022EU); /* sub_EEB5_022E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x022EU); /* sub_EEB5_022E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0095;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0095;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0095;
    cmn_far_call(cpu, 0xECD2U, 0x011DU); /* sub_ECD2_011D */
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_0095:;
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0041;
L_00a3:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
    { uint16_t _ea = (uint16_t)(0x10EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0726U); /* vrtx_restart_task */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xF487U, 0x0000U); /* sub_F487_0000 */
    cmn_far_call(cpu, 0xF487U, 0x005FU); /* sub_F487_005F */
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    { uint16_t _ea = (uint16_t)(0xF6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    goto L_0027;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->cx = (uint16_t)(cmn_sub16(cpu, cpu->cx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x68FCU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x281AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x281AU)), CMN_CH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_CH(cpu))));
    cpu->bp = (uint16_t)(cmn_sub16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0x2CU))));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    return cpu->ax;
}

/**
 * @brief task10_comm_router_a @ ECD2:0000 (phys 0xECD20, 285 B, 95 insns)
 * @calls vrtx_qwait(EFEB:07A1), int_disable(F7DE:002B), int_enable(F7DE:0035), sub_EEB5_022E(EEB5:022E), sub_ECD2_011D(ECD2:011D), vrtx_delay_ms(EFEB:069E), vrtx_lock(EFEB:07BD), outb(F7DE:0015), ... (+6 more)
 */
uint16_t task10_comm_router_a(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x160U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x164U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x168U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0027:;
    { uint16_t _ea = (uint16_t)(0x16CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x160U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0041:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x170U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00a3;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x022EU); /* sub_EEB5_022E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x022EU); /* sub_EEB5_022E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0095;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_0095;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0095;
    cmn_far_call(cpu, 0xECD2U, 0x011DU); /* sub_ECD2_011D */
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_0095:;
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0041;
L_00a3:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(0x174U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00cb;
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    goto L_00d2;
L_00cb:;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
L_00d2:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x178U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
    { uint16_t _ea = (uint16_t)(0x17CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0726U); /* vrtx_restart_task */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xF576U, 0x0000U); /* sub_F576_0000 */
    cmn_far_call(cpu, 0xF576U, 0x0046U); /* sub_F576_0046 */
    cmn_far_call(cpu, 0xF523U, 0x00B9U); /* sub_F523_00B9 */
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    { uint16_t _ea = (uint16_t)(0x160U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    goto L_0027;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_ECD2_011D @ ECD2:011D (phys 0xECE3D, 115 B, 47 insns)
 * @calls ipc_send_msg(F2EB:029D)
 */
uint16_t sub_ECD2_011D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    { uint16_t _ea = (uint16_t)(0x180U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x184U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0xFFFFU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->dx, (uint8_t)((uint8_t)0x2AU));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->si))));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->si = (uint16_t)(cmn_sbb16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->si - 0x25D6U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_misc_op(cpu, "das");
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->si));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sub8(cpu, CMN_BL(cpu), CMN_DL(cpu))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    { uint16_t _tmp = cpu->bx; cpu->bx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_xor8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_ECEB_0000 @ ECEB:0000 (phys 0xECEB0, 112 B, 38 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_ac72_0246(AC72:0246), sub_F5F3_0C6E(F5F3:0C6E)
 */
uint16_t sub_ECEB_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAC72U, 0x0246U); /* b1_ac72_0246 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0032;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x37CU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0032;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0045;
L_0032:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0052;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x37CU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0052;
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
L_0045:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF5F3U, 0x0C6EU); /* sub_F5F3_0C6E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0052:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_ECF2_0000 @ ECF2:0000 (phys 0xECF20, 41 B, 16 insns)
 * @calls vrtx_lock(EFEB:07BD), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_ECF2_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0017;
    { uint16_t _ea = (uint16_t)(0x14EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_001c;
L_0017:;
    { uint16_t _ea = (uint16_t)(0x152U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_001c:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_ECF2_0029 @ ECF2:0029 (phys 0xECF49, 70 B, 23 insns)
 * @calls vrtx_lock(EFEB:07BD), vrtx_unlock(EFEB:07C3), vrtx_sleep_80ms(EFEB:060D)
 */
uint16_t sub_ECF2_0029(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_004e;
    { uint16_t _ea = (uint16_t)(0x14EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    { uint16_t _ea = (uint16_t)(0x156U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0061;
L_004e:;
    { uint16_t _ea = (uint16_t)(0x152U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    { uint16_t _ea = (uint16_t)(0x15AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0061:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_006b;
    cmn_far_call(cpu, 0xEFEBU, 0x060DU); /* vrtx_sleep_80ms */
L_006b:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_ECF2_006F @ ECF2:006F (phys 0xECF8F, 63 B, 27 insns)
 * @calls sub_EC72_02B9(EC72:02B9), sub_EC72_0100(EC72:0100), sub_EC72_03E8(EC72:03E8)
 */
uint16_t sub_ECF2_006F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x017AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x02B9U); /* sub_EC72_02B9 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x0100U); /* sub_EC72_0100 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEC72U, 0x03E8U); /* sub_EC72_03E8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_ECF2_00AE @ ECF2:00AE (phys 0xECFCE, 97 B, 35 insns)
 */
uint16_t sub_ECF2_00AE(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x162U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_00d1;
    { uint16_t _ea = (uint16_t)(0x15AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_00ca:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_0106;
L_00d1:;
    { uint16_t _ea = (uint16_t)(0x166U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_00e9;
    { uint16_t _ea = (uint16_t)(0x156U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_00ca;
L_00e9:;
    { uint16_t _ea = (uint16_t)(0x16AU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0101;
    { uint16_t _ea = (uint16_t)(0x16EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_00ca;
L_0101:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0106:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_ECF2_010F @ ECF2:010F (phys 0xED02F, 4096 B, 52 insns)
 */
uint16_t sub_ECF2_010F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x162U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0139;
    { uint16_t _ea = (uint16_t)(0x172U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0400U);
    if (!CMN_ZF(cpu)) goto L_0148;
L_0134:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_014a;
L_0139:;
    { uint16_t _ea = (uint16_t)(0x176U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0400U);
    if (CMN_ZF(cpu)) goto L_0134;
L_0148:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_014a:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_CH(cpu))));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_HI(cpu->ax, (uint8_t)((uint8_t)0x2AU));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_or8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_LO(cpu->dx, (uint8_t)((uint8_t)0x2AU));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_wr8(cpu->es, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->es, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_wr8(cpu->es, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->es, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x3C2EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x3C2EU)), CMN_AH(cpu))));
    cpu->sp = (uint16_t)(cmn_inc16(cpu, cpu->sp));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->sp = (uint16_t)(cmn_dec16(cpu, cpu->sp));
    cmn_misc_op(cpu, "lock and byte ptr ds:[bx + si], al");
    return cpu->ax;
}

