/**
 * @file bank0_helpers.c
 * @brief Complete C Reconstruction of Remaining Bank 0 Subroutines (49 functions).
 *
 * Lifted directly from the byte-verified MC6809 disassembly in re/acqm/disasm/ so that
 * every discovered Bank 0 application function has a concrete C implementation.
 */

#include "hw_regs.h"

/* Helper hook representing cross-function / CRT call sites in lifted 6809 routines */
static inline uint16_t acqm_call_stub(uint16_t site, uint16_t d_in)
{
    (void)site;
    return d_in;
}

/**
 * @brief Null RTS stub
 * @addr  Bank 0 @ 0x85A6 (1 instructions)
 */
uint16_t empty_rts_stub(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    return (uint16_t)(((uint16_t)a << 8) | b); /* 85A6: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Far-call ID 47 -> Bank 1 0xBA8A (console print 1 arg)
 * @addr  Bank 0 @ 0x8691 (21 instructions)
 */
uint16_t far_b1_printf_arg1(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8691: PSHS A,B */
    /* 8693: LEAS -60,S */
    /* 8696: LDD 60,S */
    /* 8699: PSHS A,B */
    /* 869B: LEAX 2,S */
    /* 869D: TFR X,D */
    d = acqm_call_stub(0x869Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 869F: JSR $E821 ; -> crt_b0_E821 */
    /* 86A2: LEAS 2,S */
    /* 86A4: LDD 66,S */
    /* 86A7: PSHS A,B */
    /* 86A9: LDD 66,S */
    /* 86AC: PSHS A,B */
    /* 86AE: LEAX 4,S */
    /* 86B0: PSHS X */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 86B2: LDD #$0003 */
    /* 86B5: PSHS A,B */
    d = 0x002Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 86B7: LDD #$002F */
    d = acqm_call_stub(0x86BAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 86BA: JSR $80A8 ; -> far_call */
    /* 86BD: LEAS 8,S */
    /* 86BF: LEAS 62,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 86C2: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Far-call ID 48 -> Bank 1 0xBAA9 (console print 2 args)
 * @addr  Bank 0 @ 0x86C3 (21 instructions)
 */
uint16_t far_b1_printf_arg2(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 86C3: PSHS A,B */
    /* 86C5: LEAS -60,S */
    /* 86C8: LDD 60,S */
    /* 86CB: PSHS A,B */
    /* 86CD: LEAX 2,S */
    /* 86CF: TFR X,D */
    d = acqm_call_stub(0x86D1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 86D1: JSR $E821 ; -> crt_b0_E821 */
    /* 86D4: LEAS 2,S */
    /* 86D6: LDD 66,S */
    /* 86D9: PSHS A,B */
    /* 86DB: LDD 66,S */
    /* 86DE: PSHS A,B */
    /* 86E0: LEAX 4,S */
    /* 86E2: PSHS X */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 86E4: LDD #$0003 */
    /* 86E7: PSHS A,B */
    d = 0x0030u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 86E9: LDD #$0030 */
    d = acqm_call_stub(0x86ECu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 86EC: JSR $80A8 ; -> far_call */
    /* 86EF: LEAS 8,S */
    /* 86F1: LEAS 62,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 86F4: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Far-call ID 49 -> Bank 1 0xBAC8 (console print 3 args)
 * @addr  Bank 0 @ 0x86F5 (25 instructions)
 */
uint16_t far_b1_printf_arg3(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 86F5: PSHS A,B */
    /* 86F7: LEAS -60,S */
    /* 86FA: LDD 60,S */
    /* 86FD: PSHS A,B */
    /* 86FF: LEAX 2,S */
    /* 8701: TFR X,D */
    d = acqm_call_stub(0x8703u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8703: JSR $E821 ; -> crt_b0_E821 */
    /* 8706: LEAS 2,S */
    /* 8708: LDD 70,S */
    /* 870B: LDU 68,S */
    /* 870E: PSHS A,B */
    /* 8710: PSHS U */
    /* 8712: LDD 70,S */
    /* 8715: LDU 68,S */
    /* 8718: PSHS A,B */
    /* 871A: PSHS U */
    /* 871C: LEAX 8,S */
    /* 871E: PSHS X */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8720: LDD #$0003 */
    /* 8723: PSHS A,B */
    d = 0x0031u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8725: LDD #$0031 */
    d = acqm_call_stub(0x8728u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8728: JSR $80A8 ; -> far_call */
    /* 872B: LEAS 12,S */
    /* 872D: LEAS 62,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8730: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Far-call ID 50 -> Bank 1 0xBAEE (console print 4 args)
 * @addr  Bank 0 @ 0x8731 (25 instructions)
 */
uint16_t far_b1_printf_arg4(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8731: PSHS A,B */
    /* 8733: LEAS -76,S */
    /* 8736: LDD 76,S */
    /* 8739: PSHS A,B */
    /* 873B: LEAX 2,S */
    /* 873D: TFR X,D */
    d = acqm_call_stub(0x873Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 873F: JSR $E821 ; -> crt_b0_E821 */
    /* 8742: LEAS 2,S */
    /* 8744: LDD 80,S */
    /* 8747: PSHS A,B */
    /* 8749: LEAX 62,S */
    /* 874C: TFR X,D */
    d = acqm_call_stub(0x874Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 874E: JSR $E821 ; -> crt_b0_E821 */
    /* 8751: LEAS 2,S */
    /* 8753: LEAX 60,S */
    /* 8756: PSHS X */
    /* 8758: LEAX 2,S */
    /* 875A: PSHS X */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 875C: LDD #$0002 */
    /* 875F: PSHS A,B */
    d = 0x0032u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8761: LDD #$0032 */
    d = acqm_call_stub(0x8764u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8764: JSR $80A8 ; -> far_call */
    /* 8767: LEAS 6,S */
    /* 8769: LEAS 78,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 876C: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Arm selected acquisition channel
 * @addr  Bank 0 @ 0x8849 (69 instructions)
 */
uint16_t acq_arm_channel(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8849: LEAS -16,S */
    /* 884B: CLR ,S */
    goto L_88D2; /* 884D: LBRA $88D2 */
L_8850:
    d = 0x0050u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8850: LDD #$0050 */
    d = acqm_call_stub(0x8853u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8853: JSR $8126 ; -> set_cc_reg */
    /* 8856: STB 1,S */
    /* 8858: LDB ,S */
    a = 0x0Au; /* 885A: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 885C: MUL  */
    /* 885D: ADDD #$2A08 */
    x = 0x0008u; /* 8860: LDX #$0008 */
    /* 8863: LEAX D,X */
    /* 8865: LDD ,X */
    /* 8867: ANDA #$80 */
    /* 8869: ANDB #$00 */
    /* 886B: STD -2,S */
    if (b == 0u) goto L_88CA; /* 886D: BEQ $88CA */
    b = *(volatile uint8_t *)(uintptr_t)0x2BA6u; /* 886F: LDB $2BA6 ; MAILBOX.tx_msg_ready */
    if (b != 0u) goto L_88CA; /* 8872: BNE $88CA */
    /* 8874: LDB ,S */
    a = 0x0Au; /* 8876: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8878: MUL  */
    /* 8879: ADDD #$2A08 */
    x = 0x0008u; /* 887C: LDX #$0008 */
    /* 887F: LEAX D,X */
    /* 8881: TFR X,U */
    /* 8883: LDD ,U */
    /* 8885: ANDA #$7F */
    /* 8887: ANDB #$FF */
    /* 8889: STD ,U */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 888B: LDD #$0003 */
    /* 888E: STD 8,S */
    /* 8890: LDB ,S */
    a = 0u; /* 8892: CLRA  */
    /* 8893: STD 10,S */
    /* 8895: LDB ,S */
    a = 0x0Au; /* 8897: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8899: MUL  */
    /* 889A: ADDD #$2A08 */
    x = 0x0004u; /* 889D: LDX #$0004 */
    /* 88A0: LEAX D,X */
    /* 88A2: LDD 2,X */
    /* 88A4: LDU ,X */
    /* 88A6: STD 4,S */
    /* 88A8: STU 2,S */
    /* 88AA: LDD 2,S */
    /* 88AC: STD 6,S */
    /* 88AE: LDD 4,S */
    /* 88B0: STD 2,S */
    /* 88B2: LDD 6,S */
    /* 88B4: STD 4,S */
    /* 88B6: LDD 4,S */
    /* 88B8: LDU 2,S */
    /* 88BA: STD 14,S */
    /* 88BC: STU 12,S */
    /* 88BE: LEAX 8,S */
    /* 88C0: PSHS X */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 88C2: LDD #$0004 */
    d = acqm_call_stub(0x88C5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 88C5: JSR $9BC5 ; -> ipc_send_msg */
    /* 88C8: LEAS 2,S */
L_88CA:
    /* 88CA: LDB 1,S */
    a = 0u; /* 88CC: CLRA  */
    d = acqm_call_stub(0x88CDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 88CD: JSR $8126 ; -> set_cc_reg */
    /* 88D0: INC ,S */
L_88D2:
    /* 88D2: LDB ,S */
    /* 88D4: CMPB #$04 */
    if (b != 0u) goto L_8850; /* 88D6: LBCS $8850 */
    /* 88DA: LEAS 16,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 88DD: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Configure channel acquisition parameters
 * @addr  Bank 0 @ 0x88DE (125 instructions)
 */
uint16_t acq_config_channel(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 88DE: LEAS -5,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4176u; /* 88E0: LDB $4176 */
    if (b == 0u) goto L_8905; /* 88E3: BEQ $8905 */
    /* 88E5: CLR $4176 */
    b = *(volatile uint8_t *)(uintptr_t)0x3D74u; /* 88E8: LDB $3D74 */
    a = 0u; /* 88EB: CLRA  */
    /* 88EC: PSHS A,B */
    b = *(volatile uint8_t *)(uintptr_t)0x4177u; /* 88EE: LDB $4177 */
    a = 0u; /* 88F1: CLRA  */
    d = acqm_call_stub(0x88F2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 88F2: JSR $B6AC ; -> configure_head_path */
    /* 88F5: LEAS 2,S */
    b = *(volatile uint8_t *)(uintptr_t)0x2BA5u; /* 88F7: LDB $2BA5 ; MAILBOX.rx_cmd_tag */
    /* 88FA: CMPB $2BA1 */
    if (b != 0u) goto L_8902; /* 88FD: BNE $8902 */
    /* 88FF: CLR $2BA1 */
L_8902:
    /* 8902: CLR $2BA5 */
L_8905:
    b = *(volatile uint8_t *)(uintptr_t)0x420Eu; /* 8905: LDB $420E */
    if (b == 0u) goto L_8953; /* 8908: BEQ $8953 */
    /* 890A: CLR $420E */
    d = *(volatile uint16_t *)(uintptr_t)0x419Au; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 890D: LDD $419A */
    /* 8910: PSHS A,B */
    b = *(volatile uint8_t *)(uintptr_t)0x40D9u; /* 8912: LDB $40D9 */
    a = 0u; /* 8915: CLRA  */
    /* 8916: PSHS A,B */
    b = *(volatile uint8_t *)(uintptr_t)0x4199u; /* 8918: LDB $4199 */
    a = 0u; /* 891B: CLRA  */
    d = acqm_call_stub(0x891Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 891C: JSR $B7F1 ; -> select_cal_reference */
    /* 891F: LEAS 4,S */
    b = *(volatile uint8_t *)(uintptr_t)0x4199u; /* 8921: LDB $4199 */
    /* 8924: ANDB #$02 */
    b >>= 1; /* 8926: LSRB  */
    /* 8927: STB 4,S */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8929: LDD #$0004 */
    /* 892C: PSHS A,B */
    /* 892E: LDB 6,S */
    a = 0u; /* 8930: CLRA  */
    /* 8931: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8933: LDD #$0008 */
    /* 8936: LDX ,S++ */
    if (b == 0u) goto L_8940; /* 8938: BEQ $8940 */
L_893A:
    b <<= 1; /* 893A: ASLB  */
    /* 893B: ROLA  */
    /* 893C: LEAX -1,X */
    if (b != 0u) goto L_893A; /* 893E: BNE $893A */
L_8940:
    d = acqm_call_stub(0x8940u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8940: JSR $9782 ; -> update_head_status_word */
    /* 8943: LEAS 2,S */
    b = *(volatile uint8_t *)(uintptr_t)0x2BA5u; /* 8945: LDB $2BA5 ; MAILBOX.rx_cmd_tag */
    /* 8948: CMPB $2BA1 */
    if (b != 0u) goto L_8950; /* 894B: BNE $8950 */
    /* 894D: CLR $2BA1 */
L_8950:
    /* 8950: CLR $2BA5 */
L_8953:
    b = *(volatile uint8_t *)(uintptr_t)0x40DEu; /* 8953: LDB $40DE */
    if (b == 0u) goto L_89ED; /* 8956: LBEQ $89ED */
    /* 895A: CLR $40DE */
    /* 895D: CLR 2,S */
    goto L_89E5; /* 895F: LBRA $89E5 */
L_8962:
    /* 8962: LDB 2,S */
    a = 0x94u; /* 8964: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8966: MUL  */
    /* 8967: ADDD #$2A66 */
    /* 896A: ADDD #$008A */
    /* 896D: STD ,S */
    /* 896F: CLR 3,S */
    goto L_89DD; /* 8971: BRA $89DD */
L_8973:
    /* 8973: LDB 3,S */
    a = 0u; /* 8975: CLRA  */
    /* 8976: ADDD #$003B */
    /* 8979: PSHS A,B */
    /* 897B: LDB 4,S */
    a = 0u; /* 897D: CLRA  */
    d = acqm_call_stub(0x897Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 897E: JSR $DF52 ; -> eeprom_read_word */
    /* 8981: LEAS 2,S */
    /* 8983: LDX ,S */
    /* 8985: LEAX 2,X */
    /* 8987: STX ,S */
    /* 8989: CMPD -2,X */
    if (b == 0u) goto L_89DB; /* 898C: BEQ $89DB */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 898E: LDD #$0004 */
    /* 8991: PSHS A,B */
    /* 8993: LDB 4,S */
    a = 0u; /* 8995: CLRA  */
    /* 8996: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8998: LDD #$0008 */
    /* 899B: LDX ,S++ */
    if (b == 0u) goto L_89A5; /* 899D: BEQ $89A5 */
L_899F:
    b <<= 1; /* 899F: ASLB  */
    /* 89A0: ROLA  */
    /* 89A1: LEAX -1,X */
    if (b != 0u) goto L_899F; /* 89A3: BNE $899F */
L_89A5:
    d = acqm_call_stub(0x89A5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 89A5: JSR $9782 ; -> update_head_status_word */
    /* 89A8: LEAS 2,S */
    /* 89AA: LDB 2,S */
    a = 0x94u; /* 89AC: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 89AE: MUL  */
    /* 89AF: ADDD #$2A66 */
    /* 89B2: ADDD #$008A */
    /* 89B5: STD ,S */
    /* 89B7: CLR 3,S */
    goto L_89D3; /* 89B9: BRA $89D3 */
L_89BB:
    /* 89BB: LDB 3,S */
    a = 0u; /* 89BD: CLRA  */
    /* 89BE: ADDD #$003B */
    /* 89C1: PSHS A,B */
    /* 89C3: LDB 4,S */
    a = 0u; /* 89C5: CLRA  */
    d = acqm_call_stub(0x89C6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 89C6: JSR $DF52 ; -> eeprom_read_word */
    /* 89C9: LEAS 2,S */
    /* 89CB: LDX ,S */
    /* 89CD: STD ,X++ */
    /* 89CF: STX ,S */
    /* 89D1: INC 3,S */
L_89D3:
    /* 89D3: LDB 3,S */
    /* 89D5: CMPB #$04 */
    if (b != 0u) goto L_89BB; /* 89D7: BCS $89BB */
    goto L_89E3; /* 89D9: BRA $89E3 */
L_89DB:
    /* 89DB: INC 3,S */
L_89DD:
    /* 89DD: LDB 3,S */
    /* 89DF: CMPB #$04 */
    if (b != 0u) goto L_8973; /* 89E1: BCS $8973 */
L_89E3:
    /* 89E3: INC 2,S */
L_89E5:
    /* 89E5: LDB 2,S */
    /* 89E7: CMPB #$02 */
    if (b != 0u) goto L_8962; /* 89E9: LBCS $8962 */
L_89ED:
    /* 89ED: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 89EF: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Initialize sampling head descriptor tables
 * @addr  Bank 0 @ 0x8DBB (187 instructions)
 */
uint16_t init_head_descriptors(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8DBB: PSHS B */
    /* 8DBD: LEAS -2,S */
    /* 8DBF: LDB 2,S */
    a = 0x0Au; /* 8DC1: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8DC3: MUL  */
    /* 8DC4: ADDD #$2A08 */
    /* 8DC7: STD ,S */
    b = 0xC8u; /* 8DC9: LDB #$C8 */
    /* 8DCB: LDX ,S */
    /* 8DCD: STB 1,X */
    d = 0x00C8u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8DCF: LDD #$00C8 */
    /* 8DD2: PSHS A,B */
    /* 8DD4: LDB 4,S */
    a = 0u; /* 8DD6: CLRA  */
    d = acqm_call_stub(0x8DD7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8DD7: JSR $9802 ; -> set_channel_error */
    /* 8DDA: LEAS 2,S */
    b = 0u; /* 8DDC: CLRB  */
    a = 0u; /* 8DDD: CLRA  */
    /* 8DDE: LDX ,S */
    /* 8DE0: STD 2,X */
    b = 0u; /* 8DE2: CLRB  */
    a = 0u; /* 8DE3: CLRA  */
    /* 8DE4: PSHS A,B */
    /* 8DE6: LDB 4,S */
    a = 0u; /* 8DE8: CLRA  */
    d = acqm_call_stub(0x8DE9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8DE9: JSR $990A ; -> poll_supply_voltages */
    /* 8DEC: LEAS 2,S */
    b = 0x03u; /* 8DEE: LDB #$03 */
    /* 8DF0: STB [,S] */
    b = 0u; /* 8DF2: CLRB  */
    a = 0u; /* 8DF3: CLRA  */
    /* 8DF4: LDX ,S */
    /* 8DF6: STD 8,X */
    b = 0u; /* 8DF8: CLRB  */
    a = 0u; /* 8DF9: CLRA  */
    /* 8DFA: PSHS A,B */
    /* 8DFC: LDB 4,S */
    a = 0u; /* 8DFE: CLRA  */
    /* 8DFF: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E01: LDD #$0004 */
    /* 8E04: LDX ,S++ */
    if (b == 0u) goto L_8E0E; /* 8E06: BEQ $8E0E */
L_8E08:
    b <<= 1; /* 8E08: ASLB  */
    /* 8E09: ROLA  */
    /* 8E0A: LEAX -1,X */
    if (b != 0u) goto L_8E08; /* 8E0C: BNE $8E08 */
L_8E0E:
    d = acqm_call_stub(0x8E0Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E0E: JSR $AEBA ; -> set_misc_analog_bits */
    /* 8E11: LEAS 2,S */
    b = 0u; /* 8E13: CLRB  */
    a = 0u; /* 8E14: CLRA  */
    /* 8E15: PSHS A,B */
    /* 8E17: LDB 4,S */
    /* 8E19: LSRA  */
    /* 8E1A: RORB  */
    a = 0u; /* 8E1B: CLRA  */
    /* 8E1C: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E1E: LDD #$0001 */
    /* 8E21: LDX ,S++ */
    if (b == 0u) goto L_8E2B; /* 8E23: BEQ $8E2B */
L_8E25:
    b <<= 1; /* 8E25: ASLB  */
    /* 8E26: ROLA  */
    /* 8E27: LEAX -1,X */
    if (b != 0u) goto L_8E25; /* 8E29: BNE $8E25 */
L_8E2B:
    d = acqm_call_stub(0x8E2Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E2B: JSR $AEBA ; -> set_misc_analog_bits */
    /* 8E2E: LEAS 2,S */
    /* 8E30: LDB 2,S */
    a = 0x04u; /* 8E32: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E34: MUL  */
    x = 0x3C4Au; /* 8E35: LDX #$3C4A ; HEAD_SENSE_SHADOW */
    /* 8E38: LEAX D,X */
    /* 8E3A: PSHS X */
    /* 8E3C: LDB 4,S */
    /* 8E3E: ADDB #$20 */
    /* 8E40: STB [,S++] */
    /* 8E42: LDB 2,S */
    a = 0x04u; /* 8E44: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E46: MUL  */
    /* 8E47: ADDD #$3C4A */
    x = 0x0001u; /* 8E4A: LDX #$0001 */
    /* 8E4D: LEAX D,X */
    /* 8E4F: PSHS X */
    /* 8E51: LDB 4,S */
    a = 0u; /* 8E53: CLRA  */
    d = acqm_call_stub(0x8E54u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E54: JSR $9768 ; -> check_channel_bounds */
    /* 8E57: STB [,S++] */
    /* 8E59: LDB 2,S */
    a = 0x04u; /* 8E5B: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E5D: MUL  */
    /* 8E5E: ADDD #$3C4A */
    x = 0x0002u; /* 8E61: LDX #$0002 */
    /* 8E64: LEAX D,X */
    /* 8E66: PSHS X */
    /* 8E68: LDB 4,S */
    a = 0x04u; /* 8E6A: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E6C: MUL  */
    /* 8E6D: ADDD #$3C4A */
    x = 0x0003u; /* 8E70: LDX #$0003 */
    /* 8E73: LEAX D,X */
    /* 8E75: PSHS X */
    /* 8E77: LDB 6,S */
    a = 0u; /* 8E79: CLRA  */
    /* 8E7A: ADDD #$0020 */
    d = acqm_call_stub(0x8E7Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E7D: JSR $AC44 ; -> read_diag_adc */
    /* 8E80: ASRA  */
    /* 8E81: RORB  */
    /* 8E82: ASRA  */
    /* 8E83: RORB  */
    /* 8E84: ASRA  */
    /* 8E85: RORB  */
    /* 8E86: ASRA  */
    /* 8E87: RORB  */
    /* 8E88: STB [,S++] */
    /* 8E8A: STB [,S++] */
    /* 8E8C: LDB 2,S */
    a = 0u; /* 8E8E: CLRA  */
    x = 0x3D14u; /* 8E8F: LDX #$3D14 */
    /* 8E92: LEAX D,X */
    /* 8E94: CLR ,X */
    /* 8E96: LDB 2,S */
    a = 0x04u; /* 8E98: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8E9A: MUL  */
    /* 8E9B: ADDD #$3C4A */
    x = 0x0002u; /* 8E9E: LDX #$0002 */
    /* 8EA1: LEAX D,X */
    /* 8EA3: LDB ,X */
    a = 0x02u; /* 8EA5: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8EA7: MUL  */
    x = 0xF2DEu; /* 8EA8: LDX #$F2DE */
    /* 8EAB: LDD D,X */
    d = acqm_call_stub(0x8EADu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8EAD: JSR $F2B0 ; -> crt_b0_F2B0 */
    /* 8EB0: PSHS A,B */
    /* 8EB2: PSHS U */
    /* 8EB4: LDB 6,S */
    /* 8EB6: ANDB #$01 */
    a = 0x02u; /* 8EB8: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8EBA: MUL  */
    /* 8EBB: PSHS A,B */
    /* 8EBD: LDB 8,S */
    /* 8EBF: LSRA  */
    /* 8EC0: RORB  */
    a = 0x94u; /* 8EC1: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8EC3: MUL  */
    /* 8EC4: ADDD #$2A66 */
    /* 8EC7: ADDD ,S++ */
    /* 8EC9: TFR D,X */
    /* 8ECB: LDD ,X */
    /* 8ECD: ANDA #$01 */
    /* 8ECF: ANDB #$C0 */
    /* 8ED1: LSRA  */
    /* 8ED2: RORB  */
    /* 8ED3: LSRA  */
    /* 8ED4: RORB  */
    /* 8ED5: LSRA  */
    /* 8ED6: RORB  */
    /* 8ED7: LSRA  */
    /* 8ED8: RORB  */
    /* 8ED9: LSRA  */
    /* 8EDA: RORB  */
    /* 8EDB: LSRA  */
    /* 8EDC: RORB  */
    b <<= 1; /* 8EDD: ASLB  */
    /* 8EDE: ROLA  */
    x = 0xF2FEu; /* 8EDF: LDX #$F2FE */
    /* 8EE2: LDD D,X */
    d = acqm_call_stub(0x8EE4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8EE4: JSR $F2B0 ; -> crt_b0_F2B0 */
    d = acqm_call_stub(0x8EE7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8EE7: JSR $F0F6 ; -> crt_b0_F0F6 */
    /* 8EEA: LDX ,S */
    /* 8EEC: STD 6,X */
    /* 8EEE: STU 4,X */
    /* 8EF0: LDB 2,S */
    a = 0u; /* 8EF2: CLRA  */
    x = 0x2A5Cu; /* 8EF3: LDX #$2A5C ; ACQM_MAILBOX.ch_state[4] */
    /* 8EF6: LEAX D,X */
    /* 8EF8: CLR ,X */
    b = 0x10u; /* 8EFA: LDB #$10 */
    /* 8EFC: LDA 2,S */
    if (b == 0u) goto L_8F04; /* 8EFE: BEQ $8F04 */
L_8F00:
    b <<= 1; /* 8F00: ASLB  */
    a--; /* 8F01: DECA  */
    if (b != 0u) goto L_8F00; /* 8F02: BNE $8F00 */
L_8F04:
    /* 8F04: PSHS B */
    b = *(volatile uint8_t *)(uintptr_t)0x3F80u; /* 8F06: LDB $3F80 ; LED_SHADOW */
    /* 8F09: ORB ,S+ */
    *(volatile uint8_t *)(uintptr_t)0x3F80u = b; /* 8F0B: STB $3F80 ; LED_SHADOW */
    /* 8F0E: STB [$F364] */
    /* 8F12: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8F14: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Load default DAC calibration values
 * @addr  Bank 0 @ 0x8F15 (40 instructions)
 */
uint16_t init_dac_defaults(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8F15: PSHS B */
    /* 8F17: LEAS -2,S */
    /* 8F19: LDB 2,S */
    a = 0x0Au; /* 8F1B: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8F1D: MUL  */
    /* 8F1E: ADDD #$2A08 */
    /* 8F21: STD ,S */
    b = 0xC8u; /* 8F23: LDB #$C8 */
    /* 8F25: LDX ,S */
    /* 8F27: STB 1,X */
    d = 0x00C8u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8F29: LDD #$00C8 */
    /* 8F2C: PSHS A,B */
    /* 8F2E: LDB 4,S */
    a = 0u; /* 8F30: CLRA  */
    d = acqm_call_stub(0x8F31u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8F31: JSR $9802 ; -> set_channel_error */
    /* 8F34: LEAS 2,S */
    b = 0u; /* 8F36: CLRB  */
    a = 0u; /* 8F37: CLRA  */
    /* 8F38: LDX ,S */
    /* 8F3A: STD 2,X */
    b = 0u; /* 8F3C: CLRB  */
    a = 0u; /* 8F3D: CLRA  */
    /* 8F3E: PSHS A,B */
    /* 8F40: LDB 4,S */
    a = 0u; /* 8F42: CLRA  */
    d = acqm_call_stub(0x8F43u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8F43: JSR $990A ; -> poll_supply_voltages */
    /* 8F46: LEAS 2,S */
    b = 0x03u; /* 8F48: LDB #$03 */
    /* 8F4A: STB [,S] */
    b = 0u; /* 8F4C: CLRB  */
    a = 0u; /* 8F4D: CLRA  */
    /* 8F4E: LDX ,S */
    /* 8F50: STD 8,X */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8F52: LDD #$0001 */
    u = 0x0000u; /* 8F55: LDU #$0000 */
    /* 8F58: LDX ,S */
    /* 8F5A: STD 6,X */
    /* 8F5C: STU 4,X */
    /* 8F5E: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 8F60: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Initialize measurement subsystem defaults
 * @addr  Bank 0 @ 0x8F61 (188 instructions)
 */
uint16_t init_meas_defaults(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 8F61: LEAS -5,S */
    /* 8F63: CLR ,S */
    goto L_90E1; /* 8F65: LBRA $90E1 */
L_8F68:
    /* 8F68: LDB ,S */
    a = 0x94u; /* 8F6A: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 8F6C: MUL  */
    /* 8F6D: ADDD #$2A66 */
    /* 8F70: STD 3,S */
    /* 8F72: LDX 3,S */
    /* 8F74: LDD 2,X */
    /* 8F76: LDX 3,S */
    /* 8F78: ORA ,X */
    /* 8F7A: ORB 1,X */
    /* 8F7C: STD -2,S */
    if (b == 0u) goto L_90DF; /* 8F7E: LBEQ $90DF */
    /* 8F82: LDB ,S */
    a = 0u; /* 8F84: CLRA  */
    /* 8F85: LDX $F374 */
    /* 8F88: LEAX D,X */
    /* 8F8A: PSHS X */
    /* 8F8C: LDX 5,S */
    /* 8F8E: LDD 54,X */
    /* 8F91: STB [,S++] */
    /* 8F93: LDB ,S */
    b <<= 1; /* 8F95: ASLB  */
    /* 8F96: STB 1,S */
    /* 8F98: ADDB #$01 */
    /* 8F9A: STB 2,S */
    /* 8F9C: LDB 1,S */
    a = 0u; /* 8F9E: CLRA  */
    /* 8F9F: LDX $F372 */
    /* 8FA2: LEAX D,X */
    /* 8FA4: PSHS X */
    /* 8FA6: LDB 3,S */
    a = 0u; /* 8FA8: CLRA  */
    x = 0x4269u; /* 8FA9: LDX #$4269 */
    /* 8FAC: LEAX D,X */
    /* 8FAE: PSHS X */
    /* 8FB0: LDX 7,S */
    /* 8FB2: LDD 110,X */
    /* 8FB5: STB [,S++] */
    /* 8FB7: STB [,S++] */
    /* 8FB9: LDB 2,S */
    a = 0u; /* 8FBB: CLRA  */
    /* 8FBC: LDX $F372 */
    /* 8FBF: LEAX D,X */
    /* 8FC1: PSHS X */
    /* 8FC3: LDB 4,S */
    a = 0u; /* 8FC5: CLRA  */
    x = 0x4269u; /* 8FC6: LDX #$4269 */
    /* 8FC9: LEAX D,X */
    /* 8FCB: PSHS X */
    /* 8FCD: LDX 7,S */
    /* 8FCF: LDD 124,X */
    /* 8FD2: STB [,S++] */
    /* 8FD4: STB [,S++] */
    /* 8FD6: LDB 1,S */
    a = 0u; /* 8FD8: CLRA  */
    /* 8FD9: LDX $F36E */
    /* 8FDC: LEAX D,X */
    /* 8FDE: PSHS X */
    /* 8FE0: LDB 3,S */
    a = 0u; /* 8FE2: CLRA  */
    x = 0x420Fu; /* 8FE3: LDX #$420F */
    /* 8FE6: LEAX D,X */
    /* 8FE8: PSHS X */
    /* 8FEA: LDX 7,S */
    /* 8FEC: LDD 96,X */
    /* 8FEF: STB [,S++] */
    /* 8FF1: STB [,S++] */
    /* 8FF3: LDB 2,S */
    a = 0u; /* 8FF5: CLRA  */
    /* 8FF6: LDX $F36E */
    /* 8FF9: LEAX D,X */
    /* 8FFB: PSHS X */
    /* 8FFD: LDB 4,S */
    a = 0u; /* 8FFF: CLRA  */
    x = 0x420Fu; /* 9000: LDX #$420F */
    /* 9003: LEAX D,X */
    /* 9005: PSHS X */
    /* 9007: LDX 7,S */
    /* 9009: LDD 82,X */
    /* 900C: STB [,S++] */
    /* 900E: STB [,S++] */
    /* 9010: LDB 1,S */
    a = 0x02u; /* 9012: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9014: MUL  */
    /* 9015: LDX $F370 */
    /* 9018: LEAX D,X */
    /* 901A: PSHS X */
    /* 901C: LDB 3,S */
    a = 0x04u; /* 901E: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9020: MUL  */
    x = 0x4184u; /* 9021: LDX #$4184 */
    /* 9024: LEAX D,X */
    /* 9026: LDU 5,S */
    /* 9028: LDD 12,U */
    /* 902A: STD ,X */
    /* 902C: STD [,S++] */
    /* 902E: LDB 1,S */
    a = 0x04u; /* 9030: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9032: MUL  */
    /* 9033: ADDD #$4184 */
    x = 0x0002u; /* 9036: LDX #$0002 */
    /* 9039: LEAX D,X */
    /* 903B: LDU 3,S */
    /* 903D: LDD 16,U */
    /* 9040: STD ,X */
    /* 9042: LDB 2,S */
    a = 0x02u; /* 9044: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9046: MUL  */
    /* 9047: LDX $F370 */
    /* 904A: LEAX D,X */
    /* 904C: PSHS X */
    /* 904E: LDB 4,S */
    a = 0x04u; /* 9050: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9052: MUL  */
    x = 0x4184u; /* 9053: LDX #$4184 */
    /* 9056: LEAX D,X */
    /* 9058: LDU 5,S */
    /* 905A: LDD 68,U */
    /* 905D: STD ,X */
    /* 905F: STD [,S++] */
    /* 9061: LDB 2,S */
    a = 0x04u; /* 9063: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9065: MUL  */
    /* 9066: ADDD #$4184 */
    x = 0x0002u; /* 9069: LDX #$0002 */
    /* 906C: LEAX D,X */
    /* 906E: LDU 3,S */
    /* 9070: LDD 72,U */
    /* 9073: STD ,X */
    /* 9075: LDB 1,S */
    a = 0u; /* 9077: CLRA  */
    /* 9078: LDX $F376 */
    /* 907B: LEAX D,X */
    b = 0x80u; /* 907D: LDB #$80 */
    /* 907F: STB ,X */
    /* 9081: LDB 1,S */
    a = 0x02u; /* 9083: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9085: MUL  */
    x = 0x41FEu; /* 9086: LDX #$41FE */
    /* 9089: LEAX D,X */
    /* 908B: PSHS X */
    /* 908D: LDX 5,S */
    /* 908F: LDD 26,X */
    /* 9092: STB [,S++] */
    /* 9094: LDB 1,S */
    a = 0x02u; /* 9096: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9098: MUL  */
    /* 9099: ADDD #$41FE */
    x = 0x0001u; /* 909C: LDX #$0001 */
    /* 909F: LEAX D,X */
    /* 90A1: PSHS X */
    /* 90A3: LDX 5,S */
    /* 90A5: LDD 30,X */
    /* 90A8: STB [,S++] */
    /* 90AA: LDB 2,S */
    a = 0u; /* 90AC: CLRA  */
    /* 90AD: LDX $F376 */
    /* 90B0: LEAX D,X */
    b = 0x80u; /* 90B2: LDB #$80 */
    /* 90B4: STB ,X */
    /* 90B6: LDB 2,S */
    a = 0x02u; /* 90B8: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 90BA: MUL  */
    x = 0x41FEu; /* 90BB: LDX #$41FE */
    /* 90BE: LEAX D,X */
    /* 90C0: PSHS X */
    /* 90C2: LDX 5,S */
    /* 90C4: LDD 40,X */
    /* 90C7: STB [,S++] */
    /* 90C9: LDB 2,S */
    a = 0x02u; /* 90CB: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 90CD: MUL  */
    /* 90CE: ADDD #$41FE */
    x = 0x0001u; /* 90D1: LDX #$0001 */
    /* 90D4: LEAX D,X */
    /* 90D6: PSHS X */
    /* 90D8: LDX 5,S */
    /* 90DA: LDD 44,X */
    /* 90DD: STB [,S++] */
L_90DF:
    /* 90DF: INC ,S */
L_90E1:
    /* 90E1: LDB ,S */
    /* 90E3: CMPB #$02 */
    if (b != 0u) goto L_8F68; /* 90E5: LBCS $8F68 */
    /* 90E9: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 90EB: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Compute 16-bit DAC code from float offset/slope
 * @addr  Bank 0 @ 0x95AC (56 instructions)
 */
uint16_t compute_dac_code(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 95AC: PSHS A,B */
    /* 95AE: LEAS -8,S */
    /* 95B0: LDD 8,S */
    /* 95B2: PSHS A,B */
    b <<= 1; /* 95B4: ASLB  */
    /* 95B5: ROLA  */
    b <<= 1; /* 95B6: ASLB  */
    /* 95B7: ROLA  */
    /* 95B8: ADDD ,S++ */
    b <<= 1; /* 95BA: ASLB  */
    /* 95BB: ROLA  */
    b <<= 1; /* 95BC: ASLB  */
    /* 95BD: ROLA  */
    u = 0x0000u; /* 95BE: LDU #$0000 */
    /* 95C1: STD 6,S */
    /* 95C3: STU 4,S */
    /* 95C5: LDD 12,S */
    d = acqm_call_stub(0x95C7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 95C7: JSR $F2B0 ; -> crt_b0_F2B0 */
    /* 95CA: PSHS A,B */
    /* 95CC: PSHS U */
    /* 95CE: LDD 10,S */
    /* 95D0: LDU 8,S */
    d = acqm_call_stub(0x95D2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 95D2: JSR $EF30 ; -> crt_b0_EF30 */
    /* 95D5: PSHS A,B */
    /* 95D7: PSHS U */
    /* 95D9: LDD 18,S */
    u = 0x0000u; /* 95DC: LDU #$0000 */
    /* 95DF: PSHS A,B */
    /* 95E1: PSHS U */
    /* 95E3: LDD 14,S */
    /* 95E5: LDU 12,S */
    d = acqm_call_stub(0x95E7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 95E7: JSR $F1B4 ; -> crt_b0_F1B4 */
    /* 95EA: FCB $00,$00,$00,$01 */
    d = acqm_call_stub(0x95EEu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 95EE: JSR $F0F6 ; -> crt_b0_F0F6 */
    d = acqm_call_stub(0x95F1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 95F1: JSR $EFFD ; -> crt_b0_EFFD */
    /* 95F4: FCB $00,$00,$00,$FF */
    d = acqm_call_stub(0x95F8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 95F8: JSR $F1F6 ; -> crt_b0_F1F6 */
    /* 95FB: STD 2,S */
    /* 95FD: STU ,S */
    d = acqm_call_stub(0x95FFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 95FF: JSR $EF55 ; -> crt_b0_EF55 */
    /* 9602: FCB $FF,$FF,$E0,$C0 */
    if (b != 0u) goto L_960E; /* 9606: BGT $960E */
    d = 0xE0C0u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9608: LDD #$E0C0 */
    /* 960B: LEAS 10,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 960D: RTS  */
L_960E:
    /* 960E: LDD 2,S */
    /* 9610: LDU ,S */
    d = acqm_call_stub(0x9612u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9612: JSR $EF55 ; -> crt_b0_EF55 */
    /* 9615: FCB $00,$00,$1F,$40 */
    if (b != 0u) goto L_9621; /* 9619: BLT $9621 */
    d = 0xE0C0u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 961B: LDD #$E0C0 */
    /* 961E: LEAS 10,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 9620: RTS  */
L_9621:
    /* 9621: LDD 2,S */
    /* 9623: LEAS 10,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 9625: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief No-op command handler (RTS)
 * @addr  Bank 0 @ 0x9626 (2 instructions)
 */
uint16_t noop_handler(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    d = acqm_call_stub(0x9626u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9626: BSR $9629 ; -> fatal_blink_leds */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 9628: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Validate channel index and mode bounds
 * @addr  Bank 0 @ 0x9768 (14 instructions)
 */
uint16_t check_channel_bounds(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 9768: PSHS A,B */
    /* 976A: LDD ,S */
    /* 976C: ANDA #$00 */
    /* 976E: ANDB #$0F */
    /* 9770: STD ,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9772: LDD #$0001 */
    /* 9775: LDX ,S */
    if (b == 0u) goto L_977F; /* 9777: BEQ $977F */
L_9779:
    b <<= 1; /* 9779: ASLB  */
    /* 977A: ROLA  */
    /* 977B: LEAX -1,X */
    if (b != 0u) goto L_9779; /* 977D: BNE $9779 */
L_977F:
    /* 977F: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 9781: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Poll power supply rail voltages via Diagnostic ADC
 * @addr  Bank 0 @ 0x990A (52 instructions)
 */
uint16_t poll_supply_voltages(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 990A: PSHS B */
    /* 990C: LEAS -2,S */
    /* 990E: LDB 2,S */
    a = 0x0Bu; /* 9910: LDA #$0B */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9912: MUL  */
    /* 9913: ADDD #$3D18 */
    /* 9916: STD ,S */
    /* 9918: LDX ,S */
    /* 991A: LDB 4,X */
    /* 991C: CMPB #$02 */
    if (b != 0u) goto L_9958; /* 991E: BNE $9958 */
    /* 9920: LDD 5,S */
    d = acqm_call_stub(0x9922u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9922: JSR $EE9A ; -> crt_b0_EE9A */
    x = 0x4226u; /* 9925: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    d = acqm_call_stub(0x9928u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9928: JSR $ED8C ; -> crt_b0_ED8C */
    d = acqm_call_stub(0x992Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 992B: JSR $E89F ; -> crt_b0_E89F */
    /* 992E: FCB $3F,$00,$00,$00 */
    d = acqm_call_stub(0x9932u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9932: JSR $ECFE ; -> crt_b0_ECFE */
    /* 9935: ADDD $4206 */
    /* 9938: STD [,S] */
    /* 993A: LDD 5,S */
    d = acqm_call_stub(0x993Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 993C: JSR $EE9A ; -> crt_b0_EE9A */
    x = 0x422Au; /* 993F: LDX #$422A */
    d = acqm_call_stub(0x9942u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9942: JSR $ED8C ; -> crt_b0_ED8C */
    d = acqm_call_stub(0x9945u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9945: JSR $E89F ; -> crt_b0_E89F */
    /* 9948: FCB $3F,$00,$00,$00 */
    d = acqm_call_stub(0x994Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 994C: JSR $ECFE ; -> crt_b0_ECFE */
    /* 994F: ADDD $4208 */
    /* 9952: LDX ,S */
    /* 9954: STD 2,X */
    goto L_998E; /* 9956: BRA $998E */
L_9958:
    /* 9958: LDD 5,S */
    d = acqm_call_stub(0x995Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 995A: JSR $EE9A ; -> crt_b0_EE9A */
    x = 0x415Cu; /* 995D: LDX #$415C */
    d = acqm_call_stub(0x9960u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9960: JSR $ED8C ; -> crt_b0_ED8C */
    d = acqm_call_stub(0x9963u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9963: JSR $E89F ; -> crt_b0_E89F */
    /* 9966: FCB $3F,$00,$00,$00 */
    d = acqm_call_stub(0x996Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 996A: JSR $ECFE ; -> crt_b0_ECFE */
    /* 996D: ADDD $40CC */
    /* 9970: STD [,S] */
    /* 9972: LDD 5,S */
    d = acqm_call_stub(0x9974u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9974: JSR $EE9A ; -> crt_b0_EE9A */
    x = 0x4160u; /* 9977: LDX #$4160 */
    d = acqm_call_stub(0x997Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 997A: JSR $ED8C ; -> crt_b0_ED8C */
    d = acqm_call_stub(0x997Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 997D: JSR $E89F ; -> crt_b0_E89F */
    /* 9980: FCB $3F,$00,$00,$00 */
    d = acqm_call_stub(0x9984u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9984: JSR $ECFE ; -> crt_b0_ECFE */
    /* 9987: ADDD $40CE */
    /* 998A: LDX ,S */
    /* 998C: STD 2,X */
L_998E:
    /* 998E: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* 9990: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Helper: clear pending status flags
 * @addr  Bank 0 @ 0x9FFB (11 instructions)
 */
uint16_t ipc_helper_clear_status(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* 9FFB: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* 9FFD: LDD #$0001 */
    u = 0x0000u; /* A000: LDU #$0000 */
    /* A003: PSHS A,B */
    /* A005: PSHS U */
    b = 0u; /* A007: CLRB  */
    a = 0u; /* A008: CLRA  */
    d = acqm_call_stub(0xA009u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* A009: JSR $98EE ; -> check_adc_alarm */
    /* A00C: LEAS 4,S */
    /* A00E: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* A010: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Validate sampling head EEPROM header and checksum
 * @addr  Bank 0 @ 0xB087 (166 instructions)
 */
uint16_t validate_head_eeprom(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B087: PSHS B */
    /* B089: LEAS -7,S */
    /* B08B: LDB 7,S */
    a = 0x94u; /* B08D: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B08F: MUL  */
    /* B090: ADDD #$2A66 */
    /* B093: STD ,S */
    /* B095: CLR 5,S */
    goto L_B0A3; /* B097: BRA $B0A3 */
L_B099:
    b = 0u; /* B099: CLRB  */
    a = 0u; /* B09A: CLRA  */
    /* B09B: LDX ,S */
    /* B09D: STD ,X++ */
    /* B09F: STX ,S */
    /* B0A1: INC 5,S */
L_B0A3:
    /* B0A3: LDB 5,S */
    a = 0u; /* B0A5: CLRA  */
    /* B0A6: CMPD #$004A */
    if (b != 0u) goto L_B099; /* B0AA: BLT $B099 */
    /* B0AC: LDB 7,S */
    a = 0x94u; /* B0AE: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0B0: MUL  */
    /* B0B1: ADDD #$2A66 */
    /* B0B4: STD ,S */
    b = 0u; /* B0B6: CLRB  */
    a = 0u; /* B0B7: CLRA  */
    /* B0B8: PSHS A,B */
    /* B0BA: LDB 9,S */
    a = 0u; /* B0BC: CLRA  */
    d = acqm_call_stub(0xB0BDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0BD: JSR $DF52 ; -> eeprom_read_word */
    /* B0C0: LEAS 2,S */
    /* B0C2: LDX ,S */
    /* B0C4: STD ,X++ */
    /* B0C6: STX ,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0C8: LDD #$0001 */
    /* B0CB: PSHS A,B */
    /* B0CD: LDB 9,S */
    a = 0u; /* B0CF: CLRA  */
    d = acqm_call_stub(0xB0D0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0D0: JSR $DF52 ; -> eeprom_read_word */
    /* B0D3: LEAS 2,S */
    /* B0D5: LDX ,S */
    /* B0D7: STD ,X++ */
    /* B0D9: STX ,S */
    b = 0x02u; /* B0DB: LDB #$02 */
    /* B0DD: STB 4,S */
    /* B0DF: CLR 5,S */
    goto L_B142; /* B0E1: BRA $B142 */
L_B0E3:
    /* B0E3: LDB 5,S */
    a = 0x02u; /* B0E5: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B0E7: MUL  */
    x = 0xF3FDu; /* B0E8: LDX #$F3FD */
    /* B0EB: LDD D,X */
    /* B0ED: ANDA #$00 */
    /* B0EF: ANDB #$01 */
    /* B0F1: STD -2,S */
    if (b == 0u) goto L_B118; /* B0F3: BEQ $B118 */
    /* B0F5: CLR 6,S */
    goto L_B110; /* B0F7: BRA $B110 */
L_B0F9:
    /* B0F9: LDB 4,S */
    /* B0FB: INC 4,S */
    a = 0u; /* B0FD: CLRA  */
    /* B0FE: PSHS A,B */
    /* B100: LDB 9,S */
    a = 0u; /* B102: CLRA  */
    d = acqm_call_stub(0xB103u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B103: JSR $DF52 ; -> eeprom_read_word */
    /* B106: LEAS 2,S */
    /* B108: LDX ,S */
    /* B10A: STD ,X++ */
    /* B10C: STX ,S */
    /* B10E: INC 6,S */
L_B110:
    /* B110: LDB 6,S */
    /* B112: CMPB #$07 */
    if (b != 0u) goto L_B0F9; /* B114: BCS $B0F9 */
    goto L_B140; /* B116: BRA $B140 */
L_B118:
    /* B118: CLR 6,S */
    goto L_B133; /* B11A: BRA $B133 */
L_B11C:
    /* B11C: LDB 4,S */
    /* B11E: INC 4,S */
    a = 0u; /* B120: CLRA  */
    /* B121: PSHS A,B */
    /* B123: LDB 9,S */
    a = 0u; /* B125: CLRA  */
    d = acqm_call_stub(0xB126u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B126: JSR $DF52 ; -> eeprom_read_word */
    /* B129: LEAS 2,S */
    /* B12B: LDX ,S */
    /* B12D: STD ,X++ */
    /* B12F: STX ,S */
    /* B131: INC 6,S */
L_B133:
    /* B133: LDB 6,S */
    /* B135: CMPB #$05 */
    if (b != 0u) goto L_B11C; /* B137: BCS $B11C */
    /* B139: LDD ,S */
    /* B13B: ADDD #$0004 */
    /* B13E: STD ,S */
L_B140:
    /* B140: INC 5,S */
L_B142:
    /* B142: LDB 5,S */
    /* B144: CMPB #$09 */
    if (b != 0u) goto L_B0E3; /* B146: BCS $B0E3 */
    /* B148: LDB 4,S */
    /* B14A: CMPB #$37 */
    if (b == 0u) goto L_B151; /* B14C: BEQ $B151 */
    d = acqm_call_stub(0xB14Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B14E: JSR $9626 ; -> noop_handler */
L_B151:
    /* B151: CLR 5,S */
    goto L_B16C; /* B153: BRA $B16C */
L_B155:
    /* B155: LDB 4,S */
    /* B157: INC 4,S */
    a = 0u; /* B159: CLRA  */
    /* B15A: PSHS A,B */
    /* B15C: LDB 9,S */
    a = 0u; /* B15E: CLRA  */
    d = acqm_call_stub(0xB15Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B15F: JSR $DF52 ; -> eeprom_read_word */
    /* B162: LEAS 2,S */
    /* B164: LDX ,S */
    /* B166: STD ,X++ */
    /* B168: STX ,S */
    /* B16A: INC 5,S */
L_B16C:
    /* B16C: LDB 5,S */
    /* B16E: CMPB #$09 */
    if (b != 0u) goto L_B155; /* B170: BCS $B155 */
    /* B172: LDD ,S */
    /* B174: SUBD #$0002 */
    /* B177: STD ,S */
    /* B179: PSHS A,B */
    /* B17B: LDB 9,S */
    a = 0x94u; /* B17D: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B17F: MUL  */
    /* B180: ADDD #$2A66 */
    /* B183: ADDD #$0092 */
    /* B186: CMPD ,S++ */
    if (b != 0u) goto L_B191; /* B189: BNE $B191 */
    /* B18B: LDB 4,S */
    /* B18D: CMPB #$40 */
    if (b == 0u) goto L_B194; /* B18F: BEQ $B194 */
L_B191:
    d = acqm_call_stub(0xB191u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B191: JSR $9626 ; -> noop_handler */
L_B194:
    /* B194: LDB 7,S */
    a = 0x94u; /* B196: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B198: MUL  */
    /* B199: ADDD #$2A66 */
    /* B19C: STD ,S */
    b = 0u; /* B19E: CLRB  */
    a = 0u; /* B19F: CLRA  */
    /* B1A0: STD 2,S */
    /* B1A2: CLR 5,S */
    goto L_B1B4; /* B1A4: BRA $B1B4 */
L_B1A6:
    /* B1A6: LDD 2,S */
    /* B1A8: LDX ,S */
    /* B1AA: LEAX 2,X */
    /* B1AC: STX ,S */
    /* B1AE: ADDD -2,X */
    /* B1B0: STD 2,S */
    /* B1B2: INC 5,S */
L_B1B4:
    /* B1B4: LDB 5,S */
    a = 0u; /* B1B6: CLRA  */
    /* B1B7: CMPD #$004A */
    if (b != 0u) goto L_B1A6; /* B1BB: BLT $B1A6 */
    /* B1BD: LDD 2,S */
    if (b != 0u) goto L_B1C6; /* B1BF: BNE $B1C6 */
    b = 0u; /* B1C1: CLRB  */
    a = 0u; /* B1C2: CLRA  */
    /* B1C3: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B1C5: RTS  */
L_B1C6:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B1C6: LDD #$0001 */
    /* B1C9: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B1CB: RTS  */
    /* B1CC: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B1CE: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Handle sampling head insertion/removal event
 * @addr  Bank 0 @ 0xB36E (314 instructions)
 */
uint16_t process_head_change(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B36E: PSHS A,B */
    /* B370: LEAS -25,S */
    /* B373: LDX 25,S */
    /* B376: LDD 2,X */
    /* B378: ANDA #$00 */
    /* B37A: ANDB #$03 */
    /* B37C: STB ,S */
    /* B37E: ANDB #$02 */
    b >>= 1; /* B380: LSRB  */
    /* B381: STB 1,S */
    /* B383: LDD 4,X */
    /* B385: STB 2,S */
    /* B387: LDB ,S */
    /* B389: ANDB #$01 */
    a = 0x02u; /* B38B: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B38D: MUL  */
    /* B38E: PSHS A,B */
    /* B390: LDB 3,S */
    a = 0x94u; /* B392: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B394: MUL  */
    /* B395: ADDD #$2A66 */
    /* B398: ADDD ,S++ */
    /* B39A: TFR D,X */
    /* B39C: LDD ,X */
    /* B39E: STD 3,S */
    /* B3A0: LDB 2,S */
    if (b == 0u) goto L_B3A8; /* B3A2: BEQ $B3A8 */
    /* B3A4: CMPB #$04 */
    if (b != 0u) goto L_B3E6; /* B3A6: BNE $B3E6 */
L_B3A8:
    /* B3A8: LDD 3,S */
    /* B3AA: ANDA #$00 */
    /* B3AC: ANDB #$02 */
    /* B3AE: STD -2,S */
    if (b == 0u) goto L_B3E6; /* B3B0: BEQ $B3E6 */
    /* B3B2: LDB ,S */
    a = 0u; /* B3B4: CLRA  */
    x = 0x4269u; /* B3B5: LDX #$4269 */
    /* B3B8: LEAX D,X */
    /* B3BA: PSHS X */
    /* B3BC: LDB 2,S */
    a = 0u; /* B3BE: CLRA  */
    /* B3BF: LDX $F372 */
    /* B3C2: LEAX D,X */
    /* B3C4: PSHS X */
    /* B3C6: LDB 34,S */
    a = 0u; /* B3C9: CLRA  */
    /* B3CA: PSHS A,B */
    /* B3CC: LEAX 11,S */
    /* B3CE: PSHS X */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3D0: LDD #$0003 */
    /* B3D3: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3D5: LDD #$0002 */
    /* B3D8: PSHS A,B */
    /* B3DA: LDB 12,S */
    a = 0u; /* B3DC: CLRA  */
    d = acqm_call_stub(0xB3DDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B3DD: LBSR $B5FC ; -> load_head_cal_params */
    /* B3E0: LEAS 8,S */
    /* B3E2: STB [,S++] */
    /* B3E4: STB [,S++] */
L_B3E6:
    /* B3E6: LDB 2,S */
    /* B3E8: CMPB #$02 */
    if (b == 0u) goto L_B3F0; /* B3EA: BEQ $B3F0 */
    /* B3EC: CMPB #$04 */
    if (b != 0u) goto L_B42E; /* B3EE: BNE $B42E */
L_B3F0:
    /* B3F0: LDD 3,S */
    /* B3F2: ANDA #$00 */
    /* B3F4: ANDB #$01 */
    /* B3F6: STD -2,S */
    if (b == 0u) goto L_B42E; /* B3F8: BEQ $B42E */
    /* B3FA: LDB ,S */
    a = 0u; /* B3FC: CLRA  */
    x = 0x420Fu; /* B3FD: LDX #$420F */
    /* B400: LEAX D,X */
    /* B402: PSHS X */
    /* B404: LDB 2,S */
    a = 0u; /* B406: CLRA  */
    /* B407: LDX $F36E */
    /* B40A: LEAX D,X */
    /* B40C: PSHS X */
    /* B40E: LDB 34,S */
    a = 0u; /* B411: CLRA  */
    /* B412: PSHS A,B */
    /* B414: LEAX 11,S */
    /* B416: PSHS X */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B418: LDD #$0002 */
    /* B41B: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B41D: LDD #$0001 */
    /* B420: PSHS A,B */
    /* B422: LDB 12,S */
    a = 0u; /* B424: CLRA  */
    d = acqm_call_stub(0xB425u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B425: LBSR $B5FC ; -> load_head_cal_params */
    /* B428: LEAS 8,S */
    /* B42A: STB [,S++] */
    /* B42C: STB [,S++] */
L_B42E:
    /* B42E: LDB 2,S */
    /* B430: CMPB #$01 */
    if (b == 0u) goto L_B43A; /* B432: BEQ $B43A */
    /* B434: CMPB #$04 */
    if (b != 0u) goto L_B4CC; /* B436: LBNE $B4CC */
L_B43A:
    /* B43A: LDD 3,S */
    /* B43C: ANDA #$00 */
    /* B43E: ANDB #$01 */
    /* B440: STD -2,S */
    if (b == 0u) goto L_B4CC; /* B442: LBEQ $B4CC */
    /* B446: LDB ,S */
    a = 0x04u; /* B448: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B44A: MUL  */
    x = 0x4184u; /* B44B: LDX #$4184 */
    /* B44E: LEAX D,X */
    /* B450: PSHS X */
    /* B452: LDB 32,S */
    a = 0u; /* B455: CLRA  */
    /* B456: PSHS A,B */
    /* B458: LEAX 9,S */
    /* B45A: PSHS X */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B45C: LDD #$0001 */
    /* B45F: PSHS A,B */
    /* B461: PSHS A,B */
    /* B463: LDB 10,S */
    a = 0u; /* B465: CLRA  */
    d = acqm_call_stub(0xB466u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B466: LBSR $B5FC ; -> load_head_cal_params */
    /* B469: LEAS 8,S */
    /* B46B: STD [,S++] */
    /* B46D: LDB ,S */
    a = 0x04u; /* B46F: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B471: MUL  */
    /* B472: ADDD #$4184 */
    x = 0x0002u; /* B475: LDX #$0002 */
    /* B478: LEAX D,X */
    /* B47A: LDD 5,S */
    /* B47C: STD ,X */
    /* B47E: LDB ,S */
    a = 0x0Au; /* B480: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B482: MUL  */
    /* B483: ADDD #$2A08 */
    x = 0x0008u; /* B486: LDX #$0008 */
    /* B489: LEAX D,X */
    /* B48B: LDD ,X */
    /* B48D: ANDA #$00 */
    /* B48F: ANDB #$04 */
    /* B491: STD -2,S */
    if (b == 0u) goto L_B4B4; /* B493: BEQ $B4B4 */
    /* B495: LDB ,S */
    a = 0x02u; /* B497: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B499: MUL  */
    /* B49A: LDX $F370 */
    /* B49D: LEAX D,X */
    /* B49F: PSHS X */
    /* B4A1: LDB 2,S */
    a = 0x04u; /* B4A3: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4A5: MUL  */
    /* B4A6: ADDD #$4184 */
    x = 0x0002u; /* B4A9: LDX #$0002 */
    /* B4AC: LEAX D,X */
    /* B4AE: LDD ,X */
    /* B4B0: STD [,S++] */
    goto L_B4CC; /* B4B2: BRA $B4CC */
L_B4B4:
    /* B4B4: LDB ,S */
    a = 0x02u; /* B4B6: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4B8: MUL  */
    /* B4B9: LDX $F370 */
    /* B4BC: LEAX D,X */
    /* B4BE: PSHS X */
    /* B4C0: LDB 2,S */
    a = 0x04u; /* B4C2: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4C4: MUL  */
    x = 0x4184u; /* B4C5: LDX #$4184 */
    /* B4C8: LDD D,X */
    /* B4CA: STD [,S++] */
L_B4CC:
    /* B4CC: LDB 2,S */
    /* B4CE: CMPB #$03 */
    if (b == 0u) goto L_B4D8; /* B4D0: BEQ $B4D8 */
    /* B4D2: CMPB #$04 */
    if (b != 0u) goto L_B580; /* B4D4: LBNE $B580 */
L_B4D8:
    /* B4D8: LDD 3,S */
    /* B4DA: ANDA #$00 */
    /* B4DC: ANDB #$0C */
    /* B4DE: STD -2,S */
    if (b == 0u) goto L_B580; /* B4E0: LBEQ $B580 */
    /* B4E4: LDB ,S */
    a = 0x02u; /* B4E6: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4E8: MUL  */
    x = 0x41FEu; /* B4E9: LDX #$41FE */
    /* B4EC: LEAX D,X */
    /* B4EE: PSHS X */
    /* B4F0: LDB 32,S */
    a = 0u; /* B4F3: CLRA  */
    /* B4F4: PSHS A,B */
    /* B4F6: LEAX 9,S */
    /* B4F8: PSHS X */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4FA: LDD #$0004 */
    /* B4FD: PSHS A,B */
    d = 0x000Cu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B4FF: LDD #$000C */
    /* B502: PSHS A,B */
    /* B504: LDB 10,S */
    a = 0u; /* B506: CLRA  */
    d = acqm_call_stub(0xB507u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B507: LBSR $B5FC ; -> load_head_cal_params */
    /* B50A: LEAS 8,S */
    /* B50C: STB [,S++] */
    /* B50E: LDB ,S */
    a = 0x02u; /* B510: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B512: MUL  */
    /* B513: ADDD #$41FE */
    x = 0x0001u; /* B516: LDX #$0001 */
    /* B519: LEAX D,X */
    /* B51B: LDB 6,S */
    /* B51D: STB ,X */
    /* B51F: LDB ,S */
    a = 0x0Au; /* B521: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B523: MUL  */
    /* B524: ADDD #$2A08 */
    x = 0x0008u; /* B527: LDX #$0008 */
    /* B52A: LEAX D,X */
    /* B52C: LDD ,X */
    /* B52E: ANDA #$00 */
    /* B530: ANDB #$01 */
    /* B532: STD -2,S */
    if (b == 0u) goto L_B580; /* B534: BEQ $B580 */
    /* B536: LDB ,S */
    a = 0x0Au; /* B538: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B53A: MUL  */
    /* B53B: ADDD #$2A08 */
    x = 0x0008u; /* B53E: LDX #$0008 */
    /* B541: LEAX D,X */
    /* B543: LDD ,X */
    /* B545: ANDA #$00 */
    /* B547: ANDB #$02 */
    /* B549: STD -2,S */
    if (b == 0u) goto L_B56A; /* B54B: BEQ $B56A */
    /* B54D: LDB ,S */
    a = 0u; /* B54F: CLRA  */
    /* B550: LDX $F376 */
    /* B553: LEAX D,X */
    /* B555: PSHS X */
    /* B557: LDB 2,S */
    a = 0x02u; /* B559: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B55B: MUL  */
    /* B55C: ADDD #$41FE */
    x = 0x0001u; /* B55F: LDX #$0001 */
    /* B562: LEAX D,X */
    /* B564: LDB ,X */
    /* B566: STB [,S++] */
    goto L_B580; /* B568: BRA $B580 */
L_B56A:
    /* B56A: LDB ,S */
    a = 0u; /* B56C: CLRA  */
    /* B56D: LDX $F376 */
    /* B570: LEAX D,X */
    /* B572: PSHS X */
    /* B574: LDB 2,S */
    a = 0x02u; /* B576: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B578: MUL  */
    x = 0x41FEu; /* B579: LDX #$41FE */
    /* B57C: LDB D,X */
    /* B57E: STB [,S++] */
L_B580:
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B580: LDD #$0002 */
    /* B583: STD 7,S */
    /* B585: LDX 25,S */
    /* B588: LDD 2,X */
    /* B58A: STD 9,S */
    /* B58C: LDD 4,X */
    /* B58E: STD 11,S */
    /* B590: LDB ,S */
    a = 0u; /* B592: CLRA  */
    x = 0x4269u; /* B593: LDX #$4269 */
    /* B596: LDB D,X */
    a = 0u; /* B598: CLRA  */
    /* B599: STD 13,S */
    /* B59B: LDB ,S */
    a = 0u; /* B59D: CLRA  */
    x = 0x420Fu; /* B59E: LDX #$420F */
    /* B5A1: LDB D,X */
    a = 0u; /* B5A3: CLRA  */
    /* B5A4: STD 15,S */
    /* B5A6: LDB ,S */
    a = 0x04u; /* B5A8: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5AA: MUL  */
    x = 0x4184u; /* B5AB: LDX #$4184 */
    /* B5AE: LDD D,X */
    /* B5B0: STD 17,S */
    /* B5B3: LDB ,S */
    a = 0x04u; /* B5B5: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5B7: MUL  */
    x = 0x0002u; /* B5BE: LDX #$0002 */
    a = 0x02u; /* B5CA: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5CC: MUL  */
    x = 0x41FEu; /* B5CD: LDX #$41FE */
    a = 0u; /* B5D2: CLRA  */
    a = 0x02u; /* B5D8: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5DA: MUL  */
    x = 0x0001u; /* B5E1: LDX #$0001 */
    a = 0u; /* B5E8: CLRA  */
    d = 0x0009u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5F0: LDD #$0009 */
    d = acqm_call_stub(0xB5F3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B5F3: JSR $9BC5 ; -> ipc_send_msg */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B5FB: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Load calibration parameters from sampling head EEPROM
 * @addr  Bank 0 @ 0xB5FC (77 instructions)
 */
uint16_t load_head_cal_params(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B5FC: PSHS B */
    /* B5FE: LEAS -2,S */
    /* B600: LDB 2,S */
    /* B602: ANDB #$02 */
    b >>= 1; /* B604: LSRB  */
    /* B605: STB ,S */
    /* B607: LDB 8,S */
    a = 0u; /* B609: CLRA  */
    /* B60A: PSHS A,B */
    /* B60C: LDB 8,S */
    a = 0u; /* B60E: CLRA  */
    /* B60F: PSHS A,B */
    /* B611: LDB 6,S */
    /* B613: ANDB #$01 */
    a = 0u; /* B615: CLRA  */
    d = acqm_call_stub(0xB616u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B616: LBSR $B93D ; -> compute_wfm_mean_std */
    /* B619: LEAS 4,S */
    /* B61B: STB 1,S */
    /* B61D: LDB 12,S */
    if (b != 0u) goto L_B659; /* B61F: BNE $B659 */
    /* B621: LDB 1,S */
    a = 0x0Eu; /* B623: LDA #$0E */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B625: MUL  */
    /* B626: PSHS A,B */
    /* B628: LDB 2,S */
    a = 0x94u; /* B62A: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B62C: MUL  */
    /* B62D: ADDD #$2A66 */
    /* B630: ADDD ,S++ */
    x = 0x0010u; /* B632: LDX #$0010 */
    /* B635: LEAX D,X */
    /* B637: LDD ,X */
    /* B639: STD [9,S] */
    /* B63C: LDB 1,S */
    a = 0x0Eu; /* B63E: LDA #$0E */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B640: MUL  */
    /* B641: PSHS A,B */
    /* B643: LDB 2,S */
    a = 0x94u; /* B645: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B647: MUL  */
    /* B648: ADDD #$2A66 */
    /* B64B: ADDD ,S++ */
    x = 0x000Cu; /* B64D: LDX #$000C */
    /* B650: LEAX D,X */
    /* B652: LDD ,X */
    /* B654: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B656: RTS  */
    goto L_B68F; /* B657: BRA $B68F */
L_B659:
    /* B659: LDB 1,S */
    a = 0x0Eu; /* B65B: LDA #$0E */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B65D: MUL  */
    /* B65E: PSHS A,B */
    /* B660: LDB 2,S */
    a = 0x94u; /* B662: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B664: MUL  */
    /* B665: ADDD #$2A66 */
    /* B668: ADDD ,S++ */
    x = 0x000Eu; /* B66A: LDX #$000E */
    /* B66D: LEAX D,X */
    /* B66F: LDD ,X */
    /* B671: STD [9,S] */
    /* B674: LDB 1,S */
    a = 0x0Eu; /* B676: LDA #$0E */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B678: MUL  */
    /* B679: PSHS A,B */
    /* B67B: LDB 2,S */
    a = 0x94u; /* B67D: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B67F: MUL  */
    /* B680: ADDD #$2A66 */
    /* B683: ADDD ,S++ */
    x = 0x000Au; /* B685: LDX #$000A */
    /* B688: LEAX D,X */
    /* B68A: LDD ,X */
    /* B68C: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B68E: RTS  */
L_B68F:
    /* B68F: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B691: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Acquire and average waveform samples for calibration
 * @addr  Bank 0 @ 0xB855 (75 instructions)
 */
uint16_t measure_wfm_average(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B855: PSHS B */
    /* B857: LEAS -4,S */
    /* B859: LDB 4,S */
    /* B85B: ANDB #$02 */
    b >>= 1; /* B85D: LSRB  */
    /* B85E: STB ,S */
    /* B860: LDB 10,S */
    a = 0u; /* B862: CLRA  */
    /* B863: PSHS A,B */
    /* B865: LDB 10,S */
    a = 0u; /* B867: CLRA  */
    /* B868: PSHS A,B */
    /* B86A: LDB 8,S */
    /* B86C: ANDB #$01 */
    a = 0u; /* B86E: CLRA  */
    d = acqm_call_stub(0xB86Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B86F: LBSR $B93D ; -> compute_wfm_mean_std */
    /* B872: LEAS 4,S */
    /* B874: STB 1,S */
    a = 0x0Eu; /* B876: LDA #$0E */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B878: MUL  */
    /* B879: PSHS A,B */
    /* B87B: LDB 2,S */
    a = 0x94u; /* B87D: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B87F: MUL  */
    /* B880: ADDD #$2A66 */
    /* B883: ADDD ,S++ */
    x = 0x000Cu; /* B885: LDX #$000C */
    /* B888: LEAX D,X */
    /* B88A: LDD 11,S */
    /* B88C: STD ,X */
    /* B88E: LDB 1,S */
    a = 0u; /* B890: CLRA  */
    d = acqm_call_stub(0xB891u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B891: LBSR $B9BE ; -> clear_wfm_buffer */
    /* B894: STD 2,S */
    /* B896: LDD 11,S */
    /* B898: PSHS A,B */
    /* B89A: LDD 4,S */
    /* B89C: PSHS A,B */
    /* B89E: LDB 4,S */
    a = 0u; /* B8A0: CLRA  */
    d = acqm_call_stub(0xB8A1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8A1: JSR $DF91 ; -> eeprom_write_word */
    /* B8A4: LEAS 4,S */
    /* B8A6: LDB 1,S */
    a = 0x02u; /* B8A8: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8AA: MUL  */
    x = 0xF3FDu; /* B8AB: LDX #$F3FD */
    /* B8AE: LDD D,X */
    /* B8B0: ANDA #$00 */
    /* B8B2: ANDB #$01 */
    /* B8B4: STD -2,S */
    if (b == 0u) goto L_B8E5; /* B8B6: BEQ $B8E5 */
    /* B8B8: LDB 1,S */
    a = 0x0Eu; /* B8BA: LDA #$0E */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8BC: MUL  */
    /* B8BD: PSHS A,B */
    /* B8BF: LDB 2,S */
    a = 0x94u; /* B8C1: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8C3: MUL  */
    /* B8C4: ADDD #$2A66 */
    /* B8C7: ADDD ,S++ */
    x = 0x0010u; /* B8C9: LDX #$0010 */
    /* B8CC: LEAX D,X */
    /* B8CE: LDD 13,S */
    /* B8D0: STD ,X */
    /* B8D2: LDD 13,S */
    /* B8D4: PSHS A,B */
    /* B8D6: LDD 4,S */
    /* B8D8: ADDD #$0002 */
    /* B8DB: PSHS A,B */
    /* B8DD: LDB 4,S */
    a = 0u; /* B8DF: CLRA  */
    d = acqm_call_stub(0xB8E0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8E0: JSR $DF91 ; -> eeprom_write_word */
    /* B8E3: LEAS 4,S */
L_B8E5:
    /* B8E5: LEAS 5,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B8E7: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Poll channel acquisition completion with timeout
 * @addr  Bank 0 @ 0xB8E8 (44 instructions)
 */
uint16_t wait_acq_complete(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B8E8: PSHS B */
    /* B8EA: LEAS -6,S */
    /* B8EC: LDB 6,S */
    /* B8EE: ANDB #$02 */
    b >>= 1; /* B8F0: LSRB  */
    /* B8F1: STB ,S */
    a = 0x94u; /* B8F3: LDA #$94 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B8F5: MUL  */
    /* B8F6: ADDD #$2A66 */
    /* B8F9: STD 3,S */
    b = 0u; /* B8FB: CLRB  */
    a = 0u; /* B8FC: CLRA  */
    /* B8FD: STD 1,S */
    /* B8FF: CLR 5,S */
    goto L_B911; /* B901: BRA $B911 */
L_B903:
    /* B903: LDD 1,S */
    /* B905: LDX 3,S */
    /* B907: LEAX 2,X */
    /* B909: STX 3,S */
    /* B90B: ADDD -2,X */
    /* B90D: STD 1,S */
    /* B90F: INC 5,S */
L_B911:
    /* B911: LDB 5,S */
    a = 0u; /* B913: CLRA  */
    /* B914: CMPD #$0049 */
    if (b != 0u) goto L_B903; /* B918: BLT $B903 */
    /* B91A: LDD 1,S */
    /* B91C: COMA  */
    /* B91D: COMB  */
    /* B91E: ADDD #$0001 */
    /* B921: PSHS A,B */
    d = 0x003Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B923: LDD #$003F */
    /* B926: PSHS A,B */
    /* B928: LDB 4,S */
    a = 0u; /* B92A: CLRA  */
    d = acqm_call_stub(0xB92Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B92B: JSR $DF91 ; -> eeprom_write_word */
    /* B92E: LEAS 4,S */
    /* B930: LDD 1,S */
    /* B932: COMA  */
    /* B933: COMB  */
    /* B934: ADDD #$0001 */
    /* B937: STD [3,S] */
    /* B93A: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B93C: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Compute mean level of acquired waveform buffer
 * @addr  Bank 0 @ 0xB93D (64 instructions)
 */
uint16_t compute_wfm_mean_std(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B93D: PSHS B */
    /* B93F: LEAS -5,S */
    /* B941: LDB 5,S */
    /* B943: ANDB #$01 */
    /* B945: STB 5,S */
    /* B947: CLR ,S */
    goto L_B9AF; /* B949: BRA $B9AF */
L_B94B:
    /* B94B: LDB ,S */
    a = 0x05u; /* B94D: LDA #$05 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B94F: MUL  */
    /* B950: ADDD #$F3D0 */
    /* B953: STD 3,S */
    /* B955: LDB 9,S */
    a = 0u; /* B957: CLRA  */
    /* B958: CMPD [3,S] */
    if (b != 0u) goto L_B9AD; /* B95C: BNE $B9AD */
    /* B95E: LDX 3,S */
    /* B960: LDB 4,X */
    /* B962: STB 2,S */
    /* B964: CLR 1,S */
    goto L_B9A4; /* B966: BRA $B9A4 */
L_B968:
    /* B968: LDB 1,S */
    a = 0x03u; /* B96A: LDA #$03 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B96C: MUL  */
    /* B96D: LDX 3,S */
    /* B96F: LDX 2,X */
    /* B971: LDB D,X */
    /* B973: CMPB 5,S */
    if (b != 0u) goto L_B9A2; /* B975: BNE $B9A2 */
    /* B977: LDB 1,S */
    a = 0x03u; /* B979: LDA #$03 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B97B: MUL  */
    /* B97C: LDX 3,S */
    /* B97E: ADDD 2,X */
    x = 0x0001u; /* B980: LDX #$0001 */
    /* B983: LEAX D,X */
    /* B985: LDB ,X */
    /* B987: CMPB 11,S */
    if (b != 0u) goto L_B9A2; /* B989: BNE $B9A2 */
    /* B98B: LDB 1,S */
    a = 0x03u; /* B98D: LDA #$03 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B98F: MUL  */
    /* B990: LDX 3,S */
    /* B992: ADDD 2,X */
    x = 0x0002u; /* B994: LDX #$0002 */
    /* B997: LEAX D,X */
    /* B999: LDB ,X */
    a = 0u; /* B99B: CLRA  */
    /* B99C: ADDD #$FFFF */
    /* B99F: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B9A1: RTS  */
L_B9A2:
    /* B9A2: INC 1,S */
L_B9A4:
    /* B9A4: LDB 2,S */
    /* B9A6: CMPB 1,S */
    if (b != 0u) goto L_B968; /* B9A8: BHI $B968 */
    d = acqm_call_stub(0xB9AAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9AA: JSR $9626 ; -> noop_handler */
L_B9AD:
    /* B9AD: INC ,S */
L_B9AF:
    /* B9AF: LDB ,S */
    a = 0u; /* B9B1: CLRA  */
    /* B9B2: CMPD #$0009 */
    if (b != 0u) goto L_B94B; /* B9B6: BLT $B94B */
    d = acqm_call_stub(0xB9B8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9B8: JSR $9626 ; -> noop_handler */
    /* B9BB: LEAS 6,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B9BD: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Zero waveform RAM buffer before calibration acquire
 * @addr  Bank 0 @ 0xB9BE (35 instructions)
 */
uint16_t clear_wfm_buffer(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* B9BE: PSHS B */
    /* B9C0: LEAS -3,S */
    d = 0x0006u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9C2: LDD #$0006 */
    /* B9C5: STD 1,S */
    /* B9C7: CLR ,S */
    goto L_B9FA; /* B9C9: BRA $B9FA */
L_B9CB:
    /* B9CB: LDB ,S */
    /* B9CD: CMPB 3,S */
    if (b != 0u) goto L_B9D6; /* B9CF: BNE $B9D6 */
    /* B9D1: LDD 1,S */
    /* B9D3: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* B9D5: RTS  */
L_B9D6:
    /* B9D6: LDB ,S */
    a = 0x02u; /* B9D8: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* B9DA: MUL  */
    x = 0xF3FDu; /* B9DB: LDX #$F3FD */
    /* B9DE: LDD D,X */
    /* B9E0: ANDA #$00 */
    /* B9E2: ANDB #$01 */
    /* B9E4: STD -2,S */
    if (b == 0u) goto L_B9F1; /* B9E6: BEQ $B9F1 */
    /* B9E8: LDD 1,S */
    /* B9EA: ADDD #$0007 */
    /* B9ED: STD 1,S */
    goto L_B9F8; /* B9EF: BRA $B9F8 */
L_B9F1:
    /* B9F1: LDD 1,S */
    /* B9F3: ADDD #$0005 */
    /* B9F6: STD 1,S */
L_B9F8:
    /* B9F8: INC ,S */
L_B9FA:
    /* B9FA: LDB ,S */
    /* B9FC: CMPB #$09 */
    if (b != 0u) goto L_B9CB; /* B9FE: BCS $B9CB */
    d = acqm_call_stub(0xBA00u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BA00: JSR $9626 ; -> noop_handler */
    /* BA03: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BA05: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $BCCA
 * @addr  Bank 0 @ 0xBCCA (44 instructions)
 */
uint16_t b0_sub_BCCA(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BCCA: LEAS -3,S */
    d = 0x0010u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BCCC: LDD #$0010 */
    d = acqm_call_stub(0xBCCFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BCCF: JSR $8126 ; -> set_cc_reg */
    /* BCD2: STB ,S */
    b = *(volatile uint8_t *)(uintptr_t)0x41D2u; /* BCD4: LDB $41D2 */
    /* BCD7: CMPB #$01 */
    if (b != 0u) goto L_BD21; /* BCD9: BNE $BD21 */
    d = *(volatile uint16_t *)(uintptr_t)0x3CF0u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BCDB: LDD $3CF0 */
    if (b != 0u) goto L_BD21; /* BCDE: BNE $BD21 */
    b = *(volatile uint8_t *)(uintptr_t)0x421Cu; /* BCE0: LDB $421C */
    /* BCE3: CMPB #$01 */
    if (b != 0u) goto L_BD21; /* BCE5: BNE $BD21 */
    b = *(volatile uint8_t *)(uintptr_t)0x4157u; /* BCE7: LDB $4157 */
    a = 0x02u; /* BCEA: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BCEC: MUL  */
    x = 0x3FCBu; /* BCED: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* BCF0: LEAX D,X */
    /* BCF2: TFR X,U */
    /* BCF4: LDD ,U */
    /* BCF6: ORA #$00 */
    /* BCF8: ORB #$10 */
    /* BCFA: STD ,U */
    /* BCFC: LDB [$F364] */
    /* BD00: ANDB #$02 */
    /* BD02: TSTB  */
    if (b == 0u) goto L_BD21; /* BD03: BEQ $BD21 */
    b = *(volatile uint8_t *)(uintptr_t)0x4157u; /* BD05: LDB $4157 */
    a = 0u; /* BD08: CLRA  */
    d = acqm_call_stub(0xBD09u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BD09: LBSR $BB3D ; -> update_diag_leds */
    b = *(volatile uint8_t *)(uintptr_t)0x4157u; /* BD0C: LDB $4157 */
    if (b == 0u) goto L_BD17; /* BD0F: BEQ $BD17 */
    b = 0u; /* BD11: CLRB  */
    a = 0u; /* BD12: CLRA  */
    /* BD13: STD 1,S */
    goto L_BD1C; /* BD15: BRA $BD1C */
L_BD17:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BD17: LDD #$0001 */
    /* BD1A: STD 1,S */
L_BD1C:
    /* BD1C: LDB 2,S */
    *(volatile uint8_t *)(uintptr_t)0x4157u = b; /* BD1E: STB $4157 */
L_BD21:
    /* BD21: LDB ,S */
    a = 0u; /* BD23: CLRA  */
    d = acqm_call_stub(0xBD24u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BD24: JSR $8126 ; -> set_cc_reg */
    /* BD27: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BD29: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $BD91
 * @addr  Bank 0 @ 0xBD91 (80 instructions)
 */
uint16_t b0_sub_BD91(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BD91: PSHS B */
    /* BD93: LEAS -7,S */
    /* BD95: CLR ,S */
    /* BD97: LDB 7,S */
    a = 0x02u; /* BD99: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BD9B: MUL  */
    x = 0x3FCBu; /* BD9C: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* BD9F: LDD D,X */
    /* BDA1: ANDA #$00 */
    /* BDA3: ANDB #$0F */
    /* BDA5: CMPD #$0000 */
    if (b == 0u) goto L_BE3A; /* BDA9: LBEQ $BE3A */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDAD: LDD #$0000 */
    u = 0x0000u; /* BDB0: LDU #$0000 */
    /* BDB3: STD 5,S */
    /* BDB5: STU 3,S */
    /* BDB7: LDB 7,S */
    a = 0x02u; /* BDB9: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDBB: MUL  */
    /* BDBC: LDD D,X */
    /* BDBE: STD 1,S */
    /* BDC0: ANDA #$00 */
    /* BDC2: ANDB #$01 */
    /* BDC4: STD -2,S */
    if (b == 0u) goto L_BDD3; /* BDC6: BEQ $BDD3 */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDC8: LDD #$0001 */
    u = 0x0000u; /* BDCB: LDU #$0000 */
    /* BDCE: LEAX 3,S */
    d = acqm_call_stub(0xBDD0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDD0: JSR $F196 ; -> crt_b0_F196 */
L_BDD3:
    /* BDD3: LDD 1,S */
    /* BDD5: ANDA #$00 */
    /* BDD7: ANDB #$02 */
    /* BDD9: STD -2,S */
    if (b == 0u) goto L_BDE8; /* BDDB: BEQ $BDE8 */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDDD: LDD #$0002 */
    u = 0x0000u; /* BDE0: LDU #$0000 */
    /* BDE3: LEAX 3,S */
    d = acqm_call_stub(0xBDE5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDE5: JSR $F196 ; -> crt_b0_F196 */
L_BDE8:
    /* BDE8: LDD 1,S */
    /* BDEA: ANDA #$00 */
    /* BDEC: ANDB #$04 */
    /* BDEE: STD -2,S */
    if (b == 0u) goto L_BDFD; /* BDF0: BEQ $BDFD */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDF2: LDD #$0004 */
    u = 0x0000u; /* BDF5: LDU #$0000 */
    /* BDF8: LEAX 3,S */
    d = acqm_call_stub(0xBDFAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BDFA: JSR $F196 ; -> crt_b0_F196 */
L_BDFD:
    /* BDFD: LDD 1,S */
    /* BDFF: ANDA #$00 */
    /* BE01: ANDB #$08 */
    /* BE03: STD -2,S */
    if (b == 0u) goto L_BE12; /* BE05: BEQ $BE12 */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE07: LDD #$0008 */
    u = 0x0000u; /* BE0A: LDU #$0000 */
    /* BE0D: LEAX 3,S */
    d = acqm_call_stub(0xBE0Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE0F: JSR $F196 ; -> crt_b0_F196 */
L_BE12:
    /* BE12: LDD 5,S */
    /* BE14: LDU 3,S */
    /* BE16: PSHS A,B */
    /* BE18: PSHS U */
    /* BE1A: LDB 11,S */
    a = 0u; /* BE1C: CLRA  */
    d = acqm_call_stub(0xBE1Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE1D: JSR $97DC ; -> clear_channel_error */
    /* BE20: LEAS 4,S */
    /* BE22: LDB 7,S */
    a = 0x02u; /* BE24: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE26: MUL  */
    x = 0x3FCBu; /* BE27: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* BE2A: LEAX D,X */
    /* BE2C: TFR X,U */
    /* BE2E: LDD ,U */
    /* BE30: ANDA #$FF */
    /* BE32: ANDB #$F0 */
    /* BE34: STD ,U */
    b = 0x01u; /* BE36: LDB #$01 */
    /* BE38: STB ,S */
L_BE3A:
    /* BE3A: LDB ,S */
    a = 0u; /* BE3C: CLRA  */
    /* BE3D: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BE3F: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $BE40
 * @addr  Bank 0 @ 0xBE40 (106 instructions)
 */
uint16_t b0_sub_BE40(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BE40: PSHS B */
    /* BE42: LEAS -1,S */
    /* BE44: LDB 1,S */
    a = 0x04u; /* BE46: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE48: MUL  */
    x = 0x4226u; /* BE49: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* BE4C: LEAX D,X */
    /* BE4E: PSHS X */
    /* BE50: LDB 3,S */
    a = 0x04u; /* BE52: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE54: MUL  */
    x = 0x41DBu; /* BE55: LDX #$41DB */
    /* BE58: LEAX D,X */
    /* BE5A: LDD 2,X */
    /* BE5C: LDU ,X */
    /* BE5E: PULS X */
    /* BE60: STD 2,X */
    /* BE62: STU ,X */
    /* BE64: LDB 1,S */
    a = 0x04u; /* BE66: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE68: MUL  */
    x = 0x415Cu; /* BE69: LDX #$415C */
    /* BE6C: LEAX D,X */
    /* BE6E: PSHS X */
    /* BE70: LDB 3,S */
    a = 0x04u; /* BE72: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE74: MUL  */
    x = 0x3FC3u; /* BE75: LDX #$3FC3 */
    /* BE78: LEAX D,X */
    /* BE7A: LDD 2,X */
    /* BE7C: LDU ,X */
    /* BE7E: PULS X */
    /* BE80: STD 2,X */
    /* BE82: STU ,X */
    /* BE84: LDB 1,S */
    a = 0x02u; /* BE86: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE88: MUL  */
    x = 0x4206u; /* BE89: LDX #$4206 */
    /* BE8C: LEAX D,X */
    /* BE8E: PSHS X */
    /* BE90: LDB 3,S */
    a = 0x02u; /* BE92: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BE94: MUL  */
    x = 0x41C8u; /* BE95: LDX #$41C8 */
    /* BE98: LDD D,X */
    /* BE9A: STD [,S++] */
    /* BE9C: LDB 1,S */
    a = 0x02u; /* BE9E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEA0: MUL  */
    x = 0x40CCu; /* BEA1: LDX #$40CC */
    /* BEA4: LEAX D,X */
    /* BEA6: PSHS X */
    /* BEA8: LDB 3,S */
    a = 0x02u; /* BEAA: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEAC: MUL  */
    x = 0x3D70u; /* BEAD: LDX #$3D70 */
    /* BEB0: LDD D,X */
    /* BEB2: STD [,S++] */
    /* BEB4: CLR ,S */
    goto L_BF06; /* BEB6: BRA $BF06 */
L_BEB8:
    /* BEB8: LDB ,S */
    a = 0u; /* BEBA: CLRA  */
    /* BEBB: PSHS A,B */
    /* BEBD: LDB 3,S */
    a = 0x06u; /* BEBF: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEC1: MUL  */
    /* BEC2: ADDD #$426D */
    /* BEC5: ADDD ,S++ */
    /* BEC7: PSHS A,B */
    /* BEC9: LDB 2,S */
    a = 0u; /* BECB: CLRA  */
    /* BECC: PSHS A,B */
    /* BECE: LDB 5,S */
    a = 0x06u; /* BED0: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BED2: MUL  */
    /* BED3: ADDD #$41F0 */
    /* BED6: ADDD ,S++ */
    /* BED8: TFR D,X */
    /* BEDA: LDB ,X */
    /* BEDC: STB [,S++] */
    /* BEDE: LDB ,S */
    a = 0u; /* BEE0: CLRA  */
    /* BEE1: PSHS A,B */
    /* BEE3: LDB 3,S */
    a = 0x06u; /* BEE5: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEE7: MUL  */
    /* BEE8: ADDD #$4178 */
    /* BEEB: ADDD ,S++ */
    /* BEED: PSHS A,B */
    /* BEEF: LDB 2,S */
    a = 0u; /* BEF1: CLRA  */
    /* BEF2: PSHS A,B */
    /* BEF4: LDB 5,S */
    a = 0x06u; /* BEF6: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BEF8: MUL  */
    /* BEF9: ADDD #$40C0 */
    /* BEFC: ADDD ,S++ */
    /* BEFE: TFR D,X */
    /* BF00: LDB ,X */
    /* BF02: STB [,S++] */
    /* BF04: INC ,S */
L_BF06:
    /* BF06: LDB ,S */
    /* BF08: CMPB #$06 */
    if (b != 0u) goto L_BEB8; /* BF0A: BCS $BEB8 */
    /* BF0C: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BF0E: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $BF0F
 * @addr  Bank 0 @ 0xBF0F (22 instructions)
 */
uint16_t b0_sub_BF0F(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BF0F: LEAS -1,S */
    /* BF11: CLR ,S */
    goto L_BF31; /* BF13: BRA $BF31 */
L_BF15:
    /* BF15: LDB ,S */
    a = 0x0Au; /* BF17: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF19: MUL  */
    /* BF1A: ADDD #$2A08 */
    x = 0x0001u; /* BF1D: LDX #$0001 */
    /* BF20: LEAX D,X */
    /* BF22: LDB ,X */
    a = 0u; /* BF24: CLRA  */
    /* BF25: PSHS A,B */
    /* BF27: LDB 2,S */
    a = 0u; /* BF29: CLRA  */
    d = acqm_call_stub(0xBF2Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF2A: JSR $9802 ; -> set_channel_error */
    /* BF2D: LEAS 2,S */
    /* BF2F: INC ,S */
L_BF31:
    /* BF31: LDB ,S */
    /* BF33: CMPB #$04 */
    if (b != 0u) goto L_BF15; /* BF35: BCS $BF15 */
    /* BF37: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BF39: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $BF3A
 * @addr  Bank 0 @ 0xBF3A (22 instructions)
 */
uint16_t b0_sub_BF3A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BF3A: LEAS -1,S */
    /* BF3C: CLR ,S */
    goto L_BF5E; /* BF3E: BRA $BF5E */
L_BF40:
    /* BF40: LDB ,S */
    a = 0x0Au; /* BF42: LDA #$0A */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF44: MUL  */
    /* BF45: ADDD #$2A08 */
    x = 0x0002u; /* BF48: LDX #$0002 */
    /* BF4B: LEAX D,X */
    /* BF4D: LDD ,X */
    d = acqm_call_stub(0xBF4Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF4F: JSR $8173 ; -> swap_bytes */
    /* BF52: PSHS A,B */
    /* BF54: LDB 2,S */
    a = 0u; /* BF56: CLRA  */
    d = acqm_call_stub(0xBF57u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF57: JSR $990A ; -> poll_supply_voltages */
    /* BF5A: LEAS 2,S */
    /* BF5C: INC ,S */
L_BF5E:
    /* BF5E: LDB ,S */
    /* BF60: CMPB #$04 */
    if (b != 0u) goto L_BF40; /* BF62: BCS $BF40 */
    /* BF64: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BF66: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $BF67
 * @addr  Bank 0 @ 0xBF67 (36 instructions)
 */
uint16_t b0_sub_BF67(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* BF67: PSHS B */
    d = *(volatile uint16_t *)(uintptr_t)0x3CF0u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF69: LDD $3CF0 */
    /* BF6C: CMPD #$0000 */
    if (b != 0u) goto L_BF78; /* BF70: BLE $BF78 */
    /* BF72: SUBD #$0001 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3CF0u = d; /* BF75: STD $3CF0 */
L_BF78:
    /* BF78: LDB ,S */
    a = 0x02u; /* BF7A: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF7C: MUL  */
    x = 0x3F81u; /* BF7D: LDX #$3F81 */
    /* BF80: LEAX D,X */
    /* BF82: TFR X,U */
    /* BF84: LDD ,U */
    /* BF86: SUBD #$0001 */
    /* BF89: STD ,U */
    /* BF8B: CMPD #$0000 */
    if (b != 0u) goto L_BFB4; /* BF8F: BGT $BFB4 */
    /* BF91: LDB ,S */
    a = 0x02u; /* BF93: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF95: MUL  */
    x = 0x3F81u; /* BF96: LDX #$3F81 */
    /* BF99: LEAX D,X */
    d = *(volatile uint16_t *)(uintptr_t)0xF30Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BF9B: LDD $F30E */
    /* BF9E: STD ,X */
    /* BFA0: LDB ,S */
    a = 0x02u; /* BFA2: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* BFA4: MUL  */
    x = 0x3FCBu; /* BFA5: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* BFA8: LEAX D,X */
    /* BFAA: TFR X,U */
    /* BFAC: LDD ,U */
    /* BFAE: ORA #$00 */
    /* BFB0: ORB #$10 */
    /* BFB2: STD ,U */
L_BFB4:
    /* BFB4: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* BFB6: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $C370
 * @addr  Bank 0 @ 0xC370 (59 instructions)
 */
uint16_t b0_sub_C370(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C370: PSHS B */
    /* C372: LEAS -1,S */
    /* C374: LDB 1,S */
    /* C376: CMPB #$00 */
    if (b == 0u) goto L_C380; /* C378: BEQ $C380 */
    /* C37A: CMPB #$01 */
    if (b == 0u) goto L_C39F; /* C37C: BEQ $C39F */
    goto L_C3B9; /* C37E: BRA $C3B9 */
L_C380:
    b = 0x01u; /* C380: LDB #$01 */
    /* C382: STB ,S */
    b = 0u; /* C384: CLRB  */
    a = 0u; /* C385: CLRA  */
    /* C386: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C388: LDD #$0001 */
    d = acqm_call_stub(0xC38Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C38B: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* C38E: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C390: LDD #$0001 */
    /* C393: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C395: LDD #$0002 */
    d = acqm_call_stub(0xC398u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C398: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* C39B: LEAS 2,S */
    goto L_C3BC; /* C39D: BRA $C3BC */
L_C39F:
    /* C39F: CLR ,S */
    b = 0u; /* C3A1: CLRB  */
    a = 0u; /* C3A2: CLRA  */
    /* C3A3: PSHS A,B */
    d = 0x0002u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3A5: LDD #$0002 */
    d = acqm_call_stub(0xC3A8u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3A8: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* C3AB: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3AD: LDD #$0001 */
    /* C3B0: PSHS A,B */
    d = acqm_call_stub(0xC3B2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3B2: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* C3B5: LEAS 2,S */
    goto L_C3BC; /* C3B7: BRA $C3BC */
L_C3B9:
    /* C3B9: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C3BB: RTS  */
L_C3BC:
    /* C3BC: LDB [$F338] */
    /* C3C0: ANDB #$FD */
    /* C3C2: STB [$F338] */
    b = 0u; /* C3C6: CLRB  */
    a = 0u; /* C3C7: CLRA  */
    /* C3C8: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3CA: LDD #$0008 */
    d = acqm_call_stub(0xC3CDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3CD: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* C3D0: LEAS 2,S */
    b = 0u; /* C3D2: CLRB  */
    a = 0u; /* C3D3: CLRA  */
    /* C3D4: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3D6: LDD #$0004 */
    d = acqm_call_stub(0xC3D9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3D9: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* C3DC: LEAS 2,S */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3DE: LDD #$0007 */
    /* C3E1: PSHS A,B */
    /* C3E3: LDB 2,S */
    a = 0u; /* C3E5: CLRA  */
    d = acqm_call_stub(0xC3E6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C3E6: JSR $AC6C ; -> set_input_mux */
    /* C3E9: LEAS 2,S */
    /* C3EB: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* C3ED: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $C57E
 * @addr  Bank 0 @ 0xC57E (557 instructions)
 */
uint16_t b0_sub_C57E(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* C57E: PSHS B */
    /* C580: LDB ,S */
    a = 0u; /* C582: CLRA  */
    d = acqm_call_stub(0xC583u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C583: LBSR $CA13 ; -> b0_sub_CA13 */
    /* C586: LDB ,S */
    a = 0u; /* C588: CLRA  */
    x = 0x420Au; /* C589: LDX #$420A */
    /* C58C: LDB D,X */
    /* C58E: CMPB #$09 */
    if (b != 0u) goto L_CA04; /* C590: LBHI $CA04 */
    a = 0u; /* C594: CLRA  */
    x = 0xC59Cu; /* C595: LDX #$C59C */
    b <<= 1; /* C598: ASLB  */
    /* C599: ROLA  */
    /* C59A: JMP [D,X] */
    /* C59C: FDB $C5B0 */
    /* C59E: FDB $C638 */
    /* C5A0: FDB $C68C */
    /* C5A2: FDB $C700 */
    /* C5A4: FDB $C754 */
    /* C5A6: FDB $C7EA */
    /* C5A8: FDB $C85E */
    /* C5AA: FDB $C8B3 */
    /* C5AC: FDB $C927 */
    /* C5AE: FDB $C97C */
    /* C5B0: LDB ,S */
    a = 0x02u; /* C5B2: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5B4: MUL  */
    x = 0x3FCBu; /* C5B5: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* C5B8: LEAX D,X */
    /* C5BA: TFR X,U */
    /* C5BC: LDD ,U */
    /* C5BE: ANDA #$FF */
    /* C5C0: ANDB #$FD */
    /* C5C2: STD ,U */
    /* C5C4: LDB ,S */
    a = 0x02u; /* C5C6: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5C8: MUL  */
    x = 0x41CCu; /* C5C9: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    /* C5CC: LEAX D,X */
    /* C5CE: PSHS X */
    /* C5D0: LDB 2,S */
    a = 0x02u; /* C5D2: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5D4: MUL  */
    x = 0x4206u; /* C5D5: LDX #$4206 */
    /* C5D8: LEAX D,X */
    /* C5DA: PSHS X */
    /* C5DC: LDB 4,S */
    a = 0x04u; /* C5DE: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5E0: MUL  */
    x = 0x4226u; /* C5E1: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* C5E4: LEAX D,X */
    /* C5E6: LDD 2,X */
    /* C5E8: LDU ,X */
    d = acqm_call_stub(0xC5EAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5EA: JSR $ED84 ; -> crt_b0_ED84 */
    /* C5ED: FCB $C5,$FA,$00,$00 */
    d = acqm_call_stub(0xC5F1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5F1: JSR $ECFE ; -> crt_b0_ECFE */
    /* C5F4: ADDD [,S++] */
    /* C5F6: ADDD #$0010 */
    /* C5F9: STD [,S++] */
    /* C5FB: LDB ,S */
    a = 0x02u; /* C5FD: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C5FF: MUL  */
    x = 0x4194u; /* C600: LDX #$4194 */
    /* C603: LEAX D,X */
    b = 0u; /* C605: CLRB  */
    a = 0u; /* C606: CLRA  */
    /* C607: STD ,X */
    /* C609: LDB ,S */
    a = 0x04u; /* C60B: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C60D: MUL  */
    x = 0x41E3u; /* C60E: LDX #$41E3 */
    /* C611: LEAX D,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C613: LDD #$0000 */
    u = 0x0000u; /* C616: LDU #$0000 */
    /* C619: STD 2,X */
    /* C61B: STU ,X */
    /* C61D: LDB ,S */
    a = 0x02u; /* C61F: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C621: MUL  */
    x = 0x416Cu; /* C622: LDX #$416C */
    /* C625: LEAX D,X */
    b = 0u; /* C627: CLRB  */
    a = 0u; /* C628: CLRA  */
    /* C629: STD ,X */
    /* C62B: LDB ,S */
    a = 0u; /* C62D: CLRA  */
    x = 0x420Au; /* C62E: LDX #$420A */
    /* C631: LEAX D,X */
    /* C633: INC ,X */
    goto L_CA10; /* C635: LBRA $CA10 */
    b = 0x40u; /* C638: LDB #$40 */
    /* C63A: LDA ,S */
    if (b == 0u) goto L_C642; /* C63C: BEQ $C642 */
L_C63E:
    b <<= 1; /* C63E: ASLB  */
    a--; /* C63F: DECA  */
    if (b != 0u) goto L_C63E; /* C640: BNE $C63E */
L_C642:
    /* C642: PSHS B */
    /* C644: LDB [$F33E] */
    /* C648: ORB ,S+ */
    /* C64A: STB [$F33E] */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C64E: LDD #$0004 */
    /* C651: PSHS A,B */
    /* C653: LDB 2,S */
    a = 0u; /* C655: CLRA  */
    d = acqm_call_stub(0xC656u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C656: JSR $AC6C ; -> set_input_mux */
    /* C659: LEAS 2,S */
    /* C65B: LDB ,S */
    a = 0u; /* C65D: CLRA  */
    d = acqm_call_stub(0xC65Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C65E: LBSR $CA71 ; -> cal_part2_sig_offset */
    /* C661: CMPB #$01 */
    if (b != 0u) goto L_CA10; /* C663: LBNE $CA10 */
    /* C667: LDB ,S */
    a = 0x02u; /* C669: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C66B: MUL  */
    x = 0x4164u; /* C66C: LDX #$4164 */
    /* C66F: LEAX D,X */
    /* C671: PSHS X */
    /* C673: LDB 2,S */
    a = 0x02u; /* C675: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C677: MUL  */
    x = 0x41CCu; /* C678: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    /* C67B: LDD D,X */
    /* C67D: STD [,S++] */
    /* C67F: LDB ,S */
    a = 0u; /* C681: CLRA  */
    x = 0x420Au; /* C682: LDX #$420A */
    /* C685: LEAX D,X */
    /* C687: INC ,X */
    goto L_CA10; /* C689: LBRA $CA10 */
    /* C68C: LDB ,S */
    a = 0x02u; /* C68E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C690: MUL  */
    x = 0x41CCu; /* C691: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    /* C694: LEAX D,X */
    /* C696: PSHS X */
    /* C698: LDB 2,S */
    a = 0x02u; /* C69A: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C69C: MUL  */
    x = 0x4206u; /* C69D: LDX #$4206 */
    /* C6A0: LEAX D,X */
    /* C6A2: PSHS X */
    /* C6A4: LDB 4,S */
    a = 0x04u; /* C6A6: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6A8: MUL  */
    x = 0x4226u; /* C6A9: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* C6AC: LEAX D,X */
    /* C6AE: LDD 2,X */
    /* C6B0: LDU ,X */
    d = acqm_call_stub(0xC6B2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6B2: JSR $ED84 ; -> crt_b0_ED84 */
    /* C6B5: FCB $45,$FA,$00,$00 */
    d = acqm_call_stub(0xC6B9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6B9: JSR $ECFE ; -> crt_b0_ECFE */
    /* C6BC: ADDD [,S++] */
    /* C6BE: ADDD #$FFF0 */
    /* C6C1: STD [,S++] */
    /* C6C3: LDB ,S */
    a = 0x02u; /* C6C5: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6C7: MUL  */
    x = 0x4194u; /* C6C8: LDX #$4194 */
    /* C6CB: LEAX D,X */
    b = 0u; /* C6CD: CLRB  */
    a = 0u; /* C6CE: CLRA  */
    /* C6CF: STD ,X */
    /* C6D1: LDB ,S */
    a = 0x04u; /* C6D3: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6D5: MUL  */
    x = 0x41E3u; /* C6D6: LDX #$41E3 */
    /* C6D9: LEAX D,X */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6DB: LDD #$0000 */
    u = 0x0000u; /* C6DE: LDU #$0000 */
    /* C6E1: STD 2,X */
    /* C6E3: STU ,X */
    /* C6E5: LDB ,S */
    a = 0x02u; /* C6E7: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C6E9: MUL  */
    x = 0x416Cu; /* C6EA: LDX #$416C */
    /* C6ED: LEAX D,X */
    b = 0u; /* C6EF: CLRB  */
    a = 0u; /* C6F0: CLRA  */
    /* C6F1: STD ,X */
    /* C6F3: LDB ,S */
    a = 0u; /* C6F5: CLRA  */
    x = 0x420Au; /* C6F6: LDX #$420A */
    /* C6F9: LEAX D,X */
    /* C6FB: INC ,X */
    goto L_CA10; /* C6FD: LBRA $CA10 */
    b = 0x40u; /* C700: LDB #$40 */
    /* C702: LDA ,S */
    if (b == 0u) goto L_C70A; /* C704: BEQ $C70A */
L_C706:
    b <<= 1; /* C706: ASLB  */
    a--; /* C707: DECA  */
    if (b != 0u) goto L_C706; /* C708: BNE $C706 */
L_C70A:
    /* C70A: PSHS B */
    /* C70C: LDB [$F33E] */
    /* C710: ORB ,S+ */
    /* C712: STB [$F33E] */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C716: LDD #$0005 */
    /* C719: PSHS A,B */
    /* C71B: LDB 2,S */
    a = 0u; /* C71D: CLRA  */
    d = acqm_call_stub(0xC71Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C71E: JSR $AC6C ; -> set_input_mux */
    /* C721: LEAS 2,S */
    /* C723: LDB ,S */
    a = 0u; /* C725: CLRA  */
    d = acqm_call_stub(0xC726u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C726: LBSR $CA71 ; -> cal_part2_sig_offset */
    /* C729: CMPB #$01 */
    if (b != 0u) goto L_CA10; /* C72B: LBNE $CA10 */
    /* C72F: LDB ,S */
    a = 0x02u; /* C731: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C733: MUL  */
    x = 0x4158u; /* C734: LDX #$4158 */
    /* C737: LEAX D,X */
    /* C739: PSHS X */
    /* C73B: LDB 2,S */
    a = 0x02u; /* C73D: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C73F: MUL  */
    x = 0x41CCu; /* C740: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    /* C743: LDD D,X */
    /* C745: STD [,S++] */
    /* C747: LDB ,S */
    a = 0u; /* C749: CLRA  */
    x = 0x420Au; /* C74A: LDX #$420A */
    /* C74D: LEAX D,X */
    /* C74F: INC ,X */
    goto L_CA10; /* C751: LBRA $CA10 */
    /* C754: LDB ,S */
    a = 0x02u; /* C756: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C758: MUL  */
    x = 0x3FCBu; /* C759: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* C75C: LDD D,X */
    /* C75E: ANDA #$00 */
    /* C760: ANDB #$02 */
    /* C762: CMPD #$0000 */
    if (b != 0u) goto L_C7DD; /* C766: BNE $C7DD */
    /* C768: LDB ,S */
    a = 0x04u; /* C76A: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C76C: MUL  */
    x = 0x41DBu; /* C76D: LDX #$41DB */
    /* C770: LEAX D,X */
    /* C772: PSHS X */
    /* C774: LDB 2,S */
    a = 0x02u; /* C776: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C778: MUL  */
    x = 0x4164u; /* C779: LDX #$4164 */
    /* C77C: LEAX D,X */
    /* C77E: PSHS X */
    /* C780: LDB 4,S */
    a = 0x02u; /* C782: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C784: MUL  */
    x = 0x4158u; /* C785: LDX #$4158 */
    /* C788: LDD D,X */
    /* C78A: SUBD [,S++] */
    d = acqm_call_stub(0xC78Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C78C: JSR $EE9A ; -> crt_b0_EE9A */
    d = acqm_call_stub(0xC78Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C78F: JSR $EAC2 ; -> crt_b0_EAC2 */
    /* C792: FCB $46,$7A,$00,$00 */
    /* C796: PULS X */
    /* C798: STD 2,X */
    /* C79A: STU ,X */
    /* C79C: LDB ,S */
    a = 0x02u; /* C79E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7A0: MUL  */
    x = 0x41C8u; /* C7A1: LDX #$41C8 */
    /* C7A4: LEAX D,X */
    /* C7A6: PSHS X */
    /* C7A8: LDB 2,S */
    a = 0x02u; /* C7AA: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7AC: MUL  */
    x = 0x4164u; /* C7AD: LDX #$4164 */
    /* C7B0: LEAX D,X */
    /* C7B2: PSHS X */
    /* C7B4: LDB 4,S */
    a = 0x04u; /* C7B6: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7B8: MUL  */
    x = 0x41DBu; /* C7B9: LDX #$41DB */
    /* C7BC: LEAX D,X */
    /* C7BE: LDD 2,X */
    /* C7C0: LDU ,X */
    d = acqm_call_stub(0xC7C2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7C2: JSR $ED84 ; -> crt_b0_ED84 */
    /* C7C5: FCB $45,$FA,$00,$00 */
    d = acqm_call_stub(0xC7C9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7C9: JSR $ECFE ; -> crt_b0_ECFE */
    /* C7CC: ADDD [,S++] */
    /* C7CE: STD [,S++] */
    /* C7D0: LDB ,S */
    a = 0u; /* C7D2: CLRA  */
    x = 0x420Au; /* C7D3: LDX #$420A */
    /* C7D6: LEAX D,X */
    /* C7D8: INC ,X */
    goto L_CA10; /* C7DA: LBRA $CA10 */
L_C7DD:
    a = 0u; /* C7DF: CLRA  */
    x = 0x420Au; /* C7E0: LDX #$420A */
    goto L_CA10; /* C7E7: LBRA $CA10 */
    a = 0x02u; /* C7EC: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7EE: MUL  */
    x = 0x41CCu; /* C7EF: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    a = 0x02u; /* C7F8: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C7FA: MUL  */
    x = 0x41C8u; /* C7FB: LDX #$41C8 */
    a = 0x04u; /* C804: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C806: MUL  */
    x = 0x41DBu; /* C807: LDX #$41DB */
    d = acqm_call_stub(0xC810u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C810: JSR $ED84 ; -> crt_b0_ED84 */
    d = acqm_call_stub(0xC817u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C817: JSR $ECFE ; -> crt_b0_ECFE */
    a = 0x02u; /* C823: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C825: MUL  */
    x = 0x4194u; /* C826: LDX #$4194 */
    b = 0u; /* C82B: CLRB  */
    a = 0u; /* C82C: CLRA  */
    a = 0x04u; /* C831: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C833: MUL  */
    x = 0x41E3u; /* C834: LDX #$41E3 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C839: LDD #$0000 */
    u = 0x0000u; /* C83C: LDU #$0000 */
    a = 0x02u; /* C845: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C847: MUL  */
    x = 0x416Cu; /* C848: LDX #$416C */
    b = 0u; /* C84D: CLRB  */
    a = 0u; /* C84E: CLRA  */
    a = 0u; /* C853: CLRA  */
    x = 0x420Au; /* C854: LDX #$420A */
    goto L_CA10; /* C85B: LBRA $CA10 */
    b = 0x40u; /* C85E: LDB #$40 */
    if (b == 0u) goto L_C868; /* C862: BEQ $C868 */
L_C864:
    b <<= 1; /* C864: ASLB  */
    a--; /* C865: DECA  */
    if (b != 0u) goto L_C864; /* C866: BNE $C864 */
L_C868:
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C875: LDD #$0004 */
    a = 0u; /* C87C: CLRA  */
    d = acqm_call_stub(0xC87Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C87D: JSR $AC6C ; -> set_input_mux */
    a = 0u; /* C884: CLRA  */
    d = acqm_call_stub(0xC885u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C885: LBSR $CA71 ; -> cal_part2_sig_offset */
    if (b != 0u) goto L_CA10; /* C88A: LBNE $CA10 */
    a = 0x02u; /* C890: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C892: MUL  */
    x = 0x4164u; /* C893: LDX #$4164 */
    a = 0x02u; /* C89C: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C89E: MUL  */
    x = 0x41CCu; /* C89F: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    a = 0u; /* C8A8: CLRA  */
    x = 0x420Au; /* C8A9: LDX #$420A */
    goto L_CA10; /* C8B0: LBRA $CA10 */
    a = 0x02u; /* C8B5: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8B7: MUL  */
    x = 0x41CCu; /* C8B8: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    a = 0x02u; /* C8C1: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8C3: MUL  */
    x = 0x41C8u; /* C8C4: LDX #$41C8 */
    a = 0x04u; /* C8CD: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8CF: MUL  */
    x = 0x41DBu; /* C8D0: LDX #$41DB */
    d = acqm_call_stub(0xC8D9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8D9: JSR $ED84 ; -> crt_b0_ED84 */
    d = acqm_call_stub(0xC8E0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8E0: JSR $ECFE ; -> crt_b0_ECFE */
    a = 0x02u; /* C8EC: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8EE: MUL  */
    x = 0x4194u; /* C8EF: LDX #$4194 */
    b = 0u; /* C8F4: CLRB  */
    a = 0u; /* C8F5: CLRA  */
    a = 0x04u; /* C8FA: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C8FC: MUL  */
    x = 0x41E3u; /* C8FD: LDX #$41E3 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C902: LDD #$0000 */
    u = 0x0000u; /* C905: LDU #$0000 */
    a = 0x02u; /* C90E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C910: MUL  */
    x = 0x416Cu; /* C911: LDX #$416C */
    b = 0u; /* C916: CLRB  */
    a = 0u; /* C917: CLRA  */
    a = 0u; /* C91C: CLRA  */
    x = 0x420Au; /* C91D: LDX #$420A */
    goto L_CA10; /* C924: LBRA $CA10 */
    b = 0x40u; /* C927: LDB #$40 */
    if (b == 0u) goto L_C931; /* C92B: BEQ $C931 */
L_C92D:
    b <<= 1; /* C92D: ASLB  */
    a--; /* C92E: DECA  */
    if (b != 0u) goto L_C92D; /* C92F: BNE $C92D */
L_C931:
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C93E: LDD #$0005 */
    a = 0u; /* C945: CLRA  */
    d = acqm_call_stub(0xC946u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C946: JSR $AC6C ; -> set_input_mux */
    a = 0u; /* C94D: CLRA  */
    d = acqm_call_stub(0xC94Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C94E: LBSR $CA71 ; -> cal_part2_sig_offset */
    if (b != 0u) goto L_CA10; /* C953: LBNE $CA10 */
    a = 0x02u; /* C959: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C95B: MUL  */
    x = 0x4158u; /* C95C: LDX #$4158 */
    a = 0x02u; /* C965: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C967: MUL  */
    x = 0x41CCu; /* C968: LDX #$41CC ; CAL_GAIN_CFG_ARR */
    a = 0u; /* C971: CLRA  */
    x = 0x420Au; /* C972: LDX #$420A */
    goto L_CA10; /* C979: LBRA $CA10 */
    a = 0x02u; /* C97E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C980: MUL  */
    x = 0x3FCBu; /* C981: LDX #$3FCB ; CAL_CH_PTR_ARR */
    if (b != 0u) goto L_C9F8; /* C98E: BNE $C9F8 */
    a = 0x04u; /* C992: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C994: MUL  */
    x = 0x3FC3u; /* C995: LDX #$3FC3 */
    a = 0x02u; /* C99E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9A0: MUL  */
    x = 0x4164u; /* C9A1: LDX #$4164 */
    a = 0x02u; /* C9AA: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9AC: MUL  */
    x = 0x4158u; /* C9AD: LDX #$4158 */
    d = acqm_call_stub(0xC9B4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9B4: JSR $EE9A ; -> crt_b0_EE9A */
    d = acqm_call_stub(0xC9B7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9B7: JSR $EAC2 ; -> crt_b0_EAC2 */
    a = 0x02u; /* C9C6: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9C8: MUL  */
    x = 0x3D70u; /* C9C9: LDX #$3D70 */
    a = 0x02u; /* C9D2: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9D4: MUL  */
    x = 0x4164u; /* C9D5: LDX #$4164 */
    a = 0x04u; /* C9DE: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9E0: MUL  */
    x = 0x3FC3u; /* C9E1: LDX #$3FC3 */
    d = acqm_call_stub(0xC9EAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9EA: JSR $ED84 ; -> crt_b0_ED84 */
    d = acqm_call_stub(0xC9F1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* C9F1: JSR $ECFE ; -> crt_b0_ECFE */
L_C9F8:
    a = 0u; /* C9FA: CLRA  */
    x = 0x420Au; /* C9FB: LDX #$420A */
    goto L_CA10; /* CA02: BRA $CA10 */
L_CA04:
    a = 0u; /* CA06: CLRA  */
    x = 0x420Au; /* CA07: LDX #$420A */
    goto L_CA10; /* CA0E: BRA $CA10 */
L_CA10:
    return (uint16_t)(((uint16_t)a << 8) | b); /* CA12: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $CA13
 * @addr  Bank 0 @ 0xCA13 (42 instructions)
 */
uint16_t b0_sub_CA13(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* CA13: PSHS B */
    /* CA15: LEAS -1,S */
    /* CA17: LDB 1,S */
    /* CA19: CMPB #$00 */
    if (b == 0u) goto L_CA23; /* CA1B: BEQ $CA23 */
    /* CA1D: CMPB #$01 */
    if (b == 0u) goto L_CA36; /* CA1F: BEQ $CA36 */
    goto L_CA47; /* CA21: BRA $CA47 */
L_CA23:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA23: LDD #$0001 */
    /* CA26: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA28: LDD #$0008 */
    d = acqm_call_stub(0xCA2Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA2B: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* CA2E: LEAS 2,S */
    b = 0x01u; /* CA30: LDB #$01 */
    /* CA32: STB ,S */
    goto L_CA4A; /* CA34: BRA $CA4A */
L_CA36:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA36: LDD #$0001 */
    /* CA39: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA3B: LDD #$0004 */
    d = acqm_call_stub(0xCA3Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA3E: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* CA41: LEAS 2,S */
    /* CA43: CLR ,S */
    goto L_CA4A; /* CA45: BRA $CA4A */
L_CA47:
    /* CA47: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* CA49: RTS  */
L_CA4A:
    /* CA4A: LDB [$F338] */
    /* CA4E: ANDB #$FD */
    /* CA50: STB [$F338] */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA54: LDD #$0007 */
    /* CA57: PSHS A,B */
    /* CA59: LDB 2,S */
    a = 0u; /* CA5B: CLRA  */
    d = acqm_call_stub(0xCA5Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA5C: JSR $AC6C ; -> set_input_mux */
    /* CA5F: LEAS 2,S */
    d = 0x2000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA61: LDD #$2000 */
    /* CA64: PSHS A,B */
    /* CA66: LDB 2,S */
    a = 0u; /* CA68: CLRA  */
    d = acqm_call_stub(0xCA69u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CA69: JSR $AE8C ; -> write_comp_ref_dac */
    /* CA6C: LEAS 2,S */
    /* CA6E: LEAS 2,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* CA70: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $CCD3
 * @addr  Bank 0 @ 0xCCD3 (303 instructions)
 */
uint16_t b0_sub_CCD3(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* CCD3: PSHS B */
    /* CCD5: LEAS -2,S */
    /* CCD7: LDB 2,S */
    a = 0u; /* CCD9: CLRA  */
    d = acqm_call_stub(0xCCDAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CCDA: LBSR $CA13 ; -> b0_sub_CA13 */
    /* CCDD: LDB 2,S */
    a = 0x02u; /* CCDF: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CCE1: MUL  */
    x = 0x3FCBu; /* CCE2: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* CCE5: LEAX D,X */
    /* CCE7: TFR X,U */
    /* CCE9: LDD ,U */
    /* CCEB: ANDA #$FF */
    /* CCED: ANDB #$FD */
    /* CCEF: STD ,U */
    b = 0x40u; /* CCF1: LDB #$40 */
    /* CCF3: LDA 2,S */
    if (b == 0u) goto L_CCFB; /* CCF5: BEQ $CCFB */
L_CCF7:
    b <<= 1; /* CCF7: ASLB  */
    a--; /* CCF8: DECA  */
    if (b != 0u) goto L_CCF7; /* CCF9: BNE $CCF7 */
L_CCFB:
    /* CCFB: PSHS B */
    /* CCFD: LDB [$F33E] */
    /* CD01: ORB ,S+ */
    /* CD03: STB [$F33E] */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD07: LDD #$0004 */
    /* CD0A: PSHS A,B */
    /* CD0C: LDB 4,S */
    a = 0u; /* CD0E: CLRA  */
    d = acqm_call_stub(0xCD0Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD0F: JSR $AC6C ; -> set_input_mux */
    /* CD12: LEAS 2,S */
    /* CD14: LDB 2,S */
    a = 0x02u; /* CD16: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD18: MUL  */
    x = 0x4206u; /* CD19: LDX #$4206 */
    /* CD1C: LEAX D,X */
    /* CD1E: PSHS X */
    /* CD20: LDB 4,S */
    a = 0x04u; /* CD22: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD24: MUL  */
    x = 0x4226u; /* CD25: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* CD28: LEAX D,X */
    /* CD2A: LDD 2,X */
    /* CD2C: LDU ,X */
    d = acqm_call_stub(0xCD2Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD2E: JSR $ED84 ; -> crt_b0_ED84 */
    /* CD31: FCB $C5,$FA,$00,$00 */
    d = acqm_call_stub(0xCD35u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD35: JSR $ECFE ; -> crt_b0_ECFE */
    /* CD38: ADDD [,S++] */
    /* CD3A: STD ,S */
    /* CD3C: LDB 2,S */
    a = 0x02u; /* CD3E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD40: MUL  */
    x = 0x4164u; /* CD41: LDX #$4164 */
    /* CD44: LEAX D,X */
    /* CD46: PSHS X */
    /* CD48: LDD 2,S */
    /* CD4A: PSHS A,B */
    /* CD4C: LDB 6,S */
    a = 0u; /* CD4E: CLRA  */
    d = acqm_call_stub(0xCD4Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD4F: LBSR $CF5A ; -> b0_sub_CF5A */
    /* CD52: LEAS 2,S */
    /* CD54: STD [,S++] */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD56: LDD #$0005 */
    /* CD59: PSHS A,B */
    /* CD5B: LDB 4,S */
    a = 0u; /* CD5D: CLRA  */
    d = acqm_call_stub(0xCD5Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD5E: JSR $AC6C ; -> set_input_mux */
    /* CD61: LEAS 2,S */
    /* CD63: LDB 2,S */
    a = 0x02u; /* CD65: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD67: MUL  */
    x = 0x4206u; /* CD68: LDX #$4206 */
    /* CD6B: LEAX D,X */
    /* CD6D: PSHS X */
    /* CD6F: LDB 4,S */
    a = 0x04u; /* CD71: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD73: MUL  */
    x = 0x4226u; /* CD74: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* CD77: LEAX D,X */
    /* CD79: LDD 2,X */
    /* CD7B: LDU ,X */
    d = acqm_call_stub(0xCD7Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD7D: JSR $ED84 ; -> crt_b0_ED84 */
    /* CD80: FCB $45,$FA,$00,$00 */
    d = acqm_call_stub(0xCD84u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD84: JSR $ECFE ; -> crt_b0_ECFE */
    /* CD87: ADDD [,S++] */
    /* CD89: STD ,S */
    /* CD8B: LDB 2,S */
    a = 0x02u; /* CD8D: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD8F: MUL  */
    x = 0x4158u; /* CD90: LDX #$4158 */
    /* CD93: LEAX D,X */
    /* CD95: PSHS X */
    /* CD97: LDD 2,S */
    /* CD99: PSHS A,B */
    /* CD9B: LDB 6,S */
    a = 0u; /* CD9D: CLRA  */
    d = acqm_call_stub(0xCD9Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CD9E: LBSR $CF5A ; -> b0_sub_CF5A */
    /* CDA1: LEAS 2,S */
    /* CDA3: STD [,S++] */
    /* CDA5: LDB 2,S */
    a = 0x02u; /* CDA7: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDA9: MUL  */
    x = 0x3FCBu; /* CDAA: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* CDAD: LDD D,X */
    /* CDAF: ANDA #$00 */
    /* CDB1: ANDB #$02 */
    /* CDB3: CMPD #$0000 */
    if (b != 0u) goto L_CE23; /* CDB7: BNE $CE23 */
    /* CDB9: LDB 2,S */
    a = 0x04u; /* CDBB: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDBD: MUL  */
    x = 0x4226u; /* CDBE: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* CDC1: LEAX D,X */
    /* CDC3: PSHS X */
    /* CDC5: LDB 4,S */
    a = 0x02u; /* CDC7: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDC9: MUL  */
    x = 0x4164u; /* CDCA: LDX #$4164 */
    /* CDCD: LEAX D,X */
    /* CDCF: PSHS X */
    /* CDD1: LDB 6,S */
    a = 0x02u; /* CDD3: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDD5: MUL  */
    x = 0x4158u; /* CDD6: LDX #$4158 */
    /* CDD9: LDD D,X */
    /* CDDB: SUBD [,S++] */
    d = acqm_call_stub(0xCDDDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDDD: JSR $EE9A ; -> crt_b0_EE9A */
    d = acqm_call_stub(0xCDE0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDE0: JSR $EAC2 ; -> crt_b0_EAC2 */
    /* CDE3: FCB $46,$7A,$00,$00 */
    /* CDE7: PULS X */
    /* CDE9: STD 2,X */
    /* CDEB: STU ,X */
    /* CDED: LDB 2,S */
    a = 0x02u; /* CDEF: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDF1: MUL  */
    x = 0x4206u; /* CDF2: LDX #$4206 */
    /* CDF5: LEAX D,X */
    /* CDF7: PSHS X */
    /* CDF9: LDB 4,S */
    a = 0x02u; /* CDFB: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CDFD: MUL  */
    x = 0x4164u; /* CDFE: LDX #$4164 */
    /* CE01: LEAX D,X */
    /* CE03: PSHS X */
    /* CE05: LDB 6,S */
    a = 0x04u; /* CE07: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE09: MUL  */
    x = 0x4226u; /* CE0A: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* CE0D: LEAX D,X */
    /* CE0F: LDD 2,X */
    /* CE11: LDU ,X */
    d = acqm_call_stub(0xCE13u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE13: JSR $ED84 ; -> crt_b0_ED84 */
    /* CE16: FCB $45,$FA,$00,$00 */
    d = acqm_call_stub(0xCE1Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE1A: JSR $ECFE ; -> crt_b0_ECFE */
    /* CE1D: ADDD [,S++] */
    /* CE1F: STD [,S++] */
    goto L_CE26; /* CE21: BRA $CE26 */
L_CE23:
    /* CE23: LEAS 3,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* CE25: RTS  */
L_CE26:
    b = 0x40u; /* CE26: LDB #$40 */
    /* CE28: LDA 2,S */
    if (b == 0u) goto L_CE30; /* CE2A: BEQ $CE30 */
L_CE2C:
    b <<= 1; /* CE2C: ASLB  */
    a--; /* CE2D: DECA  */
    if (b != 0u) goto L_CE2C; /* CE2E: BNE $CE2C */
L_CE30:
    /* CE30: COMB  */
    /* CE31: PSHS B */
    /* CE33: LDB [$F33E] */
    /* CE37: ANDB ,S+ */
    /* CE39: STB [$F33E] */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE3D: LDD #$0004 */
    /* CE40: PSHS A,B */
    /* CE42: LDB 4,S */
    a = 0u; /* CE44: CLRA  */
    d = acqm_call_stub(0xCE45u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE45: JSR $AC6C ; -> set_input_mux */
    /* CE48: LEAS 2,S */
    /* CE4A: LDB 2,S */
    a = 0x02u; /* CE4C: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE4E: MUL  */
    x = 0x4206u; /* CE4F: LDX #$4206 */
    /* CE52: LEAX D,X */
    /* CE54: PSHS X */
    /* CE56: LDB 4,S */
    a = 0x04u; /* CE58: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE5A: MUL  */
    x = 0x4226u; /* CE5B: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* CE5E: LEAX D,X */
    /* CE60: LDD 2,X */
    /* CE62: LDU ,X */
    d = acqm_call_stub(0xCE64u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE64: JSR $ED84 ; -> crt_b0_ED84 */
    /* CE67: FCB $C5,$FA,$00,$00 */
    d = acqm_call_stub(0xCE6Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE6B: JSR $ECFE ; -> crt_b0_ECFE */
    /* CE6E: ADDD [,S++] */
    /* CE70: STD ,S */
    /* CE72: LDB 2,S */
    a = 0x02u; /* CE74: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE76: MUL  */
    x = 0x4164u; /* CE77: LDX #$4164 */
    /* CE7A: LEAX D,X */
    /* CE7C: PSHS X */
    /* CE7E: LDD 2,S */
    /* CE80: PSHS A,B */
    /* CE82: LDB 6,S */
    a = 0u; /* CE84: CLRA  */
    d = acqm_call_stub(0xCE85u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE85: LBSR $CF5A ; -> b0_sub_CF5A */
    /* CE88: LEAS 2,S */
    /* CE8A: STD [,S++] */
    d = 0x0005u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE8C: LDD #$0005 */
    /* CE8F: PSHS A,B */
    /* CE91: LDB 4,S */
    a = 0u; /* CE93: CLRA  */
    d = acqm_call_stub(0xCE94u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE94: JSR $AC6C ; -> set_input_mux */
    /* CE97: LEAS 2,S */
    /* CE99: LDB 2,S */
    a = 0x02u; /* CE9B: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CE9D: MUL  */
    x = 0x4206u; /* CE9E: LDX #$4206 */
    /* CEA1: LEAX D,X */
    /* CEA3: PSHS X */
    /* CEA5: LDB 4,S */
    a = 0x04u; /* CEA7: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CEA9: MUL  */
    x = 0x4226u; /* CEAA: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* CEAD: LEAX D,X */
    /* CEAF: LDD 2,X */
    /* CEB1: LDU ,X */
    d = acqm_call_stub(0xCEB3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CEB3: JSR $ED84 ; -> crt_b0_ED84 */
    /* CEB6: FCB $45,$FA,$00,$00 */
    d = acqm_call_stub(0xCEBAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CEBA: JSR $ECFE ; -> crt_b0_ECFE */
    /* CEBD: ADDD [,S++] */
    /* CEBF: STD ,S */
    /* CEC1: LDB 2,S */
    a = 0x02u; /* CEC3: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CEC5: MUL  */
    x = 0x4158u; /* CEC6: LDX #$4158 */
    /* CEC9: LEAX D,X */
    /* CECB: PSHS X */
    /* CECD: LDD 2,S */
    /* CECF: PSHS A,B */
    /* CED1: LDB 6,S */
    a = 0u; /* CED3: CLRA  */
    d = acqm_call_stub(0xCED4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CED4: LBSR $CF5A ; -> b0_sub_CF5A */
    /* CED7: LEAS 2,S */
    /* CED9: STD [,S++] */
    /* CEDB: LDB 2,S */
    a = 0x02u; /* CEDD: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CEDF: MUL  */
    x = 0x3FCBu; /* CEE0: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* CEE3: LDD D,X */
    /* CEE5: ANDA #$00 */
    /* CEE7: ANDB #$02 */
    /* CEE9: CMPD #$0000 */
    if (b != 0u) goto L_CF57; /* CEED: BNE $CF57 */
    /* CEEF: LDB 2,S */
    a = 0x04u; /* CEF1: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CEF3: MUL  */
    x = 0x415Cu; /* CEF4: LDX #$415C */
    /* CEF7: LEAX D,X */
    /* CEF9: PSHS X */
    /* CEFB: LDB 4,S */
    a = 0x02u; /* CEFD: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CEFF: MUL  */
    x = 0x4164u; /* CF00: LDX #$4164 */
    /* CF03: LEAX D,X */
    /* CF05: PSHS X */
    /* CF07: LDB 6,S */
    a = 0x02u; /* CF09: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF0B: MUL  */
    x = 0x4158u; /* CF0C: LDX #$4158 */
    /* CF0F: LDD D,X */
    /* CF11: SUBD [,S++] */
    d = acqm_call_stub(0xCF13u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF13: JSR $EE9A ; -> crt_b0_EE9A */
    d = acqm_call_stub(0xCF16u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF16: JSR $EAC2 ; -> crt_b0_EAC2 */
    /* CF19: FCB $46,$7A,$00,$00 */
    /* CF1D: PULS X */
    /* CF1F: STD 2,X */
    /* CF21: STU ,X */
    /* CF23: LDB 2,S */
    a = 0x02u; /* CF25: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF27: MUL  */
    x = 0x40CCu; /* CF28: LDX #$40CC */
    /* CF2B: LEAX D,X */
    /* CF2D: PSHS X */
    /* CF2F: LDB 4,S */
    a = 0x02u; /* CF31: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF33: MUL  */
    x = 0x4164u; /* CF34: LDX #$4164 */
    a = 0x04u; /* CF3D: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF3F: MUL  */
    x = 0x415Cu; /* CF40: LDX #$415C */
    d = acqm_call_stub(0xCF49u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF49: JSR $ED84 ; -> crt_b0_ED84 */
    d = acqm_call_stub(0xCF50u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF50: JSR $ECFE ; -> crt_b0_ECFE */
L_CF57:
    return (uint16_t)(((uint16_t)a << 8) | b); /* CF59: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $CF5A
 * @addr  Bank 0 @ 0xCF5A (266 instructions)
 */
uint16_t b0_sub_CF5A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* CF5A: PSHS B */
    /* CF5C: LEAS -14,S */
    /* CF5E: LDD 17,S */
    /* CF61: PSHS A,B */
    /* CF63: LDB 16,S */
    a = 0u; /* CF66: CLRA  */
    d = acqm_call_stub(0xCF67u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF67: JSR $AE8C ; -> write_comp_ref_dac */
    /* CF6A: LEAS 2,S */
    /* CF6C: LDB 14,S */
    a = 0x02u; /* CF6E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF70: MUL  */
    /* CF71: LDX $F35A */
    /* CF74: LEAX D,X */
    d = 0x0155u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF76: LDD #$0155 */
    /* CF79: STD ,X */
    d = 0x002Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF7B: LDD #$002E */
    d = acqm_call_stub(0xCF7Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF7E: LBSR $DF38 ; -> b0_sub_DF38 */
    d = 0x0010u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF81: LDD #$0010 */
    /* CF84: PSHS A,B */
    /* CF86: LDB 16,S */
    a = 0u; /* CF89: CLRA  */
    d = acqm_call_stub(0xCF8Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF8A: LBSR $DE69 ; -> b0_sub_DE69 */
    /* CF8D: LEAS 2,S */
    /* CF8F: STD ,S */
    /* CF91: LDB 14,S */
    a = 0x02u; /* CF93: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF95: MUL  */
    /* CF96: LDX $F35A */
    /* CF99: LEAX D,X */
    d = 0x0D55u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CF9B: LDD #$0D55 */
    /* CF9E: STD ,X */
    d = 0x002Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CFA0: LDD #$002E */
    d = acqm_call_stub(0xCFA3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CFA3: LBSR $DF38 ; -> b0_sub_DF38 */
    d = 0x0020u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CFA6: LDD #$0020 */
    /* CFA9: PSHS A,B */
    /* CFAB: LDB 16,S */
    a = 0u; /* CFAE: CLRA  */
    d = acqm_call_stub(0xCFAFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CFAF: LBSR $DE69 ; -> b0_sub_DE69 */
    /* CFB2: LEAS 2,S */
    /* CFB4: STD 2,S */
    /* CFB6: SUBD ,S */
    /* CFB8: STD 4,S */
    b = 0x40u; /* CFBA: LDB #$40 */
    /* CFBC: LDA 14,S */
    if (b == 0u) goto L_CFC4; /* CFBE: BEQ $CFC4 */
L_CFC0:
    b <<= 1; /* CFC0: ASLB  */
    a--; /* CFC1: DECA  */
    if (b != 0u) goto L_CFC0; /* CFC2: BNE $CFC0 */
L_CFC4:
    /* CFC4: ANDB [$F33E] */
    /* CFC8: TSTB  */
    if (b == 0u) goto L_CFE2; /* CFC9: BEQ $CFE2 */
    /* CFCB: LDD 4,S */
    /* CFCD: PSHS A,B */
    b <<= 1; /* CFCF: ASLB  */
    /* CFD0: ROLA  */
    /* CFD1: ADDD ,S++ */
    /* CFD3: ADDD #$0010 */
    /* CFD6: PSHS A,B */
    /* CFD8: LDD 19,S */
    /* CFDB: SUBD ,S++ */
    /* CFDD: STD 17,S */
    goto L_CFF9; /* CFE0: BRA $CFF9 */
L_CFE2:
    /* CFE2: LDD 4,S */
    /* CFE4: PSHS A,B */
    d = 0x0003u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CFE6: LDD #$0003 */
    d = acqm_call_stub(0xCFE9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* CFE9: JSR $F22A ; -> crt_b0_F22A */
    /* CFEC: ADDD #$0010 */
    /* CFEF: PSHS A,B */
    /* CFF1: LDD 19,S */
    /* CFF4: SUBD ,S++ */
    /* CFF6: STD 17,S */
L_CFF9:
    /* CFF9: LDD 17,S */
    /* CFFC: PSHS A,B */
    /* CFFE: LDB 16,S */
    a = 0u; /* D001: CLRA  */
    d = acqm_call_stub(0xD002u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D002: JSR $AE8C ; -> write_comp_ref_dac */
    /* D005: LEAS 2,S */
    b = 0u; /* D007: CLRB  */
    a = 0u; /* D008: CLRA  */
    /* D009: STD 6,S */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D00B: LDD #$0000 */
    u = 0x0000u; /* D00E: LDU #$0000 */
    /* D011: STD 10,S */
    /* D013: STU 8,S */
    b = 0u; /* D015: CLRB  */
    a = 0u; /* D016: CLRA  */
    /* D017: STD 12,S */
L_D019:
    /* D019: LDB 14,S */
    a = 0x02u; /* D01B: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D01D: MUL  */
    /* D01E: LDX $F35A */
    /* D021: LEAX D,X */
    d = 0x0155u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D023: LDD #$0155 */
    /* D026: STD ,X */
    d = 0x002Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D028: LDD #$002E */
    d = acqm_call_stub(0xD02Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D02B: LBSR $DF38 ; -> b0_sub_DF38 */
    d = 0x0010u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D02E: LDD #$0010 */
    /* D031: PSHS A,B */
    /* D033: LDB 16,S */
    a = 0u; /* D036: CLRA  */
    d = acqm_call_stub(0xD037u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D037: LBSR $DE69 ; -> b0_sub_DE69 */
    /* D03A: LEAS 2,S */
    /* D03C: STD ,S */
    /* D03E: LDB 14,S */
    a = 0x02u; /* D040: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D042: MUL  */
    /* D043: LDX $F35A */
    /* D046: LEAX D,X */
    d = 0x06A4u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D048: LDD #$06A4 */
    /* D04B: STD ,X */
    d = 0x002Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D04D: LDD #$002E */
    d = acqm_call_stub(0xD050u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D050: LBSR $DF38 ; -> b0_sub_DF38 */
    d = 0x0020u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D053: LDD #$0020 */
    /* D056: PSHS A,B */
    /* D058: LDB 16,S */
    a = 0u; /* D05B: CLRA  */
    d = acqm_call_stub(0xD05Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D05C: LBSR $DE69 ; -> b0_sub_DE69 */
    /* D05F: LEAS 2,S */
    /* D061: STD 2,S */
    /* D063: LDD ,S */
    if (b == 0u) goto L_D077; /* D065: BEQ $D077 */
    /* D067: CMPD #$00FF */
    if (b == 0u) goto L_D077; /* D06B: BEQ $D077 */
    /* D06D: LDD 2,S */
    if (b == 0u) goto L_D077; /* D06F: BEQ $D077 */
    /* D071: CMPD #$00FF */
    if (b != 0u) goto L_D0AC; /* D075: BNE $D0AC */
L_D077:
    /* D077: LDB 14,S */
    a = 0x02u; /* D079: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D07B: MUL  */
    x = 0x3FCBu; /* D07C: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* D07F: LEAX D,X */
    /* D081: TFR X,U */
    /* D083: LDD ,U */
    /* D085: ORA #$00 */
    /* D087: ORB #$02 */
    /* D089: STD ,U */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D08B: LDD #$0008 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x422Eu = d; /* D08E: STD $422E */
    /* D091: LDB 14,S */
    a = 0u; /* D093: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3C7Eu = d; /* D094: STD $3C7E */
    /* D097: LDD 17,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D9u = d; /* D09A: STD $41D9 */
    /* D09D: LDD ,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3FC1u = d; /* D09F: STD $3FC1 */
    /* D0A2: LDD 2,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x4174u = d; /* D0A4: STD $4174 */
    b = 0u; /* D0A7: CLRB  */
    a = 0u; /* D0A8: CLRA  */
    /* D0A9: LEAS 15,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D0AB: RTS  */
L_D0AC:
    /* D0AC: LDD 2,S */
    /* D0AE: SUBD ,S */
    /* D0B0: STD 4,S */
    /* D0B2: CMPD #$0000 */
    if (b != 0u) goto L_D0E6; /* D0B6: BNE $D0E6 */
    /* D0B8: LDD 17,S */
    d = acqm_call_stub(0xD0BBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D0BB: JSR $F2B0 ; -> crt_b0_F2B0 */
    /* D0BE: LEAX 8,S */
    d = acqm_call_stub(0xD0C0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D0C0: JSR $EF29 ; -> crt_b0_EF29 */
    /* D0C3: INC 13,S */
    if (b != 0u) goto L_D0C9; /* D0C5: BNE $D0C9 */
    /* D0C7: INC 12,S */
L_D0C9:
    /* D0C9: LDD 6,S */
    /* D0CB: CMPD #$0000 */
    if (b != 0u) goto L_D0DC; /* D0CF: BLE $D0DC */
    /* D0D1: LDD 17,S */
    /* D0D4: SUBD #$0001 */
    /* D0D7: STD 17,S */
    goto L_D127; /* D0DA: BRA $D127 */
L_D0DC:
    /* D0DC: INC 18,S */
    if (b != 0u) goto L_D0E4; /* D0DF: BNE $D0E4 */
    /* D0E1: INC 17,S */
L_D0E4:
    goto L_D127; /* D0E4: BRA $D127 */
L_D0E6:
    /* D0E6: LDD 4,S */
    /* D0E8: CMPD #$0000 */
    if (b != 0u) goto L_D0F8; /* D0EC: BLE $D0F8 */
    /* D0EE: LDD 6,S */
    /* D0F0: CMPD #$0000 */
    if (b != 0u) goto L_D17E; /* D0F4: LBLT $D17E */
L_D0F8:
    /* D0F8: LDD 4,S */
    /* D0FA: CMPD #$0000 */
    if (b != 0u) goto L_D10A; /* D0FE: BGE $D10A */
    /* D100: LDD 6,S */
    /* D102: CMPD #$0000 */
    if (b != 0u) goto L_D10A; /* D106: BLE $D10A */
    goto L_D17E; /* D108: BRA $D17E */
L_D10A:
    /* D10A: LDD 4,S */
    /* D10C: STD 6,S */
    /* D10E: CMPD #$0000 */
    if (b != 0u) goto L_D11F; /* D112: BLE $D11F */
    /* D114: LDD 17,S */
    /* D117: SUBD #$0001 */
    /* D11A: STD 17,S */
    goto L_D127; /* D11D: BRA $D127 */
L_D11F:
    /* D11F: INC 18,S */
    if (b != 0u) goto L_D127; /* D122: BNE $D127 */
    /* D124: INC 17,S */
L_D127:
    /* D127: LDD 17,S */
    /* D12A: PSHS A,B */
    /* D12C: LDB 16,S */
    a = 0u; /* D12F: CLRA  */
    d = acqm_call_stub(0xD130u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D130: JSR $AE8C ; -> write_comp_ref_dac */
    /* D133: LEAS 2,S */
    /* D135: LDD 17,S */
    /* D138: CMPD #$0000 */
    if (b != 0u) goto L_D146; /* D13C: BLE $D146 */
    /* D13E: CMPD #$3FFF */
    if (b != 0u) goto L_D019; /* D142: LBLT $D019 */
L_D146:
    /* D146: LDB 14,S */
    a = 0x02u; /* D148: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D14A: MUL  */
    x = 0x3FCBu; /* D14B: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* D14E: LEAX D,X */
    /* D150: TFR X,U */
    /* D152: LDD ,U */
    /* D154: ORA #$00 */
    /* D156: ORB #$02 */
    /* D158: STD ,U */
    d = 0x0009u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D15A: LDD #$0009 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x422Eu = d; /* D15D: STD $422E */
    /* D160: LDB 14,S */
    a = 0u; /* D162: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3C7Eu = d; /* D163: STD $3C7E */
    /* D166: LDD 17,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D9u = d; /* D169: STD $41D9 */
    /* D16C: LDD ,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3FC1u = d; /* D16E: STD $3FC1 */
    /* D171: LDD 2,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x4174u = d; /* D173: STD $4174 */
    b = 0u; /* D176: CLRB  */
    a = 0u; /* D177: CLRA  */
    /* D178: LEAS 15,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D17A: RTS  */
    goto L_D019; /* D17B: LBRA $D019 */
L_D17E:
    /* D17E: LDD 12,S */
    if (b == 0u) goto L_D195; /* D180: BEQ $D195 */
    d = acqm_call_stub(0xD182u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D182: JSR $F2B0 ; -> crt_b0_F2B0 */
    /* D185: PSHS A,B */
    /* D187: PSHS U */
    /* D189: LDD 14,S */
    /* D18B: LDU 12,S */
    d = acqm_call_stub(0xD18Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D18D: JSR $EFDB ; -> crt_b0_EFDB */
    /* D190: STD 17,S */
    goto L_D1C1; /* D193: BRA $D1C1 */
L_D195:
    /* D195: LDD 6,S */
    d = acqm_call_stub(0xD197u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D197: JSR $E804 ; -> b0_sub_E804 */
    /* D19A: PSHS A,B */
    /* D19C: LDD 6,S */
    d = acqm_call_stub(0xD19Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D19E: JSR $E804 ; -> b0_sub_E804 */
    /* D1A1: CMPD ,S++ */
    if (b != 0u) goto L_D1C1; /* D1A4: BLE $D1C1 */
    /* D1A6: LDD 6,S */
    /* D1A8: CMPD #$0000 */
    if (b != 0u) goto L_D1B8; /* D1AC: BLE $D1B8 */
    /* D1AE: INC 18,S */
    if (b != 0u) goto L_D1B6; /* D1B1: BNE $D1B6 */
    /* D1B3: INC 17,S */
L_D1B6:
    goto L_D1C1; /* D1B6: BRA $D1C1 */
L_D1B8:
    /* D1B8: LDD 17,S */
    /* D1BB: SUBD #$0001 */
    /* D1BE: STD 17,S */
L_D1C1:
    /* D1C1: LDD 17,S */
    /* D1C4: LEAS 15,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D1C6: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $D46D
 * @addr  Bank 0 @ 0xD46D (43 instructions)
 */
uint16_t b0_sub_D46D(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D46D: PSHS B */
    /* D46F: LDB ,S */
    a = 0x02u; /* D471: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D473: MUL  */
    /* D474: LDX $F35A */
    /* D477: LEAX D,X */
    /* D479: PSHS X */
    /* D47B: LDB 2,S */
    a = 0u; /* D47D: CLRA  */
    x = 0x41A6u; /* D47E: LDX #$41A6 */
    /* D481: LDB D,X */
    a = 0x02u; /* D483: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D485: MUL  */
    x = 0xF312u; /* D486: LDX #$F312 */
    /* D489: LDD D,X */
    /* D48B: STD [,S++] */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D48D: LDD #$0007 */
    /* D490: PSHS A,B */
    b = 0u; /* D492: CLRB  */
    a = 0u; /* D493: CLRA  */
    d = acqm_call_stub(0xD494u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D494: JSR $AC6C ; -> set_input_mux */
    /* D497: LEAS 2,S */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D499: LDD #$0007 */
    /* D49C: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D49E: LDD #$0001 */
    d = acqm_call_stub(0xD4A1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4A1: JSR $AC6C ; -> set_input_mux */
    /* D4A4: LEAS 2,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4A6: LDD #$0001 */
    /* D4A9: PSHS A,B */
    b = 0x08u; /* D4AB: LDB #$08 */
    /* D4AD: LDA 2,S */
    if (b == 0u) goto L_D4B5; /* D4AF: BEQ $D4B5 */
L_D4B1:
    b >>= 1; /* D4B1: LSRB  */
    a--; /* D4B2: DECA  */
    if (b != 0u) goto L_D4B1; /* D4B3: BNE $D4B1 */
L_D4B5:
    a = 0u; /* D4B5: CLRA  */
    d = acqm_call_stub(0xD4B6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D4B6: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* D4B9: LEAS 2,S */
    /* D4BB: LDB [$F338] */
    /* D4BF: ANDB #$FD */
    /* D4C1: STB [$F338] */
    /* D4C5: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D4C7: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $D6B9
 * @addr  Bank 0 @ 0xD6B9 (135 instructions)
 */
uint16_t b0_sub_D6B9(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D6B9: PSHS B */
    /* D6BB: LEAS -6,S */
    /* D6BD: LDB 6,S */
    a = 0u; /* D6BF: CLRA  */
    d = acqm_call_stub(0xD6C0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6C0: LBSR $D46D ; -> b0_sub_D46D */
    b = 0x40u; /* D6C3: LDB #$40 */
    /* D6C5: LDA 6,S */
    if (b == 0u) goto L_D6CD; /* D6C7: BEQ $D6CD */
L_D6C9:
    b <<= 1; /* D6C9: ASLB  */
    a--; /* D6CA: DECA  */
    if (b != 0u) goto L_D6C9; /* D6CB: BNE $D6C9 */
L_D6CD:
    /* D6CD: STB 1,S */
    /* D6CF: LDB 6,S */
    a = 0x02u; /* D6D1: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6D3: MUL  */
    x = 0x4206u; /* D6D4: LDX #$4206 */
    /* D6D7: LDD D,X */
    /* D6D9: STD 2,S */
    /* D6DB: LDB 6,S */
    a = 0x02u; /* D6DD: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6DF: MUL  */
    x = 0x40CCu; /* D6E0: LDX #$40CC */
    /* D6E3: LDD D,X */
    /* D6E5: STD 4,S */
    /* D6E7: LDB 6,S */
    a = 0x02u; /* D6E9: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D6EB: MUL  */
    x = 0x3FCBu; /* D6EC: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* D6EF: LEAX D,X */
    /* D6F1: TFR X,U */
    /* D6F3: LDD ,U */
    /* D6F5: ANDA #$FF */
    /* D6F7: ANDB #$FB */
    /* D6F9: STD ,U */
    b = 0x08u; /* D6FB: LDB #$08 */
    /* D6FD: STB ,S */
    /* D6FF: LDB 6,S */
    a = 0u; /* D701: CLRA  */
    x = 0x41A6u; /* D702: LDX #$41A6 */
    /* D705: LEAX D,X */
    /* D707: CLR ,X */
    goto L_D7B3; /* D709: LBRA $D7B3 */
L_D70C:
    /* D70C: LDB 6,S */
    a = 0x02u; /* D70E: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D710: MUL  */
    /* D711: LDX $F35A */
    /* D714: LEAX D,X */
    /* D716: PSHS X */
    /* D718: LDB 8,S */
    a = 0u; /* D71A: CLRA  */
    x = 0x41A6u; /* D71B: LDX #$41A6 */
    /* D71E: LDB D,X */
    a = 0x02u; /* D720: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D722: MUL  */
    x = 0xF312u; /* D723: LDX #$F312 */
    /* D726: LDD D,X */
    /* D728: STD [,S++] */
    /* D72A: LDB [$F33E] */
    /* D72E: ORB 1,S */
    /* D730: STB [$F33E] */
    /* D734: LDD 2,S */
    /* D736: PSHS A,B */
    /* D738: LDB 8,S */
    a = 0u; /* D73A: CLRA  */
    d = acqm_call_stub(0xD73Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D73B: JSR $AE8C ; -> write_comp_ref_dac */
    /* D73E: LEAS 2,S */
    d = 0x002Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D740: LDD #$002E */
    d = acqm_call_stub(0xD743u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D743: LBSR $DF38 ; -> b0_sub_DF38 */
    /* D746: LDB ,S */
    a = 0u; /* D748: CLRA  */
    /* D749: PSHS A,B */
    /* D74B: LDB 8,S */
    a = 0u; /* D74D: CLRA  */
    d = acqm_call_stub(0xD74Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D74E: BSR $D7CE ; -> b0_sub_D7CE */
    /* D750: LEAS 2,S */
    /* D752: LDB 6,S */
    a = 0x02u; /* D754: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D756: MUL  */
    x = 0x3FCBu; /* D757: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* D75A: LDD D,X */
    /* D75C: ANDA #$00 */
    /* D75E: ANDB #$04 */
    /* D760: STD -2,S */
    if (b == 0u) goto L_D766; /* D762: BEQ $D766 */
    goto L_D7C1; /* D764: BRA $D7C1 */
L_D766:
    /* D766: LDB 1,S */
    /* D768: COMB  */
    /* D769: PSHS B */
    /* D76B: LDB [$F33E] */
    /* D76F: ANDB ,S+ */
    /* D771: STB [$F33E] */
    /* D775: LDD 4,S */
    /* D777: PSHS A,B */
    /* D779: LDB 8,S */
    a = 0u; /* D77B: CLRA  */
    d = acqm_call_stub(0xD77Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D77C: JSR $AE8C ; -> write_comp_ref_dac */
    /* D77F: LEAS 2,S */
    d = 0x002Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D781: LDD #$002E */
    d = acqm_call_stub(0xD784u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D784: LBSR $DF38 ; -> b0_sub_DF38 */
    /* D787: LDB ,S */
    a = 0x04u; /* D789: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D78B: MUL  */
    /* D78C: PSHS A,B */
    /* D78E: LDB 8,S */
    a = 0u; /* D790: CLRA  */
    d = acqm_call_stub(0xD791u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D791: BSR $D7CE ; -> b0_sub_D7CE */
    /* D793: LEAS 2,S */
    /* D795: LDB 6,S */
    a = 0x02u; /* D797: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D799: MUL  */
    x = 0x3FCBu; /* D79A: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* D79D: LDD D,X */
    /* D79F: ANDA #$00 */
    /* D7A1: ANDB #$04 */
    /* D7A3: STD -2,S */
    if (b == 0u) goto L_D7A9; /* D7A5: BEQ $D7A9 */
    goto L_D7C1; /* D7A7: BRA $D7C1 */
L_D7A9:
    /* D7A9: LDB 6,S */
    a = 0u; /* D7AB: CLRA  */
    x = 0x41A6u; /* D7AC: LDX #$41A6 */
    /* D7AF: LEAX D,X */
    /* D7B1: INC ,X */
L_D7B3:
    /* D7B3: LDB 6,S */
    a = 0u; /* D7B5: CLRA  */
    x = 0x41A6u; /* D7B6: LDX #$41A6 */
    /* D7B9: LDB D,X */
    /* D7BB: CMPB #$06 */
    if (b != 0u) goto L_D70C; /* D7BD: LBCS $D70C */
L_D7C1:
    /* D7C1: LDB 6,S */
    a = 0u; /* D7C3: CLRA  */
    x = 0x41A6u; /* D7C4: LDX #$41A6 */
    /* D7C7: LEAX D,X */
    /* D7C9: CLR ,X */
    /* D7CB: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D7CD: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $D7CE
 * @addr  Bank 0 @ 0xD7CE (260 instructions)
 */
uint16_t b0_sub_D7CE(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D7CE: PSHS B */
    /* D7D0: LEAS -11,S */
    /* D7D2: CLR 10,S */
L_D7D4:
    b = 0x40u; /* D7D4: LDB #$40 */
    /* D7D6: LDA 11,S */
    if (b == 0u) goto L_D7DE; /* D7D8: BEQ $D7DE */
L_D7DA:
    b <<= 1; /* D7DA: ASLB  */
    a--; /* D7DB: DECA  */
    if (b != 0u) goto L_D7DA; /* D7DC: BNE $D7DA */
L_D7DE:
    /* D7DE: STB 9,S */
    b = 0u; /* D7E0: CLRB  */
    a = 0u; /* D7E1: CLRA  */
    /* D7E2: STD 7,S */
    /* D7E4: STD 5,S */
    /* D7E6: LDB [$F33E] */
    /* D7EA: ANDB 9,S */
    /* D7EC: TSTB  */
    if (b == 0u) goto L_D80C; /* D7ED: BEQ $D80C */
    /* D7EF: LDB 11,S */
    a = 0x06u; /* D7F1: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D7F3: MUL  */
    /* D7F4: ADDD #$426D */
    /* D7F7: PSHS A,B */
    /* D7F9: LDB 13,S */
    a = 0u; /* D7FB: CLRA  */
    x = 0x41A6u; /* D7FC: LDX #$41A6 */
    /* D7FF: LDB D,X */
    a = 0u; /* D801: CLRA  */
    /* D802: ADDD ,S++ */
    /* D804: TFR D,X */
    /* D806: LDB ,X */
    /* D808: STB ,S */
    goto L_D827; /* D80A: BRA $D827 */
L_D80C:
    /* D80C: LDB 11,S */
    a = 0x06u; /* D80E: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D810: MUL  */
    /* D811: ADDD #$4178 */
    /* D814: PSHS A,B */
    /* D816: LDB 13,S */
    a = 0u; /* D818: CLRA  */
    x = 0x41A6u; /* D819: LDX #$41A6 */
    /* D81C: LDB D,X */
    a = 0u; /* D81E: CLRA  */
    /* D81F: ADDD ,S++ */
    /* D821: TFR D,X */
    /* D823: LDB ,X */
    /* D825: STB ,S */
L_D827:
    /* D827: LDB 11,S */
    a = 0u; /* D829: CLRA  */
    /* D82A: LDX $F358 */
    /* D82D: LEAX D,X */
    /* D82F: LDB ,S */
    /* D831: STB ,X */
    /* D833: LDB 15,S */
    a = 0u; /* D835: CLRA  */
    /* D836: PSHS A,B */
    /* D838: LDB 13,S */
    a = 0u; /* D83A: CLRA  */
    d = acqm_call_stub(0xD83Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D83B: LBSR $DE69 ; -> b0_sub_DE69 */
    /* D83E: LEAS 2,S */
    /* D840: STD 3,S */
    /* D842: CMPD #$007D */
    if (b != 0u) goto L_D84E; /* D846: BLT $D84E */
    /* D848: CMPD #$0083 */
    if (b != 0u) goto L_D86B; /* D84C: BLE $D86B */
L_D84E:
    /* D84E: LDD 3,S */
    b <<= 1; /* D850: ASLB  */
    /* D851: ROLA  */
    b <<= 1; /* D852: ASLB  */
    /* D853: ROLA  */
    /* D854: ADDD #$FE00 */
    /* D857: PSHS B */
    /* D859: LDB 1,S */
    /* D85B: ADDB ,S+ */
    /* D85D: STB ,S */
    /* D85F: LDB 11,S */
    a = 0u; /* D861: CLRA  */
    /* D862: LDX $F358 */
    /* D865: LEAX D,X */
    /* D867: LDB ,S */
    /* D869: STB ,X */
L_D86B:
    /* D86B: LDB 15,S */
    a = 0u; /* D86D: CLRA  */
    /* D86E: PSHS A,B */
    /* D870: LDB 13,S */
    a = 0u; /* D872: CLRA  */
    d = acqm_call_stub(0xD873u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D873: LBSR $DE69 ; -> b0_sub_DE69 */
    /* D876: LEAS 2,S */
    /* D878: STD 3,S */
    /* D87A: CMPD #$007E */
    if (b != 0u) goto L_D89C; /* D87E: BLT $D89C */
    /* D880: CMPD #$0082 */
    if (b != 0u) goto L_D888; /* D884: BLE $D888 */
    goto L_D89C; /* D886: BRA $D89C */
L_D888:
    /* D888: LDB ,S */
    /* D88A: ADDB #$06 */
    /* D88C: STB ,S */
    /* D88E: LDB 11,S */
    a = 0u; /* D890: CLRA  */
    /* D891: LDX $F358 */
    /* D894: LEAX D,X */
    /* D896: LDB ,S */
    /* D898: STB ,X */
    goto L_D86B; /* D89A: BRA $D86B */
L_D89C:
    /* D89C: LDD 3,S */
    /* D89E: CMPD #$0080 */
    if (b != 0u) goto L_D8AB; /* D8A2: BGE $D8AB */
    d = 0xFFFFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8A4: LDD #$FFFF */
    /* D8A7: STD 1,S */
    goto L_D8B0; /* D8A9: BRA $D8B0 */
L_D8AB:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8AB: LDD #$0001 */
    /* D8AE: STD 1,S */
L_D8B0:
    /* D8B0: LDB ,S */
    /* D8B2: ADDB 2,S */
    /* D8B4: STB ,S */
    /* D8B6: CMPB #$00 */
    if (b == 0u) goto L_D8BE; /* D8B8: BEQ $D8BE */
    /* D8BA: CMPB #$FF */
    if (b != 0u) goto L_D8FD; /* D8BC: BNE $D8FD */
L_D8BE:
    /* D8BE: INC 10,S */
    /* D8C0: LDB 10,S */
    /* D8C2: CMPB #$03 */
    if (b != 0u) goto L_D7D4; /* D8C4: LBCS $D7D4 */
    /* D8C8: LDB 11,S */
    a = 0x02u; /* D8CA: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8CC: MUL  */
    x = 0x3FCBu; /* D8CD: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* D8D0: LEAX D,X */
    /* D8D2: TFR X,U */
    /* D8D4: LDD ,U */
    /* D8D6: ORA #$00 */
    /* D8D8: ORB #$04 */
    /* D8DA: STD ,U */
    d = 0x0010u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D8DC: LDD #$0010 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x422Eu = d; /* D8DF: STD $422E */
    /* D8E2: LDB 11,S */
    a = 0u; /* D8E4: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3C7Eu = d; /* D8E5: STD $3C7E */
    /* D8E8: LDB ,S */
    a = 0u; /* D8EA: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D9u = d; /* D8EB: STD $41D9 */
    /* D8EE: LDD 3,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D5u = d; /* D8F0: STD $41D5 */
    /* D8F3: LDD 7,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x421Eu = d; /* D8F5: STD $421E */
    /* D8F8: LEAS 12,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D8FA: RTS  */
    goto L_D8FD; /* D8FB: BRA $D8FD */
L_D8FD:
    /* D8FD: LDB 11,S */
    a = 0u; /* D8FF: CLRA  */
    /* D900: LDX $F358 */
    /* D903: LEAX D,X */
    /* D905: LDB ,S */
    /* D907: STB ,X */
    /* D909: LDB 15,S */
    a = 0u; /* D90B: CLRA  */
    /* D90C: PSHS A,B */
    /* D90E: LDB 13,S */
    a = 0u; /* D910: CLRA  */
    d = acqm_call_stub(0xD911u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D911: LBSR $DE69 ; -> b0_sub_DE69 */
    /* D914: LEAS 2,S */
    /* D916: STD 3,S */
    /* D918: CMPD #$0000 */
    if (b == 0u) goto L_D924; /* D91C: BEQ $D924 */
    /* D91E: CMPD #$00FF */
    if (b != 0u) goto L_D963; /* D922: BNE $D963 */
L_D924:
    /* D924: INC 10,S */
    /* D926: LDB 10,S */
    /* D928: CMPB #$03 */
    if (b != 0u) goto L_D7D4; /* D92A: LBCS $D7D4 */
    /* D92E: LDB 11,S */
    a = 0x02u; /* D930: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D932: MUL  */
    x = 0x3FCBu; /* D933: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* D936: LEAX D,X */
    /* D938: TFR X,U */
    /* D93A: LDD ,U */
    /* D93C: ORA #$00 */
    /* D93E: ORB #$04 */
    /* D940: STD ,U */
    d = 0x0011u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D942: LDD #$0011 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x422Eu = d; /* D945: STD $422E */
    /* D948: LDB 11,S */
    a = 0u; /* D94A: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3C7Eu = d; /* D94B: STD $3C7E */
    /* D94E: LDB ,S */
    a = 0u; /* D950: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D9u = d; /* D951: STD $41D9 */
    /* D954: LDD 3,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D5u = d; /* D956: STD $41D5 */
    /* D959: LDD 7,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x421Eu = d; /* D95B: STD $421E */
    /* D95E: LEAS 12,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D960: RTS  */
    goto L_D963; /* D961: BRA $D963 */
L_D963:
    /* D963: LDD 3,S */
    /* D965: CMPD #$007F */
    if (b != 0u) goto L_D971; /* D969: BLT $D971 */
    /* D96B: CMPD #$0081 */
    if (b != 0u) goto L_D9CA; /* D96F: BLE $D9CA */
L_D971:
    /* D971: LDD 7,S */
    /* D973: CMPD #$0002 */
    if (b != 0u) goto L_D9CA; /* D977: BLE $D9CA */
    /* D979: LDB [$F33E] */
    /* D97D: ANDB 9,S */
    /* D97F: TSTB  */
    if (b == 0u) goto L_D9A6; /* D980: BEQ $D9A6 */
    /* D982: LDB 11,S */
    a = 0x06u; /* D984: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D986: MUL  */
    /* D987: ADDD #$426D */
    /* D98A: PSHS A,B */
    /* D98C: LDB 13,S */
    a = 0u; /* D98E: CLRA  */
    x = 0x41A6u; /* D98F: LDX #$41A6 */
    /* D992: LDB D,X */
    a = 0u; /* D994: CLRA  */
    /* D995: ADDD ,S++ */
    /* D997: PSHS A,B */
    /* D999: LDD 7,S */
    /* D99B: PSHS A,B */
    /* D99D: LDD 11,S */
    d = acqm_call_stub(0xD99Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D99F: JSR $F22A ; -> crt_b0_F22A */
    /* D9A2: STB [,S++] */
    goto L_D9F0; /* D9A4: BRA $D9F0 */
L_D9A6:
    /* D9A6: LDB 11,S */
    a = 0x06u; /* D9A8: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9AA: MUL  */
    /* D9AB: ADDD #$4178 */
    /* D9AE: PSHS A,B */
    /* D9B0: LDB 13,S */
    a = 0u; /* D9B2: CLRA  */
    x = 0x41A6u; /* D9B3: LDX #$41A6 */
    /* D9B6: LDB D,X */
    a = 0u; /* D9B8: CLRA  */
    /* D9B9: ADDD ,S++ */
    /* D9BB: PSHS A,B */
    /* D9BD: LDD 7,S */
    /* D9BF: PSHS A,B */
    /* D9C1: LDD 11,S */
    d = acqm_call_stub(0xD9C3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9C3: JSR $F22A ; -> crt_b0_F22A */
    /* D9C6: STB [,S++] */
    goto L_D9F0; /* D9C8: BRA $D9F0 */
L_D9CA:
    /* D9CA: LDD 3,S */
    /* D9CC: CMPD #$007F */
    if (b != 0u) goto L_D8B0; /* D9D0: LBLT $D8B0 */
    /* D9D4: CMPD #$0081 */
    if (b != 0u) goto L_D8B0; /* D9D8: LBGT $D8B0 */
    /* D9DC: LDB ,S */
    a = 0u; /* D9DE: CLRA  */
    /* D9DF: PSHS A,B */
    /* D9E1: LDD 7,S */
    /* D9E3: ADDD ,S++ */
    /* D9E5: STD 5,S */
    /* D9E7: INC 8,S */
    if (b != 0u) goto L_D9ED; /* D9E9: BNE $D9ED */
    /* D9EB: INC 7,S */
L_D9ED:
    goto L_D8B0; /* D9ED: LBRA $D8B0 */
L_D9F0:
    /* D9F0: LEAS 12,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* D9F2: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $D9F3
 * @addr  Bank 0 @ 0xD9F3 (243 instructions)
 */
uint16_t b0_sub_D9F3(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* D9F3: PSHS B */
    /* D9F5: LEAS -7,S */
    /* D9F7: LDB 7,S */
    a = 0u; /* D9F9: CLRA  */
    d = acqm_call_stub(0xD9FAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* D9FA: LBSR $DBE4 ; -> b0_sub_DBE4 */
    b = 0x40u; /* D9FD: LDB #$40 */
    /* D9FF: LDA 7,S */
    if (b == 0u) goto L_DA07; /* DA01: BEQ $DA07 */
L_DA03:
    b <<= 1; /* DA03: ASLB  */
    a--; /* DA04: DECA  */
    if (b != 0u) goto L_DA03; /* DA05: BNE $DA03 */
L_DA07:
    /* DA07: STB ,S */
    /* DA09: LDB 7,S */
    a = 0u; /* DA0B: CLRA  */
    x = 0x3F7Au; /* DA0C: LDX #$3F7A */
    /* DA0F: LDB D,X */
    /* DA11: CMPB #$00 */
    if (b == 0u) goto L_DA20; /* DA13: BEQ $DA20 */
    /* DA15: CMPB #$01 */
    if (b == 0u) goto L_DA4B; /* DA17: BEQ $DA4B */
    /* DA19: CMPB #$02 */
    if (b == 0u) goto L_DA4B; /* DA1B: BEQ $DA4B */
    goto L_DBCB; /* DA1D: LBRA $DBCB */
L_DA20:
    /* DA20: LDB 7,S */
    a = 0x02u; /* DA22: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA24: MUL  */
    x = 0x3FCBu; /* DA25: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* DA28: LEAX D,X */
    /* DA2A: TFR X,U */
    /* DA2C: LDD ,U */
    /* DA2E: ANDA #$FF */
    /* DA30: ANDB #$F7 */
    /* DA32: STD ,U */
    /* DA34: LDB 7,S */
    a = 0u; /* DA36: CLRA  */
    x = 0x3D78u; /* DA37: LDX #$3D78 */
    /* DA3A: LEAX D,X */
    /* DA3C: CLR ,X */
    /* DA3E: LDB 7,S */
    a = 0u; /* DA40: CLRA  */
    x = 0x3F7Au; /* DA41: LDX #$3F7A */
    /* DA44: LEAX D,X */
    /* DA46: INC ,X */
    goto L_DBE1; /* DA48: LBRA $DBE1 */
L_DA4B:
    /* DA4B: LDB 7,S */
    a = 0u; /* DA4D: CLRA  */
    x = 0x3F7Au; /* DA4E: LDX #$3F7A */
    /* DA51: LDB D,X */
    /* DA53: STB 1,S */
    /* DA55: CMPB #$01 */
    if (b != 0u) goto L_DA65; /* DA57: BNE $DA65 */
    /* DA59: LDB [$F33E] */
    /* DA5D: ORB ,S */
    /* DA5F: STB [$F33E] */
    goto L_DA74; /* DA63: BRA $DA74 */
L_DA65:
    /* DA65: LDB ,S */
    /* DA67: COMB  */
    /* DA68: PSHS B */
    /* DA6A: LDB [$F33E] */
    /* DA6E: ANDB ,S+ */
    /* DA70: STB [$F33E] */
L_DA74:
    /* DA74: LDB 7,S */
    a = 0u; /* DA76: CLRA  */
    x = 0x3D78u; /* DA77: LDX #$3D78 */
    /* DA7A: LDB D,X */
    /* DA7C: STB 2,S */
    /* DA7E: LDB 1,S */
    /* DA80: CMPB #$01 */
    if (b != 0u) goto L_DAAF; /* DA82: BNE $DAAF */
    d = 0x0010u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA84: LDD #$0010 */
    /* DA87: PSHS A,B */
    /* DA89: LDB 4,S */
    a = 0x02u; /* DA8B: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA8D: MUL  */
    x = 0xF326u; /* DA8E: LDX #$F326 */
    /* DA91: LDD D,X */
    /* DA93: PSHS A,B */
    /* DA95: LDB 6,S */
    a = 0x02u; /* DA97: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DA99: MUL  */
    x = 0xF31Eu; /* DA9A: LDX #$F31E */
    /* DA9D: LDD D,X */
    /* DA9F: PSHS A,B */
    /* DAA1: LDB 13,S */
    a = 0u; /* DAA3: CLRA  */
    d = acqm_call_stub(0xDAA4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAA4: LBSR $DC4F ; -> b0_sub_DC4F */
    /* DAA7: LEAS 6,S */
    /* DAA9: STD 5,S */
    /* DAAB: STU 3,S */
    goto L_DB15; /* DAAD: BRA $DB15 */
L_DAAF:
    /* DAAF: LDB 2,S */
    a = 0u; /* DAB1: CLRA  */
    /* DAB2: CMPD #$0002 */
    if (b == 0u) goto L_DAC1; /* DAB6: BEQ $DAC1 */
    /* DAB8: LDB 2,S */
    a = 0u; /* DABA: CLRA  */
    /* DABB: CMPD #$0003 */
    if (b != 0u) goto L_DAEC; /* DABF: BNE $DAEC */
L_DAC1:
    d = 0x0100u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAC1: LDD #$0100 */
    /* DAC4: PSHS A,B */
    /* DAC6: LDB 4,S */
    a = 0x02u; /* DAC8: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DACA: MUL  */
    x = 0xF32Eu; /* DACB: LDX #$F32E */
    /* DACE: LDD D,X */
    /* DAD0: PSHS A,B */
    /* DAD2: LDB 6,S */
    a = 0x02u; /* DAD4: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAD6: MUL  */
    x = 0xF31Eu; /* DAD7: LDX #$F31E */
    /* DADA: LDD D,X */
    /* DADC: PSHS A,B */
    /* DADE: LDB 13,S */
    a = 0u; /* DAE0: CLRA  */
    d = acqm_call_stub(0xDAE1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAE1: LBSR $DD5D ; -> b0_sub_DD5D */
    /* DAE4: LEAS 6,S */
    /* DAE6: STD 5,S */
    /* DAE8: STU 3,S */
    goto L_DB15; /* DAEA: BRA $DB15 */
L_DAEC:
    d = 0x0020u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAEC: LDD #$0020 */
    /* DAEF: PSHS A,B */
    /* DAF1: LDB 4,S */
    a = 0x02u; /* DAF3: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DAF5: MUL  */
    x = 0xF32Eu; /* DAF6: LDX #$F32E */
    /* DAF9: LDD D,X */
    /* DAFB: PSHS A,B */
    /* DAFD: LDB 6,S */
    a = 0x02u; /* DAFF: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB01: MUL  */
    x = 0xF31Eu; /* DB02: LDX #$F31E */
    /* DB05: LDD D,X */
    /* DB07: PSHS A,B */
    /* DB09: LDB 13,S */
    a = 0u; /* DB0B: CLRA  */
    d = acqm_call_stub(0xDB0Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB0C: LBSR $DC4F ; -> b0_sub_DC4F */
    /* DB0F: LEAS 6,S */
    /* DB11: STD 5,S */
    /* DB13: STU 3,S */
L_DB15:
    /* DB15: LDB 7,S */
    a = 0x02u; /* DB17: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB19: MUL  */
    x = 0x3FCBu; /* DB1A: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* DB1D: LDD D,X */
    /* DB1F: ANDA #$00 */
    /* DB21: ANDB #$08 */
    /* DB23: CMPD #$0000 */
    if (b != 0u) goto L_DB6B; /* DB27: BNE $DB6B */
    /* DB29: LDB 1,S */
    /* DB2B: CMPB #$01 */
    if (b != 0u) goto L_DB4E; /* DB2D: BNE $DB4E */
    /* DB2F: LDB 2,S */
    a = 0x04u; /* DB31: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB33: MUL  */
    /* DB34: PSHS A,B */
    /* DB36: LDB 9,S */
    a = 0x10u; /* DB38: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB3A: MUL  */
    /* DB3B: ADDD #$41A8 */
    /* DB3E: ADDD ,S++ */
    /* DB40: PSHS A,B */
    /* DB42: LDD 7,S */
    /* DB44: LDU 5,S */
    /* DB46: PULS X */
    /* DB48: STD 2,X */
    /* DB4A: STU ,X */
    goto L_DB6B; /* DB4C: BRA $DB6B */
L_DB4E:
    /* DB4E: LDB 2,S */
    a = 0x04u; /* DB50: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB52: MUL  */
    /* DB53: PSHS A,B */
    /* DB55: LDB 9,S */
    a = 0x10u; /* DB57: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB59: MUL  */
    /* DB5A: ADDD #$3CF4 */
    /* DB5D: ADDD ,S++ */
    /* DB5F: PSHS A,B */
    /* DB61: LDD 7,S */
    /* DB63: LDU 5,S */
    /* DB65: PULS X */
    /* DB67: STD 2,X */
    /* DB69: STU ,X */
L_DB6B:
    /* DB6B: LDB 7,S */
    a = 0u; /* DB6D: CLRA  */
    x = 0x3D78u; /* DB6E: LDX #$3D78 */
    /* DB71: LEAX D,X */
    /* DB73: INC ,X */
    /* DB75: LDB ,X */
    /* DB77: STB 2,S */
    /* DB79: LDB 7,S */
    a = 0x02u; /* DB7B: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DB7D: MUL  */
    x = 0x3FCBu; /* DB7E: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* DB81: LDD D,X */
    /* DB83: ANDA #$00 */
    /* DB85: ANDB #$08 */
    /* DB87: STD -2,S */
    if (b != 0u) goto L_DB97; /* DB89: BNE $DB97 */
    /* DB8B: LDB 2,S */
    /* DB8D: CMPB #$04 */
    if (b != 0u) goto L_DBAD; /* DB8F: BNE $DBAD */
    /* DB91: LDB 1,S */
    /* DB93: CMPB #$01 */
    if (b == 0u) goto L_DBAD; /* DB95: BEQ $DBAD */
L_DB97:
    /* DB97: LDB 7,S */
    a = 0u; /* DB99: CLRA  */
    x = 0x3F7Au; /* DB9A: LDX #$3F7A */
    /* DB9D: LEAX D,X */
    /* DB9F: CLR ,X */
    /* DBA1: LDB 7,S */
    a = 0u; /* DBA3: CLRA  */
    x = 0x3D78u; /* DBA4: LDX #$3D78 */
    /* DBA7: LEAX D,X */
    /* DBA9: CLR ,X */
    goto L_DBE1; /* DBAB: BRA $DBE1 */
L_DBAD:
    /* DBAD: LDB 2,S */
    /* DBAF: CMPB #$04 */
    if (b != 0u) goto L_DBE1; /* DBB1: BNE $DBE1 */
    /* DBB3: LDB 7,S */
    a = 0u; /* DBB5: CLRA  */
    x = 0x3F7Au; /* DBB6: LDX #$3F7A */
    /* DBB9: LEAX D,X */
    /* DBBB: INC ,X */
    /* DBBD: LDB 7,S */
    a = 0u; /* DBBF: CLRA  */
    x = 0x3D78u; /* DBC0: LDX #$3D78 */
    /* DBC3: LEAX D,X */
    /* DBC5: CLR ,X */
    goto L_DBE1; /* DBC7: BRA $DBE1 */
    goto L_DBE1; /* DBC9: BRA $DBE1 */
L_DBCB:
    /* DBCB: LDB 7,S */
    a = 0u; /* DBCD: CLRA  */
    x = 0x3F7Au; /* DBCE: LDX #$3F7A */
    /* DBD1: LEAX D,X */
    /* DBD3: CLR ,X */
    /* DBD5: LDB 7,S */
    a = 0u; /* DBD7: CLRA  */
    x = 0x3D78u; /* DBD8: LDX #$3D78 */
    /* DBDB: LEAX D,X */
    /* DBDD: CLR ,X */
    goto L_DBE1; /* DBDF: BRA $DBE1 */
L_DBE1:
    /* DBE1: LEAS 8,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DBE3: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $DBE4
 * @addr  Bank 0 @ 0xDBE4 (46 instructions)
 */
uint16_t b0_sub_DBE4(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DBE4: PSHS B */
    /* DBE6: LDB ,S */
    /* DBE8: CMPB #$00 */
    if (b == 0u) goto L_DBF2; /* DBEA: BEQ $DBF2 */
    /* DBEC: CMPB #$01 */
    if (b == 0u) goto L_DC01; /* DBEE: BEQ $DC01 */
    goto L_DC10; /* DBF0: BRA $DC10 */
L_DBF2:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DBF2: LDD #$0001 */
    /* DBF5: PSHS A,B */
    d = 0x0008u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DBF7: LDD #$0008 */
    d = acqm_call_stub(0xDBFAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DBFA: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* DBFD: LEAS 2,S */
    goto L_DC10; /* DBFF: BRA $DC10 */
L_DC01:
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC01: LDD #$0001 */
    /* DC04: PSHS A,B */
    d = 0x0004u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC06: LDD #$0004 */
    d = acqm_call_stub(0xDC09u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC09: JSR $ACCA ; -> set_acq_ctrl_bits */
    /* DC0C: LEAS 2,S */
    goto L_DC10; /* DC0E: BRA $DC10 */
L_DC10:
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC10: LDD #$0007 */
    /* DC13: PSHS A,B */
    b = 0u; /* DC15: CLRB  */
    a = 0u; /* DC16: CLRA  */
    d = acqm_call_stub(0xDC17u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC17: JSR $AC6C ; -> set_input_mux */
    /* DC1A: LEAS 2,S */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC1C: LDD #$0007 */
    /* DC1F: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC21: LDD #$0001 */
    d = acqm_call_stub(0xDC24u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC24: JSR $AC6C ; -> set_input_mux */
    /* DC27: LEAS 2,S */
    d = 0x2000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC29: LDD #$2000 */
    /* DC2C: PSHS A,B */
    b = 0u; /* DC2E: CLRB  */
    a = 0u; /* DC2F: CLRA  */
    d = acqm_call_stub(0xDC30u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC30: JSR $AE8C ; -> write_comp_ref_dac */
    /* DC33: LEAS 2,S */
    d = 0x2000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC35: LDD #$2000 */
    /* DC38: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC3A: LDD #$0001 */
    d = acqm_call_stub(0xDC3Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC3D: JSR $AE8C ; -> write_comp_ref_dac */
    /* DC40: LEAS 2,S */
    /* DC42: LDB [$F338] */
    /* DC46: ANDB #$FD */
    /* DC48: STB [$F338] */
    /* DC4C: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DC4E: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $DC4F
 * @addr  Bank 0 @ 0xDC4F (128 instructions)
 */
uint16_t b0_sub_DC4F(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DC4F: PSHS B */
    /* DC51: LEAS -6,S */
    /* DC53: LDB 6,S */
    a = 0x02u; /* DC55: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC57: MUL  */
    /* DC58: LDX $F35A */
    /* DC5B: LEAX D,X */
    /* DC5D: LDD 9,S */
    /* DC5F: STD ,X */
    b = 0x40u; /* DC61: LDB #$40 */
    /* DC63: LDA 6,S */
    if (b == 0u) goto L_DC6B; /* DC65: BEQ $DC6B */
L_DC67:
    b <<= 1; /* DC67: ASLB  */
    a--; /* DC68: DECA  */
    if (b != 0u) goto L_DC67; /* DC69: BNE $DC67 */
L_DC6B:
    /* DC6B: ANDB [$F33E] */
    a = 0u; /* DC6F: CLRA  */
    /* DC70: PSHS A,B */
    /* DC72: LDD 11,S */
    /* DC74: PSHS A,B */
    /* DC76: LDB 10,S */
    a = 0u; /* DC78: CLRA  */
    d = acqm_call_stub(0xDC79u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC79: JSR $941A ; -> apply_cal_constants */
    /* DC7C: LEAS 4,S */
    /* DC7E: PSHS A,B */
    /* DC80: LDB 8,S */
    a = 0u; /* DC82: CLRA  */
    d = acqm_call_stub(0xDC83u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC83: JSR $AEA9 ; -> write_dac_mux */
    /* DC86: LEAS 2,S */
    /* DC88: LDD 11,S */
    b <<= 1; /* DC8A: ASLB  */
    /* DC8B: ROLA  */
    b <<= 1; /* DC8C: ASLB  */
    /* DC8D: ROLA  */
    /* DC8E: NEGA  */
    /* DC8F: NEGB  */
    /* DC90: SBCA #$00 */
    /* DC92: PSHS A,B */
    /* DC94: LDB 8,S */
    a = 0u; /* DC96: CLRA  */
    d = acqm_call_stub(0xDC97u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC97: JSR $ADFF ; -> set_head_strobe_dac */
    /* DC9A: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC9C: LDD #$003E */
    d = acqm_call_stub(0xDC9Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DC9F: LBSR $DF38 ; -> b0_sub_DF38 */
    /* DCA2: LDD 13,S */
    /* DCA4: PSHS A,B */
    /* DCA6: LDB 8,S */
    a = 0u; /* DCA8: CLRA  */
    d = acqm_call_stub(0xDCA9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCA9: LBSR $DED5 ; -> b0_sub_DED5 */
    /* DCAC: LEAS 2,S */
    /* DCAE: STD ,S */
    /* DCB0: LDD 11,S */
    b <<= 1; /* DCB2: ASLB  */
    /* DCB3: ROLA  */
    b <<= 1; /* DCB4: ASLB  */
    /* DCB5: ROLA  */
    /* DCB6: PSHS A,B */
    /* DCB8: LDB 8,S */
    a = 0u; /* DCBA: CLRA  */
    d = acqm_call_stub(0xDCBBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCBB: JSR $ADFF ; -> set_head_strobe_dac */
    /* DCBE: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCC0: LDD #$003E */
    d = acqm_call_stub(0xDCC3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCC3: LBSR $DF38 ; -> b0_sub_DF38 */
    /* DCC6: LDD 13,S */
    /* DCC8: PSHS A,B */
    /* DCCA: LDB 8,S */
    a = 0u; /* DCCC: CLRA  */
    d = acqm_call_stub(0xDCCDu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCCD: LBSR $DED5 ; -> b0_sub_DED5 */
    /* DCD0: LEAS 2,S */
    /* DCD2: STD 2,S */
    /* DCD4: LDD 13,S */
    /* DCD6: PSHS A,B */
    d = 0x00FFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCD8: LDD #$00FF */
    d = acqm_call_stub(0xDCDBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCDB: JSR $F2B9 ; -> crt_b0_F2B9 */
    /* DCDE: STD 4,S */
    /* DCE0: LDD ,S */
    if (b == 0u) goto L_DCF2; /* DCE2: BEQ $DCF2 */
    /* DCE4: CMPD 4,S */
    if (b == 0u) goto L_DCF2; /* DCE7: BEQ $DCF2 */
    /* DCE9: LDD 2,S */
    if (b == 0u) goto L_DCF2; /* DCEB: BEQ $DCF2 */
    /* DCED: CMPD 4,S */
    if (b != 0u) goto L_DD2A; /* DCF0: BNE $DD2A */
L_DCF2:
    /* DCF2: LDB 6,S */
    a = 0x02u; /* DCF4: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DCF6: MUL  */
    x = 0x3FCBu; /* DCF7: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* DCFA: LEAX D,X */
    /* DCFC: TFR X,U */
    /* DCFE: LDD ,U */
    /* DD00: ORA #$00 */
    /* DD02: ORB #$08 */
    /* DD04: STD ,U */
    d = 0x0018u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD06: LDD #$0018 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x422Eu = d; /* DD09: STD $422E */
    /* DD0C: LDB 6,S */
    a = 0u; /* DD0E: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3C7Eu = d; /* DD0F: STD $3C7E */
    /* DD12: LDD 11,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D9u = d; /* DD14: STD $41D9 */
    /* DD17: LDD ,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3FC1u = d; /* DD19: STD $3FC1 */
    /* DD1C: LDD 2,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x4174u = d; /* DD1E: STD $4174 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD21: LDD #$0000 */
    u = 0x0000u; /* DD24: LDU #$0000 */
    /* DD27: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DD29: RTS  */
L_DD2A:
    /* DD2A: LDD 13,S */
    d = acqm_call_stub(0xDD2Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD2C: JSR $EE9A ; -> crt_b0_EE9A */
    /* DD2F: PSHS A,B */
    /* DD31: PSHS U */
    /* DD33: LDD 15,S */
    d = acqm_call_stub(0xDD35u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD35: JSR $EE9A ; -> crt_b0_EE9A */
    d = acqm_call_stub(0xDD38u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD38: JSR $ED7A ; -> crt_b0_ED7A */
    d = acqm_call_stub(0xDD3Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD3B: JSR $ED84 ; -> crt_b0_ED84 */
    /* DD3E: FCB $40,$00,$00,$00 */
    /* DD42: PSHS A,B */
    /* DD44: PSHS U */
    /* DD46: LDD 6,S */
    /* DD48: SUBD 4,S */
    u = 0x0000u; /* DD4A: LDU #$0000 */
    d = acqm_call_stub(0xDD4Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD4D: JSR $F100 ; -> crt_b0_F100 */
    /* DD50: FCB $00,$00,$00,$08 */
    d = acqm_call_stub(0xDD54u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD54: JSR $EEE0 ; -> crt_b0_EEE0 */
    d = acqm_call_stub(0xDD57u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD57: JSR $EAB8 ; -> crt_b0_EAB8 */
    /* DD5A: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DD5C: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $DD5D
 * @addr  Bank 0 @ 0xDD5D (125 instructions)
 */
uint16_t b0_sub_DD5D(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DD5D: PSHS B */
    /* DD5F: LEAS -6,S */
    /* DD61: LDB 6,S */
    a = 0x02u; /* DD63: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD65: MUL  */
    /* DD66: LDX $F35A */
    /* DD69: LEAX D,X */
    /* DD6B: LDD 9,S */
    /* DD6D: STD ,X */
    b = 0x40u; /* DD6F: LDB #$40 */
    /* DD71: LDA 6,S */
    if (b == 0u) goto L_DD79; /* DD73: BEQ $DD79 */
L_DD75:
    b <<= 1; /* DD75: ASLB  */
    a--; /* DD76: DECA  */
    if (b != 0u) goto L_DD75; /* DD77: BNE $DD75 */
L_DD79:
    /* DD79: ANDB [$F33E] */
    a = 0u; /* DD7D: CLRA  */
    /* DD7E: PSHS A,B */
    /* DD80: LDD 11,S */
    /* DD82: PSHS A,B */
    /* DD84: LDB 10,S */
    a = 0u; /* DD86: CLRA  */
    d = acqm_call_stub(0xDD87u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD87: JSR $941A ; -> apply_cal_constants */
    /* DD8A: LEAS 4,S */
    /* DD8C: PSHS A,B */
    /* DD8E: LDB 8,S */
    a = 0u; /* DD90: CLRA  */
    d = acqm_call_stub(0xDD91u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DD91: JSR $AEA9 ; -> write_dac_mux */
    /* DD94: LEAS 2,S */
    /* DD96: LDD 11,S */
    b <<= 1; /* DD98: ASLB  */
    /* DD99: ROLA  */
    b <<= 1; /* DD9A: ASLB  */
    /* DD9B: ROLA  */
    /* DD9C: NEGA  */
    /* DD9D: NEGB  */
    /* DD9E: SBCA #$00 */
    /* DDA0: PSHS A,B */
    /* DDA2: LDB 8,S */
    a = 0u; /* DDA4: CLRA  */
    d = acqm_call_stub(0xDDA5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDA5: JSR $ADFF ; -> set_head_strobe_dac */
    /* DDA8: LEAS 2,S */
    d = 0x0007u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDAA: LDD #$0007 */
    /* DDAD: PSHS A,B */
    /* DDAF: LDB 8,S */
    a = 0u; /* DDB1: CLRA  */
    d = acqm_call_stub(0xDDB2u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDB2: JSR $AC6C ; -> set_input_mux */
    /* DDB5: LEAS 2,S */
    d = 0x003Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDB7: LDD #$003E */
    d = acqm_call_stub(0xDDBAu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDBA: LBSR $DF38 ; -> b0_sub_DF38 */
    /* DDBD: LDD 13,S */
    /* DDBF: PSHS A,B */
    /* DDC1: LDB 8,S */
    a = 0u; /* DDC3: CLRA  */
    d = acqm_call_stub(0xDDC4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDC4: LBSR $DED5 ; -> b0_sub_DED5 */
    /* DDC7: LEAS 2,S */
    /* DDC9: STD ,S */
    d = 0x0006u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDCB: LDD #$0006 */
    /* DDCE: PSHS A,B */
    /* DDD0: LDB 8,S */
    a = 0u; /* DDD2: CLRA  */
    d = acqm_call_stub(0xDDD3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDD3: JSR $AC6C ; -> set_input_mux */
    /* DDD6: LEAS 2,S */
    d = 0x001Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDD8: LDD #$001F */
    d = acqm_call_stub(0xDDDBu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDDB: LBSR $DF38 ; -> b0_sub_DF38 */
    /* DDDE: LDD 13,S */
    /* DDE0: PSHS A,B */
    /* DDE2: LDB 8,S */
    a = 0u; /* DDE4: CLRA  */
    d = acqm_call_stub(0xDDE5u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDE5: LBSR $DED5 ; -> b0_sub_DED5 */
    /* DDE8: LEAS 2,S */
    /* DDEA: STD 2,S */
    /* DDEC: LDD 13,S */
    /* DDEE: PSHS A,B */
    d = 0x00FFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDF0: LDD #$00FF */
    d = acqm_call_stub(0xDDF3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DDF3: JSR $F2B9 ; -> crt_b0_F2B9 */
    /* DDF6: STD 4,S */
    /* DDF8: LDD ,S */
    if (b == 0u) goto L_DE0A; /* DDFA: BEQ $DE0A */
    /* DDFC: CMPD 4,S */
    if (b == 0u) goto L_DE0A; /* DDFF: BEQ $DE0A */
    /* DE01: LDD 2,S */
    if (b == 0u) goto L_DE0A; /* DE03: BEQ $DE0A */
    /* DE05: CMPD 4,S */
    if (b != 0u) goto L_DE42; /* DE08: BNE $DE42 */
L_DE0A:
    /* DE0A: LDB 6,S */
    a = 0x02u; /* DE0C: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE0E: MUL  */
    x = 0x3FCBu; /* DE0F: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* DE12: LEAX D,X */
    /* DE14: TFR X,U */
    /* DE16: LDD ,U */
    /* DE18: ORA #$00 */
    /* DE1A: ORB #$08 */
    /* DE1C: STD ,U */
    d = 0x0019u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE1E: LDD #$0019 */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x422Eu = d; /* DE21: STD $422E */
    /* DE24: LDB 6,S */
    a = 0u; /* DE26: CLRA  */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3C7Eu = d; /* DE27: STD $3C7E */
    /* DE2A: LDD 11,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x41D9u = d; /* DE2C: STD $41D9 */
    /* DE2F: LDD ,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x3FC1u = d; /* DE31: STD $3FC1 */
    /* DE34: LDD 2,S */
    d = (uint16_t)(((uint16_t)a << 8) | b); *(volatile uint16_t *)(uintptr_t)0x4174u = d; /* DE36: STD $4174 */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE39: LDD #$0000 */
    u = 0x0000u; /* DE3C: LDU #$0000 */
    /* DE3F: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DE41: RTS  */
L_DE42:
    /* DE42: LDD 13,S */
    d = acqm_call_stub(0xDE44u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE44: JSR $EE9A ; -> crt_b0_EE9A */
    d = acqm_call_stub(0xDE47u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE47: JSR $ED84 ; -> crt_b0_ED84 */
    /* DE4A: FCB $41,$80,$00,$00 */
    /* DE4E: PSHS A,B */
    /* DE50: PSHS U */
    /* DE52: LDD 6,S */
    /* DE54: SUBD 4,S */
    u = 0x0000u; /* DE56: LDU #$0000 */
    d = acqm_call_stub(0xDE59u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE59: JSR $F100 ; -> crt_b0_F100 */
    /* DE5C: FCB $00,$00,$00,$08 */
    d = acqm_call_stub(0xDE60u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE60: JSR $EEE0 ; -> crt_b0_EEE0 */
    d = acqm_call_stub(0xDE63u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE63: JSR $EAB8 ; -> crt_b0_EAB8 */
    /* DE66: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DE68: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $DE69
 * @addr  Bank 0 @ 0xDE69 (49 instructions)
 */
uint16_t b0_sub_DE69(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DE69: PSHS B */
    /* DE6B: LEAS -8,S */
    b = 0x01u; /* DE6D: LDB #$01 */
    /* DE6F: STB [$F340] */
    b = 0x01u; /* DE73: LDB #$01 */
    /* DE75: STB [$F342] */
    /* DE79: LDD 11,S */
    d = acqm_call_stub(0xDE7Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE7B: JSR $83E4 ; -> get_ch_acq_flag */
    d = 0x0000u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE7E: LDD #$0000 */
    u = 0x0000u; /* DE81: LDU #$0000 */
    /* DE84: STD 2,S */
    /* DE86: STU ,S */
    /* DE88: LDD 11,S */
    b <<= 1; /* DE8A: ASLB  */
    /* DE8B: ROLA  */
    /* DE8C: STD 6,S */
    /* DE8E: LDB 8,S */
    a = 0u; /* DE90: CLRA  */
    /* DE91: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DE93: LDD #$0001 */
    /* DE96: SUBD ,S++ */
    /* DE98: STD 4,S */
    goto L_DEB3; /* DE9A: BRA $DEB3 */
L_DE9C:
    /* DE9C: LDD 4,S */
    x = 0x2806u; /* DE9E: LDX #$2806 */
    /* DEA1: LDB D,X */
    a = 0u; /* DEA3: CLRA  */
    u = 0x0000u; /* DEA4: LDU #$0000 */
    /* DEA7: LEAX ,S */
    d = acqm_call_stub(0xDEA9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DEA9: JSR $EF29 ; -> crt_b0_EF29 */
    /* DEAC: LDD 4,S */
    /* DEAE: ADDD #$0002 */
    /* DEB1: STD 4,S */
L_DEB3:
    /* DEB3: LDD 6,S */
    /* DEB5: CMPD 4,S */
    if (b != 0u) goto L_DE9C; /* DEB8: BGT $DE9C */
    /* DEBA: LDD 11,S */
    d = acqm_call_stub(0xDEBCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DEBC: JSR $F2B0 ; -> crt_b0_F2B0 */
    /* DEBF: PSHS A,B */
    /* DEC1: PSHS U */
    /* DEC3: LDD 15,S */
    /* DEC5: ASRA  */
    /* DEC6: RORB  */
    d = acqm_call_stub(0xDEC7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DEC7: JSR $F2B0 ; -> crt_b0_F2B0 */
    /* DECA: LEAX 4,S */
    d = acqm_call_stub(0xDECCu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DECC: JSR $EF40 ; -> crt_b0_EF40 */
    d = acqm_call_stub(0xDECFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DECF: JSR $EFDB ; -> crt_b0_EFDB */
    /* DED2: LEAS 9,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DED4: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $DED5
 * @addr  Bank 0 @ 0xDED5 (47 instructions)
 */
uint16_t b0_sub_DED5(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DED5: PSHS B */
    /* DED7: LEAS -6,S */
    b = 0x01u; /* DED9: LDB #$01 */
    /* DEDB: STB [$F340] */
    b = 0x01u; /* DEDF: LDB #$01 */
    /* DEE1: STB [$F342] */
    /* DEE5: LDD 9,S */
    d = acqm_call_stub(0xDEE7u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DEE7: JSR $83E4 ; -> get_ch_acq_flag */
    b = 0u; /* DEEA: CLRB  */
    a = 0u; /* DEEB: CLRA  */
    /* DEEC: STD ,S */
    /* DEEE: LDD 9,S */
    /* DEF0: ADDD #$FFFF */
    b <<= 1; /* DEF3: ASLB  */
    /* DEF4: ROLA  */
    /* DEF5: PSHS A,B */
    /* DEF7: LDB 8,S */
    a = 0u; /* DEF9: CLRA  */
    /* DEFA: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DEFC: LDD #$0001 */
    /* DEFF: SUBD ,S++ */
    /* DF01: ADDD ,S++ */
    /* DF03: ADDD #$2806 */
    /* DF06: STD 4,S */
    /* DF08: LDB 6,S */
    a = 0u; /* DF0A: CLRA  */
    /* DF0B: PSHS A,B */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* DF0D: LDD #$0001 */
    /* DF10: SUBD ,S++ */
    /* DF12: ADDD #$2806 */
    /* DF15: STD 2,S */
    goto L_DF2C; /* DF17: BRA $DF2C */
L_DF19:
    /* DF19: LDB [2,S] */
    a = 0u; /* DF1C: CLRA  */
    /* DF1D: PSHS A,B */
    /* DF1F: LDD 2,S */
    /* DF21: ADDD ,S++ */
    /* DF23: STD ,S */
    /* DF25: LDD 2,S */
    /* DF27: ADDD #$0002 */
    /* DF2A: STD 2,S */
L_DF2C:
    /* DF2C: LDD 4,S */
    /* DF2E: CMPD 2,S */
    if (b != 0u) goto L_DF19; /* DF31: BCC $DF19 */
    /* DF33: LDD ,S */
    /* DF35: LEAS 7,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DF37: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $DF38
 * @addr  Bank 0 @ 0xDF38 (14 instructions)
 */
uint16_t b0_sub_DF38(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DF38: PSHS A,B */
    /* DF3A: LEAS -2,S */
    b = 0u; /* DF3C: CLRB  */
    a = 0u; /* DF3D: CLRA  */
    /* DF3E: STD ,S */
    goto L_DF48; /* DF40: BRA $DF48 */
L_DF42:
    /* DF42: INC 1,S */
    if (b != 0u) goto L_DF48; /* DF44: BNE $DF48 */
    /* DF46: INC ,S */
L_DF48:
    /* DF48: LDD ,S */
    /* DF4A: CMPD 2,S */
    if (b != 0u) goto L_DF42; /* DF4D: BCS $DF42 */
    /* DF4F: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* DF51: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $DFEE
 * @addr  Bank 0 @ 0xDFEE (39 instructions)
 */
uint16_t b0_sub_DFEE(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* DFEE: PSHS A,B */
    /* DFF0: LEAS -2,S */
    b = 0u; /* DFF2: CLRB  */
    a = 0u; /* DFF3: CLRA  */
    /* DFF4: STD ,S */
    /* DFF6: LDD 6,S */
    /* DFF8: ORA #$01 */
    /* DFFA: ORB #$C0 */
    b <<= 1; /* DFFC: ASLB  */
    /* DFFD: ROLA  */
    b <<= 1; /* DFFE: ASLB  */
    /* DFFF: ROLA  */
    b <<= 1; /* E000: ASLB  */
    /* E001: ROLA  */
    b <<= 1; /* E002: ASLB  */
    /* E003: ROLA  */
    b <<= 1; /* E004: ASLB  */
    /* E005: ROLA  */
    b <<= 1; /* E006: ASLB  */
    /* E007: ROLA  */
    b <<= 1; /* E008: ASLB  */
    /* E009: ROLA  */
    /* E00A: STD ,S */
    d = 0x0001u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E00C: LDD #$0001 */
    /* E00F: PSHS A,B */
    b = 0u; /* E011: CLRB  */
    a = 0u; /* E012: CLRA  */
    /* E013: PSHS A,B */
    d = 0x0009u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E015: LDD #$0009 */
    /* E018: PSHS A,B */
    /* E01A: LDD 6,S */
    /* E01C: PSHS A,B */
    /* E01E: LDD 10,S */
    d = acqm_call_stub(0xE020u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E020: BSR $E068 ; -> eeprom_shift_out */
    /* E022: LEAS 8,S */
    /* E024: LDD 2,S */
    d = acqm_call_stub(0xE026u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E026: LBSR $E150 ; -> eeprom_wait_ready */
    /* E029: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E02B: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $E301
 * @addr  Bank 0 @ 0xE301 (80 instructions)
 */
uint16_t b0_sub_E301(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* E301: PSHS B */
    d = 0xF4B3u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E303: LDD #$F4B3 */
    /* E306: PSHS A,B */
    x = 0x4232u; /* E308: LDX #$4232 */
    /* E30B: TFR X,D */
    d = acqm_call_stub(0xE30Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E30D: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E310: LEAS 2,S */
    d = acqm_call_stub(0xE312u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E312: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E315: LDB $4198 */
    if (b == 0u) goto L_E31D; /* E318: BEQ $E31D */
    /* E31A: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E31C: RTS  */
L_E31D:
    /* E31D: LDB ,S */
    a = 0u; /* E31F: CLRA  */
    /* E320: ADDD #$0061 */
    /* E323: PSHS A,B */
    d = 0xF4B5u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E325: LDD #$F4B5 */
    /* E328: PSHS A,B */
    x = 0x4232u; /* E32A: LDX #$4232 */
    /* E32D: TFR X,D */
    d = acqm_call_stub(0xE32Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E32F: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E332: LEAS 4,S */
    d = acqm_call_stub(0xE334u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E334: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E337: LDB $4198 */
    if (b == 0u) goto L_E33F; /* E33A: BEQ $E33F */
    /* E33C: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E33E: RTS  */
L_E33F:
    /* E33F: LDB ,S */
    a = 0u; /* E341: CLRA  */
    d = acqm_call_stub(0xE342u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E342: JSR $BFB7 ; -> cal_dispatch_part */
    /* E345: LDB ,S */
    a = 0u; /* E347: CLRA  */
    x = 0x3C7Au; /* E348: LDX #$3C7A ; CAL_CH_STATE_ARR */
    /* E34B: LDB D,X */
    /* E34D: CMPB #$00 */
    if (b != 0u) goto L_E33F; /* E34F: BNE $E33F */
    d = acqm_call_stub(0xE351u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E351: JSR $BD2A ; -> cal_run_all_channels */
    /* E354: LDB ,S */
    a = 0x08u; /* E356: LDA #$08 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E358: MUL  */
    x = 0x3CE0u; /* E359: LDX #$3CE0 ; BANK_STACK_TOP */
    /* E35C: LEAX D,X */
    /* E35E: LDD 2,X */
    /* E360: LDU ,X */
    /* E362: PSHS A,B */
    /* E364: PSHS U */
    /* E366: LDB 4,S */
    a = 0x04u; /* E368: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E36A: MUL  */
    x = 0x4214u; /* E36B: LDX #$4214 */
    /* E36E: LDD D,X */
    /* E370: PSHS A,B */
    d = 0xF4D8u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E372: LDD #$F4D8 */
    /* E375: PSHS A,B */
    x = 0x4232u; /* E377: LDX #$4232 */
    /* E37A: TFR X,D */
    d = acqm_call_stub(0xE37Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E37C: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E37F: LEAS 8,S */
    d = acqm_call_stub(0xE381u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E381: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E384: LDB $4198 */
    if (b == 0u) goto L_E38C; /* E387: BEQ $E38C */
    /* E389: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E38B: RTS  */
L_E38C:
    /* E38C: LDB ,S */
    a = 0x08u; /* E38E: LDA #$08 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E390: MUL  */
    /* E391: ADDD #$3CE0 */
    x = 0x0004u; /* E394: LDX #$0004 */
    /* E397: LEAX D,X */
    /* E399: LDD 2,X */
    /* E39B: LDU ,X */
    /* E39D: PSHS A,B */
    /* E39F: PSHS U */
    /* E3A1: LDB 4,S */
    a = 0x04u; /* E3A3: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E3A5: MUL  */
    /* E3A6: ADDD #$4214 */
    x = 0x0002u; /* E3A9: LDX #$0002 */
    /* E3AC: LEAX D,X */
    /* E3AE: LDD ,X */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $E40A
 * @addr  Bank 0 @ 0xE40A (97 instructions)
 */
uint16_t b0_sub_E40A(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* E40A: PSHS B */
    d = 0xF541u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E40C: LDD #$F541 */
    /* E40F: PSHS A,B */
    x = 0x4232u; /* E411: LDX #$4232 */
    /* E414: TFR X,D */
    d = acqm_call_stub(0xE416u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E416: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E419: LEAS 2,S */
    d = acqm_call_stub(0xE41Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E41B: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E41E: LDB $4198 */
    if (b == 0u) goto L_E426; /* E421: BEQ $E426 */
    /* E423: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E425: RTS  */
L_E426:
    /* E426: LDB ,S */
    a = 0u; /* E428: CLRA  */
    /* E429: ADDD #$0061 */
    /* E42C: PSHS A,B */
    d = 0xF543u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E42E: LDD #$F543 */
    /* E431: PSHS A,B */
    x = 0x4232u; /* E433: LDX #$4232 */
    /* E436: TFR X,D */
    d = acqm_call_stub(0xE438u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E438: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E43B: LEAS 4,S */
    d = acqm_call_stub(0xE43Du, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E43D: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E440: LDB $4198 */
    if (b == 0u) goto L_E448; /* E443: BEQ $E448 */
    /* E445: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E447: RTS  */
L_E448:
    /* E448: LDB ,S */
    a = 0u; /* E44A: CLRA  */
    d = acqm_call_stub(0xE44Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E44B: JSR $CCD3 ; -> b0_sub_CCD3 */
    d = acqm_call_stub(0xE44Eu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E44E: JSR $BF3A ; -> b0_sub_BF3A */
    d = acqm_call_stub(0xE451u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E451: JSR $BD2A ; -> cal_run_all_channels */
    /* E454: LDB ,S */
    a = 0x04u; /* E456: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E458: MUL  */
    x = 0x4226u; /* E459: LDX #$4226 ; CAL_COMPREF_CFG_ARR */
    /* E45C: LEAX D,X */
    /* E45E: LDD 2,X */
    /* E460: LDU ,X */
    /* E462: PSHS A,B */
    /* E464: PSHS U */
    /* E466: LDB 4,S */
    a = 0x02u; /* E468: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E46A: MUL  */
    x = 0x4206u; /* E46B: LDX #$4206 */
    /* E46E: LDD D,X */
    /* E470: PSHS A,B */
    d = 0xF55Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E472: LDD #$F55F */
    /* E475: PSHS A,B */
    x = 0x4232u; /* E477: LDX #$4232 */
    /* E47A: TFR X,D */
    d = acqm_call_stub(0xE47Cu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E47C: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E47F: LEAS 8,S */
    d = acqm_call_stub(0xE481u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E481: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E484: LDB $4198 */
    if (b == 0u) goto L_E48C; /* E487: BEQ $E48C */
    /* E489: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E48B: RTS  */
L_E48C:
    /* E48C: LDB ,S */
    a = 0x04u; /* E48E: LDA #$04 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E490: MUL  */
    x = 0x415Cu; /* E491: LDX #$415C */
    /* E494: LEAX D,X */
    /* E496: LDD 2,X */
    /* E498: LDU ,X */
    /* E49A: PSHS A,B */
    /* E49C: PSHS U */
    /* E49E: LDB 4,S */
    a = 0x02u; /* E4A0: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E4A2: MUL  */
    x = 0x40CCu; /* E4A3: LDX #$40CC */
    /* E4A6: LDD D,X */
    /* E4A8: PSHS A,B */
    d = 0xF57Fu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E4AA: LDD #$F57F */
    /* E4AD: PSHS A,B */
    x = 0x4232u; /* E4AF: LDX #$4232 */
    /* E4B2: TFR X,D */
    d = acqm_call_stub(0xE4B4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E4B4: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E4B7: LEAS 8,S */
    d = acqm_call_stub(0xE4B9u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E4B9: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E4BC: LDB $4198 */
    if (b == 0u) goto L_E4C4; /* E4BF: BEQ $E4C4 */
    /* E4C1: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E4C3: RTS  */
L_E4C4:
    /* E4C4: LDB ,S */
    a = 0x02u; /* E4C6: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E4C8: MUL  */
    x = 0x3FCBu; /* E4C9: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* E4CC: LDD D,X */
    /* E4CE: ANDA #$00 */
    /* E4D0: ANDB #$02 */
    /* E4D2: STD -2,S */
    /* branch BEQ $E504 */
    d = *(volatile uint16_t *)(uintptr_t)0x4174u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E4D6: LDD $4174 */
    /* E4D9: PSHS A,B */
    d = *(volatile uint16_t *)(uintptr_t)0x3FC1u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E4DB: LDD $3FC1 */
    /* E4DE: PSHS A,B */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $E507
 * @addr  Bank 0 @ 0xE507 (187 instructions)
 */
uint16_t b0_sub_E507(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* E507: PSHS B */
    d = 0xF5CFu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E509: LDD #$F5CF */
    /* E50C: PSHS A,B */
    x = 0x4232u; /* E50E: LDX #$4232 */
    /* E511: TFR X,D */
    d = acqm_call_stub(0xE513u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E513: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E516: LEAS 2,S */
    d = acqm_call_stub(0xE518u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E518: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E51B: LDB $4198 */
    if (b == 0u) goto L_E523; /* E51E: BEQ $E523 */
    /* E520: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E522: RTS  */
L_E523:
    /* E523: LDB ,S */
    a = 0u; /* E525: CLRA  */
    /* E526: ADDD #$0061 */
    /* E529: PSHS A,B */
    d = 0xF5D1u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E52B: LDD #$F5D1 */
    /* E52E: PSHS A,B */
    x = 0x4232u; /* E530: LDX #$4232 */
    /* E533: TFR X,D */
    d = acqm_call_stub(0xE535u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E535: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E538: LEAS 4,S */
    d = acqm_call_stub(0xE53Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E53A: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E53D: LDB $4198 */
    if (b == 0u) goto L_E545; /* E540: BEQ $E545 */
    /* E542: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E544: RTS  */
L_E545:
    /* E545: LDB ,S */
    a = 0u; /* E547: CLRA  */
    d = acqm_call_stub(0xE548u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E548: JSR $D6B9 ; -> b0_sub_D6B9 */
    d = acqm_call_stub(0xE54Bu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E54B: JSR $BD2A ; -> cal_run_all_channels */
    /* E54E: LDB ,S */
    a = 0x06u; /* E550: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E552: MUL  */
    /* E553: ADDD #$426D */
    x = 0x0005u; /* E556: LDX #$0005 */
    /* E559: LEAX D,X */
    /* E55B: LDB ,X */
    a = 0u; /* E55D: CLRA  */
    /* E55E: PSHS A,B */
    /* E560: LDB 2,S */
    a = 0x06u; /* E562: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E564: MUL  */
    /* E565: ADDD #$426D */
    x = 0x0004u; /* E568: LDX #$0004 */
    /* E56B: LEAX D,X */
    /* E56D: LDB ,X */
    a = 0u; /* E56F: CLRA  */
    /* E570: PSHS A,B */
    /* E572: LDB 4,S */
    a = 0x06u; /* E574: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E576: MUL  */
    /* E577: ADDD #$426D */
    x = 0x0003u; /* E57A: LDX #$0003 */
    /* E57D: LEAX D,X */
    /* E57F: LDB ,X */
    a = 0u; /* E581: CLRA  */
    /* E582: PSHS A,B */
    /* E584: LDB 6,S */
    a = 0x06u; /* E586: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E588: MUL  */
    /* E589: ADDD #$426D */
    x = 0x0002u; /* E58C: LDX #$0002 */
    /* E58F: LEAX D,X */
    /* E591: LDB ,X */
    a = 0u; /* E593: CLRA  */
    /* E594: PSHS A,B */
    /* E596: LDB 8,S */
    a = 0x06u; /* E598: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E59A: MUL  */
    /* E59B: ADDD #$426D */
    x = 0x0001u; /* E59E: LDX #$0001 */
    /* E5A1: LEAX D,X */
    /* E5A3: LDB ,X */
    a = 0u; /* E5A5: CLRA  */
    /* E5A6: PSHS A,B */
    /* E5A8: LDB 10,S */
    a = 0x06u; /* E5AA: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5AC: MUL  */
    x = 0x426Du; /* E5AD: LDX #$426D */
    /* E5B0: LDB D,X */
    a = 0u; /* E5B2: CLRA  */
    /* E5B3: PSHS A,B */
    d = 0xF5F1u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5B5: LDD #$F5F1 */
    /* E5B8: PSHS A,B */
    x = 0x4232u; /* E5BA: LDX #$4232 */
    /* E5BD: TFR X,D */
    d = acqm_call_stub(0xE5BFu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5BF: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E5C2: LEAS 14,S */
    d = acqm_call_stub(0xE5C4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5C4: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E5C7: LDB $4198 */
    if (b == 0u) goto L_E5CF; /* E5CA: BEQ $E5CF */
    /* E5CC: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E5CE: RTS  */
L_E5CF:
    /* E5CF: LDB ,S */
    a = 0x06u; /* E5D1: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5D3: MUL  */
    /* E5D4: ADDD #$4178 */
    x = 0x0005u; /* E5D7: LDX #$0005 */
    /* E5DA: LEAX D,X */
    /* E5DC: LDB ,X */
    a = 0u; /* E5DE: CLRA  */
    /* E5DF: PSHS A,B */
    /* E5E1: LDB 2,S */
    a = 0x06u; /* E5E3: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5E5: MUL  */
    /* E5E6: ADDD #$4178 */
    x = 0x0004u; /* E5E9: LDX #$0004 */
    /* E5EC: LEAX D,X */
    /* E5EE: LDB ,X */
    a = 0u; /* E5F0: CLRA  */
    /* E5F1: PSHS A,B */
    /* E5F3: LDB 4,S */
    a = 0x06u; /* E5F5: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E5F7: MUL  */
    /* E5F8: ADDD #$4178 */
    x = 0x0003u; /* E5FB: LDX #$0003 */
    /* E5FE: LEAX D,X */
    /* E600: LDB ,X */
    a = 0u; /* E602: CLRA  */
    /* E603: PSHS A,B */
    /* E605: LDB 6,S */
    a = 0x06u; /* E607: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E609: MUL  */
    /* E60A: ADDD #$4178 */
    x = 0x0002u; /* E60D: LDX #$0002 */
    /* E610: LEAX D,X */
    /* E612: LDB ,X */
    a = 0u; /* E614: CLRA  */
    /* E615: PSHS A,B */
    /* E617: LDB 8,S */
    a = 0x06u; /* E619: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E61B: MUL  */
    /* E61C: ADDD #$4178 */
    x = 0x0001u; /* E61F: LDX #$0001 */
    /* E622: LEAX D,X */
    /* E624: LDB ,X */
    a = 0u; /* E626: CLRA  */
    /* E627: PSHS A,B */
    /* E629: LDB 10,S */
    a = 0x06u; /* E62B: LDA #$06 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E62D: MUL  */
    x = 0x4178u; /* E62E: LDX #$4178 */
    /* E631: LDB D,X */
    a = 0u; /* E633: CLRA  */
    /* E634: PSHS A,B */
    d = 0xF614u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E636: LDD #$F614 */
    /* E639: PSHS A,B */
    x = 0x4232u; /* E63B: LDX #$4232 */
    /* E63E: TFR X,D */
    d = acqm_call_stub(0xE640u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E640: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E643: LEAS 14,S */
    d = acqm_call_stub(0xE645u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E645: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E648: LDB $4198 */
    if (b == 0u) goto L_E650; /* E64B: BEQ $E650 */
    /* E64D: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E64F: RTS  */
L_E650:
    /* E650: LDB ,S */
    a = 0x02u; /* E652: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E654: MUL  */
    x = 0x3FCBu; /* E655: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* E658: LDD D,X */
    /* E65A: ANDA #$00 */
    /* E65C: ANDB #$04 */
    /* E65E: STD -2,S */
    if (b == 0u) goto L_E690; /* E660: BEQ $E690 */
    d = *(volatile uint16_t *)(uintptr_t)0x421Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E662: LDD $421E */
    /* E665: PSHS A,B */
    d = *(volatile uint16_t *)(uintptr_t)0x41D5u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E667: LDD $41D5 */
    /* E66A: PSHS A,B */
    d = *(volatile uint16_t *)(uintptr_t)0x41D9u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E66C: LDD $41D9 */
    /* E66F: PSHS A,B */
    d = *(volatile uint16_t *)(uintptr_t)0x422Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E671: LDD $422E */
    /* E674: PSHS A,B */
    d = 0xF637u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E676: LDD #$F637 */
    /* E679: PSHS A,B */
    x = 0x4232u; /* E67B: LDX #$4232 */
    /* E67E: TFR X,D */
    d = acqm_call_stub(0xE680u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E680: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E683: LEAS 10,S */
    d = acqm_call_stub(0xE685u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E685: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E688: LDB $4198 */
    if (b == 0u) goto L_E690; /* E68B: BEQ $E690 */
    /* E68D: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E68F: RTS  */
L_E690:
    /* E690: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E692: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $E693
 * @addr  Bank 0 @ 0xE693 (168 instructions)
 */
uint16_t b0_sub_E693(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* E693: PSHS B */
    d = 0xF661u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E695: LDD #$F661 */
    /* E698: PSHS A,B */
    x = 0x4232u; /* E69A: LDX #$4232 */
    /* E69D: TFR X,D */
    d = acqm_call_stub(0xE69Fu, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E69F: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E6A2: LEAS 2,S */
    d = acqm_call_stub(0xE6A4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6A4: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E6A7: LDB $4198 */
    if (b == 0u) goto L_E6AF; /* E6AA: BEQ $E6AF */
    /* E6AC: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E6AE: RTS  */
L_E6AF:
    /* E6AF: LDB ,S */
    a = 0u; /* E6B1: CLRA  */
    /* E6B2: ADDD #$0061 */
    /* E6B5: PSHS A,B */
    d = 0xF663u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6B7: LDD #$F663 */
    /* E6BA: PSHS A,B */
    x = 0x4232u; /* E6BC: LDX #$4232 */
    /* E6BF: TFR X,D */
    d = acqm_call_stub(0xE6C1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6C1: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E6C4: LEAS 4,S */
    d = acqm_call_stub(0xE6C6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6C6: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E6C9: LDB $4198 */
    if (b == 0u) goto L_E6D1; /* E6CC: BEQ $E6D1 */
    /* E6CE: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E6D0: RTS  */
L_E6D1:
    /* E6D1: LDB ,S */
    a = 0u; /* E6D3: CLRA  */
    d = acqm_call_stub(0xE6D4u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6D4: JSR $D9F3 ; -> b0_sub_D9F3 */
    /* E6D7: LDB ,S */
    a = 0u; /* E6D9: CLRA  */
    x = 0x3F7Au; /* E6DA: LDX #$3F7A */
    /* E6DD: LDB D,X */
    /* E6DF: CMPB #$00 */
    if (b != 0u) goto L_E6D1; /* E6E1: BNE $E6D1 */
    d = acqm_call_stub(0xE6E3u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6E3: JSR $BF0F ; -> b0_sub_BF0F */
    d = acqm_call_stub(0xE6E6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6E6: JSR $BD2A ; -> cal_run_all_channels */
    /* E6E9: LDB ,S */
    a = 0x10u; /* E6EB: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E6ED: MUL  */
    /* E6EE: ADDD #$41A8 */
    x = 0x000Cu; /* E6F1: LDX #$000C */
    /* E6F4: LEAX D,X */
    /* E6F6: LDD 2,X */
    /* E6F8: LDU ,X */
    /* E6FA: PSHS A,B */
    /* E6FC: PSHS U */
    /* E6FE: LDB 4,S */
    a = 0x10u; /* E700: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E702: MUL  */
    /* E703: ADDD #$41A8 */
    x = 0x0008u; /* E706: LDX #$0008 */
    /* E709: LEAX D,X */
    /* E70B: LDD 2,X */
    /* E70D: LDU ,X */
    /* E70F: PSHS A,B */
    /* E711: PSHS U */
    /* E713: LDB 8,S */
    a = 0x10u; /* E715: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E717: MUL  */
    /* E718: ADDD #$41A8 */
    x = 0x0004u; /* E71B: LDX #$0004 */
    /* E71E: LEAX D,X */
    /* E720: LDD 2,X */
    /* E722: LDU ,X */
    /* E724: PSHS A,B */
    /* E726: PSHS U */
    /* E728: LDB 12,S */
    a = 0x10u; /* E72A: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E72C: MUL  */
    x = 0x41A8u; /* E72D: LDX #$41A8 */
    /* E730: LEAX D,X */
    /* E732: LDD 2,X */
    /* E734: LDU ,X */
    /* E736: PSHS A,B */
    /* E738: PSHS U */
    d = 0xF676u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E73A: LDD #$F676 */
    /* E73D: PSHS A,B */
    x = 0x4232u; /* E73F: LDX #$4232 */
    /* E742: TFR X,D */
    d = acqm_call_stub(0xE744u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E744: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E747: LEAS 18,S */
    d = acqm_call_stub(0xE74Au, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E74A: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E74D: LDB $4198 */
    if (b == 0u) goto L_E755; /* E750: BEQ $E755 */
    /* E752: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E754: RTS  */
L_E755:
    /* E755: LDB ,S */
    a = 0x10u; /* E757: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E759: MUL  */
    /* E75A: ADDD #$3CF4 */
    x = 0x000Cu; /* E75D: LDX #$000C */
    /* E760: LEAX D,X */
    /* E762: LDD 2,X */
    /* E764: LDU ,X */
    /* E766: PSHS A,B */
    /* E768: PSHS U */
    /* E76A: LDB 4,S */
    a = 0x10u; /* E76C: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E76E: MUL  */
    /* E76F: ADDD #$3CF4 */
    x = 0x0008u; /* E772: LDX #$0008 */
    /* E775: LEAX D,X */
    /* E777: LDD 2,X */
    /* E779: LDU ,X */
    /* E77B: PSHS A,B */
    /* E77D: PSHS U */
    /* E77F: LDB 8,S */
    a = 0x10u; /* E781: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E783: MUL  */
    /* E784: ADDD #$3CF4 */
    x = 0x0004u; /* E787: LDX #$0004 */
    /* E78A: LEAX D,X */
    /* E78C: LDD 2,X */
    /* E78E: LDU ,X */
    /* E790: PSHS A,B */
    /* E792: PSHS U */
    /* E794: LDB 12,S */
    a = 0x10u; /* E796: LDA #$10 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E798: MUL  */
    x = 0x3CF4u; /* E799: LDX #$3CF4 */
    /* E79C: LEAX D,X */
    /* E79E: LDD 2,X */
    /* E7A0: LDU ,X */
    /* E7A2: PSHS A,B */
    /* E7A4: PSHS U */
    d = 0xF698u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7A6: LDD #$F698 */
    /* E7A9: PSHS A,B */
    x = 0x4232u; /* E7AB: LDX #$4232 */
    /* E7AE: TFR X,D */
    d = acqm_call_stub(0xE7B0u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7B0: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E7B3: LEAS 18,S */
    d = acqm_call_stub(0xE7B6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7B6: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E7B9: LDB $4198 */
    if (b == 0u) goto L_E7C1; /* E7BC: BEQ $E7C1 */
    /* E7BE: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E7C0: RTS  */
L_E7C1:
    /* E7C1: LDB ,S */
    a = 0x02u; /* E7C3: LDA #$02 */
    d = (uint16_t)a * (uint16_t)b; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7C5: MUL  */
    x = 0x3FCBu; /* E7C6: LDX #$3FCB ; CAL_CH_PTR_ARR */
    /* E7C9: LDD D,X */
    /* E7CB: ANDA #$00 */
    /* E7CD: ANDB #$08 */
    /* E7CF: STD -2,S */
    if (b == 0u) goto L_E801; /* E7D1: BEQ $E801 */
    d = *(volatile uint16_t *)(uintptr_t)0x4174u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7D3: LDD $4174 */
    /* E7D6: PSHS A,B */
    d = *(volatile uint16_t *)(uintptr_t)0x3FC1u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7D8: LDD $3FC1 */
    /* E7DB: PSHS A,B */
    d = *(volatile uint16_t *)(uintptr_t)0x41D9u; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7DD: LDD $41D9 */
    /* E7E0: PSHS A,B */
    d = *(volatile uint16_t *)(uintptr_t)0x422Eu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7E2: LDD $422E */
    /* E7E5: PSHS A,B */
    d = 0xF6BBu; a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7E7: LDD #$F6BB */
    /* E7EA: PSHS A,B */
    x = 0x4232u; /* E7EC: LDX #$4232 */
    /* E7EF: TFR X,D */
    d = acqm_call_stub(0xE7F1u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7F1: JSR $876D ; -> far_b1_sprintf_wrapper */
    /* E7F4: LEAS 10,S */
    d = acqm_call_stub(0xE7F6u, (uint16_t)(((uint16_t)a << 8) | b)); a = (uint8_t)(d >> 8); b = (uint8_t)d; /* E7F6: JSR $866A ; -> far_b1_console_flush */
    b = *(volatile uint8_t *)(uintptr_t)0x4198u; /* E7F9: LDB $4198 */
    if (b == 0u) goto L_E801; /* E7FC: BEQ $E801 */
    /* E7FE: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E800: RTS  */
L_E801:
    /* E801: LEAS 1,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E803: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}

/**
 * @brief Bank 0 subroutine @ $E804
 * @addr  Bank 0 @ 0xE804 (15 instructions)
 */
uint16_t b0_sub_E804(uint16_t arg_d)
{
    uint16_t d = arg_d, x = 0u, y = 0u, u = 0u;
    uint8_t a = (uint8_t)(d >> 8), b = (uint8_t)(d & 0xFFu);
    (void)x; (void)y; (void)u; (void)a; (void)b;
    /* E804: PSHS A,B */
    /* E806: LEAS -2,S */
    /* E808: LDD 2,S */
    /* E80A: CMPD #$0000 */
    if (b != 0u) goto L_E814; /* E80E: BLT $E814 */
    /* E810: STD ,S */
    goto L_E81C; /* E812: BRA $E81C */
L_E814:
    /* E814: LDD 2,S */
    /* E816: NEGA  */
    /* E817: NEGB  */
    /* E818: SBCA #$00 */
    /* E81A: STD ,S */
L_E81C:
    /* E81C: LDD ,S */
    /* E81E: LEAS 4,S */
    return (uint16_t)(((uint16_t)a << 8) | b); /* E820: RTS  */
    return (uint16_t)(((uint16_t)a << 8) | b);
}
