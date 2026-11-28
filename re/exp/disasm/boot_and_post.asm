; =============================================================================
; Tektronix 11801 Executive Processor (EXP - Intel 80286 Real Mode)
; Reset Vector, Fatal Panic Vector, Early Boot & Pre-Stack POST, Scope-Loop,
; and 24-Entry Power-On Self-Test (POST) Sequencer.
;
; ROM Window: Common 0xE0000..0xFFFFF (U250 even / U240 odd, tags 0xFA/0xFB)
; Byte-exact disassembly verified against firmware/exp_bank0_80286.bin.
; =============================================================================

; -----------------------------------------------------------------------------
; reset_vector (FFFF:0000, phys 0xFFFF0) -- Cold reset jump to E006:0000
; -----------------------------------------------------------------------------
reset_vector:
FFFF:0000  EA 00 00 06 E0           ljmp 0xe006:0

; -----------------------------------------------------------------------------
; fatal_panic_vector (FFFF:0005, phys 0xFFFF5) -- Fatal software error jump to EFEB:0000 (called via lcall FFFF:0005)
; -----------------------------------------------------------------------------
fatal_panic_vector:
FFFF:0005  EA 00 00 EB EF           ljmp 0xefeb:0
; --- Data: Tail 0xFF padding (FFFF:000A..FFFF:000F) ---
FFFF:000A  FF FF FF FF FF FF        db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ......

; -----------------------------------------------------------------------------
; boot_entry (E006:0000, phys 0xE0060) -- Pre-stack early boot, 8279 init, RAM/byte-enable/192KiB march POST, 3x 8259A PIC init
; -----------------------------------------------------------------------------
boot_entry:
E006:0000  FA                       cli
E006:0001  B8 00 00                 mov ax, 0
E006:0004  8E D8                    mov ds, ax
E006:0006  8B F0                    mov si, ax
E006:0008  B0 01                    mov al, 1
E006:000A  BA 00 00                 mov dx, 0
E006:000D  EE                       out dx, al
E006:000E  BA 02 33                 mov dx, 0x3302
E006:0011  B0 04                    mov al, 4
E006:0013  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Command/Status
E006:0014  B8 00 01                 mov ax, 0x100
E006:0017  48                       dec ax
E006:0018  75 FD                    jne 0x17
E006:001A  B0 22                    mov al, 0x22
E006:001C  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Command/Status
E006:001D  B8 00 01                 mov ax, 0x100
E006:0020  48                       dec ax
E006:0021  75 FD                    jne 0x20
E006:0023  BA 02 33                 mov dx, 0x3302
E006:0026  B0 90                    mov al, 0x90
E006:0028  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Command/Status
E006:0029  BA 00 33                 mov dx, 0x3300
E006:002C  B0 3F                    mov al, 0x3f
E006:002E  B9 08 00                 mov cx, 8
E006:0031  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Data
E006:0032  E2 FD                    loop 0x31
E006:0034  B0 5F                    mov al, 0x5f
E006:0036  BA 02 80                 mov dx, 0x8002
E006:0039  EE                       out dx, al                   ; Diagnostic POST LED Latch
E006:003A  BB 00 80                 mov bx, 0x8000
E006:003D  B9 11 00                 mov cx, 0x11
E006:0040  89 1C                    mov word ptr [si], bx
E006:0042  8B 04                    mov ax, word ptr [si]
E006:0044  3B C3                    cmp ax, bx
E006:0046  75 07                    jne 0x4f
E006:0048  D1 EB                    shr bx, 1
E006:004A  E2 F4                    loop 0x40
E006:004C  EB 08                    jmp 0x56
E006:004E  90                       nop
E006:004F  8E D6                    mov ss, si
E006:0051  B7 1F                    mov bh, 0x1f
E006:0053  E9 EC 00                 jmp 0x142
E006:0056  BA 02 33                 mov dx, 0x3302
E006:0059  B0 90                    mov al, 0x90
E006:005B  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Command/Status
E006:005C  BA 00 33                 mov dx, 0x3300
E006:005F  B0 3E                    mov al, 0x3e
E006:0061  B9 08 00                 mov cx, 8
E006:0064  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Data
E006:0065  E2 FD                    loop 0x64
E006:0067  B0 5E                    mov al, 0x5e
E006:0069  BA 02 80                 mov dx, 0x8002
E006:006C  EE                       out dx, al                   ; Diagnostic POST LED Latch
E006:006D  46                       inc si
E006:006E  C6 04 AA                 mov byte ptr [si], 0xaa
E006:0071  8A 24                    mov ah, byte ptr [si]
E006:0073  80 FC AA                 cmp ah, 0xaa
E006:0076  75 16                    jne 0x8e
E006:0078  C6 44 01 55              mov byte ptr [si + 1], 0x55
E006:007C  8A 64 01                 mov ah, byte ptr [si + 1]
E006:007F  80 FC 55                 cmp ah, 0x55
E006:0082  75 0A                    jne 0x8e
E006:0084  C6 04 CC                 mov byte ptr [si], 0xcc
E006:0087  8A 24                    mov ah, byte ptr [si]
E006:0089  80 FC CC                 cmp ah, 0xcc
E006:008C  74 07                    je 0x95
E006:008E  8E D6                    mov ss, si
E006:0090  B7 1E                    mov bh, 0x1e
E006:0092  E9 AD 00                 jmp 0x142
E006:0095  BA 02 33                 mov dx, 0x3302
E006:0098  B0 90                    mov al, 0x90
E006:009A  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Command/Status
E006:009B  BA 00 33                 mov dx, 0x3300
E006:009E  B0 3D                    mov al, 0x3d
E006:00A0  B9 08 00                 mov cx, 8
E006:00A3  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Data
E006:00A4  E2 FD                    loop 0xa3
E006:00A6  B0 5D                    mov al, 0x5d
E006:00A8  BA 02 80                 mov dx, 0x8002
E006:00AB  EE                       out dx, al                   ; Diagnostic POST LED Latch
E006:00AC  BC 00 00                 mov sp, 0
E006:00AF  FC                       cld
E006:00B0  8E C4                    mov es, sp
E006:00B2  BF 00 00                 mov di, 0
E006:00B5  BA 00 80                 mov dx, 0x8000
E006:00B8  8B CA                    mov cx, dx
E006:00BA  B8 AA AA                 mov ax, 0xaaaa
E006:00BD  F3 AB                    rep stosw word ptr es:[di], ax
E006:00BF  8B CA                    mov cx, dx
E006:00C1  BB CC CC                 mov bx, 0xcccc
E006:00C4  BF 00 00                 mov di, 0
E006:00C7  AF                       scasw ax, word ptr es:[di]
E006:00C8  75 6F                    jne 0x139
E006:00CA  26 89 5D FE              mov word ptr es:[di - 2], bx
E006:00CE  E2 F7                    loop 0xc7
E006:00D0  8B C3                    mov ax, bx
E006:00D2  8B CA                    mov cx, dx
E006:00D4  BB 55 55                 mov bx, 0x5555
E006:00D7  BF 00 00                 mov di, 0
E006:00DA  AF                       scasw ax, word ptr es:[di]
E006:00DB  75 5C                    jne 0x139
E006:00DD  26 89 5D FE              mov word ptr es:[di - 2], bx
E006:00E1  E2 F7                    loop 0xda
E006:00E3  8B C3                    mov ax, bx
E006:00E5  8B CA                    mov cx, dx
E006:00E7  BB F4 F4                 mov bx, 0xf4f4
E006:00EA  BF 00 00                 mov di, 0
E006:00ED  AF                       scasw ax, word ptr es:[di]
E006:00EE  75 49                    jne 0x139
E006:00F0  26 89 5D FE              mov word ptr es:[di - 2], bx
E006:00F4  E2 F7                    loop 0xed
E006:00F6  81 C4 00 10              add sp, 0x1000
E006:00FA  81 FC 00 20              cmp sp, 0x2000
E006:00FE  7E AF                    jle 0xaf
E006:0100  B8 00 00                 mov ax, 0
E006:0103  8E D8                    mov ds, ax
E006:0105  8B F8                    mov di, ax
E006:0107  C7 05 00 00              mov word ptr [di], 0
E006:010B  05 00 10                 add ax, 0x1000
E006:010E  8E D8                    mov ds, ax
E006:0110  C7 05 01 00              mov word ptr [di], 1
E006:0114  05 00 10                 add ax, 0x1000
E006:0117  8E D8                    mov ds, ax
E006:0119  C7 05 02 00              mov word ptr [di], 2
E006:011D  83 3D 02                 cmp word ptr [di], 2
E006:0120  75 1C                    jne 0x13e
E006:0122  2D 00 10                 sub ax, 0x1000
E006:0125  8E D8                    mov ds, ax
E006:0127  83 3D 01                 cmp word ptr [di], 1
E006:012A  75 12                    jne 0x13e
E006:012C  2D 00 10                 sub ax, 0x1000
E006:012F  8E D8                    mov ds, ax
E006:0131  83 3D 00                 cmp word ptr [di], 0
E006:0134  75 08                    jne 0x13e
E006:0136  E9 88 00                 jmp 0x1c1
E006:0139  83 EF 02                 sub di, 2
E006:013C  8E DC                    mov ds, sp
E006:013E  8E D7                    mov ss, di
E006:0140  B7 1D                    mov bh, 0x1d
E006:0142  B3 01                    mov bl, 1
E006:0144  BA 00 38                 mov dx, 0x3800
E006:0147  B8 00 01                 mov ax, 0x100
E006:014A  EF                       out dx, ax                   ; 16-bit Audible Beeper / Tone Generator
E006:014B  B9 02 00                 mov cx, 2
E006:014E  BD 00 7D                 mov bp, 0x7d00
E006:0151  4D                       dec bp
E006:0152  75 FD                    jne 0x151
E006:0154  E2 F8                    loop 0x14e
E006:0156  B8 3F 01                 mov ax, 0x13f
E006:0159  EF                       out dx, ax                   ; 16-bit Audible Beeper / Tone Generator
E006:015A  B9 02 00                 mov cx, 2
E006:015D  BD 00 7D                 mov bp, 0x7d00
E006:0160  4D                       dec bp
E006:0161  75 FD                    jne 0x160
E006:0163  E2 F8                    loop 0x15d
E006:0165  FE CB                    dec bl
E006:0167  75 DE                    jne 0x147
E006:0169  B8 00 00                 mov ax, 0
E006:016C  EF                       out dx, ax                   ; 16-bit Audible Beeper / Tone Generator
E006:016D  BA 02 33                 mov dx, 0x3302
E006:0170  B0 90                    mov al, 0x90
E006:0172  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Command/Status
E006:0173  BA 00 33                 mov dx, 0x3300
E006:0176  8A C7                    mov al, bh
E006:0178  04 40                    add al, 0x40
E006:017A  B9 08 00                 mov cx, 8
E006:017D  EE                       out dx, al                   ; Intel 8279 Keyboard/Display Controller Data
E006:017E  E2 FD                    loop 0x17d
E006:0180  8A C7                    mov al, bh
E006:0182  04 80                    add al, 0x80
E006:0184  BA 02 80                 mov dx, 0x8002
E006:0187  EE                       out dx, al                   ; Diagnostic POST LED Latch
E006:0188  8C D6                    mov si, ss
E006:018A  BA 02 80                 mov dx, 0x8002
E006:018D  80 FF 1E                 cmp bh, 0x1e
E006:0190  74 16                    je 0x1a8
E006:0192  0C 20                    or al, 0x20
E006:0194  EE                       out dx, al                   ; Diagnostic POST LED Latch
E006:0195  BB 00 80                 mov bx, 0x8000
E006:0198  B9 11 00                 mov cx, 0x11
E006:019B  89 1C                    mov word ptr [si], bx
E006:019D  8B 3C                    mov di, word ptr [si]
E006:019F  D1 EB                    shr bx, 1
E006:01A1  E2 F8                    loop 0x19b
E006:01A3  24 DF                    and al, 0xdf
E006:01A5  EE                       out dx, al                   ; Diagnostic POST LED Latch
E006:01A6  EB EA                    jmp 0x192
E006:01A8  0C 20                    or al, 0x20
E006:01AA  EE                       out dx, al
E006:01AB  C6 04 AA                 mov byte ptr [si], 0xaa
E006:01AE  8A 24                    mov ah, byte ptr [si]
E006:01B0  C6 44 01 55              mov byte ptr [si + 1], 0x55
E006:01B4  8A 64 01                 mov ah, byte ptr [si + 1]
E006:01B7  C6 04 CC                 mov byte ptr [si], 0xcc
E006:01BA  8A 24                    mov ah, byte ptr [si]
E006:01BC  24 DF                    and al, 0xdf
E006:01BE  EE                       out dx, al
E006:01BF  EB E7                    jmp 0x1a8
E006:01C1  B8 F4 F4                 mov ax, 0xf4f4
E006:01C4  B9 00 60                 mov cx, 0x6000
E006:01C7  BC 00 30                 mov sp, 0x3000
E006:01CA  8E C4                    mov es, sp
E006:01CC  BF 00 00                 mov di, 0
E006:01CF  F3 AB                    rep stosw word ptr es:[di], ax
E006:01D1  B0 19                    mov al, 0x19
E006:01D3  BA 00 09                 mov dx, 0x900
E006:01D6  EE                       out dx, al                   ; 8259A Master PIC Command
E006:01D7  B0 20                    mov al, 0x20
E006:01D9  BA 02 09                 mov dx, 0x902
E006:01DC  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
E006:01DD  B0 0A                    mov al, 0xa
E006:01DF  BA 02 09                 mov dx, 0x902
E006:01E2  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
E006:01E3  B0 1D                    mov al, 0x1d
E006:01E5  BA 02 09                 mov dx, 0x902
E006:01E8  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
E006:01E9  B0 48                    mov al, 0x48
E006:01EB  BA 00 09                 mov dx, 0x900
E006:01EE  EE                       out dx, al                   ; 8259A Master PIC Command
E006:01EF  B0 FF                    mov al, 0xff
E006:01F1  BA 02 09                 mov dx, 0x902
E006:01F4  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
E006:01F5  B0 19                    mov al, 0x19
E006:01F7  BA 00 02                 mov dx, 0x200
E006:01FA  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
E006:01FB  B0 28                    mov al, 0x28
E006:01FD  BA 02 02                 mov dx, 0x202
E006:0200  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
E006:0201  B0 01                    mov al, 1
E006:0203  BA 02 02                 mov dx, 0x202
E006:0206  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
E006:0207  B0 09                    mov al, 9
E006:0209  BA 02 02                 mov dx, 0x202
E006:020C  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
E006:020D  B0 48                    mov al, 0x48
E006:020F  BA 00 02                 mov dx, 0x200
E006:0212  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
E006:0213  B0 FF                    mov al, 0xff
E006:0215  BA 02 02                 mov dx, 0x202
E006:0218  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
E006:0219  B0 19                    mov al, 0x19
E006:021B  BA 00 04                 mov dx, 0x400
E006:021E  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
E006:021F  B0 38                    mov al, 0x38
E006:0221  BA 02 04                 mov dx, 0x402
E006:0224  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
E006:0225  B0 03                    mov al, 3
E006:0227  BA 02 04                 mov dx, 0x402
E006:022A  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
E006:022B  B0 09                    mov al, 9
E006:022D  BA 02 04                 mov dx, 0x402
E006:0230  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
E006:0231  B0 48                    mov al, 0x48
E006:0233  BA 00 04                 mov dx, 0x400
E006:0236  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
E006:0237  B0 FF                    mov al, 0xff
E006:0239  BA 02 04                 mov dx, 0x402
E006:023C  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
E006:023D  BA 00 02                 mov dx, 0x200
E006:0240  B0 60                    mov al, 0x60
E006:0242  B9 08 00                 mov cx, 8
E006:0245  EE                       out dx, al                   ; 8259A Slave PIC #1 Command
E006:0246  FE C0                    inc al
E006:0248  E2 FB                    loop 0x245
E006:024A  BA 00 04                 mov dx, 0x400
E006:024D  B0 60                    mov al, 0x60
E006:024F  B9 08 00                 mov cx, 8
E006:0252  EE                       out dx, al                   ; 8259A Slave PIC #2 Command
E006:0253  FE C0                    inc al
E006:0255  E2 FB                    loop 0x252
E006:0257  BA 00 09                 mov dx, 0x900
E006:025A  B0 60                    mov al, 0x60
E006:025C  B9 08 00                 mov cx, 8
E006:025F  EE                       out dx, al                   ; 8259A Master PIC Command
E006:0260  FE C0                    inc al
E006:0262  E2 FB                    loop 0x25f
E006:0264  B8 30 00                 mov ax, 0x30
E006:0267  8E D0                    mov ss, ax
E006:0269  BC 00 00                 mov sp, 0
E006:026C  81 C4 00 04              add sp, 0x400
E006:0270  8B EC                    mov bp, sp
E006:0272  FB                       sti
E006:0273  9A 00 00 35 E0           lcall 0xe035, 0
; --- Data: Segment alignment padding (E006:0278..E006:027F) ---
E006:0278  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........

; -----------------------------------------------------------------------------
; post_fail_scope_loop (E02E:0000, phys 0xE02E0) -- Fatal POST failure LED latch, beep, and oscilloscope trigger loop
; -----------------------------------------------------------------------------
post_fail_scope_loop:
E02E:0000  56                       push si
E02E:0001  57                       push di
E02E:0002  55                       push bp
E02E:0003  8B EC                    mov bp, sp
E02E:0005  83 EC 12                 sub sp, 0x12
E02E:0008  FF 76 0A                 push word ptr [bp + 0xa]
E02E:000B  B8 01 00                 mov ax, 1
E02E:000E  50                       push ax
E02E:000F  9A 00 00 71 E0           lcall 0xe071, 0
E02E:0014  83 C4 04                 add sp, 4
E02E:0017  B8 01 00                 mov ax, 1
E02E:001A  50                       push ax
E02E:001B  9A 00 00 65 E0           lcall 0xe065, 0
E02E:0020  83 C4 02                 add sp, 2
E02E:0023  8B 46 0A                 mov ax, word ptr [bp + 0xa]
E02E:0026  0D A0 00                 or ax, 0xa0
E02E:0029  89 46 FE                 mov word ptr [bp - 2], ax
E02E:002C  25 DF 00                 and ax, 0xdf
E02E:002F  89 46 FC                 mov word ptr [bp - 4], ax
E02E:0032  FF 76 FE                 push word ptr [bp - 2]
E02E:0035  B8 02 80                 mov ax, 0x8002
E02E:0038  50                       push ax
E02E:0039  9A 00 00 7F E0           lcall 0xe07f, 0
E02E:003E  83 C4 04                 add sp, 4
E02E:0041  16                       push ss
E02E:0042  8D 46 EE                 lea ax, [bp - 0x12]
E02E:0045  50                       push ax
E02E:0046  FF 5E 0C                 lcall [bp + 0xc]
E02E:0049  83 C4 04                 add sp, 4
E02E:004C  FF 76 FC                 push word ptr [bp - 4]
E02E:004F  B8 02 80                 mov ax, 0x8002
E02E:0052  50                       push ax
E02E:0053  9A 00 00 7F E0           lcall 0xe07f, 0
E02E:0058  83 C4 04                 add sp, 4
E02E:005B  EB D5                    jmp 0x32
E02E:005D  8B E5                    mov sp, bp
E02E:005F  5D                       pop bp
E02E:0060  5F                       pop di
E02E:0061  5E                       pop si
E02E:0062  CB                       retf
; --- Data: Segment alignment padding (E02E:0063..E02E:006F) ---
E02E:0063  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
E02E:006B  FF FF FF FF FF           db 0xFF,0xFF,0xFF,0xFF,0xFF  ; .....

; -----------------------------------------------------------------------------
; post_main (E035:0000, phys 0xE0350) -- 24-entry POST sequencer (reads jumper 0x3900, runs E035:0112 table, calls EFEB:0280)
; -----------------------------------------------------------------------------
post_main:
E035:0000  56                       push si
E035:0001  57                       push di
E035:0002  55                       push bp
E035:0003  8B EC                    mov bp, sp
E035:0005  83 EC 14                 sub sp, 0x14
E035:0008  16                       push ss
E035:0009  8D 46 FE                 lea ax, [bp - 2]
E035:000C  50                       push ax
E035:000D  B8 00 39                 mov ax, 0x3900
E035:0010  50                       push ax
E035:0011  9A 00 00 80 E0           lcall 0xe080, 0
E035:0016  83 C4 06                 add sp, 6
E035:0019  81 66 FE 03 00           and word ptr [bp - 2], 3
E035:001E  C7 46 FC 1C 00           mov word ptr [bp - 4], 0x1c
E035:0023  FF 76 FC                 push word ptr [bp - 4]
E035:0026  2B C0                    sub ax, ax
E035:0028  50                       push ax
E035:0029  9A 00 00 71 E0           lcall 0xe071, 0
E035:002E  83 C4 04                 add sp, 4
E035:0031  83 7E FE 00              cmp word ptr [bp - 2], 0
E035:0035  74 63                    je 0x9a
E035:0037  C7 46 FA 00 00           mov word ptr [bp - 6], 0
E035:003C  83 7E FA 18              cmp word ptr [bp - 6], 0x18
E035:0040  73 58                    jae 0x9a
E035:0042  16                       push ss
E035:0043  8D 46 EC                 lea ax, [bp - 0x14]
E035:0046  50                       push ax
E035:0047  8B 5E FA                 mov bx, word ptr [bp - 6]
E035:004A  D1 E3                    shl bx, 1
E035:004C  D1 E3                    shl bx, 1
E035:004E  2E FF 9F 12 01           lcall cs:[bx + 0x112]
E035:0053  83 C4 04                 add sp, 4
E035:0056  80 7E EC 30              cmp byte ptr [bp - 0x14], 0x30
E035:005A  74 28                    je 0x84
E035:005C  80 7E EC 3F              cmp byte ptr [bp - 0x14], 0x3f
E035:0060  74 22                    je 0x84
E035:0062  83 7E FE 02              cmp word ptr [bp - 2], 2
E035:0066  74 1C                    je 0x84
E035:0068  8B 7E FA                 mov di, word ptr [bp - 6]
E035:006B  D1 E7                    shl di, 1
E035:006D  D1 E7                    shl di, 1
E035:006F  2E FF B5 14 01           push word ptr cs:[di + 0x114]
E035:0074  2E FF B5 12 01           push word ptr cs:[di + 0x112]
E035:0079  FF 76 FC                 push word ptr [bp - 4]
E035:007C  9A 00 00 2E E0           lcall 0xe02e, 0
E035:0081  83 C4 06                 add sp, 6
E035:0084  FF 4E FC                 dec word ptr [bp - 4]
E035:0087  FF 76 FC                 push word ptr [bp - 4]
E035:008A  2B C0                    sub ax, ax
E035:008C  50                       push ax
E035:008D  9A 00 00 71 E0           lcall 0xe071, 0
E035:0092  83 C4 04                 add sp, 4
E035:0095  FF 46 FA                 inc word ptr [bp - 6]
E035:0098  EB A2                    jmp 0x3c
E035:009A  83 7E FE 01              cmp word ptr [bp - 2], 1
E035:009E  75 15                    jne 0xb5
E035:00A0  2E FF 36 00 01           push word ptr cs:[0x100]
E035:00A5  2E FF 36 FE 00           push word ptr cs:[0xfe]
E035:00AA  FF 76 FC                 push word ptr [bp - 4]
E035:00AD  9A 00 00 2E E0           lcall 0xe02e, 0
E035:00B2  83 C4 06                 add sp, 6
E035:00B5  9A 99 00 58 85           lcall 0x8558, 0x99
E035:00BA  16                       push ss
E035:00BB  8D 46 EC                 lea ax, [bp - 0x14]
E035:00BE  50                       push ax
E035:00BF  9A 00 00 BB 85           lcall 0x85bb, 0
E035:00C4  83 C4 04                 add sp, 4
E035:00C7  81 7E F5 CF 07           cmp word ptr [bp - 0xb], 0x7cf
E035:00CC  75 05                    jne 0xd3
E035:00CE  9A 28 04 8A 83           lcall 0x838a, 0x428
E035:00D3  2E C5 3E 02 01           lds di, ptr cs:[0x102]
E035:00D8  C6 05 30                 mov byte ptr [di], 0x30
E035:00DB  2E C5 3E 06 01           lds di, ptr cs:[0x106]
E035:00E0  C6 05 30                 mov byte ptr [di], 0x30
E035:00E3  2E C5 3E 0A 01           lds di, ptr cs:[0x10a]
E035:00E8  FF 05                    inc word ptr [di]
E035:00EA  2E C5 3E 0E 01           lds di, ptr cs:[0x10e]
E035:00EF  C7 05 01 00              mov word ptr [di], 1
E035:00F3  9A 80 02 EB EF           lcall 0xefeb, 0x280
E035:00F8  8B E5                    mov sp, bp
E035:00FA  5D                       pop bp
E035:00FB  5F                       pop di
E035:00FC  5E                       pop si
E035:00FD  CB                       retf
; --- Data: POST 24-entry table (E035:0112..0171) & consts (E035:00FE..E035:017F) ---
E035:00FE  00 08 C9 88 02 00 97 18  db 0x00,0x08,0xC9,0x88,0x02,0x00,0x97,0x18  ; ........
E035:0106  00 00 97 18 28 00 00 3C  db 0x00,0x00,0x97,0x18,0x28,0x00,0x00,0x3C  ; ....(..<
E035:010E  04 00 97 18 35 01 8E E1  db 0x04,0x00,0x97,0x18,0x35,0x01,0x8E,0xE1  ; ....5...
E035:0116  47 00 6B E1 43 00 7D E1  db 0x47,0x00,0x6B,0xE1,0x43,0x00,0x7D,0xE1  ; G.k.C.}.
E035:011E  00 00 6B E1 00 00 7D E1  db 0x00,0x00,0x6B,0xE1,0x00,0x00,0x7D,0xE1  ; ..k...}.
E035:0126  8E 00 6B E1 86 00 7D E1  db 0x8E,0x00,0x6B,0xE1,0x86,0x00,0x7D,0xE1  ; ..k...}.
E035:012E  D3 00 6B E1 C7 00 7D E1  db 0xD3,0x00,0x6B,0xE1,0xC7,0x00,0x7D,0xE1  ; ..k...}.
E035:0136  73 04 05 84 84 05 05 84  db 0x73,0x04,0x05,0x84,0x84,0x05,0x05,0x84  ; s.......
E035:013E  B8 06 05 84 00 00 DC 84  db 0xB8,0x06,0x05,0x84,0x00,0x00,0xDC,0x84  ; ........
E035:0146  9C 02 F4 84 39 05 58 85  db 0x9C,0x02,0xF4,0x84,0x39,0x05,0x58,0x85  ; ....9.X.
E035:014E  B9 00 DF 87 9D 00 FA 87  db 0xB9,0x00,0xDF,0x87,0x9D,0x00,0xFA,0x87  ; ........
E035:0156  00 00 43 88 DD 00 87 88  db 0x00,0x00,0x43,0x88,0xDD,0x00,0x87,0x88  ; ..C.....
E035:015E  E2 03 C9 88 CE 00 63 89  db 0xE2,0x03,0xC9,0x88,0xCE,0x00,0x63,0x89  ; ......c.
E035:0166  CA 01 63 89 FF 02 63 89  db 0xCA,0x01,0x63,0x89,0xFF,0x02,0x63,0x89  ; ..c...c.
E035:016E  32 01 F4 84 FF FF FF FF  db 0x32,0x01,0xF4,0x84,0xFF,0xFF,0xFF,0xFF  ; 2.......
E035:0176  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
E035:017E  FF FF                    db 0xFF,0xFF  ; ..
