; =============================================================================
; Tektronix 11801 Executive Processor (EXP - Intel 80286 Real Mode)
; Complete Kernel Core, Fatal Panic Handler, MMU Bank Switchers, VRTX/86 Rev. 3.04
; Task Create/Switch Hooks (Lazy 80287 FPU + Per-Task MMU Bank), Syscall Wrappers,
; and Idle Task T04 (Segment EFEB:0000..07DF).
;
; Byte-exact disassembly verified against firmware/exp_bank0_80286.bin.
; =============================================================================

; -----------------------------------------------------------------------------
; kernel_panic (EFEB:0000, phys 0xEFEB0) -- Fatal software error handler: walks 4 BP frames, calls Bank 1 847E:0347, halts 0xBEAD/0xFACE
; -----------------------------------------------------------------------------
kernel_panic:
EFEB:0000  9C                       pushf
EFEB:0001  FA                       cli
EFEB:0002  55                       push bp
EFEB:0003  8B EC                    mov bp, sp
EFEB:0005  06                       push es
EFEB:0006  1E                       push ds
EFEB:0007  57                       push di
EFEB:0008  56                       push si
EFEB:0009  52                       push dx
EFEB:000A  51                       push cx
EFEB:000B  53                       push bx
EFEB:000C  50                       push ax
EFEB:000D  9A 73 02 AB A4           lcall 0xa4ab, 0x273
EFEB:0012  52                       push dx
EFEB:0013  50                       push ax
EFEB:0014  B9 04 00                 mov cx, 4
EFEB:0017  8B D1                    mov dx, cx
EFEB:0019  C1 E2 02                 shl dx, 2
EFEB:001C  2B E2                    sub sp, dx
EFEB:001E  D1 EA                    shr dx, 1
EFEB:0020  83 C2 0E                 add dx, 0xe
EFEB:0023  8C D0                    mov ax, ss
EFEB:0025  8E D8                    mov ds, ax
EFEB:0027  8B FC                    mov di, sp
EFEB:0029  8B 76 00                 mov si, word ptr [bp]
EFEB:002C  81 FE F0 FF              cmp si, 0xfff0
EFEB:0030  73 3C                    jae 0x6e
EFEB:0032  8B 44 06                 mov ax, word ptr [si + 6]
EFEB:0035  89 45 02                 mov word ptr [di + 2], ax
EFEB:0038  8B 44 08                 mov ax, word ptr [si + 8]
EFEB:003B  89 05                    mov word ptr [di], ax
EFEB:003D  83 C7 04                 add di, 4
EFEB:0040  8B 34                    mov si, word ptr [si]
EFEB:0042  E2 E8                    loop 0x2c
EFEB:0044  B8 CE 19                 mov ax, 0x19ce
EFEB:0047  8E D8                    mov ds, ax
EFEB:0049  8B 1E 02 00              mov bx, word ptr [2]
EFEB:004D  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
EFEB:004F  8A F8                    mov bh, al
EFEB:0051  53                       push bx
EFEB:0052  B0 05                    mov al, 5
EFEB:0054  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
EFEB:0056  FF 76 04                 push word ptr [bp + 4]
EFEB:0059  FF 76 06                 push word ptr [bp + 6]
EFEB:005C  8B C4                    mov ax, sp
EFEB:005E  52                       push dx
EFEB:005F  16                       push ss
EFEB:0060  50                       push ax
EFEB:0061  9A 47 03 7E 84           lcall 0x847e, 0x347
EFEB:0066  FA                       cli
EFEB:0067  B8 AD BE                 mov ax, 0xbead
EFEB:006A  BB CE FA                 mov bx, 0xface
EFEB:006D  F4                       hlt
EFEB:006E  2B C0                    sub ax, ax
EFEB:0070  89 45 02                 mov word ptr [di + 2], ax
EFEB:0073  89 05                    mov word ptr [di], ax
EFEB:0075  83 C7 04                 add di, 4
EFEB:0078  E2 F6                    loop 0x70
EFEB:007A  EB C8                    jmp 0x44
EFEB:007C  90                       nop

; -----------------------------------------------------------------------------
; fpu_init (EFEB:007D, phys 0xEFF2D) -- Initialize Intel 80287 FPU (fninit, fldcw 0x13BF)
; -----------------------------------------------------------------------------
fpu_init:
EFEB:007D  DB E3                    fninit
EFEB:007F  55                       push bp
EFEB:0080  68 BF 13                 push 0x13bf
EFEB:0083  8B EC                    mov bp, sp
EFEB:0085  9B                       wait
EFEB:0086  D9 6E 00                 fldcw word ptr [bp]
EFEB:0089  83 C4 02                 add sp, 2
EFEB:008C  5D                       pop bp
EFEB:008D  9B                       wait
EFEB:008E  C3                       ret

; -----------------------------------------------------------------------------
; pic_init_all (EFEB:008F, phys 0xEFF3F) -- Initialize Master (0x0900), Slave1 (0x0200), Slave2 (0x0400) 8259A PICs
; -----------------------------------------------------------------------------
pic_init_all:
EFEB:008F  B0 19                    mov al, 0x19
EFEB:0091  BA 00 09                 mov dx, 0x900
EFEB:0094  EE                       out dx, al                   ; 8259A Master PIC Command
EFEB:0095  B0 20                    mov al, 0x20
EFEB:0097  BA 02 09                 mov dx, 0x902
EFEB:009A  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
EFEB:009B  B0 0A                    mov al, 0xa
EFEB:009D  BA 02 09                 mov dx, 0x902
EFEB:00A0  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
EFEB:00A1  B0 0D                    mov al, 0xd
EFEB:00A3  BA 02 09                 mov dx, 0x902
EFEB:00A6  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
EFEB:00A7  B0 48                    mov al, 0x48
EFEB:00A9  BA 00 09                 mov dx, 0x900
EFEB:00AC  EE                       out dx, al                   ; 8259A Master PIC Command
EFEB:00AD  B0 C2                    mov al, 0xc2
EFEB:00AF  BA 00 09                 mov dx, 0x900
EFEB:00B2  EE                       out dx, al                   ; 8259A Master PIC Command
EFEB:00B3  B0 FF                    mov al, 0xff
EFEB:00B5  BA 02 09                 mov dx, 0x902
EFEB:00B8  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
EFEB:00B9  B0 19                    mov al, 0x19
EFEB:00BB  BA 00 02                 mov dx, 0x200
EFEB:00BE  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
EFEB:00BF  B0 28                    mov al, 0x28
EFEB:00C1  BA 02 02                 mov dx, 0x202
EFEB:00C4  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
EFEB:00C5  B0 01                    mov al, 1
EFEB:00C7  BA 02 02                 mov dx, 0x202
EFEB:00CA  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
EFEB:00CB  B0 09                    mov al, 9
EFEB:00CD  BA 02 02                 mov dx, 0x202
EFEB:00D0  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
EFEB:00D1  B0 48                    mov al, 0x48
EFEB:00D3  BA 00 02                 mov dx, 0x200
EFEB:00D6  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
EFEB:00D7  B0 FF                    mov al, 0xff
EFEB:00D9  BA 02 02                 mov dx, 0x202
EFEB:00DC  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
EFEB:00DD  B0 19                    mov al, 0x19
EFEB:00DF  BA 00 04                 mov dx, 0x400
EFEB:00E2  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
EFEB:00E3  B0 38                    mov al, 0x38
EFEB:00E5  BA 02 04                 mov dx, 0x402
EFEB:00E8  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
EFEB:00E9  B0 03                    mov al, 3
EFEB:00EB  BA 02 04                 mov dx, 0x402
EFEB:00EE  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
EFEB:00EF  B0 09                    mov al, 9
EFEB:00F1  BA 02 04                 mov dx, 0x402
EFEB:00F4  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
EFEB:00F5  B0 48                    mov al, 0x48
EFEB:00F7  BA 00 04                 mov dx, 0x400
EFEB:00FA  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
EFEB:00FB  B0 C3                    mov al, 0xc3
EFEB:00FD  BA 00 04                 mov dx, 0x400
EFEB:0100  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
EFEB:0101  B0 FF                    mov al, 0xff
EFEB:0103  BA 02 04                 mov dx, 0x402
EFEB:0106  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
EFEB:0107  BA 00 02                 mov dx, 0x200
EFEB:010A  B0 60                    mov al, 0x60
EFEB:010C  B9 08 00                 mov cx, 8
EFEB:010F  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
EFEB:0110  FE C0                    inc al
EFEB:0112  E2 FB                    loop 0x10f
EFEB:0114  BA 00 04                 mov dx, 0x400
EFEB:0117  B0 60                    mov al, 0x60
EFEB:0119  B9 08 00                 mov cx, 8
EFEB:011C  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
EFEB:011D  FE C0                    inc al
EFEB:011F  E2 FB                    loop 0x11c
EFEB:0121  BA 00 09                 mov dx, 0x900
EFEB:0124  B0 60                    mov al, 0x60
EFEB:0126  B9 08 00                 mov cx, 8
EFEB:0129  EE                       out dx, al                   ; 8259A Master PIC Command
EFEB:012A  FE C0                    inc al
EFEB:012C  E2 FB                    loop 0x129
EFEB:012E  C3                       ret

; -----------------------------------------------------------------------------
; pit_init_50hz (EFEB:012F, phys 0xEFFDF) -- Initialize 8253 PIT Ch0 (0x3100/0x3106) to 50 Hz (20 ms, divisor 40000)
; -----------------------------------------------------------------------------
pit_init_50hz:
EFEB:012F  BA 06 31                 mov dx, 0x3106
EFEB:0132  B0 34                    mov al, 0x34
EFEB:0134  EE                       out dx, al                   ; Intel 8253/8254 PIT Mode/Command Register
EFEB:0135  BA 00 31                 mov dx, 0x3100
EFEB:0138  B0 40                    mov al, 0x40
EFEB:013A  EE                       out dx, al                   ; Intel 8253/8254 PIT Channel 0
EFEB:013B  B0 9C                    mov al, 0x9c
EFEB:013D  EE                       out dx, al                   ; Intel 8253/8254 PIT Channel 0
EFEB:013E  BA 00 32                 mov dx, 0x3200
EFEB:0141  EC                       in al, dx                    ; PIT System Tick Interrupt Latch Ack
EFEB:0142  B0 00                    mov al, 0
EFEB:0144  EE                       out dx, al                   ; PIT System Tick Interrupt Latch Ack
EFEB:0145  CB                       retf

; -----------------------------------------------------------------------------
; wca_hw_clear (EFEB:0146, phys 0xEFFF6) -- Reset WCA registers 0x1900=5 and 0x1800..0x181A=0
; -----------------------------------------------------------------------------
wca_hw_clear:
EFEB:0146  B8 05 00                 mov ax, 5
EFEB:0149  BA 00 19                 mov dx, 0x1900
EFEB:014C  EF                       out dx, ax                   ; WCA Mode Control Register
EFEB:014D  2B C0                    sub ax, ax
EFEB:014F  BA 00 18                 mov dx, 0x1800
EFEB:0152  EF                       out dx, ax                   ; WCA Channel/Adder Register Bank
EFEB:0153  BA 02 18                 mov dx, 0x1802
EFEB:0156  EF                       out dx, ax
EFEB:0157  BA 04 18                 mov dx, 0x1804
EFEB:015A  EF                       out dx, ax
EFEB:015B  BA 06 18                 mov dx, 0x1806
EFEB:015E  EF                       out dx, ax
EFEB:015F  BA 08 18                 mov dx, 0x1808
EFEB:0162  EF                       out dx, ax
EFEB:0163  BA 0A 18                 mov dx, 0x180a
EFEB:0166  EF                       out dx, ax
EFEB:0167  BA 0C 18                 mov dx, 0x180c
EFEB:016A  EF                       out dx, ax
EFEB:016B  BA 0E 18                 mov dx, 0x180e
EFEB:016E  EF                       out dx, ax
EFEB:016F  BA 10 18                 mov dx, 0x1810
EFEB:0172  EF                       out dx, ax
EFEB:0173  BA 12 18                 mov dx, 0x1812
EFEB:0176  EF                       out dx, ax
EFEB:0177  BA 14 18                 mov dx, 0x1814
EFEB:017A  EF                       out dx, ax
EFEB:017B  BA 16 18                 mov dx, 0x1816
EFEB:017E  EF                       out dx, ax
EFEB:017F  BA 18 18                 mov dx, 0x1818
EFEB:0182  EF                       out dx, ax
EFEB:0183  BA 1A 18                 mov dx, 0x181a
EFEB:0186  EF                       out dx, ax
EFEB:0187  C3                       ret
EFEB:0188  68 FF 10                 push 0x10ff
EFEB:018B  68 30 00                 push 0x30
EFEB:018E  6A 00                    push 0
EFEB:0190  9A 60 01 BB F0           lcall 0xf0bb, 0x160
EFEB:0195  83 C4 06                 add sp, 6
EFEB:0198  C3                       ret
EFEB:0199  B8 CE 19                 mov ax, 0x19ce
EFEB:019C  8E D8                    mov ds, ax
EFEB:019E  A1 8C 05                 mov ax, word ptr [0x58c]
EFEB:01A1  8B 1E 88 05              mov bx, word ptr [0x588]
EFEB:01A5  2B C3                    sub ax, bx
EFEB:01A7  C1 E8 06                 shr ax, 6
EFEB:01AA  50                       push ax
EFEB:01AB  53                       push bx
EFEB:01AC  9A 00 00 17 F1           lcall 0xf117, 0
EFEB:01B1  83 C4 04                 add sp, 4
EFEB:01B4  C3                       ret

; -----------------------------------------------------------------------------
; kbd_8279_init (EFEB:01B5, phys 0xF0065) -- Initialize Intel 8279 keyboard/display controller (0x3302)
; -----------------------------------------------------------------------------
kbd_8279_init:
EFEB:01B5  BA 02 33                 mov dx, 0x3302
EFEB:01B8  B8 04 00                 mov ax, 4
EFEB:01BB  EF                       out dx, ax                   ; Intel 8279 Keyboard/Display Controller Command/Status
EFEB:01BC  B9 00 30                 mov cx, 0x3000
EFEB:01BF  E2 FE                    loop 0x1bf
EFEB:01C1  B8 22 00                 mov ax, 0x22
EFEB:01C4  EF                       out dx, ax                   ; Intel 8279 Keyboard/Display Controller Command/Status
EFEB:01C5  B9 00 30                 mov cx, 0x3000
EFEB:01C8  E2 FE                    loop 0x1c8
EFEB:01CA  B8 C1 00                 mov ax, 0xc1
EFEB:01CD  EF                       out dx, ax                   ; Intel 8279 Keyboard/Display Controller Command/Status
EFEB:01CE  BB 0C 00                 mov bx, 0xc
EFEB:01D1  B8 E0 00                 mov ax, 0xe0
EFEB:01D4  B9 00 30                 mov cx, 0x3000
EFEB:01D7  E2 FE                    loop 0x1d7
EFEB:01D9  EF                       out dx, ax                   ; Intel 8279 Keyboard/Display Controller Command/Status
EFEB:01DA  4B                       dec bx
EFEB:01DB  83 FB 00                 cmp bx, 0
EFEB:01DE  75 F4                    jne 0x1d4
EFEB:01E0  C3                       ret
EFEB:01E1  BA 08 10                 mov dx, 0x1008
EFEB:01E4  2B C0                    sub ax, ax
EFEB:01E6  EF                       out dx, ax
EFEB:01E7  C3                       ret

; -----------------------------------------------------------------------------
; kernel_cb_init (EFEB:01E8, phys 0xF0098) -- Initialize Kernel Control Block (19CE:0000) & probe expanded RAM (0x1980 bit 8)
; -----------------------------------------------------------------------------
kernel_cb_init:
EFEB:01E8  BB 97 18                 mov bx, 0x1897
EFEB:01EB  8E C3                    mov es, bx
EFEB:01ED  26 F7 06 04 00 01 00     test word ptr es:[4], 1
EFEB:01F4  75 06                    jne 0x1fc
EFEB:01F6  BE F4 00                 mov si, 0xf4
EFEB:01F9  EB 04                    jmp 0x1ff
EFEB:01FB  90                       nop
EFEB:01FC  BE F6 00                 mov si, 0xf6
EFEB:01FF  B8 DB EF                 mov ax, 0xefdb
EFEB:0202  8E D8                    mov ds, ax
EFEB:0204  B8 CE 19                 mov ax, 0x19ce
EFEB:0207  8E C0                    mov es, ax
EFEB:0209  BF 00 00                 mov di, 0
EFEB:020C  A5                       movsw word ptr es:[di], word ptr [si]
EFEB:020D  BB CE 19                 mov bx, 0x19ce
EFEB:0210  8E DB                    mov ds, bx
EFEB:0212  BB 5A 00                 mov bx, 0x5a
EFEB:0215  89 1E 7E 05              mov word ptr [0x57e], bx
EFEB:0219  89 1E 80 05              mov word ptr [0x580], bx
EFEB:021D  C7 06 54 00 00 00        mov word ptr [0x54], 0
EFEB:0223  C7 06 58 00 01 00        mov word ptr [0x58], 1
EFEB:0229  C7 06 02 00 00 00        mov word ptr [2], 0
EFEB:022F  C7 06 84 05 00 00        mov word ptr [0x584], 0
EFEB:0235  C7 06 86 05 00 00        mov word ptr [0x586], 0
EFEB:023B  BA 80 19                 mov dx, 0x1980
EFEB:023E  ED                       in ax, dx                    ; System Memory Config Register
EFEB:023F  25 00 01                 and ax, 0x100
EFEB:0242  75 14                    jne 0x258
EFEB:0244  C7 06 88 05 00 40        mov word ptr [0x588], 0x4000
EFEB:024A  C7 06 8A 05 00 40        mov word ptr [0x58a], 0x4000
EFEB:0250  C7 06 8C 05 00 5F        mov word ptr [0x58c], 0x5f00
EFEB:0256  EB 12                    jmp 0x26a
EFEB:0258  C7 06 88 05 00 40        mov word ptr [0x588], 0x4000
EFEB:025E  C7 06 8A 05 00 40        mov word ptr [0x58a], 0x4000
EFEB:0264  C7 06 8C 05 00 7F        mov word ptr [0x58c], 0x7f00
EFEB:026A  1E                       push ds
EFEB:026B  07                       pop es
EFEB:026C  BF 04 00                 mov di, 4
EFEB:026F  BB CE 19                 mov bx, 0x19ce
EFEB:0272  8E DB                    mov ds, bx
EFEB:0274  8B 0E 00 00              mov cx, word ptr [0]
EFEB:0278  D1 E1                    shl cx, 1
EFEB:027A  2B C0                    sub ax, ax
EFEB:027C  FC                       cld
EFEB:027D  F3 AB                    rep stosw word ptr es:[di], ax
EFEB:027F  C3                       ret

; -----------------------------------------------------------------------------
; kernel_start_vrtx (EFEB:0280, phys 0xF0130) -- VRTX/86 Rev. 3.04 bootstrap: drivers, 20-task creation, timeslice=3, VRTX_GO
; -----------------------------------------------------------------------------
kernel_start_vrtx:
EFEB:0280  FA                       cli
EFEB:0281  B8 30 11                 mov ax, 0x1130
EFEB:0284  8E C0                    mov es, ax
EFEB:0286  8E D0                    mov ss, ax
EFEB:0288  BB DB EF                 mov bx, 0xefdb
EFEB:028B  8E DB                    mov ds, bx
EFEB:028D  BB F8 00                 mov bx, 0xf8
EFEB:0290  8B 27                    mov sp, word ptr [bx]
EFEB:0292  8B 0F                    mov cx, word ptr [bx]
EFEB:0294  D1 E9                    shr cx, 1
EFEB:0296  2B FF                    sub di, di
EFEB:0298  B8 CD AB                 mov ax, 0xabcd
EFEB:029B  FC                       cld
EFEB:029C  F3 AB                    rep stosw word ptr es:[di], ax
EFEB:029E  B0 05                    mov al, 5
EFEB:02A0  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
EFEB:02A2  9A 39 04 69 F0           lcall 0xf069, 0x439
EFEB:02A7  E8 D2 FD                 call 0x7c
EFEB:02AA  E8 E2 FD                 call 0x8f
EFEB:02AD  9A 2F 01 EB EF           lcall 0xefeb, 0x12f
EFEB:02B2  E8 91 FE                 call 0x146
EFEB:02B5  E8 29 FF                 call 0x1e1
EFEB:02B8  E8 FA FE                 call 0x1b5
EFEB:02BB  B8 30 00                 mov ax, 0x30
EFEB:02BE  CD 79                    int 0x79                     ; VRTX VRTX_INIT
EFEB:02C0  3C 00                    cmp al, 0
EFEB:02C2  74 05                    je 0x2c9
EFEB:02C4  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:02C9  E8 1C FF                 call 0x1e8
EFEB:02CC  E8 B9 FE                 call 0x188
EFEB:02CF  E8 C7 FE                 call 0x199
EFEB:02D2  9A 9E 05 EB F2           lcall 0xf2eb, 0x59e
EFEB:02D7  9A 09 00 C9 F7           lcall 0xf7c9, 9
EFEB:02DC  9A 33 06 EB F2           lcall 0xf2eb, 0x633
EFEB:02E1  9A 00 00 6F F3           lcall 0xf36f, 0
EFEB:02E6  9A 46 01 AC F4           lcall 0xf4ac, 0x146
EFEB:02EB  9A 32 01 23 F5           lcall 0xf523, 0x132
EFEB:02F0  68 00 08                 push 0x800
EFEB:02F3  B8 CE 19                 mov ax, 0x19ce
EFEB:02F6  8E D8                    mov ds, ax
EFEB:02F8  FF 36 8C 05              push word ptr [0x58c]
EFEB:02FC  6A 00                    push 0
EFEB:02FE  9A 66 0E D1 F1           lcall 0xf1d1, 0xe66
EFEB:0303  83 C4 06                 add sp, 6
EFEB:0306  BA 02 09                 mov dx, 0x902
EFEB:0309  EC                       in al, dx                    ; 8259A Master PIC Data / IMR
EFEB:030A  25 FD 00                 and ax, 0xfd
EFEB:030D  25 F7 00                 and ax, 0xf7
EFEB:0310  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
EFEB:0311  B8 CE 19                 mov ax, 0x19ce
EFEB:0314  8E D8                    mov ds, ax
EFEB:0316  C7 06 56 00 01 00        mov word ptr [0x56], 1
EFEB:031C  8B 16 00 00              mov dx, word ptr [0]
EFEB:0320  83 FA 00                 cmp dx, 0
EFEB:0323  74 2F                    je 0x354
EFEB:0325  B8 DB EF                 mov ax, 0xefdb
EFEB:0328  8E D8                    mov ds, ax
EFEB:032A  BE 00 00                 mov si, 0
EFEB:032D  8A 2C                    mov ch, byte ptr [si]
EFEB:032F  8A 4C 01                 mov cl, byte ptr [si + 1]
EFEB:0332  C4 5C 02                 les bx, ptr [si + 2]
EFEB:0335  B8 00 00                 mov ax, 0
EFEB:0338  CD 79                    int 0x79                     ; VRTX syscall
EFEB:033A  3C 00                    cmp al, 0
EFEB:033C  74 05                    je 0x343
EFEB:033E  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0343  83 C6 0A                 add si, 0xa
EFEB:0346  4A                       dec dx
EFEB:0347  75 E4                    jne 0x32d
EFEB:0349  B8 CE 19                 mov ax, 0x19ce
EFEB:034C  8E D8                    mov ds, ax
EFEB:034E  C7 06 56 00 00 00        mov word ptr [0x56], 0
EFEB:0354  B9 03 00                 mov cx, 3
EFEB:0357  B8 15 00                 mov ax, 0x15
EFEB:035A  CD 79                    int 0x79                     ; VRTX SC_TSLICE
EFEB:035C  BA 02 09                 mov dx, 0x902
EFEB:035F  EC                       in al, dx                    ; 8259A Master PIC Data / IMR
EFEB:0360  25 FB 00                 and ax, 0xfb
EFEB:0363  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
EFEB:0364  FB                       sti
EFEB:0365  B8 31 00                 mov ax, 0x31
EFEB:0368  CD 79                    int 0x79                     ; VRTX VRTX_GO

; -----------------------------------------------------------------------------
; vrtx_tcreate_hook (EFEB:036A, phys 0xF021A) -- VRTX user task-create hook: allocate 94-byte 80287 slot, stack in 0x1130, set MMU bank
; -----------------------------------------------------------------------------
vrtx_tcreate_hook:
EFEB:036A  60                       pushaw
EFEB:036B  06                       push es
EFEB:036C  1E                       push ds
EFEB:036D  B8 DB EF                 mov ax, 0xefdb
EFEB:0370  50                       push ax
EFEB:0371  B8 CE 19                 mov ax, 0x19ce
EFEB:0374  50                       push ax
EFEB:0375  8B EC                    mov bp, sp
EFEB:0377  8E 46 02                 mov es, word ptr [bp + 2]
EFEB:037A  8A 45 09                 mov al, byte ptr [di + 9]
EFEB:037D  B4 00                    mov ah, 0
EFEB:037F  48                       dec ax
EFEB:0380  6B C0 0A                 imul ax, ax, 0xa
EFEB:0383  05 00 00                 add ax, 0
EFEB:0386  8B F0                    mov si, ax
EFEB:0388  26 8A 44 09              mov al, byte ptr es:[si + 9]
EFEB:038C  88 45 06                 mov byte ptr [di + 6], al
EFEB:038F  C6 45 07 00              mov byte ptr [di + 7], 0
EFEB:0393  8E 46 00                 mov es, word ptr [bp]
EFEB:0396  26 83 3E 56 00 01        cmp word ptr es:[0x56], 1
EFEB:039C  74 09                    je 0x3a7
EFEB:039E  26 A1 82 05              mov ax, word ptr es:[0x582]
EFEB:03A2  89 45 04                 mov word ptr [di + 4], ax
EFEB:03A5  EB 65                    jmp 0x40c
EFEB:03A7  8E 46 02                 mov es, word ptr [bp + 2]
EFEB:03AA  C7 45 04 FF FF           mov word ptr [di + 4], 0xffff
EFEB:03AF  26 80 7C 08 00           cmp byte ptr es:[si + 8], 0
EFEB:03B4  74 1D                    je 0x3d3
EFEB:03B6  8E 46 00                 mov es, word ptr [bp]
EFEB:03B9  26 A1 7E 05              mov ax, word ptr es:[0x57e]
EFEB:03BD  89 45 04                 mov word ptr [di + 4], ax
EFEB:03C0  8B D8                    mov bx, ax
EFEB:03C2  05 5E 00                 add ax, 0x5e
EFEB:03C5  26 A3 7E 05              mov word ptr es:[0x57e], ax
EFEB:03C9  B8 CE 19                 mov ax, 0x19ce
EFEB:03CC  8E C0                    mov es, ax
EFEB:03CE  9B                       wait
EFEB:03CF  90                       nop
EFEB:03D0  26 DD 37                 fnsave dword ptr es:[bx]
EFEB:03D3  8E 46 00                 mov es, word ptr [bp]
EFEB:03D6  26 A1 54 00              mov ax, word ptr es:[0x54]
EFEB:03DA  8E 46 02                 mov es, word ptr [bp + 2]
EFEB:03DD  26 03 44 06              add ax, word ptr es:[si + 6]
EFEB:03E1  8E 46 00                 mov es, word ptr [bp]
EFEB:03E4  26 A3 54 00              mov word ptr es:[0x54], ax
EFEB:03E8  BA 30 11                 mov dx, 0x1130
EFEB:03EB  2D 10 00                 sub ax, 0x10
EFEB:03EE  89 55 1E                 mov word ptr [di + 0x1e], dx
EFEB:03F1  89 45 1C                 mov word ptr [di + 0x1c], ax
EFEB:03F4  FF 75 16                 push word ptr [di + 0x16]
EFEB:03F7  FF 75 18                 push word ptr [di + 0x18]
EFEB:03FA  89 55 16                 mov word ptr [di + 0x16], dx
EFEB:03FD  89 45 18                 mov word ptr [di + 0x18], ax
EFEB:0400  B9 08 00                 mov cx, 8
EFEB:0403  5E                       pop si
EFEB:0404  1F                       pop ds
EFEB:0405  8B F8                    mov di, ax
EFEB:0407  8E C2                    mov es, dx
EFEB:0409  FC                       cld
EFEB:040A  F3 A5                    rep movsw word ptr es:[di], word ptr [si]
EFEB:040C  83 C4 04                 add sp, 4
EFEB:040F  1F                       pop ds
EFEB:0410  07                       pop es
EFEB:0411  61                       popaw
EFEB:0412  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_tswitch_hook (EFEB:0413, phys 0xF02C3) -- VRTX user task-switch hook: lazy 80287 fnsave/frstor + per-task port 0x00 bank switch
; -----------------------------------------------------------------------------
vrtx_tswitch_hook:
EFEB:0413  50                       push ax
EFEB:0414  53                       push bx
EFEB:0415  51                       push cx
EFEB:0416  52                       push dx
EFEB:0417  06                       push es
EFEB:0418  83 7C 0A 01              cmp word ptr [si + 0xa], 1
EFEB:041C  75 0F                    jne 0x42d
EFEB:041E  80 7C 07 01              cmp byte ptr [si + 7], 1
EFEB:0422  75 09                    jne 0x42d
EFEB:0424  C6 44 07 00              mov byte ptr [si + 7], 0
EFEB:0428  81 74 0A 01 00           xor word ptr [si + 0xa], 1
EFEB:042D  BB CE 19                 mov bx, 0x19ce
EFEB:0430  8E C3                    mov es, bx
EFEB:0432  8A 45 09                 mov al, byte ptr [di + 9]
EFEB:0435  B4 00                    mov ah, 0
EFEB:0437  26 A3 02 00              mov word ptr es:[2], ax
EFEB:043B  81 7D 04 FF FF           cmp word ptr [di + 4], 0xffff
EFEB:0440  74 23                    je 0x465
EFEB:0442  26 8B 1E 80 05           mov bx, word ptr es:[0x580]
EFEB:0447  3B 5D 04                 cmp bx, word ptr [di + 4]
EFEB:044A  74 19                    je 0x465
EFEB:044C  8B 45 04                 mov ax, word ptr [di + 4]
EFEB:044F  26 A3 80 05              mov word ptr es:[0x580], ax
EFEB:0453  B8 CE 19                 mov ax, 0x19ce
EFEB:0456  8E C0                    mov es, ax
EFEB:0458  9B                       wait
EFEB:0459  90                       nop
EFEB:045A  26 DD 37                 fnsave dword ptr es:[bx]
EFEB:045D  8B 5D 04                 mov bx, word ptr [di + 4]
EFEB:0460  9B                       wait
EFEB:0461  9B                       wait
EFEB:0462  26 DD 27                 frstor dword ptr es:[bx]
EFEB:0465  9C                       pushf
EFEB:0466  FA                       cli
EFEB:0467  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
EFEB:0469  24 0F                    and al, 0xf
EFEB:046B  88 44 06                 mov byte ptr [si + 6], al
EFEB:046E  8A 45 06                 mov al, byte ptr [di + 6]
EFEB:0471  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
EFEB:0473  0E                       push cs
EFEB:0474  68 79 04                 push 0x479
EFEB:0477  90                       nop
EFEB:0478  CF                       iret
EFEB:0479  07                       pop es
EFEB:047A  5A                       pop dx
EFEB:047B  59                       pop cx
EFEB:047C  5B                       pop bx
EFEB:047D  58                       pop ax
EFEB:047E  9B                       wait
EFEB:047F  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_qcreate (EFEB:0480, phys 0xF0330) -- VRTX SC_QCREATE (INT 79h AX=0x29)
; -----------------------------------------------------------------------------
vrtx_qcreate:
EFEB:0480  55                       push bp
EFEB:0481  8B EC                    mov bp, sp
EFEB:0483  57                       push di
EFEB:0484  1E                       push ds
EFEB:0485  B8 CE 19                 mov ax, 0x19ce
EFEB:0488  8E D8                    mov ds, ax
EFEB:048A  8B 3E 58 00              mov di, word ptr [0x58]
EFEB:048E  57                       push di
EFEB:048F  FF 06 58 00              inc word ptr [0x58]
EFEB:0493  8B 56 06                 mov dx, word ptr [bp + 6]
EFEB:0496  B8 29 00                 mov ax, 0x29
EFEB:0499  CD 79                    int 0x79                     ; VRTX SC_QCREATE
EFEB:049B  3C 00                    cmp al, 0
EFEB:049D  74 05                    je 0x4a4
EFEB:049F  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:04A4  58                       pop ax
EFEB:04A5  1F                       pop ds
EFEB:04A6  5F                       pop di
EFEB:04A7  5D                       pop bp
EFEB:04A8  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_tpriority (EFEB:04A9, phys 0xF0359) -- VRTX SC_TINQUIRY + SC_TPRIORITY (INT 79h AX=0x05/0x04)
; -----------------------------------------------------------------------------
vrtx_tpriority:
EFEB:04A9  55                       push bp
EFEB:04AA  8B EC                    mov bp, sp
EFEB:04AC  06                       push es
EFEB:04AD  B9 00 00                 mov cx, 0
EFEB:04B0  B8 05 00                 mov ax, 5
EFEB:04B3  CD 79                    int 0x79                     ; VRTX syscall
EFEB:04B5  51                       push cx
EFEB:04B6  B9 00 00                 mov cx, 0
EFEB:04B9  8B 56 06                 mov dx, word ptr [bp + 6]
EFEB:04BC  81 E2 FF 00              and dx, 0xff
EFEB:04C0  B8 04 00                 mov ax, 4
EFEB:04C3  CD 79                    int 0x79                     ; VRTX syscall
EFEB:04C5  3C 00                    cmp al, 0
EFEB:04C7  74 05                    je 0x4ce
EFEB:04C9  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:04CE  58                       pop ax
EFEB:04CF  8A C4                    mov al, ah
EFEB:04D1  25 FF 00                 and ax, 0xff
EFEB:04D4  07                       pop es
EFEB:04D5  5D                       pop bp
EFEB:04D6  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_qaccept_or_pend (EFEB:04D7, phys 0xF0387) -- VRTX SC_QACCEPT / SC_QPEND wrapper (INT 79h AX=0x28/0x27)
; -----------------------------------------------------------------------------
vrtx_qaccept_or_pend:
EFEB:04D7  55                       push bp
EFEB:04D8  8B EC                    mov bp, sp
EFEB:04DA  57                       push di
EFEB:04DB  8B 7E 06                 mov di, word ptr [bp + 6]
EFEB:04DE  8B 46 08                 mov ax, word ptr [bp + 8]
EFEB:04E1  3D 01 00                 cmp ax, 1
EFEB:04E4  74 1D                    je 0x503
EFEB:04E6  B8 28 00                 mov ax, 0x28
EFEB:04E9  CD 79                    int 0x79                     ; VRTX SC_QACCEPT
EFEB:04EB  3C 0B                    cmp al, 0xb
EFEB:04ED  74 0C                    je 0x4fb
EFEB:04EF  3C 00                    cmp al, 0
EFEB:04F1  74 05                    je 0x4f8
EFEB:04F3  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:04F8  EB 1B                    jmp 0x515
EFEB:04FA  90                       nop
EFEB:04FB  B8 00 00                 mov ax, 0
EFEB:04FE  2B D2                    sub dx, dx
EFEB:0500  EB 16                    jmp 0x518
EFEB:0502  90                       nop
EFEB:0503  2B C9                    sub cx, cx
EFEB:0505  8B D1                    mov dx, cx
EFEB:0507  B8 27 00                 mov ax, 0x27
EFEB:050A  CD 79                    int 0x79                     ; VRTX SC_QPEND
EFEB:050C  3C 00                    cmp al, 0
EFEB:050E  74 05                    je 0x515
EFEB:0510  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0515  B8 01 00                 mov ax, 1
EFEB:0518  5F                       pop di
EFEB:0519  5D                       pop bp
EFEB:051A  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_gtime (EFEB:051B, phys 0xF03CB) -- VRTX SC_GTIME (INT 79h AX=0x0A)
; -----------------------------------------------------------------------------
vrtx_gtime:
EFEB:051B  B8 0A 00                 mov ax, 0xa
EFEB:051E  CD 79                    int 0x79                     ; VRTX SC_GTIME
EFEB:0520  8B C1                    mov ax, cx
EFEB:0522  CB                       retf

; -----------------------------------------------------------------------------
; sub_EFEB_0523 (EFEB:0523, phys 0xF03D3) -- farcall(1)
; -----------------------------------------------------------------------------
sub_EFEB_0523:
EFEB:0523  55                       push bp
EFEB:0524  8B EC                    mov bp, sp
EFEB:0526  57                       push di
EFEB:0527  8B 7E 06                 mov di, word ptr [bp + 6]
EFEB:052A  8B 46 08                 mov ax, word ptr [bp + 8]
EFEB:052D  3D 01 00                 cmp ax, 1
EFEB:0530  74 1C                    je 0x54e
EFEB:0532  B8 28 00                 mov ax, 0x28
EFEB:0535  CD 79                    int 0x79                     ; VRTX SC_QACCEPT
EFEB:0537  3C 0B                    cmp al, 0xb
EFEB:0539  74 0C                    je 0x547
EFEB:053B  3C 00                    cmp al, 0
EFEB:053D  74 05                    je 0x544
EFEB:053F  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0544  EB 1A                    jmp 0x560
EFEB:0546  90                       nop
EFEB:0547  2B C0                    sub ax, ax
EFEB:0549  2B D2                    sub dx, dx
EFEB:054B  EB 15                    jmp 0x562
EFEB:054D  90                       nop
EFEB:054E  2B C9                    sub cx, cx
EFEB:0550  8B D1                    mov dx, cx
EFEB:0552  B8 27 00                 mov ax, 0x27
EFEB:0555  CD 79                    int 0x79                     ; VRTX SC_QPEND
EFEB:0557  3C 00                    cmp al, 0
EFEB:0559  74 05                    je 0x560
EFEB:055B  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0560  8B C1                    mov ax, cx
EFEB:0562  5F                       pop di
EFEB:0563  5D                       pop bp
EFEB:0564  CB                       retf

; -----------------------------------------------------------------------------
; sub_EFEB_0565 (EFEB:0565, phys 0xF0415) -- farcall(1)
; -----------------------------------------------------------------------------
sub_EFEB_0565:
EFEB:0565  55                       push bp
EFEB:0566  8B EC                    mov bp, sp
EFEB:0568  57                       push di
EFEB:0569  8B 7E 06                 mov di, word ptr [bp + 6]
EFEB:056C  8B 46 08                 mov ax, word ptr [bp + 8]
EFEB:056F  05 13 00                 add ax, 0x13
EFEB:0572  BA 00 00                 mov dx, 0
EFEB:0575  B9 14 00                 mov cx, 0x14
EFEB:0578  F7 F1                    div cx
EFEB:057A  8B C8                    mov cx, ax
EFEB:057C  2B D2                    sub dx, dx
EFEB:057E  B8 27 00                 mov ax, 0x27
EFEB:0581  CD 79                    int 0x79                     ; VRTX SC_QPEND
EFEB:0583  3D 0A 00                 cmp ax, 0xa
EFEB:0586  74 0E                    je 0x596
EFEB:0588  3C 00                    cmp al, 0
EFEB:058A  74 05                    je 0x591
EFEB:058C  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0591  8B C1                    mov ax, cx
EFEB:0593  5F                       pop di
EFEB:0594  5D                       pop bp
EFEB:0595  CB                       retf
EFEB:0596  2B C0                    sub ax, ax
EFEB:0598  8B D0                    mov dx, ax
EFEB:059A  EB F7                    jmp 0x593
EFEB:059C  55                       push bp
EFEB:059D  8B EC                    mov bp, sp
EFEB:059F  57                       push di
EFEB:05A0  8B 7E 06                 mov di, word ptr [bp + 6]
EFEB:05A3  8B 46 08                 mov ax, word ptr [bp + 8]
EFEB:05A6  BA 00 00                 mov dx, 0
EFEB:05A9  B9 14 00                 mov cx, 0x14
EFEB:05AC  F7 F1                    div cx
EFEB:05AE  83 FA 00                 cmp dx, 0
EFEB:05B1  74 01                    je 0x5b4
EFEB:05B3  40                       inc ax
EFEB:05B4  8B C8                    mov cx, ax
EFEB:05B6  2B D2                    sub dx, dx
EFEB:05B8  B8 27 00                 mov ax, 0x27
EFEB:05BB  CD 79                    int 0x79                     ; VRTX SC_QPEND
EFEB:05BD  3D 0A 00                 cmp ax, 0xa
EFEB:05C0  74 0E                    je 0x5d0
EFEB:05C2  3C 00                    cmp al, 0
EFEB:05C4  74 05                    je 0x5cb
EFEB:05C6  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:05CB  8B C1                    mov ax, cx
EFEB:05CD  EB 05                    jmp 0x5d4
EFEB:05CF  90                       nop
EFEB:05D0  2B C0                    sub ax, ax
EFEB:05D2  8B D0                    mov dx, ax
EFEB:05D4  5F                       pop di
EFEB:05D5  5D                       pop bp
EFEB:05D6  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_get_tid (EFEB:05D7, phys 0xF0487) -- Return current running VRTX task ID ([19CE:0002])
; -----------------------------------------------------------------------------
vrtx_get_tid:
EFEB:05D7  1E                       push ds
EFEB:05D8  B8 CE 19                 mov ax, 0x19ce
EFEB:05DB  8E D8                    mov ds, ax
EFEB:05DD  A1 02 00                 mov ax, word ptr [2]
EFEB:05E0  1F                       pop ds
EFEB:05E1  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_qpost (EFEB:05E2, phys 0xF0492) -- VRTX SC_QPOST (INT 79h AX=0x26)
; -----------------------------------------------------------------------------
vrtx_qpost:
EFEB:05E2  55                       push bp
EFEB:05E3  8B EC                    mov bp, sp
EFEB:05E5  57                       push di
EFEB:05E6  8B 7E 06                 mov di, word ptr [bp + 6]
EFEB:05E9  8B 4E 08                 mov cx, word ptr [bp + 8]
EFEB:05EC  8B 56 0A                 mov dx, word ptr [bp + 0xa]
EFEB:05EF  B8 26 00                 mov ax, 0x26
EFEB:05F2  CD 79                    int 0x79                     ; VRTX SC_QPOST
EFEB:05F4  3C 0D                    cmp al, 0xd
EFEB:05F6  74 0F                    je 0x607
EFEB:05F8  3C 00                    cmp al, 0
EFEB:05FA  74 05                    je 0x601
EFEB:05FC  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0601  B8 01 00                 mov ax, 1
EFEB:0604  EB 04                    jmp 0x60a
EFEB:0606  90                       nop
EFEB:0607  B8 00 00                 mov ax, 0
EFEB:060A  5F                       pop di
EFEB:060B  5D                       pop bp
EFEB:060C  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_sleep_80ms (EFEB:060D, phys 0xF04BD) -- Sleep current task 80 ms (calls EFEB:069E(80))
; -----------------------------------------------------------------------------
vrtx_sleep_80ms:
EFEB:060D  B9 50 00                 mov cx, 0x50
EFEB:0610  51                       push cx
EFEB:0611  9A 9E 06 EB EF           lcall 0xefeb, 0x69e
EFEB:0616  59                       pop cx
EFEB:0617  CB                       retf

; -----------------------------------------------------------------------------
; switch_ram_bank (EFEB:0618, phys 0xF04C8) -- Atomically switch RAM/NVRAM bank (Port 0x00 bits[1:0])
; -----------------------------------------------------------------------------
switch_ram_bank:
EFEB:0618  55                       push bp
EFEB:0619  8B EC                    mov bp, sp
EFEB:061B  9C                       pushf
EFEB:061C  FA                       cli
EFEB:061D  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
EFEB:061F  8B D8                    mov bx, ax
EFEB:0621  81 E3 03 00              and bx, 3
EFEB:0625  24 0C                    and al, 0xc
EFEB:0627  0B 46 06                 or ax, word ptr [bp + 6]
EFEB:062A  24 0F                    and al, 0xf
EFEB:062C  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
EFEB:062E  8B C3                    mov ax, bx
EFEB:0630  0E                       push cs
EFEB:0631  68 36 06                 push 0x636
EFEB:0634  90                       nop
EFEB:0635  CF                       iret
EFEB:0636  5D                       pop bp
EFEB:0637  CB                       retf

; -----------------------------------------------------------------------------
; switch_rom_bank (EFEB:0638, phys 0xF04E8) -- Atomically switch ROM bank 0/1 (Port 0x00 bits[3:2], 250+ callers)
; -----------------------------------------------------------------------------
switch_rom_bank:
EFEB:0638  55                       push bp
EFEB:0639  8B EC                    mov bp, sp
EFEB:063B  9C                       pushf
EFEB:063C  FA                       cli
EFEB:063D  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
EFEB:063F  25 0F 00                 and ax, 0xf
EFEB:0642  8B D8                    mov bx, ax
EFEB:0644  C1 EB 02                 shr bx, 2
EFEB:0647  24 03                    and al, 3
EFEB:0649  8A 66 06                 mov ah, byte ptr [bp + 6]
EFEB:064C  C0 E4 02                 shl ah, 2
EFEB:064F  0A C4                    or al, ah
EFEB:0651  24 0F                    and al, 0xf
EFEB:0653  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
EFEB:0655  8B C3                    mov ax, bx
EFEB:0657  0E                       push cs
EFEB:0658  68 5D 06                 push 0x65d
EFEB:065B  90                       nop
EFEB:065C  CF                       iret
EFEB:065D  5D                       pop bp
EFEB:065E  CB                       retf

; -----------------------------------------------------------------------------
; mmu_pulse_strobe (EFEB:065F, phys 0xF050F) -- Pulse Port 0x00 bit 5 (0x20) hardware strobe
; -----------------------------------------------------------------------------
mmu_pulse_strobe:
EFEB:065F  E4 00                    in al, 0                     ; MMU Bank Control Port 0x00
EFEB:0661  25 0F 00                 and ax, 0xf
EFEB:0664  8B D8                    mov bx, ax
EFEB:0666  0C 20                    or al, 0x20
EFEB:0668  FA                       cli
EFEB:0669  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
EFEB:066B  8B C3                    mov ax, bx
EFEB:066D  E6 00                    out 0, al                    ; MMU Bank Control Port 0x00
EFEB:066F  FB                       sti
EFEB:0670  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_tsuspend_self (EFEB:0671, phys 0xF0521) -- VRTX SC_TSUSPEND (INT 79h AX=0x02)
; -----------------------------------------------------------------------------
vrtx_tsuspend_self:
EFEB:0671  55                       push bp
EFEB:0672  8B EC                    mov bp, sp
EFEB:0674  2B C9                    sub cx, cx
EFEB:0676  B8 02 00                 mov ax, 2
EFEB:0679  CD 79                    int 0x79                     ; VRTX syscall
EFEB:067B  3C 00                    cmp al, 0
EFEB:067D  74 05                    je 0x684
EFEB:067F  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0684  5D                       pop bp
EFEB:0685  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_tresume (EFEB:0686, phys 0xF0536) -- VRTX SC_TRESUME (INT 79h AX=0x03)
; -----------------------------------------------------------------------------
vrtx_tresume:
EFEB:0686  55                       push bp
EFEB:0687  8B EC                    mov bp, sp
EFEB:0689  8B 4E 06                 mov cx, word ptr [bp + 6]
EFEB:068C  2A ED                    sub ch, ch
EFEB:068E  B8 03 00                 mov ax, 3
EFEB:0691  CD 79                    int 0x79                     ; VRTX syscall
EFEB:0693  3C 00                    cmp al, 0
EFEB:0695  74 05                    je 0x69c
EFEB:0697  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:069C  5D                       pop bp
EFEB:069D  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_delay_ms (EFEB:069E, phys 0xF054E) -- Sleep current task via SC_PEND on per-task mailbox (ceil(ms/20) ticks)
; -----------------------------------------------------------------------------
vrtx_delay_ms:
EFEB:069E  55                       push bp
EFEB:069F  8B EC                    mov bp, sp
EFEB:06A1  1E                       push ds
EFEB:06A2  83 7E 06 00              cmp word ptr [bp + 6], 0
EFEB:06A6  74 30                    je 0x6d8
EFEB:06A8  BB CE 19                 mov bx, 0x19ce
EFEB:06AB  8E DB                    mov ds, bx
EFEB:06AD  8B 1E 02 00              mov bx, word ptr [2]
EFEB:06B1  4B                       dec bx
EFEB:06B2  6B DB 04                 imul bx, bx, 4
EFEB:06B5  81 C3 04 00              add bx, 4
EFEB:06B9  B8 CE 19                 mov ax, 0x19ce
EFEB:06BC  8E C0                    mov es, ax
EFEB:06BE  8B 46 06                 mov ax, word ptr [bp + 6]
EFEB:06C1  BA 00 00                 mov dx, 0
EFEB:06C4  B9 14 00                 mov cx, 0x14
EFEB:06C7  F7 F1                    div cx
EFEB:06C9  83 FA 00                 cmp dx, 0
EFEB:06CC  74 01                    je 0x6cf
EFEB:06CE  40                       inc ax
EFEB:06CF  8B C8                    mov cx, ax
EFEB:06D1  2B D2                    sub dx, dx
EFEB:06D3  B8 09 00                 mov ax, 9
EFEB:06D6  CD 79                    int 0x79                     ; VRTX syscall
EFEB:06D8  1F                       pop ds
EFEB:06D9  5D                       pop bp
EFEB:06DA  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_wake_task (EFEB:06DB, phys 0xF058B) -- Wake task via SC_POST to per-task mailbox
; -----------------------------------------------------------------------------
vrtx_wake_task:
EFEB:06DB  55                       push bp
EFEB:06DC  8B EC                    mov bp, sp
EFEB:06DE  8B 5E 06                 mov bx, word ptr [bp + 6]
EFEB:06E1  4B                       dec bx
EFEB:06E2  6B DB 04                 imul bx, bx, 4
EFEB:06E5  81 C3 04 00              add bx, 4
EFEB:06E9  B8 CE 19                 mov ax, 0x19ce
EFEB:06EC  8E C0                    mov es, ax
EFEB:06EE  B9 01 00                 mov cx, 1
EFEB:06F1  BA 01 00                 mov dx, 1
EFEB:06F4  B8 08 00                 mov ax, 8
EFEB:06F7  CD 79                    int 0x79                     ; VRTX syscall
EFEB:06F9  3C 00                    cmp al, 0
EFEB:06FB  74 05                    je 0x702
EFEB:06FD  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0702  5D                       pop bp
EFEB:0703  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_qsignal (EFEB:0704, phys 0xF05B4) -- Signal VRTX queue with token 0x00010001 (132+ callers)
; -----------------------------------------------------------------------------
vrtx_qsignal:
EFEB:0704  55                       push bp
EFEB:0705  8B EC                    mov bp, sp
EFEB:0707  57                       push di
EFEB:0708  8B 7E 06                 mov di, word ptr [bp + 6]
EFEB:070B  B9 01 00                 mov cx, 1
EFEB:070E  BA 01 00                 mov dx, 1
EFEB:0711  B8 26 00                 mov ax, 0x26
EFEB:0714  CD 79                    int 0x79                     ; VRTX SC_QPOST
EFEB:0716  3C 0D                    cmp al, 0xd
EFEB:0718  74 09                    je 0x723
EFEB:071A  3C 00                    cmp al, 0
EFEB:071C  74 05                    je 0x723
EFEB:071E  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0723  5F                       pop di
EFEB:0724  5D                       pop bp
EFEB:0725  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_restart_task (EFEB:0726, phys 0xF05D6) -- Atomically delete & recreate a task from EFDB:0000 table
; -----------------------------------------------------------------------------
vrtx_restart_task:
EFEB:0726  55                       push bp
EFEB:0727  8B EC                    mov bp, sp
EFEB:0729  60                       pushaw
EFEB:072A  1E                       push ds
EFEB:072B  06                       push es
EFEB:072C  8B 4E 06                 mov cx, word ptr [bp + 6]
EFEB:072F  B8 05 00                 mov ax, 5
EFEB:0732  CD 79                    int 0x79                     ; VRTX syscall
EFEB:0734  3C 00                    cmp al, 0
EFEB:0736  74 05                    je 0x73d
EFEB:0738  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:073D  B8 CE 19                 mov ax, 0x19ce
EFEB:0740  8E D8                    mov ds, ax
EFEB:0742  26 8B 47 04              mov ax, word ptr es:[bx + 4]
EFEB:0746  A3 82 05                 mov word ptr [0x582], ax
EFEB:0749  B8 20 00                 mov ax, 0x20
EFEB:074C  CD 79                    int 0x79                     ; VRTX SC_LOCK
EFEB:074E  B8 01 00                 mov ax, 1
EFEB:0751  CD 79                    int 0x79                     ; VRTX SC_LOCK
EFEB:0753  3C 00                    cmp al, 0
EFEB:0755  74 05                    je 0x75c
EFEB:0757  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:075C  B8 DB EF                 mov ax, 0xefdb
EFEB:075F  8E D8                    mov ds, ax
EFEB:0761  8B 76 06                 mov si, word ptr [bp + 6]
EFEB:0764  4E                       dec si
EFEB:0765  6B F6 0A                 imul si, si, 0xa
EFEB:0768  81 C6 00 00              add si, 0
EFEB:076C  8A 2C                    mov ch, byte ptr [si]
EFEB:076E  8A 4C 01                 mov cl, byte ptr [si + 1]
EFEB:0771  C4 5C 02                 les bx, ptr [si + 2]
EFEB:0774  B8 00 00                 mov ax, 0
EFEB:0777  CD 79                    int 0x79                     ; VRTX syscall
EFEB:0779  3C 00                    cmp al, 0
EFEB:077B  74 05                    je 0x782
EFEB:077D  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:0782  B8 21 00                 mov ax, 0x21
EFEB:0785  CD 79                    int 0x79                     ; VRTX SC_UNLOCK
EFEB:0787  07                       pop es
EFEB:0788  1F                       pop ds
EFEB:0789  61                       popaw
EFEB:078A  5D                       pop bp
EFEB:078B  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_tdelete_self (EFEB:078C, phys 0xF063C) -- VRTX SC_TDELETE self (INT 79h AX=0x01)
; -----------------------------------------------------------------------------
vrtx_tdelete_self:
EFEB:078C  2B C9                    sub cx, cx
EFEB:078E  B8 01 00                 mov ax, 1
EFEB:0791  CD 79                    int 0x79                     ; VRTX syscall
EFEB:0793  3C 00                    cmp al, 0
EFEB:0795  74 05                    je 0x79c
EFEB:0797  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:079C  9A 05 00 FF FF           lcall 0xffff, 5

; -----------------------------------------------------------------------------
; vrtx_qwait (EFEB:07A1, phys 0xF0651) -- Wait indefinitely on VRTX queue (SC_QPEND)
; -----------------------------------------------------------------------------
vrtx_qwait:
EFEB:07A1  55                       push bp
EFEB:07A2  8B EC                    mov bp, sp
EFEB:07A4  57                       push di
EFEB:07A5  8B 7E 06                 mov di, word ptr [bp + 6]
EFEB:07A8  2B C9                    sub cx, cx
EFEB:07AA  8B D1                    mov dx, cx
EFEB:07AC  B8 27 00                 mov ax, 0x27
EFEB:07AF  CD 79                    int 0x79                     ; VRTX SC_QPEND
EFEB:07B1  3C 00                    cmp al, 0
EFEB:07B3  74 05                    je 0x7ba
EFEB:07B5  9A 05 00 FF FF           lcall 0xffff, 5
EFEB:07BA  5F                       pop di
EFEB:07BB  5D                       pop bp
EFEB:07BC  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_lock (EFEB:07BD, phys 0xF066D) -- VRTX SC_LOCK (disable task preemption)
; -----------------------------------------------------------------------------
vrtx_lock:
EFEB:07BD  B8 20 00                 mov ax, 0x20
EFEB:07C0  CD 79                    int 0x79                     ; VRTX SC_LOCK
EFEB:07C2  CB                       retf

; -----------------------------------------------------------------------------
; vrtx_unlock (EFEB:07C3, phys 0xF0673) -- VRTX SC_UNLOCK (enable task preemption)
; -----------------------------------------------------------------------------
vrtx_unlock:
EFEB:07C3  B8 21 00                 mov ax, 0x21
EFEB:07C6  CD 79                    int 0x79                     ; VRTX SC_UNLOCK
EFEB:07C8  CB                       retf

; -----------------------------------------------------------------------------
; task04_idle_main (EFEB:07C9, phys 0xF0679) -- VRTX Task 4 (prio 254, Bank 1): Idle/background task
; -----------------------------------------------------------------------------
task04_idle_main:
EFEB:07C9  B8 97 18                 mov ax, 0x1897
EFEB:07CC  8E D8                    mov ds, ax
EFEB:07CE  FF 36 8C 04              push word ptr [0x48c]
EFEB:07D2  9A A1 07 EB EF           lcall 0xefeb, 0x7a1
EFEB:07D7  9A 0D 06 EB EF           lcall 0xefeb, 0x60d
EFEB:07DC  EB F9                    jmp 0x7d7
; --- Data: Alignment pad (EFEB:07DE..EFEB:07DF) ---
EFEB:07DE  FF FF                    db 0xFF,0xFF  ; ..
