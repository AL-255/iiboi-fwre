/**
 * @file diag_exerciser.c
 * @brief Tektronix 11801 TBC Upper ROM — Interactive Hardware Exerciser & Strobe/VCO/Trigger Diagnostics
 *
 * Reconstructed from Upper ROM (U400/U410):
 *   - 0xE45C0..0xE608F (E45C): Strobe/VCO frequency & delay measurement engine
 *     (E45CE, E4722), 24-bit pipeline serial shift diagnostic (E57BF),
 *     pipeline loader (E595B), and 10-bit Cal ADC readback (E5A48)
 *   - 0xE6EB0..0xE732F (E6EB): Trigger source/slope/coupling/attenuation/level
 *     exerciser control and head-select routing
 *   - 0xE87C0..0xEA3D0 (E87C / E8B5 / E900..E9F4 / EA35): Interactive Exerciser
 *     menu loops (mode == 2):
 *       * VCO Coarse/Fine/Temp-Comp DAC & VCO Power menu
 *       * Strobe Pipeline menu (Initial Dot Delay, Dot Delay, Holdoff, Strobes,
 *         Dummy Strobes, Holdoff Arm, Lead/Trail)
 *       * Trigger menu (Internal TDR / External / Delay Line 1-2 / Mainframe /
 *         Freerun / Head; Slope, Coupling, Atten x1/x10, Level, Delay Adj)
 *       * Internal Clock (TDR) Rate & Drive, Between-Head Adjust, SDS Plot,
 *         Ramp DACs, Pipeline, 256-entry Correction Table (EA352), Slow/Fast
 *         Count, Arbiter Test, and Shared Memory Byte/Even/Odd Word Exerciser
 */

#include "hw_regs.h"
#include "tbc_internal.h"

extern i80186_pcb_t     *g_pcb;          /* DS:0x1B60 -> 37F0:0000 */
extern tbc_pcs0_regs_t  *g_pcs0;         /* DS:0x1B5C -> 3000:0000 */
extern volatile uint8_t *g_ram28;        /* 2800:0000 */

extern uint16_t cal_adc_read(void);      /* E5A48 */
extern void     corct_table_load_linear(void); /* EA352 */
extern void     strobe_load_pipeline(const uint16_t init_dly[3],
                                     const uint16_t dot_dly[3],
                                     uint32_t holdoff); /* E595B */

/* Exerciser Trigger Source Codes (matching string pool 0xE0C00..0xE0E50) */
typedef enum {
    EX_TRIG_INT_TDR    = 1, /* Internal Clock (TDR) */
    EX_TRIG_EXTERNAL   = 2, /* External Trigger */
    EX_TRIG_DLY_LINE_1 = 3, /* Delay Line 1 */
    EX_TRIG_DLY_LINE_2 = 4, /* Delay Line 2 */
    EX_TRIG_MAINFRAME  = 5, /* Mainframe Trigger */
    EX_TRIG_FREERUN    = 6, /* Freerun */
    EX_TRIG_HEAD       = 7, /* Trigger Head */
} ex_trig_source_t;

/* Interactive Exerciser Hardware State */
typedef struct {
    uint16_t vco_coarse_dac;             /* 0x00..0xFF -> PCS0+0x26 */
    uint16_t vco_fine_dac;               /* 0x000..0xFFF -> PCS0+0x24 */
    uint16_t trig_dly_adj_dac;           /* 0x00..0xFF -> PCS0+0x36 */
    uint16_t ramp_level_dac;             /* 0x400..0xC00 -> PCS0+0x2C */
    uint16_t trig_mux;                   /* PCS0+0x20 */
    uint16_t timebase_mode;              /* PCS0+0x22 */
    uint8_t  head_sel;                   /* 2800:7700 */
    uint16_t init_dot_delay[3];
    uint16_t dot_delay[3];
    uint32_t holdoff;
} exerciser_state_t;

/* ============================================================================
 * 1. Serial 4-Byte Pipeline Diagnostic Shifter (0xE57BF / E45C:135F)
 * ============================================================================ */

/**
 * @brief Shift 4 bytes (32 bits) into the strobe pipeline diagnostic port
 *        via PCS0+0x1C (bit 2 = clock, bit 3 = data, bits [1:0] = 2)
 */
void exerciser_shift_4bytes(uint8_t b0, uint8_t b1, uint8_t b2, uint8_t b3)
{
    uint8_t bytes[4] = { b0, b1, b2, b3 };
    uint16_t ctrl = g_pcs0->strobe_ctrl;

    g_pcs0->strobe_ctrl = (ctrl & 0xFFFCU) | 0x0002U;
    g_pcs0->strobe_ctrl = (ctrl & 0xFFF4U) | 0x0002U;

    for (uint8_t bit = 0; bit < 8U; bit++) {
        for (int i = 0; i < 4; i++) {
            uint16_t d = ((bytes[i] >> (7U - bit)) & 1U) ? 0x0008U : 0x0000U;
            g_pcs0->strobe_ctrl = (ctrl & 0xFFF0U) | d | 0x0002U;
            g_pcs0->strobe_ctrl = (ctrl & 0xFFF0U) | d | 0x0006U;
        }
    }
}

/* ============================================================================
 * 2. VCO, Trigger, and Strobe Exerciser Apply (E4722 / E6EB0 / E87C0)
 * ============================================================================ */

/**
 * @brief Apply current Exerciser DAC, Trigger Mux, Head Select, and Pipeline
 *        settings to the TBC hardware registers (E4722 / E6EB0)
 */
void exerciser_apply_hardware(const exerciser_state_t *st)
{
    g_pcs0->vco_coarse_dac   = st->vco_coarse_dac & 0x00FFU;
    g_pcs0->vco_fine_dac     = st->vco_fine_dac   & 0x0FFFU;
    g_pcs0->trig_dly_adj_dac = st->trig_dly_adj_dac;
    g_pcs0->ramp_dac_adc     = st->ramp_level_dac & 0x0FFFU;
    g_pcs0->trig_mux_ctrl    = st->trig_mux;
    g_pcs0->timebase_mode    = st->timebase_mode;
    g_ram28[TBC_RAM28_HEAD_SEL_OFF] = st->head_sel;

    strobe_load_pipeline(st->init_dot_delay, st->dot_delay, st->holdoff);
    g_pcs0->holdoff_reset = 0x0000U;
    g_pcs0->strobe_arm    = 0x0003U;
    g_pcs0->strobe_gate   = 0x0000U;
    (void)g_pcs0->strobe_gate;
}

/**
 * @brief Measure VCO / Strobe Pulse Frequency using 80186 Timers 0 & 1 (0xE45CE)
 *
 * Configures Timer 0 to count external VCO/strobe edges while Timer 1 gates
 * the measurement interval, returning the captured 16-bit pulse count.
 */
uint16_t exerciser_measure_vco_count(uint16_t gate_ticks)
{
    g_pcb->t0con  = 0x4004U; /* Halt Timer 0, external clock */
    g_pcb->t1con  = 0x4000U; /* Halt Timer 1 */
    g_pcb->t0cnt  = 0x0000U;
    g_pcb->t0cmpa = 0xFFFFU;
    g_pcb->t1cnt  = 0x0000U;
    g_pcb->t1cmpa = gate_ticks;

    g_pcb->t0con  = 0xC004U; /* Start Timer 0 (external pulses) */
    g_pcb->t1con  = 0xC000U; /* Start Timer 1 (one-shot gate) */

    while ((g_pcb->t1con & 0x0020U) == 0) { /* Wait for MC (Max Count) */
    }
    g_pcb->t0con = 0x4004U;
    return g_pcb->t0cnt;
}

/**
 * @brief SDS Plot Exerciser Sweep (E87C:0000 / 0xE87C0)
 *
 * Sweeps the 12-bit Ramp DAC across 256 points (32 codes/div horizontal,
 * 10.2 ps/div vertical per string pool 0xE1100) and samples the 10-bit
 * Calibration/Sense ADC at each code for plotting on the 11801 display.
 */
void exerciser_sds_plot_sweep(uint16_t out_samples[256])
{
    corct_table_load_linear();

    for (uint16_t i = 0; i < 256U; i++) {
        g_pcs0->ramp_dac_adc = (uint16_t)(0x0400U + (i << 3));
        out_samples[i] = cal_adc_read();
    }
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief tbc_fn_e453f @ e000:453f (phys 0xE453F, 0xE453F..0xE45AE, 111 B) */
void tbc_fn_e453f(int *param_1,int param_2,uint8_t *param_3)
{
    int * piVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    uint8_t * puVar5 = 0;
    int * piVar6 = 0;
    int * piVar7 = 0;
    int * piVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t uVar10 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)piVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)puVar5;
    (void)piVar6;
    (void)piVar7;
    (void)piVar8;
    (void)uVar9;
    (void)uVar10;
  uVar2 = 0xaaaa;
  uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  piVar6 = (int *)(uintptr_t)(param_1);
  piVar7 = piVar6;
  for (iVar3 = param_2; iVar4 = param_2, piVar8 = piVar6, iVar3 != 0; iVar3 = iVar3 + -1) {
    piVar1 = piVar7;
    piVar7 = piVar7 + 1;
    *piVar1 = -0x5556;
  }
  do {
    piVar7 = piVar8 + 1;
    puVar5 = (uint8_t *)(uintptr_t)(param_3);
    uVar10 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
    if (*piVar8 != -0x5556) goto LAB_e000_458a;
    *piVar8 = 0x5555;
    iVar4 = iVar4 + -1;
    piVar8 = piVar7;
  } while (iVar4 != 0);
  uVar2 = 0x5555;
  do {
    piVar8 = piVar6;
    piVar7 = piVar8 + 1;
    if (*piVar8 != 0x5555) goto LAB_e000_458a;
    param_2 = param_2 + -1;
    piVar6 = piVar7;
  } while (param_2 != 0);
  *param_3 = 0x30;
  *(uint16_t *)(uintptr_t)(puVar5 + 6) = 0x5555;
  *(uint16_t *)(uintptr_t)(puVar5 + 10) = 0x5555;
LAB_e000_459c:
  *(int **)(uintptr_t)(puVar5 + 2) = piVar8;
  *(uint16_t *)(uintptr_t)(puVar5 + 4) = uVar9;
  return;
LAB_e000_458a:
  piVar8 = piVar7 + -1;
  *param_3 = 0x32;
  *(uint16_t *)(uintptr_t)(puVar5 + 6) = uVar2;
  *(int *)(uintptr_t)(puVar5 + 10) = *piVar8;
  goto LAB_e000_459c;
}

/** @brief tbc_fn_e45af @ e000:45af (phys 0xE45AF, 0xE45AF..0xE45CD, 31 B) */
void tbc_fn_e45af(uint16_t *param_1,uint16_t *param_2,int param_3)
{
    uint16_t * puVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t * puVar4 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)puVar2;
    (void)puVar3;
    (void)puVar4;
  puVar3 = (uint16_t *)(uintptr_t)(param_1);
  puVar4 = (uint16_t *)(uintptr_t)(param_2);
  for (; param_3 != 0; param_3 = param_3 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  return;
}

/** @brief tbc_fn_e45ce @ e000:45ce (phys 0xE45CE, 0xE45CE..0xE4721, 340 B) */
bool tbc_fn_e45ce(uint16_t param_1,int param_2,uint16_t *param_3)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    bool bVar2 = 0;
    uint32_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)unaff_DS;
    (void)bVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0;
  if (param_2 == 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x6020;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x6030;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5c) = param_1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 0xffff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc005;
  tbc_call((const void *)tbc_fn_ea43d, 1);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xe006;
  uVar5 = 1;
  uVar4 = 0x86a0;
  tbc_call((const void *)tbc_fn_eae74, 0x80,0);
  iVar1 = tbc_call((const void *)tbc_fn_eaf06, uVar4,uVar5);
  tbc_call((const void *)tbc_fn_ea43d, iVar1 + 1);
  bVar2 = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) != 0x8000;
  if (bVar2) {
    uVar3 = tbc_call((const void *)tbc_fn_eaeb4, 8,0);
    tbc_call((const void *)tbc_fn_eadf1, 0xff,0);
    uVar3 = tbc_call((const void *)tbc_fn_eade2, uVar3);
    *param_3 = (int)(uintptr_t)uVar3;
    ((uint16_t *)(uintptr_t)(param_3))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
  }
  return bVar2;
}

/** @brief tbc_fn_e4722 @ e000:4722 (phys 0xE4722, 0xE4722..0xE4A40, 799 B) */
bool tbc_fn_e4722(int param_1,uint16_t param_2,uint16_t param_3,int param_4,int param_5, uint16_t *param_6,uint16_t param_7)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar3 = 0;
    uint8_t uVar4 = 0;
    bool bVar5 = 0;
    uint32_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t uStack_2a = 0;
    uint16_t uStack_28 = 0;
    uint16_t uStack_22 = 0;
    uint16_t uStack_20 = 0;
    uint16_t local_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar3;
    (void)uVar4;
    (void)bVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uVar8;
    (void)uVar9;
    (void)uVar10;
    (void)uStack_2a;
    (void)uStack_28;
    (void)uStack_22;
    (void)uStack_20;
    (void)local_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  if (param_4 == 5) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0xff;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0x4c;
    *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = (char)param_4;
  }
  uVar2 = (param_7 & 1) << 7;
  uStack_28 = uVar2 | 0x6022;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = uStack_28;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x5387;
  if (param_4 == 5) {
    uStack_28 = uVar2 | 0x6023;
    if (param_5 == 2) {
      uStack_2a = 0x8386;
    }
    else {
      uStack_2a = 0x4386;
    }
  }
  else {
    uStack_2a = 0x4386;
  }
  uStack_28 = uStack_28 | (param_3 & 1) << 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = param_2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 0xffff;
  local_e = 0;
  uStack_c = 0;
  uStack_a = 0;
  if ((param_4 == 5) && (param_5 == 1)) {
    uStack_12 = -param_1 & 0xfffc;
  }
  else {
    uStack_12 = param_1 * -4;
  }
  uStack_10 = 0xffff;
  local_14 = 0;
  tbc_call((const void *)tbc_strobe_load_pipeline, &local_14,unaff_SS);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uStack_2a;
  if (param_4 == 5) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = uStack_28;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = uStack_28;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
  }
  uVar10 = 0x5f5;
  uVar9 = 0xe100;
  uVar8 = 0;
  uVar7 = 0x106;
  uVar3 = 0;
  uVar4 = 1;
  tbc_call((const void *)tbc_fn_eae74, param_2,0);
  tbc_call((const void *)tbc_fn_eae74, uVar7,uVar8);
  iVar1 = tbc_call((const void *)tbc_fn_eaf06, uVar9,uVar10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
  uStack_22 = 0;
  uStack_20 = 0;
  while( true ) {
    tbc_call((const void *)tbc_fn_eaef5, 3,0);
    if (((bool)uVar3 || (bool)uVar4) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) != 0)) break;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
    bVar5 = 0xfffe < uStack_22;
    uStack_22 = uStack_22 + 1;
    uVar3 = CARRY2(uStack_20,(uint16_t)(uintptr_t)bVar5);
    uStack_20 = uStack_20 + bVar5;
    uVar4 = uStack_20 == 0;
  }
  tbc_call((const void *)tbc_fn_ea43d, iVar1 + 2);
  bVar5 = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) != 0x8000;
  uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_6 >> 0x10);
  if (bVar5) {
    uVar6 = tbc_call((const void *)tbc_fn_eaeb4, 8,0);
    tbc_call((const void *)tbc_fn_eadf1, 0xff,0);
    uVar6 = tbc_call((const void *)tbc_fn_eade2, uVar6);
    *param_6 = (int)(uintptr_t)uVar6;
    ((uint16_t *)(uintptr_t)(param_6))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
  }
  else {
    *param_6 = 0;
    ((uint16_t *)(uintptr_t)(param_6))[1] = 0;
  }
  return bVar5;
}

/** @brief tbc_fn_e4a41 @ e45c:0481 (phys 0xE4A41, 0xE4A41..0xE57BE, 3454 B) */
uint16_t tbc_fn_e4a41(uint16_t param_1,int param_2,int param_3,int param_4,uint32_t param_5)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar4 = 0;
    long lVar5 = 0;
    uint32_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uStack_f8 = 0;
    uint16_t uStack_f6 = 0;
    uint8_t auStack_f2 [6] = {0};
    uint16_t uStack_ec = 0;
    uint16_t uStack_ea = 0;
    uint16_t uStack_e6 = 0;
    uint16_t uStack_e4 = 0;
    uint16_t uStack_e2 = 0;
    uint16_t uStack_e0 = 0;
    uint16_t uStack_de = 0;
    uint16_t uStack_dc = 0;
    uint16_t uStack_da = 0;
    uint16_t uStack_d8 = 0;
    uint16_t uStack_d6 = 0;
    uint32_t uStack_d4 = 0;
    uint16_t uStack_d0 = 0;
    uint16_t uStack_ce = 0;
    uint16_t uStack_cc = 0;
    uint16_t uStack_ca = 0;
    uint16_t uStack_c8 = 0;
    int iStack_c6 = 0;
    uint16_t uStack_c4 = 0;
    int iStack_c2 = 0;
    uint16_t uStack_c0 = 0;
    int iStack_be = 0;
    uint32_t uStack_ac = 0;
    uint16_t auStack_a8 [16] = {0};
    uint16_t auStack_88 [16] = {0};
    uint16_t uStack_68 = 0;
    uint16_t uStack_66 = 0;
    int iStack_64 = 0;
    uint16_t uStack_62 = 0;
    uint16_t uStack_60 = 0;
    int iStack_5e = 0;
    int iStack_5c = 0;
    int iStack_5a = 0;
    int iStack_58 = 0;
    int iStack_56 = 0;
    uint8_t auStack_54 [20] = {0};
    uint8_t auStack_40 [62] = {0};
    uint8_t stack0xfefc = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar4;
    (void)lVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uStack_f8;
    (void)uStack_f6;
    (void)auStack_f2;
    (void)uStack_ec;
    (void)uStack_ea;
    (void)uStack_e6;
    (void)uStack_e4;
    (void)uStack_e2;
    (void)uStack_e0;
    (void)uStack_de;
    (void)uStack_dc;
    (void)uStack_da;
    (void)uStack_d8;
    (void)uStack_d6;
    (void)uStack_d4;
    (void)uStack_d0;
    (void)uStack_ce;
    (void)uStack_cc;
    (void)uStack_ca;
    (void)uStack_c8;
    (void)iStack_c6;
    (void)uStack_c4;
    (void)iStack_c2;
    (void)uStack_c0;
    (void)iStack_be;
    (void)uStack_ac;
    (void)auStack_a8;
    (void)auStack_88;
    (void)uStack_68;
    (void)uStack_66;
    (void)iStack_64;
    (void)uStack_62;
    (void)uStack_60;
    (void)iStack_5e;
    (void)iStack_5c;
    (void)iStack_5a;
    (void)iStack_58;
    (void)iStack_56;
    (void)auStack_54;
    (void)auStack_40;
    (void)stack0xfefc;
  uStack_ca = 0;
  uStack_cc = 0;
  uStack_ce = 0;
  uStack_d0 = 0;
  TBC_LO16(uStack_d4) = 0xfbc0;
  TBC_HI16(uStack_d4) = 0x39;
  uStack_d6 = 0;
  uStack_da = 0;
  uStack_d8 = 2;
  uStack_e2 = 0;
  uStack_e6 = 0x400;
  uStack_e4 = 0;
  uStack_dc = 0;
  uStack_e0 = 5000;
  uStack_de = 0;
  for (uStack_60 = 0; uStack_60 < 0x191; uStack_60 = uStack_60 + 0x32) {
    iVar2 = tbc_call((const void *)tbc_fn_f0147, 0x14);
    if (iVar2 != 0) {
      return 1;
    }
  }
  for (uStack_60 = 0; uStack_60 < 0x201; uStack_60 = uStack_60 + 0x40) {
    iVar2 = tbc_call((const void *)tbc_fn_f0147, uStack_60 + 0x14);
    if (iVar2 != 0) {
      return 1;
    }
  }
  uVar3 = (uint16_t)(uintptr_t)param_5;
  uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_5 >> 0x10);
  if (param_2 == 4) {
    tbc_call((const void *)tbc_fn_ea635, uVar3,uVar7);
  }
  else if (param_4 == 0) {
    tbc_call((const void *)tbc_fn_ea635, uVar3,uVar7);
  }
  else {
    tbc_call((const void *)tbc_fn_ea635, uVar3,uVar7);
  }
  iVar2 = tbc_call((const void *)tbc_fn_f031d);
  if (iVar2 == 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
    tbc_call((const void *)tbc_strobe_load_pipeline, &uStack_ce,unaff_SS);
    do {
      if (param_2 == 4) {
        iStack_5a = 0x10;
        iStack_5c = 0;
        uStack_66 = 0x400;
        uStack_68 = 1;
      }
      else {
        if (param_4 == 0) {
          iStack_5a = 0x100;
          iStack_5c = 0x80;
          uStack_66 = 0x400;
          uStack_68 = 1;
        }
        else {
          iStack_5a = 1;
          iStack_5c = -0x8000;
          uStack_66 = 0x800;
          uStack_68 = 4;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      iStack_5e = iStack_5c;
      for (uStack_60 = 0; uStack_60 < 0x100; uStack_60 = uStack_60 + 1) {
        if (param_2 == 4) {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = iStack_5e;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
        }
        else {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + param_2 * 0x10 + 0x7000) = iStack_5e;
        }
        uStack_c0 = 0;
        iStack_be = 0;
        for (uStack_62 = 0; uStack_62 < uStack_68; uStack_62 = uStack_62 + 1) {
          tbc_call((const void *)tbc_fn_e4722, uStack_62 + 0x15c);
          bVar4 = CARRY2(uStack_c0,uStack_c8);
          uStack_c0 = uStack_c0 + uStack_c8;
          iStack_be = iStack_be + iStack_c6 + (uint16_t)(uintptr_t)bVar4;
        }
        if (param_2 == 4) {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = iStack_5c;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
        }
        else {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + param_2 * 0x10 + 0x7000) = iStack_5c;
        }
        uStack_c4 = 0;
        iStack_c2 = 0;
        for (uStack_62 = 0; uStack_62 < uStack_68; uStack_62 = uStack_62 + 1) {
          tbc_call((const void *)tbc_fn_e4722, uStack_62 + 0x15c);
          bVar4 = CARRY2(uStack_c4,uStack_c8);
          uStack_c4 = uStack_c4 + uStack_c8;
          iStack_c2 = iStack_c2 + iStack_c6 + (uint16_t)(uintptr_t)bVar4;
        }
        if (uStack_60 == 0) {
          if (param_2 == 4) {
            iStack_58 = 0x1ae;
          }
          else {
            iStack_58 = 0x82;
          }
        }
        else {
          if (param_2 == 4) {
            tbc_call((const void *)tbc_fn_eaee6, uStack_c0,iStack_be);
            iStack_56 = tbc_call((const void *)tbc_fn_eaf06);
            iStack_56 = iStack_56 + 0x1ae;
          }
          else if (param_4 == 0) {
            tbc_call((const void *)tbc_fn_eaee6, uStack_c0,iStack_be);
            iStack_56 = tbc_call((const void *)tbc_fn_eaf06);
            iStack_56 = iStack_56 + 0x82;
          }
          else {
            tbc_call((const void *)tbc_fn_eaee6, uStack_c0,iStack_be);
            iStack_56 = tbc_call((const void *)tbc_fn_eae74);
            iStack_56 = iStack_56 + 0x82;
          }
          if (0x1e0 < iStack_56) {
            iStack_56 = 0x1e0;
          }
          if (iStack_56 < 0x50) {
            iStack_56 = 0x50;
          }
          iStack_64 = uStack_60 * 2 + 0x14;
          iVar2 = tbc_call((const void *)tbc_fn_f0147, iStack_64);
          if (iVar2 != 0) {
            return 1;
          }
          iStack_58 = iStack_56;
        }
        iStack_5c = iStack_5c + iStack_5a;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f038e);
      if (iVar2 != 0) {
        return 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      if (param_2 != 4) {
        if (param_4 == 0) {
          *(uint16_t *)(uintptr_t)(param_2 * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = 0x80;
        }
        else {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + param_2 * 0x10 + 0x7000) = 0x8000;
        }
      }
      for (uStack_62 = 0; uStack_62 < 8; uStack_62 = uStack_62 + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e45ce, 0x400);
        uVar1 = uStack_62;
        if (iVar2 == 0) {
          auStack_a8[uStack_62 * 2] = 0;
          auStack_a8[uVar1 * 2 + 1] = 0;
        }
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_a8,unaff_SS);
      for (uStack_62 = 0; bVar4 = uStack_62 == 8, uStack_62 < 8; uStack_62 = uStack_62 + 1) {
        tbc_call((const void *)tbc_fn_eae23);
        uVar1 = uStack_62;
        if (bVar4) {
          auStack_88[uStack_62 * 2] = 0;
          auStack_88[uVar1 * 2 + 1] = 0;
          uVar1 = uStack_62;
          auStack_a8[uStack_62 * 2] = 0;
          auStack_a8[uVar1 * 2 + 1] = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_e4722, uStack_62 + 0x15c);
          lVar5 = tbc_call((const void *)tbc_fn_eae74);
          uStack_d4 = lVar5 + 3800000;
          tbc_call((const void *)tbc_fn_e4007, auStack_f2,unaff_SS);
          tbc_call((const void *)tbc_fn_e3f74, auStack_f2,unaff_SS);
          tbc_call((const void *)tbc_fn_e4007, &uStack_ec,unaff_SS);
          tbc_call((const void *)tbc_fn_e3f74, &uStack_ec,unaff_SS);
          tbc_call((const void *)tbc_fn_e3f40, &uStack_ec,unaff_SS);
          uVar1 = uStack_62;
          auStack_88[uStack_62 * 2] = uStack_ec;
          auStack_88[uVar1 * 2 + 1] = uStack_ea;
          uVar1 = uStack_62;
          auStack_a8[uStack_62 * 2] = uStack_f8;
          auStack_a8[uVar1 * 2 + 1] = uStack_f6;
        }
      }
      for (uStack_62 = 0; uVar1 = uStack_62, uStack_62 < 7; uStack_62 = uStack_62 + 1) {
        uVar6 = tbc_call((const void *)tbc_fn_eaee6);
        auStack_a8[uVar1 * 2] = (int)(uintptr_t)uVar6;
        auStack_a8[uVar1 * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_88,unaff_SS);
      tbc_call((const void *)tbc_fn_ea53f, auStack_a8,unaff_SS);
      uVar6 = tbc_call((const void *)tbc_fn_eae74);
      uStack_ac = uVar6;
      uVar6 = tbc_call((const void *)tbc_fn_eaf06);
      uStack_ac = uVar6;
      tbc_call((const void *)tbc_fn_ea613, auStack_40,unaff_SS);
      bVar4 = (uint8_t *)(uintptr_t)(0xfffb) < (uint8_t *)&stack0xfefc;
      tbc_call((const void *)tbc_fn_eaef5);
      if (bVar4) {
        tbc_call((const void *)tbc_fn_eaef5);
        if (bVar4) goto LAB_e000_50f2;
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      }
      else {
LAB_e000_50f2:
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d);
      if (iVar2 != 0) {
        return 1;
      }
      tbc_call((const void *)tbc_fn_ea613, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      uVar7 = 0;
      uVar3 = 0x3333;
      tbc_call((const void *)tbc_fn_eae74, 1000,0);
      tbc_call((const void *)tbc_fn_eaf06, uVar3,uVar7);
      tbc_call((const void *)tbc_fn_eae74);
      tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      iVar2 = tbc_call((const void *)tbc_fn_f031d);
      if (iVar2 != 0) {
        return 1;
      }
      if (param_2 == 4) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      else {
        if (param_4 == 0) {
          *(uint16_t *)(uintptr_t)(param_2 * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = 0xff80;
        }
        else {
          *(uint16_t *)(uintptr_t)(param_2 * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = 0x80ff;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      for (uStack_62 = 0; uStack_62 < 8; uStack_62 = uStack_62 + 1) {
        iVar2 = tbc_call((const void *)tbc_fn_e45ce, 0x400);
        uVar1 = uStack_62;
        if (iVar2 == 0) {
          auStack_a8[uStack_62 * 2] = 0;
          auStack_a8[uVar1 * 2 + 1] = 0;
        }
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_a8,unaff_SS);
      for (uStack_62 = 0; bVar4 = uStack_62 == 8, uStack_62 < 8; uStack_62 = uStack_62 + 1) {
        tbc_call((const void *)tbc_fn_eae23);
        uVar1 = uStack_62;
        if (bVar4) {
          auStack_88[uStack_62 * 2] = 0;
          auStack_88[uVar1 * 2 + 1] = 0;
          uVar1 = uStack_62;
          auStack_a8[uStack_62 * 2] = 0;
          auStack_a8[uVar1 * 2 + 1] = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_e4722, uStack_62 + 0x15c);
          lVar5 = tbc_call((const void *)tbc_fn_eae74);
          uStack_d4 = lVar5 + 3800000;
          tbc_call((const void *)tbc_fn_e4007, auStack_f2,unaff_SS);
          tbc_call((const void *)tbc_fn_e3f74, auStack_f2,unaff_SS);
          tbc_call((const void *)tbc_fn_e4007, &uStack_ec,unaff_SS);
          tbc_call((const void *)tbc_fn_e3f74, &uStack_ec,unaff_SS);
          tbc_call((const void *)tbc_fn_e3f40, &uStack_ec,unaff_SS);
          uVar1 = uStack_62;
          auStack_88[uStack_62 * 2] = uStack_ec;
          auStack_88[uVar1 * 2 + 1] = uStack_ea;
          uVar1 = uStack_62;
          auStack_a8[uStack_62 * 2] = uStack_f8;
          auStack_a8[uVar1 * 2 + 1] = uStack_f6;
        }
      }
      for (uStack_62 = 0; uVar1 = uStack_62, uStack_62 < 7; uStack_62 = uStack_62 + 1) {
        uVar6 = tbc_call((const void *)tbc_fn_eaee6);
        auStack_a8[uVar1 * 2] = (int)(uintptr_t)uVar6;
        auStack_a8[uVar1 * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
      }
      tbc_call((const void *)tbc_fn_ea53f, auStack_88,unaff_SS);
      tbc_call((const void *)tbc_fn_ea53f, auStack_a8,unaff_SS);
      uVar6 = tbc_call((const void *)tbc_fn_eae74);
      uStack_ac = uVar6;
      uVar6 = tbc_call((const void *)tbc_fn_eaf06);
      uStack_ac = uVar6;
      tbc_call((const void *)tbc_fn_ea613, auStack_40,unaff_SS);
      bVar4 = (uint8_t *)(uintptr_t)(0xfffb) < (uint8_t *)&stack0xfefc;
      tbc_call((const void *)tbc_fn_eaef5);
      if (bVar4) {
        tbc_call((const void *)tbc_fn_eaef5);
        if (bVar4) goto LAB_e000_55b4;
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
        tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      }
      else {
LAB_e000_55b4:
        tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d);
      if (iVar2 != 0) {
        return 1;
      }
      tbc_call((const void *)tbc_fn_ea613, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      uVar7 = 0;
      uVar3 = 0x3333;
      tbc_call((const void *)tbc_fn_eae74, 1000,0);
      tbc_call((const void *)tbc_fn_eaf06, uVar3,uVar7);
      tbc_call((const void *)tbc_fn_eae74);
      tbc_call((const void *)tbc_fn_ea686, auStack_54,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
      iVar2 = tbc_call((const void *)tbc_fn_f031d);
      if (iVar2 != 0) {
        return 1;
      }
    } while (param_3 != 0);
    uVar3 = 0;
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

/** @brief tbc_fn_e57bf @ e000:57bf (phys 0xE57BF, 0xE57BF..0xE5886, 200 B) */
void tbc_fn_e57bf(uint8_t param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)unaff_DS;
    (void)uStack_a;
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 & 0xfffc | 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 & 0xfff4 | 2;
  for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
    uVar2 = (uint16_t)(uintptr_t)param_4;
    uVar4 = (uint16_t)(uintptr_t)param_3;
    uVar3 = (uint16_t)(uintptr_t)param_2;
    uVar5 = (uint16_t)(uintptr_t)param_1;
    param_1 = param_1 << 1;
    param_2 = param_2 << 1;
    param_3 = param_3 << 1;
    param_4 = param_4 << 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) =
         (int)(uintptr_t)(uVar5 & 0x80) >> 6 |
         (int)(uintptr_t)(uVar3 & 0x80) >> 5 | (int)(uintptr_t)(uVar4 & 0x80) >> 4 | (int)(uintptr_t)(uVar2 & 0x80) >> 3;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 & 0xfff4 | 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 & 0xfff4 | 0xb;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  return;
}

/** @brief tbc_fn_e5887 @ e000:5887 (phys 0xE5887, 0xE5887..0xE595A, 212 B) */
void tbc_fn_e5887(uint8_t *param_1,uint8_t *param_2,uint8_t *param_3,uint8_t *param_4)
{
    uint16_t uVar1 = 0;
    uint8_t bVar2 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)bVar2;
    (void)unaff_DS;
    (void)uStack_a;
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) & 0xfffc;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 | 3;
  uVar1 = uVar1 | 0xb;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 & 0xfff7;
  for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
    bVar2 = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a);
    *param_1 = *param_1 << 1 | (uint8_t)((int)(uintptr_t)(bVar2 & 2) >> 1);
    *param_2 = *param_2 << 1 | (uint8_t)((int)(uintptr_t)(bVar2 & 4) >> 2);
    *param_3 = *param_3 << 1 | (uint8_t)((int)(uintptr_t)(bVar2 & 8) >> 3);
    *param_4 = *param_4 << 1 | (uint8_t)((int)(uintptr_t)(bVar2 & 0x10) >> 4);
  }
  return;
}

/** @brief tbc_strobe_load_pipeline @ e000:595b (phys 0xE595B, 0xE595B..0xE5A47, 237 B) */
void tbc_strobe_load_pipeline(uint32_t param_1,uint32_t param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t local_e = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_e;
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) & 0xfcfc;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 | 0x103;
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 | 3;
  tbc_call((const void *)tbc_pipeline_shift_24bit, (int)(uintptr_t)param_2,(int)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10));
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uVar1 | 0x203;
  TBC_LO16(local_e) = *param_3;
  TBC_HI16(local_e) = ((uint16_t *)(uintptr_t)(param_3))[1];
  local_e = tbc_call((const void *)tbc_fn_eafda, 6,0);
  tbc_call((const void *)tbc_pipeline_shift_24bit, &local_e,unaff_SS);
  *(uint16_t *)(uintptr_t)(0x1b4e) = *(uint16_t *)(uintptr_t)(0x1b4e) & 0xff00 | (*param_3 & 0x3f) << 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x28) = *(uint16_t *)(uintptr_t)(0x1b4e);
  return;
}

/** @brief tbc_cal_adc_read @ e000:5a48 (phys 0xE5A48, 0xE5A48..0xE5A95, 78 B) */
int tbc_cal_adc_read(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_ea43d, 1);
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x1000) != 0);
  return (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) >> 6 & 3) +
         (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) & 0xff) * 4;
}

/** @brief tbc_fn_e5a96 @ e000:5a96 (phys 0xE5A96, 0xE5A96..0xE609A, 1541 B) */
uint16_t tbc_fn_e5a96(int param_1,uint16_t *param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SI = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    uint32_t uVar8 = 0;
    uint16_t local_b4 = 0;
    uint32_t uStack_b2 = 0;
    uint32_t local_ae = 0;
    uint32_t uStack_aa = 0;
    uint32_t uStack_a6 = 0;
    uint32_t local_a2 = 0;
    uint32_t uStack_9e = 0;
    uint32_t uStack_9a = 0;
    uint32_t local_96 = 0;
    uint16_t uStack_92 = 0;
    uint32_t uStack_90 = 0;
    uint32_t uStack_8c = 0;
    uint16_t uStack_88 = 0;
    uint8_t *auStack_86 = 0;
    uint16_t uStack_82 = 0;
    uint32_t uStack_80 = 0;
    uint32_t uStack_7c = 0;
    uint32_t uStack_78 = 0;
    uint32_t uStack_74 = 0;
    uint32_t uStack_70 = 0;
    uint32_t uStack_6c = 0;
    uint32_t uStack_68 = 0;
    uint32_t uStack_64 = 0;
    uint32_t uStack_60 = 0;
    uint16_t local_58 = 0;
    uint16_t uStack_56 = 0;
    uint8_t local_50 [32] = {0};
    uint16_t local_30 [16] = {0};
    int iStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    uint8_t stack0xff7c = 0;
    uint32_t join_0x00000008_0x00000000_ = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)uVar4;
    (void)unaff_SI;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)uVar8;
    (void)local_b4;
    (void)uStack_b2;
    (void)local_ae;
    (void)uStack_aa;
    (void)uStack_a6;
    (void)local_a2;
    (void)uStack_9e;
    (void)uStack_9a;
    (void)local_96;
    (void)uStack_92;
    (void)uStack_90;
    (void)uStack_8c;
    (void)uStack_88;
    (void)auStack_86;
    (void)uStack_82;
    (void)uStack_80;
    (void)uStack_7c;
    (void)uStack_78;
    (void)uStack_74;
    (void)uStack_70;
    (void)uStack_6c;
    (void)uStack_68;
    (void)uStack_64;
    (void)uStack_60;
    (void)local_58;
    (void)uStack_56;
    (void)local_50;
    (void)local_30;
    (void)iStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)iStack_a;
    (void)stack0xff7c;
    (void)join_0x00000008_0x00000000_;
  TBC_HI16(uStack_9a) = 0;
  TBC_LO16(uStack_9a) = 2;
  TBC_HI16(uStack_a6) = 0;
  TBC_HI16(uStack_aa) = 0x400;
  TBC_LO16(uStack_a6) = 0;
  uStack_9e = 0;
  TBC_LO16(local_a2) = 5000;
  TBC_HI16(local_a2) = 0;
  uStack_92 = 0;
  TBC_LO16(local_96) = 0xfbc0;
  TBC_HI16(local_96) = 0x39;
  uStack_64 = 0;
  uStack_68 = 0;
  uStack_6c = 0;
  uStack_70 = 0;
  uStack_74 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  if (param_1 == 5) {
    iStack_10 = -0x100;
    iStack_a = 0xff0;
  }
  else {
    iStack_10 = 0x1000;
    iStack_a = 0;
  }
  uVar7 = 0x41000000;
  uStack_c = 0;
  do {
    cVar6 = SBORROW2(uStack_c,0x10);
    cVar5 = (int)(uintptr_t)(uStack_c - 0x10) < 0;
    uStack_60 = uVar7;
    if (0xf < uStack_c) {
      uVar8 = uStack_64;
      tbc_call((const void *)tbc_fn_eaff3, uStack_64);
      uVar7 = uStack_64;
      tbc_call((const void *)tbc_fn_eaff3, uStack_64);
      tbc_call((const void *)tbc_fn_eb0e8, uVar7,uVar8);
      uStack_78 = tbc_call((const void *)tbc_fn_eb460, unaff_SI);
      tbc_call((const void *)tbc_fn_eaff3);
      uVar4 = (uint16_t)(uintptr_t)uStack_68;
      tbc_call((const void *)tbc_fn_eaff3, (uint16_t)(uintptr_t)uStack_68);
      tbc_call((const void *)tbc_fn_eb0e8, uVar4);
      uStack_7c = tbc_call((const void *)tbc_fn_eb460);
      local_b4 = TBC_HI16(uStack_6c);
      tbc_call((const void *)tbc_fn_eaff3);
      uVar4 = (uint16_t)(uintptr_t)uStack_68;
      tbc_call((const void *)tbc_fn_eaff3, (uint16_t)(uintptr_t)uStack_68);
      uVar7 = uStack_64;
      tbc_call((const void *)tbc_fn_eaff3, uStack_64);
      tbc_call((const void *)tbc_fn_eb0e8, uVar7,uVar4);
      tbc_call((const void *)tbc_fn_eb507);
      tbc_call((const void *)tbc_fn_eb6e6);
      if (cVar6 == cVar5) {
        TBC_HI16(uStack_aa) = 0x4030;
        TBC_LO16(uStack_aa) = 0;
        TBC_HI16(local_ae) = 0;
        TBC_LO16(local_ae) = 0;
        local_b4 = 0xeade;
        uStack_b2 = uStack_68;
        tbc_call((const void *)tbc_fn_eaff3);
        local_b4 = TBC_HI16(uStack_64);
        tbc_call((const void *)tbc_fn_eaff3);
        tbc_call((const void *)tbc_fn_eb0e8);
        TBC_HI16(uStack_b2) = 0xeade;
        TBC_LO16(uStack_b2) = 0x5f26;
        tbc_call((const void *)tbc_fn_eb507);
        TBC_HI16(local_ae) = 0xeade;
        TBC_LO16(local_ae) = 0x5f33;
        uStack_aa = uStack_6c;
        tbc_call((const void *)tbc_fn_eaff3);
        TBC_HI16(local_ae) = 0xeade;
        TBC_LO16(local_ae) = 0x5f38;
        tbc_call((const void *)tbc_fn_eb4e5);
        TBC_HI16(uStack_a6) = 0xeade;
        TBC_LO16(uStack_a6) = 0x5f3d;
        uStack_80 = tbc_call((const void *)tbc_fn_eb460);
      }
      else {
        TBC_HI16(local_ae) = 0xeade;
        TBC_LO16(local_ae) = 0x5eb9;
        uStack_aa = uStack_6c;
        tbc_call((const void *)tbc_fn_eaff3);
        TBC_HI16(local_ae) = 0x4030;
        TBC_LO16(local_ae) = 0;
        TBC_HI16(uStack_b2) = 0;
        TBC_LO16(uStack_b2) = 0;
        local_b4 = TBC_HI16(uStack_68);
        tbc_call((const void *)tbc_fn_eaff3);
        tbc_call((const void *)tbc_fn_eaff3);
        tbc_call((const void *)tbc_fn_eb0e8);
        local_b4 = 0xeade;
        tbc_call((const void *)tbc_fn_eb507);
        TBC_HI16(local_ae) = 0xeade;
        TBC_LO16(local_ae) = 0x5eeb;
        tbc_call((const void *)tbc_fn_eb4e5);
        TBC_HI16(uStack_a6) = 0xeade;
        TBC_LO16(uStack_a6) = 0x5ef0;
        uStack_80 = tbc_call((const void *)tbc_fn_eb460);
      }
      TBC_HI16(uStack_9e) = 0x4030;
      TBC_LO16(uStack_9e) = 0;
      TBC_HI16(local_a2) = 0;
      TBC_LO16(local_a2) = 0;
      TBC_HI16(uStack_aa) = 0xeade;
      TBC_LO16(uStack_aa) = 0x5f59;
      uStack_a6 = uStack_78;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_HI16(uStack_aa) = 0xeade;
      TBC_LO16(uStack_aa) = 0x5f5e;
      tbc_call((const void *)tbc_fn_eb507);
      TBC_HI16(uStack_a6) = 0xeade;
      TBC_LO16(uStack_a6) = 0x5f6b;
      local_a2 = uStack_70;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_HI16(uStack_a6) = 0xeade;
      TBC_LO16(uStack_a6) = 0x5f70;
      tbc_call((const void *)tbc_fn_eb4e5);
      TBC_HI16(uStack_9e) = 0xeade;
      TBC_LO16(uStack_9e) = 0x5f75;
      join_0x00000008_0x00000000_ = tbc_call((const void *)tbc_fn_eb460);
      TBC_HI16(uStack_9a) = 0xeade;
      TBC_LO16(uStack_9a) = 0x5f89;
      local_96 = uStack_80;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_HI16(uStack_9e) = 0xeade;
      TBC_LO16(uStack_9e) = 0x5f97;
      uStack_9a = stack0xff7c;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_HI16(local_a2) = 0xeade;
      TBC_LO16(local_a2) = 0x5fa4;
      uStack_9e = uStack_80;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_HI16(local_a2) = 0xeade;
      TBC_LO16(local_a2) = 0x5fa9;
      tbc_call((const void *)tbc_fn_eb507);
      TBC_HI16(uStack_9a) = 0xeade;
      TBC_LO16(uStack_9a) = 0x5fae;
      tbc_call((const void *)tbc_fn_eb0e8);
      TBC_LO16(uStack_90) = 0x4030;
      uStack_92 = 0;
      TBC_HI16(local_96) = 0;
      TBC_LO16(local_96) = 0;
      TBC_HI16(uStack_9e) = 0xeade;
      TBC_LO16(uStack_9e) = 0x5fc4;
      uStack_9a = uStack_7c;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_HI16(uStack_9e) = 0xeade;
      TBC_LO16(uStack_9e) = 0x5fc9;
      tbc_call((const void *)tbc_fn_eb507);
      TBC_HI16(uStack_9a) = 0xeade;
      TBC_LO16(uStack_9a) = 0x5fd6;
      local_96 = uStack_74;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_HI16(uStack_9a) = 0xeade;
      TBC_LO16(uStack_9a) = 0x5fdb;
      tbc_call((const void *)tbc_fn_eb4e5);
      TBC_LO16(uStack_90) = 0xeade;
      uStack_92 = 0x5fe0;
      tbc_call((const void *)tbc_fn_eb4e5);
      uStack_88 = 0xeade;
      TBC_HI16(uStack_8c) = 0x5fe5;
      TBC_HI16(uStack_8c) = tbc_call((const void *)tbc_fn_eb460);
      TBC_LO16(uStack_80) = 0x402c;
      uStack_82 = 0;
      TBC_HI16(auStack_86) = 0;
      TBC_LO16(auStack_86) = 0;
      uStack_88 = 0;
      TBC_LO16(uStack_8c) = 0xeade;
      TBC_HI16(uStack_90) = 0x6005;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_LO16(uStack_8c) = 0xeade;
      TBC_HI16(uStack_90) = 0x600a;
      tbc_call((const void *)tbc_fn_eb507);
      TBC_HI16(auStack_86) = 0xeade;
      TBC_LO16(auStack_86) = 0x600f;
      uStack_8c = tbc_call((const void *)tbc_fn_eb460);
      TBC_LO16(uStack_7c) = TBC_LO16(auStack_86);
      TBC_HI16(uStack_80) = uStack_88;
      TBC_LO16(uStack_80) = 0xeade;
      uStack_82 = 0x6026;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_LO16(uStack_80) = 0x4030;
      uStack_82 = 0;
      TBC_HI16(auStack_86) = 0;
      TBC_LO16(auStack_86) = 0;
      uStack_88 = TBC_HI16(uStack_7c);
      TBC_HI16(uStack_8c) = (uint16_t)(uintptr_t)uStack_7c;
      TBC_LO16(uStack_8c) = 0xeade;
      TBC_HI16(uStack_90) = 0x603c;
      tbc_call((const void *)tbc_fn_eaff3);
      TBC_LO16(uStack_8c) = 0xeade;
      TBC_HI16(uStack_90) = 0x6041;
      tbc_call((const void *)tbc_fn_eb507);
      uStack_88 = 0xeade;
      TBC_HI16(uStack_8c) = 0x604e;
      auStack_86 = (uint8_t  *)(uintptr_t)(uStack_74);
      tbc_call((const void *)tbc_fn_eaff3);
      uStack_88 = 0xeade;
      TBC_HI16(uStack_8c) = 0x6053;
      tbc_call((const void *)tbc_fn_eb4e5);
      TBC_LO16(uStack_80) = 0xeade;
      uStack_82 = 0x6058;
      tbc_call((const void *)tbc_fn_eb4e5);
      TBC_LO16(uStack_78) = 0xeade;
      TBC_HI16(uStack_7c) = 0x605d;
      uStack_90 = tbc_call((const void *)tbc_fn_eb460);
      TBC_LO16(uStack_70) = 0xeade;
      TBC_HI16(uStack_74) = 0x6072;
      uVar4 = TBC_HI16(uStack_8c);
      uVar3 = tbc_call((const void *)tbc_fn_eb7f9);
      *param_2 = uVar3;
      ((uint16_t *)(uintptr_t)(param_2))[1] = uVar4;
      TBC_LO16(uStack_70) = 0xeade;
      TBC_HI16(uStack_74) = 0x6089;
      uVar4 = TBC_HI16(uStack_90);
      uVar3 = tbc_call((const void *)tbc_fn_eb7f9);
      *param_3 = uVar3;
      ((uint16_t *)(uintptr_t)(param_3))[1] = uVar4;
      return 1;
    }
    if (param_1 == 5) {
      *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = iStack_a;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = uStack_c;
    }
    else {
      *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + param_1 * 0x10 + 0x7000) = iStack_a;
    }
    for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
      iVar2 = tbc_call((const void *)tbc_fn_e45ce, 0x400);
      if (iVar2 == 0) {
        return 2;
      }
    }
    tbc_call((const void *)tbc_fn_ea53f, local_50,unaff_SS);
    for (uStack_e = 0; uStack_e < 8; uStack_e = uStack_e + 1) {
      iVar2 = tbc_call((const void *)tbc_fn_e4722, 0x15c);
      if (iVar2 == 0) {
        return 3;
      }
      tbc_call((const void *)tbc_fn_e4007, &local_b4,unaff_SS);
      tbc_call((const void *)tbc_fn_e3f74, &local_b4,unaff_SS);
      tbc_call((const void *)tbc_fn_e4007, &local_ae,unaff_SS);
      tbc_call((const void *)tbc_fn_e3f74, &local_ae,unaff_SS);
      tbc_call((const void *)tbc_fn_e3f40, &local_ae,unaff_SS);
      uVar1 = uStack_e;
      local_30[uStack_e * 2] = (uint16_t)(uintptr_t)local_ae;
      local_30[uVar1 * 2 + 1] = TBC_HI16(local_ae);
    }
    tbc_call((const void *)tbc_fn_ea53f, local_30,unaff_SS);
    uVar7 = uStack_6c;
    tbc_call((const void *)tbc_fn_eaff3, uStack_6c);
    uVar4 = local_58;
    uVar3 = uStack_56;
    tbc_call((const void *)tbc_fn_eb072, local_58,uStack_56);
    uVar8 = uStack_60;
    tbc_call((const void *)tbc_fn_eaff3, uStack_60);
    tbc_call((const void *)tbc_fn_eb0e8, uVar8,uVar4,uVar3);
    tbc_call((const void *)tbc_fn_eb209, uVar7,unaff_SI);
    uVar7 = tbc_call((const void *)tbc_fn_eb460);
    uStack_6c = uVar7;
    tbc_call((const void *)tbc_fn_eaff3);
    tbc_call((const void *)tbc_fn_eaff3);
    unaff_SI = (uint16_t)(uintptr_t)uStack_60;
    tbc_call((const void *)tbc_fn_eaff3);
    tbc_call((const void *)tbc_fn_eb0e8, unaff_SI);
    tbc_call((const void *)tbc_fn_eb209);
    local_b4 = 0xeade;
    uVar7 = tbc_call((const void *)tbc_fn_eb460);
    TBC_HI16(uStack_b2) = 0xeade;
    TBC_LO16(uStack_b2) = 0x5d65;
    uStack_70 = uVar7;
    local_ae = uStack_74;
    tbc_call((const void *)tbc_fn_eaff3);
    TBC_HI16(uStack_b2) = uStack_56;
    TBC_LO16(uStack_b2) = local_58;
    local_b4 = 0xeade;
    uStack_b2 = tbc_call((const void *)tbc_fn_eae74);
    local_b4 = 0xeade;
    tbc_call((const void *)tbc_fn_eb072);
    local_b4 = 0xeade;
    tbc_call((const void *)tbc_fn_eb209);
    TBC_HI16(local_ae) = 0xeade;
    TBC_LO16(local_ae) = 0x5d87;
    uVar7 = tbc_call((const void *)tbc_fn_eb460);
    TBC_HI16(uStack_aa) = 0xeade;
    TBC_LO16(uStack_aa) = 0x5d9a;
    uStack_74 = uVar7;
    uStack_a6 = uStack_64;
    tbc_call((const void *)tbc_fn_eaff3);
    TBC_HI16(local_ae) = 0xeade;
    TBC_LO16(local_ae) = 0x5da7;
    uStack_aa = uStack_60;
    tbc_call((const void *)tbc_fn_eaff3);
    TBC_HI16(local_ae) = 0xeade;
    TBC_LO16(local_ae) = 0x5dac;
    tbc_call((const void *)tbc_fn_eb209);
    TBC_HI16(uStack_a6) = 0xeade;
    TBC_LO16(uStack_a6) = 0x5db1;
    uVar7 = tbc_call((const void *)tbc_fn_eb460);
    TBC_HI16(local_a2) = 0xeade;
    TBC_LO16(local_a2) = 0x5dc4;
    uStack_64 = uVar7;
    uStack_9e = uStack_68;
    tbc_call((const void *)tbc_fn_eaff3);
    TBC_HI16(local_a2) = uStack_56;
    TBC_LO16(local_a2) = local_58;
    TBC_HI16(uStack_a6) = 0xeade;
    TBC_LO16(uStack_a6) = 0x5dcf;
    tbc_call((const void *)tbc_fn_eb072);
    TBC_HI16(uStack_a6) = 0xeade;
    TBC_LO16(uStack_a6) = 0x5dd4;
    tbc_call((const void *)tbc_fn_eb209);
    TBC_HI16(uStack_9e) = 0xeade;
    TBC_LO16(uStack_9e) = 0x5dd9;
    uVar7 = tbc_call((const void *)tbc_fn_eb460);
    TBC_HI16(local_96) = 0x3fe0;
    TBC_LO16(local_96) = 0;
    TBC_HI16(uStack_9a) = 0;
    TBC_LO16(uStack_9a) = 0;
    TBC_HI16(local_a2) = 0xeade;
    TBC_LO16(local_a2) = 0x5df5;
    uStack_68 = uVar7;
    uStack_9e = uStack_60;
    tbc_call((const void *)tbc_fn_eaff3);
    TBC_HI16(local_a2) = 0xeade;
    TBC_LO16(local_a2) = 0x5dfa;
    tbc_call((const void *)tbc_fn_eb4e5);
    TBC_HI16(uStack_9a) = 0xeade;
    TBC_LO16(uStack_9a) = 0x5dff;
    uVar7 = tbc_call((const void *)tbc_fn_eb460);
    iStack_a = iStack_a + iStack_10;
    uStack_c = uStack_c + 1;
  } while( true );
}

/** @brief tbc_fn_e6f57 @ e000:6f57 (phys 0xE6F57, 0xE6F57..0xE6FEC, 150 B) */
uint16_t tbc_fn_e6f57(int param_1,uint16_t param_2,uint8_t *param_3)
{
    uint32_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    int iStack_12 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)puVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)iStack_12;
  param_2 = param_2 / 2;
  uVar1 = *(uint32_t *)(uintptr_t)(param_1 * 4 + 0x68);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iVar3 = (int)(uintptr_t)uVar1;
  puVar2 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(param_1 * 4 + 0xf0);
  iStack_12 = -1;
  while ((iStack_12 != 0 && (*(char *)(uintptr_t)(iVar3 + 0x2ba4) != '\0'))) {
    iStack_12 = iStack_12 + -1;
  }
  if (iStack_12 == 0) {
    uVar4 = 0;
  }
  else {
    for (; param_2 != 0; param_2 = param_2 - 1) {
      *(uint16_t *)(uintptr_t)((param_2 - 1) * 2 + iVar3 + 0x2ba8) =
           *(uint16_t *)(uintptr_t)((uint8_t *)(uintptr_t)(param_3) + param_2 * 2 + -2);
    }
    *(uint8_t *)(uintptr_t)(iVar3 + 0x2ba4) = *param_3;
    *puVar2 = 0;
    uVar4 = 1;
  }
  return uVar4;
}

/** @brief tbc_fn_e6fed @ e000:6fed (phys 0xE6FED, 0xE6FED..0xE7072, 134 B) */
void tbc_fn_e6fed(uint16_t *param_1,uint16_t *param_2,int param_3)
{
    (void)param_1;
    (void)param_2;
    (void)param_3;
  if (param_3 == -0xff2) {
    *param_1 = 0;
    *param_2 = 1;
  }
  else if (param_3 == -0xff1) {
    *param_1 = 2;
    *param_2 = 9;
  }
  else if (param_3 == -0xff0) {
    *param_1 = 10;
    *param_2 = 0x11;
  }
  else if (param_3 == -0xfef) {
    *param_1 = 0x12;
    *param_2 = 0x19;
  }
  else if (param_3 == -0xfee) {
    *param_1 = 0x1a;
    *param_2 = 0x21;
  }
  return;
}

/** @brief tbc_fn_e7073 @ e000:7073 (phys 0xE7073, 0xE7073..0xE732E, 700 B) */
void tbc_fn_e7073(int *param_1)
{
    int iVar1 = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)uStack_a;
  iVar1 = *param_1;
  if (iVar1 == 5) {
    uStack_a = 0x313;
  }
  else if (iVar1 == 7) {
    uStack_a = 0x313;
  }
  else if (iVar1 == 8) {
    uStack_a = 0x316;
  }
  else if (iVar1 == 9) {
    uStack_a = 0x816;
  }
  else if (iVar1 == 10) {
    uStack_a = 0x316;
  }
  else if (iVar1 == 0xb) {
    uStack_a = 0x1fc;
  }
  else if (iVar1 == 0xc) {
    uStack_a = 0xafb;
  }
  else if (iVar1 == 0xd) {
    uStack_a = 0x9fb;
  }
  else if (iVar1 == 0xe) {
    uStack_a = 0xcfb;
  }
  else if (iVar1 == 0xf) {
    uStack_a = 0x1fb;
  }
  else if (iVar1 == 0x10) {
    uStack_a = 0x2fb;
  }
  else if (iVar1 == 0x11) {
    uStack_a = 0x3fb;
  }
  else if (iVar1 == 0x12) {
    uStack_a = 0x4fb;
  }
  else if (iVar1 == 0x13) {
    uStack_a = 0x5fb;
  }
  else if (iVar1 == 0x14) {
    uStack_a = 0x6fb;
  }
  else if (iVar1 == 0x15) {
    uStack_a = 0x7fb;
  }
  else if (iVar1 == 0x16) {
    uStack_a = 0x8fb;
  }
  else if (iVar1 == 0x17) {
    uStack_a = 0x2fc;
  }
  else if (iVar1 == 0x18) {
    uStack_a = 0x3fc;
  }
  else if (iVar1 == 0x113) {
    uStack_a = 0x2a;
  }
  else if (iVar1 == 0x116) {
    uStack_a = 0x2b;
  }
  else if (iVar1 == 0x1fb) {
    uStack_a = 0x33;
  }
  else if (iVar1 == 0x1fc) {
    uStack_a = 0x31;
  }
  else if (iVar1 == 0x213) {
    uStack_a = 0x26;
  }
  else if (iVar1 == 0x216) {
    uStack_a = 0x30;
  }
  else if (iVar1 == 0x2fb) {
    uStack_a = 0x34;
  }
  else if (iVar1 == 0x2fc) {
    uStack_a = 0x3a;
  }
  else if (iVar1 == 0x3fb) {
    uStack_a = 0x35;
  }
  else if (iVar1 == 0x3fc) {
    uStack_a = 0x3b;
  }
  else if (iVar1 == 0x413) {
    uStack_a = 0x29;
  }
  else if (iVar1 == 0x416) {
    uStack_a = 0x2c;
  }
  else if (iVar1 == 0x4fb) {
    uStack_a = 0x36;
  }
  else if (iVar1 == 0x516) {
    uStack_a = 0x2e;
  }
  else if (iVar1 == 0x5fb) {
    uStack_a = 0x37;
  }
  else if (iVar1 == 0x616) {
    uStack_a = 0x2f;
  }
  else if (iVar1 == 0x6fb) {
    uStack_a = 0x38;
  }
  else if (iVar1 == 0x7fb) {
    uStack_a = 0x39;
  }
  else if (iVar1 == 0x816) {
    uStack_a = 0x2d;
  }
  else if (iVar1 == 0x8fb) {
    uStack_a = 0x32;
  }
  else if (iVar1 == 0x9fb) {
    uStack_a = 0x32;
  }
  else if (iVar1 == 0xafb) {
    uStack_a = 0x32;
  }
  else if (iVar1 == 0xcfb) {
    uStack_a = 0x32;
  }
  *param_1 = uStack_a;
  return;
}

/** @brief tbc_exerciser_sds_plot_sweep @ e87c:0000 (phys 0xE87C0, 0xE87C0..0xE8AD1, 786 B) */
void tbc_exerciser_sds_plot_sweep(uint16_t param_1,uint16_t *param_2)
{
    int iVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_44 = 0;
    int iStack_42 = 0;
    uint8_t auStack_40 [62] = {0};
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_44;
    (void)iStack_42;
    (void)auStack_40;
  *param_2 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
LAB_e000_87d1:
  do {
    iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1c08) == 0) {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x720,0xe016);
    }
    else {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x742,0xe016);
    }
    if (iVar1 != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1c0a) == 0x80) {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x765,0xe016);
    }
    else {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x778,0xe016);
    }
    if (iVar1 != 0) {
      return;
    }
    iVar1 = tbc_call((const void *)tbc_fn_f0270, 0x78c,0xe016);
    if (iVar1 != 0) {
      return;
    }
    if (iStack_44 == 0x31) {
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x792,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x7a8,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
    }
    else if (iStack_44 == 0x32) {
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x7b5,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x7c9,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
    }
    else {
      if (iStack_44 != 0x33) {
        if (iStack_44 == 0x34) {
          iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x801,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x81b,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x822,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f0270, 0x82a,0xe016);
          if (iVar1 != 0) {
            return;
          }
          if (iStack_42 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1c08) = 0;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1c08) = 1;
          }
        }
        else if (iStack_44 == 0x35) {
          iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x82d,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x839,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x840,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f0270, 0x848,0xe016);
          if (iVar1 != 0) {
            return;
          }
          if (iStack_42 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1c0a) = 0x80;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1c0a) = 0;
          }
        }
        goto LAB_e000_87d1;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x7d6,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x7f4,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
    }
    if (iVar1 != 0) {
      return;
    }
  } while( true );
}

/** @brief tbc_fn_e8ad2 @ e87c:0312 (phys 0xE8AD2, 0xE8AD2..0xE9014, 1347 B) */
void tbc_fn_e8ad2(uint16_t param_1,uint16_t *param_2)
{
    int iVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_44 = 0;
    int iStack_42 = 0;
    uint8_t auStack_40 [62] = {0};
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_44;
    (void)iStack_42;
    (void)auStack_40;
  *param_2 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
LAB_e000_8ae3:
  do {
    iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
    if (iVar1 != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1be6) == 1) {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x8e0,0xe016);
    }
    else {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x8fa,0xe016);
    }
    if (iVar1 != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1be8) == 1) {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x913,0xe016);
    }
    else {
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x929,0xe016);
    }
    if (iVar1 != 0) {
      return;
    }
    iVar1 = tbc_call((const void *)tbc_fn_f0270, 0x940,0xe016);
    if (iVar1 != 0) {
      return;
    }
    if (iStack_44 == 0x31) {
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x948,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x95a,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x96b,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x97b,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
    }
    else if (iStack_44 == 0x32) {
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x98b,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x995,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x9a6,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x9b6,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
    }
    else if (iStack_44 == 0x33) {
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x9c6,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x9ce,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x9df,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
    }
    else if (iStack_44 == 0x34) {
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0x9ef,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa01,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f01b4, 0);
    }
    else {
      if (iStack_44 != 0x35) {
        if (iStack_44 == 0x36) {
          iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa33,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa3f,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa47,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa53,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f0270, 0xa5e,0xe016);
          if (iVar1 != 0) {
            return;
          }
          if (iStack_42 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1be6) = 1;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1be6) = 2;
          }
        }
        else if (iStack_44 == 0x37) {
          iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa61,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa6c,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa74,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa7d,0xe016);
          if (iVar1 != 0) {
            return;
          }
          iVar1 = tbc_call((const void *)tbc_fn_f0270, 0xa87,0xe016);
          if (iVar1 != 0) {
            return;
          }
          if (iStack_42 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1be8) = 1;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1be8) = 0;
          }
        }
        goto LAB_e000_8ae3;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa0e,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xa26,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f01b4, 0);
    }
    if (iVar1 != 0) {
      return;
    }
  } while( true );
}

/** @brief tbc_fn_e9015 @ e87c:0855 (phys 0xE9015, 0xE9015..0xE98E1, 2253 B) */
void tbc_fn_e9015(uint16_t param_1,uint16_t *param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_4a = 0;
    int iStack_48 = 0;
    int iStack_46 = 0;
    int iStack_44 = 0;
    int iStack_42 = 0;
    uint8_t auStack_40 [62] = {0};
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_4a;
    (void)iStack_48;
    (void)iStack_46;
    (void)iStack_44;
    (void)iStack_42;
    (void)auStack_40;
  *param_2 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
LAB_e000_9026:
  do {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
            if (iVar2 != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bea) == 0) {
              if (*(int *)(uintptr_t)(0x1bec) == 1) {
                tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
              }
              else if (*(int *)(uintptr_t)(0x1bee) == 0) {
                tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
              }
              else if (*(int *)(uintptr_t)(0x1bf0) == 0) {
                tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
              }
              else {
                tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
              }
            }
            else if (*(int *)(uintptr_t)(0x1bf6) == 4) {
              tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
            }
            else if (*(int *)(uintptr_t)(0x1bf6) == 5) {
              tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
            }
            else {
              uVar1 = *(uint16_t *)(uintptr_t)(0x1a28);
              if (uVar1 < 8) {
                iStack_44 = uVar1 + 1;
                iStack_42 = 0x6d;
              }
              else {
                uVar3 = (uVar1 - 8) / 0x20;
                iStack_42 = uVar3 + 0x61;
                iStack_44 = uVar1 + uVar3 * -0x20 + -7;
              }
              tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
              if (*(int *)(uintptr_t)(0x1c0c) == 0) {
                tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
              }
              else {
                tbc_call((const void *)tbc_fn_ea635, auStack_40,unaff_SS);
              }
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
            if (iVar2 != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bfe) == 1) {
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xb5b,0xe016);
            }
            else {
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xb69,0xe016);
            }
            if (iVar2 != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bf2) == 0) {
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xb77,0xe016);
            }
            else {
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xb8d,0xe016);
            }
            if (iVar2 != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bf4) == 0) {
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xba3,0xe016);
            }
            else {
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xbba,0xe016);
            }
            if (iVar2 != 0) {
              return;
            }
            tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
            iVar2 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
            if (iVar2 != 0) {
              return;
            }
            tbc_call((const void *)tbc_fn_ea686, auStack_40,unaff_SS);
            iVar2 = tbc_call((const void *)tbc_fn_f031d, auStack_40,unaff_SS);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xc11,0xe016);
            if (iVar2 != 0) {
              return;
            }
            if (iStack_48 != 0x31) break;
            iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc18,0xe016);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc1f,0xe016);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc27,0xe016);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc34,0xe016);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc4d,0xe016);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc59,0xe016);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc67,0xe016);
            if (iVar2 != 0) {
              return;
            }
            iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xc70,0xe016);
            if (iVar2 != 0) {
              return;
            }
            if (iStack_46 == 0x31) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 0;
              *(uint16_t *)(uintptr_t)(0x1bee) = 0;
            }
            else if (iStack_46 == 0x32) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 1;
            }
            else if (iStack_46 == 0x33) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf6) = 5;
            }
            else if (iStack_46 == 0x34) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf6) = 4;
            }
            else if (iStack_46 == 0x35) {
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc76,0xe016);
              if (iVar2 != 0) {
                return;
              }
              iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xc82,0xe016);
              if (iVar2 != 0) {
                return;
              }
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc88,0xe016);
              if (iVar2 != 0) {
                return;
              }
              if (iStack_42 == 0x6d) {
                iVar2 = tbc_call((const void *)tbc_fn_f01b4, 1);
              }
              else {
                iVar2 = tbc_call((const void *)tbc_fn_f01b4, 1);
              }
              if (iVar2 != 0) {
                return;
              }
              iStack_44 = iStack_44 + -1;
              if (iStack_42 != 0x6d) {
                iStack_44 = iStack_44 + (iStack_42 + -0x61) * 0x20 + 8;
              }
              *(int *)(uintptr_t)(0x1a28) = iStack_44;
              if (*(uint16_t *)(uintptr_t)(0x1a28) < 8) {
                iVar2 = 0;
              }
              else {
                iVar2 = 0xc;
              }
              *(int *)(uintptr_t)(0x1bf6) = (*(uint16_t *)(uintptr_t)(0x1a28) >> 1) + iVar2;
              *(uint16_t *)(uintptr_t)(0x1bea) = 1;
              iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
              if (iVar2 != 0) {
                return;
              }
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc98,0xe016);
              if (iVar2 != 0) {
                return;
              }
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xc9d,0xe016);
              if (iVar2 != 0) {
                return;
              }
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xca5,0xe016);
              if (iVar2 != 0) {
                return;
              }
              iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xcb9,0xe016);
              if (iVar2 != 0) {
                return;
              }
              iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xcca,0xe016);
              if (iVar2 != 0) {
                return;
              }
              if (iStack_4a == 0x31) {
                *(uint16_t *)(uintptr_t)(0x1c0c) = 0;
              }
              else {
                *(uint16_t *)(uintptr_t)(0x1c0c) = 1;
              }
            }
            else if (iStack_46 == 0x36) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 0;
              *(uint16_t *)(uintptr_t)(0x1bee) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf0) = 0;
            }
            else if (iStack_46 == 0x37) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 0;
              *(uint16_t *)(uintptr_t)(0x1bee) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf0) = 1;
            }
          }
          if (iStack_48 != 0x32) break;
          iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xccd,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xcd4,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xcdc,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xce2,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xce8,0xe016);
          if (iVar2 != 0) {
            return;
          }
          if (iStack_46 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1bfe) = 1;
          }
          else if (iStack_46 == 0x32) {
            *(uint16_t *)(uintptr_t)(0x1bfe) = 0;
          }
        }
        if (iStack_48 != 0x33) break;
        iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
        if (iVar2 != 0) {
          return;
        }
        iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xceb,0xe016);
        if (iVar2 != 0) {
          return;
        }
        iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xcf8,0xe016);
        if (iVar2 != 0) {
          return;
        }
        iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd00,0xe016);
        if (iVar2 != 0) {
          return;
        }
        iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd07,0xe016);
        if (iVar2 != 0) {
          return;
        }
        iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xd0e,0xe016);
        if (iVar2 != 0) {
          return;
        }
        if (iStack_46 == 0x31) {
          *(uint16_t *)(uintptr_t)(0x1bf2) = 1;
        }
        else if (iStack_46 == 0x32) {
          *(uint16_t *)(uintptr_t)(0x1bf2) = 0;
        }
      }
      if (iStack_48 != 0x34) break;
      iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd11,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd1f,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd27,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd2e,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xd36,0xe016);
      if (iVar2 != 0) {
        return;
      }
      if (iStack_46 == 0x31) {
        *(uint16_t *)(uintptr_t)(0x1bf4) = 0;
      }
      else if (iStack_46 == 0x32) {
        *(uint16_t *)(uintptr_t)(0x1bf4) = 1;
      }
    }
    if (iStack_48 == 0x35) {
      iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd39,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd56,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f01b4, 0xfc19);
    }
    else {
      if (iStack_48 != 0x36) {
        if (iStack_48 == 0x38) {
          iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd82,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd92,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd9a,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xda1,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xda9,0xe016);
          if (iVar2 != 0) {
            return;
          }
          if (iStack_46 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1bf8) = 0;
          }
          else if (iStack_46 == 0x32) {
            *(uint16_t *)(uintptr_t)(0x1bf8) = 1;
          }
        }
        else if (iStack_48 == 0x37) {
          iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xdac,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xdc0,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xdc8,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xdcf,0xe016);
          if (iVar2 != 0) {
            return;
          }
          iVar2 = tbc_call((const void *)tbc_fn_f0270, 0xdd6,0xe016);
          if (iVar2 != 0) {
            return;
          }
          if (iStack_46 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1bfa) = 1;
          }
          else if (iStack_46 == 0x32) {
            *(uint16_t *)(uintptr_t)(0x1bfa) = 0;
          }
        }
        goto LAB_e000_9026;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd64,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f031d, 0xd74,0xe016);
      if (iVar2 != 0) {
        return;
      }
      iVar2 = tbc_call((const void *)tbc_fn_f0212, 0);
    }
    if (iVar2 != 0) {
      return;
    }
  } while( true );
}

/** @brief tbc_fn_e98e2 @ e87c:1122 (phys 0xE98E2, 0xE98E2..0xE9BC0, 735 B) */
void tbc_fn_e98e2(uint16_t param_1,uint16_t *param_2)
{
    int iVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_4e = 0;
    int iStack_4c = 0;
    uint16_t uStack_4a = 0;
    int iStack_48 = 0;
    uint8_t auStack_46 [56] = {0};
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_4e;
    (void)iStack_4c;
    (void)uStack_4a;
    (void)iStack_48;
    (void)auStack_46;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  *param_2 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
  do {
    while( true ) {
      iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
      if (iVar1 != 0) {
        return;
      }
      tbc_call((const void *)tbc_fn_ea686, auStack_46,unaff_SS);
      iVar1 = tbc_call((const void *)tbc_fn_f031d, auStack_46,unaff_SS);
      if (iVar1 != 0) {
        return;
      }
      if (*(int *)(uintptr_t)(0x1c10) == 2) {
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xdfe,0xe016);
      }
      else if (*(int *)(uintptr_t)(0x1c10) == 4) {
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe12,0xe016);
      }
      else {
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe25,0xe016);
      }
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe41,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0270, 0xe50,0xe016);
      if (iVar1 != 0) {
        return;
      }
      if (iStack_4e == 0x31) break;
      if (iStack_4e == 0x32) {
        iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe7c,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe89,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe90,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe98,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f0270, 0xea8,0xe016);
        if (iVar1 != 0) {
          return;
        }
        if (iStack_4c == 0x31) {
          *(uint16_t *)(uintptr_t)(0x1c10) = 4;
        }
        else if (iStack_4c == 0x32) {
          *(uint16_t *)(uintptr_t)(0x1c10) = 2;
        }
        else {
          *(uint16_t *)(uintptr_t)(0x1c10) = 6;
        }
      }
      else if (iStack_4e == 0x33) {
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xeac,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f0270, 0xeb8,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xebe,0xe016);
        if (iVar1 != 0) {
          return;
        }
        if (iStack_48 == 0x6d) {
          iVar1 = tbc_call((const void *)tbc_fn_f01b4, 1);
        }
        else {
          iVar1 = tbc_call((const void *)tbc_fn_f01b4, 1);
        }
        if (iVar1 != 0) {
          return;
        }
        uStack_4a = uStack_4a - 1;
        if (iStack_48 != 0x6d) {
          uStack_4a = uStack_4a + (iStack_48 + -0x61) * 0x20 + 8;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xece,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xeda,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xee1,0xe016);
        if (iVar1 != 0) {
          return;
        }
        iVar1 = tbc_call((const void *)tbc_fn_f0270, 0xee9,0xe016);
        if (iVar1 != 0) {
          return;
        }
        uStack_a = (uint16_t)(uintptr_t)(iStack_4c == 0x31);
        uStack_e = 0x11;
        uStack_c = uStack_4a;
        tbc_call((const void *)tbc_fn_e6f57, uStack_4a / 4);
      }
    }
    iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
    if (iVar1 != 0) {
      return;
    }
    iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe54,0xe016);
    if (iVar1 != 0) {
      return;
    }
    iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xe6f,0xe016);
    if (iVar1 != 0) {
      return;
    }
    iVar1 = tbc_call((const void *)tbc_fn_f0212, 2);
  } while (iVar1 == 0);
  return;
}

/** @brief tbc_fn_e9bc1 @ e000:9bc1 (phys 0xE9BC1, 0xE9BC1..0xE9CDC, 284 B) */
void tbc_fn_e9bc1(uint16_t *param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_e = 0;
    uint16_t local_c = 0;
    int local_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
    (void)local_e;
    (void)local_c;
    (void)local_a;
  *param_1 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
  iVar1 = tbc_call((const void *)tbc_fn_f03dd, 4);
  if ((iVar1 == 0) && (iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xeec,0xe016), iVar1 == 0)) {
    while ((iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xf00,0xe016), iVar1 == 0 &&
           ((iVar1 = tbc_call((const void *)tbc_fn_f0270, 0xf0c,0xe016), iVar1 == 0 &&
            (iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xf12,0xe016), iVar1 == 0))))) {
      if (local_a == 0x6d) {
        iVar1 = tbc_call((const void *)tbc_fn_f01b4, 1);
      }
      else {
        iVar1 = tbc_call((const void *)tbc_fn_f01b4, 1);
      }
      if (iVar1 != 0) {
        return;
      }
      local_c = local_c - 1;
      iVar1 = tbc_call((const void *)tbc_fn_f031d, 0xf22,0xe016);
      if (iVar1 != 0) {
        return;
      }
      iVar1 = tbc_call((const void *)tbc_fn_f0212, 0);
      if (iVar1 != 0) {
        return;
      }
      if (local_a != 0x6d) {
        local_c = local_c + (local_a + -0x61) * 0x20 + 8;
      }
      if (local_c < 8) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + local_c * 8 + 0x7000) = local_e;
      }
      else {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + (local_c * 4 + 0x60) * 2 + 0x7000) = local_e;
      }
    }
  }
  return;
}

/** @brief tbc_fn_e9cdd @ e87c:151d (phys 0xE9CDD, 0xE9CDD..0xEA32B, 1615 B) */
uint16_t tbc_fn_e9cdd(uint16_t param_1,uint16_t *param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_42 = 0;
    int iStack_40 = 0;
    int aiStack_2a [3] = {0};
    uint8_t auStack_24 [6] = {0};
    uint8_t auStack_1e [6] = {0};
    uint8_t auStack_18 [6] = {0};
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_42;
    (void)iStack_40;
    (void)aiStack_2a;
    (void)auStack_24;
    (void)auStack_1e;
    (void)auStack_18;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  *param_2 = 0x20;
  tbc_call((const void *)tbc_fn_f045e);
  tbc_call((const void *)tbc_corct_table_load_linear);
  uStack_e = 0;
  uStack_10 = 0;
  uStack_12 = 0;
  uStack_a = (*(uint16_t *)(uintptr_t)(0x1bea) & 1) << 5 | (*(uint16_t *)(uintptr_t)(0x1bec) & 1) << 6 | (*(uint16_t *)(uintptr_t)(0x1bfe) & 1) << 7 |
             0x600e | (*(uint16_t *)(uintptr_t)(0x1c08) & 1) << 4 | (*(uint16_t *)(uintptr_t)(0x1bf4) & 1) << 8 |
             (*(uint16_t *)(uintptr_t)(0x1bf0) & 1) << 9 | (*(uint16_t *)(uintptr_t)(0x1bf8) & 1) << 10 | (*(uint16_t *)(uintptr_t)(0x1bfa) & 1) << 0xb
             | (*(uint16_t *)(uintptr_t)(0x1bf2) & 1) << 0xc | *(int *)(uintptr_t)(0x1bee) << 0xf;
  uVar1 = (*(uint16_t *)(uintptr_t)(0x1be8) & 1) << 0xc;
  uStack_c = uVar1 | 0x4306;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = *(uint16_t *)(uintptr_t)(0x1c06);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = *(uint16_t *)(uintptr_t)(0x1c04);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = *(uint16_t *)(uintptr_t)(0x1c02);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = *(int *)(uintptr_t)(0x1c0a) + 0x5f;
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7040) = -*(int *)(uintptr_t)(0x1c0e);
  if ((*(int *)(uintptr_t)(0x1bea) == 0) && (*(int *)(uintptr_t)(0x1bec) == 1)) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = *(uint16_t *)(uintptr_t)(0x1c10);
  }
  else {
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7080) = *(int *)(uintptr_t)(0x1c10) + 1;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0xff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x60a2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x5383;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = *(uint16_t *)(uintptr_t)(0x1c00);
  if (((*(int *)(uintptr_t)(0x1bea) == 0) &&
      ((*(int *)(uintptr_t)(0x1bec) == 1 || ((*(int *)(uintptr_t)(0x1bec) == 0 && (*(int *)(uintptr_t)(0x1bee) == 0)))))) ||
     (*(int *)(uintptr_t)(0x1c0c) != 0)) {
    tbc_call((const void *)tbc_fn_e3f40, auStack_18,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f40, auStack_1e,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f40, auStack_24,unaff_SS);
    tbc_call((const void *)tbc_fn_e4007, aiStack_2a,unaff_SS);
    tbc_call((const void *)tbc_fn_e4007, aiStack_2a,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f74, aiStack_2a,unaff_SS);
    if (*(int *)(uintptr_t)(0x1c0c) != 0) {
      *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = (char)*(uint16_t *)(uintptr_t)(0x1bf6);
      tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1a28) / 4);
    }
    do {
      while( true ) {
        iStack_40 = aiStack_2a[0] + 10;
        tbc_call((const void *)tbc_strobe_load_pipeline, auStack_18,unaff_SS);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uStack_c;
        uVar2 = tbc_call((const void *)tbc_fn_ea32c, *(uint16_t *)(uintptr_t)(0x1bfc));
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = uVar2;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = uStack_a;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = *(uint16_t *)(uintptr_t)(0x1be4);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = *(uint16_t *)(uintptr_t)(0x1be2);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
        for (; iStack_40 != 0; iStack_40 = iStack_40 + -1) {
          tbc_call((const void *)tbc_fn_ea43d, 1);
        }
        iVar3 = tbc_call((const void *)tbc_fn_f03dd, 2);
        if (iVar3 != 0) {
          return 1;
        }
        if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0) break;
        iVar3 = tbc_call((const void *)tbc_fn_f031d, 0xf30,0xe016);
        if (iVar3 != 0) {
          return 1;
        }
      }
      iVar3 = tbc_call((const void *)tbc_fn_f031d, 0xf3c,0xe016);
    } while (iVar3 == 0);
  }
  else {
    if (*(int *)(uintptr_t)(0x1bf6) == 5) {
      *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = 5;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0xff;
      uStack_a = uStack_a | 1;
      uStack_c = uVar1 | 0x306 | *(int *)(uintptr_t)(0x1be6) << 0xe;
    }
    else {
      uVar2 = tbc_call((const void *)tbc_fn_ea32c, *(uint16_t *)(uintptr_t)(0x1bfc));
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = uVar2;
      *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = (char)*(uint16_t *)(uintptr_t)(0x1bf6);
      if (*(int *)(uintptr_t)(0x1bf6) != 4) {
        tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1a28) / 4);
      }
      uStack_a = uStack_a & 0xfffe;
      uStack_c = uStack_c & 0x2fff | 0x4000;
    }
    tbc_call((const void *)tbc_fn_e3f40, auStack_18,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f40, auStack_1e,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f40, auStack_24,unaff_SS);
    tbc_call((const void *)tbc_fn_e4007, aiStack_2a,unaff_SS);
    tbc_call((const void *)tbc_fn_e4007, aiStack_2a,unaff_SS);
    tbc_call((const void *)tbc_fn_e3f74, aiStack_2a,unaff_SS);
    do {
      while( true ) {
        iStack_40 = aiStack_2a[0] + 10;
        tbc_call((const void *)tbc_strobe_load_pipeline, auStack_18,unaff_SS);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = uStack_c;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = *(uint16_t *)(uintptr_t)(0x1be4);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = *(uint16_t *)(uintptr_t)(0x1be2);
        if (*(int *)(uintptr_t)(0x1bf6) == 5) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = uStack_a;
        }
        else {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = uStack_a;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
        }
        for (uStack_42 = 0; uStack_42 < 3; uStack_42 = uStack_42 + 1) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
        for (; iStack_40 != 0; iStack_40 = iStack_40 + -1) {
          tbc_call((const void *)tbc_fn_ea43d, 1);
        }
        iVar3 = tbc_call((const void *)tbc_fn_f03dd, 2);
        if (iVar3 != 0) {
          return 1;
        }
        if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0) break;
        iVar3 = tbc_call((const void *)tbc_fn_f031d, 0xf47,0xe016);
        if (iVar3 != 0) {
          return 1;
        }
      }
      iVar3 = tbc_call((const void *)tbc_fn_f031d, 0xf53,0xe016);
    } while (iVar3 == 0);
  }
  return 1;
}

/** @brief tbc_fn_ea32c @ e000:a32c (phys 0xEA32C, 0xEA32C..0xEA351, 38 B) */
void tbc_fn_ea32c(void)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    (void)uVar1;
    (void)uVar2;
  uVar2 = 0;
  uVar1 = 2000;
  tbc_call((const void *)tbc_fn_eae74, 0xff00,0xffff);
  tbc_call((const void *)tbc_fn_eae2a, uVar1,uVar2);
  return;
}

/** @brief tbc_corct_table_load_linear @ e000:a352 (phys 0xEA352, 0xEA352..0xEA3DA, 137 B) */
void tbc_corct_table_load_linear(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_1c = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_1c;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  local_e = 0;
  uStack_c = 0;
  uStack_a = 0;
  tbc_call((const void *)tbc_strobe_load_pipeline, &local_e,unaff_SS);
  for (uStack_1c = 0; uStack_1c < 0x100; uStack_1c = uStack_1c + 1) {
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = uStack_1c << 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = uStack_1c;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 7;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  }
  return;
}

/** @brief tbc_fn_ea3dc @ e000:a3dc (phys 0xEA3DC, 0xEA3DC..0xEA409, 46 B) */
void tbc_fn_ea3dc(void)
{
    uint32_t uVar1 = 0;
    (void)uVar1;
  uVar1 = tbc_call((const void *)tbc_fn_eaeb4, 4,0);
  tbc_call((const void *)tbc_fn_eade2, uVar1);
  return;
}

/** @brief tbc_fn_ea40a @ e000:a40a (phys 0xEA40A, 0xEA40A..0xEA43C, 51 B) */
void tbc_fn_ea40a(void)
{
  tbc_call((const void *)tbc_fn_eadf1, 0xf,0);
  tbc_call((const void *)tbc_fn_eaecd, 4,0);
  return;
}

/** @brief tbc_fn_ea43d @ e000:a43d (phys 0xEA43D, 0xEA43D..0xEA477, 59 B) */
void tbc_fn_ea43d(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x62) = param_1 * 2000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0xc000;
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) & 0x8000) == 0x8000);
  return;
}

/** @brief tbc_fn_ea478 @ e000:a478 (phys 0xEA478, 0xEA478..0xEA53E, 199 B) */
uint32_t tbc_fn_ea478(uint16_t param_1,uint16_t param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    char in_SF = 0;
    char in_OF = 0;
    uint32_t uVar3 = 0;
    uint32_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)in_SF;
    (void)in_OF;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
  uVar4 = CONCAT22(param_2,param_1);
  tbc_call((const void *)tbc_fn_eae00, 1,0);
  if (in_OF != in_SF) {
    uVar3 = tbc_call((const void *)tbc_fn_eae2a, 2,0);
    do {
      uVar6 = 0;
      uVar5 = 2;
      uVar4 = uVar3;
      tbc_call((const void *)tbc_fn_eae2a, uVar3);
      tbc_call((const void *)tbc_fn_eade2, uVar4);
      uVar4 = tbc_call((const void *)tbc_fn_eae2a, uVar5,uVar6);
      uVar3 = tbc_call((const void *)tbc_fn_eaee6, uVar3);
      tbc_call((const void *)tbc_fn_eae00, uVar4);
      if (in_OF != in_SF) {
        iVar2 = -(int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
        uVar1 = (uint16_t)(uintptr_t)((int)(uintptr_t)uVar3 != 0);
        in_OF = SBORROW2(iVar2,uVar1);
        in_SF = (int)(uintptr_t)(iVar2 - uVar1) < 0;
      }
      tbc_call((const void *)tbc_fn_eae00, 1,0);
      uVar3 = uVar4;
    } while (in_OF != in_SF);
  }
  return uVar4;
}

/** @brief tbc_fn_ea53f @ e000:a53f (phys 0xEA53F, 0xEA53F..0xEA612, 212 B) */
void tbc_fn_ea53f(uint16_t *param_1,int param_2,uint16_t *param_3,uint16_t *param_4)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    uint32_t uVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)puVar1;
    (void)iVar2;
    (void)puVar3;
    (void)uVar4;
    (void)uVar5;
  for (iVar2 = 0; iVar2 < param_2; iVar2 = iVar2 + 1) {
  }
  uVar5 = tbc_call((const void *)tbc_fn_eae2a, param_2,param_2 >> 0xf);
  *param_3 = (int)(uintptr_t)uVar5;
  ((uint16_t *)(uintptr_t)(param_3))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  for (iVar2 = 0; puVar1 = param_1, iVar2 < param_2; iVar2 = iVar2 + 1) {
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    puVar3 = (uint16_t *)(uintptr_t)(param_1);
    param_1 = (uint16_t *)CONCAT22(uVar4,puVar3 + 2);
    uVar5 = tbc_call((const void *)tbc_fn_eaee6, *puVar1,puVar3[1]);
    tbc_call((const void *)tbc_fn_eae74, uVar5);
  }
  uVar5 = tbc_call((const void *)tbc_fn_eae2a, param_2 + -1,param_2 + -1 >> 0xf);
  uVar5 = tbc_call((const void *)tbc_fn_ea478, uVar5);
  *param_4 = (int)(uintptr_t)uVar5;
  ((uint16_t *)(uintptr_t)(param_4))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  return;
}

/** @brief tbc_fn_ea613 @ e000:a613 (phys 0xEA613, 0xEA613..0xEA634, 34 B) */
void tbc_fn_ea613(char *param_1,char *param_2)
{
    char cVar1 = 0;
    char * pcVar2 = 0;
    char * pcVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)cVar1;
    (void)pcVar2;
    (void)pcVar3;
  do {
    pcVar3 = param_2;
    pcVar2 = param_1;
    param_1 = (char *)CONCAT22(TBC_HI16(param_1),(char *)(uintptr_t)(param_1) + 1);
    param_2 = (char *)CONCAT22(TBC_HI16(param_2),(char *)(uintptr_t)(param_2) + 1);
    cVar1 = *pcVar3;
    *pcVar2 = cVar1;
  } while (cVar1 != '\0');
  return;
}

/** @brief tbc_fn_ea635 @ e000:a635 (phys 0xEA635, 0xEA635..0xEA66A, 54 B) */
void tbc_fn_ea635(char *param_1,char *param_2)
{
    char cVar1 = 0;
    char * pcVar2 = 0;
    char * pcVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)cVar1;
    (void)pcVar2;
    (void)pcVar3;
  while (*param_1 != '\0') {
    param_1 = (char *)CONCAT22(TBC_HI16(param_1),(char *)(uintptr_t)(param_1) + 1);
  }
  do {
    pcVar3 = param_2;
    pcVar2 = param_1;
    param_1 = (char *)CONCAT22(TBC_HI16(param_1),(char *)(uintptr_t)(param_1) + 1);
    param_2 = (char *)CONCAT22(TBC_HI16(param_2),(char *)(uintptr_t)(param_2) + 1);
    cVar1 = *pcVar3;
    *pcVar2 = cVar1;
  } while (cVar1 != '\0');
  return;
}

/** @brief tbc_fn_ea66b @ e000:a66b (phys 0xEA66B, 0xEA66B..0xEA685, 27 B) */
void tbc_fn_ea66b(void)
{
  tbc_call((const void *)tbc_fn_ea6a2, 0);
  return;
}

/** @brief tbc_fn_ea686 @ e000:a686 (phys 0xEA686, 0xEA686..0xEA6A1, 28 B) */
void tbc_fn_ea686(void)
{
  tbc_call((const void *)tbc_fn_ea6a2, 1);
  return;
}

/** @brief tbc_fn_ea6a2 @ e000:a6a2 (phys 0xEA6A2, 0xEA6A2..0xEAA08, 871 B) */
void tbc_fn_ea6a2(int param_1,uint8_t *param_2,uint32_t *param_3)
{
    uint32_t uVar1 = 0;
    uint8_t * pbVar2 = 0;
    char * pcVar3 = 0;
    uint8_t * pbVar4 = 0;
    uint8_t * pbVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_SS = 0;
    char local_1c [2] = {0};
    char * local_1a = 0;
    uint8_t * pbStack_16 = 0;
    uint8_t * local_12 = 0;
    uint8_t bStack_e = 0;
    uint8_t uStack_d = 0;
    uint8_t * local_c = 0;
    uint32_t _local_1a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)pbVar2;
    (void)pcVar3;
    (void)pbVar4;
    (void)pbVar5;
    (void)uVar6;
    (void)unaff_SS;
    (void)local_1c;
    (void)local_1a;
    (void)pbStack_16;
    (void)local_12;
    (void)bStack_e;
    (void)uStack_d;
    (void)local_c;
    (void)_local_1a;
  local_c = (char *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10),(uint32_t *)(uintptr_t)(param_3) + 1);
  local_12 = (uint8_t *)(uintptr_t)*param_3;
  while (pbVar4 = local_12, pbVar2 = param_2, *local_12 != 0) {
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)local_12 >> 0x10);
    pbVar5 = (uint8_t *)(uintptr_t)(local_12);
    pbStack_16 = local_12;
    if (*local_12 == 0x25) {
      local_12 = (uint8_t *)CONCAT22(uVar6,pbVar5 + 1);
      uStack_d = 0x20;
      if (*local_12 == 0x2d) {
        local_12 = (uint8_t *)CONCAT22(uVar6,pbVar5 + 2);
      }
      if ((0x2f < *local_12) && (*local_12 < 0x3a)) {
        if (*local_12 == 0x30) {
          uStack_d = 0x30;
        }
        tbc_call((const void *)tbc_fn_eaa09, &local_12,unaff_SS);
      }
      if (*local_12 == 0x2e) {
        local_12 = (uint8_t *)CONCAT22(TBC_HI16(local_12),(uint8_t *)(uintptr_t)(local_12) + 1);
        if ((0x2f < *local_12) && (*local_12 < 0x3a)) {
          tbc_call((const void *)tbc_fn_eaa09, &local_12,unaff_SS);
        }
      }
      if (*local_12 == 0x6c) {
        local_12 = (uint8_t *)CONCAT22(TBC_HI16(local_12),(uint8_t *)(uintptr_t)(local_12) + 1);
      }
      pbVar4 = local_12;
      local_12 = (uint8_t *)CONCAT22(TBC_HI16(local_12),(uint8_t *)(uintptr_t)(local_12) + 1);
      bStack_e = *pbVar4;
      _local_1a = (char *)CONCAT22(unaff_SS,local_1c);
      if (bStack_e == 0x25) {
        if (param_1 == 0) {
          tbc_call((const void *)tbc_fn_eb820, 0x25);
        }
        else {
          param_2 = (uint8_t *)CONCAT22(TBC_HI16(param_2),(uint8_t *)(uintptr_t)(param_2) + 1);
          *pbVar2 = 0x25;
        }
      }
      else if (bStack_e == 99) {
        local_1c[0] = *local_c;
        tbc_call((const void *)tbc_fn_eac42, local_1c,unaff_SS);
        local_c = (char *)CONCAT22(TBC_HI16(local_c),(char *)(uintptr_t)(local_c) + 2);
      }
      else if (bStack_e == 100) {
        tbc_call((const void *)tbc_fn_eaa63, &local_c,unaff_SS);
        tbc_call((const void *)tbc_fn_eac42, (char *)(uintptr_t)(_local_1a),(int)(uintptr_t)((uint32_t)(uintptr_t)_local_1a >> 0x10));
      }
      else if (bStack_e == 0x6f) {
        tbc_call((const void *)tbc_fn_eaa63, &local_c,unaff_SS);
        tbc_call((const void *)tbc_fn_eac42, (char *)(uintptr_t)(_local_1a),(int)(uintptr_t)((uint32_t)(uintptr_t)_local_1a >> 0x10));
      }
      else if (bStack_e == 0x73) {
        _local_1a = *(char **)(uintptr_t)(local_c);
        do {
          pcVar3 = _local_1a;
          uVar1 = (uint32_t)(uintptr_t)_local_1a >> 0x10;
          _local_1a = (char *)CONCAT22((int)(uintptr_t)uVar1,local_1a + 1);
        } while (*pcVar3 != '\0');
        tbc_call((const void *)tbc_fn_eac42, (int)*(uint32_t *)(uintptr_t)(local_c),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(local_c) >> 0x10));
        local_c = (char *)CONCAT22(TBC_HI16(local_c),(char *)(uintptr_t)(local_c) + 4);
      }
      else if (bStack_e == 0x75) {
        tbc_call((const void *)tbc_fn_eaa63, &local_c,unaff_SS);
        tbc_call((const void *)tbc_fn_eac42, (char *)(uintptr_t)(_local_1a),(int)(uintptr_t)((uint32_t)(uintptr_t)_local_1a >> 0x10));
      }
      else if (bStack_e == 0x78) {
        tbc_call((const void *)tbc_fn_eaa63, &local_c,unaff_SS);
        tbc_call((const void *)tbc_fn_eac42, (char *)(uintptr_t)(_local_1a),(int)(uintptr_t)((uint32_t)(uintptr_t)_local_1a >> 0x10));
      }
      else {
        while( true ) {
          pbVar4 = pbStack_16;
          pbVar2 = param_2;
          if ((uint8_t *)(uintptr_t)(local_12) <= (uint8_t *)(uintptr_t)(pbStack_16)) break;
          if (param_1 == 0) {
            pbStack_16 = (uint8_t *)CONCAT22(TBC_HI16(pbStack_16),(uint8_t *)(uintptr_t)(pbStack_16) + 1);
            tbc_call((const void *)tbc_fn_eb820, *pbVar4);
          }
          else {
            param_2 = (uint8_t *)CONCAT22(TBC_HI16(param_2),(uint8_t *)(uintptr_t)(param_2) + 1);
            pbStack_16 = (uint8_t *)CONCAT22(TBC_HI16(pbStack_16),(uint8_t *)(uintptr_t)(pbStack_16) + 1);
            *pbVar2 = *pbVar4;
          }
        }
      }
    }
    else if (param_1 == 0) {
      local_12 = (uint8_t *)CONCAT22(uVar6,pbVar5 + 1);
      tbc_call((const void *)tbc_fn_eb820, *pbVar4);
    }
    else {
      param_2 = (uint8_t *)CONCAT22(TBC_HI16(param_2),(uint8_t *)(uintptr_t)(param_2) + 1);
      local_12 = (uint8_t *)CONCAT22(uVar6,pbVar5 + 1);
      *pbVar2 = *pbVar4;
    }
  }
  if (param_1 != 0) {
    *param_2 = 0;
  }
  return;
}

/** @brief tbc_fn_eaa09 @ e000:aa09 (phys 0xEAA09, 0xEAA09..0xEAA62, 90 B) */
int tbc_fn_eaa09(uint32_t *param_1)
{
    uint8_t * pbVar1 = 0;
    uint8_t * uStack_e = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)pbVar1;
    (void)uStack_e;
    (void)iStack_a;
  uStack_e = (uint8_t *)(uintptr_t)*param_1;
  iStack_a = 0;
  while (((pbVar1 = uStack_e, *uStack_e != 0 && (0x2f < *uStack_e)) && (*uStack_e < 0x3a))) {
    uStack_e = (uint8_t *)CONCAT22(TBC_HI16(uStack_e),(uint8_t *)(uintptr_t)(uStack_e) + 1);
    iStack_a = iStack_a * 10 + (uint16_t)*pbVar1 + -0x30;
  }
  *(uint8_t **)(uintptr_t)(param_1) = (uint8_t *)(uintptr_t)(uStack_e);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)(uint32_t *)(uintptr_t)(param_1) + 2) = TBC_HI16(uStack_e);
  return iStack_a;
}

/** @brief tbc_fn_eaa63 @ e000:aa63 (phys 0xEAA63, 0xEAA63..0xEAC41, 479 B) */
void tbc_fn_eaa63(int *param_1,int param_2,int param_3,uint16_t param_4,uint32_t *param_5,int *param_6)
{
    int * piVar1 = 0;
    char * pcVar2 = 0;
    int iVar3 = 0;
    int in_DX = 0;
    int * piVar4 = 0;
    uint16_t uVar5 = 0;
    bool bVar6 = 0;
    uint8_t uVar7 = 0;
    char cVar8 = 0;
    char cVar9 = 0;
    uint32_t uVar10 = 0;
    uint32_t uVar11 = 0;
    int iStack_1a = 0;
    int iStack_18 = 0;
    char cStack_15 = 0;
    char * pcStack_14 = 0;
    int iStack_10 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)piVar1;
    (void)pcVar2;
    (void)iVar3;
    (void)in_DX;
    (void)piVar4;
    (void)uVar5;
    (void)bVar6;
    (void)uVar7;
    (void)cVar8;
    (void)cVar9;
    (void)uVar10;
    (void)uVar11;
    (void)iStack_1a;
    (void)iStack_18;
    (void)cStack_15;
    (void)pcStack_14;
    (void)iStack_10;
  piVar4 = (int *)(uintptr_t)(param_1);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if (param_3 == 0) {
    cVar9 = false;
    cVar8 = (int)(uintptr_t)param_4 < 0;
    bVar6 = param_4 == 0;
    if (bVar6) {
      iStack_1a = **(int **)(uintptr_t)(param_1);
      cVar9 = SBORROW2(in_DX,in_DX);
      cVar8 = false;
      bVar6 = true;
      iStack_18 = 0;
      uVar10 = *(uint32_t *)(uintptr_t)(param_1);
      *param_1 = (int)(uintptr_t)uVar10 + 2;
      piVar4[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
    }
    else {
      iStack_1a = **(int **)(uintptr_t)(param_1);
      iStack_18 = iStack_1a >> 0xf;
      uVar10 = *(uint32_t *)(uintptr_t)(param_1);
      *param_1 = (int)(uintptr_t)uVar10 + 2;
      piVar4[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
    }
  }
  else {
    cVar9 = false;
    cVar8 = (int)(uintptr_t)param_4 < 0;
    bVar6 = param_4 == 0;
    if (bVar6) {
      piVar1 = *(int **)(uintptr_t)(param_1);
      iStack_1a = *piVar1;
      iStack_18 = ((int *)(uintptr_t)(piVar1))[1];
      uVar10 = *(uint32_t *)(uintptr_t)(param_1);
      *param_1 = (int)(uintptr_t)uVar10 + 4;
      piVar4[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
    }
    else {
      piVar1 = *(int **)(uintptr_t)(param_1);
      iStack_1a = *piVar1;
      iStack_18 = ((int *)(uintptr_t)(piVar1))[1];
      uVar10 = *(uint32_t *)(uintptr_t)(param_1);
      *param_1 = (int)(uintptr_t)uVar10 + 4;
      piVar4[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
    }
  }
  uVar10 = CONCAT22(iStack_18,iStack_1a);
  tbc_call((const void *)tbc_fn_eae00, 0,0);
  uVar7 = (param_4 & (!bVar6 && cVar9 == cVar8)) == 0;
  if ((bool)uVar7) {
    cStack_15 = ' ';
  }
  else {
    cStack_15 = '-';
    uVar10 = tbc_call((const void *)tbc_fn_eaee6, iStack_1a,iStack_18);
  }
  iStack_10 = 0;
  pcStack_14 = (char *)(uintptr_t)*param_5;
  while( true ) {
    pcVar2 = pcStack_14;
    uVar11 = tbc_call((const void *)tbc_fn_eaf06, param_2,param_2 >> 0xf);
    tbc_call((const void *)tbc_fn_eae23);
    if ((bool)uVar7) break;
    iVar3 = tbc_call((const void *)tbc_fn_eaf2f, param_2,param_2 >> 0xf);
    if (iVar3 < 10) {
      cVar8 = '0';
    }
    else {
      cVar8 = '7';
    }
    pcStack_14 = (char *)CONCAT22(TBC_HI16(pcStack_14),(char *)(uintptr_t)(pcStack_14) + -1);
    *pcVar2 = (char)iVar3 + cVar8;
    iStack_10 = iStack_10 + 1;
    uVar7 = iStack_10 == 0;
    uVar10 = uVar11;
  }
  tbc_call((const void *)tbc_fn_eaef5, 9,0);
  cVar8 = tbc_call((const void *)tbc_fn_eade2, uVar10);
  *pcStack_14 = cVar8;
  iVar3 = iStack_10 + 1;
  if (cStack_15 == '-') {
    pcStack_14 = (char *)CONCAT22(TBC_HI16(pcStack_14),(char *)(uintptr_t)(pcStack_14) + -1);
    *pcStack_14 = '-';
    iVar3 = iStack_10 + 2;
  }
  iStack_10 = iVar3;
  *(char **)(uintptr_t)(param_5) = (char *)(uintptr_t)(pcStack_14);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)(uint32_t *)(uintptr_t)(param_5) + 2) = (int)(uintptr_t)((uint32_t)(uintptr_t)pcStack_14 >> 0x10);
  *param_6 = iStack_10;
  return;
}

/** @brief tbc_fn_eac42 @ e000:ac42 (phys 0xEAC42, 0xEAC42..0xEAD40, 255 B) */
void tbc_fn_eac42(uint8_t *param_1,int param_2,int param_3,int param_4,uint8_t param_5,int param_6 ,int *param_7)
{
    uint8_t * puVar1 = 0;
    int iStack_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)puVar1;
    (void)iStack_c;
    (void)iStack_a;
  if (param_2 < param_3) {
    iStack_a = param_3 - param_2;
  }
  else {
    iStack_a = 0;
  }
  if ((param_4 == 0) && (0 < iStack_a)) {
    for (iStack_c = 0; iStack_c < iStack_a; iStack_c = iStack_c + 1) {
      if (param_6 == 0) {
        tbc_call((const void *)tbc_fn_eb820, param_5);
      }
      else {
        puVar1 = *(uint8_t **)(uintptr_t)(param_7);
        *param_7 = *param_7 + 1;
        *puVar1 = param_5;
      }
    }
  }
  for (iStack_c = 0; iStack_c < param_2; iStack_c = iStack_c + 1) {
    if (param_6 == 0) {
      tbc_call((const void *)tbc_fn_eb820, *param_1);
    }
    else {
      puVar1 = *(uint8_t **)(uintptr_t)(param_7);
      *param_7 = *param_7 + 1;
      *puVar1 = *param_1;
    }
    param_1 = (uint8_t *)CONCAT22(TBC_HI16(param_1),(uint8_t *)(uintptr_t)(param_1) + 1);
  }
  if ((param_4 != 0) && (0 < iStack_a)) {
    for (iStack_c = 0; iStack_c < iStack_a; iStack_c = iStack_c + 1) {
      if (param_6 == 0) {
        tbc_call((const void *)tbc_fn_eb820, param_5);
      }
      else {
        puVar1 = *(uint8_t **)(uintptr_t)(param_7);
        *param_7 = *param_7 + 1;
        *puVar1 = param_5;
      }
    }
  }
  return;
}

/** @brief tbc_fn_ead41 @ e000:ad41 (phys 0xEAD41, 0xEAD41..0xEAD5F, 31 B) */
void tbc_fn_ead41(uint16_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) & ~param_1;
  return;
}

/** @brief tbc_fn_ead60 @ e000:ad60 (phys 0xEAD60, 0xEAD60..0xEAD7C, 29 B) */
void tbc_fn_ead60(uint16_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) | param_1;
  return;
}

/** @brief tbc_fn_ead7d @ e000:ad7d (phys 0xEAD7D, 0xEAD7D..0xEADE1, 101 B) */
void tbc_fn_ead7d(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 7;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = 0xff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) = 0x18;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) = 8;
  tbc_call((const void *)tbc_FUN_f000_06b4);
  return;
}

