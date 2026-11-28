/**
 * @file mcu_acq_main.c
 * @brief Tektronix 11801 TBC Operational Firmware — Main RTOS Task & MCU A..D Acquisition
 *
 * Reconstructed from:
 *   - C5EF:0002 (0xC5EF2): Operational subsystem initialization
 *   - C607:0003 (0xC6073): Timebase control shadow & Pipeline RAM init
 *   - CB8B:000F (0xCB8BF): MCU A..D 34-bank shared memory discovery & arbiter mapping
 *   - CA06:00EC (0xCA14C): Main RTOS operational task (spawned by C5C1:0098 via INT 1Fh)
 *   - C63F:0009 (0xC63F9): Active acquisition channel sweep & MCU buffer commit loop
 *
 * MCU A..D Shared-Memory Architecture:
 *   The TBC coordinates up to 34 shared waveform memory banks (2 mainframe/base
 *   banks at 0x20000 and 0x24000, plus 32 MCU A..D banks starting at 0x40000).
 *   Each bank has a dedicated 32-bit-aligned hardware arbiter register in PCS4/PCS5
 *   (0x30200, 0x30204, and 0x30240..0x302BC). During startup (CB8BF), the TBC
 *   checks the 34-entry presence map passed from Upper ROM POST, records active
 *   bank pointers, and writes the 0xFACE sentinel to offset +0x2804 of each active
 *   MCU shared memory bank.
 */

#include "hw_regs.h"
#include "tbc_internal.h"

/* ============================================================================
 * RTOS INT 1Fh C Wrappers (C180..C1A3 -> C0F7:0099)
 * ============================================================================ */

extern uint8_t rtos_create_sem(uint16_t init_val, uint16_t opt);   /* C1801 */
extern void    rtos_signal_sem(uint8_t sem_id);                    /* C1817 */
extern void    rtos_wait_sem(uint8_t sem_id);                      /* C1980 */
extern void    rtos_sleep_ticks(uint16_t ticks_10ms);              /* C1856 */
extern void    rtos_enable_sched(uint16_t flag);                   /* C199D */

/* ============================================================================
 * Operational FW Globals (DS = 0x0010)
 * ============================================================================ */

extern tbc_pcs0_regs_t  *g_pcs0;                 /* DS:0x0192 -> 3000:0000 */
extern volatile uint8_t *g_ram28;                /* DS:0x014E -> 2800:0000 */

extern void             *g_shm_bank_ptrs[34];    /* DS:0xB9C6 (-0x463A) */
extern volatile uint16_t *g_shm_arb_ptrs[34];    /* DS:0xBA4E (-0x45B2) */
extern volatile uint16_t *g_mcu_grp_sts[3];      /* DS:0xBAD6 (-0x452A) */
extern void             *g_active_bank_ptrs[34]; /* DS:0xB8F8 (-0x4708) */
extern uint16_t          g_active_bank_ids[34];  /* DS:0xB980 */
extern uint8_t           g_bank_to_active[34];   /* DS:0xBB6E (-0x4492) */
extern int16_t           g_num_active_banks;     /* DS:0xB9C4 (-1 if none) */
extern int16_t           g_max_acq_records;      /* DS:0xB6A4 (min 47, max 466) */

extern volatile uint16_t g_rx_count;             /* DS:0xA828 */
extern uint16_t          g_exec_peer_id;         /* DS:0xA7C0 */
extern uint16_t          g_acq_running;          /* DS:0x00EE (1 = acquiring) */
extern uint16_t          g_cal_pending;          /* DS:0xB238 */
extern uint16_t          g_diag_led_shadow;      /* DS:0xB3FC */

extern uint16_t exec_ipc_dispatch_one(void);     /* D087F */
extern uint16_t exec_ipc_poll_and_apply(int apply); /* CA06E */
extern void     exec_ipc_init_table(void);       /* D090C */
extern void     exec_ipc_send_msg(uint16_t dest, const uint16_t *msg); /* CB75E */
extern void     acq_start_sweep(void);           /* CA45D */
extern void     acq_idle_service(void);          /* CA68E */
extern void     cal_service_check(void);         /* C7537 */
extern void     mcu_sync_all(void);              /* CA6B2 */
extern void     mcu_post_init(void);             /* CA74C */

/* ============================================================================
 * 1. MCU A..D Shared Memory Discovery & Arbiter Mapping (0xCB8BF)
 * ============================================================================ */

/**
 * @brief Map all 34 Acquisition/MCU Shared Memory Banks and their PCS4/5 Arbiters
 *
 * @param bank_present_flags  34-entry array from Upper ROM POST (non-zero = present)
 */
void mcu_shm_init_banks(const uint16_t bank_present_flags[34])
{
    /* Map PCS4/PCS5 arbiter registers for MCU banks 2..33 (3000:0240..3000:02BC) */
    for (int i = 2; i < 34; i++) {
        g_shm_arb_ptrs[i] = (volatile uint16_t *)((uint8_t *)g_pcs0 +
                            TBC_ARB_BANK0_OFF + (i + 14) * 4);
    }

    /* Map 3 MCU group status registers: 3000:0202, 3000:0242, 3000:0282 */
    for (int g = 0; g < 3; g++) {
        g_mcu_grp_sts[g] = (volatile uint16_t *)((uint8_t *)g_pcs0 +
                           0x0202U + g * 0x40U);
    }

    /* Build compact list of active banks and write 0xFACE sentinel to +0x2804 */
    g_num_active_banks = -1;
    for (int i = 0; i < 34; i++) {
        if (bank_present_flags[i] == 0) {
            g_bank_to_active[i] = 0xFFU;
        } else {
            g_num_active_banks++;
            void *bank_base = g_shm_bank_ptrs[i];
            g_active_bank_ptrs[g_num_active_banks] = bank_base;
            g_active_bank_ids[g_num_active_banks]  = (uint16_t)i;
            g_bank_to_active[i] = (uint8_t)g_num_active_banks;

            *(volatile uint16_t *)((uint8_t *)bank_base + MCU_SHM_SENTINEL_OFF) =
                MCU_SHM_SENTINEL_VAL; /* 0xFACE */
        }
    }

    /* Compute maximum acquisition record capacity (16 records per bank, clamped 47..466) */
    int16_t cap = (g_num_active_banks + 1) * 16;
    if (cap < 48) {
        cap = 48;
    }
    if (cap - 1 > 466) {
        cap = 467;
    }
    g_max_acq_records = cap - 1;
}

/* ============================================================================
 * 2. Operational Subsystem & Timebase Shadow Init (0xC5EF2 / 0xC6073)
 * ============================================================================ */

void tbc_hw_shadow_init(void)
{
    /* Initialize PCS0+0x22 timebase mode shadow (base 0x600E) and Pipeline RAM */
    *(volatile uint16_t *)&g_ram28[TBC_RAM28_PIPE_CTRL_OFF] = 0xFFECU;

    /* Set diagnostic LEDs to operational state (0x0043) */
    g_diag_led_shadow = 0x0043U;
    g_pcs0->diag_leds_int3ack = g_diag_led_shadow;
}

/* ============================================================================
 * 3. Main Operational RTOS Task (CA06:00EC / 0xCA14C)
 * ============================================================================ */

/**
 * @brief Primary RTOS task for the Tektronix 11801 Time Base Controller
 *
 * Spawned at cold start by C5C1:0098 with priority 0x80 and stack size 0x2F0.
 * Lifecycle:
 *   1. Creates RTOS synchronization semaphores and enables scheduling.
 *   2. Waits for the Executive Processor's initial handshake message (setting
 *      g_exec_peer_id != 0) while draining incoming DMA0 commands.
 *   3. Synchronizes all detected MCU A..D boards and runs initial calibration check.
 *   4. Enters the continuous acquisition & command-processing loop:
 *        - Drains incoming Executive IPC commands from the 80-slot DMA0 ring.
 *        - If a command requests reconfiguration (uVar2 != 0), restarts the
 *          acquisition state machine (acq_start_sweep).
 *        - While idle (g_acq_running == 0), runs background self-calibration
 *          (cal_service_check) and idle housekeeping.
 *        - While acquiring (g_acq_running == 1), coordinates strobe sweeps,
 *          MCU shared-memory buffer swaps, and completion reports to Executive.
 */
void tbc_main_task(void)
{
    (void)rtos_create_sem(0, 0);
    rtos_enable_sched(2);
    rtos_enable_sched(4);
    rtos_enable_sched(1);

    /* Wait for Executive Processor registration handshake */
    while (g_exec_peer_id == 0) {
        if (g_rx_count != 0) {
            (void)exec_ipc_dispatch_one();
        }
    }

    mcu_sync_all();
    mcu_post_init();
    cal_service_check();

    uint16_t reconfig_flags = 0x0012U;

    for (;;) {
        acq_start_sweep();

        for (;;) {
            /* Service any pending Executive IPC commands */
            if (g_rx_count != 0) {
                uint16_t cmd_flags = exec_ipc_poll_and_apply(1);
                if (cmd_flags != 0) {
                    reconfig_flags |= cmd_flags;
                    break; /* Restart sweep with new parameters */
                }
            }

            if (g_acq_running != 1) {
                /* Idle: service background VCO/Ramp self-calibration */
                if (g_cal_pending == 0) {
                    cal_service_check();
                }
                acq_idle_service();
                continue;
            }

            /* Active acquisition: reset sweep indices on reconfig and run */
            if ((reconfig_flags & 0x0012U) != 0) {
                reconfig_flags = 0;
            }
        }
    }
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief tbc_fn_c5cc6 @ c000:5cc6 (phys 0xC5CC6, 0xC5CC6..0xC5CCB, 6 B) */
uint16_t tbc_fn_c5cc6(void)
{
  return 0x10;
}

/** @brief tbc_fn_c5ccc @ c000:5ccc (phys 0xC5CCC, 0xC5CCC..0xC5D98, 205 B) */
int tbc_fn_c5ccc(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  for (iVar1 = 0; iVar1 < 0x20; iVar1 = iVar1 + 1) {
    *(uint8_t *)(uintptr_t)(iVar1 + -0x4390) = 0xff;
  }
  *(uint8_t *)(uintptr_t)(0xbc71) = 7;
  *(uint8_t *)(uintptr_t)(0xbc72) = 7;
  *(uint8_t *)(uintptr_t)(0xbc73) = 5;
  *(uint8_t *)(uintptr_t)(0xbc74) = 2;
  *(uint8_t *)(uintptr_t)(0xbc75) = 2;
  *(uint8_t *)(uintptr_t)(0xbc76) = 2;
  *(uint8_t *)(uintptr_t)(0xbc77) = 3;
  *(uint8_t *)(uintptr_t)(0xbc78) = 10;
  *(uint8_t *)(uintptr_t)(0xbc79) = 0x23;
  *(uint8_t *)(uintptr_t)(0xbc7a) = 2;
  *(uint8_t *)(uintptr_t)(0xbc7b) = 0xd;
  *(uint8_t *)(uintptr_t)(0xbc7c) = 4;
  *(uint8_t *)(uintptr_t)(0xbc7d) = 5;
  *(uint8_t *)(uintptr_t)(0xbc7e) = 4;
  *(uint8_t *)(uintptr_t)(0xbc7f) = 9;
  *(uint8_t *)(uintptr_t)(0xbc80) = 7;
  *(uint8_t *)(uintptr_t)(0xbc81) = 5;
  *(uint8_t *)(uintptr_t)(0xbc82) = 4;
  *(uint8_t *)(uintptr_t)(0xbc83) = 3;
  *(uint8_t *)(uintptr_t)(0xbc84) = 3;
  *(uint8_t *)(uintptr_t)(0xbc85) = 3;
  *(uint8_t *)(uintptr_t)(0xbc86) = 4;
  *(uint8_t *)(uintptr_t)(0xbc87) = 3;
  *(uint8_t *)(uintptr_t)(0xbc88) = 3;
  *(uint8_t *)(uintptr_t)(0xbc89) = 2;
  *(uint8_t *)(uintptr_t)(0xbc8a) = 2;
  *(uint8_t *)(uintptr_t)(0xbc8b) = 2;
  *(uint8_t *)(uintptr_t)(0xbc8c) = 2;
  *(uint8_t *)(uintptr_t)(0xbc8d) = 10;
  *(uint8_t *)(uintptr_t)(0xbc8e) = 4;
  *(uint8_t *)(uintptr_t)(0xbc8f) = 4;
  iVar1 = 1;
  while( true ) {
    if (0x1f < iVar1) {
      return 0;
    }
    if (*(char *)(uintptr_t)(iVar1 + -0x4390) == -1) break;
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}

/** @brief tbc_fn_c5d99 @ c000:5d99 (phys 0xC5D99, 0xC5D99..0xC5EF1, 345 B) */
int tbc_fn_c5d99(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  for (iVar1 = 0; iVar1 < 0x3c; iVar1 = iVar1 + 1) {
    *(uint8_t *)(uintptr_t)(iVar1 + -0x4370) = 0xff;
  }
  *(uint8_t *)(uintptr_t)(0xbc91) = 3;
  *(uint8_t *)(uintptr_t)(0xbc92) = 3;
  *(uint8_t *)(uintptr_t)(0xbc93) = 3;
  *(uint8_t *)(uintptr_t)(0xbc94) = 1;
  *(uint8_t *)(uintptr_t)(0xbc95) = 1;
  *(uint8_t *)(uintptr_t)(0xbc96) = 6;
  *(uint8_t *)(uintptr_t)(0xbc97) = 8;
  *(uint8_t *)(uintptr_t)(0xbc98) = 1;
  *(uint8_t *)(uintptr_t)(0xbc99) = 2;
  *(uint8_t *)(uintptr_t)(0xbc9a) = 3;
  *(uint8_t *)(uintptr_t)(0xbc9b) = 3;
  *(uint8_t *)(uintptr_t)(0xbc9c) = 3;
  *(uint8_t *)(uintptr_t)(0xbc9d) = 3;
  *(uint8_t *)(uintptr_t)(0xbc9e) = 3;
  *(uint8_t *)(uintptr_t)(0xbc9f) = 3;
  *(uint8_t *)(uintptr_t)(0xbca0) = 4;
  *(uint8_t *)(uintptr_t)(0xbca1) = 3;
  *(uint8_t *)(uintptr_t)(0xbca2) = 3;
  *(uint8_t *)(uintptr_t)(0xbca3) = 4;
  *(uint8_t *)(uintptr_t)(0xbca4) = 3;
  *(uint8_t *)(uintptr_t)(0xbca5) = 3;
  *(uint8_t *)(uintptr_t)(0xbca6) = 3;
  *(uint8_t *)(uintptr_t)(0xbca7) = 3;
  *(uint8_t *)(uintptr_t)(0xbca8) = 3;
  *(uint8_t *)(uintptr_t)(0xbca9) = 3;
  *(uint8_t *)(uintptr_t)(0xbcaa) = 3;
  *(uint8_t *)(uintptr_t)(0xbcab) = 3;
  *(uint8_t *)(uintptr_t)(0xbcac) = 3;
  *(uint8_t *)(uintptr_t)(0xbcad) = 3;
  *(uint8_t *)(uintptr_t)(0xbcae) = 3;
  *(uint8_t *)(uintptr_t)(0xbcaf) = 3;
  *(uint8_t *)(uintptr_t)(0xbcb0) = 3;
  *(uint8_t *)(uintptr_t)(0xbcb1) = 2;
  *(uint8_t *)(uintptr_t)(0xbcb2) = 3;
  *(uint8_t *)(uintptr_t)(0xbcb3) = 4;
  *(uint8_t *)(uintptr_t)(0xbcb4) = 2;
  *(uint8_t *)(uintptr_t)(0xbcb5) = 0;
  *(uint8_t *)(uintptr_t)(0xbcb6) = 1;
  *(uint8_t *)(uintptr_t)(0xbcb7) = 0x10;
  *(uint8_t *)(uintptr_t)(0xbcb8) = 2;
  *(uint8_t *)(uintptr_t)(0xbcb9) = 1;
  *(uint8_t *)(uintptr_t)(0xbcba) = 1;
  *(uint8_t *)(uintptr_t)(0xbcbb) = 1;
  *(uint8_t *)(uintptr_t)(0xbcbc) = 1;
  *(uint8_t *)(uintptr_t)(0xbcbd) = 2;
  *(uint8_t *)(uintptr_t)(0xbcbe) = 3;
  *(uint8_t *)(uintptr_t)(0xbcbf) = 1;
  *(uint8_t *)(uintptr_t)(0xbcc0) = 1;
  *(uint8_t *)(uintptr_t)(0xbcc1) = 1;
  *(uint8_t *)(uintptr_t)(0xbcc2) = 1;
  *(uint8_t *)(uintptr_t)(0xbcc3) = 3;
  *(uint8_t *)(uintptr_t)(0xbcc4) = 2;
  *(uint8_t *)(uintptr_t)(0xbcc5) = 2;
  *(uint8_t *)(uintptr_t)(0xbcc6) = 3;
  *(uint8_t *)(uintptr_t)(0xbcc7) = 2;
  *(uint8_t *)(uintptr_t)(0xbcc8) = 3;
  *(uint8_t *)(uintptr_t)(0xbcc9) = 2;
  *(uint8_t *)(uintptr_t)(0xbcca) = 3;
  *(uint8_t *)(uintptr_t)(0xbccb) = 0xb;
  iVar1 = 1;
  while( true ) {
    if (0x3b < iVar1) {
      return 0;
    }
    if (*(char *)(uintptr_t)(iVar1 + -0x4370) == -1) break;
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}

/** @brief tbc_fn_c5ef2 @ c000:5ef2 (phys 0xC5EF2, 0xC5EF2..0xC6009, 280 B) */
void tbc_fn_c5ef2(void)
{
    uint8_t * in_BX = 0;
    int iVar1 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar4 = 0;
    (void)in_BX;
    (void)iVar1;
    (void)unaff_ES;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uVar4;
  *(uint16_t *)(uintptr_t)(0xb494) = 0x80;
  uVar4 = tbc_call((const void *)tbc_fn_c6820, 0xa7ca,unaff_DS);
  *(uint16_t *)(uintptr_t)(0xa7c4) = (int)(uintptr_t)uVar4;
  *(uint16_t *)(uintptr_t)(0xa7c6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc0c) = 0x32a;
  *(uint16_t *)(uintptr_t)(0xc0e) = 0xcc3f;
  tbc_call((const void *)tbc_fn_c688a, 0xb8d4,unaff_DS);
  for (iVar1 = 0; iVar1 < 2; iVar1 = iVar1 + 1) {
    *(char *)(uintptr_t)(iVar1 + -0x5848) = '\r' - (char)iVar1;
  }
  for (iVar1 = 0; iVar1 < 0xe; iVar1 = iVar1 + 1) {
    *(uint8_t *)(uintptr_t)(iVar1 + -0x4b6a) = 1;
  }
  tbc_call((const void *)tbc_exec_ipc_init_table);
  uVar2 = 0xc5cc;
  iVar1 = tbc_call((const void *)tbc_fn_c5ccc);
  if (iVar1 != 0) {
    uVar2 = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc5cc);
  }
  for (iVar1 = 1; iVar1 < 0x20; iVar1 = iVar1 + 1) {
    uVar3 = uVar2;
    if (0x23 < *(uint8_t *)(uintptr_t)(iVar1 + -0x4390)) {
      uVar3 = 0xca77;
      tbc_call((const void *)tbc_oper_debug_trap_handler, uVar2);
    }
    uVar2 = uVar3;
  }
  iVar1 = tbc_call((const void *)tbc_fn_c5d99);
  if (iVar1 != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc5cc);
  }
  iVar1 = tbc_call((const void *)tbc_FUN_c000_189e, 0x1900);
  if (iVar1 != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc189);
  }
  tbc_call((const void *)tbc_fn_c62ac, 0);
  *in_BX = 2;
  *(uint16_t *)(uintptr_t)(0xb3fc) = 3;
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 0x40;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  tbc_call((const void *)tbc_fn_d1777);
  tbc_call((const void *)tbc_fn_c457b);
  uVar2 = tbc_call((const void *)tbc_fn_c6042);
  *(uint16_t *)(uintptr_t)(0xb6b0) = uVar2;
  *(uint16_t *)(uintptr_t)(0xb6ae) = 2;
  if (*(int *)(uintptr_t)(0x5d64) == 0) {
    *(uint16_t *)(uintptr_t)(0xb73c) = 0xa120;
    *(uint16_t *)(uintptr_t)(0xb73e) = 7;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xb73c) = 0x93e0;
    *(uint16_t *)(uintptr_t)(0xb73e) = 4;
  }
  return;
}

/** @brief tbc_fn_c600a @ c000:600a (phys 0xC600A, 0xC600A..0xC6041, 56 B) */
void tbc_fn_c600a(uint16_t param_1,uint16_t param_2,int param_3,uint16_t param_4)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)unaff_DS;
  if (param_3 != 3) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  tbc_call((const void *)tbc_fn_c68a3, 0xa816,unaff_DS);
  *(uint16_t *)(uintptr_t)(0xa812) = param_4;
  *(int *)(uintptr_t)(0xa814) = param_3;
  return;
}

/** @brief tbc_fn_c6042 @ c000:6042 (phys 0xC6042, 0xC6042..0xC6072, 49 B) */
uint16_t tbc_fn_c6042(void)
{
  return 0x9f40;
}

/** @brief tbc_fn_c6073 @ c000:6073 (phys 0xC6073, 0xC6073..0xC6118, 166 B) */
void tbc_fn_c6073(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xb45e) = 0x80;
  *(uint8_t *)(uintptr_t)(0xb460) = 5;
  *(uint16_t *)(uintptr_t)(0xb462) = 0x80;
  *(uint16_t *)(uintptr_t)(0xb464) = 0;
  *(uint16_t *)(uintptr_t)(0xb466) = 0;
  *(uint16_t *)(uintptr_t)(0xb468) = 0;
  *(uint16_t *)(uintptr_t)(0xb46a) = 0;
  *(uint16_t *)(uintptr_t)(0xb45c) = 0;
  *(uint16_t *)(uintptr_t)(0xb46c) = 0;
  *(uint16_t *)(uintptr_t)(0xb46e) = 0;
  *(uint16_t *)(uintptr_t)(0xb470) = 0;
  *(uint16_t *)(uintptr_t)(0xb472) = 0;
  *(uint16_t *)(uintptr_t)(0xb474) =
       *(uint16_t *)(uintptr_t)(0xb462) |
       *(uint16_t *)(uintptr_t)(0xb464) |
       *(uint16_t *)(uintptr_t)(0xb466) |
       *(uint16_t *)(uintptr_t)(0xb468) |
       *(uint16_t *)(uintptr_t)(0xb46a) | *(uint16_t *)(uintptr_t)(0xb46c) | *(uint16_t *)(uintptr_t)(0xb46e) | *(uint16_t *)(uintptr_t)(0xb470) | *(uint16_t *)(uintptr_t)(0xb472) |
       0x600e;
  tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb45a,unaff_DS,0xb476,unaff_DS,0x1c);
  tbc_call((const void *)tbc_fn_cd529);
  tbc_call((const void *)tbc_fn_cd57f);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7040) = 0xffec;
  return;
}

/** @brief tbc_fn_c611a @ c000:611a (phys 0xC611A, 0xC611A..0xC62AB, 402 B) */
void tbc_fn_c611a(uint16_t param_1,uint16_t param_2,int param_3,int param_4)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar6 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)puVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)uVar5;
    (void)unaff_DS;
    (void)uVar6;
  tbc_call((const void *)tbc_fn_cb891);
  *(uint16_t *)(uintptr_t)(0xf0) = 1;
  uVar6 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
  iVar3 = (int)(uintptr_t)uVar6;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x400) == 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xcb70);
    do {
    } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x400) == 0);
  }
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 8) = param_4 + -1;
  if (*(char *)(uintptr_t)(0xa81e) == '\0') {
    uVar6 = tbc_call((const void *)tbc_fn_c6820, iVar3 + 4,uVar4);
    puVar1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x182);
    *puVar1 = (int)(uintptr_t)uVar6;
    ((uint16_t *)(uintptr_t)(puVar1))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x182) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x182);
    *(uint16_t *)(uintptr_t)(iVar2 + 4) = 0xc002;
    *(uint16_t *)(uintptr_t)(iVar2 + 6) = 3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) = param_2 | (1 - param_3) * 0x80;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 10) = 0xb787;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x142) = *(uint16_t *)(uintptr_t)(iVar3 + 2);
  }
  else {
    if (*(char *)(uintptr_t)(0xf2) == -1) {
      *(uint8_t *)(uintptr_t)(0xf2) = (uint8_t)param_2;
      *(uint16_t *)(uintptr_t)(0xa81c) = 0;
    }
    else if (*(char *)(uintptr_t)(0xf3) == -1) {
      if ((int)*(char *)(uintptr_t)(0xf2) == param_2) {
        *(uint16_t *)(uintptr_t)(0xa81c) = 0;
      }
      else {
        *(uint8_t *)(uintptr_t)(0xf3) = (uint8_t)param_2;
        *(uint16_t *)(uintptr_t)(0xa81c) = 1;
      }
    }
    else {
      *(int *)(uintptr_t)(0xa81c) = 1 - *(int *)(uintptr_t)(0xa81c);
    }
    uVar6 = tbc_call((const void *)tbc_fn_c6820, (int)*(uint32_t *)(uintptr_t)(0xb8f8) + (*(int *)(uintptr_t)(0xa81c) * 0x400 + 0x401) * 2 + 2,
                          (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0xb8f8) >> 0x10));
    puVar1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x182);
    *puVar1 = (int)(uintptr_t)uVar6;
    ((uint16_t *)(uintptr_t)(puVar1))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x182) >> 0x10);
    iVar3 = (int)*(uint32_t *)(uintptr_t)(0x182);
    *(uint16_t *)(uintptr_t)(iVar3 + 4) = 0x8002;
    *(uint16_t *)(uintptr_t)(iVar3 + 6) = 3;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) = (int)*(char *)(uintptr_t)(*(int *)(uintptr_t)(0xa81c) + 0xf2);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 10) = 0xb787;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13e) =
         *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0xa81c) * 0x400 + 0x400) * 2 + (int)*(uint32_t *)(uintptr_t)(0xb8f8) + 2);
  }
  return;
}

/** @brief tbc_fn_c62ac @ c000:62ac (phys 0xC62AC, 0xC62AC..0xC6344, 153 B) */
uint32_t tbc_fn_c62ac(uint16_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
  uVar1 = *(uint16_t *)(uintptr_t)(0xb6a4);
  if (uVar1 < param_1) {
    uVar1 = tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  if (param_1 < 0x20) {
    if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
      iVar2 = (int)*(uint32_t *)(uintptr_t)(0xb8ea);
    }
    else {
      iVar2 = (int)*(uint32_t *)(uintptr_t)(0xb8ea);
    }
  }
  else {
    param_1 = param_1 - 0x20;
    if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
      iVar2 = (param_1 & 0xf) * 100;
      uVar1 = (uint16_t)*(uint32_t *)(uintptr_t)((param_1 >> 4) * 4 + -0x4708);
    }
    else {
      iVar2 = (param_1 & 0xf) * 100;
      uVar1 = (uint16_t)*(uint32_t *)(uintptr_t)((param_1 >> 4) * 4 + -0x4708);
    }
  }
  return CONCAT22(iVar2,uVar1);
}

/** @brief tbc_fn_c6345 @ c000:6345 (phys 0xC6345, 0xC6345..0xC6364, 32 B) */
void tbc_fn_c6345(int param_1)
{
    (void)param_1;
  if (param_1 != -1) {
    tbc_call((const void *)tbc_fn_c62ac, param_1);
  }
  return;
}

/** @brief tbc_fn_c6366 @ c000:6366 (phys 0xC6366, 0xC6366..0xC63F8, 147 B) */
void tbc_fn_c6366(void)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    int in_BX = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t auStack_94 [68] = {0};
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    (void)bVar1;
    (void)iVar2;
    (void)uVar3;
    (void)in_BX;
    (void)iVar4;
    (void)iVar5;
    (void)unaff_ES;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)auStack_94;
    (void)uStack_c;
    (void)iStack_a;
  bVar1 = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x63f0);
  *(uint16_t *)(uintptr_t)(0xa7b0) = (uint16_t)(uintptr_t)bVar1;
  if (bVar1 != 0) {
    iVar2 = *(int *)(uintptr_t)(0xa7aa) + *(int *)(uintptr_t)(0xa7b0);
    iStack_a = -1;
    for (iVar4 = *(int *)(uintptr_t)(0xa7aa); iVar5 = iStack_a, iVar4 < iVar2; iVar4 = iVar4 + 1) {
      tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar4 * 2 + -0x792c));
      iStack_a = iStack_a + 1;
      uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(in_BX + 2);
      auStack_94[iStack_a] = uVar3;
      uStack_c = uVar3;
      tbc_call((const void *)tbc_fn_d3f4b, uVar3);
    }
    for (; -1 < iVar5; iVar5 = iVar5 + -1) {
      tbc_call((const void *)tbc_fn_c9e33, auStack_94[iVar5]);
    }
  }
  return;
}

/** @brief tbc_acq_channel_sweep_loop @ c000:63f9 (phys 0xC63F9, 0xC63F9..0xC664E, 597 B) */
int tbc_acq_channel_sweep_loop(void)
{
    char cVar1 = 0;
    uint8_t bVar2 = 0;
    bool bVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t in_BX = 0;
    int iVar7 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_18 = 0;
    int local_16 = 0;
    int iStack_14 = 0;
    int iStack_e = 0;
    (void)cVar1;
    (void)bVar2;
    (void)bVar3;
    (void)iVar4;
    (void)iVar5;
    (void)uVar6;
    (void)in_BX;
    (void)iVar7;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)uStack_18;
    (void)local_16;
    (void)iStack_14;
    (void)iStack_e;
  iVar4 = *(int *)(uintptr_t)(0xa7aa) + *(int *)(uintptr_t)(0xa7b0);
  if (*(int *)(uintptr_t)(0xa7b0) < 5) {
    bVar3 = false;
  }
  else {
    uVar6 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xb402) * 2 + -0x4bfc) >> 9;
    if ((int)(uintptr_t)(*(int *)(uintptr_t)(0xa7b0) * uVar6) < 0x3d) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
      local_16 = (int)(uintptr_t)(0x1e / (uint32_t)(uintptr_t)(long)(int)(uintptr_t)uVar6);
      iStack_14 = local_16;
    }
  }
  *(uint16_t *)(uintptr_t)(0x63ee) = 1;
  tbc_call((const void *)tbc_FUN_c000_1817, 3);
  if ((*(int *)(uintptr_t)(0xa828) == 0) || (iStack_e = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1), iStack_e == 0)) {
    for (iVar7 = *(int *)(uintptr_t)(0xa7aa); iVar7 < iVar4; iVar7 = iVar7 + 1) {
      tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar7 * 2 + -0x792c));
      bVar2 = *(uint8_t *)(uintptr_t)(in_BX + 1);
      uStack_18 = (uint16_t)(uintptr_t)bVar2;
      if (bVar2 == 0xfe) {
        tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
LAB_c000_64a0:
        uStack_18 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7ba) + -0x5848);
        iStack_e = tbc_call((const void *)tbc_fn_c665c, uStack_18);
        if (iStack_e != 0) goto LAB_c000_646d;
        cVar1 = '\x01';
        *(int *)(uintptr_t)(0xa7ba) = *(int *)(uintptr_t)(0xa7ba) + 1;
        if (*(int *)(uintptr_t)(0xa7ba) == 2) {
          *(uint16_t *)(uintptr_t)(0xa7ba) = 0;
        }
LAB_c000_6540:
        tbc_call((const void *)tbc_fn_c611a, *(uint8_t *)(uintptr_t)(in_BX + 2));
        tbc_call((const void *)tbc_fn_c0f29, 2);
        tbc_call((const void *)tbc_FUN_c000_199d, 2);
        uVar6 = in_BX;
        if (cVar1 != '\0') {
          *(uint8_t *)(uintptr_t)(uStack_18 + 0xb496) = 0;
          uVar6 = iVar7 * 2;
          tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
        }
      }
      else {
        if (bVar2 == 0xff) goto LAB_c000_64a0;
        if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
          tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
        }
        if (*(char *)(uintptr_t)(0xa7b7) != '\0') {
          cVar1 = *(char *)(uintptr_t)(in_BX + 8);
          if ((cVar1 == '\0') || (iStack_e = tbc_call((const void *)tbc_fn_c665c, uStack_18), iStack_e == 0))
          goto LAB_c000_6540;
          goto LAB_c000_646d;
        }
        cVar1 = *(char *)(uintptr_t)(in_BX + 8);
        if ((cVar1 == '\0') || (uVar6 = uStack_18, *(char *)(uintptr_t)(uStack_18 + 0xb496) != '\0'))
        goto LAB_c000_6540;
      }
      if (((bVar3) && (local_16 = local_16 + -1, local_16 < 1)) &&
         (iVar5 = tbc_call((const void *)tbc_FUN_c000_1a20, 4), iVar5 == 1)) {
        local_16 = iStack_14;
        tbc_call((const void *)tbc_FUN_c000_199d, 4);
        tbc_call((const void *)tbc_FUN_c000_1817, 3);
      }
      in_BX = uVar6;
    }
    tbc_call((const void *)tbc_fn_ca6cd);
    *(uint16_t *)(uintptr_t)(0x63ee) = 0;
    if ((*(int *)(uintptr_t)(0xa828) == 0) || (iStack_e = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1), iStack_e == 0)) {
      *(int *)(uintptr_t)(0xa7aa) = iVar4;
      iStack_e = 0;
    }
  }
  else {
LAB_c000_646d:
    tbc_call((const void *)tbc_fn_ca6cd);
    *(uint16_t *)(uintptr_t)(0x63ee) = 0;
  }
  return iStack_e;
}

/** @brief tbc_fn_c664f @ c000:664f (phys 0xC664F, 0xC664F..0xC665B, 13 B) */
void tbc_fn_c664f(void)
{
  tbc_call((const void *)tbc_FUN_c000_1817, 2);
  return;
}

/** @brief tbc_fn_c665c @ c000:665c (phys 0xC665C, 0xC665C..0xC66C1, 102 B) */
int tbc_fn_c665c(int param_1,uint16_t *param_2,uint16_t param_3)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)iVar2;
    (void)unaff_DS;
  iVar2 = 0;
  while( true ) {
    while( true ) {
      if (*(char *)(uintptr_t)(param_1 + -0x4b6a) != '\0') {
        return 0;
      }
      if (*(int *)(uintptr_t)(0xa828) == 0) break;
      iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1);
      if (iVar1 != 0) {
        tbc_call((const void *)tbc_fn_ca6cd);
        return iVar1;
      }
    }
    if (*(int *)(uintptr_t)(0xec) == 0) break;
    iVar2 = iVar2 + 1;
    if (iVar2 == 3000) {
      iVar2 = 0;
      tbc_call((const void *)tbc_fn_ca6cd);
      *param_2 = param_3;
      tbc_call((const void *)tbc_FUN_c000_1817, 3);
    }
  }
  return 0;
}

/** @brief tbc_fn_c66c2 @ c000:66c2 (phys 0xC66C2, 0xC66C2..0xC681F, 350 B) */
int tbc_fn_c66c2(void)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t in_BX = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_12 = 0;
    (void)bVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)in_BX;
    (void)iVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)uStack_12;
  if (*(int *)(uintptr_t)(0xb22a) == -2) {
    if (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) == *(int *)(uintptr_t)(0xb494)) {
      if (*(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) + 4U < *(uint16_t *)(uintptr_t)(0xb494)) {
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) = *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) + 4U;
      }
    }
    else if (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) < *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e)) {
      *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) = *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) + 0x14;
    }
  }
  else if (*(int *)(uintptr_t)(0xb22a) != 0) {
    iVar2 = *(int *)(uintptr_t)(0xa7aa) + *(int *)(uintptr_t)(0xa7b0);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x15e) >> 0x10);
    uStack_12 = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e);
    if (*(int *)(uintptr_t)(0x63ec) != 0) {
      uStack_12 = uStack_12 >> 3;
    }
    if (2 < uStack_12) {
      for (iVar5 = *(int *)(uintptr_t)(0xa7aa); iVar5 < iVar2; iVar5 = iVar5 + 1) {
        if (*(int *)(uintptr_t)(0xb22a) != -1) {
          return 0;
        }
        tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar5 * 2 + -0x792c));
        bVar1 = *(uint8_t *)(uintptr_t)(in_BX + 1);
        uVar4 = (uint16_t)(uintptr_t)bVar1;
        if (bVar1 == 0xfe) {
          tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
        }
        else if ((bVar1 != 0xff) &&
                ((*(char *)(uintptr_t)(in_BX + 8) == '\0' || (*(char *)(uintptr_t)(uVar4 + 0xb496) != '\0')))) {
          tbc_call((const void *)tbc_fn_c611a, *(uint8_t *)(uintptr_t)(in_BX + 2));
          do {
            iVar3 = tbc_call((const void *)tbc_FUN_c000_1a20, 2);
          } while (iVar3 != 1);
          tbc_call((const void *)tbc_FUN_c000_199d, 2);
        }
        if ((*(int *)(uintptr_t)(0xa828) != 0) && (iVar3 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1), iVar3 != 0)) {
          return iVar3;
        }
        in_BX = uVar4;
      }
    }
  }
  return 0;
}

/** @brief tbc_fn_c6820 @ c000:6820 (phys 0xC6820, 0xC6820..0xC684D, 46 B) */
void tbc_fn_c6820(void)
{
    uint32_t uVar1 = 0;
    (void)uVar1;
  uVar1 = tbc_call((const void *)tbc_fn_c0dea, 4,0);
  tbc_call((const void *)tbc_fn_c0cd3, uVar1);
  return;
}

/** @brief tbc_fn_c684e @ c000:684e (phys 0xC684E, 0xC684E..0xC686C, 31 B) */
void tbc_fn_c684e(uint16_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) & ~param_1;
  return;
}

/** @brief tbc_fn_c686d @ c000:686d (phys 0xC686D, 0xC686D..0xC6889, 29 B) */
void tbc_fn_c686d(uint16_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) | param_1;
  return;
}

/** @brief tbc_fn_c688a @ c000:688a (phys 0xC688A, 0xC688A..0xC68A2, 25 B) */
void tbc_fn_c688a(uint16_t *param_1,uint16_t param_2,int param_3)
{
    uint16_t * puVar1 = 0;
    uint16_t * puVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)puVar2;
  puVar2 = (uint16_t *)(uintptr_t)(param_1);
  for (; param_3 != 0; param_3 = param_3 + -1) {
    puVar1 = puVar2;
    puVar2 = puVar2 + 1;
    *puVar1 = param_2;
  }
  return;
}

/** @brief tbc_fn_c68a3 @ c000:68a3 (phys 0xC68A3, 0xC68A3..0xC68C1, 31 B) */
void tbc_fn_c68a3(uint16_t *param_1,uint16_t *param_2,int param_3)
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
  puVar3 = (uint16_t *)(uintptr_t)(param_2);
  puVar4 = (uint16_t *)(uintptr_t)(param_1);
  for (; param_3 != 0; param_3 = param_3 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  return;
}

/** @brief tbc_fn_c68c2 @ c000:68c2 (phys 0xC68C2, 0xC68C2..0xC6A03, 322 B) */
void tbc_fn_c68c2(uint8_t *param_1,uint16_t param_2,uint16_t *param_3,uint16_t *param_4,uint16_t *param_5)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t * puVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint8_t * pbVar8 = 0;
    uint16_t * puVar9 = 0;
    uint16_t * puVar10 = 0;
    uint16_t * puVar11 = 0;
    uint16_t * puVar12 = 0;
    uint16_t * puVar13 = 0;
    uint16_t uVar14 = 0;
    uint16_t * puVar15 = 0;
    uint16_t uVar16 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)puVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)pbVar8;
    (void)puVar9;
    (void)puVar10;
    (void)puVar11;
    (void)puVar12;
    (void)puVar13;
    (void)uVar14;
    (void)puVar15;
    (void)uVar16;
  uVar14 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_5 >> 0x10);
  puVar10 = (uint16_t *)(uintptr_t)(param_5);
  puVar4 = puVar10;
  for (iVar2 = 0x100; iVar2 != 0; iVar2 = iVar2 + -1) {
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar1 = 0;
  }
  uVar16 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  pbVar8 = (uint8_t *)(uintptr_t)(param_1);
  uVar3 = param_2 >> 3;
  do {
    puVar10[*pbVar8] = puVar10[*pbVar8] + 1;
    puVar10[pbVar8[2]] = puVar10[pbVar8[2]] + 1;
    puVar10[pbVar8[4]] = puVar10[pbVar8[4]] + 1;
    puVar10[pbVar8[6]] = puVar10[pbVar8[6]] + 1;
    puVar10[pbVar8[8]] = puVar10[pbVar8[8]] + 1;
    puVar10[pbVar8[10]] = puVar10[pbVar8[10]] + 1;
    puVar10[pbVar8[0xc]] = puVar10[pbVar8[0xc]] + 1;
    puVar10[pbVar8[0xe]] = puVar10[pbVar8[0xe]] + 1;
    pbVar8 = pbVar8 + 0x10;
    uVar3 = uVar3 - 1;
  } while (uVar3 != 0);
  iVar2 = 0x100;
  puVar4 = puVar10;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
  } while (*puVar1 == 0);
  puVar11 = puVar4 + -1;
  puVar9 = puVar10 + 0xff;
  iVar2 = 0x100;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    puVar1 = puVar9;
    puVar9 = puVar9 + -1;
  } while (*puVar1 == 0);
  puVar12 = puVar9 + 1;
  puVar13 = (uint16_t *)(uintptr_t)(((uint16_t)(uintptr_t)puVar12 >> 1) + ((uint16_t)(uintptr_t)puVar11 >> 1));
  uVar3 = 1;
  if ((((puVar12 != puVar11) && (uVar3 = 2, *puVar13 != 0)) && (puVar12 != puVar13)) &&
     (puVar11 != puVar13)) {
    uVar3 = 3;
  }
  uVar6 = *puVar12;
  puVar15 = puVar9;
  while (uVar5 = uVar6, uVar6 = uVar5, puVar13 < puVar9) {
    while( true ) {
      puVar1 = puVar9;
      puVar9 = puVar9 + -1;
      uVar5 = *puVar1;
      if ((uVar5 == 0) || (uVar3 = uVar3 + 1, uVar5 <= uVar6)) break;
      uVar6 = uVar5;
      puVar15 = puVar9;
      if (puVar9 <= puVar13) goto LAB_c000_69a2;
    }
  }
LAB_c000_69a2:
  uVar6 = *puVar11;
  puVar9 = puVar4;
  while (uVar7 = uVar6, uVar6 = uVar7, puVar4 < puVar13) {
    while( true ) {
      puVar1 = puVar4;
      puVar4 = puVar4 + 1;
      uVar7 = *puVar1;
      if ((uVar7 == 0) || (uVar3 = uVar3 + 1, uVar7 <= uVar6)) break;
      uVar6 = uVar7;
      puVar9 = puVar4;
      if (puVar13 <= puVar4) goto LAB_c000_69c6;
    }
  }
LAB_c000_69c6:
  uVar3 = param_2 / uVar3 << 1;
  puVar4 = puVar9 + -1;
  if (uVar7 < uVar3) {
    puVar4 = puVar11;
  }
  *param_3 = (uint16_t)(uintptr_t)((int)(uintptr_t)puVar4 - (int)(uintptr_t)puVar10) >> 1;
  puVar4 = puVar15 + 1;
  if (uVar5 < uVar3) {
    puVar4 = puVar12;
  }
  *param_4 = (uint16_t)(uintptr_t)((int)(uintptr_t)puVar4 - (int)(uintptr_t)puVar10) >> 1;
  return;
}

/** @brief tbc_fn_c6a04 @ c000:6a04 (phys 0xC6A04, 0xC6A04..0xC6ACF, 204 B) */
uint16_t tbc_fn_c6a04(uint8_t *param_1,uint16_t param_2,uint16_t *param_3)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t * puVar6 = 0;
    uint8_t * pbVar7 = 0;
    uint16_t * puVar8 = 0;
    uint16_t * puVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t uVar11 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)uVar2;
    (void)puVar3;
    (void)iVar4;
    (void)uVar5;
    (void)puVar6;
    (void)pbVar7;
    (void)puVar8;
    (void)puVar9;
    (void)uVar10;
    (void)uVar11;
  uVar10 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  puVar9 = (uint16_t *)(uintptr_t)(param_3);
  puVar8 = puVar9;
  for (iVar4 = 0x100; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar3 = puVar8;
    puVar8 = puVar8 + 1;
    *puVar3 = 0;
  }
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  pbVar7 = (uint8_t *)(uintptr_t)(param_1);
  param_2 = param_2 >> 3;
  do {
    puVar9[*pbVar7] = puVar9[*pbVar7] + 1;
    puVar9[pbVar7[2]] = puVar9[pbVar7[2]] + 1;
    puVar9[pbVar7[4]] = puVar9[pbVar7[4]] + 1;
    puVar9[pbVar7[6]] = puVar9[pbVar7[6]] + 1;
    puVar9[pbVar7[8]] = puVar9[pbVar7[8]] + 1;
    puVar9[pbVar7[10]] = puVar9[pbVar7[10]] + 1;
    puVar9[pbVar7[0xc]] = puVar9[pbVar7[0xc]] + 1;
    puVar9[pbVar7[0xe]] = puVar9[pbVar7[0xe]] + 1;
    pbVar7 = pbVar7 + 0x10;
    param_2 = param_2 - 1;
  } while (param_2 != 0);
  iVar4 = 0x40;
  puVar6 = (uint16_t *)(uintptr_t)(0x2);
  uVar5 = 0;
  puVar8 = puVar9;
  do {
    if (uVar5 < *puVar8) {
      uVar5 = *puVar8;
      puVar6 = puVar8 + 1;
    }
    uVar2 = puVar8[1];
    if (uVar5 < uVar2) {
      uVar5 = uVar2;
      puVar6 = puVar8 + 2;
    }
    puVar1 = puVar8 + 3;
    uVar2 = puVar8[2];
    if (uVar5 < uVar2) {
      uVar5 = uVar2;
      puVar6 = puVar1;
    }
    puVar8 = puVar8 + 4;
    uVar2 = *puVar1;
    if (uVar5 < uVar2) {
      uVar5 = uVar2;
      puVar6 = puVar8;
    }
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return (uint16_t)(uintptr_t)((int)(uintptr_t)puVar6 + (-2 - (int)(uintptr_t)puVar9)) >> 1;
}

/** @brief tbc_fn_c6ad0 @ c000:6ad0 (phys 0xC6AD0, 0xC6AD0..0xC6B40, 113 B) */
uint16_t tbc_fn_c6ad0(uint8_t *param_1,int param_2,int param_3,uint16_t *param_4)
{
    uint8_t bVar1 = 0;
    uint8_t bVar2 = 0;
    uint8_t bVar3 = 0;
    uint8_t bVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint8_t * pbVar7 = 0;
    uint16_t uVar8 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)bVar1;
    (void)bVar2;
    (void)bVar3;
    (void)bVar4;
    (void)iVar5;
    (void)uVar6;
    (void)pbVar7;
    (void)uVar8;
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  pbVar7 = (uint8_t *)(uintptr_t)(param_1);
  iVar5 = 1 << ((char)param_2 - 2U & 0x1f);
  uVar6 = 0;
  while( true ) {
    bVar4 = *pbVar7;
    if ((bVar4 == 0) || (bVar4 == 0xff)) {
      return 1;
    }
    bVar1 = pbVar7[2];
    if (bVar1 == 0) {
      return 1;
    }
    if (bVar1 == 0xff) {
      return 1;
    }
    bVar2 = pbVar7[4];
    if (bVar2 == 0) {
      return 1;
    }
    if (bVar2 == 0xff) {
      return 1;
    }
    bVar3 = pbVar7[6];
    if (bVar3 == 0) {
      return 1;
    }
    if (bVar3 == 0xff) break;
    uVar6 = uVar6 + bVar4 + (uint16_t)(uintptr_t)bVar1 + (uint16_t)(uintptr_t)bVar2 + (uint16_t)(uintptr_t)bVar3;
    pbVar7 = pbVar7 + 8;
    iVar5 = iVar5 + -1;
    if (iVar5 == 0) {
      bVar4 = (uint8_t)(param_2 - param_3);
      if (param_2 - param_3 < 0) {
        uVar6 = uVar6 << (-bVar4 & 0x1f);
      }
      else {
        uVar6 = uVar6 >> (bVar4 & 0x1f);
      }
      *param_4 = uVar6;
      return 0;
    }
  }
  return 1;
}

/** @brief tbc_fn_c6b41 @ c000:6b41 (phys 0xC6B41, 0xC6B41..0xC6B9A, 90 B) */
uint32_t tbc_fn_c6b41(uint8_t *param_1,uint16_t param_2,uint16_t *param_3,uint16_t param_4,int param_5, int param_6,uint16_t param_7,uint16_t param_8,int param_9)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    bool bVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)param_9;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)bVar5;
  do {
    uVar2 = ((uint16_t)(uintptr_t)param_1[param_6 * 2] - (uint16_t)*param_1) * 0x40;
    param_1 = param_1 + 2;
    bVar5 = CARRY2(param_7,uVar2);
    param_7 = param_7 + uVar2;
    param_8 = param_8 + ((int)(uintptr_t)uVar2 >> 0xf) + (uint16_t)(uintptr_t)bVar5;
    uVar2 = param_7;
    iVar3 = param_5;
    uVar4 = param_8;
    do {
      uVar1 = uVar4 & 1;
      uVar4 = (int)(uintptr_t)uVar4 >> 1;
      uVar2 = uVar2 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    *param_3 = uVar2;
    param_3 = param_3 + 1;
    param_9 = param_9 + -1;
  } while (param_9 != 0);
  return CONCAT22(param_8,param_7);
}

/** @brief tbc_fn_c6b9b @ c000:6b9b (phys 0xC6B9B, 0xC6B9B..0xC6BED, 83 B) */
uint32_t tbc_fn_c6b9b(int *param_1,uint16_t param_2,uint16_t *param_3,uint16_t param_4,int param_5, int param_6,uint16_t param_7,uint16_t param_8,int param_9)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    bool bVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    (void)param_9;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)bVar5;
  do {
    uVar2 = param_1[param_6] - *param_1;
    param_1 = param_1 + 1;
    bVar5 = CARRY2(param_7,uVar2);
    param_7 = param_7 + uVar2;
    param_8 = param_8 + ((int)(uintptr_t)uVar2 >> 0xf) + (uint16_t)(uintptr_t)bVar5;
    uVar2 = param_7;
    iVar3 = param_5;
    uVar4 = param_8;
    do {
      uVar1 = uVar4 & 1;
      uVar4 = (int)(uintptr_t)uVar4 >> 1;
      uVar2 = uVar2 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    *param_3 = uVar2;
    param_3 = param_3 + 1;
    param_9 = param_9 + -1;
  } while (param_9 != 0);
  return CONCAT22(param_8,param_7);
}

/** @brief tbc_fn_c6bee @ c000:6bee (phys 0xC6BEE, 0xC6BEE..0xC6CB8, 203 B) */
void tbc_fn_c6bee(int param_1,uint8_t *param_2,uint16_t param_3,int param_4,uint16_t param_5, uint16_t param_6)
{
    uint16_t uVar1 = 0;
    uint8_t * pbVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_CS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)uVar1;
    (void)pbVar2;
    (void)uVar3;
    (void)unaff_CS;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  pbVar2 = (uint8_t *)(uintptr_t)(param_2);
  if (param_3 == *param_2) {
    *(uint16_t *)(uintptr_t)(pbVar2 + 0x4a) = param_5;
    *(uint16_t *)(uintptr_t)(pbVar2 + 0x4c) = param_6;
    if ((pbVar2[0x26] != 0) && (param_4 == 0)) {
      *(uint16_t *)(uintptr_t)(pbVar2 + 0x34) = param_5;
      *(uint16_t *)(uintptr_t)(pbVar2 + 0x36) = param_6;
      tbc_call((const void *)tbc_fn_ce382, pbVar2,uVar3);
      if (param_1 == *(int *)(uintptr_t)(pbVar2 + 0x3e)) {
        *(uint16_t *)(uintptr_t)(pbVar2 + 0x40) = param_5;
        *(uint16_t *)(uintptr_t)(pbVar2 + 0x42) = param_6;
        tbc_call((const void *)tbc_fn_ce355, pbVar2,uVar3);
      }
    }
  }
  else {
    if (param_3 == 0) {
      unaff_CS = 0xca77;
      tbc_call((const void *)tbc_oper_debug_trap_handler);
    }
    if ((pbVar2[9] == 0) || (pbVar2[0x14] != 0)) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
    }
    *(uint16_t *)(uintptr_t)(pbVar2 + 0x16) = param_5;
    *(uint16_t *)(uintptr_t)(pbVar2 + 0x18) = param_6;
    uVar1 = tbc_call((const void *)tbc_fn_cabe9, *(uint16_t *)(uintptr_t)(pbVar2 + 0x1c));
    *(uint16_t *)(uintptr_t)(pbVar2 + 0x1a) = uVar1;
  }
  return;
}

/** @brief tbc_fn_c6cba @ c000:6cba (phys 0xC6CBA, 0xC6CBA..0xC6D2A, 113 B) */
void tbc_fn_c6cba(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    bool bVar2 = 0;
    bool bVar3 = 0;
    uint8_t local_12 [2] = {0};
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    int iStack_c = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_SS;
    (void)bVar2;
    (void)bVar3;
    (void)local_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)iStack_c;
    (void)iStack_a;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c724b, local_12,unaff_SS);
  iStack_c = uStack_10 + 0x50;
  bVar2 = CARRY2(uStack_e,(uint16_t)(uintptr_t)(0xffaf < uStack_10));
  iStack_a = uStack_e + (0xffaf < uStack_10);
  bVar3 = iStack_a == 0;
  tbc_call((const void *)tbc_fn_c0e2b, 0x1dce,0);
  if (!bVar2 && !bVar3) {
    iStack_c = 0x1dce;
    iStack_a = 0;
  }
  *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 6) = iStack_c;
  *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 8) = iStack_a;
  return;
}

/** @brief tbc_fn_c6d2b @ c000:6d2b (phys 0xC6D2B, 0xC6D2B..0xC6F85, 603 B) */
void tbc_fn_c6d2b(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_20 = 0;
    uint16_t uStack_1e = 0;
    int iStack_1c = 0;
    uint16_t local_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint8_t local_14 [6] = {0};
    uint8_t local_e [12] = {0};
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_20;
    (void)uStack_1e;
    (void)iStack_1c;
    (void)local_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)local_14;
    (void)local_e;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar3 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c740e, local_e,unaff_SS);
  tbc_call((const void *)tbc_fn_c743b, local_14,unaff_SS);
  tbc_call((const void *)tbc_fn_c724b, &local_20,unaff_SS);
  tbc_call((const void *)tbc_fn_c72b7, &local_20,unaff_SS);
  if ((iStack_1c < 0) || (iVar2 = tbc_call((const void *)tbc_fn_c721a, local_20,uStack_1e,iStack_1c), iVar2 < 0)) {
    *(uint16_t *)(uintptr_t)(iVar3 + 10) = *(uint16_t *)(uintptr_t)(0xb43c);
    uVar1 = *(uint16_t *)(uintptr_t)(0xb440);
    *(uint16_t *)(uintptr_t)(iVar3 + 0xc) = *(uint16_t *)(uintptr_t)(0xb43e);
    *(uint16_t *)(uintptr_t)(iVar3 + 0xe) = uVar1;
    if (-1 < *(int *)(uintptr_t)(iVar3 + 0x20)) {
      *(uint16_t *)(uintptr_t)(iVar3 + 0x20) = 0;
    }
  }
  else {
    tbc_call((const void *)tbc_fn_c724b, &local_1a,unaff_SS);
    tbc_call((const void *)tbc_fn_c72b7, &local_1a,unaff_SS);
    iVar2 = tbc_call((const void *)tbc_fn_c721a, local_20,uStack_1e,iStack_1c);
    if (iVar2 < 1) {
      *(uint16_t *)(uintptr_t)(iVar3 + 10) = local_20;
      *(uint16_t *)(uintptr_t)(iVar3 + 0xc) = uStack_1e;
      *(int *)(uintptr_t)(iVar3 + 0xe) = iStack_1c;
    }
    else {
      *(uint16_t *)(uintptr_t)(iVar3 + 10) = local_1a;
      *(uint16_t *)(uintptr_t)(iVar3 + 0xc) = uStack_18;
      *(uint16_t *)(uintptr_t)(iVar3 + 0xe) = uStack_16;
    }
    tbc_call((const void *)tbc_fn_c7290, &local_1a,unaff_SS);
    if (*(int *)(uintptr_t)(0xb416) == 0) {
      if (*(int *)(uintptr_t)(0xb414) == 0) {
        if (*(int *)(uintptr_t)(0xb412) == 0) {
          local_1a = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_c7376, &local_1a,unaff_SS);
        }
      }
      else {
        local_1a = tbc_call((const void *)tbc_fn_c7494, local_1a,uStack_18,uStack_16);
      }
    }
    else {
      local_1a = tbc_call((const void *)tbc_fn_c0e3c, *(uint16_t *)(uintptr_t)(0xb414),*(uint16_t *)(uintptr_t)(0xb416));
    }
    *(uint16_t *)(uintptr_t)(iVar3 + 0x20) = local_1a;
    tbc_call((const void *)tbc_fn_c743b, local_14,unaff_SS);
    tbc_call((const void *)tbc_fn_c724b, iVar3 + 10,uVar4);
  }
  tbc_call((const void *)tbc_fn_c6cba, iVar3 + 10,uVar4);
  return;
}

/** @brief tbc_fn_c6f86 @ c000:6f86 (phys 0xC6F86, 0xC6F86..0xC701A, 149 B) */
void tbc_fn_c6f86(void)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t in_BX = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)uVar1;
    (void)uVar2;
    (void)in_BX;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)iStack_a;
  if (*(int *)(uintptr_t)(0xa7ae) == 0) {
    if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a4)) {
      *(uint16_t *)(uintptr_t)(0xb402) = 1;
      *(uint16_t *)(uintptr_t)(0xb3fe) = 0xb43c;
      *(uint16_t *)(uintptr_t)(0xb400) = unaff_DS;
    }
    else {
      *(uint16_t *)(uintptr_t)(0xb402) = 0;
      if (*(int *)(uintptr_t)(0xa7b0) == 0) {
        in_BX = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7ac) * 2 + -0x7588);
        iStack_a = (int)(uintptr_t)in_BX >> 4;
        in_BX = in_BX & 0xf;
        if (in_BX == 5) {
          tbc_call((const void *)tbc_fn_c62ac, iStack_a);
          iStack_a = *(int *)(uintptr_t)(in_BX + 0x3e);
        }
      }
      else {
        iStack_a = *(int *)(uintptr_t)(*(int *)(uintptr_t)(0xa7aa) * 2 + -0x792c);
      }
      tbc_call((const void *)tbc_fn_c62ac, iStack_a);
      *(int *)(uintptr_t)(0xb3fe) = in_BX + 10;
      *(uint16_t *)(uintptr_t)(0xb400) = unaff_ES;
    }
  }
  else {
    *(uint16_t *)(uintptr_t)(0xb3fe) = 0xb446;
    *(uint16_t *)(uintptr_t)(0xb400) = unaff_DS;
    *(uint16_t *)(uintptr_t)(0xb402) = 2;
    uVar1 = *(uint16_t *)(uintptr_t)(0xa7a2);
    uVar2 = *(uint16_t *)(uintptr_t)(0xa7a6);
    if (uVar1 <= uVar2) {
      tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a8) * 2 + -0x7de0));
    }
    tbc_call((const void *)tbc_fn_c70f7, uVar1 > uVar2);
  }
  *(uint16_t *)(uintptr_t)(0x63ec) = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x7308) & 0x80;
  return;
}

/** @brief tbc_fn_c701b @ c700:001b (phys 0xC701B, 0xC701B..0xC708E, 116 B) */
void tbc_fn_c701b(void)
{
    int iVar1 = 0;
    uint16_t in_BX = 0;
    int unaff_BP = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool in_CF = 0;
    bool in_ZF = 0;
    (void)iVar1;
    (void)in_BX;
    (void)unaff_BP;
    (void)unaff_ES;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)in_CF;
    (void)in_ZF;
  if (in_CF || in_ZF) {
    iVar1 = *(int *)(uintptr_t)(*(int *)(uintptr_t)(0xa7ac) * 2 + -0x7588);
    *(int *)(uintptr_t)(unaff_BP + -0xc) = iVar1;
    iVar1 = iVar1 >> 4;
    *(int *)(uintptr_t)(unaff_BP + -8) = iVar1;
    in_BX = *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) & 0xf;
    if (in_BX == 5) {
      tbc_call((const void *)tbc_fn_c62ac, iVar1);
      *(uint16_t *)(uintptr_t)(unaff_BP + -0x10) = in_BX;
      *(uint16_t *)(uintptr_t)(unaff_BP + -0xe) = unaff_ES;
      *(uint16_t *)(uintptr_t)(unaff_BP + -8) = *(uint16_t *)(uintptr_t)(in_BX + 0x3e);
    }
  }
  else {
    *(uint16_t *)(uintptr_t)(unaff_BP + -8) = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7aa) * 2 + -0x792c);
  }
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(unaff_BP + -8));
  *(uint16_t *)(uintptr_t)(unaff_BP + -0x10) = in_BX;
  *(uint16_t *)(uintptr_t)(unaff_BP + -0xe) = unaff_ES;
  *(int *)(uintptr_t)(0xb3fe) = in_BX + 10;
  *(uint16_t *)(uintptr_t)(0xb400) = unaff_ES;
  *(uint16_t *)(uintptr_t)(0x63ec) = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x7308) & 0x80;
  return;
}

/** @brief tbc_fn_c708f @ c000:708f (phys 0xC708F, 0xC708F..0xC70A6, 24 B) */
int tbc_fn_c708f(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_c774a, (int)*(uint32_t *)(uintptr_t)(0xb3fe),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0xb3fe) >> 0x10));
  while (iVar2 = tbc_call((const void *)tbc_fn_c794d, 1), iVar2 == -1) {
    tbc_call((const void *)tbc_fn_c7514);
    uVar1 = *(uint16_t *)(uintptr_t)(0xb232);
    *(uint16_t *)(uintptr_t)(0xb234) = *(uint16_t *)(uintptr_t)(0xb230);
    *(uint16_t *)(uintptr_t)(0xb236) = uVar1;
  }
  if (iVar2 == 0) {
    if ((*(int *)(uintptr_t)(0xb238) != 0) && (*(int *)(uintptr_t)(0xb23a) == 0)) {
      tbc_call((const void *)tbc_fn_c7537);
    }
    iVar2 = 0;
  }
  return iVar2;
}

/** @brief tbc_fn_c70a7 @ c700:00a7 (phys 0xC70A7, 0xC70A7..0xC70F6, 80 B) */
int tbc_fn_c70a7(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack0002 = 0;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
    (void)uStack0002;
  while( true ) {
    uStack0002 = 1;
    iVar2 = tbc_call((const void *)tbc_fn_c794d, 1);
    if (iVar2 != -1) break;
    uStack0002 = 0xc774;
    tbc_call((const void *)tbc_fn_c7514);
    uVar1 = *(uint16_t *)(uintptr_t)(0xb232);
    *(uint16_t *)(uintptr_t)(0xb234) = *(uint16_t *)(uintptr_t)(0xb230);
    *(uint16_t *)(uintptr_t)(0xb236) = uVar1;
  }
  if (iVar2 == 0) {
    if ((*(int *)(uintptr_t)(0xb238) != 0) && (*(int *)(uintptr_t)(0xb23a) == 0)) {
      uStack0002 = 0xc774;
      tbc_call((const void *)tbc_fn_c7537);
    }
    iVar2 = 0;
  }
  return iVar2;
}

/** @brief tbc_fn_c70f7 @ c000:70f7 (phys 0xC70F7, 0xC70F7..0xC7218, 289 B) */
void tbc_fn_c70f7(int param_1,uint32_t param_2)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  tbc_call((const void *)tbc_ic86_memcpy_lower, (int)(uintptr_t)param_2,(int)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10),0xb446,unaff_DS,10);
  if (*(int *)(uintptr_t)(0xc10) == 0) {
    *(uint16_t *)(uintptr_t)(0xb408) = 0x800;
  }
  else {
    if (*(uint16_t *)(uintptr_t)(param_1 * 2 + -0x4bfc) < 0x801) {
      uVar2 = *(uint16_t *)(uintptr_t)(param_1 * 2 + -0x4bfc);
    }
    else {
      uVar2 = 0x800;
    }
    *(uint16_t *)(uintptr_t)(0xb408) = uVar2;
  }
  tbc_call((const void *)tbc_ic86_memcpy_lower, param_1 * 6 + -0x4bdc,unaff_DS,0xb430,unaff_DS,6);
  if (*(int *)(uintptr_t)(0xb408) == *(int *)(uintptr_t)(param_1 * 2 + -0x4bfc)) {
    tbc_call((const void *)tbc_ic86_memcpy_lower, param_1 * 6 + -0x4bf4,unaff_DS,0xb418,unaff_DS,6);
  }
  else {
    tbc_call((const void *)tbc_fn_c7376, 0xb418,unaff_DS);
    tbc_call((const void *)tbc_fn_c743b, &local_e,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_c721a, local_e,uStack_c,uStack_a);
    if (iVar1 != 0) {
      tbc_call((const void *)tbc_ic86_memcpy_lower, param_1 * 6 + -0x4bf4,unaff_DS,0xb418,unaff_DS,6);
      *(uint16_t *)(uintptr_t)(0xb408) = *(uint16_t *)(uintptr_t)(param_1 * 2 + -0x4bfc);
    }
  }
  return;
}

/** @brief tbc_fn_c721a @ c000:721a (phys 0xC721A, 0xC721A..0xC724A, 49 B) */
uint16_t tbc_fn_c721a(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5,uint16_t param_6)
{
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)uVar1;
  if (param_6 < param_3) {
LAB_c000_7241:
    uVar1 = 1;
  }
  else {
    if (param_6 <= param_3) {
      if (param_5 < param_2) goto LAB_c000_7241;
      if (param_5 <= param_2) {
        if (param_4 < param_1) goto LAB_c000_7241;
        if (param_4 <= param_1) {
          return 0;
        }
      }
    }
    uVar1 = 0xffff;
  }
  return uVar1;
}

/** @brief tbc_fn_c724b @ c000:724b (phys 0xC724B, 0xC724B..0xC7271, 39 B) */
void tbc_fn_c724b(int *param_1,uint16_t param_2,uint16_t param_3,int param_4,uint16_t param_5,uint16_t param_6, int param_7)
{
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)uVar1;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  *param_1 = param_2 + param_5;
  ((int *)(uintptr_t)(param_1))[1] = param_3 + param_6 + (uint16_t)(uintptr_t)CARRY2(param_2,param_5);
  ((int *)(uintptr_t)(param_1))[2] =
       param_4 + param_7 +
       (uint16_t)(uintptr_t)(CARRY2(param_3,param_6) || CARRY2(param_3 + param_6,(uint16_t)(uintptr_t)CARRY2(param_2,param_5)));
  return;
}

/** @brief tbc_fn_c7272 @ c000:7272 (phys 0xC7272, 0xC7272..0xC728F, 30 B) */
void tbc_fn_c7272(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar4 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar5;
    (void)uVar4;
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar2 = *param_1;
  *param_1 = *param_1 + param_2;
  puVar1 = (uint16_t *)(uintptr_t)(param_1) + 1;
  uVar3 = *puVar1;
  uVar4 = *puVar1;
  *puVar1 = uVar4 + param_3 + (uint16_t)(uintptr_t)CARRY2(uVar2,param_2);
  puVar1 = (uint16_t *)(uintptr_t)(param_1) + 2;
  *puVar1 = *puVar1 + param_4 +
            (uint16_t)(uintptr_t)(CARRY2(uVar3,param_3) || CARRY2(uVar4 + param_3,(uint16_t)(uintptr_t)CARRY2(uVar2,param_2)));
  return;
}

/** @brief tbc_fn_c7290 @ c000:7290 (phys 0xC7290, 0xC7290..0xC72B6, 39 B) */
void tbc_fn_c7290(int *param_1,uint16_t param_2,uint16_t param_3,int param_4,uint16_t param_5,uint16_t param_6, int param_7)
{
    uint16_t uVar1 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)param_7;
    (void)uVar1;
  uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  *param_1 = param_2 - param_5;
  ((int *)(uintptr_t)(param_1))[1] = (param_3 - param_6) - (uint16_t)(uintptr_t)(param_2 < param_5);
  ((int *)(uintptr_t)(param_1))[2] =
       (param_4 - param_7) -
       (uint16_t)(uintptr_t)(param_3 < param_6 || param_3 - param_6 < (uint16_t)(uintptr_t)(param_2 < param_5));
  return;
}

/** @brief tbc_fn_c72b7 @ c000:72b7 (phys 0xC72B7, 0xC72B7..0xC72D4, 30 B) */
void tbc_fn_c72b7(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar4 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar5;
    (void)uVar4;
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar2 = *param_1;
  *param_1 = *param_1 - param_2;
  puVar1 = (uint16_t *)(uintptr_t)(param_1) + 1;
  uVar3 = *puVar1;
  uVar4 = *puVar1;
  *puVar1 = (uVar4 - param_3) - (uint16_t)(uintptr_t)(uVar2 < param_2);
  puVar1 = (uint16_t *)(uintptr_t)(param_1) + 2;
  *puVar1 = (*puVar1 - param_4) -
            (uint16_t)(uintptr_t)(uVar3 < param_3 || uVar4 - param_3 < (uint16_t)(uintptr_t)(uVar2 < param_2));
  return;
}

/** @brief tbc_fn_c72d5 @ c000:72d5 (phys 0xC72D5, 0xC72D5..0xC7308, 52 B) */
uint32_t tbc_fn_c72d5(uint16_t param_1,uint16_t param_2)
{
    long lVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    (void)param_1;
    (void)param_2;
    (void)lVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
  iVar2 = (int)(uintptr_t)((uint32_t)(uintptr_t)param_1 * 0x7a12);
  lVar1 = (uint32_t)(uintptr_t)param_2 * 0x7a12 + ((uint32_t)(uintptr_t)param_1 * 0x7a12 >> 0x10);
  iVar3 = (int)(uintptr_t)lVar1;
  uVar4 = iVar3 * 2 | (uint16_t)(uintptr_t)(iVar2 < 0);
  uVar5 = uVar4 << 1 | (uint16_t)(uintptr_t)(iVar2 << 1 < 0);
  uVar6 = uVar5 << 1 | (uint16_t)(uintptr_t)(iVar2 << 2 < 0);
  return CONCAT22(((((int)(uintptr_t)((uint32_t)(uintptr_t)lVar1 >> 0x10) * 2 | (uint16_t)(uintptr_t)(iVar3 < 0)) << 1 |
                   (uint16_t)(uintptr_t)((int)(uintptr_t)uVar4 < 0)) << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar5 < 0)) << 1 |
                  (uint16_t)(uintptr_t)((int)(uintptr_t)uVar6 < 0),uVar6 << 1 | (uint16_t)(uintptr_t)(iVar2 << 3 < 0));
}

/** @brief tbc_fn_c7309 @ c000:7309 (phys 0xC7309, 0xC7309..0xC7375, 108 B) */
void tbc_fn_c7309(int param_1,char param_2,uint16_t param_3,uint16_t param_4)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    char cVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    bool bVar8 = 0;
    bool bVar9 = 0;
    uint32_t _param_2 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)uVar2;
    (void)cVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)bVar8;
    (void)bVar9;
    (void)_param_2;
  cVar3 = param_2;
  iVar4 = 0x10;
  do {
    uVar6 = param_3;
    uVar5 = param_4;
    iVar4 = iVar4 + 1;
    param_4 = uVar5 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar6 < 0);
    param_3 = uVar6 << 1;
  } while ((int)(uintptr_t)uVar5 >= 0);
  param_4 = uVar5 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar5 < 0) << 0xf;
  param_3 = uVar6 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar6 < 0 != 0) << 0xf;
  _param_2 = 0;
  uVar7 = 0;
  uVar5 = 0;
  uVar6 = param_1 << (cVar3 - 8U & 0x1f);
  do {
    if ((param_4 < uVar6) ||
       ((param_4 <= uVar6 && ((param_3 < uVar5 || ((param_3 <= uVar5 && (_param_2 <= uVar7)))))))) {
      bVar8 = uVar7 < _param_2;
      uVar7 = uVar7 - _param_2;
      bVar9 = uVar5 < param_3;
      uVar1 = uVar5 - param_3;
      uVar5 = uVar1 - bVar8;
      uVar6 = (uVar6 - param_4) - (uint16_t)(uintptr_t)(bVar9 || uVar1 < bVar8);
    }
    uVar2 = param_4 & 1;
    param_4 = param_4 >> 1;
    uVar1 = param_3 & 1;
    param_3 = param_3 >> 1 | (uint16_t)(uintptr_t)(uVar2 != 0) << 0xf;
    _param_2 = _param_2 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return;
}

/** @brief tbc_fn_c7376 @ c000:7376 (phys 0xC7376, 0xC7376..0xC739E, 41 B) */
void tbc_fn_c7376(uint16_t *param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5)
{
    uint32_t uVar1 = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  ((uint16_t *)(uintptr_t)(param_1))[2] = param_4 / param_5;
  uVar1 = (uint32_t)(uintptr_t)param_4 % (uint32_t)(uintptr_t)param_5 << 0x10 | (uint32_t)(uintptr_t)param_3;
  ((uint16_t *)(uintptr_t)(param_1))[1] = (int)(uintptr_t)(uVar1 / param_5);
  *param_1 = (int)(uintptr_t)((uVar1 % (uint32_t)(uintptr_t)param_5 << 0x10 | (uint32_t)(uintptr_t)param_2) / (uint32_t)(uintptr_t)param_5);
  return;
}

/** @brief tbc_fn_c739f @ c000:739f (phys 0xC739F, 0xC739F..0xC73B8, 26 B) */
uint32_t tbc_fn_c739f(uint16_t param_1,uint16_t param_2,uint16_t param_3)
{
    (void)param_1;
    (void)param_2;
    (void)param_3;
  return CONCAT22(param_2 / param_3,
                  (int)(uintptr_t)(((uint32_t)(uintptr_t)param_2 % (uint32_t)(uintptr_t)param_3 << 0x10 | (uint32_t)(uintptr_t)param_1) / (uint32_t)(uintptr_t)param_3)
                 );
}

/** @brief tbc_fn_c73b9 @ c000:73b9 (phys 0xC73B9, 0xC73B9..0xC740D, 85 B) */
uint32_t tbc_fn_c73b9(uint16_t param_1,uint16_t param_2,uint16_t param_3)
{
    int iVar1 = 0;
    bool bVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)bVar2;
  if ((int)(uintptr_t)param_3 < 0) {
    param_3 = -param_3;
    if (-1 < (int)(uintptr_t)param_2) goto LAB_c000_73e4;
    bVar2 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(param_2 + bVar2);
  }
  else if ((int)(uintptr_t)param_2 < 0) {
    bVar2 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(param_2 + bVar2);
LAB_c000_73e4:
    iVar1 = (int)(uintptr_t)(((uint32_t)(uintptr_t)param_2 % (uint32_t)(uintptr_t)param_3 << 0x10 | (uint32_t)(uintptr_t)param_1) / (uint32_t)(uintptr_t)param_3);
    return CONCAT22(-(param_2 / param_3 + (uint16_t)(uintptr_t)(iVar1 != 0)),-iVar1);
  }
  return CONCAT22(param_2 / param_3,
                  (int)(uintptr_t)(((uint32_t)(uintptr_t)param_2 % (uint32_t)(uintptr_t)param_3 << 0x10 | (uint32_t)(uintptr_t)param_1) / (uint32_t)(uintptr_t)param_3)
                 );
}

/** @brief tbc_fn_c740e @ c000:740e (phys 0xC740E, 0xC740E..0xC743A, 45 B) */
void tbc_fn_c740e(uint16_t *param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,int param_5)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
  if (param_5 != 0) {
    do {
      uVar2 = param_4 & 1;
      param_4 = param_4 >> 1;
      uVar1 = param_3 & 1;
      param_3 = param_3 >> 1 | (uint16_t)(uintptr_t)(uVar2 != 0) << 0xf;
      param_2 = param_2 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
      param_5 = param_5 + -1;
    } while (param_5 != 0);
  }
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  *param_1 = param_2;
  ((uint16_t *)(uintptr_t)(param_1))[1] = param_3;
  ((uint16_t *)(uintptr_t)(param_1))[2] = param_4;
  return;
}

/** @brief tbc_fn_c743b @ c000:743b (phys 0xC743B, 0xC743B..0xC746C, 50 B) */
void tbc_fn_c743b(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4,uint16_t param_5)
{
    long lVar1 = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)lVar1;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  *param_1 = (int)(uintptr_t)((uint32_t)(uintptr_t)param_5 * (uint32_t)(uintptr_t)param_2);
  lVar1 = (uint32_t)(uintptr_t)param_5 * (uint32_t)(uintptr_t)param_3 + ((uint32_t)(uintptr_t)param_5 * (uint32_t)(uintptr_t)param_2 >> 0x10);
  ((uint16_t *)(uintptr_t)(param_1))[1] = (int)(uintptr_t)lVar1;
  ((uint16_t *)(uintptr_t)(param_1))[2] = param_5 * param_4 + (int)(uintptr_t)((uint32_t)(uintptr_t)lVar1 >> 0x10);
  return;
}

/** @brief tbc_fn_c746d @ c000:746d (phys 0xC746D, 0xC746D..0xC7493, 39 B) */
void tbc_fn_c746d(int *param_1)
{
    int iVar1 = 0;
    int * piVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)iVar1;
    (void)piVar2;
    (void)uVar3;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  piVar2 = (int *)(uintptr_t)(param_1);
  iVar1 = *param_1;
  *param_1 = -*param_1;
  iVar1 = piVar2[1] + (uint16_t)(uintptr_t)(iVar1 != 0);
  piVar2[1] = -iVar1;
  piVar2[2] = -(piVar2[2] + (uint16_t)(uintptr_t)(iVar1 != 0));
  return;
}

/** @brief tbc_fn_c7494 @ c000:7494 (phys 0xC7494, 0xC7494..0xC74D3, 64 B) */
uint16_t tbc_fn_c7494(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
  do {
    if (param_3 == 0) {
      uVar3 = tbc_call((const void *)tbc_fn_c0e3c, param_4,param_5);
      return uVar3;
    }
    uVar2 = param_3 & 1;
    param_3 = param_3 >> 1;
    uVar1 = param_2 & 1;
    param_2 = param_2 >> 1 | (uint16_t)(uintptr_t)(uVar2 != 0) << 0xf;
    param_1 = param_1 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
    uVar1 = param_5 & 1;
    param_5 = param_5 >> 1;
    param_4 = param_4 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
  } while (param_5 != 0);
  return (int)(uintptr_t)((((uint32_t)(uintptr_t)param_3 % (uint32_t)(uintptr_t)param_4 << 0x10 | (uint32_t)(uintptr_t)param_2) % (uint32_t)(uintptr_t)param_4 << 0x10
               | (uint32_t)(uintptr_t)param_1) / (uint32_t)(uintptr_t)param_4);
}

/** @brief tbc_fn_c74d4 @ c000:74d4 (phys 0xC74D4, 0xC74D4..0xC7513, 64 B) */
void tbc_fn_c74d4(uint8_t *param_1,uint32_t param_2)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    char * pcVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)bVar1;
    (void)iVar2;
    (void)pcVar3;
  pcVar3 = (char *)(uintptr_t)((int)(uintptr_t)param_2 + 5);
  iVar2 = 6;
  do {
    bVar1 = *pcVar3 << 1 | *pcVar3 < '\0';
    *param_1 = bVar1;
    bVar1 = bVar1 << 1 | (char)bVar1 < '\0';
    *param_1 = bVar1;
    bVar1 = bVar1 << 1 | (char)bVar1 < '\0';
    *param_1 = bVar1;
    bVar1 = bVar1 << 1 | (char)bVar1 < '\0';
    *param_1 = bVar1;
    bVar1 = bVar1 << 1 | (char)bVar1 < '\0';
    *param_1 = bVar1;
    bVar1 = bVar1 << 1 | (char)bVar1 < '\0';
    *param_1 = bVar1;
    bVar1 = bVar1 << 1 | (char)bVar1 < '\0';
    *param_1 = bVar1;
    *param_1 = bVar1 << 1 | (char)bVar1 < '\0';
    pcVar3 = pcVar3 + -1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

/** @brief tbc_fn_c7514 @ c000:7514 (phys 0xC7514, 0xC7514..0xC7536, 35 B) */
void tbc_fn_c7514(void)
{
    uint16_t uVar1 = 0;
    uint16_t in_DX = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)in_DX;
    (void)unaff_DS;
  uVar1 = tbc_call((const void *)tbc_fn_cabb0);
  *(uint16_t *)(uintptr_t)(0xb230) = uVar1;
  *(uint16_t *)(uintptr_t)(0xb232) = in_DX;
  *(uint16_t *)(uintptr_t)(0xb22e) = *(uint16_t *)(uintptr_t)(0xb22a);
  *(uint16_t *)(uintptr_t)(0xb22c) = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e);
  return;
}

/** @brief tbc_fn_c7537 @ c000:7537 (phys 0xC7537, 0xC7537..0xC756B, 53 B) */
void tbc_fn_c7537(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xb238) = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0xb238) == 0);
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief tbc_fn_c756c @ c000:756c (phys 0xC756C, 0xC756C..0xC75F0, 133 B) */
bool tbc_fn_c756c(void)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar2 = 0;
    uint32_t uVar3 = 0;
    (void)uVar1;
    (void)unaff_DS;
    (void)uVar2;
    (void)uVar3;
  if ((*(int *)(uintptr_t)(0xb22c) == *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e)) &&
     (uVar2 = *(uint16_t *)(uintptr_t)(0xb22e) < *(uint16_t *)(uintptr_t)(0xb22a), *(uint16_t *)(uintptr_t)(0xb22e) == *(uint16_t *)(uintptr_t)(0xb22a))) {
    uVar3 = tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xb230),*(uint16_t *)(uintptr_t)(0xb232));
    tbc_call((const void *)tbc_fn_c0e2b, uVar3);
    if (!(bool)uVar2) {
      if (*(int *)(uintptr_t)(0xb238) == 0) {
        tbc_call((const void *)tbc_fn_c7537);
      }
      tbc_call((const void *)tbc_fn_c7514);
    }
  }
  else {
    if ((*(int *)(uintptr_t)(0xb238) != 0) && (*(int *)(uintptr_t)(0xb23a) == 0)) {
      tbc_call((const void *)tbc_fn_c7537);
    }
    tbc_call((const void *)tbc_fn_c7514);
    uVar1 = *(uint16_t *)(uintptr_t)(0xb232);
    *(uint16_t *)(uintptr_t)(0xb234) = *(uint16_t *)(uintptr_t)(0xb230);
    *(uint16_t *)(uintptr_t)(0xb236) = uVar1;
  }
  return *(int *)(uintptr_t)(0xb238) == 0;
}

/** @brief tbc_fn_c75f2 @ c000:75f2 (phys 0xC75F2, 0xC75F2..0xC7748, 343 B) */
void tbc_fn_c75f2(void)
{
    char cVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t in_stack_00000010 = 0;
    uint16_t in_stack_00000012 = 0;
    uint16_t in_stack_00000014 = 0;
    uint16_t in_stack_00000016 = 0;
    int in_stack_00000018 = 0;
    int in_stack_0000001a = 0;
    uint16_t in_stack_0000001c = 0;
    uint16_t uStack_10 = 0;
    uint8_t stack0x0004 = 0;
    uint8_t stack0x000a = 0;
    (void)cVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)in_stack_00000010;
    (void)in_stack_00000012;
    (void)in_stack_00000014;
    (void)in_stack_00000016;
    (void)in_stack_00000018;
    (void)in_stack_0000001a;
    (void)in_stack_0000001c;
    (void)uStack_10;
    (void)stack0x0004;
    (void)stack0x000a;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x2c) = in_stack_0000001c;
  *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7700) = *(uint8_t *)(uintptr_t)(0xb460);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x20) = *(uint16_t *)(uintptr_t)(0xb45e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x36) = *(uint16_t *)(uintptr_t)(0xc032);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x24) = *(uint16_t *)(uintptr_t)(0xc030);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4004;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 2) = in_stack_00000016;
  if (in_stack_0000001a == 0) {
    in_stack_0000001a = 0;
  }
  else {
    in_stack_00000018 = in_stack_00000018 << 3;
    in_stack_0000001a = 0x800;
  }
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 4) = in_stack_00000018;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c) = 0x5003;
  tbc_call((const void *)tbc_fn_c746d, &stack0x0004,unaff_SS);
  tbc_call((const void *)tbc_fn_c746d, &stack0x000a,unaff_SS);
  cVar1 = (char)in_stack_00000010;
  tbc_call((const void *)tbc_fn_c2e85, &stack0x000a,unaff_SS);
  tbc_call((const void *)tbc_FUN_c000_a8b5);
  uStack_10 = CONCAT11(-((char)in_stack_00000014 + '\x01'),-cVar1);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = uStack_10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x40) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = uStack_10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x46) = 0;
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c) = *(int *)(uintptr_t)(0xf6) + in_stack_0000001a + 0x5406;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(uint16_t *)(uintptr_t)(0xb474);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7080) = *(uint16_t *)(uintptr_t)(0xb492);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14) = 0;
  *(uint16_t *)(uintptr_t)(0xb22a) = 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0xe006;
  tbc_call((const void *)tbc_FUN_c000_a8b7);
  return;
}

/** @brief tbc_fn_c774a @ c000:774a (phys 0xC774A, 0xC774A..0xC7912, 455 B) */
void tbc_fn_c774a(uint32_t param_1,int param_2)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar3 = 0;
    bool bVar4 = 0;
    uint8_t uVar5 = 0;
    uint32_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint8_t local_1c [2] = {0};
    uint16_t uStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    int iStack_10 = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar3;
    (void)bVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)local_1c;
    (void)uStack_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)iStack_10;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  tbc_call((const void *)tbc_fn_c7290, &local_e,unaff_SS);
  uStack_16 = *(uint16_t *)(uintptr_t)(0xc038);
  uStack_12 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_1 + 6);
  iStack_10 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 8);
  uStack_14 = 0;
  if (*(int *)(uintptr_t)(0xf4) != 0) {
    iVar1 = param_2 * 6;
    uVar3 = false;
    if ((*(int *)(uintptr_t)(iVar1 + -0x4bd8) == 0) &&
       (tbc_call((const void *)tbc_fn_c0e2b, *(uint16_t *)(uintptr_t)(iVar1 + -0x4bdc),*(uint16_t *)(uintptr_t)(iVar1 + -0x4bda)),
       (bool)uVar3)) {
      uVar7 = 3;
      uVar2 = 0xffff;
      tbc_call((const void *)tbc_fn_c0cd3, local_e,uStack_c);
      uVar6 = tbc_call((const void *)tbc_fn_c0ce2, uVar2,uVar7);
      tbc_call((const void *)tbc_fn_c0ce2, 0xffff,3);
      tbc_call((const void *)tbc_fn_c0e2b, uVar6);
      if ((bool)uVar3) {
        uStack_16 = *(uint16_t *)(uintptr_t)(0xc036);
        bVar4 = 0xfffe < uStack_12;
        uStack_12 = uStack_12 + 1;
        iStack_10 = iStack_10 + (uint16_t)(uintptr_t)bVar4;
        uStack_14 = 0x3f;
        tbc_call((const void *)tbc_fn_c72b7, &local_e,unaff_SS);
      }
    }
  }
  uVar2 = 0xc721;
  tbc_call((const void *)tbc_fn_c724b, local_1c,unaff_SS);
  bVar4 = false;
  if (uStack_a == 0) {
    uVar2 = 0xc0cb;
    tbc_call((const void *)tbc_fn_c0e2b, local_e,uStack_c);
    if (bVar4) {
      uVar2 = 0xca77;
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc0cb);
    }
  }
  uVar3 = 0;
  if ((uStack_a & 0xf000) != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, uVar2);
  }
  tbc_call((const void *)tbc_fn_c0e2b, uStack_1a,uStack_18);
  if (!(bool)uVar3) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc0cb);
  }
  uVar3 = 0;
  uVar5 = *(int *)(uintptr_t)(0xb23c) == 0;
  if (!(bool)uVar5) {
    *(uint16_t *)(uintptr_t)(0xb23c) = 0;
    do {
      uVar7 = 0;
      uVar2 = 30000;
      tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xb23e),*(uint16_t *)(uintptr_t)(0xb240));
      tbc_call((const void *)tbc_fn_c0e2b, uVar2,uVar7);
    } while (!(bool)uVar3 && !(bool)uVar5);
  }
  param_2 = param_2 * 6;
  tbc_call((const void *)tbc_fn_c75f2, *(uint16_t *)(uintptr_t)(param_2 + -0x4bf4),*(uint16_t *)(uintptr_t)(param_2 + -0x4bf2),
                *(uint16_t *)(uintptr_t)(param_2 + -0x4bf0));
  *(uint16_t *)(uintptr_t)(0xb23a) = 0;
  tbc_call((const void *)tbc_fn_c7514);
  uVar2 = *(uint16_t *)(uintptr_t)(0xb230);
  uVar7 = *(uint16_t *)(uintptr_t)(0xb232);
  *(uint16_t *)(uintptr_t)(0xb234) = uVar2;
  *(uint16_t *)(uintptr_t)(0xb236) = uVar7;
  *(uint16_t *)(uintptr_t)(0x63e8) = uVar2;
  *(uint16_t *)(uintptr_t)(0x63ea) = uVar7;
  return;
}

/** @brief tbc_fn_c7913 @ c000:7913 (phys 0xC7913, 0xC7913..0xC7934, 34 B) */
void tbc_fn_c7913(uint32_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c774a, (int)(uintptr_t)param_1,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
  return;
}

/** @brief tbc_fn_c7935 @ c000:7935 (phys 0xC7935, 0xC7935..0xC794C, 24 B) */
void tbc_fn_c7935(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c794d, param_1);
  return;
}

/** @brief tbc_fn_c794d @ c000:794d (phys 0xC794D, 0xC794D..0xC7A69, 285 B) */
int tbc_fn_c794d(int param_1,int param_2,int param_3)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t extraout_DX = 0;
    uint16_t extraout_DX_00 = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)iVar2;
    (void)extraout_DX;
    (void)extraout_DX_00;
    (void)unaff_DS;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uStack_a;
  uStack_a = 0;
  iVar2 = 0;
  while( true ) {
    if (-1 < *(int *)(uintptr_t)(0xb22a)) {
      return 0;
    }
    if ((*(int *)(uintptr_t)(0xb22a) == -1) && ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) & 0x1000) == 0)) break;
    if (((*(int *)(uintptr_t)(0xa828) != 0) && (param_1 != 0)) && (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1), iVar1 != 0)) {
      return iVar1;
    }
    iVar2 = iVar2 + -1;
    if (iVar2 < 1) {
      if (*(int *)(uintptr_t)(0xa7c2) != 0) {
        *(uint16_t *)(uintptr_t)(0xa7c2) = 0;
        return -1;
      }
      if (param_2 == 0) {
        uStack_a = uStack_a + 1;
        uVar3 = uStack_a < 0x28;
        if (0x27 < (int)(uintptr_t)uStack_a) {
          uVar5 = 2;
          uVar4 = 0x7100;
          tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xb234),*(uint16_t *)(uintptr_t)(0xb236));
          tbc_call((const void *)tbc_fn_c0e2b, uVar4,uVar5);
          if ((bool)uVar3) {
            uVar4 = extraout_DX;
            uVar5 = tbc_call((const void *)tbc_fn_cabb0);
            *(uint16_t *)(uintptr_t)(0xb234) = uVar5;
            *(uint16_t *)(uintptr_t)(0xb236) = uVar4;
            return -1;
          }
        }
      }
      iVar2 = 0xa0;
      iVar1 = tbc_call((const void *)tbc_fn_c756c, 20000,0);
      if ((iVar1 == 0) && (param_2 == 1)) {
        *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(int *)(uintptr_t)(0xb474) + 1;
        *(uint16_t *)(uintptr_t)(0xb23a) = 1;
      }
    }
    uVar3 = 0;
    if (param_3 != 0) {
      uVar5 = 3;
      uVar4 = 0xd40;
      tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0x63e8),*(uint16_t *)(uintptr_t)(0x63ea));
      tbc_call((const void *)tbc_fn_c0e2b, uVar4,uVar5);
      if ((bool)uVar3) {
        uVar4 = extraout_DX_00;
        iVar1 = tbc_call((const void *)tbc_fn_c66c2);
        if (iVar1 != 0) {
          return iVar1;
        }
        uVar5 = tbc_call((const void *)tbc_fn_cabb0);
        *(uint16_t *)(uintptr_t)(0x63e8) = uVar5;
        *(uint16_t *)(uintptr_t)(0x63ea) = uVar4;
      }
    }
  }
  *(uint16_t *)(uintptr_t)(0xb22a) = 0;
  return 0;
}

/** @brief tbc_fn_c7a6a @ c000:7a6a (phys 0xC7A6A, 0xC7A6A..0xC7ADD, 115 B) */
void tbc_fn_c7a6a(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  while( true ) {
    do {
      do {
        *(uint8_t *)(uintptr_t)(0xc0b) = 0;
        tbc_call((const void *)tbc_fn_d4045);
        iVar1 = tbc_call((const void *)tbc_fn_c7b6b);
      } while (iVar1 != 0);
    } while ((*(int *)(uintptr_t)(0xa828) != 0) && (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 != 0));
    if (*(int *)(uintptr_t)(0xb6aa) == 0) break;
    tbc_call((const void *)tbc_fn_c7cb0);
    if (((*(int *)(uintptr_t)(0xa828) == 0) || (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 == 0)) &&
       ((tbc_call((const void *)tbc_fn_c816b), *(int *)(uintptr_t)(0xa828) == 0 || (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 == 0)))) {
      *(uint16_t *)(uintptr_t)(0xa7a4) = *(uint16_t *)(uintptr_t)(0xa798);
      tbc_call((const void *)tbc_fn_c892c);
      if (((*(int *)(uintptr_t)(0xa828) == 0) || (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 == 0)) &&
         ((tbc_call((const void *)tbc_fn_c8ac0), *(int *)(uintptr_t)(0xa828) == 0 || (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 == 0)))) break;
    }
  }
  tbc_call((const void *)tbc_fn_d405c);
  if (*(int *)(uintptr_t)(0xa44) != 0) {
    tbc_call((const void *)tbc_fn_d04de);
  }
  return;
}

/** @brief tbc_fn_c7ade @ c726:087e (phys 0xC7ADE, 0xC7AD4..0xC7B1A, 62 B) */
void tbc_fn_c7ade(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  do {
    iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0);
    if (iVar1 != 0) goto LAB_c000_7a6e;
    do {
      tbc_call((const void *)tbc_fn_c8ac0);
      if ((*(int *)(uintptr_t)(0xa828) == 0) || (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 == 0)) {
LAB_c000_7b08:
        tbc_call((const void *)tbc_fn_d405c);
        if (*(int *)(uintptr_t)(0xa44) != 0) {
          tbc_call((const void *)tbc_fn_d04de);
        }
        return;
      }
LAB_c000_7a6e:
      do {
        do {
          do {
            *(uint8_t *)(uintptr_t)(0xc0b) = 0;
            tbc_call((const void *)tbc_fn_d4045);
            iVar1 = tbc_call((const void *)tbc_fn_c7b6b);
          } while (iVar1 != 0);
        } while ((*(int *)(uintptr_t)(0xa828) != 0) && (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 != 0));
        if (*(int *)(uintptr_t)(0xb6aa) == 0) goto LAB_c000_7b08;
        tbc_call((const void *)tbc_fn_c7cb0);
      } while (((*(int *)(uintptr_t)(0xa828) != 0) && (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 != 0)) ||
              ((tbc_call((const void *)tbc_fn_c816b), *(int *)(uintptr_t)(0xa828) != 0 && (iVar1 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar1 != 0))));
      *(uint16_t *)(uintptr_t)(0xa7a4) = *(uint16_t *)(uintptr_t)(0xa798);
      tbc_call((const void *)tbc_fn_c892c);
    } while (*(int *)(uintptr_t)(0xa828) == 0);
  } while( true );
}

/** @brief tbc_fn_c7b1b @ c000:7b1b (phys 0xC7B1B, 0xC7B1B..0xC7B6A, 75 B) */
void tbc_fn_c7b1b(void)
{
    uint32_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)iVar4;
    (void)unaff_DS;
  uVar3 = 0;
  for (uVar2 = 0; (uVar3 < 0xe90 && (uVar2 <= *(uint16_t *)(uintptr_t)(0xb9c4))); uVar2 = uVar2 + 1) {
    iVar4 = uVar2 * 4;
    uVar1 = *(uint32_t *)(uintptr_t)(iVar4 + -0x4708);
    *(int *)(uintptr_t)(iVar4 + 0x63aa) = (int)(uintptr_t)uVar1 + 0x1f54;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x63ac) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
    uVar3 = uVar3 + 0x100;
  }
  *(uint16_t *)(uintptr_t)(0x63a8) = uVar2;
  if (0xf < uVar2) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  return;
}

/** @brief tbc_fn_c7b6b @ c000:7b6b (phys 0xC7B6B, 0xC7B6B..0xC7CAF, 325 B) */
uint16_t tbc_fn_c7b6b(void)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_12 = 0;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)unaff_DS;
    (void)uStack_12;
  *(uint16_t *)(uintptr_t)(0xa798) = 0;
  *(uint16_t *)(uintptr_t)(0xa79a) = 0;
  *(uint16_t *)(uintptr_t)(0xa79c) = 0;
  *(uint16_t *)(uintptr_t)(0xa7a0) = 0;
  *(uint16_t *)(uintptr_t)(0xa79e) = 0;
  uStack_12 = *(int *)(uintptr_t)(0xb6aa) * 9 + 1;
  if (0xf19 < uStack_12) {
    uStack_12 = 0xf19;
  }
  if (((uStack_12 * 3 >> 1) + 10) * (uint16_t)*(uint8_t *)(uintptr_t)(0xbae4) <
      (uint16_t)*(uint8_t *)(uintptr_t)(0xbae4) * 500 + uStack_12 * 10) {
    for (iVar3 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar3; iVar3 = iVar3 + -1) {
      if (((*(int *)(uintptr_t)(iVar3 * 2 + -0x451a) != 0) &&
          (uVar1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + iVar3 * 2) * 4 + -0x463a)
          , tbc_call((const void *)tbc_fn_c688a, (int)(uintptr_t)uVar1 + 0x122,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10)), *(int *)(uintptr_t)(0xa828) != 0)) &&
         (iVar2 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar2 != 0)) {
        return 1;
      }
    }
  }
  else {
    for (iVar3 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar3; iVar3 = iVar3 + -1) {
      if (*(int *)(uintptr_t)(iVar3 * 2 + -0x451a) != 0) {
        tbc_call((const void *)tbc_fn_c9eb8, *(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + iVar3 * 2) << 2);
      }
    }
    for (iVar3 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar3; iVar3 = iVar3 + -1) {
      if (*(int *)(uintptr_t)(iVar3 * 2 + -0x451a) != 0) {
        if ((*(int *)(uintptr_t)(0xa828) != 0) && (iVar2 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0), iVar2 != 0)) {
          return 1;
        }
        tbc_call((const void *)tbc_fn_c9e33, *(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + iVar3 * 2) << 2);
      }
    }
  }
  return 0;
}

/** @brief tbc_fn_c7cb0 @ c000:7cb0 (phys 0xC7CB0, 0xC7CB0..0xC7E80, 464 B) */
void tbc_fn_c7cb0(void)
{
    uint32_t uVar1 = 0;
    char * in_BX = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    char * pcVar4 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_10 = 0;
    char * pcStack_c = 0;
    char * _pcStack_c = 0;
    (void)uVar1;
    (void)in_BX;
    (void)uVar2;
    (void)iVar3;
    (void)pcVar4;
    (void)unaff_ES;
    (void)uVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)uStack_10;
    (void)pcStack_c;
    (void)_pcStack_c;
  *(uint16_t *)(uintptr_t)(0x5ef2) = *(uint16_t *)(uintptr_t)(0xa798);
  *(uint16_t *)(uintptr_t)(0x5ef0) = 0xffff;
  *(uint16_t *)(uintptr_t)(0x5eec) = 0xffff;
  *(uint16_t *)(uintptr_t)(0x5ee8) = 0xffff;
  *(uint16_t *)(uintptr_t)(0x5eee) = 0x1d2;
  *(uint16_t *)(uintptr_t)(0x5eea) = 0x1d2;
  *(uint16_t *)(uintptr_t)(0x5ee6) = 0x1d2;
  tbc_call((const void *)tbc_fn_c62ac, 0);
  _pcStack_c = (char *)CONCAT22(unaff_ES,in_BX);
  for (uVar2 = 0; uVar2 <= *(uint16_t *)(uintptr_t)(0xb6a6); uVar2 = uVar2 + 1) {
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_c >> 0x10);
    pcVar4 = (char *)(uintptr_t)(_pcStack_c);
    if (*_pcStack_c == '\0') {
      tbc_call((const void *)tbc_fn_c7f86, uVar2);
      pcVar4[3] = '\0';
      in_BX = (char *)(uintptr_t)((uVar2 & 0x3f) * 2);
      uVar1 = *(uint32_t *)(uintptr_t)(((int)(uintptr_t)uVar2 >> 6) * 4 + -0x4708);
      uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
      iVar3 = (int)(uintptr_t)uVar1 + (int)(uintptr_t)(in_BX + 0x10) * 2;
      uStack_10 = (uint16_t *)CONCAT22(uVar5,(uint16_t *)(uintptr_t)(iVar3 + 2));
      *uStack_10 = 0xfff3;
      *(uint16_t *)(uintptr_t)(iVar3 + 4) = 0xfff3;
      if (((pcVar4[9] != '\0') && (pcVar4[0x15] != '\0')) &&
         (tbc_call((const void *)tbc_fn_c7f42, uVar2), pcVar4[0x14] == '\0')) {
        tbc_call((const void *)tbc_fn_c7fa8, pcVar4,uVar6);
      }
      if (((pcVar4[0x26] & 0x10U) != 0) && (tbc_call((const void *)tbc_fn_c7f10, pcVar4,uVar6), pcVar4[0x27] == '\0')) {
        tbc_call((const void *)tbc_fn_c7e81, pcVar4,uVar6);
      }
      if ((pcVar4[0x26] != '\0') && (pcVar4[0x27] == '\0')) {
        tbc_call((const void *)tbc_fn_c7f64, uVar2);
      }
    }
    else if (*_pcStack_c == '\x01') {
      tbc_call((const void *)tbc_fn_c7f42, uVar2);
      if (((pcVar4[0x26] != '\0') && (pcVar4[0x27] == '\0')) &&
         (tbc_call((const void *)tbc_fn_c7fa8, pcVar4,uVar6), (pcVar4[0x26] & 0x10U) != 0)) {
        tbc_call((const void *)tbc_fn_c7e81, pcVar4,uVar6);
      }
      if ((pcVar4[0x26] & 0x10U) != 0) {
        tbc_call((const void *)tbc_fn_c7ede, pcVar4,uVar6);
      }
    }
    if ((uVar2 & 0xf) == 0xf) {
      if (uVar2 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
        tbc_call((const void *)tbc_fn_c62ac, uVar2 + 1);
        _pcStack_c = (char *)CONCAT22(uVar6,in_BX);
      }
    }
    else {
      _pcStack_c = (char *)CONCAT22(uVar6,pcVar4 + 100);
    }
  }
  if (1 < *(uint16_t *)(uintptr_t)(0xa79a)) {
    tbc_call((const void *)tbc_fn_c927a, *(uint16_t *)(uintptr_t)(0xa79a));
  }
  *(uint16_t *)(uintptr_t)(0xa7a2) = *(uint16_t *)(uintptr_t)(0xa798);
  tbc_call((const void *)tbc_fn_c9522);
  return;
}

/** @brief tbc_fn_c7e81 @ c000:7e81 (phys 0xC7E81, 0xC7E81..0xC7EDD, 93 B) */
void tbc_fn_c7e81(uint32_t param_1,int param_2)
{
    int iVar1 = 0;
    char * in_BX = 0;
    uint16_t uVar2 = 0;
    uint8_t * uStack_c = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)in_BX;
    (void)uVar2;
    (void)uStack_c;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 0x3e);
  if (iVar1 != param_2) {
    tbc_call((const void *)tbc_fn_c62ac, iVar1);
    uStack_c = (char *)CONCAT22(uVar2,in_BX);
    if (*uStack_c == '\0') {
      tbc_call((const void *)tbc_fn_c7f64, param_2);
    }
    else if (*uStack_c == '\x01') {
      tbc_call((const void *)tbc_fn_c7fa8, in_BX,uVar2);
    }
  }
  return;
}

/** @brief tbc_fn_c7ede @ c000:7ede (phys 0xC7EDE, 0xC7EDE..0xC7F0F, 50 B) */
void tbc_fn_c7ede(uint32_t param_1,int param_2)
{
    int iVar1 = 0;
    char * in_BX = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)in_BX;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 0x3e);
  if (iVar1 != param_2) {
    tbc_call((const void *)tbc_fn_c62ac, iVar1);
    if (*in_BX == '\0') {
      tbc_call((const void *)tbc_fn_c7f86, param_2);
    }
  }
  return;
}

/** @brief tbc_fn_c7f10 @ c000:7f10 (phys 0xC7F10, 0xC7F10..0xC7F41, 50 B) */
void tbc_fn_c7f10(uint32_t param_1,int param_2)
{
    int iVar1 = 0;
    char * in_BX = 0;
    uint16_t uVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)in_BX;
    (void)uVar2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_1 + 0x3e);
  if (iVar1 != param_2) {
    tbc_call((const void *)tbc_fn_c62ac, iVar1);
    if (*in_BX == '\x01') {
      tbc_call((const void *)tbc_fn_c7f42, param_2);
    }
  }
  return;
}

/** @brief tbc_fn_c7f42 @ c000:7f42 (phys 0xC7F42, 0xC7F42..0xC7F63, 34 B) */
void tbc_fn_c7f42(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if (param_1 < *(int *)(uintptr_t)(0x5ee6)) {
    *(int *)(uintptr_t)(0x5ee6) = param_1;
  }
  if (*(int *)(uintptr_t)(0x5ee8) < param_1) {
    *(int *)(uintptr_t)(0x5ee8) = param_1;
  }
  return;
}

/** @brief tbc_fn_c7f64 @ c000:7f64 (phys 0xC7F64, 0xC7F64..0xC7F85, 34 B) */
void tbc_fn_c7f64(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if (param_1 < *(int *)(uintptr_t)(0x5eea)) {
    *(int *)(uintptr_t)(0x5eea) = param_1;
  }
  if (*(int *)(uintptr_t)(0x5eec) < param_1) {
    *(int *)(uintptr_t)(0x5eec) = param_1;
  }
  return;
}

/** @brief tbc_fn_c7f86 @ c000:7f86 (phys 0xC7F86, 0xC7F86..0xC7FA7, 34 B) */
void tbc_fn_c7f86(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if (param_1 < *(int *)(uintptr_t)(0x5eee)) {
    *(int *)(uintptr_t)(0x5eee) = param_1;
  }
  if (*(int *)(uintptr_t)(0x5ef0) < param_1) {
    *(int *)(uintptr_t)(0x5ef0) = param_1;
  }
  return;
}

/** @brief tbc_fn_c7fa8 @ c000:7fa8 (phys 0xC7FA8, 0xC7FA8..0xC816A, 451 B) */
void tbc_fn_c7fa8(uint32_t param_1,uint16_t param_2)
{
    int * piVar1 = 0;
    uint8_t bVar2 = 0;
    char cVar3 = 0;
    char * pcVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_1a = 0;
    int iStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint8_t * uStack_10 = 0;
    (void)param_1;
    (void)param_2;
    (void)piVar1;
    (void)bVar2;
    (void)cVar3;
    (void)pcVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uVar8;
    (void)uVar9;
    (void)uVar10;
    (void)unaff_CS;
    (void)unaff_DS;
    (void)uStack_1a;
    (void)iStack_16;
    (void)uStack_14;
    (void)uStack_10;
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar7 = (uint16_t)(uintptr_t)param_1;
  bVar2 = *(uint8_t *)(uintptr_t)(uVar7 + 2);
  uVar6 = (uint16_t)(uintptr_t)(bVar2 & 3);
  uStack_1a = bVar2 & 0xfffc;
  uVar9 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(uStack_1a + 0xb9c6) >> 0x10);
  pcVar4 = (char *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(uStack_1a + 0xb9c6) + (*(int *)(uintptr_t)(0x5ef2) + 0x90) * 2 + 2);
  uStack_10 = (char *)CONCAT22(uVar9,pcVar4);
  for (uStack_14 = *(uint16_t *)(uintptr_t)(0x5ef2); cVar3 = (char)uVar6, uStack_14 < *(uint16_t *)(uintptr_t)(0xa798);
      uStack_14 = uStack_14 + 1) {
    for (uVar5 = 0; uVar5 < 2; uVar5 = uVar5 + 1) {
      uVar10 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uStack_10 >> 0x10);
      if (*uStack_10 == (char)uVar6) {
        iStack_16 = *(int *)(uintptr_t)(0xa79a);
        while (iStack_16 = iStack_16 + -1, -1 < iStack_16) {
          unaff_CS = 0xc62a;
          tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iStack_16 * 2 + -0x7de0));
          if (bVar2 == *(uint8_t *)(uintptr_t)(uStack_1a + 2)) {
            while ((uStack_1a != uVar7 || (uVar10 != uVar8))) {
              piVar1 = (int *)(uintptr_t)(uStack_1a + 6);
              if (*piVar1 == -0xd) {
                uVar6 = uVar10;
                tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iStack_16 * 2 + -0x7de0));
                *(uint16_t *)(uintptr_t)(uVar7 + 6) = *(uint16_t *)(uintptr_t)(uVar6 + 6);
                *(uint16_t *)(uintptr_t)(uVar6 + 6) = param_2;
                return;
              }
              uStack_1a = uVar10;
              tbc_call((const void *)tbc_fn_c62ac, *piVar1);
            }
            return;
          }
        }
        tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
        unaff_CS = 0xca77;
      }
      uStack_10 = (char *)CONCAT22(uVar10,(char *)(uintptr_t)(uStack_10) + 1);
    }
  }
  uStack_10 = (char *)CONCAT22(uVar9,pcVar4);
  uStack_14 = *(uint16_t *)(uintptr_t)(0x5ef2);
  do {
    if (*(uint16_t *)(uintptr_t)(0xa798) < uStack_14) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
      return;
    }
    for (uVar6 = 0; uVar6 < 2; uVar6 = uVar6 + 1) {
      if (*uStack_10 == '\x10') {
        *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + 0x5ef4) = uStack_14;
        *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + -0x7de0) = param_2;
        *(int *)(uintptr_t)(0xa79a) = *(int *)(uintptr_t)(0xa79a) + 1;
        *(uint16_t *)(uintptr_t)(uVar7 + 6) = 0xfff3;
        if (uStack_14 == *(uint16_t *)(uintptr_t)(0xa798)) {
          tbc_call((const void *)tbc_fn_c9172);
          *(uint8_t *)(uintptr_t)(uStack_14 + 0x7308) = *(uint8_t *)(uintptr_t)(bVar2 + 0xbb90);
          *(uint8_t *)(uintptr_t)(uStack_14 + 0x63f0) = 0x80;
        }
        *(char *)(uintptr_t)(uStack_14 + 0x63f0) = *(char *)(uintptr_t)(uStack_14 + 0x63f0) + '\x01';
        *uStack_10 = cVar3;
        *(uint16_t *)(uintptr_t)(uVar7 + 4) = *(uint16_t *)(uintptr_t)(uVar7 + 4) & 0xffdf;
        *(uint16_t *)(uintptr_t)(uVar7 + 4) = *(uint16_t *)(uintptr_t)(uVar7 + 4) | uVar6 << 5;
        return;
      }
      uStack_10 = (char *)CONCAT22(TBC_HI16(uStack_10),(char *)(uintptr_t)(uStack_10) + 1);
    }
    uStack_14 = uStack_14 + 1;
  } while( true );
}

/** @brief tbc_fn_c816b @ c000:816b (phys 0xC816B, 0xC816B..0xC8337, 461 B) */
void tbc_fn_c816b(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    char * in_BX = 0;
    uint16_t uVar3 = 0;
    char * pcVar4 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    char * pcStack_e = 0;
    char * _pcStack_e = 0;
    (void)uVar1;
    (void)iVar2;
    (void)in_BX;
    (void)uVar3;
    (void)pcVar4;
    (void)unaff_ES;
    (void)uVar5;
    (void)unaff_DS;
    (void)pcStack_e;
    (void)_pcStack_e;
  if (*(int *)(uintptr_t)(0x5ee6) <= *(int *)(uintptr_t)(0x5ee8)) {
    uVar1 = *(uint16_t *)(uintptr_t)(0xa79c);
    *(uint16_t *)(uintptr_t)(0x63e6) = 0;
    tbc_call((const void *)tbc_fn_c8338);
    tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(0x5ee6));
    _pcStack_e = (char *)CONCAT22(unaff_ES,in_BX);
    for (uVar3 = *(uint16_t *)(uintptr_t)(0x5ee6); uVar3 <= *(uint16_t *)(uintptr_t)(0x5ee8); uVar3 = uVar3 + 1) {
      uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_e >> 0x10);
      pcVar4 = (char *)(uintptr_t)(_pcStack_e);
      if (*_pcStack_e == '\0') {
        if ((((pcVar4[0x26] & 0x10U) != 0) && (*(uint16_t *)(uintptr_t)(pcVar4 + 0x3e) != uVar3)) &&
           (tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(pcVar4 + 0x3e)), *in_BX == '\x01')) {
          *(uint16_t *)(uintptr_t)(pcVar4 + 4) = *(uint16_t *)(uintptr_t)(pcVar4 + 4) & 0xfffb;
          in_BX = pcVar4;
          iVar2 = tbc_call((const void *)tbc_fn_c8859, uVar3);
          *(uint16_t *)(uintptr_t)(pcVar4 + 4) = *(uint16_t *)(uintptr_t)(pcVar4 + 4) | iVar2 << 2;
        }
        if ((pcVar4[9] != '\0') && (pcVar4[0x15] != '\0')) {
          in_BX = (char *)(uintptr_t)((uint8_t)pcVar4[2] & 0xfffc);
          *(uint16_t *)(uintptr_t)(pcVar4 + 4) = *(uint16_t *)(uintptr_t)(pcVar4 + 4) & 0xffef;
          iVar2 = tbc_call((const void *)tbc_fn_c8859, uVar3);
          *(uint16_t *)(uintptr_t)(pcVar4 + 4) = *(uint16_t *)(uintptr_t)(pcVar4 + 4) | iVar2 << 4;
        }
      }
      else if (*_pcStack_e == '\x01') {
        if (pcVar4[0x26] != '\0') {
          tbc_call((const void *)tbc_fn_c837e, pcVar4,uVar5);
        }
        if (pcVar4[1] != -2) {
          tbc_call((const void *)tbc_fn_c8fac, pcVar4,uVar5);
        }
      }
      if ((uVar3 & 0xf) == 0xf) {
        if (uVar3 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
          tbc_call((const void *)tbc_fn_c62ac, uVar3 + 1);
          _pcStack_e = (char *)CONCAT22(uVar5,in_BX);
        }
      }
      else {
        _pcStack_e = (char *)CONCAT22(uVar5,pcVar4 + 100);
      }
    }
    tbc_call((const void *)tbc_fn_c91fd, uVar1);
    tbc_call((const void *)tbc_fn_c9522);
  }
  return;
}

/** @brief tbc_fn_c8338 @ c000:8338 (phys 0xC8338, 0xC8338..0xC837D, 70 B) */
void tbc_fn_c8338(void)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
  for (iVar2 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar2; iVar2 = iVar2 + -1) {
    if (*(int *)(uintptr_t)(iVar2 * 2 + -0x451a) != 0) {
      uVar1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + iVar2 * 2) * 4 + -0x463a);
      tbc_call((const void *)tbc_fn_c688a, (int)(uintptr_t)uVar1 + 2,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10));
    }
  }
  return;
}

/** @brief tbc_fn_c837e @ c000:837e (phys 0xC837E, 0xC837E..0xC8586, 521 B) */
void tbc_fn_c837e(uint32_t param_1,char *param_2)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    char * pcVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint8_t * uStack_14 = 0;
    (void)param_1;
    (void)param_2;
    (void)bVar1;
    (void)iVar2;
    (void)pcVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uStack_14;
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar4 = (int)(uintptr_t)param_1;
  bVar1 = *(uint8_t *)(uintptr_t)(iVar4 + 0x26);
  if ((bVar1 & 1) != 0) {
    tbc_call((const void *)tbc_fn_c8587, param_2);
  }
  if ((bVar1 & 2) != 0) {
    tbc_call((const void *)tbc_fn_c8587, param_2);
  }
  if ((bVar1 & 4) != 0) {
    tbc_call((const void *)tbc_fn_c8587, param_2);
  }
  if ((bVar1 & 8) != 0) {
    tbc_call((const void *)tbc_fn_c8587, param_2);
  }
  if ((bVar1 & 0x10) == 0) goto LAB_c000_854b;
  if ((char *)(uintptr_t)*(uint16_t *)(uintptr_t)(iVar4 + 0x3e) != param_2) {
    pcVar3 = param_2;
    tbc_call((const void *)tbc_fn_c62ac, (char *)(uintptr_t)*(uint16_t *)(uintptr_t)(iVar4 + 0x3e));
    uStack_14 = (char *)CONCAT22(uVar5,pcVar3);
    if (*uStack_14 == '\0') {
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfffd;
      iVar2 = tbc_call((const void *)tbc_fn_c8859, param_2);
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) | iVar2 << 1;
      goto LAB_c000_854b;
    }
    if ((*uStack_14 != '\x01') || (iVar2 = tbc_call((const void *)tbc_fn_c8673, iVar4,uVar5), iVar2 == 0))
    goto LAB_c000_854b;
  }
  tbc_call((const void *)tbc_fn_c8587, param_2);
  tbc_call((const void *)tbc_fn_c9190, param_2);
  *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfffd;
  *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4);
  *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfffb;
  *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) | 4;
LAB_c000_854b:
  if ((bVar1 & 0x20) != 0) {
    *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfff7;
    iVar2 = tbc_call((const void *)tbc_fn_c8859, param_2);
    *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) | iVar2 << 3;
  }
  return;
}

/** @brief tbc_fn_c8587 @ c000:8587 (phys 0xC8587, 0xC8587..0xC8672, 236 B) */
void tbc_fn_c8587(uint16_t param_1,uint32_t param_2,uint16_t param_3)
{
    uint16_t uVar1 = 0;
    uint32_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint8_t bVar4 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_e = 0;
    uint16_t uStack_a = 0;
    uint16_t uVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)bVar4;
    (void)iVar6;
    (void)uVar7;
    (void)unaff_DS;
    (void)uStack_e;
    (void)uStack_a;
    (void)uVar5;
  uVar5 = param_3 & 3;
  bVar4 = (uint8_t)uVar5;
  uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar6 = (int)(uintptr_t)param_2;
  if (*(uint16_t *)(uintptr_t)(iVar6 + 4) < *(uint16_t *)(uintptr_t)(iVar6 + 2)) {
    uVar3 = *(uint16_t *)(uintptr_t)(iVar6 + 2);
  }
  else {
    uVar3 = *(uint16_t *)(uintptr_t)(iVar6 + 4);
  }
  uVar2 = *(uint32_t *)(uintptr_t)((param_3 & 0xfffc) + 0xb9c6);
  uStack_e = (uint16_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                              (uint16_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (uVar3 + 0x90) * 2 + 2));
  while( true ) {
    if (*(uint16_t *)(uintptr_t)(0xa798) < uVar3) {
      tbc_call((const void *)tbc_oper_debug_trap_handler);
      return;
    }
    uVar1 = *uStack_e;
    if ((((uVar1 & 0x808) == 0) &&
        ((TBC_LO8(uStack_a) = (uint8_t)uVar1, (uint8_t)uStack_a == 0x10 || ((uVar1 & 3) == uVar5)))) &&
       ((TBC_HI8(uStack_a) = (uint8_t)(uVar1 >> 8), TBC_HI8(uStack_a) == 0x10 ||
        ((TBC_HI8(uStack_a) & 3) == uVar5)))) break;
    uStack_e = (uint16_t *)CONCAT22(TBC_HI16(uStack_e),(uint16_t *)(uintptr_t)(uStack_e) + 1);
    uVar3 = uVar3 + 1;
  }
  tbc_call((const void *)tbc_fn_c9190, param_1);
  uStack_a = CONCAT11(TBC_HI8(uStack_a) | bVar4 | 8,(uint8_t)uStack_a | bVar4 | 8);
  *uStack_e = uStack_a;
  *(int *)(uintptr_t)(iVar6 + 4) = uVar3 + 1;
  return;
}

/** @brief tbc_fn_c8673 @ c000:8673 (phys 0xC8673, 0xC8673..0xC8858, 486 B) */
uint16_t tbc_fn_c8673(uint32_t param_1,uint16_t param_2,uint32_t param_3,uint16_t param_4, uint32_t param_5)
{
    uint8_t bVar1 = 0;
    uint8_t bVar2 = 0;
    uint8_t bVar3 = 0;
    uint32_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint8_t bVar6 = 0;
    uint16_t uVar7 = 0;
    int iVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_1c = 0;
    uint8_t * uStack_16 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)bVar1;
    (void)bVar2;
    (void)bVar3;
    (void)uVar4;
    (void)uVar5;
    (void)bVar6;
    (void)uVar7;
    (void)iVar8;
    (void)uVar9;
    (void)unaff_DS;
    (void)uStack_1c;
    (void)uStack_16;
    (void)uStack_e;
    (void)uStack_c;
    (void)bStack_9;
  bVar1 = *(uint8_t *)(uintptr_t)((int)(uintptr_t)param_5 + 2);
  uVar7 = (uint16_t)(uintptr_t)bVar1;
  if (uVar7 == param_4) {
    uVar5 = 1;
  }
  else {
    bVar6 = (uint8_t)(param_4 & 3);
    uVar9 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_3 + 2);
    uVar4 = *(uint32_t *)(uintptr_t)((param_4 & 0xfffc) + 0xb9c6);
    uStack_16 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10),
                                 (uint8_t *)(uintptr_t)((int)(uintptr_t)uVar4 + (uVar9 + 0x90) * 2 + 2));
    for (; uVar9 <= *(uint16_t *)(uintptr_t)(0xa798); uVar9 = uVar9 + 1) {
      for (bStack_9 = 0; bStack_9 < 2; bStack_9 = bStack_9 + 1) {
        bVar2 = *uStack_16;
        if (((bVar2 & 8) == 0) && ((bVar2 == 0x10 || ((bVar2 & 3) == (param_4 & 3))))) {
          if (param_4 >> 2 == (uint16_t)(uintptr_t)(bVar1 >> 2)) {
            uStack_e = 1 - bStack_9;
            uStack_c = uStack_e;
            if (bStack_9 == 1) {
              uStack_1c = (uint8_t *)CONCAT22(TBC_HI16(uStack_16),(uint8_t *)(uintptr_t)(uStack_16) + -1);
            }
            else {
              uStack_1c = (uint8_t *)CONCAT22(TBC_HI16(uStack_16),(uint8_t *)(uintptr_t)(uStack_16) + 1);
            }
          }
          else {
            uStack_c = 1;
            uStack_e = 0;
            uVar4 = *(uint32_t *)(uintptr_t)((uVar7 & 0xfffc) + 0xb9c6);
            uStack_1c = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10),
                                         (uint8_t *)(uintptr_t)((int)(uintptr_t)uVar4 + (uVar9 + 0x90) * 2 + 2));
          }
          for (; uStack_e <= uStack_c; uStack_e = uStack_e + 1) {
            bVar3 = *uStack_1c;
            if (((bVar3 & 8) == 0) && ((bVar3 == 0x10 || ((bVar3 & 3) == (uVar7 & 3))))) {
              tbc_call((const void *)tbc_fn_c9190, param_2);
              tbc_call((const void *)tbc_fn_c9190, param_2);
              *uStack_16 = bVar2 | bVar6 | 8;
              *uStack_1c = bVar3 | (uint8_t)(uVar7 & 3) | 8;
              uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
              iVar8 = (int)(uintptr_t)param_1;
              *(uint16_t *)(uintptr_t)(iVar8 + 4) = *(uint16_t *)(uintptr_t)(iVar8 + 4) & 0xfffd;
              *(uint16_t *)(uintptr_t)(iVar8 + 4) = *(uint16_t *)(uintptr_t)(iVar8 + 4) | (uint16_t)(uintptr_t)bStack_9 << 1;
              *(uint16_t *)(uintptr_t)(iVar8 + 4) = *(uint16_t *)(uintptr_t)(iVar8 + 4) & 0xfffb;
              *(uint16_t *)(uintptr_t)(iVar8 + 4) = *(uint16_t *)(uintptr_t)(iVar8 + 4) | uStack_e << 2;
              return 0;
            }
            uStack_1c = (uint8_t *)CONCAT22(TBC_HI16(uStack_1c),(uint8_t *)(uintptr_t)(uStack_1c) + 1);
          }
        }
        uStack_16 = (uint8_t *)CONCAT22(TBC_HI16(uStack_16),(uint8_t *)(uintptr_t)(uStack_16) + 1);
      }
    }
    uVar5 = tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  return uVar5;
}

/** @brief tbc_fn_c8859 @ c000:8859 (phys 0xC8859, 0xC8859..0xC892B, 211 B) */
uint16_t tbc_fn_c8859(uint16_t param_1,uint32_t param_2,uint16_t param_3)
{
    uint8_t bVar1 = 0;
    uint32_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint8_t bVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_e = 0;
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)bVar1;
    (void)uVar2;
    (void)uVar3;
    (void)bVar4;
    (void)iVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)uStack_e;
    (void)bStack_9;
  bVar4 = (uint8_t)param_3 & 3;
  uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar5 = (int)(uintptr_t)param_2;
  uVar3 = *(uint16_t *)(uintptr_t)(iVar5 + 2);
  uVar2 = *(uint32_t *)(uintptr_t)((param_3 & 0xfffc) + 0xb9c6);
  uStack_e = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                              (uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (uVar3 + 0x90) * 2 + 2));
  do {
    if (*(uint16_t *)(uintptr_t)(0xa798) < uVar3) {
      uVar3 = tbc_call((const void *)tbc_oper_debug_trap_handler);
      return uVar3;
    }
    for (bStack_9 = 0; bStack_9 < 2; bStack_9 = bStack_9 + 1) {
      bVar1 = *uStack_e;
      if (((bVar1 & 8) == 0) && ((bVar1 == 0x10 || ((bVar1 & 3) == bVar4)))) {
        if (bStack_9 == 1) {
          *(int *)(uintptr_t)(iVar5 + 2) = uVar3 + 1;
        }
        else {
          *(uint16_t *)(uintptr_t)(iVar5 + 2) = uVar3;
        }
        tbc_call((const void *)tbc_fn_c9190, param_1);
        *uStack_e = bVar1 | bVar4 | 8;
        return (uint16_t)(uintptr_t)bStack_9;
      }
      uStack_e = (uint8_t *)CONCAT22(TBC_HI16(uStack_e),(uint8_t *)(uintptr_t)(uStack_e) + 1);
    }
    uVar3 = uVar3 + 1;
  } while( true );
}

/** @brief tbc_fn_c892c @ c000:892c (phys 0xC892C, 0xC892C..0xC8A65, 314 B) */
void tbc_fn_c892c(void)
{
    int iVar1 = 0;
    uint8_t bVar2 = 0;
    uint16_t uVar3 = 0;
    uint8_t * pbVar4 = 0;
    uint8_t * in_BX = 0;
    uint8_t * pbVar5 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * pbStack_c = 0;
    uint8_t * _pbStack_c = 0;
    (void)iVar1;
    (void)bVar2;
    (void)uVar3;
    (void)pbVar4;
    (void)in_BX;
    (void)pbVar5;
    (void)unaff_ES;
    (void)uVar6;
    (void)unaff_DS;
    (void)pbStack_c;
    (void)_pbStack_c;
  if (*(int *)(uintptr_t)(0x5eea) <= *(int *)(uintptr_t)(0x5eec)) {
    iVar1 = *(int *)(uintptr_t)(0xa79a);
    tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(0x5eea));
    _pbStack_c = (uint8_t *)CONCAT22(unaff_ES,in_BX);
    for (uVar3 = *(uint16_t *)(uintptr_t)(0x5eea); uVar3 <= *(uint16_t *)(uintptr_t)(0x5eec); uVar3 = uVar3 + 1) {
      uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pbStack_c >> 0x10);
      bVar2 = *_pbStack_c;
      pbVar4 = (uint8_t *)(uintptr_t)(uint16_t)(uintptr_t)bVar2;
      pbVar5 = (uint8_t *)(uintptr_t)(_pbStack_c);
      if ((((bVar2 == 0) || (bVar2 == 1)) && (pbVar5[0x27] == 0)) && (pbVar5[0x26] != 0)) {
        if ((pbVar4 == (uint8_t *)(uintptr_t)(0x0)) && (pbVar5[3] == 0)) {
          pbVar5[3] = 1;
          tbc_call((const void *)tbc_fn_c8a66, pbVar5,uVar6);
        }
        if ((((pbVar5[0x26] & 0x10) != 0) && (*(uint16_t *)(uintptr_t)(pbVar5 + 0x3e) != uVar3)) &&
           ((tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(pbVar5 + 0x3e)), *pbVar4 == 0 && (pbVar4[3] == 0)))) {
          pbVar4[3] = 1;
          tbc_call((const void *)tbc_fn_c8a66, pbVar4,uVar6);
        }
      }
      if ((uVar3 & 0xf) == 0xf) {
        if (uVar3 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
          tbc_call((const void *)tbc_fn_c62ac, uVar3 + 1);
          _pbStack_c = (uint8_t *)CONCAT22(uVar6,pbVar4);
        }
      }
      else {
        _pbStack_c = (uint8_t *)CONCAT22(uVar6,pbVar5 + 100);
      }
    }
    if (1 < (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) - iVar1)) {
      tbc_call((const void *)tbc_fn_c927a, *(int *)(uintptr_t)(0xa79a) - iVar1);
    }
    tbc_call((const void *)tbc_fn_c9522);
  }
  return;
}

/** @brief tbc_fn_c8a66 @ c000:8a66 (phys 0xC8A66, 0xC8A66..0xC8ABF, 90 B) */
void tbc_fn_c8a66(uint32_t param_1,uint16_t param_2)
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
  iVar1 = *(int *)(uintptr_t)(0xa798);
  *(int *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + 0x5ef4) = iVar1;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + -0x7de0) = param_2;
  *(int *)(uintptr_t)(0xa79a) = *(int *)(uintptr_t)(0xa79a) + 1;
  tbc_call((const void *)tbc_fn_c9172);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar2 = (int)(uintptr_t)param_1;
  *(uint8_t *)(uintptr_t)(iVar1 + 0x7308) = *(uint8_t *)(uintptr_t)(*(uint8_t *)(uintptr_t)(iVar2 + 2) + 0xbb90);
  *(uint8_t *)(uintptr_t)(iVar1 + 0x63f0) = 0x81;
  *(uint16_t *)(uintptr_t)(iVar2 + 4) = *(uint16_t *)(uintptr_t)(iVar2 + 4) & 0xffbf;
  *(uint16_t *)(uintptr_t)(iVar2 + 4) = *(uint16_t *)(uintptr_t)(iVar2 + 4);
  return;
}

/** @brief tbc_fn_c8ac0 @ c000:8ac0 (phys 0xC8AC0, 0xC8AC0..0xC8C1E, 351 B) */
void tbc_fn_c8ac0(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    char * in_BX = 0;
    uint16_t uVar3 = 0;
    char * pcVar4 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    char * pcStack_c = 0;
    char * _pcStack_c = 0;
    (void)uVar1;
    (void)iVar2;
    (void)in_BX;
    (void)uVar3;
    (void)pcVar4;
    (void)unaff_ES;
    (void)uVar5;
    (void)unaff_DS;
    (void)pcStack_c;
    (void)_pcStack_c;
  if (*(int *)(uintptr_t)(0x5eee) <= *(int *)(uintptr_t)(0x5ef0)) {
    uVar1 = *(uint16_t *)(uintptr_t)(0xa79c);
    *(uint16_t *)(uintptr_t)(0x63e6) = 0;
    tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(0x5eee));
    _pcStack_c = (char *)CONCAT22(unaff_ES,in_BX);
    for (uVar3 = *(uint16_t *)(uintptr_t)(0x5eee); uVar3 <= *(uint16_t *)(uintptr_t)(0x5ef0); uVar3 = uVar3 + 1) {
      uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_c >> 0x10);
      pcVar4 = (char *)(uintptr_t)(_pcStack_c);
      if (*_pcStack_c == '\0') {
        if (pcVar4[0x26] != '\0') {
          tbc_call((const void *)tbc_fn_c8c1f, pcVar4,uVar5);
        }
        if (pcVar4[1] != -2) {
          tbc_call((const void *)tbc_fn_c8fac, pcVar4,uVar5);
        }
      }
      else if ((((*_pcStack_c == '\x01') && ((pcVar4[0x26] & 0x10U) != 0)) &&
               (*(uint16_t *)(uintptr_t)(pcVar4 + 0x3e) != uVar3)) &&
              (tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(pcVar4 + 0x3e)), *in_BX == '\0')) {
        *(uint16_t *)(uintptr_t)(pcVar4 + 4) = *(uint16_t *)(uintptr_t)(pcVar4 + 4) & 0xfffb;
        in_BX = pcVar4;
        iVar2 = tbc_call((const void *)tbc_fn_c8ec0, uVar3);
        *(uint16_t *)(uintptr_t)(pcVar4 + 4) = *(uint16_t *)(uintptr_t)(pcVar4 + 4) | iVar2 << 2;
      }
      if ((uVar3 & 0xf) == 0xf) {
        if (uVar3 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
          tbc_call((const void *)tbc_fn_c62ac, uVar3 + 1);
          _pcStack_c = (char *)CONCAT22(uVar5,in_BX);
        }
      }
      else {
        _pcStack_c = (char *)CONCAT22(uVar5,pcVar4 + 100);
      }
    }
    tbc_call((const void *)tbc_fn_c91fd, uVar1);
    tbc_call((const void *)tbc_fn_c9522);
  }
  return;
}

/** @brief tbc_fn_c8c1f @ c000:8c1f (phys 0xC8C1F, 0xC8C1F..0xC8E4E, 560 B) */
void tbc_fn_c8c1f(uint32_t param_1,char *param_2)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    char * pcVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint8_t * uStack_18 = 0;
    (void)param_1;
    (void)param_2;
    (void)bVar1;
    (void)iVar2;
    (void)pcVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uStack_18;
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar4 = (int)(uintptr_t)param_1;
  bVar1 = *(uint8_t *)(uintptr_t)(iVar4 + 0x26);
  if ((bVar1 & 1) != 0) {
    tbc_call((const void *)tbc_fn_c8e4f, param_2);
  }
  if ((bVar1 & 2) != 0) {
    tbc_call((const void *)tbc_fn_c8e4f, param_2);
  }
  if ((bVar1 & 4) != 0) {
    tbc_call((const void *)tbc_fn_c8e4f, param_2);
  }
  if ((bVar1 & 8) != 0) {
    tbc_call((const void *)tbc_fn_c8e4f, param_2);
  }
  if ((bVar1 & 0x10) != 0) {
    if ((char *)(uintptr_t)*(uint16_t *)(uintptr_t)(iVar4 + 0x3e) == param_2) {
      tbc_call((const void *)tbc_fn_c8e4f, param_2);
      tbc_call((const void *)tbc_fn_c9190, param_2);
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfffd;
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4);
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfffb;
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) | 4;
    }
    else {
      pcVar3 = param_2;
      tbc_call((const void *)tbc_fn_c62ac, (char *)(uintptr_t)*(uint16_t *)(uintptr_t)(iVar4 + 0x3e));
      uStack_18 = (char *)CONCAT22(uVar5,pcVar3);
      if (*uStack_18 == '\0') {
        *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfffb;
        iVar2 = tbc_call((const void *)tbc_fn_c8ec0, param_2);
        *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) | iVar2 << 2;
      }
      else if (*uStack_18 != '\x01') goto LAB_c000_8e11;
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfffd;
      iVar2 = tbc_call((const void *)tbc_fn_c8ec0, param_2);
      *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) | iVar2 << 1;
    }
  }
LAB_c000_8e11:
  if ((bVar1 & 0x20) != 0) {
    *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) & 0xfff7;
    iVar2 = tbc_call((const void *)tbc_fn_c8ec0, param_2);
    *(uint16_t *)(uintptr_t)(iVar4 + 4) = *(uint16_t *)(uintptr_t)(iVar4 + 4) | iVar2 << 3;
  }
  return;
}

/** @brief tbc_fn_c8e4f @ c000:8e4f (phys 0xC8E4F, 0xC8E4F..0xC8EBF, 113 B) */
void tbc_fn_c8e4f(uint16_t param_1,uint32_t param_2,uint16_t param_3)
{
    int iVar1 = 0;
    uint32_t uVar2 = 0;
    uint8_t bVar3 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_e = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)uVar2;
    (void)bVar3;
    (void)unaff_DS;
    (void)uStack_e;
    (void)uStack_a;
  iVar1 = *(int *)(uintptr_t)(0xa798);
  tbc_call((const void *)tbc_fn_c9190, param_1);
  uVar2 = *(uint32_t *)(uintptr_t)((param_3 & 0xfffc) + 0xb9c6);
  uStack_e = (uint16_t *)
             CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                      (uint16_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (iVar1 + 0x90) * 2 + 2));
  bVar3 = (uint8_t)param_3 & 3;
  TBC_LO8(uStack_a) = (uint8_t)*uStack_e;
  TBC_HI8(uStack_a) = (uint8_t)((uint16_t)*uStack_e >> 8);
  uStack_a = CONCAT11(TBC_HI8(uStack_a) | bVar3 | 8,(uint8_t)uStack_a | bVar3 | 8);
  *uStack_e = uStack_a;
  *(int *)(uintptr_t)((int)(uintptr_t)param_2 + 2) = iVar1;
  return;
}

/** @brief tbc_fn_c8ec0 @ c000:8ec0 (phys 0xC8EC0, 0xC8EC0..0xC8FAB, 236 B) */
uint8_t tbc_fn_c8ec0(uint16_t param_1,uint16_t param_2,int *param_3,uint16_t param_4)
{
    int iVar1 = 0;
    uint32_t uVar2 = 0;
    uint8_t bVar3 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_12 = 0;
    uint8_t bStack_d = 0;
    uint16_t uStack_c = 0;
    uint8_t uStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)iVar1;
    (void)uVar2;
    (void)bVar3;
    (void)unaff_DS;
    (void)uStack_12;
    (void)bStack_d;
    (void)uStack_c;
    (void)uStack_9;
  bVar3 = (uint8_t)param_4 & 3;
  uStack_c = 0;
  do {
    if (1 < uStack_c) {
      iVar1 = *(int *)(uintptr_t)(0xa798);
      *param_3 = iVar1;
      uVar2 = *(uint32_t *)(uintptr_t)((param_4 & 0xfffc) + 0xb9c6);
      uStack_12 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                                   (uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (iVar1 + 0x90) * 2 + 2));
      bStack_d = *uStack_12;
      uStack_9 = 0;
LAB_c000_8f7c:
      tbc_call((const void *)tbc_fn_c9190, param_1);
      *uStack_12 = bStack_d | bVar3 | 8;
      return uStack_9;
    }
    if (((int *)(uintptr_t)(param_3))[uStack_c] != -0xd) {
      uVar2 = *(uint32_t *)(uintptr_t)((param_4 & 0xfffc) + 0xb9c6);
      uStack_12 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                                   (uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (((int *)(uintptr_t)(param_3))[uStack_c] + 0x90) * 2 + 3
                                           ));
      bStack_d = *uStack_12;
      if (((bStack_d & 8) == 0) && ((bStack_d == 0x10 || ((bStack_d & 3) == bVar3)))) {
        uStack_9 = 1;
        goto LAB_c000_8f7c;
      }
    }
    uStack_c = uStack_c + 1;
  } while( true );
}

/** @brief tbc_fn_c8fac @ c000:8fac (phys 0xC8FAC, 0xC8FAC..0xC9171, 454 B) */
void tbc_fn_c8fac(uint32_t param_1,uint16_t param_2,int param_3)
{
    uint8_t bVar1 = 0;
    uint32_t uVar2 = 0;
    int iVar3 = 0;
    uint8_t bVar4 = 0;
    uint16_t unaff_SI = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t unaff_DS = 0;
    uint8_t bStack_19 = 0;
    uint8_t * uStack_18 = 0;
    uint8_t * uStack_14 = 0;
    uint8_t * uStack_10 = 0;
    uint16_t uStack_c = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)bVar1;
    (void)uVar2;
    (void)iVar3;
    (void)bVar4;
    (void)unaff_SI;
    (void)iVar5;
    (void)uVar6;
    (void)uVar7;
    (void)unaff_DS;
    (void)bStack_19;
    (void)uStack_18;
    (void)uStack_14;
    (void)uStack_10;
    (void)uStack_c;
  uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar5 = (int)(uintptr_t)param_1;
  bVar1 = *(uint8_t *)(uintptr_t)(iVar5 + 2);
  bVar4 = bVar1 & 3;
  if (param_3 == -0xf) {
    uVar2 = *(uint32_t *)(uintptr_t)((bVar1 & 0xfffc) + 0xb9c6);
    uStack_10 = (uint16_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                                 (uint16_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (bVar1 & 3) * 8 + 2));
    uStack_c = *uStack_10;
    uVar2 = *(uint32_t *)(uintptr_t)((bVar1 & 0xfffc) + 0xb9c6);
    uStack_18 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                                 (uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (uStack_c + 0x90) * 2 + 2));
    for (; uStack_c <= *(uint16_t *)(uintptr_t)(0xa798); uStack_c = uStack_c + 1) {
      for (unaff_SI = 0; unaff_SI < 2; unaff_SI = unaff_SI + 1) {
        bStack_19 = *uStack_18;
        if (((bStack_19 & 4) == 0) && ((bStack_19 == 0x10 || ((bStack_19 & 3) == bVar4)))) {
          if (unaff_SI == 1) {
            *uStack_10 = uStack_c + 1;
          }
          else {
            *uStack_10 = uStack_c;
          }
          goto LAB_c000_910a;
        }
        uStack_18 = (uint8_t *)CONCAT22(TBC_HI16(uStack_18),(uint8_t *)(uintptr_t)(uStack_18) + 1);
      }
    }
  }
  else {
    uVar2 = *(uint32_t *)(uintptr_t)((param_2 >> 6) * 4 + -0x4708);
    uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10);
    iVar3 = (int)(uintptr_t)uVar2 + ((param_2 & 0x3f) * 2 + 0x10) * 2;
    uStack_14 = (uint16_t *)CONCAT22(uVar7,(uint16_t *)(uintptr_t)(iVar3 + 2));
    uStack_c = *(uint16_t *)(uintptr_t)(iVar3 + 4);
    if ((uStack_c == 0xfff3) && (uStack_c = *uStack_14, uStack_c == 0xfff3)) {
      uStack_c = *(uint16_t *)(uintptr_t)(0xa798);
      *(uint16_t *)(uintptr_t)(iVar3 + 4) = uStack_c;
    }
    uVar2 = *(uint32_t *)(uintptr_t)((bVar1 & 0xfffc) + 0xb9c6);
    uStack_18 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),
                                 (uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + (uStack_c + 0x90) * 2 + 2));
    bStack_19 = *uStack_18;
    unaff_SI = 0;
    if ((bStack_19 & 4) == 4) {
      tbc_call((const void *)tbc_oper_debug_trap_handler);
    }
  }
LAB_c000_910a:
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79c) * 2 + 0x5ef4) = uStack_c;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79c) * 2 + -0x792c) = param_2;
  *(int *)(uintptr_t)(0xa79c) = *(int *)(uintptr_t)(0xa79c) + 1;
  if (uStack_c == *(uint16_t *)(uintptr_t)(0xa798)) {
    tbc_call((const void *)tbc_fn_c9172);
  }
  *(uint8_t *)(uintptr_t)(uStack_c + 0x7308) = *(uint8_t *)(uintptr_t)(uStack_c + 0x7308) | *(uint8_t *)(uintptr_t)(bVar1 + 0xbb90);
  *(char *)(uintptr_t)(uStack_c + 0x63f0) = *(char *)(uintptr_t)(uStack_c + 0x63f0) + '\x01';
  *uStack_18 = bStack_19 | bVar4 | 4;
  *(uint16_t *)(uintptr_t)(iVar5 + 4) = *(uint16_t *)(uintptr_t)(iVar5 + 4) & 0xfffe;
  *(uint16_t *)(uintptr_t)(iVar5 + 4) = *(uint16_t *)(uintptr_t)(iVar5 + 4) | unaff_SI;
  return;
}

/** @brief tbc_fn_c9172 @ c000:9172 (phys 0xC9172, 0xC9172..0xC918F, 30 B) */
void tbc_fn_c9172(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa798) + 0x63f0) = 0;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa798) + 0x7308) = 0;
  *(int *)(uintptr_t)(0xa798) = *(int *)(uintptr_t)(0xa798) + 1;
  return;
}

/** @brief tbc_fn_c9190 @ c000:9190 (phys 0xC9190, 0xC9190..0xC91FC, 109 B) */
void tbc_fn_c9190(int param_1,int param_2,int param_3,uint16_t param_4,uint16_t param_5)
{
    uint32_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)unaff_DS;
  uVar1 = *(uint32_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(0x63e7) * 4 + 0x63aa);
  *(int *)(uintptr_t)((int)(uintptr_t)uVar1 + (uint16_t)*(uint8_t *)(uintptr_t)(0x63e6) * 2) = param_3;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a0) * 2 + -0x7588) = param_1 << 4 | param_5;
  if (param_5 == 7) {
    *(int *)(uintptr_t)(0xa79e) = *(int *)(uintptr_t)(0xa79e) + 1;
  }
  *(int *)(uintptr_t)(0xa7a0) = *(int *)(uintptr_t)(0xa7a0) + 1;
  *(int *)(uintptr_t)(0x63e6) = *(int *)(uintptr_t)(0x63e6) + 1;
  if (param_3 == *(int *)(uintptr_t)(0xa798)) {
    tbc_call((const void *)tbc_fn_c9172);
  }
  *(uint8_t *)(uintptr_t)(param_3 + 0x7308) = *(uint8_t *)(uintptr_t)(param_3 + 0x7308) | *(uint8_t *)(uintptr_t)(param_2 + -0x4470);
  *(char *)(uintptr_t)(param_3 + 0x7308) = *(char *)(uintptr_t)(param_3 + 0x7308) + '\x01';
  return;
}

/** @brief tbc_fn_c91fd @ c000:91fd (phys 0xC91FD, 0xC91FD..0xC9279, 125 B) */
void tbc_fn_c91fd(int param_1,int param_2)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)unaff_DS;
  if (1 < (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0xa79c) - param_1)) {
    tbc_call((const void *)tbc_fn_c927a, *(int *)(uintptr_t)(0xa79c) - param_1);
  }
  uVar1 = *(int *)(uintptr_t)(0xa7a0) - param_2;
  if (1 < uVar1) {
    if (uVar1 < 0x101) {
      tbc_call((const void *)tbc_fn_c927a, uVar1);
    }
    else {
      tbc_call((const void *)tbc_fn_c93ad, uVar1);
    }
  }
  return;
}

/** @brief tbc_fn_c927a @ c000:927a (phys 0xC927A, 0xC927A..0xC93AC, 307 B) */
uint16_t tbc_fn_c927a(uint16_t param_1,uint16_t *param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t * puVar4 = 0;
    int iVar5 = 0;
    uint16_t * puVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uVar8 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)puVar4;
    (void)iVar5;
    (void)puVar6;
    (void)uVar7;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uVar8;
  uVar3 = param_1;
  if ((param_1 != 0) && (param_1 != 1)) {
    puVar6 = (uint16_t *)(uintptr_t)(param_3);
    uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
    puVar4 = (uint16_t *)(uintptr_t)(param_2);
    uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
    if (param_1 == 2) {
      if (puVar6[1] < *param_3) {
        uVar7 = *param_2;
        *param_2 = puVar4[1];
        puVar4[1] = uVar7;
      }
    }
    else {
      uStack_e = 3;
      for (uStack_c = 8; uStack_c < param_1 << 1; uStack_c = uStack_c << 1) {
        uStack_e = uStack_e + 1;
      }
      uStack_c = uStack_c - 1;
      for (uStack_10 = 1; uStack_10 < uStack_e; uStack_10 = uStack_10 + 1) {
        uStack_c = uStack_c - 1 >> 1;
        for (uStack_12 = uStack_c; uStack_12 < param_1; uStack_12 = uStack_12 + 1) {
          uVar1 = puVar4[uStack_12];
          uVar2 = puVar6[uStack_12];
          iVar5 = uStack_12 - uStack_c;
          do {
            if (puVar6[iVar5] <= uVar2) break;
            puVar4[iVar5 + uStack_c] = puVar4[iVar5];
            puVar6[iVar5 + uStack_c] = puVar6[iVar5];
            iVar5 = iVar5 - uStack_c;
          } while (-1 < iVar5);
          puVar4[iVar5 + uStack_c] = uVar1;
          uVar3 = iVar5 + uStack_c;
          puVar6[iVar5 + uStack_c] = uVar2;
        }
      }
    }
  }
  return uVar3;
}

/** @brief tbc_fn_c93ad @ c000:93ad (phys 0xC93AD, 0xC93AD..0xC9521, 372 B) */
void tbc_fn_c93ad(uint16_t param_1,uint32_t param_2,uint32_t param_3)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint32_t uVar3 = 0;
    uint32_t uVar4 = 0;
    int iVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)iVar5;
    (void)iVar6;
    (void)uVar7;
    (void)uVar8;
    (void)uStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_a;
  uStack_10 = 3;
  for (uStack_e = 8; uStack_e < param_1 << 1; uStack_e = uStack_e << 1) {
    uStack_10 = uStack_10 + 1;
  }
  uStack_e = uStack_e - 1;
  uStack_12 = 1;
  do {
    if (uStack_10 <= uStack_12) {
      return;
    }
    uStack_e = uStack_e - 1 >> 1;
    for (uStack_14 = uStack_e; uStack_14 < param_1; uStack_14 = uStack_14 + 1) {
      uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
      iVar6 = (int)(uintptr_t)param_2;
      uVar1 = *(uint16_t *)(uintptr_t)(uStack_14 * 2 + iVar6);
      uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
      iVar5 = (int)(uintptr_t)param_3;
      uVar3 = *(uint32_t *)(uintptr_t)((uStack_14 >> 8) * 4 + iVar5);
      uVar2 = *(uint16_t *)(uintptr_t)((uStack_14 & 0xff) * 2 + (int)(uintptr_t)uVar3);
      uStack_a = uStack_14 - uStack_e;
      do {
        uVar3 = *(uint32_t *)(uintptr_t)(iVar5 + (uint16_t)(uintptr_t)TBC_HI8(uStack_a) * 4);
        if (*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar3 + (uStack_a & 0xff) * 2) <= uVar2) break;
        *(uint16_t *)(uintptr_t)(iVar6 + (uStack_a + uStack_e) * 2) = *(uint16_t *)(uintptr_t)(iVar6 + uStack_a * 2);
        uVar3 = *(uint32_t *)(uintptr_t)((uint16_t)(uintptr_t)TBC_HI8(uStack_a) * 4 + iVar5);
        uVar4 = *(uint32_t *)(uintptr_t)((uStack_a + uStack_e >> 8) * 4 + iVar5);
        *(uint16_t *)(uintptr_t)((uStack_a + uStack_e & 0xff) * 2 + (int)(uintptr_t)uVar4) =
             *(uint16_t *)(uintptr_t)((uStack_a & 0xff) * 2 + (int)(uintptr_t)uVar3);
        uStack_a = uStack_a - uStack_e;
      } while (-1 < (int)(uintptr_t)uStack_a);
      uStack_a = uStack_a + uStack_e;
      *(uint16_t *)(uintptr_t)(iVar6 + uStack_a * 2) = uVar1;
      uVar3 = *(uint32_t *)(uintptr_t)((uStack_a >> 8) * 4 + iVar5);
      *(uint16_t *)(uintptr_t)((uStack_a & 0xff) * 2 + (int)(uintptr_t)uVar3) = uVar2;
    }
    uStack_12 = uStack_12 + 1;
  } while( true );
}

/** @brief tbc_fn_c9522 @ c000:9522 (phys 0xC9522, 0xC9522..0xC955B, 57 B) */
void tbc_fn_c9522(void)
{
    uint16_t unaff_CS = 0;
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)unaff_CS;
    (void)uVar1;
    (void)uVar2;
    (void)unaff_DS;
  if (0x25a < *(uint16_t *)(uintptr_t)(0xa79a)) {
    unaff_CS = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  uVar1 = unaff_CS;
  if (0xf18 < *(uint16_t *)(uintptr_t)(0xa798)) {
    uVar1 = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
  }
  uVar2 = uVar1;
  if (0x1d2 < *(uint16_t *)(uintptr_t)(0xa79c)) {
    uVar2 = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler, uVar1);
  }
  if (0xe90 < *(uint16_t *)(uintptr_t)(0xa7a0)) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, uVar2);
  }
  return;
}

/** @brief tbc_fn_c955c @ c000:955c (phys 0xC955C, 0xC955C..0xC95A6, 75 B) */
int tbc_fn_c955c(int param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
    (void)uVar2;
    (void)uVar3;
  uVar3 = 0;
  uVar2 = 0xe;
  iVar1 = *(int *)(uintptr_t)(param_1 * 2 + 0x416);
  tbc_call((const void *)tbc_fn_c0daa, iVar1,iVar1 >> 0xf);
  iVar1 = tbc_call((const void *)tbc_fn_c0e03, uVar2,uVar3);
  iVar1 = iVar1 + 0x800;
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  else if (0xfff < iVar1) {
    iVar1 = 0xfff;
  }
  return iVar1;
}

/** @brief tbc_fn_c95a7 @ c955:0057 (phys 0xC95A7, 0xC95A7..0xC997E, 984 B) */
void tbc_fn_c95a7(uint16_t param_1,uint32_t param_2)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    int iStack_28 = 0;
    int iStack_26 = 0;
    int iStack_24 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)uVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)iStack_28;
    (void)iStack_26;
    (void)iStack_24;
  uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar1 = *(int *)(uintptr_t)((int)(uintptr_t)param_2 + 4);
  uVar2 = *(uint16_t *)(uintptr_t)(iVar1 * 2 + 0x416);
  tbc_call((const void *)tbc_fn_c9aed, iVar1);
  tbc_call((const void *)tbc_fn_cffe3, 0x100);
  *(uint16_t *)(uintptr_t)(0x5edc) = 0x2d00;
  *(uint16_t *)(uintptr_t)(0x5ede) = 0x131;
  *(uint16_t *)(uintptr_t)(0x5ee0) = 0;
  tbc_call((const void *)tbc_fn_c6cba, 0x5edc,unaff_DS);
  tbc_call((const void *)tbc_fn_d41f0, iVar1);
  tbc_call((const void *)tbc_fn_c9c00, 1000);
  tbc_call((const void *)tbc_fn_d3f99, iVar1);
  tbc_call((const void *)tbc_fn_d3f72, iVar1);
  tbc_call((const void *)tbc_fn_c9b17, iVar1);
  if (((iStack_24 != 0) && (iVar3 = tbc_call((const void *)tbc_fn_cc84e, 0x32), iVar3 < 0xf1)) && (-0xf1 < iVar3)) {
    for (iStack_26 = 0; iStack_26 < 2; iStack_26 = iStack_26 + 1) {
      tbc_call((const void *)tbc_fn_c997f, iVar1);
      if (iStack_24 == 0) goto LAB_c000_9957;
    }
    for (iStack_26 = 0; iStack_26 < 2; iStack_26 = iStack_26 + 1) {
      tbc_call((const void *)tbc_fn_c997f, iVar1);
      if (iStack_24 == 0) goto LAB_c000_9957;
    }
    tbc_call((const void *)tbc_fn_d3f99, iVar1);
    tbc_call((const void *)tbc_fn_c9b17, iVar1);
    tbc_call((const void *)tbc_fn_d3f72, iVar1);
    tbc_call((const void *)tbc_fn_d41f0, iVar1);
    tbc_call((const void *)tbc_fn_c9c00, 1000);
    tbc_call((const void *)tbc_fn_c9b17, iVar1);
    if (iStack_24 == 0) {
      for (iStack_28 = 0; iStack_28 < 10; iStack_28 = iStack_28 + 1) {
        tbc_call((const void *)tbc_fn_d3f99, iVar1);
        tbc_call((const void *)tbc_fn_c9b17, iVar1);
      }
    }
    else {
      tbc_call((const void *)tbc_fn_cc975, 200);
      tbc_call((const void *)tbc_fn_d3f99, iVar1);
      tbc_call((const void *)tbc_fn_d3f72, iVar1);
      tbc_call((const void *)tbc_fn_c9b17, iVar1);
      if (iStack_24 != 0) {
        iVar3 = tbc_call((const void *)tbc_fn_cc84e, 0x14);
        tbc_call((const void *)tbc_fn_d41f0, iVar1);
        tbc_call((const void *)tbc_fn_d3f99, iVar1);
        tbc_call((const void *)tbc_fn_c9c00, 1000);
        tbc_call((const void *)tbc_fn_c9b17, iVar1);
        if ((iStack_24 != 0) && (iVar4 = tbc_call((const void *)tbc_fn_cc84e, 0x14), iVar4 != iVar3)) {
          uVar5 = tbc_call((const void *)tbc_fn_c73b9, 0x4000,0x333);
          *(uint16_t *)(uintptr_t)(iVar1 * 2 + 0x416) = uVar5;
          iVar3 = tbc_call((const void *)tbc_fn_c9c2b, iVar1);
          if (iVar3 != 0) {
            tbc_call((const void *)tbc_fn_d3f99, iVar1);
            tbc_call((const void *)tbc_fn_d41f0, iVar1);
            tbc_call((const void *)tbc_fn_d3f72, iVar1);
            tbc_call((const void *)tbc_fn_c9c00, 1000);
            tbc_call((const void *)tbc_fn_c9b17, iVar1);
            tbc_call((const void *)tbc_fn_c9aed, iVar1);
            goto LAB_c000_9940;
          }
        }
      }
    }
  }
LAB_c000_9957:
  *(uint16_t *)(uintptr_t)(iVar1 * 2 + 0x416) = uVar2;
  tbc_call((const void *)tbc_fn_d3f99, iVar1);
LAB_c000_9940:
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  return;
}

/** @brief tbc_fn_c997f @ c000:997f (phys 0xC997F, 0xC997F..0xC9AEC, 366 B) */
uint16_t tbc_fn_c997f(uint16_t param_1,uint16_t param_2,int param_3,int param_4,uint16_t *param_5)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    bool bVar3 = 0;
    uint16_t uStack_1a = 0;
    int iStack_18 = 0;
    int iStack_16 = 0;
    uint16_t uStack_10 = 0;
    int iStack_e = 0;
    int local_c = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)iVar1;
    (void)uVar2;
    (void)bVar3;
    (void)uStack_1a;
    (void)iStack_18;
    (void)iStack_16;
    (void)uStack_10;
    (void)iStack_e;
    (void)local_c;
  tbc_call((const void *)tbc_fn_d3f72, param_1);
  tbc_call((const void *)tbc_fn_c9b17, param_1);
  if (local_c != 0) {
    if (param_4 < 1) {
      iStack_e = tbc_call((const void *)tbc_fn_cc975, param_2);
    }
    else {
      iStack_e = tbc_call((const void *)tbc_fn_cc975, param_2);
    }
    iVar1 = tbc_call((const void *)tbc_fn_c9aed, param_1);
    uStack_10 = iVar1 + iStack_e;
    tbc_call((const void *)tbc_fn_d3f99, param_1);
    iStack_16 = 0;
    uStack_1a = 0;
    iStack_18 = 0;
    while ((uStack_10 = uStack_10 + param_4, -8000 < (int)(uintptr_t)uStack_10 && ((int)(uintptr_t)uStack_10 < 8000))) {
      tbc_call((const void *)tbc_fn_d3f99, param_1);
      iVar1 = tbc_call((const void *)tbc_fn_c9b17, param_1);
      if (local_c == 0) break;
      if ((((0 < param_4) && (param_3 + 0x80 < iVar1)) ||
          ((param_4 < 0 && (iVar1 < 0x80 - param_3)))) && (2 < iStack_16)) {
        *param_5 = 1;
        uVar2 = tbc_call((const void *)tbc_fn_c73b9, uStack_1a,iStack_18);
        tbc_call((const void *)tbc_fn_d3f99, param_1);
        return uVar2;
      }
      if ((0x80 - param_3 <= iVar1) && (iVar1 <= param_3 + 0x80)) {
        bVar3 = CARRY2(uStack_1a,uStack_10);
        uStack_1a = uStack_1a + uStack_10;
        iStack_18 = iStack_18 + ((int)(uintptr_t)uStack_10 >> 0xf) + (uint16_t)(uintptr_t)bVar3;
        iStack_16 = iStack_16 + 1;
      }
    }
  }
  *param_5 = 0;
  tbc_call((const void *)tbc_fn_d3f99, param_1);
  return 0;
}

/** @brief tbc_fn_c9aed @ c000:9aed (phys 0xC9AED, 0xC9AED..0xC9B16, 42 B) */
uint16_t tbc_fn_c9aed(uint16_t param_1)
{
    uint32_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_DS;
  uVar1 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
  return *(uint16_t *)(uintptr_t)((param_1 & 3) * 10 + (int)(uintptr_t)uVar1 + 0x2a0a);
}

/** @brief tbc_fn_c9b17 @ c000:9b17 (phys 0xC9B17, 0xC9B17..0xC9B83, 109 B) */
int tbc_fn_c9b17(uint16_t param_1,uint16_t *param_2)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    int local_a = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
    (void)local_a;
  iVar2 = tbc_call((const void *)tbc_fn_c9b84, param_1);
  if ((iVar2 != 0) &&
     (uVar1 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6),
     iVar2 = tbc_call((const void *)tbc_fn_c6ad0, (int)(uintptr_t)uVar1 + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10)), iVar2 == 0)) {
    *param_2 = 1;
    return local_a + 1 >> 1;
  }
  *param_2 = 0;
  return 0;
}

/** @brief tbc_fn_c9b84 @ c000:9b84 (phys 0xC9B84, 0xC9B84..0xC9BE4, 97 B) */
uint16_t tbc_fn_c9b84(uint16_t param_1)
{
    int iVar1 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_CS;
    (void)unaff_DS;
    (void)iStack_a;
  iStack_a = 0;
  while( true ) {
    if (5 < iStack_a) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
      return 0;
    }
    tbc_call((const void *)tbc_fn_d3f4b, param_1);
    tbc_call((const void *)tbc_fn_c9e33, param_1);
    tbc_call((const void *)tbc_fn_c774a, 0x5edc,unaff_DS);
    iVar1 = tbc_call((const void *)tbc_fn_c7935, 0);
    if (iVar1 == 0) break;
    unaff_CS = 0xd3f4;
    tbc_call((const void *)tbc_fn_d4045);
    iStack_a = iStack_a + 1;
  }
  return 1;
}

/** @brief tbc_fn_c9be5 @ c000:9be5 (phys 0xC9BE5, 0xC9BE5..0xC9BFF, 27 B) */
int tbc_fn_c9be5(int param_1)
{
    (void)param_1;
  if (param_1 < 0) {
    param_1 = -param_1;
  }
  return param_1;
}

/** @brief tbc_fn_c9c00 @ c000:9c00 (phys 0xC9C00, 0xC9C00..0xC9C2A, 43 B) */
void tbc_fn_c9c00(void)
{
    uint16_t uVar1 = 0;
    uint16_t in_DX = 0;
    char in_SF = 0;
    char in_OF = 0;
    uint32_t uVar2 = 0;
    (void)uVar1;
    (void)in_DX;
    (void)in_SF;
    (void)in_OF;
    (void)uVar2;
  uVar1 = tbc_call((const void *)tbc_fn_cabb0);
  do {
    uVar2 = tbc_call((const void *)tbc_fn_cabce, uVar1,in_DX);
    tbc_call((const void *)tbc_fn_c0cf1, uVar2);
  } while (in_OF != in_SF);
  return;
}

/** @brief tbc_fn_c9c2b @ c000:9c2b (phys 0xC9C2B, 0xC9C2B..0xC9D26, 252 B) */
uint16_t tbc_fn_c9c2b(uint16_t param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    bool bVar4 = 0;
    uint32_t uVar5 = 0;
    int iStack_14 = 0;
    int iStack_10 = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)bVar4;
    (void)uVar5;
    (void)iStack_14;
    (void)iStack_10;
  uVar5 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  iVar1 = (int)(uintptr_t)uVar5;
  iVar2 = (int)(uintptr_t)(param_1 & 3) >> 1;
  if ((param_1 & 1) == 0) {
    iStack_10 = 0;
  }
  else {
    iStack_10 = 4;
  }
  iStack_14 = (int)*(char *)(uintptr_t)(iVar1 + iVar2 * 0x94 + iStack_10 * 0xe + 0x2a6e);
  if ((iStack_14 < 1) && (-7 < iStack_14)) {
    tbc_call((const void *)tbc_fn_cde6a, *(uint16_t *)(uintptr_t)(iVar1 + iVar2 * 0x94 + iStack_10 * 0xe + 0x2a6c));
    uVar5 = tbc_call((const void *)tbc_fn_c0daa, 4000,0);
    for (; bVar4 = false, iStack_14 != 0; iStack_14 = iStack_14 + 1) {
      uVar5 = tbc_call((const void *)tbc_fn_c739f, uVar5);
    }
    tbc_call((const void *)tbc_fn_c0e2b, 0x7fff,0);
    if (bVar4) {
      uVar3 = 0;
    }
    else {
      iVar1 = tbc_call((const void *)tbc_fn_c955c, param_1);
      if ((iVar1 == 0) || (iVar1 == 0xfff)) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

/** @brief tbc_fn_c9d28 @ c000:9d28 (phys 0xC9D28, 0xC9D28..0xC9DA0, 121 B) */
uint16_t tbc_fn_c9d28(int param_1,int param_2,int param_3)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    bool bVar5 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)bVar5;
  uVar1 = *(uint32_t *)(uintptr_t)((param_1 >> 2) * 4 + -0x463a);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iVar2 = (int)(uintptr_t)uVar1;
  iVar3 = 0;
  while( true ) {
    if ((*(char *)(uintptr_t)(iVar2 + 0x2ba4) == '\0') && (*(char *)(uintptr_t)(iVar2 + 0x2ba5) == '\0')) {
      return 0;
    }
    if ((param_3 != 0) && (*(char *)(uintptr_t)(iVar2 + 0x2ba4) == '\0')) break;
    if (*(char *)(uintptr_t)((param_1 >> 2) + -0x4492) == -1) {
      return 0;
    }
    bVar5 = iVar3 == 0;
    iVar3 = iVar3 + -1;
    if (bVar5) {
      if (param_2 == 0) {
        return 1;
      }
      iVar3 = 0x3b;
      param_2 = param_2 + -1;
    }
  }
  return 0;
}

/** @brief tbc_fn_c9da1 @ c000:9da1 (phys 0xC9DA1, 0xC9DA1..0xC9E09, 104 B) */
uint16_t tbc_fn_c9da1(int param_1)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    bool bVar5 = 0;
    int iStack_e = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)bVar5;
    (void)iStack_e;
  uVar1 = *(uint32_t *)(uintptr_t)((param_1 >> 2) * 4 + -0x463a);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iVar2 = (int)(uintptr_t)uVar1;
  iStack_e = 9000;
  iVar3 = 0;
  while ((*(char *)(uintptr_t)(iVar2 + 0x2ba4) == '\b' || (*(char *)(uintptr_t)(iVar2 + 0x2ba5) == '\b'))) {
    if (*(char *)(uintptr_t)((param_1 >> 2) + -0x4492) == -1) {
      return 1;
    }
    bVar5 = iVar3 == 0;
    iVar3 = iVar3 + -1;
    if (bVar5) {
      if (iStack_e == 0) {
        return 1;
      }
      iVar3 = 0x3b;
      iStack_e = iStack_e + -1;
    }
  }
  return 0;
}

/** @brief tbc_fn_c9e0a @ c000:9e0a (phys 0xC9E0A, 0xC9E0A..0xC9E32, 41 B) */
void tbc_fn_c9e0a(int param_1)
{
    int iVar1 = 0;
    (void)param_1;
    (void)iVar1;
  iVar1 = tbc_call((const void *)tbc_fn_c9d28, param_1);
  if (iVar1 != 0) {
    tbc_call((const void *)tbc_fn_d3aa0, param_1 >> 2);
  }
  return;
}

/** @brief tbc_fn_c9e33 @ c000:9e33 (phys 0xC9E33, 0xC9E33..0xC9E5B, 41 B) */
void tbc_fn_c9e33(int param_1)
{
    int iVar1 = 0;
    (void)param_1;
    (void)iVar1;
  iVar1 = tbc_call((const void *)tbc_fn_c9d28, param_1);
  if (iVar1 != 0) {
    tbc_call((const void *)tbc_fn_d3aa0, param_1 >> 2);
  }
  return;
}

/** @brief tbc_fn_c9e5c @ c000:9e5c (phys 0xC9E5C, 0xC9E5C..0xC9E83, 40 B) */
void tbc_fn_c9e5c(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 2) = param_1 << 1;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xe000;
  return;
}

/** @brief tbc_fn_c9e84 @ c000:9e84 (phys 0xC9E84, 0xC9E84..0xC9E93, 16 B) */
void tbc_fn_c9e84(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4000;
  return;
}

/** @brief tbc_fn_c9e94 @ c000:9e94 (phys 0xC9E94, 0xC9E94..0xC9EB6, 35 B) */
void tbc_fn_c9e94(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x166) + 2) = 20000;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x166) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x166) + 6) = 0xe001;
  return;
}

/** @brief tbc_fn_c9eb8 @ c000:9eb8 (phys 0xC9EB8, 0xC9EB8..0xC9FD7, 288 B) */
void tbc_fn_c9eb8(uint16_t param_1,uint16_t *param_2)
{
    uint16_t * puVar1 = 0;
    int * piVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint8_t extraout_DH = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar9 = 0;
    (void)param_1;
    (void)param_2;
    (void)puVar1;
    (void)piVar2;
    (void)uVar3;
    (void)iVar4;
    (void)uVar5;
    (void)iVar6;
    (void)uVar7;
    (void)extraout_DH;
    (void)uVar8;
    (void)unaff_DS;
    (void)uVar9;
  if (*(char *)(uintptr_t)(((int)(uintptr_t)param_1 >> 2) + -0x4492) != -1) {
    uVar7 = param_1 & 0xfffc;
    uVar8 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(uVar7 + 0xb9c6) >> 0x10);
    iVar4 = (int)*(uint32_t *)(uintptr_t)(uVar7 + 0xb9c6);
    if ((*(int *)(uintptr_t)(iVar4 + 0x2804) == -0x532) || (*(int *)(uintptr_t)(iVar4 + 0x2804) == -0x532)) {
      uVar5 = tbc_call((const void *)tbc_fn_cabb0);
      *(uint16_t *)(uintptr_t)(0xb248) = uVar5;
      *(uint16_t *)(uintptr_t)(0xb24a) = uVar7;
      if (*(char *)(uintptr_t)(iVar4 + 0x2ba4) != '\0') {
        tbc_call((const void *)tbc_fn_c9e0a, param_1);
      }
      uVar9 = tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xb248),*(uint16_t *)(uintptr_t)(0xb24a));
      puVar1 = (uint16_t *)(uintptr_t)(0xb280);
      uVar7 = *puVar1;
      *puVar1 = *puVar1 + (uint16_t)(uintptr_t)uVar9;
      *(int *)(uintptr_t)(0xb282) =
           *(int *)(uintptr_t)(0xb282) + (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10) + (uint16_t)(uintptr_t)CARRY2(uVar7,(uint16_t)(uintptr_t)uVar9);
      *(int *)(uintptr_t)(0xb2c8) = *(int *)(uintptr_t)(0xb2c8) + 1;
      iVar6 = tbc_call((const void *)tbc_fn_ca022, iVar4 + 0x2ba8,uVar8);
      if (iVar6 == 0) {
        uVar5 = CONCAT11(extraout_DH,(char)*param_2);
        *(uint8_t *)(uintptr_t)(iVar4 + 0x2ba4) = (char)*param_2;
        *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(((int)(uintptr_t)param_1 >> 2) * 4 + -0x45b2) = 0x1144;
        if (*(int *)(uintptr_t)(0xb884) != 0) {
          uVar8 = tbc_call((const void *)tbc_fn_cabb0);
          *(uint16_t *)(uintptr_t)(0xb248) = uVar8;
          *(uint16_t *)(uintptr_t)(0xb24a) = uVar5;
          tbc_call((const void *)tbc_fn_c9e33, param_1);
          uVar7 = *param_2;
          if (0x3b < uVar7) {
            tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc9d2);
          }
          uVar9 = tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xb248),*(uint16_t *)(uintptr_t)(0xb24a));
          puVar1 = (uint16_t *)(uintptr_t)(uVar7 * 4 + 0x5d74);
          uVar3 = *puVar1;
          *puVar1 = *puVar1 + (uint16_t)(uintptr_t)uVar9;
          piVar2 = (int *)(uintptr_t)(uVar7 * 4 + 0x5d76);
          *piVar2 = *piVar2 + (int)(uintptr_t)((uint32_t)(uintptr_t)uVar9 >> 0x10) + (uint16_t)(uintptr_t)CARRY2(uVar3,(uint16_t)(uintptr_t)uVar9);
          piVar2 = (int *)(uintptr_t)(uVar7 * 2 + 0x5e64);
          *piVar2 = *piVar2 + 1;
        }
      }
      else {
        tbc_call((const void *)tbc_fn_c9fd8, param_1);
      }
    }
    else {
      tbc_call((const void *)tbc_fn_c9fd8, param_1);
    }
  }
  return;
}

/** @brief tbc_fn_c9fd8 @ c000:9fd8 (phys 0xC9FD8, 0xC9FD8..0xCA021, 74 B) */
void tbc_fn_c9fd8(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if ((param_1 < 0) || (0x87 < param_1)) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  tbc_call((const void *)tbc_fn_d3aa0, param_1 >> 2);
  return;
}

/** @brief tbc_fn_ca022 @ c000:a022 (phys 0xCA022, 0xCA022..0xCA06D, 76 B) */
uint16_t tbc_fn_ca022(int *param_1,uint16_t param_2,int *param_3)
{
    bool bVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    int iVar5 = 0;
    int * piVar6 = 0;
    int * piVar7 = 0;
    int * piVar8 = 0;
    int * piVar9 = 0;
    int * piVar10 = 0;
    uint16_t uVar11 = 0;
    bool bVar12 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)bVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)iVar5;
    (void)piVar6;
    (void)piVar7;
    (void)piVar8;
    (void)piVar9;
    (void)piVar10;
    (void)uVar11;
    (void)bVar12;
  uVar11 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
  piVar6 = (int *)(uintptr_t)(param_3);
  bVar12 = true;
  uVar2 = (uint16_t)*(uint8_t *)(uintptr_t)(*param_3 + -0x4370);
  uVar3 = uVar2;
  piVar7 = piVar6;
  piVar9 = param_1;
  iVar5 = 2;
  do {
    for (; uVar4 = uVar2, piVar8 = piVar6, piVar10 = param_1, uVar3 != 0; uVar3 = uVar3 - 1) {
      *piVar9 = *piVar7;
      piVar7 = piVar7 + 1;
      piVar9 = piVar9 + 1;
    }
    do {
      if (uVar4 == 0) break;
      bVar12 = *piVar8 == *piVar10;
      uVar4 = uVar4 - 1;
      piVar8 = piVar8 + 1;
      piVar10 = piVar10 + 1;
    } while (bVar12);
    if (bVar12) {
      return 0;
    }
    _DAT_0000_bbe2 = _DAT_0000_bbe2 + 1;
    bVar12 = iVar5 + -1 == 0;
    bVar1 = iVar5 < 1;
    uVar3 = uVar2;
    piVar7 = piVar6;
    piVar9 = param_1;
    iVar5 = iVar5 + -1;
    if (bVar1) {
      return uVar2;
    }
  } while( true );
}

/** @brief tbc_exec_ipc_poll_and_apply @ c000:a06e (phys 0xCA06E, 0xCA06E..0xCA14B, 222 B) */
uint16_t tbc_exec_ipc_poll_and_apply(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)unaff_DS;
    (void)uStack_c;
    (void)uStack_a;
  uVar2 = 0;
  while (*(int *)(uintptr_t)(0xa828) != 0) {
    uVar1 = tbc_call((const void *)tbc_exec_ipc_dispatch_one);
    uVar2 = uVar2 | uVar1;
  }
  if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
    uStack_c = 0;
    uStack_a = 0;
    while (*(char *)(uintptr_t)(0xa7b6) == '\0') {
      if (*(int *)(uintptr_t)(0xa828) == 0) {
        uStack_c = uStack_c + 1;
        if (uStack_c == 3000) {
          uStack_c = 0;
          uStack_a = 0;
          tbc_call((const void *)tbc_fn_ca6b2);
        }
      }
      else {
        uVar1 = tbc_call((const void *)tbc_exec_ipc_dispatch_one);
        uVar2 = uVar2 | uVar1;
        uStack_a = uStack_a + 1;
        if (uStack_a == 200) {
          uStack_c = 0;
          uStack_a = 0;
          tbc_call((const void *)tbc_fn_ca6b2);
        }
      }
    }
    if (*(char *)(uintptr_t)(0xc0a) != '\0') {
      *(uint8_t *)(uintptr_t)(0xc0a) = 0;
      uVar2 = 2;
    }
  }
  if ((uVar2 != 0) && (param_1 != 0)) {
    if ((uVar2 & 2) == 0) {
      if ((uVar2 & 8) == 0) {
        tbc_call((const void *)tbc_fn_d405c);
      }
      if ((uVar2 & 4) != 0) {
        tbc_call((const void *)tbc_fn_cd823);
      }
    }
    else {
      tbc_call((const void *)tbc_fn_c7a6a);
      if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
        tbc_call((const void *)tbc_fn_ca6b2);
      }
    }
  }
  return uVar2;
}

/** @brief tbc_main_task_ca14c @ c000:a14c (phys 0xCA14C, 0xCA14C..0xCA458, 781 B) */
void tbc_main_task_ca14c(void)
{
    uint8_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t extraout_DX = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    char cVar6 = 0;
    char cVar7 = 0;
    uint16_t uVar8 = 0;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)extraout_DX;
    (void)uVar4;
    (void)uVar5;
    (void)unaff_DS;
    (void)cVar6;
    (void)cVar7;
    (void)uVar8;
  tbc_call((const void *)tbc_fn_c5cc6);
  uVar1 = tbc_call((const void *)tbc_FUN_c000_1801, 0,0);
  *(uint8_t *)(uintptr_t)(0xa821) = uVar1;
  tbc_call((const void *)tbc_FUN_c000_199d, 2);
  tbc_call((const void *)tbc_FUN_c000_199d, 4);
  tbc_call((const void *)tbc_FUN_c000_199d, 1);
  tbc_call((const void *)tbc_fn_cb82d);
  tbc_call((const void *)tbc_FUN_c000_1856, 0x60);
  tbc_call((const void *)tbc_FUN_c000_1856, 1);
  tbc_call((const void *)tbc_FUN_c000_1856, 0xf8);
  while (*(int *)(uintptr_t)(0xa7c0) == 0) {
    if (*(int *)(uintptr_t)(0xa828) != 0) {
      tbc_call((const void *)tbc_exec_ipc_dispatch_one);
    }
  }
  tbc_call((const void *)tbc_FUN_c000_1856, 0xff);
  tbc_call((const void *)tbc_FUN_c000_1856, 0xf0);
  tbc_call((const void *)tbc_FUN_c000_1849);
  tbc_call((const void *)tbc_fn_ca6b2);
  tbc_call((const void *)tbc_fn_ca74c);
  tbc_call((const void *)tbc_fn_c7537);
  uVar4 = 0x12;
LAB_c000_a20c:
  do {
    uVar5 = 0xca06;
    tbc_call((const void *)tbc_fn_ca45d);
    while( true ) {
      do {
        while( true ) {
          do {
            while( true ) {
              if (*(int *)(uintptr_t)(0xa828) != 0) {
                uVar5 = 0xca06;
                uVar2 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1);
                if (uVar2 != 0) {
                  uVar4 = uVar4 | uVar2;
                  goto LAB_c000_a20c;
                }
              }
              if (*(int *)(uintptr_t)(0xee) == 1) break;
              if (*(int *)(uintptr_t)(0xb238) == 0) {
                tbc_call((const void *)tbc_fn_c7537);
              }
              uVar5 = 0xca06;
              tbc_call((const void *)tbc_fn_ca68e);
            }
            if (*(int *)(uintptr_t)(0xb6aa) == 0) {
              tbc_call((const void *)tbc_oper_debug_trap_handler, uVar5);
            }
            if ((uVar4 & 0x12) != 0) {
              *(uint16_t *)(uintptr_t)(0xa7a8) = 0;
              *(uint16_t *)(uintptr_t)(0xa7a6) = 0;
              *(uint16_t *)(uintptr_t)(0xa7ac) = 0;
              *(uint16_t *)(uintptr_t)(0xa7aa) = 0;
              *(uint16_t *)(uintptr_t)(0xb8ee) = 0xffff;
            }
            cVar7 = '\0';
            cVar6 = *(int *)(uintptr_t)(0xa44) < 0;
            uVar1 = *(int *)(uintptr_t)(0xa44) == 0;
            if (!(bool)uVar1) {
              uVar8 = 3;
              uVar5 = 0xd40;
              tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0xa4c),*(uint16_t *)(uintptr_t)(0xa4e));
              tbc_call((const void *)tbc_fn_c0cf1, uVar5,uVar8);
              if ((bool)uVar1 || cVar7 != cVar6) {
                uVar5 = extraout_DX;
                uVar4 = tbc_call((const void *)tbc_fn_d0180);
                if (uVar4 != 0) {
                  uVar8 = tbc_call((const void *)tbc_fn_cabb0);
                  *(uint16_t *)(uintptr_t)(0xa4c) = uVar8;
                  *(uint16_t *)(uintptr_t)(0xa4e) = uVar5;
                  goto LAB_c000_a20c;
                }
                uVar8 = tbc_call((const void *)tbc_fn_cabb0);
                *(uint16_t *)(uintptr_t)(0xa4c) = uVar8;
                *(uint16_t *)(uintptr_t)(0xa4e) = uVar5;
              }
            }
            tbc_call((const void *)tbc_fn_cc3fd);
            if (*(int *)(uintptr_t)(0xa7ae) == 0) {
              tbc_call((const void *)tbc_fn_c6366);
              tbc_call((const void *)tbc_fn_cac05);
            }
            tbc_call((const void *)tbc_fn_c6f86);
            uVar4 = tbc_call((const void *)tbc_fn_c708f);
            if (uVar4 != 0) goto LAB_c000_a20c;
            if (0 < *(int *)(uintptr_t)(0xa7b2)) {
              tbc_call((const void *)tbc_fn_cb697);
            }
            uVar5 = 0xca06;
            tbc_call((const void *)tbc_fn_ca708, 0);
            if (*(int *)(uintptr_t)(0xa7ae) == 0) {
              if (0 < *(int *)(uintptr_t)(0xa7b0)) {
                uVar5 = 0xc636;
                uVar4 = tbc_call((const void *)tbc_acq_channel_sweep_loop);
                if (uVar4 != 0) goto LAB_c000_a20c;
              }
              if (0 < *(int *)(uintptr_t)(0xa7b2)) {
                uVar5 = 0xcac0;
                uVar4 = tbc_call((const void *)tbc_fn_caf03);
                if (uVar4 != 0) {
                  if ((uVar4 & 0x12) == 0) {
                    *(int *)(uintptr_t)(0xa7aa) = *(int *)(uintptr_t)(0xa7aa) - *(int *)(uintptr_t)(0xa7b0);
                  }
                  goto LAB_c000_a20c;
                }
              }
            }
            else {
              uVar5 = 0xcc3f;
              uVar4 = tbc_call((const void *)tbc_fn_cc4da);
              if (uVar4 != 0) goto LAB_c000_a20c;
            }
            if (*(int *)(uintptr_t)(0xa7b0) == 0) {
              uVar5 = 0xca06;
              tbc_call((const void *)tbc_fn_ca6b2);
            }
            *(int *)(uintptr_t)(0xa7a6) = *(int *)(uintptr_t)(0xa7a6) + 1;
          } while (*(int *)(uintptr_t)(0xa7a6) != *(int *)(uintptr_t)(0xa798));
          *(uint16_t *)(uintptr_t)(0xa7ac) = 0;
          *(uint16_t *)(uintptr_t)(0xa7aa) = 0;
          *(uint16_t *)(uintptr_t)(0xa7a8) = 0;
          *(uint16_t *)(uintptr_t)(0xa7a6) = 0;
          if (*(int *)(uintptr_t)(0xec) != 0) break;
          if (*(int *)(uintptr_t)(0xa7a0) != 0) {
            while (*(int *)(uintptr_t)(0xb8ee) != *(int *)(uintptr_t)(0xa7a0)) {
              tbc_call((const void *)tbc_fn_cb1a1, *(uint16_t *)(uintptr_t)(0xa7a0));
              uVar2 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1);
              if ((uVar2 != 0) && (uVar4 = uVar4 | uVar2, (uVar4 & 0x12) != 0)) goto LAB_c000_a20c;
            }
          }
          *(uint16_t *)(uintptr_t)(0xee) = 0;
          *(uint16_t *)(uintptr_t)(0xec) = 1;
          *(uint8_t *)(uintptr_t)(0xa7b7) = 0;
          uVar5 = 0xd0fc;
          tbc_call((const void *)tbc_fn_d1000);
        }
      } while (*(char *)(uintptr_t)(0xa7b4) == '\0');
      if (*(uint16_t *)(uintptr_t)(0xa79e) < *(uint16_t *)(uintptr_t)(0xa7a0)) {
        while (*(uint16_t *)(uintptr_t)(0xa7bc) <= *(uint16_t *)(uintptr_t)(0xb6a6)) {
          tbc_call((const void *)tbc_fn_cb3fa);
          uVar5 = 0xca06;
          tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 0);
          if ((*(char *)(uintptr_t)(0xa7b4) == '\0') || (*(char *)(uintptr_t)(0xc0b) != '\0')) {
            tbc_call((const void *)tbc_fn_c7a6a);
            uVar4 = 0x12;
            goto LAB_c000_a20c;
          }
        }
      }
      *(int *)(uintptr_t)(0xa7be) = *(int *)(uintptr_t)(0xa7be) + -1;
      if (*(int *)(uintptr_t)(0xa7be) == 0) break;
      if (*(int *)(uintptr_t)(0xa7a0) != 0) {
        *(uint16_t *)(uintptr_t)(0xa7a0) = 0;
      }
    }
    *(uint8_t *)(uintptr_t)(0xa7b5) = 0;
    *(uint8_t *)(uintptr_t)(0xa7b6) = 0;
    iVar3 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1);
    uVar4 = iVar3 + 0x12;
  } while( true );
}

/** @brief tbc_fn_ca45d @ c000:a45d (phys 0xCA45D, 0xCA45D..0xCA4E7, 139 B) */
void tbc_fn_ca45d(void)
{
    char * in_BX = 0;
    uint16_t uVar1 = 0;
    char * pcVar2 = 0;
    uint16_t unaff_ES = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    char * pcStack_c = 0;
    char * _pcStack_c = 0;
    (void)in_BX;
    (void)uVar1;
    (void)pcVar2;
    (void)unaff_ES;
    (void)uVar3;
    (void)unaff_DS;
    (void)pcStack_c;
    (void)_pcStack_c;
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(0xb6a6));
  _pcStack_c = (char *)CONCAT22(unaff_ES,in_BX);
  uVar1 = *(uint16_t *)(uintptr_t)(0xb6a6);
  do {
    if ((int)(uintptr_t)uVar1 < 0) {
      return;
    }
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_c >> 0x10);
    pcVar2 = (char *)(uintptr_t)(_pcStack_c);
    if (*_pcStack_c == '\0') {
      (pcVar2 + 0x20)[0] = -7;
      (pcVar2 + 0x20)[1] = -1;
LAB_c000_a481:
      if (pcVar2[0x26] != '\0') {
        tbc_call((const void *)tbc_fn_c688a, pcVar2 + 0x4e,uVar3);
      }
    }
    else if (*_pcStack_c == '\x01') goto LAB_c000_a481;
    if ((uVar1 & 0xf) == 0) {
      if (0 < (int)(uintptr_t)uVar1) {
        tbc_call((const void *)tbc_fn_c62ac, uVar1 - 1);
        _pcStack_c = (char *)CONCAT22(uVar3,in_BX);
      }
    }
    else {
      _pcStack_c = (char *)CONCAT22(uVar3,pcVar2 + -100);
    }
    uVar1 = uVar1 - 1;
  } while( true );
}

/** @brief tbc_fn_ca4e8 @ c000:a4e8 (phys 0xCA4E8, 0xCA4E8..0xCA61C, 309 B) */
void tbc_fn_ca4e8(void)
{
    uint8_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t extraout_DX = 0;
    uint16_t extraout_DX_00 = 0;
    uint16_t extraout_DX_01 = 0;
    uint16_t unaff_DS = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint32_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t uVar10 = 0;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)extraout_DX;
    (void)extraout_DX_00;
    (void)extraout_DX_01;
    (void)unaff_DS;
    (void)cVar5;
    (void)cVar6;
    (void)uVar7;
    (void)uVar8;
    (void)uVar9;
    (void)uVar10;
  tbc_call((const void *)tbc_fn_c5cc6);
  uVar1 = tbc_call((const void *)tbc_FUN_c000_1801, 0,0);
  *(uint8_t *)(uintptr_t)(0xa81f) = uVar1;
  *(uint16_t *)(uintptr_t)(0xa822) = 1;
  if (*(int *)(uintptr_t)(0x10c) != 0) {
    uVar7 = tbc_call((const void *)tbc_fn_c35b3, 10);
    uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    cVar6 = '\0';
    cVar5 = (int)(uintptr_t)uVar7 < 0;
    uVar1 = (int)(uintptr_t)uVar7 == 0;
    if ((bool)uVar1) {
      uVar2 = tbc_call((const void *)tbc_fn_cabb0);
      uVar3 = uVar2;
      uVar4 = uVar9;
      tbc_call((const void *)tbc_fn_c2d34, uVar2,uVar9,uVar2,uVar9);
      while( true ) {
        do {
          tbc_call((const void *)tbc_fn_ca61f, uVar2,uVar9);
          uVar10 = 0x131;
          uVar8 = 0x2d00;
          tbc_call((const void *)tbc_fn_cabce, uVar2,uVar9);
          tbc_call((const void *)tbc_fn_c0cf1, uVar8,uVar10);
        } while (!(bool)uVar1 && cVar6 == cVar5);
        uVar7 = tbc_call((const void *)tbc_fn_c35b3, 10);
        uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
        if (((int)(uintptr_t)uVar7 == 1) || (*(int *)(uintptr_t)(0x10c) == 0)) break;
        uVar2 = tbc_call((const void *)tbc_fn_cabb0);
        cVar6 = '\0';
        cVar5 = '\0';
        uVar1 = 1;
        uVar10 = 0x393;
        uVar8 = 0x8700;
        tbc_call((const void *)tbc_fn_cabce, uVar3,uVar4);
        tbc_call((const void *)tbc_fn_c0cf1, uVar8,uVar10);
      }
    }
    *(uint16_t *)(uintptr_t)(0xc02a) = 1;
    do {
      while( true ) {
        uVar3 = uVar9;
        tbc_call((const void *)tbc_fn_ca61f);
        cVar6 = '\0';
        cVar5 = *(int *)(uintptr_t)(0x10e) < 0;
        if (0 < *(int *)(uintptr_t)(0x10e)) break;
        cVar6 = '\0';
        cVar5 = *(int *)(uintptr_t)(0x10e) < 0;
        uVar1 = *(int *)(uintptr_t)(0x10e) == 0;
        uVar9 = uVar3;
        if ((bool)cVar5) {
          uVar4 = tbc_call((const void *)tbc_fn_cabb0);
          do {
            uVar2 = 0;
            uVar9 = 20000;
            tbc_call((const void *)tbc_fn_cabce, uVar4,uVar3);
            tbc_call((const void *)tbc_fn_c0cf1, uVar9,uVar2);
            uVar9 = extraout_DX_01;
          } while (!(bool)uVar1 && cVar6 == cVar5);
        }
      }
      uVar7 = tbc_call((const void *)tbc_fn_cabce, *(uint16_t *)(uintptr_t)(0x5d68),*(uint16_t *)(uintptr_t)(0x5d6a));
      tbc_call((const void *)tbc_fn_c0cf1, uVar7);
      uVar9 = extraout_DX;
      if (cVar6 == cVar5) {
        tbc_call((const void *)tbc_timebase_bg_calibration, *(uint16_t *)(uintptr_t)(0x122));
        uVar9 = extraout_DX_00;
        uVar3 = tbc_call((const void *)tbc_fn_cabb0);
        *(uint16_t *)(uintptr_t)(0x5d68) = uVar3;
        *(uint16_t *)(uintptr_t)(0x5d6a) = uVar9;
      }
    } while( true );
  }
  tbc_call((const void *)tbc_fn_c2d34);
  tbc_call((const void *)tbc_fn_c365e);
  do {
    tbc_call((const void *)tbc_fn_ca61f);
  } while( true );
}

/** @brief tbc_fn_ca61f @ c000:a61f (phys 0xCA61F, 0xCA61F..0xCA64F, 49 B) */
void tbc_fn_ca61f(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_FUN_c000_a8b5);
  tbc_call((const void *)tbc_FUN_c000_1817, 4);
  *(uint16_t *)(uintptr_t)(0xa822) = 0;
  tbc_call((const void *)tbc_FUN_c000_199d, 3);
  tbc_call((const void *)tbc_fn_c0f29, 3);
  tbc_call((const void *)tbc_FUN_c000_a8b7);
  *(uint16_t *)(uintptr_t)(0xa822) = 1;
  return;
}

/** @brief tbc_fn_ca650 @ c000:a650 (phys 0xCA650, 0xCA650..0xCA68B, 60 B) */
void tbc_fn_ca650(void)
{
    uint16_t * puVar1 = 0;
    int * piVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    bool bVar4 = 0;
    (void)puVar1;
    (void)piVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)bVar4;
  tbc_call((const void *)tbc_fn_c5cc6);
  do {
    puVar1 = (uint16_t *)(uintptr_t)(0x5d70);
    uVar3 = *puVar1;
    *puVar1 = *puVar1 + 1;
    piVar2 = (int *)(uintptr_t)(0x5d72);
    *piVar2 = *piVar2 + (uint16_t)(uintptr_t)(0xfffe < uVar3);
    bVar4 = *piVar2 == 0;
    tbc_call((const void *)tbc_fn_c0e2b, 0,0);
    if (bVar4) {
      puVar1 = (uint16_t *)(uintptr_t)(0x5d6c);
      uVar3 = *puVar1;
      *puVar1 = *puVar1 + 1;
      *(int *)(uintptr_t)(0x5d6e) = *(int *)(uintptr_t)(0x5d6e) + (uint16_t)(uintptr_t)(0xfffe < uVar3);
    }
    tbc_call((const void *)tbc_FUN_c000_a8b7);
    tbc_call((const void *)tbc_FUN_c000_1849);
  } while( true );
}

/** @brief tbc_fn_ca68e @ c000:a68e (phys 0xCA68E, 0xCA68E..0xCA69F, 18 B) */
void tbc_fn_ca68e(void)
{
  tbc_call((const void *)tbc_fn_ca6b2);
  tbc_call((const void *)tbc_fn_ca708, 0);
  return;
}

/** @brief tbc_fn_ca6a0 @ c000:a6a0 (phys 0xCA6A0, 0xCA6A0..0xCA6B1, 18 B) */
void tbc_fn_ca6a0(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0xa822) != 0) {
    tbc_call((const void *)tbc_fn_ca6b2);
  }
  return;
}

/** @brief tbc_fn_ca6b2 @ c000:a6b2 (phys 0xCA6B2, 0xCA6B2..0xCA6CC, 27 B) */
void tbc_fn_ca6b2(void)
{
  tbc_call((const void *)tbc_FUN_c000_1817, 3);
  tbc_call((const void *)tbc_fn_c0f29, 4);
  tbc_call((const void *)tbc_FUN_c000_199d, 4);
  return;
}

/** @brief tbc_fn_ca6cd @ c000:a6cd (phys 0xCA6CD, 0xCA6CD..0xCA6E8, 28 B) */
void tbc_fn_ca6cd(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0xa822) == 0) {
    tbc_call((const void *)tbc_FUN_c000_199d, 4);
  }
  else {
    tbc_call((const void *)tbc_fn_ca6b2);
  }
  return;
}

/** @brief tbc_fn_ca6e9 @ c000:a6e9 (phys 0xCA6E9, 0xCA6E9..0xCA707, 31 B) */
void tbc_fn_ca6e9(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0x63ee) == 0) {
    tbc_call((const void *)tbc_fn_ca6a0);
  }
  else {
    tbc_call((const void *)tbc_fn_ca6cd);
  }
  tbc_call((const void *)tbc_fn_d405c);
  return;
}

/** @brief tbc_fn_ca708 @ c000:a708 (phys 0xCA708, 0xCA708..0xCA74B, 68 B) */
void tbc_fn_ca708(int param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
  for (iVar1 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar1; iVar1 = iVar1 + -1) {
    if ((*(int *)(uintptr_t)(iVar1 * 2 + -0x451a) != 0) || (param_1 != 0)) {
      tbc_call((const void *)tbc_fn_d41a6, *(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + iVar1 * 2) << 2);
    }
  }
  return;
}

/** @brief tbc_fn_ca74c @ c000:a74c (phys 0xCA74C, 0xCA74C..0xCA776, 43 B) */
void tbc_fn_ca74c(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  for (iVar1 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar1; iVar1 = iVar1 + -1) {
    tbc_call((const void *)tbc_fn_d435f, *(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + iVar1 * 2) << 2);
  }
  return;
}

/** @brief tbc_fn_cabb0 @ c000:abb0 (phys 0xCABB0, 0xCABB0..0xCABCD, 30 B) */
int tbc_fn_cabb0(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  do {
  } while (*(int *)(uintptr_t)(0xb242) != *(int *)(uintptr_t)(0xb242));
  return *(int *)(uintptr_t)(0xb242) * 10000 + (*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x166) >> 1);
}

/** @brief tbc_fn_cabce @ c000:abce (phys 0xCABCE, 0xCABCE..0xCABE8, 27 B) */
uint32_t tbc_fn_cabce(uint16_t param_1,int param_2)
{
    uint16_t uVar1 = 0;
    int in_DX = 0;
    int iVar2 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)in_DX;
    (void)iVar2;
  uVar1 = tbc_call((const void *)tbc_fn_cabb0);
  iVar2 = (in_DX - param_2) - (uint16_t)(uintptr_t)(uVar1 < param_1);
  if ((SBORROW2(in_DX,param_2) != SBORROW2(in_DX - param_2,(uint16_t)(uintptr_t)(uVar1 < param_1))) == iVar2 < 0) {
    return CONCAT22(iVar2,uVar1 - param_1);
  }
  return CONCAT22(iVar2 + 10000,uVar1 - param_1);
}

/** @brief tbc_fn_cabe9 @ c000:abe9 (phys 0xCABE9, 0xCABE9..0xCAC04, 28 B) */
int tbc_fn_cabe9(int param_1,int param_2,int param_3)
{
    int iVar1 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
  iVar1 = (int)(uintptr_t)((long)(uintptr_t)param_3 * (long)(uintptr_t)param_1);
  return (((int)(uintptr_t)((uint32_t)(uintptr_t)((long)(uintptr_t)param_3 * (long)(uintptr_t)param_1) >> 0x10) << 1 | (uint16_t)(uintptr_t)(iVar1 < 0)) << 1 |
         (uint16_t)(uintptr_t)(iVar1 << 1 < 0)) + param_2;
}

/** @brief tbc_fn_cac05 @ c000:ac05 (phys 0xCAC05, 0xCAC05..0xCAF02, 765 B) */
void tbc_fn_cac05(void)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t in_BX = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t auStack_9e [68] = {0};
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    int iStack_e = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    (void)bVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)in_BX;
    (void)uVar5;
    (void)unaff_ES;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)auStack_9e;
    (void)uStack_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)iStack_e;
    (void)uStack_c;
    (void)iStack_a;
  bVar1 = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x7308);
  *(uint16_t *)(uintptr_t)(0xa7b2) = bVar1 & 0xff7f;
  if ((bVar1 & 0x7f) != 0) {
    iStack_a = *(int *)(uintptr_t)(0xa7ac) + *(int *)(uintptr_t)(0xa7b2);
    iStack_e = -1;
    for (iVar2 = *(int *)(uintptr_t)(0xa7ac); iVar3 = iStack_e, iVar2 < iStack_a; iVar2 = iVar2 + 1) {
      iStack_e = iStack_e + 1;
      uVar5 = *(uint16_t *)(uintptr_t)(iVar2 * 2 + -0x7588);
      uStack_c = (int)(uintptr_t)uVar5 >> 4;
      tbc_call((const void *)tbc_fn_c62ac, uStack_c);
      uVar4 = (uint16_t)*(uint8_t *)(uintptr_t)(in_BX + 2);
      auStack_9e[iStack_e] = uVar4;
      uStack_12 = (uint16_t)*(char *)(uintptr_t)(in_BX + 0x3c);
      uVar5 = uVar5 & 0xf;
      uStack_10 = uVar4;
      if (uVar5 == 0) {
        in_BX = uStack_12;
        if ((int)(uintptr_t)uStack_12 < 0) {
          in_BX = -uStack_12;
        }
        tbc_call((const void *)tbc_fn_d411e, uVar4);
      }
      else if (uVar5 == 1) {
        in_BX = uStack_12;
        if ((int)(uintptr_t)uStack_12 < 0) {
          in_BX = -uStack_12;
        }
        in_BX = -in_BX;
        tbc_call((const void *)tbc_fn_d411e, uVar4);
      }
      else if (uVar5 == 2) {
        uStack_14 = *(uint16_t *)(uintptr_t)(in_BX + 0x38);
        in_BX = (uint16_t)*(uint8_t *)(uintptr_t)(in_BX + 0x3d);
        tbc_call((const void *)tbc_fn_d411e, uVar4);
      }
      else if (uVar5 == 3) {
        uStack_14 = *(uint16_t *)(uintptr_t)(in_BX + 0x38);
        in_BX = (uint16_t)*(uint8_t *)(uintptr_t)(in_BX + 0x3d);
        tbc_call((const void *)tbc_fn_d411e, uVar4);
      }
      else if (uVar5 == 4) {
        tbc_call((const void *)tbc_fn_d40c5, uVar4);
      }
      else if (uVar5 == 5) {
        uStack_16 = *(uint16_t *)(uintptr_t)(in_BX + 0x3e);
        uVar5 = uStack_c;
        if (uStack_16 != uStack_c) {
          tbc_call((const void *)tbc_fn_c62ac, uStack_16);
          uVar4 = (uint16_t)*(uint8_t *)(uintptr_t)(uVar5 + 2);
          auStack_9e[iStack_e] = uVar4;
          uStack_10 = uVar4;
          if (*(char *)(uintptr_t)(in_BX + 0x27) == '\0') {
            *(uint16_t *)(uintptr_t)(in_BX + 0x40) = *(uint16_t *)(uintptr_t)(uVar5 + 0x4a);
            *(uint16_t *)(uintptr_t)(in_BX + 0x42) = *(uint16_t *)(uintptr_t)(uVar5 + 0x4c);
            tbc_call((const void *)tbc_fn_ce355, in_BX,unaff_ES);
            uVar5 = in_BX;
          }
        }
        in_BX = uVar5;
        tbc_call((const void *)tbc_fn_d40c5, uStack_10);
      }
      else if (uVar5 == 6) {
        tbc_call((const void *)tbc_fn_d40c5, uVar4);
      }
      else if (uVar5 == 7) {
        tbc_call((const void *)tbc_fn_d40c5, uVar4);
      }
      else {
        tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
      }
    }
    for (; -1 < iVar3; iVar3 = iVar3 + -1) {
      tbc_call((const void *)tbc_fn_c9e33, auStack_9e[iVar3]);
    }
  }
  return;
}

/** @brief tbc_fn_caf03 @ c000:af03 (phys 0xCAF03, 0xCAF03..0xCB1A0, 670 B) */
uint16_t tbc_fn_caf03(void)
{
    char cVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    char * pcVar7 = 0;
    char * in_BX = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    int iStack_12 = 0;
    (void)cVar1;
    (void)iVar2;
    (void)iVar3;
    (void)iVar4;
    (void)uVar5;
    (void)iVar6;
    (void)pcVar7;
    (void)in_BX;
    (void)uVar8;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)iStack_12;
  if (*(int *)(uintptr_t)(0xa7b0) == 0) {
    tbc_call((const void *)tbc_fn_cb697);
  }
  iVar2 = *(int *)(uintptr_t)(0xa7ac) + *(int *)(uintptr_t)(0xa7b2);
  for (iVar6 = *(int *)(uintptr_t)(0xa7ac); iVar6 < iVar2; iVar6 = iVar6 + 1) {
    uVar8 = *(uint16_t *)(uintptr_t)(iVar6 * 2 + -0x7588);
    pcVar7 = (char *)(uintptr_t)((int)(uintptr_t)uVar8 >> 4);
    tbc_call((const void *)tbc_fn_c62ac, pcVar7);
    cVar1 = in_BX[2];
    uVar8 = uVar8 & 0xf;
    if (uVar8 == 0) {
      iVar3 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(int *)(uintptr_t)(in_BX + 0x4e) = iVar3;
      iVar4 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(int *)(uintptr_t)(in_BX + 0x50) = iVar3 + iVar4;
      pcVar7 = in_BX;
    }
    else if (uVar8 == 1) {
      iVar3 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(int *)(uintptr_t)(in_BX + 0x52) = iVar3;
      iVar4 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(int *)(uintptr_t)(in_BX + 0x54) = iVar3 + iVar4;
      pcVar7 = in_BX;
    }
    else if (uVar8 == 2) {
      iVar3 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(int *)(uintptr_t)(in_BX + 0x56) = iVar3;
      iVar4 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(int *)(uintptr_t)(in_BX + 0x58) = iVar3 + iVar4;
      pcVar7 = in_BX;
    }
    else if (uVar8 == 3) {
      pcVar7 = in_BX;
      iVar3 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      iVar4 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(int *)(uintptr_t)(in_BX + 0x5c) = iVar4;
      if (iVar4 < iVar3) {
        iVar3 = -1;
      }
      *(int *)(uintptr_t)(in_BX + 0x5a) = iVar3;
    }
    else if (uVar8 == 4) {
      pcVar7 = in_BX;
      uVar5 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(uint16_t *)(uintptr_t)(in_BX + 0x5e) = uVar5;
      *(uint16_t *)(uintptr_t)(in_BX + 0x22) = *(uint16_t *)(uintptr_t)(in_BX + 0x20);
    }
    else if (uVar8 == 5) {
      if (*(char **)(uintptr_t)(in_BX + 0x3e) != pcVar7) {
        tbc_call((const void *)tbc_fn_c62ac, *(char **)(uintptr_t)(in_BX + 0x3e));
        cVar1 = pcVar7[2];
        if (((*pcVar7 == '\0') && (pcVar7[9] != '\0')) && (pcVar7[0x15] != '\0')) {
          *(uint16_t *)(uintptr_t)(in_BX + 0x24) = *(uint16_t *)(uintptr_t)(pcVar7 + 0x20);
          pcVar7 = in_BX;
        }
        else {
          (in_BX + 0x24)[0] = -1;
          (in_BX + 0x24)[1] = -1;
        }
      }
      uVar5 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(uint16_t *)(uintptr_t)(in_BX + 0x60) = uVar5;
    }
    else if (uVar8 == 6) {
      pcVar7 = in_BX;
      uVar5 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(uint16_t *)(uintptr_t)(in_BX + 0x62) = uVar5;
      *(uint16_t *)(uintptr_t)(in_BX + 0x22) = *(uint16_t *)(uintptr_t)(in_BX + 0x20);
    }
    else if (uVar8 == 7) {
      pcVar7 = in_BX;
      uVar5 = tbc_call((const void *)tbc_fn_d3f19, cVar1);
      *(uint16_t *)(uintptr_t)(in_BX + 0x20) = uVar5;
      tbc_call((const void *)tbc_fn_c6d2b, in_BX,unaff_ES);
    }
    else {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
      pcVar7 = in_BX;
    }
    in_BX = pcVar7;
  }
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    iStack_12 = iVar2;
    if (*(char *)(uintptr_t)(0xa7b7) == '\0') {
      iStack_12 = *(int *)(uintptr_t)(0xb8ee);
    }
    tbc_call((const void *)tbc_fn_cb1a1, iStack_12);
  }
  else {
    tbc_call((const void *)tbc_fn_cb3fa);
  }
  *(int *)(uintptr_t)(0xa7ac) = iVar2;
  return 0;
}

/** @brief tbc_fn_cb1a1 @ c000:b1a1 (phys 0xCB1A1, 0xCB1A1..0xCB3F9, 601 B) */
void tbc_fn_cb1a1(int param_1)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    bool bVar3 = 0;
    int in_BX = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)bVar3;
    (void)in_BX;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_ES;
    (void)unaff_DS;
  bVar3 = false;
LAB_c000_b3ea:
  iVar4 = in_BX;
  if (*(int *)(uintptr_t)(0xb8f0) == 0) {
    return;
  }
  uVar1 = *(uint16_t *)(uintptr_t)(0xb8ee);
  *(int *)(uintptr_t)(0xb8ee) = *(int *)(uintptr_t)(0xb8ee) + 1;
  if (*(int *)(uintptr_t)(0xb8ee) == *(int *)(uintptr_t)(0xa7a0)) {
    if (*(char *)(uintptr_t)(0xa7b7) != '\0') {
      return;
    }
    if ((param_1 == -1) || (bVar3)) {
      *(uint16_t *)(uintptr_t)(0xb8ee) = 0xffff;
      return;
    }
    *(uint16_t *)(uintptr_t)(0xb8ee) = 0;
    bVar3 = true;
  }
  else if (*(int *)(uintptr_t)(0xb8ee) == param_1) {
    *(uint16_t *)(uintptr_t)(0xb8ee) = uVar1;
    return;
  }
  uVar5 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xb8ee) * 2 + -0x7588);
  tbc_call((const void *)tbc_fn_c62ac, (int)(uintptr_t)uVar5 >> 4);
  uVar5 = uVar5 & 0xf;
  in_BX = iVar4;
  if (uVar5 == 0) goto LAB_c000_b225;
  if (uVar5 == 1) {
    if (*(int *)(uintptr_t)(iVar4 + 0x52) == -7) goto LAB_c000_b3ea;
    iVar2 = *(int *)(uintptr_t)(iVar4 + 0x54);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x52) = 0xfff9;
    iVar4 = iVar2;
  }
  else if (uVar5 == 2) {
    if (*(int *)(uintptr_t)(iVar4 + 0x56) == -7) goto LAB_c000_b3ea;
    iVar2 = *(int *)(uintptr_t)(iVar4 + 0x58);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x56) = 0xfff9;
    iVar4 = iVar2;
  }
  else if (uVar5 == 3) {
    if (*(int *)(uintptr_t)(iVar4 + 0x5a) == -7) goto LAB_c000_b3ea;
    iVar2 = *(int *)(uintptr_t)(iVar4 + 0x5c);
    *(uint16_t *)(uintptr_t)(iVar4 + 0x5a) = 0xfff9;
    iVar4 = iVar2;
  }
  else if ((uVar5 == 4) || (uVar5 == 5)) {
    if ((*(int *)(uintptr_t)(iVar4 + 0x5e) == -7) ||
       (in_BX = *(int *)(uintptr_t)(iVar4 + 0x60), *(int *)(uintptr_t)(iVar4 + 0x60) == -7)) goto LAB_c000_b3ea;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x5e) = 0xfff9;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x60) = 0xfff9;
  }
  else {
    if (uVar5 != 6) {
      if (uVar5 != 7) {
        tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc62a);
        goto LAB_c000_b3d2;
      }
      goto LAB_c000_b3ea;
    }
    if (*(int *)(uintptr_t)(iVar4 + 0x62) == -7) goto LAB_c000_b3ea;
    *(uint16_t *)(uintptr_t)(iVar4 + 0x62) = 0xfff9;
  }
  goto LAB_c000_b3d2;
LAB_c000_b225:
  if (*(int *)(uintptr_t)(iVar4 + 0x4e) == -7) goto LAB_c000_b3ea;
  iVar2 = *(int *)(uintptr_t)(iVar4 + 0x50);
  *(uint16_t *)(uintptr_t)(iVar4 + 0x4e) = 0xfff9;
  iVar4 = iVar2;
LAB_c000_b3d2:
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xb8f4));
  *(int *)(uintptr_t)(0xb8f0) = *(int *)(uintptr_t)(0xb8f0) + -1;
  in_BX = iVar4;
  goto LAB_c000_b3ea;
}

/** @brief tbc_fn_cb3fa @ c000:b3fa (phys 0xCB3FA, 0xCB3FA..0xCB696, 669 B) */
void tbc_fn_cb3fa(void)
{
    uint8_t bVar1 = 0;
    uint16_t uVar2 = 0;
    char * in_BX = 0;
    char * pcVar3 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_c = 0;
    (void)bVar1;
    (void)uVar2;
    (void)in_BX;
    (void)pcVar3;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)uStack_c;
  do {
    if (*(uint16_t *)(uintptr_t)(0xb6a6) < *(uint16_t *)(uintptr_t)(0xa7bc)) {
      return;
    }
    if (*(int *)(uintptr_t)(0xb8f0) == 0) {
      return;
    }
    tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(0xa7bc));
    uStack_c = (char *)CONCAT22(unaff_ES,in_BX);
    pcVar3 = in_BX;
    if (((*uStack_c == '\0') || (*uStack_c == '\x01')) && (bVar1 = in_BX[0x26], bVar1 != 0)) {
      uVar2 = 0;
      if ((bVar1 & 1) != 0) {
        if (*(int *)(uintptr_t)(in_BX + 0x4e) == -7) {
          return;
        }
        uVar2 = 1;
      }
      if ((bVar1 & 2) != 0) {
        if (*(int *)(uintptr_t)(in_BX + 0x52) == -7) {
          return;
        }
        uVar2 = uVar2 + 1;
      }
      if ((bVar1 & 4) != 0) {
        if (*(int *)(uintptr_t)(in_BX + 0x56) == -7) {
          return;
        }
        uVar2 = uVar2 + 1;
      }
      if ((bVar1 & 8) != 0) {
        if (*(int *)(uintptr_t)(in_BX + 0x5a) == -7) {
          return;
        }
        uVar2 = uVar2 + 1;
      }
      if ((bVar1 & 0x10) != 0) {
        if (*(int *)(uintptr_t)(in_BX + 0x5e) == -7) {
          return;
        }
        if (*(int *)(uintptr_t)(in_BX + 0x60) == -7) {
          return;
        }
        uVar2 = uVar2 + 1;
      }
      if ((bVar1 & 0x20) != 0) {
        if (*(int *)(uintptr_t)(in_BX + 0x62) == -7) {
          return;
        }
        uVar2 = uVar2 + 1;
      }
      if (*(uint16_t *)(uintptr_t)(0xb8f0) < uVar2) {
        return;
      }
      *(int *)(uintptr_t)(0xb8f0) = *(int *)(uintptr_t)(0xb8f0) - uVar2;
      if ((bVar1 & 1) != 0) {
        pcVar3 = *(char **)(uintptr_t)(in_BX + 0x50);
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((bVar1 & 2) != 0) {
        pcVar3 = *(char **)(uintptr_t)(in_BX + 0x54);
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((bVar1 & 4) != 0) {
        pcVar3 = *(char **)(uintptr_t)(in_BX + 0x58);
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((bVar1 & 8) != 0) {
        pcVar3 = *(char **)(uintptr_t)(in_BX + 0x5c);
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((bVar1 & 0x10) != 0) {
        pcVar3 = *(char **)(uintptr_t)(in_BX + 0x60);
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((bVar1 & 0x20) != 0) {
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xb8f4));
        pcVar3 = in_BX;
      }
    }
    *(int *)(uintptr_t)(0xa7bc) = *(int *)(uintptr_t)(0xa7bc) + 1;
    in_BX = pcVar3;
  } while( true );
}

/** @brief tbc_fn_cb697 @ c000:b697 (phys 0xCB697, 0xCB697..0xCB705, 110 B) */
void tbc_fn_cb697(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int in_BX = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_c = 0;
    (void)iVar1;
    (void)uVar2;
    (void)iVar3;
    (void)in_BX;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)uStack_c;
  iVar1 = *(int *)(uintptr_t)(0xa7ac) + *(int *)(uintptr_t)(0xa7b2);
  while (iVar1 = iVar1 + -1, *(int *)(uintptr_t)(0xa7ac) <= iVar1) {
    uVar2 = *(uint16_t *)(uintptr_t)(iVar1 * 2 + -0x7588);
    iVar3 = (int)(uintptr_t)uVar2 >> 4;
    tbc_call((const void *)tbc_fn_c62ac, iVar3);
    uStack_c = in_BX;
    if ((uVar2 & 0xf) == 5) {
      if (*(int *)(uintptr_t)(in_BX + 0x3e) != iVar3) {
        tbc_call((const void *)tbc_fn_c62ac, *(int *)(uintptr_t)(in_BX + 0x3e));
        uStack_c = in_BX;
      }
    }
    tbc_call((const void *)tbc_fn_d4189, *(uint8_t *)(uintptr_t)(uStack_c + 2));
    in_BX = uStack_c;
  }
  return;
}

/** @brief tbc_mcu_shm_init_banks @ c000:b8bf (phys 0xCB8BF, 0xCB8BF..0xCBA6A, 428 B) */
void tbc_mcu_shm_init_banks(uint32_t param_1)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)iVar2;
    (void)iVar3;
    (void)unaff_DS;
    (void)iStack_a;
  uVar1 = *(uint32_t *)(uintptr_t)(0x146);
  iStack_a = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  for (iVar2 = 0; iVar2 < 2; iVar2 = iVar2 + 1) {
    *(uint16_t *)(uintptr_t)(iVar2 * 4 + -0x463a) = (int)(uintptr_t)uVar1;
    *(int *)(uintptr_t)(iVar2 * 4 + -0x4638) = iStack_a;
    iStack_a = iStack_a + 0x400;
  }
  uVar1 = *(uint32_t *)(uintptr_t)(0x14a);
  iStack_a = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  for (iVar2 = 2; iVar2 < 0x22; iVar2 = iVar2 + 1) {
    *(uint16_t *)(uintptr_t)(iVar2 * 4 + -0x463a) = (int)(uintptr_t)uVar1;
    *(int *)(uintptr_t)(iVar2 * 4 + -0x4638) = iStack_a;
    iStack_a = iStack_a + 0x400;
  }
  for (iVar2 = 0; iVar2 < 2; iVar2 = iVar2 + 1) {
    iVar3 = iVar2 * 4;
    uVar1 = *(uint32_t *)(uintptr_t)(0x192);
    *(int *)(uintptr_t)(iVar3 + -0x45b2) = (int)(uintptr_t)uVar1 + iVar3 + 0x200;
    *(uint16_t *)(uintptr_t)(iVar3 + -0x45b0) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  }
  *(uint16_t *)(uintptr_t)(0x5d66) = 0x2e19;
  *(uint16_t *)(uintptr_t)(0x5d62) = 0;
  *(uint16_t *)(uintptr_t)(0x5d64) = 0;
  for (iVar2 = 2; iVar2 < 0x22; iVar2 = iVar2 + 1) {
    uVar1 = *(uint32_t *)(uintptr_t)(0x192);
    *(int *)(uintptr_t)(iVar2 * 4 + -0x45b2) = (int)(uintptr_t)uVar1 + (iVar2 + 0xe) * 4 + 0x200;
    *(uint16_t *)(uintptr_t)(iVar2 * 4 + -0x45b0) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  }
  for (iVar2 = 0; iVar2 < 3; iVar2 = iVar2 + 1) {
    uVar1 = *(uint32_t *)(uintptr_t)(0x192);
    *(int *)(uintptr_t)(iVar2 * 4 + -0x452a) = (int)(uintptr_t)uVar1 + iVar2 * 0x40 + 0x202;
    *(uint16_t *)(uintptr_t)(iVar2 * 4 + -0x4528) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  }
  *(uint16_t *)(uintptr_t)(0xb9c4) = 0xffff;
  for (iVar2 = 0; iVar2 < 0x22; iVar2 = iVar2 + 1) {
    if (*(int *)(uintptr_t)((int)(uintptr_t)param_1 + iVar2 * 2) == 0) {
      *(uint8_t *)(uintptr_t)(iVar2 + -0x4492) = 0xff;
    }
    else {
      *(int *)(uintptr_t)(0xb9c4) = *(int *)(uintptr_t)(0xb9c4) + 1;
      uVar1 = *(uint32_t *)(uintptr_t)(iVar2 * 4 + -0x463a);
      iVar3 = *(int *)(uintptr_t)(0xb9c4);
      *(uint16_t *)(uintptr_t)(iVar3 * 4 + -0x4708) = (int)(uintptr_t)uVar1;
      *(uint16_t *)(uintptr_t)(iVar3 * 4 + -0x4706) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
      *(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + *(int *)(uintptr_t)(0xb9c4) * 2) = iVar2;
      *(uint8_t *)(uintptr_t)(iVar2 + -0x4492) = *(uint8_t *)(uintptr_t)(0xb9c4);
      uVar1 = *(uint32_t *)(uintptr_t)(iVar2 * 4 + -0x463a);
      *(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar1 + 0x2804) = 0xface;
    }
  }
  if (*(int *)(uintptr_t)(0xb9c4) < 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  if ((*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10 < 0x30) {
    iVar2 = 0x30;
  }
  else {
    iVar2 = (*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10;
  }
  if (iVar2 + -1 < 0x1d3) {
    if ((*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10 < 0x30) {
      iVar2 = 0x30;
    }
    else {
      iVar2 = (*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10;
    }
    iVar2 = iVar2 + -1;
  }
  else {
    iVar2 = 0x1d2;
  }
  *(int *)(uintptr_t)(0xb6a4) = iVar2;
  tbc_call((const void *)tbc_fn_c7b1b);
  return;
}

/** @brief tbc_fn_cba6b @ c000:ba6b (phys 0xCBA6B, 0xCBA6B..0xCBC7F, 533 B) */
void tbc_fn_cba6b(uint32_t param_1,uint16_t param_2,int *param_3,int *param_4)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    bool bVar4 = 0;
    uint32_t uVar5 = 0;
    int local_3e = 0;
    int local_3a = 0;
    int local_38 = 0;
    int iStack_36 = 0;
    int iStack_34 = 0;
    int iStack_32 = 0;
    int iStack_12 = 0;
    int iStack_10 = 0;
    int iStack_e = 0;
    int iStack_c = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)bVar4;
    (void)uVar5;
    (void)local_3e;
    (void)local_3a;
    (void)local_38;
    (void)iStack_36;
    (void)iStack_34;
    (void)iStack_32;
    (void)iStack_12;
    (void)iStack_10;
    (void)iStack_e;
    (void)iStack_c;
  bVar4 = false;
  iStack_c = 0;
  iStack_e = 0;
  iStack_10 = 0;
  iStack_12 = 0;
  if (0x1400 < param_2) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  uVar2 = (uint16_t)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_cbec5, uVar2,uVar3);
  tbc_call((const void *)tbc_fn_cc01f, param_2);
  tbc_call((const void *)tbc_fn_cc083, param_2 >> 8);
  tbc_call((const void *)tbc_fn_cc1b5, param_2);
  uVar5 = tbc_call((const void *)tbc_fn_c0daa, 10,0);
  tbc_call((const void *)tbc_fn_c0daa, 3,0);
  tbc_call((const void *)tbc_fn_c0cf1, uVar5);
  uVar5 = tbc_call((const void *)tbc_fn_c0daa, 10,0);
  tbc_call((const void *)tbc_fn_c0daa, 0xfffd,0xffff);
  tbc_call((const void *)tbc_fn_c0cf1, uVar5);
  uVar5 = tbc_call((const void *)tbc_fn_c0daa, 3,0);
  tbc_call((const void *)tbc_fn_c73b9, uVar5);
  uVar5 = tbc_call((const void *)tbc_fn_c0daa, 3,0);
  tbc_call((const void *)tbc_fn_c73b9, uVar5);
  tbc_call((const void *)tbc_fn_cc213, param_2);
  iStack_34 = 0;
  iStack_36 = 0;
  iVar1 = *(int *)(uintptr_t)(0xc9c);
  if (iVar1 == 0) {
    iStack_32 = 0;
  }
  else if (iVar1 == 1) {
    bVar4 = *(int *)(uintptr_t)(0xc9a) == 0;
    if (!bVar4) {
      iStack_32 = 5;
    }
  }
  else if (iVar1 == 3) {
    bVar4 = *(int *)(uintptr_t)(0xc9a) == 0;
    if (!bVar4) {
      iStack_32 = 4;
    }
  }
  else {
    bVar4 = true;
  }
  iVar1 = iStack_36;
  if (bVar4) {
    do {
      iStack_36 = iVar1;
      iStack_32 = tbc_call((const void *)tbc_fn_cc31b, iStack_36);
      iVar1 = iStack_36 + 1;
    } while (iStack_32 == 3);
    iStack_34 = *(int *)(uintptr_t)(iStack_36 * 4 + 0xc9a);
    iStack_36 = iStack_36 + 1;
  }
  while (iStack_32 != 0) {
    if (iStack_32 == 1) {
      iStack_c = iStack_c + 1;
    }
    else if (iStack_32 == 2) {
      iStack_e = iStack_e + 1;
    }
    else if (iStack_32 == 4) {
      iStack_10 = iStack_10 + 1;
    }
    else if (iStack_32 == 5) {
      iStack_12 = iStack_12 + 1;
    }
    iStack_34 = iStack_34 + 2;
    if (iStack_34 == *(int *)(uintptr_t)(iStack_36 * 4 + 0xc9a)) {
      if (iStack_32 == 1) {
        iStack_c = iStack_c + 1;
      }
      else if (iStack_32 == 2) {
        iStack_e = iStack_e + 1;
      }
      else if (iStack_32 == 4) {
        iStack_10 = iStack_10 + 1;
      }
      else if (iStack_32 == 5) {
        iStack_12 = iStack_12 + 1;
      }
      iStack_32 = tbc_call((const void *)tbc_fn_cc31b, iStack_36);
      iVar1 = iStack_36 + 1;
      iStack_36 = iStack_36 + 1;
      if (iStack_32 == 3) {
        do {
          iStack_36 = iVar1;
          iStack_32 = tbc_call((const void *)tbc_fn_cc31b, iStack_36);
          iVar1 = iStack_36 + 1;
        } while (iStack_32 == 3);
        iStack_34 = *(int *)(uintptr_t)(iStack_36 * 4 + 0xc9a);
        iStack_36 = iStack_36 + 1;
      }
      if ((iStack_32 == 6) && (iStack_c == 0)) {
        iStack_32 = 1;
      }
      else if ((iStack_32 == 7) && (iStack_e == 0)) {
        iStack_32 = 2;
      }
    }
  }
  if ((iStack_c == 0) && (0 < iStack_10)) {
    iStack_c = iStack_10;
  }
  if ((iStack_e == 0) && (0 < iStack_12)) {
    iStack_e = iStack_12;
  }
  if (iStack_c < 1) {
    tbc_call((const void *)tbc_fn_cc3a1, uVar2,uVar3);
    local_38 = local_38 << 6;
  }
  else {
    uVar5 = tbc_call((const void *)tbc_fn_c0dea, 6,0);
    local_38 = tbc_call((const void *)tbc_fn_c739f, uVar5);
  }
  if (iStack_e < 1) {
    if (iStack_c < 1) {
      local_3a = local_3e << 6;
    }
    else {
      tbc_call((const void *)tbc_fn_cc3a1, uVar2,uVar3);
      local_3a = local_3a << 6;
    }
  }
  else {
    uVar5 = tbc_call((const void *)tbc_fn_c0dea, 6,0);
    local_3a = tbc_call((const void *)tbc_fn_c739f, uVar5);
  }
  *param_3 = local_3a;
  *param_4 = local_38;
  return;
}

/** @brief tbc_fn_cbc80 @ c198:a300 (phys 0xCBC80, 0xCBC80..0xCBEC4, 578 B) */
void tbc_fn_cbc80(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t in_AX = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    int unaff_BP = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar6 = 0;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)in_AX;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_BP;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar6;
  do {
    puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x20);
    uVar2 = *puVar1;
    *puVar1 = *puVar1 + in_AX;
    *(int *)(uintptr_t)(unaff_BP + -0x1e) = *(int *)(uintptr_t)(unaff_BP + -0x1e) + (uint16_t)(uintptr_t)CARRY2(uVar2,in_AX);
    *(int *)(uintptr_t)(unaff_BP + -0x10) = *(int *)(uintptr_t)(unaff_BP + -0x10) + 1;
    do {
      while( true ) {
        while( true ) {
          while( true ) {
            *(int *)(uintptr_t)(unaff_BP + -0x32) = *(int *)(uintptr_t)(unaff_BP + -0x32) + 2;
            if (*(int *)(uintptr_t)(unaff_BP + -0x32) == *(int *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x34) * 4 + 0xc9a)) {
              iVar4 = *(int *)(uintptr_t)(unaff_BP + -0x30);
              if (iVar4 == 1) {
                uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6));
                puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x14);
                uVar2 = *puVar1;
                *puVar1 = *puVar1 + uVar3;
                *(int *)(uintptr_t)(unaff_BP + -0x12) = *(int *)(uintptr_t)(unaff_BP + -0x12) + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar3);
                *(int *)(uintptr_t)(unaff_BP + -10) = *(int *)(uintptr_t)(unaff_BP + -10) + 1;
              }
              else if (iVar4 == 2) {
                uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6));
                puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x18);
                uVar2 = *puVar1;
                *puVar1 = *puVar1 + uVar3;
                *(int *)(uintptr_t)(unaff_BP + -0x16) = *(int *)(uintptr_t)(unaff_BP + -0x16) + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar3);
                *(int *)(uintptr_t)(unaff_BP + -0xc) = *(int *)(uintptr_t)(unaff_BP + -0xc) + 1;
              }
              else if (iVar4 == 4) {
                uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6));
                puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x1c);
                uVar2 = *puVar1;
                *puVar1 = *puVar1 + uVar3;
                *(int *)(uintptr_t)(unaff_BP + -0x1a) = *(int *)(uintptr_t)(unaff_BP + -0x1a) + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar3);
                *(int *)(uintptr_t)(unaff_BP + -0xe) = *(int *)(uintptr_t)(unaff_BP + -0xe) + 1;
              }
              else if (iVar4 == 5) {
                uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6));
                puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x20);
                uVar2 = *puVar1;
                *puVar1 = *puVar1 + uVar3;
                *(int *)(uintptr_t)(unaff_BP + -0x1e) = *(int *)(uintptr_t)(unaff_BP + -0x1e) + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar3);
                *(int *)(uintptr_t)(unaff_BP + -0x10) = *(int *)(uintptr_t)(unaff_BP + -0x10) + 1;
              }
              uVar5 = *(uint16_t *)(uintptr_t)(unaff_BP + -0x34);
              *(int *)(uintptr_t)(unaff_BP + -0x34) = *(int *)(uintptr_t)(unaff_BP + -0x34) + 1;
              iVar4 = tbc_call((const void *)tbc_fn_cc31b, uVar5);
              *(int *)(uintptr_t)(unaff_BP + -0x30) = iVar4;
              if (iVar4 == 3) {
                do {
                  uVar5 = *(uint16_t *)(uintptr_t)(unaff_BP + -0x34);
                  *(int *)(uintptr_t)(unaff_BP + -0x34) = *(int *)(uintptr_t)(unaff_BP + -0x34) + 1;
                  iVar4 = tbc_call((const void *)tbc_fn_cc31b, uVar5);
                  *(int *)(uintptr_t)(unaff_BP + -0x30) = iVar4;
                } while (iVar4 == 3);
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x32) =
                     *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(unaff_BP + -0x34) + -1) * 4 + 0xc9a);
              }
              if ((*(int *)(uintptr_t)(unaff_BP + -0x30) == 6) && (*(int *)(uintptr_t)(unaff_BP + -10) == 0)) {
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x30) = 1;
              }
              else if ((*(int *)(uintptr_t)(unaff_BP + -0x30) == 7) && (*(int *)(uintptr_t)(unaff_BP + -0xc) == 0)) {
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x30) = 2;
              }
            }
            if (*(int *)(uintptr_t)(unaff_BP + -0x30) == 0) {
              if ((*(int *)(uintptr_t)(unaff_BP + -10) == 0) && (0 < *(int *)(uintptr_t)(unaff_BP + -0xe))) {
                *(uint16_t *)(uintptr_t)(unaff_BP + -10) = *(uint16_t *)(uintptr_t)(unaff_BP + -0xe);
                uVar5 = *(uint16_t *)(uintptr_t)(unaff_BP + -0x1a);
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x14) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x1c);
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x12) = uVar5;
              }
              if ((*(int *)(uintptr_t)(unaff_BP + -0xc) == 0) && (0 < *(int *)(uintptr_t)(unaff_BP + -0x10))) {
                *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x10);
                uVar5 = *(uint16_t *)(uintptr_t)(unaff_BP + -0x1e);
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x18) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x20);
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x16) = uVar5;
              }
              *(uint16_t *)(uintptr_t)(unaff_BP + -0x3a) = 0;
              if (*(int *)(uintptr_t)(unaff_BP + -10) < 1) {
                tbc_call((const void *)tbc_fn_cc3a1, (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6),
                              (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6) >> 0x10));
                *(int *)(uintptr_t)(unaff_BP + -0x36) = *(int *)(uintptr_t)(unaff_BP + -0x36) << 6;
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x3a) = 1;
              }
              else {
                uVar6 = tbc_call((const void *)tbc_fn_c0dea, 6,0);
                uVar5 = tbc_call((const void *)tbc_fn_c739f, uVar6);
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x36) = uVar5;
              }
              if (*(int *)(uintptr_t)(unaff_BP + -0xc) < 1) {
                if (*(int *)(uintptr_t)(unaff_BP + -0x3a) == 0) {
                  tbc_call((const void *)tbc_fn_cc3a1, (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6),
                                (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6) >> 0x10));
                  *(int *)(uintptr_t)(unaff_BP + -0x38) = *(int *)(uintptr_t)(unaff_BP + -0x38) << 6;
                }
                else {
                  *(int *)(uintptr_t)(unaff_BP + -0x38) = *(int *)(uintptr_t)(unaff_BP + -0x3c) << 6;
                }
              }
              else {
                uVar6 = tbc_call((const void *)tbc_fn_c0dea, 6,0);
                uVar5 = tbc_call((const void *)tbc_fn_c739f, uVar6);
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x38) = uVar5;
              }
              *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 0xc) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x38);
              *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 0x10) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x36);
              return;
            }
            iVar4 = *(int *)(uintptr_t)(unaff_BP + -0x30);
            if (iVar4 != 1) break;
            uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) + (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6))
            ;
            puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x14);
            uVar2 = *puVar1;
            *puVar1 = *puVar1 + uVar3;
            *(int *)(uintptr_t)(unaff_BP + -0x12) = *(int *)(uintptr_t)(unaff_BP + -0x12) + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar3);
            *(int *)(uintptr_t)(unaff_BP + -10) = *(int *)(uintptr_t)(unaff_BP + -10) + 1;
          }
          if (iVar4 != 2) break;
          uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) + (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6));
          puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x18);
          uVar2 = *puVar1;
          *puVar1 = *puVar1 + uVar3;
          *(int *)(uintptr_t)(unaff_BP + -0x16) = *(int *)(uintptr_t)(unaff_BP + -0x16) + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar3);
          *(int *)(uintptr_t)(unaff_BP + -0xc) = *(int *)(uintptr_t)(unaff_BP + -0xc) + 1;
        }
        if (iVar4 != 4) break;
        uVar3 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) + (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6));
        puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + -0x1c);
        uVar2 = *puVar1;
        *puVar1 = *puVar1 + uVar3;
        *(int *)(uintptr_t)(unaff_BP + -0x1a) = *(int *)(uintptr_t)(unaff_BP + -0x1a) + (uint16_t)(uintptr_t)CARRY2(uVar2,uVar3);
        *(int *)(uintptr_t)(unaff_BP + -0xe) = *(int *)(uintptr_t)(unaff_BP + -0xe) + 1;
      }
    } while (iVar4 != 5);
    in_AX = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0x32) + (int)*(uint32_t *)(uintptr_t)(unaff_BP + 6));
  } while( true );
}

/** @brief tbc_fn_cbec5 @ c000:bec5 (phys 0xCBEC5, 0xCBEC5..0xCC01E, 346 B) */
void tbc_fn_cbec5(uint8_t *param_1,uint16_t param_2,uint16_t param_3)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t unaff_DS = 0;
    int iStack_12 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)iVar4;
    (void)unaff_DS;
    (void)iStack_12;
  uVar3 = param_3 - param_2;
  tbc_call((const void *)tbc_fn_c0daa, (uint16_t)*param_1 << 6,0);
  iStack_12 = 1;
  for (iVar4 = 2; iVar4 < (int)(uintptr_t)(param_2 * 2 + 1); iVar4 = iVar4 << 1) {
    iStack_12 = iStack_12 + 1;
  }
  for (uVar2 = 0; uVar2 < param_2; uVar2 = uVar2 + 1) {
  }
  for (uVar2 = 0; uVar2 <= param_2; uVar2 = uVar2 + 1) {
    uVar1 = tbc_call((const void *)tbc_fn_c0f10, iStack_12,iStack_12 >> 0xf);
    *(uint16_t *)(uintptr_t)(uVar2 * 2 + 0xd62) = uVar1;
  }
  tbc_call((const void *)tbc_fn_c6b41, (uint8_t *)(uintptr_t)(param_1) + (uVar2 - (param_2 + 1)) * 2,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10));
  for (; uVar3 < param_3; uVar3 = uVar3 + 1) {
    uVar1 = tbc_call((const void *)tbc_fn_c0f10, iStack_12,iStack_12 >> 0xf);
    *(uint16_t *)(uintptr_t)(uVar3 * 2 + 0xd62) = uVar1;
  }
  return;
}

/** @brief tbc_fn_cc01f @ c000:c01f (phys 0xCC01F, 0xCC01F..0xCC082, 100 B) */
void tbc_fn_cc01f(int param_1)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_DS;
  *(int *)(uintptr_t)(0x3562) = *(int *)(uintptr_t)(0xd66) - *(int *)(uintptr_t)(0xd62);
  for (iVar1 = param_1 + -2; 0 < iVar1; iVar1 = iVar1 + -1) {
    *(int *)(uintptr_t)(iVar1 * 2 + 0x3562) =
         *(int *)(uintptr_t)((iVar1 + 1) * 2 + 0xd62) - *(int *)(uintptr_t)((iVar1 + -1) * 2 + 0xd62);
  }
  iVar1 = (param_1 + -1) * 2;
  *(int *)(uintptr_t)(iVar1 + 0x3562) = *(int *)(uintptr_t)(iVar1 + 0xd62) - *(int *)(uintptr_t)((param_1 + -3) * 2 + 0xd62);
  return;
}

/** @brief tbc_fn_cc083 @ c000:c083 (phys 0xCC083, 0xCC083..0xCC1B4, 306 B) */
void tbc_fn_cc083(uint16_t param_1,uint16_t param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_12 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)iVar4;
    (void)unaff_DS;
    (void)uStack_12;
  uVar3 = param_2 - param_1;
  tbc_call((const void *)tbc_fn_c0daa, *(int *)(uintptr_t)(0x3562),*(int *)(uintptr_t)(0x3562) >> 0xf);
  uStack_12 = 1;
  for (iVar4 = 2; iVar4 < (int)(uintptr_t)(param_1 * 2 + 1); iVar4 = iVar4 << 1) {
    uStack_12 = uStack_12 + 1;
  }
  for (uVar2 = 0; uVar2 < param_1; uVar2 = uVar2 + 1) {
  }
  for (uVar2 = 0; uVar2 <= param_1; uVar2 = uVar2 + 1) {
    uVar1 = tbc_call((const void *)tbc_fn_c0e03, uStack_12,uStack_12 >> 0xf);
    *(uint16_t *)(uintptr_t)(uVar2 * 2 + 0xd62) = uVar1;
  }
  tbc_call((const void *)tbc_fn_c6b9b, (uVar2 - (param_1 + 1)) * 2 + 0x3562,unaff_DS);
  for (; uVar3 < param_2; uVar3 = uVar3 + 1) {
    uVar1 = tbc_call((const void *)tbc_fn_c0e03, uStack_12,uStack_12 >> 0xf);
    *(uint16_t *)(uintptr_t)(uVar3 * 2 + 0xd62) = uVar1;
  }
  return;
}

/** @brief tbc_fn_cc1b5 @ c000:c1b5 (phys 0xCC1B5, 0xCC1B5..0xCC212, 94 B) */
void tbc_fn_cc1b5(int param_1,int *param_2,int *param_3)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)unaff_DS;
    (void)uStack_a;
  iVar1 = *(int *)(uintptr_t)((param_1 + -1) * 2 + 0xd62);
  uStack_a = iVar1;
  for (param_1 = param_1 + -2; -1 < param_1; param_1 = param_1 + -1) {
    if (*(int *)(uintptr_t)(param_1 * 2 + 0xd62) < iVar1) {
      iVar1 = *(int *)(uintptr_t)(param_1 * 2 + 0xd62);
    }
    else if (uStack_a < *(int *)(uintptr_t)(param_1 * 2 + 0xd62)) {
      uStack_a = *(int *)(uintptr_t)(param_1 * 2 + 0xd62);
    }
  }
  *param_3 = iVar1;
  *param_2 = uStack_a;
  return;
}

/** @brief tbc_fn_cc213 @ c000:c213 (phys 0xCC213, 0xCC213..0xCC31A, 264 B) */
void tbc_fn_cc213(int param_1,int param_2,int param_3)
{
    int iVar1 = 0;
    int * piVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    int iStack_10 = 0;
    int * piStack_e = 0;
    uint16_t uVar5 = 0;
    int iStack_a = 0;
    int * _piStack_e = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)piVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)iStack_10;
    (void)piStack_e;
    (void)uVar5;
    (void)iStack_a;
    (void)_piStack_e;
  iStack_10 = 0;
  _piStack_e = (int *)CONCAT22(unaff_DS,(int *)(uintptr_t)(0xc9a));
  iVar3 = *(int *)(uintptr_t)(0xd62);
  iStack_a = *(int *)(uintptr_t)(0xd64);
  for (uVar4 = 0; piVar2 = _piStack_e, uVar4 < param_1 - 1U; uVar4 = uVar4 + 1) {
    uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_piStack_e >> 0x10);
    if (param_2 == 0) {
LAB_c000_c29b:
      if (param_3 != 0) {
        if (param_3 < iVar3) {
          if (param_3 < iStack_a) goto LAB_c000_c2ea;
          piStack_e[1] = 3;
        }
        else if ((param_2 == 0) || (iStack_a < param_2)) {
          if (iStack_a <= param_3) goto LAB_c000_c2ea;
          piStack_e[1] = 2;
        }
        else {
          piStack_e[1] = 6;
        }
        goto LAB_c000_c253;
      }
    }
    else {
      if (iVar3 < param_2) {
        if (iStack_a < param_2) goto LAB_c000_c29b;
        piStack_e[1] = 1;
      }
      else if ((param_3 == 0) || (param_3 < iStack_a)) {
        if (param_2 <= iStack_a) goto LAB_c000_c29b;
        piStack_e[1] = 4;
      }
      else {
        piStack_e[1] = 5;
      }
LAB_c000_c253:
      *piVar2 = uVar4 << 1;
      _piStack_e = (int *)CONCAT22(uVar5,piStack_e + 2);
      iStack_10 = iStack_10 + 1;
      piVar2 = _piStack_e;
      if (iStack_10 == 0x31) break;
    }
LAB_c000_c2ea:
    _piStack_e = piVar2;
    iVar1 = uVar4 + 2;
    iVar3 = iStack_a;
    iStack_a = *(int *)(uintptr_t)(iVar1 * 2 + 0xd62);
  }
  ((int *)(uintptr_t)(_piStack_e))[1] = 0;
  *_piStack_e = (param_1 - 1U) * 2;
  return;
}

/** @brief tbc_fn_cc31b @ c000:c31b (phys 0xCC31B, 0xCC31B..0xCC3A0, 134 B) */
uint16_t tbc_fn_cc31b(int param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_DS;
  iVar1 = *(int *)(uintptr_t)(param_1 * 4 + 0xc9c);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else if (iVar1 == 2) {
    iVar1 = *(int *)(uintptr_t)((param_1 + 1) * 4 + 0xc9c);
    if (iVar1 == 0) {
      uVar2 = 7;
    }
    else if (iVar1 == 1) {
      uVar2 = 2;
    }
    else {
      uVar2 = 3;
    }
  }
  else if (iVar1 == 4) {
    iVar1 = *(int *)(uintptr_t)((param_1 + 1) * 4 + 0xc9c);
    if (iVar1 == 0) {
      uVar2 = 6;
    }
    else if (iVar1 == 3) {
      uVar2 = 1;
    }
    else {
      uVar2 = 3;
    }
  }
  else {
    uVar2 = 3;
  }
  return uVar2;
}

/** @brief tbc_fn_cc3a1 @ c000:c3a1 (phys 0xCC3A1, 0xCC3A1..0xCC3FB, 91 B) */
void tbc_fn_cc3a1(uint8_t *param_1,int param_2,uint16_t *param_3,uint16_t *param_4)
{
    uint8_t bVar1 = 0;
    uint8_t bVar2 = 0;
    uint8_t bStack_a = 0;
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)bVar1;
    (void)bVar2;
    (void)bStack_a;
    (void)bStack_9;
  bStack_a = *param_1;
  bStack_9 = bStack_a;
  for (; 1 < param_2; param_2 = param_2 + -1) {
    param_1 = (uint8_t *)CONCAT22(TBC_HI16(param_1),(uint8_t *)(uintptr_t)(param_1) + 2);
    bVar1 = *param_1;
    bVar2 = bVar1;
    if ((bVar1 <= bStack_9) && (bVar2 = bStack_9, bVar1 < bStack_a)) {
      bStack_a = bVar1;
    }
    bStack_9 = bVar2;
  }
  *param_3 = (uint16_t)(uintptr_t)bStack_9;
  *param_4 = (uint16_t)(uintptr_t)bStack_a;
  return;
}

/** @brief tbc_fn_cc3fd @ c000:c3fd (phys 0xCC3FD, 0xCC3FD..0xCC4D9, 221 B) */
void tbc_fn_cc3fd(void)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    int in_BX = 0;
    int iVar3 = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)bVar1;
    (void)iVar2;
    (void)in_BX;
    (void)iVar3;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)iStack_a;
  bVar1 = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x63f0);
  if ((bVar1 & 0x80) == 0) {
    *(uint16_t *)(uintptr_t)(0xa7ae) = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xa7b2) = 0;
    *(uint16_t *)(uintptr_t)(0xa7b0) = 0;
    *(uint16_t *)(uintptr_t)(0xa7ae) = bVar1 & 0xff7f;
    iVar2 = *(int *)(uintptr_t)(0xa7a8) + *(int *)(uintptr_t)(0xa7ae);
    iStack_a = -1;
    for (iVar3 = *(int *)(uintptr_t)(0xa7a8); iVar3 < iVar2; iVar3 = iVar3 + 1) {
      tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar3 * 2 + -0x7de0));
      iStack_a = iStack_a + 1;
      bVar1 = *(uint8_t *)(uintptr_t)(in_BX + 2);
      *(int *)(uintptr_t)(iStack_a * 2 + 0xc12) = (int)(uintptr_t)(uint16_t)(uintptr_t)bVar1 >> 2;
      tbc_call((const void *)tbc_fn_d3f4b, (uint16_t)(uintptr_t)bVar1);
    }
    for (; -1 < iStack_a; iStack_a = iStack_a + -1) {
      tbc_call((const void *)tbc_fn_c9e33, *(int *)(uintptr_t)(iStack_a * 2 + 0xc12) << 2);
    }
  }
  return;
}

/** @brief tbc_fn_cc4da @ c000:c4da (phys 0xCC4DA, 0xCC4DA..0xCC62B, 338 B) */
int tbc_fn_cc4da(void)
{
    int iVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int local_52 [34] = {0};
    int local_e = 0;
    int iStack_c = 0;
    int iStack_a = 0;
    (void)iVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_52;
    (void)local_e;
    (void)iStack_c;
    (void)iStack_a;
  iVar1 = *(int *)(uintptr_t)(0xa7a8) + *(int *)(uintptr_t)(0xa7ae);
  if (100 < *(uint16_t *)(uintptr_t)(0xa7ae)) {
    tbc_call((const void *)tbc_fn_c688a, local_52,unaff_SS);
    local_e = 0;
    iStack_c = 0;
    iVar3 = *(int *)(uintptr_t)(0xa7ae);
    uVar4 = 0xc688;
    while (iVar3 = iVar3 + -1, -1 < iVar3) {
      iVar2 = *(int *)(uintptr_t)(iVar3 * 2 + 0xc12);
      local_52[iVar2] = local_52[iVar2] + 1;
      if (local_52[iVar2] == 1) {
        iStack_c = iStack_c + 1;
      }
      else if (local_52[iVar2] == 2) {
        local_e = local_e + 1;
      }
      else {
        tbc_call((const void *)tbc_oper_debug_trap_handler, uVar4);
        uVar4 = 0xca77;
      }
    }
    if (100 < iStack_c) {
      tbc_call((const void *)tbc_fn_c688a, local_52,unaff_SS);
      iVar3 = tbc_call((const void *)tbc_fn_cc9d3, local_52,unaff_SS);
      if (iVar3 != 0) {
        return iVar3;
      }
      if (local_e < 0x65) {
        iStack_a = -1;
        for (iVar3 = *(int *)(uintptr_t)(0xa7a8); iVar3 < iVar1; iVar3 = iVar3 + 1) {
          iStack_a = iStack_a + 1;
          if (((local_52[*(int *)(uintptr_t)(iStack_a * 2 + 0xc12)] == 2) &&
              (tbc_call((const void *)tbc_fn_cc62c, iVar3), *(int *)(uintptr_t)(0xa828) != 0)) && (iVar2 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1), iVar2 != 0)
             ) {
            return iVar2;
          }
        }
      }
      else {
        iVar3 = tbc_call((const void *)tbc_fn_cc9d3, local_52,unaff_SS);
        if (iVar3 != 0) {
          return iVar3;
        }
      }
      goto LAB_c000_c622;
    }
  }
  for (iVar3 = *(int *)(uintptr_t)(0xa7a8); iVar3 < iVar1; iVar3 = iVar3 + 1) {
    tbc_call((const void *)tbc_fn_cc62c, iVar3);
    if ((*(int *)(uintptr_t)(0xa828) != 0) && (iVar2 = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1), iVar2 != 0)) {
      return iVar2;
    }
  }
LAB_c000_c622:
  *(int *)(uintptr_t)(0xa7a8) = iVar1;
  return 0;
}

/** @brief tbc_fn_cc62c @ c000:c62c (phys 0xCC62C, 0xCC62C..0xCC6AE, 131 B) */
void tbc_fn_cc62c(int param_1)
{
    uint16_t uVar1 = 0;
    int in_BX = 0;
    uint16_t unaff_ES = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_c [2] = {0};
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)in_BX;
    (void)unaff_ES;
    (void)unaff_DS;
    (void)local_c;
    (void)uStack_a;
  uVar1 = *(uint16_t *)(uintptr_t)(param_1 * 2 + -0x7de0);
  tbc_call((const void *)tbc_fn_c62ac, uVar1);
  if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a2)) {
    uStack_a = (*(uint16_t *)(uintptr_t)(in_BX + 4) & 0x20) >> 5;
  }
  else {
    uStack_a = (*(uint16_t *)(uintptr_t)(in_BX + 4) & 0x40) >> 6;
  }
  (*(tbc_fn_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(0xc0c))
            (0xc62a,*(uint8_t *)(uintptr_t)(in_BX + 2),uStack_a,*(uint16_t *)(uintptr_t)(0xb408),local_c);
  tbc_call((const void *)tbc_fn_cc6af, uVar1);
  return;
}

/** @brief tbc_fn_cc6af @ c000:c6af (phys 0xCC6AF, 0xCC6AF..0xCC719, 107 B) */
void tbc_fn_cc6af(int param_1,uint32_t param_2)
{
    uint16_t in_BX = 0;
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)in_BX;
    (void)uVar1;
    (void)unaff_DS;
  if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a2)) {
    while( true ) {
      uVar1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
      tbc_call((const void *)tbc_fn_c6bee, param_1);
      param_1 = *(int *)(uintptr_t)((int)(uintptr_t)param_2 + 6);
      if (param_1 == -0xd) break;
      tbc_call((const void *)tbc_fn_c62ac, param_1);
      param_2 = CONCAT22(uVar1,in_BX);
    }
  }
  else {
    tbc_call((const void *)tbc_fn_c6bee, param_1);
  }
  return;
}

/** @brief tbc_fn_cc71a @ c000:c71a (phys 0xCC71A, 0xCC71A..0xCC75F, 70 B) */
void tbc_fn_cc71a(uint16_t param_1,int param_2,uint16_t param_3,uint16_t *param_4,uint16_t *param_5)
{
    uint32_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
  uVar1 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iVar3 = (int)(uintptr_t)uVar1;
  tbc_call((const void *)tbc_fn_c68c2, iVar3 + (3 - param_2),uVar4);
  uVar2 = (uint16_t)*(uint8_t *)(uintptr_t)(iVar3 + (param_1 & 3) * 10 + 0x2a09);
  uVar4 = tbc_call((const void *)tbc_fn_cc84e, uVar2);
  *param_4 = uVar4;
  uVar4 = tbc_call((const void *)tbc_fn_cc84e, uVar2);
  *param_5 = uVar4;
  return;
}

/** @brief tbc_fn_cc760 @ c006:c700 (phys 0xCC760, 0xCC760..0xCC7B5, 86 B) */
void tbc_fn_cc760(void)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int unaff_BP = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack0004 = 0;
    uint16_t uStack0008 = 0;
    uint16_t uStack000a = 0;
    uint16_t uStack000c = 0;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_BP;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack0004;
    (void)uStack0008;
    (void)uStack000a;
    (void)uStack000c;
  uVar1 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(unaff_BP + -0x12) +
                          (*(uint16_t *)(uintptr_t)(unaff_BP + 6) & 3) * 10 + 0x2a09);
  uVar3 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + 6) * 2 + 0x306);
  uStack000c = *(uint16_t *)(uintptr_t)(unaff_BP + -8);
  uStack0004 = 0xc794;
  uStack0008 = uVar1;
  uStack000a = uVar3;
  uVar2 = tbc_call((const void *)tbc_fn_cc84e);
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 0xc) = uVar2;
  uStack000c = *(uint16_t *)(uintptr_t)(unaff_BP + -10);
  uStack0004 = 0xc7a7;
  uStack0008 = uVar1;
  uStack000a = uVar3;
  uVar3 = tbc_call((const void *)tbc_fn_cc84e);
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 0x10) = uVar3;
  return;
}

/** @brief tbc_fn_cc7b6 @ c000:c7b6 (phys 0xCC7B6, 0xCC7B6..0xCC84D, 152 B) */
void tbc_fn_cc7b6(uint16_t param_1,int param_2,uint16_t param_3,uint16_t *param_4,uint16_t *param_5)
{
    uint32_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
  uVar1 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
  iVar3 = (int)(uintptr_t)uVar1;
  tbc_call((const void *)tbc_fn_cba6b, iVar3 + (3 - param_2),uVar4);
  uVar2 = (uint16_t)*(uint8_t *)(uintptr_t)(iVar3 + (param_1 & 3) * 10 + 0x2a09);
  uVar4 = tbc_call((const void *)tbc_fn_cc8e1, uVar2);
  *param_4 = uVar4;
  uVar4 = tbc_call((const void *)tbc_fn_cc8e1, uVar2);
  *param_5 = uVar4;
  return;
}

/** @brief tbc_fn_cc84e @ c000:c84e (phys 0xCC84E, 0xCC84E..0xCC8E0, 147 B) */
uint16_t tbc_fn_cc84e(int param_1,uint16_t param_2,int param_3)
{
    int iVar1 = 0;
    uint8_t uVar2 = 0;
    char cVar3 = 0;
    char cVar4 = 0;
    uint32_t uVar5 = 0;
    uint32_t uStack_14 = 0;
    int iStack_10 = 0;
    uint16_t uStack_e = 0;
    uint32_t uStack_c = 0;
    uint8_t stack0xffea = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)uVar2;
    (void)cVar3;
    (void)cVar4;
    (void)uVar5;
    (void)uStack_14;
    (void)iStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)stack0xffea;
    (void)stack0x0000;
  TBC_LO16(uStack_14) = param_1 * 0x14;
  uStack_e = 0;
  TBC_HI16(uStack_14) = 0;
  iStack_10 = (int)(uintptr_t)uStack_14;
  uStack_14 = tbc_call((const void *)tbc_fn_c0cd3);
  param_3 = param_3 + -3;
  iVar1 = param_3 >> 0xf;
  tbc_call((const void *)tbc_fn_c0dea, 1,0);
  uVar5 = tbc_call((const void *)tbc_fn_c0daa, param_3,iVar1);
  tbc_call((const void *)tbc_fn_c73b9, uVar5);
  cVar4 = SCARRY2((int)(uintptr_t)&stack0xffea,2);
  cVar3 = (int)(uintptr_t)&uStack_14 < 0;
  uVar2 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x14);
  uStack_c = tbc_call((const void *)tbc_fn_c0e1c);
  TBC_HI16(uStack_14) = 0xffff;
  TBC_LO16(uStack_14) = 0xe0c0;
  tbc_call((const void *)tbc_fn_c0cf1);
  if (cVar4 == cVar3) {
    TBC_LO16(uStack_c) = 0xe0c0;
  }
  else {
    TBC_HI16(uStack_14) = 0;
    TBC_LO16(uStack_14) = 8000;
    tbc_call((const void *)tbc_fn_c0cf1);
    if ((bool)uVar2 || cVar4 != cVar3) {
      TBC_LO16(uStack_c) = 8000;
    }
  }
  return (uint16_t)(uintptr_t)uStack_c;
}

/** @brief tbc_fn_cc8e1 @ c000:c8e1 (phys 0xCC8E1, 0xCC8E1..0xCC974, 148 B) */
uint16_t tbc_fn_cc8e1(int param_1,uint16_t param_2,int param_3)
{
    int iVar1 = 0;
    uint8_t uVar2 = 0;
    char cVar3 = 0;
    char cVar4 = 0;
    uint32_t uVar5 = 0;
    uint32_t uStack_14 = 0;
    int iStack_10 = 0;
    uint16_t uStack_e = 0;
    uint32_t uStack_c = 0;
    uint8_t stack0xffea = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)uVar2;
    (void)cVar3;
    (void)cVar4;
    (void)uVar5;
    (void)uStack_14;
    (void)iStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)stack0xffea;
    (void)stack0x0000;
  TBC_LO16(uStack_14) = param_1 * 0x14;
  uStack_e = 0;
  TBC_HI16(uStack_14) = 0;
  iStack_10 = (int)(uintptr_t)uStack_14;
  uStack_14 = tbc_call((const void *)tbc_fn_c0cd3);
  param_3 = param_3 + -0xc0;
  iVar1 = param_3 >> 0xf;
  tbc_call((const void *)tbc_fn_c0dea, 1,0);
  uVar5 = tbc_call((const void *)tbc_fn_c0daa, param_3,iVar1);
  tbc_call((const void *)tbc_fn_c73b9, uVar5);
  cVar4 = SCARRY2((int)(uintptr_t)&stack0xffea,2);
  cVar3 = (int)(uintptr_t)&uStack_14 < 0;
  uVar2 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x14);
  uStack_c = tbc_call((const void *)tbc_fn_c0e1c);
  TBC_HI16(uStack_14) = 0xffff;
  TBC_LO16(uStack_14) = 0xe0c0;
  tbc_call((const void *)tbc_fn_c0cf1);
  if (cVar4 == cVar3) {
    TBC_LO16(uStack_c) = 0xe0c0;
  }
  else {
    TBC_HI16(uStack_14) = 0;
    TBC_LO16(uStack_14) = 8000;
    tbc_call((const void *)tbc_fn_c0cf1);
    if ((bool)uVar2 || cVar4 != cVar3) {
      TBC_LO16(uStack_c) = 8000;
    }
  }
  return (uint16_t)(uintptr_t)uStack_c;
}

/** @brief tbc_fn_cc975 @ c000:c975 (phys 0xCC975, 0xCC975..0xCC9AD, 56 B) */
void tbc_fn_cc975(uint16_t param_1,int param_2,int param_3)
{
    uint32_t uVar1 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
  uVar1 = tbc_call((const void *)tbc_fn_c0daa, param_2 - param_3,param_2 - param_3 >> 0xf);
  tbc_call((const void *)tbc_fn_c73b9, uVar1);
  return;
}

/** @brief tbc_fn_cc9ae @ c000:c9ae (phys 0xCC9AE, 0xCC9AE..0xCC9D2, 37 B) */
int tbc_fn_cc9ae(int param_1)
{
    (void)param_1;
  if (param_1 < -7999) {
    param_1 = -8000;
  }
  else if (7999 < param_1) {
    param_1 = -8000;
  }
  return param_1;
}

/** @brief tbc_fn_cc9d3 @ c000:c9d3 (phys 0xCC9D3, 0xCC9D3..0xCCC0C, 568 B) */
int tbc_fn_cc9d3(uint32_t param_1,int param_2,int *param_3)
{
    uint32_t uVar1 = 0;
    uint32_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int aiStack_a6 [68] = {0};
    uint32_t uStack_1e = 0;
    uint16_t local_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    int iStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    int iStack_e = 0;
    int iStack_c = 0;
    int iStack_a = 0;
    uint32_t _iStack_14 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)iVar5;
    (void)iVar6;
    (void)uVar7;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)aiStack_a6;
    (void)uStack_1e;
    (void)local_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)iStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)iStack_e;
    (void)iStack_c;
    (void)iStack_a;
    (void)_iStack_14;
  local_1a = 0x22;
  uStack_16 = *(uint16_t *)(uintptr_t)(0xb408);
  iVar3 = *(int *)(uintptr_t)(0xa7a8) + *(int *)(uintptr_t)(0xa7ae);
  iStack_a = -1;
  iVar6 = *(int *)(uintptr_t)(0xa7a8);
  while( true ) {
    iVar5 = (int)(uintptr_t)param_1;
    uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    if (iVar3 <= iVar6) break;
    iStack_a = iStack_a + 1;
    iVar4 = *(int *)(uintptr_t)(iStack_a * 2 + 0xc12) * 2;
    *(int *)(uintptr_t)(iVar4 + iVar5) = *(int *)(uintptr_t)(iVar4 + iVar5) + 1;
    if (*(int *)(uintptr_t)(iVar4 + iVar5) == param_2) {
      tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar6 * 2 + -0x7de0));
      _iStack_14 = CONCAT22(uVar7,iVar4);
      if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a2)) {
        uStack_18 = (*(uint16_t *)(uintptr_t)(iVar4 + 4) & 0x20) >> 5;
      }
      else {
        uStack_18 = (*(uint16_t *)(uintptr_t)(iVar4 + 4) & 0x40) >> 6;
      }
      tbc_call((const void *)tbc_fn_c9eb8, *(uint8_t *)(uintptr_t)(iVar4 + 2));
      aiStack_a6[iStack_a] = 1;
    }
    else {
      aiStack_a6[iStack_a] = 0;
    }
    iVar6 = iVar6 + 1;
  }
  iStack_c = 0;
  if (param_2 == 1) {
    iStack_a = -1;
    for (iVar6 = *(int *)(uintptr_t)(0xa7a8); ((*param_3 != 0 && (iStack_c < 99)) && (iVar6 < iVar3));
        iVar6 = iVar6 + 1) {
      iStack_a = iStack_a + 1;
      if (*(int *)(uintptr_t)(*(int *)(uintptr_t)(iStack_a * 2 + 0xc12) * 2 + iVar5) == 2) {
        *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(iStack_a * 2 + 0xc12) * 2 + iVar5) = 1;
        param_3 = (int *)CONCAT22(TBC_HI16(param_3),(int *)(uintptr_t)(param_3) + -1);
        iStack_c = iStack_c + 1;
        tbc_call((const void *)tbc_fn_cc62c, iVar6);
        if (*(int *)(uintptr_t)(0xa828) != 0) {
          iStack_e = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1);
          if (iStack_e != 0) {
LAB_c000_caf6:
            iStack_a = -1;
            for (iVar6 = *(int *)(uintptr_t)(0xa7a8); iVar6 < iVar3; iVar6 = iVar6 + 1) {
              iStack_a = iStack_a + 1;
              if (aiStack_a6[iStack_a] != 0) {
                uVar1 = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(iStack_a * 2 + 0xc12) * 4 + -0x463a);
                *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar1 + 0x2ba1) = 0x22;
              }
            }
            return iStack_e;
          }
        }
      }
    }
  }
  if (iStack_c == 0) {
    tbc_call((const void *)tbc_fn_ca6b2);
  }
  iStack_a = -1;
  iVar6 = *(int *)(uintptr_t)(0xa7a8);
  do {
    if (iVar3 <= iVar6) {
      return 0;
    }
    iStack_a = iStack_a + 1;
    if (aiStack_a6[iStack_a] != 0) {
      while (iVar5 = tbc_call((const void *)tbc_fn_c9d28, *(int *)(uintptr_t)(iStack_a * 2 + 0xc12) << 2), iVar5 != 0) {
        if (*(int *)(uintptr_t)(0xa828) != 0) {
          iStack_e = tbc_call((const void *)tbc_exec_ipc_poll_and_apply, 1);
          if (iStack_e != 0) goto LAB_c000_caf6;
        }
      }
      iVar5 = *(int *)(uintptr_t)(iStack_a * 2 + 0xc12) * 4;
      uStack_1e = *(uint32_t *)(uintptr_t)(iVar5 + -0x463a);
      uVar2 = (uint32_t)(uintptr_t)uStack_1e >> 0x10;
      uStack_10 = *(uint16_t *)(uintptr_t)(iVar6 * 2 + -0x7de0);
      tbc_call((const void *)tbc_fn_c62ac, uStack_10);
      _iStack_14 = CONCAT22((int)(uintptr_t)uVar2,iVar5);
      tbc_call((const void *)tbc_fn_cc6af, uStack_10);
    }
    iVar6 = iVar6 + 1;
  } while( true );
}

/** @brief tbc_ipc_op_2f_d10f_d10fb @ d10f:000b (phys 0xD10FB, 0xD10FB..0xD1643, 1353 B) */
uint16_t tbc_ipc_op_2f_d10f_d10fb(uint16_t param_1,uint32_t param_2)
{
    uint16_t * puVar1 = 0;
    uint8_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t * puVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint8_t bVar8 = 0;
    char extraout_AH = 0;
    int iVar9 = 0;
    int iVar10 = 0;
    int iVar11 = 0;
    int iVar12 = 0;
    uint16_t uVar13 = 0;
    uint16_t unaff_DS = 0;
    bool bVar14 = 0;
    uint8_t uVar15 = 0;
    char cVar16 = 0;
    char cVar17 = 0;
    uint32_t uVar18 = 0;
    long lVar19 = 0;
    uint32_t uVar20 = 0;
    uint8_t *auStack_4a = 0;
    uint16_t * puStack_46 = 0;
    uint8_t auStack_42 [2] = {0};
    int iStack_3c = 0;
    uint16_t uStack_2c = 0;
    uint16_t uStack_2a = 0;
    int iStack_22 = 0;
    int iStack_20 = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_1c = 0;
    int iStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t * puStack_12 = 0;
    uint32_t uStack_10 = 0;
    uint8_t stack0x0000 = 0;
    uint8_t stack0xffbc = 0;
    uint32_t unique0x10000370 = 0;
    uint32_t unique0x10000374 = 0;
    uint32_t unique0x10000394 = 0;
    uint32_t unique0x1000037c = 0;
    uint32_t unique0x10000388 = 0;
    uint32_t unique0x10000380 = 0;
    (void)param_1;
    (void)param_2;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)puVar5;
    (void)uVar6;
    (void)uVar7;
    (void)bVar8;
    (void)extraout_AH;
    (void)iVar9;
    (void)iVar10;
    (void)iVar11;
    (void)iVar12;
    (void)uVar13;
    (void)unaff_DS;
    (void)bVar14;
    (void)uVar15;
    (void)cVar16;
    (void)cVar17;
    (void)uVar18;
    (void)lVar19;
    (void)uVar20;
    (void)auStack_4a;
    (void)puStack_46;
    (void)auStack_42;
    (void)iStack_3c;
    (void)uStack_2c;
    (void)uStack_2a;
    (void)iStack_22;
    (void)iStack_20;
    (void)uStack_1e;
    (void)uStack_1c;
    (void)iStack_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)puStack_12;
    (void)uStack_10;
    (void)stack0x0000;
    (void)stack0xffbc;
    (void)unique0x10000370;
    (void)unique0x10000374;
    (void)unique0x10000394;
    (void)unique0x1000037c;
    (void)unique0x10000388;
    (void)unique0x10000380;
  puStack_46 = (uint16_t *)(uintptr_t)(0x1106);
  tbc_call((const void *)tbc_fn_d1644);
  uVar2 = *(uint8_t *)(uintptr_t)(0xa81f);
  *(uint8_t *)(uintptr_t)(0xa81f) = *(uint8_t *)(uintptr_t)(0xa821);
  uVar13 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar11 = (int)(uintptr_t)param_2;
  uVar4 = *(uint16_t *)(uintptr_t)(iVar11 + 6);
  iVar12 = *(int *)(uintptr_t)(iVar11 + 8);
  puVar5 = (uint16_t *)(uintptr_t)*(int *)(uintptr_t)(iVar11 + 4);
  iVar10 = (int)(uintptr_t)puVar5 >> 1;
  puStack_46 = (uint16_t *)(uintptr_t)(0xd10f);
  TBC_HI16(auStack_4a) = 0x1135;
  tbc_call((const void *)tbc_fn_d167b);
  uVar3 = *(uint16_t *)(uintptr_t)(0xb3fc);
  puVar1 = (uint16_t *)(uintptr_t)(0xb3fc);
  *puVar1 = *puVar1 & 0xfffe;
  bVar14 = *puVar1 == 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  uStack_16 = 0x10;
  uStack_14 = 1;
  puStack_46 = (uint16_t *)(uintptr_t)(0x1);
  TBC_HI16(auStack_4a) = 0xd10f;
  TBC_LO16(auStack_4a) = 0x116b;
  puStack_12 = puVar5;
  tbc_call((const void *)tbc_fn_c0cf1);
  if (bVar14) {
    uStack_2c = 0x8080;
LAB_d000_1172:
    puStack_46 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(auStack_4a) = uStack_2c;
    TBC_LO16(auStack_4a) = puVar5;
    uStack_10 = tbc_call((const void *)tbc_fn_d16db, 1);
    bVar14 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x46);
    TBC_HI16(auStack_4a) = 0xd10f;
    TBC_LO16(auStack_4a) = 0x118f;
    tbc_call((const void *)tbc_fn_c0e2b);
    uVar6 = uStack_2c;
    lVar19 = uStack_10;
    if (!bVar14) goto LAB_d000_15a3;
  }
  else {
    puStack_46 = (uint16_t *)(uintptr_t)(0xffff);
    TBC_HI16(auStack_4a) = 0xc0cb;
    TBC_LO16(auStack_4a) = 0x11b2;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (bVar14) {
      uStack_2c = 0xf77f;
      goto LAB_d000_1172;
    }
    puStack_46 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(auStack_4a) = 0xc0cb;
    TBC_LO16(auStack_4a) = 0x11cb;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (bVar14) {
      uStack_2c = 0x880;
      goto LAB_d000_1172;
    }
    uVar6 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + iVar10 * 2 + 4);
    TBC_HI8(uStack_2c) = (uint8_t)(uVar6 >> 8);
    cVar17 = SBORROW1(extraout_AH,extraout_AH);
    uStack_18 = (uint16_t)(uintptr_t)TBC_HI8(uStack_2c);
    puStack_46 = (uint16_t *)(uintptr_t)(0x0);
    iVar9 = iVar10 * 4;
    cVar16 = iVar9 < 0;
    uVar15 = iVar9 == 0;
    TBC_HI16(auStack_4a) = *(uint16_t *)(uintptr_t)(iVar9 + -0x4d12);
    TBC_LO16(auStack_4a) = *(uint16_t *)(uintptr_t)(iVar9 + -0x4d14);
    uVar18 = tbc_call((const void *)tbc_fn_c0e1c);
    TBC_HI16(auStack_4a) = 0xc0cb;
    TBC_LO16(auStack_4a) = 0x1223;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (!(bool)uVar15 && cVar17 == cVar16) {
      iVar9 = -(int)(uintptr_t)((uint32_t)(uintptr_t)uVar18 >> 0x10);
      uVar7 = (uint16_t)(uintptr_t)((int)(uintptr_t)uVar18 != 0);
      cVar17 = SBORROW2(iVar9,uVar7);
      iVar9 = iVar9 - uVar7;
      uVar18 = CONCAT22(iVar9,-(int)(uintptr_t)uVar18);
      cVar16 = iVar9 < 0;
    }
    puStack_46 = (uint16_t *)(uintptr_t)(0x7d0);
    TBC_HI16(auStack_4a) = 0xc0cb;
    TBC_LO16(auStack_4a) = 0x1257;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (cVar17 == cVar16) {
      TBC_LO16(auStack_4a) = 0xc0cb;
      unique0x10000370 = uVar18;
      uVar18 = tbc_call((const void *)tbc_fn_c0cd3);
      TBC_LO16(auStack_4a) = 0xc0cb;
      unique0x10000374 = uVar18;
      iStack_1a = tbc_call((const void *)tbc_fn_c739f);
      cVar16 = SCARRY2((int)(uintptr_t)&stack0xffbc,2);
      cVar17 = (int)(uintptr_t)auStack_42 < 0;
      puStack_46 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(auStack_4a) = 0xc721;
      TBC_LO16(auStack_4a) = 0x12a1;
      tbc_call((const void *)tbc_fn_c0cf1);
      bVar8 = TBC_HI8(uStack_2c);
      if (cVar16 == cVar17) {
        iStack_1a = (uVar6 & 0xff) - iStack_1a;
        if (iStack_1a < 0) {
          if (uStack_18 == 0) goto LAB_d000_1191;
          iStack_1a = iStack_1a + 0x40;
          bVar8 = TBC_HI8(uStack_2c) - 1;
        }
      }
      else {
        iStack_1a = (uVar6 & 0xff) + iStack_1a;
        if (0xff < iStack_1a) {
          if (uStack_18 == 0xff) goto LAB_d000_1191;
          iStack_1a = iStack_1a + -0x40;
          bVar8 = TBC_HI8(uStack_2c) + 1;
        }
      }
      TBC_LO8(uStack_18) = bVar8;
      uStack_2c = CONCAT11((uint8_t)uStack_18,(uint8_t)iStack_1a);
      goto LAB_d000_1172;
    }
    iStack_1a = 0x80;
    uStack_2c = CONCAT11(TBC_HI8(uStack_2c),0x80);
    uStack_1c = 0;
    uStack_1e = 0xff;
    iStack_20 = 0;
    uStack_2a = 1;
    while( true ) {
      puStack_46 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(auStack_4a) = uStack_2c;
      TBC_LO16(auStack_4a) = puVar5;
      lVar19 = tbc_call((const void *)tbc_fn_d16db, uStack_2a);
      cVar16 = SCARRY2((int)(uintptr_t)auStack_4a,4);
      cVar17 = (int)(uintptr_t)&puStack_46 < 0;
      uVar15 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x46);
      TBC_HI16(auStack_4a) = 0xd10f;
      TBC_LO16(auStack_4a) = 0x132d;
      uStack_10 = lVar19;
      tbc_call((const void *)tbc_fn_c0e2b);
      uVar6 = uStack_2c;
      if ((bool)uVar15) break;
      uStack_2a = 0;
      puStack_46 = (uint16_t *)(uintptr_t)(0x0);
      auStack_4a = (uint8_t  *)(uintptr_t)(uStack_10);
      uVar18 = tbc_call((const void *)tbc_fn_c0e1c);
      TBC_HI16(auStack_4a) = 0xc0cb;
      TBC_LO16(auStack_4a) = 0x1357;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (!(bool)uVar15 && cVar16 == cVar17) {
        uVar18 = CONCAT22(-(uint16_t)(uintptr_t)((int)(uintptr_t)uVar18 != 0) - (int)(uintptr_t)((uint32_t)(uintptr_t)uVar18 >> 0x10),-(int)(uintptr_t)uVar18);
      }
      TBC_LO16(auStack_4a) = 0xc0cb;
      unique0x10000394 = uVar18;
      uVar20 = tbc_call((const void *)tbc_fn_c0cd3);
      TBC_LO16(auStack_4a) = 0xc0cb;
      unique0x1000037c = uVar20;
      iStack_3c = tbc_call((const void *)tbc_fn_c739f);
      cVar17 = SCARRY2((int)(uintptr_t)&stack0xffbc,2);
      cVar16 = (int)(uintptr_t)auStack_42 < 0;
      bVar14 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x42);
      puStack_46 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(auStack_4a) = 0xc721;
      TBC_LO16(auStack_4a) = 0x13bf;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (bVar14) {
LAB_d000_1421:
        uStack_1c = 0;
        uStack_1e = 0xff;
        iStack_22 = 0;
        goto LAB_d000_1582;
      }
      puStack_46 = (uint16_t *)(uintptr_t)(0x3e8);
      TBC_HI16(auStack_4a) = 0xc0cb;
      TBC_LO16(auStack_4a) = 0x13d1;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (cVar17 == cVar16) goto LAB_d000_1421;
      puStack_46 = (uint16_t *)(uintptr_t)(0xff);
      TBC_HI16(auStack_4a) = 0xc0cb;
      TBC_LO16(auStack_4a) = 0x13e3;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (cVar17 != cVar16) {
        iStack_3c = 0xff;
      }
      puStack_46 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(auStack_4a) = 0xc0cb;
      TBC_LO16(auStack_4a) = 0x13fe;
      tbc_call((const void *)tbc_fn_c0cf1);
      lVar19 = uStack_10;
      if (cVar17 == cVar16) {
        uStack_1e = uStack_18;
        uVar7 = uStack_18 - iStack_3c;
        if ((int)(uintptr_t)(uStack_18 - iStack_3c) < (int)(uintptr_t)uStack_1c) {
          if (uStack_1c == uStack_18) goto LAB_d000_119b;
          uStack_18 = uStack_1c;
          uVar7 = uStack_18;
        }
      }
      else {
        uStack_1c = uStack_18;
        uVar7 = uStack_18 + iStack_3c;
        if ((int)(uintptr_t)uStack_1e < (int)(uintptr_t)(uStack_18 + iStack_3c)) {
          if (uStack_18 == uStack_1e) goto LAB_d000_119b;
          uStack_18 = uStack_1e;
          uVar7 = uStack_18;
        }
      }
      uStack_18 = uVar7;
      iStack_20 = iStack_20 + 1;
      if (9 < iStack_20) break;
      uStack_2c = CONCAT11((uint8_t)uStack_18,(uint8_t)uStack_2c);
    }
  }
LAB_d000_1191:
  uStack_2c = uVar6;
  lVar19 = 0;
LAB_d000_119b:
  uStack_14 = 0;
LAB_d000_15a3:
  TBC_HI16(uStack_10) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)lVar19 >> 0x10);
  TBC_LO16(uStack_10) = (uint16_t)(uintptr_t)lVar19;
  iVar12 = iVar10 * 4;
  bVar14 = iVar12 == 0;
  *(uint16_t *)(uintptr_t)(iVar12 + -0x4d14) = (uint16_t)(uintptr_t)uStack_10;
  *(uint16_t *)(uintptr_t)(iVar12 + -0x4d12) = TBC_HI16(uStack_10);
  puStack_46 = (uint16_t *)(uintptr_t)(0x0);
  TBC_HI16(auStack_4a) = 0xc0cb;
  TBC_LO16(auStack_4a) = 0x15c5;
  uStack_10 = lVar19;
  tbc_call((const void *)tbc_fn_c0e2b);
  if (!bVar14) {
    uStack_10 = uStack_10 + 3000000;
  }
  puStack_46 = &uStack_16;
  TBC_HI16(auStack_4a) = *(uint16_t *)(uintptr_t)(iVar11 + 2);
  TBC_LO16(auStack_4a) = 0xc0cb;
  tbc_call((const void *)tbc_exec_ipc_send_msg);
  puStack_46 = (uint16_t *)(uintptr_t)(0xcb70);
  TBC_HI16(auStack_4a) = 0x15ec;
  tbc_call((const void *)tbc_fn_d16bd);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + iVar10 * 2 + 4) = uStack_2c;
  TBC_HI16(auStack_4a) = 0xd10f;
  TBC_LO16(auStack_4a) = 0x1608;
  puStack_46 = puVar5;
  tbc_call((const void *)tbc_fn_c54fa);
  *(uint8_t *)(uintptr_t)(0xa81f) = uVar2;
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar3;
  *(uint16_t *)(uintptr_t)(iVar10 * 4 + 0x73e) = 0;
  *(uint16_t *)(uintptr_t)(iVar10 * 4 + 0x740) = 0;
  *(uint8_t *)(uintptr_t)(iVar10 + 0x84e) = 0;
  return 9;
LAB_d000_1582:
  puStack_46 = (uint16_t *)(uintptr_t)(0x3e8);
  TBC_HI16(auStack_4a) = 0xc0cb;
  TBC_LO16(auStack_4a) = 0x1592;
  tbc_call((const void *)tbc_fn_c0cf1);
  lVar19 = CONCAT22(iVar12 + -0x2e + (uint16_t)(uintptr_t)(0xc6bf < uVar4),uVar4 + 0x3940);
  if (cVar17 != cVar16) {
    TBC_LO16(auStack_4a) = 0xc0cb;
    unique0x10000388 = uVar18;
    uVar18 = tbc_call((const void *)tbc_fn_c0cd3);
    TBC_LO16(auStack_4a) = 0xc0cb;
    unique0x10000380 = uVar18;
    iStack_3c = tbc_call((const void *)tbc_fn_c739f);
    cVar16 = SCARRY2((int)(uintptr_t)&stack0xffbc,2);
    cVar17 = (int)(uintptr_t)auStack_42 < 0;
    puStack_46 = (uint16_t *)(uintptr_t)(0xff);
    TBC_HI16(auStack_4a) = 0xc721;
    TBC_LO16(auStack_4a) = 0x14ae;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (cVar16 != cVar17) {
      iStack_3c = 0xff;
    }
    puStack_46 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(auStack_4a) = 0xc0cb;
    TBC_LO16(auStack_4a) = 0x14c9;
    tbc_call((const void *)tbc_fn_c0cf1);
    uVar6 = uStack_2c;
    if (cVar16 == cVar17) {
      uStack_1e = iStack_1a;
      iVar9 = iStack_1a - iStack_3c;
      if (iStack_1a - iStack_3c < (int)(uintptr_t)uStack_1c) {
        if (uStack_1c == iStack_1a) goto LAB_d000_1191;
        iStack_1a = uStack_1c;
        iVar9 = iStack_1a;
      }
    }
    else {
      uStack_1c = iStack_1a;
      iVar9 = iStack_1a + iStack_3c;
      if ((int)(uintptr_t)uStack_1e < iStack_1a + iStack_3c) {
        if (iStack_1a == uStack_1e) goto LAB_d000_1191;
        iStack_1a = uStack_1e;
        iVar9 = iStack_1a;
      }
    }
    iStack_1a = iVar9;
    iStack_22 = iStack_22 + 1;
    if (9 < iStack_22) goto LAB_d000_1191;
    uStack_2c = CONCAT11(TBC_HI8(uStack_2c),(uint8_t)iStack_1a);
    puStack_46 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(auStack_4a) = uStack_2c;
    TBC_LO16(auStack_4a) = puVar5;
    lVar19 = tbc_call((const void *)tbc_fn_d16db, 0);
    cVar17 = SCARRY2((int)(uintptr_t)auStack_4a,4);
    cVar16 = (int)(uintptr_t)&puStack_46 < 0;
    uVar15 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x46);
    TBC_HI16(auStack_4a) = 0xd10f;
    TBC_LO16(auStack_4a) = 0x1539;
    uStack_10 = lVar19;
    tbc_call((const void *)tbc_fn_c0e2b);
    uVar6 = uStack_2c;
    if ((bool)uVar15) goto LAB_d000_1191;
    puStack_46 = (uint16_t *)(uintptr_t)(0x0);
    auStack_4a = (uint8_t  *)(uintptr_t)(uStack_10);
    uVar18 = tbc_call((const void *)tbc_fn_c0e1c);
    TBC_HI16(auStack_4a) = 0xc0cb;
    TBC_LO16(auStack_4a) = 0x155e;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (!(bool)uVar15 && cVar17 == cVar16) {
      iVar9 = -(int)(uintptr_t)((uint32_t)(uintptr_t)uVar18 >> 0x10);
      uVar6 = (uint16_t)(uintptr_t)((int)(uintptr_t)uVar18 != 0);
      cVar17 = SBORROW2(iVar9,uVar6);
      iVar9 = iVar9 - uVar6;
      uVar18 = CONCAT22(iVar9,-(int)(uintptr_t)uVar18);
      cVar16 = iVar9 < 0;
    }
    goto LAB_d000_1582;
  }
  goto LAB_d000_15a3;
}

/** @brief tbc_fn_d1644 @ d000:1644 (phys 0xD1644, 0xD1644..0xD167A, 55 B) */
void tbc_fn_d1644(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
  uVar1 = *(uint16_t *)(uintptr_t)(0x5d4);
  *(uint16_t *)(uintptr_t)(0x5d4) = 0;
  iVar2 = *(int *)(uintptr_t)(0xa822);
  tbc_call((const void *)tbc_fn_ca6e9);
  if (*(int *)(uintptr_t)(0xa822) != 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler, 0xca06);
  }
  if (iVar2 == 0) {
    tbc_call((const void *)tbc_fn_ca6b2);
  }
  *(uint16_t *)(uintptr_t)(0x5d4) = uVar1;
  return;
}

/** @brief tbc_fn_d167b @ d000:167b (phys 0xD167B, 0xD167B..0xD16BC, 66 B) */
uint16_t tbc_fn_d167b(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_DS;
  if ((*(int *)(uintptr_t)(0xb476) == 2) && ((int)(uintptr_t)(uint16_t)*(uint8_t *)(uintptr_t)(0xb47d) >> 1 == param_1 >> 1)) {
    tbc_call((const void *)tbc_fn_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
    tbc_call((const void *)tbc_fn_c9e33, *(uint8_t *)(uintptr_t)(0xb47d));
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/** @brief tbc_fn_d16bd @ d000:16bd (phys 0xD16BD, 0xD16BD..0xD16DA, 30 B) */
void tbc_fn_d16bd(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if (param_1 != 0) {
    tbc_call((const void *)tbc_fn_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
  }
  return;
}

/** @brief tbc_fn_d16db @ d000:16db (phys 0xD16DB, 0xD16DB..0xD1775, 155 B) */
uint16_t tbc_fn_d16db(int param_1,uint16_t param_2)
{
    int iVar1 = 0;
    uint16_t unaff_SS = 0;
    bool bVar2 = 0;
    uint32_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t auStack_10 [7] = {0};
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)unaff_SS;
    (void)bVar2;
    (void)uVar3;
    (void)uVar4;
    (void)uVar5;
    (void)auStack_10;
    (void)stack0x0000;
  if (param_1 != 0) {
    uVar5 = 0;
    uVar4 = 0;
    tbc_call((const void *)tbc_fn_c5581, param_2);
    bVar2 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x22);
    tbc_call((const void *)tbc_fn_c0e2b, uVar4,uVar5);
    if (bVar2) {
      return 0;
    }
  }
  iVar1 = 0;
  while( true ) {
    if (1 < iVar1) {
      uVar4 = tbc_call((const void *)tbc_fn_c0f10, 1,0);
      return uVar4;
    }
    uVar5 = 0;
    uVar4 = 0;
    uVar3 = tbc_call((const void *)tbc_fn_c5581, param_2);
    bVar2 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x22);
    tbc_call((const void *)tbc_fn_c0e2b, uVar4,uVar5);
    if (bVar2) break;
    auStack_10[iVar1 * 2] = (int)(uintptr_t)uVar3;
    auStack_10[iVar1 * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
    iVar1 = iVar1 + 1;
  }
  return 0;
}

/** @brief tbc_fn_d1777 @ d000:1777 (phys 0xD1777, 0xD1777..0xD19F5, 639 B) */
void tbc_fn_d1777(void)
{
    int iVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    long lVar5 = 0;
    uint32_t uVar6 = 0;
    uint16_t uVar7 = 0;
    int iStack_c = 0;
    int iStack_a = 0;
    (void)iVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)lVar5;
    (void)uVar6;
    (void)uVar7;
    (void)iStack_c;
    (void)iStack_a;
  if (((*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd0) != 0x3f3) ||
      (*(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a) != -0x2153)) ||
     (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 2) != ~*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a))) {
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a) = 0xdead;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 2) = ~*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd0) = 0x3f3;
    for (iVar2 = 0; iVar2 < 0x44; iVar2 = iVar2 + 1) {
      *(uint8_t *)(uintptr_t)(iVar2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 0;
    }
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x136) = 0xfff3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 2) = 0x686;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x136) + 4) = 0x45;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd2) = 0x88;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd4) = 0x800;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd6) = 0x78;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd8) = *(int *)(uintptr_t)(0xc038) + 0x1a4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xda) = 1;
    if (*(int *)(uintptr_t)(0x5d64) == 0) {
      uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(iVar2 + 0xdc) = 0x8d80;
      *(uint16_t *)(uintptr_t)(iVar2 + 0xde) = 0x5b;
      lVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0xb73c),*(uint16_t *)(uintptr_t)(0xb73e));
      uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(iVar2 + 0xe4) = (int)(uintptr_t)(lVar5 + -0xdea80);
      *(uint16_t *)(uintptr_t)(iVar2 + 0xe6) = (int)(uintptr_t)((uint32_t)(uintptr_t)(lVar5 + -0xdea80) >> 0x10);
    }
    else {
      uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(iVar2 + 0xdc) = 0x4b40;
      *(uint16_t *)(uintptr_t)(iVar2 + 0xde) = 0x4c;
      lVar5 = tbc_call((const void *)tbc_fn_c0e1c, *(uint16_t *)(uintptr_t)(0xb73c),*(uint16_t *)(uintptr_t)(0xb73e));
      uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(iVar2 + 0xe4) = (int)(uintptr_t)(lVar5 + -0xdea80);
      *(uint16_t *)(uintptr_t)(iVar2 + 0xe6) = (int)(uintptr_t)((uint32_t)(uintptr_t)(lVar5 + -0xdea80) >> 0x10);
    }
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xe0) = 0x27c0;
    *(uint16_t *)(uintptr_t)(iVar2 + 0xe2) = 9;
    uVar7 = 0;
    uVar4 = 1;
    tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0x12e),*(uint16_t *)(uintptr_t)(0x130));
    uVar6 = tbc_call((const void *)tbc_fn_c0e03, uVar4,uVar7);
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x13a);
    *(int *)(uintptr_t)(iVar2 + 0xe8) = -(int)(uintptr_t)uVar6;
    *(int *)(uintptr_t)(iVar2 + 0xea) = -(uint16_t)(uintptr_t)((int)(uintptr_t)uVar6 != 0) - (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xec) = 0xdead;
  }
  iStack_a = 0;
  for (iVar2 = 0; iVar2 < 0x22; iVar2 = iVar2 + 1) {
    if (*(char *)(uintptr_t)(iVar2 + -0x4492) == -1) {
      *(uint8_t *)(uintptr_t)(iStack_a + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 0;
      *(uint8_t *)(uintptr_t)(iStack_a + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8d) = 0;
    }
    else {
      for (iStack_c = 0; iStack_c < 2; iStack_c = iStack_c + 1) {
        iVar3 = iStack_a + iStack_c;
        uVar6 = *(uint32_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(iVar2 + -0x4492) * 4 + -0x4708);
        if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar6 + iStack_c * 0x94 + 0x2a66) & 0x100) == 0) {
          *(uint8_t *)(uintptr_t)(iVar3 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 0;
        }
        else {
          iVar1 = *(int *)(uintptr_t)(0x58e);
          *(int *)(uintptr_t)(0x58e) = *(int *)(uintptr_t)(0x58e) + 1;
          *(uint8_t *)(uintptr_t)(iVar1 + 0x590) = (char)iVar3;
          if (*(char *)(uintptr_t)(iVar3 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) == '\0') {
            *(uint8_t *)(uintptr_t)(iVar3 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 1;
            *(uint16_t *)(uintptr_t)(iVar3 * 2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 4) = 0x8080;
          }
          tbc_call((const void *)tbc_fn_c54fa, iVar3 * 2);
        }
      }
    }
    iStack_a = iStack_a + 2;
  }
  return;
}

/** @brief tbc_ipc_op_30_d19f_d19f7 @ d19f:0007 (phys 0xD19F7, 0xD19F7..0xD1E94, 1181 B) */
uint16_t tbc_ipc_op_30_d19f_d19f7(uint16_t param_1,uint32_t param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    long lVar5 = 0;
    int iVar6 = 0;
    int iVar7 = 0;
    int iVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t unaff_DS = 0;
    bool bVar11 = 0;
    uint8_t uVar12 = 0;
    char cVar13 = 0;
    char cVar14 = 0;
    uint32_t uVar15 = 0;
    int iStack_5a = 0;
    uint32_t uStack_58 = 0;
    uint8_t auStack_52 [2] = {0};
    uint8_t auStack_48 [6] = {0};
    uint32_t uStack_42 = 0;
    uint32_t uStack_3e = 0;
    uint32_t uStack_3a = 0;
    uint32_t uStack_36 = 0;
    int iStack_32 = 0;
    uint16_t uStack_30 = 0;
    uint16_t uStack_2e = 0;
    uint16_t uStack_2c = 0;
    uint16_t uStack_2a = 0;
    uint16_t uStack_28 = 0;
    uint16_t uStack_26 = 0;
    uint16_t uStack_24 = 0;
    int iStack_22 = 0;
    int iStack_20 = 0;
    int iStack_1e = 0;
    int iStack_1c = 0;
    int iStack_1a = 0;
    int iStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    int iStack_12 = 0;
    uint32_t uStack_10 = 0;
    uint32_t uStack_c = 0;
    uint8_t stack0x0000 = 0;
    uint8_t stack0xffac = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)iVar4;
    (void)lVar5;
    (void)iVar6;
    (void)iVar7;
    (void)iVar8;
    (void)uVar9;
    (void)uVar10;
    (void)unaff_DS;
    (void)bVar11;
    (void)uVar12;
    (void)cVar13;
    (void)cVar14;
    (void)uVar15;
    (void)iStack_5a;
    (void)uStack_58;
    (void)auStack_52;
    (void)auStack_48;
    (void)uStack_42;
    (void)uStack_3e;
    (void)uStack_3a;
    (void)uStack_36;
    (void)iStack_32;
    (void)uStack_30;
    (void)uStack_2e;
    (void)uStack_2c;
    (void)uStack_2a;
    (void)uStack_28;
    (void)uStack_26;
    (void)uStack_24;
    (void)iStack_22;
    (void)iStack_20;
    (void)iStack_1e;
    (void)iStack_1c;
    (void)iStack_1a;
    (void)iStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)iStack_12;
    (void)uStack_10;
    (void)uStack_c;
    (void)stack0x0000;
    (void)stack0xffac;
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x1a02);
  tbc_call((const void *)tbc_fn_d1644);
  uStack_2c = (uint16_t)*(uint8_t *)(uintptr_t)(0xa81f);
  *(uint8_t *)(uintptr_t)(0xa81f) = *(uint8_t *)(uintptr_t)(0xa821);
  uVar1 = *(uint16_t *)(uintptr_t)(0xf4);
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iVar7 = (int)(uintptr_t)param_2;
  iVar4 = *(int *)(uintptr_t)(iVar7 + 4);
  uStack_28 = *(uint16_t *)(uintptr_t)(iVar7 + 6);
  iVar6 = iVar4 >> 1;
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(auStack_48);
  iStack_5a = 1;
  TBC_LO16(uStack_58) = iVar4;
  tbc_call((const void *)tbc_fn_cfea0);
  uVar2 = *(uint16_t *)(uintptr_t)(0xb3fc);
  uVar3 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x1a68);
  tbc_call((const void *)tbc_fn_cd57f);
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0xcd00);
  TBC_LO16(uStack_58) = 0x1a6e;
  uStack_26 = tbc_call((const void *)tbc_fn_d167b);
  uStack_2a = *(uint16_t *)(uintptr_t)(0xde);
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0xd10f);
  uVar10 = 0xd19f;
  TBC_LO16(uStack_58) = 0x1a7d;
  tbc_call((const void *)tbc_fn_d2292);
  uStack_16 = 0x10;
  uStack_14 = 1;
  iStack_12 = iVar4;
  if (*(int *)(uintptr_t)(iVar7 + 8) == 0) {
    iStack_32 = *(int *)(uintptr_t)(iVar7 + 10);
    uStack_30 = *(uint16_t *)(uintptr_t)(iVar7 + 0xc);
    iStack_1a = 0x80;
    uStack_2e = -0x7f80;
    iStack_18 = 0x80;
    iStack_1c = 0;
    iStack_1e = 0xff;
    iStack_20 = 0;
    while( true ) {
      TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(uStack_58) = uStack_28;
      iStack_5a = uStack_2e;
      uVar15 = tbc_call((const void *)tbc_fn_d1f9c, uVar10,iVar4);
      cVar14 = SCARRY2((int)(uintptr_t)&iStack_5a,4);
      cVar13 = (int)(uintptr_t)&uStack_58 + 2 < 0;
      uVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x56);
      TBC_LO16(uStack_58) = 0xd19f;
      iStack_5a = 0x1b1f;
      uStack_42 = uVar15;
      tbc_call((const void *)tbc_fn_c0cf1);
      uStack_c = CONCAT22(TBC_HI16(uStack_c),(uint16_t)(uintptr_t)uStack_c);
      if ((bool)uVar12) break;
      TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(uStack_58) = uStack_30;
      iStack_5a = iStack_32;
      uVar15 = tbc_call((const void *)tbc_fn_c0e1c);
      TBC_LO16(uStack_58) = 0xc0cb;
      iStack_5a = 0x1b46;
      uStack_36 = uVar15;
      tbc_call((const void *)tbc_fn_c0cf1);
      uStack_3a = uStack_36;
      if (!(bool)uVar12 && cVar14 == cVar13) {
        uStack_3a = CONCAT22(-(uint16_t)(uintptr_t)((int)(uintptr_t)uStack_36 != 0) - TBC_HI16(uStack_36),-(int)(uintptr_t)uStack_36);
      }
      uStack_24 = *(uint16_t *)(uintptr_t)((iStack_18 >> 6) * 2 + 0xb4);
      iStack_5a = -0x3f35;
      uStack_58 = uStack_3a;
      uVar15 = tbc_call((const void *)tbc_fn_c0cd3);
      iStack_5a = -0x3f35;
      uStack_58 = uVar15;
      uVar15 = tbc_call((const void *)tbc_fn_c739f);
      cVar13 = SCARRY2((int)(uintptr_t)&stack0xffac,2);
      cVar14 = (int)(uintptr_t)auStack_52 < 0;
      bVar11 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x52);
      TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(uStack_58) = 0xc721;
      iStack_5a = 0x1bae;
      uStack_3e = uVar15;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (bVar11) {
LAB_d000_1c0f:
        iStack_1c = 0;
        iStack_1e = 0xff;
        iStack_22 = 0;
        goto LAB_d000_1d82;
      }
      TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x3e8);
      TBC_LO16(uStack_58) = 0xc0cb;
      iStack_5a = 0x1bc0;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (cVar13 == cVar14) goto LAB_d000_1c0f;
      TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0xff);
      TBC_LO16(uStack_58) = 0xc0cb;
      iStack_5a = 0x1bd2;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (cVar13 != cVar14) {
        uStack_3e = 0xff;
      }
      TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(uStack_58) = 0xc0cb;
      uVar10 = 0xc0cb;
      iStack_5a = 0x1bed;
      tbc_call((const void *)tbc_fn_c0cf1);
      if (cVar13 == cVar14) {
        iStack_1e = iStack_18;
        iVar8 = iStack_18 - (int)(uintptr_t)uStack_3e;
        if (iVar8 < iStack_1c) {
          if (iStack_1c == iStack_18) {
            uStack_14 = 0;
            iStack_18 = iVar8;
            goto LAB_d000_1d97;
          }
          iStack_18 = iStack_1c;
          iVar8 = iStack_18;
        }
      }
      else {
        iStack_1c = iStack_18;
        iVar8 = iStack_18 + (int)(uintptr_t)uStack_3e;
        if (iStack_1e < iVar8) {
          if (iStack_18 == iStack_1e) {
            uStack_14 = 0;
            iStack_18 = iVar8;
            goto LAB_d000_1d97;
          }
          iStack_18 = iStack_1e;
          iVar8 = iStack_18;
        }
      }
      iStack_18 = iVar8;
      iStack_20 = iStack_20 + 1;
      if (9 < iStack_20) break;
      uStack_2e = CONCAT11((uint8_t)iStack_18,(uint8_t)uStack_2e);
    }
  }
  else {
    uStack_2e = -0x7f80;
    TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(uStack_58) = uStack_28;
    iStack_5a = -0x7f80;
    uStack_c = tbc_call((const void *)tbc_fn_d1f9c, 0xd19f,iVar4);
    bVar11 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x56);
    TBC_LO16(uStack_58) = 0xd19f;
    iStack_5a = 0x1ab7;
    tbc_call((const void *)tbc_fn_c0e2b);
    if (!bVar11) goto LAB_d000_1d97;
  }
LAB_d000_1ab9:
  uStack_14 = 0;
  lVar5 = 0;
  goto LAB_d000_1dcc;
LAB_d000_1d82:
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x3e8);
  TBC_LO16(uStack_58) = 0xc0cb;
  iStack_5a = 0x1d92;
  tbc_call((const void *)tbc_fn_c0cf1);
  if (cVar13 != cVar14) {
    uStack_24 = *(uint16_t *)(uintptr_t)((iStack_1a >> 6) * 2 + 0xbc);
    iStack_5a = -0x3f35;
    uStack_58 = uStack_3a;
    uVar15 = tbc_call((const void *)tbc_fn_c0cd3);
    iStack_5a = -0x3f35;
    uStack_58 = uVar15;
    uVar15 = tbc_call((const void *)tbc_fn_c739f);
    cVar14 = SCARRY2((int)(uintptr_t)&stack0xffac,2);
    cVar13 = (int)(uintptr_t)auStack_52 < 0;
    TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0xff);
    TBC_LO16(uStack_58) = 0xc721;
    iStack_5a = 0x1cad;
    uStack_3e = uVar15;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (cVar14 != cVar13) {
      uStack_3e = 0xff;
    }
    TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(uStack_58) = 0xc0cb;
    iStack_5a = 0x1cc8;
    tbc_call((const void *)tbc_fn_c0cf1);
    if (cVar14 == cVar13) {
      iStack_1e = iStack_1a;
      iVar8 = iStack_1a - (int)(uintptr_t)uStack_3e;
      if (iVar8 < iStack_1c) {
        bVar11 = iStack_1c == iStack_1a;
        iStack_1a = iVar8;
        uStack_c = CONCAT22(TBC_HI16(uStack_c),(uint16_t)(uintptr_t)uStack_c);
        if (bVar11) goto LAB_d000_1ab9;
        iStack_1a = iStack_1c;
        iVar8 = iStack_1a;
      }
    }
    else {
      iStack_1c = iStack_1a;
      iVar8 = iStack_1a + (int)(uintptr_t)uStack_3e;
      if (iStack_1e < iVar8) {
        bVar11 = iStack_1a == iStack_1e;
        iStack_1a = iVar8;
        uStack_c = CONCAT22(TBC_HI16(uStack_c),(uint16_t)(uintptr_t)uStack_c);
        if (bVar11) goto LAB_d000_1ab9;
        iStack_1a = iStack_1e;
        iVar8 = iStack_1a;
      }
    }
    iStack_1a = iVar8;
    iStack_22 = iStack_22 + 1;
    uStack_c = CONCAT22(TBC_HI16(uStack_c),(uint16_t)(uintptr_t)uStack_c);
    if (9 < iStack_22) goto LAB_d000_1ab9;
    uStack_2e = CONCAT11(TBC_HI8(uStack_2e),(uint8_t)iStack_1a);
    TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(uStack_58) = uStack_28;
    iStack_5a = uStack_2e;
    uVar15 = tbc_call((const void *)tbc_fn_d1f9c, 0xc0cb,iVar4);
    cVar13 = SCARRY2((int)(uintptr_t)&iStack_5a,4);
    cVar14 = (int)(uintptr_t)&uStack_58 + 2 < 0;
    uVar12 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x56);
    TBC_LO16(uStack_58) = 0xd19f;
    iStack_5a = 0x1d39;
    uStack_42 = uVar15;
    tbc_call((const void *)tbc_fn_c0cf1);
    if ((bool)uVar12) goto LAB_d000_1ab9;
    TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(uStack_58) = uStack_30;
    iStack_5a = iStack_32;
    uVar15 = tbc_call((const void *)tbc_fn_c0e1c);
    TBC_LO16(uStack_58) = 0xc0cb;
    iStack_5a = 0x1d5e;
    uStack_36 = uVar15;
    tbc_call((const void *)tbc_fn_c0cf1);
    uStack_3a = uStack_36;
    if (!(bool)uVar12 && cVar13 == cVar14) {
      cVar13 = SBORROW2(-TBC_HI16(uStack_36),(uint16_t)(uintptr_t)((int)(uintptr_t)uStack_36 != 0));
      iVar8 = -TBC_HI16(uStack_36) - (uint16_t)(uintptr_t)((int)(uintptr_t)uStack_36 != 0);
      cVar14 = iVar8 < 0;
      uStack_3a = CONCAT22(iVar8,-(int)(uintptr_t)uStack_36);
    }
    goto LAB_d000_1d82;
  }
LAB_d000_1d97:
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) & 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
  TBC_LO16(uStack_58) = uStack_2e;
  iStack_5a = iVar4;
  uStack_10 = tbc_call((const void *)tbc_fn_d16db, 1);
  bVar11 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x56);
  TBC_LO16(uStack_58) = 0xd10f;
  iStack_5a = 0x1dc5;
  tbc_call((const void *)tbc_fn_c0e2b);
  lVar5 = uStack_10;
  if (bVar11) {
    uStack_14 = 0;
  }
LAB_d000_1dcc:
  TBC_HI16(uStack_10) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)lVar5 >> 0x10);
  TBC_LO16(uStack_10) = (uint16_t)(uintptr_t)lVar5;
  iVar8 = iVar6 * 4;
  bVar11 = iVar8 == 0;
  *(uint16_t *)(uintptr_t)(iVar8 + -0x4d14) = (uint16_t)(uintptr_t)uStack_10;
  *(uint16_t *)(uintptr_t)(iVar8 + -0x4d12) = TBC_HI16(uStack_10);
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x0);
  TBC_LO16(uStack_58) = 0xc0cb;
  iStack_5a = 0x1dee;
  uStack_10 = lVar5;
  tbc_call((const void *)tbc_fn_c0e2b);
  if (!bVar11) {
    uStack_10 = uStack_10 + 3000000;
  }
  TBC_HI16(uStack_58) = &uStack_16;
  TBC_LO16(uStack_58) = *(uint16_t *)(uintptr_t)(iVar7 + 2);
  iStack_5a = -0x3f35;
  tbc_call((const void *)tbc_exec_ipc_send_msg);
  *(uint16_t *)(uintptr_t)(0xde) = uStack_2a;
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0xcb70);
  TBC_LO16(uStack_58) = 0x1e1c;
  tbc_call((const void *)tbc_fn_d16bd);
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(auStack_48);
  iStack_5a = 1;
  TBC_LO16(uStack_58) = iVar4;
  tbc_call((const void *)tbc_fn_cff65);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + iVar6 * 2 + 4) = uStack_2e;
  TBC_LO16(uStack_58) = 0xcee1;
  iStack_5a = 0x1e48;
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(iVar4);
  tbc_call((const void *)tbc_fn_c54fa);
  *(uint16_t *)(uintptr_t)(0xf4) = uVar1;
  *(uint8_t *)(uintptr_t)(0xa81f) = (uint8_t)uStack_2c;
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar2;
  *(uint16_t *)(uintptr_t)(0xf8) = uVar3;
  TBC_HI16(uStack_58) = (uint16_t *)(uintptr_t)(0x1e74);
  tbc_call((const void *)tbc_fn_cd57f);
  *(uint16_t *)(uintptr_t)(iVar6 * 4 + 0x73e) = 0;
  *(uint16_t *)(uintptr_t)(iVar6 * 4 + 0x740) = 0;
  *(uint8_t *)(uintptr_t)(iVar6 + 0x84e) = 0;
  return 9;
}

/** @brief tbc_ipc_op_68_d19f_d1e95 @ d19f:04a5 (phys 0xD1E95, 0xD1E95..0xD1F9B, 263 B) */
uint16_t tbc_ipc_op_68_d19f_d1e95(uint16_t param_1,uint32_t param_2)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_d1644);
  tbc_call((const void *)tbc_fn_cfea0, 1);
  uVar1 = *(uint16_t *)(uintptr_t)(0xf4);
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  uVar2 = *(uint16_t *)(uintptr_t)(0xb3fc);
  uVar3 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)tbc_fn_cd57f);
  tbc_call((const void *)tbc_fn_d167b);
  uVar4 = *(uint16_t *)(uintptr_t)(0xde);
  tbc_call((const void *)tbc_fn_d2292);
  tbc_call((const void *)tbc_fn_d1f9c, 0xd19f);
  tbc_call((const void *)tbc_fn_c0e2b);
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)((int)(uintptr_t)param_2 + 2));
  *(uint16_t *)(uintptr_t)(0xde) = uVar4;
  tbc_call((const void *)tbc_fn_d16bd);
  tbc_call((const void *)tbc_fn_cff65, 1);
  *(uint16_t *)(uintptr_t)(0xf4) = uVar1;
  *(uint16_t *)(uintptr_t)(0xb3fc) = uVar2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = uVar2;
  *(uint16_t *)(uintptr_t)(0xf8) = uVar3;
  tbc_call((const void *)tbc_fn_cd57f);
  return 9;
}

/** @brief tbc_fn_d1f9c @ d19f:05ac (phys 0xD1F9C, 0xD1F9C..0xD2291, 758 B) */
uint16_t tbc_fn_d1f9c(uint16_t param_1,uint16_t param_2,uint16_t param_3)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    bool bVar5 = 0;
    uint8_t uVar6 = 0;
    uint32_t uVar7 = 0;
    long lVar8 = 0;
    uint32_t uVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t uStack_40 = 0;
    int iStack_3c = 0;
    uint16_t auStack_3a [8] = {0};
    uint16_t uStack_2a = 0;
    int iStack_28 = 0;
    int iStack_26 = 0;
    int iStack_24 = 0;
    int iStack_22 = 0;
    uint16_t uStack_20 = 0;
    uint32_t uStack_1e = 0;
    uint32_t uStack_1a = 0;
    long lStack_16 = 0;
    uint32_t uStack_12 = 0;
    uint16_t uStack_e = 0;
    uint8_t stack0x0000 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar4;
    (void)bVar5;
    (void)uVar6;
    (void)uVar7;
    (void)lVar8;
    (void)uVar9;
    (void)uVar10;
    (void)uStack_40;
    (void)iStack_3c;
    (void)auStack_3a;
    (void)uStack_2a;
    (void)iStack_28;
    (void)iStack_26;
    (void)iStack_24;
    (void)iStack_22;
    (void)uStack_20;
    (void)uStack_1e;
    (void)uStack_1a;
    (void)lStack_16;
    (void)uStack_12;
    (void)uStack_e;
    (void)stack0x0000;
  uStack_40 = param_3;
  tbc_call((const void *)tbc_fn_c54fa, param_2);
  uVar4 = (uint8_t *)(uintptr_t)(0xfffd) < (uint8_t *)&uStack_40;
  uVar6 = &stack0x0000 == (uint8_t *)(uintptr_t)(0x3e);
  uStack_2a = 1;
  uStack_40 = *(uint16_t *)(uintptr_t)(0xc1a2);
  uStack_12 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0));
  uStack_e = 0;
  lVar8 = 20000000;
  while( true ) {
    uStack_40 = 0;
    uVar10 = 8;
    lStack_16 = lVar8;
    tbc_call((const void *)tbc_fn_c0e1c, uStack_12);
    uVar7 = tbc_call((const void *)tbc_fn_c0f10, uVar10);
    uStack_40 = 0;
    uStack_1a = uVar7;
    tbc_call((const void *)tbc_fn_c0e2b, 500);
    uVar7 = uStack_12;
    lVar8 = uStack_1e;
    if (!(bool)uVar4 && !(bool)uVar6) {
      uStack_40 = 0;
      uVar10 = 1;
      tbc_call((const void *)tbc_fn_c0cd3, lStack_16);
      lVar8 = tbc_call((const void *)tbc_fn_c0f10, uVar10);
      iVar1 = (int)(uintptr_t)((uint32_t)(uintptr_t)lVar8 >> 0x10);
      lStack_16 = lVar8 + 64000;
      uVar3 = (uint16_t)(uintptr_t)(63999 < (uint16_t)(uintptr_t)lVar8);
      uVar2 = iVar1 - 1;
      uVar4 = iVar1 != 0 || CARRY2(uVar2,uVar3);
      uVar7 = CONCAT22(uVar2 + uVar3,(uint16_t)(uintptr_t)lVar8 + 0x600);
      uStack_1a = 500;
    }
    TBC_HI16(uStack_12) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    TBC_LO16(uStack_12) = (uint16_t)(uintptr_t)uVar7;
    uStack_40 = TBC_HI16(uStack_12);
    uVar10 = (uint16_t)(uintptr_t)uStack_12;
    uStack_12 = uVar7;
    uStack_1e = lVar8;
    tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
    tbc_call((const void *)tbc_fn_c0e2b, uVar10);
    uVar7 = uStack_1a;
    uVar9 = uStack_12;
    if ((bool)uVar4) {
      uStack_40 = TBC_HI16(uStack_12);
      uVar10 = (uint16_t)(uintptr_t)uStack_12;
      tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
      lVar8 = tbc_call((const void *)tbc_fn_c0e1c, uVar10);
      lStack_16 = lVar8 + lStack_16;
      uStack_40 = *(uint16_t *)(uintptr_t)(0xc1a2);
      uVar9 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0));
      uVar7 = uStack_1a;
    }
    TBC_HI16(uStack_1a) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    uStack_40 = TBC_HI16(uStack_1a);
    uStack_1a = uVar7;
    uStack_12 = uVar9;
    tbc_call((const void *)tbc_fn_cffe3, 0x100);
    uStack_40 = 3;
    tbc_call((const void *)tbc_fn_c6cba, &uStack_12,unaff_SS);
    bVar5 = (uint8_t *)(uintptr_t)(0xfffd) < (uint8_t *)&uStack_40;
    uStack_40 = 0;
    tbc_call((const void *)tbc_fn_c0e2b, 1000);
    if (bVar5) {
      iStack_24 = 0;
    }
    else {
      uStack_40 = 1;
      tbc_call((const void *)tbc_fn_d4338, param_2);
      uStack_2a = 1;
      iStack_24 = 7;
    }
    for (iStack_26 = iStack_24; bVar5 = false, -1 < iStack_26; iStack_26 = iStack_26 + -1) {
      iStack_22 = 0;
      do {
        iVar1 = iStack_22 + 1;
        if (iStack_22 == 3) {
          uStack_40 = 1;
          iStack_22 = iVar1;
          tbc_call((const void *)tbc_fn_d4338, param_2);
          return 0;
        }
        if (1 < iVar1) {
          *(int *)(uintptr_t)(0x58a) = *(int *)(uintptr_t)(0x58a) + 1;
        }
        iStack_3c = 0;
        iStack_22 = iVar1;
        while( true ) {
          uStack_40 = 0;
          tbc_call((const void *)tbc_fn_d40c5, param_2);
          uStack_40 = param_2;
          tbc_call((const void *)tbc_fn_c9e33);
          uStack_40 = uStack_2a;
          tbc_call((const void *)tbc_fn_c774a, &uStack_12,unaff_SS);
          uStack_40 = 0;
          uVar3 = 0xc774;
          iVar1 = tbc_call((const void *)tbc_fn_c7935, 0);
          if (iVar1 == 0) break;
          iStack_3c = iStack_3c + 1;
          if (5 < iStack_3c) {
            uStack_40 = 0xc774;
            uVar3 = 0xca77;
            tbc_call((const void *)tbc_oper_debug_trap_handler);
          }
          uStack_40 = uVar3;
          tbc_call((const void *)tbc_fn_d4045);
        }
        uStack_40 = 0;
        uStack_20 = tbc_call((const void *)tbc_fn_d3efb, param_2);
      } while (0x7fff < uStack_20);
      auStack_3a[iStack_26] = uStack_20;
    }
    uStack_40 = 0;
    tbc_call((const void *)tbc_fn_c0e2b, 1000);
    if (!bVar5) break;
    uStack_40 = (int)(uintptr_t)(uStack_20 - 9) >> 0xf;
    uVar7 = tbc_call((const void *)tbc_fn_c0daa, uStack_20 - 9);
    uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
    iVar1 = (uint16_t)(uintptr_t)uStack_12 + (uint16_t)(uintptr_t)uVar7;
    uVar3 = (uint16_t)(uintptr_t)CARRY2((uint16_t)(uintptr_t)uStack_12,(uint16_t)(uintptr_t)uVar7);
    uStack_40 = TBC_HI16(uStack_12) + uVar2;
    uVar4 = CARRY2(TBC_HI16(uStack_12),uVar2) || CARRY2(uStack_40,uVar3);
    uStack_40 = uStack_40 + uVar3;
    uVar6 = uStack_40 == 0;
    TBC_LO16(uStack_12) = iVar1;
    TBC_HI16(uStack_12) = uStack_40;
    tbc_call((const void *)tbc_fn_c0daa, 0x11,0);
    lVar8 = tbc_call((const void *)tbc_fn_c0cd3, iVar1);
  }
  uStack_40 = 1;
  tbc_call((const void *)tbc_fn_d4338, param_2);
  iStack_28 = 0;
  for (iStack_26 = 0; iStack_26 < 8; iStack_26 = iStack_26 + 1) {
    iStack_28 = iStack_28 + (auStack_3a[iStack_26] - uStack_20);
  }
  uStack_20 = uStack_20 + iStack_28 / 8;
  uStack_40 = TBC_HI16(uStack_12);
  uVar10 = (uint16_t)(uintptr_t)uStack_12;
  tbc_call((const void *)tbc_fn_c0daa, uStack_20,(int)(uintptr_t)uStack_20 >> 0xf);
  uVar10 = tbc_call((const void *)tbc_fn_c0cd3, uVar10);
  return uVar10;
}

/** @brief tbc_fn_d2292 @ d000:2292 (phys 0xD2292, 0xD2292..0xD238B, 250 B) */
void tbc_fn_d2292(uint16_t param_1)
{
    int iVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar2 = 0;
    int iStack_1c = 0;
    int local_1a = 0;
    int local_18 = 0;
    uint32_t local_12 = 0;
    uint16_t uStack_e = 0;
    (void)param_1;
    (void)iVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar2;
    (void)iStack_1c;
    (void)local_1a;
    (void)local_18;
    (void)local_12;
    (void)uStack_e;
  uVar2 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  uVar2 = tbc_call((const void *)tbc_fn_c0e1c, uVar2);
  tbc_call((const void *)tbc_fn_c739f, uVar2);
  local_12 = tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  uStack_e = 0;
  tbc_call((const void *)tbc_fn_cffe3, 0x800);
  tbc_call((const void *)tbc_fn_c6cba, &local_12,unaff_SS);
  iStack_1c = 0;
  while( true ) {
    tbc_call((const void *)tbc_fn_d3f4b, param_1);
    tbc_call((const void *)tbc_fn_c9e33, param_1);
    tbc_call((const void *)tbc_fn_c774a, &local_12,unaff_SS);
    iVar1 = tbc_call((const void *)tbc_fn_c7935, 0);
    if (iVar1 == 0) break;
    iStack_1c = iStack_1c + 1;
    if (5 < iStack_1c) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc774);
    }
    tbc_call((const void *)tbc_fn_d4045);
  }
  tbc_call((const void *)tbc_fn_cc71a, param_1);
  *(int *)(uintptr_t)(0xde) = local_18 + (local_1a - local_18 >> 1);
  return;
}

/** @brief tbc_fn_d238d @ d000:238d (phys 0xD238D, 0xD238D..0xD2405, 121 B) */
void tbc_fn_d238d(uint16_t *param_1,uint16_t *param_2)
{
    uint8_t bVar1 = 0;
    uint32_t uVar2 = 0;
    uint8_t bVar3 = 0;
    int iVar4 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_12 = 0;
    uint8_t bStack_a = 0;
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)bVar1;
    (void)uVar2;
    (void)bVar3;
    (void)iVar4;
    (void)unaff_DS;
    (void)uStack_12;
    (void)bStack_a;
    (void)bStack_9;
  uVar2 = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
  uStack_12 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 3));
  bStack_a = *uStack_12;
  bStack_9 = bStack_a;
  for (iVar4 = *(int *)(uintptr_t)(0xb40a); 1 < iVar4; iVar4 = iVar4 + -1) {
    uStack_12 = (uint8_t *)CONCAT22(TBC_HI16(uStack_12),(uint8_t *)(uintptr_t)(uStack_12) + 2);
    bVar1 = *uStack_12;
    bVar3 = bVar1;
    if ((bVar1 <= bStack_9) && (bVar3 = bStack_9, bVar1 < bStack_a)) {
      bStack_a = bVar1;
    }
    bStack_9 = bVar3;
  }
  *param_1 = (uint16_t)(uintptr_t)bStack_9;
  *param_2 = (uint16_t)(uintptr_t)bStack_a;
  return;
}

/** @brief tbc_fn_d2406 @ d000:2406 (phys 0xD2406, 0xD2406..0xD2489, 132 B) */
void tbc_fn_d2406(int param_1,int param_2,uint16_t *param_3,uint16_t *param_4)
{
    uint8_t bVar1 = 0;
    uint32_t uVar2 = 0;
    uint8_t bVar3 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_12 = 0;
    uint8_t bStack_a = 0;
    uint8_t bStack_9 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)bVar1;
    (void)uVar2;
    (void)bVar3;
    (void)unaff_DS;
    (void)uStack_12;
    (void)bStack_a;
    (void)bStack_9;
  uVar2 = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
  uStack_12 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10),(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + param_1 * 2 + 3));
  bStack_a = *uStack_12;
  bStack_9 = bStack_a;
  for (param_2 = param_2 - param_1; 0 < param_2; param_2 = param_2 + -1) {
    uStack_12 = (uint8_t *)CONCAT22(TBC_HI16(uStack_12),(uint8_t *)(uintptr_t)(uStack_12) + 2);
    bVar1 = *uStack_12;
    bVar3 = bVar1;
    if ((bVar1 <= bStack_9) && (bVar3 = bStack_9, bVar1 < bStack_a)) {
      bStack_a = bVar1;
    }
    bStack_9 = bVar3;
  }
  *param_3 = (uint16_t)(uintptr_t)bStack_9;
  *param_4 = (uint16_t)(uintptr_t)bStack_a;
  return;
}

/** @brief tbc_fn_d248a @ d000:248a (phys 0xD248A, 0xD248A..0xD24E7, 94 B) */
void tbc_fn_d248a(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4, uint16_t param_5,uint16_t param_6)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0xb41e) = param_1;
  *(uint16_t *)(uintptr_t)(0xb420) = param_2;
  *(uint16_t *)(uintptr_t)(0xb422) = param_3;
  tbc_call((const void *)tbc_fn_c743b, 0xb436,unaff_DS);
  *(uint16_t *)(uintptr_t)(0xb450) = param_4;
  *(uint16_t *)(uintptr_t)(0xb452) = param_5;
  *(uint16_t *)(uintptr_t)(0xb454) = param_6;
  tbc_call((const void *)tbc_fn_c6cba, 0xb450,unaff_DS);
  return;
}

/** @brief tbc_fn_d24e8 @ d000:24e8 (phys 0xD24E8, 0xD24E8..0xD252A, 67 B) */
bool tbc_fn_d24e8(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_d400b, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)tbc_fn_c9e33, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)tbc_fn_c7913, 0xb450,unaff_DS);
  iVar1 = tbc_call((const void *)tbc_fn_c7935, 0);
  return iVar1 == 0;
}

/** @brief tbc_fn_d252b @ d000:252b (phys 0xD252B, 0xD252B..0xD2582, 88 B) */
void tbc_fn_d252b(uint32_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  tbc_call((const void *)tbc_ic86_memcpy_lower, (int)(uintptr_t)param_1 + 10,(int)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10),0xb450,unaff_DS,10);
  tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb424,unaff_DS,0xb436,unaff_DS,6);
  tbc_call((const void *)tbc_fn_c743b, 0xb41e,unaff_DS);
  return;
}

/** @brief tbc_fn_d2583 @ d000:2583 (phys 0xD2583, 0xD2583..0xD25D7, 85 B) */
void tbc_fn_d2583(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb43c,unaff_DS,0xb450,unaff_DS,10);
  tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb42a,unaff_DS,0xb436,unaff_DS,6);
  tbc_call((const void *)tbc_fn_c743b, 0xb41e,unaff_DS);
  return;
}

/** @brief tbc_fn_d25d9 @ d000:25d9 (phys 0xD25D9, 0xD25D9..0xD27F6, 542 B) */
uint16_t tbc_fn_d25d9(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    int iVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    long lVar6 = 0;
    uint16_t uVar7 = 0;
    int local_c = 0;
    int local_a [4] = {0};
    (void)iVar1;
    (void)uVar2;
    (void)iVar3;
    (void)iVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
    (void)lVar6;
    (void)uVar7;
    (void)local_c;
    (void)local_a;
  tbc_call((const void *)tbc_fn_d3f4b, *(uint16_t *)(uintptr_t)(0xb744));
  iVar4 = 0;
  iVar3 = 0xff;
  tbc_call((const void *)tbc_fn_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)tbc_fn_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
  iVar1 = tbc_call((const void *)tbc_fn_d24e8);
  if (iVar1 != 0) {
    tbc_call((const void *)tbc_fn_d238d, local_a,unaff_SS);
    if ((local_a[0] == 0xff) && (local_c == 0)) {
      return 0;
    }
    if ((local_a[0] == 0xff) || (local_c == 0)) {
      if (local_a[0] == 0xff) {
        uVar2 = tbc_call((const void *)tbc_fn_cc975, iVar3);
      }
      else {
        uVar2 = tbc_call((const void *)tbc_fn_cc975, iVar3);
      }
      iVar4 = tbc_call((const void *)tbc_fn_cc9ae, uVar2);
      tbc_call((const void *)tbc_fn_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
      iVar1 = tbc_call((const void *)tbc_fn_d24e8);
      if (iVar1 == 0) goto LAB_d000_2616;
      tbc_call((const void *)tbc_fn_d238d, local_a,unaff_SS);
      if ((local_a[0] == 0xff) && (local_c == 0)) {
        return 0;
      }
    }
    while( true ) {
      iVar1 = tbc_call((const void *)tbc_fn_cc975, iVar3);
      iVar4 = tbc_call((const void *)tbc_fn_cc9ae, iVar4 + iVar1);
      tbc_call((const void *)tbc_fn_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
      if (0x18 < local_a[0] - local_c) break;
      if (iVar3 == 2) {
        return 0;
      }
      iVar3 = iVar3 / 6;
      if (iVar3 < 2) {
        iVar3 = 2;
      }
      tbc_call((const void *)tbc_fn_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
      iVar1 = tbc_call((const void *)tbc_fn_d24e8);
      if (iVar1 == 0) goto LAB_d000_2616;
      tbc_call((const void *)tbc_fn_d238d, local_a,unaff_SS);
    }
    uVar7 = 0;
    uVar2 = 10;
    tbc_call((const void *)tbc_fn_c0daa, local_a[0] - local_c,local_a[0] - local_c >> 0xf);
    uVar5 = tbc_call((const void *)tbc_fn_c0daa, uVar2,uVar7);
    lVar6 = tbc_call((const void *)tbc_fn_c0cd3, uVar5);
    iVar1 = tbc_call((const void *)tbc_fn_c739f, lVar6 + -1);
    if (iVar1 < 2) {
      iVar1 = 2;
    }
    tbc_call((const void *)tbc_fn_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
    iVar3 = tbc_call((const void *)tbc_fn_d24e8);
    if (iVar3 != 0) {
      tbc_call((const void *)tbc_fn_d238d, local_a,unaff_SS);
      iVar3 = tbc_call((const void *)tbc_fn_cc975, iVar1);
      uVar2 = tbc_call((const void *)tbc_fn_cc9ae, iVar4 + iVar3);
      tbc_call((const void *)tbc_fn_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
      *(int *)(uintptr_t)(0xb742) = iVar1;
      *(uint16_t *)(uintptr_t)(0xb740) = uVar2;
      *(int *)(uintptr_t)(0xb752) = iVar1;
      *(uint16_t *)(uintptr_t)(0xb754) = uVar2;
      return 1;
    }
  }
LAB_d000_2616:
  *(uint16_t *)(uintptr_t)(0xb74e) = 0;
  return 0;
}

/** @brief tbc_fn_d27f7 @ d000:27f7 (phys 0xD27F7, 0xD27F7..0xD337E, 2951 B) */
uint16_t tbc_fn_d27f7(uint16_t param_1,uint32_t param_2,char *param_3)
{
    uint32_t uVar1 = 0;
    bool bVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    char * pcVar6 = 0;
    uint16_t * puVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t uVar9 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_62 [6] = {0};
    uint8_t local_5c [6] = {0};
    int iStack_56 = 0;
    int iStack_54 = 0;
    int iStack_52 = 0;
    uint16_t uStack_50 = 0;
    uint16_t uStack_4e = 0;
    int iStack_4c = 0;
    uint16_t uStack_4a = 0;
    uint8_t local_48 [6] = {0};
    uint8_t local_42 [6] = {0};
    uint16_t local_3c = 0;
    uint16_t uStack_3a = 0;
    uint16_t uStack_38 = 0;
    uint8_t local_36 [6] = {0};
    uint16_t local_30 = 0;
    uint16_t uStack_2e = 0;
    uint16_t uStack_2c = 0;
    int iStack_2a = 0;
    uint16_t uStack_28 = 0;
    uint16_t uStack_26 = 0;
    int iStack_24 = 0;
    uint16_t uStack_22 = 0;
    int iStack_20 = 0;
    int iStack_1e = 0;
    int iStack_1c = 0;
    int iStack_1a = 0;
    int iStack_18 = 0;
    int iStack_16 = 0;
    int local_14 = 0;
    int local_12 = 0;
    int local_10 = 0;
    int local_e = 0;
    uint16_t uStack_c = 0;
    int iStack_a = 0;
    uint32_t _iStack_4c = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)bVar2;
    (void)uVar3;
    (void)iVar4;
    (void)iVar5;
    (void)pcVar6;
    (void)puVar7;
    (void)uVar8;
    (void)uVar9;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_62;
    (void)local_5c;
    (void)iStack_56;
    (void)iStack_54;
    (void)iStack_52;
    (void)uStack_50;
    (void)uStack_4e;
    (void)iStack_4c;
    (void)uStack_4a;
    (void)local_48;
    (void)local_42;
    (void)local_3c;
    (void)uStack_3a;
    (void)uStack_38;
    (void)local_36;
    (void)local_30;
    (void)uStack_2e;
    (void)uStack_2c;
    (void)iStack_2a;
    (void)uStack_28;
    (void)uStack_26;
    (void)iStack_24;
    (void)uStack_22;
    (void)iStack_20;
    (void)iStack_1e;
    (void)iStack_1c;
    (void)iStack_1a;
    (void)iStack_18;
    (void)iStack_16;
    (void)local_14;
    (void)local_12;
    (void)local_10;
    (void)local_e;
    (void)uStack_c;
    (void)iStack_a;
    (void)_iStack_4c;
  uStack_4e = *(uint16_t *)(uintptr_t)(0xf4);
  bVar2 = true;
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  iStack_a = *(int *)(uintptr_t)((int)(uintptr_t)param_2 + 0xc);
  uStack_c = 3;
  tbc_call((const void *)tbc_fn_d3f4b, *(uint16_t *)(uintptr_t)(0xb744));
  if (*param_3 == '\0') {
    tbc_call((const void *)tbc_fn_d2583);
    tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb41e,unaff_DS,&local_30,unaff_SS,6);
    uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_3 >> 0x10);
    pcVar6 = (char *)(uintptr_t)(param_3);
    if (((pcVar6[9] == '\0') || (pcVar6[0x15] == '\0')) || (*(int *)(uintptr_t)(pcVar6 + 0x20) < 0)) {
      iStack_2a = 0;
    }
    else {
      iStack_2a = 1;
      tbc_call((const void *)tbc_fn_c743b, local_36,unaff_SS);
      tbc_call((const void *)tbc_fn_c7272, local_36,unaff_SS);
    }
  }
  else {
    tbc_call((const void *)tbc_fn_d248a, 0x8480,0x1e);
    local_30 = 0xe100;
    uStack_2e = 0x5f5;
    uStack_2c = 0;
    iStack_2a = 0;
  }
  while (iVar4 = tbc_call((const void *)tbc_fn_d24e8), iVar4 != 0) {
    uVar1 = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
    uStack_50 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10);
    iStack_52 = (int)(uintptr_t)uVar1;
    _iStack_4c = CONCAT22(uStack_50,iStack_52 + 3);
    tbc_call((const void *)tbc_fn_c68c2, iStack_52 + 3,uStack_50);
    iStack_54 = (*(int *)(uintptr_t)(0xb742) * 0x27) / -0xfd + 0x34;
    if (iStack_54 < local_12 - local_14) {
      iStack_16 = tbc_call((const void *)tbc_fn_cc84e, *(uint16_t *)(uintptr_t)(0xb742));
      iStack_18 = tbc_call((const void *)tbc_fn_cc84e, *(uint16_t *)(uintptr_t)(0xb742));
      iStack_20 = 1;
      do {
        if (iStack_2a == 0) {
          iStack_1e = iStack_18 + (iStack_16 - iStack_18 >> 3) * 3;
          tbc_call((const void *)tbc_fn_d248a, 2,0);
          while( true ) {
            tbc_call((const void *)tbc_fn_d411e, *(uint16_t *)(uintptr_t)(0xb744));
            iVar4 = tbc_call((const void *)tbc_fn_d24e8);
            if (iVar4 == 0) goto LAB_d000_28e6;
            uStack_26 = tbc_call((const void *)tbc_fn_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
            uStack_28 = tbc_call((const void *)tbc_fn_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
            if ((uStack_26 < 0x8000) || (uStack_28 < 0x8000)) break;
            iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            if (iVar4 == 0) goto LAB_d000_3325;
            tbc_call((const void *)tbc_fn_c743b, 0xb41e,unaff_DS);
            iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            if (iVar4 == 1) {
              tbc_call((const void *)tbc_ic86_memcpy_lower, &local_30,unaff_SS,0xb41e,unaff_DS,6);
            }
            tbc_call((const void *)tbc_fn_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
          }
        }
        if (((int)(uintptr_t)uStack_28 < 0) || (((int)(uintptr_t)uStack_26 <= (int)(uintptr_t)uStack_28 && (-1 < (int)(uintptr_t)uStack_26)))) {
          iStack_56 = 1;
        }
        else {
          iStack_56 = -1;
          uStack_26 = uStack_28;
        }
        uStack_c = 3;
        if (iStack_a != 0) {
          do {
            iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            uVar3 = uStack_26;
            if (iVar4 < 1) goto LAB_d000_2c8c;
            tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb450,unaff_DS,local_5c,unaff_SS,6);
            tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb41e,unaff_DS,local_62,unaff_SS,6);
            uStack_28 = uStack_26 + 0x20;
            uStack_26 = uStack_26 - 0x20;
            if ((int)(uintptr_t)uStack_26 < 0) {
              uStack_26 = 0;
            }
            tbc_call((const void *)tbc_fn_c743b, &local_3c,unaff_SS);
            tbc_call((const void *)tbc_fn_c7272, &local_3c,unaff_SS);
            tbc_call((const void *)tbc_fn_c743b, local_42,unaff_SS);
            tbc_call((const void *)tbc_fn_c7272, local_42,unaff_SS);
            tbc_call((const void *)tbc_fn_c7376, 0xb41e,unaff_DS);
            iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            if (iVar4 == -1) {
              *(uint16_t *)(uintptr_t)(0xb41e) = 1000;
              *(uint16_t *)(uintptr_t)(0xb420) = 0;
              *(uint16_t *)(uintptr_t)(0xb422) = 0;
            }
            tbc_call((const void *)tbc_fn_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
            tbc_call((const void *)tbc_fn_d40c5, *(uint16_t *)(uintptr_t)(0xb744));
            iVar4 = tbc_call((const void *)tbc_fn_d24e8);
            if (iVar4 == 0) goto LAB_d000_28e6;
            uStack_26 = tbc_call((const void *)tbc_fn_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
          } while (uStack_26 < 0x8000);
          uStack_26 = uVar3;
          tbc_call((const void *)tbc_ic86_memcpy_lower, local_5c,unaff_SS,0xb450,unaff_DS,6);
          tbc_call((const void *)tbc_ic86_memcpy_lower, local_62,unaff_SS,0xb41e,unaff_DS,6);
        }
LAB_d000_2c8c:
        tbc_call((const void *)tbc_fn_c743b, local_36,unaff_SS);
        tbc_call((const void *)tbc_fn_c7272, local_36,unaff_SS);
        if (iStack_a == 0) {
          iStack_1c = iStack_18 + ((iStack_16 - iStack_18) + 1 >> 1);
          uStack_22 = 0;
          iStack_24 = 2;
          iStack_1a = iStack_1c;
        }
        else {
          iVar4 = ((iStack_16 - iStack_18) + 5) / 10;
          if (iStack_56 < 1) {
            iStack_1a = iStack_16 + iVar4 * -2;
            iStack_1c = iStack_18 + iVar4 * 2;
          }
          else {
            iStack_1a = iStack_18 + iVar4 * 2;
            iStack_1c = iStack_16 + iVar4 * -2;
          }
          uStack_22 = 1;
          iStack_24 = iStack_56;
        }
        tbc_call((const void *)tbc_fn_d248a, 2,0);
        while( true ) {
          tbc_call((const void *)tbc_fn_c740e, &local_3c,unaff_SS);
          tbc_call((const void *)tbc_fn_c7290, 0xb450,unaff_DS);
          if ((0x7fff < *(uint16_t *)(uintptr_t)(0xb454)) ||
             (iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb450),*(uint16_t *)(uintptr_t)(0xb452),
                                    *(uint16_t *)(uintptr_t)(0xb454)), iVar4 == -1)) {
            uVar9 = *(uint16_t *)(uintptr_t)(0xc1b2);
            *(uint16_t *)(uintptr_t)(0xb450) = *(uint16_t *)(uintptr_t)(0xc1b0);
            *(uint16_t *)(uintptr_t)(0xb452) = uVar9;
            *(uint16_t *)(uintptr_t)(0xb454) = 0;
          }
          tbc_call((const void *)tbc_fn_c6cba, 0xb450,unaff_DS);
          tbc_call((const void *)tbc_fn_d411e, *(uint16_t *)(uintptr_t)(0xb744));
          iVar4 = tbc_call((const void *)tbc_fn_d24e8);
          if (iVar4 == 0) goto LAB_d000_28e6;
          uStack_26 = tbc_call((const void *)tbc_fn_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
          uStack_28 = tbc_call((const void *)tbc_fn_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
          if ((-1 < (int)(uintptr_t)uStack_26) && (-1 < (int)(uintptr_t)uStack_28)) {
            if (iStack_a != 0) {
              uStack_28 = uStack_28 + uStack_26;
              goto LAB_d000_30b4;
            }
            tbc_call((const void *)tbc_fn_d2406, uStack_26);
            if ((local_12 - local_14) * 3 >> 2 < local_e - local_10) goto LAB_d000_30b4;
          }
          iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422));
          if (iVar4 == 0) break;
          tbc_call((const void *)tbc_fn_c743b, 0xb41e,unaff_DS);
          iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422));
          if (iVar4 == 1) {
            tbc_call((const void *)tbc_ic86_memcpy_lower, &local_30,unaff_SS,0xb41e,unaff_DS,6);
          }
          tbc_call((const void *)tbc_fn_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
        }
        if (((iStack_a == 0) || (iStack_20 == 0)) || (iStack_2a != 0)) break;
        iStack_20 = 0;
        tbc_call((const void *)tbc_fn_c724b, 0xb450,unaff_DS);
      } while( true );
    }
LAB_d000_3325:
    if ((!bVar2) || (*param_3 == '\0')) goto LAB_d000_3319;
    bVar2 = false;
    tbc_call((const void *)tbc_fn_d248a, 15000,0);
    if ((*(int *)(uintptr_t)((int)(uintptr_t)param_2 + 8) != 0) &&
       (iVar4 = tbc_call((const void *)tbc_fn_d25d9, *(int *)(uintptr_t)(0xfc) * 3 >> 2), iVar4 == 0)) goto LAB_d000_3319;
    uStack_c = 1;
  }
LAB_d000_28e6:
  *(uint16_t *)(uintptr_t)(0xb74e) = 0;
LAB_d000_3319:
  *(uint16_t *)(uintptr_t)(0xf4) = uStack_4e;
  return 0;
LAB_d000_30b4:
  if ((7 < (int)(uintptr_t)(uStack_28 - uStack_26)) ||
     (iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422)),
     iVar4 == 0)) {
    *(uint16_t *)(uintptr_t)(0xb764) = 0;
    if (iStack_a == 0) {
      tbc_call((const void *)tbc_fn_c743b, &local_3c,unaff_SS);
      tbc_call((const void *)tbc_fn_c743b, local_48,unaff_SS);
      tbc_call((const void *)tbc_fn_c724b, 0xb75e,unaff_DS);
    }
    else {
      tbc_call((const void *)tbc_fn_c743b, &local_3c,unaff_SS);
      tbc_call((const void *)tbc_fn_c743b, local_42,unaff_SS);
      tbc_call((const void *)tbc_fn_c7272, local_42,unaff_SS);
      tbc_call((const void *)tbc_fn_c7290, 0xb75e,unaff_DS);
      if ((0x7fff < *(uint16_t *)(uintptr_t)(0xb762)) ||
         (iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb75e),*(uint16_t *)(uintptr_t)(0xb760),*(uint16_t *)(uintptr_t)(0xb762)),
         iVar4 == -1)) {
        uVar8 = *(uint16_t *)(uintptr_t)(0xc1b2);
        *(uint16_t *)(uintptr_t)(0xb75e) = *(uint16_t *)(uintptr_t)(0xc1b0);
        *(uint16_t *)(uintptr_t)(0xb760) = uVar8;
        *(uint16_t *)(uintptr_t)(0xb762) = 0;
      }
    }
    tbc_call((const void *)tbc_fn_c7376, 0xb756,unaff_DS);
    *(uint16_t *)(uintptr_t)(0xb75c) = 0;
    iVar4 = 0;
    goto LAB_d000_3275;
  }
  uStack_26 = uStack_26 - 2;
  if ((int)(uintptr_t)uStack_26 < 0) {
    uStack_26 = 0;
  }
  uStack_28 = uStack_28 + 2;
  tbc_call((const void *)tbc_fn_c743b, &local_3c,unaff_SS);
  tbc_call((const void *)tbc_fn_c7272, &local_3c,unaff_SS);
  tbc_call((const void *)tbc_fn_c743b, local_42,unaff_SS);
  tbc_call((const void *)tbc_fn_c7272, local_42,unaff_SS);
  tbc_call((const void *)tbc_fn_c7376, 0xb41e,unaff_DS);
  iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422));
  if (iVar4 == -1) {
    *(uint16_t *)(uintptr_t)(0xb41e) = 2;
    *(uint16_t *)(uintptr_t)(0xb420) = 0;
    *(uint16_t *)(uintptr_t)(0xb422) = 0;
  }
  tbc_call((const void *)tbc_fn_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
  tbc_call((const void *)tbc_fn_d411e, *(uint16_t *)(uintptr_t)(0xb744));
  iVar4 = tbc_call((const void *)tbc_fn_d24e8);
  if (iVar4 == 0) goto LAB_d000_28e6;
  uStack_26 = tbc_call((const void *)tbc_fn_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
  uStack_28 = tbc_call((const void *)tbc_fn_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
  if ((0x7fff < uStack_26) || (0x7fff < uStack_28)) goto LAB_d000_3325;
  if (iStack_a != 0) {
    uStack_28 = uStack_28 + uStack_26;
  }
  goto LAB_d000_30b4;
LAB_d000_3275:
  if (0x1d < iVar4) {
LAB_d000_327a:
    tbc_call((const void *)tbc_fn_c743b, 0xb41e,unaff_DS);
    tbc_call((const void *)tbc_fn_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
    local_3c = 4;
    uStack_3a = 0;
    uStack_38 = 0;
    iVar4 = tbc_call((const void *)tbc_fn_c721a, *(uint16_t *)(uintptr_t)(0xb756),*(uint16_t *)(uintptr_t)(0xb758),*(uint16_t *)(uintptr_t)(0xb75a));
    if (0 < iVar4) {
      local_3c = 1;
      uStack_3a = 0;
      tbc_call((const void *)tbc_fn_c72b7, 0xb756,unaff_DS);
    }
    *(uint16_t *)(uintptr_t)(0xf4) = uStack_4e;
    return 1;
  }
  puVar7 = (uint16_t *)(uintptr_t)(iVar4 * 6);
  iVar5 = tbc_call((const void *)tbc_fn_c721a, *puVar7,puVar7[1],puVar7[2]);
  if (-1 < iVar5) {
    puVar7 = (uint16_t *)(uintptr_t)(iVar4 * 6);
    uVar8 = puVar7[1];
    *(uint16_t *)(uintptr_t)(0xb756) = *puVar7;
    *(uint16_t *)(uintptr_t)(0xb758) = uVar8;
    *(uint16_t *)(uintptr_t)(0xb75a) = puVar7[2];
    goto LAB_d000_327a;
  }
  iVar4 = iVar4 + 1;
  goto LAB_d000_3275;
}

/** @brief tbc_fn_d337f @ d000:337f (phys 0xD337F, 0xD337F..0xD34EF, 369 B) */
uint16_t tbc_fn_d337f(void)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    int iVar6 = 0;
    int iVar7 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_a = 0;
    (void)iVar1;
    (void)iVar2;
    (void)uVar3;
    (void)iVar4;
    (void)iVar5;
    (void)iVar6;
    (void)iVar7;
    (void)unaff_DS;
    (void)uStack_14;
    (void)uStack_a;
  iVar1 = *(int *)(uintptr_t)(0xb746);
  iVar2 = *(int *)(uintptr_t)(0xb748);
  if (iVar1 < iVar2) {
    *(int *)(uintptr_t)(0xb746) = iVar2;
    *(int *)(uintptr_t)(0xb748) = iVar1;
  }
  *(int *)(uintptr_t)(0xb74a) = (*(int *)(uintptr_t)(0xb746) - *(int *)(uintptr_t)(0xb748)) + 1 >> 1;
  iVar4 = *(int *)(uintptr_t)(0xb74a) + 1 >> 1;
  uVar3 = *(uint16_t *)(uintptr_t)(0xb494);
  *(uint16_t *)(uintptr_t)(0xb494) = 2;
  *(uint16_t *)(uintptr_t)(0xb40a) = 8;
  tbc_call((const void *)tbc_fn_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  tbc_call((const void *)tbc_fn_d248a, 1,0);
  for (iVar6 = 0; iVar6 < 0x100; iVar6 = iVar6 + 1) {
    *(uint8_t *)(uintptr_t)(iVar6 + -0x489a) = 0;
  }
  iVar6 = tbc_call((const void *)tbc_fn_d34f0, *(uint16_t *)(uintptr_t)(0xb45e));
  if (iVar6 == 1) {
    uStack_14 = *(int *)(uintptr_t)(0xb45e);
  }
  else {
    iVar6 = 0x40;
    while( true ) {
      uStack_14 = tbc_call((const void *)tbc_fn_d35d3, iVar6);
      if (uStack_14 != -1) break;
      if (iVar6 == 1) {
        uStack_a = 0;
        goto LAB_d000_34d4;
      }
      iVar6 = iVar6 >> 2;
    }
  }
  uStack_a = 1;
  iVar7 = uStack_14 - iVar4;
  iVar6 = iVar4;
  while (1 < iVar6) {
    iVar6 = iVar6 >> 1;
    iVar5 = tbc_call((const void *)tbc_fn_d34f0, iVar7);
    if (iVar5 == 1) {
      iVar7 = iVar7 - iVar6;
    }
    else {
      iVar7 = iVar7 + iVar6;
    }
  }
  iVar6 = tbc_call((const void *)tbc_fn_d35ac, iVar7);
  iVar7 = uStack_14 + iVar4;
  while (1 < iVar4) {
    iVar4 = iVar4 >> 1;
    iVar5 = tbc_call((const void *)tbc_fn_d34f0, iVar7);
    if (iVar5 == 1) {
      iVar7 = iVar7 + iVar4;
    }
    else {
      iVar7 = iVar7 - iVar4;
    }
  }
  iVar4 = tbc_call((const void *)tbc_fn_d35ac, iVar7);
  iVar6 = iVar6 + iVar4 >> 1;
  iVar4 = tbc_call((const void *)tbc_fn_d34f0, iVar6);
  if (iVar4 == 1) {
    uStack_14 = iVar6;
  }
  tbc_call((const void *)tbc_fn_cd2d0, uStack_14);
  *(int *)(uintptr_t)(0xb750) = uStack_14;
LAB_d000_34d4:
  *(uint16_t *)(uintptr_t)(0xb494) = uVar3;
  *(int *)(uintptr_t)(0xb746) = iVar1;
  *(int *)(uintptr_t)(0xb748) = iVar2;
  return uStack_a;
}

/** @brief tbc_fn_d34f0 @ d000:34f0 (phys 0xD34F0, 0xD34F0..0xD35AB, 187 B) */
uint16_t tbc_fn_d34f0(void)
{
    int iVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t extraout_DX = 0;
    uint16_t unaff_DS = 0;
    uint8_t uVar4 = 0;
    char cVar5 = 0;
    char cVar6 = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    uint8_t stack0xfff0 = 0;
    uint8_t stack0x0000 = 0;
    (void)iVar1;
    (void)iVar2;
    (void)uVar3;
    (void)extraout_DX;
    (void)unaff_DS;
    (void)uVar4;
    (void)cVar5;
    (void)cVar6;
    (void)uStack_c;
    (void)uStack_a;
    (void)stack0xfff0;
    (void)stack0x0000;
  iVar2 = tbc_call((const void *)tbc_fn_d35ac);
  if (*(char *)(uintptr_t)(iVar2 + -0x489a) == '\x01') {
    uVar3 = 0;
  }
  else if (*(char *)(uintptr_t)(iVar2 + -0x489a) == '\x02') {
    uVar3 = 1;
  }
  else {
    tbc_call((const void *)tbc_fn_cd2d0);
    tbc_call((const void *)tbc_fn_d400b);
    tbc_call((const void *)tbc_fn_c9e33);
    tbc_call((const void *)tbc_fn_c774a, 0xb450,unaff_DS);
    cVar6 = SCARRY2((int)(uintptr_t)&stack0xfff0,4);
    cVar5 = (int)(uintptr_t)&uStack_c < 0;
    uVar4 = &stack0x0000 == (uint8_t *)(uintptr_t)(0xc);
    uVar3 = extraout_DX;
    uStack_c = tbc_call((const void *)tbc_fn_cabb0);
    uStack_a = uVar3;
    while( true ) {
      tbc_call((const void *)tbc_fn_cabce, uStack_c,uStack_a);
      tbc_call((const void *)tbc_fn_c0cf1);
      if ((bool)uVar4 || cVar6 != cVar5) break;
      if (*(int *)(uintptr_t)(0xb22a) == 0) {
        *(uint8_t *)(uintptr_t)(iVar2 + -0x489a) = 2;
        return 1;
      }
      iVar1 = *(int *)(uintptr_t)(0xb22a);
      cVar6 = SBORROW2(iVar1,-1);
      cVar5 = iVar1 + 1 < 0;
      uVar4 = iVar1 == -1;
      if ((bool)uVar4) {
        cVar6 = '\0';
        cVar5 = '\0';
        uVar4 = 1;
      }
    }
    *(uint8_t *)(uintptr_t)(iVar2 + -0x489a) = 1;
    uVar3 = 0;
  }
  return uVar3;
}

/** @brief tbc_fn_d35ac @ d000:35ac (phys 0xD35AC, 0xD35AC..0xD35D2, 39 B) */
int tbc_fn_d35ac(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if (param_1 < *(int *)(uintptr_t)(0xb748)) {
    param_1 = *(int *)(uintptr_t)(0xb748);
  }
  else if (*(int *)(uintptr_t)(0xb746) < param_1) {
    param_1 = *(int *)(uintptr_t)(0xb746);
  }
  return param_1;
}

/** @brief tbc_fn_d35d3 @ d000:35d3 (phys 0xD35D3, 0xD35D3..0xD3630, 94 B) */
int tbc_fn_d35d3(int param_1)
{
    int iVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)iVar1;
    (void)iVar2;
    (void)iVar3;
    (void)unaff_DS;
  if (param_1 < 1) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  iVar3 = 0x80;
  iVar2 = 0;
  do {
    iVar1 = tbc_call((const void *)tbc_fn_d34f0, iVar3);
    if (iVar1 != 0) {
      return iVar3;
    }
    if (iVar2 < 0) {
      iVar1 = param_1 - iVar2;
      if (*(int *)(uintptr_t)(0xb74a) < param_1 - iVar2) {
        return -1;
      }
    }
    else {
      iVar1 = param_1;
      if (0 < iVar2) {
        iVar1 = -iVar2;
      }
    }
    iVar3 = iVar1 + 0x80;
    iVar2 = iVar1;
  } while( true );
}

/** @brief tbc_ipc_op_21_d363_d3631 @ d000:3631 (phys 0xD3631, 0xD3631..0xD37F2, 450 B) */
uint16_t tbc_ipc_op_21_d363_d3631(uint32_t param_1)
{
    uint16_t uVar1 = 0;
    uint32_t uVar2 = 0;
    int iVar3 = 0;
    char * in_BX = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    uint8_t * uStack_16 = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)in_BX;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_DS;
    (void)uStack_16;
  tbc_call((const void *)tbc_fn_ca6e9);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar4 = (int)(uintptr_t)param_1;
  tbc_call((const void *)tbc_fn_c62ac, *(uint16_t *)(uintptr_t)(iVar4 + 4));
  uStack_16 = (char *)CONCAT22(uVar5,in_BX);
  *(uint16_t *)(uintptr_t)(0xb744) = (uint16_t)(uintptr_t)(uint8_t)in_BX[2];
  uVar2 = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
  tbc_call((const void *)tbc_fn_c9e33, *(uint16_t *)(uintptr_t)(0xb744));
  *(uint16_t *)(uintptr_t)(0xb742) = (uint16_t)*(uint8_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 3) * 10 + (int)(uintptr_t)uVar2 + 0x2a09);
  *(uint16_t *)(uintptr_t)(0xb740) = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xb744) * 2 + 0x306);
  uVar1 = *(uint16_t *)(uintptr_t)(0xb45e);
  if (*(int *)(uintptr_t)(iVar4 + 6) != 0) {
    iVar3 = tbc_call((const void *)tbc_fn_d337f);
    if (iVar3 == 0) {
      *(uint16_t *)(uintptr_t)(0xb74e) = 0;
      goto LAB_d000_37a4;
    }
  }
  *(uint16_t *)(uintptr_t)(0xb74e) = 1;
  *(uint16_t *)(uintptr_t)(0xb40a) = 0x200;
  if ((*(int *)(uintptr_t)(iVar4 + 8) == 0) || (*(int *)(uintptr_t)(iVar4 + 10) == 0)) {
    if (*(int *)(uintptr_t)(iVar4 + 8) == 0) {
      if (*(int *)(uintptr_t)(iVar4 + 10) != 0) {
        iVar3 = tbc_call((const void *)tbc_fn_d27f7, *(uint16_t *)(uintptr_t)(0xfa));
        if (iVar3 != 0) {
          *(uint16_t *)(uintptr_t)(0xb74e) = 5;
        }
      }
    }
    else {
      if (*uStack_16 == '\0') {
        if (((in_BX[9] == '\0') || (in_BX[0x15] == '\0')) || (*(uint16_t *)(uintptr_t)(in_BX + 0x20) < 0x8000)) {
          tbc_call((const void *)tbc_fn_d252b, in_BX,uVar5);
        }
        else {
          tbc_call((const void *)tbc_ic86_memcpy_lower, 0xb43c,unaff_DS,in_BX + 10,uVar5,6);
          tbc_call((const void *)tbc_fn_d252b, in_BX,uVar5);
          tbc_call((const void *)tbc_fn_c6cba, 0xb450,unaff_DS);
        }
      }
      else {
        tbc_call((const void *)tbc_fn_d2583);
      }
      iVar3 = tbc_call((const void *)tbc_fn_d25d9, *(uint16_t *)(uintptr_t)(0xfc));
      if (iVar3 != 0) {
        *(uint16_t *)(uintptr_t)(0xb74e) = 3;
      }
    }
  }
  else {
    tbc_call((const void *)tbc_fn_d37f3, iVar4,uVar5);
  }
LAB_d000_37a4:
  *(uint16_t *)(uintptr_t)(0xb74c) = 0xb;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(iVar4 + 2));
  tbc_call((const void *)tbc_fn_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)tbc_fn_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)tbc_fn_cd2d0, uVar1);
  tbc_call((const void *)tbc_fn_d4028, *(uint16_t *)(uintptr_t)(0xb744));
  return 9;
}

/** @brief tbc_fn_d37f3 @ d000:37f3 (phys 0xD37F3, 0xD37F3..0xD3887, 149 B) */
void tbc_fn_d37f3(uint16_t param_1,uint16_t param_2,char *param_3)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)iVar1;
    (void)unaff_DS;
    (void)iStack_a;
  if (*param_3 == '\0') {
    tbc_call((const void *)tbc_fn_d2583);
    iStack_a = *(int *)(uintptr_t)(0xfc);
  }
  else {
    tbc_call((const void *)tbc_fn_d248a, 0x8480,0x1e);
    iStack_a = *(int *)(uintptr_t)(0xfc) * 3 >> 2;
  }
  iVar1 = tbc_call((const void *)tbc_fn_d25d9, iStack_a);
  if (iVar1 != 0) {
    *(uint16_t *)(uintptr_t)(0xb74e) = 3;
    iVar1 = tbc_call((const void *)tbc_fn_d27f7, *(uint16_t *)(uintptr_t)(0xfa));
    if (iVar1 != 0) {
      *(uint16_t *)(uintptr_t)(0xb74e) = 7;
      iVar1 = tbc_call((const void *)tbc_fn_d25d9, *(uint16_t *)(uintptr_t)(0xfc));
      if ((iVar1 == 0) && (*(int *)(uintptr_t)(0xb74e) != 0)) {
        *(uint16_t *)(uintptr_t)(0xb74e) = 5;
      }
    }
  }
  return;
}

/** @brief tbc_mcu_bank_sync_task @ d388:0009 (phys 0xD3889, 0xD3889..0xD38E1, 89 B) */
void tbc_mcu_bank_sync_task(void)
{
    uint32_t uVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)uVar2;
    (void)iVar3;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_c5cc6);
  uVar2 = tbc_call((const void *)tbc_FUN_c000_1801, 0,0);
  do {
    for (iVar3 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar3; iVar3 = iVar3 + -1) {
      uVar1 = *(uint32_t *)(uintptr_t)(iVar3 * 4 + -0x4708);
      *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar1 + 0x2ba0) = 0xff;
    }
    for (iVar3 = 0; iVar3 < 3; iVar3 = iVar3 + 1) {
      *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(iVar3 * 4 + -0x452a) = iVar3;
    }
    tbc_call((const void *)tbc_FUN_c000_1980, uVar2);
  } while( true );
}

/** @brief tbc_fn_d38e6 @ d000:38e6 (phys 0xD38E6, 0xD38E6..0xD39D7, 242 B) */
void tbc_fn_d38e6(void)
{
    uint8_t bVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    int iVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar5 = 0;
    int aiStack_14 [3] = {0};
    uint16_t uStack_e = 0;
    int iStack_c = 0;
    int iStack_a = 0;
    (void)bVar1;
    (void)uVar2;
    (void)uVar3;
    (void)iVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar5;
    (void)aiStack_14;
    (void)uStack_e;
    (void)iStack_c;
    (void)iStack_a;
  tbc_call((const void *)tbc_fn_c5cc6);
  tbc_call((const void *)tbc_fn_d3db7);
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    aiStack_14[0] = 0;
  }
  else {
    aiStack_14[0] = -1;
  }
  aiStack_14[1] = 2;
  aiStack_14[2] = 0x12;
  uVar3 = 0;
  do {
    iStack_c = 0;
    while (iStack_c != 3) {
      iStack_c = 0;
      for (iStack_a = 0; iStack_a < 3; iStack_a = iStack_a + 1) {
        uVar3 = uVar3 + 1;
        if (2 < uVar3) {
          uVar3 = 0;
        }
        uStack_e = ~*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(uVar3 * 4 + -0x452a);
        uVar2 = uStack_e;
        if (uStack_e == 0) {
          iStack_c = iStack_c + 1;
        }
        else {
          *(uint16_t *)(uintptr_t)(0x566) = uVar3;
          bVar5 = (uint8_t)uStack_e != '\0';
          uStack_e = uVar2;
          if (bVar5) {
            iVar4 = aiStack_14[uVar3];
            do {
              if ((uStack_e & 1) == 1) {
                tbc_call((const void *)tbc_fn_d39dc, iVar4);
              }
              iVar4 = iVar4 + 1;
              bVar1 = (uint8_t)uStack_e >> 1;
              uStack_e = CONCAT11(TBC_HI8(uStack_e),bVar1);
            } while (bVar1 != 0);
          }
          if (TBC_HI8(uStack_e) != '\0') {
            iVar4 = aiStack_14[uVar3] + 8;
            do {
              if ((TBC_HI8(uStack_e) & 1) == 1) {
                tbc_call((const void *)tbc_fn_d39dc, iVar4);
              }
              iVar4 = iVar4 + 1;
              bVar1 = TBC_HI8(uStack_e) >> 1;
              uStack_e = CONCAT11(bVar1,(uint8_t)uStack_e);
            } while (bVar1 != 0);
          }
        }
      }
      uVar3 = *(uint16_t *)(uintptr_t)(0x566);
    }
    tbc_call((const void *)tbc_fn_c0f29, 1);
    tbc_call((const void *)tbc_FUN_c000_199d, 1);
  } while( true );
}

/** @brief tbc_fn_d39dc @ d000:39dc (phys 0xD39DC, 0xD39DC..0xD3A9F, 196 B) */
void tbc_fn_d39dc(int param_1)
{
    uint16_t * puVar1 = 0;
    uint32_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    int iStack_a = 0;
    (void)param_1;
    (void)puVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)unaff_CS;
    (void)unaff_DS;
    (void)iStack_a;
  if (*(char *)(uintptr_t)(param_1 + -0x4492) == -1) {
    if (*(char *)(uintptr_t)(param_1 + 0x568) == '\0') {
      *(uint8_t *)(uintptr_t)(param_1 + 0x568) = 1;
      tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
    }
  }
  else {
    uVar2 = *(uint32_t *)(uintptr_t)(param_1 * 4 + -0x463a);
    uVar6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10);
    iVar3 = (int)(uintptr_t)uVar2;
    uVar4 = *(uint16_t *)(uintptr_t)(iVar3 + 0x2ba2);
    if (uVar4 == 0) {
      unaff_CS = 0xca77;
      tbc_call((const void *)tbc_oper_debug_trap_handler);
    }
    uVar5 = 0x8000;
    iStack_a = 0;
    while (uVar4 != 0) {
      if ((uVar4 & uVar5) != 0) {
        puVar1 = (uint16_t *)(uintptr_t)(iStack_a * 4 + 0x526);
        (*(tbc_fn_t *)(uintptr_t)*puVar1)(unaff_CS,param_1,iVar3,uVar6);
        uVar4 = uVar4 & ~uVar5;
      }
      uVar5 = uVar5 >> 1;
      iStack_a = iStack_a + 1;
    }
    *(uint16_t *)(uintptr_t)(iVar3 + 0x2ba2) = 0;
  }
  return;
}

/** @brief tbc_fn_d3aa0 @ d000:3aa0 (phys 0xD3AA0, 0xD3AA0..0xD3AD6, 55 B) */
void tbc_fn_d3aa0(uint16_t param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if (0x21 < param_1) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  *(uint8_t *)(uintptr_t)(param_1 + 0xbb6e) = 0xff;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief tbc_fn_d3ad7 @ d000:3ad7 (phys 0xD3AD7, 0xD3AD7..0xD3AE6, 16 B) */
void tbc_fn_d3ad7(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d3aa0, param_1);
  return;
}

/** @brief tbc_fn_d3ae7 @ d000:3ae7 (phys 0xD3AE7, 0xD3AE7..0xD3AEE, 8 B) */
void tbc_fn_d3ae7(void)
{
  return;
}

/** @brief tbc_fn_d3aef @ d000:3aef (phys 0xD3AEF, 0xD3AEF..0xD3BF1, 259 B) */
void tbc_fn_d3aef(uint16_t param_1,uint32_t param_2)
{
    uint8_t bVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_18 = 0;
    (void)param_1;
    (void)param_2;
    (void)bVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)unaff_DS;
    (void)uStack_18;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  bVar1 = *(uint8_t *)(uintptr_t)((int)(uintptr_t)param_2 + 0x2a60);
  uVar3 = (uint16_t)(uintptr_t)bVar1;
  if (uVar3 == 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)param_2 + 0x2a60) = 0;
  if ((bVar1 & 0xf) != 0) {
    uVar2 = 1;
    for (uStack_18 = 0; uStack_18 < 4; uStack_18 = uStack_18 + 1) {
      if ((uVar3 & uVar2) != 0) {
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
      }
      uVar2 = uVar2 << 1;
    }
  }
  if ((bVar1 & 0xf0) != 0) {
    uVar2 = 0x10;
    for (uStack_18 = 0; uStack_18 < 4; uStack_18 = uStack_18 + 1) {
      if ((uVar3 & uVar2) != 0) {
        tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
      }
      uVar2 = uVar2 << 1;
    }
  }
  return;
}

/** @brief tbc_fn_d3bf2 @ d000:3bf2 (phys 0xD3BF2, 0xD3BF2..0xD3C51, 96 B) */
void tbc_fn_d3bf2(uint16_t param_1)
{
    int iVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_18 = 0;
    uint8_t local_16 [20] = {0};
    (void)param_1;
    (void)iVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_18;
    (void)local_16;
  iStack_18 = param_1;
  tbc_call((const void *)tbc_fn_c68a3, local_16,unaff_SS);
  for (iVar1 = 1; iVar1 < 7; iVar1 = iVar1 + 1) {
    if (*(int *)(uintptr_t)(local_16 + iVar1 * 2 + -2) != 0) goto LAB_d000_3c3c;
  }
  tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc688);
LAB_d000_3c3c:
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief tbc_fn_d3c52 @ d000:3c52 (phys 0xD3C52, 0xD3C52..0xD3C7D, 44 B) */
void tbc_fn_d3c52(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief tbc_fn_d3c7e @ d000:3c7e (phys 0xD3C7E, 0xD3C7E..0xD3C92, 21 B) */
void tbc_fn_d3c7e(void)
{
  tbc_call((const void *)tbc_fn_d3c52, 0);
  return;
}

/** @brief tbc_fn_d3c93 @ d000:3c93 (phys 0xD3C93, 0xD3C93..0xD3CA7, 21 B) */
void tbc_fn_d3c93(void)
{
  tbc_call((const void *)tbc_fn_d3c52, 2);
  return;
}

/** @brief tbc_fn_d3ca8 @ d000:3ca8 (phys 0xD3CA8, 0xD3CA8..0xD3D79, 209 B) */
void tbc_fn_d3ca8(uint16_t param_1,uint32_t param_2)
{
    char cVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)cVar1;
    (void)uVar2;
    (void)unaff_DS;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  cVar1 = *(char *)(uintptr_t)((int)(uintptr_t)param_2 + 0x2ba6);
  if (cVar1 == '\x01') {
    if (*(int *)(uintptr_t)(0xbc2a) != 0) {
      tbc_call((const void *)tbc_oper_debug_trap_handler);
    }
    tbc_call((const void *)tbc_fn_c68a3, 0xbc2a,unaff_DS);
  }
  else if (cVar1 == '\x02') {
    if (*(int *)(uintptr_t)(0xbc18) != 0) {
      tbc_call((const void *)tbc_oper_debug_trap_handler);
    }
    tbc_call((const void *)tbc_fn_c68a3, 0xbc18,unaff_DS);
  }
  else if (cVar1 == '\x03') {
    tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  }
  else {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)param_2 + 0x2ba6) = 0;
  return;
}

/** @brief tbc_fn_d3d7a @ d000:3d7a (phys 0xD3D7A, 0xD3D7A..0xD3DAB, 50 B) */
void tbc_fn_d3d7a(uint16_t param_1,uint32_t param_2)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_DS;
  iVar2 = 0;
  for (uVar1 = 0x8000; uVar1 != param_1; uVar1 = uVar1 >> 1) {
    iVar2 = iVar2 + 1;
  }
  *(uint16_t *)(uintptr_t)(iVar2 * 4 + 0x526) = (int)(uintptr_t)param_2;
  *(uint16_t *)(uintptr_t)(iVar2 * 4 + 0x528) = (int)(uintptr_t)((uint32_t)(uintptr_t)param_2 >> 0x10);
  return;
}

/** @brief tbc_fn_d3dac @ d000:3dac (phys 0xD3DAC, 0xD3DAC..0xD3DB6, 11 B) */
void tbc_fn_d3dac(void)
{
  tbc_call((const void *)tbc_oper_debug_trap_handler);
  return;
}

/** @brief tbc_fn_d3db7 @ d000:3db7 (phys 0xD3DB7, 0xD3DB7..0xD3E51, 155 B) */
void tbc_fn_d3db7(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  for (iVar1 = 0; iVar1 < 0x10; iVar1 = iVar1 + 1) {
    *(uint16_t *)(uintptr_t)(iVar1 * 4 + 0x526) = 0x52c;
    *(uint16_t *)(uintptr_t)(iVar1 * 4 + 0x528) = 0xd388;
  }
  tbc_call((const void *)tbc_fn_d3d7a, 0x8000);
  tbc_call((const void *)tbc_fn_d3d7a, 0x4000);
  tbc_call((const void *)tbc_fn_d3d7a, 0x2000);
  tbc_call((const void *)tbc_fn_d3d7a, 0x200);
  tbc_call((const void *)tbc_fn_d3d7a, 0x800);
  tbc_call((const void *)tbc_fn_d3d7a, 0x1000);
  tbc_call((const void *)tbc_fn_d3d7a, 0x400);
  return;
}

/** @brief tbc_fn_d3e52 @ d000:3e52 (phys 0xD3E52, 0xD3E52..0xD3E5E, 13 B) */
void tbc_fn_d3e52(void)
{
  tbc_call((const void *)tbc_FUN_c000_1817, 1);
  return;
}

/** @brief tbc_fn_d3e5f @ d000:3e5f (phys 0xD3E5F, 0xD3E5F..0xD3E6F, 17 B) */
void tbc_fn_d3e5f(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  tbc_call((const void *)tbc_FUN_c000_1875, *(uint8_t *)(uintptr_t)(0xa820));
  return;
}

/** @brief tbc_fn_d3e70 @ d000:3e70 (phys 0xD3E70, 0xD3E70..0xD3EC3, 84 B) */
void tbc_fn_d3e70(void)
{
    uint8_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_18 [22] = {0};
    (void)uVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_18;
  tbc_call((const void *)tbc_fn_c5cc6);
  uVar1 = tbc_call((const void *)tbc_FUN_c000_1801, 0,0);
  *(uint8_t *)(uintptr_t)(0xa820) = uVar1;
  do {
    tbc_call((const void *)tbc_FUN_c000_17cb, *(uint8_t *)(uintptr_t)(0xa820));
    tbc_call((const void *)tbc_fn_c68a3, local_18,unaff_SS);
    tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  } while( true );
}

/** @brief tbc_fn_d3ec6 @ d000:3ec6 (phys 0xD3EC6, 0xD3EC6..0xD3EF9, 52 B) */
void tbc_fn_d3ec6(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint8_t local_18 [22] = {0};
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_18;
  tbc_call((const void *)tbc_fn_c68a3, local_18,unaff_SS);
  tbc_call((const void *)tbc_exec_ipc_send_msg, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief tbc_fn_d3efb @ d000:3efb (phys 0xD3EFB, 0xD3EFB..0xD3F18, 30 B) */
void tbc_fn_d3efb(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_d4189, param_1);
  tbc_call((const void *)tbc_fn_d3f19, param_1);
  return;
}

/** @brief tbc_fn_d3f19 @ d000:3f19 (phys 0xD3F19, 0xD3F19..0xD3F4A, 50 B) */
uint16_t tbc_fn_d3f19(uint16_t param_1,int param_2)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
  iVar2 = tbc_call((const void *)tbc_fn_c9da1, param_1);
  if (iVar2 == 0) {
    uVar1 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
    uVar3 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar1 + param_2 * 2 + 0x2a62);
  }
  else {
    uVar3 = 0xffff;
  }
  return uVar3;
}

/** @brief tbc_fn_d3f4b @ d000:3f4b (phys 0xD3F4B, 0xD3F4B..0xD3F71, 39 B) */
void tbc_fn_d3f4b(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d3f72 @ d000:3f72 (phys 0xD3F72, 0xD3F72..0xD3F98, 39 B) */
void tbc_fn_d3f72(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d3f99 @ d000:3f99 (phys 0xD3F99, 0xD3F99..0xD3FBF, 39 B) */
void tbc_fn_d3f99(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d3fc0 @ d000:3fc0 (phys 0xD3FC0, 0xD3FC0..0xD400A, 75 B) */
void tbc_fn_d3fc0(int param_1,uint16_t param_2)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(param_1 * 2 + 0x306) = param_2;
  if ((*(uint16_t *)(uintptr_t)(param_1 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)tbc_fn_c955c, param_1);
    tbc_call((const void *)tbc_fn_d41f0, param_1);
  }
  else {
    tbc_call((const void *)tbc_fn_d3f99, param_1);
  }
  return;
}

/** @brief tbc_fn_d400b @ d000:400b (phys 0xD400B, 0xD400B..0xD4027, 29 B) */
void tbc_fn_d400b(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d4028 @ d000:4028 (phys 0xD4028, 0xD4028..0xD4044, 29 B) */
void tbc_fn_d4028(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d4045 @ d000:4045 (phys 0xD4045, 0xD4045..0xD405B, 23 B) */
void tbc_fn_d4045(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0xa822) == 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4000;
  }
  return;
}

/** @brief tbc_fn_d405c @ d000:405c (phys 0xD405C, 0xD405C..0xD408D, 50 B) */
void tbc_fn_d405c(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  tbc_call((const void *)tbc_fn_d4045);
  for (iVar1 = *(int *)(uintptr_t)(0xb9c4); -1 < iVar1; iVar1 = iVar1 + -1) {
    if (*(int *)(uintptr_t)(iVar1 * 2 + -0x451a) != 0) {
      tbc_call((const void *)tbc_fn_d4028, *(int *)(uintptr_t)((uint8_t *)&DAT_0000_b980 + iVar1 * 2) << 2);
    }
  }
  return;
}

/** @brief tbc_fn_d408e @ d000:408e (phys 0xD408E, 0xD408E..0xD40C4, 55 B) */
int tbc_fn_d408e(uint16_t param_1)
{
    uint32_t uVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_DS;
  uVar1 = *(uint32_t *)(uintptr_t)((param_1 & 0xfffc) + 0xb9c6);
  return *(int *)(uintptr_t)((int)(uintptr_t)uVar1 + (param_1 & 3) * 10 + 0x2a0a) - *(int *)(uintptr_t)(param_1 * 2 + 0x306);
}

/** @brief tbc_fn_d40c5 @ d000:40c5 (phys 0xD40C5, 0xD40C5..0xD411D, 89 B) */
void tbc_fn_d40c5(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if ((*(uint16_t *)(uintptr_t)(param_1 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)tbc_fn_d408e, param_1);
  }
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d411e @ d000:411e (phys 0xD411E, 0xD411E..0xD4188, 107 B) */
void tbc_fn_d411e(int param_1)
{
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)unaff_DS;
  if ((*(uint16_t *)(uintptr_t)(param_1 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)tbc_fn_d408e, param_1);
  }
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d4189 @ d000:4189 (phys 0xD4189, 0xD4189..0xD41A5, 29 B) */
void tbc_fn_d4189(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d41a6 @ d000:41a6 (phys 0xD41A6, 0xD41A6..0xD41C8, 35 B) */
void tbc_fn_d41a6(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d41c9 @ d000:41c9 (phys 0xD41C9, 0xD41C9..0xD41EF, 39 B) */
void tbc_fn_d41c9(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d41f0 @ d000:41f0 (phys 0xD41F0, 0xD41F0..0xD4216, 39 B) */
void tbc_fn_d41f0(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d4217 @ d000:4217 (phys 0xD4217, 0xD4217..0xD423D, 39 B) */
void tbc_fn_d4217(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d423e @ d000:423e (phys 0xD423E, 0xD423E..0xD426A, 45 B) */
void tbc_fn_d423e(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d426b @ d000:426b (phys 0xD426B, 0xD426B..0xD4291, 38 B) */
void tbc_fn_d426b(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d4292 @ d000:4292 (phys 0xD4292, 0xD4292..0xD42B8, 39 B) */
void tbc_fn_d4292(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d42b9 @ d000:42b9 (phys 0xD42B9, 0xD42B9..0xD42DF, 39 B) */
void tbc_fn_d42b9(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d42e0 @ d000:42e0 (phys 0xD42E0, 0xD42E0..0xD4337, 88 B) */
uint16_t tbc_fn_d42e0(int param_1)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)uVar1;
    (void)uVar2;
    (void)unaff_DS;
  uVar1 = *(uint16_t *)(uintptr_t)(param_1 * 2 + 0x1f6);
  if ((uVar1 & 8) == 0) {
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  if ((uVar1 & 0x20) == 0) {
    if ((uVar1 & 0x10) == 0) {
      if ((uVar1 & 0x100) == 0) {
        uVar2 = 3;
      }
      else {
        uVar2 = 0;
      }
    }
    else {
      uVar2 = 2;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/** @brief tbc_fn_d4338 @ d000:4338 (phys 0xD4338, 0xD4338..0xD435E, 39 B) */
void tbc_fn_d4338(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

/** @brief tbc_fn_d435f @ d000:435f (phys 0xD435F, 0xD435F..0xD4381, 35 B) */
void tbc_fn_d435f(uint16_t param_1)
{
    (void)param_1;
  tbc_call((const void *)tbc_fn_c9eb8, param_1);
  return;
}

