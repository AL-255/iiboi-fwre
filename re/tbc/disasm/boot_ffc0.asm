; =============================================================================
; Tektronix 11801 Time Base Controller (TBC) — Hardware Reset, Warm Entry,
; Early Pre-RAM POST, Stackless ROM/SRAM Tests (E42E), and Upper ROM ISR Thunks
; CPU: Intel 80186 (16-bit Real Mode, 256 KiB ROM at 0xC0000..0xFFFFF)
; =============================================================================

; --- Reset Vector at FFFF:0000 (phys 0xFFFF0..0xFFFF4) ---
FFFF:0000  ea0000c0ff       ljmp    0xffc0:0  ; CPU reset entry -> FFC0:0000

; --- Warm Re-Entry Vector at FFFE:0000 (phys 0xFFFE0..0xFFFE4) ---
FFFE:0000  ea0000faff       ljmp    0xfffa:0  ; Warm re-entry from Operational FW -> FFFA:0000

; --- Warm Re-Entry Stub at FFFA:0000 (phys 0xFFFA0..0xFFFBA) ---
FFFA:0000  fa               cli  ; Disable interrupts and pop caller return frame + (peer_id, mode)
FFFA:0001  58               pop     ax
FFFA:0002  58               pop     ax
FFFA:0003  59               pop     cx
FFFA:0004  5b               pop     bx
FFFA:0005  b81000           mov     ax, 0x10  ; Switch DS=0x0010, SS=0x037F, SP=0x0800 (Upper ROM C runtime)
FFFA:0008  8ed8             mov     ds, ax
FFFA:000A  b87f03           mov     ax, 0x37f
FFFA:000D  8ed0             mov     ss, ax
FFFA:000F  bc0008           mov     sp, 0x800
FFFA:0012  8bec             mov     bp, sp
FFFA:0014  53               push    bx
FFFA:0015  51               push    cx
FFFA:0016  9a0400e5ee       lcall   0xeee5, 4  ; Call diag_main(mode, peer_id) for Extended Diag (1) or Exerciser (2)

; --- Boot & Early POST at FFC0:0000..FFC0:0213 (phys 0xFFC00..0xFFE13) ---
FFC0:0000  b90001           mov     cx, 0x100  ; Hardware Reset Entry (delay loop cx=0x100)
FFC0:0003  e2fe             loop    3
FFC0:0005  b83cc0           mov     ax, 0xc03c  ; UMCS (0xFFA0) = 0xC03C: 256 KiB ROM 0xC0000..0xFFFFF, 0 WS, ignore READY
FFC0:0008  baa0ff           mov     dx, 0xffa0
FFC0:000B  ef               out     dx, ax
FFC0:000C  b8fc1f           mov     ax, 0x1ffc  ; LMCS (0xFFA2) = 0x1FFC: 128 KiB SRAM 0x00000..0x1FFFF, 0 WS, ignore READY
FFC0:000F  baa2ff           mov     dx, 0xffa2
FFC0:0012  ef               out     dx, ax
FFC0:0013  b8f984           mov     ax, 0x84f9  ; MPCS (0xFFA8) = 0x84F9: MCS=32 KiB (4x8K), PCS in Memory space, PCS5/6 active
FFC0:0016  baa8ff           mov     dx, 0xffa8
FFC0:0019  ef               out     dx, ax
FFC0:001A  b8f839           mov     ax, 0x39f8  ; MMCS (0xFFA6) = 0x39F8: MCS0..3 base 0x38000..0x3FFFF, 0 WS, external READY
FFC0:001D  baa6ff           mov     dx, 0xffa6
FFC0:0020  ef               out     dx, ax
FFC0:0021  b83e30           mov     ax, 0x303e  ; PACS (0xFFA4) = 0x303E: PCS0..6 base 0x30000..0x3037F, 2 WS, ignore READY
FFC0:0024  baa4ff           mov     dx, 0xffa4
FFC0:0027  ef               out     dx, ax
FFC0:0028  b80030           mov     ax, 0x3000  ; DS = 0x3000 (PCS0), SI = 0x001A (Diag LEDs)
FFC0:002B  8ed8             mov     ds, ax
FFC0:002D  be1a00           mov     si, 0x1a
FFC0:0030  bdddff           mov     bp, 0xffdd  ; Display POST code 0x22 (~0xFFDD): CPU register walking pattern test
FFC0:0033  892c             mov     word ptr [si], bp
FFC0:0035  b8a55a           mov     ax, 0x5aa5  ; CPU register test: 0x5AA5 across DS->BX->SS->CX->ES->DX->DI->BP->SP->SI
FFC0:0038  8ed8             mov     ds, ax
FFC0:003A  8cdb             mov     bx, ds
FFC0:003C  8ed3             mov     ss, bx
FFC0:003E  8cd1             mov     cx, ss
FFC0:0040  8ec1             mov     es, cx
FFC0:0042  8cc2             mov     dx, es
FFC0:0044  8bfa             mov     di, dx
FFC0:0046  8bef             mov     bp, di
FFC0:0048  8be5             mov     sp, bp
FFC0:004A  8bf4             mov     si, sp
FFC0:004C  3bc6             cmp     ax, si
FFC0:004E  7545             jne     0x95
FFC0:0050  b85aa5           mov     ax, 0xa55a  ; CPU register test: 0xA55A across all registers
FFC0:0053  8ed8             mov     ds, ax
FFC0:0055  8cdb             mov     bx, ds
FFC0:0057  8ed3             mov     ss, bx
FFC0:0059  8cd1             mov     cx, ss
FFC0:005B  8ec1             mov     es, cx
FFC0:005D  8cc2             mov     dx, es
FFC0:005F  8bfa             mov     di, dx
FFC0:0061  8bef             mov     bp, di
FFC0:0063  8be5             mov     sp, bp
FFC0:0065  8bf4             mov     si, sp
FFC0:0067  3bc6             cmp     ax, si
FFC0:0069  752a             jne     0x95
FFC0:006B  33c0             xor     ax, ax  ; CPU flags (SF/ZF/PF/CF/DF) verification
FFC0:006D  9e               sahf
FFC0:006E  7225             jb      0x95
FFC0:0070  7a23             jp      0x95
FFC0:0072  7421             je      0x95
FFC0:0074  781f             js      0x95
FFC0:0076  f7d0             not     ax
FFC0:0078  9e               sahf
FFC0:0079  731a             jae     0x95
FFC0:007B  7b18             jnp     0x95
FFC0:007D  7516             jne     0x95
FFC0:007F  7914             jns     0x95
FFC0:0081  fc               cld
FFC0:0082  33f6             xor     si, si
FFC0:0084  8ede             mov     ds, si
FFC0:0086  ad               lodsw   ax, word ptr [si]
FFC0:0087  83fe02           cmp     si, 2
FFC0:008A  7509             jne     0x95
FFC0:008C  fd               std
FFC0:008D  ad               lodsw   ax, word ptr [si]
FFC0:008E  83fe00           cmp     si, 0
FFC0:0091  7502             jne     0x95
FFC0:0093  eb0e             jmp     0xa3
FFC0:0095  b80030           mov     ax, 0x3000
FFC0:0098  8ed8             mov     ds, ax
FFC0:009A  be1a00           mov     si, 0x1a
FFC0:009D  bdbdff           mov     bp, 0xffbd
FFC0:00A0  892c             mov     word ptr [si], bp
FFC0:00A2  f4               hlt
FFC0:00A3  b80030           mov     ax, 0x3000
FFC0:00A6  8ed8             mov     ds, ax
FFC0:00A8  be1a00           mov     si, 0x1a
FFC0:00AB  baa2ff           mov     dx, 0xffa2
FFC0:00AE  ed               in      ax, dx
FFC0:00AF  3dfc1f           cmp     ax, 0x1ffc
FFC0:00B2  7532             jne     0xe6
FFC0:00B4  baa8ff           mov     dx, 0xffa8
FFC0:00B7  ed               in      ax, dx
FFC0:00B8  3df984           cmp     ax, 0x84f9
FFC0:00BB  7529             jne     0xe6
FFC0:00BD  baa6ff           mov     dx, 0xffa6
FFC0:00C0  ed               in      ax, dx
FFC0:00C1  3df839           cmp     ax, 0x39f8
FFC0:00C4  7520             jne     0xe6
FFC0:00C6  baa4ff           mov     dx, 0xffa4
FFC0:00C9  ed               in      ax, dx
FFC0:00CA  3d3e30           cmp     ax, 0x303e
FFC0:00CD  7517             jne     0xe6
FFC0:00CF  baa0ff           mov     dx, 0xffa0  ; Verify UMCS readback == 0xC03C
FFC0:00D2  ed               in      ax, dx
FFC0:00D3  3d3cc0           cmp     ax, 0xc03c
FFC0:00D6  750e             jne     0xe6
FFC0:00D8  b87f33           mov     ax, 0x337f  ; RELREG (0xFFFE) = 0x337F: Relocate 80186 PCB to Memory Space 0x37F00..0x37FFF
FFC0:00DB  bafeff           mov     dx, 0xfffe
FFC0:00DE  ef               out     dx, ax
FFC0:00DF  bdf3ff           mov     bp, 0xfff3
FFC0:00E2  892c             mov     word ptr [si], bp
FFC0:00E4  eb06             jmp     0xec
FFC0:00E6  bdb3ff           mov     bp, 0xffb3
FFC0:00E9  892c             mov     word ptr [si], bp
FFC0:00EB  f4               hlt
FFC0:00EC  bddbff           mov     bp, 0xffdb
FFC0:00EF  892c             mov     word ptr [si], bp
FFC0:00F1  bdbbff           mov     bp, 0xffbb
FFC0:00F4  b9feff           mov     cx, 0xfffe
FFC0:00F7  b800e0           mov     ax, 0xe000
FFC0:00FA  8ec0             mov     es, ax
FFC0:00FC  33c0             xor     ax, ax
FFC0:00FE  050400           add     ax, 4
FFC0:0101  8bf8             mov     di, ax
FFC0:0103  8cc8             mov     ax, cs  ; Stackless call trick: SS=CS, SP=0x021C (ROM return addr FFC0:012F)
FFC0:0105  8ed0             mov     ss, ax
FFC0:0107  bc1c02           mov     sp, 0x21c
FFC0:010A  268a4504         mov     al, byte ptr es:[di + 4]  ; Verify Upper ROM Even byte lane (U400) header complement & tag 0xF8
FFC0:010E  26024506         add     al, byte ptr es:[di + 6]
FFC0:0112  fec0             inc     al
FFC0:0114  7403             je      0x119
FFC0:0116  e98200           jmp     0x19b
FFC0:0119  8cc0             mov     ax, es
FFC0:011B  05ff1f           add     ax, 0x1fff
FFC0:011E  80e4f0           and     ah, 0xf0
FFC0:0121  80c408           add     ah, 8
FFC0:0124  263a6508         cmp     ah, byte ptr es:[di + 8]
FFC0:0128  7571             jne     0x19b
FFC0:012A  ea1f012ee4       ljmp    0xe42e:0x11f  ; Fletcher-16 checksum on U400 (returns via retf to FFC0:012F)
FFC0:012F  bb00e0           mov     bx, 0xe000
FFC0:0132  8ec3             mov     es, bx
FFC0:0134  33db             xor     bx, bx
FFC0:0136  263a27           cmp     ah, byte ptr es:[bx]  ; Compare computed Fletcher-16 against header bytes E000:0000 & E000:0002
FFC0:0139  7560             jne     0x19b
FFC0:013B  263a4702         cmp     al, byte ptr es:[bx + 2]
FFC0:013F  755a             jne     0x19b
FFC0:0141  bdfbff           mov     bp, 0xfffb
FFC0:0144  892c             mov     word ptr [si], bp
FFC0:0146  bdd9ff           mov     bp, 0xffd9
FFC0:0149  892c             mov     word ptr [si], bp
FFC0:014B  bdb9ff           mov     bp, 0xffb9  ; ROM Checksum Test — Upper ROM Odd byte lane (U410, tag 0xF9)
FFC0:014E  b9feff           mov     cx, 0xfffe
FFC0:0151  b800e0           mov     ax, 0xe000
FFC0:0154  8ec0             mov     es, ax
FFC0:0156  33c0             xor     ax, ax
FFC0:0158  050500           add     ax, 5
FFC0:015B  8bf8             mov     di, ax
FFC0:015D  8cc8             mov     ax, cs
FFC0:015F  8ed0             mov     ss, ax
FFC0:0161  bc2002           mov     sp, 0x220
FFC0:0164  268a4504         mov     al, byte ptr es:[di + 4]
FFC0:0168  26024506         add     al, byte ptr es:[di + 6]
FFC0:016C  fec0             inc     al
FFC0:016E  752b             jne     0x19b
FFC0:0170  8cc0             mov     ax, es
FFC0:0172  05ff1f           add     ax, 0x1fff
FFC0:0175  80e4f0           and     ah, 0xf0
FFC0:0178  80c408           add     ah, 8
FFC0:017B  fec4             inc     ah
FFC0:017D  263a6508         cmp     ah, byte ptr es:[di + 8]
FFC0:0181  7518             jne     0x19b
FFC0:0183  ea1f012ee4       ljmp    0xe42e:0x11f  ; Fletcher-16 checksum on U410 (returns via retf to FFC0:0188)
FFC0:0188  bb00e0           mov     bx, 0xe000
FFC0:018B  8ec3             mov     es, bx
FFC0:018D  33db             xor     bx, bx
FFC0:018F  43               inc     bx
FFC0:0190  263a27           cmp     ah, byte ptr es:[bx]
FFC0:0193  7506             jne     0x19b
FFC0:0195  263a4702         cmp     al, byte ptr es:[bx + 2]
FFC0:0199  7403             je      0x19e
FFC0:019B  892c             mov     word ptr [si], bp  ; POST fatal halt: latch failure code in BP to 3000:001A and HLT
FFC0:019D  f4               hlt
FFC0:019E  bdf9ff           mov     bp, 0xfff9
FFC0:01A1  892c             mov     word ptr [si], bp
FFC0:01A3  bdd7ff           mov     bp, 0xffd7
FFC0:01A6  892c             mov     word ptr [si], bp
FFC0:01A8  8cc8             mov     ax, cs  ; Static RAM Test 1 (data/address bus test E42E:014C -> FFC0:01B4)
FFC0:01AA  8ed0             mov     ss, ax
FFC0:01AC  bc1402           mov     sp, 0x214
FFC0:01AF  ea4c012ee4       ljmp    0xe42e:0x14c
FFC0:01B4  0bc0             or      ax, ax
FFC0:01B6  740d             je      0x1c5
FFC0:01B8  bdb7ff           mov     bp, 0xffb7
FFC0:01BB  892c             mov     word ptr [si], bp
FFC0:01BD  268915           mov     word ptr es:[di], dx
FFC0:01C0  268b05           mov     ax, word ptr es:[di]
FFC0:01C3  ebf8             jmp     0x1bd
FFC0:01C5  bdf7ff           mov     bp, 0xfff7
FFC0:01C8  892c             mov     word ptr [si], bp
FFC0:01CA  bdd5ff           mov     bp, 0xffd5
FFC0:01CD  892c             mov     word ptr [si], bp
FFC0:01CF  8cc8             mov     ax, cs  ; Static RAM Test 2 (march test E42E:01C4 -> FFC0:01EA)
FFC0:01D1  8ed0             mov     ss, ax
FFC0:01D3  bc1802           mov     sp, 0x218
FFC0:01D6  bb0008           mov     bx, 0x800
FFC0:01D9  b104             mov     cl, 4
FFC0:01DB  d3fb             sar     bx, cl
FFC0:01DD  81c37f03         add     bx, 0x37f
FFC0:01E1  33ff             xor     di, di
FFC0:01E3  8ec7             mov     es, di
FFC0:01E5  eac4012ee4       ljmp    0xe42e:0x1c4
FFC0:01EA  0bc0             or      ax, ax
FFC0:01EC  7407             je      0x1f5
FFC0:01EE  bdb5ff           mov     bp, 0xffb5
FFC0:01F1  892c             mov     word ptr [si], bp
FFC0:01F3  ebc8             jmp     0x1bd
FFC0:01F5  bdff00           mov     bp, 0xff  ; Early hardware POST passed: clear LEDs (0x00FF -> 3000:001A)
FFC0:01F8  892c             mov     word ptr [si], bp
FFC0:01FA  b81000           mov     ax, 0x10  ; Setup C runtime: DS=0x0010, SS=0x037F, SP=0x0800
FFC0:01FD  8ed8             mov     ds, ax
FFC0:01FF  b87f03           mov     ax, 0x37f
FFC0:0202  8ed0             mov     ss, ax
FFC0:0204  bc0008           mov     sp, 0x800
FFC0:0207  8bec             mov     bp, sp
FFC0:0209  6a00             push    0
FFC0:020B  6a00             push    0
FFC0:020D  9a0400e5ee       lcall   0xeee5, 4  ; lcall EEE5:0004 (diag_main(mode=0, peer_id=0))
FFC0:0212  fa               cli
FFC0:0213  f4               hlt

; --- ROM Return-Address Table for Stackless Calls (FFC0:0214..FFC0:0223) ---
FFC0:0214  b401c0ff         dd      0xFFC0:0x01B4  ; ret_ram_test1 -> FFC0:01B4
FFC0:0218  ea01c0ff         dd      0xFFC0:0x01EA  ; ret_ram_test2 -> FFC0:01EA
FFC0:021C  2f01c0ff         dd      0xFFC0:0x012F  ; ret_rom_even  -> FFC0:012F
FFC0:0220  8801c0ff         dd      0xFFC0:0x0188  ; ret_rom_odd   -> FFC0:0188

; --- Pre-RAM ASM Helpers & Stackless ROM/SRAM Tests (E42E:0000..E42E:025E) ---
; --- E42E:0000 — Early ROM/Memory diagnostic helpers ---
E42E:0000  deea             fsubp   st(2)
E42E:0002  7405             je      9
E42E:0004  26c7073100       mov     word ptr es:[bx], 0x31
E42E:0009  c9               leave
E42E:000A  ca0400           retf    4
E42E:000D  cc               int3
E42E:000E  c8000000         enter   0, 0
E42E:0012  51               push    cx
E42E:0013  9a4c012ee4       lcall   0xe42e, 0x14c
E42E:0018  8cc3             mov     bx, es
E42E:001A  8bf7             mov     si, di
E42E:001C  c47e0a           les     di, ptr [bp + 0xa]
E42E:001F  268905           mov     word ptr es:[di], ax
E42E:0022  26895502         mov     word ptr es:[di + 2], dx
E42E:0026  c47e06           les     di, ptr [bp + 6]
E42E:0029  268935           mov     word ptr es:[di], si
E42E:002C  26895d02         mov     word ptr es:[di + 2], bx
E42E:0030  59               pop     cx
E42E:0031  c9               leave
E42E:0032  ca0400           retf    4
E42E:0035  c8000000         enter   0, 0
E42E:0039  fc               cld
E42E:003A  51               push    cx
E42E:003B  1e               push    ds
E42E:003C  56               push    si
E42E:003D  bb0008           mov     bx, 0x800
E42E:0040  b104             mov     cl, 4
E42E:0042  d3eb             shr     bx, cl
E42E:0044  81c37f03         add     bx, 0x37f
E42E:0048  53               push    bx
E42E:0049  b80010           mov     ax, 0x1000
E42E:004C  8ec0             mov     es, ax
E42E:004E  33ff             xor     di, di
E42E:0050  9ac4012ee4       lcall   0xe42e, 0x1c4
E42E:0055  0bc0             or      ax, ax
E42E:0057  7579             jne     0xd2
E42E:0059  8bcb             mov     cx, bx
E42E:005B  d1e1             shl     cx, 1
E42E:005D  d1e1             shl     cx, 1
E42E:005F  d1e1             shl     cx, 1
E42E:0061  b80010           mov     ax, 0x1000
E42E:0064  8ec0             mov     es, ax
E42E:0066  33ff             xor     di, di
E42E:0068  33f6             xor     si, si
E42E:006A  8ede             mov     ds, si
E42E:006C  f3a5             rep movswword ptr es:[di], word ptr [si]
E42E:006E  8cd0             mov     ax, ss
E42E:0070  050010           add     ax, 0x1000
E42E:0073  8ed0             mov     ss, ax
E42E:0075  bb0010           mov     bx, 0x1000
E42E:0078  33ff             xor     di, di
E42E:007A  8ec7             mov     es, di
E42E:007C  9ac4012ee4       lcall   0xe42e, 0x1c4
E42E:0081  8bcb             mov     cx, bx
E42E:0083  d1e1             shl     cx, 1
E42E:0085  d1e1             shl     cx, 1
E42E:0087  d1e1             shl     cx, 1
E42E:0089  be0010           mov     si, 0x1000
E42E:008C  8ede             mov     ds, si
E42E:008E  33f6             xor     si, si
E42E:0090  33ff             xor     di, di
E42E:0092  8ec7             mov     es, di
E42E:0094  f3a5             rep movswword ptr es:[di], word ptr [si]
E42E:0096  8cd1             mov     cx, ss
E42E:0098  81e90010         sub     cx, 0x1000
E42E:009C  8ed1             mov     ss, cx
E42E:009E  0bc0             or      ax, ax
E42E:00A0  7530             jne     0xd2
E42E:00A2  bf0010           mov     di, 0x1000
E42E:00A5  8ec7             mov     es, di
E42E:00A7  33ff             xor     di, di
E42E:00A9  9ac4012ee4       lcall   0xe42e, 0x1c4
E42E:00AE  5b               pop     bx
E42E:00AF  0bc0             or      ax, ax
E42E:00B1  751f             jne     0xd2
E42E:00B3  57               push    di
E42E:00B4  06               push    es
E42E:00B5  b90010           mov     cx, 0x1000
E42E:00B8  2bcb             sub     cx, bx
E42E:00BA  8edb             mov     ds, bx
E42E:00BC  33f6             xor     si, si
E42E:00BE  8cdf             mov     di, ds
E42E:00C0  81c70010         add     di, 0x1000
E42E:00C4  8ec7             mov     es, di
E42E:00C6  33ff             xor     di, di
E42E:00C8  d1e1             shl     cx, 1
E42E:00CA  d1e1             shl     cx, 1
E42E:00CC  d1e1             shl     cx, 1
E42E:00CE  f3a5             rep movswword ptr es:[di], word ptr [si]
E42E:00D0  07               pop     es
E42E:00D1  5f               pop     di
E42E:00D2  8cc3             mov     bx, es
E42E:00D4  8bf7             mov     si, di
E42E:00D6  c47e0a           les     di, ptr [bp + 0xa]
E42E:00D9  268905           mov     word ptr es:[di], ax
E42E:00DC  26895502         mov     word ptr es:[di + 2], dx
E42E:00E0  c47e06           les     di, ptr [bp + 6]
E42E:00E3  268935           mov     word ptr es:[di], si
E42E:00E6  26895d02         mov     word ptr es:[di + 2], bx
E42E:00EA  5e               pop     si
E42E:00EB  1f               pop     ds
E42E:00EC  59               pop     cx
E42E:00ED  c9               leave
E42E:00EE  ca0400           retf    4
E42E:00F1  c8000000         enter   0, 0
E42E:00F5  51               push    cx
E42E:00F6  1e               push    ds
E42E:00F7  56               push    si
E42E:00F8  c47e06           les     di, ptr [bp + 6]
E42E:00FB  8b5e0a           mov     bx, word ptr [bp + 0xa]
E42E:00FE  9ac4012ee4       lcall   0xe42e, 0x1c4
E42E:0103  5e               pop     si
E42E:0104  1f               pop     ds
E42E:0105  59               pop     cx
E42E:0106  c9               leave
E42E:0107  ca0400           retf    4
E42E:010A  c8000000         enter   0, 0
E42E:010E  51               push    cx
E42E:010F  c47e06           les     di, ptr [bp + 6]
E42E:0112  8b4e0a           mov     cx, word ptr [bp + 0xa]
E42E:0115  9a1f012ee4       lcall   0xe42e, 0x11f
E42E:011A  59               pop     cx
E42E:011B  c9               leave
E42E:011C  ca0200           retf    2
; --- E42E:011F — rom_fletcher16_lane (stackless) ---
E42E:011F  b80000           mov     ax, 0  ; Fletcher-16 byte-lane ROM checksum (ES:DI start, CX count, stride 2)
E42E:0122  8bd9             mov     bx, cx
E42E:0124  baffff           mov     dx, 0xffff
E42E:0127  2bd7             sub     dx, di
E42E:0129  83c202           add     dx, 2
E42E:012C  d1da             rcr     dx, 1
E42E:012E  8bca             mov     cx, dx
E42E:0130  260205           add     al, byte ptr es:[di]
E42E:0133  1400             adc     al, 0
E42E:0135  02e0             add     ah, al
E42E:0137  80d400           adc     ah, 0
E42E:013A  83c702           add     di, 2
E42E:013D  e2f1             loop    0x130
E42E:013F  8cc1             mov     cx, es
E42E:0141  81c10010         add     cx, 0x1000
E42E:0145  8ec1             mov     es, cx
E42E:0147  2bda             sub     bx, dx
E42E:0149  75d9             jne     0x124
E42E:014B  cb               retf
; --- E42E:014C — sram_test_bus (stackless) ---
E42E:014C  b80000           mov     ax, 0  ; Stackless Static RAM data/address bus test
E42E:014F  8ec0             mov     es, ax
E42E:0151  b90200           mov     cx, 2
E42E:0154  bf0000           mov     di, 0
E42E:0157  26c705ffff       mov     word ptr es:[di], 0xffff
E42E:015C  8cc0             mov     ax, es
E42E:015E  050010           add     ax, 0x1000
E42E:0161  8ec0             mov     es, ax
E42E:0163  e2f2             loop    0x157
E42E:0165  b80000           mov     ax, 0
E42E:0168  8ec0             mov     es, ax
E42E:016A  bf0000           mov     di, 0
E42E:016D  bb0200           mov     bx, 2
E42E:0170  baffff           mov     dx, 0xffff
E42E:0173  268b05           mov     ax, word ptr es:[di]
E42E:0176  33c2             xor     ax, dx
E42E:0178  7549             jne     0x1c3
E42E:017A  ba0080           mov     dx, 0x8000
E42E:017D  b91000           mov     cx, 0x10
E42E:0180  268915           mov     word ptr es:[di], dx
E42E:0183  268b05           mov     ax, word ptr es:[di]
E42E:0186  33c2             xor     ax, dx
E42E:0188  7539             jne     0x1c3
E42E:018A  d1ea             shr     dx, 1
E42E:018C  e2f2             loop    0x180
E42E:018E  26c7050000       mov     word ptr es:[di], 0
E42E:0193  8cc0             mov     ax, es
E42E:0195  050010           add     ax, 0x1000
E42E:0198  8ec0             mov     es, ax
E42E:019A  4b               dec     bx
E42E:019B  75d3             jne     0x170
E42E:019D  b80000           mov     ax, 0
E42E:01A0  8ec0             mov     es, ax
E42E:01A2  bf0000           mov     di, 0
E42E:01A5  8bd7             mov     dx, di
E42E:01A7  b90200           mov     cx, 2
E42E:01AA  268b05           mov     ax, word ptr es:[di]
E42E:01AD  33c2             xor     ax, dx
E42E:01AF  7512             jne     0x1c3
E42E:01B1  8cc3             mov     bx, es
E42E:01B3  81c30010         add     bx, 0x1000
E42E:01B7  8ec3             mov     es, bx
E42E:01B9  e2ef             loop    0x1aa
E42E:01BB  8cc3             mov     bx, es
E42E:01BD  81eb0010         sub     bx, 0x1000
E42E:01C1  8ec3             mov     es, bx
E42E:01C3  cb               retf
; --- E42E:01C4 — sram_test_march (stackless) ---
E42E:01C4  8bcb             mov     cx, bx  ; Stackless Static RAM march test
E42E:01C6  d1e1             shl     cx, 1
E42E:01C8  d1e1             shl     cx, 1
E42E:01CA  d1e1             shl     cx, 1
E42E:01CC  fc               cld
E42E:01CD  b8aaaa           mov     ax, 0xaaaa
E42E:01D0  f3ab             rep stoswword ptr es:[di], ax
E42E:01D2  4f               dec     di
E42E:01D3  4f               dec     di
E42E:01D4  8bcb             mov     cx, bx
E42E:01D6  d1e1             shl     cx, 1
E42E:01D8  d1e1             shl     cx, 1
E42E:01DA  d1e1             shl     cx, 1
E42E:01DC  baaaaa           mov     dx, 0xaaaa
E42E:01DF  268b05           mov     ax, word ptr es:[di]
E42E:01E2  33c2             xor     ax, dx
E42E:01E4  7578             jne     0x25e
E42E:01E6  26c705cccc       mov     word ptr es:[di], 0xcccc
E42E:01EB  4f               dec     di
E42E:01EC  4f               dec     di
E42E:01ED  e2f0             loop    0x1df
E42E:01EF  47               inc     di
E42E:01F0  47               inc     di
E42E:01F1  8bcb             mov     cx, bx
E42E:01F3  d1e1             shl     cx, 1
E42E:01F5  d1e1             shl     cx, 1
E42E:01F7  d1e1             shl     cx, 1
E42E:01F9  bacccc           mov     dx, 0xcccc
E42E:01FC  268b05           mov     ax, word ptr es:[di]
E42E:01FF  33c2             xor     ax, dx
E42E:0201  755b             jne     0x25e
E42E:0203  26c705f0f0       mov     word ptr es:[di], 0xf0f0
E42E:0208  47               inc     di
E42E:0209  47               inc     di
E42E:020A  e2f0             loop    0x1fc
E42E:020C  4f               dec     di
E42E:020D  4f               dec     di
E42E:020E  8bcb             mov     cx, bx
E42E:0210  d1e1             shl     cx, 1
E42E:0212  d1e1             shl     cx, 1
E42E:0214  d1e1             shl     cx, 1
E42E:0216  baf0f0           mov     dx, 0xf0f0
E42E:0219  268b05           mov     ax, word ptr es:[di]
E42E:021C  33c2             xor     ax, dx
E42E:021E  753e             jne     0x25e
E42E:0220  26c7055555       mov     word ptr es:[di], 0x5555
E42E:0225  4f               dec     di
E42E:0226  4f               dec     di
E42E:0227  e2f0             loop    0x219
E42E:0229  47               inc     di
E42E:022A  47               inc     di
E42E:022B  8bcb             mov     cx, bx
E42E:022D  d1e1             shl     cx, 1
E42E:022F  d1e1             shl     cx, 1
E42E:0231  d1e1             shl     cx, 1
E42E:0233  ba5555           mov     dx, 0x5555
E42E:0236  268b05           mov     ax, word ptr es:[di]
E42E:0239  33c2             xor     ax, dx
E42E:023B  7521             jne     0x25e
E42E:023D  26c705aaaa       mov     word ptr es:[di], 0xaaaa
E42E:0242  47               inc     di
E42E:0243  47               inc     di
E42E:0244  e2f0             loop    0x236
E42E:0246  4f               dec     di
E42E:0247  4f               dec     di
E42E:0248  8bcb             mov     cx, bx
E42E:024A  d1e1             shl     cx, 1
E42E:024C  d1e1             shl     cx, 1
E42E:024E  d1e1             shl     cx, 1
E42E:0250  baaaaa           mov     dx, 0xaaaa
E42E:0253  268b05           mov     ax, word ptr es:[di]
E42E:0256  33c2             xor     ax, dx
E42E:0258  7504             jne     0x25e
E42E:025A  4f               dec     di
E42E:025B  4f               dec     di
E42E:025C  e2f5             loop    0x253
E42E:025E  cb               retf

; --- Upper ROM Hardware Interrupt Trampolines (F06B:0000..F06B:00AB) ---
F06B:0000  00cc             add     ah, cl
F06B:0002  fa               cli  ; cli_upper: disable interrupts
F06B:0003  cb               retf
F06B:0004  fb               sti  ; sti_upper: enable interrupts
F06B:0005  cb               retf
F06B:0006  60               pushaw  ; ISR trampoline 0 -> E733:08AC
F06B:0007  06               push    es
F06B:0008  1e               push    ds
F06B:0009  b81000           mov     ax, 0x10
F06B:000C  8ed8             mov     ds, ax
F06B:000E  9aac0833e7       lcall   0xe733, 0x8ac
F06B:0013  1f               pop     ds
F06B:0014  07               pop     es
F06B:0015  61               popaw
F06B:0016  cf               iret
F06B:0017  60               pushaw  ; ISR trampoline 1 -> E733:08F0
F06B:0018  06               push    es
F06B:0019  1e               push    ds
F06B:001A  b81000           mov     ax, 0x10
F06B:001D  8ed8             mov     ds, ax
F06B:001F  9af00833e7       lcall   0xe733, 0x8f0
F06B:0024  1f               pop     ds
F06B:0025  07               pop     es
F06B:0026  61               popaw
F06B:0027  cf               iret
F06B:0028  60               pushaw  ; ISR trampoline 2 -> E733:091D
F06B:0029  06               push    es
F06B:002A  1e               push    ds
F06B:002B  b81000           mov     ax, 0x10
F06B:002E  8ed8             mov     ds, ax
F06B:0030  9a340933e7       lcall   0xe733, 0x934
F06B:0035  1f               pop     ds
F06B:0036  07               pop     es
F06B:0037  61               popaw
F06B:0038  cf               iret
F06B:0039  60               pushaw  ; ISR trampoline 3 -> E733:094A
F06B:003A  06               push    es
F06B:003B  1e               push    ds
F06B:003C  b81000           mov     ax, 0x10
F06B:003F  8ed8             mov     ds, ax
F06B:0041  9a3d08a1e1       lcall   0xe1a1, 0x83d
F06B:0046  1f               pop     ds
F06B:0047  07               pop     es
F06B:0048  61               popaw
F06B:0049  cf               iret
F06B:004A  60               pushaw  ; ISR trampoline 4 -> E733:0977
F06B:004B  06               push    es
F06B:004C  1e               push    ds
F06B:004D  b81000           mov     ax, 0x10
F06B:0050  8ed8             mov     ds, ax
F06B:0052  9a780933e7       lcall   0xe733, 0x978
F06B:0057  1f               pop     ds
F06B:0058  07               pop     es
F06B:0059  61               popaw
F06B:005A  cf               iret
F06B:005B  60               pushaw  ; ISR trampoline 5 -> E733:09A4
F06B:005C  06               push    es
F06B:005D  1e               push    ds
F06B:005E  b81000           mov     ax, 0x10
F06B:0061  8ed8             mov     ds, ax
F06B:0063  9a290209e6       lcall   0xe609, 0x229
F06B:0068  1f               pop     ds
F06B:0069  07               pop     es
F06B:006A  61               popaw
F06B:006B  cf               iret
F06B:006C  60               pushaw  ; ISR trampoline 6 -> E733:09D1
F06B:006D  06               push    es
F06B:006E  1e               push    ds
F06B:006F  b81000           mov     ax, 0x10
F06B:0072  8ed8             mov     ds, ax
F06B:0074  9a4e0709e6       lcall   0xe609, 0x74e
F06B:0079  1f               pop     ds
F06B:007A  07               pop     es
F06B:007B  61               popaw
F06B:007C  cf               iret
F06B:007D  60               pushaw  ; ISR trampoline 7 -> E733:09FE
F06B:007E  06               push    es
F06B:007F  1e               push    ds
F06B:0080  b81000           mov     ax, 0x10
F06B:0083  8ed8             mov     ds, ax
F06B:0085  9a8d0c09e6       lcall   0xe609, 0xc8d
F06B:008A  1f               pop     ds
F06B:008B  07               pop     es
F06B:008C  61               popaw
F06B:008D  cf               iret
F06B:008E  b80030           mov     ax, 0x3000  ; ISR trampoline 8 -> E733:0A2B
F06B:0091  8ec0             mov     es, ax
F06B:0093  bf1a00           mov     di, 0x1a
F06B:0096  b8adff           mov     ax, 0xffad
F06B:0099  f4               hlt
F06B:009A  60               pushaw
F06B:009B  06               push    es
F06B:009C  1e               push    ds
F06B:009D  b81000           mov     ax, 0x10
F06B:00A0  8ed8             mov     ds, ax
F06B:00A2  9ad10182eb       lcall   0xeb82, 0x1d1
F06B:00A7  1f               pop     ds
F06B:00A8  07               pop     es
F06B:00A9  61               popaw
F06B:00AA  cf               iret
F06B:00AB  cc               int3
