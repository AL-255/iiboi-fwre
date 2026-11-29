/**
 * @file boot_post_diag.c
 * @brief Tektronix 11801 TBC Upper ROM — Boot, POST Suite, Extended Diag & Handoff
 *
 * Reconstructed from Upper ROM (U400/U410, 0xE0000..0xFFFFF):
 *   - F064:0004 (0xF0644): ROM-to-RAM initialized .data record copier
 *   - EEE5:169C (0xF04EC): Global pointer & 34-bank MCU/Arbiter table initializer
 *   - EEE5:0004 (0xEEE54): diag_main(mode, arg) — Power-on / Extended Diag / Exerciser
 *   - EEE5:0F5C (0xEFDAC): Power-On Self-Test (POST) runner over 10-entry table E142:0004
 *   - EEE5:0900 (0xEF750): Operational Firmware handoff (1FFF:0004=0x1234, 1FFF:0006=0xBCDE,
 *                          lcall DFFF:0000)
 *   - EBAC:0002 (0xEBAC2), EBAC:00AA (0xEBB6A), EBAC:071E (0xEC1DE): Executive I/F POST
 */

#include "hw_regs.h"
#include "tbc_internal.h"

/* ============================================================================
 * ROM-to-RAM Initialized Data Copier (F064:0004 / 0xF0644, also C5BA:0009)
 * ============================================================================ */

typedef struct {
    uint16_t size_bytes;                 /* 0 terminates record list */
    uint16_t dst_off;
    uint16_t dst_seg;
    uint8_t  data[];                     /* padded to even byte length */
} rom_data_record_t;

/**
 * @brief Copy ROM-resident initialized .data records into RAM
 *
 * Upper ROM calls this with E006:0000 (1 record of 248 bytes -> 01C5:0000 = DS:0x1B50).
 * Lower ROM calls its identical copy (C5BA:0009) with C006:0000 (30+ records -> 0010:0000).
 */
void rom_copy_init_data(const rom_data_record_t *rec)
{
    while (rec->size_bytes != 0) {
        uint8_t *dst = (uint8_t *)(uintptr_t)(((uint32_t)rec->dst_seg << 4) + rec->dst_off);
        for (uint16_t i = 0; i < rec->size_bytes; i++) {
            dst[i] = rec->data[i];
        }
        uint16_t aligned = (rec->size_bytes + 1U) & 0xFFFEU;
        rec = (const rom_data_record_t *)((const uint8_t *)rec + 6U + aligned);
    }
}

/* ============================================================================
 * POST Test Table & Runner (E142:0004, EEE5:0F5C / 0xEFDAC)
 * ============================================================================ */

typedef struct {
    uint16_t status;                     /* 0x0030 = PASS, 0x0031 = FAIL, 0x0032 = TIMEOUT */
    uint32_t fail_addr;                  /* Failing address / limit low */
    uint32_t expected;                   /* Expected value / limit high */
    uint32_t actual;                     /* Actual readback value */
} post_result_t;

typedef void (*post_fn_t)(post_result_t *res);

typedef struct {
    uint16_t  test_id;                   /* Displayed on LEDs as ~(test_id + 0x20/0x60) */
    post_fn_t fn;                        /* Far pointer to POST test routine */
} post_table_entry_t;

/* 10-entry POST table at E142:0004 (phys 0xE1424):
 *   [0] id=12 (0x0C) -> E800:03E0 (0xE83E0): 80186 Timer 0 test
 *   [1] id=12 (0x0C) -> E847:0008 (0xE8478): 80186 Timer 1 test
 *   [2] id=12 (0x0C) -> E847:01AD (0xE861D): 80186 Timer 2 test
 *   [3] id=12 (0x0C) -> E733:0000 (0xE7330): Interrupt controller / PCB test
 *   [4] id=14 (0x0E) -> EBAC:0002 (0xEBAC2): Exec I/F Control register walking-1 test (3000:0010)
 *   [5] id=16 (0x10) -> EBAC:00AA (0xEBB6A): Exec I/F DMA0/DMA1 loopback test
 *   [6] id=18 (0x12) -> EBAC:071E (0xEC1DE): Exec I/F Data Lines test (3800:3FFE -> 3800:0000)
 *   [7] id=20 (0x14) -> EBAC:0B80 (0xEC640): Exec I/F Handshake test
 *   [8] id=22 (0x16) -> E1A1:04CE (0xE1EDE): Additional PCB / Interrupt test
 *   [9] id=24 (0x18) -> E1A1:0006 (0xE1A16): Exec I/F Message / FIFO test
 */
extern const post_table_entry_t *g_post_table;  /* DS:0x1B84 -> E142:0004 */
extern tbc_pcs0_regs_t          *g_pcs0;        /* DS:0x1B5C -> 3000:0000 */
extern tbc_handoff_t            *g_handoff;     /* DS:0x1B78 -> 1FFF:0000 */
extern volatile uint8_t         *g_post_status; /* DS:0x1B7C -> 0008:0000 (34 bytes) */
extern uint16_t                  g_slot_status[34]; /* DS:0x0024 */
extern volatile uint16_t         g_diag_msg_flag;   /* DS:0x0020 */

extern void diag_exec_init(uint16_t peer_id);   /* E609:0CA3 */
extern void diag_exec_send(const uint16_t *buf, uint16_t bytes); /* E609:000C */
extern void diag_exec_cmd_dispatch(void);       /* EEE5:00F4 */
extern void diag_init_globals(void);            /* EEE5:169C */
extern void diag_extended_enter(void);          /* EEE5:0B5D (sends 0x0313) */
extern void diag_exerciser_enter(void);         /* EEE5:087E (sends 0x0316) */
extern void operational_fw_entry(void);         /* DFFF:0000 -> C5C1:0009 */

/**
 * @brief Run Power-On Self-Test sequence (EEE5:0F5C / 0xEFDAC)
 *
 * Writes ~(test_id + 0x20) to the active-low diagnostic LEDs (3000:001A) before
 * each test. If any test returns status != 0x30 (PASS), latches ~(test_id + 0x60)
 * on the LEDs and loops the failing test indefinitely for hardware probing.
 */
void run_power_on_self_test(void)
{
    post_result_t res;
    res.status = 0x0030U; /* '0' = PASS */

    for (int i = 0; i < 10; i++) {
        uint16_t id = g_post_table[i].test_id;
        g_pcs0->diag_leds_int3ack = ~(id + 0x0020U);

        g_post_table[i].fn(&res);

        if (res.status != 0x0030U) {
            /* Failure: display fault code and loop failing test for scope troubleshooting */
            g_pcs0->diag_leds_int3ack = ~(id + 0x0060U);
            for (;;) {
                g_post_table[i].fn(&res);
            }
        }
    }
}

/**
 * @brief Launch Operational TBC Firmware in Lower ROM (EEE5:0900 / 0xEF750)
 *
 * Top-of-RAM (0x1FFF0..0x1FFF6, in A5 U500/U511 battery-backed CMOS SRAM
 * SmartSockets Tek 119-2746-00) holds the 4 persistent NVRAM confidence words
 * {0x5555, 0xAAAA, 0x1234, 0xBCDE} checked by T133X Battery diagnostics.
 * Before handoff, Upper ROM writes 0x1234 / 0xBCDE into 1FFF:0004..0006,
 * clears the diagnostic LEDs (3000:001A = 0), and far-calls DFFF:0000.
 */
void launch_operational_firmware(void)
{
    g_handoff->magic_lo = TBC_HANDOFF_MAGIC_LO; /* 0x1234 */
    g_handoff->magic_hi = TBC_HANDOFF_MAGIC_HI; /* 0xBCDE */
    g_pcs0->diag_leds_int3ack = 0x0000U;
    operational_fw_entry();                     /* lcall DFFF:0000 */
}

/**
 * @brief Upper ROM C Entry Point (EEE5:0004 / 0xEEE54)
 *
 * Called from hardware reset boot code (FFC0:020D) with mode=0, peer_id=0.
 *   - mode 0: Run POST, initialize Executive IPC, export 34-byte slot status to 0008:0000.
 *   - mode 1: Extended Diagnostics mode (notifies Executive with msg 0x0313).
 *   - mode 2: Interactive Hardware Exerciser mode (notifies Executive with msg 0x0316).
 * After mode initialization, enters the Executive IPC monitor loop waiting for
 * diagnostic commands or the "launch operational firmware" command.
 */
void diag_main(uint16_t mode, uint16_t peer_id)
{
    diag_init_globals();

    switch (mode) {
    case 0: /* Normal power-on boot */
        run_power_on_self_test();
        diag_exec_init(peer_id);
        for (int i = 0; i < 34; i++) {
            g_post_status[i] = (uint8_t)g_slot_status[i];
        }
        break;

    case 1: /* Extended Diagnostics */
        for (int i = 0; i < 34; i++) {
            g_slot_status[i] = g_post_status[i];
        }
        diag_exec_init(peer_id);
        diag_extended_enter();
        break;

    case 2: /* Interactive Exerciser */
        for (int i = 0; i < 34; i++) {
            g_slot_status[i] = g_post_status[i];
        }
        diag_exec_init(peer_id);
        diag_exerciser_enter();
        break;

    default:
        break;
    }

    /* Executive IPC monitor loop */
    for (;;) {
        while (g_diag_msg_flag == 0) {
        }
        diag_exec_cmd_dispatch();
    }
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief diag_main_impl @ e000:ee54 (phys 0xEEE54, 0xEEE54..0xEEF3F, 236 B) */
void diag_main_impl(uint16_t arg0,int arg1,uint16_t arg2)
{
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)seg_ds;
    (void)slot;
  *(int *)(uintptr_t)(0x1c) = arg1;
  tbc_call((const void *)diag_init_globals_impl);
  if (arg1 == 0) {
    tbc_call((const void *)run_power_on_self_test_impl);
    tbc_call((const void *)diag_exec_init_impl, arg2);
    *(uint16_t *)(uintptr_t)(0x22) = 1;
    for (slot = 0; slot < 0x22; slot = slot + 1) {
      *(uint8_t *)(uintptr_t)(slot + (int)*(uint32_t *)(uintptr_t)(0x1b7c)) =
           (char)*(uint16_t *)(uintptr_t)(slot * 2 + 0x24);
    }
  }
  else if (arg1 == 1) {
    for (slot = 0; slot < 0x22; slot = slot + 1) {
      *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b7c) + slot);
    }
    tbc_call((const void *)diag_exec_init_impl, arg2);
    *(uint16_t *)(uintptr_t)(0x22) = 1;
    tbc_call((const void *)diag_extended_enter_impl);
  }
  else if (arg1 == 2) {
    for (slot = 0; slot < 0x22; slot = slot + 1) {
      *(uint16_t *)(uintptr_t)(slot * 2 + 0x24) = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b7c) + slot);
    }
    tbc_call((const void *)diag_exec_init_impl, arg2);
    *(uint16_t *)(uintptr_t)(0x22) = 1;
    tbc_call((const void *)diag_exerciser_enter_impl);
  }
  do {
    do {
    } while (*(int *)(uintptr_t)(0x20) == 0);
    tbc_call((const void *)diag_exec_cmd_dispatch_impl);
  } while( true );
}

/** @brief diag_exec_cmd_dispatch_impl @ e000:ef44 (phys 0xEEF44, 0xEEF44..0xEF036, 243 B) */
void diag_exec_cmd_dispatch_impl(void)
{
    int idx = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int * int_ptr_1 = 0;
    int tmp_var [41] = {0};
    (void)idx;
    (void)int_ptr;
    (void)val;
    (void)seg_ss;
    (void)int_ptr_1;
    (void)tmp_var;
  int_ptr_1 = (int *)CONCAT22(seg_ss,tmp_var);
  tbc_call((const void *)diag_exec_recv_impl, tmp_var,seg_ss);
  idx = *int_ptr_1;
  if (idx == 0x113) {
    tbc_call((const void *)diag_exerciser_enter_impl);
  }
  else if (idx == 0x213) {
    tbc_call((const void *)diag_extended_enter_impl);
  }
  else if (idx == 0x216) {
    tbc_call((const void *)diag_mon_monitor_dispatch_ef6f2, int_ptr_1);
  }
  else {
    int_ptr = (int *)(uintptr_t)(int_ptr_1);
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)int_ptr_1 >> 0x10);
    if (idx == 0x2fc) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef2b7, int_ptr,val);
    }
    else if (idx == 0x2fd) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef773);
    }
    else if (idx == 0x3fc) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef819, int_ptr,val);
    }
    else if (idx == 0x413) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef99d);
    }
    else if (idx == 0x416) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef3ea);
    }
    else if (idx == 0x516) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef037, int_ptr,val);
    }
    else if (idx == 0x616) {
      tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
    }
    else if (idx == 0x6fd) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef90c);
    }
    else if (idx == 0x716) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef7df, int_ptr,val);
    }
    else if (idx == 0x7fd) {
      tbc_call((const void *)diag_mon_monitor_dispatch_ef95c);
    }
  }
  return;
}

/** @brief diag_mon_monitor_dispatch_ef037 @ e000:f037 (phys 0xEF037, 0xEF037..0xEF2B6, 640 B) */
void diag_mon_monitor_dispatch_ef037(uint32_t arg0)
{
    tbc_fn_t * str_ptr = 0;
    uint8_t * word_ptr = 0;
    int * int_ptr = 0;
    int * int_ptr_1 = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t * word_ptr_2 = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    int * frame_ptr_4 = 0;
    uint16_t tmp_var_3 = 0;
    uint8_t tmp_var_2 = 0;
    int slot_7 = 0;
    int slot_6 = 0;
    uint8_t slot_28 = 0;
    uint16_t slot_27 = 0;
    uint16_t slot_26 = 0;
    uint16_t slot_25 = 0;
    uint16_t slot_24 = 0;
    uint16_t slot_23 = 0;
    uint16_t slot_22 = 0;
    int * frame_ptr_3 = 0;
    int tmp_var_1 = 0;
    int slot_5 = 0;
    uint16_t slot_21 = 0;
    uint16_t slot_20 = 0;
    uint16_t slot_19 = 0;
    uint16_t slot_18 = 0;
    uint16_t slot_17 = 0;
    uint16_t slot_16 = 0;
    int tmp_var = 0;
    uint16_t slot_15 = 0;
    uint16_t slot_14 = 0;
    uint16_t slot_13 = 0;
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    uint16_t slot_10 = 0;
    int slot_4 = 0;
    int slot_3 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_29 = 0;
    tbc_fn_t * frame_ptr_2 = 0;
    tbc_fn_t * slot [4] = {0};
    int * frame_ptr = 0;
    int * frame_ptr_1 = 0;
    (void)arg0;
    (void)str_ptr;
    (void)word_ptr;
    (void)int_ptr;
    (void)int_ptr_1;
    (void)word_ptr_1;
    (void)word_ptr_2;
    (void)idx;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag;
    (void)frame_ptr_4;
    (void)tmp_var_3;
    (void)tmp_var_2;
    (void)slot_7;
    (void)slot_6;
    (void)slot_28;
    (void)slot_27;
    (void)slot_26;
    (void)slot_25;
    (void)slot_24;
    (void)slot_23;
    (void)slot_22;
    (void)frame_ptr_3;
    (void)tmp_var_1;
    (void)slot_5;
    (void)slot_21;
    (void)slot_20;
    (void)slot_19;
    (void)slot_18;
    (void)slot_17;
    (void)slot_16;
    (void)tmp_var;
    (void)slot_15;
    (void)slot_14;
    (void)slot_13;
    (void)slot_12;
    (void)slot_11;
    (void)slot_10;
    (void)slot_4;
    (void)slot_3;
    (void)slot_9;
    (void)slot_8;
    (void)slot_2;
    (void)slot_1;
    (void)slot_29;
    (void)frame_ptr_2;
    (void)slot;
    (void)frame_ptr;
    (void)frame_ptr_1;
  slot_5 = 0x30;
  slot_3 = 0;
  slot_4 = 0;
  frame_ptr = (int *)CONCAT22(seg_ss,&tmp_var_1);
  val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  slot_29 = *(uint8_t *)(uintptr_t)(idx + 2) - 1;
  slot_1 = *(uint8_t *)(uintptr_t)(idx + 3) - 1;
  slot_2 = *(uint8_t *)(uintptr_t)(idx + 4) - 1;
  slot_8 = (uint16_t)(uintptr_t)(*(char *)(uintptr_t)(idx + 5) == '\x02');
  flag = *(char *)(uintptr_t)(idx + 5) == '\x03';
  if (flag) {
    slot_8 = 1;
  }
  slot_9 = (uint16_t)(uintptr_t)flag;
  str_ptr = (tbc_fn_t *)(uintptr_t)*(uint32_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(slot_29 * 0xc + slot_1 +
                                                     (int)*(uint32_t *)(uintptr_t)(0x1b8c) + 4) * 0xe +
                                     slot_2 + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4) * 10 +
                     (int)*(uint32_t *)(uintptr_t)(0x1b94) + 4);
  slot[0] = (tbc_fn_t *)(uintptr_t)((uint32_t)(uintptr_t)str_ptr >> 0x10);
  frame_ptr_2 = (tbc_fn_t *)(uintptr_t)(str_ptr);
  if (1 < slot_29) {
    if (slot_29 == 2) {
      *(int *)(uintptr_t)(0x1e) = slot_2;
    }
    else {
      *(int *)(uintptr_t)(0x1e) = (*(uint8_t *)(uintptr_t)(idx + 2) - 3) * 8 + slot_2 + -6;
    }
  }
  do {
    tmp_var = 0x30;
    slot_15 = 0;
    slot_14 = 0;
    slot_13 = 0;
    slot_12 = 0;
    slot_11 = 0;
    slot_10 = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffdf;
    (*frame_ptr_2)();
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
    if (slot_3 != -1) {
      slot_3 = slot_3 + 1;
    }
    if (tmp_var != 0x30) {
      if (slot_4 != -1) {
        slot_4 = slot_4 + 1;
      }
      slot_5 = tmp_var;
      slot_21 = slot_15;
      slot_20 = slot_14;
      slot_19 = slot_13;
      slot_18 = slot_12;
      slot_17 = slot_11;
      slot_16 = slot_10;
    }
  } while (((slot_8 != 0) && (*(int *)(uintptr_t)(0x20) == 0)) && ((slot_9 == 0 || (tmp_var == 0x30))));
  tmp_var_3 = 0x316;
  frame_ptr_1 = (int *)CONCAT22(seg_ss,&tmp_var_2);
  word_ptr = (uint8_t *)(uintptr_t)(frame_ptr_1);
  frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_7);
  int_ptr = frame_ptr_1;
  *word_ptr = 2;
  frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_6);
  int_ptr_1 = frame_ptr_1;
  *int_ptr = slot_3;
  frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_28);
  word_ptr = (uint8_t *)(uintptr_t)(frame_ptr_1);
  *int_ptr_1 = slot_4;
  if (slot_4 == 0) {
    frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_27);
    word_ptr_1 = frame_ptr_1;
    *word_ptr = 0x30;
    frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_25);
    word_ptr_2 = frame_ptr_1;
    *word_ptr_1 = slot_15;
    slot_26 = slot_14;
    frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_23);
    *word_ptr_2 = slot_13;
    slot_24 = slot_12;
    *frame_ptr_1 = slot_11;
    slot_22 = slot_10;
  }
  else {
    frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_27);
    word_ptr_1 = frame_ptr_1;
    *word_ptr = (uint8_t)slot_5;
    frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_25);
    word_ptr_2 = frame_ptr_1;
    *word_ptr_1 = slot_21;
    slot_26 = slot_20;
    frame_ptr_1 = (int *)CONCAT22(seg_ss,&slot_23);
    *word_ptr_2 = slot_19;
    slot_24 = slot_18;
    *frame_ptr_1 = slot_17;
    slot_22 = slot_16;
  }
  if ((*(int *)(uintptr_t)(0x20) == 1) &&
     (tbc_call((const void *)diag_exec_recv_impl, (int *)(uintptr_t)(frame_ptr),(int)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10)), *frame_ptr != 0x616)) {
    tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_3,seg_ss);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef2b7 @ e000:f2b7 (phys 0xEF2B7, 0xEF2B7..0xEF3E9, 306 B) */
void diag_mon_monitor_dispatch_ef2b7(uint32_t arg0)
{
    uint8_t flag = 0;
    uint32_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_2 = 0;
    int tmp_var_2 = 0;
    char slot = 0;
    uint16_t tmp_var_1 = 0;
    uint8_t slot_1 = 0;
    uint8_t tmp_var [57] = {0};
    (void)arg0;
    (void)flag;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_2;
    (void)tmp_var_2;
    (void)slot;
    (void)tmp_var_1;
    (void)slot_1;
    (void)tmp_var;
  tmp_var_1 = 0x2fc;
  slot_1 = 1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  val = *(uint32_t *)(uintptr_t)(0x1b9c);
  flag = *(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((*(uint8_t *)(uintptr_t)(idx + 3) - 1) * 0xc + (uint16_t)*(uint8_t *)(uintptr_t)(idx + 4) +
                                    (int)*(uint32_t *)(uintptr_t)(0x1b8c) + 3) * 0xe +
                    (uint16_t)*(uint8_t *)(uintptr_t)(idx + 5) + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 3);
  for (slot_2 = 0; slot_2 < 6; slot_2 = slot_2 + 1) {
    if (*(char *)(uintptr_t)(slot_2 + (int)(uintptr_t)val + (uint16_t)(uintptr_t)flag * 6) != '\0') {
      tbc_call((const void *)ex_menu_plot_ea613, tmp_var,seg_ss);
      tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
      tbc_call((const void *)diag_exec_recv_impl, &tmp_var_2,seg_ss);
      if ((tmp_var_2 != 0x2fc) || (slot != '\x03')) {
        tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
      }
    }
  }
  slot_1 = 2;
  tmp_var[0] = 0;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, &tmp_var_2,seg_ss);
  if ((tmp_var_2 != 0x2fc) || (slot != '\x03')) {
    tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return;
}

/** @brief diag_mon_monitor_dispatch_ef3ea @ e000:f3ea (phys 0xEF3EA, 0xEF3EA..0xEF3F7, 14 B) */
void diag_mon_monitor_dispatch_ef3ea(void)
{
    uint8_t * word_ptr = 0;
    int * int_ptr = 0;
    int * int_ptr_1 = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    int * int_ptr_2 = 0;
    int idx = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int * frame_ptr_3 = 0;
    int * frame_ptr_2 = 0;
    uint16_t slot_10 = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t tmp_var_1 = 0;
    uint8_t slot_6 = 0;
    uint8_t slot_5 = 0;
    uint8_t *tmp_var = 0;
    uint16_t slot_4 = 0;
    uint8_t *frame_buf_1 = 0;
    uint16_t slot_3 = 0;
    uint8_t *frame_buf = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    uint16_t slot_13 = 0;
    uint16_t slot_12 = 0;
    uint16_t slot_11 = 0;
    int * frame_ptr_1 = 0;
    int * frame_ptr = 0;
    (void)word_ptr;
    (void)int_ptr;
    (void)int_ptr_1;
    (void)val;
    (void)val_1;
    (void)int_ptr_2;
    (void)idx;
    (void)val_2;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_ptr_3;
    (void)frame_ptr_2;
    (void)slot_10;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)tmp_var_1;
    (void)slot_6;
    (void)slot_5;
    (void)tmp_var;
    (void)slot_4;
    (void)frame_buf_1;
    (void)slot_3;
    (void)frame_buf;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_13;
    (void)slot_12;
    (void)slot_11;
    (void)frame_ptr_1;
    (void)frame_ptr;
  tmp_var_1 = 0x816;
  slot_6 = 1;
  slot_7 = 0;
  while (val_2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        idx = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(slot_7 * 0xc + idx) != 0 || *(int *)(uintptr_t)(slot_7 * 0xc + idx + 2) != 0) {
    slot_5 = 0x42;
    tbc_call((const void *)ex_menu_plot_ea613, tmp_var,seg_ss);
    tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
    tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
    slot_5 = 0x48;
    tmp_var[0] = 1;
    tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
    tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
    slot_5 = 0x44;
    tmp_var = (uint8_t  *)(uintptr_t)(0x1);
    slot_4 = 0;
    frame_buf_1 = (uint8_t  *)(uintptr_t)(0x0);
    slot_3 = 0;
    frame_buf = (uint8_t  *)(uintptr_t)(0x0);
    slot_2 = 0xffff;
    slot_1 = 0xf;
    slot = 0;
    slot_13 = 0;
    slot_12 = 0;
    slot_11 = 0;
    tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
    tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
    for (slot_8 = 0; slot_8 < 8; slot_8 = slot_8 + 1) {
      val = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + slot_7 * 0xc + slot_8 + 4);
      if (val != 0) {
        slot_5 = 0x41;
        tbc_call((const void *)ex_menu_plot_ea613, tmp_var + 1,seg_ss);
        tmp_var[0] = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) + val * 0xe + 0xc);
        tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
        tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
        for (slot_9 = 0; slot_9 < 8; slot_9 = slot_9 + 1) {
          val_1 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) + val * 0xe + slot_9 + 4);
          if (val_1 != 0) {
            slot_5 = 0x52;
            tbc_call((const void *)ex_menu_plot_ea613, tmp_var + 1,seg_ss);
            tmp_var[0] = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b94) + val_1 * 10 + 8);
            tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
            tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
            if (slot_7 < 2) {
              int_ptr_2 = (int *)(uintptr_t)(val_1 * 0xe + 0x182);
            }
            else {
              if (slot_7 == 2) {
                slot_10 = slot_9;
              }
              else {
                slot_10 = ((slot_7 - 2) * 8 + slot_9) - 6;
              }
              int_ptr_2 = (int *)(uintptr_t)((slot_10 * 8 + slot_8) * 0xe + 0x6fa);
            }
            frame_ptr_1 = (int *)CONCAT22(seg_ds,int_ptr_2);
            if (*frame_ptr_1 != -1) {
              slot_5 = 0x46;
              frame_ptr = (int *)CONCAT22(seg_ss,tmp_var);
              word_ptr = (uint8_t *)(uintptr_t)(frame_ptr);
              frame_ptr = (int *)CONCAT22(seg_ss,tmp_var + 1);
              int_ptr = frame_ptr;
              *word_ptr = (char)*frame_ptr_1;
              frame_ptr = (int *)CONCAT22(seg_ss,frame_buf_1 + 1);
              int_ptr_1 = frame_ptr;
              *int_ptr = int_ptr_2[1];
              frame_ptr = (int *)CONCAT22(seg_ss,frame_buf + 1);
              *int_ptr_1 = int_ptr_2[3];
              *frame_ptr = int_ptr_2[5];
              tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
              tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
            }
          }
        }
      }
    }
    slot_7 = slot_7 + 1;
  }
  slot_6 = 2;
  slot_5 = 0;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef3f8 @ e9d7:5688 (phys 0xEF3F8, 0xEF3F8..0xEF6A6, 686 B) */
void diag_mon_monitor_dispatch_ef3f8(void)
{
    int * int_ptr = 0;
    uint8_t * word_ptr = 0;
    uint16_t * word_ptr_1 = 0;
    uint16_t val = 0;
    int saved_bp = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)int_ptr;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)val;
    (void)saved_bp;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)val_2;
    (void)seg_ss;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)(saved_bp + -0x22) = 0;
  while (idx_1 = *(int *)(uintptr_t)(saved_bp + -0x22) * 0xc,
        val_2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        idx = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(idx_1 + idx) != 0 || *(int *)(uintptr_t)(idx_1 + idx + 2) != 0) {
    *(uint8_t *)(uintptr_t)(saved_bp + -0x1d) = 0x42;
    tbc_call((const void *)ex_menu_plot_ea613, saved_bp + -0x1c,seg_ss);
    tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x20,seg_ss);
    tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
    *(uint8_t *)(uintptr_t)(saved_bp + -0x1d) = 0x48;
    *(uint8_t *)(uintptr_t)(saved_bp + -0x1c) = 1;
    tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x20,seg_ss);
    tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
    *(uint8_t *)(uintptr_t)(saved_bp + -0x1d) = 0x44;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x1c) = 1;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x1a) = 0;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x18) = 0;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x16) = 0;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x14) = 0;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x12) = 0xffff;
    *(uint16_t *)(uintptr_t)(saved_bp + -0x10) = 0xf;
    *(uint16_t *)(uintptr_t)(saved_bp + -0xe) = 0;
    *(uint16_t *)(uintptr_t)(saved_bp + -0xc) = 0;
    *(uint16_t *)(uintptr_t)(saved_bp + -10) = 0;
    *(uint16_t *)(uintptr_t)(saved_bp + -8) = 0;
    tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x20,seg_ss);
    tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
    *(uint16_t *)(uintptr_t)(saved_bp + -0x24) = 0;
    while (*(uint16_t *)(uintptr_t)(saved_bp + -0x24) < 8) {
      val = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) +
                              *(int *)(uintptr_t)(saved_bp + -0x22) * 0xc + *(int *)(uintptr_t)(saved_bp + -0x24) + 4);
      *(uint16_t *)(uintptr_t)(saved_bp + -0x28) = val;
      if (val != 0) {
        *(uint8_t *)(uintptr_t)(saved_bp + -0x1d) = 0x41;
        tbc_call((const void *)ex_menu_plot_ea613, saved_bp + -0x1b,seg_ss);
        *(uint8_t *)(uintptr_t)(saved_bp + -0x1c) =
             *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) + *(int *)(uintptr_t)(saved_bp + -0x28) * 0xe + 0xc);
        tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x20,seg_ss);
        tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
        *(uint16_t *)(uintptr_t)(saved_bp + -0x26) = 0;
        while (*(uint16_t *)(uintptr_t)(saved_bp + -0x26) < 8) {
          val = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) +
                                  *(int *)(uintptr_t)(saved_bp + -0x28) * 0xe + *(int *)(uintptr_t)(saved_bp + -0x26) + 4)
          ;
          *(uint16_t *)(uintptr_t)(saved_bp + -0x2a) = val;
          if (val != 0) {
            *(uint8_t *)(uintptr_t)(saved_bp + -0x1d) = 0x52;
            tbc_call((const void *)ex_menu_plot_ea613, saved_bp + -0x1b,seg_ss);
            *(uint8_t *)(uintptr_t)(saved_bp + -0x1c) =
                 *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b94) + *(int *)(uintptr_t)(saved_bp + -0x2a) * 10 + 8);
            tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x20,seg_ss);
            tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
            if (*(uint16_t *)(uintptr_t)(saved_bp + -0x22) < 2) {
              *(int *)(uintptr_t)(saved_bp + -0x34) = *(int *)(uintptr_t)(saved_bp + -0x2a) * 0xe + 0x182;
              *(uint16_t *)(uintptr_t)(saved_bp + -0x32) = seg_ds;
            }
            else {
              if (*(int *)(uintptr_t)(saved_bp + -0x22) == 2) {
                *(uint16_t *)(uintptr_t)(saved_bp + -0x2c) = *(uint16_t *)(uintptr_t)(saved_bp + -0x26);
              }
              else {
                *(int *)(uintptr_t)(saved_bp + -0x2c) =
                     (*(int *)(uintptr_t)(saved_bp + -0x22) + -2) * 8 + *(int *)(uintptr_t)(saved_bp + -0x26) + -6;
              }
              *(int *)(uintptr_t)(saved_bp + -0x34) =
                   (*(int *)(uintptr_t)(saved_bp + -0x2c) * 8 + *(int *)(uintptr_t)(saved_bp + -0x24)) * 0xe + 0x6fa;
              *(uint16_t *)(uintptr_t)(saved_bp + -0x32) = seg_ds;
            }
            int_ptr = (int *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x34);
            if (*int_ptr != -1) {
              *(uint8_t *)(uintptr_t)(saved_bp + -0x1d) = 0x46;
              *(int *)(uintptr_t)(saved_bp + -0x30) = saved_bp + -0x1c;
              *(uint16_t *)(uintptr_t)(saved_bp + -0x2e) = seg_ss;
              word_ptr = (uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x30);
              *(int *)(uintptr_t)(saved_bp + -0x30) = *(int *)(uintptr_t)(saved_bp + -0x30) + 1;
              *word_ptr = (char)*int_ptr;
              word_ptr_1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x30);
              *(int *)(uintptr_t)(saved_bp + -0x30) = *(int *)(uintptr_t)(saved_bp + -0x30) + 4;
              val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x34) >> 0x10);
              idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0x34);
              val_2 = *(uint16_t *)(uintptr_t)(idx + 4);
              *word_ptr_1 = *(uint16_t *)(uintptr_t)(idx + 2);
              ((uint16_t *)(uintptr_t)(word_ptr_1))[1] = val_2;
              word_ptr_1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x30);
              *(int *)(uintptr_t)(saved_bp + -0x30) = *(int *)(uintptr_t)(saved_bp + -0x30) + 4;
              val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x34) >> 0x10);
              idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0x34);
              val_2 = *(uint16_t *)(uintptr_t)(idx + 8);
              *word_ptr_1 = *(uint16_t *)(uintptr_t)(idx + 6);
              ((uint16_t *)(uintptr_t)(word_ptr_1))[1] = val_2;
              word_ptr_1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x30);
              *(int *)(uintptr_t)(saved_bp + -0x30) = *(int *)(uintptr_t)(saved_bp + -0x30) + 4;
              val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x34) >> 0x10);
              idx = (int)*(uint32_t *)(uintptr_t)(saved_bp + -0x34);
              val_2 = *(uint16_t *)(uintptr_t)(idx + 0xc);
              *word_ptr_1 = *(uint16_t *)(uintptr_t)(idx + 10);
              ((uint16_t *)(uintptr_t)(word_ptr_1))[1] = val_2;
              tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x20,seg_ss);
              tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
            }
          }
          *(int *)(uintptr_t)(saved_bp + -0x26) = *(int *)(uintptr_t)(saved_bp + -0x26) + 1;
        }
      }
      *(int *)(uintptr_t)(saved_bp + -0x24) = *(int *)(uintptr_t)(saved_bp + -0x24) + 1;
    }
    *(int *)(uintptr_t)(saved_bp + -0x22) = *(int *)(uintptr_t)(saved_bp + -0x22) + 1;
  }
  *(uint8_t *)(uintptr_t)(saved_bp + -0x1e) = 2;
  *(uint8_t *)(uintptr_t)(saved_bp + -0x1d) = 0;
  tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x20,seg_ss);
  tbc_call((const void *)diag_mon_monitor_dispatch_ef6a7);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef6a7 @ e000:f6a7 (phys 0xEF6A7, 0xEF6A7..0xEF6CD, 39 B) */
void diag_mon_monitor_dispatch_ef6a7(void)
{
    uint16_t seg_ss = 0;
    int tmp_var = 0;
    char slot = 0;
    (void)seg_ss;
    (void)tmp_var;
    (void)slot;
  tbc_call((const void *)diag_exec_recv_impl, &tmp_var,seg_ss);
  if ((tmp_var != 0x816) || (slot != '\x03')) {
    tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return;
}

/** @brief diag_exerciser_enter_impl @ e000:f6ce (phys 0xEF6CE, 0xEF6CE..0xEF6F1, 36 B) */
void diag_exerciser_enter_impl(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var = 0;
    uint8_t slot = 0;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot;
  tmp_var = 0x316;
  slot = 1;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
  *(uint16_t *)(uintptr_t)(0x1c) = 2;
  return;
}

/** @brief diag_mon_monitor_dispatch_ef6f2 @ e000:f6f2 (phys 0xEF6F2, 0xEF6F2..0xEF772, 129 B) */
void diag_mon_monitor_dispatch_ef6f2(void)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t frame_buf [34] = {0};
    uint16_t slot = 0;
    (void)val;
    (void)seg_ss;
    (void)seg_ds;
    (void)frame_buf;
    (void)slot;
  val = tbc_call((const void *)exec_ipc_upper_transport_e62b0);
  frame_buf[0] = *(uint16_t *)(uintptr_t)(0x24);
  frame_buf[1] = *(uint16_t *)(uintptr_t)(0x26);
  for (slot = 2; slot < 0x22; slot = slot + 1) {
    frame_buf[slot] = *(uint16_t *)(uintptr_t)(slot * 2 + 0x24);
  }
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b78) = 0x5555;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 2) = 0xaaaa;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 4) = 0x1234;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 6) = 0xbcde;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0;
  tbc_call((const void *)oper_boot_startup_c5c19, 0xe609,val,0xbeef,0x316,1);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef773 @ e000:f773 (phys 0xEF773, 0xEF773..0xEF7DE, 108 B) */
void diag_mon_monitor_dispatch_ef773(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    uint16_t tmp_var = 0;
    uint8_t frame_buf [40] = {0};
    (void)seg_ss;
    (void)seg_ds;
    (void)slot;
    (void)tmp_var;
    (void)frame_buf;
  tmp_var = 0x2fd;
  if (*(int *)(uintptr_t)(0x24) == 0) {
    frame_buf[0] = 0x4e;
  }
  else {
    frame_buf[0] = 0x59;
  }
  if (*(int *)(uintptr_t)(0x26) == 0) {
    frame_buf[1] = 0x4e;
  }
  else {
    frame_buf[1] = 0x59;
  }
  for (slot = 2; slot < 0x22; slot = slot + 1) {
    if (*(int *)(uintptr_t)(slot * 2 + 0x24) == 1) {
      frame_buf[slot] = 0x59;
    }
    else {
      frame_buf[slot] = 0x4e;
    }
  }
  tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef7df @ e000:f7df (phys 0xEF7DF, 0xEF7DF..0xEF818, 58 B) */
void diag_mon_monitor_dispatch_ef7df(uint32_t arg0)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)idx;
    (void)val;
    (void)slot;
  for (slot = 0; idx = (int)(uintptr_t)arg0, val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10),
      slot < 0x20; slot = slot + 1) {
    *(uint16_t *)(uintptr_t)(idx + slot * 2 + 2) = ~*(uint16_t *)(uintptr_t)(idx + slot * 2 + 2);
  }
  tbc_call((const void *)diag_exec_send_impl, idx,val);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef819 @ e000:f819 (phys 0xEF819, 0xEF819..0xEF90B, 243 B) */
void diag_mon_monitor_dispatch_ef819(uint32_t arg0)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t * word_ptr_1 = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    bool flag = 0;
    uint8_t val_2 = 0;
    uint16_t slot_1 = 0;
    int slot = 0;
    uint16_t * frame_ptr = 0;
    uint8_t tmp_var [2] = {0};
    uint16_t frame_buf [11] = {0};
    (void)arg0;
    (void)word_ptr;
    (void)val;
    (void)word_ptr_1;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)flag;
    (void)val_2;
    (void)slot_1;
    (void)slot;
    (void)frame_ptr;
    (void)tmp_var;
    (void)frame_buf;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  idx = (int)(uintptr_t)arg0;
  slot_1 = *(uint16_t *)(uintptr_t)(idx + 0xc);
  slot = *(int *)(uintptr_t)(idx + 0xe);
  word_ptr = (uint16_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(idx + 0x10);
  if (*(int *)(uintptr_t)(idx + 4) == 1) {
    word_ptr_1 = word_ptr;
    for (frame_ptr = (uint16_t *)(uintptr_t)(0x0); frame_ptr < word_ptr;
        frame_ptr = (uint16_t *)(uintptr_t)((int)(uintptr_t)frame_ptr + 1)) {
      if (*(int *)(uintptr_t)(idx + 8) == 1) {
        tbc_call((const void *)ex_menu_plot_ea40a, slot_1,slot);
        *(uint8_t *)(uintptr_t)((int)(uintptr_t)frame_buf + (int)(uintptr_t)frame_ptr) = *(uint8_t *)(uintptr_t)(word_ptr_1);
        flag = 0xfffe < slot_1;
        slot_1 = slot_1 + 1;
      }
      else {
        tbc_call((const void *)ex_menu_plot_ea40a, slot_1,slot);
        frame_buf[(int)(uintptr_t)frame_ptr] = *word_ptr_1;
        flag = 0xfffd < slot_1;
        slot_1 = slot_1 + 2;
      }
      slot = slot + (uint16_t)(uintptr_t)flag;
    }
  }
  else {
    word_ptr_1 = word_ptr;
    for (frame_ptr = (uint16_t *)(uintptr_t)(0x0); frame_ptr < word_ptr;
        frame_ptr = (uint16_t *)(uintptr_t)((int)(uintptr_t)frame_ptr + 1)) {
      if (*(int *)(uintptr_t)(idx + 8) == 1) {
        val_2 = *(uint8_t *)(uintptr_t)(idx + 0x14);
        tbc_call((const void *)ex_menu_plot_ea40a, slot_1,slot);
        *(uint8_t *)(uintptr_t)(word_ptr_1) = val_2;
        flag = 0xfffe < slot_1;
        slot_1 = slot_1 + 1;
      }
      else {
        val = *(uint16_t *)(uintptr_t)(idx + 0x14);
        tbc_call((const void *)ex_menu_plot_ea40a, slot_1,slot);
        *word_ptr_1 = val;
        flag = 0xfffd < slot_1;
        slot_1 = slot_1 + 2;
      }
      slot = slot + (uint16_t)(uintptr_t)flag;
    }
  }
  tbc_call((const void *)diag_exec_send_impl, tmp_var,seg_ss);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef90c @ e000:f90c (phys 0xEF90C, 0xEF90C..0xEF95B, 80 B) */
void diag_mon_monitor_dispatch_ef90c(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var = 0;
    uint16_t slot = 0;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot;
  *(uint16_t *)(uintptr_t)(0x1a) = 0;
  slot = (uint16_t)(uintptr_t)((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0x80) == 0);
  tmp_var = 0x6fd;
  tbc_call((const void *)ex_menu_plot_ead41, 0x80);
  tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef95c @ e000:f95c (phys 0xEF95C, 0xEF95C..0xEF99C, 65 B) */
void diag_mon_monitor_dispatch_ef95c(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var = 0;
    uint16_t slot = 0;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot;
  slot = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0x1a) != 0);
  tmp_var = 0x7fd;
  tbc_call((const void *)diag_mask_irq_upper, 0x80);
  tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef99d @ e000:f99d (phys 0xEF99D, 0xEF99D..0xEF9AC, 16 B) */
void diag_mon_monitor_dispatch_ef99d(void)
{
  tbc_call((const void *)diag_mon_monitor_dispatch_efb25);
  tbc_call((const void *)diag_mon_monitor_dispatch_ef9d6);
  return;
}

/** @brief diag_extended_enter_impl @ e000:f9ad (phys 0xEF9AD, 0xEF9AD..0xEF9D5, 40 B) */
void diag_extended_enter_impl(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var = 0;
    uint8_t slot = 0;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot;
  *(uint16_t *)(uintptr_t)(0x1c) = 1;
  tmp_var = 0x313;
  slot = 0x27;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
  tbc_call((const void *)diag_mon_monitor_dispatch_efc8e);
  return;
}

/** @brief diag_mon_monitor_dispatch_ef9d6 @ e000:f9d6 (phys 0xEF9D6, 0xEF9D6..0xEFB24, 335 B) */
void diag_mon_monitor_dispatch_ef9d6(void)
{
    char ch = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    uint16_t tmp_var = 0;
    uint8_t slot_9 = 0;
    char slot_2 = 0;
    char slot_1 = 0;
    char slot = 0;
    uint8_t slot_8 = 0;
    (void)ch;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)tmp_var;
    (void)slot_9;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
    (void)slot_8;
  tmp_var = 0x313;
  slot_9 = 1;
  slot_2 = 0;
  slot_1 = 0;
  slot = 0;
  slot_8 = 0x30;
  slot_4 = 0;
  do {
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b8c);
    if (*(int *)(uintptr_t)(idx + slot_4 * 0xc) == 0 && *(int *)(uintptr_t)(idx + slot_4 * 0xc + 2) == 0) {
      tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
      return;
    }
    for (slot_5 = 0; slot_5 < 8; slot_5 = slot_5 + 1) {
      for (slot_6 = 0; slot_6 < 8; slot_6 = slot_6 + 1) {
        val = (uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) +
                                                slot_4 * 0xc + slot_5 + 4) * 0xe + slot_6 +
                                (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4);
        ch = *(char *)(uintptr_t)(val * 10 + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 8);
        if (slot_4 < 2) {
          slot_7 = *(uint16_t *)(uintptr_t)(val * 0xe + 0x182);
        }
        else {
          if (slot_4 == 2) {
            slot_3 = slot_6;
          }
          else {
            slot_3 = ((slot_4 - 2) * 8 + slot_6) - 6;
          }
          slot_7 = *(uint16_t *)(uintptr_t)((slot_3 * 8 + slot_5) * 0xe + 0x6fa);
        }
        if (((ch == '\x01') || (ch == '4')) &&
           (((0x30 < slot_7 && (slot_7 < 0x3a)) || ((0x40 < slot_7 && (slot_7 < 0x47))))
           )) {
          slot_2 = (char)slot_4 + '\x01';
          slot_1 = (char)slot_5 + '\x01';
          slot = (char)slot_6 + '\x01';
          slot_8 = (uint8_t)slot_7;
          tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
          return;
        }
      }
    }
    slot_4 = slot_4 + 1;
  } while( true );
}

/** @brief diag_mon_monitor_dispatch_efb25 @ e000:fb25 (phys 0xEFB25, 0xEFB25..0xEFC8D, 361 B) */
void diag_mon_monitor_dispatch_efb25(void)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t * word_ptr_1 = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint16_t * frame_ptr_1 = 0;
    int slot = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t * frame_ptr = 0;
    (void)word_ptr;
    (void)val;
    (void)word_ptr_1;
    (void)idx;
    (void)idx_1;
    (void)val_1;
    (void)seg_ds;
    (void)frame_ptr_1;
    (void)slot;
    (void)slot_2;
    (void)slot_1;
    (void)frame_ptr;
  slot_1 = 0;
  while (val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        idx = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(idx + slot_1 * 0xc) != 0 || *(int *)(uintptr_t)(idx + slot_1 * 0xc + 2) != 0) {
    for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
      for (slot = 0; slot < 8; slot = slot + 1) {
        if (1 < slot_1) {
          if (slot_1 == 2) {
            *(int *)(uintptr_t)(0x1e) = slot;
          }
          else {
            *(int *)(uintptr_t)(0x1e) = (slot_1 + -2) * 8 + slot + -6;
          }
        }
        val = (uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) +
                                                slot_1 * 0xc + slot_2 + 4) * 0xe + slot +
                                (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4);
        idx = val * 10;
        if ((*(char *)(uintptr_t)(idx + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 8) == '4') &&
           (val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b94) >> 0x10),
           idx_1 = (int)*(uint32_t *)(uintptr_t)(0x1b94),
           *(int *)(uintptr_t)(idx + idx_1 + 4) != 0 || *(int *)(uintptr_t)(idx + idx_1 + 6) != 0)) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffdf;
          word_ptr = (uint16_t *)(uintptr_t)(idx + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 4);
          (*(tbc_fn_t *)(uintptr_t)*word_ptr)();
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
          if (slot_1 < 2) {
            word_ptr_1 = (uint16_t *)(uintptr_t)(val * 0xe + 0x182);
          }
          else {
            word_ptr_1 = (uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0x1e) * 8 + slot_2) * 0xe + 0x6fa);
          }
          frame_ptr = (uint16_t *)CONCAT22(seg_ds,word_ptr_1);
          *frame_ptr = 0x30;
          word_ptr_1[1] = 0;
          word_ptr_1[2] = 0;
          word_ptr_1[3] = 0;
          word_ptr_1[4] = 0;
          word_ptr_1[5] = 0;
          word_ptr_1[6] = 0;
        }
      }
    }
    slot_1 = slot_1 + 1;
  }
  return;
}

/** @brief diag_mon_monitor_dispatch_efc8e @ e000:fc8e (phys 0xEFC8E, 0xEFC8E..0xEFDAB, 286 B) */
void diag_mon_monitor_dispatch_efc8e(void)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint16_t seg_cs = 0;
    uint16_t seg_ds = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_9 = 0;
    uint16_t slot_8 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    int slot = 0;
    int slot_2 = 0;
    int slot_1 = 0;
    uint16_t slot_10 = 0;
    (void)word_ptr;
    (void)idx;
    (void)idx_1;
    (void)val;
    (void)seg_cs;
    (void)seg_ds;
    (void)tmp_var;
    (void)slot_9;
    (void)slot_8;
    (void)slot_7;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_3;
    (void)slot;
    (void)slot_2;
    (void)slot_1;
    (void)slot_10;
  slot_1 = 0;
  while (val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        idx = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(idx + slot_1 * 0xc) != 0 || *(int *)(uintptr_t)(idx + slot_1 * 0xc + 2) != 0) {
    for (slot_2 = 0; slot_2 < 8; slot_2 = slot_2 + 1) {
      for (slot = 0; slot < 8; slot = slot + 1) {
        slot_10 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + slot_1 * 0xc + slot_2 + 4);
        slot_3 = (uint16_t)*(uint8_t *)(uintptr_t)(slot_10 * 0xe + slot + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4);
        idx = slot_3 * 10;
        if ((*(char *)(uintptr_t)(idx + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 8) == '\x01') &&
           (val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b94) >> 0x10),
           idx_1 = (int)*(uint32_t *)(uintptr_t)(0x1b94),
           *(int *)(uintptr_t)(idx + idx_1 + 4) != 0 || *(int *)(uintptr_t)(idx + idx_1 + 6) != 0)) {
          tmp_var = 0x30;
          slot_9 = 0;
          slot_8 = 0;
          slot_7 = 0;
          slot_6 = 0;
          slot_5 = 0;
          slot_4 = 0;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffdf;
          word_ptr = (uint16_t *)(uintptr_t)(idx + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 4);
          (*(tbc_fn_t *)(uintptr_t)*word_ptr)(seg_cs,&tmp_var);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
          idx = slot_3 * 0xe;
          *(uint16_t *)(uintptr_t)(idx + 0x182) = tmp_var;
          *(uint16_t *)(uintptr_t)(idx + 0x184) = slot_9;
          *(uint16_t *)(uintptr_t)(idx + 0x186) = slot_8;
          *(uint16_t *)(uintptr_t)(idx + 0x188) = slot_7;
          *(uint16_t *)(uintptr_t)(idx + 0x18a) = slot_6;
          *(uint16_t *)(uintptr_t)(idx + 0x18c) = slot_5;
          *(uint16_t *)(uintptr_t)(idx + 0x18e) = slot_4;
        }
        if (*(int *)(uintptr_t)(0x20) == 1) {
          seg_cs = 0xeee5;
          tbc_call((const void *)diag_exec_cmd_dispatch_impl);
        }
      }
    }
    slot_1 = slot_1 + 1;
  }
  return;
}

/** @brief run_power_on_self_test_impl @ e000:fdac (phys 0xEFDAC, 0xEFDAC..0xEFE52, 167 B) */
void run_power_on_self_test_impl(void)
{
    uint16_t * word_ptr = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    int slot = 0;
    (void)word_ptr;
    (void)idx;
    (void)val;
    (void)seg_ds;
    (void)slot;
  slot = 0;
  while (val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b84) >> 0x10),
        idx = (int)*(uint32_t *)(uintptr_t)(0x1b84),
        *(int *)(uintptr_t)(idx + slot * 6 + 2) != 0 || *(int *)(uintptr_t)(idx + slot * 6 + 4) != 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) =
         ~(*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b84) + slot * 6) + 0x20U);
    word_ptr = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b84) + slot * 6 + 2);
    (*(tbc_fn_t *)(uintptr_t)*word_ptr)();
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) =
         ~*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b84) + slot * 6);
    slot = slot + 1;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
  return;
}

/** @brief diag_mon_monitor_dispatch_efe53 @ e000:fe53 (phys 0xEFE53, 0xEFE53..0xEFF48, 246 B) */
void diag_mon_monitor_dispatch_efe53(void)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int tmp_var [38] = {0};
    int * frame_ptr_1 = 0;
    uint16_t tmp_var_1 [4] = {0};
    int * frame_ptr = 0;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
    (void)frame_ptr_1;
    (void)tmp_var_1;
    (void)frame_ptr;
  frame_ptr = (int *)CONCAT22(seg_ss,tmp_var);
  if (*(int *)(uintptr_t)(0x22) != 0) {
    tmp_var_1[0] = 0x4fd;
    tbc_call((const void *)diag_exec_send_impl, tmp_var_1,seg_ss);
    tbc_call((const void *)diag_exec_recv_impl, (int *)(uintptr_t)(frame_ptr),(int)(uintptr_t)((uint32_t)(uintptr_t)frame_ptr >> 0x10));
    if (*frame_ptr != 0x5fd) {
      tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
    }
    tbc_call((const void *)diag_mask_irq_upper, 4);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    val = *(uint16_t *)(uintptr_t)(idx + 0xc2);
    *(uint16_t *)(uintptr_t)(0x0) = *(uint16_t *)(uintptr_t)(idx + 0xc0);
    *(uint16_t *)(uintptr_t)(0x2) = val;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    val = *(uint16_t *)(uintptr_t)(idx + 0xc6);
    *(uint16_t *)(uintptr_t)(0x4) = *(uint16_t *)(uintptr_t)(idx + 0xc4);
    *(uint16_t *)(uintptr_t)(0x6) = val;
    *(uint16_t *)(uintptr_t)(0x8) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
    *(uint16_t *)(uintptr_t)(0xa) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    val = *(uint16_t *)(uintptr_t)(idx + 0xd2);
    *(uint16_t *)(uintptr_t)(0xc) = *(uint16_t *)(uintptr_t)(idx + 0xd0);
    *(uint16_t *)(uintptr_t)(0xe) = val;
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    val = *(uint16_t *)(uintptr_t)(idx + 0xd6);
    *(uint16_t *)(uintptr_t)(0x10) = *(uint16_t *)(uintptr_t)(idx + 0xd4);
    *(uint16_t *)(uintptr_t)(0x12) = val;
    *(uint16_t *)(uintptr_t)(0x14) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
    *(uint16_t *)(uintptr_t)(0x16) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  }
  return;
}

/** @brief diag_mon_monitor_dispatch_eff49 @ e000:ff49 (phys 0xEFF49, 0xEFF49..0xF0037, 239 B) */
void diag_mon_monitor_dispatch_eff49(void)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    uint16_t tmp_var [4] = {0};
    (void)val;
    (void)idx;
    (void)val_1;
    (void)seg_ss;
    (void)seg_ds;
    (void)slot;
    (void)tmp_var;
  if (*(int *)(uintptr_t)(0x22) != 0) {
    for (slot = 0; slot < 0xf; slot = slot + 1) {
      tbc_call((const void *)crt_delay_ms_upper, 10);
    }
    val = *(uint16_t *)(uintptr_t)(0x2);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xc0) = *(uint16_t *)(uintptr_t)(0x0);
    *(uint16_t *)(uintptr_t)(idx + 0xc2) = val;
    val = *(uint16_t *)(uintptr_t)(0x6);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xc4) = *(uint16_t *)(uintptr_t)(0x4);
    *(uint16_t *)(uintptr_t)(idx + 0xc6) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = *(uint16_t *)(uintptr_t)(0x8);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = *(uint16_t *)(uintptr_t)(0xa) | 4;
    val = *(uint16_t *)(uintptr_t)(0xe);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xd0) = *(uint16_t *)(uintptr_t)(0xc);
    *(uint16_t *)(uintptr_t)(idx + 0xd2) = val;
    val = *(uint16_t *)(uintptr_t)(0x12);
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(idx + 0xd4) = *(uint16_t *)(uintptr_t)(0x10);
    *(uint16_t *)(uintptr_t)(idx + 0xd6) = val;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = *(uint16_t *)(uintptr_t)(0x14);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = *(uint16_t *)(uintptr_t)(0x16) | 4;
    tbc_call((const void *)ex_menu_plot_ead41, 4);
    tmp_var[0] = 0x1fd;
    tbc_call((const void *)diag_exec_send_impl, tmp_var,seg_ss);
    return;
  }
  tbc_call((const void *)upper_rom_header_stub);
  return;
}

/** @brief diag_mon_monitor_dispatch_f0038 @ f000:0038 (phys 0xF0038, 0xF0038..0xF009E, 103 B) */
uint16_t diag_mon_monitor_dispatch_f0038(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var_1 = 0;
    char slot = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot_4 = 0;
    uint16_t slot_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)val;
    (void)seg_ss;
    (void)tmp_var_1;
    (void)slot;
    (void)tmp_var;
    (void)slot_2;
    (void)slot_1;
    (void)slot_4;
    (void)slot_3;
  tmp_var = 0x1fe;
  slot_2 = arg0;
  slot_1 = arg2;
  slot_4 = arg1;
  slot_3 = arg3;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, &tmp_var_1,seg_ss);
  if ((tmp_var_1 == 0x1fe) && (slot == '\x03')) {
    val = 0;
  }
  else if (tmp_var_1 == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f009f @ f009:000f (phys 0xF009F, 0xF009F..0xF0146, 168 B) */
uint16_t diag_mon_monitor_dispatch_f009f(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,char *arg4)
{
    uint32_t val = 0;
    char * str_ptr = 0;
    char * str_ptr_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    uint8_t slot = 0;
    char * frame_ptr_1 = 0;
    int slot_3 = 0;
    char slot_1 = 0;
    uint16_t slot_7 = 0;
    uint16_t slot_6 = 0;
    int slot_2 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    char frame_buf [62] = {0};
    char * frame_ptr = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)str_ptr;
    (void)str_ptr_1;
    (void)val_1;
    (void)seg_ss;
    (void)slot;
    (void)frame_ptr_1;
    (void)slot_3;
    (void)slot_1;
    (void)slot_7;
    (void)slot_6;
    (void)slot_2;
    (void)slot_5;
    (void)slot_4;
    (void)frame_buf;
    (void)frame_ptr;
  slot_7 = 0x2fe;
  slot_6 = arg1 / 10;
  slot_2 = 0x2b - arg2 / 0x10;
  slot_4 = arg3;
  slot = 0;
  frame_ptr = (char *)CONCAT22(seg_ss,frame_buf);
  do {
    str_ptr_1 = frame_ptr;
    str_ptr = arg4;
    arg4 = (char *)CONCAT22(TBC_HI16(arg4),(char *)(uintptr_t)(arg4) + 1);
    *frame_ptr = *str_ptr;
    slot = slot + 1;
    val = (uint32_t)(uintptr_t)frame_ptr >> 0x10;
    frame_ptr = (char *)CONCAT22((int)(uintptr_t)val,frame_ptr_1 + 1);
  } while (*str_ptr_1 != '\0');
  slot_5 = (uint16_t)(uintptr_t)slot;
  tbc_call((const void *)diag_exec_send_impl, &slot_7,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, &slot_3,seg_ss);
  if ((slot_3 == 0x2fe) && (slot_1 == '\x03')) {
    val_1 = 0;
  }
  else if (slot_3 == 0x616) {
    val_1 = 1;
  }
  else {
    val_1 = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val_1;
}

/** @brief diag_mon_monitor_dispatch_f0147 @ f000:0147 (phys 0xF0147, 0xF0147..0xF01B3, 109 B) */
uint16_t diag_mon_monitor_dispatch_f0147(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3, uint16_t arg4)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var_1 = 0;
    char slot = 0;
    uint16_t tmp_var = 0;
    uint16_t slot_3 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
    (void)arg4;
    (void)val;
    (void)seg_ss;
    (void)tmp_var_1;
    (void)slot;
    (void)tmp_var;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot_5;
    (void)slot_4;
  slot_2 = arg0;
  slot_1 = arg2;
  slot_5 = arg1;
  slot_4 = arg3;
  slot_3 = arg4;
  tmp_var = 0x3fe;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, &tmp_var_1,seg_ss);
  if ((tmp_var_1 == 0x3fe) && (slot == '\x03')) {
    val = 0;
  }
  else if (tmp_var_1 == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f01b4 @ f000:01b4 (phys 0xF01B4, 0xF01B4..0xF0211, 94 B) */
uint16_t diag_mon_monitor_dispatch_f01b4(uint16_t arg0,uint16_t arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var = 0;
    uint16_t slot = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)seg_ss;
    (void)tmp_var;
    (void)slot;
    (void)tmp_var_1;
    (void)slot_2;
    (void)slot_1;
  tmp_var_1 = 0x5fb;
  slot_2 = arg0;
  slot_1 = arg1;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, &tmp_var,seg_ss);
  *arg2 = slot;
  if (tmp_var == 0x5fb) {
    val = 0;
  }
  else if (tmp_var == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f0212 @ f000:0212 (phys 0xF0212, 0xF0212..0xF026F, 94 B) */
uint16_t diag_mon_monitor_dispatch_f0212(uint16_t arg0,uint16_t arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var = 0;
    uint16_t slot = 0;
    uint16_t tmp_var_1 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)seg_ss;
    (void)tmp_var;
    (void)slot;
    (void)tmp_var_1;
    (void)slot_2;
    (void)slot_1;
  tmp_var_1 = 0x3fb;
  slot_2 = arg0;
  slot_1 = arg1;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, &tmp_var,seg_ss);
  *arg2 = slot;
  if (tmp_var == 0x3fb) {
    val = 0;
  }
  else if (tmp_var == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f0270 @ f000:0270 (phys 0xF0270, 0xF0270..0xF02D5, 102 B) */
uint16_t diag_mon_monitor_dispatch_f0270(uint16_t arg0,uint16_t arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var_2 = 0;
    uint8_t slot = 0;
    uint16_t tmp_var_1 = 0;
    uint8_t tmp_var [18] = {0};
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)seg_ss;
    (void)tmp_var_2;
    (void)slot;
    (void)tmp_var_1;
    (void)tmp_var;
  tmp_var_1 = 0x7fb;
  tbc_call((const void *)ex_menu_plot_ea613, tmp_var,seg_ss);
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, &tmp_var_2,seg_ss);
  *arg2 = (uint16_t)(uintptr_t)slot;
  if (tmp_var_2 == 0x7fb) {
    val = 0;
  }
  else if (tmp_var_2 == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f02d6 @ f000:02d6 (phys 0xF02D6, 0xF02D6..0xF031C, 71 B) */
uint16_t diag_mon_monitor_dispatch_f02d6(void)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var [5] = {0};
    (void)val;
    (void)seg_ss;
    (void)tmp_var;
  tmp_var[1] = 0x8fb;
  tbc_call((const void *)diag_exec_send_impl, tmp_var + 1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, tmp_var,seg_ss);
  if (tmp_var[0] == 0x8fb) {
    val = 0;
  }
  else if (tmp_var[0] == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f031d @ f000:031d (phys 0xF031D, 0xF031D..0xF0337, 27 B) */
uint16_t diag_mon_monitor_dispatch_f031d(char *arg0)
{
    uint32_t val = 0;
    char * str_ptr = 0;
    char * str_ptr_1 = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ss = 0;
    char * frame_ptr_1 = 0;
    int tmp_var_2 [27] = {0};
    uint16_t tmp_var_1 = 0;
    char tmp_var [58] = {0};
    char * frame_ptr = 0;
    (void)arg0;
    (void)val;
    (void)str_ptr;
    (void)str_ptr_1;
    (void)val_1;
    (void)seg_ss;
    (void)frame_ptr_1;
    (void)tmp_var_2;
    (void)tmp_var_1;
    (void)tmp_var;
    (void)frame_ptr;
  frame_ptr = (char *)CONCAT22(seg_ss,tmp_var);
  do {
    str_ptr_1 = frame_ptr;
    str_ptr = arg0;
    val = (uint32_t)(uintptr_t)frame_ptr >> 0x10;
    frame_ptr = (char *)CONCAT22((int)(uintptr_t)val,frame_ptr_1 + 1);
    *str_ptr_1 = *arg0;
    arg0 = (char *)CONCAT22(TBC_HI16(arg0),(char *)(uintptr_t)(arg0) + 1);
  } while (*str_ptr != '\0');
  tmp_var_1 = 0x9fb;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, tmp_var_2,seg_ss);
  if (tmp_var_2[0] == 0x9fb) {
    val_1 = 0;
  }
  else if (tmp_var_2[0] == 0x616) {
    val_1 = 1;
  }
  else {
    val_1 = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val_1;
}

/** @brief diag_mon_monitor_dispatch_f0338 @ e903:7308 (phys 0xF0338, 0xF0338..0xF038D, 86 B) */
uint16_t diag_mon_monitor_dispatch_f0338(void)
{
    char * str_ptr = 0;
    uint8_t reg_al = 0;
    uint16_t val = 0;
    uint16_t reg_dx = 0;
    int saved_bp = 0;
    uint8_t * saved_di = 0;
    uint16_t seg_ss = 0;
    (void)str_ptr;
    (void)reg_al;
    (void)val;
    (void)reg_dx;
    (void)saved_bp;
    (void)saved_di;
    (void)seg_ss;
  while( true ) {
    *saved_di = reg_al;
    str_ptr = (char *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 6);
    *(int *)(uintptr_t)(saved_bp + 6) = *(int *)(uintptr_t)(saved_bp + 6) + 1;
    if (*str_ptr == '\0') break;
    reg_dx = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x76) >> 0x10);
    saved_di = (uint8_t *)(uintptr_t)(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + -0x76);
    *(int *)(uintptr_t)(saved_bp + -0x76) = *(int *)(uintptr_t)(saved_bp + -0x76) + 1;
    reg_al = *(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(saved_bp + 6);
  }
  *(uint16_t *)(uintptr_t)(saved_bp + -0x3c) = 0x9fb;
  tbc_call((const void *)diag_exec_send_impl, saved_bp + -0x3c,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, saved_bp + -0x72,seg_ss);
  if (*(int *)(uintptr_t)(saved_bp + -0x72) == 0x9fb) {
    val = 0;
  }
  else if (*(int *)(uintptr_t)(saved_bp + -0x72) == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f038e @ f000:038e (phys 0xF038E, 0xF038E..0xF03DC, 79 B) */
uint16_t diag_mon_monitor_dispatch_f038e(uint16_t arg0)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var [2] = {0};
    uint16_t tmp_var_1 = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)val;
    (void)seg_ss;
    (void)tmp_var;
    (void)tmp_var_1;
    (void)slot;
  tmp_var_1 = 0xcfb;
  slot = arg0;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, tmp_var,seg_ss);
  if (tmp_var[0] == 0xcfb) {
    val = 0;
  }
  else if (tmp_var[0] == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f03dd @ f000:03dd (phys 0xF03DD, 0xF03DD..0xF042D, 81 B) */
uint16_t diag_mon_monitor_dispatch_f03dd(uint8_t arg0)
{
    uint16_t val = 0;
    uint16_t seg_ss = 0;
    int tmp_var [2] = {0};
    uint16_t tmp_var_1 = 0;
    uint8_t slot = 0;
    (void)arg0;
    (void)val;
    (void)seg_ss;
    (void)tmp_var;
    (void)tmp_var_1;
    (void)slot;
  tmp_var_1 = 0xafb;
  slot = arg0;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, tmp_var,seg_ss);
  if (tmp_var[0] == 0xafb) {
    val = 0;
  }
  else if (tmp_var[0] == 0x616) {
    val = 1;
  }
  else {
    val = tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return val;
}

/** @brief diag_mon_monitor_dispatch_f042e @ f000:042e (phys 0xF042E, 0xF042E..0xF045D, 48 B) */
uint16_t diag_mon_monitor_dispatch_f042e(void)
{
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    int tmp_var [5] = {0};
    (void)seg_ss;
    (void)seg_ds;
    (void)tmp_var;
  if (*(int *)(uintptr_t)(0x20) != 0) {
    tbc_call((const void *)diag_exec_recv_impl, tmp_var,seg_ss);
    if (tmp_var[0] == 0x616) {
      return 1;
    }
    tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return 0;
}

/** @brief diag_mon_monitor_dispatch_f045e @ f000:045e (phys 0xF045E, 0xF045E..0xF0496, 57 B) */
void diag_mon_monitor_dispatch_f045e(void)
{
    uint16_t seg_ss = 0;
    int tmp_var [2] = {0};
    uint16_t tmp_var_1 = 0;
    uint8_t slot = 0;
    (void)seg_ss;
    (void)tmp_var;
    (void)tmp_var_1;
    (void)slot;
  tmp_var_1 = 0x316;
  slot = 1;
  tbc_call((const void *)diag_exec_send_impl, &tmp_var_1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, tmp_var,seg_ss);
  if (tmp_var[0] != 0x1fc) {
    tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return;
}

/** @brief diag_mon_monitor_dispatch_f0497 @ f000:0497 (phys 0xF0497, 0xF0497..0xF04CB, 53 B) */
void diag_mon_monitor_dispatch_f0497(void)
{
    uint16_t seg_ss = 0;
    int tmp_var [5] = {0};
    (void)seg_ss;
    (void)tmp_var;
  tmp_var[1] = 0x1fc;
  tbc_call((const void *)diag_exec_send_impl, tmp_var + 1,seg_ss);
  tbc_call((const void *)diag_exec_recv_impl, tmp_var,seg_ss);
  if (tmp_var[0] != 0x616) {
    tbc_call((const void *)diag_mon_monitor_dispatch_f04dc);
  }
  return;
}

/** @brief diag_mon_monitor_dispatch_f04cc @ f000:04cc (phys 0xF04CC, 0xF04CC..0xF04DB, 16 B) */
void diag_mon_monitor_dispatch_f04cc(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffa5;
  return;
}

/** @brief diag_mon_monitor_dispatch_f04dc @ f000:04dc (phys 0xF04DC, 0xF04DC..0xF04EB, 15 B) */
void diag_mon_monitor_dispatch_f04dc(void)
{
    uint16_t seg_ds = 0;
    (void)seg_ds;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffa9;
  return;
}

/** @brief diag_init_globals_impl @ f000:04ec (phys 0xF04EC, 0xF04EC..0xF052F, 68 B) */
void diag_init_globals_impl(void)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t seg_ds = 0;
    uint32_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t slot_2 = 0;
    uint16_t slot_1 = 0;
    uint16_t slot = 0;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)seg_ds;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  tbc_call((const void *)crt_copy_init_data_upper, 0,0xe006);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
  tbc_call((const void *)ex_menu_plot_ead7d);
  tbc_call((const void *)crt_upper_hw_io_eb90d);
  *(uint16_t *)(uintptr_t)(0x22) = 0;
  for (slot_2 = 0; slot_2 < 7; slot_2 = slot_2 + 1) {
    for (slot = 0; slot < 8; slot = slot + 1) {
      for (slot_1 = 0; slot_1 < 8; slot_1 = slot_1 + 1) {
        *(uint16_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + slot_2 * 0xc + slot + 4
                                         ) * 0xe + slot_1 + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4) * 0xe
         + 0x182) = 0xffff;
      }
    }
  }
  for (slot_2 = 0; slot_2 < 0x110; slot_2 = slot_2 + 1) {
    *(uint16_t *)(uintptr_t)(slot_2 * 0xe + 0x6fa) = 0xffff;
  }
  val_2 = *(uint32_t *)(uintptr_t)(0x1b54);
  *(uint16_t *)(uintptr_t)(0x68) = (int)(uintptr_t)val_2;
  *(uint16_t *)(uintptr_t)(0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)(0x1b54);
  *(uint16_t *)(uintptr_t)(0x6c) = (int)(uintptr_t)val_2;
  *(int *)(uintptr_t)(0x6e) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10) + 0x400;
  val_2 = *(uint32_t *)(uintptr_t)(0x1b5c);
  *(int *)(uintptr_t)(0xf0) = (int)(uintptr_t)val_2 + 0x200;
  *(uint16_t *)(uintptr_t)(0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  val_2 = *(uint32_t *)(uintptr_t)(0x1b5c);
  *(int *)(uintptr_t)(0xf4) = (int)(uintptr_t)val_2 + 0x204;
  *(uint16_t *)(uintptr_t)(0xf6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  for (slot_2 = 2; slot_2 < 0x22; slot_2 = slot_2 + 1) {
    val_1 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b6c) >> 0x10);
    val = (uint16_t)*(uint32_t *)(uintptr_t)(0x1b6c);
    val_4 = 0;
    val_3 = 0xc;
    tbc_call((const void *)crt_upper_fmt_str_eae74, 0x4000,0);
    tbc_call((const void *)crt_upper_fmt_str_eaeb4, val_3,val_4);
    val_2 = tbc_call((const void *)crt_upper_fmt_str_eade2, val,val_1);
    idx = slot_2 * 4;
    *(uint16_t *)(uintptr_t)(idx + 0x68) = (int)(uintptr_t)val_2;
    *(uint16_t *)(uintptr_t)(idx + 0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
    val_2 = *(uint32_t *)(uintptr_t)(0x1b5c);
    *(int *)(uintptr_t)(idx + 0xf0) = (int)(uintptr_t)val_2 + (slot_2 + 0xe) * 4 + 0x200;
    *(uint16_t *)(uintptr_t)(idx + 0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_2 >> 0x10);
  }
  return;
}

/** @brief diag_mon_monitor_dispatch_f0530 @ e903:7500 (phys 0xF0530, 0xF0530..0xF0642, 275 B) */
void diag_mon_monitor_dispatch_f0530(void)
{
    uint16_t val = 0;
    int idx = 0;
    int saved_bp = 0;
    int saved_di = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    uint32_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    (void)val;
    (void)idx;
    (void)saved_bp;
    (void)saved_di;
    (void)val_1;
    (void)val_2;
    (void)seg_ss;
    (void)seg_ds;
    (void)val_3;
    (void)val_4;
    (void)val_5;
  do {
    val = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + saved_di + *(int *)(uintptr_t)(saved_bp + -8) + 4);
    *(uint16_t *)(uintptr_t)(saved_bp + -0xe) = val;
    *(uint16_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(val * 0xe + *(int *)(uintptr_t)(saved_bp + -10) + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4) * 0xe
     + 0x182) = 0xffff;
    *(int *)(uintptr_t)(saved_bp + -10) = *(int *)(uintptr_t)(saved_bp + -10) + 1;
    while (7 < *(int *)(uintptr_t)(saved_bp + -10)) {
      *(int *)(uintptr_t)(saved_bp + -8) = *(int *)(uintptr_t)(saved_bp + -8) + 1;
      while (7 < *(int *)(uintptr_t)(saved_bp + -8)) {
        *(int *)(uintptr_t)(saved_bp + -0xc) = *(int *)(uintptr_t)(saved_bp + -0xc) + 1;
        if (6 < *(int *)(uintptr_t)(saved_bp + -0xc)) {
          *(uint16_t *)(uintptr_t)(saved_bp + -0xc) = 0;
          while (*(int *)(uintptr_t)(saved_bp + -0xc) < 0x110) {
            *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(saved_bp + -0xc) * 0xe + 0x6fa) = 0xffff;
            *(int *)(uintptr_t)(saved_bp + -0xc) = *(int *)(uintptr_t)(saved_bp + -0xc) + 1;
          }
          val_3 = *(uint32_t *)(uintptr_t)(0x1b54);
          *(uint16_t *)(uintptr_t)(0x68) = (int)(uintptr_t)val_3;
          *(uint16_t *)(uintptr_t)(0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
          val_3 = *(uint32_t *)(uintptr_t)(0x1b54);
          *(uint16_t *)(uintptr_t)(0x6c) = (int)(uintptr_t)val_3;
          *(int *)(uintptr_t)(0x6e) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10) + 0x400;
          val_3 = *(uint32_t *)(uintptr_t)(0x1b5c);
          *(int *)(uintptr_t)(0xf0) = (int)(uintptr_t)val_3 + 0x200;
          *(uint16_t *)(uintptr_t)(0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
          val_3 = *(uint32_t *)(uintptr_t)(0x1b5c);
          *(int *)(uintptr_t)(0xf4) = (int)(uintptr_t)val_3 + 0x204;
          *(uint16_t *)(uintptr_t)(0xf6) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
          *(uint16_t *)(uintptr_t)(saved_bp + -0xc) = 2;
          while (*(int *)(uintptr_t)(saved_bp + -0xc) < 0x22) {
            val_2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b6c) >> 0x10);
            val_1 = (uint16_t)*(uint32_t *)(uintptr_t)(0x1b6c);
            val_5 = 0;
            val_4 = 0xc;
            tbc_call((const void *)crt_upper_fmt_str_eae74, 0x4000,0);
            tbc_call((const void *)crt_upper_fmt_str_eaeb4, val_4,val_5);
            val_3 = tbc_call((const void *)crt_upper_fmt_str_eade2, val_1,val_2);
            idx = *(int *)(uintptr_t)(saved_bp + -0xc) * 4;
            *(uint16_t *)(uintptr_t)(idx + 0x68) = (int)(uintptr_t)val_3;
            *(uint16_t *)(uintptr_t)(idx + 0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
            val_3 = *(uint32_t *)(uintptr_t)(0x1b5c);
            *(int *)(uintptr_t)(idx + 0xf0) = (int)(uintptr_t)val_3 + (*(int *)(uintptr_t)(saved_bp + -0xc) + 0xe) * 4 + 0x200;
            *(uint16_t *)(uintptr_t)(idx + 0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)val_3 >> 0x10);
            *(int *)(uintptr_t)(saved_bp + -0xc) = *(int *)(uintptr_t)(saved_bp + -0xc) + 1;
          }
          return;
        }
        *(uint16_t *)(uintptr_t)(saved_bp + -8) = 0;
      }
      *(uint16_t *)(uintptr_t)(saved_bp + -10) = 0;
    }
    saved_di = *(int *)(uintptr_t)(saved_bp + -0xc) * 0xc;
  } while( true );
}

