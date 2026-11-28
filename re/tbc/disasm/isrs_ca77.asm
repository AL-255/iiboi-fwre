; =============================================================================
; Tektronix 11801 TBC Operational Firmware — Complete IVT Setup, Exception
; Handlers, Debug/Trap Handler & Hardware ISRs (CS=CA77, 0xCA770..0xCABAF)
; =============================================================================

; --- Segment Header & Far-Pointer Constants (CA77:0000..CA77:001B) ---
CA77:0000  fe007de4         dd      0xE47D:0x00FE  ; segment header / metadata
CA77:0004  5ec9cbcc         dd      0xCCCB:0xC95E  ; segment header / metadata
CA77:0008  9900f7c0         dd      0xC0F7:0x0099  ; INT 1Fh vector target -> C0F7:0099 (RTOS syscall)
CA77:000C  c800f7c0         dd      0xC0F7:0x00C8  ; Timer 2 vector target -> C0F7:00C8 (RTOS 10ms tick)
CA77:0010  5000f037         dd      0x37F0:0x0050  ; 80186 PCB Timer 0 base -> 37F0:0050
CA77:0014  5800f037         dd      0x37F0:0x0058  ; 80186 PCB Timer 1 base -> 37F0:0058
CA77:0018  00000030         dd      0x3000:0x0000  ; TBC PCS0 MMIO base -> 3000:0000

; --- Complete CA77 Code (CA77:001C..CA77:043F) ---
; --- oper_ivt_pic_init ---
CA77:001C  1e               push    ds  ; Initialize IVT (0000:0000..0000:007F) and 80186 PIC (37F0:0028..003E)
CA77:001D  b80000           mov     ax, 0
CA77:0020  8ec0             mov     es, ax
CA77:0022  b8f037           mov     ax, 0x37f0
CA77:0025  8ed8             mov     ds, ax
CA77:0027  b877ca           mov     ax, 0xca77
CA77:002A  bb7c00           mov     bx, 0x7c
CA77:002D  26c707ce01       mov     word ptr es:[bx], 0x1ce
CA77:0032  26894702         mov     word ptr es:[bx + 2], ax
CA77:0036  83eb04           sub     bx, 4
CA77:0039  7df2             jge     0x2d
CA77:003B  26a32e00         mov     word ptr es:[0x2e], ax
CA77:003F  26c7062c00a402   mov     word ptr es:[0x2c], 0x2a4
CA77:0046  26a32a00         mov     word ptr es:[0x2a], ax
CA77:004A  26c70628001503   mov     word ptr es:[0x28], 0x315
CA77:0051  26a32200         mov     word ptr es:[0x22], ax
CA77:0055  26c70620009103   mov     word ptr es:[0x20], 0x391
CA77:005C  26a34a00         mov     word ptr es:[0x4a], ax
CA77:0060  26c7064800b803   mov     word ptr es:[0x48], 0x3b8
CA77:0067  2e8b1e0e00       mov     bx, word ptr cs:[0xe]
CA77:006C  26891e4e00       mov     word ptr es:[0x4e], bx
CA77:0071  2e8b1e0c00       mov     bx, word ptr cs:[0xc]
CA77:0076  26891e4c00       mov     word ptr es:[0x4c], bx
CA77:007B  26a30200         mov     word ptr es:[2], ax
CA77:007F  26c70600003702   mov     word ptr es:[0], 0x237
CA77:0086  26a30600         mov     word ptr es:[6], ax
CA77:008A  26c70604003f02   mov     word ptr es:[4], 0x23f
CA77:0091  26a30e00         mov     word ptr es:[0xe], ax
CA77:0095  26c7060c004702   mov     word ptr es:[0xc], 0x247
CA77:009C  26a31200         mov     word ptr es:[0x12], ax
CA77:00A0  26c70610004f02   mov     word ptr es:[0x10], 0x24f
CA77:00A7  26a31600         mov     word ptr es:[0x16], ax
CA77:00AB  26c70614005802   mov     word ptr es:[0x14], 0x258
CA77:00B2  26a31a00         mov     word ptr es:[0x1a], ax
CA77:00B6  26c70618006102   mov     word ptr es:[0x18], 0x261
CA77:00BD  26a31e00         mov     word ptr es:[0x1e], ax
CA77:00C1  26c7061c006a02   mov     word ptr es:[0x1c], 0x26a
CA77:00C8  26a30a00         mov     word ptr es:[0xa], ax
CA77:00CC  26c70608007302   mov     word ptr es:[8], 0x273
CA77:00D3  26a33200         mov     word ptr es:[0x32], ax
CA77:00D7  26c70630007c02   mov     word ptr es:[0x30], 0x27c
CA77:00DE  26a33600         mov     word ptr es:[0x36], ax
CA77:00E2  26c70634008502   mov     word ptr es:[0x34], 0x285
CA77:00E9  26a33a00         mov     word ptr es:[0x3a], ax
CA77:00ED  26c70638000004   mov     word ptr es:[0x38], 0x400
CA77:00F4  26a33e00         mov     word ptr es:[0x3e], ax
CA77:00F8  26c7063c001b04   mov     word ptr es:[0x3c], 0x41b
CA77:00FF  2ea10a00         mov     ax, word ptr cs:[0xa]
CA77:0103  2e8b1e0800       mov     bx, word ptr cs:[8]
CA77:0108  26a37e00         mov     word ptr es:[0x7e], ax
CA77:010C  26891e7c00       mov     word ptr es:[0x7c], bx
CA77:0111  c70628003000     mov     word ptr [0x28], 0x30  ; PCB[0x28] IMASK = 0x0030 (mask INT0/INT1; enable Timers, DMA0/1, INT2/3)
CA77:0117  c7063c000400     mov     word ptr [0x3c], 4
CA77:011D  c7063e000400     mov     word ptr [0x3e], 4
CA77:0123  c7062a000700     mov     word ptr [0x2a], 7
CA77:0129  c70632000400     mov     word ptr [0x32], 4
CA77:012F  c70634000400     mov     word ptr [0x34], 4
CA77:0135  c70636000400     mov     word ptr [0x36], 4
CA77:013B  2ec53e1800       lds     di, ptr cs:[0x18]
CA77:0140  8b5d1a           mov     bx, word ptr [di + 0x1a]
CA77:0143  1f               pop     ds
CA77:0144  cb               retf
; --- cli_enter / sti_exit ---
CA77:0145  fa               cli  ; cli_enter: disable interrupts
CA77:0146  cb               retf
CA77:0147  fb               sti  ; sti_exit: enable interrupts
CA77:0148  cb               retf
CA77:0149  ea0500ffdf       ljmp    0xdfff:5
; --- debug_trap_handler ---
CA77:014E  1e               push    ds  ; debug_trap_handler (reached via DFFF:0005): saves CPU state to DS:0xB866
CA77:014F  06               push    es
CA77:0150  60               pushaw
CA77:0151  bb1000           mov     bx, 0x10
CA77:0154  8edb             mov     ds, bx
CA77:0156  8bec             mov     bp, sp
CA77:0158  c70666b801ff     mov     word ptr [0xb866], 0xff01
CA77:015E  8b4616           mov     ax, word ptr [bp + 0x16]
CA77:0161  a368b8           mov     word ptr [0xb868], ax
CA77:0164  8b4614           mov     ax, word ptr [bp + 0x14]
CA77:0167  a36ab8           mov     word ptr [0xb86a], ax
CA77:016A  a068ce           mov     al, byte ptr [0xce68]
CA77:016D  8a2669ce         mov     ah, byte ptr [0xce69]
CA77:0171  a36cb8           mov     word ptr [0xb86c], ax
CA77:0174  89266eb8         mov     word ptr [0xb86e], sp
CA77:0178  9c               pushf
CA77:0179  58               pop     ax
CA77:017A  a370b8           mov     word ptr [0xb870], ax
CA77:017D  8b5e04           mov     bx, word ptr [bp + 4]
CA77:0180  368b4704         mov     ax, word ptr ss:[bx + 4]
CA77:0184  a372b8           mov     word ptr [0xb872], ax
CA77:0187  368b4702         mov     ax, word ptr ss:[bx + 2]
CA77:018B  a374b8           mov     word ptr [0xb874], ax
CA77:018E  8c0676b8         mov     word ptr [0xb876], es
CA77:0192  893678b8         mov     word ptr [0xb878], si
CA77:0196  893e7ab8         mov     word ptr [0xb87a], di
CA77:019A  890e7cb8         mov     word ptr [0xb87c], cx
CA77:019E  89167eb8         mov     word ptr [0xb87e], dx
CA77:01A2  8b4604           mov     ax, word ptr [bp + 4]
CA77:01A5  a380b8           mov     word ptr [0xb880], ax
CA77:01A8  8b5e08           mov     bx, word ptr [bp + 8]
CA77:01AB  891e82b8         mov     word ptr [0xb882], bx
CA77:01AF  fb               sti
CA77:01B0  9a460688d3       lcall   0xd388, 0x646
CA77:01B5  2ec53e1800       lds     di, ptr cs:[0x18]
CA77:01BA  c6451aa1         mov     byte ptr [di + 0x1a], 0xa1
CA77:01BE  b81000           mov     ax, 0x10
CA77:01C1  8ed8             mov     ds, ax
CA77:01C3  833ef00000       cmp     word ptr [0xf0], 0
CA77:01C8  75f9             jne     0x1c3
CA77:01CA  fa               cli
CA77:01CB  f4               hlt
CA77:01CC  fa               cli
CA77:01CD  f4               hlt
; --- isr_default ---
CA77:01CE  1e               push    ds  ; default_unexpected_isr
CA77:01CF  06               push    es
CA77:01D0  60               pushaw
CA77:01D1  b8bbaa           mov     ax, 0xaabb
CA77:01D4  bb1000           mov     bx, 0x10
CA77:01D7  8edb             mov     ds, bx
CA77:01D9  8bec             mov     bp, sp
CA77:01DB  a370b8           mov     word ptr [0xb870], ax
CA77:01DE  c70666b802ff     mov     word ptr [0xb866], 0xff02
CA77:01E4  8b4616           mov     ax, word ptr [bp + 0x16]
CA77:01E7  a368b8           mov     word ptr [0xb868], ax
CA77:01EA  8b4614           mov     ax, word ptr [bp + 0x14]
CA77:01ED  a36ab8           mov     word ptr [0xb86a], ax
CA77:01F0  a068ce           mov     al, byte ptr [0xce68]
CA77:01F3  8a2669ce         mov     ah, byte ptr [0xce69]
CA77:01F7  a36cb8           mov     word ptr [0xb86c], ax
CA77:01FA  89266eb8         mov     word ptr [0xb86e], sp
CA77:01FE  8b5e04           mov     bx, word ptr [bp + 4]
CA77:0201  368b4704         mov     ax, word ptr ss:[bx + 4]
CA77:0205  a372b8           mov     word ptr [0xb872], ax
CA77:0208  368b4702         mov     ax, word ptr ss:[bx + 2]
CA77:020C  a374b8           mov     word ptr [0xb874], ax
CA77:020F  8c0676b8         mov     word ptr [0xb876], es
CA77:0213  893678b8         mov     word ptr [0xb878], si
CA77:0217  893e7ab8         mov     word ptr [0xb87a], di
CA77:021B  890e7cb8         mov     word ptr [0xb87c], cx
CA77:021F  89167eb8         mov     word ptr [0xb87e], dx
CA77:0223  8b4604           mov     ax, word ptr [bp + 4]
CA77:0226  a380b8           mov     word ptr [0xb880], ax
CA77:0229  8b4618           mov     ax, word ptr [bp + 0x18]
CA77:022C  a382b8           mov     word ptr [0xb882], ax
CA77:022F  9adf0588d3       lcall   0xd388, 0x5df
CA77:0234  eb60             jmp     0x296
CA77:0236  90               nop
; --- isr_div_error (0x00) ---
CA77:0237  1e               push    ds
CA77:0238  06               push    es
CA77:0239  60               pushaw
CA77:023A  b80000           mov     ax, 0
CA77:023D  eb95             jmp     0x1d4
; --- isr_single_step (0x01) ---
CA77:023F  1e               push    ds
CA77:0240  06               push    es
CA77:0241  60               pushaw
CA77:0242  b80400           mov     ax, 4
CA77:0245  eb8d             jmp     0x1d4
; --- isr_breakpoint (0x03) ---
CA77:0247  1e               push    ds
CA77:0248  06               push    es
CA77:0249  60               pushaw
CA77:024A  b80c00           mov     ax, 0xc
CA77:024D  eb85             jmp     0x1d4
; --- isr_overflow (0x04) ---
CA77:024F  1e               push    ds
CA77:0250  06               push    es
CA77:0251  60               pushaw
CA77:0252  b81000           mov     ax, 0x10
CA77:0255  e97cff           jmp     0x1d4
; --- isr_bounds (0x05) ---
CA77:0258  1e               push    ds
CA77:0259  06               push    es
CA77:025A  60               pushaw
CA77:025B  b81400           mov     ax, 0x14
CA77:025E  e973ff           jmp     0x1d4
; --- isr_invalid_opcode (0x06) ---
CA77:0261  1e               push    ds
CA77:0262  06               push    es
CA77:0263  60               pushaw
CA77:0264  b81800           mov     ax, 0x18
CA77:0267  e96aff           jmp     0x1d4
; --- isr_esc_opcode (0x07) ---
CA77:026A  1e               push    ds
CA77:026B  06               push    es
CA77:026C  60               pushaw
CA77:026D  b81c00           mov     ax, 0x1c
CA77:0270  e961ff           jmp     0x1d4
; --- isr_nmi (0x02) ---
CA77:0273  1e               push    ds
CA77:0274  06               push    es
CA77:0275  60               pushaw
CA77:0276  b80800           mov     ax, 8
CA77:0279  e958ff           jmp     0x1d4
; --- isr_int0 (0x0C) ---
CA77:027C  1e               push    ds
CA77:027D  06               push    es
CA77:027E  60               pushaw
CA77:027F  b83000           mov     ax, 0x30
CA77:0282  e94fff           jmp     0x1d4
; --- isr_int1 (0x0D) ---
CA77:0285  1e               push    ds
CA77:0286  06               push    es
CA77:0287  60               pushaw
CA77:0288  b83400           mov     ax, 0x34
CA77:028B  e946ff           jmp     0x1d4
; --- rtos_isr_yield_trampoline ---
CA77:028E  b005             mov     al, 5  ; rtos_isr_yield: invoke INT 1Fh (AL=5) and iret
CA77:0290  cd1f             int     0x1f
CA77:0292  61               popaw
CA77:0293  07               pop     es
CA77:0294  1f               pop     ds
CA77:0295  cf               iret
CA77:0296  8bec             mov     bp, sp
CA77:0298  ff7618           push    word ptr [bp + 0x18]
CA77:029B  b877ca           mov     ax, 0xca77
CA77:029E  50               push    ax
CA77:029F  b88e02           mov     ax, 0x28e
CA77:02A2  50               push    ax
CA77:02A3  cf               iret
; --- isr_dma1_exec_tx (0x0B) ---
CA77:02A4  1e               push    ds  ; ISR_DMA1 (Vector 0x0B): Executive IPC TX complete
CA77:02A5  06               push    es
CA77:02A6  60               pushaw
CA77:02A7  b81000           mov     ax, 0x10
CA77:02AA  8ed8             mov     ds, ax
CA77:02AC  2ec43e1800       les     di, ptr cs:[0x18]
CA77:02B1  268b451e         mov     ax, word ptr es:[di + 0x1e]
CA77:02B5  b8f037           mov     ax, 0x37f0
CA77:02B8  8ec0             mov     es, ax
CA77:02BA  833ef00001       cmp     word ptr [0xf0], 1
CA77:02BF  7519             jne     0x2da
CA77:02C1  c706f0000000     mov     word ptr [0xf0], 0
CA77:02C7  26c70622000080   mov     word ptr es:[0x22], 0x8000
CA77:02CE  9aef0236c6       lcall   0xc636, 0x2ef
CA77:02D3  9ab10170cb       lcall   0xcb70, 0x1b1
CA77:02D8  ebbc             jmp     0x296
CA77:02DA  c706f0000000     mov     word ptr [0xf0], 0
CA77:02E0  26c70622000080   mov     word ptr es:[0x22], 0x8000
CA77:02E7  2ec43e1800       les     di, ptr cs:[0x18]
CA77:02EC  268b5d10         mov     bx, word ptr es:[di + 0x10]
CA77:02F0  f7c30004         test    bx, 0x400
CA77:02F4  741d             je      0x313
CA77:02F6  26c745100f00     mov     word ptr es:[di + 0x10], 0xf
CA77:02FC  c43e3e01         les     di, ptr [0x13e]
CA77:0300  268905           mov     word ptr es:[di], ax
CA77:0303  9ab10170cb       lcall   0xcb70, 0x1b1
CA77:0308  9a7001f7c0       lcall   0xc0f7, 0x170
CA77:030D  7587             jne     0x296
CA77:030F  61               popaw
CA77:0310  07               pop     es
CA77:0311  1f               pop     ds
CA77:0312  cf               iret
CA77:0313  ebd7             jmp     0x2ec
; --- isr_dma0_exec_rx (0x0A) ---
CA77:0315  1e               push    ds  ; ISR_DMA0 (Vector 0x0A): Executive IPC RX complete (80-slot ring DS:0xA82A)
CA77:0316  06               push    es
CA77:0317  60               pushaw
CA77:0318  b81000           mov     ax, 0x10
CA77:031B  8ed8             mov     ds, ax
CA77:031D  ff0628a8         inc     word ptr [0xa828]
CA77:0321  833e28a850       cmp     word ptr [0xa828], 0x50
CA77:0326  7452             je      0x37a
CA77:0328  c43e7e01         les     di, ptr [0x17e]
CA77:032C  26c7050080       mov     word ptr es:[di], 0x8000
CA77:0331  26c745020300     mov     word ptr es:[di + 2], 3
CA77:0337  26c745080a00     mov     word ptr es:[di + 8], 0xa
CA77:033D  8cd8             mov     ax, ds
CA77:033F  8b1e26a8         mov     bx, word ptr [0xa826]
CA77:0343  c1e305           shl     bx, 5
CA77:0346  81c32aa8         add     bx, 0xa82a
CA77:034A  2bd2             sub     dx, dx
CA77:034C  d1e0             shl     ax, 1
CA77:034E  d1d2             rcl     dx, 1
CA77:0350  d1e0             shl     ax, 1
CA77:0352  d1d2             rcl     dx, 1
CA77:0354  d1e0             shl     ax, 1
CA77:0356  d1d2             rcl     dx, 1
CA77:0358  d1e0             shl     ax, 1
CA77:035A  d1d2             rcl     dx, 1
CA77:035C  03c3             add     ax, bx
CA77:035E  83d200           adc     dx, 0
CA77:0361  26894504         mov     word ptr es:[di + 4], ax
CA77:0365  26895506         mov     word ptr es:[di + 6], dx
CA77:0369  26c7450a47b7     mov     word ptr es:[di + 0xa], 0xb747
CA77:036F  ff0626a8         inc     word ptr [0xa826]
CA77:0373  833e26a850       cmp     word ptr [0xa826], 0x50
CA77:0378  740f             je      0x389
CA77:037A  b8f037           mov     ax, 0x37f0
CA77:037D  8ed8             mov     ds, ax
CA77:037F  c70622000080     mov     word ptr [0x22], 0x8000
CA77:0385  61               popaw
CA77:0386  07               pop     es
CA77:0387  1f               pop     ds
CA77:0388  cf               iret
CA77:0389  c70626a80000     mov     word ptr [0xa826], 0
CA77:038F  ebe9             jmp     0x37a
; --- isr_timer0 (0x08) ---
CA77:0391  1e               push    ds  ; ISR_TMR0 (Vector 0x08): External strobe/VCO pulse counter
CA77:0392  53               push    bx
CA77:0393  bbf037           mov     bx, 0x37f0
CA77:0396  8edb             mov     ds, bx
CA77:0398  c70622000080     mov     word ptr [0x22], 0x8000
CA77:039E  bb1000           mov     bx, 0x10
CA77:03A1  8edb             mov     ds, bx
CA77:03A3  833e22a800       cmp     word ptr [0xa822], 0
CA77:03A8  7507             jne     0x3b1
CA77:03AA  ff062ab2         inc     word ptr [0xb22a]
CA77:03AE  5b               pop     bx
CA77:03AF  1f               pop     ds
CA77:03B0  cf               iret
CA77:03B1  2ec51e1000       lds     bx, ptr cs:[0x10]
CA77:03B6  eb12             jmp     0x3ca
; --- isr_timer1 (0x12) ---
CA77:03B8  1e               push    ds  ; ISR_TMR1 (Vector 0x12): Strobe measurement gate -> INT 1Fh (AL=7)
CA77:03B9  53               push    bx
CA77:03BA  bbf037           mov     bx, 0x37f0
CA77:03BD  8edb             mov     ds, bx
CA77:03BF  c70622000080     mov     word ptr [0x22], 0x8000
CA77:03C5  2ec51e1400       lds     bx, ptr cs:[0x14]
CA77:03CA  f747060010       test    word ptr [bx + 6], 0x1000
CA77:03CF  5b               pop     bx
CA77:03D0  1f               pop     ds
CA77:03D1  7401             je      0x3d4
CA77:03D3  cf               iret
CA77:03D4  1e               push    ds
CA77:03D5  06               push    es
CA77:03D6  60               pushaw
CA77:03D7  b81000           mov     ax, 0x10
CA77:03DA  8ed8             mov     ds, ax
CA77:03DC  8a0e1fa8         mov     cl, byte ptr [0xa81f]
CA77:03E0  b007             mov     al, 7
CA77:03E2  cd1f             int     0x1f
CA77:03E4  e9affe           jmp     0x296
; --- timer2_tick_hook ---
CA77:03E7  1e               push    ds  ; timer2_tick_hook (called by C0F7:00C8): inc [0xB242] + EOI
CA77:03E8  50               push    ax
CA77:03E9  b81000           mov     ax, 0x10
CA77:03EC  8ed8             mov     ds, ax
CA77:03EE  ff0642b2         inc     word ptr [0xb242]
CA77:03F2  b8f037           mov     ax, 0x37f0
CA77:03F5  8ed8             mov     ds, ax
CA77:03F7  c70622000080     mov     word ptr [0x22], 0x8000
CA77:03FD  58               pop     ax
CA77:03FE  1f               pop     ds
CA77:03FF  cb               retf
; --- isr_int2 (0x0E) ---
CA77:0400  1e               push    ds  ; ISR_INT2 (Vector 0x0E): lcall D388:05D2 + EOI
CA77:0401  06               push    es
CA77:0402  60               pushaw
CA77:0403  b81000           mov     ax, 0x10
CA77:0406  8ed8             mov     ds, ax
CA77:0408  9ad20588d3       lcall   0xd388, 0x5d2
CA77:040D  b8f037           mov     ax, 0x37f0
CA77:0410  8ed8             mov     ds, ax
CA77:0412  c70622000080     mov     word ptr [0x22], 0x8000
CA77:0418  e97bfe           jmp     0x296
; --- isr_int3 (0x0F) ---
CA77:041B  1e               push    ds  ; ISR_INT3 (Vector 0x0F): set [0xA7C2]=1, ack 3000:001A + EOI
CA77:041C  53               push    bx
CA77:041D  57               push    di
CA77:041E  bbf037           mov     bx, 0x37f0
CA77:0421  8edb             mov     ds, bx
CA77:0423  c70622000080     mov     word ptr [0x22], 0x8000
CA77:0429  bb1000           mov     bx, 0x10
CA77:042C  8edb             mov     ds, bx
CA77:042E  c706c2a70100     mov     word ptr [0xa7c2], 1
CA77:0434  2ec53e1800       lds     di, ptr cs:[0x18]
CA77:0439  8b5d1a           mov     bx, word ptr [di + 0x1a]
CA77:043C  5f               pop     di
CA77:043D  5b               pop     bx
CA77:043E  1f               pop     ds
CA77:043F  cf               iret
