; =============================================================================
; Tektronix 11801 Acquisition MPU (ACQM, Board A25) — Bank 1 Disassembly (Part 2)
; File: bank1_exercisers_crt_data.asm
; Scope: Bank 1 $BA45..$FFEF (file 0xBA45..0xFFEF, 17,835 bytes)
;        Console/Menu I/O Helpers ($BA45..$BCED),
;        Interactive Service Exercisers ($BCEE..$DC17),
;        C/Float/sprintf/_doprnt Runtime ($DC18..$EDBF),
;        Data Tables, Diagnostic Tree, _ctype_, String Pool ($EDC0..$FC7C),
;        Tail Padding ($FC7D..$FFEF).
; =============================================================================

; @BANK 1

; -------------------------------------------------------------------------
; console_puts @ $BA45: Send string to Executive diagnostic console (far-call ID 44)
; -------------------------------------------------------------------------
console_puts:
  BA45: 34 06           PSHS   A,B
  BA47: AE E4           LDX    ,S
  BA49: EC 81           LDD    ,X++
  BA4B: AF E4           STX    ,S
  BA4D: 34 06           PSHS   A,B
  BA4F: 8E 42 32        LDX    #$4232
  BA52: 1F 10           TFR    X,D
  BA54: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  BA57: 32 62           LEAS   2,S
  BA59: 8D 0E           BSR    $BA69                ; -> console_flush
  BA5B: F6 41 98        LDB    $4198
  BA5E: 27 02           BEQ    $BA62
  BA60: 20 04           BRA    $BA66
  BA62: EC F4           LDD    [,S]
  BA64: 26 E1           BNE    $BA47
  BA66: 32 62           LEAS   2,S
  BA68: 39              RTS

; -------------------------------------------------------------------------
; console_flush @ $BA69: Flush console output buffer to Executive (far-call ID 43)
; -------------------------------------------------------------------------
console_flush:
  BA69: 7F 45 D5        CLR    $45D5
  BA6C: CC 00 0D        LDD    #$000D
  BA6F: FD 42 30        STD    $4230
  BA72: 8E 42 30        LDX    #$4230
  BA75: 34 10           PSHS   X
  BA77: CC 00 1D        LDD    #$001D
  BA7A: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BA7D: 32 62           LEAS   2,S
  BA7F: F6 45 D5        LDB    $45D5
  BA82: 26 05           BNE    $BA89
  BA84: F6 41 98        LDB    $4198
  BA87: 27 F6           BEQ    $BA7F
  BA89: 39              RTS

; -------------------------------------------------------------------------
; console_printf_1 @ $BA8A: Formatted console output with 1 arg (far-call ID 47)
; -------------------------------------------------------------------------
console_printf_1:
  BA8A: 34 06           PSHS   A,B
  BA8C: EC E4           LDD    ,S
  BA8E: 34 06           PSHS   A,B
  BA90: 8E 42 32        LDX    #$4232
  BA93: 1F 10           TFR    X,D
  BA95: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  BA98: 32 62           LEAS   2,S
  BA9A: 8D CD           BSR    $BA69                ; -> console_flush
  BA9C: EC 66           LDD    6,S
  BA9E: 34 06           PSHS   A,B
  BAA0: EC 66           LDD    6,S
  BAA2: 8D 66           BSR    $BB0A                ; -> b1_sub_BB0A
  BAA4: 32 62           LEAS   2,S
  BAA6: 32 62           LEAS   2,S
  BAA8: 39              RTS

; -------------------------------------------------------------------------
; console_printf_2 @ $BAA9: Formatted console output with 2 args (far-call ID 48)
; -------------------------------------------------------------------------
console_printf_2:
  BAA9: 34 06           PSHS   A,B
  BAAB: EC E4           LDD    ,S
  BAAD: 34 06           PSHS   A,B
  BAAF: 8E 42 32        LDX    #$4232
  BAB2: 1F 10           TFR    X,D
  BAB4: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  BAB7: 32 62           LEAS   2,S
  BAB9: 8D AE           BSR    $BA69                ; -> console_flush
  BABB: EC 66           LDD    6,S
  BABD: 34 06           PSHS   A,B
  BABF: EC 66           LDD    6,S
  BAC1: 8D 7D           BSR    $BB40                ; -> b1_sub_BB40
  BAC3: 32 62           LEAS   2,S
  BAC5: 32 62           LEAS   2,S
  BAC7: 39              RTS

; -------------------------------------------------------------------------
; console_printf_3 @ $BAC8: Formatted console output with 3 args (far-call ID 49)
; -------------------------------------------------------------------------
console_printf_3:
  BAC8: 34 06           PSHS   A,B
  BACA: EC E4           LDD    ,S
  BACC: 34 06           PSHS   A,B
  BACE: 8E 42 32        LDX    #$4232
  BAD1: 1F 10           TFR    X,D
  BAD3: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  BAD6: 32 62           LEAS   2,S
  BAD8: 8D 8F           BSR    $BA69                ; -> console_flush
  BADA: EC 6A           LDD    10,S
  BADC: EE 68           LDU    8,S
  BADE: 34 06           PSHS   A,B
  BAE0: 34 40           PSHS   U
  BAE2: EC 6A           LDD    10,S
  BAE4: EE 68           LDU    8,S
  BAE6: 17 00 8D        LBSR   $BB76                ; -> b1_sub_BB76
  BAE9: 32 64           LEAS   4,S
  BAEB: 32 62           LEAS   2,S
  BAED: 39              RTS

; -------------------------------------------------------------------------
; console_printf_4 @ $BAEE: Formatted console output with 4 args (far-call ID 50)
; -------------------------------------------------------------------------
console_printf_4:
  BAEE: 34 06           PSHS   A,B
  BAF0: EC E4           LDD    ,S
  BAF2: 34 06           PSHS   A,B
  BAF4: 8E 42 32        LDX    #$4232
  BAF7: 1F 10           TFR    X,D
  BAF9: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  BAFC: 32 62           LEAS   2,S
  BAFE: 17 FF 68        LBSR   $BA69                ; -> console_flush
  BB01: EC 64           LDD    4,S
  BB03: 17 00 E6        LBSR   $BBEC                ; -> b1_sub_BBEC
  BB06: 4F              CLRA
  BB07: 32 62           LEAS   2,S
  BB09: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BB0A @ $BB0A: Bank 1 subroutine @ $BB0A
; -------------------------------------------------------------------------
b1_sub_BB0A:
  BB0A: 34 06           PSHS   A,B
  BB0C: 32 7A           LEAS   -6,S
  BB0E: CC 00 13        LDD    #$0013
  BB11: ED E4           STD    ,S
  BB13: EC 66           LDD    6,S
  BB15: BD 81 73        JSR    $8173                ; -> swap_bytes
  BB18: ED 62           STD    2,S
  BB1A: EC 6A           LDD    10,S
  BB1C: BD 81 73        JSR    $8173                ; -> swap_bytes
  BB1F: ED 64           STD    4,S
  BB21: 7F 45 D5        CLR    $45D5
  BB24: 30 E4           LEAX   ,S
  BB26: 34 10           PSHS   X
  BB28: CC 00 03        LDD    #$0003
  BB2B: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BB2E: 32 62           LEAS   2,S
  BB30: F6 45 D5        LDB    $45D5
  BB33: 26 05           BNE    $BB3A
  BB35: F6 41 98        LDB    $4198
  BB38: 27 F6           BEQ    $BB30
  BB3A: FC 45 CE        LDD    $45CE
  BB3D: 32 68           LEAS   8,S
  BB3F: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BB40 @ $BB40: Bank 1 subroutine @ $BB40
; -------------------------------------------------------------------------
b1_sub_BB40:
  BB40: 34 06           PSHS   A,B
  BB42: 32 7A           LEAS   -6,S
  BB44: CC 00 11        LDD    #$0011
  BB47: ED E4           STD    ,S
  BB49: EC 66           LDD    6,S
  BB4B: BD 81 73        JSR    $8173                ; -> swap_bytes
  BB4E: ED 62           STD    2,S
  BB50: EC 6A           LDD    10,S
  BB52: BD 81 73        JSR    $8173                ; -> swap_bytes
  BB55: ED 64           STD    4,S
  BB57: 7F 45 D5        CLR    $45D5
  BB5A: 30 E4           LEAX   ,S
  BB5C: 34 10           PSHS   X
  BB5E: CC 00 03        LDD    #$0003
  BB61: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BB64: 32 62           LEAS   2,S
  BB66: F6 45 D5        LDB    $45D5
  BB69: 26 05           BNE    $BB70
  BB6B: F6 41 98        LDB    $4198
  BB6E: 27 F6           BEQ    $BB66
  BB70: FC 45 CE        LDD    $45CE
  BB73: 32 68           LEAS   8,S
  BB75: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BB76 @ $BB76: Bank 1 subroutine @ $BB76
; -------------------------------------------------------------------------
b1_sub_BB76:
  BB76: 34 06           PSHS   A,B
  BB78: 34 40           PSHS   U
  BB7A: 32 70           LEAS   -16,S
  BB7C: CC 00 0F        LDD    #$000F
  BB7F: ED E4           STD    ,S
  BB81: EC E8 12        LDD    18,S
  BB84: EE E8 10        LDU    16,S
  BB87: ED 6C           STD    12,S
  BB89: EF 6A           STU    10,S
  BB8B: EC 6A           LDD    10,S
  BB8D: ED 6E           STD    14,S
  BB8F: EC 6C           LDD    12,S
  BB91: BD 81 73        JSR    $8173                ; -> swap_bytes
  BB94: ED 6A           STD    10,S
  BB96: EC 6E           LDD    14,S
  BB98: BD 81 73        JSR    $8173                ; -> swap_bytes
  BB9B: ED 6C           STD    12,S
  BB9D: EC 6C           LDD    12,S
  BB9F: EE 6A           LDU    10,S
  BBA1: ED 64           STD    4,S
  BBA3: EF 62           STU    2,S
  BBA5: EC E8 18        LDD    24,S
  BBA8: EE E8 16        LDU    22,S
  BBAB: ED 6C           STD    12,S
  BBAD: EF 6A           STU    10,S
  BBAF: EC 6A           LDD    10,S
  BBB1: ED 6E           STD    14,S
  BBB3: EC 6C           LDD    12,S
  BBB5: BD 81 73        JSR    $8173                ; -> swap_bytes
  BBB8: ED 6A           STD    10,S
  BBBA: EC 6E           LDD    14,S
  BBBC: BD 81 73        JSR    $8173                ; -> swap_bytes
  BBBF: ED 6C           STD    12,S
  BBC1: EC 6C           LDD    12,S
  BBC3: EE 6A           LDU    10,S
  BBC5: ED 68           STD    8,S
  BBC7: EF 66           STU    6,S
  BBC9: 7F 45 D5        CLR    $45D5
  BBCC: 30 E4           LEAX   ,S
  BBCE: 34 10           PSHS   X
  BBD0: CC 00 05        LDD    #$0005
  BBD3: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BBD6: 32 62           LEAS   2,S
  BBD8: F6 45 D5        LDB    $45D5
  BBDB: 26 05           BNE    $BBE2
  BBDD: F6 41 98        LDB    $4198
  BBE0: 27 F6           BEQ    $BBD8
  BBE2: FC 45 D0        LDD    $45D0
  BBE5: FE 45 CE        LDU    $45CE
  BBE8: 32 E8 14        LEAS   20,S
  BBEB: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BBEC @ $BBEC: Bank 1 subroutine @ $BBEC
; -------------------------------------------------------------------------
b1_sub_BBEC:
  BBEC: 34 06           PSHS   A,B
  BBEE: 32 72           LEAS   -14,S
  BBF0: CC 00 15        LDD    #$0015
  BBF3: ED E4           STD    ,S
  BBF5: EC 6E           LDD    14,S
  BBF7: 34 06           PSHS   A,B
  BBF9: 30 64           LEAX   4,S
  BBFB: 1F 10           TFR    X,D
  BBFD: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  BC00: 32 62           LEAS   2,S
  BC02: 7F 45 D5        CLR    $45D5
  BC05: 30 E4           LEAX   ,S
  BC07: 34 10           PSHS   X
  BC09: CC 00 07        LDD    #$0007
  BC0C: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BC0F: 32 62           LEAS   2,S
  BC11: F6 45 D5        LDB    $45D5
  BC14: 26 05           BNE    $BC1B
  BC16: F6 41 98        LDB    $4198
  BC19: 27 F6           BEQ    $BC11
  BC1B: F6 45 CE        LDB    $45CE
  BC1E: 4F              CLRA
  BC1F: 32 E8 10        LEAS   16,S
  BC22: 39              RTS

; -------------------------------------------------------------------------
; console_print_menu @ $BC23: Display null-terminated menu string list (far-call ID 46)
; -------------------------------------------------------------------------
console_print_menu:
  BC23: 32 7F           LEAS   -1,S
  BC25: CC F3 D7        LDD    #$F3D7
  BC28: 34 06           PSHS   A,B
  BC2A: CC F3 C4        LDD    #$F3C4
  BC2D: 17 FE BE        LBSR   $BAEE                ; -> console_printf_4
  BC30: 32 62           LEAS   2,S
  BC32: E7 E4           STB    ,S
  BC34: C1 61           CMPB   #$61
  BC36: 26 05           BNE    $BC3D
  BC38: 5F              CLRB
  BC39: 4F              CLRA
  BC3A: 32 61           LEAS   1,S
  BC3C: 39              RTS
  BC3D: CC 00 01        LDD    #$0001
  BC40: 32 61           LEAS   1,S
  BC42: 39              RTS
  BC43: 32 61           LEAS   1,S
  BC45: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BC46 @ $BC46: Bank 1 subroutine @ $BC46
; -------------------------------------------------------------------------
b1_sub_BC46:
  BC46: 32 7F           LEAS   -1,S
  BC48: CC F3 F6        LDD    #$F3F6
  BC4B: 34 06           PSHS   A,B
  BC4D: CC F3 DA        LDD    #$F3DA
  BC50: 17 FE 9B        LBSR   $BAEE                ; -> console_printf_4
  BC53: 32 62           LEAS   2,S
  BC55: E7 E4           STB    ,S
  BC57: 4F              CLRA
  BC58: C3 FF CF        ADDD   #$FFCF
  BC5B: 32 61           LEAS   1,S
  BC5D: 39              RTS

; -------------------------------------------------------------------------
; console_clear @ $BC5E: Clear Executive diagnostic console screen (far-call ID 42)
; -------------------------------------------------------------------------
console_clear:
  BC5E: 32 7C           LEAS   -4,S
  BC60: CC 00 0C        LDD    #$000C
  BC63: ED E4           STD    ,S
  BC65: C6 04           LDB    #$04
  BC67: E7 62           STB    2,S
  BC69: 7F 45 D5        CLR    $45D5
  BC6C: 30 E4           LEAX   ,S
  BC6E: 34 10           PSHS   X
  BC70: CC 00 02        LDD    #$0002
  BC73: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BC76: 32 62           LEAS   2,S
  BC78: F6 45 D5        LDB    $45D5
  BC7B: 26 05           BNE    $BC82
  BC7D: F6 41 98        LDB    $4198
  BC80: 27 F6           BEQ    $BC78
  BC82: 32 64           LEAS   4,S
  BC84: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BC85 @ $BC85: Bank 1 subroutine @ $BC85
; -------------------------------------------------------------------------
b1_sub_BC85:
  BC85: 34 06           PSHS   A,B
  BC87: 32 7C           LEAS   -4,S
  BC89: CC 00 0E        LDD    #$000E
  BC8C: ED E4           STD    ,S
  BC8E: EC 64           LDD    4,S
  BC90: BD 81 73        JSR    $8173                ; -> swap_bytes
  BC93: ED 62           STD    2,S
  BC95: 7F 45 D5        CLR    $45D5
  BC98: 30 E4           LEAX   ,S
  BC9A: 34 10           PSHS   X
  BC9C: CC 00 02        LDD    #$0002
  BC9F: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BCA2: 32 62           LEAS   2,S
  BCA4: F6 45 D5        LDB    $45D5
  BCA7: 26 05           BNE    $BCAE
  BCA9: F6 41 98        LDB    $4198
  BCAC: 27 F6           BEQ    $BCA4
  BCAE: 32 66           LEAS   6,S
  BCB0: 39              RTS

; -------------------------------------------------------------------------
; console_prompt_choice @ $BCB1: Prompt user and validate single-char choice (far-call ID 45)
; -------------------------------------------------------------------------
console_prompt_choice:
  BCB1: 32 7E           LEAS   -2,S
  BCB3: CC F3 FB        LDD    #$F3FB
  BCB6: 34 06           PSHS   A,B
  BCB8: 8E 42 32        LDX    #$4232
  BCBB: 1F 10           TFR    X,D
  BCBD: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  BCC0: 32 62           LEAS   2,S
  BCC2: 17 FD A4        LBSR   $BA69                ; -> console_flush
  BCC5: F6 41 98        LDB    $4198
  BCC8: 27 03           BEQ    $BCCD
  BCCA: 32 62           LEAS   2,S
  BCCC: 39              RTS
  BCCD: CC 00 16        LDD    #$0016
  BCD0: ED E4           STD    ,S
  BCD2: 7F 45 D5        CLR    $45D5
  BCD5: 30 E4           LEAX   ,S
  BCD7: 34 10           PSHS   X
  BCD9: CC 00 01        LDD    #$0001
  BCDC: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  BCDF: 32 62           LEAS   2,S
  BCE1: F6 45 D5        LDB    $45D5
  BCE4: 26 05           BNE    $BCEB
  BCE6: F6 41 98        LDB    $4198
  BCE9: 27 F6           BEQ    $BCE1
  BCEB: 32 62           LEAS   2,S
  BCED: 39              RTS

; -------------------------------------------------------------------------
; exerciser_22_dacs @ $BCEE: Exerciser 22: Interactive DACs exerciser menu
; -------------------------------------------------------------------------
exerciser_22_dacs:
  BCEE: 34 06           PSHS   A,B
  BCF0: 32 78           LEAS   -8,S
  BCF2: BD 92 C5        JSR    $92C5                ; -> get_diag_abort_flag
  BCF5: C6 20           LDB    #$20
  BCF7: E7 F8 08        STB    [8,S]
  BCFA: BD BC 5E        JSR    $BC5E                ; -> console_clear
  BCFD: 8E F0 60        LDX    #$F060
  BD00: 1F 10           TFR    X,D
  BD02: BD BA 45        JSR    $BA45                ; -> console_puts
  BD05: F6 41 98        LDB    $4198
  BD08: 27 03           BEQ    $BD0D
  BD0A: 32 6A           LEAS   10,S
  BD0C: 39              RTS
  BD0D: CC F5 17        LDD    #$F517
  BD10: 34 06           PSHS   A,B
  BD12: CC F5 0C        LDD    #$F50C
  BD15: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  BD18: 32 62           LEAS   2,S
  BD1A: E7 E4           STB    ,S
  BD1C: F6 41 98        LDB    $4198
  BD1F: 27 03           BEQ    $BD24
  BD21: 32 6A           LEAS   10,S
  BD23: 39              RTS
  BD24: BD BC 5E        JSR    $BC5E                ; -> console_clear
  BD27: 8E F0 78        LDX    #$F078
  BD2A: 1F 10           TFR    X,D
  BD2C: BD BA 45        JSR    $BA45                ; -> console_puts
  BD2F: F6 41 98        LDB    $4198
  BD32: 27 03           BEQ    $BD37
  BD34: 32 6A           LEAS   10,S
  BD36: 39              RTS
  BD37: CC F5 31        LDD    #$F531
  BD3A: 34 06           PSHS   A,B
  BD3C: CC F5 21        LDD    #$F521
  BD3F: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  BD42: 32 62           LEAS   2,S
  BD44: E7 61           STB    1,S
  BD46: F6 41 98        LDB    $4198
  BD49: 27 03           BEQ    $BD4E
  BD4B: 32 6A           LEAS   10,S
  BD4D: 39              RTS
  BD4E: E6 61           LDB    1,S
  BD50: C1 31           CMPB   #$31
  BD52: 27 06           BEQ    $BD5A
  BD54: C1 33           CMPB   #$33
  BD56: 27 26           BEQ    $BD7E
  BD58: 20 61           BRA    $BDBB
  BD5A: E6 E4           LDB    ,S
  BD5C: C1 31           CMPB   #$31
  BD5E: 27 5B           BEQ    $BDBB
  BD60: C1 32           CMPB   #$32
  BD62: 27 57           BEQ    $BDBB
  BD64: 86 02           LDA    #$02
  BD66: 3D              MUL
  BD67: 8E EF EC        LDX    #$EFEC
  BD6A: EC 8B           LDD    D,X
  BD6C: 34 06           PSHS   A,B
  BD6E: 5F              CLRB
  BD6F: 4F              CLRA
  BD70: 34 06           PSHS   A,B
  BD72: CC F5 35        LDD    #$F535
  BD75: BD BA 8A        JSR    $BA8A                ; -> console_printf_1
  BD78: 32 64           LEAS   4,S
  BD7A: ED 62           STD    2,S
  BD7C: 20 3D           BRA    $BDBB
  BD7E: E6 E4           LDB    ,S
  BD80: 86 02           LDA    #$02
  BD82: 3D              MUL
  BD83: 8E EF EC        LDX    #$EFEC
  BD86: EC 8B           LDD    D,X
  BD88: 34 06           PSHS   A,B
  BD8A: 5F              CLRB
  BD8B: 4F              CLRA
  BD8C: 34 06           PSHS   A,B
  BD8E: CC F5 4E        LDD    #$F54E
  BD91: BD BA 8A        JSR    $BA8A                ; -> console_printf_1
  BD94: 32 64           LEAS   4,S
  BD96: ED 64           STD    4,S
  BD98: F6 41 98        LDB    $4198
  BD9B: 27 02           BEQ    $BD9F
  BD9D: 20 1C           BRA    $BDBB
  BD9F: E6 E4           LDB    ,S
  BDA1: 86 02           LDA    #$02
  BDA3: 3D              MUL
  BDA4: 8E EF EC        LDX    #$EFEC
  BDA7: EC 8B           LDD    D,X
  BDA9: 34 06           PSHS   A,B
  BDAB: 5F              CLRB
  BDAC: 4F              CLRA
  BDAD: 34 06           PSHS   A,B
  BDAF: CC F5 6D        LDD    #$F56D
  BDB2: BD BA 8A        JSR    $BA8A                ; -> console_printf_1
  BDB5: 32 64           LEAS   4,S
  BDB7: ED 66           STD    6,S
  BDB9: 20 00           BRA    $BDBB
  BDBB: F6 41 98        LDB    $4198
  BDBE: 27 03           BEQ    $BDC3
  BDC0: 32 6A           LEAS   10,S
  BDC2: 39              RTS
  BDC3: E6 E4           LDB    ,S
  BDC5: C0 31           SUBB   #$31
  BDC7: C1 08           CMPB   #$08
  BDC9: 10 22 00 F5     LBHI   $BEC2
  BDCD: 4F              CLRA
  BDCE: 8E BD D5        LDX    #$BDD5
  BDD1: 58              ASLB
  BDD2: 49              ROLA
  BDD3: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $BDD5 (9 entries) ---
  BDD5: BD E7           FDB    $BDE7                ; case 0 -> $BDE7
  BDD7: BD FA           FDB    $BDFA                ; case 1 -> $BDFA
  BDD9: BE 0D           FDB    $BE0D                ; case 2 -> $BE0D
  BDDB: BE 24           FDB    $BE24                ; case 3 -> $BE24
  BDDD: BE 3B           FDB    $BE3B                ; case 4 -> $BE3B
  BDDF: BE 56           FDB    $BE56                ; case 5 -> $BE56
  BDE1: BE 71           FDB    $BE71                ; case 6 -> $BE71
  BDE3: BE 8C           FDB    $BE8C                ; case 7 -> $BE8C
  BDE5: BE A7           FDB    $BEA7                ; case 8 -> $BEA7
  BDE7: EC 66           LDD    6,S
  BDE9: 34 06           PSHS   A,B
  BDEB: EC 66           LDD    6,S
  BDED: 34 06           PSHS   A,B
  BDEF: E6 65           LDB    5,S
  BDF1: 4F              CLRA
  BDF2: 17 00 E5        LBSR   $BEDA                ; -> b1_sub_BEDA
  BDF5: 32 64           LEAS   4,S
  BDF7: 16 00 C8        LBRA   $BEC2
  BDFA: EC 66           LDD    6,S
  BDFC: 34 06           PSHS   A,B
  BDFE: EC 66           LDD    6,S
  BE00: 34 06           PSHS   A,B
  BE02: E6 65           LDB    5,S
  BE04: 4F              CLRA
  BE05: 17 03 19        LBSR   $C121                ; -> b1_sub_C121
  BE08: 32 64           LEAS   4,S
  BE0A: 16 00 B5        LBRA   $BEC2
  BE0D: EC 66           LDD    6,S
  BE0F: 34 06           PSHS   A,B
  BE11: EC 66           LDD    6,S
  BE13: 34 06           PSHS   A,B
  BE15: EC 66           LDD    6,S
  BE17: 34 06           PSHS   A,B
  BE19: E6 67           LDB    7,S
  BE1B: 4F              CLRA
  BE1C: 17 04 9B        LBSR   $C2BA                ; -> b1_sub_C2BA
  BE1F: 32 66           LEAS   6,S
  BE21: 16 00 9E        LBRA   $BEC2
  BE24: EC 66           LDD    6,S
  BE26: 34 06           PSHS   A,B
  BE28: EC 66           LDD    6,S
  BE2A: 34 06           PSHS   A,B
  BE2C: EC 66           LDD    6,S
  BE2E: 34 06           PSHS   A,B
  BE30: E6 67           LDB    7,S
  BE32: 4F              CLRA
  BE33: 17 05 83        LBSR   $C3B9                ; -> b1_sub_C3B9
  BE36: 32 66           LEAS   6,S
  BE38: 16 00 87        LBRA   $BEC2
  BE3B: EC 66           LDD    6,S
  BE3D: 34 06           PSHS   A,B
  BE3F: EC 66           LDD    6,S
  BE41: 34 06           PSHS   A,B
  BE43: EC 66           LDD    6,S
  BE45: 34 06           PSHS   A,B
  BE47: E6 67           LDB    7,S
  BE49: 4F              CLRA
  BE4A: 34 06           PSHS   A,B
  BE4C: FC EE 54        LDD    $EE54
  BE4F: 17 06 84        LBSR   $C4D6                ; -> b1_sub_C4D6
  BE52: 32 68           LEAS   8,S
  BE54: 20 6C           BRA    $BEC2
  BE56: EC 66           LDD    6,S
  BE58: 34 06           PSHS   A,B
  BE5A: EC 66           LDD    6,S
  BE5C: 34 06           PSHS   A,B
  BE5E: EC 66           LDD    6,S
  BE60: 34 06           PSHS   A,B
  BE62: E6 67           LDB    7,S
  BE64: 4F              CLRA
  BE65: 34 06           PSHS   A,B
  BE67: FC EE 50        LDD    $EE50
  BE6A: 17 06 69        LBSR   $C4D6                ; -> b1_sub_C4D6
  BE6D: 32 68           LEAS   8,S
  BE6F: 20 51           BRA    $BEC2
  BE71: EC 66           LDD    6,S
  BE73: 34 06           PSHS   A,B
  BE75: EC 66           LDD    6,S
  BE77: 34 06           PSHS   A,B
  BE79: EC 66           LDD    6,S
  BE7B: 34 06           PSHS   A,B
  BE7D: E6 67           LDB    7,S
  BE7F: 4F              CLRA
  BE80: 34 06           PSHS   A,B
  BE82: FC EE 52        LDD    $EE52
  BE85: 17 07 89        LBSR   $C611                ; -> b1_sub_C611
  BE88: 32 68           LEAS   8,S
  BE8A: 20 36           BRA    $BEC2
  BE8C: EC 66           LDD    6,S
  BE8E: 34 06           PSHS   A,B
  BE90: EC 66           LDD    6,S
  BE92: 34 06           PSHS   A,B
  BE94: EC 66           LDD    6,S
  BE96: 34 06           PSHS   A,B
  BE98: E6 67           LDB    7,S
  BE9A: 4F              CLRA
  BE9B: 34 06           PSHS   A,B
  BE9D: FC EE 58        LDD    $EE58
  BEA0: 17 06 33        LBSR   $C4D6                ; -> b1_sub_C4D6
  BEA3: 32 68           LEAS   8,S
  BEA5: 20 1B           BRA    $BEC2
  BEA7: EC 66           LDD    6,S
  BEA9: 34 06           PSHS   A,B
  BEAB: EC 66           LDD    6,S
  BEAD: 34 06           PSHS   A,B
  BEAF: EC 66           LDD    6,S
  BEB1: 34 06           PSHS   A,B
  BEB3: E6 67           LDB    7,S
  BEB5: 4F              CLRA
  BEB6: 34 06           PSHS   A,B
  BEB8: FC EE 56        LDD    $EE56
  BEBB: 17 06 18        LBSR   $C4D6                ; -> b1_sub_C4D6
  BEBE: 32 68           LEAS   8,S
  BEC0: 20 00           BRA    $BEC2
  BEC2: F6 41 98        LDB    $4198
  BEC5: 27 03           BEQ    $BECA
  BEC7: 32 6A           LEAS   10,S
  BEC9: 39              RTS
  BECA: BD BC B1        JSR    $BCB1                ; -> console_prompt_choice
  BECD: F6 41 98        LDB    $4198
  BED0: 10 27 FE 26     LBEQ   $BCFA
  BED4: 32 6A           LEAS   10,S
  BED6: 39              RTS
  BED7: 16 FE 20        LBRA   $BCFA

; -------------------------------------------------------------------------
; b1_sub_BEDA @ $BEDA: Bank 1 subroutine @ $BEDA
; -------------------------------------------------------------------------
b1_sub_BEDA:
  BEDA: 34 04           PSHS   B
  BEDC: 32 E8 ED        LEAS   -19,S
  BEDF: CC 3F FF        LDD    #$3FFF
  BEE2: ED 6F           STD    15,S
  BEE4: E6 E8 13        LDB    19,S
  BEE7: C1 31           CMPB   #$31
  BEE9: 26 73           BNE    $BF5E
  BEEB: CC F5 AF        LDD    #$F5AF
  BEEE: 34 06           PSHS   A,B
  BEF0: CC F5 8D        LDD    #$F58D
  BEF3: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  BEF6: 32 62           LEAS   2,S
  BEF8: E7 67           STB    7,S
  BEFA: F6 41 98        LDB    $4198
  BEFD: 27 04           BEQ    $BF03
  BEFF: 32 E8 14        LEAS   20,S
  BF02: 39              RTS
  BF03: E6 67           LDB    7,S
  BF05: C1 6D           CMPB   #$6D
  BF07: 26 3A           BNE    $BF43
  BF09: CC 00 00        LDD    #$0000
  BF0C: CE 44 FA        LDU    #$44FA
  BF0F: 34 06           PSHS   A,B
  BF11: 34 40           PSHS   U
  BF13: CC 00 00        LDD    #$0000
  BF16: CE C4 FA        LDU    #$C4FA
  BF19: 34 06           PSHS   A,B
  BF1B: 34 40           PSHS   U
  BF1D: CC F5 B2        LDD    #$F5B2
  BF20: BD BA C8        JSR    $BAC8                ; -> console_printf_3
  BF23: 32 68           LEAS   8,S
  BF25: ED 65           STD    5,S
  BF27: EF 63           STU    3,S
  BF29: F6 41 98        LDB    $4198
  BF2C: 27 04           BEQ    $BF32
  BF2E: 32 E8 14        LEAS   20,S
  BF31: 39              RTS
  BF32: CC F5 CC        LDD    #$F5CC
  BF35: 34 06           PSHS   A,B
  BF37: CC F5 BB        LDD    #$F5BB
  BF3A: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  BF3D: 32 62           LEAS   2,S
  BF3F: E7 68           STB    8,S
  BF41: 20 12           BRA    $BF55
  BF43: EC 6F           LDD    15,S
  BF45: 34 06           PSHS   A,B
  BF47: 5F              CLRB
  BF48: 4F              CLRA
  BF49: 34 06           PSHS   A,B
  BF4B: CC F5 CF        LDD    #$F5CF
  BF4E: BD BA 8A        JSR    $BA8A                ; -> console_printf_1
  BF51: 32 64           LEAS   4,S
  BF53: ED 61           STD    1,S
  BF55: F6 41 98        LDB    $4198
  BF58: 27 04           BEQ    $BF5E
  BF5A: 32 E8 14        LEAS   20,S
  BF5D: 39              RTS
  BF5E: BD BC 23        JSR    $BC23                ; -> console_print_menu
  BF61: E7 E4           STB    ,S
  BF63: F6 41 98        LDB    $4198
  BF66: 27 04           BEQ    $BF6C
  BF68: 32 E8 14        LEAS   20,S
  BF6B: 39              RTS
  BF6C: E6 E4           LDB    ,S
  BF6E: 26 1B           BNE    $BF8B
  BF70: CC 00 01        LDD    #$0001
  BF73: 34 06           PSHS   A,B
  BF75: CC 00 02        LDD    #$0002
  BF78: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  BF7B: 32 62           LEAS   2,S
  BF7D: 5F              CLRB
  BF7E: 4F              CLRA
  BF7F: 34 06           PSHS   A,B
  BF81: CC 00 01        LDD    #$0001
  BF84: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  BF87: 32 62           LEAS   2,S
  BF89: 20 16           BRA    $BFA1
  BF8B: 5F              CLRB
  BF8C: 4F              CLRA
  BF8D: 34 06           PSHS   A,B
  BF8F: CC 00 02        LDD    #$0002
  BF92: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  BF95: 32 62           LEAS   2,S
  BF97: CC 00 01        LDD    #$0001
  BF9A: 34 06           PSHS   A,B
  BF9C: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  BF9F: 32 62           LEAS   2,S
  BFA1: 5F              CLRB
  BFA2: 4F              CLRA
  BFA3: 34 06           PSHS   A,B
  BFA5: CC 00 08        LDD    #$0008
  BFA8: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  BFAB: 32 62           LEAS   2,S
  BFAD: 5F              CLRB
  BFAE: 4F              CLRA
  BFAF: 34 06           PSHS   A,B
  BFB1: CC 00 04        LDD    #$0004
  BFB4: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  BFB7: 32 62           LEAS   2,S
  BFB9: E6 9F EE 1A     LDB    [$EE1A]
  BFBD: C4 FD           ANDB   #$FD
  BFBF: E7 9F EE 1A     STB    [$EE1A]
  BFC3: E6 E4           LDB    ,S
  BFC5: CB 28           ADDB   #$28
  BFC7: E7 9F EE 42     STB    [$EE42]
  BFCB: E6 E8 13        LDB    19,S
  BFCE: C1 31           CMPB   #$31
  BFD0: 27 0D           BEQ    $BFDF
  BFD2: C1 32           CMPB   #$32
  BFD4: 27 51           BEQ    $C027
  BFD6: C1 33           CMPB   #$33
  BFD8: 10 27 00 C6     LBEQ   $C0A2
  BFDC: 16 01 34        LBRA   $C113
  BFDF: E6 67           LDB    7,S
  BFE1: C1 6D           CMPB   #$6D
  BFE3: 26 33           BNE    $C018
  BFE5: E6 68           LDB    8,S
  BFE7: C1 2B           CMPB   #$2B
  BFE9: 26 07           BNE    $BFF2
  BFEB: 5F              CLRB
  BFEC: 4F              CLRA
  BFED: ED E8 11        STD    17,S
  BFF0: 20 06           BRA    $BFF8
  BFF2: CC 00 01        LDD    #$0001
  BFF5: ED E8 11        STD    17,S
  BFF8: EC E8 11        LDD    17,S
  BFFB: 34 06           PSHS   A,B
  BFFD: EC 67           LDD    7,S
  BFFF: EE 65           LDU    5,S
  C001: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  C004: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  C008: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  C00B: 34 06           PSHS   A,B
  C00D: E6 64           LDB    4,S
  C00F: 4F              CLRA
  C010: BD 89 B4        JSR    $89B4                ; -> far_set_oscor_dac
  C013: 32 64           LEAS   4,S
  C015: 16 00 FB        LBRA   $C113
  C018: EC 61           LDD    1,S
  C01A: 34 06           PSHS   A,B
  C01C: E6 62           LDB    2,S
  C01E: 4F              CLRA
  C01F: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  C022: 32 62           LEAS   2,S
  C024: 16 00 EC        LBRA   $C113
  C027: 5F              CLRB
  C028: 4F              CLRA
  C029: ED 6D           STD    13,S
  C02B: 20 20           BRA    $C04D
  C02D: EC 6D           LDD    13,S
  C02F: 34 06           PSHS   A,B
  C031: E6 62           LDB    2,S
  C033: 4F              CLRA
  C034: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  C037: 32 62           LEAS   2,S
  C039: CC 00 01        LDD    #$0001
  C03C: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C03F: F6 41 98        LDB    $4198
  C042: 27 02           BEQ    $C046
  C044: 20 0E           BRA    $C054
  C046: EC 6D           LDD    13,S
  C048: C3 00 04        ADDD   #$0004
  C04B: ED 6D           STD    13,S
  C04D: EC 6F           LDD    15,S
  C04F: 10 A3 6D        CMPD   13,S
  C052: 2C D9           BGE    $C02D
  C054: F6 41 98        LDB    $4198
  C057: 27 02           BEQ    $C05B
  C059: 20 37           BRA    $C092
  C05B: EC 6F           LDD    15,S
  C05D: ED 6D           STD    13,S
  C05F: 20 20           BRA    $C081
  C061: EC 6D           LDD    13,S
  C063: 34 06           PSHS   A,B
  C065: E6 62           LDB    2,S
  C067: 4F              CLRA
  C068: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  C06B: 32 62           LEAS   2,S
  C06D: CC 00 01        LDD    #$0001
  C070: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C073: F6 41 98        LDB    $4198
  C076: 27 02           BEQ    $C07A
  C078: 20 0F           BRA    $C089
  C07A: EC 6D           LDD    13,S
  C07C: 83 00 04        SUBD   #$0004
  C07F: ED 6D           STD    13,S
  C081: EC 6D           LDD    13,S
  C083: 10 83 00 00     CMPD   #$0000
  C087: 2C D8           BGE    $C061
  C089: F6 41 98        LDB    $4198
  C08C: 27 99           BEQ    $C027
  C08E: 20 02           BRA    $C092
  C090: 20 95           BRA    $C027
  C092: 5F              CLRB
  C093: 4F              CLRA
  C094: 34 06           PSHS   A,B
  C096: 34 06           PSHS   A,B
  C098: E6 64           LDB    4,S
  C09A: 4F              CLRA
  C09B: BD 89 B4        JSR    $89B4                ; -> far_set_oscor_dac
  C09E: 32 64           LEAS   4,S
  C0A0: 20 71           BRA    $C113
  C0A2: CC 00 FA        LDD    #$00FA
  C0A5: ED 69           STD    9,S
  C0A7: EC E8 16        LDD    22,S
  C0AA: 34 06           PSHS   A,B
  C0AC: E6 62           LDB    2,S
  C0AE: 4F              CLRA
  C0AF: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  C0B2: 32 62           LEAS   2,S
  C0B4: CC 00 01        LDD    #$0001
  C0B7: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C0BA: 5F              CLRB
  C0BB: 4F              CLRA
  C0BC: ED 6B           STD    11,S
  C0BE: 20 06           BRA    $C0C6
  C0C0: 6C 6C           INC    12,S
  C0C2: 26 02           BNE    $C0C6
  C0C4: 6C 6B           INC    11,S
  C0C6: EC 6B           LDD    11,S
  C0C8: 10 A3 69        CMPD   9,S
  C0CB: 25 F3           BCS    $C0C0
  C0CD: F6 41 98        LDB    $4198
  C0D0: 27 02           BEQ    $C0D4
  C0D2: 20 2F           BRA    $C103
  C0D4: EC E8 18        LDD    24,S
  C0D7: 34 06           PSHS   A,B
  C0D9: E6 62           LDB    2,S
  C0DB: 4F              CLRA
  C0DC: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  C0DF: 32 62           LEAS   2,S
  C0E1: CC 00 01        LDD    #$0001
  C0E4: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C0E7: 5F              CLRB
  C0E8: 4F              CLRA
  C0E9: ED 6B           STD    11,S
  C0EB: 20 06           BRA    $C0F3
  C0ED: 6C 6C           INC    12,S
  C0EF: 26 02           BNE    $C0F3
  C0F1: 6C 6B           INC    11,S
  C0F3: EC 6B           LDD    11,S
  C0F5: 10 A3 69        CMPD   9,S
  C0F8: 25 F3           BCS    $C0ED
  C0FA: F6 41 98        LDB    $4198
  C0FD: 27 A8           BEQ    $C0A7
  C0FF: 20 02           BRA    $C103
  C101: 20 A4           BRA    $C0A7
  C103: 5F              CLRB
  C104: 4F              CLRA
  C105: 34 06           PSHS   A,B
  C107: 34 06           PSHS   A,B
  C109: E6 64           LDB    4,S
  C10B: 4F              CLRA
  C10C: BD 89 B4        JSR    $89B4                ; -> far_set_oscor_dac
  C10F: 32 64           LEAS   4,S
  C111: 20 00           BRA    $C113
  C113: E6 9F EE 1A     LDB    [$EE1A]
  C117: CA 02           ORB    #$02
  C119: E7 9F EE 1A     STB    [$EE1A]
  C11D: 32 E8 14        LEAS   20,S
  C120: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_C121 @ $C121: Bank 1 subroutine @ $C121
; -------------------------------------------------------------------------
b1_sub_C121:
  C121: 34 04           PSHS   B
  C123: 32 70           LEAS   -16,S
  C125: CC 3F FF        LDD    #$3FFF
  C128: ED 6E           STD    14,S
  C12A: E6 E8 10        LDB    16,S
  C12D: C1 31           CMPB   #$31
  C12F: 26 5B           BNE    $C18C
  C131: CC F6 0A        LDD    #$F60A
  C134: 34 06           PSHS   A,B
  C136: CC F5 E8        LDD    #$F5E8
  C139: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  C13C: 32 62           LEAS   2,S
  C13E: E7 67           STB    7,S
  C140: F6 41 98        LDB    $4198
  C143: 27 04           BEQ    $C149
  C145: 32 E8 11        LEAS   17,S
  C148: 39              RTS
  C149: E6 67           LDB    7,S
  C14B: C1 6D           CMPB   #$6D
  C14D: 26 22           BNE    $C171
  C14F: CC 00 00        LDD    #$0000
  C152: CE 44 FA        LDU    #$44FA
  C155: 34 06           PSHS   A,B
  C157: 34 40           PSHS   U
  C159: CC 00 00        LDD    #$0000
  C15C: CE C4 FA        LDU    #$C4FA
  C15F: 34 06           PSHS   A,B
  C161: 34 40           PSHS   U
  C163: CC F6 0D        LDD    #$F60D
  C166: BD BA C8        JSR    $BAC8                ; -> console_printf_3
  C169: 32 68           LEAS   8,S
  C16B: ED 65           STD    5,S
  C16D: EF 63           STU    3,S
  C16F: 20 12           BRA    $C183
  C171: EC 6E           LDD    14,S
  C173: 34 06           PSHS   A,B
  C175: 5F              CLRB
  C176: 4F              CLRA
  C177: 34 06           PSHS   A,B
  C179: CC F6 16        LDD    #$F616
  C17C: BD BA 8A        JSR    $BA8A                ; -> console_printf_1
  C17F: 32 64           LEAS   4,S
  C181: ED 61           STD    1,S
  C183: F6 41 98        LDB    $4198
  C186: 27 04           BEQ    $C18C
  C188: 32 E8 11        LEAS   17,S
  C18B: 39              RTS
  C18C: BD BC 23        JSR    $BC23                ; -> console_print_menu
  C18F: E7 E4           STB    ,S
  C191: F6 41 98        LDB    $4198
  C194: 27 04           BEQ    $C19A
  C196: 32 E8 11        LEAS   17,S
  C199: 39              RTS
  C19A: E6 E4           LDB    ,S
  C19C: CB 2A           ADDB   #$2A
  C19E: E7 9F EE 42     STB    [$EE42]
  C1A2: E6 E8 10        LDB    16,S
  C1A5: C1 31           CMPB   #$31
  C1A7: 27 0D           BEQ    $C1B6
  C1A9: C1 32           CMPB   #$32
  C1AB: 27 39           BEQ    $C1E6
  C1AD: C1 33           CMPB   #$33
  C1AF: 10 27 00 A0     LBEQ   $C253
  C1B3: 16 01 00        LBRA   $C2B6
  C1B6: E6 67           LDB    7,S
  C1B8: C1 6D           CMPB   #$6D
  C1BA: 26 1B           BNE    $C1D7
  C1BC: EC 65           LDD    5,S
  C1BE: EE 63           LDU    3,S
  C1C0: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  C1C3: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  C1C7: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  C1CA: 34 06           PSHS   A,B
  C1CC: E6 62           LDB    2,S
  C1CE: 4F              CLRA
  C1CF: BD 89 99        JSR    $8999                ; -> far_set_head_strobe_dac
  C1D2: 32 62           LEAS   2,S
  C1D4: 16 00 DF        LBRA   $C2B6
  C1D7: EC 61           LDD    1,S
  C1D9: 34 06           PSHS   A,B
  C1DB: E6 62           LDB    2,S
  C1DD: 4F              CLRA
  C1DE: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  C1E1: 32 62           LEAS   2,S
  C1E3: 16 00 D0        LBRA   $C2B6
  C1E6: 5F              CLRB
  C1E7: 4F              CLRA
  C1E8: ED 6C           STD    12,S
  C1EA: 20 1A           BRA    $C206
  C1EC: EC 6C           LDD    12,S
  C1EE: 34 06           PSHS   A,B
  C1F0: E6 62           LDB    2,S
  C1F2: 4F              CLRA
  C1F3: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  C1F6: 32 62           LEAS   2,S
  C1F8: F6 41 98        LDB    $4198
  C1FB: 27 02           BEQ    $C1FF
  C1FD: 20 0E           BRA    $C20D
  C1FF: EC 6C           LDD    12,S
  C201: C3 00 04        ADDD   #$0004
  C204: ED 6C           STD    12,S
  C206: EC 6E           LDD    14,S
  C208: 10 A3 6C        CMPD   12,S
  C20B: 2C DF           BGE    $C1EC
  C20D: F6 41 98        LDB    $4198
  C210: 27 02           BEQ    $C214
  C212: 20 31           BRA    $C245
  C214: EC 6E           LDD    14,S
  C216: ED 6C           STD    12,S
  C218: 20 1A           BRA    $C234
  C21A: EC 6C           LDD    12,S
  C21C: 34 06           PSHS   A,B
  C21E: E6 62           LDB    2,S
  C220: 4F              CLRA
  C221: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  C224: 32 62           LEAS   2,S
  C226: F6 41 98        LDB    $4198
  C229: 27 02           BEQ    $C22D
  C22B: 20 0F           BRA    $C23C
  C22D: EC 6C           LDD    12,S
  C22F: 83 00 04        SUBD   #$0004
  C232: ED 6C           STD    12,S
  C234: EC 6C           LDD    12,S
  C236: 10 83 00 00     CMPD   #$0000
  C23A: 2C DE           BGE    $C21A
  C23C: F6 41 98        LDB    $4198
  C23F: 27 A5           BEQ    $C1E6
  C241: 20 02           BRA    $C245
  C243: 20 A1           BRA    $C1E6
  C245: 5F              CLRB
  C246: 4F              CLRA
  C247: 34 06           PSHS   A,B
  C249: E6 62           LDB    2,S
  C24B: 4F              CLRA
  C24C: BD 89 99        JSR    $8999                ; -> far_set_head_strobe_dac
  C24F: 32 62           LEAS   2,S
  C251: 20 63           BRA    $C2B6
  C253: CC 00 FA        LDD    #$00FA
  C256: ED 68           STD    8,S
  C258: EC E8 13        LDD    19,S
  C25B: 34 06           PSHS   A,B
  C25D: E6 62           LDB    2,S
  C25F: 4F              CLRA
  C260: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  C263: 32 62           LEAS   2,S
  C265: 5F              CLRB
  C266: 4F              CLRA
  C267: ED 6A           STD    10,S
  C269: 20 06           BRA    $C271
  C26B: 6C 6B           INC    11,S
  C26D: 26 02           BNE    $C271
  C26F: 6C 6A           INC    10,S
  C271: EC 6A           LDD    10,S
  C273: 10 A3 68        CMPD   8,S
  C276: 25 F3           BCS    $C26B
  C278: F6 41 98        LDB    $4198
  C27B: 27 02           BEQ    $C27F
  C27D: 20 29           BRA    $C2A8
  C27F: EC E8 15        LDD    21,S
  C282: 34 06           PSHS   A,B
  C284: E6 62           LDB    2,S
  C286: 4F              CLRA
  C287: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  C28A: 32 62           LEAS   2,S
  C28C: 5F              CLRB
  C28D: 4F              CLRA
  C28E: ED 6A           STD    10,S
  C290: 20 06           BRA    $C298
  C292: 6C 6B           INC    11,S
  C294: 26 02           BNE    $C298
  C296: 6C 6A           INC    10,S
  C298: EC 6A           LDD    10,S
  C29A: 10 A3 68        CMPD   8,S
  C29D: 25 F3           BCS    $C292
  C29F: F6 41 98        LDB    $4198
  C2A2: 27 B4           BEQ    $C258
  C2A4: 20 02           BRA    $C2A8
  C2A6: 20 B0           BRA    $C258
  C2A8: 5F              CLRB
  C2A9: 4F              CLRA
  C2AA: 34 06           PSHS   A,B
  C2AC: E6 62           LDB    2,S
  C2AE: 4F              CLRA
  C2AF: BD 89 99        JSR    $8999                ; -> far_set_head_strobe_dac
  C2B2: 32 62           LEAS   2,S
  C2B4: 20 00           BRA    $C2B6
  C2B6: 32 E8 11        LEAS   17,S
  C2B9: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_C2BA @ $C2BA: Bank 1 subroutine @ $C2BA
; -------------------------------------------------------------------------
b1_sub_C2BA:
  C2BA: 34 04           PSHS   B
  C2BC: 32 79           LEAS   -7,S
  C2BE: C6 FF           LDB    #$FF
  C2C0: E7 66           STB    6,S
  C2C2: BD BC 23        JSR    $BC23                ; -> console_print_menu
  C2C5: E7 E4           STB    ,S
  C2C7: F6 41 98        LDB    $4198
  C2CA: 27 03           BEQ    $C2CF
  C2CC: 32 68           LEAS   8,S
  C2CE: 39              RTS
  C2CF: E6 E4           LDB    ,S
  C2D1: CB 18           ADDB   #$18
  C2D3: E7 9F EE 42     STB    [$EE42]
  C2D7: E6 67           LDB    7,S
  C2D9: C1 31           CMPB   #$31
  C2DB: 27 0B           BEQ    $C2E8
  C2DD: C1 32           CMPB   #$32
  C2DF: 27 16           BEQ    $C2F7
  C2E1: C1 33           CMPB   #$33
  C2E3: 27 6F           BEQ    $C354
  C2E5: 16 00 CE        LBRA   $C3B6
  C2E8: E6 E4           LDB    ,S
  C2EA: 4F              CLRA
  C2EB: BE EE 3A        LDX    $EE3A
  C2EE: 30 8B           LEAX   D,X
  C2F0: E6 6B           LDB    11,S
  C2F2: E7 84           STB    ,X
  C2F4: 16 00 BF        LBRA   $C3B6
  C2F7: 6F 65           CLR    5,S
  C2F9: 20 15           BRA    $C310
  C2FB: E6 E4           LDB    ,S
  C2FD: 4F              CLRA
  C2FE: BE EE 3A        LDX    $EE3A
  C301: 30 8B           LEAX   D,X
  C303: E6 65           LDB    5,S
  C305: E7 84           STB    ,X
  C307: F6 41 98        LDB    $4198
  C30A: 27 02           BEQ    $C30E
  C30C: 20 08           BRA    $C316
  C30E: 6C 65           INC    5,S
  C310: E6 66           LDB    6,S
  C312: E1 65           CMPB   5,S
  C314: 26 E5           BNE    $C2FB
  C316: F6 41 98        LDB    $4198
  C319: 27 02           BEQ    $C31D
  C31B: 20 28           BRA    $C345
  C31D: E6 66           LDB    6,S
  C31F: E7 65           STB    5,S
  C321: 20 15           BRA    $C338
  C323: E6 E4           LDB    ,S
  C325: 4F              CLRA
  C326: BE EE 3A        LDX    $EE3A
  C329: 30 8B           LEAX   D,X
  C32B: E6 65           LDB    5,S
  C32D: E7 84           STB    ,X
  C32F: F6 41 98        LDB    $4198
  C332: 27 02           BEQ    $C336
  C334: 20 06           BRA    $C33C
  C336: 6A 65           DEC    5,S
  C338: E6 65           LDB    5,S
  C33A: 26 E7           BNE    $C323
  C33C: F6 41 98        LDB    $4198
  C33F: 27 B6           BEQ    $C2F7
  C341: 20 02           BRA    $C345
  C343: 20 B2           BRA    $C2F7
  C345: CC 00 80        LDD    #$0080
  C348: 34 06           PSHS   A,B
  C34A: E6 62           LDB    2,S
  C34C: 4F              CLRA
  C34D: BD 89 D4        JSR    $89D4                ; -> far_write_dac_mux
  C350: 32 62           LEAS   2,S
  C352: 20 62           BRA    $C3B6
  C354: CC 00 FA        LDD    #$00FA
  C357: ED 61           STD    1,S
  C359: E6 E4           LDB    ,S
  C35B: 4F              CLRA
  C35C: BE EE 3A        LDX    $EE3A
  C35F: 30 8B           LEAX   D,X
  C361: E6 6D           LDB    13,S
  C363: E7 84           STB    ,X
  C365: 5F              CLRB
  C366: 4F              CLRA
  C367: ED 63           STD    3,S
  C369: 20 06           BRA    $C371
  C36B: 6C 64           INC    4,S
  C36D: 26 02           BNE    $C371
  C36F: 6C 63           INC    3,S
  C371: EC 63           LDD    3,S
  C373: 10 A3 61        CMPD   1,S
  C376: 25 F3           BCS    $C36B
  C378: F6 41 98        LDB    $4198
  C37B: 27 02           BEQ    $C37F
  C37D: 20 28           BRA    $C3A7
  C37F: E6 E4           LDB    ,S
  C381: 4F              CLRA
  C382: BE EE 3A        LDX    $EE3A
  C385: 30 8B           LEAX   D,X
  C387: E6 6F           LDB    15,S
  C389: E7 84           STB    ,X
  C38B: 5F              CLRB
  C38C: 4F              CLRA
  C38D: ED 63           STD    3,S
  C38F: 20 06           BRA    $C397
  C391: 6C 64           INC    4,S
  C393: 26 02           BNE    $C397
  C395: 6C 63           INC    3,S
  C397: EC 63           LDD    3,S
  C399: 10 A3 61        CMPD   1,S
  C39C: 25 F3           BCS    $C391
  C39E: F6 41 98        LDB    $4198
  C3A1: 27 B6           BEQ    $C359
  C3A3: 20 02           BRA    $C3A7
  C3A5: 20 B2           BRA    $C359
  C3A7: CC 00 80        LDD    #$0080
  C3AA: 34 06           PSHS   A,B
  C3AC: E6 62           LDB    2,S
  C3AE: 4F              CLRA
  C3AF: BD 89 D4        JSR    $89D4                ; -> far_write_dac_mux
  C3B2: 32 62           LEAS   2,S
  C3B4: 20 00           BRA    $C3B6
  C3B6: 32 68           LEAS   8,S
  C3B8: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_C3B9 @ $C3B9: Bank 1 subroutine @ $C3B9
; -------------------------------------------------------------------------
b1_sub_C3B9:
  C3B9: 34 04           PSHS   B
  C3BB: 32 77           LEAS   -9,S
  C3BD: CC 0F FF        LDD    #$0FFF
  C3C0: ED 67           STD    7,S
  C3C2: BD BC 23        JSR    $BC23                ; -> console_print_menu
  C3C5: E7 E4           STB    ,S
  C3C7: F6 41 98        LDB    $4198
  C3CA: 27 03           BEQ    $C3CF
  C3CC: 32 6A           LEAS   10,S
  C3CE: 39              RTS
  C3CF: E6 E4           LDB    ,S
  C3D1: CB 10           ADDB   #$10
  C3D3: E7 9F EE 42     STB    [$EE42]
  C3D7: E6 69           LDB    9,S
  C3D9: C1 31           CMPB   #$31
  C3DB: 27 0D           BEQ    $C3EA
  C3DD: C1 32           CMPB   #$32
  C3DF: 27 1A           BEQ    $C3FB
  C3E1: C1 33           CMPB   #$33
  C3E3: 10 27 00 85     LBEQ   $C46C
  C3E7: 16 00 E9        LBRA   $C4D3
  C3EA: E6 E4           LDB    ,S
  C3EC: 86 02           LDA    #$02
  C3EE: 3D              MUL
  C3EF: BE EE 3C        LDX    $EE3C
  C3F2: 30 8B           LEAX   D,X
  C3F4: EC 6C           LDD    12,S
  C3F6: ED 84           STD    ,X
  C3F8: 16 00 D8        LBRA   $C4D3
  C3FB: 5F              CLRB
  C3FC: 4F              CLRA
  C3FD: ED 65           STD    5,S
  C3FF: 20 1B           BRA    $C41C
  C401: E6 E4           LDB    ,S
  C403: 86 02           LDA    #$02
  C405: 3D              MUL
  C406: BE EE 3C        LDX    $EE3C
  C409: 30 8B           LEAX   D,X
  C40B: EC 65           LDD    5,S
  C40D: ED 84           STD    ,X
  C40F: F6 41 98        LDB    $4198
  C412: 27 02           BEQ    $C416
  C414: 20 0D           BRA    $C423
  C416: 6C 66           INC    6,S
  C418: 26 02           BNE    $C41C
  C41A: 6C 65           INC    5,S
  C41C: EC 67           LDD    7,S
  C41E: 10 A3 65        CMPD   5,S
  C421: 2C DE           BGE    $C401
  C423: F6 41 98        LDB    $4198
  C426: 27 02           BEQ    $C42A
  C428: 20 33           BRA    $C45D
  C42A: EC 67           LDD    7,S
  C42C: ED 65           STD    5,S
  C42E: 20 1C           BRA    $C44C
  C430: E6 E4           LDB    ,S
  C432: 86 02           LDA    #$02
  C434: 3D              MUL
  C435: BE EE 3C        LDX    $EE3C
  C438: 30 8B           LEAX   D,X
  C43A: EC 65           LDD    5,S
  C43C: ED 84           STD    ,X
  C43E: F6 41 98        LDB    $4198
  C441: 27 02           BEQ    $C445
  C443: 20 0F           BRA    $C454
  C445: EC 65           LDD    5,S
  C447: 83 00 01        SUBD   #$0001
  C44A: ED 65           STD    5,S
  C44C: EC 65           LDD    5,S
  C44E: 10 83 00 00     CMPD   #$0000
  C452: 2C DC           BGE    $C430
  C454: F6 41 98        LDB    $4198
  C457: 27 A2           BEQ    $C3FB
  C459: 20 02           BRA    $C45D
  C45B: 20 9E           BRA    $C3FB
  C45D: CC 00 C8        LDD    #$00C8
  C460: 34 06           PSHS   A,B
  C462: E6 62           LDB    2,S
  C464: 4F              CLRA
  C465: BD 89 7D        JSR    $897D                ; -> far_set_gain_stage_and_dac
  C468: 32 62           LEAS   2,S
  C46A: 20 67           BRA    $C4D3
  C46C: CC 00 FA        LDD    #$00FA
  C46F: ED 61           STD    1,S
  C471: E6 E4           LDB    ,S
  C473: 86 02           LDA    #$02
  C475: 3D              MUL
  C476: BE EE 3C        LDX    $EE3C
  C479: 30 8B           LEAX   D,X
  C47B: EC 6E           LDD    14,S
  C47D: ED 84           STD    ,X
  C47F: 5F              CLRB
  C480: 4F              CLRA
  C481: ED 63           STD    3,S
  C483: 20 06           BRA    $C48B
  C485: 6C 64           INC    4,S
  C487: 26 02           BNE    $C48B
  C489: 6C 63           INC    3,S
  C48B: EC 63           LDD    3,S
  C48D: 10 A3 61        CMPD   1,S
  C490: 25 F3           BCS    $C485
  C492: F6 41 98        LDB    $4198
  C495: 27 02           BEQ    $C499
  C497: 20 2B           BRA    $C4C4
  C499: E6 E4           LDB    ,S
  C49B: 86 02           LDA    #$02
  C49D: 3D              MUL
  C49E: BE EE 3C        LDX    $EE3C
  C4A1: 30 8B           LEAX   D,X
  C4A3: EC E8 10        LDD    16,S
  C4A6: ED 84           STD    ,X
  C4A8: 5F              CLRB
  C4A9: 4F              CLRA
  C4AA: ED 63           STD    3,S
  C4AC: 20 06           BRA    $C4B4
  C4AE: 6C 64           INC    4,S
  C4B0: 26 02           BNE    $C4B4
  C4B2: 6C 63           INC    3,S
  C4B4: EC 63           LDD    3,S
  C4B6: 10 A3 61        CMPD   1,S
  C4B9: 25 F3           BCS    $C4AE
  C4BB: F6 41 98        LDB    $4198
  C4BE: 27 B1           BEQ    $C471
  C4C0: 20 02           BRA    $C4C4
  C4C2: 20 AD           BRA    $C471
  C4C4: CC 00 C8        LDD    #$00C8
  C4C7: 34 06           PSHS   A,B
  C4C9: E6 62           LDB    2,S
  C4CB: 4F              CLRA
  C4CC: BD 89 7D        JSR    $897D                ; -> far_set_gain_stage_and_dac
  C4CF: 32 62           LEAS   2,S
  C4D1: 20 00           BRA    $C4D3
  C4D3: 32 6A           LEAS   10,S
  C4D5: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_C4D6 @ $C4D6: Bank 1 subroutine @ $C4D6
; -------------------------------------------------------------------------
b1_sub_C4D6:
  C4D6: 34 06           PSHS   A,B
  C4D8: 32 79           LEAS   -7,S
  C4DA: C6 FF           LDB    #$FF
  C4DC: E7 66           STB    6,S
  C4DE: BD BC 46        JSR    $BC46                ; -> b1_sub_BC46
  C4E1: E7 E4           STB    ,S
  C4E3: F6 41 98        LDB    $4198
  C4E6: 27 03           BEQ    $C4EB
  C4E8: 32 69           LEAS   9,S
  C4EA: 39              RTS
  C4EB: EC 67           LDD    7,S
  C4ED: 10 B3 EE 56     CMPD   $EE56
  C4F1: 26 0D           BNE    $C500
  C4F3: E6 E4           LDB    ,S
  C4F5: 54              LSRB
  C4F6: E7 E4           STB    ,S
  C4F8: C6 13           LDB    #$13
  C4FA: E0 E4           SUBB   ,S
  C4FC: E7 9F EE 42     STB    [$EE42]
  C500: FC EE 54        LDD    $EE54
  C503: 10 A3 67        CMPD   7,S
  C506: 26 08           BNE    $C510
  C508: E6 E4           LDB    ,S
  C50A: CB 08           ADDB   #$08
  C50C: E7 9F EE 42     STB    [$EE42]
  C510: FC EE 50        LDD    $EE50
  C513: 10 A3 67        CMPD   7,S
  C516: 26 08           BNE    $C520
  C518: E6 E4           LDB    ,S
  C51A: CB 0C           ADDB   #$0C
  C51C: E7 9F EE 42     STB    [$EE42]
  C520: EC 67           LDD    7,S
  C522: 10 B3 EE 58     CMPD   $EE58
  C526: 26 06           BNE    $C52E
  C528: E6 E4           LDB    ,S
  C52A: E7 9F EE 42     STB    [$EE42]
  C52E: E6 6C           LDB    12,S
  C530: C1 31           CMPB   #$31
  C532: 27 0B           BEQ    $C53F
  C534: C1 32           CMPB   #$32
  C536: 27 15           BEQ    $C54D
  C538: C1 33           CMPB   #$33
  C53A: 27 6E           BEQ    $C5AA
  C53C: 16 00 CF        LBRA   $C60E
  C53F: E6 E4           LDB    ,S
  C541: 4F              CLRA
  C542: AE 67           LDX    7,S
  C544: 30 8B           LEAX   D,X
  C546: E6 6E           LDB    14,S
  C548: E7 84           STB    ,X
  C54A: 16 00 C1        LBRA   $C60E
  C54D: 6F 65           CLR    5,S
  C54F: 20 14           BRA    $C565
  C551: E6 E4           LDB    ,S
  C553: 4F              CLRA
  C554: AE 67           LDX    7,S
  C556: 30 8B           LEAX   D,X
  C558: E6 65           LDB    5,S
  C55A: E7 84           STB    ,X
  C55C: F6 41 98        LDB    $4198
  C55F: 27 02           BEQ    $C563
  C561: 20 08           BRA    $C56B
  C563: 6C 65           INC    5,S
  C565: E6 66           LDB    6,S
  C567: E1 65           CMPB   5,S
  C569: 26 E6           BNE    $C551
  C56B: F6 41 98        LDB    $4198
  C56E: 27 02           BEQ    $C572
  C570: 20 27           BRA    $C599
  C572: E6 66           LDB    6,S
  C574: E7 65           STB    5,S
  C576: 20 14           BRA    $C58C
  C578: E6 E4           LDB    ,S
  C57A: 4F              CLRA
  C57B: AE 67           LDX    7,S
  C57D: 30 8B           LEAX   D,X
  C57F: E6 65           LDB    5,S
  C581: E7 84           STB    ,X
  C583: F6 41 98        LDB    $4198
  C586: 27 02           BEQ    $C58A
  C588: 20 06           BRA    $C590
  C58A: 6A 65           DEC    5,S
  C58C: E6 65           LDB    5,S
  C58E: 26 E8           BNE    $C578
  C590: F6 41 98        LDB    $4198
  C593: 27 B8           BEQ    $C54D
  C595: 20 02           BRA    $C599
  C597: 20 B4           BRA    $C54D
  C599: E6 E4           LDB    ,S
  C59B: 4F              CLRA
  C59C: AE 67           LDX    7,S
  C59E: 30 8B           LEAX   D,X
  C5A0: 34 10           PSHS   X
  C5A2: E6 68           LDB    8,S
  C5A4: 44              LSRA
  C5A5: 56              RORB
  C5A6: E7 F1           STB    [,S++]
  C5A8: 20 64           BRA    $C60E
  C5AA: CC 00 FA        LDD    #$00FA
  C5AD: ED 61           STD    1,S
  C5AF: E6 E4           LDB    ,S
  C5B1: 4F              CLRA
  C5B2: AE 67           LDX    7,S
  C5B4: 30 8B           LEAX   D,X
  C5B6: E6 E8 10        LDB    16,S
  C5B9: E7 84           STB    ,X
  C5BB: 5F              CLRB
  C5BC: 4F              CLRA
  C5BD: ED 63           STD    3,S
  C5BF: 20 06           BRA    $C5C7
  C5C1: 6C 64           INC    4,S
  C5C3: 26 02           BNE    $C5C7
  C5C5: 6C 63           INC    3,S
  C5C7: EC 63           LDD    3,S
  C5C9: 10 A3 61        CMPD   1,S
  C5CC: 25 F3           BCS    $C5C1
  C5CE: F6 41 98        LDB    $4198
  C5D1: 27 02           BEQ    $C5D5
  C5D3: 20 28           BRA    $C5FD
  C5D5: E6 E4           LDB    ,S
  C5D7: 4F              CLRA
  C5D8: AE 67           LDX    7,S
  C5DA: 30 8B           LEAX   D,X
  C5DC: E6 E8 12        LDB    18,S
  C5DF: E7 84           STB    ,X
  C5E1: 5F              CLRB
  C5E2: 4F              CLRA
  C5E3: ED 63           STD    3,S
  C5E5: 20 06           BRA    $C5ED
  C5E7: 6C 64           INC    4,S
  C5E9: 26 02           BNE    $C5ED
  C5EB: 6C 63           INC    3,S
  C5ED: EC 63           LDD    3,S
  C5EF: 10 A3 61        CMPD   1,S
  C5F2: 25 F3           BCS    $C5E7
  C5F4: F6 41 98        LDB    $4198
  C5F7: 27 B6           BEQ    $C5AF
  C5F9: 20 02           BRA    $C5FD
  C5FB: 20 B2           BRA    $C5AF
  C5FD: E6 E4           LDB    ,S
  C5FF: 4F              CLRA
  C600: AE 67           LDX    7,S
  C602: 30 8B           LEAX   D,X
  C604: 34 10           PSHS   X
  C606: E6 68           LDB    8,S
  C608: 44              LSRA
  C609: 56              RORB
  C60A: E7 F1           STB    [,S++]
  C60C: 20 00           BRA    $C60E
  C60E: 32 69           LEAS   9,S
  C610: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_C611 @ $C611: Bank 1 subroutine @ $C611
; -------------------------------------------------------------------------
b1_sub_C611:
  C611: 34 06           PSHS   A,B
  C613: 32 77           LEAS   -9,S
  C615: CC 0F FF        LDD    #$0FFF
  C618: ED 67           STD    7,S
  C61A: BD BC 46        JSR    $BC46                ; -> b1_sub_BC46
  C61D: E7 E4           STB    ,S
  C61F: F6 41 98        LDB    $4198
  C622: 27 03           BEQ    $C627
  C624: 32 6B           LEAS   11,S
  C626: 39              RTS
  C627: E6 E4           LDB    ,S
  C629: C1 03           CMPB   #$03
  C62B: 22 2A           BHI    $C657
  C62D: 4F              CLRA
  C62E: 8E C6 35        LDX    #$C635
  C631: 58              ASLB
  C632: 49              ROLA
  C633: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $C635 (4 entries) ---
  C635: C6 3D           FDB    $C63D                ; case 0 -> $C63D
  C637: C6 45           FDB    $C645                ; case 1 -> $C645
  C639: C6 4D           FDB    $C64D                ; case 2 -> $C64D
  C63B: C6 4D           FDB    $C64D                ; case 3 -> $C64D
  C63D: C6 04           LDB    #$04
  C63F: E7 9F EE 42     STB    [$EE42]
  C643: 20 12           BRA    $C657
  C645: C6 07           LDB    #$07
  C647: E7 9F EE 42     STB    [$EE42]
  C64B: 20 0A           BRA    $C657
  C64D: E6 E4           LDB    ,S
  C64F: CB 03           ADDB   #$03
  C651: E7 9F EE 42     STB    [$EE42]
  C655: 20 00           BRA    $C657
  C657: E6 6E           LDB    14,S
  C659: C1 31           CMPB   #$31
  C65B: 27 0D           BEQ    $C66A
  C65D: C1 32           CMPB   #$32
  C65F: 27 19           BEQ    $C67A
  C661: C1 33           CMPB   #$33
  C663: 10 27 00 86     LBEQ   $C6ED
  C667: 16 00 ED        LBRA   $C757
  C66A: E6 E4           LDB    ,S
  C66C: 86 02           LDA    #$02
  C66E: 3D              MUL
  C66F: AE 69           LDX    9,S
  C671: 30 8B           LEAX   D,X
  C673: EC 6F           LDD    15,S
  C675: ED 84           STD    ,X
  C677: 16 00 DD        LBRA   $C757
  C67A: 5F              CLRB
  C67B: 4F              CLRA
  C67C: ED 65           STD    5,S
  C67E: 20 1A           BRA    $C69A
  C680: E6 E4           LDB    ,S
  C682: 86 02           LDA    #$02
  C684: 3D              MUL
  C685: AE 69           LDX    9,S
  C687: 30 8B           LEAX   D,X
  C689: EC 65           LDD    5,S
  C68B: ED 84           STD    ,X
  C68D: F6 41 98        LDB    $4198
  C690: 27 02           BEQ    $C694
  C692: 20 0D           BRA    $C6A1
  C694: 6C 66           INC    6,S
  C696: 26 02           BNE    $C69A
  C698: 6C 65           INC    5,S
  C69A: EC 67           LDD    7,S
  C69C: 10 A3 65        CMPD   5,S
  C69F: 2C DF           BGE    $C680
  C6A1: F6 41 98        LDB    $4198
  C6A4: 27 02           BEQ    $C6A8
  C6A6: 20 32           BRA    $C6DA
  C6A8: EC 67           LDD    7,S
  C6AA: ED 65           STD    5,S
  C6AC: 20 1B           BRA    $C6C9
  C6AE: E6 E4           LDB    ,S
  C6B0: 86 02           LDA    #$02
  C6B2: 3D              MUL
  C6B3: AE 69           LDX    9,S
  C6B5: 30 8B           LEAX   D,X
  C6B7: EC 65           LDD    5,S
  C6B9: ED 84           STD    ,X
  C6BB: F6 41 98        LDB    $4198
  C6BE: 27 02           BEQ    $C6C2
  C6C0: 20 0F           BRA    $C6D1
  C6C2: EC 65           LDD    5,S
  C6C4: 83 00 01        SUBD   #$0001
  C6C7: ED 65           STD    5,S
  C6C9: EC 65           LDD    5,S
  C6CB: 10 83 00 00     CMPD   #$0000
  C6CF: 2C DD           BGE    $C6AE
  C6D1: F6 41 98        LDB    $4198
  C6D4: 27 A4           BEQ    $C67A
  C6D6: 20 02           BRA    $C6DA
  C6D8: 20 A0           BRA    $C67A
  C6DA: E6 E4           LDB    ,S
  C6DC: 86 02           LDA    #$02
  C6DE: 3D              MUL
  C6DF: AE 69           LDX    9,S
  C6E1: 30 8B           LEAX   D,X
  C6E3: 34 10           PSHS   X
  C6E5: EC 69           LDD    9,S
  C6E7: 47              ASRA
  C6E8: 56              RORB
  C6E9: ED F1           STD    [,S++]
  C6EB: 20 6A           BRA    $C757
  C6ED: CC 00 FA        LDD    #$00FA
  C6F0: ED 61           STD    1,S
  C6F2: E6 E4           LDB    ,S
  C6F4: 86 02           LDA    #$02
  C6F6: 3D              MUL
  C6F7: AE 69           LDX    9,S
  C6F9: 30 8B           LEAX   D,X
  C6FB: EC E8 11        LDD    17,S
  C6FE: ED 84           STD    ,X
  C700: 5F              CLRB
  C701: 4F              CLRA
  C702: ED 63           STD    3,S
  C704: 20 06           BRA    $C70C
  C706: 6C 64           INC    4,S
  C708: 26 02           BNE    $C70C
  C70A: 6C 63           INC    3,S
  C70C: EC 63           LDD    3,S
  C70E: 10 A3 61        CMPD   1,S
  C711: 25 F3           BCS    $C706
  C713: F6 41 98        LDB    $4198
  C716: 27 02           BEQ    $C71A
  C718: 20 2A           BRA    $C744
  C71A: E6 E4           LDB    ,S
  C71C: 86 02           LDA    #$02
  C71E: 3D              MUL
  C71F: AE 69           LDX    9,S
  C721: 30 8B           LEAX   D,X
  C723: EC E8 13        LDD    19,S
  C726: ED 84           STD    ,X
  C728: 5F              CLRB
  C729: 4F              CLRA
  C72A: ED 63           STD    3,S
  C72C: 20 06           BRA    $C734
  C72E: 6C 64           INC    4,S
  C730: 26 02           BNE    $C734
  C732: 6C 63           INC    3,S
  C734: EC 63           LDD    3,S
  C736: 10 A3 61        CMPD   1,S
  C739: 25 F3           BCS    $C72E
  C73B: F6 41 98        LDB    $4198
  C73E: 27 B2           BEQ    $C6F2
  C740: 20 02           BRA    $C744
  C742: 20 AE           BRA    $C6F2
  C744: E6 E4           LDB    ,S
  C746: 86 02           LDA    #$02
  C748: 3D              MUL
  C749: AE 69           LDX    9,S
  C74B: 30 8B           LEAX   D,X
  C74D: 34 10           PSHS   X
  C74F: EC 69           LDD    9,S
  C751: 47              ASRA
  C752: 56              RORB
  C753: ED F1           STD    [,S++]
  C755: 20 00           BRA    $C757
  C757: 32 6B           LEAS   11,S
  C759: 39              RTS

; -------------------------------------------------------------------------
; exerciser_24_meas_sys @ $C75A: Exerciser 24: Interactive Measurement System exerciser
; -------------------------------------------------------------------------
exerciser_24_meas_sys:
  C75A: 34 06           PSHS   A,B
  C75C: 32 7F           LEAS   -1,S
  C75E: BD 92 C5        JSR    $92C5                ; -> get_diag_abort_flag
  C761: C6 20           LDB    #$20
  C763: E7 F8 01        STB    [1,S]
  C766: BD BC 5E        JSR    $BC5E                ; -> console_clear
  C769: 8E F0 84        LDX    #$F084
  C76C: 1F 10           TFR    X,D
  C76E: BD BA 45        JSR    $BA45                ; -> console_puts
  C771: F6 41 98        LDB    $4198
  C774: 27 03           BEQ    $C779
  C776: 32 63           LEAS   3,S
  C778: 39              RTS
  C779: CC F7 13        LDD    #$F713
  C77C: 34 06           PSHS   A,B
  C77E: CC F7 03        LDD    #$F703
  C781: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  C784: 32 62           LEAS   2,S
  C786: E7 E4           STB    ,S
  C788: F6 41 98        LDB    $4198
  C78B: 27 03           BEQ    $C790
  C78D: 32 63           LEAS   3,S
  C78F: 39              RTS
  C790: E6 E4           LDB    ,S
  C792: C1 31           CMPB   #$31
  C794: 27 06           BEQ    $C79C
  C796: C1 32           CMPB   #$32
  C798: 27 06           BEQ    $C7A0
  C79A: 20 09           BRA    $C7A5
  C79C: 8D 1C           BSR    $C7BA                ; -> b1_sub_C7BA
  C79E: 20 05           BRA    $C7A5
  C7A0: 17 01 2D        LBSR   $C8D0                ; -> b1_sub_C8D0
  C7A3: 20 00           BRA    $C7A5
  C7A5: F6 41 98        LDB    $4198
  C7A8: 27 03           BEQ    $C7AD
  C7AA: 32 63           LEAS   3,S
  C7AC: 39              RTS
  C7AD: BD BC B1        JSR    $BCB1                ; -> console_prompt_choice
  C7B0: F6 41 98        LDB    $4198
  C7B3: 27 B1           BEQ    $C766
  C7B5: 32 63           LEAS   3,S
  C7B7: 39              RTS
  C7B8: 20 AC           BRA    $C766

; -------------------------------------------------------------------------
; b1_sub_C7BA @ $C7BA: Bank 1 subroutine @ $C7BA
; -------------------------------------------------------------------------
b1_sub_C7BA:
  C7BA: 32 7F           LEAS   -1,S
  C7BC: BD BC 5E        JSR    $BC5E                ; -> console_clear
  C7BF: CC F7 16        LDD    #$F716
  C7C2: 34 06           PSHS   A,B
  C7C4: 8E 42 32        LDX    #$4232
  C7C7: 1F 10           TFR    X,D
  C7C9: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  C7CC: 32 62           LEAS   2,S
  C7CE: BD BA 69        JSR    $BA69                ; -> console_flush
  C7D1: CC 00 01        LDD    #$0001
  C7D4: 34 06           PSHS   A,B
  C7D6: CC 00 02        LDD    #$0002
  C7D9: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C7DC: 32 62           LEAS   2,S
  C7DE: CC 00 01        LDD    #$0001
  C7E1: 34 06           PSHS   A,B
  C7E3: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C7E6: 32 62           LEAS   2,S
  C7E8: CC 00 01        LDD    #$0001
  C7EB: 34 06           PSHS   A,B
  C7ED: CC 00 20        LDD    #$0020
  C7F0: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C7F3: 32 62           LEAS   2,S
  C7F5: CC 00 01        LDD    #$0001
  C7F8: 34 06           PSHS   A,B
  C7FA: CC 00 10        LDD    #$0010
  C7FD: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C800: 32 62           LEAS   2,S
  C802: 5F              CLRB
  C803: 4F              CLRA
  C804: 34 06           PSHS   A,B
  C806: CC 00 08        LDD    #$0008
  C809: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C80C: 32 62           LEAS   2,S
  C80E: 5F              CLRB
  C80F: 4F              CLRA
  C810: 34 06           PSHS   A,B
  C812: CC 00 04        LDD    #$0004
  C815: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C818: 32 62           LEAS   2,S
  C81A: E6 9F EE 1A     LDB    [$EE1A]
  C81E: C4 FD           ANDB   #$FD
  C820: E7 9F EE 1A     STB    [$EE1A]
  C824: C4 E7           ANDB   #$E7
  C826: E7 9F EE 1A     STB    [$EE1A]
  C82A: 5F              CLRB
  C82B: 4F              CLRA
  C82C: 34 06           PSHS   A,B
  C82E: 34 06           PSHS   A,B
  C830: BD 89 B4        JSR    $89B4                ; -> far_set_oscor_dac
  C833: 32 64           LEAS   4,S
  C835: 5F              CLRB
  C836: 4F              CLRA
  C837: 34 06           PSHS   A,B
  C839: 34 06           PSHS   A,B
  C83B: CC 00 01        LDD    #$0001
  C83E: BD 89 B4        JSR    $89B4                ; -> far_set_oscor_dac
  C841: 32 64           LEAS   4,S
  C843: F6 41 98        LDB    $4198
  C846: 27 02           BEQ    $C84A
  C848: 20 79           BRA    $C8C3
  C84A: CC 00 05        LDD    #$0005
  C84D: 34 06           PSHS   A,B
  C84F: 5F              CLRB
  C850: 4F              CLRA
  C851: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  C854: 32 62           LEAS   2,S
  C856: CC 00 05        LDD    #$0005
  C859: 34 06           PSHS   A,B
  C85B: CC 00 01        LDD    #$0001
  C85E: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  C861: 32 62           LEAS   2,S
  C863: CC 00 80        LDD    #$0080
  C866: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C869: C6 01           LDB    #$01
  C86B: E7 9F EE 28     STB    [$EE28]
  C86F: C6 01           LDB    #$01
  C871: E7 9F EE 2A     STB    [$EE2A]
  C875: C6 01           LDB    #$01
  C877: E7 E4           STB    ,S
  C879: 20 40           BRA    $C8BB
  C87B: CC 00 04        LDD    #$0004
  C87E: 34 06           PSHS   A,B
  C880: 5F              CLRB
  C881: 4F              CLRA
  C882: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  C885: 32 62           LEAS   2,S
  C887: CC 00 04        LDD    #$0004
  C88A: 34 06           PSHS   A,B
  C88C: CC 00 01        LDD    #$0001
  C88F: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  C892: 32 62           LEAS   2,S
  C894: E6 E4           LDB    ,S
  C896: 4F              CLRA
  C897: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C89A: CC 00 05        LDD    #$0005
  C89D: 34 06           PSHS   A,B
  C89F: 5F              CLRB
  C8A0: 4F              CLRA
  C8A1: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  C8A4: 32 62           LEAS   2,S
  C8A6: CC 00 05        LDD    #$0005
  C8A9: 34 06           PSHS   A,B
  C8AB: CC 00 01        LDD    #$0001
  C8AE: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  C8B1: 32 62           LEAS   2,S
  C8B3: E6 E4           LDB    ,S
  C8B5: 4F              CLRA
  C8B6: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C8B9: 6C E4           INC    ,S
  C8BB: E6 E4           LDB    ,S
  C8BD: C1 18           CMPB   #$18
  C8BF: 23 BA           BLS    $C87B
  C8C1: 20 80           BRA    $C843
  C8C3: E6 9F EE 1A     LDB    [$EE1A]
  C8C7: CA 02           ORB    #$02
  C8C9: E7 9F EE 1A     STB    [$EE1A]
  C8CD: 32 61           LEAS   1,S
  C8CF: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_C8D0 @ $C8D0: Bank 1 subroutine @ $C8D0
; -------------------------------------------------------------------------
b1_sub_C8D0:
  C8D0: 32 70           LEAS   -16,S
  C8D2: BD BC 23        JSR    $BC23                ; -> console_print_menu
  C8D5: E7 E4           STB    ,S
  C8D7: F6 41 98        LDB    $4198
  C8DA: 27 04           BEQ    $C8E0
  C8DC: 32 E8 10        LEAS   16,S
  C8DF: 39              RTS
  C8E0: E6 E4           LDB    ,S
  C8E2: 26 1B           BNE    $C8FF
  C8E4: CC 00 01        LDD    #$0001
  C8E7: 34 06           PSHS   A,B
  C8E9: CC 00 02        LDD    #$0002
  C8EC: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C8EF: 32 62           LEAS   2,S
  C8F1: 5F              CLRB
  C8F2: 4F              CLRA
  C8F3: 34 06           PSHS   A,B
  C8F5: CC 00 01        LDD    #$0001
  C8F8: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C8FB: 32 62           LEAS   2,S
  C8FD: 20 16           BRA    $C915
  C8FF: CC 00 01        LDD    #$0001
  C902: 34 06           PSHS   A,B
  C904: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C907: 32 62           LEAS   2,S
  C909: 5F              CLRB
  C90A: 4F              CLRA
  C90B: 34 06           PSHS   A,B
  C90D: CC 00 02        LDD    #$0002
  C910: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C913: 32 62           LEAS   2,S
  C915: 5F              CLRB
  C916: 4F              CLRA
  C917: 34 06           PSHS   A,B
  C919: CC 00 08        LDD    #$0008
  C91C: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C91F: 32 62           LEAS   2,S
  C921: 5F              CLRB
  C922: 4F              CLRA
  C923: 34 06           PSHS   A,B
  C925: CC 00 04        LDD    #$0004
  C928: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  C92B: 32 62           LEAS   2,S
  C92D: E6 9F EE 1A     LDB    [$EE1A]
  C931: C4 FD           ANDB   #$FD
  C933: E7 9F EE 1A     STB    [$EE1A]
  C937: E6 E4           LDB    ,S
  C939: 58              ASLB
  C93A: 34 04           PSHS   B
  C93C: C6 01           LDB    #$01
  C93E: A6 E0           LDA    ,S+
  C940: 27 04           BEQ    $C946
  C942: 58              ASLB
  C943: 4A              DECA
  C944: 26 FC           BNE    $C942
  C946: E7 6F           STB    15,S
  C948: 5F              CLRB
  C949: 4F              CLRA
  C94A: ED 61           STD    1,S
  C94C: 20 2B           BRA    $C979
  C94E: EC 61           LDD    1,S
  C950: 34 06           PSHS   A,B
  C952: E6 62           LDB    2,S
  C954: 4F              CLRA
  C955: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  C958: 32 62           LEAS   2,S
  C95A: CC 00 01        LDD    #$0001
  C95D: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C960: E6 9F EE 1C     LDB    [$EE1C]
  C964: E4 6F           ANDB   15,S
  C966: C1 00           CMPB   #$00
  C968: 26 02           BNE    $C96C
  C96A: 20 15           BRA    $C981
  C96C: F6 41 98        LDB    $4198
  C96F: 27 02           BEQ    $C973
  C971: 20 0E           BRA    $C981
  C973: 6C 62           INC    2,S
  C975: 26 02           BNE    $C979
  C977: 6C 61           INC    1,S
  C979: EC 61           LDD    1,S
  C97B: 10 83 3F FF     CMPD   #$3FFF
  C97F: 2F CD           BLE    $C94E
  C981: F6 41 98        LDB    $4198
  C984: 27 03           BEQ    $C989
  C986: 16 00 E9        LBRA   $CA72
  C989: EC 61           LDD    1,S
  C98B: ED 63           STD    3,S
  C98D: CC 3F FF        LDD    #$3FFF
  C990: ED 61           STD    1,S
  C992: 20 2C           BRA    $C9C0
  C994: EC 61           LDD    1,S
  C996: 34 06           PSHS   A,B
  C998: E6 62           LDB    2,S
  C99A: 4F              CLRA
  C99B: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  C99E: 32 62           LEAS   2,S
  C9A0: CC 00 01        LDD    #$0001
  C9A3: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  C9A6: E6 9F EE 1C     LDB    [$EE1C]
  C9AA: E4 6F           ANDB   15,S
  C9AC: C1 00           CMPB   #$00
  C9AE: 27 02           BEQ    $C9B2
  C9B0: 20 16           BRA    $C9C8
  C9B2: F6 41 98        LDB    $4198
  C9B5: 27 02           BEQ    $C9B9
  C9B7: 20 0F           BRA    $C9C8
  C9B9: EC 61           LDD    1,S
  C9BB: 83 00 01        SUBD   #$0001
  C9BE: ED 61           STD    1,S
  C9C0: EC 61           LDD    1,S
  C9C2: 10 83 00 00     CMPD   #$0000
  C9C6: 2C CC           BGE    $C994
  C9C8: F6 41 98        LDB    $4198
  C9CB: 27 03           BEQ    $C9D0
  C9CD: 16 00 A2        LBRA   $CA72
  C9D0: EC 61           LDD    1,S
  C9D2: ED 65           STD    5,S
  C9D4: E6 E4           LDB    ,S
  C9D6: 86 08           LDA    #$08
  C9D8: 3D              MUL
  C9D9: C3 3C E0        ADDD   #$3CE0               ; BANK_STACK_TOP
  C9DC: 8E 00 04        LDX    #$0004
  C9DF: 30 8B           LEAX   D,X
  C9E1: EC 02           LDD    2,X
  C9E3: EE 84           LDU    ,X
  C9E5: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  C9E8: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  C9EC: 34 06           PSHS   A,B
  C9EE: 34 40           PSHS   U
  C9F0: E6 64           LDB    4,S
  C9F2: 86 04           LDA    #$04
  C9F4: 3D              MUL
  C9F5: C3 42 14        ADDD   #$4214
  C9F8: 8E 00 02        LDX    #$0002
  C9FB: 30 8B           LEAX   D,X
  C9FD: 34 10           PSHS   X
  C9FF: EC 69           LDD    9,S
  CA01: A3 F1           SUBD   [,S++]
  CA03: BD EC D9        JSR    $ECD9                ; -> crt_b1_ECD9
  CA06: BD DE C1        JSR    $DEC1                ; -> crt_b1_DEC1
  CA09: ED 69           STD    9,S
  CA0B: EF 67           STU    7,S
  CA0D: E6 E4           LDB    ,S
  CA0F: 86 08           LDA    #$08
  CA11: 3D              MUL
  CA12: 8E 3C E0        LDX    #$3CE0               ; BANK_STACK_TOP
  CA15: 30 8B           LEAX   D,X
  CA17: EC 02           LDD    2,X
  CA19: EE 84           LDU    ,X
  CA1B: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  CA1E: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  CA22: 34 06           PSHS   A,B
  CA24: 34 40           PSHS   U
  CA26: E6 64           LDB    4,S
  CA28: 86 04           LDA    #$04
  CA2A: 3D              MUL
  CA2B: 8E 42 14        LDX    #$4214
  CA2E: 30 8B           LEAX   D,X
  CA30: 34 10           PSHS   X
  CA32: EC 6B           LDD    11,S
  CA34: A3 F1           SUBD   [,S++]
  CA36: BD EC D9        JSR    $ECD9                ; -> crt_b1_ECD9
  CA39: BD DE C1        JSR    $DEC1                ; -> crt_b1_DEC1
  CA3C: ED 6D           STD    13,S
  CA3E: EF 6B           STU    11,S
  CA40: 34 06           PSHS   A,B
  CA42: 34 40           PSHS   U
  CA44: EC 69           LDD    9,S
  CA46: 34 06           PSHS   A,B
  CA48: EC 6F           LDD    15,S
  CA4A: EE 6D           LDU    13,S
  CA4C: 34 06           PSHS   A,B
  CA4E: 34 40           PSHS   U
  CA50: EC 6D           LDD    13,S
  CA52: 34 06           PSHS   A,B
  CA54: CC F7 39        LDD    #$F739
  CA57: 34 06           PSHS   A,B
  CA59: 8E 42 32        LDX    #$4232
  CA5C: 1F 10           TFR    X,D
  CA5E: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CA61: 32 6E           LEAS   14,S
  CA63: BD BA 69        JSR    $BA69                ; -> console_flush
  CA66: F6 41 98        LDB    $4198
  CA69: 10 27 FE DB     LBEQ   $C948
  CA6D: 20 03           BRA    $CA72
  CA6F: 16 FE D6        LBRA   $C948
  CA72: E6 9F EE 1A     LDB    [$EE1A]
  CA76: CA 02           ORB    #$02
  CA78: E7 9F EE 1A     STB    [$EE1A]
  CA7C: 32 E8 10        LEAS   16,S
  CA7F: 39              RTS

; -------------------------------------------------------------------------
; exerciser_31_ms_lvl_ver @ $CA80: Exerciser 31: Measurement Level Verification exerciser
; -------------------------------------------------------------------------
exerciser_31_ms_lvl_ver:
  CA80: 34 06           PSHS   A,B
  CA82: 32 E8 DE        LEAS   -34,S
  CA85: BD 92 C5        JSR    $92C5                ; -> get_diag_abort_flag
  CA88: C6 20           LDB    #$20
  CA8A: E7 F8 22        STB    [34,S]
  CA8D: 6F 62           CLR    2,S
  CA8F: 20 14           BRA    $CAA5
  CA91: E6 62           LDB    2,S
  CA93: 4F              CLRA
  CA94: BD 8A 7E        JSR    $8A7E                ; -> far_cal_dispatch_part
  CA97: E6 62           LDB    2,S
  CA99: 4F              CLRA
  CA9A: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  CA9D: E6 8B           LDB    D,X
  CA9F: C1 00           CMPB   #$00
  CAA1: 26 EE           BNE    $CA91
  CAA3: 6C 62           INC    2,S
  CAA5: E6 62           LDB    2,S
  CAA7: C1 01           CMPB   #$01
  CAA9: 23 E6           BLS    $CA91
  CAAB: BD 8A 95        JSR    $8A95                ; -> far_cal_run_all_channels
  CAAE: FC 3F CB        LDD    $3FCB                ; CAL_CH_PTR_ARR
  CAB1: 84 00           ANDA   #$00
  CAB3: C4 01           ANDB   #$01
  CAB5: ED 7E           STD    -2,S
  CAB7: 26 0B           BNE    $CAC4
  CAB9: FC 3F CD        LDD    $3FCD
  CABC: 84 00           ANDA   #$00
  CABE: C4 01           ANDB   #$01
  CAC0: ED 7E           STD    -2,S
  CAC2: 27 1B           BEQ    $CADF
  CAC4: CC F7 BE        LDD    #$F7BE
  CAC7: 34 06           PSHS   A,B
  CAC9: 8E 42 32        LDX    #$4232
  CACC: 1F 10           TFR    X,D
  CACE: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  CAD1: 32 62           LEAS   2,S
  CAD3: BD BA 69        JSR    $BA69                ; -> console_flush
  CAD6: F6 41 98        LDB    $4198
  CAD9: 27 FB           BEQ    $CAD6
  CADB: 32 E8 24        LEAS   36,S
  CADE: 39              RTS
  CADF: CC 00 01        LDD    #$0001
  CAE2: 34 06           PSHS   A,B
  CAE4: CC 00 02        LDD    #$0002
  CAE7: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  CAEA: 32 62           LEAS   2,S
  CAEC: CC 00 01        LDD    #$0001
  CAEF: 34 06           PSHS   A,B
  CAF1: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  CAF4: 32 62           LEAS   2,S
  CAF6: 5F              CLRB
  CAF7: 4F              CLRA
  CAF8: 34 06           PSHS   A,B
  CAFA: CC 00 08        LDD    #$0008
  CAFD: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  CB00: 32 62           LEAS   2,S
  CB02: 5F              CLRB
  CB03: 4F              CLRA
  CB04: 34 06           PSHS   A,B
  CB06: CC 00 04        LDD    #$0004
  CB09: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  CB0C: 32 62           LEAS   2,S
  CB0E: 5F              CLRB
  CB0F: 4F              CLRA
  CB10: 34 06           PSHS   A,B
  CB12: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  CB15: 32 62           LEAS   2,S
  CB17: CC 00 01        LDD    #$0001
  CB1A: 34 06           PSHS   A,B
  CB1C: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  CB1F: 32 62           LEAS   2,S
  CB21: E6 9F EE 1A     LDB    [$EE1A]
  CB25: C4 FD           ANDB   #$FD
  CB27: E7 9F EE 1A     STB    [$EE1A]
  CB2B: BD BC 5E        JSR    $BC5E                ; -> console_clear
  CB2E: F6 41 98        LDB    $4198
  CB31: 27 03           BEQ    $CB36
  CB33: 16 05 12        LBRA   $D048
  CB36: 6F 66           CLR    6,S
  CB38: 16 04 E3        LBRA   $D01E
  CB3B: CC 00 0B        LDD    #$000B
  CB3E: BD BC 85        JSR    $BC85                ; -> b1_sub_BC85
  CB41: F6 41 98        LDB    $4198
  CB44: 27 03           BEQ    $CB49
  CB46: 16 04 FF        LBRA   $D048
  CB49: FC F0 94        LDD    $F094
  CB4C: 34 06           PSHS   A,B
  CB4E: 8E 42 32        LDX    #$4232
  CB51: 1F 10           TFR    X,D
  CB53: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  CB56: 32 62           LEAS   2,S
  CB58: E6 66           LDB    6,S
  CB5A: 86 02           LDA    #$02
  CB5C: 3D              MUL
  CB5D: 8E F0 98        LDX    #$F098
  CB60: EC 8B           LDD    D,X
  CB62: 34 06           PSHS   A,B
  CB64: CC F7 E1        LDD    #$F7E1
  CB67: 34 06           PSHS   A,B
  CB69: 30 E8 18        LEAX   24,S
  CB6C: 1F 10           TFR    X,D
  CB6E: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CB71: 32 64           LEAS   4,S
  CB73: 30 E8 14        LEAX   20,S
  CB76: 1F 10           TFR    X,D
  CB78: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  CB7B: 34 06           PSHS   A,B
  CB7D: 30 E8 16        LEAX   22,S
  CB80: 34 10           PSHS   X
  CB82: 8E 42 3A        LDX    #$423A
  CB85: 1F 10           TFR    X,D
  CB87: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CB8A: 32 64           LEAS   4,S
  CB8C: BD BA 69        JSR    $BA69                ; -> console_flush
  CB8F: CC 00 16        LDD    #$0016
  CB92: ED E4           STD    ,S
  CB94: 7F 45 D5        CLR    $45D5
  CB97: 30 E4           LEAX   ,S
  CB99: 34 10           PSHS   X
  CB9B: CC 00 01        LDD    #$0001
  CB9E: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  CBA1: 32 62           LEAS   2,S
  CBA3: F6 45 D5        LDB    $45D5
  CBA6: 26 05           BNE    $CBAD
  CBA8: F6 41 98        LDB    $4198
  CBAB: 27 F6           BEQ    $CBA3
  CBAD: F6 41 98        LDB    $4198
  CBB0: 27 03           BEQ    $CBB5
  CBB2: 16 04 93        LBRA   $D048
  CBB5: E6 66           LDB    6,S
  CBB7: 86 02           LDA    #$02
  CBB9: 3D              MUL
  CBBA: BD BC 85        JSR    $BC85                ; -> b1_sub_BC85
  CBBD: F6 41 98        LDB    $4198
  CBC0: 27 03           BEQ    $CBC5
  CBC2: 16 04 83        LBRA   $D048
  CBC5: 6F 65           CLR    5,S
  CBC7: 5F              CLRB
  CBC8: E7 64           STB    4,S
  CBCA: 6F 62           CLR    2,S
  CBCC: 16 01 31        LBRA   $CD00
  CBCF: E6 62           LDB    2,S
  CBD1: 58              ASLB
  CBD2: 34 04           PSHS   B
  CBD4: C6 01           LDB    #$01
  CBD6: A6 E0           LDA    ,S+
  CBD8: 27 04           BEQ    $CBDE
  CBDA: 58              ASLB
  CBDB: 4A              DECA
  CBDC: 26 FC           BNE    $CBDA
  CBDE: E7 63           STB    3,S
  CBE0: CC 00 00        LDD    #$0000
  CBE3: CE 00 00        LDU    #$0000
  CBE6: ED E8 20        STD    32,S
  CBE9: EF E8 1E        STU    30,S
  CBEC: 6F 67           CLR    7,S
  CBEE: 20 72           BRA    $CC62
  CBF0: 5F              CLRB
  CBF1: 4F              CLRA
  CBF2: 34 06           PSHS   A,B
  CBF4: E6 64           LDB    4,S
  CBF6: 4F              CLRA
  CBF7: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  CBFA: 32 62           LEAS   2,S
  CBFC: CC 00 3E        LDD    #$003E
  CBFF: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  CC02: CC 00 01        LDD    #$0001
  CC05: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  CC08: E6 9F EE 1C     LDB    [$EE1C]
  CC0C: E4 63           ANDB   3,S
  CC0E: E7 68           STB    8,S
  CC10: CC 00 01        LDD    #$0001
  CC13: ED E8 12        STD    18,S
  CC16: 20 33           BRA    $CC4B
  CC18: EC E8 12        LDD    18,S
  CC1B: 34 06           PSHS   A,B
  CC1D: E6 64           LDB    4,S
  CC1F: 4F              CLRA
  CC20: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  CC23: 32 62           LEAS   2,S
  CC25: CC 00 01        LDD    #$0001
  CC28: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  CC2B: E6 9F EE 1C     LDB    [$EE1C]
  CC2F: E4 63           ANDB   3,S
  CC31: E7 69           STB    9,S
  CC33: E6 68           LDB    8,S
  CC35: E1 69           CMPB   9,S
  CC37: 27 02           BEQ    $CC3B
  CC39: 20 19           BRA    $CC54
  CC3B: F6 41 98        LDB    $4198
  CC3E: 27 03           BEQ    $CC43
  CC40: 16 04 05        LBRA   $D048
  CC43: 6C E8 13        INC    19,S
  CC46: 26 03           BNE    $CC4B
  CC48: 6C E8 12        INC    18,S
  CC4B: EC E8 12        LDD    18,S
  CC4E: 10 83 3F FF     CMPD   #$3FFF
  CC52: 2F C4           BLE    $CC18
  CC54: EC E8 12        LDD    18,S
  CC57: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  CC5A: 30 E8 1E        LEAX   30,S
  CC5D: BD E2 A9        JSR    $E2A9                ; -> crt_b1_E2A9
  CC60: 6C 67           INC    7,S
  CC62: E6 67           LDB    7,S
  CC64: C1 04           CMPB   #$04
  CC66: 25 88           BCS    $CBF0
  CC68: EC E8 20        LDD    32,S
  CC6B: EE E8 1E        LDU    30,S
  CC6E: BD E2 BA        JSR    $E2BA                ; -> crt_b1_E2BA
  CC71: 00 00 00 02     FCB    $00,$00,$00,$02      ; inline literal: float=2.8026e-45 (0x00000002)
  CC75: BD E3 7D        JSR    $E37D                ; -> crt_b1_E37D
  CC78: 00 00 00 04     FCB    $00,$00,$00,$04      ; inline literal: float=5.60519e-45 (0x00000004)
  CC7C: ED E8 12        STD    18,S
  CC7F: E6 62           LDB    2,S
  CC81: 86 04           LDA    #$04
  CC83: 3D              MUL
  CC84: 30 6A           LEAX   10,S
  CC86: 30 8B           LEAX   D,X
  CC88: 34 10           PSHS   X
  CC8A: E6 64           LDB    4,S
  CC8C: 86 08           LDA    #$08
  CC8E: 3D              MUL
  CC8F: C3 3C E0        ADDD   #$3CE0               ; BANK_STACK_TOP
  CC92: 8E 00 04        LDX    #$0004
  CC95: 30 8B           LEAX   D,X
  CC97: EC 02           LDD    2,X
  CC99: EE 84           LDU    ,X
  CC9B: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  CC9E: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  CCA2: 34 06           PSHS   A,B
  CCA4: 34 40           PSHS   U
  CCA6: E6 68           LDB    8,S
  CCA8: 86 04           LDA    #$04
  CCAA: 3D              MUL
  CCAB: C3 42 14        ADDD   #$4214
  CCAE: 8E 00 02        LDX    #$0002
  CCB1: 30 8B           LEAX   D,X
  CCB3: 34 10           PSHS   X
  CCB5: EC E8 1A        LDD    26,S
  CCB8: A3 F1           SUBD   [,S++]
  CCBA: BD EC D9        JSR    $ECD9                ; -> crt_b1_ECD9
  CCBD: BD DE C1        JSR    $DEC1                ; -> crt_b1_DEC1
  CCC0: 35 10           PULS   X
  CCC2: ED 02           STD    2,X
  CCC4: EF 84           STU    ,X
  CCC6: E6 66           LDB    6,S
  CCC8: 86 02           LDA    #$02
  CCCA: 3D              MUL
  CCCB: 8E F0 98        LDX    #$F098
  CCCE: EC 8B           LDD    D,X
  CCD0: BD EC D9        JSR    $ECD9                ; -> crt_b1_ECD9
  CCD3: 34 06           PSHS   A,B
  CCD5: 34 40           PSHS   U
  CCD7: E6 66           LDB    6,S
  CCD9: 86 04           LDA    #$04
  CCDB: 3D              MUL
  CCDC: 30 6E           LEAX   14,S
  CCDE: 30 8B           LEAX   D,X
  CCE0: EC 02           LDD    2,X
  CCE2: EE 84           LDU    ,X
  CCE4: BD DC C5        JSR    $DCC5                ; -> crt_b1_DCC5
  CCE7: 17 03 9D        LBSR   $D087                ; -> b1_sub_D087
  CCEA: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  CCED: 40 00 00 00     FCB    $40,$00,$00,$00      ; inline literal: float=2 (0x40000000)
  CCF1: 2F 0B           BLE    $CCFE
  CCF3: E6 62           LDB    2,S
  CCF5: 4F              CLRA
  CCF6: 30 64           LEAX   4,S
  CCF8: 30 8B           LEAX   D,X
  CCFA: C6 01           LDB    #$01
  CCFC: E7 84           STB    ,X
  CCFE: 6C 62           INC    2,S
  CD00: E6 62           LDB    2,S
  CD02: C1 01           CMPB   #$01
  CD04: 10 23 FE C7     LBLS   $CBCF
  CD08: FC F0 96        LDD    $F096
  CD0B: 34 06           PSHS   A,B
  CD0D: 8E 42 32        LDX    #$4232
  CD10: 1F 10           TFR    X,D
  CD12: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  CD15: 32 62           LEAS   2,S
  CD17: E6 66           LDB    6,S
  CD19: 86 02           LDA    #$02
  CD1B: 3D              MUL
  CD1C: 8E F0 98        LDX    #$F098
  CD1F: EC 8B           LDD    D,X
  CD21: 34 06           PSHS   A,B
  CD23: CC F7 E4        LDD    #$F7E4
  CD26: 34 06           PSHS   A,B
  CD28: 30 E8 18        LEAX   24,S
  CD2B: 1F 10           TFR    X,D
  CD2D: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CD30: 32 64           LEAS   4,S
  CD32: 30 E8 14        LEAX   20,S
  CD35: 1F 10           TFR    X,D
  CD37: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  CD3A: 34 06           PSHS   A,B
  CD3C: 30 E8 16        LEAX   22,S
  CD3F: 34 10           PSHS   X
  CD41: 8E 42 36        LDX    #$4236
  CD44: 1F 10           TFR    X,D
  CD46: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CD49: 32 64           LEAS   4,S
  CD4B: EC 6C           LDD    12,S
  CD4D: EE 6A           LDU    10,S
  CD4F: 34 06           PSHS   A,B
  CD51: 34 40           PSHS   U
  CD53: CC F7 E7        LDD    #$F7E7
  CD56: 34 06           PSHS   A,B
  CD58: 30 E8 1A        LEAX   26,S
  CD5B: 1F 10           TFR    X,D
  CD5D: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CD60: 32 66           LEAS   6,S
  CD62: 30 E8 14        LEAX   20,S
  CD65: 1F 10           TFR    X,D
  CD67: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  CD6A: 34 06           PSHS   A,B
  CD6C: 30 E8 16        LEAX   22,S
  CD6F: 34 10           PSHS   X
  CD71: 8E 42 3F        LDX    #$423F
  CD74: 1F 10           TFR    X,D
  CD76: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CD79: 32 64           LEAS   4,S
  CD7B: EC E8 10        LDD    16,S
  CD7E: EE 6E           LDU    14,S
  CD80: 34 06           PSHS   A,B
  CD82: 34 40           PSHS   U
  CD84: CC F7 EC        LDD    #$F7EC
  CD87: 34 06           PSHS   A,B
  CD89: 30 E8 1A        LEAX   26,S
  CD8C: 1F 10           TFR    X,D
  CD8E: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CD91: 32 66           LEAS   6,S
  CD93: 30 E8 14        LEAX   20,S
  CD96: 1F 10           TFR    X,D
  CD98: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  CD9B: 34 06           PSHS   A,B
  CD9D: 30 E8 16        LEAX   22,S
  CDA0: 34 10           PSHS   X
  CDA2: 8E 42 4B        LDX    #$424B
  CDA5: 1F 10           TFR    X,D
  CDA7: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CDAA: 32 64           LEAS   4,S
  CDAC: CC 00 02        LDD    #$0002
  CDAF: 34 06           PSHS   A,B
  CDB1: CC F7 F1        LDD    #$F7F1
  CDB4: 34 06           PSHS   A,B
  CDB6: 8E 42 56        LDX    #$4256
  CDB9: 1F 10           TFR    X,D
  CDBB: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CDBE: 32 64           LEAS   4,S
  CDC0: E6 64           LDB    4,S
  CDC2: 26 15           BNE    $CDD9
  CDC4: E6 65           LDB    5,S
  CDC6: 26 11           BNE    $CDD9
  CDC8: CC F7 F4        LDD    #$F7F4
  CDCB: 34 06           PSHS   A,B
  CDCD: 8E 42 5E        LDX    #$425E
  CDD0: 1F 10           TFR    X,D
  CDD2: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  CDD5: 32 62           LEAS   2,S
  CDD7: 20 0F           BRA    $CDE8
  CDD9: CC F7 F9        LDD    #$F7F9
  CDDC: 34 06           PSHS   A,B
  CDDE: 8E 42 5E        LDX    #$425E
  CDE1: 1F 10           TFR    X,D
  CDE3: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  CDE6: 32 62           LEAS   2,S
  CDE8: BD BA 69        JSR    $BA69                ; -> console_flush
  CDEB: F6 41 98        LDB    $4198
  CDEE: 27 03           BEQ    $CDF3
  CDF0: 16 02 55        LBRA   $D048
  CDF3: 6F 65           CLR    5,S
  CDF5: 5F              CLRB
  CDF6: E7 64           STB    4,S
  CDF8: 6F 62           CLR    2,S
  CDFA: 16 01 2D        LBRA   $CF2A
  CDFD: E6 62           LDB    2,S
  CDFF: 58              ASLB
  CE00: 34 04           PSHS   B
  CE02: C6 01           LDB    #$01
  CE04: A6 E0           LDA    ,S+
  CE06: 27 04           BEQ    $CE0C
  CE08: 58              ASLB
  CE09: 4A              DECA
  CE0A: 26 FC           BNE    $CE08
  CE0C: E7 63           STB    3,S
  CE0E: CC 00 00        LDD    #$0000
  CE11: CE 00 00        LDU    #$0000
  CE14: ED E8 20        STD    32,S
  CE17: EF E8 1E        STU    30,S
  CE1A: 6F 67           CLR    7,S
  CE1C: 20 74           BRA    $CE92
  CE1E: CC 3F FF        LDD    #$3FFF
  CE21: 34 06           PSHS   A,B
  CE23: E6 64           LDB    4,S
  CE25: 4F              CLRA
  CE26: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  CE29: 32 62           LEAS   2,S
  CE2B: CC 00 3E        LDD    #$003E
  CE2E: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  CE31: CC 00 01        LDD    #$0001
  CE34: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  CE37: E6 9F EE 1C     LDB    [$EE1C]
  CE3B: E4 63           ANDB   3,S
  CE3D: E7 68           STB    8,S
  CE3F: CC 3F FE        LDD    #$3FFE
  CE42: ED E8 12        STD    18,S
  CE45: 20 34           BRA    $CE7B
  CE47: EC E8 12        LDD    18,S
  CE4A: 34 06           PSHS   A,B
  CE4C: E6 64           LDB    4,S
  CE4E: 4F              CLRA
  CE4F: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  CE52: 32 62           LEAS   2,S
  CE54: CC 00 01        LDD    #$0001
  CE57: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  CE5A: E6 9F EE 1C     LDB    [$EE1C]
  CE5E: E4 63           ANDB   3,S
  CE60: E7 69           STB    9,S
  CE62: E6 68           LDB    8,S
  CE64: E1 69           CMPB   9,S
  CE66: 27 02           BEQ    $CE6A
  CE68: 20 1A           BRA    $CE84
  CE6A: F6 41 98        LDB    $4198
  CE6D: 27 03           BEQ    $CE72
  CE6F: 16 01 D6        LBRA   $D048
  CE72: EC E8 12        LDD    18,S
  CE75: 83 00 01        SUBD   #$0001
  CE78: ED E8 12        STD    18,S
  CE7B: EC E8 12        LDD    18,S
  CE7E: 10 83 00 00     CMPD   #$0000
  CE82: 2C C3           BGE    $CE47
  CE84: EC E8 12        LDD    18,S
  CE87: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  CE8A: 30 E8 1E        LEAX   30,S
  CE8D: BD E2 A9        JSR    $E2A9                ; -> crt_b1_E2A9
  CE90: 6C 67           INC    7,S
  CE92: E6 67           LDB    7,S
  CE94: C1 04           CMPB   #$04
  CE96: 25 86           BCS    $CE1E
  CE98: EC E8 20        LDD    32,S
  CE9B: EE E8 1E        LDU    30,S
  CE9E: BD E2 BA        JSR    $E2BA                ; -> crt_b1_E2BA
  CEA1: 00 00 00 02     FCB    $00,$00,$00,$02      ; inline literal: float=2.8026e-45 (0x00000002)
  CEA5: BD E3 7D        JSR    $E37D                ; -> crt_b1_E37D
  CEA8: 00 00 00 04     FCB    $00,$00,$00,$04      ; inline literal: float=5.60519e-45 (0x00000004)
  CEAC: ED E8 12        STD    18,S
  CEAF: E6 62           LDB    2,S
  CEB1: 86 04           LDA    #$04
  CEB3: 3D              MUL
  CEB4: 30 6A           LEAX   10,S
  CEB6: 30 8B           LEAX   D,X
  CEB8: 34 10           PSHS   X
  CEBA: E6 64           LDB    4,S
  CEBC: 86 08           LDA    #$08
  CEBE: 3D              MUL
  CEBF: 8E 3C E0        LDX    #$3CE0               ; BANK_STACK_TOP
  CEC2: 30 8B           LEAX   D,X
  CEC4: EC 02           LDD    2,X
  CEC6: EE 84           LDU    ,X
  CEC8: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  CECB: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  CECF: 34 06           PSHS   A,B
  CED1: 34 40           PSHS   U
  CED3: E6 68           LDB    8,S
  CED5: 86 04           LDA    #$04
  CED7: 3D              MUL
  CED8: 8E 42 14        LDX    #$4214
  CEDB: 30 8B           LEAX   D,X
  CEDD: 34 10           PSHS   X
  CEDF: EC E8 1A        LDD    26,S
  CEE2: A3 F1           SUBD   [,S++]
  CEE4: BD EC D9        JSR    $ECD9                ; -> crt_b1_ECD9
  CEE7: BD DE C1        JSR    $DEC1                ; -> crt_b1_DEC1
  CEEA: 35 10           PULS   X
  CEEC: ED 02           STD    2,X
  CEEE: EF 84           STU    ,X
  CEF0: E6 66           LDB    6,S
  CEF2: 86 02           LDA    #$02
  CEF4: 3D              MUL
  CEF5: 8E F0 98        LDX    #$F098
  CEF8: EC 8B           LDD    D,X
  CEFA: BD EC D9        JSR    $ECD9                ; -> crt_b1_ECD9
  CEFD: 34 06           PSHS   A,B
  CEFF: 34 40           PSHS   U
  CF01: E6 66           LDB    6,S
  CF03: 86 04           LDA    #$04
  CF05: 3D              MUL
  CF06: 30 6E           LEAX   14,S
  CF08: 30 8B           LEAX   D,X
  CF0A: EC 02           LDD    2,X
  CF0C: EE 84           LDU    ,X
  CF0E: BD DC C5        JSR    $DCC5                ; -> crt_b1_DCC5
  CF11: 17 01 73        LBSR   $D087                ; -> b1_sub_D087
  CF14: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  CF17: 40 00 00 00     FCB    $40,$00,$00,$00      ; inline literal: float=2 (0x40000000)
  CF1B: 2F 0B           BLE    $CF28
  CF1D: E6 62           LDB    2,S
  CF1F: 4F              CLRA
  CF20: 30 64           LEAX   4,S
  CF22: 30 8B           LEAX   D,X
  CF24: C6 01           LDB    #$01
  CF26: E7 84           STB    ,X
  CF28: 6C 62           INC    2,S
  CF2A: E6 62           LDB    2,S
  CF2C: C1 01           CMPB   #$01
  CF2E: 10 23 FE CB     LBLS   $CDFD
  CF32: FC F0 96        LDD    $F096
  CF35: 34 06           PSHS   A,B
  CF37: 8E 42 32        LDX    #$4232
  CF3A: 1F 10           TFR    X,D
  CF3C: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  CF3F: 32 62           LEAS   2,S
  CF41: E6 66           LDB    6,S
  CF43: 86 02           LDA    #$02
  CF45: 3D              MUL
  CF46: 8E F0 98        LDX    #$F098
  CF49: EC 8B           LDD    D,X
  CF4B: 34 06           PSHS   A,B
  CF4D: CC F7 FE        LDD    #$F7FE
  CF50: 34 06           PSHS   A,B
  CF52: 30 E8 18        LEAX   24,S
  CF55: 1F 10           TFR    X,D
  CF57: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CF5A: 32 64           LEAS   4,S
  CF5C: 30 E8 14        LEAX   20,S
  CF5F: 1F 10           TFR    X,D
  CF61: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  CF64: 34 06           PSHS   A,B
  CF66: 30 E8 16        LEAX   22,S
  CF69: 34 10           PSHS   X
  CF6B: 8E 42 36        LDX    #$4236
  CF6E: 1F 10           TFR    X,D
  CF70: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CF73: 32 64           LEAS   4,S
  CF75: EC 6C           LDD    12,S
  CF77: EE 6A           LDU    10,S
  CF79: 34 06           PSHS   A,B
  CF7B: 34 40           PSHS   U
  CF7D: CC F8 01        LDD    #$F801
  CF80: 34 06           PSHS   A,B
  CF82: 30 E8 1A        LEAX   26,S
  CF85: 1F 10           TFR    X,D
  CF87: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CF8A: 32 66           LEAS   6,S
  CF8C: 30 E8 14        LEAX   20,S
  CF8F: 1F 10           TFR    X,D
  CF91: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  CF94: 34 06           PSHS   A,B
  CF96: 30 E8 16        LEAX   22,S
  CF99: 34 10           PSHS   X
  CF9B: 8E 42 3F        LDX    #$423F
  CF9E: 1F 10           TFR    X,D
  CFA0: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CFA3: 32 64           LEAS   4,S
  CFA5: EC E8 10        LDD    16,S
  CFA8: EE 6E           LDU    14,S
  CFAA: 34 06           PSHS   A,B
  CFAC: 34 40           PSHS   U
  CFAE: CC F8 06        LDD    #$F806
  CFB1: 34 06           PSHS   A,B
  CFB3: 30 E8 1A        LEAX   26,S
  CFB6: 1F 10           TFR    X,D
  CFB8: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  CFBB: 32 66           LEAS   6,S
  CFBD: 30 E8 14        LEAX   20,S
  CFC0: 1F 10           TFR    X,D
  CFC2: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  CFC5: 34 06           PSHS   A,B
  CFC7: 30 E8 16        LEAX   22,S
  CFCA: 34 10           PSHS   X
  CFCC: 8E 42 4B        LDX    #$424B
  CFCF: 1F 10           TFR    X,D
  CFD1: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CFD4: 32 64           LEAS   4,S
  CFD6: CC 00 04        LDD    #$0004
  CFD9: 34 06           PSHS   A,B
  CFDB: CC F8 0B        LDD    #$F80B
  CFDE: 34 06           PSHS   A,B
  CFE0: 8E 42 56        LDX    #$4256
  CFE3: 1F 10           TFR    X,D
  CFE5: BD DC 48        JSR    $DC48                ; -> crt_b1_DC48
  CFE8: 32 64           LEAS   4,S
  CFEA: E6 64           LDB    4,S
  CFEC: 26 15           BNE    $D003
  CFEE: E6 65           LDB    5,S
  CFF0: 26 11           BNE    $D003
  CFF2: CC F8 10        LDD    #$F810
  CFF5: 34 06           PSHS   A,B
  CFF7: 8E 42 5E        LDX    #$425E
  CFFA: 1F 10           TFR    X,D
  CFFC: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  CFFF: 32 62           LEAS   2,S
  D001: 20 0F           BRA    $D012
  D003: CC F8 15        LDD    #$F815
  D006: 34 06           PSHS   A,B
  D008: 8E 42 5E        LDX    #$425E
  D00B: 1F 10           TFR    X,D
  D00D: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  D010: 32 62           LEAS   2,S
  D012: BD BA 69        JSR    $BA69                ; -> console_flush
  D015: F6 41 98        LDB    $4198
  D018: 27 02           BEQ    $D01C
  D01A: 20 2C           BRA    $D048
  D01C: 6C 66           INC    6,S
  D01E: E6 66           LDB    6,S
  D020: C1 05           CMPB   #$05
  D022: 10 25 FB 15     LBCS   $CB3B
  D026: CC 00 0B        LDD    #$000B
  D029: BD BC 85        JSR    $BC85                ; -> b1_sub_BC85
  D02C: F6 41 98        LDB    $4198
  D02F: 27 02           BEQ    $D033
  D031: 20 15           BRA    $D048
  D033: CC F8 1A        LDD    #$F81A
  D036: 34 06           PSHS   A,B
  D038: 8E 42 32        LDX    #$4232
  D03B: 1F 10           TFR    X,D
  D03D: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  D040: 32 62           LEAS   2,S
  D042: BD BA 69        JSR    $BA69                ; -> console_flush
  D045: BD 92 E7        JSR    $92E7                ; -> b1_sub_92E7
  D048: 5F              CLRB
  D049: 4F              CLRA
  D04A: 34 06           PSHS   A,B
  D04C: CC 00 02        LDD    #$0002
  D04F: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D052: 32 62           LEAS   2,S
  D054: 5F              CLRB
  D055: 4F              CLRA
  D056: 34 06           PSHS   A,B
  D058: CC 00 01        LDD    #$0001
  D05B: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D05E: 32 62           LEAS   2,S
  D060: CC 00 07        LDD    #$0007
  D063: 34 06           PSHS   A,B
  D065: 5F              CLRB
  D066: 4F              CLRA
  D067: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  D06A: 32 62           LEAS   2,S
  D06C: CC 00 07        LDD    #$0007
  D06F: 34 06           PSHS   A,B
  D071: CC 00 01        LDD    #$0001
  D074: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  D077: 32 62           LEAS   2,S
  D079: E6 9F EE 1A     LDB    [$EE1A]
  D07D: CA 02           ORB    #$02
  D07F: E7 9F EE 1A     STB    [$EE1A]
  D083: 32 E8 24        LEAS   36,S
  D086: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D087 @ $D087: Bank 1 subroutine @ $D087
; -------------------------------------------------------------------------
b1_sub_D087:
  D087: 34 06           PSHS   A,B
  D089: 34 40           PSHS   U
  D08B: EC 62           LDD    2,S
  D08D: EE E4           LDU    ,S
  D08F: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  D092: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  D096: 2D 07           BLT    $D09F
  D098: EC 62           LDD    2,S
  D09A: EE E4           LDU    ,S
  D09C: 32 64           LEAS   4,S
  D09E: 39              RTS
  D09F: EC 62           LDD    2,S
  D0A1: EE E4           LDU    ,S
  D0A3: BD E2 A2        JSR    $E2A2                ; -> crt_b1_E2A2
  D0A6: 32 64           LEAS   4,S
  D0A8: 39              RTS
  D0A9: 32 64           LEAS   4,S
  D0AB: 39              RTS

; -------------------------------------------------------------------------
; exerciser_30_registers @ $D0AC: Exerciser 30: Interactive Hardware Registers exerciser
; -------------------------------------------------------------------------
exerciser_30_registers:
  D0AC: 34 06           PSHS   A,B
  D0AE: 32 7F           LEAS   -1,S
  D0B0: BD 92 C5        JSR    $92C5                ; -> get_diag_abort_flag
  D0B3: C6 20           LDB    #$20
  D0B5: E7 F8 01        STB    [1,S]
  D0B8: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D0BB: 8E F0 A2        LDX    #$F0A2
  D0BE: 1F 10           TFR    X,D
  D0C0: BD BA 45        JSR    $BA45                ; -> console_puts
  D0C3: F6 41 98        LDB    $4198
  D0C6: 27 03           BEQ    $D0CB
  D0C8: 32 63           LEAS   3,S
  D0CA: 39              RTS
  D0CB: CC F8 A0        LDD    #$F8A0
  D0CE: 34 06           PSHS   A,B
  D0D0: CC F8 90        LDD    #$F890
  D0D3: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D0D6: 32 62           LEAS   2,S
  D0D8: E7 E4           STB    ,S
  D0DA: F6 41 98        LDB    $4198
  D0DD: 27 03           BEQ    $D0E2
  D0DF: 32 63           LEAS   3,S
  D0E1: 39              RTS
  D0E2: E6 E4           LDB    ,S
  D0E4: C1 31           CMPB   #$31
  D0E6: 27 06           BEQ    $D0EE
  D0E8: C1 32           CMPB   #$32
  D0EA: 27 06           BEQ    $D0F2
  D0EC: 20 09           BRA    $D0F7
  D0EE: 8D 1C           BSR    $D10C                ; -> b1_sub_D10C
  D0F0: 20 05           BRA    $D0F7
  D0F2: 17 01 35        LBSR   $D22A                ; -> b1_sub_D22A
  D0F5: 20 00           BRA    $D0F7
  D0F7: F6 41 98        LDB    $4198
  D0FA: 27 03           BEQ    $D0FF
  D0FC: 32 63           LEAS   3,S
  D0FE: 39              RTS
  D0FF: BD BC B1        JSR    $BCB1                ; -> console_prompt_choice
  D102: F6 41 98        LDB    $4198
  D105: 27 B1           BEQ    $D0B8
  D107: 32 63           LEAS   3,S
  D109: 39              RTS
  D10A: 20 AC           BRA    $D0B8

; -------------------------------------------------------------------------
; b1_sub_D10C @ $D10C: Bank 1 subroutine @ $D10C
; -------------------------------------------------------------------------
b1_sub_D10C:
  D10C: 32 7B           LEAS   -5,S
  D10E: BD BA 69        JSR    $BA69                ; -> console_flush
  D111: F6 41 98        LDB    $4198
  D114: 27 03           BEQ    $D119
  D116: 32 65           LEAS   5,S
  D118: 39              RTS
  D119: E6 9F EE 42     LDB    [$EE42]
  D11D: 4F              CLRA
  D11E: 34 06           PSHS   A,B
  D120: CC F8 A3        LDD    #$F8A3
  D123: 34 06           PSHS   A,B
  D125: 8E 42 32        LDX    #$4232
  D128: 1F 10           TFR    X,D
  D12A: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D12D: 32 64           LEAS   4,S
  D12F: BD BA 69        JSR    $BA69                ; -> console_flush
  D132: F6 41 98        LDB    $4198
  D135: 27 03           BEQ    $D13A
  D137: 32 65           LEAS   5,S
  D139: 39              RTS
  D13A: CC 00 FF        LDD    #$00FF
  D13D: 34 06           PSHS   A,B
  D13F: 5F              CLRB
  D140: 4F              CLRA
  D141: 34 06           PSHS   A,B
  D143: CC F8 CB        LDD    #$F8CB
  D146: BD BA A9        JSR    $BAA9                ; -> console_printf_2
  D149: 32 64           LEAS   4,S
  D14B: E7 E4           STB    ,S
  D14D: F6 41 98        LDB    $4198
  D150: 27 03           BEQ    $D155
  D152: 32 65           LEAS   5,S
  D154: 39              RTS
  D155: E6 E4           LDB    ,S
  D157: E7 9F EE 42     STB    [$EE42]
  D15B: 4F              CLRA
  D15C: 34 06           PSHS   A,B
  D15E: CC F8 E8        LDD    #$F8E8
  D161: 34 06           PSHS   A,B
  D163: 8E 42 32        LDX    #$4232
  D166: 1F 10           TFR    X,D
  D168: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D16B: 32 64           LEAS   4,S
  D16D: BD BA 69        JSR    $BA69                ; -> console_flush
  D170: F6 41 98        LDB    $4198
  D173: 27 03           BEQ    $D178
  D175: 32 65           LEAS   5,S
  D177: 39              RTS
  D178: 8E 42 32        LDX    #$4232
  D17B: AF 63           STX    3,S
  D17D: 6F 61           CLR    1,S
  D17F: 20 1D           BRA    $D19E
  D181: 17 00 86        LBSR   $D20A                ; -> b1_sub_D20A
  D184: E7 62           STB    2,S
  D186: 4F              CLRA
  D187: 34 06           PSHS   A,B
  D189: CC F9 10        LDD    #$F910
  D18C: 34 06           PSHS   A,B
  D18E: EC 67           LDD    7,S
  D190: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D193: 32 64           LEAS   4,S
  D195: EC 63           LDD    3,S
  D197: C3 00 03        ADDD   #$0003
  D19A: ED 63           STD    3,S
  D19C: 6C 61           INC    1,S
  D19E: E6 61           LDB    1,S
  D1A0: C1 10           CMPB   #$10
  D1A2: 25 DD           BCS    $D181
  D1A4: BD BA 69        JSR    $BA69                ; -> console_flush
  D1A7: F6 41 98        LDB    $4198
  D1AA: 27 CC           BEQ    $D178
  D1AC: 20 02           BRA    $D1B0
  D1AE: 20 C8           BRA    $D178
  D1B0: C6 01           LDB    #$01
  D1B2: E7 9F EE 22     STB    [$EE22]
  D1B6: C6 01           LDB    #$01
  D1B8: E7 9F EE 28     STB    [$EE28]
  D1BC: C6 01           LDB    #$01
  D1BE: E7 9F EE 2A     STB    [$EE2A]
  D1C2: C6 F3           LDB    #$F3
  D1C4: E7 9F EE 18     STB    [$EE18]
  D1C8: C6 1B           LDB    #$1B
  D1CA: E7 9F EE 20     STB    [$EE20]
  D1CE: 5F              CLRB
  D1CF: 4F              CLRA
  D1D0: 34 06           PSHS   A,B
  D1D2: 34 06           PSHS   A,B
  D1D4: BD 89 B4        JSR    $89B4                ; -> far_set_oscor_dac
  D1D7: 32 64           LEAS   4,S
  D1D9: 5F              CLRB
  D1DA: 4F              CLRA
  D1DB: 34 06           PSHS   A,B
  D1DD: 34 06           PSHS   A,B
  D1DF: CC 00 01        LDD    #$0001
  D1E2: BD 89 B4        JSR    $89B4                ; -> far_set_oscor_dac
  D1E5: 32 64           LEAS   4,S
  D1E7: C6 A1           LDB    #$A1
  D1E9: E7 9F EE 1A     STB    [$EE1A]
  D1ED: C6 01           LDB    #$01
  D1EF: E7 9F EE 26     STB    [$EE26]
  D1F3: C6 01           LDB    #$01
  D1F5: E7 9F EE 28     STB    [$EE28]
  D1F9: C6 01           LDB    #$01
  D1FB: E7 9F EE 2A     STB    [$EE2A]
  D1FF: 6F 9F EE 2E     CLR    [$EE2E]
  D203: 6F 9F EE 2C     CLR    [$EE2C]
  D207: 32 65           LEAS   5,S
  D209: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D20A @ $D20A: Bank 1 subroutine @ $D20A
; -------------------------------------------------------------------------
b1_sub_D20A:
  D20A: 32 7F           LEAS   -1,S
  D20C: E6 9F EE 44     LDB    [$EE44]
  D210: E7 E4           STB    ,S
  D212: C6 01           LDB    #$01
  D214: E7 9F EE 44     STB    [$EE44]
  D218: E6 9F EE 1E     LDB    [$EE1E]
  D21C: C4 01           ANDB   #$01
  D21E: C1 01           CMPB   #$01
  D220: 26 F6           BNE    $D218
  D222: E6 9F EE 44     LDB    [$EE44]
  D226: 4F              CLRA
  D227: 32 61           LEAS   1,S
  D229: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D22A @ $D22A: Bank 1 subroutine @ $D22A
; -------------------------------------------------------------------------
b1_sub_D22A:
  D22A: 32 77           LEAS   -9,S
  D22C: CC F9 45        LDD    #$F945
  D22F: 34 06           PSHS   A,B
  D231: CC F9 16        LDD    #$F916
  D234: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D237: 32 62           LEAS   2,S
  D239: E7 68           STB    8,S
  D23B: F6 41 98        LDB    $4198
  D23E: 27 03           BEQ    $D243
  D240: 32 69           LEAS   9,S
  D242: 39              RTS
  D243: E6 68           LDB    8,S
  D245: C0 31           SUBB   #$31
  D247: E7 68           STB    8,S
  D249: 5F              CLRB
  D24A: 4F              CLRA
  D24B: ED 62           STD    2,S
  D24D: 6F 65           CLR    5,S
  D24F: 20 52           BRA    $D2A3
  D251: 8E 42 32        LDX    #$4232
  D254: AF 66           STX    6,S
  D256: 6F 64           CLR    4,S
  D258: 20 37           BRA    $D291
  D25A: E6 64           LDB    4,S
  D25C: 4F              CLRA
  D25D: 34 06           PSHS   A,B
  D25F: E6 67           LDB    7,S
  D261: 86 08           LDA    #$08
  D263: 3D              MUL
  D264: E3 E1           ADDD   ,S++
  D266: 34 06           PSHS   A,B
  D268: E6 6A           LDB    10,S
  D26A: 4F              CLRA
  D26B: BD 8A 23        JSR    $8A23                ; -> far_eeprom_read_word
  D26E: 32 62           LEAS   2,S
  D270: ED E4           STD    ,S
  D272: EC 62           LDD    2,S
  D274: E3 E4           ADDD   ,S
  D276: ED 62           STD    2,S
  D278: EC E4           LDD    ,S
  D27A: 34 06           PSHS   A,B
  D27C: CC F9 48        LDD    #$F948
  D27F: 34 06           PSHS   A,B
  D281: EC 6A           LDD    10,S
  D283: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D286: 32 64           LEAS   4,S
  D288: EC 66           LDD    6,S
  D28A: C3 00 05        ADDD   #$0005
  D28D: ED 66           STD    6,S
  D28F: 6C 64           INC    4,S
  D291: E6 64           LDB    4,S
  D293: C1 08           CMPB   #$08
  D295: 25 C3           BCS    $D25A
  D297: BD BA 69        JSR    $BA69                ; -> console_flush
  D29A: F6 41 98        LDB    $4198
  D29D: 27 02           BEQ    $D2A1
  D29F: 20 08           BRA    $D2A9
  D2A1: 6C 65           INC    5,S
  D2A3: E6 65           LDB    5,S
  D2A5: C1 08           CMPB   #$08
  D2A7: 25 A8           BCS    $D251
  D2A9: F6 41 98        LDB    $4198
  D2AC: 27 03           BEQ    $D2B1
  D2AE: 32 69           LEAS   9,S
  D2B0: 39              RTS
  D2B1: EC 62           LDD    2,S
  D2B3: 26 14           BNE    $D2C9
  D2B5: CC F9 4F        LDD    #$F94F
  D2B8: 34 06           PSHS   A,B
  D2BA: 8E 42 32        LDX    #$4232
  D2BD: 1F 10           TFR    X,D
  D2BF: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D2C2: 32 62           LEAS   2,S
  D2C4: BD BA 69        JSR    $BA69                ; -> console_flush
  D2C7: 20 3F           BRA    $D308
  D2C9: CC F9 5B        LDD    #$F95B
  D2CC: 34 06           PSHS   A,B
  D2CE: 8E 42 32        LDX    #$4232
  D2D1: 1F 10           TFR    X,D
  D2D3: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D2D6: 32 62           LEAS   2,S
  D2D8: BD BA 69        JSR    $BA69                ; -> console_flush
  D2DB: F6 41 98        LDB    $4198
  D2DE: 27 03           BEQ    $D2E3
  D2E0: 32 69           LEAS   9,S
  D2E2: 39              RTS
  D2E3: CC 00 3F        LDD    #$003F
  D2E6: 34 06           PSHS   A,B
  D2E8: E6 6A           LDB    10,S
  D2EA: 4F              CLRA
  D2EB: BD 8A 23        JSR    $8A23                ; -> far_eeprom_read_word
  D2EE: 32 62           LEAS   2,S
  D2F0: 34 06           PSHS   A,B
  D2F2: EC 64           LDD    4,S
  D2F4: 34 06           PSHS   A,B
  D2F6: CC F9 6E        LDD    #$F96E
  D2F9: 34 06           PSHS   A,B
  D2FB: 8E 42 32        LDX    #$4232
  D2FE: 1F 10           TFR    X,D
  D300: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D303: 32 66           LEAS   6,S
  D305: BD BA 69        JSR    $BA69                ; -> console_flush
  D308: 8D 03           BSR    $D30D                ; -> b1_sub_D30D
  D30A: 32 69           LEAS   9,S
  D30C: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D30D @ $D30D: Bank 1 subroutine @ $D30D
; -------------------------------------------------------------------------
b1_sub_D30D:
  D30D: 32 79           LEAS   -7,S
  D30F: 8E 00 00        LDX    #$0000
  D312: AF E4           STX    ,S
  D314: E6 9F EE 1A     LDB    [$EE1A]
  D318: CA 40           ORB    #$40
  D31A: E7 9F EE 1A     STB    [$EE1A]
  D31E: C4 BF           ANDB   #$BF
  D320: E7 9F EE 1A     STB    [$EE1A]
  D324: 5F              CLRB
  D325: 4F              CLRA
  D326: ED 63           STD    3,S
  D328: 20 45           BRA    $D36F
  D32A: 6F F4           CLR    [,S]
  D32C: CC 00 07        LDD    #$0007
  D32F: ED 65           STD    5,S
  D331: 20 28           BRA    $D35B
  D333: C6 01           LDB    #$01
  D335: E7 9F EE 48     STB    [$EE48]
  D339: E6 9F EE 46     LDB    [$EE46]
  D33D: C4 04           ANDB   #$04
  D33F: 54              LSRB
  D340: 54              LSRB
  D341: 4F              CLRA
  D342: AE 65           LDX    5,S
  D344: 27 06           BEQ    $D34C
  D346: 58              ASLB
  D347: 49              ROLA
  D348: 30 1F           LEAX   -1,X
  D34A: 26 FA           BNE    $D346
  D34C: E7 62           STB    2,S
  D34E: E6 F4           LDB    [,S]
  D350: EA 62           ORB    2,S
  D352: E7 F4           STB    [,S]
  D354: EC 65           LDD    5,S
  D356: 83 00 01        SUBD   #$0001
  D359: ED 65           STD    5,S
  D35B: EC 65           LDD    5,S
  D35D: 10 83 00 00     CMPD   #$0000
  D361: 2C D0           BGE    $D333
  D363: 6C 61           INC    1,S
  D365: 26 02           BNE    $D369
  D367: 6C E4           INC    ,S
  D369: 6C 64           INC    4,S
  D36B: 26 02           BNE    $D36F
  D36D: 6C 63           INC    3,S
  D36F: EC 63           LDD    3,S
  D371: 10 83 08 CA     CMPD   #$08CA
  D375: 2D B3           BLT    $D32A
  D377: 32 67           LEAS   7,S
  D379: 39              RTS

; -------------------------------------------------------------------------
; exerciser_23_signal_path @ $D37A: Exerciser 23: Interactive Signal Path exerciser
; -------------------------------------------------------------------------
exerciser_23_signal_path:
  D37A: 34 06           PSHS   A,B
  D37C: 32 77           LEAS   -9,S
  D37E: BD 92 C5        JSR    $92C5                ; -> get_diag_abort_flag
  D381: C6 20           LDB    #$20
  D383: E7 F8 09        STB    [9,S]
  D386: CC 00 00        LDD    #$0000
  D389: CE 00 00        LDU    #$0000
  D38C: ED 67           STD    7,S
  D38E: EF 65           STU    5,S
  D390: ED 63           STD    3,S
  D392: EF 61           STU    1,S
  D394: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D397: 8E F0 AC        LDX    #$F0AC
  D39A: 1F 10           TFR    X,D
  D39C: BD BA 45        JSR    $BA45                ; -> console_puts
  D39F: F6 41 98        LDB    $4198
  D3A2: 27 03           BEQ    $D3A7
  D3A4: 32 6B           LEAS   11,S
  D3A6: 39              RTS
  D3A7: CC FA 5D        LDD    #$FA5D
  D3AA: 34 06           PSHS   A,B
  D3AC: CC FA 4D        LDD    #$FA4D
  D3AF: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D3B2: 32 62           LEAS   2,S
  D3B4: E7 E4           STB    ,S
  D3B6: F6 41 98        LDB    $4198
  D3B9: 27 03           BEQ    $D3BE
  D3BB: 32 6B           LEAS   11,S
  D3BD: 39              RTS
  D3BE: E6 E4           LDB    ,S
  D3C0: C0 31           SUBB   #$31
  D3C2: C1 06           CMPB   #$06
  D3C4: 22 40           BHI    $D406
  D3C6: 4F              CLRA
  D3C7: 8E D3 CE        LDX    #$D3CE
  D3CA: 58              ASLB
  D3CB: 49              ROLA
  D3CC: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $D3CE (7 entries) ---
  D3CE: D3 DC           FDB    $D3DC                ; case 0 -> $D3DC
  D3D0: D3 E0           FDB    $D3E0                ; case 1 -> $D3E0
  D3D2: D3 E9           FDB    $D3E9                ; case 2 -> $D3E9
  D3D4: D3 F2           FDB    $D3F2                ; case 3 -> $D3F2
  D3D6: D3 F7           FDB    $D3F7                ; case 4 -> $D3F7
  D3D8: D3 FC           FDB    $D3FC                ; case 5 -> $D3FC
  D3DA: D4 01           FDB    $D401                ; case 6 -> $D401
  D3DC: 8D 40           BSR    $D41E                ; -> b1_sub_D41E
  D3DE: 20 26           BRA    $D406
  D3E0: 30 61           LEAX   1,S
  D3E2: 1F 10           TFR    X,D
  D3E4: 17 00 83        LBSR   $D46A                ; -> b1_sub_D46A
  D3E7: 20 1D           BRA    $D406
  D3E9: 30 61           LEAX   1,S
  D3EB: 1F 10           TFR    X,D
  D3ED: 17 00 E2        LBSR   $D4D2                ; -> b1_sub_D4D2
  D3F0: 20 14           BRA    $D406
  D3F2: 17 01 3D        LBSR   $D532                ; -> b1_sub_D532
  D3F5: 20 0F           BRA    $D406
  D3F7: 17 02 74        LBSR   $D66E                ; -> b1_sub_D66E
  D3FA: 20 0A           BRA    $D406
  D3FC: 17 03 4A        LBSR   $D749                ; -> b1_sub_D749
  D3FF: 20 05           BRA    $D406
  D401: 17 03 DD        LBSR   $D7E1                ; -> b1_sub_D7E1
  D404: 20 00           BRA    $D406
  D406: F6 41 98        LDB    $4198
  D409: 27 03           BEQ    $D40E
  D40B: 32 6B           LEAS   11,S
  D40D: 39              RTS
  D40E: BD BC B1        JSR    $BCB1                ; -> console_prompt_choice
  D411: F6 41 98        LDB    $4198
  D414: 10 27 FF 7C     LBEQ   $D394
  D418: 32 6B           LEAS   11,S
  D41A: 39              RTS
  D41B: 16 FF 76        LBRA   $D394

; -------------------------------------------------------------------------
; b1_sub_D41E @ $D41E: Bank 1 subroutine @ $D41E
; -------------------------------------------------------------------------
b1_sub_D41E:
  D41E: 32 7E           LEAS   -2,S
  D420: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D423: BD BC 23        JSR    $BC23                ; -> console_print_menu
  D426: E7 61           STB    1,S
  D428: F6 41 98        LDB    $4198
  D42B: 27 03           BEQ    $D430
  D42D: 32 62           LEAS   2,S
  D42F: 39              RTS
  D430: 8E F0 C0        LDX    #$F0C0
  D433: 1F 10           TFR    X,D
  D435: BD BA 45        JSR    $BA45                ; -> console_puts
  D438: F6 41 98        LDB    $4198
  D43B: 27 03           BEQ    $D440
  D43D: 32 62           LEAS   2,S
  D43F: 39              RTS
  D440: CC FB 0D        LDD    #$FB0D
  D443: 34 06           PSHS   A,B
  D445: CC FB 00        LDD    #$FB00
  D448: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D44B: 32 62           LEAS   2,S
  D44D: E7 E4           STB    ,S
  D44F: F6 41 98        LDB    $4198
  D452: 27 03           BEQ    $D457
  D454: 32 62           LEAS   2,S
  D456: 39              RTS
  D457: E6 E4           LDB    ,S
  D459: 4F              CLRA
  D45A: C3 FF CF        ADDD   #$FFCF
  D45D: 34 06           PSHS   A,B
  D45F: E6 63           LDB    3,S
  D461: 4F              CLRA
  D462: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  D465: 32 62           LEAS   2,S
  D467: 32 62           LEAS   2,S
  D469: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D46A @ $D46A: Bank 1 subroutine @ $D46A
; -------------------------------------------------------------------------
b1_sub_D46A:
  D46A: 34 06           PSHS   A,B
  D46C: 32 7B           LEAS   -5,S
  D46E: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D471: BD BC 23        JSR    $BC23                ; -> console_print_menu
  D474: E7 E4           STB    ,S
  D476: F6 41 98        LDB    $4198
  D479: 27 03           BEQ    $D47E
  D47B: 32 67           LEAS   7,S
  D47D: 39              RTS
  D47E: CC 00 00        LDD    #$0000
  D481: CE 44 FA        LDU    #$44FA
  D484: 34 06           PSHS   A,B
  D486: 34 40           PSHS   U
  D488: CC 00 00        LDD    #$0000
  D48B: CE C4 FA        LDU    #$C4FA
  D48E: 34 06           PSHS   A,B
  D490: 34 40           PSHS   U
  D492: CC FB 16        LDD    #$FB16
  D495: BD BA C8        JSR    $BAC8                ; -> console_printf_3
  D498: 32 68           LEAS   8,S
  D49A: ED 63           STD    3,S
  D49C: EF 61           STU    1,S
  D49E: F6 41 98        LDB    $4198
  D4A1: 27 03           BEQ    $D4A6
  D4A3: 32 67           LEAS   7,S
  D4A5: 39              RTS
  D4A6: EC 63           LDD    3,S
  D4A8: EE 61           LDU    1,S
  D4AA: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  D4AD: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  D4B1: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  D4B4: 34 06           PSHS   A,B
  D4B6: E6 62           LDB    2,S
  D4B8: 4F              CLRA
  D4B9: BD 89 99        JSR    $8999                ; -> far_set_head_strobe_dac
  D4BC: 32 62           LEAS   2,S
  D4BE: E6 E4           LDB    ,S
  D4C0: 86 04           LDA    #$04
  D4C2: 3D              MUL
  D4C3: AE 65           LDX    5,S
  D4C5: 30 8B           LEAX   D,X
  D4C7: EC 63           LDD    3,S
  D4C9: EE 61           LDU    1,S
  D4CB: ED 02           STD    2,X
  D4CD: EF 84           STU    ,X
  D4CF: 32 67           LEAS   7,S
  D4D1: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D4D2 @ $D4D2: Bank 1 subroutine @ $D4D2
; -------------------------------------------------------------------------
b1_sub_D4D2:
  D4D2: 34 06           PSHS   A,B
  D4D4: 32 7D           LEAS   -3,S
  D4D6: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D4D9: BD BC 23        JSR    $BC23                ; -> console_print_menu
  D4DC: E7 E4           STB    ,S
  D4DE: F6 41 98        LDB    $4198
  D4E1: 27 03           BEQ    $D4E6
  D4E3: 32 65           LEAS   5,S
  D4E5: 39              RTS
  D4E6: CC 00 FF        LDD    #$00FF
  D4E9: 34 06           PSHS   A,B
  D4EB: CC 00 02        LDD    #$0002
  D4EE: 34 06           PSHS   A,B
  D4F0: CC FB 1F        LDD    #$FB1F
  D4F3: BD BA 8A        JSR    $BA8A                ; -> console_printf_1
  D4F6: 32 64           LEAS   4,S
  D4F8: ED 61           STD    1,S
  D4FA: F6 41 98        LDB    $4198
  D4FD: 27 03           BEQ    $D502
  D4FF: 32 65           LEAS   5,S
  D501: 39              RTS
  D502: EC 61           LDD    1,S
  D504: 34 06           PSHS   A,B
  D506: E6 62           LDB    2,S
  D508: 4F              CLRA
  D509: BD 89 7D        JSR    $897D                ; -> far_set_gain_stage_and_dac
  D50C: 32 62           LEAS   2,S
  D50E: E6 E4           LDB    ,S
  D510: 86 04           LDA    #$04
  D512: 3D              MUL
  D513: AE 63           LDX    3,S
  D515: 30 8B           LEAX   D,X
  D517: EC 02           LDD    2,X
  D519: EE 84           LDU    ,X
  D51B: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  D51E: 40 80 00 00     FCB    $40,$80,$00,$00      ; inline literal: float=4 (0x40800000)
  D522: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  D525: 34 06           PSHS   A,B
  D527: E6 62           LDB    2,S
  D529: 4F              CLRA
  D52A: BD 89 99        JSR    $8999                ; -> far_set_head_strobe_dac
  D52D: 32 62           LEAS   2,S
  D52F: 32 65           LEAS   5,S
  D531: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D532 @ $D532: Bank 1 subroutine @ $D532
; -------------------------------------------------------------------------
b1_sub_D532:
  D532: 32 7A           LEAS   -6,S
  D534: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D537: CC FB 66        LDD    #$FB66
  D53A: 34 06           PSHS   A,B
  D53C: CC FB 34        LDD    #$FB34
  D53F: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D542: 32 62           LEAS   2,S
  D544: E7 E4           STB    ,S
  D546: F6 41 98        LDB    $4198
  D549: 27 03           BEQ    $D54E
  D54B: 32 66           LEAS   6,S
  D54D: 39              RTS
  D54E: E6 E4           LDB    ,S
  D550: C1 6E           CMPB   #$6E
  D552: 26 07           BNE    $D55B
  D554: CC 14 00        LDD    #$1400
  D557: ED 64           STD    4,S
  D559: 20 05           BRA    $D560
  D55B: CC 00 FF        LDD    #$00FF
  D55E: ED 64           STD    4,S
  D560: EC 64           LDD    4,S
  D562: 34 06           PSHS   A,B
  D564: CC 00 01        LDD    #$0001
  D567: 34 06           PSHS   A,B
  D569: CC FB 69        LDD    #$FB69
  D56C: BD BA 8A        JSR    $BA8A                ; -> console_printf_1
  D56F: 32 64           LEAS   4,S
  D571: ED 61           STD    1,S
  D573: F6 41 98        LDB    $4198
  D576: 27 03           BEQ    $D57B
  D578: 32 66           LEAS   6,S
  D57A: 39              RTS
  D57B: CC FB A2        LDD    #$FBA2
  D57E: 34 06           PSHS   A,B
  D580: CC FB 7B        LDD    #$FB7B
  D583: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D586: 32 62           LEAS   2,S
  D588: E7 63           STB    3,S
  D58A: F6 41 98        LDB    $4198
  D58D: 27 03           BEQ    $D592
  D58F: 32 66           LEAS   6,S
  D591: 39              RTS
  D592: CC 00 01        LDD    #$0001
  D595: 34 06           PSHS   A,B
  D597: CC 00 08        LDD    #$0008
  D59A: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D59D: 32 62           LEAS   2,S
  D59F: CC 00 01        LDD    #$0001
  D5A2: 34 06           PSHS   A,B
  D5A4: CC 00 04        LDD    #$0004
  D5A7: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D5AA: 32 62           LEAS   2,S
  D5AC: E6 9F EE 1A     LDB    [$EE1A]
  D5B0: C4 FD           ANDB   #$FD
  D5B2: E7 9F EE 1A     STB    [$EE1A]
  D5B6: C6 01           LDB    #$01
  D5B8: E7 9F EE 22     STB    [$EE22]
  D5BC: F6 40 DA        LDB    $40DA
  D5BF: 27 10           BEQ    $D5D1
  D5C1: E6 9F EE 4E     LDB    [$EE4E]
  D5C5: CA 04           ORB    #$04
  D5C7: E7 9F EE 4E     STB    [$EE4E]
  D5CB: C4 FB           ANDB   #$FB
  D5CD: E7 9F EE 4E     STB    [$EE4E]
  D5D1: F6 40 DB        LDB    $40DB
  D5D4: 27 10           BEQ    $D5E6
  D5D6: E6 9F EE 4E     LDB    [$EE4E]
  D5DA: CA 10           ORB    #$10
  D5DC: E7 9F EE 4E     STB    [$EE4E]
  D5E0: C4 EF           ANDB   #$EF
  D5E2: E7 9F EE 4E     STB    [$EE4E]
  D5E6: E6 E4           LDB    ,S
  D5E8: C1 63           CMPB   #$63
  D5EA: 26 06           BNE    $D5F2
  D5EC: C6 01           LDB    #$01
  D5EE: E7 9F EE 24     STB    [$EE24]
  D5F2: E6 63           LDB    3,S
  D5F4: C1 6F           CMPB   #$6F
  D5F6: 26 07           BNE    $D5FF
  D5F8: EC 61           LDD    1,S
  D5FA: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  D5FD: 20 4A           BRA    $D649
  D5FF: EC 61           LDD    1,S
  D601: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  D604: C6 01           LDB    #$01
  D606: E7 9F EE 22     STB    [$EE22]
  D60A: F6 40 DA        LDB    $40DA
  D60D: 27 10           BEQ    $D61F
  D60F: E6 9F EE 4E     LDB    [$EE4E]
  D613: CA 04           ORB    #$04
  D615: E7 9F EE 4E     STB    [$EE4E]
  D619: C4 FB           ANDB   #$FB
  D61B: E7 9F EE 4E     STB    [$EE4E]
  D61F: F6 40 DB        LDB    $40DB
  D622: 27 10           BEQ    $D634
  D624: E6 9F EE 4E     LDB    [$EE4E]
  D628: CA 10           ORB    #$10
  D62A: E7 9F EE 4E     STB    [$EE4E]
  D62E: C4 EF           ANDB   #$EF
  D630: E7 9F EE 4E     STB    [$EE4E]
  D634: E6 E4           LDB    ,S
  D636: C1 63           CMPB   #$63
  D638: 26 06           BNE    $D640
  D63A: C6 01           LDB    #$01
  D63C: E7 9F EE 24     STB    [$EE24]
  D640: F6 41 98        LDB    $4198
  D643: 27 BA           BEQ    $D5FF
  D645: 20 02           BRA    $D649
  D647: 20 B6           BRA    $D5FF
  D649: E6 9F EE 1A     LDB    [$EE1A]
  D64D: CA 02           ORB    #$02
  D64F: E7 9F EE 1A     STB    [$EE1A]
  D653: 5F              CLRB
  D654: 4F              CLRA
  D655: 34 06           PSHS   A,B
  D657: CC 00 08        LDD    #$0008
  D65A: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D65D: 32 62           LEAS   2,S
  D65F: 5F              CLRB
  D660: 4F              CLRA
  D661: 34 06           PSHS   A,B
  D663: CC 00 04        LDD    #$0004
  D666: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D669: 32 62           LEAS   2,S
  D66B: 32 66           LEAS   6,S
  D66D: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D66E @ $D66E: Bank 1 subroutine @ $D66E
; -------------------------------------------------------------------------
b1_sub_D66E:
  D66E: 32 7B           LEAS   -5,S
  D670: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D673: BD BC 23        JSR    $BC23                ; -> console_print_menu
  D676: E7 E4           STB    ,S
  D678: F6 41 98        LDB    $4198
  D67B: 27 03           BEQ    $D680
  D67D: 32 65           LEAS   5,S
  D67F: 39              RTS
  D680: E6 9F EE 1A     LDB    [$EE1A]
  D684: C4 FD           ANDB   #$FD
  D686: E7 9F EE 1A     STB    [$EE1A]
  D68A: E6 E4           LDB    ,S
  D68C: 26 0F           BNE    $D69D
  D68E: CC 00 01        LDD    #$0001
  D691: 34 06           PSHS   A,B
  D693: CC 00 08        LDD    #$0008
  D696: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D699: 32 62           LEAS   2,S
  D69B: 20 0D           BRA    $D6AA
  D69D: CC 00 01        LDD    #$0001
  D6A0: 34 06           PSHS   A,B
  D6A2: CC 00 04        LDD    #$0004
  D6A5: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D6A8: 32 62           LEAS   2,S
  D6AA: F6 40 DA        LDB    $40DA
  D6AD: 27 10           BEQ    $D6BF
  D6AF: E6 9F EE 4E     LDB    [$EE4E]
  D6B3: CA 04           ORB    #$04
  D6B5: E7 9F EE 4E     STB    [$EE4E]
  D6B9: C4 FB           ANDB   #$FB
  D6BB: E7 9F EE 4E     STB    [$EE4E]
  D6BF: F6 40 DB        LDB    $40DB
  D6C2: 27 10           BEQ    $D6D4
  D6C4: E6 9F EE 4E     LDB    [$EE4E]
  D6C8: CA 10           ORB    #$10
  D6CA: E7 9F EE 4E     STB    [$EE4E]
  D6CE: C4 EF           ANDB   #$EF
  D6D0: E7 9F EE 4E     STB    [$EE4E]
  D6D4: 8E 42 32        LDX    #$4232
  D6D7: AF 63           STX    3,S
  D6D9: 6F 61           CLR    1,S
  D6DB: 20 35           BRA    $D712
  D6DD: C6 01           LDB    #$01
  D6DF: E7 9F EE 22     STB    [$EE22]
  D6E3: CC 00 01        LDD    #$0001
  D6E6: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  D6E9: E6 E4           LDB    ,S
  D6EB: 4F              CLRA
  D6EC: 34 06           PSHS   A,B
  D6EE: CC 00 01        LDD    #$0001
  D6F1: A3 E1           SUBD   ,S++
  D6F3: 8E 00 02        LDX    #$0002
  D6F6: E6 8B           LDB    D,X
  D6F8: E7 62           STB    2,S
  D6FA: 4F              CLRA
  D6FB: 34 06           PSHS   A,B
  D6FD: CC FB A5        LDD    #$FBA5
  D700: 34 06           PSHS   A,B
  D702: EC 67           LDD    7,S
  D704: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D707: 32 64           LEAS   4,S
  D709: EC 63           LDD    3,S
  D70B: C3 00 03        ADDD   #$0003
  D70E: ED 63           STD    3,S
  D710: 6C 61           INC    1,S
  D712: E6 61           LDB    1,S
  D714: C1 10           CMPB   #$10
  D716: 25 C5           BCS    $D6DD
  D718: BD BA 69        JSR    $BA69                ; -> console_flush
  D71B: F6 41 98        LDB    $4198
  D71E: 27 B4           BEQ    $D6D4
  D720: 20 02           BRA    $D724
  D722: 20 B0           BRA    $D6D4
  D724: E6 9F EE 1A     LDB    [$EE1A]
  D728: CA 02           ORB    #$02
  D72A: E7 9F EE 1A     STB    [$EE1A]
  D72E: 5F              CLRB
  D72F: 4F              CLRA
  D730: 34 06           PSHS   A,B
  D732: CC 00 08        LDD    #$0008
  D735: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D738: 32 62           LEAS   2,S
  D73A: 5F              CLRB
  D73B: 4F              CLRA
  D73C: 34 06           PSHS   A,B
  D73E: CC 00 04        LDD    #$0004
  D741: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  D744: 32 62           LEAS   2,S
  D746: 32 65           LEAS   5,S
  D748: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D749 @ $D749: Bank 1 subroutine @ $D749
; -------------------------------------------------------------------------
b1_sub_D749:
  D749: 32 79           LEAS   -7,S
  D74B: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D74E: 8E F0 D6        LDX    #$F0D6
  D751: 1F 10           TFR    X,D
  D753: BD BA 45        JSR    $BA45                ; -> console_puts
  D756: F6 41 98        LDB    $4198
  D759: 27 03           BEQ    $D75E
  D75B: 32 67           LEAS   7,S
  D75D: 39              RTS
  D75E: CC FB FB        LDD    #$FBFB
  D761: 34 06           PSHS   A,B
  D763: CC FB E5        LDD    #$FBE5
  D766: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D769: 32 62           LEAS   2,S
  D76B: E7 63           STB    3,S
  D76D: F6 41 98        LDB    $4198
  D770: 27 03           BEQ    $D775
  D772: 32 67           LEAS   7,S
  D774: 39              RTS
  D775: E6 63           LDB    3,S
  D777: C1 31           CMPB   #$31
  D779: 26 07           BNE    $D782
  D77B: 8E 00 02        LDX    #$0002
  D77E: AF 61           STX    1,S
  D780: 20 05           BRA    $D787
  D782: 8E 28 06        LDX    #$2806
  D785: AF 61           STX    1,S
  D787: F6 41 98        LDB    $4198
  D78A: 27 03           BEQ    $D78F
  D78C: 32 67           LEAS   7,S
  D78E: 39              RTS
  D78F: EC 61           LDD    1,S
  D791: 34 06           PSHS   A,B
  D793: CC FB FE        LDD    #$FBFE
  D796: 34 06           PSHS   A,B
  D798: 8E 42 32        LDX    #$4232
  D79B: 1F 10           TFR    X,D
  D79D: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D7A0: 32 64           LEAS   4,S
  D7A2: 8E 42 37        LDX    #$4237
  D7A5: AF 65           STX    5,S
  D7A7: 6F 64           CLR    4,S
  D7A9: 20 23           BRA    $D7CE
  D7AB: E6 F8 01        LDB    [1,S]
  D7AE: E7 E4           STB    ,S
  D7B0: 6C 62           INC    2,S
  D7B2: 26 02           BNE    $D7B6
  D7B4: 6C 61           INC    1,S
  D7B6: 4F              CLRA
  D7B7: 34 06           PSHS   A,B
  D7B9: CC FC 04        LDD    #$FC04
  D7BC: 34 06           PSHS   A,B
  D7BE: EC 69           LDD    9,S
  D7C0: BD DC 18        JSR    $DC18                ; -> sprintf_b1
  D7C3: 32 64           LEAS   4,S
  D7C5: EC 65           LDD    5,S
  D7C7: C3 00 03        ADDD   #$0003
  D7CA: ED 65           STD    5,S
  D7CC: 6C 64           INC    4,S
  D7CE: E6 64           LDB    4,S
  D7D0: C1 10           CMPB   #$10
  D7D2: 25 D7           BCS    $D7AB
  D7D4: BD BA 69        JSR    $BA69                ; -> console_flush
  D7D7: F6 41 98        LDB    $4198
  D7DA: 27 B3           BEQ    $D78F
  D7DC: 32 67           LEAS   7,S
  D7DE: 39              RTS
  D7DF: 20 AE           BRA    $D78F

; -------------------------------------------------------------------------
; b1_sub_D7E1 @ $D7E1: Bank 1 subroutine @ $D7E1
; -------------------------------------------------------------------------
b1_sub_D7E1:
  D7E1: 32 78           LEAS   -8,S
  D7E3: BD BC 5E        JSR    $BC5E                ; -> console_clear
  D7E6: 8E F0 E0        LDX    #$F0E0
  D7E9: 1F 10           TFR    X,D
  D7EB: BD BA 45        JSR    $BA45                ; -> console_puts
  D7EE: F6 41 98        LDB    $4198
  D7F1: 27 03           BEQ    $D7F6
  D7F3: 32 68           LEAS   8,S
  D7F5: 39              RTS
  D7F6: CC FC 54        LDD    #$FC54
  D7F9: 34 06           PSHS   A,B
  D7FB: CC FC 41        LDD    #$FC41
  D7FE: BD BA EE        JSR    $BAEE                ; -> console_printf_4
  D801: 32 62           LEAS   2,S
  D803: E7 E4           STB    ,S
  D805: F6 41 98        LDB    $4198
  D808: 27 03           BEQ    $D80D
  D80A: 32 68           LEAS   8,S
  D80C: 39              RTS
  D80D: E6 E4           LDB    ,S
  D80F: C1 31           CMPB   #$31
  D811: 26 0E           BNE    $D821
  D813: 8E 00 02        LDX    #$0002
  D816: AF 62           STX    2,S
  D818: 1F 10           TFR    X,D
  D81A: C3 28 00        ADDD   #$2800
  D81D: ED 64           STD    4,S
  D81F: 20 0C           BRA    $D82D
  D821: 8E 28 06        LDX    #$2806
  D824: AF 62           STX    2,S
  D826: 1F 10           TFR    X,D
  D828: C3 02 00        ADDD   #$0200
  D82B: ED 64           STD    4,S
  D82D: CC 00 FF        LDD    #$00FF
  D830: 34 06           PSHS   A,B
  D832: 5F              CLRB
  D833: 4F              CLRA
  D834: 34 06           PSHS   A,B
  D836: CC FC 57        LDD    #$FC57
  D839: BD BA A9        JSR    $BAA9                ; -> console_printf_2
  D83C: 32 64           LEAS   4,S
  D83E: E7 61           STB    1,S
  D840: F6 41 98        LDB    $4198
  D843: 27 03           BEQ    $D848
  D845: 32 68           LEAS   8,S
  D847: 39              RTS
  D848: EC 62           LDD    2,S
  D84A: ED 66           STD    6,S
  D84C: 20 0B           BRA    $D859
  D84E: E6 61           LDB    1,S
  D850: E7 F8 06        STB    [6,S]
  D853: 6C 67           INC    7,S
  D855: 26 02           BNE    $D859
  D857: 6C 66           INC    6,S
  D859: EC 64           LDD    4,S
  D85B: 10 A3 66        CMPD   6,S
  D85E: 24 EE           BCC    $D84E
  D860: 32 68           LEAS   8,S
  D862: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D863 @ $D863: Bank 1 subroutine @ $D863
; -------------------------------------------------------------------------
b1_sub_D863:
  D863: 34 06           PSHS   A,B
  D865: 34 40           PSHS   U
  D867: CC 00 01        LDD    #$0001
  D86A: 34 06           PSHS   A,B
  D86C: EC 6C           LDD    12,S
  D86E: 34 06           PSHS   A,B
  D870: EC 6C           LDD    12,S
  D872: 34 06           PSHS   A,B
  D874: EC 6C           LDD    12,S
  D876: 34 06           PSHS   A,B
  D878: EC 6A           LDD    10,S
  D87A: EE 68           LDU    8,S
  D87C: 8D 24           BSR    $D8A2                ; -> b1_sub_D8A2
  D87E: 32 68           LEAS   8,S
  D880: 32 64           LEAS   4,S
  D882: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D883 @ $D883: Bank 1 subroutine @ $D883
; -------------------------------------------------------------------------
b1_sub_D883:
  D883: 34 06           PSHS   A,B
  D885: 34 40           PSHS   U
  D887: 5F              CLRB
  D888: 4F              CLRA
  D889: 34 06           PSHS   A,B
  D88B: EC 6C           LDD    12,S
  D88D: 34 06           PSHS   A,B
  D88F: EC 6C           LDD    12,S
  D891: 34 06           PSHS   A,B
  D893: EC 6C           LDD    12,S
  D895: 34 06           PSHS   A,B
  D897: EC 6A           LDD    10,S
  D899: EE 68           LDU    8,S
  D89B: 8D 05           BSR    $D8A2                ; -> b1_sub_D8A2
  D89D: 32 68           LEAS   8,S
  D89F: 32 64           LEAS   4,S
  D8A1: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_D8A2 @ $D8A2: Bank 1 subroutine @ $D8A2
; -------------------------------------------------------------------------
b1_sub_D8A2:
  D8A2: 34 06           PSHS   A,B
  D8A4: 34 40           PSHS   U
  D8A6: 32 E8 EB        LEAS   -21,S
  D8A9: 30 6E           LEAX   14,S
  D8AB: 34 10           PSHS   X
  D8AD: EC E8 19        LDD    25,S
  D8B0: EE E8 17        LDU    23,S
  D8B3: BD E0 02        JSR    $E002                ; -> crt_b1_E002
  D8B6: 32 62           LEAS   2,S
  D8B8: EC 6F           LDD    15,S
  D8BA: 10 83 7F FF     CMPD   #$7FFF
  D8BE: 10 26 00 92     LBNE   $D954
  D8C2: E6 6E           LDB    14,S
  D8C4: 27 08           BEQ    $D8CE
  D8C6: CC 00 01        LDD    #$0001
  D8C9: ED F8 1F        STD    [31,S]
  D8CC: 20 05           BRA    $D8D3
  D8CE: 5F              CLRB
  D8CF: 4F              CLRA
  D8D0: ED F8 1F        STD    [31,S]
  D8D3: 5F              CLRB
  D8D4: 4F              CLRA
  D8D5: ED F8 1D        STD    [29,S]
  D8D8: EC E8 13        LDD    19,S
  D8DB: EE E8 11        LDU    17,S
  D8DE: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  D8E1: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  D8E5: 26 18           BNE    $D8FF
  D8E7: CC FC 6D        LDD    #$FC6D
  D8EA: 34 06           PSHS   A,B
  D8EC: 8E 45 D9        LDX    #$45D9
  D8EF: 1F 10           TFR    X,D
  D8F1: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  D8F4: 32 62           LEAS   2,S
  D8F6: 8E 45 D9        LDX    #$45D9
  D8F9: 1F 10           TFR    X,D
  D8FB: 32 E8 19        LEAS   25,S
  D8FE: 39              RTS
  D8FF: CC FC 71        LDD    #$FC71
  D902: 34 06           PSHS   A,B
  D904: 8E 45 D9        LDX    #$45D9
  D907: 1F 10           TFR    X,D
  D909: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  D90C: 32 62           LEAS   2,S
  D90E: F6 45 DD        LDB    $45DD
  D911: EB E8 11        ADDB   17,S
  D914: F7 45 DD        STB    $45DD
  D917: E6 E8 12        LDB    18,S
  D91A: 54              LSRB
  D91B: 54              LSRB
  D91C: 54              LSRB
  D91D: 54              LSRB
  D91E: 4F              CLRA
  D91F: 17 02 28        LBSR   $DB4A                ; -> b1_sub_DB4A
  D922: F7 45 E0        STB    $45E0
  D925: E6 E8 12        LDB    18,S
  D928: C4 0F           ANDB   #$0F
  D92A: 4F              CLRA
  D92B: 17 02 1C        LBSR   $DB4A                ; -> b1_sub_DB4A
  D92E: F7 45 E1        STB    $45E1
  D931: E6 E8 13        LDB    19,S
  D934: 54              LSRB
  D935: 54              LSRB
  D936: 54              LSRB
  D937: 54              LSRB
  D938: 4F              CLRA
  D939: 17 02 0E        LBSR   $DB4A                ; -> b1_sub_DB4A
  D93C: F7 45 E2        STB    $45E2
  D93F: E6 E8 13        LDB    19,S
  D942: C4 0F           ANDB   #$0F
  D944: 4F              CLRA
  D945: 17 02 02        LBSR   $DB4A                ; -> b1_sub_DB4A
  D948: F7 45 E3        STB    $45E3
  D94B: 8E 45 D9        LDX    #$45D9
  D94E: 1F 10           TFR    X,D
  D950: 32 E8 19        LEAS   25,S
  D953: 39              RTS
  D954: EC E8 1B        LDD    27,S
  D957: 10 83 00 00     CMPD   #$0000
  D95B: 2C 05           BGE    $D962
  D95D: 5F              CLRB
  D95E: 4F              CLRA
  D95F: ED E8 1B        STD    27,S
  D962: EC E8 1B        LDD    27,S
  D965: 10 83 00 4F     CMPD   #$004F
  D969: 2D 06           BLT    $D971
  D96B: CC 00 4E        LDD    #$004E
  D96E: ED E8 1B        STD    27,S
  D971: 5F              CLRB
  D972: 4F              CLRA
  D973: ED 6C           STD    12,S
  D975: ED F8 1F        STD    [31,S]
  D978: 8E 45 D9        LDX    #$45D9
  D97B: AF 68           STX    8,S
  D97D: EC E8 17        LDD    23,S
  D980: EE E8 15        LDU    21,S
  D983: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  D986: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  D98A: 2C 15           BGE    $D9A1
  D98C: CC 00 01        LDD    #$0001
  D98F: ED F8 1F        STD    [31,S]
  D992: EC E8 17        LDD    23,S
  D995: EE E8 15        LDU    21,S
  D998: BD E2 A2        JSR    $E2A2                ; -> crt_b1_E2A2
  D99B: ED E8 17        STD    23,S
  D99E: EF E8 15        STU    21,S
  D9A1: 30 E4           LEAX   ,S
  D9A3: 34 10           PSHS   X
  D9A5: EC E8 19        LDD    25,S
  D9A8: EE E8 17        LDU    23,S
  D9AB: 17 01 BA        LBSR   $DB68                ; -> b1_sub_DB68
  D9AE: 32 62           LEAS   2,S
  D9B0: ED E8 17        STD    23,S
  D9B3: EF E8 15        STU    21,S
  D9B6: 8E 46 29        LDX    #$4629
  D9B9: AF 6A           STX    10,S
  D9BB: EC 62           LDD    2,S
  D9BD: EE E4           LDU    ,S
  D9BF: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  D9C2: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  D9C6: 27 61           BEQ    $DA29
  D9C8: 20 38           BRA    $DA02
  D9CA: 30 E4           LEAX   ,S
  D9CC: 34 10           PSHS   X
  D9CE: EC 64           LDD    4,S
  D9D0: EE 62           LDU    2,S
  D9D2: BD DE CB        JSR    $DECB                ; -> crt_b1_DECB
  D9D5: 41 20 00 00     FCB    $41,$20,$00,$00      ; inline literal: float=10 (0x41200000)
  D9D9: 17 01 8C        LBSR   $DB68                ; -> b1_sub_DB68
  D9DC: 32 62           LEAS   2,S
  D9DE: ED 66           STD    6,S
  D9E0: EF 64           STU    4,S
  D9E2: BD DC A8        JSR    $DCA8                ; -> crt_b1_DCA8
  D9E5: 3C F5 C2 8F     FCB    $3C,$F5,$C2,$8F      ; inline literal: float=0.03 (0x3CF5C28F)
  D9E9: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  D9EC: 41 20 00 00     FCB    $41,$20,$00,$00      ; inline literal: float=10 (0x41200000)
  D9F0: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  D9F3: C3 00 30        ADDD   #$0030
  D9F6: AE 6A           LDX    10,S
  D9F8: E7 82           STB    ,-X
  D9FA: AF 6A           STX    10,S
  D9FC: 6C 6D           INC    13,S
  D9FE: 26 02           BNE    $DA02
  DA00: 6C 6C           INC    12,S
  DA02: EC 62           LDD    2,S
  DA04: EE E4           LDU    ,S
  DA06: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  DA09: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  DA0D: 26 BB           BNE    $D9CA
  DA0F: 20 0C           BRA    $DA1D
  DA11: AE 6A           LDX    10,S
  DA13: E6 80           LDB    ,X+
  DA15: AF 6A           STX    10,S
  DA17: AE 68           LDX    8,S
  DA19: E7 80           STB    ,X+
  DA1B: AF 68           STX    8,S
  DA1D: 8E 46 29        LDX    #$4629
  DA20: 1F 10           TFR    X,D
  DA22: 10 A3 6A        CMPD   10,S
  DA25: 22 EA           BHI    $DA11
  DA27: 20 3C           BRA    $DA65
  DA29: EC E8 17        LDD    23,S
  DA2C: EE E8 15        LDU    21,S
  DA2F: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  DA32: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  DA36: 2F 2D           BLE    $DA65
  DA38: 20 11           BRA    $DA4B
  DA3A: EC 66           LDD    6,S
  DA3C: EE 64           LDU    4,S
  DA3E: ED E8 17        STD    23,S
  DA41: EF E8 15        STU    21,S
  DA44: EC 6C           LDD    12,S
  DA46: 83 00 01        SUBD   #$0001
  DA49: ED 6C           STD    12,S
  DA4B: EC E8 17        LDD    23,S
  DA4E: EE E8 15        LDU    21,S
  DA51: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  DA54: 41 20 00 00     FCB    $41,$20,$00,$00      ; inline literal: float=10 (0x41200000)
  DA58: ED 66           STD    6,S
  DA5A: EF 64           STU    4,S
  DA5C: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  DA5F: 3F 80 00 00     FCB    $3F,$80,$00,$00      ; inline literal: float=1 (0x3F800000)
  DA63: 2D D5           BLT    $DA3A
  DA65: EC E8 1B        LDD    27,S
  DA68: C3 45 D9        ADDD   #$45D9
  DA6B: ED 6A           STD    10,S
  DA6D: E6 E8 22        LDB    34,S
  DA70: 26 06           BNE    $DA78
  DA72: EC 6A           LDD    10,S
  DA74: E3 6C           ADDD   12,S
  DA76: ED 6A           STD    10,S
  DA78: EC 6C           LDD    12,S
  DA7A: ED F8 1D        STD    [29,S]
  DA7D: 8E 45 D9        LDX    #$45D9
  DA80: 1F 10           TFR    X,D
  DA82: 10 A3 6A        CMPD   10,S
  DA85: 23 3A           BLS    $DAC1
  DA87: 7F 45 D9        CLR    $45D9
  DA8A: 32 E8 19        LEAS   25,S
  DA8D: 39              RTS
  DA8E: 20 31           BRA    $DAC1
  DA90: CC 00 00        LDD    #$0000
  DA93: CE 41 20        LDU    #$4120
  DA96: 30 E8 15        LEAX   21,S
  DA99: BD E1 7C        JSR    $E17C                ; -> crt_b1_E17C
  DA9C: 30 64           LEAX   4,S
  DA9E: 34 10           PSHS   X
  DAA0: EC E8 19        LDD    25,S
  DAA3: EE E8 17        LDU    23,S
  DAA6: 17 00 BF        LBSR   $DB68                ; -> b1_sub_DB68
  DAA9: 32 62           LEAS   2,S
  DAAB: ED E8 17        STD    23,S
  DAAE: EF E8 15        STU    21,S
  DAB1: EC 66           LDD    6,S
  DAB3: EE 64           LDU    4,S
  DAB5: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  DAB8: C3 00 30        ADDD   #$0030
  DABB: AE 68           LDX    8,S
  DABD: E7 80           STB    ,X+
  DABF: AF 68           STX    8,S
  DAC1: EC 6A           LDD    10,S
  DAC3: 10 A3 68        CMPD   8,S
  DAC6: 25 0A           BCS    $DAD2
  DAC8: 8E 46 29        LDX    #$4629
  DACB: 1F 10           TFR    X,D
  DACD: 10 A3 68        CMPD   8,S
  DAD0: 22 BE           BHI    $DA90
  DAD2: 8E 46 29        LDX    #$4629
  DAD5: 1F 10           TFR    X,D
  DAD7: 10 A3 6A        CMPD   10,S
  DADA: 24 0C           BCC    $DAE8
  DADC: 7F 46 28        CLR    $4628
  DADF: 8E 45 D9        LDX    #$45D9
  DAE2: 1F 10           TFR    X,D
  DAE4: 32 E8 19        LEAS   25,S
  DAE7: 39              RTS
  DAE8: EC 6A           LDD    10,S
  DAEA: ED 68           STD    8,S
  DAEC: E6 F8 0A        LDB    [10,S]
  DAEF: CB 05           ADDB   #$05
  DAF1: E7 F8 0A        STB    [10,S]
  DAF4: 20 41           BRA    $DB37
  DAF6: C6 30           LDB    #$30
  DAF8: E7 F8 0A        STB    [10,S]
  DAFB: 8E 45 D9        LDX    #$45D9
  DAFE: 1F 10           TFR    X,D
  DB00: 10 A3 6A        CMPD   10,S
  DB03: 24 0A           BCC    $DB0F
  DB05: AE 6A           LDX    10,S
  DB07: 30 1F           LEAX   -1,X
  DB09: AF 6A           STX    10,S
  DB0B: 6C 84           INC    ,X
  DB0D: 20 28           BRA    $DB37
  DB0F: C6 31           LDB    #$31
  DB11: E7 F8 0A        STB    [10,S]
  DB14: EC F8 1D        LDD    [29,S]
  DB17: C3 00 01        ADDD   #$0001
  DB1A: ED F8 1D        STD    [29,S]
  DB1D: E6 E8 22        LDB    34,S
  DB20: 26 15           BNE    $DB37
  DB22: 8E 45 D9        LDX    #$45D9
  DB25: 1F 10           TFR    X,D
  DB27: 10 A3 68        CMPD   8,S
  DB2A: 24 05           BCC    $DB31
  DB2C: C6 30           LDB    #$30
  DB2E: E7 F8 08        STB    [8,S]
  DB31: 6C 69           INC    9,S
  DB33: 26 02           BNE    $DB37
  DB35: 6C 68           INC    8,S
  DB37: E6 F8 0A        LDB    [10,S]
  DB3A: C1 39           CMPB   #$39
  DB3C: 22 B8           BHI    $DAF6
  DB3E: 6F F8 08        CLR    [8,S]
  DB41: 8E 45 D9        LDX    #$45D9
  DB44: 1F 10           TFR    X,D
  DB46: 32 E8 19        LEAS   25,S
  DB49: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_DB4A @ $DB4A: Bank 1 subroutine @ $DB4A
; -------------------------------------------------------------------------
b1_sub_DB4A:
  DB4A: 34 04           PSHS   B
  DB4C: 32 7F           LEAS   -1,S
  DB4E: E6 61           LDB    1,S
  DB50: CB 30           ADDB   #$30
  DB52: E7 61           STB    1,S
  DB54: C1 39           CMPB   #$39
  DB56: 23 06           BLS    $DB5E
  DB58: CB 07           ADDB   #$07
  DB5A: E7 E4           STB    ,S
  DB5C: 20 04           BRA    $DB62
  DB5E: E6 61           LDB    1,S
  DB60: E7 E4           STB    ,S
  DB62: E6 E4           LDB    ,S
  DB64: 4F              CLRA
  DB65: 32 62           LEAS   2,S
  DB67: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_DB68 @ $DB68: Bank 1 subroutine @ $DB68
; -------------------------------------------------------------------------
b1_sub_DB68:
  DB68: 34 06           PSHS   A,B
  DB6A: 34 40           PSHS   U
  DB6C: 32 78           LEAS   -8,S
  DB6E: EC 6A           LDD    10,S
  DB70: EE 68           LDU    8,S
  DB72: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  DB75: ED 66           STD    6,S
  DB77: EF 64           STU    4,S
  DB79: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  DB7C: 7F FF FF FF     FCB    $7F,$FF,$FF,$FF      ; inline literal: float=nan (0x7FFFFFFF)
  DB80: 27 0D           BEQ    $DB8F
  DB82: EC 66           LDD    6,S
  DB84: EE 64           LDU    4,S
  DB86: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  DB89: 80 00 00 00     FCB    $80,$00,$00,$00      ; inline literal: float=-0 (0x80000000)
  DB8D: 26 13           BNE    $DBA2
  DB8F: EC 6A           LDD    10,S
  DB91: EE 68           LDU    8,S
  DB93: AE 6E           LDX    14,S
  DB95: ED 02           STD    2,X
  DB97: EF 84           STU    ,X
  DB99: CC 00 00        LDD    #$0000
  DB9C: CE 00 00        LDU    #$0000
  DB9F: 32 6C           LEAS   12,S
  DBA1: 39              RTS
  DBA2: EC 66           LDD    6,S
  DBA4: EE 64           LDU    4,S
  DBA6: BD ED 1F        JSR    $ED1F                ; -> crt_b1_ED1F
  DBA9: AE 6E           LDX    14,S
  DBAB: ED 02           STD    2,X
  DBAD: EF 84           STU    ,X
  DBAF: EC 6A           LDD    10,S
  DBB1: EE 68           LDU    8,S
  DBB3: AE 6E           LDX    14,S
  DBB5: BD DC D7        JSR    $DCD7                ; -> crt_b1_DCD7
  DBB8: ED 62           STD    2,S
  DBBA: EF E4           STU    ,S
  DBBC: EC 62           LDD    2,S
  DBBE: EE E4           LDU    ,S
  DBC0: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  DBC3: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  DBC7: 2C 0B           BGE    $DBD4
  DBC9: EC 62           LDD    2,S
  DBCB: EE E4           LDU    ,S
  DBCD: BD E2 A2        JSR    $E2A2                ; -> crt_b1_E2A2
  DBD0: ED 62           STD    2,S
  DBD2: EF E4           STU    ,S
  DBD4: EC 62           LDD    2,S
  DBD6: EE E4           LDU    ,S
  DBD8: 32 6C           LEAS   12,S
  DBDA: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_DBDB @ $DBDB: Bank 1 subroutine @ $DBDB
; -------------------------------------------------------------------------
b1_sub_DBDB:
  DBDB: 34 06           PSHS   A,B
  DBDD: 32 7E           LEAS   -2,S
  DBDF: 5F              CLRB
  DBE0: 4F              CLRA
  DBE1: ED E4           STD    ,S
  DBE3: 20 1E           BRA    $DC03
  DBE5: EC E4           LDD    ,S
  DBE7: 34 06           PSHS   A,B
  DBE9: 58              ASLB
  DBEA: 49              ROLA
  DBEB: 58              ASLB
  DBEC: 49              ROLA
  DBED: E3 E1           ADDD   ,S++
  DBEF: 58              ASLB
  DBF0: 49              ROLA
  DBF1: 34 06           PSHS   A,B
  DBF3: AE F8 04        LDX    [4,S]
  DBF6: E6 80           LDB    ,X+
  DBF8: AF F8 04        STX    [4,S]
  DBFB: 4F              CLRA
  DBFC: E3 E1           ADDD   ,S++
  DBFE: C3 FF D0        ADDD   #$FFD0
  DC01: ED E4           STD    ,S
  DC03: AE F8 02        LDX    [2,S]
  DC06: E6 84           LDB    ,X
  DC08: 4F              CLRA
  DC09: 8E F0 EB        LDX    #$F0EB
  DC0C: E6 8B           LDB    D,X
  DC0E: C4 01           ANDB   #$01
  DC10: 5D              TSTB
  DC11: 26 D2           BNE    $DBE5
  DC13: EC E4           LDD    ,S
  DC15: 32 64           LEAS   4,S
  DC17: 39              RTS

; -------------------------------------------------------------------------
; sprintf_b1 @ $DC18: sprintf(buf, fmt, ...) entry point (far-call ID 51)
; -------------------------------------------------------------------------
sprintf_b1:
  DC18: 34 06           PSHS   A,B
  DC1A: 30 66           LEAX   6,S
  DC1C: 34 10           PSHS   X
  DC1E: EC 66           LDD    6,S
  DC20: 34 06           PSHS   A,B
  DC22: EC 64           LDD    4,S
  DC24: BD E5 0E        JSR    $E50E                ; -> doprnt_b1
  DC27: 32 64           LEAS   4,S
  DC29: 32 62           LEAS   2,S
  DC2B: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_DC2C @ $DC2C: Bank 1 C/float runtime helper @ $DC2C
; -------------------------------------------------------------------------
crt_b1_DC2C:
  DC2C: 34 06           PSHS   A,B
  DC2E: 32 7E           LEAS   -2,S
  DC30: EC 62           LDD    2,S
  DC32: ED E4           STD    ,S
  DC34: AE 66           LDX    6,S
  DC36: E6 80           LDB    ,X+
  DC38: AF 66           STX    6,S
  DC3A: AE E4           LDX    ,S
  DC3C: E7 80           STB    ,X+
  DC3E: AF E4           STX    ,S
  DC40: 5D              TSTB
  DC41: 26 F1           BNE    $DC34
  DC43: EC 62           LDD    2,S
  DC45: 32 64           LEAS   4,S
  DC47: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_DC48 @ $DC48: Bank 1 C/float runtime helper @ $DC48
; -------------------------------------------------------------------------
crt_b1_DC48:
  DC48: 34 06           PSHS   A,B
  DC4A: 32 7E           LEAS   -2,S
  DC4C: EC 62           LDD    2,S
  DC4E: ED E4           STD    ,S
  DC50: 20 00           BRA    $DC52
  DC52: EC 68           LDD    8,S
  DC54: 83 00 01        SUBD   #$0001
  DC57: ED 68           STD    8,S
  DC59: C3 00 01        ADDD   #$0001
  DC5C: ED 7E           STD    -2,S
  DC5E: 27 0F           BEQ    $DC6F
  DC60: AE 66           LDX    6,S
  DC62: E6 80           LDB    ,X+
  DC64: AF 66           STX    6,S
  DC66: AE E4           LDX    ,S
  DC68: E7 80           STB    ,X+
  DC6A: AF E4           STX    ,S
  DC6C: 5D              TSTB
  DC6D: 26 E3           BNE    $DC52
  DC6F: EC 68           LDD    8,S
  DC71: 10 83 00 00     CMPD   #$0000
  DC75: 2E 0D           BGT    $DC84
  DC77: EC 62           LDD    2,S
  DC79: 32 64           LEAS   4,S
  DC7B: 39              RTS
  DC7C: AE E4           LDX    ,S
  DC7E: 30 01           LEAX   1,X
  DC80: AF E4           STX    ,S
  DC82: 6F 1F           CLR    -1,X
  DC84: EC 68           LDD    8,S
  DC86: 83 00 01        SUBD   #$0001
  DC89: ED 68           STD    8,S
  DC8B: C3 00 01        ADDD   #$0001
  DC8E: ED 7E           STD    -2,S
  DC90: 26 EA           BNE    $DC7C
  DC92: EC 62           LDD    2,S
  DC94: 32 64           LEAS   4,S
  DC96: 39              RTS
  DC97: 8D 51           BSR    $DCEA                ; -> crt_b1_DCEA
  DC99: ED 02           STD    2,X
  DC9B: EF 84           STU    ,X
  DC9D: 39              RTS
  DC9E: 30 62           LEAX   2,S
  DCA0: 8D 48           BSR    $DCEA                ; -> crt_b1_DCEA
  DCA2: AE E4           LDX    ,S
  DCA4: 32 66           LEAS   6,S
  DCA6: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_DCA8 @ $DCA8: Bank 1 C/float runtime helper @ $DCA8
; -------------------------------------------------------------------------
crt_b1_DCA8:
  DCA8: AE E4           LDX    ,S
  DCAA: 8D 3E           BSR    $DCEA                ; -> crt_b1_DCEA
  DCAC: 35 10           PULS   X
  DCAE: 6E 04           JMP    4,X
  DCB0: 34 16           PSHS   A,B,X
  DCB2: 34 40           PSHS   U
  DCB4: EC 02           LDD    2,X
  DCB6: EE 84           LDU    ,X
  DCB8: 30 E4           LEAX   ,S
  DCBA: 8D 1B           BSR    $DCD7                ; -> crt_b1_DCD7
  DCBC: 32 64           LEAS   4,S
  DCBE: 35 10           PULS   X
  DCC0: ED 02           STD    2,X
  DCC2: EF 84           STU    ,X
  DCC4: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_DCC5 @ $DCC5: Bank 1 C/float runtime helper @ $DCC5
; -------------------------------------------------------------------------
crt_b1_DCC5:
  DCC5: 30 62           LEAX   2,S
  DCC7: 8D 0E           BSR    $DCD7                ; -> crt_b1_DCD7
  DCC9: AE E4           LDX    ,S
  DCCB: 32 66           LEAS   6,S
  DCCD: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_DCCF @ $DCCF: Bank 1 C/float runtime helper @ $DCCF
; -------------------------------------------------------------------------
crt_b1_DCCF:
  DCCF: AE E4           LDX    ,S
  DCD1: 8D 04           BSR    $DCD7                ; -> crt_b1_DCD7
  DCD3: 35 10           PULS   X
  DCD5: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_DCD7 @ $DCD7: Bank 1 C/float runtime helper @ $DCD7
; -------------------------------------------------------------------------
crt_b1_DCD7:
  DCD7: 34 10           PSHS   X
  DCD9: 17 03 34        LBSR   $E010                ; -> crt_b1_E010
  DCDC: 34 01           PSHS   CC
  DCDE: EC 84           LDD    ,X
  DCE0: 88 80           EORA   #$80
  DCE2: 1F 03           TFR    D,U
  DCE4: EC 02           LDD    2,X
  DCE6: 35 01           PULS   CC
  DCE8: 20 0D           BRA    $DCF7

; -------------------------------------------------------------------------
; crt_b1_DCEA @ $DCEA: Bank 1 C/float runtime helper @ $DCEA
; -------------------------------------------------------------------------
crt_b1_DCEA:
  DCEA: 34 10           PSHS   X
  DCEC: 17 03 21        LBSR   $E010                ; -> crt_b1_E010
  DCEF: 34 01           PSHS   CC
  DCF1: EC 02           LDD    2,X
  DCF3: EE 84           LDU    ,X
  DCF5: 35 01           PULS   CC
  DCF7: 2B 0F           BMI    $DD08
  DCF9: 25 12           BCS    $DD0D
  DCFB: 27 34           BEQ    $DD31
  DCFD: 17 03 10        LBSR   $E010                ; -> crt_b1_E010
  DD00: 2B 28           BMI    $DD2A
  DD02: 25 26           BCS    $DD2A
  DD04: 27 0E           BEQ    $DD14
  DD06: 8D 3E           BSR    $DD46                ; -> crt_b1_DD46
  DD08: 17 03 7F        LBSR   $E08A                ; -> crt_b1_E08A
  DD0B: 35 90           PULS   X,PC
  DD0D: 17 03 00        LBSR   $E010                ; -> crt_b1_E010
  DD10: 2B 18           BMI    $DD2A
  DD12: 25 04           BCS    $DD18
  DD14: 32 67           LEAS   7,S
  DD16: 20 F0           BRA    $DD08
  DD18: A6 E4           LDA    ,S
  DD1A: A1 67           CMPA   7,S
  DD1C: 32 67           LEAS   7,S
  DD1E: 27 E8           BEQ    $DD08
  DD20: 86 04           LDA    #$04
  DD22: A7 63           STA    3,S
  DD24: EC 69           LDD    9,S
  DD26: ED 64           STD    4,S
  DD28: 20 DE           BRA    $DD08
  DD2A: 17 03 5D        LBSR   $E08A                ; -> crt_b1_E08A
  DD2D: 32 67           LEAS   7,S
  DD2F: 35 90           PULS   X,PC
  DD31: 17 02 DC        LBSR   $E010                ; -> crt_b1_E010
  DD34: 2B F4           BMI    $DD2A
  DD36: 25 F2           BCS    $DD2A
  DD38: 26 F0           BNE    $DD2A
  DD3A: A6 E4           LDA    ,S
  DD3C: A1 67           CMPA   7,S
  DD3E: 32 67           LEAS   7,S
  DD40: 27 C6           BEQ    $DD08
  DD42: 6F E4           CLR    ,S
  DD44: 20 C2           BRA    $DD08

; -------------------------------------------------------------------------
; crt_b1_DD46 @ $DD46: Bank 1 C/float runtime helper @ $DD46
; -------------------------------------------------------------------------
crt_b1_DD46:
  DD46: 6F E2           CLR    ,-S
  DD48: 6F E2           CLR    ,-S
  DD4A: 30 6C           LEAX   12,S
  DD4C: EE 65           LDU    5,S
  DD4E: 11 A3 84        CMPU   ,X
  DD51: 27 30           BEQ    $DD83
  DD53: 2E 15           BGT    $DD6A
  DD55: 33 41           LEAU   1,U
  DD57: 64 67           LSR    7,S
  DD59: 66 68           ROR    8,S
  DD5B: 66 69           ROR    9,S
  DD5D: 66 6A           ROR    10,S
  DD5F: E6 61           LDB    1,S
  DD61: 56              RORB
  DD62: 24 02           BCC    $DD66
  DD64: CA 01           ORB    #$01
  DD66: E7 61           STB    1,S
  DD68: 20 E4           BRA    $DD4E
  DD6A: 6C 01           INC    1,X
  DD6C: 26 02           BNE    $DD70
  DD6E: 6C 84           INC    ,X
  DD70: 64 02           LSR    2,X
  DD72: 66 03           ROR    3,X
  DD74: 66 04           ROR    4,X
  DD76: 66 05           ROR    5,X
  DD78: E6 E4           LDB    ,S
  DD7A: 56              RORB
  DD7B: 24 02           BCC    $DD7F
  DD7D: CA 01           ORB    #$01
  DD7F: E7 E4           STB    ,S
  DD81: 20 CB           BRA    $DD4E
  DD83: A6 6B           LDA    11,S
  DD85: A1 64           CMPA   4,S
  DD87: 26 3C           BNE    $DDC5
  DD89: E6 E4           LDB    ,S
  DD8B: EB 61           ADDB   1,S
  DD8D: E7 E4           STB    ,S
  DD8F: EC 04           LDD    4,X
  DD91: E9 6A           ADCB   10,S
  DD93: A9 69           ADCA   9,S
  DD95: ED 04           STD    4,X
  DD97: EC 02           LDD    2,X
  DD99: E9 68           ADCB   8,S
  DD9B: A9 67           ADCA   7,S
  DD9D: ED 02           STD    2,X
  DD9F: 24 1C           BCC    $DDBD
  DDA1: 66 02           ROR    2,X
  DDA3: 66 03           ROR    3,X
  DDA5: 66 04           ROR    4,X
  DDA7: 66 05           ROR    5,X
  DDA9: E6 E4           LDB    ,S
  DDAB: 56              RORB
  DDAC: 24 02           BCC    $DDB0
  DDAE: 8A 01           ORA    #$01
  DDB0: E7 E4           STB    ,S
  DDB2: EC 84           LDD    ,X
  DDB4: C3 00 01        ADDD   #$0001
  DDB7: ED 84           STD    ,X
  DDB9: 10 29 00 87     LBVS   $DE44
  DDBD: E6 E4           LDB    ,S
  DDBF: EE 62           LDU    2,S
  DDC1: 32 6B           LEAS   11,S
  DDC3: 6E C4           JMP    ,U
  DDC5: 30 02           LEAX   2,X
  DDC7: 33 67           LEAU   7,S
  DDC9: EC E4           LDD    ,S
  DDCB: 6D 6B           TST    11,S
  DDCD: 27 04           BEQ    $DDD3
  DDCF: 1E 31           EXG    U,X
  DDD1: 1E 89           EXG    A,B
  DDD3: 6F 6B           CLR    11,S
  DDD5: E7 E2           STB    ,-S
  DDD7: A0 E0           SUBA   ,S+
  DDD9: A7 E4           STA    ,S
  DDDB: EC 02           LDD    2,X
  DDDD: E2 43           SBCB   3,U
  DDDF: A2 42           SBCA   2,U
  DDE1: ED E8 10        STD    16,S
  DDE4: EC 84           LDD    ,X
  DDE6: E2 41           SBCB   1,U
  DDE8: A2 C4           SBCA   ,U
  DDEA: ED 6E           STD    14,S
  DDEC: 24 27           BCC    $DE15
  DDEE: 86 80           LDA    #$80
  DDF0: A7 6B           STA    11,S
  DDF2: 63 6E           COM    14,S
  DDF4: 63 6F           COM    15,S
  DDF6: 63 E8 10        COM    16,S
  DDF9: 63 E8 11        COM    17,S
  DDFC: A6 E4           LDA    ,S
  DDFE: 43              COMA
  DDFF: 8B 01           ADDA   #$01
  DE01: A7 E4           STA    ,S
  DE03: EC E8 10        LDD    16,S
  DE06: C9 00           ADCB   #$00
  DE08: 89 00           ADCA   #$00
  DE0A: ED E8 10        STD    16,S
  DE0D: EC 6E           LDD    14,S
  DE0F: C9 00           ADCB   #$00
  DE11: 89 00           ADCA   #$00
  DE13: ED 6E           STD    14,S
  DE15: 6D E4           TST    ,S
  DE17: 26 10           BNE    $DE29
  DE19: EC 6E           LDD    14,S
  DE1B: 26 0C           BNE    $DE29
  DE1D: EC E8 10        LDD    16,S
  DE20: 26 07           BNE    $DE29
  DE22: CC 80 00        LDD    #$8000
  DE25: ED 6C           STD    12,S
  DE27: 20 94           BRA    $DDBD
  DE29: 6D 6E           TST    14,S
  DE2B: 2B 90           BMI    $DDBD
  DE2D: EC 6C           LDD    12,S
  DE2F: 83 00 01        SUBD   #$0001
  DE32: 29 89           BVS    $DDBD
  DE34: ED 6C           STD    12,S
  DE36: 68 E4           ASL    ,S
  DE38: 69 E8 11        ROL    17,S
  DE3B: 69 E8 10        ROL    16,S
  DE3E: 69 6F           ROL    15,S
  DE40: 69 6E           ROL    14,S
  DE42: 20 E5           BRA    $DE29
  DE44: CC 7F FF        LDD    #$7FFF
  DE47: ED 6C           STD    12,S
  DE49: 4F              CLRA
  DE4A: 5F              CLRB
  DE4B: A7 E4           STA    ,S
  DE4D: ED 6E           STD    14,S
  DE4F: ED E8 10        STD    16,S
  DE52: 16 FF 68        LBRA   $DDBD
  DE55: 30 62           LEAX   2,S
  DE57: 8D 0C           BSR    $DE65                ; -> crt_b1_DE65
  DE59: 35 10           PULS   X
  DE5B: 32 64           LEAS   4,S
  DE5D: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_DE5F @ $DE5F: Bank 1 C/float runtime helper @ $DE5F
; -------------------------------------------------------------------------
crt_b1_DE5F:
  DE5F: 35 10           PULS   X
  DE61: 8D 02           BSR    $DE65                ; -> crt_b1_DE65
  DE63: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_DE65 @ $DE65: Bank 1 C/float runtime helper @ $DE65
; -------------------------------------------------------------------------
crt_b1_DE65:
  DE65: 34 10           PSHS   X
  DE67: 1E 03           EXG    D,U
  DE69: 4D              TSTA
  DE6A: 2A 02           BPL    $DE6E
  DE6C: 8D 2C           BSR    $DE9A                ; -> crt_b1_DE9A
  DE6E: 34 46           PSHS   A,B,U
  DE70: EE 02           LDU    2,X
  DE72: EC 84           LDD    ,X
  DE74: 2A 02           BPL    $DE78
  DE76: 8D 22           BSR    $DE9A                ; -> crt_b1_DE9A
  DE78: AE E4           LDX    ,S
  DE7A: ED E4           STD    ,S
  DE7C: EC 62           LDD    2,S
  DE7E: EF 62           STU    2,S
  DE80: A3 62           SUBD   2,S
  DE82: 34 01           PSHS   CC
  DE84: 1F 10           TFR    X,D
  DE86: E2 62           SBCB   2,S
  DE88: 1F A9           TFR    CC,B
  DE8A: E4 E0           ANDB   ,S+
  DE8C: CA FB           ORB    #$FB
  DE8E: A2 E4           SBCA   ,S
  DE90: 34 01           PSHS   CC
  DE92: E4 E0           ANDB   ,S+
  DE94: 1F 9A           TFR    B,CC
  DE96: 32 64           LEAS   4,S
  DE98: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b1_DE9A @ $DE9A: Bank 1 C/float runtime helper @ $DE9A
; -------------------------------------------------------------------------
crt_b1_DE9A:
  DE9A: 88 80           EORA   #$80
  DE9C: 43              COMA
  DE9D: 53              COMB
  DE9E: 1E 30           EXG    U,D
  DEA0: 43              COMA
  DEA1: 53              COMB
  DEA2: C3 00 01        ADDD   #$0001
  DEA5: 24 02           BCC    $DEA9
  DEA7: 33 41           LEAU   1,U
  DEA9: 1E 30           EXG    U,D
  DEAB: 39              RTS
  DEAC: 34 16           PSHS   A,B,X
  DEAE: 34 40           PSHS   U
  DEB0: EC 02           LDD    2,X
  DEB2: EE 84           LDU    ,X
  DEB4: 30 E4           LEAX   ,S
  DEB6: 8D 1B           BSR    $DED3                ; -> crt_b1_DED3
  DEB8: 32 64           LEAS   4,S
  DEBA: 35 10           PULS   X
  DEBC: ED 02           STD    2,X
  DEBE: EF 84           STU    ,X
  DEC0: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_DEC1 @ $DEC1: Bank 1 C/float runtime helper @ $DEC1
; -------------------------------------------------------------------------
crt_b1_DEC1:
  DEC1: 30 62           LEAX   2,S
  DEC3: 8D 0E           BSR    $DED3                ; -> crt_b1_DED3
  DEC5: AE E4           LDX    ,S
  DEC7: 32 66           LEAS   6,S
  DEC9: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_DECB @ $DECB: Bank 1 C/float runtime helper @ $DECB
; -------------------------------------------------------------------------
crt_b1_DECB:
  DECB: AE E4           LDX    ,S
  DECD: 8D 04           BSR    $DED3                ; -> crt_b1_DED3
  DECF: 35 10           PULS   X
  DED1: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_DED3 @ $DED3: Bank 1 C/float runtime helper @ $DED3
; -------------------------------------------------------------------------
crt_b1_DED3:
  DED3: 34 10           PSHS   X
  DED5: 17 01 38        LBSR   $E010                ; -> crt_b1_E010
  DED8: 2B 13           BMI    $DEED
  DEDA: 25 16           BCS    $DEF2
  DEDC: 27 43           BEQ    $DF21
  DEDE: EC 02           LDD    2,X
  DEE0: EE 84           LDU    ,X
  DEE2: 17 01 2B        LBSR   $E010                ; -> crt_b1_E010
  DEE5: 2B 20           BMI    $DF07
  DEE7: 25 4D           BCS    $DF36
  DEE9: 27 58           BEQ    $DF43
  DEEB: 8D 5B           BSR    $DF48                ; -> crt_b1_DF48
  DEED: 17 01 9A        LBSR   $E08A                ; -> crt_b1_E08A
  DEF0: 35 90           PULS   X,PC
  DEF2: EC 02           LDD    2,X
  DEF4: EE 84           LDU    ,X
  DEF6: 17 01 17        LBSR   $E010                ; -> crt_b1_E010
  DEF9: 2B 0C           BMI    $DF07
  DEFB: 25 18           BCS    $DF15
  DEFD: A6 67           LDA    7,S
  DEFF: A8 E4           EORA   ,S
  DF01: A7 67           STA    7,S
  DF03: 32 67           LEAS   7,S
  DF05: 20 E6           BRA    $DEED
  DF07: 17 01 80        LBSR   $E08A                ; -> crt_b1_E08A
  DF0A: 32 67           LEAS   7,S
  DF0C: 35 90           PULS   X,PC
  DF0E: CC 7F FF        LDD    #$7FFF
  DF11: ED 68           STD    8,S
  DF13: 6C 6A           INC    10,S
  DF15: 32 67           LEAS   7,S
  DF17: 6C 63           INC    3,S
  DF19: 6F E4           CLR    ,S
  DF1B: EC 69           LDD    9,S
  DF1D: ED 64           STD    4,S
  DF1F: 20 CC           BRA    $DEED
  DF21: EC 02           LDD    2,X
  DF23: EE 84           LDU    ,X
  DF25: 17 00 E8        LBSR   $E010                ; -> crt_b1_E010
  DF28: 27 E4           BEQ    $DF0E
  DF2A: 2B DB           BMI    $DF07
  DF2C: A6 67           LDA    7,S
  DF2E: A8 E4           EORA   ,S
  DF30: A7 67           STA    7,S
  DF32: 32 67           LEAS   7,S
  DF34: 20 B7           BRA    $DEED
  DF36: CC 80 00        LDD    #$8000
  DF39: ED 61           STD    1,S
  DF3B: A6 67           LDA    7,S
  DF3D: A8 E4           EORA   ,S
  DF3F: A7 E4           STA    ,S
  DF41: 20 C4           BRA    $DF07
  DF43: CC 7F FF        LDD    #$7FFF
  DF46: 20 F1           BRA    $DF39

; -------------------------------------------------------------------------
; crt_b1_DF48 @ $DF48: Bank 1 C/float runtime helper @ $DF48
; -------------------------------------------------------------------------
crt_b1_DF48:
  DF48: 4F              CLRA
  DF49: 5F              CLRB
  DF4A: ED E3           STD    ,--S
  DF4C: ED E3           STD    ,--S
  DF4E: A6 66           LDA    6,S
  DF50: A8 6D           EORA   13,S
  DF52: A7 6D           STA    13,S
  DF54: EC 6E           LDD    14,S
  DF56: A3 67           SUBD   7,S
  DF58: 28 07           BVC    $DF61
  DF5A: 10 25 00 95     LBCS   $DFF3
  DF5E: 16 00 8D        LBRA   $DFEE
  DF61: 83 00 01        SUBD   #$0001
  DF64: ED 6E           STD    14,S
  DF66: AE 69           LDX    9,S
  DF68: EE 6B           LDU    11,S
  DF6A: AC E8 10        CMPX   16,S
  DF6D: 22 2B           BHI    $DF9A
  DF6F: 26 06           BNE    $DF77
  DF71: 11 A3 E8 12     CMPU   18,S
  DF75: 22 23           BHI    $DF9A
  DF77: EC 6E           LDD    14,S
  DF79: C3 00 01        ADDD   #$0001
  DF7C: ED 6E           STD    14,S
  DF7E: 10 83 7F FF     CMPD   #$7FFF
  DF82: 27 6A           BEQ    $DFEE
  DF84: 64 E8 10        LSR    16,S
  DF87: 66 E8 11        ROR    17,S
  DF8A: 66 E8 12        ROR    18,S
  DF8D: 66 E8 13        ROR    19,S
  DF90: 66 E4           ROR    ,S
  DF92: 66 61           ROR    1,S
  DF94: 66 62           ROR    2,S
  DF96: 66 63           ROR    3,S
  DF98: 20 D0           BRA    $DF6A
  DF9A: 86 21           LDA    #$21
  DF9C: A7 66           STA    6,S
  DF9E: 30 E8 10        LEAX   16,S
  DFA1: 6A 66           DEC    6,S
  DFA3: 27 3A           BEQ    $DFDF
  DFA5: 68 63           ASL    3,S
  DFA7: 69 62           ROL    2,S
  DFA9: 69 61           ROL    1,S
  DFAB: 69 E4           ROL    ,S
  DFAD: 69 03           ROL    3,X
  DFAF: 69 02           ROL    2,X
  DFB1: 69 01           ROL    1,X
  DFB3: 69 84           ROL    ,X
  DFB5: 25 16           BCS    $DFCD
  DFB7: EC 02           LDD    2,X
  DFB9: A3 6B           SUBD   11,S
  DFBB: 1F 03           TFR    D,U
  DFBD: EC 84           LDD    ,X
  DFBF: E2 6A           SBCB   10,S
  DFC1: A2 69           SBCA   9,S
  DFC3: 25 DC           BCS    $DFA1
  DFC5: EF 02           STU    2,X
  DFC7: ED 84           STD    ,X
  DFC9: 6C 63           INC    3,S
  DFCB: 20 D4           BRA    $DFA1
  DFCD: EC 02           LDD    2,X
  DFCF: A3 6B           SUBD   11,S
  DFD1: ED 02           STD    2,X
  DFD3: EC 84           LDD    ,X
  DFD5: E2 6A           SBCB   10,S
  DFD7: A2 69           SBCA   9,S
  DFD9: ED 84           STD    ,X
  DFDB: 6C 63           INC    3,S
  DFDD: 20 C2           BRA    $DFA1
  DFDF: EC 62           LDD    2,S
  DFE1: ED 02           STD    2,X
  DFE3: EC E4           LDD    ,S
  DFE5: ED 84           STD    ,X
  DFE7: EE 64           LDU    4,S
  DFE9: 32 6D           LEAS   13,S
  DFEB: 5F              CLRB
  DFEC: 6E C4           JMP    ,U
  DFEE: CC 7F FF        LDD    #$7FFF
  DFF1: 20 03           BRA    $DFF6
  DFF3: CC 80 00        LDD    #$8000
  DFF6: ED 6E           STD    14,S
  DFF8: 4F              CLRA
  DFF9: 5F              CLRB
  DFFA: ED E8 10        STD    16,S
  DFFD: ED E8 12        STD    18,S
  E000: 20 E5           BRA    $DFE7

; -------------------------------------------------------------------------
; crt_b1_E002 @ $E002: Bank 1 C/float runtime helper @ $E002
; -------------------------------------------------------------------------
crt_b1_E002:
  E002: AE 62           LDX    2,S
  E004: 8D 0A           BSR    $E010                ; -> crt_b1_E010
  E006: C6 07           LDB    #$07
  E008: A6 E0           LDA    ,S+
  E00A: A7 80           STA    ,X+
  E00C: 5A              DECB
  E00D: 26 F9           BNE    $E008
  E00F: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_E010 @ $E010: Bank 1 C/float runtime helper @ $E010
; -------------------------------------------------------------------------
crt_b1_E010:
  E010: 32 7B           LEAS   -5,S
  E012: 1E 03           EXG    D,U
  E014: 6F E4           CLR    ,S
  E016: 58              ASLB
  E017: 49              ROLA
  E018: E7 63           STB    3,S
  E01A: 66 E4           ROR    ,S
  E01C: 1F 89           TFR    A,B
  E01E: 5D              TSTB
  E01F: 27 35           BEQ    $E056
  E021: C1 FF           CMPB   #$FF
  E023: 27 18           BEQ    $E03D
  E025: 43              COMA
  E026: 66 63           ROR    3,S
  E028: C0 7F           SUBB   #$7F
  E02A: 1D              SEX
  E02B: 1C F0           ANDCC  #$F0
  E02D: 34 01           PSHS   CC
  E02F: ED 62           STD    2,S
  E031: 1F 30           TFR    U,D
  E033: EE 66           LDU    6,S
  E035: ED 65           STD    5,S
  E037: 6F 67           CLR    7,S
  E039: 35 01           PULS   CC
  E03B: 6E C4           JMP    ,U
  E03D: CC 7F FF        LDD    #$7FFF
  E040: 64 63           LSR    3,S
  E042: 26 0C           BNE    $E050
  E044: 11 83 00 00     CMPU   #$0000
  E048: 26 06           BNE    $E050
  E04A: 1C F0           ANDCC  #$F0
  E04C: 1A 01           ORCC   #$01
  E04E: 20 DD           BRA    $E02D
  E050: 1C F0           ANDCC  #$F0
  E052: 1A 08           ORCC   #$08
  E054: 20 D7           BRA    $E02D
  E056: CC 80 00        LDD    #$8000
  E059: 64 63           LSR    3,S
  E05B: 26 0C           BNE    $E069
  E05D: 11 83 00 00     CMPU   #$0000
  E061: 26 06           BNE    $E069
  E063: 1C F0           ANDCC  #$F0
  E065: 1A 04           ORCC   #$04
  E067: 20 C4           BRA    $E02D
  E069: CC FF 81        LDD    #$FF81
  E06C: 1E 03           EXG    D,U
  E06E: 58              ASLB
  E06F: 49              ROLA
  E070: 69 63           ROL    3,S
  E072: 33 5F           LEAU   -1,U
  E074: 2A F8           BPL    $E06E
  E076: 1E 03           EXG    D,U
  E078: 20 B1           BRA    $E02B
  E07A: 1F 01           TFR    D,X
  E07C: 30 07           LEAX   7,X
  E07E: C6 07           LDB    #$07
  E080: A6 82           LDA    ,-X
  E082: A7 E2           STA    ,-S
  E084: 5A              DECB
  E085: 26 F9           BNE    $E080
  E087: 8D 01           BSR    $E08A                ; -> crt_b1_E08A
  E089: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_E08A @ $E08A: Bank 1 C/float runtime helper @ $E08A
; -------------------------------------------------------------------------
crt_b1_E08A:
  E08A: EC 63           LDD    3,S
  E08C: 10 83 7F FF     CMPD   #$7FFF
  E090: 27 64           BEQ    $E0F6
  E092: 10 83 00 7F     CMPD   #$007F
  E096: 2E 65           BGT    $E0FD
  E098: 10 83 FF 81     CMPD   #$FF81
  E09C: 2D 3A           BLT    $E0D8
  E09E: CB 7F           ADDB   #$7F
  E0A0: 1F 98           TFR    B,A
  E0A2: E6 68           LDB    8,S
  E0A4: C1 80           CMPB   #$80
  E0A6: 25 1F           BCS    $E0C7
  E0A8: 22 06           BHI    $E0B0
  E0AA: E6 67           LDB    7,S
  E0AC: C5 01           BITB   #$01
  E0AE: 27 17           BEQ    $E0C7
  E0B0: 6C 67           INC    7,S
  E0B2: 26 13           BNE    $E0C7
  E0B4: 6C 66           INC    6,S
  E0B6: 26 0F           BNE    $E0C7
  E0B8: 6C 65           INC    5,S
  E0BA: 26 0B           BNE    $E0C7
  E0BC: 4C              INCA
  E0BD: 81 FF           CMPA   #$FF
  E0BF: 27 3C           BEQ    $E0FD
  E0C1: 67 65           ASR    5,S
  E0C3: 66 66           ROR    6,S
  E0C5: 66 67           ROR    7,S
  E0C7: E6 65           LDB    5,S
  E0C9: 58              ASLB
  E0CA: 68 62           ASL    2,S
  E0CC: 46              RORA
  E0CD: 56              RORB
  E0CE: 1F 03           TFR    D,U
  E0D0: EC 66           LDD    6,S
  E0D2: AE E4           LDX    ,S
  E0D4: 32 69           LEAS   9,S
  E0D6: 6E 84           JMP    ,X
  E0D8: 10 83 FF 6A     CMPD   #$FF6A
  E0DC: 2D 1C           BLT    $E0FA
  E0DE: CB 7F           ADDB   #$7F
  E0E0: 64 65           LSR    5,S
  E0E2: 66 66           ROR    6,S
  E0E4: 66 67           ROR    7,S
  E0E6: A6 68           LDA    8,S
  E0E8: 46              RORA
  E0E9: 24 02           BCC    $E0ED
  E0EB: 8A 01           ORA    #$01
  E0ED: A7 68           STA    8,S
  E0EF: 5C              INCB
  E0F0: 26 EE           BNE    $E0E0
  E0F2: 1F 98           TFR    B,A
  E0F4: 20 AC           BRA    $E0A2
  E0F6: 86 FF           LDA    #$FF
  E0F8: 20 CD           BRA    $E0C7
  E0FA: 4F              CLRA
  E0FB: 20 02           BRA    $E0FF
  E0FD: 86 FF           LDA    #$FF
  E0FF: 6F 65           CLR    5,S
  E101: 6F 66           CLR    6,S
  E103: 6F 67           CLR    7,S
  E105: 20 C0           BRA    $E0C7

; -------------------------------------------------------------------------
; crt_b1_E107 @ $E107: Bank 1 C/float runtime helper @ $E107
; -------------------------------------------------------------------------
crt_b1_E107:
  E107: 34 10           PSHS   X
  E109: 8D 52           BSR    $E15D                ; -> crt_b1_E15D
  E10B: A6 61           LDA    1,S
  E10D: 81 7F           CMPA   #$7F
  E10F: 27 37           BEQ    $E148
  E111: 6F 61           CLR    1,S
  E113: 81 17           CMPA   #$17
  E115: 27 18           BEQ    $E12F
  E117: 2D 0D           BLT    $E126
  E119: 68 64           ASL    4,S
  E11B: 69 63           ROL    3,S
  E11D: 69 62           ROL    2,S
  E11F: 69 61           ROL    1,S
  E121: 2B 25           BMI    $E148
  E123: 4A              DECA
  E124: 20 ED           BRA    $E113
  E126: 4C              INCA
  E127: 64 62           LSR    2,S
  E129: 66 63           ROR    3,S
  E12B: 66 64           ROR    4,S
  E12D: 20 E4           BRA    $E113
  E12F: A6 E0           LDA    ,S+
  E131: 35 46           PULS   A,B,U
  E133: 27 0F           BEQ    $E144
  E135: 43              COMA
  E136: 53              COMB
  E137: 1E 03           EXG    D,U
  E139: 43              COMA
  E13A: 53              COMB
  E13B: C3 00 01        ADDD   #$0001
  E13E: 24 06           BCC    $E146
  E140: 33 41           LEAU   1,U
  E142: 20 02           BRA    $E146
  E144: 1E 03           EXG    D,U
  E146: 35 90           PULS   X,PC
  E148: 6D E4           TST    ,S
  E14A: 32 65           LEAS   5,S
  E14C: 27 07           BEQ    $E155
  E14E: CE 80 00        LDU    #$8000
  E151: 4F              CLRA
  E152: 5F              CLRB
  E153: 35 90           PULS   X,PC
  E155: CE 7F FF        LDU    #$7FFF
  E158: CC FF FF        LDD    #$FFFF
  E15B: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b1_E15D @ $E15D: Bank 1 C/float runtime helper @ $E15D
; -------------------------------------------------------------------------
crt_b1_E15D:
  E15D: 32 7D           LEAS   -3,S
  E15F: 1E 03           EXG    D,U
  E161: 6F E4           CLR    ,S
  E163: 58              ASLB
  E164: 49              ROLA
  E165: 66 E4           ROR    ,S
  E167: 80 7F           SUBA   #$7F
  E169: A7 61           STA    1,S
  E16B: 54              LSRB
  E16C: 81 81           CMPA   #$81
  E16E: 2F 02           BLE    $E172
  E170: CA 80           ORB    #$80
  E172: E7 62           STB    2,S
  E174: 1F 30           TFR    U,D
  E176: EE 63           LDU    3,S
  E178: ED 63           STD    3,S
  E17A: 6E C4           JMP    ,U

; -------------------------------------------------------------------------
; crt_b1_E17C @ $E17C: Bank 1 C/float runtime helper @ $E17C
; -------------------------------------------------------------------------
crt_b1_E17C:
  E17C: 8D 17           BSR    $E195                ; -> crt_b1_E195
  E17E: ED 02           STD    2,X
  E180: EF 84           STU    ,X
  E182: 39              RTS
  E183: 30 62           LEAX   2,S
  E185: 8D 0E           BSR    $E195                ; -> crt_b1_E195
  E187: AE E4           LDX    ,S
  E189: 32 66           LEAS   6,S
  E18B: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_E18D @ $E18D: Bank 1 C/float runtime helper @ $E18D
; -------------------------------------------------------------------------
crt_b1_E18D:
  E18D: AE E4           LDX    ,S
  E18F: 8D 04           BSR    $E195                ; -> crt_b1_E195
  E191: 35 10           PULS   X
  E193: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_E195 @ $E195: Bank 1 C/float runtime helper @ $E195
; -------------------------------------------------------------------------
crt_b1_E195:
  E195: 34 10           PSHS   X
  E197: 17 FE 76        LBSR   $E010                ; -> crt_b1_E010
  E19A: 2B 13           BMI    $E1AF
  E19C: 25 16           BCS    $E1B4
  E19E: 27 41           BEQ    $E1E1
  E1A0: EC 02           LDD    2,X
  E1A2: EE 84           LDU    ,X
  E1A4: 17 FE 69        LBSR   $E010                ; -> crt_b1_E010
  E1A7: 2B 20           BMI    $E1C9
  E1A9: 25 4B           BCS    $E1F6
  E1AB: 27 49           BEQ    $E1F6
  E1AD: 8D 4F           BSR    $E1FE                ; -> crt_b1_E1FE
  E1AF: 17 FE D8        LBSR   $E08A                ; -> crt_b1_E08A
  E1B2: 35 90           PULS   X,PC
  E1B4: EC 02           LDD    2,X
  E1B6: EE 84           LDU    ,X
  E1B8: 17 FE 55        LBSR   $E010                ; -> crt_b1_E010
  E1BB: 2B 0C           BMI    $E1C9
  E1BD: 27 16           BEQ    $E1D5
  E1BF: A6 67           LDA    7,S
  E1C1: A8 E4           EORA   ,S
  E1C3: A7 67           STA    7,S
  E1C5: 32 67           LEAS   7,S
  E1C7: 20 E6           BRA    $E1AF
  E1C9: 17 FE BE        LBSR   $E08A                ; -> crt_b1_E08A
  E1CC: 32 67           LEAS   7,S
  E1CE: 35 90           PULS   X,PC
  E1D0: CC 7F FF        LDD    #$7FFF
  E1D3: ED 68           STD    8,S
  E1D5: 32 67           LEAS   7,S
  E1D7: 86 03           LDA    #$03
  E1D9: A7 63           STA    3,S
  E1DB: EC 69           LDD    9,S
  E1DD: ED 64           STD    4,S
  E1DF: 20 CE           BRA    $E1AF
  E1E1: EC 02           LDD    2,X
  E1E3: EE 84           LDU    ,X
  E1E5: 17 FE 28        LBSR   $E010                ; -> crt_b1_E010
  E1E8: 2B DF           BMI    $E1C9
  E1EA: 25 E4           BCS    $E1D0
  E1EC: A6 E4           LDA    ,S
  E1EE: A8 67           EORA   7,S
  E1F0: A7 67           STA    7,S
  E1F2: 32 67           LEAS   7,S
  E1F4: 20 B9           BRA    $E1AF
  E1F6: A6 E4           LDA    ,S
  E1F8: A8 67           EORA   7,S
  E1FA: A7 E4           STA    ,S
  E1FC: 20 CB           BRA    $E1C9

; -------------------------------------------------------------------------
; crt_b1_E1FE @ $E1FE: Bank 1 C/float runtime helper @ $E1FE
; -------------------------------------------------------------------------
crt_b1_E1FE:
  E1FE: 4F              CLRA
  E1FF: 5F              CLRB
  E200: ED E3           STD    ,--S
  E202: ED E3           STD    ,--S
  E204: A6 66           LDA    6,S
  E206: A8 6D           EORA   13,S
  E208: A7 6D           STA    13,S
  E20A: EC 6E           LDD    14,S
  E20C: E3 67           ADDD   7,S
  E20E: 28 06           BVC    $E216
  E210: 10 25 00 7F     LBCS   $E293
  E214: 20 78           BRA    $E28E
  E216: C3 00 01        ADDD   #$0001
  E219: 10 83 7F FF     CMPD   #$7FFF
  E21D: 27 6F           BEQ    $E28E
  E21F: ED 6E           STD    14,S
  E221: 30 E8 10        LEAX   16,S
  E224: 86 20           LDA    #$20
  E226: A7 66           STA    6,S
  E228: 4F              CLRA
  E229: A6 03           LDA    3,X
  E22B: 84 01           ANDA   #$01
  E22D: 27 0E           BEQ    $E23D
  E22F: EC 62           LDD    2,S
  E231: E3 6B           ADDD   11,S
  E233: ED 62           STD    2,S
  E235: EC E4           LDD    ,S
  E237: E9 6A           ADCB   10,S
  E239: A9 69           ADCA   9,S
  E23B: ED E4           STD    ,S
  E23D: 66 E4           ROR    ,S
  E23F: 66 61           ROR    1,S
  E241: 66 62           ROR    2,S
  E243: 66 63           ROR    3,S
  E245: 66 84           ROR    ,X
  E247: 66 01           ROR    1,X
  E249: 66 02           ROR    2,X
  E24B: 66 03           ROR    3,X
  E24D: 6A 66           DEC    6,S
  E24F: 26 D7           BNE    $E228
  E251: 6D E4           TST    ,S
  E253: 2B 1B           BMI    $E270
  E255: EC 6E           LDD    14,S
  E257: 83 00 01        SUBD   #$0001
  E25A: ED 6E           STD    14,S
  E25C: 29 35           BVS    $E293
  E25E: 68 03           ASL    3,X
  E260: 69 02           ROL    2,X
  E262: 69 01           ROL    1,X
  E264: 69 84           ROL    ,X
  E266: 69 63           ROL    3,S
  E268: 69 62           ROL    2,S
  E26A: 69 61           ROL    1,S
  E26C: 69 E4           ROL    ,S
  E26E: 2A E5           BPL    $E255
  E270: E6 84           LDB    ,X
  E272: 6D 01           TST    1,X
  E274: 26 08           BNE    $E27E
  E276: 6D 02           TST    2,X
  E278: 26 04           BNE    $E27E
  E27A: 6D 03           TST    3,X
  E27C: 27 02           BEQ    $E280
  E27E: CA 01           ORB    #$01
  E280: EE E4           LDU    ,S
  E282: EF 84           STU    ,X
  E284: EE 62           LDU    2,S
  E286: EF 02           STU    2,X
  E288: EE 64           LDU    4,S
  E28A: 32 6D           LEAS   13,S
  E28C: 6E C4           JMP    ,U
  E28E: CC 7F FF        LDD    #$7FFF
  E291: 20 03           BRA    $E296
  E293: CC 80 00        LDD    #$8000
  E296: ED 6E           STD    14,S
  E298: 4F              CLRA
  E299: 5F              CLRB
  E29A: ED E8 10        STD    16,S
  E29D: ED E8 12        STD    18,S
  E2A0: 20 E6           BRA    $E288

; -------------------------------------------------------------------------
; crt_b1_E2A2 @ $E2A2: Bank 1 C/float runtime helper @ $E2A2
; -------------------------------------------------------------------------
crt_b1_E2A2:
  E2A2: 1E 30           EXG    U,D
  E2A4: 88 80           EORA   #$80
  E2A6: 1E 30           EXG    U,D
  E2A8: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_E2A9 @ $E2A9: Bank 1 C/float runtime helper @ $E2A9
; -------------------------------------------------------------------------
crt_b1_E2A9:
  E2A9: 8D 15           BSR    $E2C0                ; -> crt_b1_E2C0
  E2AB: ED 02           STD    2,X
  E2AD: EF 84           STU    ,X
  E2AF: 39              RTS
  E2B0: 30 62           LEAX   2,S
  E2B2: 8D 0C           BSR    $E2C0                ; -> crt_b1_E2C0
  E2B4: 35 10           PULS   X
  E2B6: 32 64           LEAS   4,S
  E2B8: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_E2BA @ $E2BA: Bank 1 C/float runtime helper @ $E2BA
; -------------------------------------------------------------------------
crt_b1_E2BA:
  E2BA: 35 10           PULS   X
  E2BC: 8D 02           BSR    $E2C0                ; -> crt_b1_E2C0
  E2BE: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_E2C0 @ $E2C0: Bank 1 C/float runtime helper @ $E2C0
; -------------------------------------------------------------------------
crt_b1_E2C0:
  E2C0: E3 02           ADDD   2,X
  E2C2: 1E 03           EXG    D,U
  E2C4: E9 01           ADCB   1,X
  E2C6: A9 84           ADCA   ,X
  E2C8: 1E 03           EXG    D,U
  E2CA: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_E2CB @ $E2CB: Bank 1 C/float runtime helper @ $E2CB
; -------------------------------------------------------------------------
crt_b1_E2CB:
  E2CB: 30 62           LEAX   2,S
  E2CD: 8D 0C           BSR    $E2DB                ; -> crt_b1_E2DB
  E2CF: 35 10           PULS   X
  E2D1: 32 64           LEAS   4,S
  E2D3: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_E2D5 @ $E2D5: Bank 1 C/float runtime helper @ $E2D5
; -------------------------------------------------------------------------
crt_b1_E2D5:
  E2D5: 35 10           PULS   X
  E2D7: 8D 02           BSR    $E2DB                ; -> crt_b1_E2DB
  E2D9: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_E2DB @ $E2DB: Bank 1 C/float runtime helper @ $E2DB
; -------------------------------------------------------------------------
crt_b1_E2DB:
  E2DB: 34 46           PSHS   A,B,U
  E2DD: A3 02           SUBD   2,X
  E2DF: 34 01           PSHS   CC
  E2E1: 1F 30           TFR    U,D
  E2E3: E2 01           SBCB   1,X
  E2E5: 1F A9           TFR    CC,B
  E2E7: E4 E0           ANDB   ,S+
  E2E9: CA FB           ORB    #$FB
  E2EB: A2 84           SBCA   ,X
  E2ED: 34 01           PSHS   CC
  E2EF: E4 E0           ANDB   ,S+
  E2F1: 1F 9A           TFR    B,CC
  E2F3: 35 C6           PULS   A,B,U,PC
  E2F5: 34 10           PSHS   X
  E2F7: 34 06           PSHS   A,B
  E2F9: 34 40           PSHS   U
  E2FB: EC 02           LDD    2,X
  E2FD: EE 84           LDU    ,X
  E2FF: 30 E4           LEAX   ,S
  E301: 17 00 8C        LBSR   $E390                ; -> crt_b1_E390
  E304: 32 64           LEAS   4,S
  E306: 35 10           PULS   X
  E308: ED 02           STD    2,X
  E30A: EF 84           STU    ,X
  E30C: 39              RTS
  E30D: 34 10           PSHS   X
  E30F: 34 06           PSHS   A,B
  E311: 34 40           PSHS   U
  E313: EC 02           LDD    2,X
  E315: EE 84           LDU    ,X
  E317: 30 E4           LEAX   ,S
  E319: 17 00 8F        LBSR   $E3AB                ; -> crt_b1_E3AB
  E31C: 32 64           LEAS   4,S
  E31E: 35 10           PULS   X
  E320: ED 02           STD    2,X
  E322: EF 84           STU    ,X
  E324: 39              RTS
  E325: 34 10           PSHS   X
  E327: 34 06           PSHS   A,B
  E329: 34 40           PSHS   U
  E32B: EC 02           LDD    2,X
  E32D: EE 84           LDU    ,X
  E32F: 30 E4           LEAX   ,S
  E331: 17 00 BF        LBSR   $E3F3                ; -> crt_b1_E3F3
  E334: 32 64           LEAS   4,S
  E336: 35 10           PULS   X
  E338: ED 02           STD    2,X
  E33A: EF 84           STU    ,X
  E33C: 39              RTS
  E33D: 34 10           PSHS   X
  E33F: 34 06           PSHS   A,B
  E341: 34 40           PSHS   U
  E343: EC 02           LDD    2,X
  E345: EE 84           LDU    ,X
  E347: 30 E4           LEAX   ,S
  E349: 17 00 C1        LBSR   $E40D                ; -> crt_b1_E40D
  E34C: 32 64           LEAS   4,S
  E34E: 35 10           PULS   X
  E350: ED 02           STD    2,X
  E352: EF 84           STU    ,X
  E354: 39              RTS
  E355: 30 62           LEAX   2,S
  E357: 8D 37           BSR    $E390                ; -> crt_b1_E390
  E359: 20 04           BRA    $E35F

; -------------------------------------------------------------------------
; crt_b1_E35B @ $E35B: Bank 1 C/float runtime helper @ $E35B
; -------------------------------------------------------------------------
crt_b1_E35B:
  E35B: 30 62           LEAX   2,S
  E35D: 8D 4C           BSR    $E3AB                ; -> crt_b1_E3AB
  E35F: 35 10           PULS   X
  E361: 32 64           LEAS   4,S
  E363: 6E 84           JMP    ,X
  E365: 30 62           LEAX   2,S
  E367: 17 00 89        LBSR   $E3F3                ; -> crt_b1_E3F3
  E36A: 20 05           BRA    $E371
  E36C: 30 62           LEAX   2,S
  E36E: 17 00 9C        LBSR   $E40D                ; -> crt_b1_E40D
  E371: 35 10           PULS   X
  E373: 32 64           LEAS   4,S
  E375: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b1_E377 @ $E377: Bank 1 C/float runtime helper @ $E377
; -------------------------------------------------------------------------
crt_b1_E377:
  E377: 35 10           PULS   X
  E379: 8D 15           BSR    $E390                ; -> crt_b1_E390
  E37B: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_E37D @ $E37D: Bank 1 C/float runtime helper @ $E37D
; -------------------------------------------------------------------------
crt_b1_E37D:
  E37D: 35 10           PULS   X
  E37F: 8D 2A           BSR    $E3AB                ; -> crt_b1_E3AB
  E381: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_E383 @ $E383: Bank 1 C/float runtime helper @ $E383
; -------------------------------------------------------------------------
crt_b1_E383:
  E383: 35 10           PULS   X
  E385: 8D 6C           BSR    $E3F3                ; -> crt_b1_E3F3
  E387: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_E389 @ $E389: Bank 1 C/float runtime helper @ $E389
; -------------------------------------------------------------------------
crt_b1_E389:
  E389: 35 10           PULS   X
  E38B: 17 00 7F        LBSR   $E40D                ; -> crt_b1_E40D
  E38E: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b1_E390 @ $E390: Bank 1 C/float runtime helper @ $E390
; -------------------------------------------------------------------------
crt_b1_E390:
  E390: 34 10           PSHS   X
  E392: 1E 03           EXG    D,U
  E394: 34 46           PSHS   A,B,U
  E396: EE 02           LDU    2,X
  E398: AE 84           LDX    ,X
  E39A: 34 50           PSHS   X,U
  E39C: 32 7C           LEAS   -4,S
  E39E: 30 E4           LEAX   ,S
  E3A0: 17 00 96        LBSR   $E439                ; -> crt_b1_E439
  E3A3: 32 68           LEAS   8,S
  E3A5: 35 46           PULS   A,B,U
  E3A7: 1E 03           EXG    D,U
  E3A9: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b1_E3AB @ $E3AB: Bank 1 C/float runtime helper @ $E3AB
; -------------------------------------------------------------------------
crt_b1_E3AB:
  E3AB: 34 10           PSHS   X
  E3AD: 1E 03           EXG    D,U
  E3AF: 34 46           PSHS   A,B,U
  E3B1: A8 84           EORA   ,X
  E3B3: EE 02           LDU    2,X
  E3B5: AE 84           LDX    ,X
  E3B7: 34 50           PSHS   X,U
  E3B9: 32 7C           LEAS   -4,S
  E3BB: A7 E2           STA    ,-S
  E3BD: 30 69           LEAX   9,S
  E3BF: 8D 18           BSR    $E3D9                ; -> crt_b1_E3D9
  E3C1: 30 65           LEAX   5,S
  E3C3: 8D 14           BSR    $E3D9                ; -> crt_b1_E3D9
  E3C5: 30 61           LEAX   1,S
  E3C7: 8D 70           BSR    $E439                ; -> crt_b1_E439
  E3C9: A6 E0           LDA    ,S+
  E3CB: 2A 04           BPL    $E3D1
  E3CD: 30 68           LEAX   8,S
  E3CF: 8D 0C           BSR    $E3DD                ; -> crt_b1_E3DD
  E3D1: 32 68           LEAS   8,S
  E3D3: 35 46           PULS   A,B,U
  E3D5: 1E 03           EXG    D,U
  E3D7: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b1_E3D9 @ $E3D9: Bank 1 C/float runtime helper @ $E3D9
; -------------------------------------------------------------------------
crt_b1_E3D9:
  E3D9: 6D 84           TST    ,X
  E3DB: 2A 15           BPL    $E3F2

; -------------------------------------------------------------------------
; crt_b1_E3DD @ $E3DD: Bank 1 C/float runtime helper @ $E3DD
; -------------------------------------------------------------------------
crt_b1_E3DD:
  E3DD: EC 84           LDD    ,X
  E3DF: 43              COMA
  E3E0: 53              COMB
  E3E1: 1F 03           TFR    D,U
  E3E3: EC 02           LDD    2,X
  E3E5: 43              COMA
  E3E6: 53              COMB
  E3E7: C3 00 01        ADDD   #$0001
  E3EA: ED 02           STD    2,X
  E3EC: 24 02           BCC    $E3F0
  E3EE: 33 41           LEAU   1,U
  E3F0: EF 84           STU    ,X
  E3F2: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_E3F3 @ $E3F3: Bank 1 C/float runtime helper @ $E3F3
; -------------------------------------------------------------------------
crt_b1_E3F3:
  E3F3: 34 10           PSHS   X
  E3F5: 1E 03           EXG    D,U
  E3F7: 34 46           PSHS   A,B,U
  E3F9: EE 02           LDU    2,X
  E3FB: AE 84           LDX    ,X
  E3FD: 34 50           PSHS   X,U
  E3FF: 32 7C           LEAS   -4,S
  E401: 30 E4           LEAX   ,S
  E403: 8D 34           BSR    $E439                ; -> crt_b1_E439
  E405: 35 46           PULS   A,B,U
  E407: 1E 03           EXG    D,U
  E409: 32 68           LEAS   8,S
  E40B: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b1_E40D @ $E40D: Bank 1 C/float runtime helper @ $E40D
; -------------------------------------------------------------------------
crt_b1_E40D:
  E40D: 34 10           PSHS   X
  E40F: 1E 03           EXG    D,U
  E411: 34 46           PSHS   A,B,U
  E413: EE 02           LDU    2,X
  E415: AE 84           LDX    ,X
  E417: 34 50           PSHS   X,U
  E419: 32 7C           LEAS   -4,S
  E41B: A7 E2           STA    ,-S
  E41D: 30 69           LEAX   9,S
  E41F: 8D B8           BSR    $E3D9                ; -> crt_b1_E3D9
  E421: 30 65           LEAX   5,S
  E423: 8D B4           BSR    $E3D9                ; -> crt_b1_E3D9
  E425: 30 61           LEAX   1,S
  E427: 8D 10           BSR    $E439                ; -> crt_b1_E439
  E429: A6 E0           LDA    ,S+
  E42B: 2A 04           BPL    $E431
  E42D: 30 E4           LEAX   ,S
  E42F: 8D AC           BSR    $E3DD                ; -> crt_b1_E3DD
  E431: 35 46           PULS   A,B,U
  E433: 1E 03           EXG    D,U
  E435: 32 68           LEAS   8,S
  E437: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b1_E439 @ $E439: Bank 1 C/float runtime helper @ $E439
; -------------------------------------------------------------------------
crt_b1_E439:
  E439: 4F              CLRA
  E43A: 5F              CLRB
  E43B: ED 84           STD    ,X
  E43D: ED 02           STD    2,X
  E43F: 86 21           LDA    #$21
  E441: A7 E2           STA    ,-S
  E443: 6A E4           DEC    ,S
  E445: 27 26           BEQ    $E46D
  E447: 68 0B           ASL    11,X
  E449: 69 0A           ROL    10,X
  E44B: 69 09           ROL    9,X
  E44D: 69 08           ROL    8,X
  E44F: 69 03           ROL    3,X
  E451: 69 02           ROL    2,X
  E453: 69 01           ROL    1,X
  E455: 69 84           ROL    ,X
  E457: EC 02           LDD    2,X
  E459: A3 06           SUBD   6,X
  E45B: 1F 03           TFR    D,U
  E45D: EC 84           LDD    ,X
  E45F: E2 05           SBCB   5,X
  E461: A2 04           SBCA   4,X
  E463: 25 DE           BCS    $E443
  E465: EF 02           STU    2,X
  E467: ED 84           STD    ,X
  E469: 6C 0B           INC    11,X
  E46B: 20 D6           BRA    $E443
  E46D: 35 82           PULS   A,PC
  E46F: AE 62           LDX    2,S
  E471: 8D 7B           BSR    $E4EE
  E473: 34 01           PSHS   CC
  E475: AF 63           STX    3,S
  E477: 35 01           PULS   CC
  E479: 20 02           BRA    $E47D
  E47B: 1C F7           ANDCC  #$F7
  E47D: 1A 01           ORCC   #$01
  E47F: 34 01           PSHS   CC
  E481: 8E 00 00        LDX    #$0000
  E484: 35 01           PULS   CC
  E486: 20 14           BRA    $E49C
  E488: AE 62           LDX    2,S
  E48A: 8D 62           BSR    $E4EE
  E48C: 34 01           PSHS   CC
  E48E: AF 63           STX    3,S
  E490: 8E 7F FF        LDX    #$7FFF
  E493: 35 01           PULS   CC
  E495: 20 05           BRA    $E49C

; -------------------------------------------------------------------------
; crt_b1_E497 @ $E497: Bank 1 C/float runtime helper @ $E497
; -------------------------------------------------------------------------
crt_b1_E497:
  E497: 8E FF FF        LDX    #$FFFF
  E49A: 1C F6           ANDCC  #$F6
  E49C: 32 7D           LEAS   -3,S
  E49E: 34 01           PSHS   CC
  E4A0: ED 62           STD    2,S
  E4A2: 26 06           BNE    $E4AA
  E4A4: 35 01           PULS   CC
  E4A6: 1F 10           TFR    X,D
  E4A8: 20 3E           BRA    $E4E8
  E4AA: 86 01           LDA    #$01
  E4AC: A7 61           STA    1,S
  E4AE: 6D 62           TST    2,S
  E4B0: 2B 08           BMI    $E4BA
  E4B2: 68 63           ASL    3,S
  E4B4: 69 62           ROL    2,S
  E4B6: 6C 61           INC    1,S
  E4B8: 20 F4           BRA    $E4AE
  E4BA: EC 66           LDD    6,S
  E4BC: 6F 66           CLR    6,S
  E4BE: 6F 67           CLR    7,S
  E4C0: A3 62           SUBD   2,S
  E4C2: 24 06           BCC    $E4CA
  E4C4: E3 62           ADDD   2,S
  E4C6: 1C FE           ANDCC  #$FE
  E4C8: 20 02           BRA    $E4CC
  E4CA: 1A 01           ORCC   #$01
  E4CC: 69 67           ROL    7,S
  E4CE: 69 66           ROL    6,S
  E4D0: 64 62           LSR    2,S
  E4D2: 66 63           ROR    3,S
  E4D4: 6A 61           DEC    1,S
  E4D6: 26 E8           BNE    $E4C0
  E4D8: 35 01           PULS   CC
  E4DA: 25 06           BCS    $E4E2
  E4DC: 34 01           PSHS   CC
  E4DE: EC 66           LDD    6,S
  E4E0: 35 01           PULS   CC
  E4E2: 2A 04           BPL    $E4E8
  E4E4: 40              NEGA
  E4E5: 50              NEGB
  E4E6: 82 00           SBCA   #$00
  E4E8: AE 63           LDX    3,S
  E4EA: 32 67           LEAS   7,S
  E4EC: 6E 84           JMP    ,X
  E4EE: 34 40           PSHS   U
  E4F0: 1F 03           TFR    D,U
  E4F2: 34 10           PSHS   X
  E4F4: A8 E1           EORA   ,S++
  E4F6: 1C FE           ANDCC  #$FE
  E4F8: 34 01           PSHS   CC
  E4FA: 1F 10           TFR    X,D
  E4FC: 8D 08           BSR    $E506
  E4FE: 1F 01           TFR    D,X
  E500: 1F 30           TFR    U,D
  E502: 8D 02           BSR    $E506
  E504: 35 C1           PULS   CC,U,PC
  E506: 4D              TSTA
  E507: 2A 04           BPL    $E50D
  E509: 40              NEGA
  E50A: 50              NEGB
  E50B: 82 00           SBCA   #$00
  E50D: 39              RTS

; -------------------------------------------------------------------------
; doprnt_b1 @ $E50E: Core printf/sprintf formatter (_doprnt, 22-entry jump table at $E644)
; -------------------------------------------------------------------------
doprnt_b1:
  E50E: 34 06           PSHS   A,B
  E510: 32 E9 FE D8     LEAS   -296,S
  E514: 16 06 85        LBRA   $EB9C
  E517: E6 E8 11        LDB    17,S
  E51A: C1 25           CMPB   #$25
  E51C: 27 0D           BEQ    $E52B
  E51E: AE E9 01 28     LDX    296,S
  E522: E7 80           STB    ,X+
  E524: AF E9 01 28     STX    296,S
  E528: 16 06 71        LBRA   $EB9C
  E52B: EC E9 01 2C     LDD    300,S
  E52F: ED E8 1E        STD    30,S
  E532: EC E9 01 2E     LDD    302,S
  E536: ED E8 20        STD    32,S
  E539: 30 E8 24        LEAX   36,S
  E53C: AF E8 1A        STX    26,S
  E53F: CC 00 06        LDD    #$0006
  E542: ED E8 15        STD    21,S
  E545: 6F E8 18        CLR    24,S
  E548: C6 20           LDB    #$20
  E54A: E7 E8 19        STB    25,S
  E54D: 6F E8 17        CLR    23,S
  E550: E6 F9 01 2C     LDB    [300,S]
  E554: C1 2D           CMPB   #$2D
  E556: 26 0F           BNE    $E567
  E558: 6C E9 01 2D     INC    301,S
  E55C: 26 04           BNE    $E562
  E55E: 6C E9 01 2C     INC    300,S
  E562: C6 01           LDB    #$01
  E564: E7 E8 18        STB    24,S
  E567: E6 F9 01 2C     LDB    [300,S]
  E56B: C1 30           CMPB   #$30
  E56D: 26 0F           BNE    $E57E
  E56F: 6C E9 01 2D     INC    301,S
  E573: 26 04           BNE    $E579
  E575: 6C E9 01 2C     INC    300,S
  E579: C6 30           LDB    #$30
  E57B: E7 E8 19        STB    25,S
  E57E: E6 F9 01 2C     LDB    [300,S]
  E582: C1 2A           CMPB   #$2A
  E584: 26 19           BNE    $E59F
  E586: 6C E9 01 2D     INC    301,S
  E58A: 26 04           BNE    $E590
  E58C: 6C E9 01 2C     INC    300,S
  E590: AE E9 01 2E     LDX    302,S
  E594: EC 81           LDD    ,X++
  E596: AF E9 01 2E     STX    302,S
  E59A: ED E8 13        STD    19,S
  E59D: 20 0C           BRA    $E5AB
  E59F: 30 E9 01 2C     LEAX   300,S
  E5A3: 1F 10           TFR    X,D
  E5A5: BD DB DB        JSR    $DBDB                ; -> b1_sub_DBDB
  E5A8: ED E8 13        STD    19,S
  E5AB: E6 F9 01 2C     LDB    [300,S]
  E5AF: C1 2E           CMPB   #$2E
  E5B1: 26 50           BNE    $E603
  E5B3: C6 01           LDB    #$01
  E5B5: E7 E8 17        STB    23,S
  E5B8: 6C E9 01 2D     INC    301,S
  E5BC: 26 04           BNE    $E5C2
  E5BE: 6C E9 01 2C     INC    300,S
  E5C2: E6 F9 01 2C     LDB    [300,S]
  E5C6: C1 2A           CMPB   #$2A
  E5C8: 26 19           BNE    $E5E3
  E5CA: 6C E9 01 2D     INC    301,S
  E5CE: 26 04           BNE    $E5D4
  E5D0: 6C E9 01 2C     INC    300,S
  E5D4: AE E9 01 2E     LDX    302,S
  E5D8: EC 81           LDD    ,X++
  E5DA: AF E9 01 2E     STX    302,S
  E5DE: ED E8 15        STD    21,S
  E5E1: 20 20           BRA    $E603
  E5E3: E6 F9 01 2C     LDB    [300,S]
  E5E7: 4F              CLRA
  E5E8: 8E F0 EB        LDX    #$F0EB
  E5EB: E6 8B           LDB    D,X
  E5ED: C4 01           ANDB   #$01
  E5EF: 5D              TSTB
  E5F0: 27 0E           BEQ    $E600
  E5F2: 30 E9 01 2C     LEAX   300,S
  E5F6: 1F 10           TFR    X,D
  E5F8: BD DB DB        JSR    $DBDB                ; -> b1_sub_DBDB
  E5FB: ED E8 15        STD    21,S
  E5FE: 20 03           BRA    $E603
  E600: 6F E8 17        CLR    23,S
  E603: AE E9 01 2C     LDX    300,S
  E607: E6 80           LDB    ,X+
  E609: AF E9 01 2C     STX    300,S
  E60D: E7 E8 11        STB    17,S
  E610: 6F 64           CLR    4,S
  E612: 4F              CLRA
  E613: BD EC B6        JSR    $ECB6                ; -> crt_b1_ECB6
  E616: 10 83 00 6C     CMPD   #$006C
  E61A: 26 11           BNE    $E62D
  E61C: C6 01           LDB    #$01
  E61E: E7 64           STB    4,S
  E620: AE E9 01 2C     LDX    300,S
  E624: E6 80           LDB    ,X+
  E626: AF E9 01 2C     STX    300,S
  E62A: E7 E8 11        STB    17,S
  E62D: E6 E8 11        LDB    17,S
  E630: 4F              CLRA
  E631: BD EC B6        JSR    $ECB6                ; -> crt_b1_ECB6
  E634: C0 63           SUBB   #$63
  E636: C1 15           CMPB   #$15
  E638: 10 22 05 38     LBHI   $EB74
  E63C: 4F              CLRA
  E63D: 8E E6 44        LDX    #$E644
  E640: 58              ASLB
  E641: 49              ROLA
  E642: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $E644 (22 entries) ---
  E644: EA 2E           FDB    $EA2E                ; case 0 -> $EA2E
  E646: E9 26           FDB    $E926                ; case 1 -> $E926
  E648: E8 2E           FDB    $E82E                ; case 2 -> $E82E
  E64A: E7 32           FDB    $E732                ; case 3 -> $E732
  E64C: E6 70           FDB    $E670                ; case 4 -> $E670
  E64E: EB 74           FDB    $EB74                ; case 5 -> $EB74
  E650: EB 74           FDB    $EB74                ; case 6 -> $EB74
  E652: EB 74           FDB    $EB74                ; case 7 -> $EB74
  E654: EB 74           FDB    $EB74                ; case 8 -> $EB74
  E656: EB 74           FDB    $EB74                ; case 9 -> $EB74
  E658: EB 74           FDB    $EB74                ; case 10 -> $EB74
  E65A: EB 74           FDB    $EB74                ; case 11 -> $EB74
  E65C: E9 DC           FDB    $E9DC                ; case 12 -> $E9DC
  E65E: EB 74           FDB    $EB74                ; case 13 -> $EB74
  E660: EB 74           FDB    $EB74                ; case 14 -> $EB74
  E662: EB 74           FDB    $EB74                ; case 15 -> $EB74
  E664: EA 4C           FDB    $EA4C                ; case 16 -> $EA4C
  E666: EB 74           FDB    $EB74                ; case 17 -> $EB74
  E668: E9 80           FDB    $E980                ; case 18 -> $E980
  E66A: EB 74           FDB    $EB74                ; case 19 -> $EB74
  E66C: EB 74           FDB    $EB74                ; case 20 -> $EB74
  E66E: E9 AE           FDB    $E9AE                ; case 21 -> $E9AE
  E670: AE E9 01 2E     LDX    302,S
  E674: EC 02           LDD    2,X
  E676: EE 84           LDU    ,X
  E678: ED 67           STD    7,S
  E67A: EF 65           STU    5,S
  E67C: EC 67           LDD    7,S
  E67E: EE 65           LDU    5,S
  E680: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  E683: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  E687: 26 03           BNE    $E68C
  E689: 16 00 A6        LBRA   $E732
  E68C: 5F              CLRB
  E68D: 4F              CLRA
  E68E: ED 6D           STD    13,S
  E690: EC 67           LDD    7,S
  E692: EE 65           LDU    5,S
  E694: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  E697: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  E69B: 2C 06           BGE    $E6A3
  E69D: 6C 6E           INC    14,S
  E69F: 26 02           BNE    $E6A3
  E6A1: 6C 6D           INC    13,S
  E6A3: EC E8 15        LDD    21,S
  E6A6: 27 06           BEQ    $E6AE
  E6A8: 6C 6E           INC    14,S
  E6AA: 26 02           BNE    $E6AE
  E6AC: 6C 6D           INC    13,S
  E6AE: EC 6D           LDD    13,S
  E6B0: E3 E8 15        ADDD   21,S
  E6B3: ED 6D           STD    13,S
  E6B5: EC 67           LDD    7,S
  E6B7: EE 65           LDU    5,S
  E6B9: 17 05 90        LBSR   $EC4C                ; -> crt_b1_EC4C
  E6BC: BD EC D9        JSR    $ECD9                ; -> crt_b1_ECD9
  E6BF: BD E1 8D        JSR    $E18D                ; -> crt_b1_E18D
  E6C2: 3E 9A 20 9B     FCB    $3E,$9A,$20,$9B      ; inline literal: float=0.30103 (0x3E9A209B)
  E6C6: BD DC A8        JSR    $DCA8                ; -> crt_b1_DCA8
  E6C9: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  E6CD: BD E1 07        JSR    $E107                ; -> crt_b1_E107
  E6D0: ED E8 22        STD    34,S
  E6D3: 10 83 00 00     CMPD   #$0000
  E6D7: 2C 03           BGE    $E6DC
  E6D9: 16 01 52        LBRA   $E82E
  E6DC: EC E8 22        LDD    34,S
  E6DF: C3 FF FF        ADDD   #$FFFF
  E6E2: 10 83 00 09     CMPD   #$0009
  E6E6: 2F 09           BLE    $E6F1
  E6E8: CC 00 05        LDD    #$0005
  E6EB: ED E9 01 24     STD    292,S
  E6EF: 20 07           BRA    $E6F8
  E6F1: CC 00 04        LDD    #$0004
  E6F4: ED E9 01 24     STD    292,S
  E6F8: EC 6D           LDD    13,S
  E6FA: E3 E9 01 24     ADDD   292,S
  E6FE: ED 6F           STD    15,S
  E700: EC 67           LDD    7,S
  E702: EE 65           LDU    5,S
  E704: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  E707: 3F 80 00 00     FCB    $3F,$80,$00,$00      ; inline literal: float=1 (0x3F800000)
  E70B: 2C 13           BGE    $E720
  E70D: EC 67           LDD    7,S
  E70F: EE 65           LDU    5,S
  E711: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  E714: BF 80 00 00     FCB    $BF,$80,$00,$00      ; inline literal: float=-1 (0xBF800000)
  E718: 2F 06           BLE    $E720
  E71A: 6C 6E           INC    14,S
  E71C: 26 02           BNE    $E720
  E71E: 6C 6D           INC    13,S
  E720: EC 6D           LDD    13,S
  E722: E3 E8 22        ADDD   34,S
  E725: ED 6D           STD    13,S
  E727: EC 6D           LDD    13,S
  E729: 10 A3 6F        CMPD   15,S
  E72C: 10 2C 00 FE     LBGE   $E82E
  E730: 20 00           BRA    $E732
  E732: AE E9 01 2E     LDX    302,S
  E736: EE 81           LDU    ,X++
  E738: EC 81           LDD    ,X++
  E73A: AF E9 01 2E     STX    302,S
  E73E: ED 67           STD    7,S
  E740: EF 65           STU    5,S
  E742: 30 6B           LEAX   11,S
  E744: 34 10           PSHS   X
  E746: 30 6B           LEAX   11,S
  E748: 34 10           PSHS   X
  E74A: EC E8 19        LDD    25,S
  E74D: 34 06           PSHS   A,B
  E74F: EC 6D           LDD    13,S
  E751: EE 6B           LDU    11,S
  E753: BD D8 83        JSR    $D883                ; -> b1_sub_D883
  E756: 32 66           LEAS   6,S
  E758: ED E8 1C        STD    28,S
  E75B: 30 E8 24        LEAX   36,S
  E75E: AF E8 1A        STX    26,S
  E761: E6 F8 1C        LDB    [28,S]
  E764: 4F              CLRA
  E765: 8E F0 EB        LDX    #$F0EB
  E768: E6 8B           LDB    D,X
  E76A: C4 06           ANDB   #$06
  E76C: 5D              TSTB
  E76D: 27 03           BEQ    $E772
  E76F: 16 03 22        LBRA   $EA94
  E772: EC 6B           LDD    11,S
  E774: 27 0A           BEQ    $E780
  E776: C6 2D           LDB    #$2D
  E778: AE E8 1A        LDX    26,S
  E77B: E7 80           STB    ,X+
  E77D: AF E8 1A        STX    26,S
  E780: EC 69           LDD    9,S
  E782: 10 83 00 00     CMPD   #$0000
  E786: 2E 34           BGT    $E7BC
  E788: C6 30           LDB    #$30
  E78A: AE E8 1A        LDX    26,S
  E78D: E7 80           STB    ,X+
  E78F: AF E8 1A        STX    26,S
  E792: 20 30           BRA    $E7C4
  E794: E6 F8 1C        LDB    [28,S]
  E797: 26 0C           BNE    $E7A5
  E799: C6 30           LDB    #$30
  E79B: AE E8 1A        LDX    26,S
  E79E: E7 80           STB    ,X+
  E7A0: AF E8 1A        STX    26,S
  E7A3: 20 10           BRA    $E7B5
  E7A5: AE E8 1C        LDX    28,S
  E7A8: E6 80           LDB    ,X+
  E7AA: AF E8 1C        STX    28,S
  E7AD: AE E8 1A        LDX    26,S
  E7B0: E7 80           STB    ,X+
  E7B2: AF E8 1A        STX    26,S
  E7B5: EC 69           LDD    9,S
  E7B7: 83 00 01        SUBD   #$0001
  E7BA: ED 69           STD    9,S
  E7BC: EC 69           LDD    9,S
  E7BE: 10 83 00 00     CMPD   #$0000
  E7C2: 2E D0           BGT    $E794
  E7C4: EC E8 15        LDD    21,S
  E7C7: 27 25           BEQ    $E7EE
  E7C9: C6 2E           LDB    #$2E
  E7CB: AE E8 1A        LDX    26,S
  E7CE: E7 80           STB    ,X+
  E7D0: AF E8 1A        STX    26,S
  E7D3: 20 19           BRA    $E7EE
  E7D5: C6 30           LDB    #$30
  E7D7: AE E8 1A        LDX    26,S
  E7DA: E7 80           STB    ,X+
  E7DC: AF E8 1A        STX    26,S
  E7DF: 6C 6A           INC    10,S
  E7E1: 26 02           BNE    $E7E5
  E7E3: 6C 69           INC    9,S
  E7E5: EC E8 15        LDD    21,S
  E7E8: 83 00 01        SUBD   #$0001
  E7EB: ED E8 15        STD    21,S
  E7EE: EC 69           LDD    9,S
  E7F0: 10 83 00 00     CMPD   #$0000
  E7F4: 2C 1B           BGE    $E811
  E7F6: EC E8 15        LDD    21,S
  E7F9: 10 83 00 00     CMPD   #$0000
  E7FD: 2E D6           BGT    $E7D5
  E7FF: 20 10           BRA    $E811
  E801: AE E8 1C        LDX    28,S
  E804: E6 80           LDB    ,X+
  E806: AF E8 1C        STX    28,S
  E809: AE E8 1A        LDX    26,S
  E80C: E7 80           STB    ,X+
  E80E: AF E8 1A        STX    26,S
  E811: E6 F8 1C        LDB    [28,S]
  E814: 26 EB           BNE    $E801
  E816: 6F F8 1A        CLR    [26,S]
  E819: 30 E8 24        LEAX   36,S
  E81C: 1F 10           TFR    X,D
  E81E: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  E821: 34 06           PSHS   A,B
  E823: EC E8 15        LDD    21,S
  E826: A3 E1           SUBD   ,S++
  E828: ED E8 13        STD    19,S
  E82B: 16 02 B7        LBRA   $EAE5
  E82E: AE E9 01 2E     LDX    302,S
  E832: EE 81           LDU    ,X++
  E834: EC 81           LDD    ,X++
  E836: AF E9 01 2E     STX    302,S
  E83A: ED 67           STD    7,S
  E83C: EF 65           STU    5,S
  E83E: 30 6B           LEAX   11,S
  E840: 34 10           PSHS   X
  E842: 30 6B           LEAX   11,S
  E844: 34 10           PSHS   X
  E846: EC E8 19        LDD    25,S
  E849: C3 00 01        ADDD   #$0001
  E84C: 34 06           PSHS   A,B
  E84E: EC 6D           LDD    13,S
  E850: EE 6B           LDU    11,S
  E852: BD D8 63        JSR    $D863                ; -> b1_sub_D863
  E855: 32 66           LEAS   6,S
  E857: ED E8 1C        STD    28,S
  E85A: 30 E8 24        LEAX   36,S
  E85D: AF E8 1A        STX    26,S
  E860: E6 F8 1C        LDB    [28,S]
  E863: 4F              CLRA
  E864: 8E F0 EB        LDX    #$F0EB
  E867: E6 8B           LDB    D,X
  E869: C4 06           ANDB   #$06
  E86B: 5D              TSTB
  E86C: 27 03           BEQ    $E871
  E86E: 16 02 23        LBRA   $EA94
  E871: EC 6B           LDD    11,S
  E873: 27 0A           BEQ    $E87F
  E875: C6 2D           LDB    #$2D
  E877: AE E8 1A        LDX    26,S
  E87A: E7 80           STB    ,X+
  E87C: AF E8 1A        STX    26,S
  E87F: AE E8 1C        LDX    28,S
  E882: E6 80           LDB    ,X+
  E884: AF E8 1C        STX    28,S
  E887: AE E8 1A        LDX    26,S
  E88A: E7 80           STB    ,X+
  E88C: AF E8 1A        STX    26,S
  E88F: EC E8 15        LDD    21,S
  E892: 27 1C           BEQ    $E8B0
  E894: C6 2E           LDB    #$2E
  E896: AE E8 1A        LDX    26,S
  E899: E7 80           STB    ,X+
  E89B: AF E8 1A        STX    26,S
  E89E: 20 10           BRA    $E8B0
  E8A0: AE E8 1C        LDX    28,S
  E8A3: E6 80           LDB    ,X+
  E8A5: AF E8 1C        STX    28,S
  E8A8: AE E8 1A        LDX    26,S
  E8AB: E7 80           STB    ,X+
  E8AD: AF E8 1A        STX    26,S
  E8B0: E6 F8 1C        LDB    [28,S]
  E8B3: 26 EB           BNE    $E8A0
  E8B5: C6 65           LDB    #$65
  E8B7: AE E8 1A        LDX    26,S
  E8BA: E7 80           STB    ,X+
  E8BC: AF E8 1A        STX    26,S
  E8BF: EC 67           LDD    7,S
  E8C1: EE 65           LDU    5,S
  E8C3: BD DE 5F        JSR    $DE5F                ; -> crt_b1_DE5F
  E8C6: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  E8CA: 27 07           BEQ    $E8D3
  E8CC: EC 69           LDD    9,S
  E8CE: 83 00 01        SUBD   #$0001
  E8D1: ED 69           STD    9,S
  E8D3: EC 69           LDD    9,S
  E8D5: 10 83 00 00     CMPD   #$0000
  E8D9: 2C 14           BGE    $E8EF
  E8DB: C6 2D           LDB    #$2D
  E8DD: AE E8 1A        LDX    26,S
  E8E0: E7 80           STB    ,X+
  E8E2: AF E8 1A        STX    26,S
  E8E5: EC 69           LDD    9,S
  E8E7: 40              NEGA
  E8E8: 50              NEGB
  E8E9: 82 00           SBCA   #$00
  E8EB: ED 69           STD    9,S
  E8ED: 20 0A           BRA    $E8F9
  E8EF: C6 2B           LDB    #$2B
  E8F1: AE E8 1A        LDX    26,S
  E8F4: E7 80           STB    ,X+
  E8F6: AF E8 1A        STX    26,S
  E8F9: CC 00 0A        LDD    #$000A
  E8FC: 34 06           PSHS   A,B
  E8FE: EC 6B           LDD    11,S
  E900: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  E903: 34 06           PSHS   A,B
  E905: 34 40           PSHS   U
  E907: 30 E8 20        LEAX   32,S
  E90A: 1F 10           TFR    X,D
  E90C: 17 02 A8        LBSR   $EBB7                ; -> crt_b1_EBB7
  E90F: 32 66           LEAS   6,S
  E911: 30 E8 24        LEAX   36,S
  E914: 1F 10           TFR    X,D
  E916: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  E919: 34 06           PSHS   A,B
  E91B: EC E8 15        LDD    21,S
  E91E: A3 E1           SUBD   ,S++
  E920: ED E8 13        STD    19,S
  E923: 16 01 BF        LBRA   $EAE5
  E926: E6 64           LDB    4,S
  E928: 27 12           BEQ    $E93C
  E92A: AE E9 01 2E     LDX    302,S
  E92E: EE 81           LDU    ,X++
  E930: EC 81           LDD    ,X++
  E932: AF E9 01 2E     STX    302,S
  E936: ED 62           STD    2,S
  E938: EF E4           STU    ,S
  E93A: 20 11           BRA    $E94D
  E93C: AE E9 01 2E     LDX    302,S
  E940: EC 81           LDD    ,X++
  E942: AF E9 01 2E     STX    302,S
  E946: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  E949: ED 62           STD    2,S
  E94B: EF E4           STU    ,S
  E94D: EC 62           LDD    2,S
  E94F: EE E4           LDU    ,S
  E951: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  E954: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  E958: 2C 1E           BGE    $E978
  E95A: C6 2D           LDB    #$2D
  E95C: AE E8 1A        LDX    26,S
  E95F: E7 80           STB    ,X+
  E961: AF E8 1A        STX    26,S
  E964: EC 62           LDD    2,S
  E966: EE E4           LDU    ,S
  E968: BD ED 68        JSR    $ED68                ; -> crt_b1_ED68
  E96B: ED 62           STD    2,S
  E96D: EF E4           STU    ,S
  E96F: EC E8 13        LDD    19,S
  E972: 83 00 01        SUBD   #$0001
  E975: ED E8 13        STD    19,S
  E978: C6 0A           LDB    #$0A
  E97A: E7 E8 12        STB    18,S
  E97D: 16 00 88        LBRA   $EA08
  E980: E6 64           LDB    4,S
  E982: 27 12           BEQ    $E996
  E984: AE E9 01 2E     LDX    302,S
  E988: EE 81           LDU    ,X++
  E98A: EC 81           LDD    ,X++
  E98C: AF E9 01 2E     STX    302,S
  E990: ED 62           STD    2,S
  E992: EF E4           STU    ,S
  E994: 20 11           BRA    $E9A7
  E996: AE E9 01 2E     LDX    302,S
  E99A: EC 81           LDD    ,X++
  E99C: AF E9 01 2E     STX    302,S
  E9A0: CE 00 00        LDU    #$0000
  E9A3: ED 62           STD    2,S
  E9A5: EF E4           STU    ,S
  E9A7: C6 0A           LDB    #$0A
  E9A9: E7 E8 12        STB    18,S
  E9AC: 20 5A           BRA    $EA08
  E9AE: E6 64           LDB    4,S
  E9B0: 27 12           BEQ    $E9C4
  E9B2: AE E9 01 2E     LDX    302,S
  E9B6: EE 81           LDU    ,X++
  E9B8: EC 81           LDD    ,X++
  E9BA: AF E9 01 2E     STX    302,S
  E9BE: ED 62           STD    2,S
  E9C0: EF E4           STU    ,S
  E9C2: 20 11           BRA    $E9D5
  E9C4: AE E9 01 2E     LDX    302,S
  E9C8: EC 81           LDD    ,X++
  E9CA: AF E9 01 2E     STX    302,S
  E9CE: CE 00 00        LDU    #$0000
  E9D1: ED 62           STD    2,S
  E9D3: EF E4           STU    ,S
  E9D5: C6 10           LDB    #$10
  E9D7: E7 E8 12        STB    18,S
  E9DA: 20 2C           BRA    $EA08
  E9DC: E6 64           LDB    4,S
  E9DE: 27 12           BEQ    $E9F2
  E9E0: AE E9 01 2E     LDX    302,S
  E9E4: EE 81           LDU    ,X++
  E9E6: EC 81           LDD    ,X++
  E9E8: AF E9 01 2E     STX    302,S
  E9EC: ED 62           STD    2,S
  E9EE: EF E4           STU    ,S
  E9F0: 20 11           BRA    $EA03
  E9F2: AE E9 01 2E     LDX    302,S
  E9F6: EC 81           LDD    ,X++
  E9F8: AF E9 01 2E     STX    302,S
  E9FC: CE 00 00        LDU    #$0000
  E9FF: ED 62           STD    2,S
  EA01: EF E4           STU    ,S
  EA03: C6 08           LDB    #$08
  EA05: E7 E8 12        STB    18,S
  EA08: E6 E8 12        LDB    18,S
  EA0B: 4F              CLRA
  EA0C: 34 06           PSHS   A,B
  EA0E: EC 64           LDD    4,S
  EA10: EE 62           LDU    2,S
  EA12: 34 06           PSHS   A,B
  EA14: 34 40           PSHS   U
  EA16: 30 E8 20        LEAX   32,S
  EA19: 1F 10           TFR    X,D
  EA1B: 17 01 99        LBSR   $EBB7                ; -> crt_b1_EBB7
  EA1E: 32 66           LEAS   6,S
  EA20: 4F              CLRA
  EA21: 34 06           PSHS   A,B
  EA23: EC E8 15        LDD    21,S
  EA26: A3 E1           SUBD   ,S++
  EA28: ED E8 13        STD    19,S
  EA2B: 16 00 B7        LBRA   $EAE5
  EA2E: AE E9 01 2E     LDX    302,S
  EA32: EC 81           LDD    ,X++
  EA34: AF E9 01 2E     STX    302,S
  EA38: AE E8 1A        LDX    26,S
  EA3B: E7 80           STB    ,X+
  EA3D: AF E8 1A        STX    26,S
  EA40: EC E8 13        LDD    19,S
  EA43: 83 00 01        SUBD   #$0001
  EA46: ED E8 13        STD    19,S
  EA49: 16 00 99        LBRA   $EAE5
  EA4C: E6 E8 17        LDB    23,S
  EA4F: 26 06           BNE    $EA57
  EA51: CC 01 00        LDD    #$0100
  EA54: ED E8 15        STD    21,S
  EA57: AE E9 01 2E     LDX    302,S
  EA5B: EC 81           LDD    ,X++
  EA5D: AF E9 01 2E     STX    302,S
  EA61: ED E8 1C        STD    28,S
  EA64: 20 22           BRA    $EA88
  EA66: AE E8 1C        LDX    28,S
  EA69: E6 80           LDB    ,X+
  EA6B: AF E8 1C        STX    28,S
  EA6E: AE E8 1A        LDX    26,S
  EA71: E7 80           STB    ,X+
  EA73: AF E8 1A        STX    26,S
  EA76: EC E8 15        LDD    21,S
  EA79: 83 00 01        SUBD   #$0001
  EA7C: ED E8 15        STD    21,S
  EA7F: EC E8 13        LDD    19,S
  EA82: 83 00 01        SUBD   #$0001
  EA85: ED E8 13        STD    19,S
  EA88: E6 F8 1C        LDB    [28,S]
  EA8B: 27 58           BEQ    $EAE5
  EA8D: EC E8 15        LDD    21,S
  EA90: 26 D4           BNE    $EA66
  EA92: 20 51           BRA    $EAE5
  EA94: EC 6B           LDD    11,S
  EA96: 27 09           BEQ    $EAA1
  EA98: CC 00 2D        LDD    #$002D
  EA9B: ED E9 01 26     STD    294,S
  EA9F: 20 07           BRA    $EAA8
  EAA1: CC 00 2B        LDD    #$002B
  EAA4: ED E9 01 26     STD    294,S
  EAA8: E6 E9 01 27     LDB    295,S
  EAAC: AE E8 1A        LDX    26,S
  EAAF: E7 80           STB    ,X+
  EAB1: AF E8 1A        STX    26,S
  EAB4: 20 10           BRA    $EAC6
  EAB6: AE E8 1C        LDX    28,S
  EAB9: E6 80           LDB    ,X+
  EABB: AF E8 1C        STX    28,S
  EABE: AE E8 1A        LDX    26,S
  EAC1: E7 80           STB    ,X+
  EAC3: AF E8 1A        STX    26,S
  EAC6: E6 F8 1C        LDB    [28,S]
  EAC9: 26 EB           BNE    $EAB6
  EACB: 6F F8 1A        CLR    [26,S]
  EACE: 30 E8 24        LEAX   36,S
  EAD1: 1F 10           TFR    X,D
  EAD3: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  EAD6: 34 06           PSHS   A,B
  EAD8: EC E8 15        LDD    21,S
  EADB: A3 E1           SUBD   ,S++
  EADD: ED E8 13        STD    19,S
  EAE0: C6 20           LDB    #$20
  EAE2: E7 E8 19        STB    25,S
  EAE5: 6F F8 1A        CLR    [26,S]
  EAE8: 30 E8 24        LEAX   36,S
  EAEB: AF E8 1A        STX    26,S
  EAEE: E6 E8 18        LDB    24,S
  EAF1: 26 4A           BNE    $EB3D
  EAF3: E6 E8 19        LDB    25,S
  EAF6: C1 30           CMPB   #$30
  EAF8: 26 25           BNE    $EB1F
  EAFA: E6 F8 1A        LDB    [26,S]
  EAFD: C1 2D           CMPB   #$2D
  EAFF: 26 1E           BNE    $EB1F
  EB01: E6 80           LDB    ,X+
  EB03: AF E8 1A        STX    26,S
  EB06: AE E9 01 28     LDX    296,S
  EB0A: E7 80           STB    ,X+
  EB0C: AF E9 01 28     STX    296,S
  EB10: 20 0D           BRA    $EB1F
  EB12: E6 E8 19        LDB    25,S
  EB15: AE E9 01 28     LDX    296,S
  EB19: E7 80           STB    ,X+
  EB1B: AF E9 01 28     STX    296,S
  EB1F: EC E8 13        LDD    19,S
  EB22: 83 00 01        SUBD   #$0001
  EB25: ED E8 13        STD    19,S
  EB28: C3 00 01        ADDD   #$0001
  EB2B: 10 83 00 00     CMPD   #$0000
  EB2F: 2E E1           BGT    $EB12
  EB31: 20 0A           BRA    $EB3D
  EB33: 6C E9 01 29     INC    297,S
  EB37: 26 04           BNE    $EB3D
  EB39: 6C E9 01 28     INC    296,S
  EB3D: AE E8 1A        LDX    26,S
  EB40: E6 80           LDB    ,X+
  EB42: AF E8 1A        STX    26,S
  EB45: E7 F9 01 28     STB    [296,S]
  EB49: 5D              TSTB
  EB4A: 26 E7           BNE    $EB33
  EB4C: E6 E8 18        LDB    24,S
  EB4F: 27 4B           BEQ    $EB9C
  EB51: 20 0D           BRA    $EB60
  EB53: E6 E8 19        LDB    25,S
  EB56: AE E9 01 28     LDX    296,S
  EB5A: E7 80           STB    ,X+
  EB5C: AF E9 01 28     STX    296,S
  EB60: EC E8 13        LDD    19,S
  EB63: 83 00 01        SUBD   #$0001
  EB66: ED E8 13        STD    19,S
  EB69: C3 00 01        ADDD   #$0001
  EB6C: 10 83 00 00     CMPD   #$0000
  EB70: 2E E1           BGT    $EB53
  EB72: 20 28           BRA    $EB9C
  EB74: EC E8 1E        LDD    30,S
  EB77: ED E9 01 2C     STD    300,S
  EB7B: EC E8 20        LDD    32,S
  EB7E: ED E9 01 2E     STD    302,S
  EB82: E6 F9 01 2C     LDB    [300,S]
  EB86: 27 14           BEQ    $EB9C
  EB88: AE E9 01 2C     LDX    300,S
  EB8C: E6 80           LDB    ,X+
  EB8E: AF E9 01 2C     STX    300,S
  EB92: AE E9 01 28     LDX    296,S
  EB96: E7 80           STB    ,X+
  EB98: AF E9 01 28     STX    296,S
  EB9C: AE E9 01 2C     LDX    300,S
  EBA0: E6 80           LDB    ,X+
  EBA2: AF E9 01 2C     STX    300,S
  EBA6: E7 E8 11        STB    17,S
  EBA9: 5D              TSTB
  EBAA: 10 26 F9 69     LBNE   $E517
  EBAE: 6F F9 01 28     CLR    [296,S]
  EBB2: 32 E9 01 2A     LEAS   298,S
  EBB6: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_EBB7 @ $EBB7: Bank 1 C/float runtime helper @ $EBB7
; -------------------------------------------------------------------------
crt_b1_EBB7:
  EBB7: 34 06           PSHS   A,B
  EBB9: 32 7B           LEAS   -5,S
  EBBB: EC F8 05        LDD    [5,S]
  EBBE: ED E4           STD    ,S
  EBC0: EC 6D           LDD    13,S
  EBC2: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  EBC5: 34 06           PSHS   A,B
  EBC7: 34 40           PSHS   U
  EBC9: EC 6F           LDD    15,S
  EBCB: EE 6D           LDU    13,S
  EBCD: BD ED A8        JSR    $EDA8                ; -> crt_b1_EDA8
  EBD0: 32 64           LEAS   4,S
  EBD2: E7 62           STB    2,S
  EBD4: C1 0A           CMPB   #$0A
  EBD6: 24 06           BCC    $EBDE
  EBD8: CB 30           ADDB   #$30
  EBDA: E7 63           STB    3,S
  EBDC: 20 06           BRA    $EBE4
  EBDE: E6 62           LDB    2,S
  EBE0: CB 37           ADDB   #$37
  EBE2: E7 63           STB    3,S
  EBE4: E6 63           LDB    3,S
  EBE6: AE F8 05        LDX    [5,S]
  EBE9: E7 80           STB    ,X+
  EBEB: AF F8 05        STX    [5,S]
  EBEE: 20 2E           BRA    $EC1E
  EBF0: EC 6D           LDD    13,S
  EBF2: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  EBF5: 34 06           PSHS   A,B
  EBF7: 34 40           PSHS   U
  EBF9: EC 6F           LDD    15,S
  EBFB: EE 6D           LDU    13,S
  EBFD: BD ED A8        JSR    $EDA8                ; -> crt_b1_EDA8
  EC00: 32 64           LEAS   4,S
  EC02: E7 62           STB    2,S
  EC04: C1 0A           CMPB   #$0A
  EC06: 24 06           BCC    $EC0E
  EC08: CB 30           ADDB   #$30
  EC0A: E7 64           STB    4,S
  EC0C: 20 06           BRA    $EC14
  EC0E: E6 62           LDB    2,S
  EC10: CB 37           ADDB   #$37
  EC12: E7 64           STB    4,S
  EC14: E6 64           LDB    4,S
  EC16: AE F8 05        LDX    [5,S]
  EC19: E7 80           STB    ,X+
  EC1B: AF F8 05        STX    [5,S]
  EC1E: EC 6D           LDD    13,S
  EC20: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  EC23: 34 06           PSHS   A,B
  EC25: 34 40           PSHS   U
  EC27: EC 6F           LDD    15,S
  EC29: EE 6D           LDU    13,S
  EC2B: BD ED 90        JSR    $ED90                ; -> crt_b1_ED90
  EC2E: 32 64           LEAS   4,S
  EC30: ED 6B           STD    11,S
  EC32: EF 69           STU    9,S
  EC34: BD ED 78        JSR    $ED78                ; -> crt_b1_ED78
  EC37: 26 B7           BNE    $EBF0
  EC39: AE F8 05        LDX    [5,S]
  EC3C: 6F 84           CLR    ,X
  EC3E: EC E4           LDD    ,S
  EC40: BD EC 67        JSR    $EC67                ; -> crt_b1_EC67
  EC43: EC F8 05        LDD    [5,S]
  EC46: A3 E4           SUBD   ,S
  EC48: 4F              CLRA
  EC49: 32 67           LEAS   7,S
  EC4B: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_EC4C @ $EC4C: Bank 1 C/float runtime helper @ $EC4C
; -------------------------------------------------------------------------
crt_b1_EC4C:
  EC4C: 34 06           PSHS   A,B
  EC4E: 34 40           PSHS   U
  EC50: 32 7C           LEAS   -4,S
  EC52: EC 66           LDD    6,S
  EC54: EE 64           LDU    4,S
  EC56: ED 62           STD    2,S
  EC58: EF E4           STU    ,S
  EC5A: 68 61           ASL    1,S
  EC5C: 69 E4           ROL    ,S
  EC5E: E6 E4           LDB    ,S
  EC60: 4F              CLRA
  EC61: C3 FF 81        ADDD   #$FF81
  EC64: 32 68           LEAS   8,S
  EC66: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_EC67 @ $EC67: Bank 1 C/float runtime helper @ $EC67
; -------------------------------------------------------------------------
crt_b1_EC67:
  EC67: 34 06           PSHS   A,B
  EC69: 32 7B           LEAS   -5,S
  EC6B: EC 65           LDD    5,S
  EC6D: ED E4           STD    ,S
  EC6F: BD EC 9B        JSR    $EC9B                ; -> crt_b1_EC9B
  EC72: 34 06           PSHS   A,B
  EC74: EC 62           LDD    2,S
  EC76: E3 E1           ADDD   ,S++
  EC78: ED 62           STD    2,S
  EC7A: 20 15           BRA    $EC91
  EC7C: E6 F4           LDB    [,S]
  EC7E: E7 64           STB    4,S
  EC80: AE 62           LDX    2,S
  EC82: E6 82           LDB    ,-X
  EC84: AF 62           STX    2,S
  EC86: AE E4           LDX    ,S
  EC88: E7 80           STB    ,X+
  EC8A: AF E4           STX    ,S
  EC8C: E6 64           LDB    4,S
  EC8E: E7 F8 02        STB    [2,S]
  EC91: EC 62           LDD    2,S
  EC93: 10 A3 E4        CMPD   ,S
  EC96: 22 E4           BHI    $EC7C
  EC98: 32 67           LEAS   7,S
  EC9A: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_EC9B @ $EC9B: Bank 1 C/float runtime helper @ $EC9B
; -------------------------------------------------------------------------
crt_b1_EC9B:
  EC9B: 34 06           PSHS   A,B
  EC9D: 32 7E           LEAS   -2,S
  EC9F: EC 62           LDD    2,S
  ECA1: ED E4           STD    ,S
  ECA3: 20 06           BRA    $ECAB
  ECA5: 6C 61           INC    1,S
  ECA7: 26 02           BNE    $ECAB
  ECA9: 6C E4           INC    ,S
  ECAB: E6 F4           LDB    [,S]
  ECAD: 26 F6           BNE    $ECA5
  ECAF: EC E4           LDD    ,S
  ECB1: A3 62           SUBD   2,S
  ECB3: 32 64           LEAS   4,S
  ECB5: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_ECB6 @ $ECB6: Bank 1 C/float runtime helper @ $ECB6
; -------------------------------------------------------------------------
crt_b1_ECB6:
  ECB6: 34 06           PSHS   A,B
  ECB8: 32 7E           LEAS   -2,S
  ECBA: EC 62           LDD    2,S
  ECBC: 8E F0 EB        LDX    #$F0EB
  ECBF: E6 8B           LDB    D,X
  ECC1: C4 02           ANDB   #$02
  ECC3: 5D              TSTB
  ECC4: 27 09           BEQ    $ECCF
  ECC6: EC 62           LDD    2,S
  ECC8: C3 00 20        ADDD   #$0020
  ECCB: ED E4           STD    ,S
  ECCD: 20 04           BRA    $ECD3
  ECCF: EC 62           LDD    2,S
  ECD1: ED E4           STD    ,S
  ECD3: EC E4           LDD    ,S
  ECD5: 32 64           LEAS   4,S
  ECD7: 39              RTS
  ECD8: 1D              SEX

; -------------------------------------------------------------------------
; crt_b1_ECD9 @ $ECD9: Bank 1 C/float runtime helper @ $ECD9
; -------------------------------------------------------------------------
crt_b1_ECD9:
  ECD9: 4D              TSTA
  ECDA: 2A 0E           BPL    $ECEA
  ECDC: 40              NEGA
  ECDD: 50              NEGB
  ECDE: 82 00           SBCA   #$00
  ECE0: 8D 08           BSR    $ECEA                ; -> crt_b1_ECEA
  ECE2: 1E 03           EXG    D,U
  ECE4: 8A 80           ORA    #$80
  ECE6: 1E 03           EXG    D,U
  ECE8: 39              RTS
  ECE9: 4F              CLRA

; -------------------------------------------------------------------------
; crt_b1_ECEA @ $ECEA: Bank 1 C/float runtime helper @ $ECEA
; -------------------------------------------------------------------------
crt_b1_ECEA:
  ECEA: ED 7E           STD    -2,S
  ECEC: 27 1D           BEQ    $ED0B
  ECEE: 6F E2           CLR    ,-S
  ECF0: 4D              TSTA
  ECF1: 2B 06           BMI    $ECF9
  ECF3: 58              ASLB
  ECF4: 49              ROLA
  ECF5: 6C E4           INC    ,S
  ECF7: 20 F7           BRA    $ECF0
  ECF9: 34 04           PSHS   B
  ECFB: 48              ASLA
  ECFC: C6 8E           LDB    #$8E
  ECFE: E0 61           SUBB   1,S
  ED00: 6F 61           CLR    1,S
  ED02: 35 40           PULS   U
  ED04: 1E 89           EXG    A,B
  ED06: 44              LSRA
  ED07: 56              RORB
  ED08: 1E 03           EXG    D,U
  ED0A: 39              RTS
  ED0B: CE 00 00        LDU    #$0000
  ED0E: 4F              CLRA
  ED0F: 5F              CLRB
  ED10: 39              RTS
  ED11: 34 10           PSHS   X
  ED13: 26 04           BNE    $ED19
  ED15: ED 7E           STD    -2,S
  ED17: 27 4D           BEQ    $ED66
  ED19: 32 79           LEAS   -7,S
  ED1B: 6F E4           CLR    ,S
  ED1D: 20 26           BRA    $ED45

; -------------------------------------------------------------------------
; crt_b1_ED1F @ $ED1F: Bank 1 C/float runtime helper @ $ED1F
; -------------------------------------------------------------------------
crt_b1_ED1F:
  ED1F: 34 10           PSHS   X
  ED21: 11 83 00 00     CMPU   #$0000
  ED25: 26 04           BNE    $ED2B
  ED27: ED 7E           STD    -2,S
  ED29: 27 3B           BEQ    $ED66
  ED2B: 32 79           LEAS   -7,S
  ED2D: 6F E4           CLR    ,S
  ED2F: 1E 03           EXG    D,U
  ED31: 4D              TSTA
  ED32: 2A 13           BPL    $ED47
  ED34: 1A 01           ORCC   #$01
  ED36: 66 E4           ROR    ,S
  ED38: 43              COMA
  ED39: 53              COMB
  ED3A: 1E 03           EXG    D,U
  ED3C: 43              COMA
  ED3D: 53              COMB
  ED3E: C3 00 01        ADDD   #$0001
  ED41: 24 02           BCC    $ED45
  ED43: 33 41           LEAU   1,U
  ED45: 1E 03           EXG    D,U
  ED47: ED 63           STD    3,S
  ED49: EF 65           STU    5,S
  ED4B: CC 00 1F        LDD    #$001F
  ED4E: ED 61           STD    1,S
  ED50: 6D 63           TST    3,S
  ED52: 2B 0F           BMI    $ED63
  ED54: 68 66           ASL    6,S
  ED56: 69 65           ROL    5,S
  ED58: 69 64           ROL    4,S
  ED5A: 69 63           ROL    3,S
  ED5C: 83 00 01        SUBD   #$0001
  ED5F: ED 61           STD    1,S
  ED61: 20 ED           BRA    $ED50
  ED63: 17 F3 24        LBSR   $E08A                ; -> crt_b1_E08A
  ED66: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b1_ED68 @ $ED68: Bank 1 C/float runtime helper @ $ED68
; -------------------------------------------------------------------------
crt_b1_ED68:
  ED68: 1E 30           EXG    U,D
  ED6A: 43              COMA
  ED6B: 53              COMB
  ED6C: 1E 30           EXG    U,D
  ED6E: 43              COMA
  ED6F: 53              COMB
  ED70: C3 00 01        ADDD   #$0001
  ED73: 24 02           BCC    $ED77
  ED75: 33 41           LEAU   1,U
  ED77: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_ED78 @ $ED78: Bank 1 C/float runtime helper @ $ED78
; -------------------------------------------------------------------------
crt_b1_ED78:
  ED78: 11 83 00 00     CMPU   #$0000
  ED7C: 26 08           BNE    $ED86
  ED7E: 10 83 00 00     CMPD   #$0000
  ED82: 27 02           BEQ    $ED86
  ED84: 1C F7           ANDCC  #$F7
  ED86: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_ED87 @ $ED87: Bank 1 C/float runtime helper @ $ED87
; -------------------------------------------------------------------------
crt_b1_ED87:
  ED87: CE 00 00        LDU    #$0000
  ED8A: 4D              TSTA
  ED8B: 2A 02           BPL    $ED8F
  ED8D: 33 5F           LEAU   -1,U
  ED8F: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_ED90 @ $ED90: Bank 1 C/float runtime helper @ $ED90
; -------------------------------------------------------------------------
crt_b1_ED90:
  ED90: 1E 03           EXG    D,U
  ED92: 34 46           PSHS   A,B,U
  ED94: EC 66           LDD    6,S
  ED96: EE 68           LDU    8,S
  ED98: 34 46           PSHS   A,B,U
  ED9A: 32 7C           LEAS   -4,S
  ED9C: 30 E4           LEAX   ,S
  ED9E: 17 F6 98        LBSR   $E439                ; -> crt_b1_E439
  EDA1: 32 68           LEAS   8,S
  EDA3: 35 46           PULS   A,B,U
  EDA5: 1E 03           EXG    D,U
  EDA7: 39              RTS

; -------------------------------------------------------------------------
; crt_b1_EDA8 @ $EDA8: Bank 1 C/float runtime helper @ $EDA8
; -------------------------------------------------------------------------
crt_b1_EDA8:
  EDA8: 1E 03           EXG    D,U
  EDAA: 34 46           PSHS   A,B,U
  EDAC: EC 66           LDD    6,S
  EDAE: EE 68           LDU    8,S
  EDB0: 34 46           PSHS   A,B,U
  EDB2: 32 7C           LEAS   -4,S
  EDB4: 30 E4           LEAX   ,S
  EDB6: 17 F6 80        LBSR   $E439                ; -> crt_b1_E439
  EDB9: 35 46           PULS   A,B,U
  EDBB: 1E 03           EXG    D,U
  EDBD: 32 68           LEAS   8,S
  EDBF: 39              RTS

; === Vertical Sensitivity, DAC & Timing Lookup Tables (Bank 1 copy) ($EDC0..$EE17, 88 bytes) ===
  EDC0: 00 00 FF FF FF FF FF FF FDB    $0000,$FFFF,$FFFF,$FFFF     
  EDC8: FF FF 03 E8 01 F4 00 C8 FDB    $FFFF,$03E8,$01F4,$00C8     
  EDD0: 00 32 00 14 00 05 00 02 FDB    $0032,$0014,$0005,$0002     
  EDD8: FF FF 00 64 00 0A 00 01 FDB    $FFFF,$0064,$000A,$0001     
  EDE0: 00 01 00 02 00 05 00 0A FDB    $0001,$0002,$0005,$000A     
  EDE8: 00 14 00 32 00 64 FF FF FDB    $0014,$0032,$0064,$FFFF     
  EDF0: 01 2C 00 0A 01 55 02 AA FDB    $012C,$000A,$0155,$02AA     
  EDF8: 03 CF 06 AA 08 E3 0D 98 FDB    $03CF,$06AA,$08E3,$0D98     
  EE00: 01 54 02 BC 08 FC 0D AC FDB    $0154,$02BC,$08FC,$0DAC     
  EE08: 03 20 01 90 00 78 00 5A FDB    $0320,$0190,$0078,$005A     
  EE10: 00 5A 00 2D 00 08 00 08 FDB    $005A,$002D,$0008,$0008     

; === MMIO Register Pointer Table (41 entries, Bank 1 copy) ($EE18..$EE69, 82 bytes) ===
  EE18: 60 08                   FDB    $6008                        ; slot  0: ACQ_CTRL_REG
  EE1A: 68 30                   FDB    $6830                        ; slot  1: SYS_CTRL_BANK_REG
  EE1C: 60 00                   FDB    $6000                        ; slot  2: ACQ_STATUS_FPGA_REG
  EE1E: 70 10                   FDB    $7010                        ; slot  3: DIAG_ADC_STATUS_REG
  EE20: 70 04                   FDB    $7004                        ; slot  4: INPUT_MUX_GAIN_REG
  EE22: 6C 50                   FDB    $6C50                        ; slot  5: STROBE_CTRL_6C50
  EE24: 6C 40                   FDB    $6C40                        ; slot  6: STROBE_CTRL_6C40
  EE26: 6C 20                   FDB    $6C20                        ; slot  7: MEAS_CTRL_6C20
  EE28: 6C 70                   FDB    $6C70                        ; slot  8: CHA_ACQ_CLR_REG
  EE2A: 6C 60                   FDB    $6C60                        ; slot  9: CHB_ACQ_CLR_REG
  EE2C: 6C 30                   FDB    $6C30                        ; slot 10: DOT_FILTER_SLOPE_REG
  EE2E: 60 04                   FDB    $6004                        ; slot 11: MEAS_TRANS_CNT_REG
  EE30: 60 0C                   FDB    $600C                        ; slot 12: WFM_ADDR_CTR_A
  EE32: 74 15                   FDB    $7415                        ; slot 13: DAC_SIG_OFFS_A_DATA
  EE34: 74 19                   FDB    $7419                        ; slot 14: DAC_SIG_OFFS_B_DATA
  EE36: 74 0D                   FDB    $740D                        ; slot 15: DAC_COMP_REF_A_DATA
  EE38: 74 11                   FDB    $7411                        ; slot 16: DAC_COMP_REF_B_DATA
  EE3A: 74 00                   FDB    $7400                        ; slot 17: DAC_MUX_BASE
  EE3C: 70 18                   FDB    $7018                        ; slot 18: VAR_GAIN_DAC_A
  EE3E: 6C 10                   FDB    $6C10                        ; slot 19: EXEC_INT_REG
  EE40: 6C 00                   FDB    $6C00                        ; slot 20: EXEC_IRQ_ACK_REG
  EE42: 70 0C                   FDB    $700C                        ; slot 21: DIAG_ADC_MUX_REG
  EE44: 70 00                   FDB    $7000                        ; slot 22: DIAG_ADC_DATA_START
  EE46: 68 10                   FDB    $6810                        ; slot 23: DIAG_LED_SWITCH_REG
  EE48: 60 00                   FDB    $6000                        ; slot 24: ACQ_STATUS_FPGA_REG
  EE4A: 68 20                   FDB    $6820                        ; slot 25: BOARD_CTRL_6820
  EE4C: 68 00                   FDB    $6800                        ; slot 26: EEPROM_HEAD1_CS
  EE4E: 70 08                   FDB    $7008                        ; slot 27: MISC_ANALOG_CTRL_REG
  EE50: 74 04                   FDB    $7404                        ; slot 28: SH_DAC_CTRL_7404
  EE52: 70 10                   FDB    $7010                        ; slot 29: DIAG_ADC_STATUS_REG
  EE54: 74 08                   FDB    $7408                        ; slot 30: SH_DAC_CTRL_7408
  EE56: 74 02                   FDB    $7402                        ; slot 31: SH_DAC_CTRL_7402
  EE58: 74 1C                   FDB    $741C                        ; slot 32: SH_DAC_CTRL_741C
  EE5A: 74 1C                   FDB    $741C                        ; slot 33: SH_DAC_CTRL_741C
  EE5C: 70 10                   FDB    $7010                        ; slot 34: DIAG_ADC_STATUS_REG
  EE5E: 74 02                   FDB    $7402                        ; slot 35: SH_DAC_CTRL_7402
  EE60: 74 08                   FDB    $7408                        ; slot 36: SH_DAC_CTRL_7408
  EE62: 74 04                   FDB    $7404                        ; slot 37: SH_DAC_CTRL_7404
  EE64: 74 02                   FDB    $7402                        ; slot 38: SH_DAC_CTRL_7402
  EE66: 70 10                   FDB    $7010                        ; slot 39: DIAG_ADC_STATUS_REG
  EE68: 70 10                   FDB    $7010                        ; slot 40: DIAG_ADC_STATUS_REG

; === Diagnostic Group Descriptor Table (8 groups x 11 bytes + 10-byte terminator) ($EE6A..$EECB, 98 bytes) ===
  EE6A: F1 EB 00 00 00 00 00 00 00 00 00 FCB    $F1,$EB,$00,$00,$00,$00,$00,$00,$00,$00,$00 ; |...........|
  EE75: F1 F4 03 04 05 06 00 00 00 00 06 FCB    $F1,$F4,$03,$04,$05,$06,$00,$00,$00,$00,$06 ; |...........|
  EE80: F1 FB 07 00 00 00 00 00 00 00 01 FCB    $F1,$FB,$07,$00,$00,$00,$00,$00,$00,$00,$01 ; |...........|
  EE8B: F2 05 12 00 00 00 00 00 00 00 06 FCB    $F2,$05,$12,$00,$00,$00,$00,$00,$00,$00,$06 ; |...........|
  EE96: F2 0D 13 08 09 0A 0B 1C 1D 00 01 FCB    $F2,$0D,$13,$08,$09,$0A,$0B,$1C,$1D,$00,$01 ; |...........|
  EEA1: F2 19 10 19 1A 1B 00 00 00 00 01 FCB    $F2,$19,$10,$19,$1A,$1B,$00,$00,$00,$00,$01 ; |...........|
  EEAC: F2 25 0C 0D 0E 0F 11 14 00 00 01 FCB    $F2,$25,$0C,$0D,$0E,$0F,$11,$14,$00,$00,$01 ; |.%.........|
  EEB7: F2 31 15 16 17 18 1E 1F 00 00 01 FCB    $F2,$31,$15,$16,$17,$18,$1E,$1F,$00,$00,$01 ; |.1.........|
  EEC2: 00 00 00 00 00 00 00 00 00 00 FCB    $00,$00,$00,$00,$00,$00,$00,$00,$00,$00 ; |..........|

; === Diagnostic Test Descriptor Table (32 tests x 5 bytes + 8-byte terminator) ($EECC..$EF73, 168 bytes) ===
  EECC: 00 F2 3C 00 00          FCB    $00,$F2,$3C,$00,$00             ; |..<..|
  EED1: 00 F2 45 00 00          FCB    $00,$F2,$45,$00,$00             ; |..E..|
  EED6: 00 F2 47 00 00          FCB    $00,$F2,$47,$00,$00             ; |..G..|
  EEDB: 00 F2 49 95 22          FCB    $00,$F2,$49,$95,$22             ; |..I."|
  EEE0: 01 F2 53 95 9A          FCB    $01,$F2,$53,$95,$9A             ; |..S..|
  EEE5: 01 F2 5D 96 14          FCB    $01,$F2,$5D,$96,$14             ; |..]..|
  EEEA: 01 F2 66 96 78          FCB    $01,$F2,$66,$96,$78             ; |..f.x|
  EEEF: 01 F2 72 96 DC          FCB    $01,$F2,$72,$96,$DC             ; |..r..|
  EEF4: 01 F2 78 9E 5B          FCB    $01,$F2,$78,$9E,$5B             ; |..x.[|
  EEF9: 01 F2 80 A0 76          FCB    $01,$F2,$80,$A0,$76             ; |....v|
  EEFE: 01 F2 85 A0 C2          FCB    $01,$F2,$85,$A0,$C2             ; |.....|
  EF03: 01 F2 8C A1 0B          FCB    $01,$F2,$8C,$A1,$0B             ; |.....|
  EF08: 01 F2 97 A9 5B          FCB    $01,$F2,$97,$A9,$5B             ; |....[|
  EF0D: 01 F2 A4 A8 C5          FCB    $01,$F2,$A4,$A8,$C5             ; |.....|
  EF12: 01 F2 B1 A8 2F          FCB    $01,$F2,$B1,$A8,$2F             ; |..../|
  EF17: 01 F2 BE A7 9A          FCB    $01,$F2,$BE,$A7,$9A             ; |.....|
  EF1C: 01 F2 CB AE D4          FCB    $01,$F2,$CB,$AE,$D4             ; |.....|
  EF21: 01 F2 D5 A7 4B          FCB    $01,$F2,$D5,$A7,$4B             ; |....K|
  EF26: 01 F2 E2 93 43          FCB    $01,$F2,$E2,$93,$43             ; |....C|
  EF2B: 01 F2 EC A1 57          FCB    $01,$F2,$EC,$A1,$57             ; |....W|
  EF30: 01 F2 F5 A5 93          FCB    $01,$F2,$F5,$A5,$93             ; |.....|
  EF35: 01 F2 FC 8A 68          FCB    $01,$F2,$FC,$8A,$68             ; |....h|
  EF3A: 35 F3 08 BC EE          FCB    $35,$F3,$08,$BC,$EE             ; |5....|
  EF3F: 35 F3 0D D3 7A          FCB    $35,$F3,$0D,$D3,$7A             ; |5...z|
  EF44: 35 F3 19 C7 5A          FCB    $35,$F3,$19,$C7,$5A             ; |5...Z|
  EF49: 35 F3 22 A9 EE          FCB    $35,$F3,$22,$A9,$EE             ; |5."..|
  EF4E: 01 F3 2B AA AB          FCB    $01,$F3,$2B,$AA,$AB             ; |..+..|
  EF53: 01 F3 34 AB 69          FCB    $01,$F3,$34,$AB,$69             ; |..4.i|
  EF58: 01 F3 3E 97 DB          FCB    $01,$F3,$3E,$97,$DB             ; |..>..|
  EF5D: 01 F3 49 97 EA          FCB    $01,$F3,$49,$97,$EA             ; |..I..|
  EF62: 01 F3 54 D0 AC          FCB    $01,$F3,$54,$D0,$AC             ; |..T..|
  EF67: 35 F3 5E CA 80          FCB    $35,$F3,$5E,$CA,$80             ; |5.^..|
  EF6C: 35 00 00 00 00          FCB    $35,$00,$00,$00,$00             ; |5....|
  EF71: 00 00 00                FCB    $00,$00,$00                     ; |...|

; === Probable Failing FRU String Pointer Table (4 boards) ($EF74..$EF7B, 8 bytes) ===
  EF74: F3 69                   FDB    $F369                       
  EF76: F3 7F                   FDB    $F37F                       
  EF78: F3 98                   FDB    $F398                       
  EF7A: F3 B7                   FDB    $F3B7                       

; === FRU-per-Test Mapping Table (32 tests x 3 FRU IDs) ($EF7C..$EFDB, 96 bytes) ===
  EF7C: 01 02 00 01 02 00       FCB    $01,$02,$00,$01,$02,$00         ; |......|
  EF82: 01 02 00 04 01 00       FCB    $01,$02,$00,$04,$01,$00         ; |......|
  EF88: 04 01 00 01 00 00       FCB    $04,$01,$00,$01,$00,$00         ; |......|
  EF8E: 01 00 00 01 00 00       FCB    $01,$00,$00,$01,$00,$00         ; |......|
  EF94: 01 02 03 02 00 00       FCB    $01,$02,$03,$02,$00,$00         ; |......|
  EF9A: 02 00 00 02 00 00       FCB    $02,$00,$00,$02,$00,$00         ; |......|
  EFA0: 02 01 03 02 01 03       FCB    $02,$01,$03,$02,$01,$03         ; |......|
  EFA6: 02 01 03 02 01 03       FCB    $02,$01,$03,$02,$01,$03         ; |......|
  EFAC: 02 01 03 02 01 03       FCB    $02,$01,$03,$02,$01,$03         ; |......|
  EFB2: 01 00 03 02 01 03       FCB    $01,$00,$03,$02,$01,$03         ; |......|
  EFB8: 02 01 03 02 01 03       FCB    $02,$01,$03,$02,$01,$03         ; |......|
  EFBE: 02 01 03 02 01 03       FCB    $02,$01,$03,$02,$01,$03         ; |......|
  EFC4: 01 02 03 01 02 03       FCB    $01,$02,$03,$01,$02,$03         ; |......|
  EFCA: 01 02 03 01 02 03       FCB    $01,$02,$03,$01,$02,$03         ; |......|
  EFD0: 02 01 03 02 01 03       FCB    $02,$01,$03,$02,$01,$03         ; |......|
  EFD6: 01 02 03 02 01 03       FCB    $01,$02,$03,$02,$01,$03         ; |......|

; === Diagnostic IPC Opcode Jump Table (opcodes 0x26..0x3B, 22 entries) ($EFDC..$F007, 44 bytes) ===
  EFDC: 84 1B                   FDB    $841B                        ; opcode 0x26 -> cmd_enter_post_diag
  EFDE: 84 4F                   FDB    $844F                        ; opcode 0x27 -> cmd_27_diag_exec_cmd
  EFE0: 84 B9                   FDB    $84B9                        ; opcode 0x28 -> cmd_28_select_test
  EFE2: 85 57                   FDB    $8557                        ; opcode 0x29 -> cmd_29_run_selected
  EFE4: 86 02                   FDB    $8602                        ; opcode 0x2A -> cmd_2A_stop_test
  EFE6: 83 DD                   FDB    $83DD                        ; opcode 0x2B -> cmd_enter_ext_diag
  EFE8: 86 0C                   FDB    $860C                        ; opcode 0x2C -> cmd_2C_loop_mode
  EFEA: 86 16                   FDB    $8616                        ; opcode 0x2D -> cmd_2D_loop_on_fail
  EFEC: 86 20                   FDB    $8620                        ; opcode 0x2E -> cmd_2E_get_tree
  EFEE: 86 3B                   FDB    $863B                        ; opcode 0x2F -> cmd_2F_clear_results
  EFF0: 84 11                   FDB    $8411                        ; opcode 0x30 -> cmd_exit_diag_normal
  EFF2: 86 45                   FDB    $8645                        ; opcode 0x31 -> cmd_31_abort_exerciser
  EFF4: 86 4F                   FDB    $864F                        ; opcode 0x32 -> cmd_32_step_exerciser
  EFF6: 86 59                   FDB    $8659                        ; opcode 0x33 -> cmd_33_read_mem_word
  EFF8: 86 8B                   FDB    $868B                        ; opcode 0x34 -> cmd_34_write_mem_byte
  EFFA: 86 9C                   FDB    $869C                        ; opcode 0x35 -> cmd_35_read_mem_byte
  EFFC: 86 B0                   FDB    $86B0                        ; opcode 0x36 -> cmd_36_write_mem_word
  EFFE: 86 E2                   FDB    $86E2                        ; opcode 0x37 -> cmd_37_get_fru_report
  F000: 86 F6                   FDB    $86F6                        ; opcode 0x38 -> cmd_38_set_diag_param
  F002: 87 28                   FDB    $8728                        ; opcode 0x39 -> cmd_39_get_diag_result
  F004: 87 39                   FDB    $8739                        ; opcode 0x3A -> cmd_3A_set_console_key
  F006: 87 5B                   FDB    $875B                        ; opcode 0x3B -> cmd_3B_console_line_rx

; === Walking-1 & Walking-0 16-Bit Test Pattern Tables ($F008..$F047, 64 bytes) ===
  F008: 01 00 02 00 04 00 08 00 FDB    $0100,$0200,$0400,$0800     
  F010: 10 00 20 00 40 00 80 00 FDB    $1000,$2000,$4000,$8000     
  F018: 00 01 00 02 00 04 00 08 FDB    $0001,$0002,$0004,$0008     
  F020: 00 10 00 20 00 40 00 80 FDB    $0010,$0020,$0040,$0080     
  F028: FF 7F FF BF FF DF FF EF FDB    $FF7F,$FFBF,$FFDF,$FFEF     
  F030: FF F7 FF FB FF FD FF FE FDB    $FFF7,$FFFB,$FFFD,$FFFE     
  F038: 7F FF BF FF DF FF EF FF FDB    $7FFF,$BFFF,$DFFF,$EFFF     
  F040: F7 FF FB FF FD FF FE FF FDB    $F7FF,$FBFF,$FDFF,$FEFF     

; === DAC / Register Bit-Mask & Range Constants ($F048..$F05F, 24 bytes) ===
  F048: 01 00 02 00 04 00 3F FF FDB    $0100,$0200,$0400,$3FFF     
  F050: 3F FF 00 FF 0F FF 00 FF FDB    $3FFF,$00FF,$0FFF,$00FF     
  F058: 00 FF 0F FF 00 FF 00 FF FDB    $00FF,$0FFF,$00FF,$00FF     

; === Interactive Exerciser Menu String Pointer Tables ($F060..$F0E9, 138 bytes) ===
  F060: F4 14 F4 24 F4 3C F4 4D FDB    $F414,$F424,$F43C,$F44D     
  F068: F4 62 F4 73 F4 85 F4 97 FDB    $F462,$F473,$F485,$F497     
  F070: F4 A9 F4 BB F4 CD 00 00 FDB    $F4A9,$F4BB,$F4CD,$0000     
  F078: F4 CF F4 E4 F4 FA F5 02 FDB    $F4CF,$F4E4,$F4FA,$F502     
  F080: F5 0A 00 00 F6 2F F6 3A FDB    $F50A,$0000,$F62F,$F63A     
  F088: F6 61 F6 94 F6 C7 F6 E6 FDB    $F661,$F694,$F6C7,$F6E6     
  F090: F7 01 00 00 F7 5C F7 8D FDB    $F701,$0000,$F75C,$F78D     
  F098: F8 30 FC 18 00 00 03 E8 FDB    $F830,$FC18,$0000,$03E8     
  F0A0: 07 D0 F8 30 F8 3B F8 65 FDB    $07D0,$F830,$F83B,$F865     
  F0A8: F8 8E 00 00 F9 96 F9 A1 FDB    $F88E,$0000,$F996,$F9A1     
  F0B0: F9 C2 F9 D0 F9 DC F9 F0 FDB    $F9C2,$F9D0,$F9DC,$F9F0     
  F0B8: FA 18 FA 33 FA 4B 00 00 FDB    $FA18,$FA33,$FA4B,$0000     
  F0C0: FA 65 FA 6D FA 83 FA 99 FDB    $FA65,$FA6D,$FA83,$FA99     
  F0C8: FA AF FA C5 FA D5 FA E5 FDB    $FAAF,$FAC5,$FAD5,$FAE5     
  F0D0: FA F4 FA FE 00 00 FB AB FDB    $FAF4,$FAFE,$0000,$FBAB     
  F0D8: FB BD FB D1 FB E3 00 00 FDB    $FBBD,$FBD1,$FBE3,$0000     
  F0E0: FC 0A FC 19 FC 2D FC 3F FDB    $FC0A,$FC19,$FC2D,$FC3F     
  F0E8: 00 00                   FDB    $0000                       

; === Standard C _ctype_[] Character Classification Table (257 bytes) ($F0EA..$F1EA, 257 bytes) ===
  F0EA: 00 80 80 80 80 80 80 80 FCB    $00,$80,$80,$80,$80,$80,$80,$80 ; |........|
  F0F2: 80 80 20 20 20 20 20 80 FCB    $80,$80,$20,$20,$20,$20,$20,$80 ; |..     .|
  F0FA: 80 80 80 80 80 80 80 80 FCB    $80,$80,$80,$80,$80,$80,$80,$80 ; |........|
  F102: 80 80 80 80 80 80 80 80 FCB    $80,$80,$80,$80,$80,$80,$80,$80 ; |........|
  F10A: 80 08 10 10 10 10 10 10 FCB    $80,$08,$10,$10,$10,$10,$10,$10 ; |........|
  F112: 10 10 10 10 10 10 10 10 FCB    $10,$10,$10,$10,$10,$10,$10,$10 ; |........|
  F11A: 10 01 01 01 01 01 01 01 FCB    $10,$01,$01,$01,$01,$01,$01,$01 ; |........|
  F122: 01 01 01 10 10 10 10 10 FCB    $01,$01,$01,$10,$10,$10,$10,$10 ; |........|
  F12A: 10 10 02 02 02 02 02 02 FCB    $10,$10,$02,$02,$02,$02,$02,$02 ; |........|
  F132: 02 02 02 02 02 02 02 02 FCB    $02,$02,$02,$02,$02,$02,$02,$02 ; |........|
  F13A: 02 02 02 02 02 02 02 02 FCB    $02,$02,$02,$02,$02,$02,$02,$02 ; |........|
  F142: 02 02 02 02 10 10 10 10 FCB    $02,$02,$02,$02,$10,$10,$10,$10 ; |........|
  F14A: 10 10 04 04 04 04 04 04 FCB    $10,$10,$04,$04,$04,$04,$04,$04 ; |........|
  F152: 04 04 04 04 04 04 04 04 FCB    $04,$04,$04,$04,$04,$04,$04,$04 ; |........|
  F15A: 04 04 04 04 04 04 04 04 FCB    $04,$04,$04,$04,$04,$04,$04,$04 ; |........|
  F162: 04 04 04 04 10 10 10 10 FCB    $04,$04,$04,$04,$10,$10,$10,$10 ; |........|
  F16A: 80 80 20 20 20 20 20 80 FCB    $80,$80,$20,$20,$20,$20,$20,$80 ; |..     .|
  F172: 80 80 80 80 80 80 80 80 FCB    $80,$80,$80,$80,$80,$80,$80,$80 ; |........|
  F17A: 80 80 80 80 80 80 80 80 FCB    $80,$80,$80,$80,$80,$80,$80,$80 ; |........|
  F182: 80 08 10 10 10 10 10 10 FCB    $80,$08,$10,$10,$10,$10,$10,$10 ; |........|
  F18A: 10 10 10 10 10 10 10 10 FCB    $10,$10,$10,$10,$10,$10,$10,$10 ; |........|
  F192: 10 01 01 01 01 01 01 01 FCB    $10,$01,$01,$01,$01,$01,$01,$01 ; |........|
  F19A: 01 01 01 10 10 10 10 10 FCB    $01,$01,$01,$10,$10,$10,$10,$10 ; |........|
  F1A2: 10 10 02 02 02 02 02 02 FCB    $10,$10,$02,$02,$02,$02,$02,$02 ; |........|
  F1AA: 02 02 02 02 02 02 02 02 FCB    $02,$02,$02,$02,$02,$02,$02,$02 ; |........|
  F1B2: 02 02 02 02 02 02 02 02 FCB    $02,$02,$02,$02,$02,$02,$02,$02 ; |........|
  F1BA: 02 02 02 02 10 10 10 10 FCB    $02,$02,$02,$02,$10,$10,$10,$10 ; |........|
  F1C2: 10 10 04 04 04 04 04 04 FCB    $10,$10,$04,$04,$04,$04,$04,$04 ; |........|
  F1CA: 04 04 04 04 04 04 04 04 FCB    $04,$04,$04,$04,$04,$04,$04,$04 ; |........|
  F1D2: 04 04 04 04 04 04 04 04 FCB    $04,$04,$04,$04,$04,$04,$04,$04 ; |........|
  F1DA: 04 04 04 04 10 10 10 10 FCB    $04,$04,$04,$04,$10,$10,$10,$10 ; |........|
  F1E2: 80 00 00 00 00 00 00 00 FCB    $80,$00,$00,$00,$00,$00,$00,$00 ; |........|
  F1EA: 00                      FCB    $00                             ; |.|

; === Bank 1 Diagnostic, FRU, Exerciser & printf ASCII String Pool (174 strings) ($F1EB..$FC7C, 2706 bytes) ===
  F1EB: 55 4E 55 53 41 42 4C 45 FCB    $55,$4E,$55,$53,$41,$42,$4C,$45 ; "UNUSABLE"
  F1F3: 00                      FCB    $00                            
  F1F4: 4D 65 6D 6F 72 79 00    FCB    $4D,$65,$6D,$6F,$72,$79,$00     ; "Memory"
  F1FB: 49 6E 74 65 72 72 75 70 FCB    $49,$6E,$74,$65,$72,$72,$75,$70 ; "Interrupt"
  F203: 74 00                   FCB    $74,$00                        
  F205: 43 6F 6E 74 72 6F 6C 00 FCB    $43,$6F,$6E,$74,$72,$6F,$6C,$00 ; "Control"
  F20D: 53 69 67 6E 61 6C 20 50 FCB    $53,$69,$67,$6E,$61,$6C,$20,$50 ; "Signal Path"
  F215: 61 74 68 00             FCB    $61,$74,$68,$00                
  F219: 4D 65 61 73 75 72 65 6D FCB    $4D,$65,$61,$73,$75,$72,$65,$6D ; "Measurement"
  F221: 65 6E 74 00             FCB    $65,$6E,$74,$00                
  F225: 53 61 6D 70 6C 65 20 48 FCB    $53,$61,$6D,$70,$6C,$65,$20,$48 ; "Sample Head"
  F22D: 65 61 64 00             FCB    $65,$61,$64,$00                
  F231: 45 78 65 72 63 69 73 65 FCB    $45,$78,$65,$72,$63,$69,$73,$65 ; "Exercisers"
  F239: 72 73 00                FCB    $72,$73,$00                    
  F23C: 55 4E 55 53 41 42 4C 45 FCB    $55,$4E,$55,$53,$41,$42,$4C,$45 ; "UNUSABLE"
  F244: 00                      FCB    $00                            
  F245: 20 00                   FCB    $20,$00                         ; " "
  F247: 20 00                   FCB    $20,$00                         ; " "
  F249: 52 4F 4D 20 4C 6F 63 20 FCB    $52,$4F,$4D,$20,$4C,$6F,$63,$20 ; "ROM Loc  "
  F251: 20 00                   FCB    $20,$00                        
  F253: 52 4F 4D 20 43 68 65 63 FCB    $52,$4F,$4D,$20,$43,$68,$65,$63 ; "ROM Check"
  F25B: 6B 00                   FCB    $6B,$00                        
  F25D: 52 41 4D 20 44 61 74 61 FCB    $52,$41,$4D,$20,$44,$61,$74,$61 ; "RAM Data"
  F265: 00                      FCB    $00                            
  F266: 52 41 4D 20 41 64 64 72 FCB    $52,$41,$4D,$20,$41,$64,$64,$72 ; "RAM Address"
  F26E: 65 73 73 00             FCB    $65,$73,$73,$00                
  F272: 54 69 6D 65 72 00       FCB    $54,$69,$6D,$65,$72,$00         ; "Timer"
  F278: 53 74 72 6F 62 65 73 00 FCB    $53,$74,$72,$6F,$62,$65,$73,$00 ; "Strobes"
  F280: 47 61 69 6E 00          FCB    $47,$61,$69,$6E,$00             ; "Gain"
  F285: 4F 66 66 73 65 74 00    FCB    $4F,$66,$66,$73,$65,$74,$00     ; "Offset"
  F28C: 43 6F 72 72 65 63 74 69 FCB    $43,$6F,$72,$72,$65,$63,$74,$69 ; "Correction"
  F294: 6F 6E 00                FCB    $6F,$6E,$00                    
  F297: 43 6E 74 72 6C 20 46 75 FCB    $43,$6E,$74,$72,$6C,$20,$46,$75 ; "Cntrl Func 1"
  F29F: 6E 63 20 31 00          FCB    $6E,$63,$20,$31,$00            
  F2A4: 43 6E 74 72 6C 20 46 75 FCB    $43,$6E,$74,$72,$6C,$20,$46,$75 ; "Cntrl Func 2"
  F2AC: 6E 63 20 32 00          FCB    $6E,$63,$20,$32,$00            
  F2B1: 43 6E 74 72 6C 20 46 75 FCB    $43,$6E,$74,$72,$6C,$20,$46,$75 ; "Cntrl Func 3"
  F2B9: 6E 63 20 33 00          FCB    $6E,$63,$20,$33,$00            
  F2BE: 43 6E 74 72 6C 20 46 75 FCB    $43,$6E,$74,$72,$6C,$20,$46,$75 ; "Cntrl Func 4"
  F2C6: 6E 63 20 34 00          FCB    $6E,$63,$20,$34,$00            
  F2CB: 52 65 66 20 4C 65 76 65 FCB    $52,$65,$66,$20,$4C,$65,$76,$65 ; "Ref Level"
  F2D3: 6C 00                   FCB    $6C,$00                        
  F2D5: 43 6E 74 72 6C 20 46 75 FCB    $43,$6E,$74,$72,$6C,$20,$46,$75 ; "Cntrl Func 5"
  F2DD: 6E 63 20 35 00          FCB    $6E,$63,$20,$35,$00            
  F2E2: 44 69 67 20 43 6E 74 72 FCB    $44,$69,$67,$20,$43,$6E,$74,$72 ; "Dig Cntrl"
  F2EA: 6C 00                   FCB    $6C,$00                        
  F2EC: 44 69 61 67 20 41 44 43 FCB    $44,$69,$61,$67,$20,$41,$44,$43 ; "Diag ADC"
  F2F4: 00                      FCB    $00                            
  F2F5: 45 45 50 52 4F 4D 00    FCB    $45,$45,$50,$52,$4F,$4D,$00     ; "EEPROM"
  F2FC: 43 61 6C 69 62 72 61 74 FCB    $43,$61,$6C,$69,$62,$72,$61,$74 ; "Calibration"
  F304: 69 6F 6E 00             FCB    $69,$6F,$6E,$00                
  F308: 44 41 43 73 00          FCB    $44,$41,$43,$73,$00             ; "DACs"
  F30D: 53 69 67 6E 61 6C 20 50 FCB    $53,$69,$67,$6E,$61,$6C,$20,$50 ; "Signal Path"
  F315: 61 74 68 00             FCB    $61,$74,$68,$00                
  F319: 4D 65 61 73 20 53 79 73 FCB    $4D,$65,$61,$73,$20,$53,$79,$73 ; "Meas Sys"
  F321: 00                      FCB    $00                            
  F322: 46 69 6C 74 65 72 20 41 FCB    $46,$69,$6C,$74,$65,$72,$20,$41 ; "Filter A"
  F32A: 00                      FCB    $00                            
  F32B: 46 69 6C 74 65 72 20 42 FCB    $46,$69,$6C,$74,$65,$72,$20,$42 ; "Filter B"
  F333: 00                      FCB    $00                            
  F334: 41 2D 3E 42 20 42 2D 3E FCB    $41,$2D,$3E,$42,$20,$42,$2D,$3E ; "A->B B->A"
  F33C: 41 00                   FCB    $41,$00                        
  F33E: 53 69 67 20 50 61 74 68 FCB    $53,$69,$67,$20,$50,$61,$74,$68 ; "Sig Path A"
  F346: 20 41 00                FCB    $20,$41,$00                    
  F349: 53 69 67 20 50 61 74 68 FCB    $53,$69,$67,$20,$50,$61,$74,$68 ; "Sig Path B"
  F351: 20 42 00                FCB    $20,$42,$00                    
  F354: 52 65 67 69 73 74 65 72 FCB    $52,$65,$67,$69,$73,$74,$65,$72 ; "Registers"
  F35C: 73 00                   FCB    $73,$00                        
  F35E: 4D 73 20 4C 76 6C 20 56 FCB    $4D,$73,$20,$4C,$76,$6C,$20,$56 ; "Ms Lvl Ver"
  F366: 65 72 00                FCB    $65,$72,$00                    
  F369: 41 63 71 75 69 73 69 74 FCB    $41,$63,$71,$75,$69,$73,$69,$74 ; "Acquisition MPU Board"
  F371: 69 6F 6E 20 4D 50 55 20 FCB    $69,$6F,$6E,$20,$4D,$50,$55,$20
  F379: 42 6F 61 72 64 00       FCB    $42,$6F,$61,$72,$64,$00        
  F37F: 41 63 71 75 69 73 69 74 FCB    $41,$63,$71,$75,$69,$73,$69,$74 ; "Acquisition Analog Board"
  F387: 69 6F 6E 20 41 6E 61 6C FCB    $69,$6F,$6E,$20,$41,$6E,$61,$6C
  F38F: 6F 67 20 42 6F 61 72 64 FCB    $6F,$67,$20,$42,$6F,$61,$72,$64
  F397: 00                      FCB    $00                            
  F398: 41 63 71 75 69 73 69 74 FCB    $41,$63,$71,$75,$69,$73,$69,$74 ; "Acquisition Interconnect Board"
  F3A0: 69 6F 6E 20 49 6E 74 65 FCB    $69,$6F,$6E,$20,$49,$6E,$74,$65
  F3A8: 72 63 6F 6E 6E 65 63 74 FCB    $72,$63,$6F,$6E,$6E,$65,$63,$74
  F3B0: 20 42 6F 61 72 64 00    FCB    $20,$42,$6F,$61,$72,$64,$00    
  F3B7: 46 69 72 6D 77 61 72 65 FCB    $46,$69,$72,$6D,$77,$61,$72,$65 ; "Firmware Kit"
  F3BF: 20 4B 69 74 00          FCB    $20,$4B,$69,$74,$00            
  F3C4: 45 6E 74 65 72 20 61 63 FCB    $45,$6E,$74,$65,$72,$20,$61,$63 ; "Enter acq. channel"
  F3CC: 71 2E 20 63 68 61 6E 6E FCB    $71,$2E,$20,$63,$68,$61,$6E,$6E
  F3D4: 65 6C 00                FCB    $65,$6C,$00                    
  F3D7: 61 62 00                FCB    $61,$62,$00                     ; "ab"
  F3DA: 45 6E 74 65 72 20 73 61 FCB    $45,$6E,$74,$65,$72,$20,$73,$61 ; "Enter sampling head channel"
  F3E2: 6D 70 6C 69 6E 67 20 68 FCB    $6D,$70,$6C,$69,$6E,$67,$20,$68
  F3EA: 65 61 64 20 63 68 61 6E FCB    $65,$61,$64,$20,$63,$68,$61,$6E
  F3F2: 6E 65 6C 00             FCB    $6E,$65,$6C,$00                
  F3F6: 31 32 33 34 00          FCB    $31,$32,$33,$34,$00             ; "1234"
  F3FB: 53 65 6C 65 63 74 20 45 FCB    $53,$65,$6C,$65,$63,$74,$20,$45 ; "Select ENTER to continue"
  F403: 4E 54 45 52 20 74 6F 20 FCB    $4E,$54,$45,$52,$20,$74,$6F,$20
  F40B: 63 6F 6E 74 69 6E 75 65 FCB    $63,$6F,$6E,$74,$69,$6E,$75,$65
  F413: 00                      FCB    $00                            
  F414: 44 41 43 73 20 61 76 61 FCB    $44,$41,$43,$73,$20,$61,$76,$61 ; "DACs available:"
  F41C: 69 6C 61 62 6C 65 3A 00 FCB    $69,$6C,$61,$62,$6C,$65,$3A,$00
  F424: 31 2E 20 43 6F 6D 70 61 FCB    $31,$2E,$20,$43,$6F,$6D,$70,$61 ; "1. Comparator Reference"
  F42C: 72 61 74 6F 72 20 52 65 FCB    $72,$61,$74,$6F,$72,$20,$52,$65
  F434: 66 65 72 65 6E 63 65 00 FCB    $66,$65,$72,$65,$6E,$63,$65,$00
  F43C: 32 2E 20 53 69 67 6E 61 FCB    $32,$2E,$20,$53,$69,$67,$6E,$61 ; "2. Signal Offset"
  F444: 6C 20 4F 66 66 73 65 74 FCB    $6C,$20,$4F,$66,$66,$73,$65,$74
  F44C: 00                      FCB    $00                            
  F44D: 33 2E 20 4F 66 66 73 65 FCB    $33,$2E,$20,$4F,$66,$66,$73,$65 ; "3. Offset Correction"
  F455: 74 20 43 6F 72 72 65 63 FCB    $74,$20,$43,$6F,$72,$72,$65,$63
  F45D: 74 69 6F 6E 00          FCB    $74,$69,$6F,$6E,$00            
  F462: 34 2E 20 56 61 72 69 61 FCB    $34,$2E,$20,$56,$61,$72,$69,$61 ; "4. Variable Gain"
  F46A: 62 6C 65 20 47 61 69 6E FCB    $62,$6C,$65,$20,$47,$61,$69,$6E
  F472: 00                      FCB    $00                            
  F473: 35 2E 20 53 2F 48 20 46 FCB    $35,$2E,$20,$53,$2F,$48,$20,$46 ; "5. S/H Function 1"
  F47B: 75 6E 63 74 69 6F 6E 20 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$20
  F483: 31 00                   FCB    $31,$00                        
  F485: 36 2E 20 53 2F 48 20 46 FCB    $36,$2E,$20,$53,$2F,$48,$20,$46 ; "6. S/H Function 2"
  F48D: 75 6E 63 74 69 6F 6E 20 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$20
  F495: 32 00                   FCB    $32,$00                        
  F497: 37 2E 20 53 2F 48 20 46 FCB    $37,$2E,$20,$53,$2F,$48,$20,$46 ; "7. S/H Function 3"
  F49F: 75 6E 63 74 69 6F 6E 20 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$20
  F4A7: 33 00                   FCB    $33,$00                        
  F4A9: 38 2E 20 53 2F 48 20 46 FCB    $38,$2E,$20,$53,$2F,$48,$20,$46 ; "8. S/H Function 4"
  F4B1: 75 6E 63 74 69 6F 6E 20 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$20
  F4B9: 34 00                   FCB    $34,$00                        
  F4BB: 39 2E 20 53 2F 48 20 46 FCB    $39,$2E,$20,$53,$2F,$48,$20,$46 ; "9. S/H Function 5"
  F4C3: 75 6E 63 74 69 6F 6E 20 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$20
  F4CB: 35 00                   FCB    $35,$00                        
  F4CD: 20 00                   FCB    $20,$00                         ; " "
  F4CF: 46 75 6E 63 74 69 6F 6E FCB    $46,$75,$6E,$63,$74,$69,$6F,$6E ; "Functions available:"
  F4D7: 73 20 61 76 61 69 6C 61 FCB    $73,$20,$61,$76,$61,$69,$6C,$61
  F4DF: 62 6C 65 3A 00          FCB    $62,$6C,$65,$3A,$00            
  F4E4: 31 2E 20 53 65 74 20 74 FCB    $31,$2E,$20,$53,$65,$74,$20,$74 ; "1. Set to fixed value"
  F4EC: 6F 20 66 69 78 65 64 20 FCB    $6F,$20,$66,$69,$78,$65,$64,$20
  F4F4: 76 61 6C 75 65 00       FCB    $76,$61,$6C,$75,$65,$00        
  F4FA: 32 2E 20 52 61 6D 70 00 FCB    $32,$2E,$20,$52,$61,$6D,$70,$00 ; "2. Ramp"
  F502: 33 2E 20 53 74 65 70 00 FCB    $33,$2E,$20,$53,$74,$65,$70,$00 ; "3. Step"
  F50A: 20 00                   FCB    $20,$00                         ; " "
  F50C: 53 65 6C 65 63 74 20 44 FCB    $53,$65,$6C,$65,$63,$74,$20,$44 ; "Select DAC"
  F514: 41 43 00                FCB    $41,$43,$00                    
  F517: 31 32 33 34 35 36 37 38 FCB    $31,$32,$33,$34,$35,$36,$37,$38 ; "123456789"
  F51F: 39 00                   FCB    $39,$00                        
  F521: 53 65 6C 65 63 74 20 66 FCB    $53,$65,$6C,$65,$63,$74,$20,$66 ; "Select function"
  F529: 75 6E 63 74 69 6F 6E 00 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$00
  F531: 31 32 33 00             FCB    $31,$32,$33,$00                 ; "123"
  F535: 45 6E 74 65 72 20 44 41 FCB    $45,$6E,$74,$65,$72,$20,$44,$41 ; "Enter DAC code (decimal)"
  F53D: 43 20 63 6F 64 65 20 28 FCB    $43,$20,$63,$6F,$64,$65,$20,$28
  F545: 64 65 63 69 6D 61 6C 29 FCB    $64,$65,$63,$69,$6D,$61,$6C,$29
  F54D: 00                      FCB    $00                            
  F54E: 45 6E 74 65 72 20 66 69 FCB    $45,$6E,$74,$65,$72,$20,$66,$69 ; "Enter first DAC code (decimal)"
  F556: 72 73 74 20 44 41 43 20 FCB    $72,$73,$74,$20,$44,$41,$43,$20
  F55E: 63 6F 64 65 20 28 64 65 FCB    $63,$6F,$64,$65,$20,$28,$64,$65
  F566: 63 69 6D 61 6C 29 00    FCB    $63,$69,$6D,$61,$6C,$29,$00    
  F56D: 45 6E 74 65 72 20 73 65 FCB    $45,$6E,$74,$65,$72,$20,$73,$65 ; "Enter second DAC code (decimal)"
  F575: 63 6F 6E 64 20 44 41 43 FCB    $63,$6F,$6E,$64,$20,$44,$41,$43
  F57D: 20 63 6F 64 65 20 28 64 FCB    $20,$63,$6F,$64,$65,$20,$28,$64
  F585: 65 63 69 6D 61 6C 29 00 FCB    $65,$63,$69,$6D,$61,$6C,$29,$00
  F58D: 53 65 74 20 69 6E 20 6D FCB    $53,$65,$74,$20,$69,$6E,$20,$6D ; "Set in mv (m) or in DAC codes (c)"
  F595: 76 20 28 6D 29 20 6F 72 FCB    $76,$20,$28,$6D,$29,$20,$6F,$72
  F59D: 20 69 6E 20 44 41 43 20 FCB    $20,$69,$6E,$20,$44,$41,$43,$20
  F5A5: 63 6F 64 65 73 20 28 63 FCB    $63,$6F,$64,$65,$73,$20,$28,$63
  F5AD: 29 00                   FCB    $29,$00                        
  F5AF: 6D 63 00                FCB    $6D,$63,$00                     ; "mc"
  F5B2: 45 6E 74 65 72 20 6D 76 FCB    $45,$6E,$74,$65,$72,$20,$6D,$76 ; "Enter mv"
  F5BA: 00                      FCB    $00                            
  F5BB: 54 72 61 6E 73 69 74 69 FCB    $54,$72,$61,$6E,$73,$69,$74,$69 ; "Transition slope"
  F5C3: 6F 6E 20 73 6C 6F 70 65 FCB    $6F,$6E,$20,$73,$6C,$6F,$70,$65
  F5CB: 00                      FCB    $00                            
  F5CC: 2B 2D 00                FCB    $2B,$2D,$00                     ; "+-"
  F5CF: 45 6E 74 65 72 20 44 41 FCB    $45,$6E,$74,$65,$72,$20,$44,$41 ; "Enter DAC code (decimal)"
  F5D7: 43 20 63 6F 64 65 20 28 FCB    $43,$20,$63,$6F,$64,$65,$20,$28
  F5DF: 64 65 63 69 6D 61 6C 29 FCB    $64,$65,$63,$69,$6D,$61,$6C,$29
  F5E7: 00                      FCB    $00                            
  F5E8: 53 65 74 20 69 6E 20 6D FCB    $53,$65,$74,$20,$69,$6E,$20,$6D ; "Set in mv (m) or in DAC codes (c)"
  F5F0: 76 20 28 6D 29 20 6F 72 FCB    $76,$20,$28,$6D,$29,$20,$6F,$72
  F5F8: 20 69 6E 20 44 41 43 20 FCB    $20,$69,$6E,$20,$44,$41,$43,$20
  F600: 63 6F 64 65 73 20 28 63 FCB    $63,$6F,$64,$65,$73,$20,$28,$63
  F608: 29 00                   FCB    $29,$00                        
  F60A: 6D 63 00                FCB    $6D,$63,$00                     ; "mc"
  F60D: 45 6E 74 65 72 20 6D 76 FCB    $45,$6E,$74,$65,$72,$20,$6D,$76 ; "Enter mv"
  F615: 00                      FCB    $00                            
  F616: 45 6E 74 65 72 20 44 41 FCB    $45,$6E,$74,$65,$72,$20,$44,$41 ; "Enter DAC code (decimal)"
  F61E: 43 20 63 6F 64 65 20 28 FCB    $43,$20,$63,$6F,$64,$65,$20,$28
  F626: 64 65 63 69 6D 61 6C 29 FCB    $64,$65,$63,$69,$6D,$61,$6C,$29
  F62E: 00                      FCB    $00                            
  F62F: 46 75 6E 63 74 69 6F 6E FCB    $46,$75,$6E,$63,$74,$69,$6F,$6E ; "Functions:"
  F637: 73 3A 00                FCB    $73,$3A,$00                    
  F63A: 31 2E 20 47 65 6E 65 72 FCB    $31,$2E,$20,$47,$65,$6E,$65,$72 ; "1. Generate meas. system test waveform"
  F642: 61 74 65 20 6D 65 61 73 FCB    $61,$74,$65,$20,$6D,$65,$61,$73
  F64A: 2E 20 73 79 73 74 65 6D FCB    $2E,$20,$73,$79,$73,$74,$65,$6D
  F652: 20 74 65 73 74 20 77 61 FCB    $20,$74,$65,$73,$74,$20,$77,$61
  F65A: 76 65 66 6F 72 6D 00    FCB    $76,$65,$66,$6F,$72,$6D,$00    
  F661: 20 20 20 28 53 65 74 20 FCB    $20,$20,$20,$28,$53,$65,$74,$20 ; "   (Set up Config (bit7-6), Trans. Count (bit7-0),"
  F669: 75 70 20 43 6F 6E 66 69 FCB    $75,$70,$20,$43,$6F,$6E,$66,$69
  F671: 67 20 28 62 69 74 37 2D FCB    $67,$20,$28,$62,$69,$74,$37,$2D
  F679: 36 29 2C 20 54 72 61 6E FCB    $36,$29,$2C,$20,$54,$72,$61,$6E
  F681: 73 2E 20 43 6F 75 6E 74 FCB    $73,$2E,$20,$43,$6F,$75,$6E,$74
  F689: 20 28 62 69 74 37 2D 30 FCB    $20,$28,$62,$69,$74,$37,$2D,$30
  F691: 29 2C 00                FCB    $29,$2C,$00                    
  F694: 20 20 20 20 44 6F 74 20 FCB    $20,$20,$20,$20,$44,$6F,$74,$20 ; "    Dot Filter/Slope (bit7-0) regs using low-level"
  F69C: 46 69 6C 74 65 72 2F 53 FCB    $46,$69,$6C,$74,$65,$72,$2F,$53
  F6A4: 6C 6F 70 65 20 28 62 69 FCB    $6C,$6F,$70,$65,$20,$28,$62,$69
  F6AC: 74 37 2D 30 29 20 72 65 FCB    $74,$37,$2D,$30,$29,$20,$72,$65
  F6B4: 67 73 20 75 73 69 6E 67 FCB    $67,$73,$20,$75,$73,$69,$6E,$67
  F6BC: 20 6C 6F 77 2D 6C 65 76 FCB    $20,$6C,$6F,$77,$2D,$6C,$65,$76
  F6C4: 65 6C 00                FCB    $65,$6C,$00                    
  F6C7: 20 20 20 20 64 65 62 75 FCB    $20,$20,$20,$20,$64,$65,$62,$75 ; "    debugger before invoking.)"
  F6CF: 67 67 65 72 20 62 65 66 FCB    $67,$67,$65,$72,$20,$62,$65,$66
  F6D7: 6F 72 65 20 69 6E 76 6F FCB    $6F,$72,$65,$20,$69,$6E,$76,$6F
  F6DF: 6B 69 6E 67 2E 29 00    FCB    $6B,$69,$6E,$67,$2E,$29,$00    
  F6E6: 32 2E 20 43 61 6C 63 75 FCB    $32,$2E,$20,$43,$61,$6C,$63,$75 ; "2. Calculate input voltage"
  F6EE: 6C 61 74 65 20 69 6E 70 FCB    $6C,$61,$74,$65,$20,$69,$6E,$70
  F6F6: 75 74 20 76 6F 6C 74 61 FCB    $75,$74,$20,$76,$6F,$6C,$74,$61
  F6FE: 67 65 00                FCB    $67,$65,$00                    
  F701: 20 00                   FCB    $20,$00                         ; " "
  F703: 53 65 6C 65 63 74 20 66 FCB    $53,$65,$6C,$65,$63,$74,$20,$66 ; "Select function"
  F70B: 75 6E 63 74 69 6F 6E 00 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$00
  F713: 31 32 00                FCB    $31,$32,$00                     ; "12"
  F716: 47 65 6E 65 72 61 74 69 FCB    $47,$65,$6E,$65,$72,$61,$74,$69 ; "Generating meas sys test waveform."
  F71E: 6E 67 20 6D 65 61 73 20 FCB    $6E,$67,$20,$6D,$65,$61,$73,$20
  F726: 73 79 73 20 74 65 73 74 FCB    $73,$79,$73,$20,$74,$65,$73,$74
  F72E: 20 77 61 76 65 66 6F 72 FCB    $20,$77,$61,$76,$65,$66,$6F,$72
  F736: 6D 2E 00                FCB    $6D,$2E,$00                    
  F739: 55 70 20 3D 20 25 64 20 FCB    $55,$70,$20,$3D,$20,$25,$64,$20 ; "Up = %d (%.2f),   Down = %d (%.2f)"
  F741: 28 25 2E 32 66 29 2C 20 FCB    $28,$25,$2E,$32,$66,$29,$2C,$20
  F749: 20 20 44 6F 77 6E 20 3D FCB    $20,$20,$44,$6F,$77,$6E,$20,$3D
  F751: 20 25 64 20 28 25 2E 32 FCB    $20,$25,$64,$20,$28,$25,$2E,$32
  F759: 66 29 00                FCB    $66,$29,$00                    
  F75C: 43 6F 6E 6E 65 63 74 20 FCB    $43,$6F,$6E,$6E,$65,$63,$74,$20 ; "Connect       mv input, select ENTER to continue"
  F764: 20 20 20 20 20 20 6D 76 FCB    $20,$20,$20,$20,$20,$20,$6D,$76
  F76C: 20 69 6E 70 75 74 2C 20 FCB    $20,$69,$6E,$70,$75,$74,$2C,$20
  F774: 73 65 6C 65 63 74 20 45 FCB    $73,$65,$6C,$65,$63,$74,$20,$45
  F77C: 4E 54 45 52 20 74 6F 20 FCB    $4E,$54,$45,$52,$20,$74,$6F,$20
  F784: 63 6F 6E 74 69 6E 75 65 FCB    $63,$6F,$6E,$74,$69,$6E,$75,$65
  F78C: 00                      FCB    $00                            
  F78D: 49 6E 70 3A 20 20 20 20 FCB    $49,$6E,$70,$3A,$20,$20,$20,$20 ; "Inp:       A:          B:                       "
  F795: 20 20 20 41 3A 20 20 20 FCB    $20,$20,$20,$41,$3A,$20,$20,$20
  F79D: 20 20 20 20 20 20 20 42 FCB    $20,$20,$20,$20,$20,$20,$20,$42
  F7A5: 3A 20 20 20 20 20 20 20 FCB    $3A,$20,$20,$20,$20,$20,$20,$20
  F7AD: 20 20 20 20 20 20 20 20 FCB    $20,$20,$20,$20,$20,$20,$20,$20
  F7B5: 20 20 20 20 20 20 20 20 FCB    $20,$20,$20,$20,$20,$20,$20,$20
  F7BD: 00                      FCB    $00                            
  F7BE: 43 61 6C 69 62 72 61 74 FCB    $43,$61,$6C,$69,$62,$72,$61,$74 ; "Calibration failed, cannot proceed"
  F7C6: 69 6F 6E 20 66 61 69 6C FCB    $69,$6F,$6E,$20,$66,$61,$69,$6C
  F7CE: 65 64 2C 20 63 61 6E 6E FCB    $65,$64,$2C,$20,$63,$61,$6E,$6E
  F7D6: 6F 74 20 70 72 6F 63 65 FCB    $6F,$74,$20,$70,$72,$6F,$63,$65
  F7DE: 65 64 00                FCB    $65,$64,$00                    
  F7E1: 25 64 00                FCB    $25,$64,$00                     ; "%d"
  F7E4: 25 64 00                FCB    $25,$64,$00                     ; "%d"
  F7E7: 25 2E 32 66 00          FCB    $25,$2E,$32,$66,$00             ; "%.2f"
  F7EC: 25 2E 32 66 00          FCB    $25,$2E,$32,$66,$00             ; "%.2f"
  F7F1: 55 50 00                FCB    $55,$50,$00                     ; "UP"
  F7F4: 50 41 53 53 00          FCB    $50,$41,$53,$53,$00             ; "PASS"
  F7F9: 46 41 49 4C 00          FCB    $46,$41,$49,$4C,$00             ; "FAIL"
  F7FE: 25 64 00                FCB    $25,$64,$00                     ; "%d"
  F801: 25 2E 32 66 00          FCB    $25,$2E,$32,$66,$00             ; "%.2f"
  F806: 25 2E 32 66 00          FCB    $25,$2E,$32,$66,$00             ; "%.2f"
  F80B: 44 4F 57 4E 00          FCB    $44,$4F,$57,$4E,$00             ; "DOWN"
  F810: 50 41 53 53 00          FCB    $50,$41,$53,$53,$00             ; "PASS"
  F815: 46 41 49 4C 00          FCB    $46,$41,$49,$4C,$00             ; "FAIL"
  F81A: 56 65 72 69 66 69 63 61 FCB    $56,$65,$72,$69,$66,$69,$63,$61 ; "Verification complete"
  F822: 74 69 6F 6E 20 63 6F 6D FCB    $74,$69,$6F,$6E,$20,$63,$6F,$6D
  F82A: 70 6C 65 74 65 00       FCB    $70,$6C,$65,$74,$65,$00        
  F830: 46 75 6E 63 74 69 6F 6E FCB    $46,$75,$6E,$63,$74,$69,$6F,$6E ; "Functions:"
  F838: 73 3A 00                FCB    $73,$3A,$00                    
  F83B: 31 2E 20 53 65 74 20 64 FCB    $31,$2E,$20,$53,$65,$74,$20,$64 ; "1. Set diag. A/D input and read diag. A/D"
  F843: 69 61 67 2E 20 41 2F 44 FCB    $69,$61,$67,$2E,$20,$41,$2F,$44
  F84B: 20 69 6E 70 75 74 20 61 FCB    $20,$69,$6E,$70,$75,$74,$20,$61
  F853: 6E 64 20 72 65 61 64 20 FCB    $6E,$64,$20,$72,$65,$61,$64,$20
  F85B: 64 69 61 67 2E 20 41 2F FCB    $64,$69,$61,$67,$2E,$20,$41,$2F
  F863: 44 00                   FCB    $44,$00                        
  F865: 32 2E 20 44 69 73 70 6C FCB    $32,$2E,$20,$44,$69,$73,$70,$6C ; "2. Display sampling head eeprom contents"
  F86D: 61 79 20 73 61 6D 70 6C FCB    $61,$79,$20,$73,$61,$6D,$70,$6C
  F875: 69 6E 67 20 68 65 61 64 FCB    $69,$6E,$67,$20,$68,$65,$61,$64
  F87D: 20 65 65 70 72 6F 6D 20 FCB    $20,$65,$65,$70,$72,$6F,$6D,$20
  F885: 63 6F 6E 74 65 6E 74 73 FCB    $63,$6F,$6E,$74,$65,$6E,$74,$73
  F88D: 00                      FCB    $00                            
  F88E: 20 00                   FCB    $20,$00                         ; " "
  F890: 53 65 6C 65 63 74 20 66 FCB    $53,$65,$6C,$65,$63,$74,$20,$66 ; "Select function"
  F898: 75 6E 63 74 69 6F 6E 00 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$00
  F8A0: 31 32 00                FCB    $31,$32,$00                     ; "12"
  F8A3: 44 69 61 67 20 69 6E 70 FCB    $44,$69,$61,$67,$20,$69,$6E,$70 ; "Diag input select register = %02x (hex)"
  F8AB: 75 74 20 73 65 6C 65 63 FCB    $75,$74,$20,$73,$65,$6C,$65,$63
  F8B3: 74 20 72 65 67 69 73 74 FCB    $74,$20,$72,$65,$67,$69,$73,$74
  F8BB: 65 72 20 3D 20 25 30 32 FCB    $65,$72,$20,$3D,$20,$25,$30,$32
  F8C3: 78 20 28 68 65 78 29 00 FCB    $78,$20,$28,$68,$65,$78,$29,$00
  F8CB: 45 6E 74 65 72 20 6E 65 FCB    $45,$6E,$74,$65,$72,$20,$6E,$65 ; "Enter new value for register"
  F8D3: 77 20 76 61 6C 75 65 20 FCB    $77,$20,$76,$61,$6C,$75,$65,$20
  F8DB: 66 6F 72 20 72 65 67 69 FCB    $66,$6F,$72,$20,$72,$65,$67,$69
  F8E3: 73 74 65 72 00          FCB    $73,$74,$65,$72,$00            
  F8E8: 44 69 61 67 20 69 6E 70 FCB    $44,$69,$61,$67,$20,$69,$6E,$70 ; "Diag input select register = %02x (hex)"
  F8F0: 75 74 20 73 65 6C 65 63 FCB    $75,$74,$20,$73,$65,$6C,$65,$63
  F8F8: 74 20 72 65 67 69 73 74 FCB    $74,$20,$72,$65,$67,$69,$73,$74
  F900: 65 72 20 3D 20 25 30 32 FCB    $65,$72,$20,$3D,$20,$25,$30,$32
  F908: 78 20 28 68 65 78 29 00 FCB    $78,$20,$28,$68,$65,$78,$29,$00
  F910: 20 25 30 32 78 00       FCB    $20,$25,$30,$32,$78,$00         ; " %02x"
  F916: 45 6E 74 65 72 20 68 65 FCB    $45,$6E,$74,$65,$72,$20,$68,$65 ; "Enter head number (1 for ch 1/2, 2 for ch 3/4)"
  F91E: 61 64 20 6E 75 6D 62 65 FCB    $61,$64,$20,$6E,$75,$6D,$62,$65
  F926: 72 20 28 31 20 66 6F 72 FCB    $72,$20,$28,$31,$20,$66,$6F,$72
  F92E: 20 63 68 20 31 2F 32 2C FCB    $20,$63,$68,$20,$31,$2F,$32,$2C
  F936: 20 32 20 66 6F 72 20 63 FCB    $20,$32,$20,$66,$6F,$72,$20,$63
  F93E: 68 20 33 2F 34 29 00    FCB    $68,$20,$33,$2F,$34,$29,$00    
  F945: 31 32 00                FCB    $31,$32,$00                     ; "12"
  F948: 25 30 34 78 20 20 00    FCB    $25,$30,$34,$78,$20,$20,$00     ; "%04x  "
  F94F: 43 68 65 63 6B 73 75 6D FCB    $43,$68,$65,$63,$6B,$73,$75,$6D ; "Checksum OK"
  F957: 20 4F 4B 00             FCB    $20,$4F,$4B,$00                
  F95B: 2A 2A 20 43 68 65 63 6B FCB    $2A,$2A,$20,$43,$68,$65,$63,$6B ; "** Checksum error:"
  F963: 73 75 6D 20 65 72 72 6F FCB    $73,$75,$6D,$20,$65,$72,$72,$6F
  F96B: 72 3A 00                FCB    $72,$3A,$00                    
  F96E: 20 20 20 63 61 6C 63 75 FCB    $20,$20,$20,$63,$61,$6C,$63,$75 ; "   calculated = %04x, chksum loc = %04x"
  F976: 6C 61 74 65 64 20 3D 20 FCB    $6C,$61,$74,$65,$64,$20,$3D,$20
  F97E: 25 30 34 78 2C 20 63 68 FCB    $25,$30,$34,$78,$2C,$20,$63,$68
  F986: 6B 73 75 6D 20 6C 6F 63 FCB    $6B,$73,$75,$6D,$20,$6C,$6F,$63
  F98E: 20 3D 20 25 30 34 78 00 FCB    $20,$3D,$20,$25,$30,$34,$78,$00
  F996: 46 75 6E 63 74 69 6F 6E FCB    $46,$75,$6E,$63,$74,$69,$6F,$6E ; "Functions:"
  F99E: 73 3A 00                FCB    $73,$3A,$00                    
  F9A1: 31 2E 20 43 6F 6E 6E 65 FCB    $31,$2E,$20,$43,$6F,$6E,$6E,$65 ; "1. Connect input to acq. channel"
  F9A9: 63 74 20 69 6E 70 75 74 FCB    $63,$74,$20,$69,$6E,$70,$75,$74
  F9B1: 20 74 6F 20 61 63 71 2E FCB    $20,$74,$6F,$20,$61,$63,$71,$2E
  F9B9: 20 63 68 61 6E 6E 65 6C FCB    $20,$63,$68,$61,$6E,$6E,$65,$6C
  F9C1: 00                      FCB    $00                            
  F9C2: 32 2E 20 53 65 74 20 6F FCB    $32,$2E,$20,$53,$65,$74,$20,$6F ; "2. Set offset"
  F9CA: 66 66 73 65 74 00       FCB    $66,$66,$73,$65,$74,$00        
  F9D0: 33 2E 20 53 65 74 20 67 FCB    $33,$2E,$20,$53,$65,$74,$20,$67 ; "3. Set gain"
  F9D8: 61 69 6E 00             FCB    $61,$69,$6E,$00                
  F9DC: 34 2E 20 47 65 6E 65 72 FCB    $34,$2E,$20,$47,$65,$6E,$65,$72 ; "4. Generate strobes"
  F9E4: 61 74 65 20 73 74 72 6F FCB    $61,$74,$65,$20,$73,$74,$72,$6F
  F9EC: 62 65 73 00             FCB    $62,$65,$73,$00                
  F9F0: 35 2E 20 43 6F 6E 73 74 FCB    $35,$2E,$20,$43,$6F,$6E,$73,$74 ; "5. Constant strobe & display A/D output"
  F9F8: 61 6E 74 20 73 74 72 6F FCB    $61,$6E,$74,$20,$73,$74,$72,$6F
  FA00: 62 65 20 26 20 64 69 73 FCB    $62,$65,$20,$26,$20,$64,$69,$73
  FA08: 70 6C 61 79 20 41 2F 44 FCB    $70,$6C,$61,$79,$20,$41,$2F,$44
  FA10: 20 6F 75 74 70 75 74 00 FCB    $20,$6F,$75,$74,$70,$75,$74,$00
  FA18: 36 2E 20 44 69 73 70 6C FCB    $36,$2E,$20,$44,$69,$73,$70,$6C ; "6. Display waveform memory"
  FA20: 61 79 20 77 61 76 65 66 FCB    $61,$79,$20,$77,$61,$76,$65,$66
  FA28: 6F 72 6D 20 6D 65 6D 6F FCB    $6F,$72,$6D,$20,$6D,$65,$6D,$6F
  FA30: 72 79 00                FCB    $72,$79,$00                    
  FA33: 37 2E 20 46 69 6C 6C 20 FCB    $37,$2E,$20,$46,$69,$6C,$6C,$20 ; "7. Fill waveform memory"
  FA3B: 77 61 76 65 66 6F 72 6D FCB    $77,$61,$76,$65,$66,$6F,$72,$6D
  FA43: 20 6D 65 6D 6F 72 79 00 FCB    $20,$6D,$65,$6D,$6F,$72,$79,$00
  FA4B: 20 00                   FCB    $20,$00                         ; " "
  FA4D: 53 65 6C 65 63 74 20 66 FCB    $53,$65,$6C,$65,$63,$74,$20,$66 ; "Select function"
  FA55: 75 6E 63 74 69 6F 6E 00 FCB    $75,$6E,$63,$74,$69,$6F,$6E,$00
  FA5D: 31 32 33 34 35 36 37 00 FCB    $31,$32,$33,$34,$35,$36,$37,$00 ; "1234567"
  FA65: 49 6E 70 75 74 73 3A 00 FCB    $49,$6E,$70,$75,$74,$73,$3A,$00 ; "Inputs:"
  FA6D: 31 2E 20 45 78 74 65 72 FCB    $31,$2E,$20,$45,$78,$74,$65,$72 ; "1. External channel 1"
  FA75: 6E 61 6C 20 63 68 61 6E FCB    $6E,$61,$6C,$20,$63,$68,$61,$6E
  FA7D: 6E 65 6C 20 31 00       FCB    $6E,$65,$6C,$20,$31,$00        
  FA83: 32 2E 20 45 78 74 65 72 FCB    $32,$2E,$20,$45,$78,$74,$65,$72 ; "2. External channel 2"
  FA8B: 6E 61 6C 20 63 68 61 6E FCB    $6E,$61,$6C,$20,$63,$68,$61,$6E
  FA93: 6E 65 6C 20 32 00       FCB    $6E,$65,$6C,$20,$32,$00        
  FA99: 33 2E 20 45 78 74 65 72 FCB    $33,$2E,$20,$45,$78,$74,$65,$72 ; "3. External channel 3"
  FAA1: 6E 61 6C 20 63 68 61 6E FCB    $6E,$61,$6C,$20,$63,$68,$61,$6E
  FAA9: 6E 65 6C 20 33 00       FCB    $6E,$65,$6C,$20,$33,$00        
  FAAF: 34 2E 20 45 78 74 65 72 FCB    $34,$2E,$20,$45,$78,$74,$65,$72 ; "4. External channel 4"
  FAB7: 6E 61 6C 20 63 68 61 6E FCB    $6E,$61,$6C,$20,$63,$68,$61,$6E
  FABF: 6E 65 6C 20 34 00       FCB    $6E,$65,$6C,$20,$34,$00        
  FAC5: 35 2E 20 2B 32 20 76 6F FCB    $35,$2E,$20,$2B,$32,$20,$76,$6F ; "5. +2 volt cal."
  FACD: 6C 74 20 63 61 6C 2E 00 FCB    $6C,$74,$20,$63,$61,$6C,$2E,$00
  FAD5: 36 2E 20 2D 32 20 76 6F FCB    $36,$2E,$20,$2D,$32,$20,$76,$6F ; "6. -2 volt cal."
  FADD: 6C 74 20 63 61 6C 2E 00 FCB    $6C,$74,$20,$63,$61,$6C,$2E,$00
  FAE5: 37 2E 20 2B 31 36 20 6D FCB    $37,$2E,$20,$2B,$31,$36,$20,$6D ; "7. +16 mv cal."
  FAED: 76 20 63 61 6C 2E 00    FCB    $76,$20,$63,$61,$6C,$2E,$00    
  FAF4: 38 2E 20 47 72 6F 75 6E FCB    $38,$2E,$20,$47,$72,$6F,$75,$6E ; "8. Ground"
  FAFC: 64 00                   FCB    $64,$00                        
  FAFE: 20 00                   FCB    $20,$00                         ; " "
  FB00: 53 65 6C 65 63 74 20 69 FCB    $53,$65,$6C,$65,$63,$74,$20,$69 ; "Select input"
  FB08: 6E 70 75 74 00          FCB    $6E,$70,$75,$74,$00            
  FB0D: 31 32 33 34 35 36 37 38 FCB    $31,$32,$33,$34,$35,$36,$37,$38 ; "12345678"
  FB15: 00                      FCB    $00                            
  FB16: 45 6E 74 65 72 20 6D 76 FCB    $45,$6E,$74,$65,$72,$20,$6D,$76 ; "Enter mv"
  FB1E: 00                      FCB    $00                            
  FB1F: 45 6E 74 65 72 20 67 61 FCB    $45,$6E,$74,$65,$72,$20,$67,$61 ; "Enter gain in mv/div"
  FB27: 69 6E 20 69 6E 20 6D 76 FCB    $69,$6E,$20,$69,$6E,$20,$6D,$76
  FB2F: 2F 64 69 76 00          FCB    $2F,$64,$69,$76,$00            
  FB34: 41 63 71 75 69 72 65 20 FCB    $41,$63,$71,$75,$69,$72,$65,$20 ; "Acquire into normal (n) or cal. (c) wfm data area"
  FB3C: 69 6E 74 6F 20 6E 6F 72 FCB    $69,$6E,$74,$6F,$20,$6E,$6F,$72
  FB44: 6D 61 6C 20 28 6E 29 20 FCB    $6D,$61,$6C,$20,$28,$6E,$29,$20
  FB4C: 6F 72 20 63 61 6C 2E 20 FCB    $6F,$72,$20,$63,$61,$6C,$2E,$20
  FB54: 28 63 29 20 77 66 6D 20 FCB    $28,$63,$29,$20,$77,$66,$6D,$20
  FB5C: 64 61 74 61 20 61 72 65 FCB    $64,$61,$74,$61,$20,$61,$72,$65
  FB64: 61 00                   FCB    $61,$00                        
  FB66: 6E 63 00                FCB    $6E,$63,$00                     ; "nc"
  FB69: 4E 75 6D 62 65 72 20 6F FCB    $4E,$75,$6D,$62,$65,$72,$20,$6F ; "Number of strobes"
  FB71: 66 20 73 74 72 6F 62 65 FCB    $66,$20,$73,$74,$72,$6F,$62,$65
  FB79: 73 00                   FCB    $73,$00                        
  FB7B: 43 6F 6E 74 69 6E 75 6F FCB    $43,$6F,$6E,$74,$69,$6E,$75,$6F ; "Continuous (c) or one-shot(o) strobing"
  FB83: 75 73 20 28 63 29 20 6F FCB    $75,$73,$20,$28,$63,$29,$20,$6F
  FB8B: 72 20 6F 6E 65 2D 73 68 FCB    $72,$20,$6F,$6E,$65,$2D,$73,$68
  FB93: 6F 74 28 6F 29 20 73 74 FCB    $6F,$74,$28,$6F,$29,$20,$73,$74
  FB9B: 72 6F 62 69 6E 67 00    FCB    $72,$6F,$62,$69,$6E,$67,$00    
  FBA2: 63 6F 00                FCB    $63,$6F,$00                     ; "co"
  FBA5: 20 25 30 32 78 00       FCB    $20,$25,$30,$32,$78,$00         ; " %02x"
  FBAB: 41 72 65 61 73 20 74 6F FCB    $41,$72,$65,$61,$73,$20,$74,$6F ; "Areas to display:"
  FBB3: 20 64 69 73 70 6C 61 79 FCB    $20,$64,$69,$73,$70,$6C,$61,$79
  FBBB: 3A 00                   FCB    $3A,$00                        
  FBBD: 31 2E 20 4E 6F 72 6D 61 FCB    $31,$2E,$20,$4E,$6F,$72,$6D,$61 ; "1. Normal wfm. data"
  FBC5: 6C 20 77 66 6D 2E 20 64 FCB    $6C,$20,$77,$66,$6D,$2E,$20,$64
  FBCD: 61 74 61 00             FCB    $61,$74,$61,$00                
  FBD1: 32 2E 20 43 61 6C 2E 20 FCB    $32,$2E,$20,$43,$61,$6C,$2E,$20 ; "2. Cal. wfm. data"
  FBD9: 77 66 6D 2E 20 64 61 74 FCB    $77,$66,$6D,$2E,$20,$64,$61,$74
  FBE1: 61 00                   FCB    $61,$00                        
  FBE3: 20 00                   FCB    $20,$00                         ; " "
  FBE5: 45 6E 74 65 72 20 61 72 FCB    $45,$6E,$74,$65,$72,$20,$61,$72 ; "Enter area to display"
  FBED: 65 61 20 74 6F 20 64 69 FCB    $65,$61,$20,$74,$6F,$20,$64,$69
  FBF5: 73 70 6C 61 79 00       FCB    $73,$70,$6C,$61,$79,$00        
  FBFB: 31 32 00                FCB    $31,$32,$00                     ; "12"
  FBFE: 25 30 34 78 3A 00       FCB    $25,$30,$34,$78,$3A,$00         ; "%04x:"
  FC04: 20 25 30 32 78 00       FCB    $20,$25,$30,$32,$78,$00         ; " %02x"
  FC0A: 41 72 65 61 73 20 74 6F FCB    $41,$72,$65,$61,$73,$20,$74,$6F ; "Areas to fill:"
  FC12: 20 66 69 6C 6C 3A 00    FCB    $20,$66,$69,$6C,$6C,$3A,$00    
  FC19: 31 2E 20 4E 6F 72 6D 61 FCB    $31,$2E,$20,$4E,$6F,$72,$6D,$61 ; "1. Normal wfm. data"
  FC21: 6C 20 77 66 6D 2E 20 64 FCB    $6C,$20,$77,$66,$6D,$2E,$20,$64
  FC29: 61 74 61 00             FCB    $61,$74,$61,$00                
  FC2D: 32 2E 20 43 61 6C 2E 20 FCB    $32,$2E,$20,$43,$61,$6C,$2E,$20 ; "2. Cal. wfm. data"
  FC35: 77 66 6D 2E 20 64 61 74 FCB    $77,$66,$6D,$2E,$20,$64,$61,$74
  FC3D: 61 00                   FCB    $61,$00                        
  FC3F: 20 00                   FCB    $20,$00                         ; " "
  FC41: 45 6E 74 65 72 20 61 72 FCB    $45,$6E,$74,$65,$72,$20,$61,$72 ; "Enter area to fill"
  FC49: 65 61 20 74 6F 20 66 69 FCB    $65,$61,$20,$74,$6F,$20,$66,$69
  FC51: 6C 6C 00                FCB    $6C,$6C,$00                    
  FC54: 31 32 00                FCB    $31,$32,$00                     ; "12"
  FC57: 45 6E 74 65 72 20 66 69 FCB    $45,$6E,$74,$65,$72,$20,$66,$69 ; "Enter fill byte (hex)"
  FC5F: 6C 6C 20 62 79 74 65 20 FCB    $6C,$6C,$20,$62,$79,$74,$65,$20
  FC67: 28 68 65 78 29 00       FCB    $28,$68,$65,$78,$29,$00        
  FC6D: 69 6E 66 00             FCB    $69,$6E,$66,$00                 ; "inf"
  FC71: 4E 61 4E 28 30 29 3A 30 FCB    $4E,$61,$4E,$28,$30,$29,$3A,$30 ; "NaN(0):0000"
  FC79: 30 30 30 00             FCB    $30,$30,$30,$00                

; === EPROM Unused Padding (0x3F SWI Fill, 883 bytes) ($FC7D..$FFEF, 883 bytes) ===
  FC7D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FC85: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FC8D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FC95: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FC9D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCA5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCAD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCB5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCBD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCC5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCCD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCD5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCDD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCE5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCED: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCF5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FCFD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD05: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD0D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD15: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD1D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD25: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD2D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD35: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD3D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD45: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD4D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD55: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD5D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD65: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD6D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD75: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD7D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD85: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD8D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD95: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FD9D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDA5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDAD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDB5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDBD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDC5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDCD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDD5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDDD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDE5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDED: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDF5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FDFD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE05: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE0D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE15: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE1D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE25: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE2D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE35: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE3D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE45: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE4D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE55: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE5D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE65: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE6D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE75: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE7D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE85: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE8D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE95: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FE9D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEA5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEAD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEB5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEBD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEC5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FECD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FED5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEDD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEE5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEED: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEF5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FEFD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF05: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF0D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF15: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF1D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF25: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF2D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF35: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF3D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF45: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF4D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF55: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF5D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF65: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF6D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF75: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF7D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF85: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF8D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF95: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FF9D: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFA5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFAD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFB5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFBD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFC5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFCD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFD5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFDD: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFE5: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFED: 3F 3F 3F                FCB    $3F,$3F,$3F                     ; |???|
