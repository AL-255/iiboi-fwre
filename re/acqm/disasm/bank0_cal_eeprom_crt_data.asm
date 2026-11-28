; =============================================================================
; Tektronix 11801 Acquisition MPU (ACQM, Board A25) — Bank 0 Disassembly (Part 2)
; File: bank0_cal_eeprom_crt_data.asm
; Scope: Bank 0 $AFA5..$FFEF (file 0x2FA5..0x7FEF, 20,555 bytes)
;        Sampling Head EEPROM & Management ($AFA5..$BD29),
;        4-Part Internal Calibration Engine ($BD2A..$DF51),
;        NMC9306/9346 Microwire EEPROM Driver ($DF52..$E187),
;        Calibration Exerciser ($E188..$E820), C/Float Runtime ($E821..$F2DD),
;        Data Tables & String Pool ($F2DE..$F6E8), Padding ($F6E9..$F71F),
;        Embedded Xilinx XC2018 FPGA Bitstream ($F720..$FFE9), Tail Pad ($FFEA..$FFEF).
; =============================================================================

; @BANK 0

; -------------------------------------------------------------------------
; read_all_head_eeproms @ $AFA5: Read both Sampling Head EEPROMs into $2A66/$2AFA and validate
; -------------------------------------------------------------------------
read_all_head_eeproms:
  AFA5: 32 7B           LEAS   -5,S
  AFA7: 5F              CLRB
  AFA8: 4F              CLRA
  AFA9: 34 06           PSHS   A,B
  AFAB: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  AFAE: 32 62           LEAS   2,S
  AFB0: ED 63           STD    3,S
  AFB2: 10 83 FF FF     CMPD   #$FFFF
  AFB6: 27 19           BEQ    $AFD1
  AFB8: 10 83 00 00     CMPD   #$0000
  AFBC: 27 13           BEQ    $AFD1
  AFBE: 5F              CLRB
  AFBF: 4F              CLRA
  AFC0: 17 00 C4        LBSR   $B087                ; -> validate_head_eeprom
  AFC3: C1 01           CMPB   #$01
  AFC5: 26 2B           BNE    $AFF2
  AFC7: 5F              CLRB
  AFC8: 4F              CLRA
  AFC9: FD 2A 68        STD    $2A68
  AFCC: FD 2A 66        STD    $2A66                ; ACQM_MAILBOX.head1_eeprom[148]
  AFCF: 20 21           BRA    $AFF2
  AFD1: 5F              CLRB
  AFD2: 4F              CLRA
  AFD3: FD 2A 68        STD    $2A68
  AFD6: FD 2A 66        STD    $2A66                ; ACQM_MAILBOX.head1_eeprom[148]
  AFD9: 8E 2A F0        LDX    #$2AF0
  AFDC: AF 61           STX    1,S
  AFDE: 6F E4           CLR    ,S
  AFE0: 20 0A           BRA    $AFEC
  AFE2: C6 FF           LDB    #$FF
  AFE4: AE 61           LDX    1,S
  AFE6: E7 80           STB    ,X+
  AFE8: AF 61           STX    1,S
  AFEA: 6C E4           INC    ,S
  AFEC: E6 E4           LDB    ,S
  AFEE: C1 08           CMPB   #$08
  AFF0: 25 F0           BCS    $AFE2
  AFF2: 5F              CLRB
  AFF3: 4F              CLRA
  AFF4: 34 06           PSHS   A,B
  AFF6: CC 00 01        LDD    #$0001
  AFF9: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  AFFC: 32 62           LEAS   2,S
  AFFE: ED 63           STD    3,S
  B000: 10 83 FF FF     CMPD   #$FFFF
  B004: 27 19           BEQ    $B01F
  B006: 10 83 00 00     CMPD   #$0000
  B00A: 27 13           BEQ    $B01F
  B00C: CC 00 01        LDD    #$0001
  B00F: 8D 76           BSR    $B087                ; -> validate_head_eeprom
  B011: C1 01           CMPB   #$01
  B013: 26 2B           BNE    $B040
  B015: 5F              CLRB
  B016: 4F              CLRA
  B017: FD 2A FC        STD    $2AFC
  B01A: FD 2A FA        STD    $2AFA                ; ACQM_MAILBOX.head2_eeprom[148]
  B01D: 20 21           BRA    $B040
  B01F: 5F              CLRB
  B020: 4F              CLRA
  B021: FD 2A FC        STD    $2AFC
  B024: FD 2A FA        STD    $2AFA                ; ACQM_MAILBOX.head2_eeprom[148]
  B027: 8E 2B 84        LDX    #$2B84
  B02A: AF 61           STX    1,S
  B02C: 6F E4           CLR    ,S
  B02E: 20 0A           BRA    $B03A
  B030: C6 FF           LDB    #$FF
  B032: AE 61           LDX    1,S
  B034: E7 80           STB    ,X+
  B036: AF 61           STX    1,S
  B038: 6C E4           INC    ,S
  B03A: E6 E4           LDB    ,S
  B03C: C1 08           CMPB   #$08
  B03E: 25 F0           BCS    $B030
  B040: 6F E4           CLR    ,S
  B042: 20 3A           BRA    $B07E
  B044: CC 00 04        LDD    #$0004
  B047: 34 06           PSHS   A,B
  B049: CC F4 1F        LDD    #$F41F
  B04C: 34 06           PSHS   A,B
  B04E: E6 64           LDB    4,S
  B050: 86 94           LDA    #$94
  B052: 3D              MUL
  B053: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B056: C3 00 82        ADDD   #$0082
  B059: BD E8 3D        JSR    $E83D                ; -> crt_b0_E83D
  B05C: 32 64           LEAS   4,S
  B05E: 10 83 00 00     CMPD   #$0000
  B062: 26 0E           BNE    $B072
  B064: E6 E4           LDB    ,S
  B066: 4F              CLRA
  B067: 8E 40 DA        LDX    #$40DA
  B06A: 30 8B           LEAX   D,X
  B06C: C6 01           LDB    #$01
  B06E: E7 84           STB    ,X
  B070: 20 0A           BRA    $B07C
  B072: E6 E4           LDB    ,S
  B074: 4F              CLRA
  B075: 8E 40 DA        LDX    #$40DA
  B078: 30 8B           LEAX   D,X
  B07A: 6F 84           CLR    ,X
  B07C: 6C E4           INC    ,S
  B07E: E6 E4           LDB    ,S
  B080: C1 02           CMPB   #$02
  B082: 25 C0           BCS    $B044
  B084: 32 65           LEAS   5,S
  B086: 39              RTS

; -------------------------------------------------------------------------
; validate_head_eeprom @ $B087: Validate sampling head EEPROM header and checksum
; -------------------------------------------------------------------------
validate_head_eeprom:
  B087: 34 04           PSHS   B
  B089: 32 79           LEAS   -7,S
  B08B: E6 67           LDB    7,S
  B08D: 86 94           LDA    #$94
  B08F: 3D              MUL
  B090: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B093: ED E4           STD    ,S
  B095: 6F 65           CLR    5,S
  B097: 20 0A           BRA    $B0A3
  B099: 5F              CLRB
  B09A: 4F              CLRA
  B09B: AE E4           LDX    ,S
  B09D: ED 81           STD    ,X++
  B09F: AF E4           STX    ,S
  B0A1: 6C 65           INC    5,S
  B0A3: E6 65           LDB    5,S
  B0A5: 4F              CLRA
  B0A6: 10 83 00 4A     CMPD   #$004A
  B0AA: 2D ED           BLT    $B099
  B0AC: E6 67           LDB    7,S
  B0AE: 86 94           LDA    #$94
  B0B0: 3D              MUL
  B0B1: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B0B4: ED E4           STD    ,S
  B0B6: 5F              CLRB
  B0B7: 4F              CLRA
  B0B8: 34 06           PSHS   A,B
  B0BA: E6 69           LDB    9,S
  B0BC: 4F              CLRA
  B0BD: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  B0C0: 32 62           LEAS   2,S
  B0C2: AE E4           LDX    ,S
  B0C4: ED 81           STD    ,X++
  B0C6: AF E4           STX    ,S
  B0C8: CC 00 01        LDD    #$0001
  B0CB: 34 06           PSHS   A,B
  B0CD: E6 69           LDB    9,S
  B0CF: 4F              CLRA
  B0D0: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  B0D3: 32 62           LEAS   2,S
  B0D5: AE E4           LDX    ,S
  B0D7: ED 81           STD    ,X++
  B0D9: AF E4           STX    ,S
  B0DB: C6 02           LDB    #$02
  B0DD: E7 64           STB    4,S
  B0DF: 6F 65           CLR    5,S
  B0E1: 20 5F           BRA    $B142
  B0E3: E6 65           LDB    5,S
  B0E5: 86 02           LDA    #$02
  B0E7: 3D              MUL
  B0E8: 8E F3 FD        LDX    #$F3FD
  B0EB: EC 8B           LDD    D,X
  B0ED: 84 00           ANDA   #$00
  B0EF: C4 01           ANDB   #$01
  B0F1: ED 7E           STD    -2,S
  B0F3: 27 23           BEQ    $B118
  B0F5: 6F 66           CLR    6,S
  B0F7: 20 17           BRA    $B110
  B0F9: E6 64           LDB    4,S
  B0FB: 6C 64           INC    4,S
  B0FD: 4F              CLRA
  B0FE: 34 06           PSHS   A,B
  B100: E6 69           LDB    9,S
  B102: 4F              CLRA
  B103: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  B106: 32 62           LEAS   2,S
  B108: AE E4           LDX    ,S
  B10A: ED 81           STD    ,X++
  B10C: AF E4           STX    ,S
  B10E: 6C 66           INC    6,S
  B110: E6 66           LDB    6,S
  B112: C1 07           CMPB   #$07
  B114: 25 E3           BCS    $B0F9
  B116: 20 28           BRA    $B140
  B118: 6F 66           CLR    6,S
  B11A: 20 17           BRA    $B133
  B11C: E6 64           LDB    4,S
  B11E: 6C 64           INC    4,S
  B120: 4F              CLRA
  B121: 34 06           PSHS   A,B
  B123: E6 69           LDB    9,S
  B125: 4F              CLRA
  B126: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  B129: 32 62           LEAS   2,S
  B12B: AE E4           LDX    ,S
  B12D: ED 81           STD    ,X++
  B12F: AF E4           STX    ,S
  B131: 6C 66           INC    6,S
  B133: E6 66           LDB    6,S
  B135: C1 05           CMPB   #$05
  B137: 25 E3           BCS    $B11C
  B139: EC E4           LDD    ,S
  B13B: C3 00 04        ADDD   #$0004
  B13E: ED E4           STD    ,S
  B140: 6C 65           INC    5,S
  B142: E6 65           LDB    5,S
  B144: C1 09           CMPB   #$09
  B146: 25 9B           BCS    $B0E3
  B148: E6 64           LDB    4,S
  B14A: C1 37           CMPB   #$37
  B14C: 27 03           BEQ    $B151
  B14E: BD 96 26        JSR    $9626                ; -> noop_handler
  B151: 6F 65           CLR    5,S
  B153: 20 17           BRA    $B16C
  B155: E6 64           LDB    4,S
  B157: 6C 64           INC    4,S
  B159: 4F              CLRA
  B15A: 34 06           PSHS   A,B
  B15C: E6 69           LDB    9,S
  B15E: 4F              CLRA
  B15F: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  B162: 32 62           LEAS   2,S
  B164: AE E4           LDX    ,S
  B166: ED 81           STD    ,X++
  B168: AF E4           STX    ,S
  B16A: 6C 65           INC    5,S
  B16C: E6 65           LDB    5,S
  B16E: C1 09           CMPB   #$09
  B170: 25 E3           BCS    $B155
  B172: EC E4           LDD    ,S
  B174: 83 00 02        SUBD   #$0002
  B177: ED E4           STD    ,S
  B179: 34 06           PSHS   A,B
  B17B: E6 69           LDB    9,S
  B17D: 86 94           LDA    #$94
  B17F: 3D              MUL
  B180: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B183: C3 00 92        ADDD   #$0092
  B186: 10 A3 E1        CMPD   ,S++
  B189: 26 06           BNE    $B191
  B18B: E6 64           LDB    4,S
  B18D: C1 40           CMPB   #$40
  B18F: 27 03           BEQ    $B194
  B191: BD 96 26        JSR    $9626                ; -> noop_handler
  B194: E6 67           LDB    7,S
  B196: 86 94           LDA    #$94
  B198: 3D              MUL
  B199: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B19C: ED E4           STD    ,S
  B19E: 5F              CLRB
  B19F: 4F              CLRA
  B1A0: ED 62           STD    2,S
  B1A2: 6F 65           CLR    5,S
  B1A4: 20 0E           BRA    $B1B4
  B1A6: EC 62           LDD    2,S
  B1A8: AE E4           LDX    ,S
  B1AA: 30 02           LEAX   2,X
  B1AC: AF E4           STX    ,S
  B1AE: E3 1E           ADDD   -2,X
  B1B0: ED 62           STD    2,S
  B1B2: 6C 65           INC    5,S
  B1B4: E6 65           LDB    5,S
  B1B6: 4F              CLRA
  B1B7: 10 83 00 4A     CMPD   #$004A
  B1BB: 2D E9           BLT    $B1A6
  B1BD: EC 62           LDD    2,S
  B1BF: 26 05           BNE    $B1C6
  B1C1: 5F              CLRB
  B1C2: 4F              CLRA
  B1C3: 32 68           LEAS   8,S
  B1C5: 39              RTS
  B1C6: CC 00 01        LDD    #$0001
  B1C9: 32 68           LEAS   8,S
  B1CB: 39              RTS
  B1CC: 32 68           LEAS   8,S
  B1CE: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_24_run_cal @ $B1CF: IPC opcode 0x24: Run internal calibration sequence
; -------------------------------------------------------------------------
ipc_cmd_24_run_cal:
  B1CF: 34 06           PSHS   A,B
  B1D1: 32 E8 A6        LEAS   -90,S
  B1D4: CC 00 01        LDD    #$0001
  B1D7: ED E8 14        STD    20,S
  B1DA: AE E8 5A        LDX    90,S
  B1DD: EC 02           LDD    2,X
  B1DF: ED E8 16        STD    22,S
  B1E2: 84 00           ANDA   #$00
  B1E4: C4 02           ANDB   #$02
  B1E6: 44              LSRA
  B1E7: 56              RORB
  B1E8: E7 E4           STB    ,S
  B1EA: EC E8 16        LDD    22,S
  B1ED: 84 00           ANDA   #$00
  B1EF: C4 01           ANDB   #$01
  B1F1: E7 61           STB    1,S
  B1F3: EC E8 16        LDD    22,S
  B1F6: 84 00           ANDA   #$00
  B1F8: C4 03           ANDB   #$03
  B1FA: E7 62           STB    2,S
  B1FC: E6 61           LDB    1,S
  B1FE: 86 02           LDA    #$02
  B200: 3D              MUL
  B201: 34 06           PSHS   A,B
  B203: E6 62           LDB    2,S
  B205: 86 94           LDA    #$94
  B207: 3D              MUL
  B208: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B20B: E3 E1           ADDD   ,S++
  B20D: 1F 01           TFR    D,X
  B20F: EC 84           LDD    ,X
  B211: BD 81 73        JSR    $8173                ; -> swap_bytes
  B214: ED E8 18        STD    24,S
  B217: E6 62           LDB    2,S
  B219: 86 0A           LDA    #$0A
  B21B: 3D              MUL
  B21C: C3 2A 08        ADDD   #$2A08
  B21F: 8E 00 04        LDX    #$0004
  B222: 30 8B           LEAX   D,X
  B224: EC 02           LDD    2,X
  B226: EE 84           LDU    ,X
  B228: ED E8 10        STD    16,S
  B22B: EF 6E           STU    14,S
  B22D: EC 6E           LDD    14,S
  B22F: ED E8 12        STD    18,S
  B232: EC E8 10        LDD    16,S
  B235: ED 6E           STD    14,S
  B237: EC E8 12        LDD    18,S
  B23A: ED E8 10        STD    16,S
  B23D: EC E8 10        LDD    16,S
  B240: EE 6E           LDU    14,S
  B242: ED E8 1C        STD    28,S
  B245: EF E8 1A        STU    26,S
  B248: 6F 63           CLR    3,S
  B24A: 20 10           BRA    $B25C
  B24C: E6 63           LDB    3,S
  B24E: 86 0C           LDA    #$0C
  B250: 3D              MUL
  B251: 30 E8 1E        LEAX   30,S
  B254: 30 8B           LEAX   D,X
  B256: 5F              CLRB
  B257: 4F              CLRA
  B258: ED 84           STD    ,X
  B25A: 6C 63           INC    3,S
  B25C: E6 63           LDB    3,S
  B25E: C1 05           CMPB   #$05
  B260: 25 EA           BCS    $B24C
  B262: 6F 65           CLR    5,S
  B264: 6F 63           CLR    3,S
  B266: 16 00 CA        LBRA   $B333
  B269: E6 63           LDB    3,S
  B26B: 86 05           LDA    #$05
  B26D: 3D              MUL
  B26E: C3 F3 D0        ADDD   #$F3D0
  B271: ED 68           STD    8,S
  B273: EC E8 18        LDD    24,S
  B276: BD 81 73        JSR    $8173                ; -> swap_bytes
  B279: AE 68           LDX    8,S
  B27B: A4 84           ANDA   ,X
  B27D: E4 01           ANDB   1,X
  B27F: 10 A3 F8 08     CMPD   [8,S]
  B283: 10 26 00 AA     LBNE   $B331
  B287: AE 68           LDX    8,S
  B289: E6 04           LDB    4,X
  B28B: E7 66           STB    6,S
  B28D: 6F 64           CLR    4,S
  B28F: 16 00 97        LBRA   $B329
  B292: E6 64           LDB    4,S
  B294: 86 03           LDA    #$03
  B296: 3D              MUL
  B297: AE 68           LDX    8,S
  B299: AE 02           LDX    2,X
  B29B: E6 8B           LDB    D,X
  B29D: E1 61           CMPB   1,S
  B29F: 10 26 00 84     LBNE   $B327
  B2A3: E6 65           LDB    5,S
  B2A5: C1 05           CMPB   #$05
  B2A7: 25 03           BCS    $B2AC
  B2A9: BD 96 26        JSR    $9626                ; -> noop_handler
  B2AC: E6 64           LDB    4,S
  B2AE: 86 03           LDA    #$03
  B2B0: 3D              MUL
  B2B1: AE 68           LDX    8,S
  B2B3: E3 02           ADDD   2,X
  B2B5: 8E 00 02        LDX    #$0002
  B2B8: 30 8B           LEAX   D,X
  B2BA: E6 84           LDB    ,X
  B2BC: CB FF           ADDB   #$FF
  B2BE: E7 67           STB    7,S
  B2C0: 86 0E           LDA    #$0E
  B2C2: 3D              MUL
  B2C3: 34 06           PSHS   A,B
  B2C5: E6 62           LDB    2,S
  B2C7: 86 94           LDA    #$94
  B2C9: 3D              MUL
  B2CA: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B2CD: E3 E1           ADDD   ,S++
  B2CF: C3 00 04        ADDD   #$0004
  B2D2: ED 6C           STD    12,S
  B2D4: E6 65           LDB    5,S
  B2D6: 86 0C           LDA    #$0C
  B2D8: 3D              MUL
  B2D9: 30 E8 1E        LEAX   30,S
  B2DC: 34 10           PSHS   X
  B2DE: E3 E1           ADDD   ,S++
  B2E0: ED 6A           STD    10,S
  B2E2: E6 64           LDB    4,S
  B2E4: 86 03           LDA    #$03
  B2E6: 3D              MUL
  B2E7: AE 68           LDX    8,S
  B2E9: E3 02           ADDD   2,X
  B2EB: 8E 00 01        LDX    #$0001
  B2EE: 30 8B           LEAX   D,X
  B2F0: E6 84           LDB    ,X
  B2F2: 4F              CLRA
  B2F3: ED F8 0A        STD    [10,S]
  B2F6: EC F8 0C        LDD    [12,S]
  B2F9: AE 6A           LDX    10,S
  B2FB: ED 02           STD    2,X
  B2FD: AE 6C           LDX    12,S
  B2FF: EC 02           LDD    2,X
  B301: AE 6A           LDX    10,S
  B303: ED 04           STD    4,X
  B305: AE 6C           LDX    12,S
  B307: E6 05           LDB    5,X
  B309: AE 6A           LDX    10,S
  B30B: E7 06           STB    6,X
  B30D: AE 6C           LDX    12,S
  B30F: E6 04           LDB    4,X
  B311: AE 6A           LDX    10,S
  B313: E7 07           STB    7,X
  B315: AE 6C           LDX    12,S
  B317: EC 08           LDD    8,X
  B319: AE 6A           LDX    10,S
  B31B: ED 08           STD    8,X
  B31D: AE 6C           LDX    12,S
  B31F: EC 0C           LDD    12,X
  B321: AE 6A           LDX    10,S
  B323: ED 0A           STD    10,X
  B325: 6C 65           INC    5,S
  B327: 6C 64           INC    4,S
  B329: E6 66           LDB    6,S
  B32B: E1 64           CMPB   4,S
  B32D: 10 22 FF 61     LBHI   $B292
  B331: 6C 63           INC    3,S
  B333: E6 63           LDB    3,S
  B335: 4F              CLRA
  B336: 10 83 00 09     CMPD   #$0009
  B33A: 10 2D FF 2B     LBLT   $B269
  B33E: 30 E8 14        LEAX   20,S
  B341: 34 10           PSHS   X
  B343: CC 00 23        LDD    #$0023
  B346: BD 9B C5        JSR    $9BC5                ; -> ipc_send_msg
  B349: 32 62           LEAS   2,S
  B34B: 32 E8 5C        LEAS   92,S
  B34E: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_0E_cal_mode_on @ $B34F: IPC opcode 0x0E: Enable calibration acquisition mode
; -------------------------------------------------------------------------
ipc_cmd_0E_cal_mode_on:
  B34F: 34 06           PSHS   A,B
  B351: 5F              CLRB
  B352: 4F              CLRA
  B353: 34 06           PSHS   A,B
  B355: EC 62           LDD    2,S
  B357: 8D 15           BSR    $B36E                ; -> process_head_change
  B359: 32 62           LEAS   2,S
  B35B: 32 62           LEAS   2,S
  B35D: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_0F_cal_mode_off @ $B35E: IPC opcode 0x0F: Disable calibration acquisition mode
; -------------------------------------------------------------------------
ipc_cmd_0F_cal_mode_off:
  B35E: 34 06           PSHS   A,B
  B360: CC 00 01        LDD    #$0001
  B363: 34 06           PSHS   A,B
  B365: EC 62           LDD    2,S
  B367: 8D 05           BSR    $B36E                ; -> process_head_change
  B369: 32 62           LEAS   2,S
  B36B: 32 62           LEAS   2,S
  B36D: 39              RTS

; -------------------------------------------------------------------------
; process_head_change @ $B36E: Handle sampling head insertion/removal event
; -------------------------------------------------------------------------
process_head_change:
  B36E: 34 06           PSHS   A,B
  B370: 32 E8 E7        LEAS   -25,S
  B373: AE E8 19        LDX    25,S
  B376: EC 02           LDD    2,X
  B378: 84 00           ANDA   #$00
  B37A: C4 03           ANDB   #$03
  B37C: E7 E4           STB    ,S
  B37E: C4 02           ANDB   #$02
  B380: 54              LSRB
  B381: E7 61           STB    1,S
  B383: EC 04           LDD    4,X
  B385: E7 62           STB    2,S
  B387: E6 E4           LDB    ,S
  B389: C4 01           ANDB   #$01
  B38B: 86 02           LDA    #$02
  B38D: 3D              MUL
  B38E: 34 06           PSHS   A,B
  B390: E6 63           LDB    3,S
  B392: 86 94           LDA    #$94
  B394: 3D              MUL
  B395: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B398: E3 E1           ADDD   ,S++
  B39A: 1F 01           TFR    D,X
  B39C: EC 84           LDD    ,X
  B39E: ED 63           STD    3,S
  B3A0: E6 62           LDB    2,S
  B3A2: 27 04           BEQ    $B3A8
  B3A4: C1 04           CMPB   #$04
  B3A6: 26 3E           BNE    $B3E6
  B3A8: EC 63           LDD    3,S
  B3AA: 84 00           ANDA   #$00
  B3AC: C4 02           ANDB   #$02
  B3AE: ED 7E           STD    -2,S
  B3B0: 27 34           BEQ    $B3E6
  B3B2: E6 E4           LDB    ,S
  B3B4: 4F              CLRA
  B3B5: 8E 42 69        LDX    #$4269
  B3B8: 30 8B           LEAX   D,X
  B3BA: 34 10           PSHS   X
  B3BC: E6 62           LDB    2,S
  B3BE: 4F              CLRA
  B3BF: BE F3 72        LDX    $F372
  B3C2: 30 8B           LEAX   D,X
  B3C4: 34 10           PSHS   X
  B3C6: E6 E8 22        LDB    34,S
  B3C9: 4F              CLRA
  B3CA: 34 06           PSHS   A,B
  B3CC: 30 6B           LEAX   11,S
  B3CE: 34 10           PSHS   X
  B3D0: CC 00 03        LDD    #$0003
  B3D3: 34 06           PSHS   A,B
  B3D5: CC 00 02        LDD    #$0002
  B3D8: 34 06           PSHS   A,B
  B3DA: E6 6C           LDB    12,S
  B3DC: 4F              CLRA
  B3DD: 17 02 1C        LBSR   $B5FC                ; -> load_head_cal_params
  B3E0: 32 68           LEAS   8,S
  B3E2: E7 F1           STB    [,S++]
  B3E4: E7 F1           STB    [,S++]
  B3E6: E6 62           LDB    2,S
  B3E8: C1 02           CMPB   #$02
  B3EA: 27 04           BEQ    $B3F0
  B3EC: C1 04           CMPB   #$04
  B3EE: 26 3E           BNE    $B42E
  B3F0: EC 63           LDD    3,S
  B3F2: 84 00           ANDA   #$00
  B3F4: C4 01           ANDB   #$01
  B3F6: ED 7E           STD    -2,S
  B3F8: 27 34           BEQ    $B42E
  B3FA: E6 E4           LDB    ,S
  B3FC: 4F              CLRA
  B3FD: 8E 42 0F        LDX    #$420F
  B400: 30 8B           LEAX   D,X
  B402: 34 10           PSHS   X
  B404: E6 62           LDB    2,S
  B406: 4F              CLRA
  B407: BE F3 6E        LDX    $F36E
  B40A: 30 8B           LEAX   D,X
  B40C: 34 10           PSHS   X
  B40E: E6 E8 22        LDB    34,S
  B411: 4F              CLRA
  B412: 34 06           PSHS   A,B
  B414: 30 6B           LEAX   11,S
  B416: 34 10           PSHS   X
  B418: CC 00 02        LDD    #$0002
  B41B: 34 06           PSHS   A,B
  B41D: CC 00 01        LDD    #$0001
  B420: 34 06           PSHS   A,B
  B422: E6 6C           LDB    12,S
  B424: 4F              CLRA
  B425: 17 01 D4        LBSR   $B5FC                ; -> load_head_cal_params
  B428: 32 68           LEAS   8,S
  B42A: E7 F1           STB    [,S++]
  B42C: E7 F1           STB    [,S++]
  B42E: E6 62           LDB    2,S
  B430: C1 01           CMPB   #$01
  B432: 27 06           BEQ    $B43A
  B434: C1 04           CMPB   #$04
  B436: 10 26 00 92     LBNE   $B4CC
  B43A: EC 63           LDD    3,S
  B43C: 84 00           ANDA   #$00
  B43E: C4 01           ANDB   #$01
  B440: ED 7E           STD    -2,S
  B442: 10 27 00 86     LBEQ   $B4CC
  B446: E6 E4           LDB    ,S
  B448: 86 04           LDA    #$04
  B44A: 3D              MUL
  B44B: 8E 41 84        LDX    #$4184
  B44E: 30 8B           LEAX   D,X
  B450: 34 10           PSHS   X
  B452: E6 E8 20        LDB    32,S
  B455: 4F              CLRA
  B456: 34 06           PSHS   A,B
  B458: 30 69           LEAX   9,S
  B45A: 34 10           PSHS   X
  B45C: CC 00 01        LDD    #$0001
  B45F: 34 06           PSHS   A,B
  B461: 34 06           PSHS   A,B
  B463: E6 6A           LDB    10,S
  B465: 4F              CLRA
  B466: 17 01 93        LBSR   $B5FC                ; -> load_head_cal_params
  B469: 32 68           LEAS   8,S
  B46B: ED F1           STD    [,S++]
  B46D: E6 E4           LDB    ,S
  B46F: 86 04           LDA    #$04
  B471: 3D              MUL
  B472: C3 41 84        ADDD   #$4184
  B475: 8E 00 02        LDX    #$0002
  B478: 30 8B           LEAX   D,X
  B47A: EC 65           LDD    5,S
  B47C: ED 84           STD    ,X
  B47E: E6 E4           LDB    ,S
  B480: 86 0A           LDA    #$0A
  B482: 3D              MUL
  B483: C3 2A 08        ADDD   #$2A08
  B486: 8E 00 08        LDX    #$0008
  B489: 30 8B           LEAX   D,X
  B48B: EC 84           LDD    ,X
  B48D: 84 00           ANDA   #$00
  B48F: C4 04           ANDB   #$04
  B491: ED 7E           STD    -2,S
  B493: 27 1F           BEQ    $B4B4
  B495: E6 E4           LDB    ,S
  B497: 86 02           LDA    #$02
  B499: 3D              MUL
  B49A: BE F3 70        LDX    $F370
  B49D: 30 8B           LEAX   D,X
  B49F: 34 10           PSHS   X
  B4A1: E6 62           LDB    2,S
  B4A3: 86 04           LDA    #$04
  B4A5: 3D              MUL
  B4A6: C3 41 84        ADDD   #$4184
  B4A9: 8E 00 02        LDX    #$0002
  B4AC: 30 8B           LEAX   D,X
  B4AE: EC 84           LDD    ,X
  B4B0: ED F1           STD    [,S++]
  B4B2: 20 18           BRA    $B4CC
  B4B4: E6 E4           LDB    ,S
  B4B6: 86 02           LDA    #$02
  B4B8: 3D              MUL
  B4B9: BE F3 70        LDX    $F370
  B4BC: 30 8B           LEAX   D,X
  B4BE: 34 10           PSHS   X
  B4C0: E6 62           LDB    2,S
  B4C2: 86 04           LDA    #$04
  B4C4: 3D              MUL
  B4C5: 8E 41 84        LDX    #$4184
  B4C8: EC 8B           LDD    D,X
  B4CA: ED F1           STD    [,S++]
  B4CC: E6 62           LDB    2,S
  B4CE: C1 03           CMPB   #$03
  B4D0: 27 06           BEQ    $B4D8
  B4D2: C1 04           CMPB   #$04
  B4D4: 10 26 00 A8     LBNE   $B580
  B4D8: EC 63           LDD    3,S
  B4DA: 84 00           ANDA   #$00
  B4DC: C4 0C           ANDB   #$0C
  B4DE: ED 7E           STD    -2,S
  B4E0: 10 27 00 9C     LBEQ   $B580
  B4E4: E6 E4           LDB    ,S
  B4E6: 86 02           LDA    #$02
  B4E8: 3D              MUL
  B4E9: 8E 41 FE        LDX    #$41FE
  B4EC: 30 8B           LEAX   D,X
  B4EE: 34 10           PSHS   X
  B4F0: E6 E8 20        LDB    32,S
  B4F3: 4F              CLRA
  B4F4: 34 06           PSHS   A,B
  B4F6: 30 69           LEAX   9,S
  B4F8: 34 10           PSHS   X
  B4FA: CC 00 04        LDD    #$0004
  B4FD: 34 06           PSHS   A,B
  B4FF: CC 00 0C        LDD    #$000C
  B502: 34 06           PSHS   A,B
  B504: E6 6A           LDB    10,S
  B506: 4F              CLRA
  B507: 17 00 F2        LBSR   $B5FC                ; -> load_head_cal_params
  B50A: 32 68           LEAS   8,S
  B50C: E7 F1           STB    [,S++]
  B50E: E6 E4           LDB    ,S
  B510: 86 02           LDA    #$02
  B512: 3D              MUL
  B513: C3 41 FE        ADDD   #$41FE
  B516: 8E 00 01        LDX    #$0001
  B519: 30 8B           LEAX   D,X
  B51B: E6 66           LDB    6,S
  B51D: E7 84           STB    ,X
  B51F: E6 E4           LDB    ,S
  B521: 86 0A           LDA    #$0A
  B523: 3D              MUL
  B524: C3 2A 08        ADDD   #$2A08
  B527: 8E 00 08        LDX    #$0008
  B52A: 30 8B           LEAX   D,X
  B52C: EC 84           LDD    ,X
  B52E: 84 00           ANDA   #$00
  B530: C4 01           ANDB   #$01
  B532: ED 7E           STD    -2,S
  B534: 27 4A           BEQ    $B580
  B536: E6 E4           LDB    ,S
  B538: 86 0A           LDA    #$0A
  B53A: 3D              MUL
  B53B: C3 2A 08        ADDD   #$2A08
  B53E: 8E 00 08        LDX    #$0008
  B541: 30 8B           LEAX   D,X
  B543: EC 84           LDD    ,X
  B545: 84 00           ANDA   #$00
  B547: C4 02           ANDB   #$02
  B549: ED 7E           STD    -2,S
  B54B: 27 1D           BEQ    $B56A
  B54D: E6 E4           LDB    ,S
  B54F: 4F              CLRA
  B550: BE F3 76        LDX    $F376
  B553: 30 8B           LEAX   D,X
  B555: 34 10           PSHS   X
  B557: E6 62           LDB    2,S
  B559: 86 02           LDA    #$02
  B55B: 3D              MUL
  B55C: C3 41 FE        ADDD   #$41FE
  B55F: 8E 00 01        LDX    #$0001
  B562: 30 8B           LEAX   D,X
  B564: E6 84           LDB    ,X
  B566: E7 F1           STB    [,S++]
  B568: 20 16           BRA    $B580
  B56A: E6 E4           LDB    ,S
  B56C: 4F              CLRA
  B56D: BE F3 76        LDX    $F376
  B570: 30 8B           LEAX   D,X
  B572: 34 10           PSHS   X
  B574: E6 62           LDB    2,S
  B576: 86 02           LDA    #$02
  B578: 3D              MUL
  B579: 8E 41 FE        LDX    #$41FE
  B57C: E6 8B           LDB    D,X
  B57E: E7 F1           STB    [,S++]
  B580: CC 00 02        LDD    #$0002
  B583: ED 67           STD    7,S
  B585: AE E8 19        LDX    25,S
  B588: EC 02           LDD    2,X
  B58A: ED 69           STD    9,S
  B58C: EC 04           LDD    4,X
  B58E: ED 6B           STD    11,S
  B590: E6 E4           LDB    ,S
  B592: 4F              CLRA
  B593: 8E 42 69        LDX    #$4269
  B596: E6 8B           LDB    D,X
  B598: 4F              CLRA
  B599: ED 6D           STD    13,S
  B59B: E6 E4           LDB    ,S
  B59D: 4F              CLRA
  B59E: 8E 42 0F        LDX    #$420F
  B5A1: E6 8B           LDB    D,X
  B5A3: 4F              CLRA
  B5A4: ED 6F           STD    15,S
  B5A6: E6 E4           LDB    ,S
  B5A8: 86 04           LDA    #$04
  B5AA: 3D              MUL
  B5AB: 8E 41 84        LDX    #$4184
  B5AE: EC 8B           LDD    D,X
  B5B0: ED E8 11        STD    17,S
  B5B3: E6 E4           LDB    ,S
  B5B5: 86 04           LDA    #$04
  B5B7: 3D              MUL
  B5B8: 34 06           PSHS   A,B
  B5BA: 1F 10           TFR    X,D
  B5BC: E3 E1           ADDD   ,S++
  B5BE: 8E 00 02        LDX    #$0002
  B5C1: 30 8B           LEAX   D,X
  B5C3: EC 84           LDD    ,X
  B5C5: ED E8 13        STD    19,S
  B5C8: E6 E4           LDB    ,S
  B5CA: 86 02           LDA    #$02
  B5CC: 3D              MUL
  B5CD: 8E 41 FE        LDX    #$41FE
  B5D0: E6 8B           LDB    D,X
  B5D2: 4F              CLRA
  B5D3: ED E8 15        STD    21,S
  B5D6: E6 E4           LDB    ,S
  B5D8: 86 02           LDA    #$02
  B5DA: 3D              MUL
  B5DB: 34 06           PSHS   A,B
  B5DD: 1F 10           TFR    X,D
  B5DF: E3 E1           ADDD   ,S++
  B5E1: 8E 00 01        LDX    #$0001
  B5E4: 30 8B           LEAX   D,X
  B5E6: E6 84           LDB    ,X
  B5E8: 4F              CLRA
  B5E9: ED E8 17        STD    23,S
  B5EC: 30 67           LEAX   7,S
  B5EE: 34 10           PSHS   X
  B5F0: CC 00 09        LDD    #$0009
  B5F3: BD 9B C5        JSR    $9BC5                ; -> ipc_send_msg
  B5F6: 32 62           LEAS   2,S
  B5F8: 32 E8 1B        LEAS   27,S
  B5FB: 39              RTS

; -------------------------------------------------------------------------
; load_head_cal_params @ $B5FC: Load calibration parameters from sampling head EEPROM
; -------------------------------------------------------------------------
load_head_cal_params:
  B5FC: 34 04           PSHS   B
  B5FE: 32 7E           LEAS   -2,S
  B600: E6 62           LDB    2,S
  B602: C4 02           ANDB   #$02
  B604: 54              LSRB
  B605: E7 E4           STB    ,S
  B607: E6 68           LDB    8,S
  B609: 4F              CLRA
  B60A: 34 06           PSHS   A,B
  B60C: E6 68           LDB    8,S
  B60E: 4F              CLRA
  B60F: 34 06           PSHS   A,B
  B611: E6 66           LDB    6,S
  B613: C4 01           ANDB   #$01
  B615: 4F              CLRA
  B616: 17 03 24        LBSR   $B93D                ; -> compute_wfm_mean_std
  B619: 32 64           LEAS   4,S
  B61B: E7 61           STB    1,S
  B61D: E6 6C           LDB    12,S
  B61F: 26 38           BNE    $B659
  B621: E6 61           LDB    1,S
  B623: 86 0E           LDA    #$0E
  B625: 3D              MUL
  B626: 34 06           PSHS   A,B
  B628: E6 62           LDB    2,S
  B62A: 86 94           LDA    #$94
  B62C: 3D              MUL
  B62D: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B630: E3 E1           ADDD   ,S++
  B632: 8E 00 10        LDX    #$0010
  B635: 30 8B           LEAX   D,X
  B637: EC 84           LDD    ,X
  B639: ED F8 09        STD    [9,S]
  B63C: E6 61           LDB    1,S
  B63E: 86 0E           LDA    #$0E
  B640: 3D              MUL
  B641: 34 06           PSHS   A,B
  B643: E6 62           LDB    2,S
  B645: 86 94           LDA    #$94
  B647: 3D              MUL
  B648: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B64B: E3 E1           ADDD   ,S++
  B64D: 8E 00 0C        LDX    #$000C
  B650: 30 8B           LEAX   D,X
  B652: EC 84           LDD    ,X
  B654: 32 63           LEAS   3,S
  B656: 39              RTS
  B657: 20 36           BRA    $B68F
  B659: E6 61           LDB    1,S
  B65B: 86 0E           LDA    #$0E
  B65D: 3D              MUL
  B65E: 34 06           PSHS   A,B
  B660: E6 62           LDB    2,S
  B662: 86 94           LDA    #$94
  B664: 3D              MUL
  B665: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B668: E3 E1           ADDD   ,S++
  B66A: 8E 00 0E        LDX    #$000E
  B66D: 30 8B           LEAX   D,X
  B66F: EC 84           LDD    ,X
  B671: ED F8 09        STD    [9,S]
  B674: E6 61           LDB    1,S
  B676: 86 0E           LDA    #$0E
  B678: 3D              MUL
  B679: 34 06           PSHS   A,B
  B67B: E6 62           LDB    2,S
  B67D: 86 94           LDA    #$94
  B67F: 3D              MUL
  B680: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B683: E3 E1           ADDD   ,S++
  B685: 8E 00 0A        LDX    #$000A
  B688: 30 8B           LEAX   D,X
  B68A: EC 84           LDD    ,X
  B68C: 32 63           LEAS   3,S
  B68E: 39              RTS
  B68F: 32 63           LEAS   3,S
  B691: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_0D_sync_heads @ $B692: IPC opcode 0x0D: Rescan and synchronize sampling heads
; -------------------------------------------------------------------------
ipc_cmd_0D_sync_heads:
  B692: 34 06           PSHS   A,B
  B694: AE E4           LDX    ,S
  B696: EC 02           LDD    2,X
  B698: 84 00           ANDA   #$00
  B69A: C4 03           ANDB   #$03
  B69C: F7 41 77        STB    $4177
  B69F: EC 04           LDD    4,X
  B6A1: F7 3D 74        STB    $3D74
  B6A4: C6 01           LDB    #$01
  B6A6: F7 41 76        STB    $4176
  B6A9: 32 62           LEAS   2,S
  B6AB: 39              RTS

; -------------------------------------------------------------------------
; configure_head_path @ $B6AC: Configure analog path for detected sampling head type
; -------------------------------------------------------------------------
configure_head_path:
  B6AC: 34 04           PSHS   B
  B6AE: 32 7D           LEAS   -3,S
  B6B0: E6 63           LDB    3,S
  B6B2: C4 02           ANDB   #$02
  B6B4: 54              LSRB
  B6B5: E7 E4           STB    ,S
  B6B7: E6 63           LDB    3,S
  B6B9: C4 01           ANDB   #$01
  B6BB: 86 02           LDA    #$02
  B6BD: 3D              MUL
  B6BE: 34 06           PSHS   A,B
  B6C0: E6 62           LDB    2,S
  B6C2: 86 94           LDA    #$94
  B6C4: 3D              MUL
  B6C5: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B6C8: E3 E1           ADDD   ,S++
  B6CA: 1F 01           TFR    D,X
  B6CC: EC 84           LDD    ,X
  B6CE: ED 61           STD    1,S
  B6D0: E6 E4           LDB    ,S
  B6D2: 4F              CLRA
  B6D3: BD E0 2C        JSR    $E02C                ; -> eeprom_ewen
  B6D6: E6 67           LDB    7,S
  B6D8: 27 04           BEQ    $B6DE
  B6DA: C1 04           CMPB   #$04
  B6DC: 26 2B           BNE    $B709
  B6DE: EC 61           LDD    1,S
  B6E0: 84 00           ANDA   #$00
  B6E2: C4 02           ANDB   #$02
  B6E4: ED 7E           STD    -2,S
  B6E6: 27 21           BEQ    $B709
  B6E8: 5F              CLRB
  B6E9: 4F              CLRA
  B6EA: 34 06           PSHS   A,B
  B6EC: E6 65           LDB    5,S
  B6EE: 4F              CLRA
  B6EF: 8E 42 69        LDX    #$4269
  B6F2: E6 8B           LDB    D,X
  B6F4: 4F              CLRA
  B6F5: 34 06           PSHS   A,B
  B6F7: CC 00 03        LDD    #$0003
  B6FA: 34 06           PSHS   A,B
  B6FC: CC 00 02        LDD    #$0002
  B6FF: 34 06           PSHS   A,B
  B701: E6 6B           LDB    11,S
  B703: 4F              CLRA
  B704: 17 01 4E        LBSR   $B855                ; -> measure_wfm_average
  B707: 32 68           LEAS   8,S
  B709: E6 67           LDB    7,S
  B70B: C1 02           CMPB   #$02
  B70D: 27 04           BEQ    $B713
  B70F: C1 04           CMPB   #$04
  B711: 26 2B           BNE    $B73E
  B713: EC 61           LDD    1,S
  B715: 84 00           ANDA   #$00
  B717: C4 01           ANDB   #$01
  B719: ED 7E           STD    -2,S
  B71B: 27 21           BEQ    $B73E
  B71D: 5F              CLRB
  B71E: 4F              CLRA
  B71F: 34 06           PSHS   A,B
  B721: E6 65           LDB    5,S
  B723: 4F              CLRA
  B724: 8E 42 0F        LDX    #$420F
  B727: E6 8B           LDB    D,X
  B729: 4F              CLRA
  B72A: 34 06           PSHS   A,B
  B72C: CC 00 02        LDD    #$0002
  B72F: 34 06           PSHS   A,B
  B731: CC 00 01        LDD    #$0001
  B734: 34 06           PSHS   A,B
  B736: E6 6B           LDB    11,S
  B738: 4F              CLRA
  B739: 17 01 19        LBSR   $B855                ; -> measure_wfm_average
  B73C: 32 68           LEAS   8,S
  B73E: E6 67           LDB    7,S
  B740: C1 01           CMPB   #$01
  B742: 27 04           BEQ    $B748
  B744: C1 04           CMPB   #$04
  B746: 26 36           BNE    $B77E
  B748: EC 61           LDD    1,S
  B74A: 84 00           ANDA   #$00
  B74C: C4 01           ANDB   #$01
  B74E: ED 7E           STD    -2,S
  B750: 27 2C           BEQ    $B77E
  B752: E6 63           LDB    3,S
  B754: 86 04           LDA    #$04
  B756: 3D              MUL
  B757: C3 41 84        ADDD   #$4184
  B75A: 8E 00 02        LDX    #$0002
  B75D: 30 8B           LEAX   D,X
  B75F: EC 84           LDD    ,X
  B761: 34 06           PSHS   A,B
  B763: E6 65           LDB    5,S
  B765: 86 04           LDA    #$04
  B767: 3D              MUL
  B768: 8E 41 84        LDX    #$4184
  B76B: EC 8B           LDD    D,X
  B76D: 34 06           PSHS   A,B
  B76F: CC 00 01        LDD    #$0001
  B772: 34 06           PSHS   A,B
  B774: 34 06           PSHS   A,B
  B776: E6 6B           LDB    11,S
  B778: 4F              CLRA
  B779: 17 00 D9        LBSR   $B855                ; -> measure_wfm_average
  B77C: 32 68           LEAS   8,S
  B77E: E6 67           LDB    7,S
  B780: C1 03           CMPB   #$03
  B782: 27 04           BEQ    $B788
  B784: C1 04           CMPB   #$04
  B786: 26 3B           BNE    $B7C3
  B788: EC 61           LDD    1,S
  B78A: 84 00           ANDA   #$00
  B78C: C4 0C           ANDB   #$0C
  B78E: ED 7E           STD    -2,S
  B790: 27 31           BEQ    $B7C3
  B792: E6 63           LDB    3,S
  B794: 86 02           LDA    #$02
  B796: 3D              MUL
  B797: C3 41 FE        ADDD   #$41FE
  B79A: 8E 00 01        LDX    #$0001
  B79D: 30 8B           LEAX   D,X
  B79F: E6 84           LDB    ,X
  B7A1: 4F              CLRA
  B7A2: 34 06           PSHS   A,B
  B7A4: E6 65           LDB    5,S
  B7A6: 86 02           LDA    #$02
  B7A8: 3D              MUL
  B7A9: 8E 41 FE        LDX    #$41FE
  B7AC: E6 8B           LDB    D,X
  B7AE: 4F              CLRA
  B7AF: 34 06           PSHS   A,B
  B7B1: CC 00 04        LDD    #$0004
  B7B4: 34 06           PSHS   A,B
  B7B6: CC 00 0C        LDD    #$000C
  B7B9: 34 06           PSHS   A,B
  B7BB: E6 6B           LDB    11,S
  B7BD: 4F              CLRA
  B7BE: 17 00 94        LBSR   $B855                ; -> measure_wfm_average
  B7C1: 32 68           LEAS   8,S
  B7C3: E6 63           LDB    3,S
  B7C5: 4F              CLRA
  B7C6: 17 01 1F        LBSR   $B8E8                ; -> wait_acq_complete
  B7C9: E6 E4           LDB    ,S
  B7CB: 4F              CLRA
  B7CC: BD E0 4A        JSR    $E04A                ; -> eeprom_ewds
  B7CF: 32 64           LEAS   4,S
  B7D1: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_10_set_cal_src @ $B7D2: IPC opcode 0x10: Select internal calibration reference source
; -------------------------------------------------------------------------
ipc_cmd_10_set_cal_src:
  B7D2: 34 06           PSHS   A,B
  B7D4: AE E4           LDX    ,S
  B7D6: EC 02           LDD    2,X
  B7D8: 84 00           ANDA   #$00
  B7DA: C4 03           ANDB   #$03
  B7DC: F7 41 99        STB    $4199
  B7DF: EC 04           LDD    4,X
  B7E1: F7 40 D9        STB    $40D9
  B7E4: EC 06           LDD    6,X
  B7E6: FD 41 9A        STD    $419A
  B7E9: C6 01           LDB    #$01
  B7EB: F7 42 0E        STB    $420E
  B7EE: 32 62           LEAS   2,S
  B7F0: 39              RTS

; -------------------------------------------------------------------------
; select_cal_reference @ $B7F1: Configure internal +2V/-2V/+16mV/GND calibration switches
; -------------------------------------------------------------------------
select_cal_reference:
  B7F1: 34 04           PSHS   B
  B7F3: 32 7C           LEAS   -4,S
  B7F5: E6 64           LDB    4,S
  B7F7: C4 02           ANDB   #$02
  B7F9: 54              LSRB
  B7FA: E7 E4           STB    ,S
  B7FC: 4F              CLRA
  B7FD: BD E0 2C        JSR    $E02C                ; -> eeprom_ewen
  B800: EC 69           LDD    9,S
  B802: 34 06           PSHS   A,B
  B804: E6 6A           LDB    10,S
  B806: 4F              CLRA
  B807: 34 06           PSHS   A,B
  B809: E6 64           LDB    4,S
  B80B: 4F              CLRA
  B80C: BD DF 91        JSR    $DF91                ; -> eeprom_write_word
  B80F: 32 64           LEAS   4,S
  B811: 5F              CLRB
  B812: 4F              CLRA
  B813: ED 62           STD    2,S
  B815: 6F 61           CLR    1,S
  B817: 20 17           BRA    $B830
  B819: E6 61           LDB    1,S
  B81B: 4F              CLRA
  B81C: 34 06           PSHS   A,B
  B81E: E6 62           LDB    2,S
  B820: 4F              CLRA
  B821: BD DF 52        JSR    $DF52                ; -> eeprom_read_word
  B824: 32 62           LEAS   2,S
  B826: 34 06           PSHS   A,B
  B828: EC 64           LDD    4,S
  B82A: E3 E1           ADDD   ,S++
  B82C: ED 62           STD    2,S
  B82E: 6C 61           INC    1,S
  B830: E6 61           LDB    1,S
  B832: C1 3F           CMPB   #$3F
  B834: 25 E3           BCS    $B819
  B836: EC 62           LDD    2,S
  B838: 43              COMA
  B839: 53              COMB
  B83A: C3 00 01        ADDD   #$0001
  B83D: 34 06           PSHS   A,B
  B83F: CC 00 3F        LDD    #$003F
  B842: 34 06           PSHS   A,B
  B844: E6 64           LDB    4,S
  B846: 4F              CLRA
  B847: BD DF 91        JSR    $DF91                ; -> eeprom_write_word
  B84A: 32 64           LEAS   4,S
  B84C: E6 E4           LDB    ,S
  B84E: 4F              CLRA
  B84F: BD E0 4A        JSR    $E04A                ; -> eeprom_ewds
  B852: 32 65           LEAS   5,S
  B854: 39              RTS

; -------------------------------------------------------------------------
; measure_wfm_average @ $B855: Acquire and average waveform samples for calibration
; -------------------------------------------------------------------------
measure_wfm_average:
  B855: 34 04           PSHS   B
  B857: 32 7C           LEAS   -4,S
  B859: E6 64           LDB    4,S
  B85B: C4 02           ANDB   #$02
  B85D: 54              LSRB
  B85E: E7 E4           STB    ,S
  B860: E6 6A           LDB    10,S
  B862: 4F              CLRA
  B863: 34 06           PSHS   A,B
  B865: E6 6A           LDB    10,S
  B867: 4F              CLRA
  B868: 34 06           PSHS   A,B
  B86A: E6 68           LDB    8,S
  B86C: C4 01           ANDB   #$01
  B86E: 4F              CLRA
  B86F: 17 00 CB        LBSR   $B93D                ; -> compute_wfm_mean_std
  B872: 32 64           LEAS   4,S
  B874: E7 61           STB    1,S
  B876: 86 0E           LDA    #$0E
  B878: 3D              MUL
  B879: 34 06           PSHS   A,B
  B87B: E6 62           LDB    2,S
  B87D: 86 94           LDA    #$94
  B87F: 3D              MUL
  B880: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B883: E3 E1           ADDD   ,S++
  B885: 8E 00 0C        LDX    #$000C
  B888: 30 8B           LEAX   D,X
  B88A: EC 6B           LDD    11,S
  B88C: ED 84           STD    ,X
  B88E: E6 61           LDB    1,S
  B890: 4F              CLRA
  B891: 17 01 2A        LBSR   $B9BE                ; -> clear_wfm_buffer
  B894: ED 62           STD    2,S
  B896: EC 6B           LDD    11,S
  B898: 34 06           PSHS   A,B
  B89A: EC 64           LDD    4,S
  B89C: 34 06           PSHS   A,B
  B89E: E6 64           LDB    4,S
  B8A0: 4F              CLRA
  B8A1: BD DF 91        JSR    $DF91                ; -> eeprom_write_word
  B8A4: 32 64           LEAS   4,S
  B8A6: E6 61           LDB    1,S
  B8A8: 86 02           LDA    #$02
  B8AA: 3D              MUL
  B8AB: 8E F3 FD        LDX    #$F3FD
  B8AE: EC 8B           LDD    D,X
  B8B0: 84 00           ANDA   #$00
  B8B2: C4 01           ANDB   #$01
  B8B4: ED 7E           STD    -2,S
  B8B6: 27 2D           BEQ    $B8E5
  B8B8: E6 61           LDB    1,S
  B8BA: 86 0E           LDA    #$0E
  B8BC: 3D              MUL
  B8BD: 34 06           PSHS   A,B
  B8BF: E6 62           LDB    2,S
  B8C1: 86 94           LDA    #$94
  B8C3: 3D              MUL
  B8C4: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B8C7: E3 E1           ADDD   ,S++
  B8C9: 8E 00 10        LDX    #$0010
  B8CC: 30 8B           LEAX   D,X
  B8CE: EC 6D           LDD    13,S
  B8D0: ED 84           STD    ,X
  B8D2: EC 6D           LDD    13,S
  B8D4: 34 06           PSHS   A,B
  B8D6: EC 64           LDD    4,S
  B8D8: C3 00 02        ADDD   #$0002
  B8DB: 34 06           PSHS   A,B
  B8DD: E6 64           LDB    4,S
  B8DF: 4F              CLRA
  B8E0: BD DF 91        JSR    $DF91                ; -> eeprom_write_word
  B8E3: 32 64           LEAS   4,S
  B8E5: 32 65           LEAS   5,S
  B8E7: 39              RTS

; -------------------------------------------------------------------------
; wait_acq_complete @ $B8E8: Poll channel acquisition completion with timeout
; -------------------------------------------------------------------------
wait_acq_complete:
  B8E8: 34 04           PSHS   B
  B8EA: 32 7A           LEAS   -6,S
  B8EC: E6 66           LDB    6,S
  B8EE: C4 02           ANDB   #$02
  B8F0: 54              LSRB
  B8F1: E7 E4           STB    ,S
  B8F3: 86 94           LDA    #$94
  B8F5: 3D              MUL
  B8F6: C3 2A 66        ADDD   #$2A66               ; ACQM_MAILBOX.head1_eeprom[148]
  B8F9: ED 63           STD    3,S
  B8FB: 5F              CLRB
  B8FC: 4F              CLRA
  B8FD: ED 61           STD    1,S
  B8FF: 6F 65           CLR    5,S
  B901: 20 0E           BRA    $B911
  B903: EC 61           LDD    1,S
  B905: AE 63           LDX    3,S
  B907: 30 02           LEAX   2,X
  B909: AF 63           STX    3,S
  B90B: E3 1E           ADDD   -2,X
  B90D: ED 61           STD    1,S
  B90F: 6C 65           INC    5,S
  B911: E6 65           LDB    5,S
  B913: 4F              CLRA
  B914: 10 83 00 49     CMPD   #$0049
  B918: 2D E9           BLT    $B903
  B91A: EC 61           LDD    1,S
  B91C: 43              COMA
  B91D: 53              COMB
  B91E: C3 00 01        ADDD   #$0001
  B921: 34 06           PSHS   A,B
  B923: CC 00 3F        LDD    #$003F
  B926: 34 06           PSHS   A,B
  B928: E6 64           LDB    4,S
  B92A: 4F              CLRA
  B92B: BD DF 91        JSR    $DF91                ; -> eeprom_write_word
  B92E: 32 64           LEAS   4,S
  B930: EC 61           LDD    1,S
  B932: 43              COMA
  B933: 53              COMB
  B934: C3 00 01        ADDD   #$0001
  B937: ED F8 03        STD    [3,S]
  B93A: 32 67           LEAS   7,S
  B93C: 39              RTS

; -------------------------------------------------------------------------
; compute_wfm_mean_std @ $B93D: Compute mean level of acquired waveform buffer
; -------------------------------------------------------------------------
compute_wfm_mean_std:
  B93D: 34 04           PSHS   B
  B93F: 32 7B           LEAS   -5,S
  B941: E6 65           LDB    5,S
  B943: C4 01           ANDB   #$01
  B945: E7 65           STB    5,S
  B947: 6F E4           CLR    ,S
  B949: 20 64           BRA    $B9AF
  B94B: E6 E4           LDB    ,S
  B94D: 86 05           LDA    #$05
  B94F: 3D              MUL
  B950: C3 F3 D0        ADDD   #$F3D0
  B953: ED 63           STD    3,S
  B955: E6 69           LDB    9,S
  B957: 4F              CLRA
  B958: 10 A3 F8 03     CMPD   [3,S]
  B95C: 26 4F           BNE    $B9AD
  B95E: AE 63           LDX    3,S
  B960: E6 04           LDB    4,X
  B962: E7 62           STB    2,S
  B964: 6F 61           CLR    1,S
  B966: 20 3C           BRA    $B9A4
  B968: E6 61           LDB    1,S
  B96A: 86 03           LDA    #$03
  B96C: 3D              MUL
  B96D: AE 63           LDX    3,S
  B96F: AE 02           LDX    2,X
  B971: E6 8B           LDB    D,X
  B973: E1 65           CMPB   5,S
  B975: 26 2B           BNE    $B9A2
  B977: E6 61           LDB    1,S
  B979: 86 03           LDA    #$03
  B97B: 3D              MUL
  B97C: AE 63           LDX    3,S
  B97E: E3 02           ADDD   2,X
  B980: 8E 00 01        LDX    #$0001
  B983: 30 8B           LEAX   D,X
  B985: E6 84           LDB    ,X
  B987: E1 6B           CMPB   11,S
  B989: 26 17           BNE    $B9A2
  B98B: E6 61           LDB    1,S
  B98D: 86 03           LDA    #$03
  B98F: 3D              MUL
  B990: AE 63           LDX    3,S
  B992: E3 02           ADDD   2,X
  B994: 8E 00 02        LDX    #$0002
  B997: 30 8B           LEAX   D,X
  B999: E6 84           LDB    ,X
  B99B: 4F              CLRA
  B99C: C3 FF FF        ADDD   #$FFFF
  B99F: 32 66           LEAS   6,S
  B9A1: 39              RTS
  B9A2: 6C 61           INC    1,S
  B9A4: E6 62           LDB    2,S
  B9A6: E1 61           CMPB   1,S
  B9A8: 22 BE           BHI    $B968
  B9AA: BD 96 26        JSR    $9626                ; -> noop_handler
  B9AD: 6C E4           INC    ,S
  B9AF: E6 E4           LDB    ,S
  B9B1: 4F              CLRA
  B9B2: 10 83 00 09     CMPD   #$0009
  B9B6: 2D 93           BLT    $B94B
  B9B8: BD 96 26        JSR    $9626                ; -> noop_handler
  B9BB: 32 66           LEAS   6,S
  B9BD: 39              RTS

; -------------------------------------------------------------------------
; clear_wfm_buffer @ $B9BE: Zero waveform RAM buffer before calibration acquire
; -------------------------------------------------------------------------
clear_wfm_buffer:
  B9BE: 34 04           PSHS   B
  B9C0: 32 7D           LEAS   -3,S
  B9C2: CC 00 06        LDD    #$0006
  B9C5: ED 61           STD    1,S
  B9C7: 6F E4           CLR    ,S
  B9C9: 20 2F           BRA    $B9FA
  B9CB: E6 E4           LDB    ,S
  B9CD: E1 63           CMPB   3,S
  B9CF: 26 05           BNE    $B9D6
  B9D1: EC 61           LDD    1,S
  B9D3: 32 64           LEAS   4,S
  B9D5: 39              RTS
  B9D6: E6 E4           LDB    ,S
  B9D8: 86 02           LDA    #$02
  B9DA: 3D              MUL
  B9DB: 8E F3 FD        LDX    #$F3FD
  B9DE: EC 8B           LDD    D,X
  B9E0: 84 00           ANDA   #$00
  B9E2: C4 01           ANDB   #$01
  B9E4: ED 7E           STD    -2,S
  B9E6: 27 09           BEQ    $B9F1
  B9E8: EC 61           LDD    1,S
  B9EA: C3 00 07        ADDD   #$0007
  B9ED: ED 61           STD    1,S
  B9EF: 20 07           BRA    $B9F8
  B9F1: EC 61           LDD    1,S
  B9F3: C3 00 05        ADDD   #$0005
  B9F6: ED 61           STD    1,S
  B9F8: 6C E4           INC    ,S
  B9FA: E6 E4           LDB    ,S
  B9FC: C1 09           CMPB   #$09
  B9FE: 25 CB           BCS    $B9CB
  BA00: BD 96 26        JSR    $9626                ; -> noop_handler
  BA03: 32 64           LEAS   4,S
  BA05: 39              RTS

; -------------------------------------------------------------------------
; ipc_cmd_09_read_status @ $BA06: IPC opcode 0x09: Return ACQM status & dot counts
; -------------------------------------------------------------------------
ipc_cmd_09_read_status:
  BA06: 34 06           PSHS   A,B
  BA08: 32 7B           LEAS   -5,S
  BA0A: EC 61           LDD    1,S
  BA0C: BD A0 27        JSR    $A027                ; -> ipc_cmd_05_reset_acq
  BA0F: FC F3 10        LDD    $F310
  BA12: FD 3C F0        STD    $3CF0
  BA15: E6 9F F3 64     LDB    [$F364]
  BA19: C4 02           ANDB   #$02
  BA1B: 5D              TSTB
  BA1C: 10 27 01 1A     LBEQ   $BB3A
  BA20: AE 65           LDX    5,S
  BA22: EC 02           LDD    2,X
  BA24: 10 83 00 00     CMPD   #$0000
  BA28: 10 27 00 C9     LBEQ   $BAF5
  BA2C: 10 83 00 01     CMPD   #$0001
  BA30: 27 0B           BEQ    $BA3D
  BA32: 10 83 00 02     CMPD   #$0002
  BA36: 10 27 00 DD     LBEQ   $BB17
  BA3A: 16 00 FD        LBRA   $BB3A
  BA3D: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  BA40: 53              COMB
  BA41: CA 03           ORB    #$03
  BA43: 53              COMB
  BA44: F7 3F 80        STB    $3F80                ; LED_SHADOW
  BA47: E7 9F F3 64     STB    [$F364]
  BA4B: BD 93 A8        JSR    $93A8                ; -> init_cal_state
  BA4E: 6F E4           CLR    ,S
  BA50: 20 7E           BRA    $BAD0
  BA52: E6 E4           LDB    ,S
  BA54: 86 02           LDA    #$02
  BA56: 3D              MUL
  BA57: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BA5A: 30 8B           LEAX   D,X
  BA5C: 1F 13           TFR    X,U
  BA5E: EC C4           LDD    ,U
  BA60: 84 FF           ANDA   #$FF
  BA62: C4 F0           ANDB   #$F0
  BA64: ED C4           STD    ,U
  BA66: E6 E4           LDB    ,S
  BA68: 4F              CLRA
  BA69: 17 05 4B        LBSR   $BFB7                ; -> cal_dispatch_part
  BA6C: E6 E4           LDB    ,S
  BA6E: 4F              CLRA
  BA6F: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  BA72: E6 8B           LDB    D,X
  BA74: C1 00           CMPB   #$00
  BA76: 26 EE           BNE    $BA66
  BA78: E6 E4           LDB    ,S
  BA7A: 4F              CLRA
  BA7B: 17 12 55        LBSR   $CCD3                ; -> b0_sub_CCD3
  BA7E: E6 E4           LDB    ,S
  BA80: 86 02           LDA    #$02
  BA82: 3D              MUL
  BA83: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BA86: EC 8B           LDD    D,X
  BA88: 84 00           ANDA   #$00
  BA8A: C4 02           ANDB   #$02
  BA8C: 10 83 00 00     CMPD   #$0000
  BA90: 26 06           BNE    $BA98
  BA92: E6 E4           LDB    ,S
  BA94: 4F              CLRA
  BA95: 17 1C 21        LBSR   $D6B9                ; -> b0_sub_D6B9
  BA98: E6 E4           LDB    ,S
  BA9A: 86 02           LDA    #$02
  BA9C: 3D              MUL
  BA9D: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BAA0: EC 8B           LDD    D,X
  BAA2: 84 00           ANDA   #$00
  BAA4: C4 02           ANDB   #$02
  BAA6: 10 83 00 00     CMPD   #$0000
  BAAA: 26 12           BNE    $BABE
  BAAC: E6 E4           LDB    ,S
  BAAE: 4F              CLRA
  BAAF: 17 1F 41        LBSR   $D9F3                ; -> b0_sub_D9F3
  BAB2: E6 E4           LDB    ,S
  BAB4: 4F              CLRA
  BAB5: 8E 3F 7A        LDX    #$3F7A
  BAB8: E6 8B           LDB    D,X
  BABA: C1 00           CMPB   #$00
  BABC: 26 EE           BNE    $BAAC
  BABE: E6 E4           LDB    ,S
  BAC0: 4F              CLRA
  BAC1: 8E 41 6A        LDX    #$416A
  BAC4: 30 8B           LEAX   D,X
  BAC6: 6F 84           CLR    ,X
  BAC8: E6 E4           LDB    ,S
  BACA: 4F              CLRA
  BACB: 17 02 C3        LBSR   $BD91                ; -> b0_sub_BD91
  BACE: 6C E4           INC    ,S
  BAD0: E6 E4           LDB    ,S
  BAD2: C1 01           CMPB   #$01
  BAD4: 10 23 FF 7A     LBLS   $BA52
  BAD8: 17 04 5F        LBSR   $BF3A                ; -> b0_sub_BF3A
  BADB: 17 04 31        LBSR   $BF0F                ; -> b0_sub_BF0F
  BADE: 17 02 49        LBSR   $BD2A                ; -> cal_run_all_channels
  BAE1: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  BAE4: 53              COMB
  BAE5: 4F              CLRA
  BAE6: 84 FF           ANDA   #$FF
  BAE8: C4 FC           ANDB   #$FC
  BAEA: 43              COMA
  BAEB: 53              COMB
  BAEC: F7 3F 80        STB    $3F80                ; LED_SHADOW
  BAEF: E7 9F F3 64     STB    [$F364]
  BAF3: 20 45           BRA    $BB3A
  BAF5: C6 01           LDB    #$01
  BAF7: F7 42 1C        STB    $421C
  BAFA: F6 41 57        LDB    $4157
  BAFD: 4F              CLRA
  BAFE: 8D 3D           BSR    $BB3D                ; -> update_diag_leds
  BB00: F6 41 57        LDB    $4157
  BB03: 27 06           BEQ    $BB0B
  BB05: 5F              CLRB
  BB06: 4F              CLRA
  BB07: ED 63           STD    3,S
  BB09: 20 05           BRA    $BB10
  BB0B: CC 00 01        LDD    #$0001
  BB0E: ED 63           STD    3,S
  BB10: E6 64           LDB    4,S
  BB12: F7 41 57        STB    $4157
  BB15: 20 23           BRA    $BB3A
  BB17: BD 93 A8        JSR    $93A8                ; -> init_cal_state
  BB1A: 7F 42 1C        CLR    $421C
  BB1D: CC 00 01        LDD    #$0001
  BB20: FD 3F 83        STD    $3F83
  BB23: FD 3F 81        STD    $3F81
  BB26: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  BB29: 53              COMB
  BB2A: 4F              CLRA
  BB2B: 84 FF           ANDA   #$FF
  BB2D: C4 FC           ANDB   #$FC
  BB2F: 43              COMA
  BB30: 53              COMB
  BB31: F7 3F 80        STB    $3F80                ; LED_SHADOW
  BB34: E7 9F F3 64     STB    [$F364]
  BB38: 20 00           BRA    $BB3A
  BB3A: 32 67           LEAS   7,S
  BB3C: 39              RTS

; -------------------------------------------------------------------------
; update_diag_leds @ $BB3D: Update diagnostic LED state machine (4-way switch)
; -------------------------------------------------------------------------
update_diag_leds:
  BB3D: 34 04           PSHS   B
  BB3F: E6 E4           LDB    ,S
  BB41: 4F              CLRA
  BB42: 8E 41 6A        LDX    #$416A
  BB45: E6 8B           LDB    D,X
  BB47: C1 00           CMPB   #$00
  BB49: 10 27 01 43     LBEQ   $BC90
  BB4D: E6 E4           LDB    ,S
  BB4F: 4F              CLRA
  BB50: E6 8B           LDB    D,X
  BB52: C0 01           SUBB   #$01
  BB54: C1 03           CMPB   #$03
  BB56: 10 22 01 24     LBHI   $BC7E
  BB5A: 4F              CLRA
  BB5B: 8E BB 62        LDX    #$BB62
  BB5E: 58              ASLB
  BB5F: 49              ROLA
  BB60: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $BB62 (4 entries) ---
  BB62: BB 6A           FDB    $BB6A                ; case 0 -> $BB6A
  BB64: BB 9F           FDB    $BB9F                ; case 1 -> $BB9F
  BB66: BB C0           FDB    $BBC0                ; case 2 -> $BBC0
  BB68: BC 16           FDB    $BC16                ; case 3 -> $BC16
  BB6A: E6 E4           LDB    ,S
  BB6C: CB 01           ADDB   #$01
  BB6E: 34 04           PSHS   B
  BB70: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  BB73: 53              COMB
  BB74: EA E0           ORB    ,S+
  BB76: 53              COMB
  BB77: F7 3F 80        STB    $3F80                ; LED_SHADOW
  BB7A: E7 9F F3 64     STB    [$F364]
  BB7E: E6 E4           LDB    ,S
  BB80: 4F              CLRA
  BB81: 17 04 33        LBSR   $BFB7                ; -> cal_dispatch_part
  BB84: E6 E4           LDB    ,S
  BB86: 4F              CLRA
  BB87: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  BB8A: E6 8B           LDB    D,X
  BB8C: C1 00           CMPB   #$00
  BB8E: 10 26 00 F8     LBNE   $BC8A
  BB92: E6 E4           LDB    ,S
  BB94: 4F              CLRA
  BB95: 8E 41 6A        LDX    #$416A
  BB98: 30 8B           LEAX   D,X
  BB9A: 6C 84           INC    ,X
  BB9C: 16 00 EB        LBRA   $BC8A
  BB9F: E6 E4           LDB    ,S
  BBA1: 4F              CLRA
  BBA2: 17 09 D9        LBSR   $C57E                ; -> b0_sub_C57E
  BBA5: E6 E4           LDB    ,S
  BBA7: 4F              CLRA
  BBA8: 8E 42 0A        LDX    #$420A
  BBAB: E6 8B           LDB    D,X
  BBAD: C1 00           CMPB   #$00
  BBAF: 10 26 00 D7     LBNE   $BC8A
  BBB3: E6 E4           LDB    ,S
  BBB5: 4F              CLRA
  BBB6: 8E 41 6A        LDX    #$416A
  BBB9: 30 8B           LEAX   D,X
  BBBB: 6C 84           INC    ,X
  BBBD: 16 00 CA        LBRA   $BC8A
  BBC0: E6 E4           LDB    ,S
  BBC2: 86 02           LDA    #$02
  BBC4: 3D              MUL
  BBC5: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BBC8: EC 8B           LDD    D,X
  BBCA: 84 00           ANDA   #$00
  BBCC: C4 02           ANDB   #$02
  BBCE: 10 83 00 00     CMPD   #$0000
  BBD2: 26 06           BNE    $BBDA
  BBD4: E6 E4           LDB    ,S
  BBD6: 4F              CLRA
  BBD7: 17 15 ED        LBSR   $D1C7                ; -> cal_part3_oscor_zero
  BBDA: E6 E4           LDB    ,S
  BBDC: 4F              CLRA
  BBDD: 8E 42 0C        LDX    #$420C
  BBE0: E6 8B           LDB    D,X
  BBE2: C1 00           CMPB   #$00
  BBE4: 10 26 00 A2     LBNE   $BC8A
  BBE8: E6 E4           LDB    ,S
  BBEA: 4F              CLRA
  BBEB: 8E 41 6A        LDX    #$416A
  BBEE: 30 8B           LEAX   D,X
  BBF0: 6C 84           INC    ,X
  BBF2: E6 E4           LDB    ,S
  BBF4: 86 02           LDA    #$02
  BBF6: 3D              MUL
  BBF7: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BBFA: EC 8B           LDD    D,X
  BBFC: 84 00           ANDA   #$00
  BBFE: C4 06           ANDB   #$06
  BC00: 10 83 00 00     CMPD   #$0000
  BC04: 10 26 00 82     LBNE   $BC8A
  BC08: E6 E4           LDB    ,S
  BC0A: 4F              CLRA
  BC0B: 17 02 32        LBSR   $BE40                ; -> b0_sub_BE40
  BC0E: 17 03 29        LBSR   $BF3A                ; -> b0_sub_BF3A
  BC11: 17 02 FB        LBSR   $BF0F                ; -> b0_sub_BF0F
  BC14: 20 74           BRA    $BC8A
  BC16: E6 E4           LDB    ,S
  BC18: 86 02           LDA    #$02
  BC1A: 3D              MUL
  BC1B: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BC1E: EC 8B           LDD    D,X
  BC20: 84 00           ANDA   #$00
  BC22: C4 02           ANDB   #$02
  BC24: 10 83 00 00     CMPD   #$0000
  BC28: 26 21           BNE    $BC4B
  BC2A: E6 E4           LDB    ,S
  BC2C: 4F              CLRA
  BC2D: 17 1D C3        LBSR   $D9F3                ; -> b0_sub_D9F3
  BC30: E6 E4           LDB    ,S
  BC32: 4F              CLRA
  BC33: 8E 3F 7A        LDX    #$3F7A
  BC36: E6 8B           LDB    D,X
  BC38: C1 00           CMPB   #$00
  BC3A: 26 19           BNE    $BC55
  BC3C: 17 02 D0        LBSR   $BF0F                ; -> b0_sub_BF0F
  BC3F: E6 E4           LDB    ,S
  BC41: 4F              CLRA
  BC42: 8E 41 6A        LDX    #$416A
  BC45: 30 8B           LEAX   D,X
  BC47: 6F 84           CLR    ,X
  BC49: 20 0A           BRA    $BC55
  BC4B: E6 E4           LDB    ,S
  BC4D: 4F              CLRA
  BC4E: 8E 41 6A        LDX    #$416A
  BC51: 30 8B           LEAX   D,X
  BC53: 6F 84           CLR    ,X
  BC55: E6 E4           LDB    ,S
  BC57: 4F              CLRA
  BC58: 8E 41 6A        LDX    #$416A
  BC5B: E6 8B           LDB    D,X
  BC5D: C1 00           CMPB   #$00
  BC5F: 26 29           BNE    $BC8A
  BC61: E6 E4           LDB    ,S
  BC63: 4F              CLRA
  BC64: 17 01 2A        LBSR   $BD91                ; -> b0_sub_BD91
  BC67: F6 3F 80        LDB    $3F80                ; LED_SHADOW
  BC6A: 53              COMB
  BC6B: 34 04           PSHS   B
  BC6D: E6 61           LDB    1,S
  BC6F: CB 01           ADDB   #$01
  BC71: 53              COMB
  BC72: E4 E0           ANDB   ,S+
  BC74: 53              COMB
  BC75: F7 3F 80        STB    $3F80                ; LED_SHADOW
  BC78: E7 9F F3 64     STB    [$F364]
  BC7C: 20 0C           BRA    $BC8A
  BC7E: E6 E4           LDB    ,S
  BC80: 4F              CLRA
  BC81: 8E 41 6A        LDX    #$416A
  BC84: 30 8B           LEAX   D,X
  BC86: 6F 84           CLR    ,X
  BC88: 20 00           BRA    $BC8A
  BC8A: 17 00 9D        LBSR   $BD2A                ; -> cal_run_all_channels
  BC8D: 32 61           LEAS   1,S
  BC8F: 39              RTS
  BC90: E6 E4           LDB    ,S
  BC92: 86 02           LDA    #$02
  BC94: 3D              MUL
  BC95: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BC98: EC 8B           LDD    D,X
  BC9A: 84 00           ANDA   #$00
  BC9C: C4 10           ANDB   #$10
  BC9E: 10 83 00 00     CMPD   #$0000
  BCA2: 27 23           BEQ    $BCC7
  BCA4: E6 E4           LDB    ,S
  BCA6: 4F              CLRA
  BCA7: 8E 41 6A        LDX    #$416A
  BCAA: 30 8B           LEAX   D,X
  BCAC: C6 01           LDB    #$01
  BCAE: E7 84           STB    ,X
  BCB0: E6 E4           LDB    ,S
  BCB2: 86 02           LDA    #$02
  BCB4: 3D              MUL
  BCB5: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BCB8: 30 8B           LEAX   D,X
  BCBA: 1F 13           TFR    X,U
  BCBC: EC C4           LDD    ,U
  BCBE: 84 FF           ANDA   #$FF
  BCC0: C4 EF           ANDB   #$EF
  BCC2: ED C4           STD    ,U
  BCC4: 32 61           LEAS   1,S
  BCC6: 39              RTS
  BCC7: 32 61           LEAS   1,S
  BCC9: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_BCCA @ $BCCA: Bank 0 subroutine @ $BCCA
; -------------------------------------------------------------------------
b0_sub_BCCA:
  BCCA: 32 7D           LEAS   -3,S
  BCCC: CC 00 10        LDD    #$0010
  BCCF: BD 81 26        JSR    $8126                ; -> set_cc_reg
  BCD2: E7 E4           STB    ,S
  BCD4: F6 41 D2        LDB    $41D2
  BCD7: C1 01           CMPB   #$01
  BCD9: 26 46           BNE    $BD21
  BCDB: FC 3C F0        LDD    $3CF0
  BCDE: 26 41           BNE    $BD21
  BCE0: F6 42 1C        LDB    $421C
  BCE3: C1 01           CMPB   #$01
  BCE5: 26 3A           BNE    $BD21
  BCE7: F6 41 57        LDB    $4157
  BCEA: 86 02           LDA    #$02
  BCEC: 3D              MUL
  BCED: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BCF0: 30 8B           LEAX   D,X
  BCF2: 1F 13           TFR    X,U
  BCF4: EC C4           LDD    ,U
  BCF6: 8A 00           ORA    #$00
  BCF8: CA 10           ORB    #$10
  BCFA: ED C4           STD    ,U
  BCFC: E6 9F F3 64     LDB    [$F364]
  BD00: C4 02           ANDB   #$02
  BD02: 5D              TSTB
  BD03: 27 1C           BEQ    $BD21
  BD05: F6 41 57        LDB    $4157
  BD08: 4F              CLRA
  BD09: 17 FE 31        LBSR   $BB3D                ; -> update_diag_leds
  BD0C: F6 41 57        LDB    $4157
  BD0F: 27 06           BEQ    $BD17
  BD11: 5F              CLRB
  BD12: 4F              CLRA
  BD13: ED 61           STD    1,S
  BD15: 20 05           BRA    $BD1C
  BD17: CC 00 01        LDD    #$0001
  BD1A: ED 61           STD    1,S
  BD1C: E6 62           LDB    2,S
  BD1E: F7 41 57        STB    $4157
  BD21: E6 E4           LDB    ,S
  BD23: 4F              CLRA
  BD24: BD 81 26        JSR    $8126                ; -> set_cc_reg
  BD27: 32 63           LEAS   3,S
  BD29: 39              RTS

; -------------------------------------------------------------------------
; cal_run_all_channels @ $BD2A: Run full 4-part internal calibration on both channels (far-call ID 26)
; -------------------------------------------------------------------------
cal_run_all_channels:
  BD2A: 32 7F           LEAS   -1,S
  BD2C: 6F E4           CLR    ,S
  BD2E: 20 48           BRA    $BD78
  BD30: CC 00 07        LDD    #$0007
  BD33: 34 06           PSHS   A,B
  BD35: E6 62           LDB    2,S
  BD37: 4F              CLRA
  BD38: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  BD3B: 32 62           LEAS   2,S
  BD3D: E6 E4           LDB    ,S
  BD3F: 4F              CLRA
  BD40: 8E 42 20        LDX    #$4220
  BD43: E6 8B           LDB    D,X
  BD45: 4F              CLRA
  BD46: 34 06           PSHS   A,B
  BD48: E6 62           LDB    2,S
  BD4A: 4F              CLRA
  BD4B: BD AB 5E        JSR    $AB5E                ; -> set_var_gain_dac
  BD4E: 32 62           LEAS   2,S
  BD50: E6 E4           LDB    ,S
  BD52: 4F              CLRA
  BD53: 8E 42 20        LDX    #$4220
  BD56: E6 8B           LDB    D,X
  BD58: 4F              CLRA
  BD59: 34 06           PSHS   A,B
  BD5B: E6 62           LDB    2,S
  BD5D: 4F              CLRA
  BD5E: BD AB D5        JSR    $ABD5                ; -> set_led_pattern
  BD61: 32 62           LEAS   2,S
  BD63: E6 E4           LDB    ,S
  BD65: 4F              CLRA
  BD66: 8E 42 20        LDX    #$4220
  BD69: E6 8B           LDB    D,X
  BD6B: 4F              CLRA
  BD6C: 34 06           PSHS   A,B
  BD6E: E6 62           LDB    2,S
  BD70: 4F              CLRA
  BD71: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  BD74: 32 62           LEAS   2,S
  BD76: 6C E4           INC    ,S
  BD78: E6 E4           LDB    ,S
  BD7A: C1 01           CMPB   #$01
  BD7C: 23 B2           BLS    $BD30
  BD7E: CC 01 38        LDD    #$0138
  BD81: 17 21 B4        LBSR   $DF38                ; -> b0_sub_DF38
  BD84: E6 9F F3 38     LDB    [$F338]
  BD88: CA 02           ORB    #$02
  BD8A: E7 9F F3 38     STB    [$F338]
  BD8E: 32 61           LEAS   1,S
  BD90: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_BD91 @ $BD91: Bank 0 subroutine @ $BD91
; -------------------------------------------------------------------------
b0_sub_BD91:
  BD91: 34 04           PSHS   B
  BD93: 32 79           LEAS   -7,S
  BD95: 6F E4           CLR    ,S
  BD97: E6 67           LDB    7,S
  BD99: 86 02           LDA    #$02
  BD9B: 3D              MUL
  BD9C: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BD9F: EC 8B           LDD    D,X
  BDA1: 84 00           ANDA   #$00
  BDA3: C4 0F           ANDB   #$0F
  BDA5: 10 83 00 00     CMPD   #$0000
  BDA9: 10 27 00 8D     LBEQ   $BE3A
  BDAD: CC 00 00        LDD    #$0000
  BDB0: CE 00 00        LDU    #$0000
  BDB3: ED 65           STD    5,S
  BDB5: EF 63           STU    3,S
  BDB7: E6 67           LDB    7,S
  BDB9: 86 02           LDA    #$02
  BDBB: 3D              MUL
  BDBC: EC 8B           LDD    D,X
  BDBE: ED 61           STD    1,S
  BDC0: 84 00           ANDA   #$00
  BDC2: C4 01           ANDB   #$01
  BDC4: ED 7E           STD    -2,S
  BDC6: 27 0B           BEQ    $BDD3
  BDC8: CC 00 01        LDD    #$0001
  BDCB: CE 00 00        LDU    #$0000
  BDCE: 30 63           LEAX   3,S
  BDD0: BD F1 96        JSR    $F196                ; -> crt_b0_F196
  BDD3: EC 61           LDD    1,S
  BDD5: 84 00           ANDA   #$00
  BDD7: C4 02           ANDB   #$02
  BDD9: ED 7E           STD    -2,S
  BDDB: 27 0B           BEQ    $BDE8
  BDDD: CC 00 02        LDD    #$0002
  BDE0: CE 00 00        LDU    #$0000
  BDE3: 30 63           LEAX   3,S
  BDE5: BD F1 96        JSR    $F196                ; -> crt_b0_F196
  BDE8: EC 61           LDD    1,S
  BDEA: 84 00           ANDA   #$00
  BDEC: C4 04           ANDB   #$04
  BDEE: ED 7E           STD    -2,S
  BDF0: 27 0B           BEQ    $BDFD
  BDF2: CC 00 04        LDD    #$0004
  BDF5: CE 00 00        LDU    #$0000
  BDF8: 30 63           LEAX   3,S
  BDFA: BD F1 96        JSR    $F196                ; -> crt_b0_F196
  BDFD: EC 61           LDD    1,S
  BDFF: 84 00           ANDA   #$00
  BE01: C4 08           ANDB   #$08
  BE03: ED 7E           STD    -2,S
  BE05: 27 0B           BEQ    $BE12
  BE07: CC 00 08        LDD    #$0008
  BE0A: CE 00 00        LDU    #$0000
  BE0D: 30 63           LEAX   3,S
  BE0F: BD F1 96        JSR    $F196                ; -> crt_b0_F196
  BE12: EC 65           LDD    5,S
  BE14: EE 63           LDU    3,S
  BE16: 34 06           PSHS   A,B
  BE18: 34 40           PSHS   U
  BE1A: E6 6B           LDB    11,S
  BE1C: 4F              CLRA
  BE1D: BD 97 DC        JSR    $97DC                ; -> clear_channel_error
  BE20: 32 64           LEAS   4,S
  BE22: E6 67           LDB    7,S
  BE24: 86 02           LDA    #$02
  BE26: 3D              MUL
  BE27: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BE2A: 30 8B           LEAX   D,X
  BE2C: 1F 13           TFR    X,U
  BE2E: EC C4           LDD    ,U
  BE30: 84 FF           ANDA   #$FF
  BE32: C4 F0           ANDB   #$F0
  BE34: ED C4           STD    ,U
  BE36: C6 01           LDB    #$01
  BE38: E7 E4           STB    ,S
  BE3A: E6 E4           LDB    ,S
  BE3C: 4F              CLRA
  BE3D: 32 68           LEAS   8,S
  BE3F: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_BE40 @ $BE40: Bank 0 subroutine @ $BE40
; -------------------------------------------------------------------------
b0_sub_BE40:
  BE40: 34 04           PSHS   B
  BE42: 32 7F           LEAS   -1,S
  BE44: E6 61           LDB    1,S
  BE46: 86 04           LDA    #$04
  BE48: 3D              MUL
  BE49: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  BE4C: 30 8B           LEAX   D,X
  BE4E: 34 10           PSHS   X
  BE50: E6 63           LDB    3,S
  BE52: 86 04           LDA    #$04
  BE54: 3D              MUL
  BE55: 8E 41 DB        LDX    #$41DB
  BE58: 30 8B           LEAX   D,X
  BE5A: EC 02           LDD    2,X
  BE5C: EE 84           LDU    ,X
  BE5E: 35 10           PULS   X
  BE60: ED 02           STD    2,X
  BE62: EF 84           STU    ,X
  BE64: E6 61           LDB    1,S
  BE66: 86 04           LDA    #$04
  BE68: 3D              MUL
  BE69: 8E 41 5C        LDX    #$415C
  BE6C: 30 8B           LEAX   D,X
  BE6E: 34 10           PSHS   X
  BE70: E6 63           LDB    3,S
  BE72: 86 04           LDA    #$04
  BE74: 3D              MUL
  BE75: 8E 3F C3        LDX    #$3FC3
  BE78: 30 8B           LEAX   D,X
  BE7A: EC 02           LDD    2,X
  BE7C: EE 84           LDU    ,X
  BE7E: 35 10           PULS   X
  BE80: ED 02           STD    2,X
  BE82: EF 84           STU    ,X
  BE84: E6 61           LDB    1,S
  BE86: 86 02           LDA    #$02
  BE88: 3D              MUL
  BE89: 8E 42 06        LDX    #$4206
  BE8C: 30 8B           LEAX   D,X
  BE8E: 34 10           PSHS   X
  BE90: E6 63           LDB    3,S
  BE92: 86 02           LDA    #$02
  BE94: 3D              MUL
  BE95: 8E 41 C8        LDX    #$41C8
  BE98: EC 8B           LDD    D,X
  BE9A: ED F1           STD    [,S++]
  BE9C: E6 61           LDB    1,S
  BE9E: 86 02           LDA    #$02
  BEA0: 3D              MUL
  BEA1: 8E 40 CC        LDX    #$40CC
  BEA4: 30 8B           LEAX   D,X
  BEA6: 34 10           PSHS   X
  BEA8: E6 63           LDB    3,S
  BEAA: 86 02           LDA    #$02
  BEAC: 3D              MUL
  BEAD: 8E 3D 70        LDX    #$3D70
  BEB0: EC 8B           LDD    D,X
  BEB2: ED F1           STD    [,S++]
  BEB4: 6F E4           CLR    ,S
  BEB6: 20 4E           BRA    $BF06
  BEB8: E6 E4           LDB    ,S
  BEBA: 4F              CLRA
  BEBB: 34 06           PSHS   A,B
  BEBD: E6 63           LDB    3,S
  BEBF: 86 06           LDA    #$06
  BEC1: 3D              MUL
  BEC2: C3 42 6D        ADDD   #$426D
  BEC5: E3 E1           ADDD   ,S++
  BEC7: 34 06           PSHS   A,B
  BEC9: E6 62           LDB    2,S
  BECB: 4F              CLRA
  BECC: 34 06           PSHS   A,B
  BECE: E6 65           LDB    5,S
  BED0: 86 06           LDA    #$06
  BED2: 3D              MUL
  BED3: C3 41 F0        ADDD   #$41F0
  BED6: E3 E1           ADDD   ,S++
  BED8: 1F 01           TFR    D,X
  BEDA: E6 84           LDB    ,X
  BEDC: E7 F1           STB    [,S++]
  BEDE: E6 E4           LDB    ,S
  BEE0: 4F              CLRA
  BEE1: 34 06           PSHS   A,B
  BEE3: E6 63           LDB    3,S
  BEE5: 86 06           LDA    #$06
  BEE7: 3D              MUL
  BEE8: C3 41 78        ADDD   #$4178
  BEEB: E3 E1           ADDD   ,S++
  BEED: 34 06           PSHS   A,B
  BEEF: E6 62           LDB    2,S
  BEF1: 4F              CLRA
  BEF2: 34 06           PSHS   A,B
  BEF4: E6 65           LDB    5,S
  BEF6: 86 06           LDA    #$06
  BEF8: 3D              MUL
  BEF9: C3 40 C0        ADDD   #$40C0
  BEFC: E3 E1           ADDD   ,S++
  BEFE: 1F 01           TFR    D,X
  BF00: E6 84           LDB    ,X
  BF02: E7 F1           STB    [,S++]
  BF04: 6C E4           INC    ,S
  BF06: E6 E4           LDB    ,S
  BF08: C1 06           CMPB   #$06
  BF0A: 25 AC           BCS    $BEB8
  BF0C: 32 62           LEAS   2,S
  BF0E: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_BF0F @ $BF0F: Bank 0 subroutine @ $BF0F
; -------------------------------------------------------------------------
b0_sub_BF0F:
  BF0F: 32 7F           LEAS   -1,S
  BF11: 6F E4           CLR    ,S
  BF13: 20 1C           BRA    $BF31
  BF15: E6 E4           LDB    ,S
  BF17: 86 0A           LDA    #$0A
  BF19: 3D              MUL
  BF1A: C3 2A 08        ADDD   #$2A08
  BF1D: 8E 00 01        LDX    #$0001
  BF20: 30 8B           LEAX   D,X
  BF22: E6 84           LDB    ,X
  BF24: 4F              CLRA
  BF25: 34 06           PSHS   A,B
  BF27: E6 62           LDB    2,S
  BF29: 4F              CLRA
  BF2A: BD 98 02        JSR    $9802                ; -> set_channel_error
  BF2D: 32 62           LEAS   2,S
  BF2F: 6C E4           INC    ,S
  BF31: E6 E4           LDB    ,S
  BF33: C1 04           CMPB   #$04
  BF35: 25 DE           BCS    $BF15
  BF37: 32 61           LEAS   1,S
  BF39: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_BF3A @ $BF3A: Bank 0 subroutine @ $BF3A
; -------------------------------------------------------------------------
b0_sub_BF3A:
  BF3A: 32 7F           LEAS   -1,S
  BF3C: 6F E4           CLR    ,S
  BF3E: 20 1E           BRA    $BF5E
  BF40: E6 E4           LDB    ,S
  BF42: 86 0A           LDA    #$0A
  BF44: 3D              MUL
  BF45: C3 2A 08        ADDD   #$2A08
  BF48: 8E 00 02        LDX    #$0002
  BF4B: 30 8B           LEAX   D,X
  BF4D: EC 84           LDD    ,X
  BF4F: BD 81 73        JSR    $8173                ; -> swap_bytes
  BF52: 34 06           PSHS   A,B
  BF54: E6 62           LDB    2,S
  BF56: 4F              CLRA
  BF57: BD 99 0A        JSR    $990A                ; -> poll_supply_voltages
  BF5A: 32 62           LEAS   2,S
  BF5C: 6C E4           INC    ,S
  BF5E: E6 E4           LDB    ,S
  BF60: C1 04           CMPB   #$04
  BF62: 25 DC           BCS    $BF40
  BF64: 32 61           LEAS   1,S
  BF66: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_BF67 @ $BF67: Bank 0 subroutine @ $BF67
; -------------------------------------------------------------------------
b0_sub_BF67:
  BF67: 34 04           PSHS   B
  BF69: FC 3C F0        LDD    $3CF0
  BF6C: 10 83 00 00     CMPD   #$0000
  BF70: 2F 06           BLE    $BF78
  BF72: 83 00 01        SUBD   #$0001
  BF75: FD 3C F0        STD    $3CF0
  BF78: E6 E4           LDB    ,S
  BF7A: 86 02           LDA    #$02
  BF7C: 3D              MUL
  BF7D: 8E 3F 81        LDX    #$3F81
  BF80: 30 8B           LEAX   D,X
  BF82: 1F 13           TFR    X,U
  BF84: EC C4           LDD    ,U
  BF86: 83 00 01        SUBD   #$0001
  BF89: ED C4           STD    ,U
  BF8B: 10 83 00 00     CMPD   #$0000
  BF8F: 2E 23           BGT    $BFB4
  BF91: E6 E4           LDB    ,S
  BF93: 86 02           LDA    #$02
  BF95: 3D              MUL
  BF96: 8E 3F 81        LDX    #$3F81
  BF99: 30 8B           LEAX   D,X
  BF9B: FC F3 0E        LDD    $F30E
  BF9E: ED 84           STD    ,X
  BFA0: E6 E4           LDB    ,S
  BFA2: 86 02           LDA    #$02
  BFA4: 3D              MUL
  BFA5: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BFA8: 30 8B           LEAX   D,X
  BFAA: 1F 13           TFR    X,U
  BFAC: EC C4           LDD    ,U
  BFAE: 8A 00           ORA    #$00
  BFB0: CA 10           ORB    #$10
  BFB2: ED C4           STD    ,U
  BFB4: 32 61           LEAS   1,S
  BFB6: 39              RTS

; -------------------------------------------------------------------------
; cal_dispatch_part @ $BFB7: Dispatch calibration part 1..5 via jump table (far-call ID 25)
; -------------------------------------------------------------------------
cal_dispatch_part:
  BFB7: 34 04           PSHS   B
  BFB9: 32 7F           LEAS   -1,S
  BFBB: E6 61           LDB    1,S
  BFBD: 4F              CLRA
  BFBE: 17 03 AF        LBSR   $C370                ; -> b0_sub_C370
  BFC1: E6 61           LDB    1,S
  BFC3: 4F              CLRA
  BFC4: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  BFC7: E6 8B           LDB    D,X
  BFC9: C1 05           CMPB   #$05
  BFCB: 10 22 03 92     LBHI   $C361
  BFCF: 4F              CLRA
  BFD0: 8E BF D7        LDX    #$BFD7
  BFD3: 58              ASLB
  BFD4: 49              ROLA
  BFD5: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $BFD7 (6 entries) ---
  BFD7: BF E3           FDB    $BFE3                ; case 0 -> $BFE3
  BFD9: C0 1C           FDB    $C01C                ; case 1 -> $C01C
  BFDB: C0 B4           FDB    $C0B4                ; case 2 -> $C0B4
  BFDD: C1 4D           FDB    $C14D                ; case 3 -> $C14D
  BFDF: C1 E5           FDB    $C1E5                ; case 4 -> $C1E5
  BFE1: C2 66           FDB    $C266                ; case 5 -> $C266
  BFE3: E6 61           LDB    1,S
  BFE5: 86 02           LDA    #$02
  BFE7: 3D              MUL
  BFE8: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  BFEB: 30 8B           LEAX   D,X
  BFED: 1F 13           TFR    X,U
  BFEF: EC C4           LDD    ,U
  BFF1: 84 FF           ANDA   #$FF
  BFF3: C4 FE           ANDB   #$FE
  BFF5: ED C4           STD    ,U
  BFF7: E6 61           LDB    1,S
  BFF9: 86 02           LDA    #$02
  BFFB: 3D              MUL
  BFFC: 8E 40 D5        LDX    #$40D5
  BFFF: 30 8B           LEAX   D,X
  C001: 5F              CLRB
  C002: 4F              CLRA
  C003: ED 84           STD    ,X
  C005: E6 61           LDB    1,S
  C007: 4F              CLRA
  C008: 8E 41 D7        LDX    #$41D7
  C00B: 30 8B           LEAX   D,X
  C00D: 6F 84           CLR    ,X
  C00F: E6 61           LDB    1,S
  C011: 4F              CLRA
  C012: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  C015: 30 8B           LEAX   D,X
  C017: 6C 84           INC    ,X
  C019: 16 03 51        LBRA   $C36D
  C01C: E6 61           LDB    1,S
  C01E: 58              ASLB
  C01F: 34 04           PSHS   B
  C021: C6 01           LDB    #$01
  C023: A6 E0           LDA    ,S+
  C025: 27 04           BEQ    $C02B
  C027: 58              ASLB
  C028: 4A              DECA
  C029: 26 FC           BNE    $C027
  C02B: E7 E4           STB    ,S
  C02D: CC 00 05        LDD    #$0005
  C030: 34 06           PSHS   A,B
  C032: E6 63           LDB    3,S
  C034: 4F              CLRA
  C035: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C038: 32 62           LEAS   2,S
  C03A: CC 00 01        LDD    #$0001
  C03D: 34 06           PSHS   A,B
  C03F: 5F              CLRB
  C040: 4F              CLRA
  C041: 34 06           PSHS   A,B
  C043: CC 01 D0        LDD    #$01D0
  C046: 34 06           PSHS   A,B
  C048: E6 66           LDB    6,S
  C04A: 4F              CLRA
  C04B: 34 06           PSHS   A,B
  C04D: E6 69           LDB    9,S
  C04F: 4F              CLRA
  C050: 17 03 9B        LBSR   $C3EE                ; -> cal_part1_comp_ref
  C053: 32 68           LEAS   8,S
  C055: 34 06           PSHS   A,B
  C057: E6 63           LDB    3,S
  C059: 86 02           LDA    #$02
  C05B: 3D              MUL
  C05C: 8E 40 D5        LDX    #$40D5
  C05F: 30 8B           LEAX   D,X
  C061: 1F 13           TFR    X,U
  C063: EC C4           LDD    ,U
  C065: E3 E1           ADDD   ,S++
  C067: ED C4           STD    ,U
  C069: E6 61           LDB    1,S
  C06B: 4F              CLRA
  C06C: 8E 41 D7        LDX    #$41D7
  C06F: 30 8B           LEAX   D,X
  C071: 6C 84           INC    ,X
  C073: E6 84           LDB    ,X
  C075: C1 04           CMPB   #$04
  C077: 10 25 02 F2     LBCS   $C36D
  C07B: E6 61           LDB    1,S
  C07D: 86 02           LDA    #$02
  C07F: 3D              MUL
  C080: 8E 40 D5        LDX    #$40D5
  C083: 30 8B           LEAX   D,X
  C085: 1F 13           TFR    X,U
  C087: EC C4           LDD    ,U
  C089: 44              LSRA
  C08A: 56              RORB
  C08B: 44              LSRA
  C08C: 56              RORB
  C08D: ED C4           STD    ,U
  C08F: E6 61           LDB    1,S
  C091: 86 02           LDA    #$02
  C093: 3D              MUL
  C094: 8E 41 A2        LDX    #$41A2
  C097: 30 8B           LEAX   D,X
  C099: 5F              CLRB
  C09A: 4F              CLRA
  C09B: ED 84           STD    ,X
  C09D: E6 61           LDB    1,S
  C09F: 4F              CLRA
  C0A0: 8E 41 D7        LDX    #$41D7
  C0A3: 30 8B           LEAX   D,X
  C0A5: 6F 84           CLR    ,X
  C0A7: E6 61           LDB    1,S
  C0A9: 4F              CLRA
  C0AA: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  C0AD: 30 8B           LEAX   D,X
  C0AF: 6C 84           INC    ,X
  C0B1: 16 02 B9        LBRA   $C36D
  C0B4: E6 61           LDB    1,S
  C0B6: 58              ASLB
  C0B7: 34 04           PSHS   B
  C0B9: C6 01           LDB    #$01
  C0BB: A6 E0           LDA    ,S+
  C0BD: 27 04           BEQ    $C0C3
  C0BF: 58              ASLB
  C0C0: 4A              DECA
  C0C1: 26 FC           BNE    $C0BF
  C0C3: E7 E4           STB    ,S
  C0C5: CC 00 05        LDD    #$0005
  C0C8: 34 06           PSHS   A,B
  C0CA: E6 63           LDB    3,S
  C0CC: 4F              CLRA
  C0CD: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C0D0: 32 62           LEAS   2,S
  C0D2: CC FF FF        LDD    #$FFFF
  C0D5: 34 06           PSHS   A,B
  C0D7: E6 62           LDB    2,S
  C0D9: 4F              CLRA
  C0DA: 34 06           PSHS   A,B
  C0DC: CC 01 50        LDD    #$0150
  C0DF: 34 06           PSHS   A,B
  C0E1: E6 66           LDB    6,S
  C0E3: 4F              CLRA
  C0E4: 34 06           PSHS   A,B
  C0E6: E6 69           LDB    9,S
  C0E8: 4F              CLRA
  C0E9: 17 03 02        LBSR   $C3EE                ; -> cal_part1_comp_ref
  C0EC: 32 68           LEAS   8,S
  C0EE: 34 06           PSHS   A,B
  C0F0: E6 63           LDB    3,S
  C0F2: 86 02           LDA    #$02
  C0F4: 3D              MUL
  C0F5: 8E 41 A2        LDX    #$41A2
  C0F8: 30 8B           LEAX   D,X
  C0FA: 1F 13           TFR    X,U
  C0FC: EC C4           LDD    ,U
  C0FE: E3 E1           ADDD   ,S++
  C100: ED C4           STD    ,U
  C102: E6 61           LDB    1,S
  C104: 4F              CLRA
  C105: 8E 41 D7        LDX    #$41D7
  C108: 30 8B           LEAX   D,X
  C10A: 6C 84           INC    ,X
  C10C: E6 84           LDB    ,X
  C10E: C1 04           CMPB   #$04
  C110: 10 25 02 59     LBCS   $C36D
  C114: E6 61           LDB    1,S
  C116: 86 02           LDA    #$02
  C118: 3D              MUL
  C119: 8E 41 A2        LDX    #$41A2
  C11C: 30 8B           LEAX   D,X
  C11E: 1F 13           TFR    X,U
  C120: EC C4           LDD    ,U
  C122: 44              LSRA
  C123: 56              RORB
  C124: 44              LSRA
  C125: 56              RORB
  C126: ED C4           STD    ,U
  C128: E6 61           LDB    1,S
  C12A: 86 02           LDA    #$02
  C12C: 3D              MUL
  C12D: 8E 40 D0        LDX    #$40D0
  C130: 30 8B           LEAX   D,X
  C132: 5F              CLRB
  C133: 4F              CLRA
  C134: ED 84           STD    ,X
  C136: E6 61           LDB    1,S
  C138: 4F              CLRA
  C139: 8E 41 D7        LDX    #$41D7
  C13C: 30 8B           LEAX   D,X
  C13E: 6F 84           CLR    ,X
  C140: E6 61           LDB    1,S
  C142: 4F              CLRA
  C143: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  C146: 30 8B           LEAX   D,X
  C148: 6C 84           INC    ,X
  C14A: 16 02 20        LBRA   $C36D
  C14D: E6 61           LDB    1,S
  C14F: 58              ASLB
  C150: 34 04           PSHS   B
  C152: C6 01           LDB    #$01
  C154: A6 E0           LDA    ,S+
  C156: 27 04           BEQ    $C15C
  C158: 58              ASLB
  C159: 4A              DECA
  C15A: 26 FC           BNE    $C158
  C15C: E7 E4           STB    ,S
  C15E: CC 00 04        LDD    #$0004
  C161: 34 06           PSHS   A,B
  C163: E6 63           LDB    3,S
  C165: 4F              CLRA
  C166: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C169: 32 62           LEAS   2,S
  C16B: CC 00 01        LDD    #$0001
  C16E: 34 06           PSHS   A,B
  C170: 5F              CLRB
  C171: 4F              CLRA
  C172: 34 06           PSHS   A,B
  C174: CC 3E B0        LDD    #$3EB0
  C177: 34 06           PSHS   A,B
  C179: E6 66           LDB    6,S
  C17B: 4F              CLRA
  C17C: 34 06           PSHS   A,B
  C17E: E6 69           LDB    9,S
  C180: 4F              CLRA
  C181: 17 02 6A        LBSR   $C3EE                ; -> cal_part1_comp_ref
  C184: 32 68           LEAS   8,S
  C186: 34 06           PSHS   A,B
  C188: E6 63           LDB    3,S
  C18A: 86 02           LDA    #$02
  C18C: 3D              MUL
  C18D: 8E 40 D0        LDX    #$40D0
  C190: 30 8B           LEAX   D,X
  C192: 1F 13           TFR    X,U
  C194: EC C4           LDD    ,U
  C196: E3 E1           ADDD   ,S++
  C198: ED C4           STD    ,U
  C19A: E6 61           LDB    1,S
  C19C: 4F              CLRA
  C19D: 8E 41 D7        LDX    #$41D7
  C1A0: 30 8B           LEAX   D,X
  C1A2: 6C 84           INC    ,X
  C1A4: E6 84           LDB    ,X
  C1A6: C1 04           CMPB   #$04
  C1A8: 10 25 01 C1     LBCS   $C36D
  C1AC: E6 61           LDB    1,S
  C1AE: 86 02           LDA    #$02
  C1B0: 3D              MUL
  C1B1: 8E 40 D0        LDX    #$40D0
  C1B4: 30 8B           LEAX   D,X
  C1B6: 1F 13           TFR    X,U
  C1B8: EC C4           LDD    ,U
  C1BA: 44              LSRA
  C1BB: 56              RORB
  C1BC: 44              LSRA
  C1BD: 56              RORB
  C1BE: ED C4           STD    ,U
  C1C0: E6 61           LDB    1,S
  C1C2: 86 02           LDA    #$02
  C1C4: 3D              MUL
  C1C5: 8E 41 9C        LDX    #$419C
  C1C8: 30 8B           LEAX   D,X
  C1CA: 5F              CLRB
  C1CB: 4F              CLRA
  C1CC: ED 84           STD    ,X
  C1CE: E6 61           LDB    1,S
  C1D0: 4F              CLRA
  C1D1: 8E 41 D7        LDX    #$41D7
  C1D4: 30 8B           LEAX   D,X
  C1D6: 6F 84           CLR    ,X
  C1D8: E6 61           LDB    1,S
  C1DA: 4F              CLRA
  C1DB: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  C1DE: 30 8B           LEAX   D,X
  C1E0: 6C 84           INC    ,X
  C1E2: 16 01 88        LBRA   $C36D
  C1E5: E6 61           LDB    1,S
  C1E7: 58              ASLB
  C1E8: 34 04           PSHS   B
  C1EA: C6 01           LDB    #$01
  C1EC: A6 E0           LDA    ,S+
  C1EE: 27 04           BEQ    $C1F4
  C1F0: 58              ASLB
  C1F1: 4A              DECA
  C1F2: 26 FC           BNE    $C1F0
  C1F4: E7 E4           STB    ,S
  C1F6: CC 00 04        LDD    #$0004
  C1F9: 34 06           PSHS   A,B
  C1FB: E6 63           LDB    3,S
  C1FD: 4F              CLRA
  C1FE: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C201: 32 62           LEAS   2,S
  C203: CC FF FF        LDD    #$FFFF
  C206: 34 06           PSHS   A,B
  C208: E6 62           LDB    2,S
  C20A: 4F              CLRA
  C20B: 34 06           PSHS   A,B
  C20D: CC 3E 30        LDD    #$3E30
  C210: 34 06           PSHS   A,B
  C212: E6 66           LDB    6,S
  C214: 4F              CLRA
  C215: 34 06           PSHS   A,B
  C217: E6 69           LDB    9,S
  C219: 4F              CLRA
  C21A: 17 01 D1        LBSR   $C3EE                ; -> cal_part1_comp_ref
  C21D: 32 68           LEAS   8,S
  C21F: 34 06           PSHS   A,B
  C221: E6 63           LDB    3,S
  C223: 86 02           LDA    #$02
  C225: 3D              MUL
  C226: 8E 41 9C        LDX    #$419C
  C229: 30 8B           LEAX   D,X
  C22B: 1F 13           TFR    X,U
  C22D: EC C4           LDD    ,U
  C22F: E3 E1           ADDD   ,S++
  C231: ED C4           STD    ,U
  C233: E6 61           LDB    1,S
  C235: 4F              CLRA
  C236: 8E 41 D7        LDX    #$41D7
  C239: 30 8B           LEAX   D,X
  C23B: 6C 84           INC    ,X
  C23D: E6 84           LDB    ,X
  C23F: C1 04           CMPB   #$04
  C241: 10 25 01 28     LBCS   $C36D
  C245: E6 61           LDB    1,S
  C247: 86 02           LDA    #$02
  C249: 3D              MUL
  C24A: 8E 41 9C        LDX    #$419C
  C24D: 30 8B           LEAX   D,X
  C24F: 1F 13           TFR    X,U
  C251: EC C4           LDD    ,U
  C253: 44              LSRA
  C254: 56              RORB
  C255: 44              LSRA
  C256: 56              RORB
  C257: ED C4           STD    ,U
  C259: E6 61           LDB    1,S
  C25B: 4F              CLRA
  C25C: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  C25F: 30 8B           LEAX   D,X
  C261: 6C 84           INC    ,X
  C263: 16 01 07        LBRA   $C36D
  C266: E6 61           LDB    1,S
  C268: 86 02           LDA    #$02
  C26A: 3D              MUL
  C26B: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  C26E: EC 8B           LDD    D,X
  C270: 84 00           ANDA   #$00
  C272: C4 01           ANDB   #$01
  C274: 10 83 00 00     CMPD   #$0000
  C278: 10 26 00 D9     LBNE   $C355
  C27C: E6 61           LDB    1,S
  C27E: 86 08           LDA    #$08
  C280: 3D              MUL
  C281: 8E 3C E0        LDX    #$3CE0               ; BANK_STACK_TOP
  C284: 30 8B           LEAX   D,X
  C286: 34 10           PSHS   X
  C288: E6 63           LDB    3,S
  C28A: 86 02           LDA    #$02
  C28C: 3D              MUL
  C28D: 8E 41 A2        LDX    #$41A2
  C290: 30 8B           LEAX   D,X
  C292: 34 10           PSHS   X
  C294: E6 65           LDB    5,S
  C296: 86 02           LDA    #$02
  C298: 3D              MUL
  C299: 8E 41 9C        LDX    #$419C
  C29C: EC 8B           LDD    D,X
  C29E: A3 F1           SUBD   [,S++]
  C2A0: BD EE AB        JSR    $EEAB                ; -> crt_b0_EEAB
  C2A3: BD EA C2        JSR    $EAC2                ; -> crt_b0_EAC2
  C2A6: 46 7A 00 00     FCB    $46,$7A,$00,$00      ; inline literal: float=16000 (0x467A0000)
  C2AA: 35 10           PULS   X
  C2AC: ED 02           STD    2,X
  C2AE: EF 84           STU    ,X
  C2B0: E6 61           LDB    1,S
  C2B2: 86 04           LDA    #$04
  C2B4: 3D              MUL
  C2B5: 8E 42 14        LDX    #$4214
  C2B8: 30 8B           LEAX   D,X
  C2BA: 34 10           PSHS   X
  C2BC: E6 63           LDB    3,S
  C2BE: 86 02           LDA    #$02
  C2C0: 3D              MUL
  C2C1: 8E 41 A2        LDX    #$41A2
  C2C4: 30 8B           LEAX   D,X
  C2C6: 34 10           PSHS   X
  C2C8: E6 65           LDB    5,S
  C2CA: 86 08           LDA    #$08
  C2CC: 3D              MUL
  C2CD: 8E 3C E0        LDX    #$3CE0               ; BANK_STACK_TOP
  C2D0: 30 8B           LEAX   D,X
  C2D2: EC 02           LDD    2,X
  C2D4: EE 84           LDU    ,X
  C2D6: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C2D9: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  C2DD: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C2E0: E3 F1           ADDD   [,S++]
  C2E2: ED F1           STD    [,S++]
  C2E4: E6 61           LDB    1,S
  C2E6: 86 08           LDA    #$08
  C2E8: 3D              MUL
  C2E9: C3 3C E0        ADDD   #$3CE0               ; BANK_STACK_TOP
  C2EC: 8E 00 04        LDX    #$0004
  C2EF: 30 8B           LEAX   D,X
  C2F1: 34 10           PSHS   X
  C2F3: E6 63           LDB    3,S
  C2F5: 86 02           LDA    #$02
  C2F7: 3D              MUL
  C2F8: 8E 40 D5        LDX    #$40D5
  C2FB: 30 8B           LEAX   D,X
  C2FD: 34 10           PSHS   X
  C2FF: E6 65           LDB    5,S
  C301: 86 02           LDA    #$02
  C303: 3D              MUL
  C304: 8E 40 D0        LDX    #$40D0
  C307: EC 8B           LDD    D,X
  C309: A3 F1           SUBD   [,S++]
  C30B: BD EE AB        JSR    $EEAB                ; -> crt_b0_EEAB
  C30E: BD EA C2        JSR    $EAC2                ; -> crt_b0_EAC2
  C311: 46 7A 00 00     FCB    $46,$7A,$00,$00      ; inline literal: float=16000 (0x467A0000)
  C315: 35 10           PULS   X
  C317: ED 02           STD    2,X
  C319: EF 84           STU    ,X
  C31B: E6 61           LDB    1,S
  C31D: 86 04           LDA    #$04
  C31F: 3D              MUL
  C320: C3 42 14        ADDD   #$4214
  C323: 8E 00 02        LDX    #$0002
  C326: 30 8B           LEAX   D,X
  C328: 34 10           PSHS   X
  C32A: E6 63           LDB    3,S
  C32C: 86 02           LDA    #$02
  C32E: 3D              MUL
  C32F: 8E 40 D5        LDX    #$40D5
  C332: 30 8B           LEAX   D,X
  C334: 34 10           PSHS   X
  C336: E6 65           LDB    5,S
  C338: 86 08           LDA    #$08
  C33A: 3D              MUL
  C33B: C3 3C E0        ADDD   #$3CE0               ; BANK_STACK_TOP
  C33E: 8E 00 04        LDX    #$0004
  C341: 30 8B           LEAX   D,X
  C343: EC 02           LDD    2,X
  C345: EE 84           LDU    ,X
  C347: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C34A: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  C34E: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C351: E3 F1           ADDD   [,S++]
  C353: ED F1           STD    [,S++]
  C355: E6 61           LDB    1,S
  C357: 4F              CLRA
  C358: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  C35B: 30 8B           LEAX   D,X
  C35D: 6F 84           CLR    ,X
  C35F: 20 0C           BRA    $C36D
  C361: E6 61           LDB    1,S
  C363: 4F              CLRA
  C364: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  C367: 30 8B           LEAX   D,X
  C369: 6F 84           CLR    ,X
  C36B: 20 00           BRA    $C36D
  C36D: 32 62           LEAS   2,S
  C36F: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_C370 @ $C370: Bank 0 subroutine @ $C370
; -------------------------------------------------------------------------
b0_sub_C370:
  C370: 34 04           PSHS   B
  C372: 32 7F           LEAS   -1,S
  C374: E6 61           LDB    1,S
  C376: C1 00           CMPB   #$00
  C378: 27 06           BEQ    $C380
  C37A: C1 01           CMPB   #$01
  C37C: 27 21           BEQ    $C39F
  C37E: 20 39           BRA    $C3B9
  C380: C6 01           LDB    #$01
  C382: E7 E4           STB    ,S
  C384: 5F              CLRB
  C385: 4F              CLRA
  C386: 34 06           PSHS   A,B
  C388: CC 00 01        LDD    #$0001
  C38B: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  C38E: 32 62           LEAS   2,S
  C390: CC 00 01        LDD    #$0001
  C393: 34 06           PSHS   A,B
  C395: CC 00 02        LDD    #$0002
  C398: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  C39B: 32 62           LEAS   2,S
  C39D: 20 1D           BRA    $C3BC
  C39F: 6F E4           CLR    ,S
  C3A1: 5F              CLRB
  C3A2: 4F              CLRA
  C3A3: 34 06           PSHS   A,B
  C3A5: CC 00 02        LDD    #$0002
  C3A8: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  C3AB: 32 62           LEAS   2,S
  C3AD: CC 00 01        LDD    #$0001
  C3B0: 34 06           PSHS   A,B
  C3B2: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  C3B5: 32 62           LEAS   2,S
  C3B7: 20 03           BRA    $C3BC
  C3B9: 32 62           LEAS   2,S
  C3BB: 39              RTS
  C3BC: E6 9F F3 38     LDB    [$F338]
  C3C0: C4 FD           ANDB   #$FD
  C3C2: E7 9F F3 38     STB    [$F338]
  C3C6: 5F              CLRB
  C3C7: 4F              CLRA
  C3C8: 34 06           PSHS   A,B
  C3CA: CC 00 08        LDD    #$0008
  C3CD: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  C3D0: 32 62           LEAS   2,S
  C3D2: 5F              CLRB
  C3D3: 4F              CLRA
  C3D4: 34 06           PSHS   A,B
  C3D6: CC 00 04        LDD    #$0004
  C3D9: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  C3DC: 32 62           LEAS   2,S
  C3DE: CC 00 07        LDD    #$0007
  C3E1: 34 06           PSHS   A,B
  C3E3: E6 62           LDB    2,S
  C3E5: 4F              CLRA
  C3E6: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C3E9: 32 62           LEAS   2,S
  C3EB: 32 62           LEAS   2,S
  C3ED: 39              RTS

; -------------------------------------------------------------------------
; cal_part1_comp_ref @ $C3EE: Calibration Part 1: Comparator Reference intercept & slope (POS/NEG)
; -------------------------------------------------------------------------
cal_part1_comp_ref:
  C3EE: 34 04           PSHS   B
  C3F0: 32 77           LEAS   -9,S
  C3F2: EC 6E           LDD    14,S
  C3F4: C3 FF 00        ADDD   #$FF00
  C3F7: ED 66           STD    6,S
  C3F9: EC 6E           LDD    14,S
  C3FB: C3 01 00        ADDD   #$0100
  C3FE: ED 64           STD    4,S
  C400: EC E8 12        LDD    18,S
  C403: 58              ASLB
  C404: 49              ROLA
  C405: 58              ASLB
  C406: 49              ROLA
  C407: 58              ASLB
  C408: 49              ROLA
  C409: ED 62           STD    2,S
  C40B: EC 6E           LDD    14,S
  C40D: ED E4           STD    ,S
  C40F: EC E4           LDD    ,S
  C411: 34 06           PSHS   A,B
  C413: E6 6B           LDB    11,S
  C415: 4F              CLRA
  C416: BD AC AD        JSR    $ACAD                ; -> write_sig_offset_dac
  C419: 32 62           LEAS   2,S
  C41B: CC 00 04        LDD    #$0004
  C41E: BD 83 E4        JSR    $83E4                ; -> get_ch_acq_flag
  C421: E6 6D           LDB    13,S
  C423: 4F              CLRA
  C424: 34 06           PSHS   A,B
  C426: BD AB 58        JSR    $AB58                ; -> read_acq_status
  C429: A4 E0           ANDA   ,S+
  C42B: E4 E0           ANDB   ,S+
  C42D: E7 68           STB    8,S
  C42F: E1 E8 11        CMPB   17,S
  C432: 26 02           BNE    $C436
  C434: 20 44           BRA    $C47A
  C436: EC E4           LDD    ,S
  C438: E3 62           ADDD   2,S
  C43A: ED E4           STD    ,S
  C43C: EC E4           LDD    ,S
  C43E: 10 A3 64        CMPD   4,S
  C441: 2C 07           BGE    $C44A
  C443: EC 66           LDD    6,S
  C445: 10 A3 E4        CMPD   ,S
  C448: 2D C5           BLT    $C40F
  C44A: E6 69           LDB    9,S
  C44C: 86 02           LDA    #$02
  C44E: 3D              MUL
  C44F: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  C452: 30 8B           LEAX   D,X
  C454: 1F 13           TFR    X,U
  C456: EC C4           LDD    ,U
  C458: 8A 00           ORA    #$00
  C45A: CA 01           ORB    #$01
  C45C: ED C4           STD    ,U
  C45E: 5F              CLRB
  C45F: 4F              CLRA
  C460: FD 42 2E        STD    $422E
  C463: E6 69           LDB    9,S
  C465: 4F              CLRA
  C466: FD 3C 7E        STD    $3C7E
  C469: EC 6E           LDD    14,S
  C46B: FD 41 A0        STD    $41A0
  C46E: EC E4           LDD    ,S
  C470: FD 41 D9        STD    $41D9
  C473: 5F              CLRB
  C474: 4F              CLRA
  C475: 32 6A           LEAS   10,S
  C477: 39              RTS
  C478: 20 95           BRA    $C40F
  C47A: EC E8 12        LDD    18,S
  C47D: 58              ASLB
  C47E: 49              ROLA
  C47F: 58              ASLB
  C480: 49              ROLA
  C481: 58              ASLB
  C482: 49              ROLA
  C483: 58              ASLB
  C484: 49              ROLA
  C485: 58              ASLB
  C486: 49              ROLA
  C487: 40              NEGA
  C488: 50              NEGB
  C489: 82 00           SBCA   #$00
  C48B: ED 62           STD    2,S
  C48D: EC E4           LDD    ,S
  C48F: 34 06           PSHS   A,B
  C491: E6 6B           LDB    11,S
  C493: 4F              CLRA
  C494: BD AC AD        JSR    $ACAD                ; -> write_sig_offset_dac
  C497: 32 62           LEAS   2,S
  C499: CC 00 04        LDD    #$0004
  C49C: BD 83 E4        JSR    $83E4                ; -> get_ch_acq_flag
  C49F: E6 6D           LDB    13,S
  C4A1: 4F              CLRA
  C4A2: 34 06           PSHS   A,B
  C4A4: BD AB 58        JSR    $AB58                ; -> read_acq_status
  C4A7: A4 E0           ANDA   ,S+
  C4A9: E4 E0           ANDB   ,S+
  C4AB: E7 68           STB    8,S
  C4AD: E1 E8 11        CMPB   17,S
  C4B0: 27 02           BEQ    $C4B4
  C4B2: 20 54           BRA    $C508
  C4B4: EC 62           LDD    2,S
  C4B6: BD E8 04        JSR    $E804                ; -> b0_sub_E804
  C4B9: 10 83 00 04     CMPD   #$0004
  C4BD: 2F 04           BLE    $C4C3
  C4BF: 67 62           ASR    2,S
  C4C1: 66 63           ROR    3,S
  C4C3: EC E4           LDD    ,S
  C4C5: E3 62           ADDD   2,S
  C4C7: ED E4           STD    ,S
  C4C9: EC E4           LDD    ,S
  C4CB: 10 A3 64        CMPD   4,S
  C4CE: 2C 07           BGE    $C4D7
  C4D0: EC 66           LDD    6,S
  C4D2: 10 A3 E4        CMPD   ,S
  C4D5: 2D B6           BLT    $C48D
  C4D7: E6 69           LDB    9,S
  C4D9: 86 02           LDA    #$02
  C4DB: 3D              MUL
  C4DC: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  C4DF: 30 8B           LEAX   D,X
  C4E1: 1F 13           TFR    X,U
  C4E3: EC C4           LDD    ,U
  C4E5: 8A 00           ORA    #$00
  C4E7: CA 01           ORB    #$01
  C4E9: ED C4           STD    ,U
  C4EB: CC 00 01        LDD    #$0001
  C4EE: FD 42 2E        STD    $422E
  C4F1: E6 69           LDB    9,S
  C4F3: 4F              CLRA
  C4F4: FD 3C 7E        STD    $3C7E
  C4F7: EC 6E           LDD    14,S
  C4F9: FD 41 A0        STD    $41A0
  C4FC: EC E4           LDD    ,S
  C4FE: FD 41 D9        STD    $41D9
  C501: 5F              CLRB
  C502: 4F              CLRA
  C503: 32 6A           LEAS   10,S
  C505: 39              RTS
  C506: 20 85           BRA    $C48D
  C508: EC E8 12        LDD    18,S
  C50B: ED 62           STD    2,S
  C50D: EC E4           LDD    ,S
  C50F: 34 06           PSHS   A,B
  C511: E6 6B           LDB    11,S
  C513: 4F              CLRA
  C514: BD AC AD        JSR    $ACAD                ; -> write_sig_offset_dac
  C517: 32 62           LEAS   2,S
  C519: CC 00 04        LDD    #$0004
  C51C: BD 83 E4        JSR    $83E4                ; -> get_ch_acq_flag
  C51F: E6 6D           LDB    13,S
  C521: 4F              CLRA
  C522: 34 06           PSHS   A,B
  C524: BD AB 58        JSR    $AB58                ; -> read_acq_status
  C527: A4 E0           ANDA   ,S+
  C529: E4 E0           ANDB   ,S+
  C52B: E7 68           STB    8,S
  C52D: E1 E8 11        CMPB   17,S
  C530: 26 02           BNE    $C534
  C532: 20 45           BRA    $C579
  C534: EC E4           LDD    ,S
  C536: E3 62           ADDD   2,S
  C538: ED E4           STD    ,S
  C53A: EC E4           LDD    ,S
  C53C: 10 A3 64        CMPD   4,S
  C53F: 2C 07           BGE    $C548
  C541: EC 66           LDD    6,S
  C543: 10 A3 E4        CMPD   ,S
  C546: 2D C5           BLT    $C50D
  C548: E6 69           LDB    9,S
  C54A: 86 02           LDA    #$02
  C54C: 3D              MUL
  C54D: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  C550: 30 8B           LEAX   D,X
  C552: 1F 13           TFR    X,U
  C554: EC C4           LDD    ,U
  C556: 8A 00           ORA    #$00
  C558: CA 01           ORB    #$01
  C55A: ED C4           STD    ,U
  C55C: CC 00 02        LDD    #$0002
  C55F: FD 42 2E        STD    $422E
  C562: E6 69           LDB    9,S
  C564: 4F              CLRA
  C565: FD 3C 7E        STD    $3C7E
  C568: EC 6E           LDD    14,S
  C56A: FD 41 A0        STD    $41A0
  C56D: EC E4           LDD    ,S
  C56F: FD 41 D9        STD    $41D9
  C572: 5F              CLRB
  C573: 4F              CLRA
  C574: 32 6A           LEAS   10,S
  C576: 39              RTS
  C577: 20 94           BRA    $C50D
  C579: EC E4           LDD    ,S
  C57B: 32 6A           LEAS   10,S
  C57D: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_C57E @ $C57E: Bank 0 subroutine @ $C57E
; -------------------------------------------------------------------------
b0_sub_C57E:
  C57E: 34 04           PSHS   B
  C580: E6 E4           LDB    ,S
  C582: 4F              CLRA
  C583: 17 04 8D        LBSR   $CA13                ; -> b0_sub_CA13
  C586: E6 E4           LDB    ,S
  C588: 4F              CLRA
  C589: 8E 42 0A        LDX    #$420A
  C58C: E6 8B           LDB    D,X
  C58E: C1 09           CMPB   #$09
  C590: 10 22 04 70     LBHI   $CA04
  C594: 4F              CLRA
  C595: 8E C5 9C        LDX    #$C59C
  C598: 58              ASLB
  C599: 49              ROLA
  C59A: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $C59C (10 entries) ---
  C59C: C5 B0           FDB    $C5B0                ; case 0 -> $C5B0
  C59E: C6 38           FDB    $C638                ; case 1 -> $C638
  C5A0: C6 8C           FDB    $C68C                ; case 2 -> $C68C
  C5A2: C7 00           FDB    $C700                ; case 3 -> $C700
  C5A4: C7 54           FDB    $C754                ; case 4 -> $C754
  C5A6: C7 EA           FDB    $C7EA                ; case 5 -> $C7EA
  C5A8: C8 5E           FDB    $C85E                ; case 6 -> $C85E
  C5AA: C8 B3           FDB    $C8B3                ; case 7 -> $C8B3
  C5AC: C9 27           FDB    $C927                ; case 8 -> $C927
  C5AE: C9 7C           FDB    $C97C                ; case 9 -> $C97C
  C5B0: E6 E4           LDB    ,S
  C5B2: 86 02           LDA    #$02
  C5B4: 3D              MUL
  C5B5: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  C5B8: 30 8B           LEAX   D,X
  C5BA: 1F 13           TFR    X,U
  C5BC: EC C4           LDD    ,U
  C5BE: 84 FF           ANDA   #$FF
  C5C0: C4 FD           ANDB   #$FD
  C5C2: ED C4           STD    ,U
  C5C4: E6 E4           LDB    ,S
  C5C6: 86 02           LDA    #$02
  C5C8: 3D              MUL
  C5C9: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C5CC: 30 8B           LEAX   D,X
  C5CE: 34 10           PSHS   X
  C5D0: E6 62           LDB    2,S
  C5D2: 86 02           LDA    #$02
  C5D4: 3D              MUL
  C5D5: 8E 42 06        LDX    #$4206
  C5D8: 30 8B           LEAX   D,X
  C5DA: 34 10           PSHS   X
  C5DC: E6 64           LDB    4,S
  C5DE: 86 04           LDA    #$04
  C5E0: 3D              MUL
  C5E1: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  C5E4: 30 8B           LEAX   D,X
  C5E6: EC 02           LDD    2,X
  C5E8: EE 84           LDU    ,X
  C5EA: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C5ED: C5 FA 00 00     FCB    $C5,$FA,$00,$00      ; inline literal: float=-8000 (0xC5FA0000)
  C5F1: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C5F4: E3 F1           ADDD   [,S++]
  C5F6: C3 00 10        ADDD   #$0010
  C5F9: ED F1           STD    [,S++]
  C5FB: E6 E4           LDB    ,S
  C5FD: 86 02           LDA    #$02
  C5FF: 3D              MUL
  C600: 8E 41 94        LDX    #$4194
  C603: 30 8B           LEAX   D,X
  C605: 5F              CLRB
  C606: 4F              CLRA
  C607: ED 84           STD    ,X
  C609: E6 E4           LDB    ,S
  C60B: 86 04           LDA    #$04
  C60D: 3D              MUL
  C60E: 8E 41 E3        LDX    #$41E3
  C611: 30 8B           LEAX   D,X
  C613: CC 00 00        LDD    #$0000
  C616: CE 00 00        LDU    #$0000
  C619: ED 02           STD    2,X
  C61B: EF 84           STU    ,X
  C61D: E6 E4           LDB    ,S
  C61F: 86 02           LDA    #$02
  C621: 3D              MUL
  C622: 8E 41 6C        LDX    #$416C
  C625: 30 8B           LEAX   D,X
  C627: 5F              CLRB
  C628: 4F              CLRA
  C629: ED 84           STD    ,X
  C62B: E6 E4           LDB    ,S
  C62D: 4F              CLRA
  C62E: 8E 42 0A        LDX    #$420A
  C631: 30 8B           LEAX   D,X
  C633: 6C 84           INC    ,X
  C635: 16 03 D8        LBRA   $CA10
  C638: C6 40           LDB    #$40
  C63A: A6 E4           LDA    ,S
  C63C: 27 04           BEQ    $C642
  C63E: 58              ASLB
  C63F: 4A              DECA
  C640: 26 FC           BNE    $C63E
  C642: 34 04           PSHS   B
  C644: E6 9F F3 3E     LDB    [$F33E]
  C648: EA E0           ORB    ,S+
  C64A: E7 9F F3 3E     STB    [$F33E]
  C64E: CC 00 04        LDD    #$0004
  C651: 34 06           PSHS   A,B
  C653: E6 62           LDB    2,S
  C655: 4F              CLRA
  C656: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C659: 32 62           LEAS   2,S
  C65B: E6 E4           LDB    ,S
  C65D: 4F              CLRA
  C65E: 17 04 10        LBSR   $CA71                ; -> cal_part2_sig_offset
  C661: C1 01           CMPB   #$01
  C663: 10 26 03 A9     LBNE   $CA10
  C667: E6 E4           LDB    ,S
  C669: 86 02           LDA    #$02
  C66B: 3D              MUL
  C66C: 8E 41 64        LDX    #$4164
  C66F: 30 8B           LEAX   D,X
  C671: 34 10           PSHS   X
  C673: E6 62           LDB    2,S
  C675: 86 02           LDA    #$02
  C677: 3D              MUL
  C678: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C67B: EC 8B           LDD    D,X
  C67D: ED F1           STD    [,S++]
  C67F: E6 E4           LDB    ,S
  C681: 4F              CLRA
  C682: 8E 42 0A        LDX    #$420A
  C685: 30 8B           LEAX   D,X
  C687: 6C 84           INC    ,X
  C689: 16 03 84        LBRA   $CA10
  C68C: E6 E4           LDB    ,S
  C68E: 86 02           LDA    #$02
  C690: 3D              MUL
  C691: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C694: 30 8B           LEAX   D,X
  C696: 34 10           PSHS   X
  C698: E6 62           LDB    2,S
  C69A: 86 02           LDA    #$02
  C69C: 3D              MUL
  C69D: 8E 42 06        LDX    #$4206
  C6A0: 30 8B           LEAX   D,X
  C6A2: 34 10           PSHS   X
  C6A4: E6 64           LDB    4,S
  C6A6: 86 04           LDA    #$04
  C6A8: 3D              MUL
  C6A9: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  C6AC: 30 8B           LEAX   D,X
  C6AE: EC 02           LDD    2,X
  C6B0: EE 84           LDU    ,X
  C6B2: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C6B5: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  C6B9: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C6BC: E3 F1           ADDD   [,S++]
  C6BE: C3 FF F0        ADDD   #$FFF0
  C6C1: ED F1           STD    [,S++]
  C6C3: E6 E4           LDB    ,S
  C6C5: 86 02           LDA    #$02
  C6C7: 3D              MUL
  C6C8: 8E 41 94        LDX    #$4194
  C6CB: 30 8B           LEAX   D,X
  C6CD: 5F              CLRB
  C6CE: 4F              CLRA
  C6CF: ED 84           STD    ,X
  C6D1: E6 E4           LDB    ,S
  C6D3: 86 04           LDA    #$04
  C6D5: 3D              MUL
  C6D6: 8E 41 E3        LDX    #$41E3
  C6D9: 30 8B           LEAX   D,X
  C6DB: CC 00 00        LDD    #$0000
  C6DE: CE 00 00        LDU    #$0000
  C6E1: ED 02           STD    2,X
  C6E3: EF 84           STU    ,X
  C6E5: E6 E4           LDB    ,S
  C6E7: 86 02           LDA    #$02
  C6E9: 3D              MUL
  C6EA: 8E 41 6C        LDX    #$416C
  C6ED: 30 8B           LEAX   D,X
  C6EF: 5F              CLRB
  C6F0: 4F              CLRA
  C6F1: ED 84           STD    ,X
  C6F3: E6 E4           LDB    ,S
  C6F5: 4F              CLRA
  C6F6: 8E 42 0A        LDX    #$420A
  C6F9: 30 8B           LEAX   D,X
  C6FB: 6C 84           INC    ,X
  C6FD: 16 03 10        LBRA   $CA10
  C700: C6 40           LDB    #$40
  C702: A6 E4           LDA    ,S
  C704: 27 04           BEQ    $C70A
  C706: 58              ASLB
  C707: 4A              DECA
  C708: 26 FC           BNE    $C706
  C70A: 34 04           PSHS   B
  C70C: E6 9F F3 3E     LDB    [$F33E]
  C710: EA E0           ORB    ,S+
  C712: E7 9F F3 3E     STB    [$F33E]
  C716: CC 00 05        LDD    #$0005
  C719: 34 06           PSHS   A,B
  C71B: E6 62           LDB    2,S
  C71D: 4F              CLRA
  C71E: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C721: 32 62           LEAS   2,S
  C723: E6 E4           LDB    ,S
  C725: 4F              CLRA
  C726: 17 03 48        LBSR   $CA71                ; -> cal_part2_sig_offset
  C729: C1 01           CMPB   #$01
  C72B: 10 26 02 E1     LBNE   $CA10
  C72F: E6 E4           LDB    ,S
  C731: 86 02           LDA    #$02
  C733: 3D              MUL
  C734: 8E 41 58        LDX    #$4158
  C737: 30 8B           LEAX   D,X
  C739: 34 10           PSHS   X
  C73B: E6 62           LDB    2,S
  C73D: 86 02           LDA    #$02
  C73F: 3D              MUL
  C740: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C743: EC 8B           LDD    D,X
  C745: ED F1           STD    [,S++]
  C747: E6 E4           LDB    ,S
  C749: 4F              CLRA
  C74A: 8E 42 0A        LDX    #$420A
  C74D: 30 8B           LEAX   D,X
  C74F: 6C 84           INC    ,X
  C751: 16 02 BC        LBRA   $CA10
  C754: E6 E4           LDB    ,S
  C756: 86 02           LDA    #$02
  C758: 3D              MUL
  C759: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  C75C: EC 8B           LDD    D,X
  C75E: 84 00           ANDA   #$00
  C760: C4 02           ANDB   #$02
  C762: 10 83 00 00     CMPD   #$0000
  C766: 26 75           BNE    $C7DD
  C768: E6 E4           LDB    ,S
  C76A: 86 04           LDA    #$04
  C76C: 3D              MUL
  C76D: 8E 41 DB        LDX    #$41DB
  C770: 30 8B           LEAX   D,X
  C772: 34 10           PSHS   X
  C774: E6 62           LDB    2,S
  C776: 86 02           LDA    #$02
  C778: 3D              MUL
  C779: 8E 41 64        LDX    #$4164
  C77C: 30 8B           LEAX   D,X
  C77E: 34 10           PSHS   X
  C780: E6 64           LDB    4,S
  C782: 86 02           LDA    #$02
  C784: 3D              MUL
  C785: 8E 41 58        LDX    #$4158
  C788: EC 8B           LDD    D,X
  C78A: A3 F1           SUBD   [,S++]
  C78C: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  C78F: BD EA C2        JSR    $EAC2                ; -> crt_b0_EAC2
  C792: 46 7A 00 00     FCB    $46,$7A,$00,$00      ; inline literal: float=16000 (0x467A0000)
  C796: 35 10           PULS   X
  C798: ED 02           STD    2,X
  C79A: EF 84           STU    ,X
  C79C: E6 E4           LDB    ,S
  C79E: 86 02           LDA    #$02
  C7A0: 3D              MUL
  C7A1: 8E 41 C8        LDX    #$41C8
  C7A4: 30 8B           LEAX   D,X
  C7A6: 34 10           PSHS   X
  C7A8: E6 62           LDB    2,S
  C7AA: 86 02           LDA    #$02
  C7AC: 3D              MUL
  C7AD: 8E 41 64        LDX    #$4164
  C7B0: 30 8B           LEAX   D,X
  C7B2: 34 10           PSHS   X
  C7B4: E6 64           LDB    4,S
  C7B6: 86 04           LDA    #$04
  C7B8: 3D              MUL
  C7B9: 8E 41 DB        LDX    #$41DB
  C7BC: 30 8B           LEAX   D,X
  C7BE: EC 02           LDD    2,X
  C7C0: EE 84           LDU    ,X
  C7C2: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C7C5: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  C7C9: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C7CC: E3 F1           ADDD   [,S++]
  C7CE: ED F1           STD    [,S++]
  C7D0: E6 E4           LDB    ,S
  C7D2: 4F              CLRA
  C7D3: 8E 42 0A        LDX    #$420A
  C7D6: 30 8B           LEAX   D,X
  C7D8: 6C 84           INC    ,X
  C7DA: 16 02 33        LBRA   $CA10
  C7DD: E6 E4           LDB    ,S
  C7DF: 4F              CLRA
  C7E0: 8E 42 0A        LDX    #$420A
  C7E3: 30 8B           LEAX   D,X
  C7E5: 6F 84           CLR    ,X
  C7E7: 16 02 26        LBRA   $CA10
  C7EA: E6 E4           LDB    ,S
  C7EC: 86 02           LDA    #$02
  C7EE: 3D              MUL
  C7EF: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C7F2: 30 8B           LEAX   D,X
  C7F4: 34 10           PSHS   X
  C7F6: E6 62           LDB    2,S
  C7F8: 86 02           LDA    #$02
  C7FA: 3D              MUL
  C7FB: 8E 41 C8        LDX    #$41C8
  C7FE: 30 8B           LEAX   D,X
  C800: 34 10           PSHS   X
  C802: E6 64           LDB    4,S
  C804: 86 04           LDA    #$04
  C806: 3D              MUL
  C807: 8E 41 DB        LDX    #$41DB
  C80A: 30 8B           LEAX   D,X
  C80C: EC 02           LDD    2,X
  C80E: EE 84           LDU    ,X
  C810: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C813: C5 FA 00 00     FCB    $C5,$FA,$00,$00      ; inline literal: float=-8000 (0xC5FA0000)
  C817: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C81A: E3 F1           ADDD   [,S++]
  C81C: C3 00 10        ADDD   #$0010
  C81F: ED F1           STD    [,S++]
  C821: E6 E4           LDB    ,S
  C823: 86 02           LDA    #$02
  C825: 3D              MUL
  C826: 8E 41 94        LDX    #$4194
  C829: 30 8B           LEAX   D,X
  C82B: 5F              CLRB
  C82C: 4F              CLRA
  C82D: ED 84           STD    ,X
  C82F: E6 E4           LDB    ,S
  C831: 86 04           LDA    #$04
  C833: 3D              MUL
  C834: 8E 41 E3        LDX    #$41E3
  C837: 30 8B           LEAX   D,X
  C839: CC 00 00        LDD    #$0000
  C83C: CE 00 00        LDU    #$0000
  C83F: ED 02           STD    2,X
  C841: EF 84           STU    ,X
  C843: E6 E4           LDB    ,S
  C845: 86 02           LDA    #$02
  C847: 3D              MUL
  C848: 8E 41 6C        LDX    #$416C
  C84B: 30 8B           LEAX   D,X
  C84D: 5F              CLRB
  C84E: 4F              CLRA
  C84F: ED 84           STD    ,X
  C851: E6 E4           LDB    ,S
  C853: 4F              CLRA
  C854: 8E 42 0A        LDX    #$420A
  C857: 30 8B           LEAX   D,X
  C859: 6C 84           INC    ,X
  C85B: 16 01 B2        LBRA   $CA10
  C85E: C6 40           LDB    #$40
  C860: A6 E4           LDA    ,S
  C862: 27 04           BEQ    $C868
  C864: 58              ASLB
  C865: 4A              DECA
  C866: 26 FC           BNE    $C864
  C868: 53              COMB
  C869: 34 04           PSHS   B
  C86B: E6 9F F3 3E     LDB    [$F33E]
  C86F: E4 E0           ANDB   ,S+
  C871: E7 9F F3 3E     STB    [$F33E]
  C875: CC 00 04        LDD    #$0004
  C878: 34 06           PSHS   A,B
  C87A: E6 62           LDB    2,S
  C87C: 4F              CLRA
  C87D: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C880: 32 62           LEAS   2,S
  C882: E6 E4           LDB    ,S
  C884: 4F              CLRA
  C885: 17 01 E9        LBSR   $CA71                ; -> cal_part2_sig_offset
  C888: C1 01           CMPB   #$01
  C88A: 10 26 01 82     LBNE   $CA10
  C88E: E6 E4           LDB    ,S
  C890: 86 02           LDA    #$02
  C892: 3D              MUL
  C893: 8E 41 64        LDX    #$4164
  C896: 30 8B           LEAX   D,X
  C898: 34 10           PSHS   X
  C89A: E6 62           LDB    2,S
  C89C: 86 02           LDA    #$02
  C89E: 3D              MUL
  C89F: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C8A2: EC 8B           LDD    D,X
  C8A4: ED F1           STD    [,S++]
  C8A6: E6 E4           LDB    ,S
  C8A8: 4F              CLRA
  C8A9: 8E 42 0A        LDX    #$420A
  C8AC: 30 8B           LEAX   D,X
  C8AE: 6C 84           INC    ,X
  C8B0: 16 01 5D        LBRA   $CA10
  C8B3: E6 E4           LDB    ,S
  C8B5: 86 02           LDA    #$02
  C8B7: 3D              MUL
  C8B8: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C8BB: 30 8B           LEAX   D,X
  C8BD: 34 10           PSHS   X
  C8BF: E6 62           LDB    2,S
  C8C1: 86 02           LDA    #$02
  C8C3: 3D              MUL
  C8C4: 8E 41 C8        LDX    #$41C8
  C8C7: 30 8B           LEAX   D,X
  C8C9: 34 10           PSHS   X
  C8CB: E6 64           LDB    4,S
  C8CD: 86 04           LDA    #$04
  C8CF: 3D              MUL
  C8D0: 8E 41 DB        LDX    #$41DB
  C8D3: 30 8B           LEAX   D,X
  C8D5: EC 02           LDD    2,X
  C8D7: EE 84           LDU    ,X
  C8D9: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C8DC: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  C8E0: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C8E3: E3 F1           ADDD   [,S++]
  C8E5: C3 FF F0        ADDD   #$FFF0
  C8E8: ED F1           STD    [,S++]
  C8EA: E6 E4           LDB    ,S
  C8EC: 86 02           LDA    #$02
  C8EE: 3D              MUL
  C8EF: 8E 41 94        LDX    #$4194
  C8F2: 30 8B           LEAX   D,X
  C8F4: 5F              CLRB
  C8F5: 4F              CLRA
  C8F6: ED 84           STD    ,X
  C8F8: E6 E4           LDB    ,S
  C8FA: 86 04           LDA    #$04
  C8FC: 3D              MUL
  C8FD: 8E 41 E3        LDX    #$41E3
  C900: 30 8B           LEAX   D,X
  C902: CC 00 00        LDD    #$0000
  C905: CE 00 00        LDU    #$0000
  C908: ED 02           STD    2,X
  C90A: EF 84           STU    ,X
  C90C: E6 E4           LDB    ,S
  C90E: 86 02           LDA    #$02
  C910: 3D              MUL
  C911: 8E 41 6C        LDX    #$416C
  C914: 30 8B           LEAX   D,X
  C916: 5F              CLRB
  C917: 4F              CLRA
  C918: ED 84           STD    ,X
  C91A: E6 E4           LDB    ,S
  C91C: 4F              CLRA
  C91D: 8E 42 0A        LDX    #$420A
  C920: 30 8B           LEAX   D,X
  C922: 6C 84           INC    ,X
  C924: 16 00 E9        LBRA   $CA10
  C927: C6 40           LDB    #$40
  C929: A6 E4           LDA    ,S
  C92B: 27 04           BEQ    $C931
  C92D: 58              ASLB
  C92E: 4A              DECA
  C92F: 26 FC           BNE    $C92D
  C931: 53              COMB
  C932: 34 04           PSHS   B
  C934: E6 9F F3 3E     LDB    [$F33E]
  C938: E4 E0           ANDB   ,S+
  C93A: E7 9F F3 3E     STB    [$F33E]
  C93E: CC 00 05        LDD    #$0005
  C941: 34 06           PSHS   A,B
  C943: E6 62           LDB    2,S
  C945: 4F              CLRA
  C946: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  C949: 32 62           LEAS   2,S
  C94B: E6 E4           LDB    ,S
  C94D: 4F              CLRA
  C94E: 17 01 20        LBSR   $CA71                ; -> cal_part2_sig_offset
  C951: C1 01           CMPB   #$01
  C953: 10 26 00 B9     LBNE   $CA10
  C957: E6 E4           LDB    ,S
  C959: 86 02           LDA    #$02
  C95B: 3D              MUL
  C95C: 8E 41 58        LDX    #$4158
  C95F: 30 8B           LEAX   D,X
  C961: 34 10           PSHS   X
  C963: E6 62           LDB    2,S
  C965: 86 02           LDA    #$02
  C967: 3D              MUL
  C968: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  C96B: EC 8B           LDD    D,X
  C96D: ED F1           STD    [,S++]
  C96F: E6 E4           LDB    ,S
  C971: 4F              CLRA
  C972: 8E 42 0A        LDX    #$420A
  C975: 30 8B           LEAX   D,X
  C977: 6C 84           INC    ,X
  C979: 16 00 94        LBRA   $CA10
  C97C: E6 E4           LDB    ,S
  C97E: 86 02           LDA    #$02
  C980: 3D              MUL
  C981: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  C984: EC 8B           LDD    D,X
  C986: 84 00           ANDA   #$00
  C988: C4 02           ANDB   #$02
  C98A: 10 83 00 00     CMPD   #$0000
  C98E: 26 68           BNE    $C9F8
  C990: E6 E4           LDB    ,S
  C992: 86 04           LDA    #$04
  C994: 3D              MUL
  C995: 8E 3F C3        LDX    #$3FC3
  C998: 30 8B           LEAX   D,X
  C99A: 34 10           PSHS   X
  C99C: E6 62           LDB    2,S
  C99E: 86 02           LDA    #$02
  C9A0: 3D              MUL
  C9A1: 8E 41 64        LDX    #$4164
  C9A4: 30 8B           LEAX   D,X
  C9A6: 34 10           PSHS   X
  C9A8: E6 64           LDB    4,S
  C9AA: 86 02           LDA    #$02
  C9AC: 3D              MUL
  C9AD: 8E 41 58        LDX    #$4158
  C9B0: EC 8B           LDD    D,X
  C9B2: A3 F1           SUBD   [,S++]
  C9B4: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  C9B7: BD EA C2        JSR    $EAC2                ; -> crt_b0_EAC2
  C9BA: 46 7A 00 00     FCB    $46,$7A,$00,$00      ; inline literal: float=16000 (0x467A0000)
  C9BE: 35 10           PULS   X
  C9C0: ED 02           STD    2,X
  C9C2: EF 84           STU    ,X
  C9C4: E6 E4           LDB    ,S
  C9C6: 86 02           LDA    #$02
  C9C8: 3D              MUL
  C9C9: 8E 3D 70        LDX    #$3D70
  C9CC: 30 8B           LEAX   D,X
  C9CE: 34 10           PSHS   X
  C9D0: E6 62           LDB    2,S
  C9D2: 86 02           LDA    #$02
  C9D4: 3D              MUL
  C9D5: 8E 41 64        LDX    #$4164
  C9D8: 30 8B           LEAX   D,X
  C9DA: 34 10           PSHS   X
  C9DC: E6 64           LDB    4,S
  C9DE: 86 04           LDA    #$04
  C9E0: 3D              MUL
  C9E1: 8E 3F C3        LDX    #$3FC3
  C9E4: 30 8B           LEAX   D,X
  C9E6: EC 02           LDD    2,X
  C9E8: EE 84           LDU    ,X
  C9EA: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  C9ED: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  C9F1: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  C9F4: E3 F1           ADDD   [,S++]
  C9F6: ED F1           STD    [,S++]
  C9F8: E6 E4           LDB    ,S
  C9FA: 4F              CLRA
  C9FB: 8E 42 0A        LDX    #$420A
  C9FE: 30 8B           LEAX   D,X
  CA00: 6F 84           CLR    ,X
  CA02: 20 0C           BRA    $CA10
  CA04: E6 E4           LDB    ,S
  CA06: 4F              CLRA
  CA07: 8E 42 0A        LDX    #$420A
  CA0A: 30 8B           LEAX   D,X
  CA0C: 6F 84           CLR    ,X
  CA0E: 20 00           BRA    $CA10
  CA10: 32 61           LEAS   1,S
  CA12: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_CA13 @ $CA13: Bank 0 subroutine @ $CA13
; -------------------------------------------------------------------------
b0_sub_CA13:
  CA13: 34 04           PSHS   B
  CA15: 32 7F           LEAS   -1,S
  CA17: E6 61           LDB    1,S
  CA19: C1 00           CMPB   #$00
  CA1B: 27 06           BEQ    $CA23
  CA1D: C1 01           CMPB   #$01
  CA1F: 27 15           BEQ    $CA36
  CA21: 20 24           BRA    $CA47
  CA23: CC 00 01        LDD    #$0001
  CA26: 34 06           PSHS   A,B
  CA28: CC 00 08        LDD    #$0008
  CA2B: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  CA2E: 32 62           LEAS   2,S
  CA30: C6 01           LDB    #$01
  CA32: E7 E4           STB    ,S
  CA34: 20 14           BRA    $CA4A
  CA36: CC 00 01        LDD    #$0001
  CA39: 34 06           PSHS   A,B
  CA3B: CC 00 04        LDD    #$0004
  CA3E: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  CA41: 32 62           LEAS   2,S
  CA43: 6F E4           CLR    ,S
  CA45: 20 03           BRA    $CA4A
  CA47: 32 62           LEAS   2,S
  CA49: 39              RTS
  CA4A: E6 9F F3 38     LDB    [$F338]
  CA4E: C4 FD           ANDB   #$FD
  CA50: E7 9F F3 38     STB    [$F338]
  CA54: CC 00 07        LDD    #$0007
  CA57: 34 06           PSHS   A,B
  CA59: E6 62           LDB    2,S
  CA5B: 4F              CLRA
  CA5C: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  CA5F: 32 62           LEAS   2,S
  CA61: CC 20 00        LDD    #$2000
  CA64: 34 06           PSHS   A,B
  CA66: E6 62           LDB    2,S
  CA68: 4F              CLRA
  CA69: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  CA6C: 32 62           LEAS   2,S
  CA6E: 32 62           LEAS   2,S
  CA70: 39              RTS

; -------------------------------------------------------------------------
; cal_part2_sig_offset @ $CA71: Calibration Part 2: Signal Offset intercept & slope (x2 / x20)
; -------------------------------------------------------------------------
cal_part2_sig_offset:
  CA71: 34 04           PSHS   B
  CA73: 32 76           LEAS   -10,S
  CA75: E6 6A           LDB    10,S
  CA77: 86 02           LDA    #$02
  CA79: 3D              MUL
  CA7A: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CA7D: EC 8B           LDD    D,X
  CA7F: 34 06           PSHS   A,B
  CA81: E6 6C           LDB    12,S
  CA83: 4F              CLRA
  CA84: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  CA87: 32 62           LEAS   2,S
  CA89: E6 6A           LDB    10,S
  CA8B: 86 02           LDA    #$02
  CA8D: 3D              MUL
  CA8E: BE F3 5A        LDX    $F35A
  CA91: 30 8B           LEAX   D,X
  CA93: CC 01 55        LDD    #$0155
  CA96: ED 84           STD    ,X
  CA98: CC 00 2E        LDD    #$002E
  CA9B: 17 14 9A        LBSR   $DF38                ; -> b0_sub_DF38
  CA9E: CC 00 10        LDD    #$0010
  CAA1: 34 06           PSHS   A,B
  CAA3: E6 6C           LDB    12,S
  CAA5: 4F              CLRA
  CAA6: 17 13 C0        LBSR   $DE69                ; -> b0_sub_DE69
  CAA9: 32 62           LEAS   2,S
  CAAB: ED E4           STD    ,S
  CAAD: E6 6A           LDB    10,S
  CAAF: 86 02           LDA    #$02
  CAB1: 3D              MUL
  CAB2: BE F3 5A        LDX    $F35A
  CAB5: 30 8B           LEAX   D,X
  CAB7: CC 06 A4        LDD    #$06A4
  CABA: ED 84           STD    ,X
  CABC: CC 00 2E        LDD    #$002E
  CABF: 17 14 76        LBSR   $DF38                ; -> b0_sub_DF38
  CAC2: CC 00 20        LDD    #$0020
  CAC5: 34 06           PSHS   A,B
  CAC7: E6 6C           LDB    12,S
  CAC9: 4F              CLRA
  CACA: 17 13 9C        LBSR   $DE69                ; -> b0_sub_DE69
  CACD: 32 62           LEAS   2,S
  CACF: ED 62           STD    2,S
  CAD1: EC E4           LDD    ,S
  CAD3: 27 10           BEQ    $CAE5
  CAD5: 10 83 00 FF     CMPD   #$00FF
  CAD9: 27 0A           BEQ    $CAE5
  CADB: EC 62           LDD    2,S
  CADD: 27 06           BEQ    $CAE5
  CADF: 10 83 00 FF     CMPD   #$00FF
  CAE3: 26 35           BNE    $CB1A
  CAE5: E6 6A           LDB    10,S
  CAE7: 86 02           LDA    #$02
  CAE9: 3D              MUL
  CAEA: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  CAED: 30 8B           LEAX   D,X
  CAEF: 1F 13           TFR    X,U
  CAF1: EC C4           LDD    ,U
  CAF3: 8A 00           ORA    #$00
  CAF5: CA 02           ORB    #$02
  CAF7: ED C4           STD    ,U
  CAF9: CC 00 08        LDD    #$0008
  CAFC: FD 42 2E        STD    $422E
  CAFF: E6 6A           LDB    10,S
  CB01: 4F              CLRA
  CB02: FD 3C 7E        STD    $3C7E
  CB05: EC 64           LDD    4,S
  CB07: FD 41 D9        STD    $41D9
  CB0A: EC E4           LDD    ,S
  CB0C: FD 3F C1        STD    $3FC1
  CB0F: EC 62           LDD    2,S
  CB11: FD 41 74        STD    $4174
  CB14: CC 00 01        LDD    #$0001
  CB17: 32 6B           LEAS   11,S
  CB19: 39              RTS
  CB1A: EC 62           LDD    2,S
  CB1C: A3 E4           SUBD   ,S
  CB1E: ED 66           STD    6,S
  CB20: E6 6A           LDB    10,S
  CB22: 86 02           LDA    #$02
  CB24: 3D              MUL
  CB25: 8E 41 94        LDX    #$4194
  CB28: EC 8B           LDD    D,X
  CB2A: ED 68           STD    8,S
  CB2C: EC 66           LDD    6,S
  CB2E: 26 65           BNE    $CB95
  CB30: E6 6A           LDB    10,S
  CB32: 86 04           LDA    #$04
  CB34: 3D              MUL
  CB35: 8E 41 E3        LDX    #$41E3
  CB38: 30 8B           LEAX   D,X
  CB3A: 34 10           PSHS   X
  CB3C: E6 6C           LDB    12,S
  CB3E: 86 02           LDA    #$02
  CB40: 3D              MUL
  CB41: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CB44: EC 8B           LDD    D,X
  CB46: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  CB49: 35 10           PULS   X
  CB4B: BD EF 29        JSR    $EF29                ; -> crt_b0_EF29
  CB4E: E6 6A           LDB    10,S
  CB50: 86 02           LDA    #$02
  CB52: 3D              MUL
  CB53: 8E 41 6C        LDX    #$416C
  CB56: 30 8B           LEAX   D,X
  CB58: 1F 13           TFR    X,U
  CB5A: EC C4           LDD    ,U
  CB5C: C3 00 01        ADDD   #$0001
  CB5F: ED C4           STD    ,U
  CB61: EC 68           LDD    8,S
  CB63: 10 83 00 00     CMPD   #$0000
  CB67: 2F 16           BLE    $CB7F
  CB69: E6 6A           LDB    10,S
  CB6B: 86 02           LDA    #$02
  CB6D: 3D              MUL
  CB6E: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CB71: 30 8B           LEAX   D,X
  CB73: 1F 13           TFR    X,U
  CB75: EC C4           LDD    ,U
  CB77: 83 00 01        SUBD   #$0001
  CB7A: ED C4           STD    ,U
  CB7C: 16 01 02        LBRA   $CC81
  CB7F: E6 6A           LDB    10,S
  CB81: 86 02           LDA    #$02
  CB83: 3D              MUL
  CB84: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CB87: 30 8B           LEAX   D,X
  CB89: 1F 13           TFR    X,U
  CB8B: EC C4           LDD    ,U
  CB8D: C3 00 01        ADDD   #$0001
  CB90: ED C4           STD    ,U
  CB92: 16 00 EC        LBRA   $CC81
  CB95: EC 66           LDD    6,S
  CB97: 10 83 00 00     CMPD   #$0000
  CB9B: 2F 08           BLE    $CBA5
  CB9D: EC 68           LDD    8,S
  CB9F: 10 83 00 00     CMPD   #$0000
  CBA3: 2D 14           BLT    $CBB9
  CBA5: EC 66           LDD    6,S
  CBA7: 10 83 00 00     CMPD   #$0000
  CBAB: 10 2C 00 94     LBGE   $CC43
  CBAF: EC 68           LDD    8,S
  CBB1: 10 83 00 00     CMPD   #$0000
  CBB5: 10 2F 00 8A     LBLE   $CC43
  CBB9: E6 6A           LDB    10,S
  CBBB: 86 02           LDA    #$02
  CBBD: 3D              MUL
  CBBE: 8E 41 6C        LDX    #$416C
  CBC1: EC 8B           LDD    D,X
  CBC3: 10 83 00 00     CMPD   #$0000
  CBC7: 27 33           BEQ    $CBFC
  CBC9: E6 6A           LDB    10,S
  CBCB: 86 02           LDA    #$02
  CBCD: 3D              MUL
  CBCE: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CBD1: 30 8B           LEAX   D,X
  CBD3: 34 10           PSHS   X
  CBD5: E6 6C           LDB    12,S
  CBD7: 86 02           LDA    #$02
  CBD9: 3D              MUL
  CBDA: 8E 41 6C        LDX    #$416C
  CBDD: EC 8B           LDD    D,X
  CBDF: CE 00 00        LDU    #$0000
  CBE2: 34 06           PSHS   A,B
  CBE4: 34 40           PSHS   U
  CBE6: E6 E8 10        LDB    16,S
  CBE9: 86 04           LDA    #$04
  CBEB: 3D              MUL
  CBEC: 8E 41 E3        LDX    #$41E3
  CBEF: 30 8B           LEAX   D,X
  CBF1: EC 02           LDD    2,X
  CBF3: EE 84           LDU    ,X
  CBF5: BD EF D5        JSR    $EFD5                ; -> crt_b0_EFD5
  CBF8: ED F1           STD    [,S++]
  CBFA: 20 41           BRA    $CC3D
  CBFC: EC 68           LDD    8,S
  CBFE: BD E8 04        JSR    $E804                ; -> b0_sub_E804
  CC01: 34 06           PSHS   A,B
  CC03: EC 68           LDD    8,S
  CC05: BD E8 04        JSR    $E804                ; -> b0_sub_E804
  CC08: 10 A3 E1        CMPD   ,S++
  CC0B: 2F 30           BLE    $CC3D
  CC0D: EC 68           LDD    8,S
  CC0F: 10 83 00 00     CMPD   #$0000
  CC13: 2F 15           BLE    $CC2A
  CC15: E6 6A           LDB    10,S
  CC17: 86 02           LDA    #$02
  CC19: 3D              MUL
  CC1A: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CC1D: 30 8B           LEAX   D,X
  CC1F: 1F 13           TFR    X,U
  CC21: EC C4           LDD    ,U
  CC23: C3 00 01        ADDD   #$0001
  CC26: ED C4           STD    ,U
  CC28: 20 13           BRA    $CC3D
  CC2A: E6 6A           LDB    10,S
  CC2C: 86 02           LDA    #$02
  CC2E: 3D              MUL
  CC2F: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CC32: 30 8B           LEAX   D,X
  CC34: 1F 13           TFR    X,U
  CC36: EC C4           LDD    ,U
  CC38: 83 00 01        SUBD   #$0001
  CC3B: ED C4           STD    ,U
  CC3D: CC 00 01        LDD    #$0001
  CC40: 32 6B           LEAS   11,S
  CC42: 39              RTS
  CC43: E6 6A           LDB    10,S
  CC45: 86 02           LDA    #$02
  CC47: 3D              MUL
  CC48: 8E 41 94        LDX    #$4194
  CC4B: 30 8B           LEAX   D,X
  CC4D: EC 66           LDD    6,S
  CC4F: ED 84           STD    ,X
  CC51: EC 66           LDD    6,S
  CC53: 10 83 00 00     CMPD   #$0000
  CC57: 2F 15           BLE    $CC6E
  CC59: E6 6A           LDB    10,S
  CC5B: 86 02           LDA    #$02
  CC5D: 3D              MUL
  CC5E: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CC61: 30 8B           LEAX   D,X
  CC63: 1F 13           TFR    X,U
  CC65: EC C4           LDD    ,U
  CC67: 83 00 01        SUBD   #$0001
  CC6A: ED C4           STD    ,U
  CC6C: 20 13           BRA    $CC81
  CC6E: E6 6A           LDB    10,S
  CC70: 86 02           LDA    #$02
  CC72: 3D              MUL
  CC73: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CC76: 30 8B           LEAX   D,X
  CC78: 1F 13           TFR    X,U
  CC7A: EC C4           LDD    ,U
  CC7C: C3 00 01        ADDD   #$0001
  CC7F: ED C4           STD    ,U
  CC81: E6 6A           LDB    10,S
  CC83: 86 02           LDA    #$02
  CC85: 3D              MUL
  CC86: 8E 41 CC        LDX    #$41CC               ; CAL_GAIN_CFG_ARR
  CC89: EC 8B           LDD    D,X
  CC8B: ED 64           STD    4,S
  CC8D: 10 83 00 00     CMPD   #$0000
  CC91: 2F 06           BLE    $CC99
  CC93: 10 83 3F FF     CMPD   #$3FFF
  CC97: 2D 35           BLT    $CCCE
  CC99: E6 6A           LDB    10,S
  CC9B: 86 02           LDA    #$02
  CC9D: 3D              MUL
  CC9E: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  CCA1: 30 8B           LEAX   D,X
  CCA3: 1F 13           TFR    X,U
  CCA5: EC C4           LDD    ,U
  CCA7: 8A 00           ORA    #$00
  CCA9: CA 02           ORB    #$02
  CCAB: ED C4           STD    ,U
  CCAD: CC 00 09        LDD    #$0009
  CCB0: FD 42 2E        STD    $422E
  CCB3: E6 6A           LDB    10,S
  CCB5: 4F              CLRA
  CCB6: FD 3C 7E        STD    $3C7E
  CCB9: EC 64           LDD    4,S
  CCBB: FD 41 D9        STD    $41D9
  CCBE: EC E4           LDD    ,S
  CCC0: FD 3F C1        STD    $3FC1
  CCC3: EC 62           LDD    2,S
  CCC5: FD 41 74        STD    $4174
  CCC8: CC 00 01        LDD    #$0001
  CCCB: 32 6B           LEAS   11,S
  CCCD: 39              RTS
  CCCE: 5F              CLRB
  CCCF: 4F              CLRA
  CCD0: 32 6B           LEAS   11,S
  CCD2: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_CCD3 @ $CCD3: Bank 0 subroutine @ $CCD3
; -------------------------------------------------------------------------
b0_sub_CCD3:
  CCD3: 34 04           PSHS   B
  CCD5: 32 7E           LEAS   -2,S
  CCD7: E6 62           LDB    2,S
  CCD9: 4F              CLRA
  CCDA: 17 FD 36        LBSR   $CA13                ; -> b0_sub_CA13
  CCDD: E6 62           LDB    2,S
  CCDF: 86 02           LDA    #$02
  CCE1: 3D              MUL
  CCE2: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  CCE5: 30 8B           LEAX   D,X
  CCE7: 1F 13           TFR    X,U
  CCE9: EC C4           LDD    ,U
  CCEB: 84 FF           ANDA   #$FF
  CCED: C4 FD           ANDB   #$FD
  CCEF: ED C4           STD    ,U
  CCF1: C6 40           LDB    #$40
  CCF3: A6 62           LDA    2,S
  CCF5: 27 04           BEQ    $CCFB
  CCF7: 58              ASLB
  CCF8: 4A              DECA
  CCF9: 26 FC           BNE    $CCF7
  CCFB: 34 04           PSHS   B
  CCFD: E6 9F F3 3E     LDB    [$F33E]
  CD01: EA E0           ORB    ,S+
  CD03: E7 9F F3 3E     STB    [$F33E]
  CD07: CC 00 04        LDD    #$0004
  CD0A: 34 06           PSHS   A,B
  CD0C: E6 64           LDB    4,S
  CD0E: 4F              CLRA
  CD0F: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  CD12: 32 62           LEAS   2,S
  CD14: E6 62           LDB    2,S
  CD16: 86 02           LDA    #$02
  CD18: 3D              MUL
  CD19: 8E 42 06        LDX    #$4206
  CD1C: 30 8B           LEAX   D,X
  CD1E: 34 10           PSHS   X
  CD20: E6 64           LDB    4,S
  CD22: 86 04           LDA    #$04
  CD24: 3D              MUL
  CD25: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  CD28: 30 8B           LEAX   D,X
  CD2A: EC 02           LDD    2,X
  CD2C: EE 84           LDU    ,X
  CD2E: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  CD31: C5 FA 00 00     FCB    $C5,$FA,$00,$00      ; inline literal: float=-8000 (0xC5FA0000)
  CD35: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  CD38: E3 F1           ADDD   [,S++]
  CD3A: ED E4           STD    ,S
  CD3C: E6 62           LDB    2,S
  CD3E: 86 02           LDA    #$02
  CD40: 3D              MUL
  CD41: 8E 41 64        LDX    #$4164
  CD44: 30 8B           LEAX   D,X
  CD46: 34 10           PSHS   X
  CD48: EC 62           LDD    2,S
  CD4A: 34 06           PSHS   A,B
  CD4C: E6 66           LDB    6,S
  CD4E: 4F              CLRA
  CD4F: 17 02 08        LBSR   $CF5A                ; -> b0_sub_CF5A
  CD52: 32 62           LEAS   2,S
  CD54: ED F1           STD    [,S++]
  CD56: CC 00 05        LDD    #$0005
  CD59: 34 06           PSHS   A,B
  CD5B: E6 64           LDB    4,S
  CD5D: 4F              CLRA
  CD5E: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  CD61: 32 62           LEAS   2,S
  CD63: E6 62           LDB    2,S
  CD65: 86 02           LDA    #$02
  CD67: 3D              MUL
  CD68: 8E 42 06        LDX    #$4206
  CD6B: 30 8B           LEAX   D,X
  CD6D: 34 10           PSHS   X
  CD6F: E6 64           LDB    4,S
  CD71: 86 04           LDA    #$04
  CD73: 3D              MUL
  CD74: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  CD77: 30 8B           LEAX   D,X
  CD79: EC 02           LDD    2,X
  CD7B: EE 84           LDU    ,X
  CD7D: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  CD80: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  CD84: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  CD87: E3 F1           ADDD   [,S++]
  CD89: ED E4           STD    ,S
  CD8B: E6 62           LDB    2,S
  CD8D: 86 02           LDA    #$02
  CD8F: 3D              MUL
  CD90: 8E 41 58        LDX    #$4158
  CD93: 30 8B           LEAX   D,X
  CD95: 34 10           PSHS   X
  CD97: EC 62           LDD    2,S
  CD99: 34 06           PSHS   A,B
  CD9B: E6 66           LDB    6,S
  CD9D: 4F              CLRA
  CD9E: 17 01 B9        LBSR   $CF5A                ; -> b0_sub_CF5A
  CDA1: 32 62           LEAS   2,S
  CDA3: ED F1           STD    [,S++]
  CDA5: E6 62           LDB    2,S
  CDA7: 86 02           LDA    #$02
  CDA9: 3D              MUL
  CDAA: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  CDAD: EC 8B           LDD    D,X
  CDAF: 84 00           ANDA   #$00
  CDB1: C4 02           ANDB   #$02
  CDB3: 10 83 00 00     CMPD   #$0000
  CDB7: 26 6A           BNE    $CE23
  CDB9: E6 62           LDB    2,S
  CDBB: 86 04           LDA    #$04
  CDBD: 3D              MUL
  CDBE: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  CDC1: 30 8B           LEAX   D,X
  CDC3: 34 10           PSHS   X
  CDC5: E6 64           LDB    4,S
  CDC7: 86 02           LDA    #$02
  CDC9: 3D              MUL
  CDCA: 8E 41 64        LDX    #$4164
  CDCD: 30 8B           LEAX   D,X
  CDCF: 34 10           PSHS   X
  CDD1: E6 66           LDB    6,S
  CDD3: 86 02           LDA    #$02
  CDD5: 3D              MUL
  CDD6: 8E 41 58        LDX    #$4158
  CDD9: EC 8B           LDD    D,X
  CDDB: A3 F1           SUBD   [,S++]
  CDDD: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  CDE0: BD EA C2        JSR    $EAC2                ; -> crt_b0_EAC2
  CDE3: 46 7A 00 00     FCB    $46,$7A,$00,$00      ; inline literal: float=16000 (0x467A0000)
  CDE7: 35 10           PULS   X
  CDE9: ED 02           STD    2,X
  CDEB: EF 84           STU    ,X
  CDED: E6 62           LDB    2,S
  CDEF: 86 02           LDA    #$02
  CDF1: 3D              MUL
  CDF2: 8E 42 06        LDX    #$4206
  CDF5: 30 8B           LEAX   D,X
  CDF7: 34 10           PSHS   X
  CDF9: E6 64           LDB    4,S
  CDFB: 86 02           LDA    #$02
  CDFD: 3D              MUL
  CDFE: 8E 41 64        LDX    #$4164
  CE01: 30 8B           LEAX   D,X
  CE03: 34 10           PSHS   X
  CE05: E6 66           LDB    6,S
  CE07: 86 04           LDA    #$04
  CE09: 3D              MUL
  CE0A: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  CE0D: 30 8B           LEAX   D,X
  CE0F: EC 02           LDD    2,X
  CE11: EE 84           LDU    ,X
  CE13: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  CE16: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  CE1A: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  CE1D: E3 F1           ADDD   [,S++]
  CE1F: ED F1           STD    [,S++]
  CE21: 20 03           BRA    $CE26
  CE23: 32 63           LEAS   3,S
  CE25: 39              RTS
  CE26: C6 40           LDB    #$40
  CE28: A6 62           LDA    2,S
  CE2A: 27 04           BEQ    $CE30
  CE2C: 58              ASLB
  CE2D: 4A              DECA
  CE2E: 26 FC           BNE    $CE2C
  CE30: 53              COMB
  CE31: 34 04           PSHS   B
  CE33: E6 9F F3 3E     LDB    [$F33E]
  CE37: E4 E0           ANDB   ,S+
  CE39: E7 9F F3 3E     STB    [$F33E]
  CE3D: CC 00 04        LDD    #$0004
  CE40: 34 06           PSHS   A,B
  CE42: E6 64           LDB    4,S
  CE44: 4F              CLRA
  CE45: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  CE48: 32 62           LEAS   2,S
  CE4A: E6 62           LDB    2,S
  CE4C: 86 02           LDA    #$02
  CE4E: 3D              MUL
  CE4F: 8E 42 06        LDX    #$4206
  CE52: 30 8B           LEAX   D,X
  CE54: 34 10           PSHS   X
  CE56: E6 64           LDB    4,S
  CE58: 86 04           LDA    #$04
  CE5A: 3D              MUL
  CE5B: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  CE5E: 30 8B           LEAX   D,X
  CE60: EC 02           LDD    2,X
  CE62: EE 84           LDU    ,X
  CE64: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  CE67: C5 FA 00 00     FCB    $C5,$FA,$00,$00      ; inline literal: float=-8000 (0xC5FA0000)
  CE6B: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  CE6E: E3 F1           ADDD   [,S++]
  CE70: ED E4           STD    ,S
  CE72: E6 62           LDB    2,S
  CE74: 86 02           LDA    #$02
  CE76: 3D              MUL
  CE77: 8E 41 64        LDX    #$4164
  CE7A: 30 8B           LEAX   D,X
  CE7C: 34 10           PSHS   X
  CE7E: EC 62           LDD    2,S
  CE80: 34 06           PSHS   A,B
  CE82: E6 66           LDB    6,S
  CE84: 4F              CLRA
  CE85: 17 00 D2        LBSR   $CF5A                ; -> b0_sub_CF5A
  CE88: 32 62           LEAS   2,S
  CE8A: ED F1           STD    [,S++]
  CE8C: CC 00 05        LDD    #$0005
  CE8F: 34 06           PSHS   A,B
  CE91: E6 64           LDB    4,S
  CE93: 4F              CLRA
  CE94: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  CE97: 32 62           LEAS   2,S
  CE99: E6 62           LDB    2,S
  CE9B: 86 02           LDA    #$02
  CE9D: 3D              MUL
  CE9E: 8E 42 06        LDX    #$4206
  CEA1: 30 8B           LEAX   D,X
  CEA3: 34 10           PSHS   X
  CEA5: E6 64           LDB    4,S
  CEA7: 86 04           LDA    #$04
  CEA9: 3D              MUL
  CEAA: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  CEAD: 30 8B           LEAX   D,X
  CEAF: EC 02           LDD    2,X
  CEB1: EE 84           LDU    ,X
  CEB3: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  CEB6: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  CEBA: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  CEBD: E3 F1           ADDD   [,S++]
  CEBF: ED E4           STD    ,S
  CEC1: E6 62           LDB    2,S
  CEC3: 86 02           LDA    #$02
  CEC5: 3D              MUL
  CEC6: 8E 41 58        LDX    #$4158
  CEC9: 30 8B           LEAX   D,X
  CECB: 34 10           PSHS   X
  CECD: EC 62           LDD    2,S
  CECF: 34 06           PSHS   A,B
  CED1: E6 66           LDB    6,S
  CED3: 4F              CLRA
  CED4: 17 00 83        LBSR   $CF5A                ; -> b0_sub_CF5A
  CED7: 32 62           LEAS   2,S
  CED9: ED F1           STD    [,S++]
  CEDB: E6 62           LDB    2,S
  CEDD: 86 02           LDA    #$02
  CEDF: 3D              MUL
  CEE0: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  CEE3: EC 8B           LDD    D,X
  CEE5: 84 00           ANDA   #$00
  CEE7: C4 02           ANDB   #$02
  CEE9: 10 83 00 00     CMPD   #$0000
  CEED: 26 68           BNE    $CF57
  CEEF: E6 62           LDB    2,S
  CEF1: 86 04           LDA    #$04
  CEF3: 3D              MUL
  CEF4: 8E 41 5C        LDX    #$415C
  CEF7: 30 8B           LEAX   D,X
  CEF9: 34 10           PSHS   X
  CEFB: E6 64           LDB    4,S
  CEFD: 86 02           LDA    #$02
  CEFF: 3D              MUL
  CF00: 8E 41 64        LDX    #$4164
  CF03: 30 8B           LEAX   D,X
  CF05: 34 10           PSHS   X
  CF07: E6 66           LDB    6,S
  CF09: 86 02           LDA    #$02
  CF0B: 3D              MUL
  CF0C: 8E 41 58        LDX    #$4158
  CF0F: EC 8B           LDD    D,X
  CF11: A3 F1           SUBD   [,S++]
  CF13: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  CF16: BD EA C2        JSR    $EAC2                ; -> crt_b0_EAC2
  CF19: 46 7A 00 00     FCB    $46,$7A,$00,$00      ; inline literal: float=16000 (0x467A0000)
  CF1D: 35 10           PULS   X
  CF1F: ED 02           STD    2,X
  CF21: EF 84           STU    ,X
  CF23: E6 62           LDB    2,S
  CF25: 86 02           LDA    #$02
  CF27: 3D              MUL
  CF28: 8E 40 CC        LDX    #$40CC
  CF2B: 30 8B           LEAX   D,X
  CF2D: 34 10           PSHS   X
  CF2F: E6 64           LDB    4,S
  CF31: 86 02           LDA    #$02
  CF33: 3D              MUL
  CF34: 8E 41 64        LDX    #$4164
  CF37: 30 8B           LEAX   D,X
  CF39: 34 10           PSHS   X
  CF3B: E6 66           LDB    6,S
  CF3D: 86 04           LDA    #$04
  CF3F: 3D              MUL
  CF40: 8E 41 5C        LDX    #$415C
  CF43: 30 8B           LEAX   D,X
  CF45: EC 02           LDD    2,X
  CF47: EE 84           LDU    ,X
  CF49: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  CF4C: 45 FA 00 00     FCB    $45,$FA,$00,$00      ; inline literal: float=8000 (0x45FA0000)
  CF50: BD EC FE        JSR    $ECFE                ; -> crt_b0_ECFE
  CF53: E3 F1           ADDD   [,S++]
  CF55: ED F1           STD    [,S++]
  CF57: 32 63           LEAS   3,S
  CF59: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_CF5A @ $CF5A: Bank 0 subroutine @ $CF5A
; -------------------------------------------------------------------------
b0_sub_CF5A:
  CF5A: 34 04           PSHS   B
  CF5C: 32 72           LEAS   -14,S
  CF5E: EC E8 11        LDD    17,S
  CF61: 34 06           PSHS   A,B
  CF63: E6 E8 10        LDB    16,S
  CF66: 4F              CLRA
  CF67: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  CF6A: 32 62           LEAS   2,S
  CF6C: E6 6E           LDB    14,S
  CF6E: 86 02           LDA    #$02
  CF70: 3D              MUL
  CF71: BE F3 5A        LDX    $F35A
  CF74: 30 8B           LEAX   D,X
  CF76: CC 01 55        LDD    #$0155
  CF79: ED 84           STD    ,X
  CF7B: CC 00 2E        LDD    #$002E
  CF7E: 17 0F B7        LBSR   $DF38                ; -> b0_sub_DF38
  CF81: CC 00 10        LDD    #$0010
  CF84: 34 06           PSHS   A,B
  CF86: E6 E8 10        LDB    16,S
  CF89: 4F              CLRA
  CF8A: 17 0E DC        LBSR   $DE69                ; -> b0_sub_DE69
  CF8D: 32 62           LEAS   2,S
  CF8F: ED E4           STD    ,S
  CF91: E6 6E           LDB    14,S
  CF93: 86 02           LDA    #$02
  CF95: 3D              MUL
  CF96: BE F3 5A        LDX    $F35A
  CF99: 30 8B           LEAX   D,X
  CF9B: CC 0D 55        LDD    #$0D55
  CF9E: ED 84           STD    ,X
  CFA0: CC 00 2E        LDD    #$002E
  CFA3: 17 0F 92        LBSR   $DF38                ; -> b0_sub_DF38
  CFA6: CC 00 20        LDD    #$0020
  CFA9: 34 06           PSHS   A,B
  CFAB: E6 E8 10        LDB    16,S
  CFAE: 4F              CLRA
  CFAF: 17 0E B7        LBSR   $DE69                ; -> b0_sub_DE69
  CFB2: 32 62           LEAS   2,S
  CFB4: ED 62           STD    2,S
  CFB6: A3 E4           SUBD   ,S
  CFB8: ED 64           STD    4,S
  CFBA: C6 40           LDB    #$40
  CFBC: A6 6E           LDA    14,S
  CFBE: 27 04           BEQ    $CFC4
  CFC0: 58              ASLB
  CFC1: 4A              DECA
  CFC2: 26 FC           BNE    $CFC0
  CFC4: E4 9F F3 3E     ANDB   [$F33E]
  CFC8: 5D              TSTB
  CFC9: 27 17           BEQ    $CFE2
  CFCB: EC 64           LDD    4,S
  CFCD: 34 06           PSHS   A,B
  CFCF: 58              ASLB
  CFD0: 49              ROLA
  CFD1: E3 E1           ADDD   ,S++
  CFD3: C3 00 10        ADDD   #$0010
  CFD6: 34 06           PSHS   A,B
  CFD8: EC E8 13        LDD    19,S
  CFDB: A3 E1           SUBD   ,S++
  CFDD: ED E8 11        STD    17,S
  CFE0: 20 17           BRA    $CFF9
  CFE2: EC 64           LDD    4,S
  CFE4: 34 06           PSHS   A,B
  CFE6: CC 00 03        LDD    #$0003
  CFE9: BD F2 2A        JSR    $F22A                ; -> crt_b0_F22A
  CFEC: C3 00 10        ADDD   #$0010
  CFEF: 34 06           PSHS   A,B
  CFF1: EC E8 13        LDD    19,S
  CFF4: A3 E1           SUBD   ,S++
  CFF6: ED E8 11        STD    17,S
  CFF9: EC E8 11        LDD    17,S
  CFFC: 34 06           PSHS   A,B
  CFFE: E6 E8 10        LDB    16,S
  D001: 4F              CLRA
  D002: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D005: 32 62           LEAS   2,S
  D007: 5F              CLRB
  D008: 4F              CLRA
  D009: ED 66           STD    6,S
  D00B: CC 00 00        LDD    #$0000
  D00E: CE 00 00        LDU    #$0000
  D011: ED 6A           STD    10,S
  D013: EF 68           STU    8,S
  D015: 5F              CLRB
  D016: 4F              CLRA
  D017: ED 6C           STD    12,S
  D019: E6 6E           LDB    14,S
  D01B: 86 02           LDA    #$02
  D01D: 3D              MUL
  D01E: BE F3 5A        LDX    $F35A
  D021: 30 8B           LEAX   D,X
  D023: CC 01 55        LDD    #$0155
  D026: ED 84           STD    ,X
  D028: CC 00 2E        LDD    #$002E
  D02B: 17 0F 0A        LBSR   $DF38                ; -> b0_sub_DF38
  D02E: CC 00 10        LDD    #$0010
  D031: 34 06           PSHS   A,B
  D033: E6 E8 10        LDB    16,S
  D036: 4F              CLRA
  D037: 17 0E 2F        LBSR   $DE69                ; -> b0_sub_DE69
  D03A: 32 62           LEAS   2,S
  D03C: ED E4           STD    ,S
  D03E: E6 6E           LDB    14,S
  D040: 86 02           LDA    #$02
  D042: 3D              MUL
  D043: BE F3 5A        LDX    $F35A
  D046: 30 8B           LEAX   D,X
  D048: CC 06 A4        LDD    #$06A4
  D04B: ED 84           STD    ,X
  D04D: CC 00 2E        LDD    #$002E
  D050: 17 0E E5        LBSR   $DF38                ; -> b0_sub_DF38
  D053: CC 00 20        LDD    #$0020
  D056: 34 06           PSHS   A,B
  D058: E6 E8 10        LDB    16,S
  D05B: 4F              CLRA
  D05C: 17 0E 0A        LBSR   $DE69                ; -> b0_sub_DE69
  D05F: 32 62           LEAS   2,S
  D061: ED 62           STD    2,S
  D063: EC E4           LDD    ,S
  D065: 27 10           BEQ    $D077
  D067: 10 83 00 FF     CMPD   #$00FF
  D06B: 27 0A           BEQ    $D077
  D06D: EC 62           LDD    2,S
  D06F: 27 06           BEQ    $D077
  D071: 10 83 00 FF     CMPD   #$00FF
  D075: 26 35           BNE    $D0AC
  D077: E6 6E           LDB    14,S
  D079: 86 02           LDA    #$02
  D07B: 3D              MUL
  D07C: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D07F: 30 8B           LEAX   D,X
  D081: 1F 13           TFR    X,U
  D083: EC C4           LDD    ,U
  D085: 8A 00           ORA    #$00
  D087: CA 02           ORB    #$02
  D089: ED C4           STD    ,U
  D08B: CC 00 08        LDD    #$0008
  D08E: FD 42 2E        STD    $422E
  D091: E6 6E           LDB    14,S
  D093: 4F              CLRA
  D094: FD 3C 7E        STD    $3C7E
  D097: EC E8 11        LDD    17,S
  D09A: FD 41 D9        STD    $41D9
  D09D: EC E4           LDD    ,S
  D09F: FD 3F C1        STD    $3FC1
  D0A2: EC 62           LDD    2,S
  D0A4: FD 41 74        STD    $4174
  D0A7: 5F              CLRB
  D0A8: 4F              CLRA
  D0A9: 32 6F           LEAS   15,S
  D0AB: 39              RTS
  D0AC: EC 62           LDD    2,S
  D0AE: A3 E4           SUBD   ,S
  D0B0: ED 64           STD    4,S
  D0B2: 10 83 00 00     CMPD   #$0000
  D0B6: 26 2E           BNE    $D0E6
  D0B8: EC E8 11        LDD    17,S
  D0BB: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  D0BE: 30 68           LEAX   8,S
  D0C0: BD EF 29        JSR    $EF29                ; -> crt_b0_EF29
  D0C3: 6C 6D           INC    13,S
  D0C5: 26 02           BNE    $D0C9
  D0C7: 6C 6C           INC    12,S
  D0C9: EC 66           LDD    6,S
  D0CB: 10 83 00 00     CMPD   #$0000
  D0CF: 2F 0B           BLE    $D0DC
  D0D1: EC E8 11        LDD    17,S
  D0D4: 83 00 01        SUBD   #$0001
  D0D7: ED E8 11        STD    17,S
  D0DA: 20 4B           BRA    $D127
  D0DC: 6C E8 12        INC    18,S
  D0DF: 26 03           BNE    $D0E4
  D0E1: 6C E8 11        INC    17,S
  D0E4: 20 41           BRA    $D127
  D0E6: EC 64           LDD    4,S
  D0E8: 10 83 00 00     CMPD   #$0000
  D0EC: 2F 0A           BLE    $D0F8
  D0EE: EC 66           LDD    6,S
  D0F0: 10 83 00 00     CMPD   #$0000
  D0F4: 10 2D 00 86     LBLT   $D17E
  D0F8: EC 64           LDD    4,S
  D0FA: 10 83 00 00     CMPD   #$0000
  D0FE: 2C 0A           BGE    $D10A
  D100: EC 66           LDD    6,S
  D102: 10 83 00 00     CMPD   #$0000
  D106: 2F 02           BLE    $D10A
  D108: 20 74           BRA    $D17E
  D10A: EC 64           LDD    4,S
  D10C: ED 66           STD    6,S
  D10E: 10 83 00 00     CMPD   #$0000
  D112: 2F 0B           BLE    $D11F
  D114: EC E8 11        LDD    17,S
  D117: 83 00 01        SUBD   #$0001
  D11A: ED E8 11        STD    17,S
  D11D: 20 08           BRA    $D127
  D11F: 6C E8 12        INC    18,S
  D122: 26 03           BNE    $D127
  D124: 6C E8 11        INC    17,S
  D127: EC E8 11        LDD    17,S
  D12A: 34 06           PSHS   A,B
  D12C: E6 E8 10        LDB    16,S
  D12F: 4F              CLRA
  D130: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D133: 32 62           LEAS   2,S
  D135: EC E8 11        LDD    17,S
  D138: 10 83 00 00     CMPD   #$0000
  D13C: 2F 08           BLE    $D146
  D13E: 10 83 3F FF     CMPD   #$3FFF
  D142: 10 2D FE D3     LBLT   $D019
  D146: E6 6E           LDB    14,S
  D148: 86 02           LDA    #$02
  D14A: 3D              MUL
  D14B: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D14E: 30 8B           LEAX   D,X
  D150: 1F 13           TFR    X,U
  D152: EC C4           LDD    ,U
  D154: 8A 00           ORA    #$00
  D156: CA 02           ORB    #$02
  D158: ED C4           STD    ,U
  D15A: CC 00 09        LDD    #$0009
  D15D: FD 42 2E        STD    $422E
  D160: E6 6E           LDB    14,S
  D162: 4F              CLRA
  D163: FD 3C 7E        STD    $3C7E
  D166: EC E8 11        LDD    17,S
  D169: FD 41 D9        STD    $41D9
  D16C: EC E4           LDD    ,S
  D16E: FD 3F C1        STD    $3FC1
  D171: EC 62           LDD    2,S
  D173: FD 41 74        STD    $4174
  D176: 5F              CLRB
  D177: 4F              CLRA
  D178: 32 6F           LEAS   15,S
  D17A: 39              RTS
  D17B: 16 FE 9B        LBRA   $D019
  D17E: EC 6C           LDD    12,S
  D180: 27 13           BEQ    $D195
  D182: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  D185: 34 06           PSHS   A,B
  D187: 34 40           PSHS   U
  D189: EC 6E           LDD    14,S
  D18B: EE 6C           LDU    12,S
  D18D: BD EF DB        JSR    $EFDB                ; -> crt_b0_EFDB
  D190: ED E8 11        STD    17,S
  D193: 20 2C           BRA    $D1C1
  D195: EC 66           LDD    6,S
  D197: BD E8 04        JSR    $E804                ; -> b0_sub_E804
  D19A: 34 06           PSHS   A,B
  D19C: EC 66           LDD    6,S
  D19E: BD E8 04        JSR    $E804                ; -> b0_sub_E804
  D1A1: 10 A3 E1        CMPD   ,S++
  D1A4: 2F 1B           BLE    $D1C1
  D1A6: EC 66           LDD    6,S
  D1A8: 10 83 00 00     CMPD   #$0000
  D1AC: 2F 0A           BLE    $D1B8
  D1AE: 6C E8 12        INC    18,S
  D1B1: 26 03           BNE    $D1B6
  D1B3: 6C E8 11        INC    17,S
  D1B6: 20 09           BRA    $D1C1
  D1B8: EC E8 11        LDD    17,S
  D1BB: 83 00 01        SUBD   #$0001
  D1BE: ED E8 11        STD    17,S
  D1C1: EC E8 11        LDD    17,S
  D1C4: 32 6F           LEAS   15,S
  D1C6: 39              RTS

; -------------------------------------------------------------------------
; cal_part3_oscor_zero @ $D1C7: Calibration Part 3: Offset Correction zero table (6 ranges x2/x20)
; -------------------------------------------------------------------------
cal_part3_oscor_zero:
  D1C7: 34 04           PSHS   B
  D1C9: 32 7C           LEAS   -4,S
  D1CB: E6 64           LDB    4,S
  D1CD: 4F              CLRA
  D1CE: 17 02 9C        LBSR   $D46D                ; -> b0_sub_D46D
  D1D1: C6 40           LDB    #$40
  D1D3: A6 64           LDA    4,S
  D1D5: 27 04           BEQ    $D1DB
  D1D7: 58              ASLB
  D1D8: 4A              DECA
  D1D9: 26 FC           BNE    $D1D7
  D1DB: E7 62           STB    2,S
  D1DD: E6 64           LDB    4,S
  D1DF: 4F              CLRA
  D1E0: 8E 42 0C        LDX    #$420C
  D1E3: E6 8B           LDB    D,X
  D1E5: C1 04           CMPB   #$04
  D1E7: 10 22 02 69     LBHI   $D454
  D1EB: 4F              CLRA
  D1EC: 8E D1 F3        LDX    #$D1F3
  D1EF: 58              ASLB
  D1F0: 49              ROLA
  D1F1: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $D1F3 (5 entries) ---
  D1F3: D1 FD           FDB    $D1FD                ; case 0 -> $D1FD
  D1F5: D2 35           FDB    $D235                ; case 1 -> $D235
  D1F7: D3 6A           FDB    $D36A                ; case 2 -> $D36A
  D1F9: D2 35           FDB    $D235                ; case 3 -> $D235
  D1FB: D3 6A           FDB    $D36A                ; case 4 -> $D36A
  D1FD: E6 64           LDB    4,S
  D1FF: 86 02           LDA    #$02
  D201: 3D              MUL
  D202: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D205: 30 8B           LEAX   D,X
  D207: 1F 13           TFR    X,U
  D209: EC C4           LDD    ,U
  D20B: 84 FF           ANDA   #$FF
  D20D: C4 FB           ANDB   #$FB
  D20F: ED C4           STD    ,U
  D211: E6 64           LDB    4,S
  D213: 4F              CLRA
  D214: 8E 41 A6        LDX    #$41A6
  D217: 30 8B           LEAX   D,X
  D219: 34 10           PSHS   X
  D21B: E6 66           LDB    6,S
  D21D: 4F              CLRA
  D21E: 8E 3C 48        LDX    #$3C48
  D221: 30 8B           LEAX   D,X
  D223: 6F 84           CLR    ,X
  D225: 5F              CLRB
  D226: E7 F1           STB    [,S++]
  D228: E6 64           LDB    4,S
  D22A: 4F              CLRA
  D22B: 8E 42 0C        LDX    #$420C
  D22E: 30 8B           LEAX   D,X
  D230: 6C 84           INC    ,X
  D232: 16 02 35        LBRA   $D46A
  D235: E6 64           LDB    4,S
  D237: 4F              CLRA
  D238: 8E 42 0C        LDX    #$420C
  D23B: E6 8B           LDB    D,X
  D23D: C1 01           CMPB   #$01
  D23F: 26 49           BNE    $D28A
  D241: E6 9F F3 3E     LDB    [$F33E]
  D245: EA 62           ORB    2,S
  D247: E7 9F F3 3E     STB    [$F33E]
  D24B: E6 64           LDB    4,S
  D24D: 86 02           LDA    #$02
  D24F: 3D              MUL
  D250: 8E 41 C8        LDX    #$41C8
  D253: EC 8B           LDD    D,X
  D255: 34 06           PSHS   A,B
  D257: E6 66           LDB    6,S
  D259: 4F              CLRA
  D25A: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D25D: 32 62           LEAS   2,S
  D25F: C6 08           LDB    #$08
  D261: E7 61           STB    1,S
  D263: E6 64           LDB    4,S
  D265: 4F              CLRA
  D266: 8E 41 FC        LDX    #$41FC
  D269: 30 8B           LEAX   D,X
  D26B: 34 10           PSHS   X
  D26D: E6 66           LDB    6,S
  D26F: 86 06           LDA    #$06
  D271: 3D              MUL
  D272: C3 42 6D        ADDD   #$426D
  D275: 34 06           PSHS   A,B
  D277: E6 68           LDB    8,S
  D279: 4F              CLRA
  D27A: 8E 41 A6        LDX    #$41A6
  D27D: E6 8B           LDB    D,X
  D27F: 4F              CLRA
  D280: E3 E1           ADDD   ,S++
  D282: 1F 01           TFR    D,X
  D284: E6 84           LDB    ,X
  D286: E7 F1           STB    [,S++]
  D288: 20 4C           BRA    $D2D6
  D28A: E6 62           LDB    2,S
  D28C: 53              COMB
  D28D: 34 04           PSHS   B
  D28F: E6 9F F3 3E     LDB    [$F33E]
  D293: E4 E0           ANDB   ,S+
  D295: E7 9F F3 3E     STB    [$F33E]
  D299: E6 64           LDB    4,S
  D29B: 86 02           LDA    #$02
  D29D: 3D              MUL
  D29E: 8E 3D 70        LDX    #$3D70
  D2A1: EC 8B           LDD    D,X
  D2A3: 34 06           PSHS   A,B
  D2A5: E6 66           LDB    6,S
  D2A7: 4F              CLRA
  D2A8: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D2AB: 32 62           LEAS   2,S
  D2AD: C6 20           LDB    #$20
  D2AF: E7 61           STB    1,S
  D2B1: E6 64           LDB    4,S
  D2B3: 4F              CLRA
  D2B4: 8E 41 FC        LDX    #$41FC
  D2B7: 30 8B           LEAX   D,X
  D2B9: 34 10           PSHS   X
  D2BB: E6 66           LDB    6,S
  D2BD: 86 06           LDA    #$06
  D2BF: 3D              MUL
  D2C0: C3 41 78        ADDD   #$4178
  D2C3: 34 06           PSHS   A,B
  D2C5: E6 68           LDB    8,S
  D2C7: 4F              CLRA
  D2C8: 8E 41 A6        LDX    #$41A6
  D2CB: E6 8B           LDB    D,X
  D2CD: 4F              CLRA
  D2CE: E3 E1           ADDD   ,S++
  D2D0: 1F 01           TFR    D,X
  D2D2: E6 84           LDB    ,X
  D2D4: E7 F1           STB    [,S++]
  D2D6: CC 00 2E        LDD    #$002E
  D2D9: 17 0C 5C        LBSR   $DF38                ; -> b0_sub_DF38
  D2DC: E6 64           LDB    4,S
  D2DE: 4F              CLRA
  D2DF: BE F3 58        LDX    $F358
  D2E2: 30 8B           LEAX   D,X
  D2E4: 34 10           PSHS   X
  D2E6: E6 66           LDB    6,S
  D2E8: 4F              CLRA
  D2E9: 8E 41 FC        LDX    #$41FC
  D2EC: E6 8B           LDB    D,X
  D2EE: E7 F1           STB    [,S++]
  D2F0: E6 61           LDB    1,S
  D2F2: 4F              CLRA
  D2F3: 34 06           PSHS   A,B
  D2F5: E6 66           LDB    6,S
  D2F7: 4F              CLRA
  D2F8: 17 0B 6E        LBSR   $DE69                ; -> b0_sub_DE69
  D2FB: 32 62           LEAS   2,S
  D2FD: E7 E4           STB    ,S
  D2FF: C1 7E           CMPB   #$7E
  D301: 25 18           BCS    $D31B
  D303: C1 82           CMPB   #$82
  D305: 23 02           BLS    $D309
  D307: 20 12           BRA    $D31B
  D309: E6 64           LDB    4,S
  D30B: 4F              CLRA
  D30C: 8E 41 FC        LDX    #$41FC
  D30F: 30 8B           LEAX   D,X
  D311: 1F 13           TFR    X,U
  D313: E6 C4           LDB    ,U
  D315: CB 06           ADDB   #$06
  D317: E7 C4           STB    ,U
  D319: 20 C1           BRA    $D2DC
  D31B: E6 E4           LDB    ,S
  D31D: C1 80           CMPB   #$80
  D31F: 24 11           BCC    $D332
  D321: E6 64           LDB    4,S
  D323: 86 02           LDA    #$02
  D325: 3D              MUL
  D326: 8E 42 22        LDX    #$4222               ; CAL_OSCOR_CFG_ARR
  D329: 30 8B           LEAX   D,X
  D32B: CC FF FF        LDD    #$FFFF
  D32E: ED 84           STD    ,X
  D330: 20 0F           BRA    $D341
  D332: E6 64           LDB    4,S
  D334: 86 02           LDA    #$02
  D336: 3D              MUL
  D337: 8E 42 22        LDX    #$4222               ; CAL_OSCOR_CFG_ARR
  D33A: 30 8B           LEAX   D,X
  D33C: CC 00 01        LDD    #$0001
  D33F: ED 84           STD    ,X
  D341: E6 64           LDB    4,S
  D343: 86 02           LDA    #$02
  D345: 3D              MUL
  D346: 8E 41 EB        LDX    #$41EB
  D349: 30 8B           LEAX   D,X
  D34B: 34 10           PSHS   X
  D34D: E6 66           LDB    6,S
  D34F: 86 02           LDA    #$02
  D351: 3D              MUL
  D352: 8E 41 70        LDX    #$4170
  D355: 30 8B           LEAX   D,X
  D357: 5F              CLRB
  D358: 4F              CLRA
  D359: ED 84           STD    ,X
  D35B: ED F1           STD    [,S++]
  D35D: E6 64           LDB    4,S
  D35F: 4F              CLRA
  D360: 8E 42 0C        LDX    #$420C
  D363: 30 8B           LEAX   D,X
  D365: 6C 84           INC    ,X
  D367: 16 01 00        LBRA   $D46A
  D36A: E6 64           LDB    4,S
  D36C: 4F              CLRA
  D36D: 8E 42 0C        LDX    #$420C
  D370: E6 8B           LDB    D,X
  D372: C1 02           CMPB   #$02
  D374: 26 24           BNE    $D39A
  D376: E6 9F F3 3E     LDB    [$F33E]
  D37A: EA 62           ORB    2,S
  D37C: E7 9F F3 3E     STB    [$F33E]
  D380: E6 64           LDB    4,S
  D382: 86 02           LDA    #$02
  D384: 3D              MUL
  D385: 8E 41 C8        LDX    #$41C8
  D388: EC 8B           LDD    D,X
  D38A: 34 06           PSHS   A,B
  D38C: E6 66           LDB    6,S
  D38E: 4F              CLRA
  D38F: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D392: 32 62           LEAS   2,S
  D394: C6 08           LDB    #$08
  D396: E7 61           STB    1,S
  D398: 20 27           BRA    $D3C1
  D39A: E6 62           LDB    2,S
  D39C: 53              COMB
  D39D: 34 04           PSHS   B
  D39F: E6 9F F3 3E     LDB    [$F33E]
  D3A3: E4 E0           ANDB   ,S+
  D3A5: E7 9F F3 3E     STB    [$F33E]
  D3A9: E6 64           LDB    4,S
  D3AB: 86 02           LDA    #$02
  D3AD: 3D              MUL
  D3AE: 8E 3D 70        LDX    #$3D70
  D3B1: EC 8B           LDD    D,X
  D3B3: 34 06           PSHS   A,B
  D3B5: E6 66           LDB    6,S
  D3B7: 4F              CLRA
  D3B8: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D3BB: 32 62           LEAS   2,S
  D3BD: C6 20           LDB    #$20
  D3BF: E7 61           STB    1,S
  D3C1: CC 00 2E        LDD    #$002E
  D3C4: 17 0B 71        LBSR   $DF38                ; -> b0_sub_DF38
  D3C7: E6 61           LDB    1,S
  D3C9: 4F              CLRA
  D3CA: 34 06           PSHS   A,B
  D3CC: E6 66           LDB    6,S
  D3CE: 4F              CLRA
  D3CF: 17 00 F6        LBSR   $D4C8                ; -> cal_part4_net_gain
  D3D2: 32 62           LEAS   2,S
  D3D4: 10 83 00 01     CMPD   #$0001
  D3D8: 10 26 00 8E     LBNE   $D46A
  D3DC: E6 64           LDB    4,S
  D3DE: 4F              CLRA
  D3DF: 8E 41 A6        LDX    #$41A6
  D3E2: 30 8B           LEAX   D,X
  D3E4: 6C 84           INC    ,X
  D3E6: E6 84           LDB    ,X
  D3E8: E7 63           STB    3,S
  D3EA: E6 64           LDB    4,S
  D3EC: 4F              CLRA
  D3ED: 8E 3C 48        LDX    #$3C48
  D3F0: 30 8B           LEAX   D,X
  D3F2: 6F 84           CLR    ,X
  D3F4: E6 64           LDB    4,S
  D3F6: 86 02           LDA    #$02
  D3F8: 3D              MUL
  D3F9: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D3FC: EC 8B           LDD    D,X
  D3FE: 84 00           ANDA   #$00
  D400: C4 04           ANDB   #$04
  D402: ED 7E           STD    -2,S
  D404: 26 10           BNE    $D416
  D406: E6 63           LDB    3,S
  D408: C1 06           CMPB   #$06
  D40A: 26 20           BNE    $D42C
  D40C: E6 9F F3 3E     LDB    [$F33E]
  D410: E4 62           ANDB   2,S
  D412: C1 00           CMPB   #$00
  D414: 26 16           BNE    $D42C
  D416: E6 64           LDB    4,S
  D418: 4F              CLRA
  D419: 8E 42 0C        LDX    #$420C
  D41C: 30 8B           LEAX   D,X
  D41E: 6F 84           CLR    ,X
  D420: E6 64           LDB    4,S
  D422: 4F              CLRA
  D423: 8E 41 A6        LDX    #$41A6
  D426: 30 8B           LEAX   D,X
  D428: 6F 84           CLR    ,X
  D42A: 20 3E           BRA    $D46A
  D42C: E6 63           LDB    3,S
  D42E: C1 06           CMPB   #$06
  D430: 26 16           BNE    $D448
  D432: E6 64           LDB    4,S
  D434: 4F              CLRA
  D435: 8E 42 0C        LDX    #$420C
  D438: 30 8B           LEAX   D,X
  D43A: 6C 84           INC    ,X
  D43C: E6 64           LDB    4,S
  D43E: 4F              CLRA
  D43F: 8E 41 A6        LDX    #$41A6
  D442: 30 8B           LEAX   D,X
  D444: 6F 84           CLR    ,X
  D446: 20 22           BRA    $D46A
  D448: E6 64           LDB    4,S
  D44A: 4F              CLRA
  D44B: 8E 42 0C        LDX    #$420C
  D44E: 30 8B           LEAX   D,X
  D450: 6A 84           DEC    ,X
  D452: 20 16           BRA    $D46A
  D454: E6 64           LDB    4,S
  D456: 4F              CLRA
  D457: 8E 42 0C        LDX    #$420C
  D45A: 30 8B           LEAX   D,X
  D45C: 6F 84           CLR    ,X
  D45E: E6 64           LDB    4,S
  D460: 4F              CLRA
  D461: 8E 41 A6        LDX    #$41A6
  D464: 30 8B           LEAX   D,X
  D466: 6F 84           CLR    ,X
  D468: 20 00           BRA    $D46A
  D46A: 32 65           LEAS   5,S
  D46C: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_D46D @ $D46D: Bank 0 subroutine @ $D46D
; -------------------------------------------------------------------------
b0_sub_D46D:
  D46D: 34 04           PSHS   B
  D46F: E6 E4           LDB    ,S
  D471: 86 02           LDA    #$02
  D473: 3D              MUL
  D474: BE F3 5A        LDX    $F35A
  D477: 30 8B           LEAX   D,X
  D479: 34 10           PSHS   X
  D47B: E6 62           LDB    2,S
  D47D: 4F              CLRA
  D47E: 8E 41 A6        LDX    #$41A6
  D481: E6 8B           LDB    D,X
  D483: 86 02           LDA    #$02
  D485: 3D              MUL
  D486: 8E F3 12        LDX    #$F312
  D489: EC 8B           LDD    D,X
  D48B: ED F1           STD    [,S++]
  D48D: CC 00 07        LDD    #$0007
  D490: 34 06           PSHS   A,B
  D492: 5F              CLRB
  D493: 4F              CLRA
  D494: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  D497: 32 62           LEAS   2,S
  D499: CC 00 07        LDD    #$0007
  D49C: 34 06           PSHS   A,B
  D49E: CC 00 01        LDD    #$0001
  D4A1: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  D4A4: 32 62           LEAS   2,S
  D4A6: CC 00 01        LDD    #$0001
  D4A9: 34 06           PSHS   A,B
  D4AB: C6 08           LDB    #$08
  D4AD: A6 62           LDA    2,S
  D4AF: 27 04           BEQ    $D4B5
  D4B1: 54              LSRB
  D4B2: 4A              DECA
  D4B3: 26 FC           BNE    $D4B1
  D4B5: 4F              CLRA
  D4B6: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  D4B9: 32 62           LEAS   2,S
  D4BB: E6 9F F3 38     LDB    [$F338]
  D4BF: C4 FD           ANDB   #$FD
  D4C1: E7 9F F3 38     STB    [$F338]
  D4C5: 32 61           LEAS   1,S
  D4C7: 39              RTS

; -------------------------------------------------------------------------
; cal_part4_net_gain @ $D4C8: Calibration Part 4: Net Gain calibration (4 stages x2/x20)
; -------------------------------------------------------------------------
cal_part4_net_gain:
  D4C8: 34 04           PSHS   B
  D4CA: 32 7D           LEAS   -3,S
  D4CC: E6 63           LDB    3,S
  D4CE: 86 02           LDA    #$02
  D4D0: 3D              MUL
  D4D1: 8E 42 22        LDX    #$4222               ; CAL_OSCOR_CFG_ARR
  D4D4: EC 8B           LDD    D,X
  D4D6: 34 04           PSHS   B
  D4D8: E6 64           LDB    4,S
  D4DA: 4F              CLRA
  D4DB: 8E 41 FC        LDX    #$41FC
  D4DE: 30 8B           LEAX   D,X
  D4E0: 1F 13           TFR    X,U
  D4E2: E6 C4           LDB    ,U
  D4E4: EB E0           ADDB   ,S+
  D4E6: E7 C4           STB    ,U
  D4E8: E6 63           LDB    3,S
  D4EA: 4F              CLRA
  D4EB: 8E 41 FC        LDX    #$41FC
  D4EE: E6 8B           LDB    D,X
  D4F0: E7 E4           STB    ,S
  D4F2: C1 00           CMPB   #$00
  D4F4: 27 04           BEQ    $D4FA
  D4F6: C1 FF           CMPB   #$FF
  D4F8: 26 5F           BNE    $D559
  D4FA: E6 63           LDB    3,S
  D4FC: 4F              CLRA
  D4FD: 8E 3C 48        LDX    #$3C48
  D500: 30 8B           LEAX   D,X
  D502: 6C 84           INC    ,X
  D504: E6 84           LDB    ,X
  D506: C1 03           CMPB   #$03
  D508: 25 40           BCS    $D54A
  D50A: E6 63           LDB    3,S
  D50C: 86 02           LDA    #$02
  D50E: 3D              MUL
  D50F: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D512: 30 8B           LEAX   D,X
  D514: 1F 13           TFR    X,U
  D516: EC C4           LDD    ,U
  D518: 8A 00           ORA    #$00
  D51A: CA 04           ORB    #$04
  D51C: ED C4           STD    ,U
  D51E: CC 00 10        LDD    #$0010
  D521: FD 42 2E        STD    $422E
  D524: E6 63           LDB    3,S
  D526: 4F              CLRA
  D527: FD 3C 7E        STD    $3C7E
  D52A: E6 E4           LDB    ,S
  D52C: 4F              CLRA
  D52D: FD 41 D9        STD    $41D9
  D530: EC 61           LDD    1,S
  D532: FD 41 D5        STD    $41D5
  D535: E6 63           LDB    3,S
  D537: 86 02           LDA    #$02
  D539: 3D              MUL
  D53A: 8E 41 70        LDX    #$4170
  D53D: EC 8B           LDD    D,X
  D53F: FD 42 1E        STD    $421E
  D542: CC 00 01        LDD    #$0001
  D545: 32 64           LEAS   4,S
  D547: 39              RTS
  D548: 20 0F           BRA    $D559
  D54A: E6 63           LDB    3,S
  D54C: 4F              CLRA
  D54D: 8E 42 0C        LDX    #$420C
  D550: 30 8B           LEAX   D,X
  D552: 6A 84           DEC    ,X
  D554: 5F              CLRB
  D555: 4F              CLRA
  D556: 32 64           LEAS   4,S
  D558: 39              RTS
  D559: E6 63           LDB    3,S
  D55B: 4F              CLRA
  D55C: BE F3 58        LDX    $F358
  D55F: 30 8B           LEAX   D,X
  D561: E6 E4           LDB    ,S
  D563: E7 84           STB    ,X
  D565: E6 67           LDB    7,S
  D567: 4F              CLRA
  D568: 34 06           PSHS   A,B
  D56A: E6 65           LDB    5,S
  D56C: 4F              CLRA
  D56D: 17 08 F9        LBSR   $DE69                ; -> b0_sub_DE69
  D570: 32 62           LEAS   2,S
  D572: ED 61           STD    1,S
  D574: 10 83 00 00     CMPD   #$0000
  D578: 27 06           BEQ    $D580
  D57A: 10 83 00 FF     CMPD   #$00FF
  D57E: 26 5F           BNE    $D5DF
  D580: E6 63           LDB    3,S
  D582: 4F              CLRA
  D583: 8E 3C 48        LDX    #$3C48
  D586: 30 8B           LEAX   D,X
  D588: 6C 84           INC    ,X
  D58A: E6 84           LDB    ,X
  D58C: C1 03           CMPB   #$03
  D58E: 25 40           BCS    $D5D0
  D590: E6 63           LDB    3,S
  D592: 86 02           LDA    #$02
  D594: 3D              MUL
  D595: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D598: 30 8B           LEAX   D,X
  D59A: 1F 13           TFR    X,U
  D59C: EC C4           LDD    ,U
  D59E: 8A 00           ORA    #$00
  D5A0: CA 04           ORB    #$04
  D5A2: ED C4           STD    ,U
  D5A4: CC 00 11        LDD    #$0011
  D5A7: FD 42 2E        STD    $422E
  D5AA: E6 63           LDB    3,S
  D5AC: 4F              CLRA
  D5AD: FD 3C 7E        STD    $3C7E
  D5B0: E6 E4           LDB    ,S
  D5B2: 4F              CLRA
  D5B3: FD 41 D9        STD    $41D9
  D5B6: EC 61           LDD    1,S
  D5B8: FD 41 D5        STD    $41D5
  D5BB: E6 63           LDB    3,S
  D5BD: 86 02           LDA    #$02
  D5BF: 3D              MUL
  D5C0: 8E 41 70        LDX    #$4170
  D5C3: EC 8B           LDD    D,X
  D5C5: FD 42 1E        STD    $421E
  D5C8: CC 00 01        LDD    #$0001
  D5CB: 32 64           LEAS   4,S
  D5CD: 39              RTS
  D5CE: 20 0F           BRA    $D5DF
  D5D0: E6 63           LDB    3,S
  D5D2: 4F              CLRA
  D5D3: 8E 42 0C        LDX    #$420C
  D5D6: 30 8B           LEAX   D,X
  D5D8: 6A 84           DEC    ,X
  D5DA: 5F              CLRB
  D5DB: 4F              CLRA
  D5DC: 32 64           LEAS   4,S
  D5DE: 39              RTS
  D5DF: EC 61           LDD    1,S
  D5E1: 10 83 00 7F     CMPD   #$007F
  D5E5: 2D 08           BLT    $D5EF
  D5E7: 10 83 00 81     CMPD   #$0081
  D5EB: 10 2F 00 8D     LBLE   $D67C
  D5EF: E6 63           LDB    3,S
  D5F1: 86 02           LDA    #$02
  D5F3: 3D              MUL
  D5F4: 8E 41 70        LDX    #$4170
  D5F7: EC 8B           LDD    D,X
  D5F9: 10 83 00 02     CMPD   #$0002
  D5FD: 23 7D           BLS    $D67C
  D5FF: C6 40           LDB    #$40
  D601: A6 63           LDA    3,S
  D603: 27 04           BEQ    $D609
  D605: 58              ASLB
  D606: 4A              DECA
  D607: 26 FC           BNE    $D605
  D609: E4 9F F3 3E     ANDB   [$F33E]
  D60D: 5D              TSTB
  D60E: 27 34           BEQ    $D644
  D610: E6 63           LDB    3,S
  D612: 86 06           LDA    #$06
  D614: 3D              MUL
  D615: C3 41 F0        ADDD   #$41F0
  D618: 34 06           PSHS   A,B
  D61A: E6 65           LDB    5,S
  D61C: 4F              CLRA
  D61D: 8E 41 A6        LDX    #$41A6
  D620: E6 8B           LDB    D,X
  D622: 4F              CLRA
  D623: E3 E1           ADDD   ,S++
  D625: 34 06           PSHS   A,B
  D627: E6 65           LDB    5,S
  D629: 86 02           LDA    #$02
  D62B: 3D              MUL
  D62C: 8E 41 EB        LDX    #$41EB
  D62F: EC 8B           LDD    D,X
  D631: 34 06           PSHS   A,B
  D633: E6 67           LDB    7,S
  D635: 86 02           LDA    #$02
  D637: 3D              MUL
  D638: 8E 41 70        LDX    #$4170
  D63B: EC 8B           LDD    D,X
  D63D: BD F2 39        JSR    $F239                ; -> crt_b0_F239
  D640: E7 F1           STB    [,S++]
  D642: 20 32           BRA    $D676
  D644: E6 63           LDB    3,S
  D646: 86 06           LDA    #$06
  D648: 3D              MUL
  D649: C3 40 C0        ADDD   #$40C0
  D64C: 34 06           PSHS   A,B
  D64E: E6 65           LDB    5,S
  D650: 4F              CLRA
  D651: 8E 41 A6        LDX    #$41A6
  D654: E6 8B           LDB    D,X
  D656: 4F              CLRA
  D657: E3 E1           ADDD   ,S++
  D659: 34 06           PSHS   A,B
  D65B: E6 65           LDB    5,S
  D65D: 86 02           LDA    #$02
  D65F: 3D              MUL
  D660: 8E 41 EB        LDX    #$41EB
  D663: EC 8B           LDD    D,X
  D665: 34 06           PSHS   A,B
  D667: E6 67           LDB    7,S
  D669: 86 02           LDA    #$02
  D66B: 3D              MUL
  D66C: 8E 41 70        LDX    #$4170
  D66F: EC 8B           LDD    D,X
  D671: BD F2 39        JSR    $F239                ; -> crt_b0_F239
  D674: E7 F1           STB    [,S++]
  D676: CC 00 01        LDD    #$0001
  D679: 32 64           LEAS   4,S
  D67B: 39              RTS
  D67C: EC 61           LDD    1,S
  D67E: 10 83 00 7F     CMPD   #$007F
  D682: 2D 30           BLT    $D6B4
  D684: 10 83 00 81     CMPD   #$0081
  D688: 2E 2A           BGT    $D6B4
  D68A: E6 E4           LDB    ,S
  D68C: 4F              CLRA
  D68D: 34 06           PSHS   A,B
  D68F: E6 65           LDB    5,S
  D691: 86 02           LDA    #$02
  D693: 3D              MUL
  D694: 8E 41 EB        LDX    #$41EB
  D697: 30 8B           LEAX   D,X
  D699: 1F 13           TFR    X,U
  D69B: EC C4           LDD    ,U
  D69D: E3 E1           ADDD   ,S++
  D69F: ED C4           STD    ,U
  D6A1: E6 63           LDB    3,S
  D6A3: 86 02           LDA    #$02
  D6A5: 3D              MUL
  D6A6: 8E 41 70        LDX    #$4170
  D6A9: 30 8B           LEAX   D,X
  D6AB: 1F 13           TFR    X,U
  D6AD: EC C4           LDD    ,U
  D6AF: C3 00 01        ADDD   #$0001
  D6B2: ED C4           STD    ,U
  D6B4: 5F              CLRB
  D6B5: 4F              CLRA
  D6B6: 32 64           LEAS   4,S
  D6B8: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_D6B9 @ $D6B9: Bank 0 subroutine @ $D6B9
; -------------------------------------------------------------------------
b0_sub_D6B9:
  D6B9: 34 04           PSHS   B
  D6BB: 32 7A           LEAS   -6,S
  D6BD: E6 66           LDB    6,S
  D6BF: 4F              CLRA
  D6C0: 17 FD AA        LBSR   $D46D                ; -> b0_sub_D46D
  D6C3: C6 40           LDB    #$40
  D6C5: A6 66           LDA    6,S
  D6C7: 27 04           BEQ    $D6CD
  D6C9: 58              ASLB
  D6CA: 4A              DECA
  D6CB: 26 FC           BNE    $D6C9
  D6CD: E7 61           STB    1,S
  D6CF: E6 66           LDB    6,S
  D6D1: 86 02           LDA    #$02
  D6D3: 3D              MUL
  D6D4: 8E 42 06        LDX    #$4206
  D6D7: EC 8B           LDD    D,X
  D6D9: ED 62           STD    2,S
  D6DB: E6 66           LDB    6,S
  D6DD: 86 02           LDA    #$02
  D6DF: 3D              MUL
  D6E0: 8E 40 CC        LDX    #$40CC
  D6E3: EC 8B           LDD    D,X
  D6E5: ED 64           STD    4,S
  D6E7: E6 66           LDB    6,S
  D6E9: 86 02           LDA    #$02
  D6EB: 3D              MUL
  D6EC: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D6EF: 30 8B           LEAX   D,X
  D6F1: 1F 13           TFR    X,U
  D6F3: EC C4           LDD    ,U
  D6F5: 84 FF           ANDA   #$FF
  D6F7: C4 FB           ANDB   #$FB
  D6F9: ED C4           STD    ,U
  D6FB: C6 08           LDB    #$08
  D6FD: E7 E4           STB    ,S
  D6FF: E6 66           LDB    6,S
  D701: 4F              CLRA
  D702: 8E 41 A6        LDX    #$41A6
  D705: 30 8B           LEAX   D,X
  D707: 6F 84           CLR    ,X
  D709: 16 00 A7        LBRA   $D7B3
  D70C: E6 66           LDB    6,S
  D70E: 86 02           LDA    #$02
  D710: 3D              MUL
  D711: BE F3 5A        LDX    $F35A
  D714: 30 8B           LEAX   D,X
  D716: 34 10           PSHS   X
  D718: E6 68           LDB    8,S
  D71A: 4F              CLRA
  D71B: 8E 41 A6        LDX    #$41A6
  D71E: E6 8B           LDB    D,X
  D720: 86 02           LDA    #$02
  D722: 3D              MUL
  D723: 8E F3 12        LDX    #$F312
  D726: EC 8B           LDD    D,X
  D728: ED F1           STD    [,S++]
  D72A: E6 9F F3 3E     LDB    [$F33E]
  D72E: EA 61           ORB    1,S
  D730: E7 9F F3 3E     STB    [$F33E]
  D734: EC 62           LDD    2,S
  D736: 34 06           PSHS   A,B
  D738: E6 68           LDB    8,S
  D73A: 4F              CLRA
  D73B: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D73E: 32 62           LEAS   2,S
  D740: CC 00 2E        LDD    #$002E
  D743: 17 07 F2        LBSR   $DF38                ; -> b0_sub_DF38
  D746: E6 E4           LDB    ,S
  D748: 4F              CLRA
  D749: 34 06           PSHS   A,B
  D74B: E6 68           LDB    8,S
  D74D: 4F              CLRA
  D74E: 8D 7E           BSR    $D7CE                ; -> b0_sub_D7CE
  D750: 32 62           LEAS   2,S
  D752: E6 66           LDB    6,S
  D754: 86 02           LDA    #$02
  D756: 3D              MUL
  D757: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D75A: EC 8B           LDD    D,X
  D75C: 84 00           ANDA   #$00
  D75E: C4 04           ANDB   #$04
  D760: ED 7E           STD    -2,S
  D762: 27 02           BEQ    $D766
  D764: 20 5B           BRA    $D7C1
  D766: E6 61           LDB    1,S
  D768: 53              COMB
  D769: 34 04           PSHS   B
  D76B: E6 9F F3 3E     LDB    [$F33E]
  D76F: E4 E0           ANDB   ,S+
  D771: E7 9F F3 3E     STB    [$F33E]
  D775: EC 64           LDD    4,S
  D777: 34 06           PSHS   A,B
  D779: E6 68           LDB    8,S
  D77B: 4F              CLRA
  D77C: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  D77F: 32 62           LEAS   2,S
  D781: CC 00 2E        LDD    #$002E
  D784: 17 07 B1        LBSR   $DF38                ; -> b0_sub_DF38
  D787: E6 E4           LDB    ,S
  D789: 86 04           LDA    #$04
  D78B: 3D              MUL
  D78C: 34 06           PSHS   A,B
  D78E: E6 68           LDB    8,S
  D790: 4F              CLRA
  D791: 8D 3B           BSR    $D7CE                ; -> b0_sub_D7CE
  D793: 32 62           LEAS   2,S
  D795: E6 66           LDB    6,S
  D797: 86 02           LDA    #$02
  D799: 3D              MUL
  D79A: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D79D: EC 8B           LDD    D,X
  D79F: 84 00           ANDA   #$00
  D7A1: C4 04           ANDB   #$04
  D7A3: ED 7E           STD    -2,S
  D7A5: 27 02           BEQ    $D7A9
  D7A7: 20 18           BRA    $D7C1
  D7A9: E6 66           LDB    6,S
  D7AB: 4F              CLRA
  D7AC: 8E 41 A6        LDX    #$41A6
  D7AF: 30 8B           LEAX   D,X
  D7B1: 6C 84           INC    ,X
  D7B3: E6 66           LDB    6,S
  D7B5: 4F              CLRA
  D7B6: 8E 41 A6        LDX    #$41A6
  D7B9: E6 8B           LDB    D,X
  D7BB: C1 06           CMPB   #$06
  D7BD: 10 25 FF 4B     LBCS   $D70C
  D7C1: E6 66           LDB    6,S
  D7C3: 4F              CLRA
  D7C4: 8E 41 A6        LDX    #$41A6
  D7C7: 30 8B           LEAX   D,X
  D7C9: 6F 84           CLR    ,X
  D7CB: 32 67           LEAS   7,S
  D7CD: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_D7CE @ $D7CE: Bank 0 subroutine @ $D7CE
; -------------------------------------------------------------------------
b0_sub_D7CE:
  D7CE: 34 04           PSHS   B
  D7D0: 32 75           LEAS   -11,S
  D7D2: 6F 6A           CLR    10,S
  D7D4: C6 40           LDB    #$40
  D7D6: A6 6B           LDA    11,S
  D7D8: 27 04           BEQ    $D7DE
  D7DA: 58              ASLB
  D7DB: 4A              DECA
  D7DC: 26 FC           BNE    $D7DA
  D7DE: E7 69           STB    9,S
  D7E0: 5F              CLRB
  D7E1: 4F              CLRA
  D7E2: ED 67           STD    7,S
  D7E4: ED 65           STD    5,S
  D7E6: E6 9F F3 3E     LDB    [$F33E]
  D7EA: E4 69           ANDB   9,S
  D7EC: 5D              TSTB
  D7ED: 27 1D           BEQ    $D80C
  D7EF: E6 6B           LDB    11,S
  D7F1: 86 06           LDA    #$06
  D7F3: 3D              MUL
  D7F4: C3 42 6D        ADDD   #$426D
  D7F7: 34 06           PSHS   A,B
  D7F9: E6 6D           LDB    13,S
  D7FB: 4F              CLRA
  D7FC: 8E 41 A6        LDX    #$41A6
  D7FF: E6 8B           LDB    D,X
  D801: 4F              CLRA
  D802: E3 E1           ADDD   ,S++
  D804: 1F 01           TFR    D,X
  D806: E6 84           LDB    ,X
  D808: E7 E4           STB    ,S
  D80A: 20 1B           BRA    $D827
  D80C: E6 6B           LDB    11,S
  D80E: 86 06           LDA    #$06
  D810: 3D              MUL
  D811: C3 41 78        ADDD   #$4178
  D814: 34 06           PSHS   A,B
  D816: E6 6D           LDB    13,S
  D818: 4F              CLRA
  D819: 8E 41 A6        LDX    #$41A6
  D81C: E6 8B           LDB    D,X
  D81E: 4F              CLRA
  D81F: E3 E1           ADDD   ,S++
  D821: 1F 01           TFR    D,X
  D823: E6 84           LDB    ,X
  D825: E7 E4           STB    ,S
  D827: E6 6B           LDB    11,S
  D829: 4F              CLRA
  D82A: BE F3 58        LDX    $F358
  D82D: 30 8B           LEAX   D,X
  D82F: E6 E4           LDB    ,S
  D831: E7 84           STB    ,X
  D833: E6 6F           LDB    15,S
  D835: 4F              CLRA
  D836: 34 06           PSHS   A,B
  D838: E6 6D           LDB    13,S
  D83A: 4F              CLRA
  D83B: 17 06 2B        LBSR   $DE69                ; -> b0_sub_DE69
  D83E: 32 62           LEAS   2,S
  D840: ED 63           STD    3,S
  D842: 10 83 00 7D     CMPD   #$007D
  D846: 2D 06           BLT    $D84E
  D848: 10 83 00 83     CMPD   #$0083
  D84C: 2F 1D           BLE    $D86B
  D84E: EC 63           LDD    3,S
  D850: 58              ASLB
  D851: 49              ROLA
  D852: 58              ASLB
  D853: 49              ROLA
  D854: C3 FE 00        ADDD   #$FE00
  D857: 34 04           PSHS   B
  D859: E6 61           LDB    1,S
  D85B: EB E0           ADDB   ,S+
  D85D: E7 E4           STB    ,S
  D85F: E6 6B           LDB    11,S
  D861: 4F              CLRA
  D862: BE F3 58        LDX    $F358
  D865: 30 8B           LEAX   D,X
  D867: E6 E4           LDB    ,S
  D869: E7 84           STB    ,X
  D86B: E6 6F           LDB    15,S
  D86D: 4F              CLRA
  D86E: 34 06           PSHS   A,B
  D870: E6 6D           LDB    13,S
  D872: 4F              CLRA
  D873: 17 05 F3        LBSR   $DE69                ; -> b0_sub_DE69
  D876: 32 62           LEAS   2,S
  D878: ED 63           STD    3,S
  D87A: 10 83 00 7E     CMPD   #$007E
  D87E: 2D 1C           BLT    $D89C
  D880: 10 83 00 82     CMPD   #$0082
  D884: 2F 02           BLE    $D888
  D886: 20 14           BRA    $D89C
  D888: E6 E4           LDB    ,S
  D88A: CB 06           ADDB   #$06
  D88C: E7 E4           STB    ,S
  D88E: E6 6B           LDB    11,S
  D890: 4F              CLRA
  D891: BE F3 58        LDX    $F358
  D894: 30 8B           LEAX   D,X
  D896: E6 E4           LDB    ,S
  D898: E7 84           STB    ,X
  D89A: 20 CF           BRA    $D86B
  D89C: EC 63           LDD    3,S
  D89E: 10 83 00 80     CMPD   #$0080
  D8A2: 2C 07           BGE    $D8AB
  D8A4: CC FF FF        LDD    #$FFFF
  D8A7: ED 61           STD    1,S
  D8A9: 20 05           BRA    $D8B0
  D8AB: CC 00 01        LDD    #$0001
  D8AE: ED 61           STD    1,S
  D8B0: E6 E4           LDB    ,S
  D8B2: EB 62           ADDB   2,S
  D8B4: E7 E4           STB    ,S
  D8B6: C1 00           CMPB   #$00
  D8B8: 27 04           BEQ    $D8BE
  D8BA: C1 FF           CMPB   #$FF
  D8BC: 26 3F           BNE    $D8FD
  D8BE: 6C 6A           INC    10,S
  D8C0: E6 6A           LDB    10,S
  D8C2: C1 03           CMPB   #$03
  D8C4: 10 25 FF 0C     LBCS   $D7D4
  D8C8: E6 6B           LDB    11,S
  D8CA: 86 02           LDA    #$02
  D8CC: 3D              MUL
  D8CD: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D8D0: 30 8B           LEAX   D,X
  D8D2: 1F 13           TFR    X,U
  D8D4: EC C4           LDD    ,U
  D8D6: 8A 00           ORA    #$00
  D8D8: CA 04           ORB    #$04
  D8DA: ED C4           STD    ,U
  D8DC: CC 00 10        LDD    #$0010
  D8DF: FD 42 2E        STD    $422E
  D8E2: E6 6B           LDB    11,S
  D8E4: 4F              CLRA
  D8E5: FD 3C 7E        STD    $3C7E
  D8E8: E6 E4           LDB    ,S
  D8EA: 4F              CLRA
  D8EB: FD 41 D9        STD    $41D9
  D8EE: EC 63           LDD    3,S
  D8F0: FD 41 D5        STD    $41D5
  D8F3: EC 67           LDD    7,S
  D8F5: FD 42 1E        STD    $421E
  D8F8: 32 6C           LEAS   12,S
  D8FA: 39              RTS
  D8FB: 20 00           BRA    $D8FD
  D8FD: E6 6B           LDB    11,S
  D8FF: 4F              CLRA
  D900: BE F3 58        LDX    $F358
  D903: 30 8B           LEAX   D,X
  D905: E6 E4           LDB    ,S
  D907: E7 84           STB    ,X
  D909: E6 6F           LDB    15,S
  D90B: 4F              CLRA
  D90C: 34 06           PSHS   A,B
  D90E: E6 6D           LDB    13,S
  D910: 4F              CLRA
  D911: 17 05 55        LBSR   $DE69                ; -> b0_sub_DE69
  D914: 32 62           LEAS   2,S
  D916: ED 63           STD    3,S
  D918: 10 83 00 00     CMPD   #$0000
  D91C: 27 06           BEQ    $D924
  D91E: 10 83 00 FF     CMPD   #$00FF
  D922: 26 3F           BNE    $D963
  D924: 6C 6A           INC    10,S
  D926: E6 6A           LDB    10,S
  D928: C1 03           CMPB   #$03
  D92A: 10 25 FE A6     LBCS   $D7D4
  D92E: E6 6B           LDB    11,S
  D930: 86 02           LDA    #$02
  D932: 3D              MUL
  D933: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  D936: 30 8B           LEAX   D,X
  D938: 1F 13           TFR    X,U
  D93A: EC C4           LDD    ,U
  D93C: 8A 00           ORA    #$00
  D93E: CA 04           ORB    #$04
  D940: ED C4           STD    ,U
  D942: CC 00 11        LDD    #$0011
  D945: FD 42 2E        STD    $422E
  D948: E6 6B           LDB    11,S
  D94A: 4F              CLRA
  D94B: FD 3C 7E        STD    $3C7E
  D94E: E6 E4           LDB    ,S
  D950: 4F              CLRA
  D951: FD 41 D9        STD    $41D9
  D954: EC 63           LDD    3,S
  D956: FD 41 D5        STD    $41D5
  D959: EC 67           LDD    7,S
  D95B: FD 42 1E        STD    $421E
  D95E: 32 6C           LEAS   12,S
  D960: 39              RTS
  D961: 20 00           BRA    $D963
  D963: EC 63           LDD    3,S
  D965: 10 83 00 7F     CMPD   #$007F
  D969: 2D 06           BLT    $D971
  D96B: 10 83 00 81     CMPD   #$0081
  D96F: 2F 59           BLE    $D9CA
  D971: EC 67           LDD    7,S
  D973: 10 83 00 02     CMPD   #$0002
  D977: 2F 51           BLE    $D9CA
  D979: E6 9F F3 3E     LDB    [$F33E]
  D97D: E4 69           ANDB   9,S
  D97F: 5D              TSTB
  D980: 27 24           BEQ    $D9A6
  D982: E6 6B           LDB    11,S
  D984: 86 06           LDA    #$06
  D986: 3D              MUL
  D987: C3 42 6D        ADDD   #$426D
  D98A: 34 06           PSHS   A,B
  D98C: E6 6D           LDB    13,S
  D98E: 4F              CLRA
  D98F: 8E 41 A6        LDX    #$41A6
  D992: E6 8B           LDB    D,X
  D994: 4F              CLRA
  D995: E3 E1           ADDD   ,S++
  D997: 34 06           PSHS   A,B
  D999: EC 67           LDD    7,S
  D99B: 34 06           PSHS   A,B
  D99D: EC 6B           LDD    11,S
  D99F: BD F2 2A        JSR    $F22A                ; -> crt_b0_F22A
  D9A2: E7 F1           STB    [,S++]
  D9A4: 20 4A           BRA    $D9F0
  D9A6: E6 6B           LDB    11,S
  D9A8: 86 06           LDA    #$06
  D9AA: 3D              MUL
  D9AB: C3 41 78        ADDD   #$4178
  D9AE: 34 06           PSHS   A,B
  D9B0: E6 6D           LDB    13,S
  D9B2: 4F              CLRA
  D9B3: 8E 41 A6        LDX    #$41A6
  D9B6: E6 8B           LDB    D,X
  D9B8: 4F              CLRA
  D9B9: E3 E1           ADDD   ,S++
  D9BB: 34 06           PSHS   A,B
  D9BD: EC 67           LDD    7,S
  D9BF: 34 06           PSHS   A,B
  D9C1: EC 6B           LDD    11,S
  D9C3: BD F2 2A        JSR    $F22A                ; -> crt_b0_F22A
  D9C6: E7 F1           STB    [,S++]
  D9C8: 20 26           BRA    $D9F0
  D9CA: EC 63           LDD    3,S
  D9CC: 10 83 00 7F     CMPD   #$007F
  D9D0: 10 2D FE DC     LBLT   $D8B0
  D9D4: 10 83 00 81     CMPD   #$0081
  D9D8: 10 2E FE D4     LBGT   $D8B0
  D9DC: E6 E4           LDB    ,S
  D9DE: 4F              CLRA
  D9DF: 34 06           PSHS   A,B
  D9E1: EC 67           LDD    7,S
  D9E3: E3 E1           ADDD   ,S++
  D9E5: ED 65           STD    5,S
  D9E7: 6C 68           INC    8,S
  D9E9: 26 02           BNE    $D9ED
  D9EB: 6C 67           INC    7,S
  D9ED: 16 FE C0        LBRA   $D8B0
  D9F0: 32 6C           LEAS   12,S
  D9F2: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_D9F3 @ $D9F3: Bank 0 subroutine @ $D9F3
; -------------------------------------------------------------------------
b0_sub_D9F3:
  D9F3: 34 04           PSHS   B
  D9F5: 32 79           LEAS   -7,S
  D9F7: E6 67           LDB    7,S
  D9F9: 4F              CLRA
  D9FA: 17 01 E7        LBSR   $DBE4                ; -> b0_sub_DBE4
  D9FD: C6 40           LDB    #$40
  D9FF: A6 67           LDA    7,S
  DA01: 27 04           BEQ    $DA07
  DA03: 58              ASLB
  DA04: 4A              DECA
  DA05: 26 FC           BNE    $DA03
  DA07: E7 E4           STB    ,S
  DA09: E6 67           LDB    7,S
  DA0B: 4F              CLRA
  DA0C: 8E 3F 7A        LDX    #$3F7A
  DA0F: E6 8B           LDB    D,X
  DA11: C1 00           CMPB   #$00
  DA13: 27 0B           BEQ    $DA20
  DA15: C1 01           CMPB   #$01
  DA17: 27 32           BEQ    $DA4B
  DA19: C1 02           CMPB   #$02
  DA1B: 27 2E           BEQ    $DA4B
  DA1D: 16 01 AB        LBRA   $DBCB
  DA20: E6 67           LDB    7,S
  DA22: 86 02           LDA    #$02
  DA24: 3D              MUL
  DA25: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  DA28: 30 8B           LEAX   D,X
  DA2A: 1F 13           TFR    X,U
  DA2C: EC C4           LDD    ,U
  DA2E: 84 FF           ANDA   #$FF
  DA30: C4 F7           ANDB   #$F7
  DA32: ED C4           STD    ,U
  DA34: E6 67           LDB    7,S
  DA36: 4F              CLRA
  DA37: 8E 3D 78        LDX    #$3D78
  DA3A: 30 8B           LEAX   D,X
  DA3C: 6F 84           CLR    ,X
  DA3E: E6 67           LDB    7,S
  DA40: 4F              CLRA
  DA41: 8E 3F 7A        LDX    #$3F7A
  DA44: 30 8B           LEAX   D,X
  DA46: 6C 84           INC    ,X
  DA48: 16 01 96        LBRA   $DBE1
  DA4B: E6 67           LDB    7,S
  DA4D: 4F              CLRA
  DA4E: 8E 3F 7A        LDX    #$3F7A
  DA51: E6 8B           LDB    D,X
  DA53: E7 61           STB    1,S
  DA55: C1 01           CMPB   #$01
  DA57: 26 0C           BNE    $DA65
  DA59: E6 9F F3 3E     LDB    [$F33E]
  DA5D: EA E4           ORB    ,S
  DA5F: E7 9F F3 3E     STB    [$F33E]
  DA63: 20 0F           BRA    $DA74
  DA65: E6 E4           LDB    ,S
  DA67: 53              COMB
  DA68: 34 04           PSHS   B
  DA6A: E6 9F F3 3E     LDB    [$F33E]
  DA6E: E4 E0           ANDB   ,S+
  DA70: E7 9F F3 3E     STB    [$F33E]
  DA74: E6 67           LDB    7,S
  DA76: 4F              CLRA
  DA77: 8E 3D 78        LDX    #$3D78
  DA7A: E6 8B           LDB    D,X
  DA7C: E7 62           STB    2,S
  DA7E: E6 61           LDB    1,S
  DA80: C1 01           CMPB   #$01
  DA82: 26 2B           BNE    $DAAF
  DA84: CC 00 10        LDD    #$0010
  DA87: 34 06           PSHS   A,B
  DA89: E6 64           LDB    4,S
  DA8B: 86 02           LDA    #$02
  DA8D: 3D              MUL
  DA8E: 8E F3 26        LDX    #$F326
  DA91: EC 8B           LDD    D,X
  DA93: 34 06           PSHS   A,B
  DA95: E6 66           LDB    6,S
  DA97: 86 02           LDA    #$02
  DA99: 3D              MUL
  DA9A: 8E F3 1E        LDX    #$F31E
  DA9D: EC 8B           LDD    D,X
  DA9F: 34 06           PSHS   A,B
  DAA1: E6 6D           LDB    13,S
  DAA3: 4F              CLRA
  DAA4: 17 01 A8        LBSR   $DC4F                ; -> b0_sub_DC4F
  DAA7: 32 66           LEAS   6,S
  DAA9: ED 65           STD    5,S
  DAAB: EF 63           STU    3,S
  DAAD: 20 66           BRA    $DB15
  DAAF: E6 62           LDB    2,S
  DAB1: 4F              CLRA
  DAB2: 10 83 00 02     CMPD   #$0002
  DAB6: 27 09           BEQ    $DAC1
  DAB8: E6 62           LDB    2,S
  DABA: 4F              CLRA
  DABB: 10 83 00 03     CMPD   #$0003
  DABF: 26 2B           BNE    $DAEC
  DAC1: CC 01 00        LDD    #$0100
  DAC4: 34 06           PSHS   A,B
  DAC6: E6 64           LDB    4,S
  DAC8: 86 02           LDA    #$02
  DACA: 3D              MUL
  DACB: 8E F3 2E        LDX    #$F32E
  DACE: EC 8B           LDD    D,X
  DAD0: 34 06           PSHS   A,B
  DAD2: E6 66           LDB    6,S
  DAD4: 86 02           LDA    #$02
  DAD6: 3D              MUL
  DAD7: 8E F3 1E        LDX    #$F31E
  DADA: EC 8B           LDD    D,X
  DADC: 34 06           PSHS   A,B
  DADE: E6 6D           LDB    13,S
  DAE0: 4F              CLRA
  DAE1: 17 02 79        LBSR   $DD5D                ; -> b0_sub_DD5D
  DAE4: 32 66           LEAS   6,S
  DAE6: ED 65           STD    5,S
  DAE8: EF 63           STU    3,S
  DAEA: 20 29           BRA    $DB15
  DAEC: CC 00 20        LDD    #$0020
  DAEF: 34 06           PSHS   A,B
  DAF1: E6 64           LDB    4,S
  DAF3: 86 02           LDA    #$02
  DAF5: 3D              MUL
  DAF6: 8E F3 2E        LDX    #$F32E
  DAF9: EC 8B           LDD    D,X
  DAFB: 34 06           PSHS   A,B
  DAFD: E6 66           LDB    6,S
  DAFF: 86 02           LDA    #$02
  DB01: 3D              MUL
  DB02: 8E F3 1E        LDX    #$F31E
  DB05: EC 8B           LDD    D,X
  DB07: 34 06           PSHS   A,B
  DB09: E6 6D           LDB    13,S
  DB0B: 4F              CLRA
  DB0C: 17 01 40        LBSR   $DC4F                ; -> b0_sub_DC4F
  DB0F: 32 66           LEAS   6,S
  DB11: ED 65           STD    5,S
  DB13: EF 63           STU    3,S
  DB15: E6 67           LDB    7,S
  DB17: 86 02           LDA    #$02
  DB19: 3D              MUL
  DB1A: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  DB1D: EC 8B           LDD    D,X
  DB1F: 84 00           ANDA   #$00
  DB21: C4 08           ANDB   #$08
  DB23: 10 83 00 00     CMPD   #$0000
  DB27: 26 42           BNE    $DB6B
  DB29: E6 61           LDB    1,S
  DB2B: C1 01           CMPB   #$01
  DB2D: 26 1F           BNE    $DB4E
  DB2F: E6 62           LDB    2,S
  DB31: 86 04           LDA    #$04
  DB33: 3D              MUL
  DB34: 34 06           PSHS   A,B
  DB36: E6 69           LDB    9,S
  DB38: 86 10           LDA    #$10
  DB3A: 3D              MUL
  DB3B: C3 41 A8        ADDD   #$41A8
  DB3E: E3 E1           ADDD   ,S++
  DB40: 34 06           PSHS   A,B
  DB42: EC 67           LDD    7,S
  DB44: EE 65           LDU    5,S
  DB46: 35 10           PULS   X
  DB48: ED 02           STD    2,X
  DB4A: EF 84           STU    ,X
  DB4C: 20 1D           BRA    $DB6B
  DB4E: E6 62           LDB    2,S
  DB50: 86 04           LDA    #$04
  DB52: 3D              MUL
  DB53: 34 06           PSHS   A,B
  DB55: E6 69           LDB    9,S
  DB57: 86 10           LDA    #$10
  DB59: 3D              MUL
  DB5A: C3 3C F4        ADDD   #$3CF4
  DB5D: E3 E1           ADDD   ,S++
  DB5F: 34 06           PSHS   A,B
  DB61: EC 67           LDD    7,S
  DB63: EE 65           LDU    5,S
  DB65: 35 10           PULS   X
  DB67: ED 02           STD    2,X
  DB69: EF 84           STU    ,X
  DB6B: E6 67           LDB    7,S
  DB6D: 4F              CLRA
  DB6E: 8E 3D 78        LDX    #$3D78
  DB71: 30 8B           LEAX   D,X
  DB73: 6C 84           INC    ,X
  DB75: E6 84           LDB    ,X
  DB77: E7 62           STB    2,S
  DB79: E6 67           LDB    7,S
  DB7B: 86 02           LDA    #$02
  DB7D: 3D              MUL
  DB7E: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  DB81: EC 8B           LDD    D,X
  DB83: 84 00           ANDA   #$00
  DB85: C4 08           ANDB   #$08
  DB87: ED 7E           STD    -2,S
  DB89: 26 0C           BNE    $DB97
  DB8B: E6 62           LDB    2,S
  DB8D: C1 04           CMPB   #$04
  DB8F: 26 1C           BNE    $DBAD
  DB91: E6 61           LDB    1,S
  DB93: C1 01           CMPB   #$01
  DB95: 27 16           BEQ    $DBAD
  DB97: E6 67           LDB    7,S
  DB99: 4F              CLRA
  DB9A: 8E 3F 7A        LDX    #$3F7A
  DB9D: 30 8B           LEAX   D,X
  DB9F: 6F 84           CLR    ,X
  DBA1: E6 67           LDB    7,S
  DBA3: 4F              CLRA
  DBA4: 8E 3D 78        LDX    #$3D78
  DBA7: 30 8B           LEAX   D,X
  DBA9: 6F 84           CLR    ,X
  DBAB: 20 34           BRA    $DBE1
  DBAD: E6 62           LDB    2,S
  DBAF: C1 04           CMPB   #$04
  DBB1: 26 2E           BNE    $DBE1
  DBB3: E6 67           LDB    7,S
  DBB5: 4F              CLRA
  DBB6: 8E 3F 7A        LDX    #$3F7A
  DBB9: 30 8B           LEAX   D,X
  DBBB: 6C 84           INC    ,X
  DBBD: E6 67           LDB    7,S
  DBBF: 4F              CLRA
  DBC0: 8E 3D 78        LDX    #$3D78
  DBC3: 30 8B           LEAX   D,X
  DBC5: 6F 84           CLR    ,X
  DBC7: 20 18           BRA    $DBE1
  DBC9: 20 16           BRA    $DBE1
  DBCB: E6 67           LDB    7,S
  DBCD: 4F              CLRA
  DBCE: 8E 3F 7A        LDX    #$3F7A
  DBD1: 30 8B           LEAX   D,X
  DBD3: 6F 84           CLR    ,X
  DBD5: E6 67           LDB    7,S
  DBD7: 4F              CLRA
  DBD8: 8E 3D 78        LDX    #$3D78
  DBDB: 30 8B           LEAX   D,X
  DBDD: 6F 84           CLR    ,X
  DBDF: 20 00           BRA    $DBE1
  DBE1: 32 68           LEAS   8,S
  DBE3: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_DBE4 @ $DBE4: Bank 0 subroutine @ $DBE4
; -------------------------------------------------------------------------
b0_sub_DBE4:
  DBE4: 34 04           PSHS   B
  DBE6: E6 E4           LDB    ,S
  DBE8: C1 00           CMPB   #$00
  DBEA: 27 06           BEQ    $DBF2
  DBEC: C1 01           CMPB   #$01
  DBEE: 27 11           BEQ    $DC01
  DBF0: 20 1E           BRA    $DC10
  DBF2: CC 00 01        LDD    #$0001
  DBF5: 34 06           PSHS   A,B
  DBF7: CC 00 08        LDD    #$0008
  DBFA: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  DBFD: 32 62           LEAS   2,S
  DBFF: 20 0F           BRA    $DC10
  DC01: CC 00 01        LDD    #$0001
  DC04: 34 06           PSHS   A,B
  DC06: CC 00 04        LDD    #$0004
  DC09: BD AC CA        JSR    $ACCA                ; -> set_acq_ctrl_bits
  DC0C: 32 62           LEAS   2,S
  DC0E: 20 00           BRA    $DC10
  DC10: CC 00 07        LDD    #$0007
  DC13: 34 06           PSHS   A,B
  DC15: 5F              CLRB
  DC16: 4F              CLRA
  DC17: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  DC1A: 32 62           LEAS   2,S
  DC1C: CC 00 07        LDD    #$0007
  DC1F: 34 06           PSHS   A,B
  DC21: CC 00 01        LDD    #$0001
  DC24: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  DC27: 32 62           LEAS   2,S
  DC29: CC 20 00        LDD    #$2000
  DC2C: 34 06           PSHS   A,B
  DC2E: 5F              CLRB
  DC2F: 4F              CLRA
  DC30: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  DC33: 32 62           LEAS   2,S
  DC35: CC 20 00        LDD    #$2000
  DC38: 34 06           PSHS   A,B
  DC3A: CC 00 01        LDD    #$0001
  DC3D: BD AE 8C        JSR    $AE8C                ; -> write_comp_ref_dac
  DC40: 32 62           LEAS   2,S
  DC42: E6 9F F3 38     LDB    [$F338]
  DC46: C4 FD           ANDB   #$FD
  DC48: E7 9F F3 38     STB    [$F338]
  DC4C: 32 61           LEAS   1,S
  DC4E: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_DC4F @ $DC4F: Bank 0 subroutine @ $DC4F
; -------------------------------------------------------------------------
b0_sub_DC4F:
  DC4F: 34 04           PSHS   B
  DC51: 32 7A           LEAS   -6,S
  DC53: E6 66           LDB    6,S
  DC55: 86 02           LDA    #$02
  DC57: 3D              MUL
  DC58: BE F3 5A        LDX    $F35A
  DC5B: 30 8B           LEAX   D,X
  DC5D: EC 69           LDD    9,S
  DC5F: ED 84           STD    ,X
  DC61: C6 40           LDB    #$40
  DC63: A6 66           LDA    6,S
  DC65: 27 04           BEQ    $DC6B
  DC67: 58              ASLB
  DC68: 4A              DECA
  DC69: 26 FC           BNE    $DC67
  DC6B: E4 9F F3 3E     ANDB   [$F33E]
  DC6F: 4F              CLRA
  DC70: 34 06           PSHS   A,B
  DC72: EC 6B           LDD    11,S
  DC74: 34 06           PSHS   A,B
  DC76: E6 6A           LDB    10,S
  DC78: 4F              CLRA
  DC79: BD 94 1A        JSR    $941A                ; -> apply_cal_constants
  DC7C: 32 64           LEAS   4,S
  DC7E: 34 06           PSHS   A,B
  DC80: E6 68           LDB    8,S
  DC82: 4F              CLRA
  DC83: BD AE A9        JSR    $AEA9                ; -> write_dac_mux
  DC86: 32 62           LEAS   2,S
  DC88: EC 6B           LDD    11,S
  DC8A: 58              ASLB
  DC8B: 49              ROLA
  DC8C: 58              ASLB
  DC8D: 49              ROLA
  DC8E: 40              NEGA
  DC8F: 50              NEGB
  DC90: 82 00           SBCA   #$00
  DC92: 34 06           PSHS   A,B
  DC94: E6 68           LDB    8,S
  DC96: 4F              CLRA
  DC97: BD AD FF        JSR    $ADFF                ; -> set_head_strobe_dac
  DC9A: 32 62           LEAS   2,S
  DC9C: CC 00 3E        LDD    #$003E
  DC9F: 17 02 96        LBSR   $DF38                ; -> b0_sub_DF38
  DCA2: EC 6D           LDD    13,S
  DCA4: 34 06           PSHS   A,B
  DCA6: E6 68           LDB    8,S
  DCA8: 4F              CLRA
  DCA9: 17 02 29        LBSR   $DED5                ; -> b0_sub_DED5
  DCAC: 32 62           LEAS   2,S
  DCAE: ED E4           STD    ,S
  DCB0: EC 6B           LDD    11,S
  DCB2: 58              ASLB
  DCB3: 49              ROLA
  DCB4: 58              ASLB
  DCB5: 49              ROLA
  DCB6: 34 06           PSHS   A,B
  DCB8: E6 68           LDB    8,S
  DCBA: 4F              CLRA
  DCBB: BD AD FF        JSR    $ADFF                ; -> set_head_strobe_dac
  DCBE: 32 62           LEAS   2,S
  DCC0: CC 00 3E        LDD    #$003E
  DCC3: 17 02 72        LBSR   $DF38                ; -> b0_sub_DF38
  DCC6: EC 6D           LDD    13,S
  DCC8: 34 06           PSHS   A,B
  DCCA: E6 68           LDB    8,S
  DCCC: 4F              CLRA
  DCCD: 17 02 05        LBSR   $DED5                ; -> b0_sub_DED5
  DCD0: 32 62           LEAS   2,S
  DCD2: ED 62           STD    2,S
  DCD4: EC 6D           LDD    13,S
  DCD6: 34 06           PSHS   A,B
  DCD8: CC 00 FF        LDD    #$00FF
  DCDB: BD F2 B9        JSR    $F2B9                ; -> crt_b0_F2B9
  DCDE: ED 64           STD    4,S
  DCE0: EC E4           LDD    ,S
  DCE2: 27 0E           BEQ    $DCF2
  DCE4: 10 A3 64        CMPD   4,S
  DCE7: 27 09           BEQ    $DCF2
  DCE9: EC 62           LDD    2,S
  DCEB: 27 05           BEQ    $DCF2
  DCED: 10 A3 64        CMPD   4,S
  DCF0: 26 38           BNE    $DD2A
  DCF2: E6 66           LDB    6,S
  DCF4: 86 02           LDA    #$02
  DCF6: 3D              MUL
  DCF7: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  DCFA: 30 8B           LEAX   D,X
  DCFC: 1F 13           TFR    X,U
  DCFE: EC C4           LDD    ,U
  DD00: 8A 00           ORA    #$00
  DD02: CA 08           ORB    #$08
  DD04: ED C4           STD    ,U
  DD06: CC 00 18        LDD    #$0018
  DD09: FD 42 2E        STD    $422E
  DD0C: E6 66           LDB    6,S
  DD0E: 4F              CLRA
  DD0F: FD 3C 7E        STD    $3C7E
  DD12: EC 6B           LDD    11,S
  DD14: FD 41 D9        STD    $41D9
  DD17: EC E4           LDD    ,S
  DD19: FD 3F C1        STD    $3FC1
  DD1C: EC 62           LDD    2,S
  DD1E: FD 41 74        STD    $4174
  DD21: CC 00 00        LDD    #$0000
  DD24: CE 00 00        LDU    #$0000
  DD27: 32 67           LEAS   7,S
  DD29: 39              RTS
  DD2A: EC 6D           LDD    13,S
  DD2C: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  DD2F: 34 06           PSHS   A,B
  DD31: 34 40           PSHS   U
  DD33: EC 6F           LDD    15,S
  DD35: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  DD38: BD ED 7A        JSR    $ED7A                ; -> crt_b0_ED7A
  DD3B: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  DD3E: 40 00 00 00     FCB    $40,$00,$00,$00      ; inline literal: float=2 (0x40000000)
  DD42: 34 06           PSHS   A,B
  DD44: 34 40           PSHS   U
  DD46: EC 66           LDD    6,S
  DD48: A3 64           SUBD   4,S
  DD4A: CE 00 00        LDU    #$0000
  DD4D: BD F1 00        JSR    $F100                ; -> crt_b0_F100
  DD50: 00 00 00 08     FCB    $00,$00,$00,$08      ; inline literal: float=1.12104e-44 (0x00000008)
  DD54: BD EE E0        JSR    $EEE0                ; -> crt_b0_EEE0
  DD57: BD EA B8        JSR    $EAB8                ; -> crt_b0_EAB8
  DD5A: 32 67           LEAS   7,S
  DD5C: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_DD5D @ $DD5D: Bank 0 subroutine @ $DD5D
; -------------------------------------------------------------------------
b0_sub_DD5D:
  DD5D: 34 04           PSHS   B
  DD5F: 32 7A           LEAS   -6,S
  DD61: E6 66           LDB    6,S
  DD63: 86 02           LDA    #$02
  DD65: 3D              MUL
  DD66: BE F3 5A        LDX    $F35A
  DD69: 30 8B           LEAX   D,X
  DD6B: EC 69           LDD    9,S
  DD6D: ED 84           STD    ,X
  DD6F: C6 40           LDB    #$40
  DD71: A6 66           LDA    6,S
  DD73: 27 04           BEQ    $DD79
  DD75: 58              ASLB
  DD76: 4A              DECA
  DD77: 26 FC           BNE    $DD75
  DD79: E4 9F F3 3E     ANDB   [$F33E]
  DD7D: 4F              CLRA
  DD7E: 34 06           PSHS   A,B
  DD80: EC 6B           LDD    11,S
  DD82: 34 06           PSHS   A,B
  DD84: E6 6A           LDB    10,S
  DD86: 4F              CLRA
  DD87: BD 94 1A        JSR    $941A                ; -> apply_cal_constants
  DD8A: 32 64           LEAS   4,S
  DD8C: 34 06           PSHS   A,B
  DD8E: E6 68           LDB    8,S
  DD90: 4F              CLRA
  DD91: BD AE A9        JSR    $AEA9                ; -> write_dac_mux
  DD94: 32 62           LEAS   2,S
  DD96: EC 6B           LDD    11,S
  DD98: 58              ASLB
  DD99: 49              ROLA
  DD9A: 58              ASLB
  DD9B: 49              ROLA
  DD9C: 40              NEGA
  DD9D: 50              NEGB
  DD9E: 82 00           SBCA   #$00
  DDA0: 34 06           PSHS   A,B
  DDA2: E6 68           LDB    8,S
  DDA4: 4F              CLRA
  DDA5: BD AD FF        JSR    $ADFF                ; -> set_head_strobe_dac
  DDA8: 32 62           LEAS   2,S
  DDAA: CC 00 07        LDD    #$0007
  DDAD: 34 06           PSHS   A,B
  DDAF: E6 68           LDB    8,S
  DDB1: 4F              CLRA
  DDB2: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  DDB5: 32 62           LEAS   2,S
  DDB7: CC 00 3E        LDD    #$003E
  DDBA: 17 01 7B        LBSR   $DF38                ; -> b0_sub_DF38
  DDBD: EC 6D           LDD    13,S
  DDBF: 34 06           PSHS   A,B
  DDC1: E6 68           LDB    8,S
  DDC3: 4F              CLRA
  DDC4: 17 01 0E        LBSR   $DED5                ; -> b0_sub_DED5
  DDC7: 32 62           LEAS   2,S
  DDC9: ED E4           STD    ,S
  DDCB: CC 00 06        LDD    #$0006
  DDCE: 34 06           PSHS   A,B
  DDD0: E6 68           LDB    8,S
  DDD2: 4F              CLRA
  DDD3: BD AC 6C        JSR    $AC6C                ; -> set_input_mux
  DDD6: 32 62           LEAS   2,S
  DDD8: CC 00 1F        LDD    #$001F
  DDDB: 17 01 5A        LBSR   $DF38                ; -> b0_sub_DF38
  DDDE: EC 6D           LDD    13,S
  DDE0: 34 06           PSHS   A,B
  DDE2: E6 68           LDB    8,S
  DDE4: 4F              CLRA
  DDE5: 17 00 ED        LBSR   $DED5                ; -> b0_sub_DED5
  DDE8: 32 62           LEAS   2,S
  DDEA: ED 62           STD    2,S
  DDEC: EC 6D           LDD    13,S
  DDEE: 34 06           PSHS   A,B
  DDF0: CC 00 FF        LDD    #$00FF
  DDF3: BD F2 B9        JSR    $F2B9                ; -> crt_b0_F2B9
  DDF6: ED 64           STD    4,S
  DDF8: EC E4           LDD    ,S
  DDFA: 27 0E           BEQ    $DE0A
  DDFC: 10 A3 64        CMPD   4,S
  DDFF: 27 09           BEQ    $DE0A
  DE01: EC 62           LDD    2,S
  DE03: 27 05           BEQ    $DE0A
  DE05: 10 A3 64        CMPD   4,S
  DE08: 26 38           BNE    $DE42
  DE0A: E6 66           LDB    6,S
  DE0C: 86 02           LDA    #$02
  DE0E: 3D              MUL
  DE0F: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  DE12: 30 8B           LEAX   D,X
  DE14: 1F 13           TFR    X,U
  DE16: EC C4           LDD    ,U
  DE18: 8A 00           ORA    #$00
  DE1A: CA 08           ORB    #$08
  DE1C: ED C4           STD    ,U
  DE1E: CC 00 19        LDD    #$0019
  DE21: FD 42 2E        STD    $422E
  DE24: E6 66           LDB    6,S
  DE26: 4F              CLRA
  DE27: FD 3C 7E        STD    $3C7E
  DE2A: EC 6B           LDD    11,S
  DE2C: FD 41 D9        STD    $41D9
  DE2F: EC E4           LDD    ,S
  DE31: FD 3F C1        STD    $3FC1
  DE34: EC 62           LDD    2,S
  DE36: FD 41 74        STD    $4174
  DE39: CC 00 00        LDD    #$0000
  DE3C: CE 00 00        LDU    #$0000
  DE3F: 32 67           LEAS   7,S
  DE41: 39              RTS
  DE42: EC 6D           LDD    13,S
  DE44: BD EE 9A        JSR    $EE9A                ; -> crt_b0_EE9A
  DE47: BD ED 84        JSR    $ED84                ; -> crt_b0_ED84
  DE4A: 41 80 00 00     FCB    $41,$80,$00,$00      ; inline literal: float=16 (0x41800000)
  DE4E: 34 06           PSHS   A,B
  DE50: 34 40           PSHS   U
  DE52: EC 66           LDD    6,S
  DE54: A3 64           SUBD   4,S
  DE56: CE 00 00        LDU    #$0000
  DE59: BD F1 00        JSR    $F100                ; -> crt_b0_F100
  DE5C: 00 00 00 08     FCB    $00,$00,$00,$08      ; inline literal: float=1.12104e-44 (0x00000008)
  DE60: BD EE E0        JSR    $EEE0                ; -> crt_b0_EEE0
  DE63: BD EA B8        JSR    $EAB8                ; -> crt_b0_EAB8
  DE66: 32 67           LEAS   7,S
  DE68: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_DE69 @ $DE69: Bank 0 subroutine @ $DE69
; -------------------------------------------------------------------------
b0_sub_DE69:
  DE69: 34 04           PSHS   B
  DE6B: 32 78           LEAS   -8,S
  DE6D: C6 01           LDB    #$01
  DE6F: E7 9F F3 40     STB    [$F340]
  DE73: C6 01           LDB    #$01
  DE75: E7 9F F3 42     STB    [$F342]
  DE79: EC 6B           LDD    11,S
  DE7B: BD 83 E4        JSR    $83E4                ; -> get_ch_acq_flag
  DE7E: CC 00 00        LDD    #$0000
  DE81: CE 00 00        LDU    #$0000
  DE84: ED 62           STD    2,S
  DE86: EF E4           STU    ,S
  DE88: EC 6B           LDD    11,S
  DE8A: 58              ASLB
  DE8B: 49              ROLA
  DE8C: ED 66           STD    6,S
  DE8E: E6 68           LDB    8,S
  DE90: 4F              CLRA
  DE91: 34 06           PSHS   A,B
  DE93: CC 00 01        LDD    #$0001
  DE96: A3 E1           SUBD   ,S++
  DE98: ED 64           STD    4,S
  DE9A: 20 17           BRA    $DEB3
  DE9C: EC 64           LDD    4,S
  DE9E: 8E 28 06        LDX    #$2806
  DEA1: E6 8B           LDB    D,X
  DEA3: 4F              CLRA
  DEA4: CE 00 00        LDU    #$0000
  DEA7: 30 E4           LEAX   ,S
  DEA9: BD EF 29        JSR    $EF29                ; -> crt_b0_EF29
  DEAC: EC 64           LDD    4,S
  DEAE: C3 00 02        ADDD   #$0002
  DEB1: ED 64           STD    4,S
  DEB3: EC 66           LDD    6,S
  DEB5: 10 A3 64        CMPD   4,S
  DEB8: 2E E2           BGT    $DE9C
  DEBA: EC 6B           LDD    11,S
  DEBC: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  DEBF: 34 06           PSHS   A,B
  DEC1: 34 40           PSHS   U
  DEC3: EC 6F           LDD    15,S
  DEC5: 47              ASRA
  DEC6: 56              RORB
  DEC7: BD F2 B0        JSR    $F2B0                ; -> crt_b0_F2B0
  DECA: 30 64           LEAX   4,S
  DECC: BD EF 40        JSR    $EF40                ; -> crt_b0_EF40
  DECF: BD EF DB        JSR    $EFDB                ; -> crt_b0_EFDB
  DED2: 32 69           LEAS   9,S
  DED4: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_DED5 @ $DED5: Bank 0 subroutine @ $DED5
; -------------------------------------------------------------------------
b0_sub_DED5:
  DED5: 34 04           PSHS   B
  DED7: 32 7A           LEAS   -6,S
  DED9: C6 01           LDB    #$01
  DEDB: E7 9F F3 40     STB    [$F340]
  DEDF: C6 01           LDB    #$01
  DEE1: E7 9F F3 42     STB    [$F342]
  DEE5: EC 69           LDD    9,S
  DEE7: BD 83 E4        JSR    $83E4                ; -> get_ch_acq_flag
  DEEA: 5F              CLRB
  DEEB: 4F              CLRA
  DEEC: ED E4           STD    ,S
  DEEE: EC 69           LDD    9,S
  DEF0: C3 FF FF        ADDD   #$FFFF
  DEF3: 58              ASLB
  DEF4: 49              ROLA
  DEF5: 34 06           PSHS   A,B
  DEF7: E6 68           LDB    8,S
  DEF9: 4F              CLRA
  DEFA: 34 06           PSHS   A,B
  DEFC: CC 00 01        LDD    #$0001
  DEFF: A3 E1           SUBD   ,S++
  DF01: E3 E1           ADDD   ,S++
  DF03: C3 28 06        ADDD   #$2806
  DF06: ED 64           STD    4,S
  DF08: E6 66           LDB    6,S
  DF0A: 4F              CLRA
  DF0B: 34 06           PSHS   A,B
  DF0D: CC 00 01        LDD    #$0001
  DF10: A3 E1           SUBD   ,S++
  DF12: C3 28 06        ADDD   #$2806
  DF15: ED 62           STD    2,S
  DF17: 20 13           BRA    $DF2C
  DF19: E6 F8 02        LDB    [2,S]
  DF1C: 4F              CLRA
  DF1D: 34 06           PSHS   A,B
  DF1F: EC 62           LDD    2,S
  DF21: E3 E1           ADDD   ,S++
  DF23: ED E4           STD    ,S
  DF25: EC 62           LDD    2,S
  DF27: C3 00 02        ADDD   #$0002
  DF2A: ED 62           STD    2,S
  DF2C: EC 64           LDD    4,S
  DF2E: 10 A3 62        CMPD   2,S
  DF31: 24 E6           BCC    $DF19
  DF33: EC E4           LDD    ,S
  DF35: 32 67           LEAS   7,S
  DF37: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_DF38 @ $DF38: Bank 0 subroutine @ $DF38
; -------------------------------------------------------------------------
b0_sub_DF38:
  DF38: 34 06           PSHS   A,B
  DF3A: 32 7E           LEAS   -2,S
  DF3C: 5F              CLRB
  DF3D: 4F              CLRA
  DF3E: ED E4           STD    ,S
  DF40: 20 06           BRA    $DF48
  DF42: 6C 61           INC    1,S
  DF44: 26 02           BNE    $DF48
  DF46: 6C E4           INC    ,S
  DF48: EC E4           LDD    ,S
  DF4A: 10 A3 62        CMPD   2,S
  DF4D: 25 F3           BCS    $DF42
  DF4F: 32 64           LEAS   4,S
  DF51: 39              RTS

; -------------------------------------------------------------------------
; eeprom_read_word @ $DF52: NMC9306/9346 Microwire READ 16-bit word (Start+10+6-bit addr)
; -------------------------------------------------------------------------
eeprom_read_word:
  DF52: 34 06           PSHS   A,B
  DF54: 32 7C           LEAS   -4,S
  DF56: 5F              CLRB
  DF57: 4F              CLRA
  DF58: ED 62           STD    2,S
  DF5A: EC 68           LDD    8,S
  DF5C: 8A 01           ORA    #$01
  DF5E: CA 80           ORB    #$80
  DF60: 58              ASLB
  DF61: 49              ROLA
  DF62: 58              ASLB
  DF63: 49              ROLA
  DF64: 58              ASLB
  DF65: 49              ROLA
  DF66: 58              ASLB
  DF67: 49              ROLA
  DF68: 58              ASLB
  DF69: 49              ROLA
  DF6A: 58              ASLB
  DF6B: 49              ROLA
  DF6C: 58              ASLB
  DF6D: 49              ROLA
  DF6E: ED 62           STD    2,S
  DF70: CC 00 01        LDD    #$0001
  DF73: 34 06           PSHS   A,B
  DF75: 34 06           PSHS   A,B
  DF77: CC 00 09        LDD    #$0009
  DF7A: 34 06           PSHS   A,B
  DF7C: EC 68           LDD    8,S
  DF7E: 34 06           PSHS   A,B
  DF80: EC 6C           LDD    12,S
  DF82: 17 00 E3        LBSR   $E068                ; -> eeprom_shift_out
  DF85: 32 68           LEAS   8,S
  DF87: EC 64           LDD    4,S
  DF89: 17 01 54        LBSR   $E0E0                ; -> eeprom_shift_in16
  DF8C: ED E4           STD    ,S
  DF8E: 32 66           LEAS   6,S
  DF90: 39              RTS

; -------------------------------------------------------------------------
; eeprom_write_word @ $DF91: NMC9306/9346 Microwire WRITE 16-bit word + busy poll
; -------------------------------------------------------------------------
eeprom_write_word:
  DF91: 34 06           PSHS   A,B
  DF93: 32 7E           LEAS   -2,S
  DF95: EC 66           LDD    6,S
  DF97: 34 06           PSHS   A,B
  DF99: EC 64           LDD    4,S
  DF9B: 8D 51           BSR    $DFEE                ; -> b0_sub_DFEE
  DF9D: 32 62           LEAS   2,S
  DF9F: 5F              CLRB
  DFA0: 4F              CLRA
  DFA1: ED E4           STD    ,S
  DFA3: EC 66           LDD    6,S
  DFA5: 8A 01           ORA    #$01
  DFA7: CA 40           ORB    #$40
  DFA9: 58              ASLB
  DFAA: 49              ROLA
  DFAB: 58              ASLB
  DFAC: 49              ROLA
  DFAD: 58              ASLB
  DFAE: 49              ROLA
  DFAF: 58              ASLB
  DFB0: 49              ROLA
  DFB1: 58              ASLB
  DFB2: 49              ROLA
  DFB3: 58              ASLB
  DFB4: 49              ROLA
  DFB5: 58              ASLB
  DFB6: 49              ROLA
  DFB7: ED E4           STD    ,S
  DFB9: CC 00 01        LDD    #$0001
  DFBC: 34 06           PSHS   A,B
  DFBE: 34 06           PSHS   A,B
  DFC0: CC 00 09        LDD    #$0009
  DFC3: 34 06           PSHS   A,B
  DFC5: EC 66           LDD    6,S
  DFC7: 34 06           PSHS   A,B
  DFC9: EC 6A           LDD    10,S
  DFCB: 17 00 9A        LBSR   $E068                ; -> eeprom_shift_out
  DFCE: 32 68           LEAS   8,S
  DFD0: 5F              CLRB
  DFD1: 4F              CLRA
  DFD2: 34 06           PSHS   A,B
  DFD4: 34 06           PSHS   A,B
  DFD6: CC 00 10        LDD    #$0010
  DFD9: 34 06           PSHS   A,B
  DFDB: EC 6E           LDD    14,S
  DFDD: 34 06           PSHS   A,B
  DFDF: EC 6A           LDD    10,S
  DFE1: 17 00 84        LBSR   $E068                ; -> eeprom_shift_out
  DFE4: 32 68           LEAS   8,S
  DFE6: EC 62           LDD    2,S
  DFE8: 17 01 65        LBSR   $E150                ; -> eeprom_wait_ready
  DFEB: 32 64           LEAS   4,S
  DFED: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_DFEE @ $DFEE: Bank 0 subroutine @ $DFEE
; -------------------------------------------------------------------------
b0_sub_DFEE:
  DFEE: 34 06           PSHS   A,B
  DFF0: 32 7E           LEAS   -2,S
  DFF2: 5F              CLRB
  DFF3: 4F              CLRA
  DFF4: ED E4           STD    ,S
  DFF6: EC 66           LDD    6,S
  DFF8: 8A 01           ORA    #$01
  DFFA: CA C0           ORB    #$C0
  DFFC: 58              ASLB
  DFFD: 49              ROLA
  DFFE: 58              ASLB
  DFFF: 49              ROLA
  E000: 58              ASLB
  E001: 49              ROLA
  E002: 58              ASLB
  E003: 49              ROLA
  E004: 58              ASLB
  E005: 49              ROLA
  E006: 58              ASLB
  E007: 49              ROLA
  E008: 58              ASLB
  E009: 49              ROLA
  E00A: ED E4           STD    ,S
  E00C: CC 00 01        LDD    #$0001
  E00F: 34 06           PSHS   A,B
  E011: 5F              CLRB
  E012: 4F              CLRA
  E013: 34 06           PSHS   A,B
  E015: CC 00 09        LDD    #$0009
  E018: 34 06           PSHS   A,B
  E01A: EC 66           LDD    6,S
  E01C: 34 06           PSHS   A,B
  E01E: EC 6A           LDD    10,S
  E020: 8D 46           BSR    $E068                ; -> eeprom_shift_out
  E022: 32 68           LEAS   8,S
  E024: EC 62           LDD    2,S
  E026: 17 01 27        LBSR   $E150                ; -> eeprom_wait_ready
  E029: 32 64           LEAS   4,S
  E02B: 39              RTS

; -------------------------------------------------------------------------
; eeprom_ewen @ $E02C: NMC9306/9346 Microwire EWEN (Erase/Write Enable)
; -------------------------------------------------------------------------
eeprom_ewen:
  E02C: 34 06           PSHS   A,B
  E02E: CC 00 01        LDD    #$0001
  E031: 34 06           PSHS   A,B
  E033: 5F              CLRB
  E034: 4F              CLRA
  E035: 34 06           PSHS   A,B
  E037: CC 00 09        LDD    #$0009
  E03A: 34 06           PSHS   A,B
  E03C: CC 98 00        LDD    #$9800
  E03F: 34 06           PSHS   A,B
  E041: EC 68           LDD    8,S
  E043: 8D 23           BSR    $E068                ; -> eeprom_shift_out
  E045: 32 68           LEAS   8,S
  E047: 32 62           LEAS   2,S
  E049: 39              RTS

; -------------------------------------------------------------------------
; eeprom_ewds @ $E04A: NMC9306/9346 Microwire EWDS (Erase/Write Disable)
; -------------------------------------------------------------------------
eeprom_ewds:
  E04A: 34 06           PSHS   A,B
  E04C: CC 00 01        LDD    #$0001
  E04F: 34 06           PSHS   A,B
  E051: 5F              CLRB
  E052: 4F              CLRA
  E053: 34 06           PSHS   A,B
  E055: CC 00 09        LDD    #$0009
  E058: 34 06           PSHS   A,B
  E05A: CC 80 00        LDD    #$8000
  E05D: 34 06           PSHS   A,B
  E05F: EC 68           LDD    8,S
  E061: 8D 05           BSR    $E068                ; -> eeprom_shift_out
  E063: 32 68           LEAS   8,S
  E065: 32 62           LEAS   2,S
  E067: 39              RTS

; -------------------------------------------------------------------------
; eeprom_shift_out @ $E068: Bit-bang MSB-first serial shift out on $6800+4*head (CS/SK/DI/OE)
; -------------------------------------------------------------------------
eeprom_shift_out:
  E068: 34 06           PSHS   A,B
  E06A: 32 7D           LEAS   -3,S
  E06C: EC 63           LDD    3,S
  E06E: 58              ASLB
  E06F: 49              ROLA
  E070: 58              ASLB
  E071: 49              ROLA
  E072: F3 F3 6A        ADDD   $F36A
  E075: ED E4           STD    ,S
  E077: AE E4           LDX    ,S
  E079: 6F 01           CLR    1,X
  E07B: C6 01           LDB    #$01
  E07D: E7 F4           STB    [,S]
  E07F: AE E4           LDX    ,S
  E081: 6F 03           CLR    3,X
  E083: EC 6D           LDD    13,S
  E085: 10 83 00 01     CMPD   #$0001
  E089: 26 0E           BNE    $E099
  E08B: AE E4           LDX    ,S
  E08D: 6F 02           CLR    2,X
  E08F: C6 01           LDB    #$01
  E091: AE E4           LDX    ,S
  E093: E7 01           STB    1,X
  E095: AE E4           LDX    ,S
  E097: 6F 01           CLR    1,X
  E099: 6F 62           CLR    2,S
  E09B: 20 28           BRA    $E0C5
  E09D: AE E4           LDX    ,S
  E09F: 6F 01           CLR    1,X
  E0A1: EC 67           LDD    7,S
  E0A3: 84 80           ANDA   #$80
  E0A5: C4 00           ANDB   #$00
  E0A7: 10 83 00 00     CMPD   #$0000
  E0AB: 26 06           BNE    $E0B3
  E0AD: AE E4           LDX    ,S
  E0AF: 6F 02           CLR    2,X
  E0B1: 20 06           BRA    $E0B9
  E0B3: C6 01           LDB    #$01
  E0B5: AE E4           LDX    ,S
  E0B7: E7 02           STB    2,X
  E0B9: 68 68           ASL    8,S
  E0BB: 69 67           ROL    7,S
  E0BD: C6 01           LDB    #$01
  E0BF: AE E4           LDX    ,S
  E0C1: E7 01           STB    1,X
  E0C3: 6C 62           INC    2,S
  E0C5: E6 62           LDB    2,S
  E0C7: 4F              CLRA
  E0C8: 10 A3 69        CMPD   9,S
  E0CB: 25 D0           BCS    $E09D
  E0CD: EC 6B           LDD    11,S
  E0CF: 26 06           BNE    $E0D7
  E0D1: 6F F4           CLR    [,S]
  E0D3: AE E4           LDX    ,S
  E0D5: 6F 01           CLR    1,X
  E0D7: C6 01           LDB    #$01
  E0D9: AE E4           LDX    ,S
  E0DB: E7 03           STB    3,X
  E0DD: 32 65           LEAS   5,S
  E0DF: 39              RTS

; -------------------------------------------------------------------------
; eeprom_shift_in16 @ $E0E0: Bit-bang MSB-first 16-bit read from $6800 bit 0/1 (DO)
; -------------------------------------------------------------------------
eeprom_shift_in16:
  E0E0: 34 06           PSHS   A,B
  E0E2: 32 7B           LEAS   -5,S
  E0E4: EC 65           LDD    5,S
  E0E6: 58              ASLB
  E0E7: 49              ROLA
  E0E8: 58              ASLB
  E0E9: 49              ROLA
  E0EA: F3 F3 6A        ADDD   $F36A
  E0ED: ED E4           STD    ,S
  E0EF: 5F              CLRB
  E0F0: 4F              CLRA
  E0F1: ED 63           STD    3,S
  E0F3: C6 01           LDB    #$01
  E0F5: AE E4           LDX    ,S
  E0F7: E7 03           STB    3,X
  E0F9: AE E4           LDX    ,S
  E0FB: 6F 01           CLR    1,X
  E0FD: C6 01           LDB    #$01
  E0FF: AE E4           LDX    ,S
  E101: E7 01           STB    1,X
  E103: AE E4           LDX    ,S
  E105: 6F 01           CLR    1,X
  E107: 6F 62           CLR    2,S
  E109: 20 38           BRA    $E143
  E10B: AE E4           LDX    ,S
  E10D: 6F 01           CLR    1,X
  E10F: EC 65           LDD    5,S
  E111: C3 00 01        ADDD   #$0001
  E114: 34 06           PSHS   A,B
  E116: E6 9F F3 6A     LDB    [$F36A]
  E11A: 4F              CLRA
  E11B: A4 E0           ANDA   ,S+
  E11D: E4 E0           ANDB   ,S+
  E11F: 10 83 00 00     CMPD   #$0000
  E123: 27 0C           BEQ    $E131
  E125: EC 63           LDD    3,S
  E127: 58              ASLB
  E128: 49              ROLA
  E129: 8A 00           ORA    #$00
  E12B: CA 01           ORB    #$01
  E12D: ED 63           STD    3,S
  E12F: 20 0A           BRA    $E13B
  E131: EC 63           LDD    3,S
  E133: 58              ASLB
  E134: 49              ROLA
  E135: 84 FF           ANDA   #$FF
  E137: C4 FE           ANDB   #$FE
  E139: ED 63           STD    3,S
  E13B: C6 01           LDB    #$01
  E13D: AE E4           LDX    ,S
  E13F: E7 01           STB    1,X
  E141: 6C 62           INC    2,S
  E143: E6 62           LDB    2,S
  E145: C1 10           CMPB   #$10
  E147: 25 C2           BCS    $E10B
  E149: 6F F4           CLR    [,S]
  E14B: EC 63           LDD    3,S
  E14D: 32 67           LEAS   7,S
  E14F: 39              RTS

; -------------------------------------------------------------------------
; eeprom_wait_ready @ $E150: Poll NMC9306/9346 DO line until internal write cycle completes
; -------------------------------------------------------------------------
eeprom_wait_ready:
  E150: 34 06           PSHS   A,B
  E152: 32 7E           LEAS   -2,S
  E154: EC 62           LDD    2,S
  E156: 58              ASLB
  E157: 49              ROLA
  E158: 58              ASLB
  E159: 49              ROLA
  E15A: F3 F3 6A        ADDD   $F36A
  E15D: ED E4           STD    ,S
  E15F: C6 01           LDB    #$01
  E161: AE E4           LDX    ,S
  E163: E7 03           STB    3,X
  E165: AE E4           LDX    ,S
  E167: 6F 01           CLR    1,X
  E169: C6 01           LDB    #$01
  E16B: E7 F4           STB    [,S]
  E16D: EC 62           LDD    2,S
  E16F: C3 00 01        ADDD   #$0001
  E172: 34 06           PSHS   A,B
  E174: E6 9F F3 6A     LDB    [$F36A]
  E178: 4F              CLRA
  E179: A4 E0           ANDA   ,S+
  E17B: E4 E0           ANDB   ,S+
  E17D: 10 83 00 00     CMPD   #$0000
  E181: 27 EA           BEQ    $E16D
  E183: 6F F4           CLR    [,S]
  E185: 32 64           LEAS   4,S
  E187: 39              RTS

; -------------------------------------------------------------------------
; cal_exerciser_menu @ $E188: Interactive Calibration exerciser (Comp Ref / Sig Offset / Oscor / Gain)
; -------------------------------------------------------------------------
cal_exerciser_menu:
  E188: 34 06           PSHS   A,B
  E18A: 32 7E           LEAS   -2,S
  E18C: BD 86 50        JSR    $8650                ; -> far_b1_get_diag_status
  E18F: C6 20           LDB    #$20
  E191: E7 F8 02        STB    [2,S]
  E194: BD 86 5D        JSR    $865D                ; -> far_b1_console_clear
  E197: 8E F4 0F        LDX    #$F40F
  E19A: 1F 10           TFR    X,D
  E19C: BD 87 BE        JSR    $87BE                ; -> acq_reset_channels
  E19F: F6 41 98        LDB    $4198
  E1A2: 27 03           BEQ    $E1A7
  E1A4: 32 64           LEAS   4,S
  E1A6: 39              RTS
  E1A7: CC F4 AD        LDD    #$F4AD
  E1AA: 34 06           PSHS   A,B
  E1AC: CC F4 98        LDD    #$F498
  E1AF: BD 87 31        JSR    $8731                ; -> far_b1_printf_arg4
  E1B2: 32 62           LEAS   2,S
  E1B4: E7 E4           STB    ,S
  E1B6: F6 41 98        LDB    $4198
  E1B9: 27 03           BEQ    $E1BE
  E1BB: 32 64           LEAS   4,S
  E1BD: 39              RTS
  E1BE: E6 E4           LDB    ,S
  E1C0: C1 35           CMPB   #$35
  E1C2: 27 0D           BEQ    $E1D1
  E1C4: BD 86 84        JSR    $8684                ; -> far_b1_console_print_menu
  E1C7: E7 61           STB    1,S
  E1C9: F6 41 98        LDB    $4198
  E1CC: 27 03           BEQ    $E1D1
  E1CE: 32 64           LEAS   4,S
  E1D0: 39              RTS
  E1D1: E6 E4           LDB    ,S
  E1D3: C0 31           SUBB   #$31
  E1D5: C1 04           CMPB   #$04
  E1D7: 10 22 01 0E     LBHI   $E2E9                ; cal_print_comp_ref
  E1DB: 4F              CLRA
  E1DC: 8E E1 E3        LDX    #$E1E3
  E1DF: 58              ASLB
  E1E0: 49              ROLA
  E1E1: 6E 9B           JMP    [D,X]
; --- Switch jump table @ $E1E3 (5 entries) ---
  E1E3: E1 ED           FDB    $E1ED                ; case 0 -> $E1ED
  E1E5: E1 F6           FDB    $E1F6                ; case 1 -> $E1F6
  E1E7: E1 FF           FDB    $E1FF                ; case 2 -> $E1FF
  E1E9: E2 08           FDB    $E208                ; case 3 -> $E208
  E1EB: E2 11           FDB    $E211                ; case 4 -> $E211
  E1ED: E6 61           LDB    1,S
  E1EF: 4F              CLRA
  E1F0: 17 01 0E        LBSR   $E301                ; -> b0_sub_E301
  E1F3: 16 00 F3        LBRA   $E2E9
  E1F6: E6 61           LDB    1,S
  E1F8: 4F              CLRA
  E1F9: 17 02 0E        LBSR   $E40A                ; -> b0_sub_E40A
  E1FC: 16 00 EA        LBRA   $E2E9
  E1FF: E6 61           LDB    1,S
  E201: 4F              CLRA
  E202: 17 03 02        LBSR   $E507                ; -> b0_sub_E507
  E205: 16 00 E1        LBRA   $E2E9
  E208: E6 61           LDB    1,S
  E20A: 4F              CLRA
  E20B: 17 04 85        LBSR   $E693                ; -> b0_sub_E693
  E20E: 16 00 D8        LBRA   $E2E9
  E211: 5F              CLRB
  E212: 4F              CLRA
  E213: FD 3F CD        STD    $3FCD
  E216: FD 3F CB        STD    $3FCB                ; CAL_CH_PTR_ARR
  E219: 5F              CLRB
  E21A: 4F              CLRA
  E21B: 17 00 E3        LBSR   $E301                ; -> b0_sub_E301
  E21E: F6 41 98        LDB    $4198
  E221: 27 03           BEQ    $E226
  E223: 16 00 C3        LBRA   $E2E9
  E226: CC 00 01        LDD    #$0001
  E229: 17 00 D5        LBSR   $E301                ; -> b0_sub_E301
  E22C: F6 41 98        LDB    $4198
  E22F: 27 03           BEQ    $E234
  E231: 16 00 B5        LBRA   $E2E9
  E234: FC 3F CB        LDD    $3FCB                ; CAL_CH_PTR_ARR
  E237: 84 00           ANDA   #$00
  E239: C4 0F           ANDB   #$0F
  E23B: ED 7E           STD    -2,S
  E23D: 10 26 00 A8     LBNE   $E2E9                ; cal_print_comp_ref
  E241: FC 3F CD        LDD    $3FCD
  E244: 84 00           ANDA   #$00
  E246: C4 0F           ANDB   #$0F
  E248: ED 7E           STD    -2,S
  E24A: 27 03           BEQ    $E24F
  E24C: 16 00 9A        LBRA   $E2E9
  E24F: 5F              CLRB
  E250: 4F              CLRA
  E251: 17 01 B6        LBSR   $E40A                ; -> b0_sub_E40A
  E254: F6 41 98        LDB    $4198
  E257: 27 03           BEQ    $E25C
  E259: 16 00 8D        LBRA   $E2E9
  E25C: CC 00 01        LDD    #$0001
  E25F: 17 01 A8        LBSR   $E40A                ; -> b0_sub_E40A
  E262: F6 41 98        LDB    $4198
  E265: 27 03           BEQ    $E26A
  E267: 16 00 7F        LBRA   $E2E9
  E26A: FC 3F CB        LDD    $3FCB                ; CAL_CH_PTR_ARR
  E26D: 84 00           ANDA   #$00
  E26F: C4 0F           ANDB   #$0F
  E271: ED 7E           STD    -2,S
  E273: 26 74           BNE    $E2E9
  E275: FC 3F CD        LDD    $3FCD
  E278: 84 00           ANDA   #$00
  E27A: C4 0F           ANDB   #$0F
  E27C: ED 7E           STD    -2,S
  E27E: 27 02           BEQ    $E282
  E280: 20 67           BRA    $E2E9
  E282: 5F              CLRB
  E283: 4F              CLRA
  E284: 17 02 80        LBSR   $E507                ; -> b0_sub_E507
  E287: F6 41 98        LDB    $4198
  E28A: 27 02           BEQ    $E28E
  E28C: 20 5B           BRA    $E2E9
  E28E: CC 00 01        LDD    #$0001
  E291: 17 02 73        LBSR   $E507                ; -> b0_sub_E507
  E294: F6 41 98        LDB    $4198
  E297: 27 02           BEQ    $E29B
  E299: 20 4E           BRA    $E2E9
  E29B: FC 3F CB        LDD    $3FCB                ; CAL_CH_PTR_ARR
  E29E: 84 00           ANDA   #$00
  E2A0: C4 0F           ANDB   #$0F
  E2A2: ED 7E           STD    -2,S
  E2A4: 26 43           BNE    $E2E9
  E2A6: FC 3F CD        LDD    $3FCD
  E2A9: 84 00           ANDA   #$00
  E2AB: C4 0F           ANDB   #$0F
  E2AD: ED 7E           STD    -2,S
  E2AF: 27 02           BEQ    $E2B3
  E2B1: 20 36           BRA    $E2E9
  E2B3: 5F              CLRB
  E2B4: 4F              CLRA
  E2B5: 17 03 DB        LBSR   $E693                ; -> b0_sub_E693
  E2B8: F6 41 98        LDB    $4198
  E2BB: 27 02           BEQ    $E2BF
  E2BD: 20 2A           BRA    $E2E9
  E2BF: CC 00 01        LDD    #$0001
  E2C2: 17 03 CE        LBSR   $E693                ; -> b0_sub_E693
  E2C5: F6 41 98        LDB    $4198
  E2C8: 27 02           BEQ    $E2CC
  E2CA: 20 1D           BRA    $E2E9
  E2CC: FC 3F CB        LDD    $3FCB                ; CAL_CH_PTR_ARR
  E2CF: 84 00           ANDA   #$00
  E2D1: C4 0F           ANDB   #$0F
  E2D3: ED 7E           STD    -2,S
  E2D5: 26 12           BNE    $E2E9
  E2D7: FC 3F CD        LDD    $3FCD
  E2DA: 84 00           ANDA   #$00
  E2DC: C4 0F           ANDB   #$0F
  E2DE: ED 7E           STD    -2,S
  E2E0: 10 27 FF 35     LBEQ   $E219
  E2E4: 20 03           BRA    $E2E9
  E2E6: 16 FF 30        LBRA   $E219

; -------------------------------------------------------------------------
; cal_print_comp_ref @ $E2E9: Print Comparator Reference calibration results
; -------------------------------------------------------------------------
cal_print_comp_ref:
  E2E9: F6 41 98        LDB    $4198
  E2EC: 27 03           BEQ    $E2F1
  E2EE: 32 64           LEAS   4,S
  E2F0: 39              RTS
  E2F1: BD 86 77        JSR    $8677                ; -> far_b1_console_prompt_choice
  E2F4: F6 41 98        LDB    $4198
  E2F7: 10 27 FE 99     LBEQ   $E194
  E2FB: 32 64           LEAS   4,S
  E2FD: 39              RTS
  E2FE: 16 FE 93        LBRA   $E194

; -------------------------------------------------------------------------
; b0_sub_E301 @ $E301: Bank 0 subroutine @ $E301
; -------------------------------------------------------------------------
b0_sub_E301:
  E301: 34 04           PSHS   B
  E303: CC F4 B3        LDD    #$F4B3
  E306: 34 06           PSHS   A,B
  E308: 8E 42 32        LDX    #$4232
  E30B: 1F 10           TFR    X,D
  E30D: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E310: 32 62           LEAS   2,S
  E312: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E315: F6 41 98        LDB    $4198
  E318: 27 03           BEQ    $E31D
  E31A: 32 61           LEAS   1,S
  E31C: 39              RTS
  E31D: E6 E4           LDB    ,S
  E31F: 4F              CLRA
  E320: C3 00 61        ADDD   #$0061
  E323: 34 06           PSHS   A,B
  E325: CC F4 B5        LDD    #$F4B5
  E328: 34 06           PSHS   A,B
  E32A: 8E 42 32        LDX    #$4232
  E32D: 1F 10           TFR    X,D
  E32F: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E332: 32 64           LEAS   4,S
  E334: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E337: F6 41 98        LDB    $4198
  E33A: 27 03           BEQ    $E33F
  E33C: 32 61           LEAS   1,S
  E33E: 39              RTS
  E33F: E6 E4           LDB    ,S
  E341: 4F              CLRA
  E342: BD BF B7        JSR    $BFB7                ; -> cal_dispatch_part
  E345: E6 E4           LDB    ,S
  E347: 4F              CLRA
  E348: 8E 3C 7A        LDX    #$3C7A               ; CAL_CH_STATE_ARR
  E34B: E6 8B           LDB    D,X
  E34D: C1 00           CMPB   #$00
  E34F: 26 EE           BNE    $E33F
  E351: BD BD 2A        JSR    $BD2A                ; -> cal_run_all_channels
  E354: E6 E4           LDB    ,S
  E356: 86 08           LDA    #$08
  E358: 3D              MUL
  E359: 8E 3C E0        LDX    #$3CE0               ; BANK_STACK_TOP
  E35C: 30 8B           LEAX   D,X
  E35E: EC 02           LDD    2,X
  E360: EE 84           LDU    ,X
  E362: 34 06           PSHS   A,B
  E364: 34 40           PSHS   U
  E366: E6 64           LDB    4,S
  E368: 86 04           LDA    #$04
  E36A: 3D              MUL
  E36B: 8E 42 14        LDX    #$4214
  E36E: EC 8B           LDD    D,X
  E370: 34 06           PSHS   A,B
  E372: CC F4 D8        LDD    #$F4D8
  E375: 34 06           PSHS   A,B
  E377: 8E 42 32        LDX    #$4232
  E37A: 1F 10           TFR    X,D
  E37C: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E37F: 32 68           LEAS   8,S
  E381: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E384: F6 41 98        LDB    $4198
  E387: 27 03           BEQ    $E38C
  E389: 32 61           LEAS   1,S
  E38B: 39              RTS
  E38C: E6 E4           LDB    ,S
  E38E: 86 08           LDA    #$08
  E390: 3D              MUL
  E391: C3 3C E0        ADDD   #$3CE0               ; BANK_STACK_TOP
  E394: 8E 00 04        LDX    #$0004
  E397: 30 8B           LEAX   D,X
  E399: EC 02           LDD    2,X
  E39B: EE 84           LDU    ,X
  E39D: 34 06           PSHS   A,B
  E39F: 34 40           PSHS   U
  E3A1: E6 64           LDB    4,S
  E3A3: 86 04           LDA    #$04
  E3A5: 3D              MUL
  E3A6: C3 42 14        ADDD   #$4214
  E3A9: 8E 00 02        LDX    #$0002
  E3AC: 30 8B           LEAX   D,X
  E3AE: EC 84           LDD    ,X

; -------------------------------------------------------------------------
; cal_print_sig_offset @ $E3B0: Print Signal Offset calibration results
; -------------------------------------------------------------------------
cal_print_sig_offset:
  E3B0: 34 06           PSHS   A,B
  E3B2: CC F4 FC        LDD    #$F4FC
  E3B5: 34 06           PSHS   A,B
  E3B7: 8E 42 32        LDX    #$4232
  E3BA: 1F 10           TFR    X,D
  E3BC: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E3BF: 32 68           LEAS   8,S
  E3C1: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E3C4: F6 41 98        LDB    $4198
  E3C7: 27 03           BEQ    $E3CC
  E3C9: 32 61           LEAS   1,S
  E3CB: 39              RTS
  E3CC: E6 E4           LDB    ,S
  E3CE: 86 02           LDA    #$02
  E3D0: 3D              MUL
  E3D1: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  E3D4: EC 8B           LDD    D,X
  E3D6: 84 00           ANDA   #$00
  E3D8: C4 01           ANDB   #$01
  E3DA: ED 7E           STD    -2,S
  E3DC: 27 29           BEQ    $E407
  E3DE: FC 41 D9        LDD    $41D9
  E3E1: 34 06           PSHS   A,B
  E3E3: FC 41 A0        LDD    $41A0
  E3E6: 34 06           PSHS   A,B
  E3E8: FC 42 2E        LDD    $422E
  E3EB: 34 06           PSHS   A,B
  E3ED: CC F5 20        LDD    #$F520
  E3F0: 34 06           PSHS   A,B
  E3F2: 8E 42 32        LDX    #$4232
  E3F5: 1F 10           TFR    X,D
  E3F7: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E3FA: 32 68           LEAS   8,S
  E3FC: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E3FF: F6 41 98        LDB    $4198
  E402: 27 03           BEQ    $E407
  E404: 32 61           LEAS   1,S
  E406: 39              RTS
  E407: 32 61           LEAS   1,S
  E409: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_E40A @ $E40A: Bank 0 subroutine @ $E40A
; -------------------------------------------------------------------------
b0_sub_E40A:
  E40A: 34 04           PSHS   B
  E40C: CC F5 41        LDD    #$F541
  E40F: 34 06           PSHS   A,B
  E411: 8E 42 32        LDX    #$4232
  E414: 1F 10           TFR    X,D
  E416: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E419: 32 62           LEAS   2,S
  E41B: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E41E: F6 41 98        LDB    $4198
  E421: 27 03           BEQ    $E426
  E423: 32 61           LEAS   1,S
  E425: 39              RTS
  E426: E6 E4           LDB    ,S
  E428: 4F              CLRA
  E429: C3 00 61        ADDD   #$0061
  E42C: 34 06           PSHS   A,B
  E42E: CC F5 43        LDD    #$F543
  E431: 34 06           PSHS   A,B
  E433: 8E 42 32        LDX    #$4232
  E436: 1F 10           TFR    X,D
  E438: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E43B: 32 64           LEAS   4,S
  E43D: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E440: F6 41 98        LDB    $4198
  E443: 27 03           BEQ    $E448
  E445: 32 61           LEAS   1,S
  E447: 39              RTS
  E448: E6 E4           LDB    ,S
  E44A: 4F              CLRA
  E44B: BD CC D3        JSR    $CCD3                ; -> b0_sub_CCD3
  E44E: BD BF 3A        JSR    $BF3A                ; -> b0_sub_BF3A
  E451: BD BD 2A        JSR    $BD2A                ; -> cal_run_all_channels
  E454: E6 E4           LDB    ,S
  E456: 86 04           LDA    #$04
  E458: 3D              MUL
  E459: 8E 42 26        LDX    #$4226               ; CAL_COMPREF_CFG_ARR
  E45C: 30 8B           LEAX   D,X
  E45E: EC 02           LDD    2,X
  E460: EE 84           LDU    ,X
  E462: 34 06           PSHS   A,B
  E464: 34 40           PSHS   U
  E466: E6 64           LDB    4,S
  E468: 86 02           LDA    #$02
  E46A: 3D              MUL
  E46B: 8E 42 06        LDX    #$4206
  E46E: EC 8B           LDD    D,X
  E470: 34 06           PSHS   A,B
  E472: CC F5 5F        LDD    #$F55F
  E475: 34 06           PSHS   A,B
  E477: 8E 42 32        LDX    #$4232
  E47A: 1F 10           TFR    X,D
  E47C: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E47F: 32 68           LEAS   8,S
  E481: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E484: F6 41 98        LDB    $4198
  E487: 27 03           BEQ    $E48C
  E489: 32 61           LEAS   1,S
  E48B: 39              RTS
  E48C: E6 E4           LDB    ,S
  E48E: 86 04           LDA    #$04
  E490: 3D              MUL
  E491: 8E 41 5C        LDX    #$415C
  E494: 30 8B           LEAX   D,X
  E496: EC 02           LDD    2,X
  E498: EE 84           LDU    ,X
  E49A: 34 06           PSHS   A,B
  E49C: 34 40           PSHS   U
  E49E: E6 64           LDB    4,S
  E4A0: 86 02           LDA    #$02
  E4A2: 3D              MUL
  E4A3: 8E 40 CC        LDX    #$40CC
  E4A6: EC 8B           LDD    D,X
  E4A8: 34 06           PSHS   A,B
  E4AA: CC F5 7F        LDD    #$F57F
  E4AD: 34 06           PSHS   A,B
  E4AF: 8E 42 32        LDX    #$4232
  E4B2: 1F 10           TFR    X,D
  E4B4: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E4B7: 32 68           LEAS   8,S
  E4B9: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E4BC: F6 41 98        LDB    $4198
  E4BF: 27 03           BEQ    $E4C4
  E4C1: 32 61           LEAS   1,S
  E4C3: 39              RTS
  E4C4: E6 E4           LDB    ,S
  E4C6: 86 02           LDA    #$02
  E4C8: 3D              MUL
  E4C9: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  E4CC: EC 8B           LDD    D,X
  E4CE: 84 00           ANDA   #$00
  E4D0: C4 02           ANDB   #$02
  E4D2: ED 7E           STD    -2,S
  E4D4: 27 2E           BEQ    $E504
  E4D6: FC 41 74        LDD    $4174
  E4D9: 34 06           PSHS   A,B
  E4DB: FC 3F C1        LDD    $3FC1
  E4DE: 34 06           PSHS   A,B

; -------------------------------------------------------------------------
; cal_print_oscor @ $E4E0: Print Offset Correction calibration results
; -------------------------------------------------------------------------
cal_print_oscor:
  E4E0: FC 41 D9        LDD    $41D9
  E4E3: 34 06           PSHS   A,B
  E4E5: FC 42 2E        LDD    $422E
  E4E8: 34 06           PSHS   A,B
  E4EA: CC F5 A1        LDD    #$F5A1
  E4ED: 34 06           PSHS   A,B
  E4EF: 8E 42 32        LDX    #$4232
  E4F2: 1F 10           TFR    X,D
  E4F4: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E4F7: 32 6A           LEAS   10,S
  E4F9: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E4FC: F6 41 98        LDB    $4198
  E4FF: 27 03           BEQ    $E504
  E501: 32 61           LEAS   1,S
  E503: 39              RTS
  E504: 32 61           LEAS   1,S
  E506: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_E507 @ $E507: Bank 0 subroutine @ $E507
; -------------------------------------------------------------------------
b0_sub_E507:
  E507: 34 04           PSHS   B
  E509: CC F5 CF        LDD    #$F5CF
  E50C: 34 06           PSHS   A,B
  E50E: 8E 42 32        LDX    #$4232
  E511: 1F 10           TFR    X,D
  E513: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E516: 32 62           LEAS   2,S
  E518: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E51B: F6 41 98        LDB    $4198
  E51E: 27 03           BEQ    $E523
  E520: 32 61           LEAS   1,S
  E522: 39              RTS
  E523: E6 E4           LDB    ,S
  E525: 4F              CLRA
  E526: C3 00 61        ADDD   #$0061
  E529: 34 06           PSHS   A,B
  E52B: CC F5 D1        LDD    #$F5D1
  E52E: 34 06           PSHS   A,B
  E530: 8E 42 32        LDX    #$4232
  E533: 1F 10           TFR    X,D
  E535: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E538: 32 64           LEAS   4,S
  E53A: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E53D: F6 41 98        LDB    $4198
  E540: 27 03           BEQ    $E545
  E542: 32 61           LEAS   1,S
  E544: 39              RTS
  E545: E6 E4           LDB    ,S
  E547: 4F              CLRA
  E548: BD D6 B9        JSR    $D6B9                ; -> b0_sub_D6B9
  E54B: BD BD 2A        JSR    $BD2A                ; -> cal_run_all_channels
  E54E: E6 E4           LDB    ,S
  E550: 86 06           LDA    #$06
  E552: 3D              MUL
  E553: C3 42 6D        ADDD   #$426D
  E556: 8E 00 05        LDX    #$0005
  E559: 30 8B           LEAX   D,X
  E55B: E6 84           LDB    ,X
  E55D: 4F              CLRA
  E55E: 34 06           PSHS   A,B
  E560: E6 62           LDB    2,S
  E562: 86 06           LDA    #$06
  E564: 3D              MUL
  E565: C3 42 6D        ADDD   #$426D
  E568: 8E 00 04        LDX    #$0004
  E56B: 30 8B           LEAX   D,X
  E56D: E6 84           LDB    ,X
  E56F: 4F              CLRA
  E570: 34 06           PSHS   A,B
  E572: E6 64           LDB    4,S
  E574: 86 06           LDA    #$06
  E576: 3D              MUL
  E577: C3 42 6D        ADDD   #$426D
  E57A: 8E 00 03        LDX    #$0003
  E57D: 30 8B           LEAX   D,X
  E57F: E6 84           LDB    ,X
  E581: 4F              CLRA
  E582: 34 06           PSHS   A,B
  E584: E6 66           LDB    6,S
  E586: 86 06           LDA    #$06
  E588: 3D              MUL
  E589: C3 42 6D        ADDD   #$426D
  E58C: 8E 00 02        LDX    #$0002
  E58F: 30 8B           LEAX   D,X
  E591: E6 84           LDB    ,X
  E593: 4F              CLRA
  E594: 34 06           PSHS   A,B
  E596: E6 68           LDB    8,S
  E598: 86 06           LDA    #$06
  E59A: 3D              MUL
  E59B: C3 42 6D        ADDD   #$426D
  E59E: 8E 00 01        LDX    #$0001
  E5A1: 30 8B           LEAX   D,X
  E5A3: E6 84           LDB    ,X
  E5A5: 4F              CLRA
  E5A6: 34 06           PSHS   A,B
  E5A8: E6 6A           LDB    10,S
  E5AA: 86 06           LDA    #$06
  E5AC: 3D              MUL
  E5AD: 8E 42 6D        LDX    #$426D
  E5B0: E6 8B           LDB    D,X
  E5B2: 4F              CLRA
  E5B3: 34 06           PSHS   A,B
  E5B5: CC F5 F1        LDD    #$F5F1
  E5B8: 34 06           PSHS   A,B
  E5BA: 8E 42 32        LDX    #$4232
  E5BD: 1F 10           TFR    X,D
  E5BF: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E5C2: 32 6E           LEAS   14,S
  E5C4: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E5C7: F6 41 98        LDB    $4198
  E5CA: 27 03           BEQ    $E5CF
  E5CC: 32 61           LEAS   1,S
  E5CE: 39              RTS
  E5CF: E6 E4           LDB    ,S
  E5D1: 86 06           LDA    #$06
  E5D3: 3D              MUL
  E5D4: C3 41 78        ADDD   #$4178
  E5D7: 8E 00 05        LDX    #$0005
  E5DA: 30 8B           LEAX   D,X
  E5DC: E6 84           LDB    ,X
  E5DE: 4F              CLRA
  E5DF: 34 06           PSHS   A,B
  E5E1: E6 62           LDB    2,S
  E5E3: 86 06           LDA    #$06
  E5E5: 3D              MUL
  E5E6: C3 41 78        ADDD   #$4178
  E5E9: 8E 00 04        LDX    #$0004
  E5EC: 30 8B           LEAX   D,X
  E5EE: E6 84           LDB    ,X
  E5F0: 4F              CLRA
  E5F1: 34 06           PSHS   A,B
  E5F3: E6 64           LDB    4,S
  E5F5: 86 06           LDA    #$06
  E5F7: 3D              MUL
  E5F8: C3 41 78        ADDD   #$4178
  E5FB: 8E 00 03        LDX    #$0003
  E5FE: 30 8B           LEAX   D,X
  E600: E6 84           LDB    ,X
  E602: 4F              CLRA
  E603: 34 06           PSHS   A,B
  E605: E6 66           LDB    6,S
  E607: 86 06           LDA    #$06
  E609: 3D              MUL
  E60A: C3 41 78        ADDD   #$4178
  E60D: 8E 00 02        LDX    #$0002
  E610: 30 8B           LEAX   D,X
  E612: E6 84           LDB    ,X
  E614: 4F              CLRA
  E615: 34 06           PSHS   A,B
  E617: E6 68           LDB    8,S
  E619: 86 06           LDA    #$06
  E61B: 3D              MUL
  E61C: C3 41 78        ADDD   #$4178
  E61F: 8E 00 01        LDX    #$0001
  E622: 30 8B           LEAX   D,X
  E624: E6 84           LDB    ,X
  E626: 4F              CLRA
  E627: 34 06           PSHS   A,B
  E629: E6 6A           LDB    10,S
  E62B: 86 06           LDA    #$06
  E62D: 3D              MUL
  E62E: 8E 41 78        LDX    #$4178
  E631: E6 8B           LDB    D,X
  E633: 4F              CLRA
  E634: 34 06           PSHS   A,B
  E636: CC F6 14        LDD    #$F614
  E639: 34 06           PSHS   A,B
  E63B: 8E 42 32        LDX    #$4232
  E63E: 1F 10           TFR    X,D
  E640: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E643: 32 6E           LEAS   14,S
  E645: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E648: F6 41 98        LDB    $4198
  E64B: 27 03           BEQ    $E650
  E64D: 32 61           LEAS   1,S
  E64F: 39              RTS
  E650: E6 E4           LDB    ,S
  E652: 86 02           LDA    #$02
  E654: 3D              MUL
  E655: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  E658: EC 8B           LDD    D,X
  E65A: 84 00           ANDA   #$00
  E65C: C4 04           ANDB   #$04
  E65E: ED 7E           STD    -2,S
  E660: 27 2E           BEQ    $E690
  E662: FC 42 1E        LDD    $421E
  E665: 34 06           PSHS   A,B
  E667: FC 41 D5        LDD    $41D5
  E66A: 34 06           PSHS   A,B
  E66C: FC 41 D9        LDD    $41D9
  E66F: 34 06           PSHS   A,B
  E671: FC 42 2E        LDD    $422E
  E674: 34 06           PSHS   A,B
  E676: CC F6 37        LDD    #$F637
  E679: 34 06           PSHS   A,B
  E67B: 8E 42 32        LDX    #$4232
  E67E: 1F 10           TFR    X,D
  E680: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E683: 32 6A           LEAS   10,S
  E685: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E688: F6 41 98        LDB    $4198
  E68B: 27 03           BEQ    $E690
  E68D: 32 61           LEAS   1,S
  E68F: 39              RTS
  E690: 32 61           LEAS   1,S
  E692: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_E693 @ $E693: Bank 0 subroutine @ $E693
; -------------------------------------------------------------------------
b0_sub_E693:
  E693: 34 04           PSHS   B
  E695: CC F6 61        LDD    #$F661
  E698: 34 06           PSHS   A,B
  E69A: 8E 42 32        LDX    #$4232
  E69D: 1F 10           TFR    X,D
  E69F: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E6A2: 32 62           LEAS   2,S
  E6A4: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E6A7: F6 41 98        LDB    $4198
  E6AA: 27 03           BEQ    $E6AF
  E6AC: 32 61           LEAS   1,S
  E6AE: 39              RTS
  E6AF: E6 E4           LDB    ,S
  E6B1: 4F              CLRA
  E6B2: C3 00 61        ADDD   #$0061
  E6B5: 34 06           PSHS   A,B
  E6B7: CC F6 63        LDD    #$F663
  E6BA: 34 06           PSHS   A,B
  E6BC: 8E 42 32        LDX    #$4232
  E6BF: 1F 10           TFR    X,D
  E6C1: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E6C4: 32 64           LEAS   4,S
  E6C6: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E6C9: F6 41 98        LDB    $4198
  E6CC: 27 03           BEQ    $E6D1
  E6CE: 32 61           LEAS   1,S
  E6D0: 39              RTS
  E6D1: E6 E4           LDB    ,S
  E6D3: 4F              CLRA
  E6D4: BD D9 F3        JSR    $D9F3                ; -> b0_sub_D9F3
  E6D7: E6 E4           LDB    ,S
  E6D9: 4F              CLRA
  E6DA: 8E 3F 7A        LDX    #$3F7A
  E6DD: E6 8B           LDB    D,X
  E6DF: C1 00           CMPB   #$00
  E6E1: 26 EE           BNE    $E6D1
  E6E3: BD BF 0F        JSR    $BF0F                ; -> b0_sub_BF0F
  E6E6: BD BD 2A        JSR    $BD2A                ; -> cal_run_all_channels
  E6E9: E6 E4           LDB    ,S
  E6EB: 86 10           LDA    #$10
  E6ED: 3D              MUL
  E6EE: C3 41 A8        ADDD   #$41A8
  E6F1: 8E 00 0C        LDX    #$000C
  E6F4: 30 8B           LEAX   D,X
  E6F6: EC 02           LDD    2,X
  E6F8: EE 84           LDU    ,X
  E6FA: 34 06           PSHS   A,B
  E6FC: 34 40           PSHS   U
  E6FE: E6 64           LDB    4,S
  E700: 86 10           LDA    #$10
  E702: 3D              MUL
  E703: C3 41 A8        ADDD   #$41A8
  E706: 8E 00 08        LDX    #$0008
  E709: 30 8B           LEAX   D,X
  E70B: EC 02           LDD    2,X
  E70D: EE 84           LDU    ,X
  E70F: 34 06           PSHS   A,B
  E711: 34 40           PSHS   U
  E713: E6 68           LDB    8,S
  E715: 86 10           LDA    #$10
  E717: 3D              MUL
  E718: C3 41 A8        ADDD   #$41A8
  E71B: 8E 00 04        LDX    #$0004
  E71E: 30 8B           LEAX   D,X
  E720: EC 02           LDD    2,X
  E722: EE 84           LDU    ,X
  E724: 34 06           PSHS   A,B
  E726: 34 40           PSHS   U
  E728: E6 6C           LDB    12,S
  E72A: 86 10           LDA    #$10
  E72C: 3D              MUL
  E72D: 8E 41 A8        LDX    #$41A8
  E730: 30 8B           LEAX   D,X
  E732: EC 02           LDD    2,X
  E734: EE 84           LDU    ,X
  E736: 34 06           PSHS   A,B
  E738: 34 40           PSHS   U
  E73A: CC F6 76        LDD    #$F676
  E73D: 34 06           PSHS   A,B
  E73F: 8E 42 32        LDX    #$4232
  E742: 1F 10           TFR    X,D
  E744: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E747: 32 E8 12        LEAS   18,S
  E74A: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E74D: F6 41 98        LDB    $4198
  E750: 27 03           BEQ    $E755
  E752: 32 61           LEAS   1,S
  E754: 39              RTS
  E755: E6 E4           LDB    ,S
  E757: 86 10           LDA    #$10
  E759: 3D              MUL
  E75A: C3 3C F4        ADDD   #$3CF4
  E75D: 8E 00 0C        LDX    #$000C
  E760: 30 8B           LEAX   D,X
  E762: EC 02           LDD    2,X
  E764: EE 84           LDU    ,X
  E766: 34 06           PSHS   A,B
  E768: 34 40           PSHS   U
  E76A: E6 64           LDB    4,S
  E76C: 86 10           LDA    #$10
  E76E: 3D              MUL
  E76F: C3 3C F4        ADDD   #$3CF4
  E772: 8E 00 08        LDX    #$0008
  E775: 30 8B           LEAX   D,X
  E777: EC 02           LDD    2,X
  E779: EE 84           LDU    ,X
  E77B: 34 06           PSHS   A,B
  E77D: 34 40           PSHS   U
  E77F: E6 68           LDB    8,S
  E781: 86 10           LDA    #$10
  E783: 3D              MUL
  E784: C3 3C F4        ADDD   #$3CF4
  E787: 8E 00 04        LDX    #$0004
  E78A: 30 8B           LEAX   D,X
  E78C: EC 02           LDD    2,X
  E78E: EE 84           LDU    ,X
  E790: 34 06           PSHS   A,B
  E792: 34 40           PSHS   U
  E794: E6 6C           LDB    12,S
  E796: 86 10           LDA    #$10
  E798: 3D              MUL
  E799: 8E 3C F4        LDX    #$3CF4
  E79C: 30 8B           LEAX   D,X
  E79E: EC 02           LDD    2,X
  E7A0: EE 84           LDU    ,X
  E7A2: 34 06           PSHS   A,B
  E7A4: 34 40           PSHS   U
  E7A6: CC F6 98        LDD    #$F698
  E7A9: 34 06           PSHS   A,B
  E7AB: 8E 42 32        LDX    #$4232
  E7AE: 1F 10           TFR    X,D
  E7B0: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E7B3: 32 E8 12        LEAS   18,S
  E7B6: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E7B9: F6 41 98        LDB    $4198
  E7BC: 27 03           BEQ    $E7C1
  E7BE: 32 61           LEAS   1,S
  E7C0: 39              RTS
  E7C1: E6 E4           LDB    ,S
  E7C3: 86 02           LDA    #$02
  E7C5: 3D              MUL
  E7C6: 8E 3F CB        LDX    #$3FCB               ; CAL_CH_PTR_ARR
  E7C9: EC 8B           LDD    D,X
  E7CB: 84 00           ANDA   #$00
  E7CD: C4 08           ANDB   #$08
  E7CF: ED 7E           STD    -2,S
  E7D1: 27 2E           BEQ    $E801
  E7D3: FC 41 74        LDD    $4174
  E7D6: 34 06           PSHS   A,B
  E7D8: FC 3F C1        LDD    $3FC1
  E7DB: 34 06           PSHS   A,B
  E7DD: FC 41 D9        LDD    $41D9
  E7E0: 34 06           PSHS   A,B
  E7E2: FC 42 2E        LDD    $422E
  E7E5: 34 06           PSHS   A,B
  E7E7: CC F6 BB        LDD    #$F6BB
  E7EA: 34 06           PSHS   A,B
  E7EC: 8E 42 32        LDX    #$4232
  E7EF: 1F 10           TFR    X,D
  E7F1: BD 87 6D        JSR    $876D                ; -> far_b1_sprintf_wrapper
  E7F4: 32 6A           LEAS   10,S
  E7F6: BD 86 6A        JSR    $866A                ; -> far_b1_console_flush
  E7F9: F6 41 98        LDB    $4198
  E7FC: 27 03           BEQ    $E801
  E7FE: 32 61           LEAS   1,S
  E800: 39              RTS
  E801: 32 61           LEAS   1,S
  E803: 39              RTS

; -------------------------------------------------------------------------
; b0_sub_E804 @ $E804: Bank 0 subroutine @ $E804
; -------------------------------------------------------------------------
b0_sub_E804:
  E804: 34 06           PSHS   A,B
  E806: 32 7E           LEAS   -2,S
  E808: EC 62           LDD    2,S
  E80A: 10 83 00 00     CMPD   #$0000
  E80E: 2D 04           BLT    $E814
  E810: ED E4           STD    ,S
  E812: 20 08           BRA    $E81C
  E814: EC 62           LDD    2,S
  E816: 40              NEGA
  E817: 50              NEGB
  E818: 82 00           SBCA   #$00
  E81A: ED E4           STD    ,S
  E81C: EC E4           LDD    ,S
  E81E: 32 64           LEAS   4,S
  E820: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_E821 @ $E821: Bank 0 C/float runtime helper @ $E821
; -------------------------------------------------------------------------
crt_b0_E821:
  E821: 34 06           PSHS   A,B
  E823: 32 7E           LEAS   -2,S
  E825: EC 62           LDD    2,S
  E827: ED E4           STD    ,S
  E829: AE 66           LDX    6,S
  E82B: E6 80           LDB    ,X+
  E82D: AF 66           STX    6,S
  E82F: AE E4           LDX    ,S
  E831: E7 80           STB    ,X+
  E833: AF E4           STX    ,S
  E835: 5D              TSTB
  E836: 26 F1           BNE    $E829
  E838: EC 62           LDD    2,S
  E83A: 32 64           LEAS   4,S
  E83C: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_E83D @ $E83D: Bank 0 C/float runtime helper @ $E83D
; -------------------------------------------------------------------------
crt_b0_E83D:
  E83D: 34 06           PSHS   A,B
  E83F: EC 66           LDD    6,S
  E841: 10 83 00 00     CMPD   #$0000
  E845: 2F 07           BLE    $E84E
  E847: EC 64           LDD    4,S
  E849: 10 A3 E4        CMPD   ,S
  E84C: 26 26           BNE    $E874
  E84E: 5F              CLRB
  E84F: 4F              CLRA
  E850: 32 62           LEAS   2,S
  E852: 39              RTS
  E853: EC 66           LDD    6,S
  E855: 83 00 01        SUBD   #$0001
  E858: ED 66           STD    6,S
  E85A: 10 83 00 00     CMPD   #$0000
  E85E: 26 05           BNE    $E865
  E860: 5F              CLRB
  E861: 4F              CLRA
  E862: 32 62           LEAS   2,S
  E864: 39              RTS
  E865: AE E4           LDX    ,S
  E867: E6 80           LDB    ,X+
  E869: AF E4           STX    ,S
  E86B: C1 00           CMPB   #$00
  E86D: 26 05           BNE    $E874
  E86F: 5F              CLRB
  E870: 4F              CLRA
  E871: 32 62           LEAS   2,S
  E873: 39              RTS
  E874: AE 64           LDX    4,S
  E876: E6 80           LDB    ,X+
  E878: AF 64           STX    4,S
  E87A: E1 F4           CMPB   [,S]
  E87C: 27 D5           BEQ    $E853
  E87E: AE 64           LDX    4,S
  E880: E6 1F           LDB    -1,X
  E882: 4F              CLRA
  E883: 34 06           PSHS   A,B
  E885: E6 F8 02        LDB    [2,S]
  E888: 4F              CLRA
  E889: A3 E1           SUBD   ,S++
  E88B: 32 62           LEAS   2,S
  E88D: 39              RTS
  E88E: 8D 51           BSR    $E8E1                ; -> crt_b0_E8E1
  E890: ED 02           STD    2,X
  E892: EF 84           STU    ,X
  E894: 39              RTS
  E895: 30 62           LEAX   2,S
  E897: 8D 48           BSR    $E8E1                ; -> crt_b0_E8E1
  E899: AE E4           LDX    ,S
  E89B: 32 66           LEAS   6,S
  E89D: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_E89F @ $E89F: Bank 0 C/float runtime helper @ $E89F
; -------------------------------------------------------------------------
crt_b0_E89F:
  E89F: AE E4           LDX    ,S
  E8A1: 8D 3E           BSR    $E8E1                ; -> crt_b0_E8E1
  E8A3: 35 10           PULS   X
  E8A5: 6E 04           JMP    4,X
  E8A7: 34 16           PSHS   A,B,X
  E8A9: 34 40           PSHS   U
  E8AB: EC 02           LDD    2,X
  E8AD: EE 84           LDU    ,X
  E8AF: 30 E4           LEAX   ,S
  E8B1: 8D 1B           BSR    $E8CE                ; -> crt_b0_E8CE
  E8B3: 32 64           LEAS   4,S
  E8B5: 35 10           PULS   X
  E8B7: ED 02           STD    2,X
  E8B9: EF 84           STU    ,X
  E8BB: 39              RTS
  E8BC: 30 62           LEAX   2,S
  E8BE: 8D 0E           BSR    $E8CE                ; -> crt_b0_E8CE
  E8C0: AE E4           LDX    ,S
  E8C2: 32 66           LEAS   6,S
  E8C4: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_E8C6 @ $E8C6: Bank 0 C/float runtime helper @ $E8C6
; -------------------------------------------------------------------------
crt_b0_E8C6:
  E8C6: AE E4           LDX    ,S
  E8C8: 8D 04           BSR    $E8CE                ; -> crt_b0_E8CE
  E8CA: 35 10           PULS   X
  E8CC: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_E8CE @ $E8CE: Bank 0 C/float runtime helper @ $E8CE
; -------------------------------------------------------------------------
crt_b0_E8CE:
  E8CE: 34 10           PSHS   X
  E8D0: 17 03 34        LBSR   $EC07                ; -> crt_b0_EC07
  E8D3: 34 01           PSHS   CC
  E8D5: EC 84           LDD    ,X
  E8D7: 88 80           EORA   #$80
  E8D9: 1F 03           TFR    D,U
  E8DB: EC 02           LDD    2,X
  E8DD: 35 01           PULS   CC
  E8DF: 20 0D           BRA    $E8EE

; -------------------------------------------------------------------------
; crt_b0_E8E1 @ $E8E1: Bank 0 C/float runtime helper @ $E8E1
; -------------------------------------------------------------------------
crt_b0_E8E1:
  E8E1: 34 10           PSHS   X
  E8E3: 17 03 21        LBSR   $EC07                ; -> crt_b0_EC07
  E8E6: 34 01           PSHS   CC
  E8E8: EC 02           LDD    2,X
  E8EA: EE 84           LDU    ,X
  E8EC: 35 01           PULS   CC
  E8EE: 2B 0F           BMI    $E8FF
  E8F0: 25 12           BCS    $E904
  E8F2: 27 34           BEQ    $E928
  E8F4: 17 03 10        LBSR   $EC07                ; -> crt_b0_EC07
  E8F7: 2B 28           BMI    $E921
  E8F9: 25 26           BCS    $E921
  E8FB: 27 0E           BEQ    $E90B
  E8FD: 8D 3E           BSR    $E93D                ; -> crt_b0_E93D
  E8FF: 17 03 7F        LBSR   $EC81                ; -> crt_b0_EC81
  E902: 35 90           PULS   X,PC
  E904: 17 03 00        LBSR   $EC07                ; -> crt_b0_EC07
  E907: 2B 18           BMI    $E921
  E909: 25 04           BCS    $E90F
  E90B: 32 67           LEAS   7,S
  E90D: 20 F0           BRA    $E8FF
  E90F: A6 E4           LDA    ,S
  E911: A1 67           CMPA   7,S
  E913: 32 67           LEAS   7,S
  E915: 27 E8           BEQ    $E8FF
  E917: 86 04           LDA    #$04
  E919: A7 63           STA    3,S
  E91B: EC 69           LDD    9,S
  E91D: ED 64           STD    4,S
  E91F: 20 DE           BRA    $E8FF
  E921: 17 03 5D        LBSR   $EC81                ; -> crt_b0_EC81
  E924: 32 67           LEAS   7,S
  E926: 35 90           PULS   X,PC
  E928: 17 02 DC        LBSR   $EC07                ; -> crt_b0_EC07
  E92B: 2B F4           BMI    $E921
  E92D: 25 F2           BCS    $E921
  E92F: 26 F0           BNE    $E921
  E931: A6 E4           LDA    ,S
  E933: A1 67           CMPA   7,S
  E935: 32 67           LEAS   7,S
  E937: 27 C6           BEQ    $E8FF
  E939: 6F E4           CLR    ,S
  E93B: 20 C2           BRA    $E8FF

; -------------------------------------------------------------------------
; crt_b0_E93D @ $E93D: Bank 0 C/float runtime helper @ $E93D
; -------------------------------------------------------------------------
crt_b0_E93D:
  E93D: 6F E2           CLR    ,-S
  E93F: 6F E2           CLR    ,-S
  E941: 30 6C           LEAX   12,S
  E943: EE 65           LDU    5,S
  E945: 11 A3 84        CMPU   ,X
  E948: 27 30           BEQ    $E97A
  E94A: 2E 15           BGT    $E961
  E94C: 33 41           LEAU   1,U
  E94E: 64 67           LSR    7,S
  E950: 66 68           ROR    8,S
  E952: 66 69           ROR    9,S
  E954: 66 6A           ROR    10,S
  E956: E6 61           LDB    1,S
  E958: 56              RORB
  E959: 24 02           BCC    $E95D
  E95B: CA 01           ORB    #$01
  E95D: E7 61           STB    1,S
  E95F: 20 E4           BRA    $E945
  E961: 6C 01           INC    1,X
  E963: 26 02           BNE    $E967
  E965: 6C 84           INC    ,X
  E967: 64 02           LSR    2,X
  E969: 66 03           ROR    3,X
  E96B: 66 04           ROR    4,X
  E96D: 66 05           ROR    5,X
  E96F: E6 E4           LDB    ,S
  E971: 56              RORB
  E972: 24 02           BCC    $E976
  E974: CA 01           ORB    #$01
  E976: E7 E4           STB    ,S
  E978: 20 CB           BRA    $E945
  E97A: A6 6B           LDA    11,S
  E97C: A1 64           CMPA   4,S
  E97E: 26 3C           BNE    $E9BC
  E980: E6 E4           LDB    ,S
  E982: EB 61           ADDB   1,S
  E984: E7 E4           STB    ,S
  E986: EC 04           LDD    4,X
  E988: E9 6A           ADCB   10,S
  E98A: A9 69           ADCA   9,S
  E98C: ED 04           STD    4,X
  E98E: EC 02           LDD    2,X
  E990: E9 68           ADCB   8,S
  E992: A9 67           ADCA   7,S
  E994: ED 02           STD    2,X
  E996: 24 1C           BCC    $E9B4
  E998: 66 02           ROR    2,X
  E99A: 66 03           ROR    3,X
  E99C: 66 04           ROR    4,X
  E99E: 66 05           ROR    5,X
  E9A0: E6 E4           LDB    ,S
  E9A2: 56              RORB
  E9A3: 24 02           BCC    $E9A7
  E9A5: 8A 01           ORA    #$01
  E9A7: E7 E4           STB    ,S
  E9A9: EC 84           LDD    ,X
  E9AB: C3 00 01        ADDD   #$0001
  E9AE: ED 84           STD    ,X
  E9B0: 10 29 00 87     LBVS   $EA3B
  E9B4: E6 E4           LDB    ,S
  E9B6: EE 62           LDU    2,S
  E9B8: 32 6B           LEAS   11,S
  E9BA: 6E C4           JMP    ,U
  E9BC: 30 02           LEAX   2,X
  E9BE: 33 67           LEAU   7,S
  E9C0: EC E4           LDD    ,S
  E9C2: 6D 6B           TST    11,S
  E9C4: 27 04           BEQ    $E9CA
  E9C6: 1E 31           EXG    U,X
  E9C8: 1E 89           EXG    A,B
  E9CA: 6F 6B           CLR    11,S
  E9CC: E7 E2           STB    ,-S
  E9CE: A0 E0           SUBA   ,S+
  E9D0: A7 E4           STA    ,S
  E9D2: EC 02           LDD    2,X
  E9D4: E2 43           SBCB   3,U
  E9D6: A2 42           SBCA   2,U
  E9D8: ED E8 10        STD    16,S
  E9DB: EC 84           LDD    ,X
  E9DD: E2 41           SBCB   1,U
  E9DF: A2 C4           SBCA   ,U
  E9E1: ED 6E           STD    14,S
  E9E3: 24 27           BCC    $EA0C
  E9E5: 86 80           LDA    #$80
  E9E7: A7 6B           STA    11,S
  E9E9: 63 6E           COM    14,S
  E9EB: 63 6F           COM    15,S
  E9ED: 63 E8 10        COM    16,S
  E9F0: 63 E8 11        COM    17,S
  E9F3: A6 E4           LDA    ,S
  E9F5: 43              COMA
  E9F6: 8B 01           ADDA   #$01
  E9F8: A7 E4           STA    ,S
  E9FA: EC E8 10        LDD    16,S
  E9FD: C9 00           ADCB   #$00
  E9FF: 89 00           ADCA   #$00
  EA01: ED E8 10        STD    16,S
  EA04: EC 6E           LDD    14,S
  EA06: C9 00           ADCB   #$00
  EA08: 89 00           ADCA   #$00
  EA0A: ED 6E           STD    14,S
  EA0C: 6D E4           TST    ,S
  EA0E: 26 10           BNE    $EA20
  EA10: EC 6E           LDD    14,S
  EA12: 26 0C           BNE    $EA20
  EA14: EC E8 10        LDD    16,S
  EA17: 26 07           BNE    $EA20
  EA19: CC 80 00        LDD    #$8000
  EA1C: ED 6C           STD    12,S
  EA1E: 20 94           BRA    $E9B4
  EA20: 6D 6E           TST    14,S
  EA22: 2B 90           BMI    $E9B4
  EA24: EC 6C           LDD    12,S
  EA26: 83 00 01        SUBD   #$0001
  EA29: 29 89           BVS    $E9B4
  EA2B: ED 6C           STD    12,S
  EA2D: 68 E4           ASL    ,S
  EA2F: 69 E8 11        ROL    17,S
  EA32: 69 E8 10        ROL    16,S
  EA35: 69 6F           ROL    15,S
  EA37: 69 6E           ROL    14,S
  EA39: 20 E5           BRA    $EA20
  EA3B: CC 7F FF        LDD    #$7FFF
  EA3E: ED 6C           STD    12,S
  EA40: 4F              CLRA
  EA41: 5F              CLRB
  EA42: A7 E4           STA    ,S
  EA44: ED 6E           STD    14,S
  EA46: ED E8 10        STD    16,S
  EA49: 16 FF 68        LBRA   $E9B4
  EA4C: 30 62           LEAX   2,S
  EA4E: 8D 0C           BSR    $EA5C                ; -> crt_b0_EA5C
  EA50: 35 10           PULS   X
  EA52: 32 64           LEAS   4,S
  EA54: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_EA56 @ $EA56: Bank 0 C/float runtime helper @ $EA56
; -------------------------------------------------------------------------
crt_b0_EA56:
  EA56: 35 10           PULS   X
  EA58: 8D 02           BSR    $EA5C                ; -> crt_b0_EA5C
  EA5A: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_EA5C @ $EA5C: Bank 0 C/float runtime helper @ $EA5C
; -------------------------------------------------------------------------
crt_b0_EA5C:
  EA5C: 34 10           PSHS   X
  EA5E: 1E 03           EXG    D,U
  EA60: 4D              TSTA
  EA61: 2A 02           BPL    $EA65
  EA63: 8D 2C           BSR    $EA91                ; -> crt_b0_EA91
  EA65: 34 46           PSHS   A,B,U
  EA67: EE 02           LDU    2,X
  EA69: EC 84           LDD    ,X
  EA6B: 2A 02           BPL    $EA6F
  EA6D: 8D 22           BSR    $EA91                ; -> crt_b0_EA91
  EA6F: AE E4           LDX    ,S
  EA71: ED E4           STD    ,S
  EA73: EC 62           LDD    2,S
  EA75: EF 62           STU    2,S
  EA77: A3 62           SUBD   2,S
  EA79: 34 01           PSHS   CC
  EA7B: 1F 10           TFR    X,D
  EA7D: E2 62           SBCB   2,S
  EA7F: 1F A9           TFR    CC,B
  EA81: E4 E0           ANDB   ,S+
  EA83: CA FB           ORB    #$FB
  EA85: A2 E4           SBCA   ,S
  EA87: 34 01           PSHS   CC
  EA89: E4 E0           ANDB   ,S+
  EA8B: 1F 9A           TFR    B,CC
  EA8D: 32 64           LEAS   4,S
  EA8F: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b0_EA91 @ $EA91: Bank 0 C/float runtime helper @ $EA91
; -------------------------------------------------------------------------
crt_b0_EA91:
  EA91: 88 80           EORA   #$80
  EA93: 43              COMA
  EA94: 53              COMB
  EA95: 1E 30           EXG    U,D
  EA97: 43              COMA
  EA98: 53              COMB
  EA99: C3 00 01        ADDD   #$0001
  EA9C: 24 02           BCC    $EAA0
  EA9E: 33 41           LEAU   1,U
  EAA0: 1E 30           EXG    U,D
  EAA2: 39              RTS
  EAA3: 34 16           PSHS   A,B,X
  EAA5: 34 40           PSHS   U
  EAA7: EC 02           LDD    2,X
  EAA9: EE 84           LDU    ,X
  EAAB: 30 E4           LEAX   ,S
  EAAD: 8D 1B           BSR    $EACA                ; -> crt_b0_EACA
  EAAF: 32 64           LEAS   4,S
  EAB1: 35 10           PULS   X
  EAB3: ED 02           STD    2,X
  EAB5: EF 84           STU    ,X
  EAB7: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_EAB8 @ $EAB8: Bank 0 C/float runtime helper @ $EAB8
; -------------------------------------------------------------------------
crt_b0_EAB8:
  EAB8: 30 62           LEAX   2,S
  EABA: 8D 0E           BSR    $EACA                ; -> crt_b0_EACA
  EABC: AE E4           LDX    ,S
  EABE: 32 66           LEAS   6,S
  EAC0: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_EAC2 @ $EAC2: Bank 0 C/float runtime helper @ $EAC2
; -------------------------------------------------------------------------
crt_b0_EAC2:
  EAC2: AE E4           LDX    ,S
  EAC4: 8D 04           BSR    $EACA                ; -> crt_b0_EACA
  EAC6: 35 10           PULS   X
  EAC8: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_EACA @ $EACA: Bank 0 C/float runtime helper @ $EACA
; -------------------------------------------------------------------------
crt_b0_EACA:
  EACA: 34 10           PSHS   X
  EACC: 17 01 38        LBSR   $EC07                ; -> crt_b0_EC07
  EACF: 2B 13           BMI    $EAE4
  EAD1: 25 16           BCS    $EAE9
  EAD3: 27 43           BEQ    $EB18
  EAD5: EC 02           LDD    2,X
  EAD7: EE 84           LDU    ,X
  EAD9: 17 01 2B        LBSR   $EC07                ; -> crt_b0_EC07
  EADC: 2B 20           BMI    $EAFE
  EADE: 25 4D           BCS    $EB2D
  EAE0: 27 58           BEQ    $EB3A
  EAE2: 8D 5B           BSR    $EB3F                ; -> crt_b0_EB3F
  EAE4: 17 01 9A        LBSR   $EC81                ; -> crt_b0_EC81
  EAE7: 35 90           PULS   X,PC
  EAE9: EC 02           LDD    2,X
  EAEB: EE 84           LDU    ,X
  EAED: 17 01 17        LBSR   $EC07                ; -> crt_b0_EC07
  EAF0: 2B 0C           BMI    $EAFE
  EAF2: 25 18           BCS    $EB0C
  EAF4: A6 67           LDA    7,S
  EAF6: A8 E4           EORA   ,S
  EAF8: A7 67           STA    7,S
  EAFA: 32 67           LEAS   7,S
  EAFC: 20 E6           BRA    $EAE4
  EAFE: 17 01 80        LBSR   $EC81                ; -> crt_b0_EC81
  EB01: 32 67           LEAS   7,S
  EB03: 35 90           PULS   X,PC
  EB05: CC 7F FF        LDD    #$7FFF
  EB08: ED 68           STD    8,S
  EB0A: 6C 6A           INC    10,S
  EB0C: 32 67           LEAS   7,S
  EB0E: 6C 63           INC    3,S
  EB10: 6F E4           CLR    ,S
  EB12: EC 69           LDD    9,S
  EB14: ED 64           STD    4,S
  EB16: 20 CC           BRA    $EAE4
  EB18: EC 02           LDD    2,X
  EB1A: EE 84           LDU    ,X
  EB1C: 17 00 E8        LBSR   $EC07                ; -> crt_b0_EC07
  EB1F: 27 E4           BEQ    $EB05
  EB21: 2B DB           BMI    $EAFE
  EB23: A6 67           LDA    7,S
  EB25: A8 E4           EORA   ,S
  EB27: A7 67           STA    7,S
  EB29: 32 67           LEAS   7,S
  EB2B: 20 B7           BRA    $EAE4
  EB2D: CC 80 00        LDD    #$8000
  EB30: ED 61           STD    1,S
  EB32: A6 67           LDA    7,S
  EB34: A8 E4           EORA   ,S
  EB36: A7 E4           STA    ,S
  EB38: 20 C4           BRA    $EAFE
  EB3A: CC 7F FF        LDD    #$7FFF
  EB3D: 20 F1           BRA    $EB30

; -------------------------------------------------------------------------
; crt_b0_EB3F @ $EB3F: Bank 0 C/float runtime helper @ $EB3F
; -------------------------------------------------------------------------
crt_b0_EB3F:
  EB3F: 4F              CLRA
  EB40: 5F              CLRB
  EB41: ED E3           STD    ,--S
  EB43: ED E3           STD    ,--S
  EB45: A6 66           LDA    6,S
  EB47: A8 6D           EORA   13,S
  EB49: A7 6D           STA    13,S
  EB4B: EC 6E           LDD    14,S
  EB4D: A3 67           SUBD   7,S
  EB4F: 28 07           BVC    $EB58
  EB51: 10 25 00 95     LBCS   $EBEA
  EB55: 16 00 8D        LBRA   $EBE5
  EB58: 83 00 01        SUBD   #$0001
  EB5B: ED 6E           STD    14,S
  EB5D: AE 69           LDX    9,S
  EB5F: EE 6B           LDU    11,S
  EB61: AC E8 10        CMPX   16,S
  EB64: 22 2B           BHI    $EB91
  EB66: 26 06           BNE    $EB6E
  EB68: 11 A3 E8 12     CMPU   18,S
  EB6C: 22 23           BHI    $EB91
  EB6E: EC 6E           LDD    14,S
  EB70: C3 00 01        ADDD   #$0001
  EB73: ED 6E           STD    14,S
  EB75: 10 83 7F FF     CMPD   #$7FFF
  EB79: 27 6A           BEQ    $EBE5
  EB7B: 64 E8 10        LSR    16,S
  EB7E: 66 E8 11        ROR    17,S
  EB81: 66 E8 12        ROR    18,S
  EB84: 66 E8 13        ROR    19,S
  EB87: 66 E4           ROR    ,S
  EB89: 66 61           ROR    1,S
  EB8B: 66 62           ROR    2,S
  EB8D: 66 63           ROR    3,S
  EB8F: 20 D0           BRA    $EB61
  EB91: 86 21           LDA    #$21
  EB93: A7 66           STA    6,S
  EB95: 30 E8 10        LEAX   16,S
  EB98: 6A 66           DEC    6,S
  EB9A: 27 3A           BEQ    $EBD6
  EB9C: 68 63           ASL    3,S
  EB9E: 69 62           ROL    2,S
  EBA0: 69 61           ROL    1,S
  EBA2: 69 E4           ROL    ,S
  EBA4: 69 03           ROL    3,X
  EBA6: 69 02           ROL    2,X
  EBA8: 69 01           ROL    1,X
  EBAA: 69 84           ROL    ,X
  EBAC: 25 16           BCS    $EBC4
  EBAE: EC 02           LDD    2,X
  EBB0: A3 6B           SUBD   11,S
  EBB2: 1F 03           TFR    D,U
  EBB4: EC 84           LDD    ,X
  EBB6: E2 6A           SBCB   10,S
  EBB8: A2 69           SBCA   9,S
  EBBA: 25 DC           BCS    $EB98
  EBBC: EF 02           STU    2,X
  EBBE: ED 84           STD    ,X
  EBC0: 6C 63           INC    3,S
  EBC2: 20 D4           BRA    $EB98
  EBC4: EC 02           LDD    2,X
  EBC6: A3 6B           SUBD   11,S
  EBC8: ED 02           STD    2,X
  EBCA: EC 84           LDD    ,X
  EBCC: E2 6A           SBCB   10,S
  EBCE: A2 69           SBCA   9,S
  EBD0: ED 84           STD    ,X
  EBD2: 6C 63           INC    3,S
  EBD4: 20 C2           BRA    $EB98
  EBD6: EC 62           LDD    2,S
  EBD8: ED 02           STD    2,X
  EBDA: EC E4           LDD    ,S
  EBDC: ED 84           STD    ,X
  EBDE: EE 64           LDU    4,S
  EBE0: 32 6D           LEAS   13,S
  EBE2: 5F              CLRB
  EBE3: 6E C4           JMP    ,U
  EBE5: CC 7F FF        LDD    #$7FFF
  EBE8: 20 03           BRA    $EBED
  EBEA: CC 80 00        LDD    #$8000
  EBED: ED 6E           STD    14,S
  EBEF: 4F              CLRA
  EBF0: 5F              CLRB
  EBF1: ED E8 10        STD    16,S
  EBF4: ED E8 12        STD    18,S
  EBF7: 20 E5           BRA    $EBDE
  EBF9: AE 62           LDX    2,S
  EBFB: 8D 0A           BSR    $EC07                ; -> crt_b0_EC07
  EBFD: C6 07           LDB    #$07
  EBFF: A6 E0           LDA    ,S+
  EC01: A7 80           STA    ,X+
  EC03: 5A              DECB
  EC04: 26 F9           BNE    $EBFF
  EC06: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_EC07 @ $EC07: Bank 0 C/float runtime helper @ $EC07
; -------------------------------------------------------------------------
crt_b0_EC07:
  EC07: 32 7B           LEAS   -5,S
  EC09: 1E 03           EXG    D,U
  EC0B: 6F E4           CLR    ,S
  EC0D: 58              ASLB
  EC0E: 49              ROLA
  EC0F: E7 63           STB    3,S
  EC11: 66 E4           ROR    ,S
  EC13: 1F 89           TFR    A,B
  EC15: 5D              TSTB
  EC16: 27 35           BEQ    $EC4D
  EC18: C1 FF           CMPB   #$FF
  EC1A: 27 18           BEQ    $EC34
  EC1C: 43              COMA
  EC1D: 66 63           ROR    3,S
  EC1F: C0 7F           SUBB   #$7F
  EC21: 1D              SEX
  EC22: 1C F0           ANDCC  #$F0
  EC24: 34 01           PSHS   CC
  EC26: ED 62           STD    2,S
  EC28: 1F 30           TFR    U,D
  EC2A: EE 66           LDU    6,S
  EC2C: ED 65           STD    5,S
  EC2E: 6F 67           CLR    7,S
  EC30: 35 01           PULS   CC
  EC32: 6E C4           JMP    ,U
  EC34: CC 7F FF        LDD    #$7FFF
  EC37: 64 63           LSR    3,S
  EC39: 26 0C           BNE    $EC47
  EC3B: 11 83 00 00     CMPU   #$0000
  EC3F: 26 06           BNE    $EC47
  EC41: 1C F0           ANDCC  #$F0
  EC43: 1A 01           ORCC   #$01
  EC45: 20 DD           BRA    $EC24
  EC47: 1C F0           ANDCC  #$F0
  EC49: 1A 08           ORCC   #$08
  EC4B: 20 D7           BRA    $EC24
  EC4D: CC 80 00        LDD    #$8000
  EC50: 64 63           LSR    3,S
  EC52: 26 0C           BNE    $EC60
  EC54: 11 83 00 00     CMPU   #$0000
  EC58: 26 06           BNE    $EC60
  EC5A: 1C F0           ANDCC  #$F0
  EC5C: 1A 04           ORCC   #$04
  EC5E: 20 C4           BRA    $EC24
  EC60: CC FF 81        LDD    #$FF81
  EC63: 1E 03           EXG    D,U
  EC65: 58              ASLB
  EC66: 49              ROLA
  EC67: 69 63           ROL    3,S
  EC69: 33 5F           LEAU   -1,U
  EC6B: 2A F8           BPL    $EC65
  EC6D: 1E 03           EXG    D,U
  EC6F: 20 B1           BRA    $EC22
  EC71: 1F 01           TFR    D,X
  EC73: 30 07           LEAX   7,X
  EC75: C6 07           LDB    #$07
  EC77: A6 82           LDA    ,-X
  EC79: A7 E2           STA    ,-S
  EC7B: 5A              DECB
  EC7C: 26 F9           BNE    $EC77
  EC7E: 8D 01           BSR    $EC81                ; -> crt_b0_EC81
  EC80: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_EC81 @ $EC81: Bank 0 C/float runtime helper @ $EC81
; -------------------------------------------------------------------------
crt_b0_EC81:
  EC81: EC 63           LDD    3,S
  EC83: 10 83 7F FF     CMPD   #$7FFF
  EC87: 27 64           BEQ    $ECED
  EC89: 10 83 00 7F     CMPD   #$007F
  EC8D: 2E 65           BGT    $ECF4
  EC8F: 10 83 FF 81     CMPD   #$FF81
  EC93: 2D 3A           BLT    $ECCF
  EC95: CB 7F           ADDB   #$7F
  EC97: 1F 98           TFR    B,A
  EC99: E6 68           LDB    8,S
  EC9B: C1 80           CMPB   #$80
  EC9D: 25 1F           BCS    $ECBE
  EC9F: 22 06           BHI    $ECA7
  ECA1: E6 67           LDB    7,S
  ECA3: C5 01           BITB   #$01
  ECA5: 27 17           BEQ    $ECBE
  ECA7: 6C 67           INC    7,S
  ECA9: 26 13           BNE    $ECBE
  ECAB: 6C 66           INC    6,S
  ECAD: 26 0F           BNE    $ECBE
  ECAF: 6C 65           INC    5,S
  ECB1: 26 0B           BNE    $ECBE
  ECB3: 4C              INCA
  ECB4: 81 FF           CMPA   #$FF
  ECB6: 27 3C           BEQ    $ECF4
  ECB8: 67 65           ASR    5,S
  ECBA: 66 66           ROR    6,S
  ECBC: 66 67           ROR    7,S
  ECBE: E6 65           LDB    5,S
  ECC0: 58              ASLB
  ECC1: 68 62           ASL    2,S
  ECC3: 46              RORA
  ECC4: 56              RORB
  ECC5: 1F 03           TFR    D,U
  ECC7: EC 66           LDD    6,S
  ECC9: AE E4           LDX    ,S
  ECCB: 32 69           LEAS   9,S
  ECCD: 6E 84           JMP    ,X
  ECCF: 10 83 FF 6A     CMPD   #$FF6A
  ECD3: 2D 1C           BLT    $ECF1
  ECD5: CB 7F           ADDB   #$7F
  ECD7: 64 65           LSR    5,S
  ECD9: 66 66           ROR    6,S
  ECDB: 66 67           ROR    7,S
  ECDD: A6 68           LDA    8,S
  ECDF: 46              RORA
  ECE0: 24 02           BCC    $ECE4
  ECE2: 8A 01           ORA    #$01
  ECE4: A7 68           STA    8,S
  ECE6: 5C              INCB
  ECE7: 26 EE           BNE    $ECD7
  ECE9: 1F 98           TFR    B,A
  ECEB: 20 AC           BRA    $EC99
  ECED: 86 FF           LDA    #$FF
  ECEF: 20 CD           BRA    $ECBE
  ECF1: 4F              CLRA
  ECF2: 20 02           BRA    $ECF6
  ECF4: 86 FF           LDA    #$FF
  ECF6: 6F 65           CLR    5,S
  ECF8: 6F 66           CLR    6,S
  ECFA: 6F 67           CLR    7,S
  ECFC: 20 C0           BRA    $ECBE

; -------------------------------------------------------------------------
; crt_b0_ECFE @ $ECFE: Bank 0 C/float runtime helper @ $ECFE
; -------------------------------------------------------------------------
crt_b0_ECFE:
  ECFE: 34 10           PSHS   X
  ED00: 8D 52           BSR    $ED54                ; -> crt_b0_ED54
  ED02: A6 61           LDA    1,S
  ED04: 81 7F           CMPA   #$7F
  ED06: 27 37           BEQ    $ED3F
  ED08: 6F 61           CLR    1,S
  ED0A: 81 17           CMPA   #$17
  ED0C: 27 18           BEQ    $ED26
  ED0E: 2D 0D           BLT    $ED1D
  ED10: 68 64           ASL    4,S
  ED12: 69 63           ROL    3,S
  ED14: 69 62           ROL    2,S
  ED16: 69 61           ROL    1,S
  ED18: 2B 25           BMI    $ED3F
  ED1A: 4A              DECA
  ED1B: 20 ED           BRA    $ED0A
  ED1D: 4C              INCA
  ED1E: 64 62           LSR    2,S
  ED20: 66 63           ROR    3,S
  ED22: 66 64           ROR    4,S
  ED24: 20 E4           BRA    $ED0A
  ED26: A6 E0           LDA    ,S+
  ED28: 35 46           PULS   A,B,U
  ED2A: 27 0F           BEQ    $ED3B
  ED2C: 43              COMA
  ED2D: 53              COMB
  ED2E: 1E 03           EXG    D,U
  ED30: 43              COMA
  ED31: 53              COMB
  ED32: C3 00 01        ADDD   #$0001
  ED35: 24 06           BCC    $ED3D
  ED37: 33 41           LEAU   1,U
  ED39: 20 02           BRA    $ED3D
  ED3B: 1E 03           EXG    D,U
  ED3D: 35 90           PULS   X,PC
  ED3F: 6D E4           TST    ,S
  ED41: 32 65           LEAS   5,S
  ED43: 27 07           BEQ    $ED4C
  ED45: CE 80 00        LDU    #$8000
  ED48: 4F              CLRA
  ED49: 5F              CLRB
  ED4A: 35 90           PULS   X,PC
  ED4C: CE 7F FF        LDU    #$7FFF
  ED4F: CC FF FF        LDD    #$FFFF
  ED52: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b0_ED54 @ $ED54: Bank 0 C/float runtime helper @ $ED54
; -------------------------------------------------------------------------
crt_b0_ED54:
  ED54: 32 7D           LEAS   -3,S
  ED56: 1E 03           EXG    D,U
  ED58: 6F E4           CLR    ,S
  ED5A: 58              ASLB
  ED5B: 49              ROLA
  ED5C: 66 E4           ROR    ,S
  ED5E: 80 7F           SUBA   #$7F
  ED60: A7 61           STA    1,S
  ED62: 54              LSRB
  ED63: 81 81           CMPA   #$81
  ED65: 2F 02           BLE    $ED69
  ED67: CA 80           ORB    #$80
  ED69: E7 62           STB    2,S
  ED6B: 1F 30           TFR    U,D
  ED6D: EE 63           LDU    3,S
  ED6F: ED 63           STD    3,S
  ED71: 6E C4           JMP    ,U
  ED73: 8D 17           BSR    $ED8C                ; -> crt_b0_ED8C
  ED75: ED 02           STD    2,X
  ED77: EF 84           STU    ,X
  ED79: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_ED7A @ $ED7A: Bank 0 C/float runtime helper @ $ED7A
; -------------------------------------------------------------------------
crt_b0_ED7A:
  ED7A: 30 62           LEAX   2,S
  ED7C: 8D 0E           BSR    $ED8C                ; -> crt_b0_ED8C
  ED7E: AE E4           LDX    ,S
  ED80: 32 66           LEAS   6,S
  ED82: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_ED84 @ $ED84: Bank 0 C/float runtime helper @ $ED84
; -------------------------------------------------------------------------
crt_b0_ED84:
  ED84: AE E4           LDX    ,S
  ED86: 8D 04           BSR    $ED8C                ; -> crt_b0_ED8C
  ED88: 35 10           PULS   X
  ED8A: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_ED8C @ $ED8C: Bank 0 C/float runtime helper @ $ED8C
; -------------------------------------------------------------------------
crt_b0_ED8C:
  ED8C: 34 10           PSHS   X
  ED8E: 17 FE 76        LBSR   $EC07                ; -> crt_b0_EC07
  ED91: 2B 13           BMI    $EDA6
  ED93: 25 16           BCS    $EDAB
  ED95: 27 41           BEQ    $EDD8
  ED97: EC 02           LDD    2,X
  ED99: EE 84           LDU    ,X
  ED9B: 17 FE 69        LBSR   $EC07                ; -> crt_b0_EC07
  ED9E: 2B 20           BMI    $EDC0
  EDA0: 25 4B           BCS    $EDED
  EDA2: 27 49           BEQ    $EDED
  EDA4: 8D 4F           BSR    $EDF5                ; -> crt_b0_EDF5
  EDA6: 17 FE D8        LBSR   $EC81                ; -> crt_b0_EC81
  EDA9: 35 90           PULS   X,PC
  EDAB: EC 02           LDD    2,X
  EDAD: EE 84           LDU    ,X
  EDAF: 17 FE 55        LBSR   $EC07                ; -> crt_b0_EC07
  EDB2: 2B 0C           BMI    $EDC0
  EDB4: 27 16           BEQ    $EDCC
  EDB6: A6 67           LDA    7,S
  EDB8: A8 E4           EORA   ,S
  EDBA: A7 67           STA    7,S
  EDBC: 32 67           LEAS   7,S
  EDBE: 20 E6           BRA    $EDA6
  EDC0: 17 FE BE        LBSR   $EC81                ; -> crt_b0_EC81
  EDC3: 32 67           LEAS   7,S
  EDC5: 35 90           PULS   X,PC
  EDC7: CC 7F FF        LDD    #$7FFF
  EDCA: ED 68           STD    8,S
  EDCC: 32 67           LEAS   7,S
  EDCE: 86 03           LDA    #$03
  EDD0: A7 63           STA    3,S
  EDD2: EC 69           LDD    9,S
  EDD4: ED 64           STD    4,S
  EDD6: 20 CE           BRA    $EDA6
  EDD8: EC 02           LDD    2,X
  EDDA: EE 84           LDU    ,X
  EDDC: 17 FE 28        LBSR   $EC07                ; -> crt_b0_EC07
  EDDF: 2B DF           BMI    $EDC0
  EDE1: 25 E4           BCS    $EDC7
  EDE3: A6 E4           LDA    ,S
  EDE5: A8 67           EORA   7,S
  EDE7: A7 67           STA    7,S
  EDE9: 32 67           LEAS   7,S
  EDEB: 20 B9           BRA    $EDA6
  EDED: A6 E4           LDA    ,S
  EDEF: A8 67           EORA   7,S
  EDF1: A7 E4           STA    ,S
  EDF3: 20 CB           BRA    $EDC0

; -------------------------------------------------------------------------
; crt_b0_EDF5 @ $EDF5: Bank 0 C/float runtime helper @ $EDF5
; -------------------------------------------------------------------------
crt_b0_EDF5:
  EDF5: 4F              CLRA
  EDF6: 5F              CLRB
  EDF7: ED E3           STD    ,--S
  EDF9: ED E3           STD    ,--S
  EDFB: A6 66           LDA    6,S
  EDFD: A8 6D           EORA   13,S
  EDFF: A7 6D           STA    13,S
  EE01: EC 6E           LDD    14,S
  EE03: E3 67           ADDD   7,S
  EE05: 28 06           BVC    $EE0D
  EE07: 10 25 00 7F     LBCS   $EE8A
  EE0B: 20 78           BRA    $EE85
  EE0D: C3 00 01        ADDD   #$0001
  EE10: 10 83 7F FF     CMPD   #$7FFF
  EE14: 27 6F           BEQ    $EE85
  EE16: ED 6E           STD    14,S
  EE18: 30 E8 10        LEAX   16,S
  EE1B: 86 20           LDA    #$20
  EE1D: A7 66           STA    6,S
  EE1F: 4F              CLRA
  EE20: A6 03           LDA    3,X
  EE22: 84 01           ANDA   #$01
  EE24: 27 0E           BEQ    $EE34
  EE26: EC 62           LDD    2,S
  EE28: E3 6B           ADDD   11,S
  EE2A: ED 62           STD    2,S
  EE2C: EC E4           LDD    ,S
  EE2E: E9 6A           ADCB   10,S
  EE30: A9 69           ADCA   9,S
  EE32: ED E4           STD    ,S
  EE34: 66 E4           ROR    ,S
  EE36: 66 61           ROR    1,S
  EE38: 66 62           ROR    2,S
  EE3A: 66 63           ROR    3,S
  EE3C: 66 84           ROR    ,X
  EE3E: 66 01           ROR    1,X
  EE40: 66 02           ROR    2,X
  EE42: 66 03           ROR    3,X
  EE44: 6A 66           DEC    6,S
  EE46: 26 D7           BNE    $EE1F
  EE48: 6D E4           TST    ,S
  EE4A: 2B 1B           BMI    $EE67
  EE4C: EC 6E           LDD    14,S
  EE4E: 83 00 01        SUBD   #$0001
  EE51: ED 6E           STD    14,S
  EE53: 29 35           BVS    $EE8A
  EE55: 68 03           ASL    3,X
  EE57: 69 02           ROL    2,X
  EE59: 69 01           ROL    1,X
  EE5B: 69 84           ROL    ,X
  EE5D: 69 63           ROL    3,S
  EE5F: 69 62           ROL    2,S
  EE61: 69 61           ROL    1,S
  EE63: 69 E4           ROL    ,S
  EE65: 2A E5           BPL    $EE4C
  EE67: E6 84           LDB    ,X
  EE69: 6D 01           TST    1,X
  EE6B: 26 08           BNE    $EE75
  EE6D: 6D 02           TST    2,X
  EE6F: 26 04           BNE    $EE75
  EE71: 6D 03           TST    3,X
  EE73: 27 02           BEQ    $EE77
  EE75: CA 01           ORB    #$01
  EE77: EE E4           LDU    ,S
  EE79: EF 84           STU    ,X
  EE7B: EE 62           LDU    2,S
  EE7D: EF 02           STU    2,X
  EE7F: EE 64           LDU    4,S
  EE81: 32 6D           LEAS   13,S
  EE83: 6E C4           JMP    ,U
  EE85: CC 7F FF        LDD    #$7FFF
  EE88: 20 03           BRA    $EE8D
  EE8A: CC 80 00        LDD    #$8000
  EE8D: ED 6E           STD    14,S
  EE8F: 4F              CLRA
  EE90: 5F              CLRB
  EE91: ED E8 10        STD    16,S
  EE94: ED E8 12        STD    18,S
  EE97: 20 E6           BRA    $EE7F
  EE99: 1D              SEX

; -------------------------------------------------------------------------
; crt_b0_EE9A @ $EE9A: Bank 0 C/float runtime helper @ $EE9A
; -------------------------------------------------------------------------
crt_b0_EE9A:
  EE9A: 4D              TSTA
  EE9B: 2A 0E           BPL    $EEAB
  EE9D: 40              NEGA
  EE9E: 50              NEGB
  EE9F: 82 00           SBCA   #$00
  EEA1: 8D 08           BSR    $EEAB                ; -> crt_b0_EEAB
  EEA3: 1E 03           EXG    D,U
  EEA5: 8A 80           ORA    #$80
  EEA7: 1E 03           EXG    D,U
  EEA9: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_EEAA @ $EEAA: Bank 0 C/float runtime helper @ $EEAA
; -------------------------------------------------------------------------
crt_b0_EEAA:
  EEAA: 4F              CLRA

; -------------------------------------------------------------------------
; crt_b0_EEAB @ $EEAB: Bank 0 C/float runtime helper @ $EEAB
; -------------------------------------------------------------------------
crt_b0_EEAB:
  EEAB: ED 7E           STD    -2,S
  EEAD: 27 1D           BEQ    $EECC
  EEAF: 6F E2           CLR    ,-S
  EEB1: 4D              TSTA
  EEB2: 2B 06           BMI    $EEBA
  EEB4: 58              ASLB
  EEB5: 49              ROLA
  EEB6: 6C E4           INC    ,S
  EEB8: 20 F7           BRA    $EEB1
  EEBA: 34 04           PSHS   B
  EEBC: 48              ASLA
  EEBD: C6 8E           LDB    #$8E
  EEBF: E0 61           SUBB   1,S
  EEC1: 6F 61           CLR    1,S
  EEC3: 35 40           PULS   U
  EEC5: 1E 89           EXG    A,B
  EEC7: 44              LSRA
  EEC8: 56              RORB
  EEC9: 1E 03           EXG    D,U
  EECB: 39              RTS
  EECC: CE 00 00        LDU    #$0000
  EECF: 4F              CLRA
  EED0: 5F              CLRB
  EED1: 39              RTS
  EED2: 34 10           PSHS   X
  EED4: 26 04           BNE    $EEDA
  EED6: ED 7E           STD    -2,S
  EED8: 27 4D           BEQ    $EF27
  EEDA: 32 79           LEAS   -7,S
  EEDC: 6F E4           CLR    ,S
  EEDE: 20 26           BRA    $EF06

; -------------------------------------------------------------------------
; crt_b0_EEE0 @ $EEE0: Bank 0 C/float runtime helper @ $EEE0
; -------------------------------------------------------------------------
crt_b0_EEE0:
  EEE0: 34 10           PSHS   X
  EEE2: 11 83 00 00     CMPU   #$0000
  EEE6: 26 04           BNE    $EEEC
  EEE8: ED 7E           STD    -2,S
  EEEA: 27 3B           BEQ    $EF27
  EEEC: 32 79           LEAS   -7,S
  EEEE: 6F E4           CLR    ,S
  EEF0: 1E 03           EXG    D,U
  EEF2: 4D              TSTA
  EEF3: 2A 13           BPL    $EF08
  EEF5: 1A 01           ORCC   #$01
  EEF7: 66 E4           ROR    ,S
  EEF9: 43              COMA
  EEFA: 53              COMB
  EEFB: 1E 03           EXG    D,U
  EEFD: 43              COMA
  EEFE: 53              COMB
  EEFF: C3 00 01        ADDD   #$0001
  EF02: 24 02           BCC    $EF06
  EF04: 33 41           LEAU   1,U
  EF06: 1E 03           EXG    D,U
  EF08: ED 63           STD    3,S
  EF0A: EF 65           STU    5,S
  EF0C: CC 00 1F        LDD    #$001F
  EF0F: ED 61           STD    1,S
  EF11: 6D 63           TST    3,S
  EF13: 2B 0F           BMI    $EF24
  EF15: 68 66           ASL    6,S
  EF17: 69 65           ROL    5,S
  EF19: 69 64           ROL    4,S
  EF1B: 69 63           ROL    3,S
  EF1D: 83 00 01        SUBD   #$0001
  EF20: ED 61           STD    1,S
  EF22: 20 ED           BRA    $EF11
  EF24: 17 FD 5A        LBSR   $EC81                ; -> crt_b0_EC81
  EF27: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b0_EF29 @ $EF29: Bank 0 C/float runtime helper @ $EF29
; -------------------------------------------------------------------------
crt_b0_EF29:
  EF29: 8D 15           BSR    $EF40                ; -> crt_b0_EF40
  EF2B: ED 02           STD    2,X
  EF2D: EF 84           STU    ,X
  EF2F: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_EF30 @ $EF30: Bank 0 C/float runtime helper @ $EF30
; -------------------------------------------------------------------------
crt_b0_EF30:
  EF30: 30 62           LEAX   2,S
  EF32: 8D 0C           BSR    $EF40                ; -> crt_b0_EF40
  EF34: 35 10           PULS   X
  EF36: 32 64           LEAS   4,S
  EF38: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_EF3A @ $EF3A: Bank 0 C/float runtime helper @ $EF3A
; -------------------------------------------------------------------------
crt_b0_EF3A:
  EF3A: 35 10           PULS   X
  EF3C: 8D 02           BSR    $EF40                ; -> crt_b0_EF40
  EF3E: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_EF40 @ $EF40: Bank 0 C/float runtime helper @ $EF40
; -------------------------------------------------------------------------
crt_b0_EF40:
  EF40: E3 02           ADDD   2,X
  EF42: 1E 03           EXG    D,U
  EF44: E9 01           ADCB   1,X
  EF46: A9 84           ADCA   ,X
  EF48: 1E 03           EXG    D,U
  EF4A: 39              RTS
  EF4B: 30 62           LEAX   2,S
  EF4D: 8D 0C           BSR    $EF5B                ; -> crt_b0_EF5B
  EF4F: 35 10           PULS   X
  EF51: 32 64           LEAS   4,S
  EF53: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_EF55 @ $EF55: Bank 0 C/float runtime helper @ $EF55
; -------------------------------------------------------------------------
crt_b0_EF55:
  EF55: 35 10           PULS   X
  EF57: 8D 02           BSR    $EF5B                ; -> crt_b0_EF5B
  EF59: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_EF5B @ $EF5B: Bank 0 C/float runtime helper @ $EF5B
; -------------------------------------------------------------------------
crt_b0_EF5B:
  EF5B: 34 46           PSHS   A,B,U
  EF5D: A3 02           SUBD   2,X
  EF5F: 34 01           PSHS   CC
  EF61: 1F 30           TFR    U,D
  EF63: E2 01           SBCB   1,X
  EF65: 1F A9           TFR    CC,B
  EF67: E4 E0           ANDB   ,S+
  EF69: CA FB           ORB    #$FB
  EF6B: A2 84           SBCA   ,X
  EF6D: 34 01           PSHS   CC
  EF6F: E4 E0           ANDB   ,S+
  EF71: 1F 9A           TFR    B,CC
  EF73: 35 C6           PULS   A,B,U,PC
  EF75: 34 10           PSHS   X
  EF77: 34 06           PSHS   A,B
  EF79: 34 40           PSHS   U
  EF7B: EC 02           LDD    2,X
  EF7D: EE 84           LDU    ,X
  EF7F: 30 E4           LEAX   ,S
  EF81: 17 00 8C        LBSR   $F010                ; -> crt_b0_F010
  EF84: 32 64           LEAS   4,S
  EF86: 35 10           PULS   X
  EF88: ED 02           STD    2,X
  EF8A: EF 84           STU    ,X
  EF8C: 39              RTS
  EF8D: 34 10           PSHS   X
  EF8F: 34 06           PSHS   A,B
  EF91: 34 40           PSHS   U
  EF93: EC 02           LDD    2,X
  EF95: EE 84           LDU    ,X
  EF97: 30 E4           LEAX   ,S
  EF99: 17 00 8F        LBSR   $F02B                ; -> crt_b0_F02B
  EF9C: 32 64           LEAS   4,S
  EF9E: 35 10           PULS   X
  EFA0: ED 02           STD    2,X
  EFA2: EF 84           STU    ,X
  EFA4: 39              RTS
  EFA5: 34 10           PSHS   X
  EFA7: 34 06           PSHS   A,B
  EFA9: 34 40           PSHS   U
  EFAB: EC 02           LDD    2,X
  EFAD: EE 84           LDU    ,X
  EFAF: 30 E4           LEAX   ,S
  EFB1: 17 00 BF        LBSR   $F073                ; -> crt_b0_F073
  EFB4: 32 64           LEAS   4,S
  EFB6: 35 10           PULS   X
  EFB8: ED 02           STD    2,X
  EFBA: EF 84           STU    ,X
  EFBC: 39              RTS
  EFBD: 34 10           PSHS   X
  EFBF: 34 06           PSHS   A,B
  EFC1: 34 40           PSHS   U
  EFC3: EC 02           LDD    2,X
  EFC5: EE 84           LDU    ,X
  EFC7: 30 E4           LEAX   ,S
  EFC9: 17 00 C1        LBSR   $F08D                ; -> crt_b0_F08D
  EFCC: 32 64           LEAS   4,S
  EFCE: 35 10           PULS   X
  EFD0: ED 02           STD    2,X
  EFD2: EF 84           STU    ,X
  EFD4: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_EFD5 @ $EFD5: Bank 0 C/float runtime helper @ $EFD5
; -------------------------------------------------------------------------
crt_b0_EFD5:
  EFD5: 30 62           LEAX   2,S
  EFD7: 8D 37           BSR    $F010                ; -> crt_b0_F010
  EFD9: 20 04           BRA    $EFDF

; -------------------------------------------------------------------------
; crt_b0_EFDB @ $EFDB: Bank 0 C/float runtime helper @ $EFDB
; -------------------------------------------------------------------------
crt_b0_EFDB:
  EFDB: 30 62           LEAX   2,S
  EFDD: 8D 4C           BSR    $F02B                ; -> crt_b0_F02B
  EFDF: 35 10           PULS   X
  EFE1: 32 64           LEAS   4,S
  EFE3: 6E 84           JMP    ,X
  EFE5: 30 62           LEAX   2,S
  EFE7: 17 00 89        LBSR   $F073                ; -> crt_b0_F073
  EFEA: 20 05           BRA    $EFF1
  EFEC: 30 62           LEAX   2,S
  EFEE: 17 00 9C        LBSR   $F08D                ; -> crt_b0_F08D
  EFF1: 35 10           PULS   X
  EFF3: 32 64           LEAS   4,S
  EFF5: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_EFF7 @ $EFF7: Bank 0 C/float runtime helper @ $EFF7
; -------------------------------------------------------------------------
crt_b0_EFF7:
  EFF7: 35 10           PULS   X
  EFF9: 8D 15           BSR    $F010                ; -> crt_b0_F010
  EFFB: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_EFFD @ $EFFD: Bank 0 C/float runtime helper @ $EFFD
; -------------------------------------------------------------------------
crt_b0_EFFD:
  EFFD: 35 10           PULS   X
  EFFF: 8D 2A           BSR    $F02B                ; -> crt_b0_F02B
  F001: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_F003 @ $F003: Bank 0 C/float runtime helper @ $F003
; -------------------------------------------------------------------------
crt_b0_F003:
  F003: 35 10           PULS   X
  F005: 8D 6C           BSR    $F073                ; -> crt_b0_F073
  F007: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_F009 @ $F009: Bank 0 C/float runtime helper @ $F009
; -------------------------------------------------------------------------
crt_b0_F009:
  F009: 35 10           PULS   X
  F00B: 17 00 7F        LBSR   $F08D                ; -> crt_b0_F08D
  F00E: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_F010 @ $F010: Bank 0 C/float runtime helper @ $F010
; -------------------------------------------------------------------------
crt_b0_F010:
  F010: 34 10           PSHS   X
  F012: 1E 03           EXG    D,U
  F014: 34 46           PSHS   A,B,U
  F016: EE 02           LDU    2,X
  F018: AE 84           LDX    ,X
  F01A: 34 50           PSHS   X,U
  F01C: 32 7C           LEAS   -4,S
  F01E: 30 E4           LEAX   ,S
  F020: 17 00 96        LBSR   $F0B9                ; -> crt_b0_F0B9
  F023: 32 68           LEAS   8,S
  F025: 35 46           PULS   A,B,U
  F027: 1E 03           EXG    D,U
  F029: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b0_F02B @ $F02B: Bank 0 C/float runtime helper @ $F02B
; -------------------------------------------------------------------------
crt_b0_F02B:
  F02B: 34 10           PSHS   X
  F02D: 1E 03           EXG    D,U
  F02F: 34 46           PSHS   A,B,U
  F031: A8 84           EORA   ,X
  F033: EE 02           LDU    2,X
  F035: AE 84           LDX    ,X
  F037: 34 50           PSHS   X,U
  F039: 32 7C           LEAS   -4,S
  F03B: A7 E2           STA    ,-S
  F03D: 30 69           LEAX   9,S
  F03F: 8D 18           BSR    $F059                ; -> crt_b0_F059
  F041: 30 65           LEAX   5,S
  F043: 8D 14           BSR    $F059                ; -> crt_b0_F059
  F045: 30 61           LEAX   1,S
  F047: 8D 70           BSR    $F0B9                ; -> crt_b0_F0B9
  F049: A6 E0           LDA    ,S+
  F04B: 2A 04           BPL    $F051
  F04D: 30 68           LEAX   8,S
  F04F: 8D 0C           BSR    $F05D                ; -> crt_b0_F05D
  F051: 32 68           LEAS   8,S
  F053: 35 46           PULS   A,B,U
  F055: 1E 03           EXG    D,U
  F057: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b0_F059 @ $F059: Bank 0 C/float runtime helper @ $F059
; -------------------------------------------------------------------------
crt_b0_F059:
  F059: 6D 84           TST    ,X
  F05B: 2A 15           BPL    $F072

; -------------------------------------------------------------------------
; crt_b0_F05D @ $F05D: Bank 0 C/float runtime helper @ $F05D
; -------------------------------------------------------------------------
crt_b0_F05D:
  F05D: EC 84           LDD    ,X
  F05F: 43              COMA
  F060: 53              COMB
  F061: 1F 03           TFR    D,U
  F063: EC 02           LDD    2,X
  F065: 43              COMA
  F066: 53              COMB
  F067: C3 00 01        ADDD   #$0001
  F06A: ED 02           STD    2,X
  F06C: 24 02           BCC    $F070
  F06E: 33 41           LEAU   1,U
  F070: EF 84           STU    ,X
  F072: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F073 @ $F073: Bank 0 C/float runtime helper @ $F073
; -------------------------------------------------------------------------
crt_b0_F073:
  F073: 34 10           PSHS   X
  F075: 1E 03           EXG    D,U
  F077: 34 46           PSHS   A,B,U
  F079: EE 02           LDU    2,X
  F07B: AE 84           LDX    ,X
  F07D: 34 50           PSHS   X,U
  F07F: 32 7C           LEAS   -4,S
  F081: 30 E4           LEAX   ,S
  F083: 8D 34           BSR    $F0B9                ; -> crt_b0_F0B9
  F085: 35 46           PULS   A,B,U
  F087: 1E 03           EXG    D,U
  F089: 32 68           LEAS   8,S
  F08B: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b0_F08D @ $F08D: Bank 0 C/float runtime helper @ $F08D
; -------------------------------------------------------------------------
crt_b0_F08D:
  F08D: 34 10           PSHS   X
  F08F: 1E 03           EXG    D,U
  F091: 34 46           PSHS   A,B,U
  F093: EE 02           LDU    2,X
  F095: AE 84           LDX    ,X
  F097: 34 50           PSHS   X,U
  F099: 32 7C           LEAS   -4,S
  F09B: A7 E2           STA    ,-S
  F09D: 30 69           LEAX   9,S
  F09F: 8D B8           BSR    $F059                ; -> crt_b0_F059
  F0A1: 30 65           LEAX   5,S
  F0A3: 8D B4           BSR    $F059                ; -> crt_b0_F059
  F0A5: 30 61           LEAX   1,S
  F0A7: 8D 10           BSR    $F0B9                ; -> crt_b0_F0B9
  F0A9: A6 E0           LDA    ,S+
  F0AB: 2A 04           BPL    $F0B1
  F0AD: 30 E4           LEAX   ,S
  F0AF: 8D AC           BSR    $F05D                ; -> crt_b0_F05D
  F0B1: 35 46           PULS   A,B,U
  F0B3: 1E 03           EXG    D,U
  F0B5: 32 68           LEAS   8,S
  F0B7: 35 90           PULS   X,PC

; -------------------------------------------------------------------------
; crt_b0_F0B9 @ $F0B9: Bank 0 C/float runtime helper @ $F0B9
; -------------------------------------------------------------------------
crt_b0_F0B9:
  F0B9: 4F              CLRA
  F0BA: 5F              CLRB
  F0BB: ED 84           STD    ,X
  F0BD: ED 02           STD    2,X
  F0BF: 86 21           LDA    #$21
  F0C1: A7 E2           STA    ,-S
  F0C3: 6A E4           DEC    ,S
  F0C5: 27 26           BEQ    $F0ED
  F0C7: 68 0B           ASL    11,X
  F0C9: 69 0A           ROL    10,X
  F0CB: 69 09           ROL    9,X
  F0CD: 69 08           ROL    8,X
  F0CF: 69 03           ROL    3,X
  F0D1: 69 02           ROL    2,X
  F0D3: 69 01           ROL    1,X
  F0D5: 69 84           ROL    ,X
  F0D7: EC 02           LDD    2,X
  F0D9: A3 06           SUBD   6,X
  F0DB: 1F 03           TFR    D,U
  F0DD: EC 84           LDD    ,X
  F0DF: E2 05           SBCB   5,X
  F0E1: A2 04           SBCA   4,X
  F0E3: 25 DE           BCS    $F0C3
  F0E5: EF 02           STU    2,X
  F0E7: ED 84           STD    ,X
  F0E9: 6C 0B           INC    11,X
  F0EB: 20 D6           BRA    $F0C3
  F0ED: 35 82           PULS   A,PC
  F0EF: 8D 15           BSR    $F106                ; -> crt_b0_F106
  F0F1: ED 02           STD    2,X
  F0F3: EF 84           STU    ,X
  F0F5: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F0F6 @ $F0F6: Bank 0 C/float runtime helper @ $F0F6
; -------------------------------------------------------------------------
crt_b0_F0F6:
  F0F6: 30 62           LEAX   2,S
  F0F8: 8D 0C           BSR    $F106                ; -> crt_b0_F106
  F0FA: AE E4           LDX    ,S
  F0FC: 32 66           LEAS   6,S
  F0FE: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_F100 @ $F100: Bank 0 C/float runtime helper @ $F100
; -------------------------------------------------------------------------
crt_b0_F100:
  F100: 35 10           PULS   X
  F102: 8D 02           BSR    $F106                ; -> crt_b0_F106
  F104: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_F106 @ $F106: Bank 0 C/float runtime helper @ $F106
; -------------------------------------------------------------------------
crt_b0_F106:
  F106: 34 10           PSHS   X
  F108: 1E 03           EXG    D,U
  F10A: 8D 0D           BSR    $F119                ; -> crt_b0_F119
  F10C: 1E 03           EXG    D,U
  F10E: 35 90           PULS   X,PC
  F110: 30 62           LEAX   2,S
  F112: 1E 03           EXG    D,U
  F114: 8D 03           BSR    $F119                ; -> crt_b0_F119
  F116: 1E 03           EXG    D,U
  F118: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F119 @ $F119: Bank 0 C/float runtime helper @ $F119
; -------------------------------------------------------------------------
crt_b0_F119:
  F119: 32 7C           LEAS   -4,S
  F11B: 34 46           PSHS   A,B,U
  F11D: E6 E4           LDB    ,S
  F11F: A6 03           LDA    3,X
  F121: 3D              MUL
  F122: E7 64           STB    4,S
  F124: A6 61           LDA    1,S
  F126: E6 02           LDB    2,X
  F128: 3D              MUL
  F129: EB 64           ADDB   4,S
  F12B: E7 64           STB    4,S
  F12D: A6 62           LDA    2,S
  F12F: E6 01           LDB    1,X
  F131: 3D              MUL
  F132: EB 64           ADDB   4,S
  F134: E7 64           STB    4,S
  F136: A6 63           LDA    3,S
  F138: E6 84           LDB    ,X
  F13A: 3D              MUL
  F13B: EB 64           ADDB   4,S
  F13D: E7 64           STB    4,S
  F13F: A6 61           LDA    1,S
  F141: E6 03           LDB    3,X
  F143: 3D              MUL
  F144: AB 64           ADDA   4,S
  F146: ED 64           STD    4,S
  F148: A6 62           LDA    2,S
  F14A: E6 02           LDB    2,X
  F14C: 3D              MUL
  F14D: E3 64           ADDD   4,S
  F14F: ED 64           STD    4,S
  F151: A6 63           LDA    3,S
  F153: E6 01           LDB    1,X
  F155: 3D              MUL
  F156: E3 64           ADDD   4,S
  F158: ED 64           STD    4,S
  F15A: A6 62           LDA    2,S
  F15C: E6 03           LDB    3,X
  F15E: 3D              MUL
  F15F: AB 65           ADDA   5,S
  F161: ED 65           STD    5,S
  F163: 24 02           BCC    $F167
  F165: 6C 64           INC    4,S
  F167: A6 63           LDA    3,S
  F169: E6 02           LDB    2,X
  F16B: 3D              MUL
  F16C: E3 65           ADDD   5,S
  F16E: ED 65           STD    5,S
  F170: 24 02           BCC    $F174
  F172: 6C 64           INC    4,S
  F174: A6 63           LDA    3,S
  F176: E6 03           LDB    3,X
  F178: 3D              MUL
  F179: AB 66           ADDA   6,S
  F17B: ED 66           STD    6,S
  F17D: 32 64           LEAS   4,S
  F17F: 35 46           PULS   A,B,U
  F181: C9 00           ADCB   #$00
  F183: 89 00           ADCA   #$00
  F185: 39              RTS
  F186: 30 62           LEAX   2,S
  F188: 8D 13           BSR    $F19D                ; -> crt_b0_F19D
  F18A: 35 10           PULS   X
  F18C: 32 64           LEAS   4,S
  F18E: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_F190 @ $F190: Bank 0 C/float runtime helper @ $F190
; -------------------------------------------------------------------------
crt_b0_F190:
  F190: 35 10           PULS   X
  F192: 8D 09           BSR    $F19D                ; -> crt_b0_F19D
  F194: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_F196 @ $F196: Bank 0 C/float runtime helper @ $F196
; -------------------------------------------------------------------------
crt_b0_F196:
  F196: 8D 05           BSR    $F19D                ; -> crt_b0_F19D
  F198: ED 02           STD    2,X
  F19A: EF 84           STU    ,X
  F19C: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F19D @ $F19D: Bank 0 C/float runtime helper @ $F19D
; -------------------------------------------------------------------------
crt_b0_F19D:
  F19D: 1E 30           EXG    U,D
  F19F: AA 84           ORA    ,X
  F1A1: EA 01           ORB    1,X
  F1A3: 1E 30           EXG    U,D
  F1A5: AA 02           ORA    2,X
  F1A7: EA 03           ORB    3,X
  F1A9: 39              RTS
  F1AA: 30 62           LEAX   2,S
  F1AC: 8D 1F           BSR    $F1CD                ; -> crt_b0_F1CD
  F1AE: 35 10           PULS   X
  F1B0: 32 64           LEAS   4,S
  F1B2: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_F1B4 @ $F1B4: Bank 0 C/float runtime helper @ $F1B4
; -------------------------------------------------------------------------
crt_b0_F1B4:
  F1B4: 35 10           PULS   X
  F1B6: 8D 15           BSR    $F1CD                ; -> crt_b0_F1CD
  F1B8: 6E 04           JMP    4,X
  F1BA: 34 14           PSHS   B,X
  F1BC: EC 02           LDD    2,X
  F1BE: EE 84           LDU    ,X
  F1C0: 30 7D           LEAX   -3,S
  F1C2: 8D 09           BSR    $F1CD                ; -> crt_b0_F1CD
  F1C4: 32 61           LEAS   1,S
  F1C6: 35 10           PULS   X
  F1C8: ED 02           STD    2,X
  F1CA: EF 84           STU    ,X
  F1CC: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F1CD @ $F1CD: Bank 0 C/float runtime helper @ $F1CD
; -------------------------------------------------------------------------
crt_b0_F1CD:
  F1CD: 34 42           PSHS   A,U
  F1CF: A6 03           LDA    3,X
  F1D1: 27 0A           BEQ    $F1DD
  F1D3: 58              ASLB
  F1D4: 69 E4           ROL    ,S
  F1D6: 69 62           ROL    2,S
  F1D8: 69 61           ROL    1,S
  F1DA: 4A              DECA
  F1DB: 26 F6           BNE    $F1D3
  F1DD: 35 C2           PULS   A,U,PC
  F1DF: 34 10           PSHS   X
  F1E1: 34 06           PSHS   A,B
  F1E3: 34 40           PSHS   U
  F1E5: EC 02           LDD    2,X
  F1E7: EE 84           LDU    ,X
  F1E9: 30 E4           LEAX   ,S
  F1EB: 8D 19           BSR    $F206                ; -> crt_b0_F206
  F1ED: 32 64           LEAS   4,S
  F1EF: 35 10           PULS   X
  F1F1: ED 02           STD    2,X
  F1F3: EF 84           STU    ,X
  F1F5: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F1F6 @ $F1F6: Bank 0 C/float runtime helper @ $F1F6
; -------------------------------------------------------------------------
crt_b0_F1F6:
  F1F6: 30 62           LEAX   2,S
  F1F8: 8D 0C           BSR    $F206                ; -> crt_b0_F206
  F1FA: AE E4           LDX    ,S
  F1FC: 32 66           LEAS   6,S
  F1FE: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_F200 @ $F200: Bank 0 C/float runtime helper @ $F200
; -------------------------------------------------------------------------
crt_b0_F200:
  F200: 35 10           PULS   X
  F202: 8D 02           BSR    $F206                ; -> crt_b0_F206
  F204: 6E 04           JMP    4,X

; -------------------------------------------------------------------------
; crt_b0_F206 @ $F206: Bank 0 C/float runtime helper @ $F206
; -------------------------------------------------------------------------
crt_b0_F206:
  F206: A3 02           SUBD   2,X
  F208: 1E 03           EXG    D,U
  F20A: E2 01           SBCB   1,X
  F20C: A2 84           SBCA   ,X
  F20E: 1E 03           EXG    D,U
  F210: 39              RTS
  F211: AE 62           LDX    2,S
  F213: 8D 7B           BSR    $F290                ; -> crt_b0_F290
  F215: 34 01           PSHS   CC
  F217: AF 63           STX    3,S
  F219: 35 01           PULS   CC
  F21B: 20 02           BRA    $F21F
  F21D: 1C F7           ANDCC  #$F7
  F21F: 1A 01           ORCC   #$01
  F221: 34 01           PSHS   CC
  F223: 8E 00 00        LDX    #$0000
  F226: 35 01           PULS   CC
  F228: 20 14           BRA    $F23E

; -------------------------------------------------------------------------
; crt_b0_F22A @ $F22A: Bank 0 C/float runtime helper @ $F22A
; -------------------------------------------------------------------------
crt_b0_F22A:
  F22A: AE 62           LDX    2,S
  F22C: 8D 62           BSR    $F290                ; -> crt_b0_F290
  F22E: 34 01           PSHS   CC
  F230: AF 63           STX    3,S
  F232: 8E 7F FF        LDX    #$7FFF
  F235: 35 01           PULS   CC
  F237: 20 05           BRA    $F23E

; -------------------------------------------------------------------------
; crt_b0_F239 @ $F239: Bank 0 C/float runtime helper @ $F239
; -------------------------------------------------------------------------
crt_b0_F239:
  F239: 8E FF FF        LDX    #$FFFF
  F23C: 1C F6           ANDCC  #$F6
  F23E: 32 7D           LEAS   -3,S
  F240: 34 01           PSHS   CC
  F242: ED 62           STD    2,S
  F244: 26 06           BNE    $F24C
  F246: 35 01           PULS   CC
  F248: 1F 10           TFR    X,D
  F24A: 20 3E           BRA    $F28A
  F24C: 86 01           LDA    #$01
  F24E: A7 61           STA    1,S
  F250: 6D 62           TST    2,S
  F252: 2B 08           BMI    $F25C
  F254: 68 63           ASL    3,S
  F256: 69 62           ROL    2,S
  F258: 6C 61           INC    1,S
  F25A: 20 F4           BRA    $F250
  F25C: EC 66           LDD    6,S
  F25E: 6F 66           CLR    6,S
  F260: 6F 67           CLR    7,S
  F262: A3 62           SUBD   2,S
  F264: 24 06           BCC    $F26C
  F266: E3 62           ADDD   2,S
  F268: 1C FE           ANDCC  #$FE
  F26A: 20 02           BRA    $F26E
  F26C: 1A 01           ORCC   #$01
  F26E: 69 67           ROL    7,S
  F270: 69 66           ROL    6,S
  F272: 64 62           LSR    2,S
  F274: 66 63           ROR    3,S
  F276: 6A 61           DEC    1,S
  F278: 26 E8           BNE    $F262
  F27A: 35 01           PULS   CC
  F27C: 25 06           BCS    $F284
  F27E: 34 01           PSHS   CC
  F280: EC 66           LDD    6,S
  F282: 35 01           PULS   CC
  F284: 2A 04           BPL    $F28A
  F286: 40              NEGA
  F287: 50              NEGB
  F288: 82 00           SBCA   #$00
  F28A: AE 63           LDX    3,S
  F28C: 32 67           LEAS   7,S
  F28E: 6E 84           JMP    ,X

; -------------------------------------------------------------------------
; crt_b0_F290 @ $F290: Bank 0 C/float runtime helper @ $F290
; -------------------------------------------------------------------------
crt_b0_F290:
  F290: 34 40           PSHS   U
  F292: 1F 03           TFR    D,U
  F294: 34 10           PSHS   X
  F296: A8 E1           EORA   ,S++
  F298: 1C FE           ANDCC  #$FE
  F29A: 34 01           PSHS   CC
  F29C: 1F 10           TFR    X,D
  F29E: 8D 08           BSR    $F2A8                ; -> crt_b0_F2A8
  F2A0: 1F 01           TFR    D,X
  F2A2: 1F 30           TFR    U,D
  F2A4: 8D 02           BSR    $F2A8                ; -> crt_b0_F2A8
  F2A6: 35 C1           PULS   CC,U,PC

; -------------------------------------------------------------------------
; crt_b0_F2A8 @ $F2A8: Bank 0 C/float runtime helper @ $F2A8
; -------------------------------------------------------------------------
crt_b0_F2A8:
  F2A8: 4D              TSTA
  F2A9: 2A 04           BPL    $F2AF
  F2AB: 40              NEGA
  F2AC: 50              NEGB
  F2AD: 82 00           SBCA   #$00
  F2AF: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F2B0 @ $F2B0: Bank 0 C/float runtime helper @ $F2B0
; -------------------------------------------------------------------------
crt_b0_F2B0:
  F2B0: CE 00 00        LDU    #$0000
  F2B3: 4D              TSTA
  F2B4: 2A 02           BPL    $F2B8
  F2B6: 33 5F           LEAU   -1,U
  F2B8: 39              RTS

; -------------------------------------------------------------------------
; crt_b0_F2B9 @ $F2B9: Bank 0 C/float runtime helper @ $F2B9
; -------------------------------------------------------------------------
crt_b0_F2B9:
  F2B9: 32 7C           LEAS   -4,S
  F2BB: ED 62           STD    2,S
  F2BD: A6 67           LDA    7,S
  F2BF: 3D              MUL
  F2C0: ED E4           STD    ,S
  F2C2: A6 62           LDA    2,S
  F2C4: E6 67           LDB    7,S
  F2C6: 3D              MUL
  F2C7: 1F 98           TFR    B,A
  F2C9: 5F              CLRB
  F2CA: E3 E4           ADDD   ,S
  F2CC: ED E4           STD    ,S
  F2CE: A6 63           LDA    3,S
  F2D0: E6 66           LDB    6,S
  F2D2: 3D              MUL
  F2D3: 1F 98           TFR    B,A
  F2D5: 5F              CLRB
  F2D6: E3 E4           ADDD   ,S
  F2D8: AE 64           LDX    4,S
  F2DA: 32 68           LEAS   8,S
  F2DC: 6E 84           JMP    ,X

; === Vertical Sensitivity, DAC & Timing Lookup Tables ($F2DE..$F335, 88 bytes) ===
  F2DE: 00 00 FF FF FF FF FF FF FDB    $0000,$FFFF,$FFFF,$FFFF     
  F2E6: FF FF 03 E8 01 F4 00 C8 FDB    $FFFF,$03E8,$01F4,$00C8     
  F2EE: 00 32 00 14 00 05 00 02 FDB    $0032,$0014,$0005,$0002     
  F2F6: FF FF 00 64 00 0A 00 01 FDB    $FFFF,$0064,$000A,$0001     
  F2FE: 00 01 00 02 00 05 00 0A FDB    $0001,$0002,$0005,$000A     
  F306: 00 14 00 32 00 64 FF FF FDB    $0014,$0032,$0064,$FFFF     
  F30E: 01 2C 00 0A 01 55 02 AA FDB    $012C,$000A,$0155,$02AA     
  F316: 03 CF 06 AA 08 E3 0D 98 FDB    $03CF,$06AA,$08E3,$0D98     
  F31E: 01 54 02 BC 08 FC 0D AC FDB    $0154,$02BC,$08FC,$0DAC     
  F326: 03 20 01 90 00 78 00 5A FDB    $0320,$0190,$0078,$005A     
  F32E: 00 5A 00 2D 00 08 00 08 FDB    $005A,$002D,$0008,$0008     

; === MMIO Register Pointer Table (41 entries) ($F336..$F387, 82 bytes) ===
  F336: 60 08                   FDB    $6008                        ; slot  0: ACQ_CTRL_REG
  F338: 68 30                   FDB    $6830                        ; slot  1: SYS_CTRL_BANK_REG
  F33A: 60 00                   FDB    $6000                        ; slot  2: ACQ_STATUS_FPGA_REG
  F33C: 70 10                   FDB    $7010                        ; slot  3: DIAG_ADC_STATUS_REG
  F33E: 70 04                   FDB    $7004                        ; slot  4: INPUT_MUX_GAIN_REG
  F340: 6C 50                   FDB    $6C50                        ; slot  5: STROBE_CTRL_6C50
  F342: 6C 40                   FDB    $6C40                        ; slot  6: STROBE_CTRL_6C40
  F344: 6C 20                   FDB    $6C20                        ; slot  7: MEAS_CTRL_6C20
  F346: 6C 70                   FDB    $6C70                        ; slot  8: CHA_ACQ_CLR_REG
  F348: 6C 60                   FDB    $6C60                        ; slot  9: CHB_ACQ_CLR_REG
  F34A: 6C 30                   FDB    $6C30                        ; slot 10: DOT_FILTER_SLOPE_REG
  F34C: 60 04                   FDB    $6004                        ; slot 11: MEAS_TRANS_CNT_REG
  F34E: 60 0C                   FDB    $600C                        ; slot 12: WFM_ADDR_CTR_A
  F350: 74 15                   FDB    $7415                        ; slot 13: DAC_SIG_OFFS_A_DATA
  F352: 74 19                   FDB    $7419                        ; slot 14: DAC_SIG_OFFS_B_DATA
  F354: 74 0D                   FDB    $740D                        ; slot 15: DAC_COMP_REF_A_DATA
  F356: 74 11                   FDB    $7411                        ; slot 16: DAC_COMP_REF_B_DATA
  F358: 74 00                   FDB    $7400                        ; slot 17: DAC_MUX_BASE
  F35A: 70 18                   FDB    $7018                        ; slot 18: VAR_GAIN_DAC_A
  F35C: 6C 10                   FDB    $6C10                        ; slot 19: EXEC_INT_REG
  F35E: 6C 00                   FDB    $6C00                        ; slot 20: EXEC_IRQ_ACK_REG
  F360: 70 0C                   FDB    $700C                        ; slot 21: DIAG_ADC_MUX_REG
  F362: 70 00                   FDB    $7000                        ; slot 22: DIAG_ADC_DATA_START
  F364: 68 10                   FDB    $6810                        ; slot 23: DIAG_LED_SWITCH_REG
  F366: 60 00                   FDB    $6000                        ; slot 24: ACQ_STATUS_FPGA_REG
  F368: 68 20                   FDB    $6820                        ; slot 25: BOARD_CTRL_6820
  F36A: 68 00                   FDB    $6800                        ; slot 26: EEPROM_HEAD1_CS
  F36C: 70 08                   FDB    $7008                        ; slot 27: MISC_ANALOG_CTRL_REG
  F36E: 74 04                   FDB    $7404                        ; slot 28: SH_DAC_CTRL_7404
  F370: 70 10                   FDB    $7010                        ; slot 29: DIAG_ADC_STATUS_REG
  F372: 74 08                   FDB    $7408                        ; slot 30: SH_DAC_CTRL_7408
  F374: 74 02                   FDB    $7402                        ; slot 31: SH_DAC_CTRL_7402
  F376: 74 1C                   FDB    $741C                        ; slot 32: SH_DAC_CTRL_741C
  F378: 74 1C                   FDB    $741C                        ; slot 33: SH_DAC_CTRL_741C
  F37A: 70 10                   FDB    $7010                        ; slot 34: DIAG_ADC_STATUS_REG
  F37C: 74 02                   FDB    $7402                        ; slot 35: SH_DAC_CTRL_7402
  F37E: 74 08                   FDB    $7408                        ; slot 36: SH_DAC_CTRL_7408
  F380: 74 04                   FDB    $7404                        ; slot 37: SH_DAC_CTRL_7404
  F382: 74 02                   FDB    $7402                        ; slot 38: SH_DAC_CTRL_7402
  F384: 70 10                   FDB    $7010                        ; slot 39: DIAG_ADC_STATUS_REG
  F386: 70 10                   FDB    $7010                        ; slot 40: DIAG_ADC_STATUS_REG

; === Calibration / ADC Channel Descriptor Tuples ($F388..$F3D0, 73 bytes) ===
  F388: 00 01 01 01 01 05       FCB    $00,$01,$01,$01,$01,$05         ; |......|
  F38E: 01 02 06 00 02 07       FCB    $01,$02,$06,$00,$02,$07         ; |......|
  F394: 00 03 08 01 03 09       FCB    $00,$03,$08,$01,$03,$09         ; |......|
  F39A: 00 04 02 01 04 03       FCB    $00,$04,$02,$01,$04,$03         ; |......|
  F3A0: 00 05 04 01 05 04       FCB    $00,$05,$04,$01,$05,$04         ; |......|
  F3A6: 00 06 02 01 06 03       FCB    $00,$06,$02,$01,$06,$03         ; |......|
  F3AC: 00 07 01 00 08 02       FCB    $00,$07,$01,$00,$08,$02         ; |......|
  F3B2: 01 08 03 01 07 05       FCB    $01,$08,$03,$01,$07,$05         ; |......|
  F3B8: 01 0A 06 00 0A 07       FCB    $01,$0A,$06,$00,$0A,$07         ; |......|
  F3BE: 00 09 08 01 09 09       FCB    $00,$09,$08,$01,$09,$09         ; |......|
  F3C4: 00 0B 01 01 0B 05       FCB    $00,$0B,$01,$01,$0B,$05         ; |......|
  F3CA: 00 0C 01 01 0C 05       FCB    $00,$0C,$01,$01,$0C,$05         ; |......|
  F3D0: 00                      FCB    $00                             ; |.|

; === Calibration Descriptor Index & Control Flags ($F3D1..$F40E, 62 bytes) ===
  F3D1: 01 F3 88 04 00 02 F3 94 FCB    $01,$F3,$88,$04,$00,$02,$F3,$94 ; |........|
  F3D9: 02 00 0C F3 9A 02 00 10 FCB    $02,$00,$0C,$F3,$9A,$02,$00,$10 ; |........|
  F3E1: F3 A0 02 00 20 F3 A6 02 FCB    $F3,$A0,$02,$00,$20,$F3,$A6,$02 ; |.... ...|
  F3E9: 02 00 F3 AC 04 04 00 F3 FCB    $02,$00,$F3,$AC,$04,$04,$00,$F3 ; |........|
  F3F1: B8 04 10 00 F3 C4 02 20 FCB    $B8,$04,$10,$00,$F3,$C4,$02,$20 ; |....... |
  F3F9: 00 F3 CA 02 00 01 00 01 FCB    $00,$F3,$CA,$02,$00,$01,$00,$01 ; |........|
  F401: 00 01 00 00 00 01 00 00 FCB    $00,$01,$00,$00,$00,$01,$00,$00 ; |........|
  F409: 00 00 00 00 00 00       FCB    $00,$00,$00,$00,$00,$00         ; |......|

; === Calibration Menu String Pointer Table ($F40F..$F41E, 16 bytes) ===
  F40F: F4 24                   FDB    $F424                       
  F411: F4 31                   FDB    $F431                       
  F413: F4 49                   FDB    $F449                       
  F415: F4 5A                   FDB    $F45A                       
  F417: F4 6F                   FDB    $F46F                       
  F419: F4 77                   FDB    $F477                       
  F41B: F4 96                   FDB    $F496                       
  F41D: 00 00                   FDB    $0000                       

; === Bank 0 Calibration & Sampling Head ASCII String Pool ($F41F..$F6E8, 714 bytes) ===
  F41F: 53 48 53 2D 00          FCB    $53,$48,$53,$2D,$00             ; "SHS-"
  F424: 43 61 6C 69 62 72 61 74 FCB    $43,$61,$6C,$69,$62,$72,$61,$74 ; "Calibration:"
  F42C: 69 6F 6E 3A 00          FCB    $69,$6F,$6E,$3A,$00            
  F431: 31 2E 20 43 6F 6D 70 61 FCB    $31,$2E,$20,$43,$6F,$6D,$70,$61 ; "1. Comparator reference"
  F439: 72 61 74 6F 72 20 72 65 FCB    $72,$61,$74,$6F,$72,$20,$72,$65
  F441: 66 65 72 65 6E 63 65 00 FCB    $66,$65,$72,$65,$6E,$63,$65,$00
  F449: 32 2E 20 53 69 67 6E 61 FCB    $32,$2E,$20,$53,$69,$67,$6E,$61 ; "2. Signal offset"
  F451: 6C 20 6F 66 66 73 65 74 FCB    $6C,$20,$6F,$66,$66,$73,$65,$74
  F459: 00                      FCB    $00                            
  F45A: 33 2E 20 4F 66 66 73 65 FCB    $33,$2E,$20,$4F,$66,$66,$73,$65 ; "3. Offset correction"
  F462: 74 20 63 6F 72 72 65 63 FCB    $74,$20,$63,$6F,$72,$72,$65,$63
  F46A: 74 69 6F 6E 00          FCB    $74,$69,$6F,$6E,$00            
  F46F: 34 2E 20 47 61 69 6E 00 FCB    $34,$2E,$20,$47,$61,$69,$6E,$00 ; "4. Gain"
  F477: 35 2E 20 41 6C 6C 20 70 FCB    $35,$2E,$20,$41,$6C,$6C,$20,$70 ; "5. All parts for both channels"
  F47F: 61 72 74 73 20 66 6F 72 FCB    $61,$72,$74,$73,$20,$66,$6F,$72
  F487: 20 62 6F 74 68 20 63 68 FCB    $20,$62,$6F,$74,$68,$20,$63,$68
  F48F: 61 6E 6E 65 6C 73 00    FCB    $61,$6E,$6E,$65,$6C,$73,$00    
  F496: 20 00                   FCB    $20,$00                         ; " "
  F498: 53 65 6C 65 63 74 20 63 FCB    $53,$65,$6C,$65,$63,$74,$20,$63 ; "Select cal. function"
  F4A0: 61 6C 2E 20 66 75 6E 63 FCB    $61,$6C,$2E,$20,$66,$75,$6E,$63
  F4A8: 74 69 6F 6E 00          FCB    $74,$69,$6F,$6E,$00            
  F4AD: 31 32 33 34 35 00       FCB    $31,$32,$33,$34,$35,$00         ; "12345"
  F4B3: 20 00                   FCB    $20,$00                         ; " "
  F4B5: 43 6F 6D 70 61 72 61 74 FCB    $43,$6F,$6D,$70,$61,$72,$61,$74 ; "Comparator reference cal for ch %c"
  F4BD: 6F 72 20 72 65 66 65 72 FCB    $6F,$72,$20,$72,$65,$66,$65,$72
  F4C5: 65 6E 63 65 20 63 61 6C FCB    $65,$6E,$63,$65,$20,$63,$61,$6C
  F4CD: 20 66 6F 72 20 63 68 20 FCB    $20,$66,$6F,$72,$20,$63,$68,$20
  F4D5: 25 63 00                FCB    $25,$63,$00                    
  F4D8: 69 6E 74 63 70 74 5B 50 FCB    $69,$6E,$74,$63,$70,$74,$5B,$50 ; "intcpt[POS] = %d  slope[POS] = %.3f"
  F4E0: 4F 53 5D 20 3D 20 25 64 FCB    $4F,$53,$5D,$20,$3D,$20,$25,$64
  F4E8: 20 20 73 6C 6F 70 65 5B FCB    $20,$20,$73,$6C,$6F,$70,$65,$5B
  F4F0: 50 4F 53 5D 20 3D 20 25 FCB    $50,$4F,$53,$5D,$20,$3D,$20,$25
  F4F8: 2E 33 66 00             FCB    $2E,$33,$66,$00                
  F4FC: 69 6E 74 63 70 74 5B 4E FCB    $69,$6E,$74,$63,$70,$74,$5B,$4E ; "intcpt[NEG] = %d  slope[NEG] = %.3f"
  F504: 45 47 5D 20 3D 20 25 64 FCB    $45,$47,$5D,$20,$3D,$20,$25,$64
  F50C: 20 20 73 6C 6F 70 65 5B FCB    $20,$20,$73,$6C,$6F,$70,$65,$5B
  F514: 4E 45 47 5D 20 3D 20 25 FCB    $4E,$45,$47,$5D,$20,$3D,$20,$25
  F51C: 2E 33 66 00             FCB    $2E,$33,$66,$00                
  F520: 2A 2A 20 65 72 72 5F 69 FCB    $2A,$2A,$20,$65,$72,$72,$5F,$69 ; "** err_id=%d  start=%d  level=%d"
  F528: 64 3D 25 64 20 20 73 74 FCB    $64,$3D,$25,$64,$20,$20,$73,$74
  F530: 61 72 74 3D 25 64 20 20 FCB    $61,$72,$74,$3D,$25,$64,$20,$20
  F538: 6C 65 76 65 6C 3D 25 64 FCB    $6C,$65,$76,$65,$6C,$3D,$25,$64
  F540: 00                      FCB    $00                            
  F541: 20 00                   FCB    $20,$00                         ; " "
  F543: 53 69 67 6E 61 6C 20 6F FCB    $53,$69,$67,$6E,$61,$6C,$20,$6F ; "Signal offset cal for ch %c"
  F54B: 66 66 73 65 74 20 63 61 FCB    $66,$66,$73,$65,$74,$20,$63,$61
  F553: 6C 20 66 6F 72 20 63 68 FCB    $6C,$20,$66,$6F,$72,$20,$63,$68
  F55B: 20 25 63 00             FCB    $20,$25,$63,$00                
  F55F: 78 32 5F 69 6E 74 63 70 FCB    $78,$32,$5F,$69,$6E,$74,$63,$70 ; "x2_intcpt = %d  x2_slope = %.3f"
  F567: 74 20 3D 20 25 64 20 20 FCB    $74,$20,$3D,$20,$25,$64,$20,$20
  F56F: 78 32 5F 73 6C 6F 70 65 FCB    $78,$32,$5F,$73,$6C,$6F,$70,$65
  F577: 20 3D 20 25 2E 33 66 00 FCB    $20,$3D,$20,$25,$2E,$33,$66,$00
  F57F: 78 32 30 5F 69 6E 74 63 FCB    $78,$32,$30,$5F,$69,$6E,$74,$63 ; "x20_intcpt = %d  x20_slope = %.3f"
  F587: 70 74 20 3D 20 25 64 20 FCB    $70,$74,$20,$3D,$20,$25,$64,$20
  F58F: 20 78 32 30 5F 73 6C 6F FCB    $20,$78,$32,$30,$5F,$73,$6C,$6F
  F597: 70 65 20 3D 20 25 2E 33 FCB    $70,$65,$20,$3D,$20,$25,$2E,$33
  F59F: 66 00                   FCB    $66,$00                        
  F5A1: 2A 2A 20 65 72 72 5F 69 FCB    $2A,$2A,$20,$65,$72,$72,$5F,$69 ; "** err_id=%d  level=%d  out_low=%d  out_hi=%d"
  F5A9: 64 3D 25 64 20 20 6C 65 FCB    $64,$3D,$25,$64,$20,$20,$6C,$65
  F5B1: 76 65 6C 3D 25 64 20 20 FCB    $76,$65,$6C,$3D,$25,$64,$20,$20
  F5B9: 6F 75 74 5F 6C 6F 77 3D FCB    $6F,$75,$74,$5F,$6C,$6F,$77,$3D
  F5C1: 25 64 20 20 6F 75 74 5F FCB    $25,$64,$20,$20,$6F,$75,$74,$5F
  F5C9: 68 69 3D 25 64 00       FCB    $68,$69,$3D,$25,$64,$00        
  F5CF: 20 00                   FCB    $20,$00                         ; " "
  F5D1: 4F 66 66 73 65 74 20 63 FCB    $4F,$66,$66,$73,$65,$74,$20,$63 ; "Offset correction cal for ch %c"
  F5D9: 6F 72 72 65 63 74 69 6F FCB    $6F,$72,$72,$65,$63,$74,$69,$6F
  F5E1: 6E 20 63 61 6C 20 66 6F FCB    $6E,$20,$63,$61,$6C,$20,$66,$6F
  F5E9: 72 20 63 68 20 25 63 00 FCB    $72,$20,$63,$68,$20,$25,$63,$00
  F5F1: 78 32 5F 6F 73 63 6F 72 FCB    $78,$32,$5F,$6F,$73,$63,$6F,$72 ; "x2_oscor_zero  = %d %d %d %d %d %d"
  F5F9: 5F 7A 65 72 6F 20 20 3D FCB    $5F,$7A,$65,$72,$6F,$20,$20,$3D
  F601: 20 25 64 20 25 64 20 25 FCB    $20,$25,$64,$20,$25,$64,$20,$25
  F609: 64 20 25 64 20 25 64 20 FCB    $64,$20,$25,$64,$20,$25,$64,$20
  F611: 25 64 00                FCB    $25,$64,$00                    
  F614: 78 32 30 5F 6F 73 63 6F FCB    $78,$32,$30,$5F,$6F,$73,$63,$6F ; "x20_oscor_zero = %d %d %d %d %d %d"
  F61C: 72 5F 7A 65 72 6F 20 3D FCB    $72,$5F,$7A,$65,$72,$6F,$20,$3D
  F624: 20 25 64 20 25 64 20 25 FCB    $20,$25,$64,$20,$25,$64,$20,$25
  F62C: 64 20 25 64 20 25 64 20 FCB    $64,$20,$25,$64,$20,$25,$64,$20
  F634: 25 64 00                FCB    $25,$64,$00                    
  F637: 2A 2A 20 65 72 72 5F 69 FCB    $2A,$2A,$20,$65,$72,$72,$5F,$69 ; "** err_id=%d  level=%d  ad_out=%d  cnt=%d"
  F63F: 64 3D 25 64 20 20 6C 65 FCB    $64,$3D,$25,$64,$20,$20,$6C,$65
  F647: 76 65 6C 3D 25 64 20 20 FCB    $76,$65,$6C,$3D,$25,$64,$20,$20
  F64F: 61 64 5F 6F 75 74 3D 25 FCB    $61,$64,$5F,$6F,$75,$74,$3D,$25
  F657: 64 20 20 63 6E 74 3D 25 FCB    $64,$20,$20,$63,$6E,$74,$3D,$25
  F65F: 64 00                   FCB    $64,$00                        
  F661: 20 00                   FCB    $20,$00                         ; " "
  F663: 47 61 69 6E 20 63 61 6C FCB    $47,$61,$69,$6E,$20,$63,$61,$6C ; "Gain cal for ch %c"
  F66B: 20 66 6F 72 20 63 68 20 FCB    $20,$66,$6F,$72,$20,$63,$68,$20
  F673: 25 63 00                FCB    $25,$63,$00                    
  F676: 78 32 5F 6E 65 74 5F 67 FCB    $78,$32,$5F,$6E,$65,$74,$5F,$67 ; "x2_net_gain = %.3f %.3f %.3f %.3f"
  F67E: 61 69 6E 20 3D 20 25 2E FCB    $61,$69,$6E,$20,$3D,$20,$25,$2E
  F686: 33 66 20 25 2E 33 66 20 FCB    $33,$66,$20,$25,$2E,$33,$66,$20
  F68E: 25 2E 33 66 20 25 2E 33 FCB    $25,$2E,$33,$66,$20,$25,$2E,$33
  F696: 66 00                   FCB    $66,$00                        
  F698: 78 32 30 5F 6E 65 74 5F FCB    $78,$32,$30,$5F,$6E,$65,$74,$5F ; "x20_net_gain = %.3f %.3f %.3f %.3f"
  F6A0: 67 61 69 6E 20 3D 20 25 FCB    $67,$61,$69,$6E,$20,$3D,$20,$25
  F6A8: 2E 33 66 20 25 2E 33 66 FCB    $2E,$33,$66,$20,$25,$2E,$33,$66
  F6B0: 20 25 2E 33 66 20 25 2E FCB    $20,$25,$2E,$33,$66,$20,$25,$2E
  F6B8: 33 66 00                FCB    $33,$66,$00                    
  F6BB: 2A 2A 20 65 72 72 5F 69 FCB    $2A,$2A,$20,$65,$72,$72,$5F,$69 ; "** err_id=%d  level=%d  out_low=%d  out_hi=%d"
  F6C3: 64 3D 25 64 20 20 6C 65 FCB    $64,$3D,$25,$64,$20,$20,$6C,$65
  F6CB: 76 65 6C 3D 25 64 20 20 FCB    $76,$65,$6C,$3D,$25,$64,$20,$20
  F6D3: 6F 75 74 5F 6C 6F 77 3D FCB    $6F,$75,$74,$5F,$6C,$6F,$77,$3D
  F6DB: 25 64 20 20 6F 75 74 5F FCB    $25,$64,$20,$20,$6F,$75,$74,$5F
  F6E3: 68 69 3D 25 64 00       FCB    $68,$69,$3D,$25,$64,$00        

; === EPROM Padding (0x3F SWI Fill, 55 bytes) ($F6E9..$F71F, 55 bytes) ===
  F6E9: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  F6F1: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  F6F9: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  F701: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  F709: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  F711: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  F719: 3F 3F 3F 3F 3F 3F 3F    FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F     ; |???????|

; === Embedded Xilinx XC2018 FPGA Bitstream (2,250 bytes = 18,000 bits, LSB-first to $6000) ($F720..$FFE9, 2250 bytes) ===
  F720: FF 04 20 BA FB 6E 6F 3F FCB    $FF,$04,$20,$BA,$FB,$6E,$6F,$3F ; |.. ..no?|
  F728: FF FE FF FE DC DD FD FF FCB    $FF,$FE,$FF,$FE,$DC,$DD,$FD,$FF ; |........|
  F730: B7 F7 AF F7 EF FF EF EF FCB    $B7,$F7,$AF,$F7,$EF,$FF,$EF,$EF ; |........|
  F738: EF EF FF BF EF EF DF DF FCB    $EF,$EF,$FF,$BF,$EF,$EF,$DF,$DF ; |........|
  F740: FF CF FF BF 9F DF E6 BD FCB    $FF,$CF,$FF,$BF,$9F,$DF,$E6,$BD ; |........|
  F748: BE 9E 7D FD 7E FD FE 7E FCB    $BE,$9E,$7D,$FD,$7E,$FD,$FE,$7E ; |..}.~..~|
  F750: FE 2F EF FF FF BD FB 7F FCB    $FE,$2F,$EF,$FF,$FF,$BD,$FB,$7F ; |./......|
  F758: FF F5 F7 BF F7 7F FF DE FCB    $FF,$F5,$F7,$BF,$F7,$7F,$FF,$DE ; |........|
  F760: FF FF FF 7F FF FF FB BE FCB    $FF,$FF,$FF,$7F,$FF,$FF,$FB,$BE ; |........|
  F768: FF FB FF FE FF FB FD F9 FCB    $FF,$FB,$FF,$FE,$FF,$FB,$FD,$F9 ; |........|
  F770: FF F7 F5 F9 DF BD F5 FF FCB    $FF,$F7,$F5,$F9,$DF,$BD,$F5,$FF ; |........|
  F778: FF EF F7 FF F7 F7 6B F7 FCB    $FF,$EF,$F7,$FF,$F7,$F7,$6B,$F7 ; |......k.|
  F780: EE EF FB FF FF FF BF FB FCB    $EE,$EF,$FB,$FF,$FF,$FF,$BF,$FB ; |........|
  F788: FB FB FF F7 FF FF 7F FE FCB    $FB,$FB,$FF,$F7,$FF,$FF,$7F,$FE ; |........|
  F790: EF 7F DF DF FF DB BF FF FCB    $EF,$7F,$DF,$DF,$FF,$DB,$BF,$FF ; |........|
  F798: BF FF FF 7F FF FF FE FF FCB    $BF,$FF,$FF,$7F,$FF,$FF,$FE,$FF ; |........|
  F7A0: BF FF E9 EF DD FF FF CB FCB    $BF,$FF,$E9,$EF,$DD,$FF,$FF,$CB ; |........|
  F7A8: FF 97 FF 7E FE CF FE EF FCB    $FF,$97,$FF,$7E,$FE,$CF,$FE,$EF ; |...~....|
  F7B0: FF FF DF FF BF FB F7 F7 FCB    $FF,$FF,$DF,$FF,$BF,$FB,$F7,$F7 ; |........|
  F7B8: 7F FF F7 F7 FF FF FE FF FCB    $7F,$FF,$F7,$F7,$FF,$FF,$FE,$FF ; |........|
  F7C0: FD ED BF F5 D3 FF FF FF FCB    $FD,$ED,$BF,$F5,$D3,$FF,$FF,$FF ; |........|
  F7C8: FF FF FF FF FF 73 E3 5F FCB    $FF,$FF,$FF,$FF,$FF,$73,$E3,$5F ; |.....s._|
  F7D0: BF BD FE 7D FB FB FB 7F FCB    $BF,$BD,$FE,$7D,$FB,$FB,$FB,$7F ; |...}....|
  F7D8: D6 4F FF 7C 7D 79 FD FA FCB    $D6,$4F,$FF,$7C,$7D,$79,$FD,$FA ; |.O.|}y..|
  F7E0: F6 FE ED F5 77 3D F7 EA FCB    $F6,$FE,$ED,$F5,$77,$3D,$F7,$EA ; |....w=..|
  F7E8: EA EA D5 D5 F5 AB EB BB FCB    $EA,$EA,$D5,$D5,$F5,$AB,$EB,$BB ; |........|
  F7F0: E9 BF FF 7F FF FF FE FF FCB    $E9,$BF,$FF,$7F,$FF,$FF,$FE,$FF ; |........|
  F7F8: EE FF FF FD DF B9 3B 3B FCB    $EE,$FF,$FF,$FD,$DF,$B9,$3B,$3B ; |......;;|
  F800: 75 7F 52 F7 64 EE EE FC FCB    $75,$7F,$52,$F7,$64,$EE,$EE,$FC ; |u.R.d...|
  F808: CF 7F B9 F9 FF F3 FF E7 FCB    $CF,$7F,$B9,$F9,$FF,$F3,$FF,$E7 ; |........|
  F810: FF 37 E7 7F FE EF EB FF FCB    $FF,$37,$E7,$7F,$FE,$EF,$EB,$FF ; |.7......|
  F818: DF FF BF FF BF BF F7 33 FCB    $DF,$FF,$BF,$FF,$BF,$BF,$F7,$33 ; |.......3|
  F820: FF FF FF FE FF FE BF FD FCB    $FF,$FF,$FF,$FE,$FF,$FE,$BF,$FD ; |........|
  F828: ED FF DD FA BB BB F6 F7 FCB    $ED,$FF,$DD,$FA,$BB,$BB,$F6,$F7 ; |........|
  F830: F5 EF EB EE EF EB 50 7D FCB    $F5,$EF,$EB,$EE,$EF,$EB,$50,$7D ; |......P}|
  F838: 77 B7 FA BE FE 7D 3D 7D FCB    $77,$B7,$FA,$BE,$FE,$7D,$3D,$7D ; |w....}=}|
  F840: 7D F7 6F ED FD FF DA DF FCB    $7D,$F7,$6F,$ED,$FD,$FF,$DA,$DF ; |}.o.....|
  F848: B6 BF AA F3 3F EE FF FF FCB    $B6,$BF,$AA,$F3,$3F,$EE,$FF,$FF ; |....?...|
  F850: DF FF DF FF BF DF FB FF FCB    $DF,$FF,$DF,$FF,$BF,$DF,$FB,$FF ; |........|
  F858: FD FF FF BF FF FB 7F F7 FCB    $FD,$FF,$FF,$BF,$FF,$FB,$7F,$F7 ; |........|
  F860: F7 FF F6 CF FF EF FF FF FCB    $F7,$FF,$F6,$CF,$FF,$EF,$FF,$FF ; |........|
  F868: DF FF BF FF BF EF 7F FA FCB    $DF,$FF,$BF,$FF,$BF,$EF,$7F,$FA ; |........|
  F870: 7F FB FF FF FA FF F5 F7 FCB    $7F,$FB,$FF,$FF,$FA,$FF,$F5,$F7 ; |........|
  F878: EF EF BB BF FF BF 7F 77 FCB    $EF,$EF,$BB,$BF,$FF,$BF,$7F,$77 ; |.......w|
  F880: 7F EF FE FF BF DF FF 7E FCB    $7F,$EF,$FE,$FF,$BF,$DF,$FF,$7E ; |.......~|
  F888: FF FF BF FF 7F BF EF ED FCB    $FF,$FF,$BF,$FF,$7F,$BF,$EF,$ED ; |........|
  F890: FF FC FF FF FF FF FF FF FCB    $FF,$FC,$FF,$FF,$FF,$FF,$FF,$FF ; |........|
  F898: FF FB AE 78 D7 EF 6F AF FCB    $FF,$FB,$AE,$78,$D7,$EF,$6F,$AF ; |...x..o.|
  F8A0: DF DF DF BF BF AB D7 3D FCB    $DF,$DF,$DF,$BF,$BF,$AB,$D7,$3D ; |.......=|
  F8A8: 5F 5F 5F BF BE BE 7E FD FCB    $5F,$5F,$5F,$BF,$BE,$BE,$7E,$FD ; |___...~.|
  F8B0: DD 75 CF BD 9A AA 6A 35 FCB    $DD,$75,$CF,$BD,$9A,$AA,$6A,$35 ; |.u....j5|
  F8B8: 35 FD 6A 4A EE FE EF FF FCB    $35,$FD,$6A,$4A,$EE,$FE,$EF,$FF ; |5.jJ....|
  F8C0: FF FF FF FF FF FF FF FF FCB    $FF,$FF,$FF,$FF,$FF,$FF,$FF,$FF ; |........|
  F8C8: FF 77 EE CA CE DF 9F DD FCB    $FF,$77,$EE,$CA,$CE,$DF,$9F,$DD ; |.w......|
  F8D0: 3D BB FB 3F FF F3 7F 7E FCB    $3D,$BB,$FB,$3F,$FF,$F3,$7F,$7E ; |=..?...~|
  F8D8: FE FF FC FF B8 BF EB 7B FCB    $FE,$FF,$FC,$FF,$B8,$BF,$EB,$7B ; |.......{|
  F8E0: 9F FF FB FB FF F7 FF EF FCB    $9F,$FF,$FB,$FB,$FF,$F7,$FF,$EF ; |........|
  F8E8: FF EF FF FD CC FD FD BF FCB    $FF,$EF,$FF,$FD,$CC,$FD,$FD,$BF ; |........|
  F8F0: FF BB EF 77 F7 FB 7F F7 FCB    $FF,$BB,$EF,$77,$F7,$FB,$7F,$F7 ; |...w....|
  F8F8: FE FE 7E FD FC FC FA F9 FCB    $FE,$FE,$7E,$FD,$FC,$FC,$FA,$F9 ; |..~.....|
  F900: F9 3A 3B D2 DF DD AF BF FCB    $F9,$3A,$3B,$D2,$DF,$DD,$AF,$BF ; |.:;.....|
  F908: AF 7F 53 DF 6F DF FD 7F FCB    $AF,$7F,$53,$DF,$6F,$DF,$FD,$7F ; |..S.o...|
  F910: 7F FF FF FE F7 FD FF FB FCB    $7F,$FF,$FF,$FE,$F7,$FD,$FF,$FB ; |........|
  F918: FD CF 5B DF DF B7 BF B7 FCB    $FD,$CF,$5B,$DF,$DF,$B7,$BF,$B7 ; |..[.....|
  F920: 7F 6F 77 FF 7A 6F 7F FF FCB    $7F,$6F,$77,$FF,$7A,$6F,$7F,$FF ; |.ow.zo..|
  F928: E7 FF FF FE FF FD BF FF FCB    $E7,$FF,$FF,$FE,$FF,$FD,$BF,$FF ; |........|
  F930: FB BA FF FF FF FF FF FF FCB    $FB,$BA,$FF,$FF,$FF,$FF,$FF,$FF ; |........|
  F938: FE EF FB DD FC FE FE FF FCB    $FE,$EF,$FB,$DD,$FC,$FE,$FE,$FF ; |........|
  F940: FF FD FC FB F9 FB FB DE FCB    $FF,$FD,$FC,$FB,$F9,$FB,$FB,$DE ; |........|
  F948: FE EF EF EF EF EF FF FF FCB    $FE,$EF,$EF,$EF,$EF,$EF,$FF,$FF ; |........|
  F950: BF EF F7 F6 F7 FF 7F FF FCB    $BF,$EF,$F7,$F6,$F7,$FF,$7F,$FF ; |........|
  F958: EF FF FF 7B FB BF FF EF FCB    $EF,$FF,$FF,$7B,$FB,$BF,$FF,$EF ; |...{....|
  F960: EB DF DF DF BF BF 3E 2F FCB    $EB,$DF,$DF,$DF,$BF,$BF,$3E,$2F ; |......>/|
  F968: DE 7D 3B 3A 68 74 70 70 FCB    $DE,$7D,$3B,$3A,$68,$74,$70,$70 ; |.};:htpp|
  F970: E0 C8 EE 75 CF FC FD FD FCB    $E0,$C8,$EE,$75,$CF,$FC,$FD,$FD ; |...u....|
  F978: FB FB FB F7 77 77 DD 7F FCB    $FB,$FB,$FB,$F7,$77,$77,$DD,$7F ; |....ww..|
  F980: 6F EF EF DF CF DF BF BF FCB    $6F,$EF,$EF,$DF,$CF,$DF,$BF,$BF ; |o.......|
  F988: B7 BB FF F3 BF BF EF FF FCB    $B7,$BB,$FF,$F3,$BF,$BF,$EF,$FF ; |........|
  F990: FF FF FF DF FF FF 9F FF FCB    $FF,$FF,$FF,$DF,$FF,$FF,$9F,$FF ; |........|
  F998: F7 F7 EF EF EF DF DF FF FCB    $F7,$F7,$EF,$EF,$EF,$DF,$DF,$FF ; |........|
  F9A0: CF FF BE BE BE 7E 7D 7D FCB    $CF,$FF,$BE,$BE,$BE,$7E,$7D,$7D ; |.....~}}|
  F9A8: FD FA F2 FA 6E F7 FE FE FCB    $FD,$FA,$F2,$FA,$6E,$F7,$FE,$FE ; |....n...|
  F9B0: FE FD FD FD FB FB FB 7F FCB    $FE,$FD,$FD,$FD,$FB,$FB,$FB,$7F ; |........|
  F9B8: BB FF F7 F7 EF EF EF DF FCB    $BB,$FF,$F7,$F7,$EF,$EF,$EF,$DF ; |........|
  F9C0: DF FF FE FF B9 BD BD 7D FCB    $DF,$FF,$FE,$FF,$B9,$BD,$BD,$7D ; |.......}|
  F9C8: 3B 3B BB 56 76 FE FE CF FCB    $3B,$3B,$BB,$56,$76,$FE,$FE,$CF ; |;;.Vv...|
  F9D0: F5 F4 74 EB EA EA D6 D5 FCB    $F5,$F4,$74,$EB,$EA,$EA,$D6,$D5 ; |..t.....|
  F9D8: F7 DB 7B B7 BF BF 7F 7F FCB    $F7,$DB,$7B,$B7,$BF,$BF,$7F,$7F ; |..{.....|
  F9E0: 7F FF FE FC 6E DF 7B F9 FCB    $7F,$FF,$FE,$FC,$6E,$DF,$7B,$F9 ; |....n.{.|
  F9E8: FB 7F F7 FF FF FF FF DD FCB    $FB,$7F,$F7,$FF,$FF,$FF,$FF,$DD ; |........|
  F9F0: FF DE DF DB DB BF BF BF FCB    $FF,$DE,$DF,$DB,$DB,$BF,$BF,$BF ; |........|
  F9F8: 7F 7F EF FF EE D8 EF EF FCB    $7F,$7F,$EF,$FF,$EE,$D8,$EF,$EF ; |........|
  FA00: EF DD DD DD FB FF FB 3F FCB    $EF,$DD,$DD,$DD,$FB,$FF,$FB,$3F ; |.......?|
  FA08: F7 BF FF BF FF FF EF FF FCB    $F7,$BF,$FF,$BF,$FF,$FF,$EF,$FF ; |........|
  FA10: DF FF DB BF FD FF FF FF FCB    $DF,$FF,$DB,$BF,$FD,$FF,$FF,$FF ; |........|
  FA18: FF FF FF 9F FF BE DF FD FCB    $FF,$FF,$FF,$9F,$FF,$BE,$DF,$FD ; |........|
  FA20: FF DF FF FF FF AF FF DE FCB    $FF,$DF,$FF,$FF,$FF,$AF,$FF,$DE ; |........|
  FA28: BF BF EF FF 7F FF FE FF FCB    $BF,$BF,$EF,$FF,$7F,$FF,$FE,$FF ; |........|
  FA30: FF FF FF FF FB 7E FF FF FCB    $FF,$FF,$FF,$FF,$FB,$7E,$FF,$FF ; |.....~..|
  FA38: F7 FF F7 F7 FE EF AF B7 FCB    $F7,$FF,$F7,$F7,$FE,$EF,$AF,$B7 ; |........|
  FA40: FD D3 FE FE FE FD FD FD FCB    $FD,$D3,$FE,$FE,$FE,$FD,$FD,$FD ; |........|
  FA48: FB E5 73 E3 5D A3 83 83 FCB    $FB,$E5,$73,$E3,$5D,$A3,$83,$83 ; |..s.]...|
  FA50: 03 07 47 07 6E E9 5E F7 FCB    $03,$07,$47,$07,$6E,$E9,$5E,$F7 ; |..G.n.^.|
  FA58: DC DF DF BF BF BF 77 FF FCB    $DC,$DF,$DF,$BF,$BF,$BF,$77,$FF ; |......w.|
  FA60: 77 F7 BD 77 FE FE FE FD FCB    $77,$F7,$BD,$77,$FE,$FE,$FE,$FD ; |w..w....|
  FA68: FD FD FB FB FB FB 3F 7F FCB    $FD,$FD,$FB,$FB,$FB,$FB,$3F,$7F ; |......?.|
  FA70: FF FF FF FF FF F7 FF F7 FCB    $FF,$FF,$FF,$FF,$FF,$F7,$FF,$F7 ; |........|
  FA78: EF FF 7D 77 77 F7 EE EE FCB    $EF,$FF,$7D,$77,$77,$F7,$EE,$EE ; |..}ww...|
  FA80: FE DD FD A7 FC EF EB EB FCB    $FE,$DD,$FD,$A7,$FC,$EF,$EB,$EB ; |........|
  FA88: EB D7 D7 D7 AF BF AF EF FCB    $EB,$D7,$D7,$D7,$AF,$BF,$AF,$EF ; |........|
  FA90: 77 EF EF EF DF DF DF BF FCB    $77,$EF,$EF,$EF,$DF,$DF,$DF,$BF ; |w.......|
  FA98: FF BF F7 E7 73 7F 7F FF FCB    $FF,$BF,$F7,$E7,$73,$7F,$7F,$FF ; |....s...|
  FAA0: FE FE FE FD FF CF FF 9F FCB    $FE,$FE,$FE,$FD,$FF,$CF,$FF,$9F ; |........|
  FAA8: DB DB DB B7 B3 B3 6B 67 FCB    $DB,$DB,$DB,$B7,$B3,$B3,$6B,$67 ; |......kg|
  FAB0: EF EF EF 4C 5F 5F BF BE FCB    $EF,$EF,$EF,$4C,$5F,$5F,$BF,$BE ; |...L__..|
  FAB8: BE 7E 7D 7D FF 7D F7 FB FCB    $BE,$7E,$7D,$7D,$FF,$7D,$F7,$FB ; |.~}}.}..|
  FAC0: FB FB F7 F7 F7 EF EB EF FCB    $FB,$FB,$F7,$F7,$F7,$EF,$EB,$EF ; |........|
  FAC8: F7 BF FE FE FF FF FF 7F FCB    $F7,$BF,$FE,$FE,$FF,$FF,$FF,$7F ; |........|
  FAD0: FF 5F DD FD FF 9D FF FF FCB    $FF,$5F,$DD,$FD,$FF,$9D,$FF,$FF ; |._......|
  FAD8: BD FB FB FF FF F7 FF BE FCB    $BD,$FB,$FB,$FF,$FF,$F7,$FF,$BE ; |........|
  FAE0: AF FB FF FF FF FF FF FE FCB    $AF,$FB,$FF,$FF,$FF,$FF,$FF,$FE ; |........|
  FAE8: FF BD ED 7F FE FF FF FF FCB    $FF,$BD,$ED,$7F,$FE,$FF,$FF,$FF ; |........|
  FAF0: F3 F3 FF FF F7 FF EF 7B FCB    $F3,$F3,$FF,$FF,$F7,$FF,$EF,$7B ; |.......{|
  FAF8: FF DF DF FF FF FF FF FE FCB    $FF,$DF,$DF,$FF,$FF,$FF,$FF,$FE ; |........|
  FB00: FF FF DF F9 FF DF BF BF FCB    $FF,$FF,$DF,$F9,$FF,$DF,$BF,$BF ; |........|
  FB08: FF FF 7F EF E9 FF FE AF FCB    $FF,$FF,$7F,$EF,$E9,$FF,$FE,$AF ; |........|
  FB10: BF 7F 5F 6F FF EE EE FE FCB    $BF,$7F,$5F,$6F,$FF,$EE,$EE,$FE ; |.._o....|
  FB18: 78 F7 ED E8 E0 C0 D1 D1 FCB    $78,$F7,$ED,$E8,$E0,$C0,$D1,$D1 ; |x.......|
  FB20: A3 82 EB F7 3D F7 F7 F3 FCB    $A3,$82,$EB,$F7,$3D,$F7,$F7,$F3 ; |....=...|
  FB28: EF EF EF DB DF DD 7F FF FCB    $EF,$EF,$EF,$DB,$DF,$DD,$7F,$FF ; |........|
  FB30: BD BD BF 77 7F 6F DF BE FCB    $BD,$BD,$BF,$77,$7F,$6F,$DF,$BE ; |...w.o..|
  FB38: BE BE FE CF BF FF FF 7F FCB    $BE,$BE,$FE,$CF,$BF,$FF,$FF,$7F ; |........|
  FB40: 7F 7F FF FF FF FF 77 FE FCB    $7F,$7F,$FF,$FF,$FF,$FF,$77,$FE ; |......w.|
  FB48: DF DF BF BF BF 7F 7F FD FCB    $DF,$DF,$BF,$BF,$BF,$7F,$7F,$FD ; |........|
  FB50: 39 FF FB FA FA FA F5 F5 FCB    $39,$FF,$FB,$FA,$FA,$FA,$F5,$F5 ; |9.......|
  FB58: F5 EB CA EB BB DF FB FB FCB    $F5,$EB,$CA,$EB,$BB,$DF,$FB,$FB ; |........|
  FB60: FB F7 F7 F7 EF EF FF FD FCB    $FB,$F7,$F7,$F7,$EF,$EF,$FF,$FD ; |........|
  FB68: ED FE DF DF BF BF BF 7F FCB    $ED,$FE,$DF,$DF,$BF,$BF,$BF,$7F ; |........|
  FB70: 7F FF D3 FF E7 F6 F6 F6 FCB    $7F,$FF,$D3,$FF,$E7,$F6,$F6,$F6 ; |........|
  FB78: ED ED ED DB DB FB FB 3F FCB    $ED,$ED,$ED,$DB,$DB,$FB,$FB,$3F ; |.......?|
  FB80: D5 D5 D5 AB AF AF 5B 57 FCB    $D5,$D5,$D5,$AB,$AF,$AF,$5B,$57 ; |......[W|
  FB88: DF 7F EF FD FE FE FE FD FCB    $DF,$7F,$EF,$FD,$FE,$FE,$FE,$FD ; |........|
  FB90: FD FD FB FB 7A 7D EF E5 FCB    $FD,$FD,$FB,$FB,$7A,$7D,$EF,$E5 ; |....z}..|
  FB98: EF FF FF DF DF BB FF F7 FCB    $EF,$FF,$FF,$DF,$DF,$BB,$FF,$F7 ; |........|
  FBA0: BF 7F FF FF FF EF FE FE FCB    $BF,$7F,$FF,$FF,$FF,$EF,$FE,$FE ; |........|
  FBA8: DF FF FF BF FD FB FF FF FCB    $DF,$FF,$FF,$BF,$FD,$FB,$FF,$FF ; |........|
  FBB0: DF FF FF FF FF F9 EF 7B FCB    $DF,$FF,$FF,$FF,$FF,$F9,$EF,$7B ; |.......{|
  FBB8: DF FE FF FE FF FE FE FB FCB    $DF,$FE,$FF,$FE,$FF,$FE,$FE,$FB ; |........|
  FBC0: EF FF FB FF FE FF FF FF FCB    $EF,$FF,$FB,$FF,$FE,$FF,$FF,$FF ; |........|
  FBC8: FF DF EF FF BF BF FF F7 FCB    $FF,$DF,$EF,$FF,$BF,$BF,$FF,$F7 ; |........|
  FBD0: FF FF 7F EF EF FF FF FD FCB    $FF,$FF,$7F,$EF,$EF,$FF,$FF,$FD ; |........|
  FBD8: 7A 5B 3F ED EF ED DF D7 FCB    $7A,$5B,$3F,$ED,$EF,$ED,$DF,$D7 ; |z[?.....|
  FBE0: DF BF 5B BF 37 DE 35 2A FCB    $DF,$BF,$5B,$BF,$37,$DE,$35,$2A ; |..[.7.5*|
  FBE8: 3A 3A 30 54 70 E8 A6 EA FCB    $3A,$3A,$30,$54,$70,$E8,$A6,$EA ; |::0Tp...|
  FBF0: 75 EF FD FD FD 7B 79 FB FCB    $75,$EF,$FD,$FD,$FD,$7B,$79,$FB ; |u....{y.|
  FBF8: F7 7E 77 DF 73 EF EF EF FCB    $F7,$7E,$77,$DF,$73,$EF,$EF,$EF ; |.~w.s...|
  FC00: DF DF DF AF 9F BF BF FF FCB    $DF,$DF,$DF,$AF,$9F,$BF,$BF,$FF ; |........|
  FC08: F3 FF FF FF 7F FF EF DF FCB    $F3,$FF,$FF,$FF,$7F,$FF,$EF,$DF ; |........|
  FC10: DF 7F FF DD 77 77 77 EF FCB    $DF,$7F,$FF,$DD,$77,$77,$77,$EF ; |....www.|
  FC18: AF EF DE DD FF CA FF BE FCB    $AF,$EF,$DE,$DD,$FF,$CA,$FF,$BE ; |........|
  FC20: BE BE 7E 7D 7D FD FA DB FCB    $BE,$BE,$7E,$7D,$7D,$FD,$FA,$DB ; |..~}}...|
  FC28: FA FE F7 FE FE FE FD FD FCB    $FA,$FE,$F7,$FE,$FE,$FE,$FD,$FD ; |........|
  FC30: FD FB 7F 7B FF 3F F7 F7 FCB    $FD,$FB,$7F,$7B,$FF,$3F,$F7,$F7 ; |...{.?..|
  FC38: F7 EF EF EB DF FF EF FC FCB    $F7,$EF,$EF,$EB,$DF,$FF,$EF,$FC ; |........|
  FC40: FF B9 BD BD 7D 6B 7B FB FCB    $FF,$B9,$BD,$BD,$7D,$6B,$7B,$FB ; |....}k{.|
  FC48: F6 F6 BE FE AE F5 F5 F5 FCB    $F6,$F6,$BE,$FE,$AE,$F5,$F5,$F5 ; |........|
  FC50: EB 6B 6B D7 56 F7 DD 76 FCB    $EB,$6B,$6B,$D7,$56,$F7,$DD,$76 ; |.kk.V..v|
  FC58: B5 BF BF 7F 7F 7F FF AE FCB    $B5,$BF,$BF,$7F,$7F,$7F,$FF,$AE ; |........|
  FC60: F6 7E FF EB FF FF BF 7F FCB    $F6,$7E,$FF,$EB,$FF,$FF,$BF,$7F ; |.~......|
  FC68: F7 7F EE F4 DD FF DF FB FCB    $F7,$7F,$EE,$F4,$DD,$FF,$DF,$FB ; |........|
  FC70: DB FB F7 F7 FF EF FF 6F FCB    $DB,$FB,$F7,$F7,$FF,$EF,$FF,$6F ; |.......o|
  FC78: FF FE DC FE FE EE FD FF FCB    $FF,$FE,$DC,$FE,$FE,$EE,$FD,$FF ; |........|
  FC80: FD FF BF FB 3F F7 B7 F6 FCB    $FD,$FF,$BF,$FB,$3F,$F7,$B7,$F6 ; |....?...|
  FC88: F7 FE FF FF DD DF FF FB FCB    $F7,$FE,$FF,$FF,$DD,$DF,$FF,$FB ; |........|
  FC90: 3F BF B7 BF 7F D7 DF BF FCB    $3F,$BF,$B7,$BF,$7F,$D7,$DF,$BF ; |?.......|
  FC98: F7 FF BA FF F9 B7 D7 E7 FCB    $F7,$FF,$BA,$FF,$F9,$B7,$D7,$E7 ; |........|
  FCA0: DF DF DF 7F DE BF BF CF FCB    $DF,$DF,$DF,$7F,$DE,$BF,$BF,$CF ; |........|
  FCA8: 6D 6D 6F 5F FF FD FD F6 FCB    $6D,$6D,$6F,$5F,$FF,$FD,$FD,$F6 ; |mmo_....|
  FCB0: FB FB 7E E7 FF FF FF DF FCB    $FB,$FB,$7E,$E7,$FF,$FF,$FF,$DF ; |..~.....|
  FCB8: CF AF FD BD B7 BF 73 FB FCB    $CF,$AF,$FD,$BD,$B7,$BF,$73,$FB ; |......s.|
  FCC0: FA FB FB 78 78 F1 F2 73 FCB    $FA,$FB,$FB,$78,$78,$F1,$F2,$73 ; |...xx..s|
  FCC8: E3 5C BB DF CB B3 6B 6F FCB    $E3,$5C,$BB,$DF,$CB,$B3,$6B,$6F ; |.\....ko|
  FCD0: DE 5F EA 5E FF FC FD DF FCB    $DE,$5F,$EA,$5E,$FF,$FC,$FD,$DF ; |._.^....|
  FCD8: FF FB FA FA F5 77 F7 FD FCB    $FF,$FB,$FA,$FA,$F5,$77,$F7,$FD ; |.....w..|
  FCE0: F7 DF BF BE FD DD DD BB FCB    $F7,$DF,$BF,$BE,$FD,$DD,$DD,$BB ; |........|
  FCE8: FB FA FB 3F FF FF FF F7 FCB    $FB,$FA,$FB,$3F,$FF,$FF,$FF,$F7 ; |...?....|
  FCF0: FF FF EB FF F5 FB DF F9 FCB    $FF,$FF,$EB,$FF,$F5,$FB,$DF,$F9 ; |........|
  FCF8: F9 ED ED 5B 7E F6 DC EE FCB    $F9,$ED,$ED,$5B,$7E,$F6,$DC,$EE ; |...[~...|
  FD00: EF FC EF ED EB EF 9F F3 FCB    $EF,$FC,$EF,$ED,$EB,$EF,$9F,$F3 ; |........|
  FD08: B3 E3 B7 AE EF 7E E7 FF FCB    $B3,$E3,$B7,$AE,$EF,$7E,$E7,$FF ; |.....~..|
  FD10: EF DF FF F7 F7 B7 BF F7 FCB    $EF,$DF,$FF,$F7,$F7,$B7,$BF,$F7 ; |........|
  FD18: B7 7B FF 7F FF FE FF EF FCB    $B7,$7B,$FF,$7F,$FF,$FE,$FF,$EF ; |.{......|
  FD20: FF CC CF FF 9F FB D9 DB FCB    $FF,$CC,$CF,$FF,$9F,$FB,$D9,$DB ; |........|
  FD28: B7 FF FF FB EB EF EF FD FCB    $B7,$FF,$FF,$FB,$EB,$EF,$EF,$FD ; |........|
  FD30: FC DE DF BF FF FA EE 3D FCB    $FC,$DE,$DF,$BF,$FF,$FA,$EE,$3D ; |.......=|
  FD38: 55 DF BD F7 EB FA BB 77 FCB    $55,$DF,$BD,$F7,$EB,$FA,$BB,$77 ; |U......w|
  FD40: 7B BB D7 EB 6F F7 BD 7E FCB    $7B,$BB,$D7,$EB,$6F,$F7,$BD,$7E ; |{...o..~|
  FD48: F7 FF FF FF FF FF DD DF FCB    $F7,$FF,$FF,$FF,$FF,$FF,$DD,$DF ; |........|
  FD50: FD EB F9 FF FF EF 7B FB FCB    $FD,$EB,$F9,$FF,$FF,$EF,$7B,$FB ; |......{.|
  FD58: 7F FF F6 BF FE EF FB FB FCB    $7F,$FF,$F6,$BF,$FE,$EF,$FB,$FB ; |........|
  FD60: FB F7 D9 DD BE BF BF EF FCB    $FB,$F7,$D9,$DD,$BE,$BF,$BF,$EF ; |........|
  FD68: 77 FA FF FF FF CF FB FE FCB    $77,$FA,$FF,$FF,$FF,$CF,$FB,$FE ; |w.......|
  FD70: 9D F5 FF EF DB DF DF FF FCB    $9D,$F5,$FF,$EF,$DB,$DF,$DF,$FF ; |........|
  FD78: FF F6 F7 FF FD FF BE 9F FCB    $FF,$F6,$F7,$FF,$FD,$FF,$BE,$9F ; |........|
  FD80: FF F9 FB B7 BF FF FF 7D FCB    $FF,$F9,$FB,$B7,$BF,$FF,$FF,$7D ; |.......}|
  FD88: ED ED EF 38 1F 1F 37 6E FCB    $ED,$ED,$EF,$38,$1F,$1F,$37,$6E ; |...8..7n|
  FD90: EF EF 5D FE DC 38 F7 EC FCB    $EF,$EF,$5D,$FE,$DC,$38,$F7,$EC ; |..]..8..|
  FD98: 7D FD DA FF F5 79 8F B9 FCB    $7D,$FD,$DA,$FF,$F5,$79,$8F,$B9 ; |}....y..|
  FDA0: D7 3F 77 DF 5F BF FE EF FCB    $D7,$3F,$77,$DF,$5F,$BF,$FE,$EF ; |.?w._...|
  FDA8: FF FD DD 7D FF B5 BF AF FCB    $FF,$FD,$DD,$7D,$FF,$B5,$BF,$AF ; |...}....|
  FDB0: 7F FF 7F EF FE BE FE FE FCB    $7F,$FF,$7F,$EF,$FE,$BE,$FE,$FE ; |........|
  FDB8: CF FF FF FF FF BF BF 7F FCB    $CF,$FF,$FF,$FF,$FF,$BF,$BF,$7F ; |........|
  FDC0: 7F FF FF 7F 7E 4E C6 9A FCB    $7F,$FF,$FF,$7F,$7E,$4E,$C6,$9A ; |....~N..|
  FDC8: FD FF FF 3F FB 39 FF 6B FCB    $FD,$FF,$FF,$3F,$FB,$39,$FF,$6B ; |...?.9.k|
  FDD0: 7B 6E FE EC F5 F7 CE 6F FCB    $7B,$6E,$FE,$EC,$F5,$F7,$CE,$6F ; |{n.....o|
  FDD8: EB BB DD FB FF FF FF FF FCB    $EB,$BB,$DD,$FB,$FF,$FF,$FF,$FF ; |........|
  FDE0: F3 ED FB EF FD ED DC FF FCB    $F3,$ED,$FB,$EF,$FD,$ED,$DC,$FF ; |........|
  FDE8: FD FD FB BF 7F 7F F3 F3 FCB    $FD,$FD,$FB,$BF,$7F,$7F,$F3,$F3 ; |........|
  FDF0: FF E7 7E BF FF FF AD ED FCB    $FF,$E7,$7E,$BF,$FF,$FF,$AD,$ED ; |..~.....|
  FDF8: DA FB FB FB 3F 9F DF DE FCB    $DA,$FB,$FB,$FB,$3F,$9F,$DF,$DE ; |....?...|
  FE00: BE EF EB DF 6B DD 77 EF FCB    $BE,$EF,$EB,$DF,$6B,$DD,$77,$EF ; |....k.w.|
  FE08: FD 7A 7F F7 7E ED F9 B3 FCB    $FD,$7A,$7F,$F7,$7E,$ED,$F9,$B3 ; |.z..~...|
  FE10: FD FB 7D AF DF FF DF FF FCB    $FD,$FB,$7D,$AF,$DF,$FF,$DF,$FF ; |..}.....|
  FE18: FB FF FF F7 77 FF 7F 7F FCB    $FB,$FF,$FF,$F7,$77,$FF,$7F,$7F ; |....w...|
  FE20: CF FF FF 9F DF 9F BF FD FCB    $CF,$FF,$FF,$9F,$DF,$9F,$BF,$FD ; |........|
  FE28: BF FF F3 7A EF FF FF FE FCB    $BF,$FF,$F3,$7A,$EF,$FF,$FF,$FE ; |...z....|
  FE30: F7 EF FF EF 7B 9F 7E FE FCB    $F7,$EF,$FF,$EF,$7B,$9F,$7E,$FE ; |....{.~.|
  FE38: FF FF FF BF FF EF FD FF FCB    $FF,$FF,$FF,$BF,$FF,$EF,$FD,$FF ; |........|
  FE40: F7 DE FE FF FF FF BF 5D FCB    $F7,$DE,$FE,$FF,$FF,$FF,$BF,$5D ; |.......]|
  FE48: 6B FF FF FF E7 F6 FF FF FCB    $6B,$FF,$FF,$FF,$E7,$F6,$FF,$FF ; |k.......|
  FE50: FF FF FD FB FF 7B 7B 3B FCB    $FF,$FF,$FD,$FB,$FF,$7B,$7B,$3B ; |.....{{;|
  FE58: DE EF FF FF DF BF 7F 9F FCB    $DE,$EF,$FF,$FF,$DF,$BF,$7F,$9F ; |........|
  FE60: BE 3F CE FD 1B DD AD 5B FCB    $BE,$3F,$CE,$FD,$1B,$DD,$AD,$5B ; |.?.....[|
  FE68: 5A 43 A6 A3 F2 FD CF DD FCB    $5A,$43,$A6,$A3,$F2,$FD,$CF,$DD ; |ZC......|
  FE70: D5 FF FF AB BB 77 7F 77 FCB    $D5,$FF,$FF,$AB,$BB,$77,$7F,$77 ; |.....w.w|
  FE78: DF 77 EF BF FF FF 7F D7 FCB    $DF,$77,$EF,$BF,$FF,$FF,$7F,$D7 ; |.w......|
  FE80: B5 BF B3 AF FF F3 FF FF FCB    $B5,$BF,$B3,$AF,$FF,$F3,$FF,$FF ; |........|
  FE88: DF 7F FF FF 7F FF FF FE FCB    $DF,$7F,$FF,$FF,$7F,$FF,$FF,$FE ; |........|
  FE90: 9D 9F F3 FF FF E7 7F FF FCB    $9D,$9F,$F3,$FF,$FF,$E7,$7F,$FF ; |........|
  FE98: CC 7E CE FF DE 9E FF FF FCB    $CC,$7E,$CE,$FF,$DE,$9E,$FF,$FF ; |.~......|
  FEA0: 3F EF BD FB FB FA EE F7 FCB    $3F,$EF,$BD,$FB,$FB,$FA,$EE,$F7 ; |?.......|
  FEA8: FE 7F BF 7F FF CF 1E FE FCB    $FE,$7F,$BF,$7F,$FF,$CF,$1E,$FE ; |........|
  FEB0: 7F 3F 3B F7 FF FF FF FD FCB    $7F,$3F,$3B,$F7,$FF,$FF,$FF,$FD ; |.?;.....|
  FEB8: 77 F7 DE FE F4 FF B9 DF FCB    $77,$F7,$DE,$FE,$F4,$FF,$B9,$DF ; |w.......|
  FEC0: DB FF FF F7 F7 EF FE FE FCB    $DB,$FF,$FF,$F7,$F7,$EF,$FE,$FE ; |........|
  FEC8: FE EF EF F7 FF FF 6F FF FCB    $FE,$EF,$EF,$F7,$FF,$FF,$6F,$FF ; |......o.|
  FED0: FF 5F F7 DF 7B BE EE F5 FCB    $FF,$5F,$F7,$DF,$7B,$BE,$EE,$F5 ; |._..{...|
  FED8: FF DF FF FF 7F AB 5E DF FCB    $FF,$DF,$FF,$FF,$7F,$AB,$5E,$DF ; |......^.|
  FEE0: EB 77 FE FF FF FC FF FF FCB    $EB,$77,$FE,$FF,$FF,$FC,$FF,$FF ; |.w......|
  FEE8: FD DD EF DE FF FF FF FA FCB    $FD,$DD,$EF,$DE,$FF,$FF,$FF,$FA ; |........|
  FEF0: FD FD F5 FB EB EF FD BC FCB    $FD,$FD,$F5,$FB,$EB,$EF,$FD,$BC ; |........|
  FEF8: B7 B7 7F 7F 7F EF BE 3A FCB    $B7,$B7,$7F,$7F,$7F,$EF,$BE,$3A ; |.......:|
  FF00: 7A 6A E7 7F 7F FF FF FF FCB    $7A,$6A,$E7,$7F,$7F,$FF,$FF,$FF ; |zj......|
  FF08: FF FF DF FF FF 3B FF FF FCB    $FF,$FF,$DF,$FF,$FF,$3B,$FF,$FF ; |.....;..|
  FF10: FF FF FF FF FF FF FF EE FCB    $FF,$FF,$FF,$FF,$FF,$FF,$FF,$EE ; |........|
  FF18: FF F9 FF FF FF FF FF FF FCB    $FF,$F9,$FF,$FF,$FF,$FF,$FF,$FF ; |........|
  FF20: FF DE FF FF 8F F3 FB FB FCB    $FF,$DE,$FF,$FF,$8F,$F3,$FB,$FB ; |........|
  FF28: F7 F7 F7 EF EF FF DF 7F FCB    $F7,$F7,$F7,$EF,$EF,$FF,$DF,$7F ; |........|
  FF30: CF 8E 8E 1E 1D 1D 3D 7A FCB    $CF,$8E,$8E,$1E,$1D,$1D,$3D,$7A ; |......=z|
  FF38: FE FA FF 73 6F 7F FF FE FCB    $FE,$FA,$FF,$73,$6F,$7F,$FF,$FE ; |...so...|
  FF40: FE FE FD FD FF FF DD BB FCB    $FE,$FE,$FD,$FD,$FF,$FF,$DD,$BB ; |........|
  FF48: BB BB 77 77 77 EF EE EE FCB    $BB,$BB,$77,$77,$77,$EF,$EE,$EE ; |..www...|
  FF50: EE FF FC FB FB FB F7 F7 FCB    $EE,$FF,$FC,$FB,$FB,$FB,$F7,$F7 ; |........|
  FF58: F7 EF EF E7 7F E7 EF EF FCB    $F7,$EF,$EF,$E7,$7F,$E7,$EF,$EF ; |........|
  FF60: EF DF DF DF BF B7 BD FF FCB    $EF,$DF,$DF,$DF,$BF,$B7,$BD,$FF ; |........|
  FF68: BB B7 B6 B7 6F 6F 6F DF FCB    $BB,$B7,$B6,$B7,$6F,$6F,$6F,$DF ; |....ooo.|
  FF70: DE BE BA FE BD BF 9F 5F FCB    $DE,$BE,$BA,$FE,$BD,$BF,$9F,$5F ; |......._|
  FF78: 3F 3F BF 7E FE FE FF CF FCB    $3F,$3F,$BF,$7E,$FE,$FE,$FF,$CF ; |??.~....|
  FF80: DD DD DD BB BB BB 77 77 FCB    $DD,$DD,$DD,$BB,$BB,$BB,$77,$77 ; |......ww|
  FF88: 7F FF 77 EE E7 ED DF DF FCB    $7F,$FF,$77,$EE,$E7,$ED,$DF,$DF ; |..w.....|
  FF90: DF BF BF BF 9F BF F3 F9 FCB    $DF,$BF,$BF,$BF,$9F,$BF,$F3,$F9 ; |........|
  FF98: F9 F9 F3 F3 F3 E7 E7 ED FCB    $F9,$F9,$F3,$F3,$F3,$E7,$E7,$ED ; |........|
  FFA0: E5 DD EF EF ED DF DF DF FCB    $E5,$DD,$EF,$EF,$ED,$DF,$DF,$DF ; |........|
  FFA8: BF BF BF AF FC FE FE FE FCB    $BF,$BF,$BF,$AF,$FC,$FE,$FE,$FE ; |........|
  FFB0: FF FF FF FF FF 2F 7B FF FCB    $FF,$FF,$FF,$FF,$FF,$2F,$7B,$FF ; |...../{.|
  FFB8: E7 FF FF FF FD FD FD FB FCB    $E7,$FF,$FF,$FF,$FD,$FD,$FD,$FB ; |........|
  FFC0: FB FD DF 3F BF B7 B7 6F FCB    $FB,$FD,$DF,$3F,$BF,$B7,$B7,$6F ; |...?...o|
  FFC8: EF 6F DF DE 5F 5E FF FD FCB    $EF,$6F,$DF,$DE,$5F,$5E,$FF,$FD ; |.o.._^..|
  FFD0: DF DF FF FF FF FF FF 7F FCB    $DF,$DF,$FF,$FF,$FF,$FF,$FF,$7F ; |........|
  FFD8: 7F FF FF FF 3F 3F 3F 3F FCB    $7F,$FF,$FF,$FF,$3F,$3F,$3F,$3F ; |....????|
  FFE0: 3F 3F 3F 3F 3F 3F 3F 3F FCB    $3F,$3F,$3F,$3F,$3F,$3F,$3F,$3F ; |????????|
  FFE8: 3F 3F                   FCB    $3F,$3F                         ; |??|

; === EPROM Tail Padding (0x3F SWI Fill, 6 bytes) ($FFEA..$FFEF, 6 bytes) ===
  FFEA: 3F 3F 3F 3F 3F 3F       FCB    $3F,$3F,$3F,$3F,$3F,$3F         ; |??????|
