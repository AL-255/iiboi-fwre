; =============================================================================
; Tektronix 11801 Executive Processor (EXP - Intel 80286 Real Mode)
; Hunter & Ready VRTX/86,88 Rev. 3.04 Real-Time Operating System Kernel
;
; Segment F37B (phys 0xF37B0..0xF47DF, 4,144 bytes):
;   F37B:0000..003F : VRTX/86 entry jmp (EB 3E) & version/config header
;   F37B:0040..0F76 : Complete VRTX/86 kernel (INT 79h dispatcher, scheduler,
;                     TCB/QCB/ECB/partition/timer/char-IO & all 34 syscalls)
;   F37B:0F77..0FA7 : Copyright "(c) 1985 Hunter & Ready, Inc."
;   F37B:0FA8..1027 : 64-entry 16-bit syscall dispatch jump table
;   F37B:1028..102F : 8-byte 0xFF alignment padding
;
; Byte-exact disassembly verified against firmware/exp_bank0_80286.bin.
; =============================================================================

; -----------------------------------------------------------------------------
; vrtx_syscall_entry (F37B:0000, phys 0xF37B0) -- Hunter & Ready VRTX/86,88 Rev. 3.04 kernel entry point (INT 0x79)
; -----------------------------------------------------------------------------
vrtx_syscall_entry:
F37B:0000  EB 3E                    jmp 0x40
; --- Data: VRTX/86 Rev 3.04 header & version block (F37B:0002..F37B:003F) ---
F37B:0002  00 00 00 00 00 00 00 00  db 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00  ; ........
F37B:000A  00 00 00 00 00 00 00 00  db 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00  ; ........
F37B:0012  00 00 00 00 00 00 00 00  db 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00  ; ........
F37B:001A  00 00 00 00 00 00 00 00  db 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00  ; ........
F37B:0022  00 02 00 00 03 04 00 00  db 0x00,0x02,0x00,0x00,0x03,0x04,0x00,0x00  ; ........
F37B:002A  14 11 95 08 60 03 50 00  db 0x14,0x11,0x95,0x08,0x60,0x03,0x50,0x00  ; ....`.P.
F37B:0032  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
F37B:003A  FF FF FF FF FF FF        db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ......

; -----------------------------------------------------------------------------
; vrtx_ui_enter (F37B:0040, phys 0xF37F0) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_ui_enter:
F37B:0040  3D 16 00                 cmp ax, 0x16
F37B:0043  75 67                    jne 0xac
F37B:0045  06                       push es
F37B:0046  57                       push di
F37B:0047  2E C4 3E 22 00           les di, ptr cs:[0x22]
F37B:004C  26 C4 3D                 les di, ptr es:[di]
F37B:004F  26 8E 05                 mov es, word ptr es:[di]
F37B:0052  2B FF                    sub di, di
F37B:0054  26 FE 45 14              inc byte ptr es:[di + 0x14]
F37B:0058  26 80 BD D6 00 01        cmp byte ptr es:[di + 0xd6], 1
F37B:005E  75 46                    jne 0xa6
F37B:0060  26 FE 85 CD 00           inc byte ptr es:[di + 0xcd]
F37B:0065  26 80 BD CD 00 01        cmp byte ptr es:[di + 0xcd], 1
F37B:006B  77 39                    ja 0xa6
F37B:006D  1E                       push ds
F37B:006E  56                       push si
F37B:006F  8C D0                    mov ax, ss
F37B:0071  8E D8                    mov ds, ax
F37B:0073  8B F4                    mov si, sp
F37B:0075  83 C6 10                 add si, 0x10
F37B:0078  26 8C 95 CE 00           mov word ptr es:[di + 0xce], ss
F37B:007D  26 89 B5 D0 00           mov word ptr es:[di + 0xd0], si
F37B:0082  26 8B 85 D2 00           mov ax, word ptr es:[di + 0xd2]
F37B:0087  26 8B BD D4 00           mov di, word ptr es:[di + 0xd4]
F37B:008C  8E C0                    mov es, ax
F37B:008E  83 EE 02                 sub si, 2
F37B:0091  8B C1                    mov ax, cx
F37B:0093  B9 08 00                 mov cx, 8
F37B:0096  FD                       std
F37B:0097  F3 A5                    rep movsw word ptr es:[di], word ptr [si]
F37B:0099  8B C8                    mov cx, ax
F37B:009B  8C C0                    mov ax, es
F37B:009D  8E D0                    mov ss, ax
F37B:009F  83 C7 02                 add di, 2
F37B:00A2  8B E7                    mov sp, di
F37B:00A4  5E                       pop si
F37B:00A5  1F                       pop ds
F37B:00A6  5F                       pop di
F37B:00A7  07                       pop es
F37B:00A8  2B C0                    sub ax, ax
F37B:00AA  CF                       iret
F37B:00AB  90                       nop

; -----------------------------------------------------------------------------
; vrtx_ui_exit (F37B:00AC, phys 0xF385C) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_ui_exit:
F37B:00AC  3D 11 00                 cmp ax, 0x11
F37B:00AF  75 67                    jne 0x118
F37B:00B1  83 C4 06                 add sp, 6
F37B:00B4  58                       pop ax
F37B:00B5  1E                       push ds
F37B:00B6  57                       push di
F37B:00B7  56                       push si
F37B:00B8  2E C5 36 22 00           lds si, ptr cs:[0x22]
F37B:00BD  C5 34                    lds si, ptr [si]
F37B:00BF  8E 1C                    mov ds, word ptr [si]
F37B:00C1  2B F6                    sub si, si
F37B:00C3  80 BC D6 00 01           cmp byte ptr [si + 0xd6], 1
F37B:00C8  75 48                    jne 0x112
F37B:00CA  FE 8C CD 00              dec byte ptr [si + 0xcd]
F37B:00CE  80 BC CD 00 00           cmp byte ptr [si + 0xcd], 0
F37B:00D3  77 3D                    ja 0x112
F37B:00D5  06                       push es
F37B:00D6  50                       push ax
F37B:00D7  55                       push bp
F37B:00D8  1E                       push ds
F37B:00D9  8B EC                    mov bp, sp
F37B:00DB  83 C5 0C                 add bp, 0xc
F37B:00DE  8C 94 D2 00              mov word ptr [si + 0xd2], ss
F37B:00E2  89 AC D4 00              mov word ptr [si + 0xd4], bp
F37B:00E6  8B 84 CE 00              mov ax, word ptr [si + 0xce]
F37B:00EA  8B BC D0 00              mov di, word ptr [si + 0xd0]
F37B:00EE  83 EF 02                 sub di, 2
F37B:00F1  8E C0                    mov es, ax
F37B:00F3  8B F5                    mov si, bp
F37B:00F5  8C D0                    mov ax, ss
F37B:00F7  8E D8                    mov ds, ax
F37B:00F9  8B C1                    mov ax, cx
F37B:00FB  B9 07 00                 mov cx, 7
F37B:00FE  FD                       std
F37B:00FF  F3 A5                    rep movsw word ptr es:[di], word ptr [si]
F37B:0101  8B C8                    mov cx, ax
F37B:0103  8C C0                    mov ax, es
F37B:0105  8E D0                    mov ss, ax
F37B:0107  83 C7 02                 add di, 2
F37B:010A  8B E7                    mov sp, di
F37B:010C  1F                       pop ds
F37B:010D  5D                       pop bp
F37B:010E  58                       pop ax
F37B:010F  07                       pop es
F37B:0110  2B F6                    sub si, si
F37B:0112  55                       push bp
F37B:0113  53                       push bx
F37B:0114  8B EC                    mov bp, sp
F37B:0116  EB 32                    jmp 0x14a
F37B:0118  1E                       push ds
F37B:0119  57                       push di
F37B:011A  56                       push si
F37B:011B  55                       push bp
F37B:011C  53                       push bx
F37B:011D  2E C5 36 22 00           lds si, ptr cs:[0x22]
F37B:0122  C5 34                    lds si, ptr [si]
F37B:0124  80 FC 00                 cmp ah, 0
F37B:0127  74 03                    je 0x12c
F37B:0129  E9 C4 00                 jmp 0x1f0
F37B:012C  8E 1C                    mov ds, word ptr [si]
F37B:012E  2B F6                    sub si, si
F37B:0130  FE 44 14                 inc byte ptr [si + 0x14]
F37B:0133  8B EC                    mov bp, sp
F37B:0135  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0138  9D                       popf
F37B:0139  8B D8                    mov bx, ax
F37B:013B  D0 E3                    shl bl, 1
F37B:013D  72 07                    jb 0x146
F37B:013F  70 05                    jo 0x146
F37B:0141  2E FF A7 A8 0F           jmp word ptr cs:[bx + 0xfa8]
F37B:0146  B8 09 00                 mov ax, 9
F37B:0149  90                       nop
F37B:014A  FA                       cli
F37B:014B  80 7C 14 00              cmp byte ptr [si + 0x14], 0
F37B:014F  75 06                    jne 0x157
F37B:0151  83 7C 1A 00              cmp word ptr [si + 0x1a], 0
F37B:0155  75 09                    jne 0x160
F37B:0157  FE 4C 14                 dec byte ptr [si + 0x14]
F37B:015A  5B                       pop bx
F37B:015B  5D                       pop bp
F37B:015C  5E                       pop si
F37B:015D  5F                       pop di
F37B:015E  1F                       pop ds
F37B:015F  CF                       iret
F37B:0160  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:0163  E8 32 0D                 call 0xe98
F37B:0166  C7 44 1A 00 00           mov word ptr [si + 0x1a], 0
F37B:016B  8B EC                    mov bp, sp
F37B:016D  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0170  9D                       popf
F37B:0171  8D 3C                    lea di, [si]
F37B:0173  8B 3D                    mov di, word ptr [di]
F37B:0175  83 FF 00                 cmp di, 0
F37B:0178  74 68                    je 0x1e2
F37B:017A  83 7D 0A 00              cmp word ptr [di + 0xa], 0
F37B:017E  75 F3                    jne 0x173
F37B:0180  FA                       cli
F37B:0181  83 7C 1A 00              cmp word ptr [si + 0x1a], 0
F37B:0185  75 DF                    jne 0x166
F37B:0187  8B 5C 12                 mov bx, word ptr [si + 0x12]
F37B:018A  89 7C 12                 mov word ptr [si + 0x12], di
F37B:018D  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0190  9D                       popf
F37B:0191  80 7F 20 00              cmp byte ptr [bx + 0x20], 0
F37B:0195  75 41                    jne 0x1d8
F37B:0197  3B DF                    cmp bx, di
F37B:0199  74 39                    je 0x1d4
F37B:019B  89 47 0C                 mov word ptr [bx + 0xc], ax
F37B:019E  89 4F 10                 mov word ptr [bx + 0x10], cx
F37B:01A1  89 57 12                 mov word ptr [bx + 0x12], dx
F37B:01A4  8F 47 0E                 pop word ptr [bx + 0xe]
F37B:01A7  8C 47 14                 mov word ptr [bx + 0x14], es
F37B:01AA  89 67 18                 mov word ptr [bx + 0x18], sp
F37B:01AD  8C 57 16                 mov word ptr [bx + 0x16], ss
F37B:01B0  80 BC BB 00 01           cmp byte ptr [si + 0xbb], 1
F37B:01B5  75 08                    jne 0x1bf
F37B:01B7  87 F3                    xchg bx, si
F37B:01B9  FF 9F C4 00              lcall [bx + 0xc4]
F37B:01BD  87 DE                    xchg si, bx
F37B:01BF  8E 55 16                 mov ss, word ptr [di + 0x16]
F37B:01C2  8B 65 18                 mov sp, word ptr [di + 0x18]
F37B:01C5  8E 45 14                 mov es, word ptr [di + 0x14]
F37B:01C8  FF 75 0E                 push word ptr [di + 0xe]
F37B:01CB  8B 45 0C                 mov ax, word ptr [di + 0xc]
F37B:01CE  8B 4D 10                 mov cx, word ptr [di + 0x10]
F37B:01D1  8B 55 12                 mov dx, word ptr [di + 0x12]
F37B:01D4  FA                       cli
F37B:01D5  E9 79 FF                 jmp 0x151
F37B:01D8  C6 47 20 00              mov byte ptr [bx + 0x20], 0
F37B:01DC  3B DF                    cmp bx, di
F37B:01DE  75 C4                    jne 0x1a4
F37B:01E0  EB E9                    jmp 0x1cb
F37B:01E2  FA                       cli
F37B:01E3  83 7C 1A 00              cmp word ptr [si + 0x1a], 0
F37B:01E7  74 03                    je 0x1ec
F37B:01E9  E9 7A FF                 jmp 0x166
F37B:01EC  FB                       sti
F37B:01ED  EB F3                    jmp 0x1e2
F37B:01EF  90                       nop
F37B:01F0  8B EC                    mov bp, sp
F37B:01F2  FF 76 0E                 push word ptr [bp + 0xe]
F37B:01F5  9D                       popf
F37B:01F6  06                       push es
F37B:01F7  C5 74 28                 lds si, ptr [si + 0x28]
F37B:01FA  8C DB                    mov bx, ds
F37B:01FC  3B DE                    cmp bx, si
F37B:01FE  75 05                    jne 0x205
F37B:0200  83 FB 00                 cmp bx, 0
F37B:0203  74 5F                    je 0x264
F37B:0205  80 FC 00                 cmp ah, 0
F37B:0208  7C 4A                    jl 0x254
F37B:020A  3A 24                    cmp ah, byte ptr [si]
F37B:020C  7F 51                    jg 0x25f
F37B:020E  2A FF                    sub bh, bh
F37B:0210  8A DC                    mov bl, ah
F37B:0212  03 DB                    add bx, bx
F37B:0214  03 DB                    add bx, bx
F37B:0216  03 DB                    add bx, bx
F37B:0218  03 F3                    add si, bx
F37B:021A  C4 3C                    les di, ptr [si]
F37B:021C  8C C3                    mov bx, es
F37B:021E  3B DF                    cmp bx, di
F37B:0220  75 05                    jne 0x227
F37B:0222  83 FF 00                 cmp di, 0
F37B:0225  74 38                    je 0x25f
F37B:0227  26 38 45 40              cmp byte ptr es:[di + 0x40], al
F37B:022B  72 3C                    jb 0x269
F37B:022D  C5 74 04                 lds si, ptr [si + 4]
F37B:0230  2A FF                    sub bh, bh
F37B:0232  8A D8                    mov bl, al
F37B:0234  03 DB                    add bx, bx
F37B:0236  03 DB                    add bx, bx
F37B:0238  26 8B 7F 50              mov di, word ptr es:[bx + 0x50]
F37B:023C  83 FF 00                 cmp di, 0
F37B:023F  74 28                    je 0x269
F37B:0241  BB 72 02                 mov bx, 0x272
F37B:0244  90                       nop
F37B:0245  0E                       push cs
F37B:0246  53                       push bx
F37B:0247  8B EC                    mov bp, sp
F37B:0249  06                       push es
F37B:024A  57                       push di
F37B:024B  8B 5E 04                 mov bx, word ptr [bp + 4]
F37B:024E  8E C3                    mov es, bx
F37B:0250  8B 5E 06                 mov bx, word ptr [bp + 6]
F37B:0253  CB                       retf
F37B:0254  8A FC                    mov bh, ah
F37B:0256  F6 DF                    neg bh
F37B:0258  3A 7C 01                 cmp bh, byte ptr [si + 1]
F37B:025B  B7 FF                    mov bh, 0xff
F37B:025D  7D B1                    jge 0x210
F37B:025F  B0 21                    mov al, 0x21
F37B:0261  EB 08                    jmp 0x26b
F37B:0263  90                       nop
F37B:0264  B0 20                    mov al, 0x20
F37B:0266  EB 03                    jmp 0x26b
F37B:0268  90                       nop
F37B:0269  B0 22                    mov al, 0x22
F37B:026B  2A E4                    sub ah, ah
F37B:026D  07                       pop es
F37B:026E  5B                       pop bx
F37B:026F  EB 04                    jmp 0x275
F37B:0271  90                       nop
F37B:0272  83 C4 04                 add sp, 4
F37B:0275  5D                       pop bp
F37B:0276  5E                       pop si
F37B:0277  5F                       pop di
F37B:0278  1F                       pop ds
F37B:0279  CF                       iret

; -----------------------------------------------------------------------------
; vrtx_sc_tcreate (F37B:027A, phys 0xF3A2A) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tcreate:
F37B:027A  52                       push dx
F37B:027B  06                       push es
F37B:027C  50                       push ax
F37B:027D  80 F9 00                 cmp cl, 0
F37B:0280  74 13                    je 0x295
F37B:0282  B8 01 00                 mov ax, 1
F37B:0285  8B 1C                    mov bx, word ptr [si]
F37B:0287  83 FB 00                 cmp bx, 0
F37B:028A  74 09                    je 0x295
F37B:028C  3A 4F 09                 cmp cl, byte ptr [bx + 9]
F37B:028F  74 16                    je 0x2a7
F37B:0291  8B 1F                    mov bx, word ptr [bx]
F37B:0293  EB F2                    jmp 0x287
F37B:0295  B8 02 00                 mov ax, 2
F37B:0298  8B 7C 02                 mov di, word ptr [si + 2]
F37B:029B  83 FF 00                 cmp di, 0
F37B:029E  74 07                    je 0x2a7
F37B:02A0  8B 1D                    mov bx, word ptr [di]
F37B:02A2  89 5C 02                 mov word ptr [si + 2], bx
F37B:02A5  EB 06                    jmp 0x2ad
F37B:02A7  83 C4 02                 add sp, 2
F37B:02AA  E9 AA 00                 jmp 0x357
F37B:02AD  C7 45 02 00 00           mov word ptr [di + 2], 0
F37B:02B2  C7 45 0A 00 00           mov word ptr [di + 0xa], 0
F37B:02B7  88 6D 08                 mov byte ptr [di + 8], ch
F37B:02BA  88 4D 09                 mov byte ptr [di + 9], cl
F37B:02BD  8C 45 1A                 mov word ptr [di + 0x1a], es
F37B:02C0  C7 45 20 00 00           mov word ptr [di + 0x20], 0
F37B:02C5  8F 45 0C                 pop word ptr [di + 0xc]
F37B:02C8  89 7D 0E                 mov word ptr [di + 0xe], di
F37B:02CB  8C 5D 14                 mov word ptr [di + 0x14], ds
F37B:02CE  89 4D 10                 mov word ptr [di + 0x10], cx
F37B:02D1  89 55 12                 mov word ptr [di + 0x12], dx
F37B:02D4  8B 5C 12                 mov bx, word ptr [si + 0x12]
F37B:02D7  C4 5F 04                 les bx, ptr [bx + 4]
F37B:02DA  89 5D 04                 mov word ptr [di + 4], bx
F37B:02DD  8C 45 06                 mov word ptr [di + 6], es
F37B:02E0  8B 55 1A                 mov dx, word ptr [di + 0x1a]
F37B:02E3  C4 5D 1C                 les bx, ptr [di + 0x1c]
F37B:02E6  8C 45 16                 mov word ptr [di + 0x16], es
F37B:02E9  89 5D 18                 mov word ptr [di + 0x18], bx
F37B:02EC  83 45 18 02              add word ptr [di + 0x18], 2
F37B:02F0  26 89 57 0C              mov word ptr es:[bx + 0xc], dx
F37B:02F4  8B 56 00                 mov dx, word ptr [bp]
F37B:02F7  26 89 57 0A              mov word ptr es:[bx + 0xa], dx
F37B:02FB  26 C7 47 0E 00 02        mov word ptr es:[bx + 0xe], 0x200
F37B:0301  8B 55 0E                 mov dx, word ptr [di + 0xe]
F37B:0304  26 89 17                 mov word ptr es:[bx], dx
F37B:0307  8B 56 02                 mov dx, word ptr [bp + 2]
F37B:030A  26 89 57 02              mov word ptr es:[bx + 2], dx
F37B:030E  8B 56 04                 mov dx, word ptr [bp + 4]
F37B:0311  26 89 57 04              mov word ptr es:[bx + 4], dx
F37B:0315  8B 56 06                 mov dx, word ptr [bp + 6]
F37B:0318  26 89 57 06              mov word ptr es:[bx + 6], dx
F37B:031C  8B 56 08                 mov dx, word ptr [bp + 8]
F37B:031F  26 89 57 08              mov word ptr es:[bx + 8], dx
F37B:0323  80 BC B9 00 01           cmp byte ptr [si + 0xb9], 1
F37B:0328  75 0B                    jne 0x335
F37B:032A  8B 5C 12                 mov bx, word ptr [si + 0x12]
F37B:032D  87 F3                    xchg bx, si
F37B:032F  FF 9F BC 00              lcall [bx + 0xbc]
F37B:0333  87 DE                    xchg si, bx
F37B:0335  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0338  FA                       cli
F37B:0339  8B D7                    mov dx, di
F37B:033B  8D 1C                    lea bx, [si]
F37B:033D  8B FB                    mov di, bx
F37B:033F  8B 1D                    mov bx, word ptr [di]
F37B:0341  83 FB 00                 cmp bx, 0
F37B:0344  74 05                    je 0x34b
F37B:0346  3A 6F 08                 cmp ch, byte ptr [bx + 8]
F37B:0349  77 F2                    ja 0x33d
F37B:034B  89 15                    mov word ptr [di], dx
F37B:034D  8B FA                    mov di, dx
F37B:034F  89 1D                    mov word ptr [di], bx
F37B:0351  9D                       popf
F37B:0352  2B C0                    sub ax, ax
F37B:0354  E8 D6 0B                 call 0xf2d
F37B:0357  07                       pop es
F37B:0358  5A                       pop dx
F37B:0359  E9 EE FD                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_tdelete (F37B:035C, phys 0xF3B0C) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tdelete:
F37B:035C  52                       push dx
F37B:035D  E8 84 0A                 call 0xde4
F37B:0360  EB 1D                    jmp 0x37f
F37B:0362  EB 05                    jmp 0x369
F37B:0364  E8 21 00                 call 0x388
F37B:0367  EB 13                    jmp 0x37c
F37B:0369  83 FF 00                 cmp di, 0
F37B:036C  74 0E                    je 0x37c
F37B:036E  3A 4D 08                 cmp cl, byte ptr [di + 8]
F37B:0371  75 09                    jne 0x37c
F37B:0373  53                       push bx
F37B:0374  E8 11 00                 call 0x388
F37B:0377  5B                       pop bx
F37B:0378  8B 3F                    mov di, word ptr [bx]
F37B:037A  EB ED                    jmp 0x369
F37B:037C  E8 C3 0B                 call 0xf42
F37B:037F  5A                       pop dx
F37B:0380  FA                       cli
F37B:0381  C6 44 15 00              mov byte ptr [si + 0x15], 0
F37B:0385  E9 C2 FD                 jmp 0x14a
F37B:0388  FF 76 0E                 push word ptr [bp + 0xe]
F37B:038B  FA                       cli
F37B:038C  8B 15                    mov dx, word ptr [di]
F37B:038E  89 17                    mov word ptr [bx], dx
F37B:0390  8B 54 02                 mov dx, word ptr [si + 2]
F37B:0393  89 7C 02                 mov word ptr [si + 2], di
F37B:0396  89 15                    mov word ptr [di], dx
F37B:0398  8A 55 0A                 mov dl, byte ptr [di + 0xa]
F37B:039B  F6 C2 7C                 test dl, 0x7c
F37B:039E  74 3A                    je 0x3da
F37B:03A0  F6 C2 40                 test dl, 0x40
F37B:03A3  74 0B                    je 0x3b0
F37B:03A5  8B 7D 26                 mov di, word ptr [di + 0x26]
F37B:03A8  E8 2C 0A                 call 0xdd7
F37B:03AB  8B 7C 02                 mov di, word ptr [si + 2]
F37B:03AE  EB 27                    jmp 0x3d7
F37B:03B0  F6 C2 04                 test dl, 4
F37B:03B3  74 08                    je 0x3bd
F37B:03B5  8D 54 04                 lea dx, [si + 4]
F37B:03B8  E8 5D 0B                 call 0xf18
F37B:03BB  EB 1D                    jmp 0x3da
F37B:03BD  F6 C2 08                 test dl, 8
F37B:03C0  74 08                    je 0x3ca
F37B:03C2  8D 54 06                 lea dx, [si + 6]
F37B:03C5  E8 50 0B                 call 0xf18
F37B:03C8  EB 10                    jmp 0x3da
F37B:03CA  F6 C2 10                 test dl, 0x10
F37B:03CD  74 08                    je 0x3d7
F37B:03CF  C7 84 B6 00 00 00        mov word ptr [si + 0xb6], 0
F37B:03D5  EB 03                    jmp 0x3da
F37B:03D7  E8 09 0B                 call 0xee3
F37B:03DA  80 4D 0A 80              or byte ptr [di + 0xa], 0x80
F37B:03DE  9D                       popf
F37B:03DF  80 BC BA 00 01           cmp byte ptr [si + 0xba], 1
F37B:03E4  75 0B                    jne 0x3f1
F37B:03E6  8B 5C 12                 mov bx, word ptr [si + 0x12]
F37B:03E9  87 F3                    xchg bx, si
F37B:03EB  FF 9F C0 00              lcall [bx + 0xc0]
F37B:03EF  87 DE                    xchg si, bx
F37B:03F1  C3                       ret

; -----------------------------------------------------------------------------
; vrtx_sc_tsuspend (F37B:03F2, phys 0xF3BA2) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tsuspend:
F37B:03F2  E8 EF 09                 call 0xde4
F37B:03F5  EB 24                    jmp 0x41b
F37B:03F7  EB 0D                    jmp 0x406
F37B:03F9  80 4D 0A 01              or byte ptr [di + 0xa], 1
F37B:03FD  FA                       cli
F37B:03FE  E8 97 0A                 call 0xe98
F37B:0401  FF 4C 1A                 dec word ptr [si + 0x1a]
F37B:0404  EB 12                    jmp 0x418
F37B:0406  83 FF 00                 cmp di, 0
F37B:0409  74 0D                    je 0x418
F37B:040B  3A 4D 08                 cmp cl, byte ptr [di + 8]
F37B:040E  75 08                    jne 0x418
F37B:0410  80 4D 0A 01              or byte ptr [di + 0xa], 1
F37B:0414  8B 3D                    mov di, word ptr [di]
F37B:0416  EB EE                    jmp 0x406
F37B:0418  E8 27 0B                 call 0xf42
F37B:041B  E9 2C FD                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_tresume (F37B:041E, phys 0xF3BCE) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tresume:
F37B:041E  E8 C3 09                 call 0xde4
F37B:0421  EB 1A                    jmp 0x43d
F37B:0423  EB 06                    jmp 0x42b
F37B:0425  80 65 0A FE              and byte ptr [di + 0xa], 0xfe
F37B:0429  EB 12                    jmp 0x43d
F37B:042B  83 FF 00                 cmp di, 0
F37B:042E  74 0D                    je 0x43d
F37B:0430  3A 4D 08                 cmp cl, byte ptr [di + 8]
F37B:0433  75 08                    jne 0x43d
F37B:0435  80 65 0A FE              and byte ptr [di + 0xa], 0xfe
F37B:0439  8B 3D                    mov di, word ptr [di]
F37B:043B  EB EE                    jmp 0x42b
F37B:043D  E9 0A FD                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_tpriority (F37B:0440, phys 0xF3BF0) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tpriority:
F37B:0440  E8 A1 09                 call 0xde4
F37B:0443  EB 22                    jmp 0x467
F37B:0445  EB 23                    jmp 0x46a
F37B:0447  88 55 08                 mov byte ptr [di + 8], dl
F37B:044A  8B 2D                    mov bp, word ptr [di]
F37B:044C  FA                       cli
F37B:044D  89 2F                    mov word ptr [bx], bp
F37B:044F  8D 2C                    lea bp, [si]
F37B:0451  8B DD                    mov bx, bp
F37B:0453  8B 2F                    mov bp, word ptr [bx]
F37B:0455  83 FD 00                 cmp bp, 0
F37B:0458  74 06                    je 0x460
F37B:045A  3E 3A 56 08              cmp dl, byte ptr ds:[bp + 8]
F37B:045E  77 F1                    ja 0x451
F37B:0460  89 3F                    mov word ptr [bx], di
F37B:0462  89 2D                    mov word ptr [di], bp
F37B:0464  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:0467  E9 E0 FC                 jmp 0x14a
F37B:046A  B8 01 00                 mov ax, 1
F37B:046D  EB F8                    jmp 0x467

; -----------------------------------------------------------------------------
; vrtx_sc_tinquiry (F37B:046F, phys 0xF3C1F) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tinquiry:
F37B:046F  E8 72 09                 call 0xde4
F37B:0472  EB 23                    jmp 0x497
F37B:0474  EB 24                    jmp 0x49a
F37B:0476  8A 4D 09                 mov cl, byte ptr [di + 9]
F37B:0479  8A 6D 08                 mov ch, byte ptr [di + 8]
F37B:047C  8B 55 0A                 mov dx, word ptr [di + 0xa]
F37B:047F  8C DB                    mov bx, ds
F37B:0481  8E C3                    mov es, bx
F37B:0483  8B DF                    mov bx, di
F37B:0485  8B EC                    mov bp, sp
F37B:0487  89 5E 00                 mov word ptr [bp], bx
F37B:048A  8B 5C 12                 mov bx, word ptr [si + 0x12]
F37B:048D  8A 7F 08                 mov bh, byte ptr [bx + 8]
F37B:0490  3A FD                    cmp bh, ch
F37B:0492  77 03                    ja 0x497
F37B:0494  FF 4C 1A                 dec word ptr [si + 0x1a]
F37B:0497  E9 B0 FC                 jmp 0x14a
F37B:049A  B8 01 00                 mov ax, 1
F37B:049D  EB F8                    jmp 0x497

; -----------------------------------------------------------------------------
; vrtx_sc_gblock (F37B:049F, phys 0xF3C4F) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_gblock:
F37B:049F  E8 FB 08                 call 0xd9d
F37B:04A2  EB 26                    jmp 0x4ca
F37B:04A4  B8 03 00                 mov ax, 3
F37B:04A7  FA                       cli
F37B:04A8  8B 5D 08                 mov bx, word ptr [di + 8]
F37B:04AB  83 FB 00                 cmp bx, 0
F37B:04AE  74 1A                    je 0x4ca
F37B:04B0  FF 45 0A                 inc word ptr [di + 0xa]
F37B:04B3  8B 2F                    mov bp, word ptr [bx]
F37B:04B5  89 6D 08                 mov word ptr [di + 8], bp
F37B:04B8  8B 6D 06                 mov bp, word ptr [di + 6]
F37B:04BB  89 5D 06                 mov word ptr [di + 6], bx
F37B:04BE  89 2F                    mov word ptr [bx], bp
F37B:04C0  8B EC                    mov bp, sp
F37B:04C2  C4 5F 02                 les bx, ptr [bx + 2]
F37B:04C5  89 5E 00                 mov word ptr [bp], bx
F37B:04C8  2B C0                    sub ax, ax
F37B:04CA  E9 7D FC                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_rblock (F37B:04CD, phys 0xF3C7D) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_rblock:
F37B:04CD  51                       push cx
F37B:04CE  52                       push dx
F37B:04CF  56                       push si
F37B:04D0  B9 04 00                 mov cx, 4
F37B:04D3  8B 56 00                 mov dx, word ptr [bp]
F37B:04D6  D3 EA                    shr dx, cl
F37B:04D8  8C C1                    mov cx, es
F37B:04DA  03 CA                    add cx, dx
F37B:04DC  8B 56 00                 mov dx, word ptr [bp]
F37B:04DF  81 E2 0F 00              and dx, 0xf
F37B:04E3  E8 B7 08                 call 0xd9d
F37B:04E6  EB 45                    jmp 0x52d
F37B:04E8  8B 76 0E                 mov si, word ptr [bp + 0xe]
F37B:04EB  FA                       cli
F37B:04EC  FF 45 0A                 inc word ptr [di + 0xa]
F37B:04EF  FF 75 0A                 push word ptr [di + 0xa]
F37B:04F2  56                       push si
F37B:04F3  9D                       popf
F37B:04F4  8D 6D 06                 lea bp, [di + 6]
F37B:04F7  3E 8B 5E 00              mov bx, word ptr ds:[bp]
F37B:04FB  83 FB 00                 cmp bx, 0
F37B:04FE  74 33                    je 0x533
F37B:0500  3B 57 02                 cmp dx, word ptr [bx + 2]
F37B:0503  75 05                    jne 0x50a
F37B:0505  3B 4F 04                 cmp cx, word ptr [bx + 4]
F37B:0508  74 0C                    je 0x516
F37B:050A  8B EB                    mov bp, bx
F37B:050C  8B 1F                    mov bx, word ptr [bx]
F37B:050E  56                       push si
F37B:050F  9D                       popf
F37B:0510  EB E9                    jmp 0x4fb
F37B:0512  48                       dec ax
F37B:0513  2B 52 2E                 sub dx, word ptr [bp + si + 0x2e]
F37B:0516  FA                       cli
F37B:0517  58                       pop ax
F37B:0518  3B 45 0A                 cmp ax, word ptr [di + 0xa]
F37B:051B  75 CB                    jne 0x4e8
F37B:051D  8B 0F                    mov cx, word ptr [bx]
F37B:051F  3E 89 4E 00              mov word ptr ds:[bp], cx
F37B:0523  8B 4D 08                 mov cx, word ptr [di + 8]
F37B:0526  89 0F                    mov word ptr [bx], cx
F37B:0528  89 5D 08                 mov word ptr [di + 8], bx
F37B:052B  2B C0                    sub ax, ax
F37B:052D  5E                       pop si
F37B:052E  5A                       pop dx
F37B:052F  59                       pop cx
F37B:0530  E9 17 FC                 jmp 0x14a
F37B:0533  FA                       cli
F37B:0534  58                       pop ax
F37B:0535  3B 45 0A                 cmp ax, word ptr [di + 0xa]
F37B:0538  75 AE                    jne 0x4e8
F37B:053A  B8 04 00                 mov ax, 4
F37B:053D  EB EE                    jmp 0x52d

; -----------------------------------------------------------------------------
; vrtx_sc_post (F37B:053F, phys 0xF3CEF) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_post:
F37B:053F  3B CA                    cmp cx, dx
F37B:0541  75 0B                    jne 0x54e
F37B:0543  83 F9 00                 cmp cx, 0
F37B:0546  75 06                    jne 0x54e
F37B:0548  B8 06 00                 mov ax, 6
F37B:054B  E9 FC FB                 jmp 0x14a
F37B:054E  8B 5E 00                 mov bx, word ptr [bp]
F37B:0551  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0554  FA                       cli
F37B:0555  26 83 3F 00              cmp word ptr es:[bx], 0
F37B:0559  75 48                    jne 0x5a3
F37B:055B  26 83 7F 02 00           cmp word ptr es:[bx + 2], 0
F37B:0560  75 41                    jne 0x5a3
F37B:0562  9D                       popf
F37B:0563  8D 3C                    lea di, [si]
F37B:0565  8C C0                    mov ax, es
F37B:0567  53                       push bx
F37B:0568  D1 C0                    rol ax, 1
F37B:056A  D1 C0                    rol ax, 1
F37B:056C  D1 C0                    rol ax, 1
F37B:056E  D1 C0                    rol ax, 1
F37B:0570  50                       push ax
F37B:0571  25 F0 FF                 and ax, 0xfff0
F37B:0574  03 D8                    add bx, ax
F37B:0576  58                       pop ax
F37B:0577  73 01                    jae 0x57a
F37B:0579  40                       inc ax
F37B:057A  25 0F 00                 and ax, 0xf
F37B:057D  8B 3D                    mov di, word ptr [di]
F37B:057F  83 FF 00                 cmp di, 0
F37B:0582  74 26                    je 0x5aa
F37B:0584  F7 45 0A 02 00           test word ptr [di + 0xa], 2
F37B:0589  74 F2                    je 0x57d
F37B:058B  3B 5D 28                 cmp bx, word ptr [di + 0x28]
F37B:058E  75 ED                    jne 0x57d
F37B:0590  3B 45 2A                 cmp ax, word ptr [di + 0x2a]
F37B:0593  75 E8                    jne 0x57d
F37B:0595  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0598  FA                       cli
F37B:0599  F7 45 0A 02 00           test word ptr [di + 0xa], 2
F37B:059E  75 26                    jne 0x5c6
F37B:05A0  9D                       popf
F37B:05A1  EB DA                    jmp 0x57d
F37B:05A3  9D                       popf
F37B:05A4  B8 05 00                 mov ax, 5
F37B:05A7  E9 A0 FB                 jmp 0x14a
F37B:05AA  5B                       pop bx
F37B:05AB  FF 76 0E                 push word ptr [bp + 0xe]
F37B:05AE  FA                       cli
F37B:05AF  26 83 3F 00              cmp word ptr es:[bx], 0
F37B:05B3  75 EE                    jne 0x5a3
F37B:05B5  26 83 7F 02 00           cmp word ptr es:[bx + 2], 0
F37B:05BA  75 E7                    jne 0x5a3
F37B:05BC  26 89 0F                 mov word ptr es:[bx], cx
F37B:05BF  26 89 57 02              mov word ptr es:[bx + 2], dx
F37B:05C3  9D                       popf
F37B:05C4  EB 15                    jmp 0x5db
F37B:05C6  81 65 0A FD FF           and word ptr [di + 0xa], 0xfffd
F37B:05CB  89 4D 10                 mov word ptr [di + 0x10], cx
F37B:05CE  89 55 12                 mov word ptr [di + 0x12], dx
F37B:05D1  9D                       popf
F37B:05D2  5B                       pop bx
F37B:05D3  52                       push dx
F37B:05D4  E8 0C 09                 call 0xee3
F37B:05D7  5A                       pop dx
F37B:05D8  E8 52 09                 call 0xf2d
F37B:05DB  2B C0                    sub ax, ax
F37B:05DD  E9 6A FB                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_pend (F37B:05E0, phys 0xF3D90) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_pend:
F37B:05E0  8B 5E 00                 mov bx, word ptr [bp]
F37B:05E3  51                       push cx
F37B:05E4  52                       push dx
F37B:05E5  2B C9                    sub cx, cx
F37B:05E7  2B D2                    sub dx, dx
F37B:05E9  2B C0                    sub ax, ax
F37B:05EB  FA                       cli
F37B:05EC  26 87 0F                 xchg word ptr es:[bx], cx
F37B:05EF  26 87 57 02              xchg word ptr es:[bx + 2], dx
F37B:05F3  3B CA                    cmp cx, dx
F37B:05F5  75 54                    jne 0x64b
F37B:05F7  83 F9 00                 cmp cx, 0
F37B:05FA  75 4F                    jne 0x64b
F37B:05FC  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:05FF  80 4D 0A 02              or byte ptr [di + 0xa], 2
F37B:0603  89 5D 0E                 mov word ptr [di + 0xe], bx
F37B:0606  8C 45 14                 mov word ptr [di + 0x14], es
F37B:0609  8C C1                    mov cx, es
F37B:060B  D1 C1                    rol cx, 1
F37B:060D  D1 C1                    rol cx, 1
F37B:060F  D1 C1                    rol cx, 1
F37B:0611  D1 C1                    rol cx, 1
F37B:0613  51                       push cx
F37B:0614  81 E1 F0 FF              and cx, 0xfff0
F37B:0618  8B D3                    mov dx, bx
F37B:061A  03 D1                    add dx, cx
F37B:061C  59                       pop cx
F37B:061D  73 01                    jae 0x620
F37B:061F  41                       inc cx
F37B:0620  81 E1 0F 00              and cx, 0xf
F37B:0624  89 55 28                 mov word ptr [di + 0x28], dx
F37B:0627  89 4D 2A                 mov word ptr [di + 0x2a], cx
F37B:062A  5A                       pop dx
F37B:062B  59                       pop cx
F37B:062C  83 F9 00                 cmp cx, 0
F37B:062F  75 05                    jne 0x636
F37B:0631  83 FA 00                 cmp dx, 0
F37B:0634  74 03                    je 0x639
F37B:0636  E8 28 08                 call 0xe61
F37B:0639  89 45 0C                 mov word ptr [di + 0xc], ax
F37B:063C  89 4D 10                 mov word ptr [di + 0x10], cx
F37B:063F  89 55 12                 mov word ptr [di + 0x12], dx
F37B:0642  FE 45 20                 inc byte ptr [di + 0x20]
F37B:0645  E8 50 08                 call 0xe98
F37B:0648  E9 FF FA                 jmp 0x14a
F37B:064B  83 C4 04                 add sp, 4
F37B:064E  E9 F9 FA                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_gtime (F37B:0651, phys 0xF3E01) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_gtime:
F37B:0651  FA                       cli
F37B:0652  8B 4C 1E                 mov cx, word ptr [si + 0x1e]
F37B:0655  8B 54 20                 mov dx, word ptr [si + 0x20]
F37B:0658  2B C0                    sub ax, ax
F37B:065A  E9 ED FA                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_stime (F37B:065D, phys 0xF3E0D) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_stime:
F37B:065D  FA                       cli
F37B:065E  89 4C 1E                 mov word ptr [si + 0x1e], cx
F37B:0661  89 54 20                 mov word ptr [si + 0x20], dx
F37B:0664  2B C0                    sub ax, ax
F37B:0666  E9 E1 FA                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_tdelay (F37B:0669, phys 0xF3E19) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tdelay:
F37B:0669  2B C0                    sub ax, ax
F37B:066B  83 F9 00                 cmp cx, 0
F37B:066E  75 06                    jne 0x676
F37B:0670  83 FA 00                 cmp dx, 0
F37B:0673  75 01                    jne 0x676
F37B:0675  41                       inc cx
F37B:0676  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:0679  FA                       cli
F37B:067A  E8 E4 07                 call 0xe61
F37B:067D  E8 18 08                 call 0xe98
F37B:0680  E9 C7 FA                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_getc (F37B:0683, phys 0xF3E33) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_getc:
F37B:0683  2B C0                    sub ax, ax
F37B:0685  FA                       cli
F37B:0686  8B 7C 2A                 mov di, word ptr [si + 0x2a]
F37B:0689  83 FF 00                 cmp di, 0
F37B:068C  74 21                    je 0x6af
F37B:068E  8A 2D                    mov ch, byte ptr [di]
F37B:0690  83 7C 2C 00              cmp word ptr [si + 0x2c], 0
F37B:0694  75 03                    jne 0x699
F37B:0696  89 7C 2C                 mov word ptr [si + 0x2c], di
F37B:0699  47                       inc di
F37B:069A  3B 7C 28                 cmp di, word ptr [si + 0x28]
F37B:069D  76 03                    jbe 0x6a2
F37B:069F  8B 7C 26                 mov di, word ptr [si + 0x26]
F37B:06A2  3B 7C 2C                 cmp di, word ptr [si + 0x2c]
F37B:06A5  75 02                    jne 0x6a9
F37B:06A7  2B FF                    sub di, di
F37B:06A9  89 7C 2A                 mov word ptr [si + 0x2a], di
F37B:06AC  E9 9B FA                 jmp 0x14a
F37B:06AF  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:06B2  80 4D 0A 04              or byte ptr [di + 0xa], 4
F37B:06B6  E8 DF 07                 call 0xe98
F37B:06B9  8D 5C 04                 lea bx, [si + 4]
F37B:06BC  B8 0D 00                 mov ax, 0xd
F37B:06BF  EB 03                    jmp 0x6c4
F37B:06C1  8B 5F 02                 mov bx, word ptr [bx + 2]
F37B:06C4  83 7F 02 00              cmp word ptr [bx + 2], 0
F37B:06C8  75 F7                    jne 0x6c1
F37B:06CA  C7 45 02 00 00           mov word ptr [di + 2], 0
F37B:06CF  89 7F 02                 mov word ptr [bx + 2], di
F37B:06D2  83 6E 0A 02              sub word ptr [bp + 0xa], 2
F37B:06D6  E9 71 FA                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_putc (F37B:06D9, phys 0xF3E89) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_putc:
F37B:06D9  2B C0                    sub ax, ax
F37B:06DB  FA                       cli
F37B:06DC  80 BC CC 00 00           cmp byte ptr [si + 0xcc], 0
F37B:06E1  75 3B                    jne 0x71e
F37B:06E3  8B 7C 32                 mov di, word ptr [si + 0x32]
F37B:06E6  83 FF 00                 cmp di, 0
F37B:06E9  74 21                    je 0x70c
F37B:06EB  88 2D                    mov byte ptr [di], ch
F37B:06ED  83 7C 34 00              cmp word ptr [si + 0x34], 0
F37B:06F1  75 03                    jne 0x6f6
F37B:06F3  89 7C 34                 mov word ptr [si + 0x34], di
F37B:06F6  47                       inc di
F37B:06F7  3B 7C 30                 cmp di, word ptr [si + 0x30]
F37B:06FA  76 03                    jbe 0x6ff
F37B:06FC  8B 7C 2E                 mov di, word ptr [si + 0x2e]
F37B:06FF  3B 7C 34                 cmp di, word ptr [si + 0x34]
F37B:0702  75 02                    jne 0x706
F37B:0704  2B FF                    sub di, di
F37B:0706  89 7C 32                 mov word ptr [si + 0x32], di
F37B:0709  E9 3E FA                 jmp 0x14a
F37B:070C  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:070F  80 4D 0A 08              or byte ptr [di + 0xa], 8
F37B:0713  E8 82 07                 call 0xe98
F37B:0716  8D 5C 06                 lea bx, [si + 6]
F37B:0719  B8 0E 00                 mov ax, 0xe
F37B:071C  EB A6                    jmp 0x6c4
F37B:071E  C6 84 CC 00 00           mov byte ptr [si + 0xcc], 0
F37B:0723  FF 9C C8 00              lcall [si + 0xc8]
F37B:0727  B8 00 00                 mov ax, 0
F37B:072A  E9 1D FA                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_waitc (F37B:072D, phys 0xF3EDD) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_waitc:
F37B:072D  B8 08 00                 mov ax, 8
F37B:0730  8B BC B6 00              mov di, word ptr [si + 0xb6]
F37B:0734  83 FF 00                 cmp di, 0
F37B:0737  75 15                    jne 0x74e
F37B:0739  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:073C  FA                       cli
F37B:073D  80 4D 0A 10              or byte ptr [di + 0xa], 0x10
F37B:0741  89 BC B6 00              mov word ptr [si + 0xb6], di
F37B:0745  88 AC B8 00              mov byte ptr [si + 0xb8], ch
F37B:0749  E8 4C 07                 call 0xe98
F37B:074C  2B C0                    sub ax, ax
F37B:074E  E9 F9 F9                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_ui_timer (F37B:0751, phys 0xF3F01) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_ui_timer:
F37B:0751  80 7C 23 00              cmp byte ptr [si + 0x23], 0
F37B:0755  74 06                    je 0x75d
F37B:0757  FF 44 24                 inc word ptr [si + 0x24]
F37B:075A  E9 ED F9                 jmp 0x14a
F37B:075D  86 5C 22                 xchg byte ptr [si + 0x22], bl
F37B:0760  80 FB 00                 cmp bl, 0
F37B:0763  75 F2                    jne 0x757
F37B:0765  51                       push cx
F37B:0766  52                       push dx
F37B:0767  BA 01 00                 mov dx, 1
F37B:076A  8B 4C 1E                 mov cx, word ptr [si + 0x1e]
F37B:076D  03 CA                    add cx, dx
F37B:076F  73 03                    jae 0x774
F37B:0771  FF 44 20                 inc word ptr [si + 0x20]
F37B:0774  89 4C 1E                 mov word ptr [si + 0x1e], cx
F37B:0777  8B 4C 16                 mov cx, word ptr [si + 0x16]
F37B:077A  83 F9 00                 cmp cx, 0
F37B:077D  74 10                    je 0x78f
F37B:077F  2B CA                    sub cx, dx
F37B:0781  77 09                    ja 0x78c
F37B:0783  FE 44 15                 inc byte ptr [si + 0x15]
F37B:0786  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:0789  8B 4C 18                 mov cx, word ptr [si + 0x18]
F37B:078C  89 4C 16                 mov word ptr [si + 0x16], cx
F37B:078F  FA                       cli
F37B:0790  8B 5C 04                 mov bx, word ptr [si + 4]
F37B:0793  83 FB 00                 cmp bx, 0
F37B:0796  74 55                    je 0x7ed
F37B:0798  8B 4F 22                 mov cx, word ptr [bx + 0x22]
F37B:079B  2B CA                    sub cx, dx
F37B:079D  89 4F 22                 mov word ptr [bx + 0x22], cx
F37B:07A0  77 4B                    ja 0x7ed
F37B:07A2  74 06                    je 0x7aa
F37B:07A4  FF 4F 24                 dec word ptr [bx + 0x24]
F37B:07A7  EB 44                    jmp 0x7ed
F37B:07A9  90                       nop
F37B:07AA  83 7F 24 00              cmp word ptr [bx + 0x24], 0
F37B:07AE  75 3D                    jne 0x7ed
F37B:07B0  F6 47 0A 02              test byte ptr [bx + 0xa], 2
F37B:07B4  75 0E                    jne 0x7c4
F37B:07B6  F6 47 0A 40              test byte ptr [bx + 0xa], 0x40
F37B:07BA  74 0D                    je 0x7c9
F37B:07BC  57                       push di
F37B:07BD  8B 7F 26                 mov di, word ptr [bx + 0x26]
F37B:07C0  E8 14 06                 call 0xdd7
F37B:07C3  5F                       pop di
F37B:07C4  C7 47 0C 0A 00           mov word ptr [bx + 0xc], 0xa
F37B:07C9  80 67 0A 9D              and byte ptr [bx + 0xa], 0x9d
F37B:07CD  F7 D9                    neg cx
F37B:07CF  8B D1                    mov dx, cx
F37B:07D1  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:07D4  80 7D 0A 00              cmp byte ptr [di + 0xa], 0
F37B:07D8  75 08                    jne 0x7e2
F37B:07DA  8A 4D 08                 mov cl, byte ptr [di + 8]
F37B:07DD  3A 4F 08                 cmp cl, byte ptr [bx + 8]
F37B:07E0  72 03                    jb 0x7e5
F37B:07E2  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:07E5  8B 5F 02                 mov bx, word ptr [bx + 2]
F37B:07E8  89 5C 04                 mov word ptr [si + 4], bx
F37B:07EB  EB A6                    jmp 0x793
F37B:07ED  FF 76 0E                 push word ptr [bp + 0xe]
F37B:07F0  9D                       popf
F37B:07F1  2B D2                    sub dx, dx
F37B:07F3  87 54 24                 xchg word ptr [si + 0x24], dx
F37B:07F6  83 FA 00                 cmp dx, 0
F37B:07F9  75 0B                    jne 0x806
F37B:07FB  88 54 22                 mov byte ptr [si + 0x22], dl
F37B:07FE  5A                       pop dx
F37B:07FF  59                       pop cx
F37B:0800  B8 00 00                 mov ax, 0
F37B:0803  E9 44 F9                 jmp 0x14a
F37B:0806  E9 61 FF                 jmp 0x76a

; -----------------------------------------------------------------------------
; vrtx_ui_rxchr (F37B:0809, phys 0xF3FB9) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_ui_rxchr:
F37B:0809  2B C0                    sub ax, ax
F37B:080B  3A AC B8 00              cmp ch, byte ptr [si + 0xb8]
F37B:080F  74 3E                    je 0x84f
F37B:0811  8B 7C 2C                 mov di, word ptr [si + 0x2c]
F37B:0814  83 FF 00                 cmp di, 0
F37B:0817  74 49                    je 0x862
F37B:0819  88 2D                    mov byte ptr [di], ch
F37B:081B  83 7C 2A 00              cmp word ptr [si + 0x2a], 0
F37B:081F  75 03                    jne 0x824
F37B:0821  89 7C 2A                 mov word ptr [si + 0x2a], di
F37B:0824  47                       inc di
F37B:0825  3B 7C 28                 cmp di, word ptr [si + 0x28]
F37B:0828  76 03                    jbe 0x82d
F37B:082A  8B 7C 26                 mov di, word ptr [si + 0x26]
F37B:082D  3B 7C 2A                 cmp di, word ptr [si + 0x2a]
F37B:0830  75 02                    jne 0x834
F37B:0832  2B FF                    sub di, di
F37B:0834  89 7C 2C                 mov word ptr [si + 0x2c], di
F37B:0837  8B 7C 06                 mov di, word ptr [si + 6]
F37B:083A  83 FF 00                 cmp di, 0
F37B:083D  74 0D                    je 0x84c
F37B:083F  80 65 0A FB              and byte ptr [di + 0xa], 0xfb
F37B:0843  8B 5D 02                 mov bx, word ptr [di + 2]
F37B:0846  89 5C 06                 mov word ptr [si + 6], bx
F37B:0849  E8 E1 06                 call 0xf2d
F37B:084C  E9 FB F8                 jmp 0x14a
F37B:084F  83 BC B6 00 00           cmp word ptr [si + 0xb6], 0
F37B:0854  74 BB                    je 0x811
F37B:0856  2B FF                    sub di, di
F37B:0858  87 BC B6 00              xchg word ptr [si + 0xb6], di
F37B:085C  80 65 0A EF              and byte ptr [di + 0xa], 0xef
F37B:0860  EB E7                    jmp 0x849
F37B:0862  B8 07 00                 mov ax, 7
F37B:0865  E9 E2 F8                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_ui_txrdy (F37B:0868, phys 0xF4018) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_ui_txrdy:
F37B:0868  C6 84 CC 00 00           mov byte ptr [si + 0xcc], 0
F37B:086D  8B 7C 34                 mov di, word ptr [si + 0x34]
F37B:0870  83 FF 00                 cmp di, 0
F37B:0873  74 39                    je 0x8ae
F37B:0875  B8 00 00                 mov ax, 0
F37B:0878  8A 2D                    mov ch, byte ptr [di]
F37B:087A  83 7C 32 00              cmp word ptr [si + 0x32], 0
F37B:087E  75 03                    jne 0x883
F37B:0880  89 7C 32                 mov word ptr [si + 0x32], di
F37B:0883  47                       inc di
F37B:0884  3B 7C 30                 cmp di, word ptr [si + 0x30]
F37B:0887  76 03                    jbe 0x88c
F37B:0889  8B 7C 2E                 mov di, word ptr [si + 0x2e]
F37B:088C  3B 7C 32                 cmp di, word ptr [si + 0x32]
F37B:088F  75 02                    jne 0x893
F37B:0891  2B FF                    sub di, di
F37B:0893  89 7C 34                 mov word ptr [si + 0x34], di
F37B:0896  8B 7C 08                 mov di, word ptr [si + 8]
F37B:0899  83 FF 00                 cmp di, 0
F37B:089C  74 0D                    je 0x8ab
F37B:089E  80 65 0A F7              and byte ptr [di + 0xa], 0xf7
F37B:08A2  8B 5D 02                 mov bx, word ptr [di + 2]
F37B:08A5  89 5C 08                 mov word ptr [si + 8], bx
F37B:08A8  E8 82 06                 call 0xf2d
F37B:08AB  E9 9C F8                 jmp 0x14a
F37B:08AE  FA                       cli
F37B:08AF  FE 84 CC 00              inc byte ptr [si + 0xcc]
F37B:08B3  B8 10 00                 mov ax, 0x10
F37B:08B6  EB F3                    jmp 0x8ab
F37B:08B8  F7 92 B8 5E              not word ptr [bp + si + 0x5eb8]
F37B:08BC  43                       inc bx
F37B:08BD  D0 16 3E 59              rcl byte ptr [0x593e]
F37B:08C1  97                       xchg di, ax
F37B:08C2  44                       inc sp
F37B:08C3  CB                       retf
F37B:08C4  CA 6C F3                 retf 0xf36c
F37B:08C7  F6 04 05                 test byte ptr [si], 5
F37B:08CA  69 BD 2E BB 95 66        imul di, word ptr [di - 0x44d2], 0x6695
F37B:08D0  96                       xchg si, ax
F37B:08D1  C6                       db 0xC6
F37B:08D2  C9                       leave
F37B:08D3  46                       inc si
F37B:08D4  5F                       pop di
F37B:08D5  73 C3                    jae 0x89a
F37B:08D7  18 EB                    sbb bl, ch
F37B:08D9  30 D2                    xor dl, dl
F37B:08DB  71                       db 0x71

; -----------------------------------------------------------------------------
; vrtx_sc_tslice (F37B:08DC, phys 0xF408C) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_tslice:
F37B:08DC  FA                       cli
F37B:08DD  89 4C 18                 mov word ptr [si + 0x18], cx
F37B:08E0  89 4C 16                 mov word ptr [si + 0x16], cx
F37B:08E3  2B C0                    sub ax, ax
F37B:08E5  E9 62 F8                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_lock (F37B:08E8, phys 0xF4098) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_lock:
F37B:08E8  2B C0                    sub ax, ax
F37B:08EA  FE 44 14                 inc byte ptr [si + 0x14]
F37B:08ED  FE 44 1C                 inc byte ptr [si + 0x1c]
F37B:08F0  E9 57 F8                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_unlock (F37B:08F3, phys 0xF40A3) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_unlock:
F37B:08F3  2B C0                    sub ax, ax
F37B:08F5  FA                       cli
F37B:08F6  80 7C 14 00              cmp byte ptr [si + 0x14], 0
F37B:08FA  74 06                    je 0x902
F37B:08FC  FE 4C 14                 dec byte ptr [si + 0x14]
F37B:08FF  FE 4C 1C                 dec byte ptr [si + 0x1c]
F37B:0902  E9 45 F8                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_pcreate (F37B:0905, phys 0xF40B5) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_pcreate:
F37B:0905  57                       push di
F37B:0906  E8 94 04                 call 0xd9d
F37B:0909  EB 02                    jmp 0x90d
F37B:090B  EB 44                    jmp 0x951
F37B:090D  B8 03 00                 mov ax, 3
F37B:0910  BB 0C 00                 mov bx, 0xc
F37B:0913  E8 67 04                 call 0xd7d
F37B:0916  EB 39                    jmp 0x951
F37B:0918  C7 45 08 00 00           mov word ptr [di + 8], 0
F37B:091D  C7 45 06 00 00           mov word ptr [di + 6], 0
F37B:0922  8F 45 02                 pop word ptr [di + 2]
F37B:0925  89 55 04                 mov word ptr [di + 4], dx
F37B:0928  57                       push di
F37B:0929  B8 03 00                 mov ax, 3
F37B:092C  BB 06 00                 mov bx, 6
F37B:092F  E8 4B 04                 call 0xd7d
F37B:0932  EB 1D                    jmp 0x951
F37B:0934  57                       push di
F37B:0935  52                       push dx
F37B:0936  E8 5A 00                 call 0x993
F37B:0939  5A                       pop dx
F37B:093A  3D 00 00                 cmp ax, 0
F37B:093D  75 0F                    jne 0x94e
F37B:093F  5F                       pop di
F37B:0940  5B                       pop bx
F37B:0941  89 7F 08                 mov word ptr [bx + 8], di
F37B:0944  8B 7C 0C                 mov di, word ptr [si + 0xc]
F37B:0947  89 3F                    mov word ptr [bx], di
F37B:0949  89 5C 0C                 mov word ptr [si + 0xc], bx
F37B:094C  EB 06                    jmp 0x954
F37B:094E  83 C4 02                 add sp, 2
F37B:0951  83 C4 02                 add sp, 2
F37B:0954  E9 F3 F7                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_pextend (F37B:0957, phys 0xF4107) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_pextend:
F37B:0957  E8 43 04                 call 0xd9d
F37B:095A  EB 34                    jmp 0x990
F37B:095C  57                       push di
F37B:095D  52                       push dx
F37B:095E  8B 55 04                 mov dx, word ptr [di + 4]
F37B:0961  BB 06 00                 mov bx, 6
F37B:0964  B8 03 00                 mov ax, 3
F37B:0967  E8 13 04                 call 0xd7d
F37B:096A  EB 20                    jmp 0x98c
F37B:096C  57                       push di
F37B:096D  E8 23 00                 call 0x993
F37B:0970  3D 00 00                 cmp ax, 0
F37B:0973  75 14                    jne 0x989
F37B:0975  5B                       pop bx
F37B:0976  5A                       pop dx
F37B:0977  5F                       pop di
F37B:0978  FA                       cli
F37B:0979  8D 7D 08                 lea di, [di + 8]
F37B:097C  EB 02                    jmp 0x980
F37B:097E  8B 3D                    mov di, word ptr [di]
F37B:0980  83 3D 00                 cmp word ptr [di], 0
F37B:0983  75 F9                    jne 0x97e
F37B:0985  89 1D                    mov word ptr [di], bx
F37B:0987  EB 07                    jmp 0x990
F37B:0989  83 C4 02                 add sp, 2
F37B:098C  5A                       pop dx
F37B:098D  83 C4 02                 add sp, 2
F37B:0990  E9 B7 F7                 jmp 0x14a
F37B:0993  51                       push cx
F37B:0994  57                       push di
F37B:0995  8B EC                    mov bp, sp
F37B:0997  8B 5E 0C                 mov bx, word ptr [bp + 0xc]
F37B:099A  53                       push bx
F37B:099B  06                       push es
F37B:099C  8B EC                    mov bp, sp
F37B:099E  2B CA                    sub cx, dx
F37B:09A0  8B 5E 02                 mov bx, word ptr [bp + 2]
F37B:09A3  D1 EB                    shr bx, 1
F37B:09A5  D1 EB                    shr bx, 1
F37B:09A7  D1 EB                    shr bx, 1
F37B:09A9  D1 EB                    shr bx, 1
F37B:09AB  03 5E 00                 add bx, word ptr [bp]
F37B:09AE  89 5D 04                 mov word ptr [di + 4], bx
F37B:09B1  8B 5E 02                 mov bx, word ptr [bp + 2]
F37B:09B4  81 E3 0F 00              and bx, 0xf
F37B:09B8  89 5D 02                 mov word ptr [di + 2], bx
F37B:09BB  5B                       pop bx
F37B:09BC  03 DA                    add bx, dx
F37B:09BE  53                       push bx
F37B:09BF  8B 5E 04                 mov bx, word ptr [bp + 4]
F37B:09C2  89 3F                    mov word ptr [bx], di
F37B:09C4  C7 05 00 00              mov word ptr [di], 0
F37B:09C8  89 7E 04                 mov word ptr [bp + 4], di
F37B:09CB  2B CA                    sub cx, dx
F37B:09CD  72 0F                    jb 0x9de
F37B:09CF  BB 06 00                 mov bx, 6
F37B:09D2  55                       push bp
F37B:09D3  83 C5 10                 add bp, 0x10
F37B:09D6  E8 A4 03                 call 0xd7d
F37B:09D9  EB 07                    jmp 0x9e2
F37B:09DB  5D                       pop bp
F37B:09DC  EB C2                    jmp 0x9a0
F37B:09DE  2B C0                    sub ax, ax
F37B:09E0  EB 01                    jmp 0x9e3
F37B:09E2  5D                       pop bp
F37B:09E3  83 C4 06                 add sp, 6
F37B:09E6  59                       pop cx
F37B:09E7  C3                       ret

; -----------------------------------------------------------------------------
; vrtx_sc_accept (F37B:09E8, phys 0xF4198) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_accept:
F37B:09E8  8B 5E 00                 mov bx, word ptr [bp]
F37B:09EB  2B C9                    sub cx, cx
F37B:09ED  8B D1                    mov dx, cx
F37B:09EF  B8 0B 00                 mov ax, 0xb
F37B:09F2  FA                       cli
F37B:09F3  26 87 0F                 xchg word ptr es:[bx], cx
F37B:09F6  26 87 57 02              xchg word ptr es:[bx + 2], dx
F37B:09FA  3B CA                    cmp cx, dx
F37B:09FC  75 05                    jne 0xa03
F37B:09FE  83 F9 00                 cmp cx, 0
F37B:0A01  74 02                    je 0xa05
F37B:0A03  2B C0                    sub ax, ax
F37B:0A05  E9 42 F7                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_sc_qpost (F37B:0A08, phys 0xF41B8) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_qpost:
F37B:0A08  3B CA                    cmp cx, dx
F37B:0A0A  75 05                    jne 0xa11
F37B:0A0C  83 F9 00                 cmp cx, 0
F37B:0A0F  74 4C                    je 0xa5d
F37B:0A11  E8 A6 03                 call 0xdba
F37B:0A14  EB 44                    jmp 0xa5a
F37B:0A16  8B EC                    mov bp, sp
F37B:0A18  80 7D 04 00              cmp byte ptr [di + 4], 0
F37B:0A1C  75 49                    jne 0xa67
F37B:0A1E  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0A21  FA                       cli
F37B:0A22  2B C0                    sub ax, ax
F37B:0A24  8B 5D 0A                 mov bx, word ptr [di + 0xa]
F37B:0A27  83 FB 00                 cmp bx, 0
F37B:0A2A  74 36                    je 0xa62
F37B:0A2C  03 DB                    add bx, bx
F37B:0A2E  03 DB                    add bx, bx
F37B:0A30  03 DF                    add bx, di
F37B:0A32  89 4F 08                 mov word ptr [bx + 8], cx
F37B:0A35  89 57 0A                 mov word ptr [bx + 0xa], dx
F37B:0A38  8B 5D 0A                 mov bx, word ptr [di + 0xa]
F37B:0A3B  83 7D 08 00              cmp word ptr [di + 8], 0
F37B:0A3F  75 03                    jne 0xa44
F37B:0A41  89 5D 08                 mov word ptr [di + 8], bx
F37B:0A44  43                       inc bx
F37B:0A45  74 FD                    je 0xa44
F37B:0A47  3B 5D 06                 cmp bx, word ptr [di + 6]
F37B:0A4A  76 03                    jbe 0xa4f
F37B:0A4C  BB 01 00                 mov bx, 1
F37B:0A4F  3B 5D 08                 cmp bx, word ptr [di + 8]
F37B:0A52  75 02                    jne 0xa56
F37B:0A54  2B DB                    sub bx, bx
F37B:0A56  89 5D 0A                 mov word ptr [di + 0xa], bx
F37B:0A59  9D                       popf
F37B:0A5A  E9 ED F6                 jmp 0x14a
F37B:0A5D  B8 06 00                 mov ax, 6
F37B:0A60  EB F8                    jmp 0xa5a
F37B:0A62  B8 0D 00                 mov ax, 0xd
F37B:0A65  EB F2                    jmp 0xa59
F37B:0A67  8B 45 02                 mov ax, word ptr [di + 2]
F37B:0A6A  57                       push di
F37B:0A6B  8D 3C                    lea di, [si]
F37B:0A6D  8B 3D                    mov di, word ptr [di]
F37B:0A6F  83 FF 00                 cmp di, 0
F37B:0A72  74 3A                    je 0xaae
F37B:0A74  F7 45 0A 40 00           test word ptr [di + 0xa], 0x40
F37B:0A79  74 F2                    je 0xa6d
F37B:0A7B  3B 45 26                 cmp ax, word ptr [di + 0x26]
F37B:0A7E  75 ED                    jne 0xa6d
F37B:0A80  FA                       cli
F37B:0A81  F7 45 0A 40 00           test word ptr [di + 0xa], 0x40
F37B:0A86  75 06                    jne 0xa8e
F37B:0A88  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0A8B  9D                       popf
F37B:0A8C  EB DF                    jmp 0xa6d
F37B:0A8E  81 65 0A BF FF           and word ptr [di + 0xa], 0xffbf
F37B:0A93  5B                       pop bx
F37B:0A94  FE 4F 04                 dec byte ptr [bx + 4]
F37B:0A97  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0A9A  9D                       popf
F37B:0A9B  52                       push dx
F37B:0A9C  E8 44 04                 call 0xee3
F37B:0A9F  5A                       pop dx
F37B:0AA0  89 4D 10                 mov word ptr [di + 0x10], cx
F37B:0AA3  89 55 12                 mov word ptr [di + 0x12], dx
F37B:0AA6  2B C0                    sub ax, ax
F37B:0AA8  E8 82 04                 call 0xf2d
F37B:0AAB  E9 9C F6                 jmp 0x14a
F37B:0AAE  5F                       pop di
F37B:0AAF  E9 6C FF                 jmp 0xa1e

; -----------------------------------------------------------------------------
; vrtx_sc_qpend (F37B:0AB2, phys 0xF4262) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_qpend:
F37B:0AB2  E8 05 03                 call 0xdba
F37B:0AB5  EB 38                    jmp 0xaef
F37B:0AB7  2B C0                    sub ax, ax
F37B:0AB9  FA                       cli
F37B:0ABA  8B 5D 08                 mov bx, word ptr [di + 8]
F37B:0ABD  83 FB 00                 cmp bx, 0
F37B:0AC0  74 30                    je 0xaf2
F37B:0AC2  03 DB                    add bx, bx
F37B:0AC4  03 DB                    add bx, bx
F37B:0AC6  03 DF                    add bx, di
F37B:0AC8  8B 4F 08                 mov cx, word ptr [bx + 8]
F37B:0ACB  8B 57 0A                 mov dx, word ptr [bx + 0xa]
F37B:0ACE  8B 5D 08                 mov bx, word ptr [di + 8]
F37B:0AD1  83 7D 0A 00              cmp word ptr [di + 0xa], 0
F37B:0AD5  75 03                    jne 0xada
F37B:0AD7  89 5D 0A                 mov word ptr [di + 0xa], bx
F37B:0ADA  43                       inc bx
F37B:0ADB  74 FD                    je 0xada
F37B:0ADD  3B 5D 06                 cmp bx, word ptr [di + 6]
F37B:0AE0  76 03                    jbe 0xae5
F37B:0AE2  BB 01 00                 mov bx, 1
F37B:0AE5  3B 5D 0A                 cmp bx, word ptr [di + 0xa]
F37B:0AE8  75 02                    jne 0xaec
F37B:0AEA  2B DB                    sub bx, bx
F37B:0AEC  89 5D 08                 mov word ptr [di + 8], bx
F37B:0AEF  E9 58 F6                 jmp 0x14a
F37B:0AF2  FE 45 04                 inc byte ptr [di + 4]
F37B:0AF5  8B 45 02                 mov ax, word ptr [di + 2]
F37B:0AF8  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:0AFB  89 45 26                 mov word ptr [di + 0x26], ax
F37B:0AFE  80 4D 0A 40              or byte ptr [di + 0xa], 0x40
F37B:0B02  2B C0                    sub ax, ax
F37B:0B04  83 F9 00                 cmp cx, 0
F37B:0B07  75 05                    jne 0xb0e
F37B:0B09  83 FA 00                 cmp dx, 0
F37B:0B0C  74 03                    je 0xb11
F37B:0B0E  E8 50 03                 call 0xe61
F37B:0B11  E9 25 FB                 jmp 0x639

; -----------------------------------------------------------------------------
; vrtx_sc_qaccept (F37B:0B14, phys 0xF42C4) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_qaccept:
F37B:0B14  E8 A3 02                 call 0xdba
F37B:0B17  EB D6                    jmp 0xaef
F37B:0B19  B8 0B 00                 mov ax, 0xb
F37B:0B1C  FA                       cli
F37B:0B1D  8B 5D 08                 mov bx, word ptr [di + 8]
F37B:0B20  83 FB 00                 cmp bx, 0
F37B:0B23  74 CA                    je 0xaef
F37B:0B25  2B C0                    sub ax, ax
F37B:0B27  EB 99                    jmp 0xac2

; -----------------------------------------------------------------------------
; vrtx_sc_qcreate (F37B:0B29, phys 0xF42D9) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_qcreate:
F37B:0B29  57                       push di
F37B:0B2A  E8 8D 02                 call 0xdba
F37B:0B2D  EB 02                    jmp 0xb31
F37B:0B2F  EB 36                    jmp 0xb67
F37B:0B31  B8 03 00                 mov ax, 3
F37B:0B34  8B DA                    mov bx, dx
F37B:0B36  03 DB                    add bx, bx
F37B:0B38  72 2D                    jb 0xb67
F37B:0B3A  03 DB                    add bx, bx
F37B:0B3C  72 29                    jb 0xb67
F37B:0B3E  83 C3 0C                 add bx, 0xc
F37B:0B41  72 24                    jb 0xb67
F37B:0B43  B8 03 00                 mov ax, 3
F37B:0B46  E8 34 02                 call 0xd7d
F37B:0B49  EB 1C                    jmp 0xb67
F37B:0B4B  2B C0                    sub ax, ax
F37B:0B4D  8F 45 02                 pop word ptr [di + 2]
F37B:0B50  88 45 04                 mov byte ptr [di + 4], al
F37B:0B53  89 55 06                 mov word ptr [di + 6], dx
F37B:0B56  89 45 08                 mov word ptr [di + 8], ax
F37B:0B59  89 55 0A                 mov word ptr [di + 0xa], dx
F37B:0B5C  8B 5C 0A                 mov bx, word ptr [si + 0xa]
F37B:0B5F  89 1D                    mov word ptr [di], bx
F37B:0B61  89 7C 0A                 mov word ptr [si + 0xa], di
F37B:0B64  E9 E3 F5                 jmp 0x14a
F37B:0B67  83 C4 02                 add sp, 2
F37B:0B6A  EB F8                    jmp 0xb64

; -----------------------------------------------------------------------------
; vrtx_sc_qinquiry (F37B:0B6C, phys 0xF431C) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_sc_qinquiry:
F37B:0B6C  E8 4B 02                 call 0xdba
F37B:0B6F  EB 35                    jmp 0xba6
F37B:0B71  FA                       cli
F37B:0B72  8B 5D 08                 mov bx, word ptr [di + 8]
F37B:0B75  83 FB 00                 cmp bx, 0
F37B:0B78  74 21                    je 0xb9b
F37B:0B7A  03 DB                    add bx, bx
F37B:0B7C  03 DB                    add bx, bx
F37B:0B7E  03 DF                    add bx, di
F37B:0B80  8B 4F 08                 mov cx, word ptr [bx + 8]
F37B:0B83  8B 57 0A                 mov dx, word ptr [bx + 0xa]
F37B:0B86  8B 5D 0A                 mov bx, word ptr [di + 0xa]
F37B:0B89  83 FB 00                 cmp bx, 0
F37B:0B8C  74 0A                    je 0xb98
F37B:0B8E  2B 5D 08                 sub bx, word ptr [di + 8]
F37B:0B91  73 08                    jae 0xb9b
F37B:0B93  03 5D 06                 add bx, word ptr [di + 6]
F37B:0B96  EB 03                    jmp 0xb9b
F37B:0B98  8B 5D 06                 mov bx, word ptr [di + 6]
F37B:0B9B  8B EC                    mov bp, sp
F37B:0B9D  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0BA0  9D                       popf
F37B:0BA1  89 5E 00                 mov word ptr [bp], bx
F37B:0BA4  2B C0                    sub ax, ax
F37B:0BA6  E9 A1 F5                 jmp 0x14a

; -----------------------------------------------------------------------------
; vrtx_init (F37B:0BA9, phys 0xF4359) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_init:
F37B:0BA9  FA                       cli
F37B:0BAA  9C                       pushf
F37B:0BAB  8F 46 0E                 pop word ptr [bp + 0xe]
F37B:0BAE  51                       push cx
F37B:0BAF  52                       push dx
F37B:0BB0  06                       push es
F37B:0BB1  2E C5 36 22 00           lds si, ptr cs:[0x22]
F37B:0BB6  C4 2C                    les bp, ptr [si]
F37B:0BB8  B8 10 00                 mov ax, 0x10
F37B:0BBB  26 03 46 06              add ax, word ptr es:[bp + 6]
F37B:0BBF  72 2C                    jb 0xbed
F37B:0BC1  26 8B 4E 14              mov cx, word ptr es:[bp + 0x14]
F37B:0BC5  26 8B 56 0E              mov dx, word ptr es:[bp + 0xe]
F37B:0BC9  03 C2                    add ax, dx
F37B:0BCB  72 20                    jb 0xbed
F37B:0BCD  05 03 00                 add ax, 3
F37B:0BD0  72 1B                    jb 0xbed
F37B:0BD2  E2 F5                    loop 0xbc9
F37B:0BD4  83 FA 00                 cmp dx, 0
F37B:0BD7  75 03                    jne 0xbdc
F37B:0BD9  05 04 00                 add ax, 4
F37B:0BDC  26 39 46 02              cmp word ptr es:[bp + 2], ax
F37B:0BE0  72 0B                    jb 0xbed
F37B:0BE2  26 8B 4E 02              mov cx, word ptr es:[bp + 2]
F37B:0BE6  49                       dec cx
F37B:0BE7  26 03 4E 00              add cx, word ptr es:[bp]
F37B:0BEB  73 03                    jae 0xbf0
F37B:0BED  E9 73 01                 jmp 0xd63
F37B:0BF0  26 8B 4E 02              mov cx, word ptr es:[bp + 2]
F37B:0BF4  26 8B 56 00              mov dx, word ptr es:[bp]
F37B:0BF8  8E DA                    mov ds, dx
F37B:0BFA  2B F6                    sub si, si
F37B:0BFC  89 34                    mov word ptr [si], si
F37B:0BFE  89 74 02                 mov word ptr [si + 2], si
F37B:0C01  89 74 04                 mov word ptr [si + 4], si
F37B:0C04  89 74 06                 mov word ptr [si + 6], si
F37B:0C07  89 74 08                 mov word ptr [si + 8], si
F37B:0C0A  89 74 0A                 mov word ptr [si + 0xa], si
F37B:0C0D  89 74 0C                 mov word ptr [si + 0xc], si
F37B:0C10  89 74 0E                 mov word ptr [si + 0xe], si
F37B:0C13  42                       inc dx
F37B:0C14  8E DA                    mov ds, dx
F37B:0C16  E2 E4                    loop 0xbfc
F37B:0C18  26 8B 56 00              mov dx, word ptr es:[bp]
F37B:0C1C  8E DA                    mov ds, dx
F37B:0C1E  FE 44 14                 inc byte ptr [si + 0x14]
F37B:0C21  26 8B 4E 18              mov cx, word ptr es:[bp + 0x18]
F37B:0C25  89 8C C8 00              mov word ptr [si + 0xc8], cx
F37B:0C29  26 8B 4E 1A              mov cx, word ptr es:[bp + 0x1a]
F37B:0C2D  89 8C CA 00              mov word ptr [si + 0xca], cx
F37B:0C31  FE 84 CC 00              inc byte ptr [si + 0xcc]
F37B:0C35  8D 4C 36                 lea cx, [si + 0x36]
F37B:0C38  89 4C 26                 mov word ptr [si + 0x26], cx
F37B:0C3B  89 4C 2C                 mov word ptr [si + 0x2c], cx
F37B:0C3E  83 C1 3F                 add cx, 0x3f
F37B:0C41  89 4C 28                 mov word ptr [si + 0x28], cx
F37B:0C44  8D 4C 76                 lea cx, [si + 0x76]
F37B:0C47  89 4C 2E                 mov word ptr [si + 0x2e], cx
F37B:0C4A  89 4C 32                 mov word ptr [si + 0x32], cx
F37B:0C4D  83 C1 3F                 add cx, 0x3f
F37B:0C50  89 4C 30                 mov word ptr [si + 0x30], cx
F37B:0C53  C6 84 B9 00 00           mov byte ptr [si + 0xb9], 0
F37B:0C58  26 83 7E 1C 00           cmp word ptr es:[bp + 0x1c], 0
F37B:0C5D  75 07                    jne 0xc66
F37B:0C5F  26 83 7E 1E 00           cmp word ptr es:[bp + 0x1e], 0
F37B:0C64  74 15                    je 0xc7b
F37B:0C66  C6 84 B9 00 01           mov byte ptr [si + 0xb9], 1
F37B:0C6B  26 8B 4E 1C              mov cx, word ptr es:[bp + 0x1c]
F37B:0C6F  89 8C BC 00              mov word ptr [si + 0xbc], cx
F37B:0C73  26 8B 4E 1E              mov cx, word ptr es:[bp + 0x1e]
F37B:0C77  89 8C BE 00              mov word ptr [si + 0xbe], cx
F37B:0C7B  C6 84 BA 00 00           mov byte ptr [si + 0xba], 0
F37B:0C80  26 83 7E 20 00           cmp word ptr es:[bp + 0x20], 0
F37B:0C85  75 07                    jne 0xc8e
F37B:0C87  26 83 7E 22 00           cmp word ptr es:[bp + 0x22], 0
F37B:0C8C  74 15                    je 0xca3
F37B:0C8E  C6 84 BA 00 01           mov byte ptr [si + 0xba], 1
F37B:0C93  26 8B 4E 20              mov cx, word ptr es:[bp + 0x20]
F37B:0C97  89 8C C0 00              mov word ptr [si + 0xc0], cx
F37B:0C9B  26 8B 4E 22              mov cx, word ptr es:[bp + 0x22]
F37B:0C9F  89 8C C2 00              mov word ptr [si + 0xc2], cx
F37B:0CA3  C6 84 BB 00 00           mov byte ptr [si + 0xbb], 0
F37B:0CA8  26 83 7E 24 00           cmp word ptr es:[bp + 0x24], 0
F37B:0CAD  75 07                    jne 0xcb6
F37B:0CAF  26 83 7E 26 00           cmp word ptr es:[bp + 0x26], 0
F37B:0CB4  74 15                    je 0xccb
F37B:0CB6  C6 84 BB 00 01           mov byte ptr [si + 0xbb], 1
F37B:0CBB  26 8B 4E 24              mov cx, word ptr es:[bp + 0x24]
F37B:0CBF  89 8C C4 00              mov word ptr [si + 0xc4], cx
F37B:0CC3  26 8B 4E 26              mov cx, word ptr es:[bp + 0x26]
F37B:0CC7  89 8C C6 00              mov word ptr [si + 0xc6], cx
F37B:0CCB  BF 00 01                 mov di, 0x100
F37B:0CCE  89 7C 02                 mov word ptr [si + 2], di
F37B:0CD1  89 7C 12                 mov word ptr [si + 0x12], di
F37B:0CD4  8B C2                    mov ax, dx
F37B:0CD6  26 03 46 02              add ax, word ptr es:[bp + 2]
F37B:0CDA  83 C2 10                 add dx, 0x10
F37B:0CDD  B1 04                    mov cl, 4
F37B:0CDF  26 8B 5E 0E              mov bx, word ptr es:[bp + 0xe]
F37B:0CE3  83 EB 01                 sub bx, 1
F37B:0CE6  79 06                    jns 0xcee
F37B:0CE8  BB 03 00                 mov bx, 3
F37B:0CEB  2D 04 00                 sub ax, 4
F37B:0CEE  D3 E3                    shl bx, cl
F37B:0CF0  26 8B 4E 14              mov cx, word ptr es:[bp + 0x14]
F37B:0CF4  89 3D                    mov word ptr [di], di
F37B:0CF6  83 05 30                 add word ptr [di], 0x30
F37B:0CF9  83 C2 03                 add dx, 3
F37B:0CFC  26 2B 46 0E              sub ax, word ptr es:[bp + 0xe]
F37B:0D00  89 5D 1C                 mov word ptr [di + 0x1c], bx
F37B:0D03  89 45 1E                 mov word ptr [di + 0x1e], ax
F37B:0D06  C7 45 0A 80 00           mov word ptr [di + 0xa], 0x80
F37B:0D0B  83 C7 30                 add di, 0x30
F37B:0D0E  E2 E4                    loop 0xcf4
F37B:0D10  89 75 D0                 mov word ptr [di - 0x30], si
F37B:0D13  C6 84 D6 00 00           mov byte ptr [si + 0xd6], 0
F37B:0D18  26 83 7E 06 00           cmp word ptr es:[bp + 6], 0
F37B:0D1D  74 1B                    je 0xd3a
F37B:0D1F  C6 84 D6 00 01           mov byte ptr [si + 0xd6], 1
F37B:0D24  26 8B 5E 06              mov bx, word ptr es:[bp + 6]
F37B:0D28  B9 04 00                 mov cx, 4
F37B:0D2B  D3 E3                    shl bx, cl
F37B:0D2D  03 FB                    add di, bx
F37B:0D2F  83 EB 02                 sub bx, 2
F37B:0D32  89 94 D2 00              mov word ptr [si + 0xd2], dx
F37B:0D36  89 9C D4 00              mov word ptr [si + 0xd4], bx
F37B:0D3A  8B C8                    mov cx, ax
F37B:0D3C  26 2B 4E 00              sub cx, word ptr es:[bp]
F37B:0D40  80 FD 0F                 cmp ch, 0xf
F37B:0D43  76 07                    jbe 0xd4c
F37B:0D45  B8 FF 0F                 mov ax, 0xfff
F37B:0D48  26 03 46 00              add ax, word ptr es:[bp]
F37B:0D4C  2B C2                    sub ax, dx
F37B:0D4E  72 13                    jb 0xd63
F37B:0D50  B1 04                    mov cl, 4
F37B:0D52  D3 E0                    shl ax, cl
F37B:0D54  89 44 10                 mov word ptr [si + 0x10], ax
F37B:0D57  89 7C 0E                 mov word ptr [si + 0xe], di
F37B:0D5A  B8 00 00                 mov ax, 0
F37B:0D5D  07                       pop es
F37B:0D5E  5A                       pop dx
F37B:0D5F  59                       pop cx
F37B:0D60  E9 E7 F3                 jmp 0x14a
F37B:0D63  B8 0F 00                 mov ax, 0xf
F37B:0D66  EB F5                    jmp 0xd5d

; -----------------------------------------------------------------------------
; vrtx_go (F37B:0D68, phys 0xF4518) -- vrtx_sc
; -----------------------------------------------------------------------------
vrtx_go:
F37B:0D68  FA                       cli
F37B:0D69  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:0D6C  C6 44 14 00              mov byte ptr [si + 0x14], 0
F37B:0D70  F7 45 0A 80 00           test word ptr [di + 0xa], 0x80
F37B:0D75  74 03                    je 0xd7a
F37B:0D77  E9 68 F4                 jmp 0x1e2
F37B:0D7A  E9 42 F4                 jmp 0x1bf
F37B:0D7D  51                       push cx
F37B:0D7E  FA                       cli
F37B:0D7F  8B 4C 10                 mov cx, word ptr [si + 0x10]
F37B:0D82  2B CB                    sub cx, bx
F37B:0D84  72 11                    jb 0xd97
F37B:0D86  89 4C 10                 mov word ptr [si + 0x10], cx
F37B:0D89  8B 7C 0E                 mov di, word ptr [si + 0xe]
F37B:0D8C  01 5C 0E                 add word ptr [si + 0xe], bx
F37B:0D8F  55                       push bp
F37B:0D90  8B EC                    mov bp, sp
F37B:0D92  83 46 04 02              add word ptr [bp + 4], 2
F37B:0D96  5D                       pop bp
F37B:0D97  FF 76 0E                 push word ptr [bp + 0xe]
F37B:0D9A  9D                       popf
F37B:0D9B  59                       pop cx
F37B:0D9C  C3                       ret
F37B:0D9D  8B C7                    mov ax, di
F37B:0D9F  8D 7C 0C                 lea di, [si + 0xc]
F37B:0DA2  8B 3D                    mov di, word ptr [di]
F37B:0DA4  83 FF 00                 cmp di, 0
F37B:0DA7  74 0D                    je 0xdb6
F37B:0DA9  3B 45 02                 cmp ax, word ptr [di + 2]
F37B:0DAC  75 F4                    jne 0xda2
F37B:0DAE  55                       push bp
F37B:0DAF  8B EC                    mov bp, sp
F37B:0DB1  83 46 02 02              add word ptr [bp + 2], 2
F37B:0DB5  5D                       pop bp
F37B:0DB6  B8 0E 00                 mov ax, 0xe
F37B:0DB9  C3                       ret
F37B:0DBA  8B C7                    mov ax, di
F37B:0DBC  8D 7C 0A                 lea di, [si + 0xa]
F37B:0DBF  8B 3D                    mov di, word ptr [di]
F37B:0DC1  83 FF 00                 cmp di, 0
F37B:0DC4  74 0D                    je 0xdd3
F37B:0DC6  3B 45 02                 cmp ax, word ptr [di + 2]
F37B:0DC9  75 F4                    jne 0xdbf
F37B:0DCB  55                       push bp
F37B:0DCC  8B EC                    mov bp, sp
F37B:0DCE  83 46 02 02              add word ptr [bp + 2], 2
F37B:0DD2  5D                       pop bp
F37B:0DD3  B8 0C 00                 mov ax, 0xc
F37B:0DD6  C3                       ret
F37B:0DD7  50                       push ax
F37B:0DD8  8B C7                    mov ax, di
F37B:0DDA  E8 DD FF                 call 0xdba
F37B:0DDD  EB 03                    jmp 0xde2
F37B:0DDF  FE 4D 04                 dec byte ptr [di + 4]
F37B:0DE2  58                       pop ax
F37B:0DE3  C3                       ret
F37B:0DE4  55                       push bp
F37B:0DE5  8B EC                    mov bp, sp
F37B:0DE7  83 46 02 02              add word ptr [bp + 2], 2
F37B:0DEB  8D 1C                    lea bx, [si]
F37B:0DED  80 FD 41                 cmp ch, 0x41
F37B:0DF0  74 4E                    je 0xe40
F37B:0DF2  83 46 02 02              add word ptr [bp + 2], 2
F37B:0DF6  80 F9 00                 cmp cl, 0
F37B:0DF9  75 18                    jne 0xe13
F37B:0DFB  3A E9                    cmp ch, cl
F37B:0DFD  75 38                    jne 0xe37
F37B:0DFF  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:0E02  8B 3F                    mov di, word ptr [bx]
F37B:0E04  3B 7C 12                 cmp di, word ptr [si + 0x12]
F37B:0E07  74 04                    je 0xe0d
F37B:0E09  8B DF                    mov bx, di
F37B:0E0B  EB F5                    jmp 0xe02
F37B:0E0D  2B C0                    sub ax, ax
F37B:0E0F  5D                       pop bp
F37B:0E10  C3                       ret
F37B:0E11  8B DF                    mov bx, di
F37B:0E13  8B 3F                    mov di, word ptr [bx]
F37B:0E15  83 FF 00                 cmp di, 0
F37B:0E18  74 1D                    je 0xe37
F37B:0E1A  3A 4D 09                 cmp cl, byte ptr [di + 9]
F37B:0E1D  75 F2                    jne 0xe11
F37B:0E1F  8B 6C 12                 mov bp, word ptr [si + 0x12]
F37B:0E22  3E 80 7E 0A 00           cmp byte ptr ds:[bp + 0xa], 0
F37B:0E27  75 09                    jne 0xe32
F37B:0E29  3E 8A 46 08              mov al, byte ptr ds:[bp + 8]
F37B:0E2D  3A 45 08                 cmp al, byte ptr [di + 8]
F37B:0E30  72 DB                    jb 0xe0d
F37B:0E32  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:0E35  EB D6                    jmp 0xe0d
F37B:0E37  B8 01 00                 mov ax, 1
F37B:0E3A  83 6E 02 04              sub word ptr [bp + 2], 4
F37B:0E3E  EB CF                    jmp 0xe0f
F37B:0E40  8B 7C 12                 mov di, word ptr [si + 0x12]
F37B:0E43  80 7D 0A 00              cmp byte ptr [di + 0xa], 0
F37B:0E47  75 05                    jne 0xe4e
F37B:0E49  3A 4D 08                 cmp cl, byte ptr [di + 8]
F37B:0E4C  77 03                    ja 0xe51
F37B:0E4E  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:0E51  8B 3F                    mov di, word ptr [bx]
F37B:0E53  83 FF 00                 cmp di, 0
F37B:0E56  74 B5                    je 0xe0d
F37B:0E58  3A 4D 08                 cmp cl, byte ptr [di + 8]
F37B:0E5B  74 B0                    je 0xe0d
F37B:0E5D  8B DF                    mov bx, di
F37B:0E5F  EB F0                    jmp 0xe51
F37B:0E61  80 4D 0A 20              or byte ptr [di + 0xa], 0x20
F37B:0E65  51                       push cx
F37B:0E66  52                       push dx
F37B:0E67  8D 5C 02                 lea bx, [si + 2]
F37B:0E6A  8B EB                    mov bp, bx
F37B:0E6C  8B 5F 02                 mov bx, word ptr [bx + 2]
F37B:0E6F  83 FB 00                 cmp bx, 0
F37B:0E72  74 14                    je 0xe88
F37B:0E74  2B 4F 22                 sub cx, word ptr [bx + 0x22]
F37B:0E77  1B 57 24                 sbb dx, word ptr [bx + 0x24]
F37B:0E7A  73 EE                    jae 0xe6a
F37B:0E7C  03 4F 22                 add cx, word ptr [bx + 0x22]
F37B:0E7F  13 57 24                 adc dx, word ptr [bx + 0x24]
F37B:0E82  29 4F 22                 sub word ptr [bx + 0x22], cx
F37B:0E85  19 57 24                 sbb word ptr [bx + 0x24], dx
F37B:0E88  89 4D 22                 mov word ptr [di + 0x22], cx
F37B:0E8B  89 55 24                 mov word ptr [di + 0x24], dx
F37B:0E8E  89 5D 02                 mov word ptr [di + 2], bx
F37B:0E91  3E 89 7E 02              mov word ptr ds:[bp + 2], di
F37B:0E95  5A                       pop dx
F37B:0E96  59                       pop cx
F37B:0E97  C3                       ret
F37B:0E98  55                       push bp
F37B:0E99  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:0E9C  C6 44 15 00              mov byte ptr [si + 0x15], 0
F37B:0EA0  8B 5C 18                 mov bx, word ptr [si + 0x18]
F37B:0EA3  83 FB 00                 cmp bx, 0
F37B:0EA6  74 39                    je 0xee1
F37B:0EA8  89 5C 16                 mov word ptr [si + 0x16], bx
F37B:0EAB  8B 2D                    mov bp, word ptr [di]
F37B:0EAD  83 FD 00                 cmp bp, 0
F37B:0EB0  74 2F                    je 0xee1
F37B:0EB2  50                       push ax
F37B:0EB3  3E 8A 46 08              mov al, byte ptr ds:[bp + 8]
F37B:0EB7  3A 45 08                 cmp al, byte ptr [di + 8]
F37B:0EBA  75 24                    jne 0xee0
F37B:0EBC  8D 1C                    lea bx, [si]
F37B:0EBE  EB 02                    jmp 0xec2
F37B:0EC0  8B 1F                    mov bx, word ptr [bx]
F37B:0EC2  3B 3F                    cmp di, word ptr [bx]
F37B:0EC4  75 FA                    jne 0xec0
F37B:0EC6  89 2F                    mov word ptr [bx], bp
F37B:0EC8  EB 02                    jmp 0xecc
F37B:0ECA  8B EB                    mov bp, bx
F37B:0ECC  3E 8B 5E 00              mov bx, word ptr ds:[bp]
F37B:0ED0  83 FB 00                 cmp bx, 0
F37B:0ED3  74 05                    je 0xeda
F37B:0ED5  3A 47 08                 cmp al, byte ptr [bx + 8]
F37B:0ED8  74 F0                    je 0xeca
F37B:0EDA  3E 89 7E 00              mov word ptr ds:[bp], di
F37B:0EDE  89 1D                    mov word ptr [di], bx
F37B:0EE0  58                       pop ax
F37B:0EE1  5D                       pop bp
F37B:0EE2  C3                       ret
F37B:0EE3  FE 44 23                 inc byte ptr [si + 0x23]
F37B:0EE6  8A 5D 0A                 mov bl, byte ptr [di + 0xa]
F37B:0EE9  80 E3 20                 and bl, 0x20
F37B:0EEC  74 26                    je 0xf14
F37B:0EEE  30 5D 0A                 xor byte ptr [di + 0xa], bl
F37B:0EF1  9C                       pushf
F37B:0EF2  FA                       cli
F37B:0EF3  8B 5D 02                 mov bx, word ptr [di + 2]
F37B:0EF6  83 FB 00                 cmp bx, 0
F37B:0EF9  74 12                    je 0xf0d
F37B:0EFB  8B 57 22                 mov dx, word ptr [bx + 0x22]
F37B:0EFE  03 55 22                 add dx, word ptr [di + 0x22]
F37B:0F01  89 57 22                 mov word ptr [bx + 0x22], dx
F37B:0F04  8B 57 24                 mov dx, word ptr [bx + 0x24]
F37B:0F07  13 55 24                 adc dx, word ptr [di + 0x24]
F37B:0F0A  89 57 24                 mov word ptr [bx + 0x24], dx
F37B:0F0D  8D 54 02                 lea dx, [si + 2]
F37B:0F10  E8 05 00                 call 0xf18
F37B:0F13  9D                       popf
F37B:0F14  FE 4C 23                 dec byte ptr [si + 0x23]
F37B:0F17  C3                       ret
F37B:0F18  8B DA                    mov bx, dx
F37B:0F1A  8B 57 02                 mov dx, word ptr [bx + 2]
F37B:0F1D  83 FA 00                 cmp dx, 0
F37B:0F20  74 0A                    je 0xf2c
F37B:0F22  3B D7                    cmp dx, di
F37B:0F24  75 F2                    jne 0xf18
F37B:0F26  8B 55 02                 mov dx, word ptr [di + 2]
F37B:0F29  89 57 02                 mov word ptr [bx + 2], dx
F37B:0F2C  C3                       ret
F37B:0F2D  8B 5C 12                 mov bx, word ptr [si + 0x12]
F37B:0F30  80 7F 0A 00              cmp byte ptr [bx + 0xa], 0
F37B:0F34  75 08                    jne 0xf3e
F37B:0F36  8A 5F 08                 mov bl, byte ptr [bx + 8]
F37B:0F39  3A 5D 08                 cmp bl, byte ptr [di + 8]
F37B:0F3C  72 03                    jb 0xf41
F37B:0F3E  FF 44 1A                 inc word ptr [si + 0x1a]
F37B:0F41  C3                       ret
F37B:0F42  83 F9 00                 cmp cx, 0
F37B:0F45  74 27                    je 0xf6e
F37B:0F47  8B 5C 12                 mov bx, word ptr [si + 0x12]
F37B:0F4A  83 7F 0A 00              cmp word ptr [bx + 0xa], 0
F37B:0F4E  75 1E                    jne 0xf6e
F37B:0F50  80 FD 41                 cmp ch, 0x41
F37B:0F53  74 11                    je 0xf66
F37B:0F55  3A 4F 09                 cmp cl, byte ptr [bx + 9]
F37B:0F58  74 14                    je 0xf6e
F37B:0F5A  52                       push dx
F37B:0F5B  8A 75 08                 mov dh, byte ptr [di + 8]
F37B:0F5E  3A 77 08                 cmp dh, byte ptr [bx + 8]
F37B:0F61  5A                       pop dx
F37B:0F62  77 0A                    ja 0xf6e
F37B:0F64  EB 05                    jmp 0xf6b
F37B:0F66  3A 4F 08                 cmp cl, byte ptr [bx + 8]
F37B:0F69  73 03                    jae 0xf6e
F37B:0F6B  FF 4C 1A                 dec word ptr [si + 0x1a]
F37B:0F6E  C3                       ret
F37B:0F6F  56                       push si
F37B:0F70  52                       push dx
F37B:0F71  54                       push sp
F37B:0F72  58                       pop ax
F37B:0F73  2F                       das
F37B:0F74  38                       db 0x38
F37B:0F75  36                       db 0x36
F37B:0F76  2C                       db 0x2C
; --- Data: VRTX/86 copyright string (F37B:0F77..F37B:0FA7) ---
F37B:0F77  38 38 20 52 65 76 2E 20  db 0x38,0x38,0x20,0x52,0x65,0x76,0x2E,0x20  ; 88 Rev. 
F37B:0F7F  33 2E 30 34 20 43 6F 70  db 0x33,0x2E,0x30,0x34,0x20,0x43,0x6F,0x70  ; 3.04 Cop
F37B:0F87  79 72 69 67 68 74 20 31  db 0x79,0x72,0x69,0x67,0x68,0x74,0x20,0x31  ; yright 1
F37B:0F8F  39 38 35 20 48 75 6E 74  db 0x39,0x38,0x35,0x20,0x48,0x75,0x6E,0x74  ; 985 Hunt
F37B:0F97  65 72 20 26 20 52 65 61  db 0x65,0x72,0x20,0x26,0x20,0x52,0x65,0x61  ; er & Rea
F37B:0F9F  64 79 2C 20 49 6E 63 2E  db 0x64,0x79,0x2C,0x20,0x49,0x6E,0x63,0x2E  ; dy, Inc.
F37B:0FA7  90                       db 0x90  ; .
; --- Data: VRTX/86 64-entry syscall dispatch jump table (F37B:0FA8..F37B:1027) ---
F37B:0FA8  7A 02 5C 03 F2 03 1E 04  db 0x7A,0x02,0x5C,0x03,0xF2,0x03,0x1E,0x04  ; z.\.....
F37B:0FB0  40 04 6F 04 9F 04 CD 04  db 0x40,0x04,0x6F,0x04,0x9F,0x04,0xCD,0x04  ; @.o.....
F37B:0FB8  3F 05 E0 05 51 06 5D 06  db 0x3F,0x05,0xE0,0x05,0x51,0x06,0x5D,0x06  ; ?...Q.].
F37B:0FC0  69 06 83 06 D9 06 2D 07  db 0x69,0x06,0x83,0x06,0xD9,0x06,0x2D,0x07  ; i.....-.
F37B:0FC8  46 01 AC 00 51 07 09 08  db 0x46,0x01,0xAC,0x00,0x51,0x07,0x09,0x08  ; F...Q...
F37B:0FD0  68 08 DC 08 40 00 46 01  db 0x68,0x08,0xDC,0x08,0x40,0x00,0x46,0x01  ; h...@.F.
F37B:0FD8  46 01 46 01 46 01 46 01  db 0x46,0x01,0x46,0x01,0x46,0x01,0x46,0x01  ; F.F.F.F.
F37B:0FE0  46 01 46 01 46 01 46 01  db 0x46,0x01,0x46,0x01,0x46,0x01,0x46,0x01  ; F.F.F.F.
F37B:0FE8  E8 08 F3 08 05 09 57 09  db 0xE8,0x08,0xF3,0x08,0x05,0x09,0x57,0x09  ; ......W.
F37B:0FF0  46 01 E8 09 08 0A B2 0A  db 0x46,0x01,0xE8,0x09,0x08,0x0A,0xB2,0x0A  ; F.......
F37B:0FF8  14 0B 29 0B 6C 0B 46 01  db 0x14,0x0B,0x29,0x0B,0x6C,0x0B,0x46,0x01  ; ..).l.F.
F37B:1000  46 01 46 01 46 01 46 01  db 0x46,0x01,0x46,0x01,0x46,0x01,0x46,0x01  ; F.F.F.F.
F37B:1008  A9 0B 68 0D 46 01 46 01  db 0xA9,0x0B,0x68,0x0D,0x46,0x01,0x46,0x01  ; ..h.F.F.
F37B:1010  46 01 46 01 46 01 46 01  db 0x46,0x01,0x46,0x01,0x46,0x01,0x46,0x01  ; F.F.F.F.
F37B:1018  46 01 46 01 46 01 46 01  db 0x46,0x01,0x46,0x01,0x46,0x01,0x46,0x01  ; F.F.F.F.
F37B:1020  46 01 46 01 46 01 46 01  db 0x46,0x01,0x46,0x01,0x46,0x01,0x46,0x01  ; F.F.F.F.
; --- Data: Alignment pad (F37B:1028..F37B:102F) ---
F37B:1028  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
