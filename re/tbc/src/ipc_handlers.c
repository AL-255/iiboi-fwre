/**
 * @file ipc_handlers.c
 * @brief Tektronix 11801 TBC Operational Firmware — 108-Opcode Executive IPC Command Handlers
 *
 * Reconstructed from Lower ROM (0xCCC00..0xD10EF, 0xD19F0..0xD1E94, 0xD3631..0xD37F2):
 *   - D090:000C (0xD090C..0xD0E5B): Populates the 108-entry dispatch table at
 *     DS:0x0894..0x0A43 (opcodes 0x00..0x6B). Entry 0x00 defaults to D087:0087
 *     (exec_unknown_opcode); entries 0x01..0x6B dispatch to 18 handler modules:
 *       * CCC0 (6 ops: 0x15, 0x16, 0x1D..0x20) — Acquisition run/stop/trigger control
 *       * CCFC (2 ops: 0x44, 0x45)             — Calibration enable/trigger
 *       * CD00 (10 ops: 0x49..0x52)            — Trigger source, coupling, slope, level, holdoff
 *       * CD5A (5 ops: 0x01..0x05)             — Executive handshake, channel/head config
 *       * CD77 (2 ops: 0x41, 0x42)             — Timebase delay/window mode
 *       * CD94 (12 ops: 0x58, 0x5E..0x67, 0x69)— Sampling head, TDR, and calibration commands
 *       * CDF4 (15 ops: 0x06, 0x07, 0x09..0x14, 0x6A) — Record/channel mask & bank enable
 *       * CE59 (2 ops: 0x08, 0x1B)             — Record length & averaging config
 *       * CE82 (4 ops: 0x1C, 0x46..0x48)       — Main/Delayed timebase & sweep mode
 *       * CEAA (20 ops: 0x23, 0x25, 0x27..0x29, 0x33..0x3C, 0x3E..0x40, 0x43, 0x6B)
 *                                              — MCU channel/bank routing & waveform ops
 *       * CEE1 (6 ops: 0x24, 0x26, 0x2A, 0x3D, 0x5C, 0x5D)
 *                                              — Master timebase rate/delay/dot-spacing solver
 *                                                (includes 0xCF1A5..0xCF3B8 switch table in 0x2A)
 *       * D059 (4 ops: 0x2B..0x2E)             — Shared-memory bank/record allocation
 *       * D0E5 (4 ops: 0x17..0x1A)             — Channel active/inactive & MCU commit
 *       * D0FC (8 ops: 0x53..0x57, 0x59..0x5B) — Run/stop/single-shot/reset state transitions
 *       * D10D (2 ops: 0x31, 0x32)             — Diagnostic / warm-jump to Upper ROM (FFFE:0000)
 *       * D10F (1 op:  0x2F)                   — Extended acquisition table upload
 *       * D19F (2 ops: 0x30, 0x68)             — Complex timebase/trigger parameter block
 *       * D363 (1 op:  0x21)                   — Channel/head descriptor sync
 *       * C2A0 (1 op:  0x22)                   — Strobe/delay table update
 *
 * Handler Return Value (reconfig_flags bitmask consumed by CA06:00EC):
 *   - 0x0000: No immediate hardware reconfig needed
 *   - 0x0001: Channel / bank table updated
 *   - 0x0002: Full timebase / strobe hardware reprogram required
 *   - 0x0003: Stop/restart acquisition sweep and reprogram
 *   - 0x0004: Trigger / delay register update
 *   - 0x0010: Acquisition start / state machine reset
 */

#include "hw_regs.h"
#include "tbc_internal.h"

/* Executive RX message slot (32 bytes, from 80-slot DMA0 ring at DS:0xA82A) */
typedef struct {
    uint16_t header;
    uint16_t opcode;
    uint16_t p[14];
} ipc_msg_t;

typedef struct {
    uint8_t  opcode;
    uint16_t seg;
    uint16_t off;
    const char *module;
    const char *role;
} ipc_opcode_desc_t;

/* Complete 108-entry Executive IPC opcode map installed by D090:000C (DS:0x0894) */
const ipc_opcode_desc_t g_tbc_ipc_opcode_table[EXEC_IPC_NUM_OPCODES] = {
    { 0x00, 0xD087, 0x0087, "D087", "unknown_opcode_default" },
    { 0x01, 0xCD5A, 0x000B, "CD5A", "exec_handshake_init" },
    { 0x02, 0xCD5A, 0x00DE, "CD5A", "exec_query_status" },
    { 0x03, 0xCD5A, 0x013F, "CD5A", "exec_config_system" },
    { 0x04, 0xCD5A, 0x007A, "CD5A", "exec_set_peer_id" },
    { 0x05, 0xCD5A, 0x0196, "CD5A", "exec_sync_ack" },
    { 0x06, 0xCDF4, 0x0003, "CDF4", "chan_clear_mask" },
    { 0x07, 0xCDF4, 0x0033, "CDF4", "chan_set_mask" },
    { 0x08, 0xCE59, 0x000D, "CE59", "acq_set_record_len" },
    { 0x09, 0xCDF4, 0x0061, "CDF4", "chan_enable_bank" },
    { 0x0A, 0xCDF4, 0x0108, "CDF4", "chan_disable_bank" },
    { 0x0B, 0xCDF4, 0x0190, "CDF4", "chan_set_coupling" },
    { 0x0C, 0xCDF4, 0x02A0, "CDF4", "chan_set_offset" },
    { 0x0D, 0xCDF4, 0x0218, "CDF4", "chan_set_gain" },
    { 0x0E, 0xCDF4, 0x0357, "CDF4", "chan_set_head_cal" },
    { 0x0F, 0xCDF4, 0x03D2, "CDF4", "chan_set_tdr_step" },
    { 0x10, 0xCDF4, 0x041F, "CDF4", "chan_set_avg_count" },
    { 0x11, 0xCDF4, 0x0465, "CDF4", "chan_set_env_mode" },
    { 0x12, 0xCDF4, 0x04B0, "CDF4", "chan_set_bw_limit" },
    { 0x13, 0xCDF4, 0x0512, "CDF4", "chan_set_deskew" },
    { 0x14, 0xCDF4, 0x0580, "CDF4", "chan_flush_record" },
    { 0x15, 0xCCC0, 0x0031, "CCC0", "acq_set_run_mode" },
    { 0x16, 0xCCC0, 0x007F, "CCC0", "acq_set_stop_mode" },
    { 0x17, 0xD0E5, 0x000D, "D0E5", "mcu_chan_activate" },
    { 0x18, 0xD0E5, 0x009B, "D0E5", "mcu_chan_deactivate" },
    { 0x19, 0xD0E5, 0x00FD, "D0E5", "mcu_chan_reset" },
    { 0x1A, 0xD0E5, 0x0146, "D0E5", "mcu_chan_commit" },
    { 0x1B, 0xCE59, 0x009F, "CE59", "acq_set_avg_weight" },
    { 0x1C, 0xCE82, 0x0005, "CE82", "tb_set_sweep_mode" },
    { 0x1D, 0xCCC0, 0x01A4, "CCC0", "acq_force_trigger" },
    { 0x1E, 0xCCC0, 0x000D, "CCC0", "acq_halt_immediate" },
    { 0x1F, 0xCCC0, 0x038E, "CCC0", "acq_arm_single" },
    { 0x20, 0xCCC0, 0x03A9, "CCC0", "acq_resume_sweep" },
    { 0x21, 0xD363, 0x0001, "D363", "head_descriptor_sync" },
    { 0x22, 0xC2A0, 0x0183, "C2A0", "strobe_delay_update" },
    { 0x23, 0xCEAA, 0x0003, "CEAA", "mcu_bank_release" },
    { 0x24, 0xCEE1, 0x0001, "CEE1", "tb_set_main_rate" },
    { 0x25, 0xCEAA, 0x0060, "CEAA", "mcu_bank_select" },
    { 0x26, 0xCEE1, 0x0933, "CEE1", "tb_set_delayed_rate" },
    { 0x27, 0xCEAA, 0x009A, "CEAA", "mcu_bank_clear" },
    { 0x28, 0xCEAA, 0x00B0, "CEAA", "mcu_bank_arm" },
    { 0x29, 0xCEAA, 0x007D, "CEAA", "mcu_bank_query" },
    { 0x2A, 0xCEE1, 0x02CD, "CEE1", "tb_solve_dot_spacing" },
    { 0x2B, 0xD059, 0x0001, "D059", "shm_alloc_record" },
    { 0x2C, 0xD059, 0x028A, "D059", "shm_free_record" },
    { 0x2D, 0xD059, 0x02BC, "D059", "shm_lock_record" },
    { 0x2E, 0xD059, 0x0111, "D059", "shm_swap_record" },
    { 0x2F, 0xD10F, 0x000B, "D10F", "acq_upload_table" },
    { 0x30, 0xD19F, 0x0007, "D19F", "tb_load_param_block" },
    { 0x31, 0xD10D, 0x001B, "D10D", "diag_enter_exerciser" },
    { 0x32, 0xD10D, 0x000B, "D10D", "diag_enter_extended" },
    { 0x33, 0xCEAA, 0x00C6, "CEAA", "mcu_route_chan_a" },
    { 0x34, 0xCEAA, 0x00F4, "CEAA", "mcu_route_chan_b" },
    { 0x35, 0xCEAA, 0x0122, "CEAA", "mcu_route_chan_c" },
    { 0x36, 0xCEAA, 0x0150, "CEAA", "mcu_route_chan_d" },
    { 0x37, 0xCEAA, 0x017E, "CEAA", "mcu_set_acq_depth" },
    { 0x38, 0xCEAA, 0x01AC, "CEAA", "mcu_set_pretrig" },
    { 0x39, 0xCEAA, 0x01DA, "CEAA", "mcu_set_posttrig" },
    { 0x3A, 0xCEAA, 0x0208, "CEAA", "mcu_set_window" },
    { 0x3B, 0xCEAA, 0x0236, "CEAA", "mcu_set_x_incr" },
    { 0x3C, 0xCEAA, 0x0264, "CEAA", "mcu_set_x_origin" },
    { 0x3D, 0xCEE1, 0x0BF8, "CEE1", "tb_set_holdoff_time" },
    { 0x3E, 0xCEAA, 0x0292, "CEAA", "mcu_set_seq_count" },
    { 0x3F, 0xCEAA, 0x02C0, "CEAA", "mcu_set_hist_mode" },
    { 0x40, 0xCEAA, 0x02EE, "CEAA", "mcu_clear_hist" },
    { 0x41, 0xCD77, 0x000F, "CD77", "tb_set_window_mode" },
    { 0x42, 0xCD77, 0x002A, "CD77", "tb_set_delay_ref" },
    { 0x43, 0xCEAA, 0x031C, "CEAA", "mcu_sync_timestamps" },
    { 0x44, 0xCCFC, 0x0005, "CCFC", "cal_set_inhibit" },
    { 0x45, 0xCCFC, 0x0028, "CCFC", "cal_trigger_now" },
    { 0x46, 0xCE82, 0x0102, "CE82", "tb_set_dual_mode" },
    { 0x47, 0xCE82, 0x0156, "CE82", "tb_set_tdr_clock" },
    { 0x48, 0xCE82, 0x009C, "CE82", "tb_set_equiv_time" },
    { 0x49, 0xCD00, 0x000B, "CD00", "trig_set_source" },
    { 0x4A, 0xCD00, 0x0339, "CD00", "trig_set_slope" },
    { 0x4B, 0xCD00, 0x034F, "CD00", "trig_set_coupling" },
    { 0x4C, 0xCD00, 0x0365, "CD00", "trig_set_atten" },
    { 0x4D, 0xCD00, 0x03C9, "CD00", "trig_set_level_dac" },
    { 0x4E, 0xCD00, 0x02B9, "CD00", "trig_set_holdoff" },
    { 0x4F, 0xCD00, 0x0491, "CD00", "trig_set_dly_adj" },
    { 0x50, 0xCD00, 0x0551, "CD00", "trig_set_prescale" },
    { 0x51, 0xCD00, 0x057F, "CD00", "trig_apply_hw" },
    { 0x52, 0xCD00, 0x05B0, "CD00", "trig_query_lock" },
    { 0x53, 0xD0FC, 0x0061, "D0FC", "state_pause_acq" },
    { 0x54, 0xD0FC, 0x0084, "D0FC", "state_resume_acq" },
    { 0x55, 0xD0FC, 0x000D, "D0FC", "state_start_acq" },
    { 0x56, 0xD0FC, 0x00AE, "D0FC", "state_stop_acq" },
    { 0x57, 0xD0FC, 0x00CC, "D0FC", "state_reset_acq" },
    { 0x58, 0xCD94, 0x000F, "CD94", "head_select_slot" },
    { 0x59, 0xD0FC, 0x00EA, "D0FC", "state_single_shot" },
    { 0x5A, 0xD0FC, 0x00FB, "D0FC", "state_continuous" },
    { 0x5B, 0xD0FC, 0x010B, "D0FC", "state_query_run" },
    { 0x5C, 0xCEE1, 0x12C9, "CEE1", "tb_set_fine_delay" },
    { 0x5D, 0xCEE1, 0x12DA, "CEE1", "tb_set_coarse_delay" },
    { 0x5E, 0xCD94, 0x0024, "CD94", "head_set_strobe_drv" },
    { 0x5F, 0xCD94, 0x0056, "CD94", "head_set_tdr_polarity" },
    { 0x60, 0xCD94, 0x00B0, "CD94", "head_set_tdr_amp" },
    { 0x61, 0xCD94, 0x01FE, "CD94", "head_read_id_eeprom" },
    { 0x62, 0xCD94, 0x0108, "CD94", "head_cal_offset" },
    { 0x63, 0xCD94, 0x0130, "CD94", "head_cal_gain" },
    { 0x64, 0xCD94, 0x0177, "CD94", "head_between_adj" },
    { 0x65, 0xCD94, 0x0235, "CD94", "head_cal_strobe_skew" },
    { 0x66, 0xCD94, 0x02A4, "CD94", "head_cal_ramp_corr" },
    { 0x67, 0xCD94, 0x04B2, "CD94", "head_cal_commit" },
    { 0x68, 0xD19F, 0x04A5, "D19F", "tb_update_cal_table" },
    { 0x69, 0xCD94, 0x04FA, "CD94", "head_query_temp" },
    { 0x6A, 0xCDF4, 0x00B4, "CDF4", "chan_set_aux_flags" },
    { 0x6B, 0xCEAA, 0x0020, "CEAA", "mcu_release_all" },
};

/* Operational state variables referenced by IPC handlers (DS=0x0010) */
extern uint16_t g_exec_peer_id;          /* DS:0xA7C0 */
extern uint16_t g_acq_running;           /* DS:0x00EE */
extern uint16_t g_acq_paused;            /* DS:0x00EC */
extern uint16_t g_acq_mode_word;         /* DS:0x0892 */
extern uint8_t  g_acq_restart_flag;      /* DS:0xA7B7 */
extern uint8_t  g_acq_busy_flag;         /* DS:0xA7B4 */
extern uint16_t g_trig_src_lo;           /* DS:0xB746 */
extern uint16_t g_trig_src_hi;           /* DS:0xB748 */
extern uint16_t g_cal_inhibit;           /* DS:0xC02C */
extern uint16_t g_cal_pending;           /* DS:0xB238 */

extern void acq_stop_hw(uint16_t mode);  /* C6CE5 / CE57 */
extern void warm_jump_upper_rom(uint16_t mode, uint16_t peer_id); /* FFFE:0000 */

/** @brief Opcode 0x04 (CD5A:007A / 0xCD61A): Register Executive Processor peer ID */
uint16_t ipc_op04_set_peer_id(const ipc_msg_t *msg)
{
    g_exec_peer_id = msg->p[0];
    return 0;
}

/** @brief Opcode 0x1E (CCC0:000D / 0xCCC0D): Halt acquisition immediately */
uint16_t ipc_op1e_halt_acq(const ipc_msg_t *msg)
{
    (void)msg;
    acq_stop_hw(1);
    return 0x0003U;
}

/** @brief Opcode 0x44 (CCFC:0005 / 0xCCFC5): Set background calibration inhibit */
uint16_t ipc_op44_cal_inhibit(const ipc_msg_t *msg)
{
    g_cal_inhibit = msg->p[0];
    return 0;
}

/** @brief Opcode 0x45 (CCFC:0028 / 0xCCFE8): Request immediate background calibration */
uint16_t ipc_op45_cal_trigger(const ipc_msg_t *msg)
{
    (void)msg;
    g_cal_pending = 0;
    return 0;
}

/** @brief Opcode 0x49 (CD00:000B / 0xCD00B): Configure trigger source & mode */
uint16_t ipc_op49_trig_source(const ipc_msg_t *msg)
{
    g_trig_src_lo = msg->p[2];
    g_trig_src_hi = msg->p[3];
    return 0x0004U;
}

/** @brief Opcode 0x55 (D0FC:000D / 0xD0FCD): Start acquisition sweep */
uint16_t ipc_op55_start_acq(const ipc_msg_t *msg)
{
    if (g_acq_busy_flag != 0) {
        acq_stop_hw(0);
    }
    g_acq_mode_word    = msg->p[0];
    g_acq_paused       = 0;
    g_acq_running      = 1;
    g_acq_restart_flag = 1;
    return 0x0010U;
}

/** @brief Opcode 0x31 / 0x32 (D10D:001B / 0xD10EB, D10D:000B / 0xD10DB):
 *         Warm-jump back into Upper ROM Extended Diagnostics (mode=1) or
 *         Interactive Hardware Exerciser (mode=2) via FFFE:0000 -> FFFA:0000 */
uint16_t ipc_op31_32_enter_upper_diag(const ipc_msg_t *msg, uint16_t mode)
{
    (void)msg;
    warm_jump_upper_rom(mode, g_exec_peer_id);
    return 0;
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief ipc_op1e_acq_halt_immediate @ c000:cc0d (phys 0xCCC0D, 0xCCC0D..0xCCC30, 36 B) */
uint16_t ipc_op1e_acq_halt_immediate(void)
{
  tbc_call((const void *)ipc_acq_ctrl_cce57, 1);
  return 3;
}

/** @brief ipc_op15_acq_set_run_mode @ c000:cc31 (phys 0xCCC31, 0xCCC31..0xCCC7E, 78 B) */
uint16_t ipc_op15_acq_set_run_mode(uint32_t arg0)
{
    uint16_t ret_dx = 0;
    int reg_bx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)ret_dx;
    (void)reg_bx;
    (void)val;
    (void)seg_ds;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)ipc_acq_ctrl_cce57, 0);
  *(uint8_t *)(uintptr_t)(reg_bx + 9) = 0;
  tbc_call((const void *)crt_memcpy_far, 0xb43c,seg_ds,reg_bx + 10,val,6);
  tbc_call((const void *)acq_acq_sweep_c6cba, ret_dx,val);
  return 3;
}

/** @brief ipc_op16_acq_set_stop_mode @ c000:cc7f (phys 0xCCC7F, 0xCCC7F..0xCCCC8, 74 B) */
uint16_t ipc_op16_acq_set_stop_mode(uint32_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    char * reg_bx = 0;
    int idx_2 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_1 = 0;
    char slot = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)reg_bx;
    (void)idx_2;
    (void)val_2;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_2 = (int)(uintptr_t)arg0;
  val = *(uint16_t *)(uintptr_t)(idx_2 + 2);
  tbc_call((const void *)acq_mcu_bank_c62ac, val);
  slot_1 = (char *)CONCAT22(val_2,reg_bx);
  idx = *(int *)(uintptr_t)(idx_2 + 10);
  if (val <= *(uint16_t *)(uintptr_t)(0xb6a6)) {
    if (((*slot_1 == '\0') && (reg_bx[9] == '\x01')) &&
       ((uint16_t)(uintptr_t)(uint8_t)reg_bx[2] == *(uint16_t *)(uintptr_t)(idx_2 + 4))) goto lbl;
  }
  tbc_call((const void *)ipc_acq_ctrl_cce57, 0);
  reg_bx[9] = '\x01';
  if (idx == 0) {
    tbc_call((const void *)crt_memcpy_far, 0xb43c,seg_ds,reg_bx + 10,val_2,6);
    tbc_call((const void *)acq_acq_sweep_c6cba, reg_bx + 10,val_2);
  }
  (reg_bx + 0x1a)[0] = '\0';
  (reg_bx + 0x1a)[1] = '\0';
  (reg_bx + 0x1c)[0] = '\0';
  (reg_bx + 0x1c)[1] = '\0';
  reg_bx[0x1e] = '\x01';
  reg_bx[0x1f] = '\x03';
  (reg_bx + 0x20)[0] = -7;
  (reg_bx + 0x20)[1] = -1;
lbl:
  idx_1 = *(int *)(uintptr_t)(idx_2 + 8);
  reg_bx[0x14] = (char)idx_1;
  slot = (char)idx;
  reg_bx[0x15] = slot;
  if ((idx_1 == 0) && (idx == 0)) {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x16) = *(uint16_t *)(uintptr_t)(idx_2 + 0xc);
    *(uint16_t *)(uintptr_t)(reg_bx + 0x18) = *(uint16_t *)(uintptr_t)(idx_2 + 0xe);
    val_1 = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(reg_bx + 0x1c));
    *(uint16_t *)(uintptr_t)(reg_bx + 0x1a) = val_1;
  }
  return 3;
}

/** @brief ipc_acq_ctrl_cccc9 @ c4e4:7e89 (phys 0xCCCC9, 0xCCCC9..0xCCDA3, 219 B) */
uint16_t ipc_acq_ctrl_cccc9(void)
{
    int saved_bp = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)saved_bp;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
  tbc_call((const void *)ipc_acq_ctrl_cce57, 0);
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe);
  *(uint8_t *)(uintptr_t)(idx + 9) = 1;
  if (*(int *)(uintptr_t)(saved_bp + -10) == 0) {
    tbc_call((const void *)crt_memcpy_far, 0xb43c,seg_ds,idx + 10,val,6);
    tbc_call((const void *)acq_acq_sweep_c6cba, (int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) + 10,
                  (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) >> 0x10));
  }
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe);
  *(uint16_t *)(uintptr_t)(idx + 0x1a) = 0;
  *(uint16_t *)(uintptr_t)(idx + 0x1c) = 0;
  val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe);
  *(uint8_t *)(uintptr_t)(idx + 0x1e) = 1;
  *(uint8_t *)(uintptr_t)(idx + 0x1f) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) + 0x20) = 0xfff9;
  val = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + 6) + 8);
  *(uint16_t *)(uintptr_t)(saved_bp + -8) = val;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) >> 0x10);
  idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe);
  *(uint8_t *)(uintptr_t)(idx + 0x14) = (char)val;
  *(uint8_t *)(uintptr_t)(idx + 0x15) = *(uint8_t *)(uintptr_t)(saved_bp + -10);
  if ((*(int *)(uintptr_t)(saved_bp + -8) == 0) && (*(int *)(uintptr_t)(saved_bp + -10) == 0)) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) + 0x16) =
         *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + 6) + 0xc);
    val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe);
    *(uint16_t *)(uintptr_t)(idx + 0x18) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + 6) + 0xe);
    val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(idx + 0x1c));
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + -0xe) + 0x1a) = val;
  }
  return 3;
}

/** @brief ipc_op1d_acq_force_trigger @ c000:cda4 (phys 0xCCDA4, 0xCCDA4..0xCCE56, 179 B) */
uint16_t ipc_op1d_acq_force_trigger(uint32_t arg0)
{
    char * reg_bx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)reg_bx;
    (void)val;
    (void)val_1;
    (void)seg_ds;
    (void)slot;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  tbc_call((const void *)acq_mcu_bank_c62ac, val);
  slot = (char *)CONCAT22(val_1,reg_bx);
  if ((*(uint16_t *)(uintptr_t)(0xb6a6) < val) || (*reg_bx == '\x02')) {
    val_1 = 0;
  }
  else {
    tbc_call((const void *)ipc_acq_ctrl_ccf35, reg_bx[2]);
    *(int *)(uintptr_t)(0xb6aa) = *(int *)(uintptr_t)(0xb6aa) + -1;
    if (val < *(uint16_t *)(uintptr_t)(0xb6a6)) {
      *slot = '\x02';
    }
    else if (*(int *)(uintptr_t)(0xb6aa) == 0) {
      *(uint16_t *)(uintptr_t)(0xb6a6) = 0;
      *slot = '\x02';
    }
    else {
      for (val = *(uint16_t *)(uintptr_t)(0xb6a6); 0 < (int)(uintptr_t)val; val = val - 1) {
        if ((val & 0xf) == 0) {
          if (0 < (int)(uintptr_t)val) {
            tbc_call((const void *)acq_mcu_bank_c62ac, val - 1);
            slot = (char *)CONCAT22(val_1,reg_bx);
          }
        }
        else {
          slot = (char *)CONCAT22(TBC_HI16(slot),(char *)(uintptr_t)(slot) + -100);
        }
        val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)slot >> 0x10);
        if (*slot != '\x02') {
          *(int *)(uintptr_t)(0xb6a6) = val - 1;
          break;
        }
      }
    }
    val_1 = 3;
  }
  return val_1;
}

/** @brief ipc_acq_ctrl_cce57 @ c000:ce57 (phys 0xCCE57, 0xCCE57..0xCCF34, 222 B) */
void ipc_acq_ctrl_cce57(char arg0,uint16_t arg1,uint16_t arg2,char arg3)
{
    uint16_t val = 0;
    char * reg_bx = 0;
    char * str_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_es = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    char * frame_ptr_2 = 0;
    char * frame_ptr_3 = 0;
    char * frame_ptr_1 = 0;
    char * frame_ptr = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)reg_bx;
    (void)str_ptr;
    (void)val_1;
    (void)seg_es;
    (void)val_2;
    (void)seg_ds;
    (void)frame_ptr_2;
    (void)frame_ptr_3;
    (void)frame_ptr_1;
    (void)frame_ptr;
  tbc_call((const void *)acq_mcu_bank_c62ac, arg1);
  frame_ptr_1 = (char *)CONCAT22(seg_es,reg_bx);
  *(int *)(uintptr_t)(0xb6aa) = *(int *)(uintptr_t)(0xb6aa) + 1;
  str_ptr = reg_bx;
  tbc_call((const void *)ipc_acq_ctrl_ccf65, arg2);
  if (*(uint16_t *)(uintptr_t)(0xb6a6) < arg1) {
    if (*(int *)(uintptr_t)(0xb6a6) + 1U < arg1) {
      tbc_call((const void *)acq_mcu_bank_c62ac, *(int *)(uintptr_t)(0xb6a6) + 1);
      frame_ptr = (char *)CONCAT22(seg_es,str_ptr);
      val_1 = *(uint16_t *)(uintptr_t)(0xb6a6);
      while (val = val_1, val_1 = val + 1, val_1 < arg1) {
        val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
        *frame_ptr = '\x02';
        if ((val_1 & 0xf) == 0xf) {
          if (val_1 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
            tbc_call((const void *)acq_mcu_bank_c62ac, val + 2);
            frame_ptr = (char *)CONCAT22(val_2,str_ptr);
          }
        }
        else {
          frame_ptr = (char *)CONCAT22(val_2,frame_ptr_2 + 100);
        }
      }
    }
    *(uint16_t *)(uintptr_t)(0xb6a6) = arg1;
  }
  else if (*frame_ptr_1 != '\x02') {
    tbc_call((const void *)ipc_acq_ctrl_ccf35, reg_bx[2]);
    *(int *)(uintptr_t)(0xb6aa) = *(int *)(uintptr_t)(0xb6aa) + -1;
  }
  reg_bx[8] = '\0';
  reg_bx[0x26] = '\0';
  *frame_ptr_1 = arg0;
  reg_bx[1] = arg3;
  reg_bx[2] = (char)arg2;
  *(uint16_t *)(uintptr_t)(reg_bx + 0x3e) = arg1;
  return;
}

/** @brief ipc_acq_ctrl_ccf35 @ c000:cf35 (phys 0xCCF35, 0xCCF35..0xCCF64, 48 B) */
void ipc_acq_ctrl_ccf35(uint16_t arg0)
{
    int * int_ptr = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)int_ptr;
    (void)idx;
    (void)seg_ds;
  idx = (uint16_t)*(uint8_t *)(uintptr_t)((arg0 >> 2) + 0xbb6e) * 2;
  int_ptr = (int *)(uintptr_t)(idx + -0x451a);
  *int_ptr = *int_ptr + -1;
  if (*(int *)(uintptr_t)(idx + -0x451a) == 0) {
    *(char *)(uintptr_t)(0xbae4) = *(char *)(uintptr_t)(0xbae4) + -1;
    tbc_call((const void *)acq_mcu_sync_d4028, arg0);
  }
  return;
}

/** @brief ipc_acq_ctrl_ccf65 @ c000:cf65 (phys 0xCCF65, 0xCCF65..0xCCF8D, 41 B) */
void ipc_acq_ctrl_ccf65(uint16_t arg0)
{
    int * int_ptr = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)int_ptr;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
  idx_1 = (uint16_t)*(uint8_t *)(uintptr_t)((arg0 >> 2) + 0xbb6e) * 2;
  idx = *(int *)(uintptr_t)(idx_1 + -0x451a);
  int_ptr = (int *)(uintptr_t)(idx_1 + -0x451a);
  *int_ptr = *int_ptr + 1;
  if (idx == 0) {
    *(char *)(uintptr_t)(0xbae4) = *(char *)(uintptr_t)(0xbae4) + '\x01';
  }
  return;
}

/** @brief ipc_op1f_acq_arm_single @ c000:cf8e (phys 0xCCF8E, 0xCCF8E..0xCCFA8, 27 B) */
uint16_t ipc_op1f_acq_arm_single(uint32_t arg0)
{
    int reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  *(uint8_t *)(uintptr_t)(reg_bx + 8) = 0;
  return 0;
}

/** @brief ipc_op20_acq_resume_sweep @ c000:cfa9 (phys 0xCCFA9, 0xCCFA9..0xCCFC3, 27 B) */
uint16_t ipc_op20_acq_resume_sweep(uint32_t arg0)
{
    int reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  *(uint8_t *)(uintptr_t)(reg_bx + 8) = 1;
  return 0;
}

/** @brief ipc_op44_cal_set_inhibit @ ccfc:0005 (phys 0xCCFC5, 0xCCFC5..0xCCFE7, 35 B) */
uint16_t ipc_op44_cal_set_inhibit(uint16_t arg0,uint32_t arg1)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)seg_ds;
  tbc_call((const void *)acq_mcu_sync_d3f72, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  *(uint16_t *)(uintptr_t)(0xa48) = 1;
  return 0;
}

/** @brief ipc_op45_cal_trigger_now @ c000:cfe8 (phys 0xCCFE8, 0xCCFE8..0xCD00A, 35 B) */
uint16_t ipc_op45_cal_trigger_now(uint32_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  tbc_call((const void *)acq_mcu_sync_d3fc0, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  *(uint16_t *)(uintptr_t)(0xa4a) = 1;
  return 0;
}

/** @brief ipc_op49_trig_set_source @ c000:d00b (phys 0xCD00B, 0xCD00B..0xCD2B8, 686 B) */
uint16_t ipc_op49_trig_set_source(uint32_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    uint8_t val_1 = 0;
    int idx_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)idx_1;
    (void)val_2;
    (void)seg_cs;
    (void)seg_ds;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  *(uint16_t *)(uintptr_t)(0xb746) = *(uint16_t *)(uintptr_t)(idx_1 + 6);
  *(uint16_t *)(uintptr_t)(0xb748) = *(uint16_t *)(uintptr_t)(idx_1 + 8);
  if ((0xff < *(uint16_t *)(uintptr_t)(0xb746)) || (0xff < *(uint16_t *)(uintptr_t)(0xb748))) {
    seg_cs = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  if (*(int *)(uintptr_t)(0xb476) == 2) {
    seg_cs = 0xd3f4;
    tbc_call((const void *)acq_mcu_sync_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
  }
  val = *(uint16_t *)(uintptr_t)(0xb474);
  idx = *(int *)(uintptr_t)(idx_1 + 2);
  *(int *)(uintptr_t)(0xb476) = idx;
  *(int *)(uintptr_t)(0xb45a) = idx;
  if (idx == 0) {
    *(uint16_t *)(uintptr_t)(0xb45e) = 0x40;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (((0xc0 - *(int *)(uintptr_t)(0xb462)) - *(int *)(uintptr_t)(0xb466)) - *(int *)(uintptr_t)(0xb468));
    *(uint16_t *)(uintptr_t)(0xb462) = 0x80;
    *(uint16_t *)(uintptr_t)(0xb466) = 0;
    *(uint16_t *)(uintptr_t)(0xb468) = 0x40;
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + ((0x40 - *(int *)(uintptr_t)(0xb482)) - *(int *)(uintptr_t)(0xb484));
    *(uint16_t *)(uintptr_t)(0xb482) = 0;
    *(uint16_t *)(uintptr_t)(0xb484) = 0x40;
    *(uint8_t *)(uintptr_t)(0xb47c) = 5;
    *(uint8_t *)(uintptr_t)(0xb460) = 5;
    goto lbl_1;
  }
  if (idx == 1) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + ((-*(int *)(uintptr_t)(0xb484) - *(int *)(uintptr_t)(0xb482)) - *(int *)(uintptr_t)(0xb48c));
    *(uint16_t *)(uintptr_t)(0xb482) = 0;
    *(uint16_t *)(uintptr_t)(0xb484) = 0;
    *(uint16_t *)(uintptr_t)(0xb48c) = 0;
    *(uint8_t *)(uintptr_t)(0xb47c) = 5;
    tbc_call((const void *)crt_memcpy_far, 0xb476,seg_ds,0xb45a,seg_ds,0x1c);
    goto lbl_1;
  }
  if (idx != 2) {
    if (idx == 3) {
      *(int *)(uintptr_t)(0xb490) =
           *(int *)(uintptr_t)(0xb490) +
           ((((-*(int *)(uintptr_t)(0xb484) - *(int *)(uintptr_t)(0xb482)) + -0x8000) - *(int *)(uintptr_t)(0xb48c)) - *(int *)(uintptr_t)(0xb48e));
      *(uint16_t *)(uintptr_t)(0xb482) = 0;
      *(uint16_t *)(uintptr_t)(0xb484) = 0;
      *(uint16_t *)(uintptr_t)(0xb48c) = 0x8000;
      *(uint16_t *)(uintptr_t)(0xb48e) = 0;
      *(uint8_t *)(uintptr_t)(0xb47c) = 5;
      tbc_call((const void *)crt_memcpy_far, 0xb476,seg_ds,0xb45a,seg_ds,0x1c);
    }
    else if (idx == 4) {
      *(int *)(uintptr_t)(0xb490) =
           *(int *)(uintptr_t)(0xb490) +
           ((((-*(int *)(uintptr_t)(0xb484) - *(int *)(uintptr_t)(0xb482)) - *(int *)(uintptr_t)(0xb48c)) + -0x7e00) - *(int *)(uintptr_t)(0xb48e));
      *(uint16_t *)(uintptr_t)(0xb482) = 0;
      *(uint16_t *)(uintptr_t)(0xb484) = 0;
      *(uint16_t *)(uintptr_t)(0xb48c) = 0x8000;
      *(uint16_t *)(uintptr_t)(0xb48e) = 0x200;
      *(uint8_t *)(uintptr_t)(0xb47c) = 5;
      tbc_call((const void *)crt_memcpy_far, 0xb476,seg_ds,0xb45a,seg_ds,0x1c);
    }
    else {
      tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
    }
    goto lbl_1;
  }
  val_1 = (uint8_t)*(uint16_t *)(uintptr_t)(idx_1 + 4);
  *(uint8_t *)(uintptr_t)(0xb47d) = val_1;
  *(uint8_t *)(uintptr_t)(0xb461) = val_1;
  idx_1 = tbc_call((const void *)acq_mcu_sync_d42e0, *(uint8_t *)(uintptr_t)(0xb47d));
  if (idx_1 == 0) {
    *(uint16_t *)(uintptr_t)(0xb45e) = *(uint16_t *)(uintptr_t)(0xb47a);
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (*(int *)(uintptr_t)(0xb47e) - *(int *)(uintptr_t)(0xb462));
    *(uint16_t *)(uintptr_t)(0xb462) = *(uint16_t *)(uintptr_t)(0xb47e);
  }
  else {
    if (idx_1 != 1) {
      if (idx_1 == 2) {
        tbc_call((const void *)acq_mcu_sync_d42b9, *(uint8_t *)(uintptr_t)(0xb47d));
      }
      else if (idx_1 != 3) goto lbl;
    }
    *(uint16_t *)(uintptr_t)(0xb45e) = 0x7f;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (0x80 - *(int *)(uintptr_t)(0xb462));
    *(uint16_t *)(uintptr_t)(0xb462) = 0x80;
  }
lbl:
  *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (0x20 - *(int *)(uintptr_t)(0xb466));
  *(uint16_t *)(uintptr_t)(0xb466) = 0x20;
  *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (0x20 - *(int *)(uintptr_t)(0xb482));
  *(uint16_t *)(uintptr_t)(0xb482) = 0x20;
  tbc_call((const void *)acq_mcu_sync_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
  val_1 = tbc_call((const void *)tb_holdoff_trig_c54b1, *(uint8_t *)(uintptr_t)(0xb461));
  *(uint8_t *)(uintptr_t)(0xb47c) = val_1;
  *(uint8_t *)(uintptr_t)(0xb460) = val_1;
lbl_1:
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  if ((*(uint16_t *)(uintptr_t)(0xb474) & *(uint16_t *)(uintptr_t)(0xb6b0)) != (val & *(uint16_t *)(uintptr_t)(0xb6b0))) {
    tbc_call((const void *)ipc_trig_cfg_cd529);
  }
  return 1;
}

/** @brief ipc_op4e_trig_set_holdoff @ c000:d2b9 (phys 0xCD2B9, 0xCD2B9..0xCD2CF, 23 B) */
uint16_t ipc_op4e_trig_set_holdoff(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)ipc_trig_cfg_cd2d0, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 1;
}

/** @brief ipc_trig_cfg_cd2d0 @ c000:d2d0 (phys 0xCD2D0, 0xCD2D0..0xCD338, 105 B) */
void ipc_trig_cfg_cd2d0(uint16_t arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xb47a) = arg0;
  idx = *(int *)(uintptr_t)(0xb476);
  if (idx != 1) {
    if (idx == 2) {
      idx = tbc_call((const void *)acq_mcu_sync_d42e0, *(uint8_t *)(uintptr_t)(0xb47d));
      if (idx == 0) {
        *(uint16_t *)(uintptr_t)(0xb45e) = arg0;
        return;
      }
      if (idx != 2) {
        return;
      }
      tbc_call((const void *)acq_mcu_sync_d42b9, *(uint8_t *)(uintptr_t)(0xb47d));
      return;
    }
    if ((idx != 3) && (idx != 4)) {
      return;
    }
  }
  *(uint16_t *)(uintptr_t)(0xb45e) = arg0;
  return;
}

/** @brief ipc_op4a_trig_set_slope @ c000:d339 (phys 0xCD339, 0xCD339..0xCD34E, 22 B) */
uint16_t ipc_op4a_trig_set_slope(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xb478) = 0;
  *(uint16_t *)(uintptr_t)(0xb45c) = 0;
  return 0;
}

/** @brief ipc_op4b_trig_set_coupling @ c000:d34f (phys 0xCD34F, 0xCD34F..0xCD364, 22 B) */
uint16_t ipc_op4b_trig_set_coupling(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xb478) = 1;
  *(uint16_t *)(uintptr_t)(0xb45c) = 1;
  return 0;
}

/** @brief ipc_op4c_trig_set_atten @ c000:d365 (phys 0xCD365, 0xCD365..0xCD3C8, 100 B) */
uint16_t ipc_op4c_trig_set_atten(uint32_t arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
  if (*(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2) == 1) {
    idx_1 = 0x80;
  }
  else {
    idx_1 = 0;
  }
  *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (idx_1 - *(int *)(uintptr_t)(0xb47e));
  *(int *)(uintptr_t)(0xb47e) = idx_1;
  idx = *(int *)(uintptr_t)(0xb476);
  if (idx != 1) {
    if (idx == 2) {
      idx = tbc_call((const void *)acq_mcu_sync_d42e0, *(uint8_t *)(uintptr_t)(0xb47d));
      if (idx != 0) {
        return 1;
      }
    }
    else if ((idx != 3) && (idx != 4)) {
      return 1;
    }
  }
  *(uint16_t *)(uintptr_t)(0xb474) = *(uint16_t *)(uintptr_t)(0xb490);
  *(int *)(uintptr_t)(0xb462) = idx_1;
  return 1;
}

/** @brief ipc_op4d_trig_set_level_dac @ c000:d3c9 (phys 0xCD3C9, 0xCD3C9..0xCD42C, 100 B) */
bool ipc_op4d_trig_set_level_dac(uint32_t arg0)
{
    int idx = 0;
    int saved_si = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)saved_si;
    (void)seg_ds;
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  if (idx == 0) {
    saved_si = 0x1000;
  }
  else if (idx == 1) {
    saved_si = 0;
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  idx = *(int *)(uintptr_t)(0xb480);
  if (saved_si != idx) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (saved_si - *(int *)(uintptr_t)(0xb480));
    *(int *)(uintptr_t)(0xb480) = saved_si;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (saved_si - *(int *)(uintptr_t)(0xb464));
    *(int *)(uintptr_t)(0xb464) = saved_si;
    tbc_call((const void *)ipc_trig_cfg_cd529);
  }
  return saved_si != idx;
}

/** @brief ipc_trig_cfg_cd42d @ c000:d42d (phys 0xCD42D, 0xCD42D..0xCD490, 100 B) */
bool ipc_trig_cfg_cd42d(uint32_t arg0)
{
    int idx = 0;
    int saved_si = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)saved_si;
    (void)seg_ds;
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  if (idx == 0) {
    saved_si = 0x800;
  }
  else if (idx == 1) {
    saved_si = 0;
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  idx = *(int *)(uintptr_t)(0xb48a);
  if (saved_si != idx) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (saved_si - *(int *)(uintptr_t)(0xb48a));
    *(int *)(uintptr_t)(0xb48a) = saved_si;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (saved_si - *(int *)(uintptr_t)(0xb46e));
    *(int *)(uintptr_t)(0xb46e) = saved_si;
    tbc_call((const void *)ipc_trig_cfg_cd529);
  }
  return saved_si != idx;
}

/** @brief ipc_op4f_trig_set_dly_adj @ c000:d491 (phys 0xCD491, 0xCD491..0xCD4DC, 76 B) */
bool ipc_op4f_trig_set_dly_adj(uint32_t arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
  if (*(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2) == 1) {
    idx_1 = 0x100;
  }
  else {
    idx_1 = 0;
  }
  idx = *(int *)(uintptr_t)(0xb486);
  if (idx_1 != idx) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (idx_1 - *(int *)(uintptr_t)(0xb486));
    *(int *)(uintptr_t)(0xb486) = idx_1;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (idx_1 - *(int *)(uintptr_t)(0xb46a));
    *(int *)(uintptr_t)(0xb46a) = idx_1;
    tbc_call((const void *)ipc_trig_cfg_cd529);
  }
  return idx_1 != idx;
}

/** @brief ipc_trig_cfg_cd4dd @ c000:d4dd (phys 0xCD4DD, 0xCD4DD..0xCD528, 76 B) */
bool ipc_trig_cfg_cd4dd(uint32_t arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
  if (*(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2) == 1) {
    idx_1 = 0x400;
  }
  else {
    idx_1 = 0;
  }
  idx = *(int *)(uintptr_t)(0xb488);
  if (idx_1 != idx) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (idx_1 - *(int *)(uintptr_t)(0xb488));
    *(int *)(uintptr_t)(0xb488) = idx_1;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (idx_1 - *(int *)(uintptr_t)(0xb46c));
    *(int *)(uintptr_t)(0xb46c) = idx_1;
    tbc_call((const void *)ipc_trig_cfg_cd529);
  }
  return idx_1 != idx;
}

/** @brief ipc_trig_cfg_cd529 @ c000:d529 (phys 0xCD529, 0xCD529..0xCD550, 40 B) */
void ipc_trig_cfg_cd529(void)
{
    uint16_t val = 0;
    uint16_t reg_dx = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)reg_dx;
    (void)seg_ds;
  tbc_call((const void *)acq_task_service_ca6a0);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(uint16_t *)(uintptr_t)(0xb474);
  val = tbc_call((const void *)acq_task_service_cabb0);
  *(uint16_t *)(uintptr_t)(0xb23e) = val;
  *(uint16_t *)(uintptr_t)(0xb240) = reg_dx;
  *(uint16_t *)(uintptr_t)(0xb23c) = 1;
  return;
}

/** @brief ipc_op50_trig_set_prescale @ c000:d551 (phys 0xCD551, 0xCD551..0xCD57E, 46 B) */
uint16_t ipc_op50_trig_set_prescale(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op51_trig_apply_hw @ c000:d57f (phys 0xCD57F, 0xCD57F..0xCD5AA, 44 B) */
void ipc_op51_trig_apply_hw(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0xb476) == 0) {
    if (*(int *)(uintptr_t)(0xf8) == 1) {
      *(uint16_t *)(uintptr_t)(0xb492) = 6;
    }
    else {
      *(uint16_t *)(uintptr_t)(0xb492) = 4;
    }
  }
  else {
    *(uint16_t *)(uintptr_t)(0xb492) = 3;
  }
  return;
}

/** @brief ipc_op01_exec_handshake_init @ c000:d5ab (phys 0xCD5AB, 0xCD5AB..0xCD619, 111 B) */
uint16_t ipc_op01_exec_handshake_init(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  *(uint8_t *)(uintptr_t)(0xa7b5) = 0;
  tbc_call((const void *)acq_mcu_bank_d405c);
  *(uint8_t *)(uintptr_t)(0xa7b4) = 1;
  *(uint8_t *)(uintptr_t)(0xa7b7) = 1;
  *(uint8_t *)(uintptr_t)(0xa7b6) = 0;
  *(uint16_t *)(uintptr_t)(0xa46) = *(uint16_t *)(uintptr_t)(0xa44);
  *(uint16_t *)(uintptr_t)(0xa44) = 0;
  *(uint16_t *)(uintptr_t)(0xb6a8) = *(uint16_t *)(uintptr_t)(0xb6a6);
  *(uint16_t *)(uintptr_t)(0xb6ac) = *(uint16_t *)(uintptr_t)(0xb6aa);
  *(uint8_t *)(uintptr_t)(0xbae5) = *(uint8_t *)(uintptr_t)(0xbae4);
  *(uint16_t *)(uintptr_t)(0xb8f2) = *(uint16_t *)(uintptr_t)(0xb8f0);
  *(uint16_t *)(uintptr_t)(0xb8f6) = *(uint16_t *)(uintptr_t)(0xb8f4);
  tbc_call((const void *)acq_acq_sweep_c68a3, 0xbb2a,seg_ds);
  return 3;
}

/** @brief ipc_op04_exec_set_peer_id @ c000:d61a (phys 0xCD61A, 0xCD61A..0xCD67D, 100 B) */
uint16_t ipc_op04_exec_set_peer_id(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  *(uint8_t *)(uintptr_t)(0xa7b4) = 0;
  *(uint8_t *)(uintptr_t)(0xa7b7) = 0;
  *(uint8_t *)(uintptr_t)(0xa7b6) = 1;
  *(uint16_t *)(uintptr_t)(0xa44) = *(uint16_t *)(uintptr_t)(0xa46);
  *(uint16_t *)(uintptr_t)(0xb6a6) = *(uint16_t *)(uintptr_t)(0xb6a8);
  *(uint16_t *)(uintptr_t)(0xb6aa) = *(uint16_t *)(uintptr_t)(0xb6ac);
  *(uint8_t *)(uintptr_t)(0xbae4) = *(uint8_t *)(uintptr_t)(0xbae5);
  *(uint16_t *)(uintptr_t)(0xb8f0) = *(uint16_t *)(uintptr_t)(0xb8f2);
  *(uint16_t *)(uintptr_t)(0xb8f4) = *(uint16_t *)(uintptr_t)(0xb8f6);
  tbc_call((const void *)acq_mcu_bank_d405c);
  tbc_call((const void *)acq_acq_sweep_c68a3, 0xbae6,seg_ds);
  return 3;
}

/** @brief ipc_op02_exec_query_status @ c000:d67e (phys 0xCD67E, 0xCD67E..0xCD6D7, 90 B) */
uint16_t ipc_op02_exec_query_status(void)
{
    uint8_t * reg_bx = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    (void)reg_bx;
    (void)seg_es;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  *(uint8_t *)(uintptr_t)(0xa7b5) = 1;
  *(uint8_t *)(uintptr_t)(0xc0b) = 1;
  *(uint16_t *)(uintptr_t)(0xb6a6) = 0;
  *(uint16_t *)(uintptr_t)(0xb6aa) = 0;
  *(uint8_t *)(uintptr_t)(0xbae4) = 0;
  *(uint16_t *)(uintptr_t)(0xb8f0) = 0;
  *(uint16_t *)(uintptr_t)(0xb8f4) = 0;
  tbc_call((const void *)acq_mcu_bank_c62ac, 0);
  *reg_bx = 2;
  tbc_call((const void *)acq_mcu_bank_d405c);
  tbc_call((const void *)acq_acq_sweep_c688a, 0xbae6,seg_ds);
  return 3;
}

/** @brief ipc_sys_hs_cd6d8 @ c7cd:5a08 (phys 0xCD6D8, 0xCD6D8..0xCD6DE, 7 B) */
uint16_t ipc_sys_hs_cd6d8(void)
{
  return 3;
}

/** @brief ipc_op03_exec_config_system @ c000:d6df (phys 0xCD6DF, 0xCD6DF..0xCD735, 87 B) */
uint16_t ipc_op03_exec_config_system(uint32_t arg0)
{
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_cs;
    (void)seg_ds;
  if ((*(int *)(uintptr_t)(0xee) == 1) && (*(int *)(uintptr_t)(0xb6aa) == 0)) {
    *(uint16_t *)(uintptr_t)(0xee) = 0;
  }
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    seg_cs = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  if (*(char *)(uintptr_t)(0xa7b5) == '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
  }
  *(uint16_t *)(uintptr_t)(0xa7be) = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  *(uint16_t *)(uintptr_t)(0xa7bc) = 0;
  *(uint8_t *)(uintptr_t)(0xa7b6) = 1;
  *(uint8_t *)(uintptr_t)(0xc0a) = 1;
  tbc_call((const void *)mcu_sync_all_impl);
  return 3;
}

/** @brief ipc_op05_exec_sync_ack @ c000:d736 (phys 0xCD736, 0xCD736..0xCD77D, 72 B) */
uint16_t ipc_op05_exec_sync_ack(uint32_t arg0)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)seg_ds;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  if (idx < 0) {
    idx = -idx;
    while (idx = idx + -1, -1 < idx) {
      *(uint8_t *)(uintptr_t)(*(uint8_t *)(uintptr_t)(idx + (int)(uintptr_t)arg0 + 4) + 0xb496) = 1;
    }
  }
  else {
    *(uint8_t *)(uintptr_t)(idx + -0x4b6a) = 1;
  }
  return 0;
}

/** @brief ipc_op41_tb_set_window_mode @ cd77:000f (phys 0xCD77F, 0xCD77F..0xCD799, 27 B) */
void ipc_op41_tb_set_window_mode(uint16_t arg0,uint32_t arg1)
{
    (void)arg0;
    (void)arg1;
  tbc_call((const void *)ipc_sys_hs_cd7b6, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  return;
}

/** @brief ipc_op42_tb_set_delay_ref @ c000:d79a (phys 0xCD79A, 0xCD79A..0xCD7B5, 28 B) */
void ipc_op42_tb_set_delay_ref(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)ipc_sys_hs_cd7b6, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return;
}

/** @brief ipc_sys_hs_cd7b6 @ c000:d7b6 (phys 0xCD7B6, 0xCD7B6..0xCD822, 109 B) */
uint16_t ipc_sys_hs_cd7b6(uint16_t arg0,uint16_t arg1)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_1;
    (void)seg_ds;
  if (*(uint8_t *)(uintptr_t)(arg0 + 0xbb90) == arg1) {
    val_1 = 0;
  }
  else {
    val = arg0 & 0xfffe;
    *(uint8_t *)(uintptr_t)(val + 0xbb91) = (uint8_t)arg1;
    *(uint8_t *)(uintptr_t)(val + 0xbb90) = (uint8_t)arg1;
    tbc_call((const void *)acq_mcu_sync_d4338, val);
    if (*(char *)(uintptr_t)((arg0 >> 2) + 0xbb6e) == -1) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xd3f4);
    }
    if (*(int *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((arg0 >> 2) + 0xbb6e) * 2 + -0x451a) == 0) {
      val_1 = 0;
    }
    else {
      val_1 = 5;
    }
  }
  return val_1;
}

/** @brief ipc_sys_hs_cd823 @ c000:d823 (phys 0xCD823, 0xCD823..0xCD94D, 299 B) */
void ipc_sys_hs_cd823(void)
{
    uint8_t flag = 0;
    uint16_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    int idx_2 = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)flag;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)idx_2;
    (void)seg_es;
    (void)seg_ds;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  slot_2 = 0;
  slot_1 = 0;
  slot = 0;
  val = 0;
  do {
    if (*(uint16_t *)(uintptr_t)(0xa798) <= val) {
      return;
    }
    *(uint8_t *)(uintptr_t)(val + 0x7308) = *(uint8_t *)(uintptr_t)(val + 0x7308) & 0x7f;
    flag = *(uint8_t *)(uintptr_t)(val + 0x63f0);
    if ((flag & 0x80) == 0) {
      idx_2 = (uint16_t)(uintptr_t)flag + slot_1;
      idx = slot_2 + (uint16_t)*(uint8_t *)(uintptr_t)(val + 0x7308);
      val_1 = val;
      for (; idx_1 = slot, slot_1 < idx_2; slot_1 = slot_1 + 1) {
        tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(slot_1 * 2 + -0x792c));
        if (*(char *)(uintptr_t)(*(uint8_t *)(uintptr_t)(val_1 + 2) + 0xbb90) != '\0') {
          *(uint8_t *)(uintptr_t)(val + 0x7308) = *(uint8_t *)(uintptr_t)(val + 0x7308) | 0x80;
          slot_1 = idx_2;
          goto lbl;
        }
      }
      for (; slot_1 = idx_2, slot_2 < idx; slot_2 = slot_2 + 1) {
        tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(slot_2 * 2 + -0x7588) >> 4);
        if (*(char *)(uintptr_t)(*(uint8_t *)(uintptr_t)(val_1 + 2) + 0xbb90) != '\0') {
          *(uint8_t *)(uintptr_t)(val + 0x7308) = *(uint8_t *)(uintptr_t)(val + 0x7308) | 0x80;
          break;
        }
      }
    }
    else {
      idx_1 = slot + (flag & 0xff7f);
      idx_2 = idx_1;
      for (; idx = slot_2, slot < idx_1; slot = slot + 1) {
        tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(slot * 2 + -0x7de0));
        if (*(char *)(uintptr_t)(*(uint8_t *)(uintptr_t)(idx_2 + 2) + 0xbb90) != '\0') {
          *(uint8_t *)(uintptr_t)(val + 0x7308) = *(uint8_t *)(uintptr_t)(val + 0x7308) | 0x80;
          break;
        }
      }
    }
lbl:
    slot = idx_1;
    slot_2 = idx;
    val = val + 1;
  } while( true );
}

/** @brief ipc_op58_head_select_slot @ cd94:000f (phys 0xCD94F, 0xCD94F..0xCD963, 21 B) */
uint16_t ipc_op58_head_select_slot(uint16_t arg0,uint32_t arg1)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xa7c0) = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2);
  return 0;
}

/** @brief ipc_op5e_head_set_strobe_drv @ c000:d964 (phys 0xCD964, 0xCD964..0xCD995, 50 B) */
uint16_t ipc_op5e_head_set_strobe_drv(uint32_t arg0)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)seg_ds;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  *(uint16_t *)(uintptr_t)(0xb8f4) = *(uint16_t *)(uintptr_t)(idx + 2);
  if (*(int *)(uintptr_t)(idx + 6) == 0) {
    *(uint16_t *)(uintptr_t)(0xb8f0) = *(uint16_t *)(uintptr_t)(idx + 4);
  }
  else {
    *(int *)(uintptr_t)(0xb8f0) = *(int *)(uintptr_t)(0xb8f0) + *(int *)(uintptr_t)(idx + 4);
  }
  return 0;
}

/** @brief ipc_op5f_head_set_tdr_polarity @ c000:d996 (phys 0xCD996, 0xCD996..0xCD9EF, 90 B) */
uint16_t ipc_op5f_head_set_tdr_polarity(uint32_t arg0)
{
    uint16_t val = 0;
    (void)arg0;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4));
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op60_head_set_tdr_amp @ c000:d9f0 (phys 0xCD9F0, 0xCD9F0..0xCDA47, 88 B) */
uint16_t ipc_op60_head_set_tdr_amp(uint32_t arg0)
{
    uint16_t val = 0;
    (void)arg0;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4));
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op62_head_cal_offset @ c000:da48 (phys 0xCDA48, 0xCDA48..0xCDA6F, 40 B) */
uint16_t ipc_op62_head_cal_offset(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op63_head_cal_gain @ c000:da70 (phys 0xCDA70, 0xCDA70..0xCDAB6, 71 B) */
uint16_t ipc_op63_head_cal_gain(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op64_head_between_adj @ c000:dab7 (phys 0xCDAB7, 0xCDAB7..0xCDB3D, 135 B) */
uint16_t ipc_op64_head_between_adj(uint32_t arg0)
{
    uint16_t seg_ss = 0;
    uint8_t tmp_var_1 [8] = {0};
    uint8_t tmp_var [14] = {0};
    (void)arg0;
    (void)seg_ss;
    (void)tmp_var_1;
    (void)tmp_var;
  tbc_call((const void *)acq_acq_sweep_c68a3, tmp_var_1,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c68a3, tmp_var,seg_ss);
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op61_head_read_id_eeprom @ c000:db3e (phys 0xCDB3E, 0xCDB3E..0xCDB74, 55 B) */
uint16_t ipc_op61_head_read_id_eeprom(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op65_head_cal_strobe_skew @ cd94:0235 (phys 0xCDB75, 0xCDB75..0xCDBE3, 111 B) */
uint16_t ipc_op65_head_cal_strobe_skew(uint16_t arg0,uint32_t arg1)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)seg_ds;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg1 + 4);
  if (idx == -1) {
    idx = tbc_call((const void *)ipc_mcu_bank_cdc6d, 0);
    if (idx == -1) goto lbl;
  }
  idx_1 = tbc_call((const void *)ipc_head_cal_cdd18, idx);
  if (idx_1 == 0) {
    if (slot == 0) {
      idx = -1;
    }
  }
  else {
    idx = -1;
  }
lbl:
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  *(int *)(uintptr_t)(0xbc2c) = idx;
  return 0;
}

/** @brief ipc_op66_head_cal_ramp_corr @ cd94:02a4 (phys 0xCDBE4, 0xCDBE4..0xCDC6C, 137 B) */
uint16_t ipc_op66_head_cal_ramp_corr(uint16_t arg0,uint32_t arg1)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)seg_ds;
  val = (uint16_t)*(uint8_t *)(uintptr_t)((*(int *)(uintptr_t)(0xbc2c) >> 2) + -0x4492);
  if ((val == 0xff) || (*(int *)(uintptr_t)(0xb9c4) < (int)(uintptr_t)val)) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  idx = tbc_call((const void *)ipc_mcu_bank_cdc6d, val);
  if ((idx != -1) && (idx_1 = tbc_call((const void *)ipc_head_cal_cdd18, idx), idx_1 != 0)) {
    idx = -1;
  }
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  *(int *)(uintptr_t)(0xbc2c) = idx;
  return 0;
}

/** @brief ipc_mcu_bank_cdc6d @ c000:dc6d (phys 0xCDC6D, 0xCDC6D..0xCDD17, 171 B) */
int ipc_mcu_bank_cdc6d(int arg0,uint16_t arg1,int arg2)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    int slot_1 = 0;
    uint16_t slot_2 = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)idx;
    (void)seg_ds;
    (void)slot_1;
    (void)slot_2;
    (void)slot;
  if (arg2 == 0) goto lbl_1;
  val = *(uint32_t *)(uintptr_t)(arg0 * 4 + -0x4708);
  slot_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  slot_1 = (int)(uintptr_t)val;
  idx = (int)(uintptr_t)arg1 >> 1;
  if ((arg1 & 1) != 0) goto lbl;
  do {
    if (*(int *)(uintptr_t)(slot_1 + idx * 0x94 + 0x2a68) != 0) {
      slot = 1;
      goto lbl_2;
    }
lbl:
    idx = idx + 1;
    while (1 < idx) {
      arg0 = arg0 + 1;
lbl_1:
      if (*(int *)(uintptr_t)(0xb9c4) < arg0) {
        return -1;
      }
      val = *(uint32_t *)(uintptr_t)(arg0 * 4 + -0x4708);
      slot_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      slot_1 = (int)(uintptr_t)val;
      idx = 0;
    }
  } while (*(int *)(uintptr_t)(slot_1 + idx * 0x94 + 0x2a66) == 0);
  slot = 0;
lbl_2:
  return slot + idx * 2 + *(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + arg0 * 2) * 4;
}

/** @brief ipc_head_cal_cdd18 @ c000:dd18 (phys 0xCDD18, 0xCDD18..0xCDDF1, 218 B) */
uint16_t ipc_head_cal_cdd18(int arg0,uint32_t arg1)
{
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)seg_ds;
    (void)slot;
  *(uint16_t *)(uintptr_t)(0xbc2a) = 0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  tbc_call((const void *)acq_acq_sweep_c9e33, arg0);
  slot = 0;
  do {
    if (*(int *)(uintptr_t)(0xbc2a) != 0) {
      tbc_call((const void *)acq_acq_sweep_c68a3, (int)(uintptr_t)arg1 + 4,(int)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10));
      *(uint16_t *)(uintptr_t)(arg0 * 2 + 0x1f6) = *(uint16_t *)(uintptr_t)(0xbc2e);
      if ((*(uint16_t *)(uintptr_t)(0xbc2e) & 0x120) == 0x120) {
        slot = 0;
        while ((slot < 5 && (*(int *)(uintptr_t)(slot * 0xc + -0x43cc) != 1))) {
          slot = slot + 1;
        }
        if (slot == 5) {
          tbc_call((const void *)oper_isr_handler_ca8be, 0xc688);
        }
        tbc_call((const void *)ipc_shm_rec_d0702, arg0);
      }
      return 0;
    }
    slot = slot + 1;
  } while (slot < 1000);
  if (*(char *)(uintptr_t)((arg0 >> 2) + -0x4492) != -1) {
    tbc_call((const void *)acq_mcu_sync_d3aa0, arg0 >> 2);
  }
  return 1;
}

/** @brief ipc_op67_head_cal_commit @ c000:ddf2 (phys 0xCDDF2, 0xCDDF2..0xCDE39, 72 B) */
uint16_t ipc_op67_head_cal_commit(uint32_t arg0)
{
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)seg_ds;
    (void)slot;
  slot = (uint16_t)(uintptr_t)((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x4000) == 0);
  *(uint16_t *)(uintptr_t)(0xccea) = slot;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op69_head_query_temp @ c000:de3a (phys 0xCDE3A, 0xCDE3A..0xCDE69, 48 B) */
uint16_t ipc_op69_head_query_temp(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_head_cal_cde6a @ c000:de6a (phys 0xCDE6A, 0xCDE6A..0xCDE80, 23 B) */
uint16_t ipc_head_cal_cde6a(uint16_t arg0)
{
    uint16_t slot = 0;
    (void)arg0;
    (void)slot;
  slot = CONCAT11((uint8_t)arg0,TBC_HI8(arg0));
  return slot;
}

/** @brief ipc_head_cal_cde81 @ c000:de81 (phys 0xCDE81, 0xCDE81..0xCDF42, 194 B) */
uint32_t ipc_head_cal_cde81(uint16_t arg0,int arg1)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t frame_buf [64] = {0};
    int slot_1 = 0;
    uint16_t slot_4 = 0;
    int slot_3 = 0;
    uint16_t slot_5 = 0;
    int slot_2 = 0;
    uint32_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_buf;
    (void)slot_1;
    (void)slot_4;
    (void)slot_3;
    (void)slot_5;
    (void)slot_2;
    (void)slot;
  val = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
  slot_5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  slot_3 = (int)(uintptr_t)val;
  slot_2 = (int)(uintptr_t)(arg0 & 3) >> 1;
  slot = CONCAT22(slot_5,slot_3 + slot_2 * 0x94 + 0x2a66);
  for (idx = 0; idx < 0x1c; idx = idx + 1) {
    frame_buf[idx] = (uint8_t)idx;
  }
  for (idx = 0x1c; idx < 0x28; idx = idx + 1) {
    frame_buf[idx] = (char)idx + 2;
  }
  for (idx = 0x28; idx < 0x2d; idx = idx + 1) {
    frame_buf[idx] = (char)idx + 4;
  }
  for (idx = 0x2d; idx < 0x32; idx = idx + 1) {
    frame_buf[idx] = (char)idx + 6;
  }
  for (idx = 0x32; idx < 0x37; idx = idx + 1) {
    frame_buf[idx] = (char)idx + 8;
  }
  for (idx = 0x37; idx < 0x40; idx = idx + 1) {
    frame_buf[idx] = (char)idx + 10;
  }
  return CONCAT22((int)(uintptr_t)slot,(uint16_t)(uintptr_t)frame_buf[arg1] << 1);
}

/** @brief ipc_op06_chan_clear_mask @ c000:df43 (phys 0xCDF43, 0xCDF43..0xCDF72, 48 B) */
uint16_t ipc_op06_chan_clear_mask(uint32_t arg0)
{
    int idx = 0;
    uint16_t val = 0;
    int reg_bx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)reg_bx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  tbc_call((const void *)acq_init_cfg_c6345, idx);
  *(uint8_t *)(uintptr_t)(reg_bx + 0x26) = *(uint8_t *)(uintptr_t)(reg_bx + 0x26) & ~(uint8_t)val;
  if (idx == -1) {
    val = 0;
  }
  else {
    val = 3;
  }
  return val;
}

/** @brief ipc_op07_chan_set_mask @ c000:df73 (phys 0xCDF73, 0xCDF73..0xCDFA0, 46 B) */
uint16_t ipc_op07_chan_set_mask(uint32_t arg0)
{
    uint8_t flag = 0;
    int idx = 0;
    int reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)flag;
    (void)idx;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  flag = *(uint8_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  tbc_call((const void *)acq_init_cfg_c6345, idx);
  *(uint8_t *)(uintptr_t)(reg_bx + 0x26) = *(uint8_t *)(uintptr_t)(reg_bx + 0x26) | flag;
  if (idx == -1) {
    val = 0;
  }
  else {
    val = 3;
  }
  return val;
}

/** @brief ipc_op09_chan_enable_bank @ c000:dfa1 (phys 0xCDFA1, 0xCDFA1..0xCDFF3, 83 B) */
uint16_t ipc_op09_chan_enable_bank(uint32_t arg0)
{
    char ch = 0;
    int idx = 0;
    int idx_1 = 0;
    int reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)ch;
    (void)idx;
    (void)idx_1;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  tbc_call((const void *)acq_init_cfg_c6345, idx);
  ch = *(char *)(uintptr_t)(reg_bx + 0x27);
  idx_1 = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 4);
  *(uint8_t *)(uintptr_t)(reg_bx + 0x27) = (char)idx_1;
  if (idx == -1) {
    val = 0;
  }
  else if ((ch == '\0') || (idx_1 == 0)) {
    val = 3;
  }
  else {
    val = 0;
  }
  return val;
}

/** @brief ipc_op6a_chan_set_aux_flags @ c000:dff4 (phys 0xCDFF4, 0xCDFF4..0xCE047, 84 B) */
uint16_t ipc_op6a_chan_set_aux_flags(uint32_t arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  if (idx == 1) {
    *(uint16_t *)(uintptr_t)(0xc0c) = 0x32a;
    *(uint16_t *)(uintptr_t)(0xc0e) = 0xcc3f;
    *(uint16_t *)(uintptr_t)(0xc10) = 0;
  }
  else if (idx == 2) {
    *(uint16_t *)(uintptr_t)(0xc0c) = 0x3c6;
    *(uint16_t *)(uintptr_t)(0xc0e) = 0xcc3f;
    *(uint16_t *)(uintptr_t)(0xc10) = 1;
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  return 1;
}

/** @brief ipc_op0a_chan_disable_bank @ c000:e048 (phys 0xCE048, 0xCE048..0xCE0CF, 136 B) */
uint16_t ipc_op0a_chan_disable_bank(uint32_t arg0)
{
    char ch = 0;
    uint16_t val = 0;
    int reg_bx = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)ch;
    (void)val;
    (void)reg_bx;
    (void)idx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  ch = *(char *)(uintptr_t)(reg_bx + 0x27);
  if ((ch == '\0') || (ch == '\x01')) {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x32) = *(uint16_t *)(uintptr_t)(idx + 4);
    val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(reg_bx + 0x32));
    *(uint16_t *)(uintptr_t)(reg_bx + 0x30) = val;
  }
  else if (ch == '\x02') {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x30) = *(uint16_t *)(uintptr_t)(idx + 4);
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  return 0;
}

/** @brief ipc_op0b_chan_set_coupling @ c000:e0d0 (phys 0xCE0D0, 0xCE0D0..0xCE157, 136 B) */
uint16_t ipc_op0b_chan_set_coupling(uint32_t arg0)
{
    char ch = 0;
    uint16_t val = 0;
    int reg_bx = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)ch;
    (void)val;
    (void)reg_bx;
    (void)idx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  ch = *(char *)(uintptr_t)(reg_bx + 0x27);
  if ((ch == '\0') || (ch == '\x01')) {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x2a) = *(uint16_t *)(uintptr_t)(idx + 4);
    val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(reg_bx + 0x2a));
    *(uint16_t *)(uintptr_t)(reg_bx + 0x28) = val;
  }
  else if (ch == '\x02') {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x28) = *(uint16_t *)(uintptr_t)(idx + 4);
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  return 0;
}

/** @brief ipc_op0d_chan_set_gain @ c000:e158 (phys 0xCE158, 0xCE158..0xCE1DF, 136 B) */
uint16_t ipc_op0d_chan_set_gain(uint32_t arg0)
{
    char ch = 0;
    uint16_t val = 0;
    int reg_bx = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)ch;
    (void)val;
    (void)reg_bx;
    (void)idx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  ch = *(char *)(uintptr_t)(reg_bx + 0x27);
  if ((ch == '\0') || (ch == '\x01')) {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x2e) = *(uint16_t *)(uintptr_t)(idx + 4);
    val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(reg_bx + 0x2e));
    *(uint16_t *)(uintptr_t)(reg_bx + 0x2c) = val;
  }
  else if (ch == '\x02') {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x2c) = *(uint16_t *)(uintptr_t)(idx + 4);
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  return 0;
}

/** @brief ipc_op0c_chan_set_offset @ c000:e1e0 (phys 0xCE1E0, 0xCE1E0..0xCE296, 183 B) */
uint16_t ipc_op0c_chan_set_offset(uint32_t arg0)
{
    int idx = 0;
    char ch = 0;
    int reg_bx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)idx;
    (void)ch;
    (void)reg_bx;
    (void)idx_1;
    (void)val;
    (void)val_1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  val_1 = 0xc62a;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx_1 + 2));
  if (*(int *)(uintptr_t)(idx_1 + 6) == 0) {
    idx = reg_bx + 0x34;
  }
  else {
    if (*(int *)(uintptr_t)(idx_1 + 6) != 1) {
      val_1 = 0xca77;
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
    }
    idx = reg_bx + 0x40;
  }
  ch = *(char *)(uintptr_t)(reg_bx + 0x27);
  if ((ch == '\0') || (ch == '\x01')) {
    *(uint16_t *)(uintptr_t)(idx + 6) = *(uint16_t *)(uintptr_t)(idx_1 + 4);
    val_1 = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(idx + 6));
    *(uint16_t *)(uintptr_t)(idx + 4) = val_1;
  }
  else if (ch == '\x02') {
    *(uint16_t *)(uintptr_t)(idx + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4);
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be, val_1);
  }
  return 0;
}

/** @brief ipc_op0e_chan_set_head_cal @ c000:e297 (phys 0xCE297, 0xCE297..0xCE2F5, 95 B) */
uint16_t ipc_op0e_chan_set_head_cal(uint32_t arg0)
{
    int reg_bx = 0;
    int idx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)reg_bx;
    (void)idx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  if (*(int *)(uintptr_t)(idx + 6) == 0) {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x34) = *(uint16_t *)(uintptr_t)(idx + 4);
    tbc_call((const void *)ipc_chan_mask_ce382, reg_bx,val);
  }
  else {
    if (*(int *)(uintptr_t)(idx + 6) != 1) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
    }
    *(uint16_t *)(uintptr_t)(reg_bx + 0x40) = *(uint16_t *)(uintptr_t)(idx + 4);
    tbc_call((const void *)ipc_chan_mask_ce355, reg_bx,val);
  }
  return 0;
}

/** @brief ipc_chan_mask_ce2f6 @ c000:e2f6 (phys 0xCE2F6, 0xCE2F6..0xCE354, 95 B) */
uint16_t ipc_chan_mask_ce2f6(uint32_t arg0)
{
    int reg_bx = 0;
    int idx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)reg_bx;
    (void)idx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  if (*(int *)(uintptr_t)(idx + 6) == 0) {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x36) = *(uint16_t *)(uintptr_t)(idx + 4);
    tbc_call((const void *)ipc_chan_mask_ce382, reg_bx,val);
  }
  else {
    if (*(int *)(uintptr_t)(idx + 6) != 1) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
    }
    *(uint16_t *)(uintptr_t)(reg_bx + 0x42) = *(uint16_t *)(uintptr_t)(idx + 4);
    tbc_call((const void *)ipc_chan_mask_ce355, reg_bx,val);
  }
  return 0;
}

/** @brief ipc_chan_mask_ce355 @ c000:e355 (phys 0xCE355, 0xCE355..0xCE381, 45 B) */
void ipc_chan_mask_ce355(uint32_t arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 0x46));
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 0x44) = val;
  return;
}

/** @brief ipc_chan_mask_ce382 @ c000:e382 (phys 0xCE382, 0xCE382..0xCE3F0, 111 B) */
void ipc_chan_mask_ce382(uint32_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(idx + 0x32));
  *(uint16_t *)(uintptr_t)(idx + 0x30) = val;
  val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(idx + 0x2a));
  *(uint16_t *)(uintptr_t)(idx + 0x28) = val;
  val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(idx + 0x2e));
  *(uint16_t *)(uintptr_t)(idx + 0x2c) = val;
  val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(idx + 0x3a));
  *(uint16_t *)(uintptr_t)(idx + 0x38) = val;
  return;
}

/** @brief ipc_chan_mask_ce3f1 @ c000:e3f1 (phys 0xCE3F1, 0xCE3F1..0xCE45F, 111 B) */
uint16_t ipc_chan_mask_ce3f1(uint32_t arg0)
{
    char ch = 0;
    int reg_bx = 0;
    int idx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)ch;
    (void)reg_bx;
    (void)idx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  if (*(int *)(uintptr_t)(idx + 6) == 0) {
    reg_bx = reg_bx + 0x34;
  }
  else {
    if (*(int *)(uintptr_t)(idx + 6) != 1) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
    }
    reg_bx = reg_bx + 0x40;
  }
  ch = (char)*(uint16_t *)(uintptr_t)(idx + 4);
  if (*(char *)(uintptr_t)(reg_bx + 8) < '\0') {
    ch = -ch;
  }
  *(char *)(uintptr_t)(reg_bx + 8) = ch;
  return 0;
}

/** @brief ipc_chan_mask_ce460 @ c000:e460 (phys 0xCE460, 0xCE460..0xCE4E7, 136 B) */
uint16_t ipc_chan_mask_ce460(uint32_t arg0)
{
    char ch = 0;
    int reg_bx = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)ch;
    (void)reg_bx;
    (void)idx;
    (void)val;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  if (*(int *)(uintptr_t)(idx + 6) == 0) {
    slot = reg_bx + 0x34;
  }
  else {
    if (*(int *)(uintptr_t)(idx + 6) != 1) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
    }
    slot = reg_bx + 0x40;
  }
  if (*(char *)(uintptr_t)(slot + 8) < '\0') {
    ch = -*(char *)(uintptr_t)(slot + 8);
  }
  else {
    ch = *(char *)(uintptr_t)(slot + 8);
  }
  if (*(int *)(uintptr_t)(idx + 4) == -1) {
    ch = -ch;
  }
  *(char *)(uintptr_t)(slot + 8) = ch;
  return 0;
}

/** @brief ipc_chan_mask_ce4e8 @ c000:e4e8 (phys 0xCE4E8, 0xCE4E8..0xCE538, 81 B) */
uint16_t ipc_chan_mask_ce4e8(uint32_t arg0)
{
    int reg_bx = 0;
    int idx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)reg_bx;
    (void)idx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)(idx + 2));
  if (*(int *)(uintptr_t)(idx + 6) == 0) {
    *(uint8_t *)(uintptr_t)(reg_bx + 0x3d) = *(uint8_t *)(uintptr_t)(idx + 4);
  }
  else {
    if (*(int *)(uintptr_t)(idx + 6) != 1) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
    }
    *(uint8_t *)(uintptr_t)(reg_bx + 0x49) = *(uint8_t *)(uintptr_t)(idx + 4);
  }
  return 0;
}

/** @brief ipc_chan_mask_ce539 @ c000:e539 (phys 0xCE539, 0xCE539..0xCE559, 33 B) */
uint16_t ipc_chan_mask_ce539(uint32_t arg0)
{
    uint16_t val = 0;
    int reg_bx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)val;
    (void)reg_bx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4);
  tbc_call((const void *)acq_init_cfg_c6345, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  *(uint16_t *)(uintptr_t)(reg_bx + 0x3e) = val;
  return 3;
}

/** @brief ipc_chan_mask_ce55a @ c000:e55a (phys 0xCE55A, 0xCE55A..0xCE59B, 66 B) */
uint16_t ipc_chan_mask_ce55a(uint32_t arg0)
{
    uint16_t val = 0;
    int reg_bx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)val;
    (void)reg_bx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  tbc_call((const void *)acq_mcu_bank_c62ac, val);
  tbc_call((const void *)acq_acq_sweep_c68a3, reg_bx + 0x26,val_1);
  *(uint16_t *)(uintptr_t)(reg_bx + 0x3e) = val;
  return 3;
}

/** @brief ipc_op08_acq_set_record_len @ ce59:000d (phys 0xCE59D, 0xCE59D..0xCE60A, 110 B) */
uint16_t ipc_op08_acq_set_record_len(uint16_t arg0,uint32_t arg1)
{
    int idx = 0;
    int idx_1 = 0;
    char * reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)idx_1;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg1 + 2);
  tbc_call((const void *)acq_mcu_bank_c62ac, idx);
  if (reg_bx[0x27] != '\x01') {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  idx_1 = tbc_call((const void *)ipc_sweep_cfg_ce71c, idx);
  if ((idx_1 == 0) && (*(int *)(uintptr_t)((int)(uintptr_t)arg1 + 4) == 0x10)) {
    if (*(int *)(uintptr_t)(reg_bx + 0x3e) != idx) {
      tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(reg_bx + 0x3e));
      if ((*reg_bx == '\0') || (*reg_bx == '\x01')) {
        tbc_call((const void *)ipc_sweep_cfg_ce71c, 0xfff3);
      }
    }
  }
  return 9;
}

/** @brief ipc_sweep_cfg_ce60b @ c9f8:468b (phys 0xCE60B, 0xCE60B..0xCE62E, 36 B) */
uint16_t ipc_sweep_cfg_ce60b(void)
{
    int reg_dx = 0;
    (void)reg_dx;
  if (reg_dx == 1) {
    tbc_call((const void *)ipc_sweep_cfg_ce71c, 0xfff3);
  }
  return 9;
}

/** @brief ipc_op1b_acq_set_avg_weight @ c000:e62f (phys 0xCE62F, 0xCE62F..0xCE71B, 237 B) */
uint16_t ipc_op1b_acq_set_avg_weight(uint32_t arg0)
{
    char ch = 0;
    int idx = 0;
    uint16_t val = 0;
    char * reg_bx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)ch;
    (void)idx;
    (void)val;
    (void)reg_bx;
    (void)val_1;
    (void)seg_ds;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  tbc_call((const void *)acq_mcu_bank_c62ac, val);
  if (((*reg_bx != '\0') || (reg_bx[9] != '\x01')) || (reg_bx[0x15] != '\0')) {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  if (reg_bx[0x14] == '\0') {
    idx = tbc_call((const void *)ipc_sweep_cfg_ce71c, val);
    if (idx != 0) {
      (reg_bx + 0x20)[0] = -3;
      (reg_bx + 0x20)[1] = -1;
      return 9;
    }
  }
  else {
    tbc_call((const void *)acq_task_service_ca6e9);
  }
  ch = reg_bx[2];
  tbc_call((const void *)acq_mcu_sync_d40c5, ch);
  tbc_call((const void *)acq_acq_sweep_c9e33, ch);
  tbc_call((const void *)acq_acq_sweep_c7913, 0xb43c,seg_ds);
  idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
  if (idx == 0) {
    val = tbc_call((const void *)acq_mcu_sync_d3efb, ch);
    *(uint16_t *)(uintptr_t)(reg_bx + 0x20) = val;
    tbc_call((const void *)acq_mcu_sync_d4028, ch);
    tbc_call((const void *)acq_acq_sweep_c6d2b, reg_bx,val_1);
  }
  else {
    (reg_bx + 0x20)[0] = -3;
    (reg_bx + 0x20)[1] = -1;
    tbc_call((const void *)acq_mcu_sync_d4028, ch);
  }
  return 9;
}

/** @brief ipc_sweep_cfg_ce71c @ c000:e71c (phys 0xCE71C, 0xCE71C..0xCE823, 264 B) */
uint16_t ipc_sweep_cfg_ce71c(int arg0,uint32_t arg1,uint32_t arg2,int arg3)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t saved_si = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t tmp_var [4] = {0};
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)saved_si;
    (void)seg_cs;
    (void)seg_ds;
    (void)tmp_var_1;
    (void)tmp_var;
  if (arg0 != -0xd) {
    seg_cs = 0xca06;
    tbc_call((const void *)acq_task_service_ca6e9);
  }
  if (arg3 == 0) {
    saved_si = 0;
  }
  else if (arg3 == 1) {
    saved_si = 1;
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
  }
  tbc_call((const void *)acq_acq_sweep_c70f7, saved_si);
  val_1 = (uint16_t)*(uint8_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2);
  tbc_call((const void *)acq_mcu_sync_d3f4b, val_1);
  tbc_call((const void *)acq_acq_sweep_c9e33, val_1);
  tbc_call((const void *)acq_acq_sweep_c7913, 0xb446,seg_ds);
  idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
  if (idx == 0) {
    (*(tbc_fn_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(0xc0c))(0xc774,val_1,0,*(uint16_t *)(uintptr_t)(0xb408),tmp_var);
    tbc_call((const void *)acq_mcu_sync_d4028, val_1);
    if (arg0 == -0xd) {
      val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
      idx = (int)(uintptr_t)arg2;
      *(uint16_t *)(uintptr_t)(idx + 0x40) = tmp_var[0];
      *(uint16_t *)(uintptr_t)(idx + 0x42) = tmp_var_1;
      tbc_call((const void *)ipc_chan_mask_ce355, idx,val);
    }
    else {
      tbc_call((const void *)acq_acq_sweep_c6bee, arg0);
    }
    val = 0;
  }
  else {
    tbc_call((const void *)acq_mcu_sync_d4028, val_1);
    val = 1;
  }
  return val;
}

/** @brief ipc_op1c_tb_set_sweep_mode @ ce82:0005 (phys 0xCE825, 0xCE825..0xCE8BB, 151 B) */
uint16_t ipc_op1c_tb_set_sweep_mode(uint16_t arg0,uint32_t arg1)
{
    int idx = 0;
    char * str_ptr = 0;
    char * reg_bx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    char * str_ptr_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)str_ptr;
    (void)reg_bx;
    (void)idx_1;
    (void)val;
    (void)val_1;
    (void)str_ptr_1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx_1 = (int)(uintptr_t)arg1;
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx_1 + 2));
  str_ptr_1 = (char *)CONCAT22(val,reg_bx);
  if (*reg_bx != '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a,reg_bx,val);
  }
  val_1 = 0xc721;
  idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(idx_1 + 4),*(uint16_t *)(uintptr_t)(idx_1 + 6),
                        *(uint16_t *)(uintptr_t)(idx_1 + 8));
  if (idx < 0) {
    val_1 = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc721);
  }
  if (*(int *)(uintptr_t)(idx_1 + 10) != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be, val_1);
  }
  str_ptr = (char *)(uintptr_t)(str_ptr_1);
  val = tbc_call((const void *)crt_memcpy_far, idx_1 + 4,val,str_ptr + 10,(int)(uintptr_t)((uint32_t)(uintptr_t)str_ptr_1 >> 0x10),6);
  tbc_call((const void *)acq_acq_sweep_c6cba, str_ptr + 10,val);
  return 0;
}

/** @brief ipc_op48_tb_set_equiv_time @ c000:e8bc (phys 0xCE8BC, 0xCE8BC..0xCE921, 102 B) */
uint16_t ipc_op48_tb_set_equiv_time(uint32_t arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)val_1;
    (void)seg_ds;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  val_1 = 0xc721;
  idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(idx_1 + 2),*(uint16_t *)(uintptr_t)(idx_1 + 4),
                        *(uint16_t *)(uintptr_t)(idx_1 + 6));
  if (idx < 0) {
    val_1 = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc721);
  }
  if (*(int *)(uintptr_t)(idx_1 + 8) != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be, val_1);
  }
  tbc_call((const void *)crt_memcpy_far, idx_1 + 2,val,0xb43c,seg_ds,6);
  tbc_call((const void *)acq_acq_sweep_c6cba, 0xb43c,seg_ds);
  return 1;
}

/** @brief ipc_op46_tb_set_dual_mode @ c000:e922 (phys 0xCE922, 0xCE922..0xCE975, 84 B) */
uint16_t ipc_op46_tb_set_dual_mode(uint32_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  if (*(int *)(uintptr_t)(idx + 10) != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  val = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(idx + 2) != 0);
  tbc_call((const void *)crt_memcpy_far, idx + 4,val_1,val * 6 + -0x4bf4,seg_ds,6);
  tbc_call((const void *)ipc_sweep_cfg_ce9d8, val);
  return 0x10;
}

/** @brief ipc_op47_tb_set_tdr_clock @ c000:e976 (phys 0xCE976, 0xCE976..0xCE9D7, 98 B) */
uint16_t ipc_op47_tb_set_tdr_clock(uint32_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  if (*(int *)(uintptr_t)(idx + 0xc) != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  val = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(idx + 2) != 0);
  tbc_call((const void *)crt_memcpy_far, idx + 6,val_1,val * 6 + -0x4bf4,seg_ds,6);
  *(uint16_t *)(uintptr_t)(val * 2 + -0x4bfc) = *(uint16_t *)(uintptr_t)(idx + 4);
  tbc_call((const void *)ipc_sweep_cfg_ce9d8, val);
  return 0x10;
}

/** @brief ipc_sweep_cfg_ce9d8 @ c000:e9d8 (phys 0xCE9D8, 0xCE9D8..0xCEA28, 81 B) */
void ipc_sweep_cfg_ce9d8(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  tbc_call((const void *)acq_acq_sweep_c743b, arg0 * 6 + -0x4bdc,seg_ds);
  if (arg0 == 1) {
    tbc_call((const void *)acq_acq_sweep_c6cba, 0xb43c,seg_ds);
  }
  else {
    tbc_call((const void *)ipc_sweep_cfg_cea29);
  }
  return;
}

/** @brief ipc_sweep_cfg_cea29 @ c000:ea29 (phys 0xCEA29, 0xCEA29..0xCEAA1, 121 B) */
void ipc_sweep_cfg_cea29(void)
{
    char * reg_bx = 0;
    uint16_t val = 0;
    uint16_t seg_es = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    char * frame_ptr_1 = 0;
    char * frame_ptr = 0;
    (void)reg_bx;
    (void)val;
    (void)seg_es;
    (void)val_1;
    (void)seg_ds;
    (void)frame_ptr_1;
    (void)frame_ptr;
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(0xb6a6));
  frame_ptr = (char *)CONCAT22(seg_es,reg_bx);
  for (val = *(uint16_t *)(uintptr_t)(0xb6a6); -1 < (int)(uintptr_t)val; val = val - 1) {
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
    if (*frame_ptr == '\0') {
      tbc_call((const void *)acq_acq_sweep_c6cba, (char *)(uintptr_t)(frame_ptr) + 10,val_1);
    }
    if ((val & 0xf) == 0) {
      if (0 < (int)(uintptr_t)val) {
        tbc_call((const void *)acq_mcu_bank_c62ac, val - 1);
        frame_ptr = (char *)CONCAT22(val_1,reg_bx);
      }
    }
    else {
      frame_ptr = (char *)CONCAT22(val_1,(char *)(uintptr_t)(frame_ptr) + -100);
    }
  }
  return;
}

/** @brief ipc_op23_mcu_bank_release @ ceaa:0003 (phys 0xCEAA3, 0xCEAA3..0xCEAA9, 7 B) */
uint16_t ipc_op23_mcu_bank_release(uint16_t arg0,uint32_t arg1)
{
    (void)arg0;
    (void)arg1;
  tbc_call((const void *)acq_mcu_sync_d41c9, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  return 0;
}

/** @brief ipc_mcu_route_ceaaa @ cb01:3a9a (phys 0xCEAAA, 0xCEAAA..0xCEABF, 22 B) */
uint16_t ipc_mcu_route_ceaaa(void)
{
    int saved_di = 0;
    uint16_t seg_es = 0;
    (void)saved_di;
    (void)seg_es;
  tbc_call((const void *)acq_mcu_sync_d41c9, *(uint16_t *)(uintptr_t)(saved_di + 2));
  return 0;
}

/** @brief ipc_op6b_mcu_release_all @ c000:eac0 (phys 0xCEAC0, 0xCEAC0..0xCEAFF, 64 B) */
uint16_t ipc_op6b_mcu_release_all(uint32_t arg0)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)seg_ds;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(idx + 2) + 0xb82) = *(uint8_t *)(uintptr_t)(idx + 4);
  tbc_call((const void *)acq_mcu_sync_d41c9, *(uint16_t *)(uintptr_t)(idx + 2));
  return 1;
}

/** @brief ipc_op25_mcu_bank_select @ c000:eb00 (phys 0xCEB00, 0xCEB00..0xCEB1C, 29 B) */
uint16_t ipc_op25_mcu_bank_select(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_sync_d41f0, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op29_mcu_bank_query @ c000:eb1d (phys 0xCEB1D, 0xCEB1D..0xCEB39, 29 B) */
uint16_t ipc_op29_mcu_bank_query(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_sync_d4217, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op27_mcu_bank_clear @ c000:eb3a (phys 0xCEB3A, 0xCEB3A..0xCEB4F, 22 B) */
uint16_t ipc_op27_mcu_bank_clear(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 1;
}

/** @brief ipc_op28_mcu_bank_arm @ c000:eb50 (phys 0xCEB50, 0xCEB50..0xCEB65, 22 B) */
uint16_t ipc_op28_mcu_bank_arm(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xf8) = 1;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 1;
}

/** @brief ipc_op33_mcu_route_chan_a @ c000:eb66 (phys 0xCEB66, 0xCEB66..0xCEB93, 46 B) */
uint16_t ipc_op33_mcu_route_chan_a(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op34_mcu_route_chan_b @ c000:eb94 (phys 0xCEB94, 0xCEB94..0xCEBC1, 46 B) */
uint16_t ipc_op34_mcu_route_chan_b(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_op35_mcu_route_chan_c @ c000:ebc2 (phys 0xCEBC2, 0xCEBC2..0xCEBF1, 48 B) */
uint16_t ipc_op35_mcu_route_chan_c(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_cebf2 @ c000:ebf2 (phys 0xCEBF2, 0xCEBF2..0xCEC21, 48 B) */
uint16_t ipc_mcu_route_cebf2(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_cec22 @ c000:ec22 (phys 0xCEC22, 0xCEC22..0xCEC51, 48 B) */
uint16_t ipc_mcu_route_cec22(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_cec52 @ c000:ec52 (phys 0xCEC52, 0xCEC52..0xCEC81, 48 B) */
uint16_t ipc_mcu_route_cec52(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_cec82 @ c000:ec82 (phys 0xCEC82, 0xCEC82..0xCECB1, 48 B) */
uint16_t ipc_mcu_route_cec82(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_cecb2 @ c000:ecb2 (phys 0xCECB2, 0xCECB2..0xCECDD, 44 B) */
uint16_t ipc_mcu_route_cecb2(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_cecde @ c000:ecde (phys 0xCECDE, 0xCECDE..0xCED09, 44 B) */
uint16_t ipc_mcu_route_cecde(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_ced0a @ c000:ed0a (phys 0xCED0A, 0xCED0A..0xCED37, 46 B) */
uint16_t ipc_mcu_route_ced0a(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_ced38 @ c000:ed38 (phys 0xCED38, 0xCED38..0xCED58, 33 B) */
uint16_t ipc_mcu_route_ced38(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_sync_d423e, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_ced59 @ c000:ed59 (phys 0xCED59, 0xCED59..0xCED75, 29 B) */
uint16_t ipc_mcu_route_ced59(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_sync_d426b, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return 0;
}

/** @brief ipc_mcu_route_ced76 @ c000:ed76 (phys 0xCED76, 0xCED76..0xCED90, 27 B) */
void ipc_mcu_route_ced76(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)ipc_mcu_route_cedac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return;
}

/** @brief ipc_mcu_route_ced91 @ c000:ed91 (phys 0xCED91, 0xCED91..0xCEDAB, 27 B) */
void ipc_mcu_route_ced91(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)ipc_mcu_route_cedac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return;
}

/** @brief ipc_mcu_route_cedac @ c000:edac (phys 0xCEDAC, 0xCEDAC..0xCEE10, 101 B) */
uint16_t ipc_mcu_route_cedac(int arg0,uint16_t arg1,int arg2)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)seg_ds;
  if (*(uint8_t *)(uintptr_t)(arg0 + -0x494e) != arg1) {
    *(uint8_t *)(uintptr_t)(arg0 + -0x494e) = (char)arg1;
    *(int *)(uintptr_t)(0xb73a) = *(int *)(uintptr_t)(0xb73a) + arg2;
    tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
    if (*(int *)(uintptr_t)(0xb73a) == 0) {
      idx = 0;
    }
    else {
      idx = 0x2000;
    }
    if (idx != *(int *)(uintptr_t)(0xf6)) {
      *(int *)(uintptr_t)(0xf6) = idx;
      tbc_call((const void *)ipc_op51_trig_apply_hw, idx);
    }
  }
  return 0;
}

/** @brief ipc_op24_tb_set_main_rate @ cee1:0001 (phys 0xCEE11, 0xCEE11..0xCF06E, 606 B) */
uint16_t ipc_op24_tb_set_main_rate(uint16_t arg0,uint32_t arg1)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    bool flag = 0;
    bool flag_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot_5 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint32_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    int slot_6 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)flag;
    (void)flag_1;
    (void)idx;
    (void)idx_1;
    (void)val_3;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)slot_11;
    (void)slot_10;
    (void)slot_6;
  tbc_call((const void *)acq_task_service_ca6e9);
  val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  val_2 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 4);
  tbc_call((const void *)ipc_tb_solver_cfea0, 1);
  val = *(uint16_t *)(uintptr_t)(0xb3fc);
  val_1 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  slot_7 = 0xc;
  slot_10 = val_2;
  tbc_call((const void *)ipc_tb_solver_cffe3, 0x400);
  slot_9 = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  slot_8 = 0;
  tbc_call((const void *)acq_acq_sweep_c6cba, &slot_9,seg_ss);
  idx = tbc_call((const void *)ipc_tb_solver_d001e, val_2);
  if (idx == 0) {
    slot_4 = *(int *)(uintptr_t)(0xbc1e);
    slot_3 = tbc_call((const void *)ipc_tb_solver_cf06f, &slot_9,seg_ss);
    slot_1 = 0xff;
    slot_2 = 0;
    flag = false;
    flag_1 = false;
    slot = 0xe;
    do {
      if ((slot_1 - slot_2 < 2) || ((flag && (flag_1)))) {
        slot_6 = slot_4;
        tbc_call((const void *)acq_mcu_sync_d41c9, val_2);
        goto lbl;
      }
      slot_5 = slot_4 + slot_1 >> 1;
      if (slot_5 == slot_4) {
        if (slot_4 == slot_1) break;
        slot_5 = slot_1;
        flag = true;
      }
      idx = slot_5;
      tbc_call((const void *)acq_mcu_sync_d41c9, val_2);
      idx_1 = tbc_call((const void *)ipc_tb_solver_cf06f, &slot_9,seg_ss);
      if (slot_3 < idx_1) {
        slot_2 = slot_4;
        slot_4 = slot_5;
        slot_3 = idx_1;
      }
      else {
        slot_5 = slot_4 + slot_2 + 1 >> 1;
        if (slot_5 == slot_4) {
          if (slot_4 == slot_2) break;
          slot_5 = slot_2;
          flag_1 = true;
        }
        tbc_call((const void *)acq_mcu_sync_d41c9, val_2);
        idx_1 = tbc_call((const void *)ipc_tb_solver_cf06f, &slot_9,seg_ss);
        if (slot_3 < idx_1) {
          slot_1 = slot_4;
          slot_4 = slot_5;
          slot_3 = idx_1;
        }
        else {
          slot_1 = idx;
          slot_2 = slot_5;
        }
      }
      slot = slot + -1;
    } while (slot != 0);
  }
  tbc_call((const void *)acq_mcu_sync_d41c9, val_2);
  slot_11 = 0;
lbl:
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  tbc_call((const void *)ipc_tb_solver_cff65, 1);
  *(uint16_t *)(uintptr_t)(0xb3fc) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val;
  *(uint16_t *)(uintptr_t)(0xf8) = val_1;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 9;
}

/** @brief ipc_tb_solver_cf06f @ c000:f06f (phys 0xCF06F, 0xCF06F..0xCF0DC, 110 B) */
void ipc_tb_solver_cf06f(uint32_t arg0,uint16_t arg1,uint32_t arg2)
{
    int idx = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)slot;
  slot = 0;
  while( true ) {
    tbc_call((const void *)acq_mcu_sync_d3f4b, arg1);
    tbc_call((const void *)acq_acq_sweep_c9e33, arg1);
    tbc_call((const void *)acq_cal_state_c774a, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
    idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
    if (idx == 0) break;
    slot = slot + 1;
    if (5 < slot) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc774);
    }
    tbc_call((const void *)acq_mcu_sync_d4045);
  }
  tbc_call((const void *)acq_acq_sweep_c6a04, (int)(uintptr_t)arg2,(int)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10));
  return;
}

/** @brief ipc_op2a_tb_solve_dot_spacing @ cee1:02cd (phys 0xCF0DD, 0xCF0DD..0xCF199, 189 B) */
uint16_t ipc_op2a_tb_solve_dot_spacing(uint16_t arg0,uint32_t arg1)
{
    uint16_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    uint8_t frame_buf [4] = {0};
    int slot_18 = 0;
    int slot_17 = 0;
    int slot_16 = 0;
    int slot_15 = 0;
    int slot_14 = 0;
    int slot_13 = 0;
    int slot_12 = 0;
    uint16_t slot_26 = 0;
    uint16_t slot_25 = 0;
    int slot_11 = 0;
    int slot_10 = 0;
    int slot_9 = 0;
    int slot_8 = 0;
    int slot_7 = 0;
    int slot_6 = 0;
    int slot_5 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_24 = 0;
    int slot = 0;
    uint16_t slot_23 = 0;
    uint32_t slot_22 = 0;
    uint16_t slot_21 = 0;
    uint16_t slot_20 = 0;
    uint16_t slot_28 = 0;
    uint16_t slot_27 = 0;
    int slot_19 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_2;
    (void)frame_buf;
    (void)slot_18;
    (void)slot_17;
    (void)slot_16;
    (void)slot_15;
    (void)slot_14;
    (void)slot_13;
    (void)slot_12;
    (void)slot_26;
    (void)slot_25;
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
    (void)slot_24;
    (void)slot;
    (void)slot_23;
    (void)slot_22;
    (void)slot_21;
    (void)slot_20;
    (void)slot_28;
    (void)slot_27;
    (void)slot_19;
  tbc_call((const void *)acq_task_service_ca6e9);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 4);
  tbc_call((const void *)ipc_tb_solver_cfea0, 0);
  slot_18 = 0;
  if (((*(uint16_t *)(uintptr_t)(val * 2 + 0x1f6) & 0x110) == 0x110) && (*(char *)(uintptr_t)(val + 0xb82) == '\0')) {
    slot_18 = 1;
    tbc_call((const void *)ipc_op6b_mcu_release_all, frame_buf,seg_ss);
  }
  tbc_call((const void *)acq_mcu_sync_d3f72, val);
  slot_25 = *(uint16_t *)(uintptr_t)(0xb3fc);
  slot_26 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  val_2 = *(uint32_t *)(uintptr_t)((val & 0xfffc) + 0xb9c6);
  slot_23 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  slot = (int)(uintptr_t)val_2;
  slot_1 = slot + 3;
  slot_20 = 0xe;
  slot_27 = val;
  slot_24 = slot_23;
  idx = tbc_call((const void *)ipc_tb_solver_d001e, val);
  if (idx == 0) {
    slot_10 = *(int *)(uintptr_t)(0xbc20);
    *(uint16_t *)(uintptr_t)(0xf8) = 0;
    tbc_call((const void *)ipc_op51_trig_apply_hw);
    tbc_call((const void *)ipc_tb_solver_cffe3, 0x400);
    slot_22 = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
    slot_21 = 0;
    tbc_call((const void *)acq_acq_sweep_c6cba, &slot_22,seg_ss);
    tbc_call((const void *)ipc_tb_solver_cf5a0, &slot_22,seg_ss);
    tbc_call((const void *)acq_shm_arbiter_cc71a, val);
    *(int *)(uintptr_t)(0xb7e) = -(slot_13 + slot_12 >> 1);
    *(int *)(uintptr_t)(0xb80) = (slot_13 - slot_12) / 0x18;
    if ((*(int *)(uintptr_t)(0xb80) < 0x100) && (1 < *(int *)(uintptr_t)(0xb80))) {
      tbc_call((const void *)acq_mcu_sync_d3f72, val);
      tbc_call((const void *)acq_mcu_sync_d3fc0, val);
      *(uint16_t *)(uintptr_t)(0xf8) = 0;
      tbc_call((const void *)ipc_op51_trig_apply_hw);
      tbc_call((const void *)ipc_tb_solver_cffe3, 0x400);
      val_2 = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
      slot_21 = 0;
      slot_22 = val_2;
      tbc_call((const void *)acq_acq_sweep_c6cba, &slot_22,seg_ss);
      tbc_call((const void *)ipc_tb_solver_cf5a0, &slot_22,seg_ss);
      tbc_call((const void *)ipc_tb_solver_cf648, slot_1,slot_24);
      slot_14 = slot_12 + slot_13 >> 1;
      tbc_call((const void *)ipc_tb_solver_cffe3, 0x400);
      TBC_LO16(slot_22) = 0x2d00;
      TBC_HI16(slot_22) = 0x131;
      slot_21 = 0;
      tbc_call((const void *)acq_acq_sweep_c6cba, &slot_22,seg_ss);
      tbc_call((const void *)ipc_tb_solver_cf5a0, &slot_22,seg_ss);
      tbc_call((const void *)ipc_tb_solver_cf648, slot_1,slot_24);
      slot_15 = slot_12 + slot_13 >> 1;
      slot_3 = slot_15 - slot_14;
      if (0x3b < slot_3) {
        tbc_call((const void *)ipc_tb_solver_cffe3, 0x400);
        TBC_LO16(slot_22) = 0x2d00;
        TBC_HI16(slot_22) = 0x131;
        slot_21 = 0;
        tbc_call((const void *)acq_acq_sweep_c6cba, &slot_22,seg_ss);
        slot_4 = 0xe;
        *(uint16_t *)(uintptr_t)(0xf8) = 1;
        tbc_call((const void *)ipc_op51_trig_apply_hw);
        slot_7 = tbc_call((const void *)ipc_tb_solver_cf5fa, &slot_22,seg_ss);
        slot_5 = 0xff;
        slot_6 = 0;
        slot_17 = 0;
        slot_16 = 0;
        do {
          if (((slot_7 == 0) || (slot_5 - slot_6 < 1)) ||
             ((slot_17 != 0 && (slot_16 != 0)))) {
lbl:
            if (0 < slot_10) {
              tbc_call((const void *)acq_mcu_sync_d4217, val);
              slot_7 = tbc_call((const void *)ipc_tb_solver_cf5fa, &slot_22,seg_ss);
              tbc_call((const void *)acq_mcu_sync_d4217, val);
              slot_9 = tbc_call((const void *)ipc_tb_solver_cf5fa, &slot_22,seg_ss);
              if (slot_9 <= slot_7 + 2) {
                slot_10 = slot_10 + -1;
              }
            }
            val_2 = tbc_call((const void *)crt_lrem_signed, 100,0);
            slot_2 = tbc_call((const void *)acq_acq_sweep_c739f, val_2);
            if (slot_2 < 0xb) {
              slot_28 = 1;
              slot_19 = slot_10;
              tbc_call((const void *)acq_mcu_sync_d4217, val);
              goto lbl_1;
            }
            break;
          }
          idx = slot_10 + slot_5 >> 1;
          if (idx == slot_10) {
            if (slot_10 == slot_5) goto lbl;
            slot_17 = 1;
            idx = slot_5;
          }
          tbc_call((const void *)acq_mcu_sync_d4217, val);
          slot_8 = tbc_call((const void *)ipc_tb_solver_cf5fa, &slot_22,seg_ss);
          if (slot_8 < slot_7) {
            slot_6 = slot_10;
            slot_10 = idx;
            slot_7 = slot_8;
          }
          else {
            idx_1 = slot_10 + slot_6 + 1 >> 1;
            slot_11 = idx;
            if (idx_1 == slot_10) {
              if (slot_10 == slot_6) goto lbl;
              slot_16 = 1;
              idx_1 = slot_6;
            }
            tbc_call((const void *)acq_mcu_sync_d4217, val);
            slot_9 = tbc_call((const void *)ipc_tb_solver_cf5fa, &slot_22,seg_ss);
            if (slot_9 < slot_7) {
              slot_5 = slot_10;
              slot_10 = idx_1;
              slot_7 = slot_9;
            }
            else {
              slot_5 = slot_11;
              slot_6 = idx_1;
            }
          }
          slot_4 = slot_4 + -1;
        } while (slot_4 != 0);
      }
    }
  }
  tbc_call((const void *)acq_mcu_sync_d4217, val);
  slot_28 = 0;
lbl_1:
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  if (slot_18 != 0) {
    slot_18 = 0;
    tbc_call((const void *)ipc_op6b_mcu_release_all, frame_buf,seg_ss);
  }
  tbc_call((const void *)ipc_tb_solver_cff65, 0);
  *(uint16_t *)(uintptr_t)(0xb3fc) = slot_25;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = slot_25;
  *(uint16_t *)(uintptr_t)(0xf8) = slot_26;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 9;
}

/** @brief ipc_tb_solver_cf19a @ cb00:419a (phys 0xCF19A, 0xCF19A..0xCF1A4, 11 B) */
uint16_t ipc_tb_solver_cf19a(void)
{
    uint16_t val = 0;
    int saved_bp = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)saved_bp;
    (void)seg_ss;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(saved_bp + -0xc) = 0;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + 6) + 2));
  if (*(int *)(uintptr_t)(saved_bp + -0x4c) != 0) {
    *(uint16_t *)(uintptr_t)(saved_bp + -0x4c) = 0;
    tbc_call((const void *)ipc_op6b_mcu_release_all, saved_bp + -0x50);
  }
  tbc_call((const void *)ipc_tb_solver_cff65, 0);
  val = *(uint16_t *)(uintptr_t)(saved_bp + -0x3c);
  *(uint16_t *)(uintptr_t)(0xb3fc) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val;
  *(uint16_t *)(uintptr_t)(0xf8) = *(uint16_t *)(uintptr_t)(saved_bp + -0x3e);
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 9;
}

/** @brief ipc_tb_solver_cf3d9 @ c7cd:7709 (phys 0xCF3D9, 0xCF3B9..0xCF59F, 487 B) */
uint16_t ipc_tb_solver_cf3d9(void)
{
    int idx = 0;
    uint16_t val = 0;
    int saved_bp = 0;
    uint16_t saved_si = 0;
    int saved_di = 0;
    int idx_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    (void)idx;
    (void)val;
    (void)saved_bp;
    (void)saved_si;
    (void)saved_di;
    (void)idx_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
  do {
    idx_1 = saved_di + *(int *)(uintptr_t)(saved_bp + -0x2e) >> 1;
    if (idx_1 == *(int *)(uintptr_t)(saved_bp + -0x38)) {
      idx_1 = *(int *)(uintptr_t)(saved_bp + -0x2e);
      if (*(int *)(uintptr_t)(saved_bp + -0x38) == idx_1) goto lbl_1;
      *(uint16_t *)(uintptr_t)(saved_bp + -0x4a) = 1;
    }
    tbc_call((const void *)acq_mcu_sync_d4217, saved_si);
    idx = tbc_call((const void *)ipc_tb_solver_cf5fa, saved_bp + -0x1e,seg_ss);
    *(int *)(uintptr_t)(saved_bp + -0x34) = idx;
    if (idx < *(int *)(uintptr_t)(saved_bp + -0x32)) {
      *(uint16_t *)(uintptr_t)(saved_bp + -0x30) = *(uint16_t *)(uintptr_t)(saved_bp + -0x38);
      *(int *)(uintptr_t)(saved_bp + -0x38) = idx_1;
      *(int *)(uintptr_t)(saved_bp + -0x32) = idx;
    }
    else {
      *(int *)(uintptr_t)(saved_bp + -0x3a) = idx_1;
      idx_1 = *(int *)(uintptr_t)(saved_bp + -0x38) + *(int *)(uintptr_t)(saved_bp + -0x30) + 1 >> 1;
      if (idx_1 == *(int *)(uintptr_t)(saved_bp + -0x38)) {
        idx_1 = *(int *)(uintptr_t)(saved_bp + -0x30);
        if (*(int *)(uintptr_t)(saved_bp + -0x38) == idx_1) {
lbl_1:
          if (0 < *(int *)(uintptr_t)(saved_bp + -0x38)) {
            tbc_call((const void *)acq_mcu_sync_d4217, saved_si);
            val = tbc_call((const void *)ipc_tb_solver_cf5fa, saved_bp + -0x1e,seg_ss);
            *(uint16_t *)(uintptr_t)(saved_bp + -0x32) = val;
            tbc_call((const void *)acq_mcu_sync_d4217, saved_si);
            idx_1 = tbc_call((const void *)ipc_tb_solver_cf5fa, saved_bp + -0x1e,seg_ss);
            *(int *)(uintptr_t)(saved_bp + -0x36) = idx_1;
            if (idx_1 <= *(int *)(uintptr_t)(saved_bp + -0x32) + 2) {
              *(int *)(uintptr_t)(saved_bp + -0x38) = *(int *)(uintptr_t)(saved_bp + -0x38) + -1;
            }
          }
          val_1 = tbc_call((const void *)crt_lrem_signed, 100,0);
          idx_1 = tbc_call((const void *)acq_acq_sweep_c739f, val_1);
          *(int *)(uintptr_t)(saved_bp + -0x28) = idx_1;
          if (idx_1 < 0xb) {
            *(uint16_t *)(uintptr_t)(saved_bp + -0xc) = 1;
            *(uint16_t *)(uintptr_t)(saved_bp + -8) = *(uint16_t *)(uintptr_t)(saved_bp + -0x38);
            tbc_call((const void *)acq_mcu_sync_d4217, saved_si);
          }
          else {
lbl:
            tbc_call((const void *)acq_mcu_sync_d4217, saved_si);
            *(uint16_t *)(uintptr_t)(saved_bp + -0xc) = 0;
          }
          tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + 6) + 2));
          if (*(int *)(uintptr_t)(saved_bp + -0x4c) != 0) {
            *(uint16_t *)(uintptr_t)(saved_bp + -0x4c) = 0;
            tbc_call((const void *)ipc_op6b_mcu_release_all, saved_bp + -0x50,seg_ss);
          }
          tbc_call((const void *)ipc_tb_solver_cff65, 0);
          val = *(uint16_t *)(uintptr_t)(saved_bp + -0x3c);
          *(uint16_t *)(uintptr_t)(0xb3fc) = val;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val;
          *(uint16_t *)(uintptr_t)(0xf8) = *(uint16_t *)(uintptr_t)(saved_bp + -0x3e);
          tbc_call((const void *)ipc_op51_trig_apply_hw);
          return 9;
        }
        *(uint16_t *)(uintptr_t)(saved_bp + -0x48) = 1;
      }
      tbc_call((const void *)acq_mcu_sync_d4217, saved_si);
      idx = tbc_call((const void *)ipc_tb_solver_cf5fa, saved_bp + -0x1e,seg_ss);
      *(int *)(uintptr_t)(saved_bp + -0x36) = idx;
      if (idx < *(int *)(uintptr_t)(saved_bp + -0x32)) {
        *(uint16_t *)(uintptr_t)(saved_bp + -0x2e) = *(uint16_t *)(uintptr_t)(saved_bp + -0x38);
        *(int *)(uintptr_t)(saved_bp + -0x38) = idx_1;
        *(int *)(uintptr_t)(saved_bp + -0x32) = idx;
      }
      else {
        *(uint16_t *)(uintptr_t)(saved_bp + -0x2e) = *(uint16_t *)(uintptr_t)(saved_bp + -0x3a);
        *(int *)(uintptr_t)(saved_bp + -0x30) = idx_1;
      }
    }
    *(int *)(uintptr_t)(saved_bp + -0x2c) = *(int *)(uintptr_t)(saved_bp + -0x2c) + -1;
    if (*(int *)(uintptr_t)(saved_bp + -0x2c) == 0) goto lbl;
    if (((*(int *)(uintptr_t)(saved_bp + -0x32) == 0) ||
        (*(int *)(uintptr_t)(saved_bp + -0x2e) - *(int *)(uintptr_t)(saved_bp + -0x30) < 1)) ||
       ((*(int *)(uintptr_t)(saved_bp + -0x4a) != 0 && (*(int *)(uintptr_t)(saved_bp + -0x48) != 0)))) goto lbl_1;
    saved_di = *(int *)(uintptr_t)(saved_bp + -0x38);
  } while( true );
}

/** @brief ipc_tb_solver_cf5a0 @ c000:f5a0 (phys 0xCF5A0, 0xCF5A0..0xCF5F9, 90 B) */
void ipc_tb_solver_cf5a0(uint32_t arg0,uint16_t arg1)
{
    int idx = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)slot;
  slot = 0;
  while( true ) {
    tbc_call((const void *)acq_mcu_sync_d3f4b, arg1);
    tbc_call((const void *)acq_acq_sweep_c9e33, arg1);
    tbc_call((const void *)acq_cal_state_c774a, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
    idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
    if (idx == 0) break;
    slot = slot + 1;
    if (5 < slot) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc774);
    }
    tbc_call((const void *)acq_mcu_sync_d4045);
  }
  return;
}

/** @brief ipc_tb_solver_cf5fa @ c000:f5fa (phys 0xCF5FA, 0xCF5FA..0xCF647, 78 B) */
int ipc_tb_solver_cf5fa(uint32_t arg0,uint16_t arg1,int arg2,uint32_t arg3)
{
    uint16_t tmp_var_1 = 0;
    uint16_t tmp_var = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)tmp_var_1;
    (void)tmp_var;
  tbc_call((const void *)ipc_tb_solver_cf5a0, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
  tbc_call((const void *)ipc_tb_solver_cf648, (int)(uintptr_t)arg3,(int)(uintptr_t)((uint32_t)(uintptr_t)arg3 >> 0x10));
  arg2 = arg2 - (tmp_var - tmp_var_1);
  if (arg2 < 0) {
    arg2 = -arg2;
  }
  return arg2;
}

/** @brief ipc_tb_solver_cf648 @ c000:f648 (phys 0xCF648, 0xCF648..0xCF742, 193 B) */
void ipc_tb_solver_cf648(uint16_t arg0,uint16_t arg1,uint16_t *arg2,uint16_t *arg3)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)idx;
    (void)seg_ds;
  for (idx = 1; idx < 0x201; idx = idx + 1) {
  }
  tbc_call((const void *)crt_lower_math32_c0f10, 3,0);
  tbc_call((const void *)crt_lower_math32_c0f10, 3,0);
  val = tbc_call((const void *)acq_shm_arbiter_cc8e1, *(uint16_t *)(uintptr_t)(0xb80));
  *arg2 = val;
  val = tbc_call((const void *)acq_shm_arbiter_cc8e1, *(uint16_t *)(uintptr_t)(0xb80));
  *arg3 = val;
  return;
}

/** @brief ipc_op26_tb_set_delayed_rate @ cee1:0933 (phys 0xCF743, 0xCF743..0xCFA07, 709 B) */
uint16_t ipc_op26_tb_set_delayed_rate(uint16_t arg0,uint32_t arg1)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint32_t val_3 = 0;
    int idx = 0;
    uint16_t val_4 = 0;
    int idx_1 = 0;
    uint16_t val_5 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_6 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    uint16_t slot_9 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)idx;
    (void)val_4;
    (void)idx_1;
    (void)val_5;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_6;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_8;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_11;
    (void)slot_10;
    (void)slot_9;
  tbc_call((const void *)acq_task_service_ca6e9);
  val_5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx_1 = (int)(uintptr_t)arg1;
  val_2 = *(uint16_t *)(uintptr_t)(idx_1 + 4);
  tbc_call((const void *)ipc_tb_solver_cfea0, 0);
  val = *(uint16_t *)(uintptr_t)(0xb3fc);
  val_1 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  if ((*(uint16_t *)(uintptr_t)(val_2 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)acq_acq_sweep_c95a7, 0xcd00,idx_1,val_5);
    tbc_call((const void *)ipc_tb_solver_cff65, 0);
  }
  else {
    slot_4 = 0xd;
    slot_11 = val_2;
    tbc_call((const void *)ipc_tb_solver_cffe3, 0x100);
    slot_7 = 0x2d00;
    slot_6 = 0x131;
    slot_5 = 0;
    tbc_call((const void *)acq_acq_sweep_c6cba, &slot_7,seg_ss);
    idx = tbc_call((const void *)ipc_tb_solver_d001e, val_2);
    if (idx == 0) {
      val_3 = *(uint32_t *)(uintptr_t)((val_2 & 0xfffc) + 0xb9c6);
      for (slot = 0; slot < 2; slot = slot + 1) {
        if (slot == 0) {
          slot_8 = *(uint16_t *)(uintptr_t)(0xbc22);
        }
        else {
          slot_8 = *(uint16_t *)(uintptr_t)(0xbc24);
          tbc_call((const void *)acq_mcu_sync_d4338, val_2);
        }
        for (slot_1 = 0; slot_1 < 2; slot_1 = slot_1 + 1) {
          tbc_call((const void *)acq_mcu_sync_d3f72, val_2);
          while( true ) {
            slot_2 = 0;
            while( true ) {
              tbc_call((const void *)acq_mcu_sync_d3f4b, val_2);
              tbc_call((const void *)acq_acq_sweep_c9e33, val_2);
              tbc_call((const void *)acq_cal_state_c774a, &slot_7,seg_ss);
              idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
              if (idx == 0) break;
              slot_2 = slot_2 + 1;
              if (5 < slot_2) {
                tbc_call((const void *)oper_isr_handler_ca8be, 0xc774);
              }
              tbc_call((const void *)acq_mcu_sync_d4045);
            }
            idx = tbc_call((const void *)acq_acq_sweep_c6ad0, (int)(uintptr_t)val_3 + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10));
            if (idx != 0) goto lbl;
            tbc_call((const void *)acq_shm_arbiter_cc8e1, *(uint16_t *)(uintptr_t)(slot_1 * 2 + 0xce));
            val_6 = tbc_call((const void *)crt_lrem_signed, 0xf001,0xffff);
            val_4 = tbc_call((const void *)acq_acq_sweep_c73b9, val_6);
            idx = tbc_call((const void *)ipc_tb_solver_d0045, val_4);
            if (idx == 0) break;
            if (idx == 1) goto lbl;
            tbc_call((const void *)acq_mcu_sync_d41f0, val_2);
          }
          if (slot == 0) {
            slot_10 = slot_8;
          }
          else {
            slot_9 = slot_8;
          }
        }
      }
      slot_3 = 1;
    }
    else {
lbl:
      tbc_call((const void *)acq_mcu_sync_d4338, val_2);
      tbc_call((const void *)acq_mcu_sync_d41f0, val_2);
      tbc_call((const void *)acq_mcu_sync_d4338, val_2);
      tbc_call((const void *)acq_mcu_sync_d41f0, val_2);
      slot_3 = 0;
    }
    tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(idx_1 + 2));
    tbc_call((const void *)ipc_tb_solver_cff65, 1);
  }
  *(uint16_t *)(uintptr_t)(0xb3fc) = val;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val;
  *(uint16_t *)(uintptr_t)(0xf8) = val_1;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 9;
}

/** @brief ipc_op3d_tb_set_holdoff_time @ cee1:0bf8 (phys 0xCFA08, 0xCFA08..0xCFD3B, 820 B) */
uint16_t ipc_op3d_tb_set_holdoff_time(uint16_t arg0,uint32_t arg1)
{
    uint16_t val = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    int idx_3 = 0;
    uint16_t val_7 = 0;
    int idx_4 = 0;
    int idx_5 = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_10 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)val_6;
    (void)idx_3;
    (void)val_7;
    (void)idx_4;
    (void)idx_5;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_2;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_10;
    (void)slot_4;
    (void)slot_3;
  tbc_call((const void *)acq_task_service_ca6e9);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  val_5 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 4);
  tbc_call((const void *)ipc_tb_solver_cfea0, 0);
  val = *(uint16_t *)(uintptr_t)(0xf4);
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  val_3 = *(uint16_t *)(uintptr_t)(0xc8);
  *(uint16_t *)(uintptr_t)(0xc8) = 8;
  val_4 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  val_2 = *(uint32_t *)(uintptr_t)((val_5 & 0xfffc) + 0xb9c6);
  val_6 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + (val_5 & 3) * 10 + 0x2a10);
  tbc_call((const void *)ipc_mcu_route_cedac, val_5);
  tbc_call((const void *)acq_mcu_sync_d426b, val_5);
  slot_6 = 0x11;
  slot_10 = val_5;
  idx_3 = tbc_call((const void *)ipc_tb_solver_d001e, val_5);
  if (idx_3 == 0) {
    slot_9 = 0xe1c0;
    slot_8 = 0xe4;
    slot_7 = 0;
    tbc_call((const void *)ipc_tb_solver_cffe3, 0x100);
    tbc_call((const void *)acq_acq_sweep_c6cba, &slot_9,seg_ss);
    for (slot_2 = 0; slot_2 < 2; slot_2 = slot_2 + 1) {
      idx_3 = *(int *)(uintptr_t)(slot_2 * 2 + 0xd2);
      tbc_call((const void *)acq_mcu_sync_d426b, val_5);
      if (idx_3 == 1) {
        slot = *(int *)(uintptr_t)(0xbc26);
      }
      else {
        slot = *(int *)(uintptr_t)(0xbc28);
      }
      while( true ) {
        tbc_call((const void *)acq_mcu_sync_d423e, val_5);
        slot_1 = tbc_call((const void *)ipc_tb_solver_cfd3c, &slot_9,seg_ss);
        if (slot_1 < 0) goto lbl;
        slot_1 = 1000 - slot_1;
        val_2 = tbc_call((const void *)crt_lrem_signed, 0xff,0);
        val_7 = tbc_call((const void *)acq_acq_sweep_c73b9, val_2);
        idx = tbc_call((const void *)ipc_tb_solver_d0045, val_7);
        if (idx == 0) break;
        if (idx == 1) goto lbl;
      }
      if (slot_1 < 1) {
        idx = -1;
      }
      else {
        idx = 1;
      }
      if (idx_3 == -1) {
        idx = -idx;
      }
      do {
        idx_1 = idx + slot;
        if ((*(int *)(uintptr_t)(slot_2 * 2 + 0xda) < idx_1) || (idx_1 < *(int *)(uintptr_t)(slot_2 * 2 + 0xd6)))
        break;
        tbc_call((const void *)acq_mcu_sync_d423e, val_5);
        idx_4 = tbc_call((const void *)ipc_tb_solver_cfd3c, &slot_9,seg_ss);
        if (idx_4 < 0) goto lbl;
        idx_4 = 1000 - idx_4;
        idx_5 = idx_4;
        if (idx_4 < 0) {
          idx_5 = -idx_4;
        }
        idx_2 = slot_1;
        if (slot_1 < 0) {
          idx_2 = -slot_1;
        }
        if (idx_2 < idx_5) {
          tbc_call((const void *)acq_mcu_sync_d423e, val_5);
          break;
        }
        idx_5 = slot_1 * idx_4;
        slot_1 = idx_4;
        slot = idx_1;
      } while (0 < idx_5);
      if (idx_3 == 1) {
        slot_4 = slot;
      }
      else {
        slot_3 = slot;
      }
    }
    slot_5 = 1;
  }
  else {
lbl:
    tbc_call((const void *)acq_mcu_sync_d423e, val_5);
    tbc_call((const void *)acq_mcu_sync_d423e, val_5);
    slot_5 = 0;
  }
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  tbc_call((const void *)ipc_mcu_route_cedac, val_5);
  *(uint16_t *)(uintptr_t)(0xc8) = val_3;
  *(uint16_t *)(uintptr_t)(0xf4) = val;
  tbc_call((const void *)ipc_tb_solver_cff65, 0);
  if ((val_6 & 0x200) == 0x200) {
    tbc_call((const void *)acq_mcu_sync_d426b, val_5);
  }
  else {
    tbc_call((const void *)acq_mcu_sync_d426b, val_5);
  }
  *(uint16_t *)(uintptr_t)(0xf8) = val_4;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 9;
}

/** @brief ipc_tb_solver_cfd3c @ c000:fd3c (phys 0xCFD3C, 0xCFD3C..0xCFDD8, 157 B) */
int ipc_tb_solver_cfd3c(uint32_t arg0)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t tmp_var = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)tmp_var;
  tbc_call((const void *)ipc_tb_solver_d0258, 0);
  if (tmp_var < 0x1f41) {
    tbc_call((const void *)ipc_tb_solver_cffe3, 0x100);
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    idx = tbc_call((const void *)ipc_tb_solver_cfdd9, (int)(uintptr_t)arg0,val);
    if (idx < 0x1f41) {
      idx = tbc_call((const void *)ipc_tb_solver_cfdd9, (int)(uintptr_t)arg0,val);
      if (idx < 0x1f41) {
        idx = idx - tmp_var;
        if (idx < 0) {
          idx = -idx;
        }
      }
      else {
        idx = -1;
      }
    }
    else {
      idx = -1;
    }
  }
  else {
    idx = -1;
  }
  return idx;
}

/** @brief ipc_tb_solver_cfdd9 @ c000:fdd9 (phys 0xCFDD9, 0xCFDD9..0xCFE9F, 199 B) */
uint16_t ipc_tb_solver_cfdd9(uint32_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
    (void)slot;
  tbc_call((const void *)acq_mcu_sync_d3f72, arg1);
  tbc_call((const void *)acq_mcu_sync_d3fc0, arg1);
  slot = 0;
  while( true ) {
    tbc_call((const void *)acq_mcu_sync_d3f4b, arg1);
    tbc_call((const void *)acq_acq_sweep_c9e33, arg1);
    tbc_call((const void *)acq_cal_state_c774a, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
    val = *(uint32_t *)(uintptr_t)((arg1 & 0xfffc) + 0xb9c6);
    idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
    if (idx == 0) break;
    slot = slot + 1;
    if (5 < slot) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc774);
    }
    tbc_call((const void *)acq_mcu_sync_d4045);
  }
  idx = tbc_call((const void *)acq_acq_sweep_c6ad0, (int)(uintptr_t)val + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10));
  if (idx == 0) {
    val_1 = tbc_call((const void *)acq_shm_arbiter_cc8e1, arg3);
  }
  else {
    val_1 = 0x1f41;
  }
  return val_1;
}

/** @brief ipc_tb_solver_cfea0 @ c000:fea0 (phys 0xCFEA0, 0xCFEA0..0xCFF64, 197 B) */
void ipc_tb_solver_cfea0(uint16_t arg0,uint16_t arg1,uint8_t *arg2)
{
    uint32_t val = 0;
    uint8_t * byte_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var [2] = {0};
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot_4 = 0;
    int slot = 0;
    uint16_t slot_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)byte_ptr;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot_2;
    (void)slot_1;
    (void)slot_4;
    (void)slot;
    (void)slot_3;
  val = *(uint32_t *)(uintptr_t)((arg1 & 0xfffc) + 0xb9c6);
  slot_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  slot = (int)(uintptr_t)val;
  *arg2 = *(char *)(uintptr_t)(arg1 + 0xbb90) != '\0';
  tbc_call((const void *)acq_acq_sweep_c9e33, arg1);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  byte_ptr = (uint8_t *)(uintptr_t)(arg2);
  byte_ptr[1] = *(uint8_t *)(uintptr_t)(slot + (arg1 & 3) * 10 + 0x2a09);
  *(uint16_t *)(uintptr_t)(byte_ptr + 2) = *(uint16_t *)(uintptr_t)(arg1 * 2 + 0x306);
  *(uint16_t *)(uintptr_t)(byte_ptr + 4) = *(uint16_t *)(uintptr_t)(0xb476);
  if (*arg2 != arg0) {
    tbc_call((const void *)acq_mcu_sync_d4338, arg1);
  }
  tbc_call((const void *)acq_mcu_sync_d3f72, arg1);
  tbc_call((const void *)acq_mcu_sync_d3fc0, arg1);
  if (*(int *)(uintptr_t)(0xb476) != 0) {
    slot_2 = 0;
    slot_1 = *(uint16_t *)(uintptr_t)(0xb746);
    slot_4 = *(uint16_t *)(uintptr_t)(0xb748);
    tbc_call((const void *)ipc_op49_trig_set_source, tmp_var,seg_ss);
  }
  return;
}

/** @brief ipc_tb_solver_cff65 @ c000:ff65 (phys 0xCFF65, 0xCFF65..0xCFFE2, 126 B) */
void ipc_tb_solver_cff65(uint16_t arg0,uint16_t arg1,uint8_t *arg2)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var [2] = {0};
    uint16_t slot = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot;
    (void)slot_2;
    (void)slot_1;
  tbc_call((const void *)acq_mcu_sync_d4028, arg1);
  if (*arg2 != arg0) {
    tbc_call((const void *)acq_mcu_sync_d4338, arg1);
  }
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  tbc_call((const void *)acq_mcu_sync_d3f72, arg1);
  tbc_call((const void *)acq_mcu_sync_d3fc0, arg1);
  if (*(int *)(uintptr_t)((uint8_t *)(uintptr_t)(arg2) + 4) != 0) {
    slot = *(uint16_t *)(uintptr_t)((uint8_t *)(uintptr_t)(arg2) + 4);
    slot_2 = *(uint16_t *)(uintptr_t)(0xb746);
    slot_1 = *(uint16_t *)(uintptr_t)(0xb748);
    tbc_call((const void *)ipc_op49_trig_set_source, tmp_var,seg_ss);
  }
  return;
}

/** @brief ipc_tb_solver_cffe3 @ c000:ffe3 (phys 0xCFFE3, 0xCFFE3..0xD001D, 59 B) */
void ipc_tb_solver_cffe3(uint16_t arg0,uint16_t arg1,uint16_t arg2)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xb40a) = arg0;
  *(uint16_t *)(uintptr_t)(0xb41e) = arg1;
  *(uint16_t *)(uintptr_t)(0xb420) = arg2;
  *(uint16_t *)(uintptr_t)(0xb422) = 0;
  tbc_call((const void *)acq_acq_sweep_c743b, 0xb436,seg_ds);
  return;
}

/** @brief ipc_tb_solver_d001e @ d000:001e (phys 0xD001E, 0xD001E..0xD0044, 39 B) */
void ipc_tb_solver_d001e(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)ipc_shm_rec_d07b4, arg0);
  return;
}

/** @brief ipc_tb_solver_d0045 @ d000:0045 (phys 0xD0045, 0xD0045..0xD00D8, 148 B) */
uint16_t ipc_tb_solver_d0045(int arg0,int arg1,int arg2,int arg3,int arg4,int *arg5,int *arg6)
{
    uint16_t val = 0;
    int idx = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)val;
    (void)idx;
  if ((arg2 < arg0) || (SBORROW2(arg0,-arg2) != arg0 + arg2 < 0)) {
    if (((arg1 == 1) && (arg0 == -1)) || ((arg1 == -1 && (arg0 == 1)))) {
      val = 0;
    }
    else {
      idx = *arg5;
      if (((idx == arg3) && (0 < arg0)) || ((idx == arg4 && (arg0 < 0)))) {
        val = 1;
      }
      else {
        *arg6 = *arg6 + -1;
        if (*arg6 == 0) {
          val = 1;
        }
        else {
          idx = idx + arg0;
          if ((arg4 <= idx) && (arg4 = idx, arg3 < idx)) {
            arg4 = arg3;
          }
          *arg5 = arg4;
          val = 2;
        }
      }
    }
  }
  else {
    val = 0;
  }
  return val;
}

/** @brief ipc_op5c_tb_set_fine_delay @ d000:00d9 (phys 0xD00D9, 0xD00D9..0xD00E9, 17 B) */
uint16_t ipc_op5c_tb_set_fine_delay(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xa44) = 0;
  return 1;
}

/** @brief ipc_op5d_tb_set_coarse_delay @ d000:00ea (phys 0xD00EA, 0xD00EA..0xD017F, 150 B) */
uint16_t ipc_op5d_tb_set_coarse_delay(uint32_t arg0)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t ret_dx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)ret_dx;
    (void)idx_1;
    (void)val_1;
    (void)seg_ds;
  tbc_call((const void *)acq_task_service_ca6e9);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  idx = *(int *)(uintptr_t)(idx_1 + 4);
  tbc_call((const void *)ipc_acq_ctrl_ccf65, idx);
  tbc_call((const void *)ipc_tb_solver_d0258, 0);
  *(uint16_t *)(uintptr_t)(idx * 2 + 0xa68) = *(uint16_t *)(uintptr_t)(0xb78);
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(idx_1 + 2));
  tbc_call((const void *)ipc_acq_ctrl_ccf35, idx);
  tbc_call((const void *)acq_mcu_sync_d4028, idx);
  if (*(int *)(uintptr_t)(idx_1 + 6) != 0) {
    *(uint16_t *)(uintptr_t)(0xa44) = 1;
    val_1 = ret_dx;
    tbc_call((const void *)ipc_tb_solver_d04de);
    val = tbc_call((const void *)acq_task_service_cabb0);
    *(uint16_t *)(uintptr_t)(0xa4c) = val;
    *(uint16_t *)(uintptr_t)(0xa4e) = val_1;
  }
  return 9;
}

/** @brief ipc_tb_solver_d0180 @ d000:0180 (phys 0xD0180, 0xD0180..0xD0257, 216 B) */
int ipc_tb_solver_d0180(void)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t ret_dx = 0;
    uint16_t seg_ds = 0;
    uint8_t val_2 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint16_t val_3 = 0;
    int tmp_var = 0;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)ret_dx;
    (void)seg_ds;
    (void)val_2;
    (void)ch;
    (void)ch_1;
    (void)val_3;
    (void)tmp_var;
  val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa58) + 0xa5a);
  *(uint16_t *)(uintptr_t)(0xb78) = *(uint16_t *)(uintptr_t)(val_1 * 2 + 0xa68);
  idx = tbc_call((const void *)ipc_tb_solver_d0258, 1);
  if (idx != 0) {
    tbc_call((const void *)acq_mcu_sync_d4028, val_1);
    return idx;
  }
  tbc_call((const void *)acq_mcu_sync_d4028, val_1);
  *(uint16_t *)(uintptr_t)(val_1 * 2 + 0xa68) = *(uint16_t *)(uintptr_t)(0xb78);
  *(int *)(uintptr_t)(0xa58) = *(int *)(uintptr_t)(0xa58) + 1;
  if (*(int *)(uintptr_t)(0xa56) < *(int *)(uintptr_t)(0xa58)) {
    *(uint16_t *)(uintptr_t)(0xa58) = 0;
  }
  if (8000 < tmp_var) {
    ch_1 = '\0';
    ch = *(int *)(uintptr_t)(0xa54) < 0;
    val_2 = *(int *)(uintptr_t)(0xa54) == 0;
    if ((bool)val_2) {
      *(uint16_t *)(uintptr_t)(0xa54) = 1;
      val_3 = ret_dx;
      val = tbc_call((const void *)acq_task_service_cabb0);
      *(uint16_t *)(uintptr_t)(0xa50) = val;
      *(uint16_t *)(uintptr_t)(0xa52) = val_3;
      return 0;
    }
    val = 0x3d;
    val_3 = 0x900;
    tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xa50),*(uint16_t *)(uintptr_t)(0xa52));
    tbc_call((const void *)crt_noop_stub, val_3,val);
    if (!(bool)val_2 && ch_1 == ch) {
      return 0;
    }
  }
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  *(uint16_t *)(uintptr_t)(0xa54) = 0;
  return 0;
}

/** @brief ipc_tb_solver_d0258 @ d000:0258 (phys 0xD0258, 0xD0258..0xD03A3, 332 B) */
uint16_t ipc_tb_solver_d0258(int arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,int *arg4)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xa48) = 0;
  *(uint16_t *)(uintptr_t)(0xa4a) = 0;
  tbc_call((const void *)acq_acq_sweep_c9e33, arg2);
  if ((arg0 == 0) || ((val = tbc_call((const void *)ipc_tb_solver_d03a4, arg0), val == 0 && (8000 < *arg4)))) {
    *(uint16_t *)(uintptr_t)(0xb78) = 0;
    val = tbc_call((const void *)ipc_tb_solver_d03a4, arg0);
    if ((val == 0) && (*arg4 < 0x1f41)) {
      *(int *)(uintptr_t)(0xb78) = -*arg4;
      val = tbc_call((const void *)ipc_tb_solver_d03a4, arg0);
    }
  }
  if (*(int *)(uintptr_t)(0xa48) == 0) {
    tbc_call((const void *)acq_mcu_sync_d3f72, arg2);
  }
  if (*(int *)(uintptr_t)(0xa4a) == 0) {
    tbc_call((const void *)acq_mcu_sync_d3fc0, arg2);
  }
  if ((*(int *)(uintptr_t)(0xa48) != 0) || (*(int *)(uintptr_t)(0xa4a) != 0)) {
    val = val | 1;
  }
  return val;
}

/** @brief ipc_tb_solver_d03a4 @ d000:03a4 (phys 0xD03A4, 0xD03A4..0xD04DD, 313 B) */
int ipc_tb_solver_d03a4(int arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t *arg4, int arg5,uint16_t arg6,uint16_t arg7)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)arg7;
    (void)val;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)tmp_var;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  tbc_call((const void *)acq_mcu_sync_d3f72, arg2);
  tbc_call((const void *)acq_mcu_sync_d3fc0, arg2);
  idx = 1 << ((uint8_t)arg5 & 0x1f);
  slot = idx;
  tbc_call((const void *)crt_lower_math32_c0dea, *(int *)(uintptr_t)(0xc8) - arg5,*(int *)(uintptr_t)(0xc8) - arg5 >> 0xf);
  tbc_call((const void *)ipc_tb_solver_cffe3, idx);
  val_1 = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  *(uint16_t *)(uintptr_t)(0xb7a) = (int)(uintptr_t)val_1;
  *(uint16_t *)(uintptr_t)(0xb7c) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  tmp_var = *(uint16_t *)(uintptr_t)(0xb7a);
  slot_2 = *(uint16_t *)(uintptr_t)(0xb7c);
  slot_1 = 0;
  tbc_call((const void *)acq_acq_sweep_c6cba, &tmp_var,seg_ss);
  tbc_call((const void *)acq_mcu_sync_d3f4b, arg2);
  tbc_call((const void *)acq_acq_sweep_c9e33, arg2);
  tbc_call((const void *)acq_cal_state_c774a, &tmp_var,seg_ss);
  val_1 = *(uint32_t *)(uintptr_t)((arg2 & 0xfffc) + 0xb9c6);
  do {
    idx = tbc_call((const void *)acq_acq_sweep_c7935, arg0);
    if (idx != -1) break;
  } while (arg0 != 0);
  if (idx == 0) {
    idx = tbc_call((const void *)acq_acq_sweep_c6ad0, (int)(uintptr_t)val_1 + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10));
    if (idx == 0) {
      val = tbc_call((const void *)acq_shm_arbiter_cc8e1, arg7);
      *arg4 = val;
    }
    else {
      *arg4 = 0x1f41;
    }
    idx = 0;
  }
  return idx;
}

/** @brief ipc_tb_solver_d04de @ d000:04de (phys 0xD04DE, 0xD04DE..0xD04E2, 5 B) */
void ipc_tb_solver_d04de(void)
{
    uint16_t val = 0;
    int reg_bx = 0;
    int idx = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot_1 = 0;
    int slot = 0;
    char tmp_var [142] = {0};
    (void)val;
    (void)reg_bx;
    (void)idx;
    (void)seg_es;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
    (void)tmp_var;
  tbc_call((const void *)acq_acq_sweep_c688a, tmp_var,seg_ss);
  tbc_call((const void *)acq_mcu_bank_c62ac, 0);
  slot_1 = reg_bx;
  for (val = 0; val <= *(uint16_t *)(uintptr_t)(0xb6a6); val = val + 1) {
    tmp_var[*(uint8_t *)(uintptr_t)(slot_1 + 2)] = '\x01';
    if ((val & 0xf) == 0xf) {
      if (val < *(uint16_t *)(uintptr_t)(0xb6a4)) {
        slot_1 = val + 1;
        tbc_call((const void *)acq_mcu_bank_c62ac, slot_1);
      }
    }
    else {
      slot_1 = slot_1 + 100;
    }
  }
  slot = *(int *)(uintptr_t)(0xb6aa);
  *(uint16_t *)(uintptr_t)(0xa56) = 0xffff;
  for (idx = 0; idx < 0x88; idx = idx + 1) {
    if (tmp_var[idx] != '\0') {
      *(int *)(uintptr_t)(0xa56) = *(int *)(uintptr_t)(0xa56) + 1;
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa56) + 0xa5a) = (char)idx;
      slot = slot + -1;
      if (slot == 0) break;
    }
  }
  *(uint16_t *)(uintptr_t)(0xa58) = 0;
  return;
}

/** @brief ipc_tb_solver_d04e3 @ c406:c483 (phys 0xD04E3, 0xD04E3..0xD0590, 173 B) */
void ipc_tb_solver_d04e3(void)
{
    uint16_t val = 0;
    uint16_t reg_bx = 0;
    int saved_bp = 0;
    int idx = 0;
    uint16_t seg_es = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)reg_bx;
    (void)saved_bp;
    (void)idx;
    (void)seg_es;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
  tbc_call((const void *)acq_acq_sweep_c688a, saved_bp + -0x8e,seg_ss);
  tbc_call((const void *)acq_mcu_bank_c62ac, 0);
  *(uint16_t *)(uintptr_t)(saved_bp + -0x94) = reg_bx;
  *(uint16_t *)(uintptr_t)(saved_bp + -0x92) = seg_es;
  for (val = 0; val <= *(uint16_t *)(uintptr_t)(0xb6a6); val = val + 1) {
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x94) >> 0x10);
    *(uint8_t *)(uintptr_t)(saved_bp + (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + -0x94) + 2) + -0x8e)
         = 1;
    if ((val & 0xf) == 0xf) {
      if (val < *(uint16_t *)(uintptr_t)(0xb6a4)) {
        idx = val + 1;
        tbc_call((const void *)acq_mcu_bank_c62ac, idx);
        *(int *)(uintptr_t)(saved_bp + -0x94) = idx;
        *(uint16_t *)(uintptr_t)(saved_bp + -0x92) = val_1;
      }
    }
    else {
      *(int *)(uintptr_t)(saved_bp + -0x94) = *(int *)(uintptr_t)(saved_bp + -0x94) + 100;
    }
  }
  *(uint16_t *)(uintptr_t)(saved_bp + -0x90) = *(uint16_t *)(uintptr_t)(0xb6aa);
  *(uint16_t *)(uintptr_t)(0xa56) = 0xffff;
  for (idx = 0; idx < 0x88; idx = idx + 1) {
    if (*(char *)(uintptr_t)(saved_bp + idx + -0x8e) != '\0') {
      *(int *)(uintptr_t)(0xa56) = *(int *)(uintptr_t)(0xa56) + 1;
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa56) + 0xa5a) = (char)idx;
      *(int *)(uintptr_t)(saved_bp + -0x90) = *(int *)(uintptr_t)(saved_bp + -0x90) + -1;
      if (*(int *)(uintptr_t)(saved_bp + -0x90) == 0) break;
    }
  }
  *(uint16_t *)(uintptr_t)(0xa58) = 0;
  return;
}

/** @brief ipc_op2b_shm_alloc_record @ d000:0591 (phys 0xD0591, 0xD0591..0xD06A0, 272 B) */
bool ipc_op2b_shm_alloc_record(uint32_t arg0)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    (void)arg0;
    (void)val;
    (void)seg_ds;
    (void)flag;
  val = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  flag = (*(uint16_t *)(uintptr_t)(val * 2 + 0x1f6) & 0x120) != 0x120;
  if (flag) {
    tbc_call((const void *)acq_mcu_bank_c9eb8, val);
    tbc_call((const void *)acq_acq_sweep_c9e33, val);
  }
  else {
    tbc_call((const void *)acq_mcu_sync_d4338, val);
    tbc_call((const void *)acq_mcu_sync_d41f0, val);
    tbc_call((const void *)acq_mcu_sync_d4338, val);
    tbc_call((const void *)acq_mcu_sync_d41f0, val);
    tbc_call((const void *)acq_mcu_sync_d4338, val);
    tbc_call((const void *)acq_mcu_bank_c9eb8, val);
    tbc_call((const void *)acq_acq_sweep_c9e33, val);
    tbc_call((const void *)acq_mcu_sync_d3fc0, val & 0xfffe);
    tbc_call((const void *)acq_mcu_sync_d3fc0, val | 1);
  }
  return !flag;
}

/** @brief ipc_op2e_shm_swap_record @ d000:06a1 (phys 0xD06A1, 0xD06A1..0xD0701, 97 B) */
uint16_t ipc_op2e_shm_swap_record(uint32_t arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)word_ptr;
    (void)idx;
    (void)val_2;
    (void)slot;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  val_1 = *(uint16_t *)(uintptr_t)(idx + 2);
  word_ptr = (uint16_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(idx + 4);
  val = *(uint16_t *)(uintptr_t)(idx + 6);
  tbc_call((const void *)acq_mcu_bank_c9eb8, val_1);
  tbc_call((const void *)acq_acq_sweep_c9e33, val_1);
  tbc_call((const void *)ipc_head_cal_cde81, val_1);
  slot = (uint16_t *)CONCAT22(val_2,word_ptr);
  val_1 = tbc_call((const void *)ipc_head_cal_cde6a, val);
  *slot = val_1;
  return 0;
}

/** @brief ipc_shm_rec_d0702 @ d000:0702 (phys 0xD0702, 0xD0702..0xD0725, 36 B) */
void ipc_shm_rec_d0702(int arg0,uint16_t arg1)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(arg0 * 2 + 0x416) = arg1;
  tbc_call((const void *)acq_mcu_sync_d3f99, arg0);
  return;
}

/** @brief ipc_shm_rec_d0726 @ d000:0726 (phys 0xD0726, 0xD0726..0xD07B3, 142 B) */
void ipc_shm_rec_d0726(int arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var [18] = {0};
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
  tbc_call((const void *)ipc_shm_rec_d07b4, arg0);
  tbc_call((const void *)acq_acq_sweep_c68a3, tmp_var,seg_ss);
  tbc_call((const void *)exec_ipc_send_msg_impl, arg3);
  if ((*(uint16_t *)(uintptr_t)(arg0 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)ipc_shm_rec_d0702, arg0);
    tbc_call((const void *)acq_mcu_sync_d3fc0, arg0);
  }
  return;
}

/** @brief ipc_shm_rec_d07b4 @ d000:07b4 (phys 0xD07B4, 0xD07B4..0xD0819, 102 B) */
uint16_t ipc_shm_rec_d07b4(uint16_t arg0)
{
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)seg_ds;
    (void)slot;
  *(uint16_t *)(uintptr_t)(0xbc18) = 0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  tbc_call((const void *)acq_acq_sweep_c9e33, arg0);
  slot = 0;
  do {
    if (*(int *)(uintptr_t)(0xbc18) != 0) {
      return 0;
    }
    slot = slot + 1;
  } while (slot < 1000);
  if (*(char *)(uintptr_t)((arg0 >> 2) + 0xbb6e) != -1) {
    tbc_call((const void *)acq_mcu_sync_d3aa0, arg0 >> 2);
  }
  *(uint16_t *)(uintptr_t)(0xbc18) = 0;
  return 1;
}

/** @brief ipc_op2c_shm_free_record @ d000:081a (phys 0xD081A, 0xD081A..0xD084B, 50 B) */
uint16_t ipc_op2c_shm_free_record(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)ipc_shm_rec_d0726, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4));
  return 0;
}

/** @brief ipc_op2d_shm_lock_record @ d000:084c (phys 0xD084C, 0xD084C..0xD087D, 50 B) */
uint16_t ipc_op2d_shm_lock_record(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)ipc_shm_rec_d0726, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4));
  return 0;
}

/** @brief ipc_op17_mcu_chan_activate @ d0e5:000d (phys 0xD0E5D, 0xD0E5D..0xD0EEA, 142 B) */
uint16_t ipc_op17_mcu_chan_activate(uint16_t arg0,uint32_t arg1)
{
    char * reg_bx = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_bx;
    (void)idx;
    (void)val;
    (void)val_1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx = (int)(uintptr_t)arg1;
  val_1 = 0xc62a;
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx + 2));
  if (*reg_bx != '\0') {
    val_1 = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  if (reg_bx[0x14] == '\0') {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x1c) = *(uint16_t *)(uintptr_t)(idx + 4);
    val_1 = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(reg_bx + 0x1c));
    *(uint16_t *)(uintptr_t)(reg_bx + 0x1a) = val_1;
  }
  else if (reg_bx[0x14] == '\x01') {
    *(uint16_t *)(uintptr_t)(reg_bx + 0x1a) = *(uint16_t *)(uintptr_t)(idx + 4);
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be, val_1);
  }
  return 0;
}

/** @brief ipc_op18_mcu_chan_deactivate @ d000:0eeb (phys 0xD0EEB, 0xD0EEB..0xD0F4C, 98 B) */
uint16_t ipc_op18_mcu_chan_deactivate(uint32_t arg0)
{
    char ch = 0;
    char * reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)ch;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  if (*reg_bx != '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  if (reg_bx[0x1e] < '\0') {
    ch = -reg_bx[0x1e];
  }
  else {
    ch = reg_bx[0x1e];
  }
  if (*(int *)(uintptr_t)((int)(uintptr_t)arg0 + 4) == -1) {
    ch = -ch;
  }
  reg_bx[0x1e] = ch;
  return 0;
}

/** @brief ipc_op19_mcu_chan_reset @ d000:0f4d (phys 0xD0F4D, 0xD0F4D..0xD0F95, 73 B) */
uint16_t ipc_op19_mcu_chan_reset(uint32_t arg0)
{
    char ch = 0;
    char * reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)ch;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  if (*reg_bx != '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  ch = (char)*(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4);
  if (reg_bx[0x1e] < '\0') {
    ch = -ch;
  }
  reg_bx[0x1e] = ch;
  return 0;
}

/** @brief ipc_op1a_mcu_chan_commit @ d000:0f96 (phys 0xD0F96, 0xD0F96..0xD0FCC, 55 B) */
uint16_t ipc_op1a_mcu_chan_commit(uint32_t arg0)
{
    char * reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  if (*reg_bx != '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
  }
  reg_bx[0x1f] = (char)*(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 4);
  return 0;
}

/** @brief ipc_op55_state_start_acq @ d000:0fcd (phys 0xD0FCD, 0xD0FCD..0xD0FFF, 51 B) */
uint16_t ipc_op55_state_start_acq(uint32_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  *(uint16_t *)(uintptr_t)(0x892) = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2);
  *(uint16_t *)(uintptr_t)(0xec) = 0;
  *(uint16_t *)(uintptr_t)(0xee) = 1;
  *(uint8_t *)(uintptr_t)(0xa7b7) = 1;
  return 0x10;
}

/** @brief ipc_run_state_d1000 @ d000:1000 (phys 0xD1000, 0xD1000..0xD1020, 33 B) */
void ipc_run_state_d1000(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0x892));
  return;
}

/** @brief ipc_op53_state_pause_acq @ d000:1021 (phys 0xD1021, 0xD1021..0xD1043, 35 B) */
uint16_t ipc_op53_state_pause_acq(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0xec) == 0) {
    *(uint16_t *)(uintptr_t)(0xec) = 1;
    *(uint8_t *)(uintptr_t)(0xa7b7) = 0;
  }
  *(uint16_t *)(uintptr_t)(0xee) = 0;
  return 0x10;
}

/** @brief ipc_op54_state_resume_acq @ d000:1044 (phys 0xD1044, 0xD1044..0xD106D, 42 B) */
uint16_t ipc_op54_state_resume_acq(void)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)seg_ds;
  if ((*(int *)(uintptr_t)(0xee) == 1) && (*(int *)(uintptr_t)(0xec) == 1)) {
    val = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xee) = 1;
    *(uint16_t *)(uintptr_t)(0xec) = 1;
    val = 0x10;
  }
  return val;
}

/** @brief ipc_op56_state_stop_acq @ d000:106e (phys 0xD106E, 0xD106E..0xD108B, 30 B) */
void ipc_op56_state_stop_acq(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)oper_isr_handler_ca8b5);
  tbc_call((const void *)boot_asm_entry_fffa0, 0xca77,1,*(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return;
}

/** @brief ipc_op57_state_reset_acq @ d000:108c (phys 0xD108C, 0xD108C..0xD10A9, 30 B) */
void ipc_op57_state_reset_acq(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)oper_isr_handler_ca8b5);
  tbc_call((const void *)boot_asm_entry_fffa0, 0xca77,2,*(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 2));
  return;
}

/** @brief ipc_op59_state_single_shot @ d000:10aa (phys 0xD10AA, 0xD10AA..0xD10BA, 17 B) */
uint16_t ipc_op59_state_single_shot(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xa7c2) = 0;
  return 1;
}

/** @brief ipc_op5a_state_continuous @ d000:10bb (phys 0xD10BB, 0xD10BB..0xD10CA, 16 B) */
uint16_t ipc_op5a_state_continuous(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  return 0;
}

/** @brief ipc_op5b_state_query_run @ d000:10cb (phys 0xD10CB, 0xD10CB..0xD10DA, 16 B) */
uint16_t ipc_op5b_state_query_run(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xf4) = 1;
  return 0;
}

/** @brief ipc_op32_diag_enter_extended @ d000:10db (phys 0xD10DB, 0xD10DB..0xD10EA, 16 B) */
uint16_t ipc_op32_diag_enter_extended(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0x5d4) = 1;
  return 0;
}

/** @brief ipc_op31_diag_enter_exerciser @ d000:10eb (phys 0xD10EB, 0xD10EB..0xD10FA, 16 B) */
uint16_t ipc_op31_diag_enter_exerciser(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0x5d4) = 0;
  return 0;
}

