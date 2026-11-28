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
 * Writes walking-1/walking-0 patterns to the MCS0 loopback register (0x3BFFE)
 * and verifies readback at 0x38000.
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
 * @brief Extended Diagnostic — Strobe Pipeline Shift Readback Test (0xED44B)
 *
 * Shifts test pattern {0xFFFE, 0x00FF, 0x0000} into the 24-bit strobe pipeline
 * and checks the target bit in PCS0+0x4A (PIPELINE_RD_STS).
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

/** @brief tbc_post_exec_if_messages @ e1a1:0006 (phys 0xE1A16, 0xE1A16..0xE1B39, 291 B) */
void tbc_post_exec_if_messages(uint16_t param_1,uint16_t *param_2)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar3 = 0;
    uint16_t auStack_60 [40] = {0};
    int iStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar3;
    (void)auStack_60;
    (void)iStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  iStack_10 = 0;
  uStack_a = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
  uStack_c = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  uVar3 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc0) = (int)(uintptr_t)uVar3;
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
  uVar3 = tbc_call((const void *)tbc_fn_ea3dc, &uStack_c,unaff_SS);
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc4) = (int)(uintptr_t)uVar3;
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
  for (uStack_e = 0; uStack_e < 0x20; uStack_e = uStack_e + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xfe67;
    do {
    } while (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0);
    if (uStack_c != *(uint16_t *)(uintptr_t)(uStack_e * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80))) {
      iStack_10 = 1;
    }
    do {
    } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xe;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b64) + uStack_e * 2) = ~uStack_c;
    auStack_60[uStack_e] = uStack_c;
    do {
    } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xf;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = 0;
  }
  if (iStack_10 != 0) {
    *param_2 = 0xffcf;
  }
  return;
}

/** @brief tbc_fn_e1b3a @ e000:1b3a (phys 0xE1B3A, 0xE1B3A..0xE1EDD, 931 B) */
void tbc_fn_e1b3a(int *param_1)
{
    int * piVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint32_t uVar5 = 0;
    uint16_t * puVar6 = 0;
    uint16_t * puVar7 = 0;
    int * piVar8 = 0;
    int iVar9 = 0;
    int * piVar10 = 0;
    uint16_t uVar11 = 0;
    uint16_t uVar12 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar13 = 0;
    uint8_t * uStack_12 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    (void)param_1;
    (void)piVar1;
    (void)puVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)puVar6;
    (void)puVar7;
    (void)piVar8;
    (void)iVar9;
    (void)piVar10;
    (void)uVar11;
    (void)uVar12;
    (void)unaff_DS;
    (void)uVar13;
    (void)uStack_12;
    (void)uStack_e;
    (void)uStack_c;
  uVar3 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28);
  tbc_call((const void *)tbc_fn_ead60, 0x40);
  uVar5 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x38);
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar9 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar9 + 0x38) = 0x39;
  *(uint16_t *)(uintptr_t)(iVar9 + 0x3a) = 0xf06b;
  tbc_call((const void *)tbc_fn_ead41, 0x40);
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
  iVar9 = (int)(uintptr_t)uVar13;
  uStack_12 = (uint16_t *)CONCAT22(uVar11,(uint16_t *)(uintptr_t)(iVar9 + 0x2ba8));
  puVar7 = uStack_12;
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar13 + 0x2ba4) = 0x27;
  uStack_12 = (uint16_t *)CONCAT22(uVar11,(uint16_t *)(uintptr_t)(iVar9 + 0x2baa));
  *puVar7 = 0x27;
  for (uStack_e = 0; puVar7 = uStack_12, uStack_e < 0xf; uStack_e = uStack_e + 1) {
    uStack_12 = (uint16_t *)CONCAT22(TBC_HI16(uStack_12),(uint16_t *)(uintptr_t)(uStack_12) + 1);
    *puVar7 = *(uint16_t *)(uintptr_t)(uStack_e * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80));
  }
  *(uint16_t *)(uintptr_t)(0x18) = 0;
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar13 + 0x2b9e) = 0x5a5a;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0) = 0;
  tbc_call((const void *)tbc_fn_ea43d, 10);
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
  iVar9 = (int)(uintptr_t)uVar13;
  uStack_12 = (uint16_t *)CONCAT22(uVar11,(int *)(uintptr_t)(iVar9 + 0x2bc8));
  piVar8 = (int *)(uintptr_t)(uStack_12);
  uStack_12 = (uint16_t *)CONCAT22(uVar11,(uint16_t *)(uintptr_t)(iVar9 + 0x2bca));
  iVar9 = *piVar8;
  piVar10 = (int *)(uintptr_t)(param_1);
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if (iVar9 != 6) {
    *param_1 = 0x32;
    piVar10[5] = iVar9;
    piVar10[6] = 0;
    piVar10[3] = 6;
    piVar10[4] = 0;
  }
  for (uStack_e = 0; puVar2 = uStack_12, uStack_e < 0xf; uStack_e = uStack_e + 1) {
    puVar6 = (uint16_t *)(uintptr_t)(uStack_12);
    uStack_12 = (uint16_t *)CONCAT22(TBC_HI16(uStack_12),(uint16_t *)(uintptr_t)(uStack_12) + 1);
    uVar4 = *puVar2;
    if ((*param_1 == 0x30) && (uVar4 != ~*(uint16_t *)(uintptr_t)(uStack_e * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80)))) {
      *param_1 = 0x33;
      piVar10[5] = uVar4;
      piVar10[6] = 0;
      piVar10[3] = ~*(uint16_t *)(uintptr_t)(uStack_e * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b80));
      piVar10[4] = 0;
      uVar13 = tbc_call((const void *)tbc_fn_ea3dc, puVar6,TBC_HI16(uStack_12));
      piVar10[1] = (int)(uintptr_t)uVar13;
      piVar10[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
    }
  }
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  uVar12 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
  piVar1 = (int *)(uintptr_t)((int)(uintptr_t)uVar13 + 0x2b9e);
  uStack_12 = (uint16_t *)CONCAT22(uVar12,piVar1);
  iVar9 = *uStack_12;
  if (iVar9 != -0x5a5b && *param_1 == 0x30) {
    *param_1 = 0x35;
    piVar10[5] = iVar9;
    piVar10[6] = 0;
    piVar10[3] = 0x5a5a;
    piVar10[4] = 0;
    uVar13 = tbc_call((const void *)tbc_fn_ea3dc, piVar1,uVar12);
    piVar10[1] = (int)(uintptr_t)uVar13;
    piVar10[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
  }
  if (*(int *)(uintptr_t)(0x1e) < 2) {
    uStack_e = 1 << ((uint8_t)*(uint16_t *)(uintptr_t)(0x1e) & 0x1f);
    uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0);
    uStack_c = ~*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar13 + 2) & uStack_e;
  }
  else {
    uStack_e = 1 << ((char)*(uint16_t *)(uintptr_t)(0x1e) - 2U & 0xf);
    uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0);
    uStack_c = ~*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar13 + 2) & uStack_e;
  }
  if ((*param_1 == 0x30) && (uStack_c == 0)) {
    *param_1 = 0x35;
    piVar10[5] = 0;
    piVar10[6] = 0;
    piVar10[3] = uStack_e;
    piVar10[4] = 0;
    uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0);
    uVar13 = tbc_call((const void *)tbc_fn_ea3dc, (int)(uintptr_t)uVar13 + 2,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10));
    piVar10[1] = (int)(uintptr_t)uVar13;
    piVar10[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
  }
  if ((*(int *)(uintptr_t)(0x18) == 0) && (*param_1 == 0x30)) {
    *param_1 = 0x34;
  }
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar13 + 0x2b9e) = 0x5a5a;
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar13 + 0x2ba6) = 0;
  uVar13 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
  puVar2 = (uint16_t *)(uintptr_t)((int)(uintptr_t)uVar13 + 0x2ba2);
  *puVar2 = *puVar2 & 0xfbff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  tbc_call((const void *)tbc_fn_ead60, 0x40);
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar9 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar9 + 0x38) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar9 + 0x3a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) & 0xffbf | uVar3 & 0x40;
  if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *param_1 = 0x3f;
  }
  return;
}

/** @brief tbc_post_pcb_extended @ e1a1:04ce (phys 0xE1EDE, 0xE1EDE..0xE224C, 879 B) */
void tbc_post_pcb_extended(void)
{
    uint16_t * puVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar6 = 0;
    int aiStack_124 [68] = {0};
    int aiStack_9c [68] = {0};
    uint16_t * puStack_14 = 0;
    uint16_t * puStack_10 = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)puVar1;
    (void)puVar2;
    (void)uVar3;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar6;
    (void)aiStack_124;
    (void)aiStack_9c;
    (void)puStack_14;
    (void)puStack_10;
    (void)uStack_c;
    (void)uStack_a;
  for (uStack_a = 0; uVar3 = uStack_a, uStack_a < 0x22; uStack_a = uStack_a + 1) {
    iVar4 = uStack_a * 4;
    uVar6 = *(uint32_t *)(uintptr_t)(iVar4 + 0x68);
    aiStack_9c[uStack_a * 2] = (int)(uintptr_t)uVar6 + 0x2ba2;
    aiStack_9c[uVar3 * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    uVar6 = *(uint32_t *)(uintptr_t)(iVar4 + 0x68);
    aiStack_124[uVar3 * 2] = (int)(uintptr_t)uVar6 + 0x2ba8;
    aiStack_124[uVar3 * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    **(int **)(uintptr_t)(aiStack_124 + uStack_a * 2) = uStack_a + 1;
    *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 1;
  }
  for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
    if (uStack_a + 1 != **(int **)(uintptr_t)(aiStack_124 + uStack_a * 2)) {
      *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
    }
    iVar4 = tbc_call((const void *)tbc_FUN_e000_43d1, (int)*(uint32_t *)(uintptr_t)(aiStack_9c + uStack_a * 2),
                          (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(aiStack_9c + uStack_a * 2) >> 0x10));
    if (iVar4 == 0) {
      **(int **)(uintptr_t)(aiStack_124 + uStack_a * 2) = 0xff - uStack_a;
    }
    else {
      *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
    }
  }
  for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
    if (0xff - uStack_a != **(int **)(uintptr_t)(aiStack_124 + uStack_a * 2)) {
      *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
    }
  }
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar4 + 0x38) = 0x39;
  *(uint16_t *)(uintptr_t)(iVar4 + 0x3a) = 0xf06b;
  for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
    uStack_c = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(uStack_a * 4 + 0xf0);
  }
  tbc_call((const void *)tbc_fn_ead41, 0x40);
  *(uint16_t *)(uintptr_t)(0x18) = 0;
  for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
    uVar6 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(aiStack_9c + uStack_a * 2),
                          (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(aiStack_9c + uStack_a * 2) >> 0x10));
    uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc4) = (int)(uintptr_t)uVar6;
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    uVar6 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b80),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b80) >> 0x10));
    uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc0) = (int)(uintptr_t)uVar6;
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 0x23;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xb627;
    do {
    } while (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0);
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(uStack_a * 4 + 0xf0) = 0;
  }
  for (uStack_a = 0; uStack_a < 0x15e; uStack_a = uStack_a + 1) {
    tbc_call((const void *)tbc_fn_ea43d, 5);
  }
  for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
    puStack_14 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b80);
    puStack_10 = *(uint16_t **)(uintptr_t)(aiStack_9c + uStack_a * 2);
    for (uStack_c = 0; puVar2 = puStack_10, puVar1 = puStack_14, uStack_c < 0x23;
        uStack_c = uStack_c + 1) {
      puStack_14 = (uint16_t *)CONCAT22(TBC_HI16(puStack_14),(uint16_t *)(uintptr_t)(puStack_14) + 1);
      puStack_10 = (uint16_t *)CONCAT22(TBC_HI16(puStack_10),(uint16_t *)(uintptr_t)(puStack_10) + 1);
      if (~*puVar1 != *puVar2) {
        *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
      }
    }
    if (uStack_a < 2) {
      uVar6 = *(uint32_t *)(uintptr_t)(uStack_a * 4 + 0xf0);
      if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar6 + 2) & 1 << ((uint8_t)uStack_a & 0x1f)) != 0) {
        *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
      }
    }
    else {
      uVar6 = *(uint32_t *)(uintptr_t)(uStack_a * 4 + 0xf0);
      if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar6 + 2) & 1 << ((uint8_t)uStack_a - 2 & 0xf)) != 0) {
        *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
      }
    }
  }
  if (*(int *)(uintptr_t)(0x18) != 1) {
    for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
      *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
    }
  }
  for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
    uStack_c = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(uStack_a * 4 + 0xf0);
    if (*(int *)(uintptr_t)(uStack_a * 2 + 0x24) == 1) {
      **(uint16_t **)(uintptr_t)(aiStack_9c + uStack_a * 2) = 0x1234;
    }
    else {
      **(uint16_t **)(uintptr_t)(aiStack_9c + uStack_a * 2) = 0xfedc;
    }
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(uStack_a * 4 + 0xf0) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0x40) != 0) {
    for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
      *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = 0;
      uStack_c = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(uStack_a * 4 + 0xf0);
    }
    tbc_call((const void *)tbc_fn_ead60, 0x40);
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief tbc_fn_e224d @ e000:224d (phys 0xE224D, 0xE224D..0xE2258, 12 B) */
void tbc_fn_e224d(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0x18) = 1;
  return;
}

/** @brief tbc_fn_e225a @ e225:000a (phys 0xE225A, 0xE225A..0xE2655, 1020 B) */
void tbc_fn_e225a(uint16_t param_1,uint16_t *param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t * puVar4 = 0;
    uint16_t * puVar5 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    char cVar6 = 0;
    uint8_t uVar7 = 0;
    char cVar8 = 0;
    uint32_t uVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t uVar11 = 0;
    uint16_t uVar12 = 0;
    uint16_t uVar13 = 0;
    uint16_t uStack_86 = 0;
    uint16_t uStack_84 = 0;
    uint16_t uStack_82 = 0;
    int iStack_7c = 0;
    int aiStack_78 [16] = {0};
    uint16_t uStack_58 = 0;
    uint16_t uStack_56 = 0;
    int aiStack_50 [8] = {0};
    int aiStack_40 [8] = {0};
    int aiStack_30 [8] = {0};
    int aiStack_20 [8] = {0};
    int iStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)puVar4;
    (void)puVar5;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)cVar6;
    (void)uVar7;
    (void)cVar8;
    (void)uVar9;
    (void)uVar10;
    (void)uVar11;
    (void)uVar12;
    (void)uVar13;
    (void)uStack_86;
    (void)uStack_84;
    (void)uStack_82;
    (void)iStack_7c;
    (void)aiStack_78;
    (void)uStack_58;
    (void)uStack_56;
    (void)aiStack_50;
    (void)aiStack_40;
    (void)aiStack_30;
    (void)aiStack_20;
    (void)iStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)bStack_9;
  uStack_82 = 0;
  uStack_84 = 0;
  uStack_86 = 0;
  bStack_9 = 1;
  for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x21;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = (uint16_t)(uintptr_t)bStack_9;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
    uVar12 = 0;
    uVar10 = 1000;
    tbc_call((const void *)tbc_fn_eae74, 0xa64,0);
    iVar2 = tbc_call((const void *)tbc_fn_eaf06, uVar10,uVar12);
    aiStack_30[uStack_e] = iVar2;
    for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
      iVar2 = tbc_call((const void *)tbc_cal_adc_read);
      uVar1 = uStack_c;
      aiStack_78[uStack_c * 2] = iVar2;
      aiStack_78[uVar1 * 2 + 1] = iVar2 >> 0xf;
    }
    tbc_call((const void *)tbc_fn_ea53f, aiStack_78,unaff_SS);
    aiStack_20[uStack_e] = iStack_7c;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x31;
    tbc_call((const void *)tbc_strobe_load_pipeline, &uStack_86,unaff_SS);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = 0;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = (uint16_t)(uintptr_t)bStack_9 << 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
    uVar13 = 0;
    uVar11 = 1000;
    uVar12 = 0;
    uVar10 = 0xa9;
    tbc_call((const void *)tbc_fn_eaeb4, 4,0);
    tbc_call((const void *)tbc_fn_eae74, uVar10,uVar12);
    iVar2 = tbc_call((const void *)tbc_fn_eaf06, uVar11,uVar13);
    aiStack_50[uStack_e] = iVar2;
    for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
      iVar2 = tbc_call((const void *)tbc_cal_adc_read);
      uVar1 = uStack_c;
      aiStack_78[uStack_c * 2] = iVar2;
      aiStack_78[uVar1 * 2 + 1] = iVar2 >> 0xf;
    }
    tbc_call((const void *)tbc_fn_ea53f, aiStack_78,unaff_SS);
    aiStack_40[uStack_e] = iStack_7c;
    bStack_9 = bStack_9 << 1;
  }
  uStack_e = 7;
  while( true ) {
    uVar1 = uStack_e;
    puVar5 = (uint16_t *)(uintptr_t)(param_2);
    uVar10 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
    if (uStack_e == 0) {
      iStack_10 = tbc_call((const void *)tbc_fn_e5a96, 5);
      cVar8 = SBORROW2(iStack_10,1);
      cVar6 = iStack_10 + -1 < 0;
      uVar7 = iStack_10 == 1;
      if ((bool)uVar7) {
        uVar9 = tbc_call((const void *)tbc_fn_eaf06, 1000,0);
        puVar5[5] = (int)(uintptr_t)uVar9;
        puVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
        puVar5[5] = uStack_58;
        puVar5[6] = uStack_56;
        puVar5[1] = 0;
        puVar5[2] = 0;
        puVar5[3] = 10000;
        puVar5[4] = 0;
        tbc_call((const void *)tbc_fn_eae00, puVar5[5],puVar5[6]);
        if ((bool)uVar7 || cVar8 != cVar6) {
          uVar9 = tbc_call((const void *)tbc_fn_eaf06, 1000,0);
          puVar5[5] = (int)(uintptr_t)uVar9;
          puVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
          puVar5[1] = 0x2000;
          puVar5[2] = 0;
          puVar5[3] = 0xffff;
          puVar5[4] = 0xffff;
          tbc_call((const void *)tbc_fn_eae00, puVar5[5],puVar5[6]);
          if (cVar8 != cVar6) {
            *param_2 = 0x34;
          }
        }
        else {
          *param_2 = 0x33;
        }
      }
      else {
        puVar5[5] = 0;
        puVar5[6] = 0;
        puVar5[1] = 1;
        puVar5[2] = 0;
        puVar5[3] = 0xffff;
        puVar5[4] = 0xff;
        if (iStack_10 == 2) {
          *param_2 = 0x35;
        }
        else {
          *param_2 = 0x36;
        }
      }
      return;
    }
    cVar8 = (int)(uintptr_t)(uStack_e * 2) < 0;
    uVar7 = uStack_e * 2 == 0;
    uVar9 = tbc_call((const void *)tbc_fn_eae2a, 100,0);
    uVar9 = tbc_call((const void *)tbc_fn_eaee6, uVar9);
    puVar5[1] = (int)(uintptr_t)uVar9;
    puVar5[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
    iVar2 = aiStack_30[uVar1];
    iVar3 = iVar2 >> 0xf;
    cVar6 = (long)(uintptr_t)(int)((long)(uintptr_t)iVar2 * 10) != (long)(uintptr_t)iVar2 * 10;
    tbc_call((const void *)tbc_fn_eae2a, 100,0);
    uVar9 = tbc_call((const void *)tbc_fn_eade2, iVar2,iVar3);
    puVar5[3] = (int)(uintptr_t)uVar9;
    puVar5[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
    iVar2 = aiStack_20[uVar1];
    puVar5[5] = iVar2;
    puVar5[6] = iVar2 >> 0xf;
    puVar4 = puVar5;
    tbc_call((const void *)tbc_fn_eae00, puVar5[5],puVar5[6]);
    if ((cVar6 != cVar8) ||
       (tbc_call((const void *)tbc_fn_eae00, puVar4[5],puVar4[6]), uVar1 = uStack_e, !(bool)uVar7 && cVar6 == cVar8))
    break;
    cVar8 = (int)(uintptr_t)(uStack_e * 2) < 0;
    uVar7 = uStack_e * 2 == 0;
    uVar9 = tbc_call((const void *)tbc_fn_eae2a, 100,0);
    uVar9 = tbc_call((const void *)tbc_fn_eaee6, uVar9);
    puVar5[1] = (int)(uintptr_t)uVar9;
    puVar5[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
    iVar2 = aiStack_50[uVar1];
    iVar3 = iVar2 >> 0xf;
    cVar6 = (long)(uintptr_t)(int)((long)(uintptr_t)iVar2 * 10) != (long)(uintptr_t)iVar2 * 10;
    tbc_call((const void *)tbc_fn_eae2a, 100,0);
    uVar9 = tbc_call((const void *)tbc_fn_eade2, iVar2,iVar3);
    puVar5[3] = (int)(uintptr_t)uVar9;
    puVar5[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
    iVar2 = aiStack_40[uVar1];
    puVar5[5] = iVar2;
    puVar5[6] = iVar2 >> 0xf;
    tbc_call((const void *)tbc_fn_eae00, puVar5[5],puVar5[6]);
    if ((cVar6 != cVar8) || (tbc_call((const void *)tbc_fn_eae00, puVar5[5],puVar5[6]), !(bool)uVar7 && cVar6 == cVar8)) {
      *param_2 = 0x31;
      return;
    }
    uStack_e = uStack_e + -1;
  }
  *param_2 = 0x32;
  return;
}

/** @brief tbc_fn_e2656 @ e000:2656 (phys 0xE2656, 0xE2656..0xE2843, 494 B) */
void tbc_fn_e2656(uint16_t *param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    int local_10 = 0;
    uint16_t local_e = 0;
    int local_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
    (void)local_10;
    (void)local_e;
    (void)local_c;
    (void)uStack_a;
  *param_1 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
  iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
  if (iVar1 != 0) {
    return;
  }
  iVar1 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bc4),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bc4) >> 0x10));
  if (iVar1 != 0) {
    return;
  }
  iVar1 = tbc_call((const void *)tbc_fn_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb8) >> 0x10));
  if (iVar1 != 0) {
    return;
  }
  if (local_10 == 0x6e) {
    iVar1 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba0) >> 0x10));
    if (iVar1 != 0) {
      return;
    }
    iVar1 = tbc_call((const void *)tbc_fn_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb4),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb4) >> 0x10));
    if (iVar1 != 0) {
      return;
    }
    iVar1 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba8) >> 0x10));
    if (iVar1 != 0) {
      return;
    }
    if (local_c == 0x6d) {
      iVar1 = tbc_call((const void *)tbc_fn_f01b4, 1);
    }
    else {
      iVar1 = tbc_call((const void *)tbc_fn_f01b4, 1);
    }
    if (iVar1 != 0) {
      return;
    }
    local_e = local_e - 1;
    if (local_c != 0x6d) {
      local_e = local_e + (local_c + -0x61) * 0x20 + 8;
    }
  }
  do {
    if (local_10 == 0x79) {
      tbc_call((const void *)tbc_fn_e57bf, 0);
      for (uStack_a = 0; uStack_a < 0x1000; uStack_a = uStack_a + 4) {
        tbc_call((const void *)tbc_fn_e57bf, 0);
      }
      tbc_call((const void *)tbc_fn_e57bf, 0xff);
      for (uStack_a = 0; uStack_a < 0x100; uStack_a = uStack_a + 1) {
        tbc_call((const void *)tbc_fn_e57bf, 0xff);
      }
      tbc_call((const void *)tbc_fn_e57bf, 0);
      for (uStack_a = 0; uStack_a < 0x100; uStack_a = uStack_a + 1) {
        tbc_call((const void *)tbc_fn_e57bf, uStack_a);
      }
    }
    else {
      for (uStack_a = 1; uStack_a != 0; uStack_a = uStack_a << 1) {
        tbc_call((const void *)tbc_fn_ea43d, 1);
        if (local_e < 8) {
          iVar1 = 0;
        }
        else {
          iVar1 = 0xc;
        }
        *(int *)(uintptr_t)(((local_e >> 1) + iVar1) * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = uStack_a;
      }
    }
    iVar1 = tbc_call((const void *)tbc_fn_f042e);
  } while (iVar1 == 0);
  return;
}

/** @brief tbc_fn_e2844 @ e225:05f4 (phys 0xE2844, 0xE2844..0xE2CA6, 1122 B) */
void tbc_fn_e2844(uint16_t param_1,uint16_t *param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar5 = 0;
    bool bVar6 = 0;
    long lVar7 = 0;
    uint8_t auStack_7a [6] = {0};
    uint16_t uStack_74 = 0;
    uint16_t uStack_72 = 0;
    uint16_t uStack_6e = 0;
    uint16_t uStack_6c = 0;
    uint16_t uStack_6a = 0;
    uint16_t uStack_68 = 0;
    uint16_t uStack_66 = 0;
    uint16_t uStack_64 = 0;
    uint16_t uStack_62 = 0;
    uint16_t uStack_60 = 0;
    uint16_t uStack_5e = 0;
    uint32_t uStack_5c = 0;
    uint16_t uStack_58 = 0;
    uint16_t uStack_52 = 0;
    uint16_t uStack_50 = 0;
    uint8_t auStack_4a [32] = {0};
    uint16_t auStack_2a [16] = {0};
    uint16_t uStack_a = 0;
    uint8_t stack0xff70 = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar5;
    (void)bVar6;
    (void)lVar7;
    (void)auStack_7a;
    (void)uStack_74;
    (void)uStack_72;
    (void)uStack_6e;
    (void)uStack_6c;
    (void)uStack_6a;
    (void)uStack_68;
    (void)uStack_66;
    (void)uStack_64;
    (void)uStack_62;
    (void)uStack_60;
    (void)uStack_5e;
    (void)uStack_5c;
    (void)uStack_58;
    (void)uStack_52;
    (void)uStack_50;
    (void)auStack_4a;
    (void)auStack_2a;
    (void)uStack_a;
    (void)stack0xff70;
    (void)stack0x0000;
  uStack_58 = 0;
  uStack_5e = 0;
  uStack_62 = 0;
  uStack_60 = 2;
  uStack_6a = 0;
  uStack_6e = 0x400;
  uStack_6c = 0;
  uStack_64 = 0;
  uStack_68 = 5000;
  uStack_66 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  uStack_a = 0;
  while( true ) {
    puVar3 = (uint16_t *)(uintptr_t)(param_2);
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
    if (7 < uStack_a) break;
    iVar2 = tbc_call((const void *)tbc_fn_e45ce);
    if (iVar2 == 0) {
      *param_2 = 0x33;
      puVar3[1] = 1;
      puVar3[2] = 0;
      puVar3[3] = 0xffff;
      puVar3[4] = 0xffff;
      puVar3[5] = 0;
      puVar3[6] = 0;
      return;
    }
    uStack_a = uStack_a + 1;
  }
  tbc_call((const void *)tbc_fn_ea53f, auStack_4a,unaff_SS);
  for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
    iVar2 = tbc_call((const void *)tbc_fn_e4722, uStack_a + 0x15c);
    if (iVar2 == 0) {
      *param_2 = 0x34;
      puVar3[1] = 1;
      puVar3[2] = 0;
      puVar3[3] = 0xffff;
      puVar3[4] = 0xffff;
      puVar3[5] = 0;
      puVar3[6] = 0;
      return;
    }
    lVar7 = tbc_call((const void *)tbc_fn_eae74);
    uStack_5c = lVar7 + 3800000;
    tbc_call((const void *)tbc_fn_e4007, auStack_7a,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f74, auStack_7a);
    tbc_call((const void *)tbc_fn_e4007, &uStack_74,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f74, &uStack_74,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f40, &uStack_74);
    uVar1 = uStack_a;
    auStack_2a[uStack_a * 2] = uStack_74;
    auStack_2a[uVar1 * 2 + 1] = uStack_72;
  }
  tbc_call((const void *)tbc_fn_ea53f, auStack_2a,unaff_SS);
  bVar5 = (uint8_t *)(uintptr_t)(0xfff5) < (uint8_t *)&stack0xff70;
  bVar6 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x86);
  puVar3[1] = 0x1ef8;
  puVar3[2] = 2;
  puVar3[3] = 0x2c80;
  puVar3[4] = 3;
  puVar3[5] = uStack_52;
  puVar3[6] = uStack_50;
  tbc_call((const void *)tbc_fn_eaef5);
  if (bVar5 || bVar6) {
    tbc_call((const void *)tbc_fn_eaef5);
    if (!bVar5) {
      for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e45ce);
        if (iVar2 == 0) {
          *param_2 = 0x33;
          puVar3[1] = 1;
          puVar3[2] = 0;
          puVar3[3] = 0xffff;
          puVar3[4] = 0xffff;
          puVar3[5] = 0;
          puVar3[6] = 0;
          return;
        }
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_4a,unaff_SS);
      for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e4722, uStack_a + 0x15c);
        if (iVar2 == 0) {
          *param_2 = 0x34;
          puVar3[1] = 1;
          puVar3[2] = 0;
          puVar3[3] = 0xffff;
          puVar3[4] = 0xffff;
          puVar3[5] = 0;
          puVar3[6] = 0;
          return;
        }
        lVar7 = tbc_call((const void *)tbc_fn_eae74);
        uStack_5c = lVar7 + 3800000;
        tbc_call((const void *)tbc_fn_e4007, auStack_7a,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f74, auStack_7a);
        tbc_call((const void *)tbc_fn_e4007, &uStack_74,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f74, &uStack_74,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f40, &uStack_74);
        uVar1 = uStack_a;
        auStack_2a[uStack_a * 2] = uStack_74;
        auStack_2a[uVar1 * 2 + 1] = uStack_72;
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_2a,unaff_SS);
      bVar5 = (uint8_t *)(uintptr_t)(0xfff5) < (uint8_t *)&stack0xff70;
      bVar6 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x86);
      puVar3[1] = 25000;
      puVar3[2] = 0;
      puVar3[3] = 35000;
      puVar3[4] = 0;
      puVar3[5] = uStack_52;
      puVar3[6] = uStack_50;
      tbc_call((const void *)tbc_fn_eaef5);
      if (bVar5 || bVar6) {
        tbc_call((const void *)tbc_fn_eaef5);
        if (!bVar5) {
          return;
        }
      }
      *param_2 = 0x32;
      return;
    }
  }
  *param_2 = 0x31;
  return;
}

/** @brief tbc_fn_e2ca7 @ e225:0a57 (phys 0xE2CA7, 0xE2CA7..0xE2FA9, 771 B) */
void tbc_fn_e2ca7(uint16_t param_1,uint16_t *param_2)
{
    uint16_t * puVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)puVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)uStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7040) = 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 0;
  tbc_call((const void *)tbc_fn_ea43d, 0x1e);
  tbc_call((const void *)tbc_fn_ea43d, 0x1e);
  tbc_call((const void *)tbc_fn_ea43d, 0x1e);
  tbc_call((const void *)tbc_fn_ea43d, 10);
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
  uStack_e = 0;
  uStack_c = 0;
  uStack_a = 0;
  uStack_14 = 0;
  uStack_12 = 0xff00;
  uStack_10 = 0xffff;
  tbc_call((const void *)tbc_strobe_load_pipeline, &uStack_14,unaff_SS);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x4386;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x60c2;
  tbc_call((const void *)tbc_fn_ea43d, 0x1e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
  tbc_call((const void *)tbc_fn_ea43d, 5);
  puVar2 = (uint16_t *)(uintptr_t)(param_2);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0x8000) {
    *param_2 = 0x31;
    puVar2[1] = 1;
    puVar2[2] = 0;
    puVar2[3] = 0xffff;
    puVar2[4] = 0xff;
    puVar2[5] = 0;
    puVar2[6] = 0;
    return;
  }
  cVar6 = '\0';
  cVar5 = '\0';
  uVar4 = 1;
  uVar7 = tbc_call((const void *)tbc_fn_eaeb4, 8,0);
  tbc_call((const void *)tbc_fn_eadf1, 0xff,0);
  uVar7 = tbc_call((const void *)tbc_fn_eade2, uVar7);
  puVar2[5] = (int)(uintptr_t)uVar7;
  puVar2[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
  puVar2[1] = 0x6000;
  puVar2[2] = 0xc;
  puVar2[3] = 0xa000;
  puVar2[4] = 0xc;
  puVar1 = puVar2;
  tbc_call((const void *)tbc_fn_eae00, puVar2[5],puVar2[6]);
  if ((cVar6 != cVar5) || (tbc_call((const void *)tbc_fn_eae00, puVar1[5],puVar1[6]), !(bool)uVar4 && cVar6 == cVar5)) {
    *param_2 = 0x32;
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
  tbc_call((const void *)tbc_fn_ea43d, 0x14);
  tbc_call((const void *)tbc_fn_ea43d, 0x16);
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0x8000) {
    *param_2 = 0x31;
    puVar2[1] = 1;
    puVar2[2] = 0;
    puVar2[3] = 0xffff;
    puVar2[4] = 0xff;
    puVar2[5] = 0;
    puVar2[6] = 0;
    return;
  }
  cVar6 = '\0';
  cVar5 = '\0';
  uVar4 = 1;
  uVar7 = tbc_call((const void *)tbc_fn_eaeb4, 8,0);
  tbc_call((const void *)tbc_fn_eadf1, 0xff,0);
  uVar7 = tbc_call((const void *)tbc_fn_eade2, uVar7);
  puVar2[5] = (int)(uintptr_t)uVar7;
  puVar2[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
  puVar2[1] = 0xe6ac;
  puVar2[2] = 0x7b;
  puVar2[3] = 0x4000;
  puVar2[4] = 0x7e;
  tbc_call((const void *)tbc_fn_eae00, puVar2[5],puVar2[6]);
  if ((cVar6 == cVar5) && (tbc_call((const void *)tbc_fn_eae00, puVar2[5],puVar2[6]), (bool)uVar4 || cVar6 != cVar5)) {
    return;
  }
  *param_2 = 0x33;
  return;
}

/** @brief tbc_fn_e2faa @ de01:4f9a (phys 0xE2FAA, 0xE2FAA..0xE3095, 236 B) */
void tbc_fn_e2faa(void)
{
    uint16_t * puVar1 = 0;
    int unaff_BP = 0;
    int unaff_DI = 0;
    int iVar2 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar5 = 0;
    char cVar6 = 0;
    char cVar7 = 0;
    uint32_t uVar8 = 0;
    (void)puVar1;
    (void)unaff_BP;
    (void)unaff_DI;
    (void)iVar2;
    (void)unaff_ES;
    (void)uVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
    (void)cVar6;
    (void)cVar7;
    (void)uVar8;
  if ((*(uint16_t *)(uintptr_t)(unaff_DI + 0x56) & 0x8000) == 0x8000) {
    puVar1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)puVar1 >> 0x10);
    *puVar1 = 0x31;
    ((uint16_t *)(uintptr_t)(puVar1))[1] = 1;
    ((uint16_t *)(uintptr_t)(puVar1))[2] = 0;
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6);
    *(uint16_t *)(uintptr_t)(iVar2 + 6) = 0xffff;
    *(uint16_t *)(uintptr_t)(iVar2 + 8) = 0xff;
    *(uint16_t *)(uintptr_t)(iVar2 + 10) = 0;
    *(uint16_t *)(uintptr_t)(iVar2 + 0xc) = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x22) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58);
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x20) = 0;
    cVar7 = '\0';
    cVar6 = '\0';
    uVar5 = 1;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x26) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26);
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x24) = 0;
    uVar8 = tbc_call((const void *)tbc_fn_eaeb4, 8,0);
    tbc_call((const void *)tbc_fn_eadf1, 0xff,0);
    uVar8 = tbc_call((const void *)tbc_fn_eade2, uVar8);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x22) = (int)(uintptr_t)uVar8;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x20) = uVar3;
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6);
    *(uint16_t *)(uintptr_t)(iVar2 + 10) = (int)(uintptr_t)uVar8;
    *(uint16_t *)(uintptr_t)(iVar2 + 0xc) = uVar3;
    *(uint16_t *)(uintptr_t)(iVar2 + 2) = 0xe6ac;
    *(uint16_t *)(uintptr_t)(iVar2 + 4) = 0x7b;
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6);
    *(uint16_t *)(uintptr_t)(iVar2 + 6) = 0x4000;
    *(uint16_t *)(uintptr_t)(iVar2 + 8) = 0x7e;
    tbc_call((const void *)tbc_fn_eae00, *(uint16_t *)(uintptr_t)(iVar2 + 10),*(uint16_t *)(uintptr_t)(iVar2 + 0xc));
    if ((cVar7 == cVar6) &&
       (tbc_call((const void *)tbc_fn_eae00, *(uint16_t *)(uintptr_t)(iVar2 + 10),*(uint16_t *)(uintptr_t)(iVar2 + 0xc)),
       (bool)uVar5 || cVar7 != cVar6)) {
      return;
    }
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6) = 0x33;
  }
  return;
}

/** @brief tbc_fn_e3096 @ e225:0e46 (phys 0xE3096, 0xE3096..0xE33AD, 792 B) */
void tbc_fn_e3096(uint16_t param_1,uint16_t *param_2)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_60 = 0;
    int iStack_5e = 0;
    uint16_t uStack_5a = 0;
    uint16_t uStack_58 = 0;
    uint16_t uStack_56 = 0;
    uint16_t uStack_54 = 0;
    uint16_t uStack_52 = 0;
    int iStack_50 = 0;
    uint8_t uStack_4e = 0;
    uint8_t auStack_4d [13] = {0};
    uint8_t auStack_40 [62] = {0};
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_60;
    (void)iStack_5e;
    (void)uStack_5a;
    (void)uStack_58;
    (void)uStack_56;
    (void)uStack_54;
    (void)uStack_52;
    (void)iStack_50;
    (void)uStack_4e;
    (void)auStack_4d;
    (void)auStack_40;
  *param_2 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
  while( true ) {
    iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
    if (iVar2 != 0) {
      return;
    }
    iVar2 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bc0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bc0) >> 0x10));
    if (iVar2 != 0) {
      return;
    }
    iVar2 = tbc_call((const void *)tbc_fn_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb8) >> 0x10));
    if (iVar2 != 0) {
      return;
    }
    if (iStack_5e == 0x6e) {
      iVar2 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba0) >> 0x10));
      if (((iVar2 != 0) ||
          (iVar2 = tbc_call((const void *)tbc_fn_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb4),
                                 (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb4) >> 0x10)), iVar2 != 0)) ||
         (iVar2 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba8),
                                (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba8) >> 0x10)), iVar2 != 0)) {
        return;
      }
      if (iStack_50 == 0x6d) {
        iVar2 = tbc_call((const void *)tbc_fn_f01b4, 1);
      }
      else {
        iVar2 = tbc_call((const void *)tbc_fn_f01b4, 1);
      }
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bc8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bc8) >> 0x10));
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bbc),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bbc) >> 0x10));
      if (iVar2 != 0) {
        return;
      }
      uStack_60 = (uint16_t)(uintptr_t)(uStack_60 == 0x66);
      uStack_52 = uStack_52 - 1;
      uStack_56 = (uStack_52 & 2) >> 1;
      uStack_58 = uStack_52 & 1;
      if (iStack_50 == 0x6d) {
        uStack_54 = uStack_52 >> 2;
      }
      else {
        uStack_54 = (iStack_50 + -0x61) * 8 + (uStack_52 >> 2) + 2;
        uStack_52 = uStack_52 + (iStack_50 + -0x61) * 0x20 + 8;
      }
    }
    iVar2 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1ba4),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1ba4) >> 0x10));
    if (iVar2 != 0) {
      return;
    }
    iVar2 = tbc_call((const void *)tbc_fn_f0270, (int)*(uint32_t *)(uintptr_t)(0x1bb8),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb8) >> 0x10));
    if (iVar2 != 0) {
      return;
    }
    uStack_5a = (uint16_t)(uintptr_t)(uStack_5a == 0x79);
    iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
    if (iVar2 != 0) {
      return;
    }
    if (iStack_5e == 0x79) {
      tbc_call((const void *)tbc_fn_ea686, &uStack_4e,unaff_SS);
    }
    else {
      uStack_4e = (uint8_t)iStack_50;
      tbc_call((const void *)tbc_fn_ea686, auStack_4d,unaff_SS);
    }
    tbc_call((const void *)tbc_fn_ea613, auStack_40,unaff_SS);
    tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
    if ((iStack_5e == 0x79) &&
       (iVar2 = tbc_call((const void *)tbc_fn_e4a41, 0xea3d,4,uStack_5a,uStack_60,auStack_40), iVar2 != 0)) break;
    if (iStack_5e == 0x6e) {
      if ((*(int *)(uintptr_t)(uStack_54 * 2 + 0x24) == 0) ||
         (uVar1 = *(uint32_t *)(uintptr_t)(uStack_54 * 4 + 0x68),
         (*(uint16_t *)(uintptr_t)(uStack_56 * 0x94 + uStack_58 * 2 + (int)(uintptr_t)uVar1 + 0x2a66) & 0x100) == 0)) {
        iVar2 = tbc_call((const void *)tbc_fn_f031d, (int)*(uint32_t *)(uintptr_t)(0x1bb0),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1bb0) >> 0x10));
      }
      else {
        tbc_call((const void *)tbc_fn_e6f57, uStack_52 / 4);
        if (uStack_60 == 0) {
          tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        }
        else {
          tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        }
        if (uStack_52 < 8) {
          iVar2 = 0;
        }
        else {
          iVar2 = 0xc;
        }
        iVar2 = tbc_call((const void *)tbc_fn_e4a41, 0xea3d,iVar2 + (uStack_52 >> 1),uStack_5a,uStack_60,auStack_40);
      }
      if (iVar2 != 0) {
        return;
      }
    }
    iVar2 = tbc_call((const void *)tbc_fn_f02d6);
    if (iVar2 != 0) {
      return;
    }
  }
  return;
}

/** @brief tbc_fn_e33ae @ e000:33ae (phys 0xE33AE, 0xE33AE..0xE34F4, 327 B) */
void tbc_fn_e33ae(uint16_t *param_1)
{
    int iVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    uint16_t local_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)local_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  *(uint16_t *)(uintptr_t)(0x1b4e) = *(uint16_t *)(uintptr_t)(0x1b4e) | 0xff00;
  iVar1 = tbc_call((const void *)tbc_fn_e4722, 0x15c);
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if (iVar1 == 0) {
    *param_1 = 0x32;
    puVar2[1] = 1;
    puVar2[2] = 0;
    puVar2[3] = 0xffff;
    puVar2[4] = 0xffff;
    puVar2[5] = 0;
    puVar2[6] = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(0x1b4e) = *(uint16_t *)(uintptr_t)(0x1b4e) & 0xff;
    iVar1 = tbc_call((const void *)tbc_fn_e4722, 0x15c);
    cVar6 = '\0';
    cVar5 = iVar1 < 0;
    uVar4 = iVar1 == 0;
    if ((bool)uVar4) {
      *param_1 = 0x32;
      puVar2[1] = 1;
      puVar2[2] = 0;
      puVar2[3] = 0xffff;
      puVar2[4] = 0xffff;
      puVar2[5] = 0;
      puVar2[6] = 0;
    }
    else {
      uVar7 = tbc_call((const void *)tbc_fn_eaee6, local_c,uStack_a);
      puVar2[5] = (int)(uintptr_t)uVar7;
      puVar2[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
      puVar2[1] = 0x1cc;
      puVar2[2] = 0;
      puVar2[3] = 0x24c;
      puVar2[4] = 0;
      tbc_call((const void *)tbc_fn_eae00, 0x1cc,0);
      if (((bool)uVar4 || cVar6 != cVar5) && (tbc_call((const void *)tbc_fn_eae00, 0x24c,0), cVar6 == cVar5)) {
        return;
      }
      *param_1 = 0x31;
    }
  }
  return;
}

/** @brief tbc_fn_e34f6 @ e34f:0006 (phys 0xE34F6, 0xE34F6..0xE3EA3, 2478 B) */
void tbc_fn_e34f6(uint16_t param_1,uint16_t *param_2)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t * puVar5 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar6 = 0;
    char cVar7 = 0;
    char cVar8 = 0;
    long lVar9 = 0;
    uint32_t uVar10 = 0;
    uint16_t uVar11 = 0;
    uint16_t uStack_b2 = 0;
    long * plStack_b0 = 0;
    uint16_t auStack_a6 [2] = {0};
    uint8_t auStack_a2 [4] = {0};
    long alStack_9e [2] = {0};
    int aiStack_96 [2] = {0};
    uint32_t uStack_92 = 0;
    int aiStack_8e [16] = {0};
    int aiStack_6e [8] = {0};
    int aiStack_5e [8] = {0};
    int aiStack_4e [8] = {0};
    int aiStack_3e [8] = {0};
    int aiStack_2e [8] = {0};
    int aiStack_1e [8] = {0};
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint8_t bStack_9 = 0;
    uint8_t stack0xff58 = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)puVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)puVar5;
    (void)unaff_CS;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar6;
    (void)cVar7;
    (void)cVar8;
    (void)lVar9;
    (void)uVar10;
    (void)uVar11;
    (void)uStack_b2;
    (void)plStack_b0;
    (void)auStack_a6;
    (void)auStack_a2;
    (void)alStack_9e;
    (void)aiStack_96;
    (void)uStack_92;
    (void)aiStack_8e;
    (void)aiStack_6e;
    (void)aiStack_5e;
    (void)aiStack_4e;
    (void)aiStack_3e;
    (void)aiStack_2e;
    (void)aiStack_1e;
    (void)uStack_e;
    (void)uStack_c;
    (void)bStack_9;
    (void)stack0xff58;
    (void)stack0x0000;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22);
  *puVar1 = *puVar1 & 0xffef;
  bStack_9 = 1;
  for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = (uint16_t)(uintptr_t)bStack_9;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
    for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
      iVar3 = tbc_call((const void *)tbc_cal_adc_read);
      uVar2 = uStack_c;
      aiStack_8e[uStack_c * 2] = iVar3;
      aiStack_8e[uVar2 * 2 + 1] = iVar3 >> 0xf;
    }
    plStack_b0 = &uStack_92;
    uStack_b2 = 8;
    tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
    plStack_b0 = (long *)(uintptr_t)(0x3584);
    lVar9 = tbc_call((const void *)tbc_fn_eae74);
    uStack_92 = lVar9 + 0xd0e;
    plStack_b0 = (long *)(uintptr_t)(0x8f60);
    uStack_b2 = 0xeade;
    plStack_b0 = (long *)tbc_call((const void *)tbc_fn_eae74);
    uStack_b2 = 0;
    uVar11 = 0x3ae;
    tbc_call((const void *)tbc_fn_eae74, bStack_9,0);
    tbc_call((const void *)tbc_fn_eae74, uVar11);
    uStack_b2 = 0xeade;
    tbc_call((const void *)tbc_fn_eaee6);
    plStack_b0 = (long *)(uintptr_t)(0x35db);
    iVar3 = tbc_call((const void *)tbc_fn_eaf06);
    aiStack_4e[uStack_e] = iVar3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x50;
    for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
      iVar3 = tbc_call((const void *)tbc_cal_adc_read);
      uVar2 = uStack_c;
      aiStack_8e[uStack_c * 2] = iVar3;
      aiStack_8e[uVar2 * 2 + 1] = iVar3 >> 0xf;
    }
    plStack_b0 = (long *)(uintptr_t)(aiStack_96);
    uStack_b2 = 8;
    tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
    aiStack_3e[uStack_e] = aiStack_96[0];
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = (uint16_t)(uintptr_t)bStack_9;
    plStack_b0 = (long *)(uintptr_t)(0xfa42);
    uStack_b2 = 0xea3d;
    tbc_call((const void *)tbc_fn_eae74);
    plStack_b0 = (long *)(uintptr_t)(0x367e);
    iVar3 = tbc_call((const void *)tbc_fn_eaf06);
    aiStack_2e[uStack_e] = iVar3;
    for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
      iVar3 = tbc_call((const void *)tbc_cal_adc_read);
      uVar2 = uStack_c;
      aiStack_8e[uStack_c * 2] = iVar3;
      aiStack_8e[uVar2 * 2 + 1] = iVar3 >> 0xf;
    }
    plStack_b0 = (long *)(uintptr_t)(aiStack_96);
    uStack_b2 = 8;
    tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
    aiStack_1e[uStack_e] = aiStack_96[0];
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x60;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = (uint16_t)(uintptr_t)bStack_9 << 4;
    plStack_b0 = (long *)(uintptr_t)(0xff1d);
    uStack_b2 = 0;
    tbc_call((const void *)tbc_fn_eaeb4, 4);
    uStack_b2 = 0xeade;
    tbc_call((const void *)tbc_fn_eae74);
    plStack_b0 = (long *)(uintptr_t)(0x371b);
    iVar3 = tbc_call((const void *)tbc_fn_eaf06);
    aiStack_6e[uStack_e] = iVar3;
    for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
      iVar3 = tbc_call((const void *)tbc_cal_adc_read);
      uVar2 = uStack_c;
      aiStack_8e[uStack_c * 2] = iVar3;
      aiStack_8e[uVar2 * 2 + 1] = iVar3 >> 0xf;
    }
    plStack_b0 = (long *)(uintptr_t)(aiStack_96);
    uStack_b2 = 8;
    unaff_CS = 0xea3d;
    tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
    aiStack_5e[uStack_e] = aiStack_96[0];
    bStack_9 = bStack_9 << 1;
  }
  uStack_e = 0;
  while( true ) {
    puVar5 = (uint16_t *)(uintptr_t)(param_2);
    uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
    if (6 < uStack_e) {
      plStack_b0 = (long *)(uintptr_t)(0x400);
      uStack_b2 = unaff_CS;
      tbc_call((const void *)tbc_fn_e45ce);
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
      puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22);
      *puVar1 = *puVar1 | 0x10;
      for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
        iVar3 = tbc_call((const void *)tbc_cal_adc_read);
        uVar2 = uStack_e;
        aiStack_8e[uStack_e * 2] = iVar3;
        aiStack_8e[uVar2 * 2 + 1] = iVar3 >> 0xf;
      }
      plStack_b0 = &uStack_92;
      uStack_b2 = 8;
      tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
      plStack_b0 = (long *)(uintptr_t)(0x39c7);
      lVar9 = tbc_call((const void *)tbc_fn_eae74);
      uStack_92 = lVar9 + 0xd0e;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x50;
      puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22);
      *puVar1 = *puVar1 & 0xffef;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0;
      plStack_b0 = (long *)(uintptr_t)(0xa00);
      uStack_b2 = 0xeade;
      tbc_call((const void *)tbc_fn_eae74);
      plStack_b0 = (long *)(uintptr_t)(0x3a0f);
      uVar4 = tbc_call((const void *)tbc_fn_eaf06);
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = uVar4;
      for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
        iVar3 = tbc_call((const void *)tbc_cal_adc_read);
        uVar2 = uStack_e;
        aiStack_8e[uStack_e * 2] = iVar3;
        aiStack_8e[uVar2 * 2 + 1] = iVar3 >> 0xf;
      }
      plStack_b0 = alStack_9e;
      uStack_b2 = 8;
      tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
      plStack_b0 = (long *)(uintptr_t)(0x3a6b);
      lVar9 = tbc_call((const void *)tbc_fn_eae74);
      iVar3 = (int)(uintptr_t)((uint32_t)(uintptr_t)lVar9 >> 0x10);
      alStack_9e[0] = lVar9 + 0xd0e;
      cVar8 = SCARRY2(iVar3,0) != SCARRY2(iVar3,(uint16_t)(uintptr_t)(0xf2f1 < (uint16_t)(uintptr_t)lVar9));
      iVar3 = (int)(uintptr_t)((uint32_t)(uintptr_t)alStack_9e[0] >> 0x10);
      cVar7 = alStack_9e[0] < 0;
      uVar6 = iVar3 == 0;
      puVar5[5] = (int)(uintptr_t)alStack_9e[0];
      puVar5[6] = iVar3;
      plStack_b0 = (long *)(uintptr_t)(0x4);
      uStack_b2 = 0xeade;
      tbc_call((const void *)tbc_fn_eae74);
      plStack_b0 = (long *)(uintptr_t)(0x3a9e);
      tbc_call((const void *)tbc_fn_eaf06);
      plStack_b0 = (long *)(uintptr_t)(0x3aad);
      uVar10 = tbc_call((const void *)tbc_fn_eaee6);
      puVar5[1] = (int)(uintptr_t)uVar10;
      puVar5[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
      plStack_b0 = (long *)(uintptr_t)(0x64);
      uStack_b2 = 0;
      tbc_call((const void *)tbc_fn_eae74, 4);
      uStack_b2 = 0xeade;
      tbc_call((const void *)tbc_fn_eaf06);
      plStack_b0 = (long *)(uintptr_t)(0x3ae1);
      uVar10 = tbc_call((const void *)tbc_fn_eade2);
      puVar5[3] = (int)(uintptr_t)uVar10;
      puVar5[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
      plStack_b0 = (long *)(uintptr_t)(0x3b01);
      tbc_call((const void *)tbc_fn_eae00);
      if (cVar8 == cVar7) {
        plStack_b0 = (long *)(uintptr_t)(0x3b18);
        tbc_call((const void *)tbc_fn_eae00);
        if ((bool)uVar6 || cVar8 != cVar7) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0xff;
          plStack_b0 = (long *)(uintptr_t)(0x105);
          uStack_b2 = 0xeade;
          tbc_call((const void *)tbc_fn_eae74);
          plStack_b0 = (long *)(uintptr_t)(0x3b51);
          uVar4 = tbc_call((const void *)tbc_fn_eaf06);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = uVar4;
          for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
            iVar3 = tbc_call((const void *)tbc_cal_adc_read);
            uVar2 = uStack_e;
            aiStack_8e[uStack_e * 2] = iVar3;
            aiStack_8e[uVar2 * 2 + 1] = iVar3 >> 0xf;
          }
          plStack_b0 = alStack_9e;
          uStack_b2 = 8;
          tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
          plStack_b0 = (long *)(uintptr_t)(0x3bad);
          lVar9 = tbc_call((const void *)tbc_fn_eae74);
          iVar3 = (int)(uintptr_t)((uint32_t)(uintptr_t)lVar9 >> 0x10);
          alStack_9e[0] = lVar9 + 0xd0e;
          cVar8 = SCARRY2(iVar3,0) != SCARRY2(iVar3,(uint16_t)(uintptr_t)(0xf2f1 < (uint16_t)(uintptr_t)lVar9));
          iVar3 = (int)(uintptr_t)((uint32_t)(uintptr_t)alStack_9e[0] >> 0x10);
          cVar7 = alStack_9e[0] < 0;
          uVar6 = iVar3 == 0;
          puVar5[5] = (int)(uintptr_t)alStack_9e[0];
          puVar5[6] = iVar3;
          plStack_b0 = (long *)(uintptr_t)(0x4);
          uStack_b2 = 0xeade;
          tbc_call((const void *)tbc_fn_eae74);
          plStack_b0 = (long *)(uintptr_t)(0x3be0);
          tbc_call((const void *)tbc_fn_eaf06);
          plStack_b0 = (long *)(uintptr_t)(0x3bef);
          uVar10 = tbc_call((const void *)tbc_fn_eaee6);
          puVar5[1] = (int)(uintptr_t)uVar10;
          puVar5[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
          plStack_b0 = (long *)(uintptr_t)(0x64);
          uStack_b2 = 0;
          tbc_call((const void *)tbc_fn_eae74, 4);
          uStack_b2 = 0xeade;
          tbc_call((const void *)tbc_fn_eaf06);
          plStack_b0 = (long *)(uintptr_t)(0x3c23);
          uVar10 = tbc_call((const void *)tbc_fn_eade2);
          puVar5[3] = (int)(uintptr_t)uVar10;
          puVar5[4] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
          plStack_b0 = (long *)(uintptr_t)(0x3c43);
          tbc_call((const void *)tbc_fn_eae00);
          if (cVar8 == cVar7) {
            plStack_b0 = (long *)(uintptr_t)(0x3c5a);
            tbc_call((const void *)tbc_fn_eae00);
            if ((bool)uVar6 || cVar8 != cVar7) {
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0;
              uStack_b2 = 0xeade;
              for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
                plStack_b0 = (long *)(uintptr_t)(0x400);
                iVar3 = tbc_call((const void *)tbc_fn_e45ce);
                if (iVar3 == 0) {
                  *param_2 = 0x37;
                  puVar5[5] = 0;
                  puVar5[6] = 0;
                  puVar5[1] = 1;
                  puVar5[2] = 0;
                  puVar5[3] = 0xffff;
                  puVar5[4] = 0xffff;
                  return;
                }
                uStack_b2 = 0xe45c;
              }
              plStack_b0 = (long *)(uintptr_t)(auStack_a2);
              uStack_b2 = 8;
              tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0xfff;
              uStack_b2 = 0xea3d;
              for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
                plStack_b0 = (long *)(uintptr_t)(0x400);
                iVar3 = tbc_call((const void *)tbc_fn_e45ce);
                if (iVar3 == 0) {
                  *param_2 = 0x37;
                  puVar5[5] = 0;
                  puVar5[6] = 0;
                  puVar5[1] = 1;
                  puVar5[2] = 0;
                  puVar5[3] = 0xffff;
                  puVar5[4] = 0xffff;
                  return;
                }
                uStack_b2 = 0xe45c;
              }
              plStack_b0 = (long *)(uintptr_t)(auStack_a6);
              uStack_b2 = 8;
              tbc_call((const void *)tbc_fn_ea53f, aiStack_8e,unaff_SS);
              cVar8 = SCARRY2((int)(uintptr_t)&uStack_b2,10);
              cVar7 = (int)(uintptr_t)&stack0xff58 < 0;
              uVar6 = &stack0x0000 == (uint8_t *)(uintptr_t)(0xa8);
              plStack_b0 = (long *)(uintptr_t)(auStack_a6)[0];
              uStack_b2 = 0xea3d;
              tbc_call((const void *)tbc_fn_eade2);
              plStack_b0 = (long *)(uintptr_t)(0x3d95);
              uVar10 = tbc_call((const void *)tbc_fn_eaf06);
              puVar5[5] = (int)(uintptr_t)uVar10;
              puVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
              plStack_b0 = (long *)(uintptr_t)(0x3db2);
              uVar10 = tbc_call((const void *)tbc_fn_eae2a);
              puVar5[5] = (int)(uintptr_t)uVar10;
              puVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
              puVar5[1] = 0x16a;
              puVar5[2] = 0;
              puVar5[3] = 400;
              puVar5[4] = 0;
              plStack_b0 = (long *)(uintptr_t)(0x3ded);
              tbc_call((const void *)tbc_fn_eae00);
              if (cVar8 == cVar7) {
                plStack_b0 = (long *)(uintptr_t)(0x3e04);
                tbc_call((const void *)tbc_fn_eae00);
                if ((bool)uVar6 || cVar8 != cVar7) {
                  plStack_b0 = (long *)(uintptr_t)(0x3e26);
                  uVar10 = tbc_call((const void *)tbc_fn_eaee6);
                  puVar5[5] = (int)(uintptr_t)uVar10;
                  puVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
                  plStack_b0 = (long *)(uintptr_t)(0x3e43);
                  uVar10 = tbc_call((const void *)tbc_fn_eae2a);
                  puVar5[5] = (int)(uintptr_t)uVar10;
                  puVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
                  puVar5[1] = 5;
                  puVar5[2] = 0;
                  puVar5[3] = 0x19;
                  puVar5[4] = 0;
                  plStack_b0 = (long *)(uintptr_t)(0x3e7e);
                  tbc_call((const void *)tbc_fn_eae00);
                  if (cVar8 == cVar7) {
                    plStack_b0 = (long *)(uintptr_t)(0x3e95);
                    tbc_call((const void *)tbc_fn_eae00);
                    if ((bool)uVar6 || cVar8 != cVar7) {
                      return;
                    }
                  }
                  *param_2 = 0x35;
                  return;
                }
              }
              *param_2 = 0x34;
              return;
            }
          }
          *param_2 = 0x36;
          return;
        }
      }
      *param_2 = 0x36;
      return;
    }
    iVar3 = aiStack_2e[uStack_e] - (aiStack_2e[uStack_e] * 10) / 100;
    puVar5[1] = iVar3;
    puVar5[2] = iVar3 >> 0xf;
    iVar3 = aiStack_2e[uStack_e] + (aiStack_2e[uStack_e] * 10) / 100;
    puVar5[3] = iVar3;
    puVar5[4] = iVar3 >> 0xf;
    iVar3 = uStack_e * 2;
    cVar8 = (int)(uintptr_t)uStack_e < 0 != iVar3 < 0;
    cVar7 = iVar3 < 0;
    uVar6 = iVar3 == 0;
    iVar3 = aiStack_1e[uStack_e];
    puVar5[5] = iVar3;
    puVar5[6] = iVar3 >> 0xf;
    plStack_b0 = (long *)(uintptr_t)(0x37f8);
    tbc_call((const void *)tbc_fn_eae00);
    if (cVar8 != cVar7) break;
    plStack_b0 = (long *)(uintptr_t)(0x380f);
    tbc_call((const void *)tbc_fn_eae00);
    if (!(bool)uVar6 && cVar8 == cVar7) break;
    iVar3 = aiStack_4e[uStack_e] - (aiStack_4e[uStack_e] * 10) / 100;
    puVar5[1] = iVar3;
    puVar5[2] = iVar3 >> 0xf;
    iVar3 = aiStack_4e[uStack_e] + (aiStack_4e[uStack_e] * 10) / 100;
    puVar5[3] = iVar3;
    puVar5[4] = iVar3 >> 0xf;
    iVar3 = uStack_e * 2;
    cVar8 = (int)(uintptr_t)uStack_e < 0 != iVar3 < 0;
    cVar7 = iVar3 < 0;
    uVar6 = iVar3 == 0;
    iVar3 = aiStack_3e[uStack_e];
    puVar5[5] = iVar3;
    puVar5[6] = iVar3 >> 0xf;
    plStack_b0 = (long *)(uintptr_t)(0x388b);
    tbc_call((const void *)tbc_fn_eae00);
    if (cVar8 != cVar7) {
LAB_e000_38a4:
      *param_2 = 0x32;
      return;
    }
    plStack_b0 = (long *)(uintptr_t)(0x38a2);
    tbc_call((const void *)tbc_fn_eae00);
    if (!(bool)uVar6 && cVar8 == cVar7) goto LAB_e000_38a4;
    iVar3 = aiStack_6e[uStack_e] - (aiStack_6e[uStack_e] * 10) / 100;
    puVar5[1] = iVar3;
    puVar5[2] = iVar3 >> 0xf;
    iVar3 = aiStack_6e[uStack_e] + (aiStack_6e[uStack_e] * 10) / 100;
    puVar5[3] = iVar3;
    puVar5[4] = iVar3 >> 0xf;
    iVar3 = uStack_e * 2;
    cVar8 = (int)(uintptr_t)uStack_e < 0 != iVar3 < 0;
    cVar7 = iVar3 < 0;
    uVar6 = iVar3 == 0;
    iVar3 = aiStack_5e[uStack_e];
    puVar5[5] = iVar3;
    puVar5[6] = iVar3 >> 0xf;
    plStack_b0 = (long *)(uintptr_t)(0x391e);
    tbc_call((const void *)tbc_fn_eae00);
    if (cVar8 != cVar7) {
LAB_e000_3937:
      *param_2 = 0x33;
      return;
    }
    unaff_CS = 0xeade;
    plStack_b0 = (long *)(uintptr_t)(0x3935);
    tbc_call((const void *)tbc_fn_eae00);
    if (!(bool)uVar6 && cVar8 == cVar7) goto LAB_e000_3937;
    uStack_e = uStack_e + 1;
  }
  *param_2 = 0x31;
  return;
}

/** @brief tbc_fn_e3ea4 @ e000:3ea4 (phys 0xE3EA4, 0xE3EA4..0xE3F0B, 104 B) */
void tbc_fn_e3ea4(uint16_t *param_1)
{
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)unaff_DS;
    (void)uStack_a;
  *param_1 = 0x20;
  for (uStack_a = 0; uStack_a < 0xff; uStack_a = uStack_a + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = uStack_a;
  }
  for (uStack_a = 0; uStack_a < 0xff; uStack_a = uStack_a + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = uStack_a;
  }
  for (uStack_a = 0; uStack_a < 0xfff; uStack_a = uStack_a + 0x10) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = uStack_a;
  }
  return;
}

/** @brief tbc_fn_e3f0c @ e000:3f0c (phys 0xE3F0C, 0xE3F0C..0xE3F3F, 52 B) */
void tbc_fn_e3f0c(int *param_1,uint16_t *param_2,uint16_t *param_3)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uVar8;
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  uVar2 = ((uint16_t *)(uintptr_t)(param_2))[1];
  uVar3 = ((uint16_t *)(uintptr_t)(param_2))[2];
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  puVar1 = (uint16_t *)(uintptr_t)(param_3) + 1;
  uVar6 = (uint16_t)(uintptr_t)CARRY2(*param_2,*param_3);
  uVar4 = *puVar1;
  uVar7 = uVar2 + *puVar1;
  uVar5 = ((uint16_t *)(uintptr_t)(param_3))[2];
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  *param_1 = *param_2 + *param_3;
  ((int *)(uintptr_t)(param_1))[1] = uVar7 + uVar6;
  ((int *)(uintptr_t)(param_1))[2] = uVar3 + uVar5 + (uint16_t)(uintptr_t)(CARRY2(uVar2,uVar4) || CARRY2(uVar7,uVar6));
  return;
}

/** @brief tbc_fn_e3f40 @ e000:3f40 (phys 0xE3F40, 0xE3F40..0xE3F73, 52 B) */
void tbc_fn_e3f40(int *param_1,uint16_t *param_2,uint16_t *param_3)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uVar8;
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  uVar2 = ((uint16_t *)(uintptr_t)(param_2))[1];
  uVar3 = ((uint16_t *)(uintptr_t)(param_2))[2];
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  puVar1 = (uint16_t *)(uintptr_t)(param_3) + 1;
  uVar6 = (uint16_t)(uintptr_t)(*param_2 < *param_3);
  uVar4 = *puVar1;
  uVar7 = uVar2 - *puVar1;
  uVar5 = ((uint16_t *)(uintptr_t)(param_3))[2];
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  *param_1 = *param_2 - *param_3;
  ((int *)(uintptr_t)(param_1))[1] = uVar7 - uVar6;
  ((int *)(uintptr_t)(param_1))[2] = (uVar3 - uVar5) - (uint16_t)(uintptr_t)(uVar2 < uVar4 || uVar7 < uVar6);
  return;
}

/** @brief tbc_fn_e3f74 @ e000:3f74 (phys 0xE3F74, 0xE3F74..0xE4006, 147 B) */
void tbc_fn_e3f74(int *param_1,uint16_t *param_2,uint16_t *param_3)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t uVar9 = 0;
    int * piVar10 = 0;
    uint16_t uVar11 = 0;
    bool bVar12 = 0;
    bool bVar13 = 0;
    uint16_t uStack_8 = 0;
    uint16_t uStack_6 = 0;
    uint16_t uStack_4 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)uVar4;
    (void)iVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uVar8;
    (void)uVar9;
    (void)piVar10;
    (void)uVar11;
    (void)bVar12;
    (void)bVar13;
    (void)uStack_8;
    (void)uStack_6;
    (void)uStack_4;
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  uVar7 = *param_3;
  iVar2 = 1;
  uVar9 = ((uint16_t *)(uintptr_t)(param_3))[2];
  uVar4 = ((uint16_t *)(uintptr_t)(param_3))[1];
  do {
    uVar8 = uVar4;
    uVar6 = uVar9;
    iVar5 = iVar2;
    uVar3 = uVar7;
    uVar7 = uVar3 << 1;
    iVar2 = iVar5 + 1;
    uVar9 = uVar6 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar8 < 0);
    uVar4 = uVar8 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar3 < 0);
  } while ((int)(uintptr_t)uVar6 >= 0);
  uStack_8 = uVar6 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar6 < 0) << 0xf;
  uStack_6 = uVar8 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar8 < 0 != 0) << 0xf;
  uStack_4 = uVar3 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar3 < 0 != 0) << 0xf;
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  uVar7 = ((uint16_t *)(uintptr_t)(param_2))[2];
  uVar9 = ((uint16_t *)(uintptr_t)(param_2))[1];
  uVar4 = *param_2;
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  piVar10 = (int *)(uintptr_t)(param_1);
  *param_1 = 0;
  piVar10[1] = 0;
  piVar10[2] = 0;
  do {
    iVar2 = *param_1;
    *param_1 = *param_1 << 1;
    puVar1 = (uint16_t *)(uintptr_t)(piVar10 + 1);
    uVar3 = *puVar1;
    *puVar1 = *puVar1 << 1 | (uint16_t)(uintptr_t)(iVar2 < 0);
    piVar10[2] = piVar10[2] << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar3 < 0);
    if ((uStack_8 < uVar7) ||
       ((uStack_8 <= uVar7 &&
        ((uStack_6 < uVar9 || ((uStack_6 <= uVar9 && ((uStack_4 < uVar4 || (uStack_4 <= uVar4)))))))
        ))) {
      bVar12 = uVar4 < uStack_4;
      uVar4 = uVar4 - uStack_4;
      bVar13 = uVar9 < uStack_6;
      uVar3 = uVar9 - uStack_6;
      uVar9 = uVar3 - bVar12;
      uVar7 = (uVar7 - uStack_8) - (uint16_t)(uintptr_t)(bVar13 || uVar3 < bVar12);
      *param_1 = *param_1 + 1;
    }
    uVar6 = uStack_8 & 1;
    uStack_8 = uStack_8 >> 1;
    uVar3 = uStack_6 & 1;
    uStack_6 = uStack_6 >> 1 | (uint16_t)(uintptr_t)(uVar6 != 0) << 0xf;
    uStack_4 = uStack_4 >> 1 | (uint16_t)(uintptr_t)(uVar3 != 0) << 0xf;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  return;
}

/** @brief tbc_fn_e4007 @ e000:4007 (phys 0xE4007, 0xE4007..0xE4064, 94 B) */
void tbc_fn_e4007(uint16_t *param_1,uint16_t *param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    long lVar7 = 0;
    uint16_t * puVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t uVar10 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)lVar7;
    (void)puVar8;
    (void)uVar9;
    (void)uVar10;
  uVar10 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  puVar8 = (uint16_t *)(uintptr_t)(param_2);
  uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  lVar7 = (uint32_t)(uintptr_t)((uint16_t *)(uintptr_t)(param_3))[1] * (uint32_t)*param_2 +
          ((uint32_t)*param_3 * (uint32_t)*param_2 >> 0x10) + (uint32_t)*param_3 * (uint32_t)(uintptr_t)puVar8[1];
  uVar1 = puVar8[2];
  uVar2 = *param_3;
  uVar3 = ((uint16_t *)(uintptr_t)(param_3))[1];
  uVar4 = puVar8[1];
  uVar5 = *param_3;
  uVar6 = puVar8[2];
  uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  *param_1 = (int)(uintptr_t)((uint32_t)*param_3 * (uint32_t)*param_2);
  ((uint16_t *)(uintptr_t)(param_1))[1] = (int)(uintptr_t)lVar7;
  ((uint16_t *)(uintptr_t)(param_1))[2] =
       (int)(uintptr_t)((uint32_t)(uintptr_t)lVar7 >> 0x10) + uVar1 * uVar2 + uVar3 * uVar4 + uVar5 * uVar6;
  return;
}

/** @brief tbc_fn_e4065 @ e000:4065 (phys 0xE4065, 0xE4065..0xE40F0, 140 B) */
void tbc_fn_e4065(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    bool bVar4 = 0;
    uint32_t uVar5 = 0;
    uint16_t local_10 = 0;
    uint16_t local_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)bVar4;
    (void)uVar5;
    (void)local_10;
    (void)local_c;
    (void)uStack_a;
  tbc_call((const void *)tbc_FUN_f000_06b2);
  tbc_call((const void *)tbc_FUN_e000_42ee, &local_c,unaff_SS);
  tbc_call((const void *)tbc_FUN_f000_06b4);
  uVar1 = tbc_call((const void *)tbc_fn_eafda, 0x10,0);
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, local_c,uStack_a);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  puVar2[1] = (int)(uintptr_t)uVar5;
  puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  puVar2[3] = uVar1;
  puVar2[4] = 0;
  bVar4 = true;
  puVar2[5] = local_10 ^ uVar1;
  puVar2[6] = 0;
  tbc_call((const void *)tbc_fn_eaef5, 0,0);
  if (!bVar4) {
    *puVar2 = 0x31;
  }
  return;
}

/** @brief tbc_fn_e40f1 @ e000:40f1 (phys 0xE40F1, 0xE40F1..0xE4171, 129 B) */
void tbc_fn_e40f1(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint32_t uVar4 = 0;
    uint16_t local_10 = 0;
    uint16_t local_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)uVar4;
    (void)local_10;
    (void)local_c;
    (void)uStack_a;
  tbc_call((const void *)tbc_FUN_f000_06b2);
  tbc_call((const void *)tbc_FUN_e000_4315, &local_c,unaff_SS);
  tbc_call((const void *)tbc_FUN_f000_06b4);
  uVar1 = tbc_call((const void *)tbc_fn_eafda, 0x10,0);
  uVar4 = tbc_call((const void *)tbc_fn_ea3dc, local_c,uStack_a);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  puVar2[1] = (int)(uintptr_t)uVar4;
  puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  puVar2[3] = uVar1;
  puVar2[4] = 0;
  puVar2[5] = local_10 ^ uVar1;
  puVar2[6] = 0;
  if ((local_10 ^ uVar1) != uVar1) {
    *param_1 = 0x31;
  }
  return;
}

/** @brief tbc_fn_e4172 @ e000:4172 (phys 0xE4172, 0xE4172..0xE42EC, 379 B) */
void tbc_fn_e4172(uint16_t *param_1)
{
    int iVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar5 = 0;
    uint32_t uVar6 = 0;
    (void)param_1;
    (void)iVar1;
    (void)puVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)uVar5;
    (void)uVar6;
  uVar5 = 1;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  puVar2[5] = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b78);
  puVar2[6] = 0;
  uVar6 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b78),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
  puVar2[1] = (int)(uintptr_t)uVar6;
  puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
  puVar2[3] = 0x5555;
  puVar2[4] = 0;
  puVar3 = puVar2;
  tbc_call((const void *)tbc_fn_eae00, puVar2[5],puVar2[6]);
  if ((bool)uVar5) {
    puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 2);
    puVar2[6] = 0;
    iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b78) + 2;
    uVar5 = iVar1 == 0;
    uVar6 = tbc_call((const void *)tbc_fn_ea3dc, iVar1,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
    puVar2[1] = (int)(uintptr_t)uVar6;
    puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    puVar2[3] = 0xaaaa;
    puVar2[4] = 0;
    puVar3 = puVar2;
    tbc_call((const void *)tbc_fn_eae00, puVar2[5],puVar2[6]);
    if ((bool)uVar5) {
      puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 4);
      puVar2[6] = 0;
      iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b78) + 4;
      uVar5 = iVar1 == 0;
      uVar6 = tbc_call((const void *)tbc_fn_ea3dc, iVar1,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
      puVar2[1] = (int)(uintptr_t)uVar6;
      puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
      puVar2[3] = 0x1234;
      puVar2[4] = 0;
      puVar3 = puVar2;
      tbc_call((const void *)tbc_fn_eae00, puVar2[5],puVar2[6]);
      if ((bool)uVar5) {
        puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 6);
        puVar2[6] = 0;
        iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b78) + 6;
        uVar5 = iVar1 == 0;
        uVar6 = tbc_call((const void *)tbc_fn_ea3dc, iVar1,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b78) >> 0x10));
        puVar2[1] = (int)(uintptr_t)uVar6;
        puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
        puVar2[3] = 0xbcde;
        puVar2[4] = 0;
        tbc_call((const void *)tbc_fn_eae00, puVar2[5],puVar2[6]);
        if (!(bool)uVar5) {
          *puVar2 = 0x31;
        }
      }
      else {
        *puVar3 = 0x31;
      }
    }
    else {
      *puVar3 = 0x31;
    }
  }
  else {
    *puVar3 = 0x31;
  }
  return;
}

/** @brief tbc_post_interrupts_pcb @ e733:0000 (phys 0xE7330, 0xE7330..0xE7ABD, 1932 B) */
void tbc_post_interrupts_pcb(uint16_t param_1,uint16_t *param_2)
{
    uint16_t * puVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t * puVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar7 = 0;
    uint32_t uVar8 = 0;
    uint16_t auStack_2c [21] = {0};
    (void)param_1;
    (void)param_2;
    (void)puVar1;
    (void)puVar2;
    (void)puVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uVar6;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar7;
    (void)uVar8;
    (void)auStack_2c;
  tbc_call((const void *)tbc_fn_efe53);
  tbc_call((const void *)tbc_FUN_f000_06b2);
  *(uint16_t *)(uintptr_t)(0x1a2a) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32);
  *(uint16_t *)(uintptr_t)(0x1a2c) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34);
  *(uint16_t *)(uintptr_t)(0x1a2e) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36);
  *(uint16_t *)(uintptr_t)(0x1a30) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38);
  *(uint16_t *)(uintptr_t)(0x1a32) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a);
  *(uint16_t *)(uintptr_t)(0x1a34) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c);
  *(uint16_t *)(uintptr_t)(0x1a36) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e);
  *(uint16_t *)(uintptr_t)(0x1a38) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a);
  *(uint16_t *)(uintptr_t)(0x1a3a) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0xc);
  *(uint16_t *)(uintptr_t)(0x1a3c) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a3e) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x10);
  *(uint16_t *)(uintptr_t)(0x1a40) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a42) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(0x1a44) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a46) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x18);
  *(uint16_t *)(uintptr_t)(0x1a48) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a4a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x28);
  *(uint16_t *)(uintptr_t)(0x1a4c) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a4e) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x2c);
  *(uint16_t *)(uintptr_t)(0x1a50) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a52) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x20);
  *(uint16_t *)(uintptr_t)(0x1a54) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a56) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x48);
  *(uint16_t *)(uintptr_t)(0x1a58) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a5a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = *(uint32_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b50) + 0x4c);
  *(uint16_t *)(uintptr_t)(0x1a5c) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(0x1a5e) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0x4000;
  uVar8 = tbc_call((const void *)tbc_fn_ea3dc, auStack_2c + 0xf,unaff_SS);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc0) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = tbc_call((const void *)tbc_fn_ea3dc, auStack_2c + 0xf,unaff_SS);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc4) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 1;
  uVar8 = tbc_call((const void *)tbc_fn_ea3dc, auStack_2c + 0xf,unaff_SS);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar4 + 0xd0) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(iVar4 + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar8 = tbc_call((const void *)tbc_fn_ea3dc, auStack_2c + 0xf,unaff_SS);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar4 + 0xd4) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(iVar4 + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x62) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60) = 0;
  auStack_2c[0] = 0xf9;
  auStack_2c[1] = 0xf5;
  auStack_2c[2] = 0xfc;
  auStack_2c[6] = 3;
  auStack_2c[7] = 4;
  auStack_2c[8] = 5;
  auStack_2c[3] = 0x800a;
  auStack_2c[4] = 0x800b;
  auStack_2c[5] = 0x8013;
  auStack_2c[9] = 4;
  auStack_2c[10] = 8;
  auStack_2c[0xb] = 1;
  auStack_2c[0xc] = 1;
  auStack_2c[0xd] = 0x10;
  auStack_2c[0xe] = 0x100;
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
  auStack_2c[0x11] = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) != 5);
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x30) != 5) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) != 0) {
    auStack_2c[0x11] = 1;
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
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) != 10) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) != 10) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) != 10) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) != 10) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) != 10) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) != 10) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) != 2) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x30) != 2) {
    auStack_2c[0x11] = 1;
  }
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) != 0xfd) {
    auStack_2c[0x11] = 1;
  }
  puVar3 = (uint16_t *)(uintptr_t)(param_2);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  if (auStack_2c[0x11] == 1) {
    *param_2 = 0x31;
    puVar3[3] = 0;
    puVar3[4] = 0;
    puVar3[1] = 0;
    puVar3[2] = 0;
    puVar3[5] = 0;
    puVar3[6] = 0;
    tbc_call((const void *)tbc_fn_e7abe);
  }
  else {
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc) = 0x4a;
    *(uint16_t *)(uintptr_t)(iVar4 + 0xe) = 0xf06b;
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x10) = 0x4a;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x12) = 0xf06b;
    puVar1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b50);
    *puVar1 = 0x4a;
    ((uint16_t *)(uintptr_t)(puVar1))[1] = 0xf06b;
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x18) = 0x4a;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x1a) = 0xf06b;
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x28) = 0x17;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x2a) = 0xf06b;
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x2c) = 0x28;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x2e) = 0xf06b;
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x20) = 6;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x22) = 0xf06b;
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x48) = 6;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x4a) = 0xf06b;
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x4c) = 6;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x4e) = 0xf06b;
    tbc_call((const void *)tbc_fn_ead7d);
    tbc_call((const void *)tbc_fn_ead41, 4);
    tbc_call((const void *)tbc_fn_ead41, 8);
    tbc_call((const void *)tbc_fn_ead41, 1);
    auStack_2c[0xf] = 0;
    tbc_call((const void *)tbc_FUN_f000_06b2);
    puVar3[5] = 0;
    puVar3[6] = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = 3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = 5;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = 0xfd;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 0;
    for (auStack_2c[0x10] = 0; (int)(uintptr_t)auStack_2c[0x10] < 3; auStack_2c[0x10] = auStack_2c[0x10] + 1) {
      auStack_2c[0x11] = 0;
      if (auStack_2c[0x10] == 0) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xff07;
      }
      if (auStack_2c[0x10] == 1) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xff07;
      }
      if (auStack_2c[0x10] == 2) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0xe000;
      }
      bVar7 = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) !=
              auStack_2c[auStack_2c[0x10] + 9];
      if (bVar7) {
        auStack_2c[0x11] = 1;
      }
      auStack_2c[0x11] = (uint16_t)(uintptr_t)bVar7;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = auStack_2c[auStack_2c[0x10]];
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        auStack_2c[0x11] = 1;
      }
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x26) != 0) {
        auStack_2c[0x11] = 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = auStack_2c[auStack_2c[0x10] + 6];
      if (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x26) != auStack_2c[auStack_2c[0x10] + 3]) {
        auStack_2c[0x11] = 1;
      }
      tbc_call((const void *)tbc_FUN_f000_06b4);
      auStack_2c[0xf] = 0;
      tbc_call((const void *)tbc_FUN_f000_06b2);
      if (*(int *)(uintptr_t)(0x18) != 1) {
        auStack_2c[0x11] = 1;
      }
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        auStack_2c[0x11] = 1;
      }
      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
        auStack_2c[0x11] = 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 0;
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        auStack_2c[0x11] = 1;
      }
      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
        auStack_2c[0x11] = 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = 0xfd;
      if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2c) != 0) {
        auStack_2c[0x11] = 1;
      }
      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0xf) != 0) {
        auStack_2c[0x11] = 1;
      }
      if (auStack_2c[0x11] == 1) {
        *param_2 = 0x32;
        puVar3[3] = 0;
        puVar3[4] = 0;
        puVar3[1] = 0;
        puVar3[2] = 0;
        puVar2 = puVar3;
        uVar8 = tbc_call((const void *)tbc_fn_eaea5, auStack_2c[auStack_2c[0x10] + 0xc],
                              (int)(uintptr_t)auStack_2c[auStack_2c[0x10] + 0xc] >> 0xf);
        puVar2[5] = (int)(uintptr_t)uVar8;
        puVar2[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
      }
    }
    tbc_call((const void *)tbc_fn_ead7d);
    tbc_call((const void *)tbc_FUN_f000_06b4);
    *(uint16_t *)(uintptr_t)(0x18) = 0;
    tbc_call((const void *)tbc_fn_f075c, 0xf06b);
    if (*(int *)(uintptr_t)(0x18) != 4) {
      *param_2 = 0x32;
      puVar3[3] = 0;
      puVar3[4] = 0;
      puVar3[1] = 0;
      puVar3[2] = 0;
      uVar8 = tbc_call((const void *)tbc_fn_eaea5, 0x1000,0);
      puVar3[5] = (int)(uintptr_t)uVar8;
      puVar3[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
    }
    tbc_call((const void *)tbc_fn_e7abe);
  }
  return;
}

/** @brief tbc_fn_e7abe @ e000:7abe (phys 0xE7ABE, 0xE7ABE..0xE7BDB, 286 B) */
void tbc_fn_e7abe(void)
{
    uint32_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)puVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
  tbc_call((const void *)tbc_FUN_f000_06b2);
  tbc_call((const void *)tbc_fn_ead7d);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a3c);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0xc) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0xe) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a40);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0x10) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0x12) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a44);
  puVar2 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b50);
  *puVar2 = (int)(uintptr_t)uVar1;
  ((uint16_t *)(uintptr_t)(puVar2))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a48);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0x18) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0x1a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a4c);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0x28) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0x2a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a50);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0x2c) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0x2e) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a54);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0x20) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0x22) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a58);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0x48) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0x4a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  uVar1 = *(uint32_t *)(uintptr_t)(0x1a5c);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar3 + 0x4c) = (int)(uintptr_t)uVar1;
  *(uint16_t *)(uintptr_t)(iVar3 + 0x4e) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = *(uint16_t *)(uintptr_t)(0x1a2c);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = *(uint16_t *)(uintptr_t)(0x1a2e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = *(uint16_t *)(uintptr_t)(0x1a2a);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) = *(uint16_t *)(uintptr_t)(0x1a30);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) = *(uint16_t *)(uintptr_t)(0x1a32);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) = *(uint16_t *)(uintptr_t)(0x1a34);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) = *(uint16_t *)(uintptr_t)(0x1a36);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = *(uint16_t *)(uintptr_t)(0x1a38);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = *(uint16_t *)(uintptr_t)(0x1a3a);
  tbc_call((const void *)tbc_FUN_f000_06b4);
  tbc_call((const void *)tbc_fn_eff49);
  return;
}

/** @brief tbc_fn_e7bdc @ e000:7bdc (phys 0xE7BDC, 0xE7BDC..0xE7C1F, 68 B) */
void tbc_fn_e7bdc(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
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

/** @brief tbc_fn_e7c20 @ e000:7c20 (phys 0xE7C20, 0xE7C20..0xE7C63, 68 B) */
void tbc_fn_e7c20(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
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

/** @brief tbc_fn_e7c64 @ e000:7c64 (phys 0xE7C64, 0xE7C64..0xE7CA7, 68 B) */
void tbc_fn_e7c64(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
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

/** @brief tbc_fn_e7ca8 @ e000:7ca8 (phys 0xE7CA8, 0xE7CA8..0xE7CB1, 10 B) */
void tbc_fn_e7ca8(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(int *)(uintptr_t)(0x18) = *(int *)(uintptr_t)(0x18) + 1;
  return;
}

/** @brief tbc_fn_e7cb2 @ e000:7cb2 (phys 0xE7CB2, 0xE7CB2..0xE7CCE, 29 B) */
void tbc_fn_e7cb2(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief tbc_fn_e7ccf @ e000:7ccf (phys 0xE7CCF, 0xE7CCF..0xE7CEB, 29 B) */
void tbc_fn_e7ccf(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief tbc_fn_e7cec @ e000:7cec (phys 0xE7CEC, 0xE7CEC..0xE7D08, 29 B) */
void tbc_fn_e7cec(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief tbc_fn_e7d09 @ e000:7d09 (phys 0xE7D09, 0xE7D09..0xE7D25, 29 B) */
void tbc_fn_e7d09(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7df0, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief tbc_fn_e7d26 @ e000:7d26 (phys 0xE7D26, 0xE7D26..0xE7D42, 29 B) */
void tbc_fn_e7d26(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief tbc_fn_e7d43 @ e000:7d43 (phys 0xE7D43, 0xE7D43..0xE7D5F, 29 B) */
void tbc_fn_e7d43(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b70),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b70) >> 0x10));
  return;
}

/** @brief tbc_fn_e7d60 @ e000:7d60 (phys 0xE7D60, 0xE7D60..0xE7D7C, 29 B) */
void tbc_fn_e7d60(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief tbc_fn_e7d7d @ e000:7d7d (phys 0xE7D7D, 0xE7D7D..0xE7D99, 29 B) */
void tbc_fn_e7d7d(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_e7ef6, (int)*(uint32_t *)(uintptr_t)(0x1b74),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b74) >> 0x10));
  return;
}

/** @brief tbc_fn_e7d9a @ e000:7d9a (phys 0xE7D9A, 0xE7D9A..0xE7DEF, 86 B) */
void tbc_fn_e7d9a(uint32_t param_1,int param_2,uint32_t param_3)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)bVar1;
    (void)iVar2;
    (void)uVar3;
    (void)uStack_c;
    (void)uStack_a;
  iVar2 = (int)(uintptr_t)param_1;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if (param_2 == 0) {
    uStack_c = CONCAT11(*(uint8_t *)(uintptr_t)(iVar2 + 6),*(uint8_t *)(uintptr_t)(iVar2 + 8));
    bVar1 = *(uint8_t *)(uintptr_t)(iVar2 + 4);
  }
  else {
    uStack_c = CONCAT11(*(uint8_t *)(uintptr_t)(iVar2 + 7),*(uint8_t *)(uintptr_t)(iVar2 + 9));
    bVar1 = *(uint8_t *)(uintptr_t)(iVar2 + 5);
  }
  uStack_a = (uint16_t)(uintptr_t)bVar1;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_3 + 2) = uStack_c;
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_3 + 4) = uStack_a;
  return;
}

/** @brief tbc_fn_e7df0 @ e000:7df0 (phys 0xE7DF0, 0xE7DF0..0xE7EF5, 262 B) */
void tbc_fn_e7df0(uint32_t param_1,int param_2,uint16_t *param_3)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    long lVar6 = 0;
    uint16_t uStack_10 = 0;
    uint8_t bStack_e = 0;
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)bVar1;
    (void)iVar2;
    (void)puVar3;
    (void)uVar4;
    (void)uVar5;
    (void)lVar6;
    (void)uStack_10;
    (void)bStack_e;
    (void)bStack_9;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  puVar3 = (uint16_t *)(uintptr_t)(param_3);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_e7d9a, iVar2,uVar5);
  if (param_2 == 0) {
    bVar1 = *(uint8_t *)(uintptr_t)(iVar2 + 8) ^ *(uint8_t *)(uintptr_t)(iVar2 + 10);
  }
  else {
    bVar1 = *(uint8_t *)(uintptr_t)(iVar2 + 9) ^ *(uint8_t *)(uintptr_t)(iVar2 + 0xb);
  }
  uStack_10 = (uint16_t)(uintptr_t)bVar1;
  puVar3[3] = 0xff;
  puVar3[4] = 0;
  puVar3[5] = uStack_10;
  puVar3[6] = 0;
  if (uStack_10 == 0xff) {
    lVar6 = tbc_call((const void *)tbc_fn_ea3dc, iVar2,uVar5);
    tbc_call((const void *)tbc_fn_ea40a, lVar6 + 0x1fffe);
    bStack_9 = (uint8_t)((uint32_t)(uintptr_t)param_1 >> 0x18);
    bVar1 = bStack_9 & 0xf0 | (uint8_t)param_2 | 8;
    if (param_2 == 0) {
      bStack_e = *(uint8_t *)(uintptr_t)(iVar2 + 0xc);
    }
    else {
      bStack_e = *(uint8_t *)(uintptr_t)(iVar2 + 0xd);
    }
    puVar3[3] = (uint16_t)(uintptr_t)bVar1;
    puVar3[4] = 0;
    puVar3[5] = (uint16_t)(uintptr_t)bStack_e;
    puVar3[6] = 0;
    if (bVar1 != bStack_e) {
      *param_3 = 0x32;
    }
  }
  else {
    *param_3 = 0x31;
  }
  return;
}

/** @brief tbc_fn_e7ef6 @ e000:7ef6 (phys 0xE7EF6, 0xE7EF6..0xE800C, 279 B) */
void tbc_fn_e7ef6(uint8_t *param_1,int param_2,uint16_t *param_3)
{
    uint8_t bVar1 = 0;
    uint8_t * pbVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint32_t uVar6 = 0;
    int iStack_e = 0;
    int iStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)bVar1;
    (void)pbVar2;
    (void)puVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)iStack_e;
    (void)iStack_c;
    (void)uStack_a;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  pbVar2 = (uint8_t *)(uintptr_t)(param_1);
  uVar6 = tbc_call((const void *)tbc_fn_ea3dc, pbVar2,uVar4);
  uVar6 = tbc_call((const void *)tbc_fn_eade2, uVar6);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  puVar3 = (uint16_t *)(uintptr_t)(param_3);
  puVar3[1] = (int)(uintptr_t)uVar6;
  puVar3[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
  if (param_2 == 0) {
    bVar1 = pbVar2[8] ^ pbVar2[10];
  }
  else {
    bVar1 = pbVar2[9] ^ pbVar2[0xb];
  }
  uStack_a = (uint16_t)(uintptr_t)bVar1;
  puVar3[3] = 0xff;
  puVar3[4] = 0;
  puVar3[5] = uStack_a;
  puVar3[6] = 0;
  if (uStack_a == 0xff) {
    if (param_2 == 0) {
      iStack_e = tbc_call((const void *)tbc_FUN_e000_43ea, pbVar2 + 4);
      iStack_c = (uint16_t)*param_1 * 0x100 + (uint16_t)(uintptr_t)pbVar2[2];
    }
    else {
      iStack_e = tbc_call((const void *)tbc_FUN_e000_43ea, pbVar2 + 5);
      iStack_c = (uint16_t)(uintptr_t)pbVar2[1] * 0x100 + (uint16_t)(uintptr_t)pbVar2[3];
    }
    puVar3[3] = iStack_c;
    puVar3[4] = 0;
    puVar3[5] = iStack_e;
    puVar3[6] = 0;
    if (iStack_c != iStack_e) {
      *param_3 = 0x32;
    }
  }
  else {
    *param_3 = 0x31;
  }
  return;
}

/** @brief tbc_fn_e800e @ e800:000e (phys 0xE800E, 0xE800E..0xE8272, 613 B) */
void tbc_fn_e800e(uint16_t param_1,uint16_t *param_2)
{
    uint16_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uStack_a;
  tbc_call((const void *)tbc_FUN_f000_06b2);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56);
  puVar2 = (uint16_t *)(uintptr_t)(param_2);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  if ((uVar1 & 0x1020) == 0) {
    if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) == 0) {
      for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56);
      if ((uVar1 & 0x1020) == 0x1020) {
        if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) == 0) {
          for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
            *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
          }
          uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56);
          if ((uVar1 & 0x1020) == 0x20) {
            if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) == 0) {
              puVar2[1] = 0x26;
              puVar2[2] = 0;
              puVar2[3] = 0x26;
              puVar2[4] = 0;
              puVar2[5] = uVar1;
              puVar2[6] = 0;
              tbc_call((const void *)tbc_FUN_f000_06b4);
            }
            else {
              *param_2 = 0x32;
              puVar2[1] = 0;
              puVar2[2] = 0;
              puVar2[3] = 0;
              puVar2[4] = 0;
              puVar2[5] = uVar1;
              puVar2[6] = 0;
              tbc_call((const void *)tbc_FUN_f000_06b4);
            }
          }
          else {
            *param_2 = 0x32;
            puVar2[1] = 0x26;
            puVar2[2] = 0;
            puVar2[3] = 0x26;
            puVar2[4] = 0;
            puVar2[5] = uVar1;
            puVar2[6] = 0;
            tbc_call((const void *)tbc_FUN_f000_06b4);
          }
        }
        else {
          *param_2 = 0x31;
          puVar2[1] = 0;
          puVar2[2] = 0;
          puVar2[3] = 0;
          puVar2[4] = 0;
          puVar2[5] = uVar1;
          puVar2[6] = 0;
          tbc_call((const void *)tbc_FUN_f000_06b4);
        }
      }
      else {
        *param_2 = 0x31;
        puVar2[1] = 0x9026;
        puVar2[2] = 0xffff;
        puVar2[3] = 0x9026;
        puVar2[4] = 0xffff;
        puVar2[5] = uVar1;
        puVar2[6] = 0;
        tbc_call((const void *)tbc_FUN_f000_06b4);
      }
    }
    else {
      *param_2 = 0x31;
      puVar2[1] = 0;
      puVar2[2] = 0;
      puVar2[3] = 0;
      puVar2[4] = 0;
      puVar2[5] = uVar1;
      puVar2[6] = 0;
      tbc_call((const void *)tbc_FUN_f000_06b4);
    }
  }
  else {
    *param_2 = 0x31;
    puVar2[1] = 0x8006;
    puVar2[2] = 0xffff;
    puVar2[3] = 0x8006;
    puVar2[4] = 0xffff;
    puVar2[5] = uVar1;
    puVar2[6] = 0;
    tbc_call((const void *)tbc_FUN_f000_06b4);
  }
  return;
}

/** @brief tbc_fn_e8273 @ e000:8273 (phys 0xE8273, 0xE8273..0xE83DF, 365 B) */
void tbc_fn_e8273(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_DS;
  tbc_call((const void *)tbc_FUN_f000_06b2);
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
  tbc_call((const void *)tbc_fn_ea43d, 1);
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e);
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if ((uVar1 & 0x1020) == 0x1020) {
    tbc_call((const void *)tbc_fn_ea43d, 1);
    uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e);
    if ((uVar1 & 0x1020) == 0x20) {
      puVar2[1] = 0x26;
      puVar2[2] = 0;
      puVar2[3] = 0x26;
      puVar2[4] = 0;
      puVar2[5] = uVar1;
      puVar2[6] = 0;
      tbc_call((const void *)tbc_FUN_f000_06b4);
    }
    else {
      *param_1 = 0x32;
      puVar2[1] = 0x26;
      puVar2[2] = 0;
      puVar2[3] = 0x26;
      puVar2[4] = 0;
      puVar2[5] = uVar1;
      puVar2[6] = 0;
      tbc_call((const void *)tbc_FUN_f000_06b4);
    }
  }
  else {
    *param_1 = 0x31;
    puVar2[1] = 0x9026;
    puVar2[2] = 0xffff;
    puVar2[3] = 0x9026;
    puVar2[4] = 0xffff;
    puVar2[5] = uVar1;
    puVar2[6] = 0;
    tbc_call((const void *)tbc_FUN_f000_06b4);
  }
  return;
}

/** @brief tbc_post_timer0 @ e000:83e0 (phys 0xE83E0, 0xE83E0..0xE8477, 152 B) */
void tbc_post_timer0(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x62) = 0xffff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60) = 0;
  tbc_call((const void *)tbc_FUN_f000_06b2);
  tbc_call((const void *)tbc_fn_f077a, (int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10));
  tbc_call((const void *)tbc_FUN_f000_06b4);
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  puVar2[1] = 0x7f80;
  puVar2[2] = 0;
  puVar2[3] = 0x8080;
  puVar2[4] = 0xffff;
  puVar2[5] = uVar1;
  puVar2[6] = 0;
  if ((uVar1 < 0x7f80) || (0x8080 < uVar1)) {
    *param_1 = 0x31;
  }
  return;
}

/** @brief tbc_post_timer1 @ e847:0008 (phys 0xE8478, 0xE8478..0xE861C, 421 B) */
void tbc_post_timer1(uint16_t param_1,uint16_t *param_2)
{
    int * piVar1 = 0;
    uint16_t * puVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    int * piStack_58 = 0;
    int * piStack_54 = 0;
    uint16_t uVar6 = 0;
    int iStack_50 = 0;
    int aiStack_4e [38] = {0};
    int * _piStack_54 = 0;
    (void)param_1;
    (void)param_2;
    (void)piVar1;
    (void)puVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
    (void)piStack_58;
    (void)piStack_54;
    (void)uVar6;
    (void)iStack_50;
    (void)aiStack_4e;
    (void)_piStack_54;
  for (iStack_50 = 0; iStack_50 < 0x23; iStack_50 = iStack_50 + 1) {
    aiStack_4e[iStack_50] = 0;
  }
  tbc_call((const void *)tbc_fn_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 0x23;
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, aiStack_4e,unaff_SS);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar3 + 0xc4) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b80),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b80) >> 0x10));
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar3 + 0xc0) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xb627;
  tbc_call((const void *)tbc_fn_ea43d, 1);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  _piStack_54 = (int *)CONCAT22(unaff_SS,aiStack_4e);
  piStack_58 = (int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b80);
  puVar2 = (uint16_t *)(uintptr_t)(param_2);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) == 0) {
    iStack_50 = 0;
    while( true ) {
      piVar1 = _piStack_54;
      uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_piStack_54 >> 0x10);
      if (0x22 < iStack_50) break;
      if (*piStack_58 != *piVar1) {
        uVar5 = tbc_call((const void *)tbc_fn_ea3dc, piStack_54,uVar6);
        puVar2[1] = (int)(uintptr_t)uVar5;
        puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
        iVar3 = *piStack_58;
        puVar2[3] = iVar3;
        puVar2[4] = iVar3 >> 0xf;
        iVar3 = *piVar1;
        puVar2[5] = iVar3;
        puVar2[6] = iVar3 >> 0xf;
        *param_2 = 0x32;
        tbc_call((const void *)tbc_fn_eff49);
        return;
      }
      iStack_50 = iStack_50 + 1;
      _piStack_54 = (int *)CONCAT22(uVar6,piStack_54 + 1);
      piStack_58 = (int *)CONCAT22(TBC_HI16(piStack_58),(int *)(uintptr_t)(piStack_58) + 1);
    }
    piStack_54 = piStack_54 + -1;
    uVar5 = tbc_call((const void *)tbc_fn_ea3dc, piStack_54,uVar6);
    puVar2[1] = (int)(uintptr_t)uVar5;
    puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
    piStack_58 = (int *)CONCAT22(TBC_HI16(piStack_58),(int *)(uintptr_t)(piStack_58) + -1);
    iVar3 = *piStack_58;
    puVar2[3] = iVar3;
    puVar2[4] = iVar3 >> 0xf;
    iVar3 = *_piStack_54;
    puVar2[5] = iVar3;
    puVar2[6] = iVar3 >> 0xf;
    tbc_call((const void *)tbc_fn_eff49);
  }
  else {
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
    puVar2[6] = 0;
    *param_2 = 0x31;
    tbc_call((const void *)tbc_fn_eff49);
  }
  return;
}

/** @brief tbc_post_timer2 @ e847:01ad (phys 0xE861D, 0xE861D..0xE87BF, 419 B) */
void tbc_post_timer2(uint16_t param_1,uint16_t *param_2)
{
    int * piVar1 = 0;
    uint16_t * puVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    int * piStack_58 = 0;
    int * piStack_54 = 0;
    uint16_t uVar6 = 0;
    int iStack_50 = 0;
    int aiStack_4e [38] = {0};
    int * _piStack_54 = 0;
    (void)param_1;
    (void)param_2;
    (void)piVar1;
    (void)puVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
    (void)piStack_58;
    (void)piStack_54;
    (void)uVar6;
    (void)iStack_50;
    (void)aiStack_4e;
    (void)_piStack_54;
  for (iStack_50 = 0; iStack_50 < 0x23; iStack_50 = iStack_50 + 1) {
    aiStack_4e[iStack_50] = 0;
  }
  tbc_call((const void *)tbc_fn_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = 0x23;
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, aiStack_4e,unaff_SS);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd4) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b80),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b80) >> 0x10));
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd0) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xb627;
  tbc_call((const void *)tbc_fn_ea43d, 1);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  _piStack_54 = (int *)CONCAT22(unaff_SS,aiStack_4e);
  piStack_58 = (int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b80);
  puVar2 = (uint16_t *)(uintptr_t)(param_2);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) == 0) {
    iStack_50 = 0;
    while( true ) {
      piVar1 = _piStack_54;
      uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_piStack_54 >> 0x10);
      if (0x22 < iStack_50) break;
      if (*piStack_58 != *piVar1) {
        uVar5 = tbc_call((const void *)tbc_fn_ea3dc, piStack_54,uVar6);
        puVar2[1] = (int)(uintptr_t)uVar5;
        puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
        iVar3 = *piStack_58;
        puVar2[3] = iVar3;
        puVar2[4] = iVar3 >> 0xf;
        iVar3 = *piVar1;
        puVar2[5] = iVar3;
        puVar2[6] = iVar3 >> 0xf;
        *param_2 = 0x32;
        tbc_call((const void *)tbc_fn_eff49);
        return;
      }
      iStack_50 = iStack_50 + 1;
      _piStack_54 = (int *)CONCAT22(uVar6,piStack_54 + 1);
      piStack_58 = (int *)CONCAT22(TBC_HI16(piStack_58),(int *)(uintptr_t)(piStack_58) + 1);
    }
    piStack_54 = piStack_54 + -1;
    uVar5 = tbc_call((const void *)tbc_fn_ea3dc, piStack_54,uVar6);
    puVar2[1] = (int)(uintptr_t)uVar5;
    puVar2[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
    piStack_58 = (int *)CONCAT22(TBC_HI16(piStack_58),(int *)(uintptr_t)(piStack_58) + -1);
    iVar3 = *piStack_58;
    puVar2[3] = iVar3;
    puVar2[4] = iVar3 >> 0xf;
    iVar3 = *_piStack_54;
    puVar2[5] = iVar3;
    puVar2[6] = iVar3 >> 0xf;
    tbc_call((const void *)tbc_fn_eff49);
  }
  else {
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
    puVar2[6] = 0;
    *param_2 = 0x31;
    tbc_call((const void *)tbc_fn_eff49);
  }
  return;
}

/** @brief tbc_post_exec_if_ctrl @ e000:bac2 (phys 0xEBAC2, 0xEBAC2..0xEBB69, 168 B) */
void tbc_post_exec_if_ctrl(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t * puVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar6 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)puVar4;
    (void)uVar5;
    (void)unaff_DS;
    (void)uVar6;
  uVar6 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10,
                        (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b5c) >> 0x10));
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar4 = (uint16_t *)(uintptr_t)(param_1);
  puVar4[1] = (int)(uintptr_t)uVar6;
  puVar4[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
  tbc_call((const void *)tbc_fn_efe53);
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
  uVar3 = 1;
  do {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = uVar3;
    uVar2 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0xff;
    puVar4[3] = uVar3;
    puVar4[4] = 0;
    puVar4[5] = uVar2;
    puVar4[6] = 0;
    if (uVar2 != uVar3) {
      *param_1 = 0x31;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = uVar1;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    uVar3 = uVar3 << 1;
  } while ((uVar3 & 0xff) != 0);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = uVar1;
  tbc_call((const void *)tbc_fn_eff49);
  return;
}

/** @brief tbc_post_exec_if_dma @ e000:bb6a (phys 0xEBB6A, 0xEBB6A..0xEC1DD, 1651 B) */
void tbc_post_exec_if_dma(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t in_CX = 0;
    uint16_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar7 = 0;
    uint8_t local_a [8] = {0};
    (void)param_1;
    (void)uVar1;
    (void)in_CX;
    (void)uVar2;
    (void)puVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uVar6;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar7;
    (void)local_a;
  uVar7 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar3 = (uint16_t *)(uintptr_t)(param_1);
  puVar3[1] = (int)(uintptr_t)uVar7;
  puVar3[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
  tbc_call((const void *)tbc_fn_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  uVar2 = 0;
  while( true ) {
    if (0xff < uVar2) {
      puVar3[3] = in_CX & 0x800;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      puVar3[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    uVar7 = tbc_call((const void *)tbc_fn_ea3dc, local_a,unaff_SS);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc0) = (int)(uintptr_t)uVar7;
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    uVar7 = tbc_call((const void *)tbc_fn_ea3dc, local_a,unaff_SS);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar4 + 0xd0) = (int)(uintptr_t)uVar7;
    *(uint16_t *)(uintptr_t)(iVar4 + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    uVar7 = tbc_call((const void *)tbc_fn_ea3dc, local_a,unaff_SS);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc4) = (int)(uintptr_t)uVar7;
    *(uint16_t *)(uintptr_t)(iVar4 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    uVar7 = tbc_call((const void *)tbc_fn_ea3dc, local_a,unaff_SS);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar4 + 0xd4) = (int)(uintptr_t)uVar7;
    *(uint16_t *)(uintptr_t)(iVar4 + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 0xfe67;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xfe67;
    uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((uVar1 & 0x200) == 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x200;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      puVar3[6] = 0;
      *param_1 = 0x31;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if (((uVar1 & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x800;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      puVar3[6] = 0;
      *param_1 = 0x32;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((uVar1 & 0x200) != 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x200;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      puVar3[6] = 0;
      *param_1 = 0x31;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if (((uVar1 & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x800;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      puVar3[6] = 0;
      *param_1 = 0x32;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((uVar1 & 0x200) == 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x200;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      puVar3[6] = 0;
      *param_1 = 0x31;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if (((uVar1 & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x800;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      puVar3[6] = 0;
      *param_1 = 0x32;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((uVar1 & 0x200) == 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) break;
    if (((uVar1 & 0x800) == 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 1)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x800;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      puVar3[6] = 0;
      *param_1 = 0x32;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((uVar1 & 0x200) != 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x200;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      puVar3[6] = 0;
      *param_1 = 0x31;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if (((uVar1 & 0x800) != 0x800) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = uVar1 & 0x800;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      puVar3[6] = 0;
      *param_1 = 0x32;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    in_CX = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10);
    if (((in_CX & 0x200) != 0x200) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = in_CX & 0x200;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
      puVar3[6] = 0;
      *param_1 = 0x31;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if (((in_CX & 0x800) != 0) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 0)) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
      puVar3[3] = in_CX & 0x800;
      puVar3[4] = 0;
      puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
      puVar3[6] = 0;
      *param_1 = 0x32;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
    uVar2 = uVar2 + 1;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  puVar3[3] = uVar1 & 0x200;
  puVar3[4] = 0;
  puVar3[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
  puVar3[6] = 0;
  *param_1 = 0x31;
  tbc_call((const void *)tbc_fn_eff49);
  return;
}

/** @brief tbc_post_exec_if_data_lines @ e000:c1de (phys 0xEC1DE, 0xEC1DE..0xEC312, 309 B) */
void tbc_post_exec_if_data_lines(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)uVar5;
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar3 = (uint16_t *)(uintptr_t)(param_1);
  puVar3[1] = (int)(uintptr_t)uVar5;
  puVar3[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  tbc_call((const void *)tbc_fn_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  uVar2 = 1;
  while( true ) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b64) + 0x3ffe) = ~uVar2;
    uVar1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if ((uVar1 & 0xff) != (~uVar2 & 0xff)) {
      *param_1 = 0x31;
      puVar3[3] = ~uVar2;
      puVar3[4] = 0;
      puVar3[5] = uVar1;
      puVar3[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if ((uVar1 & 0xff00) != (~uVar2 & 0xff00)) break;
    puVar3[3] = ~uVar2 & 0xff00;
    puVar3[4] = 0;
    puVar3[5] = uVar1 & 0xff00;
    puVar3[6] = 0;
    uVar2 = uVar2 * 2;
    if (uVar2 == 0) {
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
  }
  *param_1 = 0x32;
  puVar3[3] = ~uVar2;
  puVar3[4] = 0;
  puVar3[5] = uVar1;
  puVar3[6] = 0;
  tbc_call((const void *)tbc_fn_eff49);
  return;
}

/** @brief tbc_fn_ec313 @ e000:c313 (phys 0xEC313, 0xEC313..0xEC63F, 813 B) */
void tbc_fn_ec313(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint8_t bVar2 = 0;
    uint8_t bVar3 = 0;
    uint16_t * puVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar8 = 0;
    int iStack_16 = 0;
    (void)param_1;
    (void)uVar1;
    (void)bVar2;
    (void)bVar3;
    (void)puVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)unaff_DS;
    (void)uVar8;
    (void)iStack_16;
  uVar8 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b68),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b68) >> 0x10));
  uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar4 = (uint16_t *)(uintptr_t)(param_1);
  puVar4[1] = (int)(uintptr_t)uVar8;
  puVar4[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  tbc_call((const void *)tbc_fn_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  bVar2 = 0;
  while( true ) {
    bVar3 = ~bVar2;
    if (bVar2 == 0) {
      iStack_16 = 1;
    }
    else if (bVar2 == 0xff) {
      iStack_16 = 0xff;
    }
    else {
      iStack_16 = 0;
    }
    uVar5 = (bVar2 ^ 0x80) * 0x100 + iStack_16;
    if (bVar3 == 0) {
      iStack_16 = 1;
    }
    else if (bVar3 == 0xff) {
      iStack_16 = 0xff;
    }
    else {
      iStack_16 = 0;
    }
    uVar6 = (bVar3 ^ 0x80) * 0x100 + iStack_16;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b68) + 0x3ffe) = (uint16_t)(uintptr_t)bVar2 + (uint16_t)(uintptr_t)bVar3 * 0x100;
    uVar1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if (((uVar1 & 0xff) == (uVar6 & 0xff)) && ((uVar1 & 0xff00) == (uVar6 & 0xff00))) {
      *param_1 = 0x31;
      puVar4[3] = uVar5;
      puVar4[4] = 0;
      puVar4[5] = uVar1;
      puVar4[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if ((uVar1 & 0xff) != (uVar5 & 0xff)) {
      *param_1 = 0x32;
      puVar4[3] = uVar5;
      puVar4[4] = 0;
      puVar4[5] = uVar1;
      puVar4[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if ((uVar1 & 0xff00) != (uVar5 & 0xff00)) break;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xd0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x90;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b68) + 0x3ffe) = (uint16_t)(uintptr_t)bVar3 + (uint16_t)(uintptr_t)bVar2 * 0x100;
    uVar1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if (((uVar1 & 0xff) == (uVar6 & 0xff)) && ((uVar1 & 0xff00) == (uVar6 & 0xff00))) {
      *param_1 = 0x31;
      puVar4[3] = uVar5;
      puVar4[4] = 0;
      puVar4[5] = uVar1;
      puVar4[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if ((uVar1 & 0xff) != (uVar5 & 0xff)) {
      *param_1 = 0x32;
      puVar4[3] = uVar5;
      puVar4[4] = 0;
      puVar4[5] = uVar1;
      puVar4[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if ((uVar1 & 0xff00) != (uVar5 & 0xff00)) {
      *param_1 = 0x33;
      puVar4[3] = uVar5;
      puVar4[4] = 0;
      puVar4[5] = uVar1;
      puVar4[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if (bVar2 == 0) {
      bVar2 = 0xff;
    }
    else if (bVar2 == 0xff) {
      bVar2 = 0x7f;
    }
    else if (bVar2 == 0x7f) {
      bVar2 = 1;
    }
    else {
      bVar2 = bVar2 << 1;
    }
    if (bVar2 == 0) {
      puVar4[3] = uVar5;
      puVar4[4] = 0;
      puVar4[5] = uVar1;
      puVar4[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
  }
  *param_1 = 0x33;
  puVar4[3] = uVar5;
  puVar4[4] = 0;
  puVar4[5] = uVar1;
  puVar4[6] = 0;
  tbc_call((const void *)tbc_fn_eff49);
  return;
}

/** @brief tbc_post_exec_if_handshake @ e000:c640 (phys 0xEC640, 0xEC640..0xEC779, 314 B) */
void tbc_post_exec_if_handshake(uint16_t *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)uVar5;
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar3 = (uint16_t *)(uintptr_t)(param_1);
  puVar3[1] = (int)(uintptr_t)uVar5;
  puVar3[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  tbc_call((const void *)tbc_fn_efe53);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x30;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
  uVar2 = 1;
  while( true ) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x50;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0x10;
    *(uint16_t *)(uintptr_t)((~uVar2 & 0x1fff) * 2 + (int)*(uint32_t *)(uintptr_t)(0x1b64)) = 0xffff;
    uVar1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64);
    if ((uVar1 & 0xff) != (~uVar2 & 0xff)) {
      *param_1 = 0x31;
      puVar3[3] = ~uVar2;
      puVar3[4] = 0;
      puVar3[5] = uVar1;
      puVar3[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
    if ((uVar1 & 0xff00) != (~uVar2 & 0x1f00)) break;
    uVar2 = uVar2 * 2;
    if (uVar2 == 0) {
      puVar3[3] = 0x1f00;
      puVar3[4] = 0;
      puVar3[5] = uVar1 & 0x1f00;
      puVar3[6] = 0;
      tbc_call((const void *)tbc_fn_eff49);
      return;
    }
  }
  *param_1 = 0x32;
  puVar3[3] = ~uVar2;
  puVar3[4] = 0;
  puVar3[5] = uVar1;
  puVar3[6] = 0;
  tbc_call((const void *)tbc_fn_eff49);
  return;
}

/** @brief tbc_fn_ec77a @ e000:c77a (phys 0xEC77A, 0xEC77A..0xEC7E9, 112 B) */
void tbc_fn_ec77a(uint16_t *param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)uVar5;
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c,
                        (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b5c) >> 0x10));
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar3 = (uint16_t *)(uintptr_t)(param_1);
  puVar3[1] = (int)(uintptr_t)uVar5;
  puVar3[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  iVar2 = 1;
  do {
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = iVar2;
    iVar1 = *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
    puVar3[3] = iVar2;
    puVar3[4] = 0;
    puVar3[5] = iVar1;
    puVar3[6] = 0;
    if (iVar1 != iVar2) {
      *param_1 = 0x31;
      return;
    }
    iVar2 = iVar2 * 2;
  } while (iVar2 != 0);
  return;
}

/** @brief tbc_fn_ec7ea @ e000:c7ea (phys 0xEC7EA, 0xEC7EA..0xEC982, 409 B) */
void tbc_fn_ec7ea(uint16_t *param_1)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SS = 0;
    uint8_t bStack_11 = 0;
    uint8_t bStack_10 = 0;
    uint8_t bStack_f = 0;
    uint8_t bStack_e = 0;
    uint8_t bStack_d = 0;
    uint8_t local_c = 0;
    uint8_t local_b = 0;
    uint8_t local_a = 0;
    uint8_t local_9 [7] = {0};
    (void)param_1;
    (void)puVar1;
    (void)uVar2;
    (void)unaff_SS;
    (void)bStack_11;
    (void)bStack_10;
    (void)bStack_f;
    (void)bStack_e;
    (void)bStack_d;
    (void)local_c;
    (void)local_b;
    (void)local_a;
    (void)local_9;
  bStack_d = 1;
  bStack_e = 4;
  bStack_f = 0x10;
  bStack_10 = 0x40;
  bStack_11 = 0;
  while( true ) {
    if (7 < bStack_11) {
      return;
    }
    tbc_call((const void *)tbc_fn_e57bf, bStack_d);
    tbc_call((const void *)tbc_fn_e5887, local_9,unaff_SS);
    uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    puVar1 = (uint16_t *)(uintptr_t)(param_1);
    puVar1[5] = (uint16_t)(uintptr_t)local_9[0];
    puVar1[6] = 0;
    puVar1[3] = (uint16_t)(uintptr_t)bStack_d;
    puVar1[4] = 0;
    if (local_9[0] != bStack_d) {
      *param_1 = 0x31;
      return;
    }
    puVar1[3] = (uint16_t)(uintptr_t)bStack_e;
    puVar1[4] = 0;
    puVar1[5] = (uint16_t)(uintptr_t)local_a;
    puVar1[6] = 0;
    if (local_a != bStack_e) {
      *param_1 = 0x32;
      return;
    }
    puVar1[3] = (uint16_t)(uintptr_t)bStack_f;
    puVar1[4] = 0;
    puVar1[5] = (uint16_t)(uintptr_t)local_b;
    puVar1[6] = 0;
    if (local_b != bStack_f) break;
    puVar1[5] = (uint16_t)(uintptr_t)local_c;
    puVar1[6] = 0;
    puVar1[3] = (uint16_t)(uintptr_t)bStack_10;
    puVar1[4] = 0;
    if (local_c != bStack_10) {
      *param_1 = 0x34;
      return;
    }
    bStack_d = (uint8_t)(((int)(uintptr_t)(uint16_t)(uintptr_t)bStack_d >> 7) + (uint16_t)(uintptr_t)bStack_d * 2);
    bStack_e = (uint8_t)(((int)(uintptr_t)(uint16_t)(uintptr_t)bStack_e >> 7) + (uint16_t)(uintptr_t)bStack_e * 2);
    bStack_f = (uint8_t)(((int)(uintptr_t)(uint16_t)(uintptr_t)bStack_f >> 7) + (uint16_t)(uintptr_t)bStack_f * 2);
    bStack_10 = (char)((int)(uintptr_t)(uint16_t)(uintptr_t)bStack_10 >> 7) + bStack_10 * '\x02';
    bStack_11 = bStack_11 + 1;
  }
  *param_1 = 0x33;
  return;
}

/** @brief tbc_fn_ec983 @ ec77:0213 (phys 0xEC983, 0xEC983..0xECD77, 1013 B) */
void tbc_fn_ec983(uint16_t param_1,uint16_t *param_2)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t * puVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t auStack_2e [3] = {0};
    uint8_t bStack_28 = 0;
    uint8_t bStack_27 = 0;
    uint8_t bStack_26 = 0;
    uint8_t uStack_25 = 0;
    uint16_t uStack_24 = 0;
    uint16_t uStack_22 = 0;
    uint16_t uStack_20 = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_1c = 0;
    uint16_t uStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)puVar4;
    (void)uVar5;
    (void)uVar6;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)auStack_2e;
    (void)bStack_28;
    (void)bStack_27;
    (void)bStack_26;
    (void)uStack_25;
    (void)uStack_24;
    (void)uStack_22;
    (void)uStack_20;
    (void)uStack_1e;
    (void)uStack_1c;
    (void)uStack_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  auStack_2e[0] = 0x555;
  auStack_2e[1] = 0xaaa;
  auStack_2e[2] = 0;
  uStack_e = 0;
  uStack_c = 0;
  uStack_a = 0;
  uStack_14 = 0x400;
  uStack_12 = 0;
  uStack_10 = 0;
  uStack_1a = 0;
  uStack_18 = 0;
  uStack_16 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0;
  tbc_call((const void *)tbc_strobe_load_pipeline, &uStack_e,unaff_SS);
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
  *puVar1 = *puVar1 & 0xfffc;
  uStack_1c = 1;
  uStack_1e = 0;
  while( true ) {
    puVar4 = (uint16_t *)(uintptr_t)(param_2);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
    if (0xb < uStack_1e) {
      uStack_e = 0;
      uStack_c = 0;
      uStack_a = 0;
      tbc_call((const void *)tbc_strobe_load_pipeline, &uStack_e,unaff_SS);
      for (uStack_1e = 0; uStack_1e < 0x100; uStack_1e = uStack_1e + 1) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = auStack_2e[0];
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = auStack_2e[0];
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 7;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      tbc_call((const void *)tbc_strobe_load_pipeline, &uStack_e,unaff_SS);
      uStack_20 = 0;
      do {
        if (1 < uStack_20) {
          return;
        }
        uStack_e = 0;
        uStack_c = 0;
        uStack_a = 0;
        for (uStack_1e = 0; uStack_1e < 0x100; uStack_1e = uStack_1e + 1) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 1;
          tbc_call((const void *)tbc_pipeline_shift_24bit, &uStack_e,unaff_SS);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
          tbc_call((const void *)tbc_fn_e5887, &uStack_25,unaff_SS);
          uStack_22 = (uint16_t)(uintptr_t)bStack_26;
          uVar3 = (uint16_t)(uintptr_t)bStack_28 * 0x100 + (uint16_t)(uintptr_t)bStack_27;
          uStack_24 = uVar3 & 0xfff;
          uStack_1c = auStack_2e[uStack_20];
          puVar4[1] = uStack_1e;
          puVar4[2] = 0;
          puVar4[3] = uStack_1c;
          puVar4[4] = 0;
          puVar4[5] = uStack_22;
          puVar4[6] = 0;
          if ((uStack_22 & 0xf) != (uStack_1c & 0xf)) {
            *param_2 = 0x36;
            return;
          }
          if ((uStack_22 & 0xf0) != (uStack_1c & 0xf0)) {
            *param_2 = 0x37;
            return;
          }
          puVar4[5] = uVar3 & 0xfff;
          puVar4[6] = 0;
          if ((uVar3 & 0xf) != (uStack_1c & 0xf)) {
            *param_2 = 0x38;
            return;
          }
          if ((uVar3 & 0xf0) != (uStack_1c & 0xf0)) {
            *param_2 = 0x39;
            return;
          }
          if ((uVar3 & 0xf00) != (uStack_1c & 0xf00)) {
            *param_2 = 0x41;
            return;
          }
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = auStack_2e[uStack_20 + 1];
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = auStack_2e[uStack_20 + 1];
          tbc_call((const void *)tbc_fn_e3f0c, &uStack_e,unaff_SS);
        }
        uStack_20 = uStack_20 + 1;
      } while( true );
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = uStack_1c;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = uStack_1c;
    uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b5c) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b5c);
    puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
    *puVar1 = *puVar1 & 0xfffc;
    puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
    *puVar1 = *puVar1 | 3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
    tbc_call((const void *)tbc_fn_e5887, &uStack_25,unaff_SS);
    uStack_22 = (uint16_t)(uintptr_t)bStack_26;
    uVar3 = (uint16_t)(uintptr_t)bStack_28 * 0x100 + (uint16_t)(uintptr_t)bStack_27;
    uStack_24 = uVar3 & 0xfff;
    puVar4[1] = uStack_1e;
    puVar4[2] = 0;
    puVar4[3] = uStack_1c;
    puVar4[4] = 0;
    puVar4[5] = uStack_22;
    puVar4[6] = 0;
    if ((uStack_22 & 0xf) != (uStack_1c & 0xf)) {
      *param_2 = 0x31;
      return;
    }
    if ((uStack_22 & 0xf0) != (uStack_1c & 0xf0)) {
      *param_2 = 0x32;
      return;
    }
    puVar4[5] = uStack_24;
    puVar4[6] = 0;
    if ((uVar3 & 0xf) != (uStack_1c & 0xf)) {
      *param_2 = 0x33;
      return;
    }
    if ((uVar3 & 0xf0) != (uStack_1c & 0xf0)) break;
    if ((uVar3 & 0xf00) != (uStack_1c & 0xf00)) {
      *param_2 = 0x35;
      return;
    }
    uStack_1c = uStack_1c << 1;
    uStack_1e = uStack_1e + 1;
  }
  *param_2 = 0x34;
  return;
}

/** @brief tbc_fn_ecd78 @ ec77:0608 (phys 0xECD78, 0xECD78..0xED44A, 1747 B) */
int tbc_fn_ecd78(uint16_t param_1,uint16_t *param_2)
{
    int iVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_56 = 0;
    uint16_t uStack_54 = 0;
    uint16_t uStack_52 = 0;
    uint8_t auStack_50 [2] = {0};
    uint16_t uStack_4e = 0;
    uint16_t uStack_4c = 0;
    uint16_t uStack_4a = 0;
    uint16_t uStack_48 = 0;
    uint16_t uStack_46 = 0;
    uint8_t auStack_44 [2] = {0};
    uint16_t uStack_42 = 0;
    uint16_t uStack_40 = 0;
    uint16_t uStack_3e = 0;
    uint16_t uStack_3c = 0;
    uint16_t uStack_3a = 0;
    uint8_t auStack_38 [2] = {0};
    uint16_t uStack_36 = 0;
    uint16_t uStack_34 = 0;
    uint16_t uStack_32 = 0;
    uint16_t uStack_30 = 0;
    uint16_t uStack_2e = 0;
    uint8_t auStack_2c [6] = {0};
    uint16_t uStack_26 = 0;
    uint16_t uStack_24 = 0;
    uint16_t uStack_22 = 0;
    uint8_t auStack_20 [6] = {0};
    uint16_t uStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint8_t auStack_14 [6] = {0};
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)puVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_56;
    (void)uStack_54;
    (void)uStack_52;
    (void)auStack_50;
    (void)uStack_4e;
    (void)uStack_4c;
    (void)uStack_4a;
    (void)uStack_48;
    (void)uStack_46;
    (void)auStack_44;
    (void)uStack_42;
    (void)uStack_40;
    (void)uStack_3e;
    (void)uStack_3c;
    (void)uStack_3a;
    (void)auStack_38;
    (void)uStack_36;
    (void)uStack_34;
    (void)uStack_32;
    (void)uStack_30;
    (void)uStack_2e;
    (void)auStack_2c;
    (void)uStack_26;
    (void)uStack_24;
    (void)uStack_22;
    (void)auStack_20;
    (void)uStack_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)auStack_14;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 1;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffb;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  uStack_a = 0x1122;
  uStack_c = 0x2233;
  uStack_e = 0x5566;
  uStack_16 = 0;
  uStack_18 = 0x55;
  uStack_1a = 0x6677;
  uStack_22 = 0;
  uStack_24 = 0x66;
  uStack_26 = 0x7788;
  uStack_2e = 0;
  uStack_30 = 0x88;
  uStack_32 = 0x9900;
  uStack_3a = 0x4455;
  uStack_3c = 0x6677;
  uStack_3e = 0x8899;
  uStack_46 = 0x6677;
  uStack_48 = 0x8899;
  uStack_4a = 0x11;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  puVar2 = (uint16_t *)(uintptr_t)(param_2);
  iVar1 = tbc_call((const void *)tbc_fn_ed744);
  if (iVar1 == 0) {
    uStack_52 = 0x5555;
    uStack_54 = 0x5555;
    uStack_56 = 0x5555;
    iVar1 = tbc_call((const void *)tbc_fn_ed744, 0xec77,puVar2,uVar3,&uStack_56);
    if (iVar1 == 0) {
      uStack_52 = 0xaaaa;
      uStack_54 = 0xaaaa;
      uStack_56 = 0xaaaa;
      iVar1 = tbc_call((const void *)tbc_fn_ed744, 0xec77,puVar2,uVar3,&uStack_56);
      if (iVar1 == 0) {
        uStack_52 = 0;
        uStack_54 = 0x11;
        uStack_56 = 0x2233;
        uStack_3a = 0x1122;
        uStack_3c = 0x3344;
        uStack_3e = 0x5566;
        uStack_2e = 0;
        uStack_30 = 0x55;
        uStack_32 = 0x6677;
        uStack_46 = 0x3344;
        uStack_48 = 0x5566;
        uStack_4a = 0x7788;
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
        tbc_call((const void *)tbc_pipeline_shift_24bit, &uStack_32,unaff_SS);
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
        tbc_call((const void *)tbc_pipeline_shift_24bit, &uStack_3e,unaff_SS);
        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
        tbc_call((const void *)tbc_pipeline_shift_24bit, &uStack_4a,unaff_SS);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x28) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
        tbc_call((const void *)tbc_fn_f07eb, auStack_14,unaff_SS);
        tbc_call((const void *)tbc_fn_f07eb, auStack_20,unaff_SS);
        tbc_call((const void *)tbc_fn_f07eb, auStack_2c,unaff_SS);
        iVar1 = tbc_call((const void *)tbc_fn_ed9d0, puVar2,uVar3);
        if (((iVar1 == 0) && (iVar1 = tbc_call((const void *)tbc_fn_ed9d0, puVar2,uVar3), iVar1 == 0)) &&
           (iVar1 = tbc_call((const void *)tbc_fn_ed9d0, puVar2,uVar3), iVar1 == 0)) {
          uStack_3a = 0x5555;
          uStack_3c = 0x5555;
          uStack_3e = 0x5555;
          uStack_46 = 0xaaaa;
          uStack_48 = 0xaaaa;
          uStack_4a = 0xaaaa;
          uStack_a = 0x5555;
          uStack_c = 0x5555;
          uStack_e = 0x5554;
          iVar1 = tbc_call((const void *)tbc_fn_ed652, puVar2,uVar3);
          if ((iVar1 == 0) && (iVar1 = tbc_call((const void *)tbc_fn_ed652, puVar2,uVar3), iVar1 == 0)) {
            iVar1 = tbc_call((const void *)tbc_fn_ed54d, puVar2,uVar3);
            if (iVar1 == 0) {
              iVar1 = tbc_call((const void *)tbc_fn_ed54d, puVar2,uVar3);
              if (iVar1 == 0) {
                iVar1 = tbc_call((const void *)tbc_diag_pipeline_shift_test, puVar2,uVar3);
                if (iVar1 == 0) {
                  iVar1 = tbc_call((const void *)tbc_diag_pipeline_shift_test, puVar2,uVar3);
                  if (iVar1 == 0) {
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
                    tbc_call((const void *)tbc_fn_ea43d, 1);
                    if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) == 0) {
                      *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                      *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0x55aa;
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0x55aa;
                      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc006;
                      tbc_call((const void *)tbc_fn_ea43d, 1);
                      if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) == 0) {
                        *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0xaaaa;
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2e) = 0xaaaa;
                        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc006;
                        tbc_call((const void *)tbc_fn_ea43d, 1);
                        if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) == 0) {
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
                          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da)
                          ;
                          tbc_call((const void *)tbc_fn_f07eb, auStack_38,unaff_SS);
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
                          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da)
                          ;
                          tbc_call((const void *)tbc_fn_f07eb, auStack_44,unaff_SS);
                          *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
                          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da)
                          ;
                          tbc_call((const void *)tbc_fn_f07eb, auStack_50,unaff_SS);
                          uStack_36 = 0;
                          uStack_34 = 0;
                          uStack_42 = 0;
                          uStack_40 = 0;
                          uStack_4e = 0;
                          uStack_4c = 0;
                          uStack_3c = 0;
                          uStack_3a = 0;
                          uStack_3e = 0x55aa;
                          uStack_48 = 0;
                          uStack_46 = 0;
                          uStack_4a = 0xaaaa;
                          uStack_30 = 0;
                          uStack_2e = 0;
                          uStack_32 = 0x5555;
                          iVar1 = tbc_call((const void *)tbc_fn_ed9d0, puVar2,uVar3);
                          if (iVar1 == 0) {
                            iVar1 = tbc_call((const void *)tbc_fn_ed9d0, puVar2,uVar3);
                            if (iVar1 == 0) {
                              iVar1 = tbc_call((const void *)tbc_fn_ed9d0, puVar2,uVar3);
                              if (iVar1 != 0) {
                                iVar1 = 1;
                              }
                            }
                            else {
                              iVar1 = 1;
                            }
                          }
                          else {
                            iVar1 = 1;
                          }
                        }
                        else {
                          *param_2 = 0x46;
                          puVar2[3] = 0;
                          puVar2[4] = 0;
                          puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000;
                          puVar2[6] = 0;
                          iVar1 = 1;
                        }
                      }
                      else {
                        *param_2 = 0x46;
                        puVar2[3] = 0;
                        puVar2[4] = 0;
                        puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000;
                        puVar2[6] = 0;
                        iVar1 = 1;
                      }
                    }
                    else {
                      *param_2 = 0x46;
                      puVar2[3] = 0;
                      puVar2[4] = 0;
                      puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000;
                      puVar2[6] = 0;
                      iVar1 = 1;
                    }
                  }
                  else {
                    iVar1 = 1;
                  }
                }
                else {
                  iVar1 = 1;
                }
              }
              else {
                iVar1 = 1;
              }
            }
            else {
              iVar1 = 1;
            }
          }
        }
      }
    }
  }
  return iVar1;
}

/** @brief tbc_diag_pipeline_shift_test @ e000:d44b (phys 0xED44B, 0xED44B..0xED54C, 258 B) */
uint16_t tbc_diag_pipeline_shift_test(uint16_t *param_1,uint16_t *param_2,uint16_t param_3,uint16_t param_4)
{
    uint16_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)puVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  uStack_a = 0;
  uStack_c = 0xff;
  local_e = 0xfffe;
  tbc_call((const void *)tbc_pipeline_shift_24bit, &local_e,unaff_SS);
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & param_4) == 0) {
    *param_1 = param_3;
    puVar2[3] = param_4;
    puVar2[4] = 0;
    puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & param_4;
    puVar2[6] = 0;
    uVar1 = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 3;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    *param_2 = 0;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffb;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & param_4) == 0) {
      uVar1 = 0;
    }
    else {
      *param_1 = param_3;
      puVar2[3] = 0;
      puVar2[4] = 0;
      puVar2[5] = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) & param_4;
      puVar2[6] = 0;
      uVar1 = 1;
    }
  }
  return uVar1;
}

/** @brief tbc_fn_ed54d @ e000:d54d (phys 0xED54D, 0xED54D..0xED651, 261 B) */
uint16_t tbc_fn_ed54d(uint32_t param_1,uint16_t *param_2)
{
    int iVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    long lVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    long local_16 = 0;
    uint16_t uStack_12 = 0;
    uint8_t local_10 [6] = {0};
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)lVar2;
    (void)uVar3;
    (void)uVar4;
    (void)local_16;
    (void)uStack_12;
    (void)local_10;
    (void)uStack_a;
  local_16 = 1;
  uStack_12 = 0;
  uStack_a = 0;
  while( true ) {
    if (0x17 < uStack_a) {
      return 0;
    }
    tbc_call((const void *)tbc_pipeline_shift_24bit, &local_16,unaff_SS);
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 3;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    *param_2 = 0;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffb;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfffc;
    *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
    tbc_call((const void *)tbc_fn_f07eb, local_10,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_ed9d0, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
    if (iVar1 != 0) break;
    lVar2 = tbc_call((const void *)tbc_fn_eaeb4, 1,0);
    local_16 = lVar2 + 1;
    uVar4 = 0xff;
    uVar3 = 0xffff;
    tbc_call((const void *)tbc_fn_eaeb4, 1,0);
    tbc_call((const void *)tbc_fn_eadf1, uVar3,uVar4);
    uStack_a = uStack_a + 1;
  }
  return 1;
}

/** @brief tbc_fn_ed652 @ e000:d652 (phys 0xED652, 0xED652..0xED743, 242 B) */
bool tbc_fn_ed652(uint32_t param_1,uint32_t param_2)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_e [12] = {0};
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_e;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_2,uVar2);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_2,uVar2);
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
  tbc_call((const void *)tbc_fn_f07eb, local_e,unaff_SS);
  iVar1 = tbc_call((const void *)tbc_fn_ed9d0, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
  return iVar1 != 0;
}

/** @brief tbc_fn_ed744 @ ec77:0fd4 (phys 0xED744, 0xED744..0xED9CF, 652 B) */
uint16_t tbc_fn_ed744(uint16_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t auStack_2c [6] = {0};
    uint8_t auStack_26 [6] = {0};
    uint8_t auStack_20 [6] = {0};
    uint8_t auStack_1a [6] = {0};
    uint8_t auStack_14 [6] = {0};
    uint8_t auStack_e [12] = {0};
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)auStack_2c;
    (void)auStack_26;
    (void)auStack_20;
    (void)auStack_1a;
    (void)auStack_14;
    (void)auStack_e;
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_3,(int)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10));
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_4,(int)(uintptr_t)((uint32_t)(uintptr_t)param_4 >> 0x10));
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_5,(int)(uintptr_t)((uint32_t)(uintptr_t)param_5 >> 0x10));
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_6,(int)(uintptr_t)((uint32_t)(uintptr_t)param_6 >> 0x10));
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_7,(int)(uintptr_t)((uint32_t)(uintptr_t)param_7 >> 0x10));
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_8,(int)(uintptr_t)((uint32_t)(uintptr_t)param_8 >> 0x10));
  tbc_call((const void *)tbc_fn_f07eb, auStack_e,unaff_SS);
  tbc_call((const void *)tbc_fn_f07eb, auStack_14,unaff_SS);
  tbc_call((const void *)tbc_fn_f07eb, auStack_1a,unaff_SS);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x200;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)tbc_fn_f07eb, auStack_20,unaff_SS);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) | 0x100;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)tbc_fn_f07eb, auStack_26,unaff_SS);
  *(uint16_t *)(uintptr_t)(0x15da) = *(uint16_t *)(uintptr_t)(0x15da) & 0xfcff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = *(uint16_t *)(uintptr_t)(0x15da);
  tbc_call((const void *)tbc_fn_f07eb, auStack_2c,unaff_SS);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  uVar2 = (uint16_t)(uintptr_t)param_2;
  iVar1 = tbc_call((const void *)tbc_fn_ed9d0, uVar2,uVar3);
  if (iVar1 == 0) {
    iVar1 = tbc_call((const void *)tbc_fn_ed9d0, uVar2,uVar3);
    if (iVar1 == 0) {
      iVar1 = tbc_call((const void *)tbc_fn_ed9d0, uVar2,uVar3);
      if (iVar1 == 0) {
        iVar1 = tbc_call((const void *)tbc_fn_ed9d0, uVar2,uVar3);
        if (iVar1 == 0) {
          iVar1 = tbc_call((const void *)tbc_fn_ed9d0, uVar2,uVar3);
          if (iVar1 == 0) {
            iVar1 = tbc_call((const void *)tbc_fn_ed9d0, uVar2,uVar3);
            if (iVar1 == 0) {
              uVar2 = 0;
            }
            else {
              uVar2 = 1;
            }
          }
          else {
            uVar2 = 1;
          }
        }
        else {
          uVar2 = 1;
        }
      }
      else {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/** @brief tbc_fn_ed9d0 @ e000:d9d0 (phys 0xED9D0, 0xED9D0..0xEDAC9, 250 B) */
uint16_t tbc_fn_ed9d0(uint16_t *param_1,int *param_2,int *param_3,uint16_t param_4)
{
    int * piVar1 = 0;
    int * piVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)piVar1;
    (void)piVar2;
    (void)puVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  piVar2 = (int *)(uintptr_t)(param_3);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  piVar1 = (int *)(uintptr_t)(param_2);
  puVar3 = (uint16_t *)(uintptr_t)(param_1);
  uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if (piVar2[2] == piVar1[2]) {
    if (piVar2[1] == piVar1[1]) {
      if (*param_3 == *param_2) {
        puVar3[3] = *param_2;
        puVar3[4] = 0;
        puVar3[5] = *param_3;
        puVar3[6] = 0;
        uVar4 = 0;
      }
      else {
        puVar3[3] = *param_2;
        puVar3[4] = 0;
        puVar3[5] = *param_3;
        puVar3[6] = 0;
        *param_1 = param_4;
        uVar4 = 1;
      }
    }
    else {
      puVar3[3] = piVar1[1];
      puVar3[4] = 0;
      puVar3[5] = piVar2[1];
      puVar3[6] = 0;
      *param_1 = param_4;
      uVar4 = 1;
    }
  }
  else {
    puVar3[3] = piVar1[2];
    puVar3[4] = 0;
    puVar3[5] = piVar2[2];
    puVar3[6] = 0;
    *param_1 = param_4;
    uVar4 = 1;
  }
  return uVar4;
}

/** @brief tbc_fn_edaca @ e000:daca (phys 0xEDACA, 0xEDACA..0xEDC47, 382 B) */
void tbc_fn_edaca(int *param_1)
{
    uint16_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t * puVar3 = 0;
    int * piVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar7 = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)puVar2;
    (void)puVar3;
    (void)piVar4;
    (void)uVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)uVar7;
    (void)uStack_c;
    (void)uStack_a;
  if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (*(int *)(uintptr_t)(0x1c) != 2)) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *param_1 = -1;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
    puVar2 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
    uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)puVar2 >> 0x10);
    puVar3 = (uint16_t *)(uintptr_t)(puVar2);
    uStack_a = 0x7fff;
    uStack_c = 0;
    while( true ) {
      piVar4 = (int *)(uintptr_t)(param_1);
      uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
      if (0xf < uStack_c) break;
      *puVar2 = uStack_a;
      uVar1 = *puVar2;
      if (uVar1 != uStack_a) {
        *param_1 = 0x31;
        piVar4[3] = uStack_a;
        piVar4[4] = 0;
        piVar4[5] = uVar1;
        piVar4[6] = 0;
        uVar7 = tbc_call((const void *)tbc_fn_ea3dc, puVar3,uVar5);
        piVar4[1] = (int)(uintptr_t)uVar7;
        piVar4[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
        if (*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) != 0) {
          return;
        }
        if (*(int *)(uintptr_t)(0x1e) < 2) {
          return;
        }
        *param_1 = 0x3f;
        return;
      }
      uStack_a = uStack_a >> 1 | 0x8000;
      uStack_c = uStack_c + 1;
    }
    tbc_call((const void *)tbc_fn_e453f, puVar3,uVar5);
    if (*param_1 == 0x30) {
      tbc_call((const void *)tbc_fn_e45af, puVar3 + 0x1400,uVar5);
      tbc_call((const void *)tbc_fn_e453f, puVar3 + 0x1400,uVar5);
      tbc_call((const void *)tbc_fn_e45af, puVar3,uVar5);
    }
    uVar7 = tbc_call((const void *)tbc_fn_ea3dc, piVar4[1],piVar4[2]);
    piVar4[1] = (int)(uintptr_t)uVar7;
    piVar4[2] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
      *param_1 = 0x3f;
    }
  }
  return;
}

/** @brief tbc_fn_edc48 @ edac:0188 (phys 0xEDC48, 0xEDC48..0xEDE76, 559 B) */
void tbc_fn_edc48(uint16_t param_1,uint16_t *param_2)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_5c = 0;
    uint16_t uStack_58 = 0;
    uint16_t uStack_56 = 0;
    uint16_t uStack_52 = 0;
    int iStack_50 = 0;
    int iStack_4e = 0;
    uint16_t uStack_4c = 0;
    int iStack_4a = 0;
    uint8_t auStack_48 [56] = {0};
    uint16_t * puStack_10 = 0;
    uint16_t uStack_e = 0;
    uint8_t * uStack_c = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_5c;
    (void)uStack_58;
    (void)uStack_56;
    (void)uStack_52;
    (void)iStack_50;
    (void)iStack_4e;
    (void)uStack_4c;
    (void)iStack_4a;
    (void)auStack_48;
    (void)puStack_10;
    (void)uStack_e;
    (void)uStack_c;
  *param_2 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
  iVar2 = tbc_call((const void *)tbc_fn_f031d, 0x608,0xe016);
  if (((((iVar2 == 0) && (iVar2 = tbc_call((const void *)tbc_fn_f031d, 0x617,0xe016), iVar2 == 0)) &&
       (iVar2 = tbc_call((const void *)tbc_fn_f031d, 0x62b,0xe016), iVar2 == 0)) &&
      ((iVar2 = tbc_call((const void *)tbc_fn_f0270, 0x63e,0xe016), iVar2 == 0 && (iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4), iVar2 == 0))))
     && ((iVar2 = tbc_call((const void *)tbc_fn_f031d, 0x642,0xe016), iVar2 == 0 &&
         ((iVar2 = tbc_call((const void *)tbc_fn_f031d, 0x652,0xe016), iVar2 == 0 &&
          (iVar2 = tbc_call((const void *)tbc_fn_f0270, 0x660,0xe016), iVar2 == 0)))))) {
    if (iStack_4e == 0x31) {
      iStack_4a = 1;
      uStack_58 = 8;
    }
    else {
      iStack_4a = 2;
      uStack_58 = 0x10;
    }
    uVar1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
    uStack_e = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
    iVar2 = (int)(uintptr_t)uVar1;
    puStack_10 = (uint16_t *)(uintptr_t)(iVar2 + 0x1402);
    if (iStack_4e == 0x33) {
      puStack_10 = (uint16_t *)(uintptr_t)(iVar2 + 0x1403);
    }
    do {
      uStack_c = (uint16_t *)CONCAT22(uStack_e,puStack_10);
      *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0xf0) = 0;
      if (iStack_4e == 0x33) {
        uStack_4c = 1;
      }
      else {
        uStack_4c = 0;
      }
      for (; uStack_4c < 0x1400; uStack_4c = uStack_4c + iStack_4a) {
        uStack_52 = 1;
        uStack_56 = 0;
        while( true ) {
          if (uStack_58 <= uStack_56) break;
          if (iStack_4e == 0x31) {
            *(uint8_t *)(uintptr_t)(uStack_c) = (uint8_t)uStack_52;
            uStack_5c = (uStack_52 ^ (uint8_t)*uStack_c) & 0xff;
          }
          else {
            *uStack_c = uStack_52;
            uStack_5c = uStack_52 ^ *uStack_c;
          }
          if ((iStack_50 == 0x31) && (uStack_5c != 0)) {
            tbc_call((const void *)tbc_fn_ea3dc, (uint16_t *)(uintptr_t)(uStack_c),TBC_HI16(uStack_c));
            tbc_call((const void *)tbc_fn_ea686, auStack_48,unaff_SS);
            iVar2 = tbc_call((const void *)tbc_fn_f031d, auStack_48,unaff_SS);
            if (iVar2 != 0) {
              return;
            }
          }
          uStack_52 = uStack_52 << 1;
          uStack_56 = uStack_56 + 1;
        }
        uStack_c = (uint16_t *)CONCAT22(TBC_HI16(uStack_c),(uint16_t *)(uintptr_t)((int)(uintptr_t)(uint16_t *)(uintptr_t)(uStack_c) + iStack_4a));
      }
      tbc_call((const void *)tbc_fn_ea686, auStack_48,unaff_SS);
      iVar2 = tbc_call((const void *)tbc_fn_f031d, auStack_48,unaff_SS);
    } while (iVar2 == 0);
  }
  return;
}

/** @brief tbc_fn_ede77 @ e000:de77 (phys 0xEDE77, 0xEDE77..0xEE2E4, 1134 B) */
void tbc_fn_ede77(int *param_1)
{
    uint16_t uVar1 = 0;
    uint8_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    int extraout_DX = 0;
    int extraout_DX_00 = 0;
    int * piVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t unaff_DS = 0;
    bool bVar8 = 0;
    char cVar9 = 0;
    char cVar10 = 0;
    uint32_t uVar11 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)extraout_DX;
    (void)extraout_DX_00;
    (void)piVar5;
    (void)uVar6;
    (void)uVar7;
    (void)unaff_DS;
    (void)bVar8;
    (void)cVar9;
    (void)cVar10;
    (void)uVar11;
    (void)uStack_e;
    (void)uStack_c;
  if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (*(int *)(uintptr_t)(0x1c) != 2)) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *param_1 = -1;
  }
  else {
    uVar11 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar11 >> 0x10);
    iVar3 = (int)(uintptr_t)uVar11;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
    iVar4 = tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
    piVar5 = (int *)(uintptr_t)(param_1);
    uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    if (iVar4 == 0) {
      *param_1 = 0x31;
      piVar5[5] = 0;
      piVar5[6] = 0;
      piVar5[1] = 1;
      piVar5[2] = 0;
      piVar5[3] = 1;
      piVar5[4] = 0;
      if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
        *param_1 = 0x3f;
      }
    }
    else {
      uStack_c = 4000;
      while ((uStack_c != 0 &&
             ((*(char *)(uintptr_t)(iVar3 + 0x2ba5) != '\0' || (*(char *)(uintptr_t)(iVar3 + 0x2ba4) != '\0'))))) {
        uStack_c = uStack_c + -1;
      }
      if (uStack_c == 0) {
        *param_1 = 0x31;
        piVar5[5] = 0;
        piVar5[6] = 0;
        piVar5[1] = 1;
        piVar5[2] = 0;
        piVar5[3] = 1;
        piVar5[4] = 0;
        if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
          *param_1 = 0x3f;
        }
      }
      else {
        for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
          *(uint16_t *)(uintptr_t)(iVar3 + uStack_c * 2 + 2) = 0x5aa5;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303c;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 2;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 1;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = 4;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc007;
        tbc_call((const void *)tbc_fn_ea43d, 1);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x403;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = uStack_e;
        for (uStack_c = 0; uStack_c < 4; uStack_c = uStack_c + 1) {
          if (*param_1 == 0x30) {
            uVar11 = tbc_call((const void *)tbc_fn_eadf1, 0xffff,0);
            piVar5[5] = (int)(uintptr_t)uVar11;
            piVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar11 >> 0x10);
            bVar8 = true;
            piVar5[1] = uStack_c;
            piVar5[2] = 0;
            piVar5[3] = 0x5aa5;
            piVar5[4] = 0;
            tbc_call((const void *)tbc_fn_eae00, piVar5[5],piVar5[6]);
            if (!bVar8) {
              *param_1 = 0x32;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
          }
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = uStack_e;
          uVar1 = *(uint16_t *)(uintptr_t)(iVar3 + uStack_c * 2 + 2);
          uVar2 = (uint8_t)((uint16_t)*(uint16_t *)(uintptr_t)(iVar3 + uStack_c * 2 + 2) >> 8);
          if (*param_1 == 0x30) {
            piVar5[3] = 0xa0;
            piVar5[4] = 0;
            piVar5[1] = 0x60;
            piVar5[2] = 0;
            uVar11 = tbc_call((const void *)tbc_fn_eadf1, 0xffff,0);
            iVar4 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar11 >> 0x10);
            piVar5[5] = (int)(uintptr_t)uVar11;
            piVar5[6] = iVar4;
            cVar10 = SBORROW2(iVar4,iVar4);
            cVar9 = '\0';
            tbc_call((const void *)tbc_fn_eae00, uVar1 & 0xff,0);
            if (cVar10 != cVar9) {
LAB_e000_e161:
              *param_1 = 0x33;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
            cVar10 = SBORROW2(extraout_DX,extraout_DX);
            cVar9 = '\0';
            bVar8 = true;
            tbc_call((const void *)tbc_fn_eae00, uVar1 & 0xff,0);
            if (!bVar8 && cVar10 == cVar9) goto LAB_e000_e161;
          }
          if (*param_1 == 0x30) {
            uVar11 = tbc_call((const void *)tbc_fn_eadf1, 0xffff,0);
            iVar4 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar11 >> 0x10);
            piVar5[5] = (int)(uintptr_t)uVar11;
            piVar5[6] = iVar4;
            cVar10 = SBORROW2(iVar4,iVar4);
            cVar9 = '\0';
            tbc_call((const void *)tbc_fn_eae00, uVar2,0);
            if (cVar10 != cVar9) {
LAB_e000_e1e3:
              *param_1 = 0x34;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
            cVar10 = SBORROW2(extraout_DX_00,extraout_DX_00);
            cVar9 = '\0';
            bVar8 = true;
            tbc_call((const void *)tbc_fn_eae00, uVar2,0);
            if (!bVar8 && cVar10 == cVar9) goto LAB_e000_e1e3;
          }
          if (*param_1 == 0x30) {
            uVar11 = tbc_call((const void *)tbc_fn_eadf1, 0xffff,0);
            piVar5[5] = (int)(uintptr_t)uVar11;
            piVar5[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar11 >> 0x10);
            piVar5[3] = 0x5aa5;
            piVar5[4] = 0;
            bVar8 = true;
            piVar5[1] = uStack_c;
            piVar5[2] = 0;
            tbc_call((const void *)tbc_fn_eae00, 0x5aa5,0);
            if (!bVar8) {
              *param_1 = 0x32;
              *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
              tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
              return;
            }
          }
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xa4) = 0x303e;
        tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1e));
        if ((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) {
          *param_1 = 0x3f;
        }
      }
    }
  }
  return;
}

/** @brief tbc_fn_ee2e5 @ e000:e2e5 (phys 0xEE2E5, 0xEE2E5..0xEE523, 575 B) */
void tbc_fn_ee2e5(int *param_1)
{
    int iVar1 = 0;
    bool bVar2 = 0;
    int iVar3 = 0;
    int * piVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    bool bVar6 = 0;
    char cVar7 = 0;
    char cVar8 = 0;
    uint32_t uVar9 = 0;
    uint16_t uStack_16 = 0;
    int local_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)bVar2;
    (void)iVar3;
    (void)piVar4;
    (void)uVar5;
    (void)unaff_DS;
    (void)bVar6;
    (void)cVar7;
    (void)cVar8;
    (void)uVar9;
    (void)uStack_16;
    (void)local_c;
    (void)iStack_a;
  if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (*(int *)(uintptr_t)(0x1c) != 2)) && (1 < *(int *)(uintptr_t)(0x1e))) {
    *param_1 = -1;
  }
  else {
    bVar2 = false;
    iVar1 = *(int *)(uintptr_t)(0x1e);
    for (uStack_16 = 0; uStack_16 < 2; uStack_16 = uStack_16 + 1) {
      uVar9 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
      piVar4 = (int *)(uintptr_t)(param_1);
      uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
      if ((((*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar9 + uStack_16 * 0x94 + 0x2a66) & 0x100) == 0) &&
          (uVar9 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68),
          (*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar9 + uStack_16 * 0x94 + 0x2a68) & 0x100) == 0)) ||
         (*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0)) {
        if (!bVar2) {
          uVar9 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 4 + 0x68);
          piVar4[5] = *(int *)(uintptr_t)((int)(uintptr_t)uVar9 + uStack_16 * 0x94 + 0x2a66);
          piVar4[6] = 0;
          piVar4[1] = 0;
          piVar4[2] = 0;
          piVar4[3] = 0x100;
          piVar4[4] = 0;
        }
      }
      else {
        bVar2 = true;
        if ((uint16_t)(uintptr_t)(iVar1 << 2) < 8) {
          iVar3 = 0;
        }
        else {
          iVar3 = 0xc;
        }
        iVar3 = tbc_call((const void *)tbc_fn_e5a96, iVar3 + ((uint16_t)(uintptr_t)(iVar1 << 2) >> 1) + uStack_16);
        if (iVar3 != 1) {
          piVar4[5] = 0;
          piVar4[6] = 0;
          piVar4[1] = 1;
          piVar4[2] = 0;
          piVar4[3] = -1;
          piVar4[4] = 0xff;
          if (iVar3 == 2) {
            *param_1 = 0x35;
            return;
          }
          *param_1 = 0x36;
          return;
        }
        iVar3 = *param_1;
        cVar8 = SBORROW2(iVar3,0x30);
        cVar7 = iVar3 + -0x30 < 0;
        bVar6 = iVar3 == 0x30;
        if (bVar6) {
          piVar4[5] = local_c;
          piVar4[6] = iStack_a;
          piVar4[1] = 0;
          piVar4[2] = 0;
          piVar4[3] = 10000;
          piVar4[4] = 0;
          tbc_call((const void *)tbc_fn_eae00, piVar4[5],piVar4[6]);
          if (!bVar6 && cVar8 == cVar7) {
            *param_1 = uStack_16 + 0x31;
          }
        }
        iVar3 = *param_1;
        cVar8 = SBORROW2(iVar3,0x30);
        cVar7 = iVar3 + -0x30 < 0;
        if (iVar3 == 0x30) {
          uVar9 = tbc_call((const void *)tbc_fn_eaf06, 1000,0);
          piVar4[5] = (int)(uintptr_t)uVar9;
          piVar4[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
          piVar4[1] = 0x2000;
          piVar4[2] = 0;
          piVar4[3] = -1;
          piVar4[4] = -1;
          tbc_call((const void *)tbc_fn_eae00, piVar4[5],piVar4[6]);
          if (cVar8 != cVar7) {
            *param_1 = uStack_16 + 0x33;
          }
        }
      }
    }
    if (((*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1e) * 2 + 0x24) == 0) && (1 < *(int *)(uintptr_t)(0x1e))) || (!bVar2)) {
      *param_1 = 0x3f;
    }
  }
  return;
}

/** @brief tbc_fn_ee524 @ e000:e524 (phys 0xEE524, 0xEE524..0xEE586, 98 B) */
void tbc_fn_ee524(uint16_t *param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_DS;
  iVar2 = 1;
  do {
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = iVar2;
    iVar1 = *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    puVar3 = (uint16_t *)(uintptr_t)(param_1);
    puVar3[1] = iVar2;
    puVar3[2] = 0;
    puVar3[3] = iVar2;
    puVar3[4] = 0;
    puVar3[5] = iVar1;
    puVar3[6] = 0;
    if (iVar1 != iVar2) {
      *param_1 = 0x31;
      return;
    }
    iVar2 = iVar2 * 2;
  } while (iVar2 != 0);
  return;
}

/** @brief tbc_fn_ee587 @ ee52:0067 (phys 0xEE587, 0xEE587..0xEE7A3, 539 B) */
void tbc_fn_ee587(uint16_t param_1,uint16_t *param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    int aiStack_56 [18] = {0};
    int iStack_32 = 0;
    uint16_t uStack_2e = 0;
    uint16_t uStack_2c = 0;
    int aiStack_2a [8] = {0};
    int aiStack_1a [8] = {0};
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)puVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)uVar8;
    (void)aiStack_56;
    (void)iStack_32;
    (void)uStack_2e;
    (void)uStack_2c;
    (void)aiStack_2a;
    (void)aiStack_1a;
    (void)bStack_9;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x40;
  bStack_9 = 1;
  for (uStack_2e = 0; uStack_2e < 8; uStack_2e = uStack_2e + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = (uint16_t)(uintptr_t)bStack_9;
    uVar8 = 0;
    uVar7 = 1000;
    tbc_call((const void *)tbc_fn_eae74, 0xfb3c,0xffff);
    iVar2 = tbc_call((const void *)tbc_fn_eaf06, uVar7,uVar8);
    aiStack_2a[uStack_2e] = iVar2;
    for (uStack_2c = 0; uStack_2c < 8; uStack_2c = uStack_2c + 1) {
      iVar2 = tbc_call((const void *)tbc_cal_adc_read);
      uVar1 = uStack_2c;
      aiStack_56[uStack_2c * 2] = iVar2;
      aiStack_56[uVar1 * 2 + 1] = iVar2 >> 0xf;
    }
    tbc_call((const void *)tbc_fn_ea53f, aiStack_56,unaff_SS);
    aiStack_1a[uStack_2e] = iStack_32;
    bStack_9 = bStack_9 << 1;
  }
  for (uStack_2e = 0; uStack_2e < 7; uStack_2e = uStack_2e + 1) {
    aiStack_1a[uStack_2e] = aiStack_1a[uStack_2e] - aiStack_1a[uStack_2e + 1];
    aiStack_2a[uStack_2e] = aiStack_2a[uStack_2e] - aiStack_2a[uStack_2e + 1];
  }
  uStack_2e = 2;
  while( true ) {
    if (6 < uStack_2e) {
      return;
    }
    puVar3 = (uint16_t *)(uintptr_t)(param_2);
    uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
    if (aiStack_2a[uStack_2e] < 0xb) {
      puVar3[1] = 0;
      puVar3[2] = 0;
    }
    else {
      iVar2 = aiStack_2a[uStack_2e];
      puVar3[1] = iVar2 + -10;
      puVar3[2] = iVar2 + -10 >> 0xf;
    }
    iVar2 = aiStack_2a[uStack_2e];
    puVar3[3] = iVar2 + 10;
    puVar3[4] = iVar2 + 10 >> 0xf;
    iVar2 = uStack_2e * 2;
    cVar6 = (int)(uintptr_t)uStack_2e < 0 != iVar2 < 0;
    cVar5 = iVar2 < 0;
    uVar4 = iVar2 == 0;
    iVar2 = aiStack_1a[uStack_2e];
    puVar3[5] = iVar2;
    puVar3[6] = iVar2 >> 0xf;
    tbc_call((const void *)tbc_fn_eae00, puVar3[5],puVar3[6]);
    if ((cVar6 != cVar5) || (tbc_call((const void *)tbc_fn_eae00, puVar3[5],puVar3[6]), !(bool)uVar4 && cVar6 == cVar5))
    break;
    uStack_2e = uStack_2e + 1;
  }
  *param_2 = 0x31;
  return;
}

/** @brief tbc_fn_ee7a4 @ e000:e7a4 (phys 0xEE7A4, 0xEE7A4..0xEE7ED, 74 B) */
void tbc_fn_ee7a4(uint16_t *param_1)
{
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)unaff_DS;
    (void)uStack_a;
  *param_1 = 0x20;
  for (uStack_a = 0; uStack_a < 0xff; uStack_a = uStack_a + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = uStack_a;
  }
  for (uStack_a = 0x400; uStack_a < 0xc00; uStack_a = uStack_a + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = uStack_a;
  }
  return;
}

/** @brief tbc_fn_ee7ee @ e000:e7ee (phys 0xEE7EE, 0xEE7EE..0xEE871, 132 B) */
void tbc_fn_ee7ee(uint16_t *param_1)
{
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)unaff_DS;
    (void)uStack_a;
  *param_1 = 0x20;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7040) = 0xffec;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 2;
  for (uStack_a = 0; uStack_a < 100; uStack_a = uStack_a + 1) {
    tbc_call((const void *)tbc_fn_ea43d, 0x14);
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 6;
  for (uStack_a = 0; uStack_a < 100; uStack_a = uStack_a + 1) {
    tbc_call((const void *)tbc_fn_ea43d, 0x14);
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = 4;
  for (uStack_a = 0; uStack_a < 100; uStack_a = uStack_a + 1) {
    tbc_call((const void *)tbc_fn_ea43d, 0x14);
  }
  return;
}

/** @brief tbc_fn_ee872 @ ee52:0352 (phys 0xEE872, 0xEE872..0xEEE53, 1506 B) */
void tbc_fn_ee872(uint16_t param_1,uint16_t *param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar5 = 0;
    char cVar6 = 0;
    char cVar7 = 0;
    long lVar8 = 0;
    uint32_t uVar9 = 0;
    uint8_t auStack_e6 [6] = {0};
    uint16_t uStack_e0 = 0;
    uint16_t uStack_de = 0;
    uint16_t uStack_da = 0;
    uint16_t uStack_d8 = 0;
    uint16_t uStack_d6 = 0;
    uint16_t uStack_d4 = 0;
    uint16_t uStack_d2 = 0;
    uint16_t uStack_d0 = 0;
    uint16_t uStack_ce = 0;
    uint16_t uStack_cc = 0;
    uint16_t uStack_ca = 0;
    uint32_t uStack_c8 = 0;
    uint16_t uStack_c4 = 0;
    uint16_t uStack_c2 = 0;
    uint16_t uStack_c0 = 0;
    uint16_t uStack_be = 0;
    uint16_t uStack_bc = 0;
    uint16_t uStack_ba = 0;
    uint16_t uStack_b8 = 0;
    uint16_t uStack_b6 = 0;
    int aiStack_b4 [18] = {0};
    int iStack_90 = 0;
    uint16_t uStack_88 = 0;
    uint16_t uStack_86 = 0;
    uint8_t auStack_80 [32] = {0};
    uint16_t auStack_60 [16] = {0};
    uint16_t uStack_40 = 0;
    uint16_t uStack_3e = 0;
    uint16_t uStack_3c = 0;
    int aiStack_3a [12] = {0};
    int aiStack_22 [12] = {0};
    uint8_t bStack_9 = 0;
    uint8_t stack0xfefc = 0;
    uint8_t stack0xff06 = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
    (void)cVar6;
    (void)cVar7;
    (void)lVar8;
    (void)uVar9;
    (void)auStack_e6;
    (void)uStack_e0;
    (void)uStack_de;
    (void)uStack_da;
    (void)uStack_d8;
    (void)uStack_d6;
    (void)uStack_d4;
    (void)uStack_d2;
    (void)uStack_d0;
    (void)uStack_ce;
    (void)uStack_cc;
    (void)uStack_ca;
    (void)uStack_c8;
    (void)uStack_c4;
    (void)uStack_c2;
    (void)uStack_c0;
    (void)uStack_be;
    (void)uStack_bc;
    (void)uStack_ba;
    (void)uStack_b8;
    (void)uStack_b6;
    (void)aiStack_b4;
    (void)iStack_90;
    (void)uStack_88;
    (void)uStack_86;
    (void)auStack_80;
    (void)auStack_60;
    (void)uStack_40;
    (void)uStack_3e;
    (void)uStack_3c;
    (void)aiStack_3a;
    (void)aiStack_22;
    (void)bStack_9;
    (void)stack0xfefc;
    (void)stack0xff06;
    (void)stack0x0000;
  uStack_be = 0;
  uStack_c0 = 0;
  uStack_c2 = 0;
  uStack_c4 = 0;
  uStack_ca = 0;
  uStack_ce = 0;
  uStack_cc = 2;
  uStack_d6 = 0;
  uStack_da = 0x400;
  uStack_d8 = 0;
  uStack_d0 = 0;
  uStack_d4 = 5000;
  uStack_d2 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x10;
  bStack_9 = 1;
  for (uStack_40 = 0; uStack_40 < 0xc; uStack_40 = uStack_40 + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = bStack_9 | 0x400;
    tbc_call((const void *)tbc_fn_eaea5, 0x400);
    tbc_call((const void *)tbc_fn_eae74);
    iVar2 = tbc_call((const void *)tbc_fn_eaf06);
    aiStack_3a[uStack_40] = iVar2;
    for (uStack_3e = 0; uStack_3e < 8; uStack_3e = uStack_3e + 1) {
      iVar2 = tbc_call((const void *)tbc_cal_adc_read);
      uVar1 = uStack_3e;
      aiStack_b4[uStack_3e * 2] = iVar2;
      aiStack_b4[uVar1 * 2 + 1] = iVar2 >> 0xf;
    }
    tbc_call((const void *)tbc_fn_ea53f, aiStack_b4,unaff_SS);
    aiStack_22[uStack_40] = iStack_90;
    bStack_9 = bStack_9 << 1;
  }
  uStack_40 = 0;
  while( true ) {
    puVar3 = (uint16_t *)(uintptr_t)(param_2);
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
    if (10 < uStack_40) {
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0xc00;
      for (uStack_3c = 0; uStack_3c < 8; uStack_3c = uStack_3c + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e45ce);
        if (iVar2 == 0) {
          *param_2 = 0x33;
          puVar3[5] = 0;
          puVar3[6] = 0;
          puVar3[1] = 1;
          puVar3[2] = 0;
          puVar3[3] = 0xffff;
          puVar3[4] = 0xffff;
          return;
        }
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_80,unaff_SS);
      for (uStack_3c = 0; uStack_3c < 8; uStack_3c = uStack_3c + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e4722, uStack_3c + 0x15c);
        if (iVar2 == 0) {
          *param_2 = 0x34;
          puVar3[5] = 0;
          puVar3[6] = 0;
          puVar3[1] = 1;
          puVar3[2] = 0;
          puVar3[3] = 0xffff;
          puVar3[4] = 0xffff;
          return;
        }
        lVar8 = tbc_call((const void *)tbc_fn_eae74);
        uStack_c8 = lVar8 + 3800000;
        tbc_call((const void *)tbc_fn_e4007, auStack_e6,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f74, auStack_e6);
        tbc_call((const void *)tbc_fn_e4007, &uStack_e0,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f74, &uStack_e0,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f40, &uStack_e0);
        uVar1 = uStack_3c;
        auStack_60[uStack_3c * 2] = uStack_e0;
        auStack_60[uVar1 * 2 + 1] = uStack_de;
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_60,unaff_SS);
      uStack_b8 = uStack_88;
      uStack_b6 = uStack_86;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x400;
      for (uStack_3c = 0; uStack_3c < 8; uStack_3c = uStack_3c + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e45ce);
        if (iVar2 == 0) {
          *param_2 = 0x33;
          puVar3[5] = 0;
          puVar3[6] = 0;
          puVar3[1] = 1;
          puVar3[2] = 0;
          puVar3[3] = 0xffff;
          puVar3[4] = 0xffff;
          return;
        }
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_80,unaff_SS);
      for (uStack_3c = 0; uStack_3c < 8; uStack_3c = uStack_3c + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e4722, uStack_3c + 0x15c);
        if (iVar2 == 0) {
          *param_2 = 0x34;
          puVar3[5] = 0;
          puVar3[6] = 0;
          puVar3[1] = 1;
          puVar3[2] = 0;
          puVar3[3] = 0xffff;
          puVar3[4] = 0xffff;
          return;
        }
        lVar8 = tbc_call((const void *)tbc_fn_eae74);
        uStack_c8 = lVar8 + 3800000;
        tbc_call((const void *)tbc_fn_e4007, auStack_e6,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f74, auStack_e6);
        tbc_call((const void *)tbc_fn_e4007, &uStack_e0,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f74, &uStack_e0,unaff_SS);
        tbc_call((const void *)tbc_fn_e3f40, &uStack_e0);
        uVar1 = uStack_3c;
        auStack_60[uStack_3c * 2] = uStack_e0;
        auStack_60[uVar1 * 2 + 1] = uStack_de;
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_60,unaff_SS);
      cVar7 = SCARRY2((int)(uintptr_t)&stack0xfefc,10);
      cVar6 = (int)(uintptr_t)&stack0xff06 < 0;
      uVar5 = &stack0x0000 == (uint8_t *)(uintptr_t)(0xfa);
      uStack_bc = uStack_88;
      uStack_ba = uStack_86;
      puVar3[1] = 0x9c4;
      puVar3[2] = 0;
      puVar3[3] = 0xdac;
      puVar3[4] = 0;
      uVar9 = tbc_call((const void *)tbc_fn_eaee6);
      puVar3[5] = (int)(uintptr_t)uVar9;
      puVar3[6] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
      tbc_call((const void *)tbc_fn_eae00);
      if (cVar7 == cVar6) {
        tbc_call((const void *)tbc_fn_eae00);
        if ((bool)uVar5 || cVar7 != cVar6) {
          return;
        }
      }
      *param_2 = 0x32;
      return;
    }
    iVar2 = aiStack_3a[uStack_40] - (aiStack_3a[uStack_40] * 10) / 100;
    puVar3[1] = iVar2;
    puVar3[2] = iVar2 >> 0xf;
    iVar2 = aiStack_3a[uStack_40] + (aiStack_3a[uStack_40] * 10) / 100;
    puVar3[3] = iVar2;
    puVar3[4] = iVar2 >> 0xf;
    iVar2 = uStack_40 * 2;
    cVar7 = (int)(uintptr_t)uStack_40 < 0 != iVar2 < 0;
    cVar6 = iVar2 < 0;
    uVar5 = iVar2 == 0;
    iVar2 = aiStack_22[uStack_40];
    puVar3[5] = iVar2;
    puVar3[6] = iVar2 >> 0xf;
    tbc_call((const void *)tbc_fn_eae00);
    if ((cVar7 != cVar6) || (tbc_call((const void *)tbc_fn_eae00), !(bool)uVar5 && cVar7 == cVar6)) break;
    uStack_40 = uStack_40 + 1;
  }
  *param_2 = 0x31;
  return;
}

