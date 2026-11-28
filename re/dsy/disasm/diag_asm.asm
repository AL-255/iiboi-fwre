; =============================================================================
; Tektronix 11801 Display Subsystem (DSY) — Diagnostic & Runtime Helper ASM
; =============================================================================
; Byte-verified 16-bit Intel 80186 disassembly of CS=0xF384..0xF40E3.
; Note: F3A3:000A..008F (post_reenter_diag) and F3BF:007C..00ED (diag ISRs)
; are in disasm/crt0_and_isrs.asm.
; =============================================================================

; =============================================================================
; 1. SRAM March Test ASM Routine (CS=0xF384:0000..00A1)
; =============================================================================
; --- diag_ram_march_asm (F384:0000) — Destructive SRAM walking/march test ---
F384:0000  56                 push si
F384:0001  57                 push di
F384:0002  55                 push bp
F384:0003  8B EC              mov bp,sp
F384:0005  52                 push dx
F384:0006  51                 push cx
F384:0007  53                 push bx
F384:0008  06                 push es
F384:0009  1E                 push ds
F384:000A  8B 56 0E           mov dx,[bp+0xe]
F384:000D  FC                 cld
F384:000E  8B CA              mov cx,dx
F384:0010  B8 AA AA           mov ax,0xaaaa
F384:0013  C4 7E 0A           les di,[bp+0xa]
F384:0016  F3 AB              rep stosw
F384:0018  8B CA              mov cx,dx
F384:001A  BB CC CC           mov bx,0xcccc
F384:001D  C4 7E 0A           les di,[bp+0xa]
F384:0020  AF                 scasw
F384:0021  75 4B              jnz 0x6e
F384:0023  26 89 5D FE        mov [es:di-0x2],bx
F384:0027  E2 F7              loop 0x20
F384:0029  8B C3              mov ax,bx
F384:002B  8B CA              mov cx,dx
F384:002D  BB F0 F0           mov bx,0xf0f0
F384:0030  C4 7E 0A           les di,[bp+0xa]
F384:0033  AF                 scasw
F384:0034  75 38              jnz 0x6e
F384:0036  26 89 5D FE        mov [es:di-0x2],bx
F384:003A  E2 F7              loop 0x33
F384:003C  8B C3              mov ax,bx
F384:003E  8B CA              mov cx,dx
F384:0040  BB 55 55           mov bx,0x5555
F384:0043  C4 7E 0A           les di,[bp+0xa]
F384:0046  AF                 scasw
F384:0047  75 25              jnz 0x6e
F384:0049  26 89 5D FE        mov [es:di-0x2],bx
F384:004D  E2 F7              loop 0x46
F384:004F  8B C3              mov ax,bx
F384:0051  8B CA              mov cx,dx
F384:0053  BB AA AA           mov bx,0xaaaa
F384:0056  C4 7E 0A           les di,[bp+0xa]
F384:0059  AF                 scasw
F384:005A  75 12              jnz 0x6e
F384:005C  26 89 5D FE        mov [es:di-0x2],bx
F384:0060  E2 F7              loop 0x59
F384:0062  8B CA              mov cx,dx
F384:0064  8B C3              mov ax,bx
F384:0066  C4 7E 0A           les di,[bp+0xa]
F384:0069  AF                 scasw
F384:006A  75 02              jnz 0x6e
F384:006C  E2 FB              loop 0x69
F384:006E  93                 xchg ax,bx
F384:006F  83 EF 02           sub di,byte +0x2
F384:0072  B8 00 00           mov ax,0x0
F384:0075  8C C2              mov dx,es
F384:0077  B9 04 00           mov cx,0x4
F384:007A  D1 E2              shl dx,1
F384:007C  D1 D0              rcl ax,1
F384:007E  E2 FA              loop 0x7a
F384:0080  03 D7              add dx,di
F384:0082  15 00 00           adc ax,0x0
F384:0085  C5 76 10           lds si,[bp+0x10]
F384:0088  89 54 01           mov [si+0x1],dx
F384:008B  89 44 03           mov [si+0x3],ax
F384:008E  89 5C 05           mov [si+0x5],bx
F384:0091  26 8B 1D           mov bx,[es:di]
F384:0094  89 5C 09           mov [si+0x9],bx
F384:0097  1F                 pop ds
F384:0098  07                 pop es
F384:0099  5B                 pop bx
F384:009A  59                 pop cx
F384:009B  5A                 pop dx
F384:009C  8B E5              mov sp,bp
F384:009E  5D                 pop bp
F384:009F  5F                 pop di
F384:00A0  5E                 pop si
F384:00A1  CB                 retf

; =============================================================================
; 2. Diagnostic CRTC & Video Init ASM (CS=0xF38E:0002..0159)
; =============================================================================
; --- diag_video_crtc_init (F38E:0002) — Re-initialize CRTC & PCS0 video registers ---
F38E:0002  B8 05 00           mov ax,0x5
F38E:0005  BA CA FF           mov dx,0xffca
F38E:0008  EF                 out dx,ax
F38E:0009  BA DA FF           mov dx,0xffda
F38E:000C  EF                 out dx,ax
F38E:000D  B8 00 40           mov ax,0x4000
F38E:0010  BA 56 FF           mov dx,0xff56
F38E:0013  EF                 out dx,ax
F38E:0014  BA 5E FF           mov dx,0xff5e
F38E:0017  EF                 out dx,ax
F38E:0018  BA 66 FF           mov dx,0xff66
F38E:001B  EF                 out dx,ax
F38E:001C  B8 0C 00           mov ax,0xc
F38E:001F  BA 32 FF           mov dx,0xff32
F38E:0022  EF                 out dx,ax
F38E:0023  BA 36 FF           mov dx,0xff36
F38E:0026  EF                 out dx,ax
F38E:0027  BA 34 FF           mov dx,0xff34
F38E:002A  B8 04 00           mov ax,0x4
F38E:002D  EF                 out dx,ax
F38E:002E  BA 28 FF           mov dx,0xff28
F38E:0031  B8 F9 FF           mov ax,0xfff9
F38E:0034  EF                 out dx,ax
F38E:0035  BA 80 00           mov dx,0x80
F38E:0038  B8 00 00           mov ax,0x0
F38E:003B  EF                 out dx,ax
F38E:003C  BA 82 00           mov dx,0x82
F38E:003F  B8 37 00           mov ax,0x37
F38E:0042  EF                 out dx,ax
F38E:0043  BA 80 00           mov dx,0x80
F38E:0046  B8 01 00           mov ax,0x1
F38E:0049  EF                 out dx,ax
F38E:004A  BA 82 00           mov dx,0x82
F38E:004D  B8 2C 00           mov ax,0x2c
F38E:0050  EF                 out dx,ax
F38E:0051  BA 80 00           mov dx,0x80
F38E:0054  B8 02 00           mov ax,0x2
F38E:0057  EF                 out dx,ax
F38E:0058  BA 82 00           mov dx,0x82
F38E:005B  B8 2A 00           mov ax,0x2a
F38E:005E  EF                 out dx,ax
F38E:005F  BA 80 00           mov dx,0x80
F38E:0062  B8 03 00           mov ax,0x3
F38E:0065  EF                 out dx,ax
F38E:0066  BA 82 00           mov dx,0x82
F38E:0069  B8 0A 00           mov ax,0xa
F38E:006C  EF                 out dx,ax
F38E:006D  BA 80 00           mov dx,0x80
F38E:0070  B8 04 00           mov ax,0x4
F38E:0073  EF                 out dx,ax
F38E:0074  BA 82 00           mov dx,0x82
F38E:0077  B8 24 00           mov ax,0x24
F38E:007A  EF                 out dx,ax
F38E:007B  BA 80 00           mov dx,0x80
F38E:007E  B8 05 00           mov ax,0x5
F38E:0081  EF                 out dx,ax
F38E:0082  BA 82 00           mov dx,0x82
F38E:0085  B8 08 00           mov ax,0x8
F38E:0088  EF                 out dx,ax
F38E:0089  BA 80 00           mov dx,0x80
F38E:008C  B8 06 00           mov ax,0x6
F38E:008F  EF                 out dx,ax
F38E:0090  BA 82 00           mov dx,0x82
F38E:0093  B8 23 00           mov ax,0x23
F38E:0096  EF                 out dx,ax
F38E:0097  BA 80 00           mov dx,0x80
F38E:009A  B8 07 00           mov ax,0x7
F38E:009D  EF                 out dx,ax
F38E:009E  BA 82 00           mov dx,0x82
F38E:00A1  B8 23 00           mov ax,0x23
F38E:00A4  EF                 out dx,ax
F38E:00A5  BA 80 00           mov dx,0x80
F38E:00A8  B8 08 00           mov ax,0x8
F38E:00AB  EF                 out dx,ax
F38E:00AC  BA 82 00           mov dx,0x82
F38E:00AF  B8 04 00           mov ax,0x4
F38E:00B2  EF                 out dx,ax
F38E:00B3  BA 80 00           mov dx,0x80
F38E:00B6  B8 09 00           mov ax,0x9
F38E:00B9  EF                 out dx,ax
F38E:00BA  BA 82 00           mov dx,0x82
F38E:00BD  B8 0F 00           mov ax,0xf
F38E:00C0  EF                 out dx,ax
F38E:00C1  BA 80 00           mov dx,0x80
F38E:00C4  B8 0C 00           mov ax,0xc
F38E:00C7  EF                 out dx,ax
F38E:00C8  BA 82 00           mov dx,0x82
F38E:00CB  B8 00 00           mov ax,0x0
F38E:00CE  EF                 out dx,ax
F38E:00CF  BA 80 00           mov dx,0x80
F38E:00D2  B8 0D 00           mov ax,0xd
F38E:00D5  EF                 out dx,ax
F38E:00D6  BA 82 00           mov dx,0x82
F38E:00D9  B8 00 00           mov ax,0x0
F38E:00DC  EF                 out dx,ax
F38E:00DD  BA 00 00           mov dx,0x0
F38E:00E0  B8 02 00           mov ax,0x2
F38E:00E3  EF                 out dx,ax
F38E:00E4  BA 02 00           mov dx,0x2
F38E:00E7  B8 24 00           mov ax,0x24
F38E:00EA  EF                 out dx,ax
F38E:00EB  BA 04 00           mov dx,0x4
F38E:00EE  B8 27 00           mov ax,0x27
F38E:00F1  EF                 out dx,ax
F38E:00F2  BA 04 00           mov dx,0x4
F38E:00F5  B8 D1 00           mov ax,0xd1
F38E:00F8  EF                 out dx,ax
F38E:00F9  BA 08 00           mov dx,0x8
F38E:00FC  B8 DF 00           mov ax,0xdf
F38E:00FF  EF                 out dx,ax
F38E:0100  BA 06 00           mov dx,0x6
F38E:0103  B8 03 00           mov ax,0x3
F38E:0106  EF                 out dx,ax
F38E:0107  BA 0C 00           mov dx,0xc
F38E:010A  B8 FF 00           mov ax,0xff
F38E:010D  EF                 out dx,ax
F38E:010E  BA 1E 00           mov dx,0x1e
F38E:0111  B8 00 00           mov ax,0x0
F38E:0114  EF                 out dx,ax
F38E:0115  BA 10 00           mov dx,0x10
F38E:0118  B8 00 00           mov ax,0x0
F38E:011B  EF                 out dx,ax
F38E:011C  BA 12 00           mov dx,0x12
F38E:011F  B8 90 00           mov ax,0x90
F38E:0122  EF                 out dx,ax
F38E:0123  B8 00 00           mov ax,0x0
F38E:0126  50                 push ax
F38E:0127  B8 08 00           mov ax,0x8
F38E:012A  50                 push ax
F38E:012B  B8 00 00           mov ax,0x0
F38E:012E  50                 push ax
F38E:012F  9A 73 02 0C F2     call 0xf20c:0x273
F38E:0134  83 C4 06           add sp,byte +0x6
F38E:0137  B8 80 00           mov ax,0x80
F38E:013A  50                 push ax
F38E:013B  9A AE 03 0C F2     call 0xf20c:0x3ae
F38E:0140  83 C4 02           add sp,byte +0x2
F38E:0143  B8 05 00           mov ax,0x5
F38E:0146  50                 push ax
F38E:0147  B8 77 39           mov ax,0x3977
F38E:014A  50                 push ax
F38E:014B  9A FA 01 0C F2     call 0xf20c:0x1fa
F38E:0150  83 C4 04           add sp,byte +0x4
F38E:0153  B0 B0              mov al,0xb0
F38E:0155  BA 12 00           mov dx,0x12
F38E:0158  EE                 out dx,al
F38E:0159  CB                 retf

; =============================================================================
; 3. Diagnostic Word Copy & Memory March Helpers (CS=0xF3AC, 0xF3AF, 0xF3B8)
; =============================================================================
; --- diag_asm_copy_words (F3AC:0000) — Far word copy helper ---
F3AC:0000  56                 push si
F3AC:0001  57                 push di
F3AC:0002  55                 push bp
F3AC:0003  8B EC              mov bp,sp
F3AC:0005  1E                 push ds
F3AC:0006  06                 push es
F3AC:0007  FC                 cld
F3AC:0008  8B 4E 12           mov cx,[bp+0x12]
F3AC:000B  C5 76 0E           lds si,[bp+0xe]
F3AC:000E  C4 7E 0A           les di,[bp+0xa]
F3AC:0011  F3 A5              rep movsw
F3AC:0013  8C D0              mov ax,ss
F3AC:0015  8B 76 14           mov si,[bp+0x14]
F3AC:0018  03 C6              add ax,si
F3AC:001A  8E D0              mov ss,ax
F3AC:001C  07                 pop es
F3AC:001D  1F                 pop ds
F3AC:001E  8B E5              mov sp,bp
F3AC:0020  5D                 pop bp
F3AC:0021  5F                 pop di
F3AC:0022  5E                 pop si
F3AC:0023  CB                 retf
F3AC:0024  FF                 .byte 0xff
F3AC:0025  FF                 .byte 0xff
F3AC:0026  FF                 .byte 0xff
F3AC:0027  FF                 .byte 0xff
F3AC:0028  FF                 .byte 0xff
F3AC:0029  FF                 .byte 0xff
F3AC:002A  FF                 .byte 0xff
F3AC:002B  FF                 .byte 0xff
F3AC:002C  FF                 .byte 0xff
F3AC:002D  FF                 .byte 0xff
F3AC:002E  FF                 .byte 0xff
F3AC:002F  FF                 .byte 0xff

; =============================================================================
; 3b. Video/SRAM Memory March Helper (CS=0xF3AF:0000..0095)
; =============================================================================
; --- diag_asm_mem_march (F3AF:0000) — 64 KiB segment march test ---
F3AF:0000  56                 push si
F3AF:0001  57                 push di
F3AF:0002  55                 push bp
F3AF:0003  8B EC              mov bp,sp
F3AF:0005  52                 push dx
F3AF:0006  51                 push cx
F3AF:0007  53                 push bx
F3AF:0008  06                 push es
F3AF:0009  1E                 push ds
F3AF:000A  8B 56 0E           mov dx,[bp+0xe]
F3AF:000D  FC                 cld
F3AF:000E  8B CA              mov cx,dx
F3AF:0010  B8 AA AA           mov ax,0xaaaa
F3AF:0013  C4 7E 0A           les di,[bp+0xa]
F3AF:0016  F3 AB              rep stosw
F3AF:0018  8B CA              mov cx,dx
F3AF:001A  BB CC CC           mov bx,0xcccc
F3AF:001D  C4 7E 0A           les di,[bp+0xa]
F3AF:0020  AF                 scasw
F3AF:0021  75 3F              jnz 0x62
F3AF:0023  26 89 5D FE        mov [es:di-0x2],bx
F3AF:0027  E2 F7              loop 0x20
F3AF:0029  8B C3              mov ax,bx
F3AF:002B  8B CA              mov cx,dx
F3AF:002D  BB 55 55           mov bx,0x5555
F3AF:0030  C4 7E 0A           les di,[bp+0xa]
F3AF:0033  AF                 scasw
F3AF:0034  75 2C              jnz 0x62
F3AF:0036  26 89 5D FE        mov [es:di-0x2],bx
F3AF:003A  E2 F7              loop 0x33
F3AF:003C  8B C3              mov ax,bx
F3AF:003E  8B CA              mov cx,dx
F3AF:0040  BB 00 00           mov bx,0x0
F3AF:0043  C4 7E 0A           les di,[bp+0xa]
F3AF:0046  AF                 scasw
F3AF:0047  75 19              jnz 0x62
F3AF:0049  26 89 5D FE        mov [es:di-0x2],bx
F3AF:004D  E2 F7              loop 0x46
F3AF:004F  83 EF 02           sub di,byte +0x2
F3AF:0052  C5 76 10           lds si,[bp+0x10]
F3AF:0055  C7 44 05 55 55     mov word [si+0x5],0x5555
F3AF:005A  C7 44 09 55 55     mov word [si+0x9],0x5555
F3AF:005F  EB 10              jmp short 0x71
F3AF:0061  90                 nop
F3AF:0062  83 EF 02           sub di,byte +0x2
F3AF:0065  C5 76 10           lds si,[bp+0x10]
F3AF:0068  89 44 05           mov [si+0x5],ax
F3AF:006B  26 8B 1D           mov bx,[es:di]
F3AF:006E  89 5C 09           mov [si+0x9],bx
F3AF:0071  B8 00 00           mov ax,0x0
F3AF:0074  8C C2              mov dx,es
F3AF:0076  B9 04 00           mov cx,0x4
F3AF:0079  D1 E2              shl dx,1
F3AF:007B  D1 D0              rcl ax,1
F3AF:007D  E2 FA              loop 0x79
F3AF:007F  03 D7              add dx,di
F3AF:0081  15 00 00           adc ax,0x0
F3AF:0084  89 54 01           mov [si+0x1],dx
F3AF:0087  89 44 03           mov [si+0x3],ax
F3AF:008A  1F                 pop ds
F3AF:008B  07                 pop es
F3AF:008C  5B                 pop bx
F3AF:008D  59                 pop cx
F3AF:008E  5A                 pop dx
F3AF:008F  8B E5              mov sp,bp
F3AF:0091  5D                 pop bp
F3AF:0092  5F                 pop di
F3AF:0093  5E                 pop si
F3AF:0094  CB                 retf
F3AF:0095  FF                 .byte 0xff

; =============================================================================
; 3c. Frame Delay Helper (CS=0xF3B8:0006..007D)
; =============================================================================
; --- diag_delay_frame (F3B8:0006) — Wait one CRT frame / VSync delay (used by ED7B credits) ---
F3B8:0006  60                 pusha
F3B8:0007  06                 push es
F3B8:0008  1E                 push ds
F3B8:0009  B8 00 60           mov ax,0x6000
F3B8:000C  8E D8              mov ds,ax
F3B8:000E  BF 00 00           mov di,0x0
F3B8:0011  BA 27 02           mov dx,0x227
F3B8:0014  F8                 clc
F3B8:0015  D1 15              rcl word [di],1
F3B8:0017  D1 55 02           rcl word [di+0x2],1
F3B8:001A  D1 55 04           rcl word [di+0x4],1
F3B8:001D  D1 55 06           rcl word [di+0x6],1
F3B8:0020  D1 55 08           rcl word [di+0x8],1
F3B8:0023  D1 55 0A           rcl word [di+0xa],1
F3B8:0026  D1 55 0C           rcl word [di+0xc],1
F3B8:0029  D1 55 0E           rcl word [di+0xe],1
F3B8:002C  D1 55 10           rcl word [di+0x10],1
F3B8:002F  D1 55 12           rcl word [di+0x12],1
F3B8:0032  D1 55 14           rcl word [di+0x14],1
F3B8:0035  D1 55 16           rcl word [di+0x16],1
F3B8:0038  D1 55 18           rcl word [di+0x18],1
F3B8:003B  D1 55 1A           rcl word [di+0x1a],1
F3B8:003E  D1 55 1C           rcl word [di+0x1c],1
F3B8:0041  D1 55 1E           rcl word [di+0x1e],1
F3B8:0044  D1 55 20           rcl word [di+0x20],1
F3B8:0047  D1 55 22           rcl word [di+0x22],1
F3B8:004A  D1 55 24           rcl word [di+0x24],1
F3B8:004D  D1 55 26           rcl word [di+0x26],1
F3B8:0050  D1 55 28           rcl word [di+0x28],1
F3B8:0053  D1 55 2A           rcl word [di+0x2a],1
F3B8:0056  D1 55 2C           rcl word [di+0x2c],1
F3B8:0059  D1 55 2E           rcl word [di+0x2e],1
F3B8:005C  D1 55 30           rcl word [di+0x30],1
F3B8:005F  D1 55 32           rcl word [di+0x32],1
F3B8:0062  D1 55 34           rcl word [di+0x34],1
F3B8:0065  D1 55 36           rcl word [di+0x36],1
F3B8:0068  D1 55 38           rcl word [di+0x38],1
F3B8:006B  D1 55 3A           rcl word [di+0x3a],1
F3B8:006E  D1 55 3C           rcl word [di+0x3c],1
F3B8:0071  D1 55 3E           rcl word [di+0x3e],1
F3B8:0074  83 C7 60           add di,byte +0x60
F3B8:0077  4A                 dec dx
F3B8:0078  75 9A              jnz 0x14
F3B8:007A  1F                 pop ds
F3B8:007B  07                 pop es
F3B8:007C  61                 popa
F3B8:007D  CB                 retf

; =============================================================================
; 4. Diagnostic Checksum, Timer Wait & Utility ASM (CS=0xF3BF non-ISR parts)
; =============================================================================
; --- diag_asm_fletcher16 (F3BF:000E) — Fletcher-16 EPROM checksum engine ---
F3BF:000E  56                 push si
F3BF:000F  57                 push di
F3BF:0010  55                 push bp
F3BF:0011  8B EC              mov bp,sp
F3BF:0013  1E                 push ds
F3BF:0014  51                 push cx
F3BF:0015  53                 push bx
F3BF:0016  B9 00 80           mov cx,0x8000
F3BF:0019  83 E9 02           sub cx,byte +0x2
F3BF:001C  B8 00 00           mov ax,0x0
F3BF:001F  8B D8              mov bx,ax
F3BF:0021  FC                 cld
F3BF:0022  C5 76 0A           lds si,[bp+0xa]
F3BF:0025  83 C6 04           add si,byte +0x4
F3BF:0028  AC                 lodsb
F3BF:0029  02 D8              add bl,al
F3BF:002B  12 DC              adc bl,ah
F3BF:002D  02 FB              add bh,bl
F3BF:002F  12 FC              adc bh,ah
F3BF:0031  46                 inc si
F3BF:0032  E2 F4              loop 0x28
F3BF:0034  8B 4E 0E           mov cx,[bp+0xe]
F3BF:0037  83 F9 01           cmp cx,byte +0x1
F3BF:003A  75 1A              jnz 0x56
F3BF:003C  C5 76 0A           lds si,[bp+0xa]
F3BF:003F  8C D9              mov cx,ds
F3BF:0041  81 C1 00 10        add cx,0x1000
F3BF:0045  8E D9              mov ds,cx
F3BF:0047  B9 00 80           mov cx,0x8000
F3BF:004A  AC                 lodsb
F3BF:004B  02 D8              add bl,al
F3BF:004D  12 DC              adc bl,ah
F3BF:004F  02 FB              add bh,bl
F3BF:0051  12 FC              adc bh,ah
F3BF:0053  46                 inc si
F3BF:0054  E2 F4              loop 0x4a
F3BF:0056  8B C3              mov ax,bx
F3BF:0058  5B                 pop bx
F3BF:0059  59                 pop cx
F3BF:005A  1F                 pop ds
F3BF:005B  8B E5              mov sp,bp
F3BF:005D  5D                 pop bp
F3BF:005E  5F                 pop di
F3BF:005F  5E                 pop si
F3BF:0060  CB                 retf
; --- diag_asm_wait_irq   (F3BF:0061) — Wait for diagnostic interrupt ---
F3BF:0061  56                 push si
F3BF:0062  57                 push di
F3BF:0063  55                 push bp
F3BF:0064  8B EC              mov bp,sp
F3BF:0066  1E                 push ds
F3BF:0067  06                 push es
F3BF:0068  FC                 cld
F3BF:0069  C5 76 0A           lds si,[bp+0xa]
F3BF:006C  C4 7E 0E           les di,[bp+0xe]
F3BF:006F  8B 4E 12           mov cx,[bp+0x12]
F3BF:0072  F3 A5              rep movsw
F3BF:0074  07                 pop es
F3BF:0075  1F                 pop ds
F3BF:0076  8B E5              mov sp,bp
F3BF:0078  5D                 pop bp
F3BF:0079  5F                 pop di
F3BF:007A  5E                 pop si
F3BF:007B  CB                 retf

; =============================================================================
; 4b. Diagnostic Timer Wait, CRC16 & Phys-Addr Helpers (CS=0xF3BF:00EE..029F)
; =============================================================================
; --- diag_asm_t0_wait      (F3BF:00EE) — Timer 0 IRQ wait helper ---
F3BF:00EE  55                 push bp
F3BF:00EF  8B EC              mov bp,sp
F3BF:00F1  8B 4E 06           mov cx,[bp+0x6]
F3BF:00F4  B8 00 40           mov ax,0x4000
F3BF:00F7  BA 56 FF           mov dx,0xff56
F3BF:00FA  EF                 out dx,ax
F3BF:00FB  B8 00 00           mov ax,0x0
F3BF:00FE  BA 50 FF           mov dx,0xff50
F3BF:0101  EF                 out dx,ax
F3BF:0102  B8 FF FF           mov ax,0xffff
F3BF:0105  BA 52 FF           mov dx,0xff52
F3BF:0108  EF                 out dx,ax
F3BF:0109  8B 46 08           mov ax,[bp+0x8]
F3BF:010C  BA 56 FF           mov dx,0xff56
F3BF:010F  EF                 out dx,ax
F3BF:0110  E2 FE              loop 0x110
F3BF:0112  B8 00 40           mov ax,0x4000
F3BF:0115  EF                 out dx,ax
F3BF:0116  BA 50 FF           mov dx,0xff50
F3BF:0119  ED                 in ax,dx
F3BF:011A  8B E5              mov sp,bp
F3BF:011C  5D                 pop bp
F3BF:011D  CB                 retf
; --- diag_asm_t1_wait      (F3BF:011E) — Timer 1 IRQ wait helper ---
F3BF:011E  55                 push bp
F3BF:011F  8B EC              mov bp,sp
F3BF:0121  8B 4E 06           mov cx,[bp+0x6]
F3BF:0124  B8 00 40           mov ax,0x4000
F3BF:0127  BA 5E FF           mov dx,0xff5e
F3BF:012A  EF                 out dx,ax
F3BF:012B  B8 00 00           mov ax,0x0
F3BF:012E  BA 58 FF           mov dx,0xff58
F3BF:0131  EF                 out dx,ax
F3BF:0132  B8 FF FF           mov ax,0xffff
F3BF:0135  BA 5A FF           mov dx,0xff5a
F3BF:0138  EF                 out dx,ax
F3BF:0139  8B 46 08           mov ax,[bp+0x8]
F3BF:013C  BA 5E FF           mov dx,0xff5e
F3BF:013F  EF                 out dx,ax
F3BF:0140  E2 FE              loop 0x140
F3BF:0142  B8 00 40           mov ax,0x4000
F3BF:0145  EF                 out dx,ax
F3BF:0146  BA 58 FF           mov dx,0xff58
F3BF:0149  ED                 in ax,dx
F3BF:014A  8B E5              mov sp,bp
F3BF:014C  5D                 pop bp
F3BF:014D  CB                 retf
; --- diag_asm_t2_wait      (F3BF:014E) — Timer 2 IRQ wait helper ---
F3BF:014E  55                 push bp
F3BF:014F  8B EC              mov bp,sp
F3BF:0151  8B 4E 06           mov cx,[bp+0x6]
F3BF:0154  B8 00 40           mov ax,0x4000
F3BF:0157  BA 66 FF           mov dx,0xff66
F3BF:015A  EF                 out dx,ax
F3BF:015B  B8 00 00           mov ax,0x0
F3BF:015E  BA 60 FF           mov dx,0xff60
F3BF:0161  EF                 out dx,ax
F3BF:0162  B8 FF FF           mov ax,0xffff
F3BF:0165  BA 62 FF           mov dx,0xff62
F3BF:0168  EF                 out dx,ax
F3BF:0169  8B 46 08           mov ax,[bp+0x8]
F3BF:016C  BA 66 FF           mov dx,0xff66
F3BF:016F  EF                 out dx,ax
F3BF:0170  E2 FE              loop 0x170
F3BF:0172  B8 00 40           mov ax,0x4000
F3BF:0175  EF                 out dx,ax
F3BF:0176  BA 60 FF           mov dx,0xff60
F3BF:0179  ED                 in ax,dx
F3BF:017A  8B E5              mov sp,bp
F3BF:017C  5D                 pop bp
F3BF:017D  CB                 retf
F3BF:017E  60                 pusha
F3BF:017F  06                 push es
F3BF:0180  1E                 push ds
F3BF:0181  BF FE CF           mov di,0xcffe
F3BF:0184  B8 00 50           mov ax,0x5000
F3BF:0187  8E D8              mov ds,ax
F3BF:0189  B8 00 60           mov ax,0x6000
F3BF:018C  8E C0              mov es,ax
F3BF:018E  B8 00 00           mov ax,0x0
F3BF:0191  B9 28 02           mov cx,0x228
F3BF:0194  89 05              mov [di],ax
F3BF:0196  26 89 05           mov [es:di],ax
F3BF:0199  83 EF 60           sub di,byte +0x60
F3BF:019C  E2 F6              loop 0x194
F3BF:019E  B8 00 50           mov ax,0x5000
F3BF:01A1  8E D8              mov ds,ax
F3BF:01A3  8E C0              mov es,ax
F3BF:01A5  BE F4 CE           mov si,0xcef4
F3BF:01A8  BF F6 CE           mov di,0xcef6
F3BF:01AB  B9 7B 67           mov cx,0x677b
F3BF:01AE  FD                 std
F3BF:01AF  F3 A5              rep movsw
F3BF:01B1  B8 00 60           mov ax,0x6000
F3BF:01B4  8E D8              mov ds,ax
F3BF:01B6  8E C0              mov es,ax
F3BF:01B8  BE F4 CE           mov si,0xcef4
F3BF:01BB  BF F6 CE           mov di,0xcef6
F3BF:01BE  B9 7B 67           mov cx,0x677b
F3BF:01C1  FD                 std
F3BF:01C2  F3 A5              rep movsw
F3BF:01C4  1F                 pop ds
F3BF:01C5  07                 pop es
F3BF:01C6  61                 popa
F3BF:01C7  CB                 retf
F3BF:01C8  06                 push es
F3BF:01C9  1E                 push ds
F3BF:01CA  51                 push cx
F3BF:01CB  FC                 cld
F3BF:01CC  B9 00 69           mov cx,0x6900
F3BF:01CF  B8 00 50           mov ax,0x5000
F3BF:01D2  8E C0              mov es,ax
F3BF:01D4  B8 00 00           mov ax,0x0
F3BF:01D7  8B F8              mov di,ax
F3BF:01D9  F3 AB              rep stosw
F3BF:01DB  B9 00 69           mov cx,0x6900
F3BF:01DE  B8 00 60           mov ax,0x6000
F3BF:01E1  8E C0              mov es,ax
F3BF:01E3  B8 00 00           mov ax,0x0
F3BF:01E6  8B F8              mov di,ax
F3BF:01E8  F3 AB              rep stosw
F3BF:01EA  59                 pop cx
F3BF:01EB  1F                 pop ds
F3BF:01EC  07                 pop es
F3BF:01ED  CB                 retf
; --- diag_asm_crc16        (F3BF:01EE) — 16-bit comm packet checksum ---
F3BF:01EE  55                 push bp
F3BF:01EF  8B EC              mov bp,sp
F3BF:01F1  C5 76 06           lds si,[bp+0x6]
F3BF:01F4  8C DA              mov dx,ds
F3BF:01F6  8B C6              mov ax,si
F3BF:01F8  9A 00 00 E2 E6     call 0xe6e2:0x0
F3BF:01FD  8B E5              mov sp,bp
F3BF:01FF  5D                 pop bp
F3BF:0200  CB                 retf
F3BF:0201  55                 push bp
F3BF:0202  8B EC              mov bp,sp
F3BF:0204  B9 10 00           mov cx,0x10
F3BF:0207  2B C0              sub ax,ax
F3BF:0209  2B DB              sub bx,bx
F3BF:020B  E4 12              in al,0x12
F3BF:020D  8A D0              mov dl,al
F3BF:020F  8A F0              mov dh,al
F3BF:0211  80 E6 DF           and dh,0xdf
F3BF:0214  E4 10              in al,0x10
F3BF:0216  C0 E8 05           shr al,byte 0x5
F3BF:0219  24 01              and al,0x1
F3BF:021B  D1 E3              shl bx,1
F3BF:021D  0B D8              or bx,ax
F3BF:021F  B0 BF              mov al,0xbf
F3BF:0221  22 C6              and al,dh
F3BF:0223  E6 12              out 0x12,al
F3BF:0225  B0 40              mov al,0x40
F3BF:0227  0A C6              or al,dh
F3BF:0229  E6 12              out 0x12,al
F3BF:022B  E2 E7              loop 0x214
F3BF:022D  8A C2              mov al,dl
F3BF:022F  E6 12              out 0x12,al
F3BF:0231  8B C3              mov ax,bx
F3BF:0233  8B E5              mov sp,bp
F3BF:0235  5D                 pop bp
F3BF:0236  CB                 retf
; --- diag_asm_phys_addr_lo (F3BF:0237) — Extract 20-bit physical address low word ---
F3BF:0237  55                 push bp
F3BF:0238  8B EC              mov bp,sp
F3BF:023A  C5 76 06           lds si,[bp+0x6]
F3BF:023D  B9 04 00           mov cx,0x4
F3BF:0240  8C D8              mov ax,ds
F3BF:0242  BA 00 00           mov dx,0x0
F3BF:0245  D1 E0              shl ax,1
F3BF:0247  D1 D2              rcl dx,1
F3BF:0249  E2 FA              loop 0x245
F3BF:024B  03 C6              add ax,si
F3BF:024D  83 D2 00           adc dx,byte +0x0
F3BF:0250  81 E2 0F 00        and dx,0xf
F3BF:0254  8B E5              mov sp,bp
F3BF:0256  5D                 pop bp
F3BF:0257  CB                 retf
; --- diag_asm_helper_0258  (F3BF:0258) — Diagnostic helper ---
F3BF:0258  55                 push bp
F3BF:0259  8B EC              mov bp,sp
F3BF:025B  BA 80 00           mov dx,0x80
F3BF:025E  ED                 in ax,dx
F3BF:025F  25 20 00           and ax,0x20
F3BF:0262  3D 20 00           cmp ax,0x20
F3BF:0265  74 F7              jz 0x25e
F3BF:0267  ED                 in ax,dx
F3BF:0268  25 20 00           and ax,0x20
F3BF:026B  3D 20 00           cmp ax,0x20
F3BF:026E  75 F7              jnz 0x267
F3BF:0270  BA 80 00           mov dx,0x80
F3BF:0273  B8 0D 00           mov ax,0xd
F3BF:0276  EF                 out dx,ax
F3BF:0277  BA 82 00           mov dx,0x82
F3BF:027A  8A 46 06           mov al,[bp+0x6]
F3BF:027D  EE                 out dx,al
F3BF:027E  BA 80 00           mov dx,0x80
F3BF:0281  B8 0C 00           mov ax,0xc
F3BF:0284  EF                 out dx,ax
F3BF:0285  BA 82 00           mov dx,0x82
F3BF:0288  8A 46 08           mov al,[bp+0x8]
F3BF:028B  EE                 out dx,al
F3BF:028C  BA 00 03           mov dx,0x300
F3BF:028F  ED                 in ax,dx
F3BF:0290  8B E5              mov sp,bp
F3BF:0292  5D                 pop bp
F3BF:0293  CB                 retf
F3BF:0294  FF                 .byte 0xff
F3BF:0295  FF                 .byte 0xff
F3BF:0296  FF                 .byte 0xff
F3BF:0297  FF                 .byte 0xff
F3BF:0298  FF                 .byte 0xff
F3BF:0299  FF                 .byte 0xff
F3BF:029A  FF                 .byte 0xff
F3BF:029B  FF                 .byte 0xff
F3BF:029C  FF                 .byte 0xff
F3BF:029D  FF                 .byte 0xff
F3BF:029E  FF                 .byte 0xff
F3BF:029F  FF                 .byte 0xff

; =============================================================================
; 5. Trace Plane Diagnostic ASM (CS=0xF3E9:0000..009F)
; =============================================================================
; --- diag_asm_trace_test (F3E9:0000) — Trace Plane hardware memory test ---
F3E9:0000  56                 push si
F3E9:0001  57                 push di
F3E9:0002  55                 push bp
F3E9:0003  8B EC              mov bp,sp
F3E9:0005  52                 push dx
F3E9:0006  51                 push cx
F3E9:0007  53                 push bx
F3E9:0008  06                 push es
F3E9:0009  1E                 push ds
F3E9:000A  8B 56 0E           mov dx,[bp+0xe]
F3E9:000D  FC                 cld
F3E9:000E  8B CA              mov cx,dx
F3E9:0010  B8 AA AA           mov ax,0xaaaa
F3E9:0013  C4 7E 0A           les di,[bp+0xa]
F3E9:0016  F3 AB              rep stosw
F3E9:0018  8B CA              mov cx,dx
F3E9:001A  BB CC CC           mov bx,0xcccc
F3E9:001D  C4 7E 0A           les di,[bp+0xa]
F3E9:0020  AF                 scasw
F3E9:0021  75 3F              jnz 0x62
F3E9:0023  26 89 5D FE        mov [es:di-0x2],bx
F3E9:0027  E2 F7              loop 0x20
F3E9:0029  8B C3              mov ax,bx
F3E9:002B  8B CA              mov cx,dx
F3E9:002D  BB 55 55           mov bx,0x5555
F3E9:0030  C4 7E 0A           les di,[bp+0xa]
F3E9:0033  AF                 scasw
F3E9:0034  75 2C              jnz 0x62
F3E9:0036  26 89 5D FE        mov [es:di-0x2],bx
F3E9:003A  E2 F7              loop 0x33
F3E9:003C  8B C3              mov ax,bx
F3E9:003E  8B CA              mov cx,dx
F3E9:0040  BB 00 10           mov bx,0x1000
F3E9:0043  C4 7E 0A           les di,[bp+0xa]
F3E9:0046  AF                 scasw
F3E9:0047  75 19              jnz 0x62
F3E9:0049  26 89 5D FE        mov [es:di-0x2],bx
F3E9:004D  E2 F7              loop 0x46
F3E9:004F  83 EF 02           sub di,byte +0x2
F3E9:0052  C5 76 10           lds si,[bp+0x10]
F3E9:0055  C7 44 05 55 55     mov word [si+0x5],0x5555
F3E9:005A  C7 44 09 55 55     mov word [si+0x9],0x5555
F3E9:005F  EB 10              jmp short 0x71
F3E9:0061  90                 nop
F3E9:0062  83 EF 02           sub di,byte +0x2
F3E9:0065  C5 76 10           lds si,[bp+0x10]
F3E9:0068  89 44 05           mov [si+0x5],ax
F3E9:006B  26 8B 1D           mov bx,[es:di]
F3E9:006E  89 5C 09           mov [si+0x9],bx
F3E9:0071  B8 00 00           mov ax,0x0
F3E9:0074  8C C2              mov dx,es
F3E9:0076  B9 04 00           mov cx,0x4
F3E9:0079  D1 E2              shl dx,1
F3E9:007B  D1 D0              rcl ax,1
F3E9:007D  E2 FA              loop 0x79
F3E9:007F  03 D7              add dx,di
F3E9:0081  15 00 00           adc ax,0x0
F3E9:0084  89 54 01           mov [si+0x1],dx
F3E9:0087  89 44 03           mov [si+0x3],ax
F3E9:008A  1F                 pop ds
F3E9:008B  07                 pop es
F3E9:008C  5B                 pop bx
F3E9:008D  59                 pop cx
F3E9:008E  5A                 pop dx
F3E9:008F  8B E5              mov sp,bp
F3E9:0091  5D                 pop bp
F3E9:0092  5F                 pop di
F3E9:0093  5E                 pop si
F3E9:0094  CB                 retf
F3E9:0095  FF                 .byte 0xff
F3E9:0096  FF                 .byte 0xff
F3E9:0097  FF                 .byte 0xff
F3E9:0098  FF                 .byte 0xff
F3E9:0099  FF                 .byte 0xff
F3E9:009A  FF                 .byte 0xff
F3E9:009B  FF                 .byte 0xff
F3E9:009C  FF                 .byte 0xff
F3E9:009D  FF                 .byte 0xff
F3E9:009E  FF                 .byte 0xff
F3E9:009F  FF                 .byte 0xff

; =============================================================================
; 6. Fast 10-Byte Struct Copy Helper (CS=0xF3F3:0000..002F)
; =============================================================================
; --- struct_copy_10 (F3F3:0000) — Compiler helper: far struct copy ---
F3F3:0000  56                 push si
F3F3:0001  57                 push di
F3F3:0002  1E                 push ds
F3F3:0003  55                 push bp
F3F3:0004  8B EC              mov bp,sp
F3F3:0006  8B 4E 14           mov cx,[bp+0x14]
F3F3:0009  E3 09              jcxz 0x14
F3F3:000B  C5 76 10           lds si,[bp+0x10]
F3F3:000E  C4 7E 0C           les di,[bp+0xc]
F3F3:0011  FC                 cld
F3F3:0012  F3 A4              rep movsb
F3F3:0014  8B 46 0C           mov ax,[bp+0xc]
F3F3:0017  8B 56 0E           mov dx,[bp+0xe]
F3F3:001A  8B E5              mov sp,bp
F3F3:001C  5D                 pop bp
F3F3:001D  1F                 pop ds
F3F3:001E  5F                 pop di
F3F3:001F  5E                 pop si
F3F3:0020  CB                 retf
F3F3:0021  FF                 .byte 0xff
F3F3:0022  FF                 .byte 0xff
F3F3:0023  FF                 .byte 0xff
F3F3:0024  FF                 .byte 0xff
F3F3:0025  FF                 .byte 0xff
F3F3:0026  FF                 .byte 0xff
F3F3:0027  FF                 .byte 0xff
F3F3:0028  FF                 .byte 0xff
F3F3:0029  FF                 .byte 0xff
F3F3:002A  FF                 .byte 0xff
F3F3:002B  FF                 .byte 0xff
F3F3:002C  FF                 .byte 0xff
F3F3:002D  FF                 .byte 0xff
F3F3:002E  FF                 .byte 0xff
F3F3:002F  FF                 .byte 0xff

; =============================================================================
; 7. Diagnostic Low-Level I/O & Port Poll Stubs (CS=0xF3F6:0000..0183)
; =============================================================================
; --- diag_asm_stub_0000   (F3F6:0000) ---
F3F6:0000  56                 push si
F3F6:0001  57                 push di
F3F6:0002  55                 push bp
F3F6:0003  8B EC              mov bp,sp
F3F6:0005  2B C0              sub ax,ax
F3F6:0007  B9 FF FF           mov cx,0xffff
F3F6:000A  C4 7E 0A           les di,[bp+0xa]
F3F6:000D  FC                 cld
F3F6:000E  F2 AE              repne scasb
F3F6:0010  4F                 dec di
F3F6:0011  C5 76 0E           lds si,[bp+0xe]
F3F6:0014  3A 04              cmp al,[si]
F3F6:0016  A4                 movsb
F3F6:0017  75 FB              jnz 0x14
F3F6:0019  8C C2              mov dx,es
F3F6:001B  8B 46 0A           mov ax,[bp+0xa]
F3F6:001E  8B E5              mov sp,bp
F3F6:0020  5D                 pop bp
F3F6:0021  5F                 pop di
F3F6:0022  5E                 pop si
F3F6:0023  CB                 retf
; --- diag_asm_stub_0024   (F3F6:0024) ---
F3F6:0024  56                 push si
F3F6:0025  57                 push di
F3F6:0026  55                 push bp
F3F6:0027  8B EC              mov bp,sp
F3F6:0029  2B C0              sub ax,ax
F3F6:002B  B9 FF FF           mov cx,0xffff
F3F6:002E  C4 7E 0A           les di,[bp+0xa]
F3F6:0031  FC                 cld
F3F6:0032  F2 AE              repne scasb
F3F6:0034  4F                 dec di
F3F6:0035  C5 76 0E           lds si,[bp+0xe]
F3F6:0038  8B 4E 12           mov cx,[bp+0x12]
F3F6:003B  E3 08              jcxz 0x45
F3F6:003D  3A 04              cmp al,[si]
F3F6:003F  A4                 movsb
F3F6:0040  E0 FB              loopne 0x3d
F3F6:0042  26 88 05           mov [es:di],al
F3F6:0045  8C C2              mov dx,es
F3F6:0047  8B 46 0A           mov ax,[bp+0xa]
F3F6:004A  8B E5              mov sp,bp
F3F6:004C  5D                 pop bp
F3F6:004D  5F                 pop di
F3F6:004E  5E                 pop si
F3F6:004F  CB                 retf
; --- diag_asm_stub_0050   (F3F6:0050) ---
F3F6:0050  56                 push si
F3F6:0051  57                 push di
F3F6:0052  55                 push bp
F3F6:0053  8B EC              mov bp,sp
F3F6:0055  B9 FF FF           mov cx,0xffff
F3F6:0058  C5 76 0E           lds si,[bp+0xe]
F3F6:005B  C4 7E 0A           les di,[bp+0xa]
F3F6:005E  2B C0              sub ax,ax
F3F6:0060  FC                 cld
F3F6:0061  26 3A 05           cmp al,[es:di]
F3F6:0064  74 05              jz 0x6b
F3F6:0066  A6                 cmpsb
F3F6:0067  E1 F8              loope 0x61
F3F6:0069  4E                 dec si
F3F6:006A  4F                 dec di
F3F6:006B  26 8A 05           mov al,[es:di]
F3F6:006E  2A 04              sub al,[si]
F3F6:0070  98                 cbw
F3F6:0071  8B E5              mov sp,bp
F3F6:0073  5D                 pop bp
F3F6:0074  5F                 pop di
F3F6:0075  5E                 pop si
F3F6:0076  CB                 retf
; --- diag_asm_stub_0077   (F3F6:0077) ---
F3F6:0077  56                 push si
F3F6:0078  57                 push di
F3F6:0079  55                 push bp
F3F6:007A  8B EC              mov bp,sp
F3F6:007C  C5 76 0E           lds si,[bp+0xe]
F3F6:007F  C4 7E 0A           les di,[bp+0xa]
F3F6:0082  2B C0              sub ax,ax
F3F6:0084  8B 4E 12           mov cx,[bp+0x12]
F3F6:0087  FC                 cld
F3F6:0088  E3 10              jcxz 0x9a
F3F6:008A  26 3A 05           cmp al,[es:di]
F3F6:008D  74 05              jz 0x94
F3F6:008F  A6                 cmpsb
F3F6:0090  E1 F8              loope 0x8a
F3F6:0092  4E                 dec si
F3F6:0093  4F                 dec di
F3F6:0094  26 8A 05           mov al,[es:di]
F3F6:0097  2A 04              sub al,[si]
F3F6:0099  98                 cbw
F3F6:009A  8B E5              mov sp,bp
F3F6:009C  5D                 pop bp
F3F6:009D  5F                 pop di
F3F6:009E  5E                 pop si
F3F6:009F  CB                 retf
; --- diag_asm_status_poll (F3F6:00A0) — Poll IBCS status port ---
F3F6:00A0  56                 push si
F3F6:00A1  57                 push di
F3F6:00A2  55                 push bp
F3F6:00A3  8B EC              mov bp,sp
F3F6:00A5  B9 FF FF           mov cx,0xffff
F3F6:00A8  2B C0              sub ax,ax
F3F6:00AA  C5 76 0E           lds si,[bp+0xe]
F3F6:00AD  C4 7E 0A           les di,[bp+0xa]
F3F6:00B0  FC                 cld
F3F6:00B1  3A 04              cmp al,[si]
F3F6:00B3  A4                 movsb
F3F6:00B4  E0 FB              loopne 0xb1
F3F6:00B6  8C C2              mov dx,es
F3F6:00B8  8B 46 0A           mov ax,[bp+0xa]
F3F6:00BB  8B E5              mov sp,bp
F3F6:00BD  5D                 pop bp
F3F6:00BE  5F                 pop di
F3F6:00BF  5E                 pop si
F3F6:00C0  CB                 retf
; --- diag_asm_stub_00c1   (F3F6:00C1) ---
F3F6:00C1  56                 push si
F3F6:00C2  57                 push di
F3F6:00C3  55                 push bp
F3F6:00C4  8B EC              mov bp,sp
F3F6:00C6  2B C0              sub ax,ax
F3F6:00C8  C5 76 0E           lds si,[bp+0xe]
F3F6:00CB  C4 7E 0A           les di,[bp+0xa]
F3F6:00CE  8B 4E 12           mov cx,[bp+0x12]
F3F6:00D1  FC                 cld
F3F6:00D2  E3 07              jcxz 0xdb
F3F6:00D4  3A 04              cmp al,[si]
F3F6:00D6  A4                 movsb
F3F6:00D7  E0 FB              loopne 0xd4
F3F6:00D9  F3 AA              rep stosb
F3F6:00DB  8C C2              mov dx,es
F3F6:00DD  8B 46 0A           mov ax,[bp+0xa]
F3F6:00E0  8B E5              mov sp,bp
F3F6:00E2  5D                 pop bp
F3F6:00E3  5F                 pop di
F3F6:00E4  5E                 pop si
F3F6:00E5  CB                 retf
F3F6:00E6  56                 push si
F3F6:00E7  57                 push di
F3F6:00E8  55                 push bp
F3F6:00E9  8B EC              mov bp,sp
F3F6:00EB  2B C0              sub ax,ax
F3F6:00ED  B9 FF FF           mov cx,0xffff
F3F6:00F0  FC                 cld
F3F6:00F1  C4 7E 0A           les di,[bp+0xa]
F3F6:00F4  F2 AE              repne scasb
F3F6:00F6  4F                 dec di
F3F6:00F7  8B C7              mov ax,di
F3F6:00F9  2B 46 0A           sub ax,[bp+0xa]
F3F6:00FC  8B E5              mov sp,bp
F3F6:00FE  5D                 pop bp
F3F6:00FF  5F                 pop di
F3F6:0100  5E                 pop si
F3F6:0101  CB                 retf
F3F6:0102  56                 push si
F3F6:0103  57                 push di
F3F6:0104  55                 push bp
F3F6:0105  8B EC              mov bp,sp
F3F6:0107  B9 FF FF           mov cx,0xffff
F3F6:010A  C4 7E 0A           les di,[bp+0xa]
F3F6:010D  8B 46 0E           mov ax,[bp+0xe]
F3F6:0110  2A E4              sub ah,ah
F3F6:0112  FC                 cld
F3F6:0113  26 3A 25           cmp ah,[es:di]
F3F6:0116  74 04              jz 0x11c
F3F6:0118  AE                 scasb
F3F6:0119  E0 F8              loopne 0x113
F3F6:011B  4F                 dec di
F3F6:011C  26 3A 05           cmp al,[es:di]
F3F6:011F  75 06              jnz 0x127
F3F6:0121  8B C7              mov ax,di
F3F6:0123  8C C2              mov dx,es
F3F6:0125  EB 04              jmp short 0x12b
F3F6:0127  2B C0              sub ax,ax
F3F6:0129  2B D2              sub dx,dx
F3F6:012B  8B E5              mov sp,bp
F3F6:012D  5D                 pop bp
F3F6:012E  5F                 pop di
F3F6:012F  5E                 pop si
F3F6:0130  CB                 retf
F3F6:0131  56                 push si
F3F6:0132  57                 push di
F3F6:0133  55                 push bp
F3F6:0134  8B EC              mov bp,sp
F3F6:0136  B9 FF FF           mov cx,0xffff
F3F6:0139  2B C0              sub ax,ax
F3F6:013B  C4 7E 0A           les di,[bp+0xa]
F3F6:013E  FC                 cld
F3F6:013F  F2 AE              repne scasb
F3F6:0141  81 E9 FF FF        sub cx,0xffff
F3F6:0145  F7 D9              neg cx
F3F6:0147  8B 46 0E           mov ax,[bp+0xe]
F3F6:014A  4F                 dec di
F3F6:014B  FD                 std
F3F6:014C  F2 AE              repne scasb
F3F6:014E  47                 inc di
F3F6:014F  26 3A 05           cmp al,[es:di]
F3F6:0152  75 06              jnz 0x15a
F3F6:0154  8B C7              mov ax,di
F3F6:0156  8C C2              mov dx,es
F3F6:0158  EB 04              jmp short 0x15e
F3F6:015A  2B C0              sub ax,ax
F3F6:015C  2B D2              sub dx,dx
F3F6:015E  8B E5              mov sp,bp
F3F6:0160  5D                 pop bp
F3F6:0161  5F                 pop di
F3F6:0162  5E                 pop si
F3F6:0163  CB                 retf
F3F6:0164  56                 push si
F3F6:0165  57                 push di
F3F6:0166  55                 push bp
F3F6:0167  8B EC              mov bp,sp
F3F6:0169  C4 7E 0A           les di,[bp+0xa]
F3F6:016C  8A 46 0E           mov al,[bp+0xe]
F3F6:016F  8B 4E 10           mov cx,[bp+0x10]
F3F6:0172  E3 06              jcxz 0x17a
F3F6:0174  FC                 cld
F3F6:0175  F2 AE              repne scasb
F3F6:0177  75 01              jnz 0x17a
F3F6:0179  4F                 dec di
F3F6:017A  8B C7              mov ax,di
F3F6:017C  8C C2              mov dx,es
F3F6:017E  8B E5              mov sp,bp
F3F6:0180  5D                 pop bp
F3F6:0181  5F                 pop di
F3F6:0182  5E                 pop si
F3F6:0183  CB                 retf

