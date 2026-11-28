; =============================================================================
; Tektronix 11801 Executive Processor (EXP - Intel 80286 Real Mode)
; Fletcher-16 Interleaved ROM Checksum (E201:0004), Low-Level Port I/O Wrappers
; (E07C..E080), PIC Mask Helpers (F7CB..F7DA), and Block Memory/IRQ Primitives (F7DE).
;
; Byte-exact disassembly verified against firmware/exp_bank0_80286.bin.
; =============================================================================

; -----------------------------------------------------------------------------
; io_in16_ptr (E07C:0000, phys 0xE07C0) -- 16-bit port input to far pointer
; -----------------------------------------------------------------------------
io_in16_ptr:
E07C:0000  55                       push bp
E07C:0001  8B EC                    mov bp, sp
E07C:0003  C5 7E 08                 lds di, ptr [bp + 8]
E07C:0006  8B 56 06                 mov dx, word ptr [bp + 6]
E07C:0009  ED                       in ax, dx
E07C:000A  89 05                    mov word ptr [di], ax
E07C:000C  8B E5                    mov sp, bp
E07C:000E  5D                       pop bp
E07C:000F  CB                       retf

; -----------------------------------------------------------------------------
; io_out16 (E07D:0000, phys 0xE07D0) -- 16-bit port output
; -----------------------------------------------------------------------------
io_out16:
E07D:0000  55                       push bp
E07D:0001  8B EC                    mov bp, sp
E07D:0003  8B 46 08                 mov ax, word ptr [bp + 8]
E07D:0006  8B 56 06                 mov dx, word ptr [bp + 6]
E07D:0009  EF                       out dx, ax
E07D:000A  8B E5                    mov sp, bp
E07D:000C  5D                       pop bp
E07D:000D  CB                       retf
; --- Data: Alignment pad (E07D:000E..E07D:000F) ---
E07D:000E  FF FF                    db 0xFF,0xFF  ; ..

; -----------------------------------------------------------------------------
; io_in8_ptr (E07E:0000, phys 0xE07E0) -- 8-bit port input to far pointer
; -----------------------------------------------------------------------------
io_in8_ptr:
E07E:0000  55                       push bp
E07E:0001  8B EC                    mov bp, sp
E07E:0003  C5 7E 08                 lds di, ptr [bp + 8]
E07E:0006  8B 56 06                 mov dx, word ptr [bp + 6]
E07E:0009  EC                       in al, dx
E07E:000A  88 05                    mov byte ptr [di], al
E07E:000C  8B E5                    mov sp, bp
E07E:000E  5D                       pop bp
E07E:000F  CB                       retf

; -----------------------------------------------------------------------------
; io_out8 (E07F:0000, phys 0xE07F0) -- 8-bit port output
; -----------------------------------------------------------------------------
io_out8:
E07F:0000  55                       push bp
E07F:0001  8B EC                    mov bp, sp
E07F:0003  8A 46 08                 mov al, byte ptr [bp + 8]
E07F:0006  8B 56 06                 mov dx, word ptr [bp + 6]
E07F:0009  EE                       out dx, al
E07F:000A  8B E5                    mov sp, bp
E07F:000C  5D                       pop bp
E07F:000D  CB                       retf
; --- Data: Alignment pad (E07F:000E..E07F:000F) ---
E07F:000E  FF FF                    db 0xFF,0xFF  ; ..

; -----------------------------------------------------------------------------
; io_in8_u16ptr (E080:0000, phys 0xE0800) -- 8-bit port input zero-extended to uint16 far pointer
; -----------------------------------------------------------------------------
io_in8_u16ptr:
E080:0000  55                       push bp
E080:0001  8B EC                    mov bp, sp
E080:0003  C5 7E 08                 lds di, ptr [bp + 8]
E080:0006  8B 56 06                 mov dx, word ptr [bp + 6]
E080:0009  EC                       in al, dx
E080:000A  B4 00                    mov ah, 0
E080:000C  89 05                    mov word ptr [di], ax
E080:000E  8B E5                    mov sp, bp
E080:0010  5D                       pop bp
E080:0011  CB                       retf
E080:0012  FF                       db 0xFF
; --- Data: Alignment pad (E080:0013..E080:001F) ---
E080:0013  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
E080:001B  FF FF FF FF FF           db 0xFF,0xFF,0xFF,0xFF,0xFF  ; .....
; --- Data: Header pad (E201:0000..E201:0003) ---
E201:0000  00 00 22 82              db 0x00,0x00,0x22,0x82  ; ..".

; -----------------------------------------------------------------------------
; fletcher16_rom_chip (E201:0004, phys 0xE2014) -- Fletcher-16 mod-255 checksum over 64 KiB interleaved EPROM
; -----------------------------------------------------------------------------
fletcher16_rom_chip:
E201:0004  56                       push si
E201:0005  57                       push di
E201:0006  55                       push bp
E201:0007  8B EC                    mov bp, sp
E201:0009  1E                       push ds
E201:000A  51                       push cx
E201:000B  53                       push bx
E201:000C  B9 00 80                 mov cx, 0x8000
E201:000F  83 E9 02                 sub cx, 2
E201:0012  B8 00 00                 mov ax, 0
E201:0015  8B D8                    mov bx, ax
E201:0017  FC                       cld
E201:0018  C5 76 0A                 lds si, ptr [bp + 0xa]
E201:001B  83 C6 04                 add si, 4
E201:001E  AC                       lodsb al, byte ptr [si]
E201:001F  02 D8                    add bl, al
E201:0021  12 DC                    adc bl, ah
E201:0023  02 FB                    add bh, bl
E201:0025  12 FC                    adc bh, ah
E201:0027  46                       inc si
E201:0028  E2 F4                    loop 0x1e
E201:002A  8C D9                    mov cx, ds
E201:002C  81 C1 00 10              add cx, 0x1000
E201:0030  8E D9                    mov ds, cx
E201:0032  B9 00 80                 mov cx, 0x8000
E201:0035  AC                       lodsb al, byte ptr [si]
E201:0036  02 D8                    add bl, al
E201:0038  12 DC                    adc bl, ah
E201:003A  02 FB                    add bh, bl
E201:003C  12 FC                    adc bh, ah
E201:003E  46                       inc si
E201:003F  E2 F4                    loop 0x35
E201:0041  8B C3                    mov ax, bx
E201:0043  5B                       pop bx
E201:0044  59                       pop cx
E201:0045  1F                       pop ds
E201:0046  8B E5                    mov sp, bp
E201:0048  5D                       pop bp
E201:0049  5F                       pop di
E201:004A  5E                       pop si
E201:004B  CB                       retf
; --- Data: Alignment pad (E201:004C..E201:004F) ---
E201:004C  FF FF FF FF              db 0xFF,0xFF,0xFF,0xFF  ; ....

; -----------------------------------------------------------------------------
; sub_F7CB_0000 (F7CB:0000, phys 0xF7CB0) -- farcall(12)
; -----------------------------------------------------------------------------
sub_F7CB_0000:
F7CB:0000  8B DC                    mov bx, sp
F7CB:0002  9B                       wait
F7CB:0003  36 DF 6F 04              fild qword ptr ss:[bx + 4]
F7CB:0007  9B                       wait
F7CB:0008  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7CB_0009 (F7CB:0009, phys 0xF7CB9) -- farcall(15)
; -----------------------------------------------------------------------------
sub_F7CB_0009:
F7CB:0009  8B DC                    mov bx, sp
F7CB:000B  9B                       wait
F7CB:000C  36 DD 47 08              fld qword ptr ss:[bx + 8]
F7CB:0010  36 C5 5F 04              lds bx, ptr ss:[bx + 4]
F7CB:0014  9B                       wait
F7CB:0015  DF 3F                    fistp qword ptr [bx]
F7CB:0017  9B                       wait
F7CB:0018  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7CB_0019 (F7CB:0019, phys 0xF7CC9) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F7CB_0019:
F7CB:0019  8B DC                    mov bx, sp
F7CB:001B  9B                       wait
F7CB:001C  36 DD 47 04              fld qword ptr ss:[bx + 4]
F7CB:0020  9B                       wait
F7CB:0021  36 DB 5F 04              fistp dword ptr ss:[bx + 4]
F7CB:0025  9B                       wait
F7CB:0026  36 8B 47 04              mov ax, word ptr ss:[bx + 4]
F7CB:002A  36 8B 57 06              mov dx, word ptr ss:[bx + 6]
F7CB:002E  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7CB_002F (F7CB:002F, phys 0xF7CDF) -- farcall(13)
; -----------------------------------------------------------------------------
sub_F7CB_002F:
F7CB:002F  8B DC                    mov bx, sp
F7CB:0031  9B                       wait
F7CB:0032  36 DD 47 04              fld qword ptr ss:[bx + 4]
F7CB:0036  9B                       wait
F7CB:0037  36 DF 5F 04              fistp word ptr ss:[bx + 4]
F7CB:003B  9B                       wait
F7CB:003C  36 8B 47 04              mov ax, word ptr ss:[bx + 4]
F7CB:0040  CB                       retf
; --- Data: Alignment pad (F7CB:0041..F7CB:004F) ---
F7CB:0041  FF FF FF FF FF FF FF FF  db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; ........
F7CB:0049  FF FF FF FF FF FF FF     db 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF  ; .......

; -----------------------------------------------------------------------------
; sub_F7D0_0000 (F7D0:0000, phys 0xF7D00) -- farcall(11)
; -----------------------------------------------------------------------------
sub_F7D0_0000:
F7D0:0000  55                       push bp
F7D0:0001  8B EC                    mov bp, sp
F7D0:0003  53                       push bx
F7D0:0004  9C                       pushf
F7D0:0005  5B                       pop bx
F7D0:0006  FA                       cli
F7D0:0007  2B C0                    sub ax, ax
F7D0:0009  BA 02 04                 mov dx, 0x402
F7D0:000C  EC                       in al, dx                    ; 8259A Slave PIC #2 Data / IMR
F7D0:000D  50                       push ax
F7D0:000E  0A 46 08                 or al, byte ptr [bp + 8]
F7D0:0011  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
F7D0:0012  BA 02 02                 mov dx, 0x202
F7D0:0015  EC                       in al, dx                    ; 8259A Slave PIC #1 Data / IMR
F7D0:0016  8A E0                    mov ah, al
F7D0:0018  0A 46 07                 or al, byte ptr [bp + 7]
F7D0:001B  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
F7D0:001C  BA 02 09                 mov dx, 0x902
F7D0:001F  EC                       in al, dx                    ; 8259A Master PIC Data / IMR
F7D0:0020  50                       push ax
F7D0:0021  0A 46 06                 or al, byte ptr [bp + 6]
F7D0:0024  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
F7D0:0025  58                       pop ax
F7D0:0026  5A                       pop dx
F7D0:0027  53                       push bx
F7D0:0028  0E                       push cs
F7D0:0029  6A 2E                    push 0x2e
F7D0:002B  90                       nop
F7D0:002C  90                       nop
F7D0:002D  CF                       iret
F7D0:002E  5B                       pop bx
F7D0:002F  5D                       pop bp
F7D0:0030  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7D0_0031 (F7D0:0031, phys 0xF7D31) -- farcall(12)
; -----------------------------------------------------------------------------
sub_F7D0_0031:
F7D0:0031  55                       push bp
F7D0:0032  8B EC                    mov bp, sp
F7D0:0034  53                       push bx
F7D0:0035  9C                       pushf
F7D0:0036  5B                       pop bx
F7D0:0037  FA                       cli
F7D0:0038  2B C0                    sub ax, ax
F7D0:003A  BA 02 04                 mov dx, 0x402
F7D0:003D  EC                       in al, dx                    ; 8259A Slave PIC #2 Data / IMR
F7D0:003E  50                       push ax
F7D0:003F  F6 56 08                 not byte ptr [bp + 8]
F7D0:0042  22 46 08                 and al, byte ptr [bp + 8]
F7D0:0045  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
F7D0:0046  BA 02 02                 mov dx, 0x202
F7D0:0049  EC                       in al, dx                    ; 8259A Slave PIC #1 Data / IMR
F7D0:004A  8A E0                    mov ah, al
F7D0:004C  F6 56 07                 not byte ptr [bp + 7]
F7D0:004F  22 46 07                 and al, byte ptr [bp + 7]
F7D0:0052  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
F7D0:0053  BA 02 09                 mov dx, 0x902
F7D0:0056  EC                       in al, dx                    ; 8259A Master PIC Data / IMR
F7D0:0057  50                       push ax
F7D0:0058  F6 56 06                 not byte ptr [bp + 6]
F7D0:005B  22 46 06                 and al, byte ptr [bp + 6]
F7D0:005E  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
F7D0:005F  58                       pop ax
F7D0:0060  5A                       pop dx
F7D0:0061  53                       push bx
F7D0:0062  0E                       push cs
F7D0:0063  6A 68                    push 0x68
F7D0:0065  90                       nop
F7D0:0066  90                       nop
F7D0:0067  CF                       iret
F7D0:0068  5B                       pop bx
F7D0:0069  5D                       pop bp
F7D0:006A  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7D0_006B (F7D0:006B, phys 0xF7D6B) -- farcall(1)
; -----------------------------------------------------------------------------
sub_F7D0_006B:
F7D0:006B  55                       push bp
F7D0:006C  8B EC                    mov bp, sp
F7D0:006E  53                       push bx
F7D0:006F  9C                       pushf
F7D0:0070  5B                       pop bx
F7D0:0071  FA                       cli
F7D0:0072  2B C0                    sub ax, ax
F7D0:0074  BA 02 04                 mov dx, 0x402
F7D0:0077  EC                       in al, dx                    ; 8259A Slave PIC #2 Data / IMR
F7D0:0078  50                       push ax
F7D0:0079  8A 46 08                 mov al, byte ptr [bp + 8]
F7D0:007C  EE                       out dx, al                   ; 8259A Slave PIC #2 Data / IMR
F7D0:007D  BA 02 02                 mov dx, 0x202
F7D0:0080  EC                       in al, dx                    ; 8259A Slave PIC #1 Data / IMR
F7D0:0081  8A E0                    mov ah, al
F7D0:0083  8A 46 07                 mov al, byte ptr [bp + 7]
F7D0:0086  EE                       out dx, al                   ; 8259A Slave PIC #1 Data / IMR
F7D0:0087  BA 02 09                 mov dx, 0x902
F7D0:008A  EC                       in al, dx                    ; 8259A Master PIC Data / IMR
F7D0:008B  50                       push ax
F7D0:008C  8A 46 06                 mov al, byte ptr [bp + 6]
F7D0:008F  EE                       out dx, al                   ; 8259A Master PIC Data / IMR
F7D0:0090  58                       pop ax
F7D0:0091  5A                       pop dx
F7D0:0092  53                       push bx
; --- Data: Alignment pad (F7D0:0093..F7D0:009F) ---
F7D0:0093  0E 68 99 00 90 CF 5B 5D  db 0x0E,0x68,0x99,0x00,0x90,0xCF,0x5B,0x5D  ; .h....[]
F7D0:009B  CB FF FF FF FF           db 0xCB,0xFF,0xFF,0xFF,0xFF  ; .....

; -----------------------------------------------------------------------------
; sub_F7DA_0000 (F7DA:0000, phys 0xF7DA0) -- farcall(3)
; -----------------------------------------------------------------------------
sub_F7DA_0000:
F7DA:0000  55                       push bp
F7DA:0001  8B EC                    mov bp, sp
F7DA:0003  8B 56 08                 mov dx, word ptr [bp + 8]
F7DA:0006  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7DA:0009  D1 E0                    shl ax, 1
F7DA:000B  78 0E                    js 0x1b
F7DA:000D  03 46 06                 add ax, word ptr [bp + 6]
F7DA:0010  73 14                    jae 0x26
F7DA:0012  78 12                    js 0x26
F7DA:0014  81 C2 00 10              add dx, 0x1000
F7DA:0018  EB 0C                    jmp 0x26
F7DA:001A  90                       nop
F7DA:001B  03 46 06                 add ax, word ptr [bp + 6]
F7DA:001E  72 06                    jb 0x26
F7DA:0020  79 04                    jns 0x26
F7DA:0022  81 EA 00 10              sub dx, 0x1000
F7DA:0026  5D                       pop bp
F7DA:0027  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7DA_0028 (F7DA:0028, phys 0xF7DC8) -- farcall(8)
; -----------------------------------------------------------------------------
sub_F7DA_0028:
F7DA:0028  56                       push si
F7DA:0029  57                       push di
F7DA:002A  55                       push bp
F7DA:002B  8B EC                    mov bp, sp
F7DA:002D  8B 46 10                 mov ax, word ptr [bp + 0x10]
F7DA:0030  C4 7E 0A                 les di, ptr [bp + 0xa]
; --- Data: Alignment pad (F7DA:0033..F7DA:003F) ---
F7DA:0033  8B 4E 0E FC F3 AB 8B E5  db 0x8B,0x4E,0x0E,0xFC,0xF3,0xAB,0x8B,0xE5  ; .N......
F7DA:003B  5D 5F 5E CB FF           db 0x5D,0x5F,0x5E,0xCB,0xFF  ; ]_^..

; -----------------------------------------------------------------------------
; outw (F7DE:0000, phys 0xF7DE0) -- 16-bit I/O port write
; -----------------------------------------------------------------------------
outw:
F7DE:0000  55                       push bp
F7DE:0001  8B EC                    mov bp, sp
F7DE:0003  8B 56 06                 mov dx, word ptr [bp + 6]
F7DE:0006  8B 46 08                 mov ax, word ptr [bp + 8]
F7DE:0009  EF                       out dx, ax
F7DE:000A  5D                       pop bp
F7DE:000B  CB                       retf

; -----------------------------------------------------------------------------
; inw (F7DE:000C, phys 0xF7DEC) -- 16-bit I/O port read
; -----------------------------------------------------------------------------
inw:
F7DE:000C  55                       push bp
F7DE:000D  8B EC                    mov bp, sp
F7DE:000F  8B 56 06                 mov dx, word ptr [bp + 6]
F7DE:0012  ED                       in ax, dx
F7DE:0013  5D                       pop bp
F7DE:0014  CB                       retf

; -----------------------------------------------------------------------------
; outb (F7DE:0015, phys 0xF7DF5) -- 8-bit I/O port write
; -----------------------------------------------------------------------------
outb:
F7DE:0015  55                       push bp
F7DE:0016  8B EC                    mov bp, sp
F7DE:0018  8B 56 06                 mov dx, word ptr [bp + 6]
F7DE:001B  8B 46 08                 mov ax, word ptr [bp + 8]
F7DE:001E  EE                       out dx, al
F7DE:001F  5D                       pop bp
F7DE:0020  CB                       retf

; -----------------------------------------------------------------------------
; inb (F7DE:0021, phys 0xF7E01) -- 8-bit I/O port read (sign-extended)
; -----------------------------------------------------------------------------
inb:
F7DE:0021  55                       push bp
F7DE:0022  8B EC                    mov bp, sp
F7DE:0024  8B 56 06                 mov dx, word ptr [bp + 6]
F7DE:0027  EC                       in al, dx
F7DE:0028  98                       cwde
F7DE:0029  5D                       pop bp
F7DE:002A  CB                       retf

; -----------------------------------------------------------------------------
; int_disable (F7DE:002B, phys 0xF7E0B) -- Save FLAGS and CLI
; -----------------------------------------------------------------------------
int_disable:
F7DE:002B  9C                       pushf
F7DE:002C  58                       pop ax
F7DE:002D  FA                       cli
F7DE:002E  CB                       retf

; -----------------------------------------------------------------------------
; int_restore (F7DE:002F, phys 0xF7E0F) -- Restore FLAGS via IRET
; -----------------------------------------------------------------------------
int_restore:
F7DE:002F  58                       pop ax
F7DE:0030  05 03 00                 add ax, 3
F7DE:0033  50                       push ax
F7DE:0034  CF                       iret

; -----------------------------------------------------------------------------
; int_enable (F7DE:0035, phys 0xF7E15) -- STI
; -----------------------------------------------------------------------------
int_enable:
F7DE:0035  FB                       sti
F7DE:0036  CB                       retf

; -----------------------------------------------------------------------------
; memcpy_bytes (F7DE:0037, phys 0xF7E17) -- Far rep movsb
; -----------------------------------------------------------------------------
memcpy_bytes:
F7DE:0037  56                       push si
F7DE:0038  57                       push di
F7DE:0039  55                       push bp
F7DE:003A  8B EC                    mov bp, sp
F7DE:003C  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:003F  C5 76 0E                 lds si, ptr [bp + 0xe]
F7DE:0042  8B 4E 12                 mov cx, word ptr [bp + 0x12]
F7DE:0045  FC                       cld
F7DE:0046  F3 A4                    rep movsb byte ptr es:[di], byte ptr [si]
F7DE:0048  8C C2                    mov dx, es
F7DE:004A  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7DE:004D  8B E5                    mov sp, bp
F7DE:004F  5D                       pop bp
F7DE:0050  5F                       pop di
F7DE:0051  5E                       pop si
F7DE:0052  CB                       retf

; -----------------------------------------------------------------------------
; memcpy_words (F7DE:0053, phys 0xF7E33) -- Far rep movsw
; -----------------------------------------------------------------------------
memcpy_words:
F7DE:0053  56                       push si
F7DE:0054  57                       push di
F7DE:0055  55                       push bp
F7DE:0056  8B EC                    mov bp, sp
F7DE:0058  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:005B  C5 76 0E                 lds si, ptr [bp + 0xe]
F7DE:005E  8B 4E 12                 mov cx, word ptr [bp + 0x12]
F7DE:0061  FC                       cld
F7DE:0062  F3 A5                    rep movsw word ptr es:[di], word ptr [si]
F7DE:0064  8C C2                    mov dx, es
F7DE:0066  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7DE:0069  8B E5                    mov sp, bp
F7DE:006B  5D                       pop bp
F7DE:006C  5F                       pop di
F7DE:006D  5E                       pop si
F7DE:006E  CB                       retf

; -----------------------------------------------------------------------------
; memset_bytes (F7DE:006F, phys 0xF7E4F) -- Far rep stosb
; -----------------------------------------------------------------------------
memset_bytes:
F7DE:006F  56                       push si
F7DE:0070  57                       push di
F7DE:0071  55                       push bp
F7DE:0072  8B EC                    mov bp, sp
F7DE:0074  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:0077  8B 46 0E                 mov ax, word ptr [bp + 0xe]
F7DE:007A  8B 4E 10                 mov cx, word ptr [bp + 0x10]
F7DE:007D  FC                       cld
F7DE:007E  F3 AA                    rep stosb byte ptr es:[di], al
F7DE:0080  8C C2                    mov dx, es
F7DE:0082  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7DE:0085  8B E5                    mov sp, bp
F7DE:0087  5D                       pop bp
F7DE:0088  5F                       pop di
F7DE:0089  5E                       pop si
F7DE:008A  CB                       retf

; -----------------------------------------------------------------------------
; memset_words (F7DE:008B, phys 0xF7E6B) -- Far rep stosw
; -----------------------------------------------------------------------------
memset_words:
F7DE:008B  56                       push si
F7DE:008C  57                       push di
F7DE:008D  55                       push bp
F7DE:008E  8B EC                    mov bp, sp
F7DE:0090  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:0093  8B 46 0E                 mov ax, word ptr [bp + 0xe]
F7DE:0096  8B 4E 10                 mov cx, word ptr [bp + 0x10]
F7DE:0099  FC                       cld
F7DE:009A  F3 AB                    rep stosw word ptr es:[di], ax
F7DE:009C  8C C2                    mov dx, es
F7DE:009E  8B 46 0A                 mov ax, word ptr [bp + 0xa]
F7DE:00A1  8B E5                    mov sp, bp
F7DE:00A3  5D                       pop bp
F7DE:00A4  5F                       pop di
F7DE:00A5  5E                       pop si
F7DE:00A6  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7DE_00A7 (F7DE:00A7, phys 0xF7E87) -- prologue
; -----------------------------------------------------------------------------
sub_F7DE_00A7:
F7DE:00A7  56                       push si
F7DE:00A8  57                       push di
F7DE:00A9  55                       push bp
F7DE:00AA  8B EC                    mov bp, sp
F7DE:00AC  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:00AF  8B 46 0E                 mov ax, word ptr [bp + 0xe]
F7DE:00B2  8B 4E 10                 mov cx, word ptr [bp + 0x10]
F7DE:00B5  FC                       cld
F7DE:00B6  F2 AE                    repne scasb al, byte ptr es:[di]
F7DE:00B8  75 08                    jne 0xc2
F7DE:00BA  41                       inc cx
F7DE:00BB  8B 46 10                 mov ax, word ptr [bp + 0x10]
F7DE:00BE  2B C1                    sub ax, cx
F7DE:00C0  EB 03                    jmp 0xc5
F7DE:00C2  B8 FF FF                 mov ax, 0xffff
F7DE:00C5  8B E5                    mov sp, bp
F7DE:00C7  5D                       pop bp
F7DE:00C8  5F                       pop di
F7DE:00C9  5E                       pop si
F7DE:00CA  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7DE_00CB (F7DE:00CB, phys 0xF7EAB) -- farcall(2)
; -----------------------------------------------------------------------------
sub_F7DE_00CB:
F7DE:00CB  56                       push si
F7DE:00CC  57                       push di
F7DE:00CD  55                       push bp
F7DE:00CE  8B EC                    mov bp, sp
F7DE:00D0  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:00D3  8B 46 0E                 mov ax, word ptr [bp + 0xe]
F7DE:00D6  8B 4E 10                 mov cx, word ptr [bp + 0x10]
F7DE:00D9  FC                       cld
F7DE:00DA  F2 AF                    repne scasw ax, word ptr es:[di]
F7DE:00DC  75 08                    jne 0xe6
F7DE:00DE  41                       inc cx
F7DE:00DF  8B 46 10                 mov ax, word ptr [bp + 0x10]
F7DE:00E2  2B C1                    sub ax, cx
F7DE:00E4  EB 03                    jmp 0xe9
F7DE:00E6  B8 FF FF                 mov ax, 0xffff
F7DE:00E9  8B E5                    mov sp, bp
F7DE:00EB  5D                       pop bp
F7DE:00EC  5F                       pop di
F7DE:00ED  5E                       pop si
F7DE:00EE  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7DE_00EF (F7DE:00EF, phys 0xF7ECF) -- prologue
; -----------------------------------------------------------------------------
sub_F7DE_00EF:
F7DE:00EF  56                       push si
F7DE:00F0  57                       push di
F7DE:00F1  55                       push bp
F7DE:00F2  8B EC                    mov bp, sp
F7DE:00F4  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:00F7  C5 76 0E                 lds si, ptr [bp + 0xe]
F7DE:00FA  8B 4E 12                 mov cx, word ptr [bp + 0x12]
F7DE:00FD  FC                       cld
F7DE:00FE  F3 A6                    repe cmpsb byte ptr [si], byte ptr es:[di]
F7DE:0100  74 08                    je 0x10a
F7DE:0102  41                       inc cx
F7DE:0103  8B 46 12                 mov ax, word ptr [bp + 0x12]
F7DE:0106  2B C1                    sub ax, cx
F7DE:0108  EB 03                    jmp 0x10d
F7DE:010A  B8 FF FF                 mov ax, 0xffff
F7DE:010D  8B E5                    mov sp, bp
F7DE:010F  5D                       pop bp
F7DE:0110  5F                       pop di
F7DE:0111  5E                       pop si
F7DE:0112  CB                       retf

; -----------------------------------------------------------------------------
; sub_F7DE_0113 (F7DE:0113, phys 0xF7EF3) -- farcall(2)
; -----------------------------------------------------------------------------
sub_F7DE_0113:
F7DE:0113  56                       push si
F7DE:0114  57                       push di
F7DE:0115  55                       push bp
F7DE:0116  8B EC                    mov bp, sp
F7DE:0118  C4 7E 0A                 les di, ptr [bp + 0xa]
F7DE:011B  C5 76 0E                 lds si, ptr [bp + 0xe]
F7DE:011E  8B 4E 12                 mov cx, word ptr [bp + 0x12]
F7DE:0121  FC                       cld
F7DE:0122  F3 A7                    repe cmpsw word ptr [si], word ptr es:[di]
F7DE:0124  74 08                    je 0x12e
F7DE:0126  41                       inc cx
F7DE:0127  8B 46 12                 mov ax, word ptr [bp + 0x12]
F7DE:012A  2B C1                    sub ax, cx
F7DE:012C  EB 03                    jmp 0x131
F7DE:012E  B8 FF FF                 mov ax, 0xffff
F7DE:0131  8B E5                    mov sp, bp
F7DE:0133  5D                       pop bp
; --- Data: Alignment pad (F7DE:0134..F7DE:013F) ---
F7DE:0134  5F 5E CB FF FF FF FF FF  db 0x5F,0x5E,0xCB,0xFF,0xFF,0xFF,0xFF,0xFF  ; _^......
F7DE:013C  FF FF FF FF              db 0xFF,0xFF,0xFF,0xFF  ; ....
