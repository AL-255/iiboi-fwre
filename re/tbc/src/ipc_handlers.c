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

/** @brief tbc_ipc_op_1e_ccc0_ccc0d @ c000:cc0d (phys 0xCCC0D, 0xCCC0D..0xCCC30, 36 B) */
uint16_t tbc_ipc_op_1e_ccc0_ccc0d(void)
{
  tbc_call((const void *)tbc_fn_cce57, 1);
  return 3;
}

/** @brief tbc_ipc_op_15_ccc0_ccc31 @ c000:cc31 (phys 0xCCC31, 0xCCC31..0xCCC7E, 78 B) */
uint16_t tbc_ipc_op_15_ccc0_ccc31(uint32_t param_1)
{
    uint16_t extraout_DX = 0;
    int in_BX = 0;
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)extraout_DX;
    (void)in_BX;
    (void)uVar1;
    (void)unaff_DS;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_cce57, 0);
  *(uint8_t *)(uintptr_t)(in_BX + 9) = 0;
  tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb43c,unaff_DS,in_BX + 10,uVar1,6);
  tbc_call((const void *)tbc_fn_c6cba, extraout_DX,uVar1);
  return 3;
}

/** @brief tbc_ipc_op_16_ccc0_ccc7f @ c000:cc7f (phys 0xCCC7F, 0xCCC7F..0xCCCC8, 74 B) */
uint16_t tbc_ipc_op_16_ccc0_ccc7f(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    char * in_BX = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_10 = 0;
    char cStack_c = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)in_BX;
    (void)iVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)uStack_10;
    (void)cStack_c;
  uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar5 = (int)(uintptr_t)param_1;
  uVar1 = *(uint16_t *)(uintptr_t)(iVar5 + 2);
  tbc_call((const void *)tbc_fn_c62ac, uVar1);
  uStack_10 = (char *)CONCAT22(uVar6,in_BX);
  iVar2 = *(int *)(uintptr_t)(iVar5 + 10);
  if (uVar1 <= *(uint16_t *)(uintptr_t)(0xb6a6)) {
    if (((*uStack_10 == '\0') && (in_BX[9] == '\x01')) &&
       ((uint16_t)(uintptr_t)(uint8_t)in_BX[2] == *(uint16_t *)(uintptr_t)(iVar5 + 4))) goto LAB_c000_cd36;
  }
  tbc_call((const void *)tbc_fn_cce57, 0);
  in_BX[9] = '\x01';
  if (iVar2 == 0) {
    tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb43c,unaff_DS,in_BX + 10,uVar6,6);
    tbc_call((const void *)tbc_fn_c6cba, in_BX + 10,uVar6);
  }
  (in_BX + 0x1a)[0] = '\0';
  (in_BX + 0x1a)[1] = '\0';
  (in_BX + 0x1c)[0] = '\0';
  (in_BX + 0x1c)[1] = '\0';
  in_BX[0x1e] = '\x01';
  in_BX[0x1f] = '\x03';
  (in_BX + 0x20)[0] = -7;
  (in_BX + 0x20)[1] = -1;
LAB_c000_cd36:
  iVar3 = *(int *)(uintptr_t)(iVar5 + 8);
  in_BX[0x14] = (char)iVar3;
  cStack_c = (char)iVar2;
  in_BX[0x15] = cStack_c;
  if ((iVar3 == 0) && (iVar2 == 0)) {
    *(uint16_t *)(uintptr_t)(in_BX + 0x16) = *(uint16_t *)(uintptr_t)(iVar5 + 0xc);
    *(uint16_t *)(uintptr_t)(in_BX + 0x18) = *(uint16_t *)(uintptr_t)(iVar5 + 0xe);
    uVar4 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(in_BX + 0x1c));
    *(uint16_t *)(uintptr_t)(in_BX + 0x1a) = uVar4;
  }
  return 3;
}

/** @brief tbc_fn_cccc9 @ c4e4:7e89 (phys 0xCCCC9, 0xCCCC9..0xCCDA3, 219 B) */
uint16_t tbc_fn_cccc9(void)
{
    int unaff_BP = 0;
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)unaff_BP;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_cce57, 0);
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe);
  *(uint8_t *)(uintptr_t)(iVar1 + 9) = 1;
  if (*(int *)(uintptr_t)(unaff_BP + -10) == 0) {
    tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb43c,unaff_DS,iVar1 + 10,uVar2,6);
    tbc_call((const void *)tbc_fn_c6cba, (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) + 10,
                  (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) >> 0x10));
  }
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe);
  *(uint16_t *)(uintptr_t)(iVar1 + 0x1a) = 0;
  *(uint16_t *)(uintptr_t)(iVar1 + 0x1c) = 0;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe);
  *(uint8_t *)(uintptr_t)(iVar1 + 0x1e) = 1;
  *(uint8_t *)(uintptr_t)(iVar1 + 0x1f) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) + 0x20) = 0xfff9;
  uVar2 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + 6) + 8);
  *(uint16_t *)(uintptr_t)(unaff_BP + -8) = uVar2;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe);
  *(uint8_t *)(uintptr_t)(iVar1 + 0x14) = (char)uVar2;
  *(uint8_t *)(uintptr_t)(iVar1 + 0x15) = *(uint8_t *)(uintptr_t)(unaff_BP + -10);
  if ((*(int *)(uintptr_t)(unaff_BP + -8) == 0) && (*(int *)(uintptr_t)(unaff_BP + -10) == 0)) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) + 0x16) =
         *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + 6) + 0xc);
    uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) >> 0x10);
    iVar1 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe);
    *(uint16_t *)(uintptr_t)(iVar1 + 0x18) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + 6) + 0xe);
    uVar2 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(iVar1 + 0x1c));
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe) + 0x1a) = uVar2;
  }
  return 3;
}

/** @brief tbc_ipc_op_1d_ccc0_ccda4 @ c000:cda4 (phys 0xCCDA4, 0xCCDA4..0xCCE56, 179 B) */
uint16_t tbc_ipc_op_1d_ccc0_ccda4(uint32_t param_1)
{
    char * in_BX = 0;
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_c = 0;
    (void)param_1;
    (void)in_BX;
    (void)uVar1;
    (void)uVar2;
    (void)unaff_DS;
    (void)uStack_c;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar1 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  tbc_call((const void *)tbc_fn_c62ac, uVar1);
  uStack_c = (char *)CONCAT22(uVar2,in_BX);
  if ((*(uint16_t *)(uintptr_t)(0xb6a6) < uVar1) || (*in_BX == '\x02')) {
    uVar2 = 0;
  }
  else {
    tbc_call((const void *)tbc_fn_ccf35, in_BX[2]);
    *(int *)(uintptr_t)(0xb6aa) = *(int *)(uintptr_t)(0xb6aa) + -1;
    if (uVar1 < *(uint16_t *)(uintptr_t)(0xb6a6)) {
      *uStack_c = '\x02';
    }
    else if (*(int *)(uintptr_t)(0xb6aa) == 0) {
      *(uint16_t *)(uintptr_t)(0xb6a6) = 0;
      *uStack_c = '\x02';
    }
    else {
      for (uVar1 = *(uint16_t *)(uintptr_t)(0xb6a6); 0 < (int)(uintptr_t)uVar1; uVar1 = uVar1 - 1) {
        if ((uVar1 & 0xf) == 0) {
          if (0 < (int)(uintptr_t)uVar1) {
            tbc_call((const void *)tbc_fn_c62ac, uVar1 - 1);
            uStack_c = (char *)CONCAT22(uVar2,in_BX);
          }
        }
        else {
          uStack_c = (char *)CONCAT22(TBC_HI16(uStack_c),(char *)(uintptr_t)(uStack_c) + -100);
        }
        uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uStack_c >> 0x10);
        if (*uStack_c != '\x02') {
          *(int *)(uintptr_t)(0xb6a6) = uVar1 - 1;
          break;
        }
      }
    }
    uVar2 = 3;
  }
  return uVar2;
}

/** @brief tbc_fn_cce57 @ c000:ce57 (phys 0xCCE57, 0xCCE57..0xCCF34, 222 B) */
void tbc_fn_cce57(char param_1,uint16_t param_2,uint16_t param_3,char param_4)
{
    uint16_t uVar1 = 0;
    char * in_BX = 0;
    char * pcVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    char * pcStack_10 = 0;
    char * pcStack_c = 0;
    char * _pcStack_c = 0;
    char * _pcStack_10 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)in_BX;
    (void)pcVar2;
    (void)uVar3;
    (void)unaff_ES;
    (void)uVar4;
    (void)unaff_DS;
    (void)pcStack_10;
    (void)pcStack_c;
    (void)_pcStack_c;
    (void)_pcStack_10;
  tbc_call((const void *)tbc_fn_c62ac, param_2);
  _pcStack_c = (char *)CONCAT22(unaff_ES,in_BX);
  *(int *)(uintptr_t)(0xb6aa) = *(int *)(uintptr_t)(0xb6aa) + 1;
  pcVar2 = in_BX;
  tbc_call((const void *)tbc_fn_ccf65, param_3);
  if (*(uint16_t *)(uintptr_t)(0xb6a6) < param_2) {
    if (*(int *)(uintptr_t)(0xb6a6) + 1U < param_2) {
      tbc_call((const void *)tbc_fn_c62ac, *(int *)(uintptr_t)(0xb6a6) + 1);
      _pcStack_10 = (char *)CONCAT22(unaff_ES,pcVar2);
      uVar3 = *(uint16_t *)(uintptr_t)(0xb6a6);
      while (uVar1 = uVar3, uVar3 = uVar1 + 1, uVar3 < param_2) {
        uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_10 >> 0x10);
        *_pcStack_10 = '\x02';
        if ((uVar3 & 0xf) == 0xf) {
          if (uVar3 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
            tbc_call((const void *)tbc_fn_c62ac, uVar1 + 2);
            _pcStack_10 = (char *)CONCAT22(uVar4,pcVar2);
          }
        }
        else {
          _pcStack_10 = (char *)CONCAT22(uVar4,pcStack_10 + 100);
        }
      }
    }
    *(uint16_t *)(uintptr_t)(0xb6a6) = param_2;
  }
  else if (*_pcStack_c != '\x02') {
    tbc_call((const void *)tbc_fn_ccf35, in_BX[2]);
    *(int *)(uintptr_t)(0xb6aa) = *(int *)(uintptr_t)(0xb6aa) + -1;
  }
  in_BX[8] = '\0';
  in_BX[0x26] = '\0';
  *_pcStack_c = param_1;
  in_BX[1] = param_4;
  in_BX[2] = (char)param_3;
  *(uint16_t *)(uintptr_t)(in_BX + 0x3e) = param_2;
  return;
}

/** @brief tbc_fn_ccf35 @ c000:cf35 (phys 0xCCF35, 0xCCF35..0xCCF64, 48 B) */
void tbc_fn_ccf35(uint16_t param_1)
{
    int * piVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)piVar1;
    (void)iVar2;
    (void)unaff_DS;
  iVar2 = (uint16_t)*(uint8_t *)(uintptr_t)((param_1 >> 2) + 0xbb6e) * 2;
  piVar1 = (int *)(uintptr_t)(iVar2 + -0x451a);
  *piVar1 = *piVar1 + -1;
  if (*(int *)(uintptr_t)(iVar2 + -0x451a) == 0) {
    *(char *)(uintptr_t)(0xbae4) = *(char *)(uintptr_t)(0xbae4) + -1;
    tbc_call((const void *)tbc_fn_d4028, param_1);
  }
  return;
}

/** @brief tbc_fn_ccf65 @ c000:cf65 (phys 0xCCF65, 0xCCF65..0xCCF8D, 41 B) */
void tbc_fn_ccf65(uint16_t param_1)
{
    int * piVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)piVar1;
    (void)iVar2;
    (void)iVar3;
    (void)unaff_DS;
  iVar3 = (uint16_t)*(uint8_t *)(uintptr_t)((param_1 >> 2) + 0xbb6e) * 2;
  iVar2 = *(int *)(uintptr_t)(iVar3 + -0x451a);
  piVar1 = (int *)(uintptr_t)(iVar3 + -0x451a);
  *piVar1 = *piVar1 + 1;
  if (iVar2 == 0) {
    *(char *)(uintptr_t)(0xbae4) = *(char *)(uintptr_t)(0xbae4) + '\x01';
  }
  return;
}

/** @brief tbc_ipc_op_1f_ccc0_ccf8e @ c000:cf8e (phys 0xCCF8E, 0xCCF8E..0xCCFA8, 27 B) */
uint16_t tbc_ipc_op_1f_ccc0_ccf8e(uint32_t param_1)
{
    int in_BX = 0;
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)in_BX;
    (void)uVar1;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  *(uint8_t *)(uintptr_t)(in_BX + 8) = 0;
  return 0;
}

/** @brief tbc_ipc_op_20_ccc0_ccfa9 @ c000:cfa9 (phys 0xCCFA9, 0xCCFA9..0xCCFC3, 27 B) */
uint16_t tbc_ipc_op_20_ccc0_ccfa9(uint32_t param_1)
{
    int in_BX = 0;
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)in_BX;
    (void)uVar1;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  *(uint8_t *)(uintptr_t)(in_BX + 8) = 1;
  return 0;
}

/** @brief tbc_ipc_op_44_ccfc_ccfc5 @ ccfc:0005 (phys 0xCCFC5, 0xCCFC5..0xCCFE7, 35 B) */
uint16_t tbc_ipc_op_44_ccfc_ccfc5(uint16_t param_1,uint32_t param_2)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_d3f72, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  *(uint16_t *)(uintptr_t)(0xa48) = 1;
  return 0;
}

/** @brief tbc_ipc_op_45_ccfc_ccfe8 @ c000:cfe8 (phys 0xCCFE8, 0xCCFE8..0xCD00A, 35 B) */
uint16_t tbc_ipc_op_45_ccfc_ccfe8(uint32_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_d3fc0, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  *(uint16_t *)(uintptr_t)(0xa4a) = 1;
  return 0;
}

/** @brief tbc_ipc_op_49_cd00_cd00b @ c000:d00b (phys 0xCD00B, 0xCD00B..0xCD2B8, 686 B) */
uint16_t tbc_ipc_op_49_cd00_cd00b(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint8_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_CS;
    (void)unaff_DS;
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar4 = (int)(uintptr_t)param_1;
  *(uint16_t *)(uintptr_t)(0xb746) = *(uint16_t *)(uintptr_t)(iVar4 + 6);
  *(uint16_t *)(uintptr_t)(0xb748) = *(uint16_t *)(uintptr_t)(iVar4 + 8);
  if ((0xff < *(uint16_t *)(uintptr_t)(0xb746)) || (0xff < *(uint16_t *)(uintptr_t)(0xb748))) {
    unaff_CS = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  if (*(int *)(uintptr_t)(0xb476) == 2) {
    unaff_CS = 0xd3f4;
    tbc_call((const void *)tbc_fn_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
  }
  uVar1 = *(uint16_t *)(uintptr_t)(0xb474);
  iVar2 = *(int *)(uintptr_t)(iVar4 + 2);
  *(int *)(uintptr_t)(0xb476) = iVar2;
  *(int *)(uintptr_t)(0xb45a) = iVar2;
  if (iVar2 == 0) {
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
    goto LAB_c000_d294;
  }
  if (iVar2 == 1) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + ((-*(int *)(uintptr_t)(0xb484) - *(int *)(uintptr_t)(0xb482)) - *(int *)(uintptr_t)(0xb48c));
    *(uint16_t *)(uintptr_t)(0xb482) = 0;
    *(uint16_t *)(uintptr_t)(0xb484) = 0;
    *(uint16_t *)(uintptr_t)(0xb48c) = 0;
    *(uint8_t *)(uintptr_t)(0xb47c) = 5;
    tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb476,unaff_DS,0xb45a,unaff_DS,0x1c);
    goto LAB_c000_d294;
  }
  if (iVar2 != 2) {
    if (iVar2 == 3) {
      *(int *)(uintptr_t)(0xb490) =
           *(int *)(uintptr_t)(0xb490) +
           ((((-*(int *)(uintptr_t)(0xb484) - *(int *)(uintptr_t)(0xb482)) + -0x8000) - *(int *)(uintptr_t)(0xb48c)) - *(int *)(uintptr_t)(0xb48e));
      *(uint16_t *)(uintptr_t)(0xb482) = 0;
      *(uint16_t *)(uintptr_t)(0xb484) = 0;
      *(uint16_t *)(uintptr_t)(0xb48c) = 0x8000;
      *(uint16_t *)(uintptr_t)(0xb48e) = 0;
      *(uint8_t *)(uintptr_t)(0xb47c) = 5;
      tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb476,unaff_DS,0xb45a,unaff_DS,0x1c);
    }
    else if (iVar2 == 4) {
      *(int *)(uintptr_t)(0xb490) =
           *(int *)(uintptr_t)(0xb490) +
           ((((-*(int *)(uintptr_t)(0xb484) - *(int *)(uintptr_t)(0xb482)) - *(int *)(uintptr_t)(0xb48c)) + -0x7e00) - *(int *)(uintptr_t)(0xb48e));
      *(uint16_t *)(uintptr_t)(0xb482) = 0;
      *(uint16_t *)(uintptr_t)(0xb484) = 0;
      *(uint16_t *)(uintptr_t)(0xb48c) = 0x8000;
      *(uint16_t *)(uintptr_t)(0xb48e) = 0x200;
      *(uint8_t *)(uintptr_t)(0xb47c) = 5;
      tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb476,unaff_DS,0xb45a,unaff_DS,0x1c);
    }
    else {
      tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
    }
    goto LAB_c000_d294;
  }
  uVar3 = (uint8_t)*(uint16_t *)(uintptr_t)(iVar4 + 4);
  *(uint8_t *)(uintptr_t)(0xb47d) = uVar3;
  *(uint8_t *)(uintptr_t)(0xb461) = uVar3;
  iVar4 = tbc_call((const void *)tbc_fn_d42e0, *(uint8_t *)(uintptr_t)(0xb47d));
  if (iVar4 == 0) {
    *(uint16_t *)(uintptr_t)(0xb45e) = *(uint16_t *)(uintptr_t)(0xb47a);
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (*(int *)(uintptr_t)(0xb47e) - *(int *)(uintptr_t)(0xb462));
    *(uint16_t *)(uintptr_t)(0xb462) = *(uint16_t *)(uintptr_t)(0xb47e);
  }
  else {
    if (iVar4 != 1) {
      if (iVar4 == 2) {
        tbc_call((const void *)tbc_fn_d42b9, *(uint8_t *)(uintptr_t)(0xb47d));
      }
      else if (iVar4 != 3) goto LAB_c000_d128;
    }
    *(uint16_t *)(uintptr_t)(0xb45e) = 0x7f;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (0x80 - *(int *)(uintptr_t)(0xb462));
    *(uint16_t *)(uintptr_t)(0xb462) = 0x80;
  }
LAB_c000_d128:
  *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (0x20 - *(int *)(uintptr_t)(0xb466));
  *(uint16_t *)(uintptr_t)(0xb466) = 0x20;
  *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (0x20 - *(int *)(uintptr_t)(0xb482));
  *(uint16_t *)(uintptr_t)(0xb482) = 0x20;
  tbc_call((const void *)tbc_fn_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
  uVar3 = tbc_call((const void *)tbc_fn_c54b1, *(uint8_t *)(uintptr_t)(0xb461));
  *(uint8_t *)(uintptr_t)(0xb47c) = uVar3;
  *(uint8_t *)(uintptr_t)(0xb460) = uVar3;
LAB_c000_d294:
  tbc_call((const void *)tbc_fn_cd57f);
  if ((*(uint16_t *)(uintptr_t)(0xb474) & *(uint16_t *)(uintptr_t)(0xb6b0)) != (uVar1 & *(uint16_t *)(uintptr_t)(0xb6b0))) {
    tbc_call((const void *)tbc_fn_cd529);
  }
  return 1;
}

/** @brief tbc_ipc_op_4e_cd00_cd2b9 @ c000:d2b9 (phys 0xCD2B9, 0xCD2B9..0xCD2CF, 23 B) */
uint16_t tbc_ipc_op_4e_cd00_cd2b9(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_cd2d0, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 1;
}

/** @brief tbc_fn_cd2d0 @ c000:d2d0 (phys 0xCD2D0, 0xCD2D0..0xCD338, 105 B) */
void tbc_fn_cd2d0(uint16_t param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xb47a) = param_1;
  iVar1 = *(int *)(uintptr_t)(0xb476);
  if (iVar1 != 1) {
    if (iVar1 == 2) {
      iVar1 = tbc_call((const void *)tbc_fn_d42e0, *(uint8_t *)(uintptr_t)(0xb47d));
      if (iVar1 == 0) {
        *(uint16_t *)(uintptr_t)(0xb45e) = param_1;
        return;
      }
      if (iVar1 != 2) {
        return;
      }
      tbc_call((const void *)tbc_fn_d42b9, *(uint8_t *)(uintptr_t)(0xb47d));
      return;
    }
    if ((iVar1 != 3) && (iVar1 != 4)) {
      return;
    }
  }
  *(uint16_t *)(uintptr_t)(0xb45e) = param_1;
  return;
}

/** @brief tbc_ipc_op_4a_cd00_cd339 @ c000:d339 (phys 0xCD339, 0xCD339..0xCD34E, 22 B) */
uint16_t tbc_ipc_op_4a_cd00_cd339(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xb478) = 0;
  *(uint16_t *)(uintptr_t)(0xb45c) = 0;
  return 0;
}

/** @brief tbc_ipc_op_4b_cd00_cd34f @ c000:d34f (phys 0xCD34F, 0xCD34F..0xCD364, 22 B) */
uint16_t tbc_ipc_op_4b_cd00_cd34f(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xb478) = 1;
  *(uint16_t *)(uintptr_t)(0xb45c) = 1;
  return 0;
}

/** @brief tbc_ipc_op_4c_cd00_cd365 @ c000:d365 (phys 0xCD365, 0xCD365..0xCD3C8, 100 B) */
uint16_t tbc_ipc_op_4c_cd00_cd365(uint32_t param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2) == 1) {
    iVar2 = 0x80;
  }
  else {
    iVar2 = 0;
  }
  *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (iVar2 - *(int *)(uintptr_t)(0xb47e));
  *(int *)(uintptr_t)(0xb47e) = iVar2;
  iVar1 = *(int *)(uintptr_t)(0xb476);
  if (iVar1 != 1) {
    if (iVar1 == 2) {
      iVar1 = tbc_call((const void *)tbc_fn_d42e0, *(uint8_t *)(uintptr_t)(0xb47d));
      if (iVar1 != 0) {
        return 1;
      }
    }
    else if ((iVar1 != 3) && (iVar1 != 4)) {
      return 1;
    }
  }
  *(uint16_t *)(uintptr_t)(0xb474) = *(uint16_t *)(uintptr_t)(0xb490);
  *(int *)(uintptr_t)(0xb462) = iVar2;
  return 1;
}

/** @brief tbc_ipc_op_4d_cd00_cd3c9 @ c000:d3c9 (phys 0xCD3C9, 0xCD3C9..0xCD42C, 100 B) */
bool tbc_ipc_op_4d_cd00_cd3c9(uint32_t param_1)
{
    int iVar1 = 0;
    int unaff_SI = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_SI;
    (void)unaff_DS;
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  if (iVar1 == 0) {
    unaff_SI = 0x1000;
  }
  else if (iVar1 == 1) {
    unaff_SI = 0;
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  iVar1 = *(int *)(uintptr_t)(0xb480);
  if (unaff_SI != iVar1) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (unaff_SI - *(int *)(uintptr_t)(0xb480));
    *(int *)(uintptr_t)(0xb480) = unaff_SI;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (unaff_SI - *(int *)(uintptr_t)(0xb464));
    *(int *)(uintptr_t)(0xb464) = unaff_SI;
    tbc_call((const void *)tbc_fn_cd529);
  }
  return unaff_SI != iVar1;
}

/** @brief tbc_ipc_op_52_cd00_cd42d @ c000:d42d (phys 0xCD42D, 0xCD42D..0xCD490, 100 B) */
bool tbc_ipc_op_52_cd00_cd42d(uint32_t param_1)
{
    int iVar1 = 0;
    int unaff_SI = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_SI;
    (void)unaff_DS;
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  if (iVar1 == 0) {
    unaff_SI = 0x800;
  }
  else if (iVar1 == 1) {
    unaff_SI = 0;
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  iVar1 = *(int *)(uintptr_t)(0xb48a);
  if (unaff_SI != iVar1) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (unaff_SI - *(int *)(uintptr_t)(0xb48a));
    *(int *)(uintptr_t)(0xb48a) = unaff_SI;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (unaff_SI - *(int *)(uintptr_t)(0xb46e));
    *(int *)(uintptr_t)(0xb46e) = unaff_SI;
    tbc_call((const void *)tbc_fn_cd529);
  }
  return unaff_SI != iVar1;
}

/** @brief tbc_ipc_op_4f_cd00_cd491 @ c000:d491 (phys 0xCD491, 0xCD491..0xCD4DC, 76 B) */
bool tbc_ipc_op_4f_cd00_cd491(uint32_t param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2) == 1) {
    iVar2 = 0x100;
  }
  else {
    iVar2 = 0;
  }
  iVar1 = *(int *)(uintptr_t)(0xb486);
  if (iVar2 != iVar1) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (iVar2 - *(int *)(uintptr_t)(0xb486));
    *(int *)(uintptr_t)(0xb486) = iVar2;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (iVar2 - *(int *)(uintptr_t)(0xb46a));
    *(int *)(uintptr_t)(0xb46a) = iVar2;
    tbc_call((const void *)tbc_fn_cd529);
  }
  return iVar2 != iVar1;
}

/** @brief tbc_ipc_op_51_cd00_cd4dd @ c000:d4dd (phys 0xCD4DD, 0xCD4DD..0xCD528, 76 B) */
bool tbc_ipc_op_51_cd00_cd4dd(uint32_t param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2) == 1) {
    iVar2 = 0x400;
  }
  else {
    iVar2 = 0;
  }
  iVar1 = *(int *)(uintptr_t)(0xb488);
  if (iVar2 != iVar1) {
    *(int *)(uintptr_t)(0xb490) = *(int *)(uintptr_t)(0xb490) + (iVar2 - *(int *)(uintptr_t)(0xb488));
    *(int *)(uintptr_t)(0xb488) = iVar2;
    *(int *)(uintptr_t)(0xb474) = *(int *)(uintptr_t)(0xb474) + (iVar2 - *(int *)(uintptr_t)(0xb46c));
    *(int *)(uintptr_t)(0xb46c) = iVar2;
    tbc_call((const void *)tbc_fn_cd529);
  }
  return iVar2 != iVar1;
}

/** @brief tbc_fn_cd529 @ c000:d529 (phys 0xCD529, 0xCD529..0xCD550, 40 B) */
void tbc_fn_cd529(void)
{
    uint16_t uVar1 = 0;
    uint16_t in_DX = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)in_DX;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_ca6a0);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(uint16_t *)(uintptr_t)(0xb474);
  uVar1 = tbc_call((const void *)tbc_fn_cabb0);
  *(uint16_t *)(uintptr_t)(0xb23e) = uVar1;
  *(uint16_t *)(uintptr_t)(0xb240) = in_DX;
  *(uint16_t *)(uintptr_t)(0xb23c) = 1;
  return;
}

/** @brief tbc_ipc_op_50_cd00_cd551 @ c000:d551 (phys 0xCD551, 0xCD551..0xCD57E, 46 B) */
uint16_t tbc_ipc_op_50_cd00_cd551(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_fn_cd57f @ c000:d57f (phys 0xCD57F, 0xCD57F..0xCD5AA, 44 B) */
void tbc_fn_cd57f(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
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

/** @brief tbc_ipc_op_01_cd5a_cd5ab @ c000:d5ab (phys 0xCD5AB, 0xCD5AB..0xCD619, 111 B) */
uint16_t tbc_ipc_op_01_cd5a_cd5ab(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  *(uint8_t *)(uintptr_t)(0xa7b5) = 0;
  tbc_call((const void *)tbc_fn_d405c);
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
  tbc_call((const void *)tbc_fn_c68a3, 0xbb2a,unaff_DS);
  return 3;
}

/** @brief tbc_ipc_op_04_cd5a_cd61a @ c000:d61a (phys 0xCD61A, 0xCD61A..0xCD67D, 100 B) */
uint16_t tbc_ipc_op_04_cd5a_cd61a(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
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
  tbc_call((const void *)tbc_fn_d405c);
  tbc_call((const void *)tbc_fn_c68a3, 0xbae6,unaff_DS);
  return 3;
}

/** @brief tbc_ipc_op_02_cd5a_cd67e @ c000:d67e (phys 0xCD67E, 0xCD67E..0xCD6D7, 90 B) */
uint16_t tbc_ipc_op_02_cd5a_cd67e(void)
{
    uint8_t * in_BX = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    (void)in_BX;
    (void)unaff_ES;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  *(uint8_t *)(uintptr_t)(0xa7b5) = 1;
  *(uint8_t *)(uintptr_t)(0xc0b) = 1;
  *(uint16_t *)(uintptr_t)(0xb6a6) = 0;
  *(uint16_t *)(uintptr_t)(0xb6aa) = 0;
  *(uint8_t *)(uintptr_t)(0xbae4) = 0;
  *(uint16_t *)(uintptr_t)(0xb8f0) = 0;
  *(uint16_t *)(uintptr_t)(0xb8f4) = 0;
  tbc_call((const void *)tbc_fn_c62ac, 0);
  *in_BX = 2;
  tbc_call((const void *)tbc_fn_d405c);
  tbc_call((const void *)tbc_fn_c688a, 0xbae6,unaff_DS);
  return 3;
}

/** @brief tbc_fn_cd6d8 @ c7cd:5a08 (phys 0xCD6D8, 0xCD6D8..0xCD6DE, 7 B) */
uint16_t tbc_fn_cd6d8(void)
{
  return 3;
}

/** @brief tbc_ipc_op_03_cd5a_cd6df @ c000:d6df (phys 0xCD6DF, 0xCD6DF..0xCD735, 87 B) */
uint16_t tbc_ipc_op_03_cd5a_cd6df(uint32_t param_1)
{
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_CS;
    (void)unaff_DS;
  if ((*(int *)(uintptr_t)(0xee) == 1) && (*(int *)(uintptr_t)(0xb6aa) == 0)) {
    *(uint16_t *)(uintptr_t)(0xee) = 0;
  }
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    unaff_CS = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  if (*(char *)(uintptr_t)(0xa7b5) == '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
  }
  *(uint16_t *)(uintptr_t)(0xa7be) = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  *(uint16_t *)(uintptr_t)(0xa7bc) = 0;
  *(uint8_t *)(uintptr_t)(0xa7b6) = 1;
  *(uint8_t *)(uintptr_t)(0xc0a) = 1;
  tbc_call((const void *)tbc_fn_ca6b2);
  return 3;
}

/** @brief tbc_ipc_op_05_cd5a_cd736 @ c000:d736 (phys 0xCD736, 0xCD736..0xCD77D, 72 B) */
uint16_t tbc_ipc_op_05_cd5a_cd736(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_DS;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  if (iVar1 < 0) {
    iVar1 = -iVar1;
    while (iVar1 = iVar1 + -1, -1 < iVar1) {
      *(uint8_t *)(uintptr_t)(*(uint8_t *)(uintptr_t)(iVar1 + (int)(uintptr_t)param_1 + 4) + 0xb496) = 1;
    }
  }
  else {
    *(uint8_t *)(uintptr_t)(iVar1 + -0x4b6a) = 1;
  }
  return 0;
}

/** @brief tbc_ipc_op_41_cd77_cd77f @ cd77:000f (phys 0xCD77F, 0xCD77F..0xCD799, 27 B) */
void tbc_ipc_op_41_cd77_cd77f(uint16_t param_1,uint32_t param_2)
{
    (void)param_1;
    (void)param_2;
  tbc_call((const void *)tbc_fn_cd7b6, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  return;
}

/** @brief tbc_ipc_op_42_cd77_cd79a @ c000:d79a (phys 0xCD79A, 0xCD79A..0xCD7B5, 28 B) */
void tbc_ipc_op_42_cd77_cd79a(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_cd7b6, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return;
}

/** @brief tbc_fn_cd7b6 @ c000:d7b6 (phys 0xCD7B6, 0xCD7B6..0xCD822, 109 B) */
uint16_t tbc_fn_cd7b6(uint16_t param_1,uint16_t param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)unaff_DS;
  if (*(uint8_t *)(uintptr_t)(param_1 + 0xbb90) == param_2) {
    uVar2 = 0;
  }
  else {
    uVar1 = param_1 & 0xfffe;
    *(uint8_t *)(uintptr_t)(uVar1 + 0xbb91) = (uint8_t)param_2;
    *(uint8_t *)(uintptr_t)(uVar1 + 0xbb90) = (uint8_t)param_2;
    tbc_call((const void *)tbc_fn_d4338, uVar1);
    if (*(char *)(uintptr_t)((param_1 >> 2) + 0xbb6e) == -1) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xd3f4);
    }
    if (*(int *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((param_1 >> 2) + 0xbb6e) * 2 + -0x451a) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 5;
    }
  }
  return uVar2;
}

/** @brief tbc_fn_cd823 @ c000:d823 (phys 0xCD823, 0xCD823..0xCD94D, 299 B) */
void tbc_fn_cd823(void)
{
    uint8_t bVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)bVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)uVar5;
    (void)iVar6;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  uStack_e = 0;
  uStack_c = 0;
  uStack_a = 0;
  uVar2 = 0;
  do {
    if (*(uint16_t *)(uintptr_t)(0xa798) <= uVar2) {
      return;
    }
    *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) = *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) & 0x7f;
    bVar1 = *(uint8_t *)(uintptr_t)(uVar2 + 0x63f0);
    if ((bVar1 & 0x80) == 0) {
      iVar6 = (uint16_t)(uintptr_t)bVar1 + uStack_c;
      iVar3 = uStack_e + (uint16_t)*(uint8_t *)(uintptr_t)(uVar2 + 0x7308);
      uVar5 = uVar2;
      for (; iVar4 = uStack_a, uStack_c < iVar6; uStack_c = uStack_c + 1) {
        tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(uStack_c * 2 + -0x792c));
        if (*(char *)(uintptr_t)(*(uint8_t *)(uintptr_t)(uVar5 + 2) + 0xbb90) != '\0') {
          *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) = *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) | 0x80;
          uStack_c = iVar6;
          goto LAB_c000_d93f;
        }
      }
      for (; uStack_c = iVar6, uStack_e < iVar3; uStack_e = uStack_e + 1) {
        tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(uStack_e * 2 + -0x7588) >> 4);
        if (*(char *)(uintptr_t)(*(uint8_t *)(uintptr_t)(uVar5 + 2) + 0xbb90) != '\0') {
          *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) = *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) | 0x80;
          break;
        }
      }
    }
    else {
      iVar4 = uStack_a + (bVar1 & 0xff7f);
      iVar6 = iVar4;
      for (; iVar3 = uStack_e, uStack_a < iVar4; uStack_a = uStack_a + 1) {
        tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(uStack_a * 2 + -0x7de0));
        if (*(char *)(uintptr_t)(*(uint8_t *)(uintptr_t)(iVar6 + 2) + 0xbb90) != '\0') {
          *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) = *(uint8_t *)(uintptr_t)(uVar2 + 0x7308) | 0x80;
          break;
        }
      }
    }
LAB_c000_d93f:
    uStack_a = iVar4;
    uStack_e = iVar3;
    uVar2 = uVar2 + 1;
  } while( true );
}

/** @brief tbc_ipc_op_58_cd94_cd94f @ cd94:000f (phys 0xCD94F, 0xCD94F..0xCD963, 21 B) */
uint16_t tbc_ipc_op_58_cd94_cd94f(uint16_t param_1,uint32_t param_2)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xa7c0) = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2);
  return 0;
}

/** @brief tbc_ipc_op_5e_cd94_cd964 @ c000:d964 (phys 0xCD964, 0xCD964..0xCD995, 50 B) */
uint16_t tbc_ipc_op_5e_cd94_cd964(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_DS;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = (int)(uintptr_t)param_1;
  *(uint16_t *)(uintptr_t)(0xb8f4) = *(uint16_t *)(uintptr_t)(iVar1 + 2);
  if (*(int *)(uintptr_t)(iVar1 + 6) == 0) {
    *(uint16_t *)(uintptr_t)(0xb8f0) = *(uint16_t *)(uintptr_t)(iVar1 + 4);
  }
  else {
    *(int *)(uintptr_t)(0xb8f0) = *(int *)(uintptr_t)(0xb8f0) + *(int *)(uintptr_t)(iVar1 + 4);
  }
  return 0;
}

/** @brief tbc_ipc_op_5f_cd94_cd996 @ c000:d996 (phys 0xCD996, 0xCD996..0xCD9EF, 90 B) */
uint16_t tbc_ipc_op_5f_cd94_cd996(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)uVar1;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4));
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_60_cd94_cd9f0 @ c000:d9f0 (phys 0xCD9F0, 0xCD9F0..0xCDA47, 88 B) */
uint16_t tbc_ipc_op_60_cd94_cd9f0(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)uVar1;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4));
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_62_cd94_cda48 @ c000:da48 (phys 0xCDA48, 0xCDA48..0xCDA6F, 40 B) */
uint16_t tbc_ipc_op_62_cd94_cda48(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_63_cd94_cda70 @ c000:da70 (phys 0xCDA70, 0xCDA70..0xCDAB6, 71 B) */
uint16_t tbc_ipc_op_63_cd94_cda70(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_64_cd94_cdab7 @ c000:dab7 (phys 0xCDAB7, 0xCDAB7..0xCDB3D, 135 B) */
uint16_t tbc_ipc_op_64_cd94_cdab7(uint32_t param_1)
{
    uint16_t unaff_SS = 0;
    uint8_t local_18 [8] = {0};
    uint8_t local_10 [14] = {0};
    (void)param_1;
    (void)unaff_SS;
    (void)local_18;
    (void)local_10;
  tbc_call((const void *)tbc_fn_c68a3, local_18,unaff_SS);
  tbc_call((const void *)tbc_fn_c68a3, local_10,unaff_SS);
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_61_cd94_cdb3e @ c000:db3e (phys 0xCDB3E, 0xCDB3E..0xCDB74, 55 B) */
uint16_t tbc_ipc_op_61_cd94_cdb3e(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_65_cd94_cdb75 @ cd94:0235 (phys 0xCDB75, 0xCDB75..0xCDBE3, 111 B) */
uint16_t tbc_ipc_op_65_cd94_cdb75(uint16_t param_1,uint32_t param_2)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_4a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uStack_4a;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_2 + 4);
  if (iVar1 == -1) {
    iVar1 = tbc_call((const void *)tbc_fn_cdc6d, 0);
    if (iVar1 == -1) goto LAB_c000_dbbd;
  }
  iVar2 = tbc_call((const void *)tbc_fn_cdd18, iVar1);
  if (iVar2 == 0) {
    if (uStack_4a == 0) {
      iVar1 = -1;
    }
  }
  else {
    iVar1 = -1;
  }
LAB_c000_dbbd:
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  *(int *)(uintptr_t)(0xbc2c) = iVar1;
  return 0;
}

/** @brief tbc_ipc_op_66_cd94_cdbe4 @ cd94:02a4 (phys 0xCDBE4, 0xCDBE4..0xCDC6C, 137 B) */
uint16_t tbc_ipc_op_66_cd94_cdbe4(uint16_t param_1,uint32_t param_2)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
  uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)((*(int *)(uintptr_t)(0xbc2c) >> 2) + -0x4492);
  if ((uVar3 == 0xff) || (*(int *)(uintptr_t)(0xb9c4) < (int)(uintptr_t)uVar3)) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  iVar1 = tbc_call((const void *)tbc_fn_cdc6d, uVar3);
  if ((iVar1 != -1) && (iVar2 = tbc_call((const void *)tbc_fn_cdd18, iVar1), iVar2 != 0)) {
    iVar1 = -1;
  }
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  *(int *)(uintptr_t)(0xbc2c) = iVar1;
  return 0;
}

/** @brief tbc_fn_cdc6d @ c000:dc6d (phys 0xCDC6D, 0xCDC6D..0xCDD17, 171 B) */
int tbc_fn_cdc6d(int param_1,uint16_t param_2,int param_3)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    int iStack_e = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
    (void)iStack_e;
    (void)uStack_c;
    (void)iStack_a;
  if (param_3 == 0) goto LAB_c000_dcec;
  uVar1 = *(uint32_t *)(uintptr_t)(param_1 * 4 + -0x4708);
  uStack_c = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iStack_e = (int)(uintptr_t)uVar1;
  iVar2 = (int)(uintptr_t)param_2 >> 1;
  if ((param_2 & 1) != 0) goto LAB_c000_dce3;
  do {
    if (*(int *)(uintptr_t)(iStack_e + iVar2 * 0x94 + 0x2a68) != 0) {
      iStack_a = 1;
      goto LAB_c000_dcfa;
    }
LAB_c000_dce3:
    iVar2 = iVar2 + 1;
    while (1 < iVar2) {
      param_1 = param_1 + 1;
LAB_c000_dcec:
      if (*(int *)(uintptr_t)(0xb9c4) < param_1) {
        return -1;
      }
      uVar1 = *(uint32_t *)(uintptr_t)(param_1 * 4 + -0x4708);
      uStack_c = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
      iStack_e = (int)(uintptr_t)uVar1;
      iVar2 = 0;
    }
  } while (*(int *)(uintptr_t)(iStack_e + iVar2 * 0x94 + 0x2a66) == 0);
  iStack_a = 0;
LAB_c000_dcfa:
  return iStack_a + iVar2 * 2 + *(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + param_1 * 2) * 4;
}

/** @brief tbc_fn_cdd18 @ c000:dd18 (phys 0xCDD18, 0xCDD18..0xCDDF1, 218 B) */
uint16_t tbc_fn_cdd18(int param_1,uint32_t param_2)
{
    uint16_t unaff_DS = 0;
    int iStack_e = 0;
    (void)param_1;
    (void)param_2;
    (void)unaff_DS;
    (void)iStack_e;
  *(uint16_t *)(uintptr_t)(0xbc2a) = 0;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  tbc_call((const void *)tbc_fn_c9e33, param_1);
  iStack_e = 0;
  do {
    if (*(int *)(uintptr_t)(0xbc2a) != 0) {
      tbc_call((const void *)tbc_fn_c68a3, (int)(uintptr_t)param_2 + 4,(int)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10));
      *(uint16_t *)(uintptr_t)(param_1 * 2 + 0x1f6) = *(uint16_t *)(uintptr_t)(0xbc2e);
      if ((*(uint16_t *)(uintptr_t)(0xbc2e) & 0x120) == 0x120) {
        iStack_e = 0;
        while ((iStack_e < 5 && (*(int *)(uintptr_t)(iStack_e * 0xc + -0x43cc) != 1))) {
          iStack_e = iStack_e + 1;
        }
        if (iStack_e == 5) {
          tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc688);
        }
        tbc_call((const void *)tbc_fn_d0702, param_1);
      }
      return 0;
    }
    iStack_e = iStack_e + 1;
  } while (iStack_e < 1000);
  if (*(char *)(uintptr_t)((param_1 >> 2) + -0x4492) != -1) {
    tbc_call((const void *)tbc_fn_d3aa0, param_1 >> 2);
  }
  return 1;
}

/** @brief tbc_ipc_op_67_cd94_cddf2 @ c000:ddf2 (phys 0xCDDF2, 0xCDDF2..0xCDE39, 72 B) */
uint16_t tbc_ipc_op_67_cd94_cddf2(uint32_t param_1)
{
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)unaff_DS;
    (void)uStack_a;
  uStack_a = (uint16_t)(uintptr_t)((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x4000) == 0);
  *(uint16_t *)(uintptr_t)(0xccea) = uStack_a;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_69_cd94_cde3a @ c000:de3a (phys 0xCDE3A, 0xCDE3A..0xCDE69, 48 B) */
uint16_t tbc_ipc_op_69_cd94_cde3a(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_fn_cde6a @ c000:de6a (phys 0xCDE6A, 0xCDE6A..0xCDE80, 23 B) */
uint16_t tbc_fn_cde6a(uint16_t param_1)
{
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uStack_a;
  uStack_a = CONCAT11((uint8_t)param_1,TBC_HI8(param_1));
  return uStack_a;
}

/** @brief tbc_fn_cde81 @ c000:de81 (phys 0xCDE81, 0xCDE81..0xCDF42, 194 B) */
uint32_t tbc_fn_cde81(uint16_t param_1,int param_2)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t abStack_52 [64] = {0};
    int iStack_12 = 0;
    uint16_t uStack_10 = 0;
    int iStack_e = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    uint32_t _iStack_12 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)abStack_52;
    (void)iStack_12;
    (void)uStack_10;
    (void)iStack_e;
    (void)uStack_c;
    (void)iStack_a;
    (void)_iStack_12;
  uVar1 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
  uStack_c = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iStack_e = (int)(uintptr_t)uVar1;
  iStack_a = (int)(uintptr_t)(param_1 & 3) >> 1;
  _iStack_12 = CONCAT22(uStack_c,iStack_e + iStack_a * 0x94 + 0x2a66);
  for (iVar2 = 0; iVar2 < 0x1c; iVar2 = iVar2 + 1) {
    abStack_52[iVar2] = (uint8_t)iVar2;
  }
  for (iVar2 = 0x1c; iVar2 < 0x28; iVar2 = iVar2 + 1) {
    abStack_52[iVar2] = (char)iVar2 + 2;
  }
  for (iVar2 = 0x28; iVar2 < 0x2d; iVar2 = iVar2 + 1) {
    abStack_52[iVar2] = (char)iVar2 + 4;
  }
  for (iVar2 = 0x2d; iVar2 < 0x32; iVar2 = iVar2 + 1) {
    abStack_52[iVar2] = (char)iVar2 + 6;
  }
  for (iVar2 = 0x32; iVar2 < 0x37; iVar2 = iVar2 + 1) {
    abStack_52[iVar2] = (char)iVar2 + 8;
  }
  for (iVar2 = 0x37; iVar2 < 0x40; iVar2 = iVar2 + 1) {
    abStack_52[iVar2] = (char)iVar2 + 10;
  }
  return CONCAT22((int)(uintptr_t)_iStack_12,(uint16_t)(uintptr_t)abStack_52[param_2] << 1);
}

/** @brief tbc_ipc_op_06_cdf4_cdf43 @ c000:df43 (phys 0xCDF43, 0xCDF43..0xCDF72, 48 B) */
uint16_t tbc_ipc_op_06_cdf4_cdf43(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int in_BX = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)in_BX;
    (void)uVar3;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar2 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  tbc_call((const void *)tbc_fn_c6345, iVar1);
  *(uint8_t *)(uintptr_t)(in_BX + 0x26) = *(uint8_t *)(uintptr_t)(in_BX + 0x26) & ~(uint8_t)uVar2;
  if (iVar1 == -1) {
    uVar2 = 0;
  }
  else {
    uVar2 = 3;
  }
  return uVar2;
}

/** @brief tbc_ipc_op_07_cdf4_cdf73 @ c000:df73 (phys 0xCDF73, 0xCDF73..0xCDFA0, 46 B) */
uint16_t tbc_ipc_op_07_cdf4_cdf73(uint32_t param_1)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    int in_BX = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)bVar1;
    (void)iVar2;
    (void)in_BX;
    (void)uVar3;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  bVar1 = *(uint8_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4);
  iVar2 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  tbc_call((const void *)tbc_fn_c6345, iVar2);
  *(uint8_t *)(uintptr_t)(in_BX + 0x26) = *(uint8_t *)(uintptr_t)(in_BX + 0x26) | bVar1;
  if (iVar2 == -1) {
    uVar3 = 0;
  }
  else {
    uVar3 = 3;
  }
  return uVar3;
}

/** @brief tbc_ipc_op_09_cdf4_cdfa1 @ c000:dfa1 (phys 0xCDFA1, 0xCDFA1..0xCDFF3, 83 B) */
uint16_t tbc_ipc_op_09_cdf4_cdfa1(uint32_t param_1)
{
    char cVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    int in_BX = 0;
    uint16_t uVar4 = 0;
    (void)param_1;
    (void)cVar1;
    (void)iVar2;
    (void)iVar3;
    (void)in_BX;
    (void)uVar4;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  tbc_call((const void *)tbc_fn_c6345, iVar2);
  cVar1 = *(char *)(uintptr_t)(in_BX + 0x27);
  iVar3 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 4);
  *(uint8_t *)(uintptr_t)(in_BX + 0x27) = (char)iVar3;
  if (iVar2 == -1) {
    uVar4 = 0;
  }
  else if ((cVar1 == '\0') || (iVar3 == 0)) {
    uVar4 = 3;
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}

/** @brief tbc_ipc_op_6a_cdf4_cdff4 @ c000:dff4 (phys 0xCDFF4, 0xCDFF4..0xCE047, 84 B) */
uint16_t tbc_ipc_op_6a_cdf4_cdff4(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  if (iVar1 == 1) {
    *(uint16_t *)(uintptr_t)(0xc0c) = 0x32a;
    *(uint16_t *)(uintptr_t)(0xc0e) = 0xcc3f;
    *(uint16_t *)(uintptr_t)(0xc10) = 0;
  }
  else if (iVar1 == 2) {
    *(uint16_t *)(uintptr_t)(0xc0c) = 0x3c6;
    *(uint16_t *)(uintptr_t)(0xc0e) = 0xcc3f;
    *(uint16_t *)(uintptr_t)(0xc10) = 1;
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  return 1;
}

/** @brief tbc_ipc_op_0a_cdf4_ce048 @ c000:e048 (phys 0xCE048, 0xCE048..0xCE0CF, 136 B) */
uint16_t tbc_ipc_op_0a_cdf4_ce048(uint32_t param_1)
{
    char cVar1 = 0;
    uint16_t uVar2 = 0;
    int in_BX = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    (void)param_1;
    (void)cVar1;
    (void)uVar2;
    (void)in_BX;
    (void)iVar3;
    (void)uVar4;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar3 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar3 + 2));
  cVar1 = *(char *)(uintptr_t)(in_BX + 0x27);
  if ((cVar1 == '\0') || (cVar1 == '\x01')) {
    *(uint16_t *)(uintptr_t)(in_BX + 0x32) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
    uVar2 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(in_BX + 0x32));
    *(uint16_t *)(uintptr_t)(in_BX + 0x30) = uVar2;
  }
  else if (cVar1 == '\x02') {
    *(uint16_t *)(uintptr_t)(in_BX + 0x30) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  return 0;
}

/** @brief tbc_ipc_op_0b_cdf4_ce0d0 @ c000:e0d0 (phys 0xCE0D0, 0xCE0D0..0xCE157, 136 B) */
uint16_t tbc_ipc_op_0b_cdf4_ce0d0(uint32_t param_1)
{
    char cVar1 = 0;
    uint16_t uVar2 = 0;
    int in_BX = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    (void)param_1;
    (void)cVar1;
    (void)uVar2;
    (void)in_BX;
    (void)iVar3;
    (void)uVar4;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar3 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar3 + 2));
  cVar1 = *(char *)(uintptr_t)(in_BX + 0x27);
  if ((cVar1 == '\0') || (cVar1 == '\x01')) {
    *(uint16_t *)(uintptr_t)(in_BX + 0x2a) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
    uVar2 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(in_BX + 0x2a));
    *(uint16_t *)(uintptr_t)(in_BX + 0x28) = uVar2;
  }
  else if (cVar1 == '\x02') {
    *(uint16_t *)(uintptr_t)(in_BX + 0x28) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  return 0;
}

/** @brief tbc_ipc_op_0d_cdf4_ce158 @ c000:e158 (phys 0xCE158, 0xCE158..0xCE1DF, 136 B) */
uint16_t tbc_ipc_op_0d_cdf4_ce158(uint32_t param_1)
{
    char cVar1 = 0;
    uint16_t uVar2 = 0;
    int in_BX = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    (void)param_1;
    (void)cVar1;
    (void)uVar2;
    (void)in_BX;
    (void)iVar3;
    (void)uVar4;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar3 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar3 + 2));
  cVar1 = *(char *)(uintptr_t)(in_BX + 0x27);
  if ((cVar1 == '\0') || (cVar1 == '\x01')) {
    *(uint16_t *)(uintptr_t)(in_BX + 0x2e) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
    uVar2 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(in_BX + 0x2e));
    *(uint16_t *)(uintptr_t)(in_BX + 0x2c) = uVar2;
  }
  else if (cVar1 == '\x02') {
    *(uint16_t *)(uintptr_t)(in_BX + 0x2c) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  return 0;
}

/** @brief tbc_ipc_op_0c_cdf4_ce1e0 @ c000:e1e0 (phys 0xCE1E0, 0xCE1E0..0xCE296, 183 B) */
uint16_t tbc_ipc_op_0c_cdf4_ce1e0(uint32_t param_1)
{
    int iVar1 = 0;
    char cVar2 = 0;
    int in_BX = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    (void)param_1;
    (void)iVar1;
    (void)cVar2;
    (void)in_BX;
    (void)iVar3;
    (void)uVar4;
    (void)uVar5;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar3 = (int)(uintptr_t)param_1;
  uVar5 = 0xc62a;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar3 + 2));
  if (*(int *)(uintptr_t)(iVar3 + 6) == 0) {
    iVar1 = in_BX + 0x34;
  }
  else {
    if (*(int *)(uintptr_t)(iVar3 + 6) != 1) {
      uVar5 = 0xca77;
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
    }
    iVar1 = in_BX + 0x40;
  }
  cVar2 = *(char *)(uintptr_t)(in_BX + 0x27);
  if ((cVar2 == '\0') || (cVar2 == '\x01')) {
    *(uint16_t *)(uintptr_t)(iVar1 + 6) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
    uVar5 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(iVar1 + 6));
    *(uint16_t *)(uintptr_t)(iVar1 + 4) = uVar5;
  }
  else if (cVar2 == '\x02') {
    *(uint16_t *)(uintptr_t)(iVar1 + 4) = *(uint16_t *)(uintptr_t)(iVar3 + 4);
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler, uVar5);
  }
  return 0;
}

/** @brief tbc_ipc_op_0e_cdf4_ce297 @ c000:e297 (phys 0xCE297, 0xCE297..0xCE2F5, 95 B) */
uint16_t tbc_ipc_op_0e_cdf4_ce297(uint32_t param_1)
{
    int in_BX = 0;
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)in_BX;
    (void)iVar1;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar1 + 2));
  if (*(int *)(uintptr_t)(iVar1 + 6) == 0) {
    *(uint16_t *)(uintptr_t)(in_BX + 0x34) = *(uint16_t *)(uintptr_t)(iVar1 + 4);
    tbc_call((const void *)tbc_fn_ce382, in_BX,uVar2);
  }
  else {
    if (*(int *)(uintptr_t)(iVar1 + 6) != 1) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
    }
    *(uint16_t *)(uintptr_t)(in_BX + 0x40) = *(uint16_t *)(uintptr_t)(iVar1 + 4);
    tbc_call((const void *)tbc_fn_ce355, in_BX,uVar2);
  }
  return 0;
}

/** @brief tbc_ipc_op_0f_cdf4_ce2f6 @ c000:e2f6 (phys 0xCE2F6, 0xCE2F6..0xCE354, 95 B) */
uint16_t tbc_ipc_op_0f_cdf4_ce2f6(uint32_t param_1)
{
    int in_BX = 0;
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)in_BX;
    (void)iVar1;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar1 + 2));
  if (*(int *)(uintptr_t)(iVar1 + 6) == 0) {
    *(uint16_t *)(uintptr_t)(in_BX + 0x36) = *(uint16_t *)(uintptr_t)(iVar1 + 4);
    tbc_call((const void *)tbc_fn_ce382, in_BX,uVar2);
  }
  else {
    if (*(int *)(uintptr_t)(iVar1 + 6) != 1) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
    }
    *(uint16_t *)(uintptr_t)(in_BX + 0x42) = *(uint16_t *)(uintptr_t)(iVar1 + 4);
    tbc_call((const void *)tbc_fn_ce355, in_BX,uVar2);
  }
  return 0;
}

/** @brief tbc_fn_ce355 @ c000:e355 (phys 0xCE355, 0xCE355..0xCE381, 45 B) */
void tbc_fn_ce355(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar1 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 0x46));
  *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 0x44) = uVar1;
  return;
}

/** @brief tbc_fn_ce382 @ c000:e382 (phys 0xCE382, 0xCE382..0xCE3F0, 111 B) */
void tbc_fn_ce382(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  uVar1 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(iVar2 + 0x32));
  *(uint16_t *)(uintptr_t)(iVar2 + 0x30) = uVar1;
  uVar1 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(iVar2 + 0x2a));
  *(uint16_t *)(uintptr_t)(iVar2 + 0x28) = uVar1;
  uVar1 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(iVar2 + 0x2e));
  *(uint16_t *)(uintptr_t)(iVar2 + 0x2c) = uVar1;
  uVar1 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(iVar2 + 0x3a));
  *(uint16_t *)(uintptr_t)(iVar2 + 0x38) = uVar1;
  return;
}

/** @brief tbc_ipc_op_10_cdf4_ce3f1 @ c000:e3f1 (phys 0xCE3F1, 0xCE3F1..0xCE45F, 111 B) */
uint16_t tbc_ipc_op_10_cdf4_ce3f1(uint32_t param_1)
{
    char cVar1 = 0;
    int in_BX = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)cVar1;
    (void)in_BX;
    (void)iVar2;
    (void)uVar3;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar2 + 2));
  if (*(int *)(uintptr_t)(iVar2 + 6) == 0) {
    in_BX = in_BX + 0x34;
  }
  else {
    if (*(int *)(uintptr_t)(iVar2 + 6) != 1) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
    }
    in_BX = in_BX + 0x40;
  }
  cVar1 = (char)*(uint16_t *)(uintptr_t)(iVar2 + 4);
  if (*(char *)(uintptr_t)(in_BX + 8) < '\0') {
    cVar1 = -cVar1;
  }
  *(char *)(uintptr_t)(in_BX + 8) = cVar1;
  return 0;
}

/** @brief tbc_ipc_op_11_cdf4_ce460 @ c000:e460 (phys 0xCE460, 0xCE460..0xCE4E7, 136 B) */
uint16_t tbc_ipc_op_11_cdf4_ce460(uint32_t param_1)
{
    char cVar1 = 0;
    int in_BX = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uStack_10 = 0;
    (void)param_1;
    (void)cVar1;
    (void)in_BX;
    (void)iVar2;
    (void)uVar3;
    (void)uStack_10;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar2 + 2));
  if (*(int *)(uintptr_t)(iVar2 + 6) == 0) {
    uStack_10 = in_BX + 0x34;
  }
  else {
    if (*(int *)(uintptr_t)(iVar2 + 6) != 1) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
    }
    uStack_10 = in_BX + 0x40;
  }
  if (*(char *)(uintptr_t)(uStack_10 + 8) < '\0') {
    cVar1 = -*(char *)(uintptr_t)(uStack_10 + 8);
  }
  else {
    cVar1 = *(char *)(uintptr_t)(uStack_10 + 8);
  }
  if (*(int *)(uintptr_t)(iVar2 + 4) == -1) {
    cVar1 = -cVar1;
  }
  *(char *)(uintptr_t)(uStack_10 + 8) = cVar1;
  return 0;
}

/** @brief tbc_ipc_op_12_cdf4_ce4e8 @ c000:e4e8 (phys 0xCE4E8, 0xCE4E8..0xCE538, 81 B) */
uint16_t tbc_ipc_op_12_cdf4_ce4e8(uint32_t param_1)
{
    int in_BX = 0;
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)in_BX;
    (void)iVar1;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)(iVar1 + 2));
  if (*(int *)(uintptr_t)(iVar1 + 6) == 0) {
    *(uint8_t *)(uintptr_t)(in_BX + 0x3d) = *(uint8_t *)(uintptr_t)(iVar1 + 4);
  }
  else {
    if (*(int *)(uintptr_t)(iVar1 + 6) != 1) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
    }
    *(uint8_t *)(uintptr_t)(in_BX + 0x49) = *(uint8_t *)(uintptr_t)(iVar1 + 4);
  }
  return 0;
}

/** @brief tbc_ipc_op_13_cdf4_ce539 @ c000:e539 (phys 0xCE539, 0xCE539..0xCE559, 33 B) */
uint16_t tbc_ipc_op_13_cdf4_ce539(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int in_BX = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)uVar1;
    (void)in_BX;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar1 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4);
  tbc_call((const void *)tbc_fn_c6345, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  *(uint16_t *)(uintptr_t)(in_BX + 0x3e) = uVar1;
  return 3;
}

/** @brief tbc_ipc_op_14_cdf4_ce55a @ c000:e55a (phys 0xCE55A, 0xCE55A..0xCE59B, 66 B) */
uint16_t tbc_ipc_op_14_cdf4_ce55a(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int in_BX = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)uVar1;
    (void)in_BX;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar1 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  tbc_call((const void *)tbc_fn_c62ac, uVar1);
  tbc_call((const void *)tbc_fn_c68a3, in_BX + 0x26,uVar2);
  *(uint16_t *)(uintptr_t)(in_BX + 0x3e) = uVar1;
  return 3;
}

/** @brief tbc_ipc_op_08_ce59_ce59d @ ce59:000d (phys 0xCE59D, 0xCE59D..0xCE60A, 110 B) */
uint16_t tbc_ipc_op_08_ce59_ce59d(uint16_t param_1,uint32_t param_2)
{
    int iVar1 = 0;
    int iVar2 = 0;
    char * in_BX = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)iVar2;
    (void)in_BX;
    (void)uVar3;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_2 + 2);
  tbc_call((const void *)tbc_fn_c62ac, iVar1);
  if (in_BX[0x27] != '\x01') {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  iVar2 = tbc_call((const void *)tbc_fn_ce71c, iVar1);
  if ((iVar2 == 0) && (*(int *)(uintptr_t)((int)(uintptr_t)param_2 + 4) == 0x10)) {
    if (*(int *)(uintptr_t)(in_BX + 0x3e) != iVar1) {
      tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(in_BX + 0x3e));
      if ((*in_BX == '\0') || (*in_BX == '\x01')) {
        tbc_call((const void *)tbc_fn_ce71c, 0xfff3);
      }
    }
  }
  return 9;
}

/** @brief tbc_fn_ce60b @ c9f8:468b (phys 0xCE60B, 0xCE60B..0xCE62E, 36 B) */
uint16_t tbc_fn_ce60b(void)
{
    int in_DX = 0;
    (void)in_DX;
  if (in_DX == 1) {
    tbc_call((const void *)tbc_fn_ce71c, 0xfff3);
  }
  return 9;
}

/** @brief tbc_ipc_op_1b_ce59_ce62f @ c000:e62f (phys 0xCE62F, 0xCE62F..0xCE71B, 237 B) */
uint16_t tbc_ipc_op_1b_ce59_ce62f(uint32_t param_1)
{
    char cVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    char * in_BX = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)cVar1;
    (void)iVar2;
    (void)uVar3;
    (void)in_BX;
    (void)uVar4;
    (void)unaff_DS;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar3 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  tbc_call((const void *)tbc_fn_c62ac, uVar3);
  if (((*in_BX != '\0') || (in_BX[9] != '\x01')) || (in_BX[0x15] != '\0')) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  if (in_BX[0x14] == '\0') {
    iVar2 = tbc_call((const void *)tbc_fn_ce71c, uVar3);
    if (iVar2 != 0) {
      (in_BX + 0x20)[0] = -3;
      (in_BX + 0x20)[1] = -1;
      return 9;
    }
  }
  else {
    tbc_call((const void *)tbc_fn_ca6e9);
  }
  cVar1 = in_BX[2];
  tbc_call((const void *)tbc_fn_d40c5, cVar1);
  tbc_call((const void *)tbc_fn_c9e33, cVar1);
  tbc_call((const void *)tbc_fn_c7913, 0xb43c,unaff_DS);
  iVar2 = tbc_call((const void *)tbc_fn_c7935, 0);
  if (iVar2 == 0) {
    uVar3 = tbc_call((const void *)tbc_fn_d3efb, cVar1);
    *(uint16_t *)(uintptr_t)(in_BX + 0x20) = uVar3;
    tbc_call((const void *)tbc_fn_d4028, cVar1);
    tbc_call((const void *)tbc_fn_c6d2b, in_BX,uVar4);
  }
  else {
    (in_BX + 0x20)[0] = -3;
    (in_BX + 0x20)[1] = -1;
    tbc_call((const void *)tbc_fn_d4028, cVar1);
  }
  return 9;
}

/** @brief tbc_fn_ce71c @ c000:e71c (phys 0xCE71C, 0xCE71C..0xCE823, 264 B) */
uint16_t tbc_fn_ce71c(int param_1,uint32_t param_2,uint32_t param_3,int param_4)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SI = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_c = 0;
    uint16_t local_a [4] = {0};
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_SI;
    (void)unaff_CS;
    (void)unaff_DS;
    (void)local_c;
    (void)local_a;
  if (param_1 != -0xd) {
    unaff_CS = 0xca06;
    tbc_call((const void *)tbc_fn_ca6e9);
  }
  if (param_4 == 0) {
    unaff_SI = 0;
  }
  else if (param_4 == 1) {
    unaff_SI = 1;
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
  }
  tbc_call((const void *)tbc_fn_c70f7, unaff_SI);
  uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2);
  tbc_call((const void *)tbc_fn_d3f4b, uVar3);
  tbc_call((const void *)tbc_fn_c9e33, uVar3);
  tbc_call((const void *)tbc_fn_c7913, 0xb446,unaff_DS);
  iVar1 = tbc_call((const void *)tbc_fn_c7935, 0);
  if (iVar1 == 0) {
    (*(tbc_fn_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(0xc0c))(0xc774,uVar3,0,*(uint16_t *)(uintptr_t)(0xb408),local_a);
    tbc_call((const void *)tbc_fn_d4028, uVar3);
    if (param_1 == -0xd) {
      uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
      iVar1 = (int)(uintptr_t)param_3;
      *(uint16_t *)(uintptr_t)(iVar1 + 0x40) = local_a[0];
      *(uint16_t *)(uintptr_t)(iVar1 + 0x42) = local_c;
      tbc_call((const void *)tbc_fn_ce355, iVar1,uVar2);
    }
    else {
      tbc_call((const void *)tbc_fn_c6bee, param_1);
    }
    uVar2 = 0;
  }
  else {
    tbc_call((const void *)tbc_fn_d4028, uVar3);
    uVar2 = 1;
  }
  return uVar2;
}

/** @brief tbc_ipc_op_1c_ce82_ce825 @ ce82:0005 (phys 0xCE825, 0xCE825..0xCE8BB, 151 B) */
uint16_t tbc_ipc_op_1c_ce82_ce825(uint16_t param_1,uint32_t param_2)
{
    int iVar1 = 0;
    char * pcVar2 = 0;
    char * in_BX = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    char * pcVar6 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)pcVar2;
    (void)in_BX;
    (void)iVar3;
    (void)uVar4;
    (void)uVar5;
    (void)pcVar6;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar3 = (int)(uintptr_t)param_2;
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar3 + 2));
  pcVar6 = (char *)CONCAT22(uVar4,in_BX);
  if (*in_BX != '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a,in_BX,uVar4);
  }
  uVar5 = 0xc721;
  iVar1 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(iVar3 + 4),*(uint16_t *)(uintptr_t)(iVar3 + 6),
                        *(uint16_t *)(uintptr_t)(iVar3 + 8));
  if (iVar1 < 0) {
    uVar5 = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc721);
  }
  if (*(int *)(uintptr_t)(iVar3 + 10) != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, uVar5);
  }
  pcVar2 = (char *)(uintptr_t)(pcVar6);
  uVar4 = tbc_call((const void *)tbc_ic86_memcpy_lower, iVar3 + 4,uVar4,pcVar2 + 10,(int)(uintptr_t)((uint32_t)(uintptr_t)pcVar6 >> 0x10),6);
  tbc_call((const void *)tbc_fn_c6cba, pcVar2 + 10,uVar4);
  return 0;
}

/** @brief tbc_ipc_op_48_ce82_ce8bc @ c000:e8bc (phys 0xCE8BC, 0xCE8BC..0xCE921, 102 B) */
uint16_t tbc_ipc_op_48_ce82_ce8bc(uint32_t param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)uVar3;
    (void)uVar4;
    (void)unaff_DS;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  uVar4 = 0xc721;
  iVar1 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(iVar2 + 2),*(uint16_t *)(uintptr_t)(iVar2 + 4),
                        *(uint16_t *)(uintptr_t)(iVar2 + 6));
  if (iVar1 < 0) {
    uVar4 = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc721);
  }
  if (*(int *)(uintptr_t)(iVar2 + 8) != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, uVar4);
  }
  tbc_call((const void *)tbc_ic86_memcpy_lower, iVar2 + 2,uVar3,0xb43c,unaff_DS,6);
  tbc_call((const void *)tbc_fn_c6cba, 0xb43c,unaff_DS);
  return 1;
}

/** @brief tbc_ipc_op_46_ce82_ce922 @ c000:e922 (phys 0xCE922, 0xCE922..0xCE975, 84 B) */
uint16_t tbc_ipc_op_46_ce82_ce922(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  if (*(int *)(uintptr_t)(iVar2 + 10) != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  uVar1 = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(iVar2 + 2) != 0);
  tbc_call((const void *)tbc_ic86_memcpy_lower, iVar2 + 4,uVar3,uVar1 * 6 + -0x4bf4,unaff_DS,6);
  tbc_call((const void *)tbc_fn_ce9d8, uVar1);
  return 0x10;
}

/** @brief tbc_ipc_op_47_ce82_ce976 @ c000:e976 (phys 0xCE976, 0xCE976..0xCE9D7, 98 B) */
uint16_t tbc_ipc_op_47_ce82_ce976(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  if (*(int *)(uintptr_t)(iVar2 + 0xc) != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  uVar1 = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(iVar2 + 2) != 0);
  tbc_call((const void *)tbc_ic86_memcpy_lower, iVar2 + 6,uVar3,uVar1 * 6 + -0x4bf4,unaff_DS,6);
  *(uint16_t *)(uintptr_t)(uVar1 * 2 + -0x4bfc) = *(uint16_t *)(uintptr_t)(iVar2 + 4);
  tbc_call((const void *)tbc_fn_ce9d8, uVar1);
  return 0x10;
}

/** @brief tbc_fn_ce9d8 @ c000:e9d8 (phys 0xCE9D8, 0xCE9D8..0xCEA28, 81 B) */
void tbc_fn_ce9d8(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_c743b, param_1 * 6 + -0x4bdc,unaff_DS);
  if (param_1 == 1) {
    tbc_call((const void *)tbc_fn_c6cba, 0xb43c,unaff_DS);
  }
  else {
    tbc_call((const void *)tbc_fn_cea29);
  }
  return;
}

/** @brief tbc_fn_cea29 @ c000:ea29 (phys 0xCEA29, 0xCEA29..0xCEAA1, 121 B) */
void tbc_fn_cea29(void)
{
    char * in_BX = 0;
    uint16_t uVar1 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    char * pcStack_c = 0;
    char * _pcStack_c = 0;
    (void)in_BX;
    (void)uVar1;
    (void)unaff_ES;
    (void)uVar2;
    (void)unaff_DS;
    (void)pcStack_c;
    (void)_pcStack_c;
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(0xb6a6));
  _pcStack_c = (char *)CONCAT22(unaff_ES,in_BX);
  for (uVar1 = *(uint16_t *)(uintptr_t)(0xb6a6); -1 < (int)(uintptr_t)uVar1; uVar1 = uVar1 - 1) {
    uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_c >> 0x10);
    if (*_pcStack_c == '\0') {
      tbc_call((const void *)tbc_fn_c6cba, (char *)(uintptr_t)(_pcStack_c) + 10,uVar2);
    }
    if ((uVar1 & 0xf) == 0) {
      if (0 < (int)(uintptr_t)uVar1) {
        tbc_call((const void *)tbc_fn_c62ac, uVar1 - 1);
        _pcStack_c = (char *)CONCAT22(uVar2,in_BX);
      }
    }
    else {
      _pcStack_c = (char *)CONCAT22(uVar2,(char *)(uintptr_t)(_pcStack_c) + -100);
    }
  }
  return;
}

/** @brief tbc_ipc_op_23_ceaa_ceaa3 @ ceaa:0003 (phys 0xCEAA3, 0xCEAA3..0xCEAA9, 7 B) */
uint16_t tbc_ipc_op_23_ceaa_ceaa3(uint16_t param_1,uint32_t param_2)
{
    (void)param_1;
    (void)param_2;
  tbc_call((const void *)tbc_fn_d41c9, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  return 0;
}

/** @brief tbc_fn_ceaaa @ cb01:3a9a (phys 0xCEAAA, 0xCEAAA..0xCEABF, 22 B) */
uint16_t tbc_fn_ceaaa(void)
{
    int unaff_DI = 0;
    uint16_t unaff_ES = 0;
    (void)unaff_DI;
    (void)unaff_ES;
  tbc_call((const void *)tbc_fn_d41c9, *(uint16_t *)(uintptr_t)(unaff_DI + 2));
  return 0;
}

/** @brief tbc_ipc_op_6b_ceaa_ceac0 @ c000:eac0 (phys 0xCEAC0, 0xCEAC0..0xCEAFF, 64 B) */
uint16_t tbc_ipc_op_6b_ceaa_ceac0(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_DS;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = (int)(uintptr_t)param_1;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(iVar1 + 2) + 0xb82) = *(uint8_t *)(uintptr_t)(iVar1 + 4);
  tbc_call((const void *)tbc_fn_d41c9, *(uint16_t *)(uintptr_t)(iVar1 + 2));
  return 1;
}

/** @brief tbc_ipc_op_25_ceaa_ceb00 @ c000:eb00 (phys 0xCEB00, 0xCEB00..0xCEB1C, 29 B) */
uint16_t tbc_ipc_op_25_ceaa_ceb00(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d41f0, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_29_ceaa_ceb1d @ c000:eb1d (phys 0xCEB1D, 0xCEB1D..0xCEB39, 29 B) */
uint16_t tbc_ipc_op_29_ceaa_ceb1d(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d4217, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_27_ceaa_ceb3a @ c000:eb3a (phys 0xCEB3A, 0xCEB3A..0xCEB4F, 22 B) */
uint16_t tbc_ipc_op_27_ceaa_ceb3a(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)tbc_fn_cd57f);
  return 1;
}

/** @brief tbc_ipc_op_28_ceaa_ceb50 @ c000:eb50 (phys 0xCEB50, 0xCEB50..0xCEB65, 22 B) */
uint16_t tbc_ipc_op_28_ceaa_ceb50(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xf8) = 1;
  tbc_call((const void *)tbc_fn_cd57f);
  return 1;
}

/** @brief tbc_ipc_op_33_ceaa_ceb66 @ c000:eb66 (phys 0xCEB66, 0xCEB66..0xCEB93, 46 B) */
uint16_t tbc_ipc_op_33_ceaa_ceb66(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_34_ceaa_ceb94 @ c000:eb94 (phys 0xCEB94, 0xCEB94..0xCEBC1, 46 B) */
uint16_t tbc_ipc_op_34_ceaa_ceb94(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_35_ceaa_cebc2 @ c000:ebc2 (phys 0xCEBC2, 0xCEBC2..0xCEBF1, 48 B) */
uint16_t tbc_ipc_op_35_ceaa_cebc2(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_36_ceaa_cebf2 @ c000:ebf2 (phys 0xCEBF2, 0xCEBF2..0xCEC21, 48 B) */
uint16_t tbc_ipc_op_36_ceaa_cebf2(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_37_ceaa_cec22 @ c000:ec22 (phys 0xCEC22, 0xCEC22..0xCEC51, 48 B) */
uint16_t tbc_ipc_op_37_ceaa_cec22(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_38_ceaa_cec52 @ c000:ec52 (phys 0xCEC52, 0xCEC52..0xCEC81, 48 B) */
uint16_t tbc_ipc_op_38_ceaa_cec52(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_39_ceaa_cec82 @ c000:ec82 (phys 0xCEC82, 0xCEC82..0xCECB1, 48 B) */
uint16_t tbc_ipc_op_39_ceaa_cec82(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_3a_ceaa_cecb2 @ c000:ecb2 (phys 0xCECB2, 0xCECB2..0xCECDD, 44 B) */
uint16_t tbc_ipc_op_3a_ceaa_cecb2(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_3b_ceaa_cecde @ c000:ecde (phys 0xCECDE, 0xCECDE..0xCED09, 44 B) */
uint16_t tbc_ipc_op_3b_ceaa_cecde(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_43_ceaa_ced0a @ c000:ed0a (phys 0xCED0A, 0xCED0A..0xCED37, 46 B) */
uint16_t tbc_ipc_op_43_ceaa_ced0a(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_3c_ceaa_ced38 @ c000:ed38 (phys 0xCED38, 0xCED38..0xCED58, 33 B) */
uint16_t tbc_ipc_op_3c_ceaa_ced38(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d423e, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_40_ceaa_ced59 @ c000:ed59 (phys 0xCED59, 0xCED59..0xCED75, 29 B) */
uint16_t tbc_ipc_op_40_ceaa_ced59(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d426b, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return 0;
}

/** @brief tbc_ipc_op_3e_ceaa_ced76 @ c000:ed76 (phys 0xCED76, 0xCED76..0xCED90, 27 B) */
void tbc_ipc_op_3e_ceaa_ced76(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_cedac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return;
}

/** @brief tbc_ipc_op_3f_ceaa_ced91 @ c000:ed91 (phys 0xCED91, 0xCED91..0xCEDAB, 27 B) */
void tbc_ipc_op_3f_ceaa_ced91(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_cedac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return;
}

/** @brief tbc_fn_cedac @ c000:edac (phys 0xCEDAC, 0xCEDAC..0xCEE10, 101 B) */
uint16_t tbc_fn_cedac(int param_1,uint16_t param_2,int param_3)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)unaff_DS;
  if (*(uint8_t *)(uintptr_t)(param_1 + -0x494e) != param_2) {
    *(uint8_t *)(uintptr_t)(param_1 + -0x494e) = (char)param_2;
    *(int *)(uintptr_t)(0xb73a) = *(int *)(uintptr_t)(0xb73a) + param_3;
    tbc_call((const void *)tbc_fn_c9eb8, param_1);
    if (*(int *)(uintptr_t)(0xb73a) == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = 0x2000;
    }
    if (iVar1 != *(int *)(uintptr_t)(0xf6)) {
      *(int *)(uintptr_t)(0xf6) = iVar1;
      tbc_call((const void *)tbc_fn_cd57f, iVar1);
    }
  }
  return 0;
}

/** @brief tbc_ipc_op_24_cee1_cee11 @ cee1:0001 (phys 0xCEE11, 0xCEE11..0xCF06E, 606 B) */
uint16_t tbc_ipc_op_24_cee1_cee11(uint16_t param_1,uint32_t param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    bool bVar4 = 0;
    bool bVar5 = 0;
    int iVar6 = 0;
    int iVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_3a = 0;
    int iStack_36 = 0;
    int iStack_30 = 0;
    int iStack_2e = 0;
    int iStack_2c = 0;
    int iStack_2a = 0;
    uint32_t uStack_20 = 0;
    uint16_t uStack_1c = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)bVar4;
    (void)bVar5;
    (void)iVar6;
    (void)iVar7;
    (void)uVar8;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_3a;
    (void)iStack_36;
    (void)iStack_30;
    (void)iStack_2e;
    (void)iStack_2c;
    (void)iStack_2a;
    (void)uStack_20;
    (void)uStack_1c;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)iStack_a;
  tbc_call((const void *)tbc_fn_ca6e9);
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  uVar3 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 4);
  tbc_call((const void *)tbc_fn_cfea0, 1);
  uVar1 = *(uint16_t *)(uintptr_t)(0xb3fc);
  uVar2 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)tbc_fn_cd57f);
  uStack_10 = 0xc;
  uStack_c = uVar3;
  tbc_call((const void *)tbc_fn_cffe3, 0x400);
  uStack_20 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  uStack_1c = 0;
  tbc_call((const void *)tbc_fn_c6cba, &uStack_20,unaff_SS);
  iVar6 = tbc_call((const void *)tbc_fn_d001e, uVar3);
  if (iVar6 == 0) {
    iStack_36 = *(int *)(uintptr_t)(0xbc1e);
    iStack_30 = tbc_call((const void *)tbc_fn_cf06f, &uStack_20,unaff_SS);
    iStack_2c = 0xff;
    iStack_2e = 0;
    bVar4 = false;
    bVar5 = false;
    iStack_2a = 0xe;
    do {
      if ((iStack_2c - iStack_2e < 2) || ((bVar4 && (bVar5)))) {
        iStack_a = iStack_36;
        tbc_call((const void *)tbc_fn_d41c9, uVar3);
        goto LAB_c000_f028;
      }
      iStack_3a = iStack_36 + iStack_2c >> 1;
      if (iStack_3a == iStack_36) {
        if (iStack_36 == iStack_2c) break;
        iStack_3a = iStack_2c;
        bVar4 = true;
      }
      iVar6 = iStack_3a;
      tbc_call((const void *)tbc_fn_d41c9, uVar3);
      iVar7 = tbc_call((const void *)tbc_fn_cf06f, &uStack_20,unaff_SS);
      if (iStack_30 < iVar7) {
        iStack_2e = iStack_36;
        iStack_36 = iStack_3a;
        iStack_30 = iVar7;
      }
      else {
        iStack_3a = iStack_36 + iStack_2e + 1 >> 1;
        if (iStack_3a == iStack_36) {
          if (iStack_36 == iStack_2e) break;
          iStack_3a = iStack_2e;
          bVar5 = true;
        }
        tbc_call((const void *)tbc_fn_d41c9, uVar3);
        iVar7 = tbc_call((const void *)tbc_fn_cf06f, &uStack_20,unaff_SS);
        if (iStack_30 < iVar7) {
          iStack_2c = iStack_36;
          iStack_36 = iStack_3a;
          iStack_30 = iVar7;
        }
        else {
          iStack_2c = iVar6;
          iStack_2e = iStack_3a;
        }
      }
      iStack_2a = iStack_2a + -1;
    } while (iStack_2a != 0);
  }
  tbc_call((const void *)tbc_fn_d41c9, uVar3);
  uStack_e = 0;
LAB_c000_f028:
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  tbc_call((const void *)tbc_fn_cff65, 1);
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar1;
  *(uint16_t *)(uintptr_t)(0xf8) = uVar2;
  tbc_call((const void *)tbc_fn_cd57f);
  return 9;
}

/** @brief tbc_fn_cf06f @ c000:f06f (phys 0xCF06F, 0xCF06F..0xCF0DC, 110 B) */
void tbc_fn_cf06f(uint32_t param_1,uint16_t param_2,uint32_t param_3)
{
    int iVar1 = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)uStack_a;
  uStack_a = 0;
  while( true ) {
    tbc_call((const void *)tbc_fn_d3f4b, param_2);
    tbc_call((const void *)tbc_fn_c9e33, param_2);
    tbc_call((const void *)tbc_fn_c774a, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
    iVar1 = tbc_call((const void *)tbc_fn_c7935, 0);
    if (iVar1 == 0) break;
    uStack_a = uStack_a + 1;
    if (5 < uStack_a) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc774);
    }
    tbc_call((const void *)tbc_fn_d4045);
  }
  tbc_call((const void *)tbc_fn_c6a04, (int)(uintptr_t)param_3,(int)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10));
  return;
}

/** @brief tbc_ipc_op_2a_cee1_cf0dd @ cee1:02cd (phys 0xCF0DD, 0xCF0DD..0xCF199, 189 B) */
uint16_t tbc_ipc_op_2a_cee1_cf0dd(uint16_t param_1,uint32_t param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    uint8_t auStack_52 [4] = {0};
    int iStack_4e = 0;
    int iStack_4c = 0;
    int iStack_4a = 0;
    int iStack_48 = 0;
    int iStack_46 = 0;
    int iStack_44 = 0;
    int iStack_42 = 0;
    uint16_t uStack_40 = 0;
    uint16_t uStack_3e = 0;
    int iStack_3c = 0;
    int iStack_3a = 0;
    int iStack_38 = 0;
    int iStack_36 = 0;
    int iStack_34 = 0;
    int iStack_32 = 0;
    int iStack_30 = 0;
    int iStack_2e = 0;
    int iStack_2c = 0;
    int iStack_2a = 0;
    int iStack_28 = 0;
    uint16_t uStack_26 = 0;
    int iStack_24 = 0;
    uint16_t uStack_22 = 0;
    uint32_t uStack_20 = 0;
    uint16_t uStack_1c = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
    (void)auStack_52;
    (void)iStack_4e;
    (void)iStack_4c;
    (void)iStack_4a;
    (void)iStack_48;
    (void)iStack_46;
    (void)iStack_44;
    (void)iStack_42;
    (void)uStack_40;
    (void)uStack_3e;
    (void)iStack_3c;
    (void)iStack_3a;
    (void)iStack_38;
    (void)iStack_36;
    (void)iStack_34;
    (void)iStack_32;
    (void)iStack_30;
    (void)iStack_2e;
    (void)iStack_2c;
    (void)iStack_2a;
    (void)iStack_28;
    (void)uStack_26;
    (void)iStack_24;
    (void)uStack_22;
    (void)uStack_20;
    (void)uStack_1c;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)iStack_a;
  tbc_call((const void *)tbc_fn_ca6e9);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  uVar1 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 4);
  tbc_call((const void *)tbc_fn_cfea0, 0);
  iStack_4e = 0;
  if (((*(uint16_t *)(uintptr_t)(uVar1 * 2 + 0x1f6) & 0x110) == 0x110) && (*(char *)(uintptr_t)(uVar1 + 0xb82) == '\0')) {
    iStack_4e = 1;
    tbc_call((const void *)tbc_ipc_op_6b_ceaa_ceac0, auStack_52,unaff_SS);
  }
  tbc_call((const void *)tbc_fn_d3f72, uVar1);
  uStack_3e = *(uint16_t *)(uintptr_t)(0xb3fc);
  uStack_40 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  uVar5 = *(uint32_t *)(uintptr_t)((uVar1 & 0xfffc) + 0xb9c6);
  uStack_22 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  iStack_24 = (int)(uintptr_t)uVar5;
  iStack_28 = iStack_24 + 3;
  uStack_10 = 0xe;
  uStack_c = uVar1;
  uStack_26 = uStack_22;
  iVar2 = tbc_call((const void *)tbc_fn_d001e, uVar1);
  if (iVar2 == 0) {
    iStack_3a = *(int *)(uintptr_t)(0xbc20);
    *(uint16_t *)(uintptr_t)(0xf8) = 0;
    tbc_call((const void *)tbc_fn_cd57f);
    tbc_call((const void *)tbc_fn_cffe3, 0x400);
    uStack_20 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
    uStack_1c = 0;
    tbc_call((const void *)tbc_fn_c6cba, &uStack_20,unaff_SS);
    tbc_call((const void *)tbc_fn_cf5a0, &uStack_20,unaff_SS);
    tbc_call((const void *)tbc_fn_cc71a, uVar1);
    *(int *)(uintptr_t)(0xb7e) = -(iStack_44 + iStack_42 >> 1);
    *(int *)(uintptr_t)(0xb80) = (iStack_44 - iStack_42) / 0x18;
    if ((*(int *)(uintptr_t)(0xb80) < 0x100) && (1 < *(int *)(uintptr_t)(0xb80))) {
      tbc_call((const void *)tbc_fn_d3f72, uVar1);
      tbc_call((const void *)tbc_fn_d3fc0, uVar1);
      *(uint16_t *)(uintptr_t)(0xf8) = 0;
      tbc_call((const void *)tbc_fn_cd57f);
      tbc_call((const void *)tbc_fn_cffe3, 0x400);
      uVar5 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
      uStack_1c = 0;
      uStack_20 = uVar5;
      tbc_call((const void *)tbc_fn_c6cba, &uStack_20,unaff_SS);
      tbc_call((const void *)tbc_fn_cf5a0, &uStack_20,unaff_SS);
      tbc_call((const void *)tbc_fn_cf648, iStack_28,uStack_26);
      iStack_46 = iStack_42 + iStack_44 >> 1;
      tbc_call((const void *)tbc_fn_cffe3, 0x400);
      TBC_LO16(uStack_20) = 0x2d00;
      TBC_HI16(uStack_20) = 0x131;
      uStack_1c = 0;
      tbc_call((const void *)tbc_fn_c6cba, &uStack_20,unaff_SS);
      tbc_call((const void *)tbc_fn_cf5a0, &uStack_20,unaff_SS);
      tbc_call((const void *)tbc_fn_cf648, iStack_28,uStack_26);
      iStack_48 = iStack_42 + iStack_44 >> 1;
      iStack_2c = iStack_48 - iStack_46;
      if (0x3b < iStack_2c) {
        tbc_call((const void *)tbc_fn_cffe3, 0x400);
        TBC_LO16(uStack_20) = 0x2d00;
        TBC_HI16(uStack_20) = 0x131;
        uStack_1c = 0;
        tbc_call((const void *)tbc_fn_c6cba, &uStack_20,unaff_SS);
        iStack_2e = 0xe;
        *(uint16_t *)(uintptr_t)(0xf8) = 1;
        tbc_call((const void *)tbc_fn_cd57f);
        iStack_34 = tbc_call((const void *)tbc_fn_cf5fa, &uStack_20,unaff_SS);
        iStack_30 = 0xff;
        iStack_32 = 0;
        iStack_4c = 0;
        iStack_4a = 0;
        do {
          if (((iStack_34 == 0) || (iStack_30 - iStack_32 < 1)) ||
             ((iStack_4c != 0 && (iStack_4a != 0)))) {
LAB_c000_f42e:
            if (0 < iStack_3a) {
              tbc_call((const void *)tbc_fn_d4217, uVar1);
              iStack_34 = tbc_call((const void *)tbc_fn_cf5fa, &uStack_20,unaff_SS);
              tbc_call((const void *)tbc_fn_d4217, uVar1);
              iStack_38 = tbc_call((const void *)tbc_fn_cf5fa, &uStack_20,unaff_SS);
              if (iStack_38 <= iStack_34 + 2) {
                iStack_3a = iStack_3a + -1;
              }
            }
            uVar5 = tbc_call((const void *)tbc_fn_c0daa, 100,0);
            iStack_2a = tbc_call((const void *)tbc_fn_c739f, uVar5);
            if (iStack_2a < 0xb) {
              uStack_e = 1;
              iStack_a = iStack_3a;
              tbc_call((const void *)tbc_fn_d4217, uVar1);
              goto LAB_c000_f543;
            }
            break;
          }
          iVar2 = iStack_3a + iStack_30 >> 1;
          if (iVar2 == iStack_3a) {
            if (iStack_3a == iStack_30) goto LAB_c000_f42e;
            iStack_4c = 1;
            iVar2 = iStack_30;
          }
          tbc_call((const void *)tbc_fn_d4217, uVar1);
          iStack_36 = tbc_call((const void *)tbc_fn_cf5fa, &uStack_20,unaff_SS);
          if (iStack_36 < iStack_34) {
            iStack_32 = iStack_3a;
            iStack_3a = iVar2;
            iStack_34 = iStack_36;
          }
          else {
            iVar3 = iStack_3a + iStack_32 + 1 >> 1;
            iStack_3c = iVar2;
            if (iVar3 == iStack_3a) {
              if (iStack_3a == iStack_32) goto LAB_c000_f42e;
              iStack_4a = 1;
              iVar3 = iStack_32;
            }
            tbc_call((const void *)tbc_fn_d4217, uVar1);
            iStack_38 = tbc_call((const void *)tbc_fn_cf5fa, &uStack_20,unaff_SS);
            if (iStack_38 < iStack_34) {
              iStack_30 = iStack_3a;
              iStack_3a = iVar3;
              iStack_34 = iStack_38;
            }
            else {
              iStack_30 = iStack_3c;
              iStack_32 = iVar3;
            }
          }
          iStack_2e = iStack_2e + -1;
        } while (iStack_2e != 0);
      }
    }
  }
  tbc_call((const void *)tbc_fn_d4217, uVar1);
  uStack_e = 0;
LAB_c000_f543:
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  if (iStack_4e != 0) {
    iStack_4e = 0;
    tbc_call((const void *)tbc_ipc_op_6b_ceaa_ceac0, auStack_52,unaff_SS);
  }
  tbc_call((const void *)tbc_fn_cff65, 0);
  *(uint16_t *)(uintptr_t)(0xb3fc) = uStack_3e;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uStack_3e;
  *(uint16_t *)(uintptr_t)(0xf8) = uStack_40;
  tbc_call((const void *)tbc_fn_cd57f);
  return 9;
}

/** @brief tbc_fn_cf19a @ cb00:419a (phys 0xCF19A, 0xCF19A..0xCF1A4, 11 B) */
uint16_t tbc_fn_cf19a(void)
{
    uint16_t uVar1 = 0;
    int unaff_BP = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)unaff_BP;
    (void)unaff_SS;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) = 0;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + 6) + 2));
  if (*(int *)(uintptr_t)(unaff_BP + -0x4c) != 0) {
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x4c) = 0;
    tbc_call((const void *)tbc_ipc_op_6b_ceaa_ceac0, unaff_BP + -0x50);
  }
  tbc_call((const void *)tbc_fn_cff65, 0);
  uVar1 = *(uint16_t *)(uintptr_t)(unaff_BP + -0x3c);
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar1;
  *(uint16_t *)(uintptr_t)(0xf8) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x3e);
  tbc_call((const void *)tbc_fn_cd57f);
  return 9;
}

/** @brief tbc_fn_cf3d9 @ c7cd:7709 (phys 0xCF3D9, 0xCF3B9..0xCF59F, 487 B) */
uint16_t tbc_fn_cf3d9(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int unaff_BP = 0;
    uint16_t unaff_SI = 0;
    int unaff_DI = 0;
    int iVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar4 = 0;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_BP;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)iVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar4;
  do {
    iVar3 = unaff_DI + *(int *)(uintptr_t)(unaff_BP + -0x2e) >> 1;
    if (iVar3 == *(int *)(uintptr_t)(unaff_BP + -0x38)) {
      iVar3 = *(int *)(uintptr_t)(unaff_BP + -0x2e);
      if (*(int *)(uintptr_t)(unaff_BP + -0x38) == iVar3) goto LAB_c000_f4a5;
      *(uint16_t *)(uintptr_t)(unaff_BP + -0x4a) = 1;
    }
    tbc_call((const void *)tbc_fn_d4217, unaff_SI);
    iVar1 = tbc_call((const void *)tbc_fn_cf5fa, unaff_BP + -0x1e,unaff_SS);
    *(int *)(uintptr_t)(unaff_BP + -0x34) = iVar1;
    if (iVar1 < *(int *)(uintptr_t)(unaff_BP + -0x32)) {
      *(uint16_t *)(uintptr_t)(unaff_BP + -0x30) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x38);
      *(int *)(uintptr_t)(unaff_BP + -0x38) = iVar3;
      *(int *)(uintptr_t)(unaff_BP + -0x32) = iVar1;
    }
    else {
      *(int *)(uintptr_t)(unaff_BP + -0x3a) = iVar3;
      iVar3 = *(int *)(uintptr_t)(unaff_BP + -0x38) + *(int *)(uintptr_t)(unaff_BP + -0x30) + 1 >> 1;
      if (iVar3 == *(int *)(uintptr_t)(unaff_BP + -0x38)) {
        iVar3 = *(int *)(uintptr_t)(unaff_BP + -0x30);
        if (*(int *)(uintptr_t)(unaff_BP + -0x38) == iVar3) {
LAB_c000_f4a5:
          if (0 < *(int *)(uintptr_t)(unaff_BP + -0x38)) {
            tbc_call((const void *)tbc_fn_d4217, unaff_SI);
            uVar2 = tbc_call((const void *)tbc_fn_cf5fa, unaff_BP + -0x1e,unaff_SS);
            *(uint16_t *)(uintptr_t)(unaff_BP + -0x32) = uVar2;
            tbc_call((const void *)tbc_fn_d4217, unaff_SI);
            iVar3 = tbc_call((const void *)tbc_fn_cf5fa, unaff_BP + -0x1e,unaff_SS);
            *(int *)(uintptr_t)(unaff_BP + -0x36) = iVar3;
            if (iVar3 <= *(int *)(uintptr_t)(unaff_BP + -0x32) + 2) {
              *(int *)(uintptr_t)(unaff_BP + -0x38) = *(int *)(uintptr_t)(unaff_BP + -0x38) + -1;
            }
          }
          uVar4 = tbc_call((const void *)tbc_fn_c0daa, 100,0);
          iVar3 = tbc_call((const void *)tbc_fn_c739f, uVar4);
          *(int *)(uintptr_t)(unaff_BP + -0x28) = iVar3;
          if (iVar3 < 0xb) {
            *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) = 1;
            *(uint16_t *)(uintptr_t)(unaff_BP + -8) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x38);
            tbc_call((const void *)tbc_fn_d4217, unaff_SI);
          }
          else {
LAB_c000_f18d:
            tbc_call((const void *)tbc_fn_d4217, unaff_SI);
            *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) = 0;
          }
          tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + 6) + 2));
          if (*(int *)(uintptr_t)(unaff_BP + -0x4c) != 0) {
            *(uint16_t *)(uintptr_t)(unaff_BP + -0x4c) = 0;
            tbc_call((const void *)tbc_ipc_op_6b_ceaa_ceac0, unaff_BP + -0x50,unaff_SS);
          }
          tbc_call((const void *)tbc_fn_cff65, 0);
          uVar2 = *(uint16_t *)(uintptr_t)(unaff_BP + -0x3c);
          *(uint16_t *)(uintptr_t)(0xb3fc) = uVar2;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar2;
          *(uint16_t *)(uintptr_t)(0xf8) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x3e);
          tbc_call((const void *)tbc_fn_cd57f);
          return 9;
        }
        *(uint16_t *)(uintptr_t)(unaff_BP + -0x48) = 1;
      }
      tbc_call((const void *)tbc_fn_d4217, unaff_SI);
      iVar1 = tbc_call((const void *)tbc_fn_cf5fa, unaff_BP + -0x1e,unaff_SS);
      *(int *)(uintptr_t)(unaff_BP + -0x36) = iVar1;
      if (iVar1 < *(int *)(uintptr_t)(unaff_BP + -0x32)) {
        *(uint16_t *)(uintptr_t)(unaff_BP + -0x2e) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x38);
        *(int *)(uintptr_t)(unaff_BP + -0x38) = iVar3;
        *(int *)(uintptr_t)(unaff_BP + -0x32) = iVar1;
      }
      else {
        *(uint16_t *)(uintptr_t)(unaff_BP + -0x2e) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x3a);
        *(int *)(uintptr_t)(unaff_BP + -0x30) = iVar3;
      }
    }
    *(int *)(uintptr_t)(unaff_BP + -0x2c) = *(int *)(uintptr_t)(unaff_BP + -0x2c) + -1;
    if (*(int *)(uintptr_t)(unaff_BP + -0x2c) == 0) goto LAB_c000_f18d;
    if (((*(int *)(uintptr_t)(unaff_BP + -0x32) == 0) ||
        (*(int *)(uintptr_t)(unaff_BP + -0x2e) - *(int *)(uintptr_t)(unaff_BP + -0x30) < 1)) ||
       ((*(int *)(uintptr_t)(unaff_BP + -0x4a) != 0 && (*(int *)(uintptr_t)(unaff_BP + -0x48) != 0)))) goto LAB_c000_f4a5;
    unaff_DI = *(int *)(uintptr_t)(unaff_BP + -0x38);
  } while( true );
}

/** @brief tbc_fn_cf5a0 @ c000:f5a0 (phys 0xCF5A0, 0xCF5A0..0xCF5F9, 90 B) */
void tbc_fn_cf5a0(uint32_t param_1,uint16_t param_2)
{
    int iVar1 = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)uStack_a;
  uStack_a = 0;
  while( true ) {
    tbc_call((const void *)tbc_fn_d3f4b, param_2);
    tbc_call((const void *)tbc_fn_c9e33, param_2);
    tbc_call((const void *)tbc_fn_c774a, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
    iVar1 = tbc_call((const void *)tbc_fn_c7935, 0);
    if (iVar1 == 0) break;
    uStack_a = uStack_a + 1;
    if (5 < uStack_a) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc774);
    }
    tbc_call((const void *)tbc_fn_d4045);
  }
  return;
}

/** @brief tbc_fn_cf5fa @ c000:f5fa (phys 0xCF5FA, 0xCF5FA..0xCF647, 78 B) */
int tbc_fn_cf5fa(uint32_t param_1,uint16_t param_2,int param_3,uint32_t param_4)
{
    uint16_t local_c = 0;
    uint16_t local_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)local_c;
    (void)local_a;
  tbc_call((const void *)tbc_fn_cf5a0, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
  tbc_call((const void *)tbc_fn_cf648, (int)(uintptr_t)param_4,(int)(uintptr_t)((uint32_t)(uintptr_t)param_4 >> 0x10));
  param_3 = param_3 - (local_a - local_c);
  if (param_3 < 0) {
    param_3 = -param_3;
  }
  return param_3;
}

/** @brief tbc_fn_cf648 @ c000:f648 (phys 0xCF648, 0xCF648..0xCF742, 193 B) */
void tbc_fn_cf648(uint16_t param_1,uint16_t param_2,uint16_t *param_3,uint16_t *param_4)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
  for (iVar2 = 1; iVar2 < 0x201; iVar2 = iVar2 + 1) {
  }
  tbc_call((const void *)tbc_fn_c0f10, 3,0);
  tbc_call((const void *)tbc_fn_c0f10, 3,0);
  uVar1 = tbc_call((const void *)tbc_fn_cc8e1, *(uint16_t *)(uintptr_t)(0xb80));
  *param_3 = uVar1;
  uVar1 = tbc_call((const void *)tbc_fn_cc8e1, *(uint16_t *)(uintptr_t)(0xb80));
  *param_4 = uVar1;
  return;
}

/** @brief tbc_ipc_op_26_cee1_cf743 @ cee1:0933 (phys 0xCF743, 0xCF743..0xCFA07, 709 B) */
uint16_t tbc_ipc_op_26_cee1_cf743(uint16_t param_1,uint32_t param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint32_t uVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    int iVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar9 = 0;
    int iStack_3c = 0;
    int iStack_32 = 0;
    int iStack_2c = 0;
    uint16_t uStack_2a = 0;
    uint16_t uStack_22 = 0;
    uint16_t uStack_20 = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)iVar5;
    (void)uVar6;
    (void)iVar7;
    (void)uVar8;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar9;
    (void)iStack_3c;
    (void)iStack_32;
    (void)iStack_2c;
    (void)uStack_2a;
    (void)uStack_22;
    (void)uStack_20;
    (void)uStack_1e;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  tbc_call((const void *)tbc_fn_ca6e9);
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar7 = (int)(uintptr_t)param_2;
  uVar3 = *(uint16_t *)(uintptr_t)(iVar7 + 4);
  tbc_call((const void *)tbc_fn_cfea0, 0);
  uVar1 = *(uint16_t *)(uintptr_t)(0xb3fc);
  uVar2 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)tbc_fn_cd57f);
  if ((*(uint16_t *)(uintptr_t)(uVar3 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)tbc_fn_c95a7, 0xcd00,iVar7,uVar8);
    tbc_call((const void *)tbc_fn_cff65, 0);
  }
  else {
    uStack_12 = 0xd;
    uStack_e = uVar3;
    tbc_call((const void *)tbc_fn_cffe3, 0x100);
    uStack_22 = 0x2d00;
    uStack_20 = 0x131;
    uStack_1e = 0;
    tbc_call((const void *)tbc_fn_c6cba, &uStack_22,unaff_SS);
    iVar5 = tbc_call((const void *)tbc_fn_d001e, uVar3);
    if (iVar5 == 0) {
      uVar4 = *(uint32_t *)(uintptr_t)((uVar3 & 0xfffc) + 0xb9c6);
      for (iStack_2c = 0; iStack_2c < 2; iStack_2c = iStack_2c + 1) {
        if (iStack_2c == 0) {
          uStack_2a = *(uint16_t *)(uintptr_t)(0xbc22);
        }
        else {
          uStack_2a = *(uint16_t *)(uintptr_t)(0xbc24);
          tbc_call((const void *)tbc_fn_d4338, uVar3);
        }
        for (iStack_32 = 0; iStack_32 < 2; iStack_32 = iStack_32 + 1) {
          tbc_call((const void *)tbc_fn_d3f72, uVar3);
          while( true ) {
            iStack_3c = 0;
            while( true ) {
              tbc_call((const void *)tbc_fn_d3f4b, uVar3);
              tbc_call((const void *)tbc_fn_c9e33, uVar3);
              tbc_call((const void *)tbc_fn_c774a, &uStack_22,unaff_SS);
              iVar5 = tbc_call((const void *)tbc_fn_c7935, 0);
              if (iVar5 == 0) break;
              iStack_3c = iStack_3c + 1;
              if (5 < iStack_3c) {
                tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc774);
              }
              tbc_call((const void *)tbc_fn_d4045);
            }
            iVar5 = tbc_call((const void *)tbc_fn_c6ad0, (int)(uintptr_t)uVar4 + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10));
            if (iVar5 != 0) goto LAB_c000_f804;
            tbc_call((const void *)tbc_fn_cc8e1, *(uint16_t *)(uintptr_t)(iStack_32 * 2 + 0xce));
            uVar9 = tbc_call((const void *)tbc_fn_c0daa, 0xf001,0xffff);
            uVar6 = tbc_call((const void *)tbc_fn_c73b9, uVar9);
            iVar5 = tbc_call((const void *)tbc_fn_d0045, uVar6);
            if (iVar5 == 0) break;
            if (iVar5 == 1) goto LAB_c000_f804;
            tbc_call((const void *)tbc_fn_d41f0, uVar3);
          }
          if (iStack_2c == 0) {
            uStack_c = uStack_2a;
          }
          else {
            uStack_a = uStack_2a;
          }
        }
      }
      uStack_10 = 1;
    }
    else {
LAB_c000_f804:
      tbc_call((const void *)tbc_fn_d4338, uVar3);
      tbc_call((const void *)tbc_fn_d41f0, uVar3);
      tbc_call((const void *)tbc_fn_d4338, uVar3);
      tbc_call((const void *)tbc_fn_d41f0, uVar3);
      uStack_10 = 0;
    }
    tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(iVar7 + 2));
    tbc_call((const void *)tbc_fn_cff65, 1);
  }
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar1;
  *(uint16_t *)(uintptr_t)(0xf8) = uVar2;
  tbc_call((const void *)tbc_fn_cd57f);
  return 9;
}

/** @brief tbc_ipc_op_3d_cee1_cfa08 @ cee1:0bf8 (phys 0xCFA08, 0xCFA08..0xCFD3B, 820 B) */
uint16_t tbc_ipc_op_3d_cee1_cfa08(uint16_t param_1,uint32_t param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    int iVar8 = 0;
    int iVar9 = 0;
    int iVar10 = 0;
    int iVar11 = 0;
    int iVar12 = 0;
    uint16_t uVar13 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar14 = 0;
    int iStack_2e = 0;
    int iStack_2c = 0;
    int iStack_26 = 0;
    uint16_t uStack_22 = 0;
    uint16_t uStack_20 = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    int iStack_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)iVar6;
    (void)uVar7;
    (void)iVar8;
    (void)iVar9;
    (void)iVar10;
    (void)iVar11;
    (void)iVar12;
    (void)uVar13;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar14;
    (void)iStack_2e;
    (void)iStack_2c;
    (void)iStack_26;
    (void)uStack_22;
    (void)uStack_20;
    (void)uStack_1e;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)iStack_c;
    (void)iStack_a;
  tbc_call((const void *)tbc_fn_ca6e9);
  uVar13 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  uVar4 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 4);
  tbc_call((const void *)tbc_fn_cfea0, 0);
  uVar1 = *(uint16_t *)(uintptr_t)(0xf4);
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  uVar2 = *(uint16_t *)(uintptr_t)(0xc8);
  *(uint16_t *)(uintptr_t)(0xc8) = 8;
  uVar3 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)tbc_fn_cd57f);
  uVar14 = *(uint32_t *)(uintptr_t)((uVar4 & 0xfffc) + 0xb9c6);
  uVar5 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar14 + (uVar4 & 3) * 10 + 0x2a10);
  tbc_call((const void *)tbc_fn_cedac, uVar4);
  tbc_call((const void *)tbc_fn_d426b, uVar4);
  uStack_12 = 0x11;
  uStack_e = uVar4;
  iVar6 = tbc_call((const void *)tbc_fn_d001e, uVar4);
  if (iVar6 == 0) {
    uStack_22 = 0xe1c0;
    uStack_20 = 0xe4;
    uStack_1e = 0;
    tbc_call((const void *)tbc_fn_cffe3, 0x100);
    tbc_call((const void *)tbc_fn_c6cba, &uStack_22,unaff_SS);
    for (iStack_2e = 0; iStack_2e < 2; iStack_2e = iStack_2e + 1) {
      iVar6 = *(int *)(uintptr_t)(iStack_2e * 2 + 0xd2);
      tbc_call((const void *)tbc_fn_d426b, uVar4);
      if (iVar6 == 1) {
        iStack_26 = *(int *)(uintptr_t)(0xbc26);
      }
      else {
        iStack_26 = *(int *)(uintptr_t)(0xbc28);
      }
      while( true ) {
        tbc_call((const void *)tbc_fn_d423e, uVar4);
        iStack_2c = tbc_call((const void *)tbc_fn_cfd3c, &uStack_22,unaff_SS);
        if (iStack_2c < 0) goto LAB_c000_fab0;
        iStack_2c = 1000 - iStack_2c;
        uVar14 = tbc_call((const void *)tbc_fn_c0daa, 0xff,0);
        uVar7 = tbc_call((const void *)tbc_fn_c73b9, uVar14);
        iVar10 = tbc_call((const void *)tbc_fn_d0045, uVar7);
        if (iVar10 == 0) break;
        if (iVar10 == 1) goto LAB_c000_fab0;
      }
      if (iStack_2c < 1) {
        iVar10 = -1;
      }
      else {
        iVar10 = 1;
      }
      if (iVar6 == -1) {
        iVar10 = -iVar10;
      }
      do {
        iVar11 = iVar10 + iStack_26;
        if ((*(int *)(uintptr_t)(iStack_2e * 2 + 0xda) < iVar11) || (iVar11 < *(int *)(uintptr_t)(iStack_2e * 2 + 0xd6)))
        break;
        tbc_call((const void *)tbc_fn_d423e, uVar4);
        iVar8 = tbc_call((const void *)tbc_fn_cfd3c, &uStack_22,unaff_SS);
        if (iVar8 < 0) goto LAB_c000_fab0;
        iVar8 = 1000 - iVar8;
        iVar9 = iVar8;
        if (iVar8 < 0) {
          iVar9 = -iVar8;
        }
        iVar12 = iStack_2c;
        if (iStack_2c < 0) {
          iVar12 = -iStack_2c;
        }
        if (iVar12 < iVar9) {
          tbc_call((const void *)tbc_fn_d423e, uVar4);
          break;
        }
        iVar9 = iStack_2c * iVar8;
        iStack_2c = iVar8;
        iStack_26 = iVar11;
      } while (0 < iVar9);
      if (iVar6 == 1) {
        iStack_c = iStack_26;
      }
      else {
        iStack_a = iStack_26;
      }
    }
    uStack_10 = 1;
  }
  else {
LAB_c000_fab0:
    tbc_call((const void *)tbc_fn_d423e, uVar4);
    tbc_call((const void *)tbc_fn_d423e, uVar4);
    uStack_10 = 0;
  }
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  tbc_call((const void *)tbc_fn_cedac, uVar4);
  *(uint16_t *)(uintptr_t)(0xc8) = uVar2;
  *(uint16_t *)(uintptr_t)(0xf4) = uVar1;
  tbc_call((const void *)tbc_fn_cff65, 0);
  if ((uVar5 & 0x200) == 0x200) {
    tbc_call((const void *)tbc_fn_d426b, uVar4);
  }
  else {
    tbc_call((const void *)tbc_fn_d426b, uVar4);
  }
  *(uint16_t *)(uintptr_t)(0xf8) = uVar3;
  tbc_call((const void *)tbc_fn_cd57f);
  return 9;
}

/** @brief tbc_fn_cfd3c @ c000:fd3c (phys 0xCFD3C, 0xCFD3C..0xCFDD8, 157 B) */
int tbc_fn_cfd3c(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t local_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)local_a;
  tbc_call((const void *)tbc_fn_d0258, 0);
  if (local_a < 0x1f41) {
    tbc_call((const void *)tbc_fn_cffe3, 0x100);
    uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    iVar1 = tbc_call((const void *)tbc_fn_cfdd9, (int)(uintptr_t)param_1,uVar2);
    if (iVar1 < 0x1f41) {
      iVar1 = tbc_call((const void *)tbc_fn_cfdd9, (int)(uintptr_t)param_1,uVar2);
      if (iVar1 < 0x1f41) {
        iVar1 = iVar1 - local_a;
        if (iVar1 < 0) {
          iVar1 = -iVar1;
        }
      }
      else {
        iVar1 = -1;
      }
    }
    else {
      iVar1 = -1;
    }
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

/** @brief tbc_fn_cfdd9 @ c000:fdd9 (phys 0xCFDD9, 0xCFDD9..0xCFE9F, 199 B) */
uint16_t tbc_fn_cfdd9(uint32_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_14 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uStack_14;
  tbc_call((const void *)tbc_fn_d3f72, param_2);
  tbc_call((const void *)tbc_fn_d3fc0, param_2);
  uStack_14 = 0;
  while( true ) {
    tbc_call((const void *)tbc_fn_d3f4b, param_2);
    tbc_call((const void *)tbc_fn_c9e33, param_2);
    tbc_call((const void *)tbc_fn_c774a, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
    uVar1 = *(uint32_t *)(uintptr_t)((param_2 & 0xfffc) + 0xb9c6);
    iVar2 = tbc_call((const void *)tbc_fn_c7935, 0);
    if (iVar2 == 0) break;
    uStack_14 = uStack_14 + 1;
    if (5 < uStack_14) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc774);
    }
    tbc_call((const void *)tbc_fn_d4045);
  }
  iVar2 = tbc_call((const void *)tbc_fn_c6ad0, (int)(uintptr_t)uVar1 + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10));
  if (iVar2 == 0) {
    uVar3 = tbc_call((const void *)tbc_fn_cc8e1, param_4);
  }
  else {
    uVar3 = 0x1f41;
  }
  return uVar3;
}

/** @brief tbc_fn_cfea0 @ c000:fea0 (phys 0xCFEA0, 0xCFEA0..0xCFF64, 197 B) */
void tbc_fn_cfea0(uint16_t param_1,uint16_t param_2,uint8_t *param_3)
{
    uint32_t uVar1 = 0;
    uint8_t * pbVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_16 [2] = {0};
    uint16_t uStack_14 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    int iStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)pbVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_16;
    (void)uStack_14;
    (void)uStack_10;
    (void)uStack_e;
    (void)iStack_c;
    (void)uStack_a;
  uVar1 = *(uint32_t *)(uintptr_t)((param_2 & 0xfffc) + 0xb9c6);
  uStack_a = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iStack_c = (int)(uintptr_t)uVar1;
  *param_3 = *(char *)(uintptr_t)(param_2 + 0xbb90) != '\0';
  tbc_call((const void *)tbc_fn_c9e33, param_2);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  pbVar2 = (uint8_t *)(uintptr_t)(param_3);
  pbVar2[1] = *(uint8_t *)(uintptr_t)(iStack_c + (param_2 & 3) * 10 + 0x2a09);
  *(uint16_t *)(uintptr_t)(pbVar2 + 2) = *(uint16_t *)(uintptr_t)(param_2 * 2 + 0x306);
  *(uint16_t *)(uintptr_t)(pbVar2 + 4) = *(uint16_t *)(uintptr_t)(0xb476);
  if (*param_3 != param_1) {
    tbc_call((const void *)tbc_fn_d4338, param_2);
  }
  tbc_call((const void *)tbc_fn_d3f72, param_2);
  tbc_call((const void *)tbc_fn_d3fc0, param_2);
  if (*(int *)(uintptr_t)(0xb476) != 0) {
    uStack_14 = 0;
    uStack_10 = *(uint16_t *)(uintptr_t)(0xb746);
    uStack_e = *(uint16_t *)(uintptr_t)(0xb748);
    tbc_call((const void *)tbc_ipc_op_49_cd00_cd00b, local_16,unaff_SS);
  }
  return;
}

/** @brief tbc_fn_cff65 @ c000:ff65 (phys 0xCFF65, 0xCFF65..0xCFFE2, 126 B) */
void tbc_fn_cff65(uint16_t param_1,uint16_t param_2,uint8_t *param_3)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_12 [2] = {0};
    uint16_t uStack_10 = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_12;
    (void)uStack_10;
    (void)uStack_c;
    (void)uStack_a;
  tbc_call((const void *)tbc_fn_d4028, param_2);
  if (*param_3 != param_1) {
    tbc_call((const void *)tbc_fn_d4338, param_2);
  }
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  tbc_call((const void *)tbc_fn_d3f72, param_2);
  tbc_call((const void *)tbc_fn_d3fc0, param_2);
  if (*(int *)(uintptr_t)((uint8_t *)(uintptr_t)(param_3) + 4) != 0) {
    uStack_10 = *(uint16_t *)(uintptr_t)((uint8_t *)(uintptr_t)(param_3) + 4);
    uStack_c = *(uint16_t *)(uintptr_t)(0xb746);
    uStack_a = *(uint16_t *)(uintptr_t)(0xb748);
    tbc_call((const void *)tbc_ipc_op_49_cd00_cd00b, local_12,unaff_SS);
  }
  return;
}

/** @brief tbc_fn_cffe3 @ c000:ffe3 (phys 0xCFFE3, 0xCFFE3..0xD001D, 59 B) */
void tbc_fn_cffe3(uint16_t param_1,uint16_t param_2,uint16_t param_3)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xb40a) = param_1;
  *(uint16_t *)(uintptr_t)(0xb41e) = param_2;
  *(uint16_t *)(uintptr_t)(0xb420) = param_3;
  *(uint16_t *)(uintptr_t)(0xb422) = 0;
  tbc_call((const void *)tbc_fn_c743b, 0xb436,unaff_DS);
  return;
}

/** @brief tbc_fn_d001e @ d000:001e (phys 0xD001E, 0xD001E..0xD0044, 39 B) */
void tbc_fn_d001e(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d07b4, param_1);
  return;
}

/** @brief tbc_fn_d0045 @ d000:0045 (phys 0xD0045, 0xD0045..0xD00D8, 148 B) */
uint16_t tbc_fn_d0045(int param_1,int param_2,int param_3,int param_4,int param_5,int *param_6,int *param_7)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)uVar1;
    (void)iVar2;
  if ((param_3 < param_1) || (SBORROW2(param_1,-param_3) != param_1 + param_3 < 0)) {
    if (((param_2 == 1) && (param_1 == -1)) || ((param_2 == -1 && (param_1 == 1)))) {
      uVar1 = 0;
    }
    else {
      iVar2 = *param_6;
      if (((iVar2 == param_4) && (0 < param_1)) || ((iVar2 == param_5 && (param_1 < 0)))) {
        uVar1 = 1;
      }
      else {
        *param_7 = *param_7 + -1;
        if (*param_7 == 0) {
          uVar1 = 1;
        }
        else {
          iVar2 = iVar2 + param_1;
          if ((param_5 <= iVar2) && (param_5 = iVar2, param_4 < iVar2)) {
            param_5 = param_4;
          }
          *param_6 = param_5;
          uVar1 = 2;
        }
      }
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/** @brief tbc_ipc_op_5c_cee1_d00d9 @ d000:00d9 (phys 0xD00D9, 0xD00D9..0xD00E9, 17 B) */
uint16_t tbc_ipc_op_5c_cee1_d00d9(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xa44) = 0;
  return 1;
}

/** @brief tbc_ipc_op_5d_cee1_d00ea @ d000:00ea (phys 0xD00EA, 0xD00EA..0xD017F, 150 B) */
uint16_t tbc_ipc_op_5d_cee1_d00ea(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t extraout_DX = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)extraout_DX;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_ca6e9);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar3 = (int)(uintptr_t)param_1;
  iVar1 = *(int *)(uintptr_t)(iVar3 + 4);
  tbc_call((const void *)tbc_fn_ccf65, iVar1);
  tbc_call((const void *)tbc_fn_d0258, 0);
  *(uint16_t *)(uintptr_t)(iVar1 * 2 + 0xa68) = *(uint16_t *)(uintptr_t)(0xb78);
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(iVar3 + 2));
  tbc_call((const void *)tbc_fn_ccf35, iVar1);
  tbc_call((const void *)tbc_fn_d4028, iVar1);
  if (*(int *)(uintptr_t)(iVar3 + 6) != 0) {
    *(uint16_t *)(uintptr_t)(0xa44) = 1;
    uVar4 = extraout_DX;
    tbc_call((const void *)tbc_fn_d04de);
    uVar2 = tbc_call((const void *)tbc_fn_cabb0);
    *(uint16_t *)(uintptr_t)(0xa4c) = uVar2;
    *(uint16_t *)(uintptr_t)(0xa4e) = uVar4;
  }
  return 9;
}

/** @brief tbc_fn_d0180 @ d000:0180 (phys 0xD0180, 0xD0180..0xD0257, 216 B) */
int tbc_fn_d0180(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t extraout_DX = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint16_t uVar7 = 0;
    int local_a = 0;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)extraout_DX;
    (void)unaff_DS;
    (void)uVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)local_a;
  uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa58) + 0xa5a);
  *(uint16_t *)(uintptr_t)(0xb78) = *(uint16_t *)(uintptr_t)(uVar3 * 2 + 0xa68);
  iVar1 = tbc_call((const void *)tbc_fn_d0258, 1);
  if (iVar1 != 0) {
    tbc_call((const void *)tbc_fn_d4028, uVar3);
    return iVar1;
  }
  tbc_call((const void *)tbc_fn_d4028, uVar3);
  *(uint16_t *)(uintptr_t)(uVar3 * 2 + 0xa68) = *(uint16_t *)(uintptr_t)(0xb78);
  *(int *)(uintptr_t)(0xa58) = *(int *)(uintptr_t)(0xa58) + 1;
  if (*(int *)(uintptr_t)(0xa56) < *(int *)(uintptr_t)(0xa58)) {
    *(uint16_t *)(uintptr_t)(0xa58) = 0;
  }
  if (8000 < local_a) {
    cVar6 = '\0';
    cVar5 = *(int *)(uintptr_t)(0xa54) < 0;
    uVar4 = *(int *)(uintptr_t)(0xa54) == 0;
    if ((bool)uVar4) {
      *(uint16_t *)(uintptr_t)(0xa54) = 1;
      uVar7 = extraout_DX;
      uVar2 = tbc_call((const void *)tbc_fn_cabb0);
      *(uint16_t *)(uintptr_t)(0xa50) = uVar2;
      *(uint16_t *)(uintptr_t)(0xa52) = uVar7;
      return 0;
    }
    uVar2 = 0x3d;
    uVar7 = 0x900;
    tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xa50),*(uint16_t *)(uintptr_t)(0xa52));
    tbc_call((const void *)tbc_fn_c0cf1, uVar7,uVar2);
    if (!(bool)uVar4 && cVar6 == cVar5) {
      return 0;
    }
  }
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  *(uint16_t *)(uintptr_t)(0xa54) = 0;
  return 0;
}

/** @brief tbc_fn_d0258 @ d000:0258 (phys 0xD0258, 0xD0258..0xD03A3, 332 B) */
uint16_t tbc_fn_d0258(int param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,int *param_5)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xa48) = 0;
  *(uint16_t *)(uintptr_t)(0xa4a) = 0;
  tbc_call((const void *)tbc_fn_c9e33, param_3);
  if ((param_1 == 0) || ((uVar1 = tbc_call((const void *)tbc_fn_d03a4, param_1), uVar1 == 0 && (8000 < *param_5)))) {
    *(uint16_t *)(uintptr_t)(0xb78) = 0;
    uVar1 = tbc_call((const void *)tbc_fn_d03a4, param_1);
    if ((uVar1 == 0) && (*param_5 < 0x1f41)) {
      *(int *)(uintptr_t)(0xb78) = -*param_5;
      uVar1 = tbc_call((const void *)tbc_fn_d03a4, param_1);
    }
  }
  if (*(int *)(uintptr_t)(0xa48) == 0) {
    tbc_call((const void *)tbc_fn_d3f72, param_3);
  }
  if (*(int *)(uintptr_t)(0xa4a) == 0) {
    tbc_call((const void *)tbc_fn_d3fc0, param_3);
  }
  if ((*(int *)(uintptr_t)(0xa48) != 0) || (*(int *)(uintptr_t)(0xa4a) != 0)) {
    uVar1 = uVar1 | 1;
  }
  return uVar1;
}

/** @brief tbc_fn_d03a4 @ d000:03a4 (phys 0xD03A4, 0xD03A4..0xD04DD, 313 B) */
int tbc_fn_d03a4(int param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t *param_5, int param_6,uint16_t param_7,uint16_t param_8)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar3 = 0;
    uint16_t local_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar3;
    (void)local_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)iStack_a;
  tbc_call((const void *)tbc_fn_d3f72, param_3);
  tbc_call((const void *)tbc_fn_d3fc0, param_3);
  iVar2 = 1 << ((uint8_t)param_6 & 0x1f);
  iStack_a = iVar2;
  tbc_call((const void *)tbc_fn_c0dea, *(int *)(uintptr_t)(0xc8) - param_6,*(int *)(uintptr_t)(0xc8) - param_6 >> 0xf);
  tbc_call((const void *)tbc_fn_cffe3, iVar2);
  uVar3 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  *(uint16_t *)(uintptr_t)(0xb7a) = (int)(uintptr_t)uVar3;
  *(uint16_t *)(uintptr_t)(0xb7c) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
  local_14 = *(uint16_t *)(uintptr_t)(0xb7a);
  uStack_12 = *(uint16_t *)(uintptr_t)(0xb7c);
  uStack_10 = 0;
  tbc_call((const void *)tbc_fn_c6cba, &local_14,unaff_SS);
  tbc_call((const void *)tbc_fn_d3f4b, param_3);
  tbc_call((const void *)tbc_fn_c9e33, param_3);
  tbc_call((const void *)tbc_fn_c774a, &local_14,unaff_SS);
  uVar3 = *(uint32_t *)(uintptr_t)((param_3 & 0xfffc) + 0xb9c6);
  do {
    iVar2 = tbc_call((const void *)tbc_fn_c7935, param_1);
    if (iVar2 != -1) break;
  } while (param_1 != 0);
  if (iVar2 == 0) {
    iVar2 = tbc_call((const void *)tbc_fn_c6ad0, (int)(uintptr_t)uVar3 + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10));
    if (iVar2 == 0) {
      uVar1 = tbc_call((const void *)tbc_fn_cc8e1, param_8);
      *param_5 = uVar1;
    }
    else {
      *param_5 = 0x1f41;
    }
    iVar2 = 0;
  }
  return iVar2;
}

/** @brief tbc_fn_d04de @ d000:04de (phys 0xD04DE, 0xD04DE..0xD04E2, 5 B) */
void tbc_fn_d04de(void)
{
    uint16_t uVar1 = 0;
    int in_BX = 0;
    int iVar2 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_96 = 0;
    int iStack_92 = 0;
    char local_90 [142] = {0};
    (void)uVar1;
    (void)in_BX;
    (void)iVar2;
    (void)unaff_ES;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_96;
    (void)iStack_92;
    (void)local_90;
  tbc_call((const void *)tbc_fn_c688a, local_90,unaff_SS);
  tbc_call((const void *)tbc_fn_c62ac, 0);
  iStack_96 = in_BX;
  for (uVar1 = 0; uVar1 <= *(uint16_t *)(uintptr_t)(0xb6a6); uVar1 = uVar1 + 1) {
    local_90[*(uint8_t *)(uintptr_t)(iStack_96 + 2)] = '\x01';
    if ((uVar1 & 0xf) == 0xf) {
      if (uVar1 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
        iStack_96 = uVar1 + 1;
        tbc_call((const void *)tbc_fn_c62ac, iStack_96);
      }
    }
    else {
      iStack_96 = iStack_96 + 100;
    }
  }
  iStack_92 = *(int *)(uintptr_t)(0xb6aa);
  *(uint16_t *)(uintptr_t)(0xa56) = 0xffff;
  for (iVar2 = 0; iVar2 < 0x88; iVar2 = iVar2 + 1) {
    if (local_90[iVar2] != '\0') {
      *(int *)(uintptr_t)(0xa56) = *(int *)(uintptr_t)(0xa56) + 1;
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa56) + 0xa5a) = (char)iVar2;
      iStack_92 = iStack_92 + -1;
      if (iStack_92 == 0) break;
    }
  }
  *(uint16_t *)(uintptr_t)(0xa58) = 0;
  return;
}

/** @brief tbc_fn_d04e3 @ c406:c483 (phys 0xD04E3, 0xD04E3..0xD0590, 173 B) */
void tbc_fn_d04e3(void)
{
    uint16_t uVar1 = 0;
    uint16_t in_BX = 0;
    int unaff_BP = 0;
    int iVar2 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)in_BX;
    (void)unaff_BP;
    (void)iVar2;
    (void)unaff_ES;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_c688a, unaff_BP + -0x8e,unaff_SS);
  tbc_call((const void *)tbc_fn_c62ac, 0);
  *(uint16_t *)(uintptr_t)(unaff_BP + -0x94) = in_BX;
  *(uint16_t *)(uintptr_t)(unaff_BP + -0x92) = unaff_ES;
  for (uVar1 = 0; uVar1 <= *(uint16_t *)(uintptr_t)(0xb6a6); uVar1 = uVar1 + 1) {
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x94) >> 0x10);
    *(uint8_t *)(uintptr_t)(unaff_BP + (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + -0x94) + 2) + -0x8e)
         = 1;
    if ((uVar1 & 0xf) == 0xf) {
      if (uVar1 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
        iVar2 = uVar1 + 1;
        tbc_call((const void *)tbc_fn_c62ac, iVar2);
        *(int *)(uintptr_t)(unaff_BP + -0x94) = iVar2;
        *(uint16_t *)(uintptr_t)(unaff_BP + -0x92) = uVar3;
      }
    }
    else {
      *(int *)(uintptr_t)(unaff_BP + -0x94) = *(int *)(uintptr_t)(unaff_BP + -0x94) + 100;
    }
  }
  *(uint16_t *)(uintptr_t)(unaff_BP + -0x90) = *(uint16_t *)(uintptr_t)(0xb6aa);
  *(uint16_t *)(uintptr_t)(0xa56) = 0xffff;
  for (iVar2 = 0; iVar2 < 0x88; iVar2 = iVar2 + 1) {
    if (*(char *)(uintptr_t)(unaff_BP + iVar2 + -0x8e) != '\0') {
      *(int *)(uintptr_t)(0xa56) = *(int *)(uintptr_t)(0xa56) + 1;
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa56) + 0xa5a) = (char)iVar2;
      *(int *)(uintptr_t)(unaff_BP + -0x90) = *(int *)(uintptr_t)(unaff_BP + -0x90) + -1;
      if (*(int *)(uintptr_t)(unaff_BP + -0x90) == 0) break;
    }
  }
  *(uint16_t *)(uintptr_t)(0xa58) = 0;
  return;
}

/** @brief tbc_ipc_op_2b_d059_d0591 @ d000:0591 (phys 0xD0591, 0xD0591..0xD06A0, 272 B) */
bool tbc_ipc_op_2b_d059_d0591(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    bool bVar2 = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_DS;
    (void)bVar2;
  uVar1 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  bVar2 = (*(uint16_t *)(uintptr_t)(uVar1 * 2 + 0x1f6) & 0x120) != 0x120;
  if (bVar2) {
    tbc_call((const void *)tbc_fn_c9eb8, uVar1);
    tbc_call((const void *)tbc_fn_c9e33, uVar1);
  }
  else {
    tbc_call((const void *)tbc_fn_d4338, uVar1);
    tbc_call((const void *)tbc_fn_d41f0, uVar1);
    tbc_call((const void *)tbc_fn_d4338, uVar1);
    tbc_call((const void *)tbc_fn_d41f0, uVar1);
    tbc_call((const void *)tbc_fn_d4338, uVar1);
    tbc_call((const void *)tbc_fn_c9eb8, uVar1);
    tbc_call((const void *)tbc_fn_c9e33, uVar1);
    tbc_call((const void *)tbc_fn_d3fc0, uVar1 & 0xfffe);
    tbc_call((const void *)tbc_fn_d3fc0, uVar1 | 1);
  }
  return !bVar2;
}

/** @brief tbc_ipc_op_2e_d059_d06a1 @ d000:06a1 (phys 0xD06A1, 0xD06A1..0xD0701, 97 B) */
uint16_t tbc_ipc_op_2e_d059_d06a1(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint8_t * uStack_14 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)puVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uStack_14;
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar4 = (int)(uintptr_t)param_1;
  uVar2 = *(uint16_t *)(uintptr_t)(iVar4 + 2);
  puVar3 = (uint16_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(iVar4 + 4);
  uVar1 = *(uint16_t *)(uintptr_t)(iVar4 + 6);
  tbc_call((const void *)tbc_fn_c9eb8, uVar2);
  tbc_call((const void *)tbc_fn_c9e33, uVar2);
  tbc_call((const void *)tbc_fn_cde81, uVar2);
  uStack_14 = (uint16_t *)CONCAT22(uVar5,puVar3);
  uVar2 = tbc_call((const void *)tbc_fn_cde6a, uVar1);
  *uStack_14 = uVar2;
  return 0;
}

/** @brief tbc_fn_d0702 @ d000:0702 (phys 0xD0702, 0xD0702..0xD0725, 36 B) */
void tbc_fn_d0702(int param_1,uint16_t param_2)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(param_1 * 2 + 0x416) = param_2;
  tbc_call((const void *)tbc_fn_d3f99, param_1);
  return;
}

/** @brief tbc_fn_d0726 @ d000:0726 (phys 0xD0726, 0xD0726..0xD07B3, 142 B) */
void tbc_fn_d0726(int param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_14 [18] = {0};
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_14;
  tbc_call((const void *)tbc_fn_d07b4, param_1);
  tbc_call((const void *)tbc_fn_c68a3, local_14,unaff_SS);
  tbc_call((const void *)tbc_exec_ipc_send_msg, param_4);
  if ((*(uint16_t *)(uintptr_t)(param_1 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)tbc_fn_d0702, param_1);
    tbc_call((const void *)tbc_fn_d3fc0, param_1);
  }
  return;
}

/** @brief tbc_fn_d07b4 @ d000:07b4 (phys 0xD07B4, 0xD07B4..0xD0819, 102 B) */
uint16_t tbc_fn_d07b4(uint16_t param_1)
{
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)unaff_DS;
    (void)iStack_a;
  *(uint16_t *)(uintptr_t)(0xbc18) = 0;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  tbc_call((const void *)tbc_fn_c9e33, param_1);
  iStack_a = 0;
  do {
    if (*(int *)(uintptr_t)(0xbc18) != 0) {
      return 0;
    }
    iStack_a = iStack_a + 1;
  } while (iStack_a < 1000);
  if (*(char *)(uintptr_t)((param_1 >> 2) + 0xbb6e) != -1) {
    tbc_call((const void *)tbc_fn_d3aa0, param_1 >> 2);
  }
  *(uint16_t *)(uintptr_t)(0xbc18) = 0;
  return 1;
}

/** @brief tbc_ipc_op_2c_d059_d081a @ d000:081a (phys 0xD081A, 0xD081A..0xD084B, 50 B) */
uint16_t tbc_ipc_op_2c_d059_d081a(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d0726, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4));
  return 0;
}

/** @brief tbc_ipc_op_2d_d059_d084c @ d000:084c (phys 0xD084C, 0xD084C..0xD087D, 50 B) */
uint16_t tbc_ipc_op_2d_d059_d084c(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d0726, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4));
  return 0;
}

/** @brief tbc_ipc_op_17_d0e5_d0e5d @ d0e5:000d (phys 0xD0E5D, 0xD0E5D..0xD0EEA, 142 B) */
uint16_t tbc_ipc_op_17_d0e5_d0e5d(uint16_t param_1,uint32_t param_2)
{
    char * in_BX = 0;
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)in_BX;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar1 = (int)(uintptr_t)param_2;
  uVar3 = 0xc62a;
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar1 + 2));
  if (*in_BX != '\0') {
    uVar3 = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  if (in_BX[0x14] == '\0') {
    *(uint16_t *)(uintptr_t)(in_BX + 0x1c) = *(uint16_t *)(uintptr_t)(iVar1 + 4);
    uVar3 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(in_BX + 0x1c));
    *(uint16_t *)(uintptr_t)(in_BX + 0x1a) = uVar3;
  }
  else if (in_BX[0x14] == '\x01') {
    *(uint16_t *)(uintptr_t)(in_BX + 0x1a) = *(uint16_t *)(uintptr_t)(iVar1 + 4);
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler, uVar3);
  }
  return 0;
}

/** @brief tbc_ipc_op_18_d0e5_d0eeb @ d000:0eeb (phys 0xD0EEB, 0xD0EEB..0xD0F4C, 98 B) */
uint16_t tbc_ipc_op_18_d0e5_d0eeb(uint32_t param_1)
{
    char cVar1 = 0;
    char * in_BX = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)cVar1;
    (void)in_BX;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  if (*in_BX != '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  if (in_BX[0x1e] < '\0') {
    cVar1 = -in_BX[0x1e];
  }
  else {
    cVar1 = in_BX[0x1e];
  }
  if (*(int *)(uintptr_t)((int)(uintptr_t)param_1 + 4) == -1) {
    cVar1 = -cVar1;
  }
  in_BX[0x1e] = cVar1;
  return 0;
}

/** @brief tbc_ipc_op_19_d0e5_d0f4d @ d000:0f4d (phys 0xD0F4D, 0xD0F4D..0xD0F95, 73 B) */
uint16_t tbc_ipc_op_19_d0e5_d0f4d(uint32_t param_1)
{
    char cVar1 = 0;
    char * in_BX = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)cVar1;
    (void)in_BX;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  if (*in_BX != '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  cVar1 = (char)*(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4);
  if (in_BX[0x1e] < '\0') {
    cVar1 = -cVar1;
  }
  in_BX[0x1e] = cVar1;
  return 0;
}

/** @brief tbc_ipc_op_1a_d0e5_d0f96 @ d000:0f96 (phys 0xD0F96, 0xD0F96..0xD0FCC, 55 B) */
uint16_t tbc_ipc_op_1a_d0e5_d0f96(uint32_t param_1)
{
    char * in_BX = 0;
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)in_BX;
    (void)uVar1;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  if (*in_BX != '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
  }
  in_BX[0x1f] = (char)*(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 4);
  return 0;
}

/** @brief tbc_ipc_op_55_d0fc_d0fcd @ d000:0fcd (phys 0xD0FCD, 0xD0FCD..0xD0FFF, 51 B) */
uint16_t tbc_ipc_op_55_d0fc_d0fcd(uint32_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  *(uint16_t *)(uintptr_t)(0x892) = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2);
  *(uint16_t *)(uintptr_t)(0xec) = 0;
  *(uint16_t *)(uintptr_t)(0xee) = 1;
  *(uint8_t *)(uintptr_t)(0xa7b7) = 1;
  return 0x10;
}

/** @brief tbc_fn_d1000 @ d000:1000 (phys 0xD1000, 0xD1000..0xD1020, 33 B) */
void tbc_fn_d1000(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0x892));
  return;
}

/** @brief tbc_ipc_op_53_d0fc_d1021 @ d000:1021 (phys 0xD1021, 0xD1021..0xD1043, 35 B) */
uint16_t tbc_ipc_op_53_d0fc_d1021(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0xec) == 0) {
    *(uint16_t *)(uintptr_t)(0xec) = 1;
    *(uint8_t *)(uintptr_t)(0xa7b7) = 0;
  }
  *(uint16_t *)(uintptr_t)(0xee) = 0;
  return 0x10;
}

/** @brief tbc_ipc_op_54_d0fc_d1044 @ d000:1044 (phys 0xD1044, 0xD1044..0xD106D, 42 B) */
uint16_t tbc_ipc_op_54_d0fc_d1044(void)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)unaff_DS;
  if ((*(int *)(uintptr_t)(0xee) == 1) && (*(int *)(uintptr_t)(0xec) == 1)) {
    uVar1 = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xee) = 1;
    *(uint16_t *)(uintptr_t)(0xec) = 1;
    uVar1 = 0x10;
  }
  return uVar1;
}

/** @brief tbc_ipc_op_56_d0fc_d106e @ d000:106e (phys 0xD106E, 0xD106E..0xD108B, 30 B) */
void tbc_ipc_op_56_d0fc_d106e(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_FUN_c000_a8b5);
  tbc_call((const void *)tbc_warm_reentry_stub, 0xca77,1,*(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return;
}

/** @brief tbc_ipc_op_57_d0fc_d108c @ d000:108c (phys 0xD108C, 0xD108C..0xD10A9, 30 B) */
void tbc_ipc_op_57_d0fc_d108c(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_FUN_c000_a8b5);
  tbc_call((const void *)tbc_warm_reentry_stub, 0xca77,2,*(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 2));
  return;
}

/** @brief tbc_ipc_op_59_d0fc_d10aa @ d000:10aa (phys 0xD10AA, 0xD10AA..0xD10BA, 17 B) */
uint16_t tbc_ipc_op_59_d0fc_d10aa(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xa7c2) = 0;
  return 1;
}

/** @brief tbc_ipc_op_5a_d0fc_d10bb @ d000:10bb (phys 0xD10BB, 0xD10BB..0xD10CA, 16 B) */
uint16_t tbc_ipc_op_5a_d0fc_d10bb(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  return 0;
}

/** @brief tbc_ipc_op_5b_d0fc_d10cb @ d000:10cb (phys 0xD10CB, 0xD10CB..0xD10DA, 16 B) */
uint16_t tbc_ipc_op_5b_d0fc_d10cb(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xf4) = 1;
  return 0;
}

/** @brief tbc_ipc_op_32_d10d_d10db @ d000:10db (phys 0xD10DB, 0xD10DB..0xD10EA, 16 B) */
uint16_t tbc_ipc_op_32_d10d_d10db(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0x5d4) = 1;
  return 0;
}

/** @brief tbc_ipc_op_31_d10d_d10eb @ d000:10eb (phys 0xD10EB, 0xD10EB..0xD10FA, 16 B) */
uint16_t tbc_ipc_op_31_d10d_d10eb(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0x5d4) = 0;
  return 0;
}

