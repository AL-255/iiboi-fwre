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
 *          - Coarse Frequency DAC (8-bit,  PCS0+0x26, 0x00..0xFF, U1220)
 *          - Fine Frequency DAC   (12-bit, PCS0+0x24, 0x000..0xFFF, U1121)
 *          - Temperature Comp DAC (8-bit,  PCS0+0x36, default 0xB4, U1220)
 *          - Trigger Delay Adj DAC(12-bit, PCS0+0x2C, centered 0x800, U1120)
 *     2. Slow Programmable Delay Generator (U1250) serial/LUT pipeline:
 *          - 3 shadow registers selected by STROBE_CTRL (0x3001C) bits [9:8]
 *            (parallel load via 0x3002E, MSB-first serial R/W via 0x30048):
 *              0 = Dot Delay (48-bit), 1 = Initial Dot Delay (48-bit),
 *              2 = Holdoff (24-bit; low 6 bits + Variable Holdoff DAC in 0x30028).
 *          - Active counters: 48-bit pdg_cnt40 (0x30040), 24-bit pdg_cnt42 (0x30042),
 *            24-bit pdg_cnt44 (0x30044), loaded from shadows by writing 0x30046
 *            (0x30028 also loads pdg_cnt40 from Initial Dot Delay shadow).
 *          - 4x8-bit serial/parallel pipeline readback at 0x3004A (bits [4:1] data,
 *            bit 5/6 = active-low TC for pdg_cnt42/pdg_cnt44).
 *     3. 256-entry Ramp Linearization / Correction LUTs indexed by (pdg_cnt40 >> 10) & 0xFF:
 *          - 256x8 Slope LUT (U1150/U1151) written via PCS0+0x18
 *          - 256x12 Position LUT (U950/U951/U1050) written via PCS0+0x1E
 *          - Writing PCS0+0x40 with ctrl[2:0]==7 adds Dot Delay shadow to pdg_cnt40;
 *            ctrl[1:0]==3 latches LUT outputs into pipe_latch[1..3] & clocks EXT Timer 0.
 *     4. U841 8:1 Analog Mux (0x3001C[6:4]) + U750 10-bit Calibration ADC:
 *          - Channels: 0=VCO Temp, 1=DADJ, 2=ANSLOP, 3=ANDLY, 4=TRIG_LVL, 5=MVCO, 6=VCO_FINE.
 *          - Read 0x3002E triggers conversion & resets read phase; poll 0x30010[12]
 *            (ADC_BUSY); read 0x3002C twice: 1st=[7:0]=adc[9:2], 2nd=[7:6]=adc[1:0].
 *     5. Dual EXT-mode 80186 Timers (Timer 0 & Timer 1) + 8-bit hardware prescalers:
 *          - Prescalers read at 0x30024 (Timer 0, cleared on T0CNT write) and
 *            0x30026 (Timer 1, cleared on T1CNT write).
 *          - Mode 1 (0x30022 bit 1=0): 1 MHz ref clocks EXT Timer 1; while T1 gate
 *            (RIU=1) is open, (T0CNT<<8)|tmr0_prescale counts VCO ticks.
 *          - Mode 2 (0x3001C[15:14]!=0): Strobe / Ref Clocks (T2341, 0x2F040 selects
 *            1 MHz vs 100 kHz) clock EXT Timer 0; while T0 gate is open, either
 *            (T1CNT<<8)|tmr1_prescale counts VCO ticks (calibration) or ACQM/ACQM2
 *            Flash ADCs are pulsed at dot norm_t = T0CNT / T0CMPB (live acquisition).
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
 * @brief Read the U750 10-bit Calibration / Strobe Sense ADC via PCS0+0x2E / PCS0+0x2C
 *
 * Caller selects the U841 8:1 analog mux channel in STROBE_CTRL (0x3001C) bits [6:4]
 * (0=VCO Temp, 1=DADJ, 2=ANSLOP, 3=ANDLY, 4=TRIG_LVL, 5=MVCO, 6=VCO_FINE) and reads
 * PCS0+0x2E (0x3002E) to trigger a conversion and reset the two-read phase to 0.
 * After waiting 1 ms and polling PCS0+0x10 bit 12 (ADC_BUSY) until clear, two
 * consecutive reads of PCS0+0x2C return:
 *   1st read (phase 0): bits [7:0] = adc[9:2]
 *   2nd read (phase 1): bits [7:6] = adc[1:0]
 * Combined 10-bit value: ((r1 & 0x00FFU) << 2) | ((r2 >> 6) & 0x0003U).
 */
uint16_t cal_adc_read(void)
{
    delay_ms(1);
    while ((g_pcs0->exec_ctrl_sts & EXEC_CTRL_ADC_BUSY) != 0) {
    }
    uint16_t msb = g_pcs0->ramp_dac_adc;
    uint16_t lsb = g_pcs0->ramp_dac_adc;
    return ((msb & 0x00FFU) << 2) | ((lsb >> 6) & 0x0003U);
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

/** @brief cal_vco_fine_converge_impl @ c000:1d93 (phys 0xC1D93, 0xC1D93..0xC2088, 758 B) */
uint16_t cal_vco_fine_converge_impl(void)
{
    int idx = 0;
    uint16_t val = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)idx;
    (void)val;
    (void)idx_1;
    (void)seg_ds;
    (void)flag;
    (void)ch;
    (void)ch_1;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)slot_1;
    (void)slot;
  *(int *)(uintptr_t)(0xcd3c) = *(int *)(uintptr_t)(0xcd3c) + 1;
  val_3 = 0;
  val_2 = 4;
  tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e38),
                *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e36));
  val_1 = tbc_call((const void *)crt_lower_math32_c0dea, val_2,val_3);
  idx_1 = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  slot_1 = (uint16_t)(uintptr_t)val_1;
  val = *(uint16_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xc030) >> 8) * 2 + -0x32e6);
  if (idx_1 == 0) {
    if (slot_1 <= val) {
      return 1;
    }
    if (*(int *)(uintptr_t)(0xcce8) == 0) {
      if (slot_1 < 0xa01) {
        *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
      }
      else if (slot_1 < 0x6401) {
        tbc_call((const void *)tb_vco_ramp_cal_c2089);
      }
      else {
        tbc_call((const void *)tb_vco_ramp_cal_c20a7);
        slot_1 = 0x6400;
      }
    }
    else if (slot_1 < 0x2801) {
      *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
    }
    else {
      tbc_call((const void *)tb_vco_ramp_cal_c2089);
    }
    val = slot_1 / val + 1 >> 1;
  }
  else {
    ch_1 = SBORROW2(idx_1,-1);
    idx = idx_1 + 1;
    if (idx_1 == -1) {
      ch_1 = false;
      if (slot_1 != 0) {
        slot = -slot_1;
        if (slot < val || -val == slot_1) {
          return 1;
        }
        if (*(int *)(uintptr_t)(0xcce8) == 0) {
          if (slot < 0xa01) {
            *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
          }
          else if (slot < 0x6401) {
            tbc_call((const void *)tb_vco_ramp_cal_c2089);
          }
          else {
            tbc_call((const void *)tb_vco_ramp_cal_c20a7);
            slot = 0x6400;
          }
        }
        else if (slot < 0x2801) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)tb_vco_ramp_cal_c2089);
        }
        val = -(slot / val + 1 >> 1);
        goto lbl;
      }
      idx = 0;
    }
    ch = idx < 0;
    tbc_call((const void *)crt_noop_stub, 0,0);
    if (ch_1 == ch) {
      ch = '\0';
      ch_1 = *(int *)(uintptr_t)(0xcce8) < 0;
      flag = *(int *)(uintptr_t)(0xcce8) == 0;
      if (flag) {
        tbc_call((const void *)crt_noop_stub, 0xf600,0xffff);
        if (flag || ch != ch_1) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)crt_noop_stub, 0x9c00,0xffff);
          if (flag || ch != ch_1) {
            tbc_call((const void *)tb_vco_ramp_cal_c2089);
          }
          else {
            tbc_call((const void *)tb_vco_ramp_cal_c20a7);
            val_1 = 0xffff9c00;
          }
        }
      }
      else {
        tbc_call((const void *)crt_noop_stub, 0xd800,0xffff);
        if (flag || ch != ch_1) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)crt_noop_stub, 0x7000,0xfffe);
          if (flag || ch != ch_1) {
            tbc_call((const void *)tb_vco_ramp_cal_c2089);
          }
          else {
            tbc_call((const void *)tb_vco_ramp_cal_c20a7);
            val_1 = 0xfffe7000;
          }
        }
      }
    }
    else {
      ch = '\0';
      ch_1 = *(int *)(uintptr_t)(0xcce8) < 0;
      if (*(int *)(uintptr_t)(0xcce8) == 0) {
        tbc_call((const void *)crt_noop_stub, 0xa00,0);
        if (ch == ch_1) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)crt_noop_stub, 0x6400,0);
          if (ch == ch_1) {
            tbc_call((const void *)tb_vco_ramp_cal_c2089);
          }
          else {
            tbc_call((const void *)tb_vco_ramp_cal_c20a7);
            val_1 = 0x6400;
          }
        }
      }
      else {
        tbc_call((const void *)crt_noop_stub, 0x2800,0);
        if (ch == ch_1) {
          *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
        }
        else {
          tbc_call((const void *)crt_noop_stub, 0x9000,1);
          if (ch == ch_1) {
            tbc_call((const void *)tb_vco_ramp_cal_c2089);
          }
          else {
            tbc_call((const void *)tb_vco_ramp_cal_c20a7);
            val_1 = 0x19000;
          }
        }
      }
      tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
    }
    idx_1 = tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
    val = idx_1 + -1 >> 1;
  }
lbl:
  *(int *)(uintptr_t)(0xc030) = *(int *)(uintptr_t)(0xc030) + val;
  if ((*(int *)(uintptr_t)(0xc030) < 0x1000) && (0xff < *(int *)(uintptr_t)(0xc030))) {
    val_2 = *(uint16_t *)(uintptr_t)(0xc030);
    *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6ce) * 2 + -0x3d98) = val_2;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = val_2;
    *(int *)(uintptr_t)(0xc6ce) = *(int *)(uintptr_t)(0xc6ce) + 1;
    if (*(int *)(uintptr_t)(0xc6ce) == 0x10) {
      *(uint16_t *)(uintptr_t)(0xc6ce) = 0;
    }
    *(int *)(uintptr_t)(0xcd3e) = *(int *)(uintptr_t)(0xcd3e) + 1;
    val_2 = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xc030) = 0x87f;
    *(int *)(uintptr_t)(0xcd42) = *(int *)(uintptr_t)(0xcd42) + 1;
    val_2 = tbc_call((const void *)tb_cal_state_c4f34);
  }
  return val_2;
}

/** @brief tb_vco_ramp_cal_c2089 @ c000:2089 (phys 0xC2089, 0xC2089..0xC20A6, 30 B) */
void tb_vco_ramp_cal_c2089(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(int *)(uintptr_t)(0xcd3a) = *(int *)(uintptr_t)(0xcd3a) + 1;
  if (*(int *)(uintptr_t)(0xcd3a) == 3) {
    *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
    tbc_call((const void *)tb_strobe_delay_c2ac0, 0x10);
  }
  return;
}

/** @brief tb_vco_ramp_cal_c20a7 @ c000:20a7 (phys 0xC20A7, 0xC20A7..0xC20B9, 19 B) */
void tb_vco_ramp_cal_c20a7(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xcd3a) = 0;
  tbc_call((const void *)tb_strobe_delay_c2ac0, 0x75);
  return;
}

/** @brief cal_ramp_linearity_sweep_impl @ c000:20ba (phys 0xC20BA, 0xC20BA..0xC2746, 1677 B) */
uint16_t cal_ramp_linearity_sweep_impl(int arg0,int arg1,uint16_t arg2)
{
    uint16_t val = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    uint16_t val_7 = 0;
    uint16_t ret_dx = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    int idx_3 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    bool flag_1 = 0;
    uint8_t val_2 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_3 = 0;
    uint16_t slot_9 = 0;
    uint32_t slot_8 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)val_4;
    (void)val_5;
    (void)val_6;
    (void)val_7;
    (void)ret_dx;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)idx_3;
    (void)val_1;
    (void)seg_ds;
    (void)flag;
    (void)flag_1;
    (void)val_2;
    (void)ch;
    (void)ch_1;
    (void)val_3;
    (void)slot_9;
    (void)slot_8;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_12;
    (void)slot_11;
    (void)slot_10;
    (void)sp_slot;
  *(int *)(uintptr_t)(0xcd40) = *(int *)(uintptr_t)(0xcd40) + 1;
  idx_2 = 0xd - arg0;
  val = *(uint16_t *)(uintptr_t)(0xc032);
  val_4 = *(uint16_t *)(uintptr_t)(0xc030);
  val_5 = *(uint16_t *)(uintptr_t)(0x118);
  TBC_HI16(slot_8) = idx_2 >> 0xf;
  slot_9 = 0x20ee;
  TBC_LO16(slot_8) = idx_2;
  tbc_call((const void *)crt_lower_math32_c0e03);
  *(int *)(uintptr_t)(0x118) = *(int *)(uintptr_t)(0x118) + 0x30d;
  TBC_HI16(slot_8) = *(uint16_t *)(uintptr_t)(0xcbd6);
  TBC_LO16(slot_8) = 0xc0cb;
  val_6 = tbc_call((const void *)tb_holdoff_trig_c537d);
  if (arg1 == 0) {
    TBC_HI16(slot_8) = *(uint16_t *)(uintptr_t)(0xc034);
    slot_9 = 0xc4c7;
    TBC_LO16(slot_8) = val_6;
    idx_3 = tbc_call((const void *)tb_holdoff_trig_c5325);
    TBC_HI16(slot_8) = *(uint16_t *)(uintptr_t)(0xc034);
    slot_9 = 0xc4c7;
    TBC_LO16(slot_8) = val_6;
    idx = tbc_call((const void *)tb_holdoff_trig_c5325);
    slot_10 = (uint16_t)(uintptr_t)(idx_3 + idx) >> 1;
  }
  else {
    slot_10 = arg2;
  }
  if (*(int *)(uintptr_t)(0x10a) != 0) {
    slot_11 = 0;
    slot = 0;
    idx_3 = 4 - idx_2;
    TBC_HI16(slot_8) = 0;
    TBC_LO16(slot_8) = 0;
    slot_9 = slot_10;
    slot_7 = tbc_call((const void *)tb_cal_state_c2867, arg0);
    flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
    slot_9 = 0x2190;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    if (flag_1) goto lbl;
    for (idx = 0; idx < 0x10; idx = idx + 1) {
      slot_11 = slot_11 + 0x100;
      if (0xfff < slot_11) {
        slot_11 = 0xfff;
      }
      TBC_HI16(slot_8) = 0;
      TBC_LO16(slot_8) = 0;
      slot_9 = slot_10;
      val_7 = tbc_call((const void *)tb_cal_state_c2867, arg0);
      flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
      slot_9 = 0x21e7;
      tbc_call((const void *)crt_lower_math32_c0e2b);
      if (flag_1) goto lbl;
      if (idx_3 < 0) {
        TBC_HI16(slot_8) = -idx_3 >> 0xf;
        slot_9 = slot_7;
        TBC_LO16(slot_8) = -idx_3;
        tbc_call((const void *)crt_lower_math32_c0e1c);
        slot_9 = 0x222f;
        slot_1 = tbc_call((const void *)crt_lower_math32_c0dea);
      }
      else {
        TBC_HI16(slot_8) = idx_3 >> 0xf;
        slot_9 = slot_7;
        TBC_LO16(slot_8) = idx_3;
        tbc_call((const void *)crt_lower_math32_c0e1c);
        slot_9 = 0x220b;
        slot_1 = tbc_call((const void *)crt_lower_math32_c0f10);
      }
      if (slot_1 == 0) {
        slot_1 = 1;
      }
      *(int *)(uintptr_t)(idx * 2 + -0x32e6) = slot_1;
      slot = slot + slot_1;
      slot_7 = val_7;
    }
    idx_3 = 0;
    for (slot_1 = 0; slot_1 < 0x100; slot_1 = slot_1 + 0x100) {
      slot = slot - *(int *)(uintptr_t)(idx_3 * 2 + -0x32e6);
      idx_3 = idx_3 + 1;
    }
    idx = slot >> 1;
    slot = 0;
    do {
      idx_1 = idx_3;
      slot = slot + *(int *)(uintptr_t)(idx_1 * 2 + -0x32e6);
      if (idx <= slot) break;
      idx_3 = idx_1 + 1;
    } while (idx_1 + 1 < 0x10);
    *(int *)(uintptr_t)(0xcd44) =
         idx_1 * 0x100 +
         ((idx - (slot - *(int *)(uintptr_t)(idx_1 * 2 + -0x32e6))) * 0x100) /
         *(int *)(uintptr_t)(idx_1 * 2 + -0x32e6);
  }
  TBC_HI16(slot_8) = 0;
  TBC_LO16(slot_8) = 0;
  slot_9 = slot_10 - 4;
  val_3 = tbc_call((const void *)tb_cal_state_c2867, arg0);
  flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
  slot_9 = 0x2301;
  tbc_call((const void *)crt_lower_math32_c0e2b);
  if (!flag_1) {
    TBC_HI16(slot_8) = 0;
    TBC_LO16(slot_8) = 0;
    slot_9 = slot_10 + 4;
    tbc_call((const void *)tb_cal_state_c2867, arg0);
    flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
    slot_9 = 0x232b;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    if (!flag_1) {
      TBC_HI16(slot_8) = 0;
      TBC_LO16(slot_8) = 3;
      slot_9 = (uint16_t)(uintptr_t)val_3;
      tbc_call((const void *)crt_lower_math32_c0e1c);
      slot_9 = 0x234a;
      slot_5 = tbc_call((const void *)crt_lower_math32_c0f10);
      val_7 = 0x708 >> ((uint8_t)idx_2 & 0x1f);
      if ((int)(uintptr_t)slot_5 < (int)(uintptr_t)val_7) {
        slot_5 = val_7;
      }
      slot_10 = slot_10 - 4;
      idx_3 = 0;
      do {
        slot_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
        slot_7 = (uint16_t)(uintptr_t)val_3;
        TBC_HI16(slot_8) = slot_5;
        TBC_LO16(slot_8) = slot_6;
        slot_9 = 0xc0cb;
        tbc_call((const void *)crt_lower_math32_c0e1c);
        slot_9 = 0xc0cb;
        TBC_LO16(slot_8) = ret_dx;
        slot_2 = tbc_call((const void *)acq_acq_sweep_c73b9);
        if (slot_2 == 0) goto lbl_2;
        idx_3 = idx_3 + 1;
        if (idx_3 == 8) {
          slot_12 = 0;
          slot_4 = 0xff;
          val_1 = slot_4;
          goto lbl_1;
        }
        if (2 < idx_3) {
          if (slot_2 < 1) {
            slot_2 = slot_2 + -1;
          }
          else {
            slot_2 = slot_2 + 1;
          }
          slot_2 = slot_2 >> 1;
        }
        slot_10 = slot_10 + slot_2;
        if ((int)(uintptr_t)slot_10 < 0x100) {
          if ((int)(uintptr_t)slot_10 < 0) {
            slot_10 = 0;
          }
        }
        else {
          slot_10 = 0xff;
        }
        TBC_HI16(slot_8) = 0;
        TBC_LO16(slot_8) = 0;
        slot_9 = slot_10;
        val_3 = tbc_call((const void *)tb_cal_state_c2867, arg0);
        flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
        slot_9 = 0x24b5;
        tbc_call((const void *)crt_lower_math32_c0e2b);
      } while (!flag_1);
    }
  }
  goto lbl;
lbl_1:
  slot_4 = val_1;
  slot_7 = (uint16_t)(uintptr_t)val_3;
  val_1 = slot_12 + 1;
  ch_1 = SBORROW2(slot_4,val_1);
  ch = (int)(uintptr_t)(slot_4 - val_1) < 0;
  val_2 = slot_4 == val_1;
  if (val_1 < slot_4) {
    slot_10 = slot_4 + slot_12 >> 1;
    TBC_HI16(slot_8) = 0;
    TBC_LO16(slot_8) = 0;
    slot_9 = slot_10;
    val_3 = tbc_call((const void *)tb_cal_state_c2867, arg0);
    val_2 = (uint8_t *)(uintptr_t)(0xfffb) < (uint8_t *)&slot_9;
    flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
    slot_9 = 0x23ca;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    if (flag_1) goto lbl;
    slot_9 = 0x23e0;
    slot_8 = val_3;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    val_1 = slot_10;
    if ((bool)val_2) {
      val_1 = slot_4;
      slot_12 = slot_10;
    }
    goto lbl_1;
  }
  slot_9 = 0x2413;
  slot_8 = val_3;
  val_3 = tbc_call((const void *)crt_lower_math32_c0e1c);
  TBC_HI16(slot_8) = 0;
  TBC_LO16(slot_8) = 0;
  slot_9 = 0x2428;
  tbc_call((const void *)crt_noop_stub);
  if (!(bool)val_2 && ch_1 == ch) {
    val_3 = CONCAT22(-(uint16_t)(uintptr_t)((int)(uintptr_t)val_3 != 0) - (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10),-(int)(uintptr_t)val_3);
  }
  flag = (int)(uintptr_t)(val_7 << 2) < 0;
  flag_1 = (val_7 & 0x1fff) == 0;
  slot_9 = 0x2451;
  slot_8 = val_3;
  tbc_call((const void *)crt_lower_math32_c0e2b);
  if (flag || flag_1) {
lbl_2:
    TBC_HI16(slot_8) = 0;
    TBC_LO16(slot_8) = 1;
    slot_9 = slot_7;
    tbc_call((const void *)crt_lower_math32_c0e1c);
    slot_9 = 0x24d7;
    slot_8 = tbc_call((const void *)crt_lower_math32_c0dea);
    idx_3 = (int)(uintptr_t)((uint32_t)(uintptr_t)slot_8 >> 0x10);
    if (slot_8 < 0) {
      ch_1 = '\0';
      ch = 0 < (int)(uintptr_t)slot_5;
      slot_9 = 0x2534;
      tbc_call((const void *)crt_noop_stub);
      if (ch_1 != ch) {
        slot_10 = slot_10 - 1;
        TBC_HI16(slot_8) = 0;
        TBC_LO16(slot_8) = 0;
        slot_9 = slot_10;
        slot_7 = tbc_call((const void *)tb_cal_state_c2867, arg0);
        flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
        slot_9 = 0x255a;
        tbc_call((const void *)crt_lower_math32_c0e2b);
        if (flag_1) goto lbl;
      }
    }
    else {
      ch_1 = SBORROW2(idx_3,idx_3);
      ch = '\0';
      flag_1 = true;
      slot_9 = 0x24f3;
      tbc_call((const void *)crt_noop_stub);
      if (!flag_1 && ch_1 == ch) {
        slot_10 = slot_10 + 1;
        TBC_HI16(slot_8) = 0;
        TBC_LO16(slot_8) = 0;
        slot_9 = slot_10;
        slot_7 = tbc_call((const void *)tb_cal_state_c2867, arg0);
        flag_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
        slot_9 = 0x2519;
        tbc_call((const void *)crt_lower_math32_c0e2b);
        if (flag_1) goto lbl;
      }
    }
    slot_11 = *(uint16_t *)(uintptr_t)(0xcd44);
    ch_1 = SCARRY2(idx_2,4);
    idx_2 = idx_2 + 4;
    ch = idx_2 < 0;
    val_2 = idx_2 == 0;
    idx_3 = 0;
    do {
      TBC_HI16(slot_8) = idx_2 >> 0xf;
      slot_9 = slot_7;
      TBC_LO16(slot_8) = idx_2;
      tbc_call((const void *)crt_lower_math32_c0e1c);
      slot_9 = 0x258e;
      val_3 = tbc_call((const void *)crt_lower_math32_c0dea);
      TBC_HI16(slot_8) = 0;
      TBC_LO16(slot_8) = 0x500;
      slot_9 = 0x25a4;
      tbc_call((const void *)crt_noop_stub);
      if (ch_1 == ch) {
        TBC_HI16(slot_8) = 0xffff;
        TBC_LO16(slot_8) = 0xfb00;
        slot_9 = 0x25b6;
        tbc_call((const void *)crt_noop_stub);
        if ((bool)val_2 || ch_1 != ch) goto lbl_3;
      }
      idx = idx_3 + 1;
      ch_1 = SBORROW2(idx,0xc);
      ch = idx_3 + -0xb < 0;
      val_2 = idx == 0xc;
      if ((bool)val_2) {
        TBC_HI16(slot_8) = 0;
        TBC_LO16(slot_8) = 0xa00;
        slot_9 = 0x25ce;
        tbc_call((const void *)crt_noop_stub);
        if (ch_1 == ch) {
          TBC_HI16(slot_8) = 0xffff;
          TBC_LO16(slot_8) = 0xf600;
          slot_9 = 0x25e0;
          tbc_call((const void *)crt_noop_stub);
          if ((bool)val_2 || ch_1 != ch) goto lbl_3;
        }
        TBC_HI16(slot_8) = 0;
        TBC_LO16(slot_8) = 0x6400;
        slot_9 = 0x25f2;
        tbc_call((const void *)crt_noop_stub);
        if (ch_1 == ch) {
          TBC_HI16(slot_8) = 0xffff;
          TBC_LO16(slot_8) = 0x9c00;
          slot_9 = 0x2604;
          tbc_call((const void *)crt_noop_stub);
          if ((bool)val_2 || ch_1 != ch) {
            if ((slot_11 == 0x100) || (slot_11 == 0xfff)) {
              TBC_HI16(slot_8) = 0xe;
              TBC_LO16(slot_8) = 0xc0cb;
              tbc_call((const void *)tb_strobe_delay_c2ac0);
            }
            else {
              TBC_HI16(slot_8) = 0xc;
              TBC_LO16(slot_8) = 0xc0cb;
              tbc_call((const void *)tb_strobe_delay_c2ac0);
            }
lbl_3:
            *(uint16_t *)(uintptr_t)(0xc030) = slot_11;
            *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6ce) * 2 + -0x3d98) = *(uint16_t *)(uintptr_t)(0xc030);
            *(int *)(uintptr_t)(0xc6ce) = *(int *)(uintptr_t)(0xc6ce) + 1;
            if (*(int *)(uintptr_t)(0xc6ce) == 0x10) {
              *(uint16_t *)(uintptr_t)(0xc6ce) = 0;
            }
            *(uint16_t *)(uintptr_t)(0xc032) = slot_10;
            *(uint16_t *)(uintptr_t)(0x118) = val_5;
            *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6cc) * 2 + -0x3db8) = *(uint16_t *)(uintptr_t)(0xc032);
            *(int *)(uintptr_t)(0xc6cc) = *(int *)(uintptr_t)(0xc6cc) + 1;
            if (*(int *)(uintptr_t)(0xc6cc) == 0x10) {
              *(uint16_t *)(uintptr_t)(0xc6cc) = 0;
            }
            return 1;
          }
        }
        if ((slot_11 == 0x100) || (slot_11 == 0xfff)) {
          TBC_HI16(slot_8) = 0x73;
          TBC_LO16(slot_8) = 0xc0cb;
          tbc_call((const void *)tb_strobe_delay_c2ac0);
        }
        else {
          TBC_HI16(slot_8) = 0x71;
          TBC_LO16(slot_8) = 0xc0cb;
          tbc_call((const void *)tb_strobe_delay_c2ac0);
        }
        break;
      }
      TBC_HI16(slot_8) = *(uint16_t *)(uintptr_t)((slot_11 >> 8) * 2 + -0x32e6);
      slot_9 = 0xc0cb;
      TBC_LO16(slot_8) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
      slot_3 = tbc_call((const void *)acq_acq_sweep_c73b9);
      if (4 < idx) {
        slot_3 = slot_3 >> 1;
      }
      if ((slot_3 < -0x100) || (0x100 < slot_3)) {
        TBC_HI16(slot_8) = slot_3;
        TBC_LO16(slot_8) = slot_11;
        slot_9 = (uint16_t)(uintptr_t)val_3;
        slot_3 = tbc_call((const void *)tb_vco_ramp_cal_c2747);
        if (4 < idx) {
          slot_3 = slot_3 >> 1;
        }
      }
      slot_11 = slot_11 + slot_3;
      if ((int)(uintptr_t)slot_11 < 0x1000) {
        if ((int)(uintptr_t)slot_11 < 0x100) {
          slot_11 = 0x100;
        }
      }
      else {
        slot_11 = 0xfff;
      }
      TBC_HI16(slot_8) = 0;
      TBC_LO16(slot_8) = 0;
      slot_9 = slot_10;
      slot_7 = tbc_call((const void *)tb_cal_state_c2867, arg0);
      ch_1 = SCARRY2((int)(uintptr_t)&slot_9,4);
      ch = (int)(uintptr_t)&slot_8 < 0;
      val_2 = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
      slot_9 = 0x26e5;
      tbc_call((const void *)crt_lower_math32_c0e2b);
      idx_3 = idx;
    } while (!(bool)val_2);
  }
  else {
    TBC_HI16(slot_8) = 0x6f;
    TBC_LO16(slot_8) = 0xc0cb;
    tbc_call((const void *)tb_strobe_delay_c2ac0);
  }
lbl:
  *(uint16_t *)(uintptr_t)(0xc032) = val;
  *(uint16_t *)(uintptr_t)(0xc030) = val_4;
  *(uint16_t *)(uintptr_t)(0x118) = val_5;
  return 0;
}

/** @brief tb_vco_ramp_cal_c2747 @ c000:2747 (phys 0xC2747, 0xC2747..0xC2866, 288 B) */
int tb_vco_ramp_cal_c2747(uint16_t arg0,uint16_t arg1,int arg2,int arg3)
{
    int idx = 0;
    uint16_t val = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    char ch = 0;
    bool flag = 0;
    char ch_1 = 0;
    uint32_t val_1 = 0;
    long val32 = 0;
    uint16_t slot_1 = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)idx;
    (void)val;
    (void)idx_1;
    (void)seg_ds;
    (void)ch;
    (void)flag;
    (void)ch_1;
    (void)val_1;
    (void)val32;
    (void)slot_1;
    (void)slot;
  idx_1 = arg2 >> 8;
  if (arg3 < 1) {
    arg2 = idx_1 * 0x100 - arg2;
    val32 = (long)*(int *)(uintptr_t)(idx_1 * 2 + -0x32e6) * (long)(uintptr_t)arg2;
    idx = (int)(uintptr_t)val32;
    ch = idx != val32;
    val32 = (long)(uintptr_t)idx;
    idx = idx_1 * 2;
    while( true ) {
      ch_1 = idx < 0;
      flag = idx == 0;
      tbc_call((const void *)crt_noop_stub, val32);
      if ((flag || ch != ch_1) || (idx_1 < 2)) break;
      idx_1 = idx_1 + -1;
      idx = *(int *)(uintptr_t)(idx_1 * 2 + -0x32e6) * 0x100;
      val32 = tbc_call((const void *)crt_lower_math32_c0e1c, idx,idx >> 0xf);
      ch = SCARRY2(arg2,-0x100);
      arg2 = arg2 + -0x100;
      idx = arg2;
    }
    val_1 = tbc_call((const void *)crt_lower_math32_c0e1c, val32);
    idx_1 = tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
    arg2 = arg2 + idx_1;
  }
  else {
    arg2 = (idx_1 + 1) * 0x100 - arg2;
    val32 = (long)*(int *)(uintptr_t)(idx_1 * 2 + -0x32e6) * (long)(uintptr_t)arg2;
    slot_1 = (uint16_t)(uintptr_t)val32;
    ch = (int)(uintptr_t)slot_1 != val32;
    slot = (int)(uintptr_t)slot_1 >> 0xf;
    idx = idx_1 * 2;
    while( true ) {
      ch_1 = idx < 0;
      tbc_call((const void *)crt_noop_stub, slot_1,slot);
      if ((ch == ch_1) || (0xe < idx_1)) break;
      idx_1 = idx_1 + 1;
      val = *(int *)(uintptr_t)(idx_1 * 2 + -0x32e6) * 0x100;
      flag = CARRY2(slot_1,val);
      slot_1 = slot_1 + val;
      slot = slot + ((int)(uintptr_t)val >> 0xf) + (uint16_t)(uintptr_t)flag;
      ch = SCARRY2(arg2,0x100);
      arg2 = arg2 + 0x100;
      idx = arg2;
    }
    val_1 = tbc_call((const void *)crt_lower_math32_c0e1c, slot_1,slot);
    idx_1 = tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
    arg2 = arg2 + idx_1;
  }
  return arg2;
}

/** @brief tb_cal_state_c2867 @ c000:2867 (phys 0xC2867, 0xC2867..0xC28BC, 86 B) */
uint32_t tb_cal_state_c2867(uint16_t arg0,uint16_t arg1,uint16_t arg2)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    uint8_t val = 0;
    uint32_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)seg_ds;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
  *(uint16_t *)(uintptr_t)(0xc032) = arg1;
  *(uint16_t *)(uintptr_t)(0xc030) = arg2;
  idx = 0;
  while( true ) {
    val = idx == 3;
    if (2 < idx) {
      tbc_call((const void *)tb_strobe_delay_c2ac0, 0x65);
      return 0;
    }
    val_3 = 0;
    val_2 = 0;
    val_1 = tbc_call((const void *)tb_cal_state_c3289, arg0);
    tbc_call((const void *)crt_noop_stub, val_2,val_3);
    if (!(bool)val) break;
    *(int *)(uintptr_t)(0xc148) = *(int *)(uintptr_t)(0xc148) + 1;
    idx = idx + 1;
  }
  return val_1;
}

/** @brief tb_cal_state_c28bd @ c000:28bd (phys 0xC28BD, 0xC28BD..0xC29A4, 232 B) */
uint16_t tb_cal_state_c28bd(uint16_t arg0,int arg1)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)sp_slot;
  idx_1 = 0x199;
  if (0xcff < *(int *)(uintptr_t)(0xc038)) {
    tbc_call((const void *)oper_isr_handler_ca8be);
    idx_1 = -0x199;
    arg1 = -arg1;
  }
  *(int *)(uintptr_t)(0xc036) = idx_1 + *(int *)(uintptr_t)(0xc038);
  val_2 = 0;
  val_1 = 0;
  tbc_call((const void *)tb_strobe_delay_c29a5, arg0);
  flag = &sp_slot == (uint8_t *)(uintptr_t)(0x18);
  tbc_call((const void *)crt_noop_stub, val_1,val_2);
  if (flag) {
    val_1 = 0;
  }
  else {
    val_2 = 0;
    val_1 = 0;
    val = tbc_call((const void *)tb_strobe_delay_c29a5, arg0);
    flag = &sp_slot == (uint8_t *)(uintptr_t)(0x18);
    tbc_call((const void *)crt_noop_stub, val_1,val_2);
    if (flag) {
      val_1 = 0;
    }
    else {
      idx = tbc_call((const void *)crt_lower_math32_c0e1c, val);
      if (idx < arg1 >> 2) {
        tbc_call((const void *)tb_strobe_delay_c2ac0, 0x88);
        val_1 = 0;
      }
      else {
        val = tbc_call((const void *)crt_lrem_signed, idx_1,idx_1 >> 0xf);
        idx_1 = tbc_call((const void *)acq_acq_sweep_c73b9, val);
        *(int *)(uintptr_t)(0xc036) = *(int *)(uintptr_t)(0xc036) + idx_1;
        if ((*(int *)(uintptr_t)(0xc036) < 0) || (0xfff < *(int *)(uintptr_t)(0xc036))) {
          tbc_call((const void *)tb_strobe_delay_c2ac0, 0x89);
          val_1 = 0;
        }
        else {
          val_1 = 1;
        }
      }
    }
  }
  return val_1;
}

/** @brief tb_strobe_delay_c29a5 @ c000:29a5 (phys 0xC29A5, 0xC29A5..0xC2A0C, 104 B) */
uint16_t tb_strobe_delay_c29a5(int arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)sp_slot;
  idx = 0;
  while( true ) {
    if (2 < idx) {
      tbc_call((const void *)tb_strobe_delay_c2ac0, 0x83);
      return 0;
    }
    val_1 = 0;
    val = 0;
    tbc_call((const void *)timebase_program_and_gate_impl, arg0);
    flag = &sp_slot == (uint8_t *)(uintptr_t)(0x12);
    tbc_call((const void *)crt_noop_stub, val,val_1);
    if (!flag) break;
    *(int *)(uintptr_t)(0xc14a) = *(int *)(uintptr_t)(0xc14a) + 1;
    idx = idx + 1;
  }
  val = tbc_call((const void *)crt_lower_math32_c0dea, 0xd - arg0,0xd - arg0 >> 0xf);
  return val;
}

/** @brief tb_strobe_delay_c2a0d @ c000:2a0d (phys 0xC2A0D, 0xC2A0D..0xC2ABF, 179 B) */
void tb_strobe_delay_c2a0d(uint16_t arg0)
{
    uint16_t val = 0;
    uint16_t ret_dx = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    char sign_flag = 0;
    char ch = 0;
    char ovf_flag = 0;
    char ch_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    int slot = 0;
    (void)arg0;
    (void)val;
    (void)ret_dx;
    (void)seg_ds;
    (void)val_1;
    (void)sign_flag;
    (void)ch;
    (void)ovf_flag;
    (void)ch_1;
    (void)val_2;
    (void)val_3;
    (void)slot;
  val_3 = 7;
  val_2 = 0xa120;
  tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xccec),*(uint16_t *)(uintptr_t)(0xccee));
  tbc_call((const void *)crt_noop_stub, val_2,val_3);
  if (ovf_flag == sign_flag) {
    slot = 0;
    while( true ) {
      ch_1 = SBORROW2(slot,0x20);
      ch = slot + -0x20 < 0;
      val_1 = slot == 0x20;
      if (0x1f < slot) break;
      if (*(uint8_t *)(uintptr_t)(slot + -0x3306) == arg0) {
        return;
      }
      slot = slot + 1;
    }
    do {
      val_3 = 7;
      val_2 = 0xa120;
      tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xccec),*(uint16_t *)(uintptr_t)(0xccee));
      tbc_call((const void *)crt_noop_stub, val_2,val_3);
    } while (!(bool)val_1 && ch_1 == ch);
  }
  else {
    val = *(uint16_t *)(uintptr_t)(0xc026);
    ch_1 = SBORROW2(arg0,val);
    ch = (int)(uintptr_t)(arg0 - val) < 0;
    val_1 = arg0 == val;
    if ((bool)val_1) {
      val_3 = 0x98;
      val_2 = 0x9680;
      tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xccec),*(uint16_t *)(uintptr_t)(0xccee));
      tbc_call((const void *)crt_noop_stub, val_2,val_3);
      if (!(bool)val_1 && ch_1 == ch) {
        return;
      }
    }
  }
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  val_2 = ret_dx;
  val_3 = tbc_call((const void *)acq_task_service_cabb0);
  *(uint16_t *)(uintptr_t)(0xccec) = val_3;
  *(uint16_t *)(uintptr_t)(0xccee) = val_2;
  return;
}

/** @brief tb_strobe_delay_c2ac0 @ c000:2ac0 (phys 0xC2AC0, 0xC2AC0..0xC2B82, 195 B) */
void tb_strobe_delay_c2ac0(int arg0)
{
    uint16_t val = 0;
    uint16_t reg_dx = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    uint8_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    (void)arg0;
    (void)val;
    (void)reg_dx;
    (void)seg_ds;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)val_6;
  if (arg0 < 0x65) {
    if (*(int *)(uintptr_t)(0xccea) == 0) goto lbl;
  }
  else if (((arg0 != 0x87) && (arg0 != 0x8a)) &&
          (*(uint16_t *)(uintptr_t)(0xc028) = 1, *(int *)(uintptr_t)(0xc02a) == 0)) {
    arg0 = arg0 + 100;
  }
  if (*(int *)(uintptr_t)(0xccf4) == 0) {
    if (*(int *)(uintptr_t)(0xccea) == 0) {
      val_1 = 0;
      val_2 = *(int *)(uintptr_t)(0xc02a) == 0;
      if ((bool)val_2) {
        tbc_call((const void *)tb_strobe_delay_c2a0d, arg0);
      }
      else {
        val_6 = 0;
        val_5 = 0x1e;
        val_4 = *(uint16_t *)(uintptr_t)(0xccf2);
        val_3 = *(uint16_t *)(uintptr_t)(0xccf0);
        val = tbc_call((const void *)rtos_int1f_wrapper_c1979, val_3,val_4,0x1e,0);
        tbc_call((const void *)crt_lower_math32_c0e1c, val_3,val_4);
        tbc_call((const void *)crt_lower_math32_c0e2b, val_5,val_6);
        if (!(bool)val_1 && !(bool)val_2) {
          tbc_call((const void *)tb_strobe_delay_c2a0d, arg0);
        }
        *(uint16_t *)(uintptr_t)(0xccf0) = val;
        *(uint16_t *)(uintptr_t)(0xccf2) = reg_dx;
      }
    }
    else {
      tbc_call((const void *)tb_strobe_delay_c2a0d, arg0);
    }
  }
lbl:
  *(int *)(uintptr_t)(0xccf8) = *(int *)(uintptr_t)(0xccf8) + 1;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xccf6) + -0x3306) = (char)arg0;
  *(int *)(uintptr_t)(0xccf6) = *(int *)(uintptr_t)(0xccf6) + 1;
  if (*(int *)(uintptr_t)(0xccf6) == 0x20) {
    *(uint16_t *)(uintptr_t)(0xccf6) = 0;
  }
  *(int *)(uintptr_t)(0xc026) = arg0;
  return;
}

/** @brief ipc_op22_strobe_delay_update @ c000:2b83 (phys 0xC2B83, 0xC2B83..0xC2C9E, 284 B) */
uint16_t ipc_op22_strobe_delay_update(uint32_t arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
  tbc_call((const void *)acq_task_service_ca6e9);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  if (idx == 0) {
    idx = *(int *)(uintptr_t)(0x10e);
    *(uint16_t *)(uintptr_t)(0x122) = 0xc;
    *(uint16_t *)(uintptr_t)(0x124) = 0x86a0;
    *(uint16_t *)(uintptr_t)(0x126) = 1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xda) = 0;
    *(uint16_t *)(uintptr_t)(0xcce8) = 0;
    *(uint16_t *)(uintptr_t)(0x128) = 0;
    tbc_call((const void *)acq_mcu_bank_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 1;
    if (idx == 0) {
      tbc_call((const void *)tb_cal_state_c2c9f, 0x104);
    }
    else {
      tbc_call((const void *)tb_cal_state_c2c9f, 0x10);
    }
  }
  else if (idx == 1) {
    *(uint16_t *)(uintptr_t)(0x122) = 10;
    *(uint16_t *)(uintptr_t)(0x124) = 0xa120;
    *(uint16_t *)(uintptr_t)(0x126) = 7;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xda) = 1;
    *(uint16_t *)(uintptr_t)(0xcce8) = 1;
    *(uint16_t *)(uintptr_t)(0x128) = 0;
    tbc_call((const void *)acq_mcu_bank_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 1;
  }
  else if (idx == 2) {
    *(uint16_t *)(uintptr_t)(0x128) = 2;
    tbc_call((const void *)acq_mcu_bank_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 0;
  }
  else if (idx == 3) {
    *(uint16_t *)(uintptr_t)(0x128) = 1;
    tbc_call((const void *)acq_mcu_bank_ca708, 1);
    *(uint16_t *)(uintptr_t)(0x10e) = 1;
    if (*(int *)(uintptr_t)(0xcce8) == 0) {
      tbc_call((const void *)tb_cal_state_c2c9f, 0x104);
    }
    else {
      tbc_call((const void *)tb_cal_state_c2c9f, 0x20);
    }
    *(uint16_t *)(uintptr_t)(0x10e) = 0;
    *(uint16_t *)(uintptr_t)(0x128) = 2;
    tbc_call((const void *)acq_mcu_bank_ca708, 1);
  }
  return 9;
}

/** @brief tb_cal_state_c2c9f @ c000:2c9f (phys 0xC2C9F, 0xC2C9F..0xC2D33, 149 B) */
void tb_cal_state_c2c9f(int arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)seg_ds;
    (void)slot;
  val = *(uint16_t *)(uintptr_t)(0x5d4);
  val_1 = *(uint16_t *)(uintptr_t)(0xccf4);
  val_2 = *(uint16_t *)(uintptr_t)(0x124);
  val_3 = *(uint16_t *)(uintptr_t)(0x126);
  *(uint16_t *)(uintptr_t)(0x124) = 0;
  *(uint16_t *)(uintptr_t)(0x126) = 0;
  *(uint16_t *)(uintptr_t)(0xc6d0) = 0;
  *(uint16_t *)(uintptr_t)(0xc14c) = 0;
  *(uint16_t *)(uintptr_t)(0xc1c2) = 0;
  *(uint16_t *)(uintptr_t)(0xc1c0) = 0;
  *(uint16_t *)(uintptr_t)(0x5d4) = 0;
  *(uint16_t *)(uintptr_t)(0xccf4) = 1;
  *(uint16_t *)(uintptr_t)(0xcce6) = 1;
  for (slot = 1; slot <= arg0; slot = slot + 1) {
    tbc_call((const void *)mcu_sync_all_impl);
  }
  *(uint16_t *)(uintptr_t)(0xcce6) = 0;
  tbc_call((const void *)mcu_sync_all_impl);
  *(uint16_t *)(uintptr_t)(0xccf4) = val_1;
  *(uint16_t *)(uintptr_t)(0x5d4) = val;
  *(uint16_t *)(uintptr_t)(0x124) = val_2;
  *(uint16_t *)(uintptr_t)(0x126) = val_3;
  return;
}

/** @brief tb_strobe_delay_c2d34 @ c000:2d34 (phys 0xC2D34, 0xC2D34..0xC2E84, 337 B) */
void tb_strobe_delay_c2d34(void)
{
    int idx = 0;
    uint16_t val = 0;
    int ret_dx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    uint16_t val_2 = 0;
    (void)idx;
    (void)val;
    (void)ret_dx;
    (void)idx_1;
    (void)seg_ds;
    (void)val_1;
    (void)val_2;
  if (((*(uint16_t *)(uintptr_t)(0xc8d4) < 0x10f3) && (0x109b < *(uint16_t *)(uintptr_t)(0xc8d4))) &&
     (*(uint16_t *)(uintptr_t)(0xc8d4) < *(uint16_t *)(uintptr_t)(0xcad6))) {
    idx_1 = 1;
    while (*(uint16_t *)(uintptr_t)(0xc8d4) < *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x352a)) {
      idx_1 = idx_1 + 1;
    }
    val = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)((idx_1 + -1) * 2 + -0x352a) - *(int *)(uintptr_t)(idx_1 * 2 + -0x352a)) >> 1;
    val_2 = 0;
    tbc_call((const void *)crt_lrem_signed, *(int *)(uintptr_t)(0xc03e) - *(int *)(uintptr_t)(0xc03c),0);
    val_1 = tbc_call((const void *)crt_lower_str_mem_c0cd3, val,val_2);
    val_1 = tbc_call((const void *)acq_acq_sweep_c739f, val_1);
    tbc_call((const void *)crt_lower_math32_c0e1c, val_1);
    idx_1 = 0xfff;
    val_1 = tbc_call((const void *)crt_lower_math32_c0dea, 8,0);
    for (idx = 0xff; -1 < idx; idx = idx + -1) {
      tbc_call((const void *)crt_lower_math32_c0e1c, val_1);
      *(int *)(uintptr_t)(idx * 2 + -0x3d78) = ret_dx;
      *(uint16_t *)(uintptr_t)(idx * 2 + -0x3b78) = (uint16_t)(uintptr_t)((idx_1 - ret_dx) * 0x20) / 5;
      idx_1 = ret_dx;
    }
  }
  else {
    idx = 0;
    for (idx_1 = 0; idx_1 < 0x100; idx_1 = idx_1 + 1) {
      *(int *)(uintptr_t)(idx_1 * 2 + -0x3d78) = idx;
      *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x3b78) = 0x66;
      idx = idx + 0x10;
    }
  }
  tbc_call((const void *)cal_compute_slope_offset_coeffs);
  return;
}

/** @brief strobe_pipeline_shift_24bit_oper @ c000:2e85 (phys 0xC2E85, 0xC2E85..0xC2F90, 267 B) */
void strobe_pipeline_shift_24bit_oper(uint32_t arg0,uint32_t arg1,uint32_t arg2)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_3 = 0;
    uint8_t slot_2 = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4004;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 2) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 4) = 2;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *word_ptr = *word_ptr & 0xfffd;
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x192);
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr & 0xfcff;
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr | 0x100;
  for (idx = 2; -1 < idx; idx = idx + -1) {
    val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + idx * 2);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xc006;
  }
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *word_ptr = *word_ptr & 0xfcff;
  for (idx = 2; -1 < idx; idx = idx + -1) {
    val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + idx * 2);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xc006;
  }
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x192);
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr & 0xfcff;
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr | 0x200;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  idx = (int)(uintptr_t)arg2;
  slot = *(uint8_t *)(uintptr_t)(idx + 5);
  slot_1 = *(uint8_t *)(uintptr_t)(idx + 4);
  slot_2 = *(uint8_t *)(uintptr_t)(idx + 3);
  for (idx = 2; 0 < idx; idx = idx + -1) {
    val = (&slot_3)[idx];
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2e) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xc006;
  }
  return;
}

/** @brief tb_strobe_delay_c2f91 @ c000:2f91 (phys 0xC2F91, 0xC2F91..0xC2FFE, 110 B) */
uint16_t tb_strobe_delay_c2f91(uint16_t arg0,int arg1)
{
    uint16_t val = 0;
    uint8_t zero_flag = 0;
    uint32_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)zero_flag;
    (void)val_1;
  tbc_call((const void *)crt_noop_stub, 0,0);
  if ((!(bool)zero_flag) && (tbc_call((const void *)crt_noop_stub, 0,0), !(bool)zero_flag)) {
    val_1 = tbc_call((const void *)acq_acq_sweep_c7309, arg1 + 0x20);
    tbc_call((const void *)crt_lower_math32_c0dea, 3,0);
    val_1 = tbc_call((const void *)crt_lower_math32_c0e1c, val_1);
    val = tbc_call((const void *)acq_acq_sweep_c72d5, val_1);
    return val;
  }
  tbc_call((const void *)tb_strobe_delay_c2ac0, 0x67);
  return 0;
}

/** @brief timebase_program_and_gate_impl @ c000:2fff (phys 0xC2FFF, 0xC2FFF..0xC3287, 649 B) */
uint32_t timebase_program_and_gate_impl(uint8_t arg0,int arg1,uint16_t arg2,uint8_t arg3,uint16_t arg4)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    uint16_t slot_3 = 0;
    uint8_t slot_2 = 0;
    uint16_t tmp_var = 0;
    int slot_1 = 0;
    uint16_t slot_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
    (void)tmp_var;
    (void)slot_1;
    (void)slot_4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x36) = *(uint16_t *)(uintptr_t)(0xc032);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = *(uint16_t *)(uintptr_t)(0xc030);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2c) = arg4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x20) = *(uint16_t *)(uintptr_t)(0x11c);
  *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7700) = arg3;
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
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 4) = 1 << (arg0 & 0x1f);
  slot_4 = 0xffff;
  slot_1 = arg1 * -4;
  tmp_var = 0;
  tbc_call((const void *)oper_isr_handler_ca8b5);
  tbc_call((const void *)strobe_pipeline_shift_24bit_oper, &tmp_var,seg_ss);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = -arg1 & 0xfcU | 0xff00;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x46) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = arg2;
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
  slot = 0;
  while ((slot < 3 && (*(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) == 0))) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14) = 0;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x192) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14);
    slot = slot + 1;
  }
  tbc_call((const void *)oper_isr_handler_ca8b7);
  tbc_call((const void *)rtos_int1f_wrapper_c1980, *(uint8_t *)(uintptr_t)(0xa81f));
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) == 0x2026) {
    slot_2 = (uint8_t)*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162);
    slot_3 = CONCAT11(slot_2,(char)*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x26));
    val = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) >> 8;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = *(uint16_t *)(uintptr_t)(0xc288);
  }
  else {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = *(uint16_t *)(uintptr_t)(0xc288);
    slot_3 = 0;
    val = 0;
  }
  return CONCAT22(val,slot_3);
}

/** @brief tb_cal_state_c3289 @ c000:3289 (phys 0xC3289, 0xC3289..0xC33FB, 371 B) */
uint32_t tb_cal_state_c3289(uint8_t arg0)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)word_ptr;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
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
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x192);
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr & 0xfffc;
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr | 3;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *word_ptr = *word_ptr | 0x1000;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4004;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 2) = *(uint16_t *)(uintptr_t)(0x118);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 4) = 1 << (arg0 & 0x1f);
  tbc_call((const void *)oper_isr_handler_ca8b5);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4005;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x192) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) = 0xffff;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0xc005;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xe006;
  tbc_call((const void *)oper_isr_handler_ca8b7);
  tbc_call((const void *)rtos_int1f_wrapper_c1980, *(uint8_t *)(uintptr_t)(0xa81f));
  if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) == 0x2026) {
    slot = (uint8_t)*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e);
    slot_1 = CONCAT11(slot,(char)*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24));
    val = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) >> 8;
  }
  else {
    slot_1 = 0;
    val = 0;
  }
  return CONCAT22(val,slot_1);
}

/** @brief cal_vco_frequency_step @ c000:33fd (phys 0xC33FD, 0xC33FD..0xC35B2, 438 B) */
void cal_vco_frequency_step(void)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    int idx_3 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint16_t slot_2 = 0;
    int slot = 0;
    int slot_1 = 0;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)idx_3;
    (void)seg_ds;
    (void)flag;
    (void)slot_2;
    (void)slot;
    (void)slot_1;
  *(uint16_t *)(uintptr_t)(0xc02c) = 0;
  idx = *(int *)(uintptr_t)(0xc1be);
  slot_2 = 0;
  slot = 0;
  for (idx_2 = 0; idx_2 <= *(int *)(uintptr_t)(0xc1be); idx_2 = idx_2 + 1) {
    val = *(uint16_t *)(uintptr_t)(idx_2 * 2 + -0x372a);
    flag = CARRY2(slot_2,val);
    slot_2 = slot_2 + val;
    slot = slot + ((int)(uintptr_t)val >> 0xf) + (uint16_t)(uintptr_t)flag;
  }
  val_1 = tbc_call((const void *)acq_acq_sweep_c739f, slot_2,slot);
  *(uint16_t *)(uintptr_t)(0xcad6) = val_1;
  *(uint16_t *)(uintptr_t)(0xcbe6) = 0;
  idx_2 = idx + 1;
  for (slot_1 = 1; slot_1 <= *(int *)(uintptr_t)(0xc1bc); slot_1 = slot_1 + 1) {
    slot_2 = 0;
    slot = 0;
    for (idx_3 = 0; idx_3 <= *(int *)(uintptr_t)(0xc1be); idx_3 = idx_3 + 1) {
      val = *(uint16_t *)(uintptr_t)(idx_2 * 2 + -0x372a);
      flag = CARRY2(slot_2,val);
      slot_2 = slot_2 + val;
      slot = slot + ((int)(uintptr_t)val >> 0xf) + (uint16_t)(uintptr_t)flag;
      idx_2 = idx_2 + 1;
    }
    val_1 = tbc_call((const void *)acq_acq_sweep_c739f, slot_2,slot);
    idx_1 = slot_1 * 2;
    *(uint16_t *)(uintptr_t)(idx_1 + -0x352a) = val_1;
    idx_3 = *(int *)(uintptr_t)(idx_1 + -0x352a) - *(int *)(uintptr_t)((slot_1 + -1) * 2 + -0x352a);
    *(int *)(uintptr_t)(idx_1 + -0x341a) = idx_3;
    if (0 < idx_3) {
      *(int *)(uintptr_t)(0xcbe4) = slot_1;
      tbc_call((const void *)tb_strobe_delay_c2ac0, 0x79);
      *(uint16_t *)(uintptr_t)(0xc02c) = 1;
    }
  }
  if (*(int *)(uintptr_t)((*(int *)(uintptr_t)(0x11a) + -1) * 2 + -0x352a) < 0) {
    *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0x11a) + -1) * 2 + -0x352a) = 0;
  }
  idx = (idx + 1) * (*(int *)(uintptr_t)(0xc1bc) + 1);
  slot_2 = 0;
  slot = 0;
  while (idx = idx + -1, -1 < idx) {
    val = *(uint16_t *)(uintptr_t)(idx * 2 + -0x392c);
    flag = CARRY2(slot_2,val);
    slot_2 = slot_2 + val;
    slot = slot + ((int)(uintptr_t)val >> 0xf) + (uint16_t)(uintptr_t)flag;
  }
  val_1 = tbc_call((const void *)acq_acq_sweep_c739f, slot_2,slot);
  *(uint16_t *)(uintptr_t)(0xc8d4) = val_1;
  if ((0x10cc < *(int *)(uintptr_t)(0xc8d4)) || (*(int *)(uintptr_t)(0xc8d4) < 0x10c2)) {
    if ((*(int *)(uintptr_t)(0xc8d4) < 0x10d2) && (0x10bc < *(int *)(uintptr_t)(0xc8d4))) {
      tbc_call((const void *)tb_strobe_delay_c2ac0, 0x21);
    }
    else {
      tbc_call((const void *)tb_strobe_delay_c2ac0, 0x86);
      *(uint16_t *)(uintptr_t)(0xc02c) = 1;
    }
  }
  return;
}

/** @brief tb_strobe_delay_c35b3 @ c000:35b3 (phys 0xC35B3, 0xC35B3..0xC365D, 171 B) */
uint16_t tb_strobe_delay_c35b3(uint16_t arg0)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    (void)arg0;
    (void)val;
    (void)seg_ds;
    (void)flag;
  val = *(uint16_t *)(uintptr_t)(0xb3fc) | 0x80;
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) & 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  flag = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x8000) == 0;
  if (flag) {
    *(uint16_t *)(uintptr_t)(0xcbdc) = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xc1b4) = 1;
    *(uint16_t *)(uintptr_t)(0xc1b6) = 0;
    *(uint16_t *)(uintptr_t)(0xc1b8) = 0;
    *(uint16_t *)(uintptr_t)(0xc026) = 0;
    *(uint16_t *)(uintptr_t)(0xc028) = 0;
    *(uint16_t *)(uintptr_t)(0xc02c) = 0;
    tbc_call((const void *)tb_cal_state_c36f3, arg0);
    flag = *(int *)(uintptr_t)(0xc028) == 0;
    if (flag) {
      *(uint16_t *)(uintptr_t)(0xb3fc) = val;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val;
      return 1;
    }
  }
  tbc_call((const void *)crt_noop_stub, 0,0);
  if (flag) {
    tbc_call((const void *)tb_strobe_delay_c365e);
  }
  *(uint16_t *)(uintptr_t)(0xb3fc) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val;
  return 0;
}

/** @brief tb_strobe_delay_c365e @ c000:365e (phys 0xC365E, 0xC365E..0xC36F2, 149 B) */
void tb_strobe_delay_c365e(void)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    long val32 = 0;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
    (void)val32;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x13a);
  val = *(uint16_t *)(uintptr_t)(idx + 0xde);
  *(uint16_t *)(uintptr_t)(0xc1b0) = *(uint16_t *)(uintptr_t)(idx + 0xdc);
  *(uint16_t *)(uintptr_t)(0xc1b2) = val;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x13a);
  val = *(uint16_t *)(uintptr_t)(idx + 0xe2);
  *(uint16_t *)(uintptr_t)(0xc19c) = *(uint16_t *)(uintptr_t)(idx + 0xe0);
  *(uint16_t *)(uintptr_t)(0xc19e) = val;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x13a);
  val = *(uint16_t *)(uintptr_t)(idx + 0xe6);
  *(uint16_t *)(uintptr_t)(0xc14e) = *(uint16_t *)(uintptr_t)(idx + 0xe4);
  *(uint16_t *)(uintptr_t)(0xc150) = val;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x13a);
  val = *(uint16_t *)(uintptr_t)(idx + 0xea);
  *(uint16_t *)(uintptr_t)(0xc198) = *(uint16_t *)(uintptr_t)(idx + 0xe8);
  *(uint16_t *)(uintptr_t)(0xc19a) = val;
  val32 = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc14e),*(uint16_t *)(uintptr_t)(0xc150));
  *(uint16_t *)(uintptr_t)(0xc1a0) = (int)(uintptr_t)(val32 + 0x4c2c0);
  *(uint16_t *)(uintptr_t)(0xc1a2) = (int)(uintptr_t)((uint32_t)(uintptr_t)(val32 + 0x4c2c0) >> 0x10);
  idx = *(int *)(uintptr_t)(0xc6d0);
  *(uint16_t *)(uintptr_t)(idx * 4 + -0x3e38) = 0x900;
  *(uint16_t *)(uintptr_t)(idx * 4 + -0x3e36) = 0x3d;
  tbc_call((const void *)tb_holdoff_trig_c5391);
  return;
}

/** @brief tb_cal_state_c36f3 @ c000:36f3 (phys 0xC36F3, 0xC36F3..0xC397C, 650 B) */
void tb_cal_state_c36f3(uint16_t arg0)
{
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    int idx_3 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    int idx_4 = 0;
    uint16_t seg_ds = 0;
    uint32_t val = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)word_ptr;
    (void)val_1;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)idx_3;
    (void)val_2;
    (void)val_3;
    (void)idx_4;
    (void)seg_ds;
    (void)val;
    (void)slot_1;
    (void)slot;
  tbc_call((const void *)tb_holdoff_trig_c5391);
  tbc_call((const void *)tb_holdoff_trig_c4ca0);
  tbc_call((const void *)tb_cal_state_c4d32, 0);
  tbc_call((const void *)tb_cal_state_c522f, *(uint16_t *)(uintptr_t)(0xbcd8),*(uint16_t *)(uintptr_t)(0xbcda));
  *(uint16_t *)(uintptr_t)(0xcbd6) = *(uint16_t *)(uintptr_t)(0xbcce);
  *(int *)(uintptr_t)(0xc1bc) = *(int *)(uintptr_t)(0x11a) + -1;
  *(int *)(uintptr_t)(0xc1be) = (int)(uintptr_t)(0x100 / (uint32_t)*(uint16_t *)(uintptr_t)(0x11a)) + -1;
  *(uint16_t *)(uintptr_t)(0xc6d0) = 0x7f00;
  *(uint16_t *)(uintptr_t)(0xc196) = 0xffff;
  idx_1 = tbc_call((const void *)cal_ramp_linearity_sweep_impl, arg0);
  if (idx_1 != 0) {
    *(uint16_t *)(uintptr_t)(0xc1c2) = 0x7f00;
    *(uint16_t *)(uintptr_t)(0xc1c0) = 0x7f00;
    *(uint16_t *)(uintptr_t)(0xc1ac) = 0;
    *(uint16_t *)(uintptr_t)(0xc1ae) = 0;
    idx_1 = *(int *)(uintptr_t)(0xc1be);
    idx = *(int *)(uintptr_t)(0xc1bc);
    idx_2 = tbc_call((const void *)tb_cal_state_c28bd, arg0);
    if (idx_2 != 0) {
      val_3 = 0;
      idx_2 = tbc_call((const void *)tb_cal_state_c4227, arg0);
      if (idx_2 != 0) {
        *(uint16_t *)(uintptr_t)(0xc6d2) = val_3;
        val = tbc_call((const void *)tb_strobe_delay_c2f91, 0xd);
        idx_2 = *(int *)(uintptr_t)(0xc6d2);
        *(uint16_t *)(uintptr_t)(idx_2 * 4 + -0x3978) = (int)(uintptr_t)val;
        *(uint16_t *)(uintptr_t)(idx_2 * 4 + -0x3976) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
        slot_1 = *(uint16_t *)(uintptr_t)(0xc208);
        slot = *(uint16_t *)(uintptr_t)(0xc20a);
        for (idx_2 = 1; idx_2 < (idx_1 + 1) * (idx + 1); idx_2 = idx_2 + 1) {
          idx_3 = tbc_call((const void *)cal_vco_fine_converge_impl, arg0);
          if (idx_3 == 0) {
            return;
          }
          idx_3 = tbc_call((const void *)tb_cal_state_c4227, arg0);
          if (idx_3 == 0) {
            return;
          }
          if ((*(int *)(uintptr_t)(0xc1c2) != 0) && (*(int *)(uintptr_t)(0xc1c2) != *(int *)(uintptr_t)(0xc1be))) {
            val_3 = tbc_call((const void *)crt_lower_math32_c0e1c, slot_1,slot);
            *(uint16_t *)(uintptr_t)(idx_2 * 2 + -0x392c) = val_3;
            if (((*(uint16_t *)(uintptr_t)(0xc1c2) & 1) == 0) &&
               (*(int *)(uintptr_t)(0xc196) = *(int *)(uintptr_t)(0xc196) + 1, *(int *)(uintptr_t)(0xc196) < 0x10)) {
              val = tbc_call((const void *)crt_lrem_signed, 0x3d,0);
              idx_4 = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
              val_2 = (uint16_t)(uintptr_t)val;
              idx_3 = *(int *)(uintptr_t)(0xc196);
              *(uint16_t *)(uintptr_t)(idx_3 * 4 + -0x3eae) = val_2;
              *(int *)(uintptr_t)(idx_3 * 4 + -0x3eac) = idx_4;
              word_ptr = (uint16_t *)(uintptr_t)(0xc192);
              val_1 = *word_ptr;
              *word_ptr = *word_ptr + val_2;
              *(int *)(uintptr_t)(0xc194) = *(int *)(uintptr_t)(0xc194) + idx_4 + (uint16_t)(uintptr_t)CARRY2(val_1,val_2);
            }
          }
          slot_1 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df8);
          slot = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df6);
          if ((idx_2 < 0x20) && ((*(uint16_t *)(uintptr_t)(0xc1c2) & 1) == 0)) {
            *(int *)(uintptr_t)(0xc6d2) = *(int *)(uintptr_t)(0xc6d2) + 1;
            if (0xf < *(int *)(uintptr_t)(0xc6d2)) {
              *(uint16_t *)(uintptr_t)(0xc6d2) = 0;
            }
            val = tbc_call((const void *)tb_strobe_delay_c2f91, 0xd);
            idx_3 = *(int *)(uintptr_t)(0xc6d2);
            *(uint16_t *)(uintptr_t)(idx_3 * 4 + -0x3978) = (int)(uintptr_t)val;
            *(uint16_t *)(uintptr_t)(idx_3 * 4 + -0x3976) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
          }
        }
        tbc_call((const void *)cal_vco_frequency_step);
        tbc_call((const void *)cal_ramp_linearity_step);
        if (*(int *)(uintptr_t)(0xc02c) == 0) {
          tbc_call((const void *)cal_compute_slope_offset_coeffs);
          tbc_call((const void *)rtos_int1f_wrapper_c1a35, arg0);
          *(uint16_t *)(uintptr_t)(0xc196) = 0;
          val = tbc_call((const void *)crt_lower_math32_c0e03, 5,0);
          *(uint16_t *)(uintptr_t)(0xc198) = (int)(uintptr_t)val;
          *(uint16_t *)(uintptr_t)(0xc19a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
          tbc_call((const void *)tb_cal_state_c4c7b, 1);
          *(uint16_t *)(uintptr_t)(0xcbd6) = *(uint16_t *)(uintptr_t)(0xbcd0);
          tbc_call((const void *)tb_bg_cal_solver_c4084);
          idx_1 = tbc_call((const void *)cal_ramp_linearity_sweep_impl, arg0);
          if (idx_1 != 0) {
            *(uint16_t *)(uintptr_t)(0xc1c0) = 0x7f00;
          }
        }
      }
    }
  }
  return;
}

/** @brief timebase_bg_calibration_impl @ c000:397d (phys 0xC397D, 0xC397D..0xC3E01, 1157 B) */
void timebase_bg_calibration_impl(uint16_t arg0)
{
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    int idx_1 = 0;
    uint16_t val_5 = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    uint8_t val_6 = 0;
    char ch = 0;
    char ch_1 = 0;
    long val32 = 0;
    uint32_t val = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)word_ptr;
    (void)val_1;
    (void)val_2;
    (void)idx;
    (void)val_3;
    (void)val_4;
    (void)idx_1;
    (void)val_5;
    (void)seg_cs;
    (void)seg_ds;
    (void)val_6;
    (void)ch;
    (void)ch_1;
    (void)val32;
    (void)val;
    (void)slot_1;
    (void)slot;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x8000) == 0) {
    *(uint16_t *)(uintptr_t)(0xcbdc) = 1;
    return;
  }
  val_2 = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) & 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xc028) = 0;
  *(uint16_t *)(uintptr_t)(0xc026) = 0;
  if ((*(int *)(uintptr_t)(0xc1c0) == *(int *)(uintptr_t)(0xc1bc)) && (*(int *)(uintptr_t)(0xc1c2) == *(int *)(uintptr_t)(0xc1be))) {
    if (*(char *)(uintptr_t)(0xa81e) == '\x01') {
      tbc_call((const void *)tb_bg_cal_solver_c4651, 0xc288,seg_ds);
      seg_cs = 0xc465;
      tbc_call((const void *)tb_bg_cal_solver_c4692, 0xc488,seg_ds);
    }
    idx_1 = *(int *)(uintptr_t)(0xc14c);
    if (idx_1 == 0) {
      tbc_call((const void *)cal_vco_frequency_step);
      *(uint16_t *)(uintptr_t)(0xc14c) = 1;
    }
    else if (idx_1 == 1) {
      tbc_call((const void *)cal_ramp_linearity_step);
      *(uint16_t *)(uintptr_t)(0xc14c) = 2;
    }
    else if (idx_1 == 2) {
      if (*(int *)(uintptr_t)(0xc02c) == 0) {
        tbc_call((const void *)cal_compute_slope_offset_coeffs);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd2) = *(uint16_t *)(uintptr_t)(0xc032);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd4) = *(uint16_t *)(uintptr_t)(0xc030);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd6) = *(uint16_t *)(uintptr_t)(0xc034);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd8) = *(uint16_t *)(uintptr_t)(0xc036);
        val_4 = *(uint16_t *)(uintptr_t)(0xc1b2);
        val_5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xdc) = *(uint16_t *)(uintptr_t)(0xc1b0);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xde) = val_4;
        val_4 = *(uint16_t *)(uintptr_t)(0xc19e);
        val_5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xe0) = *(uint16_t *)(uintptr_t)(0xc19c);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xe2) = val_4;
        val_4 = *(uint16_t *)(uintptr_t)(0xc150);
        val_5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xe4) = *(uint16_t *)(uintptr_t)(0xc14e);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xe6) = val_4;
        val_4 = *(uint16_t *)(uintptr_t)(0xc19a);
        val_5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
        idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xe8) = *(uint16_t *)(uintptr_t)(0xc198);
        *(uint16_t *)(uintptr_t)(idx_1 + 0xea) = val_4;
      }
      *(uint16_t *)(uintptr_t)(0xc1c0) = 0x7f00;
      *(uint16_t *)(uintptr_t)(0xc14c) = 0;
    }
    else {
      tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
    }
  }
  else if ((*(int *)(uintptr_t)(0x10a) == 0) || (idx_1 = tbc_call((const void *)tb_bg_cal_solver_c3f29, arg0), idx_1 == 0)) {
    idx_1 = *(int *)(uintptr_t)(0xcbd6);
    idx = tbc_call((const void *)tb_holdoff_trig_c529e);
    idx = idx - idx_1;
    if ((3 < idx) || (idx < -3)) {
      *(int *)(uintptr_t)(0xcbd6) = *(int *)(uintptr_t)(0xcbd6) + idx;
      idx_1 = tbc_call((const void *)tb_cal_state_c4f34);
      if (idx_1 == 0) goto lbl;
    }
    val_4 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df8);
    val_5 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3df6);
    val_3 = tbc_call((const void *)tb_cal_state_c4227, arg0);
    *(uint16_t *)(uintptr_t)(0xc1ba) = val_3;
    if ((*(int *)(uintptr_t)(0xc1ba) == 1) && (*(int *)(uintptr_t)(0x5d4) == 1)) {
      tbc_call((const void *)tb_holdoff_trig_c56cf);
    }
    if (*(char *)(uintptr_t)(0xa81e) == '\x01') {
      tbc_call((const void *)tb_bg_cal_solver_c46d4, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e38),
                    *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d0) * 4 + -0x3e36));
    }
    if (*(int *)(uintptr_t)(0xc028) == 0) {
      if ((*(int *)(uintptr_t)(0xc1c2) != 0) && (*(int *)(uintptr_t)(0xc1c2) != *(int *)(uintptr_t)(0xc1be))) {
        idx_1 = (*(int *)(uintptr_t)(0xc1be) + 1) * *(int *)(uintptr_t)(0xc1c0) + *(int *)(uintptr_t)(0xc1c2);
        val_4 = tbc_call((const void *)crt_lower_math32_c0e1c, val_4,val_5);
        *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x392c) = val_4;
        if (((*(uint16_t *)(uintptr_t)(0xc1c2) & 1) == 0) && (*(int *)(uintptr_t)(0xc1ba) != 0)) {
          idx = *(int *)(uintptr_t)(idx_1 * 2 + -0x392c);
          idx_1 = *(int *)(uintptr_t)((idx_1 + -1) * 2 + -0x392c);
          ch_1 = SBORROW2(idx_1,idx);
          ch = idx_1 - idx < 0;
          val_6 = idx_1 == idx;
          val32 = tbc_call((const void *)crt_lrem_signed, 0x3d,0);
          val = tbc_call((const void *)crt_lower_math32_c0dea, 1,0);
          tbc_call((const void *)crt_lower_math32_c0e1c, val);
          tbc_call((const void *)crt_noop_stub, 0xc80,0);
          if (ch_1 == ch) {
            tbc_call((const void *)crt_noop_stub, 0xf380,0xffff);
            if (!(bool)val_6 && ch_1 == ch) {
              val32 = tbc_call((const void *)crt_lower_math32_c0dea, 1,0);
              val32 = val32 + -0xc80;
            }
          }
          else {
            val32 = tbc_call((const void *)crt_lower_math32_c0dea, 1,0);
            val32 = val32 + 0xc80;
          }
          slot = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
          slot_1 = (uint16_t)(uintptr_t)val32;
          val = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc196) * 4 + -0x3eae),
                                 *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc196) * 4 + -0x3eac));
          word_ptr = (uint16_t *)(uintptr_t)(0xc192);
          val_1 = *word_ptr;
          *word_ptr = *word_ptr + (uint16_t)(uintptr_t)val;
          *(int *)(uintptr_t)(0xc194) =
               *(int *)(uintptr_t)(0xc194) + (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10) + (uint16_t)(uintptr_t)CARRY2(val_1,(uint16_t)(uintptr_t)val);
          idx_1 = *(int *)(uintptr_t)(0xc196);
          *(uint16_t *)(uintptr_t)(idx_1 * 4 + -0x3eae) = slot_1;
          *(uint16_t *)(uintptr_t)(idx_1 * 4 + -0x3eac) = slot;
          *(int *)(uintptr_t)(0xc196) = *(int *)(uintptr_t)(0xc196) + 1;
          if (0xf < *(int *)(uintptr_t)(0xc196)) {
            *(uint16_t *)(uintptr_t)(0xc196) = 0;
          }
          val = tbc_call((const void *)crt_lower_math32_c0e03, 5,0);
          *(uint16_t *)(uintptr_t)(0xc198) = (int)(uintptr_t)val;
          *(uint16_t *)(uintptr_t)(0xc19a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
        }
      }
      val_4 = tbc_call((const void *)cal_vco_fine_converge_impl, arg0);
      *(uint16_t *)(uintptr_t)(0xc1ba) = val_4;
    }
    if ((*(int *)(uintptr_t)(0xc1ba) != 0) && (*(int *)(uintptr_t)(0x110) == 1)) {
      val = tbc_call((const void *)crt_lower_math32_c0e03, 4,0);
      *(uint16_t *)(uintptr_t)(0xc1a8) = (int)(uintptr_t)val;
      *(uint16_t *)(uintptr_t)(0xc1aa) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      val_1 = *(uint16_t *)(uintptr_t)(0xc1a8);
      idx_1 = *(int *)(uintptr_t)(0xc1aa);
      *(int *)(uintptr_t)(0xc14e) = val_1 + 0x5680;
      *(int *)(uintptr_t)(0xc150) = idx_1 + -4 + (uint16_t)(uintptr_t)(0xa97f < val_1);
      val = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc14e),*(uint16_t *)(uintptr_t)(0xc150));
      idx = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      val_1 = (uint16_t)(uintptr_t)(0x3d3f < (uint16_t)(uintptr_t)val);
      idx_1 = idx + 4;
      ch_1 = SCARRY2(idx,4) != SCARRY2(idx_1,val_1);
      idx_1 = idx_1 + val_1;
      ch = idx_1 < 0;
      val_6 = idx_1 == 0;
      *(int *)(uintptr_t)(0xc1a0) = (uint16_t)(uintptr_t)val + 0xc2c0;
      *(int *)(uintptr_t)(0xc1a2) = idx_1;
      val_4 = *(uint16_t *)(uintptr_t)(0xc1a2);
      val_5 = *(uint16_t *)(uintptr_t)(0xc1a0);
      tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0xb73c),*(uint16_t *)(uintptr_t)(0xb73e));
      tbc_call((const void *)crt_noop_stub, val_5,val_4);
      if ((bool)val_6 || ch_1 != ch) {
        val_4 = *(uint16_t *)(uintptr_t)(0xc1a2);
        *(uint16_t *)(uintptr_t)(0xc1a4) = *(uint16_t *)(uintptr_t)(0xc1a0);
        *(uint16_t *)(uintptr_t)(0xc1a6) = val_4;
      }
      else {
        tbc_call((const void *)tb_strobe_delay_c2ac0, 0x87);
        val_4 = *(uint16_t *)(uintptr_t)(0xc1a6);
        *(uint16_t *)(uintptr_t)(0xc1a0) = *(uint16_t *)(uintptr_t)(0xc1a4);
        *(uint16_t *)(uintptr_t)(0xc1a2) = val_4;
        val = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0xc19c) + 0xc2c0,
                               *(int *)(uintptr_t)(0xc19e) + 4 + (uint16_t)(uintptr_t)(0x3d3f < *(uint16_t *)(uintptr_t)(0xc19c)));
        *(uint16_t *)(uintptr_t)(0xc14e) = (int)(uintptr_t)val;
        *(uint16_t *)(uintptr_t)(0xc150) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      }
    }
    if (*(char *)(uintptr_t)(0xa81e) == '\x01') {
      tbc_call((const void *)tb_bg_cal_solver_c48c0, *(uint16_t *)(uintptr_t)(0xc14e),*(uint16_t *)(uintptr_t)(0xc150));
    }
    *(uint16_t *)(uintptr_t)(0xc1c6) = *(uint16_t *)(uintptr_t)(0xc1c2);
    *(uint16_t *)(uintptr_t)(0xc1c4) = *(uint16_t *)(uintptr_t)(0xc6d0);
    tbc_call((const void *)tb_bg_cal_solver_c3e02);
  }
lbl:
  *(uint16_t *)(uintptr_t)(0xb3fc) = val_2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val_2;
  if (*(int *)(uintptr_t)(0xcce6) == 0) {
    tbc_call((const void *)tb_bg_cal_solver_c40d0);
  }
  return;
}

/** @brief tb_bg_cal_solver_c3e02 @ c000:3e02 (phys 0xC3E02, 0xC3E02..0xC3F28, 295 B) */
void tb_bg_cal_solver_c3e02(void)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_2 = 0;
    int slot = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint32_t slot_1 = 0;
    uint32_t slot_6 = 0;
    uint8_t sp_slot = 0;
    (void)word_ptr;
    (void)val;
    (void)idx;
    (void)seg_ds;
    (void)val_1;
    (void)ch;
    (void)ch_1;
    (void)val_2;
    (void)slot;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot_6;
    (void)sp_slot;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x2000) == 0) {
    *(uint16_t *)(uintptr_t)(0xcbde) = 1;
    *(uint8_t *)(uintptr_t)(0xa81e) = 1;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xcbde) = 0;
    *(uint8_t *)(uintptr_t)(0xa81e) = 0;
  }
  if ((*(uint16_t *)(uintptr_t)(0xc1c6) & 1) == 0) {
    slot_2 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3e36);
    slot_3 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3e38);
    slot_4 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3df6);
    slot_5 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c4) * 4 + -0x3df8);
    slot = *(int *)(uintptr_t)(0x114) + *(int *)(uintptr_t)(0xc1c6);
    slot_6 = tbc_call((const void *)tb_strobe_delay_c2f91, 0xd);
    ch_1 = SCARRY2((int)(uintptr_t)&slot,10);
    ch = (int)(uintptr_t)&slot_1 < 0;
    val_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x10);
    slot_2 = *(uint16_t *)(uintptr_t)(0xc1aa);
    slot_3 = *(uint16_t *)(uintptr_t)(0xc1a8);
    slot_4 = 0xc2f9;
    slot_5 = 0x3e86;
    slot_1 = tbc_call((const void *)crt_lower_math32_c0e1c);
    slot_2 = 0;
    slot_3 = 0x640;
    slot_4 = 0xc0cb;
    slot_5 = 0x3e9c;
    tbc_call((const void *)crt_noop_stub);
    if (ch_1 == ch) {
      slot_2 = 0xffff;
      slot_3 = 0xf9c0;
      slot_4 = 0xc0cb;
      slot_5 = 0x3ec9;
      tbc_call((const void *)crt_noop_stub);
      if (!(bool)val_1 && ch_1 == ch) {
        slot_6 = CONCAT22(*(int *)(uintptr_t)(0xc1aa) + -1 + (uint16_t)(uintptr_t)(0x63f < *(uint16_t *)(uintptr_t)(0xc1a8)),
                            *(uint16_t *)(uintptr_t)(0xc1a8) - 0x640);
      }
    }
    else {
      slot_6 = CONCAT22(*(int *)(uintptr_t)(0xc1aa) + (uint16_t)(uintptr_t)(0xf9bf < *(uint16_t *)(uintptr_t)(0xc1a8)),*(uint16_t *)(uintptr_t)(0xc1a8) + 0x640)
      ;
    }
    *(int *)(uintptr_t)(0xc6d2) = *(int *)(uintptr_t)(0xc6d2) + 1;
    if (0xf < *(int *)(uintptr_t)(0xc6d2)) {
      *(uint16_t *)(uintptr_t)(0xc6d2) = 0;
    }
    slot_2 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d2) * 4 + -0x3976);
    slot_3 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc6d2) * 4 + -0x3978);
    slot_4 = 0xc0cb;
    slot_5 = 0x3f0a;
    val_2 = tbc_call((const void *)crt_lower_math32_c0e1c);
    word_ptr = (uint16_t *)(uintptr_t)(0xc6c8);
    val = *word_ptr;
    *word_ptr = *word_ptr + (uint16_t)(uintptr_t)val_2;
    *(int *)(uintptr_t)(0xc6ca) = *(int *)(uintptr_t)(0xc6ca) + (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10) + (uint16_t)(uintptr_t)CARRY2(val,(uint16_t)(uintptr_t)val_2);
    idx = *(int *)(uintptr_t)(0xc6d2);
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x3978) = (uint16_t)(uintptr_t)slot_6;
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x3976) = TBC_HI16(slot_6);
  }
  return;
}

/** @brief tb_bg_cal_solver_c3f29 @ c000:3f29 (phys 0xC3F29, 0xC3F29..0xC4083, 347 B) */
uint16_t tb_bg_cal_solver_c3f29(void)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx_1 = 0;
    uint16_t ret_dx = 0;
    int idx_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_2 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_3 = 0;
    uint8_t tmp_var_1 = 0;
    char tmp_var [7] = {0};
    (void)idx;
    (void)val;
    (void)val_1;
    (void)idx_1;
    (void)ret_dx;
    (void)idx_2;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_2;
    (void)ch;
    (void)ch_1;
    (void)val_3;
    (void)tmp_var_1;
    (void)tmp_var;
  idx_2 = *(int *)(uintptr_t)(0x10a);
  ch_1 = SBORROW2(idx_2,1);
  ch = idx_2 + -1 < 0;
  val_2 = idx_2 == 1;
  if ((bool)val_2) {
    tbc_call((const void *)rtos_int1f_wrapper_c1951, tmp_var,seg_ss);
    if ((tmp_var_1 < 10) && (tmp_var[0] == '\0')) {
      val = 0;
    }
    else {
      *(uint16_t *)(uintptr_t)(0x10a) = 99;
      tbc_call((const void *)tb_holdoff_trig_c5391);
      tbc_call((const void *)tb_holdoff_trig_c4ca0);
      tbc_call((const void *)tb_cal_state_c4d32, 2);
      val = ret_dx;
      tbc_call((const void *)tb_cal_state_c4f34);
      val_1 = tbc_call((const void *)acq_task_service_cabb0);
      *(uint16_t *)(uintptr_t)(0xcbe0) = val_1;
      *(uint16_t *)(uintptr_t)(0xcbe2) = val;
      val = 1;
    }
  }
  else {
    val_1 = 0x1e;
    val = 0x8480;
    tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xcbe0),*(uint16_t *)(uintptr_t)(0xcbe2));
    tbc_call((const void *)crt_noop_stub, val,val_1);
    if ((bool)val_2 || ch_1 != ch) {
      tbc_call((const void *)tb_cal_state_c4d32, 3);
      tbc_call((const void *)tb_holdoff_trig_c50ce, 2);
      *(uint16_t *)(uintptr_t)(0xcbd6) = *(uint16_t *)(uintptr_t)(0xbcd4);
      idx_2 = *(int *)(uintptr_t)(0xbdb8);
      idx = *(int *)(uintptr_t)(0xbdbc);
      if (0x27 < idx - idx_2) {
        val_1 = 0;
        val = 0xe;
        val_3 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0xbcdc),*(uint16_t *)(uintptr_t)(0xbcde));
        tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0xbcd8),*(uint16_t *)(uintptr_t)(0xbcda));
        tbc_call((const void *)crt_lower_str_mem_c0cd3, val_3);
        idx_1 = tbc_call((const void *)crt_lower_math32_c0e03, val,val_1);
        if (idx_1 != 0) {
          *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136) = ((idx - idx_2) * 4) / idx_1;
          tbc_call((const void *)tb_bg_cal_solver_c4084);
          for (idx_2 = 0; idx_2 < 3; idx_2 = idx_2 + 2) {
          }
          val_3 = tbc_call((const void *)crt_lower_math32_c0dea, 6,0);
          val = tbc_call((const void *)acq_acq_sweep_c73b9, val_3);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 4) = val;
        }
      }
      tbc_call((const void *)tb_cal_state_c4f34);
      *(uint16_t *)(uintptr_t)(0x10a) = 0;
      val = 1;
    }
    else {
      val = 0;
    }
  }
  return val;
}

/** @brief tb_bg_cal_solver_c4084 @ c000:4084 (phys 0xC4084, 0xC4084..0xC40CF, 76 B) */
void tb_bg_cal_solver_c4084(void)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
  val_3 = 0;
  val_2 = 2;
  idx = *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136);
  idx_1 = idx >> 0xf;
  val_1 = 0;
  val = 0xe;
  tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xbcdc),*(uint16_t *)(uintptr_t)(0xbcde));
  tbc_call((const void *)crt_lower_math32_c0e03, val,val_1);
  tbc_call((const void *)crt_lrem_signed, idx,idx_1);
  idx = tbc_call((const void *)crt_lower_math32_c0e03, val_2,val_3);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 2) = *(int *)(uintptr_t)(0xbdb8) - idx;
  return;
}

/** @brief tb_bg_cal_solver_c40d0 @ c000:40d0 (phys 0xC40D0, 0xC40D0..0xC4161, 146 B) */
void tb_bg_cal_solver_c40d0(void)
{
    uint16_t val = 0;
    uint16_t ret_dx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint8_t val_2 = 0;
    uint32_t val_3 = 0;
    (void)val;
    (void)ret_dx;
    (void)val_1;
    (void)seg_ds;
    (void)val_2;
    (void)val_3;
  tbc_call((const void *)acq_cal_state_c75f2, *(uint16_t *)(uintptr_t)(0xc1b4),*(uint16_t *)(uintptr_t)(0xc1b6),*(uint16_t *)(uintptr_t)(0xc1b8));
  val_1 = ret_dx;
  val = tbc_call((const void *)acq_task_service_cabb0);
  val_2 = 0;
  if (*(int *)(uintptr_t)(0xcce8) != 0) {
    tbc_call((const void *)crt_lower_math32_c0f10, 1,0);
  }
  do {
    val_3 = tbc_call((const void *)acq_task_service_cabce, val,val_1);
    tbc_call((const void *)crt_lower_math32_c0e2b, val_3);
  } while ((bool)val_2);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4000;
  return;
}

/** @brief cal_compute_slope_offset_coeffs @ c000:4163 (phys 0xC4163, 0xC4163..0xC4226, 196 B) */
void cal_compute_slope_offset_coeffs(void)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)word_ptr;
    (void)idx;
    (void)val;
    (void)seg_ds;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *word_ptr = *word_ptr & 0xfffd;
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x192);
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr & 0xfffc;
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr | 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4004;
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(0x192);
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr & 0xfcff;
  word_ptr = (uint16_t *)(uintptr_t)(idx + 0x1c);
  *word_ptr = *word_ptr | 0x100;
  tbc_call((const void *)acq_acq_sweep_c74d4, (int)*(uint32_t *)(uintptr_t)(0x192) + 0x48,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10));
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *word_ptr = *word_ptr & 0xfcff;
  tbc_call((const void *)acq_acq_sweep_c74d4, (int)*(uint32_t *)(uintptr_t)(0x192) + 0x48,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x192) >> 0x10));
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = 0;
  for (idx = 0; idx < 0x100; idx = idx + 1) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1e) = *(uint16_t *)(uintptr_t)(idx * 2 + -0x3d78);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x18) = *(uint16_t *)(uintptr_t)(idx * 2 + -0x3b78);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x40) = 0;
  }
  return;
}

/** @brief tb_cal_state_c4227 @ c000:4227 (phys 0xC4227, 0xC4227..0xC4579, 850 B) */
uint16_t tb_cal_state_c4227(int arg0)
{
    int idx = 0;
    uint16_t val_3 = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    int idx_3 = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    uint8_t val_4 = 0;
    bool flag = 0;
    uint8_t val_5 = 0;
    uint32_t val_6 = 0;
    uint32_t val = 0;
    uint32_t val_1 = 0;
    uint32_t val_2 = 0;
    int slot_1 = 0;
    uint16_t slot_4 = 0;
    uint8_t *frame_buf = 0;
    uint32_t slot_3 = 0;
    uint16_t slot_2 = 0;
    int slot = 0;
    uint8_t sp_slot = 0;
    uint32_t pair_val = 0;
    (void)arg0;
    (void)idx;
    (void)val_3;
    (void)idx_1;
    (void)idx_2;
    (void)idx_3;
    (void)seg_cs;
    (void)seg_ds;
    (void)val_4;
    (void)flag;
    (void)val_5;
    (void)val_6;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)slot_1;
    (void)slot_4;
    (void)frame_buf;
    (void)slot_3;
    (void)slot_2;
    (void)slot;
    (void)sp_slot;
    (void)pair_val;
  idx_2 = 0xd - arg0;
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
    slot_2 = *(uint16_t *)(uintptr_t)(0xc038);
  }
  else {
    slot_2 = *(uint16_t *)(uintptr_t)(0xc036);
  }
  idx = *(int *)(uintptr_t)(0x114) + *(int *)(uintptr_t)(0xc1c2);
  val_4 = idx == 0;
  slot = 0;
  do {
    TBC_HI16(slot_3) = 0;
    TBC_LO16(slot_3) = 0;
    TBC_HI16(frame_buf) = arg0;
    slot_4 = 0x42be;
    TBC_LO16(frame_buf) = seg_cs;
    tbc_call((const void *)tb_cal_state_c3289);
    TBC_HI16(frame_buf) = 0xc328;
    seg_cs = 0xc0cb;
    TBC_LO16(frame_buf) = 0x42c9;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    if (!(bool)val_4) {
      idx_1 = idx_2 >> 0xf;
      TBC_HI16(frame_buf) = 0xc0cb;
      TBC_LO16(frame_buf) = 0x42db;
      TBC_LO16(slot_3) = idx_2;
      TBC_HI16(slot_3) = idx_1;
      val_6 = tbc_call((const void *)crt_lower_math32_c0dea);
      idx_3 = *(int *)(uintptr_t)(0xc6d0) * 4;
      val_5 = *(int *)(uintptr_t)(0xc6d0) << 1 < 0;
      val_4 = idx_3 == 0;
      *(uint16_t *)(uintptr_t)(idx_3 + -0x3e38) = (int)(uintptr_t)val_6;
      *(uint16_t *)(uintptr_t)(idx_3 + -0x3e36) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_6 >> 0x10);
      TBC_LO16(slot_3) = *(int *)(uintptr_t)(0x112);
      TBC_HI16(slot_3) = (int)(uintptr_t)slot_3 >> 0xf;
      TBC_HI16(frame_buf) = 0xc0cb;
      TBC_LO16(frame_buf) = 0x430b;
      frame_buf = (uint8_t  *)tbc_call((const void *)crt_lower_math32_c0f10);
      slot_4 = 0xc0cb;
      slot_1 = 0x4328;
      slot_3 = val_6;
      tbc_call((const void *)crt_lower_math32_c0e1c);
      TBC_HI16(frame_buf) = 0xc0cb;
      TBC_LO16(frame_buf) = 0x432d;
      tbc_call((const void *)crt_lower_math32_c0e2b);
      if (!(bool)val_5) {
        TBC_HI16(frame_buf) = 0x3d;
        TBC_LO16(frame_buf) = 0x900;
        slot_4 = 0xc0cb;
        slot_1 = 0x4348;
        slot_3 = val_6;
        tbc_call((const void *)crt_lower_str_mem_c0cd3);
        TBC_HI16(frame_buf) = 0xc0cb;
        TBC_LO16(frame_buf) = 0x434d;
        tbc_call((const void *)crt_lower_math32_c0e2b);
        if ((bool)val_5 || (bool)val_4) {
          TBC_HI16(slot_3) = 0;
          TBC_LO16(slot_3) = 0x106;
          TBC_HI16(frame_buf) = 0xc0cb;
          TBC_LO16(frame_buf) = 0x437b;
          tbc_call((const void *)crt_lrem_signed);
          TBC_HI16(slot_3) = 500;
          TBC_LO16(slot_3) = 0;
          TBC_HI16(frame_buf) = 0xd;
          TBC_LO16(frame_buf) = 0xc0cb;
          slot_4 = 0x4393;
          pair_val = tbc_call((const void *)crt_lower_math32_c0dea);
          TBC_LO16(frame_buf) = 0xc0cb;
          slot_4 = 0x439a;
          val_6 = tbc_call((const void *)acq_acq_sweep_c739f);
          TBC_LO16(slot_3) = *(int *)(uintptr_t)(0x112);
          TBC_HI16(slot_3) = (int)(uintptr_t)slot_3 >> 0xf;
          TBC_HI16(frame_buf) = 0xc721;
          TBC_LO16(frame_buf) = 0x43b4;
          val = tbc_call((const void *)crt_lower_math32_c0f10);
          slot = 0;
          do {
            TBC_HI16(slot_3) = 0;
            TBC_LO16(slot_3) = 0;
            TBC_HI16(frame_buf) = slot_2;
            TBC_LO16(frame_buf) = 4;
            slot_4 = 0xfff;
            slot_1 = idx;
            val_1 = tbc_call((const void *)timebase_program_and_gate_impl, arg0);
            flag = &sp_slot == (uint8_t *)(uintptr_t)(0x28);
            TBC_HI16(frame_buf) = 0xc2ff;
            TBC_LO16(frame_buf) = 0x4403;
            tbc_call((const void *)crt_lower_math32_c0e2b);
            if (!flag) {
              *(int *)(uintptr_t)(0x734) = arg0;
              *(int *)(uintptr_t)(0x736) = idx;
              *(uint16_t *)(uintptr_t)(0x738) = slot_2;
              *(uint16_t *)(uintptr_t)(0x73a) = (int)(uintptr_t)val_1;
              *(uint16_t *)(uintptr_t)(0x73c) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
              TBC_HI16(frame_buf) = 0xc0cb;
              TBC_LO16(frame_buf) = 0x4437;
              TBC_LO16(slot_3) = idx_2;
              TBC_HI16(slot_3) = idx_1;
              val_1 = tbc_call((const void *)crt_lower_math32_c0dea);
              idx_3 = *(int *)(uintptr_t)(0xc6d0) * 4;
              val_5 = *(int *)(uintptr_t)(0xc6d0) << 1 < 0;
              val_4 = idx_3 == 0;
              *(uint16_t *)(uintptr_t)(idx_3 + -0x3df8) = (int)(uintptr_t)val_1;
              *(uint16_t *)(uintptr_t)(idx_3 + -0x3df6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
              slot_4 = 0xc0cb;
              slot_1 = 0x4463;
              frame_buf = (uint8_t  *)(uintptr_t)(val);
              slot_3 = val_1;
              tbc_call((const void *)crt_lower_math32_c0e1c);
              TBC_HI16(frame_buf) = 0xc0cb;
              TBC_LO16(frame_buf) = 0x4468;
              tbc_call((const void *)crt_lower_math32_c0e2b);
              if (!(bool)val_5) {
                slot_4 = 0xc0cb;
                slot_1 = 0x4483;
                frame_buf = (uint8_t  *)(uintptr_t)(val_6);
                slot_3 = val_1;
                tbc_call((const void *)crt_lower_str_mem_c0cd3);
                TBC_HI16(frame_buf) = 0xc0cb;
                TBC_LO16(frame_buf) = 0x4488;
                tbc_call((const void *)crt_lower_math32_c0e2b);
                if ((bool)val_5 || (bool)val_4) {
                  slot = 0;
                  do {
                    TBC_HI16(slot_3) = 0;
                    TBC_LO16(slot_3) = 0;
                    TBC_HI16(frame_buf) = slot_2;
                    TBC_LO16(frame_buf) = 4;
                    slot_4 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xc1c0) * 2 + -0x3fc4);
                    slot_1 = idx;
                    tbc_call((const void *)timebase_program_and_gate_impl, arg0);
                    val_4 = (uint8_t *)(uintptr_t)(0xfff7) < (uint8_t *)&slot_1;
                    val_5 = &sp_slot == (uint8_t *)(uintptr_t)(0x28);
                    TBC_HI16(frame_buf) = 0xc2ff;
                    TBC_LO16(frame_buf) = 0x44e8;
                    tbc_call((const void *)crt_lower_math32_c0e2b);
                    if (!(bool)val_5) {
                      TBC_HI16(frame_buf) = 0xc0cb;
                      TBC_LO16(frame_buf) = 0x44fa;
                      TBC_LO16(slot_3) = idx_2;
                      TBC_HI16(slot_3) = idx_1;
                      val_2 = tbc_call((const void *)crt_lower_math32_c0dea);
                      slot_4 = 0xc0cb;
                      slot_1 = 0x4517;
                      slot_3 = val_2;
                      frame_buf = (uint8_t  *)(uintptr_t)(val);
                      tbc_call((const void *)crt_lower_math32_c0e1c);
                      TBC_HI16(frame_buf) = 0xc0cb;
                      TBC_LO16(frame_buf) = 0x451c;
                      tbc_call((const void *)crt_lower_math32_c0e2b);
                      if (!(bool)val_4) {
                        slot_4 = 0xc0cb;
                        slot_1 = 0x4537;
                        frame_buf = (uint8_t  *)(uintptr_t)(val_6);
                        slot_3 = val_2;
                        tbc_call((const void *)crt_lower_str_mem_c0cd3);
                        TBC_HI16(frame_buf) = 0xc0cb;
                        TBC_LO16(frame_buf) = 0x453c;
                        tbc_call((const void *)crt_lower_math32_c0e2b);
                        if ((bool)val_4 || (bool)val_5) {
                          TBC_HI16(frame_buf) = 0xc0cb;
                          TBC_LO16(frame_buf) = 0x455c;
                          slot_3 = val_1;
                          val_3 = tbc_call((const void *)crt_lower_math32_c0e1c);
                          *(uint16_t *)(uintptr_t)(((*(int *)(uintptr_t)(0xc1be) + 1) * *(int *)(uintptr_t)(0xc1c0) + *(int *)(uintptr_t)(0xc1c2)) * 2 + -0x372a)
                               = val_3;
                          return 1;
                        }
                      }
                      TBC_HI16(slot_3) = 0x84;
                      TBC_LO16(slot_3) = 0xc0cb;
                      TBC_HI16(frame_buf) = 0x4546;
                      tbc_call((const void *)tb_strobe_delay_c2ac0);
                      return 0;
                    }
                    *(int *)(uintptr_t)(0xc146) = *(int *)(uintptr_t)(0xc146) + 1;
                    flag = slot < 3;
                    slot = slot + 1;
                  } while (flag);
                  TBC_HI16(slot_3) = 0x83;
                  TBC_LO16(slot_3) = 0xc0cb;
                  TBC_HI16(frame_buf) = 0x44b6;
                  tbc_call((const void *)tb_strobe_delay_c2ac0);
                  return 0;
                }
              }
              TBC_HI16(slot_3) = 0x84;
              TBC_LO16(slot_3) = 0xc0cb;
              TBC_HI16(frame_buf) = 0x4492;
              tbc_call((const void *)tb_strobe_delay_c2ac0);
              return 0;
            }
            *(int *)(uintptr_t)(0xc146) = *(int *)(uintptr_t)(0xc146) + 1;
            flag = slot < 3;
            slot = slot + 1;
          } while (flag);
          TBC_HI16(slot_3) = 0x83;
          TBC_LO16(slot_3) = 0xc0cb;
          TBC_HI16(frame_buf) = 0x43d9;
          tbc_call((const void *)tb_strobe_delay_c2ac0);
          return 0;
        }
      }
      TBC_HI16(slot_3) = 0x66;
      TBC_LO16(slot_3) = 0xc0cb;
      TBC_HI16(frame_buf) = 0x4356;
      tbc_call((const void *)tb_strobe_delay_c2ac0);
      return 0;
    }
    *(int *)(uintptr_t)(0xc144) = *(int *)(uintptr_t)(0xc144) + 1;
    val_4 = slot == 3;
    flag = slot < 3;
    slot = slot + 1;
  } while (flag);
  TBC_HI16(slot_3) = 0x65;
  TBC_LO16(slot_3) = 0xc0cb;
  TBC_HI16(frame_buf) = 0x42ad;
  tbc_call((const void *)tb_strobe_delay_c2ac0);
  return 0;
}

/** @brief tb_cal_state_c457b @ c000:457b (phys 0xC457B, 0xC457B..0xC464F, 213 B) */
void tb_cal_state_c457b(void)
{
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0x5d64) == 0) {
    *(uint16_t *)(uintptr_t)(0xc038) = 0x600;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xc038) = 0xa00;
  }
  *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0x11a) + -1) * 2 + -0x3fc4) = 0xfff;
  idx_2 = 0xfff;
  idx = *(int *)(uintptr_t)(0x11a);
  for (idx_1 = *(int *)(uintptr_t)(0x11a) + -2; -1 < idx_1; idx_1 = idx_1 + -1) {
    idx_2 = idx_2 - (int)(uintptr_t)(0x1000 / (uint32_t)(uintptr_t)(idx - 1));
    *(int *)(uintptr_t)(idx_1 * 2 + -0x3fc4) = idx_2;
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

/** @brief tb_bg_cal_solver_c4651 @ c000:4651 (phys 0xC4651, 0xC4651..0xC4691, 65 B) */
void tb_bg_cal_solver_c4651(int *arg0)
{
    int * int_ptr = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)int_ptr;
    (void)seg_ds;
    (void)slot;
  for (slot = 0; int_ptr = arg0, slot < 0x100; slot = slot + 1) {
    arg0 = (int *)CONCAT22(TBC_HI16(arg0),(int *)(uintptr_t)(arg0) + 1);
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xb8f8) + (slot * 2 + 0x400) * 2 + 2) =
         (*int_ptr + -0x800) * 0x10 + 8;
  }
  return;
}

/** @brief tb_bg_cal_solver_c4692 @ c000:4692 (phys 0xC4692, 0xC4692..0xC46D3, 66 B) */
void tb_bg_cal_solver_c4692(int *arg0)
{
    int * int_ptr = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)int_ptr;
    (void)seg_ds;
    (void)slot;
  for (slot = 0; int_ptr = arg0, slot < 0x100; slot = slot + 1) {
    arg0 = (int *)CONCAT22(TBC_HI16(arg0),(int *)(uintptr_t)(arg0) + 1);
    *(int *)(uintptr_t)((slot * 2 + 0x401) * 2 + (int)*(uint32_t *)(uintptr_t)(0xb8f8) + 2) =
         (*int_ptr + -0x80) * 0x100 + 8;
  }
  return;
}

/** @brief tb_bg_cal_solver_c46d4 @ c000:46d4 (phys 0xC46D4, 0xC46D4..0xC48BF, 492 B) */
void tb_bg_cal_solver_c46d4(uint16_t arg0,int arg1)
{
    uint16_t val = 0;
    int reg_cx = 0;
    int idx = 0;
    uint16_t ret_dx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint8_t val_2 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_3 = 0;
    uint16_t slot_2 = 0;
    uint8_t frame_buf [2] = {0};
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)reg_cx;
    (void)idx;
    (void)ret_dx;
    (void)idx_1;
    (void)val_1;
    (void)seg_ds;
    (void)flag;
    (void)val_2;
    (void)ch;
    (void)ch_1;
    (void)val_3;
    (void)slot_2;
    (void)frame_buf;
    (void)slot_1;
    (void)slot;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
  val_3 = *(uint32_t *)(uintptr_t)(((int)(uintptr_t)(uint16_t)*(uint8_t *)(uintptr_t)(0x590) >> 1) * 4 + -0x463a);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
  idx = (int)(uintptr_t)val_3;
  slot_1 = arg0 - 0x900;
  slot = arg1 + -0x3e + (uint16_t)(uintptr_t)(0x8ff < arg0);
  idx_1 = ((*(uint8_t *)(uintptr_t)(0x590) & 1) * 2 + 1) * 10;
  if (*(char *)(uintptr_t)(idx_1 + idx + 0x2a09) == -2) {
    if ((int)(uintptr_t)slot < 0) {
      flag = slot_1 != 0;
      slot_1 = -slot_1;
      slot = -(uint16_t)(uintptr_t)flag - slot;
    }
    if (slot == 0) {
      if (slot_1 == 0) {
        ch_1 = SBORROW2(reg_cx,reg_cx);
        idx = 0;
      }
      else {
        idx_1 = 0x10;
        for (; 0 < (int)(uintptr_t)slot_1; slot_1 = slot_1 << 1) {
          idx_1 = idx_1 + -1;
        }
        idx_1 = idx_1 * 4;
        if ((slot_1 & 0x4000) != 0) {
          idx_1 = idx_1 + 2;
        }
        flag = (slot_1 & 0x2000) != 0;
        idx = idx_1;
        if (flag) {
          idx = idx_1 + 1;
        }
        ch_1 = flag && SCARRY2(idx_1,1);
      }
    }
    else {
      idx = 0x20;
      while (0 < (int)(uintptr_t)slot) {
        idx = idx + -1;
        slot_2 = 0;
        tbc_call((const void *)crt_lower_math32_c0dea, 1);
        slot = ret_dx;
      }
      idx = idx * 4;
      if ((slot & 0x4000) != 0) {
        idx = idx + 2;
      }
      ch_1 = false;
      if ((slot & 0x2000) != 0) {
        ch_1 = SCARRY2(idx,1);
        idx = idx + 1;
      }
    }
    ch = idx << 8 < 0;
    val_2 = idx << 8 == 0;
    slot_2 = 0;
    val_1 = 1;
    tbc_call((const void *)crt_lrem_signed, 3,0);
    val_3 = tbc_call((const void *)crt_lower_math32_c0e03, val_1);
    slot_2 = 0x3d;
    tbc_call((const void *)crt_noop_stub, 0x900);
    if (!(bool)val_2 && ch_1 == ch) {
      idx = -(int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
      val = (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 != 0);
      ch_1 = SBORROW2(idx,val);
      idx = idx - val;
      val_3 = CONCAT22(idx,-(int)(uintptr_t)val_3);
      ch = idx < 0;
    }
  }
  else {
    slot_2 = ((uint16_t)*(uint8_t *)(uintptr_t)(idx_1 + idx + 0x2a09) * 5) / 2;
    val_3 = tbc_call((const void *)crt_lrem_signed, 0x7ffe,0);
    val_3 = tbc_call((const void *)acq_acq_sweep_c73b9, val_3);
    ch_1 = SCARRY2((int)(uintptr_t)&slot_2,2);
    ch = (int)(uintptr_t)frame_buf < 0;
  }
  slot_4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
  slot_5 = (uint16_t)(uintptr_t)val_3;
  slot_2 = 0;
  tbc_call((const void *)crt_noop_stub, 0x7aff);
  if (ch_1 == ch) {
    slot_2 = slot_4;
    tbc_call((const void *)crt_noop_stub, slot_5);
    if (ch_1 == ch) {
      slot_3 = slot_5;
    }
    else {
      slot_3 = 0x8501;
    }
  }
  else {
    slot_3 = 0x7aff;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xb8f8) + (*(int *)(uintptr_t)(0xc022) * 2 + 0x801) * 2 + 2) = slot_3;
  *(int *)(uintptr_t)(0xc022) = *(int *)(uintptr_t)(0xc022) + 1;
  if (*(int *)(uintptr_t)(0xc022) == 0x100) {
    *(uint16_t *)(uintptr_t)(0xc022) = 0;
  }
  return;
}

/** @brief tb_bg_cal_solver_c48c0 @ c000:48c0 (phys 0xC48C0, 0xC48C0..0xC49F6, 311 B) */
void tb_bg_cal_solver_c48c0(void)
{
    uint16_t seg_ds = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t slot = 0;
    (void)seg_ds;
    (void)ch;
    (void)ch_1;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)slot;
  val = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0xcbd8),*(uint16_t *)(uintptr_t)(0xcbda));
  tbc_call((const void *)crt_lrem_signed, 0x19,0);
  val = tbc_call((const void *)crt_lower_str_mem_c0cd3, val);
  tbc_call((const void *)crt_lrem_signed, 1000,0);
  tbc_call((const void *)crt_lower_str_mem_c0cd3, val);
  ch_1 = '\0';
  ch = '\0';
  val = tbc_call((const void *)crt_lrem_signed, 1000,0);
  val_4 = 0;
  val_3 = 4;
  val_2 = 0;
  val_1 = 0x3fff;
  tbc_call((const void *)crt_lower_math32_c0e03, 3,0);
  tbc_call((const void *)crt_lrem_signed, val_1,val_2);
  tbc_call((const void *)crt_lower_math32_c0d1b, val);
  val = tbc_call((const void *)crt_lower_math32_c0dea, val_3,val_4);
  slot = (uint16_t)(uintptr_t)val;
  tbc_call((const void *)crt_noop_stub, 0x7aff,0);
  if (ch == ch_1) {
    tbc_call((const void *)crt_noop_stub, val);
    if (ch != ch_1) {
      slot = 0x8501;
    }
  }
  else {
    slot = 0x7aff;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xb8f8) + (*(int *)(uintptr_t)(0xc024) * 2 + 0x800) * 2 + 2) = slot;
  *(int *)(uintptr_t)(0xc024) = *(int *)(uintptr_t)(0xc024) + 1;
  if (*(int *)(uintptr_t)(0xc024) == 0x100) {
    *(uint16_t *)(uintptr_t)(0xc024) = 0;
  }
  return;
}

/** @brief cal_ramp_linearity_step @ c000:49f7 (phys 0xC49F7, 0xC49F7..0xC4C7A, 644 B) */
void cal_ramp_linearity_step(void)
{
    uint16_t val = 0;
    int idx_3 = 0;
    bool flag_1 = 0;
    bool flag_2 = 0;
    bool flag_3 = 0;
    int idx_4 = 0;
    uint16_t val_6 = 0;
    uint16_t val_7 = 0;
    int ret_dx = 0;
    int idx_5 = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint32_t val_2 = 0;
    uint32_t val_3 = 0;
    uint32_t val_4 = 0;
    uint32_t val_5 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint16_t slot_7 = 0;
    (void)val;
    (void)idx_3;
    (void)flag_1;
    (void)flag_2;
    (void)flag_3;
    (void)idx_4;
    (void)val_6;
    (void)val_7;
    (void)ret_dx;
    (void)idx_5;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)val_1;
    (void)seg_ds;
    (void)flag;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_7;
  idx = *(int *)(uintptr_t)(0x11a);
  while (idx = idx + -1, -1 < idx) {
    val = *(uint16_t *)(uintptr_t)(idx * 2 + -0x352a);
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x41de) = 0;
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x41dc) = val;
  }
  idx_4 = *(int *)(uintptr_t)(0x11a) + -2;
  idx = *(int *)(uintptr_t)(0xc03c);
  idx_3 = *(int *)(uintptr_t)(0xc03e);
  slot_6 = *(uint16_t *)(uintptr_t)(idx_4 * 4 + -0x41de);
  slot_5 = *(uint16_t *)(uintptr_t)(idx_4 * 4 + -0x41dc);
  val_2 = tbc_call((const void *)crt_lower_math32_c0dea, 8,0);
  val_7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  idx_1 = (idx_4 + -1) * 4;
  slot_1 = *(uint16_t *)(uintptr_t)(idx_1 + -0x41de);
  slot = *(uint16_t *)(uintptr_t)(idx_1 + -0x41dc);
  slot_7 = *(uint16_t *)(uintptr_t)(idx_4 * 2 + -0x3fc4);
  tbc_call((const void *)crt_lower_math32_c0e1c, slot_6,slot_5);
  val_3 = tbc_call((const void *)crt_lower_math32_c0f10, 1,0);
  flag_2 = false;
  flag_3 = false;
  flag_1 = false;
  idx_1 = 0xff;
  slot_4 = slot_7;
  slot_3 = slot_6;
  slot_2 = slot_5;
  do {
    if (idx_1 < 0) {
      if (flag_1) {
        tbc_call((const void *)tb_strobe_delay_c2ac0, 0x7e);
        *(uint16_t *)(uintptr_t)(0xc02c) = 1;
      }
      else if (flag_2) {
        tbc_call((const void *)tb_strobe_delay_c2ac0, 0x7d);
        *(uint16_t *)(uintptr_t)(0xc02c) = 1;
      }
      else if (flag_3) {
        tbc_call((const void *)tb_strobe_delay_c2ac0, 0x18);
      }
      return;
    }
    flag = CARRY2(slot_6,(uint16_t)(uintptr_t)val_2);
    slot_6 = slot_6 + (uint16_t)(uintptr_t)val_2;
    val_1 = (uint16_t)(uintptr_t)flag;
    val_6 = slot_5 + val_7;
    flag = CARRY2(slot_5,val_7) || CARRY2(val_6,val_1);
    slot_5 = val_6 + val_1;
    tbc_call((const void *)crt_lower_math32_c0e2b, slot_1,slot);
    idx_5 = idx_4;
    val_1 = slot_1;
    val_6 = slot;
    if (flag) {
      do {
        slot = val_6;
        slot_1 = val_1;
        slot_3 = slot_1;
        slot_2 = slot;
        slot_7 = slot_7 - (idx_3 - idx);
        idx_4 = idx_5 + -1;
        if (idx_4 == 0) {
          tbc_call((const void *)tb_strobe_delay_c2ac0, 0x7a);
          *(uint16_t *)(uintptr_t)(0xc02c) = 1;
          return;
        }
        idx_2 = (idx_5 + -2) * 4;
        flag = (idx_5 + -2) * 2 < 0;
        val_1 = *(uint16_t *)(uintptr_t)(idx_2 + -0x41de);
        val_6 = *(uint16_t *)(uintptr_t)(idx_2 + -0x41dc);
        tbc_call((const void *)crt_lower_math32_c0e2b, val_1,val_6);
        idx_5 = idx_4;
      } while (flag);
      tbc_call((const void *)crt_lower_math32_c0e1c, slot_1,slot);
      val_3 = tbc_call((const void *)crt_lower_math32_c0f10, 1,0);
      slot_1 = val_1;
      slot = val_6;
    }
    val_5 = val_3;
    val_4 = tbc_call((const void *)crt_lower_math32_c0e1c, slot_3,slot_2);
    tbc_call((const void *)crt_lrem_signed, val_4);
    val_5 = tbc_call((const void *)crt_lower_str_mem_c0cd3, val_5);
    tbc_call((const void *)acq_acq_sweep_c739f, val_5);
    val_1 = slot_7 - ret_dx;
    *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x3d78) = val_1;
    if (val_1 < 0x1000) {
      val_6 = ((slot_4 - val_1) * 0x20) / 5;
      idx_5 = idx_1 * 2;
      *(uint16_t *)(uintptr_t)(idx_5 + -0x3b78) = val_6;
      if (0xff < val_6) {
        if ((*(int *)(uintptr_t)(idx_5 + -0x3b78) < -0x40) || (0x140 < *(int *)(uintptr_t)(idx_5 + -0x3b78))) {
          flag_2 = true;
        }
        else {
          flag_3 = true;
          if (*(int *)(uintptr_t)(idx_1 * 2 + -0x3b78) < 0) {
            *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x3b78) = 0;
          }
          else {
            *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x3b78) = 0xff;
          }
        }
      }
    }
    else {
      flag_1 = true;
    }
    idx_1 = idx_1 + -1;
    slot_4 = val_1;
  } while( true );
}

/** @brief tb_cal_state_c4c7b @ c000:4c7b (phys 0xC4C7B, 0xC4C7B..0xC4C9F, 37 B) */
void tb_cal_state_c4c7b(int arg0)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)seg_ds;
  tbc_call((const void *)tb_cal_state_c4d32, arg0);
  val = tbc_call((const void *)tb_holdoff_trig_c50ce, arg0 + -1);
  *(uint16_t *)(uintptr_t)(0xc034) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x26) = val;
  return;
}

/** @brief tb_holdoff_trig_c4ca0 @ c000:4ca0 (phys 0xC4CA0, 0xC4CA0..0xC4D31, 146 B) */
void tb_holdoff_trig_c4ca0(void)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)word_ptr;
    (void)val;
    (void)idx;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xc02e) = 0x10;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *word_ptr = *word_ptr | 0x10;
  val = tbc_call((const void *)tb_holdoff_trig_c529e);
  idx = tbc_call((const void *)tb_holdoff_trig_c537d, val);
  val = tbc_call((const void *)tb_holdoff_trig_c5325, idx);
  *(uint16_t *)(uintptr_t)(0xbdd0) = val;
  val = tbc_call((const void *)tb_holdoff_trig_c5325, idx);
  *(uint16_t *)(uintptr_t)(0xbdd2) = val;
  val = tbc_call((const void *)tb_holdoff_trig_c5325, idx + -0x96);
  *(uint16_t *)(uintptr_t)(0xbdd4) = val;
  val = tbc_call((const void *)tb_holdoff_trig_c5325, idx + -0x96);
  *(uint16_t *)(uintptr_t)(0xbdd6) = val;
  val = tbc_call((const void *)tb_holdoff_trig_c5325, idx + 0x96);
  *(uint16_t *)(uintptr_t)(0xbdd8) = val;
  val = tbc_call((const void *)tb_holdoff_trig_c5325, idx + 0x96);
  *(uint16_t *)(uintptr_t)(0xbdda) = val;
  return;
}

/** @brief tb_cal_state_c4d32 @ c000:4d32 (phys 0xC4D32, 0xC4D32..0xC4F33, 514 B) */
void tb_cal_state_c4d32(int arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_5 = 0;
    int idx_3 = 0;
    int idx = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)idx_1;
    (void)idx_2;
    (void)seg_ds;
    (void)val_5;
    (void)idx_3;
    (void)idx;
  val = *(uint16_t *)(uintptr_t)(0xc032);
  val_1 = *(uint16_t *)(uintptr_t)(0xc030);
  val_2 = *(uint16_t *)(uintptr_t)(0xc034);
  val_3 = *(uint16_t *)(uintptr_t)(0x118);
  idx_2 = 0xd - *(int *)(uintptr_t)(0xfe);
  *(uint16_t *)(uintptr_t)(0xc02e) = 0x10;
  *(int *)(uintptr_t)(0x118) = *(int *)(uintptr_t)(0x118) + 0x30d;
  idx_1 = idx_2 >> 0xf;
  idx_3 = idx_2;
  idx = idx_1;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_5 = tbc_call((const void *)crt_lower_math32_c0dea, idx_3,idx);
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4328) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4326) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc02e) = 0;
  *(uint16_t *)(uintptr_t)(0xc034) = 0;
  idx_3 = idx_2;
  idx = idx_1;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_5 = tbc_call((const void *)crt_lower_math32_c0dea, idx_3,idx);
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4318) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4316) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0xff;
  idx_3 = idx_2;
  idx = idx_1;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_5 = tbc_call((const void *)crt_lower_math32_c0dea, idx_3,idx);
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4308) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4306) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0;
  idx_3 = idx_2;
  idx = idx_1;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_5 = tbc_call((const void *)crt_lower_math32_c0dea, idx_3,idx);
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42f8) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42f6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0xff;
  idx_3 = idx_2;
  idx = idx_1;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_5 = tbc_call((const void *)crt_lower_math32_c0dea, idx_3,idx);
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42e8) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42e6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0;
  idx_3 = idx_2;
  idx = idx_1;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_5 = tbc_call((const void *)crt_lower_math32_c0dea, idx_3,idx);
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42d8) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42d6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc034) = 0xff;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_5 = tbc_call((const void *)crt_lower_math32_c0dea, idx_2,idx_1);
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42c8) = (int)(uintptr_t)val_5;
  *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x42c6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
  val_4 = tbc_call((const void *)tb_holdoff_trig_c529e);
  *(uint16_t *)(uintptr_t)(arg0 * 2 + -0x4332) = val_4;
  arg0 = arg0 * 4;
  val_5 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(arg0 + -0x42d8),*(uint16_t *)(uintptr_t)(arg0 + -0x42d6));
  tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(arg0 + -0x42c8),*(uint16_t *)(uintptr_t)(arg0 + -0x42c6));
  val_5 = tbc_call((const void *)crt_lower_str_mem_c0cd3, val_5);
  val_4 = tbc_call((const void *)acq_acq_sweep_c73b9, val_5);
  *(uint16_t *)(uintptr_t)(0xbcd6) = val_4;
  *(uint16_t *)(uintptr_t)(0xc032) = val;
  *(uint16_t *)(uintptr_t)(0xc030) = val_1;
  *(uint16_t *)(uintptr_t)(0xc034) = val_2;
  *(uint16_t *)(uintptr_t)(0x118) = val_3;
  return;
}

/** @brief tb_cal_state_c4f34 @ c000:4f34 (phys 0xC4F34, 0xC4F34..0xC5018, 229 B) */
void tb_cal_state_c4f34(void)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_3 = 0;
    uint32_t val_4 = 0;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
    (void)val_3;
    (void)val_4;
  val = *(uint16_t *)(uintptr_t)(0xc032);
  val_1 = *(uint16_t *)(uintptr_t)(0xc030);
  val_2 = *(uint16_t *)(uintptr_t)(0x118);
  *(uint16_t *)(uintptr_t)(0x118) = 0x10;
  *(uint16_t *)(uintptr_t)(0xc02e) = 0x10;
  idx_1 = 0xd - *(int *)(uintptr_t)(0xfe);
  idx = idx_1 >> 0xf;
  tbc_call((const void *)tb_cal_state_c2867, *(uint16_t *)(uintptr_t)(0xfe));
  val_3 = tbc_call((const void *)crt_lower_math32_c0dea, idx_1,idx);
  *(uint16_t *)(uintptr_t)(0xc02e) = 0;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22);
  *word_ptr = *word_ptr & 0xffef;
  *(uint16_t *)(uintptr_t)(0xc032) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x36) = val;
  *(uint16_t *)(uintptr_t)(0xc030) = val_1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = val_1;
  *(uint16_t *)(uintptr_t)(0x118) = val_2;
  idx = tbc_call((const void *)tb_holdoff_trig_c537d, *(uint16_t *)(uintptr_t)(0xcbd6));
  val_4 = tbc_call((const void *)crt_lower_math32_c0e1c, val_3);
  idx_1 = tbc_call((const void *)acq_acq_sweep_c73b9, val_4);
  tbc_call((const void *)tb_cal_state_c522f, val_3);
  tbc_call((const void *)tb_holdoff_trig_c5325, idx - idx_1);
  tbc_call((const void *)cal_ramp_linearity_sweep_impl, *(uint16_t *)(uintptr_t)(0xfe));
  return;
}

/** @brief tb_holdoff_trig_c5019 @ c000:5019 (phys 0xC5019, 0xC5019..0xC50CD, 181 B) */
uint16_t tb_holdoff_trig_c5019(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3)
{
    int idx = 0;
    uint16_t val = 0;
    int idx_1 = 0;
    bool flag = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)idx;
    (void)val;
    (void)idx_1;
    (void)flag;
    (void)ch;
    (void)ch_1;
    (void)val_1;
  val_1 = tbc_call((const void *)crt_lower_math32_c0e1c, arg2,arg3);
  idx_1 = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  idx = (int)(uintptr_t)val_1;
  if ((idx_1 == 0) && (-1 < idx)) {
    ch_1 = '\0';
    ch = idx < 0;
    flag = idx == 0;
    if (flag) {
      tbc_call((const void *)crt_noop_stub, 0,0);
      if (flag || ch_1 != ch) {
        val = 0x100;
      }
      else {
        val = 0xffff;
      }
    }
    else {
      val_1 = tbc_call((const void *)crt_lrem_signed, 0xff,0);
      val = tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
    }
  }
  else if ((idx_1 == -1) && (idx < 0)) {
    val_1 = tbc_call((const void *)crt_lrem_signed, 0xff,0);
    val = tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
  }
  else {
    tbc_call((const void *)crt_lrem_signed, 0xff,0);
    val = tbc_call((const void *)crt_lower_math32_c0d1b, val_1);
  }
  return val;
}

/** @brief tb_holdoff_trig_c50ce @ c000:50ce (phys 0xC50CE, 0xC50CE..0xC522E, 352 B) */
void tb_holdoff_trig_c50ce(int arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
    (void)val_2;
  idx_1 = (arg0 + 1) * 4;
  idx = arg0 << 2;
  val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx_1 + -0x4328),*(uint16_t *)(uintptr_t)(idx_1 + -0x4326));
  *(uint16_t *)(uintptr_t)(idx + -0x42b8) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + -0x42b6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx_1 + -0x4318),*(uint16_t *)(uintptr_t)(idx_1 + -0x4316));
  *(uint16_t *)(uintptr_t)(idx + -0x42a8) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + -0x42a6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx_1 + -0x4308),*(uint16_t *)(uintptr_t)(idx_1 + -0x4306));
  *(uint16_t *)(uintptr_t)(idx + -0x4298) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + -0x4296) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx_1 + -0x42f8),*(uint16_t *)(uintptr_t)(idx_1 + -0x42f6));
  *(uint16_t *)(uintptr_t)(idx + -0x4288) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + -0x4286) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx_1 + -0x42e8),*(uint16_t *)(uintptr_t)(idx_1 + -0x42e6));
  *(uint16_t *)(uintptr_t)(idx + -0x4278) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + -0x4276) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx_1 + -0x42d8),*(uint16_t *)(uintptr_t)(idx_1 + -0x42d6));
  *(uint16_t *)(uintptr_t)(idx + -17000) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + -0x4266) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx_1 + -0x42c8),*(uint16_t *)(uintptr_t)(idx_1 + -0x42c6));
  *(uint16_t *)(uintptr_t)(idx + -0x4258) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(idx + -0x4256) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val = tbc_call((const void *)tb_holdoff_trig_c5019, *(uint16_t *)(uintptr_t)(idx + -0x42a8),*(uint16_t *)(uintptr_t)(idx + -0x42a6));
  *(uint16_t *)(uintptr_t)(arg0 * 2 + -0x4248) = val;
  val_1 = tbc_call((const void *)tb_holdoff_trig_c5019, *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4288),
                        *(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4286));
  *(uint16_t *)(uintptr_t)(arg0 * 2 + -0x4240) = val_1;
  val_1 = tbc_call((const void *)tb_holdoff_trig_c5019, *(uint16_t *)(uintptr_t)(arg0 * 4 + -17000),*(uint16_t *)(uintptr_t)(arg0 * 4 + -0x4266));
  *(uint16_t *)(uintptr_t)(arg0 * 2 + -0x4238) = val_1;
  tbc_call((const void *)tb_holdoff_trig_c5435, val);
  return;
}

/** @brief tb_cal_state_c522f @ c000:522f (phys 0xC522F, 0xC522F..0xC529D, 111 B) */
void tb_cal_state_c522f(uint16_t arg0,uint16_t arg1,int arg2)
{
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t seg_ds = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)seg_ds;
    (void)val;
    (void)val_1;
    (void)idx_3;
  idx_3 = *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 2);
  val_1 = 0;
  val = 7;
  tbc_call((const void *)crt_lrem_signed, arg2,arg2 >> 0xf);
  idx = tbc_call((const void *)crt_lower_math32_c0e03, val,val_1);
  val_1 = 0;
  val = 2;
  idx_1 = *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136);
  idx_2 = idx_1 >> 0xf;
  tbc_call((const void *)crt_lower_math32_c0e03, 0xd,0);
  tbc_call((const void *)crt_lrem_signed, idx_1,idx_2);
  idx_1 = tbc_call((const void *)crt_lower_math32_c0e03, val,val_1);
  val = tbc_call((const void *)tb_holdoff_trig_c5435, idx_3 + idx + idx_1);
  *(uint16_t *)(uintptr_t)(0xc034) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x26) = val;
  return;
}

/** @brief tb_holdoff_trig_c529e @ c000:529e (phys 0xC529E, 0xC529E..0xC52C3, 38 B) */
int tb_holdoff_trig_c529e(void)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t slot = 0;
    (void)idx;
    (void)idx_1;
    (void)slot;
  idx_1 = 0;
  for (slot = 0; slot < 2; slot = slot + 1) {
    idx = tbc_call((const void *)tb_holdoff_trig_c52c4);
    idx_1 = idx_1 + idx;
  }
  return idx_1 >> 1;
}

/** @brief tb_holdoff_trig_c52c4 @ c000:52c4 (phys 0xC52C4, 0xC52C4..0xC5324, 97 B) */
int tb_holdoff_trig_c52c4(void)
{
    bool flag = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)flag;
    (void)idx;
    (void)seg_ds;
    (void)slot;
  slot = 0;
  do {
    if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x1000) == 0) break;
    idx = slot + 1;
    flag = slot < 0x100;
    slot = idx;
  } while (flag);
  if (slot < 0x100) {
    idx = (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2c) >> 6 & 3) +
            (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2c) & 0xff) * 4;
  }
  else {
    idx = 0;
  }
  return idx;
}

/** @brief tb_holdoff_trig_c5325 @ c000:5325 (phys 0xC5325, 0xC5325..0xC537C, 88 B) */
int tb_holdoff_trig_c5325(int arg0,int arg1,int arg2)
{
    int idx = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
  idx = (arg0 * -4) / 0x2b - (arg2 * (((arg1 * 3 + 0x1d4c >> 2) * 0xd) / 0x7d)) / 0x7d;
  if (idx < 1) {
    idx = 0;
  }
  else if (0xfe < idx) {
    idx = 0xff;
  }
  return idx;
}

/** @brief tb_holdoff_trig_c537d @ c000:537d (phys 0xC537D, 0xC537D..0xC5390, 20 B) */
int tb_holdoff_trig_c537d(int arg0)
{
    (void)arg0;
  return (arg0 + -0x1de) * 7;
}

/** @brief tb_holdoff_trig_c5391 @ c000:5391 (phys 0xC5391, 0xC5391..0xC5434, 164 B) */
void tb_holdoff_trig_c5391(void)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t reg_dx = 0;
    uint16_t ret_dx = 0;
    uint16_t seg_ds = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_2 = 0;
    int slot = 0;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)reg_dx;
    (void)ret_dx;
    (void)seg_ds;
    (void)ch;
    (void)ch_1;
    (void)val_2;
    (void)slot;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *word_ptr = *word_ptr & 0xff8f;
  word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c);
  *word_ptr = *word_ptr & 0xff7f;
  if (*(int *)(uintptr_t)(0x108) == 0) {
    for (slot = 0; slot < 0x80; slot = slot + 1) {
    }
  }
  else {
    word_ptr = (uint16_t *)(uintptr_t)(0xb3fc);
    ch_1 = '\0';
    *word_ptr = *word_ptr & 0xff7f;
    ch = (int)*word_ptr < 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
    val = tbc_call((const void *)acq_task_service_cabb0);
    do {
      val_2 = tbc_call((const void *)acq_task_service_cabce, val,reg_dx);
      tbc_call((const void *)crt_noop_stub, val_2);
    } while (ch_1 != ch);
    word_ptr = (uint16_t *)(uintptr_t)(0xb3fc);
    ch_1 = '\0';
    *word_ptr = *word_ptr | 0x80;
    ch = (int)*word_ptr < 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
    val = ret_dx;
    val_1 = tbc_call((const void *)acq_task_service_cabb0);
    do {
      val_2 = tbc_call((const void *)acq_task_service_cabce, val_1,val);
      tbc_call((const void *)crt_noop_stub, val_2);
    } while (ch_1 != ch);
  }
  return;
}

/** @brief tb_holdoff_trig_c5435 @ c000:5435 (phys 0xC5435, 0xC5435..0xC54AF, 123 B) */
uint16_t tb_holdoff_trig_c5435(uint16_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  *(int *)(uintptr_t)(0xbdde) = *(int *)(uintptr_t)(0xbdde) + 1;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xbddc) * 2 + -0x41fe) = arg0;
  tbc_call((const void *)rtos_int1f_wrapper_c1951, 0xbde0,seg_ds);
  *(int *)(uintptr_t)(0xbddc) = *(int *)(uintptr_t)(0xbddc) + 1;
  if (*(int *)(uintptr_t)(0xbddc) == 0x10) {
    *(uint16_t *)(uintptr_t)(0xbddc) = 0;
  }
  if (0xff < arg0) {
    if ((*(int *)(uintptr_t)(0x10a) == 0) && (*(int *)(uintptr_t)(0xccea) != 0)) {
      tbc_call((const void *)tb_strobe_delay_c2ac0, 0x12);
    }
    if ((int)(uintptr_t)arg0 < 0) {
      arg0 = 0;
    }
    else {
      arg0 = 0xff;
    }
  }
  return arg0;
}

/** @brief tb_holdoff_trig_c54b1 @ c000:54b1 (phys 0xC54B1, 0xC54B1..0xC54F9, 73 B) */
int tb_holdoff_trig_c54b1(int arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    idx = 0;
  }
  else {
    idx = 4;
  }
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    idx_1 = 0;
  }
  else {
    idx_1 = 4;
  }
  if (idx_1 + arg0 < 8) {
    idx_1 = 0;
  }
  else {
    idx_1 = 0xc;
  }
  return (arg0 + idx >> 1) + idx_1;
}

/** @brief tb_holdoff_trig_c54fa @ c000:54fa (phys 0xC54FA, 0xC54FA..0xC5580, 134 B) */
void tb_holdoff_trig_c54fa(int arg0,uint16_t arg1)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    idx = 0;
  }
  else {
    idx = 4;
  }
  if (arg0 + idx < 8) {
    if (*(int *)(uintptr_t)(0x5d62) == 0) {
      idx = 0;
    }
    else {
      idx = 4;
    }
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + (arg0 + idx) * 8 + 0x7000) = arg1;
  }
  else {
    if (*(int *)(uintptr_t)(0x5d62) == 0) {
      idx = 0;
    }
    else {
      idx = 4;
    }
    *(uint16_t *)(uintptr_t)(((arg0 + idx) * 4 + 0x60) * 2 + (int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7000) =
         arg1;
  }
  return;
}

/** @brief tb_holdoff_trig_c5581 @ c000:5581 (phys 0xC5581, 0xC5581..0xC5623, 163 B) */
uint16_t tb_holdoff_trig_c5581(uint16_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    uint16_t val_2 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
    (void)val_1;
    (void)val_2;
    (void)sp_slot;
  tbc_call((const void *)tb_holdoff_trig_c54fa, arg0);
  for (idx_1 = 0; val_1 = idx_1 == 3, idx_1 < 3; idx_1 = idx_1 + 1) {
    val_2 = 0;
    val = 0;
    tbc_call((const void *)tb_holdoff_trig_c54b1, arg0);
    tbc_call((const void *)timebase_program_and_gate_impl, *(uint16_t *)(uintptr_t)(0x734));
    val_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x12);
    tbc_call((const void *)crt_noop_stub, val,val_2);
    if (!(bool)val_1) break;
    *(int *)(uintptr_t)(0xbccc) = *(int *)(uintptr_t)(0xbccc) + 1;
  }
  tbc_call((const void *)crt_noop_stub, 0,0);
  if ((bool)val_1) {
    val = 0;
  }
  else {
    idx_1 = *(int *)(uintptr_t)(0x734) + -5;
    idx = idx_1 >> 0xf;
    val_2 = 0;
    val = 0x3d09;
    tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0x73a),*(uint16_t *)(uintptr_t)(0x73c));
    tbc_call((const void *)crt_lrem_signed, val,val_2);
    val = tbc_call((const void *)crt_lower_math32_c0f10, idx_1,idx);
  }
  return val;
}

/** @brief tb_holdoff_trig_c5624 @ c000:5624 (phys 0xC5624, 0xC5624..0xC56CE, 171 B) */
uint16_t tb_holdoff_trig_c5624(uint16_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    uint16_t val_2 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)seg_ds;
    (void)val_1;
    (void)val_2;
    (void)sp_slot;
  tbc_call((const void *)tb_holdoff_trig_c54fa, arg0);
  for (idx = 0; val_1 = idx == 3, idx < 3; idx = idx + 1) {
    val_2 = 0;
    val = 0;
    tbc_call((const void *)tb_holdoff_trig_c54b1, arg0);
    tbc_call((const void *)timebase_program_and_gate_impl, *(uint16_t *)(uintptr_t)(0x734));
    val_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x12);
    tbc_call((const void *)crt_noop_stub, val,val_2);
    if (!(bool)val_1) break;
    *(int *)(uintptr_t)(0xbccc) = *(int *)(uintptr_t)(0xbccc) + 1;
  }
  tbc_call((const void *)crt_noop_stub, 0,0);
  if ((bool)val_1) {
    val = 0;
  }
  else {
    tbc_call((const void *)crt_lower_math32_c0dea, 0xd - *(int *)(uintptr_t)(0x734),0xd - *(int *)(uintptr_t)(0x734) >> 0xf);
    val = tbc_call((const void *)tb_strobe_delay_c2f91, *(uint16_t *)(uintptr_t)(0x734));
  }
  return val;
}

/** @brief tb_holdoff_trig_c56cf @ c000:56cf (phys 0xC56CF, 0xC56CF..0xC5A60, 914 B) */
void tb_holdoff_trig_c56cf(void)
{
    uint16_t * word_ptr = 0;
    int * int_ptr = 0;
    uint16_t val_4 = 0;
    bool flag_3 = 0;
    uint16_t val_5 = 0;
    int idx_1 = 0;
    uint16_t val_6 = 0;
    uint16_t val_7 = 0;
    int idx_2 = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint8_t val = 0;
    uint8_t flag_1 = 0;
    char ch = 0;
    uint8_t flag_2 = 0;
    char ch_1 = 0;
    uint32_t val_1 = 0;
    uint32_t val_2 = 0;
    uint16_t val_3 = 0;
    uint8_t frame_buf [2] = {0};
    int slot_3 = 0;
    uint16_t slot_5 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_6 = 0;
    uint8_t sp_slot = 0;
    uint8_t sp_slot_1 = 0;
    (void)word_ptr;
    (void)int_ptr;
    (void)val_4;
    (void)flag_3;
    (void)val_5;
    (void)idx_1;
    (void)val_6;
    (void)val_7;
    (void)idx_2;
    (void)idx;
    (void)seg_ds;
    (void)flag;
    (void)val;
    (void)flag_1;
    (void)ch;
    (void)flag_2;
    (void)ch_1;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)frame_buf;
    (void)slot_3;
    (void)slot_5;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_4;
    (void)slot_6;
    (void)sp_slot;
    (void)sp_slot_1;
  flag_3 = false;
  if (0 < *(int *)(uintptr_t)(0x72e)) {
    tbc_call((const void *)tb_holdoff_trig_c5af5);
  }
  flag_2 = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x590);
  val_7 = (uint16_t)(uintptr_t)flag_2;
  val_2 = *(uint32_t *)(uintptr_t)(((int)(uintptr_t)val_7 >> 1) * 4 + -0x463a);
  flag = val_7 == 0;
  tbc_call((const void *)crt_noop_stub, 0);
  if (!flag) {
    val_4 = *(uint16_t *)(uintptr_t)(val_7 * 2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 4);
    slot_6 = val_4 >> 8;
    tbc_call((const void *)acq_acq_table_d167b);
    val_3 = 0;
    val_1 = tbc_call((const void *)tb_holdoff_trig_c5581, val_7 << 1);
    val_5 = (uint16_t)(uintptr_t)val_1;
    flag = &sp_slot == (uint8_t *)(uintptr_t)(0x40);
    tbc_call((const void *)crt_noop_stub, val_3);
    if (flag) {
      if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + (flag_2 & 1) * 0x94 + 0x2a66) & 0x100) != 0) {
        tbc_call((const void *)tb_holdoff_trig_c5a61, val_5);
      }
    }
    else {
      if (*(char *)(uintptr_t)(val_7 + 0x84e) < '\x10') {
        *(char *)(uintptr_t)(val_7 + 0x84e) = *(char *)(uintptr_t)(val_7 + 0x84e) + '\x01';
      }
      idx_1 = (int)*(char *)(uintptr_t)(val_7 + 0x84e);
      idx = val_7 * 4;
      tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx + 0x73e),*(uint16_t *)(uintptr_t)(idx + 0x740));
      val_2 = tbc_call((const void *)crt_lower_math32_c0d1b, idx_1);
      idx_2 = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      word_ptr = (uint16_t *)(uintptr_t)(idx + 0x73e);
      val_6 = *word_ptr;
      *word_ptr = *word_ptr + (uint16_t)(uintptr_t)val_2;
      int_ptr = (int *)(uintptr_t)(idx + 0x740);
      val_6 = (uint16_t)(uintptr_t)CARRY2(val_6,(uint16_t)(uintptr_t)val_2);
      idx_1 = *int_ptr + idx_2;
      flag_2 = SCARRY2(*int_ptr,idx_2) != SCARRY2(idx_1,val_6);
      *int_ptr = idx_1 + val_6;
      flag_1 = *int_ptr < 0;
      val = *int_ptr == 0;
      val_3 = 0;
      val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(idx + 0x73e),*(uint16_t *)(uintptr_t)(idx + 0x740));
      idx_1 = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      slot_3 = (int)(uintptr_t)val_2;
      tbc_call((const void *)crt_noop_stub, val_3);
      if (!(bool)val && flag_2 == flag_1) {
        idx = -idx_1;
        flag = slot_3 != 0;
        slot_3 = -slot_3;
        flag_2 = SBORROW2(idx,(uint16_t)(uintptr_t)flag);
        idx_2 = -(uint16_t)(uintptr_t)flag;
        flag_1 = idx + idx_2 < 0;
        val = idx_2 == idx_1;
      }
      val_3 = 0;
      val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, val_1);
      idx_1 = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      tbc_call((const void *)crt_noop_stub, val_3);
      if (!(bool)val && flag_2 == flag_1) {
        idx = -idx_1;
        val_6 = (uint16_t)(uintptr_t)((int)(uintptr_t)val_2 != 0);
        flag_2 = SBORROW2(idx,val_6);
        idx_2 = -val_6;
        flag_1 = idx + idx_2 < 0;
        val = idx_2 == idx_1;
      }
      tbc_call((const void *)crt_noop_stub, slot_3);
      if (flag_2 == flag_1) {
        val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, val_5);
      }
      else {
        flag_2 = flag_2 & 1;
        flag_1 = 0;
        val = val_7 == 0;
        val_2 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(val_7 * 4 + 0x73e));
      }
      slot = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      slot_1 = (int)(uintptr_t)val_2;
      tbc_call((const void *)crt_noop_stub, 0);
      if (!(bool)val && flag_2 == flag_1) {
        flag_2 = SBORROW2(-slot,(uint16_t)(uintptr_t)(slot_1 != 0));
        idx_1 = -slot - (uint16_t)(uintptr_t)(slot_1 != 0);
        val_2 = CONCAT22(idx_1,-slot_1);
        flag_1 = idx_1 < 0;
      }
      tbc_call((const void *)crt_noop_stub, 0);
      if (flag_2 != flag_1) {
        tbc_call((const void *)crt_noop_stub, 1000);
        if (flag_2 != flag_1) {
          flag_2 = 0;
          flag_1 = *(int *)(uintptr_t)(0xcce8) < 0;
          if ((*(int *)(uintptr_t)(0xcce8) == 0) || (tbc_call((const void *)crt_noop_stub, 4000), flag_2 != flag_1)) {
            flag_3 = true;
            slot_5 = val_5;
          }
        }
        tbc_call((const void *)crt_noop_stub, 100);
        if (flag_2 != flag_1) {
          val_2 = 100;
        }
        val_6 = val_4 & 0xff;
        val_2 = tbc_call((const void *)crt_lower_str_mem_c0cd3, val_2);
        slot_2 = tbc_call((const void *)acq_acq_sweep_c739f, val_2);
        ch_1 = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
        ch = (int)(uintptr_t)frame_buf < 0;
        val = &sp_slot == (uint8_t *)(uintptr_t)(0x3c);
        tbc_call((const void *)crt_noop_stub, 0xff);
        if (ch_1 != ch) {
          slot_2 = 0xff;
        }
        tbc_call((const void *)crt_noop_stub, 0);
        TBC_HI8(slot_4) = (uint8_t)(val_4 >> 8);
        if ((bool)val || ch_1 != ch) {
          slot_2 = val_6 + slot_2;
          if (slot_2 < 0x100) {
            slot_4 = CONCAT11(TBC_HI8(slot_4),(char)slot_2);
          }
          else {
            do {
              if (slot_6 == 0xff) {
                slot_2 = 0xff;
                break;
              }
              slot_2 = slot_2 + -0x40;
              slot_6 = slot_6 + 1;
            } while (0xbf < slot_2);
            slot_4 = CONCAT11((char)slot_6,(char)slot_2);
          }
        }
        else {
          slot_2 = val_6 - slot_2;
          if (slot_2 < 0) {
            do {
              if (slot_6 == 0) {
                slot_2 = 0;
                break;
              }
              slot_2 = slot_2 + 0x40;
              slot_6 = slot_6 - 1;
            } while (slot_2 < 0x40);
            slot_4 = CONCAT11((uint8_t)slot_6,(char)slot_2);
          }
          else {
            slot_4 = CONCAT11(TBC_HI8(slot_4),(char)slot_2);
          }
        }
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + val_7 * 2 + 4) = slot_4;
        tbc_call((const void *)tb_holdoff_trig_c54fa, val_7 << 1);
        tbc_call((const void *)acq_acq_table_d16bd);
      }
    }
  }
  if (flag_3) {
    tbc_call((const void *)tb_holdoff_trig_c5a61, slot_5);
  }
  *(int *)(uintptr_t)(0x58c) = *(int *)(uintptr_t)(0x58c) + 1;
  if (*(int *)(uintptr_t)(0x58e) <= *(int *)(uintptr_t)(0x58c)) {
    *(uint16_t *)(uintptr_t)(0x58c) = 0;
  }
  return;
}

/** @brief tb_holdoff_trig_c5a61 @ c000:5a61 (phys 0xC5A61, 0xC5A61..0xC5AF4, 148 B) */
void tb_holdoff_trig_c5a61(uint16_t arg0,uint16_t arg1)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    char ch = 0;
    char ch_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)seg_ds;
    (void)ch;
    (void)ch_1;
    (void)val;
    (void)val_1;
  ch_1 = '\0';
  ch = *(int *)(uintptr_t)(0x5d6) < 0;
  if (*(int *)(uintptr_t)(0x5d6) == 0) {
    val_1 = 0x4786;
    val = 0x8c00;
    tbc_call((const void *)acq_task_service_cabb0, 0x8c00,0x4786);
    tbc_call((const void *)crt_noop_stub, val,val_1);
    if (ch_1 != ch) {
      *(uint16_t *)(uintptr_t)(0x5d6) = 1;
    }
  }
  if (*(int *)(uintptr_t)(0x5d6) == 1) {
    if (*(int *)(uintptr_t)(0x72e) == 0) {
      *(uint16_t *)(uintptr_t)(0x72e) = 1;
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x5d8) = 1;
      idx = *(int *)(uintptr_t)(0x58c);
      *(uint16_t *)(uintptr_t)(idx * 4 + 0x61c) = arg0;
      *(uint16_t *)(uintptr_t)(idx * 4 + 0x61e) = arg1;
      *(uint16_t *)(uintptr_t)(0x72c) = *(uint16_t *)(uintptr_t)(0x58c);
      tbc_call((const void *)tb_holdoff_trig_c5af5);
    }
    else {
      if (*(char *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x5d8) == '\0') {
        *(int *)(uintptr_t)(0x72e) = *(int *)(uintptr_t)(0x72e) + 1;
        *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x58c) + 0x5d8) = 1;
      }
      idx = *(int *)(uintptr_t)(0x58c);
      *(uint16_t *)(uintptr_t)(idx * 4 + 0x61c) = arg0;
      *(uint16_t *)(uintptr_t)(idx * 4 + 0x61e) = arg1;
    }
  }
  return;
}

/** @brief tb_holdoff_trig_c5af5 @ c000:5af5 (phys 0xC5AF5, 0xC5AF5..0xC5BA7, 179 B) */
void tb_holdoff_trig_c5af5(void)
{
    uint16_t ret_dx = 0;
    uint16_t seg_ds = 0;
    char sign_flag = 0;
    char ovf_flag = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)ret_dx;
    (void)seg_ds;
    (void)sign_flag;
    (void)ovf_flag;
    (void)val;
    (void)val_1;
  val_1 = 0xf;
  val = 0x4240;
  tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0x730),*(uint16_t *)(uintptr_t)(0x732));
  tbc_call((const void *)crt_noop_stub, val,val_1);
  if (ovf_flag != sign_flag) {
    while (*(char *)(uintptr_t)(*(int *)(uintptr_t)(0x72c) + 0x5d8) == '\0') {
      *(int *)(uintptr_t)(0x72c) = *(int *)(uintptr_t)(0x72c) + 1;
      if (*(int *)(uintptr_t)(0x72c) == *(int *)(uintptr_t)(0x58e)) {
        *(uint16_t *)(uintptr_t)(0x72c) = 0;
      }
    }
    tbc_call((const void *)crt_lower_math32_c0e2b, 0,0);
    tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
    *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x72c) + 0x5d8) = 0;
    *(int *)(uintptr_t)(0x72e) = *(int *)(uintptr_t)(0x72e) + -1;
    val = ret_dx;
    val_1 = tbc_call((const void *)acq_task_service_cabb0);
    *(uint16_t *)(uintptr_t)(0x730) = val_1;
    *(uint16_t *)(uintptr_t)(0x732) = val;
  }
  return;
}

