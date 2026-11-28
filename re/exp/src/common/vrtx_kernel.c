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
extern void mem_pool_init(uint16_t a, uint16_t b, uint16_t c);  /* F0BB:0160 */
extern void heap_init(uint16_t start_seg, uint16_t blocks);     /* F117:0000 */
extern void ipc_driver_init(void);                              /* F2EB:059E */
extern void aux_irq_init(void);                                 /* F7C9:0009 */
extern void ipc_queues_init(void);                              /* F2EB:0633 */
extern void driver_f36f_init(void);                             /* F36F:0000 */
extern void duart_rs232_init(void);                             /* F4AC:0146 */
extern void gpib_9914_init(void);                               /* F523:0132 */
extern void wca_driver_init(uint16_t p0, uint16_t end_seg, uint16_t sz); /* F1D1:0E66 */

/* VRTX/86 Software Interrupt 0x79 primitive */
extern uint16_t vrtx_syscall(uint16_t ax, uint16_t cx, uint16_t dx, uint16_t di);
extern void     kernel_panic(void);                             /* FFFF:0005 -> EFEB:0000 */

/**
 * @brief EFEB:0618 — Atomically switch RAM/NVRAM bank (Port 0x00 bits[1:0]).
 * @return Previous RAM bank (0..3).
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
 * @brief EFEB:065F — Pulse MMU strobe / watchdog reset bit (Port 0x00 bit 5).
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
    driver_f36f_init();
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

/**
 * @brief EEB5:0000 — Example Cross-Bank Trampoline (Bank 0 -> Bank 1 AAE8:0009).
 *
 * Called 569 times from Bank 0 (Diagnostics/UI) to invoke Bank 1's core
 * database/event accessor `AAE8:0009`. 107 similar trampolines live in Common
 * (42 targeting Bank 0, 65 targeting Bank 1) so banked callers can seamlessly
 * call across ROM banks without losing their return address.
 */
void trampoline_bank1_aae8_0009(uint16_t a0, uint16_t a1, uint16_t a2, uint16_t a3, uint16_t a4)
{
    extern void bank1_aae8_0009(uint16_t, uint16_t, uint16_t, uint16_t, uint16_t);
    uint16_t prev_bank = switch_rom_bank(1);
    bank1_aae8_0009(a0, a1, a2, a3, a4);
    switch_rom_bank(prev_bank);
}


/* ============================================================================
 * Complete Instruction-Lifted Common ROM Functions (34 functions)
 * Reconstructed directly from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief sub_F0BB_0000 @ F0BB:0000 (phys 0xF0BB0, 52 B, 22 insns)
 * @calls fatal_panic_vector(FFFF:0005)
 */
uint16_t sub_F0BB_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x5A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_0016;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0016:;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cpu->ax);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F0BB_0034 @ F0BB:0034 (phys 0xF0BE4, 300 B, 109 insns)
 * @calls int_disable(F7DE:002B), int_restore(F7DE:002F), fatal_panic_vector(FFFF:0005)
 */
uint16_t sub_F0BB_0034(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000FU);
    if (CMN_ZF(cpu)) goto L_0055;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x04U));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    goto L_005c;
L_0055:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x04U));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
L_005c:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x5ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0071;
    if (CMN_CF(cpu)) goto L_0081;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0081;
L_0071:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0081:;
    { uint16_t _ea = (uint16_t)(0x5A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0064U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_00a1;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_00a1:;
    { uint16_t _ea = (uint16_t)(0x5ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), cpu->dx)));
    { uint16_t _ea = (uint16_t)(0x5B0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0010U);
L_00c8:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_00c8;
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->cx = (uint16_t)(cpu->dx);
    { uint16_t _ea = (uint16_t)(0x5B0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->bx));
    cpu->dx = (uint16_t)(cmn_adc16(cpu, cpu->dx, cpu->cx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5B4U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5B6U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief mem_pool_init @ F0BB:0160 (phys 0xF0D10, 71 B, 27 insns)
 * @calls int_disable(F7DE:002B), int_restore(F7DE:002F)
 */
uint16_t cmn_f0bb_0160_mem_pool_init(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    { uint16_t _ea = (uint16_t)(0x5ACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x5B0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x5A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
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
 * @brief sub_F0BB_01A7 @ F0BB:01A7 (phys 0xF0D57, 387 B, 138 insns)
 * @calls fatal_panic_vector(FFFF:0005), int_disable(F7DE:002B), int_restore(F7DE:002F)
 */
uint16_t sub_F0BB_01A7(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x5A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_01c3;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_01c3:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0007U));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_01ec;
L_01e5:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    goto L_0324;
L_01ec:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
L_0224:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_023a;
    goto L_02e4;
L_023a:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0010U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0242;
    cpu->si = (uint16_t)((uint16_t)0x0010U);
L_0242:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->si));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0010U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0265;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->dx));
    goto L_0282;
L_0265:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->si)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0282:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0200U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0200U);
    if (!CMN_ZF(cpu)) goto L_029a;
    { uint16_t _ea = (uint16_t)(0x5B8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    goto L_02a6;
L_029a:;
    { uint16_t _ea = (uint16_t)(0x5B8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_02a6:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    goto L_0324;
L_02e4:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if (!CMN_ZF(cpu)) goto L_0312;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_ZF(cpu)) goto L_0312;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_01e5;
L_0312:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    goto L_0224;
L_0324:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F0BB_032A @ F0BB:032A (phys 0xF0EDA, 489 B, 176 insns)
 * @calls fatal_panic_vector(FFFF:0005), int_disable(F7DE:002B), int_restore(F7DE:002F)
 */
uint16_t sub_F0BB_032A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0381;
    { uint16_t _ea = (uint16_t)(0x5A4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (!CMN_CF(cpu)) goto L_0381;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_and16(cpu, cpu->bx, (uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0000U));
    (void)cmn_sub16(cpu, cpu->dx, cpu->cx);
    if (!CMN_ZF(cpu)) goto L_0381;
    (void)cmn_sub16(cpu, cpu->ax, cpu->bx);
    if (CMN_ZF(cpu)) goto L_0386;
L_0381:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0386:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_03e2;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->dx));
    goto L_0502;
L_03e2:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
L_0400:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (CMN_CF(cpu)) goto L_0419;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0442;
L_0419:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0437;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    if (CMN_CF(cpu)) goto L_0442;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0442;
L_0437:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    goto L_0400;
L_0442:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x8U)));
    if (!CMN_ZF(cpu)) goto L_049b;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x6U)));
    if (!CMN_ZF(cpu)) goto L_049b;
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if (!CMN_ZF(cpu)) goto L_047b;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    if (CMN_ZF(cpu)) goto L_0484;
L_047b:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    goto L_049e;
L_0484:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    goto L_04ad;
L_049b:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_049e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->dx));
L_04ad:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    if (!CMN_ZF(cpu)) goto L_04d8;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!CMN_ZF(cpu)) goto L_04d8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    goto L_04de;
L_04d8:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
L_04de:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_0502:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F0BB_0513 @ F0BB:0513 (phys 0xF10C3, 173 B, 65 insns)
 * @calls fatal_panic_vector(FFFF:0005)
 */
uint16_t sub_F0BB_0513(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x5A4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_052c;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_052c:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->bx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cx));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x5A8U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5AAU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x5B4U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x5B6U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_misc_op(cpu, "daa");
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_sbb8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2701U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_CL(cpu))));
    cpu->di = (uint16_t)(cmn_sbb16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief heap_init @ F117:0000 (phys 0xF1170, 317 B, 113 insns)
 * @calls fatal_panic_vector(FFFF:0005), memset_words(F7DE:008B)
 */
uint16_t cmn_f117_0000_heap_init(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAE0U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAE2U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0064U);
    if (!CMN_CF(cpu)) goto L_0033;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0033:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cpu->cx = (uint16_t)((uint16_t)0x0010U);
L_003a:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_003a;
    { uint16_t _ea = (uint16_t)(0xAE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAF0U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x04U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xAE2U)));
    { uint16_t _ea = (uint16_t)(0xAECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x06U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cpu->cx = (uint16_t)((uint16_t)0x0010U);
L_0079:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0079;
    { uint16_t _ea = (uint16_t)(0xAF4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAF4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAF4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cpu->es = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->es, (uint16_t)(cpu->bx - 0x4U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF7DEU, 0x008BU); /* memset_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0xB04U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xB08U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_013D @ F117:013D (phys 0xF12AD, 77 B, 33 insns)
 */
uint16_t sub_F117_013D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_0155:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_017e;
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0155;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    goto L_0184;
L_017e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_0184:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_018A @ F117:018A (phys 0xF12FA, 78 B, 34 insns)
 */
uint16_t sub_F117_018A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_01a0;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    goto L_01a7;
L_01a0:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_01a3:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
L_01a7:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_01bf;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    goto L_01d4;
L_01bf:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_01ce;
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_01a3;
L_01ce:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
L_01d4:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_01D8 @ F117:01D8 (phys 0xF1348, 91 B, 39 insns)
 */
uint16_t sub_F117_01D8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_01f0:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0217;
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_CF(cpu)) goto L_01f0;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    goto L_022d;
L_0217:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(cmn_neg16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->di));
L_022d:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_0233 @ F117:0233 (phys 0xF13A3, 89 B, 38 insns)
 */
uint16_t sub_F117_0233(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0004U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
L_0249:;
    if (!CMN_CF(cpu)) goto L_0251;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(cpu->ax);
    goto L_0288;
L_0251:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0272;
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)cmn_sub16(cpu, cpu->bx, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    goto L_0249;
L_0272:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(cmn_neg16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->di));
L_0288:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_028C @ F117:028C (phys 0xF13FC, 126 B, 51 insns)
 */
uint16_t sub_F117_028C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0xB08U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->si = (uint16_t)(cpu->ax);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_02ca;
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    goto L_0304;
L_02ca:;
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
L_02d1:;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cpu->cx = (uint16_t)(cpu->si);
    (void)cmn_sub16(cpu, cpu->di, cpu->cx);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_02da;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_02da:;
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_02d1;
    { uint16_t _ea = (uint16_t)(0xB08U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_0304:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_030A @ F117:030A (phys 0xF147A, 59 B, 26 insns)
 */
uint16_t sub_F117_030A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xAE8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_div16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB0CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->di);
    cmn_misc_op(cpu, "cdq");
    cpu->cx = (uint16_t)((uint16_t)0x0016U);
L_0330:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0330;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(cmn_adc16(cpu, cpu->dx, cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U))));
    cpu->dx = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)(cpu->ax);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_0345 @ F117:0345 (phys 0xF14B5, 34 B, 18 insns)
 * @calls outw(F7DE:0000)
 */
uint16_t sub_F117_0345(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x1800U));
    cpu->si = (uint16_t)(cpu->ax);
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xF7DEU, 0x0000U); /* outw */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_0367 @ F117:0367 (phys 0xF14D7, 353 B, 133 insns)
 * @calls vrtx_lock(EFEB:07BD), sub_F117_013D(F117:013D), sub_F117_018A(F117:018A), sub_F117_028C(F117:028C), sub_F117_0345(F117:0345), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_F117_0367(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xB04U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (CMN_CF(cpu)) goto L_0390;
    goto L_04ba;
L_0390:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB0EU)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    cmn_far_call(cpu, 0xF117U, 0x013DU); /* sub_F117_013D */
L_03a1:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (CMN_ZF(cpu)) goto L_03be;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_03be;
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xF117U, 0x018AU); /* sub_F117_018A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_03a1;
L_03be:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    if (!CMN_ZF(cpu)) goto L_03c9;
    goto L_04ba;
L_03c9:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0405;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_sub16(cpu, cpu->bx, cpu->si));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->cx));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->di));
    cpu->es = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->si));
    cmn_wr16(cpu->es, (uint16_t)(cpu->bx - 0x4U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0405:;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0x4U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF117U, 0x028CU); /* sub_F117_028C */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_div16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB0CU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xF000U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x0CU));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0FFFU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->cx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xF000U));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x0CU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if (CMN_ZF(cpu)) goto L_04b3;
    { uint16_t _ea = (uint16_t)(0xAECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xF000U));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x0CU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF117U, 0x0345U); /* sub_F117_0345 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_04b3:;
    { uint16_t _ea = (uint16_t)(0xB04U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->si)));
L_04ba:;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_04C8 @ F117:04C8 (phys 0xF1638, 259 B, 94 insns)
 * @calls fatal_panic_vector(FFFF:0005), vrtx_lock(EFEB:07BD), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_F117_04C8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_CF(cpu)) goto L_04f4;
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_04f9;
L_04f4:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_04f9:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(0xAF4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB04U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->si)));
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0560;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0560;
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
L_0560:;
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_058b;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ds));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_058b;
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
L_058b:;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0x4U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0xB08U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_05CB @ F117:05CB (phys 0xF173B, 109 B, 43 insns)
 * @calls fatal_panic_vector(FFFF:0005)
 */
uint16_t sub_F117_05CB(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_CF(cpu)) goto L_05f6;
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_05fb;
L_05f6:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_05fb:;
    { uint16_t _ea = (uint16_t)(0xAE8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0016U);
L_0622:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0622;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->dx = (uint16_t)(cmn_adc16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->dx = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)(cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_0638 @ F117:0638 (phys 0xF17A8, 455 B, 169 insns)
 * @calls sub_F117_018A(F117:018A), memcpy_words(F7DE:0053), sub_F117_0345(F117:0345), sub_F117_030A(F117:030A)
 */
uint16_t sub_F117_0638(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF117U, 0x018AU); /* sub_F117_018A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (!CMN_ZF(cpu)) goto L_0667;
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    goto L_066a;
L_0667:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
L_066a:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_div16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB0CU)));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    if (CMN_ZF(cpu)) goto L_06a5;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), cpu->ax)));
L_06a5:;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->es, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
L_06dd:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_06e8;
    goto L_078a;
L_06e8:;
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x2U)));
    cpu->di = (uint16_t)(cmn_and16(cpu, cpu->di, (uint16_t)0x0FFFU));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_div16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB0CU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xF000U));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x0CU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if (CMN_ZF(cpu)) goto L_0779;
    { uint16_t _ea = (uint16_t)(0xAECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x2U)));
    cpu->di = (uint16_t)(cmn_and16(cpu, cpu->di, (uint16_t)0x0FFFU));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xF000U));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x0CU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF117U, 0x0345U); /* sub_F117_0345 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0779:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), cpu->ax)));
    goto L_06dd;
L_078a:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0040U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_07ca;
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xF117U, 0x030AU); /* sub_F117_030A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF117U, 0x030AU); /* sub_F117_030A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, (uint16_t)0x0040U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0100U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0100U)));
    goto L_078a;
L_07ca:;
    cpu->ax = (uint16_t)(cpu->si);
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x09U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xF117U, 0x030AU); /* sub_F117_030A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF117U, 0x030AU); /* sub_F117_030A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_07FF @ F117:07FF (phys 0xF196F, 408 B, 160 insns)
 * @calls sub_F117_030A(F117:030A), memcpy_words(F7DE:0053), sub_F117_0345(F117:0345)
 */
uint16_t sub_F117_07FF(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x09U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xF117U, 0x030AU); /* sub_F117_030A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF117U, 0x030AU); /* sub_F117_030A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0879;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bx = (uint16_t)(cmn_sub16(cpu, cpu->bx, cpu->si));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->cx));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->di));
    cpu->es = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->si));
    cmn_wr16(cpu->es, (uint16_t)(cpu->bx - 0x4U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0879:;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0x4U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xB00U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->bx));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_08bf;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_08bf;
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
L_08bf:;
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_08ea;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_08ea;
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), cpu->ax)));
L_08ea:;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di - 0x4U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x2U)));
    cpu->di = (uint16_t)(cmn_and16(cpu, cpu->di, (uint16_t)0x0FFFU));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    { uint16_t _ea = (uint16_t)(0xAFCU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_div16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xB0CU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xF000U));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x0CU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if (CMN_ZF(cpu)) goto L_0991;
    { uint16_t _ea = (uint16_t)(0xAECU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xAF8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x2U)));
    cpu->di = (uint16_t)(cmn_and16(cpu, cpu->di, (uint16_t)0x0FFFU));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xF000U));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x0CU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF117U, 0x0345U); /* sub_F117_0345 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_0991:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F117_0997 @ F117:0997 (phys 0xF1B07, 377 B, 136 insns)
 * @calls vrtx_lock(EFEB:07BD), sub_F117_013D(F117:013D), sub_F117_01D8(F117:01D8), sub_F117_0233(F117:0233), sub_F117_0638(F117:0638), sub_F117_07FF(F117:07FF), sub_F117_018A(F117:018A), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_F117_0997(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(0xB04U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_09b1;
    goto L_0ad5;
L_09b1:;
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (CMN_CF(cpu)) goto L_09c0;
    goto L_0ad5;
L_09c0:;
    { uint16_t _ea = (uint16_t)(0xB04U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xAE4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF117U, 0x013DU); /* sub_F117_013D */
L_09d7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_far_call(cpu, 0xF117U, 0x01D8U); /* sub_F117_01D8 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (CMN_CF(cpu)) goto L_09f6;
    goto L_0ad5;
L_09f6:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0a03;
    goto L_0ad5;
L_0a03:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_0a19:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!CMN_ZF(cpu)) goto L_0a29;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if (CMN_ZF(cpu)) goto L_0a7d;
L_0a29:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_0a44;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    goto L_0a7d;
L_0a44:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    if (!CMN_ZF(cpu)) goto L_0a67;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0a67;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
L_0a67:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF117U, 0x0233U); /* sub_F117_0233 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    goto L_0a19;
L_0a7d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    if (CMN_ZF(cpu)) goto L_0a91;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_0a91:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if (!CMN_ZF(cpu)) goto L_0ab0;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if (!CMN_ZF(cpu)) goto L_0ab0;
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xF117U, 0x0638U); /* sub_F117_0638 */
    goto L_0ac1;
L_0ab0:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xF117U, 0x07FFU); /* sub_F117_07FF */
L_0ac1:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xF117U, 0x018AU); /* sub_F117_018A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_09d7;
L_0ad5:;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x10U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_sbb8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x4E00U)))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_sbb8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x31FBU)))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->ax)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_sbb8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F1C8_0000 @ F1C8:0000 (phys 0xF1C80, 96 B, 43 insns)
 */
uint16_t sub_F1C8_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->dx = (uint16_t)((uint16_t)0x1000U);
L_0006:;
    cpu->ax = (uint16_t)(cmn_in16((uint16_t)(cpu->dx)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0006;
    cpu->dx = (uint16_t)((uint16_t)0x1006U);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x8U)));
    cmn_out16((uint16_t)(cpu->dx), cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x1004U);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_out16((uint16_t)(cpu->dx), cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x1000U);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_out16((uint16_t)(cpu->dx), cpu->ax);
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x04U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x3FFFU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    if (!CMN_CF(cpu)) goto L_003b;
    cpu->bx = (uint16_t)(cmn_or16(cpu, cpu->bx, (uint16_t)0x0010U));
L_003b:;
    cpu->dx = (uint16_t)((uint16_t)0x1846U);
    cmn_out16((uint16_t)(cpu->dx), cpu->ax);
    cpu->ax = (uint16_t)(cpu->bx);
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x001FU));
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)((uint16_t)0x1840U);
    cmn_out16((uint16_t)(cpu->dx), cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x1842U);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_out16((uint16_t)(cpu->dx), cpu->ax);
    cpu->dx = (uint16_t)((uint16_t)0x1860U);
    cpu->ax = (uint16_t)(cmn_in16((uint16_t)(cpu->dx)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0063U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x6U))));
    cmn_out16((uint16_t)(cpu->dx), cpu->ax);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F1C8_0060 @ F1C8:0060 (phys 0xF1CE0, 48 B, 20 insns)
 */
uint16_t sub_F1C8_0060(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_DF);
    cmn_str_op(cpu, "rep movsw word ptr es:[di], word ptr [si]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x6U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x8U)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_0000 @ F2EB:0000 (phys 0xF2EB0, 335 B, 109 insns)
 * @calls fatal_panic_vector(FFFF:0005), sub_EFEB_0523(EFEB:0523), memcpy_bytes(F7DE:0037), memcpy_words(F7DE:0053), int_disable(F7DE:002B), int_restore(F7DE:002F), vrtx_tresume(EFEB:0686)
 */
uint16_t sub_F2EB_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_001a;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0064U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_001f;
L_001a:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_001f:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x82AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x826U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x828U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0523U); /* sub_EFEB_0523 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (!CMN_ZF(cpu)) goto L_0052;
    goto L_0146;
L_0052:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0092;
    (void)cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0078;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    goto L_008f;
L_0078:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
L_008f:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_0092:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_00a6;
    goto L_0135;
L_00a6:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0xFFE2U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_00b8:;
    { uint16_t _ea = (uint16_t)(0x82CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_00fd;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x830U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x832U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!CMN_ZF(cpu)) goto L_00f8;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00f3;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
L_00f3:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_00f8:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_00b8;
L_00fd:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_012e;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x830U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x832U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0xFFFFU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0686U); /* vrtx_tresume */
    goto L_0143;
L_012e:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
    goto L_0146;
L_0135:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
L_0143:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0146:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_014F @ F2EB:014F (phys 0xF2FFF, 334 B, 108 insns)
 * @calls fatal_panic_vector(FFFF:0005), sub_EFEB_0565(EFEB:0565), memcpy_bytes(F7DE:0037), memcpy_words(F7DE:0053), int_disable(F7DE:002B), int_restore(F7DE:002F), vrtx_tresume(EFEB:0686)
 */
uint16_t sub_F2EB_014F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0168;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0064U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_016d;
L_0168:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_016d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x82AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x826U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x828U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0565U); /* sub_EFEB_0565 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (!CMN_ZF(cpu)) goto L_01a0;
    goto L_0294;
L_01a0:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_01e0;
    (void)cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_01c6;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    goto L_01dd;
L_01c6:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
L_01dd:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_01e0:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01f4;
    goto L_0283;
L_01f4:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0xFFE2U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0xFFFFU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0206:;
    { uint16_t _ea = (uint16_t)(0x82CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_024b;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x830U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x832U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!CMN_ZF(cpu)) goto L_0246;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0241;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
L_0241:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_0246:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0206;
L_024b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_027c;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x830U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x832U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0xFFFFU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0686U); /* vrtx_tresume */
    goto L_0291;
L_027c:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
    goto L_0294;
L_0283:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
L_0291:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0294:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief ipc_send_msg @ F2EB:029D (phys 0xF314D, 497 B, 168 insns)
 * @calls sub_F1D1_099B(F1D1:099B), fatal_panic_vector(FFFF:0005), sub_F1D1_0A9B(F1D1:0A9B), int_disable(F7DE:002B), int_restore(F7DE:002F), memcpy_bytes(F7DE:0037), vrtx_qpost(EFEB:05E2), vrtx_get_tid(EFEB:05D7), ... (+2 more)
 */
uint16_t ipc_send_msg(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0FFCU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x000EU);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0325;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2B9U)))); return cpu->ax;
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_IF);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cpu->dx = (uint16_t)(cmn_add16(cpu, cpu->dx, cpu->di));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->dx));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(0x603U)))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(0x603U))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(0x603U))));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0xFF6U))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_02de:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xF1D1U, 0x099BU); /* sub_F1D1_099B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_02f4:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    goto L_0485;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_02de;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xF1D1U, 0x0A9BU); /* sub_F1D1_0A9B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_02f4;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0325:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0337;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0064U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_033c;
L_0337:;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_033c:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x82AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x826U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x828U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0364;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0364:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_03e4;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U))));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03ce;
    (void)cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_03b5;
    goto L_045e;
L_03b5:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
L_03cb:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_03ce:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x05E2U); /* vrtx_qpost */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_0485;
L_03e4:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03ed;
    goto L_047a;
L_03ed:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U))));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->dx));
    cmn_far_call(cpu, 0xEFEBU, 0x05D7U); /* vrtx_get_tid */
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x830U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x832U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xEFEBU, 0x0671U); /* vrtx_tsuspend_self */
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0454;
    goto L_03ce;
L_0454:;
    (void)cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_045e;
    goto L_03b5;
L_045e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_sar16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0053U); /* memcpy_words */
    goto L_03cb;
L_047a:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0485:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_048E @ F2EB:048E (phys 0xF333E, 187 B, 62 insns)
 * @calls fatal_panic_vector(FFFF:0005), vrtx_qcreate(EFEB:0480), sub_F0BB_0034(F0BB:0034), sub_F0BB_0000(F0BB:0000), sub_F2EB_0612(F2EB:0612), sub_F2EB_061E(F2EB:061E)
 */
uint16_t sub_F2EB_048E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_04a1;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_04a1:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0480U); /* vrtx_qcreate */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0064U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_04ba;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_04ba:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x82AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x826U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x828U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_imul16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF0BBU, 0x0034U); /* sub_F0BB_0034 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0501;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0501:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF0BBU, 0x0000U); /* sub_F0BB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0612U); /* sub_F2EB_0612 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xF2EBU, 0x061EU); /* sub_F2EB_061E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0540;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_0540:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_0549 @ F2EB:0549 (phys 0xF33F9, 44 B, 19 insns)
 * @calls sub_F2EB_048E(F2EB:048E)
 */
uint16_t sub_F2EB_0549(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xF2EBU, 0x048EU); /* sub_F2EB_048E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x834U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x836U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_0575 @ F2EB:0575 (phys 0xF3425, 41 B, 18 insns)
 * @calls vrtx_qcreate(EFEB:0480)
 */
uint16_t sub_F2EB_0575(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0480U); /* vrtx_qcreate */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x834U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x836U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_059E @ F2EB:059E (phys 0xF344E, 116 B, 44 insns)
 * @calls fatal_panic_vector(FFFF:0005)
 */
uint16_t sub_F2EB_059E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x82CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x001EU);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_05b4;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_05b4:;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_05b6:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x001EU);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_05d3;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x830U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x832U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0xFFFFU));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_05b6;
L_05d3:;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_05d5:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x005AU);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_05ec;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x834U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x836U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0xFFU));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_05d5;
L_05ec:;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_05ee:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0064U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_060e;
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x82AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x826U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x828U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_05ee;
L_060e:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_0612 @ F2EB:0612 (phys 0xF34C2, 12 B, 9 insns)
 */
uint16_t sub_F2EB_0612(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_061E @ F2EB:061E (phys 0xF34CE, 12 B, 9 insns)
 */
uint16_t sub_F2EB_061E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F2EB_062A @ F2EB:062A (phys 0xF34DA, 9 B, 8 insns)
 */
uint16_t sub_F2EB_062A(cmn_cpu_t *cpu)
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
 * @brief sub_F2EB_0633 @ F2EB:0633 (phys 0xF34E3, 525 B, 129 insns)
 * @calls switch_rom_bank(EFEB:0638), sub_E64C_0000(E64C:0000), sub_E64C_0023(E64C:0023), sub_F5F3_00A0(F5F3:00A0), wfm_sched_create_queue(CAD3:0088), b1_a55e_14b0(A55E:14B0), b1_b0fe_0000(B0FE:0000), hc_b0fe_0020(B0FE:0020), ... (+67 more)
 */
uint16_t sub_F2EB_0633(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x838U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0645;
    goto L_07fe;
L_0645:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->si = (uint16_t)(cpu->ax);
    cmn_far_call(cpu, 0xE64CU, 0x0000U); /* sub_E64C_0000 */
    cmn_far_call(cpu, 0xE64CU, 0x0023U); /* sub_E64C_0023 */
    cmn_far_call(cpu, 0xF5F3U, 0x00A0U); /* sub_F5F3_00A0 */
    cmn_far_call(cpu, 0xCAD3U, 0x0088U); /* wfm_sched_create_queue */
    cmn_far_call(cpu, 0xA55EU, 0x14B0U); /* b1_a55e_14b0 */
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xB0FEU, 0x0000U); /* b1_b0fe_0000 */
    cmn_far_call(cpu, 0xB0FEU, 0x0020U); /* hc_b0fe_0020 */
    cmn_far_call(cpu, 0xB0FEU, 0x0040U); /* hc_b0fe_0040 */
    cmn_far_call(cpu, 0xB0FEU, 0x0060U); /* hc_b0fe_0060 */
    cmn_far_call(cpu, 0xAF03U, 0x03A9U); /* b1_af03_03a9 */
    cmn_far_call(cpu, 0xAF43U, 0x180CU); /* hc_af43_180c */
    cmn_far_call(cpu, 0xAF43U, 0x182CU); /* hc_af43_182c */
    cmn_far_call(cpu, 0x9B8BU, 0x0000U); /* gpib_9b8b_0000 */
    cmn_far_call(cpu, 0x9B8BU, 0x0024U); /* gpib_9b8b_0024 */
    cmn_far_call(cpu, 0x9B20U, 0x0000U); /* b1_9b20_0000 */
    cmn_far_call(cpu, 0x9B20U, 0x0024U); /* gpib_9b20_0024 */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xFBB0U, 0x0048U); /* sub_FBB0_0048 */
    cmn_far_call(cpu, 0x901BU, 0x0000U); /* meas_engine_create_queue */
    cmn_far_call(cpu, 0x901BU, 0x0024U); /* b1_901b_0024 */
    cmn_far_call(cpu, 0x901BU, 0x0044U); /* b1_901b_0044 */
    cmn_far_call(cpu, 0x901BU, 0x006DU); /* b1_901b_006d */
    cmn_far_call(cpu, 0x901BU, 0x0091U); /* b1_901b_0091 */
    cmn_far_call(cpu, 0xB592U, 0x0000U); /* b1_b592_0000 */
    cmn_far_call(cpu, 0xB592U, 0x0024U); /* b1_b592_0024 */
    cmn_far_call(cpu, 0xB592U, 0x0044U); /* b1_b592_0044 */
    cmn_far_call(cpu, 0x8B51U, 0x00FBU); /* b1_8b51_00fb */
    cmn_far_call(cpu, 0xCAD3U, 0x0000U); /* b1_cad3_0000 */
    cmn_far_call(cpu, 0xCAD3U, 0x0020U); /* b1_cad3_0020 */
    cmn_far_call(cpu, 0xCAD3U, 0x0040U); /* b1_cad3_0040 */
    cmn_far_call(cpu, 0xCAD3U, 0x0064U); /* b1_cad3_0064 */
    cmn_far_call(cpu, 0xCE72U, 0x0000U); /* b1_ce72_0000 */
    cmn_far_call(cpu, 0xCE72U, 0x0020U); /* b1_ce72_0020 */
    cmn_far_call(cpu, 0xB592U, 0x0064U); /* b1_b592_0064 */
    cmn_far_call(cpu, 0xB592U, 0x0088U); /* b1_b592_0088 */
    cmn_far_call(cpu, 0x8B51U, 0x0124U); /* b1_8b51_0124 */
    cmn_far_call(cpu, 0xC7BFU, 0x0EDEU); /* b1_c7bf_0ede */
    cmn_far_call(cpu, 0xC7BFU, 0x0EBEU); /* b1_c7bf_0ebe */
    cmn_far_call(cpu, 0xB4CDU, 0x0000U); /* b1_b4cd_0000 */
    cmn_far_call(cpu, 0xB4CDU, 0x0024U); /* b1_b4cd_0024 */
    cmn_far_call(cpu, 0xA4ABU, 0x03C7U); /* b1_a4ab_03c7 */
    cmn_far_call(cpu, 0xF5F3U, 0x0020U); /* sub_F5F3_0020 */
    cmn_far_call(cpu, 0xF5F3U, 0x0040U); /* sub_F5F3_0040 */
    cmn_far_call(cpu, 0xF5F3U, 0x0060U); /* sub_F5F3_0060 */
    cmn_far_call(cpu, 0xF5F3U, 0x0080U); /* sub_F5F3_0080 */
    cmn_far_call(cpu, 0xF706U, 0x0020U); /* sub_F706_0020 */
    cmn_far_call(cpu, 0xFBB0U, 0x006CU); /* sub_FBB0_006C */
    cmn_far_call(cpu, 0xA4ABU, 0x045DU); /* b1_a4ab_045d */
    cmn_far_call(cpu, 0xA4ABU, 0x02D1U); /* b1_a4ab_02d1 */
    cmn_far_call(cpu, 0xA4ABU, 0x02FAU); /* b1_a4ab_02fa */
    cmn_far_call(cpu, 0xA4ABU, 0x0323U); /* b1_a4ab_0323 */
    cmn_far_call(cpu, 0xA4ABU, 0x034CU); /* b1_a4ab_034c */
    cmn_far_call(cpu, 0xA4ABU, 0x0375U); /* b1_a4ab_0375 */
    cmn_far_call(cpu, 0xA4ABU, 0x039EU); /* b1_a4ab_039e */
    cmn_far_call(cpu, 0xA4ABU, 0x0414U); /* b1_a4ab_0414 */
    cmn_far_call(cpu, 0xF778U, 0x00F1U); /* sub_F778_00F1 */
    cmn_far_call(cpu, 0xF706U, 0x0000U); /* sub_F706_0000 */
    cmn_far_call(cpu, 0x901BU, 0x00FDU); /* b1_901b_00fd */
    cmn_far_call(cpu, 0x901BU, 0x00B5U); /* b1_901b_00b5 */
    cmn_far_call(cpu, 0x901BU, 0x00D9U); /* b1_901b_00d9 */
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xAF03U, 0x033DU); /* Initialize */
    cmn_far_call(cpu, 0xAF03U, 0x0361U); /* hc_af03_0361 */
    cmn_far_call(cpu, 0xAF03U, 0x0385U); /* b1_af03_0385 */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xF523U, 0x00F2U); /* sub_F523_00F2 */
    cmn_far_call(cpu, 0xF523U, 0x0112U); /* sub_F523_0112 */
    cmn_far_call(cpu, 0xF778U, 0x00C9U); /* sub_F778_00C9 */
    cmn_far_call(cpu, 0xA4ABU, 0x0434U); /* exec_task_create_queue */
    cmn_far_call(cpu, 0xA4ABU, 0x03F0U); /* b1_a4ab_03f0 */
    cmn_far_call(cpu, 0xF5F3U, 0x0000U); /* sub_F5F3_0000 */
    cmn_far_call(cpu, 0xF1D1U, 0x0000U); /* sub_F1D1_0000 */
    cmn_far_call(cpu, 0xF1D1U, 0x0023U); /* sub_F1D1_0023 */
    cmn_far_call(cpu, 0xFBB0U, 0x0000U); /* sub_FBB0_0000 */
    cmn_far_call(cpu, 0xFBB0U, 0x0024U); /* sub_FBB0_0024 */
    cmn_far_call(cpu, 0xF4ACU, 0x0106U); /* sub_F4AC_0106 */
    cmn_far_call(cpu, 0xF4ACU, 0x0126U); /* sub_F4AC_0126 */
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0821;
L_07fe:;
    cmn_far_call(cpu, 0xF5F3U, 0x0040U); /* sub_F5F3_0040 */
    cmn_far_call(cpu, 0xF5F3U, 0x0080U); /* sub_F5F3_0080 */
    cmn_far_call(cpu, 0xF1D1U, 0x0000U); /* sub_F1D1_0000 */
    cmn_far_call(cpu, 0xF1D1U, 0x0023U); /* sub_F1D1_0023 */
    cmn_far_call(cpu, 0xF5F3U, 0x0020U); /* sub_F5F3_0020 */
    cmn_far_call(cpu, 0xF5F3U, 0x0060U); /* sub_F5F3_0060 */
    cmn_far_call(cpu, 0xF5F3U, 0x0000U); /* sub_F5F3_0000 */
L_0821:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x1AU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x1AU)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_misc_op(cpu, "into");
    cpu->ax = (uint16_t)(cmn_sbb16(cpu, cpu->ax, cpu->bp));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x1AU))));
    cmn_misc_op(cpu, "pushaw");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x63U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx - 0xE8U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx - 0xE8U)), CMN_DL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F36F_0000 @ F36F:0000 (phys 0xF36F0, 192 B, 61 insns)
 * @calls outb(F7DE:0015), inb(F7DE:0021)
 */
uint16_t sub_F36F_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x203AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x003CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x2038U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x2030U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0021U); /* inb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_not16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x002AU));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0x04U));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x20U);
    if (CMN_ZF(cpu)) goto L_0050;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)0x20U)));
L_0050:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x08U);
    if (CMN_ZF(cpu)) goto L_005a;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)0x10U)));
L_005a:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x02U);
    if (CMN_ZF(cpu)) goto L_0064;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)0x08U)));
L_0064:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x2038U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x203CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x203AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

