; =============================================================================
; Tektronix 11801 Acquisition MPU (ACQM, Board A25) — Bank 1 Disassembly (Part 1)
; File: bank1_main_diag_ipc.asm
; Scope: Bank 1 $83C5..$BA44 (file 0x83C5..0xBA44, 13,952 bytes)
;        Diagnostic IPC Dispatcher & Handlers ($83C5..$8893),
;        Bank 0 Far-Call Wrapper Stubs ($8894..$8B65),
;        acqm_main(), Boot Handshake, Burn-In, Test Runner, FRU Report ($8B66..$9342),
;        All 26 Automated Self-Tests ($9343..$BA44).
; =============================================================================

; @BANK 1

; -------------------------------------------------------------------------
; diag_ipc_dispatch @ $83C5: Dispatch Bank 1 diagnostic IPC opcodes 0x26..0x3B via jump table $EFDC
; -------------------------------------------------------------------------
diag_ipc_dispatch:
  83C5: FC 3C 5A        LDD    $3C5A                ; IPC_RX_LOCAL_BUF
  83C8: 58              ASLB
  83C9: 49              ROLA
  83CA: 8E EF 90        LDX    #$EF90
  83CD: 30 8B           LEAX   D,X
  83CF: EC 84           LDD    ,X
  83D1: 34 06           PSHS   A,B
  83D3: 8E 3C 5A        LDX    #$3C5A               ; IPC_RX_LOCAL_BUF
  83D6: 1F 10           TFR    X,D
  83D8: AD F4           JSR    [,S]
  83DA: 32 62           LEAS   2,S
  83DC: 39              RTS

; -------------------------------------------------------------------------
; cmd_enter_ext_diag @ $83DD: Opcode 0x2B: Enter Extended Diagnostics mode ($45CB = 2)
; -------------------------------------------------------------------------
cmd_enter_ext_diag:
  83DD: 34 06           PSHS   A,B
  83DF: 32 7C           LEAS   -4,S
  83E1: F6 45 CB        LDB    $45CB                ; ACQM_OPERATING_MODE
  83E4: E7 E4           STB    ,S
  83E6: C6 02           LDB    #$02
  83E8: F7 45 CB        STB    $45CB                ; ACQM_OPERATING_MODE
  83EB: CC 00 08        LDD    #$0008
  83EE: ED 61           STD    1,S
  83F0: C6 01           LDB    #$01
  83F2: E7 63           STB    3,S
  83F4: 30 61           LEAX   1,S
  83F6: 34 10           PSHS   X
  83F8: CC 00 02        LDD    #$0002
  83FB: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  83FE: 32 62           LEAS   2,S
  8400: E6 E4           LDB    ,S
  8402: C1 FF           CMPB   #$FF
  8404: 26 08           BNE    $840E
  8406: F6 2B A6        LDB    $2BA6                ; MAILBOX.tx_msg_ready
  8409: 26 FB           BNE    $8406
  840B: BD 93 29        JSR    $9329                ; -> b1_sub_9329
  840E: 32 66           LEAS   6,S
  8410: 39              RTS

; -------------------------------------------------------------------------
; cmd_exit_diag_normal @ $8411: Opcode 0x30: Exit Diagnostics -> Normal Acquisition mode ($45CB = $FF)
; -------------------------------------------------------------------------
cmd_exit_diag_normal:
  8411: 34 06           PSHS   A,B
  8413: C6 FF           LDB    #$FF
  8415: F7 45 CB        STB    $45CB                ; ACQM_OPERATING_MODE
  8418: 32 62           LEAS   2,S
  841A: 39              RTS

; -------------------------------------------------------------------------
; cmd_enter_post_diag @ $841B: Opcode 0x26: Enter Power-On Self-Test mode ($45CB = 1)
; -------------------------------------------------------------------------
cmd_enter_post_diag:
  841B: 34 06           PSHS   A,B
  841D: 32 7C           LEAS   -4,S
  841F: F6 45 CB        LDB    $45CB                ; ACQM_OPERATING_MODE
  8422: E7 E4           STB    ,S
  8424: C6 01           LDB    #$01
  8426: F7 45 CB        STB    $45CB                ; ACQM_OPERATING_MODE
  8429: CC 00 05        LDD    #$0005
  842C: ED 61           STD    1,S
  842E: C6 27           LDB    #$27
  8430: E7 63           STB    3,S
  8432: 30 61           LEAX   1,S
  8434: 34 10           PSHS   X
  8436: CC 00 02        LDD    #$0002
  8439: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  843C: 32 62           LEAS   2,S
  843E: E6 E4           LDB    ,S
  8440: C1 FF           CMPB   #$FF
  8442: 26 08           BNE    $844C
  8444: F6 2B A6        LDB    $2BA6                ; MAILBOX.tx_msg_ready
  8447: 26 FB           BNE    $8444
  8449: BD 93 29        JSR    $9329                ; -> b1_sub_9329
  844C: 32 66           LEAS   6,S
  844E: 39              RTS

; -------------------------------------------------------------------------
; cmd_27_diag_exec_cmd @ $844F: Opcode 0x27: Diagnostic command / console input from Executive
; -------------------------------------------------------------------------
cmd_27_diag_exec_cmd:
  844F: 34 06           PSHS   A,B
  8451: 32 E8 DB        LEAS   -37,S
  8454: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  8457: C4 F7           ANDB   #$F7
  8459: F7 3F 80        STB    $3F80                ; LED_SHADOW
  845C: E7 9F EE 46     STB    [$EE46]
  8460: CC A5 A5        LDD    #$A5A5
  8463: FD 2B 9E        STD    $2B9E
  8466: CC 00 06        LDD    #$0006
  8469: ED E4           STD    ,S
  846B: EC E8 25        LDD    37,S
  846E: C3 00 02        ADDD   #$0002
  8471: ED E8 20        STD    32,S
  8474: 30 62           LEAX   2,S
  8476: AF E8 22        STX    34,S
  8479: 6F E8 24        CLR    36,S
  847C: 20 15           BRA    $8493
  847E: AE E8 20        LDX    32,S
  8481: EC 81           LDD    ,X++
  8483: AF E8 20        STX    32,S
  8486: 43              COMA
  8487: 53              COMB
  8488: AE E8 22        LDX    34,S
  848B: ED 81           STD    ,X++
  848D: AF E8 22        STX    34,S
  8490: 6C E8 24        INC    36,S
  8493: E6 E8 24        LDB    36,S
  8496: 4F              CLRA
  8497: 10 83 00 0F     CMPD   #$000F
  849B: 2D E1           BLT    $847E
  849D: 30 E4           LEAX   ,S
  849F: 34 10           PSHS   X
  84A1: CC 00 10        LDD    #$0010
  84A4: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  84A7: 32 62           LEAS   2,S
  84A9: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  84AC: CA 08           ORB    #$08
  84AE: F7 3F 80        STB    $3F80                ; LED_SHADOW
  84B1: E7 9F EE 46     STB    [$EE46]
  84B5: 32 E8 27        LEAS   39,S
  84B8: 39              RTS

; -------------------------------------------------------------------------
; cmd_28_select_test @ $84B9: Opcode 0x28: Select diagnostic test/group ID
; -------------------------------------------------------------------------
cmd_28_select_test:
  84B9: 34 06           PSHS   A,B
  84BB: 32 7E           LEAS   -2,S
  84BD: AE 62           LDX    2,S
  84BF: EC 02           LDD    2,X
  84C1: BD 81 73        JSR    $8173                ; -> swap_bytes
  84C4: 10 83 00 00     CMPD   #$0000
  84C8: 27 0E           BEQ    $84D8
  84CA: 10 83 00 01     CMPD   #$0001
  84CE: 27 14           BEQ    $84E4
  84D0: 10 83 FF FF     CMPD   #$FFFF
  84D4: 27 08           BEQ    $84DE
  84D6: 20 00           BRA    $84D8
  84D8: C6 07           LDB    #$07
  84DA: E7 E4           STB    ,S
  84DC: 20 0C           BRA    $84EA
  84DE: C6 05           LDB    #$05
  84E0: E7 E4           STB    ,S
  84E2: 20 06           BRA    $84EA
  84E4: C6 04           LDB    #$04
  84E6: E7 E4           STB    ,S
  84E8: 20 00           BRA    $84EA
  84EA: 6F 61           CLR    1,S
  84EC: 20 36           BRA    $8524
  84EE: E6 E4           LDB    ,S
  84F0: 4F              CLRA
  84F1: 34 06           PSHS   A,B
  84F3: E6 63           LDB    3,S
  84F5: 4F              CLRA
  84F6: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  84F9: 32 62           LEAS   2,S
  84FB: CC 20 00        LDD    #$2000
  84FE: 34 06           PSHS   A,B
  8500: E6 63           LDB    3,S
  8502: 4F              CLRA
  8503: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  8506: 32 62           LEAS   2,S
  8508: CC 00 C8        LDD    #$00C8
  850B: 34 06           PSHS   A,B
  850D: E6 63           LDB    3,S
  850F: 4F              CLRA
  8510: BD 89 7D        JSR    $897D                ; -> far_set_gain_stage_and_dac
  8513: 32 62           LEAS   2,S
  8515: CC 00 80        LDD    #$0080
  8518: 34 06           PSHS   A,B
  851A: E6 63           LDB    3,S
  851C: 4F              CLRA
  851D: BD 89 D4        JSR    $89D4                ; -> far_write_dac_mux
  8520: 32 62           LEAS   2,S
  8522: 6C 61           INC    1,S
  8524: E6 61           LDB    1,S
  8526: C1 01           CMPB   #$01
  8528: 23 C4           BLS    $84EE
  852A: CC 00 01        LDD    #$0001
  852D: 34 06           PSHS   A,B
  852F: CC 00 08        LDD    #$0008
  8532: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  8535: 32 62           LEAS   2,S
  8537: CC 00 01        LDD    #$0001
  853A: 34 06           PSHS   A,B
  853C: CC 00 04        LDD    #$0004
  853F: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  8542: 32 62           LEAS   2,S
  8544: E6 9F EE 1A     LDB    [$EE1A]
  8548: C4 FE           ANDB   #$FE
  854A: E7 9F EE 1A     STB    [$EE1A]
  854E: C6 01           LDB    #$01
  8550: E7 9F EE 22     STB    [$EE22]
  8554: 32 64           LEAS   4,S
  8556: 39              RTS

; -------------------------------------------------------------------------
; cmd_29_run_selected @ $8557: Opcode 0x29: Run selected self-test or exerciser
; -------------------------------------------------------------------------
cmd_29_run_selected:
  8557: 34 06           PSHS   A,B
  8559: 32 75           LEAS   -11,S
  855B: CC 00 07        LDD    #$0007
  855E: ED E4           STD    ,S
  8560: C6 01           LDB    #$01
  8562: E7 62           STB    2,S
  8564: 6F 63           CLR    3,S
  8566: 6F 64           CLR    4,S
  8568: 6F 65           CLR    5,S
  856A: C6 30           LDB    #$30
  856C: E7 66           STB    6,S
  856E: C6 01           LDB    #$01
  8570: E7 67           STB    7,S
  8572: 20 79           BRA    $85ED
  8574: E6 67           LDB    7,S
  8576: 86 0D           LDA    #$0D
  8578: 3D              MUL
  8579: 8E 42 7D        LDX    #$427D               ; DIAG_RESULT_TABLE[64]
  857C: E6 8B           LDB    D,X
  857E: E7 6A           STB    10,S
  8580: C1 30           CMPB   #$30
  8582: 27 67           BEQ    $85EB
  8584: C1 3F           CMPB   #$3F
  8586: 27 63           BEQ    $85EB
  8588: C6 01           LDB    #$01
  858A: E7 68           STB    8,S
  858C: 20 4D           BRA    $85DB
  858E: 6F 69           CLR    9,S
  8590: 20 41           BRA    $85D3
  8592: E6 69           LDB    9,S
  8594: 4F              CLRA
  8595: 34 06           PSHS   A,B
  8597: E6 6A           LDB    10,S
  8599: 86 0B           LDA    #$0B
  859B: 3D              MUL
  859C: C3 EE 6A        ADDD   #$EE6A
  859F: E3 E1           ADDD   ,S++
  85A1: 8E 00 02        LDX    #$0002
  85A4: 30 8B           LEAX   D,X
  85A6: E6 84           LDB    ,X
  85A8: E1 67           CMPB   7,S
  85AA: 26 25           BNE    $85D1
  85AC: E6 68           LDB    8,S
  85AE: E7 64           STB    4,S
  85B0: E6 69           LDB    9,S
  85B2: CB 01           ADDB   #$01
  85B4: E7 65           STB    5,S
  85B6: E6 67           LDB    7,S
  85B8: 86 0D           LDA    #$0D
  85BA: 3D              MUL
  85BB: 8E 42 7D        LDX    #$427D               ; DIAG_RESULT_TABLE[64]
  85BE: E6 8B           LDB    D,X
  85C0: E7 66           STB    6,S
  85C2: 30 E4           LEAX   ,S
  85C4: 34 10           PSHS   X
  85C6: CC 00 04        LDD    #$0004
  85C9: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  85CC: 32 62           LEAS   2,S
  85CE: 32 6D           LEAS   13,S
  85D0: 39              RTS
  85D1: 6C 69           INC    9,S
  85D3: E6 69           LDB    9,S
  85D5: C1 08           CMPB   #$08
  85D7: 25 B9           BCS    $8592
  85D9: 6C 68           INC    8,S
  85DB: E6 68           LDB    8,S
  85DD: 86 0B           LDA    #$0B
  85DF: 3D              MUL
  85E0: 8E EE 6A        LDX    #$EE6A
  85E3: EC 8B           LDD    D,X
  85E5: 10 83 00 00     CMPD   #$0000
  85E9: 26 A3           BNE    $858E
  85EB: 6C 67           INC    7,S
  85ED: E6 67           LDB    7,S
  85EF: C1 40           CMPB   #$40
  85F1: 23 81           BLS    $8574
  85F3: 30 E4           LEAX   ,S
  85F5: 34 10           PSHS   X
  85F7: CC 00 04        LDD    #$0004
  85FA: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  85FD: 32 62           LEAS   2,S
  85FF: 32 6D           LEAS   13,S
  8601: 39              RTS

; -------------------------------------------------------------------------
; cmd_2A_stop_test @ $8602: Opcode 0x2A: Stop running diagnostic loop
; -------------------------------------------------------------------------
cmd_2A_stop_test:
  8602: 34 06           PSHS   A,B
  8604: EC E4           LDD    ,S
  8606: 17 FD D4        LBSR   $83DD                ; -> cmd_enter_ext_diag
  8609: 32 62           LEAS   2,S
  860B: 39              RTS

; -------------------------------------------------------------------------
; cmd_2C_loop_mode @ $860C: Opcode 0x2C: Set diagnostic loop mode
; -------------------------------------------------------------------------
cmd_2C_loop_mode:
  860C: 34 06           PSHS   A,B
  860E: C6 01           LDB    #$01
  8610: F7 42 7C        STB    $427C
  8613: 32 62           LEAS   2,S
  8615: 39              RTS

; -------------------------------------------------------------------------
; cmd_2D_loop_on_fail @ $8616: Opcode 0x2D: Set loop-until-fail mode
; -------------------------------------------------------------------------
cmd_2D_loop_on_fail:
  8616: 34 06           PSHS   A,B
  8618: C6 01           LDB    #$01
  861A: F7 42 79        STB    $4279
  861D: 32 62           LEAS   2,S
  861F: 39              RTS

; -------------------------------------------------------------------------
; cmd_2E_get_tree @ $8620: Opcode 0x2E: Request diagnostic group/test tree
; -------------------------------------------------------------------------
cmd_2E_get_tree:
  8620: 34 06           PSHS   A,B
  8622: AE E4           LDX    ,S
  8624: E6 03           LDB    3,X
  8626: F7 45 CA        STB    $45CA
  8629: E6 04           LDB    4,X
  862B: F7 45 D6        STB    $45D6
  862E: E6 05           LDB    5,X
  8630: F7 42 7B        STB    $427B
  8633: C6 01           LDB    #$01
  8635: F7 45 CD        STB    $45CD
  8638: 32 62           LEAS   2,S
  863A: 39              RTS

; -------------------------------------------------------------------------
; cmd_2F_clear_results @ $863B: Opcode 0x2F: Clear diagnostic test result table
; -------------------------------------------------------------------------
cmd_2F_clear_results:
  863B: 34 06           PSHS   A,B
  863D: C6 01           LDB    #$01
  863F: F7 41 98        STB    $4198
  8642: 32 62           LEAS   2,S
  8644: 39              RTS

; -------------------------------------------------------------------------
; cmd_31_abort_exerciser @ $8645: Opcode 0x31: Abort active interactive exerciser
; -------------------------------------------------------------------------
cmd_31_abort_exerciser:
  8645: 34 06           PSHS   A,B
  8647: C6 01           LDB    #$01
  8649: F7 45 D5        STB    $45D5
  864C: 32 62           LEAS   2,S
  864E: 39              RTS

; -------------------------------------------------------------------------
; cmd_32_step_exerciser @ $864F: Opcode 0x32: Single-step exerciser
; -------------------------------------------------------------------------
cmd_32_step_exerciser:
  864F: 34 06           PSHS   A,B
  8651: C6 01           LDB    #$01
  8653: F7 45 D5        STB    $45D5
  8656: 32 62           LEAS   2,S
  8658: 39              RTS

; -------------------------------------------------------------------------
; cmd_33_read_mem_word @ $8659: Opcode 0x33: Diagnostic read 16-bit memory/MMIO word
; -------------------------------------------------------------------------
cmd_33_read_mem_word:
  8659: 34 06           PSHS   A,B
  865B: 32 7A           LEAS   -6,S
  865D: AE 66           LDX    6,S
  865F: EC 04           LDD    4,X
  8661: EE 02           LDU    2,X
  8663: ED 62           STD    2,S
  8665: EF E4           STU    ,S
  8667: EC E4           LDD    ,S
  8669: ED 64           STD    4,S
  866B: EC 62           LDD    2,S
  866D: BD 81 73        JSR    $8173                ; -> swap_bytes
  8670: ED E4           STD    ,S
  8672: EC 64           LDD    4,S
  8674: BD 81 73        JSR    $8173                ; -> swap_bytes
  8677: ED 62           STD    2,S
  8679: EC 62           LDD    2,S
  867B: EE E4           LDU    ,S
  867D: FD 45 D0        STD    $45D0
  8680: FF 45 CE        STU    $45CE
  8683: C6 01           LDB    #$01
  8685: F7 45 D5        STB    $45D5
  8688: 32 68           LEAS   8,S
  868A: 39              RTS

; -------------------------------------------------------------------------
; cmd_34_write_mem_byte @ $868B: Opcode 0x34: Diagnostic write 8-bit memory/MMIO byte
; -------------------------------------------------------------------------
cmd_34_write_mem_byte:
  868B: 34 06           PSHS   A,B
  868D: AE E4           LDX    ,S
  868F: E6 02           LDB    2,X
  8691: F7 45 CE        STB    $45CE
  8694: C6 01           LDB    #$01
  8696: F7 45 D5        STB    $45D5
  8699: 32 62           LEAS   2,S
  869B: 39              RTS

; -------------------------------------------------------------------------
; cmd_35_read_mem_byte @ $869C: Opcode 0x35: Diagnostic read 8-bit memory/MMIO byte
; -------------------------------------------------------------------------
cmd_35_read_mem_byte:
  869C: 34 06           PSHS   A,B
  869E: AE E4           LDX    ,S
  86A0: EC 02           LDD    2,X
  86A2: BD 81 73        JSR    $8173                ; -> swap_bytes
  86A5: FD 45 CE        STD    $45CE
  86A8: C6 01           LDB    #$01
  86AA: F7 45 D5        STB    $45D5
  86AD: 32 62           LEAS   2,S
  86AF: 39              RTS

; -------------------------------------------------------------------------
; cmd_36_write_mem_word @ $86B0: Opcode 0x36: Diagnostic write 16-bit memory/MMIO word
; -------------------------------------------------------------------------
cmd_36_write_mem_word:
  86B0: 34 06           PSHS   A,B
  86B2: 32 7A           LEAS   -6,S
  86B4: AE 66           LDX    6,S
  86B6: EC 04           LDD    4,X
  86B8: EE 02           LDU    2,X
  86BA: ED 62           STD    2,S
  86BC: EF E4           STU    ,S
  86BE: EC E4           LDD    ,S
  86C0: ED 64           STD    4,S
  86C2: EC 62           LDD    2,S
  86C4: BD 81 73        JSR    $8173                ; -> swap_bytes
  86C7: ED E4           STD    ,S
  86C9: EC 64           LDD    4,S
  86CB: BD 81 73        JSR    $8173                ; -> swap_bytes
  86CE: ED 62           STD    2,S
  86D0: EC 62           LDD    2,S
  86D2: EE E4           LDU    ,S
  86D4: FD 45 D0        STD    $45D0
  86D7: FF 45 CE        STU    $45CE
  86DA: C6 01           LDB    #$01
  86DC: F7 45 D5        STB    $45D5
  86DF: 32 68           LEAS   8,S
  86E1: 39              RTS

; -------------------------------------------------------------------------
; cmd_37_get_fru_report @ $86E2: Opcode 0x37: Request probable failing FRU list
; -------------------------------------------------------------------------
cmd_37_get_fru_report:
  86E2: 34 06           PSHS   A,B
  86E4: AE E4           LDX    ,S
  86E6: EC 02           LDD    2,X
  86E8: BD 81 73        JSR    $8173                ; -> swap_bytes
  86EB: FD 45 CE        STD    $45CE
  86EE: C6 01           LDB    #$01
  86F0: F7 45 D5        STB    $45D5
  86F3: 32 62           LEAS   2,S
  86F5: 39              RTS

; -------------------------------------------------------------------------
; cmd_38_set_diag_param @ $86F6: Opcode 0x38: Set diagnostic test parameter
; -------------------------------------------------------------------------
cmd_38_set_diag_param:
  86F6: 34 06           PSHS   A,B
  86F8: 32 7A           LEAS   -6,S
  86FA: AE 66           LDX    6,S
  86FC: EC 04           LDD    4,X
  86FE: EE 02           LDU    2,X
  8700: ED 62           STD    2,S
  8702: EF E4           STU    ,S
  8704: EC E4           LDD    ,S
  8706: ED 64           STD    4,S
  8708: EC 62           LDD    2,S
  870A: BD 81 73        JSR    $8173                ; -> swap_bytes
  870D: ED E4           STD    ,S
  870F: EC 64           LDD    4,S
  8711: BD 81 73        JSR    $8173                ; -> swap_bytes
  8714: ED 62           STD    2,S
  8716: EC 62           LDD    2,S
  8718: EE E4           LDU    ,S
  871A: FD 45 D0        STD    $45D0
  871D: FF 45 CE        STU    $45CE
  8720: C6 01           LDB    #$01
  8722: F7 45 D5        STB    $45D5
  8725: 32 68           LEAS   8,S
  8727: 39              RTS

; -------------------------------------------------------------------------
; cmd_39_get_diag_result @ $8728: Opcode 0x39: Query single test result record
; -------------------------------------------------------------------------
cmd_39_get_diag_result:
  8728: 34 06           PSHS   A,B
  872A: AE E4           LDX    ,S
  872C: E6 02           LDB    2,X
  872E: F7 45 CE        STB    $45CE
  8731: C6 01           LDB    #$01
  8733: F7 45 D5        STB    $45D5
  8736: 32 62           LEAS   2,S
  8738: 39              RTS

; -------------------------------------------------------------------------
; cmd_3A_set_console_key @ $8739: Opcode 0x3A: Deliver interactive console keystroke
; -------------------------------------------------------------------------
cmd_3A_set_console_key:
  8739: 34 06           PSHS   A,B
  873B: F6 45 D4        LDB    $45D4
  873E: 26 13           BNE    $8753
  8740: AE E4           LDX    ,S
  8742: E6 04           LDB    4,X
  8744: F7 45 CC        STB    $45CC
  8747: E6 05           LDB    5,X
  8749: F7 42 7A        STB    $427A
  874C: C6 01           LDB    #$01
  874E: F7 45 D4        STB    $45D4
  8751: 20 05           BRA    $8758
  8753: C6 01           LDB    #$01
  8755: F7 42 79        STB    $4279
  8758: 32 62           LEAS   2,S
  875A: 39              RTS

; -------------------------------------------------------------------------
; cmd_3B_console_line_rx @ $875B: Opcode 0x3B: Deliver interactive console text line
; -------------------------------------------------------------------------
cmd_3B_console_line_rx:
  875B: 34 06           PSHS   A,B
  875D: 32 E8 E2        LEAS   -30,S
  8760: AE E8 1E        LDX    30,S
  8763: EC 88 12        LDD    18,X
  8766: EE 88 10        LDU    16,X
  8769: BD 93 02        JSR    $9302                ; -> swap_float32
  876C: ED E8 1C        STD    28,S
  876F: AE E8 1E        LDX    30,S
  8772: EC 04           LDD    4,X
  8774: BD 81 73        JSR    $8173                ; -> swap_bytes
  8777: ED 7E           STD    -2,S
  8779: 10 27 00 88     LBEQ   $8805
  877D: AE E8 1E        LDX    30,S
  8780: EC 08           LDD    8,X
  8782: BD 81 73        JSR    $8173                ; -> swap_bytes
  8785: ED 7E           STD    -2,S
  8787: 27 3D           BEQ    $87C6
  8789: AE E8 1E        LDX    30,S
  878C: EC 0E           LDD    14,X
  878E: EE 0C           LDU    12,X
  8790: BD 93 02        JSR    $9302                ; -> swap_float32
  8793: ED E8 12        STD    18,S
  8796: 30 62           LEAX   2,S
  8798: AF E8 14        STX    20,S
  879B: 5F              CLRB
  879C: 4F              CLRA
  879D: ED E8 1A        STD    26,S
  87A0: 20 18           BRA    $87BA
  87A2: AE E8 12        LDX    18,S
  87A5: E6 80           LDB    ,X+
  87A7: AF E8 12        STX    18,S
  87AA: AE E8 14        LDX    20,S
  87AD: E7 80           STB    ,X+
  87AF: AF E8 14        STX    20,S
  87B2: 6C E8 1B        INC    27,S
  87B5: 26 03           BNE    $87BA
  87B7: 6C E8 1A        INC    26,S
  87BA: EC E8 1C        LDD    28,S
  87BD: 10 A3 E8 1A     CMPD   26,S
  87C1: 22 DF           BHI    $87A2
  87C3: 16 00 B9        LBRA   $887F
  87C6: AE E8 1E        LDX    30,S
  87C9: EC 0E           LDD    14,X
  87CB: EE 0C           LDU    12,X
  87CD: BD 93 02        JSR    $9302                ; -> swap_float32
  87D0: ED E8 16        STD    22,S
  87D3: 30 62           LEAX   2,S
  87D5: AF E8 18        STX    24,S
  87D8: 5F              CLRB
  87D9: 4F              CLRA
  87DA: ED E8 1A        STD    26,S
  87DD: 20 1B           BRA    $87FA
  87DF: AE E8 16        LDX    22,S
  87E2: EC 81           LDD    ,X++
  87E4: AF E8 16        STX    22,S
  87E7: BD 81 73        JSR    $8173                ; -> swap_bytes
  87EA: AE E8 18        LDX    24,S
  87ED: ED 81           STD    ,X++
  87EF: AF E8 18        STX    24,S
  87F2: 6C E8 1B        INC    27,S
  87F5: 26 03           BNE    $87FA
  87F7: 6C E8 1A        INC    26,S
  87FA: EC E8 1C        LDD    28,S
  87FD: 10 A3 E8 1A     CMPD   26,S
  8801: 22 DC           BHI    $87DF
  8803: 20 7A           BRA    $887F
  8805: AE E8 1E        LDX    30,S
  8808: EC 08           LDD    8,X
  880A: BD 81 73        JSR    $8173                ; -> swap_bytes
  880D: ED 7E           STD    -2,S
  880F: 27 38           BEQ    $8849
  8811: AE E8 1E        LDX    30,S
  8814: EC 0E           LDD    14,X
  8816: EE 0C           LDU    12,X
  8818: BD 93 02        JSR    $9302                ; -> swap_float32
  881B: ED E8 12        STD    18,S
  881E: 5F              CLRB
  881F: 4F              CLRA
  8820: ED E8 1A        STD    26,S
  8823: 20 19           BRA    $883E
  8825: AE E8 1E        LDX    30,S
  8828: EC 88 14        LDD    20,X
  882B: BD 81 73        JSR    $8173                ; -> swap_bytes
  882E: AE E8 12        LDX    18,S
  8831: E7 80           STB    ,X+
  8833: AF E8 12        STX    18,S
  8836: 6C E8 1B        INC    27,S
  8839: 26 03           BNE    $883E
  883B: 6C E8 1A        INC    26,S
  883E: EC E8 1C        LDD    28,S
  8841: 10 A3 E8 1A     CMPD   26,S
  8845: 22 DE           BHI    $8825
  8847: 20 36           BRA    $887F
  8849: AE E8 1E        LDX    30,S
  884C: EC 0E           LDD    14,X
  884E: EE 0C           LDU    12,X
  8850: BD 93 02        JSR    $9302                ; -> swap_float32
  8853: ED E8 16        STD    22,S
  8856: 5F              CLRB
  8857: 4F              CLRA
  8858: ED E8 1A        STD    26,S
  885B: 20 19           BRA    $8876
  885D: AE E8 1E        LDX    30,S
  8860: EC 88 14        LDD    20,X
  8863: BD 81 73        JSR    $8173                ; -> swap_bytes
  8866: AE E8 16        LDX    22,S
  8869: ED 81           STD    ,X++
  886B: AF E8 16        STX    22,S
  886E: 6C E8 1B        INC    27,S
  8871: 26 03           BNE    $8876
  8873: 6C E8 1A        INC    26,S
  8876: EC E8 1C        LDD    28,S
  8879: 10 A3 E8 1A     CMPD   26,S
  887D: 22 DE           BHI    $885D
  887F: CC 00 18        LDD    #$0018
  8882: ED E4           STD    ,S
  8884: 30 E4           LEAX   ,S
  8886: 34 10           PSHS   X
  8888: CC 00 09        LDD    #$0009
  888B: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  888E: 32 62           LEAS   2,S
  8890: 32 E8 20        LEAS   32,S
  8893: 39              RTS

; -------------------------------------------------------------------------
; far_firq_stub @ $8894: Far-call ID 0 -> Bank 0 firq_handler
; -------------------------------------------------------------------------
far_firq_stub:
  8894: 5F              CLRB
  8895: 4F              CLRA
  8896: 34 06           PSHS   A,B
  8898: BD 80 A8        JSR    $80A8                ; -> far_call
  889B: 32 62           LEAS   2,S
  889D: 39              RTS

; -------------------------------------------------------------------------
; far_irq_stub @ $889E: Far-call ID 1 -> Bank 0 irq_handler
; -------------------------------------------------------------------------
far_irq_stub:
  889E: 5F              CLRB
  889F: 4F              CLRA
  88A0: 34 06           PSHS   A,B
  88A2: CC 00 01        LDD    #$0001
  88A5: BD 80 A8        JSR    $80A8                ; -> far_call
  88A8: 32 62           LEAS   2,S
  88AA: 39              RTS

; -------------------------------------------------------------------------
; far_nmi_stub @ $88AB: Far-call ID 2 -> Bank 0 nmi_handler
; -------------------------------------------------------------------------
far_nmi_stub:
  88AB: 5F              CLRB
  88AC: 4F              CLRA
  88AD: 34 06           PSHS   A,B
  88AF: CC 00 02        LDD    #$0002
  88B2: BD 80 A8        JSR    $80A8                ; -> far_call
  88B5: 32 62           LEAS   2,S
  88B7: 39              RTS

; -------------------------------------------------------------------------
; far_exec_irq_ack @ $88B8: Far-call ID 3 -> Bank 0 exec_irq_ack
; -------------------------------------------------------------------------
far_exec_irq_ack:
  88B8: 5F              CLRB
  88B9: 4F              CLRA
  88BA: 34 06           PSHS   A,B
  88BC: CC 00 03        LDD    #$0003
  88BF: BD 80 A8        JSR    $80A8                ; -> far_call
  88C2: 32 62           LEAS   2,S
  88C4: 39              RTS

; -------------------------------------------------------------------------
; far_exec_int_trigger @ $88C5: Far-call ID 4 -> Bank 0 exec_int_trigger
; -------------------------------------------------------------------------
far_exec_int_trigger:
  88C5: 34 04           PSHS   B
  88C7: E6 E4           LDB    ,S
  88C9: 4F              CLRA
  88CA: 34 06           PSHS   A,B
  88CC: CC 00 01        LDD    #$0001
  88CF: 34 06           PSHS   A,B
  88D1: CC 00 04        LDD    #$0004
  88D4: BD 80 A8        JSR    $80A8                ; -> far_call
  88D7: 32 64           LEAS   4,S
  88D9: 32 61           LEAS   1,S
  88DB: 39              RTS

; -------------------------------------------------------------------------
; far_read_all_head_eeproms @ $88DC: Far-call ID 5 -> Bank 0 read_all_head_eeproms
; -------------------------------------------------------------------------
far_read_all_head_eeproms:
  88DC: 5F              CLRB
  88DD: 4F              CLRA
  88DE: 34 06           PSHS   A,B
  88E0: CC 00 05        LDD    #$0005
  88E3: BD 80 A8        JSR    $80A8                ; -> far_call
  88E6: 32 62           LEAS   2,S
  88E8: 39              RTS

; -------------------------------------------------------------------------
; far_load_fpga_bitstream @ $88E9: Far-call ID 6 -> Bank 0 load_fpga_bitstream
; -------------------------------------------------------------------------
far_load_fpga_bitstream:
  88E9: 5F              CLRB
  88EA: 4F              CLRA
  88EB: 34 06           PSHS   A,B
  88ED: CC 00 06        LDD    #$0006
  88F0: BD 80 A8        JSR    $80A8                ; -> far_call
  88F3: 32 62           LEAS   2,S
  88F5: 39              RTS

; -------------------------------------------------------------------------
; far_init_acq_hw_defaults @ $88F6: Far-call ID 7 -> Bank 0 init_acq_hw_defaults
; -------------------------------------------------------------------------
far_init_acq_hw_defaults:
  88F6: 5F              CLRB
  88F7: 4F              CLRA
  88F8: 34 06           PSHS   A,B
  88FA: CC 00 07        LDD    #$0007
  88FD: BD 80 A8        JSR    $80A8                ; -> far_call
  8900: 32 62           LEAS   2,S
  8902: 39              RTS

; -------------------------------------------------------------------------
; far_init_cal_state @ $8903: Far-call ID 8 -> Bank 0 init_cal_state
; -------------------------------------------------------------------------
far_init_cal_state:
  8903: 5F              CLRB
  8904: 4F              CLRA
  8905: 34 06           PSHS   A,B
  8907: CC 00 08        LDD    #$0008
  890A: BD 80 A8        JSR    $80A8                ; -> far_call
  890D: 32 62           LEAS   2,S
  890F: 39              RTS

; -------------------------------------------------------------------------
; far_init_cmd_tables @ $8910: Far-call ID 9 -> Bank 0 init_cmd_tables
; -------------------------------------------------------------------------
far_init_cmd_tables:
  8910: 5F              CLRB
  8911: 4F              CLRA
  8912: 34 06           PSHS   A,B
  8914: CC 00 09        LDD    #$0009
  8917: BD 80 A8        JSR    $80A8                ; -> far_call
  891A: 32 62           LEAS   2,S
  891C: 39              RTS

; -------------------------------------------------------------------------
; far_ipc_send_msg @ $891D: Far-call ID 10 -> Bank 0 ipc_send_msg
; -------------------------------------------------------------------------
far_ipc_send_msg:
  891D: 34 04           PSHS   B
  891F: EC 63           LDD    3,S
  8921: 34 06           PSHS   A,B
  8923: E6 62           LDB    2,S
  8925: 4F              CLRA
  8926: 34 06           PSHS   A,B
  8928: CC 00 02        LDD    #$0002
  892B: 34 06           PSHS   A,B
  892D: CC 00 0A        LDD    #$000A
  8930: BD 80 A8        JSR    $80A8                ; -> far_call
  8933: 32 66           LEAS   6,S
  8935: 32 61           LEAS   1,S
  8937: 39              RTS

; -------------------------------------------------------------------------
; far_read_acq_status @ $8938: Far-call ID 11 -> Bank 0 read_acq_status
; -------------------------------------------------------------------------
far_read_acq_status:
  8938: 5F              CLRB
  8939: 4F              CLRA
  893A: 34 06           PSHS   A,B
  893C: CC 00 0B        LDD    #$000B
  893F: BD 80 A8        JSR    $80A8                ; -> far_call
  8942: 32 62           LEAS   2,S
  8944: 39              RTS

; -------------------------------------------------------------------------
; far_set_acq_ctrl_bits @ $8945: Far-call ID 12 -> Bank 0 set_acq_ctrl_bits
; -------------------------------------------------------------------------
far_set_acq_ctrl_bits:
  8945: 34 04           PSHS   B
  8947: E6 64           LDB    4,S
  8949: 4F              CLRA
  894A: 34 06           PSHS   A,B
  894C: E6 62           LDB    2,S
  894E: 4F              CLRA
  894F: 34 06           PSHS   A,B
  8951: CC 00 02        LDD    #$0002
  8954: 34 06           PSHS   A,B
  8956: CC 00 0C        LDD    #$000C
  8959: BD 80 A8        JSR    $80A8                ; -> far_call
  895C: 32 66           LEAS   6,S
  895E: 32 61           LEAS   1,S
  8960: 39              RTS

; -------------------------------------------------------------------------
; far_set_input_mux @ $8961: Far-call ID 13 -> Bank 0 set_input_mux
; -------------------------------------------------------------------------
far_set_input_mux:
  8961: 34 04           PSHS   B
  8963: E6 64           LDB    4,S
  8965: 4F              CLRA
  8966: 34 06           PSHS   A,B
  8968: E6 62           LDB    2,S
  896A: 4F              CLRA
  896B: 34 06           PSHS   A,B
  896D: CC 00 02        LDD    #$0002
  8970: 34 06           PSHS   A,B
  8972: CC 00 0D        LDD    #$000D
  8975: BD 80 A8        JSR    $80A8                ; -> far_call
  8978: 32 66           LEAS   6,S
  897A: 32 61           LEAS   1,S
  897C: 39              RTS

; -------------------------------------------------------------------------
; far_set_gain_stage_and_dac @ $897D: Far-call ID 14 -> Bank 0 set_gain_stage_and_dac
; -------------------------------------------------------------------------
far_set_gain_stage_and_dac:
  897D: 34 04           PSHS   B
  897F: E6 64           LDB    4,S
  8981: 4F              CLRA
  8982: 34 06           PSHS   A,B
  8984: E6 62           LDB    2,S
  8986: 4F              CLRA
  8987: 34 06           PSHS   A,B
  8989: CC 00 02        LDD    #$0002
  898C: 34 06           PSHS   A,B
  898E: CC 00 0E        LDD    #$000E
  8991: BD 80 A8        JSR    $80A8                ; -> far_call
  8994: 32 66           LEAS   6,S
  8996: 32 61           LEAS   1,S
  8998: 39              RTS

; -------------------------------------------------------------------------
; far_set_head_strobe_dac @ $8999: Far-call ID 15 -> Bank 0 set_head_strobe_dac
; -------------------------------------------------------------------------
far_set_head_strobe_dac:
  8999: 34 04           PSHS   B
  899B: EC 63           LDD    3,S
  899D: 34 06           PSHS   A,B
  899F: E6 62           LDB    2,S
  89A1: 4F              CLRA
  89A2: 34 06           PSHS   A,B
  89A4: CC 00 02        LDD    #$0002
  89A7: 34 06           PSHS   A,B
  89A9: CC 00 0F        LDD    #$000F
  89AC: BD 80 A8        JSR    $80A8                ; -> far_call
  89AF: 32 66           LEAS   6,S
  89B1: 32 61           LEAS   1,S
  89B3: 39              RTS

; -------------------------------------------------------------------------
; far_set_oscor_dac @ $89B4: Far-call ID 16 -> Bank 0 set_oscor_dac
; -------------------------------------------------------------------------
far_set_oscor_dac:
  89B4: 34 04           PSHS   B
  89B6: E6 66           LDB    6,S
  89B8: 4F              CLRA
  89B9: 34 06           PSHS   A,B
  89BB: EC 65           LDD    5,S
  89BD: 34 06           PSHS   A,B
  89BF: E6 64           LDB    4,S
  89C1: 4F              CLRA
  89C2: 34 06           PSHS   A,B
  89C4: CC 00 03        LDD    #$0003
  89C7: 34 06           PSHS   A,B
  89C9: CC 00 10        LDD    #$0010
  89CC: BD 80 A8        JSR    $80A8                ; -> far_call
  89CF: 32 68           LEAS   8,S
  89D1: 32 61           LEAS   1,S
  89D3: 39              RTS

; -------------------------------------------------------------------------
; far_write_dac_mux @ $89D4: Far-call ID 17 -> Bank 0 write_dac_mux
; -------------------------------------------------------------------------
far_write_dac_mux:
  89D4: 34 04           PSHS   B
  89D6: E6 64           LDB    4,S
  89D8: 4F              CLRA
  89D9: 34 06           PSHS   A,B
  89DB: E6 62           LDB    2,S
  89DD: 4F              CLRA
  89DE: 34 06           PSHS   A,B
  89E0: CC 00 02        LDD    #$0002
  89E3: 34 06           PSHS   A,B
  89E5: CC 00 11        LDD    #$0011
  89E8: BD 80 A8        JSR    $80A8                ; -> far_call
  89EB: 32 66           LEAS   6,S
  89ED: 32 61           LEAS   1,S
  89EF: 39              RTS

; -------------------------------------------------------------------------
; far_set_meas_filter_slope @ $89F0: Far-call ID 18 -> Bank 0 set_meas_filter_slope
; -------------------------------------------------------------------------
far_set_meas_filter_slope:
  89F0: 34 04           PSHS   B
  89F2: E6 64           LDB    4,S
  89F4: 4F              CLRA
  89F5: 34 06           PSHS   A,B
  89F7: E6 62           LDB    2,S
  89F9: 4F              CLRA
  89FA: 34 06           PSHS   A,B
  89FC: CC 00 02        LDD    #$0002
  89FF: 34 06           PSHS   A,B
  8A01: CC 00 12        LDD    #$0012
  8A04: BD 80 A8        JSR    $80A8                ; -> far_call
  8A07: 32 66           LEAS   6,S
  8A09: 32 61           LEAS   1,S
  8A0B: 39              RTS

; -------------------------------------------------------------------------
; far_read_wfm_dot_count @ $8A0C: Far-call ID 19 -> Bank 0 read_wfm_dot_count
; -------------------------------------------------------------------------
far_read_wfm_dot_count:
  8A0C: 34 04           PSHS   B
  8A0E: E6 E4           LDB    ,S
  8A10: 4F              CLRA
  8A11: 34 06           PSHS   A,B
  8A13: CC 00 01        LDD    #$0001
  8A16: 34 06           PSHS   A,B
  8A18: CC 00 13        LDD    #$0013
  8A1B: BD 80 A8        JSR    $80A8                ; -> far_call
  8A1E: 32 64           LEAS   4,S
  8A20: 32 61           LEAS   1,S
  8A22: 39              RTS

; -------------------------------------------------------------------------
; far_eeprom_read_word @ $8A23: Far-call ID 20 -> Bank 0 eeprom_read_word
; -------------------------------------------------------------------------
far_eeprom_read_word:
  8A23: 34 06           PSHS   A,B
  8A25: EC 64           LDD    4,S
  8A27: 34 06           PSHS   A,B
  8A29: EC 62           LDD    2,S
  8A2B: 34 06           PSHS   A,B
  8A2D: CC 00 02        LDD    #$0002
  8A30: 34 06           PSHS   A,B
  8A32: CC 00 14        LDD    #$0014
  8A35: BD 80 A8        JSR    $80A8                ; -> far_call
  8A38: 32 66           LEAS   6,S
  8A3A: 32 62           LEAS   2,S
  8A3C: 39              RTS

; -------------------------------------------------------------------------
; far_eeprom_write_word @ $8A3D: Far-call ID 21 -> Bank 0 eeprom_write_word
; -------------------------------------------------------------------------
far_eeprom_write_word:
  8A3D: 34 06           PSHS   A,B
  8A3F: EC 66           LDD    6,S
  8A41: 34 06           PSHS   A,B
  8A43: EC 66           LDD    6,S
  8A45: 34 06           PSHS   A,B
  8A47: EC 64           LDD    4,S
  8A49: 34 06           PSHS   A,B
  8A4B: CC 00 02        LDD    #$0002
  8A4E: 34 06           PSHS   A,B
  8A50: CC 00 15        LDD    #$0015
  8A53: BD 80 A8        JSR    $80A8                ; -> far_call
  8A56: 32 68           LEAS   8,S
  8A58: 32 62           LEAS   2,S
  8A5A: 39              RTS

; -------------------------------------------------------------------------
; far_swi_stub @ $8A5B: Far-call ID 22 -> Bank 0 swi_handler
; -------------------------------------------------------------------------
far_swi_stub:
  8A5B: 5F              CLRB
  8A5C: 4F              CLRA
  8A5D: 34 06           PSHS   A,B
  8A5F: CC 00 16        LDD    #$0016
  8A62: BD 80 A8        JSR    $80A8                ; -> far_call
  8A65: 32 62           LEAS   2,S
  8A67: 39              RTS

; -------------------------------------------------------------------------
; far_cal_exerciser_menu @ $8A68: Far-call ID 23 -> Bank 0 cal_exerciser_menu (Test 21: Calibration)
; -------------------------------------------------------------------------
far_cal_exerciser_menu:
  8A68: 34 06           PSHS   A,B
  8A6A: EC E4           LDD    ,S
  8A6C: 34 06           PSHS   A,B
  8A6E: CC 00 01        LDD    #$0001
  8A71: 34 06           PSHS   A,B
  8A73: CC 00 17        LDD    #$0017
  8A76: BD 80 A8        JSR    $80A8                ; -> far_call
  8A79: 32 64           LEAS   4,S
  8A7B: 32 62           LEAS   2,S
  8A7D: 39              RTS

; -------------------------------------------------------------------------
; far_cal_dispatch_part @ $8A7E: Far-call ID 25 -> Bank 0 cal_dispatch_part
; -------------------------------------------------------------------------
far_cal_dispatch_part:
  8A7E: 34 04           PSHS   B
  8A80: E6 E4           LDB    ,S
  8A82: 4F              CLRA
  8A83: 34 06           PSHS   A,B
  8A85: CC 00 01        LDD    #$0001
  8A88: 34 06           PSHS   A,B
  8A8A: CC 00 19        LDD    #$0019
  8A8D: BD 80 A8        JSR    $80A8                ; -> far_call
  8A90: 32 64           LEAS   4,S
  8A92: 32 61           LEAS   1,S
  8A94: 39              RTS

; -------------------------------------------------------------------------
; far_cal_run_all_channels @ $8A95: Far-call ID 26 -> Bank 0 cal_run_all_channels
; -------------------------------------------------------------------------
far_cal_run_all_channels:
  8A95: 5F              CLRB
  8A96: 4F              CLRA
  8A97: 34 06           PSHS   A,B
  8A99: CC 00 1A        LDD    #$001A
  8A9C: BD 80 A8        JSR    $80A8                ; -> far_call
  8A9F: 32 62           LEAS   2,S
  8AA1: 39              RTS

; -------------------------------------------------------------------------
; far_eeprom_ewen @ $8AA2: Far-call ID 27 -> Bank 0 eeprom_ewen
; -------------------------------------------------------------------------
far_eeprom_ewen:
  8AA2: 34 06           PSHS   A,B
  8AA4: EC E4           LDD    ,S
  8AA6: 34 06           PSHS   A,B
  8AA8: CC 00 01        LDD    #$0001
  8AAB: 34 06           PSHS   A,B
  8AAD: CC 00 1B        LDD    #$001B
  8AB0: BD 80 A8        JSR    $80A8                ; -> far_call
  8AB3: 32 64           LEAS   4,S
  8AB5: 32 62           LEAS   2,S
  8AB7: 39              RTS

; -------------------------------------------------------------------------
; far_eeprom_ewds @ $8AB8: Far-call ID 28 -> Bank 0 eeprom_ewds
; -------------------------------------------------------------------------
far_eeprom_ewds:
  8AB8: 34 06           PSHS   A,B
  8ABA: EC E4           LDD    ,S
  8ABC: 34 06           PSHS   A,B
  8ABE: CC 00 01        LDD    #$0001
  8AC1: 34 06           PSHS   A,B
  8AC3: CC 00 1C        LDD    #$001C
  8AC6: BD 80 A8        JSR    $80A8                ; -> far_call
  8AC9: 32 64           LEAS   4,S
  8ACB: 32 62           LEAS   2,S
  8ACD: 39              RTS

; -------------------------------------------------------------------------
; fatal_blink_leds_b1 @ $8ACE: Bank 1 fatal error trap: blink all 8 LEDs ($6810) forever
; -------------------------------------------------------------------------
fatal_blink_leds_b1:
  8ACE: 32 7E           LEAS   -2,S
  8AD0: 6F 9F EE 46     CLR    [$EE46]
  8AD4: 5F              CLRB
  8AD5: 4F              CLRA
  8AD6: ED E4           STD    ,S
  8AD8: 20 06           BRA    $8AE0
  8ADA: 6C 61           INC    1,S
  8ADC: 26 02           BNE    $8AE0
  8ADE: 6C E4           INC    ,S
  8AE0: EC E4           LDD    ,S
  8AE2: 10 83 27 10     CMPD   #$2710
  8AE6: 2D F2           BLT    $8ADA
  8AE8: C6 FF           LDB    #$FF
  8AEA: E7 9F EE 46     STB    [$EE46]
  8AEE: 5F              CLRB
  8AEF: 4F              CLRA
  8AF0: ED E4           STD    ,S
  8AF2: 20 06           BRA    $8AFA
  8AF4: 6C 61           INC    1,S
  8AF6: 26 02           BNE    $8AFA
  8AF8: 6C E4           INC    ,S
  8AFA: EC E4           LDD    ,S
  8AFC: 10 83 27 10     CMPD   #$2710
  8B00: 2D F2           BLT    $8AF4
  8B02: 20 CC           BRA    $8AD0

; -------------------------------------------------------------------------
; b1_sub_8B04 @ $8B04: Bank 1 subroutine @ $8B04
; -------------------------------------------------------------------------
b1_sub_8B04:
  8B04: 34 04           PSHS   B
  8B06: 32 7E           LEAS   -2,S
  8B08: E6 62           LDB    2,S
  8B0A: 86 02           LDA    #$02
  8B0C: 3D              MUL
  8B0D: 8E EE 32        LDX    #$EE32
  8B10: EC 8B           LDD    D,X
  8B12: ED E4           STD    ,S
  8B14: EC 65           LDD    5,S
  8B16: ED F4           STD    [,S]
  8B18: C6 01           LDB    #$01
  8B1A: AE E4           LDX    ,S
  8B1C: E7 02           STB    2,X
  8B1E: 32 63           LEAS   3,S
  8B20: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_8B21 @ $8B21: Bank 1 subroutine @ $8B21
; -------------------------------------------------------------------------
b1_sub_8B21:
  8B21: 34 04           PSHS   B
  8B23: 32 7E           LEAS   -2,S
  8B25: E6 62           LDB    2,S
  8B27: 86 02           LDA    #$02
  8B29: 3D              MUL
  8B2A: 8E EE 36        LDX    #$EE36
  8B2D: EC 8B           LDD    D,X
  8B2F: ED E4           STD    ,S
  8B31: EC 65           LDD    5,S
  8B33: ED F4           STD    [,S]
  8B35: C6 01           LDB    #$01
  8B37: AE E4           LDX    ,S
  8B39: E7 02           STB    2,X
  8B3B: 32 63           LEAS   3,S
  8B3D: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_8B3E @ $8B3E: Bank 1 subroutine @ $8B3E
; -------------------------------------------------------------------------
b1_sub_8B3E:
  8B3E: 34 06           PSHS   A,B
  8B40: 32 7E           LEAS   -2,S
  8B42: 5F              CLRB
  8B43: 4F              CLRA
  8B44: ED E4           STD    ,S
  8B46: 20 0C           BRA    $8B54
  8B48: C6 01           LDB    #$01
  8B4A: E7 9F EE 26     STB    [$EE26]
  8B4E: 6C 61           INC    1,S
  8B50: 26 02           BNE    $8B54
  8B52: 6C E4           INC    ,S
  8B54: EC 62           LDD    2,S
  8B56: 10 A3 E4        CMPD   ,S
  8B59: 22 ED           BHI    $8B48
  8B5B: 32 64           LEAS   4,S
  8B5D: 39              RTS
  8B5E: 17 FF 6D        LBSR   $8ACE                ; -> fatal_blink_leds_b1
  8B61: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_8B62 @ $8B62: Bank 1 subroutine @ $8B62
; -------------------------------------------------------------------------
b1_sub_8B62:
  8B62: 17 FF 69        LBSR   $8ACE                ; -> fatal_blink_leds_b1
  8B65: 39              RTS

; -------------------------------------------------------------------------
; acqm_main @ $8B66: Bank 1 C main(): jumpers, Exec handshake, FPGA load, HW init, diag/normal loop
; -------------------------------------------------------------------------
acqm_main:
  8B66: 34 04           PSHS   B
  8B68: 32 78           LEAS   -8,S
  8B6A: E6 9F EE 46     LDB    [$EE46]
  8B6E: 53              COMB
  8B6F: C4 01           ANDB   #$01
  8B71: F7 42 13        STB    $4213                ; BYPASS_EXEC_FLAG
  8B74: E6 9F EE 46     LDB    [$EE46]
  8B78: 53              COMB
  8B79: C4 08           ANDB   #$08
  8B7B: F7 45 D2        STB    $45D2                ; BURNIN_MODE_FLAG
  8B7E: C6 F8           LDB    #$F8
  8B80: F7 3F 80        STB    $3F80                ; LED_SHADOW
  8B83: E7 9F EE 46     STB    [$EE46]
  8B87: BE EE 4C        LDX    $EE4C
  8B8A: 6F 04           CLR    4,X
  8B8C: 5F              CLRB
  8B8D: E7 9F EE 4C     STB    [$EE4C]
  8B91: C6 80           LDB    #$80
  8B93: F7 41 EF        STB    $41EF                ; CUR_ROM_BANK_SHADOW
  8B96: 8E 3C E0        LDX    #$3CE0               ; BANK_STACK_TOP
  8B99: BF 3F 7C        STX    $3F7C                ; BANK_STACK_PTR
  8B9C: E6 68           LDB    8,S
  8B9E: C1 FF           CMPB   #$FF
  8BA0: 10 27 00 A5     LBEQ   $8C49
  8BA4: 7F 45 CB        CLR    $45CB                ; ACQM_OPERATING_MODE
  8BA7: 8E 3F D2        LDX    #$3FD2
  8BAA: AF 66           STX    6,S
  8BAC: EC F8 06        LDD    [6,S]
  8BAF: ED 63           STD    3,S
  8BB1: E6 02           LDB    2,X
  8BB3: E7 65           STB    5,S
  8BB5: 8E 8D 12        LDX    #$8D12               ; boot_handshake_irq_isr
  8BB8: AF F8 06        STX    [6,S]
  8BBB: C6 80           LDB    #$80
  8BBD: AE 66           LDX    6,S
  8BBF: E7 02           STB    2,X
  8BC1: F6 42 13        LDB    $4213                ; BYPASS_EXEC_FLAG
  8BC4: 26 50           BNE    $8C16
  8BC6: F6 45 D2        LDB    $45D2                ; BURNIN_MODE_FLAG
  8BC9: 26 4B           BNE    $8C16
  8BCB: 17 00 F0        LBSR   $8CBE                ; -> exec_boot_handshake
  8BCE: E7 62           STB    2,S
  8BD0: 7F 45 D3        CLR    $45D3
  8BD3: BD 81 5A        JSR    $815A                ; -> enable_irq
  8BD6: F6 45 D3        LDB    $45D3
  8BD9: 27 FB           BEQ    $8BD6
  8BDB: BD 81 60        JSR    $8160                ; -> disable_irq
  8BDE: E6 62           LDB    2,S
  8BE0: 26 09           BNE    $8BEB
  8BE2: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  8BE5: 10 83 DC FE     CMPD   #$DCFE
  8BE9: 26 17           BNE    $8C02
  8BEB: E6 62           LDB    2,S
  8BED: 27 08           BEQ    $8BF7
  8BEF: C6 F0           LDB    #$F0
  8BF1: E7 9F EE 46     STB    [$EE46]
  8BF5: 20 06           BRA    $8BFD
  8BF7: C6 E0           LDB    #$E0
  8BF9: E7 9F EE 46     STB    [$EE46]
  8BFD: 17 00 BE        LBSR   $8CBE                ; -> exec_boot_handshake
  8C00: 20 FB           BRA    $8BFD
  8C02: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  8C05: 10 83 34 12     CMPD   #$3412
  8C09: 27 0B           BEQ    $8C16
  8C0B: C6 F3           LDB    #$F3
  8C0D: F7 3F 80        STB    $3F80                ; LED_SHADOW
  8C10: E7 9F EE 46     STB    [$EE46]
  8C14: 20 FE           BRA    $8C14
  8C16: C6 FF           LDB    #$FF
  8C18: F7 3F 80        STB    $3F80                ; LED_SHADOW
  8C1B: E7 9F EE 46     STB    [$EE46]
  8C1F: C6 FF           LDB    #$FF
  8C21: F7 2B A4        STB    $2BA4                ; MAILBOX.rx_cmd_pending
  8C24: EC 63           LDD    3,S
  8C26: ED F8 06        STD    [6,S]
  8C29: E6 65           LDB    5,S
  8C2B: AE 66           LDX    6,S
  8C2D: E7 02           STB    2,X
  8C2F: BD 88 DC        JSR    $88DC                ; -> far_read_all_head_eeproms
  8C32: 5F              CLRB
  8C33: 4F              CLRA
  8C34: ED E4           STD    ,S
  8C36: 20 06           BRA    $8C3E
  8C38: 6C 61           INC    1,S
  8C3A: 26 02           BNE    $8C3E
  8C3C: 6C E4           INC    ,S
  8C3E: EC E4           LDD    ,S
  8C40: 10 83 13 88     CMPD   #$1388
  8C44: 25 F2           BCS    $8C38
  8C46: BD 88 E9        JSR    $88E9                ; -> far_load_fpga_bitstream
  8C49: BD 88 F6        JSR    $88F6                ; -> far_init_acq_hw_defaults
  8C4C: 17 00 D7        LBSR   $8D26                ; -> init_diag_results
  8C4F: BD 89 03        JSR    $8903                ; -> far_init_cal_state
  8C52: F6 45 D2        LDB    $45D2                ; BURNIN_MODE_FLAG
  8C55: 27 03           BEQ    $8C5A
  8C57: 17 00 FC        LBSR   $8D56                ; -> burnin_loop
  8C5A: BD 89 10        JSR    $8910                ; -> far_init_cmd_tables
  8C5D: 10 83 00 00     CMPD   #$0000
  8C61: 27 03           BEQ    $8C66
  8C63: BD 8B 62        JSR    $8B62                ; -> b1_sub_8B62
  8C66: CC 00 08        LDD    #$0008
  8C69: FD 3D 75        STD    $3D75                ; EXEC_INT_ENABLE_MASK
  8C6C: 7F 2B A4        CLR    $2BA4                ; MAILBOX.rx_cmd_pending
  8C6F: BD 81 5A        JSR    $815A                ; -> enable_irq
  8C72: F6 42 13        LDB    $4213                ; BYPASS_EXEC_FLAG
  8C75: 27 05           BEQ    $8C7C
  8C77: C6 FF           LDB    #$FF
  8C79: F7 45 CB        STB    $45CB                ; ACQM_OPERATING_MODE
  8C7C: F6 45 CB        LDB    $45CB                ; ACQM_OPERATING_MODE
  8C7F: 27 FB           BEQ    $8C7C
  8C81: C1 01           CMPB   #$01
  8C83: 26 0A           BNE    $8C8F
  8C85: 17 01 92        LBSR   $8E1A                ; -> run_all_self_tests
  8C88: F6 45 CB        LDB    $45CB                ; ACQM_OPERATING_MODE
  8C8B: C1 01           CMPB   #$01
  8C8D: 27 F9           BEQ    $8C88
  8C8F: F6 45 CB        LDB    $45CB                ; ACQM_OPERATING_MODE
  8C92: C1 02           CMPB   #$02
  8C94: 27 02           BEQ    $8C98
  8C96: 20 1A           BRA    $8CB2
  8C98: F6 42 7C        LDB    $427C
  8C9B: 27 03           BEQ    $8CA0
  8C9D: 17 02 1E        LBSR   $8EBE                ; -> send_diag_tree
  8CA0: F6 45 D4        LDB    $45D4
  8CA3: 27 03           BEQ    $8CA8
  8CA5: 17 05 8E        LBSR   $9236                ; -> report_failing_frus
  8CA8: F6 45 CD        LDB    $45CD
  8CAB: 27 E2           BEQ    $8C8F
  8CAD: 17 04 36        LBSR   $90E6                ; -> run_single_test
  8CB0: 20 DD           BRA    $8C8F
  8CB2: CC 00 50        LDD    #$0050
  8CB5: BD 81 26        JSR    $8126                ; -> set_cc_reg
  8CB8: BD 83 B4        JSR    $83B4                ; -> enter_bank0_normal_mode
  8CBB: 32 69           LEAS   9,S
  8CBD: 39              RTS

; -------------------------------------------------------------------------
; exec_boot_handshake @ $8CBE: Wait Exec IRQ, bitwise-invert 35 words at $2BA2, pulse $6C10
; -------------------------------------------------------------------------
exec_boot_handshake:
  8CBE: 32 7A           LEAS   -6,S
  8CC0: 7F 45 D3        CLR    $45D3
  8CC3: BD 81 5A        JSR    $815A                ; -> enable_irq
  8CC6: F6 45 D3        LDB    $45D3
  8CC9: 27 FB           BEQ    $8CC6
  8CCB: BD 81 60        JSR    $8160                ; -> disable_irq
  8CCE: 6F 64           CLR    4,S
  8CD0: 8E 2B A2        LDX    #$2BA2               ; MAILBOX.status_flags
  8CD3: AF E4           STX    ,S
  8CD5: 8E F0 08        LDX    #$F008
  8CD8: AF 62           STX    2,S
  8CDA: 6F 65           CLR    5,S
  8CDC: 20 22           BRA    $8D00
  8CDE: EC F4           LDD    [,S]
  8CE0: 10 A3 F8 02     CMPD   [2,S]
  8CE4: 27 04           BEQ    $8CEA
  8CE6: C6 01           LDB    #$01
  8CE8: E7 64           STB    4,S
  8CEA: EC F4           LDD    [,S]
  8CEC: 43              COMA
  8CED: 53              COMB
  8CEE: ED F4           STD    [,S]
  8CF0: EC E4           LDD    ,S
  8CF2: C3 00 02        ADDD   #$0002
  8CF5: ED E4           STD    ,S
  8CF7: EC 62           LDD    2,S
  8CF9: C3 00 02        ADDD   #$0002
  8CFC: ED 62           STD    2,S
  8CFE: 6C 65           INC    5,S
  8D00: E6 65           LDB    5,S
  8D02: C1 23           CMPB   #$23
  8D04: 25 D8           BCS    $8CDE
  8D06: CC 00 01        LDD    #$0001
  8D09: BD 88 C5        JSR    $88C5                ; -> far_exec_int_trigger
  8D0C: E6 64           LDB    4,S
  8D0E: 4F              CLRA
  8D0F: 32 66           LEAS   6,S
  8D11: 39              RTS

; -------------------------------------------------------------------------
; boot_handshake_irq_isr @ $8D12: Temporary IRQ handler during Executive boot handshake
; -------------------------------------------------------------------------
boot_handshake_irq_isr:
  8D12: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  8D15: 84 00           ANDA   #$00
  8D17: C4 40           ANDB   #$40
  8D19: ED 7E           STD    -2,S
  8D1B: 27 08           BEQ    $8D25
  8D1D: C6 01           LDB    #$01
  8D1F: F7 45 D3        STB    $45D3
  8D22: BD 88 B8        JSR    $88B8                ; -> far_exec_irq_ack
  8D25: 39              RTS

; -------------------------------------------------------------------------
; init_diag_results @ $8D26: Clear 64 x 13-byte diagnostic result records at $427D to '0' (PASS)
; -------------------------------------------------------------------------
init_diag_results:
  8D26: 32 7F           LEAS   -1,S
  8D28: 7F 42 79        CLR    $4279
  8D2B: 5F              CLRB
  8D2C: F7 42 7C        STB    $427C
  8D2F: 7F 45 D4        CLR    $45D4
  8D32: 6F E4           CLR    ,S
  8D34: 20 10           BRA    $8D46
  8D36: E6 E4           LDB    ,S
  8D38: 86 0D           LDA    #$0D
  8D3A: 3D              MUL
  8D3B: 8E 42 7D        LDX    #$427D               ; DIAG_RESULT_TABLE[64]
  8D3E: 30 8B           LEAX   D,X
  8D40: C6 30           LDB    #$30
  8D42: E7 84           STB    ,X
  8D44: 6C E4           INC    ,S
  8D46: E6 E4           LDB    ,S
  8D48: C1 40           CMPB   #$40
  8D4A: 23 EA           BLS    $8D36
  8D4C: 7F 41 98        CLR    $4198
  8D4F: 5F              CLRB
  8D50: F7 45 CD        STB    $45CD
  8D53: 32 61           LEAS   1,S
  8D55: 39              RTS

; -------------------------------------------------------------------------
; burnin_loop @ $8D56: Board jumper ($45D2) continuous RAM & register burn-in loop
; -------------------------------------------------------------------------
burnin_loop:
  8D56: 32 7A           LEAS   -6,S
  8D58: C6 CC           LDB    #$CC
  8D5A: E7 9F EE 18     STB    [$EE18]
  8D5E: E6 9F EE 1A     LDB    [$EE1A]
  8D62: C4 FD           ANDB   #$FD
  8D64: E7 9F EE 1A     STB    [$EE1A]
  8D68: C6 FF           LDB    #$FF
  8D6A: E7 62           STB    2,S
  8D6C: E7 9F EE 46     STB    [$EE46]
  8D70: E6 9F EE 46     LDB    [$EE46]
  8D74: 53              COMB
  8D75: C4 02           ANDB   #$02
  8D77: 5D              TSTB
  8D78: 27 06           BEQ    $8D80
  8D7A: C6 01           LDB    #$01
  8D7C: E7 9F EE 3E     STB    [$EE3E]
  8D80: E6 9F EE 1C     LDB    [$EE1C]
  8D84: C4 40           ANDB   #$40
  8D86: 5D              TSTB
  8D87: 27 06           BEQ    $8D8F
  8D89: C6 01           LDB    #$01
  8D8B: E7 9F EE 40     STB    [$EE40]
  8D8F: E6 62           LDB    2,S
  8D91: C4 FE           ANDB   #$FE
  8D93: E7 62           STB    2,S
  8D95: E7 9F EE 46     STB    [$EE46]
  8D99: 5F              CLRB
  8D9A: 4F              CLRA
  8D9B: ED E4           STD    ,S
  8D9D: 20 08           BRA    $8DA7
  8D9F: AE E4           LDX    ,S
  8DA1: E6 80           LDB    ,X+
  8DA3: AF E4           STX    ,S
  8DA5: E7 63           STB    3,S
  8DA7: EC E4           LDD    ,S
  8DA9: 10 83 5F FF     CMPD   #$5FFF
  8DAD: 23 F0           BLS    $8D9F
  8DAF: 8E 2C 48        LDX    #$2C48
  8DB2: AF E4           STX    ,S
  8DB4: 20 0A           BRA    $8DC0
  8DB6: E6 61           LDB    1,S
  8DB8: E7 F4           STB    [,S]
  8DBA: 6C 61           INC    1,S
  8DBC: 26 02           BNE    $8DC0
  8DBE: 6C E4           INC    ,S
  8DC0: EC E4           LDD    ,S
  8DC2: 10 83 5F 9B     CMPD   #$5F9B
  8DC6: 23 EE           BLS    $8DB6
  8DC8: 8E 2C 48        LDX    #$2C48
  8DCB: AF E4           STX    ,S
  8DCD: 20 16           BRA    $8DE5
  8DCF: E6 61           LDB    1,S
  8DD1: E1 F4           CMPB   [,S]
  8DD3: 27 0A           BEQ    $8DDF
  8DD5: E6 62           LDB    2,S
  8DD7: C4 FD           ANDB   #$FD
  8DD9: E7 62           STB    2,S
  8DDB: E7 9F EE 46     STB    [$EE46]
  8DDF: 6C 61           INC    1,S
  8DE1: 26 02           BNE    $8DE5
  8DE3: 6C E4           INC    ,S
  8DE5: EC E4           LDD    ,S
  8DE7: 10 83 5F 9B     CMPD   #$5F9B
  8DEB: 23 E2           BLS    $8DCF
  8DED: E6 62           LDB    2,S
  8DEF: CA 01           ORB    #$01
  8DF1: E7 62           STB    2,S
  8DF3: E7 9F EE 46     STB    [$EE46]
  8DF7: C6 01           LDB    #$01
  8DF9: E7 9F EE 22     STB    [$EE22]
  8DFD: 5F              CLRB
  8DFE: 4F              CLRA
  8DFF: ED 64           STD    4,S
  8E01: 20 0C           BRA    $8E0F
  8E03: C6 01           LDB    #$01
  8E05: E7 9F EE 26     STB    [$EE26]
  8E09: 6C 65           INC    5,S
  8E0B: 26 02           BNE    $8E0F
  8E0D: 6C 64           INC    4,S
  8E0F: EC 64           LDD    4,S
  8E11: 10 83 0A 00     CMPD   #$0A00
  8E15: 25 EC           BCS    $8E03
  8E17: 16 FF 56        LBRA   $8D70

; -------------------------------------------------------------------------
; run_all_self_tests @ $8E1A: Execute all automated self-tests (type=0x01) in DIAG_TESTS[]
; -------------------------------------------------------------------------
run_all_self_tests:
  8E1A: 32 7D           LEAS   -3,S
  8E1C: C6 01           LDB    #$01
  8E1E: E7 E4           STB    ,S
  8E20: 16 00 86        LBRA   $8EA9
  8E23: E6 E4           LDB    ,S
  8E25: 86 05           LDA    #$05
  8E27: 3D              MUL
  8E28: C3 EE CD        ADDD   #$EECD
  8E2B: 8E 00 04        LDX    #$0004
  8E2E: 30 8B           LEAX   D,X
  8E30: E6 84           LDB    ,X
  8E32: C1 01           CMPB   #$01
  8E34: 26 71           BNE    $8EA7
  8E36: E6 E4           LDB    ,S
  8E38: 86 05           LDA    #$05
  8E3A: 3D              MUL
  8E3B: C3 EE CD        ADDD   #$EECD
  8E3E: 8E 00 02        LDX    #$0002
  8E41: 30 8B           LEAX   D,X
  8E43: EC 84           LDD    ,X
  8E45: 10 83 00 00     CMPD   #$0000
  8E49: 27 5C           BEQ    $8EA7
  8E4B: E6 E4           LDB    ,S
  8E4D: 86 0D           LDA    #$0D
  8E4F: 3D              MUL
  8E50: C3 42 7D        ADDD   #$427D               ; DIAG_RESULT_TABLE[64]
  8E53: ED 61           STD    1,S
  8E55: C6 30           LDB    #$30
  8E57: E7 F8 01        STB    [1,S]
  8E5A: CC 00 00        LDD    #$0000
  8E5D: CE 00 00        LDU    #$0000
  8E60: AE 61           LDX    1,S
  8E62: ED 03           STD    3,X
  8E64: EF 01           STU    1,X
  8E66: CC 00 00        LDD    #$0000
  8E69: CE 00 00        LDU    #$0000
  8E6C: AE 61           LDX    1,S
  8E6E: ED 07           STD    7,X
  8E70: EF 05           STU    5,X
  8E72: CC 00 00        LDD    #$0000
  8E75: CE 00 00        LDU    #$0000
  8E78: AE 61           LDX    1,S
  8E7A: ED 0B           STD    11,X
  8E7C: EF 09           STU    9,X
  8E7E: C6 FB           LDB    #$FB
  8E80: F7 3F 80        STB    $3F80                ; LED_SHADOW
  8E83: E7 9F EE 46     STB    [$EE46]
  8E87: E6 E4           LDB    ,S
  8E89: 86 05           LDA    #$05
  8E8B: 3D              MUL
  8E8C: C3 EE CD        ADDD   #$EECD
  8E8F: 8E 00 02        LDX    #$0002
  8E92: 30 8B           LEAX   D,X
  8E94: EC 84           LDD    ,X
  8E96: 34 06           PSHS   A,B
  8E98: EC 63           LDD    3,S
  8E9A: AD F4           JSR    [,S]
  8E9C: 32 62           LEAS   2,S
  8E9E: C6 FF           LDB    #$FF
  8EA0: F7 3F 80        STB    $3F80                ; LED_SHADOW
  8EA3: E7 9F EE 46     STB    [$EE46]
  8EA7: 6C E4           INC    ,S
  8EA9: E6 E4           LDB    ,S
  8EAB: 86 05           LDA    #$05
  8EAD: 3D              MUL
  8EAE: 8E EE CD        LDX    #$EECD
  8EB1: EC 8B           LDD    D,X
  8EB3: 10 83 00 00     CMPD   #$0000
  8EB7: 10 26 FF 68     LBNE   $8E23
  8EBB: 32 63           LEAS   3,S
  8EBD: 39              RTS

; -------------------------------------------------------------------------
; send_diag_tree @ $8EBE: Transmit diagnostic group/test hierarchy and results to Executive
; -------------------------------------------------------------------------
send_diag_tree:
  8EBE: 32 E8 A7        LEAS   -89,S
  8EC1: 7F 42 7C        CLR    $427C
  8EC4: CC 00 09        LDD    #$0009
  8EC7: ED E4           STD    ,S
  8EC9: C6 01           LDB    #$01
  8ECB: E7 62           STB    2,S
  8ECD: C6 48           LDB    #$48
  8ECF: E7 63           STB    3,S
  8ED1: C6 01           LDB    #$01
  8ED3: E7 64           STB    4,S
  8ED5: 30 E4           LEAX   ,S
  8ED7: 34 10           PSHS   X
  8ED9: CC 00 03        LDD    #$0003
  8EDC: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  8EDF: 32 62           LEAS   2,S
  8EE1: 17 01 F9        LBSR   $90DD                ; -> b1_sub_90DD
  8EE4: CC 00 09        LDD    #$0009
  8EE7: ED 65           STD    5,S
  8EE9: C6 01           LDB    #$01
  8EEB: E7 67           STB    7,S
  8EED: C6 44           LDB    #$44
  8EEF: E7 68           STB    8,S
  8EF1: CC 00 01        LDD    #$0001
  8EF4: BD 81 73        JSR    $8173                ; -> swap_bytes
  8EF7: ED 69           STD    9,S
  8EF9: 5F              CLRB
  8EFA: 4F              CLRA
  8EFB: BD 81 73        JSR    $8173                ; -> swap_bytes
  8EFE: ED 6B           STD    11,S
  8F00: 5F              CLRB
  8F01: 4F              CLRA
  8F02: ED 6D           STD    13,S
  8F04: CC 00 00        LDD    #$0000
  8F07: CE 00 00        LDU    #$0000
  8F0A: ED E8 11        STD    17,S
  8F0D: EF 6F           STU    15,S
  8F0F: CC FF FF        LDD    #$FFFF
  8F12: CE 00 00        LDU    #$0000
  8F15: 17 03 EA        LBSR   $9302                ; -> swap_float32
  8F18: ED E8 15        STD    21,S
  8F1B: EF E8 13        STU    19,S
  8F1E: CC 00 00        LDD    #$0000
  8F21: CE 00 00        LDU    #$0000
  8F24: ED E8 19        STD    25,S
  8F27: EF E8 17        STU    23,S
  8F2A: CC 00 00        LDD    #$0000
  8F2D: CE 00 00        LDU    #$0000
  8F30: ED E8 1D        STD    29,S
  8F33: EF E8 1B        STU    27,S
  8F36: 30 65           LEAX   5,S
  8F38: 34 10           PSHS   X
  8F3A: CC 00 0D        LDD    #$000D
  8F3D: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  8F40: 32 62           LEAS   2,S
  8F42: 17 01 98        LBSR   $90DD                ; -> b1_sub_90DD
  8F45: CC 00 09        LDD    #$0009
  8F48: ED E8 1F        STD    31,S
  8F4B: C6 01           LDB    #$01
  8F4D: E7 E8 21        STB    33,S
  8F50: C6 41           LDB    #$41
  8F52: E7 E8 22        STB    34,S
  8F55: CC 00 09        LDD    #$0009
  8F58: ED E8 30        STD    48,S
  8F5B: C6 01           LDB    #$01
  8F5D: E7 E8 32        STB    50,S
  8F60: C6 52           LDB    #$52
  8F62: E7 E8 33        STB    51,S
  8F65: CC 00 09        LDD    #$0009
  8F68: ED E8 41        STD    65,S
  8F6B: C6 01           LDB    #$01
  8F6D: E7 E8 43        STB    67,S
  8F70: C6 46           LDB    #$46
  8F72: E7 E8 44        STB    68,S
  8F75: C6 01           LDB    #$01
  8F77: E7 E8 56        STB    86,S
  8F7A: 16 01 2C        LBRA   $90A9
  8F7D: E6 E8 56        LDB    86,S
  8F80: 86 0B           LDA    #$0B
  8F82: 3D              MUL
  8F83: C3 EE 6A        ADDD   #$EE6A
  8F86: 8E 00 0A        LDX    #$000A
  8F89: 30 8B           LEAX   D,X
  8F8B: E6 84           LDB    ,X
  8F8D: E7 E8 23        STB    35,S
  8F90: E6 E8 56        LDB    86,S
  8F93: 86 0B           LDA    #$0B
  8F95: 3D              MUL
  8F96: 8E EE 6A        LDX    #$EE6A
  8F99: EC 8B           LDD    D,X
  8F9B: 34 06           PSHS   A,B
  8F9D: 30 E8 26        LEAX   38,S
  8FA0: 1F 10           TFR    X,D
  8FA2: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  8FA5: 32 62           LEAS   2,S
  8FA7: 30 E8 1F        LEAX   31,S
  8FAA: 34 10           PSHS   X
  8FAC: CC 00 09        LDD    #$0009
  8FAF: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  8FB2: 32 62           LEAS   2,S
  8FB4: 17 01 26        LBSR   $90DD                ; -> b1_sub_90DD
  8FB7: 6F E8 57        CLR    87,S
  8FBA: 16 00 E0        LBRA   $909D
  8FBD: E6 E8 57        LDB    87,S
  8FC0: 4F              CLRA
  8FC1: 34 06           PSHS   A,B
  8FC3: E6 E8 58        LDB    88,S
  8FC6: 86 0B           LDA    #$0B
  8FC8: 3D              MUL
  8FC9: C3 EE 6A        ADDD   #$EE6A
  8FCC: E3 E1           ADDD   ,S++
  8FCE: 8E 00 02        LDX    #$0002
  8FD1: 30 8B           LEAX   D,X
  8FD3: E6 84           LDB    ,X
  8FD5: E7 E8 58        STB    88,S
  8FD8: C1 00           CMPB   #$00
  8FDA: 10 23 00 BC     LBLS   $909A
  8FDE: 86 05           LDA    #$05
  8FE0: 3D              MUL
  8FE1: C3 EE CD        ADDD   #$EECD
  8FE4: 8E 00 04        LDX    #$0004
  8FE7: 30 8B           LEAX   D,X
  8FE9: E6 84           LDB    ,X
  8FEB: E7 E8 34        STB    52,S
  8FEE: E6 E8 58        LDB    88,S
  8FF1: 86 05           LDA    #$05
  8FF3: 3D              MUL
  8FF4: 8E EE CD        LDX    #$EECD
  8FF7: EC 8B           LDD    D,X
  8FF9: 34 06           PSHS   A,B
  8FFB: 30 E8 37        LEAX   55,S
  8FFE: 1F 10           TFR    X,D
  9000: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  9003: 32 62           LEAS   2,S
  9005: 30 E8 30        LEAX   48,S
  9008: 34 10           PSHS   X
  900A: CC 00 09        LDD    #$0009
  900D: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  9010: 32 62           LEAS   2,S
  9012: 17 00 C8        LBSR   $90DD                ; -> b1_sub_90DD
  9015: E6 E8 58        LDB    88,S
  9018: 86 05           LDA    #$05
  901A: 3D              MUL
  901B: C3 EE CD        ADDD   #$EECD
  901E: 8E 00 04        LDX    #$0004
  9021: 30 8B           LEAX   D,X
  9023: E6 84           LDB    ,X
  9025: C1 01           CMPB   #$01
  9027: 26 71           BNE    $909A
  9029: E6 E8 58        LDB    88,S
  902C: 86 0D           LDA    #$0D
  902E: 3D              MUL
  902F: 8E 42 7D        LDX    #$427D               ; DIAG_RESULT_TABLE[64]
  9032: E6 8B           LDB    D,X
  9034: E7 E8 45        STB    69,S
  9037: E6 E8 58        LDB    88,S
  903A: 86 0D           LDA    #$0D
  903C: 3D              MUL
  903D: 34 06           PSHS   A,B
  903F: 1F 10           TFR    X,D
  9041: E3 E1           ADDD   ,S++
  9043: 8E 00 01        LDX    #$0001
  9046: 30 8B           LEAX   D,X
  9048: EC 02           LDD    2,X
  904A: EE 84           LDU    ,X
  904C: 17 02 B3        LBSR   $9302                ; -> swap_float32
  904F: ED E8 48        STD    72,S
  9052: EF E8 46        STU    70,S
  9055: E6 E8 58        LDB    88,S
  9058: 86 0D           LDA    #$0D
  905A: 3D              MUL
  905B: C3 42 7D        ADDD   #$427D               ; DIAG_RESULT_TABLE[64]
  905E: 8E 00 05        LDX    #$0005
  9061: 30 8B           LEAX   D,X
  9063: EC 02           LDD    2,X
  9065: EE 84           LDU    ,X
  9067: 17 02 98        LBSR   $9302                ; -> swap_float32
  906A: ED E8 4C        STD    76,S
  906D: EF E8 4A        STU    74,S
  9070: E6 E8 58        LDB    88,S
  9073: 86 0D           LDA    #$0D
  9075: 3D              MUL
  9076: C3 42 7D        ADDD   #$427D               ; DIAG_RESULT_TABLE[64]
  9079: 8E 00 09        LDX    #$0009
  907C: 30 8B           LEAX   D,X
  907E: EC 02           LDD    2,X
  9080: EE 84           LDU    ,X
  9082: 17 02 7D        LBSR   $9302                ; -> swap_float32
  9085: ED E8 50        STD    80,S
  9088: EF E8 4E        STU    78,S
  908B: 30 E8 41        LEAX   65,S
  908E: 34 10           PSHS   X
  9090: CC 00 09        LDD    #$0009
  9093: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  9096: 32 62           LEAS   2,S
  9098: 8D 43           BSR    $90DD                ; -> b1_sub_90DD
  909A: 6C E8 57        INC    87,S
  909D: E6 E8 57        LDB    87,S
  90A0: C1 08           CMPB   #$08
  90A2: 10 25 FF 17     LBCS   $8FBD
  90A6: 6C E8 56        INC    86,S
  90A9: E6 E8 56        LDB    86,S
  90AC: 86 0B           LDA    #$0B
  90AE: 3D              MUL
  90AF: 8E EE 6A        LDX    #$EE6A
  90B2: EC 8B           LDD    D,X
  90B4: 10 83 00 00     CMPD   #$0000
  90B8: 10 26 FE C1     LBNE   $8F7D
  90BC: CC 00 09        LDD    #$0009
  90BF: ED E8 52        STD    82,S
  90C2: C6 02           LDB    #$02
  90C4: E7 E8 54        STB    84,S
  90C7: 6F E8 55        CLR    85,S
  90CA: 30 E8 52        LEAX   82,S
  90CD: 34 10           PSHS   X
  90CF: CC 00 02        LDD    #$0002
  90D2: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  90D5: 32 62           LEAS   2,S
  90D7: 8D 04           BSR    $90DD                ; -> b1_sub_90DD
  90D9: 32 E8 59        LEAS   89,S
  90DC: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_90DD @ $90DD: Bank 1 subroutine @ $90DD
; -------------------------------------------------------------------------
b1_sub_90DD:
  90DD: F6 42 79        LDB    $4279
  90E0: 27 FB           BEQ    $90DD
  90E2: 7F 42 79        CLR    $4279
  90E5: 39              RTS

; -------------------------------------------------------------------------
; run_single_test @ $90E6: Execute selected diagnostic test (once / loop / loop-until-fail)
; -------------------------------------------------------------------------
run_single_test:
  90E6: 32 E8 D6        LEAS   -42,S
  90E9: 7F 45 CD        CLR    $45CD
  90EC: 6F 64           CLR    4,S
  90EE: 6F 65           CLR    5,S
  90F0: 7F 41 98        CLR    $4198
  90F3: 5F              CLRB
  90F4: 4F              CLRA
  90F5: ED E4           STD    ,S
  90F7: ED 62           STD    2,S
  90F9: F6 45 CA        LDB    $45CA
  90FC: 86 0B           LDA    #$0B
  90FE: 3D              MUL
  90FF: 34 06           PSHS   A,B
  9101: F6 45 D6        LDB    $45D6
  9104: 4F              CLRA
  9105: C3 EE 69        ADDD   #$EE69
  9108: E3 E1           ADDD   ,S++
  910A: 8E 00 02        LDX    #$0002
  910D: 30 8B           LEAX   D,X
  910F: E6 84           LDB    ,X
  9111: E7 E8 15        STB    21,S
  9114: 86 0D           LDA    #$0D
  9116: 3D              MUL
  9117: C3 42 7D        ADDD   #$427D               ; DIAG_RESULT_TABLE[64]
  911A: ED E8 13        STD    19,S
  911D: F6 42 7B        LDB    $427B
  9120: C1 02           CMPB   #$02
  9122: 26 04           BNE    $9128
  9124: C6 01           LDB    #$01
  9126: E7 64           STB    4,S
  9128: F6 42 7B        LDB    $427B
  912B: C1 03           CMPB   #$03
  912D: 26 06           BNE    $9135
  912F: C6 01           LDB    #$01
  9131: E7 64           STB    4,S
  9133: E7 65           STB    5,S
  9135: C6 30           LDB    #$30
  9137: E7 F8 13        STB    [19,S]
  913A: C6 FB           LDB    #$FB
  913C: F7 3F 80        STB    $3F80                ; LED_SHADOW
  913F: E7 9F EE 46     STB    [$EE46]
  9143: E6 E8 15        LDB    21,S
  9146: 86 05           LDA    #$05
  9148: 3D              MUL
  9149: C3 EE CD        ADDD   #$EECD
  914C: 8E 00 02        LDX    #$0002
  914F: 30 8B           LEAX   D,X
  9151: EC 84           LDD    ,X
  9153: 34 06           PSHS   A,B
  9155: EC E8 15        LDD    21,S
  9158: AD F4           JSR    [,S]
  915A: 32 62           LEAS   2,S
  915C: C6 FF           LDB    #$FF
  915E: F7 3F 80        STB    $3F80                ; LED_SHADOW
  9161: E7 9F EE 46     STB    [$EE46]
  9165: EC E4           LDD    ,S
  9167: 10 83 FF FF     CMPD   #$FFFF
  916B: 27 06           BEQ    $9173
  916D: 6C 61           INC    1,S
  916F: 26 02           BNE    $9173
  9171: 6C E4           INC    ,S
  9173: E6 F8 13        LDB    [19,S]
  9176: C1 30           CMPB   #$30
  9178: 27 39           BEQ    $91B3
  917A: C1 20           CMPB   #$20
  917C: 27 35           BEQ    $91B3
  917E: EC 62           LDD    2,S
  9180: 10 83 FF FF     CMPD   #$FFFF
  9184: 27 06           BEQ    $918C
  9186: 6C 63           INC    3,S
  9188: 26 02           BNE    $918C
  918A: 6C 62           INC    2,S
  918C: E6 F8 13        LDB    [19,S]
  918F: E7 66           STB    6,S
  9191: AE E8 13        LDX    19,S
  9194: EC 03           LDD    3,X
  9196: EE 01           LDU    1,X
  9198: ED 69           STD    9,S
  919A: EF 67           STU    7,S
  919C: AE E8 13        LDX    19,S
  919F: EC 07           LDD    7,X
  91A1: EE 05           LDU    5,X
  91A3: ED 6D           STD    13,S
  91A5: EF 6B           STU    11,S
  91A7: AE E8 13        LDX    19,S
  91AA: EC 0B           LDD    11,X
  91AC: EE 09           LDU    9,X
  91AE: ED E8 11        STD    17,S
  91B1: EF 6F           STU    15,S
  91B3: E6 64           LDB    4,S
  91B5: 27 14           BEQ    $91CB
  91B7: F6 41 98        LDB    $4198
  91BA: 26 0F           BNE    $91CB
  91BC: E6 65           LDB    5,S
  91BE: 10 27 FF 73     LBEQ   $9135
  91C2: E6 F8 13        LDB    [19,S]
  91C5: C1 30           CMPB   #$30
  91C7: 10 27 FF 6A     LBEQ   $9135
  91CB: CC 00 0A        LDD    #$000A
  91CE: ED E8 16        STD    22,S
  91D1: C6 02           LDB    #$02
  91D3: E7 E8 18        STB    24,S
  91D6: EC E4           LDD    ,S
  91D8: BD 81 73        JSR    $8173                ; -> swap_bytes
  91DB: ED E8 19        STD    25,S
  91DE: EC 62           LDD    2,S
  91E0: BD 81 73        JSR    $8173                ; -> swap_bytes
  91E3: ED E8 1B        STD    27,S
  91E6: EC 62           LDD    2,S
  91E8: 27 05           BEQ    $91EF
  91EA: 30 66           LEAX   6,S
  91EC: AF E8 13        STX    19,S
  91EF: E6 F8 13        LDB    [19,S]
  91F2: E7 E8 1D        STB    29,S
  91F5: AE E8 13        LDX    19,S
  91F8: EC 03           LDD    3,X
  91FA: EE 01           LDU    1,X
  91FC: 17 01 03        LBSR   $9302                ; -> swap_float32
  91FF: ED E8 20        STD    32,S
  9202: EF E8 1E        STU    30,S
  9205: AE E8 13        LDX    19,S
  9208: EC 07           LDD    7,X
  920A: EE 05           LDU    5,X
  920C: 17 00 F3        LBSR   $9302                ; -> swap_float32
  920F: ED E8 24        STD    36,S
  9212: EF E8 22        STU    34,S
  9215: AE E8 13        LDX    19,S
  9218: EC 0B           LDD    11,X
  921A: EE 09           LDU    9,X
  921C: 17 00 E3        LBSR   $9302                ; -> swap_float32
  921F: ED E8 28        STD    40,S
  9222: EF E8 26        STU    38,S
  9225: 30 E8 16        LEAX   22,S
  9228: 34 10           PSHS   X
  922A: CC 00 0A        LDD    #$000A
  922D: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  9230: 32 62           LEAS   2,S
  9232: 32 E8 2A        LEAS   42,S
  9235: 39              RTS

; -------------------------------------------------------------------------
; report_failing_frus @ $9236: Send probable failing board/FRU names ($EF72) for failed test
; -------------------------------------------------------------------------
report_failing_frus:
  9236: 32 E8 C5        LEAS   -59,S
  9239: CC 00 17        LDD    #$0017
  923C: ED E4           STD    ,S
  923E: C6 01           LDB    #$01
  9240: E7 62           STB    2,S
  9242: F6 45 CC        LDB    $45CC
  9245: 86 0B           LDA    #$0B
  9247: 3D              MUL
  9248: 34 06           PSHS   A,B
  924A: F6 42 7A        LDB    $427A
  924D: 4F              CLRA
  924E: C3 EE 69        ADDD   #$EE69
  9251: E3 E1           ADDD   ,S++
  9253: 8E 00 02        LDX    #$0002
  9256: 30 8B           LEAX   D,X
  9258: E6 84           LDB    ,X
  925A: E7 E8 35        STB    53,S
  925D: 86 03           LDA    #$03
  925F: 3D              MUL
  9260: C3 EF 7C        ADDD   #$EF7C
  9263: ED E8 37        STD    55,S
  9266: 6F E8 36        CLR    54,S
  9269: 20 37           BRA    $92A2
  926B: E6 F8 37        LDB    [55,S]
  926E: 26 02           BNE    $9272
  9270: 20 37           BRA    $92A9
  9272: AE E8 37        LDX    55,S
  9275: E6 80           LDB    ,X+
  9277: AF E8 37        STX    55,S
  927A: 86 02           LDA    #$02
  927C: 3D              MUL
  927D: 8E EF 72        LDX    #$EF72
  9280: EC 8B           LDD    D,X
  9282: ED E8 39        STD    57,S
  9285: 34 06           PSHS   A,B
  9287: 30 65           LEAX   5,S
  9289: 1F 10           TFR    X,D
  928B: BD DC 2C        JSR    $DC2C                ; -> crt_b1_DC2C
  928E: 32 62           LEAS   2,S
  9290: 30 E4           LEAX   ,S
  9292: 34 10           PSHS   X
  9294: CC 00 1B        LDD    #$001B
  9297: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  929A: 32 62           LEAS   2,S
  929C: 17 FE 3E        LBSR   $90DD                ; -> b1_sub_90DD
  929F: 6C E8 36        INC    54,S
  92A2: E6 E8 36        LDB    54,S
  92A5: C1 03           CMPB   #$03
  92A7: 25 C2           BCS    $926B
  92A9: C6 02           LDB    #$02
  92AB: E7 62           STB    2,S
  92AD: 6F 63           CLR    3,S
  92AF: 30 E4           LEAX   ,S
  92B1: 34 10           PSHS   X
  92B3: CC 00 1B        LDD    #$001B
  92B6: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  92B9: 32 62           LEAS   2,S
  92BB: 17 FE 1F        LBSR   $90DD                ; -> b1_sub_90DD
  92BE: 7F 45 D4        CLR    $45D4
  92C1: 32 E8 3B        LEAS   59,S
  92C4: 39              RTS

; -------------------------------------------------------------------------
; get_diag_abort_flag @ $92C5: Return diagnostic abort/stop flag (far-call ID 41)
; -------------------------------------------------------------------------
get_diag_abort_flag:
  92C5: 32 7D           LEAS   -3,S
  92C7: 7F 45 D5        CLR    $45D5
  92CA: CC 00 08        LDD    #$0008
  92CD: ED E4           STD    ,S
  92CF: C6 01           LDB    #$01
  92D1: E7 62           STB    2,S
  92D3: 30 E4           LEAX   ,S
  92D5: 34 10           PSHS   X
  92D7: CC 00 02        LDD    #$0002
  92DA: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  92DD: 32 62           LEAS   2,S
  92DF: F6 45 D5        LDB    $45D5
  92E2: 27 FB           BEQ    $92DF
  92E4: 32 63           LEAS   3,S
  92E6: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_92E7 @ $92E7: Bank 1 subroutine @ $92E7
; -------------------------------------------------------------------------
b1_sub_92E7:
  92E7: 32 7E           LEAS   -2,S
  92E9: CC 00 0B        LDD    #$000B
  92EC: ED E4           STD    ,S
  92EE: 30 E4           LEAX   ,S
  92F0: 34 10           PSHS   X
  92F2: CC 00 01        LDD    #$0001
  92F5: BD 89 1D        JSR    $891D                ; -> far_ipc_send_msg
  92F8: 32 62           LEAS   2,S
  92FA: F6 41 98        LDB    $4198
  92FD: 27 FB           BEQ    $92FA
  92FF: 32 62           LEAS   2,S
  9301: 39              RTS

; -------------------------------------------------------------------------
; swap_float32 @ $9302: Byte-swap 32-bit IEEE-754 float between 6809 and 80286
; -------------------------------------------------------------------------
swap_float32:
  9302: 34 06           PSHS   A,B
  9304: 34 40           PSHS   U
  9306: 32 7A           LEAS   -6,S
  9308: EC 68           LDD    8,S
  930A: EE 66           LDU    6,S
  930C: ED 62           STD    2,S
  930E: EF E4           STU    ,S
  9310: EC E4           LDD    ,S
  9312: ED 64           STD    4,S
  9314: EC 62           LDD    2,S
  9316: BD 81 73        JSR    $8173                ; -> swap_bytes
  9319: ED E4           STD    ,S
  931B: EC 64           LDD    4,S
  931D: BD 81 73        JSR    $8173                ; -> swap_bytes
  9320: ED 62           STD    2,S
  9322: EC 62           LDD    2,S
  9324: EE E4           LDU    ,S
  9326: 32 6A           LEAS   10,S
  9328: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_9329 @ $9329: Bank 1 subroutine @ $9329
; -------------------------------------------------------------------------
b1_sub_9329:
  9329: CC 00 50        LDD    #$0050
  932C: BD 81 26        JSR    $8126                ; -> set_cc_reg
  932F: BD 88 B8        JSR    $88B8                ; -> far_exec_irq_ack
  9332: 5F              CLRB
  9333: 4F              CLRA
  9334: BD 88 C5        JSR    $88C5                ; -> far_exec_int_trigger
  9337: C6 FF           LDB    #$FF
  9339: F7 2B A4        STB    $2BA4                ; MAILBOX.rx_cmd_pending
  933C: CC 00 FF        LDD    #$00FF
  933F: 17 F8 24        LBSR   $8B66                ; -> acqm_main
  9342: 39              RTS

; -------------------------------------------------------------------------
; test_18_dig_cntrl @ $9343: Self-Test 18: Digital Control registers & strobes
; -------------------------------------------------------------------------
test_18_dig_cntrl:
  9343: 34 06           PSHS   A,B
  9345: 32 E8 D3        LEAS   -45,S
  9348: E6 9F EE 4E     LDB    [$EE4E]
  934C: E7 E4           STB    ,S
  934E: E6 9F EE 18     LDB    [$EE18]
  9352: E7 61           STB    1,S
  9354: E6 9F EE 20     LDB    [$EE20]
  9358: E7 62           STB    2,S
  935A: 6F 9F EE 22     CLR    [$EE22]
  935E: C6 01           LDB    #$01
  9360: E7 63           STB    3,S
  9362: 30 65           LEAX   5,S
  9364: AF E8 25        STX    37,S
  9367: 30 6D           LEAX   13,S
  9369: AF E8 27        STX    39,S
  936C: 30 E8 15        LEAX   21,S
  936F: AF E8 29        STX    41,S
  9372: 30 E8 1D        LEAX   29,S
  9375: AF E8 2B        STX    43,S
  9378: 6F 64           CLR    4,S
  937A: 20 52           BRA    $93CE
  937C: E6 63           LDB    3,S
  937E: E7 9F EE 42     STB    [$EE42]
  9382: E6 63           LDB    3,S
  9384: E7 9F EE 4E     STB    [$EE4E]
  9388: E6 63           LDB    3,S
  938A: E7 9F EE 18     STB    [$EE18]
  938E: E6 63           LDB    3,S
  9390: E7 9F EE 20     STB    [$EE20]
  9394: E6 63           LDB    3,S
  9396: E7 9F EE 46     STB    [$EE46]
  939A: E6 9F EE 42     LDB    [$EE42]
  939E: AE E8 25        LDX    37,S
  93A1: E7 80           STB    ,X+
  93A3: AF E8 25        STX    37,S
  93A6: E6 9F EE 4E     LDB    [$EE4E]
  93AA: AE E8 27        LDX    39,S
  93AD: E7 80           STB    ,X+
  93AF: AF E8 27        STX    39,S
  93B2: E6 9F EE 18     LDB    [$EE18]
  93B6: AE E8 29        LDX    41,S
  93B9: E7 80           STB    ,X+
  93BB: AF E8 29        STX    41,S
  93BE: E6 9F EE 20     LDB    [$EE20]
  93C2: AE E8 2B        LDX    43,S
  93C5: E7 80           STB    ,X+
  93C7: AF E8 2B        STX    43,S
  93CA: 68 63           ASL    3,S
  93CC: 6C 64           INC    4,S
  93CE: E6 64           LDB    4,S
  93D0: C1 08           CMPB   #$08
  93D2: 25 A8           BCS    $937C
  93D4: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  93D7: E7 9F EE 46     STB    [$EE46]
  93DB: E6 61           LDB    1,S
  93DD: E7 9F EE 18     STB    [$EE18]
  93E1: E6 62           LDB    2,S
  93E3: E7 9F EE 20     STB    [$EE20]
  93E7: E6 E4           LDB    ,S
  93E9: E7 9F EE 4E     STB    [$EE4E]
  93ED: 30 65           LEAX   5,S
  93EF: AF E8 25        STX    37,S
  93F2: 30 6D           LEAX   13,S
  93F4: AF E8 27        STX    39,S
  93F7: 30 E8 15        LEAX   21,S
  93FA: AF E8 29        STX    41,S
  93FD: 30 E8 1D        LEAX   29,S
  9400: AF E8 2B        STX    43,S
  9403: C6 01           LDB    #$01
  9405: E7 63           STB    3,S
  9407: 6F 64           CLR    4,S
  9409: 16 01 0A        LBRA   $9516
  940C: E6 64           LDB    4,S
  940E: 4F              CLRA
  940F: 30 65           LEAX   5,S
  9411: E6 8B           LDB    D,X
  9413: 4F              CLRA
  9414: CE 00 00        LDU    #$0000
  9417: AE E8 2D        LDX    45,S
  941A: ED 0B           STD    11,X
  941C: EF 09           STU    9,X
  941E: FC EE 42        LDD    $EE42
  9421: CE 00 00        LDU    #$0000
  9424: AE E8 2D        LDX    45,S
  9427: ED 03           STD    3,X
  9429: EF 01           STU    1,X
  942B: E6 63           LDB    3,S
  942D: 4F              CLRA
  942E: CE 00 00        LDU    #$0000
  9431: AE E8 2D        LDX    45,S
  9434: ED 07           STD    7,X
  9436: EF 05           STU    5,X
  9438: AE E8 25        LDX    37,S
  943B: E6 80           LDB    ,X+
  943D: AF E8 25        STX    37,S
  9440: E1 63           CMPB   3,S
  9442: 27 09           BEQ    $944D
  9444: C6 31           LDB    #$31
  9446: E7 F8 2D        STB    [45,S]
  9449: 32 E8 2F        LEAS   47,S
  944C: 39              RTS
  944D: E6 64           LDB    4,S
  944F: 4F              CLRA
  9450: 30 6D           LEAX   13,S
  9452: E6 8B           LDB    D,X
  9454: 4F              CLRA
  9455: CE 00 00        LDU    #$0000
  9458: AE E8 2D        LDX    45,S
  945B: ED 0B           STD    11,X
  945D: EF 09           STU    9,X
  945F: FC EE 4E        LDD    $EE4E
  9462: CE 00 00        LDU    #$0000
  9465: AE E8 2D        LDX    45,S
  9468: ED 03           STD    3,X
  946A: EF 01           STU    1,X
  946C: E6 63           LDB    3,S
  946E: 4F              CLRA
  946F: CE 00 00        LDU    #$0000
  9472: AE E8 2D        LDX    45,S
  9475: ED 07           STD    7,X
  9477: EF 05           STU    5,X
  9479: AE E8 27        LDX    39,S
  947C: E6 80           LDB    ,X+
  947E: AF E8 27        STX    39,S
  9481: E1 63           CMPB   3,S
  9483: 27 09           BEQ    $948E
  9485: C6 32           LDB    #$32
  9487: E7 F8 2D        STB    [45,S]
  948A: 32 E8 2F        LEAS   47,S
  948D: 39              RTS
  948E: E6 64           LDB    4,S
  9490: 4F              CLRA
  9491: 30 E8 15        LEAX   21,S
  9494: E6 8B           LDB    D,X
  9496: 4F              CLRA
  9497: CE 00 00        LDU    #$0000
  949A: AE E8 2D        LDX    45,S
  949D: ED 0B           STD    11,X
  949F: EF 09           STU    9,X
  94A1: FC EE 18        LDD    $EE18
  94A4: CE 00 00        LDU    #$0000
  94A7: AE E8 2D        LDX    45,S
  94AA: ED 03           STD    3,X
  94AC: EF 01           STU    1,X
  94AE: E6 63           LDB    3,S
  94B0: 4F              CLRA
  94B1: CE 00 00        LDU    #$0000
  94B4: AE E8 2D        LDX    45,S
  94B7: ED 07           STD    7,X
  94B9: EF 05           STU    5,X
  94BB: AE E8 29        LDX    41,S
  94BE: E6 80           LDB    ,X+
  94C0: AF E8 29        STX    41,S
  94C3: E1 63           CMPB   3,S
  94C5: 27 09           BEQ    $94D0
  94C7: C6 33           LDB    #$33
  94C9: E7 F8 2D        STB    [45,S]
  94CC: 32 E8 2F        LEAS   47,S
  94CF: 39              RTS
  94D0: E6 64           LDB    4,S
  94D2: 4F              CLRA
  94D3: 30 E8 1D        LEAX   29,S
  94D6: E6 8B           LDB    D,X
  94D8: 4F              CLRA
  94D9: CE 00 00        LDU    #$0000
  94DC: AE E8 2D        LDX    45,S
  94DF: ED 0B           STD    11,X
  94E1: EF 09           STU    9,X
  94E3: FC EE 20        LDD    $EE20
  94E6: CE 00 00        LDU    #$0000
  94E9: AE E8 2D        LDX    45,S
  94EC: ED 03           STD    3,X
  94EE: EF 01           STU    1,X
  94F0: E6 63           LDB    3,S
  94F2: 4F              CLRA
  94F3: CE 00 00        LDU    #$0000
  94F6: AE E8 2D        LDX    45,S
  94F9: ED 07           STD    7,X
  94FB: EF 05           STU    5,X
  94FD: AE E8 2B        LDX    43,S
  9500: E6 80           LDB    ,X+
  9502: AF E8 2B        STX    43,S
  9505: E1 63           CMPB   3,S
  9507: 27 09           BEQ    $9512
  9509: C6 34           LDB    #$34
  950B: E7 F8 2D        STB    [45,S]
  950E: 32 E8 2F        LEAS   47,S
  9511: 39              RTS
  9512: 68 63           ASL    3,S
  9514: 6C 64           INC    4,S
  9516: E6 64           LDB    4,S
  9518: C1 08           CMPB   #$08
  951A: 10 25 FE EE     LBCS   $940C
  951E: 32 E8 2F        LEAS   47,S
  9521: 39              RTS

; -------------------------------------------------------------------------
; test_03_rom_loc @ $9522: Self-Test 3: ROM Location / header part-number check
; -------------------------------------------------------------------------
test_03_rom_loc:
  9522: 34 06           PSHS   A,B
  9524: 32 73           LEAS   -13,S
  9526: 30 64           LEAX   4,S
  9528: 1F 10           TFR    X,D
  952A: BD 81 76        JSR    $8176                ; -> read_rom_header
  952D: E6 68           LDB    8,S
  952F: E7 63           STB    3,S
  9531: EC 66           LDD    6,S
  9533: ED 61           STD    1,S
  9535: 6F E4           CLR    ,S
  9537: EC 62           LDD    2,S
  9539: EE E4           LDU    ,S
  953B: AE 6D           LDX    13,S
  953D: ED 03           STD    3,X
  953F: EF 01           STU    1,X
  9541: E6 68           LDB    8,S
  9543: E8 69           EORB   9,S
  9545: E7 6B           STB    11,S
  9547: CC 00 FF        LDD    #$00FF
  954A: CE 00 00        LDU    #$0000
  954D: AE 6D           LDX    13,S
  954F: ED 07           STD    7,X
  9551: EF 05           STU    5,X
  9553: E6 6B           LDB    11,S
  9555: 4F              CLRA
  9556: CE 00 00        LDU    #$0000
  9559: AE 6D           LDX    13,S
  955B: ED 0B           STD    11,X
  955D: EF 09           STU    9,X
  955F: E6 6B           LDB    11,S
  9561: C1 FF           CMPB   #$FF
  9563: 27 08           BEQ    $956D
  9565: C6 31           LDB    #$31
  9567: E7 F8 0D        STB    [13,S]
  956A: 32 6F           LEAS   15,S
  956C: 39              RTS
  956D: E6 6A           LDB    10,S
  956F: E7 6C           STB    12,S
  9571: CC 00 F0        LDD    #$00F0
  9574: CE 00 00        LDU    #$0000
  9577: AE 6D           LDX    13,S
  9579: ED 07           STD    7,X
  957B: EF 05           STU    5,X
  957D: E6 6C           LDB    12,S
  957F: 4F              CLRA
  9580: CE 00 00        LDU    #$0000
  9583: AE 6D           LDX    13,S
  9585: ED 0B           STD    11,X
  9587: EF 09           STU    9,X
  9589: E6 6C           LDB    12,S
  958B: C1 F0           CMPB   #$F0
  958D: 27 08           BEQ    $9597
  958F: C6 32           LDB    #$32
  9591: E7 F8 0D        STB    [13,S]
  9594: 32 6F           LEAS   15,S
  9596: 39              RTS
  9597: 32 6F           LEAS   15,S
  9599: 39              RTS

; -------------------------------------------------------------------------
; test_04_rom_check @ $959A: Self-Test 4: ROM Fletcher-16 checksum verification
; -------------------------------------------------------------------------
test_04_rom_check:
  959A: 34 06           PSHS   A,B
  959C: 32 76           LEAS   -10,S
  959E: 30 E4           LEAX   ,S
  95A0: 1F 10           TFR    X,D
  95A2: BD 81 76        JSR    $8176                ; -> read_rom_header
  95A5: 8E 80 00        LDX    #$8000
  95A8: 1F 10           TFR    X,D
  95AA: CE 00 00        LDU    #$0000
  95AD: AE 6A           LDX    10,S
  95AF: ED 03           STD    3,X
  95B1: EF 01           STU    1,X
  95B3: E6 64           LDB    4,S
  95B5: E8 65           EORB   5,S
  95B7: E7 67           STB    7,S
  95B9: CC 00 FF        LDD    #$00FF
  95BC: CE 00 00        LDU    #$0000
  95BF: AE 6A           LDX    10,S
  95C1: ED 07           STD    7,X
  95C3: EF 05           STU    5,X
  95C5: E6 67           LDB    7,S
  95C7: 4F              CLRA
  95C8: CE 00 00        LDU    #$0000
  95CB: AE 6A           LDX    10,S
  95CD: ED 0B           STD    11,X
  95CF: EF 09           STU    9,X
  95D1: E6 67           LDB    7,S
  95D3: C1 FF           CMPB   #$FF
  95D5: 27 08           BEQ    $95DF
  95D7: C6 31           LDB    #$31
  95D9: E7 F8 0A        STB    [10,S]
  95DC: 32 6C           LEAS   12,S
  95DE: 39              RTS
  95DF: BD 81 98        JSR    $8198                ; -> calc_rom_fletcher16
  95E2: ED 68           STD    8,S
  95E4: EC E4           LDD    ,S
  95E6: CE 00 00        LDU    #$0000
  95E9: AE 6A           LDX    10,S
  95EB: ED 07           STD    7,X
  95ED: EF 05           STU    5,X
  95EF: EC 68           LDD    8,S
  95F1: CE 00 00        LDU    #$0000
  95F4: AE 6A           LDX    10,S
  95F6: ED 0B           STD    11,X
  95F8: EF 09           STU    9,X
  95FA: AE 6A           LDX    10,S
  95FC: EC 0B           LDD    11,X
  95FE: EE 09           LDU    9,X
  9600: AE 6A           LDX    10,S
  9602: 30 05           LEAX   5,X
  9604: BD E2 DB        JSR    $E2DB                ; -> crt_b1_E2DB
  9607: 27 08           BEQ    $9611
  9609: C6 32           LDB    #$32
  960B: E7 F8 0A        STB    [10,S]
  960E: 32 6C           LEAS   12,S
  9610: 39              RTS
  9611: 32 6C           LEAS   12,S
  9613: 39              RTS

; -------------------------------------------------------------------------
; test_05_ram_data @ $9614: Self-Test 5: Waveform & SRAM data bus walking-1/0 test
; -------------------------------------------------------------------------
test_05_ram_data:
  9614: 34 06           PSHS   A,B
  9616: 32 77           LEAS   -9,S
  9618: CC 00 50        LDD    #$0050
  961B: BD 81 26        JSR    $8126                ; -> set_cc_reg
  961E: E7 68           STB    8,S
  9620: 30 62           LEAX   2,S
  9622: 34 10           PSHS   X
  9624: 30 62           LEAX   2,S
  9626: 1F 10           TFR    X,D
  9628: BD A5 6B        JSR    $A56B                ; -> b1_sub_A56B
  962B: 32 62           LEAS   2,S
  962D: E6 68           LDB    8,S
  962F: 4F              CLRA
  9630: BD 81 26        JSR    $8126                ; -> set_cc_reg
  9633: EC E4           LDD    ,S
  9635: CE 00 00        LDU    #$0000
  9638: AE 69           LDX    9,S
  963A: ED 03           STD    3,X
  963C: EF 01           STU    1,X
  963E: EC 62           LDD    2,S
  9640: 84 00           ANDA   #$00
  9642: C4 FF           ANDB   #$FF
  9644: ED 64           STD    4,S
  9646: EC 62           LDD    2,S
  9648: 1F 89           TFR    A,B
  964A: 4F              CLRA
  964B: ED 66           STD    6,S
  964D: A8 64           EORA   4,S
  964F: E8 65           EORB   5,S
  9651: ED 66           STD    6,S
  9653: EC 64           LDD    4,S
  9655: CE 00 00        LDU    #$0000
  9658: AE 69           LDX    9,S
  965A: ED 07           STD    7,X
  965C: EF 05           STU    5,X
  965E: EC 66           LDD    6,S
  9660: CE 00 00        LDU    #$0000
  9663: AE 69           LDX    9,S
  9665: ED 0B           STD    11,X
  9667: EF 09           STU    9,X
  9669: EC 64           LDD    4,S
  966B: 10 A3 66        CMPD   6,S
  966E: 27 05           BEQ    $9675
  9670: C6 31           LDB    #$31
  9672: E7 F8 09        STB    [9,S]
  9675: 32 6B           LEAS   11,S
  9677: 39              RTS

; -------------------------------------------------------------------------
; test_06_ram_address @ $9678: Self-Test 6: Waveform & SRAM address uniqueness test
; -------------------------------------------------------------------------
test_06_ram_address:
  9678: 34 06           PSHS   A,B
  967A: 32 77           LEAS   -9,S
  967C: CC 00 50        LDD    #$0050
  967F: BD 81 26        JSR    $8126                ; -> set_cc_reg
  9682: E7 68           STB    8,S
  9684: 30 62           LEAX   2,S
  9686: 34 10           PSHS   X
  9688: 30 62           LEAX   2,S
  968A: 1F 10           TFR    X,D
  968C: BD A4 CF        JSR    $A4CF                ; -> b1_sub_A4CF
  968F: 32 62           LEAS   2,S
  9691: E6 68           LDB    8,S
  9693: 4F              CLRA
  9694: BD 81 26        JSR    $8126                ; -> set_cc_reg
  9697: EC E4           LDD    ,S
  9699: CE 00 00        LDU    #$0000
  969C: AE 69           LDX    9,S
  969E: ED 03           STD    3,X
  96A0: EF 01           STU    1,X
  96A2: EC 62           LDD    2,S
  96A4: 84 00           ANDA   #$00
  96A6: C4 FF           ANDB   #$FF
  96A8: ED 64           STD    4,S
  96AA: EC 62           LDD    2,S
  96AC: 1F 89           TFR    A,B
  96AE: 4F              CLRA
  96AF: ED 66           STD    6,S
  96B1: A8 64           EORA   4,S
  96B3: E8 65           EORB   5,S
  96B5: ED 66           STD    6,S
  96B7: EC 64           LDD    4,S
  96B9: CE 00 00        LDU    #$0000
  96BC: AE 69           LDX    9,S
  96BE: ED 07           STD    7,X
  96C0: EF 05           STU    5,X
  96C2: EC 66           LDD    6,S
  96C4: CE 00 00        LDU    #$0000
  96C7: AE 69           LDX    9,S
  96C9: ED 0B           STD    11,X
  96CB: EF 09           STU    9,X
  96CD: EC 64           LDD    4,S
  96CF: 10 A3 66        CMPD   6,S
  96D2: 27 05           BEQ    $96D9
  96D4: C6 31           LDB    #$31
  96D6: E7 F8 09        STB    [9,S]
  96D9: 32 6B           LEAS   11,S
  96DB: 39              RTS

; -------------------------------------------------------------------------
; test_07_timer @ $96DC: Self-Test 7: Interrupt / Timer heartbeat tick verification
; -------------------------------------------------------------------------
test_07_timer:
  96DC: 34 06           PSHS   A,B
  96DE: 32 7B           LEAS   -5,S
  96E0: FC 3F CF        LDD    $3FCF                ; FAR_CALL_TABLE[80]
  96E3: ED 62           STD    2,S
  96E5: F6 3F D1        LDB    $3FD1
  96E8: E7 64           STB    4,S
  96EA: 8E 97 BE        LDX    #$97BE               ; b1_sub_97BE
  96ED: BF 3F CF        STX    $3FCF                ; FAR_CALL_TABLE[80]
  96F0: C6 80           LDB    #$80
  96F2: F7 3F D1        STB    $3FD1
  96F5: 5F              CLRB
  96F6: 4F              CLRA
  96F7: FD 46 29        STD    $4629
  96FA: CC 00 0A        LDD    #$000A
  96FD: FD 46 2B        STD    $462B
  9700: BD 81 5D        JSR    $815D                ; -> enable_firq
  9703: CC 13 88        LDD    #$1388
  9706: ED E4           STD    ,S
  9708: 20 07           BRA    $9711
  970A: EC E4           LDD    ,S
  970C: 83 00 01        SUBD   #$0001
  970F: ED E4           STD    ,S
  9711: EC E4           LDD    ,S
  9713: 27 09           BEQ    $971E
  9715: FC 46 29        LDD    $4629
  9718: 10 83 00 01     CMPD   #$0001
  971C: 26 EC           BNE    $970A
  971E: CC 13 88        LDD    #$1388
  9721: ED E4           STD    ,S
  9723: 20 07           BRA    $972C
  9725: EC E4           LDD    ,S
  9727: 83 00 01        SUBD   #$0001
  972A: ED E4           STD    ,S
  972C: EC E4           LDD    ,S
  972E: 27 05           BEQ    $9735
  9730: FC 46 29        LDD    $4629
  9733: 26 F0           BNE    $9725
  9735: CC 13 88        LDD    #$1388
  9738: ED E4           STD    ,S
  973A: 20 07           BRA    $9743
  973C: EC E4           LDD    ,S
  973E: 83 00 01        SUBD   #$0001
  9741: ED E4           STD    ,S
  9743: EC E4           LDD    ,S
  9745: 27 12           BEQ    $9759
  9747: FC 46 29        LDD    $4629
  974A: 10 83 00 01     CMPD   #$0001
  974E: 26 EC           BNE    $973C
  9750: 20 07           BRA    $9759
  9752: EC E4           LDD    ,S
  9754: 83 00 01        SUBD   #$0001
  9757: ED E4           STD    ,S
  9759: EC E4           LDD    ,S
  975B: 27 0E           BEQ    $976B
  975D: FC 46 29        LDD    $4629
  9760: 26 F0           BNE    $9752
  9762: 20 07           BRA    $976B
  9764: EC E4           LDD    ,S
  9766: 83 00 01        SUBD   #$0001
  9769: ED E4           STD    ,S
  976B: EC E4           LDD    ,S
  976D: 27 09           BEQ    $9778
  976F: FC 46 29        LDD    $4629
  9772: 10 83 00 01     CMPD   #$0001
  9776: 26 EC           BNE    $9764
  9778: BD 81 63        JSR    $8163                ; -> disable_firq
  977B: EC E4           LDD    ,S
  977D: CE 00 00        LDU    #$0000
  9780: AE 65           LDX    5,S
  9782: ED 0B           STD    11,X
  9784: EF 09           STU    9,X
  9786: CC 12 18        LDD    #$1218
  9789: CE 00 00        LDU    #$0000
  978C: AE 65           LDX    5,S
  978E: ED 07           STD    7,X
  9790: EF 05           STU    5,X
  9792: CC 09 75        LDD    #$0975
  9795: CE 00 00        LDU    #$0000
  9798: AE 65           LDX    5,S
  979A: ED 03           STD    3,X
  979C: EF 01           STU    1,X
  979E: EC E4           LDD    ,S
  97A0: 10 83 09 75     CMPD   #$0975
  97A4: 25 06           BCS    $97AC
  97A6: 10 83 12 18     CMPD   #$1218
  97AA: 23 05           BLS    $97B1
  97AC: C6 31           LDB    #$31
  97AE: E7 F8 05        STB    [5,S]
  97B1: EC 62           LDD    2,S
  97B3: FD 3F CF        STD    $3FCF                ; FAR_CALL_TABLE[80]
  97B6: E6 64           LDB    4,S
  97B8: F7 3F D1        STB    $3FD1
  97BB: 32 67           LEAS   7,S
  97BD: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_97BE @ $97BE: Bank 1 subroutine @ $97BE
; -------------------------------------------------------------------------
b1_sub_97BE:
  97BE: FC 46 2B        LDD    $462B
  97C1: 26 05           BNE    $97C8
  97C3: BD A5 8A        JSR    $A58A                ; -> b1_sub_A58A
  97C6: 20 09           BRA    $97D1
  97C8: FC 46 2B        LDD    $462B
  97CB: 83 00 01        SUBD   #$0001
  97CE: FD 46 2B        STD    $462B
  97D1: CC 00 01        LDD    #$0001
  97D4: B3 46 29        SUBD   $4629
  97D7: FD 46 29        STD    $4629
  97DA: 39              RTS

; -------------------------------------------------------------------------
; test_28_sig_path_a @ $97DB: Self-Test 28: Signal Path Channel A
; -------------------------------------------------------------------------
test_28_sig_path_a:
  97DB: 34 06           PSHS   A,B
  97DD: 5F              CLRB
  97DE: 4F              CLRA
  97DF: 34 06           PSHS   A,B
  97E1: EC 62           LDD    2,S
  97E3: 8D 15           BSR    $97FA                ; -> sig_path_channel_test
  97E5: 32 62           LEAS   2,S
  97E7: 32 62           LEAS   2,S
  97E9: 39              RTS

; -------------------------------------------------------------------------
; test_29_sig_path_b @ $97EA: Self-Test 29: Signal Path Channel B
; -------------------------------------------------------------------------
test_29_sig_path_b:
  97EA: 34 06           PSHS   A,B
  97EC: CC 00 01        LDD    #$0001
  97EF: 34 06           PSHS   A,B
  97F1: EC 62           LDD    2,S
  97F3: 8D 05           BSR    $97FA                ; -> sig_path_channel_test
  97F5: 32 62           LEAS   2,S
  97F7: 32 62           LEAS   2,S
  97F9: 39              RTS

; -------------------------------------------------------------------------
; sig_path_channel_test @ $97FA: Common Signal Path self-test engine for Ch A / Ch B
; -------------------------------------------------------------------------
sig_path_channel_test:
  97FA: 34 06           PSHS   A,B
  97FC: 32 E8 EE        LEAS   -18,S
  97FF: CC 00 07        LDD    #$0007
  9802: 34 06           PSHS   A,B
  9804: E6 E8 19        LDB    25,S
  9807: 4F              CLRA
  9808: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  980B: 32 62           LEAS   2,S
  980D: C6 40           LDB    #$40
  980F: A6 E8 17        LDA    23,S
  9812: 27 04           BEQ    $9818
  9814: 58              ASLB
  9815: 4A              DECA
  9816: 26 FC           BNE    $9814
  9818: 34 04           PSHS   B
  981A: E6 9F EE 20     LDB    [$EE20]
  981E: EA E0           ORB    ,S+
  9820: E7 9F EE 20     STB    [$EE20]
  9824: E6 E8 17        LDB    23,S
  9827: 86 02           LDA    #$02
  9829: 3D              MUL
  982A: BE EE 3C        LDX    $EE3C
  982D: 30 8B           LEAX   D,X
  982F: CC 01 55        LDD    #$0155
  9832: ED 84           STD    ,X
  9834: CC 20 00        LDD    #$2000
  9837: 34 06           PSHS   A,B
  9839: E6 E8 19        LDB    25,S
  983C: 4F              CLRA
  983D: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9840: 32 62           LEAS   2,S
  9842: CC 00 01        LDD    #$0001
  9845: 34 06           PSHS   A,B
  9847: C6 08           LDB    #$08
  9849: A6 E8 19        LDA    25,S
  984C: 27 04           BEQ    $9852
  984E: 54              LSRB
  984F: 4A              DECA
  9850: 26 FC           BNE    $984E
  9852: 4F              CLRA
  9853: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  9856: 32 62           LEAS   2,S
  9858: E6 9F EE 1A     LDB    [$EE1A]
  985C: C4 FD           ANDB   #$FD
  985E: E7 9F EE 1A     STB    [$EE1A]
  9862: CC 00 04        LDD    #$0004
  9865: 34 06           PSHS   A,B
  9867: E6 E8 19        LDB    25,S
  986A: 4F              CLRA
  986B: 17 0B E5        LBSR   $A453                ; -> b1_sub_A453
  986E: 32 62           LEAS   2,S
  9870: ED 6E           STD    14,S
  9872: 10 83 00 60     CMPD   #$0060
  9876: 25 06           BCS    $987E
  9878: 10 83 00 A0     CMPD   #$00A0
  987C: 23 2F           BLS    $98AD
  987E: CC 00 60        LDD    #$0060
  9881: CE 00 00        LDU    #$0000
  9884: AE E8 12        LDX    18,S
  9887: ED 03           STD    3,X
  9889: EF 01           STU    1,X
  988B: CC 00 A0        LDD    #$00A0
  988E: CE 00 00        LDU    #$0000
  9891: AE E8 12        LDX    18,S
  9894: ED 07           STD    7,X
  9896: EF 05           STU    5,X
  9898: EC 6E           LDD    14,S
  989A: CE 00 00        LDU    #$0000
  989D: AE E8 12        LDX    18,S
  98A0: ED 0B           STD    11,X
  98A2: EF 09           STU    9,X
  98A4: C6 31           LDB    #$31
  98A6: E7 F8 12        STB    [18,S]
  98A9: 32 E8 14        LEAS   20,S
  98AC: 39              RTS
  98AD: CC 00 06        LDD    #$0006
  98B0: 34 06           PSHS   A,B
  98B2: E6 E8 19        LDB    25,S
  98B5: 4F              CLRA
  98B6: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  98B9: 32 62           LEAS   2,S
  98BB: CC 00 04        LDD    #$0004
  98BE: 34 06           PSHS   A,B
  98C0: E6 E8 19        LDB    25,S
  98C3: 4F              CLRA
  98C4: 17 0B 8C        LBSR   $A453                ; -> b1_sub_A453
  98C7: 32 62           LEAS   2,S
  98C9: ED E8 10        STD    16,S
  98CC: EC 6E           LDD    14,S
  98CE: C3 00 01        ADDD   #$0001
  98D1: 10 A3 E8 10     CMPD   16,S
  98D5: 22 0B           BHI    $98E2
  98D7: EC 6E           LDD    14,S
  98D9: C3 00 03        ADDD   #$0003
  98DC: 10 A3 E8 10     CMPD   16,S
  98E0: 24 34           BCC    $9916
  98E2: EC 6E           LDD    14,S
  98E4: C3 00 01        ADDD   #$0001
  98E7: CE 00 00        LDU    #$0000
  98EA: AE E8 12        LDX    18,S
  98ED: ED 03           STD    3,X
  98EF: EF 01           STU    1,X
  98F1: EC 6E           LDD    14,S
  98F3: C3 00 03        ADDD   #$0003
  98F6: CE 00 00        LDU    #$0000
  98F9: AE E8 12        LDX    18,S
  98FC: ED 07           STD    7,X
  98FE: EF 05           STU    5,X
  9900: EC E8 10        LDD    16,S
  9903: CE 00 00        LDU    #$0000
  9906: AE E8 12        LDX    18,S
  9909: ED 0B           STD    11,X
  990B: EF 09           STU    9,X
  990D: C6 32           LDB    #$32
  990F: E7 F8 12        STB    [18,S]
  9912: 32 E8 14        LEAS   20,S
  9915: 39              RTS
  9916: CC 00 04        LDD    #$0004
  9919: 34 06           PSHS   A,B
  991B: E6 E8 19        LDB    25,S
  991E: 4F              CLRA
  991F: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  9922: 32 62           LEAS   2,S
  9924: CC 00 04        LDD    #$0004
  9927: 34 06           PSHS   A,B
  9929: E6 E8 19        LDB    25,S
  992C: 4F              CLRA
  992D: 17 0B 23        LBSR   $A453                ; -> b1_sub_A453
  9930: 32 62           LEAS   2,S
  9932: ED E8 10        STD    16,S
  9935: 10 83 00 FF     CMPD   #$00FF
  9939: 27 30           BEQ    $996B
  993B: CC 00 FF        LDD    #$00FF
  993E: CE 00 00        LDU    #$0000
  9941: AE E8 12        LDX    18,S
  9944: ED 03           STD    3,X
  9946: EF 01           STU    1,X
  9948: CC 00 FF        LDD    #$00FF
  994B: CE 00 00        LDU    #$0000
  994E: AE E8 12        LDX    18,S
  9951: ED 07           STD    7,X
  9953: EF 05           STU    5,X
  9955: EC E8 10        LDD    16,S
  9958: CE 00 00        LDU    #$0000
  995B: AE E8 12        LDX    18,S
  995E: ED 0B           STD    11,X
  9960: EF 09           STU    9,X
  9962: C6 33           LDB    #$33
  9964: E7 F8 12        STB    [18,S]
  9967: 32 E8 14        LEAS   20,S
  996A: 39              RTS
  996B: CC 00 05        LDD    #$0005
  996E: 34 06           PSHS   A,B
  9970: E6 E8 19        LDB    25,S
  9973: 4F              CLRA
  9974: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  9977: 32 62           LEAS   2,S
  9979: CC 00 04        LDD    #$0004
  997C: 34 06           PSHS   A,B
  997E: E6 E8 19        LDB    25,S
  9981: 4F              CLRA
  9982: 17 0A CE        LBSR   $A453                ; -> b1_sub_A453
  9985: 32 62           LEAS   2,S
  9987: ED E8 10        STD    16,S
  998A: 10 83 00 00     CMPD   #$0000
  998E: 27 30           BEQ    $99C0
  9990: CC 00 00        LDD    #$0000
  9993: CE 00 00        LDU    #$0000
  9996: AE E8 12        LDX    18,S
  9999: ED 03           STD    3,X
  999B: EF 01           STU    1,X
  999D: CC 00 00        LDD    #$0000
  99A0: CE 00 00        LDU    #$0000
  99A3: AE E8 12        LDX    18,S
  99A6: ED 07           STD    7,X
  99A8: EF 05           STU    5,X
  99AA: EC E8 10        LDD    16,S
  99AD: CE 00 00        LDU    #$0000
  99B0: AE E8 12        LDX    18,S
  99B3: ED 0B           STD    11,X
  99B5: EF 09           STU    9,X
  99B7: C6 34           LDB    #$34
  99B9: E7 F8 12        STB    [18,S]
  99BC: 32 E8 14        LEAS   20,S
  99BF: 39              RTS
  99C0: CC 00 07        LDD    #$0007
  99C3: 34 06           PSHS   A,B
  99C5: E6 E8 19        LDB    25,S
  99C8: 4F              CLRA
  99C9: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  99CC: 32 62           LEAS   2,S
  99CE: E6 E8 17        LDB    23,S
  99D1: 4F              CLRA
  99D2: BE EE 3A        LDX    $EE3A
  99D5: 30 8B           LEAX   D,X
  99D7: 6F 84           CLR    ,X
  99D9: CC 00 04        LDD    #$0004
  99DC: 34 06           PSHS   A,B
  99DE: E6 E8 19        LDB    25,S
  99E1: 4F              CLRA
  99E2: 17 0A 6E        LBSR   $A453                ; -> b1_sub_A453
  99E5: 32 62           LEAS   2,S
  99E7: ED 64           STD    4,S
  99E9: E6 E8 17        LDB    23,S
  99EC: 4F              CLRA
  99ED: BE EE 3A        LDX    $EE3A
  99F0: 30 8B           LEAX   D,X
  99F2: C6 FF           LDB    #$FF
  99F4: E7 84           STB    ,X
  99F6: CC 00 04        LDD    #$0004
  99F9: 34 06           PSHS   A,B
  99FB: E6 E8 19        LDB    25,S
  99FE: 4F              CLRA
  99FF: 17 0A 51        LBSR   $A453                ; -> b1_sub_A453
  9A02: 32 62           LEAS   2,S
  9A04: ED 62           STD    2,S
  9A06: EC 64           LDD    4,S
  9A08: A3 62           SUBD   2,S
  9A0A: E7 E4           STB    ,S
  9A0C: CC 00 58        LDD    #$0058
  9A0F: CE 00 00        LDU    #$0000
  9A12: AE E8 12        LDX    18,S
  9A15: ED 03           STD    3,X
  9A17: EF 01           STU    1,X
  9A19: CC 00 84        LDD    #$0084
  9A1C: CE 00 00        LDU    #$0000
  9A1F: AE E8 12        LDX    18,S
  9A22: ED 07           STD    7,X
  9A24: EF 05           STU    5,X
  9A26: E6 E4           LDB    ,S
  9A28: 4F              CLRA
  9A29: CE 00 00        LDU    #$0000
  9A2C: AE E8 12        LDX    18,S
  9A2F: ED 0B           STD    11,X
  9A31: EF 09           STU    9,X
  9A33: E6 E4           LDB    ,S
  9A35: 4F              CLRA
  9A36: CE 00 00        LDU    #$0000
  9A39: 34 06           PSHS   A,B
  9A3B: 34 40           PSHS   U
  9A3D: AE E8 16        LDX    22,S
  9A40: EC 03           LDD    3,X
  9A42: EE 01           LDU    1,X
  9A44: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  9A47: 2E 16           BGT    $9A5F
  9A49: E6 E4           LDB    ,S
  9A4B: 4F              CLRA
  9A4C: CE 00 00        LDU    #$0000
  9A4F: 34 06           PSHS   A,B
  9A51: 34 40           PSHS   U
  9A53: AE E8 16        LDX    22,S
  9A56: EC 07           LDD    7,X
  9A58: EE 05           LDU    5,X
  9A5A: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  9A5D: 2C 09           BGE    $9A68
  9A5F: C6 35           LDB    #$35
  9A61: E7 F8 12        STB    [18,S]
  9A64: 32 E8 14        LEAS   20,S
  9A67: 39              RTS
  9A68: E6 E8 17        LDB    23,S
  9A6B: 4F              CLRA
  9A6C: BE EE 3A        LDX    $EE3A
  9A6F: 30 8B           LEAX   D,X
  9A71: C6 80           LDB    #$80
  9A73: E7 84           STB    ,X
  9A75: CC 28 00        LDD    #$2800
  9A78: 34 06           PSHS   A,B
  9A7A: E6 E8 19        LDB    25,S
  9A7D: 4F              CLRA
  9A7E: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9A81: 32 62           LEAS   2,S
  9A83: CC 00 3E        LDD    #$003E
  9A86: 17 0A 2C        LBSR   $A4B5                ; -> b1_sub_A4B5
  9A89: CC 00 04        LDD    #$0004
  9A8C: 34 06           PSHS   A,B
  9A8E: E6 E8 19        LDB    25,S
  9A91: 4F              CLRA
  9A92: 17 09 BE        LBSR   $A453                ; -> b1_sub_A453
  9A95: 32 62           LEAS   2,S
  9A97: ED 64           STD    4,S
  9A99: CC 18 00        LDD    #$1800
  9A9C: 34 06           PSHS   A,B
  9A9E: E6 E8 19        LDB    25,S
  9AA1: 4F              CLRA
  9AA2: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9AA5: 32 62           LEAS   2,S
  9AA7: CC 00 3E        LDD    #$003E
  9AAA: 17 0A 08        LBSR   $A4B5                ; -> b1_sub_A4B5
  9AAD: CC 00 04        LDD    #$0004
  9AB0: 34 06           PSHS   A,B
  9AB2: E6 E8 19        LDB    25,S
  9AB5: 4F              CLRA
  9AB6: 17 09 9A        LBSR   $A453                ; -> b1_sub_A453
  9AB9: 32 62           LEAS   2,S
  9ABB: ED 62           STD    2,S
  9ABD: EC 64           LDD    4,S
  9ABF: A3 62           SUBD   2,S
  9AC1: E7 E4           STB    ,S
  9AC3: CC 00 67        LDD    #$0067
  9AC6: CE 00 00        LDU    #$0000
  9AC9: AE E8 12        LDX    18,S
  9ACC: ED 03           STD    3,X
  9ACE: EF 01           STU    1,X
  9AD0: CC 00 99        LDD    #$0099
  9AD3: CE 00 00        LDU    #$0000
  9AD6: AE E8 12        LDX    18,S
  9AD9: ED 07           STD    7,X
  9ADB: EF 05           STU    5,X
  9ADD: E6 E4           LDB    ,S
  9ADF: 4F              CLRA
  9AE0: CE 00 00        LDU    #$0000
  9AE3: AE E8 12        LDX    18,S
  9AE6: ED 0B           STD    11,X
  9AE8: EF 09           STU    9,X
  9AEA: E6 E4           LDB    ,S
  9AEC: 4F              CLRA
  9AED: CE 00 00        LDU    #$0000
  9AF0: 34 06           PSHS   A,B
  9AF2: 34 40           PSHS   U
  9AF4: AE E8 16        LDX    22,S
  9AF7: EC 03           LDD    3,X
  9AF9: EE 01           LDU    1,X
  9AFB: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  9AFE: 2E 16           BGT    $9B16
  9B00: E6 E4           LDB    ,S
  9B02: 4F              CLRA
  9B03: CE 00 00        LDU    #$0000
  9B06: 34 06           PSHS   A,B
  9B08: 34 40           PSHS   U
  9B0A: AE E8 16        LDX    22,S
  9B0D: EC 07           LDD    7,X
  9B0F: EE 05           LDU    5,X
  9B11: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  9B14: 2C 09           BGE    $9B1F
  9B16: C6 36           LDB    #$36
  9B18: E7 F8 12        STB    [18,S]
  9B1B: 32 E8 14        LEAS   20,S
  9B1E: 39              RTS
  9B1F: CC 21 86        LDD    #$2186
  9B22: 34 06           PSHS   A,B
  9B24: E6 E8 19        LDB    25,S
  9B27: 4F              CLRA
  9B28: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9B2B: 32 62           LEAS   2,S
  9B2D: CC 00 3E        LDD    #$003E
  9B30: 17 09 82        LBSR   $A4B5                ; -> b1_sub_A4B5
  9B33: CC 00 04        LDD    #$0004
  9B36: 34 06           PSHS   A,B
  9B38: E6 E8 19        LDB    25,S
  9B3B: 4F              CLRA
  9B3C: 17 09 14        LBSR   $A453                ; -> b1_sub_A453
  9B3F: 32 62           LEAS   2,S
  9B41: ED 68           STD    8,S
  9B43: CC 1E 7A        LDD    #$1E7A
  9B46: 34 06           PSHS   A,B
  9B48: E6 E8 19        LDB    25,S
  9B4B: 4F              CLRA
  9B4C: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9B4F: 32 62           LEAS   2,S
  9B51: CC 00 3E        LDD    #$003E
  9B54: 17 09 5E        LBSR   $A4B5                ; -> b1_sub_A4B5
  9B57: CC 00 04        LDD    #$0004
  9B5A: 34 06           PSHS   A,B
  9B5C: E6 E8 19        LDB    25,S
  9B5F: 4F              CLRA
  9B60: 17 08 F0        LBSR   $A453                ; -> b1_sub_A453
  9B63: 32 62           LEAS   2,S
  9B65: ED 66           STD    6,S
  9B67: E6 E8 17        LDB    23,S
  9B6A: 86 02           LDA    #$02
  9B6C: 3D              MUL
  9B6D: BE EE 3C        LDX    $EE3C
  9B70: 30 8B           LEAX   D,X
  9B72: CC 06 A9        LDD    #$06A9
  9B75: ED 84           STD    ,X
  9B77: CC 21 86        LDD    #$2186
  9B7A: 34 06           PSHS   A,B
  9B7C: E6 E8 19        LDB    25,S
  9B7F: 4F              CLRA
  9B80: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9B83: 32 62           LEAS   2,S
  9B85: CC 00 3E        LDD    #$003E
  9B88: 17 09 2A        LBSR   $A4B5                ; -> b1_sub_A4B5
  9B8B: CC 00 04        LDD    #$0004
  9B8E: 34 06           PSHS   A,B
  9B90: E6 E8 19        LDB    25,S
  9B93: 4F              CLRA
  9B94: 17 08 BC        LBSR   $A453                ; -> b1_sub_A453
  9B97: 32 62           LEAS   2,S
  9B99: ED 6C           STD    12,S
  9B9B: CC 1E 7A        LDD    #$1E7A
  9B9E: 34 06           PSHS   A,B
  9BA0: E6 E8 19        LDB    25,S
  9BA3: 4F              CLRA
  9BA4: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9BA7: 32 62           LEAS   2,S
  9BA9: CC 00 3E        LDD    #$003E
  9BAC: 17 09 06        LBSR   $A4B5                ; -> b1_sub_A4B5
  9BAF: CC 00 04        LDD    #$0004
  9BB2: 34 06           PSHS   A,B
  9BB4: E6 E8 19        LDB    25,S
  9BB7: 4F              CLRA
  9BB8: 17 08 98        LBSR   $A453                ; -> b1_sub_A453
  9BBB: 32 62           LEAS   2,S
  9BBD: ED 6A           STD    10,S
  9BBF: EC 6C           LDD    12,S
  9BC1: A3 6A           SUBD   10,S
  9BC3: 34 06           PSHS   A,B
  9BC5: EC 6A           LDD    10,S
  9BC7: A3 68           SUBD   8,S
  9BC9: BD E4 97        JSR    $E497                ; -> crt_b1_E497
  9BCC: E7 E4           STB    ,S
  9BCE: CC 00 04        LDD    #$0004
  9BD1: CE 00 00        LDU    #$0000
  9BD4: AE E8 12        LDX    18,S
  9BD7: ED 03           STD    3,X
  9BD9: EF 01           STU    1,X
  9BDB: CC 00 06        LDD    #$0006
  9BDE: CE 00 00        LDU    #$0000
  9BE1: AE E8 12        LDX    18,S
  9BE4: ED 07           STD    7,X
  9BE6: EF 05           STU    5,X
  9BE8: E6 E4           LDB    ,S
  9BEA: 4F              CLRA
  9BEB: CE 00 00        LDU    #$0000
  9BEE: AE E8 12        LDX    18,S
  9BF1: ED 0B           STD    11,X
  9BF3: EF 09           STU    9,X
  9BF5: E6 E4           LDB    ,S
  9BF7: 4F              CLRA
  9BF8: CE 00 00        LDU    #$0000
  9BFB: 34 06           PSHS   A,B
  9BFD: 34 40           PSHS   U
  9BFF: AE E8 16        LDX    22,S
  9C02: EC 03           LDD    3,X
  9C04: EE 01           LDU    1,X
  9C06: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  9C09: 2E 16           BGT    $9C21
  9C0B: E6 E4           LDB    ,S
  9C0D: 4F              CLRA
  9C0E: CE 00 00        LDU    #$0000
  9C11: 34 06           PSHS   A,B
  9C13: 34 40           PSHS   U
  9C15: AE E8 16        LDX    22,S
  9C18: EC 07           LDD    7,X
  9C1A: EE 05           LDU    5,X
  9C1C: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  9C1F: 2C 09           BGE    $9C2A
  9C21: C6 37           LDB    #$37
  9C23: E7 F8 12        STB    [18,S]
  9C26: 32 E8 14        LEAS   20,S
  9C29: 39              RTS
  9C2A: E6 E8 17        LDB    23,S
  9C2D: 86 02           LDA    #$02
  9C2F: 3D              MUL
  9C30: BE EE 3C        LDX    $EE3C
  9C33: 30 8B           LEAX   D,X
  9C35: CC 01 55        LDD    #$0155
  9C38: ED 84           STD    ,X
  9C3A: 6F 61           CLR    1,S
  9C3C: 16 02 10        LBRA   $9E4F
  9C3F: C6 01           LDB    #$01
  9C41: E7 9F EE 22     STB    [$EE22]
  9C45: C6 40           LDB    #$40
  9C47: A6 E8 17        LDA    23,S
  9C4A: 27 04           BEQ    $9C50
  9C4C: 58              ASLB
  9C4D: 4A              DECA
  9C4E: 26 FC           BNE    $9C4C
  9C50: 34 04           PSHS   B
  9C52: E6 9F EE 20     LDB    [$EE20]
  9C56: EA E0           ORB    ,S+
  9C58: E7 9F EE 20     STB    [$EE20]
  9C5C: CC 23 CF        LDD    #$23CF
  9C5F: 34 06           PSHS   A,B
  9C61: E6 E8 19        LDB    25,S
  9C64: 4F              CLRA
  9C65: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9C68: 32 62           LEAS   2,S
  9C6A: CC 00 3E        LDD    #$003E
  9C6D: 17 08 45        LBSR   $A4B5                ; -> b1_sub_A4B5
  9C70: CC 00 01        LDD    #$0001
  9C73: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  9C76: C6 40           LDB    #$40
  9C78: A6 E8 17        LDA    23,S
  9C7B: 27 04           BEQ    $9C81
  9C7D: 58              ASLB
  9C7E: 4A              DECA
  9C7F: 26 FC           BNE    $9C7D
  9C81: 53              COMB
  9C82: 34 04           PSHS   B
  9C84: E6 9F EE 20     LDB    [$EE20]
  9C88: E4 E0           ANDB   ,S+
  9C8A: E7 9F EE 20     STB    [$EE20]
  9C8E: CC 00 01        LDD    #$0001
  9C91: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  9C94: CC 00 80        LDD    #$0080
  9C97: CE 00 00        LDU    #$0000
  9C9A: AE E8 12        LDX    18,S
  9C9D: ED 03           STD    3,X
  9C9F: EF 01           STU    1,X
  9CA1: CC 00 FF        LDD    #$00FF
  9CA4: CE 00 00        LDU    #$0000
  9CA7: AE E8 12        LDX    18,S
  9CAA: ED 07           STD    7,X
  9CAC: EF 05           STU    5,X
  9CAE: E6 E8 17        LDB    23,S
  9CB1: 4F              CLRA
  9CB2: 34 06           PSHS   A,B
  9CB4: CC 00 01        LDD    #$0001
  9CB7: A3 E1           SUBD   ,S++
  9CB9: 8E 00 02        LDX    #$0002
  9CBC: E6 8B           LDB    D,X
  9CBE: 4F              CLRA
  9CBF: CE 00 00        LDU    #$0000
  9CC2: AE E8 12        LDX    18,S
  9CC5: ED 0B           STD    11,X
  9CC7: EF 09           STU    9,X
  9CC9: AE E8 12        LDX    18,S
  9CCC: EC 0B           LDD    11,X
  9CCE: EE 09           LDU    9,X
  9CD0: AE E8 12        LDX    18,S
  9CD3: 30 01           LEAX   1,X
  9CD5: BD E2 DB        JSR    $E2DB                ; -> crt_b1_E2DB
  9CD8: 2D 11           BLT    $9CEB
  9CDA: AE E8 12        LDX    18,S
  9CDD: EC 0B           LDD    11,X
  9CDF: EE 09           LDU    9,X
  9CE1: AE E8 12        LDX    18,S
  9CE4: 30 05           LEAX   5,X
  9CE6: BD E2 DB        JSR    $E2DB                ; -> crt_b1_E2DB
  9CE9: 2F 09           BLE    $9CF4
  9CEB: C6 38           LDB    #$38
  9CED: E7 F8 12        STB    [18,S]
  9CF0: 32 E8 14        LEAS   20,S
  9CF3: 39              RTS
  9CF4: CC 00 FF        LDD    #$00FF
  9CF7: CE 00 00        LDU    #$0000
  9CFA: AE E8 12        LDX    18,S
  9CFD: ED 03           STD    3,X
  9CFF: EF 01           STU    1,X
  9D01: CC 00 FF        LDD    #$00FF
  9D04: CE 00 00        LDU    #$0000
  9D07: AE E8 12        LDX    18,S
  9D0A: ED 07           STD    7,X
  9D0C: EF 05           STU    5,X
  9D0E: E6 E8 17        LDB    23,S
  9D11: 4F              CLRA
  9D12: 34 06           PSHS   A,B
  9D14: CC 00 03        LDD    #$0003
  9D17: A3 E1           SUBD   ,S++
  9D19: 8E 00 02        LDX    #$0002
  9D1C: E6 8B           LDB    D,X
  9D1E: 4F              CLRA
  9D1F: CE 00 00        LDU    #$0000
  9D22: AE E8 12        LDX    18,S
  9D25: ED 0B           STD    11,X
  9D27: EF 09           STU    9,X
  9D29: E6 E8 17        LDB    23,S
  9D2C: 4F              CLRA
  9D2D: 34 06           PSHS   A,B
  9D2F: CC 00 03        LDD    #$0003
  9D32: A3 E1           SUBD   ,S++
  9D34: 8E 00 02        LDX    #$0002
  9D37: E6 8B           LDB    D,X
  9D39: C1 FF           CMPB   #$FF
  9D3B: 24 09           BCC    $9D46
  9D3D: C6 38           LDB    #$38
  9D3F: E7 F8 12        STB    [18,S]
  9D42: 32 E8 14        LEAS   20,S
  9D45: 39              RTS
  9D46: C6 01           LDB    #$01
  9D48: E7 9F EE 22     STB    [$EE22]
  9D4C: C6 40           LDB    #$40
  9D4E: A6 E8 17        LDA    23,S
  9D51: 27 04           BEQ    $9D57
  9D53: 58              ASLB
  9D54: 4A              DECA
  9D55: 26 FC           BNE    $9D53
  9D57: 34 04           PSHS   B
  9D59: E6 9F EE 20     LDB    [$EE20]
  9D5D: EA E0           ORB    ,S+
  9D5F: E7 9F EE 20     STB    [$EE20]
  9D63: CC 1C 31        LDD    #$1C31
  9D66: 34 06           PSHS   A,B
  9D68: E6 E8 19        LDB    25,S
  9D6B: 4F              CLRA
  9D6C: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9D6F: 32 62           LEAS   2,S
  9D71: CC 00 3E        LDD    #$003E
  9D74: 17 07 3E        LBSR   $A4B5                ; -> b1_sub_A4B5
  9D77: CC 00 01        LDD    #$0001
  9D7A: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  9D7D: C6 40           LDB    #$40
  9D7F: A6 E8 17        LDA    23,S
  9D82: 27 04           BEQ    $9D88
  9D84: 58              ASLB
  9D85: 4A              DECA
  9D86: 26 FC           BNE    $9D84
  9D88: 53              COMB
  9D89: 34 04           PSHS   B
  9D8B: E6 9F EE 20     LDB    [$EE20]
  9D8F: E4 E0           ANDB   ,S+
  9D91: E7 9F EE 20     STB    [$EE20]
  9D95: CC 00 01        LDD    #$0001
  9D98: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  9D9B: CC 00 00        LDD    #$0000
  9D9E: CE 00 00        LDU    #$0000
  9DA1: AE E8 12        LDX    18,S
  9DA4: ED 03           STD    3,X
  9DA6: EF 01           STU    1,X
  9DA8: CC 00 80        LDD    #$0080
  9DAB: CE 00 00        LDU    #$0000
  9DAE: AE E8 12        LDX    18,S
  9DB1: ED 07           STD    7,X
  9DB3: EF 05           STU    5,X
  9DB5: E6 E8 17        LDB    23,S
  9DB8: 4F              CLRA
  9DB9: 34 06           PSHS   A,B
  9DBB: CC 00 01        LDD    #$0001
  9DBE: A3 E1           SUBD   ,S++
  9DC0: 8E 00 02        LDX    #$0002
  9DC3: E6 8B           LDB    D,X
  9DC5: 4F              CLRA
  9DC6: CE 00 00        LDU    #$0000
  9DC9: AE E8 12        LDX    18,S
  9DCC: ED 0B           STD    11,X
  9DCE: EF 09           STU    9,X
  9DD0: AE E8 12        LDX    18,S
  9DD3: EC 0B           LDD    11,X
  9DD5: EE 09           LDU    9,X
  9DD7: AE E8 12        LDX    18,S
  9DDA: 30 01           LEAX   1,X
  9DDC: BD E2 DB        JSR    $E2DB                ; -> crt_b1_E2DB
  9DDF: 2D 11           BLT    $9DF2
  9DE1: AE E8 12        LDX    18,S
  9DE4: EC 0B           LDD    11,X
  9DE6: EE 09           LDU    9,X
  9DE8: AE E8 12        LDX    18,S
  9DEB: 30 05           LEAX   5,X
  9DED: BD E2 DB        JSR    $E2DB                ; -> crt_b1_E2DB
  9DF0: 2F 09           BLE    $9DFB
  9DF2: C6 39           LDB    #$39
  9DF4: E7 F8 12        STB    [18,S]
  9DF7: 32 E8 14        LEAS   20,S
  9DFA: 39              RTS
  9DFB: CC 00 00        LDD    #$0000
  9DFE: CE 00 00        LDU    #$0000
  9E01: AE E8 12        LDX    18,S
  9E04: ED 03           STD    3,X
  9E06: EF 01           STU    1,X
  9E08: CC 00 00        LDD    #$0000
  9E0B: CE 00 00        LDU    #$0000
  9E0E: AE E8 12        LDX    18,S
  9E11: ED 07           STD    7,X
  9E13: EF 05           STU    5,X
  9E15: E6 E8 17        LDB    23,S
  9E18: 4F              CLRA
  9E19: 34 06           PSHS   A,B
  9E1B: CC 00 03        LDD    #$0003
  9E1E: A3 E1           SUBD   ,S++
  9E20: 8E 00 02        LDX    #$0002
  9E23: E6 8B           LDB    D,X
  9E25: 4F              CLRA
  9E26: CE 00 00        LDU    #$0000
  9E29: AE E8 12        LDX    18,S
  9E2C: ED 0B           STD    11,X
  9E2E: EF 09           STU    9,X
  9E30: E6 E8 17        LDB    23,S
  9E33: 4F              CLRA
  9E34: 34 06           PSHS   A,B
  9E36: CC 00 03        LDD    #$0003
  9E39: A3 E1           SUBD   ,S++
  9E3B: 8E 00 02        LDX    #$0002
  9E3E: E6 8B           LDB    D,X
  9E40: C1 00           CMPB   #$00
  9E42: 23 09           BLS    $9E4D
  9E44: C6 39           LDB    #$39
  9E46: E7 F8 12        STB    [18,S]
  9E49: 32 E8 14        LEAS   20,S
  9E4C: 39              RTS
  9E4D: 6C 61           INC    1,S
  9E4F: E6 61           LDB    1,S
  9E51: C1 04           CMPB   #$04
  9E53: 10 25 FD E8     LBCS   $9C3F
  9E57: 32 E8 14        LEAS   20,S
  9E5A: 39              RTS

; -------------------------------------------------------------------------
; test_08_strobes @ $9E5B: Self-Test 8: Acquisition Strobes & counter verification
; -------------------------------------------------------------------------
test_08_strobes:
  9E5B: 34 06           PSHS   A,B
  9E5D: 32 7E           LEAS   -2,S
  9E5F: CC 00 07        LDD    #$0007
  9E62: 34 06           PSHS   A,B
  9E64: 5F              CLRB
  9E65: 4F              CLRA
  9E66: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  9E69: 32 62           LEAS   2,S
  9E6B: CC 00 07        LDD    #$0007
  9E6E: 34 06           PSHS   A,B
  9E70: CC 00 01        LDD    #$0001
  9E73: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  9E76: 32 62           LEAS   2,S
  9E78: E6 9F EE 20     LDB    [$EE20]
  9E7C: CA C0           ORB    #$C0
  9E7E: E7 9F EE 20     STB    [$EE20]
  9E82: CC 01 55        LDD    #$0155
  9E85: ED 9F EE 3C     STD    [$EE3C]
  9E89: CC 01 55        LDD    #$0155
  9E8C: BE EE 3C        LDX    $EE3C
  9E8F: ED 02           STD    2,X
  9E91: CC 20 00        LDD    #$2000
  9E94: 34 06           PSHS   A,B
  9E96: 5F              CLRB
  9E97: 4F              CLRA
  9E98: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9E9B: 32 62           LEAS   2,S
  9E9D: CC 20 00        LDD    #$2000
  9EA0: 34 06           PSHS   A,B
  9EA2: CC 00 01        LDD    #$0001
  9EA5: BD 8B 21        JSR    $8B21                ; -> b1_sub_8B21
  9EA8: 32 62           LEAS   2,S
  9EAA: C6 80           LDB    #$80
  9EAC: E7 9F EE 3A     STB    [$EE3A]
  9EB0: C6 80           LDB    #$80
  9EB2: BE EE 3A        LDX    $EE3A
  9EB5: E7 01           STB    1,X
  9EB7: CC 00 01        LDD    #$0001
  9EBA: 34 06           PSHS   A,B
  9EBC: CC 00 08        LDD    #$0008
  9EBF: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  9EC2: 32 62           LEAS   2,S
  9EC4: CC 00 01        LDD    #$0001
  9EC7: 34 06           PSHS   A,B
  9EC9: CC 00 04        LDD    #$0004
  9ECC: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  9ECF: 32 62           LEAS   2,S
  9ED1: E6 9F EE 1A     LDB    [$EE1A]
  9ED5: C4 FD           ANDB   #$FD
  9ED7: E7 9F EE 1A     STB    [$EE1A]
  9EDB: C6 01           LDB    #$01
  9EDD: E7 9F EE 22     STB    [$EE22]
  9EE1: 5F              CLRB
  9EE2: 4F              CLRA
  9EE3: ED E4           STD    ,S
  9EE5: 20 0C           BRA    $9EF3
  9EE7: CC 00 01        LDD    #$0001
  9EEA: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  9EED: 6C 61           INC    1,S
  9EEF: 26 02           BNE    $9EF3
  9EF1: 6C E4           INC    ,S
  9EF3: EC E4           LDD    ,S
  9EF5: 10 83 00 08     CMPD   #$0008
  9EF9: 25 EC           BCS    $9EE7
  9EFB: C6 01           LDB    #$01
  9EFD: E7 9F EE 22     STB    [$EE22]
  9F01: 5F              CLRB
  9F02: 4F              CLRA
  9F03: ED E4           STD    ,S
  9F05: 20 1D           BRA    $9F24
  9F07: EC E4           LDD    ,S
  9F09: 8E 00 02        LDX    #$0002
  9F0C: 30 8B           LEAX   D,X
  9F0E: C6 DE           LDB    #$DE
  9F10: E7 84           STB    ,X
  9F12: EC E4           LDD    ,S
  9F14: 8E 00 03        LDX    #$0003
  9F17: 30 8B           LEAX   D,X
  9F19: C6 BC           LDB    #$BC
  9F1B: E7 84           STB    ,X
  9F1D: EC E4           LDD    ,S
  9F1F: C3 00 02        ADDD   #$0002
  9F22: ED E4           STD    ,S
  9F24: EC E4           LDD    ,S
  9F26: 10 83 28 00     CMPD   #$2800
  9F2A: 25 DB           BCS    $9F07
  9F2C: 5F              CLRB
  9F2D: 4F              CLRA
  9F2E: ED E4           STD    ,S
  9F30: 16 01 36        LBRA   $A069
  9F33: EC E4           LDD    ,S
  9F35: 8E 00 02        LDX    #$0002
  9F38: E6 8B           LDB    D,X
  9F3A: C1 DE           CMPB   #$DE
  9F3C: 27 31           BEQ    $9F6F
  9F3E: C6 31           LDB    #$31
  9F40: E7 F8 02        STB    [2,S]
  9F43: CC 00 DE        LDD    #$00DE
  9F46: CE 00 00        LDU    #$0000
  9F49: AE 62           LDX    2,S
  9F4B: ED 03           STD    3,X
  9F4D: EF 01           STU    1,X
  9F4F: CC 00 DE        LDD    #$00DE
  9F52: CE 00 00        LDU    #$0000
  9F55: AE 62           LDX    2,S
  9F57: ED 07           STD    7,X
  9F59: EF 05           STU    5,X
  9F5B: EC E4           LDD    ,S
  9F5D: 8E 00 02        LDX    #$0002
  9F60: E6 8B           LDB    D,X
  9F62: 4F              CLRA
  9F63: CE 00 00        LDU    #$0000
  9F66: AE 62           LDX    2,S
  9F68: ED 0B           STD    11,X
  9F6A: EF 09           STU    9,X
  9F6C: 32 64           LEAS   4,S
  9F6E: 39              RTS
  9F6F: EC E4           LDD    ,S
  9F71: 8E 00 03        LDX    #$0003
  9F74: E6 8B           LDB    D,X
  9F76: C1 BC           CMPB   #$BC
  9F78: 27 31           BEQ    $9FAB
  9F7A: C6 31           LDB    #$31
  9F7C: E7 F8 02        STB    [2,S]
  9F7F: CC 00 BC        LDD    #$00BC
  9F82: CE 00 00        LDU    #$0000
  9F85: AE 62           LDX    2,S
  9F87: ED 03           STD    3,X
  9F89: EF 01           STU    1,X
  9F8B: CC 00 BC        LDD    #$00BC
  9F8E: CE 00 00        LDU    #$0000
  9F91: AE 62           LDX    2,S
  9F93: ED 07           STD    7,X
  9F95: EF 05           STU    5,X
  9F97: EC E4           LDD    ,S
  9F99: 8E 00 03        LDX    #$0003
  9F9C: E6 8B           LDB    D,X
  9F9E: 4F              CLRA
  9F9F: CE 00 00        LDU    #$0000
  9FA2: AE 62           LDX    2,S
  9FA4: ED 0B           STD    11,X
  9FA6: EF 09           STU    9,X
  9FA8: 32 64           LEAS   4,S
  9FAA: 39              RTS
  9FAB: CC 00 01        LDD    #$0001
  9FAE: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  9FB1: EC E4           LDD    ,S
  9FB3: 8E 00 02        LDX    #$0002
  9FB6: E6 8B           LDB    D,X
  9FB8: C1 60           CMPB   #$60
  9FBA: 25 08           BCS    $9FC4
  9FBC: EC E4           LDD    ,S
  9FBE: E6 8B           LDB    D,X
  9FC0: C1 A0           CMPB   #$A0
  9FC2: 23 31           BLS    $9FF5
  9FC4: C6 32           LDB    #$32
  9FC6: E7 F8 02        STB    [2,S]
  9FC9: CC 00 60        LDD    #$0060
  9FCC: CE 00 00        LDU    #$0000
  9FCF: AE 62           LDX    2,S
  9FD1: ED 03           STD    3,X
  9FD3: EF 01           STU    1,X
  9FD5: CC 00 A0        LDD    #$00A0
  9FD8: CE 00 00        LDU    #$0000
  9FDB: AE 62           LDX    2,S
  9FDD: ED 07           STD    7,X
  9FDF: EF 05           STU    5,X
  9FE1: EC E4           LDD    ,S
  9FE3: 8E 00 02        LDX    #$0002
  9FE6: E6 8B           LDB    D,X
  9FE8: 4F              CLRA
  9FE9: CE 00 00        LDU    #$0000
  9FEC: AE 62           LDX    2,S
  9FEE: ED 0B           STD    11,X
  9FF0: EF 09           STU    9,X
  9FF2: 32 64           LEAS   4,S
  9FF4: 39              RTS
  9FF5: EC E4           LDD    ,S
  9FF7: 8E 00 03        LDX    #$0003
  9FFA: E6 8B           LDB    D,X
  9FFC: C1 60           CMPB   #$60
  9FFE: 25 08           BCS    $A008
  A000: EC E4           LDD    ,S
  A002: E6 8B           LDB    D,X
  A004: C1 A0           CMPB   #$A0
  A006: 23 31           BLS    $A039
  A008: C6 32           LDB    #$32
  A00A: E7 F8 02        STB    [2,S]
  A00D: CC 00 60        LDD    #$0060
  A010: CE 00 00        LDU    #$0000
  A013: AE 62           LDX    2,S
  A015: ED 03           STD    3,X
  A017: EF 01           STU    1,X
  A019: CC 00 A0        LDD    #$00A0
  A01C: CE 00 00        LDU    #$0000
  A01F: AE 62           LDX    2,S
  A021: ED 07           STD    7,X
  A023: EF 05           STU    5,X
  A025: EC E4           LDD    ,S
  A027: 8E 00 03        LDX    #$0003
  A02A: E6 8B           LDB    D,X
  A02C: 4F              CLRA
  A02D: CE 00 00        LDU    #$0000
  A030: AE 62           LDX    2,S
  A032: ED 0B           STD    11,X
  A034: EF 09           STU    9,X
  A036: 32 64           LEAS   4,S
  A038: 39              RTS
  A039: CC 00 60        LDD    #$0060
  A03C: CE 00 00        LDU    #$0000
  A03F: AE 62           LDX    2,S
  A041: ED 03           STD    3,X
  A043: EF 01           STU    1,X
  A045: CC 00 A0        LDD    #$00A0
  A048: CE 00 00        LDU    #$0000
  A04B: AE 62           LDX    2,S
  A04D: ED 07           STD    7,X
  A04F: EF 05           STU    5,X
  A051: EC E4           LDD    ,S
  A053: 8E 00 03        LDX    #$0003
  A056: E6 8B           LDB    D,X
  A058: 4F              CLRA
  A059: CE 00 00        LDU    #$0000
  A05C: AE 62           LDX    2,S
  A05E: ED 0B           STD    11,X
  A060: EF 09           STU    9,X
  A062: EC E4           LDD    ,S
  A064: C3 00 02        ADDD   #$0002
  A067: ED E4           STD    ,S
  A069: EC E4           LDD    ,S
  A06B: 10 83 28 00     CMPD   #$2800
  A06F: 10 25 FE C0     LBCS   $9F33
  A073: 32 64           LEAS   4,S
  A075: 39              RTS

; -------------------------------------------------------------------------
; test_09_gain @ $A076: Self-Test 9: Variable Gain DAC & attenuator check
; -------------------------------------------------------------------------
test_09_gain:
  A076: 34 06           PSHS   A,B
  A078: EC E4           LDD    ,S
  A07A: 34 06           PSHS   A,B
  A07C: CC 00 31        LDD    #$0031
  A07F: 34 06           PSHS   A,B
  A081: CC 00 90        LDD    #$0090
  A084: 34 06           PSHS   A,B
  A086: CC 00 0C        LDD    #$000C
  A089: 34 06           PSHS   A,B
  A08B: FC EE 3C        LDD    $EE3C
  A08E: 17 02 25        LBSR   $A2B6                ; -> b1_sub_A2B6
  A091: 32 68           LEAS   8,S
  A093: ED 7E           STD    -2,S
  A095: 27 03           BEQ    $A09A
  A097: 32 62           LEAS   2,S
  A099: 39              RTS
  A09A: EC E4           LDD    ,S
  A09C: 34 06           PSHS   A,B
  A09E: CC 00 32        LDD    #$0032
  A0A1: 34 06           PSHS   A,B
  A0A3: CC 00 91        LDD    #$0091
  A0A6: 34 06           PSHS   A,B
  A0A8: CC 00 0C        LDD    #$000C
  A0AB: 34 06           PSHS   A,B
  A0AD: FC EE 3C        LDD    $EE3C
  A0B0: C3 00 02        ADDD   #$0002
  A0B3: 17 02 00        LBSR   $A2B6                ; -> b1_sub_A2B6
  A0B6: 32 68           LEAS   8,S
  A0B8: ED 7E           STD    -2,S
  A0BA: 27 03           BEQ    $A0BF
  A0BC: 32 62           LEAS   2,S
  A0BE: 39              RTS
  A0BF: 32 62           LEAS   2,S
  A0C1: 39              RTS

; -------------------------------------------------------------------------
; test_10_offset @ $A0C2: Self-Test 10: Signal Offset DAC linearity check
; -------------------------------------------------------------------------
test_10_offset:
  A0C2: 34 06           PSHS   A,B
  A0C4: EC E4           LDD    ,S
  A0C6: 34 06           PSHS   A,B
  A0C8: CC 00 31        LDD    #$0031
  A0CB: 34 06           PSHS   A,B
  A0CD: CC 00 2A        LDD    #$002A
  A0D0: 34 06           PSHS   A,B
  A0D2: CC 00 0E        LDD    #$000E
  A0D5: 34 06           PSHS   A,B
  A0D7: FC EE 36        LDD    $EE36
  A0DA: 17 01 D9        LBSR   $A2B6                ; -> b1_sub_A2B6
  A0DD: 32 68           LEAS   8,S
  A0DF: ED 7E           STD    -2,S
  A0E1: 27 03           BEQ    $A0E6
  A0E3: 32 62           LEAS   2,S
  A0E5: 39              RTS
  A0E6: EC E4           LDD    ,S
  A0E8: 34 06           PSHS   A,B
  A0EA: CC 00 32        LDD    #$0032
  A0ED: 34 06           PSHS   A,B
  A0EF: CC 00 2B        LDD    #$002B
  A0F2: 34 06           PSHS   A,B
  A0F4: CC 00 0E        LDD    #$000E
  A0F7: 34 06           PSHS   A,B
  A0F9: FC EE 38        LDD    $EE38
  A0FC: 17 01 B7        LBSR   $A2B6                ; -> b1_sub_A2B6
  A0FF: 32 68           LEAS   8,S
  A101: ED 7E           STD    -2,S
  A103: 27 03           BEQ    $A108
  A105: 32 62           LEAS   2,S
  A107: 39              RTS
  A108: 32 62           LEAS   2,S
  A10A: 39              RTS

; -------------------------------------------------------------------------
; test_11_correction @ $A10B: Self-Test 11: Offset Correction DAC check
; -------------------------------------------------------------------------
test_11_correction:
  A10B: 34 06           PSHS   A,B
  A10D: EC E4           LDD    ,S
  A10F: 34 06           PSHS   A,B
  A111: CC 00 31        LDD    #$0031
  A114: 34 06           PSHS   A,B
  A116: CC 00 18        LDD    #$0018
  A119: 34 06           PSHS   A,B
  A11B: CC 00 08        LDD    #$0008
  A11E: 34 06           PSHS   A,B
  A120: FC EE 3A        LDD    $EE3A
  A123: 17 01 90        LBSR   $A2B6                ; -> b1_sub_A2B6
  A126: 32 68           LEAS   8,S
  A128: ED 7E           STD    -2,S
  A12A: 27 03           BEQ    $A12F
  A12C: 32 62           LEAS   2,S
  A12E: 39              RTS
  A12F: EC E4           LDD    ,S
  A131: 34 06           PSHS   A,B
  A133: CC 00 32        LDD    #$0032
  A136: 34 06           PSHS   A,B
  A138: CC 00 19        LDD    #$0019
  A13B: 34 06           PSHS   A,B
  A13D: CC 00 08        LDD    #$0008
  A140: 34 06           PSHS   A,B
  A142: FC EE 3A        LDD    $EE3A
  A145: C3 00 01        ADDD   #$0001
  A148: 17 01 6B        LBSR   $A2B6                ; -> b1_sub_A2B6
  A14B: 32 68           LEAS   8,S
  A14D: ED 7E           STD    -2,S
  A14F: 27 03           BEQ    $A154
  A151: 32 62           LEAS   2,S
  A153: 39              RTS
  A154: 32 62           LEAS   2,S
  A156: 39              RTS

; -------------------------------------------------------------------------
; test_19_diag_adc @ $A157: Self-Test 19: Diagnostic ADC mux & conversion check
; -------------------------------------------------------------------------
test_19_diag_adc:
  A157: 34 06           PSHS   A,B
  A159: 32 7C           LEAS   -4,S
  A15B: C6 30           LDB    #$30
  A15D: E7 9F EE 42     STB    [$EE42]
  A161: C6 C8           LDB    #$C8
  A163: E7 63           STB    3,S
  A165: 20 02           BRA    $A169
  A167: 6A 63           DEC    3,S
  A169: E6 63           LDB    3,S
  A16B: 27 0A           BEQ    $A177
  A16D: E6 9F EE 1E     LDB    [$EE1E]
  A171: C4 01           ANDB   #$01
  A173: C1 01           CMPB   #$01
  A175: 26 F0           BNE    $A167
  A177: E6 9F EE 44     LDB    [$EE44]
  A17B: E7 62           STB    2,S
  A17D: C6 01           LDB    #$01
  A17F: E7 9F EE 44     STB    [$EE44]
  A183: 20 02           BRA    $A187
  A185: 6A 63           DEC    3,S
  A187: E6 63           LDB    3,S
  A189: 27 0A           BEQ    $A195
  A18B: E6 9F EE 1E     LDB    [$EE1E]
  A18F: C4 01           ANDB   #$01
  A191: C1 01           CMPB   #$01
  A193: 26 F0           BNE    $A185
  A195: E6 9F EE 44     LDB    [$EE44]
  A199: E7 E4           STB    ,S
  A19B: C6 38           LDB    #$38
  A19D: E7 9F EE 42     STB    [$EE42]
  A1A1: 20 02           BRA    $A1A5
  A1A3: 6A 63           DEC    3,S
  A1A5: E6 63           LDB    3,S
  A1A7: 27 0A           BEQ    $A1B3
  A1A9: E6 9F EE 1E     LDB    [$EE1E]
  A1AD: C4 01           ANDB   #$01
  A1AF: C1 01           CMPB   #$01
  A1B1: 26 F0           BNE    $A1A3
  A1B3: E6 9F EE 44     LDB    [$EE44]
  A1B7: E7 62           STB    2,S
  A1B9: C6 01           LDB    #$01
  A1BB: E7 9F EE 44     STB    [$EE44]
  A1BF: 20 02           BRA    $A1C3
  A1C1: 6A 63           DEC    3,S
  A1C3: E6 63           LDB    3,S
  A1C5: 27 0A           BEQ    $A1D1
  A1C7: E6 9F EE 1E     LDB    [$EE1E]
  A1CB: C4 01           ANDB   #$01
  A1CD: C1 01           CMPB   #$01
  A1CF: 26 F0           BNE    $A1C1
  A1D1: E6 9F EE 44     LDB    [$EE44]
  A1D5: E7 61           STB    1,S
  A1D7: E6 63           LDB    3,S
  A1D9: 26 2C           BNE    $A207
  A1DB: C6 33           LDB    #$33
  A1DD: E7 F8 04        STB    [4,S]
  A1E0: CC 00 00        LDD    #$0000
  A1E3: CE 00 00        LDU    #$0000
  A1E6: AE 64           LDX    4,S
  A1E8: ED 03           STD    3,X
  A1EA: EF 01           STU    1,X
  A1EC: CC 00 00        LDD    #$0000
  A1EF: CE 00 00        LDU    #$0000
  A1F2: AE 64           LDX    4,S
  A1F4: ED 07           STD    7,X
  A1F6: EF 05           STU    5,X
  A1F8: CC 00 FF        LDD    #$00FF
  A1FB: CE 00 00        LDU    #$0000
  A1FE: AE 64           LDX    4,S
  A200: ED 0B           STD    11,X
  A202: EF 09           STU    9,X
  A204: 32 66           LEAS   6,S
  A206: 39              RTS
  A207: CC 00 A1        LDD    #$00A1
  A20A: CE 00 00        LDU    #$0000
  A20D: AE 64           LDX    4,S
  A20F: ED 03           STD    3,X
  A211: EF 01           STU    1,X
  A213: CC 00 C5        LDD    #$00C5
  A216: CE 00 00        LDU    #$0000
  A219: AE 64           LDX    4,S
  A21B: ED 07           STD    7,X
  A21D: EF 05           STU    5,X
  A21F: E6 E4           LDB    ,S
  A221: 4F              CLRA
  A222: CE 00 00        LDU    #$0000
  A225: AE 64           LDX    4,S
  A227: ED 0B           STD    11,X
  A229: EF 09           STU    9,X
  A22B: E6 E4           LDB    ,S
  A22D: 4F              CLRA
  A22E: CE 00 00        LDU    #$0000
  A231: 34 06           PSHS   A,B
  A233: 34 40           PSHS   U
  A235: AE 68           LDX    8,S
  A237: EC 03           LDD    3,X
  A239: EE 01           LDU    1,X
  A23B: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  A23E: 2E 15           BGT    $A255
  A240: E6 E4           LDB    ,S
  A242: 4F              CLRA
  A243: CE 00 00        LDU    #$0000
  A246: 34 06           PSHS   A,B
  A248: 34 40           PSHS   U
  A24A: AE 68           LDX    8,S
  A24C: EC 07           LDD    7,X
  A24E: EE 05           LDU    5,X
  A250: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  A253: 2C 08           BGE    $A25D
  A255: C6 31           LDB    #$31
  A257: E7 F8 04        STB    [4,S]
  A25A: 32 66           LEAS   6,S
  A25C: 39              RTS
  A25D: CC 00 3B        LDD    #$003B
  A260: CE 00 00        LDU    #$0000
  A263: AE 64           LDX    4,S
  A265: ED 03           STD    3,X
  A267: EF 01           STU    1,X
  A269: CC 00 5F        LDD    #$005F
  A26C: CE 00 00        LDU    #$0000
  A26F: AE 64           LDX    4,S
  A271: ED 07           STD    7,X
  A273: EF 05           STU    5,X
  A275: E6 61           LDB    1,S
  A277: 4F              CLRA
  A278: CE 00 00        LDU    #$0000
  A27B: AE 64           LDX    4,S
  A27D: ED 0B           STD    11,X
  A27F: EF 09           STU    9,X
  A281: E6 61           LDB    1,S
  A283: 4F              CLRA
  A284: CE 00 00        LDU    #$0000
  A287: 34 06           PSHS   A,B
  A289: 34 40           PSHS   U
  A28B: AE 68           LDX    8,S
  A28D: EC 03           LDD    3,X
  A28F: EE 01           LDU    1,X
  A291: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  A294: 2E 15           BGT    $A2AB
  A296: E6 61           LDB    1,S
  A298: 4F              CLRA
  A299: CE 00 00        LDU    #$0000
  A29C: 34 06           PSHS   A,B
  A29E: 34 40           PSHS   U
  A2A0: AE 68           LDX    8,S
  A2A2: EC 07           LDD    7,X
  A2A4: EE 05           LDU    5,X
  A2A6: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  A2A9: 2C 08           BGE    $A2B3
  A2AB: C6 32           LDB    #$32
  A2AD: E7 F8 04        STB    [4,S]
  A2B0: 32 66           LEAS   6,S
  A2B2: 39              RTS
  A2B3: 32 66           LEAS   6,S
  A2B5: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_A2B6 @ $A2B6: Bank 1 subroutine @ $A2B6
; -------------------------------------------------------------------------
b1_sub_A2B6:
  A2B6: 34 06           PSHS   A,B
  A2B8: 32 E8 EF        LEAS   -17,S
  A2BB: E6 E8 18        LDB    24,S
  A2BE: E7 9F EE 42     STB    [$EE42]
  A2C2: EC E8 15        LDD    21,S
  A2C5: C3 FF F8        ADDD   #$FFF8
  A2C8: 34 06           PSHS   A,B
  A2CA: CC 00 01        LDD    #$0001
  A2CD: AE E1           LDX    ,S++
  A2CF: 27 06           BEQ    $A2D7
  A2D1: 58              ASLB
  A2D2: 49              ROLA
  A2D3: 30 1F           LEAX   -1,X
  A2D5: 26 FA           BNE    $A2D1
  A2D7: ED E4           STD    ,S
  A2D9: 30 65           LEAX   5,S
  A2DB: AF 6D           STX    13,S
  A2DD: 6F 63           CLR    3,S
  A2DF: 16 00 CA        LBRA   $A3AC
  A2E2: EC E8 15        LDD    21,S
  A2E5: 10 83 00 08     CMPD   #$0008
  A2E9: 27 0E           BEQ    $A2F9
  A2EB: 10 83 00 0C     CMPD   #$000C
  A2EF: 27 13           BEQ    $A304
  A2F1: 10 83 00 0E     CMPD   #$000E
  A2F5: 27 3F           BEQ    $A336
  A2F7: 20 4F           BRA    $A348
  A2F9: E6 61           LDB    1,S
  A2FB: E7 F8 11        STB    [17,S]
  A2FE: C6 1E           LDB    #$1E
  A300: E7 62           STB    2,S
  A302: 20 44           BRA    $A348
  A304: EC E8 17        LDD    23,S
  A307: 84 00           ANDA   #$00
  A309: C4 80           ANDB   #$80
  A30B: ED 7E           STD    -2,S
  A30D: 27 1C           BEQ    $A32B
  A30F: EC E4           LDD    ,S
  A311: 34 06           PSHS   A,B
  A313: 58              ASLB
  A314: 49              ROLA
  A315: 58              ASLB
  A316: 49              ROLA
  A317: E3 E1           ADDD   ,S++
  A319: 58              ASLB
  A31A: 49              ROLA
  A31B: 34 06           PSHS   A,B
  A31D: CC 00 0C        LDD    #$000C
  A320: BD E4 97        JSR    $E497                ; -> crt_b1_E497
  A323: C3 00 01        ADDD   #$0001
  A326: ED F8 11        STD    [17,S]
  A329: 20 05           BRA    $A330
  A32B: EC E4           LDD    ,S
  A32D: ED F8 11        STD    [17,S]
  A330: C6 0C           LDB    #$0C
  A332: E7 62           STB    2,S
  A334: 20 12           BRA    $A348
  A336: EC E4           LDD    ,S
  A338: ED F8 11        STD    [17,S]
  A33B: C6 01           LDB    #$01
  A33D: AE E8 11        LDX    17,S
  A340: E7 02           STB    2,X
  A342: C6 3E           LDB    #$3E
  A344: E7 62           STB    2,S
  A346: 20 00           BRA    $A348
  A348: 6F 64           CLR    4,S
  A34A: 20 02           BRA    $A34E
  A34C: 6C 64           INC    4,S
  A34E: E6 62           LDB    2,S
  A350: E1 64           CMPB   4,S
  A352: 22 F8           BHI    $A34C
  A354: C6 64           LDB    #$64
  A356: E7 E8 10        STB    16,S
  A359: 20 03           BRA    $A35E
  A35B: 6A E8 10        DEC    16,S
  A35E: E6 E8 10        LDB    16,S
  A361: 27 0A           BEQ    $A36D
  A363: E6 9F EE 1E     LDB    [$EE1E]
  A367: C4 01           ANDB   #$01
  A369: C1 01           CMPB   #$01
  A36B: 26 EE           BNE    $A35B
  A36D: E6 9F EE 44     LDB    [$EE44]
  A371: E7 64           STB    4,S
  A373: C6 01           LDB    #$01
  A375: E7 9F EE 44     STB    [$EE44]
  A379: 20 03           BRA    $A37E
  A37B: 6A E8 10        DEC    16,S
  A37E: E6 E8 10        LDB    16,S
  A381: 27 0A           BEQ    $A38D
  A383: E6 9F EE 1E     LDB    [$EE1E]
  A387: C4 01           ANDB   #$01
  A389: C1 01           CMPB   #$01
  A38B: 26 EE           BNE    $A37B
  A38D: E6 E8 10        LDB    16,S
  A390: 26 0A           BNE    $A39C
  A392: C6 FF           LDB    #$FF
  A394: AE 6D           LDX    13,S
  A396: E7 80           STB    ,X+
  A398: AF 6D           STX    13,S
  A39A: 20 0A           BRA    $A3A6
  A39C: E6 9F EE 44     LDB    [$EE44]
  A3A0: AE 6D           LDX    13,S
  A3A2: E7 80           STB    ,X+
  A3A4: AF 6D           STX    13,S
  A3A6: 68 61           ASL    1,S
  A3A8: 69 E4           ROL    ,S
  A3AA: 6C 63           INC    3,S
  A3AC: E6 63           LDB    3,S
  A3AE: C1 08           CMPB   #$08
  A3B0: 10 25 FF 2E     LBCS   $A2E2
  A3B4: C6 01           LDB    #$01
  A3B6: E7 6F           STB    15,S
  A3B8: 30 65           LEAX   5,S
  A3BA: AF 6D           STX    13,S
  A3BC: 6F 64           CLR    4,S
  A3BE: 20 7A           BRA    $A43A
  A3C0: E6 6F           LDB    15,S
  A3C2: C1 0C           CMPB   #$0C
  A3C4: 24 0F           BCC    $A3D5
  A3C6: CC 00 00        LDD    #$0000
  A3C9: CE 00 00        LDU    #$0000
  A3CC: AE E8 1B        LDX    27,S
  A3CF: ED 03           STD    3,X
  A3D1: EF 01           STU    1,X
  A3D3: 20 0F           BRA    $A3E4
  A3D5: E6 6F           LDB    15,S
  A3D7: CB F4           ADDB   #$F4
  A3D9: 4F              CLRA
  A3DA: CE 00 00        LDU    #$0000
  A3DD: AE E8 1B        LDX    27,S
  A3E0: ED 03           STD    3,X
  A3E2: EF 01           STU    1,X
  A3E4: E6 6F           LDB    15,S
  A3E6: CB 0C           ADDB   #$0C
  A3E8: 4F              CLRA
  A3E9: CE 00 00        LDU    #$0000
  A3EC: AE E8 1B        LDX    27,S
  A3EF: ED 07           STD    7,X
  A3F1: EF 05           STU    5,X
  A3F3: E6 F8 0D        LDB    [13,S]
  A3F6: 4F              CLRA
  A3F7: CE 00 00        LDU    #$0000
  A3FA: AE E8 1B        LDX    27,S
  A3FD: 30 01           LEAX   1,X
  A3FF: BD E2 DB        JSR    $E2DB                ; -> crt_b1_E2DB
  A402: 2D 11           BLT    $A415
  A404: E6 F8 0D        LDB    [13,S]
  A407: 4F              CLRA
  A408: CE 00 00        LDU    #$0000
  A40B: AE E8 1B        LDX    27,S
  A40E: 30 05           LEAX   5,X
  A410: BD E2 DB        JSR    $E2DB                ; -> crt_b1_E2DB
  A413: 2F 1B           BLE    $A430
  A415: E6 F8 0D        LDB    [13,S]
  A418: 4F              CLRA
  A419: CE 00 00        LDU    #$0000
  A41C: AE E8 1B        LDX    27,S
  A41F: ED 0B           STD    11,X
  A421: EF 09           STU    9,X
  A423: E6 E8 1A        LDB    26,S
  A426: E7 F8 1B        STB    [27,S]
  A429: CC 00 01        LDD    #$0001
  A42C: 32 E8 13        LEAS   19,S
  A42F: 39              RTS
  A430: 68 6F           ASL    15,S
  A432: 6C 6E           INC    14,S
  A434: 26 02           BNE    $A438
  A436: 6C 6D           INC    13,S
  A438: 6C 64           INC    4,S
  A43A: E6 64           LDB    4,S
  A43C: C1 08           CMPB   #$08
  A43E: 25 80           BCS    $A3C0
  A440: E6 6C           LDB    12,S
  A442: 4F              CLRA
  A443: CE 00 00        LDU    #$0000
  A446: AE E8 1B        LDX    27,S
  A449: ED 0B           STD    11,X
  A44B: EF 09           STU    9,X
  A44D: 5F              CLRB
  A44E: 4F              CLRA
  A44F: 32 E8 13        LEAS   19,S
  A452: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_A453 @ $A453: Bank 1 subroutine @ $A453
; -------------------------------------------------------------------------
b1_sub_A453:
  A453: 34 04           PSHS   B
  A455: 32 7A           LEAS   -6,S
  A457: C6 01           LDB    #$01
  A459: E7 9F EE 22     STB    [$EE22]
  A45D: EC 69           LDD    9,S
  A45F: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  A462: CC 00 00        LDD    #$0000
  A465: CE 00 00        LDU    #$0000
  A468: ED 62           STD    2,S
  A46A: EF E4           STU    ,S
  A46C: E6 66           LDB    6,S
  A46E: 4F              CLRA
  A46F: 34 06           PSHS   A,B
  A471: CC 00 01        LDD    #$0001
  A474: A3 E1           SUBD   ,S++
  A476: ED 64           STD    4,S
  A478: 20 17           BRA    $A491
  A47A: EC 64           LDD    4,S
  A47C: 8E 00 02        LDX    #$0002
  A47F: E6 8B           LDB    D,X
  A481: 4F              CLRA
  A482: CE 00 00        LDU    #$0000
  A485: 30 E4           LEAX   ,S
  A487: BD E2 A9        JSR    $E2A9                ; -> crt_b1_E2A9
  A48A: EC 64           LDD    4,S
  A48C: C3 00 02        ADDD   #$0002
  A48F: ED 64           STD    4,S
  A491: EC 69           LDD    9,S
  A493: 58              ASLB
  A494: 49              ROLA
  A495: 10 A3 64        CMPD   4,S
  A498: 2E E0           BGT    $A47A
  A49A: EC 69           LDD    9,S
  A49C: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  A49F: 34 06           PSHS   A,B
  A4A1: 34 40           PSHS   U
  A4A3: EC 6D           LDD    13,S
  A4A5: 47              ASRA
  A4A6: 56              RORB
  A4A7: BD ED 87        JSR    $ED87                ; -> crt_b1_ED87
  A4AA: 30 64           LEAX   4,S
  A4AC: BD E2 C0        JSR    $E2C0                ; -> crt_b1_E2C0
  A4AF: BD E3 5B        JSR    $E35B                ; -> crt_b1_E35B
  A4B2: 32 67           LEAS   7,S
  A4B4: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_A4B5 @ $A4B5: Bank 1 subroutine @ $A4B5
; -------------------------------------------------------------------------
b1_sub_A4B5:
  A4B5: 34 06           PSHS   A,B
  A4B7: 32 7E           LEAS   -2,S
  A4B9: 5F              CLRB
  A4BA: 4F              CLRA
  A4BB: ED E4           STD    ,S
  A4BD: 20 06           BRA    $A4C5
  A4BF: 6C 61           INC    1,S
  A4C1: 26 02           BNE    $A4C5
  A4C3: 6C E4           INC    ,S
  A4C5: EC 62           LDD    2,S
  A4C7: 10 A3 E4        CMPD   ,S
  A4CA: 22 F3           BHI    $A4BF
  A4CC: 32 64           LEAS   4,S
  A4CE: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_A4CF @ $A4CF: Bank 1 subroutine @ $A4CF
; -------------------------------------------------------------------------
b1_sub_A4CF:
  A4CF: 32 7E           LEAS   -2,S
  A4D1: ED E4           STD    ,S
  A4D3: CE 28 00        LDU    #$2800
  A4D6: 10 8E 00 00     LDY    #$0000
  A4DA: 17 DD 7D        LBSR   $825A                ; -> post_ram_march_test
  A4DD: 10 26 00 81     LBNE   $A562
  A4E1: CC 14 00        LDD    #$1400
  A4E4: 34 06           PSHS   A,B
  A4E6: CC 00 00        LDD    #$0000
  A4E9: 34 06           PSHS   A,B
  A4EB: CC 28 00        LDD    #$2800
  A4EE: 17 DC 38        LBSR   $8129                ; -> word_copy
  A4F1: 35 06           PULS   A,B
  A4F3: 35 06           PULS   A,B
  A4F5: CE 28 00        LDU    #$2800
  A4F8: 10 8E 28 00     LDY    #$2800
  A4FC: 17 DD 5B        LBSR   $825A                ; -> post_ram_march_test
  A4FF: 34 06           PSHS   A,B
  A501: 34 20           PSHS   Y
  A503: CC 14 00        LDD    #$1400
  A506: 34 06           PSHS   A,B
  A508: CC 28 00        LDD    #$2800
  A50B: 34 06           PSHS   A,B
  A50D: CC 00 00        LDD    #$0000
  A510: 17 DC 16        LBSR   $8129                ; -> word_copy
  A513: 35 06           PULS   A,B
  A515: 35 06           PULS   A,B
  A517: 35 20           PULS   Y
  A519: 35 06           PULS   A,B
  A51B: 4D              TSTA
  A51C: 26 44           BNE    $A562
  A51E: 8E 08 00        LDX    #$0800
  A521: CE 00 00        LDU    #$0000
  A524: 10 8E 50 00     LDY    #$5000
  A528: EC A1           LDD    ,Y++
  A52A: ED C1           STD    ,U++
  A52C: 30 1F           LEAX   -1,X
  A52E: 26 F8           BNE    $A528
  A530: 1F 40           TFR    S,D
  A532: 83 50 00        SUBD   #$5000
  A535: 1F 04           TFR    D,S
  A537: CE 10 00        LDU    #$1000
  A53A: 10 8E 50 00     LDY    #$5000
  A53E: 17 DD 19        LBSR   $825A                ; -> post_ram_march_test
  A541: 34 06           PSHS   A,B
  A543: 34 20           PSHS   Y
  A545: 8E 08 00        LDX    #$0800
  A548: 10 8E 00 00     LDY    #$0000
  A54C: CE 50 00        LDU    #$5000
  A54F: EC A1           LDD    ,Y++
  A551: ED C1           STD    ,U++
  A553: 30 1F           LEAX   -1,X
  A555: 26 F8           BNE    $A54F
  A557: 1F 40           TFR    S,D
  A559: C3 50 00        ADDD   #$5000
  A55C: 1F 04           TFR    D,S
  A55E: 35 20           PULS   Y
  A560: 35 06           PULS   A,B
  A562: 10 AF F4        STY    [,S]
  A565: ED F8 04        STD    [4,S]
  A568: 32 62           LEAS   2,S
  A56A: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_A56B @ $A56B: Bank 1 subroutine @ $A56B
; -------------------------------------------------------------------------
b1_sub_A56B:
  A56B: 32 7E           LEAS   -2,S
  A56D: ED E4           STD    ,S
  A56F: 8E 40 00        LDX    #$4000
  A572: 10 AE 84        LDY    ,X
  A575: 34 20           PSHS   Y
  A577: 17 DC 8C        LBSR   $8206                ; -> post_ram_walking_ones
  A57A: 8E 40 00        LDX    #$4000
  A57D: 35 20           PULS   Y
  A57F: 10 AF 84        STY    ,X
  A582: EF F4           STU    [,S]
  A584: ED F8 04        STD    [4,S]
  A587: 32 62           LEAS   2,S
  A589: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_A58A @ $A58A: Bank 1 subroutine @ $A58A
; -------------------------------------------------------------------------
b1_sub_A58A:
  A58A: A6 E8 15        LDA    21,S
  A58D: 8A 40           ORA    #$40
  A58F: A7 E8 15        STA    21,S
  A592: 39              RTS

; -------------------------------------------------------------------------
; test_20_eeprom @ $A593: Self-Test 20: Sampling Head Microwire EEPROM check
; -------------------------------------------------------------------------
test_20_eeprom:
  A593: 34 06           PSHS   A,B
  A595: 32 E9 FE F6     LEAS   -266,S
  A599: 30 E4           LEAX   ,S
  A59B: AF E9 01 04     STX    260,S
  A59F: 30 E9 00 80     LEAX   128,S
  A5A3: AF E9 01 06     STX    262,S
  A5A7: 6F E9 01 09     CLR    265,S
  A5AB: 20 35           BRA    $A5E2
  A5AD: E6 E9 01 09     LDB    265,S
  A5B1: 4F              CLRA
  A5B2: 34 06           PSHS   A,B
  A5B4: 5F              CLRB
  A5B5: 4F              CLRA
  A5B6: BD 8A 23        JSR    $8A23                ; -> far_eeprom_read_word
  A5B9: 32 62           LEAS   2,S
  A5BB: AE E9 01 04     LDX    260,S
  A5BF: ED 81           STD    ,X++
  A5C1: AF E9 01 04     STX    260,S
  A5C5: E6 E9 01 09     LDB    265,S
  A5C9: 4F              CLRA
  A5CA: 34 06           PSHS   A,B
  A5CC: CC 00 01        LDD    #$0001
  A5CF: BD 8A 23        JSR    $8A23                ; -> far_eeprom_read_word
  A5D2: 32 62           LEAS   2,S
  A5D4: AE E9 01 06     LDX    262,S
  A5D8: ED 81           STD    ,X++
  A5DA: AF E9 01 06     STX    262,S
  A5DE: 6C E9 01 09     INC    265,S
  A5E2: E6 E9 01 09     LDB    265,S
  A5E6: C1 40           CMPB   #$40
  A5E8: 25 C3           BCS    $A5AD
  A5EA: 6F E9 01 08     CLR    264,S
  A5EE: EC E4           LDD    ,S
  A5F0: 10 83 FF FF     CMPD   #$FFFF
  A5F4: 26 04           BNE    $A5FA
  A5F6: 6C E9 01 08     INC    264,S
  A5FA: EC E9 00 80     LDD    128,S
  A5FE: 10 83 FF FF     CMPD   #$FFFF
  A602: 26 04           BNE    $A608
  A604: 6C E9 01 08     INC    264,S
  A608: E6 E9 01 08     LDB    264,S
  A60C: C1 02           CMPB   #$02
  A60E: 26 35           BNE    $A645
  A610: CC 00 00        LDD    #$0000
  A613: CE 00 00        LDU    #$0000
  A616: AE E9 01 0A     LDX    266,S
  A61A: ED 03           STD    3,X
  A61C: EF 01           STU    1,X
  A61E: CC FF FE        LDD    #$FFFE
  A621: CE 00 00        LDU    #$0000
  A624: AE E9 01 0A     LDX    266,S
  A628: ED 07           STD    7,X
  A62A: EF 05           STU    5,X
  A62C: CC FF FF        LDD    #$FFFF
  A62F: CE 00 00        LDU    #$0000
  A632: AE E9 01 0A     LDX    266,S
  A636: ED 0B           STD    11,X
  A638: EF 09           STU    9,X
  A63A: C6 3F           LDB    #$3F
  A63C: E7 F9 01 0A     STB    [266,S]
  A640: 32 E9 01 0C     LEAS   268,S
  A644: 39              RTS
  A645: 30 E4           LEAX   ,S
  A647: AF E9 01 04     STX    260,S
  A64B: 30 E9 00 80     LEAX   128,S
  A64F: AF E9 01 06     STX    262,S
  A653: 5F              CLRB
  A654: 4F              CLRA
  A655: ED E9 01 00     STD    256,S
  A659: ED E9 01 02     STD    258,S
  A65D: 6F E9 01 09     CLR    265,S
  A661: 20 2C           BRA    $A68F
  A663: EC E9 01 00     LDD    256,S
  A667: AE E9 01 04     LDX    260,S
  A66B: 30 02           LEAX   2,X
  A66D: AF E9 01 04     STX    260,S
  A671: E3 1E           ADDD   -2,X
  A673: ED E9 01 00     STD    256,S
  A677: EC E9 01 02     LDD    258,S
  A67B: AE E9 01 06     LDX    262,S
  A67F: 30 02           LEAX   2,X
  A681: AF E9 01 06     STX    262,S
  A685: E3 1E           ADDD   -2,X
  A687: ED E9 01 02     STD    258,S
  A68B: 6C E9 01 09     INC    265,S
  A68F: E6 E9 01 09     LDB    265,S
  A693: C1 3F           CMPB   #$3F
  A695: 25 CC           BCS    $A663
  A697: EC E9 01 00     LDD    256,S
  A69B: 43              COMA
  A69C: 53              COMB
  A69D: C3 00 01        ADDD   #$0001
  A6A0: ED E9 01 00     STD    256,S
  A6A4: EC E9 01 02     LDD    258,S
  A6A8: 43              COMA
  A6A9: 53              COMB
  A6AA: C3 00 01        ADDD   #$0001
  A6AD: ED E9 01 02     STD    258,S
  A6B1: EC E4           LDD    ,S
  A6B3: 10 83 FF FF     CMPD   #$FFFF
  A6B7: 27 40           BEQ    $A6F9
  A6B9: EC E8 7E        LDD    126,S
  A6BC: CE 00 00        LDU    #$0000
  A6BF: AE E9 01 0A     LDX    266,S
  A6C3: ED 03           STD    3,X
  A6C5: EF 01           STU    1,X
  A6C7: EC E8 7E        LDD    126,S
  A6CA: CE 00 00        LDU    #$0000
  A6CD: AE E9 01 0A     LDX    266,S
  A6D1: ED 07           STD    7,X
  A6D3: EF 05           STU    5,X
  A6D5: EC E9 01 00     LDD    256,S
  A6D9: CE 00 00        LDU    #$0000
  A6DC: AE E9 01 0A     LDX    266,S
  A6E0: ED 0B           STD    11,X
  A6E2: EF 09           STU    9,X
  A6E4: EC E8 7E        LDD    126,S
  A6E7: 10 A3 E9 01 00  CMPD   256,S
  A6EC: 27 0B           BEQ    $A6F9
  A6EE: C6 31           LDB    #$31
  A6F0: E7 F9 01 0A     STB    [266,S]
  A6F4: 32 E9 01 0C     LEAS   268,S
  A6F8: 39              RTS
  A6F9: EC E9 00 80     LDD    128,S
  A6FD: 10 83 FF FF     CMPD   #$FFFF
  A701: 27 43           BEQ    $A746
  A703: EC E9 00 FE     LDD    254,S
  A707: CE 00 00        LDU    #$0000
  A70A: AE E9 01 0A     LDX    266,S
  A70E: ED 03           STD    3,X
  A710: EF 01           STU    1,X
  A712: EC E9 00 FE     LDD    254,S
  A716: CE 00 00        LDU    #$0000
  A719: AE E9 01 0A     LDX    266,S
  A71D: ED 07           STD    7,X
  A71F: EF 05           STU    5,X
  A721: EC E9 01 02     LDD    258,S
  A725: CE 00 00        LDU    #$0000
  A728: AE E9 01 0A     LDX    266,S
  A72C: ED 0B           STD    11,X
  A72E: EF 09           STU    9,X
  A730: EC E9 00 FE     LDD    254,S
  A734: 10 A3 E9 01 02  CMPD   258,S
  A739: 27 0B           BEQ    $A746
  A73B: C6 32           LDB    #$32
  A73D: E7 F9 01 0A     STB    [266,S]
  A741: 32 E9 01 0C     LEAS   268,S
  A745: 39              RTS
  A746: 32 E9 01 0C     LEAS   268,S
  A74A: 39              RTS

; -------------------------------------------------------------------------
; test_17_cntrl_func_5 @ $A74B: Self-Test 17: Sampling Head Control Function 5
; -------------------------------------------------------------------------
test_17_cntrl_func_5:
  A74B: 34 06           PSHS   A,B
  A74D: EC E4           LDD    ,S
  A74F: 34 06           PSHS   A,B
  A751: CC 00 31        LDD    #$0031
  A754: 34 06           PSHS   A,B
  A756: CC 00 13        LDD    #$0013
  A759: 34 06           PSHS   A,B
  A75B: CC 00 08        LDD    #$0008
  A75E: 34 06           PSHS   A,B
  A760: FC EE 3A        LDD    $EE3A
  A763: C3 00 02        ADDD   #$0002
  A766: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A769: 32 68           LEAS   8,S
  A76B: ED 7E           STD    -2,S
  A76D: 27 03           BEQ    $A772
  A76F: 32 62           LEAS   2,S
  A771: 39              RTS
  A772: EC E4           LDD    ,S
  A774: 34 06           PSHS   A,B
  A776: CC 00 32        LDD    #$0032
  A779: 34 06           PSHS   A,B
  A77B: CC 00 12        LDD    #$0012
  A77E: 34 06           PSHS   A,B
  A780: CC 00 08        LDD    #$0008
  A783: 34 06           PSHS   A,B
  A785: FC EE 3A        LDD    $EE3A
  A788: C3 00 03        ADDD   #$0003
  A78B: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A78E: 32 68           LEAS   8,S
  A790: ED 7E           STD    -2,S
  A792: 27 03           BEQ    $A797
  A794: 32 62           LEAS   2,S
  A796: 39              RTS
  A797: 32 62           LEAS   2,S
  A799: 39              RTS

; -------------------------------------------------------------------------
; test_15_cntrl_func_4 @ $A79A: Self-Test 15: Sampling Head Control Function 4
; -------------------------------------------------------------------------
test_15_cntrl_func_4:
  A79A: 34 06           PSHS   A,B
  A79C: EC E4           LDD    ,S
  A79E: 34 06           PSHS   A,B
  A7A0: CC 00 31        LDD    #$0031
  A7A3: 34 06           PSHS   A,B
  A7A5: 5F              CLRB
  A7A6: 4F              CLRA
  A7A7: 34 06           PSHS   A,B
  A7A9: CC 00 08        LDD    #$0008
  A7AC: 34 06           PSHS   A,B
  A7AE: FC EE 58        LDD    $EE58
  A7B1: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A7B4: 32 68           LEAS   8,S
  A7B6: ED 7E           STD    -2,S
  A7B8: 27 03           BEQ    $A7BD
  A7BA: 32 62           LEAS   2,S
  A7BC: 39              RTS
  A7BD: EC E4           LDD    ,S
  A7BF: 34 06           PSHS   A,B
  A7C1: CC 00 32        LDD    #$0032
  A7C4: 34 06           PSHS   A,B
  A7C6: CC 00 01        LDD    #$0001
  A7C9: 34 06           PSHS   A,B
  A7CB: CC 00 08        LDD    #$0008
  A7CE: 34 06           PSHS   A,B
  A7D0: FC EE 58        LDD    $EE58
  A7D3: C3 00 01        ADDD   #$0001
  A7D6: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A7D9: 32 68           LEAS   8,S
  A7DB: ED 7E           STD    -2,S
  A7DD: 27 03           BEQ    $A7E2
  A7DF: 32 62           LEAS   2,S
  A7E1: 39              RTS
  A7E2: EC E4           LDD    ,S
  A7E4: 34 06           PSHS   A,B
  A7E6: CC 00 33        LDD    #$0033
  A7E9: 34 06           PSHS   A,B
  A7EB: CC 00 02        LDD    #$0002
  A7EE: 34 06           PSHS   A,B
  A7F0: CC 00 08        LDD    #$0008
  A7F3: 34 06           PSHS   A,B
  A7F5: FC EE 58        LDD    $EE58
  A7F8: C3 00 02        ADDD   #$0002
  A7FB: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A7FE: 32 68           LEAS   8,S
  A800: ED 7E           STD    -2,S
  A802: 27 03           BEQ    $A807
  A804: 32 62           LEAS   2,S
  A806: 39              RTS
  A807: EC E4           LDD    ,S
  A809: 34 06           PSHS   A,B
  A80B: CC 00 34        LDD    #$0034
  A80E: 34 06           PSHS   A,B
  A810: CC 00 03        LDD    #$0003
  A813: 34 06           PSHS   A,B
  A815: CC 00 08        LDD    #$0008
  A818: 34 06           PSHS   A,B
  A81A: FC EE 58        LDD    $EE58
  A81D: C3 00 03        ADDD   #$0003
  A820: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A823: 32 68           LEAS   8,S
  A825: ED 7E           STD    -2,S
  A827: 27 03           BEQ    $A82C
  A829: 32 62           LEAS   2,S
  A82B: 39              RTS
  A82C: 32 62           LEAS   2,S
  A82E: 39              RTS

; -------------------------------------------------------------------------
; test_14_cntrl_func_3 @ $A82F: Self-Test 14: Sampling Head Control Function 3
; -------------------------------------------------------------------------
test_14_cntrl_func_3:
  A82F: 34 06           PSHS   A,B
  A831: EC E4           LDD    ,S
  A833: 34 06           PSHS   A,B
  A835: CC 00 31        LDD    #$0031
  A838: 34 06           PSHS   A,B
  A83A: CC 00 04        LDD    #$0004
  A83D: 34 06           PSHS   A,B
  A83F: CC 00 0C        LDD    #$000C
  A842: 34 06           PSHS   A,B
  A844: FC EE 52        LDD    $EE52
  A847: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A84A: 32 68           LEAS   8,S
  A84C: ED 7E           STD    -2,S
  A84E: 27 03           BEQ    $A853
  A850: 32 62           LEAS   2,S
  A852: 39              RTS
  A853: EC E4           LDD    ,S
  A855: 34 06           PSHS   A,B
  A857: CC 00 32        LDD    #$0032
  A85A: 34 06           PSHS   A,B
  A85C: CC 00 07        LDD    #$0007
  A85F: 34 06           PSHS   A,B
  A861: CC 00 0C        LDD    #$000C
  A864: 34 06           PSHS   A,B
  A866: FC EE 52        LDD    $EE52
  A869: C3 00 02        ADDD   #$0002
  A86C: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A86F: 32 68           LEAS   8,S
  A871: ED 7E           STD    -2,S
  A873: 27 03           BEQ    $A878
  A875: 32 62           LEAS   2,S
  A877: 39              RTS
  A878: EC E4           LDD    ,S
  A87A: 34 06           PSHS   A,B
  A87C: CC 00 33        LDD    #$0033
  A87F: 34 06           PSHS   A,B
  A881: CC 00 05        LDD    #$0005
  A884: 34 06           PSHS   A,B
  A886: CC 00 0C        LDD    #$000C
  A889: 34 06           PSHS   A,B
  A88B: FC EE 52        LDD    $EE52
  A88E: C3 00 04        ADDD   #$0004
  A891: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A894: 32 68           LEAS   8,S
  A896: ED 7E           STD    -2,S
  A898: 27 03           BEQ    $A89D
  A89A: 32 62           LEAS   2,S
  A89C: 39              RTS
  A89D: EC E4           LDD    ,S
  A89F: 34 06           PSHS   A,B
  A8A1: CC 00 34        LDD    #$0034
  A8A4: 34 06           PSHS   A,B
  A8A6: CC 00 06        LDD    #$0006
  A8A9: 34 06           PSHS   A,B
  A8AB: CC 00 0C        LDD    #$000C
  A8AE: 34 06           PSHS   A,B
  A8B0: FC EE 52        LDD    $EE52
  A8B3: C3 00 06        ADDD   #$0006
  A8B6: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A8B9: 32 68           LEAS   8,S
  A8BB: ED 7E           STD    -2,S
  A8BD: 27 03           BEQ    $A8C2
  A8BF: 32 62           LEAS   2,S
  A8C1: 39              RTS
  A8C2: 32 62           LEAS   2,S
  A8C4: 39              RTS

; -------------------------------------------------------------------------
; test_13_cntrl_func_2 @ $A8C5: Self-Test 13: Sampling Head Control Function 2
; -------------------------------------------------------------------------
test_13_cntrl_func_2:
  A8C5: 34 06           PSHS   A,B
  A8C7: EC E4           LDD    ,S
  A8C9: 34 06           PSHS   A,B
  A8CB: CC 00 31        LDD    #$0031
  A8CE: 34 06           PSHS   A,B
  A8D0: CC 00 0C        LDD    #$000C
  A8D3: 34 06           PSHS   A,B
  A8D5: CC 00 08        LDD    #$0008
  A8D8: 34 06           PSHS   A,B
  A8DA: FC EE 50        LDD    $EE50
  A8DD: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A8E0: 32 68           LEAS   8,S
  A8E2: ED 7E           STD    -2,S
  A8E4: 27 03           BEQ    $A8E9
  A8E6: 32 62           LEAS   2,S
  A8E8: 39              RTS
  A8E9: EC E4           LDD    ,S
  A8EB: 34 06           PSHS   A,B
  A8ED: CC 00 32        LDD    #$0032
  A8F0: 34 06           PSHS   A,B
  A8F2: CC 00 0D        LDD    #$000D
  A8F5: 34 06           PSHS   A,B
  A8F7: CC 00 08        LDD    #$0008
  A8FA: 34 06           PSHS   A,B
  A8FC: FC EE 50        LDD    $EE50
  A8FF: C3 00 01        ADDD   #$0001
  A902: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A905: 32 68           LEAS   8,S
  A907: ED 7E           STD    -2,S
  A909: 27 03           BEQ    $A90E
  A90B: 32 62           LEAS   2,S
  A90D: 39              RTS
  A90E: EC E4           LDD    ,S
  A910: 34 06           PSHS   A,B
  A912: CC 00 33        LDD    #$0033
  A915: 34 06           PSHS   A,B
  A917: CC 00 0E        LDD    #$000E
  A91A: 34 06           PSHS   A,B
  A91C: CC 00 08        LDD    #$0008
  A91F: 34 06           PSHS   A,B
  A921: FC EE 50        LDD    $EE50
  A924: C3 00 02        ADDD   #$0002
  A927: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A92A: 32 68           LEAS   8,S
  A92C: ED 7E           STD    -2,S
  A92E: 27 03           BEQ    $A933
  A930: 32 62           LEAS   2,S
  A932: 39              RTS
  A933: EC E4           LDD    ,S
  A935: 34 06           PSHS   A,B
  A937: CC 00 34        LDD    #$0034
  A93A: 34 06           PSHS   A,B
  A93C: CC 00 0F        LDD    #$000F
  A93F: 34 06           PSHS   A,B
  A941: CC 00 08        LDD    #$0008
  A944: 34 06           PSHS   A,B
  A946: FC EE 50        LDD    $EE50
  A949: C3 00 03        ADDD   #$0003
  A94C: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A94F: 32 68           LEAS   8,S
  A951: ED 7E           STD    -2,S
  A953: 27 03           BEQ    $A958
  A955: 32 62           LEAS   2,S
  A957: 39              RTS
  A958: 32 62           LEAS   2,S
  A95A: 39              RTS

; -------------------------------------------------------------------------
; test_12_cntrl_func_1 @ $A95B: Self-Test 12: Sampling Head Control Function 1
; -------------------------------------------------------------------------
test_12_cntrl_func_1:
  A95B: 34 06           PSHS   A,B
  A95D: EC E4           LDD    ,S
  A95F: 34 06           PSHS   A,B
  A961: CC 00 31        LDD    #$0031
  A964: 34 06           PSHS   A,B
  A966: CC 00 08        LDD    #$0008
  A969: 34 06           PSHS   A,B
  A96B: 34 06           PSHS   A,B
  A96D: FC EE 54        LDD    $EE54
  A970: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A973: 32 68           LEAS   8,S
  A975: ED 7E           STD    -2,S
  A977: 27 03           BEQ    $A97C
  A979: 32 62           LEAS   2,S
  A97B: 39              RTS
  A97C: EC E4           LDD    ,S
  A97E: 34 06           PSHS   A,B
  A980: CC 00 32        LDD    #$0032
  A983: 34 06           PSHS   A,B
  A985: CC 00 09        LDD    #$0009
  A988: 34 06           PSHS   A,B
  A98A: CC 00 08        LDD    #$0008
  A98D: 34 06           PSHS   A,B
  A98F: FC EE 54        LDD    $EE54
  A992: C3 00 01        ADDD   #$0001
  A995: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A998: 32 68           LEAS   8,S
  A99A: ED 7E           STD    -2,S
  A99C: 27 03           BEQ    $A9A1
  A99E: 32 62           LEAS   2,S
  A9A0: 39              RTS
  A9A1: EC E4           LDD    ,S
  A9A3: 34 06           PSHS   A,B
  A9A5: CC 00 33        LDD    #$0033
  A9A8: 34 06           PSHS   A,B
  A9AA: CC 00 0A        LDD    #$000A
  A9AD: 34 06           PSHS   A,B
  A9AF: CC 00 08        LDD    #$0008
  A9B2: 34 06           PSHS   A,B
  A9B4: FC EE 54        LDD    $EE54
  A9B7: C3 00 02        ADDD   #$0002
  A9BA: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A9BD: 32 68           LEAS   8,S
  A9BF: ED 7E           STD    -2,S
  A9C1: 27 03           BEQ    $A9C6
  A9C3: 32 62           LEAS   2,S
  A9C5: 39              RTS
  A9C6: EC E4           LDD    ,S
  A9C8: 34 06           PSHS   A,B
  A9CA: CC 00 34        LDD    #$0034
  A9CD: 34 06           PSHS   A,B
  A9CF: CC 00 0B        LDD    #$000B
  A9D2: 34 06           PSHS   A,B
  A9D4: CC 00 08        LDD    #$0008
  A9D7: 34 06           PSHS   A,B
  A9D9: FC EE 54        LDD    $EE54
  A9DC: C3 00 03        ADDD   #$0003
  A9DF: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  A9E2: 32 68           LEAS   8,S
  A9E4: ED 7E           STD    -2,S
  A9E6: 27 03           BEQ    $A9EB
  A9E8: 32 62           LEAS   2,S
  A9EA: 39              RTS
  A9EB: 32 62           LEAS   2,S
  A9ED: 39              RTS

; -------------------------------------------------------------------------
; test_25_filter_a @ $A9EE: Self-Test 25: Measurement Dot Filter Channel A
; -------------------------------------------------------------------------
test_25_filter_a:
  A9EE: 34 06           PSHS   A,B
  A9F0: 5F              CLRB
  A9F1: 4F              CLRA
  A9F2: 34 06           PSHS   A,B
  A9F4: CC 00 08        LDD    #$0008
  A9F7: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  A9FA: 32 62           LEAS   2,S
  A9FC: 5F              CLRB
  A9FD: 4F              CLRA
  A9FE: 34 06           PSHS   A,B
  AA00: CC 00 04        LDD    #$0004
  AA03: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA06: 32 62           LEAS   2,S
  AA08: 5F              CLRB
  AA09: 4F              CLRA
  AA0A: 34 06           PSHS   A,B
  AA0C: CC 00 20        LDD    #$0020
  AA0F: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA12: 32 62           LEAS   2,S
  AA14: 5F              CLRB
  AA15: 4F              CLRA
  AA16: 34 06           PSHS   A,B
  AA18: CC 00 10        LDD    #$0010
  AA1B: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA1E: 32 62           LEAS   2,S
  AA20: CC 00 01        LDD    #$0001
  AA23: 34 06           PSHS   A,B
  AA25: CC 00 80        LDD    #$0080
  AA28: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA2B: 32 62           LEAS   2,S
  AA2D: CC 00 01        LDD    #$0001
  AA30: 34 06           PSHS   A,B
  AA32: CC 00 40        LDD    #$0040
  AA35: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA38: 32 62           LEAS   2,S
  AA3A: CC 00 01        LDD    #$0001
  AA3D: 34 06           PSHS   A,B
  AA3F: CC 00 02        LDD    #$0002
  AA42: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA45: 32 62           LEAS   2,S
  AA47: 5F              CLRB
  AA48: 4F              CLRA
  AA49: 34 06           PSHS   A,B
  AA4B: CC 00 01        LDD    #$0001
  AA4E: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA51: 32 62           LEAS   2,S
  AA53: 5F              CLRB
  AA54: 4F              CLRA
  AA55: 34 06           PSHS   A,B
  AA57: EC 62           LDD    2,S
  AA59: 17 04 C1        LBSR   $AF1D                ; -> b1_sub_AF1D
  AA5C: 32 62           LEAS   2,S
  AA5E: ED 7E           STD    -2,S
  AA60: 27 03           BEQ    $AA65
  AA62: 32 62           LEAS   2,S
  AA64: 39              RTS
  AA65: CC 00 01        LDD    #$0001
  AA68: 34 06           PSHS   A,B
  AA6A: CC 00 20        LDD    #$0020
  AA6D: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AA70: 32 62           LEAS   2,S
  AA72: 5F              CLRB
  AA73: 4F              CLRA
  AA74: 34 06           PSHS   A,B
  AA76: EC 62           LDD    2,S
  AA78: 17 06 6C        LBSR   $B0E7                ; -> b1_sub_B0E7
  AA7B: 32 62           LEAS   2,S
  AA7D: ED 7E           STD    -2,S
  AA7F: 27 03           BEQ    $AA84
  AA81: 32 62           LEAS   2,S
  AA83: 39              RTS
  AA84: 5F              CLRB
  AA85: 4F              CLRA
  AA86: 34 06           PSHS   A,B
  AA88: EC 62           LDD    2,S
  AA8A: 17 08 B5        LBSR   $B342                ; -> b1_sub_B342
  AA8D: 32 62           LEAS   2,S
  AA8F: ED 7E           STD    -2,S
  AA91: 27 03           BEQ    $AA96
  AA93: 32 62           LEAS   2,S
  AA95: 39              RTS
  AA96: 5F              CLRB
  AA97: 4F              CLRA
  AA98: 34 06           PSHS   A,B
  AA9A: EC 62           LDD    2,S
  AA9C: 17 0E 6E        LBSR   $B90D                ; -> b1_sub_B90D
  AA9F: 32 62           LEAS   2,S
  AAA1: ED 7E           STD    -2,S
  AAA3: 27 03           BEQ    $AAA8
  AAA5: 32 62           LEAS   2,S
  AAA7: 39              RTS
  AAA8: 32 62           LEAS   2,S
  AAAA: 39              RTS

; -------------------------------------------------------------------------
; test_26_filter_b @ $AAAB: Self-Test 26: Measurement Dot Filter Channel B
; -------------------------------------------------------------------------
test_26_filter_b:
  AAAB: 34 06           PSHS   A,B
  AAAD: 5F              CLRB
  AAAE: 4F              CLRA
  AAAF: 34 06           PSHS   A,B
  AAB1: CC 00 08        LDD    #$0008
  AAB4: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AAB7: 32 62           LEAS   2,S
  AAB9: 5F              CLRB
  AABA: 4F              CLRA
  AABB: 34 06           PSHS   A,B
  AABD: CC 00 04        LDD    #$0004
  AAC0: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AAC3: 32 62           LEAS   2,S
  AAC5: 5F              CLRB
  AAC6: 4F              CLRA
  AAC7: 34 06           PSHS   A,B
  AAC9: CC 00 20        LDD    #$0020
  AACC: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AACF: 32 62           LEAS   2,S
  AAD1: 5F              CLRB
  AAD2: 4F              CLRA
  AAD3: 34 06           PSHS   A,B
  AAD5: CC 00 10        LDD    #$0010
  AAD8: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AADB: 32 62           LEAS   2,S
  AADD: CC 00 01        LDD    #$0001
  AAE0: 34 06           PSHS   A,B
  AAE2: CC 00 80        LDD    #$0080
  AAE5: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AAE8: 32 62           LEAS   2,S
  AAEA: CC 00 01        LDD    #$0001
  AAED: 34 06           PSHS   A,B
  AAEF: CC 00 40        LDD    #$0040
  AAF2: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AAF5: 32 62           LEAS   2,S
  AAF7: CC 00 01        LDD    #$0001
  AAFA: 34 06           PSHS   A,B
  AAFC: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AAFF: 32 62           LEAS   2,S
  AB01: 5F              CLRB
  AB02: 4F              CLRA
  AB03: 34 06           PSHS   A,B
  AB05: CC 00 02        LDD    #$0002
  AB08: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AB0B: 32 62           LEAS   2,S
  AB0D: CC 00 01        LDD    #$0001
  AB10: 34 06           PSHS   A,B
  AB12: EC 62           LDD    2,S
  AB14: 17 04 06        LBSR   $AF1D                ; -> b1_sub_AF1D
  AB17: 32 62           LEAS   2,S
  AB19: ED 7E           STD    -2,S
  AB1B: 27 03           BEQ    $AB20
  AB1D: 32 62           LEAS   2,S
  AB1F: 39              RTS
  AB20: CC 00 01        LDD    #$0001
  AB23: 34 06           PSHS   A,B
  AB25: CC 00 10        LDD    #$0010
  AB28: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AB2B: 32 62           LEAS   2,S
  AB2D: CC 00 01        LDD    #$0001
  AB30: 34 06           PSHS   A,B
  AB32: EC 62           LDD    2,S
  AB34: 17 05 B0        LBSR   $B0E7                ; -> b1_sub_B0E7
  AB37: 32 62           LEAS   2,S
  AB39: ED 7E           STD    -2,S
  AB3B: 27 03           BEQ    $AB40
  AB3D: 32 62           LEAS   2,S
  AB3F: 39              RTS
  AB40: CC 00 01        LDD    #$0001
  AB43: 34 06           PSHS   A,B
  AB45: EC 62           LDD    2,S
  AB47: 17 07 F8        LBSR   $B342                ; -> b1_sub_B342
  AB4A: 32 62           LEAS   2,S
  AB4C: ED 7E           STD    -2,S
  AB4E: 27 03           BEQ    $AB53
  AB50: 32 62           LEAS   2,S
  AB52: 39              RTS
  AB53: CC 00 01        LDD    #$0001
  AB56: 34 06           PSHS   A,B
  AB58: EC 62           LDD    2,S
  AB5A: 17 0D B0        LBSR   $B90D                ; -> b1_sub_B90D
  AB5D: 32 62           LEAS   2,S
  AB5F: ED 7E           STD    -2,S
  AB61: 27 03           BEQ    $AB66
  AB63: 32 62           LEAS   2,S
  AB65: 39              RTS
  AB66: 32 62           LEAS   2,S
  AB68: 39              RTS

; -------------------------------------------------------------------------
; test_27_interleave_ab @ $AB69: Self-Test 27: Measurement A->B / B->A Interleave
; -------------------------------------------------------------------------
test_27_interleave_ab:
  AB69: 34 06           PSHS   A,B
  AB6B: 32 7E           LEAS   -2,S
  AB6D: 5F              CLRB
  AB6E: 4F              CLRA
  AB6F: 34 06           PSHS   A,B
  AB71: CC 00 08        LDD    #$0008
  AB74: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AB77: 32 62           LEAS   2,S
  AB79: 5F              CLRB
  AB7A: 4F              CLRA
  AB7B: 34 06           PSHS   A,B
  AB7D: CC 00 04        LDD    #$0004
  AB80: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AB83: 32 62           LEAS   2,S
  AB85: CC 00 01        LDD    #$0001
  AB88: 34 06           PSHS   A,B
  AB8A: CC 00 20        LDD    #$0020
  AB8D: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AB90: 32 62           LEAS   2,S
  AB92: CC 00 01        LDD    #$0001
  AB95: 34 06           PSHS   A,B
  AB97: CC 00 10        LDD    #$0010
  AB9A: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AB9D: 32 62           LEAS   2,S
  AB9F: CC 00 01        LDD    #$0001
  ABA2: 34 06           PSHS   A,B
  ABA4: CC 00 80        LDD    #$0080
  ABA7: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  ABAA: 32 62           LEAS   2,S
  ABAC: CC 00 01        LDD    #$0001
  ABAF: 34 06           PSHS   A,B
  ABB1: CC 00 40        LDD    #$0040
  ABB4: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  ABB7: 32 62           LEAS   2,S
  ABB9: CC 00 01        LDD    #$0001
  ABBC: 34 06           PSHS   A,B
  ABBE: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  ABC1: 32 62           LEAS   2,S
  ABC3: CC 00 01        LDD    #$0001
  ABC6: 34 06           PSHS   A,B
  ABC8: CC 00 02        LDD    #$0002
  ABCB: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  ABCE: 32 62           LEAS   2,S
  ABD0: E6 9F EE 1A     LDB    [$EE1A]
  ABD4: C4 FD           ANDB   #$FD
  ABD6: E7 9F EE 1A     STB    [$EE1A]
  ABDA: C4 E7           ANDB   #$E7
  ABDC: E7 9F EE 1A     STB    [$EE1A]
  ABE0: CC 00 07        LDD    #$0007
  ABE3: 34 06           PSHS   A,B
  ABE5: 5F              CLRB
  ABE6: 4F              CLRA
  ABE7: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  ABEA: 32 62           LEAS   2,S
  ABEC: CC 00 07        LDD    #$0007
  ABEF: 34 06           PSHS   A,B
  ABF1: CC 00 01        LDD    #$0001
  ABF4: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  ABF7: 32 62           LEAS   2,S
  ABF9: CC 00 30        LDD    #$0030
  ABFC: ED E4           STD    ,S
  ABFE: C6 66           LDB    #$66
  AC00: E7 9F EE 2C     STB    [$EE2C]
  AC04: C6 EE           LDB    #$EE
  AC06: E7 9F EE 2E     STB    [$EE2E]
  AC0A: CC 3F FF        LDD    #$3FFF
  AC0D: 34 06           PSHS   A,B
  AC0F: 5F              CLRB
  AC10: 4F              CLRA
  AC11: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AC14: 32 62           LEAS   2,S
  AC16: CC 3F FF        LDD    #$3FFF
  AC19: 34 06           PSHS   A,B
  AC1B: CC 00 01        LDD    #$0001
  AC1E: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AC21: 32 62           LEAS   2,S
  AC23: CC 00 3E        LDD    #$003E
  AC26: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AC29: 6F 9F EE 28     CLR    [$EE28]
  AC2D: 6F 9F EE 2A     CLR    [$EE2A]
  AC31: CC 00 01        LDD    #$0001
  AC34: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  AC37: 5F              CLRB
  AC38: 4F              CLRA
  AC39: 34 06           PSHS   A,B
  AC3B: CC 00 40        LDD    #$0040
  AC3E: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AC41: 32 62           LEAS   2,S
  AC43: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  AC46: A4 E4           ANDA   ,S
  AC48: E4 61           ANDB   1,S
  AC4A: CE 00 00        LDU    #$0000
  AC4D: AE 62           LDX    2,S
  AC4F: ED 0B           STD    11,X
  AC51: EF 09           STU    9,X
  AC53: CC 00 00        LDD    #$0000
  AC56: CE 00 00        LDU    #$0000
  AC59: AE 62           LDX    2,S
  AC5B: ED 03           STD    3,X
  AC5D: EF 01           STU    1,X
  AC5F: CC 00 00        LDD    #$0000
  AC62: CE 00 00        LDU    #$0000
  AC65: AE 62           LDX    2,S
  AC67: ED 07           STD    7,X
  AC69: EF 05           STU    5,X
  AC6B: AE 62           LDX    2,S
  AC6D: EC 0B           LDD    11,X
  AC6F: EE 09           LDU    9,X
  AC71: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  AC74: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  AC78: 27 08           BEQ    $AC82
  AC7A: C6 31           LDB    #$31
  AC7C: E7 F8 02        STB    [2,S]
  AC7F: 32 64           LEAS   4,S
  AC81: 39              RTS
  AC82: 5F              CLRB
  AC83: 4F              CLRA
  AC84: 34 06           PSHS   A,B
  AC86: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AC89: 32 62           LEAS   2,S
  AC8B: 5F              CLRB
  AC8C: 4F              CLRA
  AC8D: 34 06           PSHS   A,B
  AC8F: CC 00 01        LDD    #$0001
  AC92: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AC95: 32 62           LEAS   2,S
  AC97: CC 00 3E        LDD    #$003E
  AC9A: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AC9D: CC 00 01        LDD    #$0001
  ACA0: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  ACA3: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  ACA6: A4 E4           ANDA   ,S
  ACA8: E4 61           ANDB   1,S
  ACAA: CE 00 00        LDU    #$0000
  ACAD: AE 62           LDX    2,S
  ACAF: ED 0B           STD    11,X
  ACB1: EF 09           STU    9,X
  ACB3: CC 00 20        LDD    #$0020
  ACB6: CE 00 00        LDU    #$0000
  ACB9: AE 62           LDX    2,S
  ACBB: ED 03           STD    3,X
  ACBD: EF 01           STU    1,X
  ACBF: CC 00 20        LDD    #$0020
  ACC2: CE 00 00        LDU    #$0000
  ACC5: AE 62           LDX    2,S
  ACC7: ED 07           STD    7,X
  ACC9: EF 05           STU    5,X
  ACCB: AE 62           LDX    2,S
  ACCD: EC 0B           LDD    11,X
  ACCF: EE 09           LDU    9,X
  ACD1: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  ACD4: 00 00 00 20     FCB    $00,$00,$00,$20      ; inline literal: float=4.48416e-44 (0x00000020)
  ACD8: 27 08           BEQ    $ACE2
  ACDA: C6 31           LDB    #$31
  ACDC: E7 F8 02        STB    [2,S]
  ACDF: 32 64           LEAS   4,S
  ACE1: 39              RTS
  ACE2: CC 3F FF        LDD    #$3FFF
  ACE5: 34 06           PSHS   A,B
  ACE7: 5F              CLRB
  ACE8: 4F              CLRA
  ACE9: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  ACEC: 32 62           LEAS   2,S
  ACEE: CC 3F FF        LDD    #$3FFF
  ACF1: 34 06           PSHS   A,B
  ACF3: CC 00 01        LDD    #$0001
  ACF6: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  ACF9: 32 62           LEAS   2,S
  ACFB: CC 00 3E        LDD    #$003E
  ACFE: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AD01: CC 00 01        LDD    #$0001
  AD04: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  AD07: 5F              CLRB
  AD08: 4F              CLRA
  AD09: 34 06           PSHS   A,B
  AD0B: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AD0E: 32 62           LEAS   2,S
  AD10: 5F              CLRB
  AD11: 4F              CLRA
  AD12: 34 06           PSHS   A,B
  AD14: CC 00 01        LDD    #$0001
  AD17: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AD1A: 32 62           LEAS   2,S
  AD1C: CC 00 3E        LDD    #$003E
  AD1F: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AD22: CC 00 01        LDD    #$0001
  AD25: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  AD28: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  AD2B: A4 E4           ANDA   ,S
  AD2D: E4 61           ANDB   1,S
  AD2F: CE 00 00        LDU    #$0000
  AD32: AE 62           LDX    2,S
  AD34: ED 0B           STD    11,X
  AD36: EF 09           STU    9,X
  AD38: CC 00 30        LDD    #$0030
  AD3B: CE 00 00        LDU    #$0000
  AD3E: AE 62           LDX    2,S
  AD40: ED 03           STD    3,X
  AD42: EF 01           STU    1,X
  AD44: CC 00 30        LDD    #$0030
  AD47: CE 00 00        LDU    #$0000
  AD4A: AE 62           LDX    2,S
  AD4C: ED 07           STD    7,X
  AD4E: EF 05           STU    5,X
  AD50: AE 62           LDX    2,S
  AD52: EC 0B           LDD    11,X
  AD54: EE 09           LDU    9,X
  AD56: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  AD59: 00 00 00 30     FCB    $00,$00,$00,$30      ; inline literal: float=6.72623e-44 (0x00000030)
  AD5D: 27 08           BEQ    $AD67
  AD5F: C6 32           LDB    #$32
  AD61: E7 F8 02        STB    [2,S]
  AD64: 32 64           LEAS   4,S
  AD66: 39              RTS
  AD67: CC 00 01        LDD    #$0001
  AD6A: 34 06           PSHS   A,B
  AD6C: CC 00 40        LDD    #$0040
  AD6F: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  AD72: 32 62           LEAS   2,S
  AD74: CC 3F FF        LDD    #$3FFF
  AD77: 34 06           PSHS   A,B
  AD79: 5F              CLRB
  AD7A: 4F              CLRA
  AD7B: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AD7E: 32 62           LEAS   2,S
  AD80: CC 3F FF        LDD    #$3FFF
  AD83: 34 06           PSHS   A,B
  AD85: CC 00 01        LDD    #$0001
  AD88: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AD8B: 32 62           LEAS   2,S
  AD8D: CC 00 3E        LDD    #$003E
  AD90: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AD93: 6F 9F EE 28     CLR    [$EE28]
  AD97: 6F 9F EE 2A     CLR    [$EE2A]
  AD9B: CC 00 01        LDD    #$0001
  AD9E: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  ADA1: 5F              CLRB
  ADA2: 4F              CLRA
  ADA3: 34 06           PSHS   A,B
  ADA5: CC 00 80        LDD    #$0080
  ADA8: BD 89 45        JSR    $8945                ; -> far_set_acq_ctrl_bits
  ADAB: 32 62           LEAS   2,S
  ADAD: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  ADB0: A4 E4           ANDA   ,S
  ADB2: E4 61           ANDB   1,S
  ADB4: CE 00 00        LDU    #$0000
  ADB7: AE 62           LDX    2,S
  ADB9: ED 0B           STD    11,X
  ADBB: EF 09           STU    9,X
  ADBD: CC 00 00        LDD    #$0000
  ADC0: CE 00 00        LDU    #$0000
  ADC3: AE 62           LDX    2,S
  ADC5: ED 03           STD    3,X
  ADC7: EF 01           STU    1,X
  ADC9: CC 00 00        LDD    #$0000
  ADCC: CE 00 00        LDU    #$0000
  ADCF: AE 62           LDX    2,S
  ADD1: ED 07           STD    7,X
  ADD3: EF 05           STU    5,X
  ADD5: AE 62           LDX    2,S
  ADD7: EC 0B           LDD    11,X
  ADD9: EE 09           LDU    9,X
  ADDB: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  ADDE: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  ADE2: 27 08           BEQ    $ADEC
  ADE4: C6 33           LDB    #$33
  ADE6: E7 F8 02        STB    [2,S]
  ADE9: 32 64           LEAS   4,S
  ADEB: 39              RTS
  ADEC: 5F              CLRB
  ADED: 4F              CLRA
  ADEE: 34 06           PSHS   A,B
  ADF0: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  ADF3: 32 62           LEAS   2,S
  ADF5: 5F              CLRB
  ADF6: 4F              CLRA
  ADF7: 34 06           PSHS   A,B
  ADF9: CC 00 01        LDD    #$0001
  ADFC: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  ADFF: 32 62           LEAS   2,S
  AE01: CC 00 3E        LDD    #$003E
  AE04: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AE07: CC 00 01        LDD    #$0001
  AE0A: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  AE0D: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  AE10: A4 E4           ANDA   ,S
  AE12: E4 61           ANDB   1,S
  AE14: CE 00 00        LDU    #$0000
  AE17: AE 62           LDX    2,S
  AE19: ED 0B           STD    11,X
  AE1B: EF 09           STU    9,X
  AE1D: CC 00 10        LDD    #$0010
  AE20: CE 00 00        LDU    #$0000
  AE23: AE 62           LDX    2,S
  AE25: ED 03           STD    3,X
  AE27: EF 01           STU    1,X
  AE29: CC 00 10        LDD    #$0010
  AE2C: CE 00 00        LDU    #$0000
  AE2F: AE 62           LDX    2,S
  AE31: ED 07           STD    7,X
  AE33: EF 05           STU    5,X
  AE35: AE 62           LDX    2,S
  AE37: EC 0B           LDD    11,X
  AE39: EE 09           LDU    9,X
  AE3B: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  AE3E: 00 00 00 10     FCB    $00,$00,$00,$10      ; inline literal: float=2.24208e-44 (0x00000010)
  AE42: 27 08           BEQ    $AE4C
  AE44: C6 33           LDB    #$33
  AE46: E7 F8 02        STB    [2,S]
  AE49: 32 64           LEAS   4,S
  AE4B: 39              RTS
  AE4C: CC 3F FF        LDD    #$3FFF
  AE4F: 34 06           PSHS   A,B
  AE51: 5F              CLRB
  AE52: 4F              CLRA
  AE53: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AE56: 32 62           LEAS   2,S
  AE58: CC 3F FF        LDD    #$3FFF
  AE5B: 34 06           PSHS   A,B
  AE5D: CC 00 01        LDD    #$0001
  AE60: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AE63: 32 62           LEAS   2,S
  AE65: CC 00 3E        LDD    #$003E
  AE68: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AE6B: CC 00 01        LDD    #$0001
  AE6E: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  AE71: 5F              CLRB
  AE72: 4F              CLRA
  AE73: 34 06           PSHS   A,B
  AE75: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AE78: 32 62           LEAS   2,S
  AE7A: 5F              CLRB
  AE7B: 4F              CLRA
  AE7C: 34 06           PSHS   A,B
  AE7E: CC 00 01        LDD    #$0001
  AE81: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  AE84: 32 62           LEAS   2,S
  AE86: CC 00 3E        LDD    #$003E
  AE89: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  AE8C: CC 00 01        LDD    #$0001
  AE8F: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  AE92: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  AE95: A4 E4           ANDA   ,S
  AE97: E4 61           ANDB   1,S
  AE99: CE 00 00        LDU    #$0000
  AE9C: AE 62           LDX    2,S
  AE9E: ED 0B           STD    11,X
  AEA0: EF 09           STU    9,X
  AEA2: CC 00 30        LDD    #$0030
  AEA5: CE 00 00        LDU    #$0000
  AEA8: AE 62           LDX    2,S
  AEAA: ED 03           STD    3,X
  AEAC: EF 01           STU    1,X
  AEAE: CC 00 30        LDD    #$0030
  AEB1: CE 00 00        LDU    #$0000
  AEB4: AE 62           LDX    2,S
  AEB6: ED 07           STD    7,X
  AEB8: EF 05           STU    5,X
  AEBA: AE 62           LDX    2,S
  AEBC: EC 0B           LDD    11,X
  AEBE: EE 09           LDU    9,X
  AEC0: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  AEC3: 00 00 00 30     FCB    $00,$00,$00,$30      ; inline literal: float=6.72623e-44 (0x00000030)
  AEC7: 27 08           BEQ    $AED1
  AEC9: C6 34           LDB    #$34
  AECB: E7 F8 02        STB    [2,S]
  AECE: 32 64           LEAS   4,S
  AED0: 39              RTS
  AED1: 32 64           LEAS   4,S
  AED3: 39              RTS

; -------------------------------------------------------------------------
; test_16_ref_level @ $AED4: Self-Test 16: Measurement Reference Level comparator
; -------------------------------------------------------------------------
test_16_ref_level:
  AED4: 34 06           PSHS   A,B
  AED6: EC E4           LDD    ,S
  AED8: 34 06           PSHS   A,B
  AEDA: CC 00 31        LDD    #$0031
  AEDD: 34 06           PSHS   A,B
  AEDF: CC 00 28        LDD    #$0028
  AEE2: 34 06           PSHS   A,B
  AEE4: CC 00 0E        LDD    #$000E
  AEE7: 34 06           PSHS   A,B
  AEE9: FC EE 32        LDD    $EE32
  AEEC: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  AEEF: 32 68           LEAS   8,S
  AEF1: ED 7E           STD    -2,S
  AEF3: 27 03           BEQ    $AEF8
  AEF5: 32 62           LEAS   2,S
  AEF7: 39              RTS
  AEF8: EC E4           LDD    ,S
  AEFA: 34 06           PSHS   A,B
  AEFC: CC 00 32        LDD    #$0032
  AEFF: 34 06           PSHS   A,B
  AF01: CC 00 29        LDD    #$0029
  AF04: 34 06           PSHS   A,B
  AF06: CC 00 0E        LDD    #$000E
  AF09: 34 06           PSHS   A,B
  AF0B: FC EE 34        LDD    $EE34
  AF0E: BD A2 B6        JSR    $A2B6                ; -> b1_sub_A2B6
  AF11: 32 68           LEAS   8,S
  AF13: ED 7E           STD    -2,S
  AF15: 27 03           BEQ    $AF1A
  AF17: 32 62           LEAS   2,S
  AF19: 39              RTS
  AF1A: 32 62           LEAS   2,S
  AF1C: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_AF1D @ $AF1D: Bank 1 subroutine @ $AF1D
; -------------------------------------------------------------------------
b1_sub_AF1D:
  AF1D: 34 06           PSHS   A,B
  AF1F: 32 7F           LEAS   -1,S
  AF21: E6 9F EE 1A     LDB    [$EE1A]
  AF25: C4 FD           ANDB   #$FD
  AF27: E7 9F EE 1A     STB    [$EE1A]
  AF2B: E6 66           LDB    6,S
  AF2D: 58              ASLB
  AF2E: 34 04           PSHS   B
  AF30: C6 01           LDB    #$01
  AF32: A6 E0           LDA    ,S+
  AF34: 27 04           BEQ    $AF3A
  AF36: 58              ASLB
  AF37: 4A              DECA
  AF38: 26 FC           BNE    $AF36
  AF3A: E7 E4           STB    ,S
  AF3C: CC 00 07        LDD    #$0007
  AF3F: 34 06           PSHS   A,B
  AF41: E6 68           LDB    8,S
  AF43: 4F              CLRA
  AF44: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  AF47: 32 62           LEAS   2,S
  AF49: CC 1E 7A        LDD    #$1E7A
  AF4C: 34 06           PSHS   A,B
  AF4E: E6 68           LDB    8,S
  AF50: 4F              CLRA
  AF51: 17 0A 8B        LBSR   $B9DF                ; -> b1_sub_B9DF
  AF54: 32 62           LEAS   2,S
  AF56: C1 00           CMPB   #$00
  AF58: 26 2F           BNE    $AF89
  AF5A: CC 00 00        LDD    #$0000
  AF5D: CE 00 00        LDU    #$0000
  AF60: AE 61           LDX    1,S
  AF62: ED 0B           STD    11,X
  AF64: EF 09           STU    9,X
  AF66: E6 E4           LDB    ,S
  AF68: 4F              CLRA
  AF69: CE 00 00        LDU    #$0000
  AF6C: AE 61           LDX    1,S
  AF6E: ED 03           STD    3,X
  AF70: EF 01           STU    1,X
  AF72: E6 E4           LDB    ,S
  AF74: 4F              CLRA
  AF75: CE 00 00        LDU    #$0000
  AF78: AE 61           LDX    1,S
  AF7A: ED 07           STD    7,X
  AF7C: EF 05           STU    5,X
  AF7E: C6 31           LDB    #$31
  AF80: E7 F8 01        STB    [1,S]
  AF83: CC 00 01        LDD    #$0001
  AF86: 32 63           LEAS   3,S
  AF88: 39              RTS
  AF89: CC 21 86        LDD    #$2186
  AF8C: 34 06           PSHS   A,B
  AF8E: E6 68           LDB    8,S
  AF90: 4F              CLRA
  AF91: 17 0A 4B        LBSR   $B9DF                ; -> b1_sub_B9DF
  AF94: 32 62           LEAS   2,S
  AF96: E1 E4           CMPB   ,S
  AF98: 26 2F           BNE    $AFC9
  AF9A: E6 E4           LDB    ,S
  AF9C: 4F              CLRA
  AF9D: CE 00 00        LDU    #$0000
  AFA0: AE 61           LDX    1,S
  AFA2: ED 0B           STD    11,X
  AFA4: EF 09           STU    9,X
  AFA6: CC 00 00        LDD    #$0000
  AFA9: CE 00 00        LDU    #$0000
  AFAC: AE 61           LDX    1,S
  AFAE: ED 03           STD    3,X
  AFB0: EF 01           STU    1,X
  AFB2: CC 00 00        LDD    #$0000
  AFB5: CE 00 00        LDU    #$0000
  AFB8: AE 61           LDX    1,S
  AFBA: ED 07           STD    7,X
  AFBC: EF 05           STU    5,X
  AFBE: C6 31           LDB    #$31
  AFC0: E7 F8 01        STB    [1,S]
  AFC3: CC 00 01        LDD    #$0001
  AFC6: 32 63           LEAS   3,S
  AFC8: 39              RTS
  AFC9: CC 00 05        LDD    #$0005
  AFCC: 34 06           PSHS   A,B
  AFCE: E6 68           LDB    8,S
  AFD0: 4F              CLRA
  AFD1: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  AFD4: 32 62           LEAS   2,S
  AFD6: 5F              CLRB
  AFD7: 4F              CLRA
  AFD8: 34 06           PSHS   A,B
  AFDA: E6 68           LDB    8,S
  AFDC: 4F              CLRA
  AFDD: 17 09 FF        LBSR   $B9DF                ; -> b1_sub_B9DF
  AFE0: 32 62           LEAS   2,S
  AFE2: C1 00           CMPB   #$00
  AFE4: 26 2F           BNE    $B015
  AFE6: CC 00 00        LDD    #$0000
  AFE9: CE 00 00        LDU    #$0000
  AFEC: AE 61           LDX    1,S
  AFEE: ED 0B           STD    11,X
  AFF0: EF 09           STU    9,X
  AFF2: E6 E4           LDB    ,S
  AFF4: 4F              CLRA
  AFF5: CE 00 00        LDU    #$0000
  AFF8: AE 61           LDX    1,S
  AFFA: ED 03           STD    3,X
  AFFC: EF 01           STU    1,X
  AFFE: E6 E4           LDB    ,S
  B000: 4F              CLRA
  B001: CE 00 00        LDU    #$0000
  B004: AE 61           LDX    1,S
  B006: ED 07           STD    7,X
  B008: EF 05           STU    5,X
  B00A: C6 32           LDB    #$32
  B00C: E7 F8 01        STB    [1,S]
  B00F: CC 00 01        LDD    #$0001
  B012: 32 63           LEAS   3,S
  B014: 39              RTS
  B015: CC 03 0C        LDD    #$030C
  B018: 34 06           PSHS   A,B
  B01A: E6 68           LDB    8,S
  B01C: 4F              CLRA
  B01D: 17 09 BF        LBSR   $B9DF                ; -> b1_sub_B9DF
  B020: 32 62           LEAS   2,S
  B022: E1 E4           CMPB   ,S
  B024: 26 2F           BNE    $B055
  B026: E6 E4           LDB    ,S
  B028: 4F              CLRA
  B029: CE 00 00        LDU    #$0000
  B02C: AE 61           LDX    1,S
  B02E: ED 0B           STD    11,X
  B030: EF 09           STU    9,X
  B032: CC 00 00        LDD    #$0000
  B035: CE 00 00        LDU    #$0000
  B038: AE 61           LDX    1,S
  B03A: ED 03           STD    3,X
  B03C: EF 01           STU    1,X
  B03E: CC 00 00        LDD    #$0000
  B041: CE 00 00        LDU    #$0000
  B044: AE 61           LDX    1,S
  B046: ED 07           STD    7,X
  B048: EF 05           STU    5,X
  B04A: C6 32           LDB    #$32
  B04C: E7 F8 01        STB    [1,S]
  B04F: CC 00 01        LDD    #$0001
  B052: 32 63           LEAS   3,S
  B054: 39              RTS
  B055: CC 00 04        LDD    #$0004
  B058: 34 06           PSHS   A,B
  B05A: E6 68           LDB    8,S
  B05C: 4F              CLRA
  B05D: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  B060: 32 62           LEAS   2,S
  B062: CC 3F FF        LDD    #$3FFF
  B065: 34 06           PSHS   A,B
  B067: E6 68           LDB    8,S
  B069: 4F              CLRA
  B06A: 17 09 72        LBSR   $B9DF                ; -> b1_sub_B9DF
  B06D: 32 62           LEAS   2,S
  B06F: E1 E4           CMPB   ,S
  B071: 26 2F           BNE    $B0A2
  B073: E6 E4           LDB    ,S
  B075: 4F              CLRA
  B076: CE 00 00        LDU    #$0000
  B079: AE 61           LDX    1,S
  B07B: ED 0B           STD    11,X
  B07D: EF 09           STU    9,X
  B07F: CC 00 00        LDD    #$0000
  B082: CE 00 00        LDU    #$0000
  B085: AE 61           LDX    1,S
  B087: ED 03           STD    3,X
  B089: EF 01           STU    1,X
  B08B: CC 00 00        LDD    #$0000
  B08E: CE 00 00        LDU    #$0000
  B091: AE 61           LDX    1,S
  B093: ED 07           STD    7,X
  B095: EF 05           STU    5,X
  B097: C6 33           LDB    #$33
  B099: E7 F8 01        STB    [1,S]
  B09C: CC 00 01        LDD    #$0001
  B09F: 32 63           LEAS   3,S
  B0A1: 39              RTS
  B0A2: CC 3C F4        LDD    #$3CF4
  B0A5: 34 06           PSHS   A,B
  B0A7: E6 68           LDB    8,S
  B0A9: 4F              CLRA
  B0AA: 17 09 32        LBSR   $B9DF                ; -> b1_sub_B9DF
  B0AD: 32 62           LEAS   2,S
  B0AF: C1 00           CMPB   #$00
  B0B1: 26 2F           BNE    $B0E2
  B0B3: CC 00 00        LDD    #$0000
  B0B6: CE 00 00        LDU    #$0000
  B0B9: AE 61           LDX    1,S
  B0BB: ED 0B           STD    11,X
  B0BD: EF 09           STU    9,X
  B0BF: E6 E4           LDB    ,S
  B0C1: 4F              CLRA
  B0C2: CE 00 00        LDU    #$0000
  B0C5: AE 61           LDX    1,S
  B0C7: ED 03           STD    3,X
  B0C9: EF 01           STU    1,X
  B0CB: E6 E4           LDB    ,S
  B0CD: 4F              CLRA
  B0CE: CE 00 00        LDU    #$0000
  B0D1: AE 61           LDX    1,S
  B0D3: ED 07           STD    7,X
  B0D5: EF 05           STU    5,X
  B0D7: C6 33           LDB    #$33
  B0D9: E7 F8 01        STB    [1,S]
  B0DC: CC 00 01        LDD    #$0001
  B0DF: 32 63           LEAS   3,S
  B0E1: 39              RTS
  B0E2: 5F              CLRB
  B0E3: 4F              CLRA
  B0E4: 32 63           LEAS   3,S
  B0E6: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_B0E7 @ $B0E7: Bank 1 subroutine @ $B0E7
; -------------------------------------------------------------------------
b1_sub_B0E7:
  B0E7: 34 06           PSHS   A,B
  B0E9: 32 7A           LEAS   -6,S
  B0EB: E6 9F EE 1A     LDB    [$EE1A]
  B0EF: C4 FD           ANDB   #$FD
  B0F1: E7 9F EE 1A     STB    [$EE1A]
  B0F5: C4 E7           ANDB   #$E7
  B0F7: E7 9F EE 1A     STB    [$EE1A]
  B0FB: CC 00 07        LDD    #$0007
  B0FE: 34 06           PSHS   A,B
  B100: EC 6C           LDD    12,S
  B102: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  B105: 32 62           LEAS   2,S
  B107: EC 6A           LDD    10,S
  B109: 58              ASLB
  B10A: 49              ROLA
  B10B: 34 06           PSHS   A,B
  B10D: CC 00 02        LDD    #$0002
  B110: AE E1           LDX    ,S++
  B112: 27 06           BEQ    $B11A
  B114: 58              ASLB
  B115: 49              ROLA
  B116: 30 1F           LEAX   -1,X
  B118: 26 FA           BNE    $B114
  B11A: ED E4           STD    ,S
  B11C: CC 00 01        LDD    #$0001
  B11F: ED 62           STD    2,S
  B121: 16 02 0F        LBRA   $B333
  B124: EC 6A           LDD    10,S
  B126: 58              ASLB
  B127: 49              ROLA
  B128: 58              ASLB
  B129: 49              ROLA
  B12A: 34 06           PSHS   A,B
  B12C: CC 00 07        LDD    #$0007
  B12F: A3 64           SUBD   4,S
  B131: AE E1           LDX    ,S++
  B133: 27 06           BEQ    $B13B
  B135: 58              ASLB
  B136: 49              ROLA
  B137: 30 1F           LEAX   -1,X
  B139: 26 FA           BNE    $B135
  B13B: E7 9F EE 2C     STB    [$EE2C]
  B13F: 5F              CLRB
  B140: 4F              CLRA
  B141: 34 06           PSHS   A,B
  B143: EC 6C           LDD    12,S
  B145: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B148: 32 62           LEAS   2,S
  B14A: CC 00 3E        LDD    #$003E
  B14D: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B150: EC 6A           LDD    10,S
  B152: 58              ASLB
  B153: 49              ROLA
  B154: 8E EE 28        LDX    #$EE28
  B157: 30 8B           LEAX   D,X
  B159: 6F 94           CLR    [,X]
  B15B: CC 00 01        LDD    #$0001
  B15E: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B161: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B164: A4 E4           ANDA   ,S
  B166: E4 61           ANDB   1,S
  B168: CE 00 00        LDU    #$0000
  B16B: AE 66           LDX    6,S
  B16D: ED 0B           STD    11,X
  B16F: EF 09           STU    9,X
  B171: EC E4           LDD    ,S
  B173: CE 00 00        LDU    #$0000
  B176: 34 06           PSHS   A,B
  B178: 34 40           PSHS   U
  B17A: AE 6A           LDX    10,S
  B17C: EC 0B           LDD    11,X
  B17E: EE 09           LDU    9,X
  B180: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  B183: 27 21           BEQ    $B1A6
  B185: EC E4           LDD    ,S
  B187: CE 00 00        LDU    #$0000
  B18A: AE 66           LDX    6,S
  B18C: ED 03           STD    3,X
  B18E: EF 01           STU    1,X
  B190: EC E4           LDD    ,S
  B192: CE 00 00        LDU    #$0000
  B195: AE 66           LDX    6,S
  B197: ED 07           STD    7,X
  B199: EF 05           STU    5,X
  B19B: C6 34           LDB    #$34
  B19D: E7 F8 06        STB    [6,S]
  B1A0: CC 00 01        LDD    #$0001
  B1A3: 32 68           LEAS   8,S
  B1A5: 39              RTS
  B1A6: CC 3F FF        LDD    #$3FFF
  B1A9: 34 06           PSHS   A,B
  B1AB: EC 6C           LDD    12,S
  B1AD: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B1B0: 32 62           LEAS   2,S
  B1B2: CC 00 3E        LDD    #$003E
  B1B5: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B1B8: CC 00 01        LDD    #$0001
  B1BB: ED 64           STD    4,S
  B1BD: 16 00 A1        LBRA   $B261
  B1C0: CC 00 01        LDD    #$0001
  B1C3: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B1C6: EC 64           LDD    4,S
  B1C8: 10 A3 62        CMPD   2,S
  B1CB: 27 45           BEQ    $B212
  B1CD: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B1D0: A4 E4           ANDA   ,S
  B1D2: E4 61           ANDB   1,S
  B1D4: CE 00 00        LDU    #$0000
  B1D7: AE 66           LDX    6,S
  B1D9: ED 0B           STD    11,X
  B1DB: EF 09           STU    9,X
  B1DD: EC E4           LDD    ,S
  B1DF: CE 00 00        LDU    #$0000
  B1E2: 34 06           PSHS   A,B
  B1E4: 34 40           PSHS   U
  B1E6: AE 6A           LDX    10,S
  B1E8: EC 0B           LDD    11,X
  B1EA: EE 09           LDU    9,X
  B1EC: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  B1EF: 27 21           BEQ    $B212
  B1F1: EC E4           LDD    ,S
  B1F3: CE 00 00        LDU    #$0000
  B1F6: AE 66           LDX    6,S
  B1F8: ED 03           STD    3,X
  B1FA: EF 01           STU    1,X
  B1FC: EC E4           LDD    ,S
  B1FE: CE 00 00        LDU    #$0000
  B201: AE 66           LDX    6,S
  B203: ED 07           STD    7,X
  B205: EF 05           STU    5,X
  B207: C6 35           LDB    #$35
  B209: E7 F8 06        STB    [6,S]
  B20C: CC 00 01        LDD    #$0001
  B20F: 32 68           LEAS   8,S
  B211: 39              RTS
  B212: EC 64           LDD    4,S
  B214: 10 A3 62        CMPD   2,S
  B217: 26 42           BNE    $B25B
  B219: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B21C: A4 E4           ANDA   ,S
  B21E: E4 61           ANDB   1,S
  B220: CE 00 00        LDU    #$0000
  B223: AE 66           LDX    6,S
  B225: ED 0B           STD    11,X
  B227: EF 09           STU    9,X
  B229: AE 66           LDX    6,S
  B22B: EC 0B           LDD    11,X
  B22D: EE 09           LDU    9,X
  B22F: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B232: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B236: 27 23           BEQ    $B25B
  B238: CC 00 00        LDD    #$0000
  B23B: CE 00 00        LDU    #$0000
  B23E: AE 66           LDX    6,S
  B240: ED 03           STD    3,X
  B242: EF 01           STU    1,X
  B244: CC 00 00        LDD    #$0000
  B247: CE 00 00        LDU    #$0000
  B24A: AE 66           LDX    6,S
  B24C: ED 07           STD    7,X
  B24E: EF 05           STU    5,X
  B250: C6 35           LDB    #$35
  B252: E7 F8 06        STB    [6,S]
  B255: CC 00 01        LDD    #$0001
  B258: 32 68           LEAS   8,S
  B25A: 39              RTS
  B25B: 6C 65           INC    5,S
  B25D: 26 02           BNE    $B261
  B25F: 6C 64           INC    4,S
  B261: EC 64           LDD    4,S
  B263: 10 A3 62        CMPD   2,S
  B266: 10 23 FF 56     LBLS   $B1C0
  B26A: 5F              CLRB
  B26B: 4F              CLRA
  B26C: 34 06           PSHS   A,B
  B26E: EC 6C           LDD    12,S
  B270: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B273: 32 62           LEAS   2,S
  B275: CC 00 3E        LDD    #$003E
  B278: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B27B: CC 00 01        LDD    #$0001
  B27E: ED 64           STD    4,S
  B280: 16 00 A1        LBRA   $B324
  B283: CC 00 01        LDD    #$0001
  B286: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B289: EC 64           LDD    4,S
  B28B: 10 A3 62        CMPD   2,S
  B28E: 27 42           BEQ    $B2D2
  B290: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B293: A4 E4           ANDA   ,S
  B295: E4 61           ANDB   1,S
  B297: CE 00 00        LDU    #$0000
  B29A: AE 66           LDX    6,S
  B29C: ED 0B           STD    11,X
  B29E: EF 09           STU    9,X
  B2A0: AE 66           LDX    6,S
  B2A2: EC 0B           LDD    11,X
  B2A4: EE 09           LDU    9,X
  B2A6: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B2A9: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B2AD: 27 23           BEQ    $B2D2
  B2AF: CC 00 00        LDD    #$0000
  B2B2: CE 00 00        LDU    #$0000
  B2B5: AE 66           LDX    6,S
  B2B7: ED 03           STD    3,X
  B2B9: EF 01           STU    1,X
  B2BB: CC 00 00        LDD    #$0000
  B2BE: CE 00 00        LDU    #$0000
  B2C1: AE 66           LDX    6,S
  B2C3: ED 07           STD    7,X
  B2C5: EF 05           STU    5,X
  B2C7: C6 35           LDB    #$35
  B2C9: E7 F8 06        STB    [6,S]
  B2CC: CC 00 01        LDD    #$0001
  B2CF: 32 68           LEAS   8,S
  B2D1: 39              RTS
  B2D2: EC 64           LDD    4,S
  B2D4: 10 A3 62        CMPD   2,S
  B2D7: 26 45           BNE    $B31E
  B2D9: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B2DC: A4 E4           ANDA   ,S
  B2DE: E4 61           ANDB   1,S
  B2E0: CE 00 00        LDU    #$0000
  B2E3: AE 66           LDX    6,S
  B2E5: ED 0B           STD    11,X
  B2E7: EF 09           STU    9,X
  B2E9: EC E4           LDD    ,S
  B2EB: CE 00 00        LDU    #$0000
  B2EE: 34 06           PSHS   A,B
  B2F0: 34 40           PSHS   U
  B2F2: AE 6A           LDX    10,S
  B2F4: EC 0B           LDD    11,X
  B2F6: EE 09           LDU    9,X
  B2F8: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  B2FB: 27 21           BEQ    $B31E
  B2FD: EC E4           LDD    ,S
  B2FF: CE 00 00        LDU    #$0000
  B302: AE 66           LDX    6,S
  B304: ED 03           STD    3,X
  B306: EF 01           STU    1,X
  B308: EC E4           LDD    ,S
  B30A: CE 00 00        LDU    #$0000
  B30D: AE 66           LDX    6,S
  B30F: ED 07           STD    7,X
  B311: EF 05           STU    5,X
  B313: C6 35           LDB    #$35
  B315: E7 F8 06        STB    [6,S]
  B318: CC 00 01        LDD    #$0001
  B31B: 32 68           LEAS   8,S
  B31D: 39              RTS
  B31E: 6C 65           INC    5,S
  B320: 26 02           BNE    $B324
  B322: 6C 64           INC    4,S
  B324: EC 64           LDD    4,S
  B326: 10 A3 62        CMPD   2,S
  B329: 10 23 FF 56     LBLS   $B283
  B32D: 6C 63           INC    3,S
  B32F: 26 02           BNE    $B333
  B331: 6C 62           INC    2,S
  B333: EC 62           LDD    2,S
  B335: 10 83 00 08     CMPD   #$0008
  B339: 10 25 FD E7     LBCS   $B124
  B33D: 5F              CLRB
  B33E: 4F              CLRA
  B33F: 32 68           LEAS   8,S
  B341: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_B342 @ $B342: Bank 1 subroutine @ $B342
; -------------------------------------------------------------------------
b1_sub_B342:
  B342: 34 06           PSHS   A,B
  B344: 32 77           LEAS   -9,S
  B346: E6 9F EE 1A     LDB    [$EE1A]
  B34A: C4 FD           ANDB   #$FD
  B34C: E7 9F EE 1A     STB    [$EE1A]
  B350: C4 E7           ANDB   #$E7
  B352: E7 9F EE 1A     STB    [$EE1A]
  B356: CC 00 07        LDD    #$0007
  B359: 34 06           PSHS   A,B
  B35B: EC 6F           LDD    15,S
  B35D: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  B360: 32 62           LEAS   2,S
  B362: CC 00 20        LDD    #$0020
  B365: AE 6D           LDX    13,S
  B367: 27 06           BEQ    $B36F
  B369: 44              LSRA
  B36A: 56              RORB
  B36B: 30 1F           LEAX   -1,X
  B36D: 26 FA           BNE    $B369
  B36F: ED E4           STD    ,S
  B371: BD 81 60        JSR    $8160                ; -> disable_irq
  B374: FC 3F D2        LDD    $3FD2
  B377: ED 66           STD    6,S
  B379: F6 3F D4        LDB    $3FD4
  B37C: E7 68           STB    8,S
  B37E: 8E BA 1A        LDX    #$BA1A               ; b1_sub_BA1A
  B381: BF 3F D2        STX    $3FD2
  B384: C6 80           LDB    #$80
  B386: F7 3F D4        STB    $3FD4
  B389: CC 00 01        LDD    #$0001
  B38C: ED 62           STD    2,S
  B38E: 16 04 EB        LBRA   $B87C
  B391: EC 6D           LDD    13,S
  B393: 58              ASLB
  B394: 49              ROLA
  B395: 58              ASLB
  B396: 49              ROLA
  B397: 34 06           PSHS   A,B
  B399: CC 00 06        LDD    #$0006
  B39C: AE E1           LDX    ,S++
  B39E: 27 06           BEQ    $B3A6
  B3A0: 58              ASLB
  B3A1: 49              ROLA
  B3A2: 30 1F           LEAX   -1,X
  B3A4: 26 FA           BNE    $B3A0
  B3A6: E7 9F EE 2C     STB    [$EE2C]
  B3AA: EC 6D           LDD    13,S
  B3AC: 58              ASLB
  B3AD: 49              ROLA
  B3AE: 58              ASLB
  B3AF: 49              ROLA
  B3B0: 34 06           PSHS   A,B
  B3B2: CC 00 0F        LDD    #$000F
  B3B5: A3 64           SUBD   4,S
  B3B7: AE E1           LDX    ,S++
  B3B9: 27 06           BEQ    $B3C1
  B3BB: 58              ASLB
  B3BC: 49              ROLA
  B3BD: 30 1F           LEAX   -1,X
  B3BF: 26 FA           BNE    $B3BB
  B3C1: E7 9F EE 2E     STB    [$EE2E]
  B3C5: CC 3F FF        LDD    #$3FFF
  B3C8: 34 06           PSHS   A,B
  B3CA: EC 6F           LDD    15,S
  B3CC: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B3CF: 32 62           LEAS   2,S
  B3D1: CC 00 3E        LDD    #$003E
  B3D4: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B3D7: EC 6D           LDD    13,S
  B3D9: 58              ASLB
  B3DA: 49              ROLA
  B3DB: 8E EE 28        LDX    #$EE28
  B3DE: 30 8B           LEAX   D,X
  B3E0: 6F 94           CLR    [,X]
  B3E2: 7F 46 2D        CLR    $462D
  B3E5: CC 00 08        LDD    #$0008
  B3E8: AE 6D           LDX    13,S
  B3EA: 27 06           BEQ    $B3F2
  B3EC: 58              ASLB
  B3ED: 49              ROLA
  B3EE: 30 1F           LEAX   -1,X
  B3F0: 26 FA           BNE    $B3EC
  B3F2: 34 04           PSHS   B
  B3F4: E6 9F EE 1A     LDB    [$EE1A]
  B3F8: EA E0           ORB    ,S+
  B3FA: E7 9F EE 1A     STB    [$EE1A]
  B3FE: BD 81 5A        JSR    $815A                ; -> enable_irq
  B401: CC 00 01        LDD    #$0001
  B404: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B407: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B40A: A4 E4           ANDA   ,S
  B40C: E4 61           ANDB   1,S
  B40E: CE 00 00        LDU    #$0000
  B411: AE 69           LDX    9,S
  B413: ED 0B           STD    11,X
  B415: EF 09           STU    9,X
  B417: AE 69           LDX    9,S
  B419: EC 0B           LDD    11,X
  B41B: EE 09           LDU    9,X
  B41D: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B420: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B424: 27 38           BEQ    $B45E
  B426: CC 00 00        LDD    #$0000
  B429: CE 00 00        LDU    #$0000
  B42C: AE 69           LDX    9,S
  B42E: ED 03           STD    3,X
  B430: EF 01           STU    1,X
  B432: CC 00 00        LDD    #$0000
  B435: CE 00 00        LDU    #$0000
  B438: AE 69           LDX    9,S
  B43A: ED 07           STD    7,X
  B43C: EF 05           STU    5,X
  B43E: C6 36           LDB    #$36
  B440: E7 F8 09        STB    [9,S]
  B443: 30 66           LEAX   6,S
  B445: 32 7D           LEAS   -3,S
  B447: 33 E4           LEAU   ,S
  B449: EC 81           LDD    ,X++
  B44B: ED C1           STD    ,U++
  B44D: E6 80           LDB    ,X+
  B44F: E7 C0           STB    ,U+
  B451: 30 5D           LEAX   -3,U
  B453: 17 05 D4        LBSR   $BA2A                ; -> b1_sub_BA2A
  B456: 32 63           LEAS   3,S
  B458: CC 00 01        LDD    #$0001
  B45B: 32 6B           LEAS   11,S
  B45D: 39              RTS
  B45E: CC 00 01        LDD    #$0001
  B461: ED 64           STD    4,S
  B463: 16 01 FA        LBRA   $B660
  B466: 5F              CLRB
  B467: 4F              CLRA
  B468: 34 06           PSHS   A,B
  B46A: EC 6F           LDD    15,S
  B46C: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B46F: 32 62           LEAS   2,S
  B471: CC 00 3E        LDD    #$003E
  B474: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B477: CC 00 01        LDD    #$0001
  B47A: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B47D: EC 64           LDD    4,S
  B47F: 10 A3 62        CMPD   2,S
  B482: 10 27 00 B0     LBEQ   $B536
  B486: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B489: A4 E4           ANDA   ,S
  B48B: E4 61           ANDB   1,S
  B48D: CE 00 00        LDU    #$0000
  B490: AE 69           LDX    9,S
  B492: ED 0B           STD    11,X
  B494: EF 09           STU    9,X
  B496: AE 69           LDX    9,S
  B498: EC 0B           LDD    11,X
  B49A: EE 09           LDU    9,X
  B49C: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B49F: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B4A3: 27 38           BEQ    $B4DD
  B4A5: CC 00 00        LDD    #$0000
  B4A8: CE 00 00        LDU    #$0000
  B4AB: AE 69           LDX    9,S
  B4AD: ED 03           STD    3,X
  B4AF: EF 01           STU    1,X
  B4B1: CC 00 00        LDD    #$0000
  B4B4: CE 00 00        LDU    #$0000
  B4B7: AE 69           LDX    9,S
  B4B9: ED 07           STD    7,X
  B4BB: EF 05           STU    5,X
  B4BD: C6 37           LDB    #$37
  B4BF: E7 F8 09        STB    [9,S]
  B4C2: 30 66           LEAX   6,S
  B4C4: 32 7D           LEAS   -3,S
  B4C6: 33 E4           LEAU   ,S
  B4C8: EC 81           LDD    ,X++
  B4CA: ED C1           STD    ,U++
  B4CC: E6 80           LDB    ,X+
  B4CE: E7 C0           STB    ,U+
  B4D0: 30 5D           LEAX   -3,U
  B4D2: 17 05 55        LBSR   $BA2A                ; -> b1_sub_BA2A
  B4D5: 32 63           LEAS   3,S
  B4D7: CC 00 01        LDD    #$0001
  B4DA: 32 6B           LEAS   11,S
  B4DC: 39              RTS
  B4DD: F6 46 2D        LDB    $462D
  B4E0: 4F              CLRA
  B4E1: CE 00 00        LDU    #$0000
  B4E4: AE 69           LDX    9,S
  B4E6: ED 0B           STD    11,X
  B4E8: EF 09           STU    9,X
  B4EA: AE 69           LDX    9,S
  B4EC: EC 0B           LDD    11,X
  B4EE: EE 09           LDU    9,X
  B4F0: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B4F3: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B4F7: 10 27 00 E9     LBEQ   $B5E4
  B4FB: CC 00 00        LDD    #$0000
  B4FE: CE 00 00        LDU    #$0000
  B501: AE 69           LDX    9,S
  B503: ED 03           STD    3,X
  B505: EF 01           STU    1,X
  B507: CC 00 00        LDD    #$0000
  B50A: CE 00 00        LDU    #$0000
  B50D: AE 69           LDX    9,S
  B50F: ED 07           STD    7,X
  B511: EF 05           STU    5,X
  B513: C6 38           LDB    #$38
  B515: E7 F8 09        STB    [9,S]
  B518: 30 66           LEAX   6,S
  B51A: 32 7D           LEAS   -3,S
  B51C: 33 E4           LEAU   ,S
  B51E: EC 81           LDD    ,X++
  B520: ED C1           STD    ,U++
  B522: E6 80           LDB    ,X+
  B524: E7 C0           STB    ,U+
  B526: 30 5D           LEAX   -3,U
  B528: 17 04 FF        LBSR   $BA2A                ; -> b1_sub_BA2A
  B52B: 32 63           LEAS   3,S
  B52D: CC 00 01        LDD    #$0001
  B530: 32 6B           LEAS   11,S
  B532: 39              RTS
  B533: 16 00 AE        LBRA   $B5E4
  B536: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B539: A4 E4           ANDA   ,S
  B53B: E4 61           ANDB   1,S
  B53D: CE 00 00        LDU    #$0000
  B540: AE 69           LDX    9,S
  B542: ED 0B           STD    11,X
  B544: EF 09           STU    9,X
  B546: EC E4           LDD    ,S
  B548: CE 00 00        LDU    #$0000
  B54B: 34 06           PSHS   A,B
  B54D: 34 40           PSHS   U
  B54F: AE 6D           LDX    13,S
  B551: EC 0B           LDD    11,X
  B553: EE 09           LDU    9,X
  B555: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  B558: 27 36           BEQ    $B590
  B55A: EC E4           LDD    ,S
  B55C: CE 00 00        LDU    #$0000
  B55F: AE 69           LDX    9,S
  B561: ED 03           STD    3,X
  B563: EF 01           STU    1,X
  B565: EC E4           LDD    ,S
  B567: CE 00 00        LDU    #$0000
  B56A: AE 69           LDX    9,S
  B56C: ED 07           STD    7,X
  B56E: EF 05           STU    5,X
  B570: C6 37           LDB    #$37
  B572: E7 F8 09        STB    [9,S]
  B575: 30 66           LEAX   6,S
  B577: 32 7D           LEAS   -3,S
  B579: 33 E4           LEAU   ,S
  B57B: EC 81           LDD    ,X++
  B57D: ED C1           STD    ,U++
  B57F: E6 80           LDB    ,X+
  B581: E7 C0           STB    ,U+
  B583: 30 5D           LEAX   -3,U
  B585: 17 04 A2        LBSR   $BA2A                ; -> b1_sub_BA2A
  B588: 32 63           LEAS   3,S
  B58A: CC 00 01        LDD    #$0001
  B58D: 32 6B           LEAS   11,S
  B58F: 39              RTS
  B590: F6 46 2D        LDB    $462D
  B593: 4F              CLRA
  B594: CE 00 00        LDU    #$0000
  B597: AE 69           LDX    9,S
  B599: ED 0B           STD    11,X
  B59B: EF 09           STU    9,X
  B59D: AE 69           LDX    9,S
  B59F: EC 0B           LDD    11,X
  B5A1: EE 09           LDU    9,X
  B5A3: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B5A6: 00 00 00 01     FCB    $00,$00,$00,$01      ; inline literal: float=1.4013e-45 (0x00000001)
  B5AA: 27 38           BEQ    $B5E4
  B5AC: CC 00 01        LDD    #$0001
  B5AF: CE 00 00        LDU    #$0000
  B5B2: AE 69           LDX    9,S
  B5B4: ED 03           STD    3,X
  B5B6: EF 01           STU    1,X
  B5B8: CC 00 01        LDD    #$0001
  B5BB: CE 00 00        LDU    #$0000
  B5BE: AE 69           LDX    9,S
  B5C0: ED 07           STD    7,X
  B5C2: EF 05           STU    5,X
  B5C4: C6 38           LDB    #$38
  B5C6: E7 F8 09        STB    [9,S]
  B5C9: 30 66           LEAX   6,S
  B5CB: 32 7D           LEAS   -3,S
  B5CD: 33 E4           LEAU   ,S
  B5CF: EC 81           LDD    ,X++
  B5D1: ED C1           STD    ,U++
  B5D3: E6 80           LDB    ,X+
  B5D5: E7 C0           STB    ,U+
  B5D7: 30 5D           LEAX   -3,U
  B5D9: 17 04 4E        LBSR   $BA2A                ; -> b1_sub_BA2A
  B5DC: 32 63           LEAS   3,S
  B5DE: CC 00 01        LDD    #$0001
  B5E1: 32 6B           LEAS   11,S
  B5E3: 39              RTS
  B5E4: CC 3F FF        LDD    #$3FFF
  B5E7: 34 06           PSHS   A,B
  B5E9: EC 6F           LDD    15,S
  B5EB: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B5EE: 32 62           LEAS   2,S
  B5F0: CC 00 3E        LDD    #$003E
  B5F3: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B5F6: CC 00 01        LDD    #$0001
  B5F9: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B5FC: EC 64           LDD    4,S
  B5FE: 10 A3 62        CMPD   2,S
  B601: 27 57           BEQ    $B65A
  B603: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B606: A4 E4           ANDA   ,S
  B608: E4 61           ANDB   1,S
  B60A: CE 00 00        LDU    #$0000
  B60D: AE 69           LDX    9,S
  B60F: ED 0B           STD    11,X
  B611: EF 09           STU    9,X
  B613: AE 69           LDX    9,S
  B615: EC 0B           LDD    11,X
  B617: EE 09           LDU    9,X
  B619: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B61C: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B620: 27 38           BEQ    $B65A
  B622: CC 00 00        LDD    #$0000
  B625: CE 00 00        LDU    #$0000
  B628: AE 69           LDX    9,S
  B62A: ED 03           STD    3,X
  B62C: EF 01           STU    1,X
  B62E: CC 00 00        LDD    #$0000
  B631: CE 00 00        LDU    #$0000
  B634: AE 69           LDX    9,S
  B636: ED 07           STD    7,X
  B638: EF 05           STU    5,X
  B63A: C6 39           LDB    #$39
  B63C: E7 F8 09        STB    [9,S]
  B63F: 30 66           LEAX   6,S
  B641: 32 7D           LEAS   -3,S
  B643: 33 E4           LEAU   ,S
  B645: EC 81           LDD    ,X++
  B647: ED C1           STD    ,U++
  B649: E6 80           LDB    ,X+
  B64B: E7 C0           STB    ,U+
  B64D: 30 5D           LEAX   -3,U
  B64F: 17 03 D8        LBSR   $BA2A                ; -> b1_sub_BA2A
  B652: 32 63           LEAS   3,S
  B654: CC 00 01        LDD    #$0001
  B657: 32 6B           LEAS   11,S
  B659: 39              RTS
  B65A: 6C 65           INC    5,S
  B65C: 26 02           BNE    $B660
  B65E: 6C 64           INC    4,S
  B660: EC 64           LDD    4,S
  B662: 10 A3 62        CMPD   2,S
  B665: 10 23 FD FD     LBLS   $B466
  B669: EC 6D           LDD    13,S
  B66B: 58              ASLB
  B66C: 49              ROLA
  B66D: 58              ASLB
  B66E: 49              ROLA
  B66F: 34 06           PSHS   A,B
  B671: CC 00 08        LDD    #$0008
  B674: AE E1           LDX    ,S++
  B676: 27 06           BEQ    $B67E
  B678: 58              ASLB
  B679: 49              ROLA
  B67A: 30 1F           LEAX   -1,X
  B67C: 26 FA           BNE    $B678
  B67E: 34 06           PSHS   A,B
  B680: EC 6F           LDD    15,S
  B682: 58              ASLB
  B683: 49              ROLA
  B684: 58              ASLB
  B685: 49              ROLA
  B686: 34 06           PSHS   A,B
  B688: CC 00 06        LDD    #$0006
  B68B: AE E1           LDX    ,S++
  B68D: 27 06           BEQ    $B695
  B68F: 58              ASLB
  B690: 49              ROLA
  B691: 30 1F           LEAX   -1,X
  B693: 26 FA           BNE    $B68F
  B695: AA E0           ORA    ,S+
  B697: EA E0           ORB    ,S+
  B699: E7 9F EE 2C     STB    [$EE2C]
  B69D: 5F              CLRB
  B69E: 4F              CLRA
  B69F: 34 06           PSHS   A,B
  B6A1: EC 6F           LDD    15,S
  B6A3: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B6A6: 32 62           LEAS   2,S
  B6A8: CC 00 3E        LDD    #$003E
  B6AB: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B6AE: EC 6D           LDD    13,S
  B6B0: 58              ASLB
  B6B1: 49              ROLA
  B6B2: 8E EE 28        LDX    #$EE28
  B6B5: 30 8B           LEAX   D,X
  B6B7: 6F 94           CLR    [,X]
  B6B9: CC 00 01        LDD    #$0001
  B6BC: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B6BF: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B6C2: A4 E4           ANDA   ,S
  B6C4: E4 61           ANDB   1,S
  B6C6: CE 00 00        LDU    #$0000
  B6C9: AE 69           LDX    9,S
  B6CB: ED 0B           STD    11,X
  B6CD: EF 09           STU    9,X
  B6CF: AE 69           LDX    9,S
  B6D1: EC 0B           LDD    11,X
  B6D3: EE 09           LDU    9,X
  B6D5: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B6D8: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B6DC: 27 38           BEQ    $B716
  B6DE: CC 00 00        LDD    #$0000
  B6E1: CE 00 00        LDU    #$0000
  B6E4: AE 69           LDX    9,S
  B6E6: ED 03           STD    3,X
  B6E8: EF 01           STU    1,X
  B6EA: CC 00 00        LDD    #$0000
  B6ED: CE 00 00        LDU    #$0000
  B6F0: AE 69           LDX    9,S
  B6F2: ED 07           STD    7,X
  B6F4: EF 05           STU    5,X
  B6F6: C6 36           LDB    #$36
  B6F8: E7 F8 09        STB    [9,S]
  B6FB: 30 66           LEAX   6,S
  B6FD: 32 7D           LEAS   -3,S
  B6FF: 33 E4           LEAU   ,S
  B701: EC 81           LDD    ,X++
  B703: ED C1           STD    ,U++
  B705: E6 80           LDB    ,X+
  B707: E7 C0           STB    ,U+
  B709: 30 5D           LEAX   -3,U
  B70B: 17 03 1C        LBSR   $BA2A                ; -> b1_sub_BA2A
  B70E: 32 63           LEAS   3,S
  B710: CC 00 01        LDD    #$0001
  B713: 32 6B           LEAS   11,S
  B715: 39              RTS
  B716: CC 00 01        LDD    #$0001
  B719: ED 64           STD    4,S
  B71B: 16 01 4F        LBRA   $B86D
  B71E: CC 3F FF        LDD    #$3FFF
  B721: 34 06           PSHS   A,B
  B723: EC 6F           LDD    15,S
  B725: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B728: 32 62           LEAS   2,S
  B72A: CC 00 3E        LDD    #$003E
  B72D: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B730: CC 00 01        LDD    #$0001
  B733: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B736: EC 64           LDD    4,S
  B738: 10 A3 62        CMPD   2,S
  B73B: 27 5B           BEQ    $B798
  B73D: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B740: A4 E4           ANDA   ,S
  B742: E4 61           ANDB   1,S
  B744: CE 00 00        LDU    #$0000
  B747: AE 69           LDX    9,S
  B749: ED 0B           STD    11,X
  B74B: EF 09           STU    9,X
  B74D: AE 69           LDX    9,S
  B74F: EC 0B           LDD    11,X
  B751: EE 09           LDU    9,X
  B753: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B756: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B75A: 10 27 00 94     LBEQ   $B7F2
  B75E: CC 00 00        LDD    #$0000
  B761: CE 00 00        LDU    #$0000
  B764: AE 69           LDX    9,S
  B766: ED 03           STD    3,X
  B768: EF 01           STU    1,X
  B76A: CC 00 00        LDD    #$0000
  B76D: CE 00 00        LDU    #$0000
  B770: AE 69           LDX    9,S
  B772: ED 07           STD    7,X
  B774: EF 05           STU    5,X
  B776: C6 37           LDB    #$37
  B778: E7 F8 09        STB    [9,S]
  B77B: 30 66           LEAX   6,S
  B77D: 32 7D           LEAS   -3,S
  B77F: 33 E4           LEAU   ,S
  B781: EC 81           LDD    ,X++
  B783: ED C1           STD    ,U++
  B785: E6 80           LDB    ,X+
  B787: E7 C0           STB    ,U+
  B789: 30 5D           LEAX   -3,U
  B78B: 17 02 9C        LBSR   $BA2A                ; -> b1_sub_BA2A
  B78E: 32 63           LEAS   3,S
  B790: CC 00 01        LDD    #$0001
  B793: 32 6B           LEAS   11,S
  B795: 39              RTS
  B796: 20 5A           BRA    $B7F2
  B798: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B79B: A4 E4           ANDA   ,S
  B79D: E4 61           ANDB   1,S
  B79F: CE 00 00        LDU    #$0000
  B7A2: AE 69           LDX    9,S
  B7A4: ED 0B           STD    11,X
  B7A6: EF 09           STU    9,X
  B7A8: EC E4           LDD    ,S
  B7AA: CE 00 00        LDU    #$0000
  B7AD: 34 06           PSHS   A,B
  B7AF: 34 40           PSHS   U
  B7B1: AE 6D           LDX    13,S
  B7B3: EC 0B           LDD    11,X
  B7B5: EE 09           LDU    9,X
  B7B7: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  B7BA: 27 36           BEQ    $B7F2
  B7BC: EC E4           LDD    ,S
  B7BE: CE 00 00        LDU    #$0000
  B7C1: AE 69           LDX    9,S
  B7C3: ED 03           STD    3,X
  B7C5: EF 01           STU    1,X
  B7C7: EC E4           LDD    ,S
  B7C9: CE 00 00        LDU    #$0000
  B7CC: AE 69           LDX    9,S
  B7CE: ED 07           STD    7,X
  B7D0: EF 05           STU    5,X
  B7D2: C6 37           LDB    #$37
  B7D4: E7 F8 09        STB    [9,S]
  B7D7: 30 66           LEAX   6,S
  B7D9: 32 7D           LEAS   -3,S
  B7DB: 33 E4           LEAU   ,S
  B7DD: EC 81           LDD    ,X++
  B7DF: ED C1           STD    ,U++
  B7E1: E6 80           LDB    ,X+
  B7E3: E7 C0           STB    ,U+
  B7E5: 30 5D           LEAX   -3,U
  B7E7: 17 02 40        LBSR   $BA2A                ; -> b1_sub_BA2A
  B7EA: 32 63           LEAS   3,S
  B7EC: CC 00 01        LDD    #$0001
  B7EF: 32 6B           LEAS   11,S
  B7F1: 39              RTS
  B7F2: 5F              CLRB
  B7F3: 4F              CLRA
  B7F4: 34 06           PSHS   A,B
  B7F6: EC 6F           LDD    15,S
  B7F8: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B7FB: 32 62           LEAS   2,S
  B7FD: CC 00 3E        LDD    #$003E
  B800: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B803: CC 00 01        LDD    #$0001
  B806: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B809: EC 64           LDD    4,S
  B80B: 10 A3 62        CMPD   2,S
  B80E: 27 57           BEQ    $B867
  B810: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B813: A4 E4           ANDA   ,S
  B815: E4 61           ANDB   1,S
  B817: CE 00 00        LDU    #$0000
  B81A: AE 69           LDX    9,S
  B81C: ED 0B           STD    11,X
  B81E: EF 09           STU    9,X
  B820: AE 69           LDX    9,S
  B822: EC 0B           LDD    11,X
  B824: EE 09           LDU    9,X
  B826: BD E2 D5        JSR    $E2D5                ; -> crt_b1_E2D5
  B829: 00 00 00 00     FCB    $00,$00,$00,$00      ; inline literal: float=0 (0x00000000)
  B82D: 27 38           BEQ    $B867
  B82F: CC 00 00        LDD    #$0000
  B832: CE 00 00        LDU    #$0000
  B835: AE 69           LDX    9,S
  B837: ED 03           STD    3,X
  B839: EF 01           STU    1,X
  B83B: CC 00 00        LDD    #$0000
  B83E: CE 00 00        LDU    #$0000
  B841: AE 69           LDX    9,S
  B843: ED 07           STD    7,X
  B845: EF 05           STU    5,X
  B847: C6 39           LDB    #$39
  B849: E7 F8 09        STB    [9,S]
  B84C: 30 66           LEAX   6,S
  B84E: 32 7D           LEAS   -3,S
  B850: 33 E4           LEAU   ,S
  B852: EC 81           LDD    ,X++
  B854: ED C1           STD    ,U++
  B856: E6 80           LDB    ,X+
  B858: E7 C0           STB    ,U+
  B85A: 30 5D           LEAX   -3,U
  B85C: 17 01 CB        LBSR   $BA2A                ; -> b1_sub_BA2A
  B85F: 32 63           LEAS   3,S
  B861: CC 00 01        LDD    #$0001
  B864: 32 6B           LEAS   11,S
  B866: 39              RTS
  B867: 6C 65           INC    5,S
  B869: 26 02           BNE    $B86D
  B86B: 6C 64           INC    4,S
  B86D: EC 64           LDD    4,S
  B86F: 10 A3 62        CMPD   2,S
  B872: 10 23 FE A8     LBLS   $B71E
  B876: 6C 63           INC    3,S
  B878: 26 02           BNE    $B87C
  B87A: 6C 62           INC    2,S
  B87C: EC 62           LDD    2,S
  B87E: 10 83 00 10     CMPD   #$0010
  B882: 10 25 FB 0B     LBCS   $B391
  B886: EC 6D           LDD    13,S
  B888: 58              ASLB
  B889: 49              ROLA
  B88A: BE EE 30        LDX    $EE30
  B88D: EC 8B           LDD    D,X
  B88F: ED 62           STD    2,S
  B891: CC 00 0A        LDD    #$000A
  B894: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B897: EC 6D           LDD    13,S
  B899: 58              ASLB
  B89A: 49              ROLA
  B89B: BE EE 30        LDX    $EE30
  B89E: EC 8B           LDD    D,X
  B8A0: CE 00 00        LDU    #$0000
  B8A3: AE 69           LDX    9,S
  B8A5: ED 0B           STD    11,X
  B8A7: EF 09           STU    9,X
  B8A9: EC 62           LDD    2,S
  B8AB: CE 00 00        LDU    #$0000
  B8AE: AE 69           LDX    9,S
  B8B0: ED 03           STD    3,X
  B8B2: EF 01           STU    1,X
  B8B4: EC 62           LDD    2,S
  B8B6: CE 00 00        LDU    #$0000
  B8B9: AE 69           LDX    9,S
  B8BB: ED 07           STD    7,X
  B8BD: EF 05           STU    5,X
  B8BF: EC 62           LDD    2,S
  B8C1: CE 00 00        LDU    #$0000
  B8C4: 34 06           PSHS   A,B
  B8C6: 34 40           PSHS   U
  B8C8: AE 6D           LDX    13,S
  B8CA: EC 0B           LDD    11,X
  B8CC: EE 09           LDU    9,X
  B8CE: BD E2 CB        JSR    $E2CB                ; -> crt_b1_E2CB
  B8D1: 27 20           BEQ    $B8F3
  B8D3: C6 43           LDB    #$43
  B8D5: E7 F8 09        STB    [9,S]
  B8D8: 30 66           LEAX   6,S
  B8DA: 32 7D           LEAS   -3,S
  B8DC: 33 E4           LEAU   ,S
  B8DE: EC 81           LDD    ,X++
  B8E0: ED C1           STD    ,U++
  B8E2: E6 80           LDB    ,X+
  B8E4: E7 C0           STB    ,U+
  B8E6: 30 5D           LEAX   -3,U
  B8E8: 17 01 3F        LBSR   $BA2A                ; -> b1_sub_BA2A
  B8EB: 32 63           LEAS   3,S
  B8ED: CC 00 01        LDD    #$0001
  B8F0: 32 6B           LEAS   11,S
  B8F2: 39              RTS
  B8F3: 30 66           LEAX   6,S
  B8F5: 32 7D           LEAS   -3,S
  B8F7: 33 E4           LEAU   ,S
  B8F9: EC 81           LDD    ,X++
  B8FB: ED C1           STD    ,U++
  B8FD: E6 80           LDB    ,X+
  B8FF: E7 C0           STB    ,U+
  B901: 30 5D           LEAX   -3,U
  B903: 17 01 24        LBSR   $BA2A                ; -> b1_sub_BA2A
  B906: 32 63           LEAS   3,S
  B908: 5F              CLRB
  B909: 4F              CLRA
  B90A: 32 6B           LEAS   11,S
  B90C: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_B90D @ $B90D: Bank 1 subroutine @ $B90D
; -------------------------------------------------------------------------
b1_sub_B90D:
  B90D: 34 06           PSHS   A,B
  B90F: 32 7A           LEAS   -6,S
  B911: E6 9F EE 1A     LDB    [$EE1A]
  B915: C4 FD           ANDB   #$FD
  B917: E7 9F EE 1A     STB    [$EE1A]
  B91B: C4 E7           ANDB   #$E7
  B91D: E7 9F EE 1A     STB    [$EE1A]
  B921: CC 00 07        LDD    #$0007
  B924: 34 06           PSHS   A,B
  B926: EC 6C           LDD    12,S
  B928: BD 89 61        JSR    $8961                ; -> far_set_input_mux
  B92B: 32 62           LEAS   2,S
  B92D: EC 6A           LDD    10,S
  B92F: 58              ASLB
  B930: 49              ROLA
  B931: 8E EE 28        LDX    #$EE28
  B934: 30 8B           LEAX   D,X
  B936: 6F 94           CLR    [,X]
  B938: EC 6A           LDD    10,S
  B93A: 58              ASLB
  B93B: 49              ROLA
  B93C: BE EE 30        LDX    $EE30
  B93F: EC 8B           LDD    D,X
  B941: ED E4           STD    ,S
  B943: 10 83 00 00     CMPD   #$0000
  B947: 27 2E           BEQ    $B977
  B949: CC 00 00        LDD    #$0000
  B94C: CE 00 00        LDU    #$0000
  B94F: AE 66           LDX    6,S
  B951: ED 03           STD    3,X
  B953: EF 01           STU    1,X
  B955: CC 00 00        LDD    #$0000
  B958: CE 00 00        LDU    #$0000
  B95B: AE 66           LDX    6,S
  B95D: ED 07           STD    7,X
  B95F: EF 05           STU    5,X
  B961: EC E4           LDD    ,S
  B963: CE 00 00        LDU    #$0000
  B966: AE 66           LDX    6,S
  B968: ED 0B           STD    11,X
  B96A: EF 09           STU    9,X
  B96C: C6 41           LDB    #$41
  B96E: E7 F8 06        STB    [6,S]
  B971: CC 00 01        LDD    #$0001
  B974: 32 68           LEAS   8,S
  B976: 39              RTS
  B977: CC 00 01        LDD    #$0001
  B97A: ED 64           STD    4,S
  B97C: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B97F: 5F              CLRB
  B980: 4F              CLRA
  B981: ED 62           STD    2,S
  B983: 20 4D           BRA    $B9D2
  B985: EC 6A           LDD    10,S
  B987: 58              ASLB
  B988: 49              ROLA
  B989: BE EE 30        LDX    $EE30
  B98C: EC 8B           LDD    D,X
  B98E: ED E4           STD    ,S
  B990: EC 64           LDD    4,S
  B992: CE 00 00        LDU    #$0000
  B995: AE 66           LDX    6,S
  B997: ED 03           STD    3,X
  B999: EF 01           STU    1,X
  B99B: EC 64           LDD    4,S
  B99D: CE 00 00        LDU    #$0000
  B9A0: AE 66           LDX    6,S
  B9A2: ED 07           STD    7,X
  B9A4: EF 05           STU    5,X
  B9A6: EC E4           LDD    ,S
  B9A8: CE 00 00        LDU    #$0000
  B9AB: AE 66           LDX    6,S
  B9AD: ED 0B           STD    11,X
  B9AF: EF 09           STU    9,X
  B9B1: EC 64           LDD    4,S
  B9B3: 10 A3 E4        CMPD   ,S
  B9B6: 27 0B           BEQ    $B9C3
  B9B8: C6 42           LDB    #$42
  B9BA: E7 F8 06        STB    [6,S]
  B9BD: CC 00 01        LDD    #$0001
  B9C0: 32 68           LEAS   8,S
  B9C2: 39              RTS
  B9C3: EC 64           LDD    4,S
  B9C5: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B9C8: 68 65           ASL    5,S
  B9CA: 69 64           ROL    4,S
  B9CC: 6C 63           INC    3,S
  B9CE: 26 02           BNE    $B9D2
  B9D0: 6C 62           INC    2,S
  B9D2: EC 62           LDD    2,S
  B9D4: 10 83 00 10     CMPD   #$0010
  B9D8: 25 AB           BCS    $B985
  B9DA: 5F              CLRB
  B9DB: 4F              CLRA
  B9DC: 32 68           LEAS   8,S
  B9DE: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_B9DF @ $B9DF: Bank 1 subroutine @ $B9DF
; -------------------------------------------------------------------------
b1_sub_B9DF:
  B9DF: 34 04           PSHS   B
  B9E1: EC 63           LDD    3,S
  B9E3: 34 06           PSHS   A,B
  B9E5: E6 62           LDB    2,S
  B9E7: 4F              CLRA
  B9E8: BD 8B 04        JSR    $8B04                ; -> b1_sub_8B04
  B9EB: 32 62           LEAS   2,S
  B9ED: CC 00 3E        LDD    #$003E
  B9F0: BD A4 B5        JSR    $A4B5                ; -> b1_sub_A4B5
  B9F3: CC 00 01        LDD    #$0001
  B9F6: BD 8B 3E        JSR    $8B3E                ; -> b1_sub_8B3E
  B9F9: BD 89 38        JSR    $8938                ; -> far_read_acq_status
  B9FC: 34 06           PSHS   A,B
  B9FE: E6 62           LDB    2,S
  BA00: 86 02           LDA    #$02
  BA02: 3D              MUL
  BA03: 34 06           PSHS   A,B
  BA05: CC 00 01        LDD    #$0001
  BA08: AE E1           LDX    ,S++
  BA0A: 27 06           BEQ    $BA12
  BA0C: 58              ASLB
  BA0D: 49              ROLA
  BA0E: 30 1F           LEAX   -1,X
  BA10: 26 FA           BNE    $BA0C
  BA12: A4 E0           ANDA   ,S+
  BA14: E4 E0           ANDB   ,S+
  BA16: 4F              CLRA
  BA17: 32 61           LEAS   1,S
  BA19: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BA1A @ $BA1A: Bank 1 subroutine @ $BA1A
; -------------------------------------------------------------------------
b1_sub_BA1A:
  BA1A: C6 01           LDB    #$01
  BA1C: F7 46 2D        STB    $462D
  BA1F: E6 9F EE 1A     LDB    [$EE1A]
  BA23: C4 E7           ANDB   #$E7
  BA25: E7 9F EE 1A     STB    [$EE1A]
  BA29: 39              RTS

; -------------------------------------------------------------------------
; b1_sub_BA2A @ $BA2A: Bank 1 subroutine @ $BA2A
; -------------------------------------------------------------------------
b1_sub_BA2A:
  BA2A: BD 81 60        JSR    $8160                ; -> disable_irq
  BA2D: EC 62           LDD    2,S
  BA2F: FD 3F D2        STD    $3FD2
  BA32: E6 64           LDB    4,S
  BA34: F7 3F D4        STB    $3FD4
  BA37: E6 9F EE 1A     LDB    [$EE1A]
  BA3B: C4 E7           ANDB   #$E7
  BA3D: E7 9F EE 1A     STB    [$EE1A]
  BA41: BD 81 5A        JSR    $815A                ; -> enable_irq
  BA44: 39              RTS
