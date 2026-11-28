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
 * Writes handoff magic 0x1234 / 0xBCDE into top-of-RAM (1FFF:0004..0006),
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

/** @brief tbc_diag_main @ e000:ee54 (phys 0xEEE54, 0xEEE54..0xEEF3F, 236 B) */
void tbc_diag_main(uint16_t param_1,int param_2,uint16_t param_3)
{
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)unaff_DS;
    (void)uStack_a;
  *(int *)(uintptr_t)(0x1c) = param_2;
  tbc_call((const void *)tbc_diag_init_globals);
  if (param_2 == 0) {
    tbc_call((const void *)tbc_run_power_on_self_test);
    tbc_call((const void *)tbc_diag_exec_init, param_3);
    *(uint16_t *)(uintptr_t)(0x22) = 1;
    for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
      *(uint8_t *)(uintptr_t)(uStack_a + (int)*(uint32_t *)(uintptr_t)(0x1b7c)) =
           (char)*(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24);
    }
  }
  else if (param_2 == 1) {
    for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
      *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b7c) + uStack_a);
    }
    tbc_call((const void *)tbc_diag_exec_init, param_3);
    *(uint16_t *)(uintptr_t)(0x22) = 1;
    tbc_call((const void *)tbc_diag_extended_enter);
  }
  else if (param_2 == 2) {
    for (uStack_a = 0; uStack_a < 0x22; uStack_a = uStack_a + 1) {
      *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24) = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b7c) + uStack_a);
    }
    tbc_call((const void *)tbc_diag_exec_init, param_3);
    *(uint16_t *)(uintptr_t)(0x22) = 1;
    tbc_call((const void *)tbc_diag_exerciser_enter);
  }
  do {
    do {
    } while (*(int *)(uintptr_t)(0x20) == 0);
    tbc_call((const void *)tbc_fn_eef44);
  } while( true );
}

/** @brief tbc_fn_eef44 @ e000:ef44 (phys 0xEEF44, 0xEEF44..0xEF036, 243 B) */
void tbc_fn_eef44(void)
{
    int iVar1 = 0;
    int * piVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    int * piVar4 = 0;
    int local_54 [41] = {0};
    (void)iVar1;
    (void)piVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)piVar4;
    (void)local_54;
  piVar4 = (int *)CONCAT22(unaff_SS,local_54);
  tbc_call((const void *)tbc_diag_exec_recv, local_54,unaff_SS);
  iVar1 = *piVar4;
  if (iVar1 == 0x113) {
    tbc_call((const void *)tbc_diag_exerciser_enter);
  }
  else if (iVar1 == 0x213) {
    tbc_call((const void *)tbc_diag_extended_enter);
  }
  else if (iVar1 == 0x216) {
    tbc_call((const void *)tbc_fn_ef6f2, piVar4);
  }
  else {
    piVar2 = (int *)(uintptr_t)(piVar4);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)piVar4 >> 0x10);
    if (iVar1 == 0x2fc) {
      tbc_call((const void *)tbc_fn_ef2b7, piVar2,uVar3);
    }
    else if (iVar1 == 0x2fd) {
      tbc_call((const void *)tbc_fn_ef773);
    }
    else if (iVar1 == 0x3fc) {
      tbc_call((const void *)tbc_fn_ef819, piVar2,uVar3);
    }
    else if (iVar1 == 0x413) {
      tbc_call((const void *)tbc_fn_ef99d);
    }
    else if (iVar1 == 0x416) {
      tbc_call((const void *)tbc_fn_ef3ea);
    }
    else if (iVar1 == 0x516) {
      tbc_call((const void *)tbc_fn_ef037, piVar2,uVar3);
    }
    else if (iVar1 == 0x616) {
      tbc_call((const void *)tbc_fn_f04dc);
    }
    else if (iVar1 == 0x6fd) {
      tbc_call((const void *)tbc_fn_ef90c);
    }
    else if (iVar1 == 0x716) {
      tbc_call((const void *)tbc_fn_ef7df, piVar2,uVar3);
    }
    else if (iVar1 == 0x7fd) {
      tbc_call((const void *)tbc_fn_ef95c);
    }
  }
  return;
}

/** @brief tbc_fn_ef037 @ e000:f037 (phys 0xEF037, 0xEF037..0xEF2B6, 640 B) */
void tbc_fn_ef037(uint32_t param_1)
{
    tbc_fn_t * pcVar1 = 0;
    uint8_t * puVar2 = 0;
    int * piVar3 = 0;
    int * piVar4 = 0;
    uint16_t * puVar5 = 0;
    uint16_t * puVar6 = 0;
    int iVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar9 = 0;
    int * piStack_56 = 0;
    uint16_t local_52 = 0;
    uint8_t local_50 = 0;
    int iStack_4f = 0;
    int iStack_4d = 0;
    uint8_t uStack_4b = 0;
    uint16_t uStack_4a = 0;
    uint16_t uStack_48 = 0;
    uint16_t uStack_46 = 0;
    uint16_t uStack_44 = 0;
    uint16_t uStack_42 = 0;
    uint16_t uStack_40 = 0;
    int * piStack_3c = 0;
    int local_38 = 0;
    int iStack_36 = 0;
    uint16_t uStack_34 = 0;
    uint16_t uStack_32 = 0;
    uint16_t uStack_30 = 0;
    uint16_t uStack_2e = 0;
    uint16_t uStack_2c = 0;
    uint16_t uStack_2a = 0;
    int local_28 = 0;
    uint16_t uStack_26 = 0;
    uint16_t uStack_24 = 0;
    uint16_t uStack_22 = 0;
    uint16_t uStack_20 = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_1c = 0;
    int iStack_1a = 0;
    int iStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    int iStack_12 = 0;
    int iStack_10 = 0;
    uint16_t uStack_e = 0;
    tbc_fn_t * pcStack_c = 0;
    tbc_fn_t * apcStack_a [4] = {0};
    int * _piStack_3c = 0;
    int * _piStack_56 = 0;
    (void)param_1;
    (void)pcVar1;
    (void)puVar2;
    (void)piVar3;
    (void)piVar4;
    (void)puVar5;
    (void)puVar6;
    (void)iVar7;
    (void)uVar8;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar9;
    (void)piStack_56;
    (void)local_52;
    (void)local_50;
    (void)iStack_4f;
    (void)iStack_4d;
    (void)uStack_4b;
    (void)uStack_4a;
    (void)uStack_48;
    (void)uStack_46;
    (void)uStack_44;
    (void)uStack_42;
    (void)uStack_40;
    (void)piStack_3c;
    (void)local_38;
    (void)iStack_36;
    (void)uStack_34;
    (void)uStack_32;
    (void)uStack_30;
    (void)uStack_2e;
    (void)uStack_2c;
    (void)uStack_2a;
    (void)local_28;
    (void)uStack_26;
    (void)uStack_24;
    (void)uStack_22;
    (void)uStack_20;
    (void)uStack_1e;
    (void)uStack_1c;
    (void)iStack_1a;
    (void)iStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)iStack_12;
    (void)iStack_10;
    (void)uStack_e;
    (void)pcStack_c;
    (void)apcStack_a;
    (void)_piStack_3c;
    (void)_piStack_56;
  iStack_36 = 0x30;
  iStack_18 = 0;
  iStack_1a = 0;
  _piStack_3c = (int *)CONCAT22(unaff_SS,&local_38);
  uVar8 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar7 = (int)(uintptr_t)param_1;
  uStack_e = *(uint8_t *)(uintptr_t)(iVar7 + 2) - 1;
  iStack_10 = *(uint8_t *)(uintptr_t)(iVar7 + 3) - 1;
  iStack_12 = *(uint8_t *)(uintptr_t)(iVar7 + 4) - 1;
  uStack_14 = (uint16_t)(uintptr_t)(*(char *)(uintptr_t)(iVar7 + 5) == '\x02');
  bVar9 = *(char *)(uintptr_t)(iVar7 + 5) == '\x03';
  if (bVar9) {
    uStack_14 = 1;
  }
  uStack_16 = (uint16_t)(uintptr_t)bVar9;
  pcVar1 = (tbc_fn_t *)(uintptr_t)*(uint32_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(uStack_e * 0xc + iStack_10 +
                                                     (int)*(uint32_t *)(uintptr_t)(0x1b8c) + 4) * 0xe +
                                     iStack_12 + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4) * 10 +
                     (int)*(uint32_t *)(uintptr_t)(0x1b94) + 4);
  apcStack_a[0] = (tbc_fn_t *)(uintptr_t)((uint32_t)(uintptr_t)pcVar1 >> 0x10);
  pcStack_c = (tbc_fn_t *)(uintptr_t)(pcVar1);
  if (1 < uStack_e) {
    if (uStack_e == 2) {
      *(int *)(uintptr_t)(0x1e) = iStack_12;
    }
    else {
      *(int *)(uintptr_t)(0x1e) = (*(uint8_t *)(uintptr_t)(iVar7 + 2) - 3) * 8 + iStack_12 + -6;
    }
  }
  do {
    local_28 = 0x30;
    uStack_26 = 0;
    uStack_24 = 0;
    uStack_22 = 0;
    uStack_20 = 0;
    uStack_1e = 0;
    uStack_1c = 0;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffdf;
    (*pcStack_c)();
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
    if (iStack_18 != -1) {
      iStack_18 = iStack_18 + 1;
    }
    if (local_28 != 0x30) {
      if (iStack_1a != -1) {
        iStack_1a = iStack_1a + 1;
      }
      iStack_36 = local_28;
      uStack_34 = uStack_26;
      uStack_32 = uStack_24;
      uStack_30 = uStack_22;
      uStack_2e = uStack_20;
      uStack_2c = uStack_1e;
      uStack_2a = uStack_1c;
    }
  } while (((uStack_14 != 0) && (*(int *)(uintptr_t)(0x20) == 0)) && ((uStack_16 == 0 || (local_28 == 0x30))));
  local_52 = 0x316;
  _piStack_56 = (int *)CONCAT22(unaff_SS,&local_50);
  puVar2 = (uint8_t *)(uintptr_t)(_piStack_56);
  _piStack_56 = (int *)CONCAT22(unaff_SS,&iStack_4f);
  piVar3 = _piStack_56;
  *puVar2 = 2;
  _piStack_56 = (int *)CONCAT22(unaff_SS,&iStack_4d);
  piVar4 = _piStack_56;
  *piVar3 = iStack_18;
  _piStack_56 = (int *)CONCAT22(unaff_SS,&uStack_4b);
  puVar2 = (uint8_t *)(uintptr_t)(_piStack_56);
  *piVar4 = iStack_1a;
  if (iStack_1a == 0) {
    _piStack_56 = (int *)CONCAT22(unaff_SS,&uStack_4a);
    puVar5 = _piStack_56;
    *puVar2 = 0x30;
    _piStack_56 = (int *)CONCAT22(unaff_SS,&uStack_46);
    puVar6 = _piStack_56;
    *puVar5 = uStack_26;
    uStack_48 = uStack_24;
    _piStack_56 = (int *)CONCAT22(unaff_SS,&uStack_42);
    *puVar6 = uStack_22;
    uStack_44 = uStack_20;
    *_piStack_56 = uStack_1e;
    uStack_40 = uStack_1c;
  }
  else {
    _piStack_56 = (int *)CONCAT22(unaff_SS,&uStack_4a);
    puVar5 = _piStack_56;
    *puVar2 = (uint8_t)iStack_36;
    _piStack_56 = (int *)CONCAT22(unaff_SS,&uStack_46);
    puVar6 = _piStack_56;
    *puVar5 = uStack_34;
    uStack_48 = uStack_32;
    _piStack_56 = (int *)CONCAT22(unaff_SS,&uStack_42);
    *puVar6 = uStack_30;
    uStack_44 = uStack_2e;
    *_piStack_56 = uStack_2c;
    uStack_40 = uStack_2a;
  }
  if ((*(int *)(uintptr_t)(0x20) == 1) &&
     (tbc_call((const void *)tbc_diag_exec_recv, (int *)(uintptr_t)(_piStack_3c),(int)(uintptr_t)((uint32_t)(uintptr_t)_piStack_3c >> 0x10)), *_piStack_3c != 0x616)) {
    tbc_call((const void *)tbc_fn_f04dc);
  }
  tbc_call((const void *)tbc_diag_exec_send, &local_52,unaff_SS);
  return;
}

/** @brief tbc_fn_ef2b7 @ e000:f2b7 (phys 0xEF2B7, 0xEF2B7..0xEF3E9, 306 B) */
void tbc_fn_ef2b7(uint32_t param_1)
{
    uint8_t bVar1 = 0;
    uint32_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_78 = 0;
    int local_74 = 0;
    char cStack_72 = 0;
    uint16_t local_3e = 0;
    uint8_t uStack_3c = 0;
    uint8_t local_3b [57] = {0};
    (void)param_1;
    (void)bVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_78;
    (void)local_74;
    (void)cStack_72;
    (void)local_3e;
    (void)uStack_3c;
    (void)local_3b;
  local_3e = 0x2fc;
  uStack_3c = 1;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar3 = (int)(uintptr_t)param_1;
  uVar2 = *(uint32_t *)(uintptr_t)(0x1b9c);
  bVar1 = *(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((*(uint8_t *)(uintptr_t)(iVar3 + 3) - 1) * 0xc + (uint16_t)*(uint8_t *)(uintptr_t)(iVar3 + 4) +
                                    (int)*(uint32_t *)(uintptr_t)(0x1b8c) + 3) * 0xe +
                    (uint16_t)*(uint8_t *)(uintptr_t)(iVar3 + 5) + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 3);
  for (uStack_78 = 0; uStack_78 < 6; uStack_78 = uStack_78 + 1) {
    if (*(char *)(uintptr_t)(uStack_78 + (int)(uintptr_t)uVar2 + (uint16_t)(uintptr_t)bVar1 * 6) != '\0') {
      tbc_call((const void *)tbc_fn_ea613, local_3b,unaff_SS);
      tbc_call((const void *)tbc_diag_exec_send, &local_3e,unaff_SS);
      tbc_call((const void *)tbc_diag_exec_recv, &local_74,unaff_SS);
      if ((local_74 != 0x2fc) || (cStack_72 != '\x03')) {
        tbc_call((const void *)tbc_fn_f04dc);
      }
    }
  }
  uStack_3c = 2;
  local_3b[0] = 0;
  tbc_call((const void *)tbc_diag_exec_send, &local_3e,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, &local_74,unaff_SS);
  if ((local_74 != 0x2fc) || (cStack_72 != '\x03')) {
    tbc_call((const void *)tbc_fn_f04dc);
  }
  return;
}

/** @brief tbc_fn_ef3ea @ e000:f3ea (phys 0xEF3EA, 0xEF3EA..0xEF3F7, 14 B) */
void tbc_fn_ef3ea(void)
{
    uint8_t * puVar1 = 0;
    int * piVar2 = 0;
    int * piVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    int * piVar6 = 0;
    int iVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int * piStack_36 = 0;
    int * piStack_32 = 0;
    uint16_t uStack_2e = 0;
    uint16_t uStack_28 = 0;
    uint16_t uStack_26 = 0;
    uint16_t uStack_24 = 0;
    uint16_t local_22 = 0;
    uint8_t uStack_20 = 0;
    uint8_t uStack_1f = 0;
    uint8_t *local_1e = 0;
    uint16_t uStack_1c = 0;
    uint8_t *auStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint8_t *auStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    int * _piStack_36 = 0;
    int * _piStack_32 = 0;
    (void)puVar1;
    (void)piVar2;
    (void)piVar3;
    (void)uVar4;
    (void)uVar5;
    (void)piVar6;
    (void)iVar7;
    (void)uVar8;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)piStack_36;
    (void)piStack_32;
    (void)uStack_2e;
    (void)uStack_28;
    (void)uStack_26;
    (void)uStack_24;
    (void)local_22;
    (void)uStack_20;
    (void)uStack_1f;
    (void)local_1e;
    (void)uStack_1c;
    (void)auStack_1a;
    (void)uStack_18;
    (void)auStack_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
    (void)_piStack_36;
    (void)_piStack_32;
  local_22 = 0x816;
  uStack_20 = 1;
  uStack_24 = 0;
  while (uVar8 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        iVar7 = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(uStack_24 * 0xc + iVar7) != 0 || *(int *)(uintptr_t)(uStack_24 * 0xc + iVar7 + 2) != 0) {
    uStack_1f = 0x42;
    tbc_call((const void *)tbc_fn_ea613, local_1e,unaff_SS);
    tbc_call((const void *)tbc_diag_exec_send, &local_22,unaff_SS);
    tbc_call((const void *)tbc_fn_ef6a7);
    uStack_1f = 0x48;
    local_1e[0] = 1;
    tbc_call((const void *)tbc_diag_exec_send, &local_22,unaff_SS);
    tbc_call((const void *)tbc_fn_ef6a7);
    uStack_1f = 0x44;
    local_1e = (uint8_t  *)(uintptr_t)(0x1);
    uStack_1c = 0;
    auStack_1a = (uint8_t  *)(uintptr_t)(0x0);
    uStack_18 = 0;
    auStack_16 = (uint8_t  *)(uintptr_t)(0x0);
    uStack_14 = 0xffff;
    uStack_12 = 0xf;
    uStack_10 = 0;
    uStack_e = 0;
    uStack_c = 0;
    uStack_a = 0;
    tbc_call((const void *)tbc_diag_exec_send, &local_22,unaff_SS);
    tbc_call((const void *)tbc_fn_ef6a7);
    for (uStack_26 = 0; uStack_26 < 8; uStack_26 = uStack_26 + 1) {
      uVar4 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + uStack_24 * 0xc + uStack_26 + 4);
      if (uVar4 != 0) {
        uStack_1f = 0x41;
        tbc_call((const void *)tbc_fn_ea613, local_1e + 1,unaff_SS);
        local_1e[0] = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) + uVar4 * 0xe + 0xc);
        tbc_call((const void *)tbc_diag_exec_send, &local_22,unaff_SS);
        tbc_call((const void *)tbc_fn_ef6a7);
        for (uStack_28 = 0; uStack_28 < 8; uStack_28 = uStack_28 + 1) {
          uVar5 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) + uVar4 * 0xe + uStack_28 + 4);
          if (uVar5 != 0) {
            uStack_1f = 0x52;
            tbc_call((const void *)tbc_fn_ea613, local_1e + 1,unaff_SS);
            local_1e[0] = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b94) + uVar5 * 10 + 8);
            tbc_call((const void *)tbc_diag_exec_send, &local_22,unaff_SS);
            tbc_call((const void *)tbc_fn_ef6a7);
            if (uStack_24 < 2) {
              piVar6 = (int *)(uintptr_t)(uVar5 * 0xe + 0x182);
            }
            else {
              if (uStack_24 == 2) {
                uStack_2e = uStack_28;
              }
              else {
                uStack_2e = ((uStack_24 - 2) * 8 + uStack_28) - 6;
              }
              piVar6 = (int *)(uintptr_t)((uStack_2e * 8 + uStack_26) * 0xe + 0x6fa);
            }
            _piStack_36 = (int *)CONCAT22(unaff_DS,piVar6);
            if (*_piStack_36 != -1) {
              uStack_1f = 0x46;
              _piStack_32 = (int *)CONCAT22(unaff_SS,local_1e);
              puVar1 = (uint8_t *)(uintptr_t)(_piStack_32);
              _piStack_32 = (int *)CONCAT22(unaff_SS,local_1e + 1);
              piVar2 = _piStack_32;
              *puVar1 = (char)*_piStack_36;
              _piStack_32 = (int *)CONCAT22(unaff_SS,auStack_1a + 1);
              piVar3 = _piStack_32;
              *piVar2 = piVar6[1];
              _piStack_32 = (int *)CONCAT22(unaff_SS,auStack_16 + 1);
              *piVar3 = piVar6[3];
              *_piStack_32 = piVar6[5];
              tbc_call((const void *)tbc_diag_exec_send, &local_22,unaff_SS);
              tbc_call((const void *)tbc_fn_ef6a7);
            }
          }
        }
      }
    }
    uStack_24 = uStack_24 + 1;
  }
  uStack_20 = 2;
  uStack_1f = 0;
  tbc_call((const void *)tbc_diag_exec_send, &local_22,unaff_SS);
  tbc_call((const void *)tbc_fn_ef6a7);
  return;
}

/** @brief tbc_fn_ef3f8 @ e9d7:5688 (phys 0xEF3F8, 0xEF3F8..0xEF6A6, 686 B) */
void tbc_fn_ef3f8(void)
{
    int * piVar1 = 0;
    uint8_t * puVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    int unaff_BP = 0;
    int iVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)piVar1;
    (void)puVar2;
    (void)puVar3;
    (void)uVar4;
    (void)unaff_BP;
    (void)iVar5;
    (void)iVar6;
    (void)uVar7;
    (void)uVar8;
    (void)unaff_SS;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(unaff_BP + -0x22) = 0;
  while (iVar6 = *(int *)(uintptr_t)(unaff_BP + -0x22) * 0xc,
        uVar8 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        iVar5 = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(iVar6 + iVar5) != 0 || *(int *)(uintptr_t)(iVar6 + iVar5 + 2) != 0) {
    *(uint8_t *)(uintptr_t)(unaff_BP + -0x1d) = 0x42;
    tbc_call((const void *)tbc_fn_ea613, unaff_BP + -0x1c,unaff_SS);
    tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x20,unaff_SS);
    tbc_call((const void *)tbc_fn_ef6a7);
    *(uint8_t *)(uintptr_t)(unaff_BP + -0x1d) = 0x48;
    *(uint8_t *)(uintptr_t)(unaff_BP + -0x1c) = 1;
    tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x20,unaff_SS);
    tbc_call((const void *)tbc_fn_ef6a7);
    *(uint8_t *)(uintptr_t)(unaff_BP + -0x1d) = 0x44;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x1c) = 1;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x1a) = 0;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x18) = 0;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x16) = 0;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x14) = 0;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x12) = 0xffff;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x10) = 0xf;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0xe) = 0;
    *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) = 0;
    *(uint16_t *)(uintptr_t)(unaff_BP + -10) = 0;
    *(uint16_t *)(uintptr_t)(unaff_BP + -8) = 0;
    tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x20,unaff_SS);
    tbc_call((const void *)tbc_fn_ef6a7);
    *(uint16_t *)(uintptr_t)(unaff_BP + -0x24) = 0;
    while (*(uint16_t *)(uintptr_t)(unaff_BP + -0x24) < 8) {
      uVar4 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) +
                              *(int *)(uintptr_t)(unaff_BP + -0x22) * 0xc + *(int *)(uintptr_t)(unaff_BP + -0x24) + 4);
      *(uint16_t *)(uintptr_t)(unaff_BP + -0x28) = uVar4;
      if (uVar4 != 0) {
        *(uint8_t *)(uintptr_t)(unaff_BP + -0x1d) = 0x41;
        tbc_call((const void *)tbc_fn_ea613, unaff_BP + -0x1b,unaff_SS);
        *(uint8_t *)(uintptr_t)(unaff_BP + -0x1c) =
             *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) + *(int *)(uintptr_t)(unaff_BP + -0x28) * 0xe + 0xc);
        tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x20,unaff_SS);
        tbc_call((const void *)tbc_fn_ef6a7);
        *(uint16_t *)(uintptr_t)(unaff_BP + -0x26) = 0;
        while (*(uint16_t *)(uintptr_t)(unaff_BP + -0x26) < 8) {
          uVar4 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b90) +
                                  *(int *)(uintptr_t)(unaff_BP + -0x28) * 0xe + *(int *)(uintptr_t)(unaff_BP + -0x26) + 4)
          ;
          *(uint16_t *)(uintptr_t)(unaff_BP + -0x2a) = uVar4;
          if (uVar4 != 0) {
            *(uint8_t *)(uintptr_t)(unaff_BP + -0x1d) = 0x52;
            tbc_call((const void *)tbc_fn_ea613, unaff_BP + -0x1b,unaff_SS);
            *(uint8_t *)(uintptr_t)(unaff_BP + -0x1c) =
                 *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b94) + *(int *)(uintptr_t)(unaff_BP + -0x2a) * 10 + 8);
            tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x20,unaff_SS);
            tbc_call((const void *)tbc_fn_ef6a7);
            if (*(uint16_t *)(uintptr_t)(unaff_BP + -0x22) < 2) {
              *(int *)(uintptr_t)(unaff_BP + -0x34) = *(int *)(uintptr_t)(unaff_BP + -0x2a) * 0xe + 0x182;
              *(uint16_t *)(uintptr_t)(unaff_BP + -0x32) = unaff_DS;
            }
            else {
              if (*(int *)(uintptr_t)(unaff_BP + -0x22) == 2) {
                *(uint16_t *)(uintptr_t)(unaff_BP + -0x2c) = *(uint16_t *)(uintptr_t)(unaff_BP + -0x26);
              }
              else {
                *(int *)(uintptr_t)(unaff_BP + -0x2c) =
                     (*(int *)(uintptr_t)(unaff_BP + -0x22) + -2) * 8 + *(int *)(uintptr_t)(unaff_BP + -0x26) + -6;
              }
              *(int *)(uintptr_t)(unaff_BP + -0x34) =
                   (*(int *)(uintptr_t)(unaff_BP + -0x2c) * 8 + *(int *)(uintptr_t)(unaff_BP + -0x24)) * 0xe + 0x6fa;
              *(uint16_t *)(uintptr_t)(unaff_BP + -0x32) = unaff_DS;
            }
            piVar1 = (int *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x34);
            if (*piVar1 != -1) {
              *(uint8_t *)(uintptr_t)(unaff_BP + -0x1d) = 0x46;
              *(int *)(uintptr_t)(unaff_BP + -0x30) = unaff_BP + -0x1c;
              *(uint16_t *)(uintptr_t)(unaff_BP + -0x2e) = unaff_SS;
              puVar2 = (uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x30);
              *(int *)(uintptr_t)(unaff_BP + -0x30) = *(int *)(uintptr_t)(unaff_BP + -0x30) + 1;
              *puVar2 = (char)*piVar1;
              puVar3 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x30);
              *(int *)(uintptr_t)(unaff_BP + -0x30) = *(int *)(uintptr_t)(unaff_BP + -0x30) + 4;
              uVar7 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x34) >> 0x10);
              iVar5 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0x34);
              uVar8 = *(uint16_t *)(uintptr_t)(iVar5 + 4);
              *puVar3 = *(uint16_t *)(uintptr_t)(iVar5 + 2);
              ((uint16_t *)(uintptr_t)(puVar3))[1] = uVar8;
              puVar3 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x30);
              *(int *)(uintptr_t)(unaff_BP + -0x30) = *(int *)(uintptr_t)(unaff_BP + -0x30) + 4;
              uVar7 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x34) >> 0x10);
              iVar5 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0x34);
              uVar8 = *(uint16_t *)(uintptr_t)(iVar5 + 8);
              *puVar3 = *(uint16_t *)(uintptr_t)(iVar5 + 6);
              ((uint16_t *)(uintptr_t)(puVar3))[1] = uVar8;
              puVar3 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x30);
              *(int *)(uintptr_t)(unaff_BP + -0x30) = *(int *)(uintptr_t)(unaff_BP + -0x30) + 4;
              uVar7 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x34) >> 0x10);
              iVar5 = (int)*(uint32_t *)(uintptr_t)(unaff_BP + -0x34);
              uVar8 = *(uint16_t *)(uintptr_t)(iVar5 + 0xc);
              *puVar3 = *(uint16_t *)(uintptr_t)(iVar5 + 10);
              ((uint16_t *)(uintptr_t)(puVar3))[1] = uVar8;
              tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x20,unaff_SS);
              tbc_call((const void *)tbc_fn_ef6a7);
            }
          }
          *(int *)(uintptr_t)(unaff_BP + -0x26) = *(int *)(uintptr_t)(unaff_BP + -0x26) + 1;
        }
      }
      *(int *)(uintptr_t)(unaff_BP + -0x24) = *(int *)(uintptr_t)(unaff_BP + -0x24) + 1;
    }
    *(int *)(uintptr_t)(unaff_BP + -0x22) = *(int *)(uintptr_t)(unaff_BP + -0x22) + 1;
  }
  *(uint8_t *)(uintptr_t)(unaff_BP + -0x1e) = 2;
  *(uint8_t *)(uintptr_t)(unaff_BP + -0x1d) = 0;
  tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x20,unaff_SS);
  tbc_call((const void *)tbc_fn_ef6a7);
  return;
}

/** @brief tbc_fn_ef6a7 @ e000:f6a7 (phys 0xEF6A7, 0xEF6A7..0xEF6CD, 39 B) */
void tbc_fn_ef6a7(void)
{
    uint16_t unaff_SS = 0;
    int local_22 = 0;
    char cStack_20 = 0;
    (void)unaff_SS;
    (void)local_22;
    (void)cStack_20;
  tbc_call((const void *)tbc_diag_exec_recv, &local_22,unaff_SS);
  if ((local_22 != 0x816) || (cStack_20 != '\x03')) {
    tbc_call((const void *)tbc_fn_f04dc);
  }
  return;
}

/** @brief tbc_diag_exerciser_enter @ e000:f6ce (phys 0xEF6CE, 0xEF6CE..0xEF6F1, 36 B) */
void tbc_diag_exerciser_enter(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_c = 0;
    uint8_t uStack_a = 0;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_c;
    (void)uStack_a;
  local_c = 0x316;
  uStack_a = 1;
  tbc_call((const void *)tbc_diag_exec_send, &local_c,unaff_SS);
  *(uint16_t *)(uintptr_t)(0x1c) = 2;
  return;
}

/** @brief tbc_fn_ef6f2 @ e000:f6f2 (phys 0xEF6F2, 0xEF6F2..0xEF772, 129 B) */
void tbc_fn_ef6f2(void)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t auStack_4e [34] = {0};
    uint16_t uStack_a = 0;
    (void)uVar1;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)auStack_4e;
    (void)uStack_a;
  uVar1 = tbc_call((const void *)tbc_fn_e62b0);
  auStack_4e[0] = *(uint16_t *)(uintptr_t)(0x24);
  auStack_4e[1] = *(uint16_t *)(uintptr_t)(0x26);
  for (uStack_a = 2; uStack_a < 0x22; uStack_a = uStack_a + 1) {
    auStack_4e[uStack_a] = *(uint16_t *)(uintptr_t)(uStack_a * 2 + 0x24);
  }
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b78) = 0x5555;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 2) = 0xaaaa;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 4) = 0x1234;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b78) + 6) = 0xbcde;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0;
  tbc_call((const void *)tbc_oper_fw_prekernel, 0xe609,uVar1,0xbeef,0x316,1);
  return;
}

/** @brief tbc_fn_ef773 @ e000:f773 (phys 0xEF773, 0xEF773..0xEF7DE, 108 B) */
void tbc_fn_ef773(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int iStack_2e = 0;
    uint16_t local_2c = 0;
    uint8_t auStack_2a [40] = {0};
    (void)unaff_SS;
    (void)unaff_DS;
    (void)iStack_2e;
    (void)local_2c;
    (void)auStack_2a;
  local_2c = 0x2fd;
  if (*(int *)(uintptr_t)(0x24) == 0) {
    auStack_2a[0] = 0x4e;
  }
  else {
    auStack_2a[0] = 0x59;
  }
  if (*(int *)(uintptr_t)(0x26) == 0) {
    auStack_2a[1] = 0x4e;
  }
  else {
    auStack_2a[1] = 0x59;
  }
  for (iStack_2e = 2; iStack_2e < 0x22; iStack_2e = iStack_2e + 1) {
    if (*(int *)(uintptr_t)(iStack_2e * 2 + 0x24) == 1) {
      auStack_2a[iStack_2e] = 0x59;
    }
    else {
      auStack_2a[iStack_2e] = 0x4e;
    }
  }
  tbc_call((const void *)tbc_diag_exec_send, &local_2c,unaff_SS);
  return;
}

/** @brief tbc_fn_ef7df @ e000:f7df (phys 0xEF7DF, 0xEF7DF..0xEF818, 58 B) */
void tbc_fn_ef7df(uint32_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)uStack_a;
  for (uStack_a = 0; iVar1 = (int)(uintptr_t)param_1, uVar2 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10),
      uStack_a < 0x20; uStack_a = uStack_a + 1) {
    *(uint16_t *)(uintptr_t)(iVar1 + uStack_a * 2 + 2) = ~*(uint16_t *)(uintptr_t)(iVar1 + uStack_a * 2 + 2);
  }
  tbc_call((const void *)tbc_diag_exec_send, iVar1,uVar2);
  return;
}

/** @brief tbc_fn_ef819 @ e000:f819 (phys 0xEF819, 0xEF819..0xEF90B, 243 B) */
void tbc_fn_ef819(uint32_t param_1)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_SS = 0;
    bool bVar6 = 0;
    uint8_t uVar7 = 0;
    uint16_t uStack_22 = 0;
    int iStack_20 = 0;
    uint16_t * puStack_1c = 0;
    uint8_t local_1a [2] = {0};
    uint16_t auStack_18 [11] = {0};
    (void)param_1;
    (void)puVar1;
    (void)uVar2;
    (void)puVar3;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_SS;
    (void)bVar6;
    (void)uVar7;
    (void)uStack_22;
    (void)iStack_20;
    (void)puStack_1c;
    (void)local_1a;
    (void)auStack_18;
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  iVar4 = (int)(uintptr_t)param_1;
  uStack_22 = *(uint16_t *)(uintptr_t)(iVar4 + 0xc);
  iStack_20 = *(int *)(uintptr_t)(iVar4 + 0xe);
  puVar1 = (uint16_t *)(uintptr_t)*(uint16_t *)(uintptr_t)(iVar4 + 0x10);
  if (*(int *)(uintptr_t)(iVar4 + 4) == 1) {
    puVar3 = puVar1;
    for (puStack_1c = (uint16_t *)(uintptr_t)(0x0); puStack_1c < puVar1;
        puStack_1c = (uint16_t *)(uintptr_t)((int)(uintptr_t)puStack_1c + 1)) {
      if (*(int *)(uintptr_t)(iVar4 + 8) == 1) {
        tbc_call((const void *)tbc_fn_ea40a, uStack_22,iStack_20);
        *(uint8_t *)(uintptr_t)((int)(uintptr_t)auStack_18 + (int)(uintptr_t)puStack_1c) = *(uint8_t *)(uintptr_t)(puVar3);
        bVar6 = 0xfffe < uStack_22;
        uStack_22 = uStack_22 + 1;
      }
      else {
        tbc_call((const void *)tbc_fn_ea40a, uStack_22,iStack_20);
        auStack_18[(int)(uintptr_t)puStack_1c] = *puVar3;
        bVar6 = 0xfffd < uStack_22;
        uStack_22 = uStack_22 + 2;
      }
      iStack_20 = iStack_20 + (uint16_t)(uintptr_t)bVar6;
    }
  }
  else {
    puVar3 = puVar1;
    for (puStack_1c = (uint16_t *)(uintptr_t)(0x0); puStack_1c < puVar1;
        puStack_1c = (uint16_t *)(uintptr_t)((int)(uintptr_t)puStack_1c + 1)) {
      if (*(int *)(uintptr_t)(iVar4 + 8) == 1) {
        uVar7 = *(uint8_t *)(uintptr_t)(iVar4 + 0x14);
        tbc_call((const void *)tbc_fn_ea40a, uStack_22,iStack_20);
        *(uint8_t *)(uintptr_t)(puVar3) = uVar7;
        bVar6 = 0xfffe < uStack_22;
        uStack_22 = uStack_22 + 1;
      }
      else {
        uVar2 = *(uint16_t *)(uintptr_t)(iVar4 + 0x14);
        tbc_call((const void *)tbc_fn_ea40a, uStack_22,iStack_20);
        *puVar3 = uVar2;
        bVar6 = 0xfffd < uStack_22;
        uStack_22 = uStack_22 + 2;
      }
      iStack_20 = iStack_20 + (uint16_t)(uintptr_t)bVar6;
    }
  }
  tbc_call((const void *)tbc_diag_exec_send, local_1a,unaff_SS);
  return;
}

/** @brief tbc_fn_ef90c @ e000:f90c (phys 0xEF90C, 0xEF90C..0xEF95B, 80 B) */
void tbc_fn_ef90c(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_c = 0;
    uint16_t uStack_a = 0;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)(0x1a) = 0;
  uStack_a = (uint16_t)(uintptr_t)((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x2e) & 0x80) == 0);
  local_c = 0x6fd;
  tbc_call((const void *)tbc_fn_ead41, 0x80);
  tbc_call((const void *)tbc_diag_exec_send, &local_c,unaff_SS);
  return;
}

/** @brief tbc_fn_ef95c @ e000:f95c (phys 0xEF95C, 0xEF95C..0xEF99C, 65 B) */
void tbc_fn_ef95c(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_c = 0;
    uint16_t uStack_a = 0;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_c;
    (void)uStack_a;
  uStack_a = (uint16_t)(uintptr_t)(*(int *)(uintptr_t)(0x1a) != 0);
  local_c = 0x7fd;
  tbc_call((const void *)tbc_fn_ead60, 0x80);
  tbc_call((const void *)tbc_diag_exec_send, &local_c,unaff_SS);
  return;
}

/** @brief tbc_fn_ef99d @ e000:f99d (phys 0xEF99D, 0xEF99D..0xEF9AC, 16 B) */
void tbc_fn_ef99d(void)
{
  tbc_call((const void *)tbc_fn_efb25);
  tbc_call((const void *)tbc_fn_ef9d6);
  return;
}

/** @brief tbc_diag_extended_enter @ e000:f9ad (phys 0xEF9AD, 0xEF9AD..0xEF9D5, 40 B) */
void tbc_diag_extended_enter(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_c = 0;
    uint8_t uStack_a = 0;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)(0x1c) = 1;
  local_c = 0x313;
  uStack_a = 0x27;
  tbc_call((const void *)tbc_diag_exec_send, &local_c,unaff_SS);
  tbc_call((const void *)tbc_fn_efc8e);
  return;
}

/** @brief tbc_fn_ef9d6 @ e000:f9d6 (phys 0xEF9D6, 0xEF9D6..0xEFB24, 335 B) */
void tbc_fn_ef9d6(void)
{
    char cVar1 = 0;
    uint16_t uVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t local_10 = 0;
    uint8_t uStack_e = 0;
    char cStack_d = 0;
    char cStack_c = 0;
    char cStack_b = 0;
    uint8_t uStack_a = 0;
    (void)cVar1;
    (void)uVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_1e;
    (void)uStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)local_10;
    (void)uStack_e;
    (void)cStack_d;
    (void)cStack_c;
    (void)cStack_b;
    (void)uStack_a;
  local_10 = 0x313;
  uStack_e = 1;
  cStack_d = 0;
  cStack_c = 0;
  cStack_b = 0;
  uStack_a = 0x30;
  uStack_14 = 0;
  do {
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10);
    iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b8c);
    if (*(int *)(uintptr_t)(iVar3 + uStack_14 * 0xc) == 0 && *(int *)(uintptr_t)(iVar3 + uStack_14 * 0xc + 2) == 0) {
      tbc_call((const void *)tbc_diag_exec_send, &local_10,unaff_SS);
      return;
    }
    for (uStack_16 = 0; uStack_16 < 8; uStack_16 = uStack_16 + 1) {
      for (uStack_18 = 0; uStack_18 < 8; uStack_18 = uStack_18 + 1) {
        uVar2 = (uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) +
                                                uStack_14 * 0xc + uStack_16 + 4) * 0xe + uStack_18 +
                                (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4);
        cVar1 = *(char *)(uintptr_t)(uVar2 * 10 + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 8);
        if (uStack_14 < 2) {
          uStack_1e = *(uint16_t *)(uintptr_t)(uVar2 * 0xe + 0x182);
        }
        else {
          if (uStack_14 == 2) {
            uStack_12 = uStack_18;
          }
          else {
            uStack_12 = ((uStack_14 - 2) * 8 + uStack_18) - 6;
          }
          uStack_1e = *(uint16_t *)(uintptr_t)((uStack_12 * 8 + uStack_16) * 0xe + 0x6fa);
        }
        if (((cVar1 == '\x01') || (cVar1 == '4')) &&
           (((0x30 < uStack_1e && (uStack_1e < 0x3a)) || ((0x40 < uStack_1e && (uStack_1e < 0x47))))
           )) {
          cStack_d = (char)uStack_14 + '\x01';
          cStack_c = (char)uStack_16 + '\x01';
          cStack_b = (char)uStack_18 + '\x01';
          uStack_a = (uint8_t)uStack_1e;
          tbc_call((const void *)tbc_diag_exec_send, &local_10,unaff_SS);
          return;
        }
      }
    }
    uStack_14 = uStack_14 + 1;
  } while( true );
}

/** @brief tbc_fn_efb25 @ e000:fb25 (phys 0xEFB25, 0xEFB25..0xEFC8D, 361 B) */
void tbc_fn_efb25(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    int iVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint16_t * puStack_24 = 0;
    int iStack_10 = 0;
    int iStack_e = 0;
    int iStack_c = 0;
    uint16_t * _puStack_24 = 0;
    (void)puVar1;
    (void)uVar2;
    (void)puVar3;
    (void)iVar4;
    (void)iVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)puStack_24;
    (void)iStack_10;
    (void)iStack_e;
    (void)iStack_c;
    (void)_puStack_24;
  iStack_c = 0;
  while (uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(iVar4 + iStack_c * 0xc) != 0 || *(int *)(uintptr_t)(iVar4 + iStack_c * 0xc + 2) != 0) {
    for (iStack_e = 0; iStack_e < 8; iStack_e = iStack_e + 1) {
      for (iStack_10 = 0; iStack_10 < 8; iStack_10 = iStack_10 + 1) {
        if (1 < iStack_c) {
          if (iStack_c == 2) {
            *(int *)(uintptr_t)(0x1e) = iStack_10;
          }
          else {
            *(int *)(uintptr_t)(0x1e) = (iStack_c + -2) * 8 + iStack_10 + -6;
          }
        }
        uVar2 = (uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) +
                                                iStack_c * 0xc + iStack_e + 4) * 0xe + iStack_10 +
                                (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4);
        iVar4 = uVar2 * 10;
        if ((*(char *)(uintptr_t)(iVar4 + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 8) == '4') &&
           (uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b94) >> 0x10),
           iVar5 = (int)*(uint32_t *)(uintptr_t)(0x1b94),
           *(int *)(uintptr_t)(iVar4 + iVar5 + 4) != 0 || *(int *)(uintptr_t)(iVar4 + iVar5 + 6) != 0)) {
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffdf;
          puVar1 = (uint16_t *)(uintptr_t)(iVar4 + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 4);
          (*(tbc_fn_t *)(uintptr_t)*puVar1)();
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
          if (iStack_c < 2) {
            puVar3 = (uint16_t *)(uintptr_t)(uVar2 * 0xe + 0x182);
          }
          else {
            puVar3 = (uint16_t *)(uintptr_t)((*(int *)(uintptr_t)(0x1e) * 8 + iStack_e) * 0xe + 0x6fa);
          }
          _puStack_24 = (uint16_t *)CONCAT22(unaff_DS,puVar3);
          *_puStack_24 = 0x30;
          puVar3[1] = 0;
          puVar3[2] = 0;
          puVar3[3] = 0;
          puVar3[4] = 0;
          puVar3[5] = 0;
          puVar3[6] = 0;
        }
      }
    }
    iStack_c = iStack_c + 1;
  }
  return;
}

/** @brief tbc_fn_efc8e @ e000:fc8e (phys 0xEFC8E, 0xEFC8E..0xEFDAB, 286 B) */
void tbc_fn_efc8e(void)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    uint16_t local_20 = 0;
    uint16_t uStack_1e = 0;
    uint16_t uStack_1c = 0;
    uint16_t uStack_1a = 0;
    uint16_t uStack_18 = 0;
    uint16_t uStack_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    int iStack_10 = 0;
    int iStack_e = 0;
    int iStack_c = 0;
    uint16_t uStack_a = 0;
    (void)puVar1;
    (void)iVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_CS;
    (void)unaff_DS;
    (void)local_20;
    (void)uStack_1e;
    (void)uStack_1c;
    (void)uStack_1a;
    (void)uStack_18;
    (void)uStack_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)iStack_10;
    (void)iStack_e;
    (void)iStack_c;
    (void)uStack_a;
  iStack_c = 0;
  while (uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b8c) >> 0x10),
        iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b8c),
        *(int *)(uintptr_t)(iVar2 + iStack_c * 0xc) != 0 || *(int *)(uintptr_t)(iVar2 + iStack_c * 0xc + 2) != 0) {
    for (iStack_e = 0; iStack_e < 8; iStack_e = iStack_e + 1) {
      for (iStack_10 = 0; iStack_10 < 8; iStack_10 = iStack_10 + 1) {
        uStack_a = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + iStack_c * 0xc + iStack_e + 4);
        uStack_12 = (uint16_t)*(uint8_t *)(uintptr_t)(uStack_a * 0xe + iStack_10 + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4);
        iVar2 = uStack_12 * 10;
        if ((*(char *)(uintptr_t)(iVar2 + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 8) == '\x01') &&
           (uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b94) >> 0x10),
           iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b94),
           *(int *)(uintptr_t)(iVar2 + iVar3 + 4) != 0 || *(int *)(uintptr_t)(iVar2 + iVar3 + 6) != 0)) {
          local_20 = 0x30;
          uStack_1e = 0;
          uStack_1c = 0;
          uStack_1a = 0;
          uStack_18 = 0;
          uStack_16 = 0;
          uStack_14 = 0;
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffdf;
          puVar1 = (uint16_t *)(uintptr_t)(iVar2 + (int)*(uint32_t *)(uintptr_t)(0x1b94) + 4);
          (*(tbc_fn_t *)(uintptr_t)*puVar1)(unaff_CS,&local_20);
          *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
          iVar2 = uStack_12 * 0xe;
          *(uint16_t *)(uintptr_t)(iVar2 + 0x182) = local_20;
          *(uint16_t *)(uintptr_t)(iVar2 + 0x184) = uStack_1e;
          *(uint16_t *)(uintptr_t)(iVar2 + 0x186) = uStack_1c;
          *(uint16_t *)(uintptr_t)(iVar2 + 0x188) = uStack_1a;
          *(uint16_t *)(uintptr_t)(iVar2 + 0x18a) = uStack_18;
          *(uint16_t *)(uintptr_t)(iVar2 + 0x18c) = uStack_16;
          *(uint16_t *)(uintptr_t)(iVar2 + 0x18e) = uStack_14;
        }
        if (*(int *)(uintptr_t)(0x20) == 1) {
          unaff_CS = 0xeee5;
          tbc_call((const void *)tbc_fn_eef44);
        }
      }
    }
    iStack_c = iStack_c + 1;
  }
  return;
}

/** @brief tbc_run_power_on_self_test @ e000:fdac (phys 0xEFDAC, 0xEFDAC..0xEFE52, 167 B) */
void tbc_run_power_on_self_test(void)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    int iStack_18 = 0;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)iStack_18;
  iStack_18 = 0;
  while (uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b84) >> 0x10),
        iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b84),
        *(int *)(uintptr_t)(iVar2 + iStack_18 * 6 + 2) != 0 || *(int *)(uintptr_t)(iVar2 + iStack_18 * 6 + 4) != 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) =
         ~(*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b84) + iStack_18 * 6) + 0x20U);
    puVar1 = (uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b84) + iStack_18 * 6 + 2);
    (*(tbc_fn_t *)(uintptr_t)*puVar1)();
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) =
         ~*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b84) + iStack_18 * 6);
    iStack_18 = iStack_18 + 1;
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
  return;
}

/** @brief tbc_fn_efe53 @ e000:fe53 (phys 0xEFE53, 0xEFE53..0xEFF48, 246 B) */
void tbc_fn_efe53(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int local_5a [38] = {0};
    int * piStack_e = 0;
    uint16_t local_a [4] = {0};
    int * _piStack_e = 0;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_5a;
    (void)piStack_e;
    (void)local_a;
    (void)_piStack_e;
  _piStack_e = (int *)CONCAT22(unaff_SS,local_5a);
  if (*(int *)(uintptr_t)(0x22) != 0) {
    local_a[0] = 0x4fd;
    tbc_call((const void *)tbc_diag_exec_send, local_a,unaff_SS);
    tbc_call((const void *)tbc_diag_exec_recv, (int *)(uintptr_t)(_piStack_e),(int)(uintptr_t)((uint32_t)(uintptr_t)_piStack_e >> 0x10));
    if (*_piStack_e != 0x5fd) {
      tbc_call((const void *)tbc_fn_f04dc);
    }
    tbc_call((const void *)tbc_fn_ead60, 4);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xc2);
    *(uint16_t *)(uintptr_t)(0x0) = *(uint16_t *)(uintptr_t)(iVar2 + 0xc0);
    *(uint16_t *)(uintptr_t)(0x2) = uVar1;
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xc6);
    *(uint16_t *)(uintptr_t)(0x4) = *(uint16_t *)(uintptr_t)(iVar2 + 0xc4);
    *(uint16_t *)(uintptr_t)(0x6) = uVar1;
    *(uint16_t *)(uintptr_t)(0x8) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200);
    *(uint16_t *)(uintptr_t)(0xa) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xd2);
    *(uint16_t *)(uintptr_t)(0xc) = *(uint16_t *)(uintptr_t)(iVar2 + 0xd0);
    *(uint16_t *)(uintptr_t)(0xe) = uVar1;
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    uVar1 = *(uint16_t *)(uintptr_t)(iVar2 + 0xd6);
    *(uint16_t *)(uintptr_t)(0x10) = *(uint16_t *)(uintptr_t)(iVar2 + 0xd4);
    *(uint16_t *)(uintptr_t)(0x12) = uVar1;
    *(uint16_t *)(uintptr_t)(0x14) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8);
    *(uint16_t *)(uintptr_t)(0x16) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 4;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  }
  return;
}

/** @brief tbc_fn_eff49 @ e000:ff49 (phys 0xEFF49, 0xEFF49..0xF0037, 239 B) */
void tbc_fn_eff49(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_c = 0;
    uint16_t local_a [4] = {0};
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uStack_c;
    (void)local_a;
  if (*(int *)(uintptr_t)(0x22) != 0) {
    for (uStack_c = 0; uStack_c < 0xf; uStack_c = uStack_c + 1) {
      tbc_call((const void *)tbc_fn_ea43d, 10);
    }
    uVar1 = *(uint16_t *)(uintptr_t)(0x2);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xc0) = *(uint16_t *)(uintptr_t)(0x0);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xc2) = uVar1;
    uVar1 = *(uint16_t *)(uintptr_t)(0x6);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xc4) = *(uint16_t *)(uintptr_t)(0x4);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xc6) = uVar1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = *(uint16_t *)(uintptr_t)(0x8);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = *(uint16_t *)(uintptr_t)(0xa) | 4;
    uVar1 = *(uint16_t *)(uintptr_t)(0xe);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xd0) = *(uint16_t *)(uintptr_t)(0xc);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xd2) = uVar1;
    uVar1 = *(uint16_t *)(uintptr_t)(0x12);
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
    iVar2 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xd4) = *(uint16_t *)(uintptr_t)(0x10);
    *(uint16_t *)(uintptr_t)(iVar2 + 0xd6) = uVar1;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = *(uint16_t *)(uintptr_t)(0x14);
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = *(uint16_t *)(uintptr_t)(0x16) | 4;
    tbc_call((const void *)tbc_fn_ead41, 4);
    local_a[0] = 0x1fd;
    tbc_call((const void *)tbc_diag_exec_send, local_a,unaff_SS);
    return;
  }
  tbc_call((const void *)tbc_ext_FUN_e000_0036);
  return;
}

/** @brief tbc_fn_f0038 @ f000:0038 (phys 0xF0038, 0xF0038..0xF009E, 103 B) */
uint16_t tbc_fn_f0038(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_18 = 0;
    char cStack_16 = 0;
    uint16_t local_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)uVar1;
    (void)unaff_SS;
    (void)local_18;
    (void)cStack_16;
    (void)local_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
  local_14 = 0x1fe;
  uStack_12 = param_1;
  uStack_10 = param_3;
  uStack_e = param_2;
  uStack_c = param_4;
  tbc_call((const void *)tbc_diag_exec_send, &local_14,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, &local_18,unaff_SS);
  if ((local_18 == 0x1fe) && (cStack_16 == '\x03')) {
    uVar1 = 0;
  }
  else if (local_18 == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f009f @ f009:000f (phys 0xF009F, 0xF009F..0xF0146, 168 B) */
uint16_t tbc_fn_f009f(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,char *param_5)
{
    uint32_t uVar1 = 0;
    char * pcVar2 = 0;
    char * pcVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint8_t bStack_59 = 0;
    char * pcStack_58 = 0;
    int iStack_54 = 0;
    char cStack_52 = 0;
    uint16_t uStack_50 = 0;
    uint16_t uStack_4e = 0;
    int iStack_4c = 0;
    uint16_t uStack_4a = 0;
    uint16_t uStack_46 = 0;
    char acStack_40 [62] = {0};
    char * _pcStack_58 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)pcVar2;
    (void)pcVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)bStack_59;
    (void)pcStack_58;
    (void)iStack_54;
    (void)cStack_52;
    (void)uStack_50;
    (void)uStack_4e;
    (void)iStack_4c;
    (void)uStack_4a;
    (void)uStack_46;
    (void)acStack_40;
    (void)_pcStack_58;
  uStack_50 = 0x2fe;
  uStack_4e = param_2 / 10;
  iStack_4c = 0x2b - param_3 / 0x10;
  uStack_46 = param_4;
  bStack_59 = 0;
  _pcStack_58 = (char *)CONCAT22(unaff_SS,acStack_40);
  do {
    pcVar3 = _pcStack_58;
    pcVar2 = param_5;
    param_5 = (char *)CONCAT22(TBC_HI16(param_5),(char *)(uintptr_t)(param_5) + 1);
    *_pcStack_58 = *pcVar2;
    bStack_59 = bStack_59 + 1;
    uVar1 = (uint32_t)(uintptr_t)_pcStack_58 >> 0x10;
    _pcStack_58 = (char *)CONCAT22((int)(uintptr_t)uVar1,pcStack_58 + 1);
  } while (*pcVar3 != '\0');
  uStack_4a = (uint16_t)(uintptr_t)bStack_59;
  tbc_call((const void *)tbc_diag_exec_send, &uStack_50,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, &iStack_54,unaff_SS);
  if ((iStack_54 == 0x2fe) && (cStack_52 == '\x03')) {
    uVar4 = 0;
  }
  else if (iStack_54 == 0x616) {
    uVar4 = 1;
  }
  else {
    uVar4 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar4;
}

/** @brief tbc_fn_f0147 @ f000:0147 (phys 0xF0147, 0xF0147..0xF01B3, 109 B) */
uint16_t tbc_fn_f0147(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4, uint16_t param_5)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_1a = 0;
    char cStack_18 = 0;
    uint16_t local_16 = 0;
    uint16_t uStack_14 = 0;
    uint16_t uStack_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)uVar1;
    (void)unaff_SS;
    (void)local_1a;
    (void)cStack_18;
    (void)local_16;
    (void)uStack_14;
    (void)uStack_12;
    (void)uStack_10;
    (void)uStack_e;
    (void)uStack_c;
  uStack_12 = param_1;
  uStack_10 = param_3;
  uStack_e = param_2;
  uStack_c = param_4;
  uStack_14 = param_5;
  local_16 = 0x3fe;
  tbc_call((const void *)tbc_diag_exec_send, &local_16,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, &local_1a,unaff_SS);
  if ((local_1a == 0x3fe) && (cStack_18 == '\x03')) {
    uVar1 = 0;
  }
  else if (local_1a == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f01b4 @ f000:01b4 (phys 0xF01B4, 0xF01B4..0xF0211, 94 B) */
uint16_t tbc_fn_f01b4(uint16_t param_1,uint16_t param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)unaff_SS;
    (void)local_12;
    (void)uStack_10;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  local_e = 0x5fb;
  uStack_c = param_1;
  uStack_a = param_2;
  tbc_call((const void *)tbc_diag_exec_send, &local_e,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, &local_12,unaff_SS);
  *param_3 = uStack_10;
  if (local_12 == 0x5fb) {
    uVar1 = 0;
  }
  else if (local_12 == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f0212 @ f000:0212 (phys 0xF0212, 0xF0212..0xF026F, 94 B) */
uint16_t tbc_fn_f0212(uint16_t param_1,uint16_t param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_12 = 0;
    uint16_t uStack_10 = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)unaff_SS;
    (void)local_12;
    (void)uStack_10;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  local_e = 0x3fb;
  uStack_c = param_1;
  uStack_a = param_2;
  tbc_call((const void *)tbc_diag_exec_send, &local_e,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, &local_12,unaff_SS);
  *param_3 = uStack_10;
  if (local_12 == 0x3fb) {
    uVar1 = 0;
  }
  else if (local_12 == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f0270 @ f000:0270 (phys 0xF0270, 0xF0270..0xF02D5, 102 B) */
uint16_t tbc_fn_f0270(uint16_t param_1,uint16_t param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_1a = 0;
    uint8_t bStack_18 = 0;
    uint16_t local_16 = 0;
    uint8_t local_14 [18] = {0};
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)unaff_SS;
    (void)local_1a;
    (void)bStack_18;
    (void)local_16;
    (void)local_14;
  local_16 = 0x7fb;
  tbc_call((const void *)tbc_fn_ea613, local_14,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_send, &local_16,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, &local_1a,unaff_SS);
  *param_3 = (uint16_t)(uintptr_t)bStack_18;
  if (local_1a == 0x7fb) {
    uVar1 = 0;
  }
  else if (local_1a == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f02d6 @ f000:02d6 (phys 0xF02D6, 0xF02D6..0xF031C, 71 B) */
uint16_t tbc_fn_f02d6(void)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_c [5] = {0};
    (void)uVar1;
    (void)unaff_SS;
    (void)local_c;
  local_c[1] = 0x8fb;
  tbc_call((const void *)tbc_diag_exec_send, local_c + 1,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, local_c,unaff_SS);
  if (local_c[0] == 0x8fb) {
    uVar1 = 0;
  }
  else if (local_c[0] == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f031d @ f000:031d (phys 0xF031D, 0xF031D..0xF0337, 27 B) */
uint16_t tbc_fn_f031d(char *param_1)
{
    uint32_t uVar1 = 0;
    char * pcVar2 = 0;
    char * pcVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    char * pcStack_78 = 0;
    int local_74 [27] = {0};
    uint16_t local_3e = 0;
    char local_3c [58] = {0};
    char * _pcStack_78 = 0;
    (void)param_1;
    (void)uVar1;
    (void)pcVar2;
    (void)pcVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)pcStack_78;
    (void)local_74;
    (void)local_3e;
    (void)local_3c;
    (void)_pcStack_78;
  _pcStack_78 = (char *)CONCAT22(unaff_SS,local_3c);
  do {
    pcVar3 = _pcStack_78;
    pcVar2 = param_1;
    uVar1 = (uint32_t)(uintptr_t)_pcStack_78 >> 0x10;
    _pcStack_78 = (char *)CONCAT22((int)(uintptr_t)uVar1,pcStack_78 + 1);
    *pcVar3 = *param_1;
    param_1 = (char *)CONCAT22(TBC_HI16(param_1),(char *)(uintptr_t)(param_1) + 1);
  } while (*pcVar2 != '\0');
  local_3e = 0x9fb;
  tbc_call((const void *)tbc_diag_exec_send, &local_3e,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, local_74,unaff_SS);
  if (local_74[0] == 0x9fb) {
    uVar4 = 0;
  }
  else if (local_74[0] == 0x616) {
    uVar4 = 1;
  }
  else {
    uVar4 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar4;
}

/** @brief tbc_fn_f0338 @ e903:7308 (phys 0xF0338, 0xF0338..0xF038D, 86 B) */
uint16_t tbc_fn_f0338(void)
{
    char * pcVar1 = 0;
    uint8_t in_AL = 0;
    uint16_t uVar2 = 0;
    uint16_t in_DX = 0;
    int unaff_BP = 0;
    uint8_t * unaff_DI = 0;
    uint16_t unaff_SS = 0;
    (void)pcVar1;
    (void)in_AL;
    (void)uVar2;
    (void)in_DX;
    (void)unaff_BP;
    (void)unaff_DI;
    (void)unaff_SS;
  while( true ) {
    *unaff_DI = in_AL;
    pcVar1 = (char *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6);
    *(int *)(uintptr_t)(unaff_BP + 6) = *(int *)(uintptr_t)(unaff_BP + 6) + 1;
    if (*pcVar1 == '\0') break;
    in_DX = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x76) >> 0x10);
    unaff_DI = (uint8_t *)(uintptr_t)(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0x76);
    *(int *)(uintptr_t)(unaff_BP + -0x76) = *(int *)(uintptr_t)(unaff_BP + -0x76) + 1;
    in_AL = *(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6);
  }
  *(uint16_t *)(uintptr_t)(unaff_BP + -0x3c) = 0x9fb;
  tbc_call((const void *)tbc_diag_exec_send, unaff_BP + -0x3c,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, unaff_BP + -0x72,unaff_SS);
  if (*(int *)(uintptr_t)(unaff_BP + -0x72) == 0x9fb) {
    uVar2 = 0;
  }
  else if (*(int *)(uintptr_t)(unaff_BP + -0x72) == 0x616) {
    uVar2 = 1;
  }
  else {
    uVar2 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar2;
}

/** @brief tbc_fn_f038e @ f000:038e (phys 0xF038E, 0xF038E..0xF03DC, 79 B) */
uint16_t tbc_fn_f038e(uint16_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_10 [2] = {0};
    uint16_t local_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_SS;
    (void)local_10;
    (void)local_c;
    (void)uStack_a;
  local_c = 0xcfb;
  uStack_a = param_1;
  tbc_call((const void *)tbc_diag_exec_send, &local_c,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, local_10,unaff_SS);
  if (local_10[0] == 0xcfb) {
    uVar1 = 0;
  }
  else if (local_10[0] == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f03dd @ f000:03dd (phys 0xF03DD, 0xF03DD..0xF042D, 81 B) */
uint16_t tbc_fn_f03dd(uint8_t param_1)
{
    uint16_t uVar1 = 0;
    uint16_t unaff_SS = 0;
    int local_10 [2] = {0};
    uint16_t local_c = 0;
    uint8_t uStack_a = 0;
    (void)param_1;
    (void)uVar1;
    (void)unaff_SS;
    (void)local_10;
    (void)local_c;
    (void)uStack_a;
  local_c = 0xafb;
  uStack_a = param_1;
  tbc_call((const void *)tbc_diag_exec_send, &local_c,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, local_10,unaff_SS);
  if (local_10[0] == 0xafb) {
    uVar1 = 0;
  }
  else if (local_10[0] == 0x616) {
    uVar1 = 1;
  }
  else {
    uVar1 = tbc_call((const void *)tbc_fn_f04dc);
  }
  return uVar1;
}

/** @brief tbc_fn_f042e @ f000:042e (phys 0xF042E, 0xF042E..0xF045D, 48 B) */
uint16_t tbc_fn_f042e(void)
{
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    int local_c [5] = {0};
    (void)unaff_SS;
    (void)unaff_DS;
    (void)local_c;
  if (*(int *)(uintptr_t)(0x20) != 0) {
    tbc_call((const void *)tbc_diag_exec_recv, local_c,unaff_SS);
    if (local_c[0] == 0x616) {
      return 1;
    }
    tbc_call((const void *)tbc_fn_f04dc);
  }
  return 0;
}

/** @brief tbc_fn_f045e @ f000:045e (phys 0xF045E, 0xF045E..0xF0496, 57 B) */
void tbc_fn_f045e(void)
{
    uint16_t unaff_SS = 0;
    int local_10 [2] = {0};
    uint16_t local_c = 0;
    uint8_t uStack_a = 0;
    (void)unaff_SS;
    (void)local_10;
    (void)local_c;
    (void)uStack_a;
  local_c = 0x316;
  uStack_a = 1;
  tbc_call((const void *)tbc_diag_exec_send, &local_c,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, local_10,unaff_SS);
  if (local_10[0] != 0x1fc) {
    tbc_call((const void *)tbc_fn_f04dc);
  }
  return;
}

/** @brief tbc_fn_f0497 @ f000:0497 (phys 0xF0497, 0xF0497..0xF04CB, 53 B) */
void tbc_fn_f0497(void)
{
    uint16_t unaff_SS = 0;
    int local_c [5] = {0};
    (void)unaff_SS;
    (void)local_c;
  local_c[1] = 0x1fc;
  tbc_call((const void *)tbc_diag_exec_send, local_c + 1,unaff_SS);
  tbc_call((const void *)tbc_diag_exec_recv, local_c,unaff_SS);
  if (local_c[0] != 0x616) {
    tbc_call((const void *)tbc_fn_f04dc);
  }
  return;
}

/** @brief tbc_fn_f04cc @ f000:04cc (phys 0xF04CC, 0xF04CC..0xF04DB, 16 B) */
void tbc_fn_f04cc(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffa5;
  return;
}

/** @brief tbc_fn_f04dc @ f000:04dc (phys 0xF04DC, 0xF04DC..0xF04EB, 15 B) */
void tbc_fn_f04dc(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffa9;
  return;
}

/** @brief tbc_diag_init_globals @ f000:04ec (phys 0xF04EC, 0xF04EC..0xF052F, 68 B) */
void tbc_diag_init_globals(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uStack_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uVar4;
    (void)uVar5;
    (void)uVar6;
    (void)uStack_e;
    (void)uStack_c;
    (void)uStack_a;
  tbc_call((const void *)tbc_rom_copy_init_data_upper, 0,0xe006);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1a) = 0xffff;
  tbc_call((const void *)tbc_fn_ead7d);
  tbc_call((const void *)tbc_fn_eb90d);
  *(uint16_t *)(uintptr_t)(0x22) = 0;
  for (uStack_e = 0; uStack_e < 7; uStack_e = uStack_e + 1) {
    for (uStack_a = 0; uStack_a < 8; uStack_a = uStack_a + 1) {
      for (uStack_c = 0; uStack_c < 8; uStack_c = uStack_c + 1) {
        *(uint16_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + uStack_e * 0xc + uStack_a + 4
                                         ) * 0xe + uStack_c + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4) * 0xe
         + 0x182) = 0xffff;
      }
    }
  }
  for (uStack_e = 0; uStack_e < 0x110; uStack_e = uStack_e + 1) {
    *(uint16_t *)(uintptr_t)(uStack_e * 0xe + 0x6fa) = 0xffff;
  }
  uVar4 = *(uint32_t *)(uintptr_t)(0x1b54);
  *(uint16_t *)(uintptr_t)(0x68) = (int)(uintptr_t)uVar4;
  *(uint16_t *)(uintptr_t)(0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  uVar4 = *(uint32_t *)(uintptr_t)(0x1b54);
  *(uint16_t *)(uintptr_t)(0x6c) = (int)(uintptr_t)uVar4;
  *(int *)(uintptr_t)(0x6e) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10) + 0x400;
  uVar4 = *(uint32_t *)(uintptr_t)(0x1b5c);
  *(int *)(uintptr_t)(0xf0) = (int)(uintptr_t)uVar4 + 0x200;
  *(uint16_t *)(uintptr_t)(0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  uVar4 = *(uint32_t *)(uintptr_t)(0x1b5c);
  *(int *)(uintptr_t)(0xf4) = (int)(uintptr_t)uVar4 + 0x204;
  *(uint16_t *)(uintptr_t)(0xf6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  for (uStack_e = 2; uStack_e < 0x22; uStack_e = uStack_e + 1) {
    uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b6c) >> 0x10);
    uVar2 = (uint16_t)*(uint32_t *)(uintptr_t)(0x1b6c);
    uVar6 = 0;
    uVar5 = 0xc;
    tbc_call((const void *)tbc_fn_eae74, 0x4000,0);
    tbc_call((const void *)tbc_fn_eaeb4, uVar5,uVar6);
    uVar4 = tbc_call((const void *)tbc_fn_eade2, uVar2,uVar3);
    iVar1 = uStack_e * 4;
    *(uint16_t *)(uintptr_t)(iVar1 + 0x68) = (int)(uintptr_t)uVar4;
    *(uint16_t *)(uintptr_t)(iVar1 + 0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
    uVar4 = *(uint32_t *)(uintptr_t)(0x1b5c);
    *(int *)(uintptr_t)(iVar1 + 0xf0) = (int)(uintptr_t)uVar4 + (uStack_e + 0xe) * 4 + 0x200;
    *(uint16_t *)(uintptr_t)(iVar1 + 0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  }
  return;
}

/** @brief tbc_fn_f0530 @ e903:7500 (phys 0xF0530, 0xF0530..0xF0642, 275 B) */
void tbc_fn_f0530(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    int unaff_BP = 0;
    int unaff_DI = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_BP;
    (void)unaff_DI;
    (void)uVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
    (void)uVar6;
    (void)uVar7;
  do {
    uVar1 = (uint16_t)*(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b8c) + unaff_DI + *(int *)(uintptr_t)(unaff_BP + -8) + 4);
    *(uint16_t *)(uintptr_t)(unaff_BP + -0xe) = uVar1;
    *(uint16_t *)(uintptr_t)((uint16_t)*(uint8_t *)(uintptr_t)(uVar1 * 0xe + *(int *)(uintptr_t)(unaff_BP + -10) + (int)*(uint32_t *)(uintptr_t)(0x1b90) + 4) * 0xe
     + 0x182) = 0xffff;
    *(int *)(uintptr_t)(unaff_BP + -10) = *(int *)(uintptr_t)(unaff_BP + -10) + 1;
    while (7 < *(int *)(uintptr_t)(unaff_BP + -10)) {
      *(int *)(uintptr_t)(unaff_BP + -8) = *(int *)(uintptr_t)(unaff_BP + -8) + 1;
      while (7 < *(int *)(uintptr_t)(unaff_BP + -8)) {
        *(int *)(uintptr_t)(unaff_BP + -0xc) = *(int *)(uintptr_t)(unaff_BP + -0xc) + 1;
        if (6 < *(int *)(uintptr_t)(unaff_BP + -0xc)) {
          *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) = 0;
          while (*(int *)(uintptr_t)(unaff_BP + -0xc) < 0x110) {
            *(uint16_t *)(uintptr_t)(*(int *)(uintptr_t)(unaff_BP + -0xc) * 0xe + 0x6fa) = 0xffff;
            *(int *)(uintptr_t)(unaff_BP + -0xc) = *(int *)(uintptr_t)(unaff_BP + -0xc) + 1;
          }
          uVar5 = *(uint32_t *)(uintptr_t)(0x1b54);
          *(uint16_t *)(uintptr_t)(0x68) = (int)(uintptr_t)uVar5;
          *(uint16_t *)(uintptr_t)(0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
          uVar5 = *(uint32_t *)(uintptr_t)(0x1b54);
          *(uint16_t *)(uintptr_t)(0x6c) = (int)(uintptr_t)uVar5;
          *(int *)(uintptr_t)(0x6e) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10) + 0x400;
          uVar5 = *(uint32_t *)(uintptr_t)(0x1b5c);
          *(int *)(uintptr_t)(0xf0) = (int)(uintptr_t)uVar5 + 0x200;
          *(uint16_t *)(uintptr_t)(0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
          uVar5 = *(uint32_t *)(uintptr_t)(0x1b5c);
          *(int *)(uintptr_t)(0xf4) = (int)(uintptr_t)uVar5 + 0x204;
          *(uint16_t *)(uintptr_t)(0xf6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
          *(uint16_t *)(uintptr_t)(unaff_BP + -0xc) = 2;
          while (*(int *)(uintptr_t)(unaff_BP + -0xc) < 0x22) {
            uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b6c) >> 0x10);
            uVar3 = (uint16_t)*(uint32_t *)(uintptr_t)(0x1b6c);
            uVar7 = 0;
            uVar6 = 0xc;
            tbc_call((const void *)tbc_fn_eae74, 0x4000,0);
            tbc_call((const void *)tbc_fn_eaeb4, uVar6,uVar7);
            uVar5 = tbc_call((const void *)tbc_fn_eade2, uVar3,uVar4);
            iVar2 = *(int *)(uintptr_t)(unaff_BP + -0xc) * 4;
            *(uint16_t *)(uintptr_t)(iVar2 + 0x68) = (int)(uintptr_t)uVar5;
            *(uint16_t *)(uintptr_t)(iVar2 + 0x6a) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
            uVar5 = *(uint32_t *)(uintptr_t)(0x1b5c);
            *(int *)(uintptr_t)(iVar2 + 0xf0) = (int)(uintptr_t)uVar5 + (*(int *)(uintptr_t)(unaff_BP + -0xc) + 0xe) * 4 + 0x200;
            *(uint16_t *)(uintptr_t)(iVar2 + 0xf2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
            *(int *)(uintptr_t)(unaff_BP + -0xc) = *(int *)(uintptr_t)(unaff_BP + -0xc) + 1;
          }
          return;
        }
        *(uint16_t *)(uintptr_t)(unaff_BP + -8) = 0;
      }
      *(uint16_t *)(uintptr_t)(unaff_BP + -10) = 0;
    }
    unaff_DI = *(int *)(uintptr_t)(unaff_BP + -0xc) * 0xc;
  } while( true );
}

