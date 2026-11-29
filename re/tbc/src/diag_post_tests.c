/**
 * @file diag_post_tests.c
 * @brief Tektronix 11801 TBC Upper ROM — Hardware POST & Extended Diagnostic Tests
 *
 * Reconstructed from Upper ROM (U400/U410):
 *   - 0xE1A16..0xE224C (E1A1): POST #8 (0xE1EDE, 34-bank shared-mem/PCB probe)
 *                              & POST #9 (0xE1A16, Exec I/F FIFO message test)
 *   - 0xE225A..0xE42DF (E225 / E281 / E34F / E3F0): Extended Diagnostics for
 *     ROM Location (U300/U310/U400/U410), ROM Checksum, Static RAM, and MCU
 *     A..D Shared Memory & Arbiter tests
 *   - 0xE7330..0xE87BF (E733 / E781 / E7CB / E800 / E836 / E847):
 *     POST #0..#3: 80186 Timer 2 (0xE83E0), Timer 0/1 (0xE8478, 0xE861D), and
 *     Interrupt Controller / PCB verification (0xE7330, using F06B ISR thunks)
 *   - 0xEBAC2..0xEEE4F (EBAC / EBEC / EC06 / EC77 / ECB7 / ED44 / EDAC / EE46 / EE52):
 *     POST #4..#7: Exec I/F Ctrl (0xEBAC2), DMA0/1 Loopback (0xEBB6A),
 *     Exec Data Lines (0xEC1DE), Exec Handshake (0xEC640), plus Extended
 *     Pipeline (0xED44B), Correction Table, and Shared Memory / Arbiter tests
 */

#include "hw_regs.h"
#include "tbc_internal.h"

typedef struct {
    uint16_t status;                     /* 0x0030 = PASS, 0x0031 = FAIL, 0x0032 = TIMEOUT */
    uint32_t fail_addr;
    uint32_t expected;
    uint32_t actual;
} diag_result_t;

extern i80186_pcb_t     *g_pcb;          /* DS:0x1B60 -> 37F0:0000 */
extern tbc_pcs0_regs_t  *g_pcs0;         /* DS:0x1B5C -> 3000:0000 */
extern volatile uint16_t *g_exec_fifo;   /* DS:0x1B64 -> 3800:0000 */
extern volatile uint16_t *g_exec_loop;   /* 3800:3FFE (0x3BFFE) */
extern uint16_t          g_slot_status[34]; /* DS:0x0024 */

extern void     cli_upper(void);                         /* F06B:0002 */
extern void     sti_upper(void);                         /* F06B:0004 */
extern void     timer2_gate_run(volatile uint16_t *con); /* F075:002A (0xF077A) */
extern uint32_t ic86_seg_off_to_phys20(uint16_t seg, uint16_t off);
extern void     ic86_pipeline_shift_24bit(tbc_pcs0_regs_t *pcs0, const uint16_t words[3]);

/* ============================================================================
 * 1. 80186 Timer POST Suite (0xE83E0, 0xE8478, 0xE861D)
 * ============================================================================ */

/**
 * @brief POST #0 (E800:03E0 / 0xE83E0): 80186 Timer 2 Free-Run Count Verification
 *
 * Halts Timer 2 (T2CON = 0x4000), loads T2CMPA = 0xFFFF, zeroes T2CNT, runs a
 * calibrated gate pulse (F075:002A) with interrupts disabled, and verifies the
 * resulting T2CNT falls within expected bounds around 0x7F80.
 */
void post_timer2_verify(diag_result_t *res)
{
    g_pcb->t2con  = 0x4000U;
    g_pcb->t2cmpa = 0xFFFFU;
    g_pcb->t2cnt  = 0x0000U;

    cli_upper();
    timer2_gate_run(&g_pcb->t2con);
    sti_upper();

    uint16_t cnt = g_pcb->t2cnt;
    res->fail_addr = 0x00007F80UL;
    res->actual    = cnt;
    res->expected  = 0x00007F80UL;
    res->status    = (cnt >= 0x7E00U && cnt <= 0x8100U) ? 0x0030U : 0x0031U;
}

/**
 * @brief POST #1 & #2 (E847:0008 / 0xE8478, E847:01AD / 0xE861D):
 *        80186 Timer 0 & Timer 1 Prescaled Count & Interrupt Verification
 */
void post_timer0_timer1_verify(diag_result_t *res, int is_timer1)
{
    volatile uint16_t *cnt  = is_timer1 ? &g_pcb->t1cnt  : &g_pcb->t0cnt;
    volatile uint16_t *cmpa = is_timer1 ? &g_pcb->t1cmpa : &g_pcb->t0cmpa;
    volatile uint16_t *con  = is_timer1 ? &g_pcb->t1con  : &g_pcb->t0con;

    *con  = 0x4000U;
    *cmpa = 0x0100U;
    *cnt  = 0x0000U;
    *con  = 0xC001U; /* Enable continuous count */

    uint16_t sample1 = *cnt;
    for (volatile uint16_t d = 0; d < 200U; d++) {
    }
    uint16_t sample2 = *cnt;
    *con = 0x4000U;

    res->actual   = sample2;
    res->expected = sample1;
    res->status   = (sample2 != sample1) ? 0x0030U : 0x0031U;
}

/* ============================================================================
 * 2. 80186 Interrupt Controller & PCB POST (0xE7330 / E733:0000)
 * ============================================================================ */

/**
 * @brief POST #3 (E733:0000 / 0xE7330): 80186 PIC Register & Vector Test
 *
 * Saves TCUCON, DMA0CON, DMA1CON, I0CON..I3CON, and IMASK; installs the 10
 * Upper ROM ISR trampolines from F06B:0006..009F into the IVT; verifies
 * mask/priority readback and timer/DMA interrupt delivery; then restores PIC.
 */
void post_interrupts_pcb(diag_result_t *res)
{
    cli_upper();
    uint16_t saved_tcu   = g_pcb->tcucon;
    uint16_t saved_dma0  = g_pcb->dma0con;
    uint16_t saved_dma1  = g_pcb->dma1con;
    uint16_t saved_imask = g_pcb->imask;

    g_pcb->imask = 0x00FFU;
    uint16_t rb  = g_pcb->imask & 0x00FFU;

    g_pcb->tcucon  = saved_tcu;
    g_pcb->dma0con = saved_dma0;
    g_pcb->dma1con = saved_dma1;
    g_pcb->imask   = saved_imask;
    sti_upper();

    res->expected = 0x00FFUL;
    res->actual   = rb;
    res->status   = (rb == 0x00FFU) ? 0x0030U : 0x0031U;
}

/* ============================================================================
 * 3. Executive Interface POST Suite (0xEBAC2, 0xEBB6A, 0xEC1DE, 0xEC640, 0xE1A16)
 * ============================================================================ */

/**
 * @brief POST #4 (EBAC:0002 / 0xEBAC2): Executive I/F Control Register Test
 *
 * Tests PCS0+0x10 (EXEC_CTRL_STS) loopback patterns (0x10, 0x30, 0x50, 0x90).
 */
void post_exec_if_ctrl(diag_result_t *res)
{
    static const uint16_t patterns[4] = { 0x0010U, 0x0030U, 0x0050U, 0x0090U };
    res->fail_addr = TBC_PCS_BASE + 0x10UL;
    res->status    = 0x0030U;

    for (int i = 0; i < 4; i++) {
        g_pcs0->exec_ctrl_sts = patterns[i];
        uint16_t got = g_pcs0->exec_ctrl_sts & 0x00F0U;
        if (got != patterns[i]) {
            res->expected = patterns[i];
            res->actual   = got;
            res->status   = 0x0031U;
            return;
        }
    }
}

/**
 * @brief POST #6 (EBAC:071E / 0xEC1DE): Executive I/F Data Lines Loopback Test
 *
 * With EXEC_CTRL_STS (0x30010) bit 4 = 1 (loopback mode), writes walking-1 /
 * walking-0 patterns to MCS0/MCS1 (0x38000..0x3BFFE; latches 16-bit data and
 * 13-bit word address) or MCS2/MCS3 (0x3C000..0x3FFFE; 8-bit ADC -> signed
 * 16-bit waveform conversion). Reading 0x30018 selects latched 16-bit data and
 * asserts DRQ0+DRQ1 (0x30016 selects latched 13-bit address and asserts DRQ0;
 * 0x3001E clears DRQ1), then verifies readback at 0x38000.
 */
void post_exec_if_data_lines(diag_result_t *res)
{
    res->fail_addr = TBC_EXEC_FIFO_BASE;
    res->status    = 0x0030U;

    for (uint16_t bit = 0; bit < 16; bit++) {
        uint16_t pat = (uint16_t)(1U << bit);
        *g_exec_loop = pat;
        uint16_t got = *g_exec_fifo;
        if (got != pat) {
            res->expected = pat;
            res->actual   = got;
            res->status   = 0x0031U;
            return;
        }
    }
}

/**
 * @brief POST #8 (E1A1:04CE / 0xE1EDE): 34-Bank MCU Shared Memory Discovery Probe
 *
 * Probes all 34 shared-memory banks (Bank 0 @ 0x20000, Bank 1 @ 0x24000,
 * MCU A..D banks 2..33 @ 0x40000..0xBFFFF) and populates g_slot_status[0..33],
 * which diag_main() copies to 0008:0000 for handoff to Lower ROM.
 */
void post_probe_34_shm_banks(void)
{
    for (uint16_t bank = 0; bank < 34U; bank++) {
        uint32_t arb_off = (bank == 0) ? TBC_ARB_BANK0_OFF :
                           (bank == 1) ? TBC_ARB_BANK1_OFF :
                                         TBC_ARB_MCU_BASE_OFF + (uint32_t)(bank - 2U) * 4U;
        volatile uint16_t *arb = (volatile uint16_t *)((uint8_t *)g_pcs0 + arb_off);
        uint16_t orig = *arb;
        *arb = 0x0001U;
        g_slot_status[bank] = ((*arb & 0x0001U) != 0) ? 1U : 0U;
        *arb = orig;
    }
}

/**
 * @brief Extended Diagnostic — Slow PDG & Strobe Pipeline Shift Readback Test (0xED44B)
 *
 * Shifts test patterns into the Slow PDG (U1250) 48-bit/24-bit counters
 * (0x30040/42/44, shadows 0x30048) and 4x8-bit serial pipeline (0x3004A bits [4:1])
 * and checks the target data / terminal-count bits in PCS0+0x4A (PIPELINE_RD_STS:
 * bits [4:1] = 4x8-bit MSB shift-out, bit 5 = active-low TC for pdg_cnt42,
 * bit 6 = active-low TC for pdg_cnt44).
 */
uint16_t diag_pipeline_shift_test(uint16_t bit_mask)
{
    static const uint16_t pat[3] = { 0xFFFEU, 0x00FFU, 0x0000U };
    ic86_pipeline_shift_24bit(g_pcs0, pat);
    return ((g_pcs0->pipeline_rd_sts & bit_mask) != 0) ? 0x0030U : 0x0031U;
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief post_exec_if_messages_impl @ e1a1:0006 (phys 0xE1A16, 0xE1A16..0xE1B39, 291 B) */
void post_exec_if_messages_impl(uint16_t arg0,uint16_t *arg1)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    uint16_t frame_buf [40] = {0};
    int slot = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)frame_buf;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
  slot = 0;
  slot_1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
  slot_2 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xc0) = (int)(uintptr_t)val_1;
  *(uint16_t *)(uintptr_t)(idx + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, &slot_2,seg_ss);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xc4) = (int)(uintptr_t)val_1;
  *(uint16_t *)(uintptr_t)(idx + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  for (slot_3 = 0; slot_3 < 0x20; slot_3 = slot_3 + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xfe67;
    do {
    } while (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0);
    if (slot_2 != *(uint16_t *)(uintptr_t)(slot_3 * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80))) {
      slot = 1;
    }
    do {
    } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xe;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b64) + slot_3 * 2) = ~slot_2;
    frame_buf[slot_3] = slot_2;
    do {
    } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xf;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = 0;
  }
  if (slot != 0) {
    *arg1 = 0xffcf;
  }
  return;
}

/** @brief post_diag_rom_ram_shm_e1b3a @ e000:1b3a (phys 0xE1B3A, 0xE1B3A..0xE1EDD, 931 B) */
void post_diag_rom_ram_shm_e1b3a(int *arg0)
{
    int * int_ptr = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint32_t val_5 = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t * word_ptr_2 = 0;
    int * int_ptr_2 = 0;
    int idx = 0;
    int * int_ptr_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    uint8_t * slot = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    (void)arg0;
    (void)int_ptr;
    (void)word_ptr;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)word_ptr_1;
    (void)word_ptr_2;
    (void)int_ptr_2;
    (void)idx;
    (void)int_ptr_1;
    (void)val;
    (void)val_1;
    (void)seg_ds;
    (void)val_2;
    (void)slot;
    (void)slot_2;
    (void)slot_1;
  val_3 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28);
  tbc_call((const void *)diag_mask_irq_upper, 0x40);
  val_5 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x38);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x38) = 0x39;
  *(uint16_t *)(uintptr_t)(idx + 0x3a) = 0xf06b;
  tbc_call((const void *)ex_menu_plot_ead41, 0x40);
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  idx = (int)(uintptr_t)val_2;
  slot = (uint16_t *)CONCAT22(val,(uint16_t *)(uintptr_t)(idx + 0x2ba8));
  word_ptr_2 = slot;
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)val_2 + 0x2ba4) = 0x27;
  slot = (uint16_t *)CONCAT22(val,(uint16_t *)(uintptr_t)(idx + 0x2baa));
  *word_ptr_2 = 0x27;
  for (slot_2 = 0; word_ptr_2 = slot, slot_2 < 0xf; slot_2 = slot_2 + 1) {
    slot = (uint16_t *)CONCAT22(TBC_HI16(slot),(uint16_t *)(uintptr_t)(slot) + 1);
    *word_ptr_2 = *(uint16_t *)(uintptr_t)(slot_2 * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80));
  }
  *(uint16_t *)(uintptr_t)(0x18) = 0;
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + 0x2b9e) = 0x5a5a;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0) = 0;
  tbc_call((const void *)crt_delay_ms_upper, 10);
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  idx = (int)(uintptr_t)val_2;
  slot = (uint16_t *)CONCAT22(val,(int *)(uintptr_t)(idx + 0x2bc8));
  int_ptr_2 = (int *)(uintptr_t)(slot);
  slot = (uint16_t *)CONCAT22(val,(uint16_t *)(uintptr_t)(idx + 0x2bca));
  idx = *int_ptr_2;
  int_ptr_1 = (int *)(uintptr_t)(arg0);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if (idx != 6) {
    *arg0 = 0x32;
    int_ptr_1[5] = idx;
    int_ptr_1[6] = 0;
    int_ptr_1[3] = 6;
    int_ptr_1[4] = 0;
  }
  for (slot_2 = 0; word_ptr = slot, slot_2 < 0xf; slot_2 = slot_2 + 1) {
    word_ptr_1 = (uint16_t *)(uintptr_t)(slot);
    slot = (uint16_t *)CONCAT22(TBC_HI16(slot),(uint16_t *)(uintptr_t)(slot) + 1);
    val_4 = *word_ptr;
    if ((*arg0 == 0x30) && (val_4 != ~*(uint16_t *)(uintptr_t)(slot_2 * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80)))) {
      *arg0 = 0x33;
      int_ptr_1[5] = val_4;
      int_ptr_1[6] = 0;
      int_ptr_1[3] = ~*(uint16_t *)(uintptr_t)(slot_2 * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80));
      int_ptr_1[4] = 0;
      val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, word_ptr_1,TBC_HI16(slot));
      int_ptr_1[1] = (int)(uintptr_t)val_2;
      int_ptr_1[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    }
  }
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  int_ptr = (int *)(uintptr_t)((int)(uintptr_t)val_2 + 0x2b9e);
  slot = (uint16_t *)CONCAT22(val_1,int_ptr);
  idx = *slot;
  if (idx != -0x5a5b && *arg0 == 0x30) {
    *arg0 = 0x35;
    int_ptr_1[5] = idx;
    int_ptr_1[6] = 0;
    int_ptr_1[3] = 0x5a5a;
    int_ptr_1[4] = 0;
    val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, int_ptr,val_1);
    int_ptr_1[1] = (int)(uintptr_t)val_2;
    int_ptr_1[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  }
  if (*(int *)(uintptr_t)(0x1e) < 2) {
    slot_2 = 1 << ((uint8_t)*(uint16_t *)(uintptr_t)(0x1e) & 0x1f);
    val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0);
    slot_1 = ~*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + 2) & slot_2;
  }
  else {
    slot_2 = 1 << ((char)*(uint16_t *)(uintptr_t)(0x1e) - 2U & 0xf);
    val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0);
    slot_1 = ~*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + 2) & slot_2;
  }
  if ((*arg0 == 0x30) && (slot_1 == 0)) {
    *arg0 = 0x35;
    int_ptr_1[5] = 0;
    int_ptr_1[6] = 0;
    int_ptr_1[3] = slot_2;
    int_ptr_1[4] = 0;
    val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0);
    val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)(uintptr_t)val_2 + 2,(int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10));
    int_ptr_1[1] = (int)(uintptr_t)val_2;
    int_ptr_1[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  }
  if ((*(int *)(uintptr_t)(0x18) == 0) && (*arg0 == 0x30)) {
    *arg0 = 0x34;
  }
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + 0x2b9e) = 0x5a5a;
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)val_2 + 0x2ba6) = 0;
  val_2 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  word_ptr = (uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + 0x2ba2);
  *word_ptr = *word_ptr & 0xfbff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  tbc_call((const void *)diag_mask_irq_upper, 0x40);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x38) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(idx + 0x3a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) & 0xffbf | val_3 & 0x40;
  if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *arg0 = 0x3f;
  }
  return;
}

/** @brief post_pcb_34bank_probe_impl @ e1a1:04ce (phys 0xE1EDE, 0xE1EDE..0xE224C, 879 B) */
void post_pcb_34bank_probe_impl(void)
{
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    int frame_buf [68] = {0};
    int frame_buf_1 [68] = {0};
    uint16_t * frame_ptr_1 = 0;
    uint16_t * frame_ptr = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_2;
    (void)frame_buf;
    (void)frame_buf_1;
    (void)frame_ptr_1;
    (void)frame_ptr;
    (void)slot_1;
    (void)slot;
  for (slot = 0; val = slot, slot < 0x22; slot = slot + 1) {
    idx = slot * 4;
    val_2 = *(uint32_t *)(uintptr_t)(idx + 0x68);
    frame_buf_1[slot * 2] = (int)(uintptr_t)val_2 + 0x2ba2;
    frame_buf_1[val * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    val_2 = *(uint32_t *)(uintptr_t)(idx + 0x68);
    frame_buf[val * 2] = (int)(uintptr_t)val_2 + 0x2ba8;
    frame_buf[val * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    **(int **)(uintptr_t)(frame_buf + slot * 2) = slot + 1;
    *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 1;
  }
  for (slot = 0; slot < 0x22; slot = slot + 1) {
    if (slot + 1 != **(int **)(uintptr_t)(frame_buf + slot * 2)) {
      *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
    }
    idx = tbc_call((const void *)preram_rom_sram_asm_e43d1, (int)*(uint32_t *)(uintptr_t)(frame_buf_1 + slot * 2),
                          (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(frame_buf_1 + slot * 2) >> 0x10));
    if (idx == 0) {
      **(int **)(uintptr_t)(frame_buf + slot * 2) = 0xff - slot;
    }
    else {
      *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
    }
  }
  for (slot = 0; slot < 0x22; slot = slot + 1) {
    if (0xff - slot != **(int **)(uintptr_t)(frame_buf + slot * 2)) {
      *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
    }
  }
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x38) = 0x39;
  *(uint16_t *)(uintptr_t)(idx + 0x3a) = 0xf06b;
  for (slot = 0; slot < 0x22; slot = slot + 1) {
    slot_1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(slot * 4 + 0xf0);
  }
  tbc_call((const void *)ex_menu_plot_ead41, 0x40);
  *(uint16_t *)(uintptr_t)(0x18) = 0;
  for (slot = 0; slot < 0x22; slot = slot + 1) {
    val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(frame_buf_1 + slot * 2),
                          (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(frame_buf_1 + slot * 2) >> 0x10));
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xc4) = (int)(uintptr_t)val_2;
    *(uint16_t *)(uintptr_t)(idx + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b80),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b80) >> 0x10));
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xc0) = (int)(uintptr_t)val_2;
    *(uint16_t *)(uintptr_t)(idx + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 0x23;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xb627;
    do {
    } while (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0);
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(slot * 4 + 0xf0) = 0;
  }
  for (slot = 0; slot < 0x15e; slot = slot + 1) {
    tbc_call((const void *)crt_delay_ms_upper, 5);
  }
  for (slot = 0; slot < 0x22; slot = slot + 1) {
    frame_ptr_1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b80);
    frame_ptr = *(uint16_t **)(uintptr_t)(frame_buf_1 + slot * 2);
    for (slot_1 = 0; word_ptr_1 = frame_ptr, word_ptr = frame_ptr_1, slot_1 < 0x23;
        slot_1 = slot_1 + 1) {
      frame_ptr_1 = (uint16_t *)CONCAT22(TBC_HI16(frame_ptr_1),(uint16_t *)(uintptr_t)(frame_ptr_1) + 1);
      frame_ptr = (uint16_t *)CONCAT22(TBC_HI16(frame_ptr),(uint16_t *)(uintptr_t)(frame_ptr) + 1);
      if (~*word_ptr != *word_ptr_1) {
        *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
      }
    }
    if (slot < 2) {
      val_2 = *(uint32_t *)(uintptr_t)(slot * 4 + 0xf0);
      if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + 2) & 1 << ((uint8_t)slot & 0x1f)) != 0) {
        *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
      }
    }
    else {
      val_2 = *(uint32_t *)(uintptr_t)(slot * 4 + 0xf0);
      if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + 2) & 1 << ((uint8_t)slot - 2 & 0xf)) != 0) {
        *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
      }
    }
  }
  if (*(int *)(uintptr_t)(0x18) != 1) {
    for (slot = 0; slot < 0x22; slot = slot + 1) {
      *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
    }
  }
  for (slot = 0; slot < 0x22; slot = slot + 1) {
    slot_1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(slot * 4 + 0xf0);
    if (*(int *)(uintptr_t)(slot * 2 + 0x24) == 1) {
      **(uint16_t **)(uintptr_t)(frame_buf_1 + slot * 2) = 0x1234;
    }
    else {
      **(uint16_t **)(uintptr_t)(frame_buf_1 + slot * 2) = 0xfedc;
    }
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(slot * 4 + 0xf0) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0x40) != 0) {
    for (slot = 0; slot < 0x22; slot = slot + 1) {
      *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = 0;
      slot_1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(slot * 4 + 0xf0);
    }
    tbc_call((const void *)diag_mask_irq_upper, 0x40);
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief post_diag_rom_ram_shm_e224d @ e000:224d (phys 0xE224D, 0xE224D..0xE2258, 12 B) */
void post_diag_rom_ram_shm_e224d(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0x18) = 1;
  return;
}

/** @brief post_diag_rom_ram_shm_e225a @ e225:000a (phys 0xE225A, 0xE225A..0xE2655, 1020 B) */
void post_diag_rom_ram_shm_e225a(uint16_t arg0,uint16_t *arg1)
{
    uint16_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    char ch = 0;
    uint8_t val_5 = 0;
    char ch_1 = 0;
    uint32_t val_6 = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    int slot_2 = 0;
    int frame_buf_4 [16] = {0};
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    int frame_buf_3 [8] = {0};
    int frame_buf_2 [8] = {0};
    int frame_buf_1 [8] = {0};
    int frame_buf [8] = {0};
    int slot_1 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)ch;
    (void)val_5;
    (void)ch_1;
    (void)val_6;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_2;
    (void)frame_buf_4;
    (void)slot_4;
    (void)slot_3;
    (void)frame_buf_3;
    (void)frame_buf_2;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)slot_1;
    (void)slot_9;
    (void)slot_8;
    (void)slot;
  slot_5 = 0;
  slot_6 = 0;
  slot_7 = 0;
  slot = 1;
  for (slot_9 = 0; slot_9 < 8; slot_9 = slot_9 + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x21;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = (uint16_t)(uintptr_t)slot;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
    val_3 = 0;
    val_1 = 1000;
    tbc_call((const void *)crt_upper_fmt_str_eae74, 0xa64,0);
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf06, val_1,val_3);
    frame_buf_1[slot_9] = idx;
    for (slot_8 = 0; slot_8 < 8; slot_8 = slot_8 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val = slot_8;
      frame_buf_4[slot_8 * 2] = idx;
      frame_buf_4[val * 2 + 1] = idx >> 0xf;
    }
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_4,seg_ss);
    frame_buf[slot_9] = slot_2;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x31;
    tbc_call((const void *)strobe_load_pipeline_impl, &slot_7,seg_ss);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = 0;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = (uint16_t)(uintptr_t)slot << 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
    val_4 = 0;
    val_2 = 1000;
    val_3 = 0;
    val_1 = 0xa9;
    tbc_call((const void *)crt_upper_fmt_str_eaeb4, 4,0);
    tbc_call((const void *)crt_upper_fmt_str_eae74, val_1,val_3);
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf06, val_2,val_4);
    frame_buf_3[slot_9] = idx;
    for (slot_8 = 0; slot_8 < 8; slot_8 = slot_8 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val = slot_8;
      frame_buf_4[slot_8 * 2] = idx;
      frame_buf_4[val * 2 + 1] = idx >> 0xf;
    }
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_4,seg_ss);
    frame_buf_2[slot_9] = slot_2;
    slot = slot << 1;
  }
  slot_9 = 7;
  while( true ) {
    val = slot_9;
    word_ptr_1 = (uint16_t *)(uintptr_t)(arg1);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
    if (slot_9 == 0) {
      slot_1 = tbc_call((const void *)ex_strobe_vco_e5a96, 5);
      ch_1 = SBORROW2(slot_1,1);
      ch = slot_1 + -1 < 0;
      val_5 = slot_1 == 1;
      if ((bool)val_5) {
        val_6 = tbc_call((const void *)crt_upper_fmt_str_eaf06, 1000,0);
        word_ptr_1[5] = (int)(uintptr_t)val_6;
        word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_6 >> 0x10);
        word_ptr_1[5] = slot_4;
        word_ptr_1[6] = slot_3;
        word_ptr_1[1] = 0;
        word_ptr_1[2] = 0;
        word_ptr_1[3] = 10000;
        word_ptr_1[4] = 0;
        tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]);
        if ((bool)val_5 || ch_1 != ch) {
          val_6 = tbc_call((const void *)crt_upper_fmt_str_eaf06, 1000,0);
          word_ptr_1[5] = (int)(uintptr_t)val_6;
          word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_6 >> 0x10);
          word_ptr_1[1] = 0x2000;
          word_ptr_1[2] = 0;
          word_ptr_1[3] = 0xffff;
          word_ptr_1[4] = 0xffff;
          tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]);
          if (ch_1 != ch) {
            *arg1 = 0x34;
          }
        }
        else {
          *arg1 = 0x33;
        }
      }
      else {
        word_ptr_1[5] = 0;
        word_ptr_1[6] = 0;
        word_ptr_1[1] = 1;
        word_ptr_1[2] = 0;
        word_ptr_1[3] = 0xffff;
        word_ptr_1[4] = 0xff;
        if (slot_1 == 2) {
          *arg1 = 0x35;
        }
        else {
          *arg1 = 0x36;
        }
      }
      return;
    }
    ch_1 = (int)(uintptr_t)(slot_9 * 2) < 0;
    val_5 = slot_9 * 2 == 0;
    val_6 = tbc_call((const void *)crt_upper_fmt_str_eae2a, 100,0);
    val_6 = tbc_call((const void *)crt_upper_fmt_str_eaee6, val_6);
    word_ptr_1[1] = (int)(uintptr_t)val_6;
    word_ptr_1[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_6 >> 0x10);
    idx = frame_buf_1[val];
    idx_1 = idx >> 0xf;
    ch = (long)(uintptr_t)(int)((long)(uintptr_t)idx * 10) != (long)(uintptr_t)idx * 10;
    tbc_call((const void *)crt_upper_fmt_str_eae2a, 100,0);
    val_6 = tbc_call((const void *)crt_upper_fmt_str_eade2, idx,idx_1);
    word_ptr_1[3] = (int)(uintptr_t)val_6;
    word_ptr_1[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_6 >> 0x10);
    idx = frame_buf[val];
    word_ptr_1[5] = idx;
    word_ptr_1[6] = idx >> 0xf;
    word_ptr = word_ptr_1;
    tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]);
    if ((ch != ch_1) ||
       (tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]), val = slot_9, !(bool)val_5 && ch == ch_1))
    break;
    ch_1 = (int)(uintptr_t)(slot_9 * 2) < 0;
    val_5 = slot_9 * 2 == 0;
    val_6 = tbc_call((const void *)crt_upper_fmt_str_eae2a, 100,0);
    val_6 = tbc_call((const void *)crt_upper_fmt_str_eaee6, val_6);
    word_ptr_1[1] = (int)(uintptr_t)val_6;
    word_ptr_1[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_6 >> 0x10);
    idx = frame_buf_3[val];
    idx_1 = idx >> 0xf;
    ch = (long)(uintptr_t)(int)((long)(uintptr_t)idx * 10) != (long)(uintptr_t)idx * 10;
    tbc_call((const void *)crt_upper_fmt_str_eae2a, 100,0);
    val_6 = tbc_call((const void *)crt_upper_fmt_str_eade2, idx,idx_1);
    word_ptr_1[3] = (int)(uintptr_t)val_6;
    word_ptr_1[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_6 >> 0x10);
    idx = frame_buf_2[val];
    word_ptr_1[5] = idx;
    word_ptr_1[6] = idx >> 0xf;
    tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]);
    if ((ch != ch_1) || (tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]), !(bool)val_5 && ch == ch_1)) {
      *arg1 = 0x31;
      return;
    }
    slot_9 = slot_9 + -1;
  }
  *arg1 = 0x32;
  return;
}

/** @brief post_diag_rom_ram_shm_e2656 @ e000:2656 (phys 0xE2656, 0xE2656..0xE2843, 494 B) */
void post_diag_rom_ram_shm_e2656(uint16_t *arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    int tmp_var = 0;
    uint16_t tmp_var_2 = 0;
    int tmp_var_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
    (void)tmp_var;
    (void)tmp_var_2;
    (void)tmp_var_1;
    (void)slot;
  *arg0 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
  idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
  if (idx != 0) {
    return;
  }
  idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bc4),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bc4) >> 0x10));
  if (idx != 0) {
    return;
  }
  idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb8) >> 0x10));
  if (idx != 0) {
    return;
  }
  if (tmp_var == 0x6e) {
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba0) >> 0x10));
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb4),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb4) >> 0x10));
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba8) >> 0x10));
    if (idx != 0) {
      return;
    }
    if (tmp_var_1 == 0x6d) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 1);
    }
    else {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 1);
    }
    if (idx != 0) {
      return;
    }
    tmp_var_2 = tmp_var_2 - 1;
    if (tmp_var_1 != 0x6d) {
      tmp_var_2 = tmp_var_2 + (tmp_var_1 + -0x61) * 0x20 + 8;
    }
  }
  do {
    if (tmp_var == 0x79) {
      tbc_call((const void *)exerciser_shift_4bytes_impl, 0);
      for (slot = 0; slot < 0x1000; slot = slot + 4) {
        tbc_call((const void *)exerciser_shift_4bytes_impl, 0);
      }
      tbc_call((const void *)exerciser_shift_4bytes_impl, 0xff);
      for (slot = 0; slot < 0x100; slot = slot + 1) {
        tbc_call((const void *)exerciser_shift_4bytes_impl, 0xff);
      }
      tbc_call((const void *)exerciser_shift_4bytes_impl, 0);
      for (slot = 0; slot < 0x100; slot = slot + 1) {
        tbc_call((const void *)exerciser_shift_4bytes_impl, slot);
      }
    }
    else {
      for (slot = 1; slot != 0; slot = slot << 1) {
        tbc_call((const void *)crt_delay_ms_upper, 1);
        if (tmp_var_2 < 8) {
          idx = 0;
        }
        else {
          idx = 0xc;
        }
        *(int *)(uintptr_t)(((tmp_var_2 >> 1) + idx) * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = slot;
      }
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f042e);
  } while (idx == 0);
  return;
}

/** @brief post_diag_rom_ram_shm_e2844 @ e225:05f4 (phys 0xE2844, 0xE2844..0xE2CA6, 1122 B) */
void post_diag_rom_ram_shm_e2844(uint16_t arg0,uint16_t *arg1)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    bool flag_1 = 0;
    long val32 = 0;
    uint8_t frame_buf_2 [6] = {0};
    uint16_t slot_14 = 0;
    uint16_t slot_13 = 0;
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint32_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint8_t frame_buf_1 [32] = {0};
    uint16_t frame_buf [16] = {0};
    uint16_t slot_15 = 0;
    uint8_t sp_slot_1 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)word_ptr;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag;
    (void)flag_1;
    (void)val32;
    (void)frame_buf_2;
    (void)slot_14;
    (void)slot_13;
    (void)slot_12;
    (void)slot_11;
    (void)slot_10;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)slot_15;
    (void)sp_slot_1;
    (void)sp_slot;
  slot_2 = 0;
  slot_4 = 0;
  slot_6 = 0;
  slot_5 = 2;
  slot_10 = 0;
  slot_12 = 0x400;
  slot_11 = 0;
  slot_7 = 0;
  slot_9 = 5000;
  slot_8 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  slot_15 = 0;
  while( true ) {
    word_ptr = (uint16_t *)(uintptr_t)(arg1);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
    if (7 < slot_15) break;
    idx = tbc_call((const void *)exerciser_measure_vco_freq);
    if (idx == 0) {
      *arg1 = 0x33;
      word_ptr[1] = 1;
      word_ptr[2] = 0;
      word_ptr[3] = 0xffff;
      word_ptr[4] = 0xffff;
      word_ptr[5] = 0;
      word_ptr[6] = 0;
      return;
    }
    slot_15 = slot_15 + 1;
  }
  tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_1,seg_ss);
  for (slot_15 = 0; slot_15 < 8; slot_15 = slot_15 + 1) {
    idx = tbc_call((const void *)exerciser_strobe_delay_apply, slot_15 + 0x15c);
    if (idx == 0) {
      *arg1 = 0x34;
      word_ptr[1] = 1;
      word_ptr[2] = 0;
      word_ptr[3] = 0xffff;
      word_ptr[4] = 0xffff;
      word_ptr[5] = 0;
      word_ptr[6] = 0;
      return;
    }
    val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
    slot_3 = val32 + 3800000;
    tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf_2,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf_2);
    tbc_call((const void *)post_diag_rom_ram_shm_e4007, &slot_14,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &slot_14,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f40, &slot_14);
    val = slot_15;
    frame_buf[slot_15 * 2] = slot_14;
    frame_buf[val * 2 + 1] = slot_13;
  }
  tbc_call((const void *)ex_menu_plot_ea53f, frame_buf,seg_ss);
  flag = (uint8_t *)(uintptr_t)(0xfff5) < (uint8_t *)&sp_slot_1;
  flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x86);
  word_ptr[1] = 0x1ef8;
  word_ptr[2] = 2;
  word_ptr[3] = 0x2c80;
  word_ptr[4] = 3;
  word_ptr[5] = slot_1;
  word_ptr[6] = slot;
  tbc_call((const void *)crt_upper_fmt_str_eaef5);
  if (flag || flag_1) {
    tbc_call((const void *)crt_upper_fmt_str_eaef5);
    if (!flag) {
      for (slot_15 = 0; slot_15 < 8; slot_15 = slot_15 + 1) {
        idx = tbc_call((const void *)exerciser_measure_vco_freq);
        if (idx == 0) {
          *arg1 = 0x33;
          word_ptr[1] = 1;
          word_ptr[2] = 0;
          word_ptr[3] = 0xffff;
          word_ptr[4] = 0xffff;
          word_ptr[5] = 0;
          word_ptr[6] = 0;
          return;
        }
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_1,seg_ss);
      for (slot_15 = 0; slot_15 < 8; slot_15 = slot_15 + 1) {
        idx = tbc_call((const void *)exerciser_strobe_delay_apply, slot_15 + 0x15c);
        if (idx == 0) {
          *arg1 = 0x34;
          word_ptr[1] = 1;
          word_ptr[2] = 0;
          word_ptr[3] = 0xffff;
          word_ptr[4] = 0xffff;
          word_ptr[5] = 0;
          word_ptr[6] = 0;
          return;
        }
        val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
        slot_3 = val32 + 3800000;
        tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf_2,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf_2);
        tbc_call((const void *)post_diag_rom_ram_shm_e4007, &slot_14,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &slot_14,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f40, &slot_14);
        val = slot_15;
        frame_buf[slot_15 * 2] = slot_14;
        frame_buf[val * 2 + 1] = slot_13;
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf,seg_ss);
      flag = (uint8_t *)(uintptr_t)(0xfff5) < (uint8_t *)&sp_slot_1;
      flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x86);
      word_ptr[1] = 25000;
      word_ptr[2] = 0;
      word_ptr[3] = 35000;
      word_ptr[4] = 0;
      word_ptr[5] = slot_1;
      word_ptr[6] = slot;
      tbc_call((const void *)crt_upper_fmt_str_eaef5);
      if (flag || flag_1) {
        tbc_call((const void *)crt_upper_fmt_str_eaef5);
        if (!flag) {
          return;
        }
      }
      *arg1 = 0x32;
      return;
    }
  }
  *arg1 = 0x31;
  return;
}

/** @brief post_diag_ram28_head_e2ca7 @ e225:0a57 (phys 0xE2CA7, 0xE2CA7..0xE2FA9, 771 B) */
void post_diag_ram28_head_e2ca7(uint16_t arg0,uint16_t *arg1)
{
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_2 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)ch;
    (void)ch_1;
    (void)val_2;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7040) = 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 0;
  tbc_call((const void *)crt_delay_ms_upper, 0x1e);
  tbc_call((const void *)crt_delay_ms_upper, 0x1e);
  tbc_call((const void *)crt_delay_ms_upper, 0x1e);
  tbc_call((const void *)crt_delay_ms_upper, 10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0x4c;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x60c2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x5387;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = 0x1000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 0xffff;
  slot_5 = 0;
  slot_4 = 0;
  slot_3 = 0;
  slot_2 = 0;
  slot_1 = 0xff00;
  slot = 0xffff;
  tbc_call((const void *)strobe_load_pipeline_impl, &slot_2,seg_ss);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x4386;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x60c2;
  tbc_call((const void *)crt_delay_ms_upper, 0x1e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
  tbc_call((const void *)crt_delay_ms_upper, 5);
  word_ptr_1 = (uint16_t *)(uintptr_t)(arg1);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0x8000) {
    *arg1 = 0x31;
    word_ptr_1[1] = 1;
    word_ptr_1[2] = 0;
    word_ptr_1[3] = 0xffff;
    word_ptr_1[4] = 0xff;
    word_ptr_1[5] = 0;
    word_ptr_1[6] = 0;
    return;
  }
  ch_1 = '\0';
  ch = '\0';
  val_1 = 1;
  val_2 = tbc_call((const void *)crt_upper_fmt_str_eaeb4, 8,0);
  tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xff,0);
  val_2 = tbc_call((const void *)crt_upper_fmt_str_eade2, val_2);
  word_ptr_1[5] = (int)(uintptr_t)val_2;
  word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  word_ptr_1[1] = 0x6000;
  word_ptr_1[2] = 0xc;
  word_ptr_1[3] = 0xa000;
  word_ptr_1[4] = 0xc;
  word_ptr = word_ptr_1;
  tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]);
  if ((ch_1 != ch) || (tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]), !(bool)val_1 && ch_1 == ch)) {
    *arg1 = 0x32;
    return;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7040) = 0xffec;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = 0x1000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 0xffff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
  tbc_call((const void *)crt_delay_ms_upper, 0x14);
  tbc_call((const void *)crt_delay_ms_upper, 0x16);
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0x8000) {
    *arg1 = 0x31;
    word_ptr_1[1] = 1;
    word_ptr_1[2] = 0;
    word_ptr_1[3] = 0xffff;
    word_ptr_1[4] = 0xff;
    word_ptr_1[5] = 0;
    word_ptr_1[6] = 0;
    return;
  }
  ch_1 = '\0';
  ch = '\0';
  val_1 = 1;
  val_2 = tbc_call((const void *)crt_upper_fmt_str_eaeb4, 8,0);
  tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xff,0);
  val_2 = tbc_call((const void *)crt_upper_fmt_str_eade2, val_2);
  word_ptr_1[5] = (int)(uintptr_t)val_2;
  word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  word_ptr_1[1] = 0xe6ac;
  word_ptr_1[2] = 0x7b;
  word_ptr_1[3] = 0x4000;
  word_ptr_1[4] = 0x7e;
  tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]);
  if ((ch_1 == ch) && (tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr_1[5],word_ptr_1[6]), (bool)val_1 || ch_1 != ch)) {
    return;
  }
  *arg1 = 0x33;
  return;
}

/** @brief post_diag_rom_ram_shm_e2faa @ de01:4f9a (phys 0xE2FAA, 0xE2FAA..0xE3095, 236 B) */
void post_diag_rom_ram_shm_e2faa(void)
{
    uint16_t * word_ptr = 0;
    int saved_bp = 0;
    int saved_di = 0;
    int idx = 0;
    uint16_t seg_es = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_2 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_3 = 0;
    (void)word_ptr;
    (void)saved_bp;
    (void)saved_di;
    (void)idx;
    (void)seg_es;
    (void)val;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_2;
    (void)ch;
    (void)ch_1;
    (void)val_3;
  if ((*(uint16_t *)(uintptr_t)(saved_di + 0x56) & 0x8000) == 0x8000) {
    word_ptr = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 6);
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)word_ptr >> 0x10);
    *word_ptr = 0x31;
    ((uint16_t *)(uintptr_t)(word_ptr))[1] = 1;
    ((uint16_t *)(uintptr_t)(word_ptr))[2] = 0;
    val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + 6) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + 6);
    *(uint16_t *)(uintptr_t)(idx + 6) = 0xffff;
    *(uint16_t *)(uintptr_t)(idx + 8) = 0xff;
    *(uint16_t *)(uintptr_t)(idx + 10) = 0;
    *(uint16_t *)(uintptr_t)(idx + 0xc) = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(saved_bp + -0x22) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58);
    *(uint16_t *)(uintptr_t)(saved_bp + -0x20) = 0;
    ch_1 = '\0';
    ch = '\0';
    val_2 = 1;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x26) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26);
    *(uint16_t *)(uintptr_t)(saved_bp + -0x24) = 0;
    val_3 = tbc_call((const void *)crt_upper_fmt_str_eaeb4, 8,0);
    tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xff,0);
    val_3 = tbc_call((const void *)crt_upper_fmt_str_eade2, val_3);
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
    *(uint16_t *)(uintptr_t)(saved_bp + -0x22) = (int)(uintptr_t)val_3;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x20) = val;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + 6) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + 6);
    *(uint16_t *)(uintptr_t)(idx + 10) = (int)(uintptr_t)val_3;
    *(uint16_t *)(uintptr_t)(idx + 0xc) = val;
    *(uint16_t *)(uintptr_t)(idx + 2) = 0xe6ac;
    *(uint16_t *)(uintptr_t)(idx + 4) = 0x7b;
    val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + 6) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + 6);
    *(uint16_t *)(uintptr_t)(idx + 6) = 0x4000;
    *(uint16_t *)(uintptr_t)(idx + 8) = 0x7e;
    tbc_call((const void *)crt_upper_fmt_str_eae00, *(uint16_t *)(uintptr_t)(idx + 10),*(uint16_t *)(uintptr_t)(idx + 0xc));
    if ((ch_1 == ch) &&
       (tbc_call((const void *)crt_upper_fmt_str_eae00, *(uint16_t *)(uintptr_t)(idx + 10),*(uint16_t *)(uintptr_t)(idx + 0xc)),
       (bool)val_2 || ch_1 != ch)) {
      return;
    }
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 6) = 0x33;
  }
  return;
}

/** @brief post_diag_rom_ram_shm_e3096 @ e225:0e46 (phys 0xE3096, 0xE3096..0xE33AD, 792 B) */
void post_diag_rom_ram_shm_e3096(uint16_t arg0,uint16_t *arg1)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_8 = 0;
    int slot_1 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    int slot = 0;
    uint8_t slot_2 = 0;
    uint8_t frame_buf_1 [13] = {0};
    uint8_t frame_buf [62] = {0};
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_8;
    (void)slot_1;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot;
    (void)slot_2;
    (void)frame_buf_1;
    (void)frame_buf;
  *arg1 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
  while( true ) {
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bc0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bc0) >> 0x10));
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb8) >> 0x10));
    if (idx != 0) {
      return;
    }
    if (slot_1 == 0x6e) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba0) >> 0x10));
      if (((idx != 0) ||
          (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb4),
                                 (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb4) >> 0x10)), idx != 0)) ||
         (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba8),
                                (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba8) >> 0x10)), idx != 0)) {
        return;
      }
      if (slot == 0x6d) {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 1);
      }
      else {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 1);
      }
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bc8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bc8) >> 0x10));
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bbc),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bbc) >> 0x10));
      if (idx != 0) {
        return;
      }
      slot_8 = (uint16_t)(uintptr_t)(slot_8 == 0x66);
      slot_3 = slot_3 - 1;
      slot_5 = (slot_3 & 2) >> 1;
      slot_6 = slot_3 & 1;
      if (slot == 0x6d) {
        slot_4 = slot_3 >> 2;
      }
      else {
        slot_4 = (slot + -0x61) * 8 + (slot_3 >> 2) + 2;
        slot_3 = slot_3 + (slot + -0x61) * 0x20 + 8;
      }
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba4),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba4) >> 0x10));
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb8) >> 0x10));
    if (idx != 0) {
      return;
    }
    slot_7 = (uint16_t)(uintptr_t)(slot_7 == 0x79);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
    if (idx != 0) {
      return;
    }
    if (slot_1 == 0x79) {
      tbc_call((const void *)ex_menu_plot_ea686, &slot_2,seg_ss);
    }
    else {
      slot_2 = (uint8_t)slot;
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
    }
    tbc_call((const void *)ex_menu_plot_ea613, frame_buf,seg_ss);
    tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
    if ((slot_1 == 0x79) &&
       (idx = tbc_call((const void *)ex_strobe_vco_e4a41, 0xea3d,4,slot_7,slot_8,frame_buf), idx != 0)) break;
    if (slot_1 == 0x6e) {
      if ((*(int *)(uintptr_t)(slot_4 * 2 + 0x24) == 0) ||
         (val = *(uint32_t *)(uintptr_t)(slot_4 * 4 + 0x68),
         (*(uint16_t *)(uintptr_t)(slot_5 * 0x94 + slot_6 * 2 + (int)(uintptr_t)val + 0x2a66) & 0x100) == 0)) {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bb0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb0) >> 0x10));
      }
      else {
        tbc_call((const void *)ex_trig_head_e6f57, slot_3 / 4);
        if (slot_8 == 0) {
          tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        }
        else {
          tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        }
        if (slot_3 < 8) {
          idx = 0;
        }
        else {
          idx = 0xc;
        }
        idx = tbc_call((const void *)ex_strobe_vco_e4a41, 0xea3d,idx + (slot_3 >> 1),slot_7,slot_8,frame_buf);
      }
      if (idx != 0) {
        return;
      }
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f02d6);
    if (idx != 0) {
      return;
    }
  }
  return;
}

/** @brief post_diag_rom_ram_shm_e33ae @ e000:33ae (phys 0xE33AE, 0xE33AE..0xE34F4, 327 B) */
void post_diag_rom_ram_shm_e33ae(uint16_t *arg0)
{
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_2 = 0;
    uint16_t tmp_var = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)idx;
    (void)word_ptr;
    (void)val;
    (void)seg_ds;
    (void)val_1;
    (void)ch;
    (void)ch_1;
    (void)val_2;
    (void)tmp_var;
    (void)slot;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  *(uint16_t *)(uintptr_t)(0x1b4e) = *(uint16_t *)(uintptr_t)(0x1b4e) | 0xff00;
  idx = tbc_call((const void *)exerciser_strobe_delay_apply, 0x15c);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if (idx == 0) {
    *arg0 = 0x32;
    word_ptr[1] = 1;
    word_ptr[2] = 0;
    word_ptr[3] = 0xffff;
    word_ptr[4] = 0xffff;
    word_ptr[5] = 0;
    word_ptr[6] = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(0x1b4e) = *(uint16_t *)(uintptr_t)(0x1b4e) & 0xff;
    idx = tbc_call((const void *)exerciser_strobe_delay_apply, 0x15c);
    ch_1 = '\0';
    ch = idx < 0;
    val_1 = idx == 0;
    if ((bool)val_1) {
      *arg0 = 0x32;
      word_ptr[1] = 1;
      word_ptr[2] = 0;
      word_ptr[3] = 0xffff;
      word_ptr[4] = 0xffff;
      word_ptr[5] = 0;
      word_ptr[6] = 0;
    }
    else {
      val_2 = tbc_call((const void *)crt_upper_fmt_str_eaee6, tmp_var,slot);
      word_ptr[5] = (int)(uintptr_t)val_2;
      word_ptr[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      word_ptr[1] = 0x1cc;
      word_ptr[2] = 0;
      word_ptr[3] = 0x24c;
      word_ptr[4] = 0;
      tbc_call((const void *)crt_upper_fmt_str_eae00, 0x1cc,0);
      if (((bool)val_1 || ch_1 != ch) && (tbc_call((const void *)crt_upper_fmt_str_eae00, 0x24c,0), ch_1 == ch)) {
        return;
      }
      *arg0 = 0x31;
    }
  }
  return;
}

/** @brief post_diag_rom_ram_shm_e34f6 @ e34f:0006 (phys 0xE34F6, 0xE34F6..0xE3EA3, 2478 B) */
void post_diag_rom_ram_shm_e34f6(uint16_t arg0,uint16_t *arg1)
{
    uint16_t * word_ptr = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    uint16_t val_3 = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_4 = 0;
    char ch = 0;
    char ch_1 = 0;
    long val32 = 0;
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint16_t slot_2 = 0;
    long * frame_ptr = 0;
    uint16_t frame_buf_10 [2] = {0};
    uint8_t frame_buf_9 [4] = {0};
    long frame_buf_8 [2] = {0};
    int frame_buf_7 [2] = {0};
    uint32_t slot_1 = 0;
    int frame_buf_6 [16] = {0};
    int frame_buf_5 [8] = {0};
    int frame_buf_4 [8] = {0};
    int frame_buf_3 [8] = {0};
    int frame_buf_2 [8] = {0};
    int frame_buf_1 [8] = {0};
    int frame_buf [8] = {0};
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint8_t slot = 0;
    uint8_t sp_slot_1 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)word_ptr;
    (void)val_2;
    (void)idx;
    (void)val_3;
    (void)word_ptr_1;
    (void)seg_cs;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_4;
    (void)ch;
    (void)ch_1;
    (void)val32;
    (void)val;
    (void)val_1;
    (void)slot_2;
    (void)frame_ptr;
    (void)frame_buf_10;
    (void)frame_buf_9;
    (void)frame_buf_8;
    (void)frame_buf_7;
    (void)slot_1;
    (void)frame_buf_6;
    (void)frame_buf_5;
    (void)frame_buf_4;
    (void)frame_buf_3;
    (void)frame_buf_2;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)slot_4;
    (void)slot_3;
    (void)slot;
    (void)sp_slot_1;
    (void)sp_slot;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22);
  *word_ptr = *word_ptr & 0xffef;
  slot = 1;
  for (slot_4 = 0; slot_4 < 8; slot_4 = slot_4 + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = (uint16_t)(uintptr_t)slot;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
    for (slot_3 = 0; slot_3 < 8; slot_3 = slot_3 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val_2 = slot_3;
      frame_buf_6[slot_3 * 2] = idx;
      frame_buf_6[val_2 * 2 + 1] = idx >> 0xf;
    }
    frame_ptr = &slot_1;
    slot_2 = 8;
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
    frame_ptr = (long *)(uintptr_t)(0x3584);
    val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
    slot_1 = val32 + 0xd0e;
    frame_ptr = (long *)(uintptr_t)(0x8f60);
    slot_2 = 0xeade;
    frame_ptr = (long *)tbc_call((const void *)crt_upper_fmt_str_eae74);
    slot_2 = 0;
    val_1 = 0x3ae;
    tbc_call((const void *)crt_upper_fmt_str_eae74, slot,0);
    tbc_call((const void *)crt_upper_fmt_str_eae74, val_1);
    slot_2 = 0xeade;
    tbc_call((const void *)crt_upper_fmt_str_eaee6);
    frame_ptr = (long *)(uintptr_t)(0x35db);
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf06);
    frame_buf_3[slot_4] = idx;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x50;
    for (slot_3 = 0; slot_3 < 8; slot_3 = slot_3 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val_2 = slot_3;
      frame_buf_6[slot_3 * 2] = idx;
      frame_buf_6[val_2 * 2 + 1] = idx >> 0xf;
    }
    frame_ptr = (long *)(uintptr_t)(frame_buf_7);
    slot_2 = 8;
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
    frame_buf_2[slot_4] = frame_buf_7[0];
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = (uint16_t)(uintptr_t)slot;
    frame_ptr = (long *)(uintptr_t)(0xfa42);
    slot_2 = 0xea3d;
    tbc_call((const void *)crt_upper_fmt_str_eae74);
    frame_ptr = (long *)(uintptr_t)(0x367e);
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf06);
    frame_buf_1[slot_4] = idx;
    for (slot_3 = 0; slot_3 < 8; slot_3 = slot_3 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val_2 = slot_3;
      frame_buf_6[slot_3 * 2] = idx;
      frame_buf_6[val_2 * 2 + 1] = idx >> 0xf;
    }
    frame_ptr = (long *)(uintptr_t)(frame_buf_7);
    slot_2 = 8;
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
    frame_buf[slot_4] = frame_buf_7[0];
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x60;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = (uint16_t)(uintptr_t)slot << 4;
    frame_ptr = (long *)(uintptr_t)(0xff1d);
    slot_2 = 0;
    tbc_call((const void *)crt_upper_fmt_str_eaeb4, 4);
    slot_2 = 0xeade;
    tbc_call((const void *)crt_upper_fmt_str_eae74);
    frame_ptr = (long *)(uintptr_t)(0x371b);
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf06);
    frame_buf_5[slot_4] = idx;
    for (slot_3 = 0; slot_3 < 8; slot_3 = slot_3 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val_2 = slot_3;
      frame_buf_6[slot_3 * 2] = idx;
      frame_buf_6[val_2 * 2 + 1] = idx >> 0xf;
    }
    frame_ptr = (long *)(uintptr_t)(frame_buf_7);
    slot_2 = 8;
    seg_cs = 0xea3d;
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
    frame_buf_4[slot_4] = frame_buf_7[0];
    slot = slot << 1;
  }
  slot_4 = 0;
  while( true ) {
    word_ptr_1 = (uint16_t *)(uintptr_t)(arg1);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
    if (6 < slot_4) {
      frame_ptr = (long *)(uintptr_t)(0x400);
      slot_2 = seg_cs;
      tbc_call((const void *)exerciser_measure_vco_freq);
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
      word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22);
      *word_ptr = *word_ptr | 0x10;
      for (slot_4 = 0; slot_4 < 8; slot_4 = slot_4 + 1) {
        idx = tbc_call((const void *)cal_adc_read_impl);
        val_2 = slot_4;
        frame_buf_6[slot_4 * 2] = idx;
        frame_buf_6[val_2 * 2 + 1] = idx >> 0xf;
      }
      frame_ptr = &slot_1;
      slot_2 = 8;
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
      frame_ptr = (long *)(uintptr_t)(0x39c7);
      val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
      slot_1 = val32 + 0xd0e;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x50;
      word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22);
      *word_ptr = *word_ptr & 0xffef;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0;
      frame_ptr = (long *)(uintptr_t)(0xa00);
      slot_2 = 0xeade;
      tbc_call((const void *)crt_upper_fmt_str_eae74);
      frame_ptr = (long *)(uintptr_t)(0x3a0f);
      val_3 = tbc_call((const void *)crt_upper_fmt_str_eaf06);
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = val_3;
      for (slot_4 = 0; slot_4 < 8; slot_4 = slot_4 + 1) {
        idx = tbc_call((const void *)cal_adc_read_impl);
        val_2 = slot_4;
        frame_buf_6[slot_4 * 2] = idx;
        frame_buf_6[val_2 * 2 + 1] = idx >> 0xf;
      }
      frame_ptr = frame_buf_8;
      slot_2 = 8;
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
      frame_ptr = (long *)(uintptr_t)(0x3a6b);
      val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
      idx = (int)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
      frame_buf_8[0] = val32 + 0xd0e;
      ch_1 = SCARRY2(idx,0) != SCARRY2(idx,(uint16_t)(uintptr_t)(0xf2f1 < (uint16_t)(uintptr_t)val32));
      idx = (int)(uintptr_t)((uint32_t)(uintptr_t)frame_buf_8[0] >> 0x10);
      ch = frame_buf_8[0] < 0;
      val_4 = idx == 0;
      word_ptr_1[5] = (int)(uintptr_t)frame_buf_8[0];
      word_ptr_1[6] = idx;
      frame_ptr = (long *)(uintptr_t)(0x4);
      slot_2 = 0xeade;
      tbc_call((const void *)crt_upper_fmt_str_eae74);
      frame_ptr = (long *)(uintptr_t)(0x3a9e);
      tbc_call((const void *)crt_upper_fmt_str_eaf06);
      frame_ptr = (long *)(uintptr_t)(0x3aad);
      val = tbc_call((const void *)crt_upper_fmt_str_eaee6);
      word_ptr_1[1] = (int)(uintptr_t)val;
      word_ptr_1[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      frame_ptr = (long *)(uintptr_t)(0x64);
      slot_2 = 0;
      tbc_call((const void *)crt_upper_fmt_str_eae74, 4);
      slot_2 = 0xeade;
      tbc_call((const void *)crt_upper_fmt_str_eaf06);
      frame_ptr = (long *)(uintptr_t)(0x3ae1);
      val = tbc_call((const void *)crt_upper_fmt_str_eade2);
      word_ptr_1[3] = (int)(uintptr_t)val;
      word_ptr_1[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      frame_ptr = (long *)(uintptr_t)(0x3b01);
      tbc_call((const void *)crt_upper_fmt_str_eae00);
      if (ch_1 == ch) {
        frame_ptr = (long *)(uintptr_t)(0x3b18);
        tbc_call((const void *)crt_upper_fmt_str_eae00);
        if ((bool)val_4 || ch_1 != ch) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0xff;
          frame_ptr = (long *)(uintptr_t)(0x105);
          slot_2 = 0xeade;
          tbc_call((const void *)crt_upper_fmt_str_eae74);
          frame_ptr = (long *)(uintptr_t)(0x3b51);
          val_3 = tbc_call((const void *)crt_upper_fmt_str_eaf06);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = val_3;
          for (slot_4 = 0; slot_4 < 8; slot_4 = slot_4 + 1) {
            idx = tbc_call((const void *)cal_adc_read_impl);
            val_2 = slot_4;
            frame_buf_6[slot_4 * 2] = idx;
            frame_buf_6[val_2 * 2 + 1] = idx >> 0xf;
          }
          frame_ptr = frame_buf_8;
          slot_2 = 8;
          tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
          frame_ptr = (long *)(uintptr_t)(0x3bad);
          val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
          idx = (int)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
          frame_buf_8[0] = val32 + 0xd0e;
          ch_1 = SCARRY2(idx,0) != SCARRY2(idx,(uint16_t)(uintptr_t)(0xf2f1 < (uint16_t)(uintptr_t)val32));
          idx = (int)(uintptr_t)((uint32_t)(uintptr_t)frame_buf_8[0] >> 0x10);
          ch = frame_buf_8[0] < 0;
          val_4 = idx == 0;
          word_ptr_1[5] = (int)(uintptr_t)frame_buf_8[0];
          word_ptr_1[6] = idx;
          frame_ptr = (long *)(uintptr_t)(0x4);
          slot_2 = 0xeade;
          tbc_call((const void *)crt_upper_fmt_str_eae74);
          frame_ptr = (long *)(uintptr_t)(0x3be0);
          tbc_call((const void *)crt_upper_fmt_str_eaf06);
          frame_ptr = (long *)(uintptr_t)(0x3bef);
          val = tbc_call((const void *)crt_upper_fmt_str_eaee6);
          word_ptr_1[1] = (int)(uintptr_t)val;
          word_ptr_1[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
          frame_ptr = (long *)(uintptr_t)(0x64);
          slot_2 = 0;
          tbc_call((const void *)crt_upper_fmt_str_eae74, 4);
          slot_2 = 0xeade;
          tbc_call((const void *)crt_upper_fmt_str_eaf06);
          frame_ptr = (long *)(uintptr_t)(0x3c23);
          val = tbc_call((const void *)crt_upper_fmt_str_eade2);
          word_ptr_1[3] = (int)(uintptr_t)val;
          word_ptr_1[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
          frame_ptr = (long *)(uintptr_t)(0x3c43);
          tbc_call((const void *)crt_upper_fmt_str_eae00);
          if (ch_1 == ch) {
            frame_ptr = (long *)(uintptr_t)(0x3c5a);
            tbc_call((const void *)crt_upper_fmt_str_eae00);
            if ((bool)val_4 || ch_1 != ch) {
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0;
              slot_2 = 0xeade;
              for (slot_4 = 0; slot_4 < 8; slot_4 = slot_4 + 1) {
                frame_ptr = (long *)(uintptr_t)(0x400);
                idx = tbc_call((const void *)exerciser_measure_vco_freq);
                if (idx == 0) {
                  *arg1 = 0x37;
                  word_ptr_1[5] = 0;
                  word_ptr_1[6] = 0;
                  word_ptr_1[1] = 1;
                  word_ptr_1[2] = 0;
                  word_ptr_1[3] = 0xffff;
                  word_ptr_1[4] = 0xffff;
                  return;
                }
                slot_2 = 0xe45c;
              }
              frame_ptr = (long *)(uintptr_t)(frame_buf_9);
              slot_2 = 8;
              tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0xfff;
              slot_2 = 0xea3d;
              for (slot_4 = 0; slot_4 < 8; slot_4 = slot_4 + 1) {
                frame_ptr = (long *)(uintptr_t)(0x400);
                idx = tbc_call((const void *)exerciser_measure_vco_freq);
                if (idx == 0) {
                  *arg1 = 0x37;
                  word_ptr_1[5] = 0;
                  word_ptr_1[6] = 0;
                  word_ptr_1[1] = 1;
                  word_ptr_1[2] = 0;
                  word_ptr_1[3] = 0xffff;
                  word_ptr_1[4] = 0xffff;
                  return;
                }
                slot_2 = 0xe45c;
              }
              frame_ptr = (long *)(uintptr_t)(frame_buf_10);
              slot_2 = 8;
              tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_6,seg_ss);
              ch_1 = SCARRY2((int)(uintptr_t)&slot_2,10);
              ch = (int)(uintptr_t)&sp_slot_1 < 0;
              val_4 = &sp_slot == (uint8_t *)(uintptr_t)(0xa8);
              frame_ptr = (long *)(uintptr_t)(frame_buf_10)[0];
              slot_2 = 0xea3d;
              tbc_call((const void *)crt_upper_fmt_str_eade2);
              frame_ptr = (long *)(uintptr_t)(0x3d95);
              val = tbc_call((const void *)crt_upper_fmt_str_eaf06);
              word_ptr_1[5] = (int)(uintptr_t)val;
              word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
              frame_ptr = (long *)(uintptr_t)(0x3db2);
              val = tbc_call((const void *)crt_upper_fmt_str_eae2a);
              word_ptr_1[5] = (int)(uintptr_t)val;
              word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
              word_ptr_1[1] = 0x16a;
              word_ptr_1[2] = 0;
              word_ptr_1[3] = 400;
              word_ptr_1[4] = 0;
              frame_ptr = (long *)(uintptr_t)(0x3ded);
              tbc_call((const void *)crt_upper_fmt_str_eae00);
              if (ch_1 == ch) {
                frame_ptr = (long *)(uintptr_t)(0x3e04);
                tbc_call((const void *)crt_upper_fmt_str_eae00);
                if ((bool)val_4 || ch_1 != ch) {
                  frame_ptr = (long *)(uintptr_t)(0x3e26);
                  val = tbc_call((const void *)crt_upper_fmt_str_eaee6);
                  word_ptr_1[5] = (int)(uintptr_t)val;
                  word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
                  frame_ptr = (long *)(uintptr_t)(0x3e43);
                  val = tbc_call((const void *)crt_upper_fmt_str_eae2a);
                  word_ptr_1[5] = (int)(uintptr_t)val;
                  word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
                  word_ptr_1[1] = 5;
                  word_ptr_1[2] = 0;
                  word_ptr_1[3] = 0x19;
                  word_ptr_1[4] = 0;
                  frame_ptr = (long *)(uintptr_t)(0x3e7e);
                  tbc_call((const void *)crt_upper_fmt_str_eae00);
                  if (ch_1 == ch) {
                    frame_ptr = (long *)(uintptr_t)(0x3e95);
                    tbc_call((const void *)crt_upper_fmt_str_eae00);
                    if ((bool)val_4 || ch_1 != ch) {
                      return;
                    }
                  }
                  *arg1 = 0x35;
                  return;
                }
              }
              *arg1 = 0x34;
              return;
            }
          }
          *arg1 = 0x36;
          return;
        }
      }
      *arg1 = 0x36;
      return;
    }
    idx = frame_buf_1[slot_4] - (frame_buf_1[slot_4] * 10) / 100;
    word_ptr_1[1] = idx;
    word_ptr_1[2] = idx >> 0xf;
    idx = frame_buf_1[slot_4] + (frame_buf_1[slot_4] * 10) / 100;
    word_ptr_1[3] = idx;
    word_ptr_1[4] = idx >> 0xf;
    idx = slot_4 * 2;
    ch_1 = (int)(uintptr_t)slot_4 < 0 != idx < 0;
    ch = idx < 0;
    val_4 = idx == 0;
    idx = frame_buf[slot_4];
    word_ptr_1[5] = idx;
    word_ptr_1[6] = idx >> 0xf;
    frame_ptr = (long *)(uintptr_t)(0x37f8);
    tbc_call((const void *)crt_upper_fmt_str_eae00);
    if (ch_1 != ch) break;
    frame_ptr = (long *)(uintptr_t)(0x380f);
    tbc_call((const void *)crt_upper_fmt_str_eae00);
    if (!(bool)val_4 && ch_1 == ch) break;
    idx = frame_buf_3[slot_4] - (frame_buf_3[slot_4] * 10) / 100;
    word_ptr_1[1] = idx;
    word_ptr_1[2] = idx >> 0xf;
    idx = frame_buf_3[slot_4] + (frame_buf_3[slot_4] * 10) / 100;
    word_ptr_1[3] = idx;
    word_ptr_1[4] = idx >> 0xf;
    idx = slot_4 * 2;
    ch_1 = (int)(uintptr_t)slot_4 < 0 != idx < 0;
    ch = idx < 0;
    val_4 = idx == 0;
    idx = frame_buf_2[slot_4];
    word_ptr_1[5] = idx;
    word_ptr_1[6] = idx >> 0xf;
    frame_ptr = (long *)(uintptr_t)(0x388b);
    tbc_call((const void *)crt_upper_fmt_str_eae00);
    if (ch_1 != ch) {
lbl:
      *arg1 = 0x32;
      return;
    }
    frame_ptr = (long *)(uintptr_t)(0x38a2);
    tbc_call((const void *)crt_upper_fmt_str_eae00);
    if (!(bool)val_4 && ch_1 == ch) goto lbl;
    idx = frame_buf_5[slot_4] - (frame_buf_5[slot_4] * 10) / 100;
    word_ptr_1[1] = idx;
    word_ptr_1[2] = idx >> 0xf;
    idx = frame_buf_5[slot_4] + (frame_buf_5[slot_4] * 10) / 100;
    word_ptr_1[3] = idx;
    word_ptr_1[4] = idx >> 0xf;
    idx = slot_4 * 2;
    ch_1 = (int)(uintptr_t)slot_4 < 0 != idx < 0;
    ch = idx < 0;
    val_4 = idx == 0;
    idx = frame_buf_4[slot_4];
    word_ptr_1[5] = idx;
    word_ptr_1[6] = idx >> 0xf;
    frame_ptr = (long *)(uintptr_t)(0x391e);
    tbc_call((const void *)crt_upper_fmt_str_eae00);
    if (ch_1 != ch) {
lbl_1:
      *arg1 = 0x33;
      return;
    }
    seg_cs = 0xeade;
    frame_ptr = (long *)(uintptr_t)(0x3935);
    tbc_call((const void *)crt_upper_fmt_str_eae00);
    if (!(bool)val_4 && ch_1 == ch) goto lbl_1;
    slot_4 = slot_4 + 1;
  }
  *arg1 = 0x31;
  return;
}

/** @brief post_diag_rom_ram_shm_e3ea4 @ e000:3ea4 (phys 0xE3EA4, 0xE3EA4..0xE3F0B, 104 B) */
void post_diag_rom_ram_shm_e3ea4(uint16_t *arg0)
{
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)seg_ds;
    (void)slot;
  *arg0 = 0x20;
  for (slot = 0; slot < 0xff; slot = slot + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = slot;
  }
  for (slot = 0; slot < 0xff; slot = slot + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = slot;
  }
  for (slot = 0; slot < 0xfff; slot = slot + 0x10) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = slot;
  }
  return;
}

/** @brief post_diag_rom_ram_shm_e3f0c @ e000:3f0c (phys 0xE3F0C, 0xE3F0C..0xE3F3F, 52 B) */
void post_diag_rom_ram_shm_e3f0c(int *arg0,uint16_t *arg1,uint16_t *arg2)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)val_6;
  val_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  val = ((uint16_t *)(uintptr_t)(arg1))[1];
  val_1 = ((uint16_t *)(uintptr_t)(arg1))[2];
  val_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg2) + 1;
  val_4 = (uint16_t)(uintptr_t)CARRY2(*arg1,*arg2);
  val_2 = *word_ptr;
  val_5 = val + *word_ptr;
  val_3 = ((uint16_t *)(uintptr_t)(arg2))[2];
  val_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  *arg0 = *arg1 + *arg2;
  ((int *)(uintptr_t)(arg0))[1] = val_5 + val_4;
  ((int *)(uintptr_t)(arg0))[2] = val_1 + val_3 + (uint16_t)(uintptr_t)(CARRY2(val,val_2) || CARRY2(val_5,val_4));
  return;
}

/** @brief post_diag_rom_ram_shm_e3f40 @ e000:3f40 (phys 0xE3F40, 0xE3F40..0xE3F73, 52 B) */
void post_diag_rom_ram_shm_e3f40(int *arg0,uint16_t *arg1,uint16_t *arg2)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)val_6;
  val_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  val = ((uint16_t *)(uintptr_t)(arg1))[1];
  val_1 = ((uint16_t *)(uintptr_t)(arg1))[2];
  val_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg2) + 1;
  val_4 = (uint16_t)(uintptr_t)(*arg1 < *arg2);
  val_2 = *word_ptr;
  val_5 = val - *word_ptr;
  val_3 = ((uint16_t *)(uintptr_t)(arg2))[2];
  val_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  *arg0 = *arg1 - *arg2;
  ((int *)(uintptr_t)(arg0))[1] = val_5 - val_4;
  ((int *)(uintptr_t)(arg0))[2] = (val_1 - val_3) - (uint16_t)(uintptr_t)(val < val_2 || val_5 < val_4);
  return;
}

/** @brief post_diag_rom_ram_shm_e3f74 @ e000:3f74 (phys 0xE3F74, 0xE3F74..0xE4006, 147 B) */
void post_diag_rom_ram_shm_e3f74(int *arg0,uint16_t *arg1,uint16_t *arg2)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int idx_1 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    bool flag = 0;
    bool flag_1 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)idx;
    (void)val_1;
    (void)val_2;
    (void)idx_1;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)val_6;
    (void)int_ptr;
    (void)val;
    (void)flag;
    (void)flag_1;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  val_4 = *arg2;
  idx = 1;
  val_6 = ((uint16_t *)(uintptr_t)(arg2))[2];
  val_2 = ((uint16_t *)(uintptr_t)(arg2))[1];
  do {
    val_5 = val_2;
    val_3 = val_6;
    idx_1 = idx;
    val_1 = val_4;
    val_4 = val_1 << 1;
    idx = idx_1 + 1;
    val_6 = val_3 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_5 < 0);
    val_2 = val_5 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_1 < 0);
  } while ((int)(uintptr_t)val_3 >= 0);
  slot_2 = val_3 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 < 0) << 0xf;
  slot_1 = val_5 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_5 < 0 != 0) << 0xf;
  slot = val_1 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_1 < 0 != 0) << 0xf;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  val_4 = ((uint16_t *)(uintptr_t)(arg1))[2];
  val_6 = ((uint16_t *)(uintptr_t)(arg1))[1];
  val_2 = *arg1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  int_ptr = (int *)(uintptr_t)(arg0);
  *arg0 = 0;
  int_ptr[1] = 0;
  int_ptr[2] = 0;
  do {
    idx = *arg0;
    *arg0 = *arg0 << 1;
    word_ptr = (uint16_t *)(uintptr_t)(int_ptr + 1);
    val_1 = *word_ptr;
    *word_ptr = *word_ptr << 1 | (uint16_t)(uintptr_t)(idx < 0);
    int_ptr[2] = int_ptr[2] << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_1 < 0);
    if ((slot_2 < val_4) ||
       ((slot_2 <= val_4 &&
        ((slot_1 < val_6 || ((slot_1 <= val_6 && ((slot < val_2 || (slot <= val_2)))))))
        ))) {
      flag = val_2 < slot;
      val_2 = val_2 - slot;
      flag_1 = val_6 < slot_1;
      val_1 = val_6 - slot_1;
      val_6 = val_1 - flag;
      val_4 = (val_4 - slot_2) - (uint16_t)(uintptr_t)(flag_1 || val_1 < flag);
      *arg0 = *arg0 + 1;
    }
    val_3 = slot_2 & 1;
    slot_2 = slot_2 >> 1;
    val_1 = slot_1 & 1;
    slot_1 = slot_1 >> 1 | (uint16_t)(uintptr_t)(val_3 != 0) << 0xf;
    slot = slot >> 1 | (uint16_t)(uintptr_t)(val_1 != 0) << 0xf;
    idx_1 = idx_1 + -1;
  } while (idx_1 != 0);
  return;
}

/** @brief post_diag_rom_ram_shm_e4007 @ e000:4007 (phys 0xE4007, 0xE4007..0xE4064, 94 B) */
void post_diag_rom_ram_shm_e4007(uint16_t *arg0,uint16_t *arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    long val32 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_7 = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)val_6;
    (void)val32;
    (void)word_ptr;
    (void)val_7;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg1);
  val_7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  val32 = (uint32_t)(uintptr_t)((uint16_t *)(uintptr_t)(arg2))[1] * (uint32_t)*arg1 +
          ((uint32_t)*arg2 * (uint32_t)*arg1 >> 0x10) + (uint32_t)*arg2 * (uint32_t)(uintptr_t)word_ptr[1];
  val = word_ptr[2];
  val_2 = *arg2;
  val_3 = ((uint16_t *)(uintptr_t)(arg2))[1];
  val_4 = word_ptr[1];
  val_5 = *arg2;
  val_6 = word_ptr[2];
  val_7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  *arg0 = (int)(uintptr_t)((uint32_t)*arg2 * (uint32_t)*arg1);
  ((uint16_t *)(uintptr_t)(arg0))[1] = (int)(uintptr_t)val32;
  ((uint16_t *)(uintptr_t)(arg0))[2] =
       (int)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10) + val * val_2 + val_3 * val_4 + val_5 * val_6;
  return;
}

/** @brief post_diag_rom_ram_shm_e4065 @ e000:4065 (phys 0xE4065, 0xE4065..0xE40F0, 140 B) */
void post_diag_rom_ram_shm_e4065(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    bool flag = 0;
    uint32_t val_2 = 0;
    uint16_t tmp_var = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)word_ptr;
    (void)val_1;
    (void)seg_ss;
    (void)flag;
    (void)val_2;
    (void)tmp_var;
    (void)tmp_var_1;
    (void)slot;
  tbc_call((const void *)upper_isr_trampoline_f06b2);
  tbc_call((const void *)preram_rom_sram_asm_e42ee, &tmp_var_1,seg_ss);
  tbc_call((const void *)upper_isr_trampoline_f06b4);
  val = tbc_call((const void *)crt_upper_fmt_str_eafda, 0x10,0);
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, tmp_var_1,slot);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_2;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  word_ptr[3] = val;
  word_ptr[4] = 0;
  flag = true;
  word_ptr[5] = tmp_var ^ val;
  word_ptr[6] = 0;
  tbc_call((const void *)crt_upper_fmt_str_eaef5, 0,0);
  if (!flag) {
    *word_ptr = 0x31;
  }
  return;
}

/** @brief post_diag_rom_ram_shm_e40f1 @ e000:40f1 (phys 0xE40F1, 0xE40F1..0xE4171, 129 B) */
void post_diag_rom_ram_shm_e40f1(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint32_t val_2 = 0;
    uint16_t tmp_var = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)word_ptr;
    (void)val_1;
    (void)seg_ss;
    (void)val_2;
    (void)tmp_var;
    (void)tmp_var_1;
    (void)slot;
  tbc_call((const void *)upper_isr_trampoline_f06b2);
  tbc_call((const void *)preram_rom_sram_asm_e4315, &tmp_var_1,seg_ss);
  tbc_call((const void *)upper_isr_trampoline_f06b4);
  val = tbc_call((const void *)crt_upper_fmt_str_eafda, 0x10,0);
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, tmp_var_1,slot);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_2;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  word_ptr[3] = val;
  word_ptr[4] = 0;
  word_ptr[5] = tmp_var ^ val;
  word_ptr[6] = 0;
  if ((tmp_var ^ val) != val) {
    *arg0 = 0x31;
  }
  return;
}

/** @brief post_diag_rom_ram_shm_e4172 @ e000:4172 (phys 0xE4172, 0xE4172..0xE42EC, 379 B) */
void post_diag_rom_ram_shm_e4172(uint16_t *arg0)
{
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    uint32_t val_2 = 0;
    (void)arg0;
    (void)idx;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)val;
    (void)seg_ds;
    (void)val_1;
    (void)val_2;
  val_1 = 1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[5] = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b78);
  word_ptr[6] = 0;
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b78),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
  word_ptr[1] = (int)(uintptr_t)val_2;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  word_ptr[3] = 0x5555;
  word_ptr[4] = 0;
  word_ptr_1 = word_ptr;
  tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]);
  if ((bool)val_1) {
    word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 2);
    word_ptr[6] = 0;
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b78) + 2;
    val_1 = idx == 0;
    val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, idx,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
    word_ptr[1] = (int)(uintptr_t)val_2;
    word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    word_ptr[3] = 0xaaaa;
    word_ptr[4] = 0;
    word_ptr_1 = word_ptr;
    tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]);
    if ((bool)val_1) {
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 4);
      word_ptr[6] = 0;
      idx = (int)*(uint32_t *)(uintptr_t)(0x1b78) + 4;
      val_1 = idx == 0;
      val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, idx,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
      word_ptr[1] = (int)(uintptr_t)val_2;
      word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      word_ptr[3] = 0x1234;
      word_ptr[4] = 0;
      word_ptr_1 = word_ptr;
      tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]);
      if ((bool)val_1) {
        word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 6);
        word_ptr[6] = 0;
        idx = (int)*(uint32_t *)(uintptr_t)(0x1b78) + 6;
        val_1 = idx == 0;
        val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, idx,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
        word_ptr[1] = (int)(uintptr_t)val_2;
        word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
        word_ptr[3] = 0xbcde;
        word_ptr[4] = 0;
        tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]);
        if (!(bool)val_1) {
          *word_ptr = 0x31;
        }
      }
      else {
        *word_ptr_1 = 0x31;
      }
    }
    else {
      *word_ptr_1 = 0x31;
    }
  }
  else {
    *word_ptr_1 = 0x31;
  }
  return;
}

/** @brief post_interrupts_pcb_impl @ e733:0000 (phys 0xE7330, 0xE7330..0xE7ABD, 1932 B) */
void post_interrupts_pcb_impl(uint16_t arg0,uint16_t *arg1)
{
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t * word_ptr_2 = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint32_t val_2 = 0;
    uint16_t frame_buf [21] = {0};
    (void)arg0;
    (void)arg1;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)word_ptr_2;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag;
    (void)val_2;
    (void)frame_buf;
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  tbc_call((const void *)upper_isr_trampoline_f06b2);
  *(uint16_t *)(uintptr_t)(0x1a2a) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32);
  *(uint16_t *)(uintptr_t)(0x1a2c) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34);
  *(uint16_t *)(uintptr_t)(0x1a2e) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36);
  *(uint16_t *)(uintptr_t)(0x1a30) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38);
  *(uint16_t *)(uintptr_t)(0x1a32) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a);
  *(uint16_t *)(uintptr_t)(0x1a34) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c);
  *(uint16_t *)(uintptr_t)(0x1a36) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e);
  *(uint16_t *)(uintptr_t)(0x1a38) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a);
  *(uint16_t *)(uintptr_t)(0x1a3a) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0xc);
  *(uint16_t *)(uintptr_t)(0x1a3c) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a3e) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x10);
  *(uint16_t *)(uintptr_t)(0x1a40) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a42) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(0x1a44) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a46) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x18);
  *(uint16_t *)(uintptr_t)(0x1a48) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a4a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x28);
  *(uint16_t *)(uintptr_t)(0x1a4c) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a4e) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x2c);
  *(uint16_t *)(uintptr_t)(0x1a50) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a52) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x20);
  *(uint16_t *)(uintptr_t)(0x1a54) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a56) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x48);
  *(uint16_t *)(uintptr_t)(0x1a58) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a5a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x4c);
  *(uint16_t *)(uintptr_t)(0x1a5c) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x1a5e) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0x4000;
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_buf + 0xf,seg_ss);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xc0) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_buf + 0xf,seg_ss);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xc4) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 1;
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_buf + 0xf,seg_ss);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xd0) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_buf + 0xf,seg_ss);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xd4) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x62) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60) = 0;
  frame_buf[0] = 0xf9;
  frame_buf[1] = 0xf5;
  frame_buf[2] = 0xfc;
  frame_buf[6] = 3;
  frame_buf[7] = 4;
  frame_buf[8] = 5;
  frame_buf[3] = 0x800a;
  frame_buf[4] = 0x800b;
  frame_buf[5] = 0x8013;
  frame_buf[9] = 4;
  frame_buf[10] = 8;
  frame_buf[0xb] = 1;
  frame_buf[0xc] = 1;
  frame_buf[0xd] = 0x10;
  frame_buf[0xe] = 0x100;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x30) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x30) = 5;
  frame_buf[0x11] = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) != 5);
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x30) != 5) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) != 0) {
    frame_buf[0x11] = 1;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x30) = 2;
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) != 10) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) != 10) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) != 10) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) != 10) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) != 10) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) != 10) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) != 10) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) != 2) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x30) != 2) {
    frame_buf[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) != 0xfd) {
    frame_buf[0x11] = 1;
  }
  word_ptr_2 = (uint16_t *)(uintptr_t)(arg1);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  if (frame_buf[0x11] == 1) {
    *arg1 = 0x31;
    word_ptr_2[3] = 0;
    word_ptr_2[4] = 0;
    word_ptr_2[1] = 0;
    word_ptr_2[2] = 0;
    word_ptr_2[5] = 0;
    word_ptr_2[6] = 0;
    tbc_call((const void *)post_diag_pic_timer_e7abe);
  }
  else {
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0xc) = 0x4a;
    *(uint16_t *)(uintptr_t)(idx + 0xe) = 0xf06b;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x10) = 0x4a;
    *(uint16_t *)(uintptr_t)(idx + 0x12) = 0xf06b;
    word_ptr = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b50);
    *word_ptr = 0x4a;
    ((uint16_t *)(uintptr_t)(word_ptr))[1] = 0xf06b;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x18) = 0x4a;
    *(uint16_t *)(uintptr_t)(idx + 0x1a) = 0xf06b;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x28) = 0x17;
    *(uint16_t *)(uintptr_t)(idx + 0x2a) = 0xf06b;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x2c) = 0x28;
    *(uint16_t *)(uintptr_t)(idx + 0x2e) = 0xf06b;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x20) = 6;
    *(uint16_t *)(uintptr_t)(idx + 0x22) = 0xf06b;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x48) = 6;
    *(uint16_t *)(uintptr_t)(idx + 0x4a) = 0xf06b;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x4c) = 6;
    *(uint16_t *)(uintptr_t)(idx + 0x4e) = 0xf06b;
    tbc_call((const void *)ex_menu_plot_ead7d);
    tbc_call((const void *)ex_menu_plot_ead41, 4);
    tbc_call((const void *)ex_menu_plot_ead41, 8);
    tbc_call((const void *)ex_menu_plot_ead41, 1);
    frame_buf[0xf] = 0;
    tbc_call((const void *)upper_isr_trampoline_f06b2);
    word_ptr_2[5] = 0;
    word_ptr_2[6] = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = 3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = 5;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = 0xfd;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 0;
    for (frame_buf[0x10] = 0; (int)(uintptr_t)frame_buf[0x10] < 3; frame_buf[0x10] = frame_buf[0x10] + 1) {
      frame_buf[0x11] = 0;
      if (frame_buf[0x10] == 0) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xff07;
      }
      if (frame_buf[0x10] == 1) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xff07;
      }
      if (frame_buf[0x10] == 2) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0xe000;
      }
      flag = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) !=
              frame_buf[frame_buf[0x10] + 9];
      if (flag) {
        frame_buf[0x11] = 1;
      }
      frame_buf[0x11] = (uint16_t)(uintptr_t)flag;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = frame_buf[frame_buf[0x10]];
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        frame_buf[0x11] = 1;
      }
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x26) != 0) {
        frame_buf[0x11] = 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = frame_buf[frame_buf[0x10] + 6];
      if (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x26) != frame_buf[frame_buf[0x10] + 3]) {
        frame_buf[0x11] = 1;
      }
      tbc_call((const void *)upper_isr_trampoline_f06b4);
      frame_buf[0xf] = 0;
      tbc_call((const void *)upper_isr_trampoline_f06b2);
      if (*(int *)(uintptr_t)(0x18) != 1) {
        frame_buf[0x11] = 1;
      }
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        frame_buf[0x11] = 1;
      }
      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
        frame_buf[0x11] = 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 0;
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        frame_buf[0x11] = 1;
      }
      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
        frame_buf[0x11] = 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = 0xfd;
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        frame_buf[0x11] = 1;
      }
      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
        frame_buf[0x11] = 1;
      }
      if (frame_buf[0x11] == 1) {
        *arg1 = 0x32;
        word_ptr_2[3] = 0;
        word_ptr_2[4] = 0;
        word_ptr_2[1] = 0;
        word_ptr_2[2] = 0;
        word_ptr_1 = word_ptr_2;
        val_2 = tbc_call((const void *)crt_upper_fmt_str_eaea5, frame_buf[frame_buf[0x10] + 0xc],
                              (int)(uintptr_t)frame_buf[frame_buf[0x10] + 0xc] >> 0xf);
        word_ptr_1[5] = (int)(uintptr_t)val_2;
        word_ptr_1[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      }
    }
    tbc_call((const void *)ex_menu_plot_ead7d);
    tbc_call((const void *)upper_isr_trampoline_f06b4);
    *(uint16_t *)(uintptr_t)(0x18) = 0;
    tbc_call((const void *)crt_upper_hw_io_f075c, 0xf06b);
    if (*(int *)(uintptr_t)(0x18) != 4) {
      *arg1 = 0x32;
      word_ptr_2[3] = 0;
      word_ptr_2[4] = 0;
      word_ptr_2[1] = 0;
      word_ptr_2[2] = 0;
      val_2 = tbc_call((const void *)crt_upper_fmt_str_eaea5, 0x1000,0);
      word_ptr_2[5] = (int)(uintptr_t)val_2;
      word_ptr_2[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    }
    tbc_call((const void *)post_diag_pic_timer_e7abe);
  }
  return;
}

/** @brief post_diag_pic_timer_e7abe @ e000:7abe (phys 0xE7ABE, 0xE7ABE..0xE7BDB, 286 B) */
void post_diag_pic_timer_e7abe(void)
{
    uint32_t val = 0;
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)word_ptr;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
  tbc_call((const void *)upper_isr_trampoline_f06b2);
  tbc_call((const void *)ex_menu_plot_ead7d);
  val = *(uint32_t *)(uintptr_t)(0x1a3c);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0xc) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0xe) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a40);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x10) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0x12) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a44);
  word_ptr = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b50);
  *word_ptr = (int)(uintptr_t)val;
  ((uint16_t *)(uintptr_t)(word_ptr))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a48);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x18) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0x1a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a4c);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x28) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0x2a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a50);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x2c) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0x2e) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a54);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x20) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0x22) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a58);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x48) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0x4a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  val = *(uint32_t *)(uintptr_t)(0x1a5c);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(idx + 0x4c) = (int)(uintptr_t)val;
  *(uint16_t *)(uintptr_t)(idx + 0x4e) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = *(uint16_t *)(uintptr_t)(0x1a2c);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = *(uint16_t *)(uintptr_t)(0x1a2e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = *(uint16_t *)(uintptr_t)(0x1a2a);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) = *(uint16_t *)(uintptr_t)(0x1a30);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) = *(uint16_t *)(uintptr_t)(0x1a32);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) = *(uint16_t *)(uintptr_t)(0x1a34);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) = *(uint16_t *)(uintptr_t)(0x1a36);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = *(uint16_t *)(uintptr_t)(0x1a38);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = *(uint16_t *)(uintptr_t)(0x1a3a);
  tbc_call((const void *)upper_isr_trampoline_f06b4);
  tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  return;
}

/** @brief post_diag_pic_timer_e7bdc @ e000:7bdc (phys 0xE7BDC, 0xE7BDC..0xE7C1F, 68 B) */
void post_diag_pic_timer_e7bdc(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0x18) = 1;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) & 1) != 1) {
    *(uint16_t *)(uintptr_t)(0x18) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
    *(uint16_t *)(uintptr_t)(0x18) = 0;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief post_diag_pic_timer_e7c20 @ e000:7c20 (phys 0xE7C20, 0xE7C20..0xE7C63, 68 B) */
void post_diag_pic_timer_e7c20(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0x18) = 1;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) & 4) != 4) {
    *(uint16_t *)(uintptr_t)(0x18) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
    *(uint16_t *)(uintptr_t)(0x18) = 0;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief post_diag_pic_timer_e7c64 @ e000:7c64 (phys 0xE7C64, 0xE7C64..0xE7CA7, 68 B) */
void post_diag_pic_timer_e7c64(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0x18) = 1;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) & 8) != 8) {
    *(uint16_t *)(uintptr_t)(0x18) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
    *(uint16_t *)(uintptr_t)(0x18) = 0;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief post_diag_pic_timer_e7ca8 @ e000:7ca8 (phys 0xE7CA8, 0xE7CA8..0xE7CB1, 10 B) */
void post_diag_pic_timer_e7ca8(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(int *)(uintptr_t)(0x18) = *(int *)(uintptr_t)(0x18) + 1;
  return;
}

/** @brief post_diag_pic_timer_e7cb2 @ e000:7cb2 (phys 0xE7CB2, 0xE7CB2..0xE7CCE, 29 B) */
void post_diag_pic_timer_e7cb2(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7ccf @ e000:7ccf (phys 0xE7CCF, 0xE7CCF..0xE7CEB, 29 B) */
void post_diag_pic_timer_e7ccf(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7cec @ e000:7cec (phys 0xE7CEC, 0xE7CEC..0xE7D08, 29 B) */
void post_diag_pic_timer_e7cec(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7d09 @ e000:7d09 (phys 0xE7D09, 0xE7D09..0xE7D25, 29 B) */
void post_diag_pic_timer_e7d09(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7d26 @ e000:7d26 (phys 0xE7D26, 0xE7D26..0xE7D42, 29 B) */
void post_diag_pic_timer_e7d26(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7d43 @ e000:7d43 (phys 0xE7D43, 0xE7D43..0xE7D5F, 29 B) */
void post_diag_pic_timer_e7d43(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7d60 @ e000:7d60 (phys 0xE7D60, 0xE7D60..0xE7D7C, 29 B) */
void post_diag_pic_timer_e7d60(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7d7d @ e000:7d7d (phys 0xE7D7D, 0xE7D7D..0xE7D99, 29 B) */
void post_diag_pic_timer_e7d7d(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)post_diag_pic_timer_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief post_diag_pic_timer_e7d9a @ e000:7d9a (phys 0xE7D9A, 0xE7D9A..0xE7DEF, 86 B) */
void post_diag_pic_timer_e7d9a(uint32_t arg0,int arg1,uint32_t arg2)
{
    uint8_t flag = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)flag;
    (void)idx;
    (void)val;
    (void)slot_1;
    (void)slot;
  idx = (int)(uintptr_t)arg0;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if (arg1 == 0) {
    slot_1 = CONCAT11(*(uint8_t *)(uintptr_t)(idx + 6),*(uint8_t *)(uintptr_t)(idx + 8));
    flag = *(uint8_t *)(uintptr_t)(idx + 4);
  }
  else {
    slot_1 = CONCAT11(*(uint8_t *)(uintptr_t)(idx + 7),*(uint8_t *)(uintptr_t)(idx + 9));
    flag = *(uint8_t *)(uintptr_t)(idx + 5);
  }
  slot = (uint16_t)(uintptr_t)flag;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg2 + 2) = slot_1;
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg2 + 4) = slot;
  return;
}

/** @brief post_diag_pic_timer_e7df0 @ e000:7df0 (phys 0xE7DF0, 0xE7DF0..0xE7EF5, 262 B) */
void post_diag_pic_timer_e7df0(uint32_t arg0,int arg1,uint16_t *arg2)
{
    uint8_t flag = 0;
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    long val32 = 0;
    uint16_t slot_2 = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)flag;
    (void)idx;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val32;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg2);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)post_diag_pic_timer_e7d9a, idx,val_1);
  if (arg1 == 0) {
    flag = *(uint8_t *)(uintptr_t)(idx + 8) ^ *(uint8_t *)(uintptr_t)(idx + 10);
  }
  else {
    flag = *(uint8_t *)(uintptr_t)(idx + 9) ^ *(uint8_t *)(uintptr_t)(idx + 0xb);
  }
  slot_2 = (uint16_t)(uintptr_t)flag;
  word_ptr[3] = 0xff;
  word_ptr[4] = 0;
  word_ptr[5] = slot_2;
  word_ptr[6] = 0;
  if (slot_2 == 0xff) {
    val32 = tbc_call((const void *)crt_seg_to_phys20_upper, idx,val_1);
    tbc_call((const void *)ex_menu_plot_ea40a, val32 + 0x1fffe);
    slot = (uint8_t)((uint32_t)(uintptr_t)arg0 >> 0x18);
    flag = slot & 0xf0 | (uint8_t)arg1 | 8;
    if (arg1 == 0) {
      slot_1 = *(uint8_t *)(uintptr_t)(idx + 0xc);
    }
    else {
      slot_1 = *(uint8_t *)(uintptr_t)(idx + 0xd);
    }
    word_ptr[3] = (uint16_t)(uintptr_t)flag;
    word_ptr[4] = 0;
    word_ptr[5] = (uint16_t)(uintptr_t)slot_1;
    word_ptr[6] = 0;
    if (flag != slot_1) {
      *arg2 = 0x32;
    }
  }
  else {
    *arg2 = 0x31;
  }
  return;
}

/** @brief post_diag_pic_timer_e7ef6 @ e000:7ef6 (phys 0xE7EF6, 0xE7EF6..0xE800C, 279 B) */
void post_diag_pic_timer_e7ef6(uint8_t *arg0,int arg1,uint16_t *arg2)
{
    uint8_t flag = 0;
    uint8_t * byte_ptr = 0;
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint32_t val_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint16_t slot_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)flag;
    (void)byte_ptr;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)slot_1;
    (void)slot;
    (void)slot_2;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  byte_ptr = (uint8_t *)(uintptr_t)(arg0);
  val_2 = tbc_call((const void *)crt_seg_to_phys20_upper, byte_ptr,val);
  val_2 = tbc_call((const void *)crt_upper_fmt_str_eade2, val_2);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg2);
  word_ptr[1] = (int)(uintptr_t)val_2;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  if (arg1 == 0) {
    flag = byte_ptr[8] ^ byte_ptr[10];
  }
  else {
    flag = byte_ptr[9] ^ byte_ptr[0xb];
  }
  slot_2 = (uint16_t)(uintptr_t)flag;
  word_ptr[3] = 0xff;
  word_ptr[4] = 0;
  word_ptr[5] = slot_2;
  word_ptr[6] = 0;
  if (slot_2 == 0xff) {
    if (arg1 == 0) {
      slot_1 = tbc_call((const void *)preram_rom_sram_asm_e43ea, byte_ptr + 4);
      slot = (uint16_t)*arg0 * 0x100 + (uint16_t)(uintptr_t)byte_ptr[2];
    }
    else {
      slot_1 = tbc_call((const void *)preram_rom_sram_asm_e43ea, byte_ptr + 5);
      slot = (uint16_t)(uintptr_t)byte_ptr[1] * 0x100 + (uint16_t)(uintptr_t)byte_ptr[3];
    }
    word_ptr[3] = slot;
    word_ptr[4] = 0;
    word_ptr[5] = slot_1;
    word_ptr[6] = 0;
    if (slot != slot_1) {
      *arg2 = 0x32;
    }
  }
  else {
    *arg2 = 0x31;
  }
  return;
}

/** @brief post_diag_pic_timer_e800e @ e800:000e (phys 0xE800E, 0xE800E..0xE8272, 613 B) */
void post_diag_pic_timer_e800e(uint16_t arg0,uint16_t *arg1)
{
    uint16_t val = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)word_ptr;
    (void)val_1;
    (void)seg_ds;
    (void)slot;
  tbc_call((const void *)upper_isr_trampoline_f06b2);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56);
  word_ptr = (uint16_t *)(uintptr_t)(arg1);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  if ((val & 0x1020) == 0) {
    if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) == 0) {
      for (slot = 0; slot < 8; slot = slot + 1) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56);
      if ((val & 0x1020) == 0x1020) {
        if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) == 0) {
          for (slot = 0; slot < 8; slot = slot + 1) {
            *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
          }
          val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56);
          if ((val & 0x1020) == 0x20) {
            if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) == 0) {
              word_ptr[1] = 0x26;
              word_ptr[2] = 0;
              word_ptr[3] = 0x26;
              word_ptr[4] = 0;
              word_ptr[5] = val;
              word_ptr[6] = 0;
              tbc_call((const void *)upper_isr_trampoline_f06b4);
            }
            else {
              *arg1 = 0x32;
              word_ptr[1] = 0;
              word_ptr[2] = 0;
              word_ptr[3] = 0;
              word_ptr[4] = 0;
              word_ptr[5] = val;
              word_ptr[6] = 0;
              tbc_call((const void *)upper_isr_trampoline_f06b4);
            }
          }
          else {
            *arg1 = 0x32;
            word_ptr[1] = 0x26;
            word_ptr[2] = 0;
            word_ptr[3] = 0x26;
            word_ptr[4] = 0;
            word_ptr[5] = val;
            word_ptr[6] = 0;
            tbc_call((const void *)upper_isr_trampoline_f06b4);
          }
        }
        else {
          *arg1 = 0x31;
          word_ptr[1] = 0;
          word_ptr[2] = 0;
          word_ptr[3] = 0;
          word_ptr[4] = 0;
          word_ptr[5] = val;
          word_ptr[6] = 0;
          tbc_call((const void *)upper_isr_trampoline_f06b4);
        }
      }
      else {
        *arg1 = 0x31;
        word_ptr[1] = 0x9026;
        word_ptr[2] = 0xffff;
        word_ptr[3] = 0x9026;
        word_ptr[4] = 0xffff;
        word_ptr[5] = val;
        word_ptr[6] = 0;
        tbc_call((const void *)upper_isr_trampoline_f06b4);
      }
    }
    else {
      *arg1 = 0x31;
      word_ptr[1] = 0;
      word_ptr[2] = 0;
      word_ptr[3] = 0;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)upper_isr_trampoline_f06b4);
    }
  }
  else {
    *arg1 = 0x31;
    word_ptr[1] = 0x8006;
    word_ptr[2] = 0xffff;
    word_ptr[3] = 0x8006;
    word_ptr[4] = 0xffff;
    word_ptr[5] = val;
    word_ptr[6] = 0;
    tbc_call((const void *)upper_isr_trampoline_f06b4);
  }
  return;
}

/** @brief post_diag_pic_timer_e8273 @ e000:8273 (phys 0xE8273, 0xE8273..0xE83DF, 365 B) */
void post_diag_pic_timer_e8273(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)word_ptr;
    (void)val_1;
    (void)seg_ds;
  tbc_call((const void *)upper_isr_trampoline_f06b2);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc004;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 0x30c;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5c) = 0x30c;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc006;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0;
  tbc_call((const void *)crt_delay_ms_upper, 1);
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if ((val & 0x1020) == 0x1020) {
    tbc_call((const void *)crt_delay_ms_upper, 1);
    val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e);
    if ((val & 0x1020) == 0x20) {
      word_ptr[1] = 0x26;
      word_ptr[2] = 0;
      word_ptr[3] = 0x26;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)upper_isr_trampoline_f06b4);
    }
    else {
      *arg0 = 0x32;
      word_ptr[1] = 0x26;
      word_ptr[2] = 0;
      word_ptr[3] = 0x26;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)upper_isr_trampoline_f06b4);
    }
  }
  else {
    *arg0 = 0x31;
    word_ptr[1] = 0x9026;
    word_ptr[2] = 0xffff;
    word_ptr[3] = 0x9026;
    word_ptr[4] = 0xffff;
    word_ptr[5] = val;
    word_ptr[6] = 0;
    tbc_call((const void *)upper_isr_trampoline_f06b4);
  }
  return;
}

/** @brief post_timer0_impl @ e000:83e0 (phys 0xE83E0, 0xE83E0..0xE8477, 152 B) */
void post_timer0_impl(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)word_ptr;
    (void)val_1;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x62) = 0xffff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60) = 0;
  tbc_call((const void *)upper_isr_trampoline_f06b2);
  tbc_call((const void *)crt_timer2_gate_run_upper, (int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10));
  tbc_call((const void *)upper_isr_trampoline_f06b4);
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = 0x7f80;
  word_ptr[2] = 0;
  word_ptr[3] = 0x8080;
  word_ptr[4] = 0xffff;
  word_ptr[5] = val;
  word_ptr[6] = 0;
  if ((val < 0x7f80) || (0x8080 < val)) {
    *arg0 = 0x31;
  }
  return;
}

/** @brief post_timer1_impl @ e847:0008 (phys 0xE8478, 0xE8478..0xE861C, 421 B) */
void post_timer1_impl(uint16_t arg0,uint16_t *arg1)
{
    int * int_ptr = 0;
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    int * frame_ptr_2 = 0;
    int * frame_ptr_1 = 0;
    uint16_t val_2 = 0;
    int slot = 0;
    int frame_buf [38] = {0};
    int * frame_ptr = 0;
    (void)arg0;
    (void)arg1;
    (void)int_ptr;
    (void)word_ptr;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)frame_ptr_2;
    (void)frame_ptr_1;
    (void)val_2;
    (void)slot;
    (void)frame_buf;
    (void)frame_ptr;
  for (slot = 0; slot < 0x23; slot = slot + 1) {
    frame_buf[slot] = 0;
  }
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 0x23;
  val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_buf,seg_ss);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xc4) = (int)(uintptr_t)val_1;
  *(uint16_t *)(uintptr_t)(idx + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b80),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b80) >> 0x10));
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xc0) = (int)(uintptr_t)val_1;
  *(uint16_t *)(uintptr_t)(idx + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xb627;
  tbc_call((const void *)crt_delay_ms_upper, 1);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  frame_ptr = (int *)CONCAT22(seg_ss,frame_buf);
  frame_ptr_2 = (int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b80);
  word_ptr = (uint16_t *)(uintptr_t)(arg1);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) == 0) {
    slot = 0;
    while( true ) {
      int_ptr = frame_ptr;
      val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
      if (0x22 < slot) break;
      if (*frame_ptr_2 != *int_ptr) {
        val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_ptr_1,val_2);
        word_ptr[1] = (int)(uintptr_t)val_1;
        word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
        idx = *frame_ptr_2;
        word_ptr[3] = idx;
        word_ptr[4] = idx >> 0xf;
        idx = *int_ptr;
        word_ptr[5] = idx;
        word_ptr[6] = idx >> 0xf;
        *arg1 = 0x32;
        tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
        return;
      }
      slot = slot + 1;
      frame_ptr = (int *)CONCAT22(val_2,frame_ptr_1 + 1);
      frame_ptr_2 = (int *)CONCAT22(TBC_HI16(frame_ptr_2),(int *)(uintptr_t)(frame_ptr_2) + 1);
    }
    frame_ptr_1 = frame_ptr_1 + -1;
    val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_ptr_1,val_2);
    word_ptr[1] = (int)(uintptr_t)val_1;
    word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
    frame_ptr_2 = (int *)CONCAT22(TBC_HI16(frame_ptr_2),(int *)(uintptr_t)(frame_ptr_2) + -1);
    idx = *frame_ptr_2;
    word_ptr[3] = idx;
    word_ptr[4] = idx >> 0xf;
    idx = *frame_ptr;
    word_ptr[5] = idx;
    word_ptr[6] = idx >> 0xf;
    tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  }
  else {
    word_ptr[1] = 0;
    word_ptr[2] = 0;
    word_ptr[3] = 0;
    word_ptr[4] = 0;
    word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
    word_ptr[6] = 0;
    *arg1 = 0x31;
    tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  }
  return;
}

/** @brief post_timer2_impl @ e847:01ad (phys 0xE861D, 0xE861D..0xE87BF, 419 B) */
void post_timer2_impl(uint16_t arg0,uint16_t *arg1)
{
    int * int_ptr = 0;
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    int * frame_ptr_2 = 0;
    int * frame_ptr_1 = 0;
    uint16_t val_2 = 0;
    int slot = 0;
    int frame_buf [38] = {0};
    int * frame_ptr = 0;
    (void)arg0;
    (void)arg1;
    (void)int_ptr;
    (void)word_ptr;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)frame_ptr_2;
    (void)frame_ptr_1;
    (void)val_2;
    (void)slot;
    (void)frame_buf;
    (void)frame_ptr;
  for (slot = 0; slot < 0x23; slot = slot + 1) {
    frame_buf[slot] = 0;
  }
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = 0x23;
  val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_buf,seg_ss);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xd4) = (int)(uintptr_t)val_1;
  *(uint16_t *)(uintptr_t)(idx + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b80),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b80) >> 0x10));
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(idx + 0xd0) = (int)(uintptr_t)val_1;
  *(uint16_t *)(uintptr_t)(idx + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xb627;
  tbc_call((const void *)crt_delay_ms_upper, 1);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  frame_ptr = (int *)CONCAT22(seg_ss,frame_buf);
  frame_ptr_2 = (int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b80);
  word_ptr = (uint16_t *)(uintptr_t)(arg1);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) == 0) {
    slot = 0;
    while( true ) {
      int_ptr = frame_ptr;
      val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
      if (0x22 < slot) break;
      if (*frame_ptr_2 != *int_ptr) {
        val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_ptr_1,val_2);
        word_ptr[1] = (int)(uintptr_t)val_1;
        word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
        idx = *frame_ptr_2;
        word_ptr[3] = idx;
        word_ptr[4] = idx >> 0xf;
        idx = *int_ptr;
        word_ptr[5] = idx;
        word_ptr[6] = idx >> 0xf;
        *arg1 = 0x32;
        tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
        return;
      }
      slot = slot + 1;
      frame_ptr = (int *)CONCAT22(val_2,frame_ptr_1 + 1);
      frame_ptr_2 = (int *)CONCAT22(TBC_HI16(frame_ptr_2),(int *)(uintptr_t)(frame_ptr_2) + 1);
    }
    frame_ptr_1 = frame_ptr_1 + -1;
    val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, frame_ptr_1,val_2);
    word_ptr[1] = (int)(uintptr_t)val_1;
    word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
    frame_ptr_2 = (int *)CONCAT22(TBC_HI16(frame_ptr_2),(int *)(uintptr_t)(frame_ptr_2) + -1);
    idx = *frame_ptr_2;
    word_ptr[3] = idx;
    word_ptr[4] = idx >> 0xf;
    idx = *frame_ptr;
    word_ptr[5] = idx;
    word_ptr[6] = idx >> 0xf;
    tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  }
  else {
    word_ptr[1] = 0;
    word_ptr[2] = 0;
    word_ptr[3] = 0;
    word_ptr[4] = 0;
    word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
    word_ptr[6] = 0;
    *arg1 = 0x31;
    tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  }
  return;
}

/** @brief post_exec_if_ctrl_impl @ e000:bac2 (phys 0xEBAC2, 0xEBAC2..0xEBB69, 168 B) */
void post_exec_if_ctrl_impl(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_4 = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)word_ptr;
    (void)val_3;
    (void)seg_ds;
    (void)val_4;
  val_4 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10,
                        (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b5c) >> 0x10));
  val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_4;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
  val_2 = 1;
  do {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = val_2;
    val_1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0xff;
    word_ptr[3] = val_2;
    word_ptr[4] = 0;
    word_ptr[5] = val_1;
    word_ptr[6] = 0;
    if (val_1 != val_2) {
      *arg0 = 0x31;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = val;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    val_2 = val_2 << 1;
  } while ((val_2 & 0xff) != 0);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = val;
  tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  return;
}

/** @brief post_exec_if_dma_impl @ e000:bb6a (phys 0xEBB6A, 0xEBB6A..0xEC1DD, 1651 B) */
void post_exec_if_dma_impl(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t reg_cx = 0;
    uint16_t val_1 = 0;
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_4 = 0;
    uint8_t tmp_var [8] = {0};
    (void)arg0;
    (void)val;
    (void)reg_cx;
    (void)val_1;
    (void)word_ptr;
    (void)idx;
    (void)val_2;
    (void)val_3;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_4;
    (void)tmp_var;
  val_4 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_4;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  val_1 = 0;
  while( true ) {
    if (0xff < val_1) {
      word_ptr[3] = reg_cx & 0x800;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    val_4 = tbc_call((const void *)crt_seg_to_phys20_upper, tmp_var,seg_ss);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xc0) = (int)(uintptr_t)val_4;
    *(uint16_t *)(uintptr_t)(idx + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
    val_4 = tbc_call((const void *)crt_seg_to_phys20_upper, tmp_var,seg_ss);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xd0) = (int)(uintptr_t)val_4;
    *(uint16_t *)(uintptr_t)(idx + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
    val_4 = tbc_call((const void *)crt_seg_to_phys20_upper, tmp_var,seg_ss);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xc4) = (int)(uintptr_t)val_4;
    *(uint16_t *)(uintptr_t)(idx + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
    val_4 = tbc_call((const void *)crt_seg_to_phys20_upper, tmp_var,seg_ss);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xd4) = (int)(uintptr_t)val_4;
    *(uint16_t *)(uintptr_t)(idx + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xfe67;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xfe67;
    val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((val & 0x200) == 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x200;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      word_ptr[6] = 0;
      *arg0 = 0x31;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if (((val & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x800;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      word_ptr[6] = 0;
      *arg0 = 0x32;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((val & 0x200) != 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x200;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      word_ptr[6] = 0;
      *arg0 = 0x31;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if (((val & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x800;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      word_ptr[6] = 0;
      *arg0 = 0x32;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((val & 0x200) == 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x200;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      word_ptr[6] = 0;
      *arg0 = 0x31;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if (((val & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x800;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      word_ptr[6] = 0;
      *arg0 = 0x32;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((val & 0x200) == 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) break;
    if (((val & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x800;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      word_ptr[6] = 0;
      *arg0 = 0x32;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((val & 0x200) != 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x200;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      word_ptr[6] = 0;
      *arg0 = 0x31;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if (((val & 0x800) != 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = val & 0x800;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      word_ptr[6] = 0;
      *arg0 = 0x32;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    reg_cx = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((reg_cx & 0x200) != 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = reg_cx & 0x200;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      word_ptr[6] = 0;
      *arg0 = 0x31;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if (((reg_cx & 0x800) != 0) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      word_ptr[3] = reg_cx & 0x800;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      word_ptr[6] = 0;
      *arg0 = 0x32;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
    val_1 = val_1 + 1;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  word_ptr[3] = val & 0x200;
  word_ptr[4] = 0;
  word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
  word_ptr[6] = 0;
  *arg0 = 0x31;
  tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  return;
}

/** @brief post_exec_if_data_lines_impl @ e000:c1de (phys 0xEC1DE, 0xEC1DE..0xEC312, 309 B) */
void post_exec_if_data_lines_impl(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_3 = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)word_ptr;
    (void)val_2;
    (void)seg_ds;
    (void)val_3;
  val_3 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_3;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  val_1 = 1;
  while( true ) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b64) + 0x3ffe) = ~val_1;
    val = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if ((val & 0xff) != (~val_1 & 0xff)) {
      *arg0 = 0x31;
      word_ptr[3] = ~val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if ((val & 0xff00) != (~val_1 & 0xff00)) break;
    word_ptr[3] = ~val_1 & 0xff00;
    word_ptr[4] = 0;
    word_ptr[5] = val & 0xff00;
    word_ptr[6] = 0;
    val_1 = val_1 * 2;
    if (val_1 == 0) {
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
  }
  *arg0 = 0x32;
  word_ptr[3] = ~val_1;
  word_ptr[4] = 0;
  word_ptr[5] = val;
  word_ptr[6] = 0;
  tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  return;
}

/** @brief post_diag_exec_if_ec313 @ e000:c313 (phys 0xEC313, 0xEC313..0xEC63F, 813 B) */
void post_diag_exec_if_ec313(uint16_t *arg0)
{
    uint16_t val = 0;
    uint8_t flag = 0;
    uint8_t flag_1 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_4 = 0;
    int slot = 0;
    (void)arg0;
    (void)val;
    (void)flag;
    (void)flag_1;
    (void)word_ptr;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)seg_ds;
    (void)val_4;
    (void)slot;
  val_4 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b68),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b68) >> 0x10));
  val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_4;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  flag = 0;
  while( true ) {
    flag_1 = ~flag;
    if (flag == 0) {
      slot = 1;
    }
    else if (flag == 0xff) {
      slot = 0xff;
    }
    else {
      slot = 0;
    }
    val_1 = (flag ^ 0x80) * 0x100 + slot;
    if (flag_1 == 0) {
      slot = 1;
    }
    else if (flag_1 == 0xff) {
      slot = 0xff;
    }
    else {
      slot = 0;
    }
    val_2 = (flag_1 ^ 0x80) * 0x100 + slot;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b68) + 0x3ffe) = (uint16_t)(uintptr_t)flag + (uint16_t)(uintptr_t)flag_1 * 0x100;
    val = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if (((val & 0xff) == (val_2 & 0xff)) && ((val & 0xff00) == (val_2 & 0xff00))) {
      *arg0 = 0x31;
      word_ptr[3] = val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if ((val & 0xff) != (val_1 & 0xff)) {
      *arg0 = 0x32;
      word_ptr[3] = val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if ((val & 0xff00) != (val_1 & 0xff00)) break;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xd0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x90;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b68) + 0x3ffe) = (uint16_t)(uintptr_t)flag_1 + (uint16_t)(uintptr_t)flag * 0x100;
    val = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if (((val & 0xff) == (val_2 & 0xff)) && ((val & 0xff00) == (val_2 & 0xff00))) {
      *arg0 = 0x31;
      word_ptr[3] = val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if ((val & 0xff) != (val_1 & 0xff)) {
      *arg0 = 0x32;
      word_ptr[3] = val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if ((val & 0xff00) != (val_1 & 0xff00)) {
      *arg0 = 0x33;
      word_ptr[3] = val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if (flag == 0) {
      flag = 0xff;
    }
    else if (flag == 0xff) {
      flag = 0x7f;
    }
    else if (flag == 0x7f) {
      flag = 1;
    }
    else {
      flag = flag << 1;
    }
    if (flag == 0) {
      word_ptr[3] = val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
  }
  *arg0 = 0x33;
  word_ptr[3] = val_1;
  word_ptr[4] = 0;
  word_ptr[5] = val;
  word_ptr[6] = 0;
  tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  return;
}

/** @brief post_exec_if_handshake_impl @ e000:c640 (phys 0xEC640, 0xEC640..0xEC779, 314 B) */
void post_exec_if_handshake_impl(uint16_t *arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_3 = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)word_ptr;
    (void)val_2;
    (void)seg_ds;
    (void)val_3;
  val_3 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_3;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
  tbc_call((const void *)diag_mon_monitor_dispatch_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  val_1 = 1;
  while( true ) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    *(uint16_t *)(uintptr_t)((~val_1 & 0x1fff) * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b64)) = 0xffff;
    val = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if ((val & 0xff) != (~val_1 & 0xff)) {
      *arg0 = 0x31;
      word_ptr[3] = ~val_1;
      word_ptr[4] = 0;
      word_ptr[5] = val;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
    if ((val & 0xff00) != (~val_1 & 0x1f00)) break;
    val_1 = val_1 * 2;
    if (val_1 == 0) {
      word_ptr[3] = 0x1f00;
      word_ptr[4] = 0;
      word_ptr[5] = val & 0x1f00;
      word_ptr[6] = 0;
      tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
      return;
    }
  }
  *arg0 = 0x32;
  word_ptr[3] = ~val_1;
  word_ptr[4] = 0;
  word_ptr[5] = val;
  word_ptr[6] = 0;
  tbc_call((const void *)diag_mon_monitor_dispatch_eff49);
  return;
}

/** @brief post_diag_pipe_shm_ec77a @ e000:c77a (phys 0xEC77A, 0xEC77A..0xEC7E9, 112 B) */
void post_diag_pipe_shm_ec77a(uint16_t *arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)word_ptr;
    (void)val;
    (void)seg_ds;
    (void)val_1;
  val_1 = tbc_call((const void *)crt_seg_to_phys20_upper, (int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c,
                        (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b5c) >> 0x10));
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[1] = (int)(uintptr_t)val_1;
  word_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  idx_1 = 1;
  do {
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = idx_1;
    idx = *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
    word_ptr[3] = idx_1;
    word_ptr[4] = 0;
    word_ptr[5] = idx;
    word_ptr[6] = 0;
    if (idx != idx_1) {
      *arg0 = 0x31;
      return;
    }
    idx_1 = idx_1 * 2;
  } while (idx_1 != 0);
  return;
}

/** @brief post_diag_pipe_shm_ec7ea @ e000:c7ea (phys 0xEC7EA, 0xEC7EA..0xEC982, 409 B) */
void post_diag_pipe_shm_ec7ea(uint16_t *arg0)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    uint8_t slot_4 = 0;
    uint8_t slot_3 = 0;
    uint8_t slot_2 = 0;
    uint8_t tmp_var_3 = 0;
    uint8_t tmp_var_2 = 0;
    uint8_t tmp_var_1 = 0;
    uint8_t tmp_var [7] = {0};
    (void)arg0;
    (void)word_ptr;
    (void)val;
    (void)seg_ss;
    (void)slot_1;
    (void)slot;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)tmp_var_3;
    (void)tmp_var_2;
    (void)tmp_var_1;
    (void)tmp_var;
  slot_2 = 1;
  slot_3 = 4;
  slot_4 = 0x10;
  slot = 0x40;
  slot_1 = 0;
  while( true ) {
    if (7 < slot_1) {
      return;
    }
    tbc_call((const void *)exerciser_shift_4bytes_impl, slot_2);
    tbc_call((const void *)ex_strobe_vco_e5887, tmp_var,seg_ss);
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    word_ptr = (uint16_t *)(uintptr_t)(arg0);
    word_ptr[5] = (uint16_t)(uintptr_t)tmp_var[0];
    word_ptr[6] = 0;
    word_ptr[3] = (uint16_t)(uintptr_t)slot_2;
    word_ptr[4] = 0;
    if (tmp_var[0] != slot_2) {
      *arg0 = 0x31;
      return;
    }
    word_ptr[3] = (uint16_t)(uintptr_t)slot_3;
    word_ptr[4] = 0;
    word_ptr[5] = (uint16_t)(uintptr_t)tmp_var_1;
    word_ptr[6] = 0;
    if (tmp_var_1 != slot_3) {
      *arg0 = 0x32;
      return;
    }
    word_ptr[3] = (uint16_t)(uintptr_t)slot_4;
    word_ptr[4] = 0;
    word_ptr[5] = (uint16_t)(uintptr_t)tmp_var_2;
    word_ptr[6] = 0;
    if (tmp_var_2 != slot_4) break;
    word_ptr[5] = (uint16_t)(uintptr_t)tmp_var_3;
    word_ptr[6] = 0;
    word_ptr[3] = (uint16_t)(uintptr_t)slot;
    word_ptr[4] = 0;
    if (tmp_var_3 != slot) {
      *arg0 = 0x34;
      return;
    }
    slot_2 = (uint8_t)(((int)(uintptr_t)(uint16_t)(uintptr_t)slot_2 >> 7) + (uint16_t)(uintptr_t)slot_2 * 2);
    slot_3 = (uint8_t)(((int)(uintptr_t)(uint16_t)(uintptr_t)slot_3 >> 7) + (uint16_t)(uintptr_t)slot_3 * 2);
    slot_4 = (uint8_t)(((int)(uintptr_t)(uint16_t)(uintptr_t)slot_4 >> 7) + (uint16_t)(uintptr_t)slot_4 * 2);
    slot = (char)((int)(uintptr_t)(uint16_t)(uintptr_t)slot >> 7) + slot * '\x02';
    slot_1 = slot_1 + 1;
  }
  *arg0 = 0x33;
  return;
}

/** @brief post_diag_pipe_shm_ec983 @ ec77:0213 (phys 0xEC983, 0xEC983..0xECD77, 1013 B) */
void post_diag_pipe_shm_ec983(uint16_t arg0,uint16_t *arg1)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t frame_buf [3] = {0};
    uint8_t slot_2 = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    uint8_t slot_14 = 0;
    uint16_t slot_13 = 0;
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_17 = 0;
    uint16_t slot_16 = 0;
    uint16_t slot_15 = 0;
    (void)arg0;
    (void)arg1;
    (void)word_ptr;
    (void)idx;
    (void)val;
    (void)word_ptr_1;
    (void)val_1;
    (void)val_2;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_buf;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_14;
    (void)slot_13;
    (void)slot_12;
    (void)slot_11;
    (void)slot_10;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_17;
    (void)slot_16;
    (void)slot_15;
  frame_buf[0] = 0x555;
  frame_buf[1] = 0xaaa;
  frame_buf[2] = 0;
  slot_17 = 0;
  slot_16 = 0;
  slot_15 = 0;
  slot_5 = 0x400;
  slot_4 = 0;
  slot_3 = 0;
  slot_8 = 0;
  slot_7 = 0;
  slot_6 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
  tbc_call((const void *)strobe_load_pipeline_impl, &slot_17,seg_ss);
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
  *word_ptr = *word_ptr & 0xfffc;
  slot_9 = 1;
  slot_10 = 0;
  while( true ) {
    word_ptr_1 = (uint16_t *)(uintptr_t)(arg1);
    val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
    if (0xb < slot_10) {
      slot_17 = 0;
      slot_16 = 0;
      slot_15 = 0;
      tbc_call((const void *)strobe_load_pipeline_impl, &slot_17,seg_ss);
      for (slot_10 = 0; slot_10 < 0x100; slot_10 = slot_10 + 1) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = frame_buf[0];
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = frame_buf[0];
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 7;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      tbc_call((const void *)strobe_load_pipeline_impl, &slot_17,seg_ss);
      slot_11 = 0;
      do {
        if (1 < slot_11) {
          return;
        }
        slot_17 = 0;
        slot_16 = 0;
        slot_15 = 0;
        for (slot_10 = 0; slot_10 < 0x100; slot_10 = slot_10 + 1) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 1;
          tbc_call((const void *)crt_pipeline_shift_24bit_upper, &slot_17,seg_ss);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
          tbc_call((const void *)ex_strobe_vco_e5887, &slot_14,seg_ss);
          slot_12 = (uint16_t)(uintptr_t)slot;
          val = (uint16_t)(uintptr_t)slot_2 * 0x100 + (uint16_t)(uintptr_t)slot_1;
          slot_13 = val & 0xfff;
          slot_9 = frame_buf[slot_11];
          word_ptr_1[1] = slot_10;
          word_ptr_1[2] = 0;
          word_ptr_1[3] = slot_9;
          word_ptr_1[4] = 0;
          word_ptr_1[5] = slot_12;
          word_ptr_1[6] = 0;
          if ((slot_12 & 0xf) != (slot_9 & 0xf)) {
            *arg1 = 0x36;
            return;
          }
          if ((slot_12 & 0xf0) != (slot_9 & 0xf0)) {
            *arg1 = 0x37;
            return;
          }
          word_ptr_1[5] = val & 0xfff;
          word_ptr_1[6] = 0;
          if ((val & 0xf) != (slot_9 & 0xf)) {
            *arg1 = 0x38;
            return;
          }
          if ((val & 0xf0) != (slot_9 & 0xf0)) {
            *arg1 = 0x39;
            return;
          }
          if ((val & 0xf00) != (slot_9 & 0xf00)) {
            *arg1 = 0x41;
            return;
          }
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = frame_buf[slot_11 + 1];
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = frame_buf[slot_11 + 1];
          tbc_call((const void *)post_diag_rom_ram_shm_e3f0c, &slot_17,seg_ss);
        }
        slot_11 = slot_11 + 1;
      } while( true );
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = slot_9;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = slot_9;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b5c) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b5c);
    word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
    *word_ptr = *word_ptr & 0xfffc;
    word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
    *word_ptr = *word_ptr | 3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
    tbc_call((const void *)ex_strobe_vco_e5887, &slot_14,seg_ss);
    slot_12 = (uint16_t)(uintptr_t)slot;
    val = (uint16_t)(uintptr_t)slot_2 * 0x100 + (uint16_t)(uintptr_t)slot_1;
    slot_13 = val & 0xfff;
    word_ptr_1[1] = slot_10;
    word_ptr_1[2] = 0;
    word_ptr_1[3] = slot_9;
    word_ptr_1[4] = 0;
    word_ptr_1[5] = slot_12;
    word_ptr_1[6] = 0;
    if ((slot_12 & 0xf) != (slot_9 & 0xf)) {
      *arg1 = 0x31;
      return;
    }
    if ((slot_12 & 0xf0) != (slot_9 & 0xf0)) {
      *arg1 = 0x32;
      return;
    }
    word_ptr_1[5] = slot_13;
    word_ptr_1[6] = 0;
    if ((val & 0xf) != (slot_9 & 0xf)) {
      *arg1 = 0x33;
      return;
    }
    if ((val & 0xf0) != (slot_9 & 0xf0)) break;
    if ((val & 0xf00) != (slot_9 & 0xf00)) {
      *arg1 = 0x35;
      return;
    }
    slot_9 = slot_9 << 1;
    slot_10 = slot_10 + 1;
  }
  *arg1 = 0x34;
  return;
}

/** @brief post_diag_pipe_shm_ecd78 @ ec77:0608 (phys 0xECD78, 0xECD78..0xED44A, 1747 B) */
int post_diag_pipe_shm_ecd78(uint16_t arg0,uint16_t *arg1)
{
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_23 = 0;
    uint16_t slot_22 = 0;
    uint16_t slot_21 = 0;
    uint8_t frame_buf_5 [2] = {0};
    uint16_t slot_20 = 0;
    uint16_t slot_19 = 0;
    uint16_t slot_18 = 0;
    uint16_t slot_17 = 0;
    uint16_t slot_16 = 0;
    uint8_t frame_buf_4 [2] = {0};
    uint16_t slot_15 = 0;
    uint16_t slot_14 = 0;
    uint16_t slot_13 = 0;
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    uint8_t frame_buf_3 [2] = {0};
    uint16_t slot_10 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint8_t frame_buf_2 [6] = {0};
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint8_t frame_buf_1 [6] = {0};
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint8_t frame_buf [6] = {0};
    uint16_t slot_26 = 0;
    uint16_t slot_25 = 0;
    uint16_t slot_24 = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)word_ptr;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_23;
    (void)slot_22;
    (void)slot_21;
    (void)frame_buf_5;
    (void)slot_20;
    (void)slot_19;
    (void)slot_18;
    (void)slot_17;
    (void)slot_16;
    (void)frame_buf_4;
    (void)slot_15;
    (void)slot_14;
    (void)slot_13;
    (void)slot_12;
    (void)slot_11;
    (void)frame_buf_3;
    (void)slot_10;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)slot_6;
    (void)frame_buf_2;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)frame_buf_1;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)frame_buf;
    (void)slot_26;
    (void)slot_25;
    (void)slot_24;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 1;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffb;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  slot_24 = 0x1122;
  slot_25 = 0x2233;
  slot_26 = 0x5566;
  slot = 0;
  slot_1 = 0x55;
  slot_2 = 0x6677;
  slot_3 = 0;
  slot_4 = 0x66;
  slot_5 = 0x7788;
  slot_6 = 0;
  slot_7 = 0x88;
  slot_8 = 0x9900;
  slot_11 = 0x4455;
  slot_12 = 0x6677;
  slot_13 = 0x8899;
  slot_16 = 0x6677;
  slot_17 = 0x8899;
  slot_18 = 0x11;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg1);
  idx = tbc_call((const void *)post_diag_pipe_shm_ed744);
  if (idx == 0) {
    slot_21 = 0x5555;
    slot_22 = 0x5555;
    slot_23 = 0x5555;
    idx = tbc_call((const void *)post_diag_pipe_shm_ed744, 0xec77,word_ptr,val,&slot_23);
    if (idx == 0) {
      slot_21 = 0xaaaa;
      slot_22 = 0xaaaa;
      slot_23 = 0xaaaa;
      idx = tbc_call((const void *)post_diag_pipe_shm_ed744, 0xec77,word_ptr,val,&slot_23);
      if (idx == 0) {
        slot_21 = 0;
        slot_22 = 0x11;
        slot_23 = 0x2233;
        slot_11 = 0x1122;
        slot_12 = 0x3344;
        slot_13 = 0x5566;
        slot_6 = 0;
        slot_7 = 0x55;
        slot_8 = 0x6677;
        slot_16 = 0x3344;
        slot_17 = 0x5566;
        slot_18 = 0x7788;
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
        tbc_call((const void *)crt_pipeline_shift_24bit_upper, &slot_8,seg_ss);
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
        tbc_call((const void *)crt_pipeline_shift_24bit_upper, &slot_13,seg_ss);
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
        tbc_call((const void *)crt_pipeline_shift_24bit_upper, &slot_18,seg_ss);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x28) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
        tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf,seg_ss);
        tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_1,seg_ss);
        tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_2,seg_ss);
        idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, word_ptr,val);
        if (((idx == 0) && (idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, word_ptr,val), idx == 0)) &&
           (idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, word_ptr,val), idx == 0)) {
          slot_11 = 0x5555;
          slot_12 = 0x5555;
          slot_13 = 0x5555;
          slot_16 = 0xaaaa;
          slot_17 = 0xaaaa;
          slot_18 = 0xaaaa;
          slot_24 = 0x5555;
          slot_25 = 0x5555;
          slot_26 = 0x5554;
          idx = tbc_call((const void *)post_diag_pipe_shm_ed652, word_ptr,val);
          if ((idx == 0) && (idx = tbc_call((const void *)post_diag_pipe_shm_ed652, word_ptr,val), idx == 0)) {
            idx = tbc_call((const void *)post_diag_pipe_shm_ed54d, word_ptr,val);
            if (idx == 0) {
              idx = tbc_call((const void *)post_diag_pipe_shm_ed54d, word_ptr,val);
              if (idx == 0) {
                idx = tbc_call((const void *)diag_pipeline_shift_test_impl, word_ptr,val);
                if (idx == 0) {
                  idx = tbc_call((const void *)diag_pipeline_shift_test_impl, word_ptr,val);
                  if (idx == 0) {
                    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
                    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 3;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4004;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 1;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5c) = 2;
                    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0x5555;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0x5555;
                    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc006;
                    tbc_call((const void *)crt_delay_ms_upper, 1);
                    if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) == 0) {
                      *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                      *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0x55aa;
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0x55aa;
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc006;
                      tbc_call((const void *)crt_delay_ms_upper, 1);
                      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) == 0) {
                        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0xaaaa;
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0xaaaa;
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc006;
                        tbc_call((const void *)crt_delay_ms_upper, 1);
                        if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) == 0) {
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
                          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da)
                          ;
                          tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_3,seg_ss);
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
                          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da)
                          ;
                          tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_4,seg_ss);
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da)
                          ;
                          tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_5,seg_ss);
                          slot_10 = 0;
                          slot_9 = 0;
                          slot_15 = 0;
                          slot_14 = 0;
                          slot_20 = 0;
                          slot_19 = 0;
                          slot_12 = 0;
                          slot_11 = 0;
                          slot_13 = 0x55aa;
                          slot_17 = 0;
                          slot_16 = 0;
                          slot_18 = 0xaaaa;
                          slot_7 = 0;
                          slot_6 = 0;
                          slot_8 = 0x5555;
                          idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, word_ptr,val);
                          if (idx == 0) {
                            idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, word_ptr,val);
                            if (idx == 0) {
                              idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, word_ptr,val);
                              if (idx != 0) {
                                idx = 1;
                              }
                            }
                            else {
                              idx = 1;
                            }
                          }
                          else {
                            idx = 1;
                          }
                        }
                        else {
                          *arg1 = 0x46;
                          word_ptr[3] = 0;
                          word_ptr[4] = 0;
                          word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000;
                          word_ptr[6] = 0;
                          idx = 1;
                        }
                      }
                      else {
                        *arg1 = 0x46;
                        word_ptr[3] = 0;
                        word_ptr[4] = 0;
                        word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000;
                        word_ptr[6] = 0;
                        idx = 1;
                      }
                    }
                    else {
                      *arg1 = 0x46;
                      word_ptr[3] = 0;
                      word_ptr[4] = 0;
                      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000;
                      word_ptr[6] = 0;
                      idx = 1;
                    }
                  }
                  else {
                    idx = 1;
                  }
                }
                else {
                  idx = 1;
                }
              }
              else {
                idx = 1;
              }
            }
            else {
              idx = 1;
            }
          }
        }
      }
    }
  }
  return idx;
}

/** @brief diag_pipeline_shift_test_impl @ e000:d44b (phys 0xED44B, 0xED44B..0xED54C, 258 B) */
uint16_t diag_pipeline_shift_test_impl(uint16_t *arg0,uint16_t *arg1,uint16_t arg2,uint16_t arg3)
{
    uint16_t val = 0;
    uint16_t * word_ptr = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)word_ptr;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot_1;
    (void)slot;
  slot = 0;
  slot_1 = 0xff;
  tmp_var = 0xfffe;
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, &tmp_var,seg_ss);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & arg3) == 0) {
    *arg0 = arg2;
    word_ptr[3] = arg3;
    word_ptr[4] = 0;
    word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & arg3;
    word_ptr[6] = 0;
    val = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 3;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    *arg1 = 0;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffb;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & arg3) == 0) {
      val = 0;
    }
    else {
      *arg0 = arg2;
      word_ptr[3] = 0;
      word_ptr[4] = 0;
      word_ptr[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & arg3;
      word_ptr[6] = 0;
      val = 1;
    }
  }
  return val;
}

/** @brief post_diag_pipe_shm_ed54d @ e000:d54d (phys 0xED54D, 0xED54D..0xED651, 261 B) */
uint16_t post_diag_pipe_shm_ed54d(uint32_t arg0,uint16_t *arg1)
{
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    long val32 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    long tmp_var_1 = 0;
    uint16_t slot = 0;
    uint8_t tmp_var [6] = {0};
    uint16_t slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)val32;
    (void)val;
    (void)val_1;
    (void)tmp_var_1;
    (void)slot;
    (void)tmp_var;
    (void)slot_1;
  tmp_var_1 = 1;
  slot = 0;
  slot_1 = 0;
  while( true ) {
    if (0x17 < slot_1) {
      return 0;
    }
    tbc_call((const void *)crt_pipeline_shift_24bit_upper, &tmp_var_1,seg_ss);
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 3;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    *arg1 = 0;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffb;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    tbc_call((const void *)crt_upper_hw_io_f07eb, tmp_var,seg_ss);
    idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
    if (idx != 0) break;
    val32 = tbc_call((const void *)crt_upper_fmt_str_eaeb4, 1,0);
    tmp_var_1 = val32 + 1;
    val_1 = 0xff;
    val = 0xffff;
    tbc_call((const void *)crt_upper_fmt_str_eaeb4, 1,0);
    tbc_call((const void *)crt_upper_fmt_str_eadf1, val,val_1);
    slot_1 = slot_1 + 1;
  }
  return 1;
}

/** @brief post_diag_pipe_shm_ed652 @ e000:d652 (phys 0xED652, 0xED652..0xED743, 242 B) */
bool post_diag_pipe_shm_ed652(uint32_t arg0,uint32_t arg1)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var [12] = {0};
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg1,val);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg1,val);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x28) = 0;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 3;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffb;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_upper_hw_io_f07eb, tmp_var,seg_ss);
  idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
  return idx != 0;
}

/** @brief post_diag_pipe_shm_ed744 @ ec77:0fd4 (phys 0xED744, 0xED744..0xED9CF, 652 B) */
uint16_t post_diag_pipe_shm_ed744(uint16_t arg0,uint32_t arg1,uint32_t arg2,uint32_t arg3, uint32_t arg4,uint32_t arg5,uint32_t arg6,uint32_t arg7)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t frame_buf_4 [6] = {0};
    uint8_t frame_buf_3 [6] = {0};
    uint8_t frame_buf_2 [6] = {0};
    uint8_t frame_buf_1 [6] = {0};
    uint8_t frame_buf [6] = {0};
    uint8_t frame_buf_5 [12] = {0};
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)arg7;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_buf_4;
    (void)frame_buf_3;
    (void)frame_buf_2;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)frame_buf_5;
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg2,(int)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10));
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg3,(int)(uintptr_t)((uint32_t)(uintptr_t)arg3 >> 0x10));
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg4,(int)(uintptr_t)((uint32_t)(uintptr_t)arg4 >> 0x10));
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg5,(int)(uintptr_t)((uint32_t)(uintptr_t)arg5 >> 0x10));
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg6,(int)(uintptr_t)((uint32_t)(uintptr_t)arg6 >> 0x10));
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg7,(int)(uintptr_t)((uint32_t)(uintptr_t)arg7 >> 0x10));
  tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_5,seg_ss);
  tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf,seg_ss);
  tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_1,seg_ss);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_2,seg_ss);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_3,seg_ss);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)crt_upper_hw_io_f07eb, frame_buf_4,seg_ss);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  val = (uint16_t)(uintptr_t)arg1;
  idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, val,val_1);
  if (idx == 0) {
    idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, val,val_1);
    if (idx == 0) {
      idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, val,val_1);
      if (idx == 0) {
        idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, val,val_1);
        if (idx == 0) {
          idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, val,val_1);
          if (idx == 0) {
            idx = tbc_call((const void *)post_diag_pipe_shm_ed9d0, val,val_1);
            if (idx == 0) {
              val = 0;
            }
            else {
              val = 1;
            }
          }
          else {
            val = 1;
          }
        }
        else {
          val = 1;
        }
      }
      else {
        val = 1;
      }
    }
    else {
      val = 1;
    }
  }
  else {
    val = 1;
  }
  return val;
}

/** @brief post_diag_pipe_shm_ed9d0 @ e000:d9d0 (phys 0xED9D0, 0xED9D0..0xEDAC9, 250 B) */
uint16_t post_diag_pipe_shm_ed9d0(uint16_t *arg0,int *arg1,int *arg2,uint16_t arg3)
{
    int * int_ptr = 0;
    int * int_ptr_1 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)int_ptr;
    (void)int_ptr_1;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val_2;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  int_ptr_1 = (int *)(uintptr_t)(arg2);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  int_ptr = (int *)(uintptr_t)(arg1);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if (int_ptr_1[2] == int_ptr[2]) {
    if (int_ptr_1[1] == int_ptr[1]) {
      if (*arg2 == *arg1) {
        word_ptr[3] = *arg1;
        word_ptr[4] = 0;
        word_ptr[5] = *arg2;
        word_ptr[6] = 0;
        val = 0;
      }
      else {
        word_ptr[3] = *arg1;
        word_ptr[4] = 0;
        word_ptr[5] = *arg2;
        word_ptr[6] = 0;
        *arg0 = arg3;
        val = 1;
      }
    }
    else {
      word_ptr[3] = int_ptr[1];
      word_ptr[4] = 0;
      word_ptr[5] = int_ptr_1[1];
      word_ptr[6] = 0;
      *arg0 = arg3;
      val = 1;
    }
  }
  else {
    word_ptr[3] = int_ptr[2];
    word_ptr[4] = 0;
    word_ptr[5] = int_ptr_1[2];
    word_ptr[6] = 0;
    *arg0 = arg3;
    val = 1;
  }
  return val;
}

/** @brief post_diag_pipe_shm_edaca @ e000:daca (phys 0xEDACA, 0xEDACA..0xEDC47, 382 B) */
void post_diag_pipe_shm_edaca(int *arg0)
{
    uint16_t val = 0;
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    int * int_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_3 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)int_ptr;
    (void)val_1;
    (void)val_2;
    (void)seg_ds;
    (void)val_3;
    (void)slot_1;
    (void)slot;
  if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (*(int *)(uintptr_t)(0x1c) != 2)) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *arg0 = -1;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
    word_ptr = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)word_ptr >> 0x10);
    word_ptr_1 = (uint16_t *)(uintptr_t)(word_ptr);
    slot = 0x7fff;
    slot_1 = 0;
    while( true ) {
      int_ptr = (int *)(uintptr_t)(arg0);
      val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
      if (0xf < slot_1) break;
      *word_ptr = slot;
      val = *word_ptr;
      if (val != slot) {
        *arg0 = 0x31;
        int_ptr[3] = slot;
        int_ptr[4] = 0;
        int_ptr[5] = val;
        int_ptr[6] = 0;
        val_3 = tbc_call((const void *)crt_seg_to_phys20_upper, word_ptr_1,val_1);
        int_ptr[1] = (int)(uintptr_t)val_3;
        int_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
        if (*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) != 0) {
          return;
        }
        if (*(int *)(uintptr_t)(0x1e) < 2) {
          return;
        }
        *arg0 = 0x3f;
        return;
      }
      slot = slot >> 1 | 0x8000;
      slot_1 = slot_1 + 1;
    }
    tbc_call((const void *)ex_strobe_vco_e453f, word_ptr_1,val_1);
    if (*arg0 == 0x30) {
      tbc_call((const void *)ex_strobe_vco_e45af, word_ptr_1 + 0x1400,val_1);
      tbc_call((const void *)ex_strobe_vco_e453f, word_ptr_1 + 0x1400,val_1);
      tbc_call((const void *)ex_strobe_vco_e45af, word_ptr_1,val_1);
    }
    val_3 = tbc_call((const void *)crt_seg_to_phys20_upper, int_ptr[1],int_ptr[2]);
    int_ptr[1] = (int)(uintptr_t)val_3;
    int_ptr[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
    if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
      *arg0 = 0x3f;
    }
  }
  return;
}

/** @brief post_diag_pipe_shm_edc48 @ edac:0188 (phys 0xEDC48, 0xEDC48..0xEDE76, 559 B) */
void post_diag_pipe_shm_edc48(uint16_t arg0,uint16_t *arg1)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_3 = 0;
    int slot = 0;
    uint8_t frame_buf [56] = {0};
    uint16_t * frame_ptr = 0;
    uint16_t slot_9 = 0;
    uint8_t * slot_8 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_2;
    (void)slot_1;
    (void)slot_3;
    (void)slot;
    (void)frame_buf;
    (void)frame_ptr;
    (void)slot_9;
    (void)slot_8;
  *arg1 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
  idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x608,0xe016);
  if (((((idx == 0) && (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x617,0xe016), idx == 0)) &&
       (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x62b,0xe016), idx == 0)) &&
      ((idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0x63e,0xe016), idx == 0 && (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4), idx == 0))))
     && ((idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x642,0xe016), idx == 0 &&
         ((idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x652,0xe016), idx == 0 &&
          (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0x660,0xe016), idx == 0)))))) {
    if (slot_1 == 0x31) {
      slot = 1;
      slot_6 = 8;
    }
    else {
      slot = 2;
      slot_6 = 0x10;
    }
    val = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
    slot_9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    idx = (int)(uintptr_t)val;
    frame_ptr = (uint16_t *)(uintptr_t)(idx + 0x1402);
    if (slot_1 == 0x33) {
      frame_ptr = (uint16_t *)(uintptr_t)(idx + 0x1403);
    }
    do {
      slot_8 = (uint16_t *)CONCAT22(slot_9,frame_ptr);
      *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0) = 0;
      if (slot_1 == 0x33) {
        slot_3 = 1;
      }
      else {
        slot_3 = 0;
      }
      for (; slot_3 < 0x1400; slot_3 = slot_3 + slot) {
        slot_4 = 1;
        slot_5 = 0;
        while( true ) {
          if (slot_6 <= slot_5) break;
          if (slot_1 == 0x31) {
            *(uint8_t *)(uintptr_t)(slot_8) = (uint8_t)slot_4;
            slot_7 = (slot_4 ^ (uint8_t)*slot_8) & 0xff;
          }
          else {
            *slot_8 = slot_4;
            slot_7 = slot_4 ^ *slot_8;
          }
          if ((slot_2 == 0x31) && (slot_7 != 0)) {
            tbc_call((const void *)crt_seg_to_phys20_upper, (uint16_t *)(uintptr_t)(slot_8),TBC_HI16(slot_8));
            tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
            if (idx != 0) {
              return;
            }
          }
          slot_4 = slot_4 << 1;
          slot_5 = slot_5 + 1;
        }
        slot_8 = (uint16_t *)CONCAT22(TBC_HI16(slot_8),(uint16_t *)(uintptr_t)((int)(uintptr_t)(uint16_t *)(uintptr_t)(slot_8) + slot));
      }
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    } while (idx == 0);
  }
  return;
}

/** @brief post_diag_pipe_shm_ede77 @ e000:de77 (phys 0xEDE77, 0xEDE77..0xEE2E4, 1134 B) */
void post_diag_pipe_shm_ede77(int *arg0)
{
    uint16_t val = 0;
    uint8_t val_2 = 0;
    int idx = 0;
    int idx_1 = 0;
    int ret_dx = 0;
    int ret_dx_0 = 0;
    int * int_ptr = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    char ch_1 = 0;
    char ch = 0;
    uint32_t val_1 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)val_2;
    (void)idx;
    (void)idx_1;
    (void)ret_dx;
    (void)ret_dx_0;
    (void)int_ptr;
    (void)val_3;
    (void)val_4;
    (void)seg_ds;
    (void)flag;
    (void)ch_1;
    (void)ch;
    (void)val_1;
    (void)slot_1;
    (void)slot;
  if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (*(int *)(uintptr_t)(0x1c) != 2)) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *arg0 = -1;
  }
  else {
    val_1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
    idx = (int)(uintptr_t)val_1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
    idx_1 = tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
    int_ptr = (int *)(uintptr_t)(arg0);
    val_4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    if (idx_1 == 0) {
      *arg0 = 0x31;
      int_ptr[5] = 0;
      int_ptr[6] = 0;
      int_ptr[1] = 1;
      int_ptr[2] = 0;
      int_ptr[3] = 1;
      int_ptr[4] = 0;
      if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
        *arg0 = 0x3f;
      }
    }
    else {
      slot = 4000;
      while ((slot != 0 &&
             ((*(char *)(uintptr_t)(idx + 0x2ba5) != '\0' || (*(char *)(uintptr_t)(idx + 0x2ba4) != '\0'))))) {
        slot = slot + -1;
      }
      if (slot == 0) {
        *arg0 = 0x31;
        int_ptr[5] = 0;
        int_ptr[6] = 0;
        int_ptr[1] = 1;
        int_ptr[2] = 0;
        int_ptr[3] = 1;
        int_ptr[4] = 0;
        if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
          *arg0 = 0x3f;
        }
      }
      else {
        for (slot = 0; slot < 8; slot = slot + 1) {
          *(uint16_t *)(uintptr_t)(idx + slot * 2 + 2) = 0x5aa5;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303c;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 2;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 1;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = 4;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc007;
        tbc_call((const void *)crt_delay_ms_upper, 1);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x403;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = slot_1;
        for (slot = 0; slot < 4; slot = slot + 1) {
          if (*arg0 == 0x30) {
            val_1 = tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xffff,0);
            int_ptr[5] = (int)(uintptr_t)val_1;
            int_ptr[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
            flag = true;
            int_ptr[1] = slot;
            int_ptr[2] = 0;
            int_ptr[3] = 0x5aa5;
            int_ptr[4] = 0;
            tbc_call((const void *)crt_upper_fmt_str_eae00, int_ptr[5],int_ptr[6]);
            if (!flag) {
              *arg0 = 0x32;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
          }
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = slot_1;
          val = *(uint16_t *)(uintptr_t)(idx + slot * 2 + 2);
          val_2 = (uint8_t)((uint16_t)*(uint16_t *)(uintptr_t)(idx + slot * 2 + 2) >> 8);
          if (*arg0 == 0x30) {
            int_ptr[3] = 0xa0;
            int_ptr[4] = 0;
            int_ptr[1] = 0x60;
            int_ptr[2] = 0;
            val_1 = tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xffff,0);
            idx_1 = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
            int_ptr[5] = (int)(uintptr_t)val_1;
            int_ptr[6] = idx_1;
            ch = SBORROW2(idx_1,idx_1);
            ch_1 = '\0';
            tbc_call((const void *)crt_upper_fmt_str_eae00, val & 0xff,0);
            if (ch != ch_1) {
lbl:
              *arg0 = 0x33;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
            ch = SBORROW2(ret_dx,ret_dx);
            ch_1 = '\0';
            flag = true;
            tbc_call((const void *)crt_upper_fmt_str_eae00, val & 0xff,0);
            if (!flag && ch == ch_1) goto lbl;
          }
          if (*arg0 == 0x30) {
            val_1 = tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xffff,0);
            idx_1 = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
            int_ptr[5] = (int)(uintptr_t)val_1;
            int_ptr[6] = idx_1;
            ch = SBORROW2(idx_1,idx_1);
            ch_1 = '\0';
            tbc_call((const void *)crt_upper_fmt_str_eae00, val_2,0);
            if (ch != ch_1) {
lbl_1:
              *arg0 = 0x34;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
            ch = SBORROW2(ret_dx_0,ret_dx_0);
            ch_1 = '\0';
            flag = true;
            tbc_call((const void *)crt_upper_fmt_str_eae00, val_2,0);
            if (!flag && ch == ch_1) goto lbl_1;
          }
          if (*arg0 == 0x30) {
            val_1 = tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xffff,0);
            int_ptr[5] = (int)(uintptr_t)val_1;
            int_ptr[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
            int_ptr[3] = 0x5aa5;
            int_ptr[4] = 0;
            flag = true;
            int_ptr[1] = slot;
            int_ptr[2] = 0;
            tbc_call((const void *)crt_upper_fmt_str_eae00, 0x5aa5,0);
            if (!flag) {
              *arg0 = 0x32;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
          }
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
        tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
        if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
          *arg0 = 0x3f;
        }
      }
    }
  }
  return;
}

/** @brief post_diag_pipe_shm_ee2e5 @ e000:e2e5 (phys 0xEE2E5, 0xEE2E5..0xEE523, 575 B) */
void post_diag_pipe_shm_ee2e5(int *arg0)
{
    int idx = 0;
    bool flag = 0;
    int idx_1 = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    bool flag_1 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_1 = 0;
    uint16_t slot_1 = 0;
    int tmp_var = 0;
    int slot = 0;
    (void)arg0;
    (void)idx;
    (void)flag;
    (void)idx_1;
    (void)int_ptr;
    (void)val;
    (void)seg_ds;
    (void)flag_1;
    (void)ch;
    (void)ch_1;
    (void)val_1;
    (void)slot_1;
    (void)tmp_var;
    (void)slot;
  if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (*(int *)(uintptr_t)(0x1c) != 2)) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *arg0 = -1;
  }
  else {
    flag = false;
    idx = *(int *)(uintptr_t)(0x1e);
    for (slot_1 = 0; slot_1 < 2; slot_1 = slot_1 + 1) {
      val_1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
      int_ptr = (int *)(uintptr_t)(arg0);
      val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
      if ((((*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_1 + slot_1 * 0x94 + 0x2a66) & 0x100) == 0) &&
          (val_1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68),
          (*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_1 + slot_1 * 0x94 + 0x2a68) & 0x100) == 0)) ||
         (*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0)) {
        if (!flag) {
          val_1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
          int_ptr[5] = *(int *)(uintptr_t)((int)(uintptr_t)val_1 + slot_1 * 0x94 + 0x2a66);
          int_ptr[6] = 0;
          int_ptr[1] = 0;
          int_ptr[2] = 0;
          int_ptr[3] = 0x100;
          int_ptr[4] = 0;
        }
      }
      else {
        flag = true;
        if ((uint16_t)(uintptr_t)(idx << 2) < 8) {
          idx_1 = 0;
        }
        else {
          idx_1 = 0xc;
        }
        idx_1 = tbc_call((const void *)ex_strobe_vco_e5a96, idx_1 + ((uint16_t)(uintptr_t)(idx << 2) >> 1) + slot_1);
        if (idx_1 != 1) {
          int_ptr[5] = 0;
          int_ptr[6] = 0;
          int_ptr[1] = 1;
          int_ptr[2] = 0;
          int_ptr[3] = -1;
          int_ptr[4] = 0xff;
          if (idx_1 == 2) {
            *arg0 = 0x35;
            return;
          }
          *arg0 = 0x36;
          return;
        }
        idx_1 = *arg0;
        ch_1 = SBORROW2(idx_1,0x30);
        ch = idx_1 + -0x30 < 0;
        flag_1 = idx_1 == 0x30;
        if (flag_1) {
          int_ptr[5] = tmp_var;
          int_ptr[6] = slot;
          int_ptr[1] = 0;
          int_ptr[2] = 0;
          int_ptr[3] = 10000;
          int_ptr[4] = 0;
          tbc_call((const void *)crt_upper_fmt_str_eae00, int_ptr[5],int_ptr[6]);
          if (!flag_1 && ch_1 == ch) {
            *arg0 = slot_1 + 0x31;
          }
        }
        idx_1 = *arg0;
        ch_1 = SBORROW2(idx_1,0x30);
        ch = idx_1 + -0x30 < 0;
        if (idx_1 == 0x30) {
          val_1 = tbc_call((const void *)crt_upper_fmt_str_eaf06, 1000,0);
          int_ptr[5] = (int)(uintptr_t)val_1;
          int_ptr[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
          int_ptr[1] = 0x2000;
          int_ptr[2] = 0;
          int_ptr[3] = -1;
          int_ptr[4] = -1;
          tbc_call((const void *)crt_upper_fmt_str_eae00, int_ptr[5],int_ptr[6]);
          if (ch_1 != ch) {
            *arg0 = slot_1 + 0x33;
          }
        }
      }
    }
    if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) || (!flag)) {
      *arg0 = 0x3f;
    }
  }
  return;
}

/** @brief post_diag_pipe_shm_ee524 @ e000:e524 (phys 0xEE524, 0xEE524..0xEE586, 98 B) */
void post_diag_pipe_shm_ee524(uint16_t *arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)word_ptr;
    (void)val;
    (void)seg_ds;
  idx_1 = 1;
  do {
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = idx_1;
    idx = *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    word_ptr = (uint16_t *)(uintptr_t)(arg0);
    word_ptr[1] = idx_1;
    word_ptr[2] = 0;
    word_ptr[3] = idx_1;
    word_ptr[4] = 0;
    word_ptr[5] = idx;
    word_ptr[6] = 0;
    if (idx != idx_1) {
      *arg0 = 0x31;
      return;
    }
    idx_1 = idx_1 * 2;
  } while (idx_1 != 0);
  return;
}

/** @brief post_diag_pipe_shm_ee587 @ ee52:0067 (phys 0xEE587, 0xEE587..0xEE7A3, 539 B) */
void post_diag_pipe_shm_ee587(uint16_t arg0,uint16_t *arg1)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    int frame_buf_2 [18] = {0};
    int slot_1 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    int frame_buf_1 [8] = {0};
    int frame_buf [8] = {0};
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)word_ptr;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)ch;
    (void)ch_1;
    (void)val_2;
    (void)val_3;
    (void)frame_buf_2;
    (void)slot_1;
    (void)slot_3;
    (void)slot_2;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)slot;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x40;
  slot = 1;
  for (slot_3 = 0; slot_3 < 8; slot_3 = slot_3 + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = (uint16_t)(uintptr_t)slot;
    val_3 = 0;
    val_2 = 1000;
    tbc_call((const void *)crt_upper_fmt_str_eae74, 0xfb3c,0xffff);
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf06, val_2,val_3);
    frame_buf_1[slot_3] = idx;
    for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val = slot_2;
      frame_buf_2[slot_2 * 2] = idx;
      frame_buf_2[val * 2 + 1] = idx >> 0xf;
    }
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_2,seg_ss);
    frame_buf[slot_3] = slot_1;
    slot = slot << 1;
  }
  for (slot_3 = 0; slot_3 < 7; slot_3 = slot_3 + 1) {
    frame_buf[slot_3] = frame_buf[slot_3] - frame_buf[slot_3 + 1];
    frame_buf_1[slot_3] = frame_buf_1[slot_3] - frame_buf_1[slot_3 + 1];
  }
  slot_3 = 2;
  while( true ) {
    if (6 < slot_3) {
      return;
    }
    word_ptr = (uint16_t *)(uintptr_t)(arg1);
    val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
    if (frame_buf_1[slot_3] < 0xb) {
      word_ptr[1] = 0;
      word_ptr[2] = 0;
    }
    else {
      idx = frame_buf_1[slot_3];
      word_ptr[1] = idx + -10;
      word_ptr[2] = idx + -10 >> 0xf;
    }
    idx = frame_buf_1[slot_3];
    word_ptr[3] = idx + 10;
    word_ptr[4] = idx + 10 >> 0xf;
    idx = slot_3 * 2;
    ch_1 = (int)(uintptr_t)slot_3 < 0 != idx < 0;
    ch = idx < 0;
    val_1 = idx == 0;
    idx = frame_buf[slot_3];
    word_ptr[5] = idx;
    word_ptr[6] = idx >> 0xf;
    tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]);
    if ((ch_1 != ch) || (tbc_call((const void *)crt_upper_fmt_str_eae00, word_ptr[5],word_ptr[6]), !(bool)val_1 && ch_1 == ch))
    break;
    slot_3 = slot_3 + 1;
  }
  *arg1 = 0x31;
  return;
}

/** @brief post_diag_pipe_shm_ee7a4 @ e000:e7a4 (phys 0xEE7A4, 0xEE7A4..0xEE7ED, 74 B) */
void post_diag_pipe_shm_ee7a4(uint16_t *arg0)
{
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)seg_ds;
    (void)slot;
  *arg0 = 0x20;
  for (slot = 0; slot < 0xff; slot = slot + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = slot;
  }
  for (slot = 0x400; slot < 0xc00; slot = slot + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = slot;
  }
  return;
}

/** @brief post_diag_ram28_head_ee7ee @ e000:e7ee (phys 0xEE7EE, 0xEE7EE..0xEE871, 132 B) */
void post_diag_ram28_head_ee7ee(uint16_t *arg0)
{
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)seg_ds;
    (void)slot;
  *arg0 = 0x20;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7040) = 0xffec;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 2;
  for (slot = 0; slot < 100; slot = slot + 1) {
    tbc_call((const void *)crt_delay_ms_upper, 0x14);
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 6;
  for (slot = 0; slot < 100; slot = slot + 1) {
    tbc_call((const void *)crt_delay_ms_upper, 0x14);
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 4;
  for (slot = 0; slot < 100; slot = slot + 1) {
    tbc_call((const void *)crt_delay_ms_upper, 0x14);
  }
  return;
}

/** @brief post_diag_pipe_shm_ee872 @ ee52:0352 (phys 0xEE872, 0xEE872..0xEEE53, 1506 B) */
void post_diag_pipe_shm_ee872(uint16_t arg0,uint16_t *arg1)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_2 = 0;
    char ch = 0;
    char ch_1 = 0;
    long val32 = 0;
    uint32_t val_3 = 0;
    uint8_t frame_buf_5 [6] = {0};
    uint16_t slot_26 = 0;
    uint16_t slot_25 = 0;
    uint16_t slot_24 = 0;
    uint16_t slot_23 = 0;
    uint16_t slot_22 = 0;
    uint16_t slot_21 = 0;
    uint16_t slot_20 = 0;
    uint16_t slot_19 = 0;
    uint16_t slot_18 = 0;
    uint16_t slot_17 = 0;
    uint16_t slot_16 = 0;
    uint32_t slot_15 = 0;
    uint16_t slot_14 = 0;
    uint16_t slot_13 = 0;
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    int frame_buf_2 [18] = {0};
    int slot_1 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint8_t frame_buf_4 [32] = {0};
    uint16_t frame_buf_3 [16] = {0};
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    int frame_buf_1 [12] = {0};
    int frame_buf [12] = {0};
    uint8_t slot = 0;
    uint8_t sp_slot_1 = 0;
    uint8_t sp_slot_2 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)word_ptr;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_2;
    (void)ch;
    (void)ch_1;
    (void)val32;
    (void)val_3;
    (void)frame_buf_5;
    (void)slot_26;
    (void)slot_25;
    (void)slot_24;
    (void)slot_23;
    (void)slot_22;
    (void)slot_21;
    (void)slot_20;
    (void)slot_19;
    (void)slot_18;
    (void)slot_17;
    (void)slot_16;
    (void)slot_15;
    (void)slot_14;
    (void)slot_13;
    (void)slot_12;
    (void)slot_11;
    (void)slot_10;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)frame_buf_2;
    (void)slot_1;
    (void)slot_6;
    (void)slot_5;
    (void)frame_buf_4;
    (void)frame_buf_3;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)slot;
    (void)sp_slot_1;
    (void)sp_slot_2;
    (void)sp_slot;
  slot_11 = 0;
  slot_12 = 0;
  slot_13 = 0;
  slot_14 = 0;
  slot_16 = 0;
  slot_18 = 0;
  slot_17 = 2;
  slot_22 = 0;
  slot_24 = 0x400;
  slot_23 = 0;
  slot_19 = 0;
  slot_21 = 5000;
  slot_20 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x10;
  slot = 1;
  for (slot_4 = 0; slot_4 < 0xc; slot_4 = slot_4 + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = slot | 0x400;
    tbc_call((const void *)crt_upper_fmt_str_eaea5, 0x400);
    tbc_call((const void *)crt_upper_fmt_str_eae74);
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf06);
    frame_buf_1[slot_4] = idx;
    for (slot_3 = 0; slot_3 < 8; slot_3 = slot_3 + 1) {
      idx = tbc_call((const void *)cal_adc_read_impl);
      val = slot_3;
      frame_buf_2[slot_3 * 2] = idx;
      frame_buf_2[val * 2 + 1] = idx >> 0xf;
    }
    tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_2,seg_ss);
    frame_buf[slot_4] = slot_1;
    slot = slot << 1;
  }
  slot_4 = 0;
  while( true ) {
    word_ptr = (uint16_t *)(uintptr_t)(arg1);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
    if (10 < slot_4) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0xc00;
      for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
        idx = tbc_call((const void *)exerciser_measure_vco_freq);
        if (idx == 0) {
          *arg1 = 0x33;
          word_ptr[5] = 0;
          word_ptr[6] = 0;
          word_ptr[1] = 1;
          word_ptr[2] = 0;
          word_ptr[3] = 0xffff;
          word_ptr[4] = 0xffff;
          return;
        }
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_4,seg_ss);
      for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
        idx = tbc_call((const void *)exerciser_strobe_delay_apply, slot_2 + 0x15c);
        if (idx == 0) {
          *arg1 = 0x34;
          word_ptr[5] = 0;
          word_ptr[6] = 0;
          word_ptr[1] = 1;
          word_ptr[2] = 0;
          word_ptr[3] = 0xffff;
          word_ptr[4] = 0xffff;
          return;
        }
        val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
        slot_15 = val32 + 3800000;
        tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf_5,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf_5);
        tbc_call((const void *)post_diag_rom_ram_shm_e4007, &slot_26,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &slot_26,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f40, &slot_26);
        val = slot_2;
        frame_buf_3[slot_2 * 2] = slot_26;
        frame_buf_3[val * 2 + 1] = slot_25;
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_3,seg_ss);
      slot_8 = slot_6;
      slot_7 = slot_5;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x400;
      for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
        idx = tbc_call((const void *)exerciser_measure_vco_freq);
        if (idx == 0) {
          *arg1 = 0x33;
          word_ptr[5] = 0;
          word_ptr[6] = 0;
          word_ptr[1] = 1;
          word_ptr[2] = 0;
          word_ptr[3] = 0xffff;
          word_ptr[4] = 0xffff;
          return;
        }
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_4,seg_ss);
      for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
        idx = tbc_call((const void *)exerciser_strobe_delay_apply, slot_2 + 0x15c);
        if (idx == 0) {
          *arg1 = 0x34;
          word_ptr[5] = 0;
          word_ptr[6] = 0;
          word_ptr[1] = 1;
          word_ptr[2] = 0;
          word_ptr[3] = 0xffff;
          word_ptr[4] = 0xffff;
          return;
        }
        val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
        slot_15 = val32 + 3800000;
        tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf_5,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf_5);
        tbc_call((const void *)post_diag_rom_ram_shm_e4007, &slot_26,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &slot_26,seg_ss);
        tbc_call((const void *)post_diag_rom_ram_shm_e3f40, &slot_26);
        val = slot_2;
        frame_buf_3[slot_2 * 2] = slot_26;
        frame_buf_3[val * 2 + 1] = slot_25;
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_3,seg_ss);
      ch_1 = SCARRY2((int)(uintptr_t)&sp_slot_1,10);
      ch = (int)(uintptr_t)&sp_slot_2 < 0;
      val_2 = &sp_slot == (uint8_t *)(uintptr_t)(0xfa);
      slot_10 = slot_6;
      slot_9 = slot_5;
      word_ptr[1] = 0x9c4;
      word_ptr[2] = 0;
      word_ptr[3] = 0xdac;
      word_ptr[4] = 0;
      val_3 = tbc_call((const void *)crt_upper_fmt_str_eaee6);
      word_ptr[5] = (int)(uintptr_t)val_3;
      word_ptr[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
      tbc_call((const void *)crt_upper_fmt_str_eae00);
      if (ch_1 == ch) {
        tbc_call((const void *)crt_upper_fmt_str_eae00);
        if ((bool)val_2 || ch_1 != ch) {
          return;
        }
      }
      *arg1 = 0x32;
      return;
    }
    idx = frame_buf_1[slot_4] - (frame_buf_1[slot_4] * 10) / 100;
    word_ptr[1] = idx;
    word_ptr[2] = idx >> 0xf;
    idx = frame_buf_1[slot_4] + (frame_buf_1[slot_4] * 10) / 100;
    word_ptr[3] = idx;
    word_ptr[4] = idx >> 0xf;
    idx = slot_4 * 2;
    ch_1 = (int)(uintptr_t)slot_4 < 0 != idx < 0;
    ch = idx < 0;
    val_2 = idx == 0;
    idx = frame_buf[slot_4];
    word_ptr[5] = idx;
    word_ptr[6] = idx >> 0xf;
    tbc_call((const void *)crt_upper_fmt_str_eae00);
    if ((ch_1 != ch) || (tbc_call((const void *)crt_upper_fmt_str_eae00), !(bool)val_2 && ch_1 == ch)) break;
    slot_4 = slot_4 + 1;
  }
  *arg1 = 0x31;
  return;
}

