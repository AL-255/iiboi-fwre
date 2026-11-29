/**
 * @file hw_drivers.c
 * @brief Tektronix 11801 Executive Processor — Common Hardware Peripheral Drivers
 *        and Interrupt Service Routine Handlers.
 *
 * Covers:
 *   - GPIB IEEE-488 Controller (TI TMS9914A @ 0x4100..0x410E, INT 0x3A) — F523, F576
 *   - RS-232 Serial DUART (Signetics SCN2681 @ 0x4200..0x421E, INT 0x3C/0x3D) — F069:00C9, F4AC, F706
 *   - Front-Panel Rotary Encoders (VF4157RC SDI ASIC @ 0x2028..0x203C, INT 0x38/0x2C) — F736
 *   - Centronics Hardcopy Parallel Port (Intel 8255A PPI @ 0x6200..0x6206, INT 0x26) — F5CD
 *   - A15 MMU Gate Array U210 & A16 WCA (0x1000..0x1008, 0x1800..0x1980, INT 0x28/0x29/0x2A) — F1D1
 *   - Intel 8279 Front-Panel / 11x22 IR Touchscreen & 555+U212 Beeper (0x3300/0x3302/0x3400/0x3800, INT 0x24) — F5F3
 *   - Siemens SAB82258A ADMA Controller (0x0A00..0x0A22, INT 0x2E) — F78E
 *   - Intersil ICM7170 RTC (0x3700..0x3722, INT 0x3E) & SAR Temp Sensor (0x3900) — F74C, F76E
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
 * @brief front_panel_knob_isr @ F736:0000 (phys 0xF7360, 352 B) — Read 6-bit Gray/binary shaft encoders at 0x202C & 0x202E,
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
 * @brief centronics_tx_isr @ F5CD:0039 (phys 0xF5D09, 119 B) — Stream next hardcopy byte to Centronics port 0x6200.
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
 * @brief gpib_9914_isr @ F523:0157 (phys 0xF5387, 259 B) — TMS9914A GPIB Interrupt Handler.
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
 * 4. Intel 8279 Front-Panel / IR Touchscreen ISR (INT 0x24 / Master IR4 -> F5F3:0C1B)
 *    A10 U103 (0x3300/0x3302) + A14 U700B IRDIS(L) (0x3400).
 * ============================================================================ */
static uint16_t g_ipc_irq_pending;
static uint16_t g_ipc_task_qid;

/**
 * @brief ipc_master_isr @ F5F3:0C1B (phys 0xF6B4B, 83 B) — Mask Master IR4 (8279),
 *        acknowledge Master PIC, and wake Task T02 (F5F3:00C0) to read 8279 Sensor RAM.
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
 * 5. Intersil ICM7170 Real-Time Clock ISR (INT 0x3E / Slave2 IR6 -> F74C:00AD)
 *    A14 U614 (0x3700=1/100s, 0x3706=sec, 0x3720=ISR/Mask, 0x3722=Cmd).
 * ============================================================================ */
/**
 * @brief aux_status_isr @ F74C:00AD (phys 0xF756D, 371 B) — Decode latched ICM7170 RTC
 *        interrupt status bits at port 0x3720 (bit 1=1/100s, bit 3=1s) and post
 *        periodic time events to Bank 1 Executive event manager (AAE8:0040).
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
 * @brief wca_tick_50hz @ F1D1:07E2 (phys 0xF24F2, 182 B) — Called every 20 ms from INT 0x22 to decrement active WCA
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
 * Decompiled Common ROM Functions (108 functions)
 * Reconstructed from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief wca_init_irq_queue_a @ F1D1:0000 (phys 0xF1D10, 35 B, 16 insns)
 *        Create WCA driver interrupt signal queue A
 */
uint16_t wca_init_irq_queue_a(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x109EU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x109EU + 2U));
    acc = (uint16_t)ipc_create_signal_queue(0x0015U, mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x109AU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x109AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief wca_init_irq_queue_b @ F1D1:0023 (phys 0xF1D33, 35 B, 16 insns)
 *        Create WCA driver interrupt signal queue B
 */
uint16_t wca_init_irq_queue_b(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x109EU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x109EU + 2U));
    acc = (uint16_t)ipc_create_signal_queue(0x0016U, mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief wca_irq_mask_disable @ F1D1:0046 (phys 0xF1D56, 38 B, 16 insns)
 *        Atomically disable WCA hardware interrupt mask
 */
uint16_t wca_irq_mask_disable(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    int_enable();
L_0016:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(2U)) { goto L_0016; }
    return acc;
}

/**
 * @brief wca_irq_mask_enable @ F1D1:006C (phys 0xF1D7C, 31 B, 14 insns)
 *        Atomically enable WCA hardware interrupt mask
 */
uint16_t wca_irq_mask_enable(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A6U + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_0016; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
L_0016:
    int_enable();
    return acc;
}

/**
 * @brief wca_hw_write_fifo_regs @ F1D1:008B (phys 0xF1D9B, 82 B, 36 insns)
 *        Write WCA FIFO address/length/control registers (0x1000..0x1008)
 */
uint16_t wca_hw_write_fifo_regs(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    bool carry_flag = false;
    (void)slot_a;
    (void)slot_b;
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(data - data);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10AEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AEU + 2U));
    dst = (uint16_t)(arg_b);
    dst = (uint16_t)(dst - mem_read16(seg_ds, src));
    acc = (uint16_t)(dst);
    data = (uint16_t)(data - data);
    cnt = (uint16_t)(4U);
L_0024:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0024; }
    acc = (uint16_t)(acc + slot_d);
    data = (uint16_t)(data + slot_c + (uint16_t)carry_flag);
    cnt = (uint16_t)(0x000AU);
L_0033:
    data = (uint16_t)(data >> (1U & 0x1FU));
    acc = (uint16_t)(rotr16(acc, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0033; }
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    outw(IO_WCA_CMD_REG, acc);
    return acc;
}

/**
 * @brief wca_hw_reset_channel @ F1D1:00DD (phys 0xF1DED, 27 B, 13 insns)
 *        Reset WCA acquisition channel registers via FIFO write helper
 */
uint16_t wca_hw_reset_channel(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    acc = (uint16_t)wca_hw_write_fifo_regs(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    return acc;
}

/**
 * @brief wca_irq0_handler @ F1D1:00F8 (phys 0xF1E08, 1076 B, 348 insns)
 *        WCA DMA/waveform completion interrupt handler (INT 0x28)
 */
uint16_t wca_irq0_handler(void)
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
    uint16_t slot_d = 0U;
    bool carry_flag = false;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - 2U);
    if ((uint16_t)(acc) <= (uint16_t)(5U)) { goto L_001A; }
    goto L_0197;
L_001A:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write16(seg_ds, (uint16_t)(base - 0x70FEU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base - 0x70FEU)) + cnt));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ds, (uint16_t)(base + src + 1U))));
    acc = (uint16_t)(acc - 0x8602U - (uint16_t)carry_flag);
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + mem_read8(seg_ds, 0x3EC5U)));
    rep_stosb_far(seg_es, &dst, lo8(acc), &cnt, false);
    base = set_hi8(base, (uint8_t)(hi8(base) + lo8(acc) + (uint16_t)carry_flag));
    acc = (uint16_t)(acc + 3U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10C6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10C6U + 2U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10C2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10C2U + 2U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10BEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10BEU + 2U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10BAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10BAU + 2U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B6U + 2U));
    acc = (uint16_t)wca_ring_dequeue_desc(0x0200U, mem_read16(seg_ds, dst), mem_read16(seg_ds, dst), mem_read16(seg_ds, dst), mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), mem_read16(seg_ds, dst));
L_006A:
    acc = (uint16_t)(1U);
    goto L_042E;
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) == (uint16_t)(0U)) { goto L_0089; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(6U));
    goto L_006A;
L_0089:
    src = (uint16_t)(1U);
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0xF00BU)) { goto L_00D2; }
    acc = (uint16_t)isr_pic_send_eoi();
    src = (uint16_t)(src - src);
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), acc, mem_read16(seg_ds, (uint16_t)(dst + 2U)), 0x001CU, acc);
    if ((acc) != 0U) { goto L_00D2; }
    fatal_panic_vector();
L_00D2:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    if ((uint16_t)(acc) == (uint16_t)(0xF00AU)) { goto L_00E5; }
    goto L_019A;
L_00E5:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_00FD; }
    goto L_019A;
L_00FD:
    if ((src) == 0U) { goto L_0108; }
    acc = (uint16_t)isr_pic_send_eoi();
    src = (uint16_t)(src - src);
L_0108:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D2U + 2U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank1_wca_dma_complete_cb(acc, mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    goto L_019A;
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0xF00BU)) { goto L_016E; }
    acc = (uint16_t)isr_pic_send_eoi();
    src = (uint16_t)(src - src);
    acc = (uint16_t)(acc - acc);
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 0x000EU);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), acc, mem_read16(seg_ds, (uint16_t)(dst + 2U)), acc, acc);
    if ((acc) != 0U) { goto L_0173; }
L_016E:
    fatal_panic_vector();
L_0173:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    if ((uint16_t)(acc) != (uint16_t)(0xF00AU)) { goto L_019A; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_019A;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0197:
    src = (uint16_t)(1U);
L_019A:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10DAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10DAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_01EA; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(5U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10DAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10DAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(0x0400U);
L_01DC:
    acc = (uint16_t)wca_ring_dequeue_desc(acc, 0U, 0U, 0U, 0U, 0U, 0U);
L_01E5:
    acc = (uint16_t)(src);
    goto L_042E;
L_01EA:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10DEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10DEU + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_021A; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(4U));
    if ((src) == 0U) { goto L_0208; }
    acc = (uint16_t)isr_pic_send_eoi();
L_0208:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A2U + 2U));
L_020D:
    vrtx_qsignal(mem_read16(seg_ds, dst));
    goto L_042C;
L_021A:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10EAU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10ECU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0286; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) { goto L_0286; }
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10F2U));
    seg_es = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0xF00AU)) { goto L_0286; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0286; }
    goto L_041E;
L_0286:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0293; }
    goto L_039F;
L_0293:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10F6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10F6U + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) > (int16_t)(0U)) { goto L_02A0; }
    goto L_039F;
L_02A0:
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_02AF; }
    goto L_0385;
L_02AF:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 14U)));
    slot_b = (uint16_t)(acc);
    if ((uint16_t)(slot_b) != (uint16_t)(1U)) { goto L_0312; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    slot_d = (uint16_t)(dst);
    slot_c = (uint16_t)(seg_ds);
    mem_write16(seg_ds, dst, (uint16_t)(0xF004U));
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc + 4U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 0x0012U);
    acc = (uint16_t)wca_ring_enqueue_desc(acc, mem_read16(seg_ds, (uint16_t)(dst + 2U)), acc, slot_c, slot_a);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_0351;
L_0312:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(7U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    slot_a = (uint16_t)(slot_a + 6U);
    if ((int16_t)(slot_a) <= (int16_t)(0x0044U)) { goto L_0351; }
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(0xF00AU);
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_0351:
    if ((int16_t)(slot_a) > (int16_t)(0x000EU)) { goto L_035B; }
    acc = (uint16_t)(acc - acc);
    goto L_0361;
L_035B:
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 0x000EU);
L_0361:
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc + 0x0010U);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(0x0200U);
    goto L_01DC;
L_0385:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    if ((src) == 0U) { goto L_0397; }
    acc = (uint16_t)isr_pic_send_eoi();
L_0397:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x109AU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x109AU + 2U));
    goto L_020D;
L_039F:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10EAU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10ECU));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_03C8; }
    goto L_01E5;
L_03C8:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_03D7; }
    goto L_01E5;
L_03D7:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0411; }
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10F2U));
    seg_es = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xF00AU)) { goto L_0411; }
    goto L_01E5;
L_0411:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_041E; }
    goto L_01E5;
L_041E:
    if ((src) == 0U) { goto L_0427; }
    acc = (uint16_t)isr_pic_send_eoi();
L_0427:
    acc = (uint16_t)wca_process_dma_completion();
L_042C:
    acc = (uint16_t)(acc - acc);
L_042E:
    return acc;
}

/**
 * @brief wca_process_dma_completion @ F1D1:052C (phys 0xF223C, 328 B, 112 insns)
 *        Process completed WCA DMA transfer and update dwell state
 */
uint16_t wca_process_dma_completion(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_b;
    slot_a = (uint16_t)(0xFFFFU);
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_005C; }
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10F2U));
    seg_es = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xF00AU)) { goto L_004C; }
    acc = (uint16_t)(1U);
    goto L_004E;
L_004C:
    acc = (uint16_t)(acc - acc);
L_004E:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((acc) == 0U) { goto L_005C; }
    slot_a = (uint16_t)(src);
L_005C:
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF1D1U, 0x1102U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xF1D1U, 0x10FEU));
    data = (uint16_t)(mem_read16(0xF1D1U, 0x1100U));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    base = (uint16_t)(slot_c);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10BEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10BEU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 0x10U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B6U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 10U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10BAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10BAU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 12U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10C2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10C2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10C6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10C6U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 8U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10F2U));
    seg_es = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 0x0010U);
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10F2U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)wca_ring_dequeue_desc(0x0200U, acc, 1U, acc, mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), acc);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x12U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_011A; }
    acc = (uint16_t)bank1_wca_dma_complete_cb(0U, 0U);
    goto L_012F;
L_011A:
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xF1D1U, 0x10EAU));
    acc = (uint16_t)wca_update_dwell_counter(acc);
L_012F:
    stk_sp = (uint16_t)(stk_sp + 4U);
    if ((uint16_t)(slot_a) == (uint16_t)(0xFFFFU)) { goto L_0142; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D2U + 2U));
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_0142:
    return acc;
}

/**
 * @brief wca_irq2_handler @ F1D1:0674 (phys 0xF2384, 100 B, 39 insns)
 *        WCA fast status interrupt handler (INT 0x2A)
 */
uint16_t wca_irq2_handler(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0039; }
    mem_write16(seg_ds, dst, (uint16_t)(5U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
L_001C:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)wca_ring_dequeue_desc(0x0400U, acc, 1U, acc, mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), 0U);
    goto L_0060;
L_0039:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(6U)) { goto L_0057; }
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1104U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1104U + 2U));
    goto L_001C;
L_0057:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10DAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10DAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_0060:
    return acc;
}

/**
 * @brief wca_irq1_handler @ F1D1:06D8 (phys 0xF23E8, 266 B, 111 insns)
 *        WCA acquisition event interrupt handler (INT 0x29)
 */
uint16_t wca_irq1_handler(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    src = (uint16_t)(acc);
    if ((int16_t)(acc) >= 0) { goto L_003A; }
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    acc = (uint16_t)(acc - 0x0015U);
    if ((uint16_t)(acc) > (uint16_t)(4U)) { goto L_0034; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    return acc;
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + 0x98U));
    acc = mem_read16(seg_ds, src); src = (uint16_t)(src + 2U);
L_0034:
    acc = (uint16_t)(src);
    acc = (uint16_t)(0U - acc);
    src = (uint16_t)(acc);
L_003A:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), acc, mem_read16(seg_ds, (uint16_t)(dst + 2U)), acc, acc);
    if ((acc) == 0U) { goto L_0069; }
    goto L_0106;
L_0069:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) >= (int16_t)(0U)) { goto L_00A1; }
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    acc = (uint16_t)(acc - 0x0015U);
    if ((uint16_t)(acc) > (uint16_t)(0x000AU)) { goto L_00A1; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    if ((int16_t)(acc) >= 0) { goto L_0096; }
L_0096:
    if (true) { goto L_00A8; }
L_00A1:
    fatal_panic_vector();
    goto L_0106;
L_00A8:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    acc = (uint16_t)bank1_wca_acq_event_a(acc, mem_read16(seg_ds, (uint16_t)(dst + 2U)));
L_00BB:
    stk_sp = (uint16_t)(stk_sp + 4U);
    goto L_0106;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    acc = (uint16_t)bank1_wca_acq_event_b();
    goto L_00BB;
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)bank1_wca_acq_event_c(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    goto L_0106;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    acc = (uint16_t)banked_svc_helper_am();
    goto L_00BB;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1108U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1108U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
L_0106:
    return acc;
}

/**
 * @brief wca_copy_wave_segment @ F1D1:0898 (phys 0xF25A8, 259 B, 87 insns)
 *        Copy waveform sample segment from WCA buffer
 */
uint16_t wca_copy_wave_segment(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    (void)slot_a;
    (void)slot_b;
    (void)slot_d;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_a = (uint16_t)(acc);
    arg_c = (uint16_t)(arg_c + 1U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0059; }
    mem_write16(seg_ds, dst, (uint16_t)(7U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10F6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10F6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1110U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1110U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xF004U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0U));
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(0xF00BU));
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(0xF004U));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(0x0025U));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(1U));
    goto L_00A3;
L_0059:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1110U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1110U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0094; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(7U)) { goto L_0082; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    seg_es = mem_read16(seg_ds, (uint16_t)(dst + 2U));
    acc = (uint16_t)(arg_c);
    acc = (uint16_t)(acc + mem_read16(seg_es, (uint16_t)(src + 2U)));
    if ((uint16_t)(acc) <= (uint16_t)(0x0088U)) { goto L_0087; }
L_0082:
    acc = (uint16_t)(1U);
    goto L_0089;
L_0087:
    acc = (uint16_t)(acc - acc);
L_0089:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1110U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1110U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((acc) == 0U) { goto L_0098; }
L_0094:
    acc = (uint16_t)(acc - acc);
    goto L_00FD;
L_0098:
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 14U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 14U)) + 1U));
L_00A3:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_e);
    acc = (uint16_t)(acc + 0x0010U);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)(arg_c);
    acc = (uint16_t)(acc - 1U);
    acc = (uint16_t)(slot_c);
    acc = (uint16_t)(acc + 2U);
    memcpy_far_words(acc, data, arg_a, arg_b, acc);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    seg_es = mem_read16(seg_ds, (uint16_t)(dst + 2U));
    acc = (uint16_t)(arg_c);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_es, (uint16_t)(src + 2U), (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 2U)) + acc));
    acc = (uint16_t)(1U);
L_00FD:
    return acc;
}

/**
 * @brief wca_ipc_submit_wave_req @ F1D1:099B (phys 0xF26AB, 256 B, 88 insns)
 *        Submit WCA waveform transfer request with interrupt protection
 */
uint16_t wca_ipc_submit_wave_req(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)int_disable();
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_0024; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_006E; }
L_0024:
    if ((uint16_t)(arg_e) != (uint16_t)(0xF00CU)) { goto L_004E; }
    acc = (uint16_t)wca_copy_wave_segment(arg_a, arg_b, arg_c);
    if ((acc) == 0U) { goto L_004E; }
    int_restore(slot_a);
    goto L_00FA;
L_004E:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10F6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10F6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    int_restore(slot_a);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x109AU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x109AU + 2U));
    vrtx_qwait(0U);
    goto L_007F;
L_006E:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    int_restore(slot_a);
L_007F:
    stk_sp = (uint16_t)(stk_sp + 2U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    acc = (uint16_t)(arg_d);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    memcpy_far_words(acc, mem_read16(seg_ds, (uint16_t)(dst + 2U)), arg_a, arg_b, arg_c);
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(arg_e);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((int16_t)(arg_c) > (int16_t)(0x000EU)) { goto L_00C2; }
    acc = (uint16_t)(acc - acc);
    goto L_00C8;
L_00C2:
    acc = (uint16_t)(arg_c);
    acc = (uint16_t)(acc - 0x000EU);
L_00C8:
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 0x0010U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)wca_ring_dequeue_desc(0x0200U, acc, 1U, acc, mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), acc);
L_00FA:
    return acc;
}

/**
 * @brief wca_ipc_wait_transfer_done @ F1D1:0A9B (phys 0xF27AB, 201 B, 70 insns)
 *        Wait for WCA ring transfer completion via VRTX queue
 */
uint16_t wca_ipc_wait_transfer_done(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)int_disable();
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0036; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10DEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10DEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    int_restore(acc);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A2U + 2U));
    vrtx_qwait(0U);
    goto L_0047;
L_0036:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(4U));
    int_restore(slot_a);
L_0047:
    stk_sp = (uint16_t)(stk_sp + 2U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 4U);
    acc = (uint16_t)wca_ring_enqueue_desc(arg_a, arg_b, acc, mem_read16(seg_ds, (uint16_t)(dst + 2U)), arg_c);
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(arg_d);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((int16_t)(arg_c) > (int16_t)(8U)) { goto L_0083; }
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0U));
    goto L_0094;
L_0083:
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(arg_c);
    acc = (uint16_t)(acc - 8U);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
L_0094:
    src = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 0x000AU);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)wca_ring_dequeue_desc(0x0800U, acc, 1U, acc, mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), acc);
    return acc;
}

/**
 * @brief wca_update_dwell_counter @ F1D1:0B64 (phys 0xF2874, 72 B, 31 insns)
 *        Update WCA acquisition dwell counter and status flags
 */
uint16_t wca_update_dwell_counter(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    base = (uint16_t)(mem_read16(0xF1D1U, 0x110CU));
    seg_es = mem_read16(0xF1D1U, (uint16_t)(0x110CU + 2U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1114U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1114U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - mem_read16(seg_es, base));
    src = (uint16_t)(acc);
    if ((int16_t)(src) <= 0) { goto L_0028; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(src));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x110CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x110CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + src));
    goto L_002F;
L_0028:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_002F:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    cnt = (uint16_t)(mem_read16(seg_ds, dst));
    cnt = (uint16_t)(cnt + 1U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 1U);
    if ((int16_t)(cnt) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(cnt)); data = (uint16_t)(num % (int16_t)(cnt)); }
    mem_write16(seg_ds, dst, (uint16_t)(data));
    return acc;
}

/**
 * @brief wca_set_acq_window_regs @ F1D1:0BAC (phys 0xF28BC, 252 B, 83 insns)
 *        Atomically configure WCA acquisition window parameters
 */
uint16_t wca_set_acq_window_regs(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    (void)data;
    acc = (uint16_t)int_disable();
    slot_a = (uint16_t)(acc);
    src = (uint16_t)(src - src);
L_0010:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    if ((int16_t)(src) > (int16_t)(mem_read16(seg_ds, dst))) { goto L_0042; }
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(arg_a)) { goto L_003F; }
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1118U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1118U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(src));
    goto L_00EB;
L_003F:
    src = (uint16_t)(src + 1U);
    goto L_0010;
L_0042:
    base = (uint16_t)(arg_a);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10F2U));
    seg_es = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(arg_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    dst = (uint16_t)(mem_read16(seg_ds, base));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10EAU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10ECU));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x111CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x111CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    src = (uint16_t)(src - src);
L_0098:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    if ((int16_t)(src) > (int16_t)(mem_read16(seg_ds, dst))) { goto L_00D6; }
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF1D1U, 0x1102U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10FEU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x1100U));
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 12U)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xF1D1U, (uint16_t)(dst + 0x1128U)));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x111CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x111CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + acc));
    src = (uint16_t)(src + 1U);
    goto L_0098;
L_00D6:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x111CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x111CU + 2U));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base << (1U & 0x1FU));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1114U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1114U + 2U));
    acc = (uint16_t)(mem_read16(0xF1D1U, (uint16_t)(base + 0x1152U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_00EB:
    int_restore(slot_a);
    return acc;
}

/**
 * @brief wca_config_compressor_regs @ F1D1:0CA8 (phys 0xF29B8, 373 B, 124 insns)
 *        Atomically configure WCA adder/compressor registers
 */
uint16_t wca_config_compressor_regs(uint16_t arg_a)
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
    acc = (uint16_t)int_disable();
    slot_a = (uint16_t)(acc);
    src = (uint16_t)(src - src);
L_0012:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    if ((int16_t)(src) <= (int16_t)(mem_read16(seg_ds, base))) { goto L_001E; }
    goto L_00E5;
L_001E:
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    if ((uint16_t)(acc) == (uint16_t)(arg_a)) { goto L_0036; }
    goto L_00E1;
L_0036:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    if ((uint16_t)(src) == (uint16_t)(mem_read16(seg_ds, base))) { goto L_00B0; }
    base = (uint16_t)(src);
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xF1D1U, 0x10EAU));
    data = (uint16_t)(mem_read16(0xF1D1U, 0x10ECU));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    base = (uint16_t)(arg_a);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10EAU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10ECU));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    base = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) + acc));
    dst = (uint16_t)(src);
L_007A:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    if ((int16_t)(dst) >= (int16_t)(mem_read16(seg_ds, base))) { goto L_00D1; }
    acc = (uint16_t)(dst);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xF1D1U, 0x10E6U));
    data = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    base = (uint16_t)(dst);
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    base = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    mem_write16(seg_ds, base, (uint16_t)(acc));
    dst = (uint16_t)(dst + 1U);
    goto L_007A;
L_00B0:
    base = (uint16_t)(arg_a);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10EAU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10ECU));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    base = (uint16_t)(mem_read16(0xF1D1U, 0x110CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x110CU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) - acc));
    if ((int16_t)(mem_read16(seg_ds, base)) >= (int16_t)(0U)) { goto L_00D1; }
    mem_write16(seg_ds, base, (uint16_t)(0U));
L_00D1:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) - 1U));
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    mem_write16(seg_ds, base, (uint16_t)(0U));
L_00E1:
    src = (uint16_t)(src + 1U);
    goto L_0012;
L_00E5:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10D2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D2U + 2U));
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_ds, base))) { goto L_00F5; }
    mem_write16(seg_ds, base, (uint16_t)(0xFFFFU));
L_00F5:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x111CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x111CU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(0U));
    src = (uint16_t)(src - src);
L_0100:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    if ((int16_t)(src) > (int16_t)(mem_read16(seg_ds, base))) { goto L_0147; }
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    slot_c = (uint16_t)(acc);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF1D1U, 0x1102U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    base = (uint16_t)(acc);
    base = (uint16_t)(base + mem_read16(0xF1D1U, 0x10FEU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x1100U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 12U)));
    slot_b = (uint16_t)(acc);
    base = (uint16_t)(slot_b);
    base = (uint16_t)(base << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xF1D1U, (uint16_t)(base + 0x1128U)));
    base = (uint16_t)(mem_read16(0xF1D1U, 0x111CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x111CU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) + acc));
    src = (uint16_t)(src + 1U);
    goto L_0100;
L_0147:
    base = (uint16_t)(mem_read16(0xF1D1U, 0x111CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x111CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    slot_b = (uint16_t)(acc);
    base = (uint16_t)(slot_b);
    base = (uint16_t)(base << (1U & 0x1FU));
    cnt = (uint16_t)(mem_read16(0xF1D1U, (uint16_t)(base + 0x1152U)));
    base = (uint16_t)(mem_read16(0xF1D1U, 0x1114U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1114U + 2U));
    acc = (uint16_t)(cnt);
    mem_write16(seg_ds, base, (uint16_t)(acc));
    int_restore(slot_a);
    return acc;
}

/**
 * @brief wca_get_status_word @ F1D1:0E1D (phys 0xF2B2D, 16 B, 10 insns)
 *        Return current WCA driver status word
 */
uint16_t wca_get_status_word(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1120U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1120U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    return acc;
}

/**
 * @brief wca_get_active_mask @ F1D1:0E2D (phys 0xF2B3D, 19 B, 11 insns)
 *        Return active WCA channel bitmask
 */
uint16_t wca_get_active_mask(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    (void)data;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1124U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1124U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    return acc;
}

/**
 * @brief wca_set_diag_flag @ F1D1:0E40 (phys 0xF2B50, 19 B, 11 insns)
 *        Set WCA diagnostic test flag
 */
uint16_t wca_set_diag_flag(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    (void)data;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    return acc;
}

/**
 * @brief wca_clear_diag_flag @ F1D1:0E53 (phys 0xF2B63, 19 B, 11 insns)
 *        Clear WCA diagnostic test flag
 */
uint16_t wca_clear_diag_flag(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    (void)data;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    return acc;
}

/**
 * @brief wca_driver_init @ F1D1:0E66 (phys 0xF2B76, 826 B, 286 insns)
 *        Initialize WCA acquisition driver, hardware registers, and buffers
 */
uint16_t wca_driver_init(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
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
    bool carry_flag = false;
    (void)slot_a;
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10AAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10AAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10D2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10D2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10DAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10DAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10F6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10F6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10DEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10DEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1108U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1108U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10A6U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10A6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1118U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1118U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    slot_d = (uint16_t)(0U);
L_0067:
    if ((int16_t)(slot_d) >= (int16_t)(8U)) { goto L_0098; }
    dst = (uint16_t)(slot_d);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10E6U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10E8U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(slot_d);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10EAU));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10ECU));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_0067;
L_0098:
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x110CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x110CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10EEU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10EEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10E2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10E2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x111CU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x111CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    src = (uint16_t)(src << (1U & 0x1FU));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1114U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1114U + 2U));
    acc = (uint16_t)(mem_read16(0xF1D1U, (uint16_t)(src + 0x1152U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1124U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1124U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1120U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1120U + 2U));
    acc = (uint16_t)(arg_c);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    slot_e = (uint16_t)(0x001AU);
    slot_d = (uint16_t)(0U);
L_00FC:
    if ((int16_t)(slot_d) < (int16_t)(8U)) { goto L_0105; }
    goto L_018A;
L_0105:
    dst = (uint16_t)(slot_d);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10F2U));
    seg_ds = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(slot_e);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    slot_c = (uint16_t)(slot_c + acc);
    acc = (uint16_t)(slot_d);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF1D1U, 0x1102U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    src = (uint16_t)(acc);
    src = (uint16_t)(src + mem_read16(0xF1D1U, 0x10FEU));
    seg_es = (uint16_t)(mem_read16(0xF1D1U, 0x1100U));
    dst = (uint16_t)(slot_d);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF1D1U, 0x10F2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 4U);
    mem_write16(seg_es, src, (uint16_t)(acc));
    mem_write16(seg_es, (uint16_t)(src + 2U), (uint16_t)(data));
    src = (uint16_t)(slot_d);
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src + mem_read16(0xF1D1U, 0x10F2U));
    seg_es = (uint16_t)(mem_read16(0xF1D1U, 0x10F4U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0U));
    src = (uint16_t)(slot_d);
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src + mem_read16(0xF1D1U, 0x10F2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xF006U));
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_00FC;
L_018A:
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10CAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10CAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)wca_hw_clear_all(mem_read16(seg_ds, dst), data, 0x0010U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x1104U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x1104U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)wca_hw_clear_all(arg_a, arg_b, 0x0600U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10B2U));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10B2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)wca_hw_clear_all(mem_read16(seg_ds, dst), data, 0x0080U);
    dst = (uint16_t)(mem_read16(0xF1D1U, 0x10FAU));
    seg_ds = mem_read16(0xF1D1U, (uint16_t)(0x10FAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)wca_hw_reset_channel();
    acc = inw(IO_WCA_IRQ_CTRL);
    acc = (uint16_t)(acc & 0x0080U);
    acc = (uint16_t)(acc | 0x007FU);
    slot_a = (uint16_t)(acc);
    outw(IO_WCA_IRQ_CTRL, acc);
    acc = (uint16_t)inb(IO_PIC_SLAVE1_DATA);
    acc = (uint16_t)(acc & 0x00F8U);
    slot_a = (uint16_t)(acc);
    outb(IO_PIC_SLAVE1_DATA, (uint8_t)(acc));
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) & lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    data = set_hi8(data, (uint8_t)(hi8(data) + lo8(cnt)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - stk_sp - (uint16_t)carry_flag));
    mem_write16(seg_ds, (uint16_t)(base + src + 0x1AU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)) + data));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) - lo8(acc) - (uint16_t)carry_flag));
    data = set_lo8(data, (uint8_t)(lo8(data) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    stk_sp = (uint16_t)(stk_sp - cnt - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc) + (uint16_t)carry_flag));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) - mem_read8(seg_ds, 0x5001U) - (uint16_t)carry_flag));
    data = set_lo8(data, (uint8_t)(lo8(data) - mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag));
    mem_write16(seg_ds, (uint16_t)(base + src + 0x1AU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)) + data));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + dst))));
    data = set_lo8(data, (uint8_t)(lo8(data) - mem_read8(seg_ds, src) - (uint16_t)carry_flag));
    mem_write16(seg_ds, (uint16_t)(base + src + 0x1AU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)) + data));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)));
    seg_es = mem_read16(seg_ds, (uint16_t)((uint16_t)(base + src) + 2U));
    base = set_lo8(base, (uint8_t)(lo8(base) - mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag));
    mem_write16(seg_ds, (uint16_t)(base + src + 0x1AU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)) + data));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(rotl8(mem_read8(seg_ds, (uint16_t)(base + src)), (uint8_t)(lo8(cnt)))));
    data = set_lo8(data, (uint8_t)(lo8(data) - mem_read8(seg_ds, 0x5001U) - (uint16_t)carry_flag));
    base = set_lo8(base, (uint8_t)(lo8(base) - mem_read8(seg_ds, 0x5001U) - (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, 0x5001U) - (uint16_t)carry_flag));
    base = set_lo8(base, (uint8_t)(lo8(base) - lo8(data) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    return 0U;
    mem_write16(seg_ds, (uint16_t)(base + src + 0x1AU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)) + data));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    base = set_lo8(base, (uint8_t)(lo8(base) - mem_read8(seg_ds, src) - (uint16_t)carry_flag));
    mem_write16(seg_ds, (uint16_t)(base + src + 0x1AU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)) + data));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(rotl8(mem_read8(seg_ds, (uint16_t)(base + src)), (uint8_t)(0x50U))));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U + (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    mem_write16(seg_ds, (uint16_t)(base + src + 0x1AU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)) + data));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 1U));
    base = set_lo8(base, (uint8_t)(lo8(base) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    (void)int_disable();
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) - hi8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1AU)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + 1U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + dst)) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(acc)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + lo8(acc)));
    mem_write8(seg_ds, 0x600U, (uint8_t)(mem_read8(seg_ds, 0x600U) + lo8(acc)));
    mem_write8(seg_ds, 0x600U, (uint8_t)(mem_read8(seg_ds, 0x600U) + lo8(acc)));
    mem_write8(seg_ds, 0x600U, (uint8_t)(mem_read8(seg_ds, 0x600U) + lo8(acc)));
    mem_write8(seg_ds, 0xFF00U, (uint8_t)(mem_read8(seg_ds, 0xFF00U) + lo8(acc)));
    return acc;
}

/**
 * @brief rs232_tx_kick_start @ F487:0000 (phys 0xF4870, 95 B, 34 insns)
 *        Atomically kick-start RS-232 DUART transmit interrupt
 */
uint16_t rs232_tx_kick_start(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF487U, 0x21AU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x21AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF487U, 0x21EU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x21EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xF487U, 0x226U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x226U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF487U, 0x222U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x222U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF487U, 0x22AU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x22AU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(1U)) { goto L_0046; }
    outb(IO_DUART_RHRA_THRA, (uint8_t)(0x0011U));
L_0046:
    outb(IO_DUART_OPR_SET, (uint8_t)(1U));
    int_enable();
    return acc;
}

/**
 * @brief rs232_tx_check_idle @ F487:005F (phys 0xF48CF, 37 B, 14 insns)
 *        Atomically check if RS-232 transmitter is idle
 */
uint16_t rs232_tx_check_idle(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF487U, 0x22EU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x22EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF487U, 0x232U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x232U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    int_enable();
    return acc;
}

/**
 * @brief rs232_hardcopy_tx_dispatch @ F487:0084 (phys 0xF48F4, 307 B, 102 insns)
 *        Dispatch RS-232 hardcopy output packet with IPC mutex
 */
uint16_t rs232_hardcopy_tx_dispatch(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
L_0008:
    src = (uint16_t)(mem_read16(0xF487U, 0x226U));
    seg_es = mem_read16(0xF487U, (uint16_t)(0x226U + 2U));
    dst = (uint16_t)(mem_read16(0xF487U, 0x222U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x222U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_007C; }
    acc = (uint16_t)comm_ipc_mutex_acquire(1U);
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xF487U, 0x236U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x236U + 2U));
    acc = (uint16_t)ipc_recv_msg(mem_read16(seg_ds, dst), slot_b, seg_ss, 2U, acc);
    if ((acc) == 0U) { goto L_005F; }
    acc = (uint16_t)bank0_hardcopy_tx_hook(1U);
    dst = (uint16_t)(mem_read16(0xF487U, 0x23AU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x23AU + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
L_005F:
    acc = (uint16_t)comm_ipc_mutex_wait(1U);
    dst = (uint16_t)(mem_read16(0xF487U, 0x23EU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x23EU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    goto L_0008;
L_007C:
    acc = (uint16_t)int_disable();
    acc = (uint16_t)crt_mul10_add_digit(mem_read16(0xF487U, 0x222U), mem_read16(0xF487U, 0x224U), 0x0400U, mem_read16(0xF487U, 0x242U), mem_read16(0xF487U, 0x244U));
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF487U, 0x21AU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x21AU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0125; }
    src = (uint16_t)(mem_read16(0xF487U, 0x226U));
    seg_es = mem_read16(0xF487U, (uint16_t)(0x226U + 2U));
    dst = (uint16_t)(mem_read16(0xF487U, 0x222U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x222U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - mem_read16(seg_es, src));
    acc = (uint16_t)(acc + 0x03FFU);
    acc = (uint16_t)(acc & 0x03FFU);
    if ((int16_t)(acc) < (int16_t)(0x0300U)) { goto L_0125; }
    dst = (uint16_t)(mem_read16(0xF487U, 0x21AU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x21AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF487U, 0x22AU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x22AU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(1U)) { goto L_0115; }
    acc = (uint16_t)inb(IO_DUART_SRA_CSRA);
    acc = (uint16_t)(acc & 0x000CU);
    if ((uint16_t)(acc) != (uint16_t)(0x000CU)) { goto L_010A; }
    outb(IO_DUART_RHRA_THRA, (uint8_t)(0x0011U));
    dst = (uint16_t)(mem_read16(0xF487U, 0x21EU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x21EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    goto L_0125;
L_010A:
    dst = (uint16_t)(mem_read16(0xF487U, 0x21EU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x21EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0011U));
    goto L_0125;
L_0115:
    outb(IO_DUART_OPR_SET, (uint8_t)(1U));
L_0125:
    int_enable();
    acc = (uint16_t)(slot_a);
    return acc;
}

/**
 * @brief rs232_tx_enable_irq @ F487:01B7 (phys 0xF4A27, 54 B, 21 insns)
 *        Atomically enable RS-232 DUART TX interrupt
 */
uint16_t rs232_tx_enable_irq(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF487U, 0x22EU));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x22EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0024; }
    outb(IO_DUART_ISR_IMR, (uint8_t)(3U));
L_0024:
    dst = (uint16_t)(mem_read16(0xF487U, 0x232U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x232U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    int_enable();
    return acc;
}

/**
 * @brief rs232_tx_flush_hw @ F487:01ED (phys 0xF4A5D, 99 B, 32 insns)
 *        Atomically flush RS-232 DUART TX holding register
 */
uint16_t rs232_tx_flush_hw(void)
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
    acc = (uint16_t)int_disable();
    outb(IO_DUART_ISR_IMR, (uint8_t)(2U));
    dst = (uint16_t)(mem_read16(0xF487U, 0x232U));
    seg_ds = mem_read16(0xF487U, (uint16_t)(0x232U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    int_enable();
    return acc;
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + 0xA1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xA1AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0x121AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x121AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0x141AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x141AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0xC1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xC1AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0x61AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x61AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0x81AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x81AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0x61AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x61AU)) + hi8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xDAU));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src + 0x1AU)));
    rep_stosw_far(seg_es, &dst, acc, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + 0x161AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x161AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base - 0xE6U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base - 0xE6U)) + hi8(cnt)));
    return acc;
}

/**
 * @brief duart_stub_a @ F4AC:0000 (phys 0xF4AC0, 9 B, 8 insns)
 *        SCN2681 DUART no-op callback stub A
 */
uint16_t duart_stub_a(void)
{
    uint16_t acc = 0U;
    return acc;
}

/**
 * @brief duart_stub_b @ F4AC:0009 (phys 0xF4AC9, 9 B, 8 insns)
 *        SCN2681 DUART no-op callback stub B
 */
uint16_t duart_stub_b(void)
{
    uint16_t acc = 0U;
    return acc;
}

/**
 * @brief duart_hw_configure @ F4AC:0012 (phys 0xF4AD2, 244 B, 96 insns)
 *        Configure SCN2681 RS-232 DUART mode, baud, and interrupt registers
 */
uint16_t duart_hw_configure(void)
{
    uint16_t acc = 0U;
    outb(IO_DUART_CRA, (uint8_t)(0x002AU));
    outb(IO_DUART_CRA, (uint8_t)(0x003AU));
    outb(IO_DUART_CRA, (uint8_t)(0x004AU));
    outb(IO_DUART_CRA, (uint8_t)(0x001AU));
    outb(IO_DUART_MRA, (uint8_t)(0x0013U));
    outb(IO_DUART_MRA, (uint8_t)(7U));
    outb(IO_DUART_SRA_CSRA, (uint8_t)(0x00BBU));
    outb(IO_DUART_IPCR_ACR, (uint8_t)(0x00E7U));
    acc = (uint16_t)inb(IO_DUART_IPCR_ACR);
    outb(IO_DUART_ISR_IMR, (uint8_t)(2U));
    outb(IO_DUART_OPR_SET, (uint8_t)(5U));
    outb(IO_DUART_OPCR, (uint8_t)(4U));
    acc = (uint16_t)(acc - acc);
    outb(IO_DUART_CTU, (uint8_t)(acc));
    outb(IO_DUART_CTL, (uint8_t)(6U));
    outb(IO_DUART_CRA, (uint8_t)(5U));
    return acc;
}

/**
 * @brief duart_init_rx_queue @ F4AC:0106 (phys 0xF4BC6, 32 B, 16 insns)
 *        Create SCN2681 DUART RX signal queue
 */
uint16_t duart_init_rx_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x0021U, 1U);
    dst = (uint16_t)(mem_read16(0xF4ACU, 0x174U));
    seg_ds = mem_read16(0xF4ACU, (uint16_t)(0x174U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief duart_init_tx_queue @ F4AC:0126 (phys 0xF4BE6, 32 B, 16 insns)
 *        Create SCN2681 DUART TX signal queue
 */
uint16_t duart_init_tx_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x0022U, 1U);
    dst = (uint16_t)(mem_read16(0xF4ACU, 0x178U));
    seg_ds = mem_read16(0xF4ACU, (uint16_t)(0x178U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief duart_rs232_init @ F4AC:0146 (phys 0xF4C06, 74 B, 25 insns)
 *        Initialize SCN2681 RS-232 DUART driver (0x4200..0x421E)
 */
uint16_t duart_rs232_init(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    bool carry_flag = false;
    acc = (uint16_t)pic_mask_irq_line(0U, 0x0010U);
    acc = (uint16_t)duart_hw_configure();
    dst = (uint16_t)(mem_read16(0xF4ACU, 0x17CU));
    seg_ds = mem_read16(0xF4ACU, (uint16_t)(0x17CU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    dst = (uint16_t)(mem_read16(0xF4ACU, 0x180U));
    seg_ds = mem_read16(0xF4ACU, (uint16_t)(0x180U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + 0xC1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xC1AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0xE1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xE1AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base - 0xE6U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base - 0xE6U)) + hi8(cnt)));
    return acc;
}

/**
 * @brief duart_set_line_params @ F4C5:0000 (phys 0xF4C50, 150 B, 61 insns)
 *        Configure SCN2681 DUART baud rate, parity, and stop bits
 */
uint16_t duart_set_line_params(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    bool carry_flag = false;
    acc = (uint16_t)(arg_a);
    base = (uint16_t)(0x001AU);
    cnt = (uint16_t)(9U);
L_000F:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_000F; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xF4C5U, base))) { goto L_006A; }
    return acc;
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x2C00U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x2C00U)) + lo8(data)));
    mem_write16(seg_ds, (uint16_t)(base + src + 2U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 2U)) + base));
    acc = set_lo8(acc, (uint8_t)(4U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src + 0x25U)) + (uint16_t)carry_flag));
    base = (uint16_t)(base - 1U);
    acc = (uint16_t)(acc + 1U);
    mem_write8(seg_ss, frame_bp, (uint8_t)(mem_read8(seg_ss, frame_bp) + lo8(acc)));
    stk_sp = (uint16_t)(stk_sp - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(data)));
    mem_write8(seg_ss, frame_bp, (uint8_t)(mem_read8(seg_ss, frame_bp) + lo8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + hi8(cnt)));
    slot_a = set_lo8(slot_a, (uint8_t)(0x11U));
    goto L_0074;
    slot_a = set_lo8(slot_a, (uint8_t)(0x33U));
    goto L_0074;
    slot_a = set_lo8(slot_a, (uint8_t)(0x44U));
    goto L_0074;
    slot_a = set_lo8(slot_a, (uint8_t)(0x55U));
    goto L_0074;
    slot_a = set_lo8(slot_a, (uint8_t)(0x66U));
    goto L_0074;
    slot_a = set_lo8(slot_a, (uint8_t)(0x88U));
    goto L_0074;
    slot_a = set_lo8(slot_a, (uint8_t)(0x99U));
    goto L_0074;
L_006A:
    slot_a = set_lo8(slot_a, (uint8_t)(0xBBU));
    goto L_0074;
    slot_a = set_lo8(slot_a, (uint8_t)(0xCCU));
L_0074:
    acc = (uint16_t)int_disable();
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    outb(IO_DUART_SRA_CSRA, (uint8_t)(acc));
    int_enable();
    return acc;
}

/**
 * @brief duart_set_rts_dtr @ F4C5:0096 (phys 0xF4CE6, 116 B, 46 insns)
 *        Assert/deassert SCN2681 DUART RTS/DTR modem control lines
 */
uint16_t duart_set_rts_dtr(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)int_disable();
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    src = (uint16_t)(arg_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF4C5U, (uint16_t)(src + 0x430U))));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    dst = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    acc = (uint16_t)(acc & 0x00F0U);
    acc = (uint16_t)(acc | dst);
    slot_b = set_lo8(slot_b, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    if ((uint8_t)(lo8(acc)) == (uint8_t)(lo8(slot_b))) { goto L_0069; }
    acc = set_lo8(acc, (uint8_t)(lo8(slot_b)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    outb(IO_DUART_MRA, (uint8_t)(acc));
L_0069:
    int_enable();
    return acc;
}

/**
 * @brief duart_read_modem_status @ F4C5:010A (phys 0xF4D5A, 122 B, 48 insns)
 *        Read SCN2681 DUART input port / CTS / DCD status
 */
uint16_t duart_read_modem_status(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)int_disable();
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    src = (uint16_t)(arg_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF4C5U, (uint16_t)(src + 0x434U))));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    dst = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    acc = (uint16_t)(acc & 0x00E3U);
    acc = (uint16_t)(acc | dst);
    slot_b = set_lo8(slot_b, (uint8_t)(lo8(acc)));
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_b)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    outb(IO_DUART_MRA, (uint8_t)(acc));
    acc = (uint16_t)(arg_a);
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x41CU));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x41CU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    int_enable();
    return acc;
}

/**
 * @brief duart_rs232_isr_handler @ F4C5:0184 (phys 0xF4DD4, 700 B, 246 insns)
 *        SCN2681 RS-232 DUART RX/TX/error interrupt handler (INT 0x3C)
 */
uint16_t duart_rs232_isr_handler(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)int_disable();
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) <= (uint16_t)(2U)) { goto L_0016; }
    goto L_028D;
L_0016:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    base = set_lo8(base, (uint8_t)(lo8(base) + mem_read8(seg_ds, (uint16_t)(base + src + 3U))));
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x420U));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x420U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x424U));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x424U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x428U));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x428U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x42CU));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x42CU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(2U)) { goto L_004D; }
    goto L_00DF;
L_004D:
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = (uint16_t)(acc & 0xFFEFU);
    outb(IO_DUART_MRA, (uint8_t)(acc));
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = (uint16_t)(acc & 0xFF7FU);
    outb(IO_DUART_MRA, (uint8_t)(acc));
    outb(IO_DUART_OPR_SET, (uint8_t)(1U));
L_00DF:
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x42CU));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x42CU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    goto L_028D;
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x42CU));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x42CU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(2U)) { goto L_0133; }
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = (uint16_t)(acc & 0xFFEFU);
    outb(IO_DUART_MRA, (uint8_t)(acc));
L_0133:
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x420U));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x420U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_016C; }
    acc = (uint16_t)inb(IO_DUART_SRA_CSRA);
    acc = (uint16_t)(acc & 0x000CU);
    if ((uint16_t)(acc) != (uint16_t)(0x000CU)) { goto L_0163; }
    outb(IO_DUART_RHRA_THRA, (uint8_t)(0x0013U));
    goto L_016C;
L_0163:
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x428U));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x428U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0013U));
L_016C:
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x42CU));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x42CU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(2U)) { goto L_01C9; }
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = (uint16_t)(acc & 0xFF7FU);
    outb(IO_DUART_MRA, (uint8_t)(acc));
    outb(IO_DUART_OPR_SET, (uint8_t)(1U));
L_01C9:
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x42CU));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x42CU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(1U));
    goto L_028D;
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = (uint16_t)(acc | 0x0010U);
    outb(IO_DUART_MRA, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x428U));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x428U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = (uint16_t)inb(IO_DUART_MRA);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    outb(IO_DUART_CRA, (uint8_t)(0x0010U));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = (uint16_t)(acc | 0x0080U);
    outb(IO_DUART_MRA, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x420U));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x420U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0275; }
    acc = (uint16_t)(0x421EU);
    goto L_027C;
L_0275:
    acc = (uint16_t)(0x421CU);
L_027C:
    outb(acc, (uint8_t)(0U));
    dst = (uint16_t)(mem_read16(0xF4C5U, 0x42CU));
    seg_ds = mem_read16(0xF4C5U, (uint16_t)(0x42CU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(2U));
L_028D:
    int_enable();
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + 0x41AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x41AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0x61AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x61AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0xA1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xA1AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0xC1AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xC1AU)) + hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0x71AU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x71AU)) + hi8(cnt)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) | lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(data)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief gpib_hw_set_aux_cmd @ F509:0000 (phys 0xF5090, 57 B, 22 insns)
 *        Atomically issue TMS9914A GPIB auxiliary command
 */
uint16_t gpib_hw_set_aux_cmd(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF509U, 0x180U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x180U + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF509U, 0x180U));
    seg_es = mem_read16(0xF509U, (uint16_t)(0x180U + 2U));
    dst = (uint16_t)(mem_read16(0xF509U, 0x184U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x184U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc | mem_read16(seg_es, src));
    outb(IO_GPIB_ADR, (uint8_t)(acc));
    int_enable();
    return acc;
}

/**
 * @brief gpib_hw_configure_addr @ F509:0039 (phys 0xF50C9, 242 B, 80 insns)
 *        Atomically configure TMS9914A GPIB primary address & modes
 */
uint16_t gpib_hw_configure_addr(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    if ((uint16_t)(arg_a) != (uint16_t)(0x0060U)) { goto L_0015; }
    acc = (uint16_t)(0x0080U);
    goto L_0023;
L_0015:
    dst = (uint16_t)(mem_read16(0xF509U, 0x184U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x184U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0060U)) { goto L_0030; }
    acc = (uint16_t)(acc - acc);
L_0023:
    outb(IO_GPIB_AUXCR, (uint8_t)(acc));
L_0030:
    dst = (uint16_t)(mem_read16(0xF509U, 0x180U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x180U + 2U));
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc | mem_read16(seg_ds, dst));
    outb(IO_GPIB_ADR, (uint8_t)(acc));
    if ((uint16_t)(arg_a) != (uint16_t)(0x0040U)) { goto L_007E; }
    dst = (uint16_t)(mem_read16(0xF509U, 0x188U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x188U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    outb(IO_GPIB_AUXCR, (uint8_t)(0x008AU));
    dst = (uint16_t)(mem_read16(0xF509U, 0x18CU));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x18CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) | 1U));
    dst = (uint16_t)(mem_read16(0xF509U, 0x190U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x190U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) & 0xFFFBU));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) | 1U));
    goto L_00B9;
L_007E:
    dst = (uint16_t)(mem_read16(0xF509U, 0x184U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x184U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0040U)) { goto L_00DF; }
    dst = (uint16_t)(mem_read16(0xF509U, 0x188U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x188U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    outb(IO_GPIB_AUXCR, (uint8_t)(0x000AU));
    dst = (uint16_t)(mem_read16(0xF509U, 0x18CU));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x18CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) & 0xFFFEU));
    dst = (uint16_t)(mem_read16(0xF509U, 0x190U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x190U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) | 4U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) & 0xFFFEU));
L_00B9:
    dst = (uint16_t)(mem_read16(0xF509U, 0x18CU));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x18CU + 2U));
    outb(IO_GPIB_ISR0, (uint8_t)(mem_read16(seg_ds, dst)));
    dst = (uint16_t)(mem_read16(0xF509U, 0x190U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x190U + 2U));
    outb(IO_GPIB_ISR1, (uint8_t)(mem_read16(seg_ds, dst)));
L_00DF:
    dst = (uint16_t)(mem_read16(0xF509U, 0x184U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x184U + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    int_enable();
    return acc;
}

/**
 * @brief gpib_hw_clear_interface @ F509:012B (phys 0xF51BB, 117 B, 45 insns)
 *        Atomically assert/release TMS9914A interface clear state
 */
uint16_t gpib_hw_clear_interface(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    bool carry_flag = false;
    acc = (uint16_t)int_disable();
    if ((uint16_t)(arg_a) != (uint16_t)(0U)) { goto L_0033; }
    outb(IO_GPIB_AUXCR, (uint8_t)(3U));
    dst = (uint16_t)(mem_read16(0xF509U, 0x194U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x194U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0043; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(2U);
    goto L_0036;
L_0033:
    acc = (uint16_t)(0x0083U);
L_0036:
    outb(IO_GPIB_AUXCR, (uint8_t)(acc));
L_0043:
    dst = (uint16_t)(mem_read16(0xF509U, 0x198U));
    seg_ds = mem_read16(0xF509U, (uint16_t)(0x198U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    int_enable();
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, 0x3100U) - (uint16_t)carry_flag);
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x1BU)) + lo8(data)));
    return acc;
}

/**
 * @brief gpib_9914_hw_reset @ F523:0000 (phys 0xF5230, 185 B, 71 insns)
 *        Reset and initialize TI TMS9914A GPIB controller registers
 */
uint16_t gpib_9914_hw_reset(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF523U, 0x4C6U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4C6U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_001F; }
    outb(IO_GPIB_AUXCR, (uint8_t)(0x0080U));
L_001F:
    dst = (uint16_t)(mem_read16(0xF523U, 0x4CAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4CAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_002E; }
    acc = (uint16_t)(0x0024U);
    goto L_0031;
L_002E:
    acc = (uint16_t)(0x0034U);
L_0031:
    dst = (uint16_t)(mem_read16(0xF523U, 0x4CEU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4CEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_GPIB_ISR0, (uint8_t)(acc));
    acc = (uint16_t)(0x000CU);
    dst = (uint16_t)(mem_read16(0xF523U, 0x4D2U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4D2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_GPIB_ISR1, (uint8_t)(acc));
    outb(IO_GPIB_AUXCR, (uint8_t)(0x0097U));
    outb(IO_GPIB_AUXCR, (uint8_t)(1U));
    outb(IO_GPIB_AUXCR, (uint8_t)(2U));
    outb(IO_GPIB_AUXCR, (uint8_t)(7U));
    dst = (uint16_t)(mem_read16(0xF523U, 0x4C6U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4C6U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_00B5; }
    acc = (uint16_t)(acc - acc);
    outb(IO_GPIB_AUXCR, (uint8_t)(acc));
L_00B5:
    return acc;
}

/**
 * @brief gpib_9914_set_talk_listen @ F523:00B9 (phys 0xF52E9, 57 B, 26 insns)
 *        Configure TMS9914A GPIB talk/listen state
 */
uint16_t gpib_9914_set_talk_listen(void)
{
    uint16_t acc = 0U;
    outb(IO_GPIB_AUXCR, (uint8_t)(1U));
    outb(IO_GPIB_AUXCR, (uint8_t)(2U));
    outb(IO_GPIB_AUXCR, (uint8_t)(7U));
    return acc;
}

/**
 * @brief gpib_init_rx_queue @ F523:00F2 (phys 0xF5322, 32 B, 16 insns)
 *        Create TMS9914A GPIB RX signal queue
 */
uint16_t gpib_init_rx_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x001DU, 1U);
    dst = (uint16_t)(mem_read16(0xF523U, 0x4D6U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4D6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief gpib_init_tx_queue @ F523:0112 (phys 0xF5342, 32 B, 16 insns)
 *        Create TMS9914A GPIB TX signal queue
 */
uint16_t gpib_init_tx_queue(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x001EU, 1U);
    dst = (uint16_t)(mem_read16(0xF523U, 0x4DAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4DAU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief gpib_9914_init @ F523:0132 (phys 0xF5362, 37 B, 14 insns)
 *        Initialize TMS9914A GPIB driver (0x4100..0x410E)
 */
uint16_t gpib_9914_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)dsy_ipc_hw_init();
    acc = (uint16_t)gpib_9914_hw_reset();
    dst = (uint16_t)(mem_read16(0xF523U, 0x4DEU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4DEU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF523U, 0x4E2U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4E2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    return acc;
}

/**
 * @brief gpib_9914_handle_rx_byte @ F523:025A (phys 0xF548A, 248 B, 84 insns)
 *        Read received byte from TMS9914A DIR and update RX buffer
 */
uint16_t gpib_9914_handle_rx_byte(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    base = (uint16_t)(mem_read16(0xF523U, 0x4EAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4EAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, base)) == (uint16_t)(0U)) { goto L_0020; }
    mem_write16(seg_ds, base, (uint16_t)(0U));
    base = (uint16_t)(mem_read16(0xF523U, 0x4EEU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4EEU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) + 1U));
    acc = (uint16_t)comm_rx_flow_ctrl_update();
L_0020:
    base = (uint16_t)(mem_read16(0xF523U, 0x4F6U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4F6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    slot_a = (uint16_t)(acc);
    base = (uint16_t)(mem_read16(0xF523U, 0x4F2U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4F2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    acc = (uint16_t)(acc - slot_a);
    acc = (uint16_t)(acc + 0x00FFU);
    acc = (uint16_t)(acc & 0x00FFU);
    dst = (uint16_t)(acc);
    if ((dst) != 0U) { goto L_0058; }
    base = (uint16_t)(mem_read16(0xF523U, 0x4FAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4FAU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(1U));
    base = (uint16_t)(mem_read16(0xF523U, 0x4FEU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4FEU + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, base, (uint16_t)(acc));
L_0053:
    acc = (uint16_t)(acc - acc);
    goto L_00F2;
L_0058:
    base = (uint16_t)(mem_read16(0xF523U, 0x4FAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4FAU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(0U));
    src = (uint16_t)(src - src);
    if ((uint16_t)(dst) != (uint16_t)(1U)) { goto L_0071; }
    base = (uint16_t)(mem_read16(0xF523U, 0x502U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x502U + 2U));
    mem_write16(seg_ds, base, (uint16_t)(1U));
L_0071:
    acc = (uint16_t)inb(IO_GPIB_DATA);
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    src = (uint16_t)(src | acc);
    if ((uint16_t)(arg_a) == (uint16_t)(0U)) { goto L_0094; }
    src = (uint16_t)(src | 0x8100U);
    base = (uint16_t)(mem_read16(0xF523U, 0x4EAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4EAU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(1U));
L_0094:
    acc = (uint16_t)ring_buf_check_full(src, mem_read16(0xF523U, 0x4F6U), mem_read16(0xF523U, 0x4F8U), 0x0100U, mem_read16(0xF523U, 0x506U), mem_read16(0xF523U, 0x508U));
    base = (uint16_t)(mem_read16(0xF523U, 0x50AU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x50AU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_00E6; }
    acc = (uint16_t)(src);
    cnt = (uint16_t)(acc);
    if ((uint8_t)(lo8(cnt)) != (uint8_t)(0x0AU)) { goto L_00D6; }
    base = (uint16_t)(mem_read16(0xF523U, 0x50EU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x50EU + 2U));
    mem_write16(seg_ds, base, (uint16_t)(1U));
    goto L_00E6;
L_00D6:
    outb(IO_GPIB_AUXCR, (uint8_t)(2U));
L_00E6:
    if ((uint16_t)(dst) == (uint16_t)(0x00FFU)) { goto L_00EF; }
    goto L_0053;
L_00EF:
    acc = (uint16_t)(1U);
L_00F2:
    return acc;
}

/**
 * @brief gpib_9914_handle_tx_byte @ F523:0352 (phys 0xF5582, 116 B, 44 insns)
 *        Write next transmit byte to TMS9914A CDOR register
 */
uint16_t gpib_9914_handle_tx_byte(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    dst = (uint16_t)(mem_read16(0xF523U, 0x512U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x512U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0070; }
    acc = (uint16_t)gpib_proto_push_rx_event();
    src = (uint16_t)(acc);
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_0026; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x516U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x516U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_0070;
L_0026:
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc & 0x8100U);
    if ((uint16_t)(acc) != (uint16_t)(0x8100U)) { goto L_005A; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x4DEU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4DEU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0040U)) { goto L_0041; }
    acc = (uint16_t)(1U);
    goto L_0043;
L_0041:
    acc = (uint16_t)(acc - acc);
L_0043:
    dst = (uint16_t)(mem_read16(0xF523U, 0x512U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x512U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_GPIB_AUXCR, (uint8_t)(8U));
L_005A:
    dst = (uint16_t)(mem_read16(0xF523U, 0x516U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x516U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    outb(IO_GPIB_DATA, (uint8_t)(src));
L_0070:
    return acc;
}

/**
 * @brief gpib_9914_handle_bus_event @ F523:03C6 (phys 0xF55F6, 213 B, 74 insns)
 *        Handle TMS9914A GPIB bus state change (GET/DCL/SDC/REN)
 */
uint16_t gpib_9914_handle_bus_event(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    dst = (uint16_t)(mem_read16(0xF523U, 0x4FAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4FAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_001C; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x51AU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x51AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_00CF;
L_001C:
    dst = (uint16_t)(mem_read16(0xF523U, 0x51AU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x51AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)inb(IO_GPIB_ADSR);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    if (((lo8(slot_a)) & (2U)) == 0U) { goto L_0084; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x512U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x512U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xF523U, 0x4CAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4CAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00B9; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x51EU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x51EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_006F; }
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    acc = (uint16_t)(0x0012U);
L_0060:
    outb(IO_DSY_IPC_CTRL, (uint8_t)(acc));
    goto L_00B9;
L_006F:
    dst = (uint16_t)(mem_read16(0xF523U, 0x51EU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x51EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(3U)) { goto L_00B9; }
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    acc = (uint16_t)(0x0011U);
    goto L_0060;
L_0084:
    if (((lo8(slot_a)) & (4U)) == 0U) { goto L_00B9; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x4CAU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4CAU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00B9; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x51EU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x51EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(2U)) { goto L_00B9; }
    outb(IO_DSY_IPC_CTRL, (uint8_t)(0x0014U));
    dst = (uint16_t)(mem_read16(0xF523U, 0x51EU));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x51EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(3U));
L_00B9:
    if ((uint16_t)(arg_a) != (uint16_t)(0U)) { goto L_00CF; }
    outb(IO_GPIB_AUXCR, (uint8_t)(1U));
L_00CF:
    return acc;
}

/**
 * @brief gpib_9914_poll_bus_status @ F523:049B (phys 0xF56CB, 149 B, 60 insns)
 *        Poll TMS9914A address and bus status registers
 */
uint16_t gpib_9914_poll_bus_status(void)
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
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    bool carry_flag = false;
    acc = (uint16_t)inb(IO_GPIB_ADSR);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    if (((lo8(slot_a)) & (2U)) != 0U) { goto L_0024; }
    dst = (uint16_t)(mem_read16(0xF523U, 0x4E6U));
    seg_ds = mem_read16(0xF523U, (uint16_t)(0x4E6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_0024:
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + 0x18U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x18U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, 0x3100U) - (uint16_t)carry_flag);
    acc = (uint16_t)(acc - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ds, 0x3100U) - (uint16_t)carry_flag);
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(data)));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ds, 0x1CU) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, 0x3100U) - (uint16_t)carry_flag);
    base = (uint16_t)(base - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    return acc;
}

/**
 * @brief gpib_proto_get_state @ F576:0000 (phys 0xF5760, 70 B, 23 insns)
 *        Return current GPIB protocol state flags
 */
uint16_t gpib_proto_get_state(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF576U, 0x4FCU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x4FCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xF576U, 0x504U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x504U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF576U, 0x500U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x500U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF576U, 0x508U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x508U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x50CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x50CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x510U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x510U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x514U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x514U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    return acc;
}

/**
 * @brief gpib_proto_check_bus_ready @ F576:0046 (phys 0xF57A6, 134 B, 42 insns)
 *        Check TMS9914A bus readiness and DSY link status
 */
uint16_t gpib_proto_check_bus_ready(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    outb(IO_GPIB_AUXCR, (uint8_t)(5U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x518U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x518U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x51CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x51CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x520U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x520U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x524U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x524U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x528U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x528U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x52CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x52CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)inb(IO_GPIB_ADSR);
    dst = (uint16_t)(acc);
    if (((dst) & (2U)) == 0U) { goto L_006A; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x530U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x530U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_0073;
L_006A:
    dst = (uint16_t)(mem_read16(0xF576U, 0x530U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x530U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0073:
    dst = (uint16_t)(mem_read16(0xF576U, 0x534U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x534U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0082; }
    acc = (uint16_t)dsy_ipc_get_link_ready();
L_0082:
    return acc;
}

/**
 * @brief gpib_proto_hardcopy_dispatch @ F576:00CC (phys 0xF582C, 272 B, 89 insns)
 *        Dispatch GPIB hardcopy/plotter output request
 */
uint16_t gpib_proto_hardcopy_dispatch(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
L_0006:
    acc = (uint16_t)int_disable();
    base = (uint16_t)(mem_read16(0xF576U, 0x504U));
    seg_es = mem_read16(0xF576U, (uint16_t)(0x504U + 2U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x500U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x500U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, base))) { goto L_008C; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x514U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x514U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    int_enable();
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_ipc_mutex_acquire(acc);
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xF576U, 0x538U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x538U + 2U));
    acc = (uint16_t)ipc_recv_msg(mem_read16(seg_ds, dst), slot_a, seg_ss, 2U, acc);
    if ((acc) == 0U) { goto L_006F; }
    acc = (uint16_t)bank0_hardcopy_tx_hook(1U);
    dst = (uint16_t)(mem_read16(0xF576U, 0x53CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x53CU + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
L_006F:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)comm_ipc_mutex_wait(acc);
    dst = (uint16_t)(mem_read16(0xF576U, 0x540U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x540U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    goto L_0006;
L_008C:
    dst = (uint16_t)(mem_read16(0xF576U, 0x514U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x514U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)crt_mul10_add_digit(mem_read16(0xF576U, 0x500U), mem_read16(0xF576U, 0x502U), 0x0100U, mem_read16(0xF576U, 0x544U), mem_read16(0xF576U, 0x546U));
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF576U, 0x508U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x508U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00FA; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x548U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x548U + 2U));
    acc = (uint16_t)gpib_9914_handle_rx_byte(mem_read16(seg_ds, dst));
    if ((acc) == 0U) { goto L_00E3; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x540U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x540U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
L_00E3:
    dst = (uint16_t)(mem_read16(0xF576U, 0x50CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x50CU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0103; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)gpib_9914_handle_bus_event(acc);
    goto L_0103;
L_00FA:
    dst = (uint16_t)(mem_read16(0xF576U, 0x4FCU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x4FCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0103:
    int_enable();
    acc = (uint16_t)(src);
    return acc;
}

/**
 * @brief gpib_proto_start_tx @ F576:01DC (phys 0xF593C, 95 B, 35 insns)
 *        Start GPIB transmit sequence and unmask TX interrupt
 */
uint16_t gpib_proto_start_tx(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xF576U, 0x518U));
    seg_es = mem_read16(0xF576U, (uint16_t)(0x518U + 2U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x51CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x51CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(seg_es, src))) { goto L_001D; }
    acc = (uint16_t)comm_rx_flow_ctrl_update();
    goto L_002C;
L_001D:
    dst = (uint16_t)(mem_read16(0xF576U, 0x524U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x524U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_002C; }
    acc = (uint16_t)gpib_9914_handle_tx_byte();
L_002C:
    dst = (uint16_t)(mem_read16(0xF576U, 0x534U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x534U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_004B; }
    acc = (uint16_t)pic_unmask_irq_line(0x4000U, 0U);
    acc = (uint16_t)dsy_ipc_tx_ring_flush();
L_004B:
    acc = (uint16_t)pic_unmask_irq_line(0U, 4U);
    return acc;
}

/**
 * @brief gpib_proto_lock_channel @ F576:023B (phys 0xF599B, 56 B, 24 insns)
 *        Acquire GPIB channel lock and disable DSY preemption
 */
uint16_t gpib_proto_lock_channel(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)pic_mask_irq_line(0U, 4U);
    dst = (uint16_t)(mem_read16(0xF576U, 0x534U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x534U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0034; }
    acc = (uint16_t)dsy_ipc_rx_ring_drain();
    acc = (uint16_t)pic_mask_irq_line(0x4000U, 0U);
L_0034:
    return acc;
}

/**
 * @brief gpib_proto_push_rx_event @ F576:0273 (phys 0xF59D3, 143 B, 53 insns)
 *        Push received GPIB byte/event into remote RX ring
 */
uint16_t gpib_proto_push_rx_event(void)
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
    (void)slot_b;
    dst = (uint16_t)(mem_read16(0xF576U, 0x54CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x54CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0400U)) { goto L_0086; }
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    if ((data) != 0U) { goto L_004D; }
    if ((uint16_t)(acc) != (uint16_t)(0x4106U)) { goto L_004D; }
    slot_a = (uint16_t)(0x8100U);
    acc = (uint16_t)comm_rx_ring_push_byte();
    dst = (uint16_t)(mem_read16(0xF576U, 0x54CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x54CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    goto L_0052;
L_004D:
    slot_a = (uint16_t)(0U);
L_0052:
    base = (uint16_t)(slot_c);
    seg_es = seg_ds;
    src = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(src + 12U)));
    mem_write16(seg_ds, (uint16_t)(src + 12U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(src + 12U)) + 1U));
    dst = (uint16_t)(dst + mem_read16(seg_es, (uint16_t)(base + 2U)));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 4U)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    cnt = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 12U)));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 10U)))) { goto L_0081; }
    acc = (uint16_t)comm_rx_ring_push_byte();
L_0081:
    acc = (uint16_t)(slot_a);
    goto L_0089;
L_0086:
    acc = (uint16_t)(0xFFFFU);
L_0089:
    return acc;
}

/**
 * @brief gpib_proto_set_eoi_mode @ F576:0302 (phys 0xF5A62, 106 B, 37 insns)
 *        Atomically configure TMS9914A EOI termination mode
 */
uint16_t gpib_proto_set_eoi_mode(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF576U, 0x528U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x528U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_001A; }
    if ((uint16_t)(arg_b) != (uint16_t)(0U)) { goto L_0051; }
L_001A:
    if ((uint16_t)(arg_a) == (uint16_t)(0U)) { goto L_0029; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x520U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x520U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_0029:
    dst = (uint16_t)(mem_read16(0xF576U, 0x510U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x510U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    outb(IO_GPIB_AUXCR, (uint8_t)(2U));
    if ((uint16_t)(arg_b) != (uint16_t)(0U)) { goto L_0061; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x528U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x528U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0061;
L_0051:
    dst = (uint16_t)(mem_read16(0xF576U, 0x528U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x528U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    if ((int16_t)(mem_read16(seg_ds, dst)) >= (int16_t)(0U)) { goto L_0061; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0061:
    int_enable();
    return acc;
}

/**
 * @brief task11_gpib_protocol @ F576:036C (phys 0xF5ACC, 516 B, 182 insns)
 *        VRTX Task 11 (prio 80, Bank 1): GPIB IEEE-488 protocol handler
 */
uint16_t task11_gpib_protocol(void)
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
    bool carry_flag = false;
    dst = (uint16_t)(mem_read16(0xF576U, 0x550U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x550U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x554U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x554U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0060U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x558U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x558U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x55CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x55CU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_0030:
    dst = (uint16_t)(mem_read16(0xF576U, 0x560U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x560U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0041; }
    vrtx_sleep_80ms();
    goto L_0030;
L_0041:
    acc = (uint16_t)int_disable();
    acc = (uint16_t)inb(IO_GPIB_ADSR);
    dst = (uint16_t)(acc);
    if (((dst) & (2U)) != 0U) { goto L_005D; }
    goto L_0113;
L_005D:
    dst = (uint16_t)(mem_read16(0xF576U, 0x514U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x514U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_006A; }
    goto L_0113;
L_006A:
    dst = (uint16_t)(mem_read16(0xF576U, 0x530U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x530U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0077; }
    goto L_0113;
L_0077:
    dst = (uint16_t)(mem_read16(0xF576U, 0x554U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x554U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0040U)) { goto L_0086; }
    goto L_0113;
L_0086:
    src = (uint16_t)(mem_read16(0xF576U, 0x504U));
    seg_es = mem_read16(0xF576U, (uint16_t)(0x504U + 2U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x500U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x500U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_0113; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_dispatch(acc, 5U, slot_b, seg_ss);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)call_bank0_meas_ui_dispatch(acc, 8U, slot_a, seg_ss);
    if ((uint16_t)(slot_b) != (uint16_t)(2U)) { goto L_00CB; }
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_0113; }
L_00CB:
    dst = (uint16_t)(mem_read16(0xF576U, 0x534U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x534U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_00DF; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x564U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x564U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0102; }
L_00DF:
    dst = (uint16_t)(mem_read16(0xF576U, 0x534U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x534U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0113; }
    src = (uint16_t)(mem_read16(0xF576U, 0x54CU));
    seg_es = mem_read16(0xF576U, (uint16_t)(0x54CU + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0400U)) { goto L_0113; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x524U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x524U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0113; }
L_0102:
    acc = (uint16_t)comm_read_delimited_token(0x00FFU);
    acc = (uint16_t)gpib_proto_start_tx();
L_0113:
    dst = (uint16_t)(mem_read16(0xF576U, 0x52CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x52CU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_014F; }
    acc = (uint16_t)inb(IO_GPIB_AUXCR);
    dst = (uint16_t)(acc);
    if (((dst) & (2U)) != 0U) { goto L_014F; }
    dst = (uint16_t)(mem_read16(0xF576U, 0x52CU));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x52CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF576U, 0x554U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x554U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0040U)) { goto L_014F; }
    acc = (uint16_t)gpib_hw_configure_addr(acc);
L_014F:
    int_enable();
    vrtx_delay_ms(0x01B8U);
    dst = (uint16_t)(mem_read16(0xF576U, 0x550U));
    seg_ds = mem_read16(0xF576U, (uint16_t)(0x550U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_016D; }
    goto L_0041;
L_016D:
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    vrtx_delay_ms(0x0168U);
    acc = (uint16_t)gpib_event_queue_peek_and_ack();
    acc = (uint16_t)ipc_send_msg_locked();
    goto L_0041;
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) ^ hi8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & mem_read8(seg_ss, (uint16_t)(frame_bp + src))));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 2U));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc) + (uint16_t)carry_flag));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U + (uint16_t)carry_flag));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0U));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(acc)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, 0x3100U) - (uint16_t)carry_flag);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) ^ base));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ss, (uint16_t)(frame_bp - 0x25D6U)) - (uint16_t)carry_flag);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src + 0x1AU)));
    rep_stosw_far(seg_es, &dst, acc, &cnt, false);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(src + 0x626U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x626U)) + hi8(base)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    cnt = (uint16_t)(cnt - mem_read16(seg_ss, (uint16_t)(frame_bp + src - 0x68FCU)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(src - 0x68FCU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x68FCU)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - hi8(data) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    dst = (uint16_t)(dst - dst - (uint16_t)carry_flag);
    return acc;
}

/**
 * @brief centronics_hw_init @ F5CD:0000 (phys 0xF5CD0, 57 B, 26 insns)
 *        Initialize Centronics parallel printer interface (0x6200..0x6206)
 */
uint16_t centronics_hw_init(void)
{
    uint16_t acc = 0U;
    outb(IO_CENTRONICS_CTRL, (uint8_t)(0x00A6U));
    outb(IO_CENTRONICS_CTRL, (uint8_t)(9U));
    outb(IO_CENTRONICS_CTRL, (uint8_t)(0x000DU));
    return acc;
}

/**
 * @brief centronics_open_port @ F5D8:0000 (phys 0xF5D80, 79 B, 31 insns)
 *        Open and reset Centronics parallel printer port
 */
uint16_t centronics_open_port(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)pic_mask_irq_line(0x0040U, 0U);
    acc = (uint16_t)centronics_hw_init();
    dst = (uint16_t)(mem_read16(0xF5D8U, 0x19CU));
    seg_ds = mem_read16(0xF5D8U, (uint16_t)(0x19CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF5D8U, 0x1A4U));
    seg_ds = mem_read16(0xF5D8U, (uint16_t)(0x1A4U + 2U));
    acc = (uint16_t)(acc - acc);
    data = (uint16_t)(acc);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5D8U, 0x1A0U));
    seg_ds = mem_read16(0xF5D8U, (uint16_t)(0x1A0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)pic_unmask_irq_line(0x0040U, 0U);
    return acc;
}

/**
 * @brief centronics_strobe_byte @ F5D8:004F (phys 0xF5DCF, 123 B, 46 insns)
 *        Write byte to Centronics data port with strobe timing
 */
uint16_t centronics_strobe_byte(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
L_0005:
    dst = (uint16_t)(mem_read16(0xF5D8U, 0x19CU));
    seg_ds = mem_read16(0xF5D8U, (uint16_t)(0x19CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_001F; }
    vrtx_delay_ms(0x0050U);
    goto L_0005;
L_001F:
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    dst = (uint16_t)(mem_read16(0xF5D8U, 0x1A0U));
    seg_ds = mem_read16(0xF5D8U, (uint16_t)(0x1A0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(arg_c);
    acc = (uint16_t)(acc + arg_a);
    data = (uint16_t)(arg_b);
    dst = (uint16_t)(mem_read16(0xF5D8U, 0x1A4U));
    seg_ds = mem_read16(0xF5D8U, (uint16_t)(0x1A4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF5D8U, 0x19CU));
    seg_ds = mem_read16(0xF5D8U, (uint16_t)(0x19CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    src = (uint16_t)(mem_read16(0xF5D8U, 0x1A0U));
    seg_es = mem_read16(0xF5D8U, (uint16_t)(0x1A0U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    mem_write16(seg_es, src, (uint16_t)(mem_read16(seg_es, src) + 1U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    outb(IO_CENTRONICS_DATA, (uint8_t)(acc));
    acc = (uint16_t)pic_unmask_irq_line(0x0040U, 0U);
    return acc;
}

/**
 * @brief centronics_poll_ready @ F5D8:00CA (phys 0xF5E4A, 102 B, 43 insns)
 *        Poll Centronics BUSY/ACK/PE status lines
 */
uint16_t centronics_poll_ready(void)
{
    uint16_t acc = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)pic_mask_irq_line(0x0040U, 0U);
    outb(IO_CENTRONICS_CTRL, (uint8_t)(0x000BU));
    outb(IO_CENTRONICS_CTRL, (uint8_t)(0x000AU));
    acc = (uint16_t)inb(IO_CENTRONICS_STAT);
    acc = (uint16_t)(acc & 0x0030U);
    src = (uint16_t)(acc);
    acc = (uint16_t)pic_unmask_irq_line(0x0040U, 0U);
    if ((uint16_t)(src) != (uint16_t)(0x0030U)) { goto L_0060; }
    acc = (uint16_t)(1U);
    goto L_0062;
L_0060:
    acc = (uint16_t)(acc - acc);
L_0062:
    return acc;
}

/**
 * @brief centronics_write_buffer @ F5D8:0130 (phys 0xF5EB0, 128 B, 51 insns)
 *        Transmit byte buffer over Centronics parallel interface
 */
uint16_t centronics_write_buffer(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    bool carry_flag = false;
    acc = (uint16_t)pic_mask_irq_line(0x0040U, 0U);
    outb(IO_CENTRONICS_CTRL, (uint8_t)(0x000BU));
    outb(IO_CENTRONICS_CTRL, (uint8_t)(0x000AU));
    acc = (uint16_t)inb(IO_CENTRONICS_STAT);
    acc = (uint16_t)(acc & 0x00B0U);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)pic_unmask_irq_line(0x0040U, 0U);
    if ((uint16_t)(slot_a) != (uint16_t)(0x0030U)) { goto L_0063; }
    acc = (uint16_t)(1U);
    goto L_0065;
L_0063:
    acc = (uint16_t)(acc - acc);
L_0065:
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(dst + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = (uint16_t)(acc - mem_read16(seg_ds, 0x5500U) - (uint16_t)carry_flag);
    dst = (uint16_t)(dst - dst - (uint16_t)carry_flag);
    return acc;
}

/**
 * @brief ipc_init_task02_queue_0 @ F5F3:0000 (phys 0xF5F30, 32 B, 16 insns)
 *        Create Task 02 IPC signal queue 0
 */
uint16_t ipc_init_task02_queue_0(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x0018U, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1014U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1014U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief ipc_init_task02_queue_1 @ F5F3:0020 (phys 0xF5F50, 32 B, 16 insns)
 *        Create Task 02 IPC signal queue 1
 */
uint16_t ipc_init_task02_queue_1(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x0019U, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1018U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1018U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief ipc_init_task02_queue_2 @ F5F3:0040 (phys 0xF5F70, 32 B, 16 insns)
 *        Create Task 02 IPC signal queue 2
 */
uint16_t ipc_init_task02_queue_2(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x001AU, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x101CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x101CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief ipc_init_task02_queue_3 @ F5F3:0060 (phys 0xF5F90, 32 B, 16 insns)
 *        Create Task 02 IPC signal queue 3
 */
uint16_t ipc_init_task02_queue_3(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x001BU, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1020U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1020U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief ipc_init_task02_queue_4 @ F5F3:0080 (phys 0xF5FB0, 32 B, 16 insns)
 *        Create Task 02 IPC signal queue 4
 */
uint16_t ipc_init_task02_queue_4(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x001CU, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1024U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1024U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief ipc_init_task02_queue_5 @ F5F3:00A0 (phys 0xF5FD0, 32 B, 16 insns)
 *        Create Task 02 IPC signal queue 5
 */
uint16_t ipc_init_task02_queue_5(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x0058U, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1028U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1028U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief task02_ipc_handler @ F5F3:00C0 (phys 0xF5FF0, 730 B, 218 insns)
 *        VRTX Task 2 (prio 80, Bank 1): Inter-Processor Comm handler
 */
uint16_t task02_ipc_handler(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xF5F3U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    slot_a = (uint16_t)(0U);
L_000B:
    if ((int16_t)(slot_a) >= (int16_t)(8U)) { goto L_0021; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x102CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x102CU + 2U));
    dst = (uint16_t)(dst + slot_a);
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_000B;
L_0021:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1020U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1020U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1024U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1024U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1030U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1030U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)vrtx_get_tid();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1038U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1038U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1048U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1048U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x104CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x104CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1050U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1050U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1054U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1054U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1058U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1058U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0028U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x105CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x105CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1060U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1060U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1018U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1018U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1064U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1064U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1068U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1068U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x106CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x106CU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1070U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1070U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_010F; }
    acc = (uint16_t)(mem_read16(0xF5F3U, 0x1078U));
    data = (uint16_t)(mem_read16(0xF5F3U, 0x107AU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1074U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1074U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x101CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x101CU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_010F:
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0064U));
    int_enable();
    acc = (uint16_t)pic_unmask_irq_line(0x0010U, 0U);
L_0134:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1014U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1014U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    acc = (uint16_t)ipc_hw_write_ctrl_byte();
    acc = (uint16_t)ipc_decode_packet_header();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1050U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1050U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0134; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x107CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x107CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) { goto L_0176; }
    acc = (uint16_t)ipc_hw_send_word_locked();
L_016F:
    acc = (uint16_t)ipc_wait_and_forward_reply();
    goto L_0134;
L_0176:
    src = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1080U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1080U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1084U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1084U + 2U));
L_018F:
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)ipc_dispatch_dsy_packet();
L_0199:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1014U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1014U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1088U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1088U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)ipc_hw_write_ctrl_byte();
    acc = (uint16_t)ipc_encode_packet_header();
    if ((acc) == 0U) { goto L_0219; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1070U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1070U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_01F1; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x107CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x107CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_016F; }
    acc = (uint16_t)ipc_send_msg(0xF004U, 0x1118U, seg_cs, 0x000AU, 1U);
    goto L_016F;
L_01F1:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1084U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1084U + 2U));
    acc = (uint16_t)(0x001FU);
    acc = (uint16_t)(acc - mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1080U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1080U + 2U));
    acc = (uint16_t)(0x002AU);
    acc = (uint16_t)(acc - mem_read16(seg_ds, dst));
    base = (uint16_t)(mem_read16(0xF5F3U, 0x1074U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1074U + 2U));
    acc = indirect_far_call(seg_cs, mem_read16(seg_es, base), acc, acc);
    goto L_016F;
L_0219:
    acc = (uint16_t)ipc_decode_packet_header();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1050U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1050U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_029E; }
    src = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x108CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x108CU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1090U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1090U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1094U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1094U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1058U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1058U + 2U));
    vrtx_delay_ms(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1088U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1088U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_0273; }
    goto L_0199;
L_0273:
    src = (uint16_t)(mem_read16(0xF5F3U, 0x108CU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x108CU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1080U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1080U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1090U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1090U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1084U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1084U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1094U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1094U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x107CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x107CU + 2U));
    goto L_018F;
L_029E:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0U)) { goto L_02AB; }
    goto L_0199;
L_02AB:
    acc = (uint16_t)ipc_send_msg(0xF004U, 0x1118U, seg_cs, 0x000AU, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1098U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1098U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0U)) { goto L_02D1; }
    goto L_0199;
L_02D1:
    goto L_0134;
    return acc;
}

/**
 * @brief ipc_dispatch_dsy_packet @ F5F3:039A (phys 0xF62CA, 593 B, 184 insns)
 *        Dispatch incoming IPC packet to DSY/Bank 0 menu handler
 */
uint16_t ipc_dispatch_dsy_packet(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xF5F3U;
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
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x107CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x107CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) { goto L_002D; }
    acc = (uint16_t)(0xFFFFU);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x104CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x104CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1048U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1048U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)ipc_hw_send_word_locked();
    goto L_024B;
L_002D:
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1080U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1080U + 2U));
    acc = (uint16_t)(0x002AU);
    acc = (uint16_t)(acc - mem_read16(seg_es, src));
    slot_d = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x109CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x109CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1084U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1084U + 2U));
    acc = (uint16_t)(0x001FU);
    acc = (uint16_t)(acc - mem_read16(seg_es, src));
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10A0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10A0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1070U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1070U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0064; }
    goto L_0237;
L_0064:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    slot_f = (uint16_t)(acc);
    acc = (uint16_t)bank0_touch_panel_redraw(slot_d, slot_e, slot_b, seg_ss, slot_c, seg_ss, slot_c, seg_ss, slot_c, seg_ss, slot_c, seg_ss, mem_read16(0xF5F3U, 0x109CU), mem_read16(0xF5F3U, 0x109EU), mem_read16(0xF5F3U, 0x10A4U), mem_read16(0xF5F3U, 0x10A6U), mem_read16(0xF5F3U, 0x10A8U), mem_read16(0xF5F3U, 0x10AAU), mem_read16(0xF5F3U, 0x10A0U), mem_read16(0xF5F3U, 0x10A2U), 1U);
    acc = (uint16_t)switch_rom_bank(slot_f);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_0138; }
    acc = (uint16_t)ipc_hw_send_word_locked();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10ACU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10ACU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0020U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x109CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x109CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x01ADU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10B0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10B0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10A0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10A0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10B4U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10B4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x72U)));
    acc = (uint16_t)(acc + 0x01AEU);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10A8U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10A8U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x10B0U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x10B0U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10B4U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10B4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x70U)));
    acc = (uint16_t)(acc + mem_read16(seg_es, src));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10A4U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10A4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((int16_t)(acc) > (int16_t)(0x02BFU)) { goto L_0131; }
    goto L_0217;
L_0131:
    mem_write16(seg_ds, dst, (uint16_t)(0x02BFU));
    goto L_0217;
L_0138:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(0xF5F3U, 0x10BAU))) { goto L_017D; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xF5F3U, 0x10B8U))) { goto L_017D; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10ACU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10ACU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0024U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x109CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x109CU + 2U));
    acc = (uint16_t)(slot_d);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10A0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10A0U + 2U));
    acc = (uint16_t)(slot_e);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(0xFFFFU);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x104CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x104CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1048U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1048U + 2U));
L_0178:
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    goto L_0217;
L_017D:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc | slot_a);
    if ((acc) != 0U) { goto L_01C9; }
    acc = (uint16_t)(0xFFFFU);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x104CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x104CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1048U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1048U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((int16_t)(slot_e) >= (int16_t)(0x0012U)) { goto L_01AC; }
    acc = (uint16_t)ipc_hw_send_word_locked();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10ACU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10ACU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0012U));
    goto L_0217;
L_01AC:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10ACU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10ACU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0024U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x109CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x109CU + 2U));
    acc = (uint16_t)(slot_d);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10A0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10A0U + 2U));
    acc = (uint16_t)(slot_e);
    goto L_0178;
L_01C9:
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1048U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1048U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x109CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x109CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_01EB; }
    src = (uint16_t)(mem_read16(0xF5F3U, 0x104CU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x104CU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10A0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10A0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(seg_es, src))) { goto L_0217; }
L_01EB:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10ACU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10ACU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0020U));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x109CU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x109CU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1048U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1048U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x10A0U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x10A0U + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x104CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x104CU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)ipc_hw_send_word_locked();
L_0217:
    acc = (uint16_t)ipc_send_msg(0xF004U, mem_read16(0xF5F3U, 0x10BCU), mem_read16(0xF5F3U, 0x10BEU), 0x0018U, 1U);
    goto L_024B;
L_0237:
    acc = (uint16_t)(acc - acc);
    base = (uint16_t)(mem_read16(0xF5F3U, 0x1074U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1074U + 2U));
    acc = indirect_far_call(seg_cs, mem_read16(seg_es, base), slot_d, slot_e);
L_024B:
    return acc;
}

/**
 * @brief ipc_wait_and_forward_reply @ F5F3:05EB (phys 0xF651B, 230 B, 71 insns)
 *        Wait on IPC reply queue and forward status response
 */
uint16_t ipc_wait_and_forward_reply(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1020U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1020U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_002A; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1030U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1030U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_00B3;
L_002A:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x107CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x107CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) { goto L_0065; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x000BU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x107CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x107CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(0x0038U)) { goto L_004D; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
L_004D:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x107CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x107CU + 2U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    src = (uint16_t)(src - 0x0030U);
    src = (uint16_t)(src << (1U & 0x1FU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C4U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C4U + 2U));
    acc = (uint16_t)(mem_read16(0xF5F3U, (uint16_t)(src + 0x1102U)));
    goto L_0087;
L_0065:
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1080U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1080U + 2U));
    acc = (uint16_t)(0x002AU);
    acc = (uint16_t)(acc - mem_read16(seg_es, src));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xF5F3U, 0x1084U));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x1084U + 2U));
    acc = (uint16_t)(0x001FU);
    acc = (uint16_t)(acc - mem_read16(seg_es, src));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C4U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C4U + 2U));
L_0087:
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1060U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1060U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C8U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C8U + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), mem_read16(0xF5F3U, 0x1064U), mem_read16(0xF5F3U, 0x1066U), 0x000AU, 1U);
L_00B3:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1018U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1018U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0xFFFFU);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x104CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x104CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1048U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1048U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1020U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1020U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    return acc;
}

/**
 * @brief ipc_hw_write_ctrl_byte @ F5F3:06D1 (phys 0xF6601, 189 B, 68 insns)
 *        Read 8 bytes of Intel 8279 Sensor Matrix RAM (cmd 0x50 -> 0x3300),
 *        issue End-Interrupt (0xE0), and unmask Master PIC IR4 (INT 0x24).
 *        Bytes 0..5 = active-high 11x22 IR touchscreen beams (X: 0x2A..0x20,
 *        Y: 0x1F..0x0A); bytes 6..7 = active-low 11 front-panel pushbuttons
 *        (0x30..0x36, 0x38..0x3B).
 */
uint16_t ipc_hw_write_ctrl_byte(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    (void)slot_b;
    outb(IO_8279_CMD_STAT, (uint8_t)(0x0050U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0021:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0032U)) { goto L_0031; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0021;
L_0031:
    slot_a = (uint16_t)(0U);
L_0036:
    if ((int16_t)(slot_a) >= (int16_t)(8U)) { goto L_007E; }
    acc = (uint16_t)(mem_read16(0xF5F3U, 0x10D0U));
    data = (uint16_t)(mem_read16(0xF5F3U, 0x10D2U));
    acc = (uint16_t)(acc + slot_a);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)inb(IO_8279_DATA);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0069:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x000AU)) { goto L_0079; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0069;
L_0079:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_0036;
L_007E:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0087:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0032U)) { goto L_0097; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0087;
L_0097:
    outb(IO_8279_CMD_STAT, (uint8_t)(0x00E0U));
    acc = (uint16_t)pic_unmask_irq_line(0x0010U, 0U);
    return acc;
}

/**
 * @brief ipc_decode_packet_header @ F5F3:078E (phys 0xF66BE, 430 B, 143 insns)
 *        Decode 8-byte Intel 8279 Sensor Matrix snapshot into 11x22 IR touchscreen
 *        coordinates (X = 0x2A - bit [0..10] left..right; Y = 0x1F - bit [0..21]
 *        top..bottom, slot_e >= 0x12 menu split) and 11 front-panel hard keys
 *        (0x30=WAVEFORM, 0x31=TRIGGER, 0x32=MEASURE, 0x33=STORE/RECALL,
 *         0x34=ENHANCED ACCURACY, 0x35=TOUCH PANEL ON/OFF, 0x36=UTILITY,
 *         0x38=RUN/STOP, 0x39=AUTOSET, 0x3A=HARDCOPY, 0x3B=SEQUENCE SETTING).
 */
uint16_t ipc_decode_packet_header(void)
{
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1050U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1050U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0030U));
L_0017:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) > (int16_t)(0x003BU)) { goto L_0083; }
    if ((uint16_t)(acc) != (uint16_t)(0x0037U)) { goto L_002C; }
    mem_write16(seg_ds, dst, (uint16_t)(0x0038U));
L_002C:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(((int16_t)(acc)) >> (lo8(cnt) & 0x1FU));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xF5F3U, 0x10D0U));
    seg_ds = (uint16_t)(mem_read16(0xF5F3U, 0x10D2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(mem_read16(0xF5F3U, 0x10D4U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); }
    dst = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    acc = (uint16_t)(acc & src);
    if ((acc) != 0U) { goto L_007A; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_006E; }
    goto L_01AA;
L_006E:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1050U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1050U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_01AA;
L_007A:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0017;
L_0083:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1044U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1044U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1054U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1054U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0099; }
    goto L_01AA;
L_0099:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x0020U));
L_00A2:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) > (int16_t)(0x002AU)) { goto L_00E5; }
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(((int16_t)(acc)) >> (lo8(cnt) & 0x1FU));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xF5F3U, 0x10D0U));
    seg_ds = (uint16_t)(mem_read16(0xF5F3U, 0x10D2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(mem_read16(0xF5F3U, 0x10D4U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); }
    dst = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    acc = (uint16_t)(acc & src);
    if ((acc) != 0U) { goto L_00E5; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_00A2;
L_00E5:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) <= (int16_t)(0x002AU)) { goto L_0101; }
L_00F1:
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    goto L_01AA;
L_0101:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x001FU));
L_010A:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(0x000AU)) { goto L_014D; }
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(((int16_t)(acc)) >> (lo8(cnt) & 0x1FU));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xF5F3U, 0x10D0U));
    seg_ds = (uint16_t)(mem_read16(0xF5F3U, 0x10D2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(mem_read16(0xF5F3U, 0x10D4U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); }
    dst = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    acc = (uint16_t)(acc & src);
    if ((acc) != 0U) { goto L_014D; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    goto L_010A;
L_014D:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x000AU)) { goto L_0160; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    goto L_00F1;
L_0160:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0U)) { goto L_016D; }
    goto L_006E;
L_016D:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x103CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x103CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(0x0021U)) { goto L_01A2; }
    if ((int16_t)(acc) > (int16_t)(0x0022U)) { goto L_01A2; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1040U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1040U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(0x001DU)) { goto L_01A2; }
    if ((int16_t)(acc) > (int16_t)(0x001FU)) { goto L_01A2; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1050U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1050U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1098U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1098U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    goto L_01AA;
L_01A2:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1098U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1098U + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(1U));
L_01AA:
    return acc;
}

/**
 * @brief ipc_encode_packet_header @ F5F3:093C (phys 0xF686C, 219 B, 83 insns)
 *        Encode outgoing inter-processor packet header and checksum
 */
uint16_t ipc_encode_packet_header(void)
{
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    slot_a = (uint16_t)(0x0020U);
L_000D:
    if ((int16_t)(slot_a) > (int16_t)(0x002AU)) { goto L_004A; }
    acc = (uint16_t)(slot_a);
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(((int16_t)(acc)) >> (lo8(cnt) & 0x1FU));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xF5F3U, 0x10D0U));
    seg_ds = (uint16_t)(mem_read16(0xF5F3U, 0x10D2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    acc = (uint16_t)(slot_a);
    if ((int16_t)(mem_read16(0xF5F3U, 0x10D4U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); }
    dst = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    acc = (uint16_t)(acc & src);
    if ((acc) == 0U) { goto L_0045; }
L_0040:
    acc = (uint16_t)(acc - acc);
    goto L_00D5;
L_0045:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_000D;
L_004A:
    slot_b = (uint16_t)(0x001FU);
L_004F:
    if ((int16_t)(slot_b) < (int16_t)(0x000AU)) { goto L_0087; }
    acc = (uint16_t)(slot_b);
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(((int16_t)(acc)) >> (lo8(cnt) & 0x1FU));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xF5F3U, 0x10D0U));
    seg_ds = (uint16_t)(mem_read16(0xF5F3U, 0x10D2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    acc = (uint16_t)(slot_b);
    if ((int16_t)(mem_read16(0xF5F3U, 0x10D4U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); }
    dst = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    acc = (uint16_t)(acc & src);
    if ((acc) != 0U) { goto L_0040; }
    slot_b = (uint16_t)(slot_b - 1U);
    goto L_004F;
L_0087:
    slot_c = (uint16_t)(0x0030U);
L_008C:
    if ((int16_t)(slot_c) > (int16_t)(0x003BU)) { goto L_00D2; }
    if ((uint16_t)(slot_c) != (uint16_t)(0x0037U)) { goto L_009D; }
    slot_c = (uint16_t)(0x0038U);
L_009D:
    acc = (uint16_t)(slot_c);
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(((int16_t)(acc)) >> (lo8(cnt) & 0x1FU));
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xF5F3U, 0x10D0U));
    seg_ds = (uint16_t)(mem_read16(0xF5F3U, 0x10D2U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    acc = (uint16_t)(slot_c);
    if ((int16_t)(mem_read16(0xF5F3U, 0x10D4U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF5F3U, 0x10D4U))); }
    dst = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    acc = (uint16_t)(acc & src);
    if ((acc) != 0U) { goto L_00CD; }
    goto L_0040;
L_00CD:
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_008C;
L_00D2:
    acc = (uint16_t)(1U);
L_00D5:
    return acc;
}

/**
 * @brief ipc_hw_assert_irq_a @ F5F3:0A17 (phys 0xF6947, 155 B, 58 insns)
 *        Illuminate front-panel menu LED via Intel 8279 Display RAM (cmd 0x90 -> 0x3300).
 *        Maps logical LED index (0..7) through F5F3:10FA/10F2 into k8279_disp[0]:
 *        bit 0=WAVEFORM, bit 1=TRIGGER, bit 2=MEASURE, bit 3=STORE/RECALL,
 *        bit 4=ENHANCED ACCURACY, bit 5=TOUCH PANEL ON, bit 7=UTILITY.
 */
uint16_t ipc_hw_assert_irq_a(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    if ((uint16_t)(arg_a) <= (uint16_t)(7U)) { goto L_000F; }
    goto L_0095;
L_000F:
    outb(IO_8279_CMD_STAT, (uint8_t)(0x0090U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0028:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0032U)) { goto L_0038; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0028;
L_0038:
    slot_a = (uint16_t)(0U);
L_003D:
    if ((int16_t)(slot_a) > (int16_t)(7U)) { goto L_0095; }
    src = (uint16_t)(mem_read16(0xF5F3U, 0x102CU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x102CU + 2U));
    src = (uint16_t)(src + slot_a);
    dst = (uint16_t)(arg_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10FAU))));
    dst = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    mem_write8(seg_es, src, (uint8_t)(mem_read8(seg_es, src) | lo8(acc)));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x102CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x102CU + 2U));
    dst = (uint16_t)(dst + slot_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    outb(IO_8279_DATA, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0080:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0032U)) { goto L_0090; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0080;
L_0090:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_003D;
L_0095:
    return acc;
}

/**
 * @brief ipc_hw_assert_irq_b @ F5F3:0AB2 (phys 0xF69E2, 157 B, 59 insns)
 *        Extinguish front-panel menu LED via Intel 8279 Display RAM (cmd 0x90 -> 0x3300),
 *        clearing the bit mapped through F5F3:10FA/10F2 in k8279_disp[0..7].
 */
uint16_t ipc_hw_assert_irq_b(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    if ((uint16_t)(arg_a) <= (uint16_t)(7U)) { goto L_000F; }
    goto L_0097;
L_000F:
    outb(IO_8279_CMD_STAT, (uint8_t)(0x0090U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0028:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0032U)) { goto L_0038; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0028;
L_0038:
    slot_a = (uint16_t)(0U);
L_003D:
    if ((int16_t)(slot_a) >= (int16_t)(8U)) { goto L_0097; }
    src = (uint16_t)(mem_read16(0xF5F3U, 0x102CU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x102CU + 2U));
    src = (uint16_t)(src + slot_a);
    dst = (uint16_t)(arg_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10FAU))));
    dst = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(dst + 0x10F2U))));
    acc = (uint16_t)(~(acc));
    mem_write8(seg_es, src, (uint8_t)(mem_read8(seg_es, src) & lo8(acc)));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x102CU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x102CU + 2U));
    dst = (uint16_t)(dst + slot_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    outb(IO_8279_DATA, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0082:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10CCU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0032U)) { goto L_0092; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    goto L_0082;
L_0092:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_003D;
L_0097:
    return acc;
}

/**
 * @brief ipc_get_link_state @ F5F3:0B4F (phys 0xF6A7F, 18 B, 10 insns)
 *        Return current IPC link state flag
 */
uint16_t ipc_get_link_state(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1054U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1054U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    return acc;
}

/**
 * @brief ipc_get_error_count @ F5F3:0B61 (phys 0xF6A91, 18 B, 10 insns)
 *        Return IPC link error counter
 */
uint16_t ipc_get_error_count(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1054U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1054U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    return acc;
}

/**
 * @brief ipc_clear_error_flag @ F5F3:0B73 (phys 0xF6AA3, 16 B, 10 insns)
 *        Clear IPC link error status flag
 */
uint16_t ipc_clear_error_flag(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1054U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1054U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    return acc;
}

/**
 * @brief ipc_hw_send_word_locked @ F5F3:0B83 (phys 0xF6AB3, 152 B, 55 insns)
 *        Sound key-click audible beep via A14 555 timer + U212 Tone DAC (0x3800):
 *        writes 0x0100 (~2000 Hz enable), delays 1000 iterations, writes 0x0000 (off).
 */
uint16_t ipc_hw_send_word_locked(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1070U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1070U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_001C; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10D6U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10D6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0092; }
L_001C:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1024U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1024U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    vrtx_lock();
    acc = (uint16_t)pic_mask_irq_line(0xFFF7U, 0xFFEFU);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    outw(IO_BEEPER_TONE, 0x0100U);
    src = (uint16_t)(src - src);
L_0058:
    if ((int16_t)(src) >= (int16_t)(0x03E8U)) { goto L_0061; }
    src = (uint16_t)(src + 1U);
    goto L_0058;
L_0061:
    acc = (uint16_t)(acc - acc);
    outw(IO_BEEPER_TONE, acc);
    acc = (uint16_t)pic_ack_irq_line(slot_b, slot_a);
    vrtx_unlock();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1024U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1024U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
L_0092:
    return acc;
}

/**
 * @brief ipc_send_remote_command @ F5F3:0C6E (phys 0xF6B9E, 362 B, 116 insns)
 *        Send remote command packet via IPC and await completion
 */
uint16_t ipc_send_remote_command(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_b;
    (void)slot_c;
    (void)slot_d;
    (void)slot_e;
    if ((int16_t)(arg_a) < (int16_t)(0U)) { goto L_0023; }
    if ((int16_t)(arg_a) > (int16_t)(0x000BU)) { goto L_0023; }
    if ((int16_t)(arg_b) < (int16_t)(0U)) { goto L_0023; }
    if ((int16_t)(arg_b) > (int16_t)(0x0015U)) { goto L_0023; }
    goto L_00AC;
L_0023:
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) == (uint16_t)(0x000CU)) { goto L_0035; }
    if ((uint16_t)(acc) == (uint16_t)(0x000DU)) { goto L_0041; }
L_0030:
    acc = (uint16_t)(acc - acc);
    goto L_0164;
L_0035:
    slot_c = (uint16_t)(0U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10DAU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10DAU + 2U));
    goto L_004B;
L_0041:
    slot_c = (uint16_t)(1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10DEU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10DEU + 2U));
L_004B:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
    if ((int16_t)(arg_b) > (int16_t)(0x007FU)) { goto L_0030; }
    if ((int16_t)(arg_b) < (int16_t)(0xFF81U)) { goto L_0030; }
    slot_d = (uint16_t)(0x014FU);
    acc = (uint16_t)(arg_b);
    slot_b = (uint16_t)(acc);
    slot_f = (uint16_t)(0xF000U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1028U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1028U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)ipc_send_msg(slot_a, slot_f, seg_ss, 0x000AU, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10E2U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10E2U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1028U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1028U + 2U));
    vrtx_qwait(0U);
    goto L_015E;
L_00AC:
    if ((uint16_t)(arg_a) != (uint16_t)(0x000BU)) { goto L_00BB; }
    if ((int16_t)(arg_b) <= (int16_t)(0x000AU)) { goto L_00BB; }
    goto L_0030;
L_00BB:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_00F6; }
    if ((int16_t)(arg_a) >= (int16_t)(8U)) { goto L_00CE; }
    goto L_0161;
L_00CE:
    if ((int16_t)(arg_a) <= (int16_t)(9U)) { goto L_00D7; }
    goto L_0161;
L_00D7:
    if ((int16_t)(arg_b) >= (int16_t)(0U)) { goto L_00E0; }
    goto L_0161;
L_00E0:
    if ((int16_t)(arg_b) > (int16_t)(1U)) { goto L_0161; }
    acc = (uint16_t)ipc_send_simple_ack();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1030U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1030U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_0161;
L_00F6:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1020U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1020U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C0U + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C4U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C4U + 2U));
    acc = (uint16_t)(arg_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1060U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1060U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10C8U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10C8U + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), mem_read16(0xF5F3U, 0x1064U), mem_read16(0xF5F3U, 0x1066U), 0x000AU, 1U);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1018U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1018U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1020U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1020U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
L_015E:
    stk_sp = (uint16_t)(stk_sp + 2U);
L_0161:
    acc = (uint16_t)(1U);
L_0164:
    return acc;
}

/**
 * @brief ipc_post_event_packet @ F5F3:0DD8 (phys 0xF6D08, 114 B, 39 insns)
 *        Post asynchronous event notification packet over IPC
 */
uint16_t ipc_post_event_packet(void)
{
    uint16_t acc = 0U;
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
    (void)slot_a;
    (void)slot_b;
    (void)slot_c;
    (void)slot_d;
    (void)slot_e;
    (void)slot_f;
    (void)slot_g;
    (void)slot_h;
    (void)slot_i;
    src = (uint16_t)(mem_read16(0xF5F3U, 0x10EAU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x10EAU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10E6U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10E6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_006C; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10EEU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10EEU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(1U));
    slot_i = (uint16_t)(0x000FU);
    slot_h = (uint16_t)(3U);
    slot_g = (uint16_t)(0x0066U);
    slot_a = (uint16_t)(0x001CU);
    slot_b = (uint16_t)(0U);
    slot_f = (uint16_t)(0x01AEU);
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10B0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10B0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(0x000AU);
    slot_c = (uint16_t)(6U);
    acc = (uint16_t)ipc_send_msg(0xF004U, slot_j, seg_ss, 0x0016U, 1U);
L_006C:
    return acc;
}

/**
 * @brief ipc_post_ack_packet @ F5F3:0E4A (phys 0xF6D7A, 79 B, 31 insns)
 *        Post acknowledgment packet over IPC
 */
uint16_t ipc_post_ack_packet(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_a;
    (void)slot_b;
    (void)slot_c;
    src = (uint16_t)(mem_read16(0xF5F3U, 0x10EAU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x10EAU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10E6U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10E6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_0049; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10EEU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10EEU + 2U));
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    slot_c = (uint16_t)(7U);
    slot_b = (uint16_t)(3U);
    slot_a = (uint16_t)(0x0066U);
    acc = (uint16_t)ipc_send_msg(0xF004U, slot_d, seg_ss, 0x0016U, 1U);
L_0049:
    return acc;
}

/**
 * @brief ipc_handle_bank1_callback @ F5F3:0E99 (phys 0xF6DC9, 117 B, 42 insns)
 *        Invoke Bank 1 IPC callback and post event notification
 */
uint16_t ipc_handle_bank1_callback(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    src = (uint16_t)(mem_read16(0xF5F3U, 0x10EAU));
    seg_es = mem_read16(0xF5F3U, (uint16_t)(0x10EAU + 2U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10E6U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10E6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_006F; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0U)) { goto L_006F; }
    mem_write8(seg_ds, dst, (uint8_t)(1U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1030U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1030U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)bank1_ipc_callback_handler(acc, 1U, slot_a, seg_ss);
    if ((uint16_t)(slot_a) != (uint16_t)(1U)) { goto L_0052; }
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10B0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10B0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x02A0U));
    goto L_005B;
L_0052:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10B0U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10B0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x02B0U));
L_005B:
    acc = (uint16_t)ipc_post_event_packet();
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1018U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1018U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
L_006F:
    return acc;
}

/**
 * @brief ipc_send_simple_ack @ F5F3:0F0E (phys 0xF6E3E, 46 B, 18 insns)
 *        Send simple IPC acknowledgment wrapper
 */
uint16_t ipc_send_simple_ack(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1030U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1030U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x1034U));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x1034U + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_002A; }
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10EEU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10EEU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_002A; }
    acc = (uint16_t)ipc_post_ack_packet();
L_002A:
    return acc;
}

/**
 * @brief ipc_poll_and_dispatch_loop @ F5F3:0F3C (phys 0xF6E6C, 500 B, 199 insns)
 *        Poll non-blocking IPC queue and dispatch pending packets
 */
uint16_t ipc_poll_and_dispatch_loop(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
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
    slot_a = (uint16_t)(2U);
    slot_b = (uint16_t)(1U);
    slot_c = (uint16_t)(3U);
L_0017:
    acc = (uint16_t)ipc_recv_msg_nowait(arg_a, arg_b, arg_c, arg_d, 0x00C8U);
    if ((acc) == 0U) { goto L_0036; }
    goto L_00C3;
L_0036:
    acc = (uint16_t)comm_ipc_parse_reply_code();
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_007D; }
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_004B; }
    acc = (uint16_t)ipc_send_simple_ack();
L_004B:
    if ((uint16_t)(arg_e) == (uint16_t)(0U)) { goto L_0056; }
    acc = (uint16_t)bank1_ipc_poll_hook();
L_0056:
    vrtx_delay_ms(0x0064U);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)ipc_recv_msg(arg_a, arg_b, arg_c, arg_d, acc);
    acc = (uint16_t)(acc - acc);
    goto L_00D1;
L_007D:
    if ((int16_t)(slot_a) <= (int16_t)(0U)) { goto L_008F; }
    slot_a = (uint16_t)(slot_a - 1U);
    if ((slot_a) != 0U) { goto L_0017; }
    acc = (uint16_t)ipc_handle_bank1_callback();
    goto L_0017;
L_008F:
    dst = (uint16_t)(mem_read16(0xF5F3U, 0x10EEU));
    seg_ds = mem_read16(0xF5F3U, (uint16_t)(0x10EEU + 2U));
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_00AE; }
    slot_c = (uint16_t)(slot_c - 1U);
    if ((slot_c) == 0U) { goto L_00A1; }
    goto L_0017;
L_00A1:
    slot_c = (uint16_t)(3U);
    acc = (uint16_t)ipc_post_ack_packet();
    goto L_0017;
L_00AE:
    slot_b = (uint16_t)(slot_b - 1U);
    if ((slot_b) == 0U) { goto L_00B6; }
    goto L_0017;
L_00B6:
    slot_b = (uint16_t)(1U);
    acc = (uint16_t)ipc_post_event_packet();
    goto L_0017;
L_00C3:
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_00CE; }
    acc = (uint16_t)ipc_send_simple_ack();
L_00CE:
    acc = (uint16_t)(1U);
L_00D1:
    return acc;
    return 0U;
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ss, frame_bp) - (uint16_t)carry_flag);
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ss, frame_bp) - (uint16_t)carry_flag);
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    dst = (uint16_t)(dst - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    base = (uint16_t)(base - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 0U));
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ds, 0x5600U) - (uint16_t)carry_flag);
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + src))));
    frame_bp = (uint16_t)(frame_bp - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    mem_write8(0xF5F3U, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(0xF5F3U, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    stk_sp = (uint16_t)(stk_sp + 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    src = (uint16_t)(src + 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    data = (uint16_t)(data + 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, src)));
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ds, (uint16_t)(src - 0x68FCU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x68FCU)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + 0x18U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x18U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0155; }
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0U));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, 0x5600U) - (uint16_t)carry_flag);
    data = (uint16_t)(data - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
L_0155:
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    data = (uint16_t)(data - mem_read16(seg_ss, frame_bp) - (uint16_t)carry_flag);
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    base = (uint16_t)(base - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    base = (uint16_t)(base - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    stk_sp = (uint16_t)(stk_sp - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(inb(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0xFAU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0xFAU)) + hi8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x4CFAU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x4CFAU)) + hi8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = (uint16_t)(acc - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    data = (uint16_t)(data - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - hi8(data) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) ^ mem_read8(seg_ds, (uint16_t)(base + src))));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U));
    base = (uint16_t)(base - 1U);
    seg_es = (uint16_t)(mem_read16(seg_es, src));
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - lo8(base) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(acc)));
    base = (uint16_t)(base - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1BU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1BU)) + lo8(data)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + acc));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 8U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc) + (uint16_t)carry_flag));
    acc = (uint16_t)(acc + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + 1U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ss, (uint16_t)(frame_bp + dst))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 7U));
    acc = (uint16_t)(acc + 6U);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, 0x500U, (uint8_t)(mem_read8(seg_ds, 0x500U) + lo8(acc)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief rs232_init_task15_queue_a @ F706:0000 (phys 0xF7060, 32 B, 16 insns)
 *        Create Task 15 RS-232 signal queue A
 */
uint16_t rs232_init_task15_queue_a(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x001FU, 1U);
    dst = (uint16_t)(mem_read16(0xF706U, 0x2B4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2B4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief rs232_init_task15_queue_b @ F706:0020 (phys 0xF7080, 32 B, 16 insns)
 *        Create Task 15 RS-232 signal queue B
 */
uint16_t rs232_init_task15_queue_b(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_signal_queue(0x0020U, 1U);
    dst = (uint16_t)(mem_read16(0xF706U, 0x2B8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2B8U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief task15_rs232_driver @ F706:0040 (phys 0xF70A0, 313 B, 92 insns)
 *        VRTX Task 15 (prio 80, Bank 1): RS-232 serial I/O task
 */
uint16_t task15_rs232_driver(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    dst = (uint16_t)(mem_read16(0xF706U, 0x2BCU));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2BCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2C0U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2C0U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_001E:
    dst = (uint16_t)(mem_read16(0xF706U, 0x2B4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2B4U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2C4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2C4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)int_disable();
    dst = (uint16_t)(mem_read16(0xF706U, 0x2C8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2C8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2CCU));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2CCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_b = (uint16_t)(acc);
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    int_enable();
    if ((uint16_t)(slot_a) == (uint16_t)(0U)) { goto L_00BD; }
    dst = (uint16_t)(mem_read16(0xF706U, 0x2D0U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2D0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2D4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2D4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2D8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2D8U + 2U));
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2DCU));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2DCU + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), mem_read16(0xF706U, 0x2E0U), mem_read16(0xF706U, 0x2E2U), 0x000AU, 1U);
    dst = (uint16_t)(mem_read16(0xF706U, 0x2E4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2E4U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2B8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2B8U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_00BD:
    if ((uint16_t)(slot_b) == (uint16_t)(0U)) { goto L_011E; }
    dst = (uint16_t)(mem_read16(0xF706U, 0x2D0U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2D0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2D4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2D4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2D8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2D8U + 2U));
    acc = (uint16_t)(slot_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2E8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2E8U + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), mem_read16(0xF706U, 0x2E0U), mem_read16(0xF706U, 0x2E2U), 0x000AU, 1U);
    dst = (uint16_t)(mem_read16(0xF706U, 0x2E4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2E4U + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2B8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2B8U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_011E:
    dst = (uint16_t)(mem_read16(0xF706U, 0x2C4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2C4U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_012B; }
    goto L_001E;
L_012B:
    acc = (uint16_t)ipc_send_msg_locked();
    goto L_001E;
    return acc;
}

/**
 * @brief rs232_driver_process_io @ F706:0179 (phys 0xF71D9, 391 B, 149 insns)
 *        Process RS-232 DUART buffered RX/TX state machine
 */
uint16_t rs232_driver_process_io(void)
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
    bool carry_flag = false;
    dst = (uint16_t)(mem_read16(0xF706U, 0x2ECU));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2ECU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x014FU));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2E0U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2E0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0xF000U));
    src = (uint16_t)(mem_read16(0xF706U, 0x2B8U));
    seg_es = mem_read16(0xF706U, (uint16_t)(0x2B8U + 2U));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2F0U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2F0U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)pic_mask_irq_line(0U, 1U);
    outb(IO_FP_CTRL_0, (uint8_t)(2U));
    acc = (uint16_t)(acc - acc);
    outb(IO_FP_CTRL_0, (uint8_t)(acc));
    acc = (uint16_t)inb(IO_FP_ENC_LO);
    acc = (uint16_t)(acc & 0x003FU);
    dst = (uint16_t)(mem_read16(0xF706U, 0x2F4U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2F4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)inb(IO_FP_ENC_HI);
    acc = (uint16_t)(acc & 0x003FU);
    dst = (uint16_t)(mem_read16(0xF706U, 0x2F8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2F8U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xF706U, 0x2FCU));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2FCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2CCU));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2CCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF706U, 0x2C8U));
    seg_ds = mem_read16(0xF706U, (uint16_t)(0x2C8U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_PIT_IRQ_ACK, (uint8_t)(0x0020U));
    outb(IO_PIT_CTRL, (uint8_t)(0x00B4U));
    outb(IO_PIT_CH2, (uint8_t)(0x0060U));
    outb(IO_PIT_CH2, (uint8_t)(0x00EAU));
    outb(IO_PIT_CTRL, (uint8_t)(0x0070U));
    outb(IO_PIT_CH1, (uint8_t)(3U));
    acc = (uint16_t)(acc - acc);
    outb(IO_PIT_CH1, (uint8_t)(acc));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0060U));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0063U));
    acc = (uint16_t)pic_unmask_irq_line(0U, 1U);
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(dst + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x1BU)) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, src)));
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ds, (uint16_t)(src - 0x68FCU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x68FCU)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ds, 0x5D00U, (uint8_t)(mem_read8(seg_ds, 0x5D00U) - lo8(cnt) - (uint16_t)carry_flag));
    acc = (uint16_t)(acc - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(dst + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x1BU)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(dst + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x1BU)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write16(seg_ds, 0x5D00U, (uint16_t)(mem_read16(seg_ds, 0x5D00U) ^ data));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(dst + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x1BU)) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0U));
    base = (uint16_t)(base - 1U);
    mem_write8(seg_es, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_es, (uint16_t)(base + src)) + lo8(acc) + (uint16_t)carry_flag));
    cnt = (uint16_t)(cnt - mem_read16(seg_ss, (uint16_t)(frame_bp - 0x68FCU)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x26U)) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0U + (uint16_t)carry_flag));
    data = (uint16_t)(data - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(dst + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x1BU)) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    cnt = (uint16_t)(cnt - mem_read16(seg_ds, src) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(dst + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x1BU)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(acc)));
    return acc;
}

/**
 * @brief fp_led_write_ctrl @ F74C:0000 (phys 0xF74C0, 57 B, 26 insns)
 *        Write front-panel LED control register
 */
uint16_t fp_led_write_ctrl(void)
{
    uint16_t acc = 0U;
    outb(IO_AUX_IRQ_STAT, (uint8_t)(0x0078U));
    outb(IO_AUX_IRQ_CTRL, (uint8_t)(0x001CU));
    acc = (uint16_t)pic_unmask_irq_line(0U, 0x0040U);
    return acc;
}

/**
 * @brief fp_led_update_pattern @ F74C:0039 (phys 0xF74F9, 77 B, 32 insns)
 *        Update front-panel LED indicator bit pattern
 */
uint16_t fp_led_update_pattern(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    outb(IO_AUX_IRQ_CTRL, (uint8_t)(0x0014U));
    acc = (uint16_t)(acc - acc);
    outb(IO_AUX_STAT_3700, (uint8_t)(acc));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    outb(mem_read16(0xF74CU, (uint16_t)(dst + 0x20AU)), (uint8_t)(arg_b));
    outb(IO_AUX_IRQ_CTRL, (uint8_t)(0x001CU));
    return acc;
}

/**
 * @brief fp_read_button_status @ F74C:0086 (phys 0xF7546, 39 B, 17 insns)
 *        Read front-panel button/switch status register
 */
uint16_t fp_read_button_status(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    acc = (uint16_t)inb(IO_AUX_STAT_3700);
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)inb(mem_read16(0xF74CU, (uint16_t)(dst + 0x20AU)));
    return acc;
}

/**
 * @brief aux_wait_status_event @ F76E:0000 (phys 0xF76E0, 160 B, 60 insns)
 *        8-bit Successive Approximation (SAR) Temperature Sensor ADC via port 0x3900:
 *        writes trial DAC values to U212 (outb 0x3900) and tests comparator U120C-8
 *        bit 7 (inb 0x3900 & 0x80; 1 when DAC <= ambient), then scales to degrees C.
 */
uint16_t aux_wait_status_event(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xF76EU;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    (void)slot_b;
    slot_a = set_lo8(slot_a, (uint8_t)(0U));
    slot_c = (uint16_t)(0x0099U);
    slot_b = (uint16_t)(seg_cs);
L_0014:
    if ((uint16_t)(slot_c) < (uint16_t)(0x0092U)) { goto L_0077; }
    dst = (uint16_t)(mem_read16(0xF76EU, 0x8CU));
    seg_ds = mem_read16(0xF76EU, (uint16_t)(0x8CU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
    src = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, src)));
    dst = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    acc = (uint16_t)(acc | dst);
    outb(IO_DIAG_JUMPERS, (uint8_t)(acc));
    acc = (uint16_t)inb(IO_DIAG_JUMPERS);
    dst = (uint16_t)(acc);
    if (((dst) & (0x0080U)) == 0U) { goto L_0063; }
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(slot_a) | lo8(acc)));
L_0063:
    dst = (uint16_t)(mem_read16(0xF76EU, 0x8CU));
    seg_ds = mem_read16(0xF76EU, (uint16_t)(0x8CU + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    slot_c = (uint16_t)(slot_c - 1U);
    goto L_0014;
L_0077:
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    acc = (uint16_t)(acc - 0x0037U);
    if ((int16_t)(mem_read16(0xF76EU, 0x90U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF76EU, 0x90U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF76EU, 0x90U))); }
    return acc;
    return 0U;
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, src)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src - 0x80U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src - 0x80U)) & lo8(acc)));
    return acc;
}

/**
 * @brief task06_wca_manager @ F778:0000 (phys 0xF7780, 201 B, 78 insns)
 *        VRTX Task 6 (prio 60, Bank 1, FPU): WCA waveform buffer manager
 */
uint16_t task06_wca_manager(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    dst = (uint16_t)(mem_read16(0xF778U, 0x150U));
    seg_ds = mem_read16(0xF778U, (uint16_t)(0x150U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xF778U, 0x154U));
    seg_ds = mem_read16(0xF778U, (uint16_t)(0x154U + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_001E:
    dst = (uint16_t)(mem_read16(0xF778U, 0x158U));
    seg_ds = mem_read16(0xF778U, (uint16_t)(0x158U + 2U));
    acc = (uint16_t)ipc_recv_msg(mem_read16(seg_ds, dst), slot_a, seg_ss, 0x0014U, 1U);
    acc = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 0x0015U);
    if ((uint16_t)(acc) > (uint16_t)(0x000AU)) { goto L_00BB; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    base = (uint16_t)(0x6400U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst - 0x4500U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst - 0x4500U)) + hi8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x7300U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x7300U)) + hi8(base)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(base)));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write16(seg_ds, 0x9700U, (uint16_t)(acc));
    mem_write8(seg_ds, (uint16_t)(base + 0x1600U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x1600U)) + hi8(cnt)));
    acc = (uint16_t)bank1_wfm_buf_manager_step(slot_a, 0U);
L_006E:
    stk_sp = (uint16_t)(stk_sp + 4U);
    goto L_001E;
    acc = (uint16_t)bank1_wca_buf_dispatch_a();
    goto L_006E;
    acc = (uint16_t)bank1_wca_buf_dispatch_b();
    goto L_006E;
    acc = (uint16_t)banked_svc_helper_an();
    goto L_006E;
    acc = (uint16_t)banked_svc_helper_ao();
    goto L_006E;
    acc = (uint16_t)banked_svc_helper_ap();
    goto L_006E;
    acc = (uint16_t)banked_svc_helper_aq();
    goto L_006E;
L_00BB:
    fatal_panic_vector();
    goto L_001E;
    return acc;
}

/**
 * @brief wca_init_mgr_queue_a @ F778:00C9 (phys 0xF7849, 40 B, 20 insns)
 *        Create Task 06 WCA manager message queue A
 */
uint16_t wca_init_mgr_queue_a(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)ipc_create_msg_queue(acc, 0x0050U, 0x0014U);
    dst = (uint16_t)(mem_read16(0xF778U, 0x158U));
    seg_ds = mem_read16(0xF778U, (uint16_t)(0x158U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief wca_init_mgr_queue_b @ F778:00F1 (phys 0xF7871, 41 B, 20 insns)
 *        Create Task 06 WCA manager message queue B
 */
uint16_t wca_init_mgr_queue_b(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)ipc_create_msg_queue(0x004AU, 2U, 0x0014U);
    dst = (uint16_t)(mem_read16(0xF778U, 0x15CU));
    seg_ds = mem_read16(0xF778U, (uint16_t)(0x15CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief wca_notify_buffer_ready @ F778:011A (phys 0xF789A, 70 B, 32 insns)
 *        Notify Task 06 WCA manager that waveform buffer is ready
 */
uint16_t wca_notify_buffer_ready(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    bool carry_flag = false;
    (void)slot_a;
    slot_b = (uint16_t)(0x0058U);
    dst = (uint16_t)(mem_read16(0xF778U, 0x158U));
    seg_ds = mem_read16(0xF778U, (uint16_t)(0x158U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)ipc_send_msg(0xF00DU, slot_b, seg_ss, 4U, 1U);
    return acc;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, src)));
    { uint16_t swap_tmp = dst; dst = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ds, (uint16_t)(src - 0x68FCU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x68FCU)) - lo8(cnt) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x1BU)) + lo8(base)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    return acc;
}

/**
 * @brief dsy_ipc_hw_init @ F78E:0000 (phys 0xF78E0, 94 B, 37 insns)
 *        Initialize Siemens SAB82258A-1N (Intel 82258) ADMA controller (A17 U800,
 *        0x0A00..0x0A22): probes 16-bit R/W GCR (0x0A08) with 0x7B01 and configures
 *        GBR (0x0A0A) and GDR (0x0A0C). (EXP<->DSY IPC flows via A15 MMU SAG 0x1840..0x1860.)
 */
uint16_t dsy_ipc_hw_init(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    outw(IO_DSY_IPC_DATA, 0x7B01U);
    acc = inw(IO_DSY_IPC_DATA);
    if ((uint16_t)(acc) != (uint16_t)(0x7B01U)) { goto L_0051; }
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38AU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    outb(IO_DSY_IPC_REG_A, (uint8_t)(1U));
    outb(IO_DSY_IPC_REG_C, (uint8_t)(1U));
    goto L_005A;
L_0051:
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38AU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_005A:
    return acc;
}

/**
 * @brief dsy_ipc_get_link_ready @ F78E:005E (phys 0xF793E, 18 B, 10 insns)
 *        Return Display Subsystem IPC link ready status
 */
uint16_t dsy_ipc_get_link_ready(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    return acc;
}

/**
 * @brief dsy_ipc_tx_ring_flush @ F78E:0070 (phys 0xF7950, 158 B, 56 insns)
 *        Flush outgoing words from DSY IPC TX ring buffer to port
 */
uint16_t dsy_ipc_tx_ring_flush(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(3U)) { goto L_0040; }
    acc = (uint16_t)inb(IO_GPIB_ADSR);
    dst = (uint16_t)(acc);
    if (((dst) & (2U)) == 0U) { goto L_009A; }
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    acc = (uint16_t)(0x0011U);
L_0031:
    outb(IO_DSY_IPC_CTRL, (uint8_t)(acc));
    goto L_009A;
L_0040:
    src = (uint16_t)(mem_read16(0xF78EU, 0x392U));
    seg_es = mem_read16(0xF78EU, (uint16_t)(0x392U + 2U));
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(0x0400U)) { goto L_009A; }
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_009A; }
    dst = (uint16_t)(mem_read16(0xF78EU, 0x392U));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x392U + 2U));
    acc = (uint16_t)dsy_ipc_ring_pop_byte(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)dsy_ipc_write_hw_word(0x0A20U, acc, data);
    dst = (uint16_t)(mem_read16(0xF78EU, 0x396U));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x396U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0091; }
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(2U));
    acc = (uint16_t)(0x0012U);
    goto L_0031;
L_0091:
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_009A:
    return acc;
}

/**
 * @brief dsy_ipc_rx_ring_drain @ F78E:010E (phys 0xF79EE, 153 B, 55 insns)
 *        Atomically drain incoming words from DSY IPC RX port to ring
 */
uint16_t dsy_ipc_rx_ring_drain(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)int_disable();
    src = (uint16_t)(acc);
    outb(IO_DSY_IPC_CTRL, (uint8_t)(0x0014U));
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(2U)) { goto L_008A; }
    mem_write16(seg_ds, dst, (uint16_t)(3U));
    acc = (uint16_t)dsy_ipc_read_hw_word(0x0A20U);
    acc = (uint16_t)dsy_ipc_ring_push_byte(acc, data, 0U, 0U);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x300FU)) { goto L_006F; }
    acc = (uint16_t)(mem_read16(0xF78EU, 0x39AU));
    data = (uint16_t)(mem_read16(0xF78EU, 0x39CU));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_006F:
    dst = (uint16_t)(mem_read16(0xF78EU, 0x392U));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x392U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(data) != (uint16_t)(slot_a)) { goto L_0083; }
    if ((uint16_t)(acc) == (uint16_t)(slot_b)) { goto L_008A; }
L_0083:
    acc = (uint16_t)comm_rx_ring_push_byte();
    goto L_006F;
L_008A:
    int_restore(src);
    return acc;
}

/**
 * @brief dsy_ipc_ring_isr @ F78E:01A7 (phys 0xF7A87, 254 B, 88 insns)
 *        Siemens SAB82258A-1N ADMA Ch0 completion ISR (0x0A00 GMR / 0x0A20 CPR0L,
 *        Slave1 IR6 -> INT 0x2E).
 */
uint16_t dsy_ipc_ring_isr(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_c;
    dst = (uint16_t)(mem_read16(0xF78EU, 0x38EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x38EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)dsy_ipc_read_hw_word(0x0A20U);
    acc = (uint16_t)dsy_ipc_ring_push_byte(acc, data, 0U, 0U);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(mem_read16(0xF78EU, 0x39AU));
    data = (uint16_t)(mem_read16(0xF78EU, 0x39CU));
    acc = (uint16_t)(acc + 0x0010U);
    if ((uint16_t)(acc) >= (uint16_t)(slot_b)) { goto L_0054; }
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - 0x0020U);
    goto L_0082;
L_0054:
    acc = (uint16_t)(mem_read16(0xF78EU, 0x39AU));
    data = (uint16_t)(mem_read16(0xF78EU, 0x39CU));
    acc = (uint16_t)(acc + 0x0010U);
    if ((uint16_t)(data) != (uint16_t)(slot_a)) { goto L_0075; }
    if ((uint16_t)(acc) != (uint16_t)(slot_b)) { goto L_0075; }
    acc = (uint16_t)(mem_read16(0xF78EU, 0x39AU));
    acc = (uint16_t)(acc + 0x0620U);
    goto L_0082;
L_0075:
    acc = (uint16_t)(mem_read16(0xF78EU, 0x39AU));
    data = (uint16_t)(mem_read16(0xF78EU, 0x39CU));
    acc = (uint16_t)(acc + 0x0610U);
L_0082:
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    if ((uint16_t)(acc) != (uint16_t)(0x4106U)) { goto L_00AD; }
    dst = (uint16_t)(mem_read16(0xF78EU, 0x39EU));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x39EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0040U)) { goto L_00A4; }
    acc = (uint16_t)(1U);
    goto L_00A6;
L_00A4:
    acc = (uint16_t)(acc - acc);
L_00A6:
    dst = (uint16_t)(mem_read16(0xF78EU, 0x396U));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x396U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_00AD:
    dst = (uint16_t)(mem_read16(0xF78EU, 0x392U));
    seg_ds = mem_read16(0xF78EU, (uint16_t)(0x392U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(data) != (uint16_t)(slot_a)) { goto L_00C1; }
    if ((uint16_t)(acc) == (uint16_t)(slot_b)) { goto L_00C8; }
L_00C1:
    acc = (uint16_t)comm_rx_ring_push_byte();
    goto L_00AD;
L_00C8:
    outb(IO_DSY_IPC_CTRL, (uint8_t)(0x0018U));
    outb(IO_PIC_SLAVE1_CMD, (uint8_t)(0x0066U));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0061U));
    return acc;
}

/**
 * @brief dsy_ipc_read_hw_word @ F78E:02A5 (phys 0xF7B85, 51 B, 23 insns)
 *        Read 16-bit word from Display Subsystem IPC data port
 */
uint16_t dsy_ipc_read_hw_word(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    (void)data;
    acc = inw(arg_a);
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)(acc + 1U);
    acc = inw(acc);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    return acc;
}

/**
 * @brief dsy_ipc_write_hw_word @ F78E:02D8 (phys 0xF7BB8, 55 B, 25 insns)
 *        Write 16-bit word to Display Subsystem IPC data port
 */
uint16_t dsy_ipc_write_hw_word(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    (void)slot_b;
    acc = (uint16_t)(arg_b);
    data = (uint16_t)(arg_c);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    outw(arg_a, acc);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)(acc + 1U);
    outw(acc, slot_a);
    return acc;
}

/**
 * @brief dsy_ipc_ring_pop_byte @ F78E:030F (phys 0xF7BEF, 58 B, 26 insns)
 *        Pop byte from DSY IPC software ring buffer
 */
uint16_t dsy_ipc_ring_pop_byte(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    bool carry_flag = false;
    (void)slot_b;
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    data = (uint16_t)(data - data);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    acc = (uint16_t)(slot_a);
    data = (uint16_t)(data - data);
    cnt = (uint16_t)(4U);
L_0024:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0024; }
    acc = (uint16_t)(acc + slot_d);
    data = (uint16_t)(data + slot_c + (uint16_t)carry_flag);
    data = (uint16_t)(data | 0x0050U);
    return acc;
}

/**
 * @brief dsy_ipc_ring_push_byte @ F78E:0349 (phys 0xF7C29, 103 B, 41 insns)
 *        Push byte into DSY IPC software ring buffer
 */
uint16_t dsy_ipc_ring_push_byte(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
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
    bool carry_flag = false;
    (void)slot_b;
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(arg_d);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(slot_a);
    data = (uint16_t)(data - data);
    cnt = (uint16_t)(4U);
L_001C:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_001C; }
    base = (uint16_t)(acc);
    cnt = (uint16_t)(data);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    data = (uint16_t)(data & 0xFF0FU);
    acc = (uint16_t)(acc - base);
    data = (uint16_t)(data - cnt - (uint16_t)carry_flag);
    slot_b = (uint16_t)(acc);
    data = (uint16_t)(slot_a);
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    data = (uint16_t)(data - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + hi8(data)));
    base = (uint16_t)(base - mem_read16(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag);
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(data)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, 0x3100U));
    dst = (uint16_t)(dst - dst - (uint16_t)carry_flag);
    return acc;
}

/**
 * @brief aux_irq_noop_stub @ F7C9:0000 (phys 0xF7C90, 9 B, 8 insns)
 *        Auxiliary IRQ no-op stub
 */
uint16_t aux_irq_noop_stub(void)
{
    uint16_t acc = 0U;
    return acc;
}

/**
 * @brief aux_irq_init @ F7C9:0009 (phys 0xF7C99, 23 B, 8 insns)
 *        Initialize auxiliary hardware interrupt control state
 */
uint16_t aux_irq_init(void)
{
    uint16_t acc = 0U;
    return acc;
}
