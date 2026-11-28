; =============================================================================
; Tektronix 11801 TBC Operational Firmware — Boot Handoff, Complete 28-Syscall
; Custom 80186 RTOS Kernel (C0F7:0000..085A), and C INT 1Fh Wrappers (C17CB..C1A4F)
; =============================================================================

; --- Lower ROM Entry Stubs at DFFF:0000 (phys 0xDFFF0..0xDFFF9) ---
DFFF:0000  ea0900c1c5       ljmp    0xc5c1:9  ; Cold start operational FW -> C5C1:0009
DFFF:0005  ea4e0177ca       ljmp    0xca77:0x14e  ; Debug/trap entry -> CA77:014E

; --- Operational FW Pre-Kernel Entry & App Init (C5C1:0009..C5C1:00BB) ---
; --- oper_fw_prekernel ---
C5C1:0009  fa               cli  ; Operational Firmware Entry (from DFFF:0000): disable interrupts
C5C1:000A  83c404           add     sp, 4
C5C1:000D  8cd0             mov     ax, ss
C5C1:000F  8ed8             mov     ds, ax
C5C1:0011  8bf4             mov     si, sp
C5C1:0013  b80000           mov     ax, 0
C5C1:0016  8ec0             mov     es, ax
C5C1:0018  2bff             sub     di, di
C5C1:001A  b92600           mov     cx, 0x26  ; Copy 0x26 words of POST handoff params from SS:SP to 0000:0000
C5C1:001D  fc               cld
C5C1:001E  f3a5             rep movswword ptr es:[di], word ptr [si]
C5C1:0020  b81000           mov     ax, 0x10  ; Zero 64 KiB operational data RAM at 0010:0000..100F:FFFF
C5C1:0023  8ec0             mov     es, ax
C5C1:0025  2bff             sub     di, di
C5C1:0027  8bc7             mov     ax, di
C5C1:0029  b90080           mov     cx, 0x8000
C5C1:002C  fc               cld
C5C1:002D  f3ab             rep stoswword ptr es:[di], ax
C5C1:002F  b81010           mov     ax, 0x1010  ; Fill 61 KiB heap/stack at 1010:0000 with 0xFACE guard pattern
C5C1:0032  8ec0             mov     es, ax
C5C1:0034  2bff             sub     di, di
C5C1:0036  b8cefa           mov     ax, 0xface
C5C1:0039  b95877           mov     cx, 0x7758
C5C1:003C  fc               cld
C5C1:003D  f3ab             rep stoswword ptr es:[di], ax
C5C1:003F  ea4800f7c0       ljmp    0xc0f7:0x48  ; Jump to RTOS Kernel Cold Start (C0F7:0048)
C5C1:0044  ec               in      al, dx
C5C1:0045  0006ca9a         add     byte ptr [0x9aca], al
C5C1:0049  b600             mov     dh, 0
C5C1:004B  c1c568           rol     bp, 0x68
C5C1:004E  06               push    es
C5C1:004F  c06a009a         shr     byte ptr [bp + si], 0x9a
C5C1:0053  0900             or      word ptr [bx + si], ax
C5C1:0055  bac5bf           mov     dx, 0xbfc5
C5C1:0058  0000             add     byte ptr [bx + si], al
C5C1:005A  8ec7             mov     es, di
C5C1:005C  2bff             sub     di, di
C5C1:005E  26ff35           push    word ptr es:[di]
C5C1:0061  6a03             push    3
C5C1:0063  83c702           add     di, 2
C5C1:0066  06               push    es
C5C1:0067  57               push    di
C5C1:0068  9a1a01efc5       lcall   0xc5ef, 0x11a
C5C1:006D  83c404           add     sp, 4
C5C1:0070  6a00             push    0
C5C1:0072  6a08             push    8
C5C1:0074  9a0f008bcb       lcall   0xcb8b, 0xf
C5C1:0079  9a070070cb       lcall   0xcb70, 7  ; Arm DMA0 Executive IPC RX ring buffer (CB70:0007)
C5C1:007E  9a1c0077ca       lcall   0xca77, 0x1c  ; Initialize IVT & 80186 PIC (CA77:001C)
C5C1:0083  b81010           mov     ax, 0x1010
C5C1:0086  8ec0             mov     es, ax
C5C1:0088  8bf8             mov     di, ax
C5C1:008A  47               inc     di
C5C1:008B  b8e21e           mov     ax, 0x1ee2
C5C1:008E  2bc7             sub     ax, di
C5C1:0090  26a30000         mov     word ptr es:[0], ax
C5C1:0094  b017             mov     al, 0x17  ; RTOS syscall 0x17 (init dynamic heap at 1010:0000)
C5C1:0096  cd1f             int     0x1f
C5C1:0098  b180             mov     cl, 0x80  ; RTOS syscall 0x01 (create main task CA06:00EC, prio=0x80, stack=0x2F0)
C5C1:009A  baf002           mov     dx, 0x2f0
C5C1:009D  2ec43e4400       les     di, ptr cs:[0x44]
C5C1:00A2  b001             mov     al, 1
C5C1:00A4  cd1f             int     0x1f
C5C1:00A6  9a0200efc5       lcall   0xc5ef, 2
C5C1:00AB  9a4400e5c9       lcall   0xc9e5, 0x44
C5C1:00B0  9a8301efc5       lcall   0xc5ef, 0x183
C5C1:00B5  cb               retf
; --- reload_ds_0010 ---
C5C1:00B6  b81000           mov     ax, 0x10  ; Helper: reload DS = 0x0010
C5C1:00B9  8ed8             mov     ds, ax
C5C1:00BB  cb               retf

; --- RTOS 28-Syscall Dispatch Table (C0F7:0000..C0F7:0047) ---
C0F7:0000  1c90             dw      0x901c  ; count=0x1C (28 syscalls), pad=0x90
C0F7:0002  e700             dw      0x00e7  ; syscall 0x00 (sys_00_tick_advance) -> C0F7:00E7
C0F7:0004  9101             dw      0x0191  ; syscall 0x01 (sys_01_task_create) -> C0F7:0191
C0F7:0006  d001             dw      0x01d0  ; syscall 0x02 (sys_02_task_delete) -> C0F7:01D0
C0F7:0008  f201             dw      0x01f2  ; syscall 0x03 (sys_03_task_suspend) -> C0F7:01F2
C0F7:000A  1f02             dw      0x021f  ; syscall 0x04 (sys_04_sem_create) -> C0F7:021F
C0F7:000C  5402             dw      0x0254  ; syscall 0x05 (sys_05_yield_resched) -> C0F7:0254
C0F7:000E  5802             dw      0x0258  ; syscall 0x06 (sys_06_sem_wait) -> C0F7:0258
C0F7:0010  a402             dw      0x02a4  ; syscall 0x07 (sys_07_sem_signal) -> C0F7:02A4
C0F7:0012  d602             dw      0x02d6  ; syscall 0x08 (sys_08_sem_poll) -> C0F7:02D6
C0F7:0014  fb02             dw      0x02fb  ; syscall 0x09 (sys_09_sleep_ticks) -> C0F7:02FB
C0F7:0016  1b03             dw      0x031b  ; syscall 0x0A (sys_0A_sleep_sec) -> C0F7:031B
C0F7:0018  4403             dw      0x0344  ; syscall 0x0B (sys_0B_sleep_min) -> C0F7:0344
C0F7:001A  6b03             dw      0x036b  ; syscall 0x0C (sys_0C_get_time) -> C0F7:036B
C0F7:001C  8603             dw      0x0386  ; syscall 0x0D (sys_0D_set_time) -> C0F7:0386
C0F7:001E  9503             dw      0x0395  ; syscall 0x0E (sys_0E_queue_create) -> C0F7:0395
C0F7:0020  b203             dw      0x03b2  ; syscall 0x0F (sys_0F_queue_send) -> C0F7:03B2
C0F7:0022  d103             dw      0x03d1  ; syscall 0x10 (sys_10_queue_recv) -> C0F7:03D1
C0F7:0024  e803             dw      0x03e8  ; syscall 0x11 (sys_11_event_wait) -> C0F7:03E8
C0F7:0026  1504             dw      0x0415  ; syscall 0x12 (sys_12_event_signal) -> C0F7:0415
C0F7:0028  3e04             dw      0x043e  ; syscall 0x13 (sys_13_mutex_lock) -> C0F7:043E
C0F7:002A  8c04             dw      0x048c  ; syscall 0x14 (sys_14_mutex_unlock) -> C0F7:048C
C0F7:002C  c404             dw      0x04c4  ; syscall 0x15 (sys_15_mem_alloc) -> C0F7:04C4
C0F7:002E  dc04             dw      0x04dc  ; syscall 0x16 (sys_16_mem_free) -> C0F7:04DC
C0F7:0030  e304             dw      0x04e3  ; syscall 0x17 (sys_17_heap_init) -> C0F7:04E3
C0F7:0032  ea04             dw      0x04ea  ; syscall 0x18 (sys_18_sched_ctrl) -> C0F7:04EA
C0F7:0034  ff07             dw      0x07ff  ; syscall 0x19 (sys_19_get_tcb_stat) -> C0F7:07FF
C0F7:0036  3108             dw      0x0831  ; syscall 0x1A (sys_1A_set_prio) -> C0F7:0831
C0F7:0038  0d03             dw      0x030d  ; syscall 0x1B (sys_1B_delay_cancel) -> C0F7:030D
C0F7:003A  cccc             dw      0xcccc
C0F7:003C  cccc             dw      0xcccc
C0F7:003E  cccc             dw      0xcccc
C0F7:0040  cccc             dw      0xcccc
C0F7:0042  cccc             dw      0xcccc
C0F7:0044  cccc             dw      0xcccc
C0F7:0046  cccc             dw      0xcccc

; --- Complete Custom 80186 RTOS Kernel Code (C0F7:0048..C0F7:085A) ---
; --- rtos_cold_start ---
C0F7:0048  fa               cli  ; Setup kernel stack SS=1EE3:0180, kernel DS=0x0CE5
C0F7:0049  b8e31e           mov     ax, 0x1ee3
C0F7:004C  8ed0             mov     ss, ax
C0F7:004E  bc8001           mov     sp, 0x180
C0F7:0051  b8e50c           mov     ax, 0xce5
C0F7:0054  8ed8             mov     ds, ax
C0F7:0056  8ec0             mov     es, ax
C0F7:0058  33c0             xor     ax, ax
C0F7:005A  8bf8             mov     di, ax
C0F7:005C  fc               cld
C0F7:005D  b91c01           mov     cx, 0x11c  ; Zero 0x11C bytes of kernel TCB/scheduler state at 0CE5:0000
C0F7:0060  f3aa             rep stosbbyte ptr es:[di], al
C0F7:0062  ba0000           mov     dx, 0
C0F7:0065  b90c00           mov     cx, 0xc  ; Link 12 (0x0C) free TCB/queue nodes (16 bytes each)
C0F7:0068  bbfa00           mov     bx, 0xfa
C0F7:006B  b81000           mov     ax, 0x10
C0F7:006E  03d0             add     dx, ax
C0F7:0070  8917             mov     word ptr [bx], dx
C0F7:0072  8bda             mov     bx, dx
C0F7:0074  e2f8             loop    0x6e
C0F7:0076  c6061901ff       mov     byte ptr [0x119], 0xff
C0F7:007B  9a4800c1c5       lcall   0xc5c1, 0x48  ; Call application startup C5C1:0048
C0F7:0080  b8e21e           mov     ax, 0x1ee2
C0F7:0083  8ed8             mov     ds, ax
C0F7:0085  b81800           mov     ax, 0x18
C0F7:0088  a30000           mov     word ptr [0], ax
C0F7:008B  bbe50c           mov     bx, 0xce5
C0F7:008E  8edb             mov     ds, bx
C0F7:0090  bfe31e           mov     di, 0x1ee3
C0F7:0093  e8ec06           call    0x782
C0F7:0096  e9b904           jmp     0x552  ; Enter RTOS scheduler loop (C0F7:0552)
; --- isr_int1f_rtos_syscall ---
C0F7:0099  50               push    ax  ; INT 1Fh Syscall Dispatcher (AL=0x00..0x1B)
C0F7:009A  53               push    bx
C0F7:009B  56               push    si
C0F7:009C  1e               push    ds
C0F7:009D  bbe50c           mov     bx, 0xce5
C0F7:00A0  8edb             mov     ds, bx
C0F7:00A2  55               push    bp
C0F7:00A3  8bec             mov     bp, sp
C0F7:00A5  83ed14           sub     bp, 0x14
C0F7:00A8  7018             jo      0xc2
C0F7:00AA  8ad8             mov     bl, al
C0F7:00AC  2e3a1e0000       cmp     bl, byte ptr cs:[0]
C0F7:00B1  730f             jae     0xc2
C0F7:00B3  32ff             xor     bh, bh
C0F7:00B5  d1e3             shl     bx, 1
C0F7:00B7  2eff970200       call    word ptr cs:[bx + 2]
C0F7:00BC  5d               pop     bp
C0F7:00BD  1f               pop     ds
C0F7:00BE  5e               pop     si
C0F7:00BF  5b               pop     bx
C0F7:00C0  58               pop     ax
C0F7:00C1  cf               iret
C0F7:00C2  c6461cff         mov     byte ptr [bp + 0x1c], 0xff
C0F7:00C6  ebf4             jmp     0xbc
; --- isr_timer2_rtos_tick ---
C0F7:00C8  50               push    ax  ; Timer 2 100 Hz (10 ms) System Tick ISR
C0F7:00C9  53               push    bx
C0F7:00CA  56               push    si
C0F7:00CB  1e               push    ds
C0F7:00CC  bbe50c           mov     bx, 0xce5
C0F7:00CF  8edb             mov     ds, bx
C0F7:00D1  55               push    bp
C0F7:00D2  8bec             mov     bp, sp
C0F7:00D4  83ed14           sub     bp, 0x14
C0F7:00D7  7008             jo      0xe1
C0F7:00D9  9ae70377ca       lcall   0xca77, 0x3e7
C0F7:00DE  e80600           call    0xe7
C0F7:00E1  5d               pop     bp
C0F7:00E2  1f               pop     ds
C0F7:00E3  5e               pop     si
C0F7:00E4  5b               pop     bx
C0F7:00E5  58               pop     ax
C0F7:00E6  cf               iret
; --- syscall 0x00: sys_00_tick_advance ---
C0F7:00E7  bb0e01           mov     bx, 0x10e
C0F7:00EA  8a07             mov     al, byte ptr [bx]
C0F7:00EC  fec0             inc     al
C0F7:00EE  8807             mov     byte ptr [bx], al
C0F7:00F0  3c01             cmp     al, 1
C0F7:00F2  727b             jb      0x16f
C0F7:00F4  c60700           mov     byte ptr [bx], 0
C0F7:00F7  befe00           mov     si, 0xfe
C0F7:00FA  e81a05           call    0x617
C0F7:00FD  8a4701           mov     al, byte ptr [bx + 1]
C0F7:0100  fec0             inc     al
C0F7:0102  884701           mov     byte ptr [bx + 1], al
C0F7:0105  3c64             cmp     al, 0x64
C0F7:0107  7248             jb      0x151
C0F7:0109  c6470100         mov     byte ptr [bx + 1], 0
C0F7:010D  be0001           mov     si, 0x100
C0F7:0110  e80405           call    0x617
C0F7:0113  8a4702           mov     al, byte ptr [bx + 2]
C0F7:0116  fec0             inc     al
C0F7:0118  884702           mov     byte ptr [bx + 2], al
C0F7:011B  3c3c             cmp     al, 0x3c
C0F7:011D  7232             jb      0x151
C0F7:011F  c6470200         mov     byte ptr [bx + 2], 0
C0F7:0123  be0201           mov     si, 0x102
C0F7:0126  e8ee04           call    0x617
C0F7:0129  8a4703           mov     al, byte ptr [bx + 3]
C0F7:012C  fec0             inc     al
C0F7:012E  884703           mov     byte ptr [bx + 3], al
C0F7:0131  83470601         add     word ptr [bx + 6], 1
C0F7:0135  83570800         adc     word ptr [bx + 8], 0
C0F7:0139  3c3c             cmp     al, 0x3c
C0F7:013B  7214             jb      0x151
C0F7:013D  c6470300         mov     byte ptr [bx + 3], 0
C0F7:0141  8a4704           mov     al, byte ptr [bx + 4]
C0F7:0144  fec0             inc     al
C0F7:0146  884704           mov     byte ptr [bx + 4], al
C0F7:0149  3c18             cmp     al, 0x18
C0F7:014B  7204             jb      0x151
C0F7:014D  c6470400         mov     byte ptr [bx + 4], 0
C0F7:0151  803e190100       cmp     byte ptr [0x119], 0
C0F7:0156  7517             jne     0x16f
C0F7:0158  8b1efc00         mov     bx, word ptr [0xfc]
C0F7:015C  0bdb             or      bx, bx
C0F7:015E  740f             je      0x16f
C0F7:0160  8a470a           mov     al, byte ptr [bx + 0xa]
C0F7:0163  8b1e1a01         mov     bx, word ptr [0x11a]
C0F7:0167  3a470a           cmp     al, byte ptr [bx + 0xa]
C0F7:016A  7203             jb      0x16f
C0F7:016C  e8b803           call    0x527
C0F7:016F  c3               ret
C0F7:0170  b8e50c           mov     ax, 0xce5
C0F7:0173  8ed8             mov     ds, ax
C0F7:0175  8b1efc00         mov     bx, word ptr [0xfc]
C0F7:0179  0bdb             or      bx, bx
C0F7:017B  7501             jne     0x17e
C0F7:017D  cb               retf
C0F7:017E  8a470a           mov     al, byte ptr [bx + 0xa]
C0F7:0181  8b1e1a01         mov     bx, word ptr [0x11a]
C0F7:0185  3a470a           cmp     al, byte ptr [bx + 0xa]
C0F7:0188  7706             ja      0x190
C0F7:018A  bb0000           mov     bx, 0
C0F7:018D  0bdb             or      bx, bx
C0F7:018F  cb               retf
C0F7:0190  cb               retf
; --- syscall 0x01: sys_01_task_create ---
C0F7:0191  8b1efa00         mov     bx, word ptr [0xfa]
C0F7:0195  83fb00           cmp     bx, 0
C0F7:0198  7430             je      0x1ca
C0F7:019A  51               push    cx
C0F7:019B  57               push    di
C0F7:019C  83c22f           add     dx, 0x2f
C0F7:019F  81e2f0ff         and     dx, 0xfff0
C0F7:01A3  8bca             mov     cx, dx
C0F7:01A5  e87405           call    0x71c
C0F7:01A8  0ac0             or      al, al
C0F7:01AA  8bc7             mov     ax, di
C0F7:01AC  5f               pop     di
C0F7:01AD  59               pop     cx
C0F7:01AE  751a             jne     0x1ca
C0F7:01B0  894708           mov     word ptr [bx + 8], ax
C0F7:01B3  8b07             mov     ax, word ptr [bx]
C0F7:01B5  a3fa00           mov     word ptr [0xfa], ax
C0F7:01B8  897f02           mov     word ptr [bx + 2], di
C0F7:01BB  8c4704           mov     word ptr [bx + 4], es
C0F7:01BE  884f0a           mov     byte ptr [bx + 0xa], cl
C0F7:01C1  b002             mov     al, 2
C0F7:01C3  e87404           call    0x63a
C0F7:01C6  32c0             xor     al, al
C0F7:01C8  eb02             jmp     0x1cc
C0F7:01CA  b0ff             mov     al, 0xff
C0F7:01CC  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:01CF  c3               ret
; --- syscall 0x02: sys_02_task_delete ---
C0F7:01D0  80f900           cmp     cl, 0
C0F7:01D3  7417             je      0x1ec
C0F7:01D5  80f90c           cmp     cl, 0xc
C0F7:01D8  7712             ja      0x1ec
C0F7:01DA  3a0e1801         cmp     cl, byte ptr [0x118]
C0F7:01DE  7503             jne     0x1e3
C0F7:01E0  e9d003           jmp     0x5b3
C0F7:01E3  8ac1             mov     al, cl
C0F7:01E5  e8e003           call    0x5c8
C0F7:01E8  32c0             xor     al, al
C0F7:01EA  eb02             jmp     0x1ee
C0F7:01EC  b0ff             mov     al, 0xff
C0F7:01EE  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:01F1  c3               ret
; --- syscall 0x03: sys_03_task_suspend ---
C0F7:01F2  80f900           cmp     cl, 0
C0F7:01F5  7422             je      0x219
C0F7:01F7  80f90c           cmp     cl, 0xc
C0F7:01FA  771d             ja      0x219
C0F7:01FC  8ad9             mov     bl, cl
C0F7:01FE  e8cc04           call    0x6cd
C0F7:0201  886f0a           mov     byte ptr [bx + 0xa], ch
C0F7:0204  3a0e1801         cmp     cl, byte ptr [0x118]
C0F7:0208  740b             je      0x215
C0F7:020A  8ac1             mov     al, cl
C0F7:020C  e89904           call    0x6a8
C0F7:020F  8a470b           mov     al, byte ptr [bx + 0xb]
C0F7:0212  e82504           call    0x63a
C0F7:0215  32c0             xor     al, al
C0F7:0217  eb02             jmp     0x21b
C0F7:0219  b0ff             mov     al, 0xff
C0F7:021B  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:021E  c3               ret
; --- syscall 0x04: sys_04_sem_create ---
C0F7:021F  8cc3             mov     bx, es
C0F7:0221  83fb00           cmp     bx, 0
C0F7:0224  750a             jne     0x230
C0F7:0226  83ff00           cmp     di, 0
C0F7:0229  7505             jne     0x230
C0F7:022B  a01801           mov     al, byte ptr [0x118]
C0F7:022E  eb20             jmp     0x250
C0F7:0230  b001             mov     al, 1
C0F7:0232  be1000           mov     si, 0x10
C0F7:0235  807c0b00         cmp     byte ptr [si + 0xb], 0
C0F7:0239  740a             je      0x245
C0F7:023B  397c02           cmp     word ptr [si + 2], di
C0F7:023E  7505             jne     0x245
C0F7:0240  395c04           cmp     word ptr [si + 4], bx
C0F7:0243  740b             je      0x250
C0F7:0245  83c610           add     si, 0x10
C0F7:0248  fec0             inc     al
C0F7:024A  3c0c             cmp     al, 0xc
C0F7:024C  76e7             jbe     0x235
C0F7:024E  b0ff             mov     al, 0xff
C0F7:0250  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:0253  c3               ret
; --- syscall 0x05: sys_05_yield_resched ---
C0F7:0254  e8d002           call    0x527
C0F7:0257  c3               ret
; --- syscall 0x06: sys_06_sem_wait ---
C0F7:0258  80f900           cmp     cl, 0
C0F7:025B  7441             je      0x29e
C0F7:025D  80f90c           cmp     cl, 0xc
C0F7:0260  773c             ja      0x29e
C0F7:0262  8ad9             mov     bl, cl
C0F7:0264  e86604           call    0x6cd
C0F7:0267  807f0b02         cmp     byte ptr [bx + 0xb], 2
C0F7:026B  7531             jne     0x29e
C0F7:026D  8ac1             mov     al, cl
C0F7:026F  e83604           call    0x6a8
C0F7:0272  80fd01           cmp     ch, 1
C0F7:0275  7504             jne     0x27b
C0F7:0277  b004             mov     al, 4
C0F7:0279  eb10             jmp     0x28b
C0F7:027B  80fd02           cmp     ch, 2
C0F7:027E  7504             jne     0x284
C0F7:0280  b006             mov     al, 6
C0F7:0282  eb07             jmp     0x28b
C0F7:0284  80fd03           cmp     ch, 3
C0F7:0287  7515             jne     0x29e
C0F7:0289  b008             mov     al, 8
C0F7:028B  89570c           mov     word ptr [bx + 0xc], dx
C0F7:028E  e8a903           call    0x63a
C0F7:0291  3a0e1801         cmp     cl, byte ptr [0x118]
C0F7:0295  7503             jne     0x29a
C0F7:0297  e88d02           call    0x527
C0F7:029A  32c0             xor     al, al
C0F7:029C  eb02             jmp     0x2a0
C0F7:029E  b0ff             mov     al, 0xff
C0F7:02A0  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:02A3  c3               ret
; --- syscall 0x07: sys_07_sem_signal ---
C0F7:02A4  80f900           cmp     cl, 0
C0F7:02A7  7427             je      0x2d0
C0F7:02A9  80f90c           cmp     cl, 0xc
C0F7:02AC  7722             ja      0x2d0
C0F7:02AE  8ad9             mov     bl, cl
C0F7:02B0  e81a04           call    0x6cd
C0F7:02B3  8a470b           mov     al, byte ptr [bx + 0xb]
C0F7:02B6  3c04             cmp     al, 4
C0F7:02B8  7408             je      0x2c2
C0F7:02BA  3c06             cmp     al, 6
C0F7:02BC  7404             je      0x2c2
C0F7:02BE  3c08             cmp     al, 8
C0F7:02C0  750e             jne     0x2d0
C0F7:02C2  8ac1             mov     al, cl
C0F7:02C4  e8e103           call    0x6a8
C0F7:02C7  b002             mov     al, 2
C0F7:02C9  e86e03           call    0x63a
C0F7:02CC  32c0             xor     al, al
C0F7:02CE  eb02             jmp     0x2d2
C0F7:02D0  b0ff             mov     al, 0xff
C0F7:02D2  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:02D5  c3               ret
; --- syscall 0x08: sys_08_sem_poll ---
C0F7:02D6  80f93c           cmp     cl, 0x3c
C0F7:02D9  731a             jae     0x2f5
C0F7:02DB  80fd3c           cmp     ch, 0x3c
C0F7:02DE  7315             jae     0x2f5
C0F7:02E0  80fa18           cmp     dl, 0x18
C0F7:02E3  7310             jae     0x2f5
C0F7:02E5  880e1001         mov     byte ptr [0x110], cl
C0F7:02E9  882e1101         mov     byte ptr [0x111], ch
C0F7:02ED  88161201         mov     byte ptr [0x112], dl
C0F7:02F1  32c0             xor     al, al
C0F7:02F3  eb02             jmp     0x2f7
C0F7:02F5  b0ff             mov     al, 0xff
C0F7:02F7  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:02FA  c3               ret
; --- syscall 0x09: sys_09_sleep_ticks ---
C0F7:02FB  8a0e1001         mov     cl, byte ptr [0x110]
C0F7:02FF  8a2e1101         mov     ch, byte ptr [0x111]
C0F7:0303  8a161201         mov     dl, byte ptr [0x112]
C0F7:0307  32c0             xor     al, al
C0F7:0309  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:030C  c3               ret
; --- syscall 0x1B: sys_1B_delay_cancel ---
C0F7:030D  8b0e1401         mov     cx, word ptr [0x114]
C0F7:0311  8b161601         mov     dx, word ptr [0x116]
C0F7:0315  32c0             xor     al, al
C0F7:0317  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:031A  c3               ret
; --- syscall 0x0A: sys_0A_sleep_sec ---
C0F7:031B  8ac1             mov     al, cl
C0F7:031D  e8b303           call    0x6d3
C0F7:0320  3c00             cmp     al, 0
C0F7:0322  7515             jne     0x339
C0F7:0324  8a07             mov     al, byte ptr [bx]
C0F7:0326  3c00             cmp     al, 0
C0F7:0328  7408             je      0x332
C0F7:032A  3a061801         cmp     al, byte ptr [0x118]
C0F7:032E  740f             je      0x33f
C0F7:0330  eb07             jmp     0x339
C0F7:0332  a01801           mov     al, byte ptr [0x118]
C0F7:0335  8807             mov     byte ptr [bx], al
C0F7:0337  32c0             xor     al, al
C0F7:0339  32e4             xor     ah, ah
C0F7:033B  89461c           mov     word ptr [bp + 0x1c], ax
C0F7:033E  c3               ret
C0F7:033F  b80001           mov     ax, 0x100
C0F7:0342  ebf7             jmp     0x33b
; --- syscall 0x0B: sys_0B_sleep_min ---
C0F7:0344  8ac1             mov     al, cl
C0F7:0346  e88a03           call    0x6d3
C0F7:0349  3c00             cmp     al, 0
C0F7:034B  75ec             jne     0x339
C0F7:034D  8a07             mov     al, byte ptr [bx]
C0F7:034F  3c00             cmp     al, 0
C0F7:0351  74df             je      0x332
C0F7:0353  8a1e1801         mov     bl, byte ptr [0x118]
C0F7:0357  3ad8             cmp     bl, al
C0F7:0359  74e4             je      0x33f
C0F7:035B  e86f03           call    0x6cd
C0F7:035E  884f0c           mov     byte ptr [bx + 0xc], cl
C0F7:0361  b00e             mov     al, 0xe
C0F7:0363  e8d402           call    0x63a
C0F7:0366  e8be01           call    0x527
C0F7:0369  ebcc             jmp     0x337
; --- syscall 0x0C: sys_0C_get_time ---
C0F7:036B  8ac1             mov     al, cl
C0F7:036D  e86303           call    0x6d3
C0F7:0370  3c00             cmp     al, 0
C0F7:0372  750e             jne     0x382
C0F7:0374  53               push    bx
C0F7:0375  8ac1             mov     al, cl
C0F7:0377  be0801           mov     si, 0x108
C0F7:037A  e8ea02           call    0x667
C0F7:037D  5b               pop     bx
C0F7:037E  8807             mov     byte ptr [bx], al
C0F7:0380  32c0             xor     al, al
C0F7:0382  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:0385  c3               ret
; --- syscall 0x0D: sys_0D_set_time ---
C0F7:0386  8ac1             mov     al, cl
C0F7:0388  e84803           call    0x6d3
C0F7:038B  3c00             cmp     al, 0
C0F7:038D  7502             jne     0x391
C0F7:038F  8a07             mov     al, byte ptr [bx]
C0F7:0391  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:0394  c3               ret
; --- syscall 0x0E: sys_0E_queue_create ---
C0F7:0395  8ac1             mov     al, cl
C0F7:0397  e84b03           call    0x6e5
C0F7:039A  3c00             cmp     al, 0
C0F7:039C  740e             je      0x3ac
C0F7:039E  0807             or      byte ptr [bx], al
C0F7:03A0  8ac1             mov     al, cl
C0F7:03A2  be0601           mov     si, 0x106
C0F7:03A5  e8e002           call    0x688
C0F7:03A8  32c0             xor     al, al
C0F7:03AA  eb02             jmp     0x3ae
C0F7:03AC  b0ff             mov     al, 0xff
C0F7:03AE  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:03B1  c3               ret
; --- syscall 0x0F: sys_0F_queue_send ---
C0F7:03B2  8ac1             mov     al, cl
C0F7:03B4  e82e03           call    0x6e5
C0F7:03B7  3c00             cmp     al, 0
C0F7:03B9  7410             je      0x3cb
C0F7:03BB  f6d0             not     al
C0F7:03BD  2007             and     byte ptr [bx], al
C0F7:03BF  8ac1             mov     al, cl
C0F7:03C1  be0401           mov     si, 0x104
C0F7:03C4  e8c102           call    0x688
C0F7:03C7  32c0             xor     al, al
C0F7:03C9  eb02             jmp     0x3cd
C0F7:03CB  b0ff             mov     al, 0xff
C0F7:03CD  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:03D0  c3               ret
; --- syscall 0x10: sys_10_queue_recv ---
C0F7:03D1  8ac1             mov     al, cl
C0F7:03D3  e80f03           call    0x6e5
C0F7:03D6  3c00             cmp     al, 0
C0F7:03D8  7408             je      0x3e2
C0F7:03DA  2207             and     al, byte ptr [bx]
C0F7:03DC  7406             je      0x3e4
C0F7:03DE  b001             mov     al, 1
C0F7:03E0  eb02             jmp     0x3e4
C0F7:03E2  b0ff             mov     al, 0xff
C0F7:03E4  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:03E7  c3               ret
; --- syscall 0x11: sys_11_event_wait ---
C0F7:03E8  8ac1             mov     al, cl
C0F7:03EA  e8f802           call    0x6e5
C0F7:03ED  3c00             cmp     al, 0
C0F7:03EF  741e             je      0x40f
C0F7:03F1  2207             and     al, byte ptr [bx]
C0F7:03F3  7404             je      0x3f9
C0F7:03F5  32c0             xor     al, al
C0F7:03F7  eb18             jmp     0x411
C0F7:03F9  8a1e1801         mov     bl, byte ptr [0x118]
C0F7:03FD  e8cd02           call    0x6cd
C0F7:0400  884f0c           mov     byte ptr [bx + 0xc], cl
C0F7:0403  b00c             mov     al, 0xc
C0F7:0405  e83202           call    0x63a
C0F7:0408  e81c01           call    0x527
C0F7:040B  32c0             xor     al, al
C0F7:040D  eb02             jmp     0x411
C0F7:040F  b0ff             mov     al, 0xff
C0F7:0411  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:0414  c3               ret
; --- syscall 0x12: sys_12_event_signal ---
C0F7:0415  8ac1             mov     al, cl
C0F7:0417  e8cb02           call    0x6e5
C0F7:041A  3c00             cmp     al, 0
C0F7:041C  741a             je      0x438
C0F7:041E  2207             and     al, byte ptr [bx]
C0F7:0420  7418             je      0x43a
C0F7:0422  8a1e1801         mov     bl, byte ptr [0x118]
C0F7:0426  e8a402           call    0x6cd
C0F7:0429  884f0c           mov     byte ptr [bx + 0xc], cl
C0F7:042C  b00a             mov     al, 0xa
C0F7:042E  e80902           call    0x63a
C0F7:0431  e8f300           call    0x527
C0F7:0434  32c0             xor     al, al
C0F7:0436  eb02             jmp     0x43a
C0F7:0438  b0ff             mov     al, 0xff
C0F7:043A  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:043D  c3               ret
; --- syscall 0x13: sys_13_mutex_lock ---
C0F7:043E  8ac1             mov     al, cl
C0F7:0440  e8c402           call    0x707
C0F7:0443  3c00             cmp     al, 0
C0F7:0445  7541             jne     0x488
C0F7:0447  06               push    es
C0F7:0448  57               push    di
C0F7:0449  268a4504         mov     al, byte ptr es:[di + 4]
C0F7:044D  c43f             les     di, ptr [bx]
C0F7:044F  8bf7             mov     si, di
C0F7:0451  0b7702           or      si, word ptr [bx + 2]
C0F7:0454  740e             je      0x464
C0F7:0456  26384504         cmp     byte ptr es:[di + 4], al
C0F7:045A  7208             jb      0x464
C0F7:045C  8cc3             mov     bx, es
C0F7:045E  8edb             mov     ds, bx
C0F7:0460  8bdf             mov     bx, di
C0F7:0462  ebe9             jmp     0x44d
C0F7:0464  5f               pop     di
C0F7:0465  07               pop     es
C0F7:0466  8b07             mov     ax, word ptr [bx]
C0F7:0468  268905           mov     word ptr es:[di], ax
C0F7:046B  8b4702           mov     ax, word ptr [bx + 2]
C0F7:046E  26894502         mov     word ptr es:[di + 2], ax
C0F7:0472  893f             mov     word ptr [bx], di
C0F7:0474  8cc0             mov     ax, es
C0F7:0476  894702           mov     word ptr [bx + 2], ax
C0F7:0479  b8e50c           mov     ax, 0xce5
C0F7:047C  8ed8             mov     ds, ax
C0F7:047E  8ac1             mov     al, cl
C0F7:0480  be0a01           mov     si, 0x10a
C0F7:0483  e8e101           call    0x667
C0F7:0486  32c0             xor     al, al
C0F7:0488  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:048B  c3               ret
; --- syscall 0x14: sys_14_mutex_unlock ---
C0F7:048C  8ac1             mov     al, cl
C0F7:048E  e87602           call    0x707
C0F7:0491  3c00             cmp     al, 0
C0F7:0493  752b             jne     0x4c0
C0F7:0495  8b07             mov     ax, word ptr [bx]
C0F7:0497  0b4702           or      ax, word ptr [bx + 2]
C0F7:049A  7514             jne     0x4b0
C0F7:049C  8a1e1801         mov     bl, byte ptr [0x118]
C0F7:04A0  e82a02           call    0x6cd
C0F7:04A3  884f0c           mov     byte ptr [bx + 0xc], cl
C0F7:04A6  b010             mov     al, 0x10
C0F7:04A8  e88f01           call    0x63a
C0F7:04AB  e87900           call    0x527
C0F7:04AE  ebdc             jmp     0x48c
C0F7:04B0  c43f             les     di, ptr [bx]
C0F7:04B2  268b05           mov     ax, word ptr es:[di]
C0F7:04B5  8907             mov     word ptr [bx], ax
C0F7:04B7  268b4502         mov     ax, word ptr es:[di + 2]
C0F7:04BB  894702           mov     word ptr [bx + 2], ax
C0F7:04BE  32c0             xor     al, al
C0F7:04C0  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:04C3  c3               ret
; --- syscall 0x15: sys_15_mem_alloc ---
C0F7:04C4  8ac1             mov     al, cl
C0F7:04C6  e83e02           call    0x707
C0F7:04C9  3c00             cmp     al, 0
C0F7:04CB  750b             jne     0x4d8
C0F7:04CD  8b07             mov     ax, word ptr [bx]
C0F7:04CF  0b4702           or      ax, word ptr [bx + 2]
C0F7:04D2  7404             je      0x4d8
C0F7:04D4  c43f             les     di, ptr [bx]
C0F7:04D6  b001             mov     al, 1
C0F7:04D8  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:04DB  c3               ret
; --- syscall 0x16: sys_16_mem_free ---
C0F7:04DC  e83d02           call    0x71c
C0F7:04DF  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:04E2  c3               ret
; --- syscall 0x17: sys_17_heap_init ---
C0F7:04E3  e89c02           call    0x782
C0F7:04E6  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:04E9  c3               ret
; --- syscall 0x18: sys_18_sched_ctrl ---
C0F7:04EA  33c9             xor     cx, cx
C0F7:04EC  8bd1             mov     dx, cx
C0F7:04EE  8b360200         mov     si, word ptr [2]
C0F7:04F2  56               push    si
C0F7:04F3  8bd9             mov     bx, cx
C0F7:04F5  83fe00           cmp     si, 0
C0F7:04F8  7415             je      0x50f
C0F7:04FA  42               inc     dx
C0F7:04FB  8ede             mov     ds, si
C0F7:04FD  8b3e0000         mov     di, word ptr [0]
C0F7:0501  8b360200         mov     si, word ptr [2]
C0F7:0505  03cf             add     cx, di
C0F7:0507  3bfb             cmp     di, bx
C0F7:0509  72ea             jb      0x4f5
C0F7:050B  8bdf             mov     bx, di
C0F7:050D  ebe6             jmp     0x4f5
C0F7:050F  c6461c00         mov     byte ptr [bp + 0x1c], 0
C0F7:0513  5f               pop     di
C0F7:0514  47               inc     di
C0F7:0515  895e1a           mov     word ptr [bp + 0x1a], bx
C0F7:0518  c3               ret
C0F7:0519  9a490177ca       lcall   0xca77, 0x149
C0F7:051E  fa               cli
C0F7:051F  f4               hlt
C0F7:0520  9a490177ca       lcall   0xca77, 0x149
C0F7:0525  fa               cli
C0F7:0526  f4               hlt
C0F7:0527  36813e2000adde   cmp     word ptr ss:[0x20], 0xdead
C0F7:052E  75e9             jne     0x519
C0F7:0530  8a1e1801         mov     bl, byte ptr [0x118]
C0F7:0534  881e1901         mov     byte ptr [0x119], bl
C0F7:0538  8b1e1a01         mov     bx, word ptr [0x11a]
C0F7:053C  51               push    cx
C0F7:053D  52               push    dx
C0F7:053E  57               push    di
C0F7:053F  06               push    es
C0F7:0540  896706           mov     word ptr [bx + 6], sp
C0F7:0543  8cd0             mov     ax, ss
C0F7:0545  894708           mov     word ptr [bx + 8], ax
C0F7:0548  b002             mov     al, 2
C0F7:054A  38470b           cmp     byte ptr [bx + 0xb], al
C0F7:054D  7503             jne     0x552
C0F7:054F  e8e800           call    0x63a
C0F7:0552  8b1efc00         mov     bx, word ptr [0xfc]
C0F7:0556  0bdb             or      bx, bx
C0F7:0558  74c6             je      0x520
C0F7:055A  8b07             mov     ax, word ptr [bx]
C0F7:055C  a3fc00           mov     word ptr [0xfc], ax
C0F7:055F  8bc3             mov     ax, bx
C0F7:0561  c1e804           shr     ax, 4
C0F7:0564  a21801           mov     byte ptr [0x118], al
C0F7:0567  891e1a01         mov     word ptr [0x11a], bx
C0F7:056B  8b4708           mov     ax, word ptr [bx + 8]
C0F7:056E  837f0600         cmp     word ptr [bx + 6], 0
C0F7:0572  7421             je      0x595
C0F7:0574  8ed0             mov     ss, ax
C0F7:0576  8b6706           mov     sp, word ptr [bx + 6]
C0F7:0579  8bec             mov     bp, sp
C0F7:057B  83ed08           sub     bp, 8
C0F7:057E  807f0a01         cmp     byte ptr [bx + 0xa], 1
C0F7:0582  740a             je      0x58e
C0F7:0584  07               pop     es
C0F7:0585  5f               pop     di
C0F7:0586  5a               pop     dx
C0F7:0587  59               pop     cx
C0F7:0588  c606190100       mov     byte ptr [0x119], 0
C0F7:058D  c3               ret
C0F7:058E  816622fffd       and     word ptr [bp + 0x22], 0xfdff
C0F7:0593  ebef             jmp     0x584
C0F7:0595  8ed0             mov     ss, ax
C0F7:0597  36c7062000adde   mov     word ptr ss:[0x20], 0xdead
C0F7:059E  48               dec     ax
C0F7:059F  8ec0             mov     es, ax
C0F7:05A1  26a10000         mov     ax, word ptr es:[0]
C0F7:05A5  c1e004           shl     ax, 4
C0F7:05A8  8be0             mov     sp, ax
C0F7:05AA  c606190100       mov     byte ptr [0x119], 0
C0F7:05AF  fb               sti
C0F7:05B0  ff5f02           lcall   [bx + 2]
C0F7:05B3  bbe50c           mov     bx, 0xce5
C0F7:05B6  8edb             mov     ds, bx
C0F7:05B8  a01801           mov     al, byte ptr [0x118]
C0F7:05BB  a21901           mov     byte ptr [0x119], al
C0F7:05BE  e80700           call    0x5c8
C0F7:05C1  c606180100       mov     byte ptr [0x118], 0
C0F7:05C6  eb8a             jmp     0x552
C0F7:05C8  51               push    cx
C0F7:05C9  52               push    dx
C0F7:05CA  57               push    di
C0F7:05CB  06               push    es
C0F7:05CC  8ad0             mov     dl, al
C0F7:05CE  e8d700           call    0x6a8
C0F7:05D1  8a470b           mov     al, byte ptr [bx + 0xb]
C0F7:05D4  3c00             cmp     al, 0
C0F7:05D6  743a             je      0x612
C0F7:05D8  8b7f08           mov     di, word ptr [bx + 8]
C0F7:05DB  e8a401           call    0x782
C0F7:05DE  8cd8             mov     ax, ds
C0F7:05E0  8ec0             mov     es, ax
C0F7:05E2  b90e00           mov     cx, 0xe
C0F7:05E5  8d7f02           lea     di, [bx + 2]
C0F7:05E8  32c0             xor     al, al
C0F7:05EA  f3aa             rep stosbbyte ptr es:[di], al
C0F7:05EC  a1fa00           mov     ax, word ptr [0xfa]
C0F7:05EF  8907             mov     word ptr [bx], ax
C0F7:05F1  891efa00         mov     word ptr [0xfa], bx
C0F7:05F5  b90800           mov     cx, 8
C0F7:05F8  bfd200           mov     di, 0xd2
C0F7:05FB  8ac2             mov     al, dl
C0F7:05FD  f2ae             repne scasbal, byte ptr es:[di]
C0F7:05FF  7511             jne     0x612
C0F7:0601  8d852dff         lea     ax, [di - 0xd3]
C0F7:0605  be0801           mov     si, 0x108
C0F7:0608  e85c00           call    0x667
C0F7:060B  8845ff           mov     byte ptr [di - 1], al
C0F7:060E  e302             jcxz    0x612
C0F7:0610  ebe9             jmp     0x5fb
C0F7:0612  07               pop     es
C0F7:0613  5f               pop     di
C0F7:0614  5a               pop     dx
C0F7:0615  59               pop     cx
C0F7:0616  c3               ret
C0F7:0617  53               push    bx
C0F7:0618  833c00           cmp     word ptr [si], 0
C0F7:061B  741b             je      0x638
C0F7:061D  8b1c             mov     bx, word ptr [si]
C0F7:061F  ff4f0c           dec     word ptr [bx + 0xc]
C0F7:0622  750b             jne     0x62f
C0F7:0624  8b07             mov     ax, word ptr [bx]
C0F7:0626  8904             mov     word ptr [si], ax
C0F7:0628  b002             mov     al, 2
C0F7:062A  e80d00           call    0x63a
C0F7:062D  8bde             mov     bx, si
C0F7:062F  833f00           cmp     word ptr [bx], 0
C0F7:0632  7404             je      0x638
C0F7:0634  8bf3             mov     si, bx
C0F7:0636  ebe5             jmp     0x61d
C0F7:0638  5b               pop     bx
C0F7:0639  c3               ret
C0F7:063A  56               push    si
C0F7:063B  57               push    di
C0F7:063C  88470b           mov     byte ptr [bx + 0xb], al
C0F7:063F  8bfb             mov     di, bx
C0F7:0641  8ad8             mov     bl, al
C0F7:0643  32ff             xor     bh, bh
C0F7:0645  81c3fa00         add     bx, 0xfa
C0F7:0649  8a450a           mov     al, byte ptr [di + 0xa]
C0F7:064C  833f00           cmp     word ptr [bx], 0
C0F7:064F  740b             je      0x65c
C0F7:0651  8b37             mov     si, word ptr [bx]
C0F7:0653  38440a           cmp     byte ptr [si + 0xa], al
C0F7:0656  7204             jb      0x65c
C0F7:0658  8bde             mov     bx, si
C0F7:065A  ebf0             jmp     0x64c
C0F7:065C  8bf7             mov     si, di
C0F7:065E  8737             xchg    word ptr [bx], si
C0F7:0660  8935             mov     word ptr [di], si
C0F7:0662  32c0             xor     al, al
C0F7:0664  5f               pop     di
C0F7:0665  5e               pop     si
C0F7:0666  c3               ret
C0F7:0667  8b1c             mov     bx, word ptr [si]
C0F7:0669  83fb00           cmp     bx, 0
C0F7:066C  7414             je      0x682
C0F7:066E  38470c           cmp     byte ptr [bx + 0xc], al
C0F7:0671  7404             je      0x677
C0F7:0673  8bf3             mov     si, bx
C0F7:0675  ebf0             jmp     0x667
C0F7:0677  8b07             mov     ax, word ptr [bx]
C0F7:0679  8904             mov     word ptr [si], ax
C0F7:067B  b002             mov     al, 2
C0F7:067D  e8baff           call    0x63a
C0F7:0680  8b1f             mov     bx, word ptr [bx]
C0F7:0682  8bc3             mov     ax, bx
C0F7:0684  c1e804           shr     ax, 4
C0F7:0687  c3               ret
C0F7:0688  8b1c             mov     bx, word ptr [si]
C0F7:068A  83fb00           cmp     bx, 0
C0F7:068D  7418             je      0x6a7
C0F7:068F  38470c           cmp     byte ptr [bx + 0xc], al
C0F7:0692  7404             je      0x698
C0F7:0694  8bf3             mov     si, bx
C0F7:0696  ebf0             jmp     0x688
C0F7:0698  50               push    ax
C0F7:0699  56               push    si
C0F7:069A  8b07             mov     ax, word ptr [bx]
C0F7:069C  8904             mov     word ptr [si], ax
C0F7:069E  b002             mov     al, 2
C0F7:06A0  e897ff           call    0x63a
C0F7:06A3  5e               pop     si
C0F7:06A4  58               pop     ax
C0F7:06A5  ebe1             jmp     0x688
C0F7:06A7  c3               ret
C0F7:06A8  8ad8             mov     bl, al
C0F7:06AA  e82000           call    0x6cd
C0F7:06AD  8a470b           mov     al, byte ptr [bx + 0xb]
C0F7:06B0  3c00             cmp     al, 0
C0F7:06B2  7418             je      0x6cc
C0F7:06B4  befa00           mov     si, 0xfa
C0F7:06B7  32e4             xor     ah, ah
C0F7:06B9  03f0             add     si, ax
C0F7:06BB  3b1c             cmp     bx, word ptr [si]
C0F7:06BD  7409             je      0x6c8
C0F7:06BF  8b34             mov     si, word ptr [si]
C0F7:06C1  83fe00           cmp     si, 0
C0F7:06C4  7406             je      0x6cc
C0F7:06C6  ebf3             jmp     0x6bb
C0F7:06C8  8b07             mov     ax, word ptr [bx]
C0F7:06CA  8904             mov     word ptr [si], ax
C0F7:06CC  c3               ret
C0F7:06CD  32ff             xor     bh, bh
C0F7:06CF  c1e304           shl     bx, 4
C0F7:06D2  c3               ret
C0F7:06D3  3c08             cmp     al, 8
C0F7:06D5  730b             jae     0x6e2
C0F7:06D7  8ad8             mov     bl, al
C0F7:06D9  32c0             xor     al, al
C0F7:06DB  8af8             mov     bh, al
C0F7:06DD  81c3d200         add     bx, 0xd2
C0F7:06E1  c3               ret
C0F7:06E2  b0ff             mov     al, 0xff
C0F7:06E4  c3               ret
C0F7:06E5  3c10             cmp     al, 0x10
C0F7:06E7  7313             jae     0x6fc
C0F7:06E9  50               push    ax
C0F7:06EA  2407             and     al, 7
C0F7:06EC  bbff06           mov     bx, 0x6ff
C0F7:06EF  2ed7             xlatb
C0F7:06F1  5b               pop     bx
C0F7:06F2  32ff             xor     bh, bh
C0F7:06F4  c1eb03           shr     bx, 3
C0F7:06F7  81c3d000         add     bx, 0xd0
C0F7:06FB  c3               ret
C0F7:06FC  32c0             xor     al, al
C0F7:06FE  c3               ret

; --- RTOS Priority Bitmask Table (C0F7:06FF..0706) ---
C0F7:06FF  80               db      0x80  ; bit mask (1 << 0)
C0F7:0700  40               db      0x40  ; bit mask (1 << 1)
C0F7:0701  20               db      0x20  ; bit mask (1 << 2)
C0F7:0702  10               db      0x10  ; bit mask (1 << 3)
C0F7:0703  08               db      0x08  ; bit mask (1 << 4)
C0F7:0704  04               db      0x04  ; bit mask (1 << 5)
C0F7:0705  02               db      0x02  ; bit mask (1 << 6)
C0F7:0706  01               db      0x01  ; bit mask (1 << 7)
C0F7:0707  3c08             cmp     al, 8
C0F7:0709  730e             jae     0x719
C0F7:070B  8ad8             mov     bl, al
C0F7:070D  32c0             xor     al, al
C0F7:070F  8af8             mov     bh, al
C0F7:0711  c1e302           shl     bx, 2
C0F7:0714  81c3da00         add     bx, 0xda
C0F7:0718  c3               ret
C0F7:0719  b0ff             mov     al, 0xff
C0F7:071B  c3               ret
C0F7:071C  8bc1             mov     ax, cx
C0F7:071E  050f00           add     ax, 0xf
C0F7:0721  c1e804           shr     ax, 4
C0F7:0724  06               push    es
C0F7:0725  53               push    bx
C0F7:0726  8cde             mov     si, ds
C0F7:0728  8b3e0200         mov     di, word ptr [2]
C0F7:072C  83ff00           cmp     di, 0
C0F7:072F  7447             je      0x778
C0F7:0731  8edf             mov     ds, di
C0F7:0733  39060000         cmp     word ptr [0], ax
C0F7:0737  7304             jae     0x73d
C0F7:0739  8bf7             mov     si, di
C0F7:073B  ebeb             jmp     0x728
C0F7:073D  742c             je      0x76b
C0F7:073F  8b1e0000         mov     bx, word ptr [0]
C0F7:0743  2bd8             sub     bx, ax
C0F7:0745  4b               dec     bx
C0F7:0746  7423             je      0x76b
C0F7:0748  a30000           mov     word ptr [0], ax
C0F7:074B  03f8             add     di, ax
C0F7:074D  47               inc     di
C0F7:074E  8ec7             mov     es, di
C0F7:0750  26891e0000       mov     word ptr es:[0], bx
C0F7:0755  8b3e0200         mov     di, word ptr [2]
C0F7:0759  26893e0200       mov     word ptr es:[2], di
C0F7:075E  8cc7             mov     di, es
C0F7:0760  8ec6             mov     es, si
C0F7:0762  26893e0200       mov     word ptr es:[2], di
C0F7:0767  8cdf             mov     di, ds
C0F7:0769  eb08             jmp     0x773
C0F7:076B  a10200           mov     ax, word ptr [2]
C0F7:076E  8ede             mov     ds, si
C0F7:0770  a30200           mov     word ptr [2], ax
C0F7:0773  47               inc     di
C0F7:0774  32c0             xor     al, al
C0F7:0776  eb02             jmp     0x77a
C0F7:0778  b0ff             mov     al, 0xff
C0F7:077A  bbe50c           mov     bx, 0xce5
C0F7:077D  8edb             mov     ds, bx
C0F7:077F  5b               pop     bx
C0F7:0780  07               pop     es
C0F7:0781  c3               ret
C0F7:0782  06               push    es
C0F7:0783  53               push    bx
C0F7:0784  4f               dec     di
C0F7:0785  81ff1010         cmp     di, 0x1010
C0F7:0789  726d             jb      0x7f8
C0F7:078B  8ec7             mov     es, di
C0F7:078D  8cde             mov     si, ds
C0F7:078F  a10200           mov     ax, word ptr [2]
C0F7:0792  8b1e0000         mov     bx, word ptr [0]
C0F7:0796  0bc0             or      ax, ax
C0F7:0798  742a             je      0x7c4
C0F7:079A  8ed8             mov     ds, ax
C0F7:079C  3bc7             cmp     ax, di
C0F7:079E  7304             jae     0x7a4
C0F7:07A0  8bf0             mov     si, ax
C0F7:07A2  ebeb             jmp     0x78f
C0F7:07A4  7452             je      0x7f8
C0F7:07A6  26033e0000       add     di, word ptr es:[0]
C0F7:07AB  47               inc     di
C0F7:07AC  3bf8             cmp     di, ax
C0F7:07AE  7748             ja      0x7f8
C0F7:07B0  7512             jne     0x7c4
C0F7:07B2  a10200           mov     ax, word ptr [2]
C0F7:07B5  26a30200         mov     word ptr es:[2], ax
C0F7:07B9  a10000           mov     ax, word ptr [0]
C0F7:07BC  40               inc     ax
C0F7:07BD  2601060000       add     word ptr es:[0], ax
C0F7:07C2  eb04             jmp     0x7c8
C0F7:07C4  26a30200         mov     word ptr es:[2], ax
C0F7:07C8  8cc7             mov     di, es
C0F7:07CA  8ede             mov     ds, si
C0F7:07CC  03de             add     bx, si
C0F7:07CE  43               inc     bx
C0F7:07CF  3bdf             cmp     bx, di
C0F7:07D1  7725             ja      0x7f8
C0F7:07D3  7513             jne     0x7e8
C0F7:07D5  26a10200         mov     ax, word ptr es:[2]
C0F7:07D9  a30200           mov     word ptr [2], ax
C0F7:07DC  268b1e0000       mov     bx, word ptr es:[0]
C0F7:07E1  43               inc     bx
C0F7:07E2  011e0000         add     word ptr [0], bx
C0F7:07E6  eb04             jmp     0x7ec
C0F7:07E8  893e0200         mov     word ptr [2], di
C0F7:07EC  b8e50c           mov     ax, 0xce5
C0F7:07EF  8ed8             mov     ds, ax
C0F7:07F1  32c0             xor     al, al
C0F7:07F3  33ff             xor     di, di
C0F7:07F5  5b               pop     bx
C0F7:07F6  07               pop     es
C0F7:07F7  c3               ret
C0F7:07F8  9a490177ca       lcall   0xca77, 0x149
C0F7:07FD  fa               cli
C0F7:07FE  f4               hlt
; --- syscall 0x19: sys_19_get_tcb_stat ---
C0F7:07FF  80f900           cmp     cl, 0
C0F7:0802  7427             je      0x82b
C0F7:0804  80f90c           cmp     cl, 0xc
C0F7:0807  7722             ja      0x82b
C0F7:0809  8ad9             mov     bl, cl
C0F7:080B  e8bffe           call    0x6cd
C0F7:080E  807f0b02         cmp     byte ptr [bx + 0xb], 2
C0F7:0812  7517             jne     0x82b
C0F7:0814  8ac1             mov     al, cl
C0F7:0816  e88ffe           call    0x6a8
C0F7:0819  b012             mov     al, 0x12
C0F7:081B  e81cfe           call    0x63a
C0F7:081E  3a0e1801         cmp     cl, byte ptr [0x118]
C0F7:0822  7503             jne     0x827
C0F7:0824  e800fd           call    0x527
C0F7:0827  32c0             xor     al, al
C0F7:0829  eb02             jmp     0x82d
C0F7:082B  b0ff             mov     al, 0xff
C0F7:082D  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:0830  c3               ret
; --- syscall 0x1A: sys_1A_set_prio ---
C0F7:0831  80f900           cmp     cl, 0
C0F7:0834  741f             je      0x855
C0F7:0836  80f90c           cmp     cl, 0xc
C0F7:0839  771a             ja      0x855
C0F7:083B  8ad9             mov     bl, cl
C0F7:083D  e88dfe           call    0x6cd
C0F7:0840  8a470b           mov     al, byte ptr [bx + 0xb]
C0F7:0843  3c12             cmp     al, 0x12
C0F7:0845  750e             jne     0x855
C0F7:0847  8ac1             mov     al, cl
C0F7:0849  e85cfe           call    0x6a8
C0F7:084C  b002             mov     al, 2
C0F7:084E  e8e9fd           call    0x63a
C0F7:0851  32c0             xor     al, al
C0F7:0853  eb02             jmp     0x857
C0F7:0855  b0ff             mov     al, 0xff
C0F7:0857  88461c           mov     byte ptr [bp + 0x1c], al
C0F7:085A  c3               ret

; --- C-Callable INT 1Fh RTOS Syscall Wrappers (C17C:000B..C17C:028F) ---
; --- rtos_c_wrappers_start (C17CB..C1A4F) ---
C17C:000B  55               push    bp
C17C:000C  8bec             mov     bp, sp
C17C:000E  51               push    cx
C17C:000F  06               push    es
C17C:0010  1e               push    ds
C17C:0011  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0014  b019             mov     al, 0x19
C17C:0016  cd1f             int     0x1f
C17C:0018  98               cwde
C17C:0019  1f               pop     ds
C17C:001A  07               pop     es
C17C:001B  59               pop     cx
C17C:001C  5d               pop     bp
C17C:001D  ca0200           retf    2
C17C:0020  55               push    bp
C17C:0021  8bec             mov     bp, sp
C17C:0023  51               push    cx
C17C:0024  57               push    di
C17C:0025  06               push    es
C17C:0026  1e               push    ds
C17C:0027  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:002A  c47e08           les     di, ptr [bp + 8]
C17C:002D  8a460c           mov     al, byte ptr [bp + 0xc]
C17C:0030  26884504         mov     byte ptr es:[di + 4], al
C17C:0034  b013             mov     al, 0x13
C17C:0036  cd1f             int     0x1f
C17C:0038  98               cwde
C17C:0039  1f               pop     ds
C17C:003A  07               pop     es
C17C:003B  5f               pop     di
C17C:003C  59               pop     cx
C17C:003D  5d               pop     bp
C17C:003E  ca0200           retf    2
C17C:0041  55               push    bp
C17C:0042  8bec             mov     bp, sp
C17C:0044  57               push    di
C17C:0045  06               push    es
C17C:0046  1e               push    ds
C17C:0047  c47e06           les     di, ptr [bp + 6]
C17C:004A  b004             mov     al, 4
C17C:004C  cd1f             int     0x1f
C17C:004E  b400             mov     ah, 0
C17C:0050  1f               pop     ds
C17C:0051  07               pop     es
C17C:0052  5f               pop     di
C17C:0053  5d               pop     bp
C17C:0054  ca0400           retf    4
C17C:0057  55               push    bp
C17C:0058  8bec             mov     bp, sp
C17C:005A  51               push    cx
C17C:005B  06               push    es
C17C:005C  1e               push    ds
C17C:005D  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0060  b00e             mov     al, 0xe
C17C:0062  cd1f             int     0x1f
C17C:0064  98               cwde
C17C:0065  1f               pop     ds
C17C:0066  07               pop     es
C17C:0067  59               pop     cx
C17C:0068  5d               pop     bp
C17C:0069  ca0200           retf    2
C17C:006C  55               push    bp
C17C:006D  8bec             mov     bp, sp
C17C:006F  51               push    cx
C17C:0070  52               push    dx
C17C:0071  06               push    es
C17C:0072  1e               push    ds
C17C:0073  8a5606           mov     dl, byte ptr [bp + 6]
C17C:0076  8a6e08           mov     ch, byte ptr [bp + 8]
C17C:0079  8a4e0a           mov     cl, byte ptr [bp + 0xa]
C17C:007C  b008             mov     al, 8
C17C:007E  cd1f             int     0x1f
C17C:0080  98               cwde
C17C:0081  1f               pop     ds
C17C:0082  07               pop     es
C17C:0083  5a               pop     dx
C17C:0084  59               pop     cx
C17C:0085  5d               pop     bp
C17C:0086  ca0200           retf    2
C17C:0089  55               push    bp
C17C:008A  8bec             mov     bp, sp
C17C:008C  06               push    es
C17C:008D  1e               push    ds
C17C:008E  b005             mov     al, 5
C17C:0090  cd1f             int     0x1f
C17C:0092  1f               pop     ds
C17C:0093  07               pop     es
C17C:0094  5d               pop     bp
C17C:0095  cb               retf
C17C:0096  55               push    bp
C17C:0097  8bec             mov     bp, sp
C17C:0099  51               push    cx
C17C:009A  57               push    di
C17C:009B  52               push    dx
C17C:009C  06               push    es
C17C:009D  1e               push    ds
C17C:009E  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:00A1  c47e08           les     di, ptr [bp + 8]
C17C:00A4  8b560c           mov     dx, word ptr [bp + 0xc]
C17C:00A7  b001             mov     al, 1
C17C:00A9  cd1f             int     0x1f
C17C:00AB  98               cwde
C17C:00AC  1f               pop     ds
C17C:00AD  07               pop     es
C17C:00AE  5a               pop     dx
C17C:00AF  5f               pop     di
C17C:00B0  59               pop     cx
C17C:00B1  5d               pop     bp
C17C:00B2  ca0200           retf    2
C17C:00B5  55               push    bp
C17C:00B6  8bec             mov     bp, sp
C17C:00B8  51               push    cx
C17C:00B9  06               push    es
C17C:00BA  1e               push    ds
C17C:00BB  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:00BE  b01a             mov     al, 0x1a
C17C:00C0  cd1f             int     0x1f
C17C:00C2  98               cwde
C17C:00C3  1f               pop     ds
C17C:00C4  07               pop     es
C17C:00C5  59               pop     cx
C17C:00C6  5d               pop     bp
C17C:00C7  ca0200           retf    2
C17C:00CA  55               push    bp
C17C:00CB  8bec             mov     bp, sp
C17C:00CD  51               push    cx
C17C:00CE  06               push    es
C17C:00CF  1e               push    ds
C17C:00D0  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:00D3  b00a             mov     al, 0xa
C17C:00D5  cd1f             int     0x1f
C17C:00D7  1f               pop     ds
C17C:00D8  07               pop     es
C17C:00D9  59               pop     cx
C17C:00DA  5d               pop     bp
C17C:00DB  ca0200           retf    2
C17C:00DE  55               push    bp
C17C:00DF  8bec             mov     bp, sp
C17C:00E1  57               push    di
C17C:00E2  51               push    cx
C17C:00E3  53               push    bx
C17C:00E4  06               push    es
C17C:00E5  1e               push    ds
C17C:00E6  8b4e06           mov     cx, word ptr [bp + 6]
C17C:00E9  b016             mov     al, 0x16
C17C:00EB  cd1f             int     0x1f
C17C:00ED  98               cwde
C17C:00EE  c45e08           les     bx, ptr [bp + 8]
C17C:00F1  26897f02         mov     word ptr es:[bx + 2], di
C17C:00F5  26c7070000       mov     word ptr es:[bx], 0
C17C:00FA  1f               pop     ds
C17C:00FB  07               pop     es
C17C:00FC  5b               pop     bx
C17C:00FD  59               pop     cx
C17C:00FE  5f               pop     di
C17C:00FF  5d               pop     bp
C17C:0100  ca0200           retf    2
C17C:0103  55               push    bp
C17C:0104  8bec             mov     bp, sp
C17C:0106  51               push    cx
C17C:0107  06               push    es
C17C:0108  1e               push    ds
C17C:0109  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:010C  b00c             mov     al, 0xc
C17C:010E  cd1f             int     0x1f
C17C:0110  98               cwde
C17C:0111  1f               pop     ds
C17C:0112  07               pop     es
C17C:0113  59               pop     cx
C17C:0114  5d               pop     bp
C17C:0115  ca0200           retf    2
C17C:0118  55               push    bp
C17C:0119  8bec             mov     bp, sp
C17C:011B  57               push    di
C17C:011C  06               push    es
C17C:011D  1e               push    ds
C17C:011E  8b7e08           mov     di, word ptr [bp + 8]
C17C:0121  b017             mov     al, 0x17
C17C:0123  cd1f             int     0x1f
C17C:0125  1f               pop     ds
C17C:0126  07               pop     es
C17C:0127  5f               pop     di
C17C:0128  5d               pop     bp
C17C:0129  ca0400           retf    4
C17C:012C  55               push    bp
C17C:012D  8bec             mov     bp, sp
C17C:012F  06               push    es
C17C:0130  57               push    di
C17C:0131  53               push    bx
C17C:0132  51               push    cx
C17C:0133  1e               push    ds
C17C:0134  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0137  b014             mov     al, 0x14
C17C:0139  cd1f             int     0x1f
C17C:013B  98               cwde
C17C:013C  c55e08           lds     bx, ptr [bp + 8]
C17C:013F  83c705           add     di, 5
C17C:0142  893f             mov     word ptr [bx], di
C17C:0144  8c4702           mov     word ptr [bx + 2], es
C17C:0147  1f               pop     ds
C17C:0148  59               pop     cx
C17C:0149  5b               pop     bx
C17C:014A  5f               pop     di
C17C:014B  07               pop     es
C17C:014C  5d               pop     bp
C17C:014D  ca0200           retf    2
C17C:0150  55               push    bp
C17C:0151  8bec             mov     bp, sp
C17C:0153  51               push    cx
C17C:0154  06               push    es
C17C:0155  1e               push    ds
C17C:0156  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0159  8a6e08           mov     ch, byte ptr [bp + 8]
C17C:015C  b003             mov     al, 3
C17C:015E  cd1f             int     0x1f
C17C:0160  98               cwde
C17C:0161  1f               pop     ds
C17C:0162  07               pop     es
C17C:0163  59               pop     cx
C17C:0164  5d               pop     bp
C17C:0165  ca0200           retf    2
C17C:0168  55               push    bp
C17C:0169  8bec             mov     bp, sp
C17C:016B  51               push    cx
C17C:016C  06               push    es
C17C:016D  1e               push    ds
C17C:016E  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0171  b002             mov     al, 2
C17C:0173  cd1f             int     0x1f
C17C:0175  98               cwde
C17C:0176  1f               pop     ds
C17C:0177  07               pop     es
C17C:0178  59               pop     cx
C17C:0179  5d               pop     bp
C17C:017A  ca0200           retf    2
C17C:017D  55               push    bp
C17C:017E  8bec             mov     bp, sp
C17C:0180  51               push    cx
C17C:0181  06               push    es
C17C:0182  1e               push    ds
C17C:0183  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0186  b00b             mov     al, 0xb
C17C:0188  cd1f             int     0x1f
C17C:018A  1f               pop     ds
C17C:018B  07               pop     es
C17C:018C  59               pop     cx
C17C:018D  5d               pop     bp
C17C:018E  ca0200           retf    2
C17C:0191  55               push    bp
C17C:0192  8bec             mov     bp, sp
C17C:0194  52               push    dx
C17C:0195  51               push    cx
C17C:0196  53               push    bx
C17C:0197  06               push    es
C17C:0198  1e               push    ds
C17C:0199  b009             mov     al, 9
C17C:019B  cd1f             int     0x1f
C17C:019D  98               cwde
C17C:019E  c45e06           les     bx, ptr [bp + 6]
C17C:01A1  268817           mov     byte ptr es:[bx], dl
C17C:01A4  c45e0a           les     bx, ptr [bp + 0xa]
C17C:01A7  26882f           mov     byte ptr es:[bx], ch
C17C:01AA  c45e0e           les     bx, ptr [bp + 0xe]
C17C:01AD  26880f           mov     byte ptr es:[bx], cl
C17C:01B0  1f               pop     ds
C17C:01B1  07               pop     es
C17C:01B2  5b               pop     bx
C17C:01B3  59               pop     cx
C17C:01B4  5a               pop     dx
C17C:01B5  5d               pop     bp
C17C:01B6  ca0400           retf    4
C17C:01B9  b01b             mov     al, 0x1b
C17C:01BB  cd1f             int     0x1f
C17C:01BD  8bc1             mov     ax, cx
C17C:01BF  cb               retf
C17C:01C0  55               push    bp
C17C:01C1  8bec             mov     bp, sp
C17C:01C3  51               push    cx
C17C:01C4  52               push    dx
C17C:01C5  06               push    es
C17C:01C6  1e               push    ds
C17C:01C7  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:01CA  8a6e08           mov     ch, byte ptr [bp + 8]
C17C:01CD  8b560a           mov     dx, word ptr [bp + 0xa]
C17C:01D0  b006             mov     al, 6
C17C:01D2  cd1f             int     0x1f
C17C:01D4  98               cwde
C17C:01D5  1f               pop     ds
C17C:01D6  07               pop     es
C17C:01D7  5a               pop     dx
C17C:01D8  59               pop     cx
C17C:01D9  5d               pop     bp
C17C:01DA  ca0200           retf    2
C17C:01DD  55               push    bp
C17C:01DE  8bec             mov     bp, sp
C17C:01E0  51               push    cx
C17C:01E1  06               push    es
C17C:01E2  1e               push    ds
C17C:01E3  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:01E6  b00f             mov     al, 0xf
C17C:01E8  cd1f             int     0x1f
C17C:01EA  98               cwde
C17C:01EB  1f               pop     ds
C17C:01EC  07               pop     es
C17C:01ED  59               pop     cx
C17C:01EE  5d               pop     bp
C17C:01EF  ca0200           retf    2
C17C:01F2  55               push    bp
C17C:01F3  8bec             mov     bp, sp
C17C:01F5  51               push    cx
C17C:01F6  06               push    es
C17C:01F7  1e               push    ds
C17C:01F8  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:01FB  b00d             mov     al, 0xd
C17C:01FD  cd1f             int     0x1f
C17C:01FF  b400             mov     ah, 0
C17C:0201  1f               pop     ds
C17C:0202  07               pop     es
C17C:0203  59               pop     cx
C17C:0204  5d               pop     bp
C17C:0205  ca0200           retf    2
C17C:0208  55               push    bp
C17C:0209  8bec             mov     bp, sp
C17C:020B  06               push    es
C17C:020C  57               push    di
C17C:020D  53               push    bx
C17C:020E  51               push    cx
C17C:020F  1e               push    ds
C17C:0210  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0213  b015             mov     al, 0x15
C17C:0215  cd1f             int     0x1f
C17C:0217  98               cwde
C17C:0218  c55e08           lds     bx, ptr [bp + 8]
C17C:021B  893f             mov     word ptr [bx], di
C17C:021D  8c4702           mov     word ptr [bx + 2], es
C17C:0220  1f               pop     ds
C17C:0221  59               pop     cx
C17C:0222  5b               pop     bx
C17C:0223  5f               pop     di
C17C:0224  07               pop     es
C17C:0225  5d               pop     bp
C17C:0226  ca0200           retf    2
C17C:0229  55               push    bp
C17C:022A  8bec             mov     bp, sp
C17C:022C  57               push    di
C17C:022D  56               push    si
C17C:022E  51               push    cx
C17C:022F  52               push    dx
C17C:0230  53               push    bx
C17C:0231  06               push    es
C17C:0232  1e               push    ds
C17C:0233  b018             mov     al, 0x18
C17C:0235  cd1f             int     0x1f
C17C:0237  c47612           les     si, ptr [bp + 0x12]
C17C:023A  26891c           mov     word ptr es:[si], bx
C17C:023D  c45e06           les     bx, ptr [bp + 6]
C17C:0240  26897f02         mov     word ptr es:[bx + 2], di
C17C:0244  26c7070000       mov     word ptr es:[bx], 0
C17C:0249  c45e0a           les     bx, ptr [bp + 0xa]
C17C:024C  26890f           mov     word ptr es:[bx], cx
C17C:024F  c45e0e           les     bx, ptr [bp + 0xe]
C17C:0252  268917           mov     word ptr es:[bx], dx
C17C:0255  1f               pop     ds
C17C:0256  07               pop     es
C17C:0257  5b               pop     bx
C17C:0258  5a               pop     dx
C17C:0259  59               pop     cx
C17C:025A  5e               pop     si
C17C:025B  5f               pop     di
C17C:025C  5d               pop     bp
C17C:025D  ca0400           retf    4
C17C:0260  55               push    bp
C17C:0261  8bec             mov     bp, sp
C17C:0263  51               push    cx
C17C:0264  06               push    es
C17C:0265  1e               push    ds
C17C:0266  8a4e06           mov     cl, byte ptr [bp + 6]
C17C:0269  b010             mov     al, 0x10
C17C:026B  cd1f             int     0x1f
C17C:026D  98               cwde
C17C:026E  1f               pop     ds
C17C:026F  07               pop     es
C17C:0270  59               pop     cx
C17C:0271  5d               pop     bp
C17C:0272  ca0200           retf    2
C17C:0275  c81a0000         enter   0x1a, 0
C17C:0279  a188c6           mov     ax, word ptr [0xc688]
C17C:027C  8b168ac6         mov     dx, word ptr [0xc68a]
C17C:0280  a3c8c6           mov     word ptr [0xc6c8], ax
C17C:0283  8916cac6         mov     word ptr [0xc6ca], dx
C17C:0287  c746f60100       mov     word ptr [bp - 0xa], 1
C17C:028C  e91900           jmp     0x2a8
C17C:028F  8b               db      0x8b
