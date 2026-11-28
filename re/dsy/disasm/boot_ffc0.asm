; =============================================================================
; Tektronix 11801 Display Subsystem (DSY) — Reset Vector & RAMless Kernel Boot
; =============================================================================
; Binary:   firmware/dsy_80186.bin (128 KiB, mapped 0xE0000..0xFFFFF)
; EPROMs:   U612 = 160-5503-02.bin (even/LSB, Fletcher-16 0x1539, tag 0xF8)
;           U602 = 160-5502-02.bin (odd/MSB,  Fletcher-16 0x1FE6, tag 0xF9)
; CPU:      Intel 80186 (16-bit data bus, real mode)
; Region:   0xFFC00..0xFFFFF (CS = 0xFFC0, Reset Vector at FFFF:0000)
;
; Overview:
;   1. Reset vector at FFFF:0000 jumps far to FFC0:0000.
;   2. Disables interrupts, posts initial POST code (0x0200) to diagnostic
;      latch (port 0x0100), and configures the 80186 Peripheral Control Block
;      (PCB) at I/O 0xFF00..0xFFFF:
;        - UMCS (0xFFA0) = 0xC038  -> 256 KiB ROM window 0xC0000..0xFFFFF
;        - LMCS (0xFFA2) = 0x00F8  ->  64 KiB SRAM at 0x00000..0x0FFFF
;        - PACS (0xFFA4) = 0x003B  -> PCS0..6 I/O base 0x0000 (3 wait states)
;        - MMCS (0xFFA6) = 0x41F8  -> Mid-range memory base 0x40000
;        - MPCS (0xFFA8) = 0xA0B8  -> 256 KiB MCS (4x64 KiB: 0x40000..0x7FFFF),
;                                     7 PCS pins in I/O space
;   3. Halts all 3 timers and both DMA channels, masks interrupts (IMASK=0xFD).
;   4. Initializes the MC6845/HD6345 CRTC (ports 0x0080/0x0082) for the
;      vertical-scan CRT display (44x16 = 704 px x 35x16 = 560 lines, 96-byte
;      stride per column).
;   5. Initializes Video Timing/Attributes/Priority registers (ports 0x0000..0x001E)
;      and shifts a 24-bit configuration word (0x053977) into the CRT driver /
;      intensity serial chain via port 0x0012.
;   6. Clears Bit Plane 1 (0x6000:0000, 0x6900 words = 53,760 bytes),
;      Bit Plane 2 (0x5000:0000, 0x6900 words), and Trace Plane control area
;      (0x7000:0x8000, 0x460 words = 0x1000).
;   7. Draws "Diagnostics in Progress" directly to Bit Plane 1 using the ROM
;      10x16 bitmap font at EAAF:0E40 (0xEB930) WITHOUT using any RAM or stack
;      (using SP, BP, ES as loop/scratch registers!).
;   8. Runs a RAMless SRAM kernel test:
;        - Walking-1 data line test at 0000:0000 (17 iterations: 0x8000..0x0000).
;          On failure, draws "Dsy Kernel Failure / RAM Data Line" and loops
;          pulsing the failing bit + diagnostic latch bit 15 for scope probing.
;        - 5-pass March/Address-Data test over 0000:0000..0000:07FF
;          (patterns 0xAAAA -> 0xCCCC -> 0xF0F0 -> 0x5555 -> 0xAAAA -> 0x0000).
;          On failure, draws "Dsy Kernel Failure / RAM Data Bit" and loops.
;   9. Sets up initial stack SS:SP = 00C0:0370, enables interrupts (STI), and
;      far-calls F12C:0000 (C kernel POST runner).
; =============================================================================

; -----------------------------------------------------------------------------
; Reset Vector (0xFFFF0 / FFFF:0000)
; -----------------------------------------------------------------------------
FFFF:0000  EA 00 00 C0 FF    jmp far 0xFFC0:0x0000   ; Jump to boot entry

; -----------------------------------------------------------------------------
; Boot Entry Point (0xFFC00 / FFC0:0000)
; -----------------------------------------------------------------------------
FFC0:0000  FA                cli                     ; Disable maskable interrupts
FFC0:0001  BA 00 01          mov   dx, 0x0100        ; PCS2: Diagnostic status latch
FFC0:0004  B8 00 02          mov   ax, 0x0200        ; Status = POST active, code 0x00
FFC0:0007  EF                out   dx, ax

; --- 80186 Peripheral Control Block (PCB) & Chip-Select Initialization -------
FFC0:0008  BA FE FF          mov   dx, 0xFFFE        ; RELREG (PCB Relocation Register)
FFC0:000B  B8 FF 20          mov   ax, 0x20FF        ; PCB in I/O space @ 0xFF00..0xFFFF
FFC0:000E  EF                out   dx, ax

FFC0:000F  B8 3B 00          mov   ax, 0x003B        ; PACS: base 0x0000, 3 wait states, RDY
FFC0:0012  BA A4 FF          mov   dx, 0xFFA4        ; PACS register
FFC0:0015  EF                out   dx, ax

FFC0:0016  B8 F8 00          mov   ax, 0x00F8        ; LMCS: 64 KiB SRAM (0x00000..0x0FFFF), 0 WS
FFC0:0019  BA A2 FF          mov   dx, 0xFFA2        ; LMCS register
FFC0:001C  EF                out   dx, ax

FFC0:001D  B8 38 C0          mov   ax, 0xC038        ; UMCS: 256 KiB ROM (0xC0000..0xFFFFF), 0 WS
FFC0:0020  BA A0 FF          mov   dx, 0xFFA0        ; UMCS register
FFC0:0023  EF                out   dx, ax

FFC0:0024  B8 F8 41          mov   ax, 0x41F8        ; MMCS: mid-range base 0x40000, 0 WS
FFC0:0027  BA A6 FF          mov   dx, 0xFFA6        ; MMCS register
FFC0:002A  EF                out   dx, ax

FFC0:002B  B8 B8 A0          mov   ax, 0xA0B8        ; MPCS: 256 KiB (4x64 KiB MCS0..3), 7 PCS in I/O
FFC0:002E  BA A8 FF          mov   dx, 0xFFA8        ; MPCS register
FFC0:0031  EF                out   dx, ax

; --- Halt Timers 0/1/2 and DMA 0/1, Configure Interrupt Controller -----------
FFC0:0032  B8 00 40          mov   ax, 0x4000        ; INH=1, EN=0 (disable timer)
FFC0:0035  BA 56 FF          mov   dx, 0xFF56        ; T0CON (Timer 0 Control)
FFC0:0038  EF                out   dx, ax
FFC0:0039  BA 5E FF          mov   dx, 0xFF5E        ; T1CON (Timer 1 Control)
FFC0:003C  EF                out   dx, ax
FFC0:003D  BA 66 FF          mov   dx, 0xFF66        ; T2CON (Timer 2 Control)
FFC0:0040  EF                out   dx, ax

FFC0:0041  B8 05 00          mov   ax, 0x0005        ; CHG=1, ST/STOP=0, TC=1 (stop DMA)
FFC0:0044  BA CA FF          mov   dx, 0xFFCA        ; D0CON (DMA 0 Control)
FFC0:0047  EF                out   dx, ax
FFC0:0048  BA DA FF          mov   dx, 0xFFDA        ; D1CON (DMA 1 Control)
FFC0:004B  EF                out   dx, ax

FFC0:004C  B8 0C 00          mov   ax, 0x000C        ; Masked (MSK=1), priority 4
FFC0:004F  BA 32 FF          mov   dx, 0xFF32        ; TCUCON (Timer Interrupt Control)
FFC0:0052  EF                out   dx, ax
FFC0:0053  BA 34 FF          mov   dx, 0xFF34        ; DMA0CON (DMA 0 Interrupt Control)
FFC0:0056  EF                out   dx, ax
FFC0:0057  BA 36 FF          mov   dx, 0xFF36        ; DMA1CON (DMA 1 Interrupt Control)
FFC0:005A  EF                out   dx, ax

FFC0:005B  BA 28 FF          mov   dx, 0xFF28        ; IMASK (Interrupt Mask Register)
FFC0:005E  B8 FD 00          mov   ax, 0x00FD        ; Mask all except bit 1
FFC0:0061  EF                out   dx, ax
FFC0:0062  BA 2A FF          mov   dx, 0xFF2A        ; PRIMSK (Priority Mask)
FFC0:0065  B8 FF FF          mov   ax, 0xFFFF
FFC0:0068  EF                out   dx, ax

; --- MC6845 / HD6345 CRTC Initialization (PCS1: 0x0080=idx, 0x0082=data) -----
; Vertical-scan CRT geometry:
;   R0  = 0x37 (55+1 = 56 total chars/scan)     R1  = 0x2C (44 displayed = 704 px)
;   R2  = 0x2A (42 HSync pos)                   R3  = 0x0A (HSync width = 10)
;   R4  = 0x24 (36+1 = 37 total rows)           R5  = 0x08 (8 extra scanlines)
;   R6  = 0x23 (35 displayed rows = 560 lines)  R7  = 0x23 (35 VSync pos)
;   R8  = 0x04 (Interlace/mode = 0x04)          R9  = 0x0F (15+1 = 16 scanlines/row)
;   R12 = 0x00 (Start address high)             R13 = 0x00 (Start address low)
FFC0:0069  BA 80 00          mov   dx, 0x0080        ; CRTC_ADDR
FFC0:006C  B8 00 00          mov   ax, 0x0000        ; R0: Horizontal Total
FFC0:006F  EF                out   dx, ax
FFC0:0070  BA 82 00          mov   dx, 0x0082        ; CRTC_DATA
FFC0:0073  B8 37 00          mov   ax, 0x0037
FFC0:0076  EF                out   dx, ax
FFC0:0077  BA 80 00          mov   dx, 0x0080
FFC0:007A  B8 01 00          mov   ax, 0x0001        ; R1: Horizontal Displayed = 44 (0x2C)
FFC0:007D  EF                out   dx, ax
FFC0:007E  BA 82 00          mov   dx, 0x0082
FFC0:0081  B8 2C 00          mov   ax, 0x002C
FFC0:0084  EF                out   dx, ax
FFC0:0085  BA 80 00          mov   dx, 0x0080
FFC0:0088  B8 02 00          mov   ax, 0x0002        ; R2: Horizontal Sync Position = 42
FFC0:008B  EF                out   dx, ax
FFC0:008C  BA 82 00          mov   dx, 0x0082
FFC0:008F  B8 2A 00          mov   ax, 0x002A
FFC0:0092  EF                out   dx, ax
FFC0:0093  BA 80 00          mov   dx, 0x0080
FFC0:0096  B8 03 00          mov   ax, 0x0003        ; R3: Sync Width = 10
FFC0:0099  EF                out   dx, ax
FFC0:009A  BA 82 00          mov   dx, 0x0082
FFC0:009D  B8 0A 00          mov   ax, 0x000A
FFC0:00A0  EF                out   dx, ax
FFC0:00A1  BA 80 00          mov   dx, 0x0080
FFC0:00A4  B8 04 00          mov   ax, 0x0004        ; R4: Vertical Total = 36
FFC0:00A7  EF                out   dx, ax
FFC0:00A8  BA 82 00          mov   dx, 0x0082
FFC0:00AB  B8 24 00          mov   ax, 0x0024
FFC0:00AE  EF                out   dx, ax
FFC0:00AF  BA 80 00          mov   dx, 0x0080
FFC0:00B2  B8 05 00          mov   ax, 0x0005        ; R5: Vertical Total Adjust = 8
FFC0:00B5  EF                out   dx, ax
FFC0:00B6  BA 82 00          mov   dx, 0x0082
FFC0:00B9  B8 08 00          mov   ax, 0x0008
FFC0:00BC  EF                out   dx, ax
FFC0:00BD  BA 80 00          mov   dx, 0x0080
FFC0:00C0  B8 06 00          mov   ax, 0x0006        ; R6: Vertical Displayed = 35 (0x23)
FFC0:00C3  EF                out   dx, ax
FFC0:00C4  BA 82 00          mov   dx, 0x0082
FFC0:00C7  B8 23 00          mov   ax, 0x0023
FFC0:00CA  EF                out   dx, ax
FFC0:00CB  BA 80 00          mov   dx, 0x0080
FFC0:00CE  B8 07 00          mov   ax, 0x0007        ; R7: Vertical Sync Position = 35
FFC0:00D1  EF                out   dx, ax
FFC0:00D2  BA 82 00          mov   dx, 0x0082
FFC0:00D5  B8 23 00          mov   ax, 0x0023
FFC0:00D8  EF                out   dx, ax
FFC0:00D9  BA 80 00          mov   dx, 0x0080
FFC0:00DC  B8 08 00          mov   ax, 0x0008        ; R8: Interlace / Mode = 0x04
FFC0:00DF  EF                out   dx, ax
FFC0:00E0  BA 82 00          mov   dx, 0x0082
FFC0:00E3  B8 04 00          mov   ax, 0x0004
FFC0:00E6  EF                out   dx, ax
FFC0:00E7  BA 80 00          mov   dx, 0x0080
FFC0:00EA  B8 09 00          mov   ax, 0x0009        ; R9: Max Scanline Address = 15 (16 lines/row)
FFC0:00ED  EF                out   dx, ax
FFC0:00EE  BA 82 00          mov   dx, 0x0082
FFC0:00F1  B8 0F 00          mov   ax, 0x000F
FFC0:00F4  EF                out   dx, ax
FFC0:00F5  BA 80 00          mov   dx, 0x0080
FFC0:00F8  B8 0C 00          mov   ax, 0x000C        ; R12: Start Address High = 0x00
FFC0:00FB  EF                out   dx, ax
FFC0:00FC  BA 82 00          mov   dx, 0x0082
FFC0:00FF  B8 00 00          mov   ax, 0x0000
FFC0:0102  EF                out   dx, ax
FFC0:0103  BA 80 00          mov   dx, 0x0080
FFC0:0106  B8 0D 00          mov   ax, 0x000D        ; R13: Start Address Low = 0x00
FFC0:0109  EF                out   dx, ax
FFC0:010A  BA 82 00          mov   dx, 0x0082
FFC0:010D  B8 00 00          mov   ax, 0x0000
FFC0:0110  EF                out   dx, ax

; --- Video Timing, Priority, Attribute & Display Control (PCS0: 0x0000..0x001E)
FFC0:0111  BA 00 00          mov   dx, 0x0000        ; Video Timing / Mode Reg 0
FFC0:0114  B8 02 00          mov   ax, 0x0002
FFC0:0117  EF                out   dx, ax
FFC0:0118  BA 02 00          mov   dx, 0x0002        ; Video Timing Reg 2
FFC0:011B  B8 24 00          mov   ax, 0x0024
FFC0:011E  EF                out   dx, ax
FFC0:011F  BA 04 00          mov   dx, 0x0004        ; Video Attribute / Priority Reg 4
FFC0:0122  B8 27 00          mov   ax, 0x0027
FFC0:0125  EF                out   dx, ax
FFC0:0126  BA 04 00          mov   dx, 0x0004
FFC0:0129  B8 D1 00          mov   ax, 0x00D1
FFC0:012C  EF                out   dx, ax
FFC0:012D  BA 08 00          mov   dx, 0x0008        ; Video Shifter / Priority Reg 8
FFC0:0130  B8 DF 00          mov   ax, 0x00DF
FFC0:0133  EF                out   dx, ax
FFC0:0134  BA 06 00          mov   dx, 0x0006        ; Video Control Reg 6
FFC0:0137  B8 03 00          mov   ax, 0x0003
FFC0:013A  EF                out   dx, ax
FFC0:013B  BA 0C 00          mov   dx, 0x000C        ; Video Mask / Enable Reg C
FFC0:013E  B8 FF 00          mov   ax, 0x00FF
FFC0:0141  EF                out   dx, ax
FFC0:0142  BA 10 00          mov   dx, 0x0010        ; DSY Control Reg 1 (plane/DMA select)
FFC0:0145  B8 00 00          mov   ax, 0x0000
FFC0:0148  EF                out   dx, ax
FFC0:0149  BA 12 00          mov   dx, 0x0012        ; DSY Control Reg 2 (blanking + serial DAC)
FFC0:014C  B8 80 00          mov   ax, 0x0080        ; Bit 7 = unblank/enable
FFC0:014F  EF                out   dx, ax
FFC0:0150  BA 1E 00          mov   dx, 0x001E        ; Video Reg 1E = 0
FFC0:0153  B8 00 00          mov   ax, 0x0000
FFC0:0156  EF                out   dx, ax

; --- Shift 24-bit initial configuration (0x053977) into CRT serial chain -----
FFC0:0157  B9 18 00          mov   cx, 0x0018        ; 24 bits
FFC0:015A  BA 12 00          mov   dx, 0x0012        ; DSY Control Reg 2
FFC0:015D  BE 77 39          mov   si, 0x3977        ; Low 16 bits of 0x053977
FFC0:0160  BF 05 00          mov   di, 0x0005        ; High 8 bits of 0x053977
FFC0:0163  B8 80 00          mov   ax, 0x0080        ; Clock low, unblanked
FFC0:0166  EF                out   dx, ax
FFC0:0167  8B C6             mov   ax, si            ; Bit 0 of AL = current serial bit
FFC0:0169  D1 EF             shr   di, 1             ; Shift 24-bit DI:SI right by 1
FFC0:016B  D1 DE             rcr   si, 1
FFC0:016D  0C 84             or    al, 0x84          ; Bit 7=enable, bit 2=strobe/clk
FFC0:016F  EE                out   dx, al            ; Clock bit out
FFC0:0170  E2 F1             loop  0x0163
FFC0:0172  B8 80 00          mov   ax, 0x0080        ; Deassert serial clock/strobe
FFC0:0175  EF                out   dx, ax

; --- Clear Bit Plane 1 (0x60000), Bit Plane 2 (0x50000), Trace Plane (0x78000)
FFC0:0176  FC                cld
FFC0:0177  B8 00 60          mov   ax, 0x6000        ; MCS2: Bit Plane 1
FFC0:017A  8E C0             mov   es, ax
FFC0:017C  B8 00 00          mov   ax, 0x0000
FFC0:017F  B9 00 69          mov   cx, 0x6900        ; 26,880 words = 53,760 bytes (560 x 96)
FFC0:0182  BF 00 00          mov   di, 0x0000
FFC0:0185  F3 AB             rep   stosw

FFC0:0187  B9 00 69          mov   cx, 0x6900        ; 26,880 words
FFC0:018A  BF 00 00          mov   di, 0x0000
FFC0:018D  B8 00 50          mov   ax, 0x5000        ; MCS1: Bit Plane 2
FFC0:0190  8E C0             mov   es, ax
FFC0:0192  B8 00 00          mov   ax, 0x0000
FFC0:0195  F3 AB             rep   stosw

FFC0:0197  B9 60 04          mov   cx, 0x0460        ; 1,120 words = Trace Plane ctrl/clear
FFC0:019A  B8 00 70          mov   ax, 0x7000        ; MCS3: Trace Plane
FFC0:019D  8E C0             mov   es, ax
FFC0:019F  BF 00 80          mov   di, 0x8000
FFC0:01A2  B8 00 10          mov   ax, 0x1000        ; Idle/blank trace sentinel (0x1000)
FFC0:01A5  F3 AB             rep   stosw

; --- RAMless Banner: Draw "Diagnostics in Progress" to Bit Plane 1 -----------
; Strings at F093:0032 (0xF0962): 2 lines x 25 bytes (24 chars + NUL).
; Font at EAAF:0E40 (0xEB930): 10 words (20 bytes) per ASCII glyph.
; Dest at 6000:2EB8 - 2*line + (char_idx*10 + col)*0x60 (vertical-scan CRT!).
FFC0:01A7  BD 00 00          mov   bp, 0x0000        ; line = 0..1
FFC0:01AA  BC 00 00          mov   sp, 0x0000        ; char_idx = 0..23 (SP used as reg!)
FFC0:01AD  B9 00 00          mov   cx, 0x0000        ; glyph_col = 0..9
FFC0:01B0  B8 93 F0          mov   ax, 0xF093        ; Banner string segment
FFC0:01B3  8E D8             mov   ds, ax
FFC0:01B5  BE 32 00          mov   si, 0x0032        ; "                        " / " Diagnostics in Progress"
FFC0:01B8  8B C5             mov   ax, bp
FFC0:01BA  BB 19 00          mov   bx, 0x0019        ; 25 bytes per line
FFC0:01BD  F7 EB             imul  bx
FFC0:01BF  03 C4             add   ax, sp
FFC0:01C1  8B D8             mov   bx, ax
FFC0:01C3  8A 10             mov   dl, [bx+si]       ; DL = ASCII char
FFC0:01C5  2A F6             sub   dh, dh
FFC0:01C7  8E C2             mov   es, dx            ; Stash char code in ES (no RAM!)
FFC0:01C9  B8 AF EA          mov   ax, 0xEAAF        ; Font segment
FFC0:01CC  8E D8             mov   ds, ax
FFC0:01CE  BE 40 0E          mov   si, 0x0E40        ; Font table base (0xEB930)
FFC0:01D1  8C C0             mov   ax, es
FFC0:01D3  BB 14 00          mov   bx, 0x0014        ; 20 bytes per glyph
FFC0:01D6  F7 EB             imul  bx
FFC0:01D8  03 C1             add   ax, cx
FFC0:01DA  03 C1             add   ax, cx            ; + 2 * glyph_col
FFC0:01DC  8B D8             mov   bx, ax
FFC0:01DE  8B 38             mov   di, [bx+si]       ; DI = 16-bit glyph slice
FFC0:01E0  B8 00 60          mov   ax, 0x6000        ; Bit Plane 1
FFC0:01E3  8E D8             mov   ds, ax
FFC0:01E5  BE B8 2E          mov   si, 0x2EB8        ; Screen Y/X base offset
FFC0:01E8  2B F5             sub   si, bp
FFC0:01EA  2B F5             sub   si, bp            ; - 2 * line
FFC0:01EC  B8 0A 00          mov   ax, 0x000A        ; 10 columns per char
FFC0:01EF  F7 EC             imul  sp
FFC0:01F1  03 C1             add   ax, cx
FFC0:01F3  BB 60 00          mov   bx, 0x0060        ; 96-byte column stride
FFC0:01F6  F7 EB             imul  bx
FFC0:01F8  8B D8             mov   bx, ax
FFC0:01FA  89 38             mov   [bx+si], di       ; Write 16 vertical pixels to Bit Plane 1
FFC0:01FC  41                inc   cx
FFC0:01FD  83 F9 0A          cmp   cx, 0x000A
FFC0:0200  7C C7             jl    0x01C9
FFC0:0202  44                inc   sp
FFC0:0203  83 FC 18          cmp   sp, 0x0018        ; 24 chars
FFC0:0206  7C A5             jl    0x01AD
FFC0:0208  45                inc   bp
FFC0:0209  83 FD 02          cmp   bp, 0x0002        ; 2 lines
FFC0:020C  7C 9C             jl    0x01AA

; --- Kernel POST Test 1: SRAM Data Lines (Walking-1 at 0000:0000) ------------
FFC0:020E  BA 00 01          mov   dx, 0x0100        ; Diagnostic status latch
FFC0:0211  B8 FF 02          mov   ax, 0x02FF        ; Test code 0xFF (RAM Data Lines)
FFC0:0214  EF                out   dx, ax
FFC0:0215  B8 00 00          mov   ax, 0x0000
FFC0:0218  8E D8             mov   ds, ax            ; DS = 0x0000 (SRAM)
FFC0:021A  8B F0             mov   si, ax            ; SI = 0x0000
FFC0:021C  BB 00 80          mov   bx, 0x8000        ; Walking-1 bit pattern
FFC0:021F  B9 11 00          mov   cx, 0x0011        ; 17 iterations (0x8000..0x0001, 0x0000)
FFC0:0222  89 1C             mov   [si], bx
FFC0:0224  8B 04             mov   ax, [si]
FFC0:0226  3B C3             cmp   ax, bx
FFC0:0228  75 07             jne   0x0231            ; Jump to RAM Data Line failure handler
FFC0:022A  D1 EB             shr   bx, 1
FFC0:022C  E2 F4             loop  0x0222
FFC0:022E  EB 74             jmp   0x02A4            ; Passed -> Test 2 (RAM Address/Data)
FFC0:0230  90                nop

; --- Failure Handler 1: "Dsy Kernel Failure / RAM Data Line" -----------------
; Draws F093:0000 (2 lines) to Bit Plane 1, sets latch = 0x01FF, then jumps to
; scope-loop at FFC0:0396.
FFC0:0231  8E D6             mov   ss, si            ; Save failing offset in SS
; ... (same RAMless font-draw loop as 0x01A7..0x020C, using SI=0x0000 @ F093:0000) ...
FFC0:029A  BA 00 01          mov   dx, 0x0100
FFC0:029D  B8 FF 01          mov   ax, 0x01FF        ; Latch: FAIL (0x01) + test 0xFF
FFC0:02A0  EF                out   dx, ax
FFC0:02A1  E9 F2 00          jmp   0x0396            ; Enter infinite scope-probe loop

; --- Kernel POST Test 2: Low 2 KiB SRAM March Test (0000:0000..0000:07FF) ----
; Patterns: fill 0xAAAA, then verify/replace: 0xCCCC -> 0xF0F0 -> 0x5555 -> 0xAAAA -> 0x0000.
FFC0:02A4  B8 FE 02          mov   ax, 0x02FE        ; Test code 0xFE (RAM Address/Data)
FFC0:02A7  EF                out   dx, ax
FFC0:02A8  B8 00 00          mov   ax, 0x0000
FFC0:02AB  8E C0             mov   es, ax
FFC0:02AD  B9 00 08          mov   cx, 0x0800        ; 2048 words (4 KiB) initial fill
FFC0:02B0  BF 00 00          mov   di, 0x0000
FFC0:02B3  FC                cld
FFC0:02B4  B8 AA AA          mov   ax, 0xAAAA
FFC0:02B7  F3 AB             rep   stosw
; Pass 1: verify 0xAAAA, write 0xCCCC (0x0000..0x0800)
FFC0:02B9  B9 CC CC          mov   cx, 0xCCCC
FFC0:02BC  BF 00 00          mov   di, 0x0000
FFC0:02BF  AF                scasw
FFC0:02C0  75 61             jne   0x0323            ; Fail -> RAM Data Bit handler
FFC0:02C2  26 89 4D FE       mov   es:[di-2], cx
FFC0:02C6  81 FF 00 08       cmp   di, 0x0800
FFC0:02CA  7E F3             jle   0x02BF
; Pass 2: verify 0xCCCC, write 0xF0F0
FFC0:02CC  8B C1             mov   ax, cx
FFC0:02CE  B9 F0 F0          mov   cx, 0xF0F0
FFC0:02D1  BF 00 00          mov   di, 0x0000
FFC0:02D4  AF                scasw
FFC0:02D5  75 4C             jne   0x0323
FFC0:02D7  26 89 4D FE       mov   es:[di-2], cx
FFC0:02DB  81 FF 00 08       cmp   di, 0x0800
FFC0:02DF  7E F3             jle   0x02D4
; Pass 3: verify 0xF0F0, write 0x5555
FFC0:02E1  8B C1             mov   ax, cx
FFC0:02E3  B9 55 55          mov   cx, 0x5555
FFC0:02E6  BF 00 00          mov   di, 0x0000
FFC0:02E9  AF                scasw
FFC0:02EA  75 37             jne   0x0323
FFC0:02EC  26 89 4D FE       mov   es:[di-2], cx
FFC0:02F0  81 FF 00 08       cmp   di, 0x0800
FFC0:02F4  7E F3             jle   0x02E9
; Pass 4: verify 0x5555, write 0xAAAA
FFC0:02F6  8B C1             mov   ax, cx
FFC0:02F8  B9 AA AA          mov   cx, 0xAAAA
FFC0:02FB  BF 00 00          mov   di, 0x0000
FFC0:02FE  AF                scasw
FFC0:02FF  75 22             jne   0x0323
FFC0:0301  26 89 4D FE       mov   es:[di-2], cx
FFC0:0305  81 FF 00 08       cmp   di, 0x0800
FFC0:0309  7E F3             jle   0x02FE
; Pass 5: verify 0xAAAA, zero RAM (0x0000)
FFC0:030B  8B C1             mov   ax, cx
FFC0:030D  B9 00 00          mov   cx, 0x0000
FFC0:0310  BF 00 00          mov   di, 0x0000
FFC0:0313  AF                scasw
FFC0:0314  75 0D             jne   0x0323
FFC0:0316  26 89 4D FE       mov   es:[di-2], cx
FFC0:031A  81 FF 00 08       cmp   di, 0x0800
FFC0:031E  7E F3             jle   0x0313
FFC0:0320  E9 94 00          jmp   0x03B7            ; All SRAM kernel tests passed!

; --- Failure Handler 2: "Dsy Kernel Failure / RAM Data Bit" ------------------
FFC0:0323  83 EF 02          sub   di, 2             ; Back up to failing word offset
FFC0:0326  8E D7             mov   ss, di            ; Stash failing address in SS
; ... (draws F093:0064 "Dsy Kernel Failure / RAM Data Bit" to Bit Plane 1) ...
FFC0:038F  BA 00 01          mov   dx, 0x0100
FFC0:0392  B8 FE 01          mov   ax, 0x01FE        ; Latch: FAIL (0x01) + test 0xFE
FFC0:0395  EF                out   dx, ax

; --- Infinite Hardware Scope-Probe Loop on Kernel RAM Failure ----------------
; Toggles bit 15 of port 0x0100 (trigger sync pulse) and walks a 1 through the
; failing SRAM word so a technician can probe data lines with an oscilloscope.
FFC0:0396  8C D6             mov   si, ss            ; Recover failing word offset
FFC0:0398  BB 00 00          mov   bx, 0x0000
FFC0:039B  8E C3             mov   es, bx            ; ES = 0x0000 (SRAM)
FFC0:039D  0D 00 80          or    ax, 0x8000        ; Assert trigger pulse on port 0x0100
FFC0:03A0  EF                out   dx, ax
FFC0:03A1  BB 00 80          mov   bx, 0x8000
FFC0:03A4  B9 11 00          mov   cx, 0x0011
FFC0:03A7  26 89 1C          mov   es:[si], bx       ; Write walking-1 to failing address
FFC0:03AA  26 8B 3C          mov   di, es:[si]       ; Read back for logic analyzer
FFC0:03AD  D1 EB             shr   bx, 1
FFC0:03AF  E2 F6             loop  0x03A7
FFC0:03B1  25 FF 7F          and   ax, 0x7FFF        ; Deassert trigger pulse
FFC0:03B4  EF                out   dx, ax
FFC0:03B5  EB E6             jmp   0x039D            ; Repeat forever

; --- Kernel SRAM Passed -> Enter C POST Runner (F12C:0000) -------------------
FFC0:03B7  B8 C0 00          mov   ax, 0x00C0        ; Initial stack segment = 0x00C0
FFC0:03BA  8E D0             mov   ss, ax
FFC0:03BC  BC 70 03          mov   sp, 0x0370        ; Stack top = 0x00F70
FFC0:03BF  8B EC             mov   bp, sp
FFC0:03C1  FB                sti                     ; Enable interrupts
FFC0:03C2  9A 00 00 2C F1    call far 0xF12C:0x0000  ; Run 9-step C Kernel POST -> F3A3:000A
