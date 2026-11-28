; =============================================================================
; Tektronix 11801 Executive Processor (EXP - Intel 80286 Real Mode)
; Complete Interrupt Vector Table Setup (F069:0439), All 13 Hardware ISRs
; (F069:0000..051F), and High-Resolution 8253 PIT Microsecond Timer (F47E).
;
; Byte-exact disassembly verified against firmware/exp_bank0_80286.bin.
; =============================================================================
F069:0000  08 00                    or byte ptr [bx + si], al
F069:0002  AF                       scasw ax, word ptr es:[di]
F069:0003  1A 0A                    sbb cl, byte ptr [bp + si]
F069:0005  00 AF 1A 10              add byte ptr [bx + 0x101a], ch
F069:0009  00 A4 2E 0C              add byte ptr [si + 0xc2e], ah
F069:000D  00 AF 1A 06              add byte ptr [bx + 0x61a], ch
F069:0011  00 AF 1A 04              add byte ptr [bx + 0x41a], ch
F069:0015  00 AF 1A 12              add byte ptr [bx + 0x121a], ch
F069:0019  00 AF 1A 14              add byte ptr [bx + 0x141a], ch
F069:001D  00 AF 1A 16              add byte ptr [bx + 0x161a], ch
F069:0021  00 AF 1A 02              add byte ptr [bx + 0x21a], ch
F069:0025  00 AF 1A 00              add byte ptr [bx + 0x1a], ch
F069:0029  00 AF 1A 0D              add byte ptr [bx + 0xd1a], ch
F069:002D  00 81 E9 E2              add byte ptr [bx + di - 0x1d17], al
F069:0031  00 F6                    add dh, dh
F069:0033  C1 20 74                 shl word ptr [bx + si], 0x74
F069:0036  03 0D                    add cx, word ptr [di]
F069:0038  00 82 F6 C1              add byte ptr [bp + si - 0x3e0a], al
F069:003C  40                       inc ax
F069:003D  74 03                    je 0x42
F069:003F  0D 00 88                 or ax, 0x8800
F069:0042  F6 C1 10                 test cl, 0x10
F069:0045  74 11                    je 0x58
F069:0047  0D 00 84                 or ax, 0x8400
F069:004A  8E C0                    mov es, ax
F069:004C  8B F2                    mov si, dx
F069:004E  BA 04 42                 mov dx, 0x4204
F069:0051  B0 40                    mov al, 0x40
F069:0053  EE                       out dx, al                   ; SCN2681 DUART Command Reg A
F069:0054  8C C0                    mov ax, es
F069:0056  8B D6                    mov dx, si
F069:0058  E9 B4 00                 jmp 0x10f
F069:005B  E9 90 00                 jmp 0xee
F069:005E  2E C5 3E 0C 00           lds di, ptr cs:[0xc]
F069:0063  80 3D 01                 cmp byte ptr [di], 1
F069:0066  75 F3                    jne 0x5b
F069:0068  2E C5 3E 10 00           lds di, ptr cs:[0x10]
F069:006D  C7 05 00 00              mov word ptr [di], 0
F069:0071  2E C5 3E 00 00           lds di, ptr cs:[0]
F069:0076  83 3D 00                 cmp word ptr [di], 0
F069:0079  75 5B                    jne 0xd6
F069:007B  BA 0A 42                 mov dx, 0x420a
F069:007E  B0 03                    mov al, 3
F069:0080  EE                       out dx, al                   ; SCN2681 DUART ISR / IMR
F069:0081  EB 53                    jmp 0xd6
F069:0083  2E C5 3E 0C 00           lds di, ptr cs:[0xc]
F069:0088  80 3D 01                 cmp byte ptr [di], 1
F069:008B  75 61                    jne 0xee
F069:008D  BA 0A 42                 mov dx, 0x420a
F069:0090  B0 02                    mov al, 2
F069:0092  EE                       out dx, al                   ; SCN2681 DUART ISR / IMR
F069:0093  2E C5 3E 10 00           lds di, ptr cs:[0x10]
F069:0098  C7 05 01 00              mov word ptr [di], 1
F069:009C  EB 38                    jmp 0xd6
F069:009E  F6 C1 80                 test cl, 0x80
F069:00A1  74 4B                    je 0xee
F069:00A3  BA 04 42                 mov dx, 0x4204
F069:00A6  B0 40                    mov al, 0x40
F069:00A8  EE                       out dx, al                   ; SCN2681 DUART Command Reg A
F069:00A9  80 CD 01                 or ch, 1
F069:00AC  EB 28                    jmp 0xd6
F069:00AE  EB 82                    jmp 0x32
F069:00B0  E9 79 FF                 jmp 0x2c
F069:00B3  80 FA 13                 cmp dl, 0x13
F069:00B6  74 CB                    je 0x83
F069:00B8  80 FA 00                 cmp dl, 0
F069:00BB  74 E1                    je 0x9e
F069:00BD  80 FA 11                 cmp dl, 0x11
F069:00C0  75 2C                    jne 0xee
F069:00C2  EB 9A                    jmp 0x5e
F069:00C4  80 CD 02                 or ch, 2
F069:00C7  EB 62                    jmp 0x12b

; -----------------------------------------------------------------------------
; isr_int3c_rs232_duart (F069:00C9, phys 0xF0759) -- INT 0x3C (Slave2 IR4): SCN2681 DUART RX/TX ISR with 1024B ring + XON/XOFF + RTS
; -----------------------------------------------------------------------------
isr_int3c_rs232_duart:
F069:00C9  50                       push ax
F069:00CA  1E                       push ds
F069:00CB  06                       push es
F069:00CC  60                       pushaw
F069:00CD  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:00CF  50                       push ax
F069:00D0  B0 05                    mov al, 5
F069:00D2  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:00D4  B5 00                    mov ch, 0
F069:00D6  BA 02 42                 mov dx, 0x4202
F069:00D9  EC                       in al, dx                    ; SCN2681 DUART Status Reg A / Clock Select A
F069:00DA  A8 01                    test al, 1
F069:00DC  74 78                    je 0x156
F069:00DE  8A C8                    mov cl, al
F069:00E0  BA 06 42                 mov dx, 0x4206
F069:00E3  EC                       in al, dx                    ; SCN2681 DUART RX/TX Holding Reg A
F069:00E4  8A D0                    mov dl, al
F069:00E6  80 E2 7F                 and dl, 0x7f
F069:00E9  80 FA 13                 cmp dl, 0x13
F069:00EC  76 C5                    jbe 0xb3
F069:00EE  B4 00                    mov ah, 0
F069:00F0  2E C5 3E 18 00           lds di, ptr cs:[0x18]
F069:00F5  8B 15                    mov dx, word ptr [di]
F069:00F7  2E C5 3E 1C 00           lds di, ptr cs:[0x1c]
F069:00FC  8B 1D                    mov bx, word ptr [di]
F069:00FE  2B D3                    sub dx, bx
F069:0100  81 C2 FF 03              add dx, 0x3ff
F069:0104  81 E2 FF 03              and dx, 0x3ff
F069:0108  74 21                    je 0x12b
F069:010A  F6 C1 70                 test cl, 0x70
F069:010D  75 9F                    jne 0xae
F069:010F  83 FA 01                 cmp dx, 1
F069:0112  74 9C                    je 0xb0
F069:0114  2E C4 36 20 00           les si, ptr cs:[0x20]
F069:0119  03 F3                    add si, bx
F069:011B  26 89 00                 mov word ptr es:[bx + si], ax
F069:011E  43                       inc bx
F069:011F  81 E3 FF 03              and bx, 0x3ff
F069:0123  89 1D                    mov word ptr [di], bx
F069:0125  81 FA FF 03              cmp dx, 0x3ff
F069:0129  74 99                    je 0xc4
F069:012B  81 FA FF 00              cmp dx, 0xff
F069:012F  77 A5                    ja 0xd6
F069:0131  2E C5 3E 0C 00           lds di, ptr cs:[0xc]
F069:0136  8A 15                    mov dl, byte ptr [di]
F069:0138  80 FA 00                 cmp dl, 0
F069:013B  74 99                    je 0xd6
F069:013D  2E C5 3E 14 00           lds di, ptr cs:[0x14]
F069:0142  C7 05 01 00              mov word ptr [di], 1
F069:0146  80 FA 01                 cmp dl, 1
F069:0149  75 03                    jne 0x14e
F069:014B  E9 CD 00                 jmp 0x21b
F069:014E  BA 1E 42                 mov dx, 0x421e
F069:0151  B0 01                    mov al, 1
F069:0153  EE                       out dx, al                   ; SCN2681 DUART Reset Output Port Bits
F069:0154  EB 80                    jmp 0xd6
F069:0156  A8 04                    test al, 4
F069:0158  74 42                    je 0x19c
F069:015A  2E C5 3E 04 00           lds di, ptr cs:[4]
F069:015F  83 3D 00                 cmp word ptr [di], 0
F069:0162  75 53                    jne 0x1b7
F069:0164  2E C5 3E 00 00           lds di, ptr cs:[0]
F069:0169  83 3D 00                 cmp word ptr [di], 0
F069:016C  75 2E                    jne 0x19c
F069:016E  2E C5 3E 10 00           lds di, ptr cs:[0x10]
F069:0173  83 3D 00                 cmp word ptr [di], 0
F069:0176  75 24                    jne 0x19c
F069:0178  2E C5 3E 08 00           lds di, ptr cs:[8]
F069:017D  C5 3D                    lds di, ptr [di]
F069:017F  81 3D 00 04              cmp word ptr [di], 0x400
F069:0183  74 7C                    je 0x201
F069:0185  8B 5D 0C                 mov bx, word ptr [di + 0xc]
F069:0188  43                       inc bx
F069:0189  89 5D 0C                 mov word ptr [di + 0xc], bx
F069:018C  C4 75 02                 les si, ptr [di + 2]
F069:018F  26 8A 40 FF              mov al, byte ptr es:[bx + si - 1]
F069:0193  BA 06 42                 mov dx, 0x4206
F069:0196  EE                       out dx, al                   ; SCN2681 DUART RX/TX Holding Reg A
F069:0197  3B 5D 0A                 cmp bx, word ptr [di + 0xa]
F069:019A  74 76                    je 0x212
F069:019C  BA 00 04                 mov dx, 0x400
F069:019F  B0 64                    mov al, 0x64
F069:01A1  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
F069:01A2  BA 00 09                 mov dx, 0x900
F069:01A5  B0 63                    mov al, 0x63
F069:01A7  EE                       out dx, al                   ; 8259A Master PIC Command
F069:01A8  F6 C5 03                 test ch, 3
F069:01AB  75 0C                    jne 0x1b9
F069:01AD  58                       pop ax
F069:01AE  24 0F                    and al, 0xf
F069:01B0  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:01B2  61                       popaw
F069:01B3  07                       pop es
F069:01B4  1F                       pop ds
F069:01B5  58                       pop ax
F069:01B6  CF                       iret
F069:01B7  EB 3C                    jmp 0x1f5
F069:01B9  B8 16 00                 mov ax, 0x16
F069:01BC  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:01BE  F6 C5 01                 test ch, 1
F069:01C1  74 11                    je 0x1d4
F069:01C3  51                       push cx
F069:01C4  2E C5 3E 24 00           lds di, ptr cs:[0x24]
F069:01C9  FF 35                    push word ptr [di]
F069:01CB  9A 04 07 EB EF           lcall 0xefeb, 0x704
F069:01D0  83 C4 02                 add sp, 2
F069:01D3  59                       pop cx
F069:01D4  F6 C5 02                 test ch, 2
F069:01D7  74 0F                    je 0x1e8
F069:01D9  2E C5 3E 28 00           lds di, ptr cs:[0x28]
F069:01DE  FF 35                    push word ptr [di]
F069:01E0  9A 04 07 EB EF           lcall 0xefeb, 0x704
F069:01E5  83 C4 02                 add sp, 2
F069:01E8  58                       pop ax
F069:01E9  24 0F                    and al, 0xf
F069:01EB  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:01ED  61                       popaw
F069:01EE  07                       pop es
F069:01EF  1F                       pop ds
F069:01F0  B8 11 00                 mov ax, 0x11
F069:01F3  CD 79                    int 0x79                     ; VRTX UI_EXIT
F069:01F5  8A 05                    mov al, byte ptr [di]
F069:01F7  C7 05 00 00              mov word ptr [di], 0
F069:01FB  BA 06 42                 mov dx, 0x4206
F069:01FE  EE                       out dx, al                   ; SCN2681 DUART RX/TX Holding Reg A
F069:01FF  EB 9B                    jmp 0x19c
F069:0201  BA 0A 42                 mov dx, 0x420a
F069:0204  B0 02                    mov al, 2
F069:0206  EE                       out dx, al                   ; SCN2681 DUART ISR / IMR
F069:0207  2E C5 3E 00 00           lds di, ptr cs:[0]
F069:020C  C7 05 01 00              mov word ptr [di], 1
F069:0210  EB 8A                    jmp 0x19c
F069:0212  51                       push cx
F069:0213  9A 00 00 BD EF           lcall 0xefbd, 0
F069:0218  59                       pop cx
F069:0219  EB 81                    jmp 0x19c
F069:021B  2E C5 3E 04 00           lds di, ptr cs:[4]
F069:0220  BA 02 42                 mov dx, 0x4202
F069:0223  EC                       in al, dx                    ; SCN2681 DUART Status Reg A / Clock Select A
F069:0224  A8 04                    test al, 4
F069:0226  B8 13 00                 mov ax, 0x13
F069:0229  74 07                    je 0x232
F069:022B  BA 06 42                 mov dx, 0x4206
F069:022E  EE                       out dx, al                   ; SCN2681 DUART RX/TX Holding Reg A
F069:022F  B8 00 00                 mov ax, 0
F069:0232  89 05                    mov word ptr [di], ax
F069:0234  E9 9F FE                 jmp 0xd6

; -----------------------------------------------------------------------------
; isr_int3d_aux_diag (F069:0237, phys 0xF08C7) -- INT 0x3D (Slave2 IR5): Aux/Diag ISR -> F7C9:0000
; -----------------------------------------------------------------------------
isr_int3d_aux_diag:
F069:0237  50                       push ax
F069:0238  B8 16 00                 mov ax, 0x16
F069:023B  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:023D  1E                       push ds
F069:023E  06                       push es
F069:023F  60                       pushaw
F069:0240  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:0242  50                       push ax
F069:0243  B0 05                    mov al, 5
F069:0245  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0247  9A 00 00 C9 F7           lcall 0xf7c9, 0
F069:024C  58                       pop ax
F069:024D  24 0F                    and al, 0xf
F069:024F  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0251  61                       popaw
F069:0252  07                       pop es
F069:0253  1F                       pop ds
F069:0254  B8 11 00                 mov ax, 0x11
F069:0257  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; isr_int24_ipc_master (F069:0259, phys 0xF08E9) -- INT 0x24 (Master IR4): IPC Master ISR -> F5F3:0C1B
; -----------------------------------------------------------------------------
isr_int24_ipc_master:
F069:0259  50                       push ax
F069:025A  B8 16 00                 mov ax, 0x16
F069:025D  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:025F  1E                       push ds
F069:0260  06                       push es
F069:0261  60                       pushaw
F069:0262  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:0264  50                       push ax
F069:0265  B0 05                    mov al, 5
F069:0267  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0269  9A 1B 0C F3 F5           lcall 0xf5f3, 0xc1b
F069:026E  58                       pop ax
F069:026F  24 0F                    and al, 0xf
F069:0271  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0273  61                       popaw
F069:0274  07                       pop es
F069:0275  1F                       pop ds
F069:0276  B8 11 00                 mov ax, 0x11
F069:0279  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; isr_int38_front_panel (F069:027B, phys 0xF090B) -- INT 0x38 (Slave2 IR0): Front-Panel Knob ISR -> F736:0000
; -----------------------------------------------------------------------------
isr_int38_front_panel:
F069:027B  50                       push ax
F069:027C  B8 16 00                 mov ax, 0x16
F069:027F  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:0281  1E                       push ds
F069:0282  06                       push es
F069:0283  60                       pushaw
F069:0284  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:0286  50                       push ax
F069:0287  B0 05                    mov al, 5
F069:0289  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:028B  9A 00 00 36 F7           lcall 0xf736, 0
F069:0290  58                       pop ax
F069:0291  24 0F                    and al, 0xf
F069:0293  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0295  61                       popaw
F069:0296  07                       pop es
F069:0297  1F                       pop ds
F069:0298  B8 11 00                 mov ax, 0x11
F069:029B  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; isr_int3a_gpib_9914 (F069:029D, phys 0xF092D) -- INT 0x3A (Slave2 IR2): GPIB TMS9914A ISR -> F523:0157
; -----------------------------------------------------------------------------
isr_int3a_gpib_9914:
F069:029D  50                       push ax
F069:029E  1E                       push ds
F069:029F  06                       push es
F069:02A0  60                       pushaw
F069:02A1  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:02A3  50                       push ax
F069:02A4  B0 05                    mov al, 5
F069:02A6  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:02A8  9A 57 01 23 F5           lcall 0xf523, 0x157
F069:02AD  8B C8                    mov cx, ax
F069:02AF  BA 00 04                 mov dx, 0x400
F069:02B2  B0 62                    mov al, 0x62
F069:02B4  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
F069:02B5  BA 00 09                 mov dx, 0x900
F069:02B8  B0 63                    mov al, 0x63
F069:02BA  EE                       out dx, al                   ; 8259A Master PIC Command
F069:02BB  E3 0A                    jcxz 0x2c7
F069:02BD  58                       pop ax
F069:02BE  24 0F                    and al, 0xf
F069:02C0  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:02C2  61                       popaw
F069:02C3  07                       pop es
F069:02C4  1F                       pop ds
F069:02C5  58                       pop ax
F069:02C6  CF                       iret
F069:02C7  58                       pop ax
F069:02C8  24 0F                    and al, 0xf
F069:02CA  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:02CC  61                       popaw
F069:02CD  07                       pop es
F069:02CE  1F                       pop ds
F069:02CF  B8 11 00                 mov ax, 0x11
F069:02D2  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; isr_int26_centronics (F069:02D4, phys 0xF0964) -- INT 0x26 (Master IR6): Centronics TX ISR -> F5CD:0039
; -----------------------------------------------------------------------------
isr_int26_centronics:
F069:02D4  1E                       push ds
F069:02D5  06                       push es
F069:02D6  60                       pushaw
F069:02D7  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:02D9  50                       push ax
F069:02DA  B0 05                    mov al, 5
F069:02DC  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:02DE  9A 39 00 CD F5           lcall 0xf5cd, 0x39
F069:02E3  58                       pop ax
F069:02E4  24 0F                    and al, 0xf
F069:02E6  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:02E8  61                       popaw
F069:02E9  07                       pop es
F069:02EA  1F                       pop ds
F069:02EB  CF                       iret

; -----------------------------------------------------------------------------
; isr_int2e_dsy_ipc (F069:02EC, phys 0xF097C) -- INT 0x2E (Slave1 IR6): Display/IPC Ring ISR -> F78E:01A7
; -----------------------------------------------------------------------------
isr_int2e_dsy_ipc:
F069:02EC  1E                       push ds
F069:02ED  06                       push es
F069:02EE  60                       pushaw
F069:02EF  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:02F1  50                       push ax
F069:02F2  B0 05                    mov al, 5
F069:02F4  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:02F6  9A A7 01 8E F7           lcall 0xf78e, 0x1a7
F069:02FB  58                       pop ax
F069:02FC  24 0F                    and al, 0xf
F069:02FE  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0300  61                       popaw
F069:0301  07                       pop es
F069:0302  1F                       pop ds
F069:0303  CF                       iret

; -----------------------------------------------------------------------------
; isr_int3e_aux_status (F069:0304, phys 0xF0994) -- INT 0x3E (Slave2 IR6): Aux Status ISR -> F74C:00AD
; -----------------------------------------------------------------------------
isr_int3e_aux_status:
F069:0304  50                       push ax
F069:0305  B8 16 00                 mov ax, 0x16
F069:0308  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:030A  1E                       push ds
F069:030B  06                       push es
F069:030C  60                       pushaw
F069:030D  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:030F  50                       push ax
F069:0310  B0 05                    mov al, 5
F069:0312  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0314  9A AD 00 4C F7           lcall 0xf74c, 0xad
F069:0319  58                       pop ax
F069:031A  24 0F                    and al, 0xf
F069:031C  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:031E  61                       popaw
F069:031F  07                       pop es
F069:0320  1F                       pop ds
F069:0321  B8 11 00                 mov ax, 0x11
F069:0324  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; isr_int28_wca_irq0 (F069:0326, phys 0xF09B6) -- INT 0x28 (Slave1 IR0): WCA IRQ0 (0x1860 bit 3) -> F1D1:00F8
; -----------------------------------------------------------------------------
isr_int28_wca_irq0:
F069:0326  50                       push ax
F069:0327  1E                       push ds
F069:0328  06                       push es
F069:0329  60                       pushaw
F069:032A  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:032C  50                       push ax
F069:032D  B0 05                    mov al, 5
F069:032F  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0331  BA 60 18                 mov dx, 0x1860
F069:0334  ED                       in ax, dx                    ; WCA Interrupt Status/Ack Register
F069:0335  25 63 00                 and ax, 0x63
F069:0338  0D 08 00                 or ax, 8
F069:033B  EF                       out dx, ax                   ; WCA Interrupt Status/Ack Register
F069:033C  9A F8 00 D1 F1           lcall 0xf1d1, 0xf8
F069:0341  8B C8                    mov cx, ax
F069:0343  BA 00 02                 mov dx, 0x200
F069:0346  B0 60                    mov al, 0x60
F069:0348  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
F069:0349  BA 00 09                 mov dx, 0x900
F069:034C  B0 61                    mov al, 0x61
F069:034E  EE                       out dx, al                   ; 8259A Master PIC Command
F069:034F  E3 0A                    jcxz 0x35b
F069:0351  58                       pop ax
F069:0352  24 0F                    and al, 0xf
F069:0354  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0356  61                       popaw
F069:0357  07                       pop es
F069:0358  1F                       pop ds
F069:0359  58                       pop ax
F069:035A  CF                       iret
F069:035B  58                       pop ax
F069:035C  24 0F                    and al, 0xf
F069:035E  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0360  61                       popaw
F069:0361  07                       pop es
F069:0362  1F                       pop ds
F069:0363  B8 11 00                 mov ax, 0x11
F069:0366  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; sub_F069_0368 (F069:0368, phys 0xF09F8) -- farcall(8)
; -----------------------------------------------------------------------------
sub_F069_0368:
F069:0368  B8 16 00                 mov ax, 0x16
F069:036B  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:036D  CB                       retf

; -----------------------------------------------------------------------------
; isr_int2a_wca_irq2 (F069:036E, phys 0xF09FE) -- INT 0x2A (Slave1 IR2): WCA IRQ2 (0x1860 bit 2) -> F1D1:0674
; -----------------------------------------------------------------------------
isr_int2a_wca_irq2:
F069:036E  1E                       push ds
F069:036F  06                       push es
F069:0370  60                       pushaw
F069:0371  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:0373  50                       push ax
F069:0374  B0 05                    mov al, 5
F069:0376  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:0378  9A 74 06 D1 F1           lcall 0xf1d1, 0x674
F069:037D  BA 60 18                 mov dx, 0x1860
F069:0380  ED                       in ax, dx                    ; WCA Interrupt Status/Ack Register
F069:0381  25 63 00                 and ax, 0x63
F069:0384  0D 04 00                 or ax, 4
F069:0387  EF                       out dx, ax                   ; WCA Interrupt Status/Ack Register
F069:0388  BA 00 02                 mov dx, 0x200
F069:038B  B0 20                    mov al, 0x20
F069:038D  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
F069:038E  B0 0B                    mov al, 0xb
F069:0390  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
F069:0391  EC                       in al, dx                    ; 8259A Slave PIC #1 Command
F069:0392  0A C0                    or al, al
F069:0394  75 06                    jne 0x39c
F069:0396  BA 00 09                 mov dx, 0x900
F069:0399  B0 20                    mov al, 0x20
F069:039B  EE                       out dx, al                   ; 8259A Master PIC Command
F069:039C  58                       pop ax
F069:039D  24 0F                    and al, 0xf
F069:039F  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:03A1  61                       popaw
F069:03A2  07                       pop es
F069:03A3  1F                       pop ds
F069:03A4  CF                       iret

; -----------------------------------------------------------------------------
; isr_int29_wca_irq1 (F069:03A5, phys 0xF0A35) -- INT 0x29 (Slave1 IR1): WCA IRQ1 (0x1860 bit 4) -> F1D1:06D8
; -----------------------------------------------------------------------------
isr_int29_wca_irq1:
F069:03A5  50                       push ax
F069:03A6  B8 16 00                 mov ax, 0x16
F069:03A9  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:03AB  1E                       push ds
F069:03AC  06                       push es
F069:03AD  60                       pushaw
F069:03AE  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:03B0  50                       push ax
F069:03B1  B0 05                    mov al, 5
F069:03B3  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:03B5  9A D8 06 D1 F1           lcall 0xf1d1, 0x6d8
F069:03BA  BA 60 18                 mov dx, 0x1860
F069:03BD  ED                       in ax, dx                    ; WCA Interrupt Status/Ack Register
F069:03BE  25 63 00                 and ax, 0x63
F069:03C1  0D 10 00                 or ax, 0x10
F069:03C4  EF                       out dx, ax                   ; WCA Interrupt Status/Ack Register
F069:03C5  BA 00 02                 mov dx, 0x200
F069:03C8  B0 20                    mov al, 0x20
F069:03CA  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
F069:03CB  B0 0B                    mov al, 0xb
F069:03CD  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
F069:03CE  EC                       in al, dx                    ; 8259A Slave PIC #1 Command
F069:03CF  0A C0                    or al, al
F069:03D1  75 06                    jne 0x3d9
F069:03D3  BA 00 09                 mov dx, 0x900
F069:03D6  B0 20                    mov al, 0x20
F069:03D8  EE                       out dx, al                   ; 8259A Master PIC Command
F069:03D9  58                       pop ax
F069:03DA  24 0F                    and al, 0xf
F069:03DC  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:03DE  61                       popaw
F069:03DF  07                       pop es
F069:03E0  1F                       pop ds
F069:03E1  B8 11 00                 mov ax, 0x11
F069:03E4  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; isr_int22_sys_tick_50hz (F069:03E6, phys 0xF0A76) -- INT 0x22 (Master IR2): 50 Hz (20 ms) VRTX UI_TIMER + uptime_ms + F1D1:07E2
; -----------------------------------------------------------------------------
isr_int22_sys_tick_50hz:
F069:03E6  50                       push ax
F069:03E7  B8 16 00                 mov ax, 0x16
F069:03EA  CD 79                    int 0x79                     ; VRTX UI_ENTER
F069:03EC  1E                       push ds
F069:03ED  06                       push es
F069:03EE  60                       pushaw
F069:03EF  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
F069:03F1  50                       push ax
F069:03F2  B0 05                    mov al, 5
F069:03F4  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:03F6  B8 12 00                 mov ax, 0x12
F069:03F9  CD 79                    int 0x79                     ; VRTX UI_TIMER
F069:03FB  B8 CE 19                 mov ax, 0x19ce
F069:03FE  8E D8                    mov ds, ax
F069:0400  83 06 84 05 14           add word ptr [0x584], 0x14
F069:0405  83 16 86 05 00           adc word ptr [0x586], 0
F069:040A  9A E2 07 D1 F1           lcall 0xf1d1, 0x7e2
F069:040F  BA 00 32                 mov dx, 0x3200
F069:0412  EC                       in al, dx                    ; PIT System Tick Interrupt Latch Ack
F069:0413  BA 00 09                 mov dx, 0x900
F069:0416  B0 62                    mov al, 0x62
F069:0418  EE                       out dx, al                   ; 8259A Master PIC Command
F069:0419  58                       pop ax
F069:041A  24 0F                    and al, 0xf
F069:041C  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
F069:041E  61                       popaw
F069:041F  07                       pop es
F069:0420  1F                       pop ds
F069:0421  B8 11 00                 mov ax, 0x11
F069:0424  CD 79                    int 0x79                     ; VRTX UI_EXIT

; -----------------------------------------------------------------------------
; sub_F069_0426 (F069:0426, phys 0xF0AB6) -- prologue
; -----------------------------------------------------------------------------
sub_F069_0426:
F069:0426  56                       push si
F069:0427  57                       push di
F069:0428  55                       push bp
F069:0429  8B EC                    mov bp, sp
F069:042B  9A 05 00 FF FF           lcall 0xffff, 5

; -----------------------------------------------------------------------------
; isr_int27_spurious (F069:0430, phys 0xF0AC0) -- INT 0x27 (Master IR7): Spurious IRQ7 handler
; -----------------------------------------------------------------------------
isr_int27_spurious:
F069:0430  60                       pushaw
F069:0431  BA 00 09                 mov dx, 0x900
F069:0434  B0 62                    mov al, 0x62
F069:0436  EE                       out dx, al                   ; 8259A Master PIC Command
F069:0437  61                       popaw
F069:0438  CF                       iret

; -----------------------------------------------------------------------------
; ivt_init (F069:0439, phys 0xF0AC9) -- Initialize IVT vectors 0x00..0xBF, 13 hardware ISRs, INT 0x79 VRTX, INT 0x80 config
; -----------------------------------------------------------------------------
ivt_init:
F069:0439  2B C0                    sub ax, ax
F069:043B  8E D8                    mov ds, ax
F069:043D  8B F8                    mov di, ax
F069:043F  B8 26 04                 mov ax, 0x426
F069:0442  BA 69 F0                 mov dx, 0xf069
F069:0445  8B C8                    mov cx, ax
F069:0447  C1 E9 04                 shr cx, 4
F069:044A  03 D1                    add dx, cx
F069:044C  25 0F 00                 and ax, 0xf
F069:044F  B9 C0 00                 mov cx, 0xc0
F069:0452  89 05                    mov word ptr [di], ax
F069:0454  89 55 02                 mov word ptr [di + 2], dx
F069:0457  83 C7 04                 add di, 4
F069:045A  4A                       dec dx
F069:045B  05 10 00                 add ax, 0x10
F069:045E  E2 F2                    loop 0x452
F069:0460  C7 06 F0 00 C9 00        mov word ptr [0xf0], 0xc9
F069:0466  C7 06 F2 00 69 F0        mov word ptr [0xf2], 0xf069
F069:046C  C7 06 F4 00 37 02        mov word ptr [0xf4], 0x237
F069:0472  C7 06 F6 00 69 F0        mov word ptr [0xf6], 0xf069
F069:0478  C7 06 90 00 59 02        mov word ptr [0x90], 0x259
F069:047E  C7 06 92 00 69 F0        mov word ptr [0x92], 0xf069
F069:0484  C7 06 E0 00 7B 02        mov word ptr [0xe0], 0x27b
F069:048A  C7 06 E2 00 69 F0        mov word ptr [0xe2], 0xf069
F069:0490  C7 06 E8 00 9D 02        mov word ptr [0xe8], 0x29d
F069:0496  C7 06 EA 00 69 F0        mov word ptr [0xea], 0xf069
F069:049C  C7 06 98 00 D4 02        mov word ptr [0x98], 0x2d4
F069:04A2  C7 06 9A 00 69 F0        mov word ptr [0x9a], 0xf069
F069:04A8  C7 06 B8 00 EC 02        mov word ptr [0xb8], 0x2ec
F069:04AE  C7 06 BA 00 69 F0        mov word ptr [0xba], 0xf069
F069:04B4  C7 06 F8 00 04 03        mov word ptr [0xf8], 0x304
F069:04BA  C7 06 FA 00 69 F0        mov word ptr [0xfa], 0xf069
F069:04C0  C7 06 A0 00 26 03        mov word ptr [0xa0], 0x326
F069:04C6  C7 06 A2 00 69 F0        mov word ptr [0xa2], 0xf069
F069:04CC  C7 06 A4 00 A5 03        mov word ptr [0xa4], 0x3a5
F069:04D2  C7 06 A6 00 69 F0        mov word ptr [0xa6], 0xf069
F069:04D8  C7 06 A8 00 6E 03        mov word ptr [0xa8], 0x36e
F069:04DE  C7 06 AA 00 69 F0        mov word ptr [0xaa], 0xf069
F069:04E4  C7 06 88 00 E6 03        mov word ptr [0x88], 0x3e6
F069:04EA  C7 06 8A 00 69 F0        mov word ptr [0x8a], 0xf069
F069:04F0  C7 06 9C 00 30 04        mov word ptr [0x9c], 0x430
F069:04F6  C7 06 9E 00 69 F0        mov word ptr [0x9e], 0xf069
F069:04FC  C7 06 E4 01 00 00        mov word ptr [0x1e4], 0
F069:0502  C7 06 E6 01 7B F3        mov word ptr [0x1e6], 0xf37b
F069:0508  C7 06 00 02 C8 00        mov word ptr [0x200], 0xc8
F069:050E  C7 06 02 02 DB EF        mov word ptr [0x202], 0xefdb
F069:0514  CB                       retf
; --- Data: Alignment pad (F069:0515..F069:051F) ---
F069:0515  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
F069:051D  FF FF FF                 db 0xFF,0xFF,0xFF  ; ...
; --- Data: 1000us constant (0x03E8) (F47E:0000..F47E:0001) ---
F47E:0000  E8 03                    db 0xE8,0x03  ; ..
F47E:0002  1E                       push ds
F47E:0003  53                       push bx
F47E:0004  51                       push cx
F47E:0005  9C                       pushf
F47E:0006  FA                       cli
F47E:0007  BA 06 31                 mov dx, 0x3106
F47E:000A  B0 00                    mov al, 0
F47E:000C  EE                       out dx, al                   ; Intel 8253/8254 PIT Mode/Command Register
F47E:000D  BA 00 31                 mov dx, 0x3100
F47E:0010  EC                       in al, dx                    ; Intel 8253/8254 PIT Channel 0
F47E:0011  8A E0                    mov ah, al
F47E:0013  EC                       in al, dx                    ; Intel 8253/8254 PIT Channel 0
F47E:0014  86 E0                    xchg al, ah
F47E:0016  BB 40 9C                 mov bx, 0x9c40
F47E:0019  2B D8                    sub bx, ax
F47E:001B  D1 EB                    shr bx, 1
F47E:001D  BA 00 09                 mov dx, 0x900
F47E:0020  B8 0B 0A                 mov ax, 0xa0b
F47E:0023  EE                       out dx, al                   ; 8259A Master PIC Command
F47E:0024  EC                       in al, dx                    ; 8259A Master PIC Command
F47E:0025  86 E0                    xchg al, ah
F47E:0027  EE                       out dx, al                   ; 8259A Master PIC Command
F47E:0028  EC                       in al, dx                    ; 8259A Master PIC Command
F47E:0029  25 04 04                 and ax, 0x404
F47E:002C  74 0C                    je 0x3a
F47E:002E  81 FB 10 27              cmp bx, 0x2710
F47E:0032  77 08                    ja 0x3c
F47E:0034  81 C3 20 4E              add bx, 0x4e20
F47E:0038  EB 04                    jmp 0x3e
F47E:003A  90                       nop
F47E:003B  90                       nop
F47E:003C  90                       nop
F47E:003D  90                       nop
F47E:003E  B8 CE 19                 mov ax, 0x19ce
F47E:0041  8E D8                    mov ds, ax
F47E:0043  A1 86 05                 mov ax, word ptr [0x586]
F47E:0046  2E F7 26 00 00           mul word ptr cs:[0]
F47E:004B  8B C8                    mov cx, ax
F47E:004D  A1 84 05                 mov ax, word ptr [0x584]
F47E:0050  2E F7 26 00 00           mul word ptr cs:[0]
F47E:0055  03 C3                    add ax, bx
F47E:0057  13 D1                    adc dx, cx
F47E:0059  0E                       push cs
F47E:005A  68 5F 00                 push 0x5f
F47E:005D  90                       nop
F47E:005E  CF                       iret
F47E:005F  59                       pop cx
F47E:0060  5B                       pop bx
F47E:0061  1F                       pop ds
F47E:0062  CB                       retf
F47E:0063  B8                       db 0xB8

; -----------------------------------------------------------------------------
; timer_get_uptime_ms (F47E:0064, phys 0xF4844) -- manual
; -----------------------------------------------------------------------------
timer_get_uptime_ms:
F47E:0064  CE                       into
F47E:0065  19 8E D8 C5              sbb word ptr [bp - 0x3a28], cx
F47E:0069  06                       push es
F47E:006A  84 05                    test byte ptr [di], al
F47E:006C  8C DA                    mov dx, ds

; -----------------------------------------------------------------------------
; timer_elapsed_ms (F47E:006E, phys 0xF484E) -- manual
; -----------------------------------------------------------------------------
timer_elapsed_ms:
F47E:006E  CB                       retf
F47E:006F  B8 CE 19                 mov ax, 0x19ce
F47E:0072  8E D8                    mov ds, ax
F47E:0074  C5 06 84 05              lds ax, ptr [0x584]
F47E:0078  8C DA                    mov dx, ds
F47E:007A  8B DC                    mov bx, sp
F47E:007C  36 2B 47 04              sub ax, word ptr ss:[bx + 4]
F47E:0080  36 1B 57 06              sbb dx, word ptr ss:[bx + 6]
F47E:0084  CB                       retf
; --- Data: Alignment pad (F47E:0085..F47E:008F) ---
F47E:0085  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
F47E:008D  FF FF FF                 db 0xFF,0xFF,0xFF  ; ...
