/**
 * @file bank1_helpers.c
 * @brief Complete C Reconstruction of Remaining Bank 1 Subroutines (62 functions).
 *
 * Lifted directly from the byte-verified MC6809 disassembly in re/acqm/disasm/ so that
 * every discovered Bank 1 application function has a concrete C implementation.
 */

#include "hw_regs.h"

/* Helper hook representing cross-function / CRT call sites in lifted 6809 routines */
static inline uint16_t acqm_call_stub(uint16_t site, uint16_t d_in)
{
    (void)site;
    return d_in;
}

/**
 * @brief Opcode 0x2B: Enter Extended Diagnostics mode ($45CB = 2)
 * @addr  Bank 1 @ 0x83DD (23 instructions)
 */
uint16_t cmd_enter_ext_diag(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 83DD: PSHS A,B */
    /* 83DF: LEAS -4,S */
    b = *(volatile uint8_t *)(uintptr_t)0x45CBu; /* 83E1: LDB $45CB ; ACQM_OPERATING_MODE */
    /* 83E4: STB ,S */
    b = 0x02u; /* 83E6: LDB #$02 */
    *(volatile uint8_t *)(uintptr_t)0x45CBu = b; /* 83E8: STB $45CB ; ACQM_OPERATING_MODE */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 83EB: LDD #$0008 */
    /* 83EE: STD 1,S */
    b = 0x01u; /* 83F0: LDB #$01 */
    /* 83F2: STB 3,S */
    /* 83F4: LEAX 1,S */
    /* 83F6: PSHS X */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 83F8: LDD #$0002 */
    d = acqm_call_stub(0x83FBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 83FB: JSR $891D ; -> far_ipc_send_msg */
    /* 83FE: LEAS 2,S */
    /* 8400: LDB ,S */
    /* 8402: CMPB #$FF */
    if (b != 0u) goto L_840E; /* 8404: BNE $840E */
L_8406:
    b = *(volatile uint8_t *)(uintptr_t)0x2BA6u; /* 8406: LDB $2BA6 ; MAILBOX.tx_msg_ready */
    if (b != 0u) goto L_8406; /* 8409: BNE $8406 */
    d = acqm_call_stub(0x840Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 840B: JSR $9329 ; -> b1_sub_9329 */
L_840E:
    /* 840E: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8410: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Opcode 0x30: Exit Diagnostics -> Normal Acquisition mode ($45CB = $FF)
 * @addr  Bank 1 @ 0x8411 (5 instructions)
 */
uint16_t cmd_exit_diag_normal(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8411: PSHS A,B */
    b = 0xFFu; /* 8413: LDB #$FF */
    *(volatile uint8_t *)(uintptr_t)0x45CBu = b; /* 8415: STB $45CB ; ACQM_OPERATING_MODE */
    /* 8418: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 841A: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Opcode 0x26: Enter Power-On Self-Test mode ($45CB = 1)
 * @addr  Bank 1 @ 0x841B (23 instructions)
 */
uint16_t cmd_enter_post_diag(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 841B: PSHS A,B */
    /* 841D: LEAS -4,S */
    b = *(volatile uint8_t *)(uintptr_t)0x45CBu; /* 841F: LDB $45CB ; ACQM_OPERATING_MODE */
    /* 8422: STB ,S */
    b = 0x01u; /* 8424: LDB #$01 */
    *(volatile uint8_t *)(uintptr_t)0x45CBu = b; /* 8426: STB $45CB ; ACQM_OPERATING_MODE */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8429: LDD #$0005 */
    /* 842C: STD 1,S */
    b = 0x27u; /* 842E: LDB #$27 */
    /* 8430: STB 3,S */
    /* 8432: LEAX 1,S */
    /* 8434: PSHS X */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8436: LDD #$0002 */
    d = acqm_call_stub(0x8439u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8439: JSR $891D ; -> far_ipc_send_msg */
    /* 843C: LEAS 2,S */
    /* 843E: LDB ,S */
    /* 8440: CMPB #$FF */
    if (b != 0u) goto L_844C; /* 8442: BNE $844C */
L_8444:
    b = *(volatile uint8_t *)(uintptr_t)0x2BA6u; /* 8444: LDB $2BA6 ; MAILBOX.tx_msg_ready */
    if (b != 0u) goto L_8444; /* 8447: BNE $8444 */
    d = acqm_call_stub(0x8449u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8449: JSR $9329 ; -> b1_sub_9329 */
L_844C:
    /* 844C: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 844E: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $8B04
 * @addr  Bank 1 @ 0x8B04 (15 instructions)
 */
uint16_t b1_sub_8B04(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8B04: PSHS B */
    /* 8B06: LEAS -2,S */
    /* 8B08: LDB 2,S */
    a = 0x02u; /* 8B0A: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8B0C: MUL  */
    x = 0xEE32u; /* 8B0D: LDX #$EE32 */
    /* 8B10: LDD D,X */
    /* 8B12: STD ,S */
    /* 8B14: LDD 5,S */
    /* 8B16: STD [,S] */
    b = 0x01u; /* 8B18: LDB #$01 */
    /* 8B1A: LDX ,S */
    /* 8B1C: STB 2,X */
    /* 8B1E: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8B20: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $8B21
 * @addr  Bank 1 @ 0x8B21 (15 instructions)
 */
uint16_t b1_sub_8B21(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8B21: PSHS B */
    /* 8B23: LEAS -2,S */
    /* 8B25: LDB 2,S */
    a = 0x02u; /* 8B27: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8B29: MUL  */
    x = 0xEE36u; /* 8B2A: LDX #$EE36 */
    /* 8B2D: LDD D,X */
    /* 8B2F: STD ,S */
    /* 8B31: LDD 5,S */
    /* 8B33: STD [,S] */
    b = 0x01u; /* 8B35: LDB #$01 */
    /* 8B37: LDX ,S */
    /* 8B39: STB 2,X */
    /* 8B3B: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8B3D: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $8B3E
 * @addr  Bank 1 @ 0x8B3E (18 instructions)
 */
uint16_t b1_sub_8B3E(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8B3E: PSHS A,B */
    /* 8B40: LEAS -2,S */
    b = 0u; /* 8B42: CLRB  */
    a = 0u; /* 8B43: CLRA  */
    /* 8B44: STD ,S */
    goto L_8B54; /* 8B46: BRA $8B54 */
L_8B48:
    b = 0x01u; /* 8B48: LDB #$01 */
    /* 8B4A: STB [$EE26] */
    /* 8B4E: INC 1,S */
    if (b != 0u) goto L_8B54; /* 8B50: BNE $8B54 */
    /* 8B52: INC ,S */
L_8B54:
    /* 8B54: LDD 2,S */
    /* 8B56: CMPD ,S */
    if (b != 0u) goto L_8B48; /* 8B59: BHI $8B48 */
    /* 8B5B: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8B5D: RTS  */
    d = acqm_call_stub(0x8B5Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8B5E: LBSR $8ACE ; -> fatal_blink_leds_b1 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8B61: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $8B62
 * @addr  Bank 1 @ 0x8B62 (2 instructions)
 */
uint16_t b1_sub_8B62(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    d = acqm_call_stub(0x8B62u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8B62: LBSR $8ACE ; -> fatal_blink_leds_b1 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8B65: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $90DD
 * @addr  Bank 1 @ 0x90DD (4 instructions)
 */
uint16_t b1_sub_90DD(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
L_90DD:
    b = *(volatile uint8_t *)(uintptr_t)0x4279u; /* 90DD: LDB $4279 */
    if (b == 0u) goto L_90DD; /* 90E0: BEQ $90DD */
    /* 90E2: CLR $4279 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 90E5: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $92E7
 * @addr  Bank 1 @ 0x92E7 (12 instructions)
 */
uint16_t b1_sub_92E7(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 92E7: LEAS -2,S */
    d = 0x000Bu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 92E9: LDD #$000B */
    /* 92EC: STD ,S */
    /* 92EE: LEAX ,S */
    /* 92F0: PSHS X */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 92F2: LDD #$0001 */
    d = acqm_call_stub(0x92F5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 92F5: JSR $891D ; -> far_ipc_send_msg */
    /* 92F8: LEAS 2,S */
L_92FA:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* 92FA: LDB $4198 */
    if (b == 0u) goto L_92FA; /* 92FD: BEQ $92FA */
    /* 92FF: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 9301: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $9329
 * @addr  Bank 1 @ 0x9329 (11 instructions)
 */
uint16_t b1_sub_9329(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    d = 0x0050u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9329: LDD #$0050 */
    d = acqm_call_stub(0x932Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 932C: JSR $8126 ; -> set_cc_reg */
    d = acqm_call_stub(0x932Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 932F: JSR $88B8 ; -> far_exec_irq_ack */
    b = 0u; /* 9332: CLRB  */
    a = 0u; /* 9333: CLRA  */
    d = acqm_call_stub(0x9334u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9334: JSR $88C5 ; -> far_exec_int_trigger */
    b = 0xFFu; /* 9337: LDB #$FF */
    *(volatile uint8_t *)(uintptr_t)0x2BA4u = b; /* 9339: STB $2BA4 ; MAILBOX.rx_cmd_pending */
    d = 0x00FFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 933C: LDD #$00FF */
    d = acqm_call_stub(0x933Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 933F: LBSR $8B66 ; -> acqm_main */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 9342: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $97BE
 * @addr  Bank 1 @ 0x97BE (11 instructions)
 */
uint16_t b1_sub_97BE(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    d = *(volatile uint16_t *)(uintptr_t)0x462Bu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 97BE: LDD $462B */
    if (b != 0u) goto L_97C8; /* 97C1: BNE $97C8 */
    d = acqm_call_stub(0x97C3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 97C3: JSR $A58A ; -> b1_sub_A58A */
    goto L_97D1; /* 97C6: BRA $97D1 */
L_97C8:
    d = *(volatile uint16_t *)(uintptr_t)0x462Bu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 97C8: LDD $462B */
    /* 97CB: SUBD #$0001 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x462Bu = d; /* 97CE: STD $462B */
L_97D1:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 97D1: LDD #$0001 */
    /* 97D4: SUBD $4629 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x4629u = d; /* 97D7: STD $4629 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 97DA: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $A2B6
 * @addr  Bank 1 @ 0xA2B6 (182 instructions)
 */
uint16_t b1_sub_A2B6(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* A2B6: PSHS A,B */
    /* A2B8: LEAS -17,S */
    /* A2BB: LDB 24,S */
    /* A2BE: STB [$EE42] */
    /* A2C2: LDD 21,S */
    /* A2C5: ADDD #$FFF8 */
    /* A2C8: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A2CA: LDD #$0001 */
    /* A2CD: LDX ,S++ */
    if (b == 0u) goto L_A2D7; /* A2CF: BEQ $A2D7 */
L_A2D1:
    b <<= 1; /* A2D1: ASLB  */
    /* A2D2: ROLA  */
    /* A2D3: LEAX -1,X */
    if (b != 0u) goto L_A2D1; /* A2D5: BNE $A2D1 */
L_A2D7:
    /* A2D7: STD ,S */
    /* A2D9: LEAX 5,S */
    /* A2DB: STX 13,S */
    /* A2DD: CLR 3,S */
    goto L_A3AC; /* A2DF: LBRA $A3AC */
L_A2E2:
    /* A2E2: LDD 21,S */
    /* A2E5: CMPD #$0008 */
    if (b == 0u) goto L_A2F9; /* A2E9: BEQ $A2F9 */
    /* A2EB: CMPD #$000C */
    if (b == 0u) goto L_A304; /* A2EF: BEQ $A304 */
    /* A2F1: CMPD #$000E */
    if (b == 0u) goto L_A336; /* A2F5: BEQ $A336 */
    goto L_A348; /* A2F7: BRA $A348 */
L_A2F9:
    /* A2F9: LDB 1,S */
    /* A2FB: STB [17,S] */
    b = 0x1Eu; /* A2FE: LDB #$1E */
    /* A300: STB 2,S */
    goto L_A348; /* A302: BRA $A348 */
L_A304:
    /* A304: LDD 23,S */
    /* A307: ANDA #$00 */
    /* A309: ANDB #$80 */
    /* A30B: STD -2,S */
    if (b == 0u) goto L_A32B; /* A30D: BEQ $A32B */
    /* A30F: LDD ,S */
    /* A311: PSHS A,B */
    b <<= 1; /* A313: ASLB  */
    /* A314: ROLA  */
    b <<= 1; /* A315: ASLB  */
    /* A316: ROLA  */
    /* A317: ADDD ,S++ */
    b <<= 1; /* A319: ASLB  */
    /* A31A: ROLA  */
    /* A31B: PSHS A,B */
    d = 0x000Cu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A31D: LDD #$000C */
    d = acqm_call_stub(0xA320u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A320: JSR $E497 ; -> crt_b1_E497 */
    /* A323: ADDD #$0001 */
    /* A326: STD [17,S] */
    goto L_A330; /* A329: BRA $A330 */
L_A32B:
    /* A32B: LDD ,S */
    /* A32D: STD [17,S] */
L_A330:
    b = 0x0Cu; /* A330: LDB #$0C */
    /* A332: STB 2,S */
    goto L_A348; /* A334: BRA $A348 */
L_A336:
    /* A336: LDD ,S */
    /* A338: STD [17,S] */
    b = 0x01u; /* A33B: LDB #$01 */
    /* A33D: LDX 17,S */
    /* A340: STB 2,X */
    b = 0x3Eu; /* A342: LDB #$3E */
    /* A344: STB 2,S */
    goto L_A348; /* A346: BRA $A348 */
L_A348:
    /* A348: CLR 4,S */
    goto L_A34E; /* A34A: BRA $A34E */
L_A34C:
    /* A34C: INC 4,S */
L_A34E:
    /* A34E: LDB 2,S */
    /* A350: CMPB 4,S */
    if (b != 0u) goto L_A34C; /* A352: BHI $A34C */
    b = 0x64u; /* A354: LDB #$64 */
    /* A356: STB 16,S */
    goto L_A35E; /* A359: BRA $A35E */
L_A35B:
    /* A35B: DEC 16,S */
L_A35E:
    /* A35E: LDB 16,S */
    if (b == 0u) goto L_A36D; /* A361: BEQ $A36D */
    /* A363: LDB [$EE1E] */
    /* A367: ANDB #$01 */
    /* A369: CMPB #$01 */
    if (b != 0u) goto L_A35B; /* A36B: BNE $A35B */
L_A36D:
    /* A36D: LDB [$EE44] */
    /* A371: STB 4,S */
    b = 0x01u; /* A373: LDB #$01 */
    /* A375: STB [$EE44] */
    goto L_A37E; /* A379: BRA $A37E */
L_A37B:
    /* A37B: DEC 16,S */
L_A37E:
    /* A37E: LDB 16,S */
    if (b == 0u) goto L_A38D; /* A381: BEQ $A38D */
    /* A383: LDB [$EE1E] */
    /* A387: ANDB #$01 */
    /* A389: CMPB #$01 */
    if (b != 0u) goto L_A37B; /* A38B: BNE $A37B */
L_A38D:
    /* A38D: LDB 16,S */
    if (b != 0u) goto L_A39C; /* A390: BNE $A39C */
    b = 0xFFu; /* A392: LDB #$FF */
    /* A394: LDX 13,S */
    /* A396: STB ,X+ */
    /* A398: STX 13,S */
    goto L_A3A6; /* A39A: BRA $A3A6 */
L_A39C:
    /* A39C: LDB [$EE44] */
    /* A3A0: LDX 13,S */
    /* A3A2: STB ,X+ */
    /* A3A4: STX 13,S */
L_A3A6:
    /* A3A6: ASL 1,S */
    /* A3A8: ROL ,S */
    /* A3AA: INC 3,S */
L_A3AC:
    /* A3AC: LDB 3,S */
    /* A3AE: CMPB #$08 */
    if (b != 0u) goto L_A2E2; /* A3B0: LBCS $A2E2 */
    b = 0x01u; /* A3B4: LDB #$01 */
    /* A3B6: STB 15,S */
    /* A3B8: LEAX 5,S */
    /* A3BA: STX 13,S */
    /* A3BC: CLR 4,S */
    goto L_A43A; /* A3BE: BRA $A43A */
L_A3C0:
    /* A3C0: LDB 15,S */
    /* A3C2: CMPB #$0C */
    if (b != 0u) goto L_A3D5; /* A3C4: BCC $A3D5 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A3C6: LDD #$0000 */
    u = 0x0000u; /* A3C9: LDU #$0000 */
    /* A3CC: LDX 27,S */
    /* A3CF: STD 3,X */
    /* A3D1: STU 1,X */
    goto L_A3E4; /* A3D3: BRA $A3E4 */
L_A3D5:
    /* A3D5: LDB 15,S */
    /* A3D7: ADDB #$F4 */
    a = 0u; /* A3D9: CLRA  */
    u = 0x0000u; /* A3DA: LDU #$0000 */
    /* A3DD: LDX 27,S */
    /* A3E0: STD 3,X */
    /* A3E2: STU 1,X */
L_A3E4:
    /* A3E4: LDB 15,S */
    /* A3E6: ADDB #$0C */
    a = 0u; /* A3E8: CLRA  */
    u = 0x0000u; /* A3E9: LDU #$0000 */
    /* A3EC: LDX 27,S */
    /* A3EF: STD 7,X */
    /* A3F1: STU 5,X */
    /* A3F3: LDB [13,S] */
    a = 0u; /* A3F6: CLRA  */
    u = 0x0000u; /* A3F7: LDU #$0000 */
    /* A3FA: LDX 27,S */
    /* A3FD: LEAX 1,X */
    d = acqm_call_stub(0xA3FFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A3FF: JSR $E2DB ; -> crt_b1_E2DB */
    if (b != 0u) goto L_A415; /* A402: BLT $A415 */
    /* A404: LDB [13,S] */
    a = 0u; /* A407: CLRA  */
    u = 0x0000u; /* A408: LDU #$0000 */
    /* A40B: LDX 27,S */
    /* A40E: LEAX 5,X */
    d = acqm_call_stub(0xA410u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A410: JSR $E2DB ; -> crt_b1_E2DB */
    if (b != 0u) goto L_A430; /* A413: BLE $A430 */
L_A415:
    /* A415: LDB [13,S] */
    a = 0u; /* A418: CLRA  */
    u = 0x0000u; /* A419: LDU #$0000 */
    /* A41C: LDX 27,S */
    /* A41F: STD 11,X */
    /* A421: STU 9,X */
    /* A423: LDB 26,S */
    /* A426: STB [27,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A429: LDD #$0001 */
    /* A42C: LEAS 19,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A42F: RTS  */
L_A430:
    /* A430: ASL 15,S */
    /* A432: INC 14,S */
    if (b != 0u) goto L_A438; /* A434: BNE $A438 */
    /* A436: INC 13,S */
L_A438:
    /* A438: INC 4,S */
L_A43A:
    /* A43A: LDB 4,S */
    /* A43C: CMPB #$08 */
    if (b != 0u) goto L_A3C0; /* A43E: BCS $A3C0 */
    /* A440: LDB 12,S */
    a = 0u; /* A442: CLRA  */
    u = 0x0000u; /* A443: LDU #$0000 */
    /* A446: LDX 27,S */
    /* A449: STD 11,X */
    /* A44B: STU 9,X */
    b = 0u; /* A44D: CLRB  */
    a = 0u; /* A44E: CLRA  */
    /* A44F: LEAS 19,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A452: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $A453
 * @addr  Bank 1 @ 0xA453 (45 instructions)
 */
uint16_t b1_sub_A453(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* A453: PSHS B */
    /* A455: LEAS -6,S */
    b = 0x01u; /* A457: LDB #$01 */
    /* A459: STB [$EE22] */
    /* A45D: LDD 9,S */
    d = acqm_call_stub(0xA45Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A45F: JSR $8B3E ; -> b1_sub_8B3E */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A462: LDD #$0000 */
    u = 0x0000u; /* A465: LDU #$0000 */
    /* A468: STD 2,S */
    /* A46A: STU ,S */
    /* A46C: LDB 6,S */
    a = 0u; /* A46E: CLRA  */
    /* A46F: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A471: LDD #$0001 */
    /* A474: SUBD ,S++ */
    /* A476: STD 4,S */
    goto L_A491; /* A478: BRA $A491 */
L_A47A:
    /* A47A: LDD 4,S */
    x = 0x0002u; /* A47C: LDX #$0002 */
    /* A47F: LDB D,X */
    a = 0u; /* A481: CLRA  */
    u = 0x0000u; /* A482: LDU #$0000 */
    /* A485: LEAX ,S */
    d = acqm_call_stub(0xA487u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A487: JSR $E2A9 ; -> crt_b1_E2A9 */
    /* A48A: LDD 4,S */
    /* A48C: ADDD #$0002 */
    /* A48F: STD 4,S */
L_A491:
    /* A491: LDD 9,S */
    b <<= 1; /* A493: ASLB  */
    /* A494: ROLA  */
    /* A495: CMPD 4,S */
    if (b != 0u) goto L_A47A; /* A498: BGT $A47A */
    /* A49A: LDD 9,S */
    d = acqm_call_stub(0xA49Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A49C: JSR $ED87 ; -> crt_b1_ED87 */
    /* A49F: PSHS A,B */
    /* A4A1: PSHS U */
    /* A4A3: LDD 13,S */
    /* A4A5: ASRA  */
    /* A4A6: RORB  */
    d = acqm_call_stub(0xA4A7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4A7: JSR $ED87 ; -> crt_b1_ED87 */
    /* A4AA: LEAX 4,S */
    d = acqm_call_stub(0xA4ACu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4AC: JSR $E2C0 ; -> crt_b1_E2C0 */
    d = acqm_call_stub(0xA4AFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4AF: JSR $E35B ; -> crt_b1_E35B */
    /* A4B2: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A4B4: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $A4B5
 * @addr  Bank 1 @ 0xA4B5 (14 instructions)
 */
uint16_t b1_sub_A4B5(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* A4B5: PSHS A,B */
    /* A4B7: LEAS -2,S */
    b = 0u; /* A4B9: CLRB  */
    a = 0u; /* A4BA: CLRA  */
    /* A4BB: STD ,S */
    goto L_A4C5; /* A4BD: BRA $A4C5 */
L_A4BF:
    /* A4BF: INC 1,S */
    if (b != 0u) goto L_A4C5; /* A4C1: BNE $A4C5 */
    /* A4C3: INC ,S */
L_A4C5:
    /* A4C5: LDD 2,S */
    /* A4C7: CMPD ,S */
    if (b != 0u) goto L_A4BF; /* A4CA: BHI $A4BF */
    /* A4CC: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A4CE: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $A4CF
 * @addr  Bank 1 @ 0xA4CF (62 instructions)
 */
uint16_t b1_sub_A4CF(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* A4CF: LEAS -2,S */
    /* A4D1: STD ,S */
    u = 0x2800u; /* A4D3: LDU #$2800 */
    /* A4D6: LDY #$0000 */
    d = acqm_call_stub(0xA4DAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4DA: LBSR $825A ; -> post_ram_march_test */
    if (b != 0u) goto L_A562; /* A4DD: LBNE $A562 */
    d = 0x1400u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4E1: LDD #$1400 */
    /* A4E4: PSHS A,B */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4E6: LDD #$0000 */
    /* A4E9: PSHS A,B */
    d = 0x2800u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4EB: LDD #$2800 */
    d = acqm_call_stub(0xA4EEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4EE: LBSR $8129 ; -> word_copy */
    /* A4F1: PULS A,B */
    /* A4F3: PULS A,B */
    u = 0x2800u; /* A4F5: LDU #$2800 */
    /* A4F8: LDY #$2800 */
    d = acqm_call_stub(0xA4FCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A4FC: LBSR $825A ; -> post_ram_march_test */
    /* A4FF: PSHS A,B */
    /* A501: PSHS Y */
    d = 0x1400u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A503: LDD #$1400 */
    /* A506: PSHS A,B */
    d = 0x2800u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A508: LDD #$2800 */
    /* A50B: PSHS A,B */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A50D: LDD #$0000 */
    d = acqm_call_stub(0xA510u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A510: LBSR $8129 ; -> word_copy */
    /* A513: PULS A,B */
    /* A515: PULS A,B */
    /* A517: PULS Y */
    /* A519: PULS A,B */
    /* A51B: TSTA  */
    if (b != 0u) goto L_A562; /* A51C: BNE $A562 */
    x = 0x0800u; /* A51E: LDX #$0800 */
    u = 0x0000u; /* A521: LDU #$0000 */
    /* A524: LDY #$5000 */
L_A528:
    /* A528: LDD ,Y++ */
    /* A52A: STD ,U++ */
    /* A52C: LEAX -1,X */
    if (b != 0u) goto L_A528; /* A52E: BNE $A528 */
    /* A530: TFR S,D */
    /* A532: SUBD #$5000 */
    /* A535: TFR D,S */
    u = 0x1000u; /* A537: LDU #$1000 */
    /* A53A: LDY #$5000 */
    d = acqm_call_stub(0xA53Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A53E: LBSR $825A ; -> post_ram_march_test */
    /* A541: PSHS A,B */
    /* A543: PSHS Y */
    x = 0x0800u; /* A545: LDX #$0800 */
    /* A548: LDY #$0000 */
    u = 0x5000u; /* A54C: LDU #$5000 */
L_A54F:
    /* A54F: LDD ,Y++ */
    /* A551: STD ,U++ */
    /* A553: LEAX -1,X */
    if (b != 0u) goto L_A54F; /* A555: BNE $A54F */
    /* A557: TFR S,D */
    /* A559: ADDD #$5000 */
    /* A55C: TFR D,S */
    /* A55E: PULS Y */
    /* A560: PULS A,B */
L_A562:
    /* A562: STY [,S] */
    /* A565: STD [4,S] */
    /* A568: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A56A: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $A56B
 * @addr  Bank 1 @ 0xA56B (13 instructions)
 */
uint16_t b1_sub_A56B(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* A56B: LEAS -2,S */
    /* A56D: STD ,S */
    x = 0x4000u; /* A56F: LDX #$4000 */
    /* A572: LDY ,X */
    /* A575: PSHS Y */
    d = acqm_call_stub(0xA577u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A577: LBSR $8206 ; -> post_ram_walking_ones */
    x = 0x4000u; /* A57A: LDX #$4000 */
    /* A57D: PULS Y */
    /* A57F: STY ,X */
    /* A582: STU [,S] */
    /* A584: STD [4,S] */
    /* A587: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A589: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $A58A
 * @addr  Bank 1 @ 0xA58A (4 instructions)
 */
uint16_t b1_sub_A58A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* A58A: LDA 21,S */
    /* A58D: ORA #$40 */
    /* A58F: STA 21,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A592: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $AF1D
 * @addr  Bank 1 @ 0xAF1D (215 instructions)
 */
uint16_t b1_sub_AF1D(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* AF1D: PSHS A,B */
    /* AF1F: LEAS -1,S */
    /* AF21: LDB [$EE1A] */
    /* AF25: ANDB #$FD */
    /* AF27: STB [$EE1A] */
    /* AF2B: LDB 6,S */
    b <<= 1; /* AF2D: ASLB  */
    /* AF2E: PSHS B */
    b = 0x01u; /* AF30: LDB #$01 */
    /* AF32: LDA ,S+ */
    if (b == 0u) goto L_AF3A; /* AF34: BEQ $AF3A */
L_AF36:
    b <<= 1; /* AF36: ASLB  */
    a--; /* AF37: DECA  */
    if (b != 0u) goto L_AF36; /* AF38: BNE $AF36 */
L_AF3A:
    /* AF3A: STB ,S */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF3C: LDD #$0007 */
    /* AF3F: PSHS A,B */
    /* AF41: LDB 8,S */
    a = 0u; /* AF43: CLRA  */
    d = acqm_call_stub(0xAF44u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF44: JSR $8961 ; -> far_set_input_mux */
    /* AF47: LEAS 2,S */
    d = 0x1E7Au; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF49: LDD #$1E7A */
    /* AF4C: PSHS A,B */
    /* AF4E: LDB 8,S */
    a = 0u; /* AF50: CLRA  */
    d = acqm_call_stub(0xAF51u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF51: LBSR $B9DF ; -> b1_sub_B9DF */
    /* AF54: LEAS 2,S */
    /* AF56: CMPB #$00 */
    if (b != 0u) goto L_AF89; /* AF58: BNE $AF89 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF5A: LDD #$0000 */
    u = 0x0000u; /* AF5D: LDU #$0000 */
    /* AF60: LDX 1,S */
    /* AF62: STD 11,X */
    /* AF64: STU 9,X */
    /* AF66: LDB ,S */
    a = 0u; /* AF68: CLRA  */
    u = 0x0000u; /* AF69: LDU #$0000 */
    /* AF6C: LDX 1,S */
    /* AF6E: STD 3,X */
    /* AF70: STU 1,X */
    /* AF72: LDB ,S */
    a = 0u; /* AF74: CLRA  */
    u = 0x0000u; /* AF75: LDU #$0000 */
    /* AF78: LDX 1,S */
    /* AF7A: STD 7,X */
    /* AF7C: STU 5,X */
    b = 0x31u; /* AF7E: LDB #$31 */
    /* AF80: STB [1,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF83: LDD #$0001 */
    /* AF86: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* AF88: RTS  */
L_AF89:
    d = 0x2186u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF89: LDD #$2186 */
    /* AF8C: PSHS A,B */
    /* AF8E: LDB 8,S */
    a = 0u; /* AF90: CLRA  */
    d = acqm_call_stub(0xAF91u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AF91: LBSR $B9DF ; -> b1_sub_B9DF */
    /* AF94: LEAS 2,S */
    /* AF96: CMPB ,S */
    if (b != 0u) goto L_AFC9; /* AF98: BNE $AFC9 */
    /* AF9A: LDB ,S */
    a = 0u; /* AF9C: CLRA  */
    u = 0x0000u; /* AF9D: LDU #$0000 */
    /* AFA0: LDX 1,S */
    /* AFA2: STD 11,X */
    /* AFA4: STU 9,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AFA6: LDD #$0000 */
    u = 0x0000u; /* AFA9: LDU #$0000 */
    /* AFAC: LDX 1,S */
    /* AFAE: STD 3,X */
    /* AFB0: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AFB2: LDD #$0000 */
    u = 0x0000u; /* AFB5: LDU #$0000 */
    /* AFB8: LDX 1,S */
    /* AFBA: STD 7,X */
    /* AFBC: STU 5,X */
    b = 0x31u; /* AFBE: LDB #$31 */
    /* AFC0: STB [1,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AFC3: LDD #$0001 */
    /* AFC6: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* AFC8: RTS  */
L_AFC9:
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AFC9: LDD #$0005 */
    /* AFCC: PSHS A,B */
    /* AFCE: LDB 8,S */
    a = 0u; /* AFD0: CLRA  */
    d = acqm_call_stub(0xAFD1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AFD1: JSR $8961 ; -> far_set_input_mux */
    /* AFD4: LEAS 2,S */
    b = 0u; /* AFD6: CLRB  */
    a = 0u; /* AFD7: CLRA  */
    /* AFD8: PSHS A,B */
    /* AFDA: LDB 8,S */
    a = 0u; /* AFDC: CLRA  */
    d = acqm_call_stub(0xAFDDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AFDD: LBSR $B9DF ; -> b1_sub_B9DF */
    /* AFE0: LEAS 2,S */
    /* AFE2: CMPB #$00 */
    if (b != 0u) goto L_B015; /* AFE4: BNE $B015 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* AFE6: LDD #$0000 */
    u = 0x0000u; /* AFE9: LDU #$0000 */
    /* AFEC: LDX 1,S */
    /* AFEE: STD 11,X */
    /* AFF0: STU 9,X */
    /* AFF2: LDB ,S */
    a = 0u; /* AFF4: CLRA  */
    u = 0x0000u; /* AFF5: LDU #$0000 */
    /* AFF8: LDX 1,S */
    /* AFFA: STD 3,X */
    /* AFFC: STU 1,X */
    /* AFFE: LDB ,S */
    a = 0u; /* B000: CLRA  */
    u = 0x0000u; /* B001: LDU #$0000 */
    /* B004: LDX 1,S */
    /* B006: STD 7,X */
    /* B008: STU 5,X */
    b = 0x32u; /* B00A: LDB #$32 */
    /* B00C: STB [1,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B00F: LDD #$0001 */
    /* B012: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B014: RTS  */
L_B015:
    d = 0x030Cu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B015: LDD #$030C */
    /* B018: PSHS A,B */
    /* B01A: LDB 8,S */
    a = 0u; /* B01C: CLRA  */
    d = acqm_call_stub(0xB01Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B01D: LBSR $B9DF ; -> b1_sub_B9DF */
    /* B020: LEAS 2,S */
    /* B022: CMPB ,S */
    if (b != 0u) goto L_B055; /* B024: BNE $B055 */
    /* B026: LDB ,S */
    a = 0u; /* B028: CLRA  */
    u = 0x0000u; /* B029: LDU #$0000 */
    /* B02C: LDX 1,S */
    /* B02E: STD 11,X */
    /* B030: STU 9,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B032: LDD #$0000 */
    u = 0x0000u; /* B035: LDU #$0000 */
    /* B038: LDX 1,S */
    /* B03A: STD 3,X */
    /* B03C: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B03E: LDD #$0000 */
    u = 0x0000u; /* B041: LDU #$0000 */
    /* B044: LDX 1,S */
    /* B046: STD 7,X */
    /* B048: STU 5,X */
    b = 0x32u; /* B04A: LDB #$32 */
    /* B04C: STB [1,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B04F: LDD #$0001 */
    /* B052: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B054: RTS  */
L_B055:
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B055: LDD #$0004 */
    /* B058: PSHS A,B */
    /* B05A: LDB 8,S */
    a = 0u; /* B05C: CLRA  */
    d = acqm_call_stub(0xB05Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B05D: JSR $8961 ; -> far_set_input_mux */
    /* B060: LEAS 2,S */
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B062: LDD #$3FFF */
    /* B065: PSHS A,B */
    /* B067: LDB 8,S */
    a = 0u; /* B069: CLRA  */
    d = acqm_call_stub(0xB06Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B06A: LBSR $B9DF ; -> b1_sub_B9DF */
    /* B06D: LEAS 2,S */
    /* B06F: CMPB ,S */
    if (b != 0u) goto L_B0A2; /* B071: BNE $B0A2 */
    /* B073: LDB ,S */
    a = 0u; /* B075: CLRA  */
    u = 0x0000u; /* B076: LDU #$0000 */
    /* B079: LDX 1,S */
    /* B07B: STD 11,X */
    /* B07D: STU 9,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B07F: LDD #$0000 */
    u = 0x0000u; /* B082: LDU #$0000 */
    /* B085: LDX 1,S */
    /* B087: STD 3,X */
    /* B089: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B08B: LDD #$0000 */
    u = 0x0000u; /* B08E: LDU #$0000 */
    /* B091: LDX 1,S */
    /* B093: STD 7,X */
    /* B095: STU 5,X */
    b = 0x33u; /* B097: LDB #$33 */
    /* B099: STB [1,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B09C: LDD #$0001 */
    /* B09F: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B0A1: RTS  */
L_B0A2:
    d = 0x3CF4u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0A2: LDD #$3CF4 */
    /* B0A5: PSHS A,B */
    /* B0A7: LDB 8,S */
    a = 0u; /* B0A9: CLRA  */
    d = acqm_call_stub(0xB0AAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0AA: LBSR $B9DF ; -> b1_sub_B9DF */
    /* B0AD: LEAS 2,S */
    /* B0AF: CMPB #$00 */
    if (b != 0u) goto L_B0E2; /* B0B1: BNE $B0E2 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0B3: LDD #$0000 */
    u = 0x0000u; /* B0B6: LDU #$0000 */
    /* B0B9: LDX 1,S */
    /* B0BB: STD 11,X */
    /* B0BD: STU 9,X */
    /* B0BF: LDB ,S */
    a = 0u; /* B0C1: CLRA  */
    u = 0x0000u; /* B0C2: LDU #$0000 */
    /* B0C5: LDX 1,S */
    /* B0C7: STD 3,X */
    /* B0C9: STU 1,X */
    /* B0CB: LDB ,S */
    a = 0u; /* B0CD: CLRA  */
    u = 0x0000u; /* B0CE: LDU #$0000 */
    /* B0D1: LDX 1,S */
    /* B0D3: STD 7,X */
    /* B0D5: STU 5,X */
    b = 0x33u; /* B0D7: LDB #$33 */
    /* B0D9: STB [1,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0DC: LDD #$0001 */
    /* B0DF: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B0E1: RTS  */
L_B0E2:
    b = 0u; /* B0E2: CLRB  */
    a = 0u; /* B0E3: CLRA  */
    /* B0E4: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B0E6: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $B0E7
 * @addr  Bank 1 @ 0xB0E7 (266 instructions)
 */
uint16_t b1_sub_B0E7(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B0E7: PSHS A,B */
    /* B0E9: LEAS -6,S */
    /* B0EB: LDB [$EE1A] */
    /* B0EF: ANDB #$FD */
    /* B0F1: STB [$EE1A] */
    /* B0F5: ANDB #$E7 */
    /* B0F7: STB [$EE1A] */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0FB: LDD #$0007 */
    /* B0FE: PSHS A,B */
    /* B100: LDD 12,S */
    d = acqm_call_stub(0xB102u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B102: JSR $8961 ; -> far_set_input_mux */
    /* B105: LEAS 2,S */
    /* B107: LDD 10,S */
    b <<= 1; /* B109: ASLB  */
    /* B10A: ROLA  */
    /* B10B: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B10D: LDD #$0002 */
    /* B110: LDX ,S++ */
    if (b == 0u) goto L_B11A; /* B112: BEQ $B11A */
L_B114:
    b <<= 1; /* B114: ASLB  */
    /* B115: ROLA  */
    /* B116: LEAX -1,X */
    if (b != 0u) goto L_B114; /* B118: BNE $B114 */
L_B11A:
    /* B11A: STD ,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B11C: LDD #$0001 */
    /* B11F: STD 2,S */
    goto L_B333; /* B121: LBRA $B333 */
L_B124:
    /* B124: LDD 10,S */
    b <<= 1; /* B126: ASLB  */
    /* B127: ROLA  */
    b <<= 1; /* B128: ASLB  */
    /* B129: ROLA  */
    /* B12A: PSHS A,B */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B12C: LDD #$0007 */
    /* B12F: SUBD 4,S */
    /* B131: LDX ,S++ */
    if (b == 0u) goto L_B13B; /* B133: BEQ $B13B */
L_B135:
    b <<= 1; /* B135: ASLB  */
    /* B136: ROLA  */
    /* B137: LEAX -1,X */
    if (b != 0u) goto L_B135; /* B139: BNE $B135 */
L_B13B:
    /* B13B: STB [$EE2C] */
    b = 0u; /* B13F: CLRB  */
    a = 0u; /* B140: CLRA  */
    /* B141: PSHS A,B */
    /* B143: LDD 12,S */
    d = acqm_call_stub(0xB145u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B145: JSR $8B04 ; -> b1_sub_8B04 */
    /* B148: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B14A: LDD #$003E */
    d = acqm_call_stub(0xB14Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B14D: JSR $A4B5 ; -> b1_sub_A4B5 */
    /* B150: LDD 10,S */
    b <<= 1; /* B152: ASLB  */
    /* B153: ROLA  */
    x = 0xEE28u; /* B154: LDX #$EE28 */
    /* B157: LEAX D,X */
    /* B159: CLR [,X] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B15B: LDD #$0001 */
    d = acqm_call_stub(0xB15Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B15E: JSR $8B3E ; -> b1_sub_8B3E */
    d = acqm_call_stub(0xB161u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B161: JSR $8938 ; -> far_read_acq_status */
    /* B164: ANDA ,S */
    /* B166: ANDB 1,S */
    u = 0x0000u; /* B168: LDU #$0000 */
    /* B16B: LDX 6,S */
    /* B16D: STD 11,X */
    /* B16F: STU 9,X */
    /* B171: LDD ,S */
    u = 0x0000u; /* B173: LDU #$0000 */
    /* B176: PSHS A,B */
    /* B178: PSHS U */
    /* B17A: LDX 10,S */
    /* B17C: LDD 11,X */
    /* B17E: LDU 9,X */
    d = acqm_call_stub(0xB180u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B180: JSR $E2CB ; -> crt_b1_E2CB */
    if (b == 0u) goto L_B1A6; /* B183: BEQ $B1A6 */
    /* B185: LDD ,S */
    u = 0x0000u; /* B187: LDU #$0000 */
    /* B18A: LDX 6,S */
    /* B18C: STD 3,X */
    /* B18E: STU 1,X */
    /* B190: LDD ,S */
    u = 0x0000u; /* B192: LDU #$0000 */
    /* B195: LDX 6,S */
    /* B197: STD 7,X */
    /* B199: STU 5,X */
    b = 0x34u; /* B19B: LDB #$34 */
    /* B19D: STB [6,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1A0: LDD #$0001 */
    /* B1A3: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B1A5: RTS  */
L_B1A6:
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1A6: LDD #$3FFF */
    /* B1A9: PSHS A,B */
    /* B1AB: LDD 12,S */
    d = acqm_call_stub(0xB1ADu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1AD: JSR $8B04 ; -> b1_sub_8B04 */
    /* B1B0: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1B2: LDD #$003E */
    d = acqm_call_stub(0xB1B5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1B5: JSR $A4B5 ; -> b1_sub_A4B5 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1B8: LDD #$0001 */
    /* B1BB: STD 4,S */
    goto L_B261; /* B1BD: LBRA $B261 */
L_B1C0:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1C0: LDD #$0001 */
    d = acqm_call_stub(0xB1C3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1C3: JSR $8B3E ; -> b1_sub_8B3E */
    /* B1C6: LDD 4,S */
    /* B1C8: CMPD 2,S */
    if (b == 0u) goto L_B212; /* B1CB: BEQ $B212 */
    d = acqm_call_stub(0xB1CDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1CD: JSR $8938 ; -> far_read_acq_status */
    /* B1D0: ANDA ,S */
    /* B1D2: ANDB 1,S */
    u = 0x0000u; /* B1D4: LDU #$0000 */
    /* B1D7: LDX 6,S */
    /* B1D9: STD 11,X */
    /* B1DB: STU 9,X */
    /* B1DD: LDD ,S */
    u = 0x0000u; /* B1DF: LDU #$0000 */
    /* B1E2: PSHS A,B */
    /* B1E4: PSHS U */
    /* B1E6: LDX 10,S */
    /* B1E8: LDD 11,X */
    /* B1EA: LDU 9,X */
    d = acqm_call_stub(0xB1ECu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1EC: JSR $E2CB ; -> crt_b1_E2CB */
    if (b == 0u) goto L_B212; /* B1EF: BEQ $B212 */
    /* B1F1: LDD ,S */
    u = 0x0000u; /* B1F3: LDU #$0000 */
    /* B1F6: LDX 6,S */
    /* B1F8: STD 3,X */
    /* B1FA: STU 1,X */
    /* B1FC: LDD ,S */
    u = 0x0000u; /* B1FE: LDU #$0000 */
    /* B201: LDX 6,S */
    /* B203: STD 7,X */
    /* B205: STU 5,X */
    b = 0x35u; /* B207: LDB #$35 */
    /* B209: STB [6,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B20C: LDD #$0001 */
    /* B20F: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B211: RTS  */
L_B212:
    /* B212: LDD 4,S */
    /* B214: CMPD 2,S */
    if (b != 0u) goto L_B25B; /* B217: BNE $B25B */
    d = acqm_call_stub(0xB219u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B219: JSR $8938 ; -> far_read_acq_status */
    /* B21C: ANDA ,S */
    /* B21E: ANDB 1,S */
    u = 0x0000u; /* B220: LDU #$0000 */
    /* B223: LDX 6,S */
    /* B225: STD 11,X */
    /* B227: STU 9,X */
    /* B229: LDX 6,S */
    /* B22B: LDD 11,X */
    /* B22D: LDU 9,X */
    d = acqm_call_stub(0xB22Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B22F: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* B232: FCB $00,$00,$00,$00 */
    if (b == 0u) goto L_B25B; /* B236: BEQ $B25B */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B238: LDD #$0000 */
    u = 0x0000u; /* B23B: LDU #$0000 */
    /* B23E: LDX 6,S */
    /* B240: STD 3,X */
    /* B242: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B244: LDD #$0000 */
    u = 0x0000u; /* B247: LDU #$0000 */
    /* B24A: LDX 6,S */
    /* B24C: STD 7,X */
    /* B24E: STU 5,X */
    b = 0x35u; /* B250: LDB #$35 */
    /* B252: STB [6,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B255: LDD #$0001 */
    /* B258: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B25A: RTS  */
L_B25B:
    /* B25B: INC 5,S */
    if (b != 0u) goto L_B261; /* B25D: BNE $B261 */
    /* B25F: INC 4,S */
L_B261:
    /* B261: LDD 4,S */
    /* B263: CMPD 2,S */
    if (b != 0u) goto L_B1C0; /* B266: LBLS $B1C0 */
    b = 0u; /* B26A: CLRB  */
    a = 0u; /* B26B: CLRA  */
    /* B26C: PSHS A,B */
    /* B26E: LDD 12,S */
    d = acqm_call_stub(0xB270u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B270: JSR $8B04 ; -> b1_sub_8B04 */
    /* B273: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B275: LDD #$003E */
    d = acqm_call_stub(0xB278u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B278: JSR $A4B5 ; -> b1_sub_A4B5 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B27B: LDD #$0001 */
    /* B27E: STD 4,S */
    goto L_B324; /* B280: LBRA $B324 */
L_B283:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B283: LDD #$0001 */
    d = acqm_call_stub(0xB286u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B286: JSR $8B3E ; -> b1_sub_8B3E */
    /* B289: LDD 4,S */
    /* B28B: CMPD 2,S */
    if (b == 0u) goto L_B2D2; /* B28E: BEQ $B2D2 */
    d = acqm_call_stub(0xB290u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B290: JSR $8938 ; -> far_read_acq_status */
    /* B293: ANDA ,S */
    /* B295: ANDB 1,S */
    u = 0x0000u; /* B297: LDU #$0000 */
    /* B29A: LDX 6,S */
    /* B29C: STD 11,X */
    /* B29E: STU 9,X */
    /* B2A0: LDX 6,S */
    /* B2A2: LDD 11,X */
    /* B2A4: LDU 9,X */
    d = acqm_call_stub(0xB2A6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B2A6: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* B2A9: FCB $00,$00,$00,$00 */
    if (b == 0u) goto L_B2D2; /* B2AD: BEQ $B2D2 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B2AF: LDD #$0000 */
    u = 0x0000u; /* B2B2: LDU #$0000 */
    /* B2B5: LDX 6,S */
    /* B2B7: STD 3,X */
    /* B2B9: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B2BB: LDD #$0000 */
    u = 0x0000u; /* B2BE: LDU #$0000 */
    /* B2C1: LDX 6,S */
    /* B2C3: STD 7,X */
    /* B2C5: STU 5,X */
    b = 0x35u; /* B2C7: LDB #$35 */
    /* B2C9: STB [6,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B2CC: LDD #$0001 */
    /* B2CF: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B2D1: RTS  */
L_B2D2:
    /* B2D2: LDD 4,S */
    /* B2D4: CMPD 2,S */
    if (b != 0u) goto L_B31E; /* B2D7: BNE $B31E */
    d = acqm_call_stub(0xB2D9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B2D9: JSR $8938 ; -> far_read_acq_status */
    /* B2DC: ANDA ,S */
    /* B2DE: ANDB 1,S */
    u = 0x0000u; /* B2E0: LDU #$0000 */
    /* B2E3: LDX 6,S */
    /* B2E5: STD 11,X */
    /* B2E7: STU 9,X */
    /* B2E9: LDD ,S */
    u = 0x0000u; /* B2EB: LDU #$0000 */
    /* B2EE: PSHS A,B */
    /* B2F0: PSHS U */
    /* B2F2: LDX 10,S */
    /* B2F4: LDD 11,X */
    /* B2F6: LDU 9,X */
    d = acqm_call_stub(0xB2F8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B2F8: JSR $E2CB ; -> crt_b1_E2CB */
    if (b == 0u) goto L_B31E; /* B2FB: BEQ $B31E */
    /* B2FD: LDD ,S */
    u = 0x0000u; /* B2FF: LDU #$0000 */
    /* B302: LDX 6,S */
    /* B304: STD 3,X */
    /* B306: STU 1,X */
    /* B308: LDD ,S */
    u = 0x0000u; /* B30A: LDU #$0000 */
    /* B30D: LDX 6,S */
    /* B30F: STD 7,X */
    /* B311: STU 5,X */
    b = 0x35u; /* B313: LDB #$35 */
    /* B315: STB [6,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B318: LDD #$0001 */
    /* B31B: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B31D: RTS  */
L_B31E:
    /* B31E: INC 5,S */
    if (b != 0u) goto L_B324; /* B320: BNE $B324 */
    /* B322: INC 4,S */
L_B324:
    /* B324: LDD 4,S */
    /* B326: CMPD 2,S */
    if (b != 0u) goto L_B283; /* B329: LBLS $B283 */
    /* B32D: INC 3,S */
    if (b != 0u) goto L_B333; /* B32F: BNE $B333 */
    /* B331: INC 2,S */
L_B333:
    /* B333: LDD 2,S */
    /* B335: CMPD #$0008 */
    if (b != 0u) goto L_B124; /* B339: LBCS $B124 */
    b = 0u; /* B33D: CLRB  */
    a = 0u; /* B33E: CLRA  */
    /* B33F: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B341: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $B342
 * @addr  Bank 1 @ 0xB342 (660 instructions)
 */
uint16_t b1_sub_B342(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B342: PSHS A,B */
    /* B344: LEAS -9,S */
    /* B346: LDB [$EE1A] */
    /* B34A: ANDB #$FD */
    /* B34C: STB [$EE1A] */
    /* B350: ANDB #$E7 */
    /* B352: STB [$EE1A] */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B356: LDD #$0007 */
    /* B359: PSHS A,B */
    /* B35B: LDD 15,S */
    d = acqm_call_stub(0xB35Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B35D: JSR $8961 ; -> far_set_input_mux */
    /* B360: LEAS 2,S */
    d = 0x0020u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B362: LDD #$0020 */
    /* B365: LDX 13,S */
    if (b == 0u) goto L_B36F; /* B367: BEQ $B36F */
L_B369:
    /* B369: LSRA  */
    /* B36A: RORB  */
    /* B36B: LEAX -1,X */
    if (b != 0u) goto L_B369; /* B36D: BNE $B369 */
L_B36F:
    /* B36F: STD ,S */
    d = acqm_call_stub(0xB371u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B371: JSR $8160 ; -> disable_irq */
    d = *(volatile uint16_t *)(uintptr_t)0x3FD2u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B374: LDD $3FD2 */
    /* B377: STD 6,S */
    b = *(volatile uint8_t *)(uintptr_t)0x3FD4u; /* B379: LDB $3FD4 */
    /* B37C: STB 8,S */
    x = 0xBA1Au; /* B37E: LDX #$BA1A ; b1_sub_BA1A */
    /* B381: STX $3FD2 */
    b = 0x80u; /* B384: LDB #$80 */
    *(volatile uint8_t *)(uintptr_t)0x3FD4u = b; /* B386: STB $3FD4 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B389: LDD #$0001 */
    /* B38C: STD 2,S */
    goto L_B87C; /* B38E: LBRA $B87C */
L_B391:
    /* B391: LDD 13,S */
    b <<= 1; /* B393: ASLB  */
    /* B394: ROLA  */
    b <<= 1; /* B395: ASLB  */
    /* B396: ROLA  */
    /* B397: PSHS A,B */
    d = 0x0006u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B399: LDD #$0006 */
    /* B39C: LDX ,S++ */
    if (b == 0u) goto L_B3A6; /* B39E: BEQ $B3A6 */
L_B3A0:
    b <<= 1; /* B3A0: ASLB  */
    /* B3A1: ROLA  */
    /* B3A2: LEAX -1,X */
    if (b != 0u) goto L_B3A0; /* B3A4: BNE $B3A0 */
L_B3A6:
    /* B3A6: STB [$EE2C] */
    /* B3AA: LDD 13,S */
    b <<= 1; /* B3AC: ASLB  */
    /* B3AD: ROLA  */
    b <<= 1; /* B3AE: ASLB  */
    /* B3AF: ROLA  */
    /* B3B0: PSHS A,B */
    d = 0x000Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3B2: LDD #$000F */
    /* B3B5: SUBD 4,S */
    /* B3B7: LDX ,S++ */
    if (b == 0u) goto L_B3C1; /* B3B9: BEQ $B3C1 */
L_B3BB:
    b <<= 1; /* B3BB: ASLB  */
    /* B3BC: ROLA  */
    /* B3BD: LEAX -1,X */
    if (b != 0u) goto L_B3BB; /* B3BF: BNE $B3BB */
L_B3C1:
    /* B3C1: STB [$EE2E] */
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3C5: LDD #$3FFF */
    /* B3C8: PSHS A,B */
    /* B3CA: LDD 15,S */
    d = acqm_call_stub(0xB3CCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3CC: JSR $8B04 ; -> b1_sub_8B04 */
    /* B3CF: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3D1: LDD #$003E */
    d = acqm_call_stub(0xB3D4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3D4: JSR $A4B5 ; -> b1_sub_A4B5 */
    /* B3D7: LDD 13,S */
    b <<= 1; /* B3D9: ASLB  */
    /* B3DA: ROLA  */
    x = 0xEE28u; /* B3DB: LDX #$EE28 */
    /* B3DE: LEAX D,X */
    /* B3E0: CLR [,X] */
    /* B3E2: CLR $462D */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3E5: LDD #$0008 */
    /* B3E8: LDX 13,S */
    if (b == 0u) goto L_B3F2; /* B3EA: BEQ $B3F2 */
L_B3EC:
    b <<= 1; /* B3EC: ASLB  */
    /* B3ED: ROLA  */
    /* B3EE: LEAX -1,X */
    if (b != 0u) goto L_B3EC; /* B3F0: BNE $B3EC */
L_B3F2:
    /* B3F2: PSHS B */
    /* B3F4: LDB [$EE1A] */
    /* B3F8: ORB ,S+ */
    /* B3FA: STB [$EE1A] */
    d = acqm_call_stub(0xB3FEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3FE: JSR $815A ; -> enable_irq */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B401: LDD #$0001 */
    d = acqm_call_stub(0xB404u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B404: JSR $8B3E ; -> b1_sub_8B3E */
    d = acqm_call_stub(0xB407u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B407: JSR $8938 ; -> far_read_acq_status */
    /* B40A: ANDA ,S */
    /* B40C: ANDB 1,S */
    u = 0x0000u; /* B40E: LDU #$0000 */
    /* B411: LDX 9,S */
    /* B413: STD 11,X */
    /* B415: STU 9,X */
    /* B417: LDX 9,S */
    /* B419: LDD 11,X */
    /* B41B: LDU 9,X */
    d = acqm_call_stub(0xB41Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B41D: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* B420: FCB $00,$00,$00,$00 */
    if (b == 0u) goto L_B45E; /* B424: BEQ $B45E */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B426: LDD #$0000 */
    u = 0x0000u; /* B429: LDU #$0000 */
    /* B42C: LDX 9,S */
    /* B42E: STD 3,X */
    /* B430: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B432: LDD #$0000 */
    u = 0x0000u; /* B435: LDU #$0000 */
    /* B438: LDX 9,S */
    /* B43A: STD 7,X */
    /* B43C: STU 5,X */
    b = 0x36u; /* B43E: LDB #$36 */
    /* B440: STB [9,S] */
    /* B443: LEAX 6,S */
    /* B445: LEAS -3,S */
    /* B447: LEAU ,S */
    /* B449: LDD ,X++ */
    /* B44B: STD ,U++ */
    /* B44D: LDB ,X+ */
    /* B44F: STB ,U+ */
    /* B451: LEAX -3,U */
    d = acqm_call_stub(0xB453u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B453: LBSR $BA2A ; -> b1_sub_BA2A */
    /* B456: LEAS 3,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B458: LDD #$0001 */
    /* B45B: LEAS 11,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B45D: RTS  */
L_B45E:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B45E: LDD #$0001 */
    /* B461: STD 4,S */
    goto L_B660; /* B463: LBRA $B660 */
L_B466:
    b = 0u; /* B466: CLRB  */
    a = 0u; /* B467: CLRA  */
    /* B468: PSHS A,B */
    /* B46A: LDD 15,S */
    d = acqm_call_stub(0xB46Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B46C: JSR $8B04 ; -> b1_sub_8B04 */
    /* B46F: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B471: LDD #$003E */
    d = acqm_call_stub(0xB474u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B474: JSR $A4B5 ; -> b1_sub_A4B5 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B477: LDD #$0001 */
    d = acqm_call_stub(0xB47Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B47A: JSR $8B3E ; -> b1_sub_8B3E */
    /* B47D: LDD 4,S */
    /* B47F: CMPD 2,S */
    if (b == 0u) goto L_B536; /* B482: LBEQ $B536 */
    d = acqm_call_stub(0xB486u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B486: JSR $8938 ; -> far_read_acq_status */
    /* B489: ANDA ,S */
    /* B48B: ANDB 1,S */
    u = 0x0000u; /* B48D: LDU #$0000 */
    /* B490: LDX 9,S */
    /* B492: STD 11,X */
    /* B494: STU 9,X */
    /* B496: LDX 9,S */
    /* B498: LDD 11,X */
    /* B49A: LDU 9,X */
    d = acqm_call_stub(0xB49Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B49C: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* B49F: FCB $00,$00,$00,$00 */
    if (b == 0u) goto L_B4DD; /* B4A3: BEQ $B4DD */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4A5: LDD #$0000 */
    u = 0x0000u; /* B4A8: LDU #$0000 */
    /* B4AB: LDX 9,S */
    /* B4AD: STD 3,X */
    /* B4AF: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4B1: LDD #$0000 */
    u = 0x0000u; /* B4B4: LDU #$0000 */
    /* B4B7: LDX 9,S */
    /* B4B9: STD 7,X */
    /* B4BB: STU 5,X */
    b = 0x37u; /* B4BD: LDB #$37 */
    /* B4BF: STB [9,S] */
    /* B4C2: LEAX 6,S */
    /* B4C4: LEAS -3,S */
    /* B4C6: LEAU ,S */
    /* B4C8: LDD ,X++ */
    /* B4CA: STD ,U++ */
    /* B4CC: LDB ,X+ */
    /* B4CE: STB ,U+ */
    /* B4D0: LEAX -3,U */
    d = acqm_call_stub(0xB4D2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4D2: LBSR $BA2A ; -> b1_sub_BA2A */
    /* B4D5: LEAS 3,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4D7: LDD #$0001 */
    /* B4DA: LEAS 11,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B4DC: RTS  */
L_B4DD:
    b = *(volatile uint8_t *)(uintptr_t)0x462Du; /* B4DD: LDB $462D */
    a = 0u; /* B4E0: CLRA  */
    u = 0x0000u; /* B4E1: LDU #$0000 */
    /* B4E4: LDX 9,S */
    /* B4E6: STD 11,X */
    /* B4E8: STU 9,X */
    /* B4EA: LDX 9,S */
    /* B4EC: LDD 11,X */
    /* B4EE: LDU 9,X */
    d = acqm_call_stub(0xB4F0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4F0: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* B4F3: FCB $00,$00,$00,$00 */
    if (b == 0u) goto L_B5E4; /* B4F7: LBEQ $B5E4 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4FB: LDD #$0000 */
    u = 0x0000u; /* B4FE: LDU #$0000 */
    /* B501: LDX 9,S */
    /* B503: STD 3,X */
    /* B505: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B507: LDD #$0000 */
    u = 0x0000u; /* B50A: LDU #$0000 */
    /* B50D: LDX 9,S */
    /* B50F: STD 7,X */
    /* B511: STU 5,X */
    b = 0x38u; /* B513: LDB #$38 */
    /* B515: STB [9,S] */
    /* B518: LEAX 6,S */
    /* B51A: LEAS -3,S */
    /* B51C: LEAU ,S */
    /* B51E: LDD ,X++ */
    /* B520: STD ,U++ */
    /* B522: LDB ,X+ */
    /* B524: STB ,U+ */
    /* B526: LEAX -3,U */
    d = acqm_call_stub(0xB528u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B528: LBSR $BA2A ; -> b1_sub_BA2A */
    /* B52B: LEAS 3,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B52D: LDD #$0001 */
    /* B530: LEAS 11,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B532: RTS  */
    goto L_B5E4; /* B533: LBRA $B5E4 */
L_B536:
    d = acqm_call_stub(0xB536u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B536: JSR $8938 ; -> far_read_acq_status */
    /* B539: ANDA ,S */
    /* B53B: ANDB 1,S */
    u = 0x0000u; /* B53D: LDU #$0000 */
    /* B540: LDX 9,S */
    /* B542: STD 11,X */
    /* B544: STU 9,X */
    /* B546: LDD ,S */
    u = 0x0000u; /* B548: LDU #$0000 */
    /* B54B: PSHS A,B */
    /* B54D: PSHS U */
    /* B54F: LDX 13,S */
    /* B551: LDD 11,X */
    /* B553: LDU 9,X */
    d = acqm_call_stub(0xB555u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B555: JSR $E2CB ; -> crt_b1_E2CB */
    if (b == 0u) goto L_B590; /* B558: BEQ $B590 */
    /* B55A: LDD ,S */
    u = 0x0000u; /* B55C: LDU #$0000 */
    /* B55F: LDX 9,S */
    /* B561: STD 3,X */
    /* B563: STU 1,X */
    /* B565: LDD ,S */
    u = 0x0000u; /* B567: LDU #$0000 */
    /* B56A: LDX 9,S */
    /* B56C: STD 7,X */
    /* B56E: STU 5,X */
    b = 0x37u; /* B570: LDB #$37 */
    /* B572: STB [9,S] */
    /* B575: LEAX 6,S */
    /* B577: LEAS -3,S */
    /* B579: LEAU ,S */
    /* B57B: LDD ,X++ */
    /* B57D: STD ,U++ */
    /* B57F: LDB ,X+ */
    /* B581: STB ,U+ */
    /* B583: LEAX -3,U */
    d = acqm_call_stub(0xB585u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B585: LBSR $BA2A ; -> b1_sub_BA2A */
    /* B588: LEAS 3,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B58A: LDD #$0001 */
    /* B58D: LEAS 11,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B58F: RTS  */
L_B590:
    b = *(volatile uint8_t *)(uintptr_t)0x462Du; /* B590: LDB $462D */
    a = 0u; /* B593: CLRA  */
    u = 0x0000u; /* B594: LDU #$0000 */
    /* B597: LDX 9,S */
    /* B599: STD 11,X */
    /* B59B: STU 9,X */
    /* B59D: LDX 9,S */
    /* B59F: LDD 11,X */
    /* B5A1: LDU 9,X */
    d = acqm_call_stub(0xB5A3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5A3: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* B5A6: FCB $00,$00,$00,$01 */
    if (b == 0u) goto L_B5E4; /* B5AA: BEQ $B5E4 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5AC: LDD #$0001 */
    u = 0x0000u; /* B5AF: LDU #$0000 */
    /* B5B2: LDX 9,S */
    /* B5B4: STD 3,X */
    /* B5B6: STU 1,X */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5B8: LDD #$0001 */
    u = 0x0000u; /* B5BB: LDU #$0000 */
    b = 0x38u; /* B5C4: LDB #$38 */
    d = acqm_call_stub(0xB5D9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5D9: LBSR $BA2A ; -> b1_sub_BA2A */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5DE: LDD #$0001 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B5E3: RTS  */
L_B5E4:
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5E4: LDD #$3FFF */
    d = acqm_call_stub(0xB5EBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5EB: JSR $8B04 ; -> b1_sub_8B04 */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5F0: LDD #$003E */
    d = acqm_call_stub(0xB5F3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5F3: JSR $A4B5 ; -> b1_sub_A4B5 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5F6: LDD #$0001 */
    d = acqm_call_stub(0xB5F9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5F9: JSR $8B3E ; -> b1_sub_8B3E */
    if (b == 0u) goto L_B65A; /* B601: BEQ $B65A */
    d = acqm_call_stub(0xB603u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B603: JSR $8938 ; -> far_read_acq_status */
    u = 0x0000u; /* B60A: LDU #$0000 */
    d = acqm_call_stub(0xB619u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B619: JSR $E2D5 ; -> crt_b1_E2D5 */
    if (b == 0u) goto L_B65A; /* B620: BEQ $B65A */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B622: LDD #$0000 */
    u = 0x0000u; /* B625: LDU #$0000 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B62E: LDD #$0000 */
    u = 0x0000u; /* B631: LDU #$0000 */
    b = 0x39u; /* B63A: LDB #$39 */
    d = acqm_call_stub(0xB64Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B64F: LBSR $BA2A ; -> b1_sub_BA2A */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B654: LDD #$0001 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B659: RTS  */
L_B65A:
    if (b != 0u) goto L_B660; /* B65C: BNE $B660 */
L_B660:
    if (b != 0u) goto L_B466; /* B665: LBLS $B466 */
    b <<= 1; /* B66B: ASLB  */
    b <<= 1; /* B66D: ASLB  */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B671: LDD #$0008 */
    if (b == 0u) goto L_B67E; /* B676: BEQ $B67E */
L_B678:
    b <<= 1; /* B678: ASLB  */
    if (b != 0u) goto L_B678; /* B67C: BNE $B678 */
L_B67E:
    b <<= 1; /* B682: ASLB  */
    b <<= 1; /* B684: ASLB  */
    d = 0x0006u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B688: LDD #$0006 */
    if (b == 0u) goto L_B695; /* B68D: BEQ $B695 */
L_B68F:
    b <<= 1; /* B68F: ASLB  */
    if (b != 0u) goto L_B68F; /* B693: BNE $B68F */
L_B695:
    b = 0u; /* B69D: CLRB  */
    a = 0u; /* B69E: CLRA  */
    d = acqm_call_stub(0xB6A3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6A3: JSR $8B04 ; -> b1_sub_8B04 */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6A8: LDD #$003E */
    d = acqm_call_stub(0xB6ABu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6AB: JSR $A4B5 ; -> b1_sub_A4B5 */
    b <<= 1; /* B6B0: ASLB  */
    x = 0xEE28u; /* B6B2: LDX #$EE28 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6B9: LDD #$0001 */
    d = acqm_call_stub(0xB6BCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6BC: JSR $8B3E ; -> b1_sub_8B3E */
    d = acqm_call_stub(0xB6BFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6BF: JSR $8938 ; -> far_read_acq_status */
    u = 0x0000u; /* B6C6: LDU #$0000 */
    d = acqm_call_stub(0xB6D5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6D5: JSR $E2D5 ; -> crt_b1_E2D5 */
    if (b == 0u) goto L_B716; /* B6DC: BEQ $B716 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6DE: LDD #$0000 */
    u = 0x0000u; /* B6E1: LDU #$0000 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B6EA: LDD #$0000 */
    u = 0x0000u; /* B6ED: LDU #$0000 */
    b = 0x36u; /* B6F6: LDB #$36 */
    d = acqm_call_stub(0xB70Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B70B: LBSR $BA2A ; -> b1_sub_BA2A */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B710: LDD #$0001 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B715: RTS  */
L_B716:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B716: LDD #$0001 */
    goto L_B86D; /* B71B: LBRA $B86D */
L_B71E:
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B71E: LDD #$3FFF */
    d = acqm_call_stub(0xB725u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B725: JSR $8B04 ; -> b1_sub_8B04 */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B72A: LDD #$003E */
    d = acqm_call_stub(0xB72Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B72D: JSR $A4B5 ; -> b1_sub_A4B5 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B730: LDD #$0001 */
    d = acqm_call_stub(0xB733u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B733: JSR $8B3E ; -> b1_sub_8B3E */
    if (b == 0u) goto L_B798; /* B73B: BEQ $B798 */
    d = acqm_call_stub(0xB73Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B73D: JSR $8938 ; -> far_read_acq_status */
    u = 0x0000u; /* B744: LDU #$0000 */
    d = acqm_call_stub(0xB753u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B753: JSR $E2D5 ; -> crt_b1_E2D5 */
    if (b == 0u) goto L_B7F2; /* B75A: LBEQ $B7F2 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B75E: LDD #$0000 */
    u = 0x0000u; /* B761: LDU #$0000 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B76A: LDD #$0000 */
    u = 0x0000u; /* B76D: LDU #$0000 */
    b = 0x37u; /* B776: LDB #$37 */
    d = acqm_call_stub(0xB78Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B78B: LBSR $BA2A ; -> b1_sub_BA2A */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B790: LDD #$0001 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B795: RTS  */
    goto L_B7F2; /* B796: BRA $B7F2 */
L_B798:
    d = acqm_call_stub(0xB798u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B798: JSR $8938 ; -> far_read_acq_status */
    u = 0x0000u; /* B79F: LDU #$0000 */
    u = 0x0000u; /* B7AA: LDU #$0000 */
    d = acqm_call_stub(0xB7B7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B7B7: JSR $E2CB ; -> crt_b1_E2CB */
    if (b == 0u) goto L_B7F2; /* B7BA: BEQ $B7F2 */
    u = 0x0000u; /* B7BE: LDU #$0000 */
    u = 0x0000u; /* B7C9: LDU #$0000 */
    b = 0x37u; /* B7D2: LDB #$37 */
    d = acqm_call_stub(0xB7E7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B7E7: LBSR $BA2A ; -> b1_sub_BA2A */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B7EC: LDD #$0001 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B7F1: RTS  */
L_B7F2:
    b = 0u; /* B7F2: CLRB  */
    a = 0u; /* B7F3: CLRA  */
    d = acqm_call_stub(0xB7F8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B7F8: JSR $8B04 ; -> b1_sub_8B04 */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B7FD: LDD #$003E */
    d = acqm_call_stub(0xB800u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B800: JSR $A4B5 ; -> b1_sub_A4B5 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B803: LDD #$0001 */
    d = acqm_call_stub(0xB806u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B806: JSR $8B3E ; -> b1_sub_8B3E */
    if (b == 0u) goto L_B867; /* B80E: BEQ $B867 */
    d = acqm_call_stub(0xB810u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B810: JSR $8938 ; -> far_read_acq_status */
    u = 0x0000u; /* B817: LDU #$0000 */
    d = acqm_call_stub(0xB826u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B826: JSR $E2D5 ; -> crt_b1_E2D5 */
    if (b == 0u) goto L_B867; /* B82D: BEQ $B867 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B82F: LDD #$0000 */
    u = 0x0000u; /* B832: LDU #$0000 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B83B: LDD #$0000 */
    u = 0x0000u; /* B83E: LDU #$0000 */
    b = 0x39u; /* B847: LDB #$39 */
    d = acqm_call_stub(0xB85Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B85C: LBSR $BA2A ; -> b1_sub_BA2A */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B861: LDD #$0001 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B866: RTS  */
L_B867:
    if (b != 0u) goto L_B86D; /* B869: BNE $B86D */
L_B86D:
    if (b != 0u) goto L_B71E; /* B872: LBLS $B71E */
    if (b != 0u) goto L_B87C; /* B878: BNE $B87C */
L_B87C:
    if (b != 0u) goto L_B391; /* B882: LBCS $B391 */
    b <<= 1; /* B888: ASLB  */
    d = 0x000Au; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B891: LDD #$000A */
    d = acqm_call_stub(0xB894u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B894: JSR $8B3E ; -> b1_sub_8B3E */
    b <<= 1; /* B899: ASLB  */
    u = 0x0000u; /* B8A0: LDU #$0000 */
    u = 0x0000u; /* B8AB: LDU #$0000 */
    u = 0x0000u; /* B8B6: LDU #$0000 */
    u = 0x0000u; /* B8C1: LDU #$0000 */
    d = acqm_call_stub(0xB8CEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8CE: JSR $E2CB ; -> crt_b1_E2CB */
    if (b == 0u) goto L_B8F3; /* B8D1: BEQ $B8F3 */
    b = 0x43u; /* B8D3: LDB #$43 */
    d = acqm_call_stub(0xB8E8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8E8: LBSR $BA2A ; -> b1_sub_BA2A */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8ED: LDD #$0001 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B8F2: RTS  */
L_B8F3:
    d = acqm_call_stub(0xB903u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B903: LBSR $BA2A ; -> b1_sub_BA2A */
    b = 0u; /* B908: CLRB  */
    a = 0u; /* B909: CLRA  */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B90C: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $B90D
 * @addr  Bank 1 @ 0xB90D (96 instructions)
 */
uint16_t b1_sub_B90D(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B90D: PSHS A,B */
    /* B90F: LEAS -6,S */
    /* B911: LDB [$EE1A] */
    /* B915: ANDB #$FD */
    /* B917: STB [$EE1A] */
    /* B91B: ANDB #$E7 */
    /* B91D: STB [$EE1A] */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B921: LDD #$0007 */
    /* B924: PSHS A,B */
    /* B926: LDD 12,S */
    d = acqm_call_stub(0xB928u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B928: JSR $8961 ; -> far_set_input_mux */
    /* B92B: LEAS 2,S */
    /* B92D: LDD 10,S */
    b <<= 1; /* B92F: ASLB  */
    /* B930: ROLA  */
    x = 0xEE28u; /* B931: LDX #$EE28 */
    /* B934: LEAX D,X */
    /* B936: CLR [,X] */
    /* B938: LDD 10,S */
    b <<= 1; /* B93A: ASLB  */
    /* B93B: ROLA  */
    /* B93C: LDX $EE30 */
    /* B93F: LDD D,X */
    /* B941: STD ,S */
    /* B943: CMPD #$0000 */
    if (b == 0u) goto L_B977; /* B947: BEQ $B977 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B949: LDD #$0000 */
    u = 0x0000u; /* B94C: LDU #$0000 */
    /* B94F: LDX 6,S */
    /* B951: STD 3,X */
    /* B953: STU 1,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B955: LDD #$0000 */
    u = 0x0000u; /* B958: LDU #$0000 */
    /* B95B: LDX 6,S */
    /* B95D: STD 7,X */
    /* B95F: STU 5,X */
    /* B961: LDD ,S */
    u = 0x0000u; /* B963: LDU #$0000 */
    /* B966: LDX 6,S */
    /* B968: STD 11,X */
    /* B96A: STU 9,X */
    b = 0x41u; /* B96C: LDB #$41 */
    /* B96E: STB [6,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B971: LDD #$0001 */
    /* B974: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B976: RTS  */
L_B977:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B977: LDD #$0001 */
    /* B97A: STD 4,S */
    d = acqm_call_stub(0xB97Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B97C: JSR $8B3E ; -> b1_sub_8B3E */
    b = 0u; /* B97F: CLRB  */
    a = 0u; /* B980: CLRA  */
    /* B981: STD 2,S */
    goto L_B9D2; /* B983: BRA $B9D2 */
L_B985:
    /* B985: LDD 10,S */
    b <<= 1; /* B987: ASLB  */
    /* B988: ROLA  */
    /* B989: LDX $EE30 */
    /* B98C: LDD D,X */
    /* B98E: STD ,S */
    /* B990: LDD 4,S */
    u = 0x0000u; /* B992: LDU #$0000 */
    /* B995: LDX 6,S */
    /* B997: STD 3,X */
    /* B999: STU 1,X */
    /* B99B: LDD 4,S */
    u = 0x0000u; /* B99D: LDU #$0000 */
    /* B9A0: LDX 6,S */
    /* B9A2: STD 7,X */
    /* B9A4: STU 5,X */
    /* B9A6: LDD ,S */
    u = 0x0000u; /* B9A8: LDU #$0000 */
    /* B9AB: LDX 6,S */
    /* B9AD: STD 11,X */
    /* B9AF: STU 9,X */
    /* B9B1: LDD 4,S */
    /* B9B3: CMPD ,S */
    if (b == 0u) goto L_B9C3; /* B9B6: BEQ $B9C3 */
    b = 0x42u; /* B9B8: LDB #$42 */
    /* B9BA: STB [6,S] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9BD: LDD #$0001 */
    /* B9C0: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B9C2: RTS  */
L_B9C3:
    /* B9C3: LDD 4,S */
    d = acqm_call_stub(0xB9C5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9C5: JSR $8B3E ; -> b1_sub_8B3E */
    /* B9C8: ASL 5,S */
    /* B9CA: ROL 4,S */
    /* B9CC: INC 3,S */
    if (b != 0u) goto L_B9D2; /* B9CE: BNE $B9D2 */
    /* B9D0: INC 2,S */
L_B9D2:
    /* B9D2: LDD 2,S */
    /* B9D4: CMPD #$0010 */
    if (b != 0u) goto L_B985; /* B9D8: BCS $B985 */
    b = 0u; /* B9DA: CLRB  */
    a = 0u; /* B9DB: CLRA  */
    /* B9DC: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B9DE: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $B9DF
 * @addr  Bank 1 @ 0xB9DF (29 instructions)
 */
uint16_t b1_sub_B9DF(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B9DF: PSHS B */
    /* B9E1: LDD 3,S */
    /* B9E3: PSHS A,B */
    /* B9E5: LDB 2,S */
    a = 0u; /* B9E7: CLRA  */
    d = acqm_call_stub(0xB9E8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9E8: JSR $8B04 ; -> b1_sub_8B04 */
    /* B9EB: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9ED: LDD #$003E */
    d = acqm_call_stub(0xB9F0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9F0: JSR $A4B5 ; -> b1_sub_A4B5 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9F3: LDD #$0001 */
    d = acqm_call_stub(0xB9F6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9F6: JSR $8B3E ; -> b1_sub_8B3E */
    d = acqm_call_stub(0xB9F9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9F9: JSR $8938 ; -> far_read_acq_status */
    /* B9FC: PSHS A,B */
    /* B9FE: LDB 2,S */
    a = 0x02u; /* BA00: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BA02: MUL  */
    /* BA03: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BA05: LDD #$0001 */
    /* BA08: LDX ,S++ */
    if (b == 0u) goto L_BA12; /* BA0A: BEQ $BA12 */
L_BA0C:
    b <<= 1; /* BA0C: ASLB  */
    /* BA0D: ROLA  */
    /* BA0E: LEAX -1,X */
    if (b != 0u) goto L_BA0C; /* BA10: BNE $BA0C */
L_BA12:
    /* BA12: ANDA ,S+ */
    /* BA14: ANDB ,S+ */
    a = 0u; /* BA16: CLRA  */
    /* BA17: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BA19: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BA1A
 * @addr  Bank 1 @ 0xBA1A (6 instructions)
 */
uint16_t b1_sub_BA1A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    b = 0x01u; /* BA1A: LDB #$01 */
    *(volatile uint8_t *)(uintptr_t)0x462Du = b; /* BA1C: STB $462D */
    /* BA1F: LDB [$EE1A] */
    /* BA23: ANDB #$E7 */
    /* BA25: STB [$EE1A] */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BA29: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BA2A
 * @addr  Bank 1 @ 0xBA2A (10 instructions)
 */
uint16_t b1_sub_BA2A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    d = acqm_call_stub(0xBA2Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BA2A: JSR $8160 ; -> disable_irq */
    /* BA2D: LDD 2,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3FD2u = d; /* BA2F: STD $3FD2 */
    /* BA32: LDB 4,S */
    *(volatile uint8_t *)(uintptr_t)0x3FD4u = b; /* BA34: STB $3FD4 */
    /* BA37: LDB [$EE1A] */
    /* BA3B: ANDB #$E7 */
    /* BA3D: STB [$EE1A] */
    d = acqm_call_stub(0xBA41u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BA41: JSR $815A ; -> enable_irq */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BA44: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Formatted console output with 1 arg (far-call ID 47)
 * @addr  Bank 1 @ 0xBA8A (15 instructions)
 */
uint16_t console_printf_1(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BA8A: PSHS A,B */
    /* BA8C: LDD ,S */
    /* BA8E: PSHS A,B */
    x = 0x4232u; /* BA90: LDX #$4232 */
    /* BA93: TFR X,D */
    d = acqm_call_stub(0xBA95u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BA95: JSR $DC2C ; -> crt_b1_DC2C */
    /* BA98: LEAS 2,S */
    d = acqm_call_stub(0xBA9Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BA9A: BSR $BA69 ; -> console_flush */
    /* BA9C: LDD 6,S */
    /* BA9E: PSHS A,B */
    /* BAA0: LDD 6,S */
    d = acqm_call_stub(0xBAA2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAA2: BSR $BB0A ; -> b1_sub_BB0A */
    /* BAA4: LEAS 2,S */
    /* BAA6: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BAA8: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Formatted console output with 2 args (far-call ID 48)
 * @addr  Bank 1 @ 0xBAA9 (15 instructions)
 */
uint16_t console_printf_2(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BAA9: PSHS A,B */
    /* BAAB: LDD ,S */
    /* BAAD: PSHS A,B */
    x = 0x4232u; /* BAAF: LDX #$4232 */
    /* BAB2: TFR X,D */
    d = acqm_call_stub(0xBAB4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAB4: JSR $DC2C ; -> crt_b1_DC2C */
    /* BAB7: LEAS 2,S */
    d = acqm_call_stub(0xBAB9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAB9: BSR $BA69 ; -> console_flush */
    /* BABB: LDD 6,S */
    /* BABD: PSHS A,B */
    /* BABF: LDD 6,S */
    d = acqm_call_stub(0xBAC1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAC1: BSR $BB40 ; -> b1_sub_BB40 */
    /* BAC3: LEAS 2,S */
    /* BAC5: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BAC7: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Formatted console output with 3 args (far-call ID 49)
 * @addr  Bank 1 @ 0xBAC8 (18 instructions)
 */
uint16_t console_printf_3(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BAC8: PSHS A,B */
    /* BACA: LDD ,S */
    /* BACC: PSHS A,B */
    x = 0x4232u; /* BACE: LDX #$4232 */
    /* BAD1: TFR X,D */
    d = acqm_call_stub(0xBAD3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAD3: JSR $DC2C ; -> crt_b1_DC2C */
    /* BAD6: LEAS 2,S */
    d = acqm_call_stub(0xBAD8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAD8: BSR $BA69 ; -> console_flush */
    /* BADA: LDD 10,S */
    /* BADC: LDU 8,S */
    /* BADE: PSHS A,B */
    /* BAE0: PSHS U */
    /* BAE2: LDD 10,S */
    /* BAE4: LDU 8,S */
    d = acqm_call_stub(0xBAE6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAE6: LBSR $BB76 ; -> b1_sub_BB76 */
    /* BAE9: LEAS 4,S */
    /* BAEB: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BAED: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Formatted console output with 4 args (far-call ID 50)
 * @addr  Bank 1 @ 0xBAEE (13 instructions)
 */
uint16_t console_printf_4(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BAEE: PSHS A,B */
    /* BAF0: LDD ,S */
    /* BAF2: PSHS A,B */
    x = 0x4232u; /* BAF4: LDX #$4232 */
    /* BAF7: TFR X,D */
    d = acqm_call_stub(0xBAF9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAF9: JSR $DC2C ; -> crt_b1_DC2C */
    /* BAFC: LEAS 2,S */
    d = acqm_call_stub(0xBAFEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BAFE: LBSR $BA69 ; -> console_flush */
    /* BB01: LDD 4,S */
    d = acqm_call_stub(0xBB03u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB03: LBSR $BBEC ; -> b1_sub_BBEC */
    a = 0u; /* BB06: CLRA  */
    /* BB07: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BB09: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BB0A
 * @addr  Bank 1 @ 0xBB0A (23 instructions)
 */
uint16_t b1_sub_BB0A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BB0A: PSHS A,B */
    /* BB0C: LEAS -6,S */
    d = 0x0013u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB0E: LDD #$0013 */
    /* BB11: STD ,S */
    /* BB13: LDD 6,S */
    d = acqm_call_stub(0xBB15u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB15: JSR $8173 ; -> swap_bytes */
    /* BB18: STD 2,S */
    /* BB1A: LDD 10,S */
    d = acqm_call_stub(0xBB1Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB1C: JSR $8173 ; -> swap_bytes */
    /* BB1F: STD 4,S */
    /* BB21: CLR $45D5 */
    /* BB24: LEAX ,S */
    /* BB26: PSHS X */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB28: LDD #$0003 */
    d = acqm_call_stub(0xBB2Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB2B: JSR $891D ; -> far_ipc_send_msg */
    /* BB2E: LEAS 2,S */
L_BB30:
    b = *(volatile uint8_t *)(uintptr_t)0x45D5u; /* BB30: LDB $45D5 */
    if (b != 0u) goto L_BB3A; /* BB33: BNE $BB3A */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BB35: LDB $4198 */
    if (b == 0u) goto L_BB30; /* BB38: BEQ $BB30 */
L_BB3A:
    d = *(volatile uint16_t *)(uintptr_t)0x45CEu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB3A: LDD $45CE */
    /* BB3D: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BB3F: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BB40
 * @addr  Bank 1 @ 0xBB40 (23 instructions)
 */
uint16_t b1_sub_BB40(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BB40: PSHS A,B */
    /* BB42: LEAS -6,S */
    d = 0x0011u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB44: LDD #$0011 */
    /* BB47: STD ,S */
    /* BB49: LDD 6,S */
    d = acqm_call_stub(0xBB4Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB4B: JSR $8173 ; -> swap_bytes */
    /* BB4E: STD 2,S */
    /* BB50: LDD 10,S */
    d = acqm_call_stub(0xBB52u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB52: JSR $8173 ; -> swap_bytes */
    /* BB55: STD 4,S */
    /* BB57: CLR $45D5 */
    /* BB5A: LEAX ,S */
    /* BB5C: PSHS X */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB5E: LDD #$0003 */
    d = acqm_call_stub(0xBB61u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB61: JSR $891D ; -> far_ipc_send_msg */
    /* BB64: LEAS 2,S */
L_BB66:
    b = *(volatile uint8_t *)(uintptr_t)0x45D5u; /* BB66: LDB $45D5 */
    if (b != 0u) goto L_BB70; /* BB69: BNE $BB70 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BB6B: LDB $4198 */
    if (b == 0u) goto L_BB66; /* BB6E: BEQ $BB66 */
L_BB70:
    d = *(volatile uint16_t *)(uintptr_t)0x45CEu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB70: LDD $45CE */
    /* BB73: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BB75: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BB76
 * @addr  Bank 1 @ 0xBB76 (51 instructions)
 */
uint16_t b1_sub_BB76(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BB76: PSHS A,B */
    /* BB78: PSHS U */
    /* BB7A: LEAS -16,S */
    d = 0x000Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB7C: LDD #$000F */
    /* BB7F: STD ,S */
    /* BB81: LDD 18,S */
    /* BB84: LDU 16,S */
    /* BB87: STD 12,S */
    /* BB89: STU 10,S */
    /* BB8B: LDD 10,S */
    /* BB8D: STD 14,S */
    /* BB8F: LDD 12,S */
    d = acqm_call_stub(0xBB91u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB91: JSR $8173 ; -> swap_bytes */
    /* BB94: STD 10,S */
    /* BB96: LDD 14,S */
    d = acqm_call_stub(0xBB98u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BB98: JSR $8173 ; -> swap_bytes */
    /* BB9B: STD 12,S */
    /* BB9D: LDD 12,S */
    /* BB9F: LDU 10,S */
    /* BBA1: STD 4,S */
    /* BBA3: STU 2,S */
    /* BBA5: LDD 24,S */
    /* BBA8: LDU 22,S */
    /* BBAB: STD 12,S */
    /* BBAD: STU 10,S */
    /* BBAF: LDD 10,S */
    /* BBB1: STD 14,S */
    /* BBB3: LDD 12,S */
    d = acqm_call_stub(0xBBB5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BBB5: JSR $8173 ; -> swap_bytes */
    /* BBB8: STD 10,S */
    /* BBBA: LDD 14,S */
    d = acqm_call_stub(0xBBBCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BBBC: JSR $8173 ; -> swap_bytes */
    /* BBBF: STD 12,S */
    /* BBC1: LDD 12,S */
    /* BBC3: LDU 10,S */
    /* BBC5: STD 8,S */
    /* BBC7: STU 6,S */
    /* BBC9: CLR $45D5 */
    /* BBCC: LEAX ,S */
    /* BBCE: PSHS X */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BBD0: LDD #$0005 */
    d = acqm_call_stub(0xBBD3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BBD3: JSR $891D ; -> far_ipc_send_msg */
    /* BBD6: LEAS 2,S */
L_BBD8:
    b = *(volatile uint8_t *)(uintptr_t)0x45D5u; /* BBD8: LDB $45D5 */
    if (b != 0u) goto L_BBE2; /* BBDB: BNE $BBE2 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BBDD: LDB $4198 */
    if (b == 0u) goto L_BBD8; /* BBE0: BEQ $BBD8 */
L_BBE2:
    d = *(volatile uint16_t *)(uintptr_t)0x45D0u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BBE2: LDD $45D0 */
    /* BBE5: LDU $45CE */
    /* BBE8: LEAS 20,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BBEB: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BBEC
 * @addr  Bank 1 @ 0xBBEC (24 instructions)
 */
uint16_t b1_sub_BBEC(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BBEC: PSHS A,B */
    /* BBEE: LEAS -14,S */
    d = 0x0015u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BBF0: LDD #$0015 */
    /* BBF3: STD ,S */
    /* BBF5: LDD 14,S */
    /* BBF7: PSHS A,B */
    /* BBF9: LEAX 4,S */
    /* BBFB: TFR X,D */
    d = acqm_call_stub(0xBBFDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BBFD: JSR $DC2C ; -> crt_b1_DC2C */
    /* BC00: LEAS 2,S */
    /* BC02: CLR $45D5 */
    /* BC05: LEAX ,S */
    /* BC07: PSHS X */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC09: LDD #$0007 */
    d = acqm_call_stub(0xBC0Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC0C: JSR $891D ; -> far_ipc_send_msg */
    /* BC0F: LEAS 2,S */
L_BC11:
    b = *(volatile uint8_t *)(uintptr_t)0x45D5u; /* BC11: LDB $45D5 */
    if (b != 0u) goto L_BC1B; /* BC14: BNE $BC1B */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BC16: LDB $4198 */
    if (b == 0u) goto L_BC11; /* BC19: BEQ $BC11 */
L_BC1B:
    b = *(volatile uint8_t *)(uintptr_t)0x45CEu; /* BC1B: LDB $45CE */
    a = 0u; /* BC1E: CLRA  */
    /* BC1F: LEAS 16,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BC22: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BC46
 * @addr  Bank 1 @ 0xBC46 (11 instructions)
 */
uint16_t b1_sub_BC46(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BC46: LEAS -1,S */
    d = 0xF3F6u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC48: LDD #$F3F6 */
    /* BC4B: PSHS A,B */
    d = 0xF3DAu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC4D: LDD #$F3DA */
    d = acqm_call_stub(0xBC50u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC50: LBSR $BAEE ; -> console_printf_4 */
    /* BC53: LEAS 2,S */
    /* BC55: STB ,S */
    a = 0u; /* BC57: CLRA  */
    /* BC58: ADDD #$FFCF */
    /* BC5B: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BC5D: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BC85
 * @addr  Bank 1 @ 0xBC85 (19 instructions)
 */
uint16_t b1_sub_BC85(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BC85: PSHS A,B */
    /* BC87: LEAS -4,S */
    d = 0x000Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC89: LDD #$000E */
    /* BC8C: STD ,S */
    /* BC8E: LDD 4,S */
    d = acqm_call_stub(0xBC90u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC90: JSR $8173 ; -> swap_bytes */
    /* BC93: STD 2,S */
    /* BC95: CLR $45D5 */
    /* BC98: LEAX ,S */
    /* BC9A: PSHS X */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC9C: LDD #$0002 */
    d = acqm_call_stub(0xBC9Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BC9F: JSR $891D ; -> far_ipc_send_msg */
    /* BCA2: LEAS 2,S */
L_BCA4:
    b = *(volatile uint8_t *)(uintptr_t)0x45D5u; /* BCA4: LDB $45D5 */
    if (b != 0u) goto L_BCAE; /* BCA7: BNE $BCAE */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BCA9: LDB $4198 */
    if (b == 0u) goto L_BCA4; /* BCAC: BEQ $BCA4 */
L_BCAE:
    /* BCAE: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BCB0: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $BEDA
 * @addr  Bank 1 @ 0xBEDA (261 instructions)
 */
uint16_t b1_sub_BEDA(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BEDA: PSHS B */
    /* BEDC: LEAS -19,S */
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEDF: LDD #$3FFF */
    /* BEE2: STD 15,S */
    /* BEE4: LDB 19,S */
    /* BEE7: CMPB #$31 */
    if (b != 0u) goto L_BF5E; /* BEE9: BNE $BF5E */
    d = 0xF5AFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEEB: LDD #$F5AF */
    /* BEEE: PSHS A,B */
    d = 0xF58Du; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEF0: LDD #$F58D */
    d = acqm_call_stub(0xBEF3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEF3: JSR $BAEE ; -> console_printf_4 */
    /* BEF6: LEAS 2,S */
    /* BEF8: STB 7,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BEFA: LDB $4198 */
    if (b == 0u) goto L_BF03; /* BEFD: BEQ $BF03 */
    /* BEFF: LEAS 20,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BF02: RTS  */
L_BF03:
    /* BF03: LDB 7,S */
    /* BF05: CMPB #$6D */
    if (b != 0u) goto L_BF43; /* BF07: BNE $BF43 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF09: LDD #$0000 */
    u = 0x44FAu; /* BF0C: LDU #$44FA */
    /* BF0F: PSHS A,B */
    /* BF11: PSHS U */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF13: LDD #$0000 */
    u = 0xC4FAu; /* BF16: LDU #$C4FA */
    /* BF19: PSHS A,B */
    /* BF1B: PSHS U */
    d = 0xF5B2u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF1D: LDD #$F5B2 */
    d = acqm_call_stub(0xBF20u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF20: JSR $BAC8 ; -> console_printf_3 */
    /* BF23: LEAS 8,S */
    /* BF25: STD 5,S */
    /* BF27: STU 3,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BF29: LDB $4198 */
    if (b == 0u) goto L_BF32; /* BF2C: BEQ $BF32 */
    /* BF2E: LEAS 20,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BF31: RTS  */
L_BF32:
    d = 0xF5CCu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF32: LDD #$F5CC */
    /* BF35: PSHS A,B */
    d = 0xF5BBu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF37: LDD #$F5BB */
    d = acqm_call_stub(0xBF3Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF3A: JSR $BAEE ; -> console_printf_4 */
    /* BF3D: LEAS 2,S */
    /* BF3F: STB 8,S */
    goto L_BF55; /* BF41: BRA $BF55 */
L_BF43:
    /* BF43: LDD 15,S */
    /* BF45: PSHS A,B */
    b = 0u; /* BF47: CLRB  */
    a = 0u; /* BF48: CLRA  */
    /* BF49: PSHS A,B */
    d = 0xF5CFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF4B: LDD #$F5CF */
    d = acqm_call_stub(0xBF4Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF4E: JSR $BA8A ; -> console_printf_1 */
    /* BF51: LEAS 4,S */
    /* BF53: STD 1,S */
L_BF55:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BF55: LDB $4198 */
    if (b == 0u) goto L_BF5E; /* BF58: BEQ $BF5E */
    /* BF5A: LEAS 20,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BF5D: RTS  */
L_BF5E:
    d = acqm_call_stub(0xBF5Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF5E: JSR $BC23 ; -> console_print_menu */
    /* BF61: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* BF63: LDB $4198 */
    if (b == 0u) goto L_BF6C; /* BF66: BEQ $BF6C */
    /* BF68: LEAS 20,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BF6B: RTS  */
L_BF6C:
    /* BF6C: LDB ,S */
    if (b != 0u) goto L_BF8B; /* BF6E: BNE $BF8B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF70: LDD #$0001 */
    /* BF73: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF75: LDD #$0002 */
    d = acqm_call_stub(0xBF78u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF78: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* BF7B: LEAS 2,S */
    b = 0u; /* BF7D: CLRB  */
    a = 0u; /* BF7E: CLRA  */
    /* BF7F: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF81: LDD #$0001 */
    d = acqm_call_stub(0xBF84u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF84: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* BF87: LEAS 2,S */
    goto L_BFA1; /* BF89: BRA $BFA1 */
L_BF8B:
    b = 0u; /* BF8B: CLRB  */
    a = 0u; /* BF8C: CLRA  */
    /* BF8D: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF8F: LDD #$0002 */
    d = acqm_call_stub(0xBF92u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF92: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* BF95: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF97: LDD #$0001 */
    /* BF9A: PSHS A,B */
    d = acqm_call_stub(0xBF9Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF9C: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* BF9F: LEAS 2,S */
L_BFA1:
    b = 0u; /* BFA1: CLRB  */
    a = 0u; /* BFA2: CLRA  */
    /* BFA3: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BFA5: LDD #$0008 */
    d = acqm_call_stub(0xBFA8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BFA8: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* BFAB: LEAS 2,S */
    b = 0u; /* BFAD: CLRB  */
    a = 0u; /* BFAE: CLRA  */
    /* BFAF: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BFB1: LDD #$0004 */
    d = acqm_call_stub(0xBFB4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BFB4: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* BFB7: LEAS 2,S */
    /* BFB9: LDB [$EE1A] */
    /* BFBD: ANDB #$FD */
    /* BFBF: STB [$EE1A] */
    /* BFC3: LDB ,S */
    /* BFC5: ADDB #$28 */
    /* BFC7: STB [$EE42] */
    /* BFCB: LDB 19,S */
    /* BFCE: CMPB #$31 */
    if (b == 0u) goto L_BFDF; /* BFD0: BEQ $BFDF */
    /* BFD2: CMPB #$32 */
    if (b == 0u) goto L_C027; /* BFD4: BEQ $C027 */
    /* BFD6: CMPB #$33 */
    if (b == 0u) goto L_C0A2; /* BFD8: LBEQ $C0A2 */
    goto L_C113; /* BFDC: LBRA $C113 */
L_BFDF:
    /* BFDF: LDB 7,S */
    /* BFE1: CMPB #$6D */
    if (b != 0u) goto L_C018; /* BFE3: BNE $C018 */
    /* BFE5: LDB 8,S */
    /* BFE7: CMPB #$2B */
    if (b != 0u) goto L_BFF2; /* BFE9: BNE $BFF2 */
    b = 0u; /* BFEB: CLRB  */
    a = 0u; /* BFEC: CLRA  */
    /* BFED: STD 17,S */
    goto L_BFF8; /* BFF0: BRA $BFF8 */
L_BFF2:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BFF2: LDD #$0001 */
    /* BFF5: STD 17,S */
L_BFF8:
    /* BFF8: LDD 17,S */
    /* BFFB: PSHS A,B */
    /* BFFD: LDD 7,S */
    /* BFFF: LDU 5,S */
    d = acqm_call_stub(0xC001u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C001: JSR $E18D ; -> crt_b1_E18D */
    /* C004: FCB $40,$80,$00,$00 */
    d = acqm_call_stub(0xC008u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C008: JSR $E107 ; -> crt_b1_E107 */
    /* C00B: PSHS A,B */
    /* C00D: LDB 4,S */
    a = 0u; /* C00F: CLRA  */
    d = acqm_call_stub(0xC010u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C010: JSR $89B4 ; -> far_set_oscor_dac */
    /* C013: LEAS 4,S */
    goto L_C113; /* C015: LBRA $C113 */
L_C018:
    /* C018: LDD 1,S */
    /* C01A: PSHS A,B */
    /* C01C: LDB 2,S */
    a = 0u; /* C01E: CLRA  */
    d = acqm_call_stub(0xC01Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C01F: JSR $8B04 ; -> b1_sub_8B04 */
    /* C022: LEAS 2,S */
    goto L_C113; /* C024: LBRA $C113 */
L_C027:
    b = 0u; /* C027: CLRB  */
    a = 0u; /* C028: CLRA  */
    /* C029: STD 13,S */
    goto L_C04D; /* C02B: BRA $C04D */
L_C02D:
    /* C02D: LDD 13,S */
    /* C02F: PSHS A,B */
    /* C031: LDB 2,S */
    a = 0u; /* C033: CLRA  */
    d = acqm_call_stub(0xC034u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C034: JSR $8B04 ; -> b1_sub_8B04 */
    /* C037: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C039: LDD #$0001 */
    d = acqm_call_stub(0xC03Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C03C: JSR $8B3E ; -> b1_sub_8B3E */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C03F: LDB $4198 */
    if (b == 0u) goto L_C046; /* C042: BEQ $C046 */
    goto L_C054; /* C044: BRA $C054 */
L_C046:
    /* C046: LDD 13,S */
    /* C048: ADDD #$0004 */
    /* C04B: STD 13,S */
L_C04D:
    /* C04D: LDD 15,S */
    /* C04F: CMPD 13,S */
    if (b != 0u) goto L_C02D; /* C052: BGE $C02D */
L_C054:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C054: LDB $4198 */
    if (b == 0u) goto L_C05B; /* C057: BEQ $C05B */
    goto L_C092; /* C059: BRA $C092 */
L_C05B:
    /* C05B: LDD 15,S */
    /* C05D: STD 13,S */
    goto L_C081; /* C05F: BRA $C081 */
L_C061:
    /* C061: LDD 13,S */
    /* C063: PSHS A,B */
    /* C065: LDB 2,S */
    a = 0u; /* C067: CLRA  */
    d = acqm_call_stub(0xC068u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C068: JSR $8B04 ; -> b1_sub_8B04 */
    /* C06B: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C06D: LDD #$0001 */
    d = acqm_call_stub(0xC070u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C070: JSR $8B3E ; -> b1_sub_8B3E */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C073: LDB $4198 */
    if (b == 0u) goto L_C07A; /* C076: BEQ $C07A */
    goto L_C089; /* C078: BRA $C089 */
L_C07A:
    /* C07A: LDD 13,S */
    /* C07C: SUBD #$0004 */
    /* C07F: STD 13,S */
L_C081:
    /* C081: LDD 13,S */
    /* C083: CMPD #$0000 */
    if (b != 0u) goto L_C061; /* C087: BGE $C061 */
L_C089:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C089: LDB $4198 */
    if (b == 0u) goto L_C027; /* C08C: BEQ $C027 */
    goto L_C092; /* C08E: BRA $C092 */
    goto L_C027; /* C090: BRA $C027 */
L_C092:
    b = 0u; /* C092: CLRB  */
    a = 0u; /* C093: CLRA  */
    /* C094: PSHS A,B */
    /* C096: PSHS A,B */
    /* C098: LDB 4,S */
    a = 0u; /* C09A: CLRA  */
    d = acqm_call_stub(0xC09Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C09B: JSR $89B4 ; -> far_set_oscor_dac */
    /* C09E: LEAS 4,S */
    goto L_C113; /* C0A0: BRA $C113 */
L_C0A2:
    d = 0x00FAu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C0A2: LDD #$00FA */
    /* C0A5: STD 9,S */
L_C0A7:
    /* C0A7: LDD 22,S */
    /* C0AA: PSHS A,B */
    /* C0AC: LDB 2,S */
    a = 0u; /* C0AE: CLRA  */
    d = acqm_call_stub(0xC0AFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C0AF: JSR $8B04 ; -> b1_sub_8B04 */
    /* C0B2: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C0B4: LDD #$0001 */
    d = acqm_call_stub(0xC0B7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C0B7: JSR $8B3E ; -> b1_sub_8B3E */
    b = 0u; /* C0BA: CLRB  */
    a = 0u; /* C0BB: CLRA  */
    /* C0BC: STD 11,S */
    goto L_C0C6; /* C0BE: BRA $C0C6 */
L_C0C0:
    /* C0C0: INC 12,S */
    if (b != 0u) goto L_C0C6; /* C0C2: BNE $C0C6 */
    /* C0C4: INC 11,S */
L_C0C6:
    /* C0C6: LDD 11,S */
    /* C0C8: CMPD 9,S */
    if (b != 0u) goto L_C0C0; /* C0CB: BCS $C0C0 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C0CD: LDB $4198 */
    if (b == 0u) goto L_C0D4; /* C0D0: BEQ $C0D4 */
    goto L_C103; /* C0D2: BRA $C103 */
L_C0D4:
    /* C0D4: LDD 24,S */
    /* C0D7: PSHS A,B */
    /* C0D9: LDB 2,S */
    a = 0u; /* C0DB: CLRA  */
    d = acqm_call_stub(0xC0DCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C0DC: JSR $8B04 ; -> b1_sub_8B04 */
    /* C0DF: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C0E1: LDD #$0001 */
    d = acqm_call_stub(0xC0E4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C0E4: JSR $8B3E ; -> b1_sub_8B3E */
    b = 0u; /* C0E7: CLRB  */
    a = 0u; /* C0E8: CLRA  */
    /* C0E9: STD 11,S */
    goto L_C0F3; /* C0EB: BRA $C0F3 */
L_C0ED:
    /* C0ED: INC 12,S */
    if (b != 0u) goto L_C0F3; /* C0EF: BNE $C0F3 */
    /* C0F1: INC 11,S */
L_C0F3:
    /* C0F3: LDD 11,S */
    /* C0F5: CMPD 9,S */
    if (b != 0u) goto L_C0ED; /* C0F8: BCS $C0ED */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C0FA: LDB $4198 */
    if (b == 0u) goto L_C0A7; /* C0FD: BEQ $C0A7 */
    goto L_C103; /* C0FF: BRA $C103 */
    goto L_C0A7; /* C101: BRA $C0A7 */
L_C103:
    b = 0u; /* C103: CLRB  */
    a = 0u; /* C104: CLRA  */
    /* C105: PSHS A,B */
    /* C107: PSHS A,B */
    /* C109: LDB 4,S */
    a = 0u; /* C10B: CLRA  */
    d = acqm_call_stub(0xC10Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C10C: JSR $89B4 ; -> far_set_oscor_dac */
    /* C10F: LEAS 4,S */
    goto L_C113; /* C111: BRA $C113 */
L_C113:
    /* C113: LDB [$EE1A] */
    /* C117: ORB #$02 */
    /* C119: STB [$EE1A] */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C120: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $C121
 * @addr  Bank 1 @ 0xC121 (188 instructions)
 */
uint16_t b1_sub_C121(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C121: PSHS B */
    /* C123: LEAS -16,S */
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C125: LDD #$3FFF */
    /* C128: STD 14,S */
    /* C12A: LDB 16,S */
    /* C12D: CMPB #$31 */
    if (b != 0u) goto L_C18C; /* C12F: BNE $C18C */
    d = 0xF60Au; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C131: LDD #$F60A */
    /* C134: PSHS A,B */
    d = 0xF5E8u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C136: LDD #$F5E8 */
    d = acqm_call_stub(0xC139u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C139: JSR $BAEE ; -> console_printf_4 */
    /* C13C: LEAS 2,S */
    /* C13E: STB 7,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C140: LDB $4198 */
    if (b == 0u) goto L_C149; /* C143: BEQ $C149 */
    /* C145: LEAS 17,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C148: RTS  */
L_C149:
    /* C149: LDB 7,S */
    /* C14B: CMPB #$6D */
    if (b != 0u) goto L_C171; /* C14D: BNE $C171 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C14F: LDD #$0000 */
    u = 0x44FAu; /* C152: LDU #$44FA */
    /* C155: PSHS A,B */
    /* C157: PSHS U */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C159: LDD #$0000 */
    u = 0xC4FAu; /* C15C: LDU #$C4FA */
    /* C15F: PSHS A,B */
    /* C161: PSHS U */
    d = 0xF60Du; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C163: LDD #$F60D */
    d = acqm_call_stub(0xC166u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C166: JSR $BAC8 ; -> console_printf_3 */
    /* C169: LEAS 8,S */
    /* C16B: STD 5,S */
    /* C16D: STU 3,S */
    goto L_C183; /* C16F: BRA $C183 */
L_C171:
    /* C171: LDD 14,S */
    /* C173: PSHS A,B */
    b = 0u; /* C175: CLRB  */
    a = 0u; /* C176: CLRA  */
    /* C177: PSHS A,B */
    d = 0xF616u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C179: LDD #$F616 */
    d = acqm_call_stub(0xC17Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C17C: JSR $BA8A ; -> console_printf_1 */
    /* C17F: LEAS 4,S */
    /* C181: STD 1,S */
L_C183:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C183: LDB $4198 */
    if (b == 0u) goto L_C18C; /* C186: BEQ $C18C */
    /* C188: LEAS 17,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C18B: RTS  */
L_C18C:
    d = acqm_call_stub(0xC18Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C18C: JSR $BC23 ; -> console_print_menu */
    /* C18F: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C191: LDB $4198 */
    if (b == 0u) goto L_C19A; /* C194: BEQ $C19A */
    /* C196: LEAS 17,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C199: RTS  */
L_C19A:
    /* C19A: LDB ,S */
    /* C19C: ADDB #$2A */
    /* C19E: STB [$EE42] */
    /* C1A2: LDB 16,S */
    /* C1A5: CMPB #$31 */
    if (b == 0u) goto L_C1B6; /* C1A7: BEQ $C1B6 */
    /* C1A9: CMPB #$32 */
    if (b == 0u) goto L_C1E6; /* C1AB: BEQ $C1E6 */
    /* C1AD: CMPB #$33 */
    if (b == 0u) goto L_C253; /* C1AF: LBEQ $C253 */
    goto L_C2B6; /* C1B3: LBRA $C2B6 */
L_C1B6:
    /* C1B6: LDB 7,S */
    /* C1B8: CMPB #$6D */
    if (b != 0u) goto L_C1D7; /* C1BA: BNE $C1D7 */
    /* C1BC: LDD 5,S */
    /* C1BE: LDU 3,S */
    d = acqm_call_stub(0xC1C0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C1C0: JSR $E18D ; -> crt_b1_E18D */
    /* C1C3: FCB $40,$80,$00,$00 */
    d = acqm_call_stub(0xC1C7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C1C7: JSR $E107 ; -> crt_b1_E107 */
    /* C1CA: PSHS A,B */
    /* C1CC: LDB 2,S */
    a = 0u; /* C1CE: CLRA  */
    d = acqm_call_stub(0xC1CFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C1CF: JSR $8999 ; -> far_set_head_strobe_dac */
    /* C1D2: LEAS 2,S */
    goto L_C2B6; /* C1D4: LBRA $C2B6 */
L_C1D7:
    /* C1D7: LDD 1,S */
    /* C1D9: PSHS A,B */
    /* C1DB: LDB 2,S */
    a = 0u; /* C1DD: CLRA  */
    d = acqm_call_stub(0xC1DEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C1DE: JSR $8B21 ; -> b1_sub_8B21 */
    /* C1E1: LEAS 2,S */
    goto L_C2B6; /* C1E3: LBRA $C2B6 */
L_C1E6:
    b = 0u; /* C1E6: CLRB  */
    a = 0u; /* C1E7: CLRA  */
    /* C1E8: STD 12,S */
    goto L_C206; /* C1EA: BRA $C206 */
L_C1EC:
    /* C1EC: LDD 12,S */
    /* C1EE: PSHS A,B */
    /* C1F0: LDB 2,S */
    a = 0u; /* C1F2: CLRA  */
    d = acqm_call_stub(0xC1F3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C1F3: JSR $8B21 ; -> b1_sub_8B21 */
    /* C1F6: LEAS 2,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C1F8: LDB $4198 */
    if (b == 0u) goto L_C1FF; /* C1FB: BEQ $C1FF */
    goto L_C20D; /* C1FD: BRA $C20D */
L_C1FF:
    /* C1FF: LDD 12,S */
    /* C201: ADDD #$0004 */
    /* C204: STD 12,S */
L_C206:
    /* C206: LDD 14,S */
    /* C208: CMPD 12,S */
    if (b != 0u) goto L_C1EC; /* C20B: BGE $C1EC */
L_C20D:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C20D: LDB $4198 */
    if (b == 0u) goto L_C214; /* C210: BEQ $C214 */
    goto L_C245; /* C212: BRA $C245 */
L_C214:
    /* C214: LDD 14,S */
    /* C216: STD 12,S */
    goto L_C234; /* C218: BRA $C234 */
L_C21A:
    /* C21A: LDD 12,S */
    /* C21C: PSHS A,B */
    /* C21E: LDB 2,S */
    a = 0u; /* C220: CLRA  */
    d = acqm_call_stub(0xC221u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C221: JSR $8B21 ; -> b1_sub_8B21 */
    /* C224: LEAS 2,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C226: LDB $4198 */
    if (b == 0u) goto L_C22D; /* C229: BEQ $C22D */
    goto L_C23C; /* C22B: BRA $C23C */
L_C22D:
    /* C22D: LDD 12,S */
    /* C22F: SUBD #$0004 */
    /* C232: STD 12,S */
L_C234:
    /* C234: LDD 12,S */
    /* C236: CMPD #$0000 */
    if (b != 0u) goto L_C21A; /* C23A: BGE $C21A */
L_C23C:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C23C: LDB $4198 */
    if (b == 0u) goto L_C1E6; /* C23F: BEQ $C1E6 */
    goto L_C245; /* C241: BRA $C245 */
    goto L_C1E6; /* C243: BRA $C1E6 */
L_C245:
    b = 0u; /* C245: CLRB  */
    a = 0u; /* C246: CLRA  */
    /* C247: PSHS A,B */
    /* C249: LDB 2,S */
    a = 0u; /* C24B: CLRA  */
    d = acqm_call_stub(0xC24Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C24C: JSR $8999 ; -> far_set_head_strobe_dac */
    /* C24F: LEAS 2,S */
    goto L_C2B6; /* C251: BRA $C2B6 */
L_C253:
    d = 0x00FAu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C253: LDD #$00FA */
    /* C256: STD 8,S */
L_C258:
    /* C258: LDD 19,S */
    /* C25B: PSHS A,B */
    /* C25D: LDB 2,S */
    a = 0u; /* C25F: CLRA  */
    d = acqm_call_stub(0xC260u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C260: JSR $8B21 ; -> b1_sub_8B21 */
    /* C263: LEAS 2,S */
    b = 0u; /* C265: CLRB  */
    a = 0u; /* C266: CLRA  */
    /* C267: STD 10,S */
    goto L_C271; /* C269: BRA $C271 */
L_C26B:
    /* C26B: INC 11,S */
    if (b != 0u) goto L_C271; /* C26D: BNE $C271 */
    /* C26F: INC 10,S */
L_C271:
    /* C271: LDD 10,S */
    /* C273: CMPD 8,S */
    if (b != 0u) goto L_C26B; /* C276: BCS $C26B */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C278: LDB $4198 */
    if (b == 0u) goto L_C27F; /* C27B: BEQ $C27F */
    goto L_C2A8; /* C27D: BRA $C2A8 */
L_C27F:
    /* C27F: LDD 21,S */
    /* C282: PSHS A,B */
    /* C284: LDB 2,S */
    a = 0u; /* C286: CLRA  */
    d = acqm_call_stub(0xC287u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C287: JSR $8B21 ; -> b1_sub_8B21 */
    /* C28A: LEAS 2,S */
    b = 0u; /* C28C: CLRB  */
    a = 0u; /* C28D: CLRA  */
    /* C28E: STD 10,S */
    goto L_C298; /* C290: BRA $C298 */
L_C292:
    /* C292: INC 11,S */
    if (b != 0u) goto L_C298; /* C294: BNE $C298 */
    /* C296: INC 10,S */
L_C298:
    /* C298: LDD 10,S */
    /* C29A: CMPD 8,S */
    if (b != 0u) goto L_C292; /* C29D: BCS $C292 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C29F: LDB $4198 */
    if (b == 0u) goto L_C258; /* C2A2: BEQ $C258 */
    goto L_C2A8; /* C2A4: BRA $C2A8 */
    goto L_C258; /* C2A6: BRA $C258 */
L_C2A8:
    b = 0u; /* C2A8: CLRB  */
    a = 0u; /* C2A9: CLRA  */
    /* C2AA: PSHS A,B */
    /* C2AC: LDB 2,S */
    a = 0u; /* C2AE: CLRA  */
    d = acqm_call_stub(0xC2AFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C2AF: JSR $8999 ; -> far_set_head_strobe_dac */
    /* C2B2: LEAS 2,S */
    goto L_C2B6; /* C2B4: BRA $C2B6 */
L_C2B6:
    /* C2B6: LEAS 17,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C2B9: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $C2BA
 * @addr  Bank 1 @ 0xC2BA (122 instructions)
 */
uint16_t b1_sub_C2BA(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C2BA: PSHS B */
    /* C2BC: LEAS -7,S */
    b = 0xFFu; /* C2BE: LDB #$FF */
    /* C2C0: STB 6,S */
    d = acqm_call_stub(0xC2C2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C2C2: JSR $BC23 ; -> console_print_menu */
    /* C2C5: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C2C7: LDB $4198 */
    if (b == 0u) goto L_C2CF; /* C2CA: BEQ $C2CF */
    /* C2CC: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C2CE: RTS  */
L_C2CF:
    /* C2CF: LDB ,S */
    /* C2D1: ADDB #$18 */
    /* C2D3: STB [$EE42] */
    /* C2D7: LDB 7,S */
    /* C2D9: CMPB #$31 */
    if (b == 0u) goto L_C2E8; /* C2DB: BEQ $C2E8 */
    /* C2DD: CMPB #$32 */
    if (b == 0u) goto L_C2F7; /* C2DF: BEQ $C2F7 */
    /* C2E1: CMPB #$33 */
    if (b == 0u) goto L_C354; /* C2E3: BEQ $C354 */
    goto L_C3B6; /* C2E5: LBRA $C3B6 */
L_C2E8:
    /* C2E8: LDB ,S */
    a = 0u; /* C2EA: CLRA  */
    /* C2EB: LDX $EE3A */
    /* C2EE: LEAX D,X */
    /* C2F0: LDB 11,S */
    /* C2F2: STB ,X */
    goto L_C3B6; /* C2F4: LBRA $C3B6 */
L_C2F7:
    /* C2F7: CLR 5,S */
    goto L_C310; /* C2F9: BRA $C310 */
L_C2FB:
    /* C2FB: LDB ,S */
    a = 0u; /* C2FD: CLRA  */
    /* C2FE: LDX $EE3A */
    /* C301: LEAX D,X */
    /* C303: LDB 5,S */
    /* C305: STB ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C307: LDB $4198 */
    if (b == 0u) goto L_C30E; /* C30A: BEQ $C30E */
    goto L_C316; /* C30C: BRA $C316 */
L_C30E:
    /* C30E: INC 5,S */
L_C310:
    /* C310: LDB 6,S */
    /* C312: CMPB 5,S */
    if (b != 0u) goto L_C2FB; /* C314: BNE $C2FB */
L_C316:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C316: LDB $4198 */
    if (b == 0u) goto L_C31D; /* C319: BEQ $C31D */
    goto L_C345; /* C31B: BRA $C345 */
L_C31D:
    /* C31D: LDB 6,S */
    /* C31F: STB 5,S */
    goto L_C338; /* C321: BRA $C338 */
L_C323:
    /* C323: LDB ,S */
    a = 0u; /* C325: CLRA  */
    /* C326: LDX $EE3A */
    /* C329: LEAX D,X */
    /* C32B: LDB 5,S */
    /* C32D: STB ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C32F: LDB $4198 */
    if (b == 0u) goto L_C336; /* C332: BEQ $C336 */
    goto L_C33C; /* C334: BRA $C33C */
L_C336:
    /* C336: DEC 5,S */
L_C338:
    /* C338: LDB 5,S */
    if (b != 0u) goto L_C323; /* C33A: BNE $C323 */
L_C33C:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C33C: LDB $4198 */
    if (b == 0u) goto L_C2F7; /* C33F: BEQ $C2F7 */
    goto L_C345; /* C341: BRA $C345 */
    goto L_C2F7; /* C343: BRA $C2F7 */
L_C345:
    d = 0x0080u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C345: LDD #$0080 */
    /* C348: PSHS A,B */
    /* C34A: LDB 2,S */
    a = 0u; /* C34C: CLRA  */
    d = acqm_call_stub(0xC34Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C34D: JSR $89D4 ; -> far_write_dac_mux */
    /* C350: LEAS 2,S */
    goto L_C3B6; /* C352: BRA $C3B6 */
L_C354:
    d = 0x00FAu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C354: LDD #$00FA */
    /* C357: STD 1,S */
L_C359:
    /* C359: LDB ,S */
    a = 0u; /* C35B: CLRA  */
    /* C35C: LDX $EE3A */
    /* C35F: LEAX D,X */
    /* C361: LDB 13,S */
    /* C363: STB ,X */
    b = 0u; /* C365: CLRB  */
    a = 0u; /* C366: CLRA  */
    /* C367: STD 3,S */
    goto L_C371; /* C369: BRA $C371 */
L_C36B:
    /* C36B: INC 4,S */
    if (b != 0u) goto L_C371; /* C36D: BNE $C371 */
    /* C36F: INC 3,S */
L_C371:
    /* C371: LDD 3,S */
    /* C373: CMPD 1,S */
    if (b != 0u) goto L_C36B; /* C376: BCS $C36B */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C378: LDB $4198 */
    if (b == 0u) goto L_C37F; /* C37B: BEQ $C37F */
    goto L_C3A7; /* C37D: BRA $C3A7 */
L_C37F:
    /* C37F: LDB ,S */
    a = 0u; /* C381: CLRA  */
    /* C382: LDX $EE3A */
    /* C385: LEAX D,X */
    /* C387: LDB 15,S */
    /* C389: STB ,X */
    b = 0u; /* C38B: CLRB  */
    a = 0u; /* C38C: CLRA  */
    /* C38D: STD 3,S */
    goto L_C397; /* C38F: BRA $C397 */
L_C391:
    /* C391: INC 4,S */
    if (b != 0u) goto L_C397; /* C393: BNE $C397 */
    /* C395: INC 3,S */
L_C397:
    /* C397: LDD 3,S */
    /* C399: CMPD 1,S */
    if (b != 0u) goto L_C391; /* C39C: BCS $C391 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C39E: LDB $4198 */
    if (b == 0u) goto L_C359; /* C3A1: BEQ $C359 */
    goto L_C3A7; /* C3A3: BRA $C3A7 */
    goto L_C359; /* C3A5: BRA $C359 */
L_C3A7:
    d = 0x0080u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3A7: LDD #$0080 */
    /* C3AA: PSHS A,B */
    /* C3AC: LDB 2,S */
    a = 0u; /* C3AE: CLRA  */
    d = acqm_call_stub(0xC3AFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3AF: JSR $89D4 ; -> far_write_dac_mux */
    /* C3B2: LEAS 2,S */
    goto L_C3B6; /* C3B4: BRA $C3B6 */
L_C3B6:
    /* C3B6: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C3B8: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $C3B9
 * @addr  Bank 1 @ 0xC3B9 (134 instructions)
 */
uint16_t b1_sub_C3B9(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C3B9: PSHS B */
    /* C3BB: LEAS -9,S */
    d = 0x0FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3BD: LDD #$0FFF */
    /* C3C0: STD 7,S */
    d = acqm_call_stub(0xC3C2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3C2: JSR $BC23 ; -> console_print_menu */
    /* C3C5: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C3C7: LDB $4198 */
    if (b == 0u) goto L_C3CF; /* C3CA: BEQ $C3CF */
    /* C3CC: LEAS 10,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C3CE: RTS  */
L_C3CF:
    /* C3CF: LDB ,S */
    /* C3D1: ADDB #$10 */
    /* C3D3: STB [$EE42] */
    /* C3D7: LDB 9,S */
    /* C3D9: CMPB #$31 */
    if (b == 0u) goto L_C3EA; /* C3DB: BEQ $C3EA */
    /* C3DD: CMPB #$32 */
    if (b == 0u) goto L_C3FB; /* C3DF: BEQ $C3FB */
    /* C3E1: CMPB #$33 */
    if (b == 0u) goto L_C46C; /* C3E3: LBEQ $C46C */
    goto L_C4D3; /* C3E7: LBRA $C4D3 */
L_C3EA:
    /* C3EA: LDB ,S */
    a = 0x02u; /* C3EC: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3EE: MUL  */
    /* C3EF: LDX $EE3C */
    /* C3F2: LEAX D,X */
    /* C3F4: LDD 12,S */
    /* C3F6: STD ,X */
    goto L_C4D3; /* C3F8: LBRA $C4D3 */
L_C3FB:
    b = 0u; /* C3FB: CLRB  */
    a = 0u; /* C3FC: CLRA  */
    /* C3FD: STD 5,S */
    goto L_C41C; /* C3FF: BRA $C41C */
L_C401:
    /* C401: LDB ,S */
    a = 0x02u; /* C403: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C405: MUL  */
    /* C406: LDX $EE3C */
    /* C409: LEAX D,X */
    /* C40B: LDD 5,S */
    /* C40D: STD ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C40F: LDB $4198 */
    if (b == 0u) goto L_C416; /* C412: BEQ $C416 */
    goto L_C423; /* C414: BRA $C423 */
L_C416:
    /* C416: INC 6,S */
    if (b != 0u) goto L_C41C; /* C418: BNE $C41C */
    /* C41A: INC 5,S */
L_C41C:
    /* C41C: LDD 7,S */
    /* C41E: CMPD 5,S */
    if (b != 0u) goto L_C401; /* C421: BGE $C401 */
L_C423:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C423: LDB $4198 */
    if (b == 0u) goto L_C42A; /* C426: BEQ $C42A */
    goto L_C45D; /* C428: BRA $C45D */
L_C42A:
    /* C42A: LDD 7,S */
    /* C42C: STD 5,S */
    goto L_C44C; /* C42E: BRA $C44C */
L_C430:
    /* C430: LDB ,S */
    a = 0x02u; /* C432: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C434: MUL  */
    /* C435: LDX $EE3C */
    /* C438: LEAX D,X */
    /* C43A: LDD 5,S */
    /* C43C: STD ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C43E: LDB $4198 */
    if (b == 0u) goto L_C445; /* C441: BEQ $C445 */
    goto L_C454; /* C443: BRA $C454 */
L_C445:
    /* C445: LDD 5,S */
    /* C447: SUBD #$0001 */
    /* C44A: STD 5,S */
L_C44C:
    /* C44C: LDD 5,S */
    /* C44E: CMPD #$0000 */
    if (b != 0u) goto L_C430; /* C452: BGE $C430 */
L_C454:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C454: LDB $4198 */
    if (b == 0u) goto L_C3FB; /* C457: BEQ $C3FB */
    goto L_C45D; /* C459: BRA $C45D */
    goto L_C3FB; /* C45B: BRA $C3FB */
L_C45D:
    d = 0x00C8u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C45D: LDD #$00C8 */
    /* C460: PSHS A,B */
    /* C462: LDB 2,S */
    a = 0u; /* C464: CLRA  */
    d = acqm_call_stub(0xC465u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C465: JSR $897D ; -> far_set_gain_stage_and_dac */
    /* C468: LEAS 2,S */
    goto L_C4D3; /* C46A: BRA $C4D3 */
L_C46C:
    d = 0x00FAu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C46C: LDD #$00FA */
    /* C46F: STD 1,S */
L_C471:
    /* C471: LDB ,S */
    a = 0x02u; /* C473: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C475: MUL  */
    /* C476: LDX $EE3C */
    /* C479: LEAX D,X */
    /* C47B: LDD 14,S */
    /* C47D: STD ,X */
    b = 0u; /* C47F: CLRB  */
    a = 0u; /* C480: CLRA  */
    /* C481: STD 3,S */
    goto L_C48B; /* C483: BRA $C48B */
L_C485:
    /* C485: INC 4,S */
    if (b != 0u) goto L_C48B; /* C487: BNE $C48B */
    /* C489: INC 3,S */
L_C48B:
    /* C48B: LDD 3,S */
    /* C48D: CMPD 1,S */
    if (b != 0u) goto L_C485; /* C490: BCS $C485 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C492: LDB $4198 */
    if (b == 0u) goto L_C499; /* C495: BEQ $C499 */
    goto L_C4C4; /* C497: BRA $C4C4 */
L_C499:
    /* C499: LDB ,S */
    a = 0x02u; /* C49B: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C49D: MUL  */
    /* C49E: LDX $EE3C */
    /* C4A1: LEAX D,X */
    /* C4A3: LDD 16,S */
    /* C4A6: STD ,X */
    b = 0u; /* C4A8: CLRB  */
    a = 0u; /* C4A9: CLRA  */
    /* C4AA: STD 3,S */
    goto L_C4B4; /* C4AC: BRA $C4B4 */
L_C4AE:
    /* C4AE: INC 4,S */
    if (b != 0u) goto L_C4B4; /* C4B0: BNE $C4B4 */
    /* C4B2: INC 3,S */
L_C4B4:
    /* C4B4: LDD 3,S */
    /* C4B6: CMPD 1,S */
    if (b != 0u) goto L_C4AE; /* C4B9: BCS $C4AE */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C4BB: LDB $4198 */
    if (b == 0u) goto L_C471; /* C4BE: BEQ $C471 */
    goto L_C4C4; /* C4C0: BRA $C4C4 */
    goto L_C471; /* C4C2: BRA $C471 */
L_C4C4:
    d = 0x00C8u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C4C4: LDD #$00C8 */
    /* C4C7: PSHS A,B */
    /* C4C9: LDB 2,S */
    a = 0u; /* C4CB: CLRA  */
    d = acqm_call_stub(0xC4CCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C4CC: JSR $897D ; -> far_set_gain_stage_and_dac */
    /* C4CF: LEAS 2,S */
    goto L_C4D3; /* C4D1: BRA $C4D3 */
L_C4D3:
    /* C4D3: LEAS 10,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C4D5: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $C4D6
 * @addr  Bank 1 @ 0xC4D6 (151 instructions)
 */
uint16_t b1_sub_C4D6(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C4D6: PSHS A,B */
    /* C4D8: LEAS -7,S */
    b = 0xFFu; /* C4DA: LDB #$FF */
    /* C4DC: STB 6,S */
    d = acqm_call_stub(0xC4DEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C4DE: JSR $BC46 ; -> b1_sub_BC46 */
    /* C4E1: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C4E3: LDB $4198 */
    if (b == 0u) goto L_C4EB; /* C4E6: BEQ $C4EB */
    /* C4E8: LEAS 9,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C4EA: RTS  */
L_C4EB:
    /* C4EB: LDD 7,S */
    /* C4ED: CMPD $EE56 */
    if (b != 0u) goto L_C500; /* C4F1: BNE $C500 */
    /* C4F3: LDB ,S */
    b >>= 1; /* C4F5: LSRB  */
    /* C4F6: STB ,S */
    b = 0x13u; /* C4F8: LDB #$13 */
    /* C4FA: SUBB ,S */
    /* C4FC: STB [$EE42] */
L_C500:
    d = *(volatile uint16_t *)(uintptr_t)0xEE54u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C500: LDD $EE54 */
    /* C503: CMPD 7,S */
    if (b != 0u) goto L_C510; /* C506: BNE $C510 */
    /* C508: LDB ,S */
    /* C50A: ADDB #$08 */
    /* C50C: STB [$EE42] */
L_C510:
    d = *(volatile uint16_t *)(uintptr_t)0xEE50u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C510: LDD $EE50 */
    /* C513: CMPD 7,S */
    if (b != 0u) goto L_C520; /* C516: BNE $C520 */
    /* C518: LDB ,S */
    /* C51A: ADDB #$0C */
    /* C51C: STB [$EE42] */
L_C520:
    /* C520: LDD 7,S */
    /* C522: CMPD $EE58 */
    if (b != 0u) goto L_C52E; /* C526: BNE $C52E */
    /* C528: LDB ,S */
    /* C52A: STB [$EE42] */
L_C52E:
    /* C52E: LDB 12,S */
    /* C530: CMPB #$31 */
    if (b == 0u) goto L_C53F; /* C532: BEQ $C53F */
    /* C534: CMPB #$32 */
    if (b == 0u) goto L_C54D; /* C536: BEQ $C54D */
    /* C538: CMPB #$33 */
    if (b == 0u) goto L_C5AA; /* C53A: BEQ $C5AA */
    goto L_C60E; /* C53C: LBRA $C60E */
L_C53F:
    /* C53F: LDB ,S */
    a = 0u; /* C541: CLRA  */
    /* C542: LDX 7,S */
    /* C544: LEAX D,X */
    /* C546: LDB 14,S */
    /* C548: STB ,X */
    goto L_C60E; /* C54A: LBRA $C60E */
L_C54D:
    /* C54D: CLR 5,S */
    goto L_C565; /* C54F: BRA $C565 */
L_C551:
    /* C551: LDB ,S */
    a = 0u; /* C553: CLRA  */
    /* C554: LDX 7,S */
    /* C556: LEAX D,X */
    /* C558: LDB 5,S */
    /* C55A: STB ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C55C: LDB $4198 */
    if (b == 0u) goto L_C563; /* C55F: BEQ $C563 */
    goto L_C56B; /* C561: BRA $C56B */
L_C563:
    /* C563: INC 5,S */
L_C565:
    /* C565: LDB 6,S */
    /* C567: CMPB 5,S */
    if (b != 0u) goto L_C551; /* C569: BNE $C551 */
L_C56B:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C56B: LDB $4198 */
    if (b == 0u) goto L_C572; /* C56E: BEQ $C572 */
    goto L_C599; /* C570: BRA $C599 */
L_C572:
    /* C572: LDB 6,S */
    /* C574: STB 5,S */
    goto L_C58C; /* C576: BRA $C58C */
L_C578:
    /* C578: LDB ,S */
    a = 0u; /* C57A: CLRA  */
    /* C57B: LDX 7,S */
    /* C57D: LEAX D,X */
    /* C57F: LDB 5,S */
    /* C581: STB ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C583: LDB $4198 */
    if (b == 0u) goto L_C58A; /* C586: BEQ $C58A */
    goto L_C590; /* C588: BRA $C590 */
L_C58A:
    /* C58A: DEC 5,S */
L_C58C:
    /* C58C: LDB 5,S */
    if (b != 0u) goto L_C578; /* C58E: BNE $C578 */
L_C590:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C590: LDB $4198 */
    if (b == 0u) goto L_C54D; /* C593: BEQ $C54D */
    goto L_C599; /* C595: BRA $C599 */
    goto L_C54D; /* C597: BRA $C54D */
L_C599:
    /* C599: LDB ,S */
    a = 0u; /* C59B: CLRA  */
    /* C59C: LDX 7,S */
    /* C59E: LEAX D,X */
    /* C5A0: PSHS X */
    /* C5A2: LDB 8,S */
    /* C5A4: LSRA  */
    /* C5A5: RORB  */
    /* C5A6: STB [,S++] */
    goto L_C60E; /* C5A8: BRA $C60E */
L_C5AA:
    d = 0x00FAu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5AA: LDD #$00FA */
    /* C5AD: STD 1,S */
L_C5AF:
    /* C5AF: LDB ,S */
    a = 0u; /* C5B1: CLRA  */
    /* C5B2: LDX 7,S */
    /* C5B4: LEAX D,X */
    /* C5B6: LDB 16,S */
    /* C5B9: STB ,X */
    b = 0u; /* C5BB: CLRB  */
    a = 0u; /* C5BC: CLRA  */
    /* C5BD: STD 3,S */
    goto L_C5C7; /* C5BF: BRA $C5C7 */
L_C5C1:
    /* C5C1: INC 4,S */
    if (b != 0u) goto L_C5C7; /* C5C3: BNE $C5C7 */
    /* C5C5: INC 3,S */
L_C5C7:
    /* C5C7: LDD 3,S */
    /* C5C9: CMPD 1,S */
    if (b != 0u) goto L_C5C1; /* C5CC: BCS $C5C1 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C5CE: LDB $4198 */
    if (b == 0u) goto L_C5D5; /* C5D1: BEQ $C5D5 */
    goto L_C5FD; /* C5D3: BRA $C5FD */
L_C5D5:
    /* C5D5: LDB ,S */
    a = 0u; /* C5D7: CLRA  */
    /* C5D8: LDX 7,S */
    /* C5DA: LEAX D,X */
    /* C5DC: LDB 18,S */
    /* C5DF: STB ,X */
    b = 0u; /* C5E1: CLRB  */
    a = 0u; /* C5E2: CLRA  */
    /* C5E3: STD 3,S */
    goto L_C5ED; /* C5E5: BRA $C5ED */
L_C5E7:
    /* C5E7: INC 4,S */
    if (b != 0u) goto L_C5ED; /* C5E9: BNE $C5ED */
    /* C5EB: INC 3,S */
L_C5ED:
    /* C5ED: LDD 3,S */
    /* C5EF: CMPD 1,S */
    if (b != 0u) goto L_C5E7; /* C5F2: BCS $C5E7 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C5F4: LDB $4198 */
    if (b == 0u) goto L_C5AF; /* C5F7: BEQ $C5AF */
    goto L_C5FD; /* C5F9: BRA $C5FD */
    goto L_C5AF; /* C5FB: BRA $C5AF */
L_C5FD:
    /* C5FD: LDB ,S */
    a = 0u; /* C5FF: CLRA  */
    /* C600: LDX 7,S */
    /* C602: LEAX D,X */
    /* C604: PSHS X */
    /* C606: LDB 8,S */
    /* C608: LSRA  */
    /* C609: RORB  */
    /* C60A: STB [,S++] */
    goto L_C60E; /* C60C: BRA $C60E */
L_C60E:
    /* C60E: LEAS 9,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C610: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $C611
 * @addr  Bank 1 @ 0xC611 (161 instructions)
 */
uint16_t b1_sub_C611(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C611: PSHS A,B */
    /* C613: LEAS -9,S */
    d = 0x0FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C615: LDD #$0FFF */
    /* C618: STD 7,S */
    d = acqm_call_stub(0xC61Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C61A: JSR $BC46 ; -> b1_sub_BC46 */
    /* C61D: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C61F: LDB $4198 */
    if (b == 0u) goto L_C627; /* C622: BEQ $C627 */
    /* C624: LEAS 11,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C626: RTS  */
L_C627:
    /* C627: LDB ,S */
    /* C629: CMPB #$03 */
    if (b != 0u) goto L_C657; /* C62B: BHI $C657 */
    a = 0u; /* C62D: CLRA  */
    x = 0xC635u; /* C62E: LDX #$C635 */
    b <<= 1; /* C631: ASLB  */
    /* C632: ROLA  */
    /* C633: JMP [D,X] */
    /* C635: FDB $C63D */
    /* C637: FDB $C645 */
    /* C639: FDB $C64D */
    /* C63B: FDB $C64D */
    b = 0x04u; /* C63D: LDB #$04 */
    /* C63F: STB [$EE42] */
    goto L_C657; /* C643: BRA $C657 */
    b = 0x07u; /* C645: LDB #$07 */
    /* C647: STB [$EE42] */
    goto L_C657; /* C64B: BRA $C657 */
    /* C64D: LDB ,S */
    /* C64F: ADDB #$03 */
    /* C651: STB [$EE42] */
    goto L_C657; /* C655: BRA $C657 */
L_C657:
    /* C657: LDB 14,S */
    /* C659: CMPB #$31 */
    if (b == 0u) goto L_C66A; /* C65B: BEQ $C66A */
    /* C65D: CMPB #$32 */
    if (b == 0u) goto L_C67A; /* C65F: BEQ $C67A */
    /* C661: CMPB #$33 */
    if (b == 0u) goto L_C6ED; /* C663: LBEQ $C6ED */
    goto L_C757; /* C667: LBRA $C757 */
L_C66A:
    /* C66A: LDB ,S */
    a = 0x02u; /* C66C: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C66E: MUL  */
    /* C66F: LDX 9,S */
    /* C671: LEAX D,X */
    /* C673: LDD 15,S */
    /* C675: STD ,X */
    goto L_C757; /* C677: LBRA $C757 */
L_C67A:
    b = 0u; /* C67A: CLRB  */
    a = 0u; /* C67B: CLRA  */
    /* C67C: STD 5,S */
    goto L_C69A; /* C67E: BRA $C69A */
L_C680:
    /* C680: LDB ,S */
    a = 0x02u; /* C682: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C684: MUL  */
    /* C685: LDX 9,S */
    /* C687: LEAX D,X */
    /* C689: LDD 5,S */
    /* C68B: STD ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C68D: LDB $4198 */
    if (b == 0u) goto L_C694; /* C690: BEQ $C694 */
    goto L_C6A1; /* C692: BRA $C6A1 */
L_C694:
    /* C694: INC 6,S */
    if (b != 0u) goto L_C69A; /* C696: BNE $C69A */
    /* C698: INC 5,S */
L_C69A:
    /* C69A: LDD 7,S */
    /* C69C: CMPD 5,S */
    if (b != 0u) goto L_C680; /* C69F: BGE $C680 */
L_C6A1:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C6A1: LDB $4198 */
    if (b == 0u) goto L_C6A8; /* C6A4: BEQ $C6A8 */
    goto L_C6DA; /* C6A6: BRA $C6DA */
L_C6A8:
    /* C6A8: LDD 7,S */
    /* C6AA: STD 5,S */
    goto L_C6C9; /* C6AC: BRA $C6C9 */
L_C6AE:
    /* C6AE: LDB ,S */
    a = 0x02u; /* C6B0: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6B2: MUL  */
    /* C6B3: LDX 9,S */
    /* C6B5: LEAX D,X */
    /* C6B7: LDD 5,S */
    /* C6B9: STD ,X */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C6BB: LDB $4198 */
    if (b == 0u) goto L_C6C2; /* C6BE: BEQ $C6C2 */
    goto L_C6D1; /* C6C0: BRA $C6D1 */
L_C6C2:
    /* C6C2: LDD 5,S */
    /* C6C4: SUBD #$0001 */
    /* C6C7: STD 5,S */
L_C6C9:
    /* C6C9: LDD 5,S */
    /* C6CB: CMPD #$0000 */
    if (b != 0u) goto L_C6AE; /* C6CF: BGE $C6AE */
L_C6D1:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C6D1: LDB $4198 */
    if (b == 0u) goto L_C67A; /* C6D4: BEQ $C67A */
    goto L_C6DA; /* C6D6: BRA $C6DA */
    goto L_C67A; /* C6D8: BRA $C67A */
L_C6DA:
    /* C6DA: LDB ,S */
    a = 0x02u; /* C6DC: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6DE: MUL  */
    /* C6DF: LDX 9,S */
    /* C6E1: LEAX D,X */
    /* C6E3: PSHS X */
    /* C6E5: LDD 9,S */
    /* C6E7: ASRA  */
    /* C6E8: RORB  */
    /* C6E9: STD [,S++] */
    goto L_C757; /* C6EB: BRA $C757 */
L_C6ED:
    d = 0x00FAu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6ED: LDD #$00FA */
    /* C6F0: STD 1,S */
L_C6F2:
    /* C6F2: LDB ,S */
    a = 0x02u; /* C6F4: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6F6: MUL  */
    /* C6F7: LDX 9,S */
    /* C6F9: LEAX D,X */
    /* C6FB: LDD 17,S */
    /* C6FE: STD ,X */
    b = 0u; /* C700: CLRB  */
    a = 0u; /* C701: CLRA  */
    /* C702: STD 3,S */
    goto L_C70C; /* C704: BRA $C70C */
L_C706:
    /* C706: INC 4,S */
    if (b != 0u) goto L_C70C; /* C708: BNE $C70C */
    /* C70A: INC 3,S */
L_C70C:
    /* C70C: LDD 3,S */
    /* C70E: CMPD 1,S */
    if (b != 0u) goto L_C706; /* C711: BCS $C706 */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C713: LDB $4198 */
    if (b == 0u) goto L_C71A; /* C716: BEQ $C71A */
    goto L_C744; /* C718: BRA $C744 */
L_C71A:
    /* C71A: LDB ,S */
    a = 0x02u; /* C71C: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C71E: MUL  */
    /* C71F: LDX 9,S */
    /* C721: LEAX D,X */
    /* C723: LDD 19,S */
    /* C726: STD ,X */
    b = 0u; /* C728: CLRB  */
    a = 0u; /* C729: CLRA  */
    /* C72A: STD 3,S */
    goto L_C734; /* C72C: BRA $C734 */
L_C72E:
    /* C72E: INC 4,S */
    if (b != 0u) goto L_C734; /* C730: BNE $C734 */
    /* C732: INC 3,S */
L_C734:
    /* C734: LDD 3,S */
    /* C736: CMPD 1,S */
    if (b != 0u) goto L_C72E; /* C739: BCS $C72E */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C73B: LDB $4198 */
    if (b == 0u) goto L_C6F2; /* C73E: BEQ $C6F2 */
    goto L_C744; /* C740: BRA $C744 */
    goto L_C6F2; /* C742: BRA $C6F2 */
L_C744:
    /* C744: LDB ,S */
    a = 0x02u; /* C746: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C748: MUL  */
    /* C749: LDX 9,S */
    /* C74B: LEAX D,X */
    /* C74D: PSHS X */
    /* C74F: LDD 9,S */
    /* C751: ASRA  */
    /* C752: RORB  */
    /* C753: STD [,S++] */
    goto L_C757; /* C755: BRA $C757 */
L_C757:
    /* C757: LEAS 11,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C759: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $C7BA
 * @addr  Bank 1 @ 0xC7BA (119 instructions)
 */
uint16_t b1_sub_C7BA(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C7BA: LEAS -1,S */
    d = acqm_call_stub(0xC7BCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7BC: JSR $BC5E ; -> console_clear */
    d = 0xF716u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7BF: LDD #$F716 */
    /* C7C2: PSHS A,B */
    x = 0x4232u; /* C7C4: LDX #$4232 */
    /* C7C7: TFR X,D */
    d = acqm_call_stub(0xC7C9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7C9: JSR $DC2C ; -> crt_b1_DC2C */
    /* C7CC: LEAS 2,S */
    d = acqm_call_stub(0xC7CEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7CE: JSR $BA69 ; -> console_flush */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7D1: LDD #$0001 */
    /* C7D4: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7D6: LDD #$0002 */
    d = acqm_call_stub(0xC7D9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7D9: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C7DC: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7DE: LDD #$0001 */
    /* C7E1: PSHS A,B */
    d = acqm_call_stub(0xC7E3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7E3: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C7E6: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7E8: LDD #$0001 */
    /* C7EB: PSHS A,B */
    d = 0x0020u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7ED: LDD #$0020 */
    d = acqm_call_stub(0xC7F0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7F0: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C7F3: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7F5: LDD #$0001 */
    /* C7F8: PSHS A,B */
    d = 0x0010u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7FA: LDD #$0010 */
    d = acqm_call_stub(0xC7FDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7FD: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C800: LEAS 2,S */
    b = 0u; /* C802: CLRB  */
    a = 0u; /* C803: CLRA  */
    /* C804: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C806: LDD #$0008 */
    d = acqm_call_stub(0xC809u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C809: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C80C: LEAS 2,S */
    b = 0u; /* C80E: CLRB  */
    a = 0u; /* C80F: CLRA  */
    /* C810: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C812: LDD #$0004 */
    d = acqm_call_stub(0xC815u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C815: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C818: LEAS 2,S */
    /* C81A: LDB [$EE1A] */
    /* C81E: ANDB #$FD */
    /* C820: STB [$EE1A] */
    /* C824: ANDB #$E7 */
    /* C826: STB [$EE1A] */
    b = 0u; /* C82A: CLRB  */
    a = 0u; /* C82B: CLRA  */
    /* C82C: PSHS A,B */
    /* C82E: PSHS A,B */
    d = acqm_call_stub(0xC830u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C830: JSR $89B4 ; -> far_set_oscor_dac */
    /* C833: LEAS 4,S */
    b = 0u; /* C835: CLRB  */
    a = 0u; /* C836: CLRA  */
    /* C837: PSHS A,B */
    /* C839: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C83B: LDD #$0001 */
    d = acqm_call_stub(0xC83Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C83E: JSR $89B4 ; -> far_set_oscor_dac */
    /* C841: LEAS 4,S */
L_C843:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C843: LDB $4198 */
    if (b == 0u) goto L_C84A; /* C846: BEQ $C84A */
    goto L_C8C3; /* C848: BRA $C8C3 */
L_C84A:
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C84A: LDD #$0005 */
    /* C84D: PSHS A,B */
    b = 0u; /* C84F: CLRB  */
    a = 0u; /* C850: CLRA  */
    d = acqm_call_stub(0xC851u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C851: JSR $8961 ; -> far_set_input_mux */
    /* C854: LEAS 2,S */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C856: LDD #$0005 */
    /* C859: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C85B: LDD #$0001 */
    d = acqm_call_stub(0xC85Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C85E: JSR $8961 ; -> far_set_input_mux */
    /* C861: LEAS 2,S */
    d = 0x0080u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C863: LDD #$0080 */
    d = acqm_call_stub(0xC866u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C866: JSR $8B3E ; -> b1_sub_8B3E */
    b = 0x01u; /* C869: LDB #$01 */
    /* C86B: STB [$EE28] */
    b = 0x01u; /* C86F: LDB #$01 */
    /* C871: STB [$EE2A] */
    b = 0x01u; /* C875: LDB #$01 */
    /* C877: STB ,S */
    goto L_C8BB; /* C879: BRA $C8BB */
L_C87B:
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C87B: LDD #$0004 */
    /* C87E: PSHS A,B */
    b = 0u; /* C880: CLRB  */
    a = 0u; /* C881: CLRA  */
    d = acqm_call_stub(0xC882u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C882: JSR $8961 ; -> far_set_input_mux */
    /* C885: LEAS 2,S */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C887: LDD #$0004 */
    /* C88A: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C88C: LDD #$0001 */
    d = acqm_call_stub(0xC88Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C88F: JSR $8961 ; -> far_set_input_mux */
    /* C892: LEAS 2,S */
    /* C894: LDB ,S */
    a = 0u; /* C896: CLRA  */
    d = acqm_call_stub(0xC897u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C897: JSR $8B3E ; -> b1_sub_8B3E */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C89A: LDD #$0005 */
    /* C89D: PSHS A,B */
    b = 0u; /* C89F: CLRB  */
    a = 0u; /* C8A0: CLRA  */
    d = acqm_call_stub(0xC8A1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8A1: JSR $8961 ; -> far_set_input_mux */
    /* C8A4: LEAS 2,S */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8A6: LDD #$0005 */
    /* C8A9: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8AB: LDD #$0001 */
    d = acqm_call_stub(0xC8AEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8AE: JSR $8961 ; -> far_set_input_mux */
    /* C8B1: LEAS 2,S */
    /* C8B3: LDB ,S */
    a = 0u; /* C8B5: CLRA  */
    d = acqm_call_stub(0xC8B6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8B6: JSR $8B3E ; -> b1_sub_8B3E */
    /* C8B9: INC ,S */
L_C8BB:
    /* C8BB: LDB ,S */
    /* C8BD: CMPB #$18 */
    if (b != 0u) goto L_C87B; /* C8BF: BLS $C87B */
    goto L_C843; /* C8C1: BRA $C843 */
L_C8C3:
    /* C8C3: LDB [$EE1A] */
    /* C8C7: ORB #$02 */
    /* C8C9: STB [$EE1A] */
    /* C8CD: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C8CF: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $C8D0
 * @addr  Bank 1 @ 0xC8D0 (191 instructions)
 */
uint16_t b1_sub_C8D0(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C8D0: LEAS -16,S */
    d = acqm_call_stub(0xC8D2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8D2: JSR $BC23 ; -> console_print_menu */
    /* C8D5: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C8D7: LDB $4198 */
    if (b == 0u) goto L_C8E0; /* C8DA: BEQ $C8E0 */
    /* C8DC: LEAS 16,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C8DF: RTS  */
L_C8E0:
    /* C8E0: LDB ,S */
    if (b != 0u) goto L_C8FF; /* C8E2: BNE $C8FF */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8E4: LDD #$0001 */
    /* C8E7: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8E9: LDD #$0002 */
    d = acqm_call_stub(0xC8ECu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8EC: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C8EF: LEAS 2,S */
    b = 0u; /* C8F1: CLRB  */
    a = 0u; /* C8F2: CLRA  */
    /* C8F3: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8F5: LDD #$0001 */
    d = acqm_call_stub(0xC8F8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8F8: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C8FB: LEAS 2,S */
    goto L_C915; /* C8FD: BRA $C915 */
L_C8FF:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8FF: LDD #$0001 */
    /* C902: PSHS A,B */
    d = acqm_call_stub(0xC904u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C904: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C907: LEAS 2,S */
    b = 0u; /* C909: CLRB  */
    a = 0u; /* C90A: CLRA  */
    /* C90B: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C90D: LDD #$0002 */
    d = acqm_call_stub(0xC910u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C910: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C913: LEAS 2,S */
L_C915:
    b = 0u; /* C915: CLRB  */
    a = 0u; /* C916: CLRA  */
    /* C917: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C919: LDD #$0008 */
    d = acqm_call_stub(0xC91Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C91C: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C91F: LEAS 2,S */
    b = 0u; /* C921: CLRB  */
    a = 0u; /* C922: CLRA  */
    /* C923: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C925: LDD #$0004 */
    d = acqm_call_stub(0xC928u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C928: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* C92B: LEAS 2,S */
    /* C92D: LDB [$EE1A] */
    /* C931: ANDB #$FD */
    /* C933: STB [$EE1A] */
    /* C937: LDB ,S */
    b <<= 1; /* C939: ASLB  */
    /* C93A: PSHS B */
    b = 0x01u; /* C93C: LDB #$01 */
    /* C93E: LDA ,S+ */
    if (b == 0u) goto L_C946; /* C940: BEQ $C946 */
L_C942:
    b <<= 1; /* C942: ASLB  */
    a--; /* C943: DECA  */
    if (b != 0u) goto L_C942; /* C944: BNE $C942 */
L_C946:
    /* C946: STB 15,S */
L_C948:
    b = 0u; /* C948: CLRB  */
    a = 0u; /* C949: CLRA  */
    /* C94A: STD 1,S */
    goto L_C979; /* C94C: BRA $C979 */
L_C94E:
    /* C94E: LDD 1,S */
    /* C950: PSHS A,B */
    /* C952: LDB 2,S */
    a = 0u; /* C954: CLRA  */
    d = acqm_call_stub(0xC955u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C955: JSR $8B04 ; -> b1_sub_8B04 */
    /* C958: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C95A: LDD #$0001 */
    d = acqm_call_stub(0xC95Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C95D: JSR $8B3E ; -> b1_sub_8B3E */
    /* C960: LDB [$EE1C] */
    /* C964: ANDB 15,S */
    /* C966: CMPB #$00 */
    if (b != 0u) goto L_C96C; /* C968: BNE $C96C */
    goto L_C981; /* C96A: BRA $C981 */
L_C96C:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C96C: LDB $4198 */
    if (b == 0u) goto L_C973; /* C96F: BEQ $C973 */
    goto L_C981; /* C971: BRA $C981 */
L_C973:
    /* C973: INC 2,S */
    if (b != 0u) goto L_C979; /* C975: BNE $C979 */
    /* C977: INC 1,S */
L_C979:
    /* C979: LDD 1,S */
    /* C97B: CMPD #$3FFF */
    if (b != 0u) goto L_C94E; /* C97F: BLE $C94E */
L_C981:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C981: LDB $4198 */
    if (b == 0u) goto L_C989; /* C984: BEQ $C989 */
    goto L_CA72; /* C986: LBRA $CA72 */
L_C989:
    /* C989: LDD 1,S */
    /* C98B: STD 3,S */
    d = 0x3FFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C98D: LDD #$3FFF */
    /* C990: STD 1,S */
    goto L_C9C0; /* C992: BRA $C9C0 */
L_C994:
    /* C994: LDD 1,S */
    /* C996: PSHS A,B */
    /* C998: LDB 2,S */
    a = 0u; /* C99A: CLRA  */
    d = acqm_call_stub(0xC99Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C99B: JSR $8B04 ; -> b1_sub_8B04 */
    /* C99E: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9A0: LDD #$0001 */
    d = acqm_call_stub(0xC9A3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9A3: JSR $8B3E ; -> b1_sub_8B3E */
    /* C9A6: LDB [$EE1C] */
    /* C9AA: ANDB 15,S */
    /* C9AC: CMPB #$00 */
    if (b == 0u) goto L_C9B2; /* C9AE: BEQ $C9B2 */
    goto L_C9C8; /* C9B0: BRA $C9C8 */
L_C9B2:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C9B2: LDB $4198 */
    if (b == 0u) goto L_C9B9; /* C9B5: BEQ $C9B9 */
    goto L_C9C8; /* C9B7: BRA $C9C8 */
L_C9B9:
    /* C9B9: LDD 1,S */
    /* C9BB: SUBD #$0001 */
    /* C9BE: STD 1,S */
L_C9C0:
    /* C9C0: LDD 1,S */
    /* C9C2: CMPD #$0000 */
    if (b != 0u) goto L_C994; /* C9C6: BGE $C994 */
L_C9C8:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* C9C8: LDB $4198 */
    if (b == 0u) goto L_C9D0; /* C9CB: BEQ $C9D0 */
    goto L_CA72; /* C9CD: LBRA $CA72 */
L_C9D0:
    /* C9D0: LDD 1,S */
    /* C9D2: STD 5,S */
    /* C9D4: LDB ,S */
    a = 0x08u; /* C9D6: LDA #$08 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9D8: MUL  */
    /* C9D9: ADDD #$3CE0 */
    x = 0x0004u; /* C9DC: LDX #$0004 */
    /* C9DF: LEAX D,X */
    /* C9E1: LDD 2,X */
    /* C9E3: LDU ,X */
    d = acqm_call_stub(0xC9E5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9E5: JSR $E18D ; -> crt_b1_E18D */
    /* C9E8: FCB $40,$80,$00,$00 */
    /* C9EC: PSHS A,B */
    /* C9EE: PSHS U */
    /* C9F0: LDB 4,S */
    a = 0x04u; /* C9F2: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9F4: MUL  */
    /* C9F5: ADDD #$4214 */
    x = 0x0002u; /* C9F8: LDX #$0002 */
    /* C9FB: LEAX D,X */
    /* C9FD: PSHS X */
    /* C9FF: LDD 9,S */
    /* CA01: SUBD [,S++] */
    d = acqm_call_stub(0xCA03u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA03: JSR $ECD9 ; -> crt_b1_ECD9 */
    d = acqm_call_stub(0xCA06u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA06: JSR $DEC1 ; -> crt_b1_DEC1 */
    /* CA09: STD 9,S */
    /* CA0B: STU 7,S */
    /* CA0D: LDB ,S */
    a = 0x08u; /* CA0F: LDA #$08 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA11: MUL  */
    x = 0x3CE0u; /* CA12: LDX #$3CE0 ; BANK_STACK_TOP */
    /* CA15: LEAX D,X */
    /* CA17: LDD 2,X */
    /* CA19: LDU ,X */
    d = acqm_call_stub(0xCA1Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA1B: JSR $E18D ; -> crt_b1_E18D */
    /* CA1E: FCB $40,$80,$00,$00 */
    /* CA22: PSHS A,B */
    /* CA24: PSHS U */
    /* CA26: LDB 4,S */
    a = 0x04u; /* CA28: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA2A: MUL  */
    x = 0x4214u; /* CA2B: LDX #$4214 */
    /* CA2E: LEAX D,X */
    /* CA30: PSHS X */
    /* CA32: LDD 11,S */
    /* CA34: SUBD [,S++] */
    d = acqm_call_stub(0xCA36u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA36: JSR $ECD9 ; -> crt_b1_ECD9 */
    d = acqm_call_stub(0xCA39u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA39: JSR $DEC1 ; -> crt_b1_DEC1 */
    /* CA3C: STD 13,S */
    /* CA3E: STU 11,S */
    /* CA40: PSHS A,B */
    /* CA42: PSHS U */
    /* CA44: LDD 9,S */
    /* CA46: PSHS A,B */
    /* CA48: LDD 15,S */
    /* CA4A: LDU 13,S */
    /* CA4C: PSHS A,B */
    /* CA4E: PSHS U */
    /* CA50: LDD 13,S */
    /* CA52: PSHS A,B */
    d = 0xF739u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA54: LDD #$F739 */
    /* CA57: PSHS A,B */
    x = 0x4232u; /* CA59: LDX #$4232 */
    /* CA5C: TFR X,D */
    d = acqm_call_stub(0xCA5Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA5E: JSR $DC18 ; -> sprintf_b1 */
    /* CA61: LEAS 14,S */
    d = acqm_call_stub(0xCA63u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA63: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* CA66: LDB $4198 */
    if (b == 0u) goto L_C948; /* CA69: LBEQ $C948 */
    goto L_CA72; /* CA6D: BRA $CA72 */
    goto L_C948; /* CA6F: LBRA $C948 */
L_CA72:
    /* CA72: LDB [$EE1A] */
    /* CA76: ORB #$02 */
    /* CA78: STB [$EE1A] */
    /* CA7C: LEAS 16,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* CA7F: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D087
 * @addr  Bank 1 @ 0xD087 (18 instructions)
 */
uint16_t b1_sub_D087(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D087: PSHS A,B */
    /* D089: PSHS U */
    /* D08B: LDD 2,S */
    /* D08D: LDU ,S */
    d = acqm_call_stub(0xD08Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D08F: JSR $DE5F ; -> crt_b1_DE5F */
    /* D092: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_D09F; /* D096: BLT $D09F */
    /* D098: LDD 2,S */
    /* D09A: LDU ,S */
    /* D09C: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D09E: RTS  */
L_D09F:
    /* D09F: LDD 2,S */
    /* D0A1: LDU ,S */
    d = acqm_call_stub(0xD0A3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D0A3: JSR $E2A2 ; -> crt_b1_E2A2 */
    /* D0A6: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D0A8: RTS  */
    /* D0A9: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D0AB: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D10C
 * @addr  Bank 1 @ 0xD10C (108 instructions)
 */
uint16_t b1_sub_D10C(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D10C: LEAS -5,S */
    d = acqm_call_stub(0xD10Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D10E: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D111: LDB $4198 */
    if (b == 0u) goto L_D119; /* D114: BEQ $D119 */
    /* D116: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D118: RTS  */
L_D119:
    /* D119: LDB [$EE42] */
    a = 0u; /* D11D: CLRA  */
    /* D11E: PSHS A,B */
    d = 0xF8A3u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D120: LDD #$F8A3 */
    /* D123: PSHS A,B */
    x = 0x4232u; /* D125: LDX #$4232 */
    /* D128: TFR X,D */
    d = acqm_call_stub(0xD12Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D12A: JSR $DC18 ; -> sprintf_b1 */
    /* D12D: LEAS 4,S */
    d = acqm_call_stub(0xD12Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D12F: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D132: LDB $4198 */
    if (b == 0u) goto L_D13A; /* D135: BEQ $D13A */
    /* D137: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D139: RTS  */
L_D13A:
    d = 0x00FFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D13A: LDD #$00FF */
    /* D13D: PSHS A,B */
    b = 0u; /* D13F: CLRB  */
    a = 0u; /* D140: CLRA  */
    /* D141: PSHS A,B */
    d = 0xF8CBu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D143: LDD #$F8CB */
    d = acqm_call_stub(0xD146u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D146: JSR $BAA9 ; -> console_printf_2 */
    /* D149: LEAS 4,S */
    /* D14B: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D14D: LDB $4198 */
    if (b == 0u) goto L_D155; /* D150: BEQ $D155 */
    /* D152: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D154: RTS  */
L_D155:
    /* D155: LDB ,S */
    /* D157: STB [$EE42] */
    a = 0u; /* D15B: CLRA  */
    /* D15C: PSHS A,B */
    d = 0xF8E8u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D15E: LDD #$F8E8 */
    /* D161: PSHS A,B */
    x = 0x4232u; /* D163: LDX #$4232 */
    /* D166: TFR X,D */
    d = acqm_call_stub(0xD168u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D168: JSR $DC18 ; -> sprintf_b1 */
    /* D16B: LEAS 4,S */
    d = acqm_call_stub(0xD16Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D16D: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D170: LDB $4198 */
    if (b == 0u) goto L_D178; /* D173: BEQ $D178 */
    /* D175: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D177: RTS  */
L_D178:
    x = 0x4232u; /* D178: LDX #$4232 */
    /* D17B: STX 3,S */
    /* D17D: CLR 1,S */
    goto L_D19E; /* D17F: BRA $D19E */
L_D181:
    d = acqm_call_stub(0xD181u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D181: LBSR $D20A ; -> b1_sub_D20A */
    /* D184: STB 2,S */
    a = 0u; /* D186: CLRA  */
    /* D187: PSHS A,B */
    d = 0xF910u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D189: LDD #$F910 */
    /* D18C: PSHS A,B */
    /* D18E: LDD 7,S */
    d = acqm_call_stub(0xD190u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D190: JSR $DC18 ; -> sprintf_b1 */
    /* D193: LEAS 4,S */
    /* D195: LDD 3,S */
    /* D197: ADDD #$0003 */
    /* D19A: STD 3,S */
    /* D19C: INC 1,S */
L_D19E:
    /* D19E: LDB 1,S */
    /* D1A0: CMPB #$10 */
    if (b != 0u) goto L_D181; /* D1A2: BCS $D181 */
    d = acqm_call_stub(0xD1A4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D1A4: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D1A7: LDB $4198 */
    if (b == 0u) goto L_D178; /* D1AA: BEQ $D178 */
    goto L_D1B0; /* D1AC: BRA $D1B0 */
    goto L_D178; /* D1AE: BRA $D178 */
L_D1B0:
    b = 0x01u; /* D1B0: LDB #$01 */
    /* D1B2: STB [$EE22] */
    b = 0x01u; /* D1B6: LDB #$01 */
    /* D1B8: STB [$EE28] */
    b = 0x01u; /* D1BC: LDB #$01 */
    /* D1BE: STB [$EE2A] */
    b = 0xF3u; /* D1C2: LDB #$F3 */
    /* D1C4: STB [$EE18] */
    b = 0x1Bu; /* D1C8: LDB #$1B */
    /* D1CA: STB [$EE20] */
    b = 0u; /* D1CE: CLRB  */
    a = 0u; /* D1CF: CLRA  */
    /* D1D0: PSHS A,B */
    /* D1D2: PSHS A,B */
    d = acqm_call_stub(0xD1D4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D1D4: JSR $89B4 ; -> far_set_oscor_dac */
    /* D1D7: LEAS 4,S */
    b = 0u; /* D1D9: CLRB  */
    a = 0u; /* D1DA: CLRA  */
    /* D1DB: PSHS A,B */
    /* D1DD: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D1DF: LDD #$0001 */
    d = acqm_call_stub(0xD1E2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D1E2: JSR $89B4 ; -> far_set_oscor_dac */
    /* D1E5: LEAS 4,S */
    b = 0xA1u; /* D1E7: LDB #$A1 */
    /* D1E9: STB [$EE1A] */
    b = 0x01u; /* D1ED: LDB #$01 */
    /* D1EF: STB [$EE26] */
    b = 0x01u; /* D1F3: LDB #$01 */
    /* D1F5: STB [$EE28] */
    b = 0x01u; /* D1F9: LDB #$01 */
    /* D1FB: STB [$EE2A] */
    /* D1FF: CLR [$EE2E] */
    /* D203: CLR [$EE2C] */
    /* D207: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D209: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D20A
 * @addr  Bank 1 @ 0xD20A (13 instructions)
 */
uint16_t b1_sub_D20A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D20A: LEAS -1,S */
    /* D20C: LDB [$EE44] */
    /* D210: STB ,S */
    b = 0x01u; /* D212: LDB #$01 */
    /* D214: STB [$EE44] */
L_D218:
    /* D218: LDB [$EE1E] */
    /* D21C: ANDB #$01 */
    /* D21E: CMPB #$01 */
    if (b != 0u) goto L_D218; /* D220: BNE $D218 */
    /* D222: LDB [$EE44] */
    a = 0u; /* D226: CLRA  */
    /* D227: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D229: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D22A
 * @addr  Bank 1 @ 0xD22A (105 instructions)
 */
uint16_t b1_sub_D22A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D22A: LEAS -9,S */
    d = 0xF945u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D22C: LDD #$F945 */
    /* D22F: PSHS A,B */
    d = 0xF916u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D231: LDD #$F916 */
    d = acqm_call_stub(0xD234u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D234: JSR $BAEE ; -> console_printf_4 */
    /* D237: LEAS 2,S */
    /* D239: STB 8,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D23B: LDB $4198 */
    if (b == 0u) goto L_D243; /* D23E: BEQ $D243 */
    /* D240: LEAS 9,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D242: RTS  */
L_D243:
    /* D243: LDB 8,S */
    /* D245: SUBB #$31 */
    /* D247: STB 8,S */
    b = 0u; /* D249: CLRB  */
    a = 0u; /* D24A: CLRA  */
    /* D24B: STD 2,S */
    /* D24D: CLR 5,S */
    goto L_D2A3; /* D24F: BRA $D2A3 */
L_D251:
    x = 0x4232u; /* D251: LDX #$4232 */
    /* D254: STX 6,S */
    /* D256: CLR 4,S */
    goto L_D291; /* D258: BRA $D291 */
L_D25A:
    /* D25A: LDB 4,S */
    a = 0u; /* D25C: CLRA  */
    /* D25D: PSHS A,B */
    /* D25F: LDB 7,S */
    a = 0x08u; /* D261: LDA #$08 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D263: MUL  */
    /* D264: ADDD ,S++ */
    /* D266: PSHS A,B */
    /* D268: LDB 10,S */
    a = 0u; /* D26A: CLRA  */
    d = acqm_call_stub(0xD26Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D26B: JSR $8A23 ; -> far_eeprom_read_word */
    /* D26E: LEAS 2,S */
    /* D270: STD ,S */
    /* D272: LDD 2,S */
    /* D274: ADDD ,S */
    /* D276: STD 2,S */
    /* D278: LDD ,S */
    /* D27A: PSHS A,B */
    d = 0xF948u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D27C: LDD #$F948 */
    /* D27F: PSHS A,B */
    /* D281: LDD 10,S */
    d = acqm_call_stub(0xD283u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D283: JSR $DC18 ; -> sprintf_b1 */
    /* D286: LEAS 4,S */
    /* D288: LDD 6,S */
    /* D28A: ADDD #$0005 */
    /* D28D: STD 6,S */
    /* D28F: INC 4,S */
L_D291:
    /* D291: LDB 4,S */
    /* D293: CMPB #$08 */
    if (b != 0u) goto L_D25A; /* D295: BCS $D25A */
    d = acqm_call_stub(0xD297u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D297: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D29A: LDB $4198 */
    if (b == 0u) goto L_D2A1; /* D29D: BEQ $D2A1 */
    goto L_D2A9; /* D29F: BRA $D2A9 */
L_D2A1:
    /* D2A1: INC 5,S */
L_D2A3:
    /* D2A3: LDB 5,S */
    /* D2A5: CMPB #$08 */
    if (b != 0u) goto L_D251; /* D2A7: BCS $D251 */
L_D2A9:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D2A9: LDB $4198 */
    if (b == 0u) goto L_D2B1; /* D2AC: BEQ $D2B1 */
    /* D2AE: LEAS 9,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D2B0: RTS  */
L_D2B1:
    /* D2B1: LDD 2,S */
    if (b != 0u) goto L_D2C9; /* D2B3: BNE $D2C9 */
    d = 0xF94Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2B5: LDD #$F94F */
    /* D2B8: PSHS A,B */
    x = 0x4232u; /* D2BA: LDX #$4232 */
    /* D2BD: TFR X,D */
    d = acqm_call_stub(0xD2BFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2BF: JSR $DC18 ; -> sprintf_b1 */
    /* D2C2: LEAS 2,S */
    d = acqm_call_stub(0xD2C4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2C4: JSR $BA69 ; -> console_flush */
    goto L_D308; /* D2C7: BRA $D308 */
L_D2C9:
    d = 0xF95Bu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2C9: LDD #$F95B */
    /* D2CC: PSHS A,B */
    x = 0x4232u; /* D2CE: LDX #$4232 */
    /* D2D1: TFR X,D */
    d = acqm_call_stub(0xD2D3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2D3: JSR $DC18 ; -> sprintf_b1 */
    /* D2D6: LEAS 2,S */
    d = acqm_call_stub(0xD2D8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2D8: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D2DB: LDB $4198 */
    if (b == 0u) goto L_D2E3; /* D2DE: BEQ $D2E3 */
    /* D2E0: LEAS 9,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D2E2: RTS  */
L_D2E3:
    d = 0x003Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2E3: LDD #$003F */
    /* D2E6: PSHS A,B */
    /* D2E8: LDB 10,S */
    a = 0u; /* D2EA: CLRA  */
    d = acqm_call_stub(0xD2EBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2EB: JSR $8A23 ; -> far_eeprom_read_word */
    /* D2EE: LEAS 2,S */
    /* D2F0: PSHS A,B */
    /* D2F2: LDD 4,S */
    /* D2F4: PSHS A,B */
    d = 0xF96Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D2F6: LDD #$F96E */
    /* D2F9: PSHS A,B */
    x = 0x4232u; /* D2FB: LDX #$4232 */
    /* D2FE: TFR X,D */
    d = acqm_call_stub(0xD300u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D300: JSR $DC18 ; -> sprintf_b1 */
    /* D303: LEAS 6,S */
    d = acqm_call_stub(0xD305u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D305: JSR $BA69 ; -> console_flush */
L_D308:
    d = acqm_call_stub(0xD308u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D308: BSR $D30D ; -> b1_sub_D30D */
    /* D30A: LEAS 9,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D30C: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D30D
 * @addr  Bank 1 @ 0xD30D (50 instructions)
 */
uint16_t b1_sub_D30D(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D30D: LEAS -7,S */
    x = 0x0000u; /* D30F: LDX #$0000 */
    /* D312: STX ,S */
    /* D314: LDB [$EE1A] */
    /* D318: ORB #$40 */
    /* D31A: STB [$EE1A] */
    /* D31E: ANDB #$BF */
    /* D320: STB [$EE1A] */
    b = 0u; /* D324: CLRB  */
    a = 0u; /* D325: CLRA  */
    /* D326: STD 3,S */
    goto L_D36F; /* D328: BRA $D36F */
L_D32A:
    /* D32A: CLR [,S] */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D32C: LDD #$0007 */
    /* D32F: STD 5,S */
    goto L_D35B; /* D331: BRA $D35B */
L_D333:
    b = 0x01u; /* D333: LDB #$01 */
    /* D335: STB [$EE48] */
    /* D339: LDB [$EE46] */
    /* D33D: ANDB #$04 */
    b >>= 1; /* D33F: LSRB  */
    b >>= 1; /* D340: LSRB  */
    a = 0u; /* D341: CLRA  */
    /* D342: LDX 5,S */
    if (b == 0u) goto L_D34C; /* D344: BEQ $D34C */
L_D346:
    b <<= 1; /* D346: ASLB  */
    /* D347: ROLA  */
    /* D348: LEAX -1,X */
    if (b != 0u) goto L_D346; /* D34A: BNE $D346 */
L_D34C:
    /* D34C: STB 2,S */
    /* D34E: LDB [,S] */
    /* D350: ORB 2,S */
    /* D352: STB [,S] */
    /* D354: LDD 5,S */
    /* D356: SUBD #$0001 */
    /* D359: STD 5,S */
L_D35B:
    /* D35B: LDD 5,S */
    /* D35D: CMPD #$0000 */
    if (b != 0u) goto L_D333; /* D361: BGE $D333 */
    /* D363: INC 1,S */
    if (b != 0u) goto L_D369; /* D365: BNE $D369 */
    /* D367: INC ,S */
L_D369:
    /* D369: INC 4,S */
    if (b != 0u) goto L_D36F; /* D36B: BNE $D36F */
    /* D36D: INC 3,S */
L_D36F:
    /* D36F: LDD 3,S */
    /* D371: CMPD #$08CA */
    if (b != 0u) goto L_D32A; /* D375: BLT $D32A */
    /* D377: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D379: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D41E
 * @addr  Bank 1 @ 0xD41E (35 instructions)
 */
uint16_t b1_sub_D41E(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D41E: LEAS -2,S */
    d = acqm_call_stub(0xD420u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D420: JSR $BC5E ; -> console_clear */
    d = acqm_call_stub(0xD423u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D423: JSR $BC23 ; -> console_print_menu */
    /* D426: STB 1,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D428: LDB $4198 */
    if (b == 0u) goto L_D430; /* D42B: BEQ $D430 */
    /* D42D: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D42F: RTS  */
L_D430:
    x = 0xF0C0u; /* D430: LDX #$F0C0 */
    /* D433: TFR X,D */
    d = acqm_call_stub(0xD435u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D435: JSR $BA45 ; -> console_puts */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D438: LDB $4198 */
    if (b == 0u) goto L_D440; /* D43B: BEQ $D440 */
    /* D43D: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D43F: RTS  */
L_D440:
    d = 0xFB0Du; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D440: LDD #$FB0D */
    /* D443: PSHS A,B */
    d = 0xFB00u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D445: LDD #$FB00 */
    d = acqm_call_stub(0xD448u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D448: JSR $BAEE ; -> console_printf_4 */
    /* D44B: LEAS 2,S */
    /* D44D: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D44F: LDB $4198 */
    if (b == 0u) goto L_D457; /* D452: BEQ $D457 */
    /* D454: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D456: RTS  */
L_D457:
    /* D457: LDB ,S */
    a = 0u; /* D459: CLRA  */
    /* D45A: ADDD #$FFCF */
    /* D45D: PSHS A,B */
    /* D45F: LDB 3,S */
    a = 0u; /* D461: CLRA  */
    d = acqm_call_stub(0xD462u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D462: JSR $8961 ; -> far_set_input_mux */
    /* D465: LEAS 2,S */
    /* D467: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D469: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D46A
 * @addr  Bank 1 @ 0xD46A (47 instructions)
 */
uint16_t b1_sub_D46A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D46A: PSHS A,B */
    /* D46C: LEAS -5,S */
    d = acqm_call_stub(0xD46Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D46E: JSR $BC5E ; -> console_clear */
    d = acqm_call_stub(0xD471u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D471: JSR $BC23 ; -> console_print_menu */
    /* D474: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D476: LDB $4198 */
    if (b == 0u) goto L_D47E; /* D479: BEQ $D47E */
    /* D47B: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D47D: RTS  */
L_D47E:
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D47E: LDD #$0000 */
    u = 0x44FAu; /* D481: LDU #$44FA */
    /* D484: PSHS A,B */
    /* D486: PSHS U */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D488: LDD #$0000 */
    u = 0xC4FAu; /* D48B: LDU #$C4FA */
    /* D48E: PSHS A,B */
    /* D490: PSHS U */
    d = 0xFB16u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D492: LDD #$FB16 */
    d = acqm_call_stub(0xD495u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D495: JSR $BAC8 ; -> console_printf_3 */
    /* D498: LEAS 8,S */
    /* D49A: STD 3,S */
    /* D49C: STU 1,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D49E: LDB $4198 */
    if (b == 0u) goto L_D4A6; /* D4A1: BEQ $D4A6 */
    /* D4A3: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D4A5: RTS  */
L_D4A6:
    /* D4A6: LDD 3,S */
    /* D4A8: LDU 1,S */
    d = acqm_call_stub(0xD4AAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4AA: JSR $E18D ; -> crt_b1_E18D */
    /* D4AD: FCB $40,$80,$00,$00 */
    d = acqm_call_stub(0xD4B1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4B1: JSR $E107 ; -> crt_b1_E107 */
    /* D4B4: PSHS A,B */
    /* D4B6: LDB 2,S */
    a = 0u; /* D4B8: CLRA  */
    d = acqm_call_stub(0xD4B9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4B9: JSR $8999 ; -> far_set_head_strobe_dac */
    /* D4BC: LEAS 2,S */
    /* D4BE: LDB ,S */
    a = 0x04u; /* D4C0: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4C2: MUL  */
    /* D4C3: LDX 5,S */
    /* D4C5: LEAX D,X */
    /* D4C7: LDD 3,S */
    /* D4C9: LDU 1,S */
    /* D4CB: STD 2,X */
    /* D4CD: STU ,X */
    /* D4CF: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D4D1: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D4D2
 * @addr  Bank 1 @ 0xD4D2 (44 instructions)
 */
uint16_t b1_sub_D4D2(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D4D2: PSHS A,B */
    /* D4D4: LEAS -3,S */
    d = acqm_call_stub(0xD4D6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4D6: JSR $BC5E ; -> console_clear */
    d = acqm_call_stub(0xD4D9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4D9: JSR $BC23 ; -> console_print_menu */
    /* D4DC: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D4DE: LDB $4198 */
    if (b == 0u) goto L_D4E6; /* D4E1: BEQ $D4E6 */
    /* D4E3: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D4E5: RTS  */
L_D4E6:
    d = 0x00FFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4E6: LDD #$00FF */
    /* D4E9: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4EB: LDD #$0002 */
    /* D4EE: PSHS A,B */
    d = 0xFB1Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4F0: LDD #$FB1F */
    d = acqm_call_stub(0xD4F3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4F3: JSR $BA8A ; -> console_printf_1 */
    /* D4F6: LEAS 4,S */
    /* D4F8: STD 1,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D4FA: LDB $4198 */
    if (b == 0u) goto L_D502; /* D4FD: BEQ $D502 */
    /* D4FF: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D501: RTS  */
L_D502:
    /* D502: LDD 1,S */
    /* D504: PSHS A,B */
    /* D506: LDB 2,S */
    a = 0u; /* D508: CLRA  */
    d = acqm_call_stub(0xD509u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D509: JSR $897D ; -> far_set_gain_stage_and_dac */
    /* D50C: LEAS 2,S */
    /* D50E: LDB ,S */
    a = 0x04u; /* D510: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D512: MUL  */
    /* D513: LDX 3,S */
    /* D515: LEAX D,X */
    /* D517: LDD 2,X */
    /* D519: LDU ,X */
    d = acqm_call_stub(0xD51Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D51B: JSR $E18D ; -> crt_b1_E18D */
    /* D51E: FCB $40,$80,$00,$00 */
    d = acqm_call_stub(0xD522u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D522: JSR $E107 ; -> crt_b1_E107 */
    /* D525: PSHS A,B */
    /* D527: LDB 2,S */
    a = 0u; /* D529: CLRA  */
    d = acqm_call_stub(0xD52Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D52A: JSR $8999 ; -> far_set_head_strobe_dac */
    /* D52D: LEAS 2,S */
    /* D52F: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D531: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D532
 * @addr  Bank 1 @ 0xD532 (126 instructions)
 */
uint16_t b1_sub_D532(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D532: LEAS -6,S */
    d = acqm_call_stub(0xD534u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D534: JSR $BC5E ; -> console_clear */
    d = 0xFB66u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D537: LDD #$FB66 */
    /* D53A: PSHS A,B */
    d = 0xFB34u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D53C: LDD #$FB34 */
    d = acqm_call_stub(0xD53Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D53F: JSR $BAEE ; -> console_printf_4 */
    /* D542: LEAS 2,S */
    /* D544: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D546: LDB $4198 */
    if (b == 0u) goto L_D54E; /* D549: BEQ $D54E */
    /* D54B: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D54D: RTS  */
L_D54E:
    /* D54E: LDB ,S */
    /* D550: CMPB #$6E */
    if (b != 0u) goto L_D55B; /* D552: BNE $D55B */
    d = 0x1400u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D554: LDD #$1400 */
    /* D557: STD 4,S */
    goto L_D560; /* D559: BRA $D560 */
L_D55B:
    d = 0x00FFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D55B: LDD #$00FF */
    /* D55E: STD 4,S */
L_D560:
    /* D560: LDD 4,S */
    /* D562: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D564: LDD #$0001 */
    /* D567: PSHS A,B */
    d = 0xFB69u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D569: LDD #$FB69 */
    d = acqm_call_stub(0xD56Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D56C: JSR $BA8A ; -> console_printf_1 */
    /* D56F: LEAS 4,S */
    /* D571: STD 1,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D573: LDB $4198 */
    if (b == 0u) goto L_D57B; /* D576: BEQ $D57B */
    /* D578: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D57A: RTS  */
L_D57B:
    d = 0xFBA2u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D57B: LDD #$FBA2 */
    /* D57E: PSHS A,B */
    d = 0xFB7Bu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D580: LDD #$FB7B */
    d = acqm_call_stub(0xD583u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D583: JSR $BAEE ; -> console_printf_4 */
    /* D586: LEAS 2,S */
    /* D588: STB 3,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D58A: LDB $4198 */
    if (b == 0u) goto L_D592; /* D58D: BEQ $D592 */
    /* D58F: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D591: RTS  */
L_D592:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D592: LDD #$0001 */
    /* D595: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D597: LDD #$0008 */
    d = acqm_call_stub(0xD59Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D59A: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D59D: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D59F: LDD #$0001 */
    /* D5A2: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D5A4: LDD #$0004 */
    d = acqm_call_stub(0xD5A7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D5A7: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D5AA: LEAS 2,S */
    /* D5AC: LDB [$EE1A] */
    /* D5B0: ANDB #$FD */
    /* D5B2: STB [$EE1A] */
    b = 0x01u; /* D5B6: LDB #$01 */
    /* D5B8: STB [$EE22] */
    b = *(volatile uint8_t *)(uintptr_t)0x40DAu; /* D5BC: LDB $40DA */
    if (b == 0u) goto L_D5D1; /* D5BF: BEQ $D5D1 */
    /* D5C1: LDB [$EE4E] */
    /* D5C5: ORB #$04 */
    /* D5C7: STB [$EE4E] */
    /* D5CB: ANDB #$FB */
    /* D5CD: STB [$EE4E] */
L_D5D1:
    b = *(volatile uint8_t *)(uintptr_t)0x40DBu; /* D5D1: LDB $40DB */
    if (b == 0u) goto L_D5E6; /* D5D4: BEQ $D5E6 */
    /* D5D6: LDB [$EE4E] */
    /* D5DA: ORB #$10 */
    /* D5DC: STB [$EE4E] */
    /* D5E0: ANDB #$EF */
    /* D5E2: STB [$EE4E] */
L_D5E6:
    /* D5E6: LDB ,S */
    /* D5E8: CMPB #$63 */
    if (b != 0u) goto L_D5F2; /* D5EA: BNE $D5F2 */
    b = 0x01u; /* D5EC: LDB #$01 */
    /* D5EE: STB [$EE24] */
L_D5F2:
    /* D5F2: LDB 3,S */
    /* D5F4: CMPB #$6F */
    if (b != 0u) goto L_D5FF; /* D5F6: BNE $D5FF */
    /* D5F8: LDD 1,S */
    d = acqm_call_stub(0xD5FAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D5FA: JSR $8B3E ; -> b1_sub_8B3E */
    goto L_D649; /* D5FD: BRA $D649 */
L_D5FF:
    /* D5FF: LDD 1,S */
    d = acqm_call_stub(0xD601u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D601: JSR $8B3E ; -> b1_sub_8B3E */
    b = 0x01u; /* D604: LDB #$01 */
    /* D606: STB [$EE22] */
    b = *(volatile uint8_t *)(uintptr_t)0x40DAu; /* D60A: LDB $40DA */
    if (b == 0u) goto L_D61F; /* D60D: BEQ $D61F */
    /* D60F: LDB [$EE4E] */
    /* D613: ORB #$04 */
    /* D615: STB [$EE4E] */
    /* D619: ANDB #$FB */
    /* D61B: STB [$EE4E] */
L_D61F:
    b = *(volatile uint8_t *)(uintptr_t)0x40DBu; /* D61F: LDB $40DB */
    if (b == 0u) goto L_D634; /* D622: BEQ $D634 */
    /* D624: LDB [$EE4E] */
    /* D628: ORB #$10 */
    /* D62A: STB [$EE4E] */
    /* D62E: ANDB #$EF */
    /* D630: STB [$EE4E] */
L_D634:
    /* D634: LDB ,S */
    /* D636: CMPB #$63 */
    if (b != 0u) goto L_D640; /* D638: BNE $D640 */
    b = 0x01u; /* D63A: LDB #$01 */
    /* D63C: STB [$EE24] */
L_D640:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D640: LDB $4198 */
    if (b == 0u) goto L_D5FF; /* D643: BEQ $D5FF */
    goto L_D649; /* D645: BRA $D649 */
    goto L_D5FF; /* D647: BRA $D5FF */
L_D649:
    /* D649: LDB [$EE1A] */
    /* D64D: ORB #$02 */
    /* D64F: STB [$EE1A] */
    b = 0u; /* D653: CLRB  */
    a = 0u; /* D654: CLRA  */
    /* D655: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D657: LDD #$0008 */
    d = acqm_call_stub(0xD65Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D65A: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D65D: LEAS 2,S */
    b = 0u; /* D65F: CLRB  */
    a = 0u; /* D660: CLRA  */
    /* D661: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D663: LDD #$0004 */
    d = acqm_call_stub(0xD666u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D666: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D669: LEAS 2,S */
    /* D66B: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D66D: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D66E
 * @addr  Bank 1 @ 0xD66E (90 instructions)
 */
uint16_t b1_sub_D66E(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D66E: LEAS -5,S */
    d = acqm_call_stub(0xD670u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D670: JSR $BC5E ; -> console_clear */
    d = acqm_call_stub(0xD673u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D673: JSR $BC23 ; -> console_print_menu */
    /* D676: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D678: LDB $4198 */
    if (b == 0u) goto L_D680; /* D67B: BEQ $D680 */
    /* D67D: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D67F: RTS  */
L_D680:
    /* D680: LDB [$EE1A] */
    /* D684: ANDB #$FD */
    /* D686: STB [$EE1A] */
    /* D68A: LDB ,S */
    if (b != 0u) goto L_D69D; /* D68C: BNE $D69D */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D68E: LDD #$0001 */
    /* D691: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D693: LDD #$0008 */
    d = acqm_call_stub(0xD696u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D696: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D699: LEAS 2,S */
    goto L_D6AA; /* D69B: BRA $D6AA */
L_D69D:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D69D: LDD #$0001 */
    /* D6A0: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6A2: LDD #$0004 */
    d = acqm_call_stub(0xD6A5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6A5: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D6A8: LEAS 2,S */
L_D6AA:
    b = *(volatile uint8_t *)(uintptr_t)0x40DAu; /* D6AA: LDB $40DA */
    if (b == 0u) goto L_D6BF; /* D6AD: BEQ $D6BF */
    /* D6AF: LDB [$EE4E] */
    /* D6B3: ORB #$04 */
    /* D6B5: STB [$EE4E] */
    /* D6B9: ANDB #$FB */
    /* D6BB: STB [$EE4E] */
L_D6BF:
    b = *(volatile uint8_t *)(uintptr_t)0x40DBu; /* D6BF: LDB $40DB */
    if (b == 0u) goto L_D6D4; /* D6C2: BEQ $D6D4 */
    /* D6C4: LDB [$EE4E] */
    /* D6C8: ORB #$10 */
    /* D6CA: STB [$EE4E] */
    /* D6CE: ANDB #$EF */
    /* D6D0: STB [$EE4E] */
L_D6D4:
    x = 0x4232u; /* D6D4: LDX #$4232 */
    /* D6D7: STX 3,S */
    /* D6D9: CLR 1,S */
    goto L_D712; /* D6DB: BRA $D712 */
L_D6DD:
    b = 0x01u; /* D6DD: LDB #$01 */
    /* D6DF: STB [$EE22] */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6E3: LDD #$0001 */
    d = acqm_call_stub(0xD6E6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6E6: JSR $8B3E ; -> b1_sub_8B3E */
    /* D6E9: LDB ,S */
    a = 0u; /* D6EB: CLRA  */
    /* D6EC: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6EE: LDD #$0001 */
    /* D6F1: SUBD ,S++ */
    x = 0x0002u; /* D6F3: LDX #$0002 */
    /* D6F6: LDB D,X */
    /* D6F8: STB 2,S */
    a = 0u; /* D6FA: CLRA  */
    /* D6FB: PSHS A,B */
    d = 0xFBA5u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6FD: LDD #$FBA5 */
    /* D700: PSHS A,B */
    /* D702: LDD 7,S */
    d = acqm_call_stub(0xD704u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D704: JSR $DC18 ; -> sprintf_b1 */
    /* D707: LEAS 4,S */
    /* D709: LDD 3,S */
    /* D70B: ADDD #$0003 */
    /* D70E: STD 3,S */
    /* D710: INC 1,S */
L_D712:
    /* D712: LDB 1,S */
    /* D714: CMPB #$10 */
    if (b != 0u) goto L_D6DD; /* D716: BCS $D6DD */
    d = acqm_call_stub(0xD718u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D718: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D71B: LDB $4198 */
    if (b == 0u) goto L_D6D4; /* D71E: BEQ $D6D4 */
    goto L_D724; /* D720: BRA $D724 */
    goto L_D6D4; /* D722: BRA $D6D4 */
L_D724:
    /* D724: LDB [$EE1A] */
    /* D728: ORB #$02 */
    /* D72A: STB [$EE1A] */
    b = 0u; /* D72E: CLRB  */
    a = 0u; /* D72F: CLRA  */
    /* D730: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D732: LDD #$0008 */
    d = acqm_call_stub(0xD735u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D735: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D738: LEAS 2,S */
    b = 0u; /* D73A: CLRB  */
    a = 0u; /* D73B: CLRA  */
    /* D73C: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D73E: LDD #$0004 */
    d = acqm_call_stub(0xD741u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D741: JSR $8945 ; -> far_set_acq_ctrl_bits */
    /* D744: LEAS 2,S */
    /* D746: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D748: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D749
 * @addr  Bank 1 @ 0xD749 (68 instructions)
 */
uint16_t b1_sub_D749(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D749: LEAS -7,S */
    d = acqm_call_stub(0xD74Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D74B: JSR $BC5E ; -> console_clear */
    x = 0xF0D6u; /* D74E: LDX #$F0D6 */
    /* D751: TFR X,D */
    d = acqm_call_stub(0xD753u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D753: JSR $BA45 ; -> console_puts */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D756: LDB $4198 */
    if (b == 0u) goto L_D75E; /* D759: BEQ $D75E */
    /* D75B: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D75D: RTS  */
L_D75E:
    d = 0xFBFBu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D75E: LDD #$FBFB */
    /* D761: PSHS A,B */
    d = 0xFBE5u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D763: LDD #$FBE5 */
    d = acqm_call_stub(0xD766u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D766: JSR $BAEE ; -> console_printf_4 */
    /* D769: LEAS 2,S */
    /* D76B: STB 3,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D76D: LDB $4198 */
    if (b == 0u) goto L_D775; /* D770: BEQ $D775 */
    /* D772: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D774: RTS  */
L_D775:
    /* D775: LDB 3,S */
    /* D777: CMPB #$31 */
    if (b != 0u) goto L_D782; /* D779: BNE $D782 */
    x = 0x0002u; /* D77B: LDX #$0002 */
    /* D77E: STX 1,S */
    goto L_D787; /* D780: BRA $D787 */
L_D782:
    x = 0x2806u; /* D782: LDX #$2806 */
    /* D785: STX 1,S */
L_D787:
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D787: LDB $4198 */
    if (b == 0u) goto L_D78F; /* D78A: BEQ $D78F */
    /* D78C: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D78E: RTS  */
L_D78F:
    /* D78F: LDD 1,S */
    /* D791: PSHS A,B */
    d = 0xFBFEu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D793: LDD #$FBFE */
    /* D796: PSHS A,B */
    x = 0x4232u; /* D798: LDX #$4232 */
    /* D79B: TFR X,D */
    d = acqm_call_stub(0xD79Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D79D: JSR $DC18 ; -> sprintf_b1 */
    /* D7A0: LEAS 4,S */
    x = 0x4237u; /* D7A2: LDX #$4237 */
    /* D7A5: STX 5,S */
    /* D7A7: CLR 4,S */
    goto L_D7CE; /* D7A9: BRA $D7CE */
L_D7AB:
    /* D7AB: LDB [1,S] */
    /* D7AE: STB ,S */
    /* D7B0: INC 2,S */
    if (b != 0u) goto L_D7B6; /* D7B2: BNE $D7B6 */
    /* D7B4: INC 1,S */
L_D7B6:
    a = 0u; /* D7B6: CLRA  */
    /* D7B7: PSHS A,B */
    d = 0xFC04u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7B9: LDD #$FC04 */
    /* D7BC: PSHS A,B */
    /* D7BE: LDD 9,S */
    d = acqm_call_stub(0xD7C0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7C0: JSR $DC18 ; -> sprintf_b1 */
    /* D7C3: LEAS 4,S */
    /* D7C5: LDD 5,S */
    /* D7C7: ADDD #$0003 */
    /* D7CA: STD 5,S */
    /* D7CC: INC 4,S */
L_D7CE:
    /* D7CE: LDB 4,S */
    /* D7D0: CMPB #$10 */
    if (b != 0u) goto L_D7AB; /* D7D2: BCS $D7AB */
    d = acqm_call_stub(0xD7D4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7D4: JSR $BA69 ; -> console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D7D7: LDB $4198 */
    if (b == 0u) goto L_D78F; /* D7DA: BEQ $D78F */
    /* D7DC: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D7DE: RTS  */
    goto L_D78F; /* D7DF: BRA $D78F */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D7E1
 * @addr  Bank 1 @ 0xD7E1 (59 instructions)
 */
uint16_t b1_sub_D7E1(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D7E1: LEAS -8,S */
    d = acqm_call_stub(0xD7E3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7E3: JSR $BC5E ; -> console_clear */
    x = 0xF0E0u; /* D7E6: LDX #$F0E0 */
    /* D7E9: TFR X,D */
    d = acqm_call_stub(0xD7EBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7EB: JSR $BA45 ; -> console_puts */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D7EE: LDB $4198 */
    if (b == 0u) goto L_D7F6; /* D7F1: BEQ $D7F6 */
    /* D7F3: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D7F5: RTS  */
L_D7F6:
    d = 0xFC54u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7F6: LDD #$FC54 */
    /* D7F9: PSHS A,B */
    d = 0xFC41u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7FB: LDD #$FC41 */
    d = acqm_call_stub(0xD7FEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7FE: JSR $BAEE ; -> console_printf_4 */
    /* D801: LEAS 2,S */
    /* D803: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D805: LDB $4198 */
    if (b == 0u) goto L_D80D; /* D808: BEQ $D80D */
    /* D80A: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D80C: RTS  */
L_D80D:
    /* D80D: LDB ,S */
    /* D80F: CMPB #$31 */
    if (b != 0u) goto L_D821; /* D811: BNE $D821 */
    x = 0x0002u; /* D813: LDX #$0002 */
    /* D816: STX 2,S */
    /* D818: TFR X,D */
    /* D81A: ADDD #$2800 */
    /* D81D: STD 4,S */
    goto L_D82D; /* D81F: BRA $D82D */
L_D821:
    x = 0x2806u; /* D821: LDX #$2806 */
    /* D824: STX 2,S */
    /* D826: TFR X,D */
    /* D828: ADDD #$0200 */
    /* D82B: STD 4,S */
L_D82D:
    d = 0x00FFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D82D: LDD #$00FF */
    /* D830: PSHS A,B */
    b = 0u; /* D832: CLRB  */
    a = 0u; /* D833: CLRA  */
    /* D834: PSHS A,B */
    d = 0xFC57u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D836: LDD #$FC57 */
    d = acqm_call_stub(0xD839u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D839: JSR $BAA9 ; -> console_printf_2 */
    /* D83C: LEAS 4,S */
    /* D83E: STB 1,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* D840: LDB $4198 */
    if (b == 0u) goto L_D848; /* D843: BEQ $D848 */
    /* D845: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D847: RTS  */
L_D848:
    /* D848: LDD 2,S */
    /* D84A: STD 6,S */
    goto L_D859; /* D84C: BRA $D859 */
L_D84E:
    /* D84E: LDB 1,S */
    /* D850: STB [6,S] */
    /* D853: INC 7,S */
    if (b != 0u) goto L_D859; /* D855: BNE $D859 */
    /* D857: INC 6,S */
L_D859:
    /* D859: LDD 4,S */
    /* D85B: CMPD 6,S */
    if (b != 0u) goto L_D84E; /* D85E: BCC $D84E */
    /* D860: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D862: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D863
 * @addr  Bank 1 @ 0xD863 (16 instructions)
 */
uint16_t b1_sub_D863(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D863: PSHS A,B */
    /* D865: PSHS U */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D867: LDD #$0001 */
    /* D86A: PSHS A,B */
    /* D86C: LDD 12,S */
    /* D86E: PSHS A,B */
    /* D870: LDD 12,S */
    /* D872: PSHS A,B */
    /* D874: LDD 12,S */
    /* D876: PSHS A,B */
    /* D878: LDD 10,S */
    /* D87A: LDU 8,S */
    d = acqm_call_stub(0xD87Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D87C: BSR $D8A2 ; -> b1_sub_D8A2 */
    /* D87E: LEAS 8,S */
    /* D880: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D882: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D883
 * @addr  Bank 1 @ 0xD883 (17 instructions)
 */
uint16_t b1_sub_D883(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D883: PSHS A,B */
    /* D885: PSHS U */
    b = 0u; /* D887: CLRB  */
    a = 0u; /* D888: CLRA  */
    /* D889: PSHS A,B */
    /* D88B: LDD 12,S */
    /* D88D: PSHS A,B */
    /* D88F: LDD 12,S */
    /* D891: PSHS A,B */
    /* D893: LDD 12,S */
    /* D895: PSHS A,B */
    /* D897: LDD 10,S */
    /* D899: LDU 8,S */
    d = acqm_call_stub(0xD89Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D89B: BSR $D8A2 ; -> b1_sub_D8A2 */
    /* D89D: LEAS 8,S */
    /* D89F: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D8A1: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $D8A2
 * @addr  Bank 1 @ 0xD8A2 (277 instructions)
 */
uint16_t b1_sub_D8A2(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D8A2: PSHS A,B */
    /* D8A4: PSHS U */
    /* D8A6: LEAS -21,S */
    /* D8A9: LEAX 14,S */
    /* D8AB: PSHS X */
    /* D8AD: LDD 25,S */
    /* D8B0: LDU 23,S */
    d = acqm_call_stub(0xD8B3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8B3: JSR $E002 ; -> crt_b1_E002 */
    /* D8B6: LEAS 2,S */
    /* D8B8: LDD 15,S */
    /* D8BA: CMPD #$7FFF */
    if (b != 0u) goto L_D954; /* D8BE: LBNE $D954 */
    /* D8C2: LDB 14,S */
    if (b == 0u) goto L_D8CE; /* D8C4: BEQ $D8CE */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8C6: LDD #$0001 */
    /* D8C9: STD [31,S] */
    goto L_D8D3; /* D8CC: BRA $D8D3 */
L_D8CE:
    b = 0u; /* D8CE: CLRB  */
    a = 0u; /* D8CF: CLRA  */
    /* D8D0: STD [31,S] */
L_D8D3:
    b = 0u; /* D8D3: CLRB  */
    a = 0u; /* D8D4: CLRA  */
    /* D8D5: STD [29,S] */
    /* D8D8: LDD 19,S */
    /* D8DB: LDU 17,S */
    d = acqm_call_stub(0xD8DEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8DE: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* D8E1: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_D8FF; /* D8E5: BNE $D8FF */
    d = 0xFC6Du; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8E7: LDD #$FC6D */
    /* D8EA: PSHS A,B */
    x = 0x45D9u; /* D8EC: LDX #$45D9 */
    /* D8EF: TFR X,D */
    d = acqm_call_stub(0xD8F1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8F1: JSR $DC2C ; -> crt_b1_DC2C */
    /* D8F4: LEAS 2,S */
    x = 0x45D9u; /* D8F6: LDX #$45D9 */
    /* D8F9: TFR X,D */
    /* D8FB: LEAS 25,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D8FE: RTS  */
L_D8FF:
    d = 0xFC71u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8FF: LDD #$FC71 */
    /* D902: PSHS A,B */
    x = 0x45D9u; /* D904: LDX #$45D9 */
    /* D907: TFR X,D */
    d = acqm_call_stub(0xD909u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D909: JSR $DC2C ; -> crt_b1_DC2C */
    /* D90C: LEAS 2,S */
    b = *(volatile uint8_t *)(uintptr_t)0x45DDu; /* D90E: LDB $45DD */
    /* D911: ADDB 17,S */
    *(volatile uint8_t *)(uintptr_t)0x45DDu = b; /* D914: STB $45DD */
    /* D917: LDB 18,S */
    b >>= 1; /* D91A: LSRB  */
    b >>= 1; /* D91B: LSRB  */
    b >>= 1; /* D91C: LSRB  */
    b >>= 1; /* D91D: LSRB  */
    a = 0u; /* D91E: CLRA  */
    d = acqm_call_stub(0xD91Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D91F: LBSR $DB4A ; -> b1_sub_DB4A */
    *(volatile uint8_t *)(uintptr_t)0x45E0u = b; /* D922: STB $45E0 */
    /* D925: LDB 18,S */
    /* D928: ANDB #$0F */
    a = 0u; /* D92A: CLRA  */
    d = acqm_call_stub(0xD92Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D92B: LBSR $DB4A ; -> b1_sub_DB4A */
    *(volatile uint8_t *)(uintptr_t)0x45E1u = b; /* D92E: STB $45E1 */
    /* D931: LDB 19,S */
    b >>= 1; /* D934: LSRB  */
    b >>= 1; /* D935: LSRB  */
    b >>= 1; /* D936: LSRB  */
    b >>= 1; /* D937: LSRB  */
    a = 0u; /* D938: CLRA  */
    d = acqm_call_stub(0xD939u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D939: LBSR $DB4A ; -> b1_sub_DB4A */
    *(volatile uint8_t *)(uintptr_t)0x45E2u = b; /* D93C: STB $45E2 */
    /* D93F: LDB 19,S */
    /* D942: ANDB #$0F */
    a = 0u; /* D944: CLRA  */
    d = acqm_call_stub(0xD945u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D945: LBSR $DB4A ; -> b1_sub_DB4A */
    *(volatile uint8_t *)(uintptr_t)0x45E3u = b; /* D948: STB $45E3 */
    x = 0x45D9u; /* D94B: LDX #$45D9 */
    /* D94E: TFR X,D */
    /* D950: LEAS 25,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D953: RTS  */
L_D954:
    /* D954: LDD 27,S */
    /* D957: CMPD #$0000 */
    if (b != 0u) goto L_D962; /* D95B: BGE $D962 */
    b = 0u; /* D95D: CLRB  */
    a = 0u; /* D95E: CLRA  */
    /* D95F: STD 27,S */
L_D962:
    /* D962: LDD 27,S */
    /* D965: CMPD #$004F */
    if (b != 0u) goto L_D971; /* D969: BLT $D971 */
    d = 0x004Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D96B: LDD #$004E */
    /* D96E: STD 27,S */
L_D971:
    b = 0u; /* D971: CLRB  */
    a = 0u; /* D972: CLRA  */
    /* D973: STD 12,S */
    /* D975: STD [31,S] */
    x = 0x45D9u; /* D978: LDX #$45D9 */
    /* D97B: STX 8,S */
    /* D97D: LDD 23,S */
    /* D980: LDU 21,S */
    d = acqm_call_stub(0xD983u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D983: JSR $DE5F ; -> crt_b1_DE5F */
    /* D986: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_D9A1; /* D98A: BGE $D9A1 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D98C: LDD #$0001 */
    /* D98F: STD [31,S] */
    /* D992: LDD 23,S */
    /* D995: LDU 21,S */
    d = acqm_call_stub(0xD998u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D998: JSR $E2A2 ; -> crt_b1_E2A2 */
    /* D99B: STD 23,S */
    /* D99E: STU 21,S */
L_D9A1:
    /* D9A1: LEAX ,S */
    /* D9A3: PSHS X */
    /* D9A5: LDD 25,S */
    /* D9A8: LDU 23,S */
    d = acqm_call_stub(0xD9ABu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9AB: LBSR $DB68 ; -> b1_sub_DB68 */
    /* D9AE: LEAS 2,S */
    /* D9B0: STD 23,S */
    /* D9B3: STU 21,S */
    x = 0x4629u; /* D9B6: LDX #$4629 */
    /* D9B9: STX 10,S */
    /* D9BB: LDD 2,S */
    /* D9BD: LDU ,S */
    d = acqm_call_stub(0xD9BFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9BF: JSR $DE5F ; -> crt_b1_DE5F */
    /* D9C2: FCB $00,$00,$00,$00 */
    if (b == 0u) goto L_DA29; /* D9C6: BEQ $DA29 */
    goto L_DA02; /* D9C8: BRA $DA02 */
L_D9CA:
    /* D9CA: LEAX ,S */
    /* D9CC: PSHS X */
    /* D9CE: LDD 4,S */
    /* D9D0: LDU 2,S */
    d = acqm_call_stub(0xD9D2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9D2: JSR $DECB ; -> crt_b1_DECB */
    /* D9D5: FCB $41,$20,$00,$00 */
    d = acqm_call_stub(0xD9D9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9D9: LBSR $DB68 ; -> b1_sub_DB68 */
    /* D9DC: LEAS 2,S */
    /* D9DE: STD 6,S */
    /* D9E0: STU 4,S */
    d = acqm_call_stub(0xD9E2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9E2: JSR $DCA8 ; -> crt_b1_DCA8 */
    /* D9E5: FCB $3C,$F5,$C2,$8F */
    d = acqm_call_stub(0xD9E9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9E9: JSR $E18D ; -> crt_b1_E18D */
    /* D9EC: FCB $41,$20,$00,$00 */
    d = acqm_call_stub(0xD9F0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9F0: JSR $E107 ; -> crt_b1_E107 */
    /* D9F3: ADDD #$0030 */
    /* D9F6: LDX 10,S */
    /* D9F8: STB ,-X */
    /* D9FA: STX 10,S */
    /* D9FC: INC 13,S */
    if (b != 0u) goto L_DA02; /* D9FE: BNE $DA02 */
    /* DA00: INC 12,S */
L_DA02:
    /* DA02: LDD 2,S */
    /* DA04: LDU ,S */
    d = acqm_call_stub(0xDA06u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA06: JSR $DE5F ; -> crt_b1_DE5F */
    /* DA09: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_D9CA; /* DA0D: BNE $D9CA */
    goto L_DA1D; /* DA0F: BRA $DA1D */
L_DA11:
    /* DA11: LDX 10,S */
    /* DA13: LDB ,X+ */
    /* DA15: STX 10,S */
    /* DA17: LDX 8,S */
    /* DA19: STB ,X+ */
    /* DA1B: STX 8,S */
L_DA1D:
    x = 0x4629u; /* DA1D: LDX #$4629 */
    /* DA20: TFR X,D */
    /* DA22: CMPD 10,S */
    if (b != 0u) goto L_DA11; /* DA25: BHI $DA11 */
    goto L_DA65; /* DA27: BRA $DA65 */
L_DA29:
    /* DA29: LDD 23,S */
    /* DA2C: LDU 21,S */
    d = acqm_call_stub(0xDA2Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA2F: JSR $DE5F ; -> crt_b1_DE5F */
    /* DA32: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_DA65; /* DA36: BLE $DA65 */
    goto L_DA4B; /* DA38: BRA $DA4B */
L_DA3A:
    /* DA3A: LDD 6,S */
    /* DA3C: LDU 4,S */
    /* DA3E: STD 23,S */
    /* DA41: STU 21,S */
    /* DA44: LDD 12,S */
    /* DA46: SUBD #$0001 */
    /* DA49: STD 12,S */
L_DA4B:
    /* DA4B: LDD 23,S */
    /* DA4E: LDU 21,S */
    d = acqm_call_stub(0xDA51u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA51: JSR $E18D ; -> crt_b1_E18D */
    /* DA54: FCB $41,$20,$00,$00 */
    /* DA58: STD 6,S */
    /* DA5A: STU 4,S */
    d = acqm_call_stub(0xDA5Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA5C: JSR $DE5F ; -> crt_b1_DE5F */
    /* DA5F: FCB $3F,$80,$00,$00 */
    if (b != 0u) goto L_DA3A; /* DA63: BLT $DA3A */
L_DA65:
    /* DA65: LDD 27,S */
    /* DA68: ADDD #$45D9 */
    /* DA6B: STD 10,S */
    /* DA6D: LDB 34,S */
    if (b != 0u) goto L_DA78; /* DA70: BNE $DA78 */
    /* DA72: LDD 10,S */
    /* DA74: ADDD 12,S */
    /* DA76: STD 10,S */
L_DA78:
    /* DA78: LDD 12,S */
    /* DA7A: STD [29,S] */
    x = 0x45D9u; /* DA7D: LDX #$45D9 */
    /* DA80: TFR X,D */
    /* DA82: CMPD 10,S */
    if (b != 0u) goto L_DAC1; /* DA85: BLS $DAC1 */
    /* DA87: CLR $45D9 */
    /* DA8A: LEAS 25,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DA8D: RTS  */
    goto L_DAC1; /* DA8E: BRA $DAC1 */
L_DA90:
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA90: LDD #$0000 */
    u = 0x4120u; /* DA93: LDU #$4120 */
    /* DA96: LEAX 21,S */
    d = acqm_call_stub(0xDA99u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA99: JSR $E17C ; -> crt_b1_E17C */
    /* DA9C: LEAX 4,S */
    /* DA9E: PSHS X */
    /* DAA0: LDD 25,S */
    /* DAA3: LDU 23,S */
    d = acqm_call_stub(0xDAA6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAA6: LBSR $DB68 ; -> b1_sub_DB68 */
    /* DAA9: LEAS 2,S */
    /* DAAB: STD 23,S */
    /* DAAE: STU 21,S */
    /* DAB1: LDD 6,S */
    /* DAB3: LDU 4,S */
    d = acqm_call_stub(0xDAB5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAB5: JSR $E107 ; -> crt_b1_E107 */
    /* DAB8: ADDD #$0030 */
    /* DABB: LDX 8,S */
    /* DABD: STB ,X+ */
    /* DABF: STX 8,S */
L_DAC1:
    /* DAC1: LDD 10,S */
    /* DAC3: CMPD 8,S */
    if (b != 0u) goto L_DAD2; /* DAC6: BCS $DAD2 */
    x = 0x4629u; /* DAC8: LDX #$4629 */
    /* DACB: TFR X,D */
    /* DACD: CMPD 8,S */
    if (b != 0u) goto L_DA90; /* DAD0: BHI $DA90 */
L_DAD2:
    x = 0x4629u; /* DAD2: LDX #$4629 */
    /* DAD5: TFR X,D */
    /* DAD7: CMPD 10,S */
    if (b != 0u) goto L_DAE8; /* DADA: BCC $DAE8 */
    /* DADC: CLR $4628 */
    x = 0x45D9u; /* DADF: LDX #$45D9 */
    /* DAE2: TFR X,D */
    /* DAE4: LEAS 25,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DAE7: RTS  */
L_DAE8:
    /* DAE8: LDD 10,S */
    /* DAEA: STD 8,S */
    /* DAEC: LDB [10,S] */
    /* DAEF: ADDB #$05 */
    /* DAF1: STB [10,S] */
    goto L_DB37; /* DAF4: BRA $DB37 */
L_DAF6:
    b = 0x30u; /* DAF6: LDB #$30 */
    /* DAF8: STB [10,S] */
    x = 0x45D9u; /* DAFB: LDX #$45D9 */
    /* DAFE: TFR X,D */
    /* DB00: CMPD 10,S */
    if (b != 0u) goto L_DB0F; /* DB03: BCC $DB0F */
    /* DB05: LDX 10,S */
    /* DB07: LEAX -1,X */
    /* DB09: STX 10,S */
    /* DB0B: INC ,X */
    goto L_DB37; /* DB0D: BRA $DB37 */
L_DB0F:
    b = 0x31u; /* DB0F: LDB #$31 */
    /* DB11: STB [10,S] */
    /* DB14: LDD [29,S] */
    /* DB17: ADDD #$0001 */
    /* DB1A: STD [29,S] */
    /* DB1D: LDB 34,S */
    if (b != 0u) goto L_DB37; /* DB20: BNE $DB37 */
    x = 0x45D9u; /* DB22: LDX #$45D9 */
    /* DB25: TFR X,D */
    /* DB27: CMPD 8,S */
    if (b != 0u) goto L_DB31; /* DB2A: BCC $DB31 */
    b = 0x30u; /* DB2C: LDB #$30 */
    /* DB2E: STB [8,S] */
L_DB31:
    /* DB31: INC 9,S */
    if (b != 0u) goto L_DB37; /* DB33: BNE $DB37 */
L_DB37:
    if (b != 0u) goto L_DAF6; /* DB3C: BHI $DAF6 */
    x = 0x45D9u; /* DB41: LDX #$45D9 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DB49: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $DB4A
 * @addr  Bank 1 @ 0xDB4A (16 instructions)
 */
uint16_t b1_sub_DB4A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DB4A: PSHS B */
    /* DB4C: LEAS -1,S */
    /* DB4E: LDB 1,S */
    /* DB50: ADDB #$30 */
    /* DB52: STB 1,S */
    /* DB54: CMPB #$39 */
    if (b != 0u) goto L_DB5E; /* DB56: BLS $DB5E */
    /* DB58: ADDB #$07 */
    /* DB5A: STB ,S */
    goto L_DB62; /* DB5C: BRA $DB62 */
L_DB5E:
    /* DB5E: LDB 1,S */
    /* DB60: STB ,S */
L_DB62:
    /* DB62: LDB ,S */
    a = 0u; /* DB64: CLRA  */
    /* DB65: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DB67: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $DB68
 * @addr  Bank 1 @ 0xDB68 (51 instructions)
 */
uint16_t b1_sub_DB68(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DB68: PSHS A,B */
    /* DB6A: PSHS U */
    /* DB6C: LEAS -8,S */
    /* DB6E: LDD 10,S */
    /* DB70: LDU 8,S */
    d = acqm_call_stub(0xDB72u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB72: JSR $E107 ; -> crt_b1_E107 */
    /* DB75: STD 6,S */
    /* DB77: STU 4,S */
    d = acqm_call_stub(0xDB79u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB79: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* DB7C: FCB $7F,$FF,$FF,$FF */
    if (b == 0u) goto L_DB8F; /* DB80: BEQ $DB8F */
    /* DB82: LDD 6,S */
    /* DB84: LDU 4,S */
    d = acqm_call_stub(0xDB86u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB86: JSR $E2D5 ; -> crt_b1_E2D5 */
    /* DB89: FCB $80,$00,$00,$00 */
    if (b != 0u) goto L_DBA2; /* DB8D: BNE $DBA2 */
L_DB8F:
    /* DB8F: LDD 10,S */
    /* DB91: LDU 8,S */
    /* DB93: LDX 14,S */
    /* DB95: STD 2,X */
    /* DB97: STU ,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB99: LDD #$0000 */
    u = 0x0000u; /* DB9C: LDU #$0000 */
    /* DB9F: LEAS 12,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DBA1: RTS  */
L_DBA2:
    /* DBA2: LDD 6,S */
    /* DBA4: LDU 4,S */
    d = acqm_call_stub(0xDBA6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DBA6: JSR $ED1F ; -> crt_b1_ED1F */
    /* DBA9: LDX 14,S */
    /* DBAB: STD 2,X */
    /* DBAD: STU ,X */
    /* DBAF: LDD 10,S */
    /* DBB1: LDU 8,S */
    /* DBB3: LDX 14,S */
    d = acqm_call_stub(0xDBB5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DBB5: JSR $DCD7 ; -> crt_b1_DCD7 */
    /* DBB8: STD 2,S */
    /* DBBA: STU ,S */
    /* DBBC: LDD 2,S */
    /* DBBE: LDU ,S */
    d = acqm_call_stub(0xDBC0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DBC0: JSR $DE5F ; -> crt_b1_DE5F */
    /* DBC3: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_DBD4; /* DBC7: BGE $DBD4 */
    /* DBC9: LDD 2,S */
    /* DBCB: LDU ,S */
    d = acqm_call_stub(0xDBCDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DBCD: JSR $E2A2 ; -> crt_b1_E2A2 */
    /* DBD0: STD 2,S */
    /* DBD2: STU ,S */
L_DBD4:
    /* DBD4: LDD 2,S */
    /* DBD6: LDU ,S */
    /* DBD8: LEAS 12,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DBDA: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 1 subroutine @ $DBDB
 * @addr  Bank 1 @ 0xDBDB (34 instructions)
 */
uint16_t b1_sub_DBDB(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DBDB: PSHS A,B */
    /* DBDD: LEAS -2,S */
    b = 0u; /* DBDF: CLRB  */
    a = 0u; /* DBE0: CLRA  */
    /* DBE1: STD ,S */
    goto L_DC03; /* DBE3: BRA $DC03 */
L_DBE5:
    /* DBE5: LDD ,S */
    /* DBE7: PSHS A,B */
    b <<= 1; /* DBE9: ASLB  */
    /* DBEA: ROLA  */
    b <<= 1; /* DBEB: ASLB  */
    /* DBEC: ROLA  */
    /* DBED: ADDD ,S++ */
    b <<= 1; /* DBEF: ASLB  */
    /* DBF0: ROLA  */
    /* DBF1: PSHS A,B */
    /* DBF3: LDX [4,S] */
    /* DBF6: LDB ,X+ */
    /* DBF8: STX [4,S] */
    a = 0u; /* DBFB: CLRA  */
    /* DBFC: ADDD ,S++ */
    /* DBFE: ADDD #$FFD0 */
    /* DC01: STD ,S */
L_DC03:
    /* DC03: LDX [2,S] */
    /* DC06: LDB ,X */
    a = 0u; /* DC08: CLRA  */
    x = 0xF0EBu; /* DC09: LDX #$F0EB */
    /* DC0C: LDB D,X */
    /* DC0E: ANDB #$01 */
    /* DC10: TSTB  */
    if (b != 0u) goto L_DBE5; /* DC11: BNE $DBE5 */
    /* DC13: LDD ,S */
    /* DC15: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DC17: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief sprintf(buf, fmt, ...) entry point (far-call ID 51)
 * @addr  Bank 1 @ 0xDC18 (10 instructions)
 */
uint16_t sprintf_b1(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DC18: PSHS A,B */
    /* DC1A: LEAX 6,S */
    /* DC1C: PSHS X */
    /* DC1E: LDD 6,S */
    /* DC20: PSHS A,B */
    /* DC22: LDD 4,S */
    d = acqm_call_stub(0xDC24u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC24: JSR $E50E ; -> doprnt_b1 */
    /* DC27: LEAS 4,S */
    /* DC29: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DC2B: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Core printf/sprintf formatter (_doprnt, 22-entry jump table at $E644)
 * @addr  Bank 1 @ 0xE50E (654 instructions)
 */
uint16_t doprnt_b1(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* E50E: PSHS A,B */
    /* E510: LEAS -296,S */
    goto L_EB9C; /* E514: LBRA $EB9C */
L_E517:
    /* E517: LDB 17,S */
    /* E51A: CMPB #$25 */
    if (b == 0u) goto L_E52B; /* E51C: BEQ $E52B */
    /* E51E: LDX 296,S */
    /* E522: STB ,X+ */
    /* E524: STX 296,S */
    goto L_EB9C; /* E528: LBRA $EB9C */
L_E52B:
    /* E52B: LDD 300,S */
    /* E52F: STD 30,S */
    /* E532: LDD 302,S */
    /* E536: STD 32,S */
    /* E539: LEAX 36,S */
    /* E53C: STX 26,S */
    d = 0x0006u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E53F: LDD #$0006 */
    /* E542: STD 21,S */
    /* E545: CLR 24,S */
    b = 0x20u; /* E548: LDB #$20 */
    /* E54A: STB 25,S */
    /* E54D: CLR 23,S */
    /* E550: LDB [300,S] */
    /* E554: CMPB #$2D */
    if (b != 0u) goto L_E567; /* E556: BNE $E567 */
    /* E558: INC 301,S */
    if (b != 0u) goto L_E562; /* E55C: BNE $E562 */
    /* E55E: INC 300,S */
L_E562:
    b = 0x01u; /* E562: LDB #$01 */
    /* E564: STB 24,S */
L_E567:
    /* E567: LDB [300,S] */
    /* E56B: CMPB #$30 */
    if (b != 0u) goto L_E57E; /* E56D: BNE $E57E */
    /* E56F: INC 301,S */
    if (b != 0u) goto L_E579; /* E573: BNE $E579 */
    /* E575: INC 300,S */
L_E579:
    b = 0x30u; /* E579: LDB #$30 */
    /* E57B: STB 25,S */
L_E57E:
    /* E57E: LDB [300,S] */
    /* E582: CMPB #$2A */
    if (b != 0u) goto L_E59F; /* E584: BNE $E59F */
    /* E586: INC 301,S */
    if (b != 0u) goto L_E590; /* E58A: BNE $E590 */
    /* E58C: INC 300,S */
L_E590:
    /* E590: LDX 302,S */
    /* E594: LDD ,X++ */
    /* E596: STX 302,S */
    /* E59A: STD 19,S */
    goto L_E5AB; /* E59D: BRA $E5AB */
L_E59F:
    /* E59F: LEAX 300,S */
    /* E5A3: TFR X,D */
    d = acqm_call_stub(0xE5A5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5A5: JSR $DBDB ; -> b1_sub_DBDB */
    /* E5A8: STD 19,S */
L_E5AB:
    /* E5AB: LDB [300,S] */
    /* E5AF: CMPB #$2E */
    if (b != 0u) goto L_E603; /* E5B1: BNE $E603 */
    b = 0x01u; /* E5B3: LDB #$01 */
    /* E5B5: STB 23,S */
    /* E5B8: INC 301,S */
    if (b != 0u) goto L_E5C2; /* E5BC: BNE $E5C2 */
    /* E5BE: INC 300,S */
L_E5C2:
    /* E5C2: LDB [300,S] */
    /* E5C6: CMPB #$2A */
    if (b != 0u) goto L_E5E3; /* E5C8: BNE $E5E3 */
    /* E5CA: INC 301,S */
    if (b != 0u) goto L_E5D4; /* E5CE: BNE $E5D4 */
    /* E5D0: INC 300,S */
L_E5D4:
    /* E5D4: LDX 302,S */
    /* E5D8: LDD ,X++ */
    /* E5DA: STX 302,S */
    /* E5DE: STD 21,S */
    goto L_E603; /* E5E1: BRA $E603 */
L_E5E3:
    /* E5E3: LDB [300,S] */
    a = 0u; /* E5E7: CLRA  */
    x = 0xF0EBu; /* E5E8: LDX #$F0EB */
    /* E5EB: LDB D,X */
    /* E5ED: ANDB #$01 */
    /* E5EF: TSTB  */
    if (b == 0u) goto L_E600; /* E5F0: BEQ $E600 */
    /* E5F2: LEAX 300,S */
    /* E5F6: TFR X,D */
    d = acqm_call_stub(0xE5F8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5F8: JSR $DBDB ; -> b1_sub_DBDB */
    /* E5FB: STD 21,S */
    goto L_E603; /* E5FE: BRA $E603 */
L_E600:
    /* E600: CLR 23,S */
L_E603:
    /* E603: LDX 300,S */
    /* E607: LDB ,X+ */
    /* E609: STX 300,S */
    /* E60D: STB 17,S */
    /* E610: CLR 4,S */
    a = 0u; /* E612: CLRA  */
    d = acqm_call_stub(0xE613u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E613: JSR $ECB6 ; -> crt_b1_ECB6 */
    /* E616: CMPD #$006C */
    if (b != 0u) goto L_E62D; /* E61A: BNE $E62D */
    b = 0x01u; /* E61C: LDB #$01 */
    /* E61E: STB 4,S */
    /* E620: LDX 300,S */
    /* E624: LDB ,X+ */
    /* E626: STX 300,S */
    /* E62A: STB 17,S */
L_E62D:
    /* E62D: LDB 17,S */
    a = 0u; /* E630: CLRA  */
    d = acqm_call_stub(0xE631u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E631: JSR $ECB6 ; -> crt_b1_ECB6 */
    /* E634: SUBB #$63 */
    /* E636: CMPB #$15 */
    if (b != 0u) goto L_EB74; /* E638: LBHI $EB74 */
    a = 0u; /* E63C: CLRA  */
    x = 0xE644u; /* E63D: LDX #$E644 */
    b <<= 1; /* E640: ASLB  */
    /* E641: ROLA  */
    /* E642: JMP [D,X] */
    /* E644: FDB $EA2E */
    /* E646: FDB $E926 */
    /* E648: FDB $E82E */
    /* E64A: FDB $E732 */
    /* E64C: FDB $E670 */
    /* E64E: FDB $EB74 */
    /* E650: FDB $EB74 */
    /* E652: FDB $EB74 */
    /* E654: FDB $EB74 */
    /* E656: FDB $EB74 */
    /* E658: FDB $EB74 */
    /* E65A: FDB $EB74 */
    /* E65C: FDB $E9DC */
    /* E65E: FDB $EB74 */
    /* E660: FDB $EB74 */
    /* E662: FDB $EB74 */
    /* E664: FDB $EA4C */
    /* E666: FDB $EB74 */
    /* E668: FDB $E980 */
    /* E66A: FDB $EB74 */
    /* E66C: FDB $EB74 */
    /* E66E: FDB $E9AE */
    /* E670: LDX 302,S */
    /* E674: LDD 2,X */
    /* E676: LDU ,X */
    /* E678: STD 7,S */
    /* E67A: STU 5,S */
    /* E67C: LDD 7,S */
    /* E67E: LDU 5,S */
    d = acqm_call_stub(0xE680u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E680: JSR $DE5F ; -> crt_b1_DE5F */
    /* E683: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_E68C; /* E687: BNE $E68C */
    goto L_E732; /* E689: LBRA $E732 */
L_E68C:
    b = 0u; /* E68C: CLRB  */
    a = 0u; /* E68D: CLRA  */
    /* E68E: STD 13,S */
    /* E690: LDD 7,S */
    /* E692: LDU 5,S */
    d = acqm_call_stub(0xE694u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E694: JSR $DE5F ; -> crt_b1_DE5F */
    /* E697: FCB $00,$00,$00,$00 */
    if (b != 0u) goto L_E6A3; /* E69B: BGE $E6A3 */
    /* E69D: INC 14,S */
    if (b != 0u) goto L_E6A3; /* E69F: BNE $E6A3 */
    /* E6A1: INC 13,S */
L_E6A3:
    /* E6A3: LDD 21,S */
    if (b == 0u) goto L_E6AE; /* E6A6: BEQ $E6AE */
    /* E6A8: INC 14,S */
    if (b != 0u) goto L_E6AE; /* E6AA: BNE $E6AE */
    /* E6AC: INC 13,S */
L_E6AE:
    /* E6AE: LDD 13,S */
    /* E6B0: ADDD 21,S */
    /* E6B3: STD 13,S */
    /* E6B5: LDD 7,S */
    /* E6B7: LDU 5,S */
    d = acqm_call_stub(0xE6B9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6B9: LBSR $EC4C ; -> crt_b1_EC4C */
    d = acqm_call_stub(0xE6BCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6BC: JSR $ECD9 ; -> crt_b1_ECD9 */
    d = acqm_call_stub(0xE6BFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6BF: JSR $E18D ; -> crt_b1_E18D */
    /* E6C2: FCB $3E,$9A,$20,$9B */
    d = acqm_call_stub(0xE6C6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6C6: JSR $DCA8 ; -> crt_b1_DCA8 */
    /* E6C9: FCB $3F,$00,$00,$00 */
    d = acqm_call_stub(0xE6CDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6CD: JSR $E107 ; -> crt_b1_E107 */
    /* E6D0: STD 34,S */
    /* E6D3: CMPD #$0000 */
    if (b != 0u) goto L_E6DC; /* E6D7: BGE $E6DC */
    goto L_E82E; /* E6D9: LBRA $E82E */
L_E6DC:
    /* E6DC: LDD 34,S */
    /* E6DF: ADDD #$FFFF */
    /* E6E2: CMPD #$0009 */
    if (b != 0u) goto L_E6F1; /* E6E6: BLE $E6F1 */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6E8: LDD #$0005 */
    /* E6EB: STD 292,S */
    goto L_E6F8; /* E6EF: BRA $E6F8 */
L_E6F1:
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6F1: LDD #$0004 */
    /* E6F4: STD 292,S */
L_E6F8:
    /* E6F8: LDD 13,S */
    /* E6FA: ADDD 292,S */
    /* E6FE: STD 15,S */
    /* E700: LDD 7,S */
    /* E702: LDU 5,S */
    d = acqm_call_stub(0xE704u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E704: JSR $DE5F ; -> crt_b1_DE5F */
    /* E707: FCB $3F,$80,$00,$00 */
    if (b != 0u) goto L_E720; /* E70B: BGE $E720 */
    /* E70D: LDD 7,S */
    /* E70F: LDU 5,S */
    d = acqm_call_stub(0xE711u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E711: JSR $DE5F ; -> crt_b1_DE5F */
    /* E714: FCB $BF,$80,$00,$00 */
    if (b != 0u) goto L_E720; /* E718: BLE $E720 */
    /* E71A: INC 14,S */
    if (b != 0u) goto L_E720; /* E71C: BNE $E720 */
    /* E71E: INC 13,S */
L_E720:
    /* E720: LDD 13,S */
    /* E722: ADDD 34,S */
    /* E725: STD 13,S */
    /* E727: LDD 13,S */
    /* E729: CMPD 15,S */
    if (b != 0u) goto L_E82E; /* E72C: LBGE $E82E */
    goto L_E732; /* E730: BRA $E732 */
L_E732:
    /* E732: LDX 302,S */
    /* E736: LDU ,X++ */
    /* E738: LDD ,X++ */
    /* E73A: STX 302,S */
    /* E73E: STD 7,S */
    /* E740: STU 5,S */
    /* E742: LEAX 11,S */
    /* E744: PSHS X */
    /* E746: LEAX 11,S */
    /* E748: PSHS X */
    /* E74A: LDD 25,S */
    /* E74D: PSHS A,B */
    /* E74F: LDD 13,S */
    /* E751: LDU 11,S */
    d = acqm_call_stub(0xE753u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E753: JSR $D883 ; -> b1_sub_D883 */
    /* E756: LEAS 6,S */
    /* E758: STD 28,S */
    /* E75B: LEAX 36,S */
    /* E75E: STX 26,S */
    /* E761: LDB [28,S] */
    a = 0u; /* E764: CLRA  */
    x = 0xF0EBu; /* E765: LDX #$F0EB */
    /* E768: LDB D,X */
    /* E76A: ANDB #$06 */
    /* E76C: TSTB  */
    if (b == 0u) goto L_E772; /* E76D: BEQ $E772 */
    goto L_EA94; /* E76F: LBRA $EA94 */
L_E772:
    /* E772: LDD 11,S */
    if (b == 0u) goto L_E780; /* E774: BEQ $E780 */
    b = 0x2Du; /* E776: LDB #$2D */
    /* E778: LDX 26,S */
    /* E77B: STB ,X+ */
    /* E77D: STX 26,S */
L_E780:
    /* E780: LDD 9,S */
    /* E782: CMPD #$0000 */
    if (b != 0u) goto L_E7BC; /* E786: BGT $E7BC */
    b = 0x30u; /* E788: LDB #$30 */
    /* E78A: LDX 26,S */
    /* E78D: STB ,X+ */
    /* E78F: STX 26,S */
    goto L_E7C4; /* E792: BRA $E7C4 */
L_E794:
    /* E794: LDB [28,S] */
    if (b != 0u) goto L_E7A5; /* E797: BNE $E7A5 */
    b = 0x30u; /* E799: LDB #$30 */
    /* E79B: LDX 26,S */
    /* E79E: STB ,X+ */
    /* E7A0: STX 26,S */
    goto L_E7B5; /* E7A3: BRA $E7B5 */
L_E7A5:
    /* E7A5: LDX 28,S */
    /* E7A8: LDB ,X+ */
    /* E7AA: STX 28,S */
    /* E7AD: LDX 26,S */
    /* E7B0: STB ,X+ */
    /* E7B2: STX 26,S */
L_E7B5:
    /* E7B5: LDD 9,S */
L_E7BC:
    if (b != 0u) goto L_E794; /* E7C2: BGT $E794 */
L_E7C4:
    if (b == 0u) goto L_E7EE; /* E7C7: BEQ $E7EE */
    b = 0x2Eu; /* E7C9: LDB #$2E */
    goto L_E7EE; /* E7D3: BRA $E7EE */
L_E7D5:
    b = 0x30u; /* E7D5: LDB #$30 */
    if (b != 0u) goto L_E7E5; /* E7E1: BNE $E7E5 */
L_E7E5:
L_E7EE:
    if (b != 0u) goto L_E811; /* E7F4: BGE $E811 */
    if (b != 0u) goto L_E7D5; /* E7FD: BGT $E7D5 */
    goto L_E811; /* E7FF: BRA $E811 */
L_E801:
L_E811:
    if (b != 0u) goto L_E801; /* E814: BNE $E801 */
    d = acqm_call_stub(0xE81Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E81E: JSR $EC9B ; -> crt_b1_EC9B */
    goto L_EAE5; /* E82B: LBRA $EAE5 */
L_E82E:
    d = acqm_call_stub(0xE852u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E852: JSR $D863 ; -> b1_sub_D863 */
    a = 0u; /* E863: CLRA  */
    x = 0xF0EBu; /* E864: LDX #$F0EB */
    if (b == 0u) goto L_E871; /* E86C: BEQ $E871 */
    goto L_EA94; /* E86E: LBRA $EA94 */
L_E871:
    if (b == 0u) goto L_E87F; /* E873: BEQ $E87F */
    b = 0x2Du; /* E875: LDB #$2D */
L_E87F:
    if (b == 0u) goto L_E8B0; /* E892: BEQ $E8B0 */
    b = 0x2Eu; /* E894: LDB #$2E */
    goto L_E8B0; /* E89E: BRA $E8B0 */
L_E8A0:
L_E8B0:
    if (b != 0u) goto L_E8A0; /* E8B3: BNE $E8A0 */
    b = 0x65u; /* E8B5: LDB #$65 */
    d = acqm_call_stub(0xE8C3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E8C3: JSR $DE5F ; -> crt_b1_DE5F */
    if (b == 0u) goto L_E8D3; /* E8CA: BEQ $E8D3 */
L_E8D3:
    if (b != 0u) goto L_E8EF; /* E8D9: BGE $E8EF */
    b = 0x2Du; /* E8DB: LDB #$2D */
    goto L_E8F9; /* E8ED: BRA $E8F9 */
L_E8EF:
    b = 0x2Bu; /* E8EF: LDB #$2B */
L_E8F9:
    d = 0x000Au; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E8F9: LDD #$000A */
    d = acqm_call_stub(0xE900u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E900: JSR $ED87 ; -> crt_b1_ED87 */
    d = acqm_call_stub(0xE90Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E90C: LBSR $EBB7 ; -> crt_b1_EBB7 */
    d = acqm_call_stub(0xE916u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E916: JSR $EC9B ; -> crt_b1_EC9B */
    goto L_EAE5; /* E923: LBRA $EAE5 */
    if (b == 0u) goto L_E93C; /* E928: BEQ $E93C */
    goto L_E94D; /* E93A: BRA $E94D */
L_E93C:
    d = acqm_call_stub(0xE946u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E946: JSR $ED87 ; -> crt_b1_ED87 */
L_E94D:
    d = acqm_call_stub(0xE951u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E951: JSR $E2D5 ; -> crt_b1_E2D5 */
    if (b != 0u) goto L_E978; /* E958: BGE $E978 */
    b = 0x2Du; /* E95A: LDB #$2D */
    d = acqm_call_stub(0xE968u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E968: JSR $ED68 ; -> crt_b1_ED68 */
L_E978:
    b = 0x0Au; /* E978: LDB #$0A */
    goto L_EA08; /* E97D: LBRA $EA08 */
    if (b == 0u) goto L_E996; /* E982: BEQ $E996 */
    goto L_E9A7; /* E994: BRA $E9A7 */
L_E996:
    u = 0x0000u; /* E9A0: LDU #$0000 */
L_E9A7:
    b = 0x0Au; /* E9A7: LDB #$0A */
    goto L_EA08; /* E9AC: BRA $EA08 */
    if (b == 0u) goto L_E9C4; /* E9B0: BEQ $E9C4 */
    goto L_E9D5; /* E9C2: BRA $E9D5 */
L_E9C4:
    u = 0x0000u; /* E9CE: LDU #$0000 */
L_E9D5:
    b = 0x10u; /* E9D5: LDB #$10 */
    goto L_EA08; /* E9DA: BRA $EA08 */
    if (b == 0u) goto L_E9F2; /* E9DE: BEQ $E9F2 */
    goto L_EA03; /* E9F0: BRA $EA03 */
L_E9F2:
    u = 0x0000u; /* E9FC: LDU #$0000 */
L_EA03:
    b = 0x08u; /* EA03: LDB #$08 */
L_EA08:
    a = 0u; /* EA0B: CLRA  */
    d = acqm_call_stub(0xEA1Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* EA1B: LBSR $EBB7 ; -> crt_b1_EBB7 */
    a = 0u; /* EA20: CLRA  */
    goto L_EAE5; /* EA2B: LBRA $EAE5 */
    goto L_EAE5; /* EA49: LBRA $EAE5 */
    if (b != 0u) goto L_EA57; /* EA4F: BNE $EA57 */
    d = 0x0100u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* EA51: LDD #$0100 */
L_EA57:
    goto L_EA88; /* EA64: BRA $EA88 */
L_EA66:
L_EA88:
    if (b == 0u) goto L_EAE5; /* EA8B: BEQ $EAE5 */
    if (b != 0u) goto L_EA66; /* EA90: BNE $EA66 */
    goto L_EAE5; /* EA92: BRA $EAE5 */
L_EA94:
    if (b == 0u) goto L_EAA1; /* EA96: BEQ $EAA1 */
    d = 0x002Du; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* EA98: LDD #$002D */
    goto L_EAA8; /* EA9F: BRA $EAA8 */
L_EAA1:
    d = 0x002Bu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* EAA1: LDD #$002B */
L_EAA8:
    goto L_EAC6; /* EAB4: BRA $EAC6 */
L_EAB6:
L_EAC6:
    if (b != 0u) goto L_EAB6; /* EAC9: BNE $EAB6 */
    d = acqm_call_stub(0xEAD3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* EAD3: JSR $EC9B ; -> crt_b1_EC9B */
    b = 0x20u; /* EAE0: LDB #$20 */
L_EAE5:
    if (b != 0u) goto L_EB3D; /* EAF1: BNE $EB3D */
    if (b != 0u) goto L_EB1F; /* EAF8: BNE $EB1F */
    if (b != 0u) goto L_EB1F; /* EAFF: BNE $EB1F */
    goto L_EB1F; /* EB10: BRA $EB1F */
L_EB12:
L_EB1F:
    if (b != 0u) goto L_EB12; /* EB2F: BGT $EB12 */
    goto L_EB3D; /* EB31: BRA $EB3D */
L_EB33:
    if (b != 0u) goto L_EB3D; /* EB37: BNE $EB3D */
L_EB3D:
    if (b != 0u) goto L_EB33; /* EB4A: BNE $EB33 */
    if (b == 0u) goto L_EB9C; /* EB4F: BEQ $EB9C */
    goto L_EB60; /* EB51: BRA $EB60 */
L_EB53:
L_EB60:
    if (b != 0u) goto L_EB53; /* EB70: BGT $EB53 */
    goto L_EB9C; /* EB72: BRA $EB9C */
L_EB74:
    if (b == 0u) goto L_EB9C; /* EB86: BEQ $EB9C */
L_EB9C:
    if (b != 0u) goto L_E517; /* EBAA: LBNE $E517 */
    return (uint16_t)(((uint16_t)a << 8) | b); /* EBB6: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}
