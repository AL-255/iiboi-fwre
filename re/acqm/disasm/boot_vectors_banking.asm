; =============================================================================
; Tektronix 11801 Acquisition MPU (ACQM, Board A25) — Motorola 6809 Firmware
; File: boot_vectors_banking.asm
; Scope: Bank 0 ($0000..$03C4, $7FF0..$7FFF) & Bank 1 ($8000..$83C4, $FFF0..$FFFF)
;        ROM Headers, Far-Call Export Tables, Shared Boot/POST/Trampoline/Veneers,
;        and MC6809 Vector Tables.
; Source binary: firmware/acqm_6809.bin (160-4288-05, 64 KiB = 2 x 32 KiB banks)
; =============================================================================

; @BANK 0

; === Bank 0 ROM Header (Fletcher-16 $F622, P/N 4288, Copyright) ($8000..$802F, 48 bytes) ===
  8000: F6 22 42 88 00 FF F0 43 FCB    $F6,$22,$42,$88,$00,$FF,$F0,$43 ; |."B....C|
  8008: 6F 70 72 2E 20 28 63 29 FCB    $6F,$70,$72,$2E,$20,$28,$63,$29 ; |opr. (c)|
  8010: 54 65 6B 2C 20 49 6E 63 FCB    $54,$65,$6B,$2C,$20,$49,$6E,$63 ; |Tek, Inc|
  8018: 2E 2C 20 31 39 38 37 2C FCB    $2E,$2C,$20,$31,$39,$38,$37,$2C ; |., 1987,|
  8020: 31 39 38 38 3F 3F 3F 3F FCB    $31,$39,$38,$38,$3F,$3F,$3F,$3F ; |1988????|
  8028: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|

; === Bank 0 Far-Call Export Table ($8030..$80A7, 40 entries x 3 bytes = 120 bytes) ===
  8030: 83 F1 00        FCB    $83,$F1,$00           ; ID  0: -> Bank 0 $83F1 (firq_handler)
  8033: 84 26 00        FCB    $84,$26,$00           ; ID  1: -> Bank 0 $8426 (irq_handler)
  8036: 85 82 00        FCB    $85,$82,$00           ; ID  2: -> Bank 0 $8582 (nmi_handler)
  8039: AA AD 00        FCB    $AA,$AD,$00           ; ID  3: -> Bank 0 $AAAD (exec_irq_ack)
  803C: AE E0 00        FCB    $AE,$E0,$00           ; ID  4: -> Bank 0 $AEE0 (exec_int_trigger)
  803F: AF A5 00        FCB    $AF,$A5,$00           ; ID  5: -> Bank 0 $AFA5 (read_all_head_eeproms)
  8042: 90 EC 00        FCB    $90,$EC,$00           ; ID  6: -> Bank 0 $90EC (load_fpga_bitstream)
  8045: 89 F0 00        FCB    $89,$F0,$00           ; ID  7: -> Bank 0 $89F0 (init_acq_hw_defaults)
  8048: 93 A8 00        FCB    $93,$A8,$00           ; ID  8: -> Bank 0 $93A8 (init_cal_state)
  804B: 91 30 00        FCB    $91,$30,$00           ; ID  9: -> Bank 0 $9130 (init_cmd_tables)
  804E: 9B C5 00        FCB    $9B,$C5,$00           ; ID 10: -> Bank 0 $9BC5 (ipc_send_msg)
  8051: AB 58 00        FCB    $AB,$58,$00           ; ID 11: -> Bank 0 $AB58 (read_acq_status)
  8054: AC CA 00        FCB    $AC,$CA,$00           ; ID 12: -> Bank 0 $ACCA (set_acq_ctrl_bits)
  8057: AC 6C 00        FCB    $AC,$6C,$00           ; ID 13: -> Bank 0 $AC6C (set_input_mux)
  805A: AC F0 00        FCB    $AC,$F0,$00           ; ID 14: -> Bank 0 $ACF0 (set_gain_stage_and_dac)
  805D: AD FF 00        FCB    $AD,$FF,$00           ; ID 15: -> Bank 0 $ADFF (set_head_strobe_dac)
  8060: AD AA 00        FCB    $AD,$AA,$00           ; ID 16: -> Bank 0 $ADAA (set_oscor_dac)
  8063: AE A9 00        FCB    $AE,$A9,$00           ; ID 17: -> Bank 0 $AEA9 (write_dac_mux)
  8066: AE EB 00        FCB    $AE,$EB,$00           ; ID 18: -> Bank 0 $AEEB (set_meas_filter_slope)
  8069: AA FE 00        FCB    $AA,$FE,$00           ; ID 19: -> Bank 0 $AAFE (read_wfm_dot_count)
  806C: DF 52 00        FCB    $DF,$52,$00           ; ID 20: -> Bank 0 $DF52 (eeprom_read_word)
  806F: DF 91 00        FCB    $DF,$91,$00           ; ID 21: -> Bank 0 $DF91 (eeprom_write_word)
  8072: 85 A2 00        FCB    $85,$A2,$00           ; ID 22: -> Bank 0 $85A2 (swi_handler)
  8075: E1 88 00        FCB    $E1,$88,$00           ; ID 23: -> Bank 0 $E188 (cal_exerciser_menu)
  8078: 96 29 00        FCB    $96,$29,$00           ; ID 24: -> Bank 0 $9629 (fatal_blink_leds)
  807B: BF B7 00        FCB    $BF,$B7,$00           ; ID 25: -> Bank 0 $BFB7 (cal_dispatch_part)
  807E: BD 2A 00        FCB    $BD,$2A,$00           ; ID 26: -> Bank 0 $BD2A (cal_run_all_channels)
  8081: E0 2C 00        FCB    $E0,$2C,$00           ; ID 27: -> Bank 0 $E02C (eeprom_ewen)
  8084: E0 4A 00        FCB    $E0,$4A,$00           ; ID 28: -> Bank 0 $E04A (eeprom_ewds)
  8087: 96 29 00        FCB    $96,$29,$00           ; ID 29: -> Bank 0 $9629 (fatal_blink_leds)
  808A: 96 29 00        FCB    $96,$29,$00           ; ID 30: -> Bank 0 $9629 (fatal_blink_leds)
  808D: 96 29 00        FCB    $96,$29,$00           ; ID 31: -> Bank 0 $9629 (fatal_blink_leds)
  8090: 96 29 00        FCB    $96,$29,$00           ; ID 32: -> Bank 0 $9629 (fatal_blink_leds)
  8093: 96 29 00        FCB    $96,$29,$00           ; ID 33: -> Bank 0 $9629 (fatal_blink_leds)
  8096: 96 29 00        FCB    $96,$29,$00           ; ID 34: -> Bank 0 $9629 (fatal_blink_leds)
  8099: 96 29 00        FCB    $96,$29,$00           ; ID 35: -> Bank 0 $9629 (fatal_blink_leds)
  809C: 96 29 00        FCB    $96,$29,$00           ; ID 36: -> Bank 0 $9629 (fatal_blink_leds)
  809F: 96 29 00        FCB    $96,$29,$00           ; ID 37: -> Bank 0 $9629 (fatal_blink_leds)
  80A2: 96 29 00        FCB    $96,$29,$00           ; ID 38: -> Bank 0 $9629 (fatal_blink_leds)
  80A5: 96 29 00        FCB    $96,$29,$00           ; ID 39: -> Bank 0 $9629 (fatal_blink_leds)

; -------------------------------------------------------------------------
; far_call @ $80A8: Cross-bank trampoline: D=func_id(0..79), 5,S=has_arg, 6,S=arg1
; -------------------------------------------------------------------------
far_call:
  80A8: 34 06           PSHS   A,B
  80AA: C6 50           LDB    #$50
  80AC: 1E 9A           EXG    B,CC
  80AE: FE 3F 7C        LDU    $3F7C                ; BANK_STACK_PTR
  80B1: 33 5C           LEAU   -4,U
  80B3: FF 3F 7C        STU    $3F7C                ; BANK_STACK_PTR
  80B6: 1E 9A           EXG    B,CC
  80B8: F6 41 EF        LDB    $41EF                ; CUR_ROM_BANK_SHADOW
  80BB: 4F              CLRA
  80BC: ED C4           STD    ,U
  80BE: EC 62           LDD    2,S
  80C0: ED 42           STD    2,U
  80C2: EC E4           LDD    ,S
  80C4: 58              ASLB
  80C5: 49              ROLA
  80C6: E3 E4           ADDD   ,S
  80C8: 8E 3F CF        LDX    #$3FCF               ; FAR_CALL_TABLE[80]
  80CB: 30 8B           LEAX   D,X
  80CD: A6 02           LDA    2,X
  80CF: C6 50           LDB    #$50
  80D1: 1E 9A           EXG    B,CC
  80D3: B7 41 EF        STA    $41EF                ; CUR_ROM_BANK_SHADOW
  80D6: 34 02           PSHS   A
  80D8: A6 9F F3 38     LDA    [$F338]
  80DC: 84 7F           ANDA   #$7F
  80DE: AA E0           ORA    ,S+
  80E0: A7 9F F3 38     STA    [$F338]
  80E4: 1E 9A           EXG    B,CC
  80E6: 6D 65           TST    5,S
  80E8: 26 06           BNE    $80F0
  80EA: AD 94           JSR    [,X]
  80EC: 32 62           LEAS   2,S
  80EE: 20 08           BRA    $80F8
  80F0: EC 66           LDD    6,S
  80F2: 32 68           LEAS   8,S
  80F4: AD 94           JSR    [,X]
  80F6: 32 7A           LEAS   -6,S
  80F8: 1F 31           TFR    U,X
  80FA: 1F 02           TFR    D,Y
  80FC: FE 3F 7C        LDU    $3F7C                ; BANK_STACK_PTR
  80FF: EC 42           LDD    2,U
  8101: ED E4           STD    ,S
  8103: A6 41           LDA    1,U
  8105: C6 50           LDB    #$50
  8107: 1E 9A           EXG    B,CC
  8109: B7 41 EF        STA    $41EF                ; CUR_ROM_BANK_SHADOW
  810C: 34 02           PSHS   A
  810E: A6 9F F3 38     LDA    [$F338]
  8112: 84 7F           ANDA   #$7F
  8114: AA E0           ORA    ,S+
  8116: A7 9F F3 38     STA    [$F338]
  811A: 33 44           LEAU   4,U
  811C: FF 3F 7C        STU    $3F7C                ; BANK_STACK_PTR
  811F: 1E 9A           EXG    B,CC
  8121: 1F 13           TFR    X,U
  8123: 1F 20           TFR    Y,D
  8125: 39              RTS

; -------------------------------------------------------------------------
; set_cc_reg @ $8126: EXG B,CC; RTS — restore/save interrupt mask in CC
; -------------------------------------------------------------------------
set_cc_reg:
  8126: 1E 9A           EXG    B,CC
  8128: 39              RTS

; -------------------------------------------------------------------------
; word_copy @ $8129: Copy count 16-bit words: D=src, 6,S=dst, 8,S=word_count
; -------------------------------------------------------------------------
word_copy:
  8129: 34 06           PSHS   A,B
  812B: 32 7E           LEAS   -2,S
  812D: EC 68           LDD    8,S
  812F: 58              ASLB
  8130: 49              ROLA
  8131: E3 62           ADDD   2,S
  8133: ED E4           STD    ,S
  8135: AE 62           LDX    2,S
  8137: 10 AE 66        LDY    6,S
  813A: EC 81           LDD    ,X++
  813C: ED A1           STD    ,Y++
  813E: AC E4           CMPX   ,S
  8140: 25 F8           BCS    $813A
  8142: 32 64           LEAS   4,S
  8144: 39              RTS

; -------------------------------------------------------------------------
; unused_swi_isr @ $8145: SWI2/SWI3 vector: immediate RTI
; -------------------------------------------------------------------------
unused_swi_isr:
  8145: 3B              RTI

; -------------------------------------------------------------------------
; swi_veneer @ $8146: SWI vector -> fatal_blink_leds
; -------------------------------------------------------------------------
swi_veneer:
  8146: BD 85 A2        JSR    $85A2                ; -> swi_handler
  8149: 3B              RTI

; -------------------------------------------------------------------------
; firq_veneer @ $814A: FIRQ vector: save all regs, call firq_handler, restore, RTI
; -------------------------------------------------------------------------
firq_veneer:
  814A: 34 7E           PSHS   A,B,DP,X,Y,U
  814C: BD 83 F1        JSR    $83F1                ; -> firq_handler
  814F: 35 7E           PULS   A,B,DP,X,Y,U
  8151: 3B              RTI

; -------------------------------------------------------------------------
; irq_veneer @ $8152: IRQ vector: call irq_handler, RTI
; -------------------------------------------------------------------------
irq_veneer:
  8152: BD 84 26        JSR    $8426                ; -> irq_handler
  8155: 3B              RTI

; -------------------------------------------------------------------------
; nmi_veneer @ $8156: NMI vector: call nmi_handler, RTI
; -------------------------------------------------------------------------
nmi_veneer:
  8156: BD 85 82        JSR    $8582                ; -> nmi_handler
  8159: 3B              RTI

; -------------------------------------------------------------------------
; enable_irq @ $815A: ANDCC #$EF — clear IRQ mask (I=0)
; -------------------------------------------------------------------------
enable_irq:
  815A: 1C EF           ANDCC  #$EF
  815C: 39              RTS

; -------------------------------------------------------------------------
; enable_firq @ $815D: ANDCC #$BF — clear FIRQ mask (F=0)
; -------------------------------------------------------------------------
enable_firq:
  815D: 1C BF           ANDCC  #$BF
  815F: 39              RTS

; -------------------------------------------------------------------------
; disable_irq @ $8160: ORCC #$10 — set IRQ mask (I=1)
; -------------------------------------------------------------------------
disable_irq:
  8160: 1A 10           ORCC   #$10
  8162: 39              RTS

; -------------------------------------------------------------------------
; disable_firq @ $8163: ORCC #$40 — set FIRQ mask (F=1)
; -------------------------------------------------------------------------
disable_firq:
  8163: 1A 40           ORCC   #$40
  8165: 39              RTS

; -------------------------------------------------------------------------
; get_sp @ $8166: Return caller SP in D
; -------------------------------------------------------------------------
get_sp:
  8166: 1F 40           TFR    S,D
  8168: C3 00 02        ADDD   #$0002
  816B: 39              RTS

; -------------------------------------------------------------------------
; set_sp @ $816C: Set hardware SP from D, preserving return address
; -------------------------------------------------------------------------
set_sp:
  816C: 35 10           PULS   X
  816E: 1F 04           TFR    D,S
  8170: 34 10           PSHS   X
  8172: 39              RTS

; -------------------------------------------------------------------------
; swap_bytes @ $8173: EXG A,B; RTS — 16-bit big-endian <-> little-endian byte swap
; -------------------------------------------------------------------------
swap_bytes:
  8173: 1E 89           EXG    A,B
  8175: 39              RTS

; -------------------------------------------------------------------------
; read_rom_header @ $8176: Copy 7-byte Tektronix ROM header from Bank 0 $8000..$8006
; -------------------------------------------------------------------------
read_rom_header:
  8176: 1F 01           TFR    D,X
  8178: CE 80 00        LDU    #$8000
  817B: E6 9F F3 38     LDB    [$F338]
  817F: 1F 98           TFR    B,A
  8181: 84 7F           ANDA   #$7F
  8183: A7 9F F3 38     STA    [$F338]
  8187: 10 8E 00 07     LDY    #$0007
  818B: A6 C0           LDA    ,U+
  818D: A7 80           STA    ,X+
  818F: 31 3F           LEAY   -1,Y
  8191: 26 F8           BNE    $818B
  8193: E7 9F F3 38     STB    [$F338]
  8197: 39              RTS

; -------------------------------------------------------------------------
; calc_rom_fletcher16 @ $8198: Compute Fletcher-16 over Bank 0 ($8002..$FFFF) + Bank 1 ($8000..$FFFF)
; -------------------------------------------------------------------------
calc_rom_fletcher16:
  8198: A6 9F F3 38     LDA    [$F338]
  819C: 1F 03           TFR    D,U
  819E: 84 7F           ANDA   #$7F
  81A0: A7 9F F3 38     STA    [$F338]
  81A4: 10 8E 80 02     LDY    #$8002
  81A8: 8E 00 00        LDX    #$0000
  81AB: 5F              CLRB
  81AC: EB A0           ADDB   ,Y+
  81AE: C9 00           ADCB   #$00
  81B0: 3A              ABX
  81B1: 8C 01 00        CMPX   #$0100
  81B4: 25 04           BCS    $81BA
  81B6: 30 89 FF 01     LEAX   -255,X
  81BA: 10 8C 00 00     CMPY   #$0000
  81BE: 26 EC           BNE    $81AC
  81C0: A6 9F F3 38     LDA    [$F338]
  81C4: 8A 80           ORA    #$80
  81C6: A7 9F F3 38     STA    [$F338]
  81CA: 10 8E 80 00     LDY    #$8000
  81CE: EB A0           ADDB   ,Y+
  81D0: C9 00           ADCB   #$00
  81D2: 3A              ABX
  81D3: 8C 01 00        CMPX   #$0100
  81D6: 25 04           BCS    $81DC
  81D8: 30 89 FF 01     LEAX   -255,X
  81DC: 10 8C 00 00     CMPY   #$0000
  81E0: 26 EC           BNE    $81CE
  81E2: 1E 01           EXG    D,X
  81E4: 1E 89           EXG    A,B
  81E6: 1E 01           EXG    D,X
  81E8: 3A              ABX
  81E9: 1F 30           TFR    U,D
  81EB: A7 9F F3 38     STA    [$F338]
  81EF: 1E 01           EXG    D,X
  81F1: 39              RTS

; -------------------------------------------------------------------------
; post_rom_fail_halt @ $81F2: POST failure: write $F6 to LEDs ($6810) and halt
; -------------------------------------------------------------------------
post_rom_fail_halt:
  81F2: 86 F6           LDA    #$F6
  81F4: A7 9F F3 64     STA    [$F364]
  81F8: 20 FE           BRA    $81F8

; -------------------------------------------------------------------------
; post_ram_fail_scope_loop @ $81FA: POST failure: write $F5 to LEDs ($6810) and loop R/W on failing addr ,Y
; -------------------------------------------------------------------------
post_ram_fail_scope_loop:
  81FA: 86 F5           LDA    #$F5
  81FC: A7 9F F3 64     STA    [$F364]
  8200: E7 A4           STB    ,Y
  8202: A6 A4           LDA    ,Y
  8204: 20 FA           BRA    $8200

; -------------------------------------------------------------------------
; post_ram_walking_ones @ $8206: Walking-1 bit test on probe addresses $0000, $0001, $4000
; -------------------------------------------------------------------------
post_ram_walking_ones:
  8206: 86 FF           LDA    #$FF
  8208: 97 00           STA    <$00
  820A: 97 01           STA    <$01
  820C: B7 40 00        STA    $4000
  820F: CE 00 00        LDU    #$0000
  8212: 10 8E 00 03     LDY    #$0003
  8216: C6 FF           LDB    #$FF
  8218: 1F 98           TFR    B,A
  821A: A8 C4           EORA   ,U
  821C: 26 3B           BNE    $8259
  821E: C6 80           LDB    #$80
  8220: 8E 00 08        LDX    #$0008
  8223: E7 C4           STB    ,U
  8225: 1F 98           TFR    B,A
  8227: A8 C4           EORA   ,U
  8229: 26 2E           BNE    $8259
  822B: 1C FE           ANDCC  #$FE
  822D: 56              RORB
  822E: 30 1F           LEAX   -1,X
  8230: 26 F1           BNE    $8223
  8232: 86 00           LDA    #$00
  8234: A7 C4           STA    ,U
  8236: 33 41           LEAU   1,U
  8238: 11 83 00 02     CMPU   #$0002
  823C: 26 03           BNE    $8241
  823E: CE 40 00        LDU    #$4000
  8241: 31 3F           LEAY   -1,Y
  8243: 26 D1           BNE    $8216
  8245: 8E 00 00        LDX    #$0000
  8248: C6 00           LDB    #$00
  824A: 1F 98           TFR    B,A
  824C: A8 84           EORA   ,X
  824E: 26 09           BNE    $8259
  8250: A8 01           EORA   1,X
  8252: 26 05           BNE    $8259
  8254: 8E 40 00        LDX    #$4000
  8257: A8 84           EORA   ,X
  8259: 39              RTS

; -------------------------------------------------------------------------
; post_ram_march_test @ $825A: 5-pass march test (AA/CC/F0/55/AA) on Y..Y+U
; -------------------------------------------------------------------------
post_ram_march_test:
  825A: 1F 31           TFR    U,X
  825C: C6 AA           LDB    #$AA
  825E: E7 A0           STB    ,Y+
  8260: 30 1F           LEAX   -1,X
  8262: 26 FA           BNE    $825E
  8264: 1F 30           TFR    U,D
  8266: 43              COMA
  8267: 53              COMB
  8268: 31 AB           LEAY   D,Y
  826A: 31 21           LEAY   1,Y
  826C: 1F 31           TFR    U,X
  826E: C6 AA           LDB    #$AA
  8270: 1F 98           TFR    B,A
  8272: A8 A4           EORA   ,Y
  8274: 26 70           BNE    $82E6
  8276: 86 CC           LDA    #$CC
  8278: A7 A0           STA    ,Y+
  827A: 30 1F           LEAX   -1,X
  827C: 26 F2           BNE    $8270
  827E: 1F 30           TFR    U,D
  8280: 43              COMA
  8281: 53              COMB
  8282: 31 AB           LEAY   D,Y
  8284: 31 21           LEAY   1,Y
  8286: 1F 31           TFR    U,X
  8288: C6 CC           LDB    #$CC
  828A: 1F 98           TFR    B,A
  828C: A8 A4           EORA   ,Y
  828E: 26 56           BNE    $82E6
  8290: 86 F0           LDA    #$F0
  8292: A7 A0           STA    ,Y+
  8294: 30 1F           LEAX   -1,X
  8296: 26 F2           BNE    $828A
  8298: 1F 30           TFR    U,D
  829A: 43              COMA
  829B: 53              COMB
  829C: 31 AB           LEAY   D,Y
  829E: 31 21           LEAY   1,Y
  82A0: 1F 31           TFR    U,X
  82A2: C6 F0           LDB    #$F0
  82A4: 1F 98           TFR    B,A
  82A6: A8 A4           EORA   ,Y
  82A8: 26 3C           BNE    $82E6
  82AA: 86 55           LDA    #$55
  82AC: A7 A0           STA    ,Y+
  82AE: 30 1F           LEAX   -1,X
  82B0: 26 F2           BNE    $82A4
  82B2: 1F 30           TFR    U,D
  82B4: 43              COMA
  82B5: 53              COMB
  82B6: 31 AB           LEAY   D,Y
  82B8: 31 21           LEAY   1,Y
  82BA: 1F 31           TFR    U,X
  82BC: C6 55           LDB    #$55
  82BE: 1F 98           TFR    B,A
  82C0: A8 A4           EORA   ,Y
  82C2: 26 22           BNE    $82E6
  82C4: 86 AA           LDA    #$AA
  82C6: A7 A0           STA    ,Y+
  82C8: 30 1F           LEAX   -1,X
  82CA: 26 F2           BNE    $82BE
  82CC: 1F 30           TFR    U,D
  82CE: 43              COMA
  82CF: 53              COMB
  82D0: 31 AB           LEAY   D,Y
  82D2: 31 21           LEAY   1,Y
  82D4: 1F 31           TFR    U,X
  82D6: C6 AA           LDB    #$AA
  82D8: 1F 98           TFR    B,A
  82DA: A8 A4           EORA   ,Y
  82DC: 26 08           BNE    $82E6
  82DE: 31 21           LEAY   1,Y
  82E0: 30 1F           LEAX   -1,X
  82E2: 26 F4           BNE    $82D8
  82E4: 86 00           LDA    #$00
  82E6: 39              RTS

; === POST RAM Test Continuation Jump Table ($82E7..$82EE, 8 bytes) ===
  82E7: 83 28                   FDB    $8328                        ; POST stage 0 -> $8328
  82E9: 83 4B                   FDB    $834B                        ; POST stage 1 -> $834B
  82EB: 83 65                   FDB    $8365                        ; POST stage 2 -> $8365
  82ED: 83 7D                   FDB    $837D                        ; POST stage 3 -> $837D

; -------------------------------------------------------------------------
; reset_entry @ $82EF: Hardware RESET vector ($FFFE): POST, ROM/RAM tests, copy far-call tables, -> main()
; -------------------------------------------------------------------------
reset_entry:
  82EF: 86 04           LDA    #$04
  82F1: A7 9F F3 38     STA    [$F338]
  82F5: 8A 20           ORA    #$20
  82F7: A7 9F F3 38     STA    [$F338]
  82FB: 6F 9F F3 5E     CLR    [$F35E]
  82FF: 6F 9F F3 5C     CLR    [$F35C]
  8303: 86 00           LDA    #$00
  8305: 1F 8B           TFR    A,DP
  8307: 86 FA           LDA    #$FA
  8309: A7 9F F3 64     STA    [$F364]
  830D: 8E 80 04        LDX    #$8004
  8310: A6 80           LDA    ,X+
  8312: AB 80           ADDA   ,X+
  8314: 4C              INCA
  8315: 10 26 FE D9     LBNE   $81F2                ; post_rom_fail_halt
  8319: A6 80           LDA    ,X+
  831B: 81 F0           CMPA   #$F0
  831D: 10 26 FE D1     LBNE   $81F2                ; post_rom_fail_halt
  8321: 10 CE 82 E7     LDS    #$82E7
  8325: 7E 81 98        JMP    $8198                ; calc_rom_fletcher16

; -------------------------------------------------------------------------
; post_after_walk1 @ $8328: POST continuation: switch Bank 0, march test $0000..$2A07
; -------------------------------------------------------------------------
post_after_walk1:
  8328: 1E 02           EXG    D,Y
  832A: A6 9F F3 38     LDA    [$F338]
  832E: 84 7F           ANDA   #$7F
  8330: A7 9F F3 38     STA    [$F338]
  8334: 8E 80 00        LDX    #$8000
  8337: 10 AC 84        CMPY   ,X
  833A: 10 26 FE B4     LBNE   $81F2                ; post_rom_fail_halt
  833E: 86 F9           LDA    #$F9
  8340: A7 9F F3 64     STA    [$F364]
  8344: 10 CE 82 E9     LDS    #$82E9
  8348: 7E 82 06        JMP    $8206                ; post_ram_walking_ones

; -------------------------------------------------------------------------
; post_after_march1 @ $834B: POST continuation: march test $2A08..$2BA1
; -------------------------------------------------------------------------
post_after_march1:
  834B: 1F 32           TFR    U,Y
  834D: 4D              TSTA
  834E: 10 26 FE A8     LBNE   $81FA                ; post_ram_fail_scope_loop
  8352: CC 2B A2        LDD    #$2BA2               ; MAILBOX.status_flags
  8355: 83 2A 08        SUBD   #$2A08
  8358: 1F 03           TFR    D,U
  835A: 10 8E 2A 08     LDY    #$2A08
  835E: 10 CE 82 EB     LDS    #$82EB
  8362: 7E 82 5A        JMP    $825A                ; post_ram_march_test

; -------------------------------------------------------------------------
; post_after_march2 @ $8365: POST continuation: march test $2C48..$5FFF (skips IPC mailbox)
; -------------------------------------------------------------------------
post_after_march2:
  8365: 4D              TSTA
  8366: 10 26 FE 90     LBNE   $81FA                ; post_ram_fail_scope_loop
  836A: CC 5F FF        LDD    #$5FFF
  836D: 83 2C 48        SUBD   #$2C48
  8370: 1F 03           TFR    D,U
  8372: 10 8E 2C 48     LDY    #$2C48
  8376: 10 CE 82 ED     LDS    #$82ED
  837A: 7E 82 5A        JMP    $825A                ; post_ram_march_test

; -------------------------------------------------------------------------
; post_copy_far_tables @ $837D: POST continuation: copy Bank 0 & Bank 1 far-call tables, jump to main()
; -------------------------------------------------------------------------
post_copy_far_tables:
  837D: 4D              TSTA
  837E: 10 26 FE 78     LBNE   $81FA                ; post_ram_fail_scope_loop
  8382: 10 CE 5F DF     LDS    #$5FDF               ; MAIN_STACK_TOP
  8386: CC 00 3C        LDD    #$003C
  8389: 34 06           PSHS   A,B
  838B: CC 3F CF        LDD    #$3FCF               ; FAR_CALL_TABLE[80]
  838E: 34 06           PSHS   A,B
  8390: CC 80 30        LDD    #$8030
  8393: BD 81 29        JSR    $8129                ; -> word_copy
  8396: 32 62           LEAS   2,S
  8398: A6 9F F3 38     LDA    [$F338]
  839C: 8A 80           ORA    #$80
  839E: A7 9F F3 38     STA    [$F338]
  83A2: CC 40 47        LDD    #$4047
  83A5: 34 06           PSHS   A,B
  83A7: CC 80 30        LDD    #$8030
  83AA: BD 81 29        JSR    $8129                ; -> word_copy
  83AD: 32 64           LEAS   4,S
  83AF: 4F              CLRA
  83B0: 5F              CLRB
  83B1: 16 04 2F        LBRA   $87E3

; -------------------------------------------------------------------------
; enter_bank0_normal_mode @ $83B4: Select Bank 0, reset SP=$5FDF, jump to Bank 0 normal mode
; -------------------------------------------------------------------------
enter_bank0_normal_mode:
  83B4: A6 9F F3 38     LDA    [$F338]
  83B8: 84 7F           ANDA   #$7F
  83BA: A7 9F F3 38     STA    [$F338]
  83BE: 10 CE 5F DF     LDS    #$5FDF               ; MAIN_STACK_TOP
  83C2: 16 04 22        LBRA   $87E7

; === Bank 0 MC6809 Vector Table ($FFF0..$FFFF, 16 bytes) ===
  FFF0: 3F 3F           FDB    $3F3F                ; RSVD
  FFF2: 81 45           FDB    $8145                ; SWI3
  FFF4: 81 45           FDB    $8145                ; SWI2
  FFF6: 81 4A           FDB    $814A                ; FIRQ
  FFF8: 81 52           FDB    $8152                ; IRQ
  FFFA: 81 46           FDB    $8146                ; SWI
  FFFC: 81 56           FDB    $8156                ; NMI
  FFFE: 82 EF           FDB    $82EF                ; RESET

; =============================================================================
; @BANK 1
; =============================================================================

; === Bank 1 Reserved Header Slot (Zero-Filled) ($8000..$802F, 48 bytes) ===
  8000: 00 00 00 00 00 00 00 00 FCB    $00,$00,$00,$00,$00,$00,$00,$00 ; |........|
  8008: 00 00 00 00 00 00 00 00 FCB    $00,$00,$00,$00,$00,$00,$00,$00 ; |........|
  8010: 00 00 00 00 00 00 00 00 FCB    $00,$00,$00,$00,$00,$00,$00,$00 ; |........|
  8018: 00 00 00 00 00 00 00 00 FCB    $00,$00,$00,$00,$00,$00,$00,$00 ; |........|
  8020: 00 00 00 00 00 00 00 00 FCB    $00,$00,$00,$00,$00,$00,$00,$00 ; |........|
  8028: 00 00 00 00 00 00 00 00 FCB    $00,$00,$00,$00,$00,$00,$00,$00 ; |........|

; === Bank 1 Far-Call Export Table ($8030..$80A7, 40 entries x 3 bytes = 120 bytes) ===
  8030: 83 C5 80        FCB    $83,$C5,$80           ; ID 40: -> Bank 1 $83C5 (diag_ipc_dispatch)
  8033: 92 C5 80        FCB    $92,$C5,$80           ; ID 41: -> Bank 1 $92C5 (get_diag_abort_flag)
  8036: BC 5E 80        FCB    $BC,$5E,$80           ; ID 42: -> Bank 1 $BC5E (console_clear)
  8039: BA 69 80        FCB    $BA,$69,$80           ; ID 43: -> Bank 1 $BA69 (console_flush)
  803C: BA 45 80        FCB    $BA,$45,$80           ; ID 44: -> Bank 1 $BA45 (console_puts)
  803F: BC B1 80        FCB    $BC,$B1,$80           ; ID 45: -> Bank 1 $BCB1 (console_prompt_choice)
  8042: BC 23 80        FCB    $BC,$23,$80           ; ID 46: -> Bank 1 $BC23 (console_print_menu)
  8045: BA 8A 80        FCB    $BA,$8A,$80           ; ID 47: -> Bank 1 $BA8A (console_printf_1)
  8048: BA A9 80        FCB    $BA,$A9,$80           ; ID 48: -> Bank 1 $BAA9 (console_printf_2)
  804B: BA C8 80        FCB    $BA,$C8,$80           ; ID 49: -> Bank 1 $BAC8 (console_printf_3)
  804E: BA EE 80        FCB    $BA,$EE,$80           ; ID 50: -> Bank 1 $BAEE (console_printf_4)
  8051: DC 18 80        FCB    $DC,$18,$80           ; ID 51: -> Bank 1 $DC18 (sprintf_b1)
  8054: 8A CE 80        FCB    $8A,$CE,$80           ; ID 52: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8057: 8A CE 80        FCB    $8A,$CE,$80           ; ID 53: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  805A: 8A CE 80        FCB    $8A,$CE,$80           ; ID 54: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  805D: 8A CE 80        FCB    $8A,$CE,$80           ; ID 55: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8060: 8A CE 80        FCB    $8A,$CE,$80           ; ID 56: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8063: 8A CE 80        FCB    $8A,$CE,$80           ; ID 57: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8066: 8A CE 80        FCB    $8A,$CE,$80           ; ID 58: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8069: 8A CE 80        FCB    $8A,$CE,$80           ; ID 59: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  806C: 8A CE 80        FCB    $8A,$CE,$80           ; ID 60: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  806F: 8A CE 80        FCB    $8A,$CE,$80           ; ID 61: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8072: 8A CE 80        FCB    $8A,$CE,$80           ; ID 62: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8075: 8A CE 80        FCB    $8A,$CE,$80           ; ID 63: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8078: 8A CE 80        FCB    $8A,$CE,$80           ; ID 64: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  807B: 8A CE 80        FCB    $8A,$CE,$80           ; ID 65: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  807E: 8A CE 80        FCB    $8A,$CE,$80           ; ID 66: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8081: 8A CE 80        FCB    $8A,$CE,$80           ; ID 67: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8084: 8A CE 80        FCB    $8A,$CE,$80           ; ID 68: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8087: 8A CE 80        FCB    $8A,$CE,$80           ; ID 69: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  808A: 8A CE 80        FCB    $8A,$CE,$80           ; ID 70: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  808D: 8A CE 80        FCB    $8A,$CE,$80           ; ID 71: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8090: 8A CE 80        FCB    $8A,$CE,$80           ; ID 72: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8093: 8A CE 80        FCB    $8A,$CE,$80           ; ID 73: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8096: 8A CE 80        FCB    $8A,$CE,$80           ; ID 74: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  8099: 8A CE 80        FCB    $8A,$CE,$80           ; ID 75: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  809C: 8A CE 80        FCB    $8A,$CE,$80           ; ID 76: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  809F: 8A CE 80        FCB    $8A,$CE,$80           ; ID 77: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  80A2: 8A CE 80        FCB    $8A,$CE,$80           ; ID 78: -> Bank 1 $8ACE (fatal_blink_leds_b1)
  80A5: 8A CE 80        FCB    $8A,$CE,$80           ; ID 79: -> Bank 1 $8ACE (fatal_blink_leds_b1)

; -------------------------------------------------------------------------
; far_call @ $80A8: Cross-bank trampoline: D=func_id(0..79), 5,S=has_arg, 6,S=arg1
; -------------------------------------------------------------------------
far_call:
  80A8: 34 06           PSHS   A,B
  80AA: C6 50           LDB    #$50
  80AC: 1E 9A           EXG    B,CC
  80AE: FE 3F 7C        LDU    $3F7C                ; BANK_STACK_PTR
  80B1: 33 5C           LEAU   -4,U
  80B3: FF 3F 7C        STU    $3F7C                ; BANK_STACK_PTR
  80B6: 1E 9A           EXG    B,CC
  80B8: F6 41 EF        LDB    $41EF                ; CUR_ROM_BANK_SHADOW
  80BB: 4F              CLRA
  80BC: ED C4           STD    ,U
  80BE: EC 62           LDD    2,S
  80C0: ED 42           STD    2,U
  80C2: EC E4           LDD    ,S
  80C4: 58              ASLB
  80C5: 49              ROLA
  80C6: E3 E4           ADDD   ,S
  80C8: 8E 3F CF        LDX    #$3FCF               ; FAR_CALL_TABLE[80]
  80CB: 30 8B           LEAX   D,X
  80CD: A6 02           LDA    2,X
  80CF: C6 50           LDB    #$50
  80D1: 1E 9A           EXG    B,CC
  80D3: B7 41 EF        STA    $41EF                ; CUR_ROM_BANK_SHADOW
  80D6: 34 02           PSHS   A
  80D8: A6 9F EE 1A     LDA    [$EE1A]
  80DC: 84 7F           ANDA   #$7F
  80DE: AA E0           ORA    ,S+
  80E0: A7 9F EE 1A     STA    [$EE1A]
  80E4: 1E 9A           EXG    B,CC
  80E6: 6D 65           TST    5,S
  80E8: 26 06           BNE    $80F0
  80EA: AD 94           JSR    [,X]
  80EC: 32 62           LEAS   2,S
  80EE: 20 08           BRA    $80F8
  80F0: EC 66           LDD    6,S
  80F2: 32 68           LEAS   8,S
  80F4: AD 94           JSR    [,X]
  80F6: 32 7A           LEAS   -6,S
  80F8: 1F 31           TFR    U,X
  80FA: 1F 02           TFR    D,Y
  80FC: FE 3F 7C        LDU    $3F7C                ; BANK_STACK_PTR
  80FF: EC 42           LDD    2,U
  8101: ED E4           STD    ,S
  8103: A6 41           LDA    1,U
  8105: C6 50           LDB    #$50
  8107: 1E 9A           EXG    B,CC
  8109: B7 41 EF        STA    $41EF                ; CUR_ROM_BANK_SHADOW
  810C: 34 02           PSHS   A
  810E: A6 9F EE 1A     LDA    [$EE1A]
  8112: 84 7F           ANDA   #$7F
  8114: AA E0           ORA    ,S+
  8116: A7 9F EE 1A     STA    [$EE1A]
  811A: 33 44           LEAU   4,U
  811C: FF 3F 7C        STU    $3F7C                ; BANK_STACK_PTR
  811F: 1E 9A           EXG    B,CC
  8121: 1F 13           TFR    X,U
  8123: 1F 20           TFR    Y,D
  8125: 39              RTS

; -------------------------------------------------------------------------
; set_cc_reg @ $8126: EXG B,CC; RTS — restore/save interrupt mask in CC
; -------------------------------------------------------------------------
set_cc_reg:
  8126: 1E 9A           EXG    B,CC
  8128: 39              RTS

; -------------------------------------------------------------------------
; word_copy @ $8129: Copy count 16-bit words: D=src, 6,S=dst, 8,S=word_count
; -------------------------------------------------------------------------
word_copy:
  8129: 34 06           PSHS   A,B
  812B: 32 7E           LEAS   -2,S
  812D: EC 68           LDD    8,S
  812F: 58              ASLB
  8130: 49              ROLA
  8131: E3 62           ADDD   2,S
  8133: ED E4           STD    ,S
  8135: AE 62           LDX    2,S
  8137: 10 AE 66        LDY    6,S
  813A: EC 81           LDD    ,X++
  813C: ED A1           STD    ,Y++
  813E: AC E4           CMPX   ,S
  8140: 25 F8           BCS    $813A
  8142: 32 64           LEAS   4,S
  8144: 39              RTS

; -------------------------------------------------------------------------
; unused_swi_isr @ $8145: SWI2/SWI3 vector: immediate RTI
; -------------------------------------------------------------------------
unused_swi_isr:
  8145: 3B              RTI

; -------------------------------------------------------------------------
; swi_veneer @ $8146: SWI vector -> fatal_blink_leds
; -------------------------------------------------------------------------
swi_veneer:
  8146: BD 8A 5B        JSR    $8A5B                ; -> far_swi_stub
  8149: 3B              RTI

; -------------------------------------------------------------------------
; firq_veneer @ $814A: FIRQ vector: save all regs, call firq_handler, restore, RTI
; -------------------------------------------------------------------------
firq_veneer:
  814A: 34 7E           PSHS   A,B,DP,X,Y,U
  814C: BD 88 94        JSR    $8894                ; -> far_firq_stub
  814F: 35 7E           PULS   A,B,DP,X,Y,U
  8151: 3B              RTI

; -------------------------------------------------------------------------
; irq_veneer @ $8152: IRQ vector: call irq_handler, RTI
; -------------------------------------------------------------------------
irq_veneer:
  8152: BD 88 9E        JSR    $889E                ; -> far_irq_stub
  8155: 3B              RTI

; -------------------------------------------------------------------------
; nmi_veneer @ $8156: NMI vector: call nmi_handler, RTI
; -------------------------------------------------------------------------
nmi_veneer:
  8156: BD 88 AB        JSR    $88AB                ; -> far_nmi_stub
  8159: 3B              RTI

; -------------------------------------------------------------------------
; enable_irq @ $815A: ANDCC #$EF — clear IRQ mask (I=0)
; -------------------------------------------------------------------------
enable_irq:
  815A: 1C EF           ANDCC  #$EF
  815C: 39              RTS

; -------------------------------------------------------------------------
; enable_firq @ $815D: ANDCC #$BF — clear FIRQ mask (F=0)
; -------------------------------------------------------------------------
enable_firq:
  815D: 1C BF           ANDCC  #$BF
  815F: 39              RTS

; -------------------------------------------------------------------------
; disable_irq @ $8160: ORCC #$10 — set IRQ mask (I=1)
; -------------------------------------------------------------------------
disable_irq:
  8160: 1A 10           ORCC   #$10
  8162: 39              RTS

; -------------------------------------------------------------------------
; disable_firq @ $8163: ORCC #$40 — set FIRQ mask (F=1)
; -------------------------------------------------------------------------
disable_firq:
  8163: 1A 40           ORCC   #$40
  8165: 39              RTS

; -------------------------------------------------------------------------
; get_sp @ $8166: Return caller SP in D
; -------------------------------------------------------------------------
get_sp:
  8166: 1F 40           TFR    S,D
  8168: C3 00 02        ADDD   #$0002
  816B: 39              RTS

; -------------------------------------------------------------------------
; set_sp @ $816C: Set hardware SP from D, preserving return address
; -------------------------------------------------------------------------
set_sp:
  816C: 35 10           PULS   X
  816E: 1F 04           TFR    D,S
  8170: 34 10           PSHS   X
  8172: 39              RTS

; -------------------------------------------------------------------------
; swap_bytes @ $8173: EXG A,B; RTS — 16-bit big-endian <-> little-endian byte swap
; -------------------------------------------------------------------------
swap_bytes:
  8173: 1E 89           EXG    A,B
  8175: 39              RTS

; -------------------------------------------------------------------------
; read_rom_header @ $8176: Copy 7-byte Tektronix ROM header from Bank 0 $8000..$8006
; -------------------------------------------------------------------------
read_rom_header:
  8176: 1F 01           TFR    D,X
  8178: CE 80 00        LDU    #$8000
  817B: E6 9F EE 1A     LDB    [$EE1A]
  817F: 1F 98           TFR    B,A
  8181: 84 7F           ANDA   #$7F
  8183: A7 9F EE 1A     STA    [$EE1A]
  8187: 10 8E 00 07     LDY    #$0007
  818B: A6 C0           LDA    ,U+
  818D: A7 80           STA    ,X+
  818F: 31 3F           LEAY   -1,Y
  8191: 26 F8           BNE    $818B
  8193: E7 9F EE 1A     STB    [$EE1A]
  8197: 39              RTS

; -------------------------------------------------------------------------
; calc_rom_fletcher16 @ $8198: Compute Fletcher-16 over Bank 0 ($8002..$FFFF) + Bank 1 ($8000..$FFFF)
; -------------------------------------------------------------------------
calc_rom_fletcher16:
  8198: A6 9F EE 1A     LDA    [$EE1A]
  819C: 1F 03           TFR    D,U
  819E: 84 7F           ANDA   #$7F
  81A0: A7 9F EE 1A     STA    [$EE1A]
  81A4: 10 8E 80 02     LDY    #$8002
  81A8: 8E 00 00        LDX    #$0000
  81AB: 5F              CLRB
  81AC: EB A0           ADDB   ,Y+
  81AE: C9 00           ADCB   #$00
  81B0: 3A              ABX
  81B1: 8C 01 00        CMPX   #$0100
  81B4: 25 04           BCS    $81BA
  81B6: 30 89 FF 01     LEAX   -255,X
  81BA: 10 8C 00 00     CMPY   #$0000
  81BE: 26 EC           BNE    $81AC
  81C0: A6 9F EE 1A     LDA    [$EE1A]
  81C4: 8A 80           ORA    #$80
  81C6: A7 9F EE 1A     STA    [$EE1A]
  81CA: 10 8E 80 00     LDY    #$8000
  81CE: EB A0           ADDB   ,Y+
  81D0: C9 00           ADCB   #$00
  81D2: 3A              ABX
  81D3: 8C 01 00        CMPX   #$0100
  81D6: 25 04           BCS    $81DC
  81D8: 30 89 FF 01     LEAX   -255,X
  81DC: 10 8C 00 00     CMPY   #$0000
  81E0: 26 EC           BNE    $81CE
  81E2: 1E 01           EXG    D,X
  81E4: 1E 89           EXG    A,B
  81E6: 1E 01           EXG    D,X
  81E8: 3A              ABX
  81E9: 1F 30           TFR    U,D
  81EB: A7 9F EE 1A     STA    [$EE1A]
  81EF: 1E 01           EXG    D,X
  81F1: 39              RTS

; -------------------------------------------------------------------------
; post_rom_fail_halt @ $81F2: POST failure: write $F6 to LEDs ($6810) and halt
; -------------------------------------------------------------------------
post_rom_fail_halt:
  81F2: 86 F6           LDA    #$F6
  81F4: A7 9F EE 46     STA    [$EE46]
  81F8: 20 FE           BRA    $81F8

; -------------------------------------------------------------------------
; post_ram_fail_scope_loop @ $81FA: POST failure: write $F5 to LEDs ($6810) and loop R/W on failing addr ,Y
; -------------------------------------------------------------------------
post_ram_fail_scope_loop:
  81FA: 86 F5           LDA    #$F5
  81FC: A7 9F EE 46     STA    [$EE46]
  8200: E7 A4           STB    ,Y
  8202: A6 A4           LDA    ,Y
  8204: 20 FA           BRA    $8200

; -------------------------------------------------------------------------
; post_ram_walking_ones @ $8206: Walking-1 bit test on probe addresses $0000, $0001, $4000
; -------------------------------------------------------------------------
post_ram_walking_ones:
  8206: 86 FF           LDA    #$FF
  8208: 97 00           STA    <$00
  820A: 97 01           STA    <$01
  820C: B7 40 00        STA    $4000
  820F: CE 00 00        LDU    #$0000
  8212: 10 8E 00 03     LDY    #$0003
  8216: C6 FF           LDB    #$FF
  8218: 1F 98           TFR    B,A
  821A: A8 C4           EORA   ,U
  821C: 26 3B           BNE    $8259
  821E: C6 80           LDB    #$80
  8220: 8E 00 08        LDX    #$0008
  8223: E7 C4           STB    ,U
  8225: 1F 98           TFR    B,A
  8227: A8 C4           EORA   ,U
  8229: 26 2E           BNE    $8259
  822B: 1C FE           ANDCC  #$FE
  822D: 56              RORB
  822E: 30 1F           LEAX   -1,X
  8230: 26 F1           BNE    $8223
  8232: 86 00           LDA    #$00
  8234: A7 C4           STA    ,U
  8236: 33 41           LEAU   1,U
  8238: 11 83 00 02     CMPU   #$0002
  823C: 26 03           BNE    $8241
  823E: CE 40 00        LDU    #$4000
  8241: 31 3F           LEAY   -1,Y
  8243: 26 D1           BNE    $8216
  8245: 8E 00 00        LDX    #$0000
  8248: C6 00           LDB    #$00
  824A: 1F 98           TFR    B,A
  824C: A8 84           EORA   ,X
  824E: 26 09           BNE    $8259
  8250: A8 01           EORA   1,X
  8252: 26 05           BNE    $8259
  8254: 8E 40 00        LDX    #$4000
  8257: A8 84           EORA   ,X
  8259: 39              RTS

; -------------------------------------------------------------------------
; post_ram_march_test @ $825A: 5-pass march test (AA/CC/F0/55/AA) on Y..Y+U
; -------------------------------------------------------------------------
post_ram_march_test:
  825A: 1F 31           TFR    U,X
  825C: C6 AA           LDB    #$AA
  825E: E7 A0           STB    ,Y+
  8260: 30 1F           LEAX   -1,X
  8262: 26 FA           BNE    $825E
  8264: 1F 30           TFR    U,D
  8266: 43              COMA
  8267: 53              COMB
  8268: 31 AB           LEAY   D,Y
  826A: 31 21           LEAY   1,Y
  826C: 1F 31           TFR    U,X
  826E: C6 AA           LDB    #$AA
  8270: 1F 98           TFR    B,A
  8272: A8 A4           EORA   ,Y
  8274: 26 70           BNE    $82E6
  8276: 86 CC           LDA    #$CC
  8278: A7 A0           STA    ,Y+
  827A: 30 1F           LEAX   -1,X
  827C: 26 F2           BNE    $8270
  827E: 1F 30           TFR    U,D
  8280: 43              COMA
  8281: 53              COMB
  8282: 31 AB           LEAY   D,Y
  8284: 31 21           LEAY   1,Y
  8286: 1F 31           TFR    U,X
  8288: C6 CC           LDB    #$CC
  828A: 1F 98           TFR    B,A
  828C: A8 A4           EORA   ,Y
  828E: 26 56           BNE    $82E6
  8290: 86 F0           LDA    #$F0
  8292: A7 A0           STA    ,Y+
  8294: 30 1F           LEAX   -1,X
  8296: 26 F2           BNE    $828A
  8298: 1F 30           TFR    U,D
  829A: 43              COMA
  829B: 53              COMB
  829C: 31 AB           LEAY   D,Y
  829E: 31 21           LEAY   1,Y
  82A0: 1F 31           TFR    U,X
  82A2: C6 F0           LDB    #$F0
  82A4: 1F 98           TFR    B,A
  82A6: A8 A4           EORA   ,Y
  82A8: 26 3C           BNE    $82E6
  82AA: 86 55           LDA    #$55
  82AC: A7 A0           STA    ,Y+
  82AE: 30 1F           LEAX   -1,X
  82B0: 26 F2           BNE    $82A4
  82B2: 1F 30           TFR    U,D
  82B4: 43              COMA
  82B5: 53              COMB
  82B6: 31 AB           LEAY   D,Y
  82B8: 31 21           LEAY   1,Y
  82BA: 1F 31           TFR    U,X
  82BC: C6 55           LDB    #$55
  82BE: 1F 98           TFR    B,A
  82C0: A8 A4           EORA   ,Y
  82C2: 26 22           BNE    $82E6
  82C4: 86 AA           LDA    #$AA
  82C6: A7 A0           STA    ,Y+
  82C8: 30 1F           LEAX   -1,X
  82CA: 26 F2           BNE    $82BE
  82CC: 1F 30           TFR    U,D
  82CE: 43              COMA
  82CF: 53              COMB
  82D0: 31 AB           LEAY   D,Y
  82D2: 31 21           LEAY   1,Y
  82D4: 1F 31           TFR    U,X
  82D6: C6 AA           LDB    #$AA
  82D8: 1F 98           TFR    B,A
  82DA: A8 A4           EORA   ,Y
  82DC: 26 08           BNE    $82E6
  82DE: 31 21           LEAY   1,Y
  82E0: 30 1F           LEAX   -1,X
  82E2: 26 F4           BNE    $82D8
  82E4: 86 00           LDA    #$00
  82E6: 39              RTS

; === POST RAM Test Continuation Jump Table (Bank 1) ($82E7..$82EE, 8 bytes) ===
  82E7: 83 28                   FDB    $8328                        ; POST stage 0 -> $8328
  82E9: 83 4B                   FDB    $834B                        ; POST stage 1 -> $834B
  82EB: 83 65                   FDB    $8365                        ; POST stage 2 -> $8365
  82ED: 83 7D                   FDB    $837D                        ; POST stage 3 -> $837D

; -------------------------------------------------------------------------
; reset_entry @ $82EF: Hardware RESET vector ($FFFE): POST, ROM/RAM tests, copy far-call tables, -> main()
; -------------------------------------------------------------------------
reset_entry:
  82EF: 86 04           LDA    #$04
  82F1: A7 9F EE 1A     STA    [$EE1A]
  82F5: 8A 20           ORA    #$20
  82F7: A7 9F EE 1A     STA    [$EE1A]
  82FB: 6F 9F EE 40     CLR    [$EE40]
  82FF: 6F 9F EE 3E     CLR    [$EE3E]
  8303: 86 00           LDA    #$00
  8305: 1F 8B           TFR    A,DP
  8307: 86 FA           LDA    #$FA
  8309: A7 9F EE 46     STA    [$EE46]
  830D: 8E 80 04        LDX    #$8004
  8310: A6 80           LDA    ,X+
  8312: AB 80           ADDA   ,X+
  8314: 4C              INCA
  8315: 10 26 FE D9     LBNE   $81F2                ; post_rom_fail_halt
  8319: A6 80           LDA    ,X+
  831B: 81 F0           CMPA   #$F0
  831D: 10 26 FE D1     LBNE   $81F2                ; post_rom_fail_halt
  8321: 10 CE 82 E7     LDS    #$82E7
  8325: 7E 81 98        JMP    $8198                ; calc_rom_fletcher16

; -------------------------------------------------------------------------
; post_after_walk1 @ $8328: POST continuation: switch Bank 0, march test $0000..$2A07
; -------------------------------------------------------------------------
post_after_walk1:
  8328: 1E 02           EXG    D,Y
  832A: A6 9F EE 1A     LDA    [$EE1A]
  832E: 84 7F           ANDA   #$7F
  8330: A7 9F EE 1A     STA    [$EE1A]
  8334: 8E 80 00        LDX    #$8000
  8337: 10 AC 84        CMPY   ,X
  833A: 10 26 FE B4     LBNE   $81F2                ; post_rom_fail_halt
  833E: 86 F9           LDA    #$F9
  8340: A7 9F EE 46     STA    [$EE46]
  8344: 10 CE 82 E9     LDS    #$82E9
  8348: 7E 82 06        JMP    $8206                ; post_ram_walking_ones

; -------------------------------------------------------------------------
; post_after_march1 @ $834B: POST continuation: march test $2A08..$2BA1
; -------------------------------------------------------------------------
post_after_march1:
  834B: 1F 32           TFR    U,Y
  834D: 4D              TSTA
  834E: 10 26 FE A8     LBNE   $81FA                ; post_ram_fail_scope_loop
  8352: CC 2B A2        LDD    #$2BA2               ; MAILBOX.status_flags
  8355: 83 2A 08        SUBD   #$2A08
  8358: 1F 03           TFR    D,U
  835A: 10 8E 2A 08     LDY    #$2A08
  835E: 10 CE 82 EB     LDS    #$82EB
  8362: 7E 82 5A        JMP    $825A                ; post_ram_march_test

; -------------------------------------------------------------------------
; post_after_march2 @ $8365: POST continuation: march test $2C48..$5FFF (skips IPC mailbox)
; -------------------------------------------------------------------------
post_after_march2:
  8365: 4D              TSTA
  8366: 10 26 FE 90     LBNE   $81FA                ; post_ram_fail_scope_loop
  836A: CC 5F FF        LDD    #$5FFF
  836D: 83 2C 48        SUBD   #$2C48
  8370: 1F 03           TFR    D,U
  8372: 10 8E 2C 48     LDY    #$2C48
  8376: 10 CE 82 ED     LDS    #$82ED
  837A: 7E 82 5A        JMP    $825A                ; post_ram_march_test

; -------------------------------------------------------------------------
; post_copy_far_tables @ $837D: POST continuation: copy Bank 0 & Bank 1 far-call tables, jump to main()
; -------------------------------------------------------------------------
post_copy_far_tables:
  837D: 4D              TSTA
  837E: 10 26 FE 78     LBNE   $81FA                ; post_ram_fail_scope_loop
  8382: 10 CE 5F DF     LDS    #$5FDF               ; MAIN_STACK_TOP
  8386: CC 00 3C        LDD    #$003C
  8389: 34 06           PSHS   A,B
  838B: CC 3F CF        LDD    #$3FCF               ; FAR_CALL_TABLE[80]
  838E: 34 06           PSHS   A,B
  8390: CC 80 30        LDD    #$8030
  8393: BD 81 29        JSR    $8129                ; -> word_copy
  8396: 32 62           LEAS   2,S
  8398: A6 9F EE 1A     LDA    [$EE1A]
  839C: 8A 80           ORA    #$80
  839E: A7 9F EE 1A     STA    [$EE1A]
  83A2: CC 40 47        LDD    #$4047
  83A5: 34 06           PSHS   A,B
  83A7: CC 80 30        LDD    #$8030
  83AA: BD 81 29        JSR    $8129                ; -> word_copy
  83AD: 32 64           LEAS   4,S
  83AF: 4F              CLRA
  83B0: 5F              CLRB
  83B1: 16 07 B2        LBRA   $8B66

; -------------------------------------------------------------------------
; enter_bank0_normal_mode @ $83B4: Select Bank 0, reset SP=$5FDF, jump to Bank 0 normal mode
; -------------------------------------------------------------------------
enter_bank0_normal_mode:
  83B4: A6 9F EE 1A     LDA    [$EE1A]
  83B8: 84 7F           ANDA   #$7F
  83BA: A7 9F EE 1A     STA    [$EE1A]
  83BE: 10 CE 5F DF     LDS    #$5FDF               ; MAIN_STACK_TOP
  83C2: 16 07 99        LBRA   $8B5E

; === Bank 1 MC6809 Vector Table ($FFF0..$FFFF, 16 bytes) ===
  FFF0: 3F 3F           FDB    $3F3F                ; RSVD
  FFF2: 81 45           FDB    $8145                ; SWI3
  FFF4: 81 45           FDB    $8145                ; SWI2
  FFF6: 81 4A           FDB    $814A                ; FIRQ
  FFF8: 81 52           FDB    $8152                ; IRQ
  FFFA: 81 46           FDB    $8146                ; SWI
  FFFC: 81 56           FDB    $8156                ; NMI
  FFFE: 82 EF           FDB    $82EF                ; RESET
