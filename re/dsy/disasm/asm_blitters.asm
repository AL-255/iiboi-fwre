; =============================================================================
; Tektronix 11801 Display Subsystem (DSY) — 80186 Assembly Blitters & Rasterizers
; =============================================================================
; Byte-verified 16-bit Intel 80186 disassembly of low-level graphics & trace
; blitter segments CS=0xE715 (from :000E), 0xE78D, 0xE7BC, 0xE7C8, 0xE806, 0xE80F.
; (CS=0xE715:0000..000D outb() is in disasm/crt0_and_isrs.asm.)
; =============================================================================

; =============================================================================
; 1. Fast Vector / Line / Trace-Span Blitter (CS=0xE715:000E..077F)
; =============================================================================
; --- asm_blit_vector (E715:000E) — Bresenham/vector blitter across Bit Planes ---
E715:000E  C8 08 00 00        enter 0x8,0x0
E715:0012  57                 push di
E715:0013  56                 push si
E715:0014  EB 01              jmp short 0x17
E715:0016  90                 nop
E715:0017  C5 7E 06           lds di,[bp+0x6]
E715:001A  C4 76 0A           les si,[bp+0xa]
E715:001D  B9 60 00           mov cx,0x60
E715:0020  26 8B 04           mov ax,[es:si]
E715:0023  26 0B 44 02        or ax,[es:si+0x2]
E715:0027  A9 00 10           test ax,0x1000
E715:002A  75 4A              jnz 0x76
E715:002C  26 8B 04           mov ax,[es:si]
E715:002F  25 FF 03           and ax,0x3ff
E715:0032  F7 E1              mul cx
E715:0034  03 F8              add di,ax
E715:0036  26 8B 44 02        mov ax,[es:si+0x2]
E715:003A  8B C8              mov cx,ax
E715:003C  25 F8 03           and ax,0x3f8
E715:003F  C1 E8 03           shr ax,byte 0x3
E715:0042  03 F8              add di,ax
E715:0044  81 E1 07 00        and cx,0x7
E715:0048  B2 01              mov dl,0x1
E715:004A  D2 E2              shl dl,cl
E715:004C  C7 46 FC 20 00     mov word [bp-0x4],0x20
E715:0051  8B 5E 0E           mov bx,[bp+0xe]
E715:0054  85 DB              test bx,bx
E715:0056  75 0A              jnz 0x62
E715:0058  C7 46 FC 00 00     mov word [bp-0x4],0x0
E715:005D  F6 D2              not dl
E715:005F  EB 3C              jmp short 0x9d
E715:0061  90                 nop
E715:0062  81 FB FF FF        cmp bx,0xffff
E715:0066  75 35              jnz 0x9d
E715:0068  C7 46 FC 10 00     mov word [bp-0x4],0x10
E715:006D  EB 2E              jmp short 0x9d
E715:006F  90                 nop
E715:0070  83 C6 04           add si,byte +0x4
E715:0073  FF 4E 10           dec word [bp+0x10]
E715:0076  83 C6 04           add si,byte +0x4
E715:0079  FF 4E 10           dec word [bp+0x10]
E715:007C  7E 11              jng 0x8f
E715:007E  26 8B 04           mov ax,[es:si]
E715:0081  26 0B 44 02        or ax,[es:si+0x2]
E715:0085  A9 00 10           test ax,0x1000
E715:0088  75 EC              jnz 0x76
E715:008A  89 76 0A           mov [bp+0xa],si
E715:008D  EB 88              jmp short 0x17
E715:008F  5E                 pop si
E715:0090  5F                 pop di
E715:0091  C9                 leave
E715:0092  CB                 retf
E715:0093  F6 D2              not dl
E715:0095  89 46 0E           mov [bp+0xe],ax
E715:0098  FF 4E 10           dec word [bp+0x10]
E715:009B  74 F2              jz 0x8f
E715:009D  8B 46 FC           mov ax,[bp-0x4]
E715:00A0  8B D8              mov bx,ax
E715:00A2  26 8B 44 04        mov ax,[es:si+0x4]
E715:00A6  26 0B 44 06        or ax,[es:si+0x6]
E715:00AA  A9 00 10           test ax,0x1000
E715:00AD  75 C1              jnz 0x70
E715:00AF  26 8B 44 06        mov ax,[es:si+0x6]
E715:00B3  8B C8              mov cx,ax
E715:00B5  26 8B 44 04        mov ax,[es:si+0x4]
E715:00B9  26 2B 04           sub ax,[es:si]
E715:00BC  7D 06              jnl 0xc4
E715:00BE  F7 D8              neg ax
E715:00C0  81 CB 04 00        or bx,0x4
E715:00C4  26 2B 4C 02        sub cx,[es:si+0x2]
E715:00C8  7D 06              jnl 0xd0
E715:00CA  F7 D9              neg cx
E715:00CC  81 CB 08 00        or bx,0x8
E715:00D0  83 C6 04           add si,byte +0x4
E715:00D3  81 C3 DF 05        add bx,0x5df
E715:00D7  3B C1              cmp ax,cx
E715:00D9  7C 21              jl 0xfc
E715:00DB  2E 8B 1F           mov bx,[cs:bx]
E715:00DE  89 5E FE           mov [bp-0x2],bx
E715:00E1  8B D9              mov bx,cx
E715:00E3  2B D8              sub bx,ax
E715:00E5  D1 E3              shl bx,1
E715:00E7  89 5E F8           mov [bp-0x8],bx
E715:00EA  91                 xchg ax,cx
E715:00EB  D1 E0              shl ax,1
E715:00ED  8B D8              mov bx,ax
E715:00EF  2B D9              sub bx,cx
E715:00F1  83 7E 10 01        cmp word [bp+0x10],byte +0x1
E715:00F5  74 24              jz 0x11b
E715:00F7  E3 9F              jcxz 0x98
E715:00F9  FF 66 FE           jmp [bp-0x2]
E715:00FC  2E 8B 5F 02        mov bx,[cs:bx+0x2]
E715:0100  89 5E FE           mov [bp-0x2],bx
E715:0103  8B D8              mov bx,ax
E715:0105  2B D9              sub bx,cx
E715:0107  D1 E3              shl bx,1
E715:0109  89 5E F8           mov [bp-0x8],bx
E715:010C  D1 E0              shl ax,1
E715:010E  8B D8              mov bx,ax
E715:0110  2B D9              sub bx,cx
E715:0112  83 7E 10 01        cmp word [bp+0x10],byte +0x1
E715:0116  74 03              jz 0x11b
E715:0118  FF 66 FE           jmp [bp-0x2]
E715:011B  41                 inc cx
E715:011C  FF 66 FE           jmp [bp-0x2]
E715:011F  85 DB              test bx,bx
E715:0121  7D 0C              jnl 0x12f
E715:0123  20 15              and [di],dl
E715:0125  83 C7 60           add di,byte +0x60
E715:0128  03 D8              add bx,ax
E715:012A  E2 F5              loop 0x121
E715:012C  E9 69 FF           jmp 0x98
E715:012F  20 15              and [di],dl
E715:0131  D0 C2              rol dl,1
E715:0133  81 DF 9F FF        sbb di,0xff9f
E715:0137  03 5E F8           add bx,[bp-0x8]
E715:013A  E2 E5              loop 0x121
E715:013C  E9 59 FF           jmp 0x98
E715:013F  85 DB              test bx,bx
E715:0141  7D 0C              jnl 0x14f
E715:0143  20 15              and [di],dl
E715:0145  83 C7 60           add di,byte +0x60
E715:0148  03 D8              add bx,ax
E715:014A  E2 F5              loop 0x141
E715:014C  E9 49 FF           jmp 0x98
E715:014F  20 15              and [di],dl
E715:0151  D0 CA              ror dl,1
E715:0153  83 D7 5F           adc di,byte +0x5f
E715:0156  03 5E F8           add bx,[bp-0x8]
E715:0159  E2 E6              loop 0x141
E715:015B  E9 3A FF           jmp 0x98
E715:015E  85 DB              test bx,bx
E715:0160  7D 0F              jnl 0x171
E715:0162  20 15              and [di],dl
E715:0164  D0 C2              rol dl,1
E715:0166  81 DF FF FF        sbb di,0xffff
E715:016A  03 D8              add bx,ax
E715:016C  E2 F2              loop 0x160
E715:016E  E9 27 FF           jmp 0x98
E715:0171  20 15              and [di],dl
E715:0173  D0 C2              rol dl,1
E715:0175  81 DF 9F FF        sbb di,0xff9f
E715:0179  03 5E F8           add bx,[bp-0x8]
E715:017C  E2 E2              loop 0x160
E715:017E  E9 17 FF           jmp 0x98
E715:0181  85 DB              test bx,bx
E715:0183  7D 0F              jnl 0x194
E715:0185  20 15              and [di],dl
E715:0187  D0 CA              ror dl,1
E715:0189  81 D7 FF FF        adc di,0xffff
E715:018D  03 D8              add bx,ax
E715:018F  E2 F2              loop 0x183
E715:0191  E9 04 FF           jmp 0x98
E715:0194  20 15              and [di],dl
E715:0196  D0 CA              ror dl,1
E715:0198  83 D7 5F           adc di,byte +0x5f
E715:019B  03 5E F8           add bx,[bp-0x8]
E715:019E  E2 E3              loop 0x183
E715:01A0  E9 F5 FE           jmp 0x98
E715:01A3  85 DB              test bx,bx
E715:01A5  7D 0C              jnl 0x1b3
E715:01A7  20 15              and [di],dl
E715:01A9  83 EF 60           sub di,byte +0x60
E715:01AC  03 D8              add bx,ax
E715:01AE  E2 F5              loop 0x1a5
E715:01B0  E9 E5 FE           jmp 0x98
E715:01B3  20 15              and [di],dl
E715:01B5  D0 C2              rol dl,1
E715:01B7  83 DF 5F           sbb di,byte +0x5f
E715:01BA  03 5E F8           add bx,[bp-0x8]
E715:01BD  E2 E6              loop 0x1a5
E715:01BF  E9 D6 FE           jmp 0x98
E715:01C2  85 DB              test bx,bx
E715:01C4  7D 0C              jnl 0x1d2
E715:01C6  20 15              and [di],dl
E715:01C8  83 EF 60           sub di,byte +0x60
E715:01CB  03 D8              add bx,ax
E715:01CD  E2 F5              loop 0x1c4
E715:01CF  E9 C6 FE           jmp 0x98
E715:01D2  20 15              and [di],dl
E715:01D4  D0 CA              ror dl,1
E715:01D6  81 D7 9F FF        adc di,0xff9f
E715:01DA  03 5E F8           add bx,[bp-0x8]
E715:01DD  E2 E5              loop 0x1c4
E715:01DF  E9 B6 FE           jmp 0x98
E715:01E2  85 DB              test bx,bx
E715:01E4  7D 0F              jnl 0x1f5
E715:01E6  20 15              and [di],dl
E715:01E8  D0 C2              rol dl,1
E715:01EA  81 DF FF FF        sbb di,0xffff
E715:01EE  03 D8              add bx,ax
E715:01F0  E2 F2              loop 0x1e4
E715:01F2  E9 A3 FE           jmp 0x98
E715:01F5  20 15              and [di],dl
E715:01F7  D0 C2              rol dl,1
E715:01F9  83 DF 5F           sbb di,byte +0x5f
E715:01FC  03 5E F8           add bx,[bp-0x8]
E715:01FF  E2 E3              loop 0x1e4
E715:0201  E9 94 FE           jmp 0x98
E715:0204  85 DB              test bx,bx
E715:0206  7D 0F              jnl 0x217
E715:0208  20 15              and [di],dl
E715:020A  D0 CA              ror dl,1
E715:020C  81 D7 FF FF        adc di,0xffff
E715:0210  03 D8              add bx,ax
E715:0212  E2 F2              loop 0x206
E715:0214  E9 81 FE           jmp 0x98
E715:0217  20 15              and [di],dl
E715:0219  D0 CA              ror dl,1
E715:021B  81 D7 9F FF        adc di,0xff9f
E715:021F  03 5E F8           add bx,[bp-0x8]
E715:0222  E2 E2              loop 0x206
E715:0224  E9 71 FE           jmp 0x98
E715:0227  85 DB              test bx,bx
E715:0229  7D 0C              jnl 0x237
E715:022B  08 15              or [di],dl
E715:022D  83 EF 60           sub di,byte +0x60
E715:0230  03 D8              add bx,ax
E715:0232  E2 F5              loop 0x229
E715:0234  E9 61 FE           jmp 0x98
E715:0237  08 15              or [di],dl
E715:0239  D0 C2              rol dl,1
E715:023B  81 D7 A0 FF        adc di,0xffa0
E715:023F  03 5E F8           add bx,[bp-0x8]
E715:0242  E2 E5              loop 0x229
E715:0244  E9 51 FE           jmp 0x98
E715:0247  85 DB              test bx,bx
E715:0249  7D 0C              jnl 0x257
E715:024B  08 15              or [di],dl
E715:024D  83 EF 60           sub di,byte +0x60
E715:0250  03 D8              add bx,ax
E715:0252  E2 F5              loop 0x249
E715:0254  E9 41 FE           jmp 0x98
E715:0257  08 15              or [di],dl
E715:0259  D0 CA              ror dl,1
E715:025B  83 DF 60           sbb di,byte +0x60
E715:025E  03 5E F8           add bx,[bp-0x8]
E715:0261  E2 E6              loop 0x249
E715:0263  E9 32 FE           jmp 0x98
E715:0266  85 DB              test bx,bx
E715:0268  7D 0E              jnl 0x278
E715:026A  08 15              or [di],dl
E715:026C  D0 C2              rol dl,1
E715:026E  83 D7 00           adc di,byte +0x0
E715:0271  03 D8              add bx,ax
E715:0273  E2 F3              loop 0x268
E715:0275  E9 20 FE           jmp 0x98
E715:0278  08 15              or [di],dl
E715:027A  D0 C2              rol dl,1
E715:027C  81 D7 A0 FF        adc di,0xffa0
E715:0280  03 5E F8           add bx,[bp-0x8]
E715:0283  E2 E3              loop 0x268
E715:0285  E9 10 FE           jmp 0x98
E715:0288  85 DB              test bx,bx
E715:028A  7D 0E              jnl 0x29a
E715:028C  08 15              or [di],dl
E715:028E  D0 CA              ror dl,1
E715:0290  83 DF 00           sbb di,byte +0x0
E715:0293  03 D8              add bx,ax
E715:0295  E2 F3              loop 0x28a
E715:0297  E9 FE FD           jmp 0x98
E715:029A  08 15              or [di],dl
E715:029C  D0 CA              ror dl,1
E715:029E  83 DF 60           sbb di,byte +0x60
E715:02A1  03 5E F8           add bx,[bp-0x8]
E715:02A4  E2 E4              loop 0x28a
E715:02A6  E9 EF FD           jmp 0x98
E715:02A9  85 DB              test bx,bx
E715:02AB  7D 0C              jnl 0x2b9
E715:02AD  08 15              or [di],dl
E715:02AF  83 C7 60           add di,byte +0x60
E715:02B2  03 D8              add bx,ax
E715:02B4  E2 F5              loop 0x2ab
E715:02B6  E9 DF FD           jmp 0x98
E715:02B9  08 15              or [di],dl
E715:02BB  D0 C2              rol dl,1
E715:02BD  83 D7 60           adc di,byte +0x60
E715:02C0  03 5E F8           add bx,[bp-0x8]
E715:02C3  E2 E6              loop 0x2ab
E715:02C5  E9 D0 FD           jmp 0x98
E715:02C8  85 DB              test bx,bx
E715:02CA  7D 0C              jnl 0x2d8
E715:02CC  08 15              or [di],dl
E715:02CE  83 C7 60           add di,byte +0x60
E715:02D1  03 D8              add bx,ax
E715:02D3  E2 F5              loop 0x2ca
E715:02D5  E9 C0 FD           jmp 0x98
E715:02D8  08 15              or [di],dl
E715:02DA  D0 CA              ror dl,1
E715:02DC  81 DF A0 FF        sbb di,0xffa0
E715:02E0  03 5E F8           add bx,[bp-0x8]
E715:02E3  E2 E5              loop 0x2ca
E715:02E5  E9 B0 FD           jmp 0x98
E715:02E8  85 DB              test bx,bx
E715:02EA  7D 0E              jnl 0x2fa
E715:02EC  08 15              or [di],dl
E715:02EE  D0 C2              rol dl,1
E715:02F0  83 D7 00           adc di,byte +0x0
E715:02F3  03 D8              add bx,ax
E715:02F5  E2 F3              loop 0x2ea
E715:02F7  E9 9E FD           jmp 0x98
E715:02FA  08 15              or [di],dl
E715:02FC  D0 C2              rol dl,1
E715:02FE  83 D7 60           adc di,byte +0x60
E715:0301  03 5E F8           add bx,[bp-0x8]
E715:0304  E2 E4              loop 0x2ea
E715:0306  E9 8F FD           jmp 0x98
E715:0309  85 DB              test bx,bx
E715:030B  7D 0E              jnl 0x31b
E715:030D  08 15              or [di],dl
E715:030F  D0 CA              ror dl,1
E715:0311  83 DF 00           sbb di,byte +0x0
E715:0314  03 D8              add bx,ax
E715:0316  E2 F3              loop 0x30b
E715:0318  E9 7D FD           jmp 0x98
E715:031B  08 15              or [di],dl
E715:031D  D0 CA              ror dl,1
E715:031F  81 DF A0 FF        sbb di,0xffa0
E715:0323  03 5E F8           add bx,[bp-0x8]
E715:0326  E2 E3              loop 0x30b
E715:0328  E9 6D FD           jmp 0x98
E715:032B  89 46 FA           mov [bp-0x6],ax
E715:032E  8B 46 0E           mov ax,[bp+0xe]
E715:0331  D1 C0              rol ax,1
E715:0333  73 22              jnc 0x357
E715:0335  08 15              or [di],dl
E715:0337  85 DB              test bx,bx
E715:0339  7D 0B              jnl 0x346
E715:033B  83 C7 60           add di,byte +0x60
E715:033E  03 5E FA           add bx,[bp-0x6]
E715:0341  E2 EE              loop 0x331
E715:0343  E9 4F FD           jmp 0x95
E715:0346  D0 C2              rol dl,1
E715:0348  83 D7 60           adc di,byte +0x60
E715:034B  03 5E F8           add bx,[bp-0x8]
E715:034E  E2 E1              loop 0x331
E715:0350  E9 42 FD           jmp 0x95
E715:0353  F6 D2              not dl
E715:0355  EB DE              jmp short 0x335
E715:0357  F6 D2              not dl
E715:0359  EB 05              jmp short 0x360
E715:035B  90                 nop
E715:035C  D1 C0              rol ax,1
E715:035E  72 F3              jc 0x353
E715:0360  20 15              and [di],dl
E715:0362  85 DB              test bx,bx
E715:0364  7D 0B              jnl 0x371
E715:0366  83 C7 60           add di,byte +0x60
E715:0369  03 5E FA           add bx,[bp-0x6]
E715:036C  E2 EE              loop 0x35c
E715:036E  E9 22 FD           jmp 0x93
E715:0371  D0 C2              rol dl,1
E715:0373  81 DF 9F FF        sbb di,0xff9f
E715:0377  03 5E F8           add bx,[bp-0x8]
E715:037A  E2 E0              loop 0x35c
E715:037C  E9 14 FD           jmp 0x93
E715:037F  89 46 FA           mov [bp-0x6],ax
E715:0382  8B 46 0E           mov ax,[bp+0xe]
E715:0385  D1 C0              rol ax,1
E715:0387  73 24              jnc 0x3ad
E715:0389  08 15              or [di],dl
E715:038B  85 DB              test bx,bx
E715:038D  7D 0D              jnl 0x39c
E715:038F  D0 C2              rol dl,1
E715:0391  83 D7 00           adc di,byte +0x0
E715:0394  03 5E FA           add bx,[bp-0x6]
E715:0397  E2 EC              loop 0x385
E715:0399  E9 F9 FC           jmp 0x95
E715:039C  D0 C2              rol dl,1
E715:039E  83 D7 60           adc di,byte +0x60
E715:03A1  03 5E F8           add bx,[bp-0x8]
E715:03A4  E2 DF              loop 0x385
E715:03A6  E9 EC FC           jmp 0x95
E715:03A9  F6 D2              not dl
E715:03AB  EB DC              jmp short 0x389
E715:03AD  F6 D2              not dl
E715:03AF  EB 05              jmp short 0x3b6
E715:03B1  90                 nop
E715:03B2  D1 C0              rol ax,1
E715:03B4  72 F3              jc 0x3a9
E715:03B6  20 15              and [di],dl
E715:03B8  85 DB              test bx,bx
E715:03BA  7D 0E              jnl 0x3ca
E715:03BC  D0 C2              rol dl,1
E715:03BE  81 DF FF FF        sbb di,0xffff
E715:03C2  03 5E FA           add bx,[bp-0x6]
E715:03C5  E2 EB              loop 0x3b2
E715:03C7  E9 C9 FC           jmp 0x93
E715:03CA  D0 C2              rol dl,1
E715:03CC  81 DF 9F FF        sbb di,0xff9f
E715:03D0  03 5E F8           add bx,[bp-0x8]
E715:03D3  E2 DD              loop 0x3b2
E715:03D5  E9 BB FC           jmp 0x93
E715:03D8  89 46 FA           mov [bp-0x6],ax
E715:03DB  8B 46 0E           mov ax,[bp+0xe]
E715:03DE  D1 C0              rol ax,1
E715:03E0  73 23              jnc 0x405
E715:03E2  08 15              or [di],dl
E715:03E4  85 DB              test bx,bx
E715:03E6  7D 0B              jnl 0x3f3
E715:03E8  83 EF 60           sub di,byte +0x60
E715:03EB  03 5E FA           add bx,[bp-0x6]
E715:03EE  E2 EE              loop 0x3de
E715:03F0  E9 A2 FC           jmp 0x95
E715:03F3  D0 C2              rol dl,1
E715:03F5  81 D7 A0 FF        adc di,0xffa0
E715:03F9  03 5E F8           add bx,[bp-0x8]
E715:03FC  E2 E0              loop 0x3de
E715:03FE  E9 94 FC           jmp 0x95
E715:0401  F6 D2              not dl
E715:0403  EB DD              jmp short 0x3e2
E715:0405  F6 D2              not dl
E715:0407  EB 05              jmp short 0x40e
E715:0409  90                 nop
E715:040A  D1 C0              rol ax,1
E715:040C  72 F3              jc 0x401
E715:040E  20 15              and [di],dl
E715:0410  85 DB              test bx,bx
E715:0412  7D 0B              jnl 0x41f
E715:0414  83 EF 60           sub di,byte +0x60
E715:0417  03 5E FA           add bx,[bp-0x6]
E715:041A  E2 EE              loop 0x40a
E715:041C  E9 74 FC           jmp 0x93
E715:041F  D0 C2              rol dl,1
E715:0421  83 DF 5F           sbb di,byte +0x5f
E715:0424  03 5E F8           add bx,[bp-0x8]
E715:0427  E2 E1              loop 0x40a
E715:0429  E9 67 FC           jmp 0x93
E715:042C  89 46 FA           mov [bp-0x6],ax
E715:042F  8B 46 0E           mov ax,[bp+0xe]
E715:0432  D1 C0              rol ax,1
E715:0434  73 25              jnc 0x45b
E715:0436  08 15              or [di],dl
E715:0438  85 DB              test bx,bx
E715:043A  7D 0D              jnl 0x449
E715:043C  D0 C2              rol dl,1
E715:043E  83 D7 00           adc di,byte +0x0
E715:0441  03 5E FA           add bx,[bp-0x6]
E715:0444  E2 EC              loop 0x432
E715:0446  E9 4C FC           jmp 0x95
E715:0449  D0 C2              rol dl,1
E715:044B  81 D7 A0 FF        adc di,0xffa0
E715:044F  03 5E F8           add bx,[bp-0x8]
E715:0452  E2 DE              loop 0x432
E715:0454  E9 3E FC           jmp 0x95
E715:0457  F6 D2              not dl
E715:0459  EB DB              jmp short 0x436
E715:045B  F6 D2              not dl
E715:045D  EB 05              jmp short 0x464
E715:045F  90                 nop
E715:0460  D1 C0              rol ax,1
E715:0462  72 F3              jc 0x457
E715:0464  20 15              and [di],dl
E715:0466  85 DB              test bx,bx
E715:0468  7D 0E              jnl 0x478
E715:046A  D0 C2              rol dl,1
E715:046C  81 DF FF FF        sbb di,0xffff
E715:0470  03 5E FA           add bx,[bp-0x6]
E715:0473  E2 EB              loop 0x460
E715:0475  E9 1B FC           jmp 0x93
E715:0478  D0 C2              rol dl,1
E715:047A  83 DF 5F           sbb di,byte +0x5f
E715:047D  03 5E F8           add bx,[bp-0x8]
E715:0480  E2 DE              loop 0x460
E715:0482  E9 0E FC           jmp 0x93
E715:0485  89 46 FA           mov [bp-0x6],ax
E715:0488  8B 46 0E           mov ax,[bp+0xe]
E715:048B  D1 C0              rol ax,1
E715:048D  73 23              jnc 0x4b2
E715:048F  08 15              or [di],dl
E715:0491  85 DB              test bx,bx
E715:0493  7D 0B              jnl 0x4a0
E715:0495  83 C7 60           add di,byte +0x60
E715:0498  03 5E FA           add bx,[bp-0x6]
E715:049B  E2 EE              loop 0x48b
E715:049D  E9 F5 FB           jmp 0x95
E715:04A0  D0 CA              ror dl,1
E715:04A2  81 DF A0 FF        sbb di,0xffa0
E715:04A6  03 5E F8           add bx,[bp-0x8]
E715:04A9  E2 E0              loop 0x48b
E715:04AB  E9 E7 FB           jmp 0x95
E715:04AE  F6 D2              not dl
E715:04B0  EB DD              jmp short 0x48f
E715:04B2  F6 D2              not dl
E715:04B4  EB 05              jmp short 0x4bb
E715:04B6  90                 nop
E715:04B7  D1 C0              rol ax,1
E715:04B9  72 F3              jc 0x4ae
E715:04BB  20 15              and [di],dl
E715:04BD  85 DB              test bx,bx
E715:04BF  7D 0B              jnl 0x4cc
E715:04C1  83 C7 60           add di,byte +0x60
E715:04C4  03 5E FA           add bx,[bp-0x6]
E715:04C7  E2 EE              loop 0x4b7
E715:04C9  E9 C7 FB           jmp 0x93
E715:04CC  D0 CA              ror dl,1
E715:04CE  83 D7 5F           adc di,byte +0x5f
E715:04D1  03 5E F8           add bx,[bp-0x8]
E715:04D4  E2 E1              loop 0x4b7
E715:04D6  E9 BA FB           jmp 0x93
E715:04D9  89 46 FA           mov [bp-0x6],ax
E715:04DC  8B 46 0E           mov ax,[bp+0xe]
E715:04DF  D1 C0              rol ax,1
E715:04E1  73 25              jnc 0x508
E715:04E3  08 15              or [di],dl
E715:04E5  85 DB              test bx,bx
E715:04E7  7D 0D              jnl 0x4f6
E715:04E9  D0 CA              ror dl,1
E715:04EB  83 DF 00           sbb di,byte +0x0
E715:04EE  03 5E FA           add bx,[bp-0x6]
E715:04F1  E2 EC              loop 0x4df
E715:04F3  E9 9F FB           jmp 0x95
E715:04F6  D0 CA              ror dl,1
E715:04F8  81 DF A0 FF        sbb di,0xffa0
E715:04FC  03 5E F8           add bx,[bp-0x8]
E715:04FF  E2 DE              loop 0x4df
E715:0501  E9 91 FB           jmp 0x95
E715:0504  F6 D2              not dl
E715:0506  EB DB              jmp short 0x4e3
E715:0508  F6 D2              not dl
E715:050A  EB 05              jmp short 0x511
E715:050C  90                 nop
E715:050D  D1 C0              rol ax,1
E715:050F  72 F3              jc 0x504
E715:0511  20 15              and [di],dl
E715:0513  85 DB              test bx,bx
E715:0515  7D 0E              jnl 0x525
E715:0517  D0 CA              ror dl,1
E715:0519  81 D7 FF FF        adc di,0xffff
E715:051D  03 5E FA           add bx,[bp-0x6]
E715:0520  E2 EB              loop 0x50d
E715:0522  E9 6E FB           jmp 0x93
E715:0525  D0 CA              ror dl,1
E715:0527  83 D7 5F           adc di,byte +0x5f
E715:052A  03 5E F8           add bx,[bp-0x8]
E715:052D  E2 DE              loop 0x50d
E715:052F  E9 61 FB           jmp 0x93
E715:0532  89 46 FA           mov [bp-0x6],ax
E715:0535  8B 46 0E           mov ax,[bp+0xe]
E715:0538  D1 C0              rol ax,1
E715:053A  73 22              jnc 0x55e
E715:053C  08 15              or [di],dl
E715:053E  85 DB              test bx,bx
E715:0540  7D 0B              jnl 0x54d
E715:0542  83 EF 60           sub di,byte +0x60
E715:0545  03 5E FA           add bx,[bp-0x6]
E715:0548  E2 EE              loop 0x538
E715:054A  E9 48 FB           jmp 0x95
E715:054D  D0 CA              ror dl,1
E715:054F  83 DF 60           sbb di,byte +0x60
E715:0552  03 5E F8           add bx,[bp-0x8]
E715:0555  E2 E1              loop 0x538
E715:0557  E9 3B FB           jmp 0x95
E715:055A  F6 D2              not dl
E715:055C  EB DE              jmp short 0x53c
E715:055E  F6 D2              not dl
E715:0560  EB 05              jmp short 0x567
E715:0562  90                 nop
E715:0563  D1 C0              rol ax,1
E715:0565  72 F3              jc 0x55a
E715:0567  20 15              and [di],dl
E715:0569  85 DB              test bx,bx
E715:056B  7D 0B              jnl 0x578
E715:056D  83 EF 60           sub di,byte +0x60
E715:0570  03 5E FA           add bx,[bp-0x6]
E715:0573  E2 EE              loop 0x563
E715:0575  E9 1B FB           jmp 0x93
E715:0578  D0 CA              ror dl,1
E715:057A  81 D7 9F FF        adc di,0xff9f
E715:057E  03 5E F8           add bx,[bp-0x8]
E715:0581  E2 E0              loop 0x563
E715:0583  E9 0D FB           jmp 0x93
E715:0586  89 46 FA           mov [bp-0x6],ax
E715:0589  8B 46 0E           mov ax,[bp+0xe]
E715:058C  D1 C0              rol ax,1
E715:058E  73 24              jnc 0x5b4
E715:0590  08 15              or [di],dl
E715:0592  85 DB              test bx,bx
E715:0594  7D 0D              jnl 0x5a3
E715:0596  D0 CA              ror dl,1
E715:0598  83 DF 00           sbb di,byte +0x0
E715:059B  03 5E FA           add bx,[bp-0x6]
E715:059E  E2 EC              loop 0x58c
E715:05A0  E9 F2 FA           jmp 0x95
E715:05A3  D0 CA              ror dl,1
E715:05A5  83 DF 60           sbb di,byte +0x60
E715:05A8  03 5E F8           add bx,[bp-0x8]
E715:05AB  E2 DF              loop 0x58c
E715:05AD  E9 E5 FA           jmp 0x95
E715:05B0  F6 D2              not dl
E715:05B2  EB DC              jmp short 0x590
E715:05B4  F6 D2              not dl
E715:05B6  EB 05              jmp short 0x5bd
E715:05B8  90                 nop
E715:05B9  D1 C0              rol ax,1
E715:05BB  72 F3              jc 0x5b0
E715:05BD  20 15              and [di],dl
E715:05BF  85 DB              test bx,bx
E715:05C1  7D 0E              jnl 0x5d1
E715:05C3  D0 CA              ror dl,1
E715:05C5  81 D7 FF FF        adc di,0xffff
E715:05C9  03 5E FA           add bx,[bp-0x6]
E715:05CC  E2 EB              loop 0x5b9
E715:05CE  E9 C2 FA           jmp 0x93
E715:05D1  D0 CA              ror dl,1
E715:05D3  81 D7 9F FF        adc di,0xff9f
E715:05D7  03 5E F8           add bx,[bp-0x8]
E715:05DA  E2 DD              loop 0x5b9
E715:05DC  E9 B4 FA           jmp 0x93
E715:05DF  1F                 pop ds
E715:05E0  01 5E 01           add [bp+0x1],bx
E715:05E3  A3 01 E2           mov [0xe201],ax
E715:05E6  01 3F              add [bx],di
E715:05E8  01 81 01 C2        add [bx+di-0x3dff],ax
E715:05EC  01 04              add [si],ax
E715:05EE  02 A9 02 E8        add ch,[bx+di-0x17fe]
E715:05F2  02 27              add ah,[bx]
E715:05F4  02 66 02           add ah,[bp+0x2]
E715:05F7  C8 02 09 03        enter 0x902,0x3
E715:05FB  47                 inc di
E715:05FC  02 88 02 2B        add cl,[bx+si+0x2b02]
E715:0600  03 7F 03           add di,[bx+0x3]
E715:0603  D8 03              fadd dword [bp+di]
E715:0605  2C 04              sub al,0x4
E715:0607  85 04              test [si],ax
E715:0609  D9 04              fld dword [si]
E715:060B  32 05              xor al,[di]
E715:060D  86 05              xchg al,[di]
; --- asm_blit_hline  (E715:060F) — Horizontal line blitter ---
E715:060F  55                 push bp
E715:0610  8B EC              mov bp,sp
E715:0612  56                 push si
E715:0613  57                 push di
E715:0614  C5 76 06           lds si,[bp+0x6]
E715:0617  C4 7E 0A           les di,[bp+0xa]
E715:061A  B9 60 00           mov cx,0x60
E715:061D  26 8B 05           mov ax,[es:di]
E715:0620  F7 E1              mul cx
E715:0622  03 F0              add si,ax
E715:0624  26 8B 45 02        mov ax,[es:di+0x2]
E715:0628  8B C8              mov cx,ax
E715:062A  C1 E8 03           shr ax,byte 0x3
E715:062D  03 F0              add si,ax
E715:062F  81 E1 07 00        and cx,0x7
E715:0633  B0 01              mov al,0x1
E715:0635  D2 E0              shl al,cl
E715:0637  26 8B 4D 04        mov cx,[es:di+0x4]
E715:063B  26 2B 0D           sub cx,[es:di]
E715:063E  41                 inc cx
E715:063F  8B D9              mov bx,cx
E715:0641  81 E3 07 00        and bx,0x7
E715:0645  C1 E9 03           shr cx,byte 0x3
E715:0648  F7 46 0E FF FF     test word [bp+0xe],0xffff
E715:064D  75 35              jnz 0x684
E715:064F  F6 D0              not al
E715:0651  E3 23              jcxz 0x676
E715:0653  20 84 A0 02        and [si+0x2a0],al
E715:0657  20 84 40 02        and [si+0x240],al
E715:065B  20 84 E0 01        and [si+0x1e0],al
E715:065F  20 84 80 01        and [si+0x180],al
E715:0663  20 84 20 01        and [si+0x120],al
E715:0667  20 84 C0 00        and [si+0xc0],al
E715:066B  20 44 60           and [si+0x60],al
E715:066E  20 04              and [si],al
E715:0670  81 C6 00 03        add si,0x300
E715:0674  E2 DD              loop 0x653
E715:0676  8B CB              mov cx,bx
E715:0678  E3 3A              jcxz 0x6b4
E715:067A  20 04              and [si],al
E715:067C  83 C6 60           add si,byte +0x60
E715:067F  E2 F9              loop 0x67a
E715:0681  EB 31              jmp short 0x6b4
E715:0683  90                 nop
E715:0684  E3 23              jcxz 0x6a9
E715:0686  08 84 A0 02        or [si+0x2a0],al
E715:068A  08 84 40 02        or [si+0x240],al
E715:068E  08 84 E0 01        or [si+0x1e0],al
E715:0692  08 84 80 01        or [si+0x180],al
E715:0696  08 84 20 01        or [si+0x120],al
E715:069A  08 84 C0 00        or [si+0xc0],al
E715:069E  08 44 60           or [si+0x60],al
E715:06A1  08 04              or [si],al
E715:06A3  81 C6 00 03        add si,0x300
E715:06A7  E2 DD              loop 0x686
E715:06A9  8B CB              mov cx,bx
E715:06AB  E3 07              jcxz 0x6b4
E715:06AD  08 04              or [si],al
E715:06AF  83 C6 60           add si,byte +0x60
E715:06B2  E2 F9              loop 0x6ad
E715:06B4  5F                 pop di
E715:06B5  5E                 pop si
E715:06B6  8B E5              mov sp,bp
E715:06B8  5D                 pop bp
E715:06B9  CB                 retf
; --- asm_blit_vline  (E715:06BA) — Vertical span / Trace Plane column fill ---
E715:06BA  55                 push bp
E715:06BB  8B EC              mov bp,sp
E715:06BD  56                 push si
E715:06BE  57                 push di
E715:06BF  C5 7E 06           lds di,[bp+0x6]
E715:06C2  C4 76 0A           les si,[bp+0xa]
E715:06C5  B9 60 00           mov cx,0x60
E715:06C8  26 8B 04           mov ax,[es:si]
E715:06CB  F7 E1              mul cx
E715:06CD  03 F8              add di,ax
E715:06CF  26 8B 44 02        mov ax,[es:si+0x2]
E715:06D3  26 3B 44 06        cmp ax,[es:si+0x6]
E715:06D7  7C 04              jl 0x6dd
E715:06D9  26 8B 44 06        mov ax,[es:si+0x6]
E715:06DD  8B C8              mov cx,ax
E715:06DF  C1 E8 03           shr ax,byte 0x3
E715:06E2  03 F8              add di,ax
E715:06E4  81 E1 07 00        and cx,0x7
E715:06E8  B2 01              mov dl,0x1
E715:06EA  D2 E2              shl dl,cl
E715:06EC  26 8B 4C 06        mov cx,[es:si+0x6]
E715:06F0  26 2B 4C 02        sub cx,[es:si+0x2]
E715:06F4  7D 02              jnl 0x6f8
E715:06F6  F7 D9              neg cx
E715:06F8  41                 inc cx
E715:06F9  BB 60 00           mov bx,0x60
E715:06FC  8C D8              mov ax,ds
E715:06FE  8E C0              mov es,ax
E715:0700  F7 46 0E FF FF     test word [bp+0xe],0xffff
E715:0705  75 33              jnz 0x73a
E715:0707  F6 D2              not dl
E715:0709  B0 FF              mov al,0xff
E715:070B  22 C2              and al,dl
E715:070D  D0 C2              rol dl,1
E715:070F  73 07              jnc 0x718
E715:0711  E2 F8              loop 0x70b
E715:0713  20 05              and [di],al
E715:0715  EB 54              jmp short 0x76b
E715:0717  90                 nop
E715:0718  20 05              and [di],al
E715:071A  47                 inc di
E715:071B  49                 dec cx
E715:071C  E3 4D              jcxz 0x76b
E715:071E  F7 C1 F8 FF        test cx,0xfff8
E715:0722  74 E5              jz 0x709
E715:0724  8B D1              mov dx,cx
E715:0726  C1 E9 03           shr cx,byte 0x3
E715:0729  2A C0              sub al,al
E715:072B  FC                 cld
E715:072C  F3 AA              rep stosb
E715:072E  8B CA              mov cx,dx
E715:0730  81 E1 07 00        and cx,0x7
E715:0734  E3 35              jcxz 0x76b
E715:0736  B2 FE              mov dl,0xfe
E715:0738  EB CF              jmp short 0x709
E715:073A  2A C0              sub al,al
E715:073C  0A C2              or al,dl
E715:073E  D0 C2              rol dl,1
E715:0740  72 07              jc 0x749
E715:0742  E2 F8              loop 0x73c
E715:0744  08 05              or [di],al
E715:0746  EB 23              jmp short 0x76b
E715:0748  90                 nop
E715:0749  08 05              or [di],al
E715:074B  47                 inc di
E715:074C  49                 dec cx
E715:074D  E3 1C              jcxz 0x76b
E715:074F  F7 C1 F8 FF        test cx,0xfff8
E715:0753  74 E5              jz 0x73a
E715:0755  8B D1              mov dx,cx
E715:0757  C1 E9 03           shr cx,byte 0x3
E715:075A  B0 FF              mov al,0xff
E715:075C  FC                 cld
E715:075D  F3 AA              rep stosb
E715:075F  8B CA              mov cx,dx
E715:0761  81 E1 07 00        and cx,0x7
E715:0765  E3 04              jcxz 0x76b
E715:0767  B2 01              mov dl,0x1
E715:0769  EB CF              jmp short 0x73a
E715:076B  5F                 pop di
E715:076C  5E                 pop si
E715:076D  8B E5              mov sp,bp
E715:076F  5D                 pop bp
E715:0770  CB                 retf

; =============================================================================
; 2. Bit Plane Rectangular Copy & Glyph Blitters (CS=0xE78D)
; =============================================================================
; --- plane_rect_copy_asm  (E78D:0000) — Copy rect between screen & scratch buffer ---
E78D:0000  56                 push si
E78D:0001  57                 push di
E78D:0002  55                 push bp
E78D:0003  8B EC              mov bp,sp
E78D:0005  8B 4E 12           mov cx,[bp+0x12]
E78D:0008  E3 13              jcxz 0x1d
E78D:000A  C5 76 0E           lds si,[bp+0xe]
E78D:000D  C4 7E 0A           les di,[bp+0xa]
E78D:0010  BA 60 00           mov dx,0x60
E78D:0013  2B 56 14           sub dx,[bp+0x14]
E78D:0016  83 FA 5F           cmp dx,byte +0x5f
E78D:0019  74 06              jz 0x21
E78D:001B  7C 12              jl 0x2f
E78D:001D  C9                 leave
E78D:001E  5F                 pop di
E78D:001F  5E                 pop si
E78D:0020  CB                 retf
E78D:0021  42                 inc dx
E78D:0022  2B DB              sub bx,bx
E78D:0024  8A 00              mov al,[bx+si]
E78D:0026  26 88 01           mov [es:bx+di],al
E78D:0029  03 DA              add bx,dx
E78D:002B  E2 F7              loop 0x24
E78D:002D  EB EE              jmp short 0x1d
E78D:002F  FC                 cld
E78D:0030  8B D9              mov bx,cx
E78D:0032  8B 46 14           mov ax,[bp+0x14]
E78D:0035  8B C8              mov cx,ax
E78D:0037  F3 A4              rep movsb
E78D:0039  03 F2              add si,dx
E78D:003B  03 FA              add di,dx
E78D:003D  4B                 dec bx
E78D:003E  75 F5              jnz 0x35
E78D:0040  EB DB              jmp short 0x1d
; --- asm_plane_blit_copy  (E78D:0042) — Extract/copy rasterized bitmap strip ---
E78D:0042  56                 push si
E78D:0043  57                 push di
E78D:0044  55                 push bp
E78D:0045  8B EC              mov bp,sp
E78D:0047  8B 4E 14           mov cx,[bp+0x14]
E78D:004A  E3 19              jcxz 0x65
E78D:004C  C5 76 10           lds si,[bp+0x10]
E78D:004F  C4 7E 0A           les di,[bp+0xa]
E78D:0052  8B 5E 0E           mov bx,[bp+0xe]
E78D:0055  2B 5E 16           sub bx,[bp+0x16]
E78D:0058  BA 60 00           mov dx,0x60
E78D:005B  2B 56 16           sub dx,[bp+0x16]
E78D:005E  83 FA 5F           cmp dx,byte +0x5f
E78D:0061  74 06              jz 0x69
E78D:0063  7C 13              jl 0x78
E78D:0065  C9                 leave
E78D:0066  5F                 pop di
E78D:0067  5E                 pop si
E78D:0068  CB                 retf
E78D:0069  42                 inc dx
E78D:006A  43                 inc bx
E78D:006B  8A 04              mov al,[si]
E78D:006D  26 88 05           mov [es:di],al
E78D:0070  03 FB              add di,bx
E78D:0072  03 F2              add si,dx
E78D:0074  E2 F5              loop 0x6b
E78D:0076  EB ED              jmp short 0x65
E78D:0078  FC                 cld
E78D:0079  8B 46 14           mov ax,[bp+0x14]
E78D:007C  8B 4E 16           mov cx,[bp+0x16]
E78D:007F  F3 A4              rep movsb
E78D:0081  03 FB              add di,bx
E78D:0083  03 F2              add si,dx
E78D:0085  48                 dec ax
E78D:0086  75 F4              jnz 0x7c
E78D:0088  EB DB              jmp short 0x65
; --- asm_plane_blit_or    (E78D:008A) — Bitwise OR bitmap onto video plane ---
E78D:008A  56                 push si
E78D:008B  57                 push di
E78D:008C  55                 push bp
E78D:008D  8B EC              mov bp,sp
E78D:008F  8B 4E 18           mov cx,[bp+0x18]
E78D:0092  E3 4F              jcxz 0xe3
E78D:0094  8B 5E 0E           mov bx,[bp+0xe]
E78D:0097  BA 60 00           mov dx,0x60
E78D:009A  FF 4E 1A           dec word [bp+0x1a]
E78D:009D  78 44              js 0xe3
E78D:009F  8B 4E 18           mov cx,[bp+0x18]
E78D:00A2  C5 76 10           lds si,[bp+0x10]
E78D:00A5  8A 24              mov ah,[si]
E78D:00A7  FF 46 10           inc word [bp+0x10]
E78D:00AA  C5 76 14           lds si,[bp+0x14]
E78D:00AD  FF 46 14           inc word [bp+0x14]
E78D:00B0  C4 7E 0A           les di,[bp+0xa]
E78D:00B3  FF 46 0A           inc word [bp+0xa]
E78D:00B6  F6 C4 FF           test ah,0xff
E78D:00B9  75 0D              jnz 0xc8
E78D:00BB  8A 04              mov al,[si]
E78D:00BD  26 88 05           mov [es:di],al
E78D:00C0  03 FB              add di,bx
E78D:00C2  03 F2              add si,dx
E78D:00C4  E2 F5              loop 0xbb
E78D:00C6  EB D2              jmp short 0x9a
E78D:00C8  8A C4              mov al,ah
E78D:00CA  F6 D0              not al
E78D:00CC  8B D0              mov dx,ax
E78D:00CE  8B C2              mov ax,dx
E78D:00D0  26 22 05           and al,[es:di]
E78D:00D3  22 24              and ah,[si]
E78D:00D5  0A E0              or ah,al
E78D:00D7  26 88 25           mov [es:di],ah
E78D:00DA  03 FB              add di,bx
E78D:00DC  83 C6 60           add si,byte +0x60
E78D:00DF  E2 ED              loop 0xce
E78D:00E1  EB B7              jmp short 0x9a
E78D:00E3  C9                 leave
E78D:00E4  5F                 pop di
E78D:00E5  5E                 pop si
E78D:00E6  CB                 retf
; --- asm_plane_blit_andnot(E78D:00E7) — Bitwise AND-NOT erase bitmap ---
E78D:00E7  56                 push si
E78D:00E8  57                 push di
E78D:00E9  55                 push bp
E78D:00EA  8B EC              mov bp,sp
E78D:00EC  C5 76 0E           lds si,[bp+0xe]
E78D:00EF  C4 7E 0A           les di,[bp+0xa]
E78D:00F2  8B 4E 14           mov cx,[bp+0x14]
E78D:00F5  E3 13              jcxz 0x10a
E78D:00F7  8B 5E 12           mov bx,[bp+0x12]
E78D:00FA  2B 5E 16           sub bx,[bp+0x16]
E78D:00FD  BA 60 00           mov dx,0x60
E78D:0100  2B 56 16           sub dx,[bp+0x16]
E78D:0103  83 FA 5F           cmp dx,byte +0x5f
E78D:0106  74 06              jz 0x10e
E78D:0108  7C 13              jl 0x11d
E78D:010A  C9                 leave
E78D:010B  5F                 pop di
E78D:010C  5E                 pop si
E78D:010D  CB                 retf
E78D:010E  42                 inc dx
E78D:010F  43                 inc bx
E78D:0110  8A 04              mov al,[si]
E78D:0112  26 88 05           mov [es:di],al
E78D:0115  03 FA              add di,dx
E78D:0117  03 F3              add si,bx
E78D:0119  E2 F5              loop 0x110
E78D:011B  EB ED              jmp short 0x10a
E78D:011D  FC                 cld
E78D:011E  8B 46 14           mov ax,[bp+0x14]
E78D:0121  8B 4E 16           mov cx,[bp+0x16]
E78D:0124  F3 A4              rep movsb
E78D:0126  03 FA              add di,dx
E78D:0128  03 F3              add si,bx
E78D:012A  48                 dec ax
E78D:012B  75 F4              jnz 0x121
E78D:012D  EB DB              jmp short 0x10a
; --- asm_glyph_blit_or    (E78D:012F) — OR glyph bitmap onto video plane ---
E78D:012F  56                 push si
E78D:0130  57                 push di
E78D:0131  55                 push bp
E78D:0132  8B EC              mov bp,sp
E78D:0134  C5 76 0A           lds si,[bp+0xa]
E78D:0137  8A 6E 10           mov ch,[bp+0x10]
E78D:013A  84 ED              test ch,ch
E78D:013C  78 33              js 0x171
E78D:013E  8B 5E 0E           mov bx,[bp+0xe]
E78D:0141  85 DB              test bx,bx
E78D:0143  74 59              jz 0x19e
E78D:0145  80 FD 01           cmp ch,0x1
E78D:0148  74 05              jz 0x14f
E78D:014A  7F 13              jg 0x15f
E78D:014C  EB 50              jmp short 0x19e
E78D:014E  90                 nop
E78D:014F  4B                 dec bx
E78D:0150  8B 40 FF           mov ax,[bx+si-0x1]
E78D:0153  D1 E0              shl ax,1
E78D:0155  88 20              mov [bx+si],ah
E78D:0157  4B                 dec bx
E78D:0158  75 F6              jnz 0x150
E78D:015A  D0 20              shl byte [bx+si],1
E78D:015C  EB 40              jmp short 0x19e
E78D:015E  90                 nop
E78D:015F  4B                 dec bx
E78D:0160  8A CD              mov cl,ch
E78D:0162  8B 40 FF           mov ax,[bx+si-0x1]
E78D:0165  D3 E0              shl ax,cl
E78D:0167  88 20              mov [bx+si],ah
E78D:0169  4B                 dec bx
E78D:016A  75 F4              jnz 0x160
E78D:016C  D2 20              shl byte [bx+si],cl
E78D:016E  EB 2E              jmp short 0x19e
E78D:0170  90                 nop
E78D:0171  8B 56 0E           mov dx,[bp+0xe]
E78D:0174  85 D2              test dx,dx
E78D:0176  74 26              jz 0x19e
E78D:0178  2B DB              sub bx,bx
E78D:017A  F6 DD              neg ch
E78D:017C  80 FD 01           cmp ch,0x1
E78D:017F  75 0E              jnz 0x18f
E78D:0181  8B CA              mov cx,dx
E78D:0183  8B 00              mov ax,[bx+si]
E78D:0185  D1 E8              shr ax,1
E78D:0187  88 00              mov [bx+si],al
E78D:0189  43                 inc bx
E78D:018A  E2 F7              loop 0x183
E78D:018C  EB 10              jmp short 0x19e
E78D:018E  90                 nop
E78D:018F  8A CD              mov cl,ch
E78D:0191  8B 00              mov ax,[bx+si]
E78D:0193  D3 E8              shr ax,cl
E78D:0195  88 00              mov [bx+si],al
E78D:0197  43                 inc bx
E78D:0198  4A                 dec dx
E78D:0199  75 F4              jnz 0x18f
E78D:019B  EB 01              jmp short 0x19e
E78D:019D  90                 nop
E78D:019E  C9                 leave
E78D:019F  5F                 pop di
E78D:01A0  5E                 pop si
E78D:01A1  CB                 retf
; --- asm_glyph_blit_clear (E78D:01A2) — Clear glyph bitmap from video plane ---
E78D:01A2  56                 push si
E78D:01A3  57                 push di
E78D:01A4  C8 02 00 00        enter 0x2,0x0
E78D:01A8  8B 5E 1C           mov bx,[bp+0x1c]
E78D:01AB  D1 E3              shl bx,1
E78D:01AD  D1 E3              shl bx,1
E78D:01AF  81 C3 D0 02        add bx,0x2d0
E78D:01B3  89 5E FE           mov [bp-0x2],bx
E78D:01B6  F7 46 1A FF FF     test word [bp+0x1a],0xffff
E78D:01BB  75 12              jnz 0x1cf
E78D:01BD  C9                 leave
E78D:01BE  5F                 pop di
E78D:01BF  5E                 pop si
E78D:01C0  CB                 retf
E78D:01C1  FF 4E 1A           dec word [bp+0x1a]
E78D:01C4  74 F7              jz 0x1bd
E78D:01C6  FF 46 12           inc word [bp+0x12]
E78D:01C9  FF 46 0E           inc word [bp+0xe]
E78D:01CC  FF 46 0A           inc word [bp+0xa]
E78D:01CF  BA 60 00           mov dx,0x60
E78D:01D2  8B 4E 18           mov cx,[bp+0x18]
E78D:01D5  8B 5E FE           mov bx,[bp-0x2]
E78D:01D8  C5 7E 0A           lds di,[bp+0xa]
E78D:01DB  C4 76 0E           les si,[bp+0xe]
E78D:01DE  26 8A 24           mov ah,[es:si]
E78D:01E1  F6 C4 FF           test ah,0xff
E78D:01E4  75 03              jnz 0x1e9
E78D:01E6  2E FF 27           jmp [cs:bx]
E78D:01E9  2E FF 67 02        jmp [cs:bx+0x2]
E78D:01ED  2A C0              sub al,al
E78D:01EF  88 05              mov [di],al
E78D:01F1  03 FA              add di,dx
E78D:01F3  E2 FA              loop 0x1ef
E78D:01F5  EB CA              jmp short 0x1c1
E78D:01F7  F6 D4              not ah
E78D:01F9  20 25              and [di],ah
E78D:01FB  03 FA              add di,dx
E78D:01FD  E2 FA              loop 0x1f9
E78D:01FF  EB C0              jmp short 0x1c1
E78D:0201  C4 76 12           les si,[bp+0x12]
E78D:0204  8B 5E 16           mov bx,[bp+0x16]
E78D:0207  26 8A 04           mov al,[es:si]
E78D:020A  F6 D0              not al
E78D:020C  88 05              mov [di],al
E78D:020E  03 FA              add di,dx
E78D:0210  03 F3              add si,bx
E78D:0212  E2 F3              loop 0x207
E78D:0214  EB AB              jmp short 0x1c1
E78D:0216  C4 76 12           les si,[bp+0x12]
E78D:0219  8B 5E 16           mov bx,[bp+0x16]
E78D:021C  8A C4              mov al,ah
E78D:021E  08 05              or [di],al
E78D:0220  26 22 04           and al,[es:si]
E78D:0223  F6 D0              not al
E78D:0225  20 05              and [di],al
E78D:0227  03 FA              add di,dx
E78D:0229  03 F3              add si,bx
E78D:022B  E2 EF              loop 0x21c
E78D:022D  EB 92              jmp short 0x1c1
E78D:022F  C4 76 12           les si,[bp+0x12]
E78D:0232  8B 5E 16           mov bx,[bp+0x16]
E78D:0235  26 8A 04           mov al,[es:si]
E78D:0238  88 05              mov [di],al
E78D:023A  03 FA              add di,dx
E78D:023C  03 F3              add si,bx
E78D:023E  E2 F5              loop 0x235
E78D:0240  E9 7E FF           jmp 0x1c1
E78D:0243  C4 76 12           les si,[bp+0x12]
E78D:0246  8B 5E 16           mov bx,[bp+0x16]
E78D:0249  8A C4              mov al,ah
E78D:024B  F6 D0              not al
E78D:024D  8B D0              mov dx,ax
E78D:024F  22 05              and al,[di]
E78D:0251  26 22 24           and ah,[es:si]
E78D:0254  0A C4              or al,ah
E78D:0256  88 05              mov [di],al
E78D:0258  83 C7 60           add di,byte +0x60
E78D:025B  03 F3              add si,bx
E78D:025D  8B C2              mov ax,dx
E78D:025F  E2 EE              loop 0x24f
E78D:0261  E9 5D FF           jmp 0x1c1
E78D:0264  B0 FF              mov al,0xff
E78D:0266  88 05              mov [di],al
E78D:0268  03 FA              add di,dx
E78D:026A  E2 FA              loop 0x266
E78D:026C  E9 52 FF           jmp 0x1c1
E78D:026F  08 25              or [di],ah
E78D:0271  03 FA              add di,dx
E78D:0273  E2 FA              loop 0x26f
E78D:0275  E9 49 FF           jmp 0x1c1
E78D:0278  C4 76 12           les si,[bp+0x12]
E78D:027B  8B 5E 16           mov bx,[bp+0x16]
E78D:027E  26 8A 04           mov al,[es:si]
E78D:0281  F6 D0              not al
E78D:0283  20 05              and [di],al
E78D:0285  03 FA              add di,dx
E78D:0287  03 F3              add si,bx
E78D:0289  E2 F3              loop 0x27e
E78D:028B  E9 33 FF           jmp 0x1c1
E78D:028E  C4 76 12           les si,[bp+0x12]
E78D:0291  8B 5E 16           mov bx,[bp+0x16]
E78D:0294  26 8A 04           mov al,[es:si]
E78D:0297  22 C4              and al,ah
E78D:0299  F6 D0              not al
E78D:029B  20 05              and [di],al
E78D:029D  03 FA              add di,dx
E78D:029F  03 F3              add si,bx
E78D:02A1  E2 F1              loop 0x294
E78D:02A3  E9 1B FF           jmp 0x1c1
E78D:02A6  C4 76 12           les si,[bp+0x12]
E78D:02A9  8B 5E 16           mov bx,[bp+0x16]
E78D:02AC  26 8A 04           mov al,[es:si]
E78D:02AF  08 05              or [di],al
E78D:02B1  03 FA              add di,dx
E78D:02B3  03 F3              add si,bx
E78D:02B5  E2 F5              loop 0x2ac
E78D:02B7  E9 07 FF           jmp 0x1c1
E78D:02BA  C4 76 12           les si,[bp+0x12]
E78D:02BD  8B 5E 16           mov bx,[bp+0x16]
E78D:02C0  26 8A 04           mov al,[es:si]
E78D:02C3  22 C4              and al,ah
E78D:02C5  08 05              or [di],al
E78D:02C7  03 FA              add di,dx
E78D:02C9  03 F3              add si,bx
E78D:02CB  E2 F3              loop 0x2c0
E78D:02CD  E9 F1 FE           jmp 0x1c1
E78D:02D0  ED                 in ax,dx
E78D:02D1  01 F7              add di,si
E78D:02D3  01 01              add [bx+di],ax
E78D:02D5  02 16 02 2F        add dl,[0x2f02]
E78D:02D9  02 43 02           add al,[bp+di+0x2]
E78D:02DC  64 02 6F 02        add ch,[fs:bx+0x2]

; =============================================================================
; 3. Solid/Pattern Rectangle Fill Blitter (CS=0xE7BC)
; =============================================================================
; --- asm_rect_fill (E7BC:0000) — Fill rectangular region across vertical scan columns ---
E7BC:0000  55                 push bp
E7BC:0001  8B EC              mov bp,sp
E7BC:0003  56                 push si
E7BC:0004  57                 push di
E7BC:0005  F7 46 0E FF FF     test word [bp+0xe],0xffff
E7BC:000A  74 39              jz 0x45
E7BC:000C  F7 46 10 FF FF     test word [bp+0x10],0xffff
E7BC:0011  74 32              jz 0x45
E7BC:0013  FC                 cld
E7BC:0014  C5 7E 0A           lds di,[bp+0xa]
E7BC:0017  BA 60 00           mov dx,0x60
E7BC:001A  8B 46 08           mov ax,[bp+0x8]
E7BC:001D  BB BB 00           mov bx,0xbb
E7BC:0020  90                 nop
E7BC:0021  83 7E 06 00        cmp word [bp+0x6],byte +0x0
E7BC:0025  74 03              jz 0x2a
E7BC:0027  83 C3 02           add bx,byte +0x2
E7BC:002A  83 7E 0E 01        cmp word [bp+0xe],byte +0x1
E7BC:002E  74 0A              jz 0x3a
E7BC:0030  8B 4E 0E           mov cx,[bp+0xe]
E7BC:0033  D1 E1              shl cx,1
E7BC:0035  2B D1              sub dx,cx
E7BC:0037  83 C3 04           add bx,byte +0x4
E7BC:003A  3D FF FF           cmp ax,0xffff
E7BC:003D  75 03              jnz 0x42
E7BC:003F  83 C3 08           add bx,byte +0x8
E7BC:0042  2E FF 27           jmp [cs:bx]
E7BC:0045  5F                 pop di
E7BC:0046  5E                 pop si
E7BC:0047  8B E5              mov sp,bp
E7BC:0049  5D                 pop bp
E7BC:004A  CB                 retf
E7BC:004B  F7 D0              not ax
E7BC:004D  8B 5E 10           mov bx,[bp+0x10]
E7BC:0050  8B 76 0E           mov si,[bp+0xe]
E7BC:0053  8B CE              mov cx,si
E7BC:0055  21 05              and [di],ax
E7BC:0057  83 C7 02           add di,byte +0x2
E7BC:005A  E2 F9              loop 0x55
E7BC:005C  03 FA              add di,dx
E7BC:005E  4B                 dec bx
E7BC:005F  75 F2              jnz 0x53
E7BC:0061  EB E2              jmp short 0x45
E7BC:0063  8B 5E 10           mov bx,[bp+0x10]
E7BC:0066  8B 76 0E           mov si,[bp+0xe]
E7BC:0069  8B CE              mov cx,si
E7BC:006B  09 05              or [di],ax
E7BC:006D  83 C7 02           add di,byte +0x2
E7BC:0070  E2 F9              loop 0x6b
E7BC:0072  03 FA              add di,dx
E7BC:0074  4B                 dec bx
E7BC:0075  75 F2              jnz 0x69
E7BC:0077  EB CC              jmp short 0x45
E7BC:0079  F7 D0              not ax
E7BC:007B  8B 4E 10           mov cx,[bp+0x10]
E7BC:007E  C5 7E 0A           lds di,[bp+0xa]
E7BC:0081  21 05              and [di],ax
E7BC:0083  03 FA              add di,dx
E7BC:0085  E2 FA              loop 0x81
E7BC:0087  EB BC              jmp short 0x45
E7BC:0089  8B 4E 10           mov cx,[bp+0x10]
E7BC:008C  C5 7E 0A           lds di,[bp+0xa]
E7BC:008F  09 05              or [di],ax
E7BC:0091  03 FA              add di,dx
E7BC:0093  E2 FA              loop 0x8f
E7BC:0095  EB AE              jmp short 0x45
E7BC:0097  F7 D0              not ax
E7BC:0099  8C DB              mov bx,ds
E7BC:009B  8E C3              mov es,bx
E7BC:009D  8B 5E 10           mov bx,[bp+0x10]
E7BC:00A0  8B 76 0E           mov si,[bp+0xe]
E7BC:00A3  8B CE              mov cx,si
E7BC:00A5  F3 AB              rep stosw
E7BC:00A7  03 FA              add di,dx
E7BC:00A9  4B                 dec bx
E7BC:00AA  75 F7              jnz 0xa3
E7BC:00AC  EB 97              jmp short 0x45
E7BC:00AE  F7 D0              not ax
E7BC:00B0  8B 4E 10           mov cx,[bp+0x10]
E7BC:00B3  89 05              mov [di],ax
E7BC:00B5  03 FA              add di,dx
E7BC:00B7  E2 FA              loop 0xb3
E7BC:00B9  EB 8A              jmp short 0x45
E7BC:00BB  79 00              jns 0xbd
E7BC:00BD  89 00              mov [bx+si],ax
E7BC:00BF  4B                 dec bx

; =============================================================================
; 4. Font Glyph Row Renderer (CS=0xE7C8)
; =============================================================================
; E7C8 inline jump/offset table (0xe7c80..0xe7c8b, 12 bytes)
E7C8:0000  00 63 00 AE 00 B0 00 97 00 99 00 FF             ; db
; --- asm_font_blit_row (E7C8:000C) — Blit 10x16 ASCII font glyphs from EAAF:0E40 ---
E7C8:000C  56                 push si
E7C8:000D  57                 push di
E7C8:000E  55                 push bp
E7C8:000F  8B EC              mov bp,sp
E7C8:0011  8B 5E 16           mov bx,[bp+0x16]
E7C8:0014  81 F3 04 00        xor bx,0x4
E7C8:0018  D1 E3              shl bx,1
E7C8:001A  2E 8B 9F 93 03     mov bx,[cs:bx+0x393]
E7C8:001F  FC                 cld
E7C8:0020  EB 07              jmp short 0x29
E7C8:0022  90                 nop
E7C8:0023  8B 46 14           mov ax,[bp+0x14]
E7C8:0026  01 46 0A           add [bp+0xa],ax
E7C8:0029  C5 76 0E           lds si,[bp+0xe]
E7C8:002C  AC                 lodsb
E7C8:002D  89 76 0E           mov [bp+0xe],si
E7C8:0030  2A E4              sub ah,ah
E7C8:0032  D1 E0              shl ax,1
E7C8:0034  D1 E0              shl ax,1
E7C8:0036  8B D0              mov dx,ax
E7C8:0038  D1 E0              shl ax,1
E7C8:003A  D1 E0              shl ax,1
E7C8:003C  03 C2              add ax,dx
E7C8:003E  B9 0A 00           mov cx,0xa
E7C8:0041  05 40 0E           add ax,0xe40
E7C8:0044  8B F0              mov si,ax
E7C8:0046  FF E3              jmp bx
E7C8:0048  FF 4E 12           dec word [bp+0x12]
E7C8:004B  75 D6              jnz 0x23
E7C8:004D  C9                 leave
E7C8:004E  5F                 pop di
E7C8:004F  5E                 pop si
E7C8:0050  CB                 retf
E7C8:0051  8B F0              mov si,ax
E7C8:0053  B8 AF EA           mov ax,0xeaaf
E7C8:0056  8E D8              mov ds,ax
E7C8:0058  C4 7E 0A           les di,[bp+0xa]
E7C8:005B  BB 62 00           mov bx,0x62
E7C8:005E  90                 nop
E7C8:005F  EB 12              jmp short 0x73
E7C8:0061  90                 nop
E7C8:0062  8B F0              mov si,ax
E7C8:0064  B8 AF EA           mov ax,0xeaaf
E7C8:0067  8E D8              mov ds,ax
E7C8:0069  C4 7E 0A           les di,[bp+0xa]
E7C8:006C  8B 04              mov ax,[si]
E7C8:006E  F7 D0              not ax
E7C8:0070  26 21 05           and [es:di],ax
E7C8:0073  8B 44 02           mov ax,[si+0x2]
E7C8:0076  F7 D0              not ax
E7C8:0078  26 21 45 60        and [es:di+0x60],ax
E7C8:007C  8B 44 04           mov ax,[si+0x4]
E7C8:007F  F7 D0              not ax
E7C8:0081  26 21 85 C0 00     and [es:di+0xc0],ax
E7C8:0086  8B 44 06           mov ax,[si+0x6]
E7C8:0089  F7 D0              not ax
E7C8:008B  26 21 85 20 01     and [es:di+0x120],ax
E7C8:0090  8B 44 08           mov ax,[si+0x8]
E7C8:0093  F7 D0              not ax
E7C8:0095  26 21 85 80 01     and [es:di+0x180],ax
E7C8:009A  8B 44 0A           mov ax,[si+0xa]
E7C8:009D  F7 D0              not ax
E7C8:009F  26 21 85 E0 01     and [es:di+0x1e0],ax
E7C8:00A4  8B 44 0C           mov ax,[si+0xc]
E7C8:00A7  F7 D0              not ax
E7C8:00A9  26 21 85 40 02     and [es:di+0x240],ax
E7C8:00AE  8B 44 0E           mov ax,[si+0xe]
E7C8:00B1  F7 D0              not ax
E7C8:00B3  26 21 85 A0 02     and [es:di+0x2a0],ax
E7C8:00B8  8B 44 10           mov ax,[si+0x10]
E7C8:00BB  F7 D0              not ax
E7C8:00BD  26 21 85 00 03     and [es:di+0x300],ax
E7C8:00C2  8B 44 12           mov ax,[si+0x12]
E7C8:00C5  F7 D0              not ax
E7C8:00C7  26 21 85 60 03     and [es:di+0x360],ax
E7C8:00CC  E9 79 FF           jmp 0x48
E7C8:00CF  8B F0              mov si,ax
E7C8:00D1  B8 AF EA           mov ax,0xeaaf
E7C8:00D4  8E D8              mov ds,ax
E7C8:00D6  C4 7E 0A           les di,[bp+0xa]
E7C8:00D9  BB E0 00           mov bx,0xe0
E7C8:00DC  90                 nop
E7C8:00DD  EB 10              jmp short 0xef
E7C8:00DF  90                 nop
E7C8:00E0  8B F0              mov si,ax
E7C8:00E2  B8 AF EA           mov ax,0xeaaf
E7C8:00E5  8E D8              mov ds,ax
E7C8:00E7  C4 7E 0A           les di,[bp+0xa]
E7C8:00EA  8B 04              mov ax,[si]
E7C8:00EC  26 09 05           or [es:di],ax
E7C8:00EF  8B 44 02           mov ax,[si+0x2]
E7C8:00F2  26 09 45 60        or [es:di+0x60],ax
E7C8:00F6  8B 44 04           mov ax,[si+0x4]
E7C8:00F9  26 09 85 C0 00     or [es:di+0xc0],ax
E7C8:00FE  8B 44 06           mov ax,[si+0x6]
E7C8:0101  26 09 85 20 01     or [es:di+0x120],ax
E7C8:0106  8B 44 08           mov ax,[si+0x8]
E7C8:0109  26 09 85 80 01     or [es:di+0x180],ax
E7C8:010E  8B 44 0A           mov ax,[si+0xa]
E7C8:0111  26 09 85 E0 01     or [es:di+0x1e0],ax
E7C8:0116  8B 44 0C           mov ax,[si+0xc]
E7C8:0119  26 09 85 40 02     or [es:di+0x240],ax
E7C8:011E  8B 44 0E           mov ax,[si+0xe]
E7C8:0121  26 09 85 A0 02     or [es:di+0x2a0],ax
E7C8:0126  8B 44 10           mov ax,[si+0x10]
E7C8:0129  26 09 85 00 03     or [es:di+0x300],ax
E7C8:012E  8B 44 12           mov ax,[si+0x12]
E7C8:0131  26 09 85 60 03     or [es:di+0x360],ax
E7C8:0136  E9 0F FF           jmp 0x48
E7C8:0139  C5 7E 0A           lds di,[bp+0xa]
E7C8:013C  2B C0              sub ax,ax
E7C8:013E  BB 45 01           mov bx,0x145
E7C8:0141  90                 nop
E7C8:0142  EB 08              jmp short 0x14c
E7C8:0144  90                 nop
E7C8:0145  C5 7E 0A           lds di,[bp+0xa]
E7C8:0148  2B C0              sub ax,ax
E7C8:014A  89 05              mov [di],ax
E7C8:014C  89 45 60           mov [di+0x60],ax
E7C8:014F  89 85 C0 00        mov [di+0xc0],ax
E7C8:0153  89 85 20 01        mov [di+0x120],ax
E7C8:0157  89 85 80 01        mov [di+0x180],ax
E7C8:015B  89 85 E0 01        mov [di+0x1e0],ax
E7C8:015F  89 85 40 02        mov [di+0x240],ax
E7C8:0163  89 85 A0 02        mov [di+0x2a0],ax
E7C8:0167  89 85 00 03        mov [di+0x300],ax
E7C8:016B  89 85 60 03        mov [di+0x360],ax
E7C8:016F  E9 D6 FE           jmp 0x48
E7C8:0172  8B F0              mov si,ax
E7C8:0174  B8 AF EA           mov ax,0xeaaf
E7C8:0177  8E D8              mov ds,ax
E7C8:0179  C4 7E 0A           les di,[bp+0xa]
E7C8:017C  BB 83 01           mov bx,0x183
E7C8:017F  90                 nop
E7C8:0180  EB 12              jmp short 0x194
E7C8:0182  90                 nop
E7C8:0183  8B F0              mov si,ax
E7C8:0185  B8 AF EA           mov ax,0xeaaf
E7C8:0188  8E D8              mov ds,ax
E7C8:018A  C4 7E 0A           les di,[bp+0xa]
E7C8:018D  8B 04              mov ax,[si]
E7C8:018F  F7 D0              not ax
E7C8:0191  26 89 05           mov [es:di],ax
E7C8:0194  8B 44 02           mov ax,[si+0x2]
E7C8:0197  F7 D0              not ax
E7C8:0199  26 89 45 60        mov [es:di+0x60],ax
E7C8:019D  8B 44 04           mov ax,[si+0x4]
E7C8:01A0  F7 D0              not ax
E7C8:01A2  26 89 85 C0 00     mov [es:di+0xc0],ax
E7C8:01A7  8B 44 06           mov ax,[si+0x6]
E7C8:01AA  F7 D0              not ax
E7C8:01AC  26 89 85 20 01     mov [es:di+0x120],ax
E7C8:01B1  8B 44 08           mov ax,[si+0x8]
E7C8:01B4  F7 D0              not ax
E7C8:01B6  26 89 85 80 01     mov [es:di+0x180],ax
E7C8:01BB  8B 44 0A           mov ax,[si+0xa]
E7C8:01BE  F7 D0              not ax
E7C8:01C0  26 89 85 E0 01     mov [es:di+0x1e0],ax
E7C8:01C5  8B 44 0C           mov ax,[si+0xc]
E7C8:01C8  F7 D0              not ax
E7C8:01CA  26 89 85 40 02     mov [es:di+0x240],ax
E7C8:01CF  8B 44 0E           mov ax,[si+0xe]
E7C8:01D2  F7 D0              not ax
E7C8:01D4  26 89 85 A0 02     mov [es:di+0x2a0],ax
E7C8:01D9  8B 44 10           mov ax,[si+0x10]
E7C8:01DC  F7 D0              not ax
E7C8:01DE  26 89 85 00 03     mov [es:di+0x300],ax
E7C8:01E3  8B 44 12           mov ax,[si+0x12]
E7C8:01E6  F7 D0              not ax
E7C8:01E8  26 89 85 60 03     mov [es:di+0x360],ax
E7C8:01ED  E9 58 FE           jmp 0x48
E7C8:01F0  8B F0              mov si,ax
E7C8:01F2  B8 AF EA           mov ax,0xeaaf
E7C8:01F5  8E D8              mov ds,ax
E7C8:01F7  C4 7E 0A           les di,[bp+0xa]
E7C8:01FA  BB 0A 02           mov bx,0x20a
E7C8:01FD  90                 nop
E7C8:01FE  BA 5E 00           mov dx,0x5e
E7C8:0201  83 C6 02           add si,byte +0x2
E7C8:0204  83 C7 60           add di,byte +0x60
E7C8:0207  EB 11              jmp short 0x21a
E7C8:0209  90                 nop
E7C8:020A  8B F0              mov si,ax
E7C8:020C  B8 AF EA           mov ax,0xeaaf
E7C8:020F  8E D8              mov ds,ax
E7C8:0211  C4 7E 0A           les di,[bp+0xa]
E7C8:0214  BA 5E 00           mov dx,0x5e
E7C8:0217  A5                 movsw
E7C8:0218  03 FA              add di,dx
E7C8:021A  A5                 movsw
E7C8:021B  03 FA              add di,dx
E7C8:021D  A5                 movsw
E7C8:021E  03 FA              add di,dx
E7C8:0220  A5                 movsw
E7C8:0221  03 FA              add di,dx
E7C8:0223  A5                 movsw
E7C8:0224  03 FA              add di,dx
E7C8:0226  A5                 movsw
E7C8:0227  03 FA              add di,dx
E7C8:0229  A5                 movsw
E7C8:022A  03 FA              add di,dx
E7C8:022C  A5                 movsw
E7C8:022D  03 FA              add di,dx
E7C8:022F  A5                 movsw
E7C8:0230  03 FA              add di,dx
E7C8:0232  A5                 movsw
E7C8:0233  03 FA              add di,dx
E7C8:0235  E9 10 FE           jmp 0x48
E7C8:0238  C5 7E 0A           lds di,[bp+0xa]
E7C8:023B  B8 FF FF           mov ax,0xffff
E7C8:023E  BB 45 02           mov bx,0x245
E7C8:0241  90                 nop
E7C8:0242  EB 09              jmp short 0x24d
E7C8:0244  90                 nop
E7C8:0245  C5 7E 0A           lds di,[bp+0xa]
E7C8:0248  B8 FF FF           mov ax,0xffff
E7C8:024B  89 05              mov [di],ax
E7C8:024D  89 45 60           mov [di+0x60],ax
E7C8:0250  89 85 C0 00        mov [di+0xc0],ax
E7C8:0254  89 85 20 01        mov [di+0x120],ax
E7C8:0258  89 85 80 01        mov [di+0x180],ax
E7C8:025C  89 85 E0 01        mov [di+0x1e0],ax
E7C8:0260  89 85 40 02        mov [di+0x240],ax
E7C8:0264  89 85 A0 02        mov [di+0x2a0],ax
E7C8:0268  89 85 00 03        mov [di+0x300],ax
E7C8:026C  89 85 60 03        mov [di+0x360],ax
E7C8:0270  E9 D5 FD           jmp 0x48
E7C8:0273  8B F0              mov si,ax
E7C8:0275  B8 AF EA           mov ax,0xeaaf
E7C8:0278  8E D8              mov ds,ax
E7C8:027A  C4 7E 0A           les di,[bp+0xa]
E7C8:027D  BA AA AA           mov dx,0xaaaa
E7C8:0280  BB 87 02           mov bx,0x287
E7C8:0283  90                 nop
E7C8:0284  EB 17              jmp short 0x29d
E7C8:0286  90                 nop
E7C8:0287  8B F0              mov si,ax
E7C8:0289  B8 AF EA           mov ax,0xeaaf
E7C8:028C  8E D8              mov ds,ax
E7C8:028E  C4 7E 0A           les di,[bp+0xa]
E7C8:0291  BA AA AA           mov dx,0xaaaa
E7C8:0294  8B 04              mov ax,[si]
E7C8:0296  F7 D0              not ax
E7C8:0298  23 C2              and ax,dx
E7C8:029A  26 89 05           mov [es:di],ax
E7C8:029D  8B 44 04           mov ax,[si+0x4]
E7C8:02A0  F7 D0              not ax
E7C8:02A2  23 C2              and ax,dx
E7C8:02A4  26 89 85 C0 00     mov [es:di+0xc0],ax
E7C8:02A9  8B 44 08           mov ax,[si+0x8]
E7C8:02AC  F7 D0              not ax
E7C8:02AE  23 C2              and ax,dx
E7C8:02B0  26 89 85 80 01     mov [es:di+0x180],ax
E7C8:02B5  8B 44 0C           mov ax,[si+0xc]
E7C8:02B8  F7 D0              not ax
E7C8:02BA  23 C2              and ax,dx
E7C8:02BC  26 89 85 40 02     mov [es:di+0x240],ax
E7C8:02C1  8B 44 10           mov ax,[si+0x10]
E7C8:02C4  F7 D0              not ax
E7C8:02C6  23 C2              and ax,dx
E7C8:02C8  26 89 85 00 03     mov [es:di+0x300],ax
E7C8:02CD  F7 D2              not dx
E7C8:02CF  8B 44 02           mov ax,[si+0x2]
E7C8:02D2  F7 D0              not ax
E7C8:02D4  23 C2              and ax,dx
E7C8:02D6  26 89 45 60        mov [es:di+0x60],ax
E7C8:02DA  8B 44 06           mov ax,[si+0x6]
E7C8:02DD  F7 D0              not ax
E7C8:02DF  23 C2              and ax,dx
E7C8:02E1  26 89 85 20 01     mov [es:di+0x120],ax
E7C8:02E6  8B 44 0A           mov ax,[si+0xa]
E7C8:02E9  F7 D0              not ax
E7C8:02EB  23 C2              and ax,dx
E7C8:02ED  26 89 85 E0 01     mov [es:di+0x1e0],ax
E7C8:02F2  8B 44 0E           mov ax,[si+0xe]
E7C8:02F5  F7 D0              not ax
E7C8:02F7  23 C2              and ax,dx
E7C8:02F9  26 89 85 A0 02     mov [es:di+0x2a0],ax
E7C8:02FE  8B 44 12           mov ax,[si+0x12]
E7C8:0301  F7 D0              not ax
E7C8:0303  23 C2              and ax,dx
E7C8:0305  26 89 85 60 03     mov [es:di+0x360],ax
E7C8:030A  E9 3B FD           jmp 0x48
E7C8:030D  8B F0              mov si,ax
E7C8:030F  B8 AF EA           mov ax,0xeaaf
E7C8:0312  8E D8              mov ds,ax
E7C8:0314  C4 7E 0A           les di,[bp+0xa]
E7C8:0317  BA AA AA           mov dx,0xaaaa
E7C8:031A  BB 21 03           mov bx,0x321
E7C8:031D  90                 nop
E7C8:031E  EB 15              jmp short 0x335
E7C8:0320  90                 nop
E7C8:0321  8B F0              mov si,ax
E7C8:0323  B8 AF EA           mov ax,0xeaaf
E7C8:0326  8E D8              mov ds,ax
E7C8:0328  C4 7E 0A           les di,[bp+0xa]
E7C8:032B  BA AA AA           mov dx,0xaaaa
E7C8:032E  8B 04              mov ax,[si]
E7C8:0330  0B C2              or ax,dx
E7C8:0332  26 89 05           mov [es:di],ax
E7C8:0335  8B 44 04           mov ax,[si+0x4]
E7C8:0338  0B C2              or ax,dx
E7C8:033A  26 89 85 C0 00     mov [es:di+0xc0],ax
E7C8:033F  8B 44 08           mov ax,[si+0x8]
E7C8:0342  0B C2              or ax,dx
E7C8:0344  26 89 85 80 01     mov [es:di+0x180],ax
E7C8:0349  8B 44 0C           mov ax,[si+0xc]
E7C8:034C  0B C2              or ax,dx
E7C8:034E  26 89 85 40 02     mov [es:di+0x240],ax
E7C8:0353  8B 44 10           mov ax,[si+0x10]
E7C8:0356  0B C2              or ax,dx
E7C8:0358  26 89 85 00 03     mov [es:di+0x300],ax
E7C8:035D  F7 D2              not dx
E7C8:035F  8B 44 02           mov ax,[si+0x2]
E7C8:0362  0B C2              or ax,dx
E7C8:0364  26 89 45 60        mov [es:di+0x60],ax
E7C8:0368  8B 44 06           mov ax,[si+0x6]
E7C8:036B  0B C2              or ax,dx
E7C8:036D  26 89 85 20 01     mov [es:di+0x120],ax
E7C8:0372  8B 44 0A           mov ax,[si+0xa]
E7C8:0375  0B C2              or ax,dx
E7C8:0377  26 89 85 E0 01     mov [es:di+0x1e0],ax
E7C8:037C  8B 44 0E           mov ax,[si+0xe]
E7C8:037F  0B C2              or ax,dx
E7C8:0381  26 89 85 A0 02     mov [es:di+0x2a0],ax
E7C8:0386  8B 44 12           mov ax,[si+0x12]
E7C8:0389  0B C2              or ax,dx
E7C8:038B  26 89 85 60 03     mov [es:di+0x360],ax
E7C8:0390  E9 B5 FC           jmp 0x48
E7C8:0393  62 00              bound ax,[bx+si]
E7C8:0395  62 00              bound ax,[bx+si]
E7C8:0397  E0 00              loopne 0x399
E7C8:0399  E0 00              loopne 0x39b
E7C8:039B  45                 inc bp
E7C8:039C  01 83 01 0A        add [bp+di+0xa01],ax
E7C8:03A0  02 45 02           add al,[di+0x2]
E7C8:03A3  62 00              bound ax,[bx+si]
E7C8:03A5  62 00              bound ax,[bx+si]
E7C8:03A7  E0 00              loopne 0x3a9
E7C8:03A9  E0 00              loopne 0x3ab
E7C8:03AB  45                 inc bp
E7C8:03AC  01 87 02 0A        add [bx+0xa02],ax
E7C8:03B0  02 21              add ah,[bx+di]
E7C8:03B2  03 51 00           add dx,[bx+di+0x0]
E7C8:03B5  51                 push cx
E7C8:03B6  00 CF              add bh,cl
E7C8:03B8  00 CF              add bh,cl
E7C8:03BA  00 39              add [bx+di],bh
E7C8:03BC  01 72 01           add [bp+si+0x1],si
E7C8:03BF  F0 01 38           lock add [bx+si],di
E7C8:03C2  02 51 00           add dl,[bx+di+0x0]
E7C8:03C5  51                 push cx
E7C8:03C6  00 CF              add bh,cl
E7C8:03C8  00 CF              add bh,cl
E7C8:03CA  00 39              add [bx+di],bh
E7C8:03CC  01 73 02           add [bp+di+0x2],si
E7C8:03CF  F0 01 0D           lock add [di],cx
E7C8:03D2  03 FF              add di,di
E7C8:03D4  FF                 .byte 0xff
E7C8:03D5  FF                 .byte 0xff
E7C8:03D6  FF                 .byte 0xff
E7C8:03D7  FF                 .byte 0xff
E7C8:03D8  FF                 .byte 0xff
E7C8:03D9  FF                 .byte 0xff
E7C8:03DA  FF                 .byte 0xff
E7C8:03DB  FF                 .byte 0xff
E7C8:03DC  FF                 .byte 0xff
E7C8:03DD  FF                 .byte 0xff
E7C8:03DE  FF                 .byte 0xff
E7C8:03DF  FF                 .byte 0xff

; =============================================================================
; 5. Icon Bitmap Blitter (CS=0xE806)
; =============================================================================
; --- asm_icon_blit (E806:0000) — Blit icon bitmap from EAAF icon table ---
E806:0000  55                 push bp
E806:0001  8B EC              mov bp,sp
E806:0003  57                 push di
E806:0004  56                 push si
E806:0005  F7 46 1A FF FF     test word [bp+0x1a],0xffff
E806:000A  74 20              jz 0x2c
E806:000C  F7 46 1C FF FF     test word [bp+0x1c],0xffff
E806:0011  74 19              jz 0x2c
E806:0013  2A E4              sub ah,ah
E806:0015  C4 7E 06           les di,[bp+0x6]
E806:0018  F7 46 1E FF FF     test word [bp+0x1e],0xffff
E806:001D  C7 46 1E 7A 00     mov word [bp+0x1e],0x7a
E806:0022  74 11              jz 0x35
E806:0024  C7 46 1E 8A 00     mov word [bp+0x1e],0x8a
E806:0029  EB 0A              jmp short 0x35
E806:002B  90                 nop
E806:002C  5E                 pop si
E806:002D  5F                 pop di
E806:002E  8B E5              mov sp,bp
E806:0030  5D                 pop bp
E806:0031  CB                 retf
E806:0032  83 C7 60           add di,byte +0x60
E806:0035  FF 4E 1A           dec word [bp+0x1a]
E806:0038  78 F2              js 0x2c
E806:003A  D0 EC              shr ah,1
E806:003C  72 26              jc 0x64
E806:003E  B4 7F              mov ah,0x7f
E806:0040  C5 76 0E           lds si,[bp+0xe]
E806:0043  8A 34              mov dh,[si]
E806:0045  46                 inc si
E806:0046  89 76 0E           mov [bp+0xe],si
E806:0049  C5 76 16           lds si,[bp+0x16]
E806:004C  8A 14              mov dl,[si]
E806:004E  46                 inc si
E806:004F  89 76 16           mov [bp+0x16],si
E806:0052  F7 C2 FF FF        test dx,0xffff
E806:0056  75 0C              jnz 0x64
E806:0058  81 C7 00 03        add di,0x300
E806:005C  83 6E 1A 08        sub word [bp+0x1a],byte +0x8
E806:0060  78 CA              js 0x2c
E806:0062  EB DC              jmp short 0x40
E806:0064  D1 EA              shr dx,1
E806:0066  73 06              jnc 0x6e
E806:0068  C5 76 12           lds si,[bp+0x12]
E806:006B  FF 66 1E           jmp [bp+0x1e]
E806:006E  F7 C2 80 00        test dx,0x80
E806:0072  74 BE              jz 0x32
E806:0074  C5 76 0A           lds si,[bp+0xa]
E806:0077  FF 66 1E           jmp [bp+0x1e]
E806:007A  8B 5E 1C           mov bx,[bp+0x1c]
E806:007D  4B                 dec bx
E806:007E  8A 00              mov al,[bx+si]
E806:0080  F6 D0              not al
E806:0082  26 20 01           and [es:bx+di],al
E806:0085  4B                 dec bx
E806:0086  7D F6              jnl 0x7e
E806:0088  EB A8              jmp short 0x32
E806:008A  8B 5E 1C           mov bx,[bp+0x1c]
E806:008D  4B                 dec bx
E806:008E  8A 00              mov al,[bx+si]

; =============================================================================
; 6. Trace Plane Waveform Blit & Bounds Calculators (CS=0xE80F)
; =============================================================================
; E80F inline pre-entry bytes (0xe80f0..0xe80f7, 8 bytes)
E80F:0000  26 08 01 4B 7D F8 EB 9A                         ; db
; --- trace_blit_asm     (E80F:0008) — Plot YT waveform points onto Bit Plane ---
E80F:0008  56                 push si
E80F:0009  57                 push di
E80F:000A  55                 push bp
E80F:000B  8B EC              mov bp,sp
E80F:000D  C5 76 0A           lds si,[bp+0xa]
E80F:0010  C4 7E 0E           les di,[bp+0xe]
E80F:0013  F7 46 14 FF FF     test word [bp+0x14],0xffff
E80F:0018  74 6C              jz 0x86
E80F:001A  F7 46 12 FF FF     test word [bp+0x12],0xffff
E80F:001F  74 34              jz 0x55
E80F:0021  B8 60 00           mov ax,0x60
E80F:0024  A9 00 1C           test ax,0x1c00
E80F:0027  75 21              jnz 0x4a
E80F:0029  26 F7 25           mul word [es:di]
E80F:002C  8B D8              mov bx,ax
E80F:002E  26 8B 45 02        mov ax,[es:di+0x2]
E80F:0032  A9 00 1C           test ax,0x1c00
E80F:0035  75 13              jnz 0x4a
E80F:0037  8B C8              mov cx,ax
E80F:0039  25 F8 01           and ax,0x1f8
E80F:003C  C1 E8 03           shr ax,byte 0x3
E80F:003F  03 D8              add bx,ax
E80F:0041  80 E1 07           and cl,0x7
E80F:0044  B0 01              mov al,0x1
E80F:0046  D2 E0              shl al,cl
E80F:0048  08 00              or [bx+si],al
E80F:004A  83 C7 04           add di,byte +0x4
E80F:004D  FF 4E 14           dec word [bp+0x14]
E80F:0050  75 CF              jnz 0x21
E80F:0052  EB 32              jmp short 0x86
E80F:0054  90                 nop
E80F:0055  B8 60 00           mov ax,0x60
E80F:0058  A9 00 1C           test ax,0x1c00
E80F:005B  75 21              jnz 0x7e
E80F:005D  26 F7 25           mul word [es:di]
E80F:0060  8B D8              mov bx,ax
E80F:0062  26 8B 45 02        mov ax,[es:di+0x2]
E80F:0066  A9 00 1C           test ax,0x1c00
E80F:0069  75 13              jnz 0x7e
E80F:006B  8B C8              mov cx,ax
E80F:006D  25 F8 01           and ax,0x1f8
E80F:0070  C1 E8 03           shr ax,byte 0x3
E80F:0073  03 D8              add bx,ax
E80F:0075  80 E1 07           and cl,0x7
E80F:0078  B0 FE              mov al,0xfe
E80F:007A  D2 C0              rol al,cl
E80F:007C  20 00              and [bx+si],al
E80F:007E  83 C7 04           add di,byte +0x4
E80F:0081  FF 4E 14           dec word [bp+0x14]
E80F:0084  75 CF              jnz 0x55
E80F:0086  C9                 leave
E80F:0087  5F                 pop di
E80F:0088  5E                 pop si
E80F:0089  CB                 retf
E80F:008A  01 02              add [bp+si],ax
E80F:008C  04 08              add al,0x8
E80F:008E  10 20              adc [bx+si],ah
E80F:0090  40                 inc ax
E80F:0091  80 FE FD           cmp dh,0xfd
E80F:0094  FB                 sti
E80F:0095  F7 EF              imul di
E80F:0097  DF BF 7F FB        fistp qword [bx-0x481]
E80F:009B  00 E0              add al,ah
E80F:009D  00 C5              add ch,al
E80F:009F  00 AA 00 A2        add [bp+si-0x5e00],ch
E80F:00A3  01 87 01 6C        add [bx+0x6c01],ax
E80F:00A7  01 51 01           add [bx+di+0x1],dx
E80F:00AA  AD                 lodsw
E80F:00AB  A9 00 1C           test ax,0x1c00
E80F:00AE  75 15              jnz 0xc5
E80F:00B0  8B D8              mov bx,ax
E80F:00B2  C1 E8 03           shr ax,byte 0x3
E80F:00B5  24 3F              and al,0x3f
E80F:00B7  81 E3 07 00        and bx,0x7
E80F:00BB  2E 8A A7 8A 00     mov ah,[cs:bx+0x8a]
E80F:00C0  8A D8              mov bl,al
E80F:00C2  26 08 21           or [es:bx+di],ah
E80F:00C5  AD                 lodsw
E80F:00C6  A9 00 1C           test ax,0x1c00
E80F:00C9  75 15              jnz 0xe0
E80F:00CB  8B D8              mov bx,ax
E80F:00CD  C1 E8 03           shr ax,byte 0x3
E80F:00D0  24 3F              and al,0x3f
E80F:00D2  81 E3 07 00        and bx,0x7
E80F:00D6  2E 8A A7 8A 00     mov ah,[cs:bx+0x8a]
E80F:00DB  8A D8              mov bl,al
E80F:00DD  26 08 21           or [es:bx+di],ah
E80F:00E0  AD                 lodsw
E80F:00E1  A9 00 1C           test ax,0x1c00
E80F:00E4  75 15              jnz 0xfb
E80F:00E6  8B D8              mov bx,ax
E80F:00E8  C1 E8 03           shr ax,byte 0x3
E80F:00EB  24 3F              and al,0x3f
E80F:00ED  81 E3 07 00        and bx,0x7
E80F:00F1  2E 8A A7 8A 00     mov ah,[cs:bx+0x8a]
E80F:00F6  8A D8              mov bl,al
E80F:00F8  26 08 21           or [es:bx+di],ah
E80F:00FB  AD                 lodsw
E80F:00FC  A9 00 1C           test ax,0x1c00
E80F:00FF  75 15              jnz 0x116
E80F:0101  8B D8              mov bx,ax
E80F:0103  C1 E8 03           shr ax,byte 0x3
E80F:0106  24 3F              and al,0x3f
E80F:0108  81 E3 07 00        and bx,0x7
E80F:010C  2E 8A A7 8A 00     mov ah,[cs:bx+0x8a]
E80F:0111  8A D8              mov bl,al
E80F:0113  26 08 21           or [es:bx+di],ah
E80F:0116  49                 dec cx
E80F:0117  7C 34              jl 0x14d
E80F:0119  83 C7 60           add di,byte +0x60
E80F:011C  FF E2              jmp dx
; --- trace_erase_asm    (E80F:011E) — Erase YT waveform points from Bit Plane ---
E80F:011E  56                 push si
E80F:011F  57                 push di
E80F:0120  55                 push bp
E80F:0121  8B EC              mov bp,sp
E80F:0123  C4 7E 0A           les di,[bp+0xa]
E80F:0126  C5 76 0E           lds si,[bp+0xe]
E80F:0129  8B 5E 12           mov bx,[bp+0x12]
E80F:012C  4B                 dec bx
E80F:012D  D1 E3              shl bx,1
E80F:012F  8B 4E 16           mov cx,[bp+0x16]
E80F:0132  E3 19              jcxz 0x14d
E80F:0134  83 EF 60           sub di,byte +0x60
E80F:0137  F7 46 14 FF FF     test word [bp+0x14],0xffff
E80F:013C  74 07              jz 0x145
E80F:013E  2E 8B 97 9A 00     mov dx,[cs:bx+0x9a]
E80F:0143  EB D1              jmp short 0x116
E80F:0145  2E 8B 97 A2 00     mov dx,[cs:bx+0xa2]
E80F:014A  EB 71              jmp short 0x1bd
E80F:014C  90                 nop
E80F:014D  C9                 leave
E80F:014E  5F                 pop di
E80F:014F  5E                 pop si
E80F:0150  CB                 retf
E80F:0151  AD                 lodsw
E80F:0152  A9 00 1C           test ax,0x1c00
E80F:0155  75 15              jnz 0x16c
E80F:0157  8B D8              mov bx,ax
E80F:0159  C1 E8 03           shr ax,byte 0x3
E80F:015C  24 3F              and al,0x3f
E80F:015E  81 E3 07 00        and bx,0x7
E80F:0162  2E 8A A7 92 00     mov ah,[cs:bx+0x92]
E80F:0167  8A D8              mov bl,al
E80F:0169  26 20 21           and [es:bx+di],ah
E80F:016C  AD                 lodsw
E80F:016D  A9 00 1C           test ax,0x1c00
E80F:0170  75 15              jnz 0x187
E80F:0172  8B D8              mov bx,ax
E80F:0174  C1 E8 03           shr ax,byte 0x3
E80F:0177  24 3F              and al,0x3f
E80F:0179  81 E3 07 00        and bx,0x7
E80F:017D  2E 8A A7 92 00     mov ah,[cs:bx+0x92]
E80F:0182  8A D8              mov bl,al
E80F:0184  26 20 21           and [es:bx+di],ah
E80F:0187  AD                 lodsw
E80F:0188  A9 00 1C           test ax,0x1c00
E80F:018B  75 15              jnz 0x1a2
E80F:018D  8B D8              mov bx,ax
E80F:018F  C1 E8 03           shr ax,byte 0x3
E80F:0192  24 3F              and al,0x3f
E80F:0194  81 E3 07 00        and bx,0x7
E80F:0198  2E 8A A7 92 00     mov ah,[cs:bx+0x92]
E80F:019D  8A D8              mov bl,al
E80F:019F  26 20 21           and [es:bx+di],ah
E80F:01A2  AD                 lodsw
E80F:01A3  A9 00 1C           test ax,0x1c00
E80F:01A6  75 15              jnz 0x1bd
E80F:01A8  8B D8              mov bx,ax
E80F:01AA  C1 E8 03           shr ax,byte 0x3
E80F:01AD  24 3F              and al,0x3f
E80F:01AF  81 E3 07 00        and bx,0x7
E80F:01B3  2E 8A A7 92 00     mov ah,[cs:bx+0x92]
E80F:01B8  8A D8              mov bl,al
E80F:01BA  26 20 21           and [es:bx+di],ah
E80F:01BD  49                 dec cx
E80F:01BE  7C 8D              jl 0x14d
E80F:01C0  83 C7 60           add di,byte +0x60
E80F:01C3  FF E2              jmp dx
; --- trace_bounds_y_asm (E80F:01C5) — Compute min/max Y bounds of waveform buffer ---
E80F:01C5  56                 push si
E80F:01C6  57                 push di
E80F:01C7  55                 push bp
E80F:01C8  8B EC              mov bp,sp
E80F:01CA  8B 4E 12           mov cx,[bp+0x12]
E80F:01CD  E3 6B              jcxz 0x23a
E80F:01CF  C5 76 0E           lds si,[bp+0xe]
E80F:01D2  C4 7E 0A           les di,[bp+0xa]
E80F:01D5  8C C0              mov ax,es
E80F:01D7  0B C7              or ax,di
E80F:01D9  74 41              jz 0x21c
E80F:01DB  26 8B 1D           mov bx,[es:di]
E80F:01DE  26 8B 55 04        mov dx,[es:di+0x4]
E80F:01E2  BF FF 01           mov di,0x1ff
E80F:01E5  EB 0B              jmp short 0x1f2
E80F:01E7  90                 nop
E80F:01E8  49                 dec cx
E80F:01E9  81 0C 00 10        or word [si],0x1000
E80F:01ED  E3 4B              jcxz 0x23a
E80F:01EF  83 C6 04           add si,byte +0x4
E80F:01F2  8B 04              mov ax,[si]
E80F:01F4  A9 00 1C           test ax,0x1c00
E80F:01F7  75 EF              jnz 0x1e8
E80F:01F9  23 C7              and ax,di
E80F:01FB  89 04              mov [si],ax
E80F:01FD  3B C3              cmp ax,bx
E80F:01FF  7C 10              jl 0x211
E80F:0201  3B C2              cmp ax,dx
E80F:0203  7F 05              jg 0x20a
E80F:0205  E2 E8              loop 0x1ef
E80F:0207  EB 31              jmp short 0x23a
E80F:0209  90                 nop
E80F:020A  8B D0              mov dx,ax
E80F:020C  E2 E1              loop 0x1ef
E80F:020E  EB 2A              jmp short 0x23a
E80F:0210  90                 nop
E80F:0211  8B D8              mov bx,ax
E80F:0213  3B DA              cmp bx,dx
E80F:0215  7F F3              jg 0x20a
E80F:0217  E2 D6              loop 0x1ef
E80F:0219  EB 1F              jmp short 0x23a
E80F:021B  90                 nop
E80F:021C  B8 00 1C           mov ax,0x1c00
E80F:021F  BB 04 00           mov bx,0x4
E80F:0222  BA FF 11           mov dx,0x11ff
E80F:0225  EB 06              jmp short 0x22d
E80F:0227  90                 nop
E80F:0228  09 04              or [si],ax
E80F:022A  49                 dec cx
E80F:022B  E3 15              jcxz 0x242
E80F:022D  85 04              test [si],ax
E80F:022F  75 F7              jnz 0x228
E80F:0231  21 14              and [si],dx
E80F:0233  03 F3              add si,bx
E80F:0235  E2 F6              loop 0x22d
E80F:0237  EB 09              jmp short 0x242
E80F:0239  90                 nop
E80F:023A  C5 76 0A           lds si,[bp+0xa]
E80F:023D  89 1C              mov [si],bx
E80F:023F  89 54 04           mov [si+0x4],dx
E80F:0242  C9                 leave
E80F:0243  5F                 pop di
E80F:0244  5E                 pop si
E80F:0245  CB                 retf
; --- trace_bounds_x_asm (E80F:0246) — Compute min/max X bounds of waveform buffer ---
E80F:0246  56                 push si
E80F:0247  57                 push di
E80F:0248  55                 push bp
E80F:0249  8B EC              mov bp,sp
E80F:024B  8B 4E 12           mov cx,[bp+0x12]
E80F:024E  E3 73              jcxz 0x2c3
E80F:0250  C5 76 0E           lds si,[bp+0xe]
E80F:0253  C4 7E 0A           les di,[bp+0xa]
E80F:0256  8C C0              mov ax,es
E80F:0258  0B C7              or ax,di
E80F:025A  74 43              jz 0x29f
E80F:025C  26 8B 1D           mov bx,[es:di]
E80F:025F  26 8B 55 04        mov dx,[es:di+0x4]
E80F:0263  BF FF 01           mov di,0x1ff
E80F:0266  EB 0B              jmp short 0x273
E80F:0268  90                 nop
E80F:0269  49                 dec cx
E80F:026A  81 0C 00 10        or word [si],0x1000
E80F:026E  E3 53              jcxz 0x2c3
E80F:0270  83 C6 04           add si,byte +0x4
E80F:0273  8B 04              mov ax,[si]
E80F:0275  A9 00 1C           test ax,0x1c00
E80F:0278  75 EF              jnz 0x269
E80F:027A  D1 E0              shl ax,1
E80F:027C  23 C7              and ax,di
E80F:027E  89 04              mov [si],ax
E80F:0280  3B C3              cmp ax,bx
E80F:0282  7C 10              jl 0x294
E80F:0284  3B C2              cmp ax,dx
E80F:0286  7F 05              jg 0x28d
E80F:0288  E2 E6              loop 0x270
E80F:028A  EB 37              jmp short 0x2c3
E80F:028C  90                 nop
E80F:028D  8B D0              mov dx,ax
E80F:028F  E2 DF              loop 0x270
E80F:0291  EB 30              jmp short 0x2c3
E80F:0293  90                 nop
E80F:0294  8B D8              mov bx,ax
E80F:0296  3B DA              cmp bx,dx
E80F:0298  7F F3              jg 0x28d
E80F:029A  E2 D4              loop 0x270
E80F:029C  EB 25              jmp short 0x2c3
E80F:029E  90                 nop
E80F:029F  BF FF 01           mov di,0x1ff
E80F:02A2  BA 00 1C           mov dx,0x1c00
E80F:02A5  BB 04 00           mov bx,0x4
E80F:02A8  EB 08              jmp short 0x2b2
E80F:02AA  90                 nop
E80F:02AB  09 14              or [si],dx
E80F:02AD  49                 dec cx
E80F:02AE  E3 13              jcxz 0x2c3
E80F:02B0  03 F3              add si,bx
E80F:02B2  8B 04              mov ax,[si]
E80F:02B4  85 C2              test dx,ax
E80F:02B6  75 F3              jnz 0x2ab
E80F:02B8  D1 E0              shl ax,1
E80F:02BA  23 C7              and ax,di
E80F:02BC  89 04              mov [si],ax
E80F:02BE  E2 F0              loop 0x2b0
E80F:02C0  EB 09              jmp short 0x2cb
E80F:02C2  90                 nop
E80F:02C3  C5 76 0A           lds si,[bp+0xa]
E80F:02C6  89 1C              mov [si],bx
E80F:02C8  89 54 04           mov [si+0x4],dx
E80F:02CB  C9                 leave
E80F:02CC  5F                 pop di
E80F:02CD  5E                 pop si
E80F:02CE  CB                 retf
; --- trace_helper_02cf  (E80F:02CF) — Trace helper ---
E80F:02CF  56                 push si
E80F:02D0  57                 push di
E80F:02D1  55                 push bp
E80F:02D2  8B EC              mov bp,sp
E80F:02D4  2B D2              sub dx,dx
E80F:02D6  B8 00 02           mov ax,0x200
E80F:02D9  8B 5E 12           mov bx,[bp+0x12]
E80F:02DC  F7 F3              div bx
E80F:02DE  8B C8              mov cx,ax
E80F:02E0  41                 inc cx
E80F:02E1  4B                 dec bx
E80F:02E2  C1 E3 02           shl bx,byte 0x2
E80F:02E5  FC                 cld
E80F:02E6  C5 76 0E           lds si,[bp+0xe]
E80F:02E9  C4 7E 0A           les di,[bp+0xa]
E80F:02EC  A5                 movsw
E80F:02ED  A5                 movsw
E80F:02EE  03 FB              add di,bx
E80F:02F0  E2 FA              loop 0x2ec
E80F:02F2  C9                 leave
E80F:02F3  5F                 pop di
E80F:02F4  5E                 pop si
E80F:02F5  CB                 retf
; --- trace_helper_02f6  (E80F:02F6) — Trace helper ---
E80F:02F6  56                 push si
E80F:02F7  57                 push di
E80F:02F8  55                 push bp
E80F:02F9  8B EC              mov bp,sp
E80F:02FB  2B D2              sub dx,dx
E80F:02FD  B8 00 02           mov ax,0x200
E80F:0300  8B 5E 12           mov bx,[bp+0x12]
E80F:0303  F7 F3              div bx
E80F:0305  8B C8              mov cx,ax
E80F:0307  41                 inc cx
E80F:0308  4B                 dec bx
E80F:0309  D1 E3              shl bx,1
E80F:030B  FC                 cld
E80F:030C  C5 76 0E           lds si,[bp+0xe]
E80F:030F  C4 7E 0A           les di,[bp+0xa]
E80F:0312  A5                 movsw
E80F:0313  03 FB              add di,bx
E80F:0315  E2 FB              loop 0x312
E80F:0317  C9                 leave
E80F:0318  5F                 pop di
E80F:0319  5E                 pop si
E80F:031A  CB                 retf
E80F:031B  FF                 .byte 0xff
E80F:031C  FF                 .byte 0xff
E80F:031D  FF                 .byte 0xff
E80F:031E  FF                 .byte 0xff
E80F:031F  FF                 .byte 0xff

