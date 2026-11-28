; =============================================================================
; Tektronix 11801 Acquisition MPU (ACQM, Board A25) — Bank 0 Disassembly (Part 1)
; File: bank0_drivers_isr_ipc.asm
; Scope: Bank 0 $83C5..$AFA4 (file 0x03C5..0x2FA4, 11,232 bytes)
;        ISRs, Acquisition Core, Far-Call Stubs, FPGA Bitstream Loader,
;        IPC Table Init, Executive IPC RX/TX, All 36 Bank 0 IPC Command Handlers,
;        and All Low-Level MMIO Hardware Drivers.
; =============================================================================

; @BANK 0

; -------------------------------------------------------------------------
; calc_ch_buf_offset @ $83C5: Compute channel waveform buffer offset
; -------------------------------------------------------------------------
calc_ch_buf_offset:
  83C5: 34 06           PSHS   A,B
  83C7: 32 7E           LEAS   -2,S
  83C9: EC 68           LDD    8,S
  83CB: 58              ASLB
  83CC: 49              ROLA
  83CD: E3 62           ADDD   2,S
  83CF: ED E4           STD    ,S
  83D1: AE 62           LDX    2,S
  83D3: EC 66           LDD    6,S
  83D5: ED 81           STD    ,X++
  83D7: ED 81           STD    ,X++
  83D9: ED 81           STD    ,X++
  83DB: ED 81           STD    ,X++
  83DD: AC E4           CMPX   ,S
  83DF: 25 F4           BCS    $83D5
  83E1: 32 64           LEAS   4,S
  83E3: 39              RTS

; -------------------------------------------------------------------------
; get_ch_acq_flag @ $83E4: Return channel acquisition active flag
; -------------------------------------------------------------------------
get_ch_acq_flag:
  83E4: 1F 01           TFR    D,X
  83E6: C6 01           LDB    #$01
  83E8: E7 9F F3 44     STB    [$F344]
  83EC: 30 1F           LEAX   -1,X
  83EE: 26 F8           BNE    $83E8
  83F0: 39              RTS

; -------------------------------------------------------------------------
; firq_handler @ $83F1: FIRQ C handler: periodic timer, head sense debounce, diag ADC monitor, status flush
; -------------------------------------------------------------------------
firq_handler:
  83F1: 17 02 06        LBSR   $85FA                ; -> firq_periodic_tick
  83F4: BD 99 91        JSR    $9991                ; -> diag_adc_monitor
  83F7: BD AA B4        JSR    $AAB4                ; -> debounce_head_sense
  83FA: 10 83 00 00     CMPD   #$0000
  83FE: 27 1F           BEQ    $841F
  8400: FC 40 DC        LDD    $40DC                ; PENDING_STATUS_WORD
  8403: 8A 00           ORA    #$00
  8405: CA 20           ORB    #$20
  8407: FD 40 DC        STD    $40DC                ; PENDING_STATUS_WORD
  840A: FC 3D 75        LDD    $3D75                ; EXEC_INT_ENABLE_MASK
  840D: 84 00           ANDA   #$00
  840F: C4 02           ANDB   #$02
  8411: 10 83 00 00     CMPD   #$0000
  8415: 27 08           BEQ    $841F
  8417: F6 2B A7        LDB    $2BA7                ; MAILBOX.exec_irq_pending
  841A: CA 01           ORB    #$01
  841C: F7 2B A7        STB    $2BA7                ; MAILBOX.exec_irq_pending
  841F: BD 97 B8        JSR    $97B8                ; -> service_deferred_tasks
  8422: BD 9A C1        JSR    $9AC1                ; -> ipc_flush_status
  8425: 39              RTS

; -------------------------------------------------------------------------
; irq_handler @ $8426: IRQ C handler: Ch A/B acq done, timer tick, incoming Exec IPC RX ($2BA4)
; -------------------------------------------------------------------------
irq_handler:
  8426: 32 7E           LEAS   -2,S
  8428: BD AB 58        JSR    $AB58                ; -> read_acq_status
  842B: E7 E4           STB    ,S
  842D: C4 20           ANDB   #$20
  842F: 5D              TSTB
  8430: 27 75           BEQ    $84A7
  8432: E6 9F F3 38     LDB    [$F338]
  8436: C4 08           ANDB   #$08
  8438: 5D              TSTB
  8439: 27 6C           BEQ    $84A7
  843B: 5F              CLRB
  843C: 4F              CLRA
  843D: 34 06           PSHS   A,B
  843F: CC 00 20        LDD    #$0020
  8442: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8445: 32 62           LEAS   2,S
  8447: 5F              CLRB
  8448: 4F              CLRA
  8449: 34 06           PSHS   A,B
  844B: CC 00 02        LDD    #$0002
  844E: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8451: 32 62           LEAS   2,S
  8453: E6 9F F3 38     LDB    [$F338]
  8457: C4 F7           ANDB   #$F7
  8459: E7 9F F3 38     STB    [$F338]
  845D: 5F              CLRB
  845E: 4F              CLRA
  845F: BD AA FE        JSR    $AAFE                ; -> read_wfm_dot_count
  8462: BD 81 73        JSR    $8173                ; -> swap_bytes
  8465: FD 2A 62        STD    $2A62                ; ACQM_MAILBOX.cha_wfm_count_le
  8468: C6 01           LDB    #$01
  846A: E7 9F F3 46     STB    [$F346]
  846E: F6 41 D4        LDB    $41D4                ; ACQ_DONE_FLAGS
  8471: CA 01           ORB    #$01
  8473: F7 41 D4        STB    $41D4                ; ACQ_DONE_FLAGS
  8476: F6 40 BF        LDB    $40BF                ; INTERLEAVE_MODE
  8479: C1 80           CMPB   #$80
  847B: 26 2A           BNE    $84A7
  847D: 5F              CLRB
  847E: 4F              CLRA
  847F: 34 06           PSHS   A,B
  8481: CC 00 10        LDD    #$0010
  8484: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8487: 32 62           LEAS   2,S
  8489: 5F              CLRB
  848A: 4F              CLRA
  848B: 34 06           PSHS   A,B
  848D: CC 00 01        LDD    #$0001
  8490: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8493: 32 62           LEAS   2,S
  8495: CC 00 01        LDD    #$0001
  8498: BD AA FE        JSR    $AAFE                ; -> read_wfm_dot_count
  849B: BD 81 73        JSR    $8173                ; -> swap_bytes
  849E: FD 2A 64        STD    $2A64                ; ACQM_MAILBOX.chb_wfm_count_le
  84A1: C6 01           LDB    #$01
  84A3: E7 9F F3 48     STB    [$F348]
  84A7: E6 E4           LDB    ,S
  84A9: C4 10           ANDB   #$10
  84AB: 5D              TSTB
  84AC: 27 75           BEQ    $8523
  84AE: E6 9F F3 38     LDB    [$F338]
  84B2: C4 10           ANDB   #$10
  84B4: 5D              TSTB
  84B5: 27 6C           BEQ    $8523
  84B7: 5F              CLRB
  84B8: 4F              CLRA
  84B9: 34 06           PSHS   A,B
  84BB: CC 00 10        LDD    #$0010
  84BE: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  84C1: 32 62           LEAS   2,S
  84C3: 5F              CLRB
  84C4: 4F              CLRA
  84C5: 34 06           PSHS   A,B
  84C7: CC 00 01        LDD    #$0001
  84CA: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  84CD: 32 62           LEAS   2,S
  84CF: E6 9F F3 38     LDB    [$F338]
  84D3: C4 EF           ANDB   #$EF
  84D5: E7 9F F3 38     STB    [$F338]
  84D9: CC 00 01        LDD    #$0001
  84DC: BD AA FE        JSR    $AAFE                ; -> read_wfm_dot_count
  84DF: BD 81 73        JSR    $8173                ; -> swap_bytes
  84E2: FD 2A 64        STD    $2A64                ; ACQM_MAILBOX.chb_wfm_count_le
  84E5: C6 01           LDB    #$01
  84E7: E7 9F F3 48     STB    [$F348]
  84EB: F6 41 D4        LDB    $41D4                ; ACQ_DONE_FLAGS
  84EE: CA 02           ORB    #$02
  84F0: F7 41 D4        STB    $41D4                ; ACQ_DONE_FLAGS
  84F3: F6 40 BF        LDB    $40BF                ; INTERLEAVE_MODE
  84F6: C1 40           CMPB   #$40
  84F8: 26 29           BNE    $8523
  84FA: 5F              CLRB
  84FB: 4F              CLRA
  84FC: 34 06           PSHS   A,B
  84FE: CC 00 20        LDD    #$0020
  8501: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8504: 32 62           LEAS   2,S
  8506: 5F              CLRB
  8507: 4F              CLRA
  8508: 34 06           PSHS   A,B
  850A: CC 00 02        LDD    #$0002
  850D: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8510: 32 62           LEAS   2,S
  8512: 5F              CLRB
  8513: 4F              CLRA
  8514: BD AA FE        JSR    $AAFE                ; -> read_wfm_dot_count
  8517: BD 81 73        JSR    $8173                ; -> swap_bytes
  851A: FD 2A 62        STD    $2A62                ; ACQM_MAILBOX.cha_wfm_count_le
  851D: C6 01           LDB    #$01
  851F: E7 9F F3 46     STB    [$F346]
  8523: E6 E4           LDB    ,S
  8525: C4 40           ANDB   #$40
  8527: 5D              TSTB
  8528: 27 29           BEQ    $8553
  852A: 7C 41 D1        INC    $41D1
  852D: 26 03           BNE    $8532
  852F: 7C 41 D0        INC    $41D0                ; TIMER_TICK_COUNT
  8532: F6 2B A0        LDB    $2BA0
  8535: 27 05           BEQ    $853C
  8537: 8D 6E           BSR    $85A7                ; -> acq_normal_main_loop
  8539: 7F 2B A0        CLR    $2BA0
  853C: F6 2B A4        LDB    $2BA4                ; MAILBOX.rx_cmd_pending
  853F: 27 0F           BEQ    $8550
  8541: BD 9B 01        JSR    $9B01                ; -> ipc_rx_isr
  8544: F6 2B A0        LDB    $2BA0
  8547: 27 0A           BEQ    $8553
  8549: 8D 5C           BSR    $85A7                ; -> acq_normal_main_loop
  854B: 7F 2B A0        CLR    $2BA0
  854E: 20 03           BRA    $8553
  8550: BD AA AD        JSR    $AAAD                ; -> exec_irq_ack
  8553: C6 40           LDB    #$40
  8555: E7 61           STB    1,S
  8557: E6 9F F3 38     LDB    [$F338]
  855B: C4 08           ANDB   #$08
  855D: 5D              TSTB
  855E: 27 06           BEQ    $8566
  8560: E6 61           LDB    1,S
  8562: CA 20           ORB    #$20
  8564: E7 61           STB    1,S
  8566: E6 9F F3 38     LDB    [$F338]
  856A: C4 10           ANDB   #$10
  856C: 5D              TSTB
  856D: 27 06           BEQ    $8575
  856F: E6 61           LDB    1,S
  8571: CA 10           ORB    #$10
  8573: E7 61           STB    1,S
  8575: E6 61           LDB    1,S
  8577: E4 E4           ANDB   ,S
  8579: C1 00           CMPB   #$00
  857B: 26 02           BNE    $857F
  857D: 8D 27           BSR    $85A6                ; -> empty_rts_stub
  857F: 32 62           LEAS   2,S
  8581: 39              RTS

; -------------------------------------------------------------------------
; nmi_handler @ $8582: NMI C handler: urgent Executive status flush
; -------------------------------------------------------------------------
nmi_handler:
  8582: BE F3 6A        LDX    $F36A
  8585: 6F 04           CLR    4,X
  8587: 5F              CLRB
  8588: E7 9F F3 6A     STB    [$F36A]
  858C: FC 40 DC        LDD    $40DC                ; PENDING_STATUS_WORD
  858F: 8A 00           ORA    #$00
  8591: CA 80           ORB    #$80
  8593: FD 40 DC        STD    $40DC                ; PENDING_STATUS_WORD
  8596: F6 2B A7        LDB    $2BA7                ; MAILBOX.exec_irq_pending
  8599: CA 01           ORB    #$01
  859B: F7 2B A7        STB    $2BA7                ; MAILBOX.exec_irq_pending
  859E: BD 9A C1        JSR    $9AC1                ; -> ipc_flush_status
  85A1: 39              RTS

; -------------------------------------------------------------------------
; swi_handler @ $85A2: SWI C handler -> fatal_blink_leds
; -------------------------------------------------------------------------
swi_handler:
  85A2: BD 96 26        JSR    $9626                ; -> noop_handler
  85A5: 39              RTS

; -------------------------------------------------------------------------
; empty_rts_stub @ $85A6: Null RTS stub
; -------------------------------------------------------------------------
empty_rts_stub:
  85A6: 39              RTS

; -------------------------------------------------------------------------
; acq_normal_main_loop @ $85A7: Bank 0 normal acquisition background loop
; -------------------------------------------------------------------------
acq_normal_main_loop:
  85A7: 32 7F           LEAS   -1,S
  85A9: 6F E4           CLR    ,S
  85AB: 20 28           BRA    $85D5
  85AD: E6 E4           LDB    ,S
  85AF: 4F              CLRA
  85B0: 8E 2A 5C        LDX    #$2A5C               ; ACQM_MAILBOX.ch_state[4]
  85B3: E6 8B           LDB    D,X
  85B5: C1 02           CMPB   #$02
  85B7: 26 1A           BNE    $85D3
  85B9: E6 E4           LDB    ,S
  85BB: 4F              CLRA
  85BC: BD 97 68        JSR    $9768                ; -> check_channel_bounds
  85BF: 58              ASLB
  85C0: 49              ROLA
  85C1: 58              ASLB
  85C2: 49              ROLA
  85C3: 58              ASLB
  85C4: 49              ROLA
  85C5: 58              ASLB
  85C6: 49              ROLA
  85C7: 43              COMA
  85C8: 53              COMB
  85C9: 34 04           PSHS   B
  85CB: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  85CE: E4 E0           ANDB   ,S+
  85D0: F7 3F 80        STB    $3F80                ; LED_SHADOW
  85D3: 6C E4           INC    ,S
  85D5: E6 E4           LDB    ,S
  85D7: C1 03           CMPB   #$03
  85D9: 23 D2           BLS    $85AD
  85DB: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  85DE: E7 9F F3 64     STB    [$F364]
  85E2: C6 32           LDB    #$32
  85E4: F7 42 1D        STB    $421D
  85E7: C6 01           LDB    #$01
  85E9: F7 40 DE        STB    $40DE
  85EC: 5F              CLRB
  85ED: 4F              CLRA
  85EE: BD BF 67        JSR    $BF67                ; -> b0_sub_BF67
  85F1: CC 00 01        LDD    #$0001
  85F4: BD BF 67        JSR    $BF67                ; -> b0_sub_BF67
  85F7: 32 61           LEAS   1,S
  85F9: 39              RTS

; -------------------------------------------------------------------------
; firq_periodic_tick @ $85FA: Periodic FIRQ tick housekeeping
; -------------------------------------------------------------------------
firq_periodic_tick:
  85FA: 32 7F           LEAS   -1,S
  85FC: F6 42 1D        LDB    $421D
  85FF: 27 3F           BEQ    $8640
  8601: 7A 42 1D        DEC    $421D
  8604: F6 42 1D        LDB    $421D
  8607: 26 37           BNE    $8640
  8609: 6F E4           CLR    ,S
  860B: 20 26           BRA    $8633
  860D: E6 E4           LDB    ,S
  860F: 4F              CLRA
  8610: 8E 2A 5C        LDX    #$2A5C               ; ACQM_MAILBOX.ch_state[4]
  8613: E6 8B           LDB    D,X
  8615: C1 02           CMPB   #$02
  8617: 26 18           BNE    $8631
  8619: E6 E4           LDB    ,S
  861B: 4F              CLRA
  861C: BD 97 68        JSR    $9768                ; -> check_channel_bounds
  861F: 58              ASLB
  8620: 49              ROLA
  8621: 58              ASLB
  8622: 49              ROLA
  8623: 58              ASLB
  8624: 49              ROLA
  8625: 58              ASLB
  8626: 49              ROLA
  8627: 34 04           PSHS   B
  8629: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  862C: EA E0           ORB    ,S+
  862E: F7 3F 80        STB    $3F80                ; LED_SHADOW
  8631: 6C E4           INC    ,S
  8633: E6 E4           LDB    ,S
  8635: C1 03           CMPB   #$03
  8637: 23 D4           BLS    $860D
  8639: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  863C: E7 9F F3 64     STB    [$F364]
  8640: 32 61           LEAS   1,S
  8642: 39              RTS

; -------------------------------------------------------------------------
; far_diag_ipc_dispatch @ $8643: Far-call ID 40 -> Bank 1 diag_ipc_dispatch (opcodes 0x26..0x3B)
; -------------------------------------------------------------------------
far_diag_ipc_dispatch:
  8643: 5F              CLRB
  8644: 4F              CLRA
  8645: 34 06           PSHS   A,B
  8647: CC 00 28        LDD    #$0028
  864A: BD 80 A8        JSR    $80A8                ; -> far_call
  864D: 32 62           LEAS   2,S
  864F: 39              RTS

; -------------------------------------------------------------------------
; far_b1_get_diag_status @ $8650: Far-call ID 41 -> Bank 1 0x92C5
; -------------------------------------------------------------------------
far_b1_get_diag_status:
  8650: 5F              CLRB
  8651: 4F              CLRA
  8652: 34 06           PSHS   A,B
  8654: CC 00 29        LDD    #$0029
  8657: BD 80 A8        JSR    $80A8                ; -> far_call
  865A: 32 62           LEAS   2,S
  865C: 39              RTS

; -------------------------------------------------------------------------
; far_b1_console_clear @ $865D: Far-call ID 42 -> Bank 1 0xBC5E
; -------------------------------------------------------------------------
far_b1_console_clear:
  865D: 5F              CLRB
  865E: 4F              CLRA
  865F: 34 06           PSHS   A,B
  8661: CC 00 2A        LDD    #$002A
  8664: BD 80 A8        JSR    $80A8                ; -> far_call
  8667: 32 62           LEAS   2,S
  8669: 39              RTS

; -------------------------------------------------------------------------
; far_b1_console_flush @ $866A: Far-call ID 43 -> Bank 1 0xBA69
; -------------------------------------------------------------------------
far_b1_console_flush:
  866A: 5F              CLRB
  866B: 4F              CLRA
  866C: 34 06           PSHS   A,B
  866E: CC 00 2B        LDD    #$002B
  8671: BD 80 A8        JSR    $80A8                ; -> far_call
  8674: 32 62           LEAS   2,S
  8676: 39              RTS

; -------------------------------------------------------------------------
; far_b1_console_prompt_choice @ $8677: Far-call ID 45 -> Bank 1 0xBCB1
; -------------------------------------------------------------------------
far_b1_console_prompt_choice:
  8677: 5F              CLRB
  8678: 4F              CLRA
  8679: 34 06           PSHS   A,B
  867B: CC 00 2D        LDD    #$002D
  867E: BD 80 A8        JSR    $80A8                ; -> far_call
  8681: 32 62           LEAS   2,S
  8683: 39              RTS

; -------------------------------------------------------------------------
; far_b1_console_print_menu @ $8684: Far-call ID 46 -> Bank 1 0xBC23
; -------------------------------------------------------------------------
far_b1_console_print_menu:
  8684: 5F              CLRB
  8685: 4F              CLRA
  8686: 34 06           PSHS   A,B
  8688: CC 00 2E        LDD    #$002E
  868B: BD 80 A8        JSR    $80A8                ; -> far_call
  868E: 32 62           LEAS   2,S
  8690: 39              RTS

; -------------------------------------------------------------------------
; far_b1_printf_arg1 @ $8691: Far-call ID 47 -> Bank 1 0xBA8A (console print 1 arg)
; -------------------------------------------------------------------------
far_b1_printf_arg1:
  8691: 34 06           PSHS   A,B
  8693: 32 E8 C4        LEAS   -60,S
  8696: EC E8 3C        LDD    60,S
  8699: 34 06           PSHS   A,B
  869B: 30 62           LEAX   2,S
  869D: 1F 10           TFR    X,D
  869F: BD E8 21        JSR    $E821                ; -> crt_b0_E821
  86A2: 32 62           LEAS   2,S
  86A4: EC E8 42        LDD    66,S
  86A7: 34 06           PSHS   A,B
  86A9: EC E8 42        LDD    66,S
  86AC: 34 06           PSHS   A,B
  86AE: 30 64           LEAX   4,S
  86B0: 34 10           PSHS   X
  86B2: CC 00 03        LDD    #$0003
  86B5: 34 06           PSHS   A,B
  86B7: CC 00 2F        LDD    #$002F
  86BA: BD 80 A8        JSR    $80A8                ; -> far_call
  86BD: 32 68           LEAS   8,S
  86BF: 32 E8 3E        LEAS   62,S
  86C2: 39              RTS

; -------------------------------------------------------------------------
; far_b1_printf_arg2 @ $86C3: Far-call ID 48 -> Bank 1 0xBAA9 (console print 2 args)
; -------------------------------------------------------------------------
far_b1_printf_arg2:
  86C3: 34 06           PSHS   A,B
  86C5: 32 E8 C4        LEAS   -60,S
  86C8: EC E8 3C        LDD    60,S
  86CB: 34 06           PSHS   A,B
  86CD: 30 62           LEAX   2,S
  86CF: 1F 10           TFR    X,D
  86D1: BD E8 21        JSR    $E821                ; -> crt_b0_E821
  86D4: 32 62           LEAS   2,S
  86D6: EC E8 42        LDD    66,S
  86D9: 34 06           PSHS   A,B
  86DB: EC E8 42        LDD    66,S
  86DE: 34 06           PSHS   A,B
  86E0: 30 64           LEAX   4,S
  86E2: 34 10           PSHS   X
  86E4: CC 00 03        LDD    #$0003
  86E7: 34 06           PSHS   A,B
  86E9: CC 00 30        LDD    #$0030
  86EC: BD 80 A8        JSR    $80A8                ; -> far_call
  86EF: 32 68           LEAS   8,S
  86F1: 32 E8 3E        LEAS   62,S
  86F4: 39              RTS

; -------------------------------------------------------------------------
; far_b1_printf_arg3 @ $86F5: Far-call ID 49 -> Bank 1 0xBAC8 (console print 3 args)
; -------------------------------------------------------------------------
far_b1_printf_arg3:
  86F5: 34 06           PSHS   A,B
  86F7: 32 E8 C4        LEAS   -60,S
  86FA: EC E8 3C        LDD    60,S
  86FD: 34 06           PSHS   A,B
  86FF: 30 62           LEAX   2,S
  8701: 1F 10           TFR    X,D
  8703: BD E8 21        JSR    $E821                ; -> crt_b0_E821
  8706: 32 62           LEAS   2,S
  8708: EC E8 46        LDD    70,S
  870B: EE E8 44        LDU    68,S
  870E: 34 06           PSHS   A,B
  8710: 34 40           PSHS   U
  8712: EC E8 46        LDD    70,S
  8715: EE E8 44        LDU    68,S
  8718: 34 06           PSHS   A,B
  871A: 34 40           PSHS   U
  871C: 30 68           LEAX   8,S
  871E: 34 10           PSHS   X
  8720: CC 00 03        LDD    #$0003
  8723: 34 06           PSHS   A,B
  8725: CC 00 31        LDD    #$0031
  8728: BD 80 A8        JSR    $80A8                ; -> far_call
  872B: 32 6C           LEAS   12,S
  872D: 32 E8 3E        LEAS   62,S
  8730: 39              RTS

; -------------------------------------------------------------------------
; far_b1_printf_arg4 @ $8731: Far-call ID 50 -> Bank 1 0xBAEE (console print 4 args)
; -------------------------------------------------------------------------
far_b1_printf_arg4:
  8731: 34 06           PSHS   A,B
  8733: 32 E8 B4        LEAS   -76,S
  8736: EC E8 4C        LDD    76,S
  8739: 34 06           PSHS   A,B
  873B: 30 62           LEAX   2,S
  873D: 1F 10           TFR    X,D
  873F: BD E8 21        JSR    $E821                ; -> crt_b0_E821
  8742: 32 62           LEAS   2,S
  8744: EC E8 50        LDD    80,S
  8747: 34 06           PSHS   A,B
  8749: 30 E8 3E        LEAX   62,S
  874C: 1F 10           TFR    X,D
  874E: BD E8 21        JSR    $E821                ; -> crt_b0_E821
  8751: 32 62           LEAS   2,S
  8753: 30 E8 3C        LEAX   60,S
  8756: 34 10           PSHS   X
  8758: 30 62           LEAX   2,S
  875A: 34 10           PSHS   X
  875C: CC 00 02        LDD    #$0002
  875F: 34 06           PSHS   A,B
  8761: CC 00 32        LDD    #$0032
  8764: BD 80 A8        JSR    $80A8                ; -> far_call
  8767: 32 66           LEAS   6,S
  8769: 32 E8 4E        LEAS   78,S
  876C: 39              RTS

; -------------------------------------------------------------------------
; far_b1_sprintf_wrapper @ $876D: Far-call ID 51 -> Bank 1 0xDC18 (sprintf)
; -------------------------------------------------------------------------
far_b1_sprintf_wrapper:
  876D: 34 06           PSHS   A,B
  876F: 32 E8 C4        LEAS   -60,S
  8772: EC E8 40        LDD    64,S
  8775: 34 06           PSHS   A,B
  8777: 30 62           LEAX   2,S
  8779: 1F 10           TFR    X,D
  877B: BD E8 21        JSR    $E821                ; -> crt_b0_E821
  877E: 32 62           LEAS   2,S
  8780: EC E8 4E        LDD    78,S
  8783: 34 06           PSHS   A,B
  8785: EC E8 4E        LDD    78,S
  8788: 34 06           PSHS   A,B
  878A: EC E8 4E        LDD    78,S
  878D: 34 06           PSHS   A,B
  878F: EC E8 4E        LDD    78,S
  8792: 34 06           PSHS   A,B
  8794: EC E8 4E        LDD    78,S
  8797: 34 06           PSHS   A,B
  8799: EC E8 4E        LDD    78,S
  879C: 34 06           PSHS   A,B
  879E: EC E8 4E        LDD    78,S
  87A1: 34 06           PSHS   A,B
  87A3: 30 6E           LEAX   14,S
  87A5: 34 10           PSHS   X
  87A7: EC E8 4C        LDD    76,S
  87AA: 34 06           PSHS   A,B
  87AC: CC 00 09        LDD    #$0009
  87AF: 34 06           PSHS   A,B
  87B1: CC 00 33        LDD    #$0033
  87B4: BD 80 A8        JSR    $80A8                ; -> far_call
  87B7: 32 E8 14        LEAS   20,S
  87BA: 32 E8 3E        LEAS   62,S
  87BD: 39              RTS

; -------------------------------------------------------------------------
; acq_reset_channels @ $87BE: Reset acquisition channel state and hardware
; -------------------------------------------------------------------------
acq_reset_channels:
  87BE: 34 06           PSHS   A,B
  87C0: AE E4           LDX    ,S
  87C2: EC 81           LDD    ,X++
  87C4: AF E4           STX    ,S
  87C6: 34 06           PSHS   A,B
  87C8: 8E 42 32        LDX    #$4232
  87CB: 1F 10           TFR    X,D
  87CD: BD E8 21        JSR    $E821                ; -> crt_b0_E821
  87D0: 32 62           LEAS   2,S
  87D2: 17 FE 95        LBSR   $866A                ; -> far_b1_console_flush
  87D5: F6 41 98        LDB    $4198
  87D8: 27 02           BEQ    $87DC
  87DA: 20 04           BRA    $87E0
  87DC: EC F4           LDD    [,S]
  87DE: 26 E0           BNE    $87C0
  87E0: 32 62           LEAS   2,S
  87E2: 39              RTS
  87E3: BD 96 29        JSR    $9629                ; -> fatal_blink_leds
  87E6: 39              RTS
  87E7: 32 79           LEAS   -7,S
  87E9: BD 89 F0        JSR    $89F0                ; -> init_acq_hw_defaults
  87EC: F6 42 13        LDB    $4213                ; BYPASS_EXEC_FLAG
  87EF: 26 29           BNE    $881A
  87F1: FC 3D 75        LDD    $3D75                ; EXEC_INT_ENABLE_MASK
  87F4: 8A 00           ORA    #$00
  87F6: CA 08           ORB    #$08
  87F8: FD 3D 75        STD    $3D75                ; EXEC_INT_ENABLE_MASK
  87FB: CC 00 08        LDD    #$0008
  87FE: ED E4           STD    ,S
  8800: C6 01           LDB    #$01
  8802: E7 62           STB    2,S
  8804: 30 E4           LEAX   ,S
  8806: 34 10           PSHS   X
  8808: CC 00 02        LDD    #$0002
  880B: BD 9B C5        JSR    $9BC5                ; -> ipc_send_msg
  880E: 32 62           LEAS   2,S
  8810: FC 3D 75        LDD    $3D75                ; EXEC_INT_ENABLE_MASK
  8813: 84 FF           ANDA   #$FF
  8815: C4 F7           ANDB   #$F7
  8817: FD 3D 75        STD    $3D75                ; EXEC_INT_ENABLE_MASK
  881A: C6 FF           LDB    #$FF
  881C: F7 3F 80        STB    $3F80                ; LED_SHADOW
  881F: E7 9F F3 64     STB    [$F364]
  8823: CC 00 09        LDD    #$0009
  8826: ED 63           STD    3,S
  8828: CC 00 01        LDD    #$0001
  882B: ED 65           STD    5,S
  882D: 30 63           LEAX   3,S
  882F: 1F 10           TFR    X,D
  8831: BD BA 06        JSR    $BA06                ; -> ipc_cmd_09_read_status
  8834: 5F              CLRB
  8835: 4F              CLRA
  8836: FD 3C F0        STD    $3CF0
  8839: BD 81 5D        JSR    $815D                ; -> enable_firq
  883C: BD 81 5A        JSR    $815A                ; -> enable_irq
  883F: 8D 08           BSR    $8849                ; -> acq_arm_channel
  8841: 17 00 9A        LBSR   $88DE                ; -> acq_config_channel
  8844: BD BC CA        JSR    $BCCA                ; -> b0_sub_BCCA
  8847: 20 F6           BRA    $883F

; -------------------------------------------------------------------------
; acq_arm_channel @ $8849: Arm selected acquisition channel
; -------------------------------------------------------------------------
acq_arm_channel:
  8849: 32 70           LEAS   -16,S
  884B: 6F E4           CLR    ,S
  884D: 16 00 82        LBRA   $88D2
  8850: CC 00 50        LDD    #$0050
  8853: BD 81 26        JSR    $8126                ; -> set_cc_reg
  8856: E7 61           STB    1,S
  8858: E6 E4           LDB    ,S
  885A: 86 0A           LDA    #$0A
  885C: 3D              MUL
  885D: C3 2A 08        ADDD   #$2A08
  8860: 8E 00 08        LDX    #$0008
  8863: 30 8B           LEAX   D,X
  8865: EC 84           LDD    ,X
  8867: 84 80           ANDA   #$80
  8869: C4 00           ANDB   #$00
  886B: ED 7E           STD    -2,S
  886D: 27 5B           BEQ    $88CA
  886F: F6 2B A6        LDB    $2BA6                ; MAILBOX.tx_msg_ready
  8872: 26 56           BNE    $88CA
  8874: E6 E4           LDB    ,S
  8876: 86 0A           LDA    #$0A
  8878: 3D              MUL
  8879: C3 2A 08        ADDD   #$2A08
  887C: 8E 00 08        LDX    #$0008
  887F: 30 8B           LEAX   D,X
  8881: 1F 13           TFR    X,U
  8883: EC C4           LDD    ,U
  8885: 84 7F           ANDA   #$7F
  8887: C4 FF           ANDB   #$FF
  8889: ED C4           STD    ,U
  888B: CC 00 03        LDD    #$0003
  888E: ED 68           STD    8,S
  8890: E6 E4           LDB    ,S
  8892: 4F              CLRA
  8893: ED 6A           STD    10,S
  8895: E6 E4           LDB    ,S
  8897: 86 0A           LDA    #$0A
  8899: 3D              MUL
  889A: C3 2A 08        ADDD   #$2A08
  889D: 8E 00 04        LDX    #$0004
  88A0: 30 8B           LEAX   D,X
  88A2: EC 02           LDD    2,X
  88A4: EE 84           LDU    ,X
  88A6: ED 64           STD    4,S
  88A8: EF 62           STU    2,S
  88AA: EC 62           LDD    2,S
  88AC: ED 66           STD    6,S
  88AE: EC 64           LDD    4,S
  88B0: ED 62           STD    2,S
  88B2: EC 66           LDD    6,S
  88B4: ED 64           STD    4,S
  88B6: EC 64           LDD    4,S
  88B8: EE 62           LDU    2,S
  88BA: ED 6E           STD    14,S
  88BC: EF 6C           STU    12,S
  88BE: 30 68           LEAX   8,S
  88C0: 34 10           PSHS   X
  88C2: CC 00 04        LDD    #$0004
  88C5: BD 9B C5        JSR    $9BC5                ; -> ipc_send_msg
  88C8: 32 62           LEAS   2,S
  88CA: E6 61           LDB    1,S
  88CC: 4F              CLRA
  88CD: BD 81 26        JSR    $8126                ; -> set_cc_reg
  88D0: 6C E4           INC    ,S
  88D2: E6 E4           LDB    ,S
  88D4: C1 04           CMPB   #$04
  88D6: 10 25 FF 76     LBCS   $8850
  88DA: 32 E8 10        LEAS   16,S
  88DD: 39              RTS

; -------------------------------------------------------------------------
; acq_config_channel @ $88DE: Configure channel acquisition parameters
; -------------------------------------------------------------------------
acq_config_channel:
  88DE: 32 7B           LEAS   -5,S
  88E0: F6 41 76        LDB    $4176
  88E3: 27 20           BEQ    $8905
  88E5: 7F 41 76        CLR    $4176
  88E8: F6 3D 74        LDB    $3D74
  88EB: 4F              CLRA
  88EC: 34 06           PSHS   A,B
  88EE: F6 41 77        LDB    $4177
  88F1: 4F              CLRA
  88F2: BD B6 AC        JSR    $B6AC                ; -> configure_head_path
  88F5: 32 62           LEAS   2,S
  88F7: F6 2B A5        LDB    $2BA5                ; MAILBOX.rx_cmd_tag
  88FA: F1 2B A1        CMPB   $2BA1
  88FD: 26 03           BNE    $8902
  88FF: 7F 2B A1        CLR    $2BA1
  8902: 7F 2B A5        CLR    $2BA5                ; MAILBOX.rx_cmd_tag
  8905: F6 42 0E        LDB    $420E
  8908: 27 49           BEQ    $8953
  890A: 7F 42 0E        CLR    $420E
  890D: FC 41 9A        LDD    $419A
  8910: 34 06           PSHS   A,B
  8912: F6 40 D9        LDB    $40D9
  8915: 4F              CLRA
  8916: 34 06           PSHS   A,B
  8918: F6 41 99        LDB    $4199
  891B: 4F              CLRA
  891C: BD B7 F1        JSR    $B7F1                ; -> select_cal_reference
  891F: 32 64           LEAS   4,S
  8921: F6 41 99        LDB    $4199
  8924: C4 02           ANDB   #$02
  8926: 54              LSRB
  8927: E7 64           STB    4,S
  8929: CC 00 04        LDD    #$0004
  892C: 34 06           PSHS   A,B
  892E: E6 66           LDB    6,S
  8930: 4F              CLRA
  8931: 34 06           PSHS   A,B
  8933: CC 00 08        LDD    #$0008
  8936: AE E1           LDX    ,S++
  8938: 27 06           BEQ    $8940
  893A: 58              ASLB
  893B: 49              ROLA
  893C: 30 1F           LEAX   -1,X
  893E: 26 FA           BNE    $893A
  8940: BD 97 82        JSR    $9782                ; -> update_head_status_word
  8943: 32 62           LEAS   2,S
  8945: F6 2B A5        LDB    $2BA5                ; MAILBOX.rx_cmd_tag
  8948: F1 2B A1        CMPB   $2BA1
  894B: 26 03           BNE    $8950
  894D: 7F 2B A1        CLR    $2BA1
  8950: 7F 2B A5        CLR    $2BA5                ; MAILBOX.rx_cmd_tag
  8953: F6 40 DE        LDB    $40DE
  8956: 10 27 00 93     LBEQ   $89ED
  895A: 7F 40 DE        CLR    $40DE
  895D: 6F 62           CLR    2,S
  895F: 16 00 83        LBRA   $89E5
  8962: E6 62           LDB    2,S
  8964: 86 94           LDA    #$94
  8966: 3D              MUL
  8967: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  896A: C3 00 8A        ADDD   #$008A
  896D: ED E4           STD    ,S
  896F: 6F 63           CLR    3,S
  8971: 20 6A           BRA    $89DD
  8973: E6 63           LDB    3,S
  8975: 4F              CLRA
  8976: C3 00 3B        ADDD   #$003B
  8979: 34 06           PSHS   A,B
  897B: E6 64           LDB    4,S
  897D: 4F              CLRA
  897E: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  8981: 32 62           LEAS   2,S
  8983: AE E4           LDX    ,S
  8985: 30 02           LEAX   2,X
  8987: AF E4           STX    ,S
  8989: 10 A3 1E        CMPD   -2,X
  898C: 27 4D           BEQ    $89DB
  898E: CC 00 04        LDD    #$0004
  8991: 34 06           PSHS   A,B
  8993: E6 64           LDB    4,S
  8995: 4F              CLRA
  8996: 34 06           PSHS   A,B
  8998: CC 00 08        LDD    #$0008
  899B: AE E1           LDX    ,S++
  899D: 27 06           BEQ    $89A5
  899F: 58              ASLB
  89A0: 49              ROLA
  89A1: 30 1F           LEAX   -1,X
  89A3: 26 FA           BNE    $899F
  89A5: BD 97 82        JSR    $9782                ; -> update_head_status_word
  89A8: 32 62           LEAS   2,S
  89AA: E6 62           LDB    2,S
  89AC: 86 94           LDA    #$94
  89AE: 3D              MUL
  89AF: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  89B2: C3 00 8A        ADDD   #$008A
  89B5: ED E4           STD    ,S
  89B7: 6F 63           CLR    3,S
  89B9: 20 18           BRA    $89D3
  89BB: E6 63           LDB    3,S
  89BD: 4F              CLRA
  89BE: C3 00 3B        ADDD   #$003B
  89C1: 34 06           PSHS   A,B
  89C3: E6 64           LDB    4,S
  89C5: 4F              CLRA
  89C6: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  89C9: 32 62           LEAS   2,S
  89CB: AE E4           LDX    ,S
  89CD: ED 81           STD    ,X++
  89CF: AF E4           STX    ,S
  89D1: 6C 63           INC    3,S
  89D3: E6 63           LDB    3,S
  89D5: C1 04           CMPB   #$04
  89D7: 25 E2           BCS    $89BB
  89D9: 20 08           BRA    $89E3
  89DB: 6C 63           INC    3,S
  89DD: E6 63           LDB    3,S
  89DF: C1 04           CMPB   #$04
  89E1: 25 90           BCS    $8973
  89E3: 6C 62           INC    2,S
  89E5: E6 62           LDB    2,S
  89E7: C1 02           CMPB   #$02
  89E9: 10 25 FF 75     LBCS   $8962
  89ED: 32 65           LEAS   5,S
  89EF: 39              RTS

; -------------------------------------------------------------------------
; init_acq_hw_defaults @ $89F0: Initialize acquisition hardware, nominal IEEE-754 cal constants, mailbox
; -------------------------------------------------------------------------
init_acq_hw_defaults:
  89F0: 32 7E           LEAS   -2,S
  89F2: 6F 61           CLR    1,S
  89F4: 16 01 DD        LBRA   $8BD4
  89F7: E6 61           LDB    1,S
  89F9: 86 04           LDA    #$04
  89FB: 3D              MUL
  89FC: 8E 42 14        LDX    #$4214
  89FF: 30 8B           LEAX   D,X
  8A01: 34 10           PSHS   X
  8A03: E6 63           LDB    3,S
  8A05: 86 04           LDA    #$04
  8A07: 3D              MUL
  8A08: C3 42 14        ADDD   #$4214
  8A0B: 8E 00 02        LDX    #$0002
  8A0E: 30 8B           LEAX   D,X
  8A10: CC 20 00        LDD    #$2000
  8A13: ED 84           STD    ,X
  8A15: ED F1           STD    [,S++]
  8A17: E6 61           LDB    1,S
  8A19: 86 08           LDA    #$08
  8A1B: 3D              MUL
  8A1C: 8E 3C E0        LDX    #$3CE0               ; BANK_STACK_TOP
  8A1F: 30 8B           LEAX   D,X
  8A21: 34 10           PSHS   X
  8A23: E6 63           LDB    3,S
  8A25: 86 08           LDA    #$08
  8A27: 3D              MUL
  8A28: C3 3C E0        ADDD   #$3CE0               ; BANK_STACK_TOP
  8A2B: 8E 00 04        LDX    #$0004
  8A2E: 30 8B           LEAX   D,X
  8A30: CC A9 54        LDD    #$A954
  8A33: CE 3F 79        LDU    #$3F79
  8A36: ED 02           STD    2,X
  8A38: EF 84           STU    ,X
  8A3A: 35 10           PULS   X
  8A3C: ED 02           STD    2,X
  8A3E: EF 84           STU    ,X
  8A40: E6 61           LDB    1,S
  8A42: 86 02           LDA    #$02
  8A44: 3D              MUL
  8A45: 8E 42 06        LDX    #$4206
  8A48: 30 8B           LEAX   D,X
  8A4A: 34 10           PSHS   X
  8A4C: E6 63           LDB    3,S
  8A4E: 86 02           LDA    #$02
  8A50: 3D              MUL
  8A51: 8E 41 C8        LDX    #$41C8
  8A54: 30 8B           LEAX   D,X
  8A56: CC 20 00        LDD    #$2000
  8A59: ED 84           STD    ,X
  8A5B: ED F1           STD    [,S++]
  8A5D: E6 61           LDB    1,S
  8A5F: 86 02           LDA    #$02
  8A61: 3D              MUL
  8A62: 8E 40 CC        LDX    #$40CC
  8A65: 30 8B           LEAX   D,X
  8A67: 34 10           PSHS   X
  8A69: E6 63           LDB    3,S
  8A6B: 86 02           LDA    #$02
  8A6D: 3D              MUL
  8A6E: 8E 3D 70        LDX    #$3D70
  8A71: 30 8B           LEAX   D,X
  8A73: CC 20 00        LDD    #$2000
  8A76: ED 84           STD    ,X
  8A78: ED F1           STD    [,S++]
  8A7A: E6 61           LDB    1,S
  8A7C: 86 04           LDA    #$04
  8A7E: 3D              MUL
  8A7F: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  8A82: 30 8B           LEAX   D,X
  8A84: 34 10           PSHS   X
  8A86: E6 63           LDB    3,S
  8A88: 86 04           LDA    #$04
  8A8A: 3D              MUL
  8A8B: 8E 41 DB        LDX    #$41DB
  8A8E: 30 8B           LEAX   D,X
  8A90: CC A9 54        LDD    #$A954
  8A93: CE 3F 79        LDU    #$3F79
  8A96: ED 02           STD    2,X
  8A98: EF 84           STU    ,X
  8A9A: 35 10           PULS   X
  8A9C: ED 02           STD    2,X
  8A9E: EF 84           STU    ,X
  8AA0: E6 61           LDB    1,S
  8AA2: 86 04           LDA    #$04
  8AA4: 3D              MUL
  8AA5: 8E 41 5C        LDX    #$415C
  8AA8: 30 8B           LEAX   D,X
  8AAA: 34 10           PSHS   X
  8AAC: E6 63           LDB    3,S
  8AAE: 86 04           LDA    #$04
  8AB0: 3D              MUL
  8AB1: 8E 3F C3        LDX    #$3FC3
  8AB4: 30 8B           LEAX   D,X
  8AB6: CC A9 54        LDD    #$A954
  8AB9: CE 3F 79        LDU    #$3F79
  8ABC: ED 02           STD    2,X
  8ABE: EF 84           STU    ,X
  8AC0: 35 10           PULS   X
  8AC2: ED 02           STD    2,X
  8AC4: EF 84           STU    ,X
  8AC6: 6F E4           CLR    ,S
  8AC8: 20 50           BRA    $8B1A
  8ACA: E6 E4           LDB    ,S
  8ACC: 4F              CLRA
  8ACD: 34 06           PSHS   A,B
  8ACF: E6 63           LDB    3,S
  8AD1: 86 06           LDA    #$06
  8AD3: 3D              MUL
  8AD4: C3 42 6D        ADDD   #$426D
  8AD7: E3 E1           ADDD   ,S++
  8AD9: 34 06           PSHS   A,B
  8ADB: E6 62           LDB    2,S
  8ADD: 4F              CLRA
  8ADE: 34 06           PSHS   A,B
  8AE0: E6 65           LDB    5,S
  8AE2: 86 06           LDA    #$06
  8AE4: 3D              MUL
  8AE5: C3 41 F0        ADDD   #$41F0
  8AE8: E3 E1           ADDD   ,S++
  8AEA: 34 06           PSHS   A,B
  8AEC: E6 64           LDB    4,S
  8AEE: 4F              CLRA
  8AEF: 34 06           PSHS   A,B
  8AF1: E6 67           LDB    7,S
  8AF3: 86 06           LDA    #$06
  8AF5: 3D              MUL
  8AF6: C3 41 78        ADDD   #$4178
  8AF9: E3 E1           ADDD   ,S++
  8AFB: 34 06           PSHS   A,B
  8AFD: E6 66           LDB    6,S
  8AFF: 4F              CLRA
  8B00: 34 06           PSHS   A,B
  8B02: E6 69           LDB    9,S
  8B04: 86 06           LDA    #$06
  8B06: 3D              MUL
  8B07: C3 40 C0        ADDD   #$40C0
  8B0A: E3 E1           ADDD   ,S++
  8B0C: 34 06           PSHS   A,B
  8B0E: C6 80           LDB    #$80
  8B10: E7 F1           STB    [,S++]
  8B12: E7 F1           STB    [,S++]
  8B14: E7 F1           STB    [,S++]
  8B16: E7 F1           STB    [,S++]
  8B18: 6C E4           INC    ,S
  8B1A: E6 E4           LDB    ,S
  8B1C: C1 06           CMPB   #$06
  8B1E: 25 AA           BCS    $8ACA
  8B20: E6 61           LDB    1,S
  8B22: 86 10           LDA    #$10
  8B24: 3D              MUL
  8B25: 8E 41 A8        LDX    #$41A8
  8B28: 30 8B           LEAX   D,X
  8B2A: CC 00 00        LDD    #$0000
  8B2D: CE 3F 80        LDU    #$3F80               ; LED_SHADOW
  8B30: ED 02           STD    2,X
  8B32: EF 84           STU    ,X
  8B34: E6 61           LDB    1,S
  8B36: 86 10           LDA    #$10
  8B38: 3D              MUL
  8B39: C3 41 A8        ADDD   #$41A8
  8B3C: 8E 00 04        LDX    #$0004
  8B3F: 30 8B           LEAX   D,X
  8B41: CC 00 00        LDD    #$0000
  8B44: CE 40 00        LDU    #$4000
  8B47: ED 02           STD    2,X
  8B49: EF 84           STU    ,X
  8B4B: E6 61           LDB    1,S
  8B4D: 86 10           LDA    #$10
  8B4F: 3D              MUL
  8B50: C3 41 A8        ADDD   #$41A8
  8B53: 8E 00 08        LDX    #$0008
  8B56: 30 8B           LEAX   D,X
  8B58: CC 58 10        LDD    #$5810
  8B5B: CE 40 D5        LDU    #$40D5
  8B5E: ED 02           STD    2,X
  8B60: EF 84           STU    ,X
  8B62: E6 61           LDB    1,S
  8B64: 86 10           LDA    #$10
  8B66: 3D              MUL
  8B67: C3 41 A8        ADDD   #$41A8
  8B6A: 8E 00 0C        LDX    #$000C
  8B6D: 30 8B           LEAX   D,X
  8B6F: CC 00 00        LDD    #$0000
  8B72: CE 41 20        LDU    #$4120
  8B75: ED 02           STD    2,X
  8B77: EF 84           STU    ,X
  8B79: E6 61           LDB    1,S
  8B7B: 86 10           LDA    #$10
  8B7D: 3D              MUL
  8B7E: 8E 3C F4        LDX    #$3CF4
  8B81: 30 8B           LEAX   D,X
  8B83: CC 00 00        LDD    #$0000
  8B86: CE 41 20        LDU    #$4120
  8B89: ED 02           STD    2,X
  8B8B: EF 84           STU    ,X
  8B8D: E6 61           LDB    1,S
  8B8F: 86 10           LDA    #$10
  8B91: 3D              MUL
  8B92: C3 3C F4        ADDD   #$3CF4
  8B95: 8E 00 04        LDX    #$0004
  8B98: 30 8B           LEAX   D,X
  8B9A: CC 00 00        LDD    #$0000
  8B9D: CE 41 A0        LDU    #$41A0
  8BA0: ED 02           STD    2,X
  8BA2: EF 84           STU    ,X
  8BA4: E6 61           LDB    1,S
  8BA6: 86 10           LDA    #$10
  8BA8: 3D              MUL
  8BA9: C3 3C F4        ADDD   #$3CF4
  8BAC: 8E 00 08        LDX    #$0008
  8BAF: 30 8B           LEAX   D,X
  8BB1: CC 57 0A        LDD    #$570A
  8BB4: CE 42 85        LDU    #$4285
  8BB7: ED 02           STD    2,X
  8BB9: EF 84           STU    ,X
  8BBB: E6 61           LDB    1,S
  8BBD: 86 10           LDA    #$10
  8BBF: 3D              MUL
  8BC0: C3 3C F4        ADDD   #$3CF4
  8BC3: 8E 00 0C        LDX    #$000C
  8BC6: 30 8B           LEAX   D,X
  8BC8: CC 00 00        LDD    #$0000
  8BCB: CE 42 C8        LDU    #$42C8
  8BCE: ED 02           STD    2,X
  8BD0: EF 84           STU    ,X
  8BD2: 6C 61           INC    1,S
  8BD4: E6 61           LDB    1,S
  8BD6: C1 01           CMPB   #$01
  8BD8: 10 23 FE 1B     LBLS   $89F7
  8BDC: 6F E4           CLR    ,S
  8BDE: 20 08           BRA    $8BE8
  8BE0: E6 E4           LDB    ,S
  8BE2: 4F              CLRA
  8BE3: 17 01 D5        LBSR   $8DBB                ; -> init_head_descriptors
  8BE6: 6C E4           INC    ,S
  8BE8: E6 E4           LDB    ,S
  8BEA: C1 03           CMPB   #$03
  8BEC: 23 F2           BLS    $8BE0
  8BEE: C6 04           LDB    #$04
  8BF0: E7 E4           STB    ,S
  8BF2: 20 08           BRA    $8BFC
  8BF4: E6 E4           LDB    ,S
  8BF6: 4F              CLRA
  8BF7: 17 03 1B        LBSR   $8F15                ; -> init_dac_defaults
  8BFA: 6C E4           INC    ,S
  8BFC: E6 E4           LDB    ,S
  8BFE: 4F              CLRA
  8BFF: 10 83 00 07     CMPD   #$0007
  8C03: 2F EF           BLE    $8BF4
  8C05: C6 02           LDB    #$02
  8C07: F7 2A 4E        STB    $2A4E
  8C0A: C6 07           LDB    #$07
  8C0C: F7 42 20        STB    $4220
  8C0F: F7 42 21        STB    $4221
  8C12: 7F 3D 77        CLR    $3D77
  8C15: 7F 2A 61        CLR    $2A61                ; ACQM_MAILBOX.head_status_cur
  8C18: 7F 2A 60        CLR    $2A60                ; ACQM_MAILBOX.head_status_delta
  8C1B: 7F 41 69        CLR    $4169                ; HEAD_SENSE_PREV
  8C1E: 7F 41 68        CLR    $4168                ; HEAD_SENSE_DEBOUNCED
  8C21: CC 00 40        LDD    #$0040
  8C24: FD 2B A2        STD    $2BA2                ; MAILBOX.status_flags
  8C27: 7F 2B A5        CLR    $2BA5                ; MAILBOX.rx_cmd_tag
  8C2A: 7F 2B A7        CLR    $2BA7                ; MAILBOX.exec_irq_pending
  8C2D: 7F 2B A6        CLR    $2BA6                ; MAILBOX.tx_msg_ready
  8C30: 7F 2B A1        CLR    $2BA1
  8C33: 7F 2B A0        CLR    $2BA0
  8C36: CC 00 00        LDD    #$0000
  8C39: CE 00 00        LDU    #$0000
  8C3C: FD 2B 90        STD    $2B90
  8C3F: FF 2B 8E        STU    $2B8E                ; ACQM_MAILBOX.err_word0
  8C42: CC 00 00        LDD    #$0000
  8C45: CE 00 00        LDU    #$0000
  8C48: FD 2B 94        STD    $2B94
  8C4B: FF 2B 92        STU    $2B92                ; ACQM_MAILBOX.ch_err_words[4]
  8C4E: CC 00 00        LDD    #$0000
  8C51: CE 00 00        LDU    #$0000
  8C54: FD 2B 98        STD    $2B98
  8C57: FF 2B 96        STU    $2B96
  8C5A: CC FA CE        LDD    #$FACE
  8C5D: BD 81 73        JSR    $8173                ; -> swap_bytes
  8C60: FD 28 02        STD    $2802
  8C63: CC 03 86        LDD    #$0386
  8C66: BD 81 73        JSR    $8173                ; -> swap_bytes
  8C69: FD 2A 06        STD    $2A06
  8C6C: 7F 40 BF        CLR    $40BF                ; INTERLEAVE_MODE
  8C6F: C6 03           LDB    #$03
  8C71: F7 3F 7E        STB    $3F7E
  8C74: F7 3F 7F        STB    $3F7F
  8C77: 5F              CLRB
  8C78: 4F              CLRA
  8C79: FD 40 DC        STD    $40DC                ; PENDING_STATUS_WORD
  8C7C: FD 3D 75        STD    $3D75                ; EXEC_INT_ENABLE_MASK
  8C7F: C6 32           LDB    #$32
  8C81: F7 42 1D        STB    $421D
  8C84: 7F 41 76        CLR    $4176
  8C87: 7F 40 DE        CLR    $40DE
  8C8A: 7F 42 0E        CLR    $420E
  8C8D: 5F              CLRB
  8C8E: 4F              CLRA
  8C8F: FD 3C F2        STD    $3CF2
  8C92: FD 41 D0        STD    $41D0                ; TIMER_TICK_COUNT
  8C95: 7F 41 D3        CLR    $41D3                ; DOT_FILTER_SHADOW
  8C98: CC 00 07        LDD    #$0007
  8C9B: 34 06           PSHS   A,B
  8C9D: 5F              CLRB
  8C9E: 4F              CLRA
  8C9F: BD AB 5E        JSR    $AB5E                ; -> set_var_gain_dac
  8CA2: 32 62           LEAS   2,S
  8CA4: CC 00 07        LDD    #$0007
  8CA7: 34 06           PSHS   A,B
  8CA9: 5F              CLRB
  8CAA: 4F              CLRA
  8CAB: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  8CAE: 32 62           LEAS   2,S
  8CB0: CC 00 07        LDD    #$0007
  8CB3: 34 06           PSHS   A,B
  8CB5: CC 00 01        LDD    #$0001
  8CB8: BD AB 5E        JSR    $AB5E                ; -> set_var_gain_dac
  8CBB: 32 62           LEAS   2,S
  8CBD: CC 00 07        LDD    #$0007
  8CC0: 34 06           PSHS   A,B
  8CC2: CC 00 01        LDD    #$0001
  8CC5: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  8CC8: 32 62           LEAS   2,S
  8CCA: 5F              CLRB
  8CCB: 4F              CLRA
  8CCC: 34 06           PSHS   A,B
  8CCE: 34 06           PSHS   A,B
  8CD0: BD AD AA        JSR    $ADAA                ; -> set_oscor_dac
  8CD3: 32 64           LEAS   4,S
  8CD5: 5F              CLRB
  8CD6: 4F              CLRA
  8CD7: 34 06           PSHS   A,B
  8CD9: 34 06           PSHS   A,B
  8CDB: CC 00 01        LDD    #$0001
  8CDE: BD AD AA        JSR    $ADAA                ; -> set_oscor_dac
  8CE1: 32 64           LEAS   4,S
  8CE3: 17 02 7B        LBSR   $8F61                ; -> init_meas_defaults
  8CE6: 5F              CLRB
  8CE7: 4F              CLRA
  8CE8: BD E0 4A        JSR    $E04A                ; -> eeprom_ewds
  8CEB: CC 00 01        LDD    #$0001
  8CEE: BD E0 4A        JSR    $E04A                ; -> eeprom_ewds
  8CF1: 5F              CLRB
  8CF2: 4F              CLRA
  8CF3: 34 06           PSHS   A,B
  8CF5: CC 00 C0        LDD    #$00C0
  8CF8: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  8CFB: 32 62           LEAS   2,S
  8CFD: F6 40 DA        LDB    $40DA
  8D00: 27 0D           BEQ    $8D0F
  8D02: CC 00 01        LDD    #$0001
  8D05: 34 06           PSHS   A,B
  8D07: CC 00 40        LDD    #$0040
  8D0A: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  8D0D: 32 62           LEAS   2,S
  8D0F: F6 40 DB        LDB    $40DB
  8D12: 27 0D           BEQ    $8D21
  8D14: CC 00 01        LDD    #$0001
  8D17: 34 06           PSHS   A,B
  8D19: CC 00 80        LDD    #$0080
  8D1C: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  8D1F: 32 62           LEAS   2,S
  8D21: 5F              CLRB
  8D22: 4F              CLRA
  8D23: 34 06           PSHS   A,B
  8D25: CC 00 20        LDD    #$0020
  8D28: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D2B: 32 62           LEAS   2,S
  8D2D: 5F              CLRB
  8D2E: 4F              CLRA
  8D2F: 34 06           PSHS   A,B
  8D31: CC 00 10        LDD    #$0010
  8D34: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D37: 32 62           LEAS   2,S
  8D39: 5F              CLRB
  8D3A: 4F              CLRA
  8D3B: 34 06           PSHS   A,B
  8D3D: CC 00 08        LDD    #$0008
  8D40: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D43: 32 62           LEAS   2,S
  8D45: 5F              CLRB
  8D46: 4F              CLRA
  8D47: 34 06           PSHS   A,B
  8D49: CC 00 04        LDD    #$0004
  8D4C: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D4F: 32 62           LEAS   2,S
  8D51: 5F              CLRB
  8D52: 4F              CLRA
  8D53: 34 06           PSHS   A,B
  8D55: CC 00 02        LDD    #$0002
  8D58: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D5B: 32 62           LEAS   2,S
  8D5D: 5F              CLRB
  8D5E: 4F              CLRA
  8D5F: 34 06           PSHS   A,B
  8D61: CC 00 01        LDD    #$0001
  8D64: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D67: 32 62           LEAS   2,S
  8D69: CC 00 01        LDD    #$0001
  8D6C: 34 06           PSHS   A,B
  8D6E: CC 00 80        LDD    #$0080
  8D71: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D74: 32 62           LEAS   2,S
  8D76: CC 00 01        LDD    #$0001
  8D79: 34 06           PSHS   A,B
  8D7B: CC 00 40        LDD    #$0040
  8D7E: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  8D81: 32 62           LEAS   2,S
  8D83: C6 01           LDB    #$01
  8D85: F7 41 D2        STB    $41D2
  8D88: E7 9F F3 46     STB    [$F346]
  8D8C: C6 01           LDB    #$01
  8D8E: E7 9F F3 48     STB    [$F348]
  8D92: 7F 41 D4        CLR    $41D4                ; ACQ_DONE_FLAGS
  8D95: C6 01           LDB    #$01
  8D97: E7 9F F3 40     STB    [$F340]
  8D9B: 6F 9F F3 60     CLR    [$F360]
  8D9F: CC 00 07        LDD    #$0007
  8DA2: 34 06           PSHS   A,B
  8DA4: 5F              CLRB
  8DA5: 4F              CLRA
  8DA6: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  8DA9: 32 62           LEAS   2,S
  8DAB: CC 00 07        LDD    #$0007
  8DAE: 34 06           PSHS   A,B
  8DB0: CC 00 01        LDD    #$0001
  8DB3: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  8DB6: 32 62           LEAS   2,S
  8DB8: 32 62           LEAS   2,S
  8DBA: 39              RTS

; -------------------------------------------------------------------------
; init_head_descriptors @ $8DBB: Initialize sampling head descriptor tables
; -------------------------------------------------------------------------
init_head_descriptors:
  8DBB: 34 04           PSHS   B
  8DBD: 32 7E           LEAS   -2,S
  8DBF: E6 62           LDB    2,S
  8DC1: 86 0A           LDA    #$0A
  8DC3: 3D              MUL
  8DC4: C3 2A 08        ADDD   #$2A08
  8DC7: ED E4           STD    ,S
  8DC9: C6 C8           LDB    #$C8
  8DCB: AE E4           LDX    ,S
  8DCD: E7 01           STB    1,X
  8DCF: CC 00 C8        LDD    #$00C8
  8DD2: 34 06           PSHS   A,B
  8DD4: E6 64           LDB    4,S
  8DD6: 4F              CLRA
  8DD7: BD 98 02        JSR    $9802                ; -> set_channel_error
  8DDA: 32 62           LEAS   2,S
  8DDC: 5F              CLRB
  8DDD: 4F              CLRA
  8DDE: AE E4           LDX    ,S
  8DE0: ED 02           STD    2,X
  8DE2: 5F              CLRB
  8DE3: 4F              CLRA
  8DE4: 34 06           PSHS   A,B
  8DE6: E6 64           LDB    4,S
  8DE8: 4F              CLRA
  8DE9: BD 99 0A        JSR    $990A                ; -> poll_supply_voltages
  8DEC: 32 62           LEAS   2,S
  8DEE: C6 03           LDB    #$03
  8DF0: E7 F4           STB    [,S]
  8DF2: 5F              CLRB
  8DF3: 4F              CLRA
  8DF4: AE E4           LDX    ,S
  8DF6: ED 08           STD    8,X
  8DF8: 5F              CLRB
  8DF9: 4F              CLRA
  8DFA: 34 06           PSHS   A,B
  8DFC: E6 64           LDB    4,S
  8DFE: 4F              CLRA
  8DFF: 34 06           PSHS   A,B
  8E01: CC 00 04        LDD    #$0004
  8E04: AE E1           LDX    ,S++
  8E06: 27 06           BEQ    $8E0E
  8E08: 58              ASLB
  8E09: 49              ROLA
  8E0A: 30 1F           LEAX   -1,X
  8E0C: 26 FA           BNE    $8E08
  8E0E: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  8E11: 32 62           LEAS   2,S
  8E13: 5F              CLRB
  8E14: 4F              CLRA
  8E15: 34 06           PSHS   A,B
  8E17: E6 64           LDB    4,S
  8E19: 44              LSRA
  8E1A: 56              RORB
  8E1B: 4F              CLRA
  8E1C: 34 06           PSHS   A,B
  8E1E: CC 00 01        LDD    #$0001
  8E21: AE E1           LDX    ,S++
  8E23: 27 06           BEQ    $8E2B
  8E25: 58              ASLB
  8E26: 49              ROLA
  8E27: 30 1F           LEAX   -1,X
  8E29: 26 FA           BNE    $8E25
  8E2B: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  8E2E: 32 62           LEAS   2,S
  8E30: E6 62           LDB    2,S
  8E32: 86 04           LDA    #$04
  8E34: 3D              MUL
  8E35: 8E 3C 4A        LDX    #$3C4A               ; HEAD_SENSE_SHADOW
  8E38: 30 8B           LEAX   D,X
  8E3A: 34 10           PSHS   X
  8E3C: E6 64           LDB    4,S
  8E3E: CB 20           ADDB   #$20
  8E40: E7 F1           STB    [,S++]
  8E42: E6 62           LDB    2,S
  8E44: 86 04           LDA    #$04
  8E46: 3D              MUL
  8E47: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  8E4A: 8E 00 01        LDX    #$0001
  8E4D: 30 8B           LEAX   D,X
  8E4F: 34 10           PSHS   X
  8E51: E6 64           LDB    4,S
  8E53: 4F              CLRA
  8E54: BD 97 68        JSR    $9768                ; -> check_channel_bounds
  8E57: E7 F1           STB    [,S++]
  8E59: E6 62           LDB    2,S
  8E5B: 86 04           LDA    #$04
  8E5D: 3D              MUL
  8E5E: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  8E61: 8E 00 02        LDX    #$0002
  8E64: 30 8B           LEAX   D,X
  8E66: 34 10           PSHS   X
  8E68: E6 64           LDB    4,S
  8E6A: 86 04           LDA    #$04
  8E6C: 3D              MUL
  8E6D: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  8E70: 8E 00 03        LDX    #$0003
  8E73: 30 8B           LEAX   D,X
  8E75: 34 10           PSHS   X
  8E77: E6 66           LDB    6,S
  8E79: 4F              CLRA
  8E7A: C3 00 20        ADDD   #$0020
  8E7D: BD AC 44        JSR    $AC44                ; -> read_diag_adc
  8E80: 47              ASRA
  8E81: 56              RORB
  8E82: 47              ASRA
  8E83: 56              RORB
  8E84: 47              ASRA
  8E85: 56              RORB
  8E86: 47              ASRA
  8E87: 56              RORB
  8E88: E7 F1           STB    [,S++]
  8E8A: E7 F1           STB    [,S++]
  8E8C: E6 62           LDB    2,S
  8E8E: 4F              CLRA
  8E8F: 8E 3D 14        LDX    #$3D14
  8E92: 30 8B           LEAX   D,X
  8E94: 6F 84           CLR    ,X
  8E96: E6 62           LDB    2,S
  8E98: 86 04           LDA    #$04
  8E9A: 3D              MUL
  8E9B: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  8E9E: 8E 00 02        LDX    #$0002
  8EA1: 30 8B           LEAX   D,X
  8EA3: E6 84           LDB    ,X
  8EA5: 86 02           LDA    #$02
  8EA7: 3D              MUL
  8EA8: 8E F2 DE        LDX    #$F2DE
  8EAB: EC 8B           LDD    D,X
  8EAD: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  8EB0: 34 06           PSHS   A,B
  8EB2: 34 40           PSHS   U
  8EB4: E6 66           LDB    6,S
  8EB6: C4 01           ANDB   #$01
  8EB8: 86 02           LDA    #$02
  8EBA: 3D              MUL
  8EBB: 34 06           PSHS   A,B
  8EBD: E6 68           LDB    8,S
  8EBF: 44              LSRA
  8EC0: 56              RORB
  8EC1: 86 94           LDA    #$94
  8EC3: 3D              MUL
  8EC4: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  8EC7: E3 E1           ADDD   ,S++
  8EC9: 1F 01           TFR    D,X
  8ECB: EC 84           LDD    ,X
  8ECD: 84 01           ANDA   #$01
  8ECF: C4 C0           ANDB   #$C0
  8ED1: 44              LSRA
  8ED2: 56              RORB
  8ED3: 44              LSRA
  8ED4: 56              RORB
  8ED5: 44              LSRA
  8ED6: 56              RORB
  8ED7: 44              LSRA
  8ED8: 56              RORB
  8ED9: 44              LSRA
  8EDA: 56              RORB
  8EDB: 44              LSRA
  8EDC: 56              RORB
  8EDD: 58              ASLB
  8EDE: 49              ROLA
  8EDF: 8E F2 FE        LDX    #$F2FE
  8EE2: EC 8B           LDD    D,X
  8EE4: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  8EE7: BD F0 F6        JSR    $F0F6                ; -> crt_b0_F0F6
  8EEA: AE E4           LDX    ,S
  8EEC: ED 06           STD    6,X
  8EEE: EF 04           STU    4,X
  8EF0: E6 62           LDB    2,S
  8EF2: 4F              CLRA
  8EF3: 8E 2A 5C        LDX    #$2A5C               ; ACQM_MAILBOX.ch_state[4]
  8EF6: 30 8B           LEAX   D,X
  8EF8: 6F 84           CLR    ,X
  8EFA: C6 10           LDB    #$10
  8EFC: A6 62           LDA    2,S
  8EFE: 27 04           BEQ    $8F04
  8F00: 58              ASLB
  8F01: 4A              DECA
  8F02: 26 FC           BNE    $8F00
  8F04: 34 04           PSHS   B
  8F06: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  8F09: EA E0           ORB    ,S+
  8F0B: F7 3F 80        STB    $3F80                ; LED_SHADOW
  8F0E: E7 9F F3 64     STB    [$F364]
  8F12: 32 63           LEAS   3,S
  8F14: 39              RTS

; -------------------------------------------------------------------------
; init_dac_defaults @ $8F15: Load default DAC calibration values
; -------------------------------------------------------------------------
init_dac_defaults:
  8F15: 34 04           PSHS   B
  8F17: 32 7E           LEAS   -2,S
  8F19: E6 62           LDB    2,S
  8F1B: 86 0A           LDA    #$0A
  8F1D: 3D              MUL
  8F1E: C3 2A 08        ADDD   #$2A08
  8F21: ED E4           STD    ,S
  8F23: C6 C8           LDB    #$C8
  8F25: AE E4           LDX    ,S
  8F27: E7 01           STB    1,X
  8F29: CC 00 C8        LDD    #$00C8
  8F2C: 34 06           PSHS   A,B
  8F2E: E6 64           LDB    4,S
  8F30: 4F              CLRA
  8F31: BD 98 02        JSR    $9802                ; -> set_channel_error
  8F34: 32 62           LEAS   2,S
  8F36: 5F              CLRB
  8F37: 4F              CLRA
  8F38: AE E4           LDX    ,S
  8F3A: ED 02           STD    2,X
  8F3C: 5F              CLRB
  8F3D: 4F              CLRA
  8F3E: 34 06           PSHS   A,B
  8F40: E6 64           LDB    4,S
  8F42: 4F              CLRA
  8F43: BD 99 0A        JSR    $990A                ; -> poll_supply_voltages
  8F46: 32 62           LEAS   2,S
  8F48: C6 03           LDB    #$03
  8F4A: E7 F4           STB    [,S]
  8F4C: 5F              CLRB
  8F4D: 4F              CLRA
  8F4E: AE E4           LDX    ,S
  8F50: ED 08           STD    8,X
  8F52: CC 00 01        LDD    #$0001
  8F55: CE 00 00        LDU    #$0000
  8F58: AE E4           LDX    ,S
  8F5A: ED 06           STD    6,X
  8F5C: EF 04           STU    4,X
  8F5E: 32 63           LEAS   3,S
  8F60: 39              RTS

; -------------------------------------------------------------------------
; init_meas_defaults @ $8F61: Initialize measurement subsystem defaults
; -------------------------------------------------------------------------
init_meas_defaults:
  8F61: 32 7B           LEAS   -5,S
  8F63: 6F E4           CLR    ,S
  8F65: 16 01 79        LBRA   $90E1
  8F68: E6 E4           LDB    ,S
  8F6A: 86 94           LDA    #$94
  8F6C: 3D              MUL
  8F6D: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  8F70: ED 63           STD    3,S
  8F72: AE 63           LDX    3,S
  8F74: EC 02           LDD    2,X
  8F76: AE 63           LDX    3,S
  8F78: AA 84           ORA    ,X
  8F7A: EA 01           ORB    1,X
  8F7C: ED 7E           STD    -2,S
  8F7E: 10 27 01 5D     LBEQ   $90DF
  8F82: E6 E4           LDB    ,S
  8F84: 4F              CLRA
  8F85: BE F3 74        LDX    $F374
  8F88: 30 8B           LEAX   D,X
  8F8A: 34 10           PSHS   X
  8F8C: AE 65           LDX    5,S
  8F8E: EC 88 36        LDD    54,X
  8F91: E7 F1           STB    [,S++]
  8F93: E6 E4           LDB    ,S
  8F95: 58              ASLB
  8F96: E7 61           STB    1,S
  8F98: CB 01           ADDB   #$01
  8F9A: E7 62           STB    2,S
  8F9C: E6 61           LDB    1,S
  8F9E: 4F              CLRA
  8F9F: BE F3 72        LDX    $F372
  8FA2: 30 8B           LEAX   D,X
  8FA4: 34 10           PSHS   X
  8FA6: E6 63           LDB    3,S
  8FA8: 4F              CLRA
  8FA9: 8E 42 69        LDX    #$4269
  8FAC: 30 8B           LEAX   D,X
  8FAE: 34 10           PSHS   X
  8FB0: AE 67           LDX    7,S
  8FB2: EC 88 6E        LDD    110,X
  8FB5: E7 F1           STB    [,S++]
  8FB7: E7 F1           STB    [,S++]
  8FB9: E6 62           LDB    2,S
  8FBB: 4F              CLRA
  8FBC: BE F3 72        LDX    $F372
  8FBF: 30 8B           LEAX   D,X
  8FC1: 34 10           PSHS   X
  8FC3: E6 64           LDB    4,S
  8FC5: 4F              CLRA
  8FC6: 8E 42 69        LDX    #$4269
  8FC9: 30 8B           LEAX   D,X
  8FCB: 34 10           PSHS   X
  8FCD: AE 67           LDX    7,S
  8FCF: EC 88 7C        LDD    124,X
  8FD2: E7 F1           STB    [,S++]
  8FD4: E7 F1           STB    [,S++]
  8FD6: E6 61           LDB    1,S
  8FD8: 4F              CLRA
  8FD9: BE F3 6E        LDX    $F36E
  8FDC: 30 8B           LEAX   D,X
  8FDE: 34 10           PSHS   X
  8FE0: E6 63           LDB    3,S
  8FE2: 4F              CLRA
  8FE3: 8E 42 0F        LDX    #$420F
  8FE6: 30 8B           LEAX   D,X
  8FE8: 34 10           PSHS   X
  8FEA: AE 67           LDX    7,S
  8FEC: EC 88 60        LDD    96,X
  8FEF: E7 F1           STB    [,S++]
  8FF1: E7 F1           STB    [,S++]
  8FF3: E6 62           LDB    2,S
  8FF5: 4F              CLRA
  8FF6: BE F3 6E        LDX    $F36E
  8FF9: 30 8B           LEAX   D,X
  8FFB: 34 10           PSHS   X
  8FFD: E6 64           LDB    4,S
  8FFF: 4F              CLRA
  9000: 8E 42 0F        LDX    #$420F
  9003: 30 8B           LEAX   D,X
  9005: 34 10           PSHS   X
  9007: AE 67           LDX    7,S
  9009: EC 88 52        LDD    82,X
  900C: E7 F1           STB    [,S++]
  900E: E7 F1           STB    [,S++]
  9010: E6 61           LDB    1,S
  9012: 86 02           LDA    #$02
  9014: 3D              MUL
  9015: BE F3 70        LDX    $F370
  9018: 30 8B           LEAX   D,X
  901A: 34 10           PSHS   X
  901C: E6 63           LDB    3,S
  901E: 86 04           LDA    #$04
  9020: 3D              MUL
  9021: 8E 41 84        LDX    #$4184
  9024: 30 8B           LEAX   D,X
  9026: EE 65           LDU    5,S
  9028: EC 4C           LDD    12,U
  902A: ED 84           STD    ,X
  902C: ED F1           STD    [,S++]
  902E: E6 61           LDB    1,S
  9030: 86 04           LDA    #$04
  9032: 3D              MUL
  9033: C3 41 84        ADDD   #$4184
  9036: 8E 00 02        LDX    #$0002
  9039: 30 8B           LEAX   D,X
  903B: EE 63           LDU    3,S
  903D: EC C8 10        LDD    16,U
  9040: ED 84           STD    ,X
  9042: E6 62           LDB    2,S
  9044: 86 02           LDA    #$02
  9046: 3D              MUL
  9047: BE F3 70        LDX    $F370
  904A: 30 8B           LEAX   D,X
  904C: 34 10           PSHS   X
  904E: E6 64           LDB    4,S
  9050: 86 04           LDA    #$04
  9052: 3D              MUL
  9053: 8E 41 84        LDX    #$4184
  9056: 30 8B           LEAX   D,X
  9058: EE 65           LDU    5,S
  905A: EC C8 44        LDD    68,U
  905D: ED 84           STD    ,X
  905F: ED F1           STD    [,S++]
  9061: E6 62           LDB    2,S
  9063: 86 04           LDA    #$04
  9065: 3D              MUL
  9066: C3 41 84        ADDD   #$4184
  9069: 8E 00 02        LDX    #$0002
  906C: 30 8B           LEAX   D,X
  906E: EE 63           LDU    3,S
  9070: EC C8 48        LDD    72,U
  9073: ED 84           STD    ,X
  9075: E6 61           LDB    1,S
  9077: 4F              CLRA
  9078: BE F3 76        LDX    $F376
  907B: 30 8B           LEAX   D,X
  907D: C6 80           LDB    #$80
  907F: E7 84           STB    ,X
  9081: E6 61           LDB    1,S
  9083: 86 02           LDA    #$02
  9085: 3D              MUL
  9086: 8E 41 FE        LDX    #$41FE
  9089: 30 8B           LEAX   D,X
  908B: 34 10           PSHS   X
  908D: AE 65           LDX    5,S
  908F: EC 88 1A        LDD    26,X
  9092: E7 F1           STB    [,S++]
  9094: E6 61           LDB    1,S
  9096: 86 02           LDA    #$02
  9098: 3D              MUL
  9099: C3 41 FE        ADDD   #$41FE
  909C: 8E 00 01        LDX    #$0001
  909F: 30 8B           LEAX   D,X
  90A1: 34 10           PSHS   X
  90A3: AE 65           LDX    5,S
  90A5: EC 88 1E        LDD    30,X
  90A8: E7 F1           STB    [,S++]
  90AA: E6 62           LDB    2,S
  90AC: 4F              CLRA
  90AD: BE F3 76        LDX    $F376
  90B0: 30 8B           LEAX   D,X
  90B2: C6 80           LDB    #$80
  90B4: E7 84           STB    ,X
  90B6: E6 62           LDB    2,S
  90B8: 86 02           LDA    #$02
  90BA: 3D              MUL
  90BB: 8E 41 FE        LDX    #$41FE
  90BE: 30 8B           LEAX   D,X
  90C0: 34 10           PSHS   X
  90C2: AE 65           LDX    5,S
  90C4: EC 88 28        LDD    40,X
  90C7: E7 F1           STB    [,S++]
  90C9: E6 62           LDB    2,S
  90CB: 86 02           LDA    #$02
  90CD: 3D              MUL
  90CE: C3 41 FE        ADDD   #$41FE
  90D1: 8E 00 01        LDX    #$0001
  90D4: 30 8B           LEAX   D,X
  90D6: 34 10           PSHS   X
  90D8: AE 65           LDX    5,S
  90DA: EC 88 2C        LDD    44,X
  90DD: E7 F1           STB    [,S++]
  90DF: 6C E4           INC    ,S
  90E1: E6 E4           LDB    ,S
  90E3: C1 02           CMPB   #$02
  90E5: 10 25 FE 7F     LBCS   $8F68
  90E9: 32 65           LEAS   5,S
  90EB: 39              RTS

; -------------------------------------------------------------------------
; load_fpga_bitstream @ $90EC: Shift 2,250-byte Xilinx XC2018 bitstream ($F720..$FFE9) LSB-first to $6000
; -------------------------------------------------------------------------
load_fpga_bitstream:
  90EC: 32 7A           LEAS   -6,S
  90EE: 8E F7 20        LDX    #$F720
  90F1: AF 62           STX    2,S
  90F3: 5F              CLRB
  90F4: 4F              CLRA
  90F5: ED E4           STD    ,S
  90F7: 20 22           BRA    $911B
  90F9: AE 62           LDX    2,S
  90FB: E6 80           LDB    ,X+
  90FD: AF 62           STX    2,S
  90FF: E7 64           STB    4,S
  9101: 6F 65           CLR    5,S
  9103: 20 0A           BRA    $910F
  9105: E6 64           LDB    4,S
  9107: E7 9F F3 66     STB    [$F366]
  910B: 64 64           LSR    4,S
  910D: 6C 65           INC    5,S
  910F: E6 65           LDB    5,S
  9111: C1 08           CMPB   #$08
  9113: 25 F0           BCS    $9105
  9115: 6C 61           INC    1,S
  9117: 26 02           BNE    $911B
  9119: 6C E4           INC    ,S
  911B: EC E4           LDD    ,S
  911D: 10 83 08 CA     CMPD   #$08CA
  9121: 25 D6           BCS    $90F9
  9123: E6 9F F3 38     LDB    [$F338]
  9127: C4 FB           ANDB   #$FB
  9129: E7 9F F3 38     STB    [$F338]
  912D: 32 66           LEAS   6,S
  912F: 39              RTS

; -------------------------------------------------------------------------
; init_cmd_tables @ $9130: Populate 59-opcode Executive IPC dispatch tables ($3F85, $40DF)
; -------------------------------------------------------------------------
init_cmd_tables:
  9130: 32 7E           LEAS   -2,S
  9132: 5F              CLRB
  9133: 4F              CLRA
  9134: ED E4           STD    ,S
  9136: 20 1F           BRA    $9157
  9138: EC E4           LDD    ,S
  913A: 8E 3F 85        LDX    #$3F85               ; IPC_CMD_WORD_COUNTS[60]
  913D: 30 8B           LEAX   D,X
  913F: C6 FF           LDB    #$FF
  9141: E7 84           STB    ,X
  9143: EC E4           LDD    ,S
  9145: 58              ASLB
  9146: 49              ROLA
  9147: 8E 40 DF        LDX    #$40DF               ; IPC_CMD_HANDLERS[60]
  914A: 30 8B           LEAX   D,X
  914C: CE 9F FB        LDU    #$9FFB               ; ipc_helper_clear_status
  914F: EF 84           STU    ,X
  9151: 6C 61           INC    1,S
  9153: 26 02           BNE    $9157
  9155: 6C E4           INC    ,S
  9157: EC E4           LDD    ,S
  9159: 10 83 00 3C     CMPD   #$003C
  915D: 2D D9           BLT    $9138
  915F: C6 03           LDB    #$03
  9161: F7 3F 86        STB    $3F86
  9164: 8E 9C 99        LDX    #$9C99               ; ipc_cmd_01_start_acq
  9167: BF 40 E1        STX    $40E1
  916A: F7 3F 87        STB    $3F87
  916D: 8E A2 54        LDX    #$A254               ; ipc_cmd_02_set_gain
  9170: BF 40 E3        STX    $40E3
  9173: F7 3F 88        STB    $3F88
  9176: 8E A4 79        LDX    #$A479               ; ipc_cmd_03_set_comp_ref
  9179: BF 40 E5        STX    $40E5
  917C: C6 01           LDB    #$01
  917E: F7 3F 89        STB    $3F89
  9181: 8E A1 F2        LDX    #$A1F2               ; ipc_cmd_04_set_strobe
  9184: BF 40 E7        STX    $40E7
  9187: F7 3F 8A        STB    $3F8A
  918A: 8E A0 27        LDX    #$A027               ; ipc_cmd_05_reset_acq
  918D: BF 40 E9        STX    $40E9
  9190: C6 06           LDB    #$06
  9192: F7 3F 8B        STB    $3F8B
  9195: 8E A0 83        LDX    #$A083               ; ipc_cmd_06_config_ch
  9198: BF 40 EB        STX    $40EB
  919B: C6 08           LDB    #$08
  919D: F7 3F 8C        STB    $3F8C
  91A0: 8E A1 68        LDX    #$A168               ; ipc_cmd_07_config_meas
  91A3: BF 40 ED        STX    $40ED
  91A6: C6 01           LDB    #$01
  91A8: F7 3F 8D        STB    $3F8D
  91AB: 8E 9C 4E        LDX    #$9C4E               ; ipc_cmd_08_stop_acq
  91AE: BF 40 EF        STX    $40EF
  91B1: C6 02           LDB    #$02
  91B3: F7 3F 8E        STB    $3F8E
  91B6: 8E BA 06        LDX    #$BA06               ; ipc_cmd_09_read_status
  91B9: BF 40 F1        STX    $40F1
  91BC: C6 03           LDB    #$03
  91BE: F7 3F 8F        STB    $3F8F
  91C1: 8E A2 27        LDX    #$A227               ; ipc_cmd_0A_set_input_mux
  91C4: BF 40 F3        STX    $40F3
  91C7: F7 3F 90        STB    $3F90
  91CA: 8E A4 F9        LDX    #$A4F9               ; ipc_cmd_0B_set_filter_slope
  91CD: BF 40 F5        STX    $40F5
  91D0: F7 3F 91        STB    $3F91
  91D3: 8E A3 C0        LDX    #$A3C0               ; ipc_cmd_0C_set_sig_offset
  91D6: BF 40 F7        STX    $40F7
  91D9: F7 3F 92        STB    $3F92
  91DC: 8E B6 92        LDX    #$B692               ; ipc_cmd_0D_sync_heads
  91DF: BF 40 F9        STX    $40F9
  91E2: F7 3F 93        STB    $3F93
  91E5: 8E B3 4F        LDX    #$B34F               ; ipc_cmd_0E_cal_mode_on
  91E8: BF 40 FB        STX    $40FB
  91EB: F7 3F 94        STB    $3F94
  91EE: 8E B3 5E        LDX    #$B35E               ; ipc_cmd_0F_cal_mode_off
  91F1: BF 40 FD        STX    $40FD
  91F4: C6 04           LDB    #$04
  91F6: F7 3F 95        STB    $3F95
  91F9: 8E B7 D2        LDX    #$B7D2               ; ipc_cmd_10_set_cal_src
  91FC: BF 40 FF        STX    $40FF
  91FF: C6 03           LDB    #$03
  9201: F7 3F 96        STB    $3F96
  9204: 8E A7 41        LDX    #$A741               ; ipc_cmd_11_read_head_eeprom
  9207: BF 41 01        STX    $4101
  920A: F7 3F 97        STB    $3F97
  920D: 8E A8 0A        LDX    #$A80A               ; ipc_cmd_12_write_head_eeprom
  9210: BF 41 03        STX    $4103
  9213: C6 04           LDB    #$04
  9215: F7 3F 98        STB    $3F98
  9218: 8E A8 C2        LDX    #$A8C2               ; ipc_cmd_13_verify_head_eeprom
  921B: BF 41 05        STX    $4105
  921E: C6 03           LDB    #$03
  9220: F7 3F 99        STB    $3F99
  9223: 8E A9 76        LDX    #$A976               ; ipc_cmd_14_eeprom_ewen
  9226: BF 41 07        STX    $4107
  9229: F7 3F 9A        STB    $3F9A
  922C: 8E A9 92        LDX    #$A992               ; ipc_cmd_15_eeprom_ewds
  922F: BF 41 09        STX    $4109
  9232: F7 3F 9B        STB    $3F9B
  9235: 8E A5 54        LDX    #$A554               ; ipc_cmd_16_set_head_ctrl
  9238: BF 41 0B        STX    $410B
  923B: F7 3F 9C        STB    $3F9C
  923E: 8E A6 17        LDX    #$A617               ; ipc_cmd_17_head_func_4
  9241: BF 41 0D        STX    $410D
  9244: F7 3F 9D        STB    $3F9D
  9247: 8E A5 C7        LDX    #$A5C7               ; ipc_cmd_18_head_func_1
  924A: BF 41 0F        STX    $410F
  924D: F7 3F 9E        STB    $3F9E
  9250: 8E A6 31        LDX    #$A631               ; ipc_cmd_19_head_func_5
  9253: BF 41 11        STX    $4111
  9256: F7 3F 9F        STB    $3F9F
  9259: 8E A5 FD        LDX    #$A5FD               ; ipc_cmd_1A_head_func_3
  925C: BF 41 13        STX    $4113
  925F: F7 3F A0        STB    $3FA0
  9262: 8E A5 E1        LDX    #$A5E1               ; ipc_cmd_1B_head_func_2
  9265: BF 41 15        STX    $4115
  9268: F7 3F A1        STB    $3FA1
  926B: 8E A9 AC        LDX    #$A9AC               ; ipc_cmd_1C_read_diag_adc
  926E: BF 41 17        STX    $4117
  9271: F7 3F A2        STB    $3FA2
  9274: 8E AA 6D        LDX    #$AA6D               ; ipc_cmd_1D_set_misc_analog
  9277: BF 41 19        STX    $4119
  927A: F7 3F A3        STB    $3FA3
  927D: 8E AA 93        LDX    #$AA93               ; ipc_cmd_1E_set_board_ctrl
  9280: BF 41 1B        STX    $411B
  9283: F7 3F A4        STB    $3FA4
  9286: 8E A6 4B        LDX    #$A64B               ; ipc_cmd_1F_head_dac_cfg
  9289: BF 41 1D        STX    $411D
  928C: F7 3F A5        STB    $3FA5
  928F: 8E A3 4A        LDX    #$A34A               ; ipc_cmd_20_set_var_gain
  9292: BF 41 1F        STX    $411F
  9295: C6 02           LDB    #$02
  9297: F7 3F A6        STB    $3FA6
  929A: 8E A3 ED        LDX    #$A3ED               ; ipc_cmd_21_set_oscor
  929D: BF 41 21        STX    $4121
  92A0: C6 03           LDB    #$03
  92A2: F7 3F A7        STB    $3FA7
  92A5: 8E 9D A8        LDX    #$9DA8               ; ipc_cmd_22_set_acq_mode
  92A8: BF 41 23        STX    $4123
  92AB: C6 04           LDB    #$04
  92AD: F7 3F A8        STB    $3FA8
  92B0: 8E A0 11        LDX    #$A011               ; ipc_cmd_23_set_int_mask
  92B3: BF 41 25        STX    $4125
  92B6: C6 02           LDB    #$02
  92B8: F7 3F A9        STB    $3FA9
  92BB: 8E B1 CF        LDX    #$B1CF               ; ipc_cmd_24_run_cal
  92BE: BF 41 27        STX    $4127
  92C1: 7F 3F AA        CLR    $3FAA
  92C4: 8E 96 29        LDX    #$9629               ; fatal_blink_leds
  92C7: BF 41 29        STX    $4129
  92CA: C6 01           LDB    #$01
  92CC: F7 3F AB        STB    $3FAB
  92CF: 8E 86 43        LDX    #$8643               ; far_diag_ipc_dispatch
  92D2: BF 41 2B        STX    $412B
  92D5: C6 10           LDB    #$10
  92D7: F7 3F AC        STB    $3FAC
  92DA: BF 41 2D        STX    $412D
  92DD: C6 02           LDB    #$02
  92DF: F7 3F AD        STB    $3FAD
  92E2: BF 41 2F        STX    $412F
  92E5: C6 01           LDB    #$01
  92E7: F7 3F AE        STB    $3FAE
  92EA: BF 41 31        STX    $4131
  92ED: F7 3F AF        STB    $3FAF
  92F0: BF 41 33        STX    $4133
  92F3: F7 3F B0        STB    $3FB0
  92F6: BF 41 35        STX    $4135
  92F9: F7 3F B1        STB    $3FB1
  92FC: BF 41 37        STX    $4137
  92FF: C6 02           LDB    #$02
  9301: F7 3F B2        STB    $3FB2
  9304: BF 41 39        STX    $4139
  9307: C6 03           LDB    #$03
  9309: F7 3F B3        STB    $3FB3
  930C: BF 41 3B        STX    $413B
  930F: C6 01           LDB    #$01
  9311: F7 3F B4        STB    $3FB4
  9314: BF 41 3D        STX    $413D
  9317: F7 3F B5        STB    $3FB5
  931A: BF 41 3F        STX    $413F
  931D: F7 3F B6        STB    $3FB6
  9320: BF 41 41        STX    $4141
  9323: F7 3F B7        STB    $3FB7
  9326: BF 41 43        STX    $4143
  9329: C6 03           LDB    #$03
  932B: F7 3F B8        STB    $3FB8
  932E: BF 41 45        STX    $4145
  9331: C6 02           LDB    #$02
  9333: F7 3F B9        STB    $3FB9
  9336: BF 41 47        STX    $4147
  9339: F7 3F BA        STB    $3FBA
  933C: BF 41 49        STX    $4149
  933F: C6 03           LDB    #$03
  9341: F7 3F BB        STB    $3FBB
  9344: BF 41 4B        STX    $414B
  9347: C6 02           LDB    #$02
  9349: F7 3F BC        STB    $3FBC
  934C: BF 41 4D        STX    $414D
  934F: C6 03           LDB    #$03
  9351: F7 3F BD        STB    $3FBD
  9354: BF 41 4F        STX    $414F
  9357: C6 02           LDB    #$02
  9359: F7 3F BE        STB    $3FBE
  935C: BF 41 51        STX    $4151
  935F: C6 03           LDB    #$03
  9361: F7 3F BF        STB    $3FBF
  9364: BF 41 53        STX    $4153
  9367: C6 0B           LDB    #$0B
  9369: F7 3F C0        STB    $3FC0
  936C: BF 41 55        STX    $4155
  936F: CC 00 01        LDD    #$0001
  9372: ED E4           STD    ,S
  9374: 20 25           BRA    $939B
  9376: EC E4           LDD    ,S
  9378: 8E 3F 85        LDX    #$3F85               ; IPC_CMD_WORD_COUNTS[60]
  937B: E6 8B           LDB    D,X
  937D: C1 FF           CMPB   #$FF
  937F: 27 0F           BEQ    $9390
  9381: EC E4           LDD    ,S
  9383: 58              ASLB
  9384: 49              ROLA
  9385: 8E 40 DF        LDX    #$40DF               ; IPC_CMD_HANDLERS[60]
  9388: EC 8B           LDD    D,X
  938A: 10 83 9F FB     CMPD   #$9FFB               ; ipc_helper_clear_status
  938E: 26 05           BNE    $9395
  9390: EC E4           LDD    ,S
  9392: 32 62           LEAS   2,S
  9394: 39              RTS
  9395: 6C 61           INC    1,S
  9397: 26 02           BNE    $939B
  9399: 6C E4           INC    ,S
  939B: EC E4           LDD    ,S
  939D: 10 83 00 3C     CMPD   #$003C
  93A1: 2D D3           BLT    $9376
  93A3: 5F              CLRB
  93A4: 4F              CLRA
  93A5: 32 62           LEAS   2,S
  93A7: 39              RTS

; -------------------------------------------------------------------------
; init_cal_state @ $93A8: Initialize calibration state flags and channel descriptors
; -------------------------------------------------------------------------
init_cal_state:
  93A8: 32 7F           LEAS   -1,S
  93AA: C6 01           LDB    #$01
  93AC: F7 42 1C        STB    $421C
  93AF: 7F 41 57        CLR    $4157
  93B2: 6F E4           CLR    ,S
  93B4: 20 5B           BRA    $9411
  93B6: E6 E4           LDB    ,S
  93B8: 86 02           LDA    #$02
  93BA: 3D              MUL
  93BB: 8E 3F 81        LDX    #$3F81
  93BE: 30 8B           LEAX   D,X
  93C0: FC F3 0E        LDD    $F30E
  93C3: ED 84           STD    ,X
  93C5: E6 E4           LDB    ,S
  93C7: 4F              CLRA
  93C8: 8E 41 6A        LDX    #$416A
  93CB: 30 8B           LEAX   D,X
  93CD: 6F 84           CLR    ,X
  93CF: E6 E4           LDB    ,S
  93D1: 4F              CLRA
  93D2: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  93D5: 30 8B           LEAX   D,X
  93D7: 6F 84           CLR    ,X
  93D9: E6 E4           LDB    ,S
  93DB: 4F              CLRA
  93DC: 8E 42 0A        LDX    #$420A
  93DF: 30 8B           LEAX   D,X
  93E1: 6F 84           CLR    ,X
  93E3: E6 E4           LDB    ,S
  93E5: 4F              CLRA
  93E6: 8E 42 0C        LDX    #$420C
  93E9: 30 8B           LEAX   D,X
  93EB: 6F 84           CLR    ,X
  93ED: E6 E4           LDB    ,S
  93EF: 4F              CLRA
  93F0: 8E 41 A6        LDX    #$41A6
  93F3: 30 8B           LEAX   D,X
  93F5: 6F 84           CLR    ,X
  93F7: E6 E4           LDB    ,S
  93F9: 4F              CLRA
  93FA: 8E 3F 7A        LDX    #$3F7A
  93FD: 30 8B           LEAX   D,X
  93FF: 6F 84           CLR    ,X
  9401: E6 E4           LDB    ,S
  9403: 86 02           LDA    #$02
  9405: 3D              MUL
  9406: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  9409: 30 8B           LEAX   D,X
  940B: 5F              CLRB
  940C: 4F              CLRA
  940D: ED 84           STD    ,X
  940F: 6C E4           INC    ,S
  9411: E6 E4           LDB    ,S
  9413: C1 01           CMPB   #$01
  9415: 23 9F           BLS    $93B6
  9417: 32 61           LEAS   1,S
  9419: 39              RTS

; -------------------------------------------------------------------------
; apply_cal_constants @ $941A: Apply calibration constants to channel DACs
; -------------------------------------------------------------------------
apply_cal_constants:
  941A: 34 04           PSHS   B
  941C: 32 71           LEAS   -15,S
  941E: FC F3 12        LDD    $F312
  9421: 10 A3 E8 12     CMPD   18,S
  9425: 2D 23           BLT    $944A
  9427: E6 E8 15        LDB    21,S
  942A: 27 0F           BEQ    $943B
  942C: E6 6F           LDB    15,S
  942E: 86 06           LDA    #$06
  9430: 3D              MUL
  9431: 8E 42 6D        LDX    #$426D
  9434: E6 8B           LDB    D,X
  9436: 4F              CLRA
  9437: 32 E8 10        LEAS   16,S
  943A: 39              RTS
  943B: E6 6F           LDB    15,S
  943D: 86 06           LDA    #$06
  943F: 3D              MUL
  9440: 8E 41 78        LDX    #$4178
  9443: E6 8B           LDB    D,X
  9445: 4F              CLRA
  9446: 32 E8 10        LEAS   16,S
  9449: 39              RTS
  944A: FC F3 1C        LDD    $F31C
  944D: 10 A3 E8 12     CMPD   18,S
  9451: 2E 2D           BGT    $9480
  9453: E6 E8 15        LDB    21,S
  9456: 27 14           BEQ    $946C
  9458: E6 6F           LDB    15,S
  945A: 86 06           LDA    #$06
  945C: 3D              MUL
  945D: C3 42 6D        ADDD   #$426D
  9460: 8E 00 05        LDX    #$0005
  9463: 30 8B           LEAX   D,X
  9465: E6 84           LDB    ,X
  9467: 4F              CLRA
  9468: 32 E8 10        LEAS   16,S
  946B: 39              RTS
  946C: E6 6F           LDB    15,S
  946E: 86 06           LDA    #$06
  9470: 3D              MUL
  9471: C3 41 78        ADDD   #$4178
  9474: 8E 00 05        LDX    #$0005
  9477: 30 8B           LEAX   D,X
  9479: E6 84           LDB    ,X
  947B: 4F              CLRA
  947C: 32 E8 10        LEAS   16,S
  947F: 39              RTS
  9480: C6 01           LDB    #$01
  9482: E7 6E           STB    14,S
  9484: 20 14           BRA    $949A
  9486: E6 6E           LDB    14,S
  9488: 86 02           LDA    #$02
  948A: 3D              MUL
  948B: 8E F3 12        LDX    #$F312
  948E: EC 8B           LDD    D,X
  9490: 10 A3 E8 12     CMPD   18,S
  9494: 2D 02           BLT    $9498
  9496: 20 08           BRA    $94A0
  9498: 6C 6E           INC    14,S
  949A: E6 6E           LDB    14,S
  949C: C1 06           CMPB   #$06
  949E: 25 E6           BCS    $9486
  94A0: E6 6E           LDB    14,S
  94A2: 86 02           LDA    #$02
  94A4: 3D              MUL
  94A5: 8E F3 12        LDX    #$F312
  94A8: EC 8B           LDD    D,X
  94AA: 10 A3 E8 12     CMPD   18,S
  94AE: 26 37           BNE    $94E7
  94B0: E6 E8 15        LDB    21,S
  94B3: 27 19           BEQ    $94CE
  94B5: E6 6E           LDB    14,S
  94B7: 4F              CLRA
  94B8: 34 06           PSHS   A,B
  94BA: E6 E8 11        LDB    17,S
  94BD: 86 06           LDA    #$06
  94BF: 3D              MUL
  94C0: C3 42 6D        ADDD   #$426D
  94C3: E3 E1           ADDD   ,S++
  94C5: 1F 01           TFR    D,X
  94C7: E6 84           LDB    ,X
  94C9: 4F              CLRA
  94CA: 32 E8 10        LEAS   16,S
  94CD: 39              RTS
  94CE: E6 6E           LDB    14,S
  94D0: 4F              CLRA
  94D1: 34 06           PSHS   A,B
  94D3: E6 E8 11        LDB    17,S
  94D6: 86 06           LDA    #$06
  94D8: 3D              MUL
  94D9: C3 41 78        ADDD   #$4178
  94DC: E3 E1           ADDD   ,S++
  94DE: 1F 01           TFR    D,X
  94E0: E6 84           LDB    ,X
  94E2: 4F              CLRA
  94E3: 32 E8 10        LEAS   16,S
  94E6: 39              RTS
  94E7: E6 6E           LDB    14,S
  94E9: 86 02           LDA    #$02
  94EB: 3D              MUL
  94EC: 8E F3 10        LDX    #$F310
  94EF: EC 8B           LDD    D,X
  94F1: ED E4           STD    ,S
  94F3: E6 6E           LDB    14,S
  94F5: 86 02           LDA    #$02
  94F7: 3D              MUL
  94F8: 8E F3 12        LDX    #$F312
  94FB: EC 8B           LDD    D,X
  94FD: ED 62           STD    2,S
  94FF: E6 E8 15        LDB    21,S
  9502: 27 30           BEQ    $9534
  9504: E6 6F           LDB    15,S
  9506: 86 06           LDA    #$06
  9508: 3D              MUL
  9509: 34 06           PSHS   A,B
  950B: E6 E8 10        LDB    16,S
  950E: 4F              CLRA
  950F: C3 42 6C        ADDD   #$426C
  9512: E3 E1           ADDD   ,S++
  9514: 1F 01           TFR    D,X
  9516: E6 84           LDB    ,X
  9518: 4F              CLRA
  9519: ED 66           STD    6,S
  951B: E6 6E           LDB    14,S
  951D: 4F              CLRA
  951E: 34 06           PSHS   A,B
  9520: E6 E8 11        LDB    17,S
  9523: 86 06           LDA    #$06
  9525: 3D              MUL
  9526: C3 42 6D        ADDD   #$426D
  9529: E3 E1           ADDD   ,S++
  952B: 1F 01           TFR    D,X
  952D: E6 84           LDB    ,X
  952F: 4F              CLRA
  9530: ED 68           STD    8,S
  9532: 20 2E           BRA    $9562
  9534: E6 6F           LDB    15,S
  9536: 86 06           LDA    #$06
  9538: 3D              MUL
  9539: 34 06           PSHS   A,B
  953B: E6 E8 10        LDB    16,S
  953E: 4F              CLRA
  953F: C3 41 77        ADDD   #$4177
  9542: E3 E1           ADDD   ,S++
  9544: 1F 01           TFR    D,X
  9546: E6 84           LDB    ,X
  9548: 4F              CLRA
  9549: ED 66           STD    6,S
  954B: E6 6E           LDB    14,S
  954D: 4F              CLRA
  954E: 34 06           PSHS   A,B
  9550: E6 E8 11        LDB    17,S
  9553: 86 06           LDA    #$06
  9555: 3D              MUL
  9556: C3 41 78        ADDD   #$4178
  9559: E3 E1           ADDD   ,S++
  955B: 1F 01           TFR    D,X
  955D: E6 84           LDB    ,X
  955F: 4F              CLRA
  9560: ED 68           STD    8,S
  9562: EC 62           LDD    2,S
  9564: A3 E4           SUBD   ,S
  9566: ED 64           STD    4,S
  9568: EC 68           LDD    8,S
  956A: A3 66           SUBD   6,S
  956C: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  956F: 34 06           PSHS   A,B
  9571: 34 40           PSHS   U
  9573: EC E8 16        LDD    22,S
  9576: A3 64           SUBD   4,S
  9578: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  957B: BD F0 F6        JSR    $F0F6                ; -> crt_b0_F0F6
  957E: ED 6C           STD    12,S
  9580: EF 6A           STU    10,S
  9582: EC 66           LDD    6,S
  9584: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  9587: 34 06           PSHS   A,B
  9589: 34 40           PSHS   U
  958B: EC 68           LDD    8,S
  958D: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  9590: 34 06           PSHS   A,B
  9592: 34 40           PSHS   U
  9594: EC 6C           LDD    12,S
  9596: 47              ASRA
  9597: 56              RORB
  9598: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  959B: 30 E8 12        LEAX   18,S
  959E: BD EF 40        JSR    $EF40                ; -> crt_b0_EF40
  95A1: BD EF DB        JSR    $EFDB                ; -> crt_b0_EFDB
  95A4: BD EF 30        JSR    $EF30                ; -> crt_b0_EF30
  95A7: 4F              CLRA
  95A8: 32 E8 10        LEAS   16,S
  95AB: 39              RTS

; -------------------------------------------------------------------------
; compute_dac_code @ $95AC: Compute 16-bit DAC code from float offset/slope
; -------------------------------------------------------------------------
compute_dac_code:
  95AC: 34 06           PSHS   A,B
  95AE: 32 78           LEAS   -8,S
  95B0: EC 68           LDD    8,S
  95B2: 34 06           PSHS   A,B
  95B4: 58              ASLB
  95B5: 49              ROLA
  95B6: 58              ASLB
  95B7: 49              ROLA
  95B8: E3 E1           ADDD   ,S++
  95BA: 58              ASLB
  95BB: 49              ROLA
  95BC: 58              ASLB
  95BD: 49              ROLA
  95BE: CE 00 00        LDU    #$0000
  95C1: ED 66           STD    6,S
  95C3: EF 64           STU    4,S
  95C5: EC 6C           LDD    12,S
  95C7: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  95CA: 34 06           PSHS   A,B
  95CC: 34 40           PSHS   U
  95CE: EC 6A           LDD    10,S
  95D0: EE 68           LDU    8,S
  95D2: BD EF 30        JSR    $EF30                ; -> crt_b0_EF30
  95D5: 34 06           PSHS   A,B
  95D7: 34 40           PSHS   U
  95D9: EC E8 12        LDD    18,S
  95DC: CE 00 00        LDU    #$0000
  95DF: 34 06           PSHS   A,B
  95E1: 34 40           PSHS   U
  95E3: EC 6E           LDD    14,S
  95E5: EE 6C           LDU    12,S
  95E7: BD F1 B4        JSR    $F1B4                ; -> crt_b0_F1B4
  95EA: 00 00 00 01     FCB    $00,$00,$00,$01      ; inline literal: float=1.4013e-45 (0x00000001)
  95EE: BD F0 F6        JSR    $F0F6                ; -> crt_b0_F0F6
  95F1: BD EF FD        JSR    $EFFD                ; -> crt_b0_EFFD
  95F4: 00 00 00 FF     FCB    $00,$00,$00,$FF      ; inline literal: float=3.57331e-43 (0x000000FF)
  95F8: BD F1 F6        JSR    $F1F6                ; -> crt_b0_F1F6
  95FB: ED 62           STD    2,S
  95FD: EF E4           STU    ,S
  95FF: BD EF 55        JSR    $EF55                ; -> crt_b0_EF55
  9602: FF FF E0 C0     FCB    $FF,$FF,$E0,$C0      ; inline literal: float=nan (0xFFFFE0C0)
  9606: 2E 06           BGT    $960E
  9608: CC E0 C0        LDD    #$E0C0
  960B: 32 6A           LEAS   10,S
  960D: 39              RTS
  960E: EC 62           LDD    2,S
  9610: EE E4           LDU    ,S
  9612: BD EF 55        JSR    $EF55                ; -> crt_b0_EF55
  9615: 00 00 1F 40     FCB    $00,$00,$1F,$40      ; inline literal: float=1.12104e-41 (0x00001F40)
  9619: 2D 06           BLT    $9621
  961B: CC E0 C0        LDD    #$E0C0
  961E: 32 6A           LEAS   10,S
  9620: 39              RTS
  9621: EC 62           LDD    2,S
  9623: 32 6A           LEAS   10,S
  9625: 39              RTS

; -------------------------------------------------------------------------
; noop_handler @ $9626: No-op command handler (RTS)
; -------------------------------------------------------------------------
noop_handler:
  9626: 8D 01           BSR    $9629                ; -> fatal_blink_leds
  9628: 39              RTS

; -------------------------------------------------------------------------
; fatal_blink_leds @ $9629: Fatal error trap: toggle all 8 LEDs ($6810) forever
; -------------------------------------------------------------------------
fatal_blink_leds:
  9629: 32 7E           LEAS   -2,S
  962B: 6F 9F F3 64     CLR    [$F364]
  962F: 5F              CLRB
  9630: 4F              CLRA
  9631: ED E4           STD    ,S
  9633: 20 06           BRA    $963B
  9635: 6C 61           INC    1,S
  9637: 26 02           BNE    $963B
  9639: 6C E4           INC    ,S
  963B: EC E4           LDD    ,S
  963D: 10 83 27 10     CMPD   #$2710
  9641: 2D F2           BLT    $9635
  9643: C6 FF           LDB    #$FF
  9645: E7 9F F3 64     STB    [$F364]
  9649: 5F              CLRB
  964A: 4F              CLRA
  964B: ED E4           STD    ,S
  964D: 20 06           BRA    $9655
  964F: 6C 61           INC    1,S
  9651: 26 02           BNE    $9655
  9653: 6C E4           INC    ,S
  9655: EC E4           LDD    ,S
  9657: 10 83 27 10     CMPD   #$2710
  965B: 2D F2           BLT    $964F
  965D: 20 CC           BRA    $962B

; -------------------------------------------------------------------------
; scale_and_clamp_dac @ $965F: Scale float voltage to clamped 12/16-bit DAC value
; -------------------------------------------------------------------------
scale_and_clamp_dac:
  965F: 34 04           PSHS   B
  9661: 32 E8 E9        LEAS   -23,S
  9664: E6 E8 1F        LDB    31,S
  9667: 27 0D           BEQ    $9676
  9669: E6 E8 17        LDB    23,S
  966C: 86 10           LDA    #$10
  966E: 3D              MUL
  966F: C3 41 A8        ADDD   #$41A8
  9672: ED 68           STD    8,S
  9674: 20 0B           BRA    $9681
  9676: E6 E8 17        LDB    23,S
  9679: 86 10           LDA    #$10
  967B: 3D              MUL
  967C: C3 3C F4        ADDD   #$3CF4
  967F: ED 68           STD    8,S
  9681: 6F E8 16        CLR    22,S
  9684: 20 1B           BRA    $96A1
  9686: E6 E8 16        LDB    22,S
  9689: 86 04           LDA    #$04
  968B: 3D              MUL
  968C: AE 68           LDX    8,S
  968E: 30 8B           LEAX   D,X
  9690: EC 02           LDD    2,X
  9692: EE 84           LDU    ,X
  9694: 30 E8 1A        LEAX   26,S
  9697: BD EA 5C        JSR    $EA5C                ; -> crt_b0_EA5C
  969A: 2D 02           BLT    $969E
  969C: 20 0A           BRA    $96A8
  969E: 6C E8 16        INC    22,S
  96A1: E6 E8 16        LDB    22,S
  96A4: C1 04           CMPB   #$04
  96A6: 25 DE           BCS    $9686
  96A8: E6 E8 16        LDB    22,S
  96AB: 26 05           BNE    $96B2
  96AD: C6 01           LDB    #$01
  96AF: E7 E8 16        STB    22,S
  96B2: E6 E8 16        LDB    22,S
  96B5: C1 04           CMPB   #$04
  96B7: 26 03           BNE    $96BC
  96B9: 6A E8 16        DEC    22,S
  96BC: E6 E8 16        LDB    22,S
  96BF: 86 04           LDA    #$04
  96C1: 3D              MUL
  96C2: E3 68           ADDD   8,S
  96C4: 8E FF FC        LDX    #$FFFC
  96C7: 30 8B           LEAX   D,X
  96C9: EC 02           LDD    2,X
  96CB: EE 84           LDU    ,X
  96CD: ED 6C           STD    12,S
  96CF: EF 6A           STU    10,S
  96D1: E6 E8 16        LDB    22,S
  96D4: 86 04           LDA    #$04
  96D6: 3D              MUL
  96D7: AE 68           LDX    8,S
  96D9: 30 8B           LEAX   D,X
  96DB: EC 02           LDD    2,X
  96DD: EE 84           LDU    ,X
  96DF: ED E8 10        STD    16,S
  96E2: EF 6E           STU    14,S
  96E4: E6 E8 16        LDB    22,S
  96E7: 86 02           LDA    #$02
  96E9: 3D              MUL
  96EA: 8E F3 1C        LDX    #$F31C
  96ED: EC 8B           LDD    D,X
  96EF: ED E4           STD    ,S
  96F1: E6 E8 16        LDB    22,S
  96F4: 86 02           LDA    #$02
  96F6: 3D              MUL
  96F7: 8E F3 1E        LDX    #$F31E
  96FA: EC 8B           LDD    D,X
  96FC: ED 62           STD    2,S
  96FE: EC E8 10        LDD    16,S
  9701: EE 6E           LDU    14,S
  9703: 30 6A           LEAX   10,S
  9705: BD E8 CE        JSR    $E8CE                ; -> crt_b0_E8CE
  9708: ED E8 14        STD    20,S
  970B: EF E8 12        STU    18,S
  970E: EC 62           LDD    2,S
  9710: A3 E4           SUBD   ,S
  9712: ED 64           STD    4,S
  9714: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  9717: 34 06           PSHS   A,B
  9719: 34 40           PSHS   U
  971B: EC E8 20        LDD    32,S
  971E: EE E8 1E        LDU    30,S
  9721: 30 6E           LEAX   14,S
  9723: BD E8 CE        JSR    $E8CE                ; -> crt_b0_E8CE
  9726: BD ED 7A        JSR    $ED7A                ; -> crt_b0_ED7A
  9729: 30 E8 12        LEAX   18,S
  972C: BD EA CA        JSR    $EACA                ; -> crt_b0_EACA
  972F: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  9732: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  9736: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  9739: E3 E4           ADDD   ,S
  973B: ED 66           STD    6,S
  973D: 10 83 00 00     CMPD   #$0000
  9741: 2D 06           BLT    $9749
  9743: 10 83 0F FA     CMPD   #$0FFA
  9747: 2F 19           BLE    $9762
  9749: CC 00 08        LDD    #$0008
  974C: CE 00 00        LDU    #$0000
  974F: 34 06           PSHS   A,B
  9751: 34 40           PSHS   U
  9753: E6 E8 1B        LDB    27,S
  9756: 4F              CLRA
  9757: 17 00 82        LBSR   $97DC                ; -> clear_channel_error
  975A: 32 64           LEAS   4,S
  975C: 5F              CLRB
  975D: 4F              CLRA
  975E: 32 E8 18        LEAS   24,S
  9761: 39              RTS
  9762: EC 66           LDD    6,S
  9764: 32 E8 18        LEAS   24,S
  9767: 39              RTS

; -------------------------------------------------------------------------
; check_channel_bounds @ $9768: Validate channel index and mode bounds
; -------------------------------------------------------------------------
check_channel_bounds:
  9768: 34 06           PSHS   A,B
  976A: EC E4           LDD    ,S
  976C: 84 00           ANDA   #$00
  976E: C4 0F           ANDB   #$0F
  9770: ED E4           STD    ,S
  9772: CC 00 01        LDD    #$0001
  9775: AE E4           LDX    ,S
  9777: 27 06           BEQ    $977F
  9779: 58              ASLB
  977A: 49              ROLA
  977B: 30 1F           LEAX   -1,X
  977D: 26 FA           BNE    $9779
  977F: 32 62           LEAS   2,S
  9781: 39              RTS

; -------------------------------------------------------------------------
; update_head_status_word @ $9782: Update sampling head status bits in mailbox
; -------------------------------------------------------------------------
update_head_status_word:
  9782: 34 06           PSHS   A,B
  9784: 32 7F           LEAS   -1,S
  9786: CC 00 50        LDD    #$0050
  9789: BD 81 26        JSR    $8126                ; -> set_cc_reg
  978C: E7 E4           STB    ,S
  978E: FC 40 DC        LDD    $40DC                ; PENDING_STATUS_WORD
  9791: AA 61           ORA    1,S
  9793: EA 62           ORB    2,S
  9795: FD 40 DC        STD    $40DC                ; PENDING_STATUS_WORD
  9798: EC 65           LDD    5,S
  979A: B4 3D 75        ANDA   $3D75                ; EXEC_INT_ENABLE_MASK
  979D: F4 3D 76        ANDB   $3D76
  97A0: ED 7E           STD    -2,S
  97A2: 27 08           BEQ    $97AC
  97A4: F6 2B A7        LDB    $2BA7                ; MAILBOX.exec_irq_pending
  97A7: CA 01           ORB    #$01
  97A9: F7 2B A7        STB    $2BA7                ; MAILBOX.exec_irq_pending
  97AC: 17 03 12        LBSR   $9AC1                ; -> ipc_flush_status
  97AF: E6 E4           LDB    ,S
  97B1: 4F              CLRA
  97B2: BD 81 26        JSR    $8126                ; -> set_cc_reg
  97B5: 32 63           LEAS   3,S
  97B7: 39              RTS

; -------------------------------------------------------------------------
; service_deferred_tasks @ $97B8: Service deferred FIRQ/background acquisition tasks
; -------------------------------------------------------------------------
service_deferred_tasks:
  97B8: E6 9F F3 3A     LDB    [$F33A]
  97BC: C4 80           ANDB   #$80
  97BE: C1 00           CMPB   #$00
  97C0: 27 0D           BEQ    $97CF
  97C2: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  97C5: 84 00           ANDA   #$00
  97C7: C4 20           ANDB   #$20
  97C9: 10 83 00 00     CMPD   #$0000
  97CD: 26 0C           BNE    $97DB
  97CF: F6 41 68        LDB    $4168                ; HEAD_SENSE_DEBOUNCED
  97D2: F7 2A 60        STB    $2A60                ; ACQM_MAILBOX.head_status_delta
  97D5: F6 41 69        LDB    $4169                ; HEAD_SENSE_PREV
  97D8: F7 2A 61        STB    $2A61                ; ACQM_MAILBOX.head_status_cur
  97DB: 39              RTS

; -------------------------------------------------------------------------
; clear_channel_error @ $97DC: Clear per-channel error flag in mailbox
; -------------------------------------------------------------------------
clear_channel_error:
  97DC: 34 04           PSHS   B
  97DE: E6 E4           LDB    ,S
  97E0: 86 04           LDA    #$04
  97E2: 3D              MUL
  97E3: 8E 2B 92        LDX    #$2B92               ; ACQM_MAILBOX.ch_err_words[4]
  97E6: 30 8B           LEAX   D,X
  97E8: 34 10           PSHS   X
  97EA: EC 67           LDD    7,S
  97EC: EE 65           LDU    5,S
  97EE: 35 10           PULS   X
  97F0: BD F1 96        JSR    $F196                ; -> crt_b0_F196
  97F3: CC 00 01        LDD    #$0001
  97F6: 34 06           PSHS   A,B
  97F8: CC 00 02        LDD    #$0002
  97FB: 8D 85           BSR    $9782                ; -> update_head_status_word
  97FD: 32 62           LEAS   2,S
  97FF: 32 61           LEAS   1,S
  9801: 39              RTS

; -------------------------------------------------------------------------
; set_channel_error @ $9802: Record channel error code and notify Executive
; -------------------------------------------------------------------------
set_channel_error:
  9802: 34 04           PSHS   B
  9804: 32 76           LEAS   -10,S
  9806: E6 6A           LDB    10,S
  9808: 86 0B           LDA    #$0B
  980A: 3D              MUL
  980B: C3 3D 18        ADDD   #$3D18
  980E: ED E4           STD    ,S
  9810: E6 6E           LDB    14,S
  9812: BD EE AA        JSR    $EEAA                ; -> crt_b0_EEAA
  9815: 34 06           PSHS   A,B
  9817: 34 40           PSHS   U
  9819: CC 00 00        LDD    #$0000
  981C: CE 43 48        LDU    #$4348
  981F: BD EA B8        JSR    $EAB8                ; -> crt_b0_EAB8
  9822: ED 64           STD    4,S
  9824: EF 62           STU    2,S
  9826: E6 6E           LDB    14,S
  9828: C1 14           CMPB   #$14
  982A: 24 37           BCC    $9863
  982C: 5F              CLRB
  982D: 4F              CLRA
  982E: 34 06           PSHS   A,B
  9830: EC 66           LDD    6,S
  9832: EE 64           LDU    4,S
  9834: 34 06           PSHS   A,B
  9836: 34 40           PSHS   U
  9838: 5F              CLRB
  9839: 4F              CLRA
  983A: 17 FE 22        LBSR   $965F                ; -> scale_and_clamp_dac
  983D: 32 66           LEAS   6,S
  983F: AE E4           LDX    ,S
  9841: ED 05           STD    5,X
  9843: 5F              CLRB
  9844: 4F              CLRA
  9845: 34 06           PSHS   A,B
  9847: EC 66           LDD    6,S
  9849: EE 64           LDU    4,S
  984B: 34 06           PSHS   A,B
  984D: 34 40           PSHS   U
  984F: CC 00 01        LDD    #$0001
  9852: 17 FE 0A        LBSR   $965F                ; -> scale_and_clamp_dac
  9855: 32 66           LEAS   6,S
  9857: AE E4           LDX    ,S
  9859: ED 07           STD    7,X
  985B: C6 14           LDB    #$14
  985D: AE E4           LDX    ,S
  985F: E7 04           STB    4,X
  9861: 20 37           BRA    $989A
  9863: C6 02           LDB    #$02
  9865: AE E4           LDX    ,S
  9867: E7 04           STB    4,X
  9869: CC 00 01        LDD    #$0001
  986C: 34 06           PSHS   A,B
  986E: EC 66           LDD    6,S
  9870: EE 64           LDU    4,S
  9872: 34 06           PSHS   A,B
  9874: 34 40           PSHS   U
  9876: 5F              CLRB
  9877: 4F              CLRA
  9878: 17 FD E4        LBSR   $965F                ; -> scale_and_clamp_dac
  987B: 32 66           LEAS   6,S
  987D: AE E4           LDX    ,S
  987F: ED 05           STD    5,X
  9881: CC 00 01        LDD    #$0001
  9884: 34 06           PSHS   A,B
  9886: EC 66           LDD    6,S
  9888: EE 64           LDU    4,S
  988A: 34 06           PSHS   A,B
  988C: 34 40           PSHS   U
  988E: CC 00 01        LDD    #$0001
  9891: 17 FD CB        LBSR   $965F                ; -> scale_and_clamp_dac
  9894: 32 66           LEAS   6,S
  9896: AE E4           LDX    ,S
  9898: ED 07           STD    7,X
  989A: AE E4           LDX    ,S
  989C: E6 04           LDB    4,X
  989E: C1 02           CMPB   #$02
  98A0: 26 07           BNE    $98A9
  98A2: CC 00 01        LDD    #$0001
  98A5: ED 66           STD    6,S
  98A7: 20 04           BRA    $98AD
  98A9: 5F              CLRB
  98AA: 4F              CLRA
  98AB: ED 66           STD    6,S
  98AD: EC 66           LDD    6,S
  98AF: 34 06           PSHS   A,B
  98B1: AE 62           LDX    2,S
  98B3: EC 05           LDD    5,X
  98B5: 34 06           PSHS   A,B
  98B7: 5F              CLRB
  98B8: 4F              CLRA
  98B9: 17 FB 5E        LBSR   $941A                ; -> apply_cal_constants
  98BC: 32 64           LEAS   4,S
  98BE: AE E4           LDX    ,S
  98C0: E7 09           STB    9,X
  98C2: AE E4           LDX    ,S
  98C4: E6 04           LDB    4,X
  98C6: C1 02           CMPB   #$02
  98C8: 26 07           BNE    $98D1
  98CA: CC 00 01        LDD    #$0001
  98CD: ED 68           STD    8,S
  98CF: 20 04           BRA    $98D5
  98D1: 5F              CLRB
  98D2: 4F              CLRA
  98D3: ED 68           STD    8,S
  98D5: EC 68           LDD    8,S
  98D7: 34 06           PSHS   A,B
  98D9: AE 62           LDX    2,S
  98DB: EC 07           LDD    7,X
  98DD: 34 06           PSHS   A,B
  98DF: CC 00 01        LDD    #$0001
  98E2: 17 FB 35        LBSR   $941A                ; -> apply_cal_constants
  98E5: 32 64           LEAS   4,S
  98E7: AE E4           LDX    ,S
  98E9: E7 0A           STB    10,X
  98EB: 32 6B           LEAS   11,S
  98ED: 39              RTS

; -------------------------------------------------------------------------
; check_adc_alarm @ $98EE: Check diagnostic ADC reading against limits
; -------------------------------------------------------------------------
check_adc_alarm:
  98EE: 34 04           PSHS   B
  98F0: EC 65           LDD    5,S
  98F2: EE 63           LDU    3,S
  98F4: 8E 2B 8E        LDX    #$2B8E               ; ACQM_MAILBOX.err_word0
  98F7: BD F1 96        JSR    $F196                ; -> crt_b0_F196
  98FA: CC 00 01        LDD    #$0001
  98FD: 34 06           PSHS   A,B
  98FF: CC 00 02        LDD    #$0002
  9902: 17 FE 7D        LBSR   $9782                ; -> update_head_status_word
  9905: 32 62           LEAS   2,S
  9907: 32 61           LEAS   1,S
  9909: 39              RTS

; -------------------------------------------------------------------------
; poll_supply_voltages @ $990A: Poll power supply rail voltages via Diagnostic ADC
; -------------------------------------------------------------------------
poll_supply_voltages:
  990A: 34 04           PSHS   B
  990C: 32 7E           LEAS   -2,S
  990E: E6 62           LDB    2,S
  9910: 86 0B           LDA    #$0B
  9912: 3D              MUL
  9913: C3 3D 18        ADDD   #$3D18
  9916: ED E4           STD    ,S
  9918: AE E4           LDX    ,S
  991A: E6 04           LDB    4,X
  991C: C1 02           CMPB   #$02
  991E: 26 38           BNE    $9958
  9920: EC 65           LDD    5,S
  9922: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  9925: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  9928: BD ED 8C        JSR    $ED8C                ; -> crt_b0_ED8C
  992B: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  992E: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  9932: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  9935: F3 42 06        ADDD   $4206
  9938: ED F4           STD    [,S]
  993A: EC 65           LDD    5,S
  993C: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  993F: 8E 42 2A        LDX    #$422A
  9942: BD ED 8C        JSR    $ED8C                ; -> crt_b0_ED8C
  9945: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  9948: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  994C: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  994F: F3 42 08        ADDD   $4208
  9952: AE E4           LDX    ,S
  9954: ED 02           STD    2,X
  9956: 20 36           BRA    $998E
  9958: EC 65           LDD    5,S
  995A: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  995D: 8E 41 5C        LDX    #$415C
  9960: BD ED 8C        JSR    $ED8C                ; -> crt_b0_ED8C
  9963: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  9966: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  996A: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  996D: F3 40 CC        ADDD   $40CC
  9970: ED F4           STD    [,S]
  9972: EC 65           LDD    5,S
  9974: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  9977: 8E 41 60        LDX    #$4160
  997A: BD ED 8C        JSR    $ED8C                ; -> crt_b0_ED8C
  997D: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  9980: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  9984: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  9987: F3 40 CE        ADDD   $40CE
  998A: AE E4           LDX    ,S
  998C: ED 02           STD    2,X
  998E: 32 63           LEAS   3,S
  9990: 39              RTS

; -------------------------------------------------------------------------
; diag_adc_monitor @ $9991: Periodic FIRQ Diagnostic ADC & temperature monitor
; -------------------------------------------------------------------------
diag_adc_monitor:
  9991: 32 7E           LEAS   -2,S
  9993: 6F E4           CLR    ,S
  9995: 16 01 1E        LBRA   $9AB6
  9998: E6 E4           LDB    ,S
  999A: 86 04           LDA    #$04
  999C: 3D              MUL
  999D: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  99A0: 8E 00 02        LDX    #$0002
  99A3: 30 8B           LEAX   D,X
  99A5: 34 10           PSHS   X
  99A7: E6 62           LDB    2,S
  99A9: 86 04           LDA    #$04
  99AB: 3D              MUL
  99AC: 8E 3C 4A        LDX    #$3C4A               ; HEAD_SENSE_SHADOW
  99AF: E6 8B           LDB    D,X
  99B1: 4F              CLRA
  99B2: BD AC 44        JSR    $AC44                ; -> read_diag_adc
  99B5: 47              ASRA
  99B6: 56              RORB
  99B7: 47              ASRA
  99B8: 56              RORB
  99B9: 47              ASRA
  99BA: 56              RORB
  99BB: 47              ASRA
  99BC: 56              RORB
  99BD: E7 F1           STB    [,S++]
  99BF: E7 61           STB    1,S
  99C1: E6 E4           LDB    ,S
  99C3: 4F              CLRA
  99C4: 8E 3D 14        LDX    #$3D14
  99C7: E6 8B           LDB    D,X
  99C9: C1 00           CMPB   #$00
  99CB: 27 07           BEQ    $99D4
  99CD: C1 01           CMPB   #$01
  99CF: 27 3E           BEQ    $9A0F
  99D1: 16 00 E0        LBRA   $9AB4
  99D4: E6 E4           LDB    ,S
  99D6: 86 04           LDA    #$04
  99D8: 3D              MUL
  99D9: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  99DC: 8E 00 03        LDX    #$0003
  99DF: 30 8B           LEAX   D,X
  99E1: E6 84           LDB    ,X
  99E3: E1 61           CMPB   1,S
  99E5: 10 27 00 CB     LBEQ   $9AB4
  99E9: E6 61           LDB    1,S
  99EB: 10 27 00 C5     LBEQ   $9AB4
  99EF: E6 E4           LDB    ,S
  99F1: 4F              CLRA
  99F2: 8E 3D 14        LDX    #$3D14
  99F5: 30 8B           LEAX   D,X
  99F7: C6 01           LDB    #$01
  99F9: E7 84           STB    ,X
  99FB: E6 E4           LDB    ,S
  99FD: 86 04           LDA    #$04
  99FF: 3D              MUL
  9A00: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  9A03: 8E 00 03        LDX    #$0003
  9A06: 30 8B           LEAX   D,X
  9A08: E6 61           LDB    1,S
  9A0A: E7 84           STB    ,X
  9A0C: 16 00 A5        LBRA   $9AB4
  9A0F: E6 E4           LDB    ,S
  9A11: 4F              CLRA
  9A12: 8E 3D 14        LDX    #$3D14
  9A15: 30 8B           LEAX   D,X
  9A17: 6F 84           CLR    ,X
  9A19: E6 E4           LDB    ,S
  9A1B: 86 04           LDA    #$04
  9A1D: 3D              MUL
  9A1E: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  9A21: 8E 00 03        LDX    #$0003
  9A24: 30 8B           LEAX   D,X
  9A26: E6 84           LDB    ,X
  9A28: E1 61           CMPB   1,S
  9A2A: 27 13           BEQ    $9A3F
  9A2C: E6 E4           LDB    ,S
  9A2E: 86 04           LDA    #$04
  9A30: 3D              MUL
  9A31: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  9A34: 8E 00 03        LDX    #$0003
  9A37: 30 8B           LEAX   D,X
  9A39: E6 61           LDB    1,S
  9A3B: E7 84           STB    ,X
  9A3D: 20 75           BRA    $9AB4
  9A3F: E6 E4           LDB    ,S
  9A41: 86 0A           LDA    #$0A
  9A43: 3D              MUL
  9A44: C3 2A 08        ADDD   #$2A08
  9A47: 8E 00 04        LDX    #$0004
  9A4A: 30 8B           LEAX   D,X
  9A4C: 34 10           PSHS   X
  9A4E: E6 63           LDB    3,S
  9A50: 86 02           LDA    #$02
  9A52: 3D              MUL
  9A53: 8E F2 DE        LDX    #$F2DE
  9A56: EC 8B           LDD    D,X
  9A58: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  9A5B: 34 06           PSHS   A,B
  9A5D: 34 40           PSHS   U
  9A5F: E6 66           LDB    6,S
  9A61: C4 01           ANDB   #$01
  9A63: 86 02           LDA    #$02
  9A65: 3D              MUL
  9A66: 34 06           PSHS   A,B
  9A68: E6 68           LDB    8,S
  9A6A: 44              LSRA
  9A6B: 56              RORB
  9A6C: 86 94           LDA    #$94
  9A6E: 3D              MUL
  9A6F: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  9A72: E3 E1           ADDD   ,S++
  9A74: 1F 01           TFR    D,X
  9A76: EC 84           LDD    ,X
  9A78: 84 01           ANDA   #$01
  9A7A: C4 C0           ANDB   #$C0
  9A7C: 44              LSRA
  9A7D: 56              RORB
  9A7E: 44              LSRA
  9A7F: 56              RORB
  9A80: 44              LSRA
  9A81: 56              RORB
  9A82: 44              LSRA
  9A83: 56              RORB
  9A84: 44              LSRA
  9A85: 56              RORB
  9A86: 44              LSRA
  9A87: 56              RORB
  9A88: 58              ASLB
  9A89: 49              ROLA
  9A8A: 8E F2 FE        LDX    #$F2FE
  9A8D: EC 8B           LDD    D,X
  9A8F: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  9A92: BD F0 F6        JSR    $F0F6                ; -> crt_b0_F0F6
  9A95: 35 10           PULS   X
  9A97: ED 02           STD    2,X
  9A99: EF 84           STU    ,X
  9A9B: E6 E4           LDB    ,S
  9A9D: 86 0A           LDA    #$0A
  9A9F: 3D              MUL
  9AA0: C3 2A 08        ADDD   #$2A08
  9AA3: 8E 00 08        LDX    #$0008
  9AA6: 30 8B           LEAX   D,X
  9AA8: 1F 13           TFR    X,U
  9AAA: EC C4           LDD    ,U
  9AAC: 8A 80           ORA    #$80
  9AAE: CA 00           ORB    #$00
  9AB0: ED C4           STD    ,U
  9AB2: 20 00           BRA    $9AB4
  9AB4: 6C E4           INC    ,S
  9AB6: E6 E4           LDB    ,S
  9AB8: C1 04           CMPB   #$04
  9ABA: 10 25 FE DA     LBCS   $9998
  9ABE: 32 62           LEAS   2,S
  9AC0: 39              RTS

; -------------------------------------------------------------------------
; ipc_flush_status @ $9AC1: Merge $40DC into $2BA2 and pulse $6C10 when DPRAM busy ($6000 bit 7) clear
; -------------------------------------------------------------------------
ipc_flush_status:
  9AC1: E6 9F F3 3A     LDB    [$F33A]
  9AC5: C4 80           ANDB   #$80
  9AC7: C1 00           CMPB   #$00
  9AC9: 27 0D           BEQ    $9AD8
  9ACB: FC 40 DC        LDD    $40DC                ; PENDING_STATUS_WORD
  9ACE: 84 00           ANDA   #$00
  9AD0: C4 80           ANDB   #$80
  9AD2: 10 83 00 00     CMPD   #$0000
  9AD6: 27 28           BEQ    $9B00
  9AD8: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  9ADB: BA 40 DC        ORA    $40DC                ; PENDING_STATUS_WORD
  9ADE: FA 40 DD        ORB    $40DD
  9AE1: FD 2B A2        STD    $2BA2                ; MAILBOX.status_flags
  9AE4: F6 2B A7        LDB    $2BA7                ; MAILBOX.exec_irq_pending
  9AE7: C4 01           ANDB   #$01
  9AE9: C1 00           CMPB   #$00
  9AEB: 27 0E           BEQ    $9AFB
  9AED: CC 00 01        LDD    #$0001
  9AF0: BD AE E0        JSR    $AEE0                ; -> exec_int_trigger
  9AF3: F6 2B A7        LDB    $2BA7                ; MAILBOX.exec_irq_pending
  9AF6: C4 FE           ANDB   #$FE
  9AF8: F7 2B A7        STB    $2BA7                ; MAILBOX.exec_irq_pending
  9AFB: 5F              CLRB
  9AFC: 4F              CLRA
  9AFD: FD 40 DC        STD    $40DC                ; PENDING_STATUS_WORD
  9B00: 39              RTS

; -------------------------------------------------------------------------
; ipc_rx_isr @ $9B01: Receive & dispatch Executive IPC command from $2BA8 (endian-swapped)
; -------------------------------------------------------------------------
ipc_rx_isr:
  9B01: 32 78           LEAS   -8,S
  9B03: FC 2B A8        LDD    $2BA8                ; MAILBOX.rx_payload
  9B06: BD 81 73        JSR    $8173                ; -> swap_bytes
  9B09: ED 64           STD    4,S
  9B0B: 10 83 00 3C     CMPD   #$003C
  9B0F: 2C 06           BGE    $9B17
  9B11: 10 83 00 00     CMPD   #$0000
  9B15: 2E 1A           BGT    $9B31
  9B17: BD AA AD        JSR    $AAAD                ; -> exec_irq_ack
  9B1A: 7F 2B A4        CLR    $2BA4                ; MAILBOX.rx_cmd_pending
  9B1D: CC 00 01        LDD    #$0001
  9B20: CE 00 00        LDU    #$0000
  9B23: 34 06           PSHS   A,B
  9B25: 34 40           PSHS   U
  9B27: 5F              CLRB
  9B28: 4F              CLRA
  9B29: BD 98 EE        JSR    $98EE                ; -> check_adc_alarm
  9B2C: 32 64           LEAS   4,S
  9B2E: 32 68           LEAS   8,S
  9B30: 39              RTS
  9B31: F6 2B A4        LDB    $2BA4                ; MAILBOX.rx_cmd_pending
  9B34: F7 2B A5        STB    $2BA5                ; MAILBOX.rx_cmd_tag
  9B37: EC 64           LDD    4,S
  9B39: 8E 3F 85        LDX    #$3F85               ; IPC_CMD_WORD_COUNTS[60]
  9B3C: E6 8B           LDB    D,X
  9B3E: E7 67           STB    7,S
  9B40: 8E 2B A8        LDX    #$2BA8               ; MAILBOX.rx_payload
  9B43: AF E4           STX    ,S
  9B45: 8E 3C 5A        LDX    #$3C5A               ; IPC_RX_LOCAL_BUF
  9B48: AF 62           STX    2,S
  9B4A: EC 64           LDD    4,S
  9B4C: 10 83 00 25     CMPD   #$0025
  9B50: 2C 1D           BGE    $9B6F
  9B52: 6F 66           CLR    6,S
  9B54: 20 11           BRA    $9B67
  9B56: AE E4           LDX    ,S
  9B58: EC 81           LDD    ,X++
  9B5A: AF E4           STX    ,S
  9B5C: BD 81 73        JSR    $8173                ; -> swap_bytes
  9B5F: AE 62           LDX    2,S
  9B61: ED 81           STD    ,X++
  9B63: AF 62           STX    2,S
  9B65: 6C 66           INC    6,S
  9B67: E6 67           LDB    7,S
  9B69: E1 66           CMPB   6,S
  9B6B: 22 E9           BHI    $9B56
  9B6D: 20 19           BRA    $9B88
  9B6F: E6 67           LDB    7,S
  9B71: 4F              CLRA
  9B72: 34 06           PSHS   A,B
  9B74: EC 64           LDD    4,S
  9B76: 34 06           PSHS   A,B
  9B78: EC 64           LDD    4,S
  9B7A: BD 81 29        JSR    $8129                ; -> word_copy
  9B7D: 32 64           LEAS   4,S
  9B7F: FC 3C 5A        LDD    $3C5A                ; IPC_RX_LOCAL_BUF
  9B82: BD 81 73        JSR    $8173                ; -> swap_bytes
  9B85: FD 3C 5A        STD    $3C5A                ; IPC_RX_LOCAL_BUF
  9B88: BD AA AD        JSR    $AAAD                ; -> exec_irq_ack
  9B8B: 7F 2B A4        CLR    $2BA4                ; MAILBOX.rx_cmd_pending
  9B8E: EC 64           LDD    4,S
  9B90: 58              ASLB
  9B91: 49              ROLA
  9B92: 8E 40 DF        LDX    #$40DF               ; IPC_CMD_HANDLERS[60]
  9B95: 30 8B           LEAX   D,X
  9B97: EC 84           LDD    ,X
  9B99: 34 06           PSHS   A,B
  9B9B: 8E 3C 5A        LDX    #$3C5A               ; IPC_RX_LOCAL_BUF
  9B9E: 1F 10           TFR    X,D
  9BA0: AD F4           JSR    [,S]
  9BA2: 32 62           LEAS   2,S
  9BA4: 7C 3C F3        INC    $3CF3
  9BA7: 26 03           BNE    $9BAC
  9BA9: 7C 3C F2        INC    $3CF2
  9BAC: F6 2B A5        LDB    $2BA5                ; MAILBOX.rx_cmd_tag
  9BAF: C1 0D           CMPB   #$0D
  9BB1: 27 0F           BEQ    $9BC2
  9BB3: C1 10           CMPB   #$10
  9BB5: 27 0B           BEQ    $9BC2
  9BB7: F1 2B A1        CMPB   $2BA1
  9BBA: 26 03           BNE    $9BBF
  9BBC: 7F 2B A1        CLR    $2BA1
  9BBF: 7F 2B A5        CLR    $2BA5                ; MAILBOX.rx_cmd_tag
  9BC2: 32 68           LEAS   8,S
  9BC4: 39              RTS

; -------------------------------------------------------------------------
; ipc_send_msg @ $9BC5: Transmit ACQM -> Executive IPC message via $2BC8..$2C47
; -------------------------------------------------------------------------
ipc_send_msg:
  9BC5: 34 04           PSHS   B
  9BC7: 32 79           LEAS   -7,S
  9BC9: CC 00 50        LDD    #$0050
  9BCC: BD 81 26        JSR    $8126                ; -> set_cc_reg
  9BCF: E7 65           STB    5,S
  9BD1: F6 2B A6        LDB    $2BA6                ; MAILBOX.tx_msg_ready
  9BD4: 26 FB           BNE    $9BD1
  9BD6: EC F8 0A        LDD    [10,S]
  9BD9: E7 64           STB    4,S
  9BDB: EC 6A           LDD    10,S
  9BDD: ED E4           STD    ,S
  9BDF: 8E 2B C8        LDX    #$2BC8               ; MAILBOX.tx_payload
  9BE2: AF 62           STX    2,S
  9BE4: E6 64           LDB    4,S
  9BE6: C1 04           CMPB   #$04
  9BE8: 24 1D           BCC    $9C07
  9BEA: 6F 66           CLR    6,S
  9BEC: 20 11           BRA    $9BFF
  9BEE: AE E4           LDX    ,S
  9BF0: EC 81           LDD    ,X++
  9BF2: AF E4           STX    ,S
  9BF4: BD 81 73        JSR    $8173                ; -> swap_bytes
  9BF7: AE 62           LDX    2,S
  9BF9: ED 81           STD    ,X++
  9BFB: AF 62           STX    2,S
  9BFD: 6C 66           INC    6,S
  9BFF: E6 67           LDB    7,S
  9C01: E1 66           CMPB   6,S
  9C03: 22 E9           BHI    $9BEE
  9C05: 20 19           BRA    $9C20
  9C07: E6 67           LDB    7,S
  9C09: 4F              CLRA
  9C0A: 34 06           PSHS   A,B
  9C0C: EC 64           LDD    4,S
  9C0E: 34 06           PSHS   A,B
  9C10: EC 64           LDD    4,S
  9C12: BD 81 29        JSR    $8129                ; -> word_copy
  9C15: 32 64           LEAS   4,S
  9C17: FC 2B C8        LDD    $2BC8                ; MAILBOX.tx_payload
  9C1A: BD 81 73        JSR    $8173                ; -> swap_bytes
  9C1D: FD 2B C8        STD    $2BC8                ; MAILBOX.tx_payload
  9C20: E6 64           LDB    4,S
  9C22: F7 2B A6        STB    $2BA6                ; MAILBOX.tx_msg_ready
  9C25: FC 40 DC        LDD    $40DC                ; PENDING_STATUS_WORD
  9C28: 8A 00           ORA    #$00
  9C2A: CA 04           ORB    #$04
  9C2C: FD 40 DC        STD    $40DC                ; PENDING_STATUS_WORD
  9C2F: FC 3D 75        LDD    $3D75                ; EXEC_INT_ENABLE_MASK
  9C32: 84 00           ANDA   #$00
  9C34: C4 08           ANDB   #$08
  9C36: ED 7E           STD    -2,S
  9C38: 27 08           BEQ    $9C42
  9C3A: F6 2B A7        LDB    $2BA7                ; MAILBOX.exec_irq_pending
  9C3D: CA 01           ORB    #$01
  9C3F: F7 2B A7        STB    $2BA7                ; MAILBOX.exec_irq_pending
  9C42: BD 9A C1        JSR    $9AC1                ; -> ipc_flush_status
  9C45: E6 65           LDB    5,S
  9C47: 4F              CLRA
  9C48: BD 81 26        JSR    $8126                ; -> set_cc_reg
  9C4B: 32 68           LEAS   8,S
  9C4D: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_08_stop_acq @ $9C4E: IPC opcode 0x08: Stop acquisition on both channels
; -------------------------------------------------------------------------
ipc_cmd_08_stop_acq:
  9C4E: 34 06           PSHS   A,B
  9C50: 5F              CLRB
  9C51: 4F              CLRA
  9C52: 34 06           PSHS   A,B
  9C54: CC 00 20        LDD    #$0020
  9C57: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  9C5A: 32 62           LEAS   2,S
  9C5C: 5F              CLRB
  9C5D: 4F              CLRA
  9C5E: 34 06           PSHS   A,B
  9C60: CC 00 10        LDD    #$0010
  9C63: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  9C66: 32 62           LEAS   2,S
  9C68: 5F              CLRB
  9C69: 4F              CLRA
  9C6A: 34 06           PSHS   A,B
  9C6C: CC 00 02        LDD    #$0002
  9C6F: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  9C72: 32 62           LEAS   2,S
  9C74: 5F              CLRB
  9C75: 4F              CLRA
  9C76: 34 06           PSHS   A,B
  9C78: CC 00 01        LDD    #$0001
  9C7B: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  9C7E: 32 62           LEAS   2,S
  9C80: C6 01           LDB    #$01
  9C82: E7 9F F3 46     STB    [$F346]
  9C86: C6 01           LDB    #$01
  9C88: E7 9F F3 48     STB    [$F348]
  9C8C: E6 9F F3 38     LDB    [$F338]
  9C90: C4 E7           ANDB   #$E7
  9C92: E7 9F F3 38     STB    [$F338]
  9C96: 32 62           LEAS   2,S
  9C98: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_01_start_acq @ $9C99: IPC opcode 0x01: Start/arm acquisition
; -------------------------------------------------------------------------
ipc_cmd_01_start_acq:
  9C99: 34 06           PSHS   A,B
  9C9B: 32 7D           LEAS   -3,S
  9C9D: AE 63           LDX    3,S
  9C9F: EC 04           LDD    4,X
  9CA1: E7 E4           STB    ,S
  9CA3: EC 02           LDD    2,X
  9CA5: 84 00           ANDA   #$00
  9CA7: C4 03           ANDB   #$03
  9CA9: E7 62           STB    2,S
  9CAB: 86 0A           LDA    #$0A
  9CAD: 3D              MUL
  9CAE: 8E 2A 08        LDX    #$2A08
  9CB1: E6 8B           LDB    D,X
  9CB3: E7 61           STB    1,S
  9CB5: E6 E4           LDB    ,S
  9CB7: E1 61           CMPB   1,S
  9CB9: 10 27 00 91     LBEQ   $9D4E
  9CBD: E6 61           LDB    1,S
  9CBF: C1 02           CMPB   #$02
  9CC1: 10 27 00 89     LBEQ   $9D4E
  9CC5: E6 E4           LDB    ,S
  9CC7: 4F              CLRA
  9CC8: 8E 42 20        LDX    #$4220
  9CCB: E6 8B           LDB    D,X
  9CCD: 86 0A           LDA    #$0A
  9CCF: 3D              MUL
  9CD0: 34 06           PSHS   A,B
  9CD2: 8E 2A 08        LDX    #$2A08
  9CD5: 1F 10           TFR    X,D
  9CD7: E3 E1           ADDD   ,S++
  9CD9: 34 06           PSHS   A,B
  9CDB: C6 03           LDB    #$03
  9CDD: E7 F1           STB    [,S++]
  9CDF: E6 E4           LDB    ,S
  9CE1: 4F              CLRA
  9CE2: 8E 42 20        LDX    #$4220
  9CE5: 30 8B           LEAX   D,X
  9CE7: E6 62           LDB    2,S
  9CE9: E7 84           STB    ,X
  9CEB: CC 00 07        LDD    #$0007
  9CEE: 34 06           PSHS   A,B
  9CF0: E6 62           LDB    2,S
  9CF2: 4F              CLRA
  9CF3: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  9CF6: 32 62           LEAS   2,S
  9CF8: E6 62           LDB    2,S
  9CFA: 4F              CLRA
  9CFB: 34 06           PSHS   A,B
  9CFD: E6 62           LDB    2,S
  9CFF: 4F              CLRA
  9D00: BD AB 5E        JSR    $AB5E                ; -> set_var_gain_dac
  9D03: 32 62           LEAS   2,S
  9D05: E6 62           LDB    2,S
  9D07: 4F              CLRA
  9D08: 34 06           PSHS   A,B
  9D0A: E6 62           LDB    2,S
  9D0C: 4F              CLRA
  9D0D: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  9D10: 32 62           LEAS   2,S
  9D12: E6 62           LDB    2,S
  9D14: 86 0A           LDA    #$0A
  9D16: 3D              MUL
  9D17: 8E 2A 08        LDX    #$2A08
  9D1A: E6 8B           LDB    D,X
  9D1C: C1 03           CMPB   #$03
  9D1E: 26 13           BNE    $9D33
  9D20: E6 62           LDB    2,S
  9D22: 86 0A           LDA    #$0A
  9D24: 3D              MUL
  9D25: 34 06           PSHS   A,B
  9D27: 1F 10           TFR    X,D
  9D29: E3 E1           ADDD   ,S++
  9D2B: 34 06           PSHS   A,B
  9D2D: E6 62           LDB    2,S
  9D2F: E7 F1           STB    [,S++]
  9D31: 20 0E           BRA    $9D41
  9D33: E6 62           LDB    2,S
  9D35: 86 0A           LDA    #$0A
  9D37: 3D              MUL
  9D38: 8E 2A 08        LDX    #$2A08
  9D3B: 30 8B           LEAX   D,X
  9D3D: C6 02           LDB    #$02
  9D3F: E7 84           STB    ,X
  9D41: E6 62           LDB    2,S
  9D43: 4F              CLRA
  9D44: 34 06           PSHS   A,B
  9D46: E6 62           LDB    2,S
  9D48: 4F              CLRA
  9D49: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  9D4C: 32 62           LEAS   2,S
  9D4E: CC 00 01        LDD    #$0001
  9D51: 34 06           PSHS   A,B
  9D53: CC 00 08        LDD    #$0008
  9D56: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  9D59: 32 62           LEAS   2,S
  9D5B: CC 00 01        LDD    #$0001
  9D5E: 34 06           PSHS   A,B
  9D60: CC 00 04        LDD    #$0004
  9D63: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  9D66: 32 62           LEAS   2,S
  9D68: E6 9F F3 38     LDB    [$F338]
  9D6C: C4 FE           ANDB   #$FE
  9D6E: E7 9F F3 38     STB    [$F338]
  9D72: 7F 41 D2        CLR    $41D2
  9D75: C6 01           LDB    #$01
  9D77: E7 9F F3 40     STB    [$F340]
  9D7B: F6 40 DA        LDB    $40DA
  9D7E: 27 10           BEQ    $9D90
  9D80: E6 9F F3 6C     LDB    [$F36C]
  9D84: CA 04           ORB    #$04
  9D86: E7 9F F3 6C     STB    [$F36C]
  9D8A: C4 FB           ANDB   #$FB
  9D8C: E7 9F F3 6C     STB    [$F36C]
  9D90: F6 40 DB        LDB    $40DB
  9D93: 27 10           BEQ    $9DA5
  9D95: E6 9F F3 6C     LDB    [$F36C]
  9D99: CA 10           ORB    #$10
  9D9B: E7 9F F3 6C     STB    [$F36C]
  9D9F: C4 EF           ANDB   #$EF
  9DA1: E7 9F F3 6C     STB    [$F36C]
  9DA5: 32 65           LEAS   5,S
  9DA7: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_22_set_acq_mode @ $9DA8: IPC opcode 0x22: Configure acquisition/interleave mode
; -------------------------------------------------------------------------
ipc_cmd_22_set_acq_mode:
  9DA8: 34 06           PSHS   A,B
  9DAA: 32 E8 E3        LEAS   -29,S
  9DAD: EC F8 1D        LDD    [29,S]
  9DB0: E7 E4           STB    ,S
  9DB2: F1 2B A1        CMPB   $2BA1
  9DB5: 26 04           BNE    $9DBB
  9DB7: 32 E8 1F        LEAS   31,S
  9DBA: 39              RTS
  9DBB: AE E8 1D        LDX    29,S
  9DBE: EC 02           LDD    2,X
  9DC0: E7 61           STB    1,S
  9DC2: 4F              CLRA
  9DC3: 8E 42 20        LDX    #$4220
  9DC6: E6 8B           LDB    D,X
  9DC8: E7 62           STB    2,S
  9DCA: E6 61           LDB    1,S
  9DCC: 26 07           BNE    $9DD5
  9DCE: 8E 00 03        LDX    #$0003
  9DD1: AF 63           STX    3,S
  9DD3: 20 05           BRA    $9DDA
  9DD5: 8E 00 02        LDX    #$0002
  9DD8: AF 63           STX    3,S
  9DDA: AE E8 1D        LDX    29,S
  9DDD: EC 04           LDD    4,X
  9DDF: ED 65           STD    5,S
  9DE1: CC 01 00        LDD    #$0100
  9DE4: 34 06           PSHS   A,B
  9DE6: 5F              CLRB
  9DE7: 4F              CLRA
  9DE8: 34 06           PSHS   A,B
  9DEA: 8E 3D 7A        LDX    #$3D7A
  9DED: 1F 10           TFR    X,D
  9DEF: BD 83 C5        JSR    $83C5                ; -> calc_ch_buf_offset
  9DF2: 32 64           LEAS   4,S
  9DF4: EC 65           LDD    5,S
  9DF6: ED 67           STD    7,S
  9DF8: 20 22           BRA    $9E1C
  9DFA: E6 F8 03        LDB    [3,S]
  9DFD: 86 02           LDA    #$02
  9DFF: 3D              MUL
  9E00: 8E 3D 7A        LDX    #$3D7A
  9E03: 30 8B           LEAX   D,X
  9E05: 1F 13           TFR    X,U
  9E07: EC C4           LDD    ,U
  9E09: C3 00 01        ADDD   #$0001
  9E0C: ED C4           STD    ,U
  9E0E: EC 63           LDD    3,S
  9E10: C3 00 02        ADDD   #$0002
  9E13: ED 63           STD    3,S
  9E15: EC 67           LDD    7,S
  9E17: 83 00 01        SUBD   #$0001
  9E1A: ED 67           STD    7,S
  9E1C: EC 67           LDD    7,S
  9E1E: 10 83 00 01     CMPD   #$0001
  9E22: 24 D6           BCC    $9DFA
  9E24: E6 E4           LDB    ,S
  9E26: F1 2B A1        CMPB   $2BA1
  9E29: 26 04           BNE    $9E2F
  9E2B: 32 E8 1F        LEAS   31,S
  9E2E: 39              RTS
  9E2F: CC FF FF        LDD    #$FFFF
  9E32: ED 67           STD    7,S
  9E34: 6C 68           INC    8,S
  9E36: 26 02           BNE    $9E3A
  9E38: 6C 67           INC    7,S
  9E3A: EC 67           LDD    7,S
  9E3C: 58              ASLB
  9E3D: 49              ROLA
  9E3E: 8E 3D 7A        LDX    #$3D7A
  9E41: EC 8B           LDD    D,X
  9E43: 10 83 00 00     CMPD   #$0000
  9E47: 27 EB           BEQ    $9E34
  9E49: EC 67           LDD    7,S
  9E4B: ED 6B           STD    11,S
  9E4D: CC 01 00        LDD    #$0100
  9E50: ED 67           STD    7,S
  9E52: EC 67           LDD    7,S
  9E54: 83 00 01        SUBD   #$0001
  9E57: ED 67           STD    7,S
  9E59: 58              ASLB
  9E5A: 49              ROLA
  9E5B: 8E 3D 7A        LDX    #$3D7A
  9E5E: EC 8B           LDD    D,X
  9E60: 10 83 00 00     CMPD   #$0000
  9E64: 27 EC           BEQ    $9E52
  9E66: EC 67           LDD    7,S
  9E68: ED 6D           STD    13,S
  9E6A: E3 6B           ADDD   11,S
  9E6C: 44              LSRA
  9E6D: 56              RORB
  9E6E: ED 6F           STD    15,S
  9E70: E6 E4           LDB    ,S
  9E72: F1 2B A1        CMPB   $2BA1
  9E75: 26 04           BNE    $9E7B
  9E77: 32 E8 1F        LEAS   31,S
  9E7A: 39              RTS
  9E7B: EC 6D           LDD    13,S
  9E7D: ED E8 19        STD    25,S
  9E80: 58              ASLB
  9E81: 49              ROLA
  9E82: 8E 3D 7A        LDX    #$3D7A
  9E85: EC 8B           LDD    D,X
  9E87: ED E8 1B        STD    27,S
  9E8A: CC 00 01        LDD    #$0001
  9E8D: ED 69           STD    9,S
  9E8F: EC E8 19        LDD    25,S
  9E92: 10 A3 E8 15     CMPD   21,S
  9E96: 27 26           BEQ    $9EBE
  9E98: 6C 6A           INC    10,S
  9E9A: 26 02           BNE    $9E9E
  9E9C: 6C 69           INC    9,S
  9E9E: EC 6F           LDD    15,S
  9EA0: 58              ASLB
  9EA1: 49              ROLA
  9EA2: EC 8B           LDD    D,X
  9EA4: 10 83 00 00     CMPD   #$0000
  9EA8: 27 14           BEQ    $9EBE
  9EAA: EC 6F           LDD    15,S
  9EAC: 10 A3 6D        CMPD   13,S
  9EAF: 27 0D           BEQ    $9EBE
  9EB1: EC 6B           LDD    11,S
  9EB3: 10 A3 6F        CMPD   15,S
  9EB6: 27 06           BEQ    $9EBE
  9EB8: 6C 6A           INC    10,S
  9EBA: 26 02           BNE    $9EBE
  9EBC: 6C 69           INC    9,S
  9EBE: EC 6D           LDD    13,S
  9EC0: C3 FF FF        ADDD   #$FFFF
  9EC3: ED 67           STD    7,S
  9EC5: 20 33           BRA    $9EFA
  9EC7: EC 67           LDD    7,S
  9EC9: 58              ASLB
  9ECA: 49              ROLA
  9ECB: 8E 3D 7A        LDX    #$3D7A
  9ECE: EC 8B           LDD    D,X
  9ED0: ED E8 11        STD    17,S
  9ED3: 10 83 00 00     CMPD   #$0000
  9ED7: 27 1A           BEQ    $9EF3
  9ED9: 6C 6A           INC    10,S
  9EDB: 26 02           BNE    $9EDF
  9EDD: 6C 69           INC    9,S
  9EDF: EC E8 1B        LDD    27,S
  9EE2: 10 A3 E8 11     CMPD   17,S
  9EE6: 24 0B           BCC    $9EF3
  9EE8: EC E8 11        LDD    17,S
  9EEB: ED E8 1B        STD    27,S
  9EEE: EC 67           LDD    7,S
  9EF0: ED E8 19        STD    25,S
  9EF3: EC 67           LDD    7,S
  9EF5: 83 00 01        SUBD   #$0001
  9EF8: ED 67           STD    7,S
  9EFA: EC 6F           LDD    15,S
  9EFC: 10 A3 67        CMPD   7,S
  9EFF: 25 C6           BCS    $9EC7
  9F01: E6 E4           LDB    ,S
  9F03: F1 2B A1        CMPB   $2BA1
  9F06: 26 04           BNE    $9F0C
  9F08: 32 E8 1F        LEAS   31,S
  9F0B: 39              RTS
  9F0C: EC 6B           LDD    11,S
  9F0E: ED E8 15        STD    21,S
  9F11: 58              ASLB
  9F12: 49              ROLA
  9F13: 8E 3D 7A        LDX    #$3D7A
  9F16: EC 8B           LDD    D,X
  9F18: ED E8 17        STD    23,S
  9F1B: EC 6B           LDD    11,S
  9F1D: C3 00 01        ADDD   #$0001
  9F20: ED 67           STD    7,S
  9F22: 20 2F           BRA    $9F53
  9F24: EC 67           LDD    7,S
  9F26: 58              ASLB
  9F27: 49              ROLA
  9F28: 8E 3D 7A        LDX    #$3D7A
  9F2B: EC 8B           LDD    D,X
  9F2D: ED E8 11        STD    17,S
  9F30: 10 83 00 00     CMPD   #$0000
  9F34: 27 17           BEQ    $9F4D
  9F36: 6C 6A           INC    10,S
  9F38: 26 02           BNE    $9F3C
  9F3A: 6C 69           INC    9,S
  9F3C: EC E8 11        LDD    17,S
  9F3F: 10 A3 E8 17     CMPD   23,S
  9F43: 23 08           BLS    $9F4D
  9F45: ED E8 17        STD    23,S
  9F48: EC 67           LDD    7,S
  9F4A: ED E8 15        STD    21,S
  9F4D: 6C 68           INC    8,S
  9F4F: 26 02           BNE    $9F53
  9F51: 6C 67           INC    7,S
  9F53: EC 6F           LDD    15,S
  9F55: 10 A3 67        CMPD   7,S
  9F58: 22 CA           BHI    $9F24
  9F5A: E6 E4           LDB    ,S
  9F5C: F1 2B A1        CMPB   $2BA1
  9F5F: 26 04           BNE    $9F65
  9F61: 32 E8 1F        LEAS   31,S
  9F64: 39              RTS
  9F65: EC 65           LDD    5,S
  9F67: 34 06           PSHS   A,B
  9F69: EC 6B           LDD    11,S
  9F6B: BD F2 39        JSR    $F239                ; -> crt_b0_F239
  9F6E: 58              ASLB
  9F6F: 49              ROLA
  9F70: ED E8 13        STD    19,S
  9F73: EC E8 17        LDD    23,S
  9F76: 10 A3 E8 13     CMPD   19,S
  9F7A: 24 05           BCC    $9F81
  9F7C: EC 6B           LDD    11,S
  9F7E: ED E8 15        STD    21,S
  9F81: EC E8 15        LDD    21,S
  9F84: 34 06           PSHS   A,B
  9F86: E6 64           LDB    4,S
  9F88: 86 0A           LDA    #$0A
  9F8A: 3D              MUL
  9F8B: C3 2A 08        ADDD   #$2A08
  9F8E: 8E 00 02        LDX    #$0002
  9F91: 30 8B           LEAX   D,X
  9F93: EC 84           LDD    ,X
  9F95: BD 81 73        JSR    $8173                ; -> swap_bytes
  9F98: 34 06           PSHS   A,B
  9F9A: E6 66           LDB    6,S
  9F9C: 86 0A           LDA    #$0A
  9F9E: 3D              MUL
  9F9F: C3 2A 08        ADDD   #$2A08
  9FA2: 8E 00 01        LDX    #$0001
  9FA5: 30 8B           LEAX   D,X
  9FA7: E6 84           LDB    ,X
  9FA9: 4F              CLRA
  9FAA: BD 95 AC        JSR    $95AC                ; -> compute_dac_code
  9FAD: 32 64           LEAS   4,S
  9FAF: BD 81 73        JSR    $8173                ; -> swap_bytes
  9FB2: FD 2B 9A        STD    $2B9A
  9FB5: EC E8 1B        LDD    27,S
  9FB8: 10 A3 E8 13     CMPD   19,S
  9FBC: 24 05           BCC    $9FC3
  9FBE: EC 6D           LDD    13,S
  9FC0: ED E8 19        STD    25,S
  9FC3: EC E8 19        LDD    25,S
  9FC6: 34 06           PSHS   A,B
  9FC8: E6 64           LDB    4,S
  9FCA: 86 0A           LDA    #$0A
  9FCC: 3D              MUL
  9FCD: C3 2A 08        ADDD   #$2A08
  9FD0: 8E 00 02        LDX    #$0002
  9FD3: 30 8B           LEAX   D,X
  9FD5: EC 84           LDD    ,X
  9FD7: BD 81 73        JSR    $8173                ; -> swap_bytes
  9FDA: 34 06           PSHS   A,B
  9FDC: E6 66           LDB    6,S
  9FDE: 86 0A           LDA    #$0A
  9FE0: 3D              MUL
  9FE1: C3 2A 08        ADDD   #$2A08
  9FE4: 8E 00 01        LDX    #$0001
  9FE7: 30 8B           LEAX   D,X
  9FE9: E6 84           LDB    ,X
  9FEB: 4F              CLRA
  9FEC: BD 95 AC        JSR    $95AC                ; -> compute_dac_code
  9FEF: 32 64           LEAS   4,S
  9FF1: BD 81 73        JSR    $8173                ; -> swap_bytes
  9FF4: FD 2B 9C        STD    $2B9C
  9FF7: 32 E8 1F        LEAS   31,S
  9FFA: 39              RTS

; -------------------------------------------------------------------------
; ipc_helper_clear_status @ $9FFB: Helper: clear pending status flags
; -------------------------------------------------------------------------
ipc_helper_clear_status:
  9FFB: 34 06           PSHS   A,B
  9FFD: CC 00 01        LDD    #$0001
  A000: CE 00 00        LDU    #$0000
  A003: 34 06           PSHS   A,B
  A005: 34 40           PSHS   U
  A007: 5F              CLRB
  A008: 4F              CLRA
  A009: BD 98 EE        JSR    $98EE                ; -> check_adc_alarm
  A00C: 32 64           LEAS   4,S
  A00E: 32 62           LEAS   2,S
  A010: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_23_set_int_mask @ $A011: IPC opcode 0x23: Set Executive interrupt enable mask
; -------------------------------------------------------------------------
ipc_cmd_23_set_int_mask:
  A011: 34 06           PSHS   A,B
  A013: AE E4           LDX    ,S
  A015: EC 04           LDD    4,X
  A017: 34 06           PSHS   A,B
  A019: EC 06           LDD    6,X
  A01B: 34 06           PSHS   A,B
  A01D: EC 02           LDD    2,X
  A01F: BD 83 C5        JSR    $83C5                ; -> calc_ch_buf_offset
  A022: 32 64           LEAS   4,S
  A024: 32 62           LEAS   2,S
  A026: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_05_reset_acq @ $A027: IPC opcode 0x05: Reset acquisition state
; -------------------------------------------------------------------------
ipc_cmd_05_reset_acq:
  A027: 34 06           PSHS   A,B
  A029: 5F              CLRB
  A02A: 4F              CLRA
  A02B: 34 06           PSHS   A,B
  A02D: CC 00 08        LDD    #$0008
  A030: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A033: 32 62           LEAS   2,S
  A035: 5F              CLRB
  A036: 4F              CLRA
  A037: 34 06           PSHS   A,B
  A039: CC 00 04        LDD    #$0004
  A03C: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A03F: 32 62           LEAS   2,S
  A041: 5F              CLRB
  A042: 4F              CLRA
  A043: 34 06           PSHS   A,B
  A045: CC 00 02        LDD    #$0002
  A048: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A04B: 32 62           LEAS   2,S
  A04D: 5F              CLRB
  A04E: 4F              CLRA
  A04F: 34 06           PSHS   A,B
  A051: CC 00 01        LDD    #$0001
  A054: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A057: 32 62           LEAS   2,S
  A059: 5F              CLRB
  A05A: 4F              CLRA
  A05B: 34 06           PSHS   A,B
  A05D: CC 00 20        LDD    #$0020
  A060: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A063: 32 62           LEAS   2,S
  A065: 5F              CLRB
  A066: 4F              CLRA
  A067: 34 06           PSHS   A,B
  A069: CC 00 10        LDD    #$0010
  A06C: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A06F: 32 62           LEAS   2,S
  A071: E6 9F F3 38     LDB    [$F338]
  A075: CA 01           ORB    #$01
  A077: E7 9F F3 38     STB    [$F338]
  A07B: C6 01           LDB    #$01
  A07D: F7 41 D2        STB    $41D2
  A080: 32 62           LEAS   2,S
  A082: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_06_config_ch @ $A083: IPC opcode 0x06: Configure channel gain/mux/offset
; -------------------------------------------------------------------------
ipc_cmd_06_config_ch:
  A083: 34 06           PSHS   A,B
  A085: 32 7B           LEAS   -5,S
  A087: EC 65           LDD    5,S
  A089: 17 FC 0D        LBSR   $9C99                ; -> ipc_cmd_01_start_acq
  A08C: AE 65           LDX    5,S
  A08E: EC 04           LDD    4,X
  A090: E7 E4           STB    ,S
  A092: EC 08           LDD    8,X
  A094: E7 63           STB    3,S
  A096: EC 06           LDD    6,X
  A098: ED 61           STD    1,S
  A09A: E6 63           LDB    3,S
  A09C: C4 80           ANDB   #$80
  A09E: 5D              TSTB
  A09F: 27 06           BEQ    $A0A7
  A0A1: C6 01           LDB    #$01
  A0A3: E7 64           STB    4,S
  A0A5: 20 02           BRA    $A0A9
  A0A7: 6F 64           CLR    4,S
  A0A9: EC 61           LDD    1,S
  A0AB: 10 83 E0 C0     CMPD   #$E0C0
  A0AF: 2D 06           BLT    $A0B7
  A0B1: 10 83 1F 40     CMPD   #$1F40
  A0B5: 2F 12           BLE    $A0C9
  A0B7: E6 E4           LDB    ,S
  A0B9: 86 02           LDA    #$02
  A0BB: 3D              MUL
  A0BC: 8E 2A 62        LDX    #$2A62               ; ACQM_MAILBOX.cha_wfm_count_le
  A0BF: 30 8B           LEAX   D,X
  A0C1: CC FE FF        LDD    #$FEFF
  A0C4: ED 84           STD    ,X
  A0C6: 32 67           LEAS   7,S
  A0C8: 39              RTS
  A0C9: E6 E4           LDB    ,S
  A0CB: 4F              CLRA
  A0CC: 8E 3F 7E        LDX    #$3F7E
  A0CF: 30 8B           LEAX   D,X
  A0D1: 34 10           PSHS   X
  A0D3: AE 67           LDX    7,S
  A0D5: EC 0A           LDD    10,X
  A0D7: E7 F1           STB    [,S++]
  A0D9: 7F 40 BF        CLR    $40BF                ; INTERLEAVE_MODE
  A0DC: E6 E4           LDB    ,S
  A0DE: 86 02           LDA    #$02
  A0E0: 3D              MUL
  A0E1: 8E 2A 62        LDX    #$2A62               ; ACQM_MAILBOX.cha_wfm_count_le
  A0E4: 30 8B           LEAX   D,X
  A0E6: CC FF FF        LDD    #$FFFF
  A0E9: ED 84           STD    ,X
  A0EB: E6 64           LDB    4,S
  A0ED: 4F              CLRA
  A0EE: 34 06           PSHS   A,B
  A0F0: EC 63           LDD    3,S
  A0F2: 34 06           PSHS   A,B
  A0F4: E6 64           LDB    4,S
  A0F6: 4F              CLRA
  A0F7: BD AD AA        JSR    $ADAA                ; -> set_oscor_dac
  A0FA: 32 64           LEAS   4,S
  A0FC: E6 63           LDB    3,S
  A0FE: 4F              CLRA
  A0FF: 34 06           PSHS   A,B
  A101: E6 62           LDB    2,S
  A103: 4F              CLRA
  A104: BD AE EB        JSR    $AEEB                ; -> set_meas_filter_slope
  A107: 32 62           LEAS   2,S
  A109: CC 00 01        LDD    #$0001
  A10C: 34 06           PSHS   A,B
  A10E: CC 00 80        LDD    #$0080
  A111: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A114: 32 62           LEAS   2,S
  A116: CC 00 01        LDD    #$0001
  A119: 34 06           PSHS   A,B
  A11B: CC 00 40        LDD    #$0040
  A11E: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A121: 32 62           LEAS   2,S
  A123: E6 9F F3 38     LDB    [$F338]
  A127: CA 18           ORB    #$18
  A129: E7 9F F3 38     STB    [$F338]
  A12D: E6 E4           LDB    ,S
  A12F: 86 02           LDA    #$02
  A131: 3D              MUL
  A132: 8E F3 46        LDX    #$F346
  A135: 30 8B           LEAX   D,X
  A137: C6 01           LDB    #$01
  A139: E7 94           STB    [,X]
  A13B: CC 00 01        LDD    #$0001
  A13E: 34 06           PSHS   A,B
  A140: C6 20           LDB    #$20
  A142: A6 62           LDA    2,S
  A144: 27 04           BEQ    $A14A
  A146: 54              LSRB
  A147: 4A              DECA
  A148: 26 FC           BNE    $A146
  A14A: 4F              CLRA
  A14B: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A14E: 32 62           LEAS   2,S
  A150: CC 00 01        LDD    #$0001
  A153: 34 06           PSHS   A,B
  A155: C6 02           LDB    #$02
  A157: A6 62           LDA    2,S
  A159: 27 04           BEQ    $A15F
  A15B: 54              LSRB
  A15C: 4A              DECA
  A15D: 26 FC           BNE    $A15B
  A15F: 4F              CLRA
  A160: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A163: 32 62           LEAS   2,S
  A165: 32 67           LEAS   7,S
  A167: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_07_config_meas @ $A168: IPC opcode 0x07: Configure measurement comparator & filter
; -------------------------------------------------------------------------
ipc_cmd_07_config_meas:
  A168: 34 06           PSHS   A,B
  A16A: 32 72           LEAS   -14,S
  A16C: CC 00 06        LDD    #$0006
  A16F: ED E4           STD    ,S
  A171: AE 6E           LDX    14,S
  A173: EC 02           LDD    2,X
  A175: ED 62           STD    2,S
  A177: EC 0C           LDD    12,X
  A179: ED 6A           STD    10,S
  A17B: 5F              CLRB
  A17C: 4F              CLRA
  A17D: ED 64           STD    4,S
  A17F: EC 04           LDD    4,X
  A181: ED 66           STD    6,S
  A183: EC 08           LDD    8,X
  A185: ED 68           STD    8,S
  A187: 30 E4           LEAX   ,S
  A189: 1F 10           TFR    X,D
  A18B: 17 FE F5        LBSR   $A083                ; -> ipc_cmd_06_config_ch
  A18E: CC 00 01        LDD    #$0001
  A191: ED 64           STD    4,S
  A193: AE 6E           LDX    14,S
  A195: EC 06           LDD    6,X
  A197: ED 66           STD    6,S
  A199: EC 0A           LDD    10,X
  A19B: ED 68           STD    8,S
  A19D: 30 E4           LEAX   ,S
  A19F: 1F 10           TFR    X,D
  A1A1: 17 FE DF        LBSR   $A083                ; -> ipc_cmd_06_config_ch
  A1A4: AE 6E           LDX    14,S
  A1A6: EC 0E           LDD    14,X
  A1A8: ED 6C           STD    12,S
  A1AA: 10 83 00 01     CMPD   #$0001
  A1AE: 26 1B           BNE    $A1CB
  A1B0: C6 40           LDB    #$40
  A1B2: F7 40 BF        STB    $40BF                ; INTERLEAVE_MODE
  A1B5: 5F              CLRB
  A1B6: 4F              CLRA
  A1B7: 34 06           PSHS   A,B
  A1B9: CC 00 40        LDD    #$0040
  A1BC: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A1BF: 32 62           LEAS   2,S
  A1C1: E6 9F F3 38     LDB    [$F338]
  A1C5: C4 F7           ANDB   #$F7
  A1C7: E7 9F F3 38     STB    [$F338]
  A1CB: EC 6C           LDD    12,S
  A1CD: 10 83 00 02     CMPD   #$0002
  A1D1: 26 1B           BNE    $A1EE
  A1D3: C6 80           LDB    #$80
  A1D5: F7 40 BF        STB    $40BF                ; INTERLEAVE_MODE
  A1D8: 5F              CLRB
  A1D9: 4F              CLRA
  A1DA: 34 06           PSHS   A,B
  A1DC: CC 00 80        LDD    #$0080
  A1DF: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  A1E2: 32 62           LEAS   2,S
  A1E4: E6 9F F3 38     LDB    [$F338]
  A1E8: C4 EF           ANDB   #$EF
  A1EA: E7 9F F3 38     STB    [$F338]
  A1EE: 32 E8 10        LEAS   16,S
  A1F1: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_04_set_strobe @ $A1F2: IPC opcode 0x04: Set strobe timing control ($6C40/$6C50)
; -------------------------------------------------------------------------
ipc_cmd_04_set_strobe:
  A1F2: 34 06           PSHS   A,B
  A1F4: C6 01           LDB    #$01
  A1F6: E7 9F F3 40     STB    [$F340]
  A1FA: F6 40 DA        LDB    $40DA
  A1FD: 27 10           BEQ    $A20F
  A1FF: E6 9F F3 6C     LDB    [$F36C]
  A203: CA 04           ORB    #$04
  A205: E7 9F F3 6C     STB    [$F36C]
  A209: C4 FB           ANDB   #$FB
  A20B: E7 9F F3 6C     STB    [$F36C]
  A20F: F6 40 DB        LDB    $40DB
  A212: 27 10           BEQ    $A224
  A214: E6 9F F3 6C     LDB    [$F36C]
  A218: CA 10           ORB    #$10
  A21A: E7 9F F3 6C     STB    [$F36C]
  A21E: C4 EF           ANDB   #$EF
  A220: E7 9F F3 6C     STB    [$F36C]
  A224: 32 62           LEAS   2,S
  A226: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_0A_set_input_mux @ $A227: IPC opcode 0x0A: Set analog input mux ($7004)
; -------------------------------------------------------------------------
ipc_cmd_0A_set_input_mux:
  A227: 34 06           PSHS   A,B
  A229: 32 7E           LEAS   -2,S
  A22B: AE 62           LDX    2,S
  A22D: EC 02           LDD    2,X
  A22F: 84 00           ANDA   #$00
  A231: C4 03           ANDB   #$03
  A233: E7 E4           STB    ,S
  A235: EC 04           LDD    4,X
  A237: E7 61           STB    1,S
  A239: E6 E4           LDB    ,S
  A23B: 4F              CLRA
  A23C: 8E 42 69        LDX    #$4269
  A23F: 30 8B           LEAX   D,X
  A241: E6 61           LDB    1,S
  A243: E7 84           STB    ,X
  A245: E6 E4           LDB    ,S
  A247: 4F              CLRA
  A248: BE F3 72        LDX    $F372
  A24B: 30 8B           LEAX   D,X
  A24D: E6 61           LDB    1,S
  A24F: E7 84           STB    ,X
  A251: 32 64           LEAS   4,S
  A253: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_02_set_gain @ $A254: IPC opcode 0x02: Set channel vertical gain & attenuator
; -------------------------------------------------------------------------
ipc_cmd_02_set_gain:
  A254: 34 06           PSHS   A,B
  A256: 32 7B           LEAS   -5,S
  A258: AE 65           LDX    5,S
  A25A: EC 02           LDD    2,X
  A25C: 84 00           ANDA   #$00
  A25E: C4 03           ANDB   #$03
  A260: E7 E4           STB    ,S
  A262: EC 04           LDD    4,X
  A264: E7 62           STB    2,S
  A266: E6 E4           LDB    ,S
  A268: 86 0A           LDA    #$0A
  A26A: 3D              MUL
  A26B: C3 2A 08        ADDD   #$2A08
  A26E: 8E 00 01        LDX    #$0001
  A271: 30 8B           LEAX   D,X
  A273: E6 62           LDB    2,S
  A275: E7 84           STB    ,X
  A277: E6 E4           LDB    ,S
  A279: 86 0B           LDA    #$0B
  A27B: 3D              MUL
  A27C: C3 3D 18        ADDD   #$3D18
  A27F: 8E 00 04        LDX    #$0004
  A282: 30 8B           LEAX   D,X
  A284: E6 84           LDB    ,X
  A286: E7 63           STB    3,S
  A288: E6 62           LDB    2,S
  A28A: 4F              CLRA
  A28B: 34 06           PSHS   A,B
  A28D: E6 62           LDB    2,S
  A28F: 4F              CLRA
  A290: BD 98 02        JSR    $9802                ; -> set_channel_error
  A293: 32 62           LEAS   2,S
  A295: E6 E4           LDB    ,S
  A297: 86 0B           LDA    #$0B
  A299: 3D              MUL
  A29A: C3 3D 18        ADDD   #$3D18
  A29D: 8E 00 04        LDX    #$0004
  A2A0: 30 8B           LEAX   D,X
  A2A2: E6 84           LDB    ,X
  A2A4: E7 64           STB    4,S
  A2A6: E6 63           LDB    3,S
  A2A8: E1 64           CMPB   4,S
  A2AA: 27 1C           BEQ    $A2C8
  A2AC: E6 E4           LDB    ,S
  A2AE: 86 0A           LDA    #$0A
  A2B0: 3D              MUL
  A2B1: C3 2A 08        ADDD   #$2A08
  A2B4: 8E 00 02        LDX    #$0002
  A2B7: 30 8B           LEAX   D,X
  A2B9: EC 84           LDD    ,X
  A2BB: BD 81 73        JSR    $8173                ; -> swap_bytes
  A2BE: 34 06           PSHS   A,B
  A2C0: E6 62           LDB    2,S
  A2C2: 4F              CLRA
  A2C3: BD 99 0A        JSR    $990A                ; -> poll_supply_voltages
  A2C6: 32 62           LEAS   2,S
  A2C8: E6 E4           LDB    ,S
  A2CA: 86 0A           LDA    #$0A
  A2CC: 3D              MUL
  A2CD: 8E 2A 08        LDX    #$2A08
  A2D0: E6 8B           LDB    D,X
  A2D2: C1 03           CMPB   #$03
  A2D4: 27 71           BEQ    $A347
  A2D6: E6 E4           LDB    ,S
  A2D8: 86 0A           LDA    #$0A
  A2DA: 3D              MUL
  A2DB: E6 8B           LDB    D,X
  A2DD: C1 02           CMPB   #$02
  A2DF: 26 3A           BNE    $A31B
  A2E1: E6 E4           LDB    ,S
  A2E3: 4F              CLRA
  A2E4: 34 06           PSHS   A,B
  A2E6: 5F              CLRB
  A2E7: 4F              CLRA
  A2E8: BD AB 5E        JSR    $AB5E                ; -> set_var_gain_dac
  A2EB: 32 62           LEAS   2,S
  A2ED: E6 E4           LDB    ,S
  A2EF: 4F              CLRA
  A2F0: 34 06           PSHS   A,B
  A2F2: CC 00 01        LDD    #$0001
  A2F5: BD AB 5E        JSR    $AB5E                ; -> set_var_gain_dac
  A2F8: 32 62           LEAS   2,S
  A2FA: E6 63           LDB    3,S
  A2FC: E1 64           CMPB   4,S
  A2FE: 27 47           BEQ    $A347
  A300: E6 E4           LDB    ,S
  A302: 4F              CLRA
  A303: 34 06           PSHS   A,B
  A305: 5F              CLRB
  A306: 4F              CLRA
  A307: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  A30A: 32 62           LEAS   2,S
  A30C: E6 E4           LDB    ,S
  A30E: 4F              CLRA
  A30F: 34 06           PSHS   A,B
  A311: CC 00 01        LDD    #$0001
  A314: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  A317: 32 62           LEAS   2,S
  A319: 20 2C           BRA    $A347
  A31B: E6 E4           LDB    ,S
  A31D: 86 0A           LDA    #$0A
  A31F: 3D              MUL
  A320: 8E 2A 08        LDX    #$2A08
  A323: E6 8B           LDB    D,X
  A325: E7 61           STB    1,S
  A327: E6 E4           LDB    ,S
  A329: 4F              CLRA
  A32A: 34 06           PSHS   A,B
  A32C: E6 63           LDB    3,S
  A32E: 4F              CLRA
  A32F: BD AB 5E        JSR    $AB5E                ; -> set_var_gain_dac
  A332: 32 62           LEAS   2,S
  A334: E6 63           LDB    3,S
  A336: E1 64           CMPB   4,S
  A338: 27 0D           BEQ    $A347
  A33A: E6 E4           LDB    ,S
  A33C: 4F              CLRA
  A33D: 34 06           PSHS   A,B
  A33F: E6 63           LDB    3,S
  A341: 4F              CLRA
  A342: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  A345: 32 62           LEAS   2,S
  A347: 32 67           LEAS   7,S
  A349: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_20_set_var_gain @ $A34A: IPC opcode 0x20: Set variable gain DAC
; -------------------------------------------------------------------------
ipc_cmd_20_set_var_gain:
  A34A: 34 06           PSHS   A,B
  A34C: 32 7D           LEAS   -3,S
  A34E: AE 63           LDX    3,S
  A350: EC 02           LDD    2,X
  A352: 84 00           ANDA   #$00
  A354: C4 03           ANDB   #$03
  A356: E7 E4           STB    ,S
  A358: EC 04           LDD    4,X
  A35A: E7 61           STB    1,S
  A35C: E6 E4           LDB    ,S
  A35E: 4F              CLRA
  A35F: 8E 2A 5C        LDX    #$2A5C               ; ACQM_MAILBOX.ch_state[4]
  A362: 30 8B           LEAX   D,X
  A364: E6 61           LDB    1,S
  A366: E7 84           STB    ,X
  A368: E6 61           LDB    1,S
  A36A: 26 22           BNE    $A38E
  A36C: CC 00 50        LDD    #$0050
  A36F: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A372: E7 62           STB    2,S
  A374: E6 E4           LDB    ,S
  A376: 4F              CLRA
  A377: BD 97 68        JSR    $9768                ; -> check_channel_bounds
  A37A: 58              ASLB
  A37B: 49              ROLA
  A37C: 58              ASLB
  A37D: 49              ROLA
  A37E: 58              ASLB
  A37F: 49              ROLA
  A380: 58              ASLB
  A381: 49              ROLA
  A382: 34 04           PSHS   B
  A384: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  A387: EA E0           ORB    ,S+
  A389: F7 3F 80        STB    $3F80                ; LED_SHADOW
  A38C: 20 22           BRA    $A3B0
  A38E: CC 00 50        LDD    #$0050
  A391: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A394: E7 62           STB    2,S
  A396: E6 E4           LDB    ,S
  A398: 4F              CLRA
  A399: BD 97 68        JSR    $9768                ; -> check_channel_bounds
  A39C: 58              ASLB
  A39D: 49              ROLA
  A39E: 58              ASLB
  A39F: 49              ROLA
  A3A0: 58              ASLB
  A3A1: 49              ROLA
  A3A2: 58              ASLB
  A3A3: 49              ROLA
  A3A4: 43              COMA
  A3A5: 53              COMB
  A3A6: 34 04           PSHS   B
  A3A8: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  A3AB: E4 E0           ANDB   ,S+
  A3AD: F7 3F 80        STB    $3F80                ; LED_SHADOW
  A3B0: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  A3B3: E7 9F F3 64     STB    [$F364]
  A3B7: E6 62           LDB    2,S
  A3B9: 4F              CLRA
  A3BA: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A3BD: 32 65           LEAS   5,S
  A3BF: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_0C_set_sig_offset @ $A3C0: IPC opcode 0x0C: Set signal offset DAC
; -------------------------------------------------------------------------
ipc_cmd_0C_set_sig_offset:
  A3C0: 34 06           PSHS   A,B
  A3C2: 32 7E           LEAS   -2,S
  A3C4: AE 62           LDX    2,S
  A3C6: EC 02           LDD    2,X
  A3C8: 84 00           ANDA   #$00
  A3CA: C4 03           ANDB   #$03
  A3CC: E7 E4           STB    ,S
  A3CE: EC 04           LDD    4,X
  A3D0: E7 61           STB    1,S
  A3D2: E6 E4           LDB    ,S
  A3D4: 4F              CLRA
  A3D5: 8E 42 0F        LDX    #$420F
  A3D8: 30 8B           LEAX   D,X
  A3DA: E6 61           LDB    1,S
  A3DC: E7 84           STB    ,X
  A3DE: E6 E4           LDB    ,S
  A3E0: 4F              CLRA
  A3E1: BE F3 6E        LDX    $F36E
  A3E4: 30 8B           LEAX   D,X
  A3E6: E6 61           LDB    1,S
  A3E8: E7 84           STB    ,X
  A3EA: 32 64           LEAS   4,S
  A3EC: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_21_set_oscor @ $A3ED: IPC opcode 0x21: Set offset correction DAC
; -------------------------------------------------------------------------
ipc_cmd_21_set_oscor:
  A3ED: 34 06           PSHS   A,B
  A3EF: 32 7F           LEAS   -1,S
  A3F1: AE 61           LDX    1,S
  A3F3: EC 02           LDD    2,X
  A3F5: FD 3D 75        STD    $3D75                ; EXEC_INT_ENABLE_MASK
  A3F8: 6F E4           CLR    ,S
  A3FA: 84 00           ANDA   #$00
  A3FC: C4 01           ANDB   #$01
  A3FE: ED 7E           STD    -2,S
  A400: 27 0F           BEQ    $A411
  A402: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  A405: 84 00           ANDA   #$00
  A407: C4 02           ANDB   #$02
  A409: ED 7E           STD    -2,S
  A40B: 27 04           BEQ    $A411
  A40D: C6 01           LDB    #$01
  A40F: E7 E4           STB    ,S
  A411: FC 3D 75        LDD    $3D75                ; EXEC_INT_ENABLE_MASK
  A414: 84 00           ANDA   #$00
  A416: C4 02           ANDB   #$02
  A418: ED 7E           STD    -2,S
  A41A: 27 0F           BEQ    $A42B
  A41C: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  A41F: 84 00           ANDA   #$00
  A421: C4 20           ANDB   #$20
  A423: ED 7E           STD    -2,S
  A425: 27 04           BEQ    $A42B
  A427: C6 01           LDB    #$01
  A429: E7 E4           STB    ,S
  A42B: FC 3D 75        LDD    $3D75                ; EXEC_INT_ENABLE_MASK
  A42E: 84 00           ANDA   #$00
  A430: C4 04           ANDB   #$04
  A432: ED 7E           STD    -2,S
  A434: 27 1A           BEQ    $A450
  A436: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  A439: 84 00           ANDA   #$00
  A43B: C4 08           ANDB   #$08
  A43D: ED 7E           STD    -2,S
  A43F: 26 0B           BNE    $A44C
  A441: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  A444: 84 00           ANDA   #$00
  A446: C4 10           ANDB   #$10
  A448: ED 7E           STD    -2,S
  A44A: 27 04           BEQ    $A450
  A44C: C6 01           LDB    #$01
  A44E: E7 E4           STB    ,S
  A450: FC 3D 75        LDD    $3D75                ; EXEC_INT_ENABLE_MASK
  A453: 84 00           ANDA   #$00
  A455: C4 08           ANDB   #$08
  A457: ED 7E           STD    -2,S
  A459: 27 0F           BEQ    $A46A
  A45B: FC 2B A2        LDD    $2BA2                ; MAILBOX.status_flags
  A45E: 84 00           ANDA   #$00
  A460: C4 04           ANDB   #$04
  A462: ED 7E           STD    -2,S
  A464: 27 04           BEQ    $A46A
  A466: C6 01           LDB    #$01
  A468: E7 E4           STB    ,S
  A46A: E6 E4           LDB    ,S
  A46C: C1 01           CMPB   #$01
  A46E: 26 06           BNE    $A476
  A470: CC 00 01        LDD    #$0001
  A473: BD AE E0        JSR    $AEE0                ; -> exec_int_trigger
  A476: 32 63           LEAS   3,S
  A478: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_03_set_comp_ref @ $A479: IPC opcode 0x03: Set comparator reference level
; -------------------------------------------------------------------------
ipc_cmd_03_set_comp_ref:
  A479: 34 06           PSHS   A,B
  A47B: 32 7D           LEAS   -3,S
  A47D: AE 63           LDX    3,S
  A47F: EC 02           LDD    2,X
  A481: 84 00           ANDA   #$00
  A483: C4 03           ANDB   #$03
  A485: E7 E4           STB    ,S
  A487: EC 04           LDD    4,X
  A489: ED 61           STD    1,S
  A48B: E6 E4           LDB    ,S
  A48D: 86 0A           LDA    #$0A
  A48F: 3D              MUL
  A490: C3 2A 08        ADDD   #$2A08
  A493: 8E 00 02        LDX    #$0002
  A496: 30 8B           LEAX   D,X
  A498: 34 10           PSHS   X
  A49A: EC 63           LDD    3,S
  A49C: BD 81 73        JSR    $8173                ; -> swap_bytes
  A49F: ED F1           STD    [,S++]
  A4A1: EC 61           LDD    1,S
  A4A3: 34 06           PSHS   A,B
  A4A5: E6 62           LDB    2,S
  A4A7: 4F              CLRA
  A4A8: BD 99 0A        JSR    $990A                ; -> poll_supply_voltages
  A4AB: 32 62           LEAS   2,S
  A4AD: E6 E4           LDB    ,S
  A4AF: 86 0A           LDA    #$0A
  A4B1: 3D              MUL
  A4B2: 8E 2A 08        LDX    #$2A08
  A4B5: E6 8B           LDB    D,X
  A4B7: C1 03           CMPB   #$03
  A4B9: 27 3B           BEQ    $A4F6
  A4BB: E6 E4           LDB    ,S
  A4BD: 86 0A           LDA    #$0A
  A4BF: 3D              MUL
  A4C0: E6 8B           LDB    D,X
  A4C2: C1 02           CMPB   #$02
  A4C4: 26 1B           BNE    $A4E1
  A4C6: E6 E4           LDB    ,S
  A4C8: 4F              CLRA
  A4C9: 34 06           PSHS   A,B
  A4CB: 5F              CLRB
  A4CC: 4F              CLRA
  A4CD: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  A4D0: 32 62           LEAS   2,S
  A4D2: E6 E4           LDB    ,S
  A4D4: 4F              CLRA
  A4D5: 34 06           PSHS   A,B
  A4D7: CC 00 01        LDD    #$0001
  A4DA: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  A4DD: 32 62           LEAS   2,S
  A4DF: 20 15           BRA    $A4F6
  A4E1: E6 E4           LDB    ,S
  A4E3: 4F              CLRA
  A4E4: 34 06           PSHS   A,B
  A4E6: E6 62           LDB    2,S
  A4E8: 86 0A           LDA    #$0A
  A4EA: 3D              MUL
  A4EB: 8E 2A 08        LDX    #$2A08
  A4EE: E6 8B           LDB    D,X
  A4F0: 4F              CLRA
  A4F1: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  A4F4: 32 62           LEAS   2,S
  A4F6: 32 65           LEAS   5,S
  A4F8: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_0B_set_filter_slope @ $A4F9: IPC opcode 0x0B: Set dot filter and transition slope
; -------------------------------------------------------------------------
ipc_cmd_0B_set_filter_slope:
  A4F9: 34 06           PSHS   A,B
  A4FB: 32 7D           LEAS   -3,S
  A4FD: AE 63           LDX    3,S
  A4FF: EC 02           LDD    2,X
  A501: 84 00           ANDA   #$00
  A503: C4 03           ANDB   #$03
  A505: E7 E4           STB    ,S
  A507: EC 04           LDD    4,X
  A509: ED 61           STD    1,S
  A50B: E6 E4           LDB    ,S
  A50D: 86 0A           LDA    #$0A
  A50F: 3D              MUL
  A510: C3 2A 08        ADDD   #$2A08
  A513: 8E 00 08        LDX    #$0008
  A516: 30 8B           LEAX   D,X
  A518: EC 84           LDD    ,X
  A51A: 84 00           ANDA   #$00
  A51C: C4 04           ANDB   #$04
  A51E: ED 7E           STD    -2,S
  A520: 27 13           BEQ    $A535
  A522: E6 E4           LDB    ,S
  A524: 86 04           LDA    #$04
  A526: 3D              MUL
  A527: C3 41 84        ADDD   #$4184
  A52A: 8E 00 02        LDX    #$0002
  A52D: 30 8B           LEAX   D,X
  A52F: EC 61           LDD    1,S
  A531: ED 84           STD    ,X
  A533: 20 0E           BRA    $A543
  A535: E6 E4           LDB    ,S
  A537: 86 04           LDA    #$04
  A539: 3D              MUL
  A53A: 8E 41 84        LDX    #$4184
  A53D: 30 8B           LEAX   D,X
  A53F: EC 61           LDD    1,S
  A541: ED 84           STD    ,X
  A543: E6 E4           LDB    ,S
  A545: 86 02           LDA    #$02
  A547: 3D              MUL
  A548: BE F3 70        LDX    $F370
  A54B: 30 8B           LEAX   D,X
  A54D: EC 61           LDD    1,S
  A54F: ED 84           STD    ,X
  A551: 32 65           LEAS   5,S
  A553: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_16_set_head_ctrl @ $A554: IPC opcode 0x16: Set sampling head control register
; -------------------------------------------------------------------------
ipc_cmd_16_set_head_ctrl:
  A554: 34 06           PSHS   A,B
  A556: 32 7D           LEAS   -3,S
  A558: AE 63           LDX    3,S
  A55A: EC 02           LDD    2,X
  A55C: 84 00           ANDA   #$00
  A55E: C4 03           ANDB   #$03
  A560: E7 E4           STB    ,S
  A562: EC 04           LDD    4,X
  A564: E7 61           STB    1,S
  A566: CC 00 50        LDD    #$0050
  A569: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A56C: E7 62           STB    2,S
  A56E: E6 61           LDB    1,S
  A570: 26 19           BNE    $A58B
  A572: E6 E4           LDB    ,S
  A574: 86 0A           LDA    #$0A
  A576: 3D              MUL
  A577: C3 2A 08        ADDD   #$2A08
  A57A: 8E 00 08        LDX    #$0008
  A57D: 30 8B           LEAX   D,X
  A57F: 1F 13           TFR    X,U
  A581: EC C4           LDD    ,U
  A583: 84 FF           ANDA   #$FF
  A585: C4 EF           ANDB   #$EF
  A587: ED C4           STD    ,U
  A589: 20 17           BRA    $A5A2
  A58B: E6 E4           LDB    ,S
  A58D: 86 0A           LDA    #$0A
  A58F: 3D              MUL
  A590: C3 2A 08        ADDD   #$2A08
  A593: 8E 00 08        LDX    #$0008
  A596: 30 8B           LEAX   D,X
  A598: 1F 13           TFR    X,U
  A59A: EC C4           LDD    ,U
  A59C: 8A 00           ORA    #$00
  A59E: CA 10           ORB    #$10
  A5A0: ED C4           STD    ,U
  A5A2: E6 62           LDB    2,S
  A5A4: 4F              CLRA
  A5A5: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A5A8: E6 61           LDB    1,S
  A5AA: 4F              CLRA
  A5AB: 34 06           PSHS   A,B
  A5AD: E6 62           LDB    2,S
  A5AF: 4F              CLRA
  A5B0: 34 06           PSHS   A,B
  A5B2: CC 00 04        LDD    #$0004
  A5B5: AE E1           LDX    ,S++
  A5B7: 27 06           BEQ    $A5BF
  A5B9: 58              ASLB
  A5BA: 49              ROLA
  A5BB: 30 1F           LEAX   -1,X
  A5BD: 26 FA           BNE    $A5B9
  A5BF: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  A5C2: 32 62           LEAS   2,S
  A5C4: 32 65           LEAS   5,S
  A5C6: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_18_head_func_1 @ $A5C7: IPC opcode 0x18: Sampling head control function 1
; -------------------------------------------------------------------------
ipc_cmd_18_head_func_1:
  A5C7: 34 06           PSHS   A,B
  A5C9: AE E4           LDX    ,S
  A5CB: EC 02           LDD    2,X
  A5CD: 84 00           ANDA   #$00
  A5CF: C4 03           ANDB   #$03
  A5D1: BE F3 7C        LDX    $F37C
  A5D4: 30 8B           LEAX   D,X
  A5D6: 34 10           PSHS   X
  A5D8: AE 62           LDX    2,S
  A5DA: EC 04           LDD    4,X
  A5DC: E7 F1           STB    [,S++]
  A5DE: 32 62           LEAS   2,S
  A5E0: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_1B_head_func_2 @ $A5E1: IPC opcode 0x1B: Sampling head control function 2
; -------------------------------------------------------------------------
ipc_cmd_1B_head_func_2:
  A5E1: 34 06           PSHS   A,B
  A5E3: AE E4           LDX    ,S
  A5E5: EC 02           LDD    2,X
  A5E7: 84 00           ANDA   #$00
  A5E9: C4 03           ANDB   #$03
  A5EB: 44              LSRA
  A5EC: 56              RORB
  A5ED: BE F3 82        LDX    $F382
  A5F0: 30 8B           LEAX   D,X
  A5F2: 34 10           PSHS   X
  A5F4: AE 62           LDX    2,S
  A5F6: EC 04           LDD    4,X
  A5F8: E7 F1           STB    [,S++]
  A5FA: 32 62           LEAS   2,S
  A5FC: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_1A_head_func_3 @ $A5FD: IPC opcode 0x1A: Sampling head control function 3
; -------------------------------------------------------------------------
ipc_cmd_1A_head_func_3:
  A5FD: 34 06           PSHS   A,B
  A5FF: AE E4           LDX    ,S
  A601: EC 02           LDD    2,X
  A603: 84 00           ANDA   #$00
  A605: C4 03           ANDB   #$03
  A607: BE F3 80        LDX    $F380
  A60A: 30 8B           LEAX   D,X
  A60C: 34 10           PSHS   X
  A60E: AE 62           LDX    2,S
  A610: EC 04           LDD    4,X
  A612: E7 F1           STB    [,S++]
  A614: 32 62           LEAS   2,S
  A616: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_17_head_func_4 @ $A617: IPC opcode 0x17: Sampling head control function 4
; -------------------------------------------------------------------------
ipc_cmd_17_head_func_4:
  A617: 34 06           PSHS   A,B
  A619: AE E4           LDX    ,S
  A61B: EC 02           LDD    2,X
  A61D: 84 00           ANDA   #$00
  A61F: C4 03           ANDB   #$03
  A621: 58              ASLB
  A622: 49              ROLA
  A623: BE F3 7A        LDX    $F37A
  A626: 30 8B           LEAX   D,X
  A628: EE E4           LDU    ,S
  A62A: EC 44           LDD    4,U
  A62C: ED 84           STD    ,X
  A62E: 32 62           LEAS   2,S
  A630: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_19_head_func_5 @ $A631: IPC opcode 0x19: Sampling head control function 5
; -------------------------------------------------------------------------
ipc_cmd_19_head_func_5:
  A631: 34 06           PSHS   A,B
  A633: AE E4           LDX    ,S
  A635: EC 02           LDD    2,X
  A637: 84 00           ANDA   #$00
  A639: C4 03           ANDB   #$03
  A63B: BE F3 7E        LDX    $F37E
  A63E: 30 8B           LEAX   D,X
  A640: 34 10           PSHS   X
  A642: AE 62           LDX    2,S
  A644: EC 04           LDD    4,X
  A646: E7 F1           STB    [,S++]
  A648: 32 62           LEAS   2,S
  A64A: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_1F_head_dac_cfg @ $A64B: IPC opcode 0x1F: Configure sampling head DACs
; -------------------------------------------------------------------------
ipc_cmd_1F_head_dac_cfg:
  A64B: 34 06           PSHS   A,B
  A64D: 32 7B           LEAS   -5,S
  A64F: AE 65           LDX    5,S
  A651: EC 02           LDD    2,X
  A653: 84 00           ANDA   #$00
  A655: C4 03           ANDB   #$03
  A657: E7 E4           STB    ,S
  A659: 4F              CLRA
  A65A: 84 FF           ANDA   #$FF
  A65C: C4 FE           ANDB   #$FE
  A65E: E7 61           STB    1,S
  A660: E6 E4           LDB    ,S
  A662: CA 01           ORB    #$01
  A664: E7 62           STB    2,S
  A666: EC 04           LDD    4,X
  A668: E7 63           STB    3,S
  A66A: CC 00 50        LDD    #$0050
  A66D: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A670: E7 64           STB    4,S
  A672: E6 63           LDB    3,S
  A674: 26 30           BNE    $A6A6
  A676: E6 61           LDB    1,S
  A678: 86 0A           LDA    #$0A
  A67A: 3D              MUL
  A67B: C3 2A 08        ADDD   #$2A08
  A67E: 8E 00 08        LDX    #$0008
  A681: 30 8B           LEAX   D,X
  A683: 1F 13           TFR    X,U
  A685: EC C4           LDD    ,U
  A687: 84 FF           ANDA   #$FF
  A689: C4 FB           ANDB   #$FB
  A68B: ED C4           STD    ,U
  A68D: E6 62           LDB    2,S
  A68F: 86 0A           LDA    #$0A
  A691: 3D              MUL
  A692: C3 2A 08        ADDD   #$2A08
  A695: 8E 00 08        LDX    #$0008
  A698: 30 8B           LEAX   D,X
  A69A: 1F 13           TFR    X,U
  A69C: EC C4           LDD    ,U
  A69E: 84 FF           ANDA   #$FF
  A6A0: C4 FB           ANDB   #$FB
  A6A2: ED C4           STD    ,U
  A6A4: 20 2E           BRA    $A6D4
  A6A6: E6 61           LDB    1,S
  A6A8: 86 0A           LDA    #$0A
  A6AA: 3D              MUL
  A6AB: C3 2A 08        ADDD   #$2A08
  A6AE: 8E 00 08        LDX    #$0008
  A6B1: 30 8B           LEAX   D,X
  A6B3: 1F 13           TFR    X,U
  A6B5: EC C4           LDD    ,U
  A6B7: 8A 00           ORA    #$00
  A6B9: CA 04           ORB    #$04
  A6BB: ED C4           STD    ,U
  A6BD: E6 62           LDB    2,S
  A6BF: 86 0A           LDA    #$0A
  A6C1: 3D              MUL
  A6C2: C3 2A 08        ADDD   #$2A08
  A6C5: 8E 00 08        LDX    #$0008
  A6C8: 30 8B           LEAX   D,X
  A6CA: 1F 13           TFR    X,U
  A6CC: EC C4           LDD    ,U
  A6CE: 8A 00           ORA    #$00
  A6D0: CA 04           ORB    #$04
  A6D2: ED C4           STD    ,U
  A6D4: E6 64           LDB    4,S
  A6D6: 4F              CLRA
  A6D7: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A6DA: E6 63           LDB    3,S
  A6DC: 4F              CLRA
  A6DD: 34 06           PSHS   A,B
  A6DF: E6 62           LDB    2,S
  A6E1: 44              LSRA
  A6E2: 56              RORB
  A6E3: 4F              CLRA
  A6E4: 34 06           PSHS   A,B
  A6E6: CC 00 01        LDD    #$0001
  A6E9: AE E1           LDX    ,S++
  A6EB: 27 06           BEQ    $A6F3
  A6ED: 58              ASLB
  A6EE: 49              ROLA
  A6EF: 30 1F           LEAX   -1,X
  A6F1: 26 FA           BNE    $A6ED
  A6F3: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  A6F6: 32 62           LEAS   2,S
  A6F8: E6 61           LDB    1,S
  A6FA: 86 02           LDA    #$02
  A6FC: 3D              MUL
  A6FD: BE F3 70        LDX    $F370
  A700: 30 8B           LEAX   D,X
  A702: 34 10           PSHS   X
  A704: E6 65           LDB    5,S
  A706: 86 02           LDA    #$02
  A708: 3D              MUL
  A709: 34 06           PSHS   A,B
  A70B: E6 65           LDB    5,S
  A70D: 86 04           LDA    #$04
  A70F: 3D              MUL
  A710: C3 41 84        ADDD   #$4184
  A713: E3 E1           ADDD   ,S++
  A715: 1F 01           TFR    D,X
  A717: EC 84           LDD    ,X
  A719: ED F1           STD    [,S++]
  A71B: E6 62           LDB    2,S
  A71D: 86 02           LDA    #$02
  A71F: 3D              MUL
  A720: BE F3 70        LDX    $F370
  A723: 30 8B           LEAX   D,X
  A725: 34 10           PSHS   X
  A727: E6 65           LDB    5,S
  A729: 86 02           LDA    #$02
  A72B: 3D              MUL
  A72C: 34 06           PSHS   A,B
  A72E: E6 66           LDB    6,S
  A730: 86 04           LDA    #$04
  A732: 3D              MUL
  A733: C3 41 84        ADDD   #$4184
  A736: E3 E1           ADDD   ,S++
  A738: 1F 01           TFR    D,X
  A73A: EC 84           LDD    ,X
  A73C: ED F1           STD    [,S++]
  A73E: 32 67           LEAS   7,S
  A740: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_11_read_head_eeprom @ $A741: IPC opcode 0x11: Read sampling head EEPROM block
; -------------------------------------------------------------------------
ipc_cmd_11_read_head_eeprom:
  A741: 34 06           PSHS   A,B
  A743: 32 7D           LEAS   -3,S
  A745: AE 63           LDX    3,S
  A747: EC 02           LDD    2,X
  A749: 84 00           ANDA   #$00
  A74B: C4 03           ANDB   #$03
  A74D: E7 E4           STB    ,S
  A74F: EC 04           LDD    4,X
  A751: E7 61           STB    1,S
  A753: CC 00 50        LDD    #$0050
  A756: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A759: E7 62           STB    2,S
  A75B: E6 61           LDB    1,S
  A75D: 26 25           BNE    $A784
  A75F: E6 E4           LDB    ,S
  A761: 4F              CLRA
  A762: BE F3 76        LDX    $F376
  A765: 30 8B           LEAX   D,X
  A767: C6 80           LDB    #$80
  A769: E7 84           STB    ,X
  A76B: E6 E4           LDB    ,S
  A76D: 86 0A           LDA    #$0A
  A76F: 3D              MUL
  A770: C3 2A 08        ADDD   #$2A08
  A773: 8E 00 08        LDX    #$0008
  A776: 30 8B           LEAX   D,X
  A778: 1F 13           TFR    X,U
  A77A: EC C4           LDD    ,U
  A77C: 84 FF           ANDA   #$FF
  A77E: C4 FE           ANDB   #$FE
  A780: ED C4           STD    ,U
  A782: 20 61           BRA    $A7E5
  A784: E6 E4           LDB    ,S
  A786: 86 0A           LDA    #$0A
  A788: 3D              MUL
  A789: C3 2A 08        ADDD   #$2A08
  A78C: 8E 00 08        LDX    #$0008
  A78F: 30 8B           LEAX   D,X
  A791: EC 84           LDD    ,X
  A793: 84 00           ANDA   #$00
  A795: C4 02           ANDB   #$02
  A797: ED 7E           STD    -2,S
  A799: 27 1D           BEQ    $A7B8
  A79B: E6 E4           LDB    ,S
  A79D: 4F              CLRA
  A79E: BE F3 76        LDX    $F376
  A7A1: 30 8B           LEAX   D,X
  A7A3: 34 10           PSHS   X
  A7A5: E6 62           LDB    2,S
  A7A7: 86 02           LDA    #$02
  A7A9: 3D              MUL
  A7AA: C3 41 FE        ADDD   #$41FE
  A7AD: 8E 00 01        LDX    #$0001
  A7B0: 30 8B           LEAX   D,X
  A7B2: E6 84           LDB    ,X
  A7B4: E7 F1           STB    [,S++]
  A7B6: 20 16           BRA    $A7CE
  A7B8: E6 E4           LDB    ,S
  A7BA: 4F              CLRA
  A7BB: BE F3 76        LDX    $F376
  A7BE: 30 8B           LEAX   D,X
  A7C0: 34 10           PSHS   X
  A7C2: E6 62           LDB    2,S
  A7C4: 86 02           LDA    #$02
  A7C6: 3D              MUL
  A7C7: 8E 41 FE        LDX    #$41FE
  A7CA: E6 8B           LDB    D,X
  A7CC: E7 F1           STB    [,S++]
  A7CE: E6 E4           LDB    ,S
  A7D0: 86 0A           LDA    #$0A
  A7D2: 3D              MUL
  A7D3: C3 2A 08        ADDD   #$2A08
  A7D6: 8E 00 08        LDX    #$0008
  A7D9: 30 8B           LEAX   D,X
  A7DB: 1F 13           TFR    X,U
  A7DD: EC C4           LDD    ,U
  A7DF: 8A 00           ORA    #$00
  A7E1: CA 01           ORB    #$01
  A7E3: ED C4           STD    ,U
  A7E5: E6 62           LDB    2,S
  A7E7: 4F              CLRA
  A7E8: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A7EB: E6 61           LDB    1,S
  A7ED: 4F              CLRA
  A7EE: 34 06           PSHS   A,B
  A7F0: E6 62           LDB    2,S
  A7F2: 4F              CLRA
  A7F3: 34 06           PSHS   A,B
  A7F5: CC 00 04        LDD    #$0004
  A7F8: AE E1           LDX    ,S++
  A7FA: 27 06           BEQ    $A802
  A7FC: 58              ASLB
  A7FD: 49              ROLA
  A7FE: 30 1F           LEAX   -1,X
  A800: 26 FA           BNE    $A7FC
  A802: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  A805: 32 62           LEAS   2,S
  A807: 32 65           LEAS   5,S
  A809: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_12_write_head_eeprom @ $A80A: IPC opcode 0x12: Write sampling head EEPROM block
; -------------------------------------------------------------------------
ipc_cmd_12_write_head_eeprom:
  A80A: 34 06           PSHS   A,B
  A80C: 32 7D           LEAS   -3,S
  A80E: AE 63           LDX    3,S
  A810: EC 02           LDD    2,X
  A812: 84 00           ANDA   #$00
  A814: C4 03           ANDB   #$03
  A816: E7 E4           STB    ,S
  A818: EC 04           LDD    4,X
  A81A: E7 61           STB    1,S
  A81C: CC 00 50        LDD    #$0050
  A81F: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A822: E7 62           STB    2,S
  A824: E6 61           LDB    1,S
  A826: C1 01           CMPB   #$01
  A828: 26 46           BNE    $A870
  A82A: E6 E4           LDB    ,S
  A82C: 86 0A           LDA    #$0A
  A82E: 3D              MUL
  A82F: C3 2A 08        ADDD   #$2A08
  A832: 8E 00 08        LDX    #$0008
  A835: 30 8B           LEAX   D,X
  A837: 1F 13           TFR    X,U
  A839: EC C4           LDD    ,U
  A83B: 84 FF           ANDA   #$FF
  A83D: C4 FD           ANDB   #$FD
  A83F: ED C4           STD    ,U
  A841: E6 E4           LDB    ,S
  A843: 86 0A           LDA    #$0A
  A845: 3D              MUL
  A846: C3 2A 08        ADDD   #$2A08
  A849: 8E 00 08        LDX    #$0008
  A84C: 30 8B           LEAX   D,X
  A84E: EC 84           LDD    ,X
  A850: 84 00           ANDA   #$00
  A852: C4 01           ANDB   #$01
  A854: ED 7E           STD    -2,S
  A856: 27 61           BEQ    $A8B9
  A858: E6 E4           LDB    ,S
  A85A: 4F              CLRA
  A85B: BE F3 76        LDX    $F376
  A85E: 30 8B           LEAX   D,X
  A860: 34 10           PSHS   X
  A862: E6 62           LDB    2,S
  A864: 86 02           LDA    #$02
  A866: 3D              MUL
  A867: 8E 41 FE        LDX    #$41FE
  A86A: E6 8B           LDB    D,X
  A86C: E7 F1           STB    [,S++]
  A86E: 20 49           BRA    $A8B9
  A870: E6 E4           LDB    ,S
  A872: 86 0A           LDA    #$0A
  A874: 3D              MUL
  A875: C3 2A 08        ADDD   #$2A08
  A878: 8E 00 08        LDX    #$0008
  A87B: 30 8B           LEAX   D,X
  A87D: 1F 13           TFR    X,U
  A87F: EC C4           LDD    ,U
  A881: 8A 00           ORA    #$00
  A883: CA 02           ORB    #$02
  A885: ED C4           STD    ,U
  A887: E6 E4           LDB    ,S
  A889: 86 0A           LDA    #$0A
  A88B: 3D              MUL
  A88C: C3 2A 08        ADDD   #$2A08
  A88F: 8E 00 08        LDX    #$0008
  A892: 30 8B           LEAX   D,X
  A894: EC 84           LDD    ,X
  A896: 84 00           ANDA   #$00
  A898: C4 01           ANDB   #$01
  A89A: ED 7E           STD    -2,S
  A89C: 27 1B           BEQ    $A8B9
  A89E: E6 E4           LDB    ,S
  A8A0: 4F              CLRA
  A8A1: BE F3 76        LDX    $F376
  A8A4: 30 8B           LEAX   D,X
  A8A6: 34 10           PSHS   X
  A8A8: E6 62           LDB    2,S
  A8AA: 86 02           LDA    #$02
  A8AC: 3D              MUL
  A8AD: C3 41 FE        ADDD   #$41FE
  A8B0: 8E 00 01        LDX    #$0001
  A8B3: 30 8B           LEAX   D,X
  A8B5: E6 84           LDB    ,X
  A8B7: E7 F1           STB    [,S++]
  A8B9: E6 62           LDB    2,S
  A8BB: 4F              CLRA
  A8BC: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A8BF: 32 65           LEAS   5,S
  A8C1: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_13_verify_head_eeprom @ $A8C2: IPC opcode 0x13: Verify sampling head EEPROM checksum
; -------------------------------------------------------------------------
ipc_cmd_13_verify_head_eeprom:
  A8C2: 34 06           PSHS   A,B
  A8C4: 32 7D           LEAS   -3,S
  A8C6: AE 63           LDX    3,S
  A8C8: EC 02           LDD    2,X
  A8CA: 84 00           ANDA   #$00
  A8CC: C4 03           ANDB   #$03
  A8CE: E7 E4           STB    ,S
  A8D0: EC 04           LDD    4,X
  A8D2: E7 61           STB    1,S
  A8D4: EC 06           LDD    6,X
  A8D6: E7 62           STB    2,S
  A8D8: C1 01           CMPB   #$01
  A8DA: 26 4C           BNE    $A928
  A8DC: E6 E4           LDB    ,S
  A8DE: 86 02           LDA    #$02
  A8E0: 3D              MUL
  A8E1: 8E 41 FE        LDX    #$41FE
  A8E4: 30 8B           LEAX   D,X
  A8E6: E6 61           LDB    1,S
  A8E8: E7 84           STB    ,X
  A8EA: E6 E4           LDB    ,S
  A8EC: 86 0A           LDA    #$0A
  A8EE: 3D              MUL
  A8EF: C3 2A 08        ADDD   #$2A08
  A8F2: 8E 00 08        LDX    #$0008
  A8F5: 30 8B           LEAX   D,X
  A8F7: EC 84           LDD    ,X
  A8F9: 84 00           ANDA   #$00
  A8FB: C4 01           ANDB   #$01
  A8FD: ED 7E           STD    -2,S
  A8FF: 27 72           BEQ    $A973
  A901: E6 E4           LDB    ,S
  A903: 86 0A           LDA    #$0A
  A905: 3D              MUL
  A906: C3 2A 08        ADDD   #$2A08
  A909: 8E 00 08        LDX    #$0008
  A90C: 30 8B           LEAX   D,X
  A90E: EC 84           LDD    ,X
  A910: 84 00           ANDA   #$00
  A912: C4 02           ANDB   #$02
  A914: 10 83 00 00     CMPD   #$0000
  A918: 26 59           BNE    $A973
  A91A: E6 E4           LDB    ,S
  A91C: 4F              CLRA
  A91D: BE F3 76        LDX    $F376
  A920: 30 8B           LEAX   D,X
  A922: E6 61           LDB    1,S
  A924: E7 84           STB    ,X
  A926: 20 4B           BRA    $A973
  A928: E6 E4           LDB    ,S
  A92A: 86 02           LDA    #$02
  A92C: 3D              MUL
  A92D: C3 41 FE        ADDD   #$41FE
  A930: 8E 00 01        LDX    #$0001
  A933: 30 8B           LEAX   D,X
  A935: E6 61           LDB    1,S
  A937: E7 84           STB    ,X
  A939: E6 E4           LDB    ,S
  A93B: 86 0A           LDA    #$0A
  A93D: 3D              MUL
  A93E: C3 2A 08        ADDD   #$2A08
  A941: 8E 00 08        LDX    #$0008
  A944: 30 8B           LEAX   D,X
  A946: EC 84           LDD    ,X
  A948: 84 00           ANDA   #$00
  A94A: C4 01           ANDB   #$01
  A94C: ED 7E           STD    -2,S
  A94E: 27 23           BEQ    $A973
  A950: E6 E4           LDB    ,S
  A952: 86 0A           LDA    #$0A
  A954: 3D              MUL
  A955: C3 2A 08        ADDD   #$2A08
  A958: 8E 00 08        LDX    #$0008
  A95B: 30 8B           LEAX   D,X
  A95D: EC 84           LDD    ,X
  A95F: 84 00           ANDA   #$00
  A961: C4 02           ANDB   #$02
  A963: ED 7E           STD    -2,S
  A965: 27 0C           BEQ    $A973
  A967: E6 E4           LDB    ,S
  A969: 4F              CLRA
  A96A: BE F3 76        LDX    $F376
  A96D: 30 8B           LEAX   D,X
  A96F: E6 61           LDB    1,S
  A971: E7 84           STB    ,X
  A973: 32 65           LEAS   5,S
  A975: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_14_eeprom_ewen @ $A976: IPC opcode 0x14: Enable sampling head EEPROM write
; -------------------------------------------------------------------------
ipc_cmd_14_eeprom_ewen:
  A976: 34 06           PSHS   A,B
  A978: AE E4           LDX    ,S
  A97A: EC 02           LDD    2,X
  A97C: 84 00           ANDA   #$00
  A97E: C4 03           ANDB   #$03
  A980: 44              LSRA
  A981: 56              RORB
  A982: BE F3 74        LDX    $F374
  A985: 30 8B           LEAX   D,X
  A987: 34 10           PSHS   X
  A989: AE 62           LDX    2,S
  A98B: EC 04           LDD    4,X
  A98D: E7 F1           STB    [,S++]
  A98F: 32 62           LEAS   2,S
  A991: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_15_eeprom_ewds @ $A992: IPC opcode 0x15: Disable sampling head EEPROM write
; -------------------------------------------------------------------------
ipc_cmd_15_eeprom_ewds:
  A992: 34 06           PSHS   A,B
  A994: AE E4           LDX    ,S
  A996: EC 02           LDD    2,X
  A998: 84 00           ANDA   #$00
  A99A: C4 03           ANDB   #$03
  A99C: BE F3 78        LDX    $F378
  A99F: 30 8B           LEAX   D,X
  A9A1: 34 10           PSHS   X
  A9A3: AE 62           LDX    2,S
  A9A5: EC 04           LDD    4,X
  A9A7: E7 F1           STB    [,S++]
  A9A9: 32 62           LEAS   2,S
  A9AB: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_1C_read_diag_adc @ $A9AC: IPC opcode 0x1C: Read diagnostic ADC node
; -------------------------------------------------------------------------
ipc_cmd_1C_read_diag_adc:
  A9AC: 34 06           PSHS   A,B
  A9AE: 32 7D           LEAS   -3,S
  A9B0: AE 63           LDX    3,S
  A9B2: EC 02           LDD    2,X
  A9B4: 84 00           ANDA   #$00
  A9B6: C4 03           ANDB   #$03
  A9B8: E7 E4           STB    ,S
  A9BA: EC 04           LDD    4,X
  A9BC: E7 61           STB    1,S
  A9BE: CC 00 50        LDD    #$0050
  A9C1: BD 81 26        JSR    $8126                ; -> set_cc_reg
  A9C4: E7 62           STB    2,S
  A9C6: E6 61           LDB    1,S
  A9C8: 26 19           BNE    $A9E3
  A9CA: E6 E4           LDB    ,S
  A9CC: 86 0A           LDA    #$0A
  A9CE: 3D              MUL
  A9CF: C3 2A 08        ADDD   #$2A08
  A9D2: 8E 00 08        LDX    #$0008
  A9D5: 30 8B           LEAX   D,X
  A9D7: 1F 13           TFR    X,U
  A9D9: EC C4           LDD    ,U
  A9DB: 84 FF           ANDA   #$FF
  A9DD: C4 F7           ANDB   #$F7
  A9DF: ED C4           STD    ,U
  A9E1: 20 17           BRA    $A9FA
  A9E3: E6 E4           LDB    ,S
  A9E5: 86 0A           LDA    #$0A
  A9E7: 3D              MUL
  A9E8: C3 2A 08        ADDD   #$2A08
  A9EB: 8E 00 08        LDX    #$0008
  A9EE: 30 8B           LEAX   D,X
  A9F0: 1F 13           TFR    X,U
  A9F2: EC C4           LDD    ,U
  A9F4: 8A 00           ORA    #$00
  A9F6: CA 08           ORB    #$08
  A9F8: ED C4           STD    ,U
  A9FA: E6 62           LDB    2,S
  A9FC: 4F              CLRA
  A9FD: BD 81 26        JSR    $8126                ; -> set_cc_reg
  AA00: E6 E4           LDB    ,S
  AA02: C4 02           ANDB   #$02
  AA04: C1 00           CMPB   #$00
  AA06: 26 32           BNE    $AA3A
  AA08: F6 40 DA        LDB    $40DA
  AA0B: 27 0F           BEQ    $AA1C
  AA0D: E6 61           LDB    1,S
  AA0F: 4F              CLRA
  AA10: 34 06           PSHS   A,B
  AA12: CC 00 08        LDD    #$0008
  AA15: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  AA18: 32 62           LEAS   2,S
  AA1A: 20 4E           BRA    $AA6A
  AA1C: E6 61           LDB    1,S
  AA1E: 4F              CLRA
  AA1F: 34 06           PSHS   A,B
  AA21: E6 62           LDB    2,S
  AA23: 4F              CLRA
  AA24: 34 06           PSHS   A,B
  AA26: CC 00 04        LDD    #$0004
  AA29: AE E1           LDX    ,S++
  AA2B: 27 06           BEQ    $AA33
  AA2D: 58              ASLB
  AA2E: 49              ROLA
  AA2F: 30 1F           LEAX   -1,X
  AA31: 26 FA           BNE    $AA2D
  AA33: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  AA36: 32 62           LEAS   2,S
  AA38: 20 30           BRA    $AA6A
  AA3A: F6 40 DB        LDB    $40DB
  AA3D: 27 0F           BEQ    $AA4E
  AA3F: E6 61           LDB    1,S
  AA41: 4F              CLRA
  AA42: 34 06           PSHS   A,B
  AA44: CC 00 20        LDD    #$0020
  AA47: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  AA4A: 32 62           LEAS   2,S
  AA4C: 20 1C           BRA    $AA6A
  AA4E: E6 61           LDB    1,S
  AA50: 4F              CLRA
  AA51: 34 06           PSHS   A,B
  AA53: E6 62           LDB    2,S
  AA55: 4F              CLRA
  AA56: 34 06           PSHS   A,B
  AA58: CC 00 04        LDD    #$0004
  AA5B: AE E1           LDX    ,S++
  AA5D: 27 06           BEQ    $AA65
  AA5F: 58              ASLB
  AA60: 49              ROLA
  AA61: 30 1F           LEAX   -1,X
  AA63: 26 FA           BNE    $AA5F
  AA65: BD AE BA        JSR    $AEBA                ; -> set_misc_analog_bits
  AA68: 32 62           LEAS   2,S
  AA6A: 32 65           LEAS   5,S
  AA6C: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_1D_set_misc_analog @ $AA6D: IPC opcode 0x1D: Set misc analog control bits
; -------------------------------------------------------------------------
ipc_cmd_1D_set_misc_analog:
  AA6D: 34 06           PSHS   A,B
  AA6F: AE E4           LDX    ,S
  AA71: EC 02           LDD    2,X
  AA73: 84 00           ANDA   #$00
  AA75: C4 03           ANDB   #$03
  AA77: 58              ASLB
  AA78: 49              ROLA
  AA79: BE F3 86        LDX    $F386
  AA7C: 30 8B           LEAX   D,X
  AA7E: 34 10           PSHS   X
  AA80: AE 62           LDX    2,S
  AA82: EC 04           LDD    4,X
  AA84: 43              COMA
  AA85: 53              COMB
  AA86: 58              ASLB
  AA87: 49              ROLA
  AA88: 58              ASLB
  AA89: 49              ROLA
  AA8A: 58              ASLB
  AA8B: 49              ROLA
  AA8C: 58              ASLB
  AA8D: 49              ROLA
  AA8E: ED F1           STD    [,S++]
  AA90: 32 62           LEAS   2,S
  AA92: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_1E_set_board_ctrl @ $AA93: IPC opcode 0x1E: Set board control register ($6820)
; -------------------------------------------------------------------------
ipc_cmd_1E_set_board_ctrl:
  AA93: 34 06           PSHS   A,B
  AA95: AE E4           LDX    ,S
  AA97: EC 02           LDD    2,X
  AA99: 84 00           ANDA   #$00
  AA9B: C4 03           ANDB   #$03
  AA9D: 58              ASLB
  AA9E: 49              ROLA
  AA9F: BE F3 84        LDX    $F384
  AAA2: 30 8B           LEAX   D,X
  AAA4: EE E4           LDU    ,S
  AAA6: EC 44           LDD    4,U
  AAA8: ED 84           STD    ,X
  AAAA: 32 62           LEAS   2,S
  AAAC: 39              RTS

; -------------------------------------------------------------------------
; exec_irq_ack @ $AAAD: Write 1 to $6C00 to clear incoming Executive IRQ
; -------------------------------------------------------------------------
exec_irq_ack:
  AAAD: C6 01           LDB    #$01
  AAAF: E7 9F F3 5E     STB    [$F35E]
  AAB3: 39              RTS

; -------------------------------------------------------------------------
; debounce_head_sense @ $AAB4: Debounce sampling head presence bits into $4168/$4169
; -------------------------------------------------------------------------
debounce_head_sense:
  AAB4: F6 3D 77        LDB    $3D77
  AAB7: 26 1A           BNE    $AAD3
  AAB9: 17 01 3D        LBSR   $ABF9                ; -> read_head_sense_raw
  AABC: F7 40 D4        STB    $40D4
  AABF: F1 41 69        CMPB   $4169                ; HEAD_SENSE_PREV
  AAC2: 27 0A           BEQ    $AACE
  AAC4: C6 01           LDB    #$01
  AAC6: F7 3D 77        STB    $3D77
  AAC9: 5F              CLRB
  AACA: 4F              CLRA
  AACB: 39              RTS
  AACC: 20 2F           BRA    $AAFD
  AACE: 5F              CLRB
  AACF: 4F              CLRA
  AAD0: 39              RTS
  AAD1: 20 2A           BRA    $AAFD
  AAD3: 7F 3D 77        CLR    $3D77
  AAD6: 17 01 20        LBSR   $ABF9                ; -> read_head_sense_raw
  AAD9: 34 06           PSHS   A,B
  AADB: F6 40 D4        LDB    $40D4
  AADE: 4F              CLRA
  AADF: 10 A3 E1        CMPD   ,S++
  AAE2: 26 16           BNE    $AAFA
  AAE4: F6 41 69        LDB    $4169                ; HEAD_SENSE_PREV
  AAE7: F8 40 D4        EORB   $40D4
  AAEA: F7 41 68        STB    $4168                ; HEAD_SENSE_DEBOUNCED
  AAED: F6 40 D4        LDB    $40D4
  AAF0: F7 41 69        STB    $4169                ; HEAD_SENSE_PREV
  AAF3: F6 41 68        LDB    $4168                ; HEAD_SENSE_DEBOUNCED
  AAF6: 4F              CLRA
  AAF7: 39              RTS
  AAF8: 20 03           BRA    $AAFD
  AAFA: 5F              CLRB
  AAFB: 4F              CLRA
  AAFC: 39              RTS
  AAFD: 39              RTS

; -------------------------------------------------------------------------
; read_wfm_dot_count @ $AAFE: Read Ch A/B waveform address counter ($600C/$600E) minus dot-filter delay
; -------------------------------------------------------------------------
read_wfm_dot_count:
  AAFE: 34 04           PSHS   B
  AB00: 32 7E           LEAS   -2,S
  AB02: E6 62           LDB    2,S
  AB04: 4F              CLRA
  AB05: 8E 3F 7E        LDX    #$3F7E
  AB08: E6 8B           LDB    D,X
  AB0A: 4F              CLRA
  AB0B: 34 06           PSHS   A,B
  AB0D: E6 64           LDB    4,S
  AB0F: 86 02           LDA    #$02
  AB11: 3D              MUL
  AB12: BE F3 4E        LDX    $F34E
  AB15: EC 8B           LDD    D,X
  AB17: A3 E1           SUBD   ,S++
  AB19: ED E4           STD    ,S
  AB1B: E6 62           LDB    2,S
  AB1D: 26 17           BNE    $AB36
  AB1F: F6 40 BF        LDB    $40BF                ; INTERLEAVE_MODE
  AB22: C1 80           CMPB   #$80
  AB24: 26 10           BNE    $AB36
  AB26: EC E4           LDD    ,S
  AB28: 27 0C           BEQ    $AB36
  AB2A: F6 3F 7F        LDB    $3F7F
  AB2D: 4F              CLRA
  AB2E: 34 06           PSHS   A,B
  AB30: EC 62           LDD    2,S
  AB32: E3 E1           ADDD   ,S++
  AB34: ED E4           STD    ,S
  AB36: E6 62           LDB    2,S
  AB38: C1 01           CMPB   #$01
  AB3A: 26 17           BNE    $AB53
  AB3C: F6 40 BF        LDB    $40BF                ; INTERLEAVE_MODE
  AB3F: C1 40           CMPB   #$40
  AB41: 26 10           BNE    $AB53
  AB43: EC E4           LDD    ,S
  AB45: 27 0C           BEQ    $AB53
  AB47: F6 3F 7E        LDB    $3F7E
  AB4A: 4F              CLRA
  AB4B: 34 06           PSHS   A,B
  AB4D: EC 62           LDD    2,S
  AB4F: E3 E1           ADDD   ,S++
  AB51: ED E4           STD    ,S
  AB53: EC E4           LDD    ,S
  AB55: 32 63           LEAS   3,S
  AB57: 39              RTS

; -------------------------------------------------------------------------
; read_acq_status @ $AB58: Read ACQ_STATUS_FPGA_REG ($6000)
; -------------------------------------------------------------------------
read_acq_status:
  AB58: E6 9F F3 3A     LDB    [$F33A]
  AB5C: 4F              CLRA
  AB5D: 39              RTS

; -------------------------------------------------------------------------
; set_var_gain_dac @ $AB5E: Program variable gain DAC ($7018/$701A) and mux
; -------------------------------------------------------------------------
set_var_gain_dac:
  AB5E: 34 04           PSHS   B
  AB60: 32 7D           LEAS   -3,S
  AB62: C6 40           LDB    #$40
  AB64: A6 63           LDA    3,S
  AB66: 27 04           BEQ    $AB6C
  AB68: 58              ASLB
  AB69: 4A              DECA
  AB6A: 26 FC           BNE    $AB68
  AB6C: E7 E4           STB    ,S
  AB6E: E6 67           LDB    7,S
  AB70: 86 0B           LDA    #$0B
  AB72: 3D              MUL
  AB73: C3 3D 18        ADDD   #$3D18
  AB76: ED 61           STD    1,S
  AB78: AE 61           LDX    1,S
  AB7A: E6 04           LDB    4,X
  AB7C: C1 02           CMPB   #$02
  AB7E: 26 0C           BNE    $AB8C
  AB80: E6 9F F3 3E     LDB    [$F33E]
  AB84: EA E4           ORB    ,S
  AB86: E7 9F F3 3E     STB    [$F33E]
  AB8A: 20 0F           BRA    $AB9B
  AB8C: E6 E4           LDB    ,S
  AB8E: 53              COMB
  AB8F: 34 04           PSHS   B
  AB91: E6 9F F3 3E     LDB    [$F33E]
  AB95: E4 E0           ANDB   ,S+
  AB97: E7 9F F3 3E     STB    [$F33E]
  AB9B: E6 63           LDB    3,S
  AB9D: 86 02           LDA    #$02
  AB9F: 3D              MUL
  ABA0: BE F3 5A        LDX    $F35A
  ABA3: 30 8B           LEAX   D,X
  ABA5: 34 10           PSHS   X
  ABA7: EC 63           LDD    3,S
  ABA9: C3 00 05        ADDD   #$0005
  ABAC: 34 06           PSHS   A,B
  ABAE: E6 67           LDB    7,S
  ABB0: 86 02           LDA    #$02
  ABB2: 3D              MUL
  ABB3: E3 E1           ADDD   ,S++
  ABB5: 1F 01           TFR    D,X
  ABB7: EC 84           LDD    ,X
  ABB9: ED F1           STD    [,S++]
  ABBB: E6 63           LDB    3,S
  ABBD: 4F              CLRA
  ABBE: E3 61           ADDD   1,S
  ABC0: 8E 00 09        LDX    #$0009
  ABC3: 30 8B           LEAX   D,X
  ABC5: E6 84           LDB    ,X
  ABC7: 4F              CLRA
  ABC8: 34 06           PSHS   A,B
  ABCA: E6 65           LDB    5,S
  ABCC: 4F              CLRA
  ABCD: 17 02 D9        LBSR   $AEA9                ; -> write_dac_mux
  ABD0: 32 62           LEAS   2,S
  ABD2: 32 64           LEAS   4,S
  ABD4: 39              RTS

; -------------------------------------------------------------------------
; set_led_pattern @ $ABD5: Write active-low LED pattern to $6810 and shadow $3F80
; -------------------------------------------------------------------------
set_led_pattern:
  ABD5: 34 04           PSHS   B
  ABD7: E6 E4           LDB    ,S
  ABD9: 86 02           LDA    #$02
  ABDB: 3D              MUL
  ABDC: 34 06           PSHS   A,B
  ABDE: E6 66           LDB    6,S
  ABE0: 86 0B           LDA    #$0B
  ABE2: 3D              MUL
  ABE3: C3 3D 18        ADDD   #$3D18
  ABE6: E3 E1           ADDD   ,S++
  ABE8: 1F 01           TFR    D,X
  ABEA: EC 84           LDD    ,X
  ABEC: 34 06           PSHS   A,B
  ABEE: E6 62           LDB    2,S
  ABF0: 4F              CLRA
  ABF1: 17 02 98        LBSR   $AE8C                ; -> write_comp_ref_dac
  ABF4: 32 62           LEAS   2,S
  ABF6: 32 61           LEAS   1,S
  ABF8: 39              RTS

; -------------------------------------------------------------------------
; read_head_sense_raw @ $ABF9: Read raw sampling head sense lines from $3C4A and ~$6810[7:4]
; -------------------------------------------------------------------------
read_head_sense_raw:
  ABF9: 32 7E           LEAS   -2,S
  ABFB: 6F E4           CLR    ,S
  ABFD: 6F 61           CLR    1,S
  ABFF: 20 2A           BRA    $AC2B
  AC01: E6 61           LDB    1,S
  AC03: 86 04           LDA    #$04
  AC05: 3D              MUL
  AC06: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  AC09: 8E 00 02        LDX    #$0002
  AC0C: 30 8B           LEAX   D,X
  AC0E: E6 84           LDB    ,X
  AC10: C1 00           CMPB   #$00
  AC12: 26 15           BNE    $AC29
  AC14: E6 61           LDB    1,S
  AC16: 86 04           LDA    #$04
  AC18: 3D              MUL
  AC19: C3 3C 4A        ADDD   #$3C4A               ; HEAD_SENSE_SHADOW
  AC1C: 8E 00 01        LDX    #$0001
  AC1F: 30 8B           LEAX   D,X
  AC21: 34 10           PSHS   X
  AC23: E6 62           LDB    2,S
  AC25: EA F1           ORB    [,S++]
  AC27: E7 E4           STB    ,S
  AC29: 6C 61           INC    1,S
  AC2B: E6 61           LDB    1,S
  AC2D: C1 04           CMPB   #$04
  AC2F: 25 D0           BCS    $AC01
  AC31: E6 9F F3 64     LDB    [$F364]
  AC35: 53              COMB
  AC36: C4 F0           ANDB   #$F0
  AC38: 34 04           PSHS   B
  AC3A: E6 61           LDB    1,S
  AC3C: EA E0           ORB    ,S+
  AC3E: E7 E4           STB    ,S
  AC40: 4F              CLRA
  AC41: 32 62           LEAS   2,S
  AC43: 39              RTS

; -------------------------------------------------------------------------
; read_diag_adc @ $AC44: Select mux ($700C), start ($7000=1), poll ($7010 bit 0), read 8-bit ADC
; -------------------------------------------------------------------------
read_diag_adc:
  AC44: 34 04           PSHS   B
  AC46: 32 7F           LEAS   -1,S
  AC48: E6 61           LDB    1,S
  AC4A: E7 9F F3 60     STB    [$F360]
  AC4E: E6 9F F3 62     LDB    [$F362]
  AC52: E7 E4           STB    ,S
  AC54: C6 01           LDB    #$01
  AC56: E7 9F F3 62     STB    [$F362]
  AC5A: E6 9F F3 3C     LDB    [$F33C]
  AC5E: C4 01           ANDB   #$01
  AC60: C1 01           CMPB   #$01
  AC62: 26 F6           BNE    $AC5A
  AC64: E6 9F F3 62     LDB    [$F362]
  AC68: 4F              CLRA
  AC69: 32 62           LEAS   2,S
  AC6B: 39              RTS

; -------------------------------------------------------------------------
; set_input_mux @ $AC6C: Select inverted 3-bit input source for Ch A/B in $7004
; -------------------------------------------------------------------------
set_input_mux:
  AC6C: 34 04           PSHS   B
  AC6E: 32 7E           LEAS   -2,S
  AC70: C6 01           LDB    #$01
  AC72: E0 62           SUBB   2,S
  AC74: 86 03           LDA    #$03
  AC76: 3D              MUL
  AC77: E7 61           STB    1,S
  AC79: E6 9F F3 3E     LDB    [$F33E]
  AC7D: E7 E4           STB    ,S
  AC7F: C6 07           LDB    #$07
  AC81: A6 61           LDA    1,S
  AC83: 27 04           BEQ    $AC89
  AC85: 58              ASLB
  AC86: 4A              DECA
  AC87: 26 FC           BNE    $AC85
  AC89: 53              COMB
  AC8A: 34 04           PSHS   B
  AC8C: E6 61           LDB    1,S
  AC8E: E4 E0           ANDB   ,S+
  AC90: E7 E4           STB    ,S
  AC92: C6 07           LDB    #$07
  AC94: E0 66           SUBB   6,S
  AC96: A6 61           LDA    1,S
  AC98: 27 04           BEQ    $AC9E
  AC9A: 58              ASLB
  AC9B: 4A              DECA
  AC9C: 26 FC           BNE    $AC9A
  AC9E: 34 04           PSHS   B
  ACA0: E6 61           LDB    1,S
  ACA2: EA E0           ORB    ,S+
  ACA4: E7 E4           STB    ,S
  ACA6: E7 9F F3 3E     STB    [$F33E]
  ACAA: 32 63           LEAS   3,S
  ACAC: 39              RTS

; -------------------------------------------------------------------------
; write_sig_offset_dac @ $ACAD: Write 16-bit Signal Offset DAC ($7415/$7419) and trigger (+2)
; -------------------------------------------------------------------------
write_sig_offset_dac:
  ACAD: 34 04           PSHS   B
  ACAF: 32 7E           LEAS   -2,S
  ACB1: E6 62           LDB    2,S
  ACB3: 86 02           LDA    #$02
  ACB5: 3D              MUL
  ACB6: 8E F3 50        LDX    #$F350
  ACB9: EC 8B           LDD    D,X
  ACBB: ED E4           STD    ,S
  ACBD: EC 65           LDD    5,S
  ACBF: ED F4           STD    [,S]
  ACC1: C6 01           LDB    #$01
  ACC3: AE E4           LDX    ,S
  ACC5: E7 02           STB    2,X
  ACC7: 32 63           LEAS   3,S
  ACC9: 39              RTS

; -------------------------------------------------------------------------
; set_acq_ctrl_bits @ $ACCA: Set or clear bitmask in ACQ_CTRL_REG ($6008)
; -------------------------------------------------------------------------
set_acq_ctrl_bits:
  ACCA: 34 04           PSHS   B
  ACCC: E6 64           LDB    4,S
  ACCE: C1 01           CMPB   #$01
  ACD0: 26 0C           BNE    $ACDE
  ACD2: E6 9F F3 36     LDB    [$F336]
  ACD6: EA E4           ORB    ,S
  ACD8: E7 9F F3 36     STB    [$F336]
  ACDC: 20 0F           BRA    $ACED
  ACDE: E6 E4           LDB    ,S
  ACE0: 53              COMB
  ACE1: 34 04           PSHS   B
  ACE3: E6 9F F3 36     LDB    [$F336]
  ACE7: E4 E0           ANDB   ,S+
  ACE9: E7 9F F3 36     STB    [$F336]
  ACED: 32 61           LEAS   1,S
  ACEF: 39              RTS

; -------------------------------------------------------------------------
; set_gain_stage_and_dac @ $ACF0: Program attenuator ($7004[7:6]) and var gain DAC ($7018/$701A)
; -------------------------------------------------------------------------
set_gain_stage_and_dac:
  ACF0: 34 04           PSHS   B
  ACF2: 32 79           LEAS   -7,S
  ACF4: C6 40           LDB    #$40
  ACF6: A6 67           LDA    7,S
  ACF8: 27 04           BEQ    $ACFE
  ACFA: 58              ASLB
  ACFB: 4A              DECA
  ACFC: 26 FC           BNE    $ACFA
  ACFE: E7 E4           STB    ,S
  AD00: E6 6B           LDB    11,S
  AD02: BD EE AA        JSR    $EEAA                ; -> crt_b0_EEAA
  AD05: 34 06           PSHS   A,B
  AD07: 34 40           PSHS   U
  AD09: CC 00 00        LDD    #$0000
  AD0C: CE 43 48        LDU    #$4348
  AD0F: BD EA B8        JSR    $EAB8                ; -> crt_b0_EAB8
  AD12: ED 65           STD    5,S
  AD14: EF 63           STU    3,S
  AD16: E6 6B           LDB    11,S
  AD18: C1 14           CMPB   #$14
  AD1A: 24 35           BCC    $AD51
  AD1C: E6 67           LDB    7,S
  AD1E: 86 02           LDA    #$02
  AD20: 3D              MUL
  AD21: BE F3 5A        LDX    $F35A
  AD24: 30 8B           LEAX   D,X
  AD26: 34 10           PSHS   X
  AD28: 5F              CLRB
  AD29: 4F              CLRA
  AD2A: 34 06           PSHS   A,B
  AD2C: EC 69           LDD    9,S
  AD2E: EE 67           LDU    7,S
  AD30: 34 06           PSHS   A,B
  AD32: 34 40           PSHS   U
  AD34: E6 6F           LDB    15,S
  AD36: 4F              CLRA
  AD37: BD 96 5F        JSR    $965F                ; -> scale_and_clamp_dac
  AD3A: 32 66           LEAS   6,S
  AD3C: ED 63           STD    3,S
  AD3E: ED F1           STD    [,S++]
  AD40: E6 E4           LDB    ,S
  AD42: 53              COMB
  AD43: 34 04           PSHS   B
  AD45: E6 9F F3 3E     LDB    [$F33E]
  AD49: E4 E0           ANDB   ,S+
  AD4B: E7 9F F3 3E     STB    [$F33E]
  AD4F: 20 2F           BRA    $AD80
  AD51: E6 9F F3 3E     LDB    [$F33E]
  AD55: EA E4           ORB    ,S
  AD57: E7 9F F3 3E     STB    [$F33E]
  AD5B: E6 67           LDB    7,S
  AD5D: 86 02           LDA    #$02
  AD5F: 3D              MUL
  AD60: BE F3 5A        LDX    $F35A
  AD63: 30 8B           LEAX   D,X
  AD65: 34 10           PSHS   X
  AD67: CC 00 01        LDD    #$0001
  AD6A: 34 06           PSHS   A,B
  AD6C: EC 69           LDD    9,S
  AD6E: EE 67           LDU    7,S
  AD70: 34 06           PSHS   A,B
  AD72: 34 40           PSHS   U
  AD74: E6 6F           LDB    15,S
  AD76: 4F              CLRA
  AD77: BD 96 5F        JSR    $965F                ; -> scale_and_clamp_dac
  AD7A: 32 66           LEAS   6,S
  AD7C: ED 63           STD    3,S
  AD7E: ED F1           STD    [,S++]
  AD80: C6 40           LDB    #$40
  AD82: A6 67           LDA    7,S
  AD84: 27 04           BEQ    $AD8A
  AD86: 58              ASLB
  AD87: 4A              DECA
  AD88: 26 FC           BNE    $AD86
  AD8A: E4 9F F3 3E     ANDB   [$F33E]
  AD8E: 4F              CLRA
  AD8F: 34 06           PSHS   A,B
  AD91: EC 63           LDD    3,S
  AD93: 34 06           PSHS   A,B
  AD95: E6 6B           LDB    11,S
  AD97: 4F              CLRA
  AD98: BD 94 1A        JSR    $941A                ; -> apply_cal_constants
  AD9B: 32 64           LEAS   4,S
  AD9D: 34 06           PSHS   A,B
  AD9F: E6 69           LDB    9,S
  ADA1: 4F              CLRA
  ADA2: 17 01 04        LBSR   $AEA9                ; -> write_dac_mux
  ADA5: 32 62           LEAS   2,S
  ADA7: 32 68           LEAS   8,S
  ADA9: 39              RTS

; -------------------------------------------------------------------------
; set_oscor_dac @ $ADAA: Program offset correction DAC for channel
; -------------------------------------------------------------------------
set_oscor_dac:
  ADAA: 34 04           PSHS   B
  ADAC: 32 7E           LEAS   -2,S
  ADAE: E6 68           LDB    8,S
  ADB0: 86 02           LDA    #$02
  ADB2: 3D              MUL
  ADB3: 34 06           PSHS   A,B
  ADB5: E6 64           LDB    4,S
  ADB7: 86 04           LDA    #$04
  ADB9: 3D              MUL
  ADBA: C3 42 14        ADDD   #$4214
  ADBD: E3 E1           ADDD   ,S++
  ADBF: 34 06           PSHS   A,B
  ADC1: EC 67           LDD    7,S
  ADC3: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  ADC6: 34 06           PSHS   A,B
  ADC8: 34 40           PSHS   U
  ADCA: E6 6E           LDB    14,S
  ADCC: 86 04           LDA    #$04
  ADCE: 3D              MUL
  ADCF: 34 06           PSHS   A,B
  ADD1: E6 6A           LDB    10,S
  ADD3: 86 08           LDA    #$08
  ADD5: 3D              MUL
  ADD6: C3 3C E0        ADDD   #$3CE0               ; BANK_STACK_TOP
  ADD9: E3 E1           ADDD   ,S++
  ADDB: 1F 01           TFR    D,X
  ADDD: EC 02           LDD    2,X
  ADDF: EE 84           LDU    ,X
  ADE1: BD ED 7A        JSR    $ED7A                ; -> crt_b0_ED7A
  ADE4: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  ADE7: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  ADEB: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  ADEE: E3 F1           ADDD   [,S++]
  ADF0: ED E4           STD    ,S
  ADF2: 34 06           PSHS   A,B
  ADF4: E6 64           LDB    4,S
  ADF6: 4F              CLRA
  ADF7: 17 FE B3        LBSR   $ACAD                ; -> write_sig_offset_dac
  ADFA: 32 62           LEAS   2,S
  ADFC: 32 63           LEAS   3,S
  ADFE: 39              RTS

; -------------------------------------------------------------------------
; set_head_strobe_dac @ $ADFF: Program sampling head strobe/bias DAC
; -------------------------------------------------------------------------
set_head_strobe_dac:
  ADFF: 34 04           PSHS   B
  AE01: 32 7E           LEAS   -2,S
  AE03: C6 40           LDB    #$40
  AE05: A6 62           LDA    2,S
  AE07: 27 04           BEQ    $AE0D
  AE09: 58              ASLB
  AE0A: 4A              DECA
  AE0B: 26 FC           BNE    $AE09
  AE0D: E4 9F F3 3E     ANDB   [$F33E]
  AE11: 5D              TSTB
  AE12: 27 36           BEQ    $AE4A
  AE14: E6 62           LDB    2,S
  AE16: 86 02           LDA    #$02
  AE18: 3D              MUL
  AE19: 8E 42 06        LDX    #$4206
  AE1C: 30 8B           LEAX   D,X
  AE1E: 34 10           PSHS   X
  AE20: EC 67           LDD    7,S
  AE22: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  AE25: 34 06           PSHS   A,B
  AE27: 34 40           PSHS   U
  AE29: E6 68           LDB    8,S
  AE2B: 86 04           LDA    #$04
  AE2D: 3D              MUL
  AE2E: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  AE31: 30 8B           LEAX   D,X
  AE33: EC 02           LDD    2,X
  AE35: EE 84           LDU    ,X
  AE37: BD ED 7A        JSR    $ED7A                ; -> crt_b0_ED7A
  AE3A: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  AE3D: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  AE41: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  AE44: E3 F1           ADDD   [,S++]
  AE46: ED E4           STD    ,S
  AE48: 20 34           BRA    $AE7E
  AE4A: E6 62           LDB    2,S
  AE4C: 86 02           LDA    #$02
  AE4E: 3D              MUL
  AE4F: 8E 40 CC        LDX    #$40CC
  AE52: 30 8B           LEAX   D,X
  AE54: 34 10           PSHS   X
  AE56: EC 67           LDD    7,S
  AE58: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  AE5B: 34 06           PSHS   A,B
  AE5D: 34 40           PSHS   U
  AE5F: E6 68           LDB    8,S
  AE61: 86 04           LDA    #$04
  AE63: 3D              MUL
  AE64: 8E 41 5C        LDX    #$415C
  AE67: 30 8B           LEAX   D,X
  AE69: EC 02           LDD    2,X
  AE6B: EE 84           LDU    ,X
  AE6D: BD ED 7A        JSR    $ED7A                ; -> crt_b0_ED7A
  AE70: BD E8 9F        JSR    $E89F                ; -> crt_b0_E89F
  AE73: 3F 00 00 00     FCB    $3F,$00,$00,$00      ; inline literal: float=0.5 (0x3F000000)
  AE77: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  AE7A: E3 F1           ADDD   [,S++]
  AE7C: ED E4           STD    ,S
  AE7E: EC E4           LDD    ,S
  AE80: 34 06           PSHS   A,B
  AE82: E6 64           LDB    4,S
  AE84: 4F              CLRA
  AE85: 8D 05           BSR    $AE8C                ; -> write_comp_ref_dac
  AE87: 32 62           LEAS   2,S
  AE89: 32 63           LEAS   3,S
  AE8B: 39              RTS

; -------------------------------------------------------------------------
; write_comp_ref_dac @ $AE8C: Write 16-bit Comparator Reference DAC ($740D/$7411) and trigger (+2)
; -------------------------------------------------------------------------
write_comp_ref_dac:
  AE8C: 34 04           PSHS   B
  AE8E: 32 7E           LEAS   -2,S
  AE90: E6 62           LDB    2,S
  AE92: 86 02           LDA    #$02
  AE94: 3D              MUL
  AE95: 8E F3 54        LDX    #$F354
  AE98: EC 8B           LDD    D,X
  AE9A: ED E4           STD    ,S
  AE9C: EC 65           LDD    5,S
  AE9E: ED F4           STD    [,S]
  AEA0: C6 01           LDB    #$01
  AEA2: AE E4           LDX    ,S
  AEA4: E7 02           STB    2,X
  AEA6: 32 63           LEAS   3,S
  AEA8: 39              RTS

; -------------------------------------------------------------------------
; write_dac_mux @ $AEA9: Write byte to DAC/S-H control mux at $7400 + offset
; -------------------------------------------------------------------------
write_dac_mux:
  AEA9: 34 04           PSHS   B
  AEAB: E6 E4           LDB    ,S
  AEAD: 4F              CLRA
  AEAE: BE F3 58        LDX    $F358
  AEB1: 30 8B           LEAX   D,X
  AEB3: E6 64           LDB    4,S
  AEB5: E7 84           STB    ,X
  AEB7: 32 61           LEAS   1,S
  AEB9: 39              RTS

; -------------------------------------------------------------------------
; set_misc_analog_bits @ $AEBA: Set or clear bitmask in MISC_ANALOG_CTRL_REG ($7008)
; -------------------------------------------------------------------------
set_misc_analog_bits:
  AEBA: 34 04           PSHS   B
  AEBC: E6 64           LDB    4,S
  AEBE: C1 01           CMPB   #$01
  AEC0: 26 0C           BNE    $AECE
  AEC2: E6 9F F3 6C     LDB    [$F36C]
  AEC6: EA E4           ORB    ,S
  AEC8: E7 9F F3 6C     STB    [$F36C]
  AECC: 20 0F           BRA    $AEDD
  AECE: E6 E4           LDB    ,S
  AED0: 53              COMB
  AED1: 34 04           PSHS   B
  AED3: E6 9F F3 6C     LDB    [$F36C]
  AED7: E4 E0           ANDB   ,S+
  AED9: E7 9F F3 6C     STB    [$F36C]
  AEDD: 32 61           LEAS   1,S
  AEDF: 39              RTS

; -------------------------------------------------------------------------
; exec_int_trigger @ $AEE0: Write value to EXEC_INT_REG ($6C10) to interrupt 80286 Executive
; -------------------------------------------------------------------------
exec_int_trigger:
  AEE0: 34 04           PSHS   B
  AEE2: E6 E4           LDB    ,S
  AEE4: E7 9F F3 5C     STB    [$F35C]
  AEE8: 32 61           LEAS   1,S
  AEEA: 39              RTS

; -------------------------------------------------------------------------
; set_meas_filter_slope @ $AEEB: Configure MEAS_TRANS_CNT_REG ($6004) & DOT_FILTER_SLOPE_REG ($6C30)
; -------------------------------------------------------------------------
set_meas_filter_slope:
  AEEB: 34 04           PSHS   B
  AEED: 32 7F           LEAS   -1,S
  AEEF: E6 65           LDB    5,S
  AEF1: C4 80           ANDB   #$80
  AEF3: 5D              TSTB
  AEF4: 27 07           BEQ    $AEFD
  AEF6: E6 65           LDB    5,S
  AEF8: 50              NEGB
  AEF9: E7 E4           STB    ,S
  AEFB: 20 04           BRA    $AF01
  AEFD: E6 65           LDB    5,S
  AEFF: E7 E4           STB    ,S
  AF01: E6 61           LDB    1,S
  AF03: 58              ASLB
  AF04: 58              ASLB
  AF05: 34 04           PSHS   B
  AF07: C6 0F           LDB    #$0F
  AF09: A6 E0           LDA    ,S+
  AF0B: 27 04           BEQ    $AF11
  AF0D: 58              ASLB
  AF0E: 4A              DECA
  AF0F: 26 FC           BNE    $AF0D
  AF11: 53              COMB
  AF12: 34 04           PSHS   B
  AF14: E6 9F F3 4C     LDB    [$F34C]
  AF18: E4 E0           ANDB   ,S+
  AF1A: E7 9F F3 4C     STB    [$F34C]
  AF1E: E6 61           LDB    1,S
  AF20: 58              ASLB
  AF21: 58              ASLB
  AF22: 34 04           PSHS   B
  AF24: C6 0F           LDB    #$0F
  AF26: E0 61           SUBB   1,S
  AF28: A6 E0           LDA    ,S+
  AF2A: 27 04           BEQ    $AF30
  AF2C: 58              ASLB
  AF2D: 4A              DECA
  AF2E: 26 FC           BNE    $AF2C
  AF30: 34 04           PSHS   B
  AF32: E6 9F F3 4C     LDB    [$F34C]
  AF36: EA E0           ORB    ,S+
  AF38: E7 9F F3 4C     STB    [$F34C]
  AF3C: E6 61           LDB    1,S
  AF3E: 58              ASLB
  AF3F: 58              ASLB
  AF40: 34 04           PSHS   B
  AF42: C6 0F           LDB    #$0F
  AF44: A6 E0           LDA    ,S+
  AF46: 27 04           BEQ    $AF4C
  AF48: 58              ASLB
  AF49: 4A              DECA
  AF4A: 26 FC           BNE    $AF48
  AF4C: 53              COMB
  AF4D: 34 04           PSHS   B
  AF4F: F6 41 D3        LDB    $41D3                ; DOT_FILTER_SHADOW
  AF52: E4 E0           ANDB   ,S+
  AF54: F7 41 D3        STB    $41D3                ; DOT_FILTER_SHADOW
  AF57: E6 65           LDB    5,S
  AF59: C4 80           ANDB   #$80
  AF5B: 5D              TSTB
  AF5C: 27 1A           BEQ    $AF78
  AF5E: E6 61           LDB    1,S
  AF60: 58              ASLB
  AF61: 58              ASLB
  AF62: 34 04           PSHS   B
  AF64: C6 08           LDB    #$08
  AF66: A6 E0           LDA    ,S+
  AF68: 27 04           BEQ    $AF6E
  AF6A: 58              ASLB
  AF6B: 4A              DECA
  AF6C: 26 FC           BNE    $AF6A
  AF6E: 34 04           PSHS   B
  AF70: F6 41 D3        LDB    $41D3                ; DOT_FILTER_SHADOW
  AF73: EA E0           ORB    ,S+
  AF75: F7 41 D3        STB    $41D3                ; DOT_FILTER_SHADOW
  AF78: E6 61           LDB    1,S
  AF7A: 58              ASLB
  AF7B: 58              ASLB
  AF7C: 34 04           PSHS   B
  AF7E: E6 62           LDB    2,S
  AF80: 4F              CLRA
  AF81: 8E 3F 7E        LDX    #$3F7E
  AF84: 30 8B           LEAX   D,X
  AF86: 34 10           PSHS   X
  AF88: C6 07           LDB    #$07
  AF8A: E0 F1           SUBB   [,S++]
  AF8C: A6 E0           LDA    ,S+
  AF8E: 27 04           BEQ    $AF94
  AF90: 58              ASLB
  AF91: 4A              DECA
  AF92: 26 FC           BNE    $AF90
  AF94: 34 04           PSHS   B
  AF96: F6 41 D3        LDB    $41D3                ; DOT_FILTER_SHADOW
  AF99: EA E0           ORB    ,S+
  AF9B: F7 41 D3        STB    $41D3                ; DOT_FILTER_SHADOW
  AF9E: E7 9F F3 4A     STB    [$F34A]
  AFA2: 32 62           LEAS   2,S
  AFA4: 39              RTS
