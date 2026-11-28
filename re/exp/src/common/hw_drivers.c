/**
 * @file hw_drivers.c
 * @brief Tektronix 11801 Executive Processor — Common Hardware Peripheral Drivers
 *        and Interrupt Service Routine Handlers.
 *
 * Covers:
 *   - GPIB IEEE-488 Controller (TI TMS9914A @ 0x4100..0x410E) — F523, F576
 *   - RS-232 Serial DUART (Signetics SCN2681 @ 0x4200..0x421E) — F069:00C9, F4AC, F706
 *   - Front-Panel Rotary Encoders (0x202C/0x202E) — F736
 *   - Centronics Hardcopy Parallel Port (0x6200..0x6206) — F5CD
 *   - Waveform Capture/Acquisition (WCA @ 0x1800..0x1980) — F1D1
 *   - Display Subsystem & IPC Bus (0x0A00..0x0A22) — F5F3, F78E, F2EB
 *   - Auxiliary Hardware Status Interrupt (0x3720) — F74C
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

extern void     vrtx_qsignal(uint16_t qid);                 /* EFEB:0704 */
extern void     vrtx_ui_enter_from_isr(void);               /* F069:0368 */
extern void     pic_master_mask_irq(uint16_t mask, uint16_t enable); /* F7D0:0000 */
extern void     bank1_event_post(uint16_t grp, uint16_t id, uint16_t sub, uint16_t *val); /* AAE8:0040 */

/* ============================================================================
 * 1. Front-Panel Dual Rotary Encoder ISR (INT 0x38 / Slave2 IR0 -> F736:0000)
 * ============================================================================ */
static uint16_t g_knob_prev[2];
static int16_t  g_knob_delta[2];
static uint16_t g_knob_queue_id;

/**
 * @brief F736:0000 — Read 6-bit Gray/binary shaft encoders at 0x202C & 0x202E,
 *        compute signed wrap-around delta in [-32, +31], and signal UI task.
 */
void front_panel_knob_isr(void)
{
    uint16_t cur0 = (uint16_t)(inb(IO_FP_ENC_LO) & 0x3FU);
    uint16_t cur1 = (uint16_t)(inb(IO_FP_ENC_HI) & 0x3FU);
    int moved = 0;

    if (cur0 != g_knob_prev[0]) {
        int16_t d = (int16_t)(cur0 - g_knob_prev[0]);
        if (d > 32)       d -= 64;
        else if (d < -32) d += 64;
        g_knob_delta[0] += d;
        g_knob_prev[0] = cur0;
        moved = 1;
    }

    if (cur1 != g_knob_prev[1]) {
        int16_t d = (int16_t)(cur1 - g_knob_prev[1]);
        if (d > 32)       d -= 64;
        else if (d < -32) d += 64;
        g_knob_delta[1] += d;
        g_knob_prev[1] = cur1;
        moved = 1;
    }

    if (moved) {
        vrtx_qsignal(g_knob_queue_id);
    }

    /* Rearm PIT Ch1 debounce/poll timer and send Specific EOI to Slave2 + Master */
    outb(IO_PIT_CH1, 0x00);
    outb(IO_PIT_CH1, 0x10);
    outb(IO_PIC_SLAVE2_CMD, PIC_EOI_SPECIFIC_BASE | 0);
    outb(IO_PIC_MASTER_CMD, PIC_EOI_SPECIFIC_BASE | 3);
}

/* ============================================================================
 * 2. Centronics Parallel Hardcopy TX ISR (INT 0x26 / Master IR6 -> F5CD:0039)
 * ============================================================================ */
static uint8_t  *g_centronics_ptr;
static uint8_t  *g_centronics_end;
static uint16_t  g_centronics_busy;

/**
 * @brief F5CD:0039 — Stream next hardcopy byte to Centronics port 0x6200.
 */
void centronics_tx_isr(void)
{
    if (g_centronics_ptr < g_centronics_end) {
        uint8_t ch = *g_centronics_ptr++;
        outb(IO_CENTRONICS_DATA, ch);
    } else {
        /* Buffer drained: mask Master PIC IR6 (0x40) and mark idle */
        pic_master_mask_irq(0x40, 0);
        g_centronics_busy = 0;
    }
    outb(IO_PIC_MASTER_CMD, PIC_EOI_SPECIFIC_BASE | 6);
}

/* ============================================================================
 * 3. GPIB IEEE-488 Controller ISR (INT 0x3A / Slave2 IR2 -> F523:0157)
 *    TI TMS9914A mapped at even I/O ports 0x4100..0x410E.
 * ============================================================================ */
extern int  gpib_handle_rx_byte(int eoi_flag);  /* F523:025A */
extern void gpib_handle_tx_or_cmd(int flag);    /* F523:03C6 */

static uint16_t g_gpib_isr1_mask;
static uint16_t g_gpib_rx_qid;

/**
 * @brief F523:0157 — TMS9914A GPIB Interrupt Handler.
 * @return 1 for fast iret, 0 if VRTX UI_ENTER was invoked (caller uses UI_EXIT).
 */
int gpib_9914_isr(void)
{
    int fast_ret = 1;
    uint8_t isr0 = (uint8_t)inb(IO_GPIB_ISR0);
    uint8_t isr1 = (isr0 & 0x40U) ? (uint8_t)inb(IO_GPIB_ISR1) : 0;

    /* Bit 5 (0x20) = BI (Byte In); Bit 3 (0x08) = END (EOI asserted) */
    if ((isr0 & 0x20U) != 0) {
        if (gpib_handle_rx_byte((isr0 & 0x08U) != 0) != 0) {
            vrtx_ui_enter_from_isr();
            fast_ret = 0;
            vrtx_qsignal(g_gpib_rx_qid);
        }
    }

    /* ISR1 masked status events (e.g. GET, APT, UNC, ERR, DCAS, MA) */
    if ((isr1 & g_gpib_isr1_mask & 0x04U) != 0) {
        gpib_handle_tx_or_cmd((isr1 & 0x08U) != 0);
    }

    return fast_ret;
}

/* ============================================================================
 * 4. Inter-Processor Communication (IPC) ISR (INT 0x24 / Master IR4 -> F5F3:0C1B)
 * ============================================================================ */
static uint16_t g_ipc_irq_pending;
static uint16_t g_ipc_task_qid;

/**
 * @brief F5F3:0C1B — Mask Master IR4, acknowledge PIC, and wake IPC Task T02.
 */
void ipc_master_isr(void)
{
    g_ipc_irq_pending = 0;
    uint8_t imr = (uint8_t)inb(IO_PIC_MASTER_DATA);
    outb(IO_PIC_MASTER_DATA, (uint8_t)(imr | 0x10U)); /* Mask IR4 until T02 services */
    outb(IO_PIC_MASTER_CMD, PIC_EOI_SPECIFIC_BASE | 4);
    vrtx_qsignal(g_ipc_task_qid);
}

/* ============================================================================
 * 5. Auxiliary Hardware Status ISR (INT 0x3E / Slave2 IR6 -> F74C:00AD)
 * ============================================================================ */
/**
 * @brief F74C:00AD — Decode latched hardware status bits at port 0x3720 and
 *        post events to Bank 1 Executive event manager (AAE8:0040).
 */
void aux_status_isr(void)
{
    uint16_t one = 1;
    uint8_t st = (uint8_t)inb(IO_AUX_IRQ_STAT);

    if (st & 0x08U) {
        bank1_event_post(0x17, 3, 0x28, &one);
        bank1_event_post(0x17, 3, 0x24, &one);
        bank1_event_post(0x17, 3, 0x2C, &one);
        if (st & 0x10U) {
            bank1_event_post(0x17, 3, 0x27, &one);
            if (st & 0x20U) {
                bank1_event_post(0x17, 3, 0x26, &one);
                if (st & 0x40U) {
                    bank1_event_post(0x17, 3, 0x2A, &one);
                    bank1_event_post(0x17, 3, 0x2B, &one);
                    bank1_event_post(0x17, 3, 0x29, &one);
                    bank1_event_post(0x17, 3, 0x25, &one);
                }
            }
        }
    }

    outb(IO_PIC_SLAVE2_CMD, PIC_EOI_SPECIFIC_BASE | 6);
    outb(IO_PIC_MASTER_CMD, PIC_EOI_SPECIFIC_BASE | 3);
}

/* ============================================================================
 * 6. WCA Acquisition Periodic Tick Hook (called from 50 Hz INT 0x22 -> F1D1:07E2)
 *    And WCA Interrupt Handlers (F1D1:00F8, F1D1:0674, F1D1:06D8)
 * ============================================================================ */
extern void wca_start_next_transfer(void); /* F1D1:052C */

/**
 * @brief F1D1:07E2 — Called every 20 ms from INT 0x22 to decrement active WCA
 *        acquisition dwell/timeout counters and trigger the next WCA pipeline
 *        cycle (F1D1:052C) when countdown reaches zero.
 */
void wca_tick_50hz(int16_t *active_timer, int16_t *global_countdown, int16_t busy_flag)
{
    if (*active_timer > 0) {
        (*active_timer)--;
        if (*global_countdown > 0) {
            (*global_countdown)--;
        }
    }
    if (*active_timer == 0 && busy_flag == 0) {
        wca_start_next_transfer();
    }
}


/* ============================================================================
 * Complete Instruction-Lifted Common ROM Functions (114 functions)
 * Reconstructed directly from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief sub_F1D1_0000 @ F1D1:0000 (phys 0xF1D10, 35 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F1D1_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x109EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x109AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0023 @ F1D1:0023 (phys 0xF1D33, 35 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F1D1_0023(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x109EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10A2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0046 @ F1D1:0046 (phys 0xF1D56, 38 B, 16 insns)
 * @calls int_disable(F7DE:002B), int_enable(F7DE:0035)
 */
uint16_t sub_F1D1_0046(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x10A6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
L_005c:;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (CMN_ZF(cpu)) goto L_005c;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_006C @ F1D1:006C (phys 0xF1D7C, 31 B, 14 insns)
 * @calls int_disable(F7DE:002B), int_enable(F7DE:0035)
 */
uint16_t sub_F1D1_006C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x10A6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0082;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_0082:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_008B @ F1D1:008B (phys 0xF1D9B, 82 B, 36 insns)
 * @calls outw(F7DE:0000)
 */
uint16_t sub_F1D1_008B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x10AEU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cpu->ax = (uint16_t)(cpu->di);
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_00af:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_00af;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->dx = (uint16_t)(cmn_adc16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cpu->cx = (uint16_t)((uint16_t)0x000AU);
L_00be:;
    cpu->dx = (uint16_t)(cmn_shr16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rcr16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_00be;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x181CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_00DD @ F1D1:00DD (phys 0xF1DED, 27 B, 13 insns)
 * @calls sub_F1D1_008B(F1D1:008B)
 */
uint16_t sub_F1D1_00DD(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF1D1U, 0x008BU); /* sub_F1D1_008B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief wca_irq0_handler @ F1D1:00F8 (phys 0xF1E08, 1076 B, 348 insns)
 * @calls sub_F1C8_0000(F1C8:0000), sub_F069_0368(F069:0368), ipc_send_msg(F2EB:029D), fatal_panic_vector(FFFF:0005), b1_9e98_0a12(9E98:0A12), vrtx_qsignal(EFEB:0704), sub_F1C8_0060(F1C8:0060), sub_F1D1_052C(F1D1:052C)
 */
uint16_t wca_irq0_handler(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0112;
    goto L_028f;
L_0112:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x11BU)))); return cpu->ax;
    cmn_misc_op(cpu, "daa");
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx - 0x70FEU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx - 0x70FEU)), cpu->cx)));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U)))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, (uint16_t)0x8602U));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x3EC5U)))));
    cmn_str_op(cpu, "stosb byte ptr es:[di], al");
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_adc8(cpu, CMN_BH(cpu), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0003U));
    { uint16_t _ea = (uint16_t)(0x10C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    { uint16_t _ea = (uint16_t)(0x10C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    { uint16_t _ea = (uint16_t)(0x10BEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    { uint16_t _ea = (uint16_t)(0x10BAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    { uint16_t _ea = (uint16_t)(0x10B6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1C8U, 0x0000U); /* sub_F1C8_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
L_0162:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0526;
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0181;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0006U));
    goto L_0162;
L_0181:;
    cpu->si = (uint16_t)((uint16_t)0x0001U);
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00BU);
    if (CMN_ZF(cpu)) goto L_01ca;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_01ca;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_01ca:;
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00AU);
    if (CMN_ZF(cpu)) goto L_01dd;
    goto L_0292;
L_01dd:;
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_01f5;
    goto L_0292;
L_01f5:;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (CMN_ZF(cpu)) goto L_0200;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0200:;
    { uint16_t _ea = (uint16_t)(0x10D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9E98U, 0x0A12U); /* b1_9e98_0a12 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    goto L_0292;
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00BU);
    if (CMN_ZF(cpu)) goto L_0266;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_026b;
L_0266:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_026b:;
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00AU);
    if (!CMN_ZF(cpu)) goto L_0292;
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_0292;
    { uint16_t _ea = (uint16_t)(0x10D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_028f:;
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_0292:;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_02e2;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0005U));
    { uint16_t _ea = (uint16_t)(0x10DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
L_02d4:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1C8U, 0x0000U); /* sub_F1C8_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
L_02dd:;
    cpu->ax = (uint16_t)(cpu->si);
    goto L_0526;
L_02e2:;
    { uint16_t _ea = (uint16_t)(0x10DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0312;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (CMN_ZF(cpu)) goto L_0300;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
L_0300:;
    { uint16_t _ea = (uint16_t)(0x10A2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0305:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0524;
L_0312:;
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_037e;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_037e;
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00AU);
    if (CMN_ZF(cpu)) goto L_037e;
    { uint16_t _ea = (uint16_t)(0x10A6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_037e;
    goto L_0516;
L_037e:;
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_038b;
    goto L_0497;
L_038b:;
    { uint16_t _ea = (uint16_t)(0x10F6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0398;
    goto L_0497;
L_0398:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x10D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03a7;
    goto L_047d;
L_03a7:;
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_040a;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ds));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xF004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0012U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1C8U, 0x0060U); /* sub_F1C8_0060 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x10D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_0449;
L_040a:;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0007U));
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0006U)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0044U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0449;
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0xF00AU);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_0449:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000EU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0453;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0459;
L_0453:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x000EU));
L_0459:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    goto L_02d4;
L_047d:;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (CMN_ZF(cpu)) goto L_048f;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
L_048f:;
    { uint16_t _ea = (uint16_t)(0x109AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0305;
L_0497:;
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_04c0;
    goto L_02dd;
L_04c0:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_04cf;
    goto L_02dd;
L_04cf:;
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0509;
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00AU);
    if (!CMN_ZF(cpu)) goto L_0509;
    goto L_02dd;
L_0509:;
    { uint16_t _ea = (uint16_t)(0x10A6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0516;
    goto L_02dd;
L_0516:;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (CMN_ZF(cpu)) goto L_051f;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
L_051f:;
    cmn_far_call(cpu, 0xF1D1U, 0x052CU); /* sub_F1D1_052C */
L_0524:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0526:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_052C @ F1D1:052C (phys 0xF223C, 328 B, 112 insns)
 * @calls sub_F1C8_0000(F1C8:0000), b1_9e98_0a12(9E98:0A12), sub_F1D1_0B64(F1D1:0B64)
 */
uint16_t sub_F1D1_052C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0588;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00AU);
    if (!CMN_ZF(cpu)) goto L_0578;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_057a;
L_0578:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_057a:;
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0588;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->si));
L_0588:;
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1102U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x10FEU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1100U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x10BEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x10U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10B6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10BAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0xCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    { uint16_t _ea = (uint16_t)(0x10C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x10C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1C8U, 0x0000U); /* sub_F1C8_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0646;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9E98U, 0x0A12U); /* b1_9e98_0a12 */
    goto L_065b;
L_0646:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1D1U, 0x0B64U); /* sub_F1D1_0B64 */
L_065b:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_066e;
    { uint16_t _ea = (uint16_t)(0x10D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_066e:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief wca_irq2_handler @ F1D1:0674 (phys 0xF2384, 100 B, 39 insns)
 * @calls sub_F1C8_0000(F1C8:0000)
 */
uint16_t wca_irq2_handler(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_06ad;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0005U));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0690:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1C8U, 0x0000U); /* sub_F1C8_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    goto L_06d4;
L_06ad:;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if (!CMN_ZF(cpu)) goto L_06cb;
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    { uint16_t _ea = (uint16_t)(0x1104U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0690;
L_06cb:;
    { uint16_t _ea = (uint16_t)(0x10DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_06d4:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief wca_irq1_handler @ F1D1:06D8 (phys 0xF23E8, 266 B, 111 insns)
 * @calls ipc_send_msg(F2EB:029D), fatal_panic_vector(FFFF:0005), b1_b9ec_0000(B9EC:0000), b1_b9ec_0056(B9EC:0056), b1_b760_0000(B760:0000), b1_ceb7_0055(CEB7:0055)
 */
uint16_t wca_irq1_handler(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0712;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0015U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_070c;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x702U)))); return cpu->ax;
    cpu->sp = (uint16_t)(cpu->sp + 0x0C07U); return cpu->ax;
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), (uint8_t)0x98U)));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_str_op(cpu, "lodsw ax, word ptr [si]");
    cpu->es = (uint16_t)(cmn_pop(cpu));
L_070c:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
L_0712:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0741;
    goto L_07de;
L_0741:;
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0779;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0015U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0779;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x763U)))); return cpu->ax;
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    if (!CMN_SF(cpu)) goto L_076e;
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "xlatb");
L_076e:;
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "xlatb");
    cpu->es = (uint16_t)(cmn_pop(cpu));
    if (!CMN_SF(cpu)) goto L_0780;
L_0779:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
    goto L_07de;
L_0780:;
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB9ECU, 0x0000U); /* b1_b9ec_0000 */
L_0793:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_07de;
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB9ECU, 0x0056U); /* b1_b9ec_0056 */
    goto L_0793;
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_far_call(cpu, 0xB760U, 0x0000U); /* b1_b760_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_07de;
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCEB7U, 0x0055U); /* b1_ceb7_0055 */
    goto L_0793;
    { uint16_t _ea = (uint16_t)(0x1108U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_07de:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief wca_tick_50hz @ F1D1:07E2 (phys 0xF24F2, 182 B, 62 insns)
 * @calls sub_F1D1_052C(F1D1:052C)
 */
uint16_t cmn_f1d1_07e2_wca_tick_50hz(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_07f9;
    goto L_0892;
L_07f9:;
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_083a;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x110CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_083a;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_083a:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0892;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0892;
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0883;
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xF00AU);
    if (CMN_ZF(cpu)) goto L_0892;
L_0883:;
    { uint16_t _ea = (uint16_t)(0x10A6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0892;
    cmn_far_call(cpu, 0xF1D1U, 0x052CU); /* sub_F1D1_052C */
L_0892:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0898 @ F1D1:0898 (phys 0xF25A8, 259 B, 87 insns)
 * @calls memcpy_words(F7DE:0053)
 */
uint16_t sub_F1D1_0898(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    { uint16_t _ea = (uint16_t)(0x10D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_08f1;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0007U));
    { uint16_t _ea = (uint16_t)(0x10F6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x1110U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xF004U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0xF00BU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0xF004U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0025U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
    goto L_093b;
L_08f1:;
    { uint16_t _ea = (uint16_t)(0x1110U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_092c;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if (CMN_ZF(cpu)) goto L_091a;
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0088U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_091f;
L_091a:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0921;
L_091f:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0921:;
    { uint16_t _ea = (uint16_t)(0x1110U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0930;
L_092c:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0995;
L_0930:;
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)))));
L_093b:;
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si + 0x2U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)), cpu->ax)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_0995:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_099B @ F1D1:099B (phys 0xF26AB, 256 B, 88 insns)
 * @calls int_disable(F7DE:002B), sub_F1D1_0898(F1D1:0898), int_restore(F7DE:002F), vrtx_qwait(EFEB:07A1), memcpy_words(F7DE:0053), sub_F1C8_0000(F1C8:0000)
 */
uint16_t sub_F1D1_099B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_09bf;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0a09;
L_09bf:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0xF00CU);
    if (!CMN_ZF(cpu)) goto L_09e9;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF1D1U, 0x0898U); /* sub_F1D1_0898 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_09e9;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0a95;
L_09e9:;
    { uint16_t _ea = (uint16_t)(0x10F6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x109AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    goto L_0a1a;
L_0a09:;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
L_0a1a:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x000EU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0a5d;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0a63;
L_0a5d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x000EU));
L_0a63:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1C8U, 0x0000U); /* sub_F1C8_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
L_0a95:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0A9B @ F1D1:0A9B (phys 0xF27AB, 201 B, 70 insns)
 * @calls int_disable(F7DE:002B), int_restore(F7DE:002F), vrtx_qwait(EFEB:07A1), sub_F1C8_0060(F1C8:0060), sub_F1C8_0000(F1C8:0000)
 */
uint16_t sub_F1D1_0A9B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0ad1;
    { uint16_t _ea = (uint16_t)(0x10DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x10A2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    goto L_0ae2;
L_0ad1:;
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
L_0ae2:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF1C8U, 0x0060U); /* sub_F1C8_0060 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0008U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0b1e;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    goto L_0b2f;
L_0b1e:;
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0008U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
L_0b2f:;
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0800U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF1C8U, 0x0000U); /* sub_F1C8_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0B64 @ F1D1:0B64 (phys 0xF2874, 72 B, 31 insns)
 */
uint16_t sub_F1D1_0B64(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x110CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1114U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0b8c;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->si));
    { uint16_t _ea = (uint16_t)(0x110CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->si)));
    goto L_0b93;
L_0b8c:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0b93:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cpu->cx);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->dx));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0BAC @ F1D1:0BAC (phys 0xF28BC, 252 B, 83 insns)
 * @calls int_disable(F7DE:002B), int_restore(F7DE:002F)
 */
uint16_t sub_F1D1_0BAC(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0bbc:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0bee;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!CMN_ZF(cpu)) goto L_0beb;
    { uint16_t _ea = (uint16_t)(0x1118U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->si));
    goto L_0c97;
L_0beb:;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0bbc;
L_0bee:;
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10EEU)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x111CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0c44:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0c82;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1102U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10FEU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1100U)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0xCU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1128U)));
    { uint16_t _ea = (uint16_t)(0x111CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0c44;
L_0c82:;
    { uint16_t _ea = (uint16_t)(0x111CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    { uint16_t _ea = (uint16_t)(0x1114U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1152U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0c97:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0CA8 @ F1D1:0CA8 (phys 0xF29B8, 373 B, 124 insns)
 * @calls int_disable(F7DE:002B), int_restore(F7DE:002F)
 */
uint16_t sub_F1D1_0CA8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0cba:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0cc6;
    goto L_0d8d;
L_0cc6:;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (CMN_ZF(cpu)) goto L_0cde;
    goto L_0d89;
L_0cde:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    if (CMN_ZF(cpu)) goto L_0d58;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax)));
    cpu->di = (uint16_t)(cpu->si);
L_0d22:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->di, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0d79;
    cpu->ax = (uint16_t)(cpu->di);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->di);
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    goto L_0d22;
L_0d58:;
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    { uint16_t _ea = (uint16_t)(0x110CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0d79;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0000U));
L_0d79:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)))));
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0000U));
L_0d89:;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0cba;
L_0d8d:;
    { uint16_t _ea = (uint16_t)(0x10D2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    if (!CMN_ZF(cpu)) goto L_0d9d;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0xFFFFU));
L_0d9d:;
    { uint16_t _ea = (uint16_t)(0x111CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0da8:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0def;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1102U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x10FEU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1100U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1128U)));
    { uint16_t _ea = (uint16_t)(0x111CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax)));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0da8;
L_0def:;
    { uint16_t _ea = (uint16_t)(0x111CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1152U)));
    { uint16_t _ea = (uint16_t)(0x1114U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->cx);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0E1D @ F1D1:0E1D (phys 0xF2B2D, 16 B, 10 insns)
 */
uint16_t sub_F1D1_0E1D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1120U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0E2D @ F1D1:0E2D (phys 0xF2B3D, 19 B, 11 insns)
 */
uint16_t sub_F1D1_0E2D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1124U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0E40 @ F1D1:0E40 (phys 0xF2B50, 19 B, 11 insns)
 */
uint16_t sub_F1D1_0E40(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1D1_0E53 @ F1D1:0E53 (phys 0xF2B63, 19 B, 11 insns)
 */
uint16_t sub_F1D1_0E53(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief wca_driver_init @ F1D1:0E66 (phys 0xF2B76, 826 B, 286 insns)
 * @calls sub_F7DA_0000(F7DA:0000), sub_F1D1_00DD(F1D1:00DD), inw(F7DE:000C), outw(F7DE:0000), inb(F7DE:0021), outb(F7DE:0015)
 */
uint16_t wca_driver_init(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x10AAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x10DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10F6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1108U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10A6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1118U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
L_0ecd:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0efe;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10E6U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10E8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10EAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10ECU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_0ecd;
L_0efe:;
    { uint16_t _ea = (uint16_t)(0x110CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x111CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    { uint16_t _ea = (uint16_t)(0x1114U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0x1152U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x1124U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x1120U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x001AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
L_0f62:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0f6b;
    goto L_0ff0;
L_0f6b:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), cpu->ax)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1102U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0x10FEU))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1100U)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si + 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10F4U)));
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0x10F2U))));
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xF006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_0f62;
L_0ff0:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    { uint16_t _ea = (uint16_t)(0x10CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF7DAU, 0x0000U); /* sub_F7DA_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1104U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0600U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF7DAU, 0x0000U); /* sub_F7DA_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x10B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF7DAU, 0x0000U); /* sub_F7DA_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x10FAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cmn_far_call(cpu, 0xF1D1U, 0x00DDU); /* sub_F1D1_00DD */
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x000CU); /* inw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0x007FU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x1860U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x00F8U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_CL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), cpu->dx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_sbb8(cpu, CMN_DL(cpu), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "into");
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cpu->cx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_sbb8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x5001U)))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_sbb8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), cpu->dx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_sbb8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), cpu->dx)));
    { uint16_t _ea = (uint16_t)(cpu->bx + cpu->si); cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), cpu->dx)));
    cmn_misc_op(cpu, "salc");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_rol8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (uint8_t)(CMN_CL(cpu)))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_sbb8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x5001U)))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x5001U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x5001U)))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BL(cpu), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    cmn_tail_jump(cpu, 0x041AU, 0x5000U); return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), cpu->dx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), cpu->dx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_rol8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (uint8_t)((uint8_t)0x50U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_push(cpu, cpu->bp); cpu->bp = cpu->sp; cpu->sp = (uint16_t)(cpu->sp - 0x5000U);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_sbb8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), cpu->dx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x01U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BL(cpu), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_IF);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    cmn_misc_op(cpu, "aam 0");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BH(cpu), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_inc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x600U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x600U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x600U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x600U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x600U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x600U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)0xFF00U, (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)0xFF00U), CMN_AL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F487_0000 @ F487:0000 (phys 0xF4870, 95 B, 34 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F487_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x21AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x21EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x226U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x222U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x22AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x01U);
    if (!CMN_ZF(cpu)) goto L_0046;
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0046:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F487_005F @ F487:005F (phys 0xF48CF, 37 B, 14 insns)
 * @calls int_disable(F7DE:002B), int_enable(F7DE:0035)
 */
uint16_t sub_F487_005F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x22EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x232U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F487_0084 @ F487:0084 (phys 0xF48F4, 307 B, 102 insns)
 * @calls sub_ECF2_0000(ECF2:0000), sub_F2EB_0000(F2EB:0000), b1_af43_13c3(AF43:13C3), vrtx_qsignal(EFEB:0704), sub_ECF2_0029(ECF2:0029), vrtx_qwait(EFEB:07A1), int_disable(F7DE:002B), sub_F7F2_0029(F7F2:0029), ... (+3 more)
 */
uint16_t sub_F487_0084(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
L_008c:;
    { uint16_t _ea = (uint16_t)(0x226U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x222U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0100;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xECF2U, 0x0000U); /* sub_ECF2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x236U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_00e3;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAF43U, 0x13C3U); /* b1_af43_13c3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x23AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_00e3:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xECF2U, 0x0029U); /* sub_ECF2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x23EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_008c;
L_0100:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x244U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x242U))));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x224U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x222U))));
    cmn_far_call(cpu, 0xF7F2U, 0x0029U); /* sub_F7F2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x21AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_01a9;
    { uint16_t _ea = (uint16_t)(0x226U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x222U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x03FFU));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x03FFU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0300U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01a9;
    { uint16_t _ea = (uint16_t)(0x21AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x22AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x01U);
    if (!CMN_ZF(cpu)) goto L_0199;
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x000CU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if (!CMN_ZF(cpu)) goto L_018e;
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x21EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_01a9;
L_018e:;
    { uint16_t _ea = (uint16_t)(0x21EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0011U));
    goto L_01a9;
L_0199:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_01a9:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F487_01B7 @ F487:01B7 (phys 0xF4A27, 54 B, 21 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F487_01B7(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x22EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01db;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_01db:;
    { uint16_t _ea = (uint16_t)(0x232U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F487_01ED @ F487:01ED (phys 0xF4A5D, 99 B, 32 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F487_01ED(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x232U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xA1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xA1AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x121AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x121AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x141AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x141AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xC1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xC1AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x61AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x61AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x81AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x81AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x61AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x61AU)), CMN_CH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x1AU))));
    cmn_str_op(cpu, "stosw word ptr es:[di], ax");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x161AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x161AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx - 0xE6U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx - 0xE6U)), CMN_CH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F4AC_0000 @ F4AC:0000 (phys 0xF4AC0, 9 B, 8 insns)
 */
uint16_t sub_F4AC_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F4AC_0009 @ F4AC:0009 (phys 0xF4AC9, 9 B, 8 insns)
 */
uint16_t sub_F4AC_0009(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F4AC_0012 @ F4AC:0012 (phys 0xF4AD2, 244 B, 96 insns)
 * @calls outb(F7DE:0015), inb(F7DE:0021)
 */
uint16_t sub_F4AC_0012(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x003AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x004AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00BBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00E7U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4208U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4208U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x420CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x420EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F4AC_0106 @ F4AC:0106 (phys 0xF4BC6, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F4AC_0106(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0021U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x174U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F4AC_0126 @ F4AC:0126 (phys 0xF4BE6, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F4AC_0126(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x178U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief duart_rs232_init @ F4AC:0146 (phys 0xF4C06, 74 B, 25 insns)
 * @calls sub_F7D0_0000(F7D0:0000), sub_F4AC_0012(F4AC:0012)
 */
uint16_t duart_rs232_init(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF4ACU, 0x0012U); /* sub_F4AC_0012 */
    { uint16_t _ea = (uint16_t)(0x17CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x180U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "scasw ax, word ptr es:[di]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xC1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xC1AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xE1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xE1AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx - 0xE6U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx - 0xE6U)), CMN_CH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F4C5_0000 @ F4C5:0000 (phys 0xF4C50, 150 B, 61 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F4C5_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x001AU);
    cpu->cx = (uint16_t)((uint16_t)0x0009U);
L_000f:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_000f;
    if (!CMN_ZF(cpu)) goto L_006a;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x12U)))); return cpu->ax;
    cmn_misc_op(cpu, "outsb dx, byte ptr [si]");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x2C00U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x2C00U)), CMN_DL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x2U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x2U)), cpu->bx)));
    CMN_SET_LO(cpu->ax, (uint8_t)((uint8_t)0x04U));
    cmn_misc_op(cpu, "pushaw");
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x25U)))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp)), CMN_AL(cpu))));
    cpu->sp = (uint16_t)(cmn_dec16(cpu, cpu->sp));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_DL(cpu))));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bp + cpu->si)), CMN_CH(cpu))));
    if (CMN_OF(cpu)) goto L_0040;
L_0040:;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x11U));
    goto L_0074;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x33U));
    goto L_0074;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x44U));
    goto L_0074;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x55U));
    goto L_0074;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x66U));
    goto L_0074;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x88U));
    goto L_0074;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x99U));
    goto L_0074;
L_006a:;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0xBBU));
    goto L_0074;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0xCCU));
L_0074:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F4C5_0096 @ F4C5:0096 (phys 0xF4CE6, 116 B, 46 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), inb(F7DE:0021), int_enable(F7DE:0035)
 */
uint16_t sub_F4C5_0096(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->si + 0x430U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x00F0U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->di));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (CMN_ZF(cpu)) goto L_00ff;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_00ff:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F4C5_010A @ F4C5:010A (phys 0xF4D5A, 122 B, 48 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), inb(F7DE:0021), int_enable(F7DE:0035)
 */
uint16_t sub_F4C5_010A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->si + 0x434U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x00E3U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->di));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x41CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F4C5_0184 @ F4C5:0184 (phys 0xF4DD4, 700 B, 246 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), inb(F7DE:0021), int_enable(F7DE:0035)
 */
uint16_t sub_F4C5_0184(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_019a;
    goto L_0411;
L_019a:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1A3U)))); return cpu->ax;
    (void)cmn_and16(cpu, cpu->ax, (uint16_t)0x6E01U);
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x3U)))));
    { uint16_t _ea = (uint16_t)(0x420U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x424U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x428U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x42CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x02U);
    if (CMN_ZF(cpu)) goto L_01d1;
    goto L_0263;
L_01d1:;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xFFEFU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xFF7FU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0263:;
    { uint16_t _ea = (uint16_t)(0x42CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_0411;
    { uint16_t _ea = (uint16_t)(0x42CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x02U);
    if (!CMN_ZF(cpu)) goto L_02b7;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xFFEFU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_02b7:;
    { uint16_t _ea = (uint16_t)(0x420U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_02f0;
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x000CU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if (!CMN_ZF(cpu)) goto L_02e7;
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_02f0;
L_02e7:;
    { uint16_t _ea = (uint16_t)(0x428U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0013U));
L_02f0:;
    { uint16_t _ea = (uint16_t)(0x42CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x02U);
    if (!CMN_ZF(cpu)) goto L_034d;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xFF7FU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_034d:;
    { uint16_t _ea = (uint16_t)(0x42CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
    goto L_0411;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x428U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0x0080U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x420U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03f9;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421EU);
    goto L_0400;
L_03f9:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x421CU);
L_0400:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x42CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x02U));
L_0411:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x41AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x41AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x61AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x61AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xA1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xA1AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xC1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xC1AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x71AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x71AU)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F509_0000 @ F509:0000 (phys 0xF5090, 57 B, 22 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F509_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x180U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x180U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x184U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4108U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F509_0039 @ F509:0039 (phys 0xF50C9, 242 B, 80 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F509_0039(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0060U);
    if (!CMN_ZF(cpu)) goto L_004e;
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    goto L_005c;
L_004e:;
    { uint16_t _ea = (uint16_t)(0x184U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0060U);
    if (!CMN_ZF(cpu)) goto L_0069;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_005c:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0069:;
    { uint16_t _ea = (uint16_t)(0x180U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4108U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_00b7;
    { uint16_t _ea = (uint16_t)(0x188U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x008AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x18CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0001U)));
    { uint16_t _ea = (uint16_t)(0x190U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0xFFFBU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0001U)));
    goto L_00f2;
L_00b7:;
    { uint16_t _ea = (uint16_t)(0x184U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_0118;
    { uint16_t _ea = (uint16_t)(0x188U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x18CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0xFFFEU)));
    { uint16_t _ea = (uint16_t)(0x190U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0004U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0xFFFEU)));
L_00f2:;
    { uint16_t _ea = (uint16_t)(0x18CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x190U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0118:;
    { uint16_t _ea = (uint16_t)(0x184U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F509_012B @ F509:012B (phys 0xF51BB, 117 B, 45 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F509_012B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_015e;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x194U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_016e;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    goto L_0161;
L_015e:;
    cpu->ax = (uint16_t)((uint16_t)0x0083U);
L_0161:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_016e:;
    { uint16_t _ea = (uint16_t)(0x198U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(0x3100U))));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x1BU)), CMN_DL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F523_0000 @ F523:0000 (phys 0xF5230, 185 B, 71 insns)
 * @calls outb(F7DE:0015)
 */
uint16_t sub_F523_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x4C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_001f;
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_001f:;
    { uint16_t _ea = (uint16_t)(0x4CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_002e;
    cpu->ax = (uint16_t)((uint16_t)0x0024U);
    goto L_0031;
L_002e:;
    cpu->ax = (uint16_t)((uint16_t)0x0034U);
L_0031:;
    { uint16_t _ea = (uint16_t)(0x4CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    { uint16_t _ea = (uint16_t)(0x4D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0097U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x4C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_00b5;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_00b5:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F523_00B9 @ F523:00B9 (phys 0xF52E9, 57 B, 26 insns)
 * @calls outb(F7DE:0015)
 */
uint16_t sub_F523_00B9(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F523_00F2 @ F523:00F2 (phys 0xF5322, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F523_00F2(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x4D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F523_0112 @ F523:0112 (phys 0xF5342, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F523_0112(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x4DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9914_init @ F523:0132 (phys 0xF5362, 37 B, 14 insns)
 * @calls sub_F78E_0000(F78E:0000), sub_F523_0000(F523:0000)
 */
uint16_t gpib_9914_init(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF78EU, 0x0000U); /* sub_F78E_0000 */
    cmn_far_call(cpu, 0xF523U, 0x0000U); /* sub_F523_0000 */
    { uint16_t _ea = (uint16_t)(0x4DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x4E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9914_isr @ F523:0157 (phys 0xF5387, 259 B, 90 insns)
 * @calls inb(F7DE:0021), sub_F523_025A(F523:025A), sub_F069_0368(F069:0368), vrtx_qsignal(EFEB:0704), sub_F523_03C6(F523:03C6), sub_F523_0352(F523:0352), sub_F523_049B(F523:049B), sub_E50D_0000(E50D:0000)
 */
uint16_t cmn_f523_0157_gpib_9914_isr(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)((uint16_t)0x0001U);
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x40U);
    if (CMN_ZF(cpu)) goto L_0186;
    cpu->ax = (uint16_t)((uint16_t)0x4102U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(CMN_AL(cpu)));
    goto L_018a;
L_0186:;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0x00U));
L_018a:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x20U);
    if (CMN_ZF(cpu)) goto L_01c0;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x08U);
    if (CMN_ZF(cpu)) goto L_019b;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_019d;
L_019b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_019d:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF523U, 0x025AU); /* sub_F523_025A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_01c0;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    { uint16_t _ea = (uint16_t)(0x4D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_01c0:;
    { uint16_t _ea = (uint16_t)(0x4D2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_and16(cpu, cpu->di, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx))));
    (void)cmn_and16(cpu, cpu->di, (uint16_t)0x0004U);
    if (CMN_ZF(cpu)) goto L_01ea;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)0x08U);
    if (CMN_ZF(cpu)) goto L_01df;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_01e1;
L_01df:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_01e1:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF523U, 0x03C6U); /* sub_F523_03C6 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_01ea:;
    { uint16_t _ea = (uint16_t)(0x4CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01ff;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x10U);
    if (CMN_ZF(cpu)) goto L_01ff;
    cmn_far_call(cpu, 0xF523U, 0x0352U); /* sub_F523_0352 */
L_01ff:;
    { uint16_t _ea = (uint16_t)(0x4DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_0227;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)0x01U);
    if (CMN_ZF(cpu)) goto L_021c;
    { uint16_t _ea = (uint16_t)(0x4E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_0227;
L_021c:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x01U);
    if (CMN_ZF(cpu)) goto L_0227;
    cmn_far_call(cpu, 0xF523U, 0x049BU); /* sub_F523_049B */
L_0227:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x04U);
    if (CMN_ZF(cpu)) goto L_0232;
    cmn_far_call(cpu, 0xE50DU, 0x0000U); /* sub_E50D_0000 */
L_0232:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)0x08U);
    if (CMN_ZF(cpu)) goto L_0252;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (CMN_ZF(cpu)) goto L_0243;
    cmn_far_call(cpu, 0xF069U, 0x0368U); /* sub_F069_0368 */
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0243:;
    { uint16_t _ea = (uint16_t)(0x4DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0252:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F523_025A @ F523:025A (phys 0xF548A, 248 B, 84 insns)
 * @calls sub_E769_0000(E769:0000), inb(F7DE:0021), sub_F7F2_0000(F7F2:0000), outb(F7DE:0015)
 */
uint16_t sub_F523_025A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x4EAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_027a;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x4EEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)))));
    cmn_far_call(cpu, 0xE769U, 0x0000U); /* sub_E769_0000 */
L_027a:;
    { uint16_t _ea = (uint16_t)(0x4F6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x4F2U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x00FFU));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x00FFU));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_or16(cpu, cpu->di, cpu->di));
    if (!CMN_ZF(cpu)) goto L_02b2;
    { uint16_t _ea = (uint16_t)(0x4FAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x4FEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
L_02ad:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_034c;
L_02b2:;
    { uint16_t _ea = (uint16_t)(0x4FAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    (void)cmn_sub16(cpu, cpu->di, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_02cb;
    { uint16_t _ea = (uint16_t)(0x502U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0001U));
L_02cb:;
    cpu->ax = (uint16_t)((uint16_t)0x410EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_02ee;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, (uint16_t)0x8100U));
    { uint16_t _ea = (uint16_t)(0x4EAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0001U));
L_02ee:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x508U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x506U))));
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4F8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x4F6U))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xF7F2U, 0x0000U); /* sub_F7F2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x50AU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0340;
    cpu->ax = (uint16_t)(cpu->si);
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    (void)cmn_sub8(cpu, CMN_CL(cpu), (uint8_t)0x0AU);
    if (!CMN_ZF(cpu)) goto L_0330;
    { uint16_t _ea = (uint16_t)(0x50EU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0001U));
    goto L_0340;
L_0330:;
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0340:;
    (void)cmn_sub16(cpu, cpu->di, (uint16_t)0x00FFU);
    if (CMN_ZF(cpu)) goto L_0349;
    goto L_02ad;
L_0349:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_034c:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F523_0352 @ F523:0352 (phys 0xF5582, 116 B, 44 insns)
 * @calls sub_F576_0273(F576:0273), outb(F7DE:0015)
 */
uint16_t sub_F523_0352(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x512U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03c2;
    cmn_far_call(cpu, 0xF576U, 0x0273U); /* sub_F576_0273 */
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_0378;
    { uint16_t _ea = (uint16_t)(0x516U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_03c2;
L_0378:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x8100U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x8100U);
    if (!CMN_ZF(cpu)) goto L_03ac;
    { uint16_t _ea = (uint16_t)(0x4DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_0393;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0395;
L_0393:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0395:;
    { uint16_t _ea = (uint16_t)(0x512U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_03ac:;
    { uint16_t _ea = (uint16_t)(0x516U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x410EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_03c2:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F523_03C6 @ F523:03C6 (phys 0xF55F6, 213 B, 74 insns)
 * @calls inb(F7DE:0021), outb(F7DE:0015)
 */
uint16_t sub_F523_03C6(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x4FAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03e2;
    { uint16_t _ea = (uint16_t)(0x51AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_0495;
L_03e2:;
    { uint16_t _ea = (uint16_t)(0x51AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x4104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x02U);
    if (CMN_ZF(cpu)) goto L_044a;
    { uint16_t _ea = (uint16_t)(0x512U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x4CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_047f;
    { uint16_t _ea = (uint16_t)(0x51EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0435;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
L_0426:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_047f;
L_0435:;
    { uint16_t _ea = (uint16_t)(0x51EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!CMN_ZF(cpu)) goto L_047f;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
    goto L_0426;
L_044a:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x04U);
    if (CMN_ZF(cpu)) goto L_047f;
    { uint16_t _ea = (uint16_t)(0x4CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_047f;
    { uint16_t _ea = (uint16_t)(0x51EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_047f;
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x51EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
L_047f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0495;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0495:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F523_049B @ F523:049B (phys 0xF56CB, 149 B, 60 insns)
 * @calls inb(F7DE:0021)
 */
uint16_t sub_F523_049B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x02U);
    if (!CMN_ZF(cpu)) goto L_04bf;
    { uint16_t _ea = (uint16_t)(0x4E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_04bf:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ds));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(0x3100U))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(0x3100U))));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DH(cpu))));
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(0x1CU))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x14U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(0x3100U))));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F576_0000 @ F576:0000 (phys 0xF5760, 70 B, 23 insns)
 */
uint16_t sub_F576_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x4FCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x504U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x500U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x508U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x50CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x510U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x514U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F576_0046 @ F576:0046 (phys 0xF57A6, 134 B, 42 insns)
 * @calls outb(F7DE:0015), inb(F7DE:0021), sub_F78E_005E(F78E:005E)
 */
uint16_t sub_F576_0046(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x518U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x51CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x520U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x524U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x528U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x52CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x4104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(cpu->ax);
    (void)cmn_and16(cpu, cpu->di, (uint16_t)0x0002U);
    if (CMN_ZF(cpu)) goto L_00b0;
    { uint16_t _ea = (uint16_t)(0x530U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_00b9;
L_00b0:;
    { uint16_t _ea = (uint16_t)(0x530U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_00b9:;
    { uint16_t _ea = (uint16_t)(0x534U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00c8;
    cmn_far_call(cpu, 0xF78EU, 0x005EU); /* sub_F78E_005E */
L_00c8:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F576_00CC @ F576:00CC (phys 0xF582C, 272 B, 89 insns)
 * @calls int_disable(F7DE:002B), int_enable(F7DE:0035), sub_ECF2_0000(ECF2:0000), sub_F2EB_0000(F2EB:0000), b1_af43_13c3(AF43:13C3), vrtx_qsignal(EFEB:0704), sub_ECF2_0029(ECF2:0029), vrtx_qwait(EFEB:07A1), ... (+3 more)
 */
uint16_t sub_F576_00CC(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
L_00d2:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x504U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x500U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (!CMN_ZF(cpu)) goto L_0158;
    { uint16_t _ea = (uint16_t)(0x514U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xECF2U, 0x0000U); /* sub_ECF2_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x538U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_013b;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAF43U, 0x13C3U); /* b1_af43_13c3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x53CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_013b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xECF2U, 0x0029U); /* sub_ECF2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x540U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_00d2;
L_0158:;
    { uint16_t _ea = (uint16_t)(0x514U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x546U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x544U))));
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x502U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x500U))));
    cmn_far_call(cpu, 0xF7F2U, 0x0029U); /* sub_F7F2_0029 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0x508U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_01c6;
    { uint16_t _ea = (uint16_t)(0x548U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF523U, 0x025AU); /* sub_F523_025A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_01af;
    { uint16_t _ea = (uint16_t)(0x540U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_01af:;
    { uint16_t _ea = (uint16_t)(0x50CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_01cf;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF523U, 0x03C6U); /* sub_F523_03C6 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_01cf;
L_01c6:;
    { uint16_t _ea = (uint16_t)(0x4FCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_01cf:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->ax = (uint16_t)(cpu->si);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F576_01DC @ F576:01DC (phys 0xF593C, 95 B, 35 insns)
 * @calls sub_E769_0000(E769:0000), sub_F523_0352(F523:0352), sub_F7D0_0031(F7D0:0031), sub_F78E_0070(F78E:0070)
 */
uint16_t sub_F576_01DC(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x518U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x51CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (CMN_ZF(cpu)) goto L_01f9;
    cmn_far_call(cpu, 0xE769U, 0x0000U); /* sub_E769_0000 */
    goto L_0208;
L_01f9:;
    { uint16_t _ea = (uint16_t)(0x524U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0208;
    cmn_far_call(cpu, 0xF523U, 0x0352U); /* sub_F523_0352 */
L_0208:;
    { uint16_t _ea = (uint16_t)(0x534U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0227;
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF78EU, 0x0070U); /* sub_F78E_0070 */
L_0227:;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F576_023B @ F576:023B (phys 0xF599B, 56 B, 24 insns)
 * @calls sub_F7D0_0000(F7D0:0000), sub_F78E_010E(F78E:010E)
 */
uint16_t sub_F576_023B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x534U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_026f;
    cmn_far_call(cpu, 0xF78EU, 0x010EU); /* sub_F78E_010E */
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_026f:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F576_0273 @ F576:0273 (phys 0xF59D3, 143 B, 53 insns)
 * @calls sub_E6F9_0000(E6F9:0000)
 */
uint16_t sub_F576_0273(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x54CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0400U);
    if (CMN_ZF(cpu)) goto L_02f9;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cpu->dx));
    if (!CMN_ZF(cpu)) goto L_02c0;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x4106U);
    if (!CMN_ZF(cpu)) goto L_02c0;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x8100U));
    cmn_far_call(cpu, 0xE6F9U, 0x0000U); /* sub_E6F9_0000 */
    { uint16_t _ea = (uint16_t)(0x54CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    goto L_02c5;
L_02c0:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_02c5:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0xCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si + 0xCU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0xCU)))));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x4U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0xAU)));
    if (!CMN_ZF(cpu)) goto L_02f4;
    cmn_far_call(cpu, 0xE6F9U, 0x0000U); /* sub_E6F9_0000 */
L_02f4:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    goto L_02fc;
L_02f9:;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
L_02fc:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F576_0302 @ F576:0302 (phys 0xF5A62, 106 B, 37 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035)
 */
uint16_t sub_F576_0302(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x528U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_031c;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0353;
L_031c:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_032b;
    { uint16_t _ea = (uint16_t)(0x520U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_032b:;
    { uint16_t _ea = (uint16_t)(0x510U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0363;
    { uint16_t _ea = (uint16_t)(0x528U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0363;
L_0353:;
    { uint16_t _ea = (uint16_t)(0x528U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0363;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0363:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief task11_gpib_protocol @ F576:036C (phys 0xF5ACC, 516 B, 182 insns)
 * @calls vrtx_qwait(EFEB:07A1), vrtx_sleep_80ms(EFEB:060D), int_disable(F7DE:002B), inb(F7DE:0021), sub_EEB5_022E(EEB5:022E), sub_E673_0064(E673:0064), sub_F576_01DC(F576:01DC), sub_F509_0039(F509:0039), ... (+4 more)
 */
uint16_t task11_gpib_protocol(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x550U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x554U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0060U));
    { uint16_t _ea = (uint16_t)(0x558U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x55CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_039c:;
    { uint16_t _ea = (uint16_t)(0x560U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03ad;
    cmn_far_call(cpu, 0xEFEBU, 0x060DU); /* vrtx_sleep_80ms */
    goto L_039c;
L_03ad:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cpu->ax = (uint16_t)((uint16_t)0x4104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(cpu->ax);
    (void)cmn_and16(cpu, cpu->di, (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_03c9;
    goto L_047f;
L_03c9:;
    { uint16_t _ea = (uint16_t)(0x514U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03d6;
    goto L_047f;
L_03d6:;
    { uint16_t _ea = (uint16_t)(0x530U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03e3;
    goto L_047f;
L_03e3:;
    { uint16_t _ea = (uint16_t)(0x554U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_03f2;
    goto L_047f;
L_03f2:;
    { uint16_t _ea = (uint16_t)(0x504U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x500U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_047f;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x022EU); /* sub_EEB5_022E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x022EU); /* sub_EEB5_022E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_0437;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_047f;
L_0437:;
    { uint16_t _ea = (uint16_t)(0x534U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_044b;
    { uint16_t _ea = (uint16_t)(0x564U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_046e;
L_044b:;
    { uint16_t _ea = (uint16_t)(0x534U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_047f;
    { uint16_t _ea = (uint16_t)(0x54CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0400U);
    if (!CMN_ZF(cpu)) goto L_047f;
    { uint16_t _ea = (uint16_t)(0x524U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_047f;
L_046e:;
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE673U, 0x0064U); /* sub_E673_0064 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xF576U, 0x01DCU); /* sub_F576_01DC */
L_047f:;
    { uint16_t _ea = (uint16_t)(0x52CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_04bb;
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(cpu->ax);
    (void)cmn_and16(cpu, cpu->di, (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_04bb;
    { uint16_t _ea = (uint16_t)(0x52CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x554U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_04bb;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF509U, 0x0039U); /* sub_F509_0039 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_04bb:;
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->ax = (uint16_t)((uint16_t)0x01B8U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x550U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_04d9;
    goto L_03ad;
L_04d9:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0168U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xE519U, 0x0069U); /* sub_E519_0069 */
    cmn_far_call(cpu, 0xFAD2U, 0x0085U); /* sub_FAD2_0085 */
    goto L_03ad;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_xor8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x02U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(0x3100U))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->bx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_misc_op(cpu, "pushaw");
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x25D6U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1AU))));
    cmn_str_op(cpu, "stosw word ptr es:[di], ax");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x626U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x626U)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x68FCU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_misc_op(cpu, "pushaw");
    cpu->di = (uint16_t)(cmn_sbb16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_F5CD_0000 @ F5CD:0000 (phys 0xF5CD0, 57 B, 26 insns)
 * @calls outb(F7DE:0015)
 */
uint16_t sub_F5CD_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x00A6U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief centronics_tx_isr @ F5CD:0039 (phys 0xF5D09, 119 B, 46 insns)
 * @calls outb(F7DE:0015), sub_F7D0_0000(F7D0:0000)
 */
uint16_t cmn_f5cd_0039_centronics_tx_isr(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xA2U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x9EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_CF(cpu)) goto L_0070;
    { uint16_t _ea = (uint16_t)(0x9EU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->es, (uint16_t)(cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0089;
L_0070:;
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xA6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0089:;
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_DL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->di = (uint16_t)(cmn_sbb16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_F5D8_0000 @ F5D8:0000 (phys 0xF5D80, 79 B, 31 insns)
 * @calls sub_F7D0_0000(F7D0:0000), sub_F5CD_0000(F5CD:0000), sub_F7D0_0031(F7D0:0031)
 */
uint16_t sub_F5D8_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF5CDU, 0x0000U); /* sub_F5CD_0000 */
    { uint16_t _ea = (uint16_t)(0x19CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1A0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5D8_004F @ F5D8:004F (phys 0xF5DCF, 123 B, 46 insns)
 * @calls vrtx_delay_ms(EFEB:069E), outb(F7DE:0015), sub_F7D0_0031(F7D0:0031)
 */
uint16_t sub_F5D8_004F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
L_0054:;
    { uint16_t _ea = (uint16_t)(0x19CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_006e;
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0054;
L_006e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x1A0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x1A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x19CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x1A0U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->es, (uint16_t)(cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5D8_00CA @ F5D8:00CA (phys 0xF5E4A, 102 B, 43 insns)
 * @calls sub_F7D0_0000(F7D0:0000), outb(F7DE:0015), inb(F7DE:0021), sub_F7D0_0031(F7D0:0031)
 */
uint16_t sub_F5D8_00CA(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x6202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0030U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0030U);
    if (!CMN_ZF(cpu)) goto L_012a;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_012c;
L_012a:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_012c:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5D8_0130 @ F5D8:0130 (phys 0xF5EB0, 128 B, 51 insns)
 * @calls sub_F7D0_0000(F7D0:0000), outb(F7DE:0015), inb(F7DE:0021), sub_F7D0_0031(F7D0:0031)
 */
uint16_t sub_F5D8_0130(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x6202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x00B0U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0030U);
    if (!CMN_ZF(cpu)) goto L_0193;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0195;
L_0193:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0195:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(0x5500U))));
    cpu->di = (uint16_t)(cmn_sbb16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0000 @ F5F3:0000 (phys 0xF5F30, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F5F3_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1014U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0020 @ F5F3:0020 (phys 0xF5F50, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F5F3_0020(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0019U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1018U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0040 @ F5F3:0040 (phys 0xF5F70, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F5F3_0040(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x101CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0060 @ F5F3:0060 (phys 0xF5F90, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F5F3_0060(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1020U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0080 @ F5F3:0080 (phys 0xF5FB0, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F5F3_0080(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1024U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_00A0 @ F5F3:00A0 (phys 0xF5FD0, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F5F3_00A0(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0058U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1028U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief task02_ipc_handler @ F5F3:00C0 (phys 0xF5FF0, 730 B, 218 insns)
 * @calls vrtx_qsignal(EFEB:0704), vrtx_get_tid(EFEB:05D7), vrtx_qwait(EFEB:07A1), int_disable(F7DE:002B), outb(F7DE:0015), int_enable(F7DE:0035), sub_F7D0_0031(F7D0:0031), sub_F5F3_06D1(F5F3:06D1), ... (+7 more)
 */
uint16_t task02_ipc_handler(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_00cb:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_00e1;
    { uint16_t _ea = (uint16_t)(0x102CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_00cb;
L_00e1:;
    { uint16_t _ea = (uint16_t)(0x1020U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1024U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_misc_op(cpu, "cwde");
    { uint16_t _ea = (uint16_t)(0x1030U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x05D7U); /* vrtx_get_tid */
    { uint16_t _ea = (uint16_t)(0x1038U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x1048U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x104CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x1050U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1054U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1058U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0028U));
    { uint16_t _ea = (uint16_t)(0x105CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1060U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x1018U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1064U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1068U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x106CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x1070U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_01cf;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1078U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x107AU)));
    { uint16_t _ea = (uint16_t)(0x1074U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x101CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_01cf:;
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_01f4:;
    { uint16_t _ea = (uint16_t)(0x1014U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xF5F3U, 0x06D1U); /* sub_F5F3_06D1 */
    cmn_far_call(cpu, 0xF5F3U, 0x078EU); /* sub_F5F3_078E */
    { uint16_t _ea = (uint16_t)(0x1050U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_01f4;
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x107CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0236;
    cmn_far_call(cpu, 0xF5F3U, 0x0B83U); /* sub_F5F3_0B83 */
L_022f:;
    cmn_far_call(cpu, 0xF5F3U, 0x05EBU); /* sub_F5F3_05EB */
    goto L_01f4;
L_0236:;
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1080U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1084U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_024f:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF5F3U, 0x039AU); /* sub_F5F3_039A */
L_0259:;
    { uint16_t _ea = (uint16_t)(0x1014U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1088U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cmn_far_call(cpu, 0xF5F3U, 0x06D1U); /* sub_F5F3_06D1 */
    cmn_far_call(cpu, 0xF5F3U, 0x093CU); /* sub_F5F3_093C */
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_02d9;
    { uint16_t _ea = (uint16_t)(0x1070U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_02b1;
    { uint16_t _ea = (uint16_t)(0x107CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_022f;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x1118U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_022f;
L_02b1:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1084U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1080U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1074U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd32(cpu->es, (uint16_t)(cpu->bx))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_022f;
L_02d9:;
    cmn_far_call(cpu, 0xF5F3U, 0x078EU); /* sub_F5F3_078E */
    { uint16_t _ea = (uint16_t)(0x1050U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_035e;
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x108CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1090U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1094U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1058U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1088U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0333;
    goto L_0259;
L_0333:;
    { uint16_t _ea = (uint16_t)(0x108CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1080U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1090U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1084U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1094U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x107CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_024f;
L_035e:;
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) goto L_036b;
    goto L_0259;
L_036b:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x1118U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x1098U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) goto L_0391;
    goto L_0259;
L_0391:;
    goto L_01f4;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_039A @ F5F3:039A (phys 0xF62CA, 593 B, 184 insns)
 * @calls sub_F5F3_0B83(F5F3:0B83), switch_rom_bank(EFEB:0638), touch_ui_d336_0182(D336:0182), ipc_send_msg(F2EB:029D)
 */
uint16_t sub_F5F3_039A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x107CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_03c7;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    { uint16_t _ea = (uint16_t)(0x104CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1048U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF5F3U, 0x0B83U); /* sub_F5F3_0B83 */
    goto L_05e5;
L_03c7:;
    { uint16_t _ea = (uint16_t)(0x1080U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x109CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1084U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10A0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1070U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03fe;
    goto L_05d1;
L_03fe:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10A2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10A0U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10AAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10A8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10A6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10A4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x109EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x109CU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xD336U, 0x0182U); /* touch_ui_d336_0182 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x002AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_04d2;
    cmn_far_call(cpu, 0xF5F3U, 0x0B83U); /* sub_F5F3_0B83 */
    { uint16_t _ea = (uint16_t)(0x10ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0020U));
    { uint16_t _ea = (uint16_t)(0x109CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x01ADU));
    { uint16_t _ea = (uint16_t)(0x10B0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10A0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10B4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x72U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x01AEU));
    { uint16_t _ea = (uint16_t)(0x10A8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10B0U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x10B4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x70U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    { uint16_t _ea = (uint16_t)(0x10A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x02BFU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_04cb;
    goto L_05b1;
L_04cb:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x02BFU));
    goto L_05b1;
L_04d2:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->cs, (uint16_t)(0x10BAU)));
    if (!CMN_ZF(cpu)) goto L_0517;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x10B8U)));
    if (!CMN_ZF(cpu)) goto L_0517;
    { uint16_t _ea = (uint16_t)(0x10ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0024U));
    { uint16_t _ea = (uint16_t)(0x109CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10A0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    { uint16_t _ea = (uint16_t)(0x104CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1048U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0512:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    goto L_05b1;
L_0517:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    if (!CMN_ZF(cpu)) goto L_0563;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    { uint16_t _ea = (uint16_t)(0x104CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1048U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0012U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0546;
    cmn_far_call(cpu, 0xF5F3U, 0x0B83U); /* sub_F5F3_0B83 */
    { uint16_t _ea = (uint16_t)(0x10ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0012U));
    goto L_05b1;
L_0546:;
    { uint16_t _ea = (uint16_t)(0x10ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0024U));
    { uint16_t _ea = (uint16_t)(0x109CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10A0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    goto L_0512;
L_0563:;
    { uint16_t _ea = (uint16_t)(0x1048U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x109CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0585;
    { uint16_t _ea = (uint16_t)(0x104CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x10A0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (CMN_ZF(cpu)) goto L_05b1;
L_0585:;
    { uint16_t _ea = (uint16_t)(0x10ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0020U));
    { uint16_t _ea = (uint16_t)(0x109CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1048U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10A0U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x104CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF5F3U, 0x0B83U); /* sub_F5F3_0B83 */
L_05b1:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10BEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10BCU))));
    cpu->ax = (uint16_t)((uint16_t)0xF004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_05e5;
L_05d1:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    { uint16_t _ea = (uint16_t)(0x1074U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd32(cpu->es, (uint16_t)(cpu->bx))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_05e5:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_05EB @ F5F3:05EB (phys 0xF651B, 230 B, 71 insns)
 * @calls vrtx_qwait(EFEB:07A1), ipc_send_msg(F2EB:029D), vrtx_qsignal(EFEB:0704)
 */
uint16_t sub_F5F3_05EB(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1020U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0615;
    { uint16_t _ea = (uint16_t)(0x1030U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_069e;
L_0615:;
    { uint16_t _ea = (uint16_t)(0x107CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0650;
    { uint16_t _ea = (uint16_t)(0x10C0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x000BU));
    { uint16_t _ea = (uint16_t)(0x107CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0038U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0638;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_0638:;
    { uint16_t _ea = (uint16_t)(0x107CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, (uint16_t)0x0030U));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    { uint16_t _ea = (uint16_t)(0x10C4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0x1102U)));
    goto L_0672;
L_0650:;
    { uint16_t _ea = (uint16_t)(0x1080U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    { uint16_t _ea = (uint16_t)(0x10C0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1084U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    { uint16_t _ea = (uint16_t)(0x10C4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0672:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1060U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1066U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1064U))));
    { uint16_t _ea = (uint16_t)(0x10C8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_069e:;
    { uint16_t _ea = (uint16_t)(0x1018U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    { uint16_t _ea = (uint16_t)(0x104CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1048U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1020U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_06D1 @ F5F3:06D1 (phys 0xF6601, 189 B, 68 insns)
 * @calls outb(F7DE:0015), inb(F7DE:0021), sub_F7D0_0031(F7D0:0031)
 */
uint16_t sub_F5F3_06D1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_06f2:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0032U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0702;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_06f2;
L_0702:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0707:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_074f;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D0U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_073a:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_074a;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_073a;
L_074a:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0707;
L_074f:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0758:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0032U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0768;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0758;
L_0768:;
    cpu->ax = (uint16_t)((uint16_t)0x00E0U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_078E @ F5F3:078E (phys 0xF66BE, 430 B, 143 insns)
 */
uint16_t sub_F5F3_078E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1050U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0030U));
L_07a5:;
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x003BU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0811;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0037U);
    if (!CMN_ZF(cpu)) goto L_07ba;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0038U));
L_07ba:;
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10D0U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x10D4U)));
    cpu->di = (uint16_t)(cpu->dx);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0808;
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_07fc;
    goto L_0938;
L_07fc:;
    { uint16_t _ea = (uint16_t)(0x1050U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_0938;
L_0808:;
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_07a5;
L_0811:;
    { uint16_t _ea = (uint16_t)(0x1044U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x1054U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0827;
    goto L_0938;
L_0827:;
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0020U));
L_0830:;
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x002AU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0873;
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10D0U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x10D4U)));
    cpu->di = (uint16_t)(cpu->dx);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0873;
    cpu->di = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x103CU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0830;
L_0873:;
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x002AU);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_088f;
L_087f:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    goto L_0938;
L_088f:;
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x001FU));
L_0898:;
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_08db;
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10D0U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x10D4U)));
    cpu->di = (uint16_t)(cpu->dx);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cpu->si));
    if (!CMN_ZF(cpu)) goto L_08db;
    cpu->di = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1040U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0898;
L_08db:;
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_08ee;
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_087f;
L_08ee:;
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) goto L_08fb;
    goto L_07fc;
L_08fb:;
    { uint16_t _ea = (uint16_t)(0x103CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0021U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0930;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0022U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0930;
    { uint16_t _ea = (uint16_t)(0x1040U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x001DU);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0930;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x001FU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0930;
    { uint16_t _ea = (uint16_t)(0x1050U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x1098U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_0938;
L_0930:;
    { uint16_t _ea = (uint16_t)(0x1098U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
L_0938:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_093C @ F5F3:093C (phys 0xF686C, 219 B, 83 insns)
 */
uint16_t sub_F5F3_093C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0020U));
L_0949:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x002AU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0986;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10D0U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x10D4U)));
    cpu->di = (uint16_t)(cpu->dx);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cpu->si));
    if (CMN_ZF(cpu)) goto L_0981;
L_097c:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0a11;
L_0981:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0949;
L_0986:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x001FU));
L_098b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_09c3;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10D0U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x10D4U)));
    cpu->di = (uint16_t)(cpu->dx);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cpu->si));
    if (!CMN_ZF(cpu)) goto L_097c;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_098b;
L_09c3:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0030U));
L_09c8:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x003BU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0a0e;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0037U);
    if (!CMN_ZF(cpu)) goto L_09d9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0038U));
L_09d9:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x10D0U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x10D2U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x10D4U)));
    cpu->di = (uint16_t)(cpu->dx);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cpu->si));
    if (!CMN_ZF(cpu)) goto L_0a09;
    goto L_097c;
L_0a09:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_09c8;
L_0a0e:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_0a11:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0A17 @ F5F3:0A17 (phys 0xF6947, 155 B, 58 insns)
 * @calls outb(F7DE:0015)
 */
uint16_t sub_F5F3_0A17(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0007U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0a26;
    goto L_0aac;
L_0a26:;
    cpu->ax = (uint16_t)((uint16_t)0x0090U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0a3f:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0032U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0a4f;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0a3f;
L_0a4f:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0a54:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0007U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0aac;
    { uint16_t _ea = (uint16_t)(0x102CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10FAU))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->es, (uint16_t)(cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->es, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    { uint16_t _ea = (uint16_t)(0x102CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0a97:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0032U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0aa7;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0a97;
L_0aa7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0a54;
L_0aac:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0AB2 @ F5F3:0AB2 (phys 0xF69E2, 157 B, 59 insns)
 * @calls outb(F7DE:0015)
 */
uint16_t sub_F5F3_0AB2(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0007U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0ac1;
    goto L_0b49;
L_0ac1:;
    cpu->ax = (uint16_t)((uint16_t)0x0090U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0ada:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0032U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0aea;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0ada;
L_0aea:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0aef:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0b49;
    { uint16_t _ea = (uint16_t)(0x102CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10FAU))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x10F2U))));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_not16(cpu, cpu->ax));
    cmn_wr8(cpu->es, (uint16_t)(cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->es, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    { uint16_t _ea = (uint16_t)(0x102CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0b34:;
    { uint16_t _ea = (uint16_t)(0x10CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0032U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0b44;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_0b34;
L_0b44:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0aef;
L_0b49:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0B4F @ F5F3:0B4F (phys 0xF6A7F, 18 B, 10 insns)
 */
uint16_t sub_F5F3_0B4F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1054U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0B61 @ F5F3:0B61 (phys 0xF6A91, 18 B, 10 insns)
 */
uint16_t sub_F5F3_0B61(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1054U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0B73 @ F5F3:0B73 (phys 0xF6AA3, 16 B, 10 insns)
 */
uint16_t sub_F5F3_0B73(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1054U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0B83 @ F5F3:0B83 (phys 0xF6AB3, 152 B, 55 insns)
 * @calls vrtx_qwait(EFEB:07A1), vrtx_lock(EFEB:07BD), sub_F7D0_0000(F7D0:0000), outw(F7DE:0000), sub_F7D0_006B(F7D0:006B), vrtx_unlock(EFEB:07C3), vrtx_qsignal(EFEB:0704)
 */
uint16_t sub_F5F3_0B83(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1070U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0b9f;
    { uint16_t _ea = (uint16_t)(0x10D6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0c15;
L_0b9f:;
    { uint16_t _ea = (uint16_t)(0x1024U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cpu->ax = (uint16_t)((uint16_t)0xFFEFU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xFFF7U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_0bdb:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x03E8U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0be4;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_0bdb;
L_0be4:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7D0U, 0x006BU); /* sub_F7D0_006B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    { uint16_t _ea = (uint16_t)(0x1024U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0c15:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief ipc_master_isr @ F5F3:0C1B (phys 0xF6B4B, 83 B, 33 insns)
 * @calls inb(F7DE:0021), outb(F7DE:0015), vrtx_qsignal(EFEB:0704)
 */
uint16_t cmn_f5f3_0c1b_ipc_master_isr(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1088U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1014U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0C6E @ F5F3:0C6E (phys 0xF6B9E, 362 B, 116 insns)
 * @calls ipc_send_msg(F2EB:029D), vrtx_qsignal(EFEB:0704), vrtx_qwait(EFEB:07A1), sub_F5F3_0F0E(F5F3:0F0E)
 */
uint16_t sub_F5F3_0C6E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0c91;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000BU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0c91;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0c91;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0015U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0c91;
    goto L_0d1a;
L_0c91:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if (CMN_ZF(cpu)) goto L_0ca3;
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000DU);
    if (CMN_ZF(cpu)) goto L_0caf;
L_0c9e:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_0dd2;
L_0ca3:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x10DAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0cb9;
L_0caf:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x10DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0cb9:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x007FU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0c9e;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0xFF81U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0c9e;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x014FU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0xF000U));
    { uint16_t _ea = (uint16_t)(0x1028U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x10E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1028U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    goto L_0dcc;
L_0d1a:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000BU);
    if (!CMN_ZF(cpu)) goto L_0d29;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x000AU);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0d29;
    goto L_0c9e;
L_0d29:;
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0d64;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0d3c;
    goto L_0dcf;
L_0d3c:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0009U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0d45;
    goto L_0dcf;
L_0d45:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0d4e;
    goto L_0dcf;
L_0d4e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0001U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0dcf;
    cmn_far_call(cpu, 0xF5F3U, 0x0F0EU); /* sub_F5F3_0F0E */
    { uint16_t _ea = (uint16_t)(0x1030U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_0dcf;
L_0d64:;
    { uint16_t _ea = (uint16_t)(0x1020U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x10C0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10C4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1060U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1066U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1064U))));
    { uint16_t _ea = (uint16_t)(0x10C8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x1018U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1020U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
L_0dcc:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0dcf:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_0dd2:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0DD8 @ F5F3:0DD8 (phys 0xF6D08, 114 B, 39 insns)
 * @calls ipc_send_msg(F2EB:029D)
 */
uint16_t sub_F5F3_0DD8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    { uint16_t _ea = (uint16_t)(0x10EAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x10E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0e44;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x000FU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0003U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0066U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x001CU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x01AEU));
    { uint16_t _ea = (uint16_t)(0x10B0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_0e44:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0E4A @ F5F3:0E4A (phys 0xF6D7A, 79 B, 31 insns)
 * @calls ipc_send_msg(F2EB:029D)
 */
uint16_t sub_F5F3_0E4A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    { uint16_t _ea = (uint16_t)(0x10EAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x10E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0e93;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0007U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0003U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0066U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_0e93:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0E99 @ F5F3:0E99 (phys 0xF6DC9, 117 B, 42 insns)
 * @calls b1_a6b6_0000(A6B6:0000), sub_F5F3_0DD8(F5F3:0DD8), vrtx_qsignal(EFEB:0704)
 */
uint16_t sub_F5F3_0E99(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x10EAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x10E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0f08;
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) goto L_0f08;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x01U));
    { uint16_t _ea = (uint16_t)(0x1030U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xA6B6U, 0x0000U); /* b1_a6b6_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0eeb;
    { uint16_t _ea = (uint16_t)(0x10B0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x02A0U));
    goto L_0ef4;
L_0eeb:;
    { uint16_t _ea = (uint16_t)(0x10B0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x02B0U));
L_0ef4:;
    cmn_far_call(cpu, 0xF5F3U, 0x0DD8U); /* sub_F5F3_0DD8 */
    { uint16_t _ea = (uint16_t)(0x1018U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0f08:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0F0E @ F5F3:0F0E (phys 0xF6E3E, 46 B, 18 insns)
 * @calls sub_F5F3_0E4A(F5F3:0E4A)
 */
uint16_t sub_F5F3_0F0E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1030U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1034U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0f38;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0f38;
    cmn_far_call(cpu, 0xF5F3U, 0x0E4AU); /* sub_F5F3_0E4A */
L_0f38:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F5F3_0F3C @ F5F3:0F3C (phys 0xF6E6C, 500 B, 199 insns)
 * @calls sub_F2EB_014F(F2EB:014F), sub_ECF2_00AE(ECF2:00AE), sub_F5F3_0F0E(F5F3:0F0E), b1_8505_0000(8505:0000), vrtx_delay_ms(EFEB:069E), sub_F2EB_0000(F2EB:0000), sub_F5F3_0E99(F5F3:0E99), sub_F5F3_0E4A(F5F3:0E4A), ... (+1 more)
 */
uint16_t sub_F5F3_0F3C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0003U));
L_0f53:;
    cpu->ax = (uint16_t)((uint16_t)0x00C8U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF2EBU, 0x014FU); /* sub_F2EB_014F */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0f72;
    goto L_0fff;
L_0f72:;
    cmn_far_call(cpu, 0xECF2U, 0x00AEU); /* sub_ECF2_00AE */
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0fb9;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0f87;
    cmn_far_call(cpu, 0xF5F3U, 0x0F0EU); /* sub_F5F3_0F0E */
L_0f87:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0f92;
    cmn_far_call(cpu, 0x8505U, 0x0000U); /* b1_8505_0000 */
L_0f92:;
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_100d;
L_0fb9:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0fcb;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    if (!CMN_ZF(cpu)) goto L_0f53;
    cmn_far_call(cpu, 0xF5F3U, 0x0E99U); /* sub_F5F3_0E99 */
    goto L_0f53;
L_0fcb:;
    { uint16_t _ea = (uint16_t)(0x10EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0fea;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    if (CMN_ZF(cpu)) goto L_0fdd;
    goto L_0f53;
L_0fdd:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0003U));
    cmn_far_call(cpu, 0xF5F3U, 0x0E4AU); /* sub_F5F3_0E4A */
    goto L_0f53;
L_0fea:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    if (CMN_ZF(cpu)) goto L_0ff2;
    goto L_0f53;
L_0ff2:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cmn_far_call(cpu, 0xF5F3U, 0x0DD8U); /* sub_F5F3_0DD8 */
    goto L_0f53;
L_0fff:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_100a;
    cmn_far_call(cpu, 0xF5F3U, 0x0F0EU); /* sub_F5F3_0F0E */
L_100a:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_100d:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd32(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))); return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->di = (uint16_t)(cmn_sbb16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(0x5600U))));
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bp = (uint16_t)(cmn_sbb16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cpu->sp = (uint16_t)(cmn_inc16(cpu, cpu->sp));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cpu->dx = (uint16_t)(cmn_inc16(cpu, cpu->dx));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->si))));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cmn_misc_op(cpu, "aaa");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && CMN_ZF(cpu)) goto L_1091;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(0x5600U))));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
L_1091:;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->sp = (uint16_t)(cmn_sbb16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_in8((uint16_t)(cpu->dx))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0xFAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0xFAU)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4CFAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4CFAU)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cpu->dx = (uint16_t)(cmn_dec16(cpu, cpu->dx));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    /* nop */
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_BH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x0CU);
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cpu->es = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_BL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->ds));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1BU)), CMN_DL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->ax)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x08U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (uint8_t)0x01U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x07U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x500U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x500U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F706_0000 @ F706:0000 (phys 0xF7060, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F706_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2B4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F706_0020 @ F706:0020 (phys 0xF7080, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_F706_0020(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2B8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief task15_rs232_driver @ F706:0040 (phys 0xF70A0, 313 B, 92 insns)
 * @calls vrtx_qwait(EFEB:07A1), int_disable(F7DE:002B), int_enable(F7DE:0035), ipc_send_msg(F2EB:029D), vrtx_qsignal(EFEB:0704), sub_FAD2_0085(FAD2:0085)
 */
uint16_t task15_rs232_driver(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2BCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x2C0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_005e:;
    { uint16_t _ea = (uint16_t)(0x2B4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x2C4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    { uint16_t _ea = (uint16_t)(0x2C8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xF7DEU, 0x0035U); /* int_enable */
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00fd;
    { uint16_t _ea = (uint16_t)(0x2D0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2D4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2D8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x2E2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x2E0U))));
    { uint16_t _ea = (uint16_t)(0x2DCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x2E4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x2B8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_00fd:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_015e;
    { uint16_t _ea = (uint16_t)(0x2D0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2D4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x2D8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x2E2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x2E0U))));
    { uint16_t _ea = (uint16_t)(0x2E8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x2E4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x2B8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_015e:;
    { uint16_t _ea = (uint16_t)(0x2C4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_016b;
    goto L_005e;
L_016b:;
    cmn_far_call(cpu, 0xFAD2U, 0x0085U); /* sub_FAD2_0085 */
    goto L_005e;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F706_0179 @ F706:0179 (phys 0xF71D9, 391 B, 149 insns)
 * @calls sub_F7D0_0000(F7D0:0000), outb(F7DE:0015), inb(F7DE:0021), sub_F7D0_0031(F7D0:0031)
 */
uint16_t sub_F706_0179(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2ECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x014FU));
    { uint16_t _ea = (uint16_t)(0x2E0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xF000U));
    { uint16_t _ea = (uint16_t)(0x2B8U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2F0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0000U); /* sub_F7D0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x2028U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x2028U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x202CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x003FU));
    { uint16_t _ea = (uint16_t)(0x2F4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x202EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x003FU));
    { uint16_t _ea = (uint16_t)(0x2F8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x2FCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x2CCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x2C8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B4U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00EAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0063U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->si))));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x5D00U), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x5D00U)), CMN_CL(cpu))));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(0x5D00U), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x5D00U)), cpu->dx)));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_wr8(cpu->es, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->es, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x68FCU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief front_panel_knob_isr @ F736:0000 (phys 0xF7360, 352 B, 128 insns)
 * @calls inb(F7DE:0021), vrtx_qsignal(EFEB:0704), sub_E29D_008A(E29D:008A), outb(F7DE:0015)
 */
uint16_t cmn_f736_0000_front_panel_knob_isr(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x202CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x003FU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x202EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x003FU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x138U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (CMN_ZF(cpu)) goto L_0074;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0020U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0051;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0040U)));
    goto L_005b;
L_0051:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFE0U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_005b;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0040U)));
L_005b:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    { uint16_t _ea = (uint16_t)(0x13CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(0x138U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
L_0074:;
    { uint16_t _ea = (uint16_t)(0x140U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (CMN_ZF(cpu)) goto L_00b7;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0020U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0094;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0040U)));
    goto L_009e;
L_0094:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFE0U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_009e;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0040U)));
L_009e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    { uint16_t _ea = (uint16_t)(0x144U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(0x140U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
L_00b7:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00f2;
    { uint16_t _ea = (uint16_t)(0x148U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00e1;
    { uint16_t _ea = (uint16_t)(0x14CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x150U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_00f2;
L_00e1:;
    cpu->ax = (uint16_t)((uint16_t)0xF000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0154U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE29DU, 0x008AU); /* sub_E29D_008A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_00f2:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3102U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0063U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->cx = (uint16_t)(cmn_sbb16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    cmn_misc_op(cpu, "insb byte ptr es:[di], dx");
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x00U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1BU)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->dx = (uint16_t)(cmn_dec16(cpu, cpu->dx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F74C_0000 @ F74C:0000 (phys 0xF74C0, 57 B, 26 insns)
 * @calls outb(F7DE:0015), sub_F7D0_0031(F7D0:0031)
 */
uint16_t sub_F74C_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0078U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3722U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7D0U, 0x0031U); /* sub_F7D0_0031 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F74C_0039 @ F74C:0039 (phys 0xF74F9, 77 B, 32 insns)
 * @calls outb(F7DE:0015)
 */
uint16_t sub_F74C_0039(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3722U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3700U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x20AU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3722U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F74C_0086 @ F74C:0086 (phys 0xF7546, 39 B, 17 insns)
 * @calls inb(F7DE:0021)
 */
uint16_t sub_F74C_0086(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x3700U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x20AU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief aux_status_isr @ F74C:00AD (phys 0xF756D, 371 B, 156 insns)
 * @calls inb(F7DE:0021), param_db_set:(AAE8:0040), outb(F7DE:0015)
 */
uint16_t cmn_f74c_00ad_aux_status_isr(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x08U);
    if (!CMN_ZF(cpu)) goto L_00d2;
    goto L_01e4;
L_00d2:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0024U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x10U);
    if (!CMN_ZF(cpu)) goto L_0126;
    goto L_01e4;
L_0126:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0027U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x20U);
    if (!CMN_ZF(cpu)) goto L_0148;
    goto L_01e4;
L_0148:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0026U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x40U);
    if (CMN_ZF(cpu)) goto L_01e4;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_01e4:;
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0063U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x37U)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_misc_op(cpu, "aaa");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_DH(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_or8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x37U)));
    return cpu->ax;
}

/**
 * @brief sub_F76E_0000 @ F76E:0000 (phys 0xF76E0, 160 B, 60 insns)
 * @calls vrtx_qwait(EFEB:07A1), outb(F7DE:0015), inb(F7DE:0021), vrtx_qsignal(EFEB:0704)
 */
uint16_t sub_F76E_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x00U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0099U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->cs));
L_0014:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0092U);
    if (CMN_CF(cpu)) goto L_0077;
    { uint16_t _ea = (uint16_t)(0x8CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->si))));
    cmn_misc_op(cpu, "cwde");
    cpu->di = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(cpu->ax);
    (void)cmn_and16(cpu, cpu->di, (uint16_t)0x0080U);
    if (CMN_ZF(cpu)) goto L_0063;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), CMN_AL(cpu))));
L_0063:;
    { uint16_t _ea = (uint16_t)(0x8CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_0014;
L_0077:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0037U));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x90U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd32(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))); return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x80U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x80U)), CMN_AL(cpu))));
    return cpu->ax;
}

/**
 * @brief task06_wca_manager @ F778:0000 (phys 0xF7780, 201 B, 78 insns)
 * @calls vrtx_qwait(EFEB:07A1), sub_F2EB_0000(F2EB:0000), b1_c7bf_102a(C7BF:102A), b1_b760_0013(B760:0013), b1_b760_0057(B760:0057), b1_b760_009b(B760:009B), b1_b760_01c1(B760:01C1), b1_b760_00df(B760:00DF), ... (+2 more)
 */
uint16_t task06_wca_manager(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x150U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x154U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_001e:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0015U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_00bb;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x4EU)))); return cpu->ax;
    cpu->bx = (uint16_t)((uint16_t)0x6400U);
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x4500U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x4500U)), CMN_BH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x7300U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x7300U)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_BH(cpu))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(0x9700U), (uint16_t)(cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x1600U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x1600U)), CMN_CH(cpu))));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xC7BFU, 0x102AU); /* b1_c7bf_102a */
L_006e:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_001e;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB760U, 0x0013U); /* b1_b760_0013 */
    goto L_006e;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB760U, 0x0057U); /* b1_b760_0057 */
    goto L_006e;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB760U, 0x009BU); /* b1_b760_009b */
    goto L_006e;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB760U, 0x01C1U); /* b1_b760_01c1 */
    goto L_006e;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB760U, 0x00DFU); /* b1_b760_00df */
    goto L_006e;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xB760U, 0x0205U); /* b1_b760_0205 */
    goto L_006e;
L_00bb:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
    goto L_001e;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F778_00C9 @ F778:00C9 (phys 0xF7849, 40 B, 20 insns)
 * @calls sub_F2EB_0549(F2EB:0549)
 */
uint16_t sub_F778_00C9(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0050U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F778_00F1 @ F778:00F1 (phys 0xF7871, 41 B, 20 insns)
 * @calls sub_F2EB_0549(F2EB:0549)
 */
uint16_t sub_F778_00F1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x004AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x15CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F778_011A @ F778:011A (phys 0xF789A, 70 B, 32 insns)
 * @calls ipc_send_msg(F2EB:029D)
 */
uint16_t sub_F778_011A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0058U));
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF00DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->si))));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x1BU)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_0000 @ F78E:0000 (phys 0xF78E0, 94 B, 37 insns)
 * @calls outw(F7DE:0000), inw(F7DE:000C), outb(F7DE:0015)
 */
uint16_t sub_F78E_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x7B01U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A08U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0A08U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x000CU); /* inw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x7B01U);
    if (!CMN_ZF(cpu)) goto L_0051;
    { uint16_t _ea = (uint16_t)(0x38AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A0AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A0CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_005a;
L_0051:;
    { uint16_t _ea = (uint16_t)(0x38AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_005a:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_005E @ F78E:005E (phys 0xF793E, 18 B, 10 insns)
 */
uint16_t sub_F78E_005E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_0070 @ F78E:0070 (phys 0xF7950, 158 B, 56 insns)
 * @calls inb(F7DE:0021), outb(F7DE:0015), sub_F78E_030F(F78E:030F), sub_F78E_02D8(F78E:02D8)
 */
uint16_t sub_F78E_0070(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!CMN_ZF(cpu)) goto L_00b0;
    cpu->ax = (uint16_t)((uint16_t)0x4104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(cpu->ax);
    (void)cmn_and16(cpu, cpu->di, (uint16_t)0x0002U);
    if (CMN_ZF(cpu)) goto L_010a;
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0011U);
L_00a1:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_010a;
L_00b0:;
    { uint16_t _ea = (uint16_t)(0x392U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0400U);
    if (CMN_ZF(cpu)) goto L_010a;
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_010a;
    { uint16_t _ea = (uint16_t)(0x392U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF78EU, 0x030FU); /* sub_F78E_030F */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A20U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF78EU, 0x02D8U); /* sub_F78E_02D8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x396U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0101;
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    goto L_00a1;
L_0101:;
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_010a:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_010E @ F78E:010E (phys 0xF79EE, 153 B, 55 insns)
 * @calls int_disable(F7DE:002B), outb(F7DE:0015), sub_F78E_02A5(F78E:02A5), sub_F78E_0349(F78E:0349), sub_E6F9_0000(E6F9:0000), int_restore(F7DE:002F)
 */
uint16_t sub_F78E_010E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_0198;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39CU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39AU))));
    cpu->ax = (uint16_t)((uint16_t)0x0A20U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF78EU, 0x02A5U); /* sub_F78E_02A5 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF78EU, 0x0349U); /* sub_F78E_0349 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x300FU);
    if (!CMN_ZF(cpu)) goto L_017d;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39AU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39CU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_017d:;
    { uint16_t _ea = (uint16_t)(0x392U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!CMN_ZF(cpu)) goto L_0191;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (CMN_ZF(cpu)) goto L_0198;
L_0191:;
    cmn_far_call(cpu, 0xE6F9U, 0x0000U); /* sub_E6F9_0000 */
    goto L_017d;
L_0198:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dsy_ipc_ring_isr @ F78E:01A7 (phys 0xF7A87, 254 B, 88 insns)
 * @calls sub_F78E_02A5(F78E:02A5), sub_F78E_0349(F78E:0349), sub_E6F9_0000(E6F9:0000), outb(F7DE:0015)
 */
uint16_t dsy_ipc_ring_isr(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x38EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39CU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39AU))));
    cpu->ax = (uint16_t)((uint16_t)0x0A20U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF78EU, 0x02A5U); /* sub_F78E_02A5 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF78EU, 0x0349U); /* sub_F78E_0349 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39AU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39CU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (!CMN_CF(cpu)) goto L_01fb;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0020U));
    goto L_0229;
L_01fb:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39AU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39CU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!CMN_ZF(cpu)) goto L_021c;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (!CMN_ZF(cpu)) goto L_021c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0620U));
    goto L_0229;
L_021c:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39AU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x39CU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0610U));
L_0229:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x4106U);
    if (!CMN_ZF(cpu)) goto L_0254;
    { uint16_t _ea = (uint16_t)(0x39EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_024b;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_024d;
L_024b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_024d:;
    { uint16_t _ea = (uint16_t)(0x396U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0254:;
    { uint16_t _ea = (uint16_t)(0x392U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!CMN_ZF(cpu)) goto L_0268;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (CMN_ZF(cpu)) goto L_026f;
L_0268:;
    cmn_far_call(cpu, 0xE6F9U, 0x0000U); /* sub_E6F9_0000 */
    goto L_0254;
L_026f:;
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0061U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_02A5 @ F78E:02A5 (phys 0xF7B85, 51 B, 23 insns)
 * @calls inw(F7DE:000C)
 */
uint16_t sub_F78E_02A5(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF7DEU, 0x000CU); /* inw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x000CU); /* inw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_02D8 @ F78E:02D8 (phys 0xF7BB8, 55 B, 25 insns)
 * @calls outw(F7DE:0000)
 */
uint16_t sub_F78E_02D8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_030F @ F78E:030F (phys 0xF7BEF, 58 B, 26 insns)
 */
uint16_t sub_F78E_030F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_0333:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0333;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->dx = (uint16_t)(cmn_adc16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, (uint16_t)0x0050U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F78E_0349 @ F78E:0349 (phys 0xF7C29, 103 B, 41 insns)
 */
uint16_t sub_F78E_0349(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_0365:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0365;
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->dx = (uint16_t)(cmn_and16(cpu, cpu->dx, (uint16_t)0xFF0FU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->bx));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, cpu->cx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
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
    cpu->bx = (uint16_t)(cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cpu->bx = (uint16_t)(cmn_sbb16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(0x3100U))));
    cpu->di = (uint16_t)(cmn_sbb16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_F7C9_0000 @ F7C9:0000 (phys 0xF7C90, 9 B, 8 insns)
 */
uint16_t sub_F7C9_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F7C9_0009 @ F7C9:0009 (phys 0xF7C99, 23 B, 8 insns)
 */
uint16_t sub_F7C9_0009(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

