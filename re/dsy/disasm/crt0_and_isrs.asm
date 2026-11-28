; =============================================================================
; Tektronix 11801 Display Subsystem (DSY) — CRT0, ISRs & Low-Level ASM Runtime
; =============================================================================
; Contains commented 16-bit Intel 80186 assembly for:
;   1. Post-POST Transition to Diagnostics/Runtime (F3A3:000A)
;   2. Application C Startup / CRT0 (E6E2:0000)
;   3. Runtime DMA & Executive IBCS ISRs (E6F0:0000..00BF)
;   4. Diagnostic / POST ISRs (F3BF:007C..00ED)
;   5. Low-Level Memory, Bit-Rotate, VSync & Port I/O Runtime (E6FC, E710..E715)
; =============================================================================

; =============================================================================
; 1. Post-POST Transition (F3A3:000A / 0xF3A3A)
; =============================================================================
; Called from F12C:018F after kernel POST passes, or from SM_dispatch opcodes
; 33/34 (0x21/0x22) to re-enter diagnostics/self-test.
; Args on stack: (mode, param_lo, param_hi) -> forwarded to EF33:0000.
; -----------------------------------------------------------------------------
F3A3:000A  FA                cli
F3A3:000B  8B EC             mov   bp, sp
F3A3:000D  8E 46 04          mov   es, [bp+4]        ; arg0 (mode)
F3A3:0010  8B 5E 06          mov   bx, [bp+6]        ; arg1
F3A3:0013  8B 4E 08          mov   cx, [bp+8]        ; arg2
F3A3:0016  BA 00 01          mov   dx, 0x0100        ; Diagnostic status latch
F3A3:0019  B8 00 03          mov   ax, 0x0300        ; Status = 0x0300 (POST passed)
F3A3:001C  EF                out   dx, ax
; Re-assert 80186 PCB chip selects (RELREG, PACS, LMCS, UMCS, MMCS, MPCS)
F3A3:001D  BA FE FF          mov   dx, 0xFFFE
F3A3:0020  B8 FF 20          mov   ax, 0x20FF        ; RELREG: PCB @ I/O 0xFF00
F3A3:0023  EF                out   dx, ax
F3A3:0024  B8 3B 00          mov   ax, 0x003B        ; PACS
F3A3:0027  BA A4 FF          mov   dx, 0xFFA4
F3A3:002A  EF                out   dx, ax
F3A3:002B  B8 F8 00          mov   ax, 0x00F8        ; LMCS (64 KiB SRAM)
F3A3:002E  BA A2 FF          mov   dx, 0xFFA2
F3A3:0031  EF                out   dx, ax
F3A3:0032  B8 38 C0          mov   ax, 0xC038        ; UMCS (ROM)
F3A3:0035  BA A0 FF          mov   dx, 0xFFA0
F3A3:0038  EF                out   dx, ax
F3A3:0039  B8 F8 41          mov   ax, 0x41F8        ; MMCS (0x40000)
F3A3:003C  BA A6 FF          mov   dx, 0xFFA6
F3A3:003F  EF                out   dx, ax
F3A3:0040  B8 B8 A0          mov   ax, 0xA0B8        ; MPCS (4x64 KiB MCS, 7 PCS)
F3A3:0043  BA A8 FF          mov   dx, 0xFFA8
F3A3:0046  EF                out   dx, ax
; Reset stack to 00C0:0370 and re-push arguments for EF33:0000
F3A3:0047  B8 C0 00          mov   ax, 0x00C0
F3A3:004A  8E D0             mov   ss, ax
F3A3:004C  BC 70 03          mov   sp, 0x0370
F3A3:004F  8B EC             mov   bp, sp
F3A3:0051  51                push  cx
F3A3:0052  53                push  bx
F3A3:0053  06                push  es
F3A3:0054  9A 69 00 0C F2    call far 0xF20C:0x0069  ; Install diagnostic IVT vectors
F3A3:0059  9A 00 00 0C F2    call far 0xF20C:0x0000  ; Halt timers/DMA, reset video mask
F3A3:005E  9A 02 00 8E F3    call far 0xF38E:0x0002  ; Re-init CRTC & video registers
; Clear Bit Plane 1 (0x60000) and Bit Plane 2 (0x50000)
F3A3:0063  FC                cld
F3A3:0064  B8 00 60          mov   ax, 0x6000
F3A3:0067  8E C0             mov   es, ax
F3A3:0069  B8 00 00          mov   ax, 0x0000
F3A3:006C  B9 00 69          mov   cx, 0x6900        ; 53,760 bytes
F3A3:006F  BF 00 00          mov   di, 0x0000
F3A3:0072  F3 AB             rep   stosw
F3A3:0074  B9 00 69          mov   cx, 0x6900
F3A3:0077  BF 00 00          mov   di, 0x0000
F3A3:007A  B8 00 50          mov   ax, 0x5000
F3A3:007D  8E C0             mov   es, ax
F3A3:007F  B8 00 00          mov   ax, 0x0000
F3A3:0082  F3 AB             rep   stosw
F3A3:0084  9A 15 03 FA EC    call far 0xECFA:0x0315  ; Init diagnostic comm state
F3A3:0089  FB                sti
F3A3:008A  9A 00 00 33 EF    call far 0xEF33:0x0000  ; Enter diagnostic/boot-to-app dispatcher
F3A3:008F  F4                hlt

; =============================================================================
; 2. Application C Startup / CRT0 (E6E2:0000 / 0xE6E20)
; =============================================================================
; Entered from diagnostics when Executive commands transition to normal DSY
; operation. Receives init parameter pointer in DX:AX.
; -----------------------------------------------------------------------------
E6E2:0000  8B F0             mov   si, ax            ; Save init_params offset
E6E2:0002  B9 20 00          mov   cx, 0x0020        ; 32 interrupt vectors (INT 0..31)
E6E2:0005  2B FF             sub   di, di
E6E2:0007  8E DF             mov   ds, di            ; DS = 0x0000 (IVT)
E6E2:0009  C7 05 42 00       mov   word [di], 0x0042 ; Default ISR = E6E2:0042 (cli; hlt)
E6E2:000D  C7 45 02 E2 E6    mov   word [di+2], 0xE6E2
E6E2:0012  83 C7 04          add   di, 4
E6E2:0015  E2 F2             loop  0x0009
; Set up application stack: SS = 0x00B0, SP = (0x100 - 0xB0) << 4 = 0x0500
; Physical stack region: 0x00B00..0x01000 (1,280 bytes)
E6E2:0017  B8 B0 00          mov   ax, 0x00B0
E6E2:001A  8E D0             mov   ss, ax
E6E2:001C  F7 D8             neg   ax
E6E2:001E  05 00 01          add   ax, 0x0100
E6E2:0021  C1 E0 04          shl   ax, 4
E6E2:0024  8B E0             mov   sp, ax
E6E2:0026  FB                sti
; Copy 32-byte init parameter block from DX:SI to 0010:0000
E6E2:0027  8E DA             mov   ds, dx
E6E2:0029  B8 10 00          mov   ax, 0x0010
E6E2:002C  8E C0             mov   es, ax
E6E2:002E  BF 00 00          mov   di, 0x0000
E6E2:0031  FC                cld
E6E2:0032  B9 20 00          mov   cx, 0x0020
E6E2:0035  F3 A4             rep   movsb
; Call dsymain(0010:0000)
E6E2:0037  06                push  es
E6E2:0038  B8 00 00          mov   ax, 0x0000
E6E2:003B  50                push  ax
E6E2:003C  9A 00 00 41 E8    call far 0xE841:0x0000  ; dsymain(init_params)
E6E2:0041  F4                hlt

; Default unhandled interrupt trap (E6E2:0042)
E6E2:0042  FA                cli
E6E2:0043  F4                hlt

; =============================================================================
; 2b. Runtime Timer & Default IRET ISR Stubs (E6E7..E6EF / 0xE6E70..0xE6EF0)
; =============================================================================
; Installed by dsy_install_runtime_ivt() (E8E2:0000): disable timer & send EOI.
; --- ISR: Runtime Timer 0 (E6E7:0000 / 0xE6E70) ---
E6E7:0000  60                pusha
E6E7:0001  BA 56 FF          mov   dx, 0xFF56        ; I186_T0CON
E6E7:0004  B8 00 04          mov   ax, 0x0400        ; Halt Timer 0 (INH=1, EN=0)
E6E7:0007  EF                out   dx, ax
E6E7:0008  BA 22 FF          mov   dx, 0xFF22        ; I186_EOI
E6E7:000B  B8 00 80          mov   ax, 0x8000        ; Non-specific EOI
E6E7:000E  EF                out   dx, ax
E6E7:000F  61                popa
E6E7:0010  CF                iret

; --- ISR: Runtime Timer 1 (E6E9:0000 / 0xE6E90) ---
E6E9:0000  60                pusha
E6E9:0001  BA 5E FF          mov   dx, 0xFF5E        ; I186_T1CON
E6E9:0004  B8 00 04          mov   ax, 0x0400        ; Halt Timer 1
E6E9:0007  EF                out   dx, ax
E6E9:0008  BA 22 FF          mov   dx, 0xFF22        ; I186_EOI
E6E9:000B  B8 00 80          mov   ax, 0x8000        ; Non-specific EOI
E6E9:000E  EF                out   dx, ax
E6E9:000F  61                popa
E6E9:0010  CF                iret

; --- ISR: Runtime Timer 2 (E6EB:0000 / 0xE6EB0) ---
E6EB:0000  60                pusha
E6EB:0001  BA 66 FF          mov   dx, 0xFF66        ; I186_T2CON
E6EB:0004  B8 00 04          mov   ax, 0x0400        ; Halt Timer 2
E6EB:0007  EF                out   dx, ax
E6EB:0008  BA 22 FF          mov   dx, 0xFF22        ; I186_EOI
E6EB:000B  B8 00 80          mov   ax, 0x8000        ; Non-specific EOI
E6EB:000E  EF                out   dx, ax
E6EB:000F  61                popa
E6EB:0010  CF                iret

; --- ISR: Default Runtime IRET Stubs (E6ED:0000, E6EE:0000, E6EF:0000) ---
E6ED:0000  CF                iret
E6EE:0000  CF                iret
E6EF:0000  CF                iret

; =============================================================================
; 3. Runtime DMA & Executive IBCS ISRs (E6F0:0000..00BF / 0xE6F00)
; =============================================================================
; --- ISR: DMA0 Simple Completion (E6F0:0000) -> clears g_dma0_busy (0065:0000)
E6F0:0000  1E                push  ds
E6F0:0001  50                push  ax
E6F0:0002  57                push  di
E6F0:0003  52                push  dx
E6F0:0004  B8 65 00          mov   ax, 0x0065        ; IBCS state segment
E6F0:0007  8E D8             mov   ds, ax
E6F0:0009  BF 00 00          mov   di, 0x0000
E6F0:000C  C7 05 00 00       mov   word [di], 0      ; g_dma0_busy = 0
E6F0:0010  BA 22 FF          mov   dx, 0xFF22        ; 80186 EOI Register
E6F0:0013  B8 00 80          mov   ax, 0x8000        ; Non-specific EOI
E6F0:0016  EF                out   dx, ax
E6F0:0017  5A                pop   dx
E6F0:0018  5F                pop   di
E6F0:0019  58                pop   ax
E6F0:001A  1F                pop   ds
E6F0:001B  CF                iret

; --- ISR: DMA0 Executive Command RX (E6F0:001C) -> calls ibcs_rx_isr (E86D:0073)
E6F0:001C  1E                push  ds
E6F0:001D  06                push  es
E6F0:001E  60                pusha
E6F0:001F  9A 73 00 6D E8    call far 0xE86D:0x0073  ; ibcs_rx_isr()
E6F0:0024  BA 22 FF          mov   dx, 0xFF22        ; EOI
E6F0:0027  B8 00 80          mov   ax, 0x8000
E6F0:002A  EF                out   dx, ax
E6F0:002B  61                popa
E6F0:002C  07                pop   es
E6F0:002D  1F                pop   ds
E6F0:002E  CF                iret

; --- ISR: DMA0 Waveform Port RX (E6F0:002F) -> calls ibcs_wfm_isr (E86D:02BA)
E6F0:002F  1E                push  ds
E6F0:0030  06                push  es
E6F0:0031  60                pusha
E6F0:0032  9A BA 02 6D E8    call far 0xE86D:0x02BA  ; ibcs_wfm_isr()
E6F0:0037  BA 22 FF          mov   dx, 0xFF22        ; EOI
E6F0:003A  B8 00 80          mov   ax, 0x8000
E6F0:003D  EF                out   dx, ax
E6F0:003E  61                popa
E6F0:003F  07                pop   es
E6F0:0040  1F                pop   ds
E6F0:0041  CF                iret

; --- void dma0_start_io_to_mem(uint16_t io_port, void far *dst, uint16_t count, uint16_t ctrl)
; E6F0:0042: Programs 80186 DMA Channel 0 (0xFFC0..0xFFCA) and unmasks DMA0 IRQ.
; If dst == NULL, preserves existing D0DST/D0SRC and only reloads D0TC + D0CON!
E6F0:0042  55                push  bp
E6F0:0043  8B EC             mov   bp, sp
E6F0:0045  57                push  di
E6F0:0046  B8 65 00          mov   ax, 0x0065
E6F0:0049  8E D8             mov   ds, ax
E6F0:004B  BF 00 00          mov   di, 0x0000
E6F0:004E  C7 05 01 00       mov   word [di], 1      ; g_dma0_busy = 1
E6F0:0052  8B 46 08          mov   ax, [bp+8]        ; dst offset
E6F0:0055  0B 46 0A          or    ax, [bp+10]       ; dst segment
E6F0:0058  74 2F             je    0x0089            ; NULL dst -> continuation transfer
; Convert far pointer (seg:off) to 20-bit physical address (CX:AX)
E6F0:005A  8B 46 08          mov   ax, [bp+8]
E6F0:005D  8B 5E 0A          mov   bx, [bp+10]
E6F0:0060  C1 C3 04          rol   bx, 4
E6F0:0063  8B CB             mov   cx, bx
E6F0:0065  81 E3 F0 FF       and   bx, 0xFFF0
E6F0:0069  03 C3             add   ax, bx
E6F0:006B  83 D1 00          adc   cx, 0
E6F0:006E  81 E1 0F 00       and   cx, 0x000F
E6F0:0072  BA C4 FF          mov   dx, 0xFFC4        ; D0DSTL (Dest Phys Low)
E6F0:0075  EF                out   dx, ax
E6F0:0076  BA C6 FF          mov   dx, 0xFFC6        ; D0DSTH (Dest Phys High)
E6F0:0079  8B C1             mov   ax, cx
E6F0:007B  EF                out   dx, ax
E6F0:007C  BA C2 FF          mov   dx, 0xFFC2        ; D0SRCH = 0 (I/O space)
E6F0:007F  2B C0             sub   ax, ax
E6F0:0081  EF                out   dx, ax
E6F0:0082  BA C0 FF          mov   dx, 0xFFC0        ; D0SRCL = io_port (0x0200 or 0x0202)
E6F0:0085  8B 46 06          mov   ax, [bp+6]
E6F0:0088  EF                out   dx, ax
E6F0:0089  BA C8 FF          mov   dx, 0xFFC8        ; D0TC (Transfer Count)
E6F0:008C  8B 46 0C          mov   ax, [bp+12]
E6F0:008F  EF                out   dx, ax
E6F0:0090  BA CA FF          mov   dx, 0xFFCA        ; D0CON (Control: 0xAF47 or 0xEF47)
E6F0:0093  8B 46 0E          mov   ax, [bp+14]
E6F0:0096  EF                out   dx, ax
E6F0:0097  BA 34 FF          mov   dx, 0xFF34        ; DMA0CON: unmask, priority 4
E6F0:009A  B8 04 00          mov   ax, 0x0004
E6F0:009D  EF                out   dx, ax
E6F0:009E  5F                pop   di
E6F0:009F  8B E5             mov   sp, bp
E6F0:00A1  5D                pop   bp
E6F0:00A2  CB                retf

; --- ISR: DMA1 TX Completion (E6F0:00A3) -> clears g_dma1_busy (0065:0002)
E6F0:00A3  1E                push  ds
E6F0:00A4  50                push  ax
E6F0:00A5  57                push  di
E6F0:00A6  52                push  dx
E6F0:00A7  B8 65 00          mov   ax, 0x0065
E6F0:00AA  8E D8             mov   ds, ax
E6F0:00AC  BF 02 00          mov   di, 0x0002
E6F0:00AF  C7 05 00 00       mov   word [di], 0      ; g_dma1_busy = 0
E6F0:00B3  BA 22 FF          mov   dx, 0xFF22        ; EOI
E6F0:00B6  B8 00 80          mov   ax, 0x8000
E6F0:00B9  EF                out   dx, ax
E6F0:00BA  5A                pop   dx
E6F0:00BB  5F                pop   di
E6F0:00BC  58                pop   ax
E6F0:00BD  1F                pop   ds
E6F0:00BE  CF                iret

; =============================================================================
; 4. Diagnostic / POST ISRs (F3BF:007C..00ED / 0xF3C6C)
; =============================================================================
; Installed by F20C:0069 during POST and Extended Diagnostics:
;   INT  2 (0x0008) NMI     -> F3BF:00E5 (masks INT3 via 0xFF3E = 7)
;   INT  8 (0x0020) Timer 0 -> F3BF:009D (sets [0075:0000] = 1, EOI)
;   INT 10 (0x0028) DMA 0   -> F3BF:007C (EOI, calls ECFA:0083 diag comm handler)
;   INT 11 (0x002C) DMA 1   -> F3BF:0091 (EOI)
;   INT 18 (0x0048) Timer 1 -> F3BF:00B5 (sets [0075:0002] = 1, EOI)
;   INT 19 (0x004C) Timer 2 -> F3BF:00CD (sets [0075:0004] = 1, EOI)
; -----------------------------------------------------------------------------
F3BF:007C  FA                cli                     ; Diag DMA0 ISR (INT 10)
F3BF:007D  60                pusha
F3BF:007E  1E                push  ds
F3BF:007F  06                push  es
F3BF:0080  BA 22 FF          mov   dx, 0xFF22        ; EOI
F3BF:0083  B8 00 80          mov   ax, 0x8000
F3BF:0086  EF                out   dx, ax
F3BF:0087  9A 83 00 FA EC    call far 0xECFA:0x0083  ; diag_dma0_handler()
F3BF:008C  07                pop   es
F3BF:008D  1F                pop   ds
F3BF:008E  61                popa
F3BF:008F  FB                sti
F3BF:0090  CF                iret

F3BF:0091  FA                cli                     ; Diag DMA1 ISR (INT 11)
F3BF:0092  57                push  di
F3BF:0093  BA 22 FF          mov   dx, 0xFF22
F3BF:0096  B8 00 80          mov   ax, 0x8000
F3BF:0099  EF                out   dx, ax
F3BF:009A  5F                pop   di
F3BF:009B  FB                sti
F3BF:009C  CF                iret

F3BF:009D  FA                cli                     ; Diag Timer 0 ISR (INT 8)
F3BF:009E  60                pusha
F3BF:009F  B8 75 00          mov   ax, 0x0075
F3BF:00A2  8E D8             mov   ds, ax
F3BF:00A4  BF 00 00          mov   di, 0x0000
F3BF:00A7  C7 05 01 00       mov   word [di], 1      ; g_diag_timer0_fired = 1
F3BF:00AB  BA 22 FF          mov   dx, 0xFF22
F3BF:00AE  B8 00 80          mov   ax, 0x8000
F3BF:00B1  EF                out   dx, ax
F3BF:00B2  61                popa
F3BF:00B3  FB                sti
F3BF:00B4  CF                iret

F3BF:00B5  FA                cli                     ; Diag Timer 1 ISR (INT 18)
F3BF:00B6  60                pusha
F3BF:00B7  B8 75 00          mov   ax, 0x0075
F3BF:00BA  8E D8             mov   ds, ax
F3BF:00BC  BF 02 00          mov   di, 0x0002
F3BF:00BF  C7 05 01 00       mov   word [di], 1      ; g_diag_timer1_fired = 1
F3BF:00C3  BA 22 FF          mov   dx, 0xFF22
F3BF:00C6  B8 00 80          mov   ax, 0x8000
F3BF:00C9  EF                out   dx, ax
F3BF:00CA  61                popa
F3BF:00CB  FB                sti
F3BF:00CC  CF                iret

F3BF:00CD  FA                cli                     ; Diag Timer 2 ISR (INT 19)
F3BF:00CE  60                pusha
F3BF:00CF  B8 75 00          mov   ax, 0x0075
F3BF:00D2  8E D8             mov   ds, ax
F3BF:00D4  BF 04 00          mov   di, 0x0004
F3BF:00D7  C7 05 01 00       mov   word [di], 1      ; g_diag_timer2_fired = 1
F3BF:00DB  BA 22 FF          mov   dx, 0xFF22
F3BF:00DE  B8 00 80          mov   ax, 0x8000
F3BF:00E1  EF                out   dx, ax
F3BF:00E2  61                popa
F3BF:00E3  FB                sti
F3BF:00E4  CF                iret

F3BF:00E5  BA 3E FF          mov   dx, 0xFF3E        ; Diag NMI ISR (INT 2)
F3BF:00E8  B8 07 00          mov   ax, 0x0007        ; INT3CON = 7 (lowest prio)
F3BF:00EB  EF                out   dx, ax
F3BF:00EC  FB                sti
F3BF:00ED  CF                iret

; =============================================================================
; 5. Low-Level Runtime Helpers (E6FC:0000..013F, E710..E715)
; =============================================================================
; E6FC:0000  enable_irq()           : sti; retf
; E6FC:0002  disable_irq()          : cli; retf
; E6FC:0004  far_to_phys(far_ptr)   : DX:AX = ((seg << 4) + off) & 0xFFFFF
; E6FC:0023  phys_to_far(phys)      : DX:AX = normalized far pointer
; E6FC:0041  rol16(val, cnt)        : AX = rol(val, cnt & 15)
; E6FC:0053  ror16(val, cnt)        : AX = ror(val, cnt & 15)
; E6FC:0065  memset_w(val, dst, n)  : rep stosw
; E6FC:007E  memcpy_w(dst, src, n)  : cld; rep movsw
; E6FC:0097  memmove_w_rev(d, s, n) : std; rep movsw (backward overlap-safe)
; E6FC:00B9  memcpy_b(dst, src, n)  : cld; rep movsb
; E6FC:00D2  memcmp_w(a, b, n)      : repe cmpsw -> diff or 0
; E6FC:00F6  wait_vsync()           : Poll CRTC port 0x80 bit 5 rising edge
; E6FC:0104  ctrl_rmw(port,msk,val) : Read-modify-write shadowed port 0x10/0x12
;                                     (shadows at 00AE:0000 and 00AE:0002)
; E710:0000  inw(port, uint16_t *v) : *v = inw(port)
; E712:0000  outw(port, uint16_t v) : outw(port, v)
; E713:0000  inb(port, uint8_t *v)  : *v = inb(port)
; E715:0000  outb(port, uint8_t v)  : outb(port, v)
; -----------------------------------------------------------------------------
E6FC:00F6  BA 80 00          mov   dx, 0x0080        ; CRTC Status Port
E6FC:00F9  EC                in    al, dx
E6FC:00FA  A8 20             test  al, 0x20          ; Bit 5 = Vertical Retrace (VSync)
E6FC:00FC  75 FB             jne   0x00F9            ; Wait for VSync low (active scan)
E6FC:00FE  EC                in    al, dx
E6FC:00FF  A8 20             test  al, 0x20
E6FC:0101  74 FB             je    0x00FE            ; Wait for VSync rising edge
E6FC:0103  CB                retf
