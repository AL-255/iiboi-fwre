/**
 * @file timebase_strobe.c
 * @brief Tektronix 11801 TBC Strobe Generator, Ramp DAC, Delay Pipeline & Self-Calibration
 *
 * Reconstructed from:
 *   - Upper ROM: E595B (24-bit pipeline loader), E5A48 (10-bit Cal ADC readback),
 *                EA352 (256-entry ramp correction table loader),
 *                E45CE / E4722 (VCO & strobe frequency/delay measurement)
 *   - Lower ROM: C2FFF (master strobe/trigger/timer hardware programmer),
 *                C397D (background 3-state self-calibration machine),
 *                C1D93 (VCO fine-DAC convergence loop),
 *                C20BA (ramp linearity & delay calibration)
 *
 * Hardware Timing Architecture:
 *   The 11801 is a high-speed equivalent-time sampling oscilloscope (up to 50 GHz
 *   with sampling heads). The TBC synthesizes precision picosecond-resolution
 *   sampling strobes using:
 *     1. A dual-DAC Voltage-Controlled Oscillator (VCO):
 *          - Coarse Frequency DAC (8-bit,  PCS0+0x26, 0x00..0xFF)
 *          - Fine Frequency DAC   (12-bit, PCS0+0x24, 0x000..0xFFF)
 *          - Temperature Comp / Trigger Delay Adj DAC (PCS0+0x36)
 *     2. A 3-channel 24-bit Digital Delay Pipeline serially shifted via PCS0+0x1C:
 *          - Channel 0 (sel 0x003): Dot Delay (per-sample increment)
 *          - Channel 1 (sel 0x103): Initial Dot Delay (trigger-to-first-dot)
 *          - Channel 2 (sel 0x203): Holdoff upper bits (low 6 bits in PCS0+0x28[7:2])
 *     3. A 256-entry 12-bit Ramp Linearization / Correction Table:
 *          - Address at PCS0+0x18 (0..255), 12-bit data at PCS0+0x1E,
 *            write strobe at PCS0+0x40.
 *     4. Dual 80186 Hardware Timers (Timer 0 & Timer 1) used in tandem during
 *        calibration: Timer 0 counts external VCO/strobe pulses while Timer 1
 *        provides the precision measurement gate window.
 */

#include "hw_regs.h"
#include "tbc_internal.h"

extern i80186_pcb_t     *g_pcb;          /* 37F0:0000 */
extern tbc_pcs0_regs_t  *g_pcs0;         /* 3000:0000 */
extern volatile uint8_t *g_ram28;        /* 2800:0000 (Pipeline/Head RAM) */

/* Calibration constants persisted in battery-backed/shared struct at 1EFB:0000 */
typedef struct {
    uint8_t  reserved_00[0xD2];
    uint16_t vco_dly_adj;                /* +0xD2: DS:0xC032 -> PCS0+0x36 */
    uint16_t vco_fine_dac;               /* +0xD4: DS:0xC030 -> PCS0+0x24 */
    uint16_t vco_coarse_cal;             /* +0xD6: DS:0xC034 */
    uint16_t ramp_gain_cal;              /* +0xD8: DS:0xC036 */
    uint16_t reserved_da;
    uint32_t cal_slope_a;                /* +0xDC: DS:0xC1B0..C1B2 */
    uint32_t cal_offset_a;               /* +0xE0: DS:0xC19C..C19E */
    uint32_t cal_slope_b;                /* +0xE4: DS:0xC14E..C150 */
    uint32_t cal_offset_b;               /* +0xE8: DS:0xC198..C19A */
} tbc_cal_nvram_t;

extern tbc_cal_nvram_t  *g_cal_nvram;    /* DS:0x013A -> 1EFB:0000 */

/* Operational FW shadow registers & calibration state (DS=0x0010) */
extern uint16_t g_vco_fine_dac;          /* DS:0xC030 */
extern uint16_t g_trig_dly_adj;          /* DS:0xC032 */
extern uint16_t g_vco_coarse_cal;        /* DS:0xC034 */
extern uint16_t g_ramp_gain_cal;         /* DS:0xC036 */
extern uint16_t g_trig_mux_shadow;       /* DS:0x011C */
extern uint16_t g_timebase_mode_mask;    /* DS:0xB474 */
extern uint16_t g_timebase_hw_mask;      /* DS:0xB6B0 */
extern uint16_t g_ram28_mode_shadow;     /* DS:0xB492 */
extern uint16_t g_strobe_ctrl_shadow;    /* DS:0xC13C */
extern uint16_t g_timebase_mode_shadow;  /* DS:0xC13E */
extern uint16_t g_cal_state;             /* DS:0xC14C (0=VCO, 1=Ramp, 2=Commit) */
extern uint16_t g_cal_inhibit;           /* DS:0xC02C */
extern uint16_t g_cal_countdown;         /* DS:0xC1C0 (reloaded to 0x7F00) */
extern uint16_t g_holdoff_lo_shadow;     /* DS:0x1B4E (Upper ROM) */

/* External helper routines */
extern void pipeline_shift_24bit(const uint16_t words[3]); /* F075:004D / C2E85 */
extern void delay_ms(uint16_t ms);                         /* EA3D:006D */
extern void cli_enter(void);                               /* CA77:0145 */
extern void sti_exit(void);                                /* CA77:0147 */
extern void cal_vco_frequency(void);                       /* C33FD */
extern void cal_ramp_linearity(void);                      /* C49F7 */
extern void cal_compute_coeffs(void);                      /* C4163 */

/* ============================================================================
 * 1. Strobe Generator Pipeline Loader (Upper ROM: E595B)
 * ============================================================================ */

/**
 * @brief Load Initial Dot Delay, Dot Delay, and Holdoff into the Strobe Pipeline
 *
 * Uses PCS0+0x1C bits [9:8] to select the target 24-bit shift register:
 *   - 0x103: Initial Dot Delay (48-bit/24-bit word array)
 *   - 0x003: Dot Delay
 *   - 0x203: Holdoff >> 6 (upper bits), while Holdoff[5:0] << 2 is written to PCS0+0x28
 */
void strobe_load_pipeline(const uint16_t init_dot_delay[3],
                          const uint16_t dot_delay[3],
                          uint32_t holdoff)
{
    uint16_t base_ctrl = g_pcs0->strobe_ctrl & 0xFCFCU;

    /* 1. Initial Dot Delay (register select 1) */
    g_pcs0->strobe_ctrl = base_ctrl | 0x0103U;
    pipeline_shift_24bit(init_dot_delay);

    /* 2. Dot Delay (register select 0) */
    g_pcs0->strobe_ctrl = base_ctrl | 0x0003U;
    pipeline_shift_24bit(dot_delay);

    /* 3. Holdoff upper bits (register select 2), shifted right by 6 */
    uint32_t holdoff_hi = holdoff >> 6;
    uint16_t holdoff_words[3] = {
        (uint16_t)(holdoff_hi & 0xFFFFU),
        (uint16_t)(holdoff_hi >> 16),
        0
    };
    g_pcs0->strobe_ctrl = base_ctrl | 0x0203U;
    pipeline_shift_24bit(holdoff_words);

    /* 4. Holdoff lower 6 bits go into PCS0+0x28 bits [7:2] */
    g_holdoff_lo_shadow = (g_holdoff_lo_shadow & 0xFF00U) |
                          ((uint16_t)(holdoff & 0x3FU) << 2);
    g_pcs0->holdoff_lo_sts = g_holdoff_lo_shadow;
}

/* ============================================================================
 * 2. Ramp Linearization / Correction Table Loader (Upper ROM: EA352)
 * ============================================================================ */

/**
 * @brief Initialize the 256-entry 12-bit Strobe Ramp Correction Table with a linear ramp
 *
 * Each entry i (0..255) is written with value (i << 4) spanning 0x000..0xFF0:
 *   - PCS0+0x1E = 12-bit DAC correction word
 *   - PCS0+0x18 = 8-bit table address
 *   - PCS0+0x1C = 0x0007 (table write enable)
 *   - PCS0+0x40 = 0x0000 (write strobe pulse)
 */
void corct_table_load_linear(void)
{
    static const uint16_t zero_delay[3] = { 0, 0, 0 };
    strobe_load_pipeline(zero_delay, zero_delay, 0);

    for (uint16_t addr = 0; addr < 256; addr++) {
        g_pcs0->corct_data_dma1ack = addr << 4;
        g_pcs0->corct_addr         = addr;
        g_pcs0->strobe_ctrl        = 0x0007U;
        g_pcs0->corct_wr_strobe    = 0x0000U;
    }
}

/* ============================================================================
 * 3. Calibration / Sense 10-bit ADC Readback (Upper ROM: E5A48)
 * ============================================================================ */

/**
 * @brief Read the 10-bit Calibration / Strobe Sense ADC via PCS0+0x2C
 *
 * Waits 1 ms, polls PCS0+0x10 bit 12 (ADC_BUSY) until clear, and unpacks the
 * 10-bit ADC result from PCS0+0x2C:
 *   bits [7:0] = upper 8 bits (multiplied by 4)
 *   bits [7:6] = lower 2 bits (shifted right by 6)
 */
uint16_t cal_adc_read(void)
{
    delay_ms(1);
    while ((g_pcs0->exec_ctrl_sts & EXEC_CTRL_ADC_BUSY) != 0) {
    }
    uint16_t raw = g_pcs0->ramp_dac_adc;
    return ((raw & 0x00FFU) << 2) | ((raw >> 6) & 0x0003U);
}

/* ============================================================================
 * 4. Master Timebase / Strobe / Timer Hardware Programmer (Lower ROM: C2FFF)
 * ============================================================================ */

/**
 * @brief Program DACs, Head Select, Strobe Pipeline, and 80186 Timers 0/1
 *        for a Strobe/VCO Calibration or Delay Measurement Cycle (0xC2FFF)
 *
 * @param gate_shift  Timer 0 Compare B shift (1 << gate_shift)
 * @param dot_delay   Signed dot delay step (loaded as 2's-complement * -4)
 * @param corct_val   12-bit correction / ramp DAC value (PCS0+0x1E)
 * @param head_sel    8-bit sampling head / channel selector (2800:7700)
 * @param ramp_dac    12-bit Ramp/Trigger DAC value (PCS0+0x2C)
 */
void timebase_program_and_gate(uint8_t gate_shift,
                               int16_t dot_delay,
                               uint16_t corct_val,
                               uint8_t head_sel,
                               uint16_t ramp_dac)
{
    /* 1. Program VCO / Ramp / Delay DACs and Trigger Mux */
    g_pcs0->trig_dly_adj_dac = g_trig_dly_adj;
    g_pcs0->vco_fine_dac     = g_vco_fine_dac;
    g_pcs0->ramp_dac_adc     = ramp_dac;
    g_pcs0->trig_mux_ctrl    = g_trig_mux_shadow;

    /* 2. Select sampling head/channel in 2800:7700 and enable pipeline mode */
    g_ram28[TBC_RAM28_HEAD_SEL_OFF] = head_sel;
    g_timebase_mode_shadow = (g_timebase_hw_mask & g_timebase_mode_mask) | 0x60A2U;
    g_pcs0->timebase_mode = g_timebase_mode_shadow;

    *(volatile uint16_t *)&g_ram28[TBC_RAM28_MODE_OFF] = (g_ram28_mode_shadow & 0xFFFEU) | 1U;
    g_pcs0->strobe_ctrl = 0x5307U; /* Place strobe generator in load/reset state */

    /* 3. Configure 80186 Timer 0 (external pulse counter) and Timer 1 (gate timer) */
    g_pcb->t0con  = 0x4004U; /* Halt Timer 0, external clock, continuous */
    g_pcb->t1con  = 0x4005U; /* Halt Timer 1 */
    g_pcb->t0cnt  = 0x0000U;
    g_pcb->t0cmpb = (uint16_t)(1U << (gate_shift & 0x1FU));

    /* 4. Atomically load 24-bit pipeline & arm strobe hardware */
    uint16_t pipe_words[3] = { 0x0000U, (uint16_t)(dot_delay * -4), 0xFFFFU };
    cli_enter();
    pipeline_shift_24bit(pipe_words);
    g_pcs0->holdoff_lo_sts     = ((uint16_t)(-dot_delay) & 0x00FCU) | 0xFF00U;
    g_pcs0->holdoff_reset      = 0x0000U;
    g_pcs0->strobe_arm         = 0x0003U;
    g_pcs0->corct_data_dma1ack = corct_val;
    g_pcs0->corct_wr_strobe    = 0x0000U;

    /* Enable strobe run mode and fire strobe gate */
    g_strobe_ctrl_shadow = (g_strobe_ctrl_shadow & 0x3FFFU) | 0x4000U;
    g_pcs0->strobe_ctrl  = g_strobe_ctrl_shadow;
    g_pcs0->timebase_mode = g_timebase_mode_shadow;
    g_pcs0->strobe_gate  = 0x0000U;
    g_pcs0->strobe_latch_00 = g_pcs0->strobe_gate;
    g_pcs0->strobe_latch_00 = g_pcs0->holdoff_lo_sts;

    /* Start Timer 1 (0xC005) and Timer 0 (0xE006: EN + INH + INT + EXT) */
    g_pcb->t1cnt  = 0x0000U;
    g_pcb->t1cmpa = 0xFFFFU;
    g_pcb->t1con  = 0xC005U;
    g_pcb->t0con  = 0xE006U;

    /* Kick strobe gate up to 3 times if Timer 0 hasn't started counting */
    for (int retry = 0; retry < 3 && g_pcb->t0cnt == 0; retry++) {
        g_pcs0->strobe_gate     = 0x0000U;
        g_pcs0->strobe_latch_00 = g_pcs0->strobe_gate;
    }
    sti_exit();
}

/* ============================================================================
 * 5. Background 3-State Self-Calibration Machine (Lower ROM: C397D)
 * ============================================================================ */

/**
 * @brief Periodic background timebase self-calibration step (0xC397D)
 *
 * Cycles through 3 states whenever thermal/time drift requires recalibration:
 *   - State 0: VCO frequency calibration (C33FD -> adjusts Coarse/Fine DACs)
 *   - State 1: Ramp DAC linearity calibration (C49F7)
 *   - State 2: Compute final slope/offset coefficients (C4163) and persist them
 *              into the calibration struct at 1EFB:0000 (offsets +0xD2..+0xEA),
 *              then reload countdown timer to 0x7F00.
 */
void timebase_bg_calibration_step(void)
{
    switch (g_cal_state) {
    case 0:
        cal_vco_frequency();
        g_cal_state = 1;
        break;

    case 1:
        cal_ramp_linearity();
        g_cal_state = 2;
        break;

    case 2:
        if (g_cal_inhibit == 0) {
            cal_compute_coeffs();
            g_cal_nvram->vco_dly_adj    = g_trig_dly_adj;
            g_cal_nvram->vco_fine_dac   = g_vco_fine_dac;
            g_cal_nvram->vco_coarse_cal = g_vco_coarse_cal;
            g_cal_nvram->ramp_gain_cal  = g_ramp_gain_cal;
        }
        g_cal_countdown = 0x7F00U;
        g_cal_state     = 0;
        break;

    default:
        g_cal_state = 0;
        break;
    }
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief tbc_cal_vco_fine_converge @ c000:1d93 (phys 0xC1D93, 0xC1D93..0xC2088, 758 B) */
uint16_t tbc_cal_vco_fine_converge(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    bool bVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_a = 0;
    (void)iVar1;
    (void)uVar2;
    (void)iVar3;
    (void)unaff_DS;
    (void)bVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)uVar8;
    (void)uVar9;
    (void)uStack_e;
    (void)uStack_a;
  *(int *)(uintptr_t)(0xcd3c) = *(int *)(uintptr_t)(0xcd3c) + 1;
  uVar9 = 0;
  uVar8 = 4;
  tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e38),
                *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e36));
  uVar7 = tbc_call((const void *)tbc_fn_c0dea, uVar8,uVar9);
  iVar3 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
  uStack_e = (uint16_t)(uintptr_t)uVar7;
  uVar2 = *(uint16_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xc030) >> 8) * 2 + -0x32e6);
  if (iVar3 == 0) {
    if (uStack_e <= uVar2) {
      return 1;
    }
    if (*(int *)(uintptr_t)(0xcce8) == 0) {
      if (uStack_e < 0xa01) {
        *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
      }
      else if (uStack_e < 0x6401) {
        tbc_call((const void *)tbc_fn_c2089);
      }
      else {
        tbc_call((const void *)tbc_fn_c20a7);
        uStack_e = 0x6400;
      }
    }
    else if (uStack_e < 0x2801) {
      *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
    }
    else {
      tbc_call((const void *)tbc_fn_c2089);
    }
    uVar2 = uStack_e / uVar2 + 1 >> 1;
  }
  else {
    cVar6 = SBORROW2(iVar3,-1);
    iVar1 = iVar3 + 1;
    if (iVar3 == -1) {
      cVar6 = false;
      if (uStack_e != 0) {
        uStack_a = -uStack_e;
        if (uStack_a < uVar2 || -uVar2 == uStack_e) {
          return 1;
        }
        if (*(int *)(uintptr_t)(0xcce8) == 0) {
          if (uStack_a < 0xa01) {
            *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
          }
          else if (uStack_a < 0x6401) {
            tbc_call((const void *)tbc_fn_c2089);
          }
          else {
            tbc_call((const void *)tbc_fn_c20a7);
            uStack_a = 0x6400;
          }
        }
        else if (uStack_a < 0x2801) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_c2089);
        }
        uVar2 = -(uStack_a / uVar2 + 1 >> 1);
        goto LAB_c000_2030;
      }
      iVar1 = 0;
    }
    cVar5 = iVar1 < 0;
    tbc_call((const void *)tbc_fn_c0cf1, 0,0);
    if (cVar6 == cVar5) {
      cVar5 = '\0';
      cVar6 = *(int *)(uintptr_t)(0xcce8) < 0;
      bVar4 = *(int *)(uintptr_t)(0xcce8) == 0;
      if (bVar4) {
        tbc_call((const void *)tbc_fn_c0cf1, 0xf600,0xffff);
        if (bVar4 || cVar5 != cVar6) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_c0cf1, 0x9c00,0xffff);
          if (bVar4 || cVar5 != cVar6) {
            tbc_call((const void *)tbc_fn_c2089);
          }
          else {
            tbc_call((const void *)tbc_fn_c20a7);
            uVar7 = 0xffff9c00;
          }
        }
      }
      else {
        tbc_call((const void *)tbc_fn_c0cf1, 0xd800,0xffff);
        if (bVar4 || cVar5 != cVar6) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_c0cf1, 0x7000,0xfffe);
          if (bVar4 || cVar5 != cVar6) {
            tbc_call((const void *)tbc_fn_c2089);
          }
          else {
            tbc_call((const void *)tbc_fn_c20a7);
            uVar7 = 0xfffe7000;
          }
        }
      }
    }
    else {
      cVar5 = '\0';
      cVar6 = *(int *)(uintptr_t)(0xcce8) < 0;
      if (*(int *)(uintptr_t)(0xcce8) == 0) {
        tbc_call((const void *)tbc_fn_c0cf1, 0xa00,0);
        if (cVar5 == cVar6) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_c0cf1, 0x6400,0);
          if (cVar5 == cVar6) {
            tbc_call((const void *)tbc_fn_c2089);
          }
          else {
            tbc_call((const void *)tbc_fn_c20a7);
            uVar7 = 0x6400;
          }
        }
      }
      else {
        tbc_call((const void *)tbc_fn_c0cf1, 0x2800,0);
        if (cVar5 == cVar6) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_c0cf1, 0x9000,1);
          if (cVar5 == cVar6) {
            tbc_call((const void *)tbc_fn_c2089);
          }
          else {
            tbc_call((const void *)tbc_fn_c20a7);
            uVar7 = 0x19000;
          }
        }
      }
      tbc_call((const void *)tbc_fn_c73b9, uVar7);
    }
    iVar3 = tbc_call((const void *)tbc_fn_c73b9, uVar7);
    uVar2 = iVar3 + -1 >> 1;
  }
LAB_c000_2030:
  *(int *)(uintptr_t)(0xc030) = *(int *)(uintptr_t)(0xc030) + uVar2;
  if ((*(int *)(uintptr_t)(0xc030) < 0x1000) && (0xff < *(int *)(uintptr_t)(0xc030))) {
    uVar8 = *(uint16_t *)(uintptr_t)(0xc030);
    *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6ce) * 2 + -0x3d98) = uVar8;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = uVar8;
    *(int *)(uintptr_t)(0xc6ce) = *(int *)(uintptr_t)(0xc6ce) + 1;
    if (*(int *)(uintptr_t)(0xc6ce) == 0x10) {
      *(uint16_t *)(uintptr_t)(0xc6ce) = 0;
    }
    *(int *)(uintptr_t)(0xcd3e) = *(int *)(uintptr_t)(0xcd3e) + 1;
    uVar8 = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xc030) = 0x87f;
    *(int *)(uintptr_t)(0xcd42) = *(int *)(uintptr_t)(0xcd42) + 1;
    uVar8 = tbc_call((const void *)tbc_fn_c4f34);
  }
  return uVar8;
}

/** @brief tbc_fn_c2089 @ c000:2089 (phys 0xC2089, 0xC2089..0xC20A6, 30 B) */
void tbc_fn_c2089(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(int *)(uintptr_t)(0xcd3a) = *(int *)(uintptr_t)(0xcd3a) + 1;
  if (*(int *)(uintptr_t)(0xcd3a) == 3) {
    *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
    tbc_call((const void *)tbc_fn_c2ac0, 0x10);
  }
  return;
}

/** @brief tbc_fn_c20a7 @ c000:20a7 (phys 0xC20A7, 0xC20A7..0xC20B9, 19 B) */
void tbc_fn_c20a7(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
  tbc_call((const void *)tbc_fn_c2ac0, 0x75);
  return;
}

/** @brief tbc_cal_ramp_linearity_sweep @ c000:20ba (phys 0xC20BA, 0xC20BA..0xC2746, 1677 B) */
uint16_t tbc_cal_ramp_linearity_sweep(int param_1,int param_2,uint16_t param_3)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t extraout_DX = 0;
    int iVar6 = 0;
    int iVar7 = 0;
    int iVar8 = 0;
    int iVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t unaff_DS = 0;
    bool bVar11 = 0;
    bool bVar12 = 0;
    uint8_t uVar13 = 0;
    char cVar14 = 0;
    char cVar15 = 0;
    uint32_t uVar16 = 0;
    uint16_t uStack_46 = 0;
    uint32_t uStack_42 = 0;
    int iStack_34 = 0;
    int iStack_32 = 0;
    int iStack_2a = 0;
    int iStack_26 = 0;
    uint16_t uStack_20 = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)extraout_DX;
    (void)iVar6;
    (void)iVar7;
    (void)iVar8;
    (void)iVar9;
    (void)uVar10;
    (void)unaff_DS;
    (void)bVar11;
    (void)bVar12;
    (void)uVar13;
    (void)cVar14;
    (void)cVar15;
    (void)uVar16;
    (void)uStack_46;
    (void)uStack_42;
    (void)iStack_34;
    (void)iStack_32;
    (void)iStack_2a;
    (void)iStack_26;
    (void)uStack_20;
    (void)uStack_1e;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
    (void)stack0x0000;
  *(int *)(uintptr_t)(0xcd40) = *(int *)(uintptr_t)(0xcd40) + 1;
  iVar8 = 0xd - param_1;
  uVar1 = *(uint16_t *)(uintptr_t)(0xc032);
  uVar2 = *(uint16_t *)(uintptr_t)(0xc030);
  uVar3 = *(uint16_t *)(uintptr_t)(0x118);
  TBC_HI16(uStack_42) = iVar8 >> 0xf;
  uStack_46 = 0x20ee;
  TBC_LO16(uStack_42) = iVar8;
  tbc_call((const void *)tbc_fn_c0e03);
  *(int *)(uintptr_t)(0x118) = *(int *)(uintptr_t)(0x118) + 0x30d;
  TBC_HI16(uStack_42) = *(uint16_t *)(uintptr_t)(0xcbd6);
  TBC_LO16(uStack_42) = 0xc0cb;
  uVar4 = tbc_call((const void *)tbc_fn_c537d);
  if (param_2 == 0) {
    TBC_HI16(uStack_42) = *(uint16_t *)(uintptr_t)(0xc034);
    uStack_46 = 0xc4c7;
    TBC_LO16(uStack_42) = uVar4;
    iVar9 = tbc_call((const void *)tbc_fn_c5325);
    TBC_HI16(uStack_42) = *(uint16_t *)(uintptr_t)(0xc034);
    uStack_46 = 0xc4c7;
    TBC_LO16(uStack_42) = uVar4;
    iVar6 = tbc_call((const void *)tbc_fn_c5325);
    uStack_a = (uint16_t)(uintptr_t)(iVar9 + iVar6) >> 1;
  }
  else {
    uStack_a = param_3;
  }
  if (*(int *)(uintptr_t)(0x10a) != 0) {
    uStack_c = 0;
    iStack_26 = 0;
    iVar9 = 4 - iVar8;
    TBC_HI16(uStack_42) = 0;
    TBC_LO16(uStack_42) = 0;
    uStack_46 = uStack_a;
    uStack_20 = tbc_call((const void *)tbc_fn_c2867, param_1);
    bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
    uStack_46 = 0x2190;
    tbc_call((const void *)tbc_fn_c0e2b);
    if (bVar12) goto LAB_c000_2192;
    for (iVar6 = 0; iVar6 < 0x10; iVar6 = iVar6 + 1) {
      uStack_c = uStack_c + 0x100;
      if (0xfff < uStack_c) {
        uStack_c = 0xfff;
      }
      TBC_HI16(uStack_42) = 0;
      TBC_LO16(uStack_42) = 0;
      uStack_46 = uStack_a;
      uVar5 = tbc_call((const void *)tbc_fn_c2867, param_1);
      bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
      uStack_46 = 0x21e7;
      tbc_call((const void *)tbc_fn_c0e2b);
      if (bVar12) goto LAB_c000_2192;
      if (iVar9 < 0) {
        TBC_HI16(uStack_42) = -iVar9 >> 0xf;
        uStack_46 = uStack_20;
        TBC_LO16(uStack_42) = -iVar9;
        tbc_call((const void *)tbc_fn_c0e1c);
        uStack_46 = 0x222f;
        iStack_2a = tbc_call((const void *)tbc_fn_c0dea);
      }
      else {
        TBC_HI16(uStack_42) = iVar9 >> 0xf;
        uStack_46 = uStack_20;
        TBC_LO16(uStack_42) = iVar9;
        tbc_call((const void *)tbc_fn_c0e1c);
        uStack_46 = 0x220b;
        iStack_2a = tbc_call((const void *)tbc_fn_c0f10);
      }
      if (iStack_2a == 0) {
        iStack_2a = 1;
      }
      *(int *)(uintptr_t)(iVar6 * 2 + -0x32e6) = iStack_2a;
      iStack_26 = iStack_26 + iStack_2a;
      uStack_20 = uVar5;
    }
    iVar9 = 0;
    for (iStack_2a = 0; iStack_2a < 0x100; iStack_2a = iStack_2a + 0x100) {
      iStack_26 = iStack_26 - *(int *)(uintptr_t)(iVar9 * 2 + -0x32e6);
      iVar9 = iVar9 + 1;
    }
    iVar6 = iStack_26 >> 1;
    iStack_26 = 0;
    do {
      iVar7 = iVar9;
      iStack_26 = iStack_26 + *(int *)(uintptr_t)(iVar7 * 2 + -0x32e6);
      if (iVar6 <= iStack_26) break;
      iVar9 = iVar7 + 1;
    } while (iVar7 + 1 < 0x10);
    *(int *)(uintptr_t)(0xcd44) =
         iVar7 * 0x100 +
         ((iVar6 - (iStack_26 - *(int *)(uintptr_t)(iVar7 * 2 + -0x32e6))) * 0x100) /
         *(int *)(uintptr_t)(iVar7 * 2 + -0x32e6);
  }
  TBC_HI16(uStack_42) = 0;
  TBC_LO16(uStack_42) = 0;
  uStack_46 = uStack_a - 4;
  uVar16 = tbc_call((const void *)tbc_fn_c2867, param_1);
  bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
  uStack_46 = 0x2301;
  tbc_call((const void *)tbc_fn_c0e2b);
  if (!bVar12) {
    TBC_HI16(uStack_42) = 0;
    TBC_LO16(uStack_42) = 0;
    uStack_46 = uStack_a + 4;
    tbc_call((const void *)tbc_fn_c2867, param_1);
    bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
    uStack_46 = 0x232b;
    tbc_call((const void *)tbc_fn_c0e2b);
    if (!bVar12) {
      TBC_HI16(uStack_42) = 0;
      TBC_LO16(uStack_42) = 3;
      uStack_46 = (uint16_t)(uintptr_t)uVar16;
      tbc_call((const void *)tbc_fn_c0e1c);
      uStack_46 = 0x234a;
      uStack_12 = tbc_call((const void *)tbc_fn_c0f10);
      uVar5 = 0x708 >> ((uint8_t)iVar8 & 0x1f);
      if ((int)(uintptr_t)uStack_12 < (int)(uintptr_t)uVar5) {
        uStack_12 = uVar5;
      }
      uStack_a = uStack_a - 4;
      iVar9 = 0;
      do {
        uStack_1e = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar16 >> 0x10);
        uStack_20 = (uint16_t)(uintptr_t)uVar16;
        TBC_HI16(uStack_42) = uStack_12;
        TBC_LO16(uStack_42) = uStack_1e;
        uStack_46 = 0xc0cb;
        tbc_call((const void *)tbc_fn_c0e1c);
        uStack_46 = 0xc0cb;
        TBC_LO16(uStack_42) = extraout_DX;
        iStack_32 = tbc_call((const void *)tbc_fn_c73b9);
        if (iStack_32 == 0) goto LAB_c000_2405;
        iVar9 = iVar9 + 1;
        if (iVar9 == 8) {
          uStack_e = 0;
          uStack_10 = 0xff;
          uVar10 = uStack_10;
          goto LAB_c000_23f1;
        }
        if (2 < iVar9) {
          if (iStack_32 < 1) {
            iStack_32 = iStack_32 + -1;
          }
          else {
            iStack_32 = iStack_32 + 1;
          }
          iStack_32 = iStack_32 >> 1;
        }
        uStack_a = uStack_a + iStack_32;
        if ((int)(uintptr_t)uStack_a < 0x100) {
          if ((int)(uintptr_t)uStack_a < 0) {
            uStack_a = 0;
          }
        }
        else {
          uStack_a = 0xff;
        }
        TBC_HI16(uStack_42) = 0;
        TBC_LO16(uStack_42) = 0;
        uStack_46 = uStack_a;
        uVar16 = tbc_call((const void *)tbc_fn_c2867, param_1);
        bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
        uStack_46 = 0x24b5;
        tbc_call((const void *)tbc_fn_c0e2b);
      } while (!bVar12);
    }
  }
  goto LAB_c000_2192;
LAB_c000_23f1:
  uStack_10 = uVar10;
  uStack_20 = (uint16_t)(uintptr_t)uVar16;
  uVar10 = uStack_e + 1;
  cVar15 = SBORROW2(uStack_10,uVar10);
  cVar14 = (int)(uintptr_t)(uStack_10 - uVar10) < 0;
  uVar13 = uStack_10 == uVar10;
  if (uVar10 < uStack_10) {
    uStack_a = uStack_10 + uStack_e >> 1;
    TBC_HI16(uStack_42) = 0;
    TBC_LO16(uStack_42) = 0;
    uStack_46 = uStack_a;
    uVar16 = tbc_call((const void *)tbc_fn_c2867, param_1);
    uVar13 = (uint8_t *)(uintptr_t)(0xfffb) < (uint8_t *)&uStack_46;
    bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
    uStack_46 = 0x23ca;
    tbc_call((const void *)tbc_fn_c0e2b);
    if (bVar12) goto LAB_c000_2192;
    uStack_46 = 0x23e0;
    uStack_42 = uVar16;
    tbc_call((const void *)tbc_fn_c0e2b);
    uVar10 = uStack_a;
    if ((bool)uVar13) {
      uVar10 = uStack_10;
      uStack_e = uStack_a;
    }
    goto LAB_c000_23f1;
  }
  uStack_46 = 0x2413;
  uStack_42 = uVar16;
  uVar16 = tbc_call((const void *)tbc_fn_c0e1c);
  TBC_HI16(uStack_42) = 0;
  TBC_LO16(uStack_42) = 0;
  uStack_46 = 0x2428;
  tbc_call((const void *)tbc_fn_c0cf1);
  if (!(bool)uVar13 && cVar15 == cVar14) {
    uVar16 = CONCAT22(-(uint16_t)(uintptr_t)((int)(uintptr_t)uVar16 != 0) - (int)(uintptr_t)((uint32_t)(uintptr_t)uVar16 >> 0x10),-(int)(uintptr_t)uVar16);
  }
  bVar11 = (int)(uintptr_t)(uVar5 << 2) < 0;
  bVar12 = (uVar5 & 0x1fff) == 0;
  uStack_46 = 0x2451;
  uStack_42 = uVar16;
  tbc_call((const void *)tbc_fn_c0e2b);
  if (bVar11 || bVar12) {
LAB_c000_2405:
    TBC_HI16(uStack_42) = 0;
    TBC_LO16(uStack_42) = 1;
    uStack_46 = uStack_20;
    tbc_call((const void *)tbc_fn_c0e1c);
    uStack_46 = 0x24d7;
    uStack_42 = tbc_call((const void *)tbc_fn_c0dea);
    iVar9 = (int)(uintptr_t)((uint32_t)(uintptr_t)uStack_42 >> 0x10);
    if (uStack_42 < 0) {
      cVar15 = '\0';
      cVar14 = 0 < (int)(uintptr_t)uStack_12;
      uStack_46 = 0x2534;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (cVar15 != cVar14) {
        uStack_a = uStack_a - 1;
        TBC_HI16(uStack_42) = 0;
        TBC_LO16(uStack_42) = 0;
        uStack_46 = uStack_a;
        uStack_20 = tbc_call((const void *)tbc_fn_c2867, param_1);
        bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
        uStack_46 = 0x255a;
        tbc_call((const void *)tbc_fn_c0e2b);
        if (bVar12) goto LAB_c000_2192;
      }
    }
    else {
      cVar15 = SBORROW2(iVar9,iVar9);
      cVar14 = '\0';
      bVar12 = true;
      uStack_46 = 0x24f3;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (!bVar12 && cVar15 == cVar14) {
        uStack_a = uStack_a + 1;
        TBC_HI16(uStack_42) = 0;
        TBC_LO16(uStack_42) = 0;
        uStack_46 = uStack_a;
        uStack_20 = tbc_call((const void *)tbc_fn_c2867, param_1);
        bVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
        uStack_46 = 0x2519;
        tbc_call((const void *)tbc_fn_c0e2b);
        if (bVar12) goto LAB_c000_2192;
      }
    }
    uStack_c = *(uint16_t *)(uintptr_t)(0xcd44);
    cVar15 = SCARRY2(iVar8,4);
    iVar8 = iVar8 + 4;
    cVar14 = iVar8 < 0;
    uVar13 = iVar8 == 0;
    iVar9 = 0;
    do {
      TBC_HI16(uStack_42) = iVar8 >> 0xf;
      uStack_46 = uStack_20;
      TBC_LO16(uStack_42) = iVar8;
      tbc_call((const void *)tbc_fn_c0e1c);
      uStack_46 = 0x258e;
      uVar16 = tbc_call((const void *)tbc_fn_c0dea);
      TBC_HI16(uStack_42) = 0;
      TBC_LO16(uStack_42) = 0x500;
      uStack_46 = 0x25a4;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (cVar15 == cVar14) {
        TBC_HI16(uStack_42) = 0xffff;
        TBC_LO16(uStack_42) = 0xfb00;
        uStack_46 = 0x25b6;
        tbc_call((const void *)tbc_fn_c0cf1);
        if ((bool)uVar13 || cVar15 != cVar14) goto LAB_c000_26ed;
      }
      iVar6 = iVar9 + 1;
      cVar15 = SBORROW2(iVar6,0xc);
      cVar14 = iVar9 + -0xb < 0;
      uVar13 = iVar6 == 0xc;
      if ((bool)uVar13) {
        TBC_HI16(uStack_42) = 0;
        TBC_LO16(uStack_42) = 0xa00;
        uStack_46 = 0x25ce;
        tbc_call((const void *)tbc_fn_c0cf1);
        if (cVar15 == cVar14) {
          TBC_HI16(uStack_42) = 0xffff;
          TBC_LO16(uStack_42) = 0xf600;
          uStack_46 = 0x25e0;
          tbc_call((const void *)tbc_fn_c0cf1);
          if ((bool)uVar13 || cVar15 != cVar14) goto LAB_c000_26ed;
        }
        TBC_HI16(uStack_42) = 0;
        TBC_LO16(uStack_42) = 0x6400;
        uStack_46 = 0x25f2;
        tbc_call((const void *)tbc_fn_c0cf1);
        if (cVar15 == cVar14) {
          TBC_HI16(uStack_42) = 0xffff;
          TBC_LO16(uStack_42) = 0x9c00;
          uStack_46 = 0x2604;
          tbc_call((const void *)tbc_fn_c0cf1);
          if ((bool)uVar13 || cVar15 != cVar14) {
            if ((uStack_c == 0x100) || (uStack_c == 0xfff)) {
              TBC_HI16(uStack_42) = 0xe;
              TBC_LO16(uStack_42) = 0xc0cb;
              tbc_call((const void *)tbc_fn_c2ac0);
            }
            else {
              TBC_HI16(uStack_42) = 0xc;
              TBC_LO16(uStack_42) = 0xc0cb;
              tbc_call((const void *)tbc_fn_c2ac0);
            }
LAB_c000_26ed:
            *(uint16_t *)(uintptr_t)(0xc030) = uStack_c;
            *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6ce) * 2 + -0x3d98) = *(uint16_t *)(uintptr_t)(0xc030);
            *(int *)(uintptr_t)(0xc6ce) = *(int *)(uintptr_t)(0xc6ce) + 1;
            if (*(int *)(uintptr_t)(0xc6ce) == 0x10) {
              *(uint16_t *)(uintptr_t)(0xc6ce) = 0;
            }
            *(uint16_t *)(uintptr_t)(0xc032) = uStack_a;
            *(uint16_t *)(uintptr_t)(0x118) = uVar3;
            *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6cc) * 2 + -0x3db8) = *(uint16_t *)(uintptr_t)(0xc032);
            *(int *)(uintptr_t)(0xc6cc) = *(int *)(uintptr_t)(0xc6cc) + 1;
            if (*(int *)(uintptr_t)(0xc6cc) == 0x10) {
              *(uint16_t *)(uintptr_t)(0xc6cc) = 0;
            }
            return 1;
          }
        }
        if ((uStack_c == 0x100) || (uStack_c == 0xfff)) {
          TBC_HI16(uStack_42) = 0x73;
          TBC_LO16(uStack_42) = 0xc0cb;
          tbc_call((const void *)tbc_fn_c2ac0);
        }
        else {
          TBC_HI16(uStack_42) = 0x71;
          TBC_LO16(uStack_42) = 0xc0cb;
          tbc_call((const void *)tbc_fn_c2ac0);
        }
        break;
      }
      TBC_HI16(uStack_42) = *(uint16_t *)(uintptr_t)((uStack_c >> 8) * 2 + -0x32e6);
      uStack_46 = 0xc0cb;
      TBC_LO16(uStack_42) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar16 >> 0x10);
      iStack_34 = tbc_call((const void *)tbc_fn_c73b9);
      if (4 < iVar6) {
        iStack_34 = iStack_34 >> 1;
      }
      if ((iStack_34 < -0x100) || (0x100 < iStack_34)) {
        TBC_HI16(uStack_42) = iStack_34;
        TBC_LO16(uStack_42) = uStack_c;
        uStack_46 = (uint16_t)(uintptr_t)uVar16;
        iStack_34 = tbc_call((const void *)tbc_fn_c2747);
        if (4 < iVar6) {
          iStack_34 = iStack_34 >> 1;
        }
      }
      uStack_c = uStack_c + iStack_34;
      if ((int)(uintptr_t)uStack_c < 0x1000) {
        if ((int)(uintptr_t)uStack_c < 0x100) {
          uStack_c = 0x100;
        }
      }
      else {
        uStack_c = 0xfff;
      }
      TBC_HI16(uStack_42) = 0;
      TBC_LO16(uStack_42) = 0;
      uStack_46 = uStack_a;
      uStack_20 = tbc_call((const void *)tbc_fn_c2867, param_1);
      cVar15 = SCARRY2((int)(uintptr_t)&uStack_46,4);
      cVar14 = (int)(uintptr_t)&uStack_42 < 0;
      uVar13 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
      uStack_46 = 0x26e5;
      tbc_call((const void *)tbc_fn_c0e2b);
      iVar9 = iVar6;
    } while (!(bool)uVar13);
  }
  else {
    TBC_HI16(uStack_42) = 0x6f;
    TBC_LO16(uStack_42) = 0xc0cb;
    tbc_call((const void *)tbc_fn_c2ac0);
  }
LAB_c000_2192:
  *(uint16_t *)(uintptr_t)(0xc032) = uVar1;
  *(uint16_t *)(uintptr_t)(0xc030) = uVar2;
  *(uint16_t *)(uintptr_t)(0x118) = uVar3;
  return 0;
}

/** @brief tbc_fn_c2747 @ c000:2747 (phys 0xC2747, 0xC2747..0xC2866, 288 B) */
int tbc_fn_c2747(uint16_t param_1,uint16_t param_2,int param_3,int param_4)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    char cVar4 = 0;
    bool bVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    long lVar8 = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)iVar1;
    (void)uVar2;
    (void)iVar3;
    (void)unaff_DS;
    (void)cVar4;
    (void)bVar5;
    (void)cVar6;
    (void)uVar7;
    (void)lVar8;
    (void)uStack_c;
    (void)iStack_a;
  iVar3 = param_3 >> 8;
  if (param_4 < 1) {
    param_3 = iVar3 * 0x100 - param_3;
    lVar8 = (long)*(int *)(uintptr_t)(iVar3 * 2 + -0x32e6) * (long)(uintptr_t)param_3;
    iVar1 = (int)(uintptr_t)lVar8;
    cVar4 = iVar1 != lVar8;
    lVar8 = (long)(uintptr_t)iVar1;
    iVar1 = iVar3 * 2;
    while( true ) {
      cVar6 = iVar1 < 0;
      bVar5 = iVar1 == 0;
      tbc_call((const void *)tbc_fn_c0cf1, lVar8);
      if ((bVar5 || cVar4 != cVar6) || (iVar3 < 2)) break;
      iVar3 = iVar3 + -1;
      iVar1 = *(int *)(uintptr_t)(iVar3 * 2 + -0x32e6) * 0x100;
      lVar8 = tbc_call((const void *)tbc_fn_c0e1c, iVar1,iVar1 >> 0xf);
      cVar4 = SCARRY2(param_3,-0x100);
      param_3 = param_3 + -0x100;
      iVar1 = param_3;
    }
    uVar7 = tbc_call((const void *)tbc_fn_c0e1c, lVar8);
    iVar3 = tbc_call((const void *)tbc_fn_c73b9, uVar7);
    param_3 = param_3 + iVar3;
  }
  else {
    param_3 = (iVar3 + 1) * 0x100 - param_3;
    lVar8 = (long)*(int *)(uintptr_t)(iVar3 * 2 + -0x32e6) * (long)(uintptr_t)param_3;
    uStack_c = (uint16_t)(uintptr_t)lVar8;
    cVar4 = (int)(uintptr_t)uStack_c != lVar8;
    iStack_a = (int)(uintptr_t)uStack_c >> 0xf;
    iVar1 = iVar3 * 2;
    while( true ) {
      cVar6 = iVar1 < 0;
      tbc_call((const void *)tbc_fn_c0cf1, uStack_c,iStack_a);
      if ((cVar4 == cVar6) || (0xe < iVar3)) break;
      iVar3 = iVar3 + 1;
      uVar2 = *(int *)(uintptr_t)(iVar3 * 2 + -0x32e6) * 0x100;
      bVar5 = CARRY2(uStack_c,uVar2);
      uStack_c = uStack_c + uVar2;
      iStack_a = iStack_a + ((int)(uintptr_t)uVar2 >> 0xf) + (uint16_t)(uintptr_t)bVar5;
      cVar4 = SCARRY2(param_3,0x100);
      param_3 = param_3 + 0x100;
      iVar1 = param_3;
    }
    uVar7 = tbc_call((const void *)tbc_fn_c0e1c, uStack_c,iStack_a);
    iVar3 = tbc_call((const void *)tbc_fn_c73b9, uVar7);
    param_3 = param_3 + iVar3;
  }
  return param_3;
}

/** @brief tbc_fn_c2867 @ c000:2867 (phys 0xC2867, 0xC2867..0xC28BC, 86 B) */
uint32_t tbc_fn_c2867(uint16_t param_1,uint16_t param_2,uint16_t param_3)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar2 = 0;
    uint32_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)unaff_DS;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
  *(uint16_t *)(uintptr_t)(0xc032) = param_2;
  *(uint16_t *)(uintptr_t)(0xc030) = param_3;
  iVar1 = 0;
  while( true ) {
    uVar2 = iVar1 == 3;
    if (2 < iVar1) {
      tbc_call((const void *)tbc_fn_c2ac0, 0x65);
      return 0;
    }
    uVar5 = 0;
    uVar4 = 0;
    uVar3 = tbc_call((const void *)tbc_fn_c3289, param_1);
    tbc_call((const void *)tbc_fn_c0cf1, uVar4,uVar5);
    if (!(bool)uVar2) break;
    *(int *)(uintptr_t)(0xc148) = *(int *)(uintptr_t)(0xc148) + 1;
    iVar1 = iVar1 + 1;
  }
  return uVar3;
}

/** @brief tbc_fn_c28bd @ c000:28bd (phys 0xC28BD, 0xC28BD..0xC29A4, 232 B) */
uint16_t tbc_fn_c28bd(uint16_t param_1,int param_2)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    bool bVar3 = 0;
    uint32_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)iVar2;
    (void)unaff_DS;
    (void)bVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)stack0x0000;
  iVar2 = 0x199;
  if (0xcff < *(int *)(uintptr_t)(0xc038)) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
    iVar2 = -0x199;
    param_2 = -param_2;
  }
  *(int *)(uintptr_t)(0xc036) = iVar2 + *(int *)(uintptr_t)(0xc038);
  uVar6 = 0;
  uVar5 = 0;
  tbc_call((const void *)tbc_fn_c29a5, param_1);
  bVar3 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x18);
  tbc_call((const void *)tbc_fn_c0cf1, uVar5,uVar6);
  if (bVar3) {
    uVar5 = 0;
  }
  else {
    uVar6 = 0;
    uVar5 = 0;
    uVar4 = tbc_call((const void *)tbc_fn_c29a5, param_1);
    bVar3 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x18);
    tbc_call((const void *)tbc_fn_c0cf1, uVar5,uVar6);
    if (bVar3) {
      uVar5 = 0;
    }
    else {
      iVar1 = tbc_call((const void *)tbc_fn_c0e1c, uVar4);
      if (iVar1 < param_2 >> 2) {
        tbc_call((const void *)tbc_fn_c2ac0, 0x88);
        uVar5 = 0;
      }
      else {
        uVar4 = tbc_call((const void *)tbc_fn_c0daa, iVar2,iVar2 >> 0xf);
        iVar2 = tbc_call((const void *)tbc_fn_c73b9, uVar4);
        *(int *)(uintptr_t)(0xc036) = *(int *)(uintptr_t)(0xc036) + iVar2;
        if ((*(int *)(uintptr_t)(0xc036) < 0) || (0xfff < *(int *)(uintptr_t)(0xc036))) {
          tbc_call((const void *)tbc_fn_c2ac0, 0x89);
          uVar5 = 0;
        }
        else {
          uVar5 = 1;
        }
      }
    }
  }
  return uVar5;
}

/** @brief tbc_fn_c29a5 @ c000:29a5 (phys 0xC29A5, 0xC29A5..0xC2A0C, 104 B) */
uint16_t tbc_fn_c29a5(int param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    bool bVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
    (void)bVar2;
    (void)uVar3;
    (void)uVar4;
    (void)stack0x0000;
  iVar1 = 0;
  while( true ) {
    if (2 < iVar1) {
      tbc_call((const void *)tbc_fn_c2ac0, 0x83);
      return 0;
    }
    uVar4 = 0;
    uVar3 = 0;
    tbc_call((const void *)tbc_timebase_program_and_gate, param_1);
    bVar2 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x12);
    tbc_call((const void *)tbc_fn_c0cf1, uVar3,uVar4);
    if (!bVar2) break;
    *(int *)(uintptr_t)(0xc14a) = *(int *)(uintptr_t)(0xc14a) + 1;
    iVar1 = iVar1 + 1;
  }
  uVar3 = tbc_call((const void *)tbc_fn_c0dea, 0xd - param_1,0xd - param_1 >> 0xf);
  return uVar3;
}

/** @brief tbc_fn_c2a0d @ c000:2a0d (phys 0xC2A0D, 0xC2A0D..0xC2ABF, 179 B) */
void tbc_fn_c2a0d(uint16_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t extraout_DX = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar2 = 0;
    char in_SF = 0;
    char cVar3 = 0;
    char in_OF = 0;
    char cVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    int iStack_1e = 0;
    (void)param_1;
    (void)uVar1;
    (void)extraout_DX;
    (void)unaff_DS;
    (void)uVar2;
    (void)in_SF;
    (void)cVar3;
    (void)in_OF;
    (void)cVar4;
    (void)uVar5;
    (void)uVar6;
    (void)iStack_1e;
  uVar6 = 7;
  uVar5 = 0xa120;
  tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xccec),*(uint16_t *)(uintptr_t)(0xccee));
  tbc_call((const void *)tbc_fn_c0cf1, uVar5,uVar6);
  if (in_OF == in_SF) {
    iStack_1e = 0;
    while( true ) {
      cVar4 = SBORROW2(iStack_1e,0x20);
      cVar3 = iStack_1e + -0x20 < 0;
      uVar2 = iStack_1e == 0x20;
      if (0x1f < iStack_1e) break;
      if (*(uint8_t *)(uintptr_t)(iStack_1e + -0x3306) == param_1) {
        return;
      }
      iStack_1e = iStack_1e + 1;
    }
    do {
      uVar6 = 7;
      uVar5 = 0xa120;
      tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xccec),*(uint16_t *)(uintptr_t)(0xccee));
      tbc_call((const void *)tbc_fn_c0cf1, uVar5,uVar6);
    } while (!(bool)uVar2 && cVar4 == cVar3);
  }
  else {
    uVar1 = *(uint16_t *)(uintptr_t)(0xc026);
    cVar4 = SBORROW2(param_1,uVar1);
    cVar3 = (int)(uintptr_t)(param_1 - uVar1) < 0;
    uVar2 = param_1 == uVar1;
    if ((bool)uVar2) {
      uVar6 = 0x98;
      uVar5 = 0x9680;
      tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xccec),*(uint16_t *)(uintptr_t)(0xccee));
      tbc_call((const void *)tbc_fn_c0cf1, uVar5,uVar6);
      if (!(bool)uVar2 && cVar4 == cVar3) {
        return;
      }
    }
  }
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  uVar5 = extraout_DX;
  uVar6 = tbc_call((const void *)tbc_fn_cabb0);
  *(uint16_t *)(uintptr_t)(0xccec) = uVar6;
  *(uint16_t *)(uintptr_t)(0xccee) = uVar5;
  return;
}

/** @brief tbc_fn_c2ac0 @ c000:2ac0 (phys 0xC2AC0, 0xC2AC0..0xC2B82, 195 B) */
void tbc_fn_c2ac0(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t in_DX = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar2 = 0;
    uint8_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    (void)param_1;
    (void)uVar1;
    (void)in_DX;
    (void)unaff_DS;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
  if (param_1 < 0x65) {
    if (*(int *)(uintptr_t)(0xccea) == 0) goto LAB_c000_2b56;
  }
  else if (((param_1 != 0x87) && (param_1 != 0x8a)) &&
          (*(uint16_t *)(uintptr_t)(0xc028) = 1, *(int *)(uintptr_t)(0xc02a) == 0)) {
    param_1 = param_1 + 100;
  }
  if (*(int *)(uintptr_t)(0xccf4) == 0) {
    if (*(int *)(uintptr_t)(0xccea) == 0) {
      uVar2 = 0;
      uVar3 = *(int *)(uintptr_t)(0xc02a) == 0;
      if ((bool)uVar3) {
        tbc_call((const void *)tbc_fn_c2a0d, param_1);
      }
      else {
        uVar7 = 0;
        uVar6 = 0x1e;
        uVar5 = *(uint16_t *)(uintptr_t)(0xccf2);
        uVar4 = *(uint16_t *)(uintptr_t)(0xccf0);
        uVar1 = tbc_call((const void *)tbc_FUN_c000_1979, uVar4,uVar5,0x1e,0);
        tbc_call((const void *)tbc_fn_c0e1c, uVar4,uVar5);
        tbc_call((const void *)tbc_fn_c0e2b, uVar6,uVar7);
        if (!(bool)uVar2 && !(bool)uVar3) {
          tbc_call((const void *)tbc_fn_c2a0d, param_1);
        }
        *(uint16_t *)(uintptr_t)(0xccf0) = uVar1;
        *(uint16_t *)(uintptr_t)(0xccf2) = in_DX;
      }
    }
    else {
      tbc_call((const void *)tbc_fn_c2a0d, param_1);
    }
  }
LAB_c000_2b56:
  *(int *)(uintptr_t)(0xccf8) = *(int *)(uintptr_t)(0xccf8) + 1;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xccf6) + -0x3306) = (char)param_1;
  *(int *)(uintptr_t)(0xccf6) = *(int *)(uintptr_t)(0xccf6) + 1;
  if (*(int *)(uintptr_t)(0xccf6) == 0x20) {
    *(uint16_t *)(uintptr_t)(0xccf6) = 0;
  }
  *(int *)(uintptr_t)(0xc026) = param_1;
  return;
}

/** @brief tbc_ipc_op_22_c2a0_c2b83 @ c000:2b83 (phys 0xC2B83, 0xC2B83..0xC2C9E, 284 B) */
uint16_t tbc_ipc_op_22_c2a0_c2b83(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_ca6e9);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  if (iVar1 == 0) {
    iVar1 = *(int *)(uintptr_t)(0x10e);
    *(uint16_t *)(uintptr_t)(0x122) = 0xc;
    *(uint16_t *)(uintptr_t)(0x124) = 0x86a0;
    *(uint16_t *)(uintptr_t)(0x126) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xda) = 0;
    *(uint16_t *)(uintptr_t)(0xcce8) = 0;
    *(uint16_t *)(uintptr_t)(0x128) = 0;
    tbc_call((const void *)tbc_fn_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 1;
    if (iVar1 == 0) {
      tbc_call((const void *)tbc_fn_c2c9f, 0x104);
    }
    else {
      tbc_call((const void *)tbc_fn_c2c9f, 0x10);
    }
  }
  else if (iVar1 == 1) {
    *(uint16_t *)(uintptr_t)(0x122) = 10;
    *(uint16_t *)(uintptr_t)(0x124) = 0xa120;
    *(uint16_t *)(uintptr_t)(0x126) = 7;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xda) = 1;
    *(uint16_t *)(uintptr_t)(0xcce8) = 1;
    *(uint16_t *)(uintptr_t)(0x128) = 0;
    tbc_call((const void *)tbc_fn_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 1;
  }
  else if (iVar1 == 2) {
    *(uint16_t *)(uintptr_t)(0x128) = 2;
    tbc_call((const void *)tbc_fn_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 0;
  }
  else if (iVar1 == 3) {
    *(uint16_t *)(uintptr_t)(0x128) = 1;
    tbc_call((const void *)tbc_fn_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 1;
    if (*(int *)(uintptr_t)(0xcce8) == 0) {
      tbc_call((const void *)tbc_fn_c2c9f, 0x104);
    }
    else {
      tbc_call((const void *)tbc_fn_c2c9f, 0x20);
    }
    *(uint16_t *)(uintptr_t)(0x10e) = 0;
    *(uint16_t *)(uintptr_t)(0x128) = 2;
    tbc_call((const void *)tbc_fn_ca708, 1);
  }
  return 9;
}

/** @brief tbc_fn_c2c9f @ c000:2c9f (phys 0xC2C9F, 0xC2C9F..0xC2D33, 149 B) */
void tbc_fn_c2c9f(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)uStack_a;
  uVar1 = *(uint16_t *)(uintptr_t)(0x5d4);
  uVar2 = *(uint16_t *)(uintptr_t)(0xccf4);
  uVar3 = *(uint16_t *)(uintptr_t)(0x124);
  uVar4 = *(uint16_t *)(uintptr_t)(0x126);
  *(uint16_t *)(uintptr_t)(0x124) = 0;
  *(uint16_t *)(uintptr_t)(0x126) = 0;
  *(uint16_t *)(uintptr_t)(0xc6d0) = 0;
  *(uint16_t *)(uintptr_t)(0xc14c) = 0;
  *(uint16_t *)(uintptr_t)(0xc1c2) = 0;
  *(uint16_t *)(uintptr_t)(0xc1c0) = 0;
  *(uint16_t *)(uintptr_t)(0x5d4) = 0;
  *(uint16_t *)(uintptr_t)(0xccf4) = 1;
  *(uint16_t *)(uintptr_t)(0xcce6) = 1;
  for (uStack_a = 1; uStack_a <= param_1; uStack_a = uStack_a + 1) {
    tbc_call((const void *)tbc_fn_ca6b2);
  }
  *(uint16_t *)(uintptr_t)(0xcce6) = 0;
  tbc_call((const void *)tbc_fn_ca6b2);
  *(uint16_t *)(uintptr_t)(0xccf4) = uVar2;
  *(uint16_t *)(uintptr_t)(0x5d4) = uVar1;
  *(uint16_t *)(uintptr_t)(0x124) = uVar3;
  *(uint16_t *)(uintptr_t)(0x126) = uVar4;
  return;
}

/** @brief tbc_fn_c2d34 @ c000:2d34 (phys 0xC2D34, 0xC2D34..0xC2E84, 337 B) */
void tbc_fn_c2d34(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int extraout_DX = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar4 = 0;
    uint16_t uVar5 = 0;
    (void)iVar1;
    (void)uVar2;
    (void)extraout_DX;
    (void)iVar3;
    (void)unaff_DS;
    (void)uVar4;
    (void)uVar5;
  if (((*(uint16_t *)(uintptr_t)(0xc8d4) < 0x10f3) && (0x109b < *(uint16_t *)(uintptr_t)(0xc8d4))) &&
     (*(uint16_t *)(uintptr_t)(0xc8d4) < *(uint16_t *)(uintptr_t)(0xcad6))) {
    iVar3 = 1;
    while (*(uint16_t *)(uintptr_t)(0xc8d4) < *(uint16_t *)(uintptr_t)(iVar3 * 2 + -0x352a)) {
      iVar3 = iVar3 + 1;
    }
    uVar2 = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)((iVar3 + -1) * 2 + -0x352a) - *(int *)(uintptr_t)(iVar3 * 2 + -0x352a)) >> 1;
    uVar5 = 0;
    tbc_call((const void *)tbc_fn_c0daa, *(int *)(uintptr_t)(0xc03e) - *(int *)(uintptr_t)(0xc03c),0);
    uVar4 = tbc_call((const void *)tbc_fn_c0cd3, uVar2,uVar5);
    uVar4 = tbc_call((const void *)tbc_fn_c739f, uVar4);
    tbc_call((const void *)tbc_fn_c0e1c, uVar4);
    iVar3 = 0xfff;
    uVar4 = tbc_call((const void *)tbc_fn_c0dea, 8,0);
    for (iVar1 = 0xff; -1 < iVar1; iVar1 = iVar1 + -1) {
      tbc_call((const void *)tbc_fn_c0e1c, uVar4);
      *(int *)(uintptr_t)(iVar1 * 2 + -0x3d78) = extraout_DX;
      *(uint16_t *)(uintptr_t)(iVar1 * 2 + -0x3b78) = (uint16_t)(uintptr_t)((iVar3 - extraout_DX) * 0x20) / 5;
      iVar3 = extraout_DX;
    }
  }
  else {
    iVar1 = 0;
    for (iVar3 = 0; iVar3 < 0x100; iVar3 = iVar3 + 1) {
      *(int *)(uintptr_t)(iVar3 * 2 + -0x3d78) = iVar1;
      *(uint16_t *)(uintptr_t)(iVar3 * 2 + -0x3b78) = 0x66;
      iVar1 = iVar1 + 0x10;
    }
  }
  tbc_call((const void *)tbc_fn_c4163);
  return;
}

/** @brief tbc_fn_c2e85 @ c000:2e85 (phys 0xC2E85, 0xC2E85..0xC2F90, 267 B) */
void tbc_fn_c2e85(uint32_t param_1,uint32_t param_2,uint32_t param_3)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_e = 0;
    uint8_t uStack_c = 0;
    uint8_t uStack_b = 0;
    uint8_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_b;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4004;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 2) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 4) = 2;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *puVar1 = *puVar1 & 0xfffd;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x192);
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 & 0xfcff;
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 | 0x100;
  for (iVar2 = 2; -1 < iVar2; iVar2 = iVar2 + -1) {
    uVar3 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + iVar2 * 2);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = uVar3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = uVar3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xc006;
  }
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *puVar1 = *puVar1 & 0xfcff;
  for (iVar2 = 2; -1 < iVar2; iVar2 = iVar2 + -1) {
    uVar3 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + iVar2 * 2);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = uVar3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = uVar3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xc006;
  }
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x192);
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 & 0xfcff;
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 | 0x200;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  iVar2 = (int)(uintptr_t)param_3;
  uStack_a = *(uint8_t *)(uintptr_t)(iVar2 + 5);
  uStack_b = *(uint8_t *)(uintptr_t)(iVar2 + 4);
  uStack_c = *(uint8_t *)(uintptr_t)(iVar2 + 3);
  for (iVar2 = 2; 0 < iVar2; iVar2 = iVar2 + -1) {
    uVar3 = (&uStack_e)[iVar2];
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = uVar3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = uVar3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xc006;
  }
  return;
}

/** @brief tbc_fn_c2f91 @ c000:2f91 (phys 0xC2F91, 0xC2F91..0xC2FFE, 110 B) */
uint16_t tbc_fn_c2f91(uint16_t param_1,int param_2)
{
    uint16_t uVar1 = 0;
    uint8_t in_ZF = 0;
    uint32_t uVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)in_ZF;
    (void)uVar2;
  tbc_call((const void *)tbc_fn_c0cf1, 0,0);
  if ((!(bool)in_ZF) && (tbc_call((const void *)tbc_fn_c0cf1, 0,0), !(bool)in_ZF)) {
    uVar2 = tbc_call((const void *)tbc_fn_c7309, param_2 + 0x20);
    tbc_call((const void *)tbc_fn_c0dea, 3,0);
    uVar2 = tbc_call((const void *)tbc_fn_c0e1c, uVar2);
    uVar1 = tbc_call((const void *)tbc_fn_c72d5, uVar2);
    return uVar1;
  }
  tbc_call((const void *)tbc_fn_c2ac0, 0x67);
  return 0;
}

/** @brief tbc_timebase_program_and_gate @ c000:2fff (phys 0xC2FFF, 0xC2FFF..0xC3287, 649 B) */
uint32_t tbc_timebase_program_and_gate(uint8_t param_1,int param_2,uint16_t param_3,uint8_t param_4,uint16_t param_5)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_20 = 0;
    uint16_t uStack_1e = 0;
    uint8_t uStack_1c = 0;
    uint16_t local_e = 0;
    int iStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_20;
    (void)uStack_1e;
    (void)uStack_1c;
    (void)local_e;
    (void)iStack_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x36) = *(uint16_t *)(uintptr_t)(0xc032);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = *(uint16_t *)(uintptr_t)(0xc030);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2c) = param_5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x20) = *(uint16_t *)(uintptr_t)(0x11c);
  *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7700) = param_4;
  *(uint16_t *)(uintptr_t)(0xc13e) = *(uint16_t *)(uintptr_t)(0xb6b0) & *(uint16_t *)(uintptr_t)(0xb474) | *(int *)(uintptr_t)(0xc02e) + 0x60a2U;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(uint16_t *)(uintptr_t)(0xc13e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7080) = *(uint16_t *)(uintptr_t)(0xb492) & 0xfffe | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c) = 0x5307;
  *(uint16_t *)(uintptr_t)(0xc13c) = *(uint16_t *)(uintptr_t)(0xf6) | 0x306;
  *(int *)(uintptr_t)(0xc13e) = (*(uint16_t *)(uintptr_t)(0xc13e) & 0x9ffe) + 0x6000;
  *(uint16_t *)(uintptr_t)(0xc13c) = *(uint16_t *)(uintptr_t)(0xc13c) & 0x3fff;
  *(uint16_t *)(uintptr_t)(0xc13c) = *(uint16_t *)(uintptr_t)(0xc13c) | 0x4000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4004;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4005;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) = *(uint16_t *)(uintptr_t)(0x116);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 4) = 1 << (param_1 & 0x1f);
  uStack_a = 0xffff;
  iStack_c = param_2 * -4;
  local_e = 0;
  tbc_call((const void *)tbc_FUN_c000_a8b5);
  tbc_call((const void *)tbc_fn_c2e85, &local_e,unaff_SS);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = -param_2 & 0xfcU | 0xff00;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x46) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = param_3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x40) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c) = *(uint16_t *)(uintptr_t)(0xc13c);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(uint16_t *)(uintptr_t)(0xc13e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14) = 0;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x192) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14);
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x192) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28);
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 2) = 0xffff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0xe006;
  iStack_20 = 0;
  while ((iStack_20 < 3 && (*(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) == 0))) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14) = 0;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x192) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14);
    iStack_20 = iStack_20 + 1;
  }
  tbc_call((const void *)tbc_FUN_c000_a8b7);
  tbc_call((const void *)tbc_FUN_c000_1980, *(uint8_t *)(uintptr_t)(0xa81f));
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) == 0x2026) {
    uStack_1c = (uint8_t)*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162);
    uStack_1e = CONCAT11(uStack_1c,(char)*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x26));
    uVar1 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) >> 8;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = *(uint16_t *)(uintptr_t)(0xc288);
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = *(uint16_t *)(uintptr_t)(0xc288);
    uStack_1e = 0;
    uVar1 = 0;
  }
  return CONCAT22(uVar1,uStack_1e);
}

/** @brief tbc_fn_c3289 @ c000:3289 (phys 0xC3289, 0xC3289..0xC33FB, 371 B) */
uint32_t tbc_fn_c3289(uint8_t param_1)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_c = 0;
    uint8_t uStack_a = 0;
    (void)param_1;
    (void)puVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)uStack_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x20) = 0xff;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x36) = *(uint16_t *)(uintptr_t)(0xc032);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = *(uint16_t *)(uintptr_t)(0xc030);
  if (*(int *)(uintptr_t)(0xc02e) == 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x26) = *(uint16_t *)(uintptr_t)(0xc034);
  }
  *(uint16_t *)(uintptr_t)(0xc13e) = *(uint16_t *)(uintptr_t)(0xb6b0) & *(uint16_t *)(uintptr_t)(0xb474);
  *(uint16_t *)(uintptr_t)(0xc13e) = *(uint16_t *)(uintptr_t)(0xc13e) | *(int *)(uintptr_t)(0xc02e) + 0x6020U;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(uint16_t *)(uintptr_t)(0xc13e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7080) = *(uint16_t *)(uintptr_t)(0xb492) & 0xfffe | 1;
  *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7700) = 4;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x192);
  puVar1 = (uint16_t *)(uintptr_t)(iVar3 + 0x1c);
  *puVar1 = *puVar1 & 0xfffc;
  puVar1 = (uint16_t *)(uintptr_t)(iVar3 + 0x1c);
  *puVar1 = *puVar1 | 3;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *puVar1 = *puVar1 | 0x1000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4004;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 2) = *(uint16_t *)(uintptr_t)(0x118);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 4) = 1 << (param_1 & 0x1f);
  tbc_call((const void *)tbc_FUN_c000_a8b5);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4005;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x192) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) = 0xffff;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xe006;
  tbc_call((const void *)tbc_FUN_c000_a8b7);
  tbc_call((const void *)tbc_FUN_c000_1980, *(uint8_t *)(uintptr_t)(0xa81f));
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) == 0x2026) {
    uStack_a = (uint8_t)*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e);
    uStack_c = CONCAT11(uStack_a,(char)*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24));
    uVar2 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) >> 8;
  }
  else {
    uStack_c = 0;
    uVar2 = 0;
  }
  return CONCAT22(uVar2,uStack_c);
}

/** @brief tbc_fn_c33fd @ c000:33fd (phys 0xC33FD, 0xC33FD..0xC35B2, 438 B) */
void tbc_fn_c33fd(void)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    int iVar6 = 0;
    uint16_t unaff_DS = 0;
    bool bVar7 = 0;
    uint16_t uStack_18 = 0;
    int iStack_16 = 0;
    int iStack_a = 0;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)iVar5;
    (void)iVar6;
    (void)unaff_DS;
    (void)bVar7;
    (void)uStack_18;
    (void)iStack_16;
    (void)iStack_a;
  *(uint16_t *)(uintptr_t)(0xc02c) = 0;
  iVar3 = *(int *)(uintptr_t)(0xc1be);
  uStack_18 = 0;
  iStack_16 = 0;
  for (iVar5 = 0; iVar5 <= *(int *)(uintptr_t)(0xc1be); iVar5 = iVar5 + 1) {
    uVar1 = *(uint16_t *)(uintptr_t)(iVar5 * 2 + -0x372a);
    bVar7 = CARRY2(uStack_18,uVar1);
    uStack_18 = uStack_18 + uVar1;
    iStack_16 = iStack_16 + ((int)(uintptr_t)uVar1 >> 0xf) + (uint16_t)(uintptr_t)bVar7;
  }
  uVar2 = tbc_call((const void *)tbc_fn_c739f, uStack_18,iStack_16);
  *(uint16_t *)(uintptr_t)(0xcad6) = uVar2;
  *(uint16_t *)(uintptr_t)(0xcbe6) = 0;
  iVar5 = iVar3 + 1;
  for (iStack_a = 1; iStack_a <= *(int *)(uintptr_t)(0xc1bc); iStack_a = iStack_a + 1) {
    uStack_18 = 0;
    iStack_16 = 0;
    for (iVar6 = 0; iVar6 <= *(int *)(uintptr_t)(0xc1be); iVar6 = iVar6 + 1) {
      uVar1 = *(uint16_t *)(uintptr_t)(iVar5 * 2 + -0x372a);
      bVar7 = CARRY2(uStack_18,uVar1);
      uStack_18 = uStack_18 + uVar1;
      iStack_16 = iStack_16 + ((int)(uintptr_t)uVar1 >> 0xf) + (uint16_t)(uintptr_t)bVar7;
      iVar5 = iVar5 + 1;
    }
    uVar2 = tbc_call((const void *)tbc_fn_c739f, uStack_18,iStack_16);
    iVar4 = iStack_a * 2;
    *(uint16_t *)(uintptr_t)(iVar4 + -0x352a) = uVar2;
    iVar6 = *(int *)(uintptr_t)(iVar4 + -0x352a) - *(int *)(uintptr_t)((iStack_a + -1) * 2 + -0x352a);
    *(int *)(uintptr_t)(iVar4 + -0x341a) = iVar6;
    if (0 < iVar6) {
      *(int *)(uintptr_t)(0xcbe4) = iStack_a;
      tbc_call((const void *)tbc_fn_c2ac0, 0x79);
      *(uint16_t *)(uintptr_t)(0xc02c) = 1;
    }
  }
  if (*(int *)(uintptr_t)((*(int *)(uintptr_t)(0x11a) + -1) * 2 + -0x352a) < 0) {
    *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0x11a) + -1) * 2 + -0x352a) = 0;
  }
  iVar3 = (iVar3 + 1) * (*(int *)(uintptr_t)(0xc1bc) + 1);
  uStack_18 = 0;
  iStack_16 = 0;
  while (iVar3 = iVar3 + -1, -1 < iVar3) {
    uVar1 = *(uint16_t *)(uintptr_t)(iVar3 * 2 + -0x392c);
    bVar7 = CARRY2(uStack_18,uVar1);
    uStack_18 = uStack_18 + uVar1;
    iStack_16 = iStack_16 + ((int)(uintptr_t)uVar1 >> 0xf) + (uint16_t)(uintptr_t)bVar7;
  }
  uVar2 = tbc_call((const void *)tbc_fn_c739f, uStack_18,iStack_16);
  *(uint16_t *)(uintptr_t)(0xc8d4) = uVar2;
  if ((0x10cc < *(int *)(uintptr_t)(0xc8d4)) || (*(int *)(uintptr_t)(0xc8d4) < 0x10c2)) {
    if ((*(int *)(uintptr_t)(0xc8d4) < 0x10d2) && (0x10bc < *(int *)(uintptr_t)(0xc8d4))) {
      tbc_call((const void *)tbc_fn_c2ac0, 0x21);
    }
    else {
      tbc_call((const void *)tbc_fn_c2ac0, 0x86);
      *(uint16_t *)(uintptr_t)(0xc02c) = 1;
    }
  }
  return;
}

/** @brief tbc_fn_c35b3 @ c000:35b3 (phys 0xC35B3, 0xC35B3..0xC365D, 171 B) */
uint16_t tbc_fn_c35b3(uint16_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    bool bVar2 = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_DS;
    (void)bVar2;
  uVar1 = *(uint16_t *)(uintptr_t)(0xb3fc) | 0x80;
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) & 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  bVar2 = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x8000) == 0;
  if (bVar2) {
    *(uint16_t *)(uintptr_t)(0xcbdc) = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xc1b4) = 1;
    *(uint16_t *)(uintptr_t)(0xc1b6) = 0;
    *(uint16_t *)(uintptr_t)(0xc1b8) = 0;
    *(uint16_t *)(uintptr_t)(0xc026) = 0;
    *(uint16_t *)(uintptr_t)(0xc028) = 0;
    *(uint16_t *)(uintptr_t)(0xc02c) = 0;
    tbc_call((const void *)tbc_fn_c36f3, param_1);
    bVar2 = *(int *)(uintptr_t)(0xc028) == 0;
    if (bVar2) {
      *(uint16_t *)(uintptr_t)(0xb3fc) = uVar1;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar1;
      return 1;
    }
  }
  tbc_call((const void *)tbc_fn_c0cf1, 0,0);
  if (bVar2) {
    tbc_call((const void *)tbc_fn_c365e);
  }
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar1;
  return 0;
}

/** @brief tbc_fn_c365e @ c000:365e (phys 0xC365E, 0xC365E..0xC36F2, 149 B) */
void tbc_fn_c365e(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    long lVar4 = 0;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)lVar4;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
  uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xde);
  *(uint16_t *)(uintptr_t)(0xc1b0) = *(uint16_t *)(uintptr_t)(iVar2 + 0xdc);
  *(uint16_t *)(uintptr_t)(0xc1b2) = uVar1;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
  uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xe2);
  *(uint16_t *)(uintptr_t)(0xc19c) = *(uint16_t *)(uintptr_t)(iVar2 + 0xe0);
  *(uint16_t *)(uintptr_t)(0xc19e) = uVar1;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
  uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xe6);
  *(uint16_t *)(uintptr_t)(0xc14e) = *(uint16_t *)(uintptr_t)(iVar2 + 0xe4);
  *(uint16_t *)(uintptr_t)(0xc150) = uVar1;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
  uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xea);
  *(uint16_t *)(uintptr_t)(0xc198) = *(uint16_t *)(uintptr_t)(iVar2 + 0xe8);
  *(uint16_t *)(uintptr_t)(0xc19a) = uVar1;
  lVar4 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc14e),*(uint16_t *)(uintptr_t)(0xc150));
  *(uint16_t *)(uintptr_t)(0xc1a0) = (int)(uintptr_t)(lVar4 + 0x4c2c0);
  *(uint16_t *)(uintptr_t)(0xc1a2) = (int)(uintptr_t)((uint32_t)(uintptr_t)(lVar4 + 0x4c2c0) >> 0x10);
  iVar2 = *(int *)(uintptr_t)(0xc6d0);
  *(uint16_t *)(uintptr_t)(iVar2 * 4 + -0x3e38) = 0x900;
  *(uint16_t *)(uintptr_t)(iVar2 * 4 + -0x3e36) = 0x3d;
  tbc_call((const void *)tbc_fn_c5391);
  return;
}

/** @brief tbc_fn_c36f3 @ c000:36f3 (phys 0xC36F3, 0xC36F3..0xC397C, 650 B) */
void tbc_fn_c36f3(uint16_t param_1)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    int iVar9 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar10 = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)puVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)iVar5;
    (void)iVar6;
    (void)uVar7;
    (void)uVar8;
    (void)iVar9;
    (void)unaff_DS;
    (void)uVar10;
    (void)uStack_c;
    (void)uStack_a;
  tbc_call((const void *)tbc_fn_c5391);
  tbc_call((const void *)tbc_fn_c4ca0);
  tbc_call((const void *)tbc_fn_c4d32, 0);
  tbc_call((const void *)tbc_fn_c522f, *(uint16_t *)(uintptr_t)(0xbcd8),*(uint16_t *)(uintptr_t)(0xbcda));
  *(uint16_t *)(uintptr_t)(0xcbd6) = *(uint16_t *)(uintptr_t)(0xbcce);
  *(int *)(uintptr_t)(0xc1bc) = *(int *)(uintptr_t)(0x11a) + -1;
  *(int *)(uintptr_t)(0xc1be) = (int)(uintptr_t)(0x100 / (uint32_t)*(uint16_t *)(uintptr_t)(0x11a)) + -1;
  *(uint16_t *)(uintptr_t)(0xc6d0) = 0x7f00;
  *(uint16_t *)(uintptr_t)(0xc196) = 0xffff;
  iVar4 = tbc_call((const void *)tbc_cal_ramp_linearity_sweep, param_1);
  if (iVar4 != 0) {
    *(uint16_t *)(uintptr_t)(0xc1c2) = 0x7f00;
    *(uint16_t *)(uintptr_t)(0xc1c0) = 0x7f00;
    *(uint16_t *)(uintptr_t)(0xc1ac) = 0;
    *(uint16_t *)(uintptr_t)(0xc1ae) = 0;
    iVar4 = *(int *)(uintptr_t)(0xc1be);
    iVar3 = *(int *)(uintptr_t)(0xc1bc);
    iVar5 = tbc_call((const void *)tbc_fn_c28bd, param_1);
    if (iVar5 != 0) {
      uVar8 = 0;
      iVar5 = tbc_call((const void *)tbc_fn_c4227, param_1);
      if (iVar5 != 0) {
        *(uint16_t *)(uintptr_t)(0xc6d2) = uVar8;
        uVar10 = tbc_call((const void *)tbc_fn_c2f91, 0xd);
        iVar5 = *(int *)(uintptr_t)(0xc6d2);
        *(uint16_t *)(uintptr_t)(iVar5 * 4 + -0x3978) = (int)(uintptr_t)uVar10;
        *(uint16_t *)(uintptr_t)(iVar5 * 4 + -0x3976) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
        uStack_c = *(uint16_t *)(uintptr_t)(0xc208);
        uStack_a = *(uint16_t *)(uintptr_t)(0xc20a);
        for (iVar5 = 1; iVar5 < (iVar4 + 1) * (iVar3 + 1); iVar5 = iVar5 + 1) {
          iVar6 = tbc_call((const void *)tbc_cal_vco_fine_converge, param_1);
          if (iVar6 == 0) {
            return;
          }
          iVar6 = tbc_call((const void *)tbc_fn_c4227, param_1);
          if (iVar6 == 0) {
            return;
          }
          if ((*(int *)(uintptr_t)(0xc1c2) != 0) && (*(int *)(uintptr_t)(0xc1c2) != *(int *)(uintptr_t)(0xc1be))) {
            uVar8 = tbc_call((const void *)tbc_fn_c0e1c, uStack_c,uStack_a);
            *(uint16_t *)(uintptr_t)(iVar5 * 2 + -0x392c) = uVar8;
            if (((*(uint16_t *)(uintptr_t)(0xc1c2) & 1) == 0) &&
               (*(int *)(uintptr_t)(0xc196) = *(int *)(uintptr_t)(0xc196) + 1, *(int *)(uintptr_t)(0xc196) < 0x10)) {
              uVar10 = tbc_call((const void *)tbc_fn_c0daa, 0x3d,0);
              iVar9 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
              uVar7 = (uint16_t)(uintptr_t)uVar10;
              iVar6 = *(int *)(uintptr_t)(0xc196);
              *(uint16_t *)(uintptr_t)(iVar6 * 4 + -0x3eae) = uVar7;
              *(int *)(uintptr_t)(iVar6 * 4 + -0x3eac) = iVar9;
              puVar1 = (uint16_t *)(uintptr_t)(0xc192);
              uVar2 = *puVar1;
              *puVar1 = *puVar1 + uVar7;
              *(int *)(uintptr_t)(0xc194) = *(int *)(uintptr_t)(0xc194) + iVar9 + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar7);
            }
          }
          uStack_c = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df8);
          uStack_a = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df6);
          if ((iVar5 < 0x20) && ((*(uint16_t *)(uintptr_t)(0xc1c2) & 1) == 0)) {
            *(int *)(uintptr_t)(0xc6d2) = *(int *)(uintptr_t)(0xc6d2) + 1;
            if (0xf < *(int *)(uintptr_t)(0xc6d2)) {
              *(uint16_t *)(uintptr_t)(0xc6d2) = 0;
            }
            uVar10 = tbc_call((const void *)tbc_fn_c2f91, 0xd);
            iVar6 = *(int *)(uintptr_t)(0xc6d2);
            *(uint16_t *)(uintptr_t)(iVar6 * 4 + -0x3978) = (int)(uintptr_t)uVar10;
            *(uint16_t *)(uintptr_t)(iVar6 * 4 + -0x3976) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
          }
        }
        tbc_call((const void *)tbc_fn_c33fd);
        tbc_call((const void *)tbc_fn_c49f7);
        if (*(int *)(uintptr_t)(0xc02c) == 0) {
          tbc_call((const void *)tbc_fn_c4163);
          tbc_call((const void *)tbc_FUN_c000_1a35, param_1);
          *(uint16_t *)(uintptr_t)(0xc196) = 0;
          uVar10 = tbc_call((const void *)tbc_fn_c0e03, 5,0);
          *(uint16_t *)(uintptr_t)(0xc198) = (int)(uintptr_t)uVar10;
          *(uint16_t *)(uintptr_t)(0xc19a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar10 >> 0x10);
          tbc_call((const void *)tbc_fn_c4c7b, 1);
          *(uint16_t *)(uintptr_t)(0xcbd6) = *(uint16_t *)(uintptr_t)(0xbcd0);
          tbc_call((const void *)tbc_fn_c4084);
          iVar4 = tbc_call((const void *)tbc_cal_ramp_linearity_sweep, param_1);
          if (iVar4 != 0) {
            *(uint16_t *)(uintptr_t)(0xc1c0) = 0x7f00;
          }
        }
      }
    }
  }
  return;
}

/** @brief tbc_timebase_bg_calibration @ c000:397d (phys 0xC397D, 0xC397D..0xC3E01, 1157 B) */
void tbc_timebase_bg_calibration(uint16_t param_1)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    int iVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar9 = 0;
    char cVar10 = 0;
    char cVar11 = 0;
    long lVar12 = 0;
    uint32_t uVar13 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    (void)param_1;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uVar6;
    (void)iVar7;
    (void)uVar8;
    (void)unaff_CS;
    (void)unaff_DS;
    (void)uVar9;
    (void)cVar10;
    (void)cVar11;
    (void)lVar12;
    (void)uVar13;
    (void)uStack_14;
    (void)uStack_12;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x8000) == 0) {
    *(uint16_t *)(uintptr_t)(0xcbdc) = 1;
    return;
  }
  uVar3 = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) & 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xc028) = 0;
  *(uint16_t *)(uintptr_t)(0xc026) = 0;
  if ((*(int *)(uintptr_t)(0xc1c0) == *(int *)(uintptr_t)(0xc1bc)) && (*(int *)(uintptr_t)(0xc1c2) == *(int *)(uintptr_t)(0xc1be))) {
    if (*(char *)(uintptr_t)(0xa81e) == '\x01') {
      tbc_call((const void *)tbc_fn_c4651, 0xc288,unaff_DS);
      unaff_CS = 0xc465;
      tbc_call((const void *)tbc_fn_c4692, 0xc488,unaff_DS);
    }
    iVar7 = *(int *)(uintptr_t)(0xc14c);
    if (iVar7 == 0) {
      tbc_call((const void *)tbc_fn_c33fd);
      *(uint16_t *)(uintptr_t)(0xc14c) = 1;
    }
    else if (iVar7 == 1) {
      tbc_call((const void *)tbc_fn_c49f7);
      *(uint16_t *)(uintptr_t)(0xc14c) = 2;
    }
    else if (iVar7 == 2) {
      if (*(int *)(uintptr_t)(0xc02c) == 0) {
        tbc_call((const void *)tbc_fn_c4163);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd2) = *(uint16_t *)(uintptr_t)(0xc032);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd4) = *(uint16_t *)(uintptr_t)(0xc030);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd6) = *(uint16_t *)(uintptr_t)(0xc034);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd8) = *(uint16_t *)(uintptr_t)(0xc036);
        uVar6 = *(uint16_t *)(uintptr_t)(0xc1b2);
        uVar8 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        iVar7 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xdc) = *(uint16_t *)(uintptr_t)(0xc1b0);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xde) = uVar6;
        uVar6 = *(uint16_t *)(uintptr_t)(0xc19e);
        uVar8 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        iVar7 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xe0) = *(uint16_t *)(uintptr_t)(0xc19c);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xe2) = uVar6;
        uVar6 = *(uint16_t *)(uintptr_t)(0xc150);
        uVar8 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        iVar7 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xe4) = *(uint16_t *)(uintptr_t)(0xc14e);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xe6) = uVar6;
        uVar6 = *(uint16_t *)(uintptr_t)(0xc19a);
        uVar8 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        iVar7 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xe8) = *(uint16_t *)(uintptr_t)(0xc198);
        *(uint16_t *)(uintptr_t)(iVar7 + 0xea) = uVar6;
      }
      *(uint16_t *)(uintptr_t)(0xc1c0) = 0x7f00;
      *(uint16_t *)(uintptr_t)(0xc14c) = 0;
    }
    else {
      tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
    }
  }
  else if ((*(int *)(uintptr_t)(0x10a) == 0) || (iVar7 = tbc_call((const void *)tbc_fn_c3f29, param_1), iVar7 == 0)) {
    iVar7 = *(int *)(uintptr_t)(0xcbd6);
    iVar4 = tbc_call((const void *)tbc_fn_c529e);
    iVar4 = iVar4 - iVar7;
    if ((3 < iVar4) || (iVar4 < -3)) {
      *(int *)(uintptr_t)(0xcbd6) = *(int *)(uintptr_t)(0xcbd6) + iVar4;
      iVar7 = tbc_call((const void *)tbc_fn_c4f34);
      if (iVar7 == 0) goto LAB_c000_3de3;
    }
    uVar6 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df8);
    uVar8 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df6);
    uVar5 = tbc_call((const void *)tbc_fn_c4227, param_1);
    *(uint16_t *)(uintptr_t)(0xc1ba) = uVar5;
    if ((*(int *)(uintptr_t)(0xc1ba) == 1) && (*(int *)(uintptr_t)(0x5d4) == 1)) {
      tbc_call((const void *)tbc_fn_c56cf);
    }
    if (*(char *)(uintptr_t)(0xa81e) == '\x01') {
      tbc_call((const void *)tbc_fn_c46d4, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e38),
                    *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e36));
    }
    if (*(int *)(uintptr_t)(0xc028) == 0) {
      if ((*(int *)(uintptr_t)(0xc1c2) != 0) && (*(int *)(uintptr_t)(0xc1c2) != *(int *)(uintptr_t)(0xc1be))) {
        iVar7 = (*(int *)(uintptr_t)(0xc1be) + 1) * *(int *)(uintptr_t)(0xc1c0) + *(int *)(uintptr_t)(0xc1c2);
        uVar6 = tbc_call((const void *)tbc_fn_c0e1c, uVar6,uVar8);
        *(uint16_t *)(uintptr_t)(iVar7 * 2 + -0x392c) = uVar6;
        if (((*(uint16_t *)(uintptr_t)(0xc1c2) & 1) == 0) && (*(int *)(uintptr_t)(0xc1ba) != 0)) {
          iVar4 = *(int *)(uintptr_t)(iVar7 * 2 + -0x392c);
          iVar7 = *(int *)(uintptr_t)((iVar7 + -1) * 2 + -0x392c);
          cVar11 = SBORROW2(iVar7,iVar4);
          cVar10 = iVar7 - iVar4 < 0;
          uVar9 = iVar7 == iVar4;
          lVar12 = tbc_call((const void *)tbc_fn_c0daa, 0x3d,0);
          uVar13 = tbc_call((const void *)tbc_fn_c0dea, 1,0);
          tbc_call((const void *)tbc_fn_c0e1c, uVar13);
          tbc_call((const void *)tbc_fn_c0cf1, 0xc80,0);
          if (cVar11 == cVar10) {
            tbc_call((const void *)tbc_fn_c0cf1, 0xf380,0xffff);
            if (!(bool)uVar9 && cVar11 == cVar10) {
              lVar12 = tbc_call((const void *)tbc_fn_c0dea, 1,0);
              lVar12 = lVar12 + -0xc80;
            }
          }
          else {
            lVar12 = tbc_call((const void *)tbc_fn_c0dea, 1,0);
            lVar12 = lVar12 + 0xc80;
          }
          uStack_12 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)lVar12 >> 0x10);
          uStack_14 = (uint16_t)(uintptr_t)lVar12;
          uVar13 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc196) * 4 + -0x3eae),
                                 *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc196) * 4 + -0x3eac));
          puVar1 = (uint16_t *)(uintptr_t)(0xc192);
          uVar2 = *puVar1;
          *puVar1 = *puVar1 + (uint16_t)(uintptr_t)uVar13;
          *(int *)(uintptr_t)(0xc194) =
               *(int *)(uintptr_t)(0xc194) + (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10) + (uint16_t)(uintptr_t)CARRY2(uVar2,(uint16_t)(uintptr_t)uVar13);
          iVar7 = *(int *)(uintptr_t)(0xc196);
          *(uint16_t *)(uintptr_t)(iVar7 * 4 + -0x3eae) = uStack_14;
          *(uint16_t *)(uintptr_t)(iVar7 * 4 + -0x3eac) = uStack_12;
          *(int *)(uintptr_t)(0xc196) = *(int *)(uintptr_t)(0xc196) + 1;
          if (0xf < *(int *)(uintptr_t)(0xc196)) {
            *(uint16_t *)(uintptr_t)(0xc196) = 0;
          }
          uVar13 = tbc_call((const void *)tbc_fn_c0e03, 5,0);
          *(uint16_t *)(uintptr_t)(0xc198) = (int)(uintptr_t)uVar13;
          *(uint16_t *)(uintptr_t)(0xc19a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
        }
      }
      uVar6 = tbc_call((const void *)tbc_cal_vco_fine_converge, param_1);
      *(uint16_t *)(uintptr_t)(0xc1ba) = uVar6;
    }
    if ((*(int *)(uintptr_t)(0xc1ba) != 0) && (*(int *)(uintptr_t)(0x110) == 1)) {
      uVar13 = tbc_call((const void *)tbc_fn_c0e03, 4,0);
      *(uint16_t *)(uintptr_t)(0xc1a8) = (int)(uintptr_t)uVar13;
      *(uint16_t *)(uintptr_t)(0xc1aa) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
      uVar2 = *(uint16_t *)(uintptr_t)(0xc1a8);
      iVar7 = *(int *)(uintptr_t)(0xc1aa);
      *(int *)(uintptr_t)(0xc14e) = uVar2 + 0x5680;
      *(int *)(uintptr_t)(0xc150) = iVar7 + -4 + (uint16_t)(uintptr_t)(0xa97f < uVar2);
      uVar13 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc14e),*(uint16_t *)(uintptr_t)(0xc150));
      iVar4 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
      uVar2 = (uint16_t)(uintptr_t)(0x3d3f < (uint16_t)(uintptr_t)uVar13);
      iVar7 = iVar4 + 4;
      cVar11 = SCARRY2(iVar4,4) != SCARRY2(iVar7,uVar2);
      iVar7 = iVar7 + uVar2;
      cVar10 = iVar7 < 0;
      uVar9 = iVar7 == 0;
      *(int *)(uintptr_t)(0xc1a0) = (uint16_t)(uintptr_t)uVar13 + 0xc2c0;
      *(int *)(uintptr_t)(0xc1a2) = iVar7;
      uVar6 = *(uint16_t *)(uintptr_t)(0xc1a2);
      uVar8 = *(uint16_t *)(uintptr_t)(0xc1a0);
      tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0xb73c),*(uint16_t *)(uintptr_t)(0xb73e));
      tbc_call((const void *)tbc_fn_c0cf1, uVar8,uVar6);
      if ((bool)uVar9 || cVar11 != cVar10) {
        uVar6 = *(uint16_t *)(uintptr_t)(0xc1a2);
        *(uint16_t *)(uintptr_t)(0xc1a4) = *(uint16_t *)(uintptr_t)(0xc1a0);
        *(uint16_t *)(uintptr_t)(0xc1a6) = uVar6;
      }
      else {
        tbc_call((const void *)tbc_fn_c2ac0, 0x87);
        uVar6 = *(uint16_t *)(uintptr_t)(0xc1a6);
        *(uint16_t *)(uintptr_t)(0xc1a0) = *(uint16_t *)(uintptr_t)(0xc1a4);
        *(uint16_t *)(uintptr_t)(0xc1a2) = uVar6;
        uVar13 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0xc19c) + 0xc2c0,
                               *(int *)(uintptr_t)(0xc19e) + 4 + (uint16_t)(uintptr_t)(0x3d3f < *(uint16_t *)(uintptr_t)(0xc19c)));
        *(uint16_t *)(uintptr_t)(0xc14e) = (int)(uintptr_t)uVar13;
        *(uint16_t *)(uintptr_t)(0xc150) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar13 >> 0x10);
      }
    }
    if (*(char *)(uintptr_t)(0xa81e) == '\x01') {
      tbc_call((const void *)tbc_fn_c48c0, *(uint16_t *)(uintptr_t)(0xc14e),*(uint16_t *)(uintptr_t)(0xc150));
    }
    *(uint16_t *)(uintptr_t)(0xc1c6) = *(uint16_t *)(uintptr_t)(0xc1c2);
    *(uint16_t *)(uintptr_t)(0xc1c4) = *(uint16_t *)(uintptr_t)(0xc6d0);
    tbc_call((const void *)tbc_fn_c3e02);
  }
LAB_c000_3de3:
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar3;
  if (*(int *)(uintptr_t)(0xcce6) == 0) {
    tbc_call((const void *)tbc_fn_c40d0);
  }
  return;
}

/** @brief tbc_fn_c3e02 @ c000:3e02 (phys 0xC3E02, 0xC3E02..0xC3F28, 295 B) */
void tbc_fn_c3e02(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    int iStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint32_t uStack_10 = 0;
    uint32_t uStack_c = 0;
    uint8_t stack0x0000 = 0;
    (void)puVar1;
    (void)uVar2;
    (void)iVar3;
    (void)unaff_DS;
    (void)uVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)iStack_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_c;
    (void)stack0x0000;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x2000) == 0) {
    *(uint16_t *)(uintptr_t)(0xcbde) = 1;
    *(uint8_t *)(uintptr_t)(0xa81e) = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xcbde) = 0;
    *(uint8_t *)(uintptr_t)(0xa81e) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)(0xc1c6) & 1) == 0) {
    uStack_12 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3e36);
    uStack_14 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3e38);
    uStack_16 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3df6);
    uStack_18 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3df8);
    iStack_1a = *(int *)(uintptr_t)(0x114) + *(int *)(uintptr_t)(0xc1c6);
    uStack_c = tbc_call((const void *)tbc_fn_c2f91, 0xd);
    cVar6 = SCARRY2((int)(uintptr_t)&iStack_1a,10);
    cVar5 = (int)(uintptr_t)&uStack_10 < 0;
    uVar4 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x10);
    uStack_12 = *(uint16_t *)(uintptr_t)(0xc1aa);
    uStack_14 = *(uint16_t *)(uintptr_t)(0xc1a8);
    uStack_16 = 0xc2f9;
    uStack_18 = 0x3e86;
    uStack_10 = tbc_call((const void *)tbc_fn_c0e1c);
    uStack_12 = 0;
    uStack_14 = 0x640;
    uStack_16 = 0xc0cb;
    uStack_18 = 0x3e9c;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (cVar6 == cVar5) {
      uStack_12 = 0xffff;
      uStack_14 = 0xf9c0;
      uStack_16 = 0xc0cb;
      uStack_18 = 0x3ec9;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (!(bool)uVar4 && cVar6 == cVar5) {
        uStack_c = CONCAT22(*(int *)(uintptr_t)(0xc1aa) + -1 + (uint16_t)(uintptr_t)(0x63f < *(uint16_t *)(uintptr_t)(0xc1a8)),
                            *(uint16_t *)(uintptr_t)(0xc1a8) - 0x640);
      }
    }
    else {
      uStack_c = CONCAT22(*(int *)(uintptr_t)(0xc1aa) + (uint16_t)(uintptr_t)(0xf9bf < *(uint16_t *)(uintptr_t)(0xc1a8)),*(uint16_t *)(uintptr_t)(0xc1a8) + 0x640)
      ;
    }
    *(int *)(uintptr_t)(0xc6d2) = *(int *)(uintptr_t)(0xc6d2) + 1;
    if (0xf < *(int *)(uintptr_t)(0xc6d2)) {
      *(uint16_t *)(uintptr_t)(0xc6d2) = 0;
    }
    uStack_12 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d2) * 4 + -0x3976);
    uStack_14 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d2) * 4 + -0x3978);
    uStack_16 = 0xc0cb;
    uStack_18 = 0x3f0a;
    uVar7 = tbc_call((const void *)tbc_fn_c0e1c);
    puVar1 = (uint16_t *)(uintptr_t)(0xc6c8);
    uVar2 = *puVar1;
    *puVar1 = *puVar1 + (uint16_t)(uintptr_t)uVar7;
    *(int *)(uintptr_t)(0xc6ca) = *(int *)(uintptr_t)(0xc6ca) + (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10) + (uint16_t)(uintptr_t)CARRY2(uVar2,(uint16_t)(uintptr_t)uVar7);
    iVar3 = *(int *)(uintptr_t)(0xc6d2);
    *(uint16_t *)(uintptr_t)(iVar3 * 4 + -0x3978) = (uint16_t)(uintptr_t)uStack_c;
    *(uint16_t *)(uintptr_t)(iVar3 * 4 + -0x3976) = TBC_HI16(uStack_c);
  }
  return;
}

/** @brief tbc_fn_c3f29 @ c000:3f29 (phys 0xC3F29, 0xC3F29..0xC4083, 347 B) */
uint16_t tbc_fn_c3f29(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t extraout_DX = 0;
    int iVar5 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar6 = 0;
    char cVar7 = 0;
    char cVar8 = 0;
    uint32_t uVar9 = 0;
    uint8_t local_a = 0;
    char local_9 [7] = {0};
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)iVar4;
    (void)extraout_DX;
    (void)iVar5;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar6;
    (void)cVar7;
    (void)cVar8;
    (void)uVar9;
    (void)local_a;
    (void)local_9;
  iVar5 = *(int *)(uintptr_t)(0x10a);
  cVar8 = SBORROW2(iVar5,1);
  cVar7 = iVar5 + -1 < 0;
  uVar6 = iVar5 == 1;
  if ((bool)uVar6) {
    tbc_call((const void *)tbc_FUN_c000_1951, local_9,unaff_SS);
    if ((local_a < 10) && (local_9[0] == '\0')) {
      uVar2 = 0;
    }
    else {
      *(uint16_t *)(uintptr_t)(0x10a) = 99;
      tbc_call((const void *)tbc_fn_c5391);
      tbc_call((const void *)tbc_fn_c4ca0);
      tbc_call((const void *)tbc_fn_c4d32, 2);
      uVar2 = extraout_DX;
      tbc_call((const void *)tbc_fn_c4f34);
      uVar3 = tbc_call((const void *)tbc_fn_cabb0);
      *(uint16_t *)(uintptr_t)(0xcbe0) = uVar3;
      *(uint16_t *)(uintptr_t)(0xcbe2) = uVar2;
      uVar2 = 1;
    }
  }
  else {
    uVar3 = 0x1e;
    uVar2 = 0x8480;
    tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xcbe0),*(uint16_t *)(uintptr_t)(0xcbe2));
    tbc_call((const void *)tbc_fn_c0cf1, uVar2,uVar3);
    if ((bool)uVar6 || cVar8 != cVar7) {
      tbc_call((const void *)tbc_fn_c4d32, 3);
      tbc_call((const void *)tbc_fn_c50ce, 2);
      *(uint16_t *)(uintptr_t)(0xcbd6) = *(uint16_t *)(uintptr_t)(0xbcd4);
      iVar5 = *(int *)(uintptr_t)(0xbdb8);
      iVar1 = *(int *)(uintptr_t)(0xbdbc);
      if (0x27 < iVar1 - iVar5) {
        uVar3 = 0;
        uVar2 = 0xe;
        uVar9 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0xbcdc),*(uint16_t *)(uintptr_t)(0xbcde));
        tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0xbcd8),*(uint16_t *)(uintptr_t)(0xbcda));
        tbc_call((const void *)tbc_fn_c0cd3, uVar9);
        iVar4 = tbc_call((const void *)tbc_fn_c0e03, uVar2,uVar3);
        if (iVar4 != 0) {
          *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136) = ((iVar1 - iVar5) * 4) / iVar4;
          tbc_call((const void *)tbc_fn_c4084);
          for (iVar5 = 0; iVar5 < 3; iVar5 = iVar5 + 2) {
          }
          uVar9 = tbc_call((const void *)tbc_fn_c0dea, 6,0);
          uVar2 = tbc_call((const void *)tbc_fn_c73b9, uVar9);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 4) = uVar2;
        }
      }
      tbc_call((const void *)tbc_fn_c4f34);
      *(uint16_t *)(uintptr_t)(0x10a) = 0;
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

/** @brief tbc_fn_c4084 @ c000:4084 (phys 0xC4084, 0xC4084..0xC40CF, 76 B) */
void tbc_fn_c4084(void)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    (void)iVar1;
    (void)iVar2;
    (void)unaff_DS;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
  uVar6 = 0;
  uVar5 = 2;
  iVar1 = *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136);
  iVar2 = iVar1 >> 0xf;
  uVar4 = 0;
  uVar3 = 0xe;
  tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xbcdc),*(uint16_t *)(uintptr_t)(0xbcde));
  tbc_call((const void *)tbc_fn_c0e03, uVar3,uVar4);
  tbc_call((const void *)tbc_fn_c0daa, iVar1,iVar2);
  iVar1 = tbc_call((const void *)tbc_fn_c0e03, uVar5,uVar6);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 2) = *(int *)(uintptr_t)(0xbdb8) - iVar1;
  return;
}

/** @brief tbc_fn_c40d0 @ c000:40d0 (phys 0xC40D0, 0xC40D0..0xC4161, 146 B) */
void tbc_fn_c40d0(void)
{
    uint16_t uVar1 = 0;
    uint16_t extraout_DX = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar3 = 0;
    uint32_t uVar4 = 0;
    (void)uVar1;
    (void)extraout_DX;
    (void)uVar2;
    (void)unaff_DS;
    (void)uVar3;
    (void)uVar4;
  tbc_call((const void *)tbc_fn_c75f2, *(uint16_t *)(uintptr_t)(0xc1b4),*(uint16_t *)(uintptr_t)(0xc1b6),*(uint16_t *)(uintptr_t)(0xc1b8));
  uVar2 = extraout_DX;
  uVar1 = tbc_call((const void *)tbc_fn_cabb0);
  uVar3 = 0;
  if (*(int *)(uintptr_t)(0xcce8) != 0) {
    tbc_call((const void *)tbc_fn_c0f10, 1,0);
  }
  do {
    uVar4 = tbc_call((const void *)tbc_fn_cabce, uVar1,uVar2);
    tbc_call((const void *)tbc_fn_c0e2b, uVar4);
  } while ((bool)uVar3);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4000;
  return;
}

/** @brief tbc_fn_c4163 @ c000:4163 (phys 0xC4163, 0xC4163..0xC4226, 196 B) */
void tbc_fn_c4163(void)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *puVar1 = *puVar1 & 0xfffd;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x192);
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 & 0xfffc;
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 | 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4004;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x192);
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 & 0xfcff;
  puVar1 = (uint16_t *)(uintptr_t)(iVar2 + 0x1c);
  *puVar1 = *puVar1 | 0x100;
  tbc_call((const void *)tbc_fn_c74d4, (int)*(uint32_t *)(uintptr_t)(0x192) + 0x48,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10));
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *puVar1 = *puVar1 & 0xfcff;
  tbc_call((const void *)tbc_fn_c74d4, (int)*(uint32_t *)(uintptr_t)(0x192) + 0x48,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10));
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = 0;
  for (iVar2 = 0; iVar2 < 0x100; iVar2 = iVar2 + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = *(uint16_t *)(uintptr_t)(iVar2 * 2 + -0x3d78);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x18) = *(uint16_t *)(uintptr_t)(iVar2 * 2 + -0x3b78);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x40) = 0;
  }
  return;
}

/** @brief tbc_fn_c4227 @ c000:4227 (phys 0xC4227, 0xC4227..0xC4579, 850 B) */
uint16_t tbc_fn_c4227(int param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar6 = 0;
    bool bVar7 = 0;
    uint8_t uVar8 = 0;
    uint32_t uVar9 = 0;
    uint32_t uVar10 = 0;
    uint32_t uVar11 = 0;
    uint32_t uVar12 = 0;
    int iStack_30 = 0;
    uint16_t uStack_2e = 0;
    uint8_t *auStack_2c = 0;
    uint32_t uStack_28 = 0;
    uint16_t uStack_1a = 0;
    int iStack_18 = 0;
    uint8_t stack0x0000 = 0;
    uint32_t join_0x00000008_0x00000000_ = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)iVar5;
    (void)unaff_CS;
    (void)unaff_DS;
    (void)uVar6;
    (void)bVar7;
    (void)uVar8;
    (void)uVar9;
    (void)uVar10;
    (void)uVar11;
    (void)uVar12;
    (void)iStack_30;
    (void)uStack_2e;
    (void)auStack_2c;
    (void)uStack_28;
    (void)uStack_1a;
    (void)iStack_18;
    (void)stack0x0000;
    (void)join_0x00000008_0x00000000_;
  iVar4 = 0xd - param_1;
  *(int *)(uintptr_t)(0xc1c2) = *(int *)(uintptr_t)(0xc1c2) + 1;
  if (*(uint16_t *)(uintptr_t)(0xc1be) < *(uint16_t *)(uintptr_t)(0xc1c2)) {
    *(uint16_t *)(uintptr_t)(0xc1c2) = 0;
    *(int *)(uintptr_t)(0xc1c0) = *(int *)(uintptr_t)(0xc1c0) + 1;
    if (*(uint16_t *)(uintptr_t)(0xc1bc) < *(uint16_t *)(uintptr_t)(0xc1c0)) {
      *(uint16_t *)(uintptr_t)(0xc1c0) = 0;
    }
  }
  *(int *)(uintptr_t)(0xc6d0) = *(int *)(uintptr_t)(0xc6d0) + 1;
  if (0xf < *(uint16_t *)(uintptr_t)(0xc6d0)) {
    *(uint16_t *)(uintptr_t)(0xc6d0) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)(0xc1c2) & 1) == 0) {
    uStack_1a = *(uint16_t *)(uintptr_t)(0xc038);
  }
  else {
    uStack_1a = *(uint16_t *)(uintptr_t)(0xc036);
  }
  iVar1 = *(int *)(uintptr_t)(0x114) + *(int *)(uintptr_t)(0xc1c2);
  uVar6 = iVar1 == 0;
  iStack_18 = 0;
  do {
    TBC_HI16(uStack_28) = 0;
    TBC_LO16(uStack_28) = 0;
    TBC_HI16(auStack_2c) = param_1;
    uStack_2e = 0x42be;
    TBC_LO16(auStack_2c) = unaff_CS;
    tbc_call((const void *)tbc_fn_c3289);
    TBC_HI16(auStack_2c) = 0xc328;
    unaff_CS = 0xc0cb;
    TBC_LO16(auStack_2c) = 0x42c9;
    tbc_call((const void *)tbc_fn_c0e2b);
    if (!(bool)uVar6) {
      iVar3 = iVar4 >> 0xf;
      TBC_HI16(auStack_2c) = 0xc0cb;
      TBC_LO16(auStack_2c) = 0x42db;
      TBC_LO16(uStack_28) = iVar4;
      TBC_HI16(uStack_28) = iVar3;
      uVar9 = tbc_call((const void *)tbc_fn_c0dea);
      iVar5 = *(int *)(uintptr_t)(0xc6d0) * 4;
      uVar8 = *(int *)(uintptr_t)(0xc6d0) << 1 < 0;
      uVar6 = iVar5 == 0;
      *(uint16_t *)(uintptr_t)(iVar5 + -0x3e38) = (int)(uintptr_t)uVar9;
      *(uint16_t *)(uintptr_t)(iVar5 + -0x3e36) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
      TBC_LO16(uStack_28) = *(int *)(uintptr_t)(0x112);
      TBC_HI16(uStack_28) = (int)(uintptr_t)uStack_28 >> 0xf;
      TBC_HI16(auStack_2c) = 0xc0cb;
      TBC_LO16(auStack_2c) = 0x430b;
      auStack_2c = (uint8_t  *)tbc_call((const void *)tbc_fn_c0f10);
      uStack_2e = 0xc0cb;
      iStack_30 = 0x4328;
      uStack_28 = uVar9;
      tbc_call((const void *)tbc_fn_c0e1c);
      TBC_HI16(auStack_2c) = 0xc0cb;
      TBC_LO16(auStack_2c) = 0x432d;
      tbc_call((const void *)tbc_fn_c0e2b);
      if (!(bool)uVar8) {
        TBC_HI16(auStack_2c) = 0x3d;
        TBC_LO16(auStack_2c) = 0x900;
        uStack_2e = 0xc0cb;
        iStack_30 = 0x4348;
        uStack_28 = uVar9;
        tbc_call((const void *)tbc_fn_c0cd3);
        TBC_HI16(auStack_2c) = 0xc0cb;
        TBC_LO16(auStack_2c) = 0x434d;
        tbc_call((const void *)tbc_fn_c0e2b);
        if ((bool)uVar8 || (bool)uVar6) {
          TBC_HI16(uStack_28) = 0;
          TBC_LO16(uStack_28) = 0x106;
          TBC_HI16(auStack_2c) = 0xc0cb;
          TBC_LO16(auStack_2c) = 0x437b;
          tbc_call((const void *)tbc_fn_c0daa);
          TBC_HI16(uStack_28) = 500;
          TBC_LO16(uStack_28) = 0;
          TBC_HI16(auStack_2c) = 0xd;
          TBC_LO16(auStack_2c) = 0xc0cb;
          uStack_2e = 0x4393;
          join_0x00000008_0x00000000_ = tbc_call((const void *)tbc_fn_c0dea);
          TBC_LO16(auStack_2c) = 0xc0cb;
          uStack_2e = 0x439a;
          uVar9 = tbc_call((const void *)tbc_fn_c739f);
          TBC_LO16(uStack_28) = *(int *)(uintptr_t)(0x112);
          TBC_HI16(uStack_28) = (int)(uintptr_t)uStack_28 >> 0xf;
          TBC_HI16(auStack_2c) = 0xc721;
          TBC_LO16(auStack_2c) = 0x43b4;
          uVar10 = tbc_call((const void *)tbc_fn_c0f10);
          iStack_18 = 0;
          do {
            TBC_HI16(uStack_28) = 0;
            TBC_LO16(uStack_28) = 0;
            TBC_HI16(auStack_2c) = uStack_1a;
            TBC_LO16(auStack_2c) = 4;
            uStack_2e = 0xfff;
            iStack_30 = iVar1;
            uVar11 = tbc_call((const void *)tbc_timebase_program_and_gate, param_1);
            bVar7 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x28);
            TBC_HI16(auStack_2c) = 0xc2ff;
            TBC_LO16(auStack_2c) = 0x4403;
            tbc_call((const void *)tbc_fn_c0e2b);
            if (!bVar7) {
              *(int *)(uintptr_t)(0x734) = param_1;
              *(int *)(uintptr_t)(0x736) = iVar1;
              *(uint16_t *)(uintptr_t)(0x738) = uStack_1a;
              *(uint16_t *)(uintptr_t)(0x73a) = (int)(uintptr_t)uVar11;
              *(uint16_t *)(uintptr_t)(0x73c) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar11 >> 0x10);
              TBC_HI16(auStack_2c) = 0xc0cb;
              TBC_LO16(auStack_2c) = 0x4437;
              TBC_LO16(uStack_28) = iVar4;
              TBC_HI16(uStack_28) = iVar3;
              uVar11 = tbc_call((const void *)tbc_fn_c0dea);
              iVar5 = *(int *)(uintptr_t)(0xc6d0) * 4;
              uVar8 = *(int *)(uintptr_t)(0xc6d0) << 1 < 0;
              uVar6 = iVar5 == 0;
              *(uint16_t *)(uintptr_t)(iVar5 + -0x3df8) = (int)(uintptr_t)uVar11;
              *(uint16_t *)(uintptr_t)(iVar5 + -0x3df6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar11 >> 0x10);
              uStack_2e = 0xc0cb;
              iStack_30 = 0x4463;
              auStack_2c = (uint8_t  *)(uintptr_t)(uVar10);
              uStack_28 = uVar11;
              tbc_call((const void *)tbc_fn_c0e1c);
              TBC_HI16(auStack_2c) = 0xc0cb;
              TBC_LO16(auStack_2c) = 0x4468;
              tbc_call((const void *)tbc_fn_c0e2b);
              if (!(bool)uVar8) {
                uStack_2e = 0xc0cb;
                iStack_30 = 0x4483;
                auStack_2c = (uint8_t  *)(uintptr_t)(uVar9);
                uStack_28 = uVar11;
                tbc_call((const void *)tbc_fn_c0cd3);
                TBC_HI16(auStack_2c) = 0xc0cb;
                TBC_LO16(auStack_2c) = 0x4488;
                tbc_call((const void *)tbc_fn_c0e2b);
                if ((bool)uVar8 || (bool)uVar6) {
                  iStack_18 = 0;
                  do {
                    TBC_HI16(uStack_28) = 0;
                    TBC_LO16(uStack_28) = 0;
                    TBC_HI16(auStack_2c) = uStack_1a;
                    TBC_LO16(auStack_2c) = 4;
                    uStack_2e = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c0) * 2 + -0x3fc4);
                    iStack_30 = iVar1;
                    tbc_call((const void *)tbc_timebase_program_and_gate, param_1);
                    uVar6 = (uint8_t *)(uintptr_t)(0xfff7) < (uint8_t *)&iStack_30;
                    uVar8 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x28);
                    TBC_HI16(auStack_2c) = 0xc2ff;
                    TBC_LO16(auStack_2c) = 0x44e8;
                    tbc_call((const void *)tbc_fn_c0e2b);
                    if (!(bool)uVar8) {
                      TBC_HI16(auStack_2c) = 0xc0cb;
                      TBC_LO16(auStack_2c) = 0x44fa;
                      TBC_LO16(uStack_28) = iVar4;
                      TBC_HI16(uStack_28) = iVar3;
                      uVar12 = tbc_call((const void *)tbc_fn_c0dea);
                      uStack_2e = 0xc0cb;
                      iStack_30 = 0x4517;
                      uStack_28 = uVar12;
                      auStack_2c = (uint8_t  *)(uintptr_t)(uVar10);
                      tbc_call((const void *)tbc_fn_c0e1c);
                      TBC_HI16(auStack_2c) = 0xc0cb;
                      TBC_LO16(auStack_2c) = 0x451c;
                      tbc_call((const void *)tbc_fn_c0e2b);
                      if (!(bool)uVar6) {
                        uStack_2e = 0xc0cb;
                        iStack_30 = 0x4537;
                        auStack_2c = (uint8_t  *)(uintptr_t)(uVar9);
                        uStack_28 = uVar12;
                        tbc_call((const void *)tbc_fn_c0cd3);
                        TBC_HI16(auStack_2c) = 0xc0cb;
                        TBC_LO16(auStack_2c) = 0x453c;
                        tbc_call((const void *)tbc_fn_c0e2b);
                        if ((bool)uVar6 || (bool)uVar8) {
                          TBC_HI16(auStack_2c) = 0xc0cb;
                          TBC_LO16(auStack_2c) = 0x455c;
                          uStack_28 = uVar11;
                          uVar2 = tbc_call((const void *)tbc_fn_c0e1c);
                          *(uint16_t *)(uintptr_t)(((*(int *)(uintptr_t)(0xc1be) + 1) * *(int *)(uintptr_t)(0xc1c0) + *(int *)(uintptr_t)(0xc1c2)) * 2 + -0x372a)
                               = uVar2;
                          return 1;
                        }
                      }
                      TBC_HI16(uStack_28) = 0x84;
                      TBC_LO16(uStack_28) = 0xc0cb;
                      TBC_HI16(auStack_2c) = 0x4546;
                      tbc_call((const void *)tbc_fn_c2ac0);
                      return 0;
                    }
                    *(int *)(uintptr_t)(0xc146) = *(int *)(uintptr_t)(0xc146) + 1;
                    bVar7 = iStack_18 < 3;
                    iStack_18 = iStack_18 + 1;
                  } while (bVar7);
                  TBC_HI16(uStack_28) = 0x83;
                  TBC_LO16(uStack_28) = 0xc0cb;
                  TBC_HI16(auStack_2c) = 0x44b6;
                  tbc_call((const void *)tbc_fn_c2ac0);
                  return 0;
                }
              }
              TBC_HI16(uStack_28) = 0x84;
              TBC_LO16(uStack_28) = 0xc0cb;
              TBC_HI16(auStack_2c) = 0x4492;
              tbc_call((const void *)tbc_fn_c2ac0);
              return 0;
            }
            *(int *)(uintptr_t)(0xc146) = *(int *)(uintptr_t)(0xc146) + 1;
            bVar7 = iStack_18 < 3;
            iStack_18 = iStack_18 + 1;
          } while (bVar7);
          TBC_HI16(uStack_28) = 0x83;
          TBC_LO16(uStack_28) = 0xc0cb;
          TBC_HI16(auStack_2c) = 0x43d9;
          tbc_call((const void *)tbc_fn_c2ac0);
          return 0;
        }
      }
      TBC_HI16(uStack_28) = 0x66;
      TBC_LO16(uStack_28) = 0xc0cb;
      TBC_HI16(auStack_2c) = 0x4356;
      tbc_call((const void *)tbc_fn_c2ac0);
      return 0;
    }
    *(int *)(uintptr_t)(0xc144) = *(int *)(uintptr_t)(0xc144) + 1;
    uVar6 = iStack_18 == 3;
    bVar7 = iStack_18 < 3;
    iStack_18 = iStack_18 + 1;
  } while (bVar7);
  TBC_HI16(uStack_28) = 0x65;
  TBC_LO16(uStack_28) = 0xc0cb;
  TBC_HI16(auStack_2c) = 0x42ad;
  tbc_call((const void *)tbc_fn_c2ac0);
  return 0;
}

/** @brief tbc_fn_c457b @ c000:457b (phys 0xC457B, 0xC457B..0xC464F, 213 B) */
void tbc_fn_c457b(void)
{
    int iVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)iVar2;
    (void)iVar3;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0x5d64) == 0) {
    *(uint16_t *)(uintptr_t)(0xc038) = 0x600;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xc038) = 0xa00;
  }
  *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0x11a) + -1) * 2 + -0x3fc4) = 0xfff;
  iVar3 = 0xfff;
  iVar1 = *(int *)(uintptr_t)(0x11a);
  for (iVar2 = *(int *)(uintptr_t)(0x11a) + -2; -1 < iVar2; iVar2 = iVar2 + -1) {
    iVar3 = iVar3 - (int)(uintptr_t)(0x1000 / (uint32_t)(uintptr_t)(iVar1 - 1));
    *(int *)(uintptr_t)(iVar2 * 2 + -0x3fc4) = iVar3;
  }
  if ((*(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136) < -0x5b) || (-1 < *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136))) {
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136) = 0xfff3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 2) = 0x686;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 4) = 0x45;
  }
  *(uint16_t *)(uintptr_t)(0xc02e) = 0;
  *(uint16_t *)(uintptr_t)(0xc032) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd2);
  *(uint16_t *)(uintptr_t)(0xc030) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd4);
  *(uint16_t *)(uintptr_t)(0xc034) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd6);
  *(uint16_t *)(uintptr_t)(0xc036) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd8);
  *(uint16_t *)(uintptr_t)(0xcce8) = 1;
  return;
}

/** @brief tbc_fn_c4651 @ c000:4651 (phys 0xC4651, 0xC4651..0xC4691, 65 B) */
void tbc_fn_c4651(int *param_1)
{
    int * piVar1 = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)piVar1;
    (void)unaff_DS;
    (void)iStack_a;
  for (iStack_a = 0; piVar1 = param_1, iStack_a < 0x100; iStack_a = iStack_a + 1) {
    param_1 = (int *)CONCAT22(TBC_HI16(param_1),(int *)(uintptr_t)(param_1) + 1);
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xb8f8) + (iStack_a * 2 + 0x400) * 2 + 2) =
         (*piVar1 + -0x800) * 0x10 + 8;
  }
  return;
}

/** @brief tbc_fn_c4692 @ c000:4692 (phys 0xC4692, 0xC4692..0xC46D3, 66 B) */
void tbc_fn_c4692(int *param_1)
{
    int * piVar1 = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)piVar1;
    (void)unaff_DS;
    (void)iStack_a;
  for (iStack_a = 0; piVar1 = param_1, iStack_a < 0x100; iStack_a = iStack_a + 1) {
    param_1 = (int *)CONCAT22(TBC_HI16(param_1),(int *)(uintptr_t)(param_1) + 1);
    *(int *)(uintptr_t)((iStack_a * 2 + 0x401) * 2 + (int)*(uint32_t *)(uintptr_t)(0xb8f8) + 2) =
         (*piVar1 + -0x80) * 0x100 + 8;
  }
  return;
}

/** @brief tbc_fn_c46d4 @ c000:46d4 (phys 0xC46D4, 0xC46D4..0xC48BF, 492 B) */
void tbc_fn_c46d4(uint16_t param_1,int param_2)
{
    uint16_t uVar1 = 0;
    int in_CX = 0;
    int iVar2 = 0;
    uint16_t extraout_DX = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    bool bVar5 = 0;
    uint8_t uVar6 = 0;
    char cVar7 = 0;
    char cVar8 = 0;
    uint32_t uVar9 = 0;
    uint16_t uStack_24 = 0;
    uint8_t auStack_22 [2] = {0};
    uint16_t uStack_1e = 0;
    uint16_t uStack_1c = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)in_CX;
    (void)iVar2;
    (void)extraout_DX;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)bVar5;
    (void)uVar6;
    (void)cVar7;
    (void)cVar8;
    (void)uVar9;
    (void)uStack_24;
    (void)auStack_22;
    (void)uStack_1e;
    (void)uStack_1c;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  uVar9 = *(uint32_t *)(uintptr_t)(((int)(uintptr_t)(uint16_t)*(uint8_t *)(uintptr_t)(0x590) >> 1) * 4 + -0x463a);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
  iVar2 = (int)(uintptr_t)uVar9;
  uStack_1e = param_1 - 0x900;
  uStack_1c = param_2 + -0x3e + (uint16_t)(uintptr_t)(0x8ff < param_1);
  iVar3 = ((*(uint8_t *)(uintptr_t)(0x590) & 1) * 2 + 1) * 10;
  if (*(char *)(uintptr_t)(iVar3 + iVar2 + 0x2a09) == -2) {
    if ((int)(uintptr_t)uStack_1c < 0) {
      bVar5 = uStack_1e != 0;
      uStack_1e = -uStack_1e;
      uStack_1c = -(uint16_t)(uintptr_t)bVar5 - uStack_1c;
    }
    if (uStack_1c == 0) {
      if (uStack_1e == 0) {
        cVar8 = SBORROW2(in_CX,in_CX);
        iVar2 = 0;
      }
      else {
        iVar3 = 0x10;
        for (; 0 < (int)(uintptr_t)uStack_1e; uStack_1e = uStack_1e << 1) {
          iVar3 = iVar3 + -1;
        }
        iVar3 = iVar3 * 4;
        if ((uStack_1e & 0x4000) != 0) {
          iVar3 = iVar3 + 2;
        }
        bVar5 = (uStack_1e & 0x2000) != 0;
        iVar2 = iVar3;
        if (bVar5) {
          iVar2 = iVar3 + 1;
        }
        cVar8 = bVar5 && SCARRY2(iVar3,1);
      }
    }
    else {
      iVar2 = 0x20;
      while (0 < (int)(uintptr_t)uStack_1c) {
        iVar2 = iVar2 + -1;
        uStack_24 = 0;
        tbc_call((const void *)tbc_fn_c0dea, 1);
        uStack_1c = extraout_DX;
      }
      iVar2 = iVar2 * 4;
      if ((uStack_1c & 0x4000) != 0) {
        iVar2 = iVar2 + 2;
      }
      cVar8 = false;
      if ((uStack_1c & 0x2000) != 0) {
        cVar8 = SCARRY2(iVar2,1);
        iVar2 = iVar2 + 1;
      }
    }
    cVar7 = iVar2 << 8 < 0;
    uVar6 = iVar2 << 8 == 0;
    uStack_24 = 0;
    uVar4 = 1;
    tbc_call((const void *)tbc_fn_c0daa, 3,0);
    uVar9 = tbc_call((const void *)tbc_fn_c0e03, uVar4);
    uStack_24 = 0x3d;
    tbc_call((const void *)tbc_fn_c0cf1, 0x900);
    if (!(bool)uVar6 && cVar8 == cVar7) {
      iVar2 = -(int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
      uVar1 = (uint16_t)(uintptr_t)((int)(uintptr_t)uVar9 != 0);
      cVar8 = SBORROW2(iVar2,uVar1);
      iVar2 = iVar2 - uVar1;
      uVar9 = CONCAT22(iVar2,-(int)(uintptr_t)uVar9);
      cVar7 = iVar2 < 0;
    }
  }
  else {
    uStack_24 = ((uint16_t)*(uint8_t *)(uintptr_t)(iVar3 + iVar2 + 0x2a09) * 5) / 2;
    uVar9 = tbc_call((const void *)tbc_fn_c0daa, 0x7ffe,0);
    uVar9 = tbc_call((const void *)tbc_fn_c73b9, uVar9);
    cVar8 = SCARRY2((int)(uintptr_t)&uStack_24,2);
    cVar7 = (int)(uintptr_t)auStack_22 < 0;
  }
  uStack_c = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10);
  uStack_e = (uint16_t)(uintptr_t)uVar9;
  uStack_24 = 0;
  tbc_call((const void *)tbc_fn_c0cf1, 0x7aff);
  if (cVar8 == cVar7) {
    uStack_24 = uStack_c;
    tbc_call((const void *)tbc_fn_c0cf1, uStack_e);
    if (cVar8 == cVar7) {
      uStack_a = uStack_e;
    }
    else {
      uStack_a = 0x8501;
    }
  }
  else {
    uStack_a = 0x7aff;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xb8f8) + (*(int *)(uintptr_t)(0xc022) * 2 + 0x801) * 2 + 2) = uStack_a;
  *(int *)(uintptr_t)(0xc022) = *(int *)(uintptr_t)(0xc022) + 1;
  if (*(int *)(uintptr_t)(0xc022) == 0x100) {
    *(uint16_t *)(uintptr_t)(0xc022) = 0;
  }
  return;
}

/** @brief tbc_fn_c48c0 @ c000:48c0 (phys 0xC48C0, 0xC48C0..0xC49F6, 311 B) */
void tbc_fn_c48c0(void)
{
    uint16_t unaff_DS = 0;
    char cVar1 = 0;
    char cVar2 = 0;
    uint32_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uStack_14 = 0;
    (void)unaff_DS;
    (void)cVar1;
    (void)cVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uStack_14;
  uVar3 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0xcbd8),*(uint16_t *)(uintptr_t)(0xcbda));
  tbc_call((const void *)tbc_fn_c0daa, 0x19,0);
  uVar3 = tbc_call((const void *)tbc_fn_c0cd3, uVar3);
  tbc_call((const void *)tbc_fn_c0daa, 1000,0);
  tbc_call((const void *)tbc_fn_c0cd3, uVar3);
  cVar2 = '\0';
  cVar1 = '\0';
  uVar3 = tbc_call((const void *)tbc_fn_c0daa, 1000,0);
  uVar7 = 0;
  uVar6 = 4;
  uVar5 = 0;
  uVar4 = 0x3fff;
  tbc_call((const void *)tbc_fn_c0e03, 3,0);
  tbc_call((const void *)tbc_fn_c0daa, uVar4,uVar5);
  tbc_call((const void *)tbc_fn_c0d1b, uVar3);
  uVar3 = tbc_call((const void *)tbc_fn_c0dea, uVar6,uVar7);
  uStack_14 = (uint16_t)(uintptr_t)uVar3;
  tbc_call((const void *)tbc_fn_c0cf1, 0x7aff,0);
  if (cVar1 == cVar2) {
    tbc_call((const void *)tbc_fn_c0cf1, uVar3);
    if (cVar1 != cVar2) {
      uStack_14 = 0x8501;
    }
  }
  else {
    uStack_14 = 0x7aff;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xb8f8) + (*(int *)(uintptr_t)(0xc024) * 2 + 0x800) * 2 + 2) = uStack_14;
  *(int *)(uintptr_t)(0xc024) = *(int *)(uintptr_t)(0xc024) + 1;
  if (*(int *)(uintptr_t)(0xc024) == 0x100) {
    *(uint16_t *)(uintptr_t)(0xc024) = 0;
  }
  return;
}

/** @brief tbc_fn_c49f7 @ c000:49f7 (phys 0xC49F7, 0xC49F7..0xC4C7A, 644 B) */
void tbc_fn_c49f7(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    bool bVar3 = 0;
    bool bVar4 = 0;
    bool bVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    int extraout_DX = 0;
    int iVar9 = 0;
    int iVar10 = 0;
    int iVar11 = 0;
    int iVar12 = 0;
    uint16_t uVar13 = 0;
    uint16_t unaff_DS = 0;
    bool bVar14 = 0;
    uint32_t uVar15 = 0;
    uint32_t uVar16 = 0;
    uint32_t uVar17 = 0;
    uint32_t uVar18 = 0;
    uint16_t uStack_36 = 0;
    uint16_t uStack_34 = 0;
    uint16_t uStack_2a = 0;
    uint16_t uStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_c = 0;
    (void)uVar1;
    (void)iVar2;
    (void)bVar3;
    (void)bVar4;
    (void)bVar5;
    (void)iVar6;
    (void)uVar7;
    (void)uVar8;
    (void)extraout_DX;
    (void)iVar9;
    (void)iVar10;
    (void)iVar11;
    (void)iVar12;
    (void)uVar13;
    (void)unaff_DS;
    (void)bVar14;
    (void)uVar15;
    (void)uVar16;
    (void)uVar17;
    (void)uVar18;
    (void)uStack_36;
    (void)uStack_34;
    (void)uStack_2a;
    (void)uStack_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)uStack_c;
  iVar10 = *(int *)(uintptr_t)(0x11a);
  while (iVar10 = iVar10 + -1, -1 < iVar10) {
    uVar1 = *(uint16_t *)(uintptr_t)(iVar10 * 2 + -0x352a);
    *(uint16_t *)(uintptr_t)(iVar10 * 4 + -0x41de) = 0;
    *(uint16_t *)(uintptr_t)(iVar10 * 4 + -0x41dc) = uVar1;
  }
  iVar6 = *(int *)(uintptr_t)(0x11a) + -2;
  iVar10 = *(int *)(uintptr_t)(0xc03c);
  iVar2 = *(int *)(uintptr_t)(0xc03e);
  uStack_36 = *(uint16_t *)(uintptr_t)(iVar6 * 4 + -0x41de);
  uStack_34 = *(uint16_t *)(uintptr_t)(iVar6 * 4 + -0x41dc);
  uVar15 = tbc_call((const void *)tbc_fn_c0dea, 8,0);
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar15 >> 0x10);
  iVar11 = (iVar6 + -1) * 4;
  uStack_16 = *(uint16_t *)(uintptr_t)(iVar11 + -0x41de);
  uStack_14 = *(uint16_t *)(uintptr_t)(iVar11 + -0x41dc);
  uStack_c = *(uint16_t *)(uintptr_t)(iVar6 * 2 + -0x3fc4);
  tbc_call((const void *)tbc_fn_c0e1c, uStack_36,uStack_34);
  uVar16 = tbc_call((const void *)tbc_fn_c0f10, 1,0);
  bVar4 = false;
  bVar5 = false;
  bVar3 = false;
  iVar11 = 0xff;
  uStack_2a = uStack_c;
  uStack_1a = uStack_36;
  uStack_18 = uStack_34;
  do {
    if (iVar11 < 0) {
      if (bVar3) {
        tbc_call((const void *)tbc_fn_c2ac0, 0x7e);
        *(uint16_t *)(uintptr_t)(0xc02c) = 1;
      }
      else if (bVar4) {
        tbc_call((const void *)tbc_fn_c2ac0, 0x7d);
        *(uint16_t *)(uintptr_t)(0xc02c) = 1;
      }
      else if (bVar5) {
        tbc_call((const void *)tbc_fn_c2ac0, 0x18);
      }
      return;
    }
    bVar14 = CARRY2(uStack_36,(uint16_t)(uintptr_t)uVar15);
    uStack_36 = uStack_36 + (uint16_t)(uintptr_t)uVar15;
    uVar13 = (uint16_t)(uintptr_t)bVar14;
    uVar7 = uStack_34 + uVar8;
    bVar14 = CARRY2(uStack_34,uVar8) || CARRY2(uVar7,uVar13);
    uStack_34 = uVar7 + uVar13;
    tbc_call((const void *)tbc_fn_c0e2b, uStack_16,uStack_14);
    iVar9 = iVar6;
    uVar13 = uStack_16;
    uVar7 = uStack_14;
    if (bVar14) {
      do {
        uStack_14 = uVar7;
        uStack_16 = uVar13;
        uStack_1a = uStack_16;
        uStack_18 = uStack_14;
        uStack_c = uStack_c - (iVar2 - iVar10);
        iVar6 = iVar9 + -1;
        if (iVar6 == 0) {
          tbc_call((const void *)tbc_fn_c2ac0, 0x7a);
          *(uint16_t *)(uintptr_t)(0xc02c) = 1;
          return;
        }
        iVar12 = (iVar9 + -2) * 4;
        bVar14 = (iVar9 + -2) * 2 < 0;
        uVar13 = *(uint16_t *)(uintptr_t)(iVar12 + -0x41de);
        uVar7 = *(uint16_t *)(uintptr_t)(iVar12 + -0x41dc);
        tbc_call((const void *)tbc_fn_c0e2b, uVar13,uVar7);
        iVar9 = iVar6;
      } while (bVar14);
      tbc_call((const void *)tbc_fn_c0e1c, uStack_16,uStack_14);
      uVar16 = tbc_call((const void *)tbc_fn_c0f10, 1,0);
      uStack_16 = uVar13;
      uStack_14 = uVar7;
    }
    uVar18 = uVar16;
    uVar17 = tbc_call((const void *)tbc_fn_c0e1c, uStack_1a,uStack_18);
    tbc_call((const void *)tbc_fn_c0daa, uVar17);
    uVar18 = tbc_call((const void *)tbc_fn_c0cd3, uVar18);
    tbc_call((const void *)tbc_fn_c739f, uVar18);
    uVar13 = uStack_c - extraout_DX;
    *(uint16_t *)(uintptr_t)(iVar11 * 2 + -0x3d78) = uVar13;
    if (uVar13 < 0x1000) {
      uVar7 = ((uStack_2a - uVar13) * 0x20) / 5;
      iVar9 = iVar11 * 2;
      *(uint16_t *)(uintptr_t)(iVar9 + -0x3b78) = uVar7;
      if (0xff < uVar7) {
        if ((*(int *)(uintptr_t)(iVar9 + -0x3b78) < -0x40) || (0x140 < *(int *)(uintptr_t)(iVar9 + -0x3b78))) {
          bVar4 = true;
        }
        else {
          bVar5 = true;
          if (*(int *)(uintptr_t)(iVar11 * 2 + -0x3b78) < 0) {
            *(uint16_t *)(uintptr_t)(iVar11 * 2 + -0x3b78) = 0;
          }
          else {
            *(uint16_t *)(uintptr_t)(iVar11 * 2 + -0x3b78) = 0xff;
          }
        }
      }
    }
    else {
      bVar3 = true;
    }
    iVar11 = iVar11 + -1;
    uStack_2a = uVar13;
  } while( true );
}

/** @brief tbc_fn_c4c7b @ c000:4c7b (phys 0xC4C7B, 0xC4C7B..0xC4C9F, 37 B) */
void tbc_fn_c4c7b(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_c4d32, param_1);
  uVar1 = tbc_call((const void *)tbc_fn_c50ce, param_1 + -1);
  *(uint16_t *)(uintptr_t)(0xc034) = uVar1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x26) = uVar1;
  return;
}

/** @brief tbc_fn_c4ca0 @ c000:4ca0 (phys 0xC4CA0, 0xC4CA0..0xC4D31, 146 B) */
void tbc_fn_c4ca0(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)puVar1;
    (void)uVar2;
    (void)iVar3;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xc02e) = 0x10;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *puVar1 = *puVar1 | 0x10;
  uVar2 = tbc_call((const void *)tbc_fn_c529e);
  iVar3 = tbc_call((const void *)tbc_fn_c537d, uVar2);
  uVar2 = tbc_call((const void *)tbc_fn_c5325, iVar3);
  *(uint16_t *)(uintptr_t)(0xbdd0) = uVar2;
  uVar2 = tbc_call((const void *)tbc_fn_c5325, iVar3);
  *(uint16_t *)(uintptr_t)(0xbdd2) = uVar2;
  uVar2 = tbc_call((const void *)tbc_fn_c5325, iVar3 + -0x96);
  *(uint16_t *)(uintptr_t)(0xbdd4) = uVar2;
  uVar2 = tbc_call((const void *)tbc_fn_c5325, iVar3 + -0x96);
  *(uint16_t *)(uintptr_t)(0xbdd6) = uVar2;
  uVar2 = tbc_call((const void *)tbc_fn_c5325, iVar3 + 0x96);
  *(uint16_t *)(uintptr_t)(0xbdd8) = uVar2;
  uVar2 = tbc_call((const void *)tbc_fn_c5325, iVar3 + 0x96);
  *(uint16_t *)(uintptr_t)(0xbdda) = uVar2;
  return;
}

/** @brief tbc_fn_c4d32 @ c000:4d32 (phys 0xC4D32, 0xC4D32..0xC4F33, 514 B) */
void tbc_fn_c4d32(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    int iVar7 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar8 = 0;
    int iVar9 = 0;
    int iVar10 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)iVar6;
    (void)iVar7;
    (void)unaff_DS;
    (void)uVar8;
    (void)iVar9;
    (void)iVar10;
  uVar1 = *(uint16_t *)(uintptr_t)(0xc032);
  uVar2 = *(uint16_t *)(uintptr_t)(0xc030);
  uVar3 = *(uint16_t *)(uintptr_t)(0xc034);
  uVar4 = *(uint16_t *)(uintptr_t)(0x118);
  iVar7 = 0xd - *(int *)(uintptr_t)(0xfe);
  *(uint16_t *)(uintptr_t)(0xc02e) = 0x10;
  *(int *)(uintptr_t)(0x118) = *(int *)(uintptr_t)(0x118) + 0x30d;
  iVar6 = iVar7 >> 0xf;
  iVar9 = iVar7;
  iVar10 = iVar6;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar8 = tbc_call((const void *)tbc_fn_c0dea, iVar9,iVar10);
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4328) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4326) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc02e) = 0;
  *(uint16_t *)(uintptr_t)(0xc034) = 0;
  iVar9 = iVar7;
  iVar10 = iVar6;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar8 = tbc_call((const void *)tbc_fn_c0dea, iVar9,iVar10);
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4318) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4316) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0xff;
  iVar9 = iVar7;
  iVar10 = iVar6;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar8 = tbc_call((const void *)tbc_fn_c0dea, iVar9,iVar10);
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4308) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4306) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0;
  iVar9 = iVar7;
  iVar10 = iVar6;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar8 = tbc_call((const void *)tbc_fn_c0dea, iVar9,iVar10);
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42f8) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42f6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0xff;
  iVar9 = iVar7;
  iVar10 = iVar6;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar8 = tbc_call((const void *)tbc_fn_c0dea, iVar9,iVar10);
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42e8) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42e6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0;
  iVar9 = iVar7;
  iVar10 = iVar6;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar8 = tbc_call((const void *)tbc_fn_c0dea, iVar9,iVar10);
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42d8) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42d6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0xff;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar8 = tbc_call((const void *)tbc_fn_c0dea, iVar7,iVar6);
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42c8) = (int)(uintptr_t)uVar8;
  *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x42c6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar8 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_c529e);
  *(uint16_t *)(uintptr_t)(param_1 * 2 + -0x4332) = uVar5;
  param_1 = param_1 * 4;
  uVar8 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(param_1 + -0x42d8),*(uint16_t *)(uintptr_t)(param_1 + -0x42d6));
  tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(param_1 + -0x42c8),*(uint16_t *)(uintptr_t)(param_1 + -0x42c6));
  uVar8 = tbc_call((const void *)tbc_fn_c0cd3, uVar8);
  uVar5 = tbc_call((const void *)tbc_fn_c73b9, uVar8);
  *(uint16_t *)(uintptr_t)(0xbcd6) = uVar5;
  *(uint16_t *)(uintptr_t)(0xc032) = uVar1;
  *(uint16_t *)(uintptr_t)(0xc030) = uVar2;
  *(uint16_t *)(uintptr_t)(0xc034) = uVar3;
  *(uint16_t *)(uintptr_t)(0x118) = uVar4;
  return;
}

/** @brief tbc_fn_c4f34 @ c000:4f34 (phys 0xC4F34, 0xC4F34..0xC5018, 229 B) */
void tbc_fn_c4f34(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    int iVar5 = 0;
    int iVar6 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar7 = 0;
    uint32_t uVar8 = 0;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)iVar5;
    (void)iVar6;
    (void)unaff_DS;
    (void)uVar7;
    (void)uVar8;
  uVar2 = *(uint16_t *)(uintptr_t)(0xc032);
  uVar3 = *(uint16_t *)(uintptr_t)(0xc030);
  uVar4 = *(uint16_t *)(uintptr_t)(0x118);
  *(uint16_t *)(uintptr_t)(0x118) = 0x10;
  *(uint16_t *)(uintptr_t)(0xc02e) = 0x10;
  iVar6 = 0xd - *(int *)(uintptr_t)(0xfe);
  iVar5 = iVar6 >> 0xf;
  tbc_call((const void *)tbc_fn_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  uVar7 = tbc_call((const void *)tbc_fn_c0dea, iVar6,iVar5);
  *(uint16_t *)(uintptr_t)(0xc02e) = 0;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *puVar1 = *puVar1 & 0xffef;
  *(uint16_t *)(uintptr_t)(0xc032) = uVar2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x36) = uVar2;
  *(uint16_t *)(uintptr_t)(0xc030) = uVar3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = uVar3;
  *(uint16_t *)(uintptr_t)(0x118) = uVar4;
  iVar5 = tbc_call((const void *)tbc_fn_c537d, *(uint16_t *)(uintptr_t)(0xcbd6));
  uVar8 = tbc_call((const void *)tbc_fn_c0e1c, uVar7);
  iVar6 = tbc_call((const void *)tbc_fn_c73b9, uVar8);
  tbc_call((const void *)tbc_fn_c522f, uVar7);
  tbc_call((const void *)tbc_fn_c5325, iVar5 - iVar6);
  tbc_call((const void *)tbc_cal_ramp_linearity_sweep, *(uint16_t *)(uintptr_t)(0xfe));
  return;
}

/** @brief tbc_fn_c5019 @ c000:5019 (phys 0xC5019, 0xC5019..0xC50CD, 181 B) */
uint16_t tbc_fn_c5019(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    bool bVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)iVar1;
    (void)uVar2;
    (void)iVar3;
    (void)bVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
  uVar7 = tbc_call((const void *)tbc_fn_c0e1c, param_3,param_4);
  iVar3 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
  iVar1 = (int)(uintptr_t)uVar7;
  if ((iVar3 == 0) && (-1 < iVar1)) {
    cVar6 = '\0';
    cVar5 = iVar1 < 0;
    bVar4 = iVar1 == 0;
    if (bVar4) {
      tbc_call((const void *)tbc_fn_c0cf1, 0,0);
      if (bVar4 || cVar6 != cVar5) {
        uVar2 = 0x100;
      }
      else {
        uVar2 = 0xffff;
      }
    }
    else {
      uVar7 = tbc_call((const void *)tbc_fn_c0daa, 0xff,0);
      uVar2 = tbc_call((const void *)tbc_fn_c73b9, uVar7);
    }
  }
  else if ((iVar3 == -1) && (iVar1 < 0)) {
    uVar7 = tbc_call((const void *)tbc_fn_c0daa, 0xff,0);
    uVar2 = tbc_call((const void *)tbc_fn_c73b9, uVar7);
  }
  else {
    tbc_call((const void *)tbc_fn_c0daa, 0xff,0);
    uVar2 = tbc_call((const void *)tbc_fn_c0d1b, uVar7);
  }
  return uVar2;
}

/** @brief tbc_fn_c50ce @ c000:50ce (phys 0xC50CE, 0xC50CE..0xC522E, 352 B) */
void tbc_fn_c50ce(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)unaff_DS;
    (void)uVar5;
  iVar4 = (param_1 + 1) * 4;
  iVar3 = param_1 << 2;
  uVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar4 + -0x4328),*(uint16_t *)(uintptr_t)(iVar4 + -0x4326));
  *(uint16_t *)(uintptr_t)(iVar3 + -0x42b8) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + -0x42b6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar4 + -0x4318),*(uint16_t *)(uintptr_t)(iVar4 + -0x4316));
  *(uint16_t *)(uintptr_t)(iVar3 + -0x42a8) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + -0x42a6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar4 + -0x4308),*(uint16_t *)(uintptr_t)(iVar4 + -0x4306));
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4298) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4296) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar4 + -0x42f8),*(uint16_t *)(uintptr_t)(iVar4 + -0x42f6));
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4288) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4286) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar4 + -0x42e8),*(uint16_t *)(uintptr_t)(iVar4 + -0x42e6));
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4278) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4276) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar4 + -0x42d8),*(uint16_t *)(uintptr_t)(iVar4 + -0x42d6));
  *(uint16_t *)(uintptr_t)(iVar3 + -17000) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4266) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar4 + -0x42c8),*(uint16_t *)(uintptr_t)(iVar4 + -0x42c6));
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4258) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + -0x4256) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar1 = tbc_call((const void *)tbc_fn_c5019, *(uint16_t *)(uintptr_t)(iVar3 + -0x42a8),*(uint16_t *)(uintptr_t)(iVar3 + -0x42a6));
  *(uint16_t *)(uintptr_t)(param_1 * 2 + -0x4248) = uVar1;
  uVar2 = tbc_call((const void *)tbc_fn_c5019, *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4288),
                        *(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4286));
  *(uint16_t *)(uintptr_t)(param_1 * 2 + -0x4240) = uVar2;
  uVar2 = tbc_call((const void *)tbc_fn_c5019, *(uint16_t *)(uintptr_t)(param_1 * 4 + -17000),*(uint16_t *)(uintptr_t)(param_1 * 4 + -0x4266));
  *(uint16_t *)(uintptr_t)(param_1 * 2 + -0x4238) = uVar2;
  tbc_call((const void *)tbc_fn_c5435, uVar1);
  return;
}

/** @brief tbc_fn_c522f @ c000:522f (phys 0xC522F, 0xC522F..0xC529D, 111 B) */
void tbc_fn_c522f(uint16_t param_1,uint16_t param_2,int param_3)
{
    int iVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)iVar2;
    (void)iVar3;
    (void)unaff_DS;
    (void)uVar4;
    (void)uVar5;
    (void)iVar6;
  iVar6 = *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 2);
  uVar5 = 0;
  uVar4 = 7;
  tbc_call((const void *)tbc_fn_c0daa, param_3,param_3 >> 0xf);
  iVar1 = tbc_call((const void *)tbc_fn_c0e03, uVar4,uVar5);
  uVar5 = 0;
  uVar4 = 2;
  iVar2 = *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136);
  iVar3 = iVar2 >> 0xf;
  tbc_call((const void *)tbc_fn_c0e03, 0xd,0);
  tbc_call((const void *)tbc_fn_c0daa, iVar2,iVar3);
  iVar2 = tbc_call((const void *)tbc_fn_c0e03, uVar4,uVar5);
  uVar4 = tbc_call((const void *)tbc_fn_c5435, iVar6 + iVar1 + iVar2);
  *(uint16_t *)(uintptr_t)(0xc034) = uVar4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x26) = uVar4;
  return;
}

/** @brief tbc_fn_c529e @ c000:529e (phys 0xC529E, 0xC529E..0xC52C3, 38 B) */
int tbc_fn_c529e(void)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t uStack_a = 0;
    (void)iVar1;
    (void)iVar2;
    (void)uStack_a;
  iVar2 = 0;
  for (uStack_a = 0; uStack_a < 2; uStack_a = uStack_a + 1) {
    iVar1 = tbc_call((const void *)tbc_fn_c52c4);
    iVar2 = iVar2 + iVar1;
  }
  return iVar2 >> 1;
}

/** @brief tbc_fn_c52c4 @ c000:52c4 (phys 0xC52C4, 0xC52C4..0xC5324, 97 B) */
int tbc_fn_c52c4(void)
{
    bool bVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)bVar1;
    (void)iVar2;
    (void)unaff_DS;
    (void)uStack_a;
  uStack_a = 0;
  do {
    if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x1000) == 0) break;
    iVar2 = uStack_a + 1;
    bVar1 = uStack_a < 0x100;
    uStack_a = iVar2;
  } while (bVar1);
  if (uStack_a < 0x100) {
    iVar2 = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2c) >> 6 & 3) +
            (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2c) & 0xff) * 4;
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

/** @brief tbc_fn_c5325 @ c000:5325 (phys 0xC5325, 0xC5325..0xC537C, 88 B) */
int tbc_fn_c5325(int param_1,int param_2,int param_3)
{
    int iVar1 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
  iVar1 = (param_1 * -4) / 0x2b - (param_3 * (((param_2 * 3 + 0x1d4c >> 2) * 0xd) / 0x7d)) / 0x7d;
  if (iVar1 < 1) {
    iVar1 = 0;
  }
  else if (0xfe < iVar1) {
    iVar1 = 0xff;
  }
  return iVar1;
}

/** @brief tbc_fn_c537d @ c000:537d (phys 0xC537D, 0xC537D..0xC5390, 20 B) */
int tbc_fn_c537d(int param_1)
{
    (void)param_1;
  return (param_1 + -0x1de) * 7;
}

/** @brief tbc_fn_c5391 @ c000:5391 (phys 0xC5391, 0xC5391..0xC5434, 164 B) */
void tbc_fn_c5391(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t in_DX = 0;
    uint16_t extraout_DX = 0;
    uint16_t unaff_DS = 0;
    char cVar4 = 0;
    char cVar5 = 0;
    uint32_t uVar6 = 0;
    int iStack_e = 0;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)in_DX;
    (void)extraout_DX;
    (void)unaff_DS;
    (void)cVar4;
    (void)cVar5;
    (void)uVar6;
    (void)iStack_e;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *puVar1 = *puVar1 & 0xff8f;
  puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *puVar1 = *puVar1 & 0xff7f;
  if (*(int *)(uintptr_t)(0x108) == 0) {
    for (iStack_e = 0; iStack_e < 0x80; iStack_e = iStack_e + 1) {
    }
  }
  else {
    puVar1 = (uint16_t *)(uintptr_t)(0xb3fc);
    cVar5 = '\0';
    *puVar1 = *puVar1 & 0xff7f;
    cVar4 = (int)*puVar1 < 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
    uVar2 = tbc_call((const void *)tbc_fn_cabb0);
    do {
      uVar6 = tbc_call((const void *)tbc_fn_cabce, uVar2,in_DX);
      tbc_call((const void *)tbc_fn_c0cf1, uVar6);
    } while (cVar5 != cVar4);
    puVar1 = (uint16_t *)(uintptr_t)(0xb3fc);
    cVar5 = '\0';
    *puVar1 = *puVar1 | 0x80;
    cVar4 = (int)*puVar1 < 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
    uVar2 = extraout_DX;
    uVar3 = tbc_call((const void *)tbc_fn_cabb0);
    do {
      uVar6 = tbc_call((const void *)tbc_fn_cabce, uVar3,uVar2);
      tbc_call((const void *)tbc_fn_c0cf1, uVar6);
    } while (cVar5 != cVar4);
  }
  return;
}

/** @brief tbc_fn_c5435 @ c000:5435 (phys 0xC5435, 0xC5435..0xC54AF, 123 B) */
uint16_t tbc_fn_c5435(uint16_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  *(int *)(uintptr_t)(0xbdde) = *(int *)(uintptr_t)(0xbdde) + 1;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xbddc) * 2 + -0x41fe) = param_1;
  tbc_call((const void *)tbc_FUN_c000_1951, 0xbde0,unaff_DS);
  *(int *)(uintptr_t)(0xbddc) = *(int *)(uintptr_t)(0xbddc) + 1;
  if (*(int *)(uintptr_t)(0xbddc) == 0x10) {
    *(uint16_t *)(uintptr_t)(0xbddc) = 0;
  }
  if (0xff < param_1) {
    if ((*(int *)(uintptr_t)(0x10a) == 0) && (*(int *)(uintptr_t)(0xccea) != 0)) {
      tbc_call((const void *)tbc_fn_c2ac0, 0x12);
    }
    if ((int)(uintptr_t)param_1 < 0) {
      param_1 = 0;
    }
    else {
      param_1 = 0xff;
    }
  }
  return param_1;
}

/** @brief tbc_fn_c54b1 @ c000:54b1 (phys 0xC54B1, 0xC54B1..0xC54F9, 73 B) */
int tbc_fn_c54b1(int param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = 4;
  }
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 4;
  }
  if (iVar2 + param_1 < 8) {
    iVar2 = 0;
  }
  else {
    iVar2 = 0xc;
  }
  return (param_1 + iVar1 >> 1) + iVar2;
}

/** @brief tbc_fn_c54fa @ c000:54fa (phys 0xC54FA, 0xC54FA..0xC5580, 134 B) */
void tbc_fn_c54fa(int param_1,uint16_t param_2)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = 4;
  }
  if (param_1 + iVar1 < 8) {
    if (*(int *)(uintptr_t)(0x5d62) == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = 4;
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + (param_1 + iVar1) * 8 + 0x7000) = param_2;
  }
  else {
    if (*(int *)(uintptr_t)(0x5d62) == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = 4;
    }
    *(uint16_t *)(uintptr_t)(((param_1 + iVar1) * 4 + 0x60) * 2 + (int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7000) =
         param_2;
  }
  return;
}

/** @brief tbc_fn_c5581 @ c000:5581 (phys 0xC5581, 0xC5581..0xC5623, 163 B) */
uint16_t tbc_fn_c5581(uint16_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)unaff_DS;
    (void)uVar4;
    (void)uVar5;
    (void)stack0x0000;
  tbc_call((const void *)tbc_fn_c54fa, param_1);
  for (iVar3 = 0; uVar4 = iVar3 == 3, iVar3 < 3; iVar3 = iVar3 + 1) {
    uVar5 = 0;
    uVar1 = 0;
    tbc_call((const void *)tbc_fn_c54b1, param_1);
    tbc_call((const void *)tbc_timebase_program_and_gate, *(uint16_t *)(uintptr_t)(0x734));
    uVar4 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x12);
    tbc_call((const void *)tbc_fn_c0cf1, uVar1,uVar5);
    if (!(bool)uVar4) break;
    *(int *)(uintptr_t)(0xbccc) = *(int *)(uintptr_t)(0xbccc) + 1;
  }
  tbc_call((const void *)tbc_fn_c0cf1, 0,0);
  if ((bool)uVar4) {
    uVar1 = 0;
  }
  else {
    iVar3 = *(int *)(uintptr_t)(0x734) + -5;
    iVar2 = iVar3 >> 0xf;
    uVar5 = 0;
    uVar1 = 0x3d09;
    tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0x73a),*(uint16_t *)(uintptr_t)(0x73c));
    tbc_call((const void *)tbc_fn_c0daa, uVar1,uVar5);
    uVar1 = tbc_call((const void *)tbc_fn_c0f10, iVar3,iVar2);
  }
  return uVar1;
}

/** @brief tbc_fn_c5624 @ c000:5624 (phys 0xC5624, 0xC5624..0xC56CE, 171 B) */
uint16_t tbc_fn_c5624(uint16_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
    (void)uVar3;
    (void)uVar4;
    (void)stack0x0000;
  tbc_call((const void *)tbc_fn_c54fa, param_1);
  for (iVar2 = 0; uVar3 = iVar2 == 3, iVar2 < 3; iVar2 = iVar2 + 1) {
    uVar4 = 0;
    uVar1 = 0;
    tbc_call((const void *)tbc_fn_c54b1, param_1);
    tbc_call((const void *)tbc_timebase_program_and_gate, *(uint16_t *)(uintptr_t)(0x734));
    uVar3 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x12);
    tbc_call((const void *)tbc_fn_c0cf1, uVar1,uVar4);
    if (!(bool)uVar3) break;
    *(int *)(uintptr_t)(0xbccc) = *(int *)(uintptr_t)(0xbccc) + 1;
  }
  tbc_call((const void *)tbc_fn_c0cf1, 0,0);
  if ((bool)uVar3) {
    uVar1 = 0;
  }
  else {
    tbc_call((const void *)tbc_fn_c0dea, 0xd - *(int *)(uintptr_t)(0x734),0xd - *(int *)(uintptr_t)(0x734) >> 0xf);
    uVar1 = tbc_call((const void *)tbc_fn_c2f91, *(uint16_t *)(uintptr_t)(0x734));
  }
  return uVar1;
}

/** @brief tbc_fn_c56cf @ c000:56cf (phys 0xC56CF, 0xC56CF..0xC5A60, 914 B) */
void tbc_fn_c56cf(void)
{
    uint16_t * puVar1 = 0;
    int * piVar2 = 0;
    uint16_t uVar3 = 0;
    bool bVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    int iVar9 = 0;
    int iVar10 = 0;
    uint16_t unaff_DS = 0;
    bool bVar11 = 0;
    uint8_t uVar12 = 0;
    uint8_t bVar13 = 0;
    char cVar14 = 0;
    uint8_t bVar15 = 0;
    char cVar16 = 0;
    uint32_t uVar17 = 0;
    uint32_t uVar18 = 0;
    uint16_t uVar19 = 0;
    uint8_t auStack_3c [2] = {0};
    int iStack_32 = 0;
    uint16_t uStack_2e = 0;
    int iStack_26 = 0;
    int iStack_1e = 0;
    int iStack_1c = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_e = 0;
    uint8_t stack0x0000 = 0;
    uint8_t stack0xffc2 = 0;
    (void)puVar1;
    (void)piVar2;
    (void)uVar3;
    (void)bVar4;
    (void)uVar5;
    (void)iVar6;
    (void)uVar7;
    (void)uVar8;
    (void)iVar9;
    (void)iVar10;
    (void)unaff_DS;
    (void)bVar11;
    (void)uVar12;
    (void)bVar13;
    (void)cVar14;
    (void)bVar15;
    (void)cVar16;
    (void)uVar17;
    (void)uVar18;
    (void)uVar19;
    (void)auStack_3c;
    (void)iStack_32;
    (void)uStack_2e;
    (void)iStack_26;
    (void)iStack_1e;
    (void)iStack_1c;
    (void)uStack_12;
    (void)uStack_e;
    (void)stack0x0000;
    (void)stack0xffc2;
  bVar4 = false;
  if (0 < *(int *)(uintptr_t)(0x72e)) {
    tbc_call((const void *)tbc_fn_c5af5);
  }
  bVar15 = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x590);
  uVar8 = (uint16_t)(uintptr_t)bVar15;
  uVar18 = *(uint32_t *)(uintptr_t)(((int)(uintptr_t)uVar8 >> 1) * 4 + -0x463a);
  bVar11 = uVar8 == 0;
  tbc_call((const void *)tbc_fn_c0cf1, 0);
  if (!bVar11) {
    uVar3 = *(uint16_t *)(uintptr_t)(uVar8 * 2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 4);
    uStack_e = uVar3 >> 8;
    tbc_call((const void *)tbc_fn_d167b);
    uVar19 = 0;
    uVar17 = tbc_call((const void *)tbc_fn_c5581, uVar8 << 1);
    uVar5 = (uint16_t)(uintptr_t)uVar17;
    bVar11 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x40);
    tbc_call((const void *)tbc_fn_c0cf1, uVar19);
    if (bVar11) {
      if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar18 + (bVar15 & 1) * 0x94 + 0x2a66) & 0x100) != 0) {
        tbc_call((const void *)tbc_fn_c5a61, uVar5);
      }
    }
    else {
      if (*(char *)(uintptr_t)(uVar8 + 0x84e) < '\x10') {
        *(char *)(uintptr_t)(uVar8 + 0x84e) = *(char *)(uintptr_t)(uVar8 + 0x84e) + '\x01';
      }
      iVar6 = (int)*(char *)(uintptr_t)(uVar8 + 0x84e);
      iVar10 = uVar8 * 4;
      tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar10 + 0x73e),*(uint16_t *)(uintptr_t)(iVar10 + 0x740));
      uVar18 = tbc_call((const void *)tbc_fn_c0d1b, iVar6);
      iVar9 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar18 >> 0x10);
      puVar1 = (uint16_t *)(uintptr_t)(iVar10 + 0x73e);
      uVar7 = *puVar1;
      *puVar1 = *puVar1 + (uint16_t)(uintptr_t)uVar18;
      piVar2 = (int *)(uintptr_t)(iVar10 + 0x740);
      uVar7 = (uint16_t)(uintptr_t)CARRY2(uVar7,(uint16_t)(uintptr_t)uVar18);
      iVar6 = *piVar2 + iVar9;
      bVar15 = SCARRY2(*piVar2,iVar9) != SCARRY2(iVar6,uVar7);
      *piVar2 = iVar6 + uVar7;
      bVar13 = *piVar2 < 0;
      uVar12 = *piVar2 == 0;
      uVar19 = 0;
      uVar18 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(iVar10 + 0x73e),*(uint16_t *)(uintptr_t)(iVar10 + 0x740));
      iVar6 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar18 >> 0x10);
      iStack_32 = (int)(uintptr_t)uVar18;
      tbc_call((const void *)tbc_fn_c0cf1, uVar19);
      if (!(bool)uVar12 && bVar15 == bVar13) {
        iVar10 = -iVar6;
        bVar11 = iStack_32 != 0;
        iStack_32 = -iStack_32;
        bVar15 = SBORROW2(iVar10,(uint16_t)(uintptr_t)bVar11);
        iVar9 = -(uint16_t)(uintptr_t)bVar11;
        bVar13 = iVar10 + iVar9 < 0;
        uVar12 = iVar9 == iVar6;
      }
      uVar19 = 0;
      uVar18 = tbc_call((const void *)tbc_fn_c0e1c, uVar17);
      iVar6 = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar18 >> 0x10);
      tbc_call((const void *)tbc_fn_c0cf1, uVar19);
      if (!(bool)uVar12 && bVar15 == bVar13) {
        iVar10 = -iVar6;
        uVar7 = (uint16_t)(uintptr_t)((int)(uintptr_t)uVar18 != 0);
        bVar15 = SBORROW2(iVar10,uVar7);
        iVar9 = -uVar7;
        bVar13 = iVar10 + iVar9 < 0;
        uVar12 = iVar9 == iVar6;
      }
      tbc_call((const void *)tbc_fn_c0cf1, iStack_32);
      if (bVar15 == bVar13) {
        uVar18 = tbc_call((const void *)tbc_fn_c0e1c, uVar5);
      }
      else {
        bVar15 = bVar15 & 1;
        bVar13 = 0;
        uVar12 = uVar8 == 0;
        uVar18 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(uVar8 * 4 + 0x73e));
      }
      iStack_1c = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar18 >> 0x10);
      iStack_1e = (int)(uintptr_t)uVar18;
      tbc_call((const void *)tbc_fn_c0cf1, 0);
      if (!(bool)uVar12 && bVar15 == bVar13) {
        bVar15 = SBORROW2(-iStack_1c,(uint16_t)(uintptr_t)(iStack_1e != 0));
        iVar6 = -iStack_1c - (uint16_t)(uintptr_t)(iStack_1e != 0);
        uVar18 = CONCAT22(iVar6,-iStack_1e);
        bVar13 = iVar6 < 0;
      }
      tbc_call((const void *)tbc_fn_c0cf1, 0);
      if (bVar15 != bVar13) {
        tbc_call((const void *)tbc_fn_c0cf1, 1000);
        if (bVar15 != bVar13) {
          bVar15 = 0;
          bVar13 = *(int *)(uintptr_t)(0xcce8) < 0;
          if ((*(int *)(uintptr_t)(0xcce8) == 0) || (tbc_call((const void *)tbc_fn_c0cf1, 4000), bVar15 != bVar13)) {
            bVar4 = true;
            uStack_2e = uVar5;
          }
        }
        tbc_call((const void *)tbc_fn_c0cf1, 100);
        if (bVar15 != bVar13) {
          uVar18 = 100;
        }
        uVar7 = uVar3 & 0xff;
        uVar18 = tbc_call((const void *)tbc_fn_c0cd3, uVar18);
        iStack_26 = tbc_call((const void *)tbc_fn_c739f, uVar18);
        cVar16 = SCARRY2((int)(uintptr_t)&stack0xffc2,2);
        cVar14 = (int)(uintptr_t)auStack_3c < 0;
        uVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x3c);
        tbc_call((const void *)tbc_fn_c0cf1, 0xff);
        if (cVar16 != cVar14) {
          iStack_26 = 0xff;
        }
        tbc_call((const void *)tbc_fn_c0cf1, 0);
        TBC_HI8(uStack_12) = (uint8_t)(uVar3 >> 8);
        if ((bool)uVar12 || cVar16 != cVar14) {
          iStack_26 = uVar7 + iStack_26;
          if (iStack_26 < 0x100) {
            uStack_12 = CONCAT11(TBC_HI8(uStack_12),(char)iStack_26);
          }
          else {
            do {
              if (uStack_e == 0xff) {
                iStack_26 = 0xff;
                break;
              }
              iStack_26 = iStack_26 + -0x40;
              uStack_e = uStack_e + 1;
            } while (0xbf < iStack_26);
            uStack_12 = CONCAT11((char)uStack_e,(char)iStack_26);
          }
        }
        else {
          iStack_26 = uVar7 - iStack_26;
          if (iStack_26 < 0) {
            do {
              if (uStack_e == 0) {
                iStack_26 = 0;
                break;
              }
              iStack_26 = iStack_26 + 0x40;
              uStack_e = uStack_e - 1;
            } while (iStack_26 < 0x40);
            uStack_12 = CONCAT11((uint8_t)uStack_e,(char)iStack_26);
          }
          else {
            uStack_12 = CONCAT11(TBC_HI8(uStack_12),(char)iStack_26);
          }
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + uVar8 * 2 + 4) = uStack_12;
        tbc_call((const void *)tbc_fn_c54fa, uVar8 << 1);
        tbc_call((const void *)tbc_fn_d16bd);
      }
    }
  }
  if (bVar4) {
    tbc_call((const void *)tbc_fn_c5a61, uStack_2e);
  }
  *(int *)(uintptr_t)(0x58c) = *(int *)(uintptr_t)(0x58c) + 1;
  if (*(int *)(uintptr_t)(0x58e) <= *(int *)(uintptr_t)(0x58c)) {
    *(uint16_t *)(uintptr_t)(0x58c) = 0;
  }
  return;
}

/** @brief tbc_fn_c5a61 @ c000:5a61 (phys 0xC5A61, 0xC5A61..0xC5AF4, 148 B) */
void tbc_fn_c5a61(uint16_t param_1,uint16_t param_2)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    char cVar2 = 0;
    char cVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)unaff_DS;
    (void)cVar2;
    (void)cVar3;
    (void)uVar4;
    (void)uVar5;
  cVar3 = '\0';
  cVar2 = *(int *)(uintptr_t)(0x5d6) < 0;
  if (*(int *)(uintptr_t)(0x5d6) == 0) {
    uVar5 = 0x4786;
    uVar4 = 0x8c00;
    tbc_call((const void *)tbc_fn_cabb0, 0x8c00,0x4786);
    tbc_call((const void *)tbc_fn_c0cf1, uVar4,uVar5);
    if (cVar3 != cVar2) {
      *(uint16_t *)(uintptr_t)(0x5d6) = 1;
    }
  }
  if (*(int *)(uintptr_t)(0x5d6) == 1) {
    if (*(int *)(uintptr_t)(0x72e) == 0) {
      *(uint16_t *)(uintptr_t)(0x72e) = 1;
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x5d8) = 1;
      iVar1 = *(int *)(uintptr_t)(0x58c);
      *(uint16_t *)(uintptr_t)(iVar1 * 4 + 0x61c) = param_1;
      *(uint16_t *)(uintptr_t)(iVar1 * 4 + 0x61e) = param_2;
      *(uint16_t *)(uintptr_t)(0x72c) = *(uint16_t *)(uintptr_t)(0x58c);
      tbc_call((const void *)tbc_fn_c5af5);
    }
    else {
      if (*(char *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x5d8) == '\0') {
        *(int *)(uintptr_t)(0x72e) = *(int *)(uintptr_t)(0x72e) + 1;
        *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x5d8) = 1;
      }
      iVar1 = *(int *)(uintptr_t)(0x58c);
      *(uint16_t *)(uintptr_t)(iVar1 * 4 + 0x61c) = param_1;
      *(uint16_t *)(uintptr_t)(iVar1 * 4 + 0x61e) = param_2;
    }
  }
  return;
}

/** @brief tbc_fn_c5af5 @ c000:5af5 (phys 0xC5AF5, 0xC5AF5..0xC5BA7, 179 B) */
void tbc_fn_c5af5(void)
{
    uint16_t extraout_DX = 0;
    uint16_t unaff_DS = 0;
    char in_SF = 0;
    char in_OF = 0;
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    (void)extraout_DX;
    (void)unaff_DS;
    (void)in_SF;
    (void)in_OF;
    (void)uVar1;
    (void)uVar2;
  uVar2 = 0xf;
  uVar1 = 0x4240;
  tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0x730),*(uint16_t *)(uintptr_t)(0x732));
  tbc_call((const void *)tbc_fn_c0cf1, uVar1,uVar2);
  if (in_OF != in_SF) {
    while (*(char *)(uintptr_t)(*(int *)(uintptr_t)(0x72c) + 0x5d8) == '\0') {
      *(int *)(uintptr_t)(0x72c) = *(int *)(uintptr_t)(0x72c) + 1;
      if (*(int *)(uintptr_t)(0x72c) == *(int *)(uintptr_t)(0x58e)) {
        *(uint16_t *)(uintptr_t)(0x72c) = 0;
      }
    }
    tbc_call((const void *)tbc_fn_c0e2b, 0,0);
    tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
    *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x72c) + 0x5d8) = 0;
    *(int *)(uintptr_t)(0x72e) = *(int *)(uintptr_t)(0x72e) + -1;
    uVar1 = extraout_DX;
    uVar2 = tbc_call((const void *)tbc_fn_cabb0);
    *(uint16_t *)(uintptr_t)(0x730) = uVar2;
    *(uint16_t *)(uintptr_t)(0x732) = uVar1;
  }
  return;
}

