; =============================================================================
; Tektronix 11801 Executive Processor (EXP - Intel 80286 + 80287 Real Mode)
; Intel iC-86 C Runtime Library, String/Memory ASM, ctype Table, Switch Helpers,
; and Hardware 80287 Floating-Point Coprocessor Support Routines.
;
; Segments: F7F2, F7F8, F7FE, F800, F818, F820, F82B (incl. ctype @ 0xF8310),
;           F98B, F9A4, F9C3, F9C6, F9CA (80287 FPU helpers), F9E6 (switch/math).
; Byte-exact disassembly verified against firmware/exp_bank0_80286.bin.
; =============================================================================

; -----------------------------------------------------------------------------
; sub_F7F2_0000 (F7F2:0000, phys 0xF7F20) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F7F2_0000:
F7F2:0000  56                       push si
F7F2:0001  57                       push di
F7F2:0002  55                       push bp
F7F2:0003  8B EC                    mov bp, sp
F7F2:0005  C5 76 0C                 lds si, ptr [bp + 0xc]
F7F2:0008  8B 3C                    mov di, word ptr [si]
F7F2:000A  D1 E7                    shl di, 1
F7F2:000C  03 7E 12                 add di, word ptr [bp + 0x12]
F7F2:000F  8E 5E 14                 mov ds, word ptr [bp + 0x14]
F7F2:0012  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7F2:0015  89 05                    mov word ptr [di], ax
F7F2:0017  8B 76 10                 mov si, word ptr [bp + 0x10]
F7F2:001A  4E                       dec si
F7F2:001B  C5 7E 0C                 lds di, ptr [bp + 0xc]
F7F2:001E  8B 05                    mov ax, word ptr [di]
F7F2:0020  40                       inc ax
F7F2:0021  23 C6                    and ax, si
F7F2:0023  89 05                    mov word ptr [di], ax
F7F2:0025  5D                       pop bp
F7F2:0026  5F                       pop di
F7F2:0027  5E                       pop si
F7F2:0028  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7F2_0029 (F7F2:0029, phys 0xF7F49) -- farcall(3)
; -----------------------------------------------------------------------------
sub_F7F2_0029:
F7F2:0029  56                       push si
F7F2:002A  57                       push di
F7F2:002B  55                       push bp
F7F2:002C  8B EC                    mov bp, sp
F7F2:002E  50                       push ax
F7F2:002F  C4 76 0A                 les si, ptr [bp + 0xa]
F7F2:0032  26 8B 3C                 mov di, word ptr es:[si]
F7F2:0035  D1 E7                    shl di, 1
F7F2:0037  03 7E 10                 add di, word ptr [bp + 0x10]
F7F2:003A  8E 5E 12                 mov ds, word ptr [bp + 0x12]
F7F2:003D  8B 05                    mov ax, word ptr [di]
F7F2:003F  89 46 FE                 mov word ptr [bp - 2], ax
F7F2:0042  8B 76 0E                 mov si, word ptr [bp + 0xe]
F7F2:0045  4E                       dec si
F7F2:0046  C5 7E 0A                 lds di, ptr [bp + 0xa]
F7F2:0049  8B 05                    mov ax, word ptr [di]
F7F2:004B  40                       inc ax
F7F2:004C  23 C6                    and ax, si
F7F2:004E  89 05                    mov word ptr [di], ax
F7F2:0050  8B 46 FE                 mov ax, word ptr [bp - 2]
F7F2:0053  8B E5                    mov sp, bp
F7F2:0055  5D                       pop bp
F7F2:0056  5F                       pop di
F7F2:0057  5E                       pop si
F7F2:0058  CB                       retf
F7F2:0059  FF                       db 0xFF
F7F2:005A  FF                       db 0xFF
F7F2:005B  FF                       db 0xFF
F7F2:005C  FF                       db 0xFF
F7F2:005D  FF                       db 0xFF
F7F2:005E  FF                       db 0xFF
F7F2:005F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F7F8_0000 (F7F8:0000, phys 0xF7F80) -- prologue
; -----------------------------------------------------------------------------
sub_F7F8_0000:
F7F8:0000  56                       push si
F7F8:0001  57                       push di
F7F8:0002  55                       push bp
F7F8:0003  8B EC                    mov bp, sp
F7F8:0005  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7F8:0008  2B D2                    sub dx, dx
F7F8:000A  2E C5 3E 5A 00           lds di, ptr cs:[0x5a]
F7F8:000F  89 05                    mov word ptr [di], ax
F7F8:0011  89 55 02                 mov word ptr [di + 2], dx
F7F8:0014  5D                       pop bp
F7F8:0015  5F                       pop di
F7F8:0016  5E                       pop si
F7F8:0017  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7F8_0018 (F7F8:0018, phys 0xF7F98) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F7F8_0018:
F7F8:0018  56                       push si
F7F8:0019  57                       push di
F7F8:001A  55                       push bp
F7F8:001B  8B EC                    mov bp, sp
F7F8:001D  B8 19 00                 mov ax, 0x19
F7F8:0020  50                       push ax
F7F8:0021  B8 0D 66                 mov ax, 0x660d
F7F8:0024  50                       push ax
F7F8:0025  2E C5 3E 5A 00           lds di, ptr cs:[0x5a]
F7F8:002A  FF 75 02                 push word ptr [di + 2]
F7F8:002D  FF 35                    push word ptr [di]
F7F8:002F  9A 40 00 A4 F9           lcall 0xf9a4, 0x40
F7F8:0034  83 C4 08                 add sp, 8
F7F8:0037  05 EB 62                 add ax, 0x62eb
F7F8:003A  81 D2 19 36              adc dx, 0x3619
F7F8:003E  2E C5 3E 5A 00           lds di, ptr cs:[0x5a]
F7F8:0043  89 05                    mov word ptr [di], ax
F7F8:0045  89 55 02                 mov word ptr [di + 2], dx
F7F8:0048  B9 11 00                 mov cx, 0x11
F7F8:004B  D1 FA                    sar dx, 1
F7F8:004D  D1 D8                    rcr ax, 1
F7F8:004F  E2 FA                    loop 0x4b
F7F8:0051  25 FF 7F                 and ax, 0x7fff
F7F8:0054  2B D2                    sub dx, dx
F7F8:0056  5D                       pop bp
F7F8:0057  5F                       pop di
F7F8:0058  5E                       pop si
F7F8:0059  CB                       retf
F7F8:005A  00 00                    add byte ptr [bx + si], al
F7F8:005C  61                       popaw
F7F8:005D  1B FF                    sbb di, di
F7F8:005F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F7FE_0000 (F7FE:0000, phys 0xF7FE0) -- farcall(7)
; -----------------------------------------------------------------------------
sub_F7FE_0000:
F7FE:0000  56                       push si
F7FE:0001  57                       push di
F7FE:0002  55                       push bp
F7FE:0003  8B EC                    mov bp, sp
F7FE:0005  83 7E 0A 00              cmp word ptr [bp + 0xa], 0
F7FE:0009  7D 07                    jge 0x12
F7FE:000B  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7FE:000E  F7 D8                    neg ax
F7FE:0010  EB 03                    jmp 0x15
F7FE:0012  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7FE:0015  5D                       pop bp
F7FE:0016  5F                       pop di
F7FE:0017  5E                       pop si
F7FE:0018  CB                       retf
F7FE:0019  FF                       db 0xFF
F7FE:001A  FF                       db 0xFF
F7FE:001B  FF                       db 0xFF
F7FE:001C  FF                       db 0xFF
F7FE:001D  FF                       db 0xFF
F7FE:001E  FF                       db 0xFF
F7FE:001F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F800_0000 (F800:0000, phys 0xF8000) -- farcall(2)
; -----------------------------------------------------------------------------
sub_F800_0000:
F800:0000  56                       push si
F800:0001  57                       push di
F800:0002  55                       push bp
F800:0003  8B EC                    mov bp, sp
F800:0005  83 EC 18                 sub sp, 0x18
F800:0008  9B                       wait
F800:0009  D9 EE                    fldz
F800:000B  9B                       wait
F800:000C  DD 5E F0                 fstp qword ptr [bp - 0x10]
F800:000F  2B FF                    sub di, di
F800:0011  2B C0                    sub ax, ax
F800:0013  89 46 F8                 mov word ptr [bp - 8], ax
F800:0016  89 46 FA                 mov word ptr [bp - 6], ax
F800:0019  89 46 FC                 mov word ptr [bp - 4], ax
F800:001C  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F800:001F  8A 07                    mov al, byte ptr [bx]
F800:0021  98                       cwde
F800:0022  8B F0                    mov si, ax
F800:0024  83 FE 20                 cmp si, 0x20
F800:0027  74 05                    je 0x2e
F800:0029  83 FE 09                 cmp si, 9
F800:002C  75 05                    jne 0x33
F800:002E  FF 46 0A                 inc word ptr [bp + 0xa]
F800:0031  EB E9                    jmp 0x1c
F800:0033  83 FE 2B                 cmp si, 0x2b
F800:0036  74 0A                    je 0x42
F800:0038  83 FE 2D                 cmp si, 0x2d
F800:003B  75 10                    jne 0x4d
F800:003D  C7 46 FC 01 00           mov word ptr [bp - 4], 1
F800:0042  FF 46 0A                 inc word ptr [bp + 0xa]
F800:0045  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F800:0048  8A 07                    mov al, byte ptr [bx]
F800:004A  98                       cwde
F800:004B  8B F0                    mov si, ax
F800:004D  83 FE 30                 cmp si, 0x30
F800:0050  7C 32                    jl 0x84
F800:0052  83 FE 39                 cmp si, 0x39
F800:0055  7F 2D                    jg 0x84
F800:0057  9B                       wait
F800:0058  2E DD 06 6C 01           fld qword ptr cs:[0x16c]
F800:005D  9B                       wait
F800:005E  DC 4E F0                 fmul qword ptr [bp - 0x10]
F800:0061  9B                       wait
F800:0062  DD 5E F0                 fstp qword ptr [bp - 0x10]
F800:0065  8B C6                    mov ax, si
F800:0067  2D 30 00                 sub ax, 0x30
F800:006A  50                       push ax
F800:006B  9A 20 00 CA F9           lcall 0xf9ca, 0x20
F800:0070  83 C4 02                 add sp, 2
F800:0073  9B                       wait
F800:0074  DC 46 F0                 fadd qword ptr [bp - 0x10]
F800:0077  9B                       wait
F800:0078  DD 5E F0                 fstp qword ptr [bp - 0x10]
F800:007B  83 7E F8 00              cmp word ptr [bp - 8], 0
F800:007F  74 C1                    je 0x42
F800:0081  4F                       dec di
F800:0082  EB BE                    jmp 0x42
F800:0084  83 FE 2E                 cmp si, 0x2e
F800:0087  75 0D                    jne 0x96
F800:0089  83 7E F8 00              cmp word ptr [bp - 8], 0
F800:008D  75 07                    jne 0x96
F800:008F  C7 46 F8 01 00           mov word ptr [bp - 8], 1
F800:0094  EB AC                    jmp 0x42
F800:0096  83 FE 65                 cmp si, 0x65
F800:0099  74 05                    je 0xa0
F800:009B  83 FE 45                 cmp si, 0x45
F800:009E  75 6A                    jne 0x10a
F800:00A0  FF 46 0A                 inc word ptr [bp + 0xa]
F800:00A3  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F800:00A6  8A 07                    mov al, byte ptr [bx]
F800:00A8  98                       cwde
F800:00A9  8B F0                    mov si, ax
F800:00AB  83 FE 2B                 cmp si, 0x2b
F800:00AE  75 08                    jne 0xb8
F800:00B0  FF 46 0A                 inc word ptr [bp + 0xa]
F800:00B3  8B 5E 0A                 mov bx, word ptr [bp + 0xa]
F800:00B6  EB 10                    jmp 0xc8
F800:00B8  83 FE 2D                 cmp si, 0x2d
F800:00BB  75 10                    jne 0xcd
F800:00BD  C7 46 FA 01 00           mov word ptr [bp - 6], 1
F800:00C2  FF 46 0A                 inc word ptr [bp + 0xa]
F800:00C5  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F800:00C8  8A 07                    mov al, byte ptr [bx]
F800:00CA  98                       cwde
F800:00CB  8B F0                    mov si, ax
F800:00CD  C7 46 FE 00 00           mov word ptr [bp - 2], 0
F800:00D2  83 FE 30                 cmp si, 0x30
F800:00D5  7C 25                    jl 0xfc
F800:00D7  83 FE 39                 cmp si, 0x39
F800:00DA  7F 20                    jg 0xfc
F800:00DC  8B 46 FE                 mov ax, word ptr [bp - 2]
F800:00DF  2E F7 2E 74 01           imul word ptr cs:[0x174]
F800:00E4  89 46 FE                 mov word ptr [bp - 2], ax
F800:00E7  8B C6                    mov ax, si
F800:00E9  2D 30 00                 sub ax, 0x30
F800:00EC  01 46 FE                 add word ptr [bp - 2], ax
F800:00EF  FF 46 0A                 inc word ptr [bp + 0xa]
F800:00F2  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F800:00F5  8A 07                    mov al, byte ptr [bx]
F800:00F7  98                       cwde
F800:00F8  8B F0                    mov si, ax
F800:00FA  EB D6                    jmp 0xd2
F800:00FC  83 7E FA 00              cmp word ptr [bp - 6], 0
F800:0100  74 05                    je 0x107
F800:0102  2B 7E FE                 sub di, word ptr [bp - 2]
F800:0105  EB 03                    jmp 0x10a
F800:0107  03 7E FE                 add di, word ptr [bp - 2]
F800:010A  0B FF                    or di, di
F800:010C  7E 17                    jle 0x125
F800:010E  8B C7                    mov ax, di
F800:0110  4F                       dec di
F800:0111  0B C0                    or ax, ax
F800:0113  74 3D                    je 0x152
F800:0115  9B                       wait
F800:0116  2E DD 06 6C 01           fld qword ptr cs:[0x16c]
F800:011B  9B                       wait
F800:011C  DC 4E F0                 fmul qword ptr [bp - 0x10]
F800:011F  9B                       wait
F800:0120  DD 5E F0                 fstp qword ptr [bp - 0x10]
F800:0123  EB E9                    jmp 0x10e
F800:0125  0B FF                    or di, di
F800:0127  7D 29                    jge 0x152
F800:0129  9B                       wait
F800:012A  2E DD 06 76 01           fld qword ptr cs:[0x176]
F800:012F  9B                       wait
F800:0130  DD 5E E8                 fstp qword ptr [bp - 0x18]
F800:0133  8B C7                    mov ax, di
F800:0135  47                       inc di
F800:0136  0B C0                    or ax, ax
F800:0138  7D 0C                    jge 0x146
F800:013A  9B                       wait
F800:013B  2E DD 06 6C 01           fld qword ptr cs:[0x16c]
F800:0140  9B                       wait
F800:0141  DC 4E E8                 fmul qword ptr [bp - 0x18]
F800:0144  EB E9                    jmp 0x12f
F800:0146  9B                       wait
F800:0147  DD 46 E8                 fld qword ptr [bp - 0x18]
F800:014A  9B                       wait
F800:014B  DC 7E F0                 fdivr qword ptr [bp - 0x10]
F800:014E  9B                       wait
F800:014F  DD 5E F0                 fstp qword ptr [bp - 0x10]
F800:0152  83 7E FC 00              cmp word ptr [bp - 4], 0
F800:0156  74 09                    je 0x161
F800:0158  9B                       wait
F800:0159  DD 46 F0                 fld qword ptr [bp - 0x10]
F800:015C  9B                       wait
F800:015D  D9 E0                    fchs
F800:015F  EB 04                    jmp 0x165
F800:0161  9B                       wait
F800:0162  DD 46 F0                 fld qword ptr [bp - 0x10]
F800:0165  8B E5                    mov sp, bp
F800:0167  5D                       pop bp
F800:0168  5F                       pop di
F800:0169  5E                       pop si
F800:016A  CB                       retf
F800:016B  FF 00                    inc word ptr [bx + si]
F800:016D  00 00                    add byte ptr [bx + si], al
F800:016F  00 00                    add byte ptr [bx + si], al
F800:0171  00 24                    add byte ptr [si], ah
F800:0173  40                       inc ax
F800:0174  0A 00                    or al, byte ptr [bx + si]
F800:0176  00 00                    add byte ptr [bx + si], al
F800:0178  00 00                    add byte ptr [bx + si], al
F800:017A  00 00                    add byte ptr [bx + si], al
F800:017C  F0                       db 0xF0
F800:017D  3F                       aas
F800:017E  FF                       db 0xFF
F800:017F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F818_0000 (F818:0000, phys 0xF8180) -- farcall(14)
; -----------------------------------------------------------------------------
sub_F818_0000:
F818:0000  56                       push si
F818:0001  57                       push di
F818:0002  55                       push bp
F818:0003  8B EC                    mov bp, sp
F818:0005  50                       push ax
F818:0006  2B C0                    sub ax, ax
F818:0008  89 46 FE                 mov word ptr [bp - 2], ax
F818:000B  8B F0                    mov si, ax
F818:000D  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F818:0010  8A 07                    mov al, byte ptr [bx]
F818:0012  98                       cwde
F818:0013  8B F8                    mov di, ax
F818:0015  3D 20 00                 cmp ax, 0x20
F818:0018  74 05                    je 0x1f
F818:001A  83 FF 09                 cmp di, 9
F818:001D  75 05                    jne 0x24
F818:001F  FF 46 0A                 inc word ptr [bp + 0xa]
F818:0022  EB E9                    jmp 0xd
F818:0024  83 FF 2D                 cmp di, 0x2d
F818:0027  75 07                    jne 0x30
F818:0029  C7 46 FE 01 00           mov word ptr [bp - 2], 1
F818:002E  EB 05                    jmp 0x35
F818:0030  83 FF 2B                 cmp di, 0x2b
F818:0033  75 03                    jne 0x38
F818:0035  FF 46 0A                 inc word ptr [bp + 0xa]
F818:0038  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F818:003B  FF 46 0A                 inc word ptr [bp + 0xa]
F818:003E  8A 07                    mov al, byte ptr [bx]
F818:0040  98                       cwde
F818:0041  8B F8                    mov di, ax
F818:0043  3D 30 00                 cmp ax, 0x30
F818:0046  7C 17                    jl 0x5f
F818:0048  83 FF 39                 cmp di, 0x39
F818:004B  7F 12                    jg 0x5f
F818:004D  8B CF                    mov cx, di
F818:004F  83 E9 30                 sub cx, 0x30
F818:0052  8B C6                    mov ax, si
F818:0054  2E F7 2E 74 00           imul word ptr cs:[0x74]
F818:0059  2B C1                    sub ax, cx
F818:005B  8B F0                    mov si, ax
F818:005D  EB D9                    jmp 0x38
F818:005F  83 7E FE 00              cmp word ptr [bp - 2], 0
F818:0063  75 06                    jne 0x6b
F818:0065  8B C6                    mov ax, si
F818:0067  F7 D8                    neg ax
F818:0069  8B F0                    mov si, ax
F818:006B  8B C6                    mov ax, si
F818:006D  8B E5                    mov sp, bp
F818:006F  5D                       pop bp
F818:0070  5F                       pop di
F818:0071  5E                       pop si
F818:0072  CB                       retf
F818:0073  FF 0A                    dec word ptr [bp + si]
F818:0075  00 FF                    add bh, bh
F818:0077  FF                       db 0xFF
F818:0078  FF                       db 0xFF
F818:0079  FF                       db 0xFF
F818:007A  FF                       db 0xFF
F818:007B  FF                       db 0xFF
F818:007C  FF                       db 0xFF
F818:007D  FF                       db 0xFF
F818:007E  FF                       db 0xFF
F818:007F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F820_0000 (F820:0000, phys 0xF8200) -- farcall(2)
; -----------------------------------------------------------------------------
sub_F820_0000:
F820:0000  56                       push si
F820:0001  57                       push di
F820:0002  55                       push bp
F820:0003  8B EC                    mov bp, sp
F820:0005  83 EC 08                 sub sp, 8
F820:0008  2B C9                    sub cx, cx
F820:000A  8B F9                    mov di, cx
F820:000C  8B C1                    mov ax, cx
F820:000E  99                       cdq
F820:000F  89 46 FC                 mov word ptr [bp - 4], ax
F820:0012  89 56 FE                 mov word ptr [bp - 2], dx
F820:0015  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F820:0018  8A 07                    mov al, byte ptr [bx]
F820:001A  98                       cwde
F820:001B  8B F0                    mov si, ax
F820:001D  3D 20 00                 cmp ax, 0x20
F820:0020  74 05                    je 0x27
F820:0022  83 FE 09                 cmp si, 9
F820:0025  75 05                    jne 0x2c
F820:0027  FF 46 0A                 inc word ptr [bp + 0xa]
F820:002A  EB E9                    jmp 0x15
F820:002C  83 FE 2D                 cmp si, 0x2d
F820:002F  75 05                    jne 0x36
F820:0031  BF 01 00                 mov di, 1
F820:0034  EB 05                    jmp 0x3b
F820:0036  83 FE 2B                 cmp si, 0x2b
F820:0039  75 03                    jne 0x3e
F820:003B  FF 46 0A                 inc word ptr [bp + 0xa]
F820:003E  C5 5E 0A                 lds bx, ptr [bp + 0xa]
F820:0041  FF 46 0A                 inc word ptr [bp + 0xa]
F820:0044  8A 07                    mov al, byte ptr [bx]
F820:0046  98                       cwde
F820:0047  8B F0                    mov si, ax
F820:0049  3D 30 00                 cmp ax, 0x30
F820:004C  7C 38                    jl 0x86
F820:004E  83 FE 39                 cmp si, 0x39
F820:0051  7F 33                    jg 0x86
F820:0053  8B C6                    mov ax, si
F820:0055  99                       cdq
F820:0056  89 46 F8                 mov word ptr [bp - 8], ax
F820:0059  89 56 FA                 mov word ptr [bp - 6], dx
F820:005C  B8 00 00                 mov ax, 0
F820:005F  50                       push ax
F820:0060  B8 0A 00                 mov ax, 0xa
F820:0063  50                       push ax
F820:0064  FF 76 FE                 push word ptr [bp - 2]
F820:0067  FF 76 FC                 push word ptr [bp - 4]
F820:006A  9A 40 00 A4 F9           lcall 0xf9a4, 0x40
F820:006F  83 C4 08                 add sp, 8
F820:0072  2B 46 F8                 sub ax, word ptr [bp - 8]
F820:0075  1B 56 FA                 sbb dx, word ptr [bp - 6]
F820:0078  05 30 00                 add ax, 0x30
F820:007B  83 D2 00                 adc dx, 0
F820:007E  89 46 FC                 mov word ptr [bp - 4], ax
F820:0081  89 56 FE                 mov word ptr [bp - 2], dx
F820:0084  EB B8                    jmp 0x3e
F820:0086  0B FF                    or di, di
F820:0088  75 13                    jne 0x9d
F820:008A  8B 46 FC                 mov ax, word ptr [bp - 4]
F820:008D  8B 56 FE                 mov dx, word ptr [bp - 2]
F820:0090  F7 DA                    neg dx
F820:0092  F7 D8                    neg ax
F820:0094  83 DA 00                 sbb dx, 0
F820:0097  89 46 FC                 mov word ptr [bp - 4], ax
F820:009A  89 56 FE                 mov word ptr [bp - 2], dx
F820:009D  8B 46 FC                 mov ax, word ptr [bp - 4]
F820:00A0  8B 56 FE                 mov dx, word ptr [bp - 2]
F820:00A3  8B E5                    mov sp, bp
F820:00A5  5D                       pop bp
F820:00A6  5F                       pop di
F820:00A7  5E                       pop si
F820:00A8  CB                       retf
F820:00A9  FF                       db 0xFF
F820:00AA  FF                       db 0xFF
F820:00AB  FF                       db 0xFF
F820:00AC  FF                       db 0xFF
F820:00AD  FF                       db 0xFF
F820:00AE  FF                       db 0xFF
F820:00AF  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F82B_0000 (F82B:0000, phys 0xF82B0) -- farcall(2)
; -----------------------------------------------------------------------------
sub_F82B_0000:
F82B:0000  56                       push si
F82B:0001  57                       push di
F82B:0002  55                       push bp
F82B:0003  8B EC                    mov bp, sp
F82B:0005  83 EC 08                 sub sp, 8
F82B:0008  16                       push ss
F82B:0009  8D 46 F8                 lea ax, [bp - 8]
F82B:000C  50                       push ax
F82B:000D  9B                       wait
F82B:000E  DD 46 0A                 fld qword ptr [bp + 0xa]
F82B:0011  9A 11 00 CA F9           lcall 0xf9ca, 0x11
F82B:0016  9A 6E 01 CA F9           lcall 0xf9ca, 0x16e
F82B:001B  83 C4 0C                 add sp, 0xc
F82B:001E  9B                       wait
F82B:001F  2E DC 1E 44 00           fcomp qword ptr cs:[0x44]
F82B:0024  9A 04 00 CA F9           lcall 0xf9ca, 4
F82B:0029  74 0E                    je 0x39
F82B:002B  9B                       wait
F82B:002C  2E DD 06 4C 00           fld qword ptr cs:[0x4c]
F82B:0031  9B                       wait
F82B:0032  DC 46 F8                 fadd qword ptr [bp - 8]
F82B:0035  9B                       wait
F82B:0036  DD 5E F8                 fstp qword ptr [bp - 8]
F82B:0039  9B                       wait
F82B:003A  DD 46 F8                 fld qword ptr [bp - 8]
F82B:003D  8B E5                    mov sp, bp
F82B:003F  5D                       pop bp
F82B:0040  5F                       pop di
F82B:0041  5E                       pop si
F82B:0042  CB                       retf
F82B:0043  FF 00                    inc word ptr [bx + si]
F82B:0045  00 00                    add byte ptr [bx + si], al
F82B:0047  00 00                    add byte ptr [bx + si], al
F82B:0049  00 00                    add byte ptr [bx + si], al
F82B:004B  00 00                    add byte ptr [bx + si], al
F82B:004D  00 00                    add byte ptr [bx + si], al
F82B:004F  00                       db 0x00
; --- Data: IEEE754 const & ASCII ctype classification table (F82B:0050..F82B:00EF) ---
F82B:0050  00 00 F0 3F FF FF FF FF  db 0x00,0x00,0xF0,0x3F,0xFF,0xFF,0xFF,0xFF  ; ...?....
F82B:0058  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
F82B:0060  00 40 40 40 40 40 40 40  db 0x00,0x40,0x40,0x40,0x40,0x40,0x40,0x40  ; .@@@@@@@
F82B:0068  40 40 50 50 50 50 50 40  db 0x40,0x40,0x50,0x50,0x50,0x50,0x50,0x40  ; @@PPPPP@
F82B:0070  40 40 40 40 40 40 40 40  db 0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40  ; @@@@@@@@
F82B:0078  40 40 40 40 40 40 40 40  db 0x40,0x40,0x40,0x40,0x40,0x40,0x40,0x40  ; @@@@@@@@
F82B:0080  40 90 20 20 20 20 20 20  db 0x40,0x90,0x20,0x20,0x20,0x20,0x20,0x20  ; @.      
F82B:0088  20 20 20 20 20 20 20 20  db 0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20  ;         
F82B:0090  20 08 08 08 08 08 08 08  db 0x20,0x08,0x08,0x08,0x08,0x08,0x08,0x08  ;  .......
F82B:0098  08 08 08 20 20 20 20 20  db 0x08,0x08,0x08,0x20,0x20,0x20,0x20,0x20  ; ...     
F82B:00A0  20 20 01 01 01 01 01 01  db 0x20,0x20,0x01,0x01,0x01,0x01,0x01,0x01  ;   ......
F82B:00A8  01 01 01 01 01 01 01 01  db 0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01  ; ........
F82B:00B0  01 01 01 01 01 01 01 01  db 0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01  ; ........
F82B:00B8  01 01 01 01 20 20 20 20  db 0x01,0x01,0x01,0x01,0x20,0x20,0x20,0x20  ; ....    
F82B:00C0  20 20 02 02 02 02 02 02  db 0x20,0x20,0x02,0x02,0x02,0x02,0x02,0x02  ;   ......
F82B:00C8  02 02 02 02 02 02 02 02  db 0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x02  ; ........
F82B:00D0  02 02 02 02 02 02 02 02  db 0x02,0x02,0x02,0x02,0x02,0x02,0x02,0x02  ; ........
F82B:00D8  02 02 02 02 20 20 20 20  db 0x02,0x02,0x02,0x02,0x20,0x20,0x20,0x20  ; ....    
F82B:00E0  40 FF FF FF FF FF FF FF  db 0x40,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; @.......
F82B:00E8  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........

; -----------------------------------------------------------------------------
; sub_F98B_0000 (F98B:0000, phys 0xF98B0) -- farcall(12)
; -----------------------------------------------------------------------------
sub_F98B_0000:
F98B:0000  56                       push si
F98B:0001  57                       push di
F98B:0002  55                       push bp
F98B:0003  8B EC                    mov bp, sp
F98B:0005  2B C0                    sub ax, ax
F98B:0007  B9 FF FF                 mov cx, 0xffff
F98B:000A  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:000D  FC                       cld
F98B:000E  F2 AE                    repne scasb al, byte ptr es:[di]
F98B:0010  4F                       dec di
F98B:0011  C5 76 0E                 lds si, ptr [bp + 0xe]
F98B:0014  3A 04                    cmp al, byte ptr [si]
F98B:0016  A4                       movsb byte ptr es:[di], byte ptr [si]
F98B:0017  75 FB                    jne 0x14
F98B:0019  8C C2                    mov dx, es
F98B:001B  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F98B:001E  8B E5                    mov sp, bp
F98B:0020  5D                       pop bp
F98B:0021  5F                       pop di
F98B:0022  5E                       pop si
F98B:0023  CB                       retf

; -----------------------------------------------------------------------------
; sub_F98B_0024 (F98B:0024, phys 0xF98D4) -- prologue
; -----------------------------------------------------------------------------
sub_F98B_0024:
F98B:0024  56                       push si
F98B:0025  57                       push di
F98B:0026  55                       push bp
F98B:0027  8B EC                    mov bp, sp
F98B:0029  2B C0                    sub ax, ax
F98B:002B  B9 FF FF                 mov cx, 0xffff
F98B:002E  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:0031  FC                       cld
F98B:0032  F2 AE                    repne scasb al, byte ptr es:[di]
F98B:0034  4F                       dec di
F98B:0035  C5 76 0E                 lds si, ptr [bp + 0xe]
F98B:0038  8B 4E 12                 mov cx, word ptr [bp + 0x12]
F98B:003B  E3 08                    jcxz 0x45
F98B:003D  3A 04                    cmp al, byte ptr [si]
F98B:003F  A4                       movsb byte ptr es:[di], byte ptr [si]
F98B:0040  E0 FB                    loopne 0x3d
F98B:0042  26 88 05                 mov byte ptr es:[di], al
F98B:0045  8C C2                    mov dx, es
F98B:0047  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F98B:004A  8B E5                    mov sp, bp
F98B:004C  5D                       pop bp
F98B:004D  5F                       pop di
F98B:004E  5E                       pop si
F98B:004F  CB                       retf

; -----------------------------------------------------------------------------
; sub_F98B_0050 (F98B:0050, phys 0xF9900) -- farcall(10)
; -----------------------------------------------------------------------------
sub_F98B_0050:
F98B:0050  56                       push si
F98B:0051  57                       push di
F98B:0052  55                       push bp
F98B:0053  8B EC                    mov bp, sp
F98B:0055  B9 FF FF                 mov cx, 0xffff
F98B:0058  C5 76 0E                 lds si, ptr [bp + 0xe]
F98B:005B  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:005E  2B C0                    sub ax, ax
F98B:0060  FC                       cld
F98B:0061  26 3A 05                 cmp al, byte ptr es:[di]
F98B:0064  74 05                    je 0x6b
F98B:0066  A6                       cmpsb byte ptr [si], byte ptr es:[di]
F98B:0067  E1 F8                    loope 0x61
F98B:0069  4E                       dec si
F98B:006A  4F                       dec di
F98B:006B  26 8A 05                 mov al, byte ptr es:[di]
F98B:006E  2A 04                    sub al, byte ptr [si]
F98B:0070  98                       cwde
F98B:0071  8B E5                    mov sp, bp
F98B:0073  5D                       pop bp
F98B:0074  5F                       pop di
F98B:0075  5E                       pop si
F98B:0076  CB                       retf

; -----------------------------------------------------------------------------
; sub_F98B_0077 (F98B:0077, phys 0xF9927) -- farcall(12)
; -----------------------------------------------------------------------------
sub_F98B_0077:
F98B:0077  56                       push si
F98B:0078  57                       push di
F98B:0079  55                       push bp
F98B:007A  8B EC                    mov bp, sp
F98B:007C  C5 76 0E                 lds si, ptr [bp + 0xe]
F98B:007F  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:0082  2B C0                    sub ax, ax
F98B:0084  8B 4E 12                 mov cx, word ptr [bp + 0x12]
F98B:0087  FC                       cld
F98B:0088  E3 10                    jcxz 0x9a
F98B:008A  26 3A 05                 cmp al, byte ptr es:[di]
F98B:008D  74 05                    je 0x94
F98B:008F  A6                       cmpsb byte ptr [si], byte ptr es:[di]
F98B:0090  E1 F8                    loope 0x8a
F98B:0092  4E                       dec si
F98B:0093  4F                       dec di
F98B:0094  26 8A 05                 mov al, byte ptr es:[di]
F98B:0097  2A 04                    sub al, byte ptr [si]
F98B:0099  98                       cwde
F98B:009A  8B E5                    mov sp, bp
F98B:009C  5D                       pop bp
F98B:009D  5F                       pop di
F98B:009E  5E                       pop si
F98B:009F  CB                       retf

; -----------------------------------------------------------------------------
; str_copy (F98B:00A0, phys 0xF9950) -- Far strcpy
; -----------------------------------------------------------------------------
str_copy:
F98B:00A0  56                       push si
F98B:00A1  57                       push di
F98B:00A2  55                       push bp
F98B:00A3  8B EC                    mov bp, sp
F98B:00A5  B9 FF FF                 mov cx, 0xffff
F98B:00A8  2B C0                    sub ax, ax
F98B:00AA  C5 76 0E                 lds si, ptr [bp + 0xe]
F98B:00AD  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:00B0  FC                       cld
F98B:00B1  3A 04                    cmp al, byte ptr [si]
F98B:00B3  A4                       movsb byte ptr es:[di], byte ptr [si]
F98B:00B4  E0 FB                    loopne 0xb1
F98B:00B6  8C C2                    mov dx, es
F98B:00B8  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F98B:00BB  8B E5                    mov sp, bp
F98B:00BD  5D                       pop bp
F98B:00BE  5F                       pop di
F98B:00BF  5E                       pop si
F98B:00C0  CB                       retf

; -----------------------------------------------------------------------------
; str_ncopy (F98B:00C1, phys 0xF9971) -- Far strncpy
; -----------------------------------------------------------------------------
str_ncopy:
F98B:00C1  56                       push si
F98B:00C2  57                       push di
F98B:00C3  55                       push bp
F98B:00C4  8B EC                    mov bp, sp
F98B:00C6  2B C0                    sub ax, ax
F98B:00C8  C5 76 0E                 lds si, ptr [bp + 0xe]
F98B:00CB  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:00CE  8B 4E 12                 mov cx, word ptr [bp + 0x12]
F98B:00D1  FC                       cld
F98B:00D2  E3 07                    jcxz 0xdb
F98B:00D4  3A 04                    cmp al, byte ptr [si]
F98B:00D6  A4                       movsb byte ptr es:[di], byte ptr [si]
F98B:00D7  E0 FB                    loopne 0xd4
F98B:00D9  F3 AA                    rep stosb byte ptr es:[di], al
F98B:00DB  8C C2                    mov dx, es
F98B:00DD  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F98B:00E0  8B E5                    mov sp, bp
F98B:00E2  5D                       pop bp
F98B:00E3  5F                       pop di
F98B:00E4  5E                       pop si
F98B:00E5  CB                       retf

; -----------------------------------------------------------------------------
; str_len (F98B:00E6, phys 0xF9996) -- Far strlen
; -----------------------------------------------------------------------------
str_len:
F98B:00E6  56                       push si
F98B:00E7  57                       push di
F98B:00E8  55                       push bp
F98B:00E9  8B EC                    mov bp, sp
F98B:00EB  2B C0                    sub ax, ax
F98B:00ED  B9 FF FF                 mov cx, 0xffff
F98B:00F0  FC                       cld
F98B:00F1  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:00F4  F2 AE                    repne scasb al, byte ptr es:[di]
F98B:00F6  4F                       dec di
F98B:00F7  8B C7                    mov ax, di
F98B:00F9  2B 46 0A                 sub ax, word ptr [bp + 0xa]
F98B:00FC  8B E5                    mov sp, bp
F98B:00FE  5D                       pop bp
F98B:00FF  5F                       pop di
F98B:0100  5E                       pop si
F98B:0101  CB                       retf

; -----------------------------------------------------------------------------
; sub_F98B_0102 (F98B:0102, phys 0xF99B2) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F98B_0102:
F98B:0102  56                       push si
F98B:0103  57                       push di
F98B:0104  55                       push bp
F98B:0105  8B EC                    mov bp, sp
F98B:0107  B9 FF FF                 mov cx, 0xffff
F98B:010A  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:010D  8B 46 0E                 mov ax, word ptr [bp + 0xe]
F98B:0110  2A E4                    sub ah, ah
F98B:0112  FC                       cld
F98B:0113  26 3A 25                 cmp ah, byte ptr es:[di]
F98B:0116  74 04                    je 0x11c
F98B:0118  AE                       scasb al, byte ptr es:[di]
F98B:0119  E0 F8                    loopne 0x113
F98B:011B  4F                       dec di
F98B:011C  26 3A 05                 cmp al, byte ptr es:[di]
F98B:011F  75 06                    jne 0x127
F98B:0121  8B C7                    mov ax, di
F98B:0123  8C C2                    mov dx, es
F98B:0125  EB 04                    jmp 0x12b
F98B:0127  2B C0                    sub ax, ax
F98B:0129  2B D2                    sub dx, dx
F98B:012B  8B E5                    mov sp, bp
F98B:012D  5D                       pop bp
F98B:012E  5F                       pop di
F98B:012F  5E                       pop si
F98B:0130  CB                       retf

; -----------------------------------------------------------------------------
; sub_F98B_0131 (F98B:0131, phys 0xF99E1) -- prologue
; -----------------------------------------------------------------------------
sub_F98B_0131:
F98B:0131  56                       push si
F98B:0132  57                       push di
F98B:0133  55                       push bp
F98B:0134  8B EC                    mov bp, sp
F98B:0136  B9 FF FF                 mov cx, 0xffff
F98B:0139  2B C0                    sub ax, ax
F98B:013B  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:013E  FC                       cld
F98B:013F  F2 AE                    repne scasb al, byte ptr es:[di]
F98B:0141  81 E9 FF FF              sub cx, 0xffff
F98B:0145  F7 D9                    neg cx
F98B:0147  8B 46 0E                 mov ax, word ptr [bp + 0xe]
F98B:014A  4F                       dec di
F98B:014B  FD                       std
F98B:014C  F2 AE                    repne scasb al, byte ptr es:[di]
F98B:014E  47                       inc di
F98B:014F  26 3A 05                 cmp al, byte ptr es:[di]
F98B:0152  75 06                    jne 0x15a
F98B:0154  8B C7                    mov ax, di
F98B:0156  8C C2                    mov dx, es
F98B:0158  EB 04                    jmp 0x15e
F98B:015A  2B C0                    sub ax, ax
F98B:015C  2B D2                    sub dx, dx
F98B:015E  8B E5                    mov sp, bp
F98B:0160  5D                       pop bp
F98B:0161  5F                       pop di
F98B:0162  5E                       pop si
F98B:0163  CB                       retf

; -----------------------------------------------------------------------------
; sub_F98B_0164 (F98B:0164, phys 0xF9A14) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F98B_0164:
F98B:0164  56                       push si
F98B:0165  57                       push di
F98B:0166  55                       push bp
F98B:0167  8B EC                    mov bp, sp
F98B:0169  C4 7E 0A                 les di, ptr [bp + 0xa]
F98B:016C  8A 46 0E                 mov al, byte ptr [bp + 0xe]
F98B:016F  8B 4E 10                 mov cx, word ptr [bp + 0x10]
F98B:0172  E3 06                    jcxz 0x17a
F98B:0174  FC                       cld
F98B:0175  F2 AE                    repne scasb al, byte ptr es:[di]
F98B:0177  75 01                    jne 0x17a
F98B:0179  4F                       dec di
F98B:017A  8B C7                    mov ax, di
F98B:017C  8C C2                    mov dx, es
F98B:017E  8B E5                    mov sp, bp
F98B:0180  5D                       pop bp
F98B:0181  5F                       pop di
F98B:0182  5E                       pop si
F98B:0183  CB                       retf
F98B:0184  FF                       db 0xFF
F98B:0185  FF                       db 0xFF
F98B:0186  FF                       db 0xFF
F98B:0187  FF                       db 0xFF
F98B:0188  FF                       db 0xFF
F98B:0189  FF                       db 0xFF
F98B:018A  FF                       db 0xFF
F98B:018B  FF                       db 0xFF
F98B:018C  FF                       db 0xFF
F98B:018D  FF                       db 0xFF
F98B:018E  FF                       db 0xFF
F98B:018F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; memcpy_ds (F9A4:0000, phys 0xF9A40) -- DS-preserving far memcpy
; -----------------------------------------------------------------------------
memcpy_ds:
F9A4:0000  56                       push si
F9A4:0001  57                       push di
F9A4:0002  1E                       push ds
F9A4:0003  55                       push bp
F9A4:0004  8B EC                    mov bp, sp
F9A4:0006  8B 4E 14                 mov cx, word ptr [bp + 0x14]
F9A4:0009  E3 09                    jcxz 0x14
F9A4:000B  C5 76 10                 lds si, ptr [bp + 0x10]
F9A4:000E  C4 7E 0C                 les di, ptr [bp + 0xc]
F9A4:0011  FC                       cld
F9A4:0012  F3 A4                    rep movsb byte ptr es:[di], byte ptr [si]
F9A4:0014  8B 46 0C                 mov ax, word ptr [bp + 0xc]
F9A4:0017  8B 56 0E                 mov dx, word ptr [bp + 0xe]
F9A4:001A  8B E5                    mov sp, bp
F9A4:001C  5D                       pop bp
F9A4:001D  1F                       pop ds
F9A4:001E  5F                       pop di
F9A4:001F  5E                       pop si
F9A4:0020  CB                       retf
F9A4:0021  FF                       db 0xFF
F9A4:0022  FF                       db 0xFF
F9A4:0023  FF                       db 0xFF
F9A4:0024  FF                       db 0xFF
F9A4:0025  FF                       db 0xFF
F9A4:0026  FF                       db 0xFF
F9A4:0027  FF                       db 0xFF
F9A4:0028  FF                       db 0xFF
F9A4:0029  FF                       db 0xFF
F9A4:002A  FF                       db 0xFF
F9A4:002B  FF                       db 0xFF
F9A4:002C  FF                       db 0xFF
F9A4:002D  FF                       db 0xFF
F9A4:002E  FF                       db 0xFF
F9A4:002F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F9A4_0030 (F9A4:0030, phys 0xF9A70) -- farcall(4)
; -----------------------------------------------------------------------------
sub_F9A4_0030:
F9A4:0030  BB 18 01                 mov bx, 0x118
F9A4:0033  E9 2A 00                 jmp 0x60
F9A4:0036  BB 18 01                 mov bx, 0x118
F9A4:0039  E9 36 00                 jmp 0x72
F9A4:003C  FF                       db 0xFF
F9A4:003D  FF                       db 0xFF
F9A4:003E  FF                       db 0xFF
F9A4:003F  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F9A4_0040 (F9A4:0040, phys 0xF9A80) -- farcall(4)
; -----------------------------------------------------------------------------
sub_F9A4_0040:
F9A4:0040  BB 68 01                 mov bx, 0x168
F9A4:0043  E9 1A 00                 jmp 0x60
F9A4:0046  BB 68 01                 mov bx, 0x168
F9A4:0049  E9 26 00                 jmp 0x72
F9A4:004C  FF                       db 0xFF
F9A4:004D  FF                       db 0xFF
F9A4:004E  FF                       db 0xFF
F9A4:004F  FF                       db 0xFF
F9A4:0050  BB A8 01                 mov bx, 0x1a8
F9A4:0053  E9 0A 00                 jmp 0x60
F9A4:0056  BB A8 01                 mov bx, 0x1a8
F9A4:0059  E9 16 00                 jmp 0x72
F9A4:005C  FF                       db 0xFF
F9A4:005D  FF                       db 0xFF
F9A4:005E  FF                       db 0xFF
F9A4:005F  FF 56 57                 call word ptr [bp + 0x57]
F9A4:0062  1E                       push ds
F9A4:0063  55                       push bp
F9A4:0064  8B EC                    mov bp, sp
F9A4:0066  0E                       push cs
F9A4:0067  53                       push bx
F9A4:0068  2B F6                    sub si, si
F9A4:006A  8B 56 12                 mov dx, word ptr [bp + 0x12]
F9A4:006D  8B 46 10                 mov ax, word ptr [bp + 0x10]
F9A4:0070  EB 14                    jmp 0x86
F9A4:0072  56                       push si
F9A4:0073  57                       push di
F9A4:0074  1E                       push ds
F9A4:0075  55                       push bp
F9A4:0076  8B EC                    mov bp, sp
F9A4:0078  0E                       push cs
F9A4:0079  53                       push bx
F9A4:007A  2B F6                    sub si, si
F9A4:007C  C4 5E 10                 les bx, ptr [bp + 0x10]
F9A4:007F  26 8B 57 02              mov dx, word ptr es:[bx + 2]
F9A4:0083  26 8B 07                 mov ax, word ptr es:[bx]
F9A4:0086  0B D2                    or dx, dx
F9A4:0088  79 08                    jns 0x92
F9A4:008A  F7 DA                    neg dx
F9A4:008C  F7 D8                    neg ax
F9A4:008E  83 DA 00                 sbb dx, 0
F9A4:0091  46                       inc si
F9A4:0092  52                       push dx
F9A4:0093  50                       push ax
F9A4:0094  8B 56 0E                 mov dx, word ptr [bp + 0xe]
F9A4:0097  8B 46 0C                 mov ax, word ptr [bp + 0xc]
F9A4:009A  0B D2                    or dx, dx
F9A4:009C  79 08                    jns 0xa6
F9A4:009E  F7 DA                    neg dx
F9A4:00A0  F7 D8                    neg ax
F9A4:00A2  83 DA 00                 sbb dx, 0
F9A4:00A5  46                       inc si
F9A4:00A6  52                       push dx
F9A4:00A7  50                       push ax
F9A4:00A8  FF 5E FC                 lcall [bp - 4]
F9A4:00AB  D1 EE                    shr si, 1
F9A4:00AD  73 07                    jae 0xb6
F9A4:00AF  F7 DA                    neg dx
F9A4:00B1  F7 D8                    neg ax
F9A4:00B3  83 DA 00                 sbb dx, 0
F9A4:00B6  8B E5                    mov sp, bp
F9A4:00B8  5D                       pop bp
F9A4:00B9  1F                       pop ds
F9A4:00BA  5F                       pop di
F9A4:00BB  5E                       pop si
F9A4:00BC  CB                       retf
F9A4:00BD  FF                       db 0xFF
F9A4:00BE  FF                       db 0xFF
F9A4:00BF  FF 58 5A                 lcall [bx + si + 0x5a]
F9A4:00C2  8B DC                    mov bx, sp
F9A4:00C4  36 C4 1F                 les bx, ptr ss:[bx]
F9A4:00C7  26 89 2F                 mov word ptr es:[bx], bp
F9A4:00CA  26 89 67 02              mov word ptr es:[bx + 2], sp
F9A4:00CE  26 89 47 04              mov word ptr es:[bx + 4], ax
F9A4:00D2  26 89 57 06              mov word ptr es:[bx + 6], dx
F9A4:00D6  2B C0                    sub ax, ax
F9A4:00D8  26 FF 6F 04              ljmp es:[bx + 4]
F9A4:00DC  8B DC                    mov bx, sp
F9A4:00DE  36 8B 47 08              mov ax, word ptr ss:[bx + 8]
F9A4:00E2  36 C4 5F 04              les bx, ptr ss:[bx + 4]
F9A4:00E6  26 8B 0F                 mov cx, word ptr es:[bx]
F9A4:00E9  3B 4E 00                 cmp cx, word ptr [bp]
F9A4:00EC  74 0C                    je 0xfa
F9A4:00EE  8B 6E 00                 mov bp, word ptr [bp]
F9A4:00F1  0B ED                    or bp, bp
F9A4:00F3  75 F4                    jne 0xe9
F9A4:00F5  8B E9                    mov bp, cx
F9A4:00F7  EB 06                    jmp 0xff
F9A4:00F9  90                       nop
F9A4:00FA  8B E5                    mov sp, bp
F9A4:00FC  5D                       pop bp
F9A4:00FD  5F                       pop di
F9A4:00FE  5E                       pop si
F9A4:00FF  26 8B 67 02              mov sp, word ptr es:[bx + 2]
F9A4:0103  26 FF 6F 04              ljmp es:[bx + 4]
F9A4:0107  FF                       db 0xFF
F9A4:0108  FF                       db 0xFF
F9A4:0109  FF                       db 0xFF
F9A4:010A  FF                       db 0xFF
F9A4:010B  FF                       db 0xFF
F9A4:010C  FF                       db 0xFF
F9A4:010D  FF                       db 0xFF
F9A4:010E  FF                       db 0xFF
F9A4:010F  FF 8B DC 36              dec word ptr [bp + di + 0x36dc]
F9A4:0113  C4 5F 08                 les bx, ptr [bx + 8]
F9A4:0116  EB 09                    jmp 0x121

; -----------------------------------------------------------------------------
; sub_F9A4_0118 (F9A4:0118, phys 0xF9B58) -- farcall(2)
; -----------------------------------------------------------------------------
sub_F9A4_0118:
F9A4:0118  8C D0                    mov ax, ss
F9A4:011A  8E C0                    mov es, ax
F9A4:011C  8B DC                    mov bx, sp
F9A4:011E  8D 5F 08                 lea bx, [bx + 8]
F9A4:0121  56                       push si
F9A4:0122  57                       push di
F9A4:0123  1E                       push ds
F9A4:0124  55                       push bp
F9A4:0125  8B EC                    mov bp, sp
F9A4:0127  8B 56 0E                 mov dx, word ptr [bp + 0xe]
F9A4:012A  8B 46 0C                 mov ax, word ptr [bp + 0xc]
F9A4:012D  2B F6                    sub si, si
F9A4:012F  2B FF                    sub di, di
F9A4:0131  B9 20 00                 mov cx, 0x20
F9A4:0134  D1 E0                    shl ax, 1
F9A4:0136  D1 D2                    rcl dx, 1
F9A4:0138  D1 D7                    rcl di, 1
F9A4:013A  D1 D6                    rcl si, 1
F9A4:013C  26 3B 77 02              cmp si, word ptr es:[bx + 2]
F9A4:0140  72 0F                    jb 0x151
F9A4:0142  77 05                    ja 0x149
F9A4:0144  26 3B 3F                 cmp di, word ptr es:[bx]
F9A4:0147  72 08                    jb 0x151
F9A4:0149  26 2B 3F                 sub di, word ptr es:[bx]
F9A4:014C  26 1B 77 02              sbb si, word ptr es:[bx + 2]
F9A4:0150  40                       inc ax
F9A4:0151  E2 E1                    loop 0x134
F9A4:0153  8B E5                    mov sp, bp
F9A4:0155  5D                       pop bp
F9A4:0156  1F                       pop ds
F9A4:0157  5F                       pop di
F9A4:0158  5E                       pop si
F9A4:0159  CB                       retf
F9A4:015A  FF                       db 0xFF
F9A4:015B  FF                       db 0xFF
F9A4:015C  FF                       db 0xFF
F9A4:015D  FF                       db 0xFF
F9A4:015E  FF                       db 0xFF
F9A4:015F  FF 8B DC 36              dec word ptr [bp + di + 0x36dc]
F9A4:0163  C4 5F 08                 les bx, ptr [bx + 8]
F9A4:0166  EB 09                    jmp 0x171
F9A4:0168  8C D0                    mov ax, ss
F9A4:016A  8E C0                    mov es, ax
F9A4:016C  8B DC                    mov bx, sp
F9A4:016E  8D 5F 08                 lea bx, [bx + 8]
F9A4:0171  56                       push si
F9A4:0172  57                       push di
F9A4:0173  1E                       push ds
F9A4:0174  55                       push bp
F9A4:0175  8B EC                    mov bp, sp
F9A4:0177  8B 46 0C                 mov ax, word ptr [bp + 0xc]
F9A4:017A  26 F7 27                 mul word ptr es:[bx]
F9A4:017D  8B F2                    mov si, dx
F9A4:017F  8B F8                    mov di, ax
F9A4:0181  8B 46 0C                 mov ax, word ptr [bp + 0xc]
F9A4:0184  26 F7 67 02              mul word ptr es:[bx + 2]
F9A4:0188  03 F0                    add si, ax
F9A4:018A  8B 46 0E                 mov ax, word ptr [bp + 0xe]
F9A4:018D  26 F7 27                 mul word ptr es:[bx]
F9A4:0190  03 F0                    add si, ax
F9A4:0192  8B D6                    mov dx, si
F9A4:0194  8B C7                    mov ax, di
F9A4:0196  8B E5                    mov sp, bp
F9A4:0198  5D                       pop bp
F9A4:0199  1F                       pop ds
F9A4:019A  5F                       pop di
F9A4:019B  5E                       pop si
F9A4:019C  CB                       retf
F9A4:019D  FF                       db 0xFF
F9A4:019E  FF                       db 0xFF
F9A4:019F  FF 8B DC 36              dec word ptr [bp + di + 0x36dc]
F9A4:01A3  C4 5F 08                 les bx, ptr [bx + 8]
F9A4:01A6  EB 09                    jmp 0x1b1

; -----------------------------------------------------------------------------
; sub_F9A4_01A8 (F9A4:01A8, phys 0xF9BE8) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F9A4_01A8:
F9A4:01A8  8C D0                    mov ax, ss
F9A4:01AA  8E C0                    mov es, ax
F9A4:01AC  8B DC                    mov bx, sp
F9A4:01AE  8D 5F 08                 lea bx, [bx + 8]
F9A4:01B1  56                       push si
F9A4:01B2  57                       push di
F9A4:01B3  1E                       push ds
F9A4:01B4  55                       push bp
F9A4:01B5  8B EC                    mov bp, sp
F9A4:01B7  8B 76 0E                 mov si, word ptr [bp + 0xe]
F9A4:01BA  8B 7E 0C                 mov di, word ptr [bp + 0xc]
F9A4:01BD  2B D2                    sub dx, dx
F9A4:01BF  2B C0                    sub ax, ax
F9A4:01C1  B9 20 00                 mov cx, 0x20
F9A4:01C4  D1 E7                    shl di, 1
F9A4:01C6  D1 D6                    rcl si, 1
F9A4:01C8  D1 D0                    rcl ax, 1
F9A4:01CA  D1 D2                    rcl dx, 1
F9A4:01CC  26 3B 57 02              cmp dx, word ptr es:[bx + 2]
F9A4:01D0  72 0E                    jb 0x1e0
F9A4:01D2  77 05                    ja 0x1d9
F9A4:01D4  26 3B 07                 cmp ax, word ptr es:[bx]
F9A4:01D7  72 07                    jb 0x1e0
F9A4:01D9  26 2B 07                 sub ax, word ptr es:[bx]
F9A4:01DC  26 1B 57 02              sbb dx, word ptr es:[bx + 2]
F9A4:01E0  E2 E2                    loop 0x1c4
F9A4:01E2  8B E5                    mov sp, bp
F9A4:01E4  5D                       pop bp
F9A4:01E5  1F                       pop ds
F9A4:01E6  5F                       pop di
F9A4:01E7  5E                       pop si
F9A4:01E8  CB                       retf
F9A4:01E9  FF                       db 0xFF
F9A4:01EA  FF                       db 0xFF
F9A4:01EB  FF                       db 0xFF
F9A4:01EC  FF                       db 0xFF
F9A4:01ED  FF                       db 0xFF
F9A4:01EE  FF                       db 0xFF
F9A4:01EF  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F9C3_0000 (F9C3:0000, phys 0xF9C30) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F9C3_0000:
F9C3:0000  56                       push si
F9C3:0001  57                       push di
F9C3:0002  1E                       push ds
F9C3:0003  55                       push bp
F9C3:0004  8B EC                    mov bp, sp
F9C3:0006  83 EC 02                 sub sp, 2
F9C3:0009  9B                       wait
F9C3:000A  DD 46 0C                 fld qword ptr [bp + 0xc]
F9C3:000D  9B                       wait
F9C3:000E  D9 E5                    fxam
F9C3:0010  9B                       wait
F9C3:0011  DD 7E FE                 fnstsw word ptr [bp - 2]
F9C3:0014  9B                       wait
F9C3:0015  DD D8                    fstp st(0)
F9C3:0017  8A 46 FF                 mov al, byte ptr [bp - 1]
F9C3:001A  24 47                    and al, 0x47
F9C3:001C  A8 40                    test al, 0x40
F9C3:001E  74 02                    je 0x22
F9C3:0020  0C 08                    or al, 8
F9C3:0022  25 0F 00                 and ax, 0xf
F9C3:0025  8B E5                    mov sp, bp
F9C3:0027  5D                       pop bp
F9C3:0028  1F                       pop ds
F9C3:0029  5F                       pop di
F9C3:002A  5E                       pop si
F9C3:002B  CB                       retf
F9C3:002C  FF                       db 0xFF
F9C3:002D  FF                       db 0xFF
F9C3:002E  FF                       db 0xFF
F9C3:002F  FF                       db 0xFF
F9C6:0000  01 00                    add word ptr [bx + si], ax
F9C6:0002  0A 00                    or al, byte ptr [bx + si]

; -----------------------------------------------------------------------------
; sub_F9C6_0004 (F9C6:0004, phys 0xF9C64) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F9C6_0004:
F9C6:0004  56                       push si
F9C6:0005  57                       push di
F9C6:0006  1E                       push ds
F9C6:0007  55                       push bp
F9C6:0008  8B EC                    mov bp, sp
F9C6:000A  9B                       wait
F9C6:000B  D9 E8                    fld1
F9C6:000D  8B 4E 0C                 mov cx, word ptr [bp + 0xc]
F9C6:0010  E3 21                    jcxz 0x33
F9C6:0012  2B C0                    sub ax, ax
F9C6:0014  0B C9                    or cx, cx
F9C6:0016  79 03                    jns 0x1b
F9C6:0018  F7 D9                    neg cx
F9C6:001A  40                       inc ax
F9C6:001B  9B                       wait
F9C6:001C  2E DF 06 02 00           fild word ptr cs:[2]
F9C6:0021  9B                       wait
F9C6:0022  DC C9                    fmul st(1), st(0)
F9C6:0024  E2 FB                    loop 0x21
F9C6:0026  9B                       wait
F9C6:0027  DD D8                    fstp st(0)
F9C6:0029  0B C0                    or ax, ax
F9C6:002B  74 06                    je 0x33
F9C6:002D  9B                       wait
F9C6:002E  2E DE 3E 00 00           fidivr word ptr cs:[0]
F9C6:0033  5D                       pop bp
F9C6:0034  1F                       pop ds
F9C6:0035  5F                       pop di
F9C6:0036  5E                       pop si
F9C6:0037  CB                       retf
F9C6:0038  FF                       db 0xFF
F9C6:0039  FF                       db 0xFF
F9C6:003A  FF                       db 0xFF
F9C6:003B  FF                       db 0xFF
F9C6:003C  FF                       db 0xFF
F9C6:003D  FF                       db 0xFF
F9C6:003E  FF                       db 0xFF
F9C6:003F  FF                       db 0xFF
F9CA:0000  BF 1F 02                 mov di, 0x21f
F9CA:0003  00                       db 0x00

; -----------------------------------------------------------------------------
; fpu_status_to_flags (F9CA:0004, phys 0xF9CA4) -- 80287 fnstsw + sahf helper (310+ callers)
; -----------------------------------------------------------------------------
fpu_status_to_flags:
F9CA:0004  83 EC 02                 sub sp, 2
F9CA:0007  8B DC                    mov bx, sp
F9CA:0009  9B                       wait
F9CA:000A  36 DD 3F                 fnstsw word ptr ss:[bx]
F9CA:000D  9B                       wait
F9CA:000E  58                       pop ax
F9CA:000F  9E                       sahf
F9CA:0010  CB                       retf

; -----------------------------------------------------------------------------
; fpu_push_double (F9CA:0011, phys 0xF9CB1) -- 80287 fstp qword onto caller stack (832+ callers)
; -----------------------------------------------------------------------------
fpu_push_double:
F9CA:0011  58                       pop ax
F9CA:0012  5A                       pop dx
F9CA:0013  83 EC 08                 sub sp, 8
F9CA:0016  8B DC                    mov bx, sp
F9CA:0018  9B                       wait
F9CA:0019  36 DD 1F                 fstp qword ptr ss:[bx]
F9CA:001C  52                       push dx
F9CA:001D  50                       push ax
F9CA:001E  9B                       wait
F9CA:001F  CB                       retf

; -----------------------------------------------------------------------------
; fpu_load_i16 (F9CA:0020, phys 0xF9CC0) -- 80287 fild int16
; -----------------------------------------------------------------------------
fpu_load_i16:
F9CA:0020  8B DC                    mov bx, sp
F9CA:0022  9B                       wait
F9CA:0023  36 DF 47 04              fild word ptr ss:[bx + 4]
F9CA:0027  CB                       retf

; -----------------------------------------------------------------------------
; fpu_load_u16 (F9CA:0028, phys 0xF9CC8) -- 80287 load uint16
; -----------------------------------------------------------------------------
fpu_load_u16:
F9CA:0028  55                       push bp
F9CA:0029  8B EC                    mov bp, sp
F9CA:002B  83 EC 04                 sub sp, 4
F9CA:002E  8B 46 06                 mov ax, word ptr [bp + 6]
F9CA:0031  89 46 FC                 mov word ptr [bp - 4], ax
F9CA:0034  C7 46 FE 00 00           mov word ptr [bp - 2], 0
F9CA:0039  9B                       wait
F9CA:003A  DB 46 FC                 fild dword ptr [bp - 4]
F9CA:003D  8B E5                    mov sp, bp
F9CA:003F  5D                       pop bp
F9CA:0040  CB                       retf

; -----------------------------------------------------------------------------
; fpu_load_i32 (F9CA:0041, phys 0xF9CE1) -- 80287 fild int32
; -----------------------------------------------------------------------------
fpu_load_i32:
F9CA:0041  8B DC                    mov bx, sp
F9CA:0043  9B                       wait
F9CA:0044  36 DB 47 04              fild dword ptr ss:[bx + 4]
F9CA:0048  CB                       retf

; -----------------------------------------------------------------------------
; fpu_load_u32 (F9CA:0049, phys 0xF9CE9) -- 80287 load uint32
; -----------------------------------------------------------------------------
fpu_load_u32:
F9CA:0049  55                       push bp
F9CA:004A  8B EC                    mov bp, sp
F9CA:004C  83 EC 08                 sub sp, 8
F9CA:004F  8B 46 06                 mov ax, word ptr [bp + 6]
F9CA:0052  89 46 F8                 mov word ptr [bp - 8], ax
F9CA:0055  8B 46 08                 mov ax, word ptr [bp + 8]
F9CA:0058  89 46 FA                 mov word ptr [bp - 6], ax
F9CA:005B  C7 46 FC 00 00           mov word ptr [bp - 4], 0
F9CA:0060  C7 46 FE 00 00           mov word ptr [bp - 2], 0
F9CA:0065  9B                       wait
F9CA:0066  DF 6E F8                 fild qword ptr [bp - 8]
F9CA:0069  8B E5                    mov sp, bp
F9CA:006B  5D                       pop bp
F9CA:006C  CB                       retf

; -----------------------------------------------------------------------------
; fpu_round_f32 (F9CA:006D, phys 0xF9D0D) -- 80287 double -> float round
; -----------------------------------------------------------------------------
fpu_round_f32:
F9CA:006D  55                       push bp
F9CA:006E  8B EC                    mov bp, sp
F9CA:0070  83 EC 04                 sub sp, 4
F9CA:0073  9B                       wait
F9CA:0074  DD 46 06                 fld qword ptr [bp + 6]
F9CA:0077  9B                       wait
F9CA:0078  D9 5E FC                 fstp dword ptr [bp - 4]
F9CA:007B  9B                       wait
F9CA:007C  D9 46 FC                 fld dword ptr [bp - 4]
F9CA:007F  8B E5                    mov sp, bp
F9CA:0081  5D                       pop bp
F9CA:0082  CB                       retf

; -----------------------------------------------------------------------------
; fpu_trunc_to_int (F9CA:0083, phys 0xF9D23) -- 80287 truncate float -> int (chop mode)
; -----------------------------------------------------------------------------
fpu_trunc_to_int:
F9CA:0083  55                       push bp
F9CA:0084  8B EC                    mov bp, sp
F9CA:0086  83 EC 04                 sub sp, 4
F9CA:0089  9B                       wait
F9CA:008A  D9 7E FE                 fnstcw word ptr [bp - 2]
F9CA:008D  9B                       wait
F9CA:008E  2E D9 2E 00 00           fldcw word ptr cs:[0]
F9CA:0093  9B                       wait
F9CA:0094  DD 46 06                 fld qword ptr [bp + 6]
F9CA:0097  9B                       wait
F9CA:0098  DF 5E FC                 fistp word ptr [bp - 4]
F9CA:009B  9B                       wait
F9CA:009C  D9 6E FE                 fldcw word ptr [bp - 2]
F9CA:009F  8B 46 FC                 mov ax, word ptr [bp - 4]
F9CA:00A2  8B E5                    mov sp, bp
F9CA:00A4  5D                       pop bp
F9CA:00A5  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9CA_00A6 (F9CA:00A6, phys 0xF9D46) -- farcall(4)
; -----------------------------------------------------------------------------
sub_F9CA_00A6:
F9CA:00A6  55                       push bp
F9CA:00A7  8B EC                    mov bp, sp
F9CA:00A9  83 EC 06                 sub sp, 6
F9CA:00AC  9B                       wait
F9CA:00AD  D9 7E FE                 fnstcw word ptr [bp - 2]
F9CA:00B0  9B                       wait
F9CA:00B1  2E D9 2E 00 00           fldcw word ptr cs:[0]
F9CA:00B6  9B                       wait
F9CA:00B7  DD 46 06                 fld qword ptr [bp + 6]
F9CA:00BA  9B                       wait
F9CA:00BB  DB 5E FA                 fistp dword ptr [bp - 6]
F9CA:00BE  9B                       wait
F9CA:00BF  D9 6E FE                 fldcw word ptr [bp - 2]
F9CA:00C2  8B 46 FA                 mov ax, word ptr [bp - 6]
F9CA:00C5  8B E5                    mov sp, bp
F9CA:00C7  5D                       pop bp
F9CA:00C8  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9CA_00C9 (F9CA:00C9, phys 0xF9D69) -- farcall(9)
; -----------------------------------------------------------------------------
sub_F9CA_00C9:
F9CA:00C9  55                       push bp
F9CA:00CA  8B EC                    mov bp, sp
F9CA:00CC  83 EC 06                 sub sp, 6
F9CA:00CF  9B                       wait
F9CA:00D0  D9 7E FE                 fnstcw word ptr [bp - 2]
F9CA:00D3  9B                       wait
F9CA:00D4  2E D9 2E 00 00           fldcw word ptr cs:[0]
F9CA:00D9  9B                       wait
F9CA:00DA  DD 46 06                 fld qword ptr [bp + 6]
F9CA:00DD  9B                       wait
F9CA:00DE  DB 5E FA                 fistp dword ptr [bp - 6]
F9CA:00E1  9B                       wait
F9CA:00E2  D9 6E FE                 fldcw word ptr [bp - 2]
F9CA:00E5  8B 46 FA                 mov ax, word ptr [bp - 6]
F9CA:00E8  8B 56 FC                 mov dx, word ptr [bp - 4]
F9CA:00EB  8B E5                    mov sp, bp
F9CA:00ED  5D                       pop bp
F9CA:00EE  CB                       retf
F9CA:00EF  55                       push bp
F9CA:00F0  8B EC                    mov bp, sp
F9CA:00F2  83 EC 0A                 sub sp, 0xa
F9CA:00F5  9B                       wait
F9CA:00F6  D9 7E FE                 fnstcw word ptr [bp - 2]
F9CA:00F9  9B                       wait
F9CA:00FA  2E D9 2E 00 00           fldcw word ptr cs:[0]
F9CA:00FF  9B                       wait
F9CA:0100  DD 46 06                 fld qword ptr [bp + 6]
F9CA:0103  9B                       wait
F9CA:0104  DF 7E F6                 fistp qword ptr [bp - 0xa]
F9CA:0107  9B                       wait
F9CA:0108  D9 6E FE                 fldcw word ptr [bp - 2]
F9CA:010B  8B 46 F6                 mov ax, word ptr [bp - 0xa]
F9CA:010E  8B 56 F8                 mov dx, word ptr [bp - 8]
F9CA:0111  8B E5                    mov sp, bp
F9CA:0113  5D                       pop bp
F9CA:0114  CB                       retf
F9CA:0115  55                       push bp
F9CA:0116  8B EC                    mov bp, sp
F9CA:0118  83 EC 04                 sub sp, 4
F9CA:011B  9B                       wait
F9CA:011C  DD 46 06                 fld qword ptr [bp + 6]
F9CA:011F  9B                       wait
F9CA:0120  D9 5E FC                 fstp dword ptr [bp - 4]
F9CA:0123  9B                       wait
F9CA:0124  D9 46 FC                 fld dword ptr [bp - 4]
F9CA:0127  8B E5                    mov sp, bp
F9CA:0129  5D                       pop bp
F9CA:012A  CB                       retf
F9CA:012B  55                       push bp
F9CA:012C  8B EC                    mov bp, sp
F9CA:012E  9B                       wait
F9CA:012F  DF 46 0E                 fild word ptr [bp + 0xe]
F9CA:0132  9B                       wait
F9CA:0133  DD 46 06                 fld qword ptr [bp + 6]
F9CA:0136  9B                       wait
F9CA:0137  D9 FD                    fscale
F9CA:0139  9B                       wait
F9CA:013A  DD D9                    fstp st(1)
F9CA:013C  5D                       pop bp
F9CA:013D  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9CA_013E (F9CA:013E, phys 0xF9DDE) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F9CA_013E:
F9CA:013E  55                       push bp
F9CA:013F  8B EC                    mov bp, sp
F9CA:0141  9B                       wait
F9CA:0142  DD 46 06                 fld qword ptr [bp + 6]
F9CA:0145  9B                       wait
F9CA:0146  D9 F4                    fxtract
F9CA:0148  9B                       wait
F9CA:0149  D9 E4                    ftst
F9CA:014B  9A 04 00 CA F9           lcall 0xf9ca, 4
F9CA:0150  74 0F                    je 0x161
F9CA:0152  9B                       wait
F9CA:0153  2E DF 06 02 00           fild word ptr cs:[2]
F9CA:0158  9B                       wait
F9CA:0159  DE F9                    fdivp st(1)
F9CA:015B  9B                       wait
F9CA:015C  D9 E8                    fld1
F9CA:015E  9B                       wait
F9CA:015F  DE C2                    faddp st(2)
F9CA:0161  9B                       wait
F9CA:0162  D9 C9                    fxch st(1)
F9CA:0164  C4 5E 0E                 les bx, ptr [bp + 0xe]
F9CA:0167  9B                       wait
F9CA:0168  26 DF 1F                 fistp word ptr es:[bx]
F9CA:016B  9B                       wait
F9CA:016C  5D                       pop bp
F9CA:016D  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9CA_016E (F9CA:016E, phys 0xF9E0E) -- farcall(3)
; -----------------------------------------------------------------------------
sub_F9CA_016E:
F9CA:016E  55                       push bp
F9CA:016F  8B EC                    mov bp, sp
F9CA:0171  83 EC 04                 sub sp, 4
F9CA:0174  9B                       wait
F9CA:0175  D9 7E FE                 fnstcw word ptr [bp - 2]
F9CA:0178  9B                       wait
F9CA:0179  2E D9 2E 00 00           fldcw word ptr cs:[0]
F9CA:017E  9B                       wait
F9CA:017F  DD 46 06                 fld qword ptr [bp + 6]
F9CA:0182  9B                       wait
F9CA:0183  D9 FC                    frndint
F9CA:0185  9B                       wait
F9CA:0186  DD 46 06                 fld qword ptr [bp + 6]
F9CA:0189  9B                       wait
F9CA:018A  D8 E1                    fsub st(1)
F9CA:018C  9B                       wait
F9CA:018D  D9 E4                    ftst
F9CA:018F  9A 04 00 CA F9           lcall 0xf9ca, 4
F9CA:0194  73 0C                    jae 0x1a2
F9CA:0196  9B                       wait
F9CA:0197  D9 E8                    fld1
F9CA:0199  9B                       wait
F9CA:019A  DE C1                    faddp st(1)
F9CA:019C  9B                       wait
F9CA:019D  D9 E8                    fld1
F9CA:019F  9B                       wait
F9CA:01A0  DE EA                    fsubp st(2)
F9CA:01A2  9B                       wait
F9CA:01A3  D9 C9                    fxch st(1)
F9CA:01A5  C4 5E 0E                 les bx, ptr [bp + 0xe]
F9CA:01A8  9B                       wait
F9CA:01A9  26 DD 1F                 fstp qword ptr es:[bx]
F9CA:01AC  9B                       wait
F9CA:01AD  D9 6E FE                 fldcw word ptr [bp - 2]
F9CA:01B0  8B E5                    mov sp, bp
F9CA:01B2  5D                       pop bp
F9CA:01B3  CB                       retf
F9CA:01B4  FF                       db 0xFF
F9CA:01B5  FF                       db 0xFF
F9CA:01B6  FF                       db 0xFF
F9CA:01B7  FF                       db 0xFF
F9CA:01B8  FF                       db 0xFF
F9CA:01B9  FF                       db 0xFF
F9CA:01BA  FF                       db 0xFF
F9CA:01BB  FF                       db 0xFF
F9CA:01BC  FF                       db 0xFF
F9CA:01BD  FF                       db 0xFF
F9CA:01BE  FF                       db 0xFF
F9CA:01BF  FF                       db 0xFF

; -----------------------------------------------------------------------------
; sub_F9E6_0000 (F9E6:0000, phys 0xF9E60) -- farcall(5)
; -----------------------------------------------------------------------------
sub_F9E6_0000:
F9E6:0000  56                       push si
F9E6:0001  57                       push di
F9E6:0002  55                       push bp
F9E6:0003  8B EC                    mov bp, sp
F9E6:0005  9B                       wait
F9E6:0006  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:0009  9A A0 04 F4 F9           lcall 0xf9f4, 0x4a0
F9E6:000E  8B E5                    mov sp, bp
F9E6:0010  5D                       pop bp
F9E6:0011  5F                       pop di
F9E6:0012  5E                       pop si
F9E6:0013  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_0014 (F9E6:0014, phys 0xF9E74) -- farcall(5)
; -----------------------------------------------------------------------------
sub_F9E6_0014:
F9E6:0014  56                       push si
F9E6:0015  57                       push di
F9E6:0016  55                       push bp
F9E6:0017  8B EC                    mov bp, sp
F9E6:0019  9B                       wait
F9E6:001A  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:001D  9A 5E 03 F4 F9           lcall 0xf9f4, 0x35e
F9E6:0022  8B E5                    mov sp, bp
F9E6:0024  5D                       pop bp
F9E6:0025  5F                       pop di
F9E6:0026  5E                       pop si
F9E6:0027  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_0028 (F9E6:0028, phys 0xF9E88) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F9E6_0028:
F9E6:0028  56                       push si
F9E6:0029  57                       push di
F9E6:002A  55                       push bp
F9E6:002B  8B EC                    mov bp, sp
F9E6:002D  9B                       wait
F9E6:002E  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:0031  9A 64 03 F4 F9           lcall 0xf9f4, 0x364
F9E6:0036  8B E5                    mov sp, bp
F9E6:0038  5D                       pop bp
F9E6:0039  5F                       pop di
F9E6:003A  5E                       pop si
F9E6:003B  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_003C (F9E6:003C, phys 0xF9E9C) -- prologue
; -----------------------------------------------------------------------------
sub_F9E6_003C:
F9E6:003C  56                       push si
F9E6:003D  57                       push di
F9E6:003E  55                       push bp
F9E6:003F  8B EC                    mov bp, sp
F9E6:0041  9B                       wait
F9E6:0042  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:0045  9A 16 04 F4 F9           lcall 0xf9f4, 0x416
F9E6:004A  8B E5                    mov sp, bp
F9E6:004C  5D                       pop bp
F9E6:004D  5F                       pop di
F9E6:004E  5E                       pop si
F9E6:004F  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9EB_0000 (F9E6:0050, phys 0xF9EB0) -- prologue
; -----------------------------------------------------------------------------
sub_F9EB_0000:
F9E6:0050  56                       push si
F9E6:0051  57                       push di
F9E6:0052  55                       push bp
F9E6:0053  8B EC                    mov bp, sp
F9E6:0055  9B                       wait
F9E6:0056  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:0059  9A 58 04 F4 F9           lcall 0xf9f4, 0x458
F9E6:005E  8B E5                    mov sp, bp
F9E6:0060  5D                       pop bp
F9E6:0061  5F                       pop di
F9E6:0062  5E                       pop si
F9E6:0063  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_0064 (F9E6:0064, phys 0xF9EC4) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F9E6_0064:
F9E6:0064  56                       push si
F9E6:0065  57                       push di
F9E6:0066  55                       push bp
F9E6:0067  8B EC                    mov bp, sp
F9E6:0069  9B                       wait
F9E6:006A  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:006D  9A B2 04 F4 F9           lcall 0xf9f4, 0x4b2
F9E6:0072  8B E5                    mov sp, bp
F9E6:0074  5D                       pop bp
F9E6:0075  5F                       pop di
F9E6:0076  5E                       pop si
F9E6:0077  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_0078 (F9E6:0078, phys 0xF9ED8) -- farcall(8)
; -----------------------------------------------------------------------------
sub_F9E6_0078:
F9E6:0078  56                       push si
F9E6:0079  57                       push di
F9E6:007A  55                       push bp
F9E6:007B  8B EC                    mov bp, sp
F9E6:007D  9B                       wait
F9E6:007E  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:0081  9A A6 04 F4 F9           lcall 0xf9f4, 0x4a6
F9E6:0086  8B E5                    mov sp, bp
F9E6:0088  5D                       pop bp
F9E6:0089  5F                       pop di
F9E6:008A  5E                       pop si
F9E6:008B  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_008C (F9E6:008C, phys 0xF9EEC) -- farcall(3)
; -----------------------------------------------------------------------------
sub_F9E6_008C:
F9E6:008C  56                       push si
F9E6:008D  57                       push di
F9E6:008E  55                       push bp
F9E6:008F  8B EC                    mov bp, sp
F9E6:0091  9B                       wait
F9E6:0092  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:0095  9A AC 04 F4 F9           lcall 0xf9f4, 0x4ac
F9E6:009A  8B E5                    mov sp, bp
F9E6:009C  5D                       pop bp
F9E6:009D  5F                       pop di
F9E6:009E  5E                       pop si
F9E6:009F  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_00A0 (F9E6:00A0, phys 0xF9F00) -- farcall(3)
; -----------------------------------------------------------------------------
sub_F9E6_00A0:
F9E6:00A0  56                       push si
F9E6:00A1  57                       push di
F9E6:00A2  55                       push bp
F9E6:00A3  8B EC                    mov bp, sp
F9E6:00A5  9B                       wait
F9E6:00A6  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:00A9  9A BC 03 F4 F9           lcall 0xf9f4, 0x3bc
F9E6:00AE  8B E5                    mov sp, bp
F9E6:00B0  5D                       pop bp
F9E6:00B1  5F                       pop di
F9E6:00B2  5E                       pop si
F9E6:00B3  CB                       retf

; -----------------------------------------------------------------------------
; sub_F9E6_00B4 (F9E6:00B4, phys 0xF9F14) -- farcall(12)
; -----------------------------------------------------------------------------
sub_F9E6_00B4:
F9E6:00B4  56                       push si
F9E6:00B5  57                       push di
F9E6:00B6  55                       push bp
F9E6:00B7  8B EC                    mov bp, sp
F9E6:00B9  9B                       wait
F9E6:00BA  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:00BD  9B                       wait
F9E6:00BE  DD 46 12                 fld qword ptr [bp + 0x12]
F9E6:00C1  9A 0E 00 F4 F9           lcall 0xf9f4, 0xe
F9E6:00C6  8B E5                    mov sp, bp
F9E6:00C8  5D                       pop bp
F9E6:00C9  5F                       pop di
F9E6:00CA  5E                       pop si
F9E6:00CB  CB                       retf
F9E6:00CC  00 00                    add byte ptr [bx + si], al
F9E6:00CE  00 00                    add byte ptr [bx + si], al
F9E6:00D0  00 00                    add byte ptr [bx + si], al
F9E6:00D2  E0 3F                    loopne 0x113

; -----------------------------------------------------------------------------
; sub_F9E6_00D4 (F9E6:00D4, phys 0xF9F34) -- farcall(3)
; -----------------------------------------------------------------------------
sub_F9E6_00D4:
F9E6:00D4  56                       push si
F9E6:00D5  57                       push di
F9E6:00D6  55                       push bp
F9E6:00D7  8B EC                    mov bp, sp
F9E6:00D9  9B                       wait
F9E6:00DA  DD 46 0A                 fld qword ptr [bp + 0xa]
F9E6:00DD  9B                       wait
F9E6:00DE  2E                       db 0x2E
F9E6:00DF  DD                       db 0xDD
