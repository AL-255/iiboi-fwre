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

/** @brief ex_strobe_vco_e453f @ e000:453f (phys 0xE453F, 0xE453F..0xE45AE, 111 B) */
void ex_strobe_vco_e453f(int *arg0,int arg1,uint8_t *arg2)
{
    int * int_ptr = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint8_t * word_ptr = 0;
    int * int_ptr_1 = 0;
    int * int_ptr_2 = 0;
    int * int_ptr_3 = 0;
    uint16_t val_2 = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)int_ptr;
    (void)val_1;
    (void)idx;
    (void)idx_1;
    (void)word_ptr;
    (void)int_ptr_1;
    (void)int_ptr_2;
    (void)int_ptr_3;
    (void)val_2;
    (void)val;
  val_1 = 0xaaaa;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  int_ptr_1 = (int *)(uintptr_t)(arg0);
  int_ptr_2 = int_ptr_1;
  for (idx = arg1; idx_1 = arg1, int_ptr_3 = int_ptr_1, idx != 0; idx = idx + -1) {
    int_ptr = int_ptr_2;
    int_ptr_2 = int_ptr_2 + 1;
    *int_ptr = -0x5556;
  }
  do {
    int_ptr_2 = int_ptr_3 + 1;
    word_ptr = (uint8_t *)(uintptr_t)(arg2);
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
    if (*int_ptr_3 != -0x5556) goto lbl;
    *int_ptr_3 = 0x5555;
    idx_1 = idx_1 + -1;
    int_ptr_3 = int_ptr_2;
  } while (idx_1 != 0);
  val_1 = 0x5555;
  do {
    int_ptr_3 = int_ptr_1;
    int_ptr_2 = int_ptr_3 + 1;
    if (*int_ptr_3 != 0x5555) goto lbl;
    arg1 = arg1 + -1;
    int_ptr_1 = int_ptr_2;
  } while (arg1 != 0);
  *arg2 = 0x30;
  *(uint16_t *)(uintptr_t)(word_ptr + 6) = 0x5555;
  *(uint16_t *)(uintptr_t)(word_ptr + 10) = 0x5555;
lbl_1:
  *(int **)(uintptr_t)(word_ptr + 2) = int_ptr_3;
  *(uint16_t *)(uintptr_t)(word_ptr + 4) = val_2;
  return;
lbl:
  int_ptr_3 = int_ptr_2 + -1;
  *arg2 = 0x32;
  *(uint16_t *)(uintptr_t)(word_ptr + 6) = val_1;
  *(int *)(uintptr_t)(word_ptr + 10) = *int_ptr_3;
  goto lbl_1;
}

/** @brief ex_strobe_vco_e45af @ e000:45af (phys 0xE45AF, 0xE45AF..0xE45CD, 31 B) */
void ex_strobe_vco_e45af(uint16_t *arg0,uint16_t *arg1,int arg2)
{
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t * word_ptr_2 = 0;
    uint16_t * word_ptr_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)word_ptr_2;
    (void)word_ptr_3;
  word_ptr_2 = (uint16_t *)(uintptr_t)(arg0);
  word_ptr_3 = (uint16_t *)(uintptr_t)(arg1);
  for (; arg2 != 0; arg2 = arg2 + -1) {
    word_ptr_1 = word_ptr_3;
    word_ptr_3 = word_ptr_3 + 1;
    word_ptr = word_ptr_2;
    word_ptr_2 = word_ptr_2 + 1;
    *word_ptr_1 = *word_ptr;
  }
  return;
}

/** @brief exerciser_measure_vco_freq @ e000:45ce (phys 0xE45CE, 0xE45CE..0xE4721, 340 B) */
bool exerciser_measure_vco_freq(uint16_t arg0,int arg1,uint16_t *arg2)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)seg_ds;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)val_2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0;
  if (arg1 == 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x6020;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = 0x6030;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5c) = arg0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 0xffff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc005;
  tbc_call((const void *)crt_delay_ms_upper, 1);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xe006;
  val_2 = 1;
  val_1 = 0x86a0;
  tbc_call((const void *)crt_upper_fmt_str_eae74, 0x80,0);
  idx = tbc_call((const void *)crt_upper_fmt_str_eaf06, val_1,val_2);
  tbc_call((const void *)crt_delay_ms_upper, idx + 1);
  flag = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) & 0x8000) != 0x8000;
  if (flag) {
    val = tbc_call((const void *)crt_upper_fmt_str_eaeb4, 8,0);
    tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xff,0);
    val = tbc_call((const void *)crt_upper_fmt_str_eade2, val);
    *arg2 = (int)(uintptr_t)val;
    ((uint16_t *)(uintptr_t)(arg2))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  }
  return flag;
}

/** @brief exerciser_strobe_delay_apply @ e000:4722 (phys 0xE4722, 0xE4722..0xE4A40, 799 B) */
bool exerciser_strobe_delay_apply(int arg0,uint16_t arg1,uint16_t arg2,int arg3,int arg4, uint16_t *arg5,uint16_t arg6)
{
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_2 = 0;
    uint8_t val_3 = 0;
    bool flag = 0;
    uint32_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    uint16_t val_7 = 0;
    uint16_t val = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_2;
    (void)val_3;
    (void)flag;
    (void)val_4;
    (void)val_5;
    (void)val_6;
    (void)val_7;
    (void)val;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)tmp_var;
    (void)slot_1;
    (void)slot;
    (void)tmp_var_1;
    (void)slot_7;
    (void)slot_6;
  if (arg3 == 5) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0xff;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0x4c;
    *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = (char)arg3;
  }
  val_1 = (arg6 & 1) << 7;
  slot_4 = val_1 | 0x6022;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = slot_4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 0x5387;
  if (arg3 == 5) {
    slot_4 = val_1 | 0x6023;
    if (arg4 == 2) {
      slot_5 = 0x8386;
    }
    else {
      slot_5 = 0x4386;
    }
  }
  else {
    slot_5 = 0x4386;
  }
  slot_4 = slot_4 | (arg2 & 1) << 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = arg1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x58) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5a) = 0xffff;
  tmp_var_1 = 0;
  slot_7 = 0;
  slot_6 = 0;
  if ((arg3 == 5) && (arg4 == 1)) {
    slot_1 = -arg0 & 0xfffc;
  }
  else {
    slot_1 = arg0 * -4;
  }
  slot = 0xffff;
  tmp_var = 0;
  tbc_call((const void *)strobe_load_pipeline_impl, &tmp_var,seg_ss);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = slot_5;
  if (arg3 == 5) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = slot_4;
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = slot_4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
  }
  val = 0x5f5;
  val_7 = 0xe100;
  val_6 = 0;
  val_5 = 0x106;
  val_2 = 0;
  val_3 = 1;
  tbc_call((const void *)crt_upper_fmt_str_eae74, arg1,0);
  tbc_call((const void *)crt_upper_fmt_str_eae74, val_5,val_6);
  idx = tbc_call((const void *)crt_upper_fmt_str_eaf06, val_7,val);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x5e) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
  slot_3 = 0;
  slot_2 = 0;
  while( true ) {
    tbc_call((const void *)crt_upper_fmt_str_eaef5, 3,0);
    if (((bool)val_2 || (bool)val_3) || (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) != 0)) break;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
    flag = 0xfffe < slot_3;
    slot_3 = slot_3 + 1;
    val_2 = CARRY2(slot_2,(uint16_t)(uintptr_t)flag);
    slot_2 = slot_2 + flag;
    val_3 = slot_2 == 0;
  }
  tbc_call((const void *)crt_delay_ms_upper, idx + 2);
  flag = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) != 0x8000;
  val_5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg5 >> 0x10);
  if (flag) {
    val_4 = tbc_call((const void *)crt_upper_fmt_str_eaeb4, 8,0);
    tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xff,0);
    val_4 = tbc_call((const void *)crt_upper_fmt_str_eade2, val_4);
    *arg5 = (int)(uintptr_t)val_4;
    ((uint16_t *)(uintptr_t)(arg5))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10);
  }
  else {
    *arg5 = 0;
    ((uint16_t *)(uintptr_t)(arg5))[1] = 0;
  }
  return flag;
}

/** @brief ex_strobe_vco_e4a41 @ e45c:0481 (phys 0xE4A41, 0xE4A41..0xE57BE, 3454 B) */
uint16_t ex_strobe_vco_e4a41(uint16_t arg0,int arg1,int arg2,int arg3,uint32_t arg4)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    long val32 = 0;
    uint32_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t slot_34 = 0;
    uint16_t slot_33 = 0;
    uint8_t frame_buf_4 [6] = {0};
    uint16_t slot_32 = 0;
    uint16_t slot_31 = 0;
    uint16_t slot_30 = 0;
    uint16_t slot_29 = 0;
    uint16_t slot_28 = 0;
    uint16_t slot_27 = 0;
    uint16_t slot_26 = 0;
    uint16_t slot_25 = 0;
    uint16_t slot_24 = 0;
    uint16_t slot_23 = 0;
    uint16_t slot_22 = 0;
    uint32_t slot_21 = 0;
    uint16_t slot_20 = 0;
    uint16_t slot_19 = 0;
    uint16_t slot_18 = 0;
    uint16_t slot_17 = 0;
    uint16_t slot_16 = 0;
    int slot_8 = 0;
    uint16_t slot_15 = 0;
    int slot_7 = 0;
    uint16_t slot_14 = 0;
    int slot_6 = 0;
    uint32_t slot_13 = 0;
    uint16_t frame_buf_3 [16] = {0};
    uint16_t frame_buf_2 [16] = {0};
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    int slot_5 = 0;
    uint16_t slot_10 = 0;
    uint16_t slot_9 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint8_t frame_buf_1 [20] = {0};
    uint8_t frame_buf [62] = {0};
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag;
    (void)val32;
    (void)val_2;
    (void)val_3;
    (void)slot_34;
    (void)slot_33;
    (void)frame_buf_4;
    (void)slot_32;
    (void)slot_31;
    (void)slot_30;
    (void)slot_29;
    (void)slot_28;
    (void)slot_27;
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
    (void)slot_8;
    (void)slot_15;
    (void)slot_7;
    (void)slot_14;
    (void)slot_6;
    (void)slot_13;
    (void)frame_buf_3;
    (void)frame_buf_2;
    (void)slot_12;
    (void)slot_11;
    (void)slot_5;
    (void)slot_10;
    (void)slot_9;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)sp_slot;
  slot_17 = 0;
  slot_18 = 0;
  slot_19 = 0;
  slot_20 = 0;
  TBC_LO16(slot_21) = 0xfbc0;
  TBC_HI16(slot_21) = 0x39;
  slot_22 = 0;
  slot_24 = 0;
  slot_23 = 2;
  slot_28 = 0;
  slot_30 = 0x400;
  slot_29 = 0;
  slot_25 = 0;
  slot_27 = 5000;
  slot_26 = 0;
  for (slot_9 = 0; slot_9 < 0x191; slot_9 = slot_9 + 0x32) {
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0147, 0x14);
    if (idx != 0) {
      return 1;
    }
  }
  for (slot_9 = 0; slot_9 < 0x201; slot_9 = slot_9 + 0x40) {
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0147, slot_9 + 0x14);
    if (idx != 0) {
      return 1;
    }
  }
  val_1 = (uint16_t)(uintptr_t)arg4;
  val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg4 >> 0x10);
  if (arg1 == 4) {
    tbc_call((const void *)ex_menu_plot_ea635, val_1,val_3);
  }
  else if (arg3 == 0) {
    tbc_call((const void *)ex_menu_plot_ea635, val_1,val_3);
  }
  else {
    tbc_call((const void *)ex_menu_plot_ea635, val_1,val_3);
  }
  idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d);
  if (idx == 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
    tbc_call((const void *)strobe_load_pipeline_impl, &slot_19,seg_ss);
    do {
      if (arg1 == 4) {
        slot_2 = 0x10;
        slot_3 = 0;
        slot_11 = 0x400;
        slot_12 = 1;
      }
      else {
        if (arg3 == 0) {
          slot_2 = 0x100;
          slot_3 = 0x80;
          slot_11 = 0x400;
          slot_12 = 1;
        }
        else {
          slot_2 = 1;
          slot_3 = -0x8000;
          slot_11 = 0x800;
          slot_12 = 4;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      slot_4 = slot_3;
      for (slot_9 = 0; slot_9 < 0x100; slot_9 = slot_9 + 1) {
        if (arg1 == 4) {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = slot_4;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
        }
        else {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + arg1 * 0x10 + 0x7000) = slot_4;
        }
        slot_14 = 0;
        slot_6 = 0;
        for (slot_10 = 0; slot_10 < slot_12; slot_10 = slot_10 + 1) {
          tbc_call((const void *)exerciser_strobe_delay_apply, slot_10 + 0x15c);
          flag = CARRY2(slot_14,slot_16);
          slot_14 = slot_14 + slot_16;
          slot_6 = slot_6 + slot_8 + (uint16_t)(uintptr_t)flag;
        }
        if (arg1 == 4) {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = slot_3;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
        }
        else {
          *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + arg1 * 0x10 + 0x7000) = slot_3;
        }
        slot_15 = 0;
        slot_7 = 0;
        for (slot_10 = 0; slot_10 < slot_12; slot_10 = slot_10 + 1) {
          tbc_call((const void *)exerciser_strobe_delay_apply, slot_10 + 0x15c);
          flag = CARRY2(slot_15,slot_16);
          slot_15 = slot_15 + slot_16;
          slot_7 = slot_7 + slot_8 + (uint16_t)(uintptr_t)flag;
        }
        if (slot_9 == 0) {
          if (arg1 == 4) {
            slot_1 = 0x1ae;
          }
          else {
            slot_1 = 0x82;
          }
        }
        else {
          if (arg1 == 4) {
            tbc_call((const void *)crt_upper_fmt_str_eaee6, slot_14,slot_6);
            slot = tbc_call((const void *)crt_upper_fmt_str_eaf06);
            slot = slot + 0x1ae;
          }
          else if (arg3 == 0) {
            tbc_call((const void *)crt_upper_fmt_str_eaee6, slot_14,slot_6);
            slot = tbc_call((const void *)crt_upper_fmt_str_eaf06);
            slot = slot + 0x82;
          }
          else {
            tbc_call((const void *)crt_upper_fmt_str_eaee6, slot_14,slot_6);
            slot = tbc_call((const void *)crt_upper_fmt_str_eae74);
            slot = slot + 0x82;
          }
          if (0x1e0 < slot) {
            slot = 0x1e0;
          }
          if (slot < 0x50) {
            slot = 0x50;
          }
          slot_5 = slot_9 * 2 + 0x14;
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0147, slot_5);
          if (idx != 0) {
            return 1;
          }
          slot_1 = slot;
        }
        slot_3 = slot_3 + slot_2;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f038e);
      if (idx != 0) {
        return 1;
      }
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      if (arg1 != 4) {
        if (arg3 == 0) {
          *(uint16_t *)(uintptr_t)(arg1 * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = 0x80;
        }
        else {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + arg1 * 0x10 + 0x7000) = 0x8000;
        }
      }
      for (slot_10 = 0; slot_10 < 8; slot_10 = slot_10 + 1) {
        idx = tbc_call((const void *)exerciser_measure_vco_freq, 0x400);
        val = slot_10;
        if (idx == 0) {
          frame_buf_3[slot_10 * 2] = 0;
          frame_buf_3[val * 2 + 1] = 0;
        }
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_3,seg_ss);
      for (slot_10 = 0; flag = slot_10 == 8, slot_10 < 8; slot_10 = slot_10 + 1) {
        tbc_call((const void *)crt_upper_fmt_str_eae23);
        val = slot_10;
        if (flag) {
          frame_buf_2[slot_10 * 2] = 0;
          frame_buf_2[val * 2 + 1] = 0;
          val = slot_10;
          frame_buf_3[slot_10 * 2] = 0;
          frame_buf_3[val * 2 + 1] = 0;
        }
        else {
          tbc_call((const void *)exerciser_strobe_delay_apply, slot_10 + 0x15c);
          val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
          slot_21 = val32 + 3800000;
          tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf_4,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf_4,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e4007, &slot_32,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &slot_32,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e3f40, &slot_32,seg_ss);
          val = slot_10;
          frame_buf_2[slot_10 * 2] = slot_32;
          frame_buf_2[val * 2 + 1] = slot_31;
          val = slot_10;
          frame_buf_3[slot_10 * 2] = slot_34;
          frame_buf_3[val * 2 + 1] = slot_33;
        }
      }
      for (slot_10 = 0; val = slot_10, slot_10 < 7; slot_10 = slot_10 + 1) {
        val_2 = tbc_call((const void *)crt_upper_fmt_str_eaee6);
        frame_buf_3[val * 2] = (int)(uintptr_t)val_2;
        frame_buf_3[val * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_2,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_3,seg_ss);
      val_2 = tbc_call((const void *)crt_upper_fmt_str_eae74);
      slot_13 = val_2;
      val_2 = tbc_call((const void *)crt_upper_fmt_str_eaf06);
      slot_13 = val_2;
      tbc_call((const void *)ex_menu_plot_ea613, frame_buf,seg_ss);
      flag = (uint8_t *)(uintptr_t)(0xfffb) < (uint8_t *)&sp_slot;
      tbc_call((const void *)crt_upper_fmt_str_eaef5);
      if (flag) {
        tbc_call((const void *)crt_upper_fmt_str_eaef5);
        if (flag) goto lbl;
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      }
      else {
lbl:
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d);
      if (idx != 0) {
        return 1;
      }
      tbc_call((const void *)ex_menu_plot_ea613, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      val_3 = 0;
      val_1 = 0x3333;
      tbc_call((const void *)crt_upper_fmt_str_eae74, 1000,0);
      tbc_call((const void *)crt_upper_fmt_str_eaf06, val_1,val_3);
      tbc_call((const void *)crt_upper_fmt_str_eae74);
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d);
      if (idx != 0) {
        return 1;
      }
      if (arg1 == 4) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      else {
        if (arg3 == 0) {
          *(uint16_t *)(uintptr_t)(arg1 * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = 0xff80;
        }
        else {
          *(uint16_t *)(uintptr_t)(arg1 * 0x10 + (int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7000) = 0x80ff;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = 0xfff;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
      }
      for (slot_10 = 0; slot_10 < 8; slot_10 = slot_10 + 1) {
        idx = tbc_call((const void *)exerciser_measure_vco_freq, 0x400);
        val = slot_10;
        if (idx == 0) {
          frame_buf_3[slot_10 * 2] = 0;
          frame_buf_3[val * 2 + 1] = 0;
        }
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_3,seg_ss);
      for (slot_10 = 0; flag = slot_10 == 8, slot_10 < 8; slot_10 = slot_10 + 1) {
        tbc_call((const void *)crt_upper_fmt_str_eae23);
        val = slot_10;
        if (flag) {
          frame_buf_2[slot_10 * 2] = 0;
          frame_buf_2[val * 2 + 1] = 0;
          val = slot_10;
          frame_buf_3[slot_10 * 2] = 0;
          frame_buf_3[val * 2 + 1] = 0;
        }
        else {
          tbc_call((const void *)exerciser_strobe_delay_apply, slot_10 + 0x15c);
          val32 = tbc_call((const void *)crt_upper_fmt_str_eae74);
          slot_21 = val32 + 3800000;
          tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf_4,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf_4,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e4007, &slot_32,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &slot_32,seg_ss);
          tbc_call((const void *)post_diag_rom_ram_shm_e3f40, &slot_32,seg_ss);
          val = slot_10;
          frame_buf_2[slot_10 * 2] = slot_32;
          frame_buf_2[val * 2 + 1] = slot_31;
          val = slot_10;
          frame_buf_3[slot_10 * 2] = slot_34;
          frame_buf_3[val * 2 + 1] = slot_33;
        }
      }
      for (slot_10 = 0; val = slot_10, slot_10 < 7; slot_10 = slot_10 + 1) {
        val_2 = tbc_call((const void *)crt_upper_fmt_str_eaee6);
        frame_buf_3[val * 2] = (int)(uintptr_t)val_2;
        frame_buf_3[val * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      }
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_2,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea53f, frame_buf_3,seg_ss);
      val_2 = tbc_call((const void *)crt_upper_fmt_str_eae74);
      slot_13 = val_2;
      val_2 = tbc_call((const void *)crt_upper_fmt_str_eaf06);
      slot_13 = val_2;
      tbc_call((const void *)ex_menu_plot_ea613, frame_buf,seg_ss);
      flag = (uint8_t *)(uintptr_t)(0xfffb) < (uint8_t *)&sp_slot;
      tbc_call((const void *)crt_upper_fmt_str_eaef5);
      if (flag) {
        tbc_call((const void *)crt_upper_fmt_str_eaef5);
        if (flag) goto lbl_1;
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      }
      else {
lbl_1:
        tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d);
      if (idx != 0) {
        return 1;
      }
      tbc_call((const void *)ex_menu_plot_ea613, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      val_3 = 0;
      val_1 = 0x3333;
      tbc_call((const void *)crt_upper_fmt_str_eae74, 1000,0);
      tbc_call((const void *)crt_upper_fmt_str_eaf06, val_1,val_3);
      tbc_call((const void *)crt_upper_fmt_str_eae74);
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf_1,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d);
      if (idx != 0) {
        return 1;
      }
    } while (arg2 != 0);
    val_1 = 0;
  }
  else {
    val_1 = 1;
  }
  return val_1;
}

/** @brief exerciser_shift_4bytes_impl @ e000:57bf (phys 0xE57BF, 0xE57BF..0xE5886, 200 B) */
void exerciser_shift_4bytes_impl(uint8_t arg0,uint8_t arg1,uint8_t arg2,uint8_t arg3)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t seg_ds = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)seg_ds;
    (void)slot;
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val & 0xfffc | 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val & 0xfff4 | 2;
  for (slot = 0; slot < 8; slot = slot + 1) {
    val_1 = (uint16_t)(uintptr_t)arg3;
    val_3 = (uint16_t)(uintptr_t)arg2;
    val_2 = (uint16_t)(uintptr_t)arg1;
    val_4 = (uint16_t)(uintptr_t)arg0;
    arg0 = arg0 << 1;
    arg1 = arg1 << 1;
    arg2 = arg2 << 1;
    arg3 = arg3 << 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) =
         (int)(uintptr_t)(val_4 & 0x80) >> 6 |
         (int)(uintptr_t)(val_2 & 0x80) >> 5 | (int)(uintptr_t)(val_3 & 0x80) >> 4 | (int)(uintptr_t)(val_1 & 0x80) >> 3;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val & 0xfff4 | 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val & 0xfff4 | 0xb;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  return;
}

/** @brief ex_strobe_vco_e5887 @ e000:5887 (phys 0xE5887, 0xE5887..0xE595A, 212 B) */
void ex_strobe_vco_e5887(uint8_t *arg0,uint8_t *arg1,uint8_t *arg2,uint8_t *arg3)
{
    uint16_t val = 0;
    uint8_t flag = 0;
    uint16_t seg_ds = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)flag;
    (void)seg_ds;
    (void)slot;
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) & 0xfffc;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val | 3;
  val = val | 0xb;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val & 0xfff7;
  for (slot = 0; slot < 8; slot = slot + 1) {
    flag = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x4a);
    *arg0 = *arg0 << 1 | (uint8_t)((int)(uintptr_t)(flag & 2) >> 1);
    *arg1 = *arg1 << 1 | (uint8_t)((int)(uintptr_t)(flag & 4) >> 2);
    *arg2 = *arg2 << 1 | (uint8_t)((int)(uintptr_t)(flag & 8) >> 3);
    *arg3 = *arg3 << 1 | (uint8_t)((int)(uintptr_t)(flag & 0x10) >> 4);
  }
  return;
}

/** @brief strobe_load_pipeline_impl @ e000:595b (phys 0xE595B, 0xE595B..0xE5A47, 237 B) */
void strobe_load_pipeline_impl(uint32_t arg0,uint32_t arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t tmp_var = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) & 0xfcfc;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val | 0x103;
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val | 3;
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, (int)(uintptr_t)arg1,(int)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10));
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = val | 0x203;
  TBC_LO16(tmp_var) = *arg2;
  TBC_HI16(tmp_var) = ((uint16_t *)(uintptr_t)(arg2))[1];
  tmp_var = tbc_call((const void *)crt_upper_fmt_str_eafda, 6,0);
  tbc_call((const void *)crt_pipeline_shift_24bit_upper, &tmp_var,seg_ss);
  *(uint16_t *)(uintptr_t)(0x1b4e) = *(uint16_t *)(uintptr_t)(0x1b4e) & 0xff00 | (*arg2 & 0x3f) << 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x28) = *(uint16_t *)(uintptr_t)(0x1b4e);
  return;
}

/** @brief cal_adc_read_impl @ e000:5a48 (phys 0xE5A48, 0xE5A48..0xE5A95, 78 B) */
int cal_adc_read_impl(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)crt_delay_ms_upper, 1);
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x1000) != 0);
  return (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) >> 6 & 3) +
         (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) & 0xff) * 4;
}

/** @brief ex_strobe_vco_e5a96 @ e000:5a96 (phys 0xE5A96, 0xE5A96..0xE609A, 1541 B) */
uint16_t ex_strobe_vco_e5a96(int arg0,uint16_t *arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t saved_si = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_3 = 0;
    uint32_t val_4 = 0;
    uint16_t tmp_var_6 = 0;
    uint32_t slot_21 = 0;
    uint32_t tmp_var_5 = 0;
    uint32_t slot_20 = 0;
    uint32_t slot_19 = 0;
    uint32_t tmp_var_4 = 0;
    uint32_t slot_18 = 0;
    uint32_t slot_17 = 0;
    uint32_t tmp_var_3 = 0;
    uint16_t slot_16 = 0;
    uint32_t slot_15 = 0;
    uint32_t slot_14 = 0;
    uint16_t slot_13 = 0;
    uint8_t *frame_buf = 0;
    uint16_t slot_12 = 0;
    uint32_t slot_11 = 0;
    uint32_t slot_10 = 0;
    uint32_t slot_9 = 0;
    uint32_t slot_8 = 0;
    uint32_t slot_7 = 0;
    uint32_t slot_6 = 0;
    uint32_t slot_5 = 0;
    uint32_t slot_4 = 0;
    uint32_t slot_3 = 0;
    uint16_t tmp_var_2 = 0;
    uint16_t slot_2 = 0;
    uint8_t tmp_var_1 [32] = {0};
    uint16_t tmp_var [16] = {0};
    int slot = 0;
    uint16_t slot_23 = 0;
    uint16_t slot_22 = 0;
    int slot_1 = 0;
    uint8_t sp_slot = 0;
    uint32_t pair_val = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)val_2;
    (void)saved_si;
    (void)seg_ss;
    (void)seg_ds;
    (void)ch;
    (void)ch_1;
    (void)val_3;
    (void)val_4;
    (void)tmp_var_6;
    (void)slot_21;
    (void)tmp_var_5;
    (void)slot_20;
    (void)slot_19;
    (void)tmp_var_4;
    (void)slot_18;
    (void)slot_17;
    (void)tmp_var_3;
    (void)slot_16;
    (void)slot_15;
    (void)slot_14;
    (void)slot_13;
    (void)frame_buf;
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
    (void)tmp_var_2;
    (void)slot_2;
    (void)tmp_var_1;
    (void)tmp_var;
    (void)slot;
    (void)slot_23;
    (void)slot_22;
    (void)slot_1;
    (void)sp_slot;
    (void)pair_val;
  TBC_HI16(slot_17) = 0;
  TBC_LO16(slot_17) = 2;
  TBC_HI16(slot_19) = 0;
  TBC_HI16(slot_20) = 0x400;
  TBC_LO16(slot_19) = 0;
  slot_18 = 0;
  TBC_LO16(tmp_var_4) = 5000;
  TBC_HI16(tmp_var_4) = 0;
  slot_16 = 0;
  TBC_LO16(tmp_var_3) = 0xfbc0;
  TBC_HI16(tmp_var_3) = 0x39;
  slot_4 = 0;
  slot_5 = 0;
  slot_6 = 0;
  slot_7 = 0;
  slot_8 = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x24) = 0x800;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x36) = 0xb4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x26) = 0x80;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x2c) = 0x800;
  if (arg0 == 5) {
    slot = -0x100;
    slot_1 = 0xff0;
  }
  else {
    slot = 0x1000;
    slot_1 = 0;
  }
  val_3 = 0x41000000;
  slot_22 = 0;
  do {
    ch_1 = SBORROW2(slot_22,0x10);
    ch = (int)(uintptr_t)(slot_22 - 0x10) < 0;
    slot_3 = val_3;
    if (0xf < slot_22) {
      val_4 = slot_4;
      tbc_call((const void *)crt_upper_fmt_str_eaff3, slot_4);
      val_3 = slot_4;
      tbc_call((const void *)crt_upper_fmt_str_eaff3, slot_4);
      tbc_call((const void *)crt_upper_math32_eb0e8, val_3,val_4);
      slot_9 = tbc_call((const void *)crt_upper_math32_eb460, saved_si);
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      val_2 = (uint16_t)(uintptr_t)slot_5;
      tbc_call((const void *)crt_upper_fmt_str_eaff3, (uint16_t)(uintptr_t)slot_5);
      tbc_call((const void *)crt_upper_math32_eb0e8, val_2);
      slot_10 = tbc_call((const void *)crt_upper_math32_eb460);
      tmp_var_6 = TBC_HI16(slot_6);
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      val_2 = (uint16_t)(uintptr_t)slot_5;
      tbc_call((const void *)crt_upper_fmt_str_eaff3, (uint16_t)(uintptr_t)slot_5);
      val_3 = slot_4;
      tbc_call((const void *)crt_upper_fmt_str_eaff3, slot_4);
      tbc_call((const void *)crt_upper_math32_eb0e8, val_3,val_2);
      tbc_call((const void *)crt_upper_math32_eb507);
      tbc_call((const void *)crt_upper_math32_eb6e6);
      if (ch_1 == ch) {
        TBC_HI16(slot_20) = 0x4030;
        TBC_LO16(slot_20) = 0;
        TBC_HI16(tmp_var_5) = 0;
        TBC_LO16(tmp_var_5) = 0;
        tmp_var_6 = 0xeade;
        slot_21 = slot_5;
        tbc_call((const void *)crt_upper_fmt_str_eaff3);
        tmp_var_6 = TBC_HI16(slot_4);
        tbc_call((const void *)crt_upper_fmt_str_eaff3);
        tbc_call((const void *)crt_upper_math32_eb0e8);
        TBC_HI16(slot_21) = 0xeade;
        TBC_LO16(slot_21) = 0x5f26;
        tbc_call((const void *)crt_upper_math32_eb507);
        TBC_HI16(tmp_var_5) = 0xeade;
        TBC_LO16(tmp_var_5) = 0x5f33;
        slot_20 = slot_6;
        tbc_call((const void *)crt_upper_fmt_str_eaff3);
        TBC_HI16(tmp_var_5) = 0xeade;
        TBC_LO16(tmp_var_5) = 0x5f38;
        tbc_call((const void *)crt_upper_math32_eb4e5);
        TBC_HI16(slot_19) = 0xeade;
        TBC_LO16(slot_19) = 0x5f3d;
        slot_11 = tbc_call((const void *)crt_upper_math32_eb460);
      }
      else {
        TBC_HI16(tmp_var_5) = 0xeade;
        TBC_LO16(tmp_var_5) = 0x5eb9;
        slot_20 = slot_6;
        tbc_call((const void *)crt_upper_fmt_str_eaff3);
        TBC_HI16(tmp_var_5) = 0x4030;
        TBC_LO16(tmp_var_5) = 0;
        TBC_HI16(slot_21) = 0;
        TBC_LO16(slot_21) = 0;
        tmp_var_6 = TBC_HI16(slot_5);
        tbc_call((const void *)crt_upper_fmt_str_eaff3);
        tbc_call((const void *)crt_upper_fmt_str_eaff3);
        tbc_call((const void *)crt_upper_math32_eb0e8);
        tmp_var_6 = 0xeade;
        tbc_call((const void *)crt_upper_math32_eb507);
        TBC_HI16(tmp_var_5) = 0xeade;
        TBC_LO16(tmp_var_5) = 0x5eeb;
        tbc_call((const void *)crt_upper_math32_eb4e5);
        TBC_HI16(slot_19) = 0xeade;
        TBC_LO16(slot_19) = 0x5ef0;
        slot_11 = tbc_call((const void *)crt_upper_math32_eb460);
      }
      TBC_HI16(slot_18) = 0x4030;
      TBC_LO16(slot_18) = 0;
      TBC_HI16(tmp_var_4) = 0;
      TBC_LO16(tmp_var_4) = 0;
      TBC_HI16(slot_20) = 0xeade;
      TBC_LO16(slot_20) = 0x5f59;
      slot_19 = slot_9;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_HI16(slot_20) = 0xeade;
      TBC_LO16(slot_20) = 0x5f5e;
      tbc_call((const void *)crt_upper_math32_eb507);
      TBC_HI16(slot_19) = 0xeade;
      TBC_LO16(slot_19) = 0x5f6b;
      tmp_var_4 = slot_7;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_HI16(slot_19) = 0xeade;
      TBC_LO16(slot_19) = 0x5f70;
      tbc_call((const void *)crt_upper_math32_eb4e5);
      TBC_HI16(slot_18) = 0xeade;
      TBC_LO16(slot_18) = 0x5f75;
      pair_val = tbc_call((const void *)crt_upper_math32_eb460);
      TBC_HI16(slot_17) = 0xeade;
      TBC_LO16(slot_17) = 0x5f89;
      tmp_var_3 = slot_11;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_HI16(slot_18) = 0xeade;
      TBC_LO16(slot_18) = 0x5f97;
      slot_17 = sp_slot;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_HI16(tmp_var_4) = 0xeade;
      TBC_LO16(tmp_var_4) = 0x5fa4;
      slot_18 = slot_11;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_HI16(tmp_var_4) = 0xeade;
      TBC_LO16(tmp_var_4) = 0x5fa9;
      tbc_call((const void *)crt_upper_math32_eb507);
      TBC_HI16(slot_17) = 0xeade;
      TBC_LO16(slot_17) = 0x5fae;
      tbc_call((const void *)crt_upper_math32_eb0e8);
      TBC_LO16(slot_15) = 0x4030;
      slot_16 = 0;
      TBC_HI16(tmp_var_3) = 0;
      TBC_LO16(tmp_var_3) = 0;
      TBC_HI16(slot_18) = 0xeade;
      TBC_LO16(slot_18) = 0x5fc4;
      slot_17 = slot_10;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_HI16(slot_18) = 0xeade;
      TBC_LO16(slot_18) = 0x5fc9;
      tbc_call((const void *)crt_upper_math32_eb507);
      TBC_HI16(slot_17) = 0xeade;
      TBC_LO16(slot_17) = 0x5fd6;
      tmp_var_3 = slot_8;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_HI16(slot_17) = 0xeade;
      TBC_LO16(slot_17) = 0x5fdb;
      tbc_call((const void *)crt_upper_math32_eb4e5);
      TBC_LO16(slot_15) = 0xeade;
      slot_16 = 0x5fe0;
      tbc_call((const void *)crt_upper_math32_eb4e5);
      slot_13 = 0xeade;
      TBC_HI16(slot_14) = 0x5fe5;
      TBC_HI16(slot_14) = tbc_call((const void *)crt_upper_math32_eb460);
      TBC_LO16(slot_11) = 0x402c;
      slot_12 = 0;
      TBC_HI16(frame_buf) = 0;
      TBC_LO16(frame_buf) = 0;
      slot_13 = 0;
      TBC_LO16(slot_14) = 0xeade;
      TBC_HI16(slot_15) = 0x6005;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_LO16(slot_14) = 0xeade;
      TBC_HI16(slot_15) = 0x600a;
      tbc_call((const void *)crt_upper_math32_eb507);
      TBC_HI16(frame_buf) = 0xeade;
      TBC_LO16(frame_buf) = 0x600f;
      slot_14 = tbc_call((const void *)crt_upper_math32_eb460);
      TBC_LO16(slot_10) = TBC_LO16(frame_buf);
      TBC_HI16(slot_11) = slot_13;
      TBC_LO16(slot_11) = 0xeade;
      slot_12 = 0x6026;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_LO16(slot_11) = 0x4030;
      slot_12 = 0;
      TBC_HI16(frame_buf) = 0;
      TBC_LO16(frame_buf) = 0;
      slot_13 = TBC_HI16(slot_10);
      TBC_HI16(slot_14) = (uint16_t)(uintptr_t)slot_10;
      TBC_LO16(slot_14) = 0xeade;
      TBC_HI16(slot_15) = 0x603c;
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      TBC_LO16(slot_14) = 0xeade;
      TBC_HI16(slot_15) = 0x6041;
      tbc_call((const void *)crt_upper_math32_eb507);
      slot_13 = 0xeade;
      TBC_HI16(slot_14) = 0x604e;
      frame_buf = (uint8_t  *)(uintptr_t)(slot_8);
      tbc_call((const void *)crt_upper_fmt_str_eaff3);
      slot_13 = 0xeade;
      TBC_HI16(slot_14) = 0x6053;
      tbc_call((const void *)crt_upper_math32_eb4e5);
      TBC_LO16(slot_11) = 0xeade;
      slot_12 = 0x6058;
      tbc_call((const void *)crt_upper_math32_eb4e5);
      TBC_LO16(slot_9) = 0xeade;
      TBC_HI16(slot_10) = 0x605d;
      slot_15 = tbc_call((const void *)crt_upper_math32_eb460);
      TBC_LO16(slot_7) = 0xeade;
      TBC_HI16(slot_8) = 0x6072;
      val_2 = TBC_HI16(slot_14);
      val_1 = tbc_call((const void *)crt_upper_math32_eb7f9);
      *arg1 = val_1;
      ((uint16_t *)(uintptr_t)(arg1))[1] = val_2;
      TBC_LO16(slot_7) = 0xeade;
      TBC_HI16(slot_8) = 0x6089;
      val_2 = TBC_HI16(slot_15);
      val_1 = tbc_call((const void *)crt_upper_math32_eb7f9);
      *arg2 = val_1;
      ((uint16_t *)(uintptr_t)(arg2))[1] = val_2;
      return 1;
    }
    if (arg0 == 5) {
      *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = slot_1;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = slot_22;
    }
    else {
      *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + arg0 * 0x10 + 0x7000) = slot_1;
    }
    for (slot_23 = 0; slot_23 < 8; slot_23 = slot_23 + 1) {
      idx = tbc_call((const void *)exerciser_measure_vco_freq, 0x400);
      if (idx == 0) {
        return 2;
      }
    }
    tbc_call((const void *)ex_menu_plot_ea53f, tmp_var_1,seg_ss);
    for (slot_23 = 0; slot_23 < 8; slot_23 = slot_23 + 1) {
      idx = tbc_call((const void *)exerciser_strobe_delay_apply, 0x15c);
      if (idx == 0) {
        return 3;
      }
      tbc_call((const void *)post_diag_rom_ram_shm_e4007, &tmp_var_6,seg_ss);
      tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &tmp_var_6,seg_ss);
      tbc_call((const void *)post_diag_rom_ram_shm_e4007, &tmp_var_5,seg_ss);
      tbc_call((const void *)post_diag_rom_ram_shm_e3f74, &tmp_var_5,seg_ss);
      tbc_call((const void *)post_diag_rom_ram_shm_e3f40, &tmp_var_5,seg_ss);
      val = slot_23;
      tmp_var[slot_23 * 2] = (uint16_t)(uintptr_t)tmp_var_5;
      tmp_var[val * 2 + 1] = TBC_HI16(tmp_var_5);
    }
    tbc_call((const void *)ex_menu_plot_ea53f, tmp_var,seg_ss);
    val_3 = slot_6;
    tbc_call((const void *)crt_upper_fmt_str_eaff3, slot_6);
    val_2 = tmp_var_2;
    val_1 = slot_2;
    tbc_call((const void *)crt_upper_math32_eb072, tmp_var_2,slot_2);
    val_4 = slot_3;
    tbc_call((const void *)crt_upper_fmt_str_eaff3, slot_3);
    tbc_call((const void *)crt_upper_math32_eb0e8, val_4,val_2,val_1);
    tbc_call((const void *)crt_upper_math32_eb209, val_3,saved_si);
    val_3 = tbc_call((const void *)crt_upper_math32_eb460);
    slot_6 = val_3;
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    saved_si = (uint16_t)(uintptr_t)slot_3;
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    tbc_call((const void *)crt_upper_math32_eb0e8, saved_si);
    tbc_call((const void *)crt_upper_math32_eb209);
    tmp_var_6 = 0xeade;
    val_3 = tbc_call((const void *)crt_upper_math32_eb460);
    TBC_HI16(slot_21) = 0xeade;
    TBC_LO16(slot_21) = 0x5d65;
    slot_7 = val_3;
    tmp_var_5 = slot_8;
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    TBC_HI16(slot_21) = slot_2;
    TBC_LO16(slot_21) = tmp_var_2;
    tmp_var_6 = 0xeade;
    slot_21 = tbc_call((const void *)crt_upper_fmt_str_eae74);
    tmp_var_6 = 0xeade;
    tbc_call((const void *)crt_upper_math32_eb072);
    tmp_var_6 = 0xeade;
    tbc_call((const void *)crt_upper_math32_eb209);
    TBC_HI16(tmp_var_5) = 0xeade;
    TBC_LO16(tmp_var_5) = 0x5d87;
    val_3 = tbc_call((const void *)crt_upper_math32_eb460);
    TBC_HI16(slot_20) = 0xeade;
    TBC_LO16(slot_20) = 0x5d9a;
    slot_8 = val_3;
    slot_19 = slot_4;
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    TBC_HI16(tmp_var_5) = 0xeade;
    TBC_LO16(tmp_var_5) = 0x5da7;
    slot_20 = slot_3;
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    TBC_HI16(tmp_var_5) = 0xeade;
    TBC_LO16(tmp_var_5) = 0x5dac;
    tbc_call((const void *)crt_upper_math32_eb209);
    TBC_HI16(slot_19) = 0xeade;
    TBC_LO16(slot_19) = 0x5db1;
    val_3 = tbc_call((const void *)crt_upper_math32_eb460);
    TBC_HI16(tmp_var_4) = 0xeade;
    TBC_LO16(tmp_var_4) = 0x5dc4;
    slot_4 = val_3;
    slot_18 = slot_5;
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    TBC_HI16(tmp_var_4) = slot_2;
    TBC_LO16(tmp_var_4) = tmp_var_2;
    TBC_HI16(slot_19) = 0xeade;
    TBC_LO16(slot_19) = 0x5dcf;
    tbc_call((const void *)crt_upper_math32_eb072);
    TBC_HI16(slot_19) = 0xeade;
    TBC_LO16(slot_19) = 0x5dd4;
    tbc_call((const void *)crt_upper_math32_eb209);
    TBC_HI16(slot_18) = 0xeade;
    TBC_LO16(slot_18) = 0x5dd9;
    val_3 = tbc_call((const void *)crt_upper_math32_eb460);
    TBC_HI16(tmp_var_3) = 0x3fe0;
    TBC_LO16(tmp_var_3) = 0;
    TBC_HI16(slot_17) = 0;
    TBC_LO16(slot_17) = 0;
    TBC_HI16(tmp_var_4) = 0xeade;
    TBC_LO16(tmp_var_4) = 0x5df5;
    slot_5 = val_3;
    slot_18 = slot_3;
    tbc_call((const void *)crt_upper_fmt_str_eaff3);
    TBC_HI16(tmp_var_4) = 0xeade;
    TBC_LO16(tmp_var_4) = 0x5dfa;
    tbc_call((const void *)crt_upper_math32_eb4e5);
    TBC_HI16(slot_17) = 0xeade;
    TBC_LO16(slot_17) = 0x5dff;
    val_3 = tbc_call((const void *)crt_upper_math32_eb460);
    slot_1 = slot_1 + slot;
    slot_22 = slot_22 + 1;
  } while( true );
}

/** @brief ex_trig_head_e6f57 @ e000:6f57 (phys 0xE6F57, 0xE6F57..0xE6FEC, 150 B) */
uint16_t ex_trig_head_e6f57(int arg0,uint16_t arg1,uint8_t *arg2)
{
    uint32_t val = 0;
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)word_ptr;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
    (void)slot;
  arg1 = arg1 / 2;
  val = *(uint32_t *)(uintptr_t)(arg0 * 4 + 0x68);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  idx = (int)(uintptr_t)val;
  word_ptr = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(arg0 * 4 + 0xf0);
  slot = -1;
  while ((slot != 0 && (*(char *)(uintptr_t)(idx + 0x2ba4) != '\0'))) {
    slot = slot + -1;
  }
  if (slot == 0) {
    val_1 = 0;
  }
  else {
    for (; arg1 != 0; arg1 = arg1 - 1) {
      *(uint16_t *)(uintptr_t)((arg1 - 1) * 2 + idx + 0x2ba8) =
           *(uint16_t *)(uintptr_t)((uint8_t *)(uintptr_t)(arg2) + arg1 * 2 + -2);
    }
    *(uint8_t *)(uintptr_t)(idx + 0x2ba4) = *arg2;
    *word_ptr = 0;
    val_1 = 1;
  }
  return val_1;
}

/** @brief ex_trig_head_e6fed @ e000:6fed (phys 0xE6FED, 0xE6FED..0xE7072, 134 B) */
void ex_trig_head_e6fed(uint16_t *arg0,uint16_t *arg1,int arg2)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
  if (arg2 == -0xff2) {
    *arg0 = 0;
    *arg1 = 1;
  }
  else if (arg2 == -0xff1) {
    *arg0 = 2;
    *arg1 = 9;
  }
  else if (arg2 == -0xff0) {
    *arg0 = 10;
    *arg1 = 0x11;
  }
  else if (arg2 == -0xfef) {
    *arg0 = 0x12;
    *arg1 = 0x19;
  }
  else if (arg2 == -0xfee) {
    *arg0 = 0x1a;
    *arg1 = 0x21;
  }
  return;
}

/** @brief ex_trig_head_e7073 @ e000:7073 (phys 0xE7073, 0xE7073..0xE732E, 700 B) */
void ex_trig_head_e7073(int *arg0)
{
    int idx = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)idx;
    (void)slot;
  idx = *arg0;
  if (idx == 5) {
    slot = 0x313;
  }
  else if (idx == 7) {
    slot = 0x313;
  }
  else if (idx == 8) {
    slot = 0x316;
  }
  else if (idx == 9) {
    slot = 0x816;
  }
  else if (idx == 10) {
    slot = 0x316;
  }
  else if (idx == 0xb) {
    slot = 0x1fc;
  }
  else if (idx == 0xc) {
    slot = 0xafb;
  }
  else if (idx == 0xd) {
    slot = 0x9fb;
  }
  else if (idx == 0xe) {
    slot = 0xcfb;
  }
  else if (idx == 0xf) {
    slot = 0x1fb;
  }
  else if (idx == 0x10) {
    slot = 0x2fb;
  }
  else if (idx == 0x11) {
    slot = 0x3fb;
  }
  else if (idx == 0x12) {
    slot = 0x4fb;
  }
  else if (idx == 0x13) {
    slot = 0x5fb;
  }
  else if (idx == 0x14) {
    slot = 0x6fb;
  }
  else if (idx == 0x15) {
    slot = 0x7fb;
  }
  else if (idx == 0x16) {
    slot = 0x8fb;
  }
  else if (idx == 0x17) {
    slot = 0x2fc;
  }
  else if (idx == 0x18) {
    slot = 0x3fc;
  }
  else if (idx == 0x113) {
    slot = 0x2a;
  }
  else if (idx == 0x116) {
    slot = 0x2b;
  }
  else if (idx == 0x1fb) {
    slot = 0x33;
  }
  else if (idx == 0x1fc) {
    slot = 0x31;
  }
  else if (idx == 0x213) {
    slot = 0x26;
  }
  else if (idx == 0x216) {
    slot = 0x30;
  }
  else if (idx == 0x2fb) {
    slot = 0x34;
  }
  else if (idx == 0x2fc) {
    slot = 0x3a;
  }
  else if (idx == 0x3fb) {
    slot = 0x35;
  }
  else if (idx == 0x3fc) {
    slot = 0x3b;
  }
  else if (idx == 0x413) {
    slot = 0x29;
  }
  else if (idx == 0x416) {
    slot = 0x2c;
  }
  else if (idx == 0x4fb) {
    slot = 0x36;
  }
  else if (idx == 0x516) {
    slot = 0x2e;
  }
  else if (idx == 0x5fb) {
    slot = 0x37;
  }
  else if (idx == 0x616) {
    slot = 0x2f;
  }
  else if (idx == 0x6fb) {
    slot = 0x38;
  }
  else if (idx == 0x7fb) {
    slot = 0x39;
  }
  else if (idx == 0x816) {
    slot = 0x2d;
  }
  else if (idx == 0x8fb) {
    slot = 0x32;
  }
  else if (idx == 0x9fb) {
    slot = 0x32;
  }
  else if (idx == 0xafb) {
    slot = 0x32;
  }
  else if (idx == 0xcfb) {
    slot = 0x32;
  }
  *arg0 = slot;
  return;
}

/** @brief exerciser_sds_plot_impl @ e87c:0000 (phys 0xE87C0, 0xE87C0..0xE8AD1, 786 B) */
void exerciser_sds_plot_impl(uint16_t arg0,uint16_t *arg1)
{
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot_1 = 0;
    int slot = 0;
    uint8_t frame_buf [62] = {0};
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
    (void)frame_buf;
  *arg1 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
lbl:
  do {
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1c08) == 0) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x720,0xe016);
    }
    else {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x742,0xe016);
    }
    if (idx != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1c0a) == 0x80) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x765,0xe016);
    }
    else {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x778,0xe016);
    }
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0x78c,0xe016);
    if (idx != 0) {
      return;
    }
    if (slot_1 == 0x31) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x792,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x7a8,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
    }
    else if (slot_1 == 0x32) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x7b5,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x7c9,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
    }
    else {
      if (slot_1 != 0x33) {
        if (slot_1 == 0x34) {
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x801,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x81b,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x822,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0x82a,0xe016);
          if (idx != 0) {
            return;
          }
          if (slot == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1c08) = 0;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1c08) = 1;
          }
        }
        else if (slot_1 == 0x35) {
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x82d,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x839,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x840,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0x848,0xe016);
          if (idx != 0) {
            return;
          }
          if (slot == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1c0a) = 0x80;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1c0a) = 0;
          }
        }
        goto lbl;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x7d6,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x7f4,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
    }
    if (idx != 0) {
      return;
    }
  } while( true );
}

/** @brief ex_menu_plot_e8ad2 @ e87c:0312 (phys 0xE8AD2, 0xE8AD2..0xE9014, 1347 B) */
void ex_menu_plot_e8ad2(uint16_t arg0,uint16_t *arg1)
{
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot_1 = 0;
    int slot = 0;
    uint8_t frame_buf [62] = {0};
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
    (void)frame_buf;
  *arg1 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
lbl:
  do {
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
    if (idx != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1be6) == 1) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x8e0,0xe016);
    }
    else {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x8fa,0xe016);
    }
    if (idx != 0) {
      return;
    }
    if (*(int *)(uintptr_t)(0x1be8) == 1) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x913,0xe016);
    }
    else {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x929,0xe016);
    }
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0x940,0xe016);
    if (idx != 0) {
      return;
    }
    if (slot_1 == 0x31) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x948,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x95a,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x96b,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x97b,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
    }
    else if (slot_1 == 0x32) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x98b,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x995,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x9a6,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x9b6,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
    }
    else if (slot_1 == 0x33) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x9c6,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x9ce,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x9df,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
    }
    else if (slot_1 == 0x34) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0x9ef,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa01,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 0);
    }
    else {
      if (slot_1 != 0x35) {
        if (slot_1 == 0x36) {
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa33,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa3f,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa47,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa53,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xa5e,0xe016);
          if (idx != 0) {
            return;
          }
          if (slot == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1be6) = 1;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1be6) = 2;
          }
        }
        else if (slot_1 == 0x37) {
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa61,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa6c,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa74,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa7d,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xa87,0xe016);
          if (idx != 0) {
            return;
          }
          if (slot == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1be8) = 1;
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1be8) = 0;
          }
        }
        goto lbl;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa0e,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xa26,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 0);
    }
    if (idx != 0) {
      return;
    }
  } while( true );
}

/** @brief ex_menu_plot_e9015 @ e87c:0855 (phys 0xE9015, 0xE9015..0xE98E1, 2253 B) */
void ex_menu_plot_e9015(uint16_t arg0,uint16_t *arg1)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint8_t frame_buf [62] = {0};
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)frame_buf;
  *arg1 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
lbl:
  do {
    while( true ) {
      while( true ) {
        while( true ) {
          while( true ) {
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
            if (idx != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bea) == 0) {
              if (*(int *)(uintptr_t)(0x1bec) == 1) {
                tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
              }
              else if (*(int *)(uintptr_t)(0x1bee) == 0) {
                tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
              }
              else if (*(int *)(uintptr_t)(0x1bf0) == 0) {
                tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
              }
              else {
                tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
              }
            }
            else if (*(int *)(uintptr_t)(0x1bf6) == 4) {
              tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
            }
            else if (*(int *)(uintptr_t)(0x1bf6) == 5) {
              tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
            }
            else {
              val = *(uint16_t *)(uintptr_t)(0x1a28);
              if (val < 8) {
                slot_1 = val + 1;
                slot = 0x6d;
              }
              else {
                val_1 = (val - 8) / 0x20;
                slot = val_1 + 0x61;
                slot_1 = val + val_1 * -0x20 + -7;
              }
              tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
              if (*(int *)(uintptr_t)(0x1c0c) == 0) {
                tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
              }
              else {
                tbc_call((const void *)ex_menu_plot_ea635, frame_buf,seg_ss);
              }
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
            if (idx != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bfe) == 1) {
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xb5b,0xe016);
            }
            else {
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xb69,0xe016);
            }
            if (idx != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bf2) == 0) {
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xb77,0xe016);
            }
            else {
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xb8d,0xe016);
            }
            if (idx != 0) {
              return;
            }
            if (*(int *)(uintptr_t)(0x1bf4) == 0) {
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xba3,0xe016);
            }
            else {
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xbba,0xe016);
            }
            if (idx != 0) {
              return;
            }
            tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
            if (idx != 0) {
              return;
            }
            tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xc11,0xe016);
            if (idx != 0) {
              return;
            }
            if (slot_3 != 0x31) break;
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc18,0xe016);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc1f,0xe016);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc27,0xe016);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc34,0xe016);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc4d,0xe016);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc59,0xe016);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc67,0xe016);
            if (idx != 0) {
              return;
            }
            idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xc70,0xe016);
            if (idx != 0) {
              return;
            }
            if (slot_2 == 0x31) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 0;
              *(uint16_t *)(uintptr_t)(0x1bee) = 0;
            }
            else if (slot_2 == 0x32) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 1;
            }
            else if (slot_2 == 0x33) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf6) = 5;
            }
            else if (slot_2 == 0x34) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf6) = 4;
            }
            else if (slot_2 == 0x35) {
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc76,0xe016);
              if (idx != 0) {
                return;
              }
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xc82,0xe016);
              if (idx != 0) {
                return;
              }
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc88,0xe016);
              if (idx != 0) {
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
              slot_1 = slot_1 + -1;
              if (slot != 0x6d) {
                slot_1 = slot_1 + (slot + -0x61) * 0x20 + 8;
              }
              *(int *)(uintptr_t)(0x1a28) = slot_1;
              if (*(uint16_t *)(uintptr_t)(0x1a28) < 8) {
                idx = 0;
              }
              else {
                idx = 0xc;
              }
              *(int *)(uintptr_t)(0x1bf6) = (*(uint16_t *)(uintptr_t)(0x1a28) >> 1) + idx;
              *(uint16_t *)(uintptr_t)(0x1bea) = 1;
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
              if (idx != 0) {
                return;
              }
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc98,0xe016);
              if (idx != 0) {
                return;
              }
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xc9d,0xe016);
              if (idx != 0) {
                return;
              }
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xca5,0xe016);
              if (idx != 0) {
                return;
              }
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xcb9,0xe016);
              if (idx != 0) {
                return;
              }
              idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xcca,0xe016);
              if (idx != 0) {
                return;
              }
              if (slot_4 == 0x31) {
                *(uint16_t *)(uintptr_t)(0x1c0c) = 0;
              }
              else {
                *(uint16_t *)(uintptr_t)(0x1c0c) = 1;
              }
            }
            else if (slot_2 == 0x36) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 0;
              *(uint16_t *)(uintptr_t)(0x1bee) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf0) = 0;
            }
            else if (slot_2 == 0x37) {
              *(uint16_t *)(uintptr_t)(0x1bea) = 0;
              *(uint16_t *)(uintptr_t)(0x1bec) = 0;
              *(uint16_t *)(uintptr_t)(0x1bee) = 1;
              *(uint16_t *)(uintptr_t)(0x1bf0) = 1;
            }
          }
          if (slot_3 != 0x32) break;
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xccd,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xcd4,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xcdc,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xce2,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xce8,0xe016);
          if (idx != 0) {
            return;
          }
          if (slot_2 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1bfe) = 1;
          }
          else if (slot_2 == 0x32) {
            *(uint16_t *)(uintptr_t)(0x1bfe) = 0;
          }
        }
        if (slot_3 != 0x33) break;
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xceb,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xcf8,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd00,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd07,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xd0e,0xe016);
        if (idx != 0) {
          return;
        }
        if (slot_2 == 0x31) {
          *(uint16_t *)(uintptr_t)(0x1bf2) = 1;
        }
        else if (slot_2 == 0x32) {
          *(uint16_t *)(uintptr_t)(0x1bf2) = 0;
        }
      }
      if (slot_3 != 0x34) break;
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd11,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd1f,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd27,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd2e,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xd36,0xe016);
      if (idx != 0) {
        return;
      }
      if (slot_2 == 0x31) {
        *(uint16_t *)(uintptr_t)(0x1bf4) = 0;
      }
      else if (slot_2 == 0x32) {
        *(uint16_t *)(uintptr_t)(0x1bf4) = 1;
      }
    }
    if (slot_3 == 0x35) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd39,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd56,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 0xfc19);
    }
    else {
      if (slot_3 != 0x36) {
        if (slot_3 == 0x38) {
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd82,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd92,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd9a,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xda1,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xda9,0xe016);
          if (idx != 0) {
            return;
          }
          if (slot_2 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1bf8) = 0;
          }
          else if (slot_2 == 0x32) {
            *(uint16_t *)(uintptr_t)(0x1bf8) = 1;
          }
        }
        else if (slot_3 == 0x37) {
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xdac,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xdc0,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xdc8,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xdcf,0xe016);
          if (idx != 0) {
            return;
          }
          idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xdd6,0xe016);
          if (idx != 0) {
            return;
          }
          if (slot_2 == 0x31) {
            *(uint16_t *)(uintptr_t)(0x1bfa) = 1;
          }
          else if (slot_2 == 0x32) {
            *(uint16_t *)(uintptr_t)(0x1bfa) = 0;
          }
        }
        goto lbl;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd64,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xd74,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
    }
    if (idx != 0) {
      return;
    }
  } while( true );
}

/** @brief ex_menu_plot_e98e2 @ e87c:1122 (phys 0xE98E2, 0xE98E2..0xE9BC0, 735 B) */
void ex_menu_plot_e98e2(uint16_t arg0,uint16_t *arg1)
{
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_3 = 0;
    int slot = 0;
    uint8_t frame_buf [56] = {0};
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_2;
    (void)slot_1;
    (void)slot_3;
    (void)slot;
    (void)frame_buf;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
  *arg1 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
  do {
    while( true ) {
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
      if (idx != 0) {
        return;
      }
      tbc_call((const void *)ex_menu_plot_ea686, frame_buf,seg_ss);
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, frame_buf,seg_ss);
      if (idx != 0) {
        return;
      }
      if (*(int *)(uintptr_t)(0x1c10) == 2) {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xdfe,0xe016);
      }
      else if (*(int *)(uintptr_t)(0x1c10) == 4) {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe12,0xe016);
      }
      else {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe25,0xe016);
      }
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe41,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xe50,0xe016);
      if (idx != 0) {
        return;
      }
      if (slot_2 == 0x31) break;
      if (slot_2 == 0x32) {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe7c,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe89,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe90,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe98,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xea8,0xe016);
        if (idx != 0) {
          return;
        }
        if (slot_1 == 0x31) {
          *(uint16_t *)(uintptr_t)(0x1c10) = 4;
        }
        else if (slot_1 == 0x32) {
          *(uint16_t *)(uintptr_t)(0x1c10) = 2;
        }
        else {
          *(uint16_t *)(uintptr_t)(0x1c10) = 6;
        }
      }
      else if (slot_2 == 0x33) {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xeac,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xeb8,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xebe,0xe016);
        if (idx != 0) {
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
        slot_3 = slot_3 - 1;
        if (slot != 0x6d) {
          slot_3 = slot_3 + (slot + -0x61) * 0x20 + 8;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xece,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xeda,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xee1,0xe016);
        if (idx != 0) {
          return;
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xee9,0xe016);
        if (idx != 0) {
          return;
        }
        slot_4 = (uint16_t)(uintptr_t)(slot_1 == 0x31);
        slot_6 = 0x11;
        slot_5 = slot_3;
        tbc_call((const void *)ex_trig_head_e6f57, slot_3 / 4);
      }
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe54,0xe016);
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xe6f,0xe016);
    if (idx != 0) {
      return;
    }
    idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 2);
  } while (idx == 0);
  return;
}

/** @brief ex_menu_plot_e9bc1 @ e000:9bc1 (phys 0xE9BC1, 0xE9BC1..0xE9CDC, 284 B) */
void ex_menu_plot_e9bc1(uint16_t *arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var_2 = 0;
    uint16_t tmp_var_1 = 0;
    int tmp_var = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
    (void)tmp_var_2;
    (void)tmp_var_1;
    (void)tmp_var;
  *arg0 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
  idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 4);
  if ((idx == 0) && (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xeec,0xe016), idx == 0)) {
    while ((idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xf00,0xe016), idx == 0 &&
           ((idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0270, 0xf0c,0xe016), idx == 0 &&
            (idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xf12,0xe016), idx == 0))))) {
      if (tmp_var == 0x6d) {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 1);
      }
      else {
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f01b4, 1);
      }
      if (idx != 0) {
        return;
      }
      tmp_var_1 = tmp_var_1 - 1;
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xf22,0xe016);
      if (idx != 0) {
        return;
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f0212, 0);
      if (idx != 0) {
        return;
      }
      if (tmp_var != 0x6d) {
        tmp_var_1 = tmp_var_1 + (tmp_var + -0x61) * 0x20 + 8;
      }
      if (tmp_var_1 < 8) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + tmp_var_1 * 8 + 0x7000) = tmp_var_2;
      }
      else {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + (tmp_var_1 * 4 + 0x60) * 2 + 0x7000) = tmp_var_2;
      }
    }
  }
  return;
}

/** @brief ex_ram28_head_e9cdd @ e87c:151d (phys 0xE9CDD, 0xE9CDD..0xEA32B, 1615 B) */
uint16_t ex_ram28_head_e9cdd(uint16_t arg0,uint16_t *arg1)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_3 = 0;
    int slot = 0;
    int frame_buf [3] = {0};
    uint8_t frame_buf_3 [6] = {0};
    uint8_t frame_buf_2 [6] = {0};
    uint8_t frame_buf_1 [6] = {0};
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_3;
    (void)slot;
    (void)frame_buf;
    (void)frame_buf_3;
    (void)frame_buf_2;
    (void)frame_buf_1;
    (void)slot_2;
    (void)slot_1;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
  *arg1 = 0x20;
  tbc_call((const void *)diag_mon_monitor_dispatch_f045e);
  tbc_call((const void *)corct_table_load_linear_impl);
  slot_6 = 0;
  slot_1 = 0;
  slot_2 = 0;
  slot_4 = (*(uint16_t *)(uintptr_t)(0x1bea) & 1) << 5 | (*(uint16_t *)(uintptr_t)(0x1bec) & 1) << 6 | (*(uint16_t *)(uintptr_t)(0x1bfe) & 1) << 7 |
             0x600e | (*(uint16_t *)(uintptr_t)(0x1c08) & 1) << 4 | (*(uint16_t *)(uintptr_t)(0x1bf4) & 1) << 8 |
             (*(uint16_t *)(uintptr_t)(0x1bf0) & 1) << 9 | (*(uint16_t *)(uintptr_t)(0x1bf8) & 1) << 10 | (*(uint16_t *)(uintptr_t)(0x1bfa) & 1) << 0xb
             | (*(uint16_t *)(uintptr_t)(0x1bf2) & 1) << 0xc | *(int *)(uintptr_t)(0x1bee) << 0xf;
  val = (*(uint16_t *)(uintptr_t)(0x1be8) & 1) << 0xc;
  slot_5 = val | 0x4306;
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
    tbc_call((const void *)post_diag_rom_ram_shm_e3f40, frame_buf_1,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f40, frame_buf_2,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f40, frame_buf_3,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf,seg_ss);
    if (*(int *)(uintptr_t)(0x1c0c) != 0) {
      *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = (char)*(uint16_t *)(uintptr_t)(0x1bf6);
      tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1a28) / 4);
    }
    do {
      while( true ) {
        slot = frame_buf[0] + 10;
        tbc_call((const void *)strobe_load_pipeline_impl, frame_buf_1,seg_ss);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = slot_5;
        val_1 = tbc_call((const void *)ex_menu_plot_ea32c, *(uint16_t *)(uintptr_t)(0x1bfc));
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = val_1;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = slot_4;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = *(uint16_t *)(uintptr_t)(0x1be4);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = *(uint16_t *)(uintptr_t)(0x1be2);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
        for (; slot != 0; slot = slot + -1) {
          tbc_call((const void *)crt_delay_ms_upper, 1);
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 2);
        if (idx != 0) {
          return 1;
        }
        if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0) break;
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xf30,0xe016);
        if (idx != 0) {
          return 1;
        }
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xf3c,0xe016);
    } while (idx == 0);
  }
  else {
    if (*(int *)(uintptr_t)(0x1bf6) == 5) {
      *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = 5;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = 0xff;
      slot_4 = slot_4 | 1;
      slot_5 = val | 0x306 | *(int *)(uintptr_t)(0x1be6) << 0xe;
    }
    else {
      val_1 = tbc_call((const void *)ex_menu_plot_ea32c, *(uint16_t *)(uintptr_t)(0x1bfc));
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x20) = val_1;
      *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b58) + 0x7700) = (char)*(uint16_t *)(uintptr_t)(0x1bf6);
      if (*(int *)(uintptr_t)(0x1bf6) != 4) {
        tbc_call((const void *)ex_trig_head_e6f57, *(uint16_t *)(uintptr_t)(0x1a28) / 4);
      }
      slot_4 = slot_4 & 0xfffe;
      slot_5 = slot_5 & 0x2fff | 0x4000;
    }
    tbc_call((const void *)post_diag_rom_ram_shm_e3f40, frame_buf_1,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f40, frame_buf_2,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f40, frame_buf_3,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e4007, frame_buf,seg_ss);
    tbc_call((const void *)post_diag_rom_ram_shm_e3f74, frame_buf,seg_ss);
    do {
      while( true ) {
        slot = frame_buf[0] + 10;
        tbc_call((const void *)strobe_load_pipeline_impl, frame_buf_1,seg_ss);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x46) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x12) = 3;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = slot_5;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0x4000;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x50) = 0;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x52) = *(uint16_t *)(uintptr_t)(0x1be4);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x54) = *(uint16_t *)(uintptr_t)(0x1be2);
        if (*(int *)(uintptr_t)(0x1bf6) == 5) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = slot_4;
        }
        else {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x22) = slot_4;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
        }
        for (slot_3 = 0; slot_3 < 3; slot_3 = slot_3 + 1) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x14) = 0;
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) = 0xc006;
        for (; slot != 0; slot = slot + -1) {
          tbc_call((const void *)crt_delay_ms_upper, 1);
        }
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f03dd, 2);
        if (idx != 0) {
          return 1;
        }
        if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x56) & 0x8000) == 0) break;
        idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xf47,0xe016);
        if (idx != 0) {
          return 1;
        }
      }
      idx = tbc_call((const void *)diag_mon_monitor_dispatch_f031d, 0xf53,0xe016);
    } while (idx == 0);
  }
  return 1;
}

/** @brief ex_menu_plot_ea32c @ e000:a32c (phys 0xEA32C, 0xEA32C..0xEA351, 38 B) */
void ex_menu_plot_ea32c(void)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)val;
    (void)val_1;
  val_1 = 0;
  val = 2000;
  tbc_call((const void *)crt_upper_fmt_str_eae74, 0xff00,0xffff);
  tbc_call((const void *)crt_upper_fmt_str_eae2a, val,val_1);
  return;
}

/** @brief corct_table_load_linear_impl @ e000:a352 (phys 0xEA352, 0xEA352..0xEA3DA, 137 B) */
void corct_table_load_linear_impl(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot;
    (void)tmp_var;
    (void)slot_2;
    (void)slot_1;
  tmp_var = 0;
  slot_2 = 0;
  slot_1 = 0;
  tbc_call((const void *)strobe_load_pipeline_impl, &tmp_var,seg_ss);
  for (slot = 0; slot < 0x100; slot = slot + 1) {
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e) = slot << 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x18) = slot;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1c) = 7;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x40) = 0;
  }
  return;
}

/** @brief crt_seg_to_phys20_upper @ e000:a3dc (phys 0xEA3DC, 0xEA3DC..0xEA409, 46 B) */
void crt_seg_to_phys20_upper(void)
{
    uint32_t val = 0;
    (void)val;
  val = tbc_call((const void *)crt_upper_fmt_str_eaeb4, 4,0);
  tbc_call((const void *)crt_upper_fmt_str_eade2, val);
  return;
}

/** @brief ex_menu_plot_ea40a @ e000:a40a (phys 0xEA40A, 0xEA40A..0xEA43C, 51 B) */
void ex_menu_plot_ea40a(void)
{
  tbc_call((const void *)crt_upper_fmt_str_eadf1, 0xf,0);
  tbc_call((const void *)crt_upper_fmt_str_eaecd, 4,0);
  return;
}

/** @brief crt_delay_ms_upper @ e000:a43d (phys 0xEA43D, 0xEA43D..0xEA477, 59 B) */
void crt_delay_ms_upper(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x62) = arg0 * 2000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x60) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) = 0xc000;
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x66) & 0x8000) == 0x8000);
  return;
}

/** @brief ex_menu_plot_ea478 @ e000:a478 (phys 0xEA478, 0xEA478..0xEA53E, 199 B) */
uint32_t ex_menu_plot_ea478(uint16_t arg0,uint16_t arg1)
{
    uint16_t val = 0;
    int idx = 0;
    char sign_flag = 0;
    char ovf_flag = 0;
    uint32_t val_1 = 0;
    uint32_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)sign_flag;
    (void)ovf_flag;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
  val_2 = CONCAT22(arg1,arg0);
  tbc_call((const void *)crt_upper_fmt_str_eae00, 1,0);
  if (ovf_flag != sign_flag) {
    val_1 = tbc_call((const void *)crt_upper_fmt_str_eae2a, 2,0);
    do {
      val_4 = 0;
      val_3 = 2;
      val_2 = val_1;
      tbc_call((const void *)crt_upper_fmt_str_eae2a, val_1);
      tbc_call((const void *)crt_upper_fmt_str_eade2, val_2);
      val_2 = tbc_call((const void *)crt_upper_fmt_str_eae2a, val_3,val_4);
      val_1 = tbc_call((const void *)crt_upper_fmt_str_eaee6, val_1);
      tbc_call((const void *)crt_upper_fmt_str_eae00, val_2);
      if (ovf_flag != sign_flag) {
        idx = -(int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
        val = (uint16_t)(uintptr_t)((int)(uintptr_t)val_1 != 0);
        ovf_flag = SBORROW2(idx,val);
        sign_flag = (int)(uintptr_t)(idx - val) < 0;
      }
      tbc_call((const void *)crt_upper_fmt_str_eae00, 1,0);
      val_1 = val_2;
    } while (ovf_flag != sign_flag);
  }
  return val_2;
}

/** @brief ex_menu_plot_ea53f @ e000:a53f (phys 0xEA53F, 0xEA53F..0xEA612, 212 B) */
void ex_menu_plot_ea53f(uint16_t *arg0,int arg1,uint16_t *arg2,uint16_t *arg3)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val = 0;
    uint32_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)word_ptr;
    (void)idx;
    (void)word_ptr_1;
    (void)val;
    (void)val_1;
  for (idx = 0; idx < arg1; idx = idx + 1) {
  }
  val_1 = tbc_call((const void *)crt_upper_fmt_str_eae2a, arg1,arg1 >> 0xf);
  *arg2 = (int)(uintptr_t)val_1;
  ((uint16_t *)(uintptr_t)(arg2))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  for (idx = 0; word_ptr = arg0, idx < arg1; idx = idx + 1) {
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    word_ptr_1 = (uint16_t *)(uintptr_t)(arg0);
    arg0 = (uint16_t *)CONCAT22(val,word_ptr_1 + 2);
    val_1 = tbc_call((const void *)crt_upper_fmt_str_eaee6, *word_ptr,word_ptr_1[1]);
    tbc_call((const void *)crt_upper_fmt_str_eae74, val_1);
  }
  val_1 = tbc_call((const void *)crt_upper_fmt_str_eae2a, arg1 + -1,arg1 + -1 >> 0xf);
  val_1 = tbc_call((const void *)ex_menu_plot_ea478, val_1);
  *arg3 = (int)(uintptr_t)val_1;
  ((uint16_t *)(uintptr_t)(arg3))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  return;
}

/** @brief ex_menu_plot_ea613 @ e000:a613 (phys 0xEA613, 0xEA613..0xEA634, 34 B) */
void ex_menu_plot_ea613(char *arg0,char *arg1)
{
    char ch = 0;
    char * str_ptr = 0;
    char * str_ptr_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)ch;
    (void)str_ptr;
    (void)str_ptr_1;
  do {
    str_ptr_1 = arg1;
    str_ptr = arg0;
    arg0 = (char *)CONCAT22(TBC_HI16(arg0),(char *)(uintptr_t)(arg0) + 1);
    arg1 = (char *)CONCAT22(TBC_HI16(arg1),(char *)(uintptr_t)(arg1) + 1);
    ch = *str_ptr_1;
    *str_ptr = ch;
  } while (ch != '\0');
  return;
}

/** @brief ex_menu_plot_ea635 @ e000:a635 (phys 0xEA635, 0xEA635..0xEA66A, 54 B) */
void ex_menu_plot_ea635(char *arg0,char *arg1)
{
    char ch = 0;
    char * str_ptr = 0;
    char * str_ptr_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)ch;
    (void)str_ptr;
    (void)str_ptr_1;
  while (*arg0 != '\0') {
    arg0 = (char *)CONCAT22(TBC_HI16(arg0),(char *)(uintptr_t)(arg0) + 1);
  }
  do {
    str_ptr_1 = arg1;
    str_ptr = arg0;
    arg0 = (char *)CONCAT22(TBC_HI16(arg0),(char *)(uintptr_t)(arg0) + 1);
    arg1 = (char *)CONCAT22(TBC_HI16(arg1),(char *)(uintptr_t)(arg1) + 1);
    ch = *str_ptr_1;
    *str_ptr = ch;
  } while (ch != '\0');
  return;
}

/** @brief ex_menu_plot_ea66b @ e000:a66b (phys 0xEA66B, 0xEA66B..0xEA685, 27 B) */
void ex_menu_plot_ea66b(void)
{
  tbc_call((const void *)ex_menu_plot_ea6a2, 0);
  return;
}

/** @brief ex_menu_plot_ea686 @ e000:a686 (phys 0xEA686, 0xEA686..0xEA6A1, 28 B) */
void ex_menu_plot_ea686(void)
{
  tbc_call((const void *)ex_menu_plot_ea6a2, 1);
  return;
}

/** @brief ex_menu_plot_ea6a2 @ e000:a6a2 (phys 0xEA6A2, 0xEA6A2..0xEAA08, 871 B) */
void ex_menu_plot_ea6a2(int arg0,uint8_t *arg1,uint32_t *arg2)
{
    uint32_t val = 0;
    uint8_t * byte_ptr = 0;
    char * str_ptr = 0;
    uint8_t * byte_ptr_1 = 0;
    uint8_t * byte_ptr_2 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    char tmp_var_3 [2] = {0};
    char * tmp_var_2 = 0;
    uint8_t * frame_ptr = 0;
    uint8_t * tmp_var_1 = 0;
    uint8_t slot = 0;
    uint8_t slot_1 = 0;
    uint8_t * tmp_var_4 = 0;
    uint32_t tmp_var = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)byte_ptr;
    (void)str_ptr;
    (void)byte_ptr_1;
    (void)byte_ptr_2;
    (void)val_1;
    (void)seg_ss;
    (void)tmp_var_3;
    (void)tmp_var_2;
    (void)frame_ptr;
    (void)tmp_var_1;
    (void)slot;
    (void)slot_1;
    (void)tmp_var_4;
    (void)tmp_var;
  tmp_var_4 = (char *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10),(uint32_t *)(uintptr_t)(arg2) + 1);
  tmp_var_1 = (uint8_t *)(uintptr_t)*arg2;
  while (byte_ptr_1 = tmp_var_1, byte_ptr = arg1, *tmp_var_1 != 0) {
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)tmp_var_1 >> 0x10);
    byte_ptr_2 = (uint8_t *)(uintptr_t)(tmp_var_1);
    frame_ptr = tmp_var_1;
    if (*tmp_var_1 == 0x25) {
      tmp_var_1 = (uint8_t *)CONCAT22(val_1,byte_ptr_2 + 1);
      slot_1 = 0x20;
      if (*tmp_var_1 == 0x2d) {
        tmp_var_1 = (uint8_t *)CONCAT22(val_1,byte_ptr_2 + 2);
      }
      if ((0x2f < *tmp_var_1) && (*tmp_var_1 < 0x3a)) {
        if (*tmp_var_1 == 0x30) {
          slot_1 = 0x30;
        }
        tbc_call((const void *)ex_menu_plot_eaa09, &tmp_var_1,seg_ss);
      }
      if (*tmp_var_1 == 0x2e) {
        tmp_var_1 = (uint8_t *)CONCAT22(TBC_HI16(tmp_var_1),(uint8_t *)(uintptr_t)(tmp_var_1) + 1);
        if ((0x2f < *tmp_var_1) && (*tmp_var_1 < 0x3a)) {
          tbc_call((const void *)ex_menu_plot_eaa09, &tmp_var_1,seg_ss);
        }
      }
      if (*tmp_var_1 == 0x6c) {
        tmp_var_1 = (uint8_t *)CONCAT22(TBC_HI16(tmp_var_1),(uint8_t *)(uintptr_t)(tmp_var_1) + 1);
      }
      byte_ptr_1 = tmp_var_1;
      tmp_var_1 = (uint8_t *)CONCAT22(TBC_HI16(tmp_var_1),(uint8_t *)(uintptr_t)(tmp_var_1) + 1);
      slot = *byte_ptr_1;
      tmp_var = (char *)CONCAT22(seg_ss,tmp_var_3);
      if (slot == 0x25) {
        if (arg0 == 0) {
          tbc_call((const void *)crt_upper_hw_io_eb820, 0x25);
        }
        else {
          arg1 = (uint8_t *)CONCAT22(TBC_HI16(arg1),(uint8_t *)(uintptr_t)(arg1) + 1);
          *byte_ptr = 0x25;
        }
      }
      else if (slot == 99) {
        tmp_var_3[0] = *tmp_var_4;
        tbc_call((const void *)ex_menu_plot_eac42, tmp_var_3,seg_ss);
        tmp_var_4 = (char *)CONCAT22(TBC_HI16(tmp_var_4),(char *)(uintptr_t)(tmp_var_4) + 2);
      }
      else if (slot == 100) {
        tbc_call((const void *)ex_menu_plot_eaa63, &tmp_var_4,seg_ss);
        tbc_call((const void *)ex_menu_plot_eac42, (char *)(uintptr_t)(tmp_var),(int)(uintptr_t)((uint32_t)(uintptr_t)tmp_var >> 0x10));
      }
      else if (slot == 0x6f) {
        tbc_call((const void *)ex_menu_plot_eaa63, &tmp_var_4,seg_ss);
        tbc_call((const void *)ex_menu_plot_eac42, (char *)(uintptr_t)(tmp_var),(int)(uintptr_t)((uint32_t)(uintptr_t)tmp_var >> 0x10));
      }
      else if (slot == 0x73) {
        tmp_var = *(char **)(uintptr_t)(tmp_var_4);
        do {
          str_ptr = tmp_var;
          val = (uint32_t)(uintptr_t)tmp_var >> 0x10;
          tmp_var = (char *)CONCAT22((int)(uintptr_t)val,tmp_var_2 + 1);
        } while (*str_ptr != '\0');
        tbc_call((const void *)ex_menu_plot_eac42, (int)*(uint32_t *)(uintptr_t)(tmp_var_4),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(tmp_var_4) >> 0x10));
        tmp_var_4 = (char *)CONCAT22(TBC_HI16(tmp_var_4),(char *)(uintptr_t)(tmp_var_4) + 4);
      }
      else if (slot == 0x75) {
        tbc_call((const void *)ex_menu_plot_eaa63, &tmp_var_4,seg_ss);
        tbc_call((const void *)ex_menu_plot_eac42, (char *)(uintptr_t)(tmp_var),(int)(uintptr_t)((uint32_t)(uintptr_t)tmp_var >> 0x10));
      }
      else if (slot == 0x78) {
        tbc_call((const void *)ex_menu_plot_eaa63, &tmp_var_4,seg_ss);
        tbc_call((const void *)ex_menu_plot_eac42, (char *)(uintptr_t)(tmp_var),(int)(uintptr_t)((uint32_t)(uintptr_t)tmp_var >> 0x10));
      }
      else {
        while( true ) {
          byte_ptr_1 = frame_ptr;
          byte_ptr = arg1;
          if ((uint8_t *)(uintptr_t)(tmp_var_1) <= (uint8_t *)(uintptr_t)(frame_ptr)) break;
          if (arg0 == 0) {
            frame_ptr = (uint8_t *)CONCAT22(TBC_HI16(frame_ptr),(uint8_t *)(uintptr_t)(frame_ptr) + 1);
            tbc_call((const void *)crt_upper_hw_io_eb820, *byte_ptr_1);
          }
          else {
            arg1 = (uint8_t *)CONCAT22(TBC_HI16(arg1),(uint8_t *)(uintptr_t)(arg1) + 1);
            frame_ptr = (uint8_t *)CONCAT22(TBC_HI16(frame_ptr),(uint8_t *)(uintptr_t)(frame_ptr) + 1);
            *byte_ptr = *byte_ptr_1;
          }
        }
      }
    }
    else if (arg0 == 0) {
      tmp_var_1 = (uint8_t *)CONCAT22(val_1,byte_ptr_2 + 1);
      tbc_call((const void *)crt_upper_hw_io_eb820, *byte_ptr_1);
    }
    else {
      arg1 = (uint8_t *)CONCAT22(TBC_HI16(arg1),(uint8_t *)(uintptr_t)(arg1) + 1);
      tmp_var_1 = (uint8_t *)CONCAT22(val_1,byte_ptr_2 + 1);
      *byte_ptr = *byte_ptr_1;
    }
  }
  if (arg0 != 0) {
    *arg1 = 0;
  }
  return;
}

/** @brief ex_menu_plot_eaa09 @ e000:aa09 (phys 0xEAA09, 0xEAA09..0xEAA62, 90 B) */
int ex_menu_plot_eaa09(uint32_t *arg0)
{
    uint8_t * byte_ptr = 0;
    uint8_t * slot_1 = 0;
    int slot = 0;
    (void)arg0;
    (void)byte_ptr;
    (void)slot_1;
    (void)slot;
  slot_1 = (uint8_t *)(uintptr_t)*arg0;
  slot = 0;
  while (((byte_ptr = slot_1, *slot_1 != 0 && (0x2f < *slot_1)) && (*slot_1 < 0x3a))) {
    slot_1 = (uint8_t *)CONCAT22(TBC_HI16(slot_1),(uint8_t *)(uintptr_t)(slot_1) + 1);
    slot = slot * 10 + (uint16_t)*byte_ptr + -0x30;
  }
  *(uint8_t **)(uintptr_t)(arg0) = (uint8_t *)(uintptr_t)(slot_1);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)(uint32_t *)(uintptr_t)(arg0) + 2) = TBC_HI16(slot_1);
  return slot;
}

/** @brief ex_menu_plot_eaa63 @ e000:aa63 (phys 0xEAA63, 0xEAA63..0xEAC41, 479 B) */
void ex_menu_plot_eaa63(int *arg0,int arg1,int arg2,uint16_t arg3,uint32_t *arg4,int *arg5)
{
    int * int_ptr = 0;
    char * str_ptr = 0;
    int idx = 0;
    int reg_dx = 0;
    int * int_ptr_1 = 0;
    uint16_t val_2 = 0;
    bool flag = 0;
    uint8_t val_3 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val = 0;
    uint32_t val_1 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    char slot = 0;
    char * frame_ptr = 0;
    int slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)int_ptr;
    (void)str_ptr;
    (void)idx;
    (void)reg_dx;
    (void)int_ptr_1;
    (void)val_2;
    (void)flag;
    (void)val_3;
    (void)ch;
    (void)ch_1;
    (void)val;
    (void)val_1;
    (void)slot_3;
    (void)slot_2;
    (void)slot;
    (void)frame_ptr;
    (void)slot_1;
  int_ptr_1 = (int *)(uintptr_t)(arg0);
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if (arg2 == 0) {
    ch_1 = false;
    ch = (int)(uintptr_t)arg3 < 0;
    flag = arg3 == 0;
    if (flag) {
      slot_3 = **(int **)(uintptr_t)(arg0);
      ch_1 = SBORROW2(reg_dx,reg_dx);
      ch = false;
      flag = true;
      slot_2 = 0;
      val = *(uint32_t *)(uintptr_t)(arg0);
      *arg0 = (int)(uintptr_t)val + 2;
      int_ptr_1[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    }
    else {
      slot_3 = **(int **)(uintptr_t)(arg0);
      slot_2 = slot_3 >> 0xf;
      val = *(uint32_t *)(uintptr_t)(arg0);
      *arg0 = (int)(uintptr_t)val + 2;
      int_ptr_1[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    }
  }
  else {
    ch_1 = false;
    ch = (int)(uintptr_t)arg3 < 0;
    flag = arg3 == 0;
    if (flag) {
      int_ptr = *(int **)(uintptr_t)(arg0);
      slot_3 = *int_ptr;
      slot_2 = ((int *)(uintptr_t)(int_ptr))[1];
      val = *(uint32_t *)(uintptr_t)(arg0);
      *arg0 = (int)(uintptr_t)val + 4;
      int_ptr_1[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    }
    else {
      int_ptr = *(int **)(uintptr_t)(arg0);
      slot_3 = *int_ptr;
      slot_2 = ((int *)(uintptr_t)(int_ptr))[1];
      val = *(uint32_t *)(uintptr_t)(arg0);
      *arg0 = (int)(uintptr_t)val + 4;
      int_ptr_1[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    }
  }
  val = CONCAT22(slot_2,slot_3);
  tbc_call((const void *)crt_upper_fmt_str_eae00, 0,0);
  val_3 = (arg3 & (!flag && ch_1 == ch)) == 0;
  if ((bool)val_3) {
    slot = ' ';
  }
  else {
    slot = '-';
    val = tbc_call((const void *)crt_upper_fmt_str_eaee6, slot_3,slot_2);
  }
  slot_1 = 0;
  frame_ptr = (char *)(uintptr_t)*arg4;
  while( true ) {
    str_ptr = frame_ptr;
    val_1 = tbc_call((const void *)crt_upper_fmt_str_eaf06, arg1,arg1 >> 0xf);
    tbc_call((const void *)crt_upper_fmt_str_eae23);
    if ((bool)val_3) break;
    idx = tbc_call((const void *)crt_upper_fmt_str_eaf2f, arg1,arg1 >> 0xf);
    if (idx < 10) {
      ch = '0';
    }
    else {
      ch = '7';
    }
    frame_ptr = (char *)CONCAT22(TBC_HI16(frame_ptr),(char *)(uintptr_t)(frame_ptr) + -1);
    *str_ptr = (char)idx + ch;
    slot_1 = slot_1 + 1;
    val_3 = slot_1 == 0;
    val = val_1;
  }
  tbc_call((const void *)crt_upper_fmt_str_eaef5, 9,0);
  ch = tbc_call((const void *)crt_upper_fmt_str_eade2, val);
  *frame_ptr = ch;
  idx = slot_1 + 1;
  if (slot == '-') {
    frame_ptr = (char *)CONCAT22(TBC_HI16(frame_ptr),(char *)(uintptr_t)(frame_ptr) + -1);
    *frame_ptr = '-';
    idx = slot_1 + 2;
  }
  slot_1 = idx;
  *(char **)(uintptr_t)(arg4) = (char *)(uintptr_t)(frame_ptr);
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)(uint32_t *)(uintptr_t)(arg4) + 2) = (int)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
  *arg5 = slot_1;
  return;
}

/** @brief ex_menu_plot_eac42 @ e000:ac42 (phys 0xEAC42, 0xEAC42..0xEAD40, 255 B) */
void ex_menu_plot_eac42(uint8_t *arg0,int arg1,int arg2,int arg3,uint8_t arg4,int arg5 ,int *arg6)
{
    uint8_t * word_ptr = 0;
    int slot_1 = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)word_ptr;
    (void)slot_1;
    (void)slot;
  if (arg1 < arg2) {
    slot = arg2 - arg1;
  }
  else {
    slot = 0;
  }
  if ((arg3 == 0) && (0 < slot)) {
    for (slot_1 = 0; slot_1 < slot; slot_1 = slot_1 + 1) {
      if (arg5 == 0) {
        tbc_call((const void *)crt_upper_hw_io_eb820, arg4);
      }
      else {
        word_ptr = *(uint8_t **)(uintptr_t)(arg6);
        *arg6 = *arg6 + 1;
        *word_ptr = arg4;
      }
    }
  }
  for (slot_1 = 0; slot_1 < arg1; slot_1 = slot_1 + 1) {
    if (arg5 == 0) {
      tbc_call((const void *)crt_upper_hw_io_eb820, *arg0);
    }
    else {
      word_ptr = *(uint8_t **)(uintptr_t)(arg6);
      *arg6 = *arg6 + 1;
      *word_ptr = *arg0;
    }
    arg0 = (uint8_t *)CONCAT22(TBC_HI16(arg0),(uint8_t *)(uintptr_t)(arg0) + 1);
  }
  if ((arg3 != 0) && (0 < slot)) {
    for (slot_1 = 0; slot_1 < slot; slot_1 = slot_1 + 1) {
      if (arg5 == 0) {
        tbc_call((const void *)crt_upper_hw_io_eb820, arg4);
      }
      else {
        word_ptr = *(uint8_t **)(uintptr_t)(arg6);
        *arg6 = *arg6 + 1;
        *word_ptr = arg4;
      }
    }
  }
  return;
}

/** @brief ex_menu_plot_ead41 @ e000:ad41 (phys 0xEAD41, 0xEAD41..0xEAD5F, 31 B) */
void ex_menu_plot_ead41(uint16_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) & ~arg0;
  return;
}

/** @brief diag_mask_irq_upper @ e000:ad60 (phys 0xEAD60, 0xEAD60..0xEAD7C, 29 B) */
void diag_mask_irq_upper(uint16_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) | arg0;
  return;
}

/** @brief ex_menu_plot_ead7d @ e000:ad7d (phys 0xEAD7D, 0xEAD7D..0xEADE1, 101 B) */
void ex_menu_plot_ead7d(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2a) = 7;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) = 0xff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x32) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x34) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x36) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x38) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3a) = 8;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3c) = 0x18;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x3e) = 8;
  tbc_call((const void *)upper_isr_trampoline_f06b4);
  return;
}

