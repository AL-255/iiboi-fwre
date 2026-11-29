/**
 * @file vrtx_kernel.c
 * @brief Tektronix 11801 Executive Processor — VRTX/86 Rev. 3.04 RTOS Startup,
 *        20-Task Static Table, Per-Task 80287 FPU & MMU Bank Context Switching,
 *        and Cross-Bank Call Trampolines.
 *
 * Common ROM segments: EFDB (config & task table), EFEB (kernel & VRTX wrappers),
 * EEB5..EEF0 (cross-bank trampolines), F37B..F475 (VRTX/86 Rev. 3.04 kernel).
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

/* ============================================================================
 * Static VRTX Task Table (EFDB:0000, 20 entries x 10 bytes)
 *
 * Normal mode launches all 20 tasks (EFDB:00F4 = 20).
 * Extended Diagnostics mode launches only the first 4 tasks (EFDB:00F6 = 4).
 * Total task stack pool in segment 0x1130: 0x7624 bytes (30,244 bytes).
 * ============================================================================ */
const vrtx_task_desc_t g_vrtx_task_table[20] = {
    /* prio, tid, entry_ip, entry_cs, stack, fpu, mmu_bank (0x01=Bank0, 0x05=Bank1) */
    {   5,  1, 0x0000, 0xE04D, 0x0204, 0, MMU_VAL_BANK0_NORMAL }, /* T01: System/IPC init & supervisor */
    {  80,  2, 0x00C0, 0xF5F3, 0x03F8, 0, MMU_VAL_BANK1_NORMAL }, /* T02: Inter-Processor Comm (IPC) handler */
    {  80,  3, 0x0000, 0x8061, 0x07E0, 1, MMU_VAL_BANK0_NORMAL }, /* T03: Extended Diagnostics executive */
    { 254,  4, 0x07C9, 0xEFEB, 0x0204, 0, MMU_VAL_BANK1_NORMAL }, /* T04: Lowest-priority Idle/Background task */
    {   2,  5, 0x0047, 0xE64C, 0x03F8, 1, MMU_VAL_BANK1_NORMAL }, /* T05: Highest-priority Acquisition/Realtime */
    {  60,  6, 0x0000, 0xF778, 0x03F8, 1, MMU_VAL_BANK1_NORMAL }, /* T06: WCA / Waveform Buffer Manager */
    {  70,  7, 0x00EF, 0xA4AB, 0x0BC8, 1, MMU_VAL_BANK1_NORMAL }, /* T07: Main Executive Command / State Engine */
    {  70,  8, 0x008C, 0xFBB0, 0x0BC8, 1, MMU_VAL_BANK1_NORMAL }, /* T08: Display Subsystem (DSY) Manager */
    {  70,  9, 0x0000, 0xAF03, 0x0204, 1, MMU_VAL_BANK0_NORMAL }, /* T09: Front-Panel / Touch / Hardcopy dispatch */
    {  80, 10, 0x0000, 0xECD2, 0x0204, 0, MMU_VAL_BANK1_NORMAL }, /* T10: GPIB / RS-232 Input Queue Router A */
    {  80, 11, 0x036C, 0xF576, 0x0204, 0, MMU_VAL_BANK1_NORMAL }, /* T11: GPIB IEEE-488 Protocol Task */
    {  80, 12, 0x0044, 0x9B8B, 0x0FB0, 1, MMU_VAL_BANK0_NORMAL }, /* T12: Remote Command Parser (GPIB) */
    {  80, 13, 0x0000, 0xECC0, 0x0204, 0, MMU_VAL_BANK1_NORMAL }, /* T13: GPIB / RS-232 Input Queue Router B */
    {  80, 14, 0x0044, 0x9B20, 0x0FB0, 1, MMU_VAL_BANK0_NORMAL }, /* T14: Remote Command Parser (RS-232) */
    {  80, 15, 0x0040, 0xF706, 0x03F8, 0, MMU_VAL_BANK1_NORMAL }, /* T15: RS-232 Serial I/O Driver Task */
    {  90, 16, 0x0112, 0xB592, 0x03F8, 1, MMU_VAL_BANK1_NORMAL }, /* T16: Periodic Status / Autoset / Cal Task */
    {  90, 17, 0x0044, 0xB4CD, 0x0650, 1, MMU_VAL_BANK1_NORMAL }, /* T17: Measurement Calculation Engine */
    {  90, 18, 0x137E, 0xAF43, 0x03F8, 1, MMU_VAL_BANK0_NORMAL }, /* T18: Hardcopy / HPGL Plotter Task */
    { 100, 19, 0x00A8, 0xCAD3, 0x03F8, 1, MMU_VAL_BANK1_NORMAL }, /* T19: Waveform Display / Math Update Task */
    { 100, 20, 0x0121, 0x901B, 0x0524, 1, MMU_VAL_BANK1_NORMAL }, /* T20: Background Math / Averaging Task */
};

/* Kernel Control Block at 19CE:0000 */
static volatile exp_kernel_cb_t *const g_kcb = (volatile exp_kernel_cb_t *)0x19CE0000UL;

/* External low-level initializers */
extern void ivt_init(void);                                     /* F069:0439 */
extern void fpu_init(void);                                     /* EFEB:007D */
extern void pic_init_all(void);                                 /* EFEB:008F */
extern void pit_init_50hz(void);                                /* EFEB:012F */
extern void wca_hw_clear(void);                                 /* EFEB:0146 */
extern void kbd_8279_init(void);                                /* EFEB:01B5 */

/* VRTX/86 Software Interrupt 0x79 primitive */
extern void     kernel_panic(void);                             /* FFFF:0005 -> EFEB:0000 */

/**
 * @brief EFEB:0618 — Atomically switch 4x64 KiB banked NVRAM/RAM (Port 0x00 bits[1:0]).
 *
 * Maps one of four 64 KiB CMOS SRAM/NVRAM banks into 0x20000..0x2FFFF
 * (normal runtime = Bank 1; Bank 0 [0..3] and non-banked NVRAM 0x3C000..0x3C003
 * store battery-backed confidence words 0xDEAD / 0x2152 verified by E1811/E1711).
 *
 * @return Previous RAM/NVRAM bank (0..3).
 */
uint16_t switch_ram_bank(uint16_t new_ram_bank)
{
    uint16_t flags = int_disable();
    uint8_t cur = (uint8_t)inb(IO_MMU_BANK_CTRL);
    uint16_t old_bank = cur & MMU_RAM_BANK_MASK;
    uint8_t next = (uint8_t)((cur & MMU_ROM_BANK_MASK) | (new_ram_bank & MMU_RAM_BANK_MASK));
    outb(IO_MMU_BANK_CTRL, next & MMU_BANK_BITS_MASK);
    int_restore(flags);
    return old_bank;
}

/**
 * @brief EFEB:0638 — Atomically switch ROM bank (Port 0x00 bits[3:2]).
 *
 * Maps either Bank 0 (Diagnostics/UI/Plotter) or Bank 1 (Core Executive) into
 * 0x80000..0xDFFFF while executing safely out of the fixed Common window
 * (0xE0000..0xFFFFF). Called 250+ times by Common cross-bank trampolines.
 *
 * @param new_rom_bank 0 = Bank 0, 1 = Bank 1.
 * @return Previous ROM bank (0..3).
 */
uint16_t switch_rom_bank(uint16_t new_rom_bank)
{
    uint16_t flags = int_disable();
    uint8_t cur = (uint8_t)(inb(IO_MMU_BANK_CTRL) & MMU_BANK_BITS_MASK);
    uint16_t old_bank = (cur >> MMU_ROM_BANK_SHIFT) & 0x03U;
    uint8_t next = (uint8_t)((cur & MMU_RAM_BANK_MASK) | ((new_rom_bank << MMU_ROM_BANK_SHIFT) & MMU_ROM_BANK_MASK));
    outb(IO_MMU_BANK_CTRL, next);
    int_restore(flags);
    return old_bank;
}

/**
 * @brief EFEB:065F — Pulse GPSIG hardware interrupt to TBC INT3 (Port 0x00 bit 5).
 *
 * Drives a rising edge on A17 U520-15 (GPSIG via J83-48) to assert Time Base
 * Controller (TBC) INT3 (U760A-5) while preserving RAM/ROM bank bits [3:0].
 */
void mmu_pulse_strobe(void)
{
    uint8_t base = (uint8_t)(inb(IO_MMU_BANK_CTRL) & MMU_BANK_BITS_MASK);
    int_disable();
    outb(IO_MMU_BANK_CTRL, (uint8_t)(base | MMU_STROBE_BIT));
    outb(IO_MMU_BANK_CTRL, base);
    int_enable();
}

/**
 * @brief EFEB:01E8 — Initialize Kernel Control Block (19CE:0000) & probe RAM size.
 *
 * Reads I/O port 0x1980 bit 8 (0x0100):
 *   0 -> Standard RAM: heap covers segments 0x4000..0x5F00 (124 KiB)
 *   1 -> Expanded RAM: heap covers segments 0x4000..0x7F00 (252 KiB)
 */
static void kernel_cb_init(void)
{
    volatile uint16_t *diag_flag = (volatile uint16_t *)0x18970004UL;
    g_kcb->active_task_count = (*diag_flag & 1U) ? 4U : 20U;
    g_kcb->next_fpu_off      = 0x005AU;
    g_kcb->cur_fpu_owner     = 0x005AU;
    g_kcb->next_stack_off    = 0x0000U;
    g_kcb->next_queue_id     = 1U;
    g_kcb->current_tid       = 0U;
    g_kcb->uptime_ms         = 0UL;
    g_kcb->heap_start_seg    = 0x4000U;
    g_kcb->heap_cur_seg      = 0x4000U;
    g_kcb->heap_end_seg      = (inw(IO_SYS_MEM_CONFIG) & 0x0100U) ? 0x7F00U : 0x5F00U;

    for (uint16_t i = 0; i < g_kcb->active_task_count; i++) {
        g_kcb->task_mbox[i] = 0UL;
    }
}

/**
 * @brief EFEB:0280 — Full RTOS & Hardware Driver Bootstrap (never returns).
 */
void kernel_start_vrtx(void)
{
    int_disable();

    /* 1. Poison 0x7624-byte task stack pool in segment 0x1130 with 0xABCD */
    /* 2. Switch to ROM Bank 1 / RAM Bank 1 */
    outb(IO_MMU_BANK_CTRL, MMU_VAL_BANK1_NORMAL);

    /* 3. Install IVT & initialize 80287 FPU, 3x 8259A PICs, 50 Hz PIT, WCA, 8279 */
    ivt_init();
    fpu_init();
    pic_init_all();
    pit_init_50hz();
    wca_hw_clear();
    outw(IO_WCA_FIFO_RESET, 0);
    kbd_8279_init();

    /* 4. Initialize VRTX/86 Rev. 3.04 kernel */
    if ((vrtx_syscall(VRTX_INIT, 0, 0, 0) & 0xFFU) != 0) {
        kernel_panic();
    }

    /* 5. Initialize kernel control block, memory pools, and peripheral drivers */
    kernel_cb_init();
    mem_pool_init(0, 0x0030, 0x10FF);
    heap_init(g_kcb->heap_start_seg, (uint16_t)((g_kcb->heap_end_seg - g_kcb->heap_start_seg) >> 6));
    ipc_driver_init();
    aux_irq_init();
    ipc_queues_init();
    aux_hw_port_init();
    duart_rs232_init();
    gpib_9914_init();
    wca_driver_init(0, g_kcb->heap_end_seg, 0x0800);

    /* 6. Unmask Master PIC cascade lines IR1 (Slave1) and IR3 (Slave2) */
    outb(IO_PIC_MASTER_DATA, (uint8_t)(inb(IO_PIC_MASTER_DATA) & ~0x0AU));

    /* 7. Create all static tasks (20 normal, or 4 in diagnostics mode) */
    g_kcb->init_creating = 1;
    for (uint16_t i = 0; i < g_kcb->active_task_count; i++) {
        const vrtx_task_desc_t *t = &g_vrtx_task_table[i];
        uint16_t cx = (uint16_t)((t->priority << 8) | t->tid);
        if ((vrtx_syscall(VRTX_SC_TCREATE, cx, t->entry_ip, t->entry_cs) & 0xFFU) != 0) {
            kernel_panic();
        }
    }
    g_kcb->init_creating = 0;

    /* 8. Enable round-robin time slicing (3 ticks = 60 ms), unmask 50 Hz tick (IR2), start VRTX */
    vrtx_syscall(VRTX_SC_TSLICE, 3, 0, 0);
    outb(IO_PIC_MASTER_DATA, (uint8_t)(inb(IO_PIC_MASTER_DATA) & ~0x04U));
    int_enable();
    vrtx_syscall(VRTX_GO, 0, 0, 0); /* Never returns */
}

/**
 * @brief EFEB:069E — Sleep current task for `ms` milliseconds (20 ms tick granularity).
 */
void vrtx_delay_ms(uint16_t ms)
{
    if (ms == 0) return;
    uint16_t ticks = (uint16_t)((ms + 19U) / 20U);
    uint16_t mbox_off = (uint16_t)(4U + (g_kcb->current_tid - 1U) * 4U);
    vrtx_syscall(VRTX_SC_PEND, ticks, 0, mbox_off);
}

/**
 * @brief EFEB:0704 — Signal a VRTX queue with event token 0x00010001 (non-blocking).
 */
void vrtx_qsignal(uint16_t qid)
{
    uint8_t err = (uint8_t)vrtx_syscall(VRTX_SC_QPOST, 1, 1, qid);
    if (err != 0 && err != 0x0D /* RET_QFULL */) {
        kernel_panic();
    }
}

/**
 * @brief EFEB:07A1 — Wait indefinitely on a VRTX queue.
 */
void vrtx_qwait(uint16_t qid)
{
    if ((vrtx_syscall(VRTX_SC_QPEND, 0, 0, qid) & 0xFFU) != 0) {
        kernel_panic();
    }
}

/* Cross-bank trampolines (EEB5:0000 call_bank1_param_db_get, etc.) live in cross_bank_trampolines.c */

/* ============================================================================
 * Decompiled Common ROM Functions (34 functions)
 * Reconstructed from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief mem_pool_validate_handle @ F0BB:0000 (phys 0xF0BB0, 52 B, 22 insns)
 *        Validate low-RAM memory pool handle with panic on corruption
 */
uint16_t mem_pool_validate_handle(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    (void)data;
    src = (uint16_t)(arg_a);
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5A4U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5A4U + 2U));
    if ((uint16_t)(src) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0016; }
    fatal_panic_vector();
L_0016:
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc & 0U);
    acc = (uint16_t)(acc);
    return acc;
}

/**
 * @brief mem_pool_alloc_block @ F0BB:0034 (phys 0xF0BE4, 300 B, 109 insns)
 *        Atomically allocate fixed-size block from low-RAM memory pool
 */
uint16_t mem_pool_alloc_block(uint16_t arg_a)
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
    bool carry_flag = false;
    acc = (uint16_t)int_disable();
    slot_c = (uint16_t)(acc);
    if (((arg_a) & (0x000FU)) == 0U) { goto L_0021; }
    acc = (uint16_t)(arg_a);
    cnt = set_lo8(cnt, (uint8_t)(4U));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    acc = (uint16_t)(acc + 1U);
    goto L_0028;
L_0021:
    acc = (uint16_t)(arg_a);
    cnt = set_lo8(cnt, (uint8_t)(4U));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
L_0028:
    arg_a = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5ACU));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5ACU + 2U));
    data = (uint16_t)(data - data);
    if ((uint16_t)(data) > (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_003D; }
    if ((uint16_t)(data) < (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_004D; }
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_ds, dst))) { goto L_004D; }
L_003D:
    int_restore(slot_c);
    fatal_panic_vector();
L_004D:
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5A4U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5A4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    src = (uint16_t)(acc);
    if ((int16_t)(acc) < (int16_t)(0x0064U)) { goto L_006D; }
    int_restore(slot_c);
    fatal_panic_vector();
L_006D:
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5ACU));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5ACU + 2U));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(data - data);
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)) - data - (uint16_t)carry_flag));
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5B0U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5B0U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(data - data);
    cnt = (uint16_t)(0x0010U);
L_0094:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0094; }
    base = (uint16_t)(acc);
    cnt = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5B0U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5B0U + 2U));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + base);
    data = (uint16_t)(data + cnt + (uint16_t)carry_flag);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF0BBU, 0x5A8U));
    seg_es = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(data));
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF0BBU, 0x5A8U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(arg_a);
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5B4U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5B6U));
    acc = (uint16_t)(arg_a);
    cnt = set_lo8(cnt, (uint8_t)(3U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    int_restore(slot_c);
    acc = (uint16_t)(src);
    return acc;
}

/**
 * @brief mem_pool_init @ F0BB:0160 (phys 0xF0D10, 71 B, 27 insns)
 *        Initialize low-RAM fixed-block memory pool
 */
uint16_t mem_pool_init(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)int_disable();
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(data - data);
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5ACU));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5ACU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5B0U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5B0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5A4U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5A4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    int_restore(slot_a);
    return acc;
}

/**
 * @brief mem_pool_get_typed_block @ F0BB:01A7 (phys 0xF0D57, 387 B, 138 insns)
 *        Atomically allocate typed message block from low-RAM pool
 */
uint16_t mem_pool_get_typed_block(uint16_t arg_a, uint16_t arg_b)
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
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    src = (uint16_t)(arg_b);
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5A4U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5A4U + 2U));
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_001C; }
    fatal_panic_vector();
L_001C:
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + 7U);
    acc = (uint16_t)(acc >> (1U & 0x1FU));
    src = (uint16_t)(acc);
    base = (uint16_t)(arg_a);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF0BBU, 0x5A8U));
    seg_es = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) >= (int16_t)(0U)) { goto L_0045; }
L_003E:
    acc = (uint16_t)(acc - acc);
    data = (uint16_t)(acc);
    goto L_017D;
L_0045:
    acc = (uint16_t)int_disable();
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    base = (uint16_t)(arg_a);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF0BBU, 0x5A8U));
    seg_es = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
L_007D:
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((int16_t)(src) <= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0093; }
    goto L_013D;
L_0093:
    if ((int16_t)(src) >= (int16_t)(0x0010U)) { goto L_009B; }
    src = (uint16_t)(0x0010U);
L_009B:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - src);
    if ((int16_t)(acc) >= (int16_t)(0x0010U)) { goto L_00BE; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(data));
    goto L_00DB;
L_00BE:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - src));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + dst);
    data = (uint16_t)(slot_a);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(src);
    acc = (uint16_t)(0U - acc);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_00DB:
    acc = (uint16_t)(slot_e);
    acc = (uint16_t)(acc & 0x0200U);
    if ((uint16_t)(acc) != (uint16_t)(0x0200U)) { goto L_00F3; }
    base = (uint16_t)(mem_read16(0xF0BBU, 0x5B8U));
    seg_es = mem_read16(0xF0BBU, (uint16_t)(0x5B8U + 2U));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, base));
    goto L_00FF;
L_00F3:
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5B8U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5B8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
L_00FF:
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(acc));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(slot_d);
    data = (uint16_t)(slot_c);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    int_restore(slot_e);
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    acc = (uint16_t)(acc + 6U);
    goto L_017D;
L_013D:
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_016B; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_ds, dst))) { goto L_016B; }
    int_restore(slot_e);
    goto L_003E;
L_016B:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    goto L_007D;
L_017D:
    return acc;
}

/**
 * @brief mem_pool_free_block @ F0BB:032A (phys 0xF0EDA, 489 B, 176 insns)
 *        Atomically return block to low-RAM memory pool
 */
uint16_t mem_pool_free_block(uint16_t arg_a, uint16_t arg_b)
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
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc - 6U);
    arg_a = (uint16_t)(acc);
    arg_b = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) >= (int16_t)(0U)) { goto L_0057; }
    base = (uint16_t)(mem_read16(0xF0BBU, 0x5A4U));
    seg_es = mem_read16(0xF0BBU, (uint16_t)(0x5A4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(acc) >= (uint16_t)(mem_read16(seg_es, base))) { goto L_0057; }
    slot_d = (uint16_t)(acc);
    dst = (uint16_t)(slot_d);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    cnt = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base & 0U);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc & 0U);
    if ((uint16_t)(data) != (uint16_t)(cnt)) { goto L_0057; }
    if ((uint16_t)(acc) == (uint16_t)(base)) { goto L_005C; }
L_0057:
    fatal_panic_vector();
L_005C:
    acc = (uint16_t)int_disable();
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    src = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF0BBU, 0x5A8U));
    seg_es = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) >= (int16_t)(0U)) { goto L_00B8; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(data));
    goto L_01D8;
L_00B8:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
L_00D6:
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    if ((uint16_t)(acc) < (uint16_t)(slot_b)) { goto L_00EF; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)))) { goto L_0118; }
L_00EF:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    if ((uint16_t)(acc) > (uint16_t)(slot_b)) { goto L_010D; }
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)))) { goto L_0118; }
    if ((uint16_t)(acc) > (uint16_t)(slot_b)) { goto L_0118; }
L_010D:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    goto L_00D6;
L_0118:
    base = (uint16_t)(slot_b);
    seg_es = seg_ds;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + dst);
    data = (uint16_t)(arg_b);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 8U)))) { goto L_0171; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 6U)))) { goto L_0171; }
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 6U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(base + 6U) + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + acc));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)))) { goto L_0151; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)))) { goto L_015A; }
L_0151:
    base = (uint16_t)(slot_b);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 6U)));
    seg_ds = mem_read16(seg_es, (uint16_t)((uint16_t)(base + 6U) + 2U));
    goto L_0174;
L_015A:
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(data));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    goto L_0183;
L_0171:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
L_0174:
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(data));
L_0183:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + dst);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(arg_b)) { goto L_01AE; }
    if ((uint16_t)(acc) != (uint16_t)(arg_a)) { goto L_01AE; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + acc));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    goto L_01B4;
L_01AE:
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
L_01B4:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(data));
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
L_01D8:
    int_restore(slot_c);
    return acc;
}

/**
 * @brief mem_pool_check_integrity @ F0BB:0513 (phys 0xF10C3, 173 B, 65 insns)
 *        Check low-RAM memory pool free-list integrity
 */
uint16_t mem_pool_check_integrity(uint16_t arg_a)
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
    bool carry_flag = false;
    (void)slot_a;
    (void)slot_b;
    (void)slot_c;
    src = (uint16_t)(arg_a);
    dst = (uint16_t)(mem_read16(0xF0BBU, 0x5A4U));
    seg_ds = mem_read16(0xF0BBU, (uint16_t)(0x5A4U + 2U));
    if ((uint16_t)(src) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0019; }
    fatal_panic_vector();
L_0019:
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xF0BBU, 0x5A8U));
    data = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc & 0U);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    cnt = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(base);
    slot_a = (uint16_t)(cnt);
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF0BBU, 0x5A8U));
    seg_ds = (uint16_t)(mem_read16(0xF0BBU, 0x5AAU));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xF0BBU, 0x5B4U));
    seg_es = (uint16_t)(mem_read16(0xF0BBU, 0x5B6U));
    acc = (uint16_t)(mem_read16(seg_es, base));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) | lo8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) - mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, src) - (uint16_t)carry_flag));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + hi8(acc)));
    base = set_lo8(base, (uint8_t)(lo8(base) - mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x2701U)) - (uint16_t)carry_flag));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ss, (uint16_t)(frame_bp + src)) - (uint16_t)carry_flag));
    data = set_hi8(data, (uint8_t)(hi8(data) + lo8(cnt)));
    dst = (uint16_t)(dst - dst - (uint16_t)carry_flag);
    return acc;
}

/**
 * @brief heap_init @ F117:0000 (phys 0xF1170, 317 B, 113 insns)
 *        Initialize dynamic heap allocator (seg 0x4000..0x5F00/0x7F00)
 */
uint16_t heap_init(uint16_t arg_a, uint16_t arg_b)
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
    uint16_t slot_e = 0U;
    (void)slot_c;
    (void)slot_d;
    src = (uint16_t)(arg_b);
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF117U, 0xAE0U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc - 1U);
    if ((int16_t)(mem_read16(0xF117U, 0xAE2U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF117U, 0xAE2U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF117U, 0xAE2U))); }
    acc = (uint16_t)(acc + 1U);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc - slot_a);
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    if ((uint16_t)(acc) >= (uint16_t)(0x0064U)) { goto L_0033; }
    fatal_panic_vector();
L_0033:
    acc = (uint16_t)(arg_a);
    cnt = (uint16_t)(0x0010U);
L_003A:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_003A; }
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE8U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    base = (uint16_t)(mem_read16(0xF117U, 0xAF0U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF0U + 2U));
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc - mem_read16(seg_es, base));
    cnt = set_lo8(cnt, (uint8_t)(4U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    if ((int16_t)(mem_read16(0xF117U, 0xAE2U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF117U, 0xAE2U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF117U, 0xAE2U))); }
    dst = (uint16_t)(mem_read16(0xF117U, 0xAECU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAECU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc - slot_a);
    cnt = set_lo8(cnt, (uint8_t)(6U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    arg_a = (uint16_t)(arg_a + acc);
    acc = (uint16_t)(arg_a);
    cnt = (uint16_t)(0x0010U);
L_0079:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0079; }
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF4U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    base = (uint16_t)(mem_read16(0xF117U, 0xAF4U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF4U + 2U));
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(seg_es, base));
    data = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + 0xFFFFU);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(seg_es, base));
    data = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    dst = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + acc);
    seg_es = (uint16_t)(slot_b);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    mem_write16(seg_es, (uint16_t)(base - 4U), (uint16_t)(acc));
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    memset_far_words(mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), 0xFFFFU, src);
    dst = (uint16_t)(mem_read16(0xF117U, 0xB04U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB04U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    dst = (uint16_t)(mem_read16(0xF117U, 0xB08U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB08U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    return acc;
}

/**
 * @brief heap_block_get_size @ F117:013D (phys 0xF12AD, 77 B, 33 insns)
 *        Read paragraph size field from heap block header
 */
uint16_t heap_block_get_size(void)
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
    (void)cnt;
    dst = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_0018:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) >= (int16_t)(0U)) { goto L_0041; }
    src = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    slot_b = (uint16_t)(slot_b + acc);
    base = (uint16_t)(slot_b);
    cnt = (uint16_t)(slot_a);
    if ((uint16_t)(base) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_0018; }
    acc = (uint16_t)(acc - acc);
    data = (uint16_t)(acc);
    goto L_0047;
L_0041:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
L_0047:
    return acc;
}

/**
 * @brief heap_block_set_header @ F117:018A (phys 0xF12FA, 78 B, 34 insns)
 *        Write size and link fields to heap block header
 */
uint16_t heap_block_set_header(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    (void)cnt;
    (void)data;
    src = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_0016; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    goto L_001D;
L_0016:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
L_0019:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
L_001D:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    arg_a = (uint16_t)(arg_a + acc);
    base = (uint16_t)(arg_a);
    cnt = (uint16_t)(arg_b);
    if ((uint16_t)(base) <= (uint16_t)(mem_read16(seg_es, src))) { goto L_0035; }
    acc = (uint16_t)(acc - acc);
    data = (uint16_t)(acc);
    goto L_004A;
L_0035:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) >= (int16_t)(0U)) { goto L_0044; }
    src = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    goto L_0019;
L_0044:
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
L_004A:
    return acc;
}

/**
 * @brief heap_block_get_next @ F117:01D8 (phys 0xF1348, 91 B, 39 insns)
 *        Return next block segment pointer in heap chain
 */
uint16_t heap_block_get_next(void)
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
    (void)cnt;
    dst = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_0018:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_003F; }
    src = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    slot_b = (uint16_t)(slot_b - acc);
    base = (uint16_t)(slot_b);
    cnt = (uint16_t)(slot_a);
    if ((uint16_t)(base) >= (uint16_t)(mem_read16(seg_es, src))) { goto L_0018; }
    acc = (uint16_t)(acc - acc);
    data = (uint16_t)(acc);
    goto L_0055;
L_003F:
    src = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, src));
    dst = (uint16_t)(0U - dst);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    acc = (uint16_t)(acc + 4U);
    acc = (uint16_t)(acc - dst);
L_0055:
    return acc;
}

/**
 * @brief heap_block_get_prev @ F117:0233 (phys 0xF13A3, 89 B, 38 insns)
 *        Return previous block segment pointer in heap chain
 */
uint16_t heap_block_get_prev(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    bool carry_flag = false;
    (void)base;
    (void)cnt;
    (void)data;
    (void)seg_es;
    dst = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    arg_a = (uint16_t)(arg_a - 4U);
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
L_0016:
    if (!carry_flag) { goto L_001E; }
    acc = (uint16_t)(acc - acc);
    data = (uint16_t)(acc);
    goto L_0055;
L_001E:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_003F; }
    src = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    arg_a = (uint16_t)(arg_a - acc);
    base = (uint16_t)(arg_a);
    cnt = (uint16_t)(arg_b);
    goto L_0016;
L_003F:
    src = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, src));
    dst = (uint16_t)(0U - dst);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc + 4U);
    acc = (uint16_t)(acc - dst);
L_0055:
    return acc;
}

/**
 * @brief heap_find_free_block @ F117:028C (phys 0xF13FC, 126 B, 51 insns)
 *        Search dynamic heap free list for first-fit block
 */
uint16_t heap_find_free_block(void)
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
    (void)slot_c;
    base = (uint16_t)(mem_read16(0xF117U, 0xB08U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB08U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    src = (uint16_t)(acc);
    slot_a = (uint16_t)(acc);
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 2U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    base = (uint16_t)(slot_a);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + acc);
    seg_ds = (uint16_t)(slot_b);
    acc = (uint16_t)(mem_read16(seg_ds, base));
    if ((uint16_t)(acc) == (uint16_t)(0xFFFFU)) { goto L_003E; }
    base = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    goto L_0078;
L_003E:
    base = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    dst = (uint16_t)(mem_read16(seg_ds, base));
L_0045:
    src = (uint16_t)(src + 1U);
    cnt = (uint16_t)(src);
    if ((uint16_t)(dst) > (uint16_t)(cnt)) { goto L_004E; }
    src = (uint16_t)(src - src);
L_004E:
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, base));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 2U)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + acc);
    seg_ds = (uint16_t)(slot_b);
    acc = (uint16_t)(mem_read16(seg_ds, base));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_0045; }
    base = (uint16_t)(mem_read16(0xF117U, 0xB08U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB08U + 2U));
    mem_write16(seg_ds, base, (uint16_t)(src));
    acc = (uint16_t)(slot_a);
L_0078:
    return acc;
}

/**
 * @brief heap_coalesce_adjacent @ F117:030A (phys 0xF147A, 59 B, 26 insns)
 *        Coalesce adjacent free blocks in dynamic heap
 */
uint16_t heap_coalesce_adjacent(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    bool carry_flag = false;
    base = (uint16_t)(mem_read16(0xF117U, 0xAE8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAE8U + 2U));
    src = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc - mem_read16(seg_ds, src));
    data = (uint16_t)(data - data);
    if ((mem_read16(0xF117U, 0xB0CU)) != 0U) { uint32_t num = ((uint32_t)data << 16) | acc; acc = (uint16_t)(num / (mem_read16(0xF117U, 0xB0CU))); data = (uint16_t)(num % (mem_read16(0xF117U, 0xB0CU))); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(dst);
    cnt = (uint16_t)(0x0016U);
L_0026:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0026; }
    acc = (uint16_t)(acc + mem_read16(seg_es, base));
    data = (uint16_t)(data + mem_read16(seg_es, (uint16_t)(base + 2U)) + (uint16_t)carry_flag);
    data = (uint16_t)(data);
    acc = (uint16_t)(acc);
    return acc;
}

/**
 * @brief heap_update_hw_guard @ F117:0345 (phys 0xF14B5, 34 B, 18 insns)
 *        Write dynamic heap guard/status word to hardware port
 */
uint16_t heap_update_hw_guard(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(arg_a);
    dst = (uint16_t)(arg_b);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + 0x1800U);
    outw(acc, dst);
    return acc;
}

/**
 * @brief heap_alloc_paragraphs @ F117:0367 (phys 0xF14D7, 353 B, 133 insns)
 *        Lock VRTX and allocate paragraph-aligned block from dynamic heap
 */
uint16_t heap_alloc_paragraphs(uint16_t arg_a, uint16_t arg_b)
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
    uint16_t slot_e = 0U;
    src = (uint16_t)(arg_a);
    vrtx_lock();
    slot_c = (uint16_t)(0xFFFFU);
    base = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    dst = (uint16_t)(mem_read16(0xF117U, 0xB04U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB04U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_es, base))) { goto L_0029; }
    goto L_0153;
L_0029:
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc - 1U);
    if ((int16_t)(mem_read16(0xF117U, 0xB0EU)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF117U, 0xB0EU))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF117U, 0xB0EU))); }
    acc = (uint16_t)(acc + 1U);
    src = (uint16_t)(acc);
    acc = (uint16_t)heap_block_get_size();
L_003A:
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) == 0U) { goto L_0057; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((int16_t)(src) <= (int16_t)(mem_read16(seg_ds, dst))) { goto L_0057; }
    acc = (uint16_t)heap_block_set_header(dst, data);
    goto L_003A;
L_0057:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc | slot_a);
    if ((acc) != 0U) { goto L_0062; }
    goto L_0153;
L_0062:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((int16_t)(src) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_009E; }
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + dst);
    data = (uint16_t)(slot_a);
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    cnt = (uint16_t)(acc);
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base - src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + cnt);
    base = (uint16_t)(base + dst);
    seg_es = (uint16_t)(slot_a);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - src);
    mem_write16(seg_es, (uint16_t)(base - 4U), (uint16_t)(acc));
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_009E:
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + slot_b);
    seg_ds = (uint16_t)(slot_a);
    acc = (uint16_t)(src);
    acc = (uint16_t)(0U - acc);
    mem_write16(seg_ds, (uint16_t)(dst - 4U), (uint16_t)(acc));
    dst = (uint16_t)(slot_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)heap_find_free_block();
    slot_c = (uint16_t)(acc);
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    base = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    acc = (uint16_t)(acc - mem_read16(seg_es, base));
    data = (uint16_t)(data - data);
    if ((mem_read16(0xF117U, 0xB0CU)) != 0U) { uint32_t num = ((uint32_t)data << 16) | acc; acc = (uint16_t)(num / (mem_read16(0xF117U, 0xB0CU))); data = (uint16_t)(num % (mem_read16(0xF117U, 0xB0CU))); }
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc & 0xF000U);
    acc = (uint16_t)(acc | slot_c);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    acc = (uint16_t)(arg_b);
    cnt = set_lo8(cnt, (uint8_t)(0x0CU));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    cnt = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc & 0x0FFFU);
    acc = (uint16_t)(acc | cnt);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    acc = (uint16_t)(acc & 0xF000U);
    cnt = set_lo8(cnt, (uint8_t)(0x0CU));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    if ((uint16_t)(acc) == (uint16_t)(0x000FU)) { goto L_014C; }
    dst = (uint16_t)(mem_read16(0xF117U, 0xAECU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAECU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_d = (uint16_t)(acc);
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + slot_d);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc & 0xF000U);
    cnt = set_lo8(cnt, (uint8_t)(0x0CU));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    acc = (uint16_t)heap_update_hw_guard(acc, acc);
L_014C:
    dst = (uint16_t)(mem_read16(0xF117U, 0xB04U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB04U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + src));
L_0153:
    vrtx_unlock();
    acc = (uint16_t)(slot_c);
    return acc;
}

/**
 * @brief heap_free_paragraphs @ F117:04C8 (phys 0xF1638, 259 B, 94 insns)
 *        Lock VRTX and free block back to dynamic heap
 */
uint16_t heap_free_paragraphs(uint16_t arg_a)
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
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_c;
    (void)slot_e;
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) >= (uint16_t)(mem_read16(seg_ds, dst))) { goto L_002C; }
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_0031; }
L_002C:
    fatal_panic_vector();
L_0031:
    vrtx_lock();
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_f);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    src = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF117U, 0xB04U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB04U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - src));
    dst = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + slot_b);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0098; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_0098; }
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
L_0098:
    dst = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(acc) <= (uint16_t)(mem_read16(seg_ds, dst))) { goto L_00C3; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    dst = (uint16_t)(dst - 4U);
    slot_d = (uint16_t)(dst);
    slot_c = (uint16_t)(seg_ds);
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_00C3; }
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    slot_b = (uint16_t)(slot_b - acc);
L_00C3:
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + slot_b);
    seg_ds = (uint16_t)(slot_a);
    acc = (uint16_t)(src);
    mem_write16(seg_ds, (uint16_t)(dst - 4U), (uint16_t)(acc));
    dst = (uint16_t)(slot_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    mem_write16(seg_ds, dst, (uint16_t)(0xFFFFU));
    dst = (uint16_t)(mem_read16(0xF117U, 0xB08U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB08U + 2U));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    vrtx_unlock();
    return acc;
}

/**
 * @brief heap_query_largest_free @ F117:05CB (phys 0xF173B, 109 B, 43 insns)
 *        Return largest contiguous free block in dynamic heap
 */
uint16_t heap_query_largest_free(uint16_t arg_a)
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
    bool carry_flag = false;
    src = (uint16_t)(arg_a);
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    if ((uint16_t)(src) >= (uint16_t)(mem_read16(seg_ds, dst))) { goto L_002B; }
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0xFFFFU)) { goto L_0030; }
L_002B:
    fatal_panic_vector();
L_0030:
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    base = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(seg_es, base));
    seg_ds = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(data - data);
    cnt = (uint16_t)(0x0016U);
L_0057:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0057; }
    acc = (uint16_t)(acc + slot_b);
    data = (uint16_t)(data + slot_a + (uint16_t)carry_flag);
    data = (uint16_t)(data);
    acc = (uint16_t)(acc);
    return acc;
}

/**
 * @brief heap_compact_forward @ F117:0638 (phys 0xF17A8, 455 B, 169 insns)
 *        Compact dynamic heap blocks forward during reallocation
 */
uint16_t heap_compact_forward(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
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
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_e;
    acc = (uint16_t)heap_block_set_header(arg_a, arg_b);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) != 0U) { goto L_002F; }
    dst = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc + 4U);
    goto L_0032;
L_002F:
    acc = (uint16_t)(slot_c);
L_0032:
    acc = (uint16_t)(acc - arg_c);
    data = (uint16_t)(data - data);
    if ((mem_read16(0xF117U, 0xB0CU)) != 0U) { uint32_t num = ((uint32_t)data << 16) | acc; acc = (uint16_t)(num / (mem_read16(0xF117U, 0xB0CU))); data = (uint16_t)(num % (mem_read16(0xF117U, 0xB0CU))); }
    src = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    memcpy_far_words(dst, arg_b, arg_c, arg_d, acc);
    acc = (uint16_t)(slot_c);
    acc = (uint16_t)(acc | slot_b);
    if ((acc) == 0U) { goto L_006D; }
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(slot_a + acc);
L_006D:
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + arg_a);
    seg_es = (uint16_t)(arg_b);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    cnt = (uint16_t)(acc);
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + cnt);
    dst = (uint16_t)(dst + arg_a);
    seg_ds = (uint16_t)(arg_b);
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(dst - 4U), (uint16_t)(acc));
    mem_write16(seg_es, base, (uint16_t)(acc));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
L_00A5:
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) < (int16_t)(0U)) { goto L_00B0; }
    goto L_0152;
L_00B0:
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    base = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 2U)));
    dst = (uint16_t)(dst & 0x0FFFU);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + acc);
    seg_ds = (uint16_t)(slot_d);
    base = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - mem_read16(seg_es, base));
    data = (uint16_t)(data - data);
    if ((mem_read16(0xF117U, 0xB0CU)) != 0U) { uint32_t num = ((uint32_t)data << 16) | acc; acc = (uint16_t)(num / (mem_read16(0xF117U, 0xB0CU))); data = (uint16_t)(num % (mem_read16(0xF117U, 0xB0CU))); }
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc & 0xF000U);
    cnt = set_lo8(cnt, (uint8_t)(0x0CU));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    if ((uint16_t)(acc) == (uint16_t)(0x000FU)) { goto L_0141; }
    dst = (uint16_t)(mem_read16(0xF117U, 0xAECU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAECU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_f = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    base = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 2U)));
    dst = (uint16_t)(dst & 0x0FFFU);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + acc);
    seg_ds = (uint16_t)(slot_d);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + slot_f);
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc & 0xF000U);
    cnt = set_lo8(cnt, (uint8_t)(0x0CU));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    acc = (uint16_t)heap_update_hw_guard(acc, acc);
L_0141:
    dst = (uint16_t)(slot_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    slot_c = (uint16_t)(slot_c + acc);
    goto L_00A5;
L_0152:
    if ((int16_t)(src) <= (int16_t)(0x0040U)) { goto L_0192; }
    acc = (uint16_t)heap_coalesce_adjacent(arg_c, arg_d);
    acc = (uint16_t)heap_coalesce_adjacent(arg_a, arg_b);
    memcpy_far_words(acc, data, 0U, 0U, 0U);
    src = (uint16_t)(src - 0x0040U);
    arg_c = (uint16_t)(arg_c + 0x0100U);
    arg_a = (uint16_t)(arg_a + 0x0100U);
    goto L_0152;
L_0192:
    acc = (uint16_t)(src);
    cnt = set_lo8(cnt, (uint8_t)(9U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    acc = (uint16_t)heap_coalesce_adjacent(arg_c, arg_d);
    acc = (uint16_t)heap_coalesce_adjacent(arg_a, arg_b);
    memcpy_far_words(acc, data, 0U, 0U, 0U);
    return acc;
}

/**
 * @brief heap_compact_backward @ F117:07FF (phys 0xF196F, 408 B, 160 insns)
 *        Compact dynamic heap blocks backward during reallocation
 */
uint16_t heap_compact_backward(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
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
    uint16_t slot_e = 0U;
    (void)slot_a;
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    src = (uint16_t)(acc);
    acc = (uint16_t)(src);
    cnt = set_lo8(cnt, (uint8_t)(9U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    acc = (uint16_t)heap_coalesce_adjacent(dst, arg_d);
    acc = (uint16_t)heap_coalesce_adjacent(arg_a, arg_b);
    memcpy_far_words(acc, data, 0U, 0U, 0U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((int16_t)(src) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_007A; }
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + dst);
    data = (uint16_t)(arg_b);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    cnt = (uint16_t)(acc);
    base = (uint16_t)(mem_read16(seg_ds, dst));
    base = (uint16_t)(base - src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + cnt);
    base = (uint16_t)(base + dst);
    seg_es = (uint16_t)(arg_b);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - src);
    mem_write16(seg_es, (uint16_t)(base - 4U), (uint16_t)(acc));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
L_007A:
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + arg_a);
    seg_ds = (uint16_t)(arg_b);
    acc = (uint16_t)(src);
    acc = (uint16_t)(0U - acc);
    mem_write16(seg_ds, (uint16_t)(dst - 4U), (uint16_t)(acc));
    dst = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    base = (uint16_t)(arg_c);
    seg_es = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(base + 2U)));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF117U, 0xB00U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB00U + 2U));
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + base);
    data = (uint16_t)(arg_d);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, dst))) { goto L_00C0; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_00C0; }
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
L_00C0:
    dst = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(arg_d);
    acc = (uint16_t)(acc - 4U);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_00EB; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, dst)) <= (int16_t)(0U)) { goto L_00EB; }
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    arg_c = (uint16_t)(arg_c - acc);
L_00EB:
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + arg_c);
    seg_ds = (uint16_t)(arg_d);
    acc = (uint16_t)(src);
    mem_write16(seg_ds, (uint16_t)(dst - 4U), (uint16_t)(acc));
    dst = (uint16_t)(arg_c);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 2U)));
    dst = (uint16_t)(dst & 0x0FFFU);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + acc);
    seg_ds = (uint16_t)(slot_c);
    base = (uint16_t)(mem_read16(0xF117U, 0xAFCU));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAFCU + 2U));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    acc = (uint16_t)(acc - mem_read16(seg_es, base));
    data = (uint16_t)(data - data);
    if ((mem_read16(0xF117U, 0xB0CU)) != 0U) { uint32_t num = ((uint32_t)data << 16) | acc; acc = (uint16_t)(num / (mem_read16(0xF117U, 0xB0CU))); data = (uint16_t)(num % (mem_read16(0xF117U, 0xB0CU))); }
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc & 0xF000U);
    cnt = set_lo8(cnt, (uint8_t)(0x0CU));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    if ((uint16_t)(acc) == (uint16_t)(0x000FU)) { goto L_0192; }
    dst = (uint16_t)(mem_read16(0xF117U, 0xAECU));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAECU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xF117U, 0xAF8U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAF8U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    dst = (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 2U)));
    dst = (uint16_t)(dst & 0x0FFFU);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + acc);
    seg_ds = (uint16_t)(slot_c);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc + slot_e);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    acc = (uint16_t)(acc & 0xF000U);
    cnt = set_lo8(cnt, (uint8_t)(0x0CU));
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    acc = (uint16_t)heap_update_hw_guard(acc, acc);
L_0192:
    return acc;
}

/**
 * @brief heap_realloc_paragraphs @ F117:0997 (phys 0xF1B07, 377 B, 136 insns)
 *        Lock VRTX and resize allocated dynamic heap block
 */
uint16_t heap_realloc_paragraphs(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h, uint16_t arg_i)
{
    (void)arg_a;
    (void)arg_b;
    (void)arg_c;
    (void)arg_d;
    (void)arg_e;
    (void)arg_f;
    (void)arg_g;
    (void)arg_h;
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
    bool carry_flag = false;
    vrtx_lock();
    dst = (uint16_t)(mem_read16(0xF117U, 0xB04U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xB04U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_001A; }
    goto L_013E;
L_001A:
    src = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_es, src))) { goto L_0029; }
    goto L_013E;
L_0029:
    src = (uint16_t)(mem_read16(0xF117U, 0xB04U));
    seg_es = mem_read16(0xF117U, (uint16_t)(0xB04U + 2U));
    dst = (uint16_t)(mem_read16(0xF117U, 0xAE4U));
    seg_ds = mem_read16(0xF117U, (uint16_t)(0xAE4U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - mem_read16(seg_es, src));
    slot_i = (uint16_t)(acc);
    acc = (uint16_t)heap_block_get_size();
L_0040:
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    acc = (uint16_t)heap_block_get_next();
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(slot_d);
    data = (uint16_t)(slot_c);
    if ((uint16_t)(acc) < (uint16_t)(slot_b)) { goto L_005F; }
    goto L_013E;
L_005F:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(slot_i)) { goto L_006C; }
    goto L_013E;
L_006C:
    slot_h = (uint16_t)(0U);
    slot_g = (uint16_t)(0U);
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + dst);
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
L_0082:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(slot_e)) { goto L_0092; }
    if ((uint16_t)(acc) == (uint16_t)(slot_f)) { goto L_00E6; }
L_0092:
    src = (uint16_t)(slot_d);
    seg_es = seg_ds;
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(seg_es, src))) { goto L_00AD; }
    slot_h = (uint16_t)(0U);
    slot_g = (uint16_t)(0U);
    goto L_00E6;
L_00AD:
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc | slot_g);
    if ((acc) != 0U) { goto L_00D0; }
    src = (uint16_t)(slot_d);
    seg_es = seg_ds;
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(0U - acc);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_es, src))) { goto L_00D0; }
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_h = (uint16_t)(acc);
    slot_g = (uint16_t)(data);
L_00D0:
    acc = (uint16_t)heap_block_get_prev(slot_b, slot_a);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    goto L_0082;
L_00E6:
    acc = (uint16_t)(slot_h);
    acc = (uint16_t)(acc | slot_g);
    if ((acc) == 0U) { goto L_00FA; }
    acc = (uint16_t)(slot_h);
    data = (uint16_t)(slot_g);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_00FA:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(slot_e)) { goto L_0119; }
    if ((uint16_t)(acc) != (uint16_t)(slot_f)) { goto L_0119; }
    acc = (uint16_t)heap_compact_forward(0U, 0U, 0U, 0U);
    goto L_012A;
L_0119:
    acc = (uint16_t)heap_compact_backward(slot_d, slot_c, slot_b, slot_a);
L_012A:
    stk_sp = (uint16_t)(stk_sp + 8U);
    acc = (uint16_t)heap_block_set_header(slot_d, slot_c);
    goto L_0040;
L_013E:
    vrtx_unlock();
    return acc;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x10U));
    arg_i = set_lo8(arg_i, (uint8_t)(lo8(arg_i) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src)) + (uint16_t)carry_flag));
    src = (uint16_t)(src - 1U);
    data = set_lo8(data, (uint8_t)(lo8(data) - mem_read8(seg_ds, 0x4E00U) - (uint16_t)carry_flag));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) - mem_read8(seg_ss, (uint16_t)(frame_bp + src - 0x31FBU)) - (uint16_t)carry_flag));
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) - acc - (uint16_t)carry_flag));
    arg_i = set_lo8(arg_i, (uint8_t)(lo8(arg_i) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    src = (uint16_t)(src - 1U);
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    arg_i = set_lo8(arg_i, (uint8_t)(lo8(arg_i) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | 0U));
    src = (uint16_t)(src - 1U);
    base = set_lo8(base, (uint8_t)(lo8(base) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    arg_i = set_lo8(arg_i, (uint8_t)(lo8(arg_i) + lo8(cnt)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + src)) - (uint16_t)carry_flag));
    src = (uint16_t)(src - 1U);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, src) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    return acc;
}

/**
 * @brief wca_ring_dequeue_desc @ F1C8:0000 (phys 0xF1C80, 96 B, 43 insns)
 *        Program A16 WCA (0x1006 offset, 0x1004 compression factor, 0x1000 U724 mode)
 *        and A15 MMU SAG (0x1846 MPR, 0x1840 AC, 0x1842 MLR, 0x1860 SMR command)
 *        after polling 0x1000 bits [1:0] == 0 (WCA idle).
 *        Handshaked SAG Write Display (SMR 0x0200) streams words (or WCA min/max
 *        pairs when 0x1000 bit 0 = 1) with DSY IBCS backpressure -> INT 0x28.
 */
uint16_t wca_ring_dequeue_desc(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    bool carry_flag = false;
    data = (uint16_t)(0x1000U);
L_0006:
    acc = (uint16_t)(inw(data));
    acc = (uint16_t)(acc & 3U);
    if ((uint16_t)(acc) != (uint16_t)(0U)) { goto L_0006; }
    data = (uint16_t)(0x1006U);
    acc = (uint16_t)(arg_b);
    outw(data, (uint16_t)(acc));
    data = (uint16_t)(0x1004U);
    acc = (uint16_t)(arg_c);
    outw(data, (uint16_t)(acc));
    data = (uint16_t)(0x1000U);
    acc = (uint16_t)(arg_d);
    outw(data, (uint16_t)(acc));
    cnt = set_lo8(cnt, (uint8_t)(4U));
    acc = (uint16_t)(arg_e);
    base = (uint16_t)(acc);
    acc = (uint16_t)(acc >> (lo8(cnt) & 0x1FU));
    acc = (uint16_t)(acc + arg_f);
    acc = (uint16_t)(acc & 0x3FFFU);
    acc = (uint16_t)(acc >> (1U & 0x1FU));
    if (!carry_flag) { goto L_003B; }
    base = (uint16_t)(base | 0x0010U);
L_003B:
    data = (uint16_t)(0x1846U);
    outw(data, (uint16_t)(acc));
    acc = (uint16_t)(base);
    acc = (uint16_t)(acc & 0x001FU);
    acc = (uint16_t)(acc >> (1U & 0x1FU));
    data = (uint16_t)(0x1840U);
    outw(data, (uint16_t)(acc));
    data = (uint16_t)(0x1842U);
    acc = (uint16_t)(acc + arg_g);
    outw(data, (uint16_t)(acc));
    data = (uint16_t)(0x1860U);
    acc = (uint16_t)(inw(data));
    acc = (uint16_t)(acc & 0x0063U);
    acc = (uint16_t)(acc | arg_a);
    outw(data, (uint16_t)(acc));
    return acc;
}

/**
 * @brief wca_ring_enqueue_desc @ F1C8:0060 (phys 0xF1CE0, 48 B, 20 insns)
 *        Enqueue DMA descriptor into WCA ring queue
 */
uint16_t wca_ring_enqueue_desc(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_b;
    (void)arg_d;
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    (void)data;
    dst = (uint16_t)(arg_c);
    seg_es = seg_ds;
    src = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    cnt = (uint16_t)(arg_e);
    rep_movsw_far(seg_es, &dst, seg_ds, &src, &cnt, false);
    return acc;
    frame_bp = (uint16_t)(stk_sp);
    data = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 6U)));
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 8U)));
    return acc;
}

/**
 * @brief ipc_recv_msg @ F2EB:0000 (phys 0xF2EB0, 335 B, 109 insns)
 *        Receive message from inter-task IPC queue (blocking)
 */
uint16_t ipc_recv_msg(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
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
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    (void)slot_h;
    (void)slot_j;
    acc = (uint16_t)(arg_e);
    slot_d = (uint16_t)(acc);
    if ((int16_t)(arg_a) < (int16_t)(0U)) { goto L_001A; }
    if ((int16_t)(arg_a) <= (int16_t)(0x0064U)) { goto L_001F; }
L_001A:
    fatal_panic_vector();
L_001F:
    acc = (uint16_t)(arg_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF2EBU, 0x82AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xF2EBU, 0x826U));
    data = (uint16_t)(mem_read16(0xF2EBU, 0x828U));
    slot_i = (uint16_t)(acc);
    slot_h = (uint16_t)(data);
    acc = (uint16_t)vrtx_qpend_msg(arg_a, arg_e);
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) != 0U) { goto L_0052; }
    goto L_0146;
L_0052:
    slot_d = (uint16_t)(1U);
    if ((uint16_t)(arg_d) == (uint16_t)(0U)) { goto L_0092; }
    if (((arg_d) & (1U)) == 0U) { goto L_0078; }
    acc = (uint16_t)memchr_far_index(0U, 0U, 0U);
    goto L_008F;
L_0078:
    acc = (uint16_t)(arg_d);
    acc = (uint16_t)(((int16_t)(acc)) >> (1U & 0x1FU));
    memcpy_far_words(arg_b, arg_c, slot_f, slot_e, acc);
L_008F:
    stk_sp = (uint16_t)(stk_sp + 0x000AU);
L_0092:
    acc = (uint16_t)int_disable();
    slot_g = (uint16_t)(acc);
    dst = (uint16_t)(slot_i);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U))) < (int16_t)(0U)) { goto L_00A6; }
    goto L_0135;
L_00A6:
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)) + 1U));
    slot_b = (uint16_t)(0xFFE2U);
    slot_c = (uint16_t)(0xFFFFU);
    slot_a = (uint16_t)(0U);
L_00B8:
    dst = (uint16_t)(mem_read16(0xF2EBU, 0x82CU));
    seg_ds = mem_read16(0xF2EBU, (uint16_t)(0x82CU + 2U));
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_00FD; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xF2EBU, 0x830U));
    data = (uint16_t)(mem_read16(0xF2EBU, 0x832U));
    slot_k = (uint16_t)(acc);
    slot_j = (uint16_t)(data);
    dst = (uint16_t)(slot_k);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(acc) != (uint16_t)(arg_a)) { goto L_00F8; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) <= (int16_t)(slot_b)) { goto L_00F3; }
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(slot_a);
    slot_c = (uint16_t)(acc);
L_00F3:
    dst = (uint16_t)(slot_k);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
L_00F8:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_00B8;
L_00FD:
    if ((uint16_t)(slot_c) == (uint16_t)(0xFFFFU)) { goto L_012E; }
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF2EBU, 0x830U));
    seg_ds = (uint16_t)(mem_read16(0xF2EBU, 0x832U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0xFFFFU));
    int_restore(slot_g);
    acc = (uint16_t)vrtx_tresume();
    goto L_0143;
L_012E:
    fatal_panic_vector();
    goto L_0146;
L_0135:
    dst = (uint16_t)(slot_i);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)) + 1U));
    int_restore(slot_g);
L_0143:
    stk_sp = (uint16_t)(stk_sp + 2U);
L_0146:
    acc = (uint16_t)(slot_d);
    return acc;
}

/**
 * @brief ipc_recv_msg_nowait @ F2EB:014F (phys 0xF2FFF, 334 B, 108 insns)
 *        Poll inter-task IPC queue for message (non-blocking)
 */
uint16_t ipc_recv_msg_nowait(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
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
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    (void)slot_h;
    (void)slot_j;
    slot_d = (uint16_t)(0U);
    if ((int16_t)(arg_a) < (int16_t)(0U)) { goto L_0019; }
    if ((int16_t)(arg_a) <= (int16_t)(0x0064U)) { goto L_001E; }
L_0019:
    fatal_panic_vector();
L_001E:
    acc = (uint16_t)(arg_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF2EBU, 0x82AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xF2EBU, 0x826U));
    data = (uint16_t)(mem_read16(0xF2EBU, 0x828U));
    slot_i = (uint16_t)(acc);
    slot_h = (uint16_t)(data);
    acc = (uint16_t)vrtx_qaccept_msg(arg_a, arg_e);
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) != 0U) { goto L_0051; }
    goto L_0145;
L_0051:
    slot_d = (uint16_t)(1U);
    if ((uint16_t)(arg_d) == (uint16_t)(0U)) { goto L_0091; }
    if (((arg_d) & (1U)) == 0U) { goto L_0077; }
    acc = (uint16_t)memchr_far_index(0U, 0U, 0U);
    goto L_008E;
L_0077:
    acc = (uint16_t)(arg_d);
    acc = (uint16_t)(((int16_t)(acc)) >> (1U & 0x1FU));
    memcpy_far_words(arg_b, arg_c, slot_f, slot_e, acc);
L_008E:
    stk_sp = (uint16_t)(stk_sp + 0x000AU);
L_0091:
    acc = (uint16_t)int_disable();
    slot_g = (uint16_t)(acc);
    dst = (uint16_t)(slot_i);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U))) < (int16_t)(0U)) { goto L_00A5; }
    goto L_0134;
L_00A5:
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)) + 1U));
    slot_b = (uint16_t)(0xFFE2U);
    slot_c = (uint16_t)(0xFFFFU);
    slot_a = (uint16_t)(0U);
L_00B7:
    dst = (uint16_t)(mem_read16(0xF2EBU, 0x82CU));
    seg_ds = mem_read16(0xF2EBU, (uint16_t)(0x82CU + 2U));
    acc = (uint16_t)(slot_a);
    if ((int16_t)(acc) >= (int16_t)(mem_read16(seg_ds, dst))) { goto L_00FC; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xF2EBU, 0x830U));
    data = (uint16_t)(mem_read16(0xF2EBU, 0x832U));
    slot_k = (uint16_t)(acc);
    slot_j = (uint16_t)(data);
    dst = (uint16_t)(slot_k);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    if ((uint16_t)(acc) != (uint16_t)(arg_a)) { goto L_00F7; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) <= (int16_t)(slot_b)) { goto L_00F2; }
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(slot_a);
    slot_c = (uint16_t)(acc);
L_00F2:
    dst = (uint16_t)(slot_k);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
L_00F7:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_00B7;
L_00FC:
    if ((uint16_t)(slot_c) == (uint16_t)(0xFFFFU)) { goto L_012D; }
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF2EBU, 0x830U));
    seg_ds = (uint16_t)(mem_read16(0xF2EBU, 0x832U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0xFFFFU));
    int_restore(slot_g);
    acc = (uint16_t)vrtx_tresume();
    goto L_0142;
L_012D:
    fatal_panic_vector();
    goto L_0145;
L_0134:
    dst = (uint16_t)(slot_i);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)) + 1U));
    int_restore(slot_g);
L_0142:
    stk_sp = (uint16_t)(stk_sp + 2U);
L_0145:
    acc = (uint16_t)(slot_d);
    return acc;
}

/**
 * @brief ipc_send_msg @ F2EB:029D (phys 0xF314D, 497 B, 168 insns)
 *        Send message over inter-task/IPC queue (274+ callers)
 */
uint16_t ipc_send_msg(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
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
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    (void)slot_d;
    (void)slot_f;
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc + 0x0FFCU);
    if ((uint16_t)(acc) > (uint16_t)(0x000EU)) { goto L_0088; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    (void)int_disable();
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ds, dst));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ds, (uint16_t)(base + src)));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ds, (uint16_t)(base + src)));
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ds, (uint16_t)(base + src)));
    data = (uint16_t)(data + dst);
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + mem_read8(seg_ds, dst)));
    dst = (uint16_t)(dst + data);
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, 0x603U)));
    acc = (uint16_t)(acc + mem_read16(seg_ds, 0x603U));
    acc = (uint16_t)(acc + mem_read16(seg_ds, 0x603U));
    dst = (uint16_t)(dst + mem_read16(seg_ds, (uint16_t)(base + src - 0xFF6U)));
    acc = (uint16_t)(1U);
L_0041:
    acc = (uint16_t)(arg_d);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)(((int16_t)(acc)) >> (1U & 0x1FU));
    acc = (uint16_t)wca_ipc_submit_wave_req(arg_b, arg_c, acc, acc, 0U);
L_0057:
    slot_c = (uint16_t)(acc);
    goto L_01E8;
    acc = (uint16_t)(acc - acc);
    goto L_0041;
    fatal_panic_vector();
    acc = (uint16_t)(arg_d);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)(((int16_t)(acc)) >> (1U & 0x1FU));
    acc = (uint16_t)wca_ipc_wait_transfer_done(arg_b, arg_c, acc, arg_a);
    goto L_0057;
    fatal_panic_vector();
L_0088:
    acc = (uint16_t)(arg_e);
    slot_c = (uint16_t)(acc);
    if ((int16_t)(arg_a) < (int16_t)(0U)) { goto L_009A; }
    if ((int16_t)(arg_a) <= (int16_t)(0x0064U)) { goto L_009F; }
L_009A:
    fatal_panic_vector();
L_009F:
    acc = (uint16_t)(arg_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF2EBU, 0x82AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xF2EBU, 0x826U));
    data = (uint16_t)(mem_read16(0xF2EBU, 0x828U));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_d);
    if ((int16_t)(acc) <= (int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_00C7; }
    fatal_panic_vector();
L_00C7:
    acc = (uint16_t)int_disable();
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U))) <= (int16_t)(0U)) { goto L_0147; }
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)) - 1U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_h = (uint16_t)(acc);
    src = (uint16_t)(slot_e);
    seg_es = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    acc = (uint16_t)(acc + mem_read16(seg_es, (uint16_t)(src + 2U)));
    if ((int16_t)(slot_h) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(slot_h)); data = (uint16_t)(num % (int16_t)(slot_h)); }
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(data));
    int_restore(slot_a);
    slot_c = (uint16_t)(1U);
    if ((uint16_t)(arg_d) == (uint16_t)(0U)) { goto L_0131; }
    if (((arg_d) & (1U)) != 0U) { goto L_0118; }
    goto L_01C1;
L_0118:
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    acc = (uint16_t)memchr_far_index(slot_b, mem_read16(seg_ds, dst), arg_b);
L_012E:
    stk_sp = (uint16_t)(stk_sp + 0x000AU);
L_0131:
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    acc = (uint16_t)vrtx_qpost(arg_a, slot_b, mem_read16(seg_ds, dst));
    goto L_01E8;
L_0147:
    if ((uint16_t)(arg_e) != (uint16_t)(0U)) { goto L_0150; }
    goto L_01DD;
L_0150:
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)) - 1U));
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_h = (uint16_t)(acc);
    src = (uint16_t)(slot_e);
    seg_es = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    acc = (uint16_t)(acc + mem_read16(seg_es, (uint16_t)(src + 2U)));
    if ((int16_t)(slot_h) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(slot_h)); data = (uint16_t)(num % (int16_t)(slot_h)); }
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(data));
    acc = (uint16_t)vrtx_get_tid();
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc << (1U & 0x1FU));
    acc = (uint16_t)(acc + mem_read16(0xF2EBU, 0x830U));
    data = (uint16_t)(mem_read16(0xF2EBU, 0x832U));
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    src = (uint16_t)(slot_e);
    seg_es = seg_ds;
    dst = (uint16_t)(slot_g);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 8U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    int_restore(slot_a);
    acc = (uint16_t)vrtx_tsuspend_self();
    if ((uint16_t)(arg_d) != (uint16_t)(0U)) { goto L_01B7; }
    goto L_0131;
L_01B7:
    if (((arg_d) & (1U)) == 0U) { goto L_01C1; }
    goto L_0118;
L_01C1:
    acc = (uint16_t)(arg_d);
    acc = (uint16_t)(((int16_t)(acc)) >> (1U & 0x1FU));
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    memcpy_far_words(0U, 0U, 0U, 0U, 0U);
    goto L_012E;
L_01DD:
    int_restore(slot_a);
L_01E8:
    acc = (uint16_t)(slot_c);
    return acc;
}

/**
 * @brief ipc_create_queue_internal @ F2EB:048E (phys 0xF333E, 187 B, 62 insns)
 *        Create VRTX message queue and allocate backing descriptor
 */
uint16_t ipc_create_queue_internal(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_c;
    (void)slot_e;
    if ((int16_t)(arg_a) > (int16_t)(0U)) { goto L_0013; }
    fatal_panic_vector();
L_0013:
    acc = (uint16_t)vrtx_qcreate(arg_a, 0U);
    slot_b = (uint16_t)(acc);
    if ((int16_t)(slot_b) < (int16_t)(0x0064U)) { goto L_002C; }
    fatal_panic_vector();
L_002C:
    acc = (uint16_t)(slot_b);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF2EBU, 0x82AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xF2EBU, 0x826U));
    data = (uint16_t)(mem_read16(0xF2EBU, 0x828U));
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(acc));
    acc = (uint16_t)(arg_b);
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
    acc = (uint16_t)(arg_b);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(arg_a); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(acc));
    acc = (uint16_t)mem_pool_alloc_block(acc);
    slot_a = (uint16_t)(acc);
    if ((int16_t)(slot_a) >= (int16_t)(0U)) { goto L_0073; }
    fatal_panic_vector();
L_0073:
    acc = (uint16_t)mem_pool_validate_handle(slot_a);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    acc = (uint16_t)ipc_queue_lock_hook(acc, data);
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)ipc_queue_unlock_hook(slot_d);
    dst = (uint16_t)(slot_f);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 6U), (uint16_t)(acc));
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U))) == (uint16_t)(0U)) { goto L_00B2; }
    fatal_panic_vector();
L_00B2:
    acc = (uint16_t)(slot_b);
    return acc;
}

/**
 * @brief ipc_create_msg_queue @ F2EB:0549 (phys 0xF33F9, 44 B, 19 insns)
 *        Create standard inter-task IPC message queue
 */
uint16_t ipc_create_msg_queue(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)ipc_create_queue_internal(arg_b, arg_c);
    src = (uint16_t)(acc);
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst + mem_read16(0xF2EBU, 0x834U));
    seg_ds = (uint16_t)(mem_read16(0xF2EBU, 0x836U));
    acc = (uint16_t)(arg_a);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(src);
    return acc;
}

/**
 * @brief ipc_create_signal_queue @ F2EB:0575 (phys 0xF3425, 41 B, 18 insns)
 *        Create lightweight VRTX signal/event queue
 */
uint16_t ipc_create_signal_queue(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)vrtx_qcreate(arg_b, 0U);
    src = (uint16_t)(acc);
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst + mem_read16(0xF2EBU, 0x834U));
    seg_ds = (uint16_t)(mem_read16(0xF2EBU, 0x836U));
    acc = (uint16_t)(arg_a);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(src);
    return acc;
}

/**
 * @brief ipc_driver_init @ F2EB:059E (phys 0xF344E, 116 B, 44 insns)
 *        Initialize inter-task IPC queue descriptor table
 */
uint16_t ipc_driver_init(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    (void)data;
    dst = (uint16_t)(mem_read16(0xF2EBU, 0x82CU));
    seg_ds = mem_read16(0xF2EBU, (uint16_t)(0x82CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) < (int16_t)(0x001EU)) { goto L_0016; }
    fatal_panic_vector();
L_0016:
    src = (uint16_t)(src - src);
L_0018:
    if ((int16_t)(src) >= (int16_t)(0x001EU)) { goto L_0035; }
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xF2EBU, 0x830U));
    seg_ds = (uint16_t)(mem_read16(0xF2EBU, 0x832U));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(0xFFFFU));
    src = (uint16_t)(src + 1U);
    goto L_0018;
L_0035:
    src = (uint16_t)(src - src);
L_0037:
    if ((int16_t)(src) >= (int16_t)(0x005AU)) { goto L_004E; }
    dst = (uint16_t)(src);
    dst = (uint16_t)(dst + mem_read16(0xF2EBU, 0x834U));
    seg_ds = (uint16_t)(mem_read16(0xF2EBU, 0x836U));
    mem_write8(seg_ds, dst, (uint8_t)(0xFFU));
    src = (uint16_t)(src + 1U);
    goto L_0037;
L_004E:
    src = (uint16_t)(src - src);
L_0050:
    if ((int16_t)(src) >= (int16_t)(0x0064U)) { goto L_0070; }
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF2EBU, 0x82AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xF2EBU, 0x826U));
    seg_ds = (uint16_t)(mem_read16(0xF2EBU, 0x828U));
    mem_write16(seg_ds, (uint16_t)(dst + 8U), (uint16_t)(0U));
    src = (uint16_t)(src + 1U);
    goto L_0050;
L_0070:
    return acc;
}

/**
 * @brief ipc_queue_lock_hook @ F2EB:0612 (phys 0xF34C2, 12 B, 9 insns)
 *        IPC queue lock callback hook
 */
uint16_t ipc_queue_lock_hook(uint16_t arg_a, uint16_t arg_b)
{
    (void)arg_a;
    uint16_t acc = 0U;
    acc = (uint16_t)(arg_b);
    return acc;
}

/**
 * @brief ipc_queue_unlock_hook @ F2EB:061E (phys 0xF34CE, 12 B, 9 insns)
 *        IPC queue unlock callback hook
 */
uint16_t ipc_queue_unlock_hook(uint16_t arg_a)
{
    uint16_t acc = 0U;
    acc = (uint16_t)(arg_a);
    return acc;
}

/**
 * @brief ipc_queue_noop_hook @ F2EB:062A (phys 0xF34DA, 9 B, 8 insns)
 *        IPC queue no-op callback hook
 */
uint16_t ipc_queue_noop_hook(void)
{
    uint16_t acc = 0U;
    return acc;
}

/**
 * @brief ipc_queues_init @ F2EB:0633 (phys 0xF34E3, 525 B, 129 insns)
 *        Initialize all system IPC and Bank 1 task message queues
 */
uint16_t ipc_queues_init(void)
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
    dst = (uint16_t)(mem_read16(0xF2EBU, 0x838U));
    seg_ds = mem_read16(0xF2EBU, (uint16_t)(0x838U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0012; }
    goto L_01CB;
L_0012:
    acc = (uint16_t)switch_rom_bank(1U);
    src = (uint16_t)(acc);
    acc = (uint16_t)acq_init_signal_queue();
    acc = (uint16_t)acq_init_msg_queue();
    acc = (uint16_t)ipc_init_task02_queue_5();
    acc = (uint16_t)banked_svc_helper_au();
    acc = (uint16_t)banked_svc_helper_av();
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    acc = (uint16_t)banked_svc_helper_aw();
    acc = (uint16_t)banked_svc_helper_ax();
    acc = (uint16_t)banked_svc_helper_ay();
    acc = (uint16_t)banked_svc_helper_az();
    acc = (uint16_t)banked_svc_helper_ba();
    acc = (uint16_t)banked_svc_helper_bb();
    acc = (uint16_t)banked_svc_helper_bc();
    acc = (uint16_t)banked_svc_helper_bd();
    acc = (uint16_t)banked_svc_helper_be();
    acc = (uint16_t)banked_svc_helper_bf();
    acc = (uint16_t)banked_svc_helper_bg();
    acc = (uint16_t)switch_rom_bank(1U);
    acc = (uint16_t)dsy_init_reply_queue();
    acc = (uint16_t)banked_svc_helper_bh();
    acc = (uint16_t)banked_svc_helper_bi();
    acc = (uint16_t)banked_svc_helper_bj();
    acc = (uint16_t)banked_svc_helper_bk();
    acc = (uint16_t)banked_svc_helper_bl();
    acc = (uint16_t)banked_svc_helper_bm();
    acc = (uint16_t)banked_svc_helper_bn();
    acc = (uint16_t)banked_svc_helper_bo();
    acc = (uint16_t)banked_svc_helper_bp();
    acc = (uint16_t)banked_svc_helper_bq();
    acc = (uint16_t)banked_svc_helper_br();
    acc = (uint16_t)banked_svc_helper_bs();
    acc = (uint16_t)banked_svc_helper_bt();
    acc = (uint16_t)banked_svc_helper_bu();
    acc = (uint16_t)banked_svc_helper_bv();
    acc = (uint16_t)banked_svc_helper_bw();
    acc = (uint16_t)banked_svc_helper_bx();
    acc = (uint16_t)banked_svc_helper_by();
    acc = (uint16_t)banked_svc_helper_bz();
    acc = (uint16_t)banked_svc_helper_ca();
    acc = (uint16_t)banked_svc_helper_cb();
    acc = (uint16_t)banked_svc_helper_cc();
    acc = (uint16_t)banked_svc_helper_cd();
    acc = (uint16_t)ipc_init_task02_queue_1();
    acc = (uint16_t)ipc_init_task02_queue_2();
    acc = (uint16_t)ipc_init_task02_queue_3();
    acc = (uint16_t)ipc_init_task02_queue_4();
    acc = (uint16_t)rs232_init_task15_queue_b();
    acc = (uint16_t)dsy_init_signal_queue();
    acc = (uint16_t)banked_svc_helper_ce();
    acc = (uint16_t)banked_svc_helper_cf();
    acc = (uint16_t)banked_svc_helper_cg();
    acc = (uint16_t)banked_svc_helper_ch();
    acc = (uint16_t)banked_svc_helper_ci();
    acc = (uint16_t)banked_svc_helper_cj();
    acc = (uint16_t)banked_svc_helper_ck();
    acc = (uint16_t)banked_svc_helper_cl();
    acc = (uint16_t)wca_init_mgr_queue_b();
    acc = (uint16_t)rs232_init_task15_queue_a();
    acc = (uint16_t)banked_svc_helper_cm();
    acc = (uint16_t)banked_svc_helper_cn();
    acc = (uint16_t)banked_svc_helper_co();
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)switch_rom_bank(acc);
    acc = (uint16_t)banked_svc_helper_cp();
    acc = (uint16_t)banked_svc_helper_cq();
    acc = (uint16_t)banked_svc_helper_cr();
    acc = (uint16_t)switch_rom_bank(1U);
    acc = (uint16_t)gpib_init_rx_queue();
    acc = (uint16_t)gpib_init_tx_queue();
    acc = (uint16_t)wca_init_mgr_queue_a();
    acc = (uint16_t)banked_svc_helper_cs();
    acc = (uint16_t)banked_svc_helper_ct();
    acc = (uint16_t)ipc_init_task02_queue_0();
    acc = (uint16_t)wca_init_irq_queue_a();
    acc = (uint16_t)wca_init_irq_queue_b();
    acc = (uint16_t)dsy_init_cmd_queue();
    acc = (uint16_t)dsy_init_event_queue();
    acc = (uint16_t)duart_init_rx_queue();
    acc = (uint16_t)duart_init_tx_queue();
    acc = (uint16_t)switch_rom_bank(src);
    goto L_01EE;
L_01CB:
    acc = (uint16_t)ipc_init_task02_queue_2();
    acc = (uint16_t)ipc_init_task02_queue_4();
    acc = (uint16_t)wca_init_irq_queue_a();
    acc = (uint16_t)wca_init_irq_queue_b();
    acc = (uint16_t)ipc_init_task02_queue_1();
    acc = (uint16_t)ipc_init_task02_queue_3();
    acc = (uint16_t)ipc_init_task02_queue_0();
L_01EE:
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x1AU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x1AU)) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = (uint16_t)(acc - frame_bp - (uint16_t)carry_flag);
    stk_sp = (uint16_t)(stk_sp + mem_read16(seg_ss, (uint16_t)(frame_bp + dst + 0x1AU)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x63U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, src) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base - 0xE8U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base - 0xE8U)) + lo8(data)));
    return acc;
}

/**
 * @brief aux_hw_port_init @ F36F:0000 (phys 0xF36F0, 192 B, 61 insns)
 *        Initialize auxiliary/front-panel hardware I/O ports
 */
uint16_t aux_hw_port_init(void)
{
    uint16_t acc = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    outb(IO_FP_LED_CTRL_1, (uint8_t)(0x0098U));
    outb(IO_FP_LED_CTRL_0, (uint8_t)(0x003CU));
    acc = (uint16_t)inb(IO_FP_STATUS);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    acc = (uint16_t)(~(acc));
    acc = (uint16_t)(acc & 0x002AU);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    slot_b = set_lo8(slot_b, (uint8_t)(4U));
    if (((lo8(slot_a)) & (0x20U)) == 0U) { goto L_0050; }
    slot_b = set_lo8(slot_b, (uint8_t)(lo8(slot_b) | 0x20U));
L_0050:
    if (((lo8(slot_a)) & (8U)) == 0U) { goto L_005A; }
    slot_b = set_lo8(slot_b, (uint8_t)(lo8(slot_b) | 0x10U));
L_005A:
    if (((lo8(slot_a)) & (2U)) == 0U) { goto L_0064; }
    slot_b = set_lo8(slot_b, (uint8_t)(lo8(slot_b) | 8U));
L_0064:
    acc = set_lo8(acc, (uint8_t)(lo8(slot_b)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    outb(IO_FP_LED_CTRL_0, (uint8_t)(acc));
    outb(IO_FP_LED_CTRL_2, (uint8_t)(0x000EU));
    outb(IO_FP_LED_CTRL_1, (uint8_t)(0x0080U));
    return acc;
}
