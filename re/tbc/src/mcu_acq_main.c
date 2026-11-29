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
 * MCU A..D & Mainframe Acquisition Shared-Memory Architecture:
 *   The TBC coordinates up to 34 shared waveform memory banks (16 KiB each):
 *     - Bank 0 (0x20000..0x23FFF): Mainframe Acq 1 (ACQM 6809, bays M1/M2 = CH 1/2, 3/4)
 *       dual-port RAM with mailbox at 0x2BA2..0x2C47 (flag 0x2B9E, cmd 0x2BA4, resp 0x2BC8).
 *     - Bank 1 (0x24000..0x27FFF): Mainframe Acq 2 (ACQM2 6809, bays M3/M4 = CH 5/6, 7/8)
 *       dual-port RAM (same mailbox layout).
 *     - Banks 2..33 (0x40000..0xBFFFF): 32 SM-11 MCU A..D banks.
 *   Each bank has a 32-bit-aligned arbiter register pair in PCS4/PCS5 (0x30200..0x302FF):
 *     - Even words (0x30200 Bank 0, 0x30204 Bank 1, 0x30240..0x302BC Banks 2..33):
 *       Writing raises the target Acq/MCU IRQ; reading clears its pending IRQ latch.
 *     - Odd words (0x30202, 0x30206, 0x30242, 0x30282...): read-only active-low
 *       MCU->TBC IRQ status (0xFFFF = idle; bit 0 = Acq 1, bit 1 = Acq 2 in 0x30202;
 *       Bank 1 also mirrors bit 1 in 0x30206). Asserted IRQs raise 80186 INT2.
 *   Gated Strobe Sampling & External Sync:
 *     - Arming STROBE_CTRL (0x3001C) = 0x0403 resets the gated strobe index; strobes
 *       1..4 on 0x30040 write sample midscale 0x8080 into Bank 0/1 word offsets 0x02..0x08.
 *     - EXP port 0x0000 bit 5 (GPSIG) latches INT3 (U760A-5), acknowledged by reading
 *       PCS0+0x1A (0x3001A, DIAG_LEDS_INT3ACK) in ISR_INT3 (CA77:041B).
 *   During startup (CB8BF), the TBC checks the 34-entry presence map passed from Upper
 *   ROM POST, records active bank pointers, and writes the 0xFACE sentinel to offset
 *   +0x2804 of each active shared memory bank.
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
 *        - If a command requests reconfiguration (cmd_flags != 0), restarts the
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

/** @brief acq_init_cfg_c5cc6 @ c000:5cc6 (phys 0xC5CC6, 0xC5CC6..0xC5CCB, 6 B) */
uint16_t acq_init_cfg_c5cc6(void)
{
  return 0x10;
}

/** @brief acq_init_cfg_c5ccc @ c000:5ccc (phys 0xC5CCC, 0xC5CCC..0xC5D98, 205 B) */
int acq_init_cfg_c5ccc(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  for (idx = 0; idx < 0x20; idx = idx + 1) {
    *(uint8_t *)(uintptr_t)(idx + -0x4390) = 0xff;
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
  idx = 1;
  while( true ) {
    if (0x1f < idx) {
      return 0;
    }
    if (*(char *)(uintptr_t)(idx + -0x4390) == -1) break;
    idx = idx + 1;
  }
  return idx;
}

/** @brief acq_init_cfg_c5d99 @ c000:5d99 (phys 0xC5D99, 0xC5D99..0xC5EF1, 345 B) */
int acq_init_cfg_c5d99(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  for (idx = 0; idx < 0x3c; idx = idx + 1) {
    *(uint8_t *)(uintptr_t)(idx + -0x4370) = 0xff;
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
  idx = 1;
  while( true ) {
    if (0x3b < idx) {
      return 0;
    }
    if (*(char *)(uintptr_t)(idx + -0x4370) == -1) break;
    idx = idx + 1;
  }
  return idx;
}

/** @brief oper_subsystem_init @ c000:5ef2 (phys 0xC5EF2, 0xC5EF2..0xC6009, 280 B) */
void oper_subsystem_init(void)
{
    uint8_t * reg_bx = 0;
    int idx = 0;
    uint16_t seg_es = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    (void)reg_bx;
    (void)idx;
    (void)seg_es;
    (void)val;
    (void)val_1;
    (void)seg_ds;
    (void)val_2;
  *(uint16_t *)(uintptr_t)(0xb494) = 0x80;
  val_2 = tbc_call((const void *)crt_seg_to_phys20_lower, 0xa7ca,seg_ds);
  *(uint16_t *)(uintptr_t)(0xa7c4) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0xa7c6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  *(uint16_t *)(uintptr_t)(0xc0c) = 0x32a;
  *(uint16_t *)(uintptr_t)(0xc0e) = 0xcc3f;
  tbc_call((const void *)acq_acq_sweep_c688a, 0xb8d4,seg_ds);
  for (idx = 0; idx < 2; idx = idx + 1) {
    *(char *)(uintptr_t)(idx + -0x5848) = '\r' - (char)idx;
  }
  for (idx = 0; idx < 0xe; idx = idx + 1) {
    *(uint8_t *)(uintptr_t)(idx + -0x4b6a) = 1;
  }
  tbc_call((const void *)exec_ipc_init_table_impl);
  val = 0xc5cc;
  idx = tbc_call((const void *)acq_init_cfg_c5ccc);
  if (idx != 0) {
    val = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc5cc);
  }
  for (idx = 1; idx < 0x20; idx = idx + 1) {
    val_1 = val;
    if (0x23 < *(uint8_t *)(uintptr_t)(idx + -0x4390)) {
      val_1 = 0xca77;
      tbc_call((const void *)oper_isr_handler_ca8be, val);
    }
    val = val_1;
  }
  idx = tbc_call((const void *)acq_init_cfg_c5d99);
  if (idx != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc5cc);
  }
  idx = tbc_call((const void *)rtos_int1f_wrapper_c189e, 0x1900);
  if (idx != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc189);
  }
  tbc_call((const void *)acq_mcu_bank_c62ac, 0);
  *reg_bx = 2;
  *(uint16_t *)(uintptr_t)(0xb3fc) = 3;
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 0x40;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  tbc_call((const void *)acq_mcu_bank_d1777);
  tbc_call((const void *)tb_cal_state_c457b);
  val = tbc_call((const void *)acq_init_cfg_c6042);
  *(uint16_t *)(uintptr_t)(0xb6b0) = val;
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

/** @brief acq_init_cfg_c600a @ c000:600a (phys 0xC600A, 0xC600A..0xC6041, 56 B) */
void acq_init_cfg_c600a(uint16_t arg0,uint16_t arg1,int arg2,uint16_t arg3)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)seg_ds;
  if (arg2 != 3) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  tbc_call((const void *)acq_acq_sweep_c68a3, 0xa816,seg_ds);
  *(uint16_t *)(uintptr_t)(0xa812) = arg3;
  *(int *)(uintptr_t)(0xa814) = arg2;
  return;
}

/** @brief acq_init_cfg_c6042 @ c000:6042 (phys 0xC6042, 0xC6042..0xC6072, 49 B) */
uint16_t acq_init_cfg_c6042(void)
{
  return 0x9f40;
}

/** @brief oper_hw_shadow_init @ c000:6073 (phys 0xC6073, 0xC6073..0xC6118, 166 B) */
void oper_hw_shadow_init(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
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
  tbc_call((const void *)crt_memcpy_far, 0xb45a,seg_ds,0xb476,seg_ds,0x1c);
  tbc_call((const void *)ipc_trig_cfg_cd529);
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7040) = 0xffec;
  return;
}

/** @brief acq_init_cfg_c611a @ c000:611a (phys 0xC611A, 0xC611A..0xC62AB, 402 B) */
void acq_init_cfg_c611a(uint16_t arg0,uint16_t arg1,int arg2,int arg3)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)word_ptr;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)val_1;
    (void)seg_ds;
    (void)val_2;
  tbc_call((const void *)exec_ipc_tx_wait_complete);
  *(uint16_t *)(uintptr_t)(0xf0) = 1;
  val_2 = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  idx_1 = (int)(uintptr_t)val_2;
  if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x400) == 0) {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xcb70);
    do {
    } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x400) == 0);
  }
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 8) = arg3 + -1;
  if (*(char *)(uintptr_t)(0xa81e) == '\0') {
    val_2 = tbc_call((const void *)crt_seg_to_phys20_lower, idx_1 + 4,val);
    word_ptr = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x182);
    *word_ptr = (int)(uintptr_t)val_2;
    ((uint16_t *)(uintptr_t)(word_ptr))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x182) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x182);
    *(uint16_t *)(uintptr_t)(idx + 4) = 0xc002;
    *(uint16_t *)(uintptr_t)(idx + 6) = 3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) = arg1 | (1 - arg2) * 0x80;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 10) = 0xb787;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x142) = *(uint16_t *)(uintptr_t)(idx_1 + 2);
  }
  else {
    if (*(char *)(uintptr_t)(0xf2) == -1) {
      *(uint8_t *)(uintptr_t)(0xf2) = (uint8_t)arg1;
      *(uint16_t *)(uintptr_t)(0xa81c) = 0;
    }
    else if (*(char *)(uintptr_t)(0xf3) == -1) {
      if ((int)*(char *)(uintptr_t)(0xf2) == arg1) {
        *(uint16_t *)(uintptr_t)(0xa81c) = 0;
      }
      else {
        *(uint8_t *)(uintptr_t)(0xf3) = (uint8_t)arg1;
        *(uint16_t *)(uintptr_t)(0xa81c) = 1;
      }
    }
    else {
      *(int *)(uintptr_t)(0xa81c) = 1 - *(int *)(uintptr_t)(0xa81c);
    }
    val_2 = tbc_call((const void *)crt_seg_to_phys20_lower, (int)*(uint32_t *)(uintptr_t)(0xb8f8) + (*(int *)(uintptr_t)(0xa81c) * 0x400 + 0x401) * 2 + 2,
                          (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0xb8f8) >> 0x10));
    word_ptr = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x182);
    *word_ptr = (int)(uintptr_t)val_2;
    ((uint16_t *)(uintptr_t)(word_ptr))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x182) >> 0x10);
    idx_1 = (int)*(uint32_t *)(uintptr_t)(0x182);
    *(uint16_t *)(uintptr_t)(idx_1 + 4) = 0x8002;
    *(uint16_t *)(uintptr_t)(idx_1 + 6) = 3;
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) = (int)*(char *)(uintptr_t)(*(int *)(uintptr_t)(0xa81c) + 0xf2);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 10) = 0xb787;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13e) =
         *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0xa81c) * 0x400 + 0x400) * 2 + (int)*(uint32_t *)(uintptr_t)(0xb8f8) + 2);
  }
  return;
}

/** @brief acq_mcu_bank_c62ac @ c000:62ac (phys 0xC62AC, 0xC62AC..0xC6344, 153 B) */
uint32_t acq_mcu_bank_c62ac(uint16_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)seg_ds;
  val = *(uint16_t *)(uintptr_t)(0xb6a4);
  if (val < arg0) {
    val = tbc_call((const void *)oper_isr_handler_ca8be);
  }
  if (arg0 < 0x20) {
    if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
      idx = (int)*(uint32_t *)(uintptr_t)(0xb8ea);
    }
    else {
      idx = (int)*(uint32_t *)(uintptr_t)(0xb8ea);
    }
  }
  else {
    arg0 = arg0 - 0x20;
    if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
      idx = (arg0 & 0xf) * 100;
      val = (uint16_t)*(uint32_t *)(uintptr_t)((arg0 >> 4) * 4 + -0x4708);
    }
    else {
      idx = (arg0 & 0xf) * 100;
      val = (uint16_t)*(uint32_t *)(uintptr_t)((arg0 >> 4) * 4 + -0x4708);
    }
  }
  return CONCAT22(idx,val);
}

/** @brief acq_init_cfg_c6345 @ c000:6345 (phys 0xC6345, 0xC6345..0xC6364, 32 B) */
void acq_init_cfg_c6345(int arg0)
{
    (void)arg0;
  if (arg0 != -1) {
    tbc_call((const void *)acq_mcu_bank_c62ac, arg0);
  }
  return;
}

/** @brief acq_init_cfg_c6366 @ c000:6366 (phys 0xC6366, 0xC6366..0xC63F8, 147 B) */
void acq_init_cfg_c6366(void)
{
    uint8_t flag = 0;
    int idx = 0;
    uint16_t val = 0;
    int reg_bx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t frame_buf [68] = {0};
    uint16_t slot_1 = 0;
    int slot = 0;
    (void)flag;
    (void)idx;
    (void)val;
    (void)reg_bx;
    (void)idx_1;
    (void)idx_2;
    (void)seg_es;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_buf;
    (void)slot_1;
    (void)slot;
  flag = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x63f0);
  *(uint16_t *)(uintptr_t)(0xa7b0) = (uint16_t)(uintptr_t)flag;
  if (flag != 0) {
    idx = *(int *)(uintptr_t)(0xa7aa) + *(int *)(uintptr_t)(0xa7b0);
    slot = -1;
    for (idx_1 = *(int *)(uintptr_t)(0xa7aa); idx_2 = slot, idx_1 < idx; idx_1 = idx_1 + 1) {
      tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x792c));
      slot = slot + 1;
      val = (uint16_t)*(uint8_t *)(uintptr_t)(reg_bx + 2);
      frame_buf[slot] = val;
      slot_1 = val;
      tbc_call((const void *)acq_mcu_sync_d3f4b, val);
    }
    for (; -1 < idx_2; idx_2 = idx_2 + -1) {
      tbc_call((const void *)acq_acq_sweep_c9e33, frame_buf[idx_2]);
    }
  }
  return;
}

/** @brief acq_channel_sweep_loop_impl @ c000:63f9 (phys 0xC63F9, 0xC63F9..0xC664E, 597 B) */
int acq_channel_sweep_loop_impl(void)
{
    char ch = 0;
    uint8_t flag = 0;
    bool flag_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t reg_bx = 0;
    int idx_2 = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_2 = 0;
    int tmp_var = 0;
    int slot = 0;
    int slot_1 = 0;
    (void)ch;
    (void)flag;
    (void)flag_1;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)reg_bx;
    (void)idx_2;
    (void)seg_es;
    (void)seg_ds;
    (void)slot_2;
    (void)tmp_var;
    (void)slot;
    (void)slot_1;
  idx = *(int *)(uintptr_t)(0xa7aa) + *(int *)(uintptr_t)(0xa7b0);
  if (*(int *)(uintptr_t)(0xa7b0) < 5) {
    flag_1 = false;
  }
  else {
    val = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xb402) * 2 + -0x4bfc) >> 9;
    if ((int)(uintptr_t)(*(int *)(uintptr_t)(0xa7b0) * val) < 0x3d) {
      flag_1 = false;
    }
    else {
      flag_1 = true;
      tmp_var = (int)(uintptr_t)(0x1e / (uint32_t)(uintptr_t)(long)(int)(uintptr_t)val);
      slot = tmp_var;
    }
  }
  *(uint16_t *)(uintptr_t)(0x63ee) = 1;
  tbc_call((const void *)rtos_int1f_wrapper_c1817, 3);
  if ((*(int *)(uintptr_t)(0xa828) == 0) || (slot_1 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1), slot_1 == 0)) {
    for (idx_2 = *(int *)(uintptr_t)(0xa7aa); idx_2 < idx; idx_2 = idx_2 + 1) {
      tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx_2 * 2 + -0x792c));
      flag = *(uint8_t *)(uintptr_t)(reg_bx + 1);
      slot_2 = (uint16_t)(uintptr_t)flag;
      if (flag == 0xfe) {
        tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
lbl_1:
        slot_2 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7ba) + -0x5848);
        slot_1 = tbc_call((const void *)acq_ipc_ring_c665c, slot_2);
        if (slot_1 != 0) goto lbl;
        ch = '\x01';
        *(int *)(uintptr_t)(0xa7ba) = *(int *)(uintptr_t)(0xa7ba) + 1;
        if (*(int *)(uintptr_t)(0xa7ba) == 2) {
          *(uint16_t *)(uintptr_t)(0xa7ba) = 0;
        }
lbl_2:
        tbc_call((const void *)acq_init_cfg_c611a, *(uint8_t *)(uintptr_t)(reg_bx + 2));
        tbc_call((const void *)crt_lower_rtos_call_c0f29, 2);
        tbc_call((const void *)rtos_int1f_wrapper_c199d, 2);
        val = reg_bx;
        if (ch != '\0') {
          *(uint8_t *)(uintptr_t)(slot_2 + 0xb496) = 0;
          val = idx_2 * 2;
          tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
        }
      }
      else {
        if (flag == 0xff) goto lbl_1;
        if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
          tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
        }
        if (*(char *)(uintptr_t)(0xa7b7) != '\0') {
          ch = *(char *)(uintptr_t)(reg_bx + 8);
          if ((ch == '\0') || (slot_1 = tbc_call((const void *)acq_ipc_ring_c665c, slot_2), slot_1 == 0))
          goto lbl_2;
          goto lbl;
        }
        ch = *(char *)(uintptr_t)(reg_bx + 8);
        if ((ch == '\0') || (val = slot_2, *(char *)(uintptr_t)(slot_2 + 0xb496) != '\0'))
        goto lbl_2;
      }
      if (((flag_1) && (tmp_var = tmp_var + -1, tmp_var < 1)) &&
         (idx_1 = tbc_call((const void *)rtos_int1f_wrapper_c1a20, 4), idx_1 == 1)) {
        tmp_var = slot;
        tbc_call((const void *)rtos_int1f_wrapper_c199d, 4);
        tbc_call((const void *)rtos_int1f_wrapper_c1817, 3);
      }
      reg_bx = val;
    }
    tbc_call((const void *)acq_task_service_ca6cd);
    *(uint16_t *)(uintptr_t)(0x63ee) = 0;
    if ((*(int *)(uintptr_t)(0xa828) == 0) || (slot_1 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1), slot_1 == 0)) {
      *(int *)(uintptr_t)(0xa7aa) = idx;
      slot_1 = 0;
    }
  }
  else {
lbl:
    tbc_call((const void *)acq_task_service_ca6cd);
    *(uint16_t *)(uintptr_t)(0x63ee) = 0;
  }
  return slot_1;
}

/** @brief acq_acq_sweep_c664f @ c000:664f (phys 0xC664F, 0xC664F..0xC665B, 13 B) */
void acq_acq_sweep_c664f(void)
{
  tbc_call((const void *)rtos_int1f_wrapper_c1817, 2);
  return;
}

/** @brief acq_ipc_ring_c665c @ c000:665c (phys 0xC665C, 0xC665C..0xC66C1, 102 B) */
int acq_ipc_ring_c665c(int arg0,uint16_t *arg1,uint16_t arg2)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
  idx_1 = 0;
  while( true ) {
    while( true ) {
      if (*(char *)(uintptr_t)(arg0 + -0x4b6a) != '\0') {
        return 0;
      }
      if (*(int *)(uintptr_t)(0xa828) == 0) break;
      idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1);
      if (idx != 0) {
        tbc_call((const void *)acq_task_service_ca6cd);
        return idx;
      }
    }
    if (*(int *)(uintptr_t)(0xec) == 0) break;
    idx_1 = idx_1 + 1;
    if (idx_1 == 3000) {
      idx_1 = 0;
      tbc_call((const void *)acq_task_service_ca6cd);
      *arg1 = arg2;
      tbc_call((const void *)rtos_int1f_wrapper_c1817, 3);
    }
  }
  return 0;
}

/** @brief acq_ipc_ring_c66c2 @ c000:66c2 (phys 0xC66C2, 0xC66C2..0xC681F, 350 B) */
int acq_ipc_ring_c66c2(void)
{
    uint8_t flag = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t reg_bx = 0;
    int idx_2 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)flag;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)reg_bx;
    (void)idx_2;
    (void)val_1;
    (void)seg_ds;
    (void)slot;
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
    idx = *(int *)(uintptr_t)(0xa7aa) + *(int *)(uintptr_t)(0xa7b0);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x15e) >> 0x10);
    slot = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e);
    if (*(int *)(uintptr_t)(0x63ec) != 0) {
      slot = slot >> 3;
    }
    if (2 < slot) {
      for (idx_2 = *(int *)(uintptr_t)(0xa7aa); idx_2 < idx; idx_2 = idx_2 + 1) {
        if (*(int *)(uintptr_t)(0xb22a) != -1) {
          return 0;
        }
        tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx_2 * 2 + -0x792c));
        flag = *(uint8_t *)(uintptr_t)(reg_bx + 1);
        val = (uint16_t)(uintptr_t)flag;
        if (flag == 0xfe) {
          tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
        }
        else if ((flag != 0xff) &&
                ((*(char *)(uintptr_t)(reg_bx + 8) == '\0' || (*(char *)(uintptr_t)(val + 0xb496) != '\0')))) {
          tbc_call((const void *)acq_init_cfg_c611a, *(uint8_t *)(uintptr_t)(reg_bx + 2));
          do {
            idx_1 = tbc_call((const void *)rtos_int1f_wrapper_c1a20, 2);
          } while (idx_1 != 1);
          tbc_call((const void *)rtos_int1f_wrapper_c199d, 2);
        }
        if ((*(int *)(uintptr_t)(0xa828) != 0) && (idx_1 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1), idx_1 != 0)) {
          return idx_1;
        }
        reg_bx = val;
      }
    }
  }
  return 0;
}

/** @brief crt_seg_to_phys20_lower @ c000:6820 (phys 0xC6820, 0xC6820..0xC684D, 46 B) */
void crt_seg_to_phys20_lower(void)
{
    uint32_t val = 0;
    (void)val;
  val = tbc_call((const void *)crt_lower_math32_c0dea, 4,0);
  tbc_call((const void *)crt_lower_str_mem_c0cd3, val);
  return;
}

/** @brief acq_acq_sweep_c684e @ c000:684e (phys 0xC684E, 0xC684E..0xC686C, 31 B) */
void acq_acq_sweep_c684e(uint16_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) & ~arg0;
  return;
}

/** @brief acq_acq_sweep_c686d @ c000:686d (phys 0xC686D, 0xC686D..0xC6889, 29 B) */
void acq_acq_sweep_c686d(uint16_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x156) + 0x28) | arg0;
  return;
}

/** @brief acq_acq_sweep_c688a @ c000:688a (phys 0xC688A, 0xC688A..0xC68A2, 25 B) */
void acq_acq_sweep_c688a(uint16_t *arg0,uint16_t arg1,int arg2)
{
    uint16_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)word_ptr_1;
  word_ptr_1 = (uint16_t *)(uintptr_t)(arg0);
  for (; arg2 != 0; arg2 = arg2 + -1) {
    word_ptr = word_ptr_1;
    word_ptr_1 = word_ptr_1 + 1;
    *word_ptr = arg1;
  }
  return;
}

/** @brief acq_acq_sweep_c68a3 @ c000:68a3 (phys 0xC68A3, 0xC68A3..0xC68C1, 31 B) */
void acq_acq_sweep_c68a3(uint16_t *arg0,uint16_t *arg1,int arg2)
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
  word_ptr_2 = (uint16_t *)(uintptr_t)(arg1);
  word_ptr_3 = (uint16_t *)(uintptr_t)(arg0);
  for (; arg2 != 0; arg2 = arg2 + -1) {
    word_ptr_1 = word_ptr_3;
    word_ptr_3 = word_ptr_3 + 1;
    word_ptr = word_ptr_2;
    word_ptr_2 = word_ptr_2 + 1;
    *word_ptr_1 = *word_ptr;
  }
  return;
}

/** @brief acq_acq_sweep_c68c2 @ c000:68c2 (phys 0xC68C2, 0xC68C2..0xC6A03, 322 B) */
void acq_acq_sweep_c68c2(uint8_t *arg0,uint16_t arg1,uint16_t *arg2,uint16_t *arg3,uint16_t *arg4)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint16_t * word_ptr_6 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint8_t * byte_ptr = 0;
    uint16_t * word_ptr_7 = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t * word_ptr_2 = 0;
    uint16_t * word_ptr_3 = 0;
    uint16_t * word_ptr_4 = 0;
    uint16_t val = 0;
    uint16_t * word_ptr_5 = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)word_ptr;
    (void)idx;
    (void)val_2;
    (void)word_ptr_6;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)byte_ptr;
    (void)word_ptr_7;
    (void)word_ptr_1;
    (void)word_ptr_2;
    (void)word_ptr_3;
    (void)word_ptr_4;
    (void)val;
    (void)word_ptr_5;
    (void)val_1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg4 >> 0x10);
  word_ptr_1 = (uint16_t *)(uintptr_t)(arg4);
  word_ptr_6 = word_ptr_1;
  for (idx = 0x100; idx != 0; idx = idx + -1) {
    word_ptr = word_ptr_6;
    word_ptr_6 = word_ptr_6 + 1;
    *word_ptr = 0;
  }
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  byte_ptr = (uint8_t *)(uintptr_t)(arg0);
  val_2 = arg1 >> 3;
  do {
    word_ptr_1[*byte_ptr] = word_ptr_1[*byte_ptr] + 1;
    word_ptr_1[byte_ptr[2]] = word_ptr_1[byte_ptr[2]] + 1;
    word_ptr_1[byte_ptr[4]] = word_ptr_1[byte_ptr[4]] + 1;
    word_ptr_1[byte_ptr[6]] = word_ptr_1[byte_ptr[6]] + 1;
    word_ptr_1[byte_ptr[8]] = word_ptr_1[byte_ptr[8]] + 1;
    word_ptr_1[byte_ptr[10]] = word_ptr_1[byte_ptr[10]] + 1;
    word_ptr_1[byte_ptr[0xc]] = word_ptr_1[byte_ptr[0xc]] + 1;
    word_ptr_1[byte_ptr[0xe]] = word_ptr_1[byte_ptr[0xe]] + 1;
    byte_ptr = byte_ptr + 0x10;
    val_2 = val_2 - 1;
  } while (val_2 != 0);
  idx = 0x100;
  word_ptr_6 = word_ptr_1;
  do {
    if (idx == 0) break;
    idx = idx + -1;
    word_ptr = word_ptr_6;
    word_ptr_6 = word_ptr_6 + 1;
  } while (*word_ptr == 0);
  word_ptr_2 = word_ptr_6 + -1;
  word_ptr_7 = word_ptr_1 + 0xff;
  idx = 0x100;
  do {
    if (idx == 0) break;
    idx = idx + -1;
    word_ptr = word_ptr_7;
    word_ptr_7 = word_ptr_7 + -1;
  } while (*word_ptr == 0);
  word_ptr_3 = word_ptr_7 + 1;
  word_ptr_4 = (uint16_t *)(uintptr_t)(((uint16_t)(uintptr_t)word_ptr_3 >> 1) + ((uint16_t)(uintptr_t)word_ptr_2 >> 1));
  val_2 = 1;
  if ((((word_ptr_3 != word_ptr_2) && (val_2 = 2, *word_ptr_4 != 0)) && (word_ptr_3 != word_ptr_4)) &&
     (word_ptr_2 != word_ptr_4)) {
    val_2 = 3;
  }
  val_4 = *word_ptr_3;
  word_ptr_5 = word_ptr_7;
  while (val_3 = val_4, val_4 = val_3, word_ptr_4 < word_ptr_7) {
    while( true ) {
      word_ptr = word_ptr_7;
      word_ptr_7 = word_ptr_7 + -1;
      val_3 = *word_ptr;
      if ((val_3 == 0) || (val_2 = val_2 + 1, val_3 <= val_4)) break;
      val_4 = val_3;
      word_ptr_5 = word_ptr_7;
      if (word_ptr_7 <= word_ptr_4) goto lbl;
    }
  }
lbl:
  val_4 = *word_ptr_2;
  word_ptr_7 = word_ptr_6;
  while (val_5 = val_4, val_4 = val_5, word_ptr_6 < word_ptr_4) {
    while( true ) {
      word_ptr = word_ptr_6;
      word_ptr_6 = word_ptr_6 + 1;
      val_5 = *word_ptr;
      if ((val_5 == 0) || (val_2 = val_2 + 1, val_5 <= val_4)) break;
      val_4 = val_5;
      word_ptr_7 = word_ptr_6;
      if (word_ptr_4 <= word_ptr_6) goto lbl_1;
    }
  }
lbl_1:
  val_2 = arg1 / val_2 << 1;
  word_ptr_6 = word_ptr_7 + -1;
  if (val_5 < val_2) {
    word_ptr_6 = word_ptr_2;
  }
  *arg2 = (uint16_t)(uintptr_t)((int)(uintptr_t)word_ptr_6 - (int)(uintptr_t)word_ptr_1) >> 1;
  word_ptr_6 = word_ptr_5 + 1;
  if (val_3 < val_2) {
    word_ptr_6 = word_ptr_3;
  }
  *arg3 = (uint16_t)(uintptr_t)((int)(uintptr_t)word_ptr_6 - (int)(uintptr_t)word_ptr_1) >> 1;
  return;
}

/** @brief acq_acq_sweep_c6a04 @ c000:6a04 (phys 0xC6A04, 0xC6A04..0xC6ACF, 204 B) */
uint16_t acq_acq_sweep_c6a04(uint8_t *arg0,uint16_t arg1,uint16_t *arg2)
{
    uint16_t * word_ptr = 0;
    uint16_t val_2 = 0;
    uint16_t * word_ptr_1 = 0;
    int idx = 0;
    uint16_t val_3 = 0;
    uint16_t * word_ptr_2 = 0;
    uint8_t * byte_ptr = 0;
    uint16_t * word_ptr_3 = 0;
    uint16_t * word_ptr_4 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)val_2;
    (void)word_ptr_1;
    (void)idx;
    (void)val_3;
    (void)word_ptr_2;
    (void)byte_ptr;
    (void)word_ptr_3;
    (void)word_ptr_4;
    (void)val;
    (void)val_1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  word_ptr_4 = (uint16_t *)(uintptr_t)(arg2);
  word_ptr_3 = word_ptr_4;
  for (idx = 0x100; idx != 0; idx = idx + -1) {
    word_ptr_1 = word_ptr_3;
    word_ptr_3 = word_ptr_3 + 1;
    *word_ptr_1 = 0;
  }
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  byte_ptr = (uint8_t *)(uintptr_t)(arg0);
  arg1 = arg1 >> 3;
  do {
    word_ptr_4[*byte_ptr] = word_ptr_4[*byte_ptr] + 1;
    word_ptr_4[byte_ptr[2]] = word_ptr_4[byte_ptr[2]] + 1;
    word_ptr_4[byte_ptr[4]] = word_ptr_4[byte_ptr[4]] + 1;
    word_ptr_4[byte_ptr[6]] = word_ptr_4[byte_ptr[6]] + 1;
    word_ptr_4[byte_ptr[8]] = word_ptr_4[byte_ptr[8]] + 1;
    word_ptr_4[byte_ptr[10]] = word_ptr_4[byte_ptr[10]] + 1;
    word_ptr_4[byte_ptr[0xc]] = word_ptr_4[byte_ptr[0xc]] + 1;
    word_ptr_4[byte_ptr[0xe]] = word_ptr_4[byte_ptr[0xe]] + 1;
    byte_ptr = byte_ptr + 0x10;
    arg1 = arg1 - 1;
  } while (arg1 != 0);
  idx = 0x40;
  word_ptr_2 = (uint16_t *)(uintptr_t)(0x2);
  val_3 = 0;
  word_ptr_3 = word_ptr_4;
  do {
    if (val_3 < *word_ptr_3) {
      val_3 = *word_ptr_3;
      word_ptr_2 = word_ptr_3 + 1;
    }
    val_2 = word_ptr_3[1];
    if (val_3 < val_2) {
      val_3 = val_2;
      word_ptr_2 = word_ptr_3 + 2;
    }
    word_ptr = word_ptr_3 + 3;
    val_2 = word_ptr_3[2];
    if (val_3 < val_2) {
      val_3 = val_2;
      word_ptr_2 = word_ptr;
    }
    word_ptr_3 = word_ptr_3 + 4;
    val_2 = *word_ptr;
    if (val_3 < val_2) {
      val_3 = val_2;
      word_ptr_2 = word_ptr_3;
    }
    idx = idx + -1;
  } while (idx != 0);
  return (uint16_t)(uintptr_t)((int)(uintptr_t)word_ptr_2 + (-2 - (int)(uintptr_t)word_ptr_4)) >> 1;
}

/** @brief acq_acq_sweep_c6ad0 @ c000:6ad0 (phys 0xC6AD0, 0xC6AD0..0xC6B40, 113 B) */
uint16_t acq_acq_sweep_c6ad0(uint8_t *arg0,int arg1,int arg2,uint16_t *arg3)
{
    uint8_t flag = 0;
    uint8_t flag_1 = 0;
    uint8_t flag_2 = 0;
    uint8_t flag_3 = 0;
    int idx = 0;
    uint16_t val = 0;
    uint8_t * byte_ptr = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)flag;
    (void)flag_1;
    (void)flag_2;
    (void)flag_3;
    (void)idx;
    (void)val;
    (void)byte_ptr;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  byte_ptr = (uint8_t *)(uintptr_t)(arg0);
  idx = 1 << ((char)arg1 - 2U & 0x1f);
  val = 0;
  while( true ) {
    flag_3 = *byte_ptr;
    if ((flag_3 == 0) || (flag_3 == 0xff)) {
      return 1;
    }
    flag = byte_ptr[2];
    if (flag == 0) {
      return 1;
    }
    if (flag == 0xff) {
      return 1;
    }
    flag_1 = byte_ptr[4];
    if (flag_1 == 0) {
      return 1;
    }
    if (flag_1 == 0xff) {
      return 1;
    }
    flag_2 = byte_ptr[6];
    if (flag_2 == 0) {
      return 1;
    }
    if (flag_2 == 0xff) break;
    val = val + flag_3 + (uint16_t)(uintptr_t)flag + (uint16_t)(uintptr_t)flag_1 + (uint16_t)(uintptr_t)flag_2;
    byte_ptr = byte_ptr + 8;
    idx = idx + -1;
    if (idx == 0) {
      flag_3 = (uint8_t)(arg1 - arg2);
      if (arg1 - arg2 < 0) {
        val = val << (-flag_3 & 0x1f);
      }
      else {
        val = val >> (flag_3 & 0x1f);
      }
      *arg3 = val;
      return 0;
    }
  }
  return 1;
}

/** @brief acq_acq_sweep_c6b41 @ c000:6b41 (phys 0xC6B41, 0xC6B41..0xC6B9A, 90 B) */
uint32_t acq_acq_sweep_c6b41(uint8_t *arg0,uint16_t arg1,uint16_t *arg2,uint16_t arg3,int arg4, int arg5,uint16_t arg6,uint16_t arg7,int arg8)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    bool flag = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)arg7;
    (void)arg8;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)val_2;
    (void)flag;
  do {
    val_1 = ((uint16_t)(uintptr_t)arg0[arg5 * 2] - (uint16_t)*arg0) * 0x40;
    arg0 = arg0 + 2;
    flag = CARRY2(arg6,val_1);
    arg6 = arg6 + val_1;
    arg7 = arg7 + ((int)(uintptr_t)val_1 >> 0xf) + (uint16_t)(uintptr_t)flag;
    val_1 = arg6;
    idx = arg4;
    val_2 = arg7;
    do {
      val = val_2 & 1;
      val_2 = (int)(uintptr_t)val_2 >> 1;
      val_1 = val_1 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
      idx = idx + -1;
    } while (idx != 0);
    *arg2 = val_1;
    arg2 = arg2 + 1;
    arg8 = arg8 + -1;
  } while (arg8 != 0);
  return CONCAT22(arg7,arg6);
}

/** @brief acq_acq_sweep_c6b9b @ c000:6b9b (phys 0xC6B9B, 0xC6B9B..0xC6BED, 83 B) */
uint32_t acq_acq_sweep_c6b9b(int *arg0,uint16_t arg1,uint16_t *arg2,uint16_t arg3,int arg4, int arg5,uint16_t arg6,uint16_t arg7,int arg8)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    bool flag = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)arg7;
    (void)arg8;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)val_2;
    (void)flag;
  do {
    val_1 = arg0[arg5] - *arg0;
    arg0 = arg0 + 1;
    flag = CARRY2(arg6,val_1);
    arg6 = arg6 + val_1;
    arg7 = arg7 + ((int)(uintptr_t)val_1 >> 0xf) + (uint16_t)(uintptr_t)flag;
    val_1 = arg6;
    idx = arg4;
    val_2 = arg7;
    do {
      val = val_2 & 1;
      val_2 = (int)(uintptr_t)val_2 >> 1;
      val_1 = val_1 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
      idx = idx + -1;
    } while (idx != 0);
    *arg2 = val_1;
    arg2 = arg2 + 1;
    arg8 = arg8 + -1;
  } while (arg8 != 0);
  return CONCAT22(arg7,arg6);
}

/** @brief acq_acq_sweep_c6bee @ c000:6bee (phys 0xC6BEE, 0xC6BEE..0xC6CB8, 203 B) */
void acq_acq_sweep_c6bee(int arg0,uint8_t *arg1,uint16_t arg2,int arg3,uint16_t arg4, uint16_t arg5)
{
    uint16_t val = 0;
    uint8_t * byte_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t seg_cs = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)val;
    (void)byte_ptr;
    (void)val_1;
    (void)seg_cs;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  byte_ptr = (uint8_t *)(uintptr_t)(arg1);
  if (arg2 == *arg1) {
    *(uint16_t *)(uintptr_t)(byte_ptr + 0x4a) = arg4;
    *(uint16_t *)(uintptr_t)(byte_ptr + 0x4c) = arg5;
    if ((byte_ptr[0x26] != 0) && (arg3 == 0)) {
      *(uint16_t *)(uintptr_t)(byte_ptr + 0x34) = arg4;
      *(uint16_t *)(uintptr_t)(byte_ptr + 0x36) = arg5;
      tbc_call((const void *)ipc_chan_mask_ce382, byte_ptr,val_1);
      if (arg0 == *(int *)(uintptr_t)(byte_ptr + 0x3e)) {
        *(uint16_t *)(uintptr_t)(byte_ptr + 0x40) = arg4;
        *(uint16_t *)(uintptr_t)(byte_ptr + 0x42) = arg5;
        tbc_call((const void *)ipc_chan_mask_ce355, byte_ptr,val_1);
      }
    }
  }
  else {
    if (arg2 == 0) {
      seg_cs = 0xca77;
      tbc_call((const void *)oper_isr_handler_ca8be);
    }
    if ((byte_ptr[9] == 0) || (byte_ptr[0x14] != 0)) {
      tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
    }
    *(uint16_t *)(uintptr_t)(byte_ptr + 0x16) = arg4;
    *(uint16_t *)(uintptr_t)(byte_ptr + 0x18) = arg5;
    val = tbc_call((const void *)acq_task_service_cabe9, *(uint16_t *)(uintptr_t)(byte_ptr + 0x1c));
    *(uint16_t *)(uintptr_t)(byte_ptr + 0x1a) = val;
  }
  return;
}

/** @brief acq_acq_sweep_c6cba @ c000:6cba (phys 0xC6CBA, 0xC6CBA..0xC6D2A, 113 B) */
void acq_acq_sweep_c6cba(uint32_t arg0)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    bool flag = 0;
    bool flag_1 = 0;
    uint8_t tmp_var [2] = {0};
    uint16_t slot_2 = 0;
    uint16_t slot_3 = 0;
    int slot_1 = 0;
    int slot = 0;
    (void)arg0;
    (void)val;
    (void)seg_ss;
    (void)flag;
    (void)flag_1;
    (void)tmp_var;
    (void)slot_2;
    (void)slot_3;
    (void)slot_1;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_acq_sweep_c724b, tmp_var,seg_ss);
  slot_1 = slot_2 + 0x50;
  flag = CARRY2(slot_3,(uint16_t)(uintptr_t)(0xffaf < slot_2));
  slot = slot_3 + (0xffaf < slot_2);
  flag_1 = slot == 0;
  tbc_call((const void *)crt_lower_math32_c0e2b, 0x1dce,0);
  if (!flag && !flag_1) {
    slot_1 = 0x1dce;
    slot = 0;
  }
  *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 6) = slot_1;
  *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 8) = slot;
  return;
}

/** @brief acq_acq_sweep_c6d2b @ c000:6d2b (phys 0xC6D2B, 0xC6D2B..0xC6F85, 603 B) */
void acq_acq_sweep_c6d2b(uint32_t arg0)
{
    uint16_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var_2 = 0;
    uint16_t slot_3 = 0;
    int slot = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint8_t tmp_var [6] = {0};
    uint8_t tmp_var_3 [12] = {0};
    (void)arg0;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var_2;
    (void)slot_3;
    (void)slot;
    (void)tmp_var_1;
    (void)slot_2;
    (void)slot_1;
    (void)tmp_var;
    (void)tmp_var_3;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_acq_sweep_c740e, tmp_var_3,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c743b, tmp_var,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c724b, &tmp_var_2,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c72b7, &tmp_var_2,seg_ss);
  if ((slot < 0) || (idx = tbc_call((const void *)acq_acq_sweep_c721a, tmp_var_2,slot_3,slot), idx < 0)) {
    *(uint16_t *)(uintptr_t)(idx_1 + 10) = *(uint16_t *)(uintptr_t)(0xb43c);
    val = *(uint16_t *)(uintptr_t)(0xb440);
    *(uint16_t *)(uintptr_t)(idx_1 + 0xc) = *(uint16_t *)(uintptr_t)(0xb43e);
    *(uint16_t *)(uintptr_t)(idx_1 + 0xe) = val;
    if (-1 < *(int *)(uintptr_t)(idx_1 + 0x20)) {
      *(uint16_t *)(uintptr_t)(idx_1 + 0x20) = 0;
    }
  }
  else {
    tbc_call((const void *)acq_acq_sweep_c724b, &tmp_var_1,seg_ss);
    tbc_call((const void *)acq_acq_sweep_c72b7, &tmp_var_1,seg_ss);
    idx = tbc_call((const void *)acq_acq_sweep_c721a, tmp_var_2,slot_3,slot);
    if (idx < 1) {
      *(uint16_t *)(uintptr_t)(idx_1 + 10) = tmp_var_2;
      *(uint16_t *)(uintptr_t)(idx_1 + 0xc) = slot_3;
      *(int *)(uintptr_t)(idx_1 + 0xe) = slot;
    }
    else {
      *(uint16_t *)(uintptr_t)(idx_1 + 10) = tmp_var_1;
      *(uint16_t *)(uintptr_t)(idx_1 + 0xc) = slot_2;
      *(uint16_t *)(uintptr_t)(idx_1 + 0xe) = slot_1;
    }
    tbc_call((const void *)acq_acq_sweep_c7290, &tmp_var_1,seg_ss);
    if (*(int *)(uintptr_t)(0xb416) == 0) {
      if (*(int *)(uintptr_t)(0xb414) == 0) {
        if (*(int *)(uintptr_t)(0xb412) == 0) {
          tmp_var_1 = 0;
        }
        else {
          tbc_call((const void *)acq_acq_sweep_c7376, &tmp_var_1,seg_ss);
        }
      }
      else {
        tmp_var_1 = tbc_call((const void *)acq_acq_sweep_c7494, tmp_var_1,slot_2,slot_1);
      }
    }
    else {
      tmp_var_1 = tbc_call((const void *)crt_uldiv_32, *(uint16_t *)(uintptr_t)(0xb414),*(uint16_t *)(uintptr_t)(0xb416));
    }
    *(uint16_t *)(uintptr_t)(idx_1 + 0x20) = tmp_var_1;
    tbc_call((const void *)acq_acq_sweep_c743b, tmp_var,seg_ss);
    tbc_call((const void *)acq_acq_sweep_c724b, idx_1 + 10,val_1);
  }
  tbc_call((const void *)acq_acq_sweep_c6cba, idx_1 + 10,val_1);
  return;
}

/** @brief acq_acq_sweep_c6f86 @ c000:6f86 (phys 0xC6F86, 0xC6F86..0xC701A, 149 B) */
void acq_acq_sweep_c6f86(void)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t reg_bx = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)val;
    (void)val_1;
    (void)reg_bx;
    (void)seg_es;
    (void)seg_ds;
    (void)slot;
  if (*(int *)(uintptr_t)(0xa7ae) == 0) {
    if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a4)) {
      *(uint16_t *)(uintptr_t)(0xb402) = 1;
      *(uint16_t *)(uintptr_t)(0xb3fe) = 0xb43c;
      *(uint16_t *)(uintptr_t)(0xb400) = seg_ds;
    }
    else {
      *(uint16_t *)(uintptr_t)(0xb402) = 0;
      if (*(int *)(uintptr_t)(0xa7b0) == 0) {
        reg_bx = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7ac) * 2 + -0x7588);
        slot = (int)(uintptr_t)reg_bx >> 4;
        reg_bx = reg_bx & 0xf;
        if (reg_bx == 5) {
          tbc_call((const void *)acq_mcu_bank_c62ac, slot);
          slot = *(int *)(uintptr_t)(reg_bx + 0x3e);
        }
      }
      else {
        slot = *(int *)(uintptr_t)(*(int *)(uintptr_t)(0xa7aa) * 2 + -0x792c);
      }
      tbc_call((const void *)acq_mcu_bank_c62ac, slot);
      *(int *)(uintptr_t)(0xb3fe) = reg_bx + 10;
      *(uint16_t *)(uintptr_t)(0xb400) = seg_es;
    }
  }
  else {
    *(uint16_t *)(uintptr_t)(0xb3fe) = 0xb446;
    *(uint16_t *)(uintptr_t)(0xb400) = seg_ds;
    *(uint16_t *)(uintptr_t)(0xb402) = 2;
    val = *(uint16_t *)(uintptr_t)(0xa7a2);
    val_1 = *(uint16_t *)(uintptr_t)(0xa7a6);
    if (val <= val_1) {
      tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a8) * 2 + -0x7de0));
    }
    tbc_call((const void *)acq_acq_sweep_c70f7, val > val_1);
  }
  *(uint16_t *)(uintptr_t)(0x63ec) = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x7308) & 0x80;
  return;
}

/** @brief acq_acq_sweep_c701b @ c700:001b (phys 0xC701B, 0xC701B..0xC708E, 116 B) */
void acq_acq_sweep_c701b(void)
{
    int idx = 0;
    uint16_t reg_bx = 0;
    int saved_bp = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool carry_flag = 0;
    bool zero_flag = 0;
    (void)idx;
    (void)reg_bx;
    (void)saved_bp;
    (void)seg_es;
    (void)seg_ss;
    (void)seg_ds;
    (void)carry_flag;
    (void)zero_flag;
  if (carry_flag || zero_flag) {
    idx = *(int *)(uintptr_t)(*(int *)(uintptr_t)(0xa7ac) * 2 + -0x7588);
    *(int *)(uintptr_t)(saved_bp + -0xc) = idx;
    idx = idx >> 4;
    *(int *)(uintptr_t)(saved_bp + -8) = idx;
    reg_bx = *(uint16_t *)(uintptr_t)(saved_bp + -0xc) & 0xf;
    if (reg_bx == 5) {
      tbc_call((const void *)acq_mcu_bank_c62ac, idx);
      *(uint16_t *)(uintptr_t)(saved_bp + -0x10) = reg_bx;
      *(uint16_t *)(uintptr_t)(saved_bp + -0xe) = seg_es;
      *(uint16_t *)(uintptr_t)(saved_bp + -8) = *(uint16_t *)(uintptr_t)(reg_bx + 0x3e);
    }
  }
  else {
    *(uint16_t *)(uintptr_t)(saved_bp + -8) = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7aa) * 2 + -0x792c);
  }
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(saved_bp + -8));
  *(uint16_t *)(uintptr_t)(saved_bp + -0x10) = reg_bx;
  *(uint16_t *)(uintptr_t)(saved_bp + -0xe) = seg_es;
  *(int *)(uintptr_t)(0xb3fe) = reg_bx + 10;
  *(uint16_t *)(uintptr_t)(0xb400) = seg_es;
  *(uint16_t *)(uintptr_t)(0x63ec) = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x7308) & 0x80;
  return;
}

/** @brief acq_acq_sweep_c708f @ c000:708f (phys 0xC708F, 0xC708F..0xC70A6, 24 B) */
int acq_acq_sweep_c708f(void)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)idx;
    (void)seg_ds;
  tbc_call((const void *)acq_cal_state_c774a, (int)*(uint32_t *)(uintptr_t)(0xb3fe),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0xb3fe) >> 0x10));
  while (idx = tbc_call((const void *)acq_ipc_ring_c794d, 1), idx == -1) {
    tbc_call((const void *)acq_acq_sweep_c7514);
    val = *(uint16_t *)(uintptr_t)(0xb232);
    *(uint16_t *)(uintptr_t)(0xb234) = *(uint16_t *)(uintptr_t)(0xb230);
    *(uint16_t *)(uintptr_t)(0xb236) = val;
  }
  if (idx == 0) {
    if ((*(int *)(uintptr_t)(0xb238) != 0) && (*(int *)(uintptr_t)(0xb23a) == 0)) {
      tbc_call((const void *)cal_service_check_impl);
    }
    idx = 0;
  }
  return idx;
}

/** @brief acq_acq_sweep_c70a7 @ c700:00a7 (phys 0xC70A7, 0xC70A7..0xC70F6, 80 B) */
int acq_acq_sweep_c70a7(void)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    uint16_t uStack0002 = 0;
    (void)val;
    (void)idx;
    (void)seg_ds;
    (void)uStack0002;
  while( true ) {
    uStack0002 = 1;
    idx = tbc_call((const void *)acq_ipc_ring_c794d, 1);
    if (idx != -1) break;
    uStack0002 = 0xc774;
    tbc_call((const void *)acq_acq_sweep_c7514);
    val = *(uint16_t *)(uintptr_t)(0xb232);
    *(uint16_t *)(uintptr_t)(0xb234) = *(uint16_t *)(uintptr_t)(0xb230);
    *(uint16_t *)(uintptr_t)(0xb236) = val;
  }
  if (idx == 0) {
    if ((*(int *)(uintptr_t)(0xb238) != 0) && (*(int *)(uintptr_t)(0xb23a) == 0)) {
      uStack0002 = 0xc774;
      tbc_call((const void *)cal_service_check_impl);
    }
    idx = 0;
  }
  return idx;
}

/** @brief acq_acq_sweep_c70f7 @ c000:70f7 (phys 0xC70F7, 0xC70F7..0xC7218, 289 B) */
void acq_acq_sweep_c70f7(int arg0,uint32_t arg1)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot_1;
    (void)slot;
  tbc_call((const void *)crt_memcpy_far, (int)(uintptr_t)arg1,(int)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10),0xb446,seg_ds,10);
  if (*(int *)(uintptr_t)(0xc10) == 0) {
    *(uint16_t *)(uintptr_t)(0xb408) = 0x800;
  }
  else {
    if (*(uint16_t *)(uintptr_t)(arg0 * 2 + -0x4bfc) < 0x801) {
      val = *(uint16_t *)(uintptr_t)(arg0 * 2 + -0x4bfc);
    }
    else {
      val = 0x800;
    }
    *(uint16_t *)(uintptr_t)(0xb408) = val;
  }
  tbc_call((const void *)crt_memcpy_far, arg0 * 6 + -0x4bdc,seg_ds,0xb430,seg_ds,6);
  if (*(int *)(uintptr_t)(0xb408) == *(int *)(uintptr_t)(arg0 * 2 + -0x4bfc)) {
    tbc_call((const void *)crt_memcpy_far, arg0 * 6 + -0x4bf4,seg_ds,0xb418,seg_ds,6);
  }
  else {
    tbc_call((const void *)acq_acq_sweep_c7376, 0xb418,seg_ds);
    tbc_call((const void *)acq_acq_sweep_c743b, &tmp_var,seg_ss);
    idx = tbc_call((const void *)acq_acq_sweep_c721a, tmp_var,slot_1,slot);
    if (idx != 0) {
      tbc_call((const void *)crt_memcpy_far, arg0 * 6 + -0x4bf4,seg_ds,0xb418,seg_ds,6);
      *(uint16_t *)(uintptr_t)(0xb408) = *(uint16_t *)(uintptr_t)(arg0 * 2 + -0x4bfc);
    }
  }
  return;
}

/** @brief acq_acq_sweep_c721a @ c000:721a (phys 0xC721A, 0xC721A..0xC724A, 49 B) */
uint16_t acq_acq_sweep_c721a(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t arg4,uint16_t arg5)
{
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)val;
  if (arg5 < arg2) {
lbl:
    val = 1;
  }
  else {
    if (arg5 <= arg2) {
      if (arg4 < arg1) goto lbl;
      if (arg4 <= arg1) {
        if (arg3 < arg0) goto lbl;
        if (arg3 <= arg0) {
          return 0;
        }
      }
    }
    val = 0xffff;
  }
  return val;
}

/** @brief acq_acq_sweep_c724b @ c000:724b (phys 0xC724B, 0xC724B..0xC7271, 39 B) */
void acq_acq_sweep_c724b(int *arg0,uint16_t arg1,uint16_t arg2,int arg3,uint16_t arg4,uint16_t arg5, int arg6)
{
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  *arg0 = arg1 + arg4;
  ((int *)(uintptr_t)(arg0))[1] = arg2 + arg5 + (uint16_t)(uintptr_t)CARRY2(arg1,arg4);
  ((int *)(uintptr_t)(arg0))[2] =
       arg3 + arg6 +
       (uint16_t)(uintptr_t)(CARRY2(arg2,arg5) || CARRY2(arg2 + arg5,(uint16_t)(uintptr_t)CARRY2(arg1,arg4)));
  return;
}

/** @brief acq_acq_sweep_c7272 @ c000:7272 (phys 0xC7272, 0xC7272..0xC728F, 30 B) */
void acq_acq_sweep_c7272(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_3 = 0;
    uint16_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val_3;
    (void)val_2;
  val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = *arg0;
  *arg0 = *arg0 + arg1;
  word_ptr = (uint16_t *)(uintptr_t)(arg0) + 1;
  val_1 = *word_ptr;
  val_2 = *word_ptr;
  *word_ptr = val_2 + arg2 + (uint16_t)(uintptr_t)CARRY2(val,arg1);
  word_ptr = (uint16_t *)(uintptr_t)(arg0) + 2;
  *word_ptr = *word_ptr + arg3 +
            (uint16_t)(uintptr_t)(CARRY2(val_1,arg2) || CARRY2(val_2 + arg2,(uint16_t)(uintptr_t)CARRY2(val,arg1)));
  return;
}

/** @brief acq_acq_sweep_c7290 @ c000:7290 (phys 0xC7290, 0xC7290..0xC72B6, 39 B) */
void acq_acq_sweep_c7290(int *arg0,uint16_t arg1,uint16_t arg2,int arg3,uint16_t arg4,uint16_t arg5, int arg6)
{
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)arg6;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  *arg0 = arg1 - arg4;
  ((int *)(uintptr_t)(arg0))[1] = (arg2 - arg5) - (uint16_t)(uintptr_t)(arg1 < arg4);
  ((int *)(uintptr_t)(arg0))[2] =
       (arg3 - arg6) -
       (uint16_t)(uintptr_t)(arg2 < arg5 || arg2 - arg5 < (uint16_t)(uintptr_t)(arg1 < arg4));
  return;
}

/** @brief acq_acq_sweep_c72b7 @ c000:72b7 (phys 0xC72B7, 0xC72B7..0xC72D4, 30 B) */
void acq_acq_sweep_c72b7(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_3 = 0;
    uint16_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val_3;
    (void)val_2;
  val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = *arg0;
  *arg0 = *arg0 - arg1;
  word_ptr = (uint16_t *)(uintptr_t)(arg0) + 1;
  val_1 = *word_ptr;
  val_2 = *word_ptr;
  *word_ptr = (val_2 - arg2) - (uint16_t)(uintptr_t)(val < arg1);
  word_ptr = (uint16_t *)(uintptr_t)(arg0) + 2;
  *word_ptr = (*word_ptr - arg3) -
            (uint16_t)(uintptr_t)(val_1 < arg2 || val_2 - arg2 < (uint16_t)(uintptr_t)(val < arg1));
  return;
}

/** @brief acq_acq_sweep_c72d5 @ c000:72d5 (phys 0xC72D5, 0xC72D5..0xC7308, 52 B) */
uint32_t acq_acq_sweep_c72d5(uint16_t arg0,uint16_t arg1)
{
    long val32 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)val32;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)val_1;
    (void)val_2;
  idx = (int)(uintptr_t)((uint32_t)(uintptr_t)arg0 * 0x7a12);
  val32 = (uint32_t)(uintptr_t)arg1 * 0x7a12 + ((uint32_t)(uintptr_t)arg0 * 0x7a12 >> 0x10);
  idx_1 = (int)(uintptr_t)val32;
  val = idx_1 * 2 | (uint16_t)(uintptr_t)(idx < 0);
  val_1 = val << 1 | (uint16_t)(uintptr_t)(idx << 1 < 0);
  val_2 = val_1 << 1 | (uint16_t)(uintptr_t)(idx << 2 < 0);
  return CONCAT22(((((int)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10) * 2 | (uint16_t)(uintptr_t)(idx_1 < 0)) << 1 |
                   (uint16_t)(uintptr_t)((int)(uintptr_t)val < 0)) << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_1 < 0)) << 1 |
                  (uint16_t)(uintptr_t)((int)(uintptr_t)val_2 < 0),val_2 << 1 | (uint16_t)(uintptr_t)(idx << 3 < 0));
}

/** @brief acq_acq_sweep_c7309 @ c000:7309 (phys 0xC7309, 0xC7309..0xC7375, 108 B) */
void acq_acq_sweep_c7309(int arg0,char arg1,uint16_t arg2,uint16_t arg3)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    char ch = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    bool flag = 0;
    bool flag_1 = 0;
    uint32_t arg_alias_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)val_1;
    (void)ch;
    (void)idx;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)flag;
    (void)flag_1;
    (void)arg_alias_1;
  ch = arg1;
  idx = 0x10;
  do {
    val_3 = arg2;
    val_2 = arg3;
    idx = idx + 1;
    arg3 = val_2 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 < 0);
    arg2 = val_3 << 1;
  } while ((int)(uintptr_t)val_2 >= 0);
  arg3 = val_2 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_2 < 0) << 0xf;
  arg2 = val_3 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 < 0 != 0) << 0xf;
  arg_alias_1 = 0;
  val_4 = 0;
  val_2 = 0;
  val_3 = arg0 << (ch - 8U & 0x1f);
  do {
    if ((arg3 < val_3) ||
       ((arg3 <= val_3 && ((arg2 < val_2 || ((arg2 <= val_2 && (arg_alias_1 <= val_4)))))))) {
      flag = val_4 < arg_alias_1;
      val_4 = val_4 - arg_alias_1;
      flag_1 = val_2 < arg2;
      val = val_2 - arg2;
      val_2 = val - flag;
      val_3 = (val_3 - arg3) - (uint16_t)(uintptr_t)(flag_1 || val < flag);
    }
    val_1 = arg3 & 1;
    arg3 = arg3 >> 1;
    val = arg2 & 1;
    arg2 = arg2 >> 1 | (uint16_t)(uintptr_t)(val_1 != 0) << 0xf;
    arg_alias_1 = arg_alias_1 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
    idx = idx + -1;
  } while (idx != 0);
  return;
}

/** @brief acq_acq_sweep_c7376 @ c000:7376 (phys 0xC7376, 0xC7376..0xC739E, 41 B) */
void acq_acq_sweep_c7376(uint16_t *arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t arg4)
{
    uint32_t val = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  ((uint16_t *)(uintptr_t)(arg0))[2] = arg3 / arg4;
  val = (uint32_t)(uintptr_t)arg3 % (uint32_t)(uintptr_t)arg4 << 0x10 | (uint32_t)(uintptr_t)arg2;
  ((uint16_t *)(uintptr_t)(arg0))[1] = (int)(uintptr_t)(val / arg4);
  *arg0 = (int)(uintptr_t)((val % (uint32_t)(uintptr_t)arg4 << 0x10 | (uint32_t)(uintptr_t)arg1) / (uint32_t)(uintptr_t)arg4);
  return;
}

/** @brief acq_acq_sweep_c739f @ c000:739f (phys 0xC739F, 0xC739F..0xC73B8, 26 B) */
uint32_t acq_acq_sweep_c739f(uint16_t arg0,uint16_t arg1,uint16_t arg2)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
  return CONCAT22(arg1 / arg2,
                  (int)(uintptr_t)(((uint32_t)(uintptr_t)arg1 % (uint32_t)(uintptr_t)arg2 << 0x10 | (uint32_t)(uintptr_t)arg0) / (uint32_t)(uintptr_t)arg2)
                 );
}

/** @brief acq_acq_sweep_c73b9 @ c000:73b9 (phys 0xC73B9, 0xC73B9..0xC740D, 85 B) */
uint32_t acq_acq_sweep_c73b9(uint16_t arg0,uint16_t arg1,uint16_t arg2)
{
    int idx = 0;
    bool flag = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)flag;
  if ((int)(uintptr_t)arg2 < 0) {
    arg2 = -arg2;
    if (-1 < (int)(uintptr_t)arg1) goto lbl;
    flag = arg0 != 0;
    arg0 = -arg0;
    arg1 = -(arg1 + flag);
  }
  else if ((int)(uintptr_t)arg1 < 0) {
    flag = arg0 != 0;
    arg0 = -arg0;
    arg1 = -(arg1 + flag);
lbl:
    idx = (int)(uintptr_t)(((uint32_t)(uintptr_t)arg1 % (uint32_t)(uintptr_t)arg2 << 0x10 | (uint32_t)(uintptr_t)arg0) / (uint32_t)(uintptr_t)arg2);
    return CONCAT22(-(arg1 / arg2 + (uint16_t)(uintptr_t)(idx != 0)),-idx);
  }
  return CONCAT22(arg1 / arg2,
                  (int)(uintptr_t)(((uint32_t)(uintptr_t)arg1 % (uint32_t)(uintptr_t)arg2 << 0x10 | (uint32_t)(uintptr_t)arg0) / (uint32_t)(uintptr_t)arg2)
                 );
}

/** @brief acq_acq_sweep_c740e @ c000:740e (phys 0xC740E, 0xC740E..0xC743A, 45 B) */
void acq_acq_sweep_c740e(uint16_t *arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,int arg4)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)val_1;
    (void)val_2;
  if (arg4 != 0) {
    do {
      val_1 = arg3 & 1;
      arg3 = arg3 >> 1;
      val = arg2 & 1;
      arg2 = arg2 >> 1 | (uint16_t)(uintptr_t)(val_1 != 0) << 0xf;
      arg1 = arg1 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
      arg4 = arg4 + -1;
    } while (arg4 != 0);
  }
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  *arg0 = arg1;
  ((uint16_t *)(uintptr_t)(arg0))[1] = arg2;
  ((uint16_t *)(uintptr_t)(arg0))[2] = arg3;
  return;
}

/** @brief acq_acq_sweep_c743b @ c000:743b (phys 0xC743B, 0xC743B..0xC746C, 50 B) */
void acq_acq_sweep_c743b(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3,uint16_t arg4)
{
    long val32 = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val32;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  *arg0 = (int)(uintptr_t)((uint32_t)(uintptr_t)arg4 * (uint32_t)(uintptr_t)arg1);
  val32 = (uint32_t)(uintptr_t)arg4 * (uint32_t)(uintptr_t)arg2 + ((uint32_t)(uintptr_t)arg4 * (uint32_t)(uintptr_t)arg1 >> 0x10);
  ((uint16_t *)(uintptr_t)(arg0))[1] = (int)(uintptr_t)val32;
  ((uint16_t *)(uintptr_t)(arg0))[2] = arg4 * arg3 + (int)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
  return;
}

/** @brief acq_acq_sweep_c746d @ c000:746d (phys 0xC746D, 0xC746D..0xC7493, 39 B) */
void acq_acq_sweep_c746d(int *arg0)
{
    int idx = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)idx;
    (void)int_ptr;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  int_ptr = (int *)(uintptr_t)(arg0);
  idx = *arg0;
  *arg0 = -*arg0;
  idx = int_ptr[1] + (uint16_t)(uintptr_t)(idx != 0);
  int_ptr[1] = -idx;
  int_ptr[2] = -(int_ptr[2] + (uint16_t)(uintptr_t)(idx != 0));
  return;
}

/** @brief acq_acq_sweep_c7494 @ c000:7494 (phys 0xC7494, 0xC7494..0xC74D3, 64 B) */
uint16_t acq_acq_sweep_c7494(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t arg4)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)val_1;
    (void)val_2;
  do {
    if (arg2 == 0) {
      val_2 = tbc_call((const void *)crt_uldiv_32, arg3,arg4);
      return val_2;
    }
    val_1 = arg2 & 1;
    arg2 = arg2 >> 1;
    val = arg1 & 1;
    arg1 = arg1 >> 1 | (uint16_t)(uintptr_t)(val_1 != 0) << 0xf;
    arg0 = arg0 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
    val = arg4 & 1;
    arg4 = arg4 >> 1;
    arg3 = arg3 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
  } while (arg4 != 0);
  return (int)(uintptr_t)((((uint32_t)(uintptr_t)arg2 % (uint32_t)(uintptr_t)arg3 << 0x10 | (uint32_t)(uintptr_t)arg1) % (uint32_t)(uintptr_t)arg3 << 0x10
               | (uint32_t)(uintptr_t)arg0) / (uint32_t)(uintptr_t)arg3);
}

/** @brief acq_acq_sweep_c74d4 @ c000:74d4 (phys 0xC74D4, 0xC74D4..0xC7513, 64 B) */
void acq_acq_sweep_c74d4(uint8_t *arg0,uint32_t arg1)
{
    uint8_t flag = 0;
    int idx = 0;
    char * str_ptr = 0;
    (void)arg0;
    (void)arg1;
    (void)flag;
    (void)idx;
    (void)str_ptr;
  str_ptr = (char *)(uintptr_t)((int)(uintptr_t)arg1 + 5);
  idx = 6;
  do {
    flag = *str_ptr << 1 | *str_ptr < '\0';
    *arg0 = flag;
    flag = flag << 1 | (char)flag < '\0';
    *arg0 = flag;
    flag = flag << 1 | (char)flag < '\0';
    *arg0 = flag;
    flag = flag << 1 | (char)flag < '\0';
    *arg0 = flag;
    flag = flag << 1 | (char)flag < '\0';
    *arg0 = flag;
    flag = flag << 1 | (char)flag < '\0';
    *arg0 = flag;
    flag = flag << 1 | (char)flag < '\0';
    *arg0 = flag;
    *arg0 = flag << 1 | (char)flag < '\0';
    str_ptr = str_ptr + -1;
    idx = idx + -1;
  } while (idx != 0);
  return;
}

/** @brief acq_acq_sweep_c7514 @ c000:7514 (phys 0xC7514, 0xC7514..0xC7536, 35 B) */
void acq_acq_sweep_c7514(void)
{
    uint16_t val = 0;
    uint16_t reg_dx = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)reg_dx;
    (void)seg_ds;
  val = tbc_call((const void *)acq_task_service_cabb0);
  *(uint16_t *)(uintptr_t)(0xb230) = val;
  *(uint16_t *)(uintptr_t)(0xb232) = reg_dx;
  *(uint16_t *)(uintptr_t)(0xb22e) = *(uint16_t *)(uintptr_t)(0xb22a);
  *(uint16_t *)(uintptr_t)(0xb22c) = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e);
  return;
}

/** @brief cal_service_check_impl @ c000:7537 (phys 0xC7537, 0xC7537..0xC756B, 53 B) */
void cal_service_check_impl(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xb238) = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0xb238) == 0);
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief acq_acq_sweep_c756c @ c000:756c (phys 0xC756C, 0xC756C..0xC75F0, 133 B) */
bool acq_acq_sweep_c756c(void)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    uint32_t val_2 = 0;
    (void)val;
    (void)seg_ds;
    (void)val_1;
    (void)val_2;
  if ((*(int *)(uintptr_t)(0xb22c) == *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x15e)) &&
     (val_1 = *(uint16_t *)(uintptr_t)(0xb22e) < *(uint16_t *)(uintptr_t)(0xb22a), *(uint16_t *)(uintptr_t)(0xb22e) == *(uint16_t *)(uintptr_t)(0xb22a))) {
    val_2 = tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xb230),*(uint16_t *)(uintptr_t)(0xb232));
    tbc_call((const void *)crt_lower_math32_c0e2b, val_2);
    if (!(bool)val_1) {
      if (*(int *)(uintptr_t)(0xb238) == 0) {
        tbc_call((const void *)cal_service_check_impl);
      }
      tbc_call((const void *)acq_acq_sweep_c7514);
    }
  }
  else {
    if ((*(int *)(uintptr_t)(0xb238) != 0) && (*(int *)(uintptr_t)(0xb23a) == 0)) {
      tbc_call((const void *)cal_service_check_impl);
    }
    tbc_call((const void *)acq_acq_sweep_c7514);
    val = *(uint16_t *)(uintptr_t)(0xb232);
    *(uint16_t *)(uintptr_t)(0xb234) = *(uint16_t *)(uintptr_t)(0xb230);
    *(uint16_t *)(uintptr_t)(0xb236) = val;
  }
  return *(int *)(uintptr_t)(0xb238) == 0;
}

/** @brief acq_cal_state_c75f2 @ c000:75f2 (phys 0xC75F2, 0xC75F2..0xC7748, 343 B) */
void acq_cal_state_c75f2(void)
{
    char ch = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t in_stack_00000010 = 0;
    uint16_t in_stack_00000012 = 0;
    uint16_t in_stack_00000014 = 0;
    uint16_t in_stack_00000016 = 0;
    int in_stack_00000018 = 0;
    int in_stack_0000001a = 0;
    uint16_t in_stack_0000001c = 0;
    uint16_t slot = 0;
    uint8_t sp_slot = 0;
    uint8_t sp_slot_1 = 0;
    (void)ch;
    (void)seg_ss;
    (void)seg_ds;
    (void)in_stack_00000010;
    (void)in_stack_00000012;
    (void)in_stack_00000014;
    (void)in_stack_00000016;
    (void)in_stack_00000018;
    (void)in_stack_0000001a;
    (void)in_stack_0000001c;
    (void)slot;
    (void)sp_slot;
    (void)sp_slot_1;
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
  tbc_call((const void *)acq_acq_sweep_c746d, &sp_slot,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c746d, &sp_slot_1,seg_ss);
  ch = (char)in_stack_00000010;
  tbc_call((const void *)strobe_pipeline_shift_24bit_oper, &sp_slot_1,seg_ss);
  tbc_call((const void *)oper_isr_handler_ca8b5);
  slot = CONCAT11(-((char)in_stack_00000014 + '\x01'),-ch);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = slot;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x40) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x28) = slot;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x12) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x46) = 0;
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1c) = *(int *)(uintptr_t)(0xf6) + in_stack_0000001a + 0x5406;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(uint16_t *)(uintptr_t)(0xb474);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x14e) + 0x7080) = *(uint16_t *)(uintptr_t)(0xb492);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x14) = 0;
  *(uint16_t *)(uintptr_t)(0xb22a) = 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0xe006;
  tbc_call((const void *)oper_isr_handler_ca8b7);
  return;
}

/** @brief acq_cal_state_c774a @ c000:774a (phys 0xC774A, 0xC774A..0xC7912, 455 B) */
void acq_cal_state_c774a(uint32_t arg0,int arg1)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    bool flag = 0;
    uint8_t val_2 = 0;
    uint32_t val_3 = 0;
    uint16_t val_4 = 0;
    uint8_t tmp_var [2] = {0};
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    int slot = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)flag;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)tmp_var;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)tmp_var_1;
    (void)slot_7;
    (void)slot_6;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  tbc_call((const void *)acq_acq_sweep_c7290, &tmp_var_1,seg_ss);
  slot_3 = *(uint16_t *)(uintptr_t)(0xc038);
  slot_1 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg0 + 6);
  slot = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 8);
  slot_2 = 0;
  if (*(int *)(uintptr_t)(0xf4) != 0) {
    idx = arg1 * 6;
    val_1 = false;
    if ((*(int *)(uintptr_t)(idx + -0x4bd8) == 0) &&
       (tbc_call((const void *)crt_lower_math32_c0e2b, *(uint16_t *)(uintptr_t)(idx + -0x4bdc),*(uint16_t *)(uintptr_t)(idx + -0x4bda)),
       (bool)val_1)) {
      val_4 = 3;
      val = 0xffff;
      tbc_call((const void *)crt_lower_str_mem_c0cd3, tmp_var_1,slot_7);
      val_3 = tbc_call((const void *)crt_lower_str_mem_c0ce2, val,val_4);
      tbc_call((const void *)crt_lower_str_mem_c0ce2, 0xffff,3);
      tbc_call((const void *)crt_lower_math32_c0e2b, val_3);
      if ((bool)val_1) {
        slot_3 = *(uint16_t *)(uintptr_t)(0xc036);
        flag = 0xfffe < slot_1;
        slot_1 = slot_1 + 1;
        slot = slot + (uint16_t)(uintptr_t)flag;
        slot_2 = 0x3f;
        tbc_call((const void *)acq_acq_sweep_c72b7, &tmp_var_1,seg_ss);
      }
    }
  }
  val = 0xc721;
  tbc_call((const void *)acq_acq_sweep_c724b, tmp_var,seg_ss);
  flag = false;
  if (slot_6 == 0) {
    val = 0xc0cb;
    tbc_call((const void *)crt_lower_math32_c0e2b, tmp_var_1,slot_7);
    if (flag) {
      val = 0xca77;
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc0cb);
    }
  }
  val_1 = 0;
  if ((slot_6 & 0xf000) != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be, val);
  }
  tbc_call((const void *)crt_lower_math32_c0e2b, slot_5,slot_4);
  if (!(bool)val_1) {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xc0cb);
  }
  val_1 = 0;
  val_2 = *(int *)(uintptr_t)(0xb23c) == 0;
  if (!(bool)val_2) {
    *(uint16_t *)(uintptr_t)(0xb23c) = 0;
    do {
      val_4 = 0;
      val = 30000;
      tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xb23e),*(uint16_t *)(uintptr_t)(0xb240));
      tbc_call((const void *)crt_lower_math32_c0e2b, val,val_4);
    } while (!(bool)val_1 && !(bool)val_2);
  }
  arg1 = arg1 * 6;
  tbc_call((const void *)acq_cal_state_c75f2, *(uint16_t *)(uintptr_t)(arg1 + -0x4bf4),*(uint16_t *)(uintptr_t)(arg1 + -0x4bf2),
                *(uint16_t *)(uintptr_t)(arg1 + -0x4bf0));
  *(uint16_t *)(uintptr_t)(0xb23a) = 0;
  tbc_call((const void *)acq_acq_sweep_c7514);
  val = *(uint16_t *)(uintptr_t)(0xb230);
  val_4 = *(uint16_t *)(uintptr_t)(0xb232);
  *(uint16_t *)(uintptr_t)(0xb234) = val;
  *(uint16_t *)(uintptr_t)(0xb236) = val_4;
  *(uint16_t *)(uintptr_t)(0x63e8) = val;
  *(uint16_t *)(uintptr_t)(0x63ea) = val_4;
  return;
}

/** @brief acq_acq_sweep_c7913 @ c000:7913 (phys 0xC7913, 0xC7913..0xC7934, 34 B) */
void acq_acq_sweep_c7913(uint32_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_cal_state_c774a, (int)(uintptr_t)arg0,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
  return;
}

/** @brief acq_acq_sweep_c7935 @ c000:7935 (phys 0xC7935, 0xC7935..0xC794C, 24 B) */
void acq_acq_sweep_c7935(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_ipc_ring_c794d, arg0);
  return;
}

/** @brief acq_ipc_ring_c794d @ c000:794d (phys 0xC794D, 0xC794D..0xC7A69, 285 B) */
int acq_ipc_ring_c794d(int arg0,int arg1,int arg2)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t ret_dx = 0;
    uint16_t ret_dx_0 = 0;
    uint16_t seg_ds = 0;
    uint8_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)idx_1;
    (void)ret_dx;
    (void)ret_dx_0;
    (void)seg_ds;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)slot;
  slot = 0;
  idx_1 = 0;
  while( true ) {
    if (-1 < *(int *)(uintptr_t)(0xb22a)) {
      return 0;
    }
    if ((*(int *)(uintptr_t)(0xb22a) == -1) && ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) & 0x1000) == 0)) break;
    if (((*(int *)(uintptr_t)(0xa828) != 0) && (arg0 != 0)) && (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1), idx != 0)) {
      return idx;
    }
    idx_1 = idx_1 + -1;
    if (idx_1 < 1) {
      if (*(int *)(uintptr_t)(0xa7c2) != 0) {
        *(uint16_t *)(uintptr_t)(0xa7c2) = 0;
        return -1;
      }
      if (arg1 == 0) {
        slot = slot + 1;
        val = slot < 0x28;
        if (0x27 < (int)(uintptr_t)slot) {
          val_2 = 2;
          val_1 = 0x7100;
          tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xb234),*(uint16_t *)(uintptr_t)(0xb236));
          tbc_call((const void *)crt_lower_math32_c0e2b, val_1,val_2);
          if ((bool)val) {
            val_1 = ret_dx;
            val_2 = tbc_call((const void *)acq_task_service_cabb0);
            *(uint16_t *)(uintptr_t)(0xb234) = val_2;
            *(uint16_t *)(uintptr_t)(0xb236) = val_1;
            return -1;
          }
        }
      }
      idx_1 = 0xa0;
      idx = tbc_call((const void *)acq_acq_sweep_c756c, 20000,0);
      if ((idx == 0) && (arg1 == 1)) {
        *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x22) = *(int *)(uintptr_t)(0xb474) + 1;
        *(uint16_t *)(uintptr_t)(0xb23a) = 1;
      }
    }
    val = 0;
    if (arg2 != 0) {
      val_2 = 3;
      val_1 = 0xd40;
      tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0x63e8),*(uint16_t *)(uintptr_t)(0x63ea));
      tbc_call((const void *)crt_lower_math32_c0e2b, val_1,val_2);
      if ((bool)val) {
        val_1 = ret_dx_0;
        idx = tbc_call((const void *)acq_ipc_ring_c66c2);
        if (idx != 0) {
          return idx;
        }
        val_2 = tbc_call((const void *)acq_task_service_cabb0);
        *(uint16_t *)(uintptr_t)(0x63e8) = val_2;
        *(uint16_t *)(uintptr_t)(0x63ea) = val_1;
      }
    }
  }
  *(uint16_t *)(uintptr_t)(0xb22a) = 0;
  return 0;
}

/** @brief acq_ipc_ring_c7a6a @ c000:7a6a (phys 0xC7A6A, 0xC7A6A..0xC7ADD, 115 B) */
void acq_ipc_ring_c7a6a(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  while( true ) {
    do {
      do {
        *(uint8_t *)(uintptr_t)(0xc0b) = 0;
        tbc_call((const void *)acq_mcu_sync_d4045);
        idx = tbc_call((const void *)acq_mcu_bank_c7b6b);
      } while (idx != 0);
    } while ((*(int *)(uintptr_t)(0xa828) != 0) && (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx != 0));
    if (*(int *)(uintptr_t)(0xb6aa) == 0) break;
    tbc_call((const void *)acq_mcu_bank_c7cb0);
    if (((*(int *)(uintptr_t)(0xa828) == 0) || (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx == 0)) &&
       ((tbc_call((const void *)acq_acq_sweep_c816b), *(int *)(uintptr_t)(0xa828) == 0 || (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx == 0)))) {
      *(uint16_t *)(uintptr_t)(0xa7a4) = *(uint16_t *)(uintptr_t)(0xa798);
      tbc_call((const void *)acq_acq_sweep_c892c);
      if (((*(int *)(uintptr_t)(0xa828) == 0) || (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx == 0)) &&
         ((tbc_call((const void *)acq_acq_sweep_c8ac0), *(int *)(uintptr_t)(0xa828) == 0 || (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx == 0)))) break;
    }
  }
  tbc_call((const void *)acq_mcu_bank_d405c);
  if (*(int *)(uintptr_t)(0xa44) != 0) {
    tbc_call((const void *)ipc_tb_solver_d04de);
  }
  return;
}

/** @brief acq_ipc_ring_c7ade @ c726:087e (phys 0xC7ADE, 0xC7AD4..0xC7B1A, 62 B) */
void acq_ipc_ring_c7ade(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  do {
    idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0);
    if (idx != 0) goto lbl;
    do {
      tbc_call((const void *)acq_acq_sweep_c8ac0);
      if ((*(int *)(uintptr_t)(0xa828) == 0) || (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx == 0)) {
lbl_1:
        tbc_call((const void *)acq_mcu_bank_d405c);
        if (*(int *)(uintptr_t)(0xa44) != 0) {
          tbc_call((const void *)ipc_tb_solver_d04de);
        }
        return;
      }
lbl:
      do {
        do {
          do {
            *(uint8_t *)(uintptr_t)(0xc0b) = 0;
            tbc_call((const void *)acq_mcu_sync_d4045);
            idx = tbc_call((const void *)acq_mcu_bank_c7b6b);
          } while (idx != 0);
        } while ((*(int *)(uintptr_t)(0xa828) != 0) && (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx != 0));
        if (*(int *)(uintptr_t)(0xb6aa) == 0) goto lbl_1;
        tbc_call((const void *)acq_mcu_bank_c7cb0);
      } while (((*(int *)(uintptr_t)(0xa828) != 0) && (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx != 0)) ||
              ((tbc_call((const void *)acq_acq_sweep_c816b), *(int *)(uintptr_t)(0xa828) != 0 && (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx != 0))));
      *(uint16_t *)(uintptr_t)(0xa7a4) = *(uint16_t *)(uintptr_t)(0xa798);
      tbc_call((const void *)acq_acq_sweep_c892c);
    } while (*(int *)(uintptr_t)(0xa828) == 0);
  } while( true );
}

/** @brief acq_mcu_bank_c7b1b @ c000:7b1b (phys 0xC7B1B, 0xC7B1B..0xC7B6A, 75 B) */
void acq_mcu_bank_c7b1b(void)
{
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)idx;
    (void)seg_ds;
  val_2 = 0;
  for (val_1 = 0; (val_2 < 0xe90 && (val_1 <= *(uint16_t *)(uintptr_t)(0xb9c4))); val_1 = val_1 + 1) {
    idx = val_1 * 4;
    val = *(uint32_t *)(uintptr_t)(idx + -0x4708);
    *(int *)(uintptr_t)(idx + 0x63aa) = (int)(uintptr_t)val + 0x1f54;
    *(uint16_t *)(uintptr_t)(idx + 0x63ac) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    val_2 = val_2 + 0x100;
  }
  *(uint16_t *)(uintptr_t)(0x63a8) = val_1;
  if (0xf < val_1) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  return;
}

/** @brief acq_mcu_bank_c7b6b @ c000:7b6b (phys 0xC7B6B, 0xC7B6B..0xC7CAF, 325 B) */
uint16_t acq_mcu_bank_c7b6b(void)
{
    uint32_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
    (void)slot;
  *(uint16_t *)(uintptr_t)(0xa798) = 0;
  *(uint16_t *)(uintptr_t)(0xa79a) = 0;
  *(uint16_t *)(uintptr_t)(0xa79c) = 0;
  *(uint16_t *)(uintptr_t)(0xa7a0) = 0;
  *(uint16_t *)(uintptr_t)(0xa79e) = 0;
  slot = *(int *)(uintptr_t)(0xb6aa) * 9 + 1;
  if (0xf19 < slot) {
    slot = 0xf19;
  }
  if (((slot * 3 >> 1) + 10) * (uint16_t)*(uint8_t *)(uintptr_t)(0xbae4) <
      (uint16_t)*(uint8_t *)(uintptr_t)(0xbae4) * 500 + slot * 10) {
    for (idx_1 = *(int *)(uintptr_t)(0xb9c4); -1 < idx_1; idx_1 = idx_1 + -1) {
      if (((*(int *)(uintptr_t)(idx_1 * 2 + -0x451a) != 0) &&
          (val = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + idx_1 * 2) * 4 + -0x463a)
          , tbc_call((const void *)acq_acq_sweep_c688a, (int)(uintptr_t)val + 0x122,(int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10)), *(int *)(uintptr_t)(0xa828) != 0)) &&
         (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx != 0)) {
        return 1;
      }
    }
  }
  else {
    for (idx_1 = *(int *)(uintptr_t)(0xb9c4); -1 < idx_1; idx_1 = idx_1 + -1) {
      if (*(int *)(uintptr_t)(idx_1 * 2 + -0x451a) != 0) {
        tbc_call((const void *)acq_mcu_bank_c9eb8, *(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + idx_1 * 2) << 2);
      }
    }
    for (idx_1 = *(int *)(uintptr_t)(0xb9c4); -1 < idx_1; idx_1 = idx_1 + -1) {
      if (*(int *)(uintptr_t)(idx_1 * 2 + -0x451a) != 0) {
        if ((*(int *)(uintptr_t)(0xa828) != 0) && (idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0), idx != 0)) {
          return 1;
        }
        tbc_call((const void *)acq_acq_sweep_c9e33, *(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + idx_1 * 2) << 2);
      }
    }
  }
  return 0;
}

/** @brief acq_mcu_bank_c7cb0 @ c000:7cb0 (phys 0xC7CB0, 0xC7CB0..0xC7E80, 464 B) */
void acq_mcu_bank_c7cb0(void)
{
    uint32_t val = 0;
    char * reg_bx = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    char * str_ptr = 0;
    uint16_t seg_es = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot = 0;
    char * frame_ptr_1 = 0;
    char * frame_ptr = 0;
    (void)val;
    (void)reg_bx;
    (void)val_1;
    (void)idx;
    (void)str_ptr;
    (void)seg_es;
    (void)val_2;
    (void)val_3;
    (void)seg_ds;
    (void)slot;
    (void)frame_ptr_1;
    (void)frame_ptr;
  *(uint16_t *)(uintptr_t)(0x5ef2) = *(uint16_t *)(uintptr_t)(0xa798);
  *(uint16_t *)(uintptr_t)(0x5ef0) = 0xffff;
  *(uint16_t *)(uintptr_t)(0x5eec) = 0xffff;
  *(uint16_t *)(uintptr_t)(0x5ee8) = 0xffff;
  *(uint16_t *)(uintptr_t)(0x5eee) = 0x1d2;
  *(uint16_t *)(uintptr_t)(0x5eea) = 0x1d2;
  *(uint16_t *)(uintptr_t)(0x5ee6) = 0x1d2;
  tbc_call((const void *)acq_mcu_bank_c62ac, 0);
  frame_ptr = (char *)CONCAT22(seg_es,reg_bx);
  for (val_1 = 0; val_1 <= *(uint16_t *)(uintptr_t)(0xb6a6); val_1 = val_1 + 1) {
    val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
    str_ptr = (char *)(uintptr_t)(frame_ptr);
    if (*frame_ptr == '\0') {
      tbc_call((const void *)acq_acq_sweep_c7f86, val_1);
      str_ptr[3] = '\0';
      reg_bx = (char *)(uintptr_t)((val_1 & 0x3f) * 2);
      val = *(uint32_t *)(uintptr_t)(((int)(uintptr_t)val_1 >> 6) * 4 + -0x4708);
      val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      idx = (int)(uintptr_t)val + (int)(uintptr_t)(reg_bx + 0x10) * 2;
      slot = (uint16_t *)CONCAT22(val_2,(uint16_t *)(uintptr_t)(idx + 2));
      *slot = 0xfff3;
      *(uint16_t *)(uintptr_t)(idx + 4) = 0xfff3;
      if (((str_ptr[9] != '\0') && (str_ptr[0x15] != '\0')) &&
         (tbc_call((const void *)acq_acq_sweep_c7f42, val_1), str_ptr[0x14] == '\0')) {
        tbc_call((const void *)acq_acq_sweep_c7fa8, str_ptr,val_3);
      }
      if (((str_ptr[0x26] & 0x10U) != 0) && (tbc_call((const void *)acq_acq_sweep_c7f10, str_ptr,val_3), str_ptr[0x27] == '\0')) {
        tbc_call((const void *)acq_acq_sweep_c7e81, str_ptr,val_3);
      }
      if ((str_ptr[0x26] != '\0') && (str_ptr[0x27] == '\0')) {
        tbc_call((const void *)acq_acq_sweep_c7f64, val_1);
      }
    }
    else if (*frame_ptr == '\x01') {
      tbc_call((const void *)acq_acq_sweep_c7f42, val_1);
      if (((str_ptr[0x26] != '\0') && (str_ptr[0x27] == '\0')) &&
         (tbc_call((const void *)acq_acq_sweep_c7fa8, str_ptr,val_3), (str_ptr[0x26] & 0x10U) != 0)) {
        tbc_call((const void *)acq_acq_sweep_c7e81, str_ptr,val_3);
      }
      if ((str_ptr[0x26] & 0x10U) != 0) {
        tbc_call((const void *)acq_acq_sweep_c7ede, str_ptr,val_3);
      }
    }
    if ((val_1 & 0xf) == 0xf) {
      if (val_1 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
        tbc_call((const void *)acq_mcu_bank_c62ac, val_1 + 1);
        frame_ptr = (char *)CONCAT22(val_3,reg_bx);
      }
    }
    else {
      frame_ptr = (char *)CONCAT22(val_3,str_ptr + 100);
    }
  }
  if (1 < *(uint16_t *)(uintptr_t)(0xa79a)) {
    tbc_call((const void *)acq_acq_sweep_c927a, *(uint16_t *)(uintptr_t)(0xa79a));
  }
  *(uint16_t *)(uintptr_t)(0xa7a2) = *(uint16_t *)(uintptr_t)(0xa798);
  tbc_call((const void *)acq_acq_sweep_c9522);
  return;
}

/** @brief acq_acq_sweep_c7e81 @ c000:7e81 (phys 0xC7E81, 0xC7E81..0xC7EDD, 93 B) */
void acq_acq_sweep_c7e81(uint32_t arg0,int arg1)
{
    int idx = 0;
    char * reg_bx = 0;
    uint16_t val = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)reg_bx;
    (void)val;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 0x3e);
  if (idx != arg1) {
    tbc_call((const void *)acq_mcu_bank_c62ac, idx);
    slot = (char *)CONCAT22(val,reg_bx);
    if (*slot == '\0') {
      tbc_call((const void *)acq_acq_sweep_c7f64, arg1);
    }
    else if (*slot == '\x01') {
      tbc_call((const void *)acq_acq_sweep_c7fa8, reg_bx,val);
    }
  }
  return;
}

/** @brief acq_acq_sweep_c7ede @ c000:7ede (phys 0xC7EDE, 0xC7EDE..0xC7F0F, 50 B) */
void acq_acq_sweep_c7ede(uint32_t arg0,int arg1)
{
    int idx = 0;
    char * reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 0x3e);
  if (idx != arg1) {
    tbc_call((const void *)acq_mcu_bank_c62ac, idx);
    if (*reg_bx == '\0') {
      tbc_call((const void *)acq_acq_sweep_c7f86, arg1);
    }
  }
  return;
}

/** @brief acq_acq_sweep_c7f10 @ c000:7f10 (phys 0xC7F10, 0xC7F10..0xC7F41, 50 B) */
void acq_acq_sweep_c7f10(uint32_t arg0,int arg1)
{
    int idx = 0;
    char * reg_bx = 0;
    uint16_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)reg_bx;
    (void)val;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg0 + 0x3e);
  if (idx != arg1) {
    tbc_call((const void *)acq_mcu_bank_c62ac, idx);
    if (*reg_bx == '\x01') {
      tbc_call((const void *)acq_acq_sweep_c7f42, arg1);
    }
  }
  return;
}

/** @brief acq_acq_sweep_c7f42 @ c000:7f42 (phys 0xC7F42, 0xC7F42..0xC7F63, 34 B) */
void acq_acq_sweep_c7f42(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if (arg0 < *(int *)(uintptr_t)(0x5ee6)) {
    *(int *)(uintptr_t)(0x5ee6) = arg0;
  }
  if (*(int *)(uintptr_t)(0x5ee8) < arg0) {
    *(int *)(uintptr_t)(0x5ee8) = arg0;
  }
  return;
}

/** @brief acq_acq_sweep_c7f64 @ c000:7f64 (phys 0xC7F64, 0xC7F64..0xC7F85, 34 B) */
void acq_acq_sweep_c7f64(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if (arg0 < *(int *)(uintptr_t)(0x5eea)) {
    *(int *)(uintptr_t)(0x5eea) = arg0;
  }
  if (*(int *)(uintptr_t)(0x5eec) < arg0) {
    *(int *)(uintptr_t)(0x5eec) = arg0;
  }
  return;
}

/** @brief acq_acq_sweep_c7f86 @ c000:7f86 (phys 0xC7F86, 0xC7F86..0xC7FA7, 34 B) */
void acq_acq_sweep_c7f86(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if (arg0 < *(int *)(uintptr_t)(0x5eee)) {
    *(int *)(uintptr_t)(0x5eee) = arg0;
  }
  if (*(int *)(uintptr_t)(0x5ef0) < arg0) {
    *(int *)(uintptr_t)(0x5ef0) = arg0;
  }
  return;
}

/** @brief acq_acq_sweep_c7fa8 @ c000:7fa8 (phys 0xC7FA8, 0xC7FA8..0xC816A, 451 B) */
void acq_acq_sweep_c7fa8(uint32_t arg0,uint16_t arg1)
{
    int * int_ptr = 0;
    uint8_t flag = 0;
    char ch = 0;
    char * str_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t val = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_3 = 0;
    int slot = 0;
    uint16_t slot_2 = 0;
    uint8_t * slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)int_ptr;
    (void)flag;
    (void)ch;
    (void)str_ptr;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)val_5;
    (void)val;
    (void)seg_cs;
    (void)seg_ds;
    (void)slot_3;
    (void)slot;
    (void)slot_2;
    (void)slot_1;
  val_4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val_3 = (uint16_t)(uintptr_t)arg0;
  flag = *(uint8_t *)(uintptr_t)(val_3 + 2);
  val_2 = (uint16_t)(uintptr_t)(flag & 3);
  slot_3 = flag & 0xfffc;
  val_5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(slot_3 + 0xb9c6) >> 0x10);
  str_ptr = (char *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(slot_3 + 0xb9c6) + (*(int *)(uintptr_t)(0x5ef2) + 0x90) * 2 + 2);
  slot_1 = (char *)CONCAT22(val_5,str_ptr);
  for (slot_2 = *(uint16_t *)(uintptr_t)(0x5ef2); ch = (char)val_2, slot_2 < *(uint16_t *)(uintptr_t)(0xa798);
      slot_2 = slot_2 + 1) {
    for (val_1 = 0; val_1 < 2; val_1 = val_1 + 1) {
      val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)slot_1 >> 0x10);
      if (*slot_1 == (char)val_2) {
        slot = *(int *)(uintptr_t)(0xa79a);
        while (slot = slot + -1, -1 < slot) {
          seg_cs = 0xc62a;
          tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(slot * 2 + -0x7de0));
          if (flag == *(uint8_t *)(uintptr_t)(slot_3 + 2)) {
            while ((slot_3 != val_3 || (val != val_4))) {
              int_ptr = (int *)(uintptr_t)(slot_3 + 6);
              if (*int_ptr == -0xd) {
                val_2 = val;
                tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(slot * 2 + -0x7de0));
                *(uint16_t *)(uintptr_t)(val_3 + 6) = *(uint16_t *)(uintptr_t)(val_2 + 6);
                *(uint16_t *)(uintptr_t)(val_2 + 6) = arg1;
                return;
              }
              slot_3 = val;
              tbc_call((const void *)acq_mcu_bank_c62ac, *int_ptr);
            }
            return;
          }
        }
        tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
        seg_cs = 0xca77;
      }
      slot_1 = (char *)CONCAT22(val,(char *)(uintptr_t)(slot_1) + 1);
    }
  }
  slot_1 = (char *)CONCAT22(val_5,str_ptr);
  slot_2 = *(uint16_t *)(uintptr_t)(0x5ef2);
  do {
    if (*(uint16_t *)(uintptr_t)(0xa798) < slot_2) {
      tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
      return;
    }
    for (val_2 = 0; val_2 < 2; val_2 = val_2 + 1) {
      if (*slot_1 == '\x10') {
        *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + 0x5ef4) = slot_2;
        *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + -0x7de0) = arg1;
        *(int *)(uintptr_t)(0xa79a) = *(int *)(uintptr_t)(0xa79a) + 1;
        *(uint16_t *)(uintptr_t)(val_3 + 6) = 0xfff3;
        if (slot_2 == *(uint16_t *)(uintptr_t)(0xa798)) {
          tbc_call((const void *)acq_acq_sweep_c9172);
          *(uint8_t *)(uintptr_t)(slot_2 + 0x7308) = *(uint8_t *)(uintptr_t)(flag + 0xbb90);
          *(uint8_t *)(uintptr_t)(slot_2 + 0x63f0) = 0x80;
        }
        *(char *)(uintptr_t)(slot_2 + 0x63f0) = *(char *)(uintptr_t)(slot_2 + 0x63f0) + '\x01';
        *slot_1 = ch;
        *(uint16_t *)(uintptr_t)(val_3 + 4) = *(uint16_t *)(uintptr_t)(val_3 + 4) & 0xffdf;
        *(uint16_t *)(uintptr_t)(val_3 + 4) = *(uint16_t *)(uintptr_t)(val_3 + 4) | val_2 << 5;
        return;
      }
      slot_1 = (char *)CONCAT22(TBC_HI16(slot_1),(char *)(uintptr_t)(slot_1) + 1);
    }
    slot_2 = slot_2 + 1;
  } while( true );
}

/** @brief acq_acq_sweep_c816b @ c000:816b (phys 0xC816B, 0xC816B..0xC8337, 461 B) */
void acq_acq_sweep_c816b(void)
{
    uint16_t val = 0;
    int idx = 0;
    char * reg_bx = 0;
    uint16_t val_1 = 0;
    char * str_ptr = 0;
    uint16_t seg_es = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    char * frame_ptr_1 = 0;
    char * frame_ptr = 0;
    (void)val;
    (void)idx;
    (void)reg_bx;
    (void)val_1;
    (void)str_ptr;
    (void)seg_es;
    (void)val_2;
    (void)seg_ds;
    (void)frame_ptr_1;
    (void)frame_ptr;
  if (*(int *)(uintptr_t)(0x5ee6) <= *(int *)(uintptr_t)(0x5ee8)) {
    val = *(uint16_t *)(uintptr_t)(0xa79c);
    *(uint16_t *)(uintptr_t)(0x63e6) = 0;
    tbc_call((const void *)acq_mcu_bank_c8338);
    tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(0x5ee6));
    frame_ptr = (char *)CONCAT22(seg_es,reg_bx);
    for (val_1 = *(uint16_t *)(uintptr_t)(0x5ee6); val_1 <= *(uint16_t *)(uintptr_t)(0x5ee8); val_1 = val_1 + 1) {
      val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
      str_ptr = (char *)(uintptr_t)(frame_ptr);
      if (*frame_ptr == '\0') {
        if ((((str_ptr[0x26] & 0x10U) != 0) && (*(uint16_t *)(uintptr_t)(str_ptr + 0x3e) != val_1)) &&
           (tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(str_ptr + 0x3e)), *reg_bx == '\x01')) {
          *(uint16_t *)(uintptr_t)(str_ptr + 4) = *(uint16_t *)(uintptr_t)(str_ptr + 4) & 0xfffb;
          reg_bx = str_ptr;
          idx = tbc_call((const void *)acq_acq_sweep_c8859, val_1);
          *(uint16_t *)(uintptr_t)(str_ptr + 4) = *(uint16_t *)(uintptr_t)(str_ptr + 4) | idx << 2;
        }
        if ((str_ptr[9] != '\0') && (str_ptr[0x15] != '\0')) {
          reg_bx = (char *)(uintptr_t)((uint8_t)str_ptr[2] & 0xfffc);
          *(uint16_t *)(uintptr_t)(str_ptr + 4) = *(uint16_t *)(uintptr_t)(str_ptr + 4) & 0xffef;
          idx = tbc_call((const void *)acq_acq_sweep_c8859, val_1);
          *(uint16_t *)(uintptr_t)(str_ptr + 4) = *(uint16_t *)(uintptr_t)(str_ptr + 4) | idx << 4;
        }
      }
      else if (*frame_ptr == '\x01') {
        if (str_ptr[0x26] != '\0') {
          tbc_call((const void *)acq_acq_sweep_c837e, str_ptr,val_2);
        }
        if (str_ptr[1] != -2) {
          tbc_call((const void *)acq_mcu_bank_c8fac, str_ptr,val_2);
        }
      }
      if ((val_1 & 0xf) == 0xf) {
        if (val_1 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
          tbc_call((const void *)acq_mcu_bank_c62ac, val_1 + 1);
          frame_ptr = (char *)CONCAT22(val_2,reg_bx);
        }
      }
      else {
        frame_ptr = (char *)CONCAT22(val_2,str_ptr + 100);
      }
    }
    tbc_call((const void *)acq_acq_sweep_c91fd, val);
    tbc_call((const void *)acq_acq_sweep_c9522);
  }
  return;
}

/** @brief acq_mcu_bank_c8338 @ c000:8338 (phys 0xC8338, 0xC8338..0xC837D, 70 B) */
void acq_mcu_bank_c8338(void)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)idx;
    (void)seg_ds;
  for (idx = *(int *)(uintptr_t)(0xb9c4); -1 < idx; idx = idx + -1) {
    if (*(int *)(uintptr_t)(idx * 2 + -0x451a) != 0) {
      val = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + idx * 2) * 4 + -0x463a);
      tbc_call((const void *)acq_acq_sweep_c688a, (int)(uintptr_t)val + 2,(int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10));
    }
  }
  return;
}

/** @brief acq_acq_sweep_c837e @ c000:837e (phys 0xC837E, 0xC837E..0xC8586, 521 B) */
void acq_acq_sweep_c837e(uint32_t arg0,char *arg1)
{
    uint8_t flag = 0;
    int idx = 0;
    char * str_ptr = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)arg1;
    (void)flag;
    (void)idx;
    (void)str_ptr;
    (void)idx_1;
    (void)val;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  flag = *(uint8_t *)(uintptr_t)(idx_1 + 0x26);
  if ((flag & 1) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8587, arg1);
  }
  if ((flag & 2) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8587, arg1);
  }
  if ((flag & 4) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8587, arg1);
  }
  if ((flag & 8) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8587, arg1);
  }
  if ((flag & 0x10) == 0) goto lbl;
  if ((char *)(uintptr_t)*(uint16_t *)(uintptr_t)(idx_1 + 0x3e) != arg1) {
    str_ptr = arg1;
    tbc_call((const void *)acq_mcu_bank_c62ac, (char *)(uintptr_t)*(uint16_t *)(uintptr_t)(idx_1 + 0x3e));
    slot = (char *)CONCAT22(val,str_ptr);
    if (*slot == '\0') {
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffd;
      idx = tbc_call((const void *)acq_acq_sweep_c8859, arg1);
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | idx << 1;
      goto lbl;
    }
    if ((*slot != '\x01') || (idx = tbc_call((const void *)acq_acq_sweep_c8673, idx_1,val), idx == 0))
    goto lbl;
  }
  tbc_call((const void *)acq_acq_sweep_c8587, arg1);
  tbc_call((const void *)acq_acq_sweep_c9190, arg1);
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffd;
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4);
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffb;
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | 4;
lbl:
  if ((flag & 0x20) != 0) {
    *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfff7;
    idx = tbc_call((const void *)acq_acq_sweep_c8859, arg1);
    *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | idx << 3;
  }
  return;
}

/** @brief acq_acq_sweep_c8587 @ c000:8587 (phys 0xC8587, 0xC8587..0xC8672, 236 B) */
void acq_acq_sweep_c8587(uint16_t arg0,uint32_t arg1,uint16_t arg2)
{
    uint16_t val = 0;
    uint32_t val_1 = 0;
    uint16_t val_2 = 0;
    uint8_t flag = 0;
    int idx = 0;
    uint16_t val_4 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_1 = 0;
    uint16_t slot = 0;
    uint16_t val_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)flag;
    (void)idx;
    (void)val_4;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
    (void)val_3;
  val_3 = arg2 & 3;
  flag = (uint8_t)val_3;
  val_4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx = (int)(uintptr_t)arg1;
  if (*(uint16_t *)(uintptr_t)(idx + 4) < *(uint16_t *)(uintptr_t)(idx + 2)) {
    val_2 = *(uint16_t *)(uintptr_t)(idx + 2);
  }
  else {
    val_2 = *(uint16_t *)(uintptr_t)(idx + 4);
  }
  val_1 = *(uint32_t *)(uintptr_t)((arg2 & 0xfffc) + 0xb9c6);
  slot_1 = (uint16_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10),
                              (uint16_t *)(uintptr_t)((int)(uintptr_t)val_1 + (val_2 + 0x90) * 2 + 2));
  while( true ) {
    if (*(uint16_t *)(uintptr_t)(0xa798) < val_2) {
      tbc_call((const void *)oper_isr_handler_ca8be);
      return;
    }
    val = *slot_1;
    if ((((val & 0x808) == 0) &&
        ((TBC_LO8(slot) = (uint8_t)val, (uint8_t)slot == 0x10 || ((val & 3) == val_3)))) &&
       ((TBC_HI8(slot) = (uint8_t)(val >> 8), TBC_HI8(slot) == 0x10 ||
        ((TBC_HI8(slot) & 3) == val_3)))) break;
    slot_1 = (uint16_t *)CONCAT22(TBC_HI16(slot_1),(uint16_t *)(uintptr_t)(slot_1) + 1);
    val_2 = val_2 + 1;
  }
  tbc_call((const void *)acq_acq_sweep_c9190, arg0);
  slot = CONCAT11(TBC_HI8(slot) | flag | 8,(uint8_t)slot | flag | 8);
  *slot_1 = slot;
  *(int *)(uintptr_t)(idx + 4) = val_2 + 1;
  return;
}

/** @brief acq_acq_sweep_c8673 @ c000:8673 (phys 0xC8673, 0xC8673..0xC8858, 486 B) */
uint16_t acq_acq_sweep_c8673(uint32_t arg0,uint16_t arg1,uint32_t arg2,uint16_t arg3, uint32_t arg4)
{
    uint8_t flag = 0;
    uint8_t flag_1 = 0;
    uint8_t flag_2 = 0;
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint8_t flag_3 = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_2 = 0;
    uint8_t * slot_1 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)flag;
    (void)flag_1;
    (void)flag_2;
    (void)val;
    (void)val_1;
    (void)flag_3;
    (void)val_2;
    (void)idx;
    (void)val_3;
    (void)seg_ds;
    (void)slot_2;
    (void)slot_1;
    (void)slot_4;
    (void)slot_3;
    (void)slot;
  flag = *(uint8_t *)(uintptr_t)((int)(uintptr_t)arg4 + 2);
  val_2 = (uint16_t)(uintptr_t)flag;
  if (val_2 == arg3) {
    val_1 = 1;
  }
  else {
    flag_3 = (uint8_t)(arg3 & 3);
    val_3 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg2 + 2);
    val = *(uint32_t *)(uintptr_t)((arg3 & 0xfffc) + 0xb9c6);
    slot_1 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                                 (uint8_t *)(uintptr_t)((int)(uintptr_t)val + (val_3 + 0x90) * 2 + 2));
    for (; val_3 <= *(uint16_t *)(uintptr_t)(0xa798); val_3 = val_3 + 1) {
      for (slot = 0; slot < 2; slot = slot + 1) {
        flag_1 = *slot_1;
        if (((flag_1 & 8) == 0) && ((flag_1 == 0x10 || ((flag_1 & 3) == (arg3 & 3))))) {
          if (arg3 >> 2 == (uint16_t)(uintptr_t)(flag >> 2)) {
            slot_4 = 1 - slot;
            slot_3 = slot_4;
            if (slot == 1) {
              slot_2 = (uint8_t *)CONCAT22(TBC_HI16(slot_1),(uint8_t *)(uintptr_t)(slot_1) + -1);
            }
            else {
              slot_2 = (uint8_t *)CONCAT22(TBC_HI16(slot_1),(uint8_t *)(uintptr_t)(slot_1) + 1);
            }
          }
          else {
            slot_3 = 1;
            slot_4 = 0;
            val = *(uint32_t *)(uintptr_t)((val_2 & 0xfffc) + 0xb9c6);
            slot_2 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                                         (uint8_t *)(uintptr_t)((int)(uintptr_t)val + (val_3 + 0x90) * 2 + 2));
          }
          for (; slot_4 <= slot_3; slot_4 = slot_4 + 1) {
            flag_2 = *slot_2;
            if (((flag_2 & 8) == 0) && ((flag_2 == 0x10 || ((flag_2 & 3) == (val_2 & 3))))) {
              tbc_call((const void *)acq_acq_sweep_c9190, arg1);
              tbc_call((const void *)acq_acq_sweep_c9190, arg1);
              *slot_1 = flag_1 | flag_3 | 8;
              *slot_2 = flag_2 | (uint8_t)(val_2 & 3) | 8;
              val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
              idx = (int)(uintptr_t)arg0;
              *(uint16_t *)(uintptr_t)(idx + 4) = *(uint16_t *)(uintptr_t)(idx + 4) & 0xfffd;
              *(uint16_t *)(uintptr_t)(idx + 4) = *(uint16_t *)(uintptr_t)(idx + 4) | (uint16_t)(uintptr_t)slot << 1;
              *(uint16_t *)(uintptr_t)(idx + 4) = *(uint16_t *)(uintptr_t)(idx + 4) & 0xfffb;
              *(uint16_t *)(uintptr_t)(idx + 4) = *(uint16_t *)(uintptr_t)(idx + 4) | slot_4 << 2;
              return 0;
            }
            slot_2 = (uint8_t *)CONCAT22(TBC_HI16(slot_2),(uint8_t *)(uintptr_t)(slot_2) + 1);
          }
        }
        slot_1 = (uint8_t *)CONCAT22(TBC_HI16(slot_1),(uint8_t *)(uintptr_t)(slot_1) + 1);
      }
    }
    val_1 = tbc_call((const void *)oper_isr_handler_ca8be);
  }
  return val_1;
}

/** @brief acq_acq_sweep_c8859 @ c000:8859 (phys 0xC8859, 0xC8859..0xC892B, 211 B) */
uint16_t acq_acq_sweep_c8859(uint16_t arg0,uint32_t arg1,uint16_t arg2)
{
    uint8_t flag = 0;
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint8_t flag_1 = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)flag_1;
    (void)idx;
    (void)val_2;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
  flag_1 = (uint8_t)arg2 & 3;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx = (int)(uintptr_t)arg1;
  val_1 = *(uint16_t *)(uintptr_t)(idx + 2);
  val = *(uint32_t *)(uintptr_t)((arg2 & 0xfffc) + 0xb9c6);
  slot_1 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                              (uint8_t *)(uintptr_t)((int)(uintptr_t)val + (val_1 + 0x90) * 2 + 2));
  do {
    if (*(uint16_t *)(uintptr_t)(0xa798) < val_1) {
      val_1 = tbc_call((const void *)oper_isr_handler_ca8be);
      return val_1;
    }
    for (slot = 0; slot < 2; slot = slot + 1) {
      flag = *slot_1;
      if (((flag & 8) == 0) && ((flag == 0x10 || ((flag & 3) == flag_1)))) {
        if (slot == 1) {
          *(int *)(uintptr_t)(idx + 2) = val_1 + 1;
        }
        else {
          *(uint16_t *)(uintptr_t)(idx + 2) = val_1;
        }
        tbc_call((const void *)acq_acq_sweep_c9190, arg0);
        *slot_1 = flag | flag_1 | 8;
        return (uint16_t)(uintptr_t)slot;
      }
      slot_1 = (uint8_t *)CONCAT22(TBC_HI16(slot_1),(uint8_t *)(uintptr_t)(slot_1) + 1);
    }
    val_1 = val_1 + 1;
  } while( true );
}

/** @brief acq_acq_sweep_c892c @ c000:892c (phys 0xC892C, 0xC892C..0xC8A65, 314 B) */
void acq_acq_sweep_c892c(void)
{
    int idx = 0;
    uint8_t flag = 0;
    uint16_t val = 0;
    uint8_t * byte_ptr = 0;
    uint8_t * reg_bx = 0;
    uint8_t * byte_ptr_1 = 0;
    uint16_t seg_es = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint8_t * frame_ptr_1 = 0;
    uint8_t * frame_ptr = 0;
    (void)idx;
    (void)flag;
    (void)val;
    (void)byte_ptr;
    (void)reg_bx;
    (void)byte_ptr_1;
    (void)seg_es;
    (void)val_1;
    (void)seg_ds;
    (void)frame_ptr_1;
    (void)frame_ptr;
  if (*(int *)(uintptr_t)(0x5eea) <= *(int *)(uintptr_t)(0x5eec)) {
    idx = *(int *)(uintptr_t)(0xa79a);
    tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(0x5eea));
    frame_ptr = (uint8_t *)CONCAT22(seg_es,reg_bx);
    for (val = *(uint16_t *)(uintptr_t)(0x5eea); val <= *(uint16_t *)(uintptr_t)(0x5eec); val = val + 1) {
      val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
      flag = *frame_ptr;
      byte_ptr = (uint8_t *)(uintptr_t)(uint16_t)(uintptr_t)flag;
      byte_ptr_1 = (uint8_t *)(uintptr_t)(frame_ptr);
      if ((((flag == 0) || (flag == 1)) && (byte_ptr_1[0x27] == 0)) && (byte_ptr_1[0x26] != 0)) {
        if ((byte_ptr == (uint8_t *)(uintptr_t)(0x0)) && (byte_ptr_1[3] == 0)) {
          byte_ptr_1[3] = 1;
          tbc_call((const void *)acq_acq_sweep_c8a66, byte_ptr_1,val_1);
        }
        if ((((byte_ptr_1[0x26] & 0x10) != 0) && (*(uint16_t *)(uintptr_t)(byte_ptr_1 + 0x3e) != val)) &&
           ((tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(byte_ptr_1 + 0x3e)), *byte_ptr == 0 && (byte_ptr[3] == 0)))) {
          byte_ptr[3] = 1;
          tbc_call((const void *)acq_acq_sweep_c8a66, byte_ptr,val_1);
        }
      }
      if ((val & 0xf) == 0xf) {
        if (val < *(uint16_t *)(uintptr_t)(0xb6a4)) {
          tbc_call((const void *)acq_mcu_bank_c62ac, val + 1);
          frame_ptr = (uint8_t *)CONCAT22(val_1,byte_ptr);
        }
      }
      else {
        frame_ptr = (uint8_t *)CONCAT22(val_1,byte_ptr_1 + 100);
      }
    }
    if (1 < (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) - idx)) {
      tbc_call((const void *)acq_acq_sweep_c927a, *(int *)(uintptr_t)(0xa79a) - idx);
    }
    tbc_call((const void *)acq_acq_sweep_c9522);
  }
  return;
}

/** @brief acq_acq_sweep_c8a66 @ c000:8a66 (phys 0xC8A66, 0xC8A66..0xC8ABF, 90 B) */
void acq_acq_sweep_c8a66(uint32_t arg0,uint16_t arg1)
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
  idx = *(int *)(uintptr_t)(0xa798);
  *(int *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + 0x5ef4) = idx;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79a) * 2 + -0x7de0) = arg1;
  *(int *)(uintptr_t)(0xa79a) = *(int *)(uintptr_t)(0xa79a) + 1;
  tbc_call((const void *)acq_acq_sweep_c9172);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  *(uint8_t *)(uintptr_t)(idx + 0x7308) = *(uint8_t *)(uintptr_t)(*(uint8_t *)(uintptr_t)(idx_1 + 2) + 0xbb90);
  *(uint8_t *)(uintptr_t)(idx + 0x63f0) = 0x81;
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xffbf;
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4);
  return;
}

/** @brief acq_acq_sweep_c8ac0 @ c000:8ac0 (phys 0xC8AC0, 0xC8AC0..0xC8C1E, 351 B) */
void acq_acq_sweep_c8ac0(void)
{
    uint16_t val = 0;
    int idx = 0;
    char * reg_bx = 0;
    uint16_t val_1 = 0;
    char * str_ptr = 0;
    uint16_t seg_es = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    char * frame_ptr_1 = 0;
    char * frame_ptr = 0;
    (void)val;
    (void)idx;
    (void)reg_bx;
    (void)val_1;
    (void)str_ptr;
    (void)seg_es;
    (void)val_2;
    (void)seg_ds;
    (void)frame_ptr_1;
    (void)frame_ptr;
  if (*(int *)(uintptr_t)(0x5eee) <= *(int *)(uintptr_t)(0x5ef0)) {
    val = *(uint16_t *)(uintptr_t)(0xa79c);
    *(uint16_t *)(uintptr_t)(0x63e6) = 0;
    tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(0x5eee));
    frame_ptr = (char *)CONCAT22(seg_es,reg_bx);
    for (val_1 = *(uint16_t *)(uintptr_t)(0x5eee); val_1 <= *(uint16_t *)(uintptr_t)(0x5ef0); val_1 = val_1 + 1) {
      val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
      str_ptr = (char *)(uintptr_t)(frame_ptr);
      if (*frame_ptr == '\0') {
        if (str_ptr[0x26] != '\0') {
          tbc_call((const void *)acq_acq_sweep_c8c1f, str_ptr,val_2);
        }
        if (str_ptr[1] != -2) {
          tbc_call((const void *)acq_mcu_bank_c8fac, str_ptr,val_2);
        }
      }
      else if ((((*frame_ptr == '\x01') && ((str_ptr[0x26] & 0x10U) != 0)) &&
               (*(uint16_t *)(uintptr_t)(str_ptr + 0x3e) != val_1)) &&
              (tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(str_ptr + 0x3e)), *reg_bx == '\0')) {
        *(uint16_t *)(uintptr_t)(str_ptr + 4) = *(uint16_t *)(uintptr_t)(str_ptr + 4) & 0xfffb;
        reg_bx = str_ptr;
        idx = tbc_call((const void *)acq_acq_sweep_c8ec0, val_1);
        *(uint16_t *)(uintptr_t)(str_ptr + 4) = *(uint16_t *)(uintptr_t)(str_ptr + 4) | idx << 2;
      }
      if ((val_1 & 0xf) == 0xf) {
        if (val_1 < *(uint16_t *)(uintptr_t)(0xb6a4)) {
          tbc_call((const void *)acq_mcu_bank_c62ac, val_1 + 1);
          frame_ptr = (char *)CONCAT22(val_2,reg_bx);
        }
      }
      else {
        frame_ptr = (char *)CONCAT22(val_2,str_ptr + 100);
      }
    }
    tbc_call((const void *)acq_acq_sweep_c91fd, val);
    tbc_call((const void *)acq_acq_sweep_c9522);
  }
  return;
}

/** @brief acq_acq_sweep_c8c1f @ c000:8c1f (phys 0xC8C1F, 0xC8C1F..0xC8E4E, 560 B) */
void acq_acq_sweep_c8c1f(uint32_t arg0,char *arg1)
{
    uint8_t flag = 0;
    int idx = 0;
    char * str_ptr = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)arg1;
    (void)flag;
    (void)idx;
    (void)str_ptr;
    (void)idx_1;
    (void)val;
    (void)slot;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  flag = *(uint8_t *)(uintptr_t)(idx_1 + 0x26);
  if ((flag & 1) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8e4f, arg1);
  }
  if ((flag & 2) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8e4f, arg1);
  }
  if ((flag & 4) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8e4f, arg1);
  }
  if ((flag & 8) != 0) {
    tbc_call((const void *)acq_acq_sweep_c8e4f, arg1);
  }
  if ((flag & 0x10) != 0) {
    if ((char *)(uintptr_t)*(uint16_t *)(uintptr_t)(idx_1 + 0x3e) == arg1) {
      tbc_call((const void *)acq_acq_sweep_c8e4f, arg1);
      tbc_call((const void *)acq_acq_sweep_c9190, arg1);
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffd;
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4);
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffb;
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | 4;
    }
    else {
      str_ptr = arg1;
      tbc_call((const void *)acq_mcu_bank_c62ac, (char *)(uintptr_t)*(uint16_t *)(uintptr_t)(idx_1 + 0x3e));
      slot = (char *)CONCAT22(val,str_ptr);
      if (*slot == '\0') {
        *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffb;
        idx = tbc_call((const void *)acq_acq_sweep_c8ec0, arg1);
        *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | idx << 2;
      }
      else if (*slot != '\x01') goto lbl;
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffd;
      idx = tbc_call((const void *)acq_acq_sweep_c8ec0, arg1);
      *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | idx << 1;
    }
  }
lbl:
  if ((flag & 0x20) != 0) {
    *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfff7;
    idx = tbc_call((const void *)acq_acq_sweep_c8ec0, arg1);
    *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | idx << 3;
  }
  return;
}

/** @brief acq_acq_sweep_c8e4f @ c000:8e4f (phys 0xC8E4F, 0xC8E4F..0xC8EBF, 113 B) */
void acq_acq_sweep_c8e4f(uint16_t arg0,uint32_t arg1,uint16_t arg2)
{
    int idx = 0;
    uint32_t val = 0;
    uint8_t flag = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)val;
    (void)flag;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
  idx = *(int *)(uintptr_t)(0xa798);
  tbc_call((const void *)acq_acq_sweep_c9190, arg0);
  val = *(uint32_t *)(uintptr_t)((arg2 & 0xfffc) + 0xb9c6);
  slot_1 = (uint16_t *)
             CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                      (uint16_t *)(uintptr_t)((int)(uintptr_t)val + (idx + 0x90) * 2 + 2));
  flag = (uint8_t)arg2 & 3;
  TBC_LO8(slot) = (uint8_t)*slot_1;
  TBC_HI8(slot) = (uint8_t)((uint16_t)*slot_1 >> 8);
  slot = CONCAT11(TBC_HI8(slot) | flag | 8,(uint8_t)slot | flag | 8);
  *slot_1 = slot;
  *(int *)(uintptr_t)((int)(uintptr_t)arg1 + 2) = idx;
  return;
}

/** @brief acq_acq_sweep_c8ec0 @ c000:8ec0 (phys 0xC8EC0, 0xC8EC0..0xC8FAB, 236 B) */
uint8_t acq_acq_sweep_c8ec0(uint16_t arg0,uint16_t arg1,int *arg2,uint16_t arg3)
{
    int idx = 0;
    uint32_t val = 0;
    uint8_t flag = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_1 = 0;
    uint8_t slot = 0;
    uint16_t slot_3 = 0;
    uint8_t slot_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)idx;
    (void)val;
    (void)flag;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
  flag = (uint8_t)arg3 & 3;
  slot_3 = 0;
  do {
    if (1 < slot_3) {
      idx = *(int *)(uintptr_t)(0xa798);
      *arg2 = idx;
      val = *(uint32_t *)(uintptr_t)((arg3 & 0xfffc) + 0xb9c6);
      slot_1 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                                   (uint8_t *)(uintptr_t)((int)(uintptr_t)val + (idx + 0x90) * 2 + 2));
      slot = *slot_1;
      slot_2 = 0;
lbl:
      tbc_call((const void *)acq_acq_sweep_c9190, arg0);
      *slot_1 = slot | flag | 8;
      return slot_2;
    }
    if (((int *)(uintptr_t)(arg2))[slot_3] != -0xd) {
      val = *(uint32_t *)(uintptr_t)((arg3 & 0xfffc) + 0xb9c6);
      slot_1 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                                   (uint8_t *)(uintptr_t)((int)(uintptr_t)val + (((int *)(uintptr_t)(arg2))[slot_3] + 0x90) * 2 + 3
                                           ));
      slot = *slot_1;
      if (((slot & 8) == 0) && ((slot == 0x10 || ((slot & 3) == flag)))) {
        slot_2 = 1;
        goto lbl;
      }
    }
    slot_3 = slot_3 + 1;
  } while( true );
}

/** @brief acq_mcu_bank_c8fac @ c000:8fac (phys 0xC8FAC, 0xC8FAC..0xC9171, 454 B) */
void acq_mcu_bank_c8fac(uint32_t arg0,uint16_t arg1,int arg2)
{
    uint8_t flag = 0;
    uint32_t val = 0;
    int idx = 0;
    uint8_t flag_1 = 0;
    uint16_t saved_si = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint8_t slot = 0;
    uint8_t * slot_3 = 0;
    uint8_t * slot_2 = 0;
    uint8_t * slot_1 = 0;
    uint16_t slot_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)flag;
    (void)val;
    (void)idx;
    (void)flag_1;
    (void)saved_si;
    (void)idx_1;
    (void)val_1;
    (void)val_2;
    (void)seg_ds;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot_4;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  flag = *(uint8_t *)(uintptr_t)(idx_1 + 2);
  flag_1 = flag & 3;
  if (arg2 == -0xf) {
    val = *(uint32_t *)(uintptr_t)((flag & 0xfffc) + 0xb9c6);
    slot_1 = (uint16_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                                 (uint16_t *)(uintptr_t)((int)(uintptr_t)val + (flag & 3) * 8 + 2));
    slot_4 = *slot_1;
    val = *(uint32_t *)(uintptr_t)((flag & 0xfffc) + 0xb9c6);
    slot_3 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                                 (uint8_t *)(uintptr_t)((int)(uintptr_t)val + (slot_4 + 0x90) * 2 + 2));
    for (; slot_4 <= *(uint16_t *)(uintptr_t)(0xa798); slot_4 = slot_4 + 1) {
      for (saved_si = 0; saved_si < 2; saved_si = saved_si + 1) {
        slot = *slot_3;
        if (((slot & 4) == 0) && ((slot == 0x10 || ((slot & 3) == flag_1)))) {
          if (saved_si == 1) {
            *slot_1 = slot_4 + 1;
          }
          else {
            *slot_1 = slot_4;
          }
          goto lbl;
        }
        slot_3 = (uint8_t *)CONCAT22(TBC_HI16(slot_3),(uint8_t *)(uintptr_t)(slot_3) + 1);
      }
    }
  }
  else {
    val = *(uint32_t *)(uintptr_t)((arg1 >> 6) * 4 + -0x4708);
    val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    idx = (int)(uintptr_t)val + ((arg1 & 0x3f) * 2 + 0x10) * 2;
    slot_2 = (uint16_t *)CONCAT22(val_2,(uint16_t *)(uintptr_t)(idx + 2));
    slot_4 = *(uint16_t *)(uintptr_t)(idx + 4);
    if ((slot_4 == 0xfff3) && (slot_4 = *slot_2, slot_4 == 0xfff3)) {
      slot_4 = *(uint16_t *)(uintptr_t)(0xa798);
      *(uint16_t *)(uintptr_t)(idx + 4) = slot_4;
    }
    val = *(uint32_t *)(uintptr_t)((flag & 0xfffc) + 0xb9c6);
    slot_3 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),
                                 (uint8_t *)(uintptr_t)((int)(uintptr_t)val + (slot_4 + 0x90) * 2 + 2));
    slot = *slot_3;
    saved_si = 0;
    if ((slot & 4) == 4) {
      tbc_call((const void *)oper_isr_handler_ca8be);
    }
  }
lbl:
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79c) * 2 + 0x5ef4) = slot_4;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa79c) * 2 + -0x792c) = arg1;
  *(int *)(uintptr_t)(0xa79c) = *(int *)(uintptr_t)(0xa79c) + 1;
  if (slot_4 == *(uint16_t *)(uintptr_t)(0xa798)) {
    tbc_call((const void *)acq_acq_sweep_c9172);
  }
  *(uint8_t *)(uintptr_t)(slot_4 + 0x7308) = *(uint8_t *)(uintptr_t)(slot_4 + 0x7308) | *(uint8_t *)(uintptr_t)(flag + 0xbb90);
  *(char *)(uintptr_t)(slot_4 + 0x63f0) = *(char *)(uintptr_t)(slot_4 + 0x63f0) + '\x01';
  *slot_3 = slot | flag_1 | 4;
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) & 0xfffe;
  *(uint16_t *)(uintptr_t)(idx_1 + 4) = *(uint16_t *)(uintptr_t)(idx_1 + 4) | saved_si;
  return;
}

/** @brief acq_acq_sweep_c9172 @ c000:9172 (phys 0xC9172, 0xC9172..0xC918F, 30 B) */
void acq_acq_sweep_c9172(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa798) + 0x63f0) = 0;
  *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa798) + 0x7308) = 0;
  *(int *)(uintptr_t)(0xa798) = *(int *)(uintptr_t)(0xa798) + 1;
  return;
}

/** @brief acq_acq_sweep_c9190 @ c000:9190 (phys 0xC9190, 0xC9190..0xC91FC, 109 B) */
void acq_acq_sweep_c9190(int arg0,int arg1,int arg2,uint16_t arg3,uint16_t arg4)
{
    uint32_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)seg_ds;
  val = *(uint32_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(0x63e7) * 4 + 0x63aa);
  *(int *)(uintptr_t)((int)(uintptr_t)val + (uint16_t)*(uint8_t *)(uintptr_t)(0x63e6) * 2) = arg2;
  *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a0) * 2 + -0x7588) = arg0 << 4 | arg4;
  if (arg4 == 7) {
    *(int *)(uintptr_t)(0xa79e) = *(int *)(uintptr_t)(0xa79e) + 1;
  }
  *(int *)(uintptr_t)(0xa7a0) = *(int *)(uintptr_t)(0xa7a0) + 1;
  *(int *)(uintptr_t)(0x63e6) = *(int *)(uintptr_t)(0x63e6) + 1;
  if (arg2 == *(int *)(uintptr_t)(0xa798)) {
    tbc_call((const void *)acq_acq_sweep_c9172);
  }
  *(uint8_t *)(uintptr_t)(arg2 + 0x7308) = *(uint8_t *)(uintptr_t)(arg2 + 0x7308) | *(uint8_t *)(uintptr_t)(arg1 + -0x4470);
  *(char *)(uintptr_t)(arg2 + 0x7308) = *(char *)(uintptr_t)(arg2 + 0x7308) + '\x01';
  return;
}

/** @brief acq_acq_sweep_c91fd @ c000:91fd (phys 0xC91FD, 0xC91FD..0xC9279, 125 B) */
void acq_acq_sweep_c91fd(int arg0,int arg1)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)seg_ds;
  if (1 < (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0xa79c) - arg0)) {
    tbc_call((const void *)acq_acq_sweep_c927a, *(int *)(uintptr_t)(0xa79c) - arg0);
  }
  val = *(int *)(uintptr_t)(0xa7a0) - arg1;
  if (1 < val) {
    if (val < 0x101) {
      tbc_call((const void *)acq_acq_sweep_c927a, val);
    }
    else {
      tbc_call((const void *)acq_acq_sweep_c93ad, val);
    }
  }
  return;
}

/** @brief acq_acq_sweep_c927a @ c000:927a (phys 0xC927A, 0xC927A..0xC93AC, 307 B) */
uint16_t acq_acq_sweep_c927a(uint16_t arg0,uint16_t *arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val_3 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint16_t val_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)word_ptr;
    (void)idx;
    (void)word_ptr_1;
    (void)val_3;
    (void)slot_1;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
    (void)val_4;
  val_2 = arg0;
  if ((arg0 != 0) && (arg0 != 1)) {
    word_ptr_1 = (uint16_t *)(uintptr_t)(arg2);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
    word_ptr = (uint16_t *)(uintptr_t)(arg1);
    val_4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
    if (arg0 == 2) {
      if (word_ptr_1[1] < *arg2) {
        val_3 = *arg1;
        *arg1 = word_ptr[1];
        word_ptr[1] = val_3;
      }
    }
    else {
      slot_3 = 3;
      for (slot_2 = 8; slot_2 < arg0 << 1; slot_2 = slot_2 << 1) {
        slot_3 = slot_3 + 1;
      }
      slot_2 = slot_2 - 1;
      for (slot = 1; slot < slot_3; slot = slot + 1) {
        slot_2 = slot_2 - 1 >> 1;
        for (slot_1 = slot_2; slot_1 < arg0; slot_1 = slot_1 + 1) {
          val = word_ptr[slot_1];
          val_1 = word_ptr_1[slot_1];
          idx = slot_1 - slot_2;
          do {
            if (word_ptr_1[idx] <= val_1) break;
            word_ptr[idx + slot_2] = word_ptr[idx];
            word_ptr_1[idx + slot_2] = word_ptr_1[idx];
            idx = idx - slot_2;
          } while (-1 < idx);
          word_ptr[idx + slot_2] = val;
          val_2 = idx + slot_2;
          word_ptr_1[idx + slot_2] = val_1;
        }
      }
    }
  }
  return val_2;
}

/** @brief acq_acq_sweep_c93ad @ c000:93ad (phys 0xC93AD, 0xC93AD..0xC9521, 372 B) */
void acq_acq_sweep_c93ad(uint16_t arg0,uint32_t arg1,uint32_t arg2)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint32_t val_2 = 0;
    uint32_t val_3 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)idx;
    (void)idx_1;
    (void)val_4;
    (void)val_5;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_4;
    (void)slot_3;
  slot = 3;
  for (slot_4 = 8; slot_4 < arg0 << 1; slot_4 = slot_4 << 1) {
    slot = slot + 1;
  }
  slot_4 = slot_4 - 1;
  slot_1 = 1;
  do {
    if (slot <= slot_1) {
      return;
    }
    slot_4 = slot_4 - 1 >> 1;
    for (slot_2 = slot_4; slot_2 < arg0; slot_2 = slot_2 + 1) {
      val_4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
      idx_1 = (int)(uintptr_t)arg1;
      val = *(uint16_t *)(uintptr_t)(slot_2 * 2 + idx_1);
      val_5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
      idx = (int)(uintptr_t)arg2;
      val_2 = *(uint32_t *)(uintptr_t)((slot_2 >> 8) * 4 + idx);
      val_1 = *(uint16_t *)(uintptr_t)((slot_2 & 0xff) * 2 + (int)(uintptr_t)val_2);
      slot_3 = slot_2 - slot_4;
      do {
        val_2 = *(uint32_t *)(uintptr_t)(idx + (uint16_t)(uintptr_t)TBC_HI8(slot_3) * 4);
        if (*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_2 + (slot_3 & 0xff) * 2) <= val_1) break;
        *(uint16_t *)(uintptr_t)(idx_1 + (slot_3 + slot_4) * 2) = *(uint16_t *)(uintptr_t)(idx_1 + slot_3 * 2);
        val_2 = *(uint32_t *)(uintptr_t)((uint16_t)(uintptr_t)TBC_HI8(slot_3) * 4 + idx);
        val_3 = *(uint32_t *)(uintptr_t)((slot_3 + slot_4 >> 8) * 4 + idx);
        *(uint16_t *)(uintptr_t)((slot_3 + slot_4 & 0xff) * 2 + (int)(uintptr_t)val_3) =
             *(uint16_t *)(uintptr_t)((slot_3 & 0xff) * 2 + (int)(uintptr_t)val_2);
        slot_3 = slot_3 - slot_4;
      } while (-1 < (int)(uintptr_t)slot_3);
      slot_3 = slot_3 + slot_4;
      *(uint16_t *)(uintptr_t)(idx_1 + slot_3 * 2) = val;
      val_2 = *(uint32_t *)(uintptr_t)((slot_3 >> 8) * 4 + idx);
      *(uint16_t *)(uintptr_t)((slot_3 & 0xff) * 2 + (int)(uintptr_t)val_2) = val_1;
    }
    slot_1 = slot_1 + 1;
  } while( true );
}

/** @brief acq_acq_sweep_c9522 @ c000:9522 (phys 0xC9522, 0xC9522..0xC955B, 57 B) */
void acq_acq_sweep_c9522(void)
{
    uint16_t seg_cs = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)seg_cs;
    (void)val;
    (void)val_1;
    (void)seg_ds;
  if (0x25a < *(uint16_t *)(uintptr_t)(0xa79a)) {
    seg_cs = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  val = seg_cs;
  if (0xf18 < *(uint16_t *)(uintptr_t)(0xa798)) {
    val = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
  }
  val_1 = val;
  if (0x1d2 < *(uint16_t *)(uintptr_t)(0xa79c)) {
    val_1 = 0xca77;
    tbc_call((const void *)oper_isr_handler_ca8be, val);
  }
  if (0xe90 < *(uint16_t *)(uintptr_t)(0xa7a0)) {
    tbc_call((const void *)oper_isr_handler_ca8be, val_1);
  }
  return;
}

/** @brief acq_acq_sweep_c955c @ c000:955c (phys 0xC955C, 0xC955C..0xC95A6, 75 B) */
int acq_acq_sweep_c955c(int arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
    (void)val;
    (void)val_1;
  val_1 = 0;
  val = 0xe;
  idx = *(int *)(uintptr_t)(arg0 * 2 + 0x416);
  tbc_call((const void *)crt_lrem_signed, idx,idx >> 0xf);
  idx = tbc_call((const void *)crt_lower_math32_c0e03, val,val_1);
  idx = idx + 0x800;
  if (idx < 0) {
    idx = 0;
  }
  else if (0xfff < idx) {
    idx = 0xfff;
  }
  return idx;
}

/** @brief acq_acq_sweep_c95a7 @ c955:0057 (phys 0xC95A7, 0xC95A7..0xC997E, 984 B) */
void acq_acq_sweep_c95a7(uint16_t arg0,uint32_t arg1)
{
    int idx = 0;
    uint16_t val = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)val;
    (void)idx_1;
    (void)idx_2;
    (void)val_1;
    (void)val_2;
    (void)seg_ds;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx = *(int *)(uintptr_t)((int)(uintptr_t)arg1 + 4);
  val = *(uint16_t *)(uintptr_t)(idx * 2 + 0x416);
  tbc_call((const void *)acq_acq_sweep_c9aed, idx);
  tbc_call((const void *)ipc_tb_solver_cffe3, 0x100);
  *(uint16_t *)(uintptr_t)(0x5edc) = 0x2d00;
  *(uint16_t *)(uintptr_t)(0x5ede) = 0x131;
  *(uint16_t *)(uintptr_t)(0x5ee0) = 0;
  tbc_call((const void *)acq_acq_sweep_c6cba, 0x5edc,seg_ds);
  tbc_call((const void *)acq_mcu_sync_d41f0, idx);
  tbc_call((const void *)acq_acq_sweep_c9c00, 1000);
  tbc_call((const void *)acq_mcu_sync_d3f99, idx);
  tbc_call((const void *)acq_mcu_sync_d3f72, idx);
  tbc_call((const void *)acq_acq_sweep_c9b17, idx);
  if (((slot != 0) && (idx_1 = tbc_call((const void *)acq_shm_arbiter_cc84e, 0x32), idx_1 < 0xf1)) && (-0xf1 < idx_1)) {
    for (slot_1 = 0; slot_1 < 2; slot_1 = slot_1 + 1) {
      tbc_call((const void *)acq_acq_sweep_c997f, idx);
      if (slot == 0) goto lbl_1;
    }
    for (slot_1 = 0; slot_1 < 2; slot_1 = slot_1 + 1) {
      tbc_call((const void *)acq_acq_sweep_c997f, idx);
      if (slot == 0) goto lbl_1;
    }
    tbc_call((const void *)acq_mcu_sync_d3f99, idx);
    tbc_call((const void *)acq_acq_sweep_c9b17, idx);
    tbc_call((const void *)acq_mcu_sync_d3f72, idx);
    tbc_call((const void *)acq_mcu_sync_d41f0, idx);
    tbc_call((const void *)acq_acq_sweep_c9c00, 1000);
    tbc_call((const void *)acq_acq_sweep_c9b17, idx);
    if (slot == 0) {
      for (slot_2 = 0; slot_2 < 10; slot_2 = slot_2 + 1) {
        tbc_call((const void *)acq_mcu_sync_d3f99, idx);
        tbc_call((const void *)acq_acq_sweep_c9b17, idx);
      }
    }
    else {
      tbc_call((const void *)acq_shm_arbiter_cc975, 200);
      tbc_call((const void *)acq_mcu_sync_d3f99, idx);
      tbc_call((const void *)acq_mcu_sync_d3f72, idx);
      tbc_call((const void *)acq_acq_sweep_c9b17, idx);
      if (slot != 0) {
        idx_1 = tbc_call((const void *)acq_shm_arbiter_cc84e, 0x14);
        tbc_call((const void *)acq_mcu_sync_d41f0, idx);
        tbc_call((const void *)acq_mcu_sync_d3f99, idx);
        tbc_call((const void *)acq_acq_sweep_c9c00, 1000);
        tbc_call((const void *)acq_acq_sweep_c9b17, idx);
        if ((slot != 0) && (idx_2 = tbc_call((const void *)acq_shm_arbiter_cc84e, 0x14), idx_2 != idx_1)) {
          val_1 = tbc_call((const void *)acq_acq_sweep_c73b9, 0x4000,0x333);
          *(uint16_t *)(uintptr_t)(idx * 2 + 0x416) = val_1;
          idx_1 = tbc_call((const void *)acq_acq_sweep_c9c2b, idx);
          if (idx_1 != 0) {
            tbc_call((const void *)acq_mcu_sync_d3f99, idx);
            tbc_call((const void *)acq_mcu_sync_d41f0, idx);
            tbc_call((const void *)acq_mcu_sync_d3f72, idx);
            tbc_call((const void *)acq_acq_sweep_c9c00, 1000);
            tbc_call((const void *)acq_acq_sweep_c9b17, idx);
            tbc_call((const void *)acq_acq_sweep_c9aed, idx);
            goto lbl;
          }
        }
      }
    }
  }
lbl_1:
  *(uint16_t *)(uintptr_t)(idx * 2 + 0x416) = val;
  tbc_call((const void *)acq_mcu_sync_d3f99, idx);
lbl:
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  return;
}

/** @brief acq_acq_sweep_c997f @ c000:997f (phys 0xC997F, 0xC997F..0xC9AEC, 366 B) */
uint16_t acq_acq_sweep_c997f(uint16_t arg0,uint16_t arg1,int arg2,int arg3,uint16_t *arg4)
{
    int idx = 0;
    uint16_t val = 0;
    bool flag = 0;
    uint16_t slot_4 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint16_t slot_3 = 0;
    int slot_2 = 0;
    int tmp_var = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)idx;
    (void)val;
    (void)flag;
    (void)slot_4;
    (void)slot_1;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
    (void)tmp_var;
  tbc_call((const void *)acq_mcu_sync_d3f72, arg0);
  tbc_call((const void *)acq_acq_sweep_c9b17, arg0);
  if (tmp_var != 0) {
    if (arg3 < 1) {
      slot_2 = tbc_call((const void *)acq_shm_arbiter_cc975, arg1);
    }
    else {
      slot_2 = tbc_call((const void *)acq_shm_arbiter_cc975, arg1);
    }
    idx = tbc_call((const void *)acq_acq_sweep_c9aed, arg0);
    slot_3 = idx + slot_2;
    tbc_call((const void *)acq_mcu_sync_d3f99, arg0);
    slot = 0;
    slot_4 = 0;
    slot_1 = 0;
    while ((slot_3 = slot_3 + arg3, -8000 < (int)(uintptr_t)slot_3 && ((int)(uintptr_t)slot_3 < 8000))) {
      tbc_call((const void *)acq_mcu_sync_d3f99, arg0);
      idx = tbc_call((const void *)acq_acq_sweep_c9b17, arg0);
      if (tmp_var == 0) break;
      if ((((0 < arg3) && (arg2 + 0x80 < idx)) ||
          ((arg3 < 0 && (idx < 0x80 - arg2)))) && (2 < slot)) {
        *arg4 = 1;
        val = tbc_call((const void *)acq_acq_sweep_c73b9, slot_4,slot_1);
        tbc_call((const void *)acq_mcu_sync_d3f99, arg0);
        return val;
      }
      if ((0x80 - arg2 <= idx) && (idx <= arg2 + 0x80)) {
        flag = CARRY2(slot_4,slot_3);
        slot_4 = slot_4 + slot_3;
        slot_1 = slot_1 + ((int)(uintptr_t)slot_3 >> 0xf) + (uint16_t)(uintptr_t)flag;
        slot = slot + 1;
      }
    }
  }
  *arg4 = 0;
  tbc_call((const void *)acq_mcu_sync_d3f99, arg0);
  return 0;
}

/** @brief acq_acq_sweep_c9aed @ c000:9aed (phys 0xC9AED, 0xC9AED..0xC9B16, 42 B) */
uint16_t acq_acq_sweep_c9aed(uint16_t arg0)
{
    uint32_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)seg_ds;
  val = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
  return *(uint16_t *)(uintptr_t)((arg0 & 3) * 10 + (int)(uintptr_t)val + 0x2a0a);
}

/** @brief acq_acq_sweep_c9b17 @ c000:9b17 (phys 0xC9B17, 0xC9B17..0xC9B83, 109 B) */
int acq_acq_sweep_c9b17(uint16_t arg0,uint16_t *arg1)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    int tmp_var = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)seg_ds;
    (void)tmp_var;
  idx = tbc_call((const void *)acq_acq_sweep_c9b84, arg0);
  if ((idx != 0) &&
     (val = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6),
     idx = tbc_call((const void *)acq_acq_sweep_c6ad0, (int)(uintptr_t)val + 3,(int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10)), idx == 0)) {
    *arg1 = 1;
    return tmp_var + 1 >> 1;
  }
  *arg1 = 0;
  return 0;
}

/** @brief acq_acq_sweep_c9b84 @ c000:9b84 (phys 0xC9B84, 0xC9B84..0xC9BE4, 97 B) */
uint16_t acq_acq_sweep_c9b84(uint16_t arg0)
{
    int idx = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)idx;
    (void)seg_cs;
    (void)seg_ds;
    (void)slot;
  slot = 0;
  while( true ) {
    if (5 < slot) {
      tbc_call((const void *)oper_isr_handler_ca8be, seg_cs);
      return 0;
    }
    tbc_call((const void *)acq_mcu_sync_d3f4b, arg0);
    tbc_call((const void *)acq_acq_sweep_c9e33, arg0);
    tbc_call((const void *)acq_cal_state_c774a, 0x5edc,seg_ds);
    idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
    if (idx == 0) break;
    seg_cs = 0xd3f4;
    tbc_call((const void *)acq_mcu_sync_d4045);
    slot = slot + 1;
  }
  return 1;
}

/** @brief acq_acq_sweep_c9be5 @ c000:9be5 (phys 0xC9BE5, 0xC9BE5..0xC9BFF, 27 B) */
int acq_acq_sweep_c9be5(int arg0)
{
    (void)arg0;
  if (arg0 < 0) {
    arg0 = -arg0;
  }
  return arg0;
}

/** @brief acq_acq_sweep_c9c00 @ c000:9c00 (phys 0xC9C00, 0xC9C00..0xC9C2A, 43 B) */
void acq_acq_sweep_c9c00(void)
{
    uint16_t val = 0;
    uint16_t reg_dx = 0;
    char sign_flag = 0;
    char ovf_flag = 0;
    uint32_t val_1 = 0;
    (void)val;
    (void)reg_dx;
    (void)sign_flag;
    (void)ovf_flag;
    (void)val_1;
  val = tbc_call((const void *)acq_task_service_cabb0);
  do {
    val_1 = tbc_call((const void *)acq_task_service_cabce, val,reg_dx);
    tbc_call((const void *)crt_noop_stub, val_1);
  } while (ovf_flag != sign_flag);
  return;
}

/** @brief acq_acq_sweep_c9c2b @ c000:9c2b (phys 0xC9C2B, 0xC9C2B..0xC9D26, 252 B) */
uint16_t acq_acq_sweep_c9c2b(uint16_t arg0)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint32_t val_1 = 0;
    int slot_1 = 0;
    int slot = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)seg_ds;
    (void)flag;
    (void)val_1;
    (void)slot_1;
    (void)slot;
  val_1 = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
  idx = (int)(uintptr_t)val_1;
  idx_1 = (int)(uintptr_t)(arg0 & 3) >> 1;
  if ((arg0 & 1) == 0) {
    slot = 0;
  }
  else {
    slot = 4;
  }
  slot_1 = (int)*(char *)(uintptr_t)(idx + idx_1 * 0x94 + slot * 0xe + 0x2a6e);
  if ((slot_1 < 1) && (-7 < slot_1)) {
    tbc_call((const void *)ipc_head_cal_cde6a, *(uint16_t *)(uintptr_t)(idx + idx_1 * 0x94 + slot * 0xe + 0x2a6c));
    val_1 = tbc_call((const void *)crt_lrem_signed, 4000,0);
    for (; flag = false, slot_1 != 0; slot_1 = slot_1 + 1) {
      val_1 = tbc_call((const void *)acq_acq_sweep_c739f, val_1);
    }
    tbc_call((const void *)crt_lower_math32_c0e2b, 0x7fff,0);
    if (flag) {
      val = 0;
    }
    else {
      idx = tbc_call((const void *)acq_acq_sweep_c955c, arg0);
      if ((idx == 0) || (idx == 0xfff)) {
        val = 0;
      }
      else {
        val = 1;
      }
    }
  }
  else {
    val = 0;
  }
  return val;
}

/** @brief acq_acq_sweep_c9d28 @ c000:9d28 (phys 0xC9D28, 0xC9D28..0xC9DA0, 121 B) */
uint16_t acq_acq_sweep_c9d28(int arg0,int arg1,int arg2)
{
    uint32_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)seg_ds;
    (void)flag;
  val = *(uint32_t *)(uintptr_t)((arg0 >> 2) * 4 + -0x463a);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  idx = (int)(uintptr_t)val;
  idx_1 = 0;
  while( true ) {
    if ((*(char *)(uintptr_t)(idx + 0x2ba4) == '\0') && (*(char *)(uintptr_t)(idx + 0x2ba5) == '\0')) {
      return 0;
    }
    if ((arg2 != 0) && (*(char *)(uintptr_t)(idx + 0x2ba4) == '\0')) break;
    if (*(char *)(uintptr_t)((arg0 >> 2) + -0x4492) == -1) {
      return 0;
    }
    flag = idx_1 == 0;
    idx_1 = idx_1 + -1;
    if (flag) {
      if (arg1 == 0) {
        return 1;
      }
      idx_1 = 0x3b;
      arg1 = arg1 + -1;
    }
  }
  return 0;
}

/** @brief acq_acq_sweep_c9da1 @ c000:9da1 (phys 0xC9DA1, 0xC9DA1..0xC9E09, 104 B) */
uint16_t acq_acq_sweep_c9da1(int arg0)
{
    uint32_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    int slot = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)seg_ds;
    (void)flag;
    (void)slot;
  val = *(uint32_t *)(uintptr_t)((arg0 >> 2) * 4 + -0x463a);
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  idx = (int)(uintptr_t)val;
  slot = 9000;
  idx_1 = 0;
  while ((*(char *)(uintptr_t)(idx + 0x2ba4) == '\b' || (*(char *)(uintptr_t)(idx + 0x2ba5) == '\b'))) {
    if (*(char *)(uintptr_t)((arg0 >> 2) + -0x4492) == -1) {
      return 1;
    }
    flag = idx_1 == 0;
    idx_1 = idx_1 + -1;
    if (flag) {
      if (slot == 0) {
        return 1;
      }
      idx_1 = 0x3b;
      slot = slot + -1;
    }
  }
  return 0;
}

/** @brief acq_acq_sweep_c9e0a @ c000:9e0a (phys 0xC9E0A, 0xC9E0A..0xC9E32, 41 B) */
void acq_acq_sweep_c9e0a(int arg0)
{
    int idx = 0;
    (void)arg0;
    (void)idx;
  idx = tbc_call((const void *)acq_acq_sweep_c9d28, arg0);
  if (idx != 0) {
    tbc_call((const void *)acq_mcu_sync_d3aa0, arg0 >> 2);
  }
  return;
}

/** @brief acq_acq_sweep_c9e33 @ c000:9e33 (phys 0xC9E33, 0xC9E33..0xC9E5B, 41 B) */
void acq_acq_sweep_c9e33(int arg0)
{
    int idx = 0;
    (void)arg0;
    (void)idx;
  idx = tbc_call((const void *)acq_acq_sweep_c9d28, arg0);
  if (idx != 0) {
    tbc_call((const void *)acq_mcu_sync_d3aa0, arg0 >> 2);
  }
  return;
}

/** @brief acq_acq_sweep_c9e5c @ c000:9e5c (phys 0xC9E5C, 0xC9E5C..0xC9E83, 40 B) */
void acq_acq_sweep_c9e5c(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 2) = arg0 << 1;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x162) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0xe000;
  return;
}

/** @brief acq_acq_sweep_c9e84 @ c000:9e84 (phys 0xC9E84, 0xC9E84..0xC9E93, 16 B) */
void acq_acq_sweep_c9e84(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x162) + 6) = 0x4000;
  return;
}

/** @brief acq_acq_sweep_c9e94 @ c000:9e94 (phys 0xC9E94, 0xC9E94..0xC9EB6, 35 B) */
void acq_acq_sweep_c9e94(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x166) + 2) = 20000;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x166) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x166) + 6) = 0xe001;
  return;
}

/** @brief acq_mcu_bank_c9eb8 @ c000:9eb8 (phys 0xC9EB8, 0xC9EB8..0xC9FD7, 288 B) */
void acq_mcu_bank_c9eb8(uint16_t arg0,uint16_t *arg1)
{
    uint16_t * word_ptr = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    int idx_1 = 0;
    uint16_t val_2 = 0;
    uint8_t ret_dh = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)word_ptr;
    (void)int_ptr;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)idx_1;
    (void)val_2;
    (void)ret_dh;
    (void)val_3;
    (void)seg_ds;
    (void)val_4;
  if (*(char *)(uintptr_t)(((int)(uintptr_t)arg0 >> 2) + -0x4492) != -1) {
    val_2 = arg0 & 0xfffc;
    val_3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(val_2 + 0xb9c6) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(val_2 + 0xb9c6);
    if ((*(int *)(uintptr_t)(idx + 0x2804) == -0x532) || (*(int *)(uintptr_t)(idx + 0x2804) == -0x532)) {
      val_1 = tbc_call((const void *)acq_task_service_cabb0);
      *(uint16_t *)(uintptr_t)(0xb248) = val_1;
      *(uint16_t *)(uintptr_t)(0xb24a) = val_2;
      if (*(char *)(uintptr_t)(idx + 0x2ba4) != '\0') {
        tbc_call((const void *)acq_acq_sweep_c9e0a, arg0);
      }
      val_4 = tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xb248),*(uint16_t *)(uintptr_t)(0xb24a));
      word_ptr = (uint16_t *)(uintptr_t)(0xb280);
      val_2 = *word_ptr;
      *word_ptr = *word_ptr + (uint16_t)(uintptr_t)val_4;
      *(int *)(uintptr_t)(0xb282) =
           *(int *)(uintptr_t)(0xb282) + (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10) + (uint16_t)(uintptr_t)CARRY2(val_2,(uint16_t)(uintptr_t)val_4);
      *(int *)(uintptr_t)(0xb2c8) = *(int *)(uintptr_t)(0xb2c8) + 1;
      idx_1 = tbc_call((const void *)acq_task_service_ca022, idx + 0x2ba8,val_3);
      if (idx_1 == 0) {
        val_1 = CONCAT11(ret_dh,(char)*arg1);
        *(uint8_t *)(uintptr_t)(idx + 0x2ba4) = (char)*arg1;
        *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(((int)(uintptr_t)arg0 >> 2) * 4 + -0x45b2) = 0x1144;
        if (*(int *)(uintptr_t)(0xb884) != 0) {
          val_3 = tbc_call((const void *)acq_task_service_cabb0);
          *(uint16_t *)(uintptr_t)(0xb248) = val_3;
          *(uint16_t *)(uintptr_t)(0xb24a) = val_1;
          tbc_call((const void *)acq_acq_sweep_c9e33, arg0);
          val_2 = *arg1;
          if (0x3b < val_2) {
            tbc_call((const void *)oper_isr_handler_ca8be, 0xc9d2);
          }
          val_4 = tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xb248),*(uint16_t *)(uintptr_t)(0xb24a));
          word_ptr = (uint16_t *)(uintptr_t)(val_2 * 4 + 0x5d74);
          val = *word_ptr;
          *word_ptr = *word_ptr + (uint16_t)(uintptr_t)val_4;
          int_ptr = (int *)(uintptr_t)(val_2 * 4 + 0x5d76);
          *int_ptr = *int_ptr + (int)(uintptr_t)((uint32_t)(uintptr_t)val_4 >> 0x10) + (uint16_t)(uintptr_t)CARRY2(val,(uint16_t)(uintptr_t)val_4);
          int_ptr = (int *)(uintptr_t)(val_2 * 2 + 0x5e64);
          *int_ptr = *int_ptr + 1;
        }
      }
      else {
        tbc_call((const void *)acq_acq_sweep_c9fd8, arg0);
      }
    }
    else {
      tbc_call((const void *)acq_acq_sweep_c9fd8, arg0);
    }
  }
  return;
}

/** @brief acq_acq_sweep_c9fd8 @ c000:9fd8 (phys 0xC9FD8, 0xC9FD8..0xCA021, 74 B) */
void acq_acq_sweep_c9fd8(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if ((arg0 < 0) || (0x87 < arg0)) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  tbc_call((const void *)acq_mcu_sync_d3aa0, arg0 >> 2);
  return;
}

/** @brief acq_task_service_ca022 @ c000:a022 (phys 0xCA022, 0xCA022..0xCA06D, 76 B) */
uint16_t acq_task_service_ca022(int *arg0,uint16_t arg1,int *arg2)
{
    bool flag = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    int idx = 0;
    int * int_ptr_1 = 0;
    int * int_ptr_2 = 0;
    int * int_ptr_3 = 0;
    int * int_ptr_4 = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    bool flag_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)flag;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)idx;
    (void)int_ptr_1;
    (void)int_ptr_2;
    (void)int_ptr_3;
    (void)int_ptr_4;
    (void)int_ptr;
    (void)val;
    (void)flag_1;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
  int_ptr_1 = (int *)(uintptr_t)(arg2);
  flag_1 = true;
  val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*arg2 + -0x4370);
  val_2 = val_1;
  int_ptr_2 = int_ptr_1;
  int_ptr_4 = arg0;
  idx = 2;
  do {
    for (; val_3 = val_1, int_ptr_3 = int_ptr_1, int_ptr = arg0, val_2 != 0; val_2 = val_2 - 1) {
      *int_ptr_4 = *int_ptr_2;
      int_ptr_2 = int_ptr_2 + 1;
      int_ptr_4 = int_ptr_4 + 1;
    }
    do {
      if (val_3 == 0) break;
      flag_1 = *int_ptr_3 == *int_ptr;
      val_3 = val_3 - 1;
      int_ptr_3 = int_ptr_3 + 1;
      int_ptr = int_ptr + 1;
    } while (flag_1);
    if (flag_1) {
      return 0;
    }
    g_ram_bbe2 = g_ram_bbe2 + 1;
    flag_1 = idx + -1 == 0;
    flag = idx < 1;
    val_2 = val_1;
    int_ptr_2 = int_ptr_1;
    int_ptr_4 = arg0;
    idx = idx + -1;
    if (flag) {
      return val_1;
    }
  } while( true );
}

/** @brief exec_ipc_poll_and_apply_impl @ c000:a06e (phys 0xCA06E, 0xCA06E..0xCA14B, 222 B) */
uint16_t exec_ipc_poll_and_apply_impl(int arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
  val_1 = 0;
  while (*(int *)(uintptr_t)(0xa828) != 0) {
    val = tbc_call((const void *)exec_ipc_dispatch_one_impl);
    val_1 = val_1 | val;
  }
  if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
    slot_1 = 0;
    slot = 0;
    while (*(char *)(uintptr_t)(0xa7b6) == '\0') {
      if (*(int *)(uintptr_t)(0xa828) == 0) {
        slot_1 = slot_1 + 1;
        if (slot_1 == 3000) {
          slot_1 = 0;
          slot = 0;
          tbc_call((const void *)mcu_sync_all_impl);
        }
      }
      else {
        val = tbc_call((const void *)exec_ipc_dispatch_one_impl);
        val_1 = val_1 | val;
        slot = slot + 1;
        if (slot == 200) {
          slot_1 = 0;
          slot = 0;
          tbc_call((const void *)mcu_sync_all_impl);
        }
      }
    }
    if (*(char *)(uintptr_t)(0xc0a) != '\0') {
      *(uint8_t *)(uintptr_t)(0xc0a) = 0;
      val_1 = 2;
    }
  }
  if ((val_1 != 0) && (arg0 != 0)) {
    if ((val_1 & 2) == 0) {
      if ((val_1 & 8) == 0) {
        tbc_call((const void *)acq_mcu_bank_d405c);
      }
      if ((val_1 & 4) != 0) {
        tbc_call((const void *)ipc_sys_hs_cd823);
      }
    }
    else {
      tbc_call((const void *)acq_ipc_ring_c7a6a);
      if (*(char *)(uintptr_t)(0xa7b4) != '\0') {
        tbc_call((const void *)mcu_sync_all_impl);
      }
    }
  }
  return val_1;
}

/** @brief oper_main_rtos_task_impl @ c000:a14c (phys 0xCA14C, 0xCA14C..0xCA458, 781 B) */
void oper_main_rtos_task_impl(void)
{
    uint8_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t ret_dx = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    char ch = 0;
    char ch_1 = 0;
    uint16_t val_4 = 0;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)ret_dx;
    (void)val_2;
    (void)val_3;
    (void)seg_ds;
    (void)ch;
    (void)ch_1;
    (void)val_4;
  tbc_call((const void *)acq_init_cfg_c5cc6);
  val = tbc_call((const void *)rtos_int1f_wrapper_c1801, 0,0);
  *(uint8_t *)(uintptr_t)(0xa821) = val;
  tbc_call((const void *)rtos_int1f_wrapper_c199d, 2);
  tbc_call((const void *)rtos_int1f_wrapper_c199d, 4);
  tbc_call((const void *)rtos_int1f_wrapper_c199d, 1);
  tbc_call((const void *)exec_ipc_lower_transport_cb82d);
  tbc_call((const void *)rtos_int1f_wrapper_c1856, 0x60);
  tbc_call((const void *)rtos_int1f_wrapper_c1856, 1);
  tbc_call((const void *)rtos_int1f_wrapper_c1856, 0xf8);
  while (*(int *)(uintptr_t)(0xa7c0) == 0) {
    if (*(int *)(uintptr_t)(0xa828) != 0) {
      tbc_call((const void *)exec_ipc_dispatch_one_impl);
    }
  }
  tbc_call((const void *)rtos_int1f_wrapper_c1856, 0xff);
  tbc_call((const void *)rtos_int1f_wrapper_c1856, 0xf0);
  tbc_call((const void *)rtos_int1f_wrapper_c1849);
  tbc_call((const void *)mcu_sync_all_impl);
  tbc_call((const void *)mcu_post_init_impl);
  tbc_call((const void *)cal_service_check_impl);
  val_2 = 0x12;
lbl:
  do {
    val_3 = 0xca06;
    tbc_call((const void *)acq_start_sweep_impl);
    while( true ) {
      do {
        while( true ) {
          do {
            while( true ) {
              if (*(int *)(uintptr_t)(0xa828) != 0) {
                val_3 = 0xca06;
                val_1 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1);
                if (val_1 != 0) {
                  val_2 = val_2 | val_1;
                  goto lbl;
                }
              }
              if (*(int *)(uintptr_t)(0xee) == 1) break;
              if (*(int *)(uintptr_t)(0xb238) == 0) {
                tbc_call((const void *)cal_service_check_impl);
              }
              val_3 = 0xca06;
              tbc_call((const void *)acq_idle_service_impl);
            }
            if (*(int *)(uintptr_t)(0xb6aa) == 0) {
              tbc_call((const void *)oper_isr_handler_ca8be, val_3);
            }
            if ((val_2 & 0x12) != 0) {
              *(uint16_t *)(uintptr_t)(0xa7a8) = 0;
              *(uint16_t *)(uintptr_t)(0xa7a6) = 0;
              *(uint16_t *)(uintptr_t)(0xa7ac) = 0;
              *(uint16_t *)(uintptr_t)(0xa7aa) = 0;
              *(uint16_t *)(uintptr_t)(0xb8ee) = 0xffff;
            }
            ch_1 = '\0';
            ch = *(int *)(uintptr_t)(0xa44) < 0;
            val = *(int *)(uintptr_t)(0xa44) == 0;
            if (!(bool)val) {
              val_4 = 3;
              val_3 = 0xd40;
              tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0xa4c),*(uint16_t *)(uintptr_t)(0xa4e));
              tbc_call((const void *)crt_noop_stub, val_3,val_4);
              if ((bool)val || ch_1 != ch) {
                val_3 = ret_dx;
                val_2 = tbc_call((const void *)ipc_tb_solver_d0180);
                if (val_2 != 0) {
                  val_4 = tbc_call((const void *)acq_task_service_cabb0);
                  *(uint16_t *)(uintptr_t)(0xa4c) = val_4;
                  *(uint16_t *)(uintptr_t)(0xa4e) = val_3;
                  goto lbl;
                }
                val_4 = tbc_call((const void *)acq_task_service_cabb0);
                *(uint16_t *)(uintptr_t)(0xa4c) = val_4;
                *(uint16_t *)(uintptr_t)(0xa4e) = val_3;
              }
            }
            tbc_call((const void *)acq_shm_arbiter_cc3fd);
            if (*(int *)(uintptr_t)(0xa7ae) == 0) {
              tbc_call((const void *)acq_init_cfg_c6366);
              tbc_call((const void *)acq_task_service_cac05);
            }
            tbc_call((const void *)acq_acq_sweep_c6f86);
            val_2 = tbc_call((const void *)acq_acq_sweep_c708f);
            if (val_2 != 0) goto lbl;
            if (0 < *(int *)(uintptr_t)(0xa7b2)) {
              tbc_call((const void *)acq_task_service_cb697);
            }
            val_3 = 0xca06;
            tbc_call((const void *)acq_mcu_bank_ca708, 0);
            if (*(int *)(uintptr_t)(0xa7ae) == 0) {
              if (0 < *(int *)(uintptr_t)(0xa7b0)) {
                val_3 = 0xc636;
                val_2 = tbc_call((const void *)acq_channel_sweep_loop_impl);
                if (val_2 != 0) goto lbl;
              }
              if (0 < *(int *)(uintptr_t)(0xa7b2)) {
                val_3 = 0xcac0;
                val_2 = tbc_call((const void *)acq_task_service_caf03);
                if (val_2 != 0) {
                  if ((val_2 & 0x12) == 0) {
                    *(int *)(uintptr_t)(0xa7aa) = *(int *)(uintptr_t)(0xa7aa) - *(int *)(uintptr_t)(0xa7b0);
                  }
                  goto lbl;
                }
              }
            }
            else {
              val_3 = 0xcc3f;
              val_2 = tbc_call((const void *)acq_ipc_ring_cc4da);
              if (val_2 != 0) goto lbl;
            }
            if (*(int *)(uintptr_t)(0xa7b0) == 0) {
              val_3 = 0xca06;
              tbc_call((const void *)mcu_sync_all_impl);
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
              tbc_call((const void *)acq_task_service_cb1a1, *(uint16_t *)(uintptr_t)(0xa7a0));
              val_1 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1);
              if ((val_1 != 0) && (val_2 = val_2 | val_1, (val_2 & 0x12) != 0)) goto lbl;
            }
          }
          *(uint16_t *)(uintptr_t)(0xee) = 0;
          *(uint16_t *)(uintptr_t)(0xec) = 1;
          *(uint8_t *)(uintptr_t)(0xa7b7) = 0;
          val_3 = 0xd0fc;
          tbc_call((const void *)ipc_run_state_d1000);
        }
      } while (*(char *)(uintptr_t)(0xa7b4) == '\0');
      if (*(uint16_t *)(uintptr_t)(0xa79e) < *(uint16_t *)(uintptr_t)(0xa7a0)) {
        while (*(uint16_t *)(uintptr_t)(0xa7bc) <= *(uint16_t *)(uintptr_t)(0xb6a6)) {
          tbc_call((const void *)acq_task_service_cb3fa);
          val_3 = 0xca06;
          tbc_call((const void *)exec_ipc_poll_and_apply_impl, 0);
          if ((*(char *)(uintptr_t)(0xa7b4) == '\0') || (*(char *)(uintptr_t)(0xc0b) != '\0')) {
            tbc_call((const void *)acq_ipc_ring_c7a6a);
            val_2 = 0x12;
            goto lbl;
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
    idx = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1);
    val_2 = idx + 0x12;
  } while( true );
}

/** @brief acq_start_sweep_impl @ c000:a45d (phys 0xCA45D, 0xCA45D..0xCA4E7, 139 B) */
void acq_start_sweep_impl(void)
{
    char * reg_bx = 0;
    uint16_t val = 0;
    char * str_ptr = 0;
    uint16_t seg_es = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    char * frame_ptr_1 = 0;
    char * frame_ptr = 0;
    (void)reg_bx;
    (void)val;
    (void)str_ptr;
    (void)seg_es;
    (void)val_1;
    (void)seg_ds;
    (void)frame_ptr_1;
    (void)frame_ptr;
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(0xb6a6));
  frame_ptr = (char *)CONCAT22(seg_es,reg_bx);
  val = *(uint16_t *)(uintptr_t)(0xb6a6);
  do {
    if ((int)(uintptr_t)val < 0) {
      return;
    }
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
    str_ptr = (char *)(uintptr_t)(frame_ptr);
    if (*frame_ptr == '\0') {
      (str_ptr + 0x20)[0] = -7;
      (str_ptr + 0x20)[1] = -1;
lbl:
      if (str_ptr[0x26] != '\0') {
        tbc_call((const void *)acq_acq_sweep_c688a, str_ptr + 0x4e,val_1);
      }
    }
    else if (*frame_ptr == '\x01') goto lbl;
    if ((val & 0xf) == 0) {
      if (0 < (int)(uintptr_t)val) {
        tbc_call((const void *)acq_mcu_bank_c62ac, val - 1);
        frame_ptr = (char *)CONCAT22(val_1,reg_bx);
      }
    }
    else {
      frame_ptr = (char *)CONCAT22(val_1,str_ptr + -100);
    }
    val = val - 1;
  } while( true );
}

/** @brief acq_task_service_ca4e8 @ c000:a4e8 (phys 0xCA4E8, 0xCA4E8..0xCA61C, 309 B) */
void acq_task_service_ca4e8(void)
{
    uint8_t val = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t ret_dx = 0;
    uint16_t ret_dx_0 = 0;
    uint16_t ret_dx_1 = 0;
    uint16_t seg_ds = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_5 = 0;
    uint16_t val_6 = 0;
    uint16_t val_7 = 0;
    uint16_t val_1 = 0;
    (void)val;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)ret_dx;
    (void)ret_dx_0;
    (void)ret_dx_1;
    (void)seg_ds;
    (void)ch;
    (void)ch_1;
    (void)val_5;
    (void)val_6;
    (void)val_7;
    (void)val_1;
  tbc_call((const void *)acq_init_cfg_c5cc6);
  val = tbc_call((const void *)rtos_int1f_wrapper_c1801, 0,0);
  *(uint8_t *)(uintptr_t)(0xa81f) = val;
  *(uint16_t *)(uintptr_t)(0xa822) = 1;
  if (*(int *)(uintptr_t)(0x10c) != 0) {
    val_5 = tbc_call((const void *)tb_strobe_delay_c35b3, 10);
    val_7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
    ch_1 = '\0';
    ch = (int)(uintptr_t)val_5 < 0;
    val = (int)(uintptr_t)val_5 == 0;
    if ((bool)val) {
      val_2 = tbc_call((const void *)acq_task_service_cabb0);
      val_3 = val_2;
      val_4 = val_7;
      tbc_call((const void *)tb_strobe_delay_c2d34, val_2,val_7,val_2,val_7);
      while( true ) {
        do {
          tbc_call((const void *)acq_task_service_ca61f, val_2,val_7);
          val_1 = 0x131;
          val_6 = 0x2d00;
          tbc_call((const void *)acq_task_service_cabce, val_2,val_7);
          tbc_call((const void *)crt_noop_stub, val_6,val_1);
        } while (!(bool)val && ch_1 == ch);
        val_5 = tbc_call((const void *)tb_strobe_delay_c35b3, 10);
        val_7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
        if (((int)(uintptr_t)val_5 == 1) || (*(int *)(uintptr_t)(0x10c) == 0)) break;
        val_2 = tbc_call((const void *)acq_task_service_cabb0);
        ch_1 = '\0';
        ch = '\0';
        val = 1;
        val_1 = 0x393;
        val_6 = 0x8700;
        tbc_call((const void *)acq_task_service_cabce, val_3,val_4);
        tbc_call((const void *)crt_noop_stub, val_6,val_1);
      }
    }
    *(uint16_t *)(uintptr_t)(0xc02a) = 1;
    do {
      while( true ) {
        val_3 = val_7;
        tbc_call((const void *)acq_task_service_ca61f);
        ch_1 = '\0';
        ch = *(int *)(uintptr_t)(0x10e) < 0;
        if (0 < *(int *)(uintptr_t)(0x10e)) break;
        ch_1 = '\0';
        ch = *(int *)(uintptr_t)(0x10e) < 0;
        val = *(int *)(uintptr_t)(0x10e) == 0;
        val_7 = val_3;
        if ((bool)ch) {
          val_4 = tbc_call((const void *)acq_task_service_cabb0);
          do {
            val_2 = 0;
            val_7 = 20000;
            tbc_call((const void *)acq_task_service_cabce, val_4,val_3);
            tbc_call((const void *)crt_noop_stub, val_7,val_2);
            val_7 = ret_dx_1;
          } while (!(bool)val && ch_1 == ch);
        }
      }
      val_5 = tbc_call((const void *)acq_task_service_cabce, *(uint16_t *)(uintptr_t)(0x5d68),*(uint16_t *)(uintptr_t)(0x5d6a));
      tbc_call((const void *)crt_noop_stub, val_5);
      val_7 = ret_dx;
      if (ch_1 == ch) {
        tbc_call((const void *)timebase_bg_calibration_impl, *(uint16_t *)(uintptr_t)(0x122));
        val_7 = ret_dx_0;
        val_3 = tbc_call((const void *)acq_task_service_cabb0);
        *(uint16_t *)(uintptr_t)(0x5d68) = val_3;
        *(uint16_t *)(uintptr_t)(0x5d6a) = val_7;
      }
    } while( true );
  }
  tbc_call((const void *)tb_strobe_delay_c2d34);
  tbc_call((const void *)tb_strobe_delay_c365e);
  do {
    tbc_call((const void *)acq_task_service_ca61f);
  } while( true );
}

/** @brief acq_task_service_ca61f @ c000:a61f (phys 0xCA61F, 0xCA61F..0xCA64F, 49 B) */
void acq_task_service_ca61f(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)oper_isr_handler_ca8b5);
  tbc_call((const void *)rtos_int1f_wrapper_c1817, 4);
  *(uint16_t *)(uintptr_t)(0xa822) = 0;
  tbc_call((const void *)rtos_int1f_wrapper_c199d, 3);
  tbc_call((const void *)crt_lower_rtos_call_c0f29, 3);
  tbc_call((const void *)oper_isr_handler_ca8b7);
  *(uint16_t *)(uintptr_t)(0xa822) = 1;
  return;
}

/** @brief acq_task_service_ca650 @ c000:a650 (phys 0xCA650, 0xCA650..0xCA68B, 60 B) */
void acq_task_service_ca650(void)
{
    uint16_t * word_ptr = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    (void)word_ptr;
    (void)int_ptr;
    (void)val;
    (void)seg_ds;
    (void)flag;
  tbc_call((const void *)acq_init_cfg_c5cc6);
  do {
    word_ptr = (uint16_t *)(uintptr_t)(0x5d70);
    val = *word_ptr;
    *word_ptr = *word_ptr + 1;
    int_ptr = (int *)(uintptr_t)(0x5d72);
    *int_ptr = *int_ptr + (uint16_t)(uintptr_t)(0xfffe < val);
    flag = *int_ptr == 0;
    tbc_call((const void *)crt_lower_math32_c0e2b, 0,0);
    if (flag) {
      word_ptr = (uint16_t *)(uintptr_t)(0x5d6c);
      val = *word_ptr;
      *word_ptr = *word_ptr + 1;
      *(int *)(uintptr_t)(0x5d6e) = *(int *)(uintptr_t)(0x5d6e) + (uint16_t)(uintptr_t)(0xfffe < val);
    }
    tbc_call((const void *)oper_isr_handler_ca8b7);
    tbc_call((const void *)rtos_int1f_wrapper_c1849);
  } while( true );
}

/** @brief acq_idle_service_impl @ c000:a68e (phys 0xCA68E, 0xCA68E..0xCA69F, 18 B) */
void acq_idle_service_impl(void)
{
  tbc_call((const void *)mcu_sync_all_impl);
  tbc_call((const void *)acq_mcu_bank_ca708, 0);
  return;
}

/** @brief acq_task_service_ca6a0 @ c000:a6a0 (phys 0xCA6A0, 0xCA6A0..0xCA6B1, 18 B) */
void acq_task_service_ca6a0(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0xa822) != 0) {
    tbc_call((const void *)mcu_sync_all_impl);
  }
  return;
}

/** @brief mcu_sync_all_impl @ c000:a6b2 (phys 0xCA6B2, 0xCA6B2..0xCA6CC, 27 B) */
void mcu_sync_all_impl(void)
{
  tbc_call((const void *)rtos_int1f_wrapper_c1817, 3);
  tbc_call((const void *)crt_lower_rtos_call_c0f29, 4);
  tbc_call((const void *)rtos_int1f_wrapper_c199d, 4);
  return;
}

/** @brief acq_task_service_ca6cd @ c000:a6cd (phys 0xCA6CD, 0xCA6CD..0xCA6E8, 28 B) */
void acq_task_service_ca6cd(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0xa822) == 0) {
    tbc_call((const void *)rtos_int1f_wrapper_c199d, 4);
  }
  else {
    tbc_call((const void *)mcu_sync_all_impl);
  }
  return;
}

/** @brief acq_task_service_ca6e9 @ c000:a6e9 (phys 0xCA6E9, 0xCA6E9..0xCA707, 31 B) */
void acq_task_service_ca6e9(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0x63ee) == 0) {
    tbc_call((const void *)acq_task_service_ca6a0);
  }
  else {
    tbc_call((const void *)acq_task_service_ca6cd);
  }
  tbc_call((const void *)acq_mcu_bank_d405c);
  return;
}

/** @brief acq_mcu_bank_ca708 @ c000:a708 (phys 0xCA708, 0xCA708..0xCA74B, 68 B) */
void acq_mcu_bank_ca708(int arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
  for (idx = *(int *)(uintptr_t)(0xb9c4); -1 < idx; idx = idx + -1) {
    if ((*(int *)(uintptr_t)(idx * 2 + -0x451a) != 0) || (arg0 != 0)) {
      tbc_call((const void *)acq_mcu_sync_d41a6, *(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + idx * 2) << 2);
    }
  }
  return;
}

/** @brief mcu_post_init_impl @ c000:a74c (phys 0xCA74C, 0xCA74C..0xCA776, 43 B) */
void mcu_post_init_impl(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  for (idx = *(int *)(uintptr_t)(0xb9c4); -1 < idx; idx = idx + -1) {
    tbc_call((const void *)acq_mcu_sync_d435f, *(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + idx * 2) << 2);
  }
  return;
}

/** @brief acq_task_service_cabb0 @ c000:abb0 (phys 0xCABB0, 0xCABB0..0xCABCD, 30 B) */
int acq_task_service_cabb0(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  do {
  } while (*(int *)(uintptr_t)(0xb242) != *(int *)(uintptr_t)(0xb242));
  return *(int *)(uintptr_t)(0xb242) * 10000 + (*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x166) >> 1);
}

/** @brief acq_task_service_cabce @ c000:abce (phys 0xCABCE, 0xCABCE..0xCABE8, 27 B) */
uint32_t acq_task_service_cabce(uint16_t arg0,int arg1)
{
    uint16_t val = 0;
    int reg_dx = 0;
    int idx = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)reg_dx;
    (void)idx;
  val = tbc_call((const void *)acq_task_service_cabb0);
  idx = (reg_dx - arg1) - (uint16_t)(uintptr_t)(val < arg0);
  if ((SBORROW2(reg_dx,arg1) != SBORROW2(reg_dx - arg1,(uint16_t)(uintptr_t)(val < arg0))) == idx < 0) {
    return CONCAT22(idx,val - arg0);
  }
  return CONCAT22(idx + 10000,val - arg0);
}

/** @brief acq_task_service_cabe9 @ c000:abe9 (phys 0xCABE9, 0xCABE9..0xCAC04, 28 B) */
int acq_task_service_cabe9(int arg0,int arg1,int arg2)
{
    int idx = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
  idx = (int)(uintptr_t)((long)(uintptr_t)arg2 * (long)(uintptr_t)arg0);
  return (((int)(uintptr_t)((uint32_t)(uintptr_t)((long)(uintptr_t)arg2 * (long)(uintptr_t)arg0) >> 0x10) << 1 | (uint16_t)(uintptr_t)(idx < 0)) << 1 |
         (uint16_t)(uintptr_t)(idx << 1 < 0)) + arg1;
}

/** @brief acq_task_service_cac05 @ c000:ac05 (phys 0xCAC05, 0xCAC05..0xCAF02, 765 B) */
void acq_task_service_cac05(void)
{
    uint8_t flag = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t reg_bx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t frame_buf [68] = {0};
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_6 = 0;
    int slot = 0;
    (void)flag;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)reg_bx;
    (void)val_1;
    (void)seg_es;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_buf;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot_6;
    (void)slot;
  flag = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x7308);
  *(uint16_t *)(uintptr_t)(0xa7b2) = flag & 0xff7f;
  if ((flag & 0x7f) != 0) {
    slot = *(int *)(uintptr_t)(0xa7ac) + *(int *)(uintptr_t)(0xa7b2);
    slot_1 = -1;
    for (idx = *(int *)(uintptr_t)(0xa7ac); idx_1 = slot_1, idx < slot; idx = idx + 1) {
      slot_1 = slot_1 + 1;
      val_1 = *(uint16_t *)(uintptr_t)(idx * 2 + -0x7588);
      slot_6 = (int)(uintptr_t)val_1 >> 4;
      tbc_call((const void *)acq_mcu_bank_c62ac, slot_6);
      val = (uint16_t)*(uint8_t *)(uintptr_t)(reg_bx + 2);
      frame_buf[slot_1] = val;
      slot_3 = (uint16_t)*(char *)(uintptr_t)(reg_bx + 0x3c);
      val_1 = val_1 & 0xf;
      slot_2 = val;
      if (val_1 == 0) {
        reg_bx = slot_3;
        if ((int)(uintptr_t)slot_3 < 0) {
          reg_bx = -slot_3;
        }
        tbc_call((const void *)acq_mcu_sync_d411e, val);
      }
      else if (val_1 == 1) {
        reg_bx = slot_3;
        if ((int)(uintptr_t)slot_3 < 0) {
          reg_bx = -slot_3;
        }
        reg_bx = -reg_bx;
        tbc_call((const void *)acq_mcu_sync_d411e, val);
      }
      else if (val_1 == 2) {
        slot_4 = *(uint16_t *)(uintptr_t)(reg_bx + 0x38);
        reg_bx = (uint16_t)*(uint8_t *)(uintptr_t)(reg_bx + 0x3d);
        tbc_call((const void *)acq_mcu_sync_d411e, val);
      }
      else if (val_1 == 3) {
        slot_4 = *(uint16_t *)(uintptr_t)(reg_bx + 0x38);
        reg_bx = (uint16_t)*(uint8_t *)(uintptr_t)(reg_bx + 0x3d);
        tbc_call((const void *)acq_mcu_sync_d411e, val);
      }
      else if (val_1 == 4) {
        tbc_call((const void *)acq_mcu_sync_d40c5, val);
      }
      else if (val_1 == 5) {
        slot_5 = *(uint16_t *)(uintptr_t)(reg_bx + 0x3e);
        val_1 = slot_6;
        if (slot_5 != slot_6) {
          tbc_call((const void *)acq_mcu_bank_c62ac, slot_5);
          val = (uint16_t)*(uint8_t *)(uintptr_t)(val_1 + 2);
          frame_buf[slot_1] = val;
          slot_2 = val;
          if (*(char *)(uintptr_t)(reg_bx + 0x27) == '\0') {
            *(uint16_t *)(uintptr_t)(reg_bx + 0x40) = *(uint16_t *)(uintptr_t)(val_1 + 0x4a);
            *(uint16_t *)(uintptr_t)(reg_bx + 0x42) = *(uint16_t *)(uintptr_t)(val_1 + 0x4c);
            tbc_call((const void *)ipc_chan_mask_ce355, reg_bx,seg_es);
            val_1 = reg_bx;
          }
        }
        reg_bx = val_1;
        tbc_call((const void *)acq_mcu_sync_d40c5, slot_2);
      }
      else if (val_1 == 6) {
        tbc_call((const void *)acq_mcu_sync_d40c5, val);
      }
      else if (val_1 == 7) {
        tbc_call((const void *)acq_mcu_sync_d40c5, val);
      }
      else {
        tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
      }
    }
    for (; -1 < idx_1; idx_1 = idx_1 + -1) {
      tbc_call((const void *)acq_acq_sweep_c9e33, frame_buf[idx_1]);
    }
  }
  return;
}

/** @brief acq_task_service_caf03 @ c000:af03 (phys 0xCAF03, 0xCAF03..0xCB1A0, 670 B) */
uint16_t acq_task_service_caf03(void)
{
    char ch = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t val = 0;
    int idx_3 = 0;
    char * str_ptr = 0;
    char * reg_bx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)ch;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)val;
    (void)idx_3;
    (void)str_ptr;
    (void)reg_bx;
    (void)val_1;
    (void)seg_es;
    (void)seg_ds;
    (void)slot;
  if (*(int *)(uintptr_t)(0xa7b0) == 0) {
    tbc_call((const void *)acq_task_service_cb697);
  }
  idx = *(int *)(uintptr_t)(0xa7ac) + *(int *)(uintptr_t)(0xa7b2);
  for (idx_3 = *(int *)(uintptr_t)(0xa7ac); idx_3 < idx; idx_3 = idx_3 + 1) {
    val_1 = *(uint16_t *)(uintptr_t)(idx_3 * 2 + -0x7588);
    str_ptr = (char *)(uintptr_t)((int)(uintptr_t)val_1 >> 4);
    tbc_call((const void *)acq_mcu_bank_c62ac, str_ptr);
    ch = reg_bx[2];
    val_1 = val_1 & 0xf;
    if (val_1 == 0) {
      idx_1 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(int *)(uintptr_t)(reg_bx + 0x4e) = idx_1;
      idx_2 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(int *)(uintptr_t)(reg_bx + 0x50) = idx_1 + idx_2;
      str_ptr = reg_bx;
    }
    else if (val_1 == 1) {
      idx_1 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(int *)(uintptr_t)(reg_bx + 0x52) = idx_1;
      idx_2 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(int *)(uintptr_t)(reg_bx + 0x54) = idx_1 + idx_2;
      str_ptr = reg_bx;
    }
    else if (val_1 == 2) {
      idx_1 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(int *)(uintptr_t)(reg_bx + 0x56) = idx_1;
      idx_2 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(int *)(uintptr_t)(reg_bx + 0x58) = idx_1 + idx_2;
      str_ptr = reg_bx;
    }
    else if (val_1 == 3) {
      str_ptr = reg_bx;
      idx_1 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      idx_2 = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(int *)(uintptr_t)(reg_bx + 0x5c) = idx_2;
      if (idx_2 < idx_1) {
        idx_1 = -1;
      }
      *(int *)(uintptr_t)(reg_bx + 0x5a) = idx_1;
    }
    else if (val_1 == 4) {
      str_ptr = reg_bx;
      val = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(uint16_t *)(uintptr_t)(reg_bx + 0x5e) = val;
      *(uint16_t *)(uintptr_t)(reg_bx + 0x22) = *(uint16_t *)(uintptr_t)(reg_bx + 0x20);
    }
    else if (val_1 == 5) {
      if (*(char **)(uintptr_t)(reg_bx + 0x3e) != str_ptr) {
        tbc_call((const void *)acq_mcu_bank_c62ac, *(char **)(uintptr_t)(reg_bx + 0x3e));
        ch = str_ptr[2];
        if (((*str_ptr == '\0') && (str_ptr[9] != '\0')) && (str_ptr[0x15] != '\0')) {
          *(uint16_t *)(uintptr_t)(reg_bx + 0x24) = *(uint16_t *)(uintptr_t)(str_ptr + 0x20);
          str_ptr = reg_bx;
        }
        else {
          (reg_bx + 0x24)[0] = -1;
          (reg_bx + 0x24)[1] = -1;
        }
      }
      val = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(uint16_t *)(uintptr_t)(reg_bx + 0x60) = val;
    }
    else if (val_1 == 6) {
      str_ptr = reg_bx;
      val = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(uint16_t *)(uintptr_t)(reg_bx + 0x62) = val;
      *(uint16_t *)(uintptr_t)(reg_bx + 0x22) = *(uint16_t *)(uintptr_t)(reg_bx + 0x20);
    }
    else if (val_1 == 7) {
      str_ptr = reg_bx;
      val = tbc_call((const void *)acq_mcu_sync_d3f19, ch);
      *(uint16_t *)(uintptr_t)(reg_bx + 0x20) = val;
      tbc_call((const void *)acq_acq_sweep_c6d2b, reg_bx,seg_es);
    }
    else {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
      str_ptr = reg_bx;
    }
    reg_bx = str_ptr;
  }
  if (*(char *)(uintptr_t)(0xa7b4) == '\0') {
    slot = idx;
    if (*(char *)(uintptr_t)(0xa7b7) == '\0') {
      slot = *(int *)(uintptr_t)(0xb8ee);
    }
    tbc_call((const void *)acq_task_service_cb1a1, slot);
  }
  else {
    tbc_call((const void *)acq_task_service_cb3fa);
  }
  *(int *)(uintptr_t)(0xa7ac) = idx;
  return 0;
}

/** @brief acq_task_service_cb1a1 @ c000:b1a1 (phys 0xCB1A1, 0xCB1A1..0xCB3F9, 601 B) */
void acq_task_service_cb1a1(int arg0)
{
    uint16_t val = 0;
    int idx = 0;
    bool flag = 0;
    int reg_bx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)flag;
    (void)reg_bx;
    (void)idx_1;
    (void)val_1;
    (void)seg_es;
    (void)seg_ds;
  flag = false;
lbl_2:
  idx_1 = reg_bx;
  if (*(int *)(uintptr_t)(0xb8f0) == 0) {
    return;
  }
  val = *(uint16_t *)(uintptr_t)(0xb8ee);
  *(int *)(uintptr_t)(0xb8ee) = *(int *)(uintptr_t)(0xb8ee) + 1;
  if (*(int *)(uintptr_t)(0xb8ee) == *(int *)(uintptr_t)(0xa7a0)) {
    if (*(char *)(uintptr_t)(0xa7b7) != '\0') {
      return;
    }
    if ((arg0 == -1) || (flag)) {
      *(uint16_t *)(uintptr_t)(0xb8ee) = 0xffff;
      return;
    }
    *(uint16_t *)(uintptr_t)(0xb8ee) = 0;
    flag = true;
  }
  else if (*(int *)(uintptr_t)(0xb8ee) == arg0) {
    *(uint16_t *)(uintptr_t)(0xb8ee) = val;
    return;
  }
  val_1 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xb8ee) * 2 + -0x7588);
  tbc_call((const void *)acq_mcu_bank_c62ac, (int)(uintptr_t)val_1 >> 4);
  val_1 = val_1 & 0xf;
  reg_bx = idx_1;
  if (val_1 == 0) goto lbl;
  if (val_1 == 1) {
    if (*(int *)(uintptr_t)(idx_1 + 0x52) == -7) goto lbl_2;
    idx = *(int *)(uintptr_t)(idx_1 + 0x54);
    *(uint16_t *)(uintptr_t)(idx_1 + 0x52) = 0xfff9;
    idx_1 = idx;
  }
  else if (val_1 == 2) {
    if (*(int *)(uintptr_t)(idx_1 + 0x56) == -7) goto lbl_2;
    idx = *(int *)(uintptr_t)(idx_1 + 0x58);
    *(uint16_t *)(uintptr_t)(idx_1 + 0x56) = 0xfff9;
    idx_1 = idx;
  }
  else if (val_1 == 3) {
    if (*(int *)(uintptr_t)(idx_1 + 0x5a) == -7) goto lbl_2;
    idx = *(int *)(uintptr_t)(idx_1 + 0x5c);
    *(uint16_t *)(uintptr_t)(idx_1 + 0x5a) = 0xfff9;
    idx_1 = idx;
  }
  else if ((val_1 == 4) || (val_1 == 5)) {
    if ((*(int *)(uintptr_t)(idx_1 + 0x5e) == -7) ||
       (reg_bx = *(int *)(uintptr_t)(idx_1 + 0x60), *(int *)(uintptr_t)(idx_1 + 0x60) == -7)) goto lbl_2;
    *(uint16_t *)(uintptr_t)(idx_1 + 0x5e) = 0xfff9;
    *(uint16_t *)(uintptr_t)(idx_1 + 0x60) = 0xfff9;
  }
  else {
    if (val_1 != 6) {
      if (val_1 != 7) {
        tbc_call((const void *)oper_isr_handler_ca8be, 0xc62a);
        goto lbl_1;
      }
      goto lbl_2;
    }
    if (*(int *)(uintptr_t)(idx_1 + 0x62) == -7) goto lbl_2;
    *(uint16_t *)(uintptr_t)(idx_1 + 0x62) = 0xfff9;
  }
  goto lbl_1;
lbl:
  if (*(int *)(uintptr_t)(idx_1 + 0x4e) == -7) goto lbl_2;
  idx = *(int *)(uintptr_t)(idx_1 + 0x50);
  *(uint16_t *)(uintptr_t)(idx_1 + 0x4e) = 0xfff9;
  idx_1 = idx;
lbl_1:
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xb8f4));
  *(int *)(uintptr_t)(0xb8f0) = *(int *)(uintptr_t)(0xb8f0) + -1;
  reg_bx = idx_1;
  goto lbl_2;
}

/** @brief acq_task_service_cb3fa @ c000:b3fa (phys 0xCB3FA, 0xCB3FA..0xCB696, 669 B) */
void acq_task_service_cb3fa(void)
{
    uint8_t flag = 0;
    uint16_t val = 0;
    char * reg_bx = 0;
    char * str_ptr = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot = 0;
    (void)flag;
    (void)val;
    (void)reg_bx;
    (void)str_ptr;
    (void)seg_es;
    (void)seg_ds;
    (void)slot;
  do {
    if (*(uint16_t *)(uintptr_t)(0xb6a6) < *(uint16_t *)(uintptr_t)(0xa7bc)) {
      return;
    }
    if (*(int *)(uintptr_t)(0xb8f0) == 0) {
      return;
    }
    tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(0xa7bc));
    slot = (char *)CONCAT22(seg_es,reg_bx);
    str_ptr = reg_bx;
    if (((*slot == '\0') || (*slot == '\x01')) && (flag = reg_bx[0x26], flag != 0)) {
      val = 0;
      if ((flag & 1) != 0) {
        if (*(int *)(uintptr_t)(reg_bx + 0x4e) == -7) {
          return;
        }
        val = 1;
      }
      if ((flag & 2) != 0) {
        if (*(int *)(uintptr_t)(reg_bx + 0x52) == -7) {
          return;
        }
        val = val + 1;
      }
      if ((flag & 4) != 0) {
        if (*(int *)(uintptr_t)(reg_bx + 0x56) == -7) {
          return;
        }
        val = val + 1;
      }
      if ((flag & 8) != 0) {
        if (*(int *)(uintptr_t)(reg_bx + 0x5a) == -7) {
          return;
        }
        val = val + 1;
      }
      if ((flag & 0x10) != 0) {
        if (*(int *)(uintptr_t)(reg_bx + 0x5e) == -7) {
          return;
        }
        if (*(int *)(uintptr_t)(reg_bx + 0x60) == -7) {
          return;
        }
        val = val + 1;
      }
      if ((flag & 0x20) != 0) {
        if (*(int *)(uintptr_t)(reg_bx + 0x62) == -7) {
          return;
        }
        val = val + 1;
      }
      if (*(uint16_t *)(uintptr_t)(0xb8f0) < val) {
        return;
      }
      *(int *)(uintptr_t)(0xb8f0) = *(int *)(uintptr_t)(0xb8f0) - val;
      if ((flag & 1) != 0) {
        str_ptr = *(char **)(uintptr_t)(reg_bx + 0x50);
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((flag & 2) != 0) {
        str_ptr = *(char **)(uintptr_t)(reg_bx + 0x54);
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((flag & 4) != 0) {
        str_ptr = *(char **)(uintptr_t)(reg_bx + 0x58);
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((flag & 8) != 0) {
        str_ptr = *(char **)(uintptr_t)(reg_bx + 0x5c);
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((flag & 0x10) != 0) {
        str_ptr = *(char **)(uintptr_t)(reg_bx + 0x60);
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xb8f4));
      }
      if ((flag & 0x20) != 0) {
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xb8f4));
        str_ptr = reg_bx;
      }
    }
    *(int *)(uintptr_t)(0xa7bc) = *(int *)(uintptr_t)(0xa7bc) + 1;
    reg_bx = str_ptr;
  } while( true );
}

/** @brief acq_task_service_cb697 @ c000:b697 (phys 0xCB697, 0xCB697..0xCB705, 110 B) */
void acq_task_service_cb697(void)
{
    int idx = 0;
    uint16_t val = 0;
    int idx_1 = 0;
    int reg_bx = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)idx;
    (void)val;
    (void)idx_1;
    (void)reg_bx;
    (void)seg_es;
    (void)seg_ds;
    (void)slot;
  idx = *(int *)(uintptr_t)(0xa7ac) + *(int *)(uintptr_t)(0xa7b2);
  while (idx = idx + -1, *(int *)(uintptr_t)(0xa7ac) <= idx) {
    val = *(uint16_t *)(uintptr_t)(idx * 2 + -0x7588);
    idx_1 = (int)(uintptr_t)val >> 4;
    tbc_call((const void *)acq_mcu_bank_c62ac, idx_1);
    slot = reg_bx;
    if ((val & 0xf) == 5) {
      if (*(int *)(uintptr_t)(reg_bx + 0x3e) != idx_1) {
        tbc_call((const void *)acq_mcu_bank_c62ac, *(int *)(uintptr_t)(reg_bx + 0x3e));
        slot = reg_bx;
      }
    }
    tbc_call((const void *)acq_mcu_sync_d4189, *(uint8_t *)(uintptr_t)(slot + 2));
    reg_bx = slot;
  }
  return;
}

/** @brief mcu_shm_init_banks_impl @ c000:b8bf (phys 0xCB8BF, 0xCB8BF..0xCBA6A, 428 B) */
void mcu_shm_init_banks_impl(uint32_t arg0)
{
    uint32_t val = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)val;
    (void)idx;
    (void)idx_1;
    (void)seg_ds;
    (void)slot;
  val = *(uint32_t *)(uintptr_t)(0x146);
  slot = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  for (idx = 0; idx < 2; idx = idx + 1) {
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x463a) = (int)(uintptr_t)val;
    *(int *)(uintptr_t)(idx * 4 + -0x4638) = slot;
    slot = slot + 0x400;
  }
  val = *(uint32_t *)(uintptr_t)(0x14a);
  slot = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  for (idx = 2; idx < 0x22; idx = idx + 1) {
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x463a) = (int)(uintptr_t)val;
    *(int *)(uintptr_t)(idx * 4 + -0x4638) = slot;
    slot = slot + 0x400;
  }
  for (idx = 0; idx < 2; idx = idx + 1) {
    idx_1 = idx * 4;
    val = *(uint32_t *)(uintptr_t)(0x192);
    *(int *)(uintptr_t)(idx_1 + -0x45b2) = (int)(uintptr_t)val + idx_1 + 0x200;
    *(uint16_t *)(uintptr_t)(idx_1 + -0x45b0) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  }
  *(uint16_t *)(uintptr_t)(0x5d66) = 0x2e19;
  *(uint16_t *)(uintptr_t)(0x5d62) = 0;
  *(uint16_t *)(uintptr_t)(0x5d64) = 0;
  for (idx = 2; idx < 0x22; idx = idx + 1) {
    val = *(uint32_t *)(uintptr_t)(0x192);
    *(int *)(uintptr_t)(idx * 4 + -0x45b2) = (int)(uintptr_t)val + (idx + 0xe) * 4 + 0x200;
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x45b0) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  }
  for (idx = 0; idx < 3; idx = idx + 1) {
    val = *(uint32_t *)(uintptr_t)(0x192);
    *(int *)(uintptr_t)(idx * 4 + -0x452a) = (int)(uintptr_t)val + idx * 0x40 + 0x202;
    *(uint16_t *)(uintptr_t)(idx * 4 + -0x4528) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  }
  *(uint16_t *)(uintptr_t)(0xb9c4) = 0xffff;
  for (idx = 0; idx < 0x22; idx = idx + 1) {
    if (*(int *)(uintptr_t)((int)(uintptr_t)arg0 + idx * 2) == 0) {
      *(uint8_t *)(uintptr_t)(idx + -0x4492) = 0xff;
    }
    else {
      *(int *)(uintptr_t)(0xb9c4) = *(int *)(uintptr_t)(0xb9c4) + 1;
      val = *(uint32_t *)(uintptr_t)(idx * 4 + -0x463a);
      idx_1 = *(int *)(uintptr_t)(0xb9c4);
      *(uint16_t *)(uintptr_t)(idx_1 * 4 + -0x4708) = (int)(uintptr_t)val;
      *(uint16_t *)(uintptr_t)(idx_1 * 4 + -0x4706) = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
      *(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + *(int *)(uintptr_t)(0xb9c4) * 2) = idx;
      *(uint8_t *)(uintptr_t)(idx + -0x4492) = *(uint8_t *)(uintptr_t)(0xb9c4);
      val = *(uint32_t *)(uintptr_t)(idx * 4 + -0x463a);
      *(uint16_t *)(uintptr_t)((int)(uintptr_t)val + 0x2804) = 0xface;
    }
  }
  if (*(int *)(uintptr_t)(0xb9c4) < 0) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  if ((*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10 < 0x30) {
    idx = 0x30;
  }
  else {
    idx = (*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10;
  }
  if (idx + -1 < 0x1d3) {
    if ((*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10 < 0x30) {
      idx = 0x30;
    }
    else {
      idx = (*(int *)(uintptr_t)(0xb9c4) + 1) * 0x10;
    }
    idx = idx + -1;
  }
  else {
    idx = 0x1d2;
  }
  *(int *)(uintptr_t)(0xb6a4) = idx;
  tbc_call((const void *)acq_mcu_bank_c7b1b);
  return;
}

/** @brief acq_shm_arbiter_cba6b @ c000:ba6b (phys 0xCBA6B, 0xCBA6B..0xCBC7F, 533 B) */
void acq_shm_arbiter_cba6b(uint32_t arg0,uint16_t arg1,int *arg2,int *arg3)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint32_t val_2 = 0;
    int tmp_var_2 = 0;
    int tmp_var_1 = 0;
    int tmp_var = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    int slot_6 = 0;
    int slot_5 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)seg_ds;
    (void)flag;
    (void)val_2;
    (void)tmp_var_2;
    (void)tmp_var_1;
    (void)tmp_var;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_6;
    (void)slot_5;
  flag = false;
  slot_5 = 0;
  slot_6 = 0;
  slot = 0;
  slot_1 = 0;
  if (0x1400 < arg1) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  val = (uint16_t)(uintptr_t)arg0;
  tbc_call((const void *)acq_shm_arbiter_cbec5, val,val_1);
  tbc_call((const void *)acq_shm_arbiter_cc01f, arg1);
  tbc_call((const void *)acq_shm_arbiter_cc083, arg1 >> 8);
  tbc_call((const void *)acq_shm_arbiter_cc1b5, arg1);
  val_2 = tbc_call((const void *)crt_lrem_signed, 10,0);
  tbc_call((const void *)crt_lrem_signed, 3,0);
  tbc_call((const void *)crt_noop_stub, val_2);
  val_2 = tbc_call((const void *)crt_lrem_signed, 10,0);
  tbc_call((const void *)crt_lrem_signed, 0xfffd,0xffff);
  tbc_call((const void *)crt_noop_stub, val_2);
  val_2 = tbc_call((const void *)crt_lrem_signed, 3,0);
  tbc_call((const void *)acq_acq_sweep_c73b9, val_2);
  val_2 = tbc_call((const void *)crt_lrem_signed, 3,0);
  tbc_call((const void *)acq_acq_sweep_c73b9, val_2);
  tbc_call((const void *)acq_shm_arbiter_cc213, arg1);
  slot_3 = 0;
  slot_4 = 0;
  idx = *(int *)(uintptr_t)(0xc9c);
  if (idx == 0) {
    slot_2 = 0;
  }
  else if (idx == 1) {
    flag = *(int *)(uintptr_t)(0xc9a) == 0;
    if (!flag) {
      slot_2 = 5;
    }
  }
  else if (idx == 3) {
    flag = *(int *)(uintptr_t)(0xc9a) == 0;
    if (!flag) {
      slot_2 = 4;
    }
  }
  else {
    flag = true;
  }
  idx = slot_4;
  if (flag) {
    do {
      slot_4 = idx;
      slot_2 = tbc_call((const void *)acq_shm_arbiter_cc31b, slot_4);
      idx = slot_4 + 1;
    } while (slot_2 == 3);
    slot_3 = *(int *)(uintptr_t)(slot_4 * 4 + 0xc9a);
    slot_4 = slot_4 + 1;
  }
  while (slot_2 != 0) {
    if (slot_2 == 1) {
      slot_5 = slot_5 + 1;
    }
    else if (slot_2 == 2) {
      slot_6 = slot_6 + 1;
    }
    else if (slot_2 == 4) {
      slot = slot + 1;
    }
    else if (slot_2 == 5) {
      slot_1 = slot_1 + 1;
    }
    slot_3 = slot_3 + 2;
    if (slot_3 == *(int *)(uintptr_t)(slot_4 * 4 + 0xc9a)) {
      if (slot_2 == 1) {
        slot_5 = slot_5 + 1;
      }
      else if (slot_2 == 2) {
        slot_6 = slot_6 + 1;
      }
      else if (slot_2 == 4) {
        slot = slot + 1;
      }
      else if (slot_2 == 5) {
        slot_1 = slot_1 + 1;
      }
      slot_2 = tbc_call((const void *)acq_shm_arbiter_cc31b, slot_4);
      idx = slot_4 + 1;
      slot_4 = slot_4 + 1;
      if (slot_2 == 3) {
        do {
          slot_4 = idx;
          slot_2 = tbc_call((const void *)acq_shm_arbiter_cc31b, slot_4);
          idx = slot_4 + 1;
        } while (slot_2 == 3);
        slot_3 = *(int *)(uintptr_t)(slot_4 * 4 + 0xc9a);
        slot_4 = slot_4 + 1;
      }
      if ((slot_2 == 6) && (slot_5 == 0)) {
        slot_2 = 1;
      }
      else if ((slot_2 == 7) && (slot_6 == 0)) {
        slot_2 = 2;
      }
    }
  }
  if ((slot_5 == 0) && (0 < slot)) {
    slot_5 = slot;
  }
  if ((slot_6 == 0) && (0 < slot_1)) {
    slot_6 = slot_1;
  }
  if (slot_5 < 1) {
    tbc_call((const void *)acq_shm_arbiter_cc3a1, val,val_1);
    tmp_var = tmp_var << 6;
  }
  else {
    val_2 = tbc_call((const void *)crt_lower_math32_c0dea, 6,0);
    tmp_var = tbc_call((const void *)acq_acq_sweep_c739f, val_2);
  }
  if (slot_6 < 1) {
    if (slot_5 < 1) {
      tmp_var_1 = tmp_var_2 << 6;
    }
    else {
      tbc_call((const void *)acq_shm_arbiter_cc3a1, val,val_1);
      tmp_var_1 = tmp_var_1 << 6;
    }
  }
  else {
    val_2 = tbc_call((const void *)crt_lower_math32_c0dea, 6,0);
    tmp_var_1 = tbc_call((const void *)acq_acq_sweep_c739f, val_2);
  }
  *arg2 = tmp_var_1;
  *arg3 = tmp_var;
  return;
}

/** @brief acq_shm_arbiter_cbc80 @ c198:a300 (phys 0xCBC80, 0xCBC80..0xCBEC4, 578 B) */
void acq_shm_arbiter_cbc80(void)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t reg_ax = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    int saved_bp = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_3 = 0;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)reg_ax;
    (void)idx;
    (void)val_2;
    (void)saved_bp;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_3;
  do {
    word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x20);
    val = *word_ptr;
    *word_ptr = *word_ptr + reg_ax;
    *(int *)(uintptr_t)(saved_bp + -0x1e) = *(int *)(uintptr_t)(saved_bp + -0x1e) + (uint16_t)(uintptr_t)CARRY2(val,reg_ax);
    *(int *)(uintptr_t)(saved_bp + -0x10) = *(int *)(uintptr_t)(saved_bp + -0x10) + 1;
    do {
      while( true ) {
        while( true ) {
          while( true ) {
            *(int *)(uintptr_t)(saved_bp + -0x32) = *(int *)(uintptr_t)(saved_bp + -0x32) + 2;
            if (*(int *)(uintptr_t)(saved_bp + -0x32) == *(int *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x34) * 4 + 0xc9a)) {
              idx = *(int *)(uintptr_t)(saved_bp + -0x30);
              if (idx == 1) {
                val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(saved_bp + 6));
                word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x14);
                val = *word_ptr;
                *word_ptr = *word_ptr + val_1;
                *(int *)(uintptr_t)(saved_bp + -0x12) = *(int *)(uintptr_t)(saved_bp + -0x12) + (uint16_t)(uintptr_t)CARRY2(val,val_1);
                *(int *)(uintptr_t)(saved_bp + -10) = *(int *)(uintptr_t)(saved_bp + -10) + 1;
              }
              else if (idx == 2) {
                val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(saved_bp + 6));
                word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x18);
                val = *word_ptr;
                *word_ptr = *word_ptr + val_1;
                *(int *)(uintptr_t)(saved_bp + -0x16) = *(int *)(uintptr_t)(saved_bp + -0x16) + (uint16_t)(uintptr_t)CARRY2(val,val_1);
                *(int *)(uintptr_t)(saved_bp + -0xc) = *(int *)(uintptr_t)(saved_bp + -0xc) + 1;
              }
              else if (idx == 4) {
                val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(saved_bp + 6));
                word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x1c);
                val = *word_ptr;
                *word_ptr = *word_ptr + val_1;
                *(int *)(uintptr_t)(saved_bp + -0x1a) = *(int *)(uintptr_t)(saved_bp + -0x1a) + (uint16_t)(uintptr_t)CARRY2(val,val_1);
                *(int *)(uintptr_t)(saved_bp + -0xe) = *(int *)(uintptr_t)(saved_bp + -0xe) + 1;
              }
              else if (idx == 5) {
                val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) +
                                       (int)*(uint32_t *)(uintptr_t)(saved_bp + 6));
                word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x20);
                val = *word_ptr;
                *word_ptr = *word_ptr + val_1;
                *(int *)(uintptr_t)(saved_bp + -0x1e) = *(int *)(uintptr_t)(saved_bp + -0x1e) + (uint16_t)(uintptr_t)CARRY2(val,val_1);
                *(int *)(uintptr_t)(saved_bp + -0x10) = *(int *)(uintptr_t)(saved_bp + -0x10) + 1;
              }
              val_2 = *(uint16_t *)(uintptr_t)(saved_bp + -0x34);
              *(int *)(uintptr_t)(saved_bp + -0x34) = *(int *)(uintptr_t)(saved_bp + -0x34) + 1;
              idx = tbc_call((const void *)acq_shm_arbiter_cc31b, val_2);
              *(int *)(uintptr_t)(saved_bp + -0x30) = idx;
              if (idx == 3) {
                do {
                  val_2 = *(uint16_t *)(uintptr_t)(saved_bp + -0x34);
                  *(int *)(uintptr_t)(saved_bp + -0x34) = *(int *)(uintptr_t)(saved_bp + -0x34) + 1;
                  idx = tbc_call((const void *)acq_shm_arbiter_cc31b, val_2);
                  *(int *)(uintptr_t)(saved_bp + -0x30) = idx;
                } while (idx == 3);
                *(uint16_t *)(uintptr_t)(saved_bp + -0x32) =
                     *(uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(saved_bp + -0x34) + -1) * 4 + 0xc9a);
              }
              if ((*(int *)(uintptr_t)(saved_bp + -0x30) == 6) && (*(int *)(uintptr_t)(saved_bp + -10) == 0)) {
                *(uint16_t *)(uintptr_t)(saved_bp + -0x30) = 1;
              }
              else if ((*(int *)(uintptr_t)(saved_bp + -0x30) == 7) && (*(int *)(uintptr_t)(saved_bp + -0xc) == 0)) {
                *(uint16_t *)(uintptr_t)(saved_bp + -0x30) = 2;
              }
            }
            if (*(int *)(uintptr_t)(saved_bp + -0x30) == 0) {
              if ((*(int *)(uintptr_t)(saved_bp + -10) == 0) && (0 < *(int *)(uintptr_t)(saved_bp + -0xe))) {
                *(uint16_t *)(uintptr_t)(saved_bp + -10) = *(uint16_t *)(uintptr_t)(saved_bp + -0xe);
                val_2 = *(uint16_t *)(uintptr_t)(saved_bp + -0x1a);
                *(uint16_t *)(uintptr_t)(saved_bp + -0x14) = *(uint16_t *)(uintptr_t)(saved_bp + -0x1c);
                *(uint16_t *)(uintptr_t)(saved_bp + -0x12) = val_2;
              }
              if ((*(int *)(uintptr_t)(saved_bp + -0xc) == 0) && (0 < *(int *)(uintptr_t)(saved_bp + -0x10))) {
                *(uint16_t *)(uintptr_t)(saved_bp + -0xc) = *(uint16_t *)(uintptr_t)(saved_bp + -0x10);
                val_2 = *(uint16_t *)(uintptr_t)(saved_bp + -0x1e);
                *(uint16_t *)(uintptr_t)(saved_bp + -0x18) = *(uint16_t *)(uintptr_t)(saved_bp + -0x20);
                *(uint16_t *)(uintptr_t)(saved_bp + -0x16) = val_2;
              }
              *(uint16_t *)(uintptr_t)(saved_bp + -0x3a) = 0;
              if (*(int *)(uintptr_t)(saved_bp + -10) < 1) {
                tbc_call((const void *)acq_shm_arbiter_cc3a1, (int)*(uint32_t *)(uintptr_t)(saved_bp + 6),
                              (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + 6) >> 0x10));
                *(int *)(uintptr_t)(saved_bp + -0x36) = *(int *)(uintptr_t)(saved_bp + -0x36) << 6;
                *(uint16_t *)(uintptr_t)(saved_bp + -0x3a) = 1;
              }
              else {
                val_3 = tbc_call((const void *)crt_lower_math32_c0dea, 6,0);
                val_2 = tbc_call((const void *)acq_acq_sweep_c739f, val_3);
                *(uint16_t *)(uintptr_t)(saved_bp + -0x36) = val_2;
              }
              if (*(int *)(uintptr_t)(saved_bp + -0xc) < 1) {
                if (*(int *)(uintptr_t)(saved_bp + -0x3a) == 0) {
                  tbc_call((const void *)acq_shm_arbiter_cc3a1, (int)*(uint32_t *)(uintptr_t)(saved_bp + 6),
                                (int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + 6) >> 0x10));
                  *(int *)(uintptr_t)(saved_bp + -0x38) = *(int *)(uintptr_t)(saved_bp + -0x38) << 6;
                }
                else {
                  *(int *)(uintptr_t)(saved_bp + -0x38) = *(int *)(uintptr_t)(saved_bp + -0x3c) << 6;
                }
              }
              else {
                val_3 = tbc_call((const void *)crt_lower_math32_c0dea, 6,0);
                val_2 = tbc_call((const void *)acq_acq_sweep_c739f, val_3);
                *(uint16_t *)(uintptr_t)(saved_bp + -0x38) = val_2;
              }
              *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 0xc) = *(uint16_t *)(uintptr_t)(saved_bp + -0x38);
              *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 0x10) = *(uint16_t *)(uintptr_t)(saved_bp + -0x36);
              return;
            }
            idx = *(int *)(uintptr_t)(saved_bp + -0x30);
            if (idx != 1) break;
            val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) + (int)*(uint32_t *)(uintptr_t)(saved_bp + 6))
            ;
            word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x14);
            val = *word_ptr;
            *word_ptr = *word_ptr + val_1;
            *(int *)(uintptr_t)(saved_bp + -0x12) = *(int *)(uintptr_t)(saved_bp + -0x12) + (uint16_t)(uintptr_t)CARRY2(val,val_1);
            *(int *)(uintptr_t)(saved_bp + -10) = *(int *)(uintptr_t)(saved_bp + -10) + 1;
          }
          if (idx != 2) break;
          val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) + (int)*(uint32_t *)(uintptr_t)(saved_bp + 6));
          word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x18);
          val = *word_ptr;
          *word_ptr = *word_ptr + val_1;
          *(int *)(uintptr_t)(saved_bp + -0x16) = *(int *)(uintptr_t)(saved_bp + -0x16) + (uint16_t)(uintptr_t)CARRY2(val,val_1);
          *(int *)(uintptr_t)(saved_bp + -0xc) = *(int *)(uintptr_t)(saved_bp + -0xc) + 1;
        }
        if (idx != 4) break;
        val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) + (int)*(uint32_t *)(uintptr_t)(saved_bp + 6));
        word_ptr = (uint16_t *)(uintptr_t)(saved_bp + -0x1c);
        val = *word_ptr;
        *word_ptr = *word_ptr + val_1;
        *(int *)(uintptr_t)(saved_bp + -0x1a) = *(int *)(uintptr_t)(saved_bp + -0x1a) + (uint16_t)(uintptr_t)CARRY2(val,val_1);
        *(int *)(uintptr_t)(saved_bp + -0xe) = *(int *)(uintptr_t)(saved_bp + -0xe) + 1;
      }
    } while (idx != 5);
    reg_ax = (uint16_t)*(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0x32) + (int)*(uint32_t *)(uintptr_t)(saved_bp + 6));
  } while( true );
}

/** @brief acq_shm_arbiter_cbec5 @ c000:bec5 (phys 0xCBEC5, 0xCBEC5..0xCC01E, 346 B) */
void acq_shm_arbiter_cbec5(uint8_t *arg0,uint16_t arg1,uint16_t arg2)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)idx;
    (void)seg_ds;
    (void)slot;
  val_2 = arg2 - arg1;
  tbc_call((const void *)crt_lrem_signed, (uint16_t)*arg0 << 6,0);
  slot = 1;
  for (idx = 2; idx < (int)(uintptr_t)(arg1 * 2 + 1); idx = idx << 1) {
    slot = slot + 1;
  }
  for (val_1 = 0; val_1 < arg1; val_1 = val_1 + 1) {
  }
  for (val_1 = 0; val_1 <= arg1; val_1 = val_1 + 1) {
    val = tbc_call((const void *)crt_lower_math32_c0f10, slot,slot >> 0xf);
    *(uint16_t *)(uintptr_t)(val_1 * 2 + 0xd62) = val;
  }
  tbc_call((const void *)acq_acq_sweep_c6b41, (uint8_t *)(uintptr_t)(arg0) + (val_1 - (arg1 + 1)) * 2,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10));
  for (; val_2 < arg2; val_2 = val_2 + 1) {
    val = tbc_call((const void *)crt_lower_math32_c0f10, slot,slot >> 0xf);
    *(uint16_t *)(uintptr_t)(val_2 * 2 + 0xd62) = val;
  }
  return;
}

/** @brief acq_shm_arbiter_cc01f @ c000:c01f (phys 0xCC01F, 0xCC01F..0xCC082, 100 B) */
void acq_shm_arbiter_cc01f(int arg0)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ds;
  *(int *)(uintptr_t)(0x3562) = *(int *)(uintptr_t)(0xd66) - *(int *)(uintptr_t)(0xd62);
  for (idx = arg0 + -2; 0 < idx; idx = idx + -1) {
    *(int *)(uintptr_t)(idx * 2 + 0x3562) =
         *(int *)(uintptr_t)((idx + 1) * 2 + 0xd62) - *(int *)(uintptr_t)((idx + -1) * 2 + 0xd62);
  }
  idx = (arg0 + -1) * 2;
  *(int *)(uintptr_t)(idx + 0x3562) = *(int *)(uintptr_t)(idx + 0xd62) - *(int *)(uintptr_t)((arg0 + -3) * 2 + 0xd62);
  return;
}

/** @brief acq_shm_arbiter_cc083 @ c000:c083 (phys 0xCC083, 0xCC083..0xCC1B4, 306 B) */
void acq_shm_arbiter_cc083(uint16_t arg0,uint16_t arg1)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)idx;
    (void)seg_ds;
    (void)slot;
  val_2 = arg1 - arg0;
  tbc_call((const void *)crt_lrem_signed, *(int *)(uintptr_t)(0x3562),*(int *)(uintptr_t)(0x3562) >> 0xf);
  slot = 1;
  for (idx = 2; idx < (int)(uintptr_t)(arg0 * 2 + 1); idx = idx << 1) {
    slot = slot + 1;
  }
  for (val_1 = 0; val_1 < arg0; val_1 = val_1 + 1) {
  }
  for (val_1 = 0; val_1 <= arg0; val_1 = val_1 + 1) {
    val = tbc_call((const void *)crt_lower_math32_c0e03, slot,slot >> 0xf);
    *(uint16_t *)(uintptr_t)(val_1 * 2 + 0xd62) = val;
  }
  tbc_call((const void *)acq_acq_sweep_c6b9b, (val_1 - (arg0 + 1)) * 2 + 0x3562,seg_ds);
  for (; val_2 < arg1; val_2 = val_2 + 1) {
    val = tbc_call((const void *)crt_lower_math32_c0e03, slot,slot >> 0xf);
    *(uint16_t *)(uintptr_t)(val_2 * 2 + 0xd62) = val;
  }
  return;
}

/** @brief acq_shm_arbiter_cc1b5 @ c000:c1b5 (phys 0xCC1B5, 0xCC1B5..0xCC212, 94 B) */
void acq_shm_arbiter_cc1b5(int arg0,int *arg1,int *arg2)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)seg_ds;
    (void)slot;
  idx = *(int *)(uintptr_t)((arg0 + -1) * 2 + 0xd62);
  slot = idx;
  for (arg0 = arg0 + -2; -1 < arg0; arg0 = arg0 + -1) {
    if (*(int *)(uintptr_t)(arg0 * 2 + 0xd62) < idx) {
      idx = *(int *)(uintptr_t)(arg0 * 2 + 0xd62);
    }
    else if (slot < *(int *)(uintptr_t)(arg0 * 2 + 0xd62)) {
      slot = *(int *)(uintptr_t)(arg0 * 2 + 0xd62);
    }
  }
  *arg2 = idx;
  *arg1 = slot;
  return;
}

/** @brief acq_shm_arbiter_cc213 @ c000:c213 (phys 0xCC213, 0xCC213..0xCC31A, 264 B) */
void acq_shm_arbiter_cc213(int arg0,int arg1,int arg2)
{
    int idx = 0;
    int * int_ptr = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    int * frame_ptr_1 = 0;
    uint16_t val_1 = 0;
    int slot_1 = 0;
    int * frame_ptr = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)int_ptr;
    (void)idx_1;
    (void)val;
    (void)seg_ds;
    (void)slot;
    (void)frame_ptr_1;
    (void)val_1;
    (void)slot_1;
    (void)frame_ptr;
  slot = 0;
  frame_ptr = (int *)CONCAT22(seg_ds,(int *)(uintptr_t)(0xc9a));
  idx_1 = *(int *)(uintptr_t)(0xd62);
  slot_1 = *(int *)(uintptr_t)(0xd64);
  for (val = 0; int_ptr = frame_ptr, val < arg0 - 1U; val = val + 1) {
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10);
    if (arg1 == 0) {
lbl_1:
      if (arg2 != 0) {
        if (arg2 < idx_1) {
          if (arg2 < slot_1) goto lbl_2;
          frame_ptr_1[1] = 3;
        }
        else if ((arg1 == 0) || (slot_1 < arg1)) {
          if (slot_1 <= arg2) goto lbl_2;
          frame_ptr_1[1] = 2;
        }
        else {
          frame_ptr_1[1] = 6;
        }
        goto lbl;
      }
    }
    else {
      if (idx_1 < arg1) {
        if (slot_1 < arg1) goto lbl_1;
        frame_ptr_1[1] = 1;
      }
      else if ((arg2 == 0) || (arg2 < slot_1)) {
        if (arg1 <= slot_1) goto lbl_1;
        frame_ptr_1[1] = 4;
      }
      else {
        frame_ptr_1[1] = 5;
      }
lbl:
      *int_ptr = val << 1;
      frame_ptr = (int *)CONCAT22(val_1,frame_ptr_1 + 2);
      slot = slot + 1;
      int_ptr = frame_ptr;
      if (slot == 0x31) break;
    }
lbl_2:
    frame_ptr = int_ptr;
    idx = val + 2;
    idx_1 = slot_1;
    slot_1 = *(int *)(uintptr_t)(idx * 2 + 0xd62);
  }
  ((int *)(uintptr_t)(frame_ptr))[1] = 0;
  *frame_ptr = (arg0 - 1U) * 2;
  return;
}

/** @brief acq_shm_arbiter_cc31b @ c000:c31b (phys 0xCC31B, 0xCC31B..0xCC3A0, 134 B) */
uint16_t acq_shm_arbiter_cc31b(int arg0)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)seg_ds;
  idx = *(int *)(uintptr_t)(arg0 * 4 + 0xc9c);
  if (idx == 0) {
    val = 0;
  }
  else if (idx == 2) {
    idx = *(int *)(uintptr_t)((arg0 + 1) * 4 + 0xc9c);
    if (idx == 0) {
      val = 7;
    }
    else if (idx == 1) {
      val = 2;
    }
    else {
      val = 3;
    }
  }
  else if (idx == 4) {
    idx = *(int *)(uintptr_t)((arg0 + 1) * 4 + 0xc9c);
    if (idx == 0) {
      val = 6;
    }
    else if (idx == 3) {
      val = 1;
    }
    else {
      val = 3;
    }
  }
  else {
    val = 3;
  }
  return val;
}

/** @brief acq_shm_arbiter_cc3a1 @ c000:c3a1 (phys 0xCC3A1, 0xCC3A1..0xCC3FB, 91 B) */
void acq_shm_arbiter_cc3a1(uint8_t *arg0,int arg1,uint16_t *arg2,uint16_t *arg3)
{
    uint8_t flag = 0;
    uint8_t flag_1 = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)flag;
    (void)flag_1;
    (void)slot_1;
    (void)slot;
  slot_1 = *arg0;
  slot = slot_1;
  for (; 1 < arg1; arg1 = arg1 + -1) {
    arg0 = (uint8_t *)CONCAT22(TBC_HI16(arg0),(uint8_t *)(uintptr_t)(arg0) + 2);
    flag = *arg0;
    flag_1 = flag;
    if ((flag <= slot) && (flag_1 = slot, flag < slot_1)) {
      slot_1 = flag;
    }
    slot = flag_1;
  }
  *arg2 = (uint16_t)(uintptr_t)slot;
  *arg3 = (uint16_t)(uintptr_t)slot_1;
  return;
}

/** @brief acq_shm_arbiter_cc3fd @ c000:c3fd (phys 0xCC3FD, 0xCC3FD..0xCC4D9, 221 B) */
void acq_shm_arbiter_cc3fd(void)
{
    uint8_t flag = 0;
    int idx = 0;
    int reg_bx = 0;
    int idx_1 = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)flag;
    (void)idx;
    (void)reg_bx;
    (void)idx_1;
    (void)seg_es;
    (void)seg_ds;
    (void)slot;
  flag = *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0xa7a6) + 0x63f0);
  if ((flag & 0x80) == 0) {
    *(uint16_t *)(uintptr_t)(0xa7ae) = 0;
  }
  else {
    *(uint16_t *)(uintptr_t)(0xa7b2) = 0;
    *(uint16_t *)(uintptr_t)(0xa7b0) = 0;
    *(uint16_t *)(uintptr_t)(0xa7ae) = flag & 0xff7f;
    idx = *(int *)(uintptr_t)(0xa7a8) + *(int *)(uintptr_t)(0xa7ae);
    slot = -1;
    for (idx_1 = *(int *)(uintptr_t)(0xa7a8); idx_1 < idx; idx_1 = idx_1 + 1) {
      tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx_1 * 2 + -0x7de0));
      slot = slot + 1;
      flag = *(uint8_t *)(uintptr_t)(reg_bx + 2);
      *(int *)(uintptr_t)(slot * 2 + 0xc12) = (int)(uintptr_t)(uint16_t)(uintptr_t)flag >> 2;
      tbc_call((const void *)acq_mcu_sync_d3f4b, (uint16_t)(uintptr_t)flag);
    }
    for (; -1 < slot; slot = slot + -1) {
      tbc_call((const void *)acq_acq_sweep_c9e33, *(int *)(uintptr_t)(slot * 2 + 0xc12) << 2);
    }
  }
  return;
}

/** @brief acq_ipc_ring_cc4da @ c000:c4da (phys 0xCC4DA, 0xCC4DA..0xCC62B, 338 B) */
int acq_ipc_ring_cc4da(void)
{
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int tmp_var [34] = {0};
    int tmp_var_1 = 0;
    int slot_1 = 0;
    int slot = 0;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)tmp_var_1;
    (void)slot_1;
    (void)slot;
  idx = *(int *)(uintptr_t)(0xa7a8) + *(int *)(uintptr_t)(0xa7ae);
  if (100 < *(uint16_t *)(uintptr_t)(0xa7ae)) {
    tbc_call((const void *)acq_acq_sweep_c688a, tmp_var,seg_ss);
    tmp_var_1 = 0;
    slot_1 = 0;
    idx_2 = *(int *)(uintptr_t)(0xa7ae);
    val = 0xc688;
    while (idx_2 = idx_2 + -1, -1 < idx_2) {
      idx_1 = *(int *)(uintptr_t)(idx_2 * 2 + 0xc12);
      tmp_var[idx_1] = tmp_var[idx_1] + 1;
      if (tmp_var[idx_1] == 1) {
        slot_1 = slot_1 + 1;
      }
      else if (tmp_var[idx_1] == 2) {
        tmp_var_1 = tmp_var_1 + 1;
      }
      else {
        tbc_call((const void *)oper_isr_handler_ca8be, val);
        val = 0xca77;
      }
    }
    if (100 < slot_1) {
      tbc_call((const void *)acq_acq_sweep_c688a, tmp_var,seg_ss);
      idx_2 = tbc_call((const void *)acq_ipc_ring_cc9d3, tmp_var,seg_ss);
      if (idx_2 != 0) {
        return idx_2;
      }
      if (tmp_var_1 < 0x65) {
        slot = -1;
        for (idx_2 = *(int *)(uintptr_t)(0xa7a8); idx_2 < idx; idx_2 = idx_2 + 1) {
          slot = slot + 1;
          if (((tmp_var[*(int *)(uintptr_t)(slot * 2 + 0xc12)] == 2) &&
              (tbc_call((const void *)acq_shm_arbiter_cc62c, idx_2), *(int *)(uintptr_t)(0xa828) != 0)) && (idx_1 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1), idx_1 != 0)
             ) {
            return idx_1;
          }
        }
      }
      else {
        idx_2 = tbc_call((const void *)acq_ipc_ring_cc9d3, tmp_var,seg_ss);
        if (idx_2 != 0) {
          return idx_2;
        }
      }
      goto lbl;
    }
  }
  for (idx_2 = *(int *)(uintptr_t)(0xa7a8); idx_2 < idx; idx_2 = idx_2 + 1) {
    tbc_call((const void *)acq_shm_arbiter_cc62c, idx_2);
    if ((*(int *)(uintptr_t)(0xa828) != 0) && (idx_1 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1), idx_1 != 0)) {
      return idx_1;
    }
  }
lbl:
  *(int *)(uintptr_t)(0xa7a8) = idx;
  return 0;
}

/** @brief acq_shm_arbiter_cc62c @ c000:c62c (phys 0xCC62C, 0xCC62C..0xCC6AE, 131 B) */
void acq_shm_arbiter_cc62c(int arg0)
{
    uint16_t val = 0;
    int reg_bx = 0;
    uint16_t seg_es = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var [2] = {0};
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)reg_bx;
    (void)seg_es;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot;
  val = *(uint16_t *)(uintptr_t)(arg0 * 2 + -0x7de0);
  tbc_call((const void *)acq_mcu_bank_c62ac, val);
  if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a2)) {
    slot = (*(uint16_t *)(uintptr_t)(reg_bx + 4) & 0x20) >> 5;
  }
  else {
    slot = (*(uint16_t *)(uintptr_t)(reg_bx + 4) & 0x40) >> 6;
  }
  (*(tbc_fn_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(0xc0c))
            (0xc62a,*(uint8_t *)(uintptr_t)(reg_bx + 2),slot,*(uint16_t *)(uintptr_t)(0xb408),tmp_var);
  tbc_call((const void *)acq_shm_arbiter_cc6af, val);
  return;
}

/** @brief acq_shm_arbiter_cc6af @ c000:c6af (phys 0xCC6AF, 0xCC6AF..0xCC719, 107 B) */
void acq_shm_arbiter_cc6af(int arg0,uint32_t arg1)
{
    uint16_t reg_bx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_bx;
    (void)val;
    (void)seg_ds;
  if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a2)) {
    while( true ) {
      val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
      tbc_call((const void *)acq_acq_sweep_c6bee, arg0);
      arg0 = *(int *)(uintptr_t)((int)(uintptr_t)arg1 + 6);
      if (arg0 == -0xd) break;
      tbc_call((const void *)acq_mcu_bank_c62ac, arg0);
      arg1 = CONCAT22(val,reg_bx);
    }
  }
  else {
    tbc_call((const void *)acq_acq_sweep_c6bee, arg0);
  }
  return;
}

/** @brief acq_shm_arbiter_cc71a @ c000:c71a (phys 0xCC71A, 0xCC71A..0xCC75F, 70 B) */
void acq_shm_arbiter_cc71a(uint16_t arg0,int arg1,uint16_t arg2,uint16_t *arg3,uint16_t *arg4)
{
    uint32_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)val_2;
    (void)seg_ds;
  val = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  idx = (int)(uintptr_t)val;
  tbc_call((const void *)acq_acq_sweep_c68c2, idx + (3 - arg1),val_2);
  val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(idx + (arg0 & 3) * 10 + 0x2a09);
  val_2 = tbc_call((const void *)acq_shm_arbiter_cc84e, val_1);
  *arg3 = val_2;
  val_2 = tbc_call((const void *)acq_shm_arbiter_cc84e, val_1);
  *arg4 = val_2;
  return;
}

/** @brief acq_shm_arbiter_cc760 @ c006:c700 (phys 0xCC760, 0xCC760..0xCC7B5, 86 B) */
void acq_shm_arbiter_cc760(void)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int saved_bp = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t uStack0004 = 0;
    uint16_t uStack0008 = 0;
    uint16_t uStack000a = 0;
    uint16_t uStack000c = 0;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)saved_bp;
    (void)seg_ss;
    (void)seg_ds;
    (void)uStack0004;
    (void)uStack0008;
    (void)uStack000a;
    (void)uStack000c;
  val = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(saved_bp + -0x12) +
                          (*(uint16_t *)(uintptr_t)(saved_bp + 6) & 3) * 10 + 0x2a09);
  val_2 = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + 6) * 2 + 0x306);
  uStack000c = *(uint16_t *)(uintptr_t)(saved_bp + -8);
  uStack0004 = 0xc794;
  uStack0008 = val;
  uStack000a = val_2;
  val_1 = tbc_call((const void *)acq_shm_arbiter_cc84e);
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 0xc) = val_1;
  uStack000c = *(uint16_t *)(uintptr_t)(saved_bp + -10);
  uStack0004 = 0xc7a7;
  uStack0008 = val;
  uStack000a = val_2;
  val_2 = tbc_call((const void *)acq_shm_arbiter_cc84e);
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 0x10) = val_2;
  return;
}

/** @brief acq_shm_arbiter_cc7b6 @ c000:c7b6 (phys 0xCC7B6, 0xCC7B6..0xCC84D, 152 B) */
void acq_shm_arbiter_cc7b6(uint16_t arg0,int arg1,uint16_t arg2,uint16_t *arg3,uint16_t *arg4)
{
    uint32_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)val_2;
    (void)seg_ds;
  val = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
  idx = (int)(uintptr_t)val;
  tbc_call((const void *)acq_shm_arbiter_cba6b, idx + (3 - arg1),val_2);
  val_1 = (uint16_t)*(uint8_t *)(uintptr_t)(idx + (arg0 & 3) * 10 + 0x2a09);
  val_2 = tbc_call((const void *)acq_shm_arbiter_cc8e1, val_1);
  *arg3 = val_2;
  val_2 = tbc_call((const void *)acq_shm_arbiter_cc8e1, val_1);
  *arg4 = val_2;
  return;
}

/** @brief acq_shm_arbiter_cc84e @ c000:c84e (phys 0xCC84E, 0xCC84E..0xCC8E0, 147 B) */
uint16_t acq_shm_arbiter_cc84e(int arg0,uint16_t arg1,int arg2)
{
    int idx = 0;
    uint8_t val = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_1 = 0;
    uint32_t slot_1 = 0;
    int slot = 0;
    uint16_t slot_3 = 0;
    uint32_t slot_2 = 0;
    uint8_t sp_slot_1 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)val;
    (void)ch;
    (void)ch_1;
    (void)val_1;
    (void)slot_1;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
    (void)sp_slot_1;
    (void)sp_slot;
  TBC_LO16(slot_1) = arg0 * 0x14;
  slot_3 = 0;
  TBC_HI16(slot_1) = 0;
  slot = (int)(uintptr_t)slot_1;
  slot_1 = tbc_call((const void *)crt_lower_str_mem_c0cd3);
  arg2 = arg2 + -3;
  idx = arg2 >> 0xf;
  tbc_call((const void *)crt_lower_math32_c0dea, 1,0);
  val_1 = tbc_call((const void *)crt_lrem_signed, arg2,idx);
  tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
  ch_1 = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
  ch = (int)(uintptr_t)&slot_1 < 0;
  val = &sp_slot == (uint8_t *)(uintptr_t)(0x14);
  slot_2 = tbc_call((const void *)crt_lower_math32_c0e1c);
  TBC_HI16(slot_1) = 0xffff;
  TBC_LO16(slot_1) = 0xe0c0;
  tbc_call((const void *)crt_noop_stub);
  if (ch_1 == ch) {
    TBC_LO16(slot_2) = 0xe0c0;
  }
  else {
    TBC_HI16(slot_1) = 0;
    TBC_LO16(slot_1) = 8000;
    tbc_call((const void *)crt_noop_stub);
    if ((bool)val || ch_1 != ch) {
      TBC_LO16(slot_2) = 8000;
    }
  }
  return (uint16_t)(uintptr_t)slot_2;
}

/** @brief acq_shm_arbiter_cc8e1 @ c000:c8e1 (phys 0xCC8E1, 0xCC8E1..0xCC974, 148 B) */
uint16_t acq_shm_arbiter_cc8e1(int arg0,uint16_t arg1,int arg2)
{
    int idx = 0;
    uint8_t val = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_1 = 0;
    uint32_t slot_1 = 0;
    int slot = 0;
    uint16_t slot_3 = 0;
    uint32_t slot_2 = 0;
    uint8_t sp_slot_1 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)val;
    (void)ch;
    (void)ch_1;
    (void)val_1;
    (void)slot_1;
    (void)slot;
    (void)slot_3;
    (void)slot_2;
    (void)sp_slot_1;
    (void)sp_slot;
  TBC_LO16(slot_1) = arg0 * 0x14;
  slot_3 = 0;
  TBC_HI16(slot_1) = 0;
  slot = (int)(uintptr_t)slot_1;
  slot_1 = tbc_call((const void *)crt_lower_str_mem_c0cd3);
  arg2 = arg2 + -0xc0;
  idx = arg2 >> 0xf;
  tbc_call((const void *)crt_lower_math32_c0dea, 1,0);
  val_1 = tbc_call((const void *)crt_lrem_signed, arg2,idx);
  tbc_call((const void *)acq_acq_sweep_c73b9, val_1);
  ch_1 = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
  ch = (int)(uintptr_t)&slot_1 < 0;
  val = &sp_slot == (uint8_t *)(uintptr_t)(0x14);
  slot_2 = tbc_call((const void *)crt_lower_math32_c0e1c);
  TBC_HI16(slot_1) = 0xffff;
  TBC_LO16(slot_1) = 0xe0c0;
  tbc_call((const void *)crt_noop_stub);
  if (ch_1 == ch) {
    TBC_LO16(slot_2) = 0xe0c0;
  }
  else {
    TBC_HI16(slot_1) = 0;
    TBC_LO16(slot_1) = 8000;
    tbc_call((const void *)crt_noop_stub);
    if ((bool)val || ch_1 != ch) {
      TBC_LO16(slot_2) = 8000;
    }
  }
  return (uint16_t)(uintptr_t)slot_2;
}

/** @brief acq_shm_arbiter_cc975 @ c000:c975 (phys 0xCC975, 0xCC975..0xCC9AD, 56 B) */
void acq_shm_arbiter_cc975(uint16_t arg0,int arg1,int arg2)
{
    uint32_t val = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
  val = tbc_call((const void *)crt_lrem_signed, arg1 - arg2,arg1 - arg2 >> 0xf);
  tbc_call((const void *)acq_acq_sweep_c73b9, val);
  return;
}

/** @brief acq_shm_arbiter_cc9ae @ c000:c9ae (phys 0xCC9AE, 0xCC9AE..0xCC9D2, 37 B) */
int acq_shm_arbiter_cc9ae(int arg0)
{
    (void)arg0;
  if (arg0 < -7999) {
    arg0 = -8000;
  }
  else if (7999 < arg0) {
    arg0 = -8000;
  }
  return arg0;
}

/** @brief acq_ipc_ring_cc9d3 @ c000:c9d3 (phys 0xCC9D3, 0xCC9D3..0xCCC0C, 568 B) */
int acq_ipc_ring_cc9d3(uint32_t arg0,int arg1,int *arg2)
{
    uint32_t val = 0;
    uint32_t val_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    int idx_3 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int frame_buf [68] = {0};
    uint32_t slot_9 = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    int slot_1 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    uint32_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)idx_3;
    (void)val_2;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_buf;
    (void)slot_9;
    (void)tmp_var;
    (void)slot_8;
    (void)slot_7;
    (void)slot_1;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot;
  tmp_var = 0x22;
  slot_7 = *(uint16_t *)(uintptr_t)(0xb408);
  idx = *(int *)(uintptr_t)(0xa7a8) + *(int *)(uintptr_t)(0xa7ae);
  slot_2 = -1;
  idx_3 = *(int *)(uintptr_t)(0xa7a8);
  while( true ) {
    idx_2 = (int)(uintptr_t)arg0;
    val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    if (idx <= idx_3) break;
    slot_2 = slot_2 + 1;
    idx_1 = *(int *)(uintptr_t)(slot_2 * 2 + 0xc12) * 2;
    *(int *)(uintptr_t)(idx_1 + idx_2) = *(int *)(uintptr_t)(idx_1 + idx_2) + 1;
    if (*(int *)(uintptr_t)(idx_1 + idx_2) == arg1) {
      tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx_3 * 2 + -0x7de0));
      slot = CONCAT22(val_2,idx_1);
      if (*(uint16_t *)(uintptr_t)(0xa7a6) < *(uint16_t *)(uintptr_t)(0xa7a2)) {
        slot_8 = (*(uint16_t *)(uintptr_t)(idx_1 + 4) & 0x20) >> 5;
      }
      else {
        slot_8 = (*(uint16_t *)(uintptr_t)(idx_1 + 4) & 0x40) >> 6;
      }
      tbc_call((const void *)acq_mcu_bank_c9eb8, *(uint8_t *)(uintptr_t)(idx_1 + 2));
      frame_buf[slot_2] = 1;
    }
    else {
      frame_buf[slot_2] = 0;
    }
    idx_3 = idx_3 + 1;
  }
  slot_3 = 0;
  if (arg1 == 1) {
    slot_2 = -1;
    for (idx_3 = *(int *)(uintptr_t)(0xa7a8); ((*arg2 != 0 && (slot_3 < 99)) && (idx_3 < idx));
        idx_3 = idx_3 + 1) {
      slot_2 = slot_2 + 1;
      if (*(int *)(uintptr_t)(*(int *)(uintptr_t)(slot_2 * 2 + 0xc12) * 2 + idx_2) == 2) {
        *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(slot_2 * 2 + 0xc12) * 2 + idx_2) = 1;
        arg2 = (int *)CONCAT22(TBC_HI16(arg2),(int *)(uintptr_t)(arg2) + -1);
        slot_3 = slot_3 + 1;
        tbc_call((const void *)acq_shm_arbiter_cc62c, idx_3);
        if (*(int *)(uintptr_t)(0xa828) != 0) {
          slot_4 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1);
          if (slot_4 != 0) {
lbl:
            slot_2 = -1;
            for (idx_3 = *(int *)(uintptr_t)(0xa7a8); idx_3 < idx; idx_3 = idx_3 + 1) {
              slot_2 = slot_2 + 1;
              if (frame_buf[slot_2] != 0) {
                val = *(uint32_t *)(uintptr_t)(*(int *)(uintptr_t)(slot_2 * 2 + 0xc12) * 4 + -0x463a);
                *(uint8_t *)(uintptr_t)((int)(uintptr_t)val + 0x2ba1) = 0x22;
              }
            }
            return slot_4;
          }
        }
      }
    }
  }
  if (slot_3 == 0) {
    tbc_call((const void *)mcu_sync_all_impl);
  }
  slot_2 = -1;
  idx_3 = *(int *)(uintptr_t)(0xa7a8);
  do {
    if (idx <= idx_3) {
      return 0;
    }
    slot_2 = slot_2 + 1;
    if (frame_buf[slot_2] != 0) {
      while (idx_2 = tbc_call((const void *)acq_acq_sweep_c9d28, *(int *)(uintptr_t)(slot_2 * 2 + 0xc12) << 2), idx_2 != 0) {
        if (*(int *)(uintptr_t)(0xa828) != 0) {
          slot_4 = tbc_call((const void *)exec_ipc_poll_and_apply_impl, 1);
          if (slot_4 != 0) goto lbl;
        }
      }
      idx_2 = *(int *)(uintptr_t)(slot_2 * 2 + 0xc12) * 4;
      slot_9 = *(uint32_t *)(uintptr_t)(idx_2 + -0x463a);
      val_1 = (uint32_t)(uintptr_t)slot_9 >> 0x10;
      slot_5 = *(uint16_t *)(uintptr_t)(idx_3 * 2 + -0x7de0);
      tbc_call((const void *)acq_mcu_bank_c62ac, slot_5);
      slot = CONCAT22((int)(uintptr_t)val_1,idx_2);
      tbc_call((const void *)acq_shm_arbiter_cc6af, slot_5);
    }
    idx_3 = idx_3 + 1;
  } while( true );
}

/** @brief ipc_op2f_acq_upload_table @ d10f:000b (phys 0xD10FB, 0xD10FB..0xD1643, 1353 B) */
uint16_t ipc_op2f_acq_upload_table(uint16_t arg0,uint32_t arg1)
{
    uint16_t * word_ptr = 0;
    uint8_t val_3 = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val_7 = 0;
    uint16_t val_8 = 0;
    uint8_t flag_1 = 0;
    char ret_ah = 0;
    int idx_3 = 0;
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint8_t val_1 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_2 = 0;
    long val32 = 0;
    uint32_t val_4 = 0;
    uint8_t *frame_buf_1 = 0;
    uint16_t * frame_ptr_1 = 0;
    uint8_t frame_buf [2] = {0};
    int slot_3 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    int slot = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t * frame_ptr = 0;
    uint32_t slot_4 = 0;
    uint8_t sp_slot = 0;
    uint8_t sp_slot_1 = 0;
    uint32_t reg_tmp = 0;
    uint32_t reg_tmp_1 = 0;
    uint32_t reg_tmp_5 = 0;
    uint32_t reg_tmp_2 = 0;
    uint32_t reg_tmp_4 = 0;
    uint32_t reg_tmp_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)word_ptr;
    (void)val_3;
    (void)val_5;
    (void)val_6;
    (void)word_ptr_1;
    (void)val_7;
    (void)val_8;
    (void)flag_1;
    (void)ret_ah;
    (void)idx_3;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)val;
    (void)seg_ds;
    (void)flag;
    (void)val_1;
    (void)ch;
    (void)ch_1;
    (void)val_2;
    (void)val32;
    (void)val_4;
    (void)frame_buf_1;
    (void)frame_ptr_1;
    (void)frame_buf;
    (void)slot_3;
    (void)slot_11;
    (void)slot_10;
    (void)slot_2;
    (void)slot_1;
    (void)slot_9;
    (void)slot_8;
    (void)slot;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)frame_ptr;
    (void)slot_4;
    (void)sp_slot;
    (void)sp_slot_1;
    (void)reg_tmp;
    (void)reg_tmp_1;
    (void)reg_tmp_5;
    (void)reg_tmp_2;
    (void)reg_tmp_4;
    (void)reg_tmp_3;
  frame_ptr_1 = (uint16_t *)(uintptr_t)(0x1106);
  tbc_call((const void *)acq_acq_table_d1644);
  val_3 = *(uint8_t *)(uintptr_t)(0xa81f);
  *(uint8_t *)(uintptr_t)(0xa81f) = *(uint8_t *)(uintptr_t)(0xa821);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx_1 = (int)(uintptr_t)arg1;
  val_6 = *(uint16_t *)(uintptr_t)(idx_1 + 6);
  idx_2 = *(int *)(uintptr_t)(idx_1 + 8);
  word_ptr_1 = (uint16_t *)(uintptr_t)*(int *)(uintptr_t)(idx_1 + 4);
  idx = (int)(uintptr_t)word_ptr_1 >> 1;
  frame_ptr_1 = (uint16_t *)(uintptr_t)(0xd10f);
  TBC_HI16(frame_buf_1) = 0x1135;
  tbc_call((const void *)acq_acq_table_d167b);
  val_5 = *(uint16_t *)(uintptr_t)(0xb3fc);
  word_ptr = (uint16_t *)(uintptr_t)(0xb3fc);
  *word_ptr = *word_ptr & 0xfffe;
  flag = *word_ptr == 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  slot_6 = 0x10;
  slot_5 = 1;
  frame_ptr_1 = (uint16_t *)(uintptr_t)(0x1);
  TBC_HI16(frame_buf_1) = 0xd10f;
  TBC_LO16(frame_buf_1) = 0x116b;
  frame_ptr = word_ptr_1;
  tbc_call((const void *)crt_noop_stub);
  if (flag) {
    slot_11 = 0x8080;
lbl:
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(frame_buf_1) = slot_11;
    TBC_LO16(frame_buf_1) = word_ptr_1;
    slot_4 = tbc_call((const void *)acq_acq_table_d16db, 1);
    flag = &sp_slot == (uint8_t *)(uintptr_t)(0x46);
    TBC_HI16(frame_buf_1) = 0xd10f;
    TBC_LO16(frame_buf_1) = 0x118f;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    val_7 = slot_11;
    val32 = slot_4;
    if (!flag) goto lbl_5;
  }
  else {
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0xffff);
    TBC_HI16(frame_buf_1) = 0xc0cb;
    TBC_LO16(frame_buf_1) = 0x11b2;
    tbc_call((const void *)crt_noop_stub);
    if (flag) {
      slot_11 = 0xf77f;
      goto lbl;
    }
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(frame_buf_1) = 0xc0cb;
    TBC_LO16(frame_buf_1) = 0x11cb;
    tbc_call((const void *)crt_noop_stub);
    if (flag) {
      slot_11 = 0x880;
      goto lbl;
    }
    val_7 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + idx * 2 + 4);
    TBC_HI8(slot_11) = (uint8_t)(val_7 >> 8);
    ch_1 = SBORROW1(ret_ah,ret_ah);
    slot_7 = (uint16_t)(uintptr_t)TBC_HI8(slot_11);
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
    idx_3 = idx * 4;
    ch = idx_3 < 0;
    val_1 = idx_3 == 0;
    TBC_HI16(frame_buf_1) = *(uint16_t *)(uintptr_t)(idx_3 + -0x4d12);
    TBC_LO16(frame_buf_1) = *(uint16_t *)(uintptr_t)(idx_3 + -0x4d14);
    val_2 = tbc_call((const void *)crt_lower_math32_c0e1c);
    TBC_HI16(frame_buf_1) = 0xc0cb;
    TBC_LO16(frame_buf_1) = 0x1223;
    tbc_call((const void *)crt_noop_stub);
    if (!(bool)val_1 && ch_1 == ch) {
      idx_3 = -(int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      val_8 = (uint16_t)(uintptr_t)((int)(uintptr_t)val_2 != 0);
      ch_1 = SBORROW2(idx_3,val_8);
      idx_3 = idx_3 - val_8;
      val_2 = CONCAT22(idx_3,-(int)(uintptr_t)val_2);
      ch = idx_3 < 0;
    }
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0x7d0);
    TBC_HI16(frame_buf_1) = 0xc0cb;
    TBC_LO16(frame_buf_1) = 0x1257;
    tbc_call((const void *)crt_noop_stub);
    if (ch_1 == ch) {
      TBC_LO16(frame_buf_1) = 0xc0cb;
      reg_tmp = val_2;
      val_2 = tbc_call((const void *)crt_lower_str_mem_c0cd3);
      TBC_LO16(frame_buf_1) = 0xc0cb;
      reg_tmp_1 = val_2;
      slot = tbc_call((const void *)acq_acq_sweep_c739f);
      ch = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
      ch_1 = (int)(uintptr_t)frame_buf < 0;
      frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(frame_buf_1) = 0xc721;
      TBC_LO16(frame_buf_1) = 0x12a1;
      tbc_call((const void *)crt_noop_stub);
      flag_1 = TBC_HI8(slot_11);
      if (ch == ch_1) {
        slot = (val_7 & 0xff) - slot;
        if (slot < 0) {
          if (slot_7 == 0) goto lbl_1;
          slot = slot + 0x40;
          flag_1 = TBC_HI8(slot_11) - 1;
        }
      }
      else {
        slot = (val_7 & 0xff) + slot;
        if (0xff < slot) {
          if (slot_7 == 0xff) goto lbl_1;
          slot = slot + -0x40;
          flag_1 = TBC_HI8(slot_11) + 1;
        }
      }
      TBC_LO8(slot_7) = flag_1;
      slot_11 = CONCAT11((uint8_t)slot_7,(uint8_t)slot);
      goto lbl;
    }
    slot = 0x80;
    slot_11 = CONCAT11(TBC_HI8(slot_11),0x80);
    slot_8 = 0;
    slot_9 = 0xff;
    slot_1 = 0;
    slot_10 = 1;
    while( true ) {
      frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(frame_buf_1) = slot_11;
      TBC_LO16(frame_buf_1) = word_ptr_1;
      val32 = tbc_call((const void *)acq_acq_table_d16db, slot_10);
      ch = SCARRY2((int)(uintptr_t)frame_buf_1,4);
      ch_1 = (int)(uintptr_t)&frame_ptr_1 < 0;
      val_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x46);
      TBC_HI16(frame_buf_1) = 0xd10f;
      TBC_LO16(frame_buf_1) = 0x132d;
      slot_4 = val32;
      tbc_call((const void *)crt_lower_math32_c0e2b);
      val_7 = slot_11;
      if ((bool)val_1) break;
      slot_10 = 0;
      frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
      frame_buf_1 = (uint8_t  *)(uintptr_t)(slot_4);
      val_2 = tbc_call((const void *)crt_lower_math32_c0e1c);
      TBC_HI16(frame_buf_1) = 0xc0cb;
      TBC_LO16(frame_buf_1) = 0x1357;
      tbc_call((const void *)crt_noop_stub);
      if (!(bool)val_1 && ch == ch_1) {
        val_2 = CONCAT22(-(uint16_t)(uintptr_t)((int)(uintptr_t)val_2 != 0) - (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10),-(int)(uintptr_t)val_2);
      }
      TBC_LO16(frame_buf_1) = 0xc0cb;
      reg_tmp_5 = val_2;
      val_4 = tbc_call((const void *)crt_lower_str_mem_c0cd3);
      TBC_LO16(frame_buf_1) = 0xc0cb;
      reg_tmp_2 = val_4;
      slot_3 = tbc_call((const void *)acq_acq_sweep_c739f);
      ch_1 = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
      ch = (int)(uintptr_t)frame_buf < 0;
      flag = &sp_slot == (uint8_t *)(uintptr_t)(0x42);
      frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(frame_buf_1) = 0xc721;
      TBC_LO16(frame_buf_1) = 0x13bf;
      tbc_call((const void *)crt_noop_stub);
      if (flag) {
lbl_3:
        slot_8 = 0;
        slot_9 = 0xff;
        slot_2 = 0;
        goto lbl_4;
      }
      frame_ptr_1 = (uint16_t *)(uintptr_t)(0x3e8);
      TBC_HI16(frame_buf_1) = 0xc0cb;
      TBC_LO16(frame_buf_1) = 0x13d1;
      tbc_call((const void *)crt_noop_stub);
      if (ch_1 == ch) goto lbl_3;
      frame_ptr_1 = (uint16_t *)(uintptr_t)(0xff);
      TBC_HI16(frame_buf_1) = 0xc0cb;
      TBC_LO16(frame_buf_1) = 0x13e3;
      tbc_call((const void *)crt_noop_stub);
      if (ch_1 != ch) {
        slot_3 = 0xff;
      }
      frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
      TBC_HI16(frame_buf_1) = 0xc0cb;
      TBC_LO16(frame_buf_1) = 0x13fe;
      tbc_call((const void *)crt_noop_stub);
      val32 = slot_4;
      if (ch_1 == ch) {
        slot_9 = slot_7;
        val_8 = slot_7 - slot_3;
        if ((int)(uintptr_t)(slot_7 - slot_3) < (int)(uintptr_t)slot_8) {
          if (slot_8 == slot_7) goto lbl_2;
          slot_7 = slot_8;
          val_8 = slot_7;
        }
      }
      else {
        slot_8 = slot_7;
        val_8 = slot_7 + slot_3;
        if ((int)(uintptr_t)slot_9 < (int)(uintptr_t)(slot_7 + slot_3)) {
          if (slot_7 == slot_9) goto lbl_2;
          slot_7 = slot_9;
          val_8 = slot_7;
        }
      }
      slot_7 = val_8;
      slot_1 = slot_1 + 1;
      if (9 < slot_1) break;
      slot_11 = CONCAT11((uint8_t)slot_7,(uint8_t)slot_11);
    }
  }
lbl_1:
  slot_11 = val_7;
  val32 = 0;
lbl_2:
  slot_5 = 0;
lbl_5:
  TBC_HI16(slot_4) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
  TBC_LO16(slot_4) = (uint16_t)(uintptr_t)val32;
  idx_2 = idx * 4;
  flag = idx_2 == 0;
  *(uint16_t *)(uintptr_t)(idx_2 + -0x4d14) = (uint16_t)(uintptr_t)slot_4;
  *(uint16_t *)(uintptr_t)(idx_2 + -0x4d12) = TBC_HI16(slot_4);
  frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
  TBC_HI16(frame_buf_1) = 0xc0cb;
  TBC_LO16(frame_buf_1) = 0x15c5;
  slot_4 = val32;
  tbc_call((const void *)crt_lower_math32_c0e2b);
  if (!flag) {
    slot_4 = slot_4 + 3000000;
  }
  frame_ptr_1 = &slot_6;
  TBC_HI16(frame_buf_1) = *(uint16_t *)(uintptr_t)(idx_1 + 2);
  TBC_LO16(frame_buf_1) = 0xc0cb;
  tbc_call((const void *)exec_ipc_send_msg_impl);
  frame_ptr_1 = (uint16_t *)(uintptr_t)(0xcb70);
  TBC_HI16(frame_buf_1) = 0x15ec;
  tbc_call((const void *)acq_acq_table_d16bd);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + idx * 2 + 4) = slot_11;
  TBC_HI16(frame_buf_1) = 0xd10f;
  TBC_LO16(frame_buf_1) = 0x1608;
  frame_ptr_1 = word_ptr_1;
  tbc_call((const void *)tb_holdoff_trig_c54fa);
  *(uint8_t *)(uintptr_t)(0xa81f) = val_3;
  *(uint16_t *)(uintptr_t)(0xb3fc) = val_5;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val_5;
  *(uint16_t *)(uintptr_t)(idx * 4 + 0x73e) = 0;
  *(uint16_t *)(uintptr_t)(idx * 4 + 0x740) = 0;
  *(uint8_t *)(uintptr_t)(idx + 0x84e) = 0;
  return 9;
lbl_4:
  frame_ptr_1 = (uint16_t *)(uintptr_t)(0x3e8);
  TBC_HI16(frame_buf_1) = 0xc0cb;
  TBC_LO16(frame_buf_1) = 0x1592;
  tbc_call((const void *)crt_noop_stub);
  val32 = CONCAT22(idx_2 + -0x2e + (uint16_t)(uintptr_t)(0xc6bf < val_6),val_6 + 0x3940);
  if (ch_1 != ch) {
    TBC_LO16(frame_buf_1) = 0xc0cb;
    reg_tmp_4 = val_2;
    val_2 = tbc_call((const void *)crt_lower_str_mem_c0cd3);
    TBC_LO16(frame_buf_1) = 0xc0cb;
    reg_tmp_3 = val_2;
    slot_3 = tbc_call((const void *)acq_acq_sweep_c739f);
    ch = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
    ch_1 = (int)(uintptr_t)frame_buf < 0;
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0xff);
    TBC_HI16(frame_buf_1) = 0xc721;
    TBC_LO16(frame_buf_1) = 0x14ae;
    tbc_call((const void *)crt_noop_stub);
    if (ch != ch_1) {
      slot_3 = 0xff;
    }
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(frame_buf_1) = 0xc0cb;
    TBC_LO16(frame_buf_1) = 0x14c9;
    tbc_call((const void *)crt_noop_stub);
    val_7 = slot_11;
    if (ch == ch_1) {
      slot_9 = slot;
      idx_3 = slot - slot_3;
      if (slot - slot_3 < (int)(uintptr_t)slot_8) {
        if (slot_8 == slot) goto lbl_1;
        slot = slot_8;
        idx_3 = slot;
      }
    }
    else {
      slot_8 = slot;
      idx_3 = slot + slot_3;
      if ((int)(uintptr_t)slot_9 < slot + slot_3) {
        if (slot == slot_9) goto lbl_1;
        slot = slot_9;
        idx_3 = slot;
      }
    }
    slot = idx_3;
    slot_2 = slot_2 + 1;
    if (9 < slot_2) goto lbl_1;
    slot_11 = CONCAT11(TBC_HI8(slot_11),(uint8_t)slot);
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
    TBC_HI16(frame_buf_1) = slot_11;
    TBC_LO16(frame_buf_1) = word_ptr_1;
    val32 = tbc_call((const void *)acq_acq_table_d16db, 0);
    ch_1 = SCARRY2((int)(uintptr_t)frame_buf_1,4);
    ch = (int)(uintptr_t)&frame_ptr_1 < 0;
    val_1 = &sp_slot == (uint8_t *)(uintptr_t)(0x46);
    TBC_HI16(frame_buf_1) = 0xd10f;
    TBC_LO16(frame_buf_1) = 0x1539;
    slot_4 = val32;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    val_7 = slot_11;
    if ((bool)val_1) goto lbl_1;
    frame_ptr_1 = (uint16_t *)(uintptr_t)(0x0);
    frame_buf_1 = (uint8_t  *)(uintptr_t)(slot_4);
    val_2 = tbc_call((const void *)crt_lower_math32_c0e1c);
    TBC_HI16(frame_buf_1) = 0xc0cb;
    TBC_LO16(frame_buf_1) = 0x155e;
    tbc_call((const void *)crt_noop_stub);
    if (!(bool)val_1 && ch_1 == ch) {
      idx_3 = -(int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
      val_7 = (uint16_t)(uintptr_t)((int)(uintptr_t)val_2 != 0);
      ch_1 = SBORROW2(idx_3,val_7);
      idx_3 = idx_3 - val_7;
      val_2 = CONCAT22(idx_3,-(int)(uintptr_t)val_2);
      ch = idx_3 < 0;
    }
    goto lbl_4;
  }
  goto lbl_5;
}

/** @brief acq_acq_table_d1644 @ d000:1644 (phys 0xD1644, 0xD1644..0xD167A, 55 B) */
void acq_acq_table_d1644(void)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)idx;
    (void)seg_ds;
  val = *(uint16_t *)(uintptr_t)(0x5d4);
  *(uint16_t *)(uintptr_t)(0x5d4) = 0;
  idx = *(int *)(uintptr_t)(0xa822);
  tbc_call((const void *)acq_task_service_ca6e9);
  if (*(int *)(uintptr_t)(0xa822) != 0) {
    tbc_call((const void *)oper_isr_handler_ca8be, 0xca06);
  }
  if (idx == 0) {
    tbc_call((const void *)mcu_sync_all_impl);
  }
  *(uint16_t *)(uintptr_t)(0x5d4) = val;
  return;
}

/** @brief acq_acq_table_d167b @ d000:167b (phys 0xD167B, 0xD167B..0xD16BC, 66 B) */
uint16_t acq_acq_table_d167b(int arg0)
{
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)seg_ds;
  if ((*(int *)(uintptr_t)(0xb476) == 2) && ((int)(uintptr_t)(uint16_t)*(uint8_t *)(uintptr_t)(0xb47d) >> 1 == arg0 >> 1)) {
    tbc_call((const void *)acq_mcu_sync_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
    tbc_call((const void *)acq_acq_sweep_c9e33, *(uint8_t *)(uintptr_t)(0xb47d));
    val = 1;
  }
  else {
    val = 0;
  }
  return val;
}

/** @brief acq_acq_table_d16bd @ d000:16bd (phys 0xD16BD, 0xD16BD..0xD16DA, 30 B) */
void acq_acq_table_d16bd(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if (arg0 != 0) {
    tbc_call((const void *)acq_mcu_sync_d4292, *(uint8_t *)(uintptr_t)(0xb47d));
  }
  return;
}

/** @brief acq_acq_table_d16db @ d000:16db (phys 0xD16DB, 0xD16DB..0xD1775, 155 B) */
uint16_t acq_acq_table_d16db(int arg0,uint16_t arg1)
{
    int idx = 0;
    uint16_t seg_ss = 0;
    bool flag = 0;
    uint32_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t frame_buf [7] = {0};
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)seg_ss;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)frame_buf;
    (void)sp_slot;
  if (arg0 != 0) {
    val_2 = 0;
    val_1 = 0;
    tbc_call((const void *)tb_holdoff_trig_c5581, arg1);
    flag = &sp_slot == (uint8_t *)(uintptr_t)(0x22);
    tbc_call((const void *)crt_lower_math32_c0e2b, val_1,val_2);
    if (flag) {
      return 0;
    }
  }
  idx = 0;
  while( true ) {
    if (1 < idx) {
      val_1 = tbc_call((const void *)crt_lower_math32_c0f10, 1,0);
      return val_1;
    }
    val_2 = 0;
    val_1 = 0;
    val = tbc_call((const void *)tb_holdoff_trig_c5581, arg1);
    flag = &sp_slot == (uint8_t *)(uintptr_t)(0x22);
    tbc_call((const void *)crt_lower_math32_c0e2b, val_1,val_2);
    if (flag) break;
    frame_buf[idx * 2] = (int)(uintptr_t)val;
    frame_buf[idx * 2 + 1] = (int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    idx = idx + 1;
  }
  return 0;
}

/** @brief acq_mcu_bank_d1777 @ d000:1777 (phys 0xD1777, 0xD1777..0xD19F5, 639 B) */
void acq_mcu_bank_d1777(void)
{
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    long val32 = 0;
    uint32_t val_1 = 0;
    uint16_t val_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)val;
    (void)seg_ds;
    (void)val32;
    (void)val_1;
    (void)val_2;
    (void)slot_1;
    (void)slot;
  if (((*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd0) != 0x3f3) ||
      (*(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a) != -0x2153)) ||
     (*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 2) != ~*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a))) {
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a) = 0xdead;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 2) = ~*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13a);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xd0) = 0x3f3;
    for (idx_1 = 0; idx_1 < 0x44; idx_1 = idx_1 + 1) {
      *(uint8_t *)(uintptr_t)(idx_1 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 0;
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
      val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(idx_1 + 0xdc) = 0x8d80;
      *(uint16_t *)(uintptr_t)(idx_1 + 0xde) = 0x5b;
      val32 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0xb73c),*(uint16_t *)(uintptr_t)(0xb73e));
      val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(idx_1 + 0xe4) = (int)(uintptr_t)(val32 + -0xdea80);
      *(uint16_t *)(uintptr_t)(idx_1 + 0xe6) = (int)(uintptr_t)((uint32_t)(uintptr_t)(val32 + -0xdea80) >> 0x10);
    }
    else {
      val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(idx_1 + 0xdc) = 0x4b40;
      *(uint16_t *)(uintptr_t)(idx_1 + 0xde) = 0x4c;
      val32 = tbc_call((const void *)crt_lower_math32_c0e1c, *(uint16_t *)(uintptr_t)(0xb73c),*(uint16_t *)(uintptr_t)(0xb73e));
      val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
      idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
      *(uint16_t *)(uintptr_t)(idx_1 + 0xe4) = (int)(uintptr_t)(val32 + -0xdea80);
      *(uint16_t *)(uintptr_t)(idx_1 + 0xe6) = (int)(uintptr_t)((uint32_t)(uintptr_t)(val32 + -0xdea80) >> 0x10);
    }
    val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
    idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
    *(uint16_t *)(uintptr_t)(idx_1 + 0xe0) = 0x27c0;
    *(uint16_t *)(uintptr_t)(idx_1 + 0xe2) = 9;
    val_2 = 0;
    val = 1;
    tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0x12e),*(uint16_t *)(uintptr_t)(0x130));
    val_1 = tbc_call((const void *)crt_lower_math32_c0e03, val,val_2);
    val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x13a) >> 0x10);
    idx_1 = (int)*(uint32_t *)(uintptr_t)(0x13a);
    *(int *)(uintptr_t)(idx_1 + 0xe8) = -(int)(uintptr_t)val_1;
    *(int *)(uintptr_t)(idx_1 + 0xea) = -(uint16_t)(uintptr_t)((int)(uintptr_t)val_1 != 0) - (int)(uintptr_t)((uint32_t)(uintptr_t)val_1 >> 0x10);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + 0xec) = 0xdead;
  }
  slot = 0;
  for (idx_1 = 0; idx_1 < 0x22; idx_1 = idx_1 + 1) {
    if (*(char *)(uintptr_t)(idx_1 + -0x4492) == -1) {
      *(uint8_t *)(uintptr_t)(slot + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 0;
      *(uint8_t *)(uintptr_t)(slot + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8d) = 0;
    }
    else {
      for (slot_1 = 0; slot_1 < 2; slot_1 = slot_1 + 1) {
        idx_2 = slot + slot_1;
        val_1 = *(uint32_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(idx_1 + -0x4492) * 4 + -0x4708);
        if ((*(uint16_t *)(uintptr_t)((int)(uintptr_t)val_1 + slot_1 * 0x94 + 0x2a66) & 0x100) == 0) {
          *(uint8_t *)(uintptr_t)(idx_2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 0;
        }
        else {
          idx = *(int *)(uintptr_t)(0x58e);
          *(int *)(uintptr_t)(0x58e) = *(int *)(uintptr_t)(0x58e) + 1;
          *(uint8_t *)(uintptr_t)(idx + 0x590) = (char)idx_2;
          if (*(char *)(uintptr_t)(idx_2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) == '\0') {
            *(uint8_t *)(uintptr_t)(idx_2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 0x8c) = 1;
            *(uint16_t *)(uintptr_t)(idx_2 * 2 + (int)*(uint32_t *)(uintptr_t)(0x13a) + 4) = 0x8080;
          }
          tbc_call((const void *)tb_holdoff_trig_c54fa, idx_2 * 2);
        }
      }
    }
    slot = slot + 2;
  }
  return;
}

/** @brief ipc_op30_tb_load_param_block @ d19f:0007 (phys 0xD19F7, 0xD19F7..0xD1E94, 1181 B) */
uint16_t ipc_op30_tb_load_param_block(uint16_t arg0,uint32_t arg1)
{
    uint16_t val = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    int idx = 0;
    long val32 = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    int idx_3 = 0;
    uint16_t val_6 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    uint8_t val_2 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint32_t val_3 = 0;
    int slot_8 = 0;
    uint32_t slot_23 = 0;
    uint8_t frame_buf_1 [2] = {0};
    uint8_t frame_buf [6] = {0};
    uint32_t slot_22 = 0;
    uint32_t slot_21 = 0;
    uint32_t slot_20 = 0;
    uint32_t slot_19 = 0;
    int slot_7 = 0;
    uint16_t slot_18 = 0;
    uint16_t slot_17 = 0;
    uint16_t slot_16 = 0;
    uint16_t slot_15 = 0;
    uint16_t slot_14 = 0;
    uint16_t slot_13 = 0;
    uint16_t slot_12 = 0;
    int slot_6 = 0;
    int slot_5 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    int slot = 0;
    uint32_t slot_9 = 0;
    uint32_t slot_24 = 0;
    uint8_t sp_slot = 0;
    uint8_t sp_slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_4;
    (void)val_5;
    (void)idx;
    (void)val32;
    (void)idx_1;
    (void)idx_2;
    (void)idx_3;
    (void)val_6;
    (void)val_1;
    (void)seg_ds;
    (void)flag;
    (void)val_2;
    (void)ch;
    (void)ch_1;
    (void)val_3;
    (void)slot_8;
    (void)slot_23;
    (void)frame_buf_1;
    (void)frame_buf;
    (void)slot_22;
    (void)slot_21;
    (void)slot_20;
    (void)slot_19;
    (void)slot_7;
    (void)slot_18;
    (void)slot_17;
    (void)slot_16;
    (void)slot_15;
    (void)slot_14;
    (void)slot_13;
    (void)slot_12;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot_11;
    (void)slot_10;
    (void)slot;
    (void)slot_9;
    (void)slot_24;
    (void)sp_slot;
    (void)sp_slot_1;
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x1a02);
  tbc_call((const void *)acq_acq_table_d1644);
  slot_16 = (uint16_t)*(uint8_t *)(uintptr_t)(0xa81f);
  *(uint8_t *)(uintptr_t)(0xa81f) = *(uint8_t *)(uintptr_t)(0xa821);
  val = *(uint16_t *)(uintptr_t)(0xf4);
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  val_6 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  idx_2 = (int)(uintptr_t)arg1;
  idx = *(int *)(uintptr_t)(idx_2 + 4);
  slot_14 = *(uint16_t *)(uintptr_t)(idx_2 + 6);
  idx_1 = idx >> 1;
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(frame_buf);
  slot_8 = 1;
  TBC_LO16(slot_23) = idx;
  tbc_call((const void *)ipc_tb_solver_cfea0);
  val_4 = *(uint16_t *)(uintptr_t)(0xb3fc);
  val_5 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x1a68);
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0xcd00);
  TBC_LO16(slot_23) = 0x1a6e;
  slot_13 = tbc_call((const void *)acq_acq_table_d167b);
  slot_15 = *(uint16_t *)(uintptr_t)(0xde);
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0xd10f);
  val_1 = 0xd19f;
  TBC_LO16(slot_23) = 0x1a7d;
  tbc_call((const void *)acq_acq_table_d2292);
  slot_11 = 0x10;
  slot_10 = 1;
  slot = idx;
  if (*(int *)(uintptr_t)(idx_2 + 8) == 0) {
    slot_7 = *(int *)(uintptr_t)(idx_2 + 10);
    slot_18 = *(uint16_t *)(uintptr_t)(idx_2 + 0xc);
    slot_2 = 0x80;
    slot_17 = -0x7f80;
    slot_1 = 0x80;
    slot_3 = 0;
    slot_4 = 0xff;
    slot_5 = 0;
    while( true ) {
      TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(slot_23) = slot_14;
      slot_8 = slot_17;
      val_3 = tbc_call((const void *)acq_acq_table_d1f9c, val_1,idx);
      ch_1 = SCARRY2((int)(uintptr_t)&slot_8,4);
      ch = (int)(uintptr_t)&slot_23 + 2 < 0;
      val_2 = &sp_slot == (uint8_t *)(uintptr_t)(0x56);
      TBC_LO16(slot_23) = 0xd19f;
      slot_8 = 0x1b1f;
      slot_22 = val_3;
      tbc_call((const void *)crt_noop_stub);
      slot_24 = CONCAT22(TBC_HI16(slot_24),(uint16_t)(uintptr_t)slot_24);
      if ((bool)val_2) break;
      TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(slot_23) = slot_18;
      slot_8 = slot_7;
      val_3 = tbc_call((const void *)crt_lower_math32_c0e1c);
      TBC_LO16(slot_23) = 0xc0cb;
      slot_8 = 0x1b46;
      slot_19 = val_3;
      tbc_call((const void *)crt_noop_stub);
      slot_20 = slot_19;
      if (!(bool)val_2 && ch_1 == ch) {
        slot_20 = CONCAT22(-(uint16_t)(uintptr_t)((int)(uintptr_t)slot_19 != 0) - TBC_HI16(slot_19),-(int)(uintptr_t)slot_19);
      }
      slot_12 = *(uint16_t *)(uintptr_t)((slot_1 >> 6) * 2 + 0xb4);
      slot_8 = -0x3f35;
      slot_23 = slot_20;
      val_3 = tbc_call((const void *)crt_lower_str_mem_c0cd3);
      slot_8 = -0x3f35;
      slot_23 = val_3;
      val_3 = tbc_call((const void *)acq_acq_sweep_c739f);
      ch = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
      ch_1 = (int)(uintptr_t)frame_buf_1 < 0;
      flag = &sp_slot == (uint8_t *)(uintptr_t)(0x52);
      TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(slot_23) = 0xc721;
      slot_8 = 0x1bae;
      slot_21 = val_3;
      tbc_call((const void *)crt_noop_stub);
      if (flag) {
lbl_1:
        slot_3 = 0;
        slot_4 = 0xff;
        slot_6 = 0;
        goto lbl_2;
      }
      TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x3e8);
      TBC_LO16(slot_23) = 0xc0cb;
      slot_8 = 0x1bc0;
      tbc_call((const void *)crt_noop_stub);
      if (ch == ch_1) goto lbl_1;
      TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0xff);
      TBC_LO16(slot_23) = 0xc0cb;
      slot_8 = 0x1bd2;
      tbc_call((const void *)crt_noop_stub);
      if (ch != ch_1) {
        slot_21 = 0xff;
      }
      TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
      TBC_LO16(slot_23) = 0xc0cb;
      val_1 = 0xc0cb;
      slot_8 = 0x1bed;
      tbc_call((const void *)crt_noop_stub);
      if (ch == ch_1) {
        slot_4 = slot_1;
        idx_3 = slot_1 - (int)(uintptr_t)slot_21;
        if (idx_3 < slot_3) {
          if (slot_3 == slot_1) {
            slot_10 = 0;
            slot_1 = idx_3;
            goto lbl_3;
          }
          slot_1 = slot_3;
          idx_3 = slot_1;
        }
      }
      else {
        slot_3 = slot_1;
        idx_3 = slot_1 + (int)(uintptr_t)slot_21;
        if (slot_4 < idx_3) {
          if (slot_1 == slot_4) {
            slot_10 = 0;
            slot_1 = idx_3;
            goto lbl_3;
          }
          slot_1 = slot_4;
          idx_3 = slot_1;
        }
      }
      slot_1 = idx_3;
      slot_5 = slot_5 + 1;
      if (9 < slot_5) break;
      slot_17 = CONCAT11((uint8_t)slot_1,(uint8_t)slot_17);
    }
  }
  else {
    slot_17 = -0x7f80;
    TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(slot_23) = slot_14;
    slot_8 = -0x7f80;
    slot_24 = tbc_call((const void *)acq_acq_table_d1f9c, 0xd19f,idx);
    flag = &sp_slot == (uint8_t *)(uintptr_t)(0x56);
    TBC_LO16(slot_23) = 0xd19f;
    slot_8 = 0x1ab7;
    tbc_call((const void *)crt_lower_math32_c0e2b);
    if (!flag) goto lbl_3;
  }
lbl:
  slot_10 = 0;
  val32 = 0;
  goto lbl_4;
lbl_2:
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x3e8);
  TBC_LO16(slot_23) = 0xc0cb;
  slot_8 = 0x1d92;
  tbc_call((const void *)crt_noop_stub);
  if (ch != ch_1) {
    slot_12 = *(uint16_t *)(uintptr_t)((slot_2 >> 6) * 2 + 0xbc);
    slot_8 = -0x3f35;
    slot_23 = slot_20;
    val_3 = tbc_call((const void *)crt_lower_str_mem_c0cd3);
    slot_8 = -0x3f35;
    slot_23 = val_3;
    val_3 = tbc_call((const void *)acq_acq_sweep_c739f);
    ch_1 = SCARRY2((int)(uintptr_t)&sp_slot_1,2);
    ch = (int)(uintptr_t)frame_buf_1 < 0;
    TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0xff);
    TBC_LO16(slot_23) = 0xc721;
    slot_8 = 0x1cad;
    slot_21 = val_3;
    tbc_call((const void *)crt_noop_stub);
    if (ch_1 != ch) {
      slot_21 = 0xff;
    }
    TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(slot_23) = 0xc0cb;
    slot_8 = 0x1cc8;
    tbc_call((const void *)crt_noop_stub);
    if (ch_1 == ch) {
      slot_4 = slot_2;
      idx_3 = slot_2 - (int)(uintptr_t)slot_21;
      if (idx_3 < slot_3) {
        flag = slot_3 == slot_2;
        slot_2 = idx_3;
        slot_24 = CONCAT22(TBC_HI16(slot_24),(uint16_t)(uintptr_t)slot_24);
        if (flag) goto lbl;
        slot_2 = slot_3;
        idx_3 = slot_2;
      }
    }
    else {
      slot_3 = slot_2;
      idx_3 = slot_2 + (int)(uintptr_t)slot_21;
      if (slot_4 < idx_3) {
        flag = slot_2 == slot_4;
        slot_2 = idx_3;
        slot_24 = CONCAT22(TBC_HI16(slot_24),(uint16_t)(uintptr_t)slot_24);
        if (flag) goto lbl;
        slot_2 = slot_4;
        idx_3 = slot_2;
      }
    }
    slot_2 = idx_3;
    slot_6 = slot_6 + 1;
    slot_24 = CONCAT22(TBC_HI16(slot_24),(uint16_t)(uintptr_t)slot_24);
    if (9 < slot_6) goto lbl;
    slot_17 = CONCAT11(TBC_HI8(slot_17),(uint8_t)slot_2);
    TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(slot_23) = slot_14;
    slot_8 = slot_17;
    val_3 = tbc_call((const void *)acq_acq_table_d1f9c, 0xc0cb,idx);
    ch = SCARRY2((int)(uintptr_t)&slot_8,4);
    ch_1 = (int)(uintptr_t)&slot_23 + 2 < 0;
    val_2 = &sp_slot == (uint8_t *)(uintptr_t)(0x56);
    TBC_LO16(slot_23) = 0xd19f;
    slot_8 = 0x1d39;
    slot_22 = val_3;
    tbc_call((const void *)crt_noop_stub);
    if ((bool)val_2) goto lbl;
    TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
    TBC_LO16(slot_23) = slot_18;
    slot_8 = slot_7;
    val_3 = tbc_call((const void *)crt_lower_math32_c0e1c);
    TBC_LO16(slot_23) = 0xc0cb;
    slot_8 = 0x1d5e;
    slot_19 = val_3;
    tbc_call((const void *)crt_noop_stub);
    slot_20 = slot_19;
    if (!(bool)val_2 && ch == ch_1) {
      ch = SBORROW2(-TBC_HI16(slot_19),(uint16_t)(uintptr_t)((int)(uintptr_t)slot_19 != 0));
      idx_3 = -TBC_HI16(slot_19) - (uint16_t)(uintptr_t)((int)(uintptr_t)slot_19 != 0);
      ch_1 = idx_3 < 0;
      slot_20 = CONCAT22(idx_3,-(int)(uintptr_t)slot_19);
    }
    goto lbl_2;
  }
lbl_3:
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) & 0xfffe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
  TBC_LO16(slot_23) = slot_17;
  slot_8 = idx;
  slot_9 = tbc_call((const void *)acq_acq_table_d16db, 1);
  flag = &sp_slot == (uint8_t *)(uintptr_t)(0x56);
  TBC_LO16(slot_23) = 0xd10f;
  slot_8 = 0x1dc5;
  tbc_call((const void *)crt_lower_math32_c0e2b);
  val32 = slot_9;
  if (flag) {
    slot_10 = 0;
  }
lbl_4:
  TBC_HI16(slot_9) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
  TBC_LO16(slot_9) = (uint16_t)(uintptr_t)val32;
  idx_3 = idx_1 * 4;
  flag = idx_3 == 0;
  *(uint16_t *)(uintptr_t)(idx_3 + -0x4d14) = (uint16_t)(uintptr_t)slot_9;
  *(uint16_t *)(uintptr_t)(idx_3 + -0x4d12) = TBC_HI16(slot_9);
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x0);
  TBC_LO16(slot_23) = 0xc0cb;
  slot_8 = 0x1dee;
  slot_9 = val32;
  tbc_call((const void *)crt_lower_math32_c0e2b);
  if (!flag) {
    slot_9 = slot_9 + 3000000;
  }
  TBC_HI16(slot_23) = &slot_11;
  TBC_LO16(slot_23) = *(uint16_t *)(uintptr_t)(idx_2 + 2);
  slot_8 = -0x3f35;
  tbc_call((const void *)exec_ipc_send_msg_impl);
  *(uint16_t *)(uintptr_t)(0xde) = slot_15;
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0xcb70);
  TBC_LO16(slot_23) = 0x1e1c;
  tbc_call((const void *)acq_acq_table_d16bd);
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(frame_buf);
  slot_8 = 1;
  TBC_LO16(slot_23) = idx;
  tbc_call((const void *)ipc_tb_solver_cff65);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x13a) + idx_1 * 2 + 4) = slot_17;
  TBC_LO16(slot_23) = 0xcee1;
  slot_8 = 0x1e48;
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(idx);
  tbc_call((const void *)tb_holdoff_trig_c54fa);
  *(uint16_t *)(uintptr_t)(0xf4) = val;
  *(uint8_t *)(uintptr_t)(0xa81f) = (uint8_t)slot_16;
  *(uint16_t *)(uintptr_t)(0xb3fc) = val_4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val_4;
  *(uint16_t *)(uintptr_t)(0xf8) = val_5;
  TBC_HI16(slot_23) = (uint16_t *)(uintptr_t)(0x1e74);
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  *(uint16_t *)(uintptr_t)(idx_1 * 4 + 0x73e) = 0;
  *(uint16_t *)(uintptr_t)(idx_1 * 4 + 0x740) = 0;
  *(uint8_t *)(uintptr_t)(idx_1 + 0x84e) = 0;
  return 9;
}

/** @brief ipc_op68_tb_update_cal_table @ d19f:04a5 (phys 0xD1E95, 0xD1E95..0xD1F9B, 263 B) */
uint16_t ipc_op68_tb_update_cal_table(uint16_t arg0,uint32_t arg1)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)seg_ds;
  tbc_call((const void *)acq_acq_table_d1644);
  tbc_call((const void *)ipc_tb_solver_cfea0, 1);
  val = *(uint16_t *)(uintptr_t)(0xf4);
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  val_1 = *(uint16_t *)(uintptr_t)(0xb3fc);
  val_2 = *(uint16_t *)(uintptr_t)(0xf8);
  *(uint16_t *)(uintptr_t)(0xb3fc) = *(uint16_t *)(uintptr_t)(0xb3fc) | 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = *(uint16_t *)(uintptr_t)(0xb3fc);
  *(uint16_t *)(uintptr_t)(0xf8) = 0;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  tbc_call((const void *)acq_acq_table_d167b);
  val_3 = *(uint16_t *)(uintptr_t)(0xde);
  tbc_call((const void *)acq_acq_table_d2292);
  tbc_call((const void *)acq_acq_table_d1f9c, 0xd19f);
  tbc_call((const void *)crt_lower_math32_c0e2b);
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)((int)(uintptr_t)arg1 + 2));
  *(uint16_t *)(uintptr_t)(0xde) = val_3;
  tbc_call((const void *)acq_acq_table_d16bd);
  tbc_call((const void *)ipc_tb_solver_cff65, 1);
  *(uint16_t *)(uintptr_t)(0xf4) = val;
  *(uint16_t *)(uintptr_t)(0xb3fc) = val_1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x1a) = val_1;
  *(uint16_t *)(uintptr_t)(0xf8) = val_2;
  tbc_call((const void *)ipc_op51_trig_apply_hw);
  return 9;
}

/** @brief acq_acq_table_d1f9c @ d19f:05ac (phys 0xD1F9C, 0xD1F9C..0xD2291, 758 B) */
uint16_t acq_acq_table_d1f9c(uint16_t arg0,uint16_t arg1,uint16_t arg2)
{
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t val_3 = 0;
    bool flag = 0;
    uint8_t val_4 = 0;
    uint32_t val_5 = 0;
    long val32 = 0;
    uint32_t val_6 = 0;
    uint16_t val = 0;
    uint16_t slot_11 = 0;
    int slot_4 = 0;
    uint16_t frame_buf [8] = {0};
    uint16_t slot_10 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    uint16_t slot_9 = 0;
    uint32_t slot_8 = 0;
    uint32_t slot_7 = 0;
    long slot_5 = 0;
    uint32_t slot_6 = 0;
    uint16_t slot_12 = 0;
    uint8_t sp_slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)val_1;
    (void)val_2;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_3;
    (void)flag;
    (void)val_4;
    (void)val_5;
    (void)val32;
    (void)val_6;
    (void)val;
    (void)slot_11;
    (void)slot_4;
    (void)frame_buf;
    (void)slot_10;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)slot_5;
    (void)slot_6;
    (void)slot_12;
    (void)sp_slot;
  slot_11 = arg2;
  tbc_call((const void *)tb_holdoff_trig_c54fa, arg1);
  val_3 = (uint8_t *)(uintptr_t)(0xfffd) < (uint8_t *)&slot_11;
  val_4 = &sp_slot == (uint8_t *)(uintptr_t)(0x3e);
  slot_10 = 1;
  slot_11 = *(uint16_t *)(uintptr_t)(0xc1a2);
  slot_6 = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0));
  slot_12 = 0;
  val32 = 20000000;
  while( true ) {
    slot_11 = 0;
    val = 8;
    slot_5 = val32;
    tbc_call((const void *)crt_lower_math32_c0e1c, slot_6);
    val_5 = tbc_call((const void *)crt_lower_math32_c0f10, val);
    slot_11 = 0;
    slot_7 = val_5;
    tbc_call((const void *)crt_lower_math32_c0e2b, 500);
    val_5 = slot_6;
    val32 = slot_8;
    if (!(bool)val_3 && !(bool)val_4) {
      slot_11 = 0;
      val = 1;
      tbc_call((const void *)crt_lower_str_mem_c0cd3, slot_5);
      val32 = tbc_call((const void *)crt_lower_math32_c0f10, val);
      idx = (int)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
      slot_5 = val32 + 64000;
      val_2 = (uint16_t)(uintptr_t)(63999 < (uint16_t)(uintptr_t)val32);
      val_1 = idx - 1;
      val_3 = idx != 0 || CARRY2(val_1,val_2);
      val_5 = CONCAT22(val_1 + val_2,(uint16_t)(uintptr_t)val32 + 0x600);
      slot_7 = 500;
    }
    TBC_HI16(slot_6) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
    TBC_LO16(slot_6) = (uint16_t)(uintptr_t)val_5;
    slot_11 = TBC_HI16(slot_6);
    val = (uint16_t)(uintptr_t)slot_6;
    slot_6 = val_5;
    slot_8 = val32;
    tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
    tbc_call((const void *)crt_lower_math32_c0e2b, val);
    val_5 = slot_7;
    val_6 = slot_6;
    if ((bool)val_3) {
      slot_11 = TBC_HI16(slot_6);
      val = (uint16_t)(uintptr_t)slot_6;
      tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
      val32 = tbc_call((const void *)crt_lower_math32_c0e1c, val);
      slot_5 = val32 + slot_5;
      slot_11 = *(uint16_t *)(uintptr_t)(0xc1a2);
      val_6 = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0));
      val_5 = slot_7;
    }
    TBC_HI16(slot_7) = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
    slot_11 = TBC_HI16(slot_7);
    slot_7 = val_5;
    slot_6 = val_6;
    tbc_call((const void *)ipc_tb_solver_cffe3, 0x100);
    slot_11 = 3;
    tbc_call((const void *)acq_acq_sweep_c6cba, &slot_6,seg_ss);
    flag = (uint8_t *)(uintptr_t)(0xfffd) < (uint8_t *)&slot_11;
    slot_11 = 0;
    tbc_call((const void *)crt_lower_math32_c0e2b, 1000);
    if (flag) {
      slot_1 = 0;
    }
    else {
      slot_11 = 1;
      tbc_call((const void *)acq_mcu_sync_d4338, arg1);
      slot_10 = 1;
      slot_1 = 7;
    }
    for (slot_2 = slot_1; flag = false, -1 < slot_2; slot_2 = slot_2 + -1) {
      slot = 0;
      do {
        idx = slot + 1;
        if (slot == 3) {
          slot_11 = 1;
          slot = idx;
          tbc_call((const void *)acq_mcu_sync_d4338, arg1);
          return 0;
        }
        if (1 < idx) {
          *(int *)(uintptr_t)(0x58a) = *(int *)(uintptr_t)(0x58a) + 1;
        }
        slot_4 = 0;
        slot = idx;
        while( true ) {
          slot_11 = 0;
          tbc_call((const void *)acq_mcu_sync_d40c5, arg1);
          slot_11 = arg1;
          tbc_call((const void *)acq_acq_sweep_c9e33);
          slot_11 = slot_10;
          tbc_call((const void *)acq_cal_state_c774a, &slot_6,seg_ss);
          slot_11 = 0;
          val_2 = 0xc774;
          idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
          if (idx == 0) break;
          slot_4 = slot_4 + 1;
          if (5 < slot_4) {
            slot_11 = 0xc774;
            val_2 = 0xca77;
            tbc_call((const void *)oper_isr_handler_ca8be);
          }
          slot_11 = val_2;
          tbc_call((const void *)acq_mcu_sync_d4045);
        }
        slot_11 = 0;
        slot_9 = tbc_call((const void *)acq_mcu_sync_d3efb, arg1);
      } while (0x7fff < slot_9);
      frame_buf[slot_2] = slot_9;
    }
    slot_11 = 0;
    tbc_call((const void *)crt_lower_math32_c0e2b, 1000);
    if (!flag) break;
    slot_11 = (int)(uintptr_t)(slot_9 - 9) >> 0xf;
    val_5 = tbc_call((const void *)crt_lrem_signed, slot_9 - 9);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val_5 >> 0x10);
    idx = (uint16_t)(uintptr_t)slot_6 + (uint16_t)(uintptr_t)val_5;
    val_2 = (uint16_t)(uintptr_t)CARRY2((uint16_t)(uintptr_t)slot_6,(uint16_t)(uintptr_t)val_5);
    slot_11 = TBC_HI16(slot_6) + val_1;
    val_3 = CARRY2(TBC_HI16(slot_6),val_1) || CARRY2(slot_11,val_2);
    slot_11 = slot_11 + val_2;
    val_4 = slot_11 == 0;
    TBC_LO16(slot_6) = idx;
    TBC_HI16(slot_6) = slot_11;
    tbc_call((const void *)crt_lrem_signed, 0x11,0);
    val32 = tbc_call((const void *)crt_lower_str_mem_c0cd3, idx);
  }
  slot_11 = 1;
  tbc_call((const void *)acq_mcu_sync_d4338, arg1);
  slot_3 = 0;
  for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
    slot_3 = slot_3 + (frame_buf[slot_2] - slot_9);
  }
  slot_9 = slot_9 + slot_3 / 8;
  slot_11 = TBC_HI16(slot_6);
  val = (uint16_t)(uintptr_t)slot_6;
  tbc_call((const void *)crt_lrem_signed, slot_9,(int)(uintptr_t)slot_9 >> 0xf);
  val = tbc_call((const void *)crt_lower_str_mem_c0cd3, val);
  return val;
}

/** @brief acq_acq_table_d2292 @ d000:2292 (phys 0xD2292, 0xD2292..0xD238B, 250 B) */
void acq_acq_table_d2292(uint16_t arg0)
{
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val = 0;
    int slot = 0;
    int tmp_var_2 = 0;
    int tmp_var_1 = 0;
    uint32_t tmp_var = 0;
    uint16_t slot_1 = 0;
    (void)arg0;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)val;
    (void)slot;
    (void)tmp_var_2;
    (void)tmp_var_1;
    (void)tmp_var;
    (void)slot_1;
  val = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  val = tbc_call((const void *)crt_lower_math32_c0e1c, val);
  tbc_call((const void *)acq_acq_sweep_c739f, val);
  tmp_var = tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  slot_1 = 0;
  tbc_call((const void *)ipc_tb_solver_cffe3, 0x800);
  tbc_call((const void *)acq_acq_sweep_c6cba, &tmp_var,seg_ss);
  slot = 0;
  while( true ) {
    tbc_call((const void *)acq_mcu_sync_d3f4b, arg0);
    tbc_call((const void *)acq_acq_sweep_c9e33, arg0);
    tbc_call((const void *)acq_cal_state_c774a, &tmp_var,seg_ss);
    idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
    if (idx == 0) break;
    slot = slot + 1;
    if (5 < slot) {
      tbc_call((const void *)oper_isr_handler_ca8be, 0xc774);
    }
    tbc_call((const void *)acq_mcu_sync_d4045);
  }
  tbc_call((const void *)acq_shm_arbiter_cc71a, arg0);
  *(int *)(uintptr_t)(0xde) = tmp_var_1 + (tmp_var_2 - tmp_var_1 >> 1);
  return;
}

/** @brief acq_acq_table_d238d @ d000:238d (phys 0xD238D, 0xD238D..0xD2405, 121 B) */
void acq_acq_table_d238d(uint16_t *arg0,uint16_t *arg1)
{
    uint8_t flag = 0;
    uint32_t val = 0;
    uint8_t flag_1 = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_2 = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)flag;
    (void)val;
    (void)flag_1;
    (void)idx;
    (void)seg_ds;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  val = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
  slot_2 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),(uint8_t *)(uintptr_t)((int)(uintptr_t)val + 3));
  slot_1 = *slot_2;
  slot = slot_1;
  for (idx = *(int *)(uintptr_t)(0xb40a); 1 < idx; idx = idx + -1) {
    slot_2 = (uint8_t *)CONCAT22(TBC_HI16(slot_2),(uint8_t *)(uintptr_t)(slot_2) + 2);
    flag = *slot_2;
    flag_1 = flag;
    if ((flag <= slot) && (flag_1 = slot, flag < slot_1)) {
      slot_1 = flag;
    }
    slot = flag_1;
  }
  *arg0 = (uint16_t)(uintptr_t)slot;
  *arg1 = (uint16_t)(uintptr_t)slot_1;
  return;
}

/** @brief acq_acq_table_d2406 @ d000:2406 (phys 0xD2406, 0xD2406..0xD2489, 132 B) */
void acq_acq_table_d2406(int arg0,int arg1,uint16_t *arg2,uint16_t *arg3)
{
    uint8_t flag = 0;
    uint32_t val = 0;
    uint8_t flag_1 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot_2 = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)flag;
    (void)val;
    (void)flag_1;
    (void)seg_ds;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  val = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
  slot_2 = (uint8_t *)CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10),(uint8_t *)(uintptr_t)((int)(uintptr_t)val + arg0 * 2 + 3));
  slot_1 = *slot_2;
  slot = slot_1;
  for (arg1 = arg1 - arg0; 0 < arg1; arg1 = arg1 + -1) {
    slot_2 = (uint8_t *)CONCAT22(TBC_HI16(slot_2),(uint8_t *)(uintptr_t)(slot_2) + 2);
    flag = *slot_2;
    flag_1 = flag;
    if ((flag <= slot) && (flag_1 = slot, flag < slot_1)) {
      slot_1 = flag;
    }
    slot = flag_1;
  }
  *arg2 = (uint16_t)(uintptr_t)slot;
  *arg3 = (uint16_t)(uintptr_t)slot_1;
  return;
}

/** @brief acq_acq_table_d248a @ d000:248a (phys 0xD248A, 0xD248A..0xD24E7, 94 B) */
void acq_acq_table_d248a(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3, uint16_t arg4,uint16_t arg5)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)arg5;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(0xb41e) = arg0;
  *(uint16_t *)(uintptr_t)(0xb420) = arg1;
  *(uint16_t *)(uintptr_t)(0xb422) = arg2;
  tbc_call((const void *)acq_acq_sweep_c743b, 0xb436,seg_ds);
  *(uint16_t *)(uintptr_t)(0xb450) = arg3;
  *(uint16_t *)(uintptr_t)(0xb452) = arg4;
  *(uint16_t *)(uintptr_t)(0xb454) = arg5;
  tbc_call((const void *)acq_acq_sweep_c6cba, 0xb450,seg_ds);
  return;
}

/** @brief acq_acq_table_d24e8 @ d000:24e8 (phys 0xD24E8, 0xD24E8..0xD252A, 67 B) */
bool acq_acq_table_d24e8(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  tbc_call((const void *)acq_mcu_sync_d400b, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)acq_acq_sweep_c9e33, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)acq_acq_sweep_c7913, 0xb450,seg_ds);
  idx = tbc_call((const void *)acq_acq_sweep_c7935, 0);
  return idx == 0;
}

/** @brief acq_acq_table_d252b @ d000:252b (phys 0xD252B, 0xD252B..0xD2582, 88 B) */
void acq_acq_table_d252b(uint32_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  tbc_call((const void *)crt_memcpy_far, (int)(uintptr_t)arg0 + 10,(int)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10),0xb450,seg_ds,10);
  tbc_call((const void *)crt_memcpy_far, 0xb424,seg_ds,0xb436,seg_ds,6);
  tbc_call((const void *)acq_acq_sweep_c743b, 0xb41e,seg_ds);
  return;
}

/** @brief acq_acq_table_d2583 @ d000:2583 (phys 0xD2583, 0xD2583..0xD25D7, 85 B) */
void acq_acq_table_d2583(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)crt_memcpy_far, 0xb43c,seg_ds,0xb450,seg_ds,10);
  tbc_call((const void *)crt_memcpy_far, 0xb42a,seg_ds,0xb436,seg_ds,6);
  tbc_call((const void *)acq_acq_sweep_c743b, 0xb41e,seg_ds);
  return;
}

/** @brief acq_acq_table_d25d9 @ d000:25d9 (phys 0xD25D9, 0xD25D9..0xD27F6, 542 B) */
uint16_t acq_acq_table_d25d9(void)
{
    int idx = 0;
    uint16_t val = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_1 = 0;
    long val32 = 0;
    uint16_t val_2 = 0;
    int tmp_var_1 = 0;
    int tmp_var [4] = {0};
    (void)idx;
    (void)val;
    (void)idx_1;
    (void)idx_2;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_1;
    (void)val32;
    (void)val_2;
    (void)tmp_var_1;
    (void)tmp_var;
  tbc_call((const void *)acq_mcu_sync_d3f4b, *(uint16_t *)(uintptr_t)(0xb744));
  idx_2 = 0;
  idx_1 = 0xff;
  tbc_call((const void *)acq_mcu_sync_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)acq_mcu_sync_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
  idx = tbc_call((const void *)acq_acq_table_d24e8);
  if (idx != 0) {
    tbc_call((const void *)acq_acq_table_d238d, tmp_var,seg_ss);
    if ((tmp_var[0] == 0xff) && (tmp_var_1 == 0)) {
      return 0;
    }
    if ((tmp_var[0] == 0xff) || (tmp_var_1 == 0)) {
      if (tmp_var[0] == 0xff) {
        val = tbc_call((const void *)acq_shm_arbiter_cc975, idx_1);
      }
      else {
        val = tbc_call((const void *)acq_shm_arbiter_cc975, idx_1);
      }
      idx_2 = tbc_call((const void *)acq_shm_arbiter_cc9ae, val);
      tbc_call((const void *)acq_mcu_sync_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
      idx = tbc_call((const void *)acq_acq_table_d24e8);
      if (idx == 0) goto lbl;
      tbc_call((const void *)acq_acq_table_d238d, tmp_var,seg_ss);
      if ((tmp_var[0] == 0xff) && (tmp_var_1 == 0)) {
        return 0;
      }
    }
    while( true ) {
      idx = tbc_call((const void *)acq_shm_arbiter_cc975, idx_1);
      idx_2 = tbc_call((const void *)acq_shm_arbiter_cc9ae, idx_2 + idx);
      tbc_call((const void *)acq_mcu_sync_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
      if (0x18 < tmp_var[0] - tmp_var_1) break;
      if (idx_1 == 2) {
        return 0;
      }
      idx_1 = idx_1 / 6;
      if (idx_1 < 2) {
        idx_1 = 2;
      }
      tbc_call((const void *)acq_mcu_sync_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
      idx = tbc_call((const void *)acq_acq_table_d24e8);
      if (idx == 0) goto lbl;
      tbc_call((const void *)acq_acq_table_d238d, tmp_var,seg_ss);
    }
    val_2 = 0;
    val = 10;
    tbc_call((const void *)crt_lrem_signed, tmp_var[0] - tmp_var_1,tmp_var[0] - tmp_var_1 >> 0xf);
    val_1 = tbc_call((const void *)crt_lrem_signed, val,val_2);
    val32 = tbc_call((const void *)crt_lower_str_mem_c0cd3, val_1);
    idx = tbc_call((const void *)acq_acq_sweep_c739f, val32 + -1);
    if (idx < 2) {
      idx = 2;
    }
    tbc_call((const void *)acq_mcu_sync_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
    idx_1 = tbc_call((const void *)acq_acq_table_d24e8);
    if (idx_1 != 0) {
      tbc_call((const void *)acq_acq_table_d238d, tmp_var,seg_ss);
      idx_1 = tbc_call((const void *)acq_shm_arbiter_cc975, idx);
      val = tbc_call((const void *)acq_shm_arbiter_cc9ae, idx_2 + idx_1);
      tbc_call((const void *)acq_mcu_sync_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
      *(int *)(uintptr_t)(0xb742) = idx;
      *(uint16_t *)(uintptr_t)(0xb740) = val;
      *(int *)(uintptr_t)(0xb752) = idx;
      *(uint16_t *)(uintptr_t)(0xb754) = val;
      return 1;
    }
  }
lbl:
  *(uint16_t *)(uintptr_t)(0xb74e) = 0;
  return 0;
}

/** @brief acq_acq_table_d27f7 @ d000:27f7 (phys 0xD27F7, 0xD27F7..0xD337E, 2951 B) */
uint16_t acq_acq_table_d27f7(uint16_t arg0,uint32_t arg1,char *arg2)
{
    uint32_t val = 0;
    bool flag = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    char * str_ptr = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var_9 [6] = {0};
    uint8_t tmp_var_8 [6] = {0};
    int slot_12 = 0;
    int slot_11 = 0;
    int slot_10 = 0;
    uint16_t slot_23 = 0;
    uint16_t slot_22 = 0;
    int slot_9 = 0;
    uint16_t slot_21 = 0;
    uint8_t tmp_var_7 [6] = {0};
    uint8_t tmp_var_6 [6] = {0};
    uint16_t tmp_var_5 = 0;
    uint16_t slot_20 = 0;
    uint16_t slot_19 = 0;
    uint8_t tmp_var_4 [6] = {0};
    uint16_t tmp_var_3 = 0;
    uint16_t slot_18 = 0;
    uint16_t slot_17 = 0;
    int slot_8 = 0;
    uint16_t slot_16 = 0;
    uint16_t slot_15 = 0;
    int slot_7 = 0;
    uint16_t slot_14 = 0;
    int slot_6 = 0;
    int slot_5 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    int tmp_var_2 = 0;
    int tmp_var_1 = 0;
    int tmp_var = 0;
    int tmp_var_10 = 0;
    uint16_t slot_24 = 0;
    int slot_13 = 0;
    uint32_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)flag;
    (void)val_1;
    (void)idx;
    (void)idx_1;
    (void)str_ptr;
    (void)word_ptr;
    (void)val_2;
    (void)val_3;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var_9;
    (void)tmp_var_8;
    (void)slot_12;
    (void)slot_11;
    (void)slot_10;
    (void)slot_23;
    (void)slot_22;
    (void)slot_9;
    (void)slot_21;
    (void)tmp_var_7;
    (void)tmp_var_6;
    (void)tmp_var_5;
    (void)slot_20;
    (void)slot_19;
    (void)tmp_var_4;
    (void)tmp_var_3;
    (void)slot_18;
    (void)slot_17;
    (void)slot_8;
    (void)slot_16;
    (void)slot_15;
    (void)slot_7;
    (void)slot_14;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)tmp_var_2;
    (void)tmp_var_1;
    (void)tmp_var;
    (void)tmp_var_10;
    (void)slot_24;
    (void)slot_13;
    (void)slot;
  slot_22 = *(uint16_t *)(uintptr_t)(0xf4);
  flag = true;
  *(uint16_t *)(uintptr_t)(0xf4) = 0;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  slot_13 = *(int *)(uintptr_t)((int)(uintptr_t)arg1 + 0xc);
  slot_24 = 3;
  tbc_call((const void *)acq_mcu_sync_d3f4b, *(uint16_t *)(uintptr_t)(0xb744));
  if (*arg2 == '\0') {
    tbc_call((const void *)acq_acq_table_d2583);
    tbc_call((const void *)crt_memcpy_far, 0xb41e,seg_ds,&tmp_var_3,seg_ss,6);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg2 >> 0x10);
    str_ptr = (char *)(uintptr_t)(arg2);
    if (((str_ptr[9] == '\0') || (str_ptr[0x15] == '\0')) || (*(int *)(uintptr_t)(str_ptr + 0x20) < 0)) {
      slot_8 = 0;
    }
    else {
      slot_8 = 1;
      tbc_call((const void *)acq_acq_sweep_c743b, tmp_var_4,seg_ss);
      tbc_call((const void *)acq_acq_sweep_c7272, tmp_var_4,seg_ss);
    }
  }
  else {
    tbc_call((const void *)acq_acq_table_d248a, 0x8480,0x1e);
    tmp_var_3 = 0xe100;
    slot_18 = 0x5f5;
    slot_17 = 0;
    slot_8 = 0;
  }
  while (idx = tbc_call((const void *)acq_acq_table_d24e8), idx != 0) {
    val = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
    slot_23 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    slot_10 = (int)(uintptr_t)val;
    slot = CONCAT22(slot_23,slot_10 + 3);
    tbc_call((const void *)acq_acq_sweep_c68c2, slot_10 + 3,slot_23);
    slot_11 = (*(int *)(uintptr_t)(0xb742) * 0x27) / -0xfd + 0x34;
    if (slot_11 < tmp_var_1 - tmp_var_2) {
      slot_1 = tbc_call((const void *)acq_shm_arbiter_cc84e, *(uint16_t *)(uintptr_t)(0xb742));
      slot_2 = tbc_call((const void *)acq_shm_arbiter_cc84e, *(uint16_t *)(uintptr_t)(0xb742));
      slot_6 = 1;
      do {
        if (slot_8 == 0) {
          slot_5 = slot_2 + (slot_1 - slot_2 >> 3) * 3;
          tbc_call((const void *)acq_acq_table_d248a, 2,0);
          while( true ) {
            tbc_call((const void *)acq_mcu_sync_d411e, *(uint16_t *)(uintptr_t)(0xb744));
            idx = tbc_call((const void *)acq_acq_table_d24e8);
            if (idx == 0) goto lbl;
            slot_15 = tbc_call((const void *)acq_mcu_sync_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
            slot_16 = tbc_call((const void *)acq_mcu_sync_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
            if ((slot_15 < 0x8000) || (slot_16 < 0x8000)) break;
            idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            if (idx == 0) goto lbl_6;
            tbc_call((const void *)acq_acq_sweep_c743b, 0xb41e,seg_ds);
            idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            if (idx == 1) {
              tbc_call((const void *)crt_memcpy_far, &tmp_var_3,seg_ss,0xb41e,seg_ds,6);
            }
            tbc_call((const void *)acq_acq_table_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
          }
        }
        if (((int)(uintptr_t)slot_16 < 0) || (((int)(uintptr_t)slot_15 <= (int)(uintptr_t)slot_16 && (-1 < (int)(uintptr_t)slot_15)))) {
          slot_12 = 1;
        }
        else {
          slot_12 = -1;
          slot_15 = slot_16;
        }
        slot_24 = 3;
        if (slot_13 != 0) {
          do {
            idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            val_1 = slot_15;
            if (idx < 1) goto lbl_1;
            tbc_call((const void *)crt_memcpy_far, 0xb450,seg_ds,tmp_var_8,seg_ss,6);
            tbc_call((const void *)crt_memcpy_far, 0xb41e,seg_ds,tmp_var_9,seg_ss,6);
            slot_16 = slot_15 + 0x20;
            slot_15 = slot_15 - 0x20;
            if ((int)(uintptr_t)slot_15 < 0) {
              slot_15 = 0;
            }
            tbc_call((const void *)acq_acq_sweep_c743b, &tmp_var_5,seg_ss);
            tbc_call((const void *)acq_acq_sweep_c7272, &tmp_var_5,seg_ss);
            tbc_call((const void *)acq_acq_sweep_c743b, tmp_var_6,seg_ss);
            tbc_call((const void *)acq_acq_sweep_c7272, tmp_var_6,seg_ss);
            tbc_call((const void *)acq_acq_sweep_c7376, 0xb41e,seg_ds);
            idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422))
            ;
            if (idx == -1) {
              *(uint16_t *)(uintptr_t)(0xb41e) = 1000;
              *(uint16_t *)(uintptr_t)(0xb420) = 0;
              *(uint16_t *)(uintptr_t)(0xb422) = 0;
            }
            tbc_call((const void *)acq_acq_table_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
            tbc_call((const void *)acq_mcu_sync_d40c5, *(uint16_t *)(uintptr_t)(0xb744));
            idx = tbc_call((const void *)acq_acq_table_d24e8);
            if (idx == 0) goto lbl;
            slot_15 = tbc_call((const void *)acq_mcu_sync_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
          } while (slot_15 < 0x8000);
          slot_15 = val_1;
          tbc_call((const void *)crt_memcpy_far, tmp_var_8,seg_ss,0xb450,seg_ds,6);
          tbc_call((const void *)crt_memcpy_far, tmp_var_9,seg_ss,0xb41e,seg_ds,6);
        }
lbl_1:
        tbc_call((const void *)acq_acq_sweep_c743b, tmp_var_4,seg_ss);
        tbc_call((const void *)acq_acq_sweep_c7272, tmp_var_4,seg_ss);
        if (slot_13 == 0) {
          slot_4 = slot_2 + ((slot_1 - slot_2) + 1 >> 1);
          slot_14 = 0;
          slot_7 = 2;
          slot_3 = slot_4;
        }
        else {
          idx = ((slot_1 - slot_2) + 5) / 10;
          if (slot_12 < 1) {
            slot_3 = slot_1 + idx * -2;
            slot_4 = slot_2 + idx * 2;
          }
          else {
            slot_3 = slot_2 + idx * 2;
            slot_4 = slot_1 + idx * -2;
          }
          slot_14 = 1;
          slot_7 = slot_12;
        }
        tbc_call((const void *)acq_acq_table_d248a, 2,0);
        while( true ) {
          tbc_call((const void *)acq_acq_sweep_c740e, &tmp_var_5,seg_ss);
          tbc_call((const void *)acq_acq_sweep_c7290, 0xb450,seg_ds);
          if ((0x7fff < *(uint16_t *)(uintptr_t)(0xb454)) ||
             (idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb450),*(uint16_t *)(uintptr_t)(0xb452),
                                    *(uint16_t *)(uintptr_t)(0xb454)), idx == -1)) {
            val_3 = *(uint16_t *)(uintptr_t)(0xc1b2);
            *(uint16_t *)(uintptr_t)(0xb450) = *(uint16_t *)(uintptr_t)(0xc1b0);
            *(uint16_t *)(uintptr_t)(0xb452) = val_3;
            *(uint16_t *)(uintptr_t)(0xb454) = 0;
          }
          tbc_call((const void *)acq_acq_sweep_c6cba, 0xb450,seg_ds);
          tbc_call((const void *)acq_mcu_sync_d411e, *(uint16_t *)(uintptr_t)(0xb744));
          idx = tbc_call((const void *)acq_acq_table_d24e8);
          if (idx == 0) goto lbl;
          slot_15 = tbc_call((const void *)acq_mcu_sync_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
          slot_16 = tbc_call((const void *)acq_mcu_sync_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
          if ((-1 < (int)(uintptr_t)slot_15) && (-1 < (int)(uintptr_t)slot_16)) {
            if (slot_13 != 0) {
              slot_16 = slot_16 + slot_15;
              goto lbl_2;
            }
            tbc_call((const void *)acq_acq_table_d2406, slot_15);
            if ((tmp_var_1 - tmp_var_2) * 3 >> 2 < tmp_var_10 - tmp_var) goto lbl_2;
          }
          idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422));
          if (idx == 0) break;
          tbc_call((const void *)acq_acq_sweep_c743b, 0xb41e,seg_ds);
          idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422));
          if (idx == 1) {
            tbc_call((const void *)crt_memcpy_far, &tmp_var_3,seg_ss,0xb41e,seg_ds,6);
          }
          tbc_call((const void *)acq_acq_table_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
        }
        if (((slot_13 == 0) || (slot_6 == 0)) || (slot_8 != 0)) break;
        slot_6 = 0;
        tbc_call((const void *)acq_acq_sweep_c724b, 0xb450,seg_ds);
      } while( true );
    }
lbl_6:
    if ((!flag) || (*arg2 == '\0')) goto lbl_5;
    flag = false;
    tbc_call((const void *)acq_acq_table_d248a, 15000,0);
    if ((*(int *)(uintptr_t)((int)(uintptr_t)arg1 + 8) != 0) &&
       (idx = tbc_call((const void *)acq_acq_table_d25d9, *(int *)(uintptr_t)(0xfc) * 3 >> 2), idx == 0)) goto lbl_5;
    slot_24 = 1;
  }
lbl:
  *(uint16_t *)(uintptr_t)(0xb74e) = 0;
lbl_5:
  *(uint16_t *)(uintptr_t)(0xf4) = slot_22;
  return 0;
lbl_2:
  if ((7 < (int)(uintptr_t)(slot_16 - slot_15)) ||
     (idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422)),
     idx == 0)) {
    *(uint16_t *)(uintptr_t)(0xb764) = 0;
    if (slot_13 == 0) {
      tbc_call((const void *)acq_acq_sweep_c743b, &tmp_var_5,seg_ss);
      tbc_call((const void *)acq_acq_sweep_c743b, tmp_var_7,seg_ss);
      tbc_call((const void *)acq_acq_sweep_c724b, 0xb75e,seg_ds);
    }
    else {
      tbc_call((const void *)acq_acq_sweep_c743b, &tmp_var_5,seg_ss);
      tbc_call((const void *)acq_acq_sweep_c743b, tmp_var_6,seg_ss);
      tbc_call((const void *)acq_acq_sweep_c7272, tmp_var_6,seg_ss);
      tbc_call((const void *)acq_acq_sweep_c7290, 0xb75e,seg_ds);
      if ((0x7fff < *(uint16_t *)(uintptr_t)(0xb762)) ||
         (idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb75e),*(uint16_t *)(uintptr_t)(0xb760),*(uint16_t *)(uintptr_t)(0xb762)),
         idx == -1)) {
        val_2 = *(uint16_t *)(uintptr_t)(0xc1b2);
        *(uint16_t *)(uintptr_t)(0xb75e) = *(uint16_t *)(uintptr_t)(0xc1b0);
        *(uint16_t *)(uintptr_t)(0xb760) = val_2;
        *(uint16_t *)(uintptr_t)(0xb762) = 0;
      }
    }
    tbc_call((const void *)acq_acq_sweep_c7376, 0xb756,seg_ds);
    *(uint16_t *)(uintptr_t)(0xb75c) = 0;
    idx = 0;
    goto lbl_3;
  }
  slot_15 = slot_15 - 2;
  if ((int)(uintptr_t)slot_15 < 0) {
    slot_15 = 0;
  }
  slot_16 = slot_16 + 2;
  tbc_call((const void *)acq_acq_sweep_c743b, &tmp_var_5,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c7272, &tmp_var_5,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c743b, tmp_var_6,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c7272, tmp_var_6,seg_ss);
  tbc_call((const void *)acq_acq_sweep_c7376, 0xb41e,seg_ds);
  idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420),*(uint16_t *)(uintptr_t)(0xb422));
  if (idx == -1) {
    *(uint16_t *)(uintptr_t)(0xb41e) = 2;
    *(uint16_t *)(uintptr_t)(0xb420) = 0;
    *(uint16_t *)(uintptr_t)(0xb422) = 0;
  }
  tbc_call((const void *)acq_acq_table_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
  tbc_call((const void *)acq_mcu_sync_d411e, *(uint16_t *)(uintptr_t)(0xb744));
  idx = tbc_call((const void *)acq_acq_table_d24e8);
  if (idx == 0) goto lbl;
  slot_15 = tbc_call((const void *)acq_mcu_sync_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
  slot_16 = tbc_call((const void *)acq_mcu_sync_d3efb, *(uint16_t *)(uintptr_t)(0xb744));
  if ((0x7fff < slot_15) || (0x7fff < slot_16)) goto lbl_6;
  if (slot_13 != 0) {
    slot_16 = slot_16 + slot_15;
  }
  goto lbl_2;
lbl_3:
  if (0x1d < idx) {
lbl_4:
    tbc_call((const void *)acq_acq_sweep_c743b, 0xb41e,seg_ds);
    tbc_call((const void *)acq_acq_table_d248a, *(uint16_t *)(uintptr_t)(0xb41e),*(uint16_t *)(uintptr_t)(0xb420));
    tmp_var_5 = 4;
    slot_20 = 0;
    slot_19 = 0;
    idx = tbc_call((const void *)acq_acq_sweep_c721a, *(uint16_t *)(uintptr_t)(0xb756),*(uint16_t *)(uintptr_t)(0xb758),*(uint16_t *)(uintptr_t)(0xb75a));
    if (0 < idx) {
      tmp_var_5 = 1;
      slot_20 = 0;
      tbc_call((const void *)acq_acq_sweep_c72b7, 0xb756,seg_ds);
    }
    *(uint16_t *)(uintptr_t)(0xf4) = slot_22;
    return 1;
  }
  word_ptr = (uint16_t *)(uintptr_t)(idx * 6);
  idx_1 = tbc_call((const void *)acq_acq_sweep_c721a, *word_ptr,word_ptr[1],word_ptr[2]);
  if (-1 < idx_1) {
    word_ptr = (uint16_t *)(uintptr_t)(idx * 6);
    val_2 = word_ptr[1];
    *(uint16_t *)(uintptr_t)(0xb756) = *word_ptr;
    *(uint16_t *)(uintptr_t)(0xb758) = val_2;
    *(uint16_t *)(uintptr_t)(0xb75a) = word_ptr[2];
    goto lbl_4;
  }
  idx = idx + 1;
  goto lbl_3;
}

/** @brief acq_acq_table_d337f @ d000:337f (phys 0xD337F, 0xD337F..0xD34EF, 369 B) */
uint16_t acq_acq_table_d337f(void)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    int idx_2 = 0;
    int idx_3 = 0;
    int idx_4 = 0;
    int idx_5 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    uint16_t slot_1 = 0;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)idx_2;
    (void)idx_3;
    (void)idx_4;
    (void)idx_5;
    (void)seg_ds;
    (void)slot;
    (void)slot_1;
  idx = *(int *)(uintptr_t)(0xb746);
  idx_1 = *(int *)(uintptr_t)(0xb748);
  if (idx < idx_1) {
    *(int *)(uintptr_t)(0xb746) = idx_1;
    *(int *)(uintptr_t)(0xb748) = idx;
  }
  *(int *)(uintptr_t)(0xb74a) = (*(int *)(uintptr_t)(0xb746) - *(int *)(uintptr_t)(0xb748)) + 1 >> 1;
  idx_2 = *(int *)(uintptr_t)(0xb74a) + 1 >> 1;
  val = *(uint16_t *)(uintptr_t)(0xb494);
  *(uint16_t *)(uintptr_t)(0xb494) = 2;
  *(uint16_t *)(uintptr_t)(0xb40a) = 8;
  tbc_call((const void *)crt_lower_str_mem_c0cd3, *(uint16_t *)(uintptr_t)(0xc1a0),*(uint16_t *)(uintptr_t)(0xc1a2));
  tbc_call((const void *)acq_acq_table_d248a, 1,0);
  for (idx_4 = 0; idx_4 < 0x100; idx_4 = idx_4 + 1) {
    *(uint8_t *)(uintptr_t)(idx_4 + -0x489a) = 0;
  }
  idx_4 = tbc_call((const void *)acq_acq_table_d34f0, *(uint16_t *)(uintptr_t)(0xb45e));
  if (idx_4 == 1) {
    slot = *(int *)(uintptr_t)(0xb45e);
  }
  else {
    idx_4 = 0x40;
    while( true ) {
      slot = tbc_call((const void *)acq_acq_table_d35d3, idx_4);
      if (slot != -1) break;
      if (idx_4 == 1) {
        slot_1 = 0;
        goto lbl;
      }
      idx_4 = idx_4 >> 2;
    }
  }
  slot_1 = 1;
  idx_5 = slot - idx_2;
  idx_4 = idx_2;
  while (1 < idx_4) {
    idx_4 = idx_4 >> 1;
    idx_3 = tbc_call((const void *)acq_acq_table_d34f0, idx_5);
    if (idx_3 == 1) {
      idx_5 = idx_5 - idx_4;
    }
    else {
      idx_5 = idx_5 + idx_4;
    }
  }
  idx_4 = tbc_call((const void *)acq_acq_table_d35ac, idx_5);
  idx_5 = slot + idx_2;
  while (1 < idx_2) {
    idx_2 = idx_2 >> 1;
    idx_3 = tbc_call((const void *)acq_acq_table_d34f0, idx_5);
    if (idx_3 == 1) {
      idx_5 = idx_5 + idx_2;
    }
    else {
      idx_5 = idx_5 - idx_2;
    }
  }
  idx_2 = tbc_call((const void *)acq_acq_table_d35ac, idx_5);
  idx_4 = idx_4 + idx_2 >> 1;
  idx_2 = tbc_call((const void *)acq_acq_table_d34f0, idx_4);
  if (idx_2 == 1) {
    slot = idx_4;
  }
  tbc_call((const void *)ipc_trig_cfg_cd2d0, slot);
  *(int *)(uintptr_t)(0xb750) = slot;
lbl:
  *(uint16_t *)(uintptr_t)(0xb494) = val;
  *(int *)(uintptr_t)(0xb746) = idx;
  *(int *)(uintptr_t)(0xb748) = idx_1;
  return slot_1;
}

/** @brief acq_acq_table_d34f0 @ d000:34f0 (phys 0xD34F0, 0xD34F0..0xD35AB, 187 B) */
uint16_t acq_acq_table_d34f0(void)
{
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t ret_dx = 0;
    uint16_t seg_ds = 0;
    uint8_t val_1 = 0;
    char ch = 0;
    char ch_1 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint8_t sp_slot_1 = 0;
    uint8_t sp_slot = 0;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)ret_dx;
    (void)seg_ds;
    (void)val_1;
    (void)ch;
    (void)ch_1;
    (void)slot_1;
    (void)slot;
    (void)sp_slot_1;
    (void)sp_slot;
  idx_1 = tbc_call((const void *)acq_acq_table_d35ac);
  if (*(char *)(uintptr_t)(idx_1 + -0x489a) == '\x01') {
    val = 0;
  }
  else if (*(char *)(uintptr_t)(idx_1 + -0x489a) == '\x02') {
    val = 1;
  }
  else {
    tbc_call((const void *)ipc_trig_cfg_cd2d0);
    tbc_call((const void *)acq_mcu_sync_d400b);
    tbc_call((const void *)acq_acq_sweep_c9e33);
    tbc_call((const void *)acq_cal_state_c774a, 0xb450,seg_ds);
    ch_1 = SCARRY2((int)(uintptr_t)&sp_slot_1,4);
    ch = (int)(uintptr_t)&slot_1 < 0;
    val_1 = &sp_slot == (uint8_t *)(uintptr_t)(0xc);
    val = ret_dx;
    slot_1 = tbc_call((const void *)acq_task_service_cabb0);
    slot = val;
    while( true ) {
      tbc_call((const void *)acq_task_service_cabce, slot_1,slot);
      tbc_call((const void *)crt_noop_stub);
      if ((bool)val_1 || ch_1 != ch) break;
      if (*(int *)(uintptr_t)(0xb22a) == 0) {
        *(uint8_t *)(uintptr_t)(idx_1 + -0x489a) = 2;
        return 1;
      }
      idx = *(int *)(uintptr_t)(0xb22a);
      ch_1 = SBORROW2(idx,-1);
      ch = idx + 1 < 0;
      val_1 = idx == -1;
      if ((bool)val_1) {
        ch_1 = '\0';
        ch = '\0';
        val_1 = 1;
      }
    }
    *(uint8_t *)(uintptr_t)(idx_1 + -0x489a) = 1;
    val = 0;
  }
  return val;
}

/** @brief acq_acq_table_d35ac @ d000:35ac (phys 0xD35AC, 0xD35AC..0xD35D2, 39 B) */
int acq_acq_table_d35ac(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if (arg0 < *(int *)(uintptr_t)(0xb748)) {
    arg0 = *(int *)(uintptr_t)(0xb748);
  }
  else if (*(int *)(uintptr_t)(0xb746) < arg0) {
    arg0 = *(int *)(uintptr_t)(0xb746);
  }
  return arg0;
}

/** @brief acq_acq_table_d35d3 @ d000:35d3 (phys 0xD35D3, 0xD35D3..0xD3630, 94 B) */
int acq_acq_table_d35d3(int arg0)
{
    int idx = 0;
    int idx_1 = 0;
    int idx_2 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)idx;
    (void)idx_1;
    (void)idx_2;
    (void)seg_ds;
  if (arg0 < 1) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  idx_2 = 0x80;
  idx_1 = 0;
  do {
    idx = tbc_call((const void *)acq_acq_table_d34f0, idx_2);
    if (idx != 0) {
      return idx_2;
    }
    if (idx_1 < 0) {
      idx = arg0 - idx_1;
      if (*(int *)(uintptr_t)(0xb74a) < arg0 - idx_1) {
        return -1;
      }
    }
    else {
      idx = arg0;
      if (0 < idx_1) {
        idx = -idx_1;
      }
    }
    idx_2 = idx + 0x80;
    idx_1 = idx;
  } while( true );
}

/** @brief ipc_op21_head_descriptor_sync @ d000:3631 (phys 0xD3631, 0xD3631..0xD37F2, 450 B) */
uint16_t ipc_op21_head_descriptor_sync(uint32_t arg0)
{
    uint16_t val = 0;
    uint32_t val_1 = 0;
    int idx = 0;
    char * reg_bx = 0;
    int idx_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)reg_bx;
    (void)idx_1;
    (void)val_2;
    (void)seg_ds;
    (void)slot;
  tbc_call((const void *)acq_task_service_ca6e9);
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx_1 = (int)(uintptr_t)arg0;
  tbc_call((const void *)acq_mcu_bank_c62ac, *(uint16_t *)(uintptr_t)(idx_1 + 4));
  slot = (char *)CONCAT22(val_2,reg_bx);
  *(uint16_t *)(uintptr_t)(0xb744) = (uint16_t)(uintptr_t)(uint8_t)reg_bx[2];
  val_1 = *(uint32_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 0xfffc) + 0xb9c6);
  tbc_call((const void *)acq_acq_sweep_c9e33, *(uint16_t *)(uintptr_t)(0xb744));
  *(uint16_t *)(uintptr_t)(0xb742) = (uint16_t)*(uint8_t *)(uintptr_t)((*(uint16_t *)(uintptr_t)(0xb744) & 3) * 10 + (int)(uintptr_t)val_1 + 0x2a09);
  *(uint16_t *)(uintptr_t)(0xb740) = *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(0xb744) * 2 + 0x306);
  val = *(uint16_t *)(uintptr_t)(0xb45e);
  if (*(int *)(uintptr_t)(idx_1 + 6) != 0) {
    idx = tbc_call((const void *)acq_acq_table_d337f);
    if (idx == 0) {
      *(uint16_t *)(uintptr_t)(0xb74e) = 0;
      goto lbl;
    }
  }
  *(uint16_t *)(uintptr_t)(0xb74e) = 1;
  *(uint16_t *)(uintptr_t)(0xb40a) = 0x200;
  if ((*(int *)(uintptr_t)(idx_1 + 8) == 0) || (*(int *)(uintptr_t)(idx_1 + 10) == 0)) {
    if (*(int *)(uintptr_t)(idx_1 + 8) == 0) {
      if (*(int *)(uintptr_t)(idx_1 + 10) != 0) {
        idx = tbc_call((const void *)acq_acq_table_d27f7, *(uint16_t *)(uintptr_t)(0xfa));
        if (idx != 0) {
          *(uint16_t *)(uintptr_t)(0xb74e) = 5;
        }
      }
    }
    else {
      if (*slot == '\0') {
        if (((reg_bx[9] == '\0') || (reg_bx[0x15] == '\0')) || (*(uint16_t *)(uintptr_t)(reg_bx + 0x20) < 0x8000)) {
          tbc_call((const void *)acq_acq_table_d252b, reg_bx,val_2);
        }
        else {
          tbc_call((const void *)crt_memcpy_far, 0xb43c,seg_ds,reg_bx + 10,val_2,6);
          tbc_call((const void *)acq_acq_table_d252b, reg_bx,val_2);
          tbc_call((const void *)acq_acq_sweep_c6cba, 0xb450,seg_ds);
        }
      }
      else {
        tbc_call((const void *)acq_acq_table_d2583);
      }
      idx = tbc_call((const void *)acq_acq_table_d25d9, *(uint16_t *)(uintptr_t)(0xfc));
      if (idx != 0) {
        *(uint16_t *)(uintptr_t)(0xb74e) = 3;
      }
    }
  }
  else {
    tbc_call((const void *)acq_acq_table_d37f3, idx_1,val_2);
  }
lbl:
  *(uint16_t *)(uintptr_t)(0xb74c) = 0xb;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(idx_1 + 2));
  tbc_call((const void *)acq_mcu_sync_d3f72, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)acq_mcu_sync_d3fc0, *(uint16_t *)(uintptr_t)(0xb744));
  tbc_call((const void *)ipc_trig_cfg_cd2d0, val);
  tbc_call((const void *)acq_mcu_sync_d4028, *(uint16_t *)(uintptr_t)(0xb744));
  return 9;
}

/** @brief acq_acq_table_d37f3 @ d000:37f3 (phys 0xD37F3, 0xD37F3..0xD3887, 149 B) */
void acq_acq_table_d37f3(uint16_t arg0,uint16_t arg1,char *arg2)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)idx;
    (void)seg_ds;
    (void)slot;
  if (*arg2 == '\0') {
    tbc_call((const void *)acq_acq_table_d2583);
    slot = *(int *)(uintptr_t)(0xfc);
  }
  else {
    tbc_call((const void *)acq_acq_table_d248a, 0x8480,0x1e);
    slot = *(int *)(uintptr_t)(0xfc) * 3 >> 2;
  }
  idx = tbc_call((const void *)acq_acq_table_d25d9, slot);
  if (idx != 0) {
    *(uint16_t *)(uintptr_t)(0xb74e) = 3;
    idx = tbc_call((const void *)acq_acq_table_d27f7, *(uint16_t *)(uintptr_t)(0xfa));
    if (idx != 0) {
      *(uint16_t *)(uintptr_t)(0xb74e) = 7;
      idx = tbc_call((const void *)acq_acq_table_d25d9, *(uint16_t *)(uintptr_t)(0xfc));
      if ((idx == 0) && (*(int *)(uintptr_t)(0xb74e) != 0)) {
        *(uint16_t *)(uintptr_t)(0xb74e) = 5;
      }
    }
  }
  return;
}

/** @brief mcu_bank_sync_rtos_task @ d388:0009 (phys 0xD3889, 0xD3889..0xD38E1, 89 B) */
void mcu_bank_sync_rtos_task(void)
{
    uint32_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)seg_ds;
  tbc_call((const void *)acq_init_cfg_c5cc6);
  val_1 = tbc_call((const void *)rtos_int1f_wrapper_c1801, 0,0);
  do {
    for (idx = *(int *)(uintptr_t)(0xb9c4); -1 < idx; idx = idx + -1) {
      val = *(uint32_t *)(uintptr_t)(idx * 4 + -0x4708);
      *(uint8_t *)(uintptr_t)((int)(uintptr_t)val + 0x2ba0) = 0xff;
    }
    for (idx = 0; idx < 3; idx = idx + 1) {
      *(int *)(uintptr_t)*(uint32_t *)(uintptr_t)(idx * 4 + -0x452a) = idx;
    }
    tbc_call((const void *)rtos_int1f_wrapper_c1980, val_1);
  } while( true );
}

/** @brief acq_mcu_bank_d38e6 @ d000:38e6 (phys 0xD38E6, 0xD38E6..0xD39D7, 242 B) */
void acq_mcu_bank_d38e6(void)
{
    uint8_t flag = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag_1 = 0;
    int frame_buf [3] = {0};
    uint16_t slot_2 = 0;
    int slot_1 = 0;
    int slot = 0;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag_1;
    (void)frame_buf;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  tbc_call((const void *)acq_init_cfg_c5cc6);
  tbc_call((const void *)acq_mcu_sync_d3db7);
  if (*(int *)(uintptr_t)(0x5d62) == 0) {
    frame_buf[0] = 0;
  }
  else {
    frame_buf[0] = -1;
  }
  frame_buf[1] = 2;
  frame_buf[2] = 0x12;
  val_1 = 0;
  do {
    slot_1 = 0;
    while (slot_1 != 3) {
      slot_1 = 0;
      for (slot = 0; slot < 3; slot = slot + 1) {
        val_1 = val_1 + 1;
        if (2 < val_1) {
          val_1 = 0;
        }
        slot_2 = ~*(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(val_1 * 4 + -0x452a);
        val = slot_2;
        if (slot_2 == 0) {
          slot_1 = slot_1 + 1;
        }
        else {
          *(uint16_t *)(uintptr_t)(0x566) = val_1;
          flag_1 = (uint8_t)slot_2 != '\0';
          slot_2 = val;
          if (flag_1) {
            idx = frame_buf[val_1];
            do {
              if ((slot_2 & 1) == 1) {
                tbc_call((const void *)acq_mcu_sync_d39dc, idx);
              }
              idx = idx + 1;
              flag = (uint8_t)slot_2 >> 1;
              slot_2 = CONCAT11(TBC_HI8(slot_2),flag);
            } while (flag != 0);
          }
          if (TBC_HI8(slot_2) != '\0') {
            idx = frame_buf[val_1] + 8;
            do {
              if ((TBC_HI8(slot_2) & 1) == 1) {
                tbc_call((const void *)acq_mcu_sync_d39dc, idx);
              }
              idx = idx + 1;
              flag = TBC_HI8(slot_2) >> 1;
              slot_2 = CONCAT11(flag,(uint8_t)slot_2);
            } while (flag != 0);
          }
        }
      }
      val_1 = *(uint16_t *)(uintptr_t)(0x566);
    }
    tbc_call((const void *)crt_lower_rtos_call_c0f29, 1);
    tbc_call((const void *)rtos_int1f_wrapper_c199d, 1);
  } while( true );
}

/** @brief acq_mcu_sync_d39dc @ d000:39dc (phys 0xD39DC, 0xD39DC..0xD3A9F, 196 B) */
void acq_mcu_sync_d39dc(int arg0)
{
    uint16_t * word_ptr = 0;
    uint32_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)arg0;
    (void)word_ptr;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)val_2;
    (void)val_3;
    (void)seg_cs;
    (void)seg_ds;
    (void)slot;
  if (*(char *)(uintptr_t)(arg0 + -0x4492) == -1) {
    if (*(char *)(uintptr_t)(arg0 + 0x568) == '\0') {
      *(uint8_t *)(uintptr_t)(arg0 + 0x568) = 1;
      tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
    }
  }
  else {
    val = *(uint32_t *)(uintptr_t)(arg0 * 4 + -0x463a);
    val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val >> 0x10);
    idx = (int)(uintptr_t)val;
    val_1 = *(uint16_t *)(uintptr_t)(idx + 0x2ba2);
    if (val_1 == 0) {
      seg_cs = 0xca77;
      tbc_call((const void *)oper_isr_handler_ca8be);
    }
    val_2 = 0x8000;
    slot = 0;
    while (val_1 != 0) {
      if ((val_1 & val_2) != 0) {
        word_ptr = (uint16_t *)(uintptr_t)(slot * 4 + 0x526);
        (*(tbc_fn_t *)(uintptr_t)*word_ptr)(seg_cs,arg0,idx,val_3);
        val_1 = val_1 & ~val_2;
      }
      val_2 = val_2 >> 1;
      slot = slot + 1;
    }
    *(uint16_t *)(uintptr_t)(idx + 0x2ba2) = 0;
  }
  return;
}

/** @brief acq_mcu_sync_d3aa0 @ d000:3aa0 (phys 0xD3AA0, 0xD3AA0..0xD3AD6, 55 B) */
void acq_mcu_sync_d3aa0(uint16_t arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if (0x21 < arg0) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  *(uint8_t *)(uintptr_t)(arg0 + 0xbb6e) = 0xff;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief acq_mcu_sync_d3ad7 @ d000:3ad7 (phys 0xD3AD7, 0xD3AD7..0xD3AE6, 16 B) */
void acq_mcu_sync_d3ad7(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_sync_d3aa0, arg0);
  return;
}

/** @brief acq_mcu_sync_d3ae7 @ d000:3ae7 (phys 0xD3AE7, 0xD3AE7..0xD3AEE, 8 B) */
void acq_mcu_sync_d3ae7(void)
{
  return;
}

/** @brief acq_mcu_sync_d3aef @ d000:3aef (phys 0xD3AEF, 0xD3AEF..0xD3BF1, 259 B) */
void acq_mcu_sync_d3aef(uint16_t arg0,uint32_t arg1)
{
    uint8_t flag = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)seg_ds;
    (void)slot;
  val_2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  flag = *(uint8_t *)(uintptr_t)((int)(uintptr_t)arg1 + 0x2a60);
  val_1 = (uint16_t)(uintptr_t)flag;
  if (val_1 == 0) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)arg1 + 0x2a60) = 0;
  if ((flag & 0xf) != 0) {
    val = 1;
    for (slot = 0; slot < 4; slot = slot + 1) {
      if ((val_1 & val) != 0) {
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
      }
      val = val << 1;
    }
  }
  if ((flag & 0xf0) != 0) {
    val = 0x10;
    for (slot = 0; slot < 4; slot = slot + 1) {
      if ((val_1 & val) != 0) {
        tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
      }
      val = val << 1;
    }
  }
  return;
}

/** @brief acq_mcu_sync_d3bf2 @ d000:3bf2 (phys 0xD3BF2, 0xD3BF2..0xD3C51, 96 B) */
void acq_mcu_sync_d3bf2(uint16_t arg0)
{
    int idx = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    uint8_t tmp_var [20] = {0};
    (void)arg0;
    (void)idx;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot;
    (void)tmp_var;
  slot = arg0;
  tbc_call((const void *)acq_acq_sweep_c68a3, tmp_var,seg_ss);
  for (idx = 1; idx < 7; idx = idx + 1) {
    if (*(int *)(uintptr_t)(tmp_var + idx * 2 + -2) != 0) goto lbl;
  }
  tbc_call((const void *)oper_isr_handler_ca8be, 0xc688);
lbl:
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief acq_mcu_sync_d3c52 @ d000:3c52 (phys 0xD3C52, 0xD3C52..0xD3C7D, 44 B) */
void acq_mcu_sync_d3c52(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief acq_mcu_sync_d3c7e @ d000:3c7e (phys 0xD3C7E, 0xD3C7E..0xD3C92, 21 B) */
void acq_mcu_sync_d3c7e(void)
{
  tbc_call((const void *)acq_mcu_sync_d3c52, 0);
  return;
}

/** @brief acq_mcu_sync_d3c93 @ d000:3c93 (phys 0xD3C93, 0xD3C93..0xD3CA7, 21 B) */
void acq_mcu_sync_d3c93(void)
{
  tbc_call((const void *)acq_mcu_sync_d3c52, 2);
  return;
}

/** @brief acq_mcu_sync_d3ca8 @ d000:3ca8 (phys 0xD3CA8, 0xD3CA8..0xD3D79, 209 B) */
void acq_mcu_sync_d3ca8(uint16_t arg0,uint32_t arg1)
{
    char ch = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)ch;
    (void)val;
    (void)seg_ds;
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  ch = *(char *)(uintptr_t)((int)(uintptr_t)arg1 + 0x2ba6);
  if (ch == '\x01') {
    if (*(int *)(uintptr_t)(0xbc2a) != 0) {
      tbc_call((const void *)oper_isr_handler_ca8be);
    }
    tbc_call((const void *)acq_acq_sweep_c68a3, 0xbc2a,seg_ds);
  }
  else if (ch == '\x02') {
    if (*(int *)(uintptr_t)(0xbc18) != 0) {
      tbc_call((const void *)oper_isr_handler_ca8be);
    }
    tbc_call((const void *)acq_acq_sweep_c68a3, 0xbc18,seg_ds);
  }
  else if (ch == '\x03') {
    tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  }
  else {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)arg1 + 0x2ba6) = 0;
  return;
}

/** @brief acq_mcu_sync_d3d7a @ d000:3d7a (phys 0xD3D7A, 0xD3D7A..0xD3DAB, 50 B) */
void acq_mcu_sync_d3d7a(uint16_t arg0,uint32_t arg1)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)seg_ds;
  idx = 0;
  for (val = 0x8000; val != arg0; val = val >> 1) {
    idx = idx + 1;
  }
  *(uint16_t *)(uintptr_t)(idx * 4 + 0x526) = (int)(uintptr_t)arg1;
  *(uint16_t *)(uintptr_t)(idx * 4 + 0x528) = (int)(uintptr_t)((uint32_t)(uintptr_t)arg1 >> 0x10);
  return;
}

/** @brief acq_mcu_sync_d3dac @ d000:3dac (phys 0xD3DAC, 0xD3DAC..0xD3DB6, 11 B) */
void acq_mcu_sync_d3dac(void)
{
  tbc_call((const void *)oper_isr_handler_ca8be);
  return;
}

/** @brief acq_mcu_sync_d3db7 @ d000:3db7 (phys 0xD3DB7, 0xD3DB7..0xD3E51, 155 B) */
void acq_mcu_sync_d3db7(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  for (idx = 0; idx < 0x10; idx = idx + 1) {
    *(uint16_t *)(uintptr_t)(idx * 4 + 0x526) = 0x52c;
    *(uint16_t *)(uintptr_t)(idx * 4 + 0x528) = 0xd388;
  }
  tbc_call((const void *)acq_mcu_sync_d3d7a, 0x8000);
  tbc_call((const void *)acq_mcu_sync_d3d7a, 0x4000);
  tbc_call((const void *)acq_mcu_sync_d3d7a, 0x2000);
  tbc_call((const void *)acq_mcu_sync_d3d7a, 0x200);
  tbc_call((const void *)acq_mcu_sync_d3d7a, 0x800);
  tbc_call((const void *)acq_mcu_sync_d3d7a, 0x1000);
  tbc_call((const void *)acq_mcu_sync_d3d7a, 0x400);
  return;
}

/** @brief isr_int2_signal_sem_hook @ d000:3e52 (phys 0xD3E52, 0xD3E52..0xD3E5E, 13 B) */
void isr_int2_signal_sem_hook(void)
{
  tbc_call((const void *)rtos_int1f_wrapper_c1817, 1);
  return;
}

/** @brief acq_mcu_sync_d3e5f @ d000:3e5f (phys 0xD3E5F, 0xD3E5F..0xD3E6F, 17 B) */
void acq_mcu_sync_d3e5f(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  tbc_call((const void *)rtos_int1f_wrapper_c1875, *(uint8_t *)(uintptr_t)(0xa820));
  return;
}

/** @brief acq_mcu_sync_d3e70 @ d000:3e70 (phys 0xD3E70, 0xD3E70..0xD3EC3, 84 B) */
void acq_mcu_sync_d3e70(void)
{
    uint8_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var [22] = {0};
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
  tbc_call((const void *)acq_init_cfg_c5cc6);
  val = tbc_call((const void *)rtos_int1f_wrapper_c1801, 0,0);
  *(uint8_t *)(uintptr_t)(0xa820) = val;
  do {
    tbc_call((const void *)rtos_int1f_wrapper_c17cb, *(uint8_t *)(uintptr_t)(0xa820));
    tbc_call((const void *)acq_acq_sweep_c68a3, tmp_var,seg_ss);
    tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  } while( true );
}

/** @brief acq_mcu_sync_d3ec6 @ d000:3ec6 (phys 0xD3EC6, 0xD3EC6..0xD3EF9, 52 B) */
void acq_mcu_sync_d3ec6(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint8_t tmp_var [22] = {0};
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
  tbc_call((const void *)acq_acq_sweep_c68a3, tmp_var,seg_ss);
  tbc_call((const void *)exec_ipc_send_msg_impl, *(uint16_t *)(uintptr_t)(0xa7c0));
  return;
}

/** @brief acq_mcu_sync_d3efb @ d000:3efb (phys 0xD3EFB, 0xD3EFB..0xD3F18, 30 B) */
void acq_mcu_sync_d3efb(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_sync_d4189, arg0);
  tbc_call((const void *)acq_mcu_sync_d3f19, arg0);
  return;
}

/** @brief acq_mcu_sync_d3f19 @ d000:3f19 (phys 0xD3F19, 0xD3F19..0xD3F4A, 50 B) */
uint16_t acq_mcu_sync_d3f19(uint16_t arg0,int arg1)
{
    uint32_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ds;
  idx = tbc_call((const void *)acq_acq_sweep_c9da1, arg0);
  if (idx == 0) {
    val = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
    val_1 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)val + arg1 * 2 + 0x2a62);
  }
  else {
    val_1 = 0xffff;
  }
  return val_1;
}

/** @brief acq_mcu_sync_d3f4b @ d000:3f4b (phys 0xD3F4B, 0xD3F4B..0xD3F71, 39 B) */
void acq_mcu_sync_d3f4b(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d3f72 @ d000:3f72 (phys 0xD3F72, 0xD3F72..0xD3F98, 39 B) */
void acq_mcu_sync_d3f72(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d3f99 @ d000:3f99 (phys 0xD3F99, 0xD3F99..0xD3FBF, 39 B) */
void acq_mcu_sync_d3f99(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d3fc0 @ d000:3fc0 (phys 0xD3FC0, 0xD3FC0..0xD400A, 75 B) */
void acq_mcu_sync_d3fc0(int arg0,uint16_t arg1)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)arg1;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(arg0 * 2 + 0x306) = arg1;
  if ((*(uint16_t *)(uintptr_t)(arg0 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)acq_acq_sweep_c955c, arg0);
    tbc_call((const void *)acq_mcu_sync_d41f0, arg0);
  }
  else {
    tbc_call((const void *)acq_mcu_sync_d3f99, arg0);
  }
  return;
}

/** @brief acq_mcu_sync_d400b @ d000:400b (phys 0xD400B, 0xD400B..0xD4027, 29 B) */
void acq_mcu_sync_d400b(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d4028 @ d000:4028 (phys 0xD4028, 0xD4028..0xD4044, 29 B) */
void acq_mcu_sync_d4028(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d4045 @ d000:4045 (phys 0xD4045, 0xD4045..0xD405B, 23 B) */
void acq_mcu_sync_d4045(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0xa822) == 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x15e) + 6) = 0x4000;
  }
  return;
}

/** @brief acq_mcu_bank_d405c @ d000:405c (phys 0xD405C, 0xD405C..0xD408D, 50 B) */
void acq_mcu_bank_d405c(void)
{
    int idx = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)seg_ds;
  tbc_call((const void *)acq_mcu_sync_d4045);
  for (idx = *(int *)(uintptr_t)(0xb9c4); -1 < idx; idx = idx + -1) {
    if (*(int *)(uintptr_t)(idx * 2 + -0x451a) != 0) {
      tbc_call((const void *)acq_mcu_sync_d4028, *(int *)(uintptr_t)((uint8_t *)&g_ram_b980 + idx * 2) << 2);
    }
  }
  return;
}

/** @brief acq_mcu_sync_d408e @ d000:408e (phys 0xD408E, 0xD408E..0xD40C4, 55 B) */
int acq_mcu_sync_d408e(uint16_t arg0)
{
    uint32_t val = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)seg_ds;
  val = *(uint32_t *)(uintptr_t)((arg0 & 0xfffc) + 0xb9c6);
  return *(int *)(uintptr_t)((int)(uintptr_t)val + (arg0 & 3) * 10 + 0x2a0a) - *(int *)(uintptr_t)(arg0 * 2 + 0x306);
}

/** @brief acq_mcu_sync_d40c5 @ d000:40c5 (phys 0xD40C5, 0xD40C5..0xD411D, 89 B) */
void acq_mcu_sync_d40c5(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if ((*(uint16_t *)(uintptr_t)(arg0 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)acq_mcu_sync_d408e, arg0);
  }
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d411e @ d000:411e (phys 0xD411E, 0xD411E..0xD4188, 107 B) */
void acq_mcu_sync_d411e(int arg0)
{
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)seg_ds;
  if ((*(uint16_t *)(uintptr_t)(arg0 * 2 + 0x1f6) & 0x120) == 0x120) {
    tbc_call((const void *)acq_mcu_sync_d408e, arg0);
  }
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d4189 @ d000:4189 (phys 0xD4189, 0xD4189..0xD41A5, 29 B) */
void acq_mcu_sync_d4189(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d41a6 @ d000:41a6 (phys 0xD41A6, 0xD41A6..0xD41C8, 35 B) */
void acq_mcu_sync_d41a6(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d41c9 @ d000:41c9 (phys 0xD41C9, 0xD41C9..0xD41EF, 39 B) */
void acq_mcu_sync_d41c9(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d41f0 @ d000:41f0 (phys 0xD41F0, 0xD41F0..0xD4216, 39 B) */
void acq_mcu_sync_d41f0(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d4217 @ d000:4217 (phys 0xD4217, 0xD4217..0xD423D, 39 B) */
void acq_mcu_sync_d4217(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d423e @ d000:423e (phys 0xD423E, 0xD423E..0xD426A, 45 B) */
void acq_mcu_sync_d423e(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d426b @ d000:426b (phys 0xD426B, 0xD426B..0xD4291, 38 B) */
void acq_mcu_sync_d426b(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d4292 @ d000:4292 (phys 0xD4292, 0xD4292..0xD42B8, 39 B) */
void acq_mcu_sync_d4292(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d42b9 @ d000:42b9 (phys 0xD42B9, 0xD42B9..0xD42DF, 39 B) */
void acq_mcu_sync_d42b9(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d42e0 @ d000:42e0 (phys 0xD42E0, 0xD42E0..0xD4337, 88 B) */
uint16_t acq_mcu_sync_d42e0(int arg0)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    (void)arg0;
    (void)val;
    (void)val_1;
    (void)seg_ds;
  val = *(uint16_t *)(uintptr_t)(arg0 * 2 + 0x1f6);
  if ((val & 8) == 0) {
    tbc_call((const void *)oper_isr_handler_ca8be);
  }
  if ((val & 0x20) == 0) {
    if ((val & 0x10) == 0) {
      if ((val & 0x100) == 0) {
        val_1 = 3;
      }
      else {
        val_1 = 0;
      }
    }
    else {
      val_1 = 2;
    }
  }
  else {
    val_1 = 1;
  }
  return val_1;
}

/** @brief acq_mcu_sync_d4338 @ d000:4338 (phys 0xD4338, 0xD4338..0xD435E, 39 B) */
void acq_mcu_sync_d4338(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

/** @brief acq_mcu_sync_d435f @ d000:435f (phys 0xD435F, 0xD435F..0xD4381, 35 B) */
void acq_mcu_sync_d435f(uint16_t arg0)
{
    (void)arg0;
  tbc_call((const void *)acq_mcu_bank_c9eb8, arg0);
  return;
}

