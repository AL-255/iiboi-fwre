/**
 * @file crt_fpu_lib.c
 * @brief Tektronix 11801 Executive Processor — C Runtime Library & Intel 80287
 *        Floating-Point Coprocessor Support Routines.
 *
 * Common ROM segments:
 *   - F7DE : Low-level port I/O, interrupt disable/restore, and block memops
 *   - F8BE : printf / sprintf / vsprintf formatter (supports IEEE 754 +Inf/-Inf/NaN/Unnormal)
 *   - F98B : Standard C string library (strcpy, strncpy, strlen, strcmp, strcat)
 *   - F9A4 : DS-preserving far memcpy
 *   - F9CA : Intel 80287 hardware FPU helpers (called 1,221+ times across Bank 1 & Common!)
 *
 * Compiler Fingerprint:
 *   Intel iC-86 (Large Memory Model, 80186/80286 instruction set):
 *   - Function prologue: `push si; push di; push bp; mov bp, sp` (opcodes 56 57 55 8B EC)
 *   - Function epilogue: `mov sp, bp; pop bp; pop di; pop si; retf`
 *   - 32-bit far pointers returned in DX:AX; 64-bit doubles passed on stack / ST(0).
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

/* ============================================================================
 * 1. Block Memory & String Operations (F7DE, F98B, F9A4)
 * ============================================================================ */

/** @brief F7DE:0037 — Byte-wise far memcpy (`rep movsb`). */
void *memcpy_bytes(void *dst, const void *src, uint16_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    while (n--) *d++ = *s++;
    return dst;
}

/** @brief F7DE:0053 — Word-wise far memcpy (`rep movsw`). */
void *memcpy_words(void *dst, const void *src, uint16_t word_count)
{
    uint16_t *d = (uint16_t *)dst;
    const uint16_t *s = (const uint16_t *)src;
    while (word_count--) *d++ = *s++;
    return dst;
}

/** @brief F7DE:006F — Byte-wise far memset (`rep stosb`). */
void *memset_bytes(void *dst, uint8_t val, uint16_t n)
{
    uint8_t *d = (uint8_t *)dst;
    while (n--) *d++ = val;
    return dst;
}

/** @brief F7DE:008B — Word-wise far memset (`rep stosw`). */
void *memset_words(void *dst, uint16_t val, uint16_t word_count)
{
    uint16_t *d = (uint16_t *)dst;
    while (word_count--) *d++ = val;
    return dst;
}

/** @brief F7DE:00A7 — Byte search (`repne scasb`), returns index or -1. */
int16_t memchr_index(const uint8_t *buf, uint8_t target, uint16_t n)
{
    for (uint16_t i = 0; i < n; i++) {
        if (buf[i] == target) return (int16_t)i;
    }
    return -1;
}

/** @brief F98B:00A0 — Standard far strcpy. */
char *str_copy(char *dst, const char *src)
{
    char *ret = dst;
    while ((*dst++ = *src++) != '\0') {}
    return ret;
}

/** @brief F98B:00C1 — Standard far strncpy (zero-pads remainder). */
char *str_ncopy(char *dst, const char *src, uint16_t n)
{
    char *ret = dst;
    while (n > 0 && (*dst++ = *src++) != '\0') n--;
    while (n-- > 0) *dst++ = '\0';
    return ret;
}

/** @brief F98B:00E6 — Standard far strlen (`repne scasb`). */
uint16_t str_len(const char *s)
{
    uint16_t len = 0;
    while (s[len] != '\0') len++;
    return len;
}

/* ============================================================================
 * 2. Intel 80287 FPU Runtime Helpers (Segment F9CA)
 *
 * Called 1,029 times from Bank 1 (waveform math, measurements, scaling,
 * calibration) and 64 times from Common.
 *
 * Entry points:
 *   F9CA:0004  fpu_status_to_flags() : `fnstsw [sp]; pop ax; sahf; retf`
 *              Transfers 80287 C0/C2/C3 condition codes into 80286 FLAGS for
 *              branching after `fcom`/`fcomp`/`ftst` (called 310+ times).
 *   F9CA:0011  fpu_push_double()     : Pops return addr, allocates 8 bytes on
 *              stack, `fstp qword [sp]`, re-pushes return addr (called 832+ times!
 *              Used by iC-86 to pass `double` arguments by value on the stack).
 *   F9CA:0020  fpu_load_i16()        : `fild word [sp+4]`  (int16 -> ST(0))
 *   F9CA:0028  fpu_load_u16()        : zero-extend u16 -> `fild dword` (uint16 -> ST(0))
 *   F9CA:0041  fpu_load_i32()        : `fild dword [sp+4]` (int32 -> ST(0))
 *   F9CA:0049  fpu_load_u32()        : zero-extend u32 -> `fild qword` (uint32 -> ST(0))
 *   F9CA:006D  fpu_round_f32()       : `fld qword; fstp dword; fld dword` (double -> float)
 *   F9CA:0083  fpu_trunc_to_int()    : Sets 80287 CW to chop (truncate toward zero),
 *              executes `fistp`, restores CW (C float-to-int cast).
 * ============================================================================ */

/* ============================================================================
 * 3. Formatted Output / sprintf Family (Segment F8BE)
 *
 *   F8BE:0000  sprintf_a(buf, fmt, ...) -> returns buf (char *)
 *   F8BE:0025  sprintf_b(buf, fmt, ...) -> returns buf (char *) (195 calls in Bank 0)
 *   F8BE:004A  sprintf_len(buf, fmt, ...) -> returns chars written (end - buf)
 *   F8BE:008B  vsprintf_core(buf, va_list, flags) -> core engine supporting
 *              engineering notation (%6E), centered fields (%^10s), and 80287
 *              special strings ("{+ Infinity}", "{- Infinity}", "{+ NAN}", "{+ Unnormal}").
 * ============================================================================ */


/* ============================================================================
 * Complete Instruction-Lifted Common ROM Functions (16 functions)
 * Reconstructed directly from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief sub_F83A_0000 @ F83A:0000 (phys 0xF83A0, 1077 B, 397 insns)
 * @calls fpu_push_double(F9CA:0011), sub_F9C3_0000(F9C3:0000), sub_F83A_0435(F83A:0435)
 */
uint16_t sub_F83A_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0056U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xFF80U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x007FU)));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xc]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9C3U, 0x0000U); /* sub_F9C3_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x722U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x724U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (CMN_ZF(cpu)) goto L_007e;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x18U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0045U);
    if (CMN_ZF(cpu)) goto L_0059;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0046U);
    if (!CMN_ZF(cpu)) goto L_0066;
L_0059:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x55U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint8_t)((uint8_t)0x00U));
    goto L_0429;
L_0066:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), CMN_AL(cpu))));
    if (!CMN_ZF(cpu)) goto L_0066;
    goto L_0429;
L_007e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0089;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)((uint16_t)0x0006U));
L_0089:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xc]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xF83AU, 0x0435U); /* sub_F83A_0435 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x001AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0067U);
    if (!CMN_ZF(cpu)) goto L_011a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_00c4:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_00d1;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_00c4;
L_00d1:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!CMN_ZF(cpu)) goto L_00e1;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if (CMN_ZF(cpu)) goto L_00ef;
L_00e1:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_00ef;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_00d1;
L_00ef:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0xFFFDU);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0106;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0005U));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_010d;
L_0106:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)((uint16_t)0x0065U));
    goto L_011a;
L_010d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_011a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)((uint16_t)0x0000U));
L_011a:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x18U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0135;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2DU));
L_0135:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x014CU);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_013e:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_013e;
    if (CMN_ZF(cpu)) goto L_014a;
    goto L_0429;
L_014a:;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x8U)))); return cpu->ax;
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bp), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bp)), CMN_AH(cpu))));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si + 0x3U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si + 0x3U)), cpu->di)));
    if (CMN_ZF(cpu)) goto L_015e;
    if ((CMN_SF(cpu) != CMN_OF(cpu))) { cmn_tail_jump(cpu, 0xF83AU, 0x0161U); return cpu->ax; }
L_015e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_018c;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (CMN_ZF(cpu)) goto L_0174;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_018c;
L_0174:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x16U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ds));
L_0186:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_0429;
L_018c:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0015U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0195;
    goto L_0059;
L_0195:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_01be;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
L_01ae:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x56U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_01be;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_01ae;
L_01be:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0xFFEEU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x6FCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_01d9;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    goto L_01e0;
L_01d9:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0003U)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_01e0:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
L_01e3:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0213;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0208;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_01e3;
L_0208:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_01e3;
L_0213:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_023c;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2EU));
L_0224:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), CMN_AL(cpu))));
    if (!CMN_ZF(cpu)) goto L_0224;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
L_023c:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x6FCU)));
    cpu->bx = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + 0x762U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), CMN_AL(cpu))));
    if (!CMN_ZF(cpu)) goto L_026b;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_025e;
    goto L_0429;
L_025e:;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_misc_op(cpu, "cwde");
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_026b;
    goto L_0429;
L_026b:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    goto L_0186;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2EU));
L_0291:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_02d8;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_02b6;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_0291;
L_02b6:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_02cd;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)), (uint8_t)0x2EU);
    if (!CMN_ZF(cpu)) goto L_02d8;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_02d8;
L_02cd:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_0291;
L_02d8:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x45U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_02f2;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2BU));
    goto L_0303;
L_02f2:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2DU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
L_0303:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x6FEU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x6FEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_034c;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_034c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x700U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cmn_misc_op(cpu, "cwde");
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0030U);
    if (!CMN_ZF(cpu)) goto L_0360;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_0360;
L_034c:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x700U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
L_0360:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x700U)));
    cpu->ax = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    goto L_0186;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_038d;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0046U);
    if (!CMN_ZF(cpu)) goto L_038d;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_038f;
L_038d:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_038f:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_03a3;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_03cc;
L_03a3:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_03be;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_03c7;
L_03be:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
L_03c7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    if (!CMN_ZF(cpu)) goto L_03a3;
L_03cc:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0429;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03e0;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0429;
L_03e0:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2EU));
L_03e9:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0429;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0408;
L_03fd:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_03e9;
L_0408:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0423;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_03e9;
L_0423:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03fd;
L_0429:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F83A_0435 @ F83A:0435 (phys 0xF87D5, 923 B, 322 insns)
 * @calls fpu_status_to_flags(F9CA:0004), fpu_push_double(F9CA:0011), sub_F9CA_013E(F9CA:013E), fpu_trunc_to_int(F9CA:0083), sub_F9C6_0004(F9C6:0004), fpu_load_i16(F9CA:0020), far_00f8_3a07(00F8:3A07)
 */
uint16_t sub_F83A_0435(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0045U);
    if (CMN_ZF(cpu)) goto L_044b;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0046U);
    if (!CMN_ZF(cpu)) goto L_0450;
L_044b:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0452;
L_0450:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0452:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr cs:[0x702]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if (!CMN_CF(cpu)) goto L_046b;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_046d;
L_046b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_046d:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x1CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0479;
    goto L_068b;
L_0479:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fchs");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp + 0xe]");
L_0484:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x013EU); /* sub_F9CA_013E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x14]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr [bp - 0xc]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdiv qword ptr cs:[0x70a]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x0083U); /* fpu_trunc_to_int */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF9C6U, 0x0004U); /* sub_F9C6_0004 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdivr qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr cs:[0x712]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if (CMN_CF(cpu)) goto L_04df;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_04ff;
L_04df:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr cs:[0x71a]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fmul qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fst qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr cs:[0x712]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if (!CMN_CF(cpu)) goto L_04ff;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_04df;
L_04ff:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x18U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x0083U); /* fpu_trunc_to_int */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x22U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0066U);
    if (CMN_ZF(cpu)) goto L_0549;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0067U);
    if (!CMN_ZF(cpu)) goto L_0554;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0554;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0005U));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0554;
L_0549:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    goto L_057e;
L_0554:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0045U);
    if (!CMN_ZF(cpu)) goto L_057b;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_057b;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)), (uint16_t)0x0003U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_057e;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0012U));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x6FCU)));
    cpu->cx = (uint16_t)(cpu->dx);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->cx));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_057e;
L_057b:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
L_057e:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_058b;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    goto L_0596;
L_058b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0011U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0596;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0011U));
L_0596:;
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->di));
L_0598:;
    (void)cmn_sub16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_05df;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xF9CAU, 0x0020U); /* fpu_load_i16 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x1c]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fsub qword ptr [bp - 0x1c]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fmul qword ptr cs:[0x71a]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x0083U); /* fpu_trunc_to_int */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    goto L_0598;
L_05df:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x00U));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0005U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_063a;
L_05ea:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x22U)));
    if (!CMN_ZF(cpu)) goto L_05fa;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U)));
    if (CMN_ZF(cpu)) goto L_0612;
L_05fa:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_inc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->bx))));
    cmn_misc_op(cpu, "cwde");
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0039U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0612;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x30U));
    goto L_05ea;
L_0612:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x22U)));
    if (!CMN_ZF(cpu)) goto L_063a;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U)));
    if (!CMN_ZF(cpu)) goto L_063a;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_063a;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x31U));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x18U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)))));
L_063a:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0646;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0658;
L_0646:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0065U);
    if (CMN_ZF(cpu)) goto L_064f;
    goto L_06ef;
L_064f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0658;
    goto L_06ef;
L_0658:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x22U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_0667:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x22U)));
    if (!CMN_ZF(cpu)) goto L_0677;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U)));
    if (CMN_ZF(cpu)) goto L_06ef;
L_0677:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx - 0x1U)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_06ef;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x00U));
    goto L_0667;
L_068b:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xe]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr cs:[0x702]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if (CMN_ZF(cpu)) goto L_069f;
    goto L_0484;
L_069f:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x18U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x22U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
L_06af:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_06c3;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_06cf;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x16U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)))));
    goto L_06d4;
L_06c3:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0065U);
    if (!CMN_ZF(cpu)) goto L_06d4;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_06d4;
L_06cf:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x16U), (uint16_t)((uint16_t)0x0001U));
L_06d4:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x16U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_06e9;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x30U));
    goto L_06d4;
L_06e9:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x00U));
L_06ef:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x20U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x22U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    if (!CMN_OF(cpu)) goto L_06af;
    if (!CMN_SF(cpu)) goto L_0717;
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    { uint16_t _tmp = cpu->bx; cpu->bx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
L_0717:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_DH(cpu))));
    cmn_misc_op(cpu, "aas");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x40U)));
    if (CMN_OF(cpu)) { cmn_tail_jump(cpu, 0xF83AU, 0x072BU); return cpu->ax; }
    (void)cmn_sub8(cpu, CMN_BH(cpu), CMN_AL(cpu));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_072f;
    (void)cmn_sub8(cpu, CMN_BH(cpu), CMN_AL(cpu));
    (void)cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), cpu->ax);
    (void)cmn_sub8(cpu, CMN_BH(cpu), CMN_AL(cpu));
    { uint16_t _tmp = cpu->dx; cpu->dx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
L_072f:;
    cpu->es = (uint16_t)(cmn_pop(cpu));
    (void)cmn_sub8(cpu, CMN_BH(cpu), CMN_AL(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_far_call(cpu, 0x00F8U, 0x3A07U); /* far_00f8_3a07 */
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x3A07U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x3A07U)), CMN_AH(cpu))));
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_CF);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)((uint8_t)0x07U));
    (void)cmn_sub8(cpu, CMN_BH(cpu), CMN_AL(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(cmn_rol16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint8_t)((uint8_t)0x3AU))));
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_CF);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_misc_op(cpu, "popaw");
    if (CMN_OF(cpu)) { cmn_tail_jump(cpu, 0xF83AU, 0x07D4U); return cpu->ax; }
    cmn_sw_int(cpu, 0x6DU);
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4DU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4DU)), CMN_CH(cpu))));
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->sp));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
    return cpu->ax;
}

/**
 * @brief sub_F8B7_0000 @ F8B7:0000 (phys 0xF8B70, 64 B, 27 insns)
 * @calls fpu_status_to_flags(F9CA:0004)
 */
uint16_t sub_F8B7_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr cs:[0x2a]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if (!CMN_CF(cpu)) goto L_0021;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fchs");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp + 0xa]");
L_0021:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F8BB_0000 @ F8BB:0000 (phys 0xF8BB0, 48 B, 22 insns)
 * @calls fpu_push_double(F9CA:0011), sub_F9CA_016E(F9CA:016E)
 */
uint16_t sub_F8BB_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x016EU); /* sub_F9CA_016E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp + 0xa]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 8]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sprintf_a @ F8BE:0000 (phys 0xF8BE0, 37 B, 19 insns)
 * @calls vsprintf_core(F8BE:008B)
 */
uint16_t cmn_f8be_0000_sprintf_a(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF8BEU, 0x008BU); /* vsprintf_core */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sprintf_b @ F8BE:0025 (phys 0xF8C05, 37 B, 19 insns)
 * @calls vsprintf_core(F8BE:008B)
 */
uint16_t cmn_f8be_0025_sprintf_b(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF8BEU, 0x008BU); /* vsprintf_core */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sprintf_len @ F8BE:004A (phys 0xF8C2A, 34 B, 18 insns)
 * @calls vsprintf_core(F8BE:008B)
 */
uint16_t cmn_f8be_004a_sprintf_len(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF8BEU, 0x008BU); /* vsprintf_core */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F8BE_006C @ F8BE:006C (phys 0xF8C4C, 31 B, 17 insns)
 * @calls vsprintf_core(F8BE:008B)
 */
uint16_t sub_F8BE_006C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF8BEU, 0x008BU); /* vsprintf_core */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief vsprintf_core @ F8BE:008B (phys 0xF8C6B, 2680 B, 991 insns)
 * @calls sub_F8BE_0B03(F8BE:0B03), sub_F8BE_0BAA(F8BE:0BAA), fpu_load_i32(F9CA:0041), fpu_push_double(F9CA:0011), sub_F83A_0000(F83A:0000), fpu_status_to_flags(F9CA:0004), sub_F98B_0102(F98B:0102), sub_F9E6_0078(F9E6:0078), ... (+5 more)
 */
uint16_t cmn_f8be_008b_vsprintf_core(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0080U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0004U)));
L_00c3:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0025U);
    if (CMN_ZF(cpu)) goto L_00ec;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if (!CMN_ZF(cpu)) goto L_00e7;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    goto L_0afd;
L_00e7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    goto L_00c3;
L_00ec:;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x002DU);
    if (!CMN_ZF(cpu)) goto L_0117;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0001U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
L_010d:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    goto L_012b;
L_0117:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x005EU);
    if (!CMN_ZF(cpu)) goto L_0126;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    goto L_010d;
L_0126:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0000U));
L_012b:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0023U);
    if (!CMN_ZF(cpu)) goto L_0135;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0137;
L_0135:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0137:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0149;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
L_0149:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0030U);
    if (!CMN_ZF(cpu)) goto L_015e;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0030U);
    goto L_0161;
L_015e:;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
L_0161:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x002AU);
    if (!CMN_ZF(cpu)) goto L_0190;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0183;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
L_0183:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    goto L_01c5;
L_0190:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x002EU);
    if (CMN_ZF(cpu)) goto L_01c5;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0000U));
L_019a:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0030U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01c5;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0039U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_01c5;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xC60U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    goto L_019a;
L_01c5:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x002EU);
    if (!CMN_ZF(cpu)) goto L_01cf;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_01d1;
L_01cf:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_01d1:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0254;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x002AU);
    if (!CMN_ZF(cpu)) goto L_0201;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    goto L_0254;
L_0201:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)((uint16_t)0x0001U));
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x002DU);
    if (!CMN_ZF(cpu)) goto L_021b;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
L_021b:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_0220:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0030U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_024b;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0039U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_024b;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xC60U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    goto L_0220;
L_024b:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cmn_imul16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
L_0254:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x006CU);
    if (!CMN_ZF(cpu)) goto L_027f;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    cpu->si = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0064U);
    if (CMN_ZF(cpu)) goto L_0278;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x006FU);
    if (CMN_ZF(cpu)) goto L_0278;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0075U);
    if (CMN_ZF(cpu)) goto L_0278;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0078U);
    if (!CMN_ZF(cpu)) goto L_027f;
L_0278:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0xFFDFU));
    cpu->si = (uint16_t)(cpu->ax);
L_027f:;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x74U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0044U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0034U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_029d;
    goto L_09f9;
L_029d:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2A6U)))); return cpu->ax;
    cpu->dx = (uint16_t)(cmn_add16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(0U + 0U + 0x9F905BFU))));
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->ax));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x9U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x9U)), cpu->ax)));
    cmn_str_op(cpu, "scasw ax, word ptr es:[di]");
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->bx)));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x9U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x9U)), cpu->cx)));
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->dx)));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x9U))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x9U)), cpu->cx)));
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3U)), cpu->bx)));
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cpu->bp = (uint16_t)(cmn_or16(cpu, cpu->bp, cpu->bx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx - 0x6F7U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx - 0x6F7U)), cpu->cx)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x3U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x3U)), cpu->cx)));
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    cpu->cx = (uint16_t)(cmn_or16(cpu, cpu->cx, cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x3U), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x3U)), cpu->sp)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0330;
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2DU));
L_0330:;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U))));
L_0337:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0B03U); /* sub_F8BE_0B03 */
L_0342:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_0345:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    goto L_0a06;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
L_0351:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    goto L_0337;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    goto L_0351;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    goto L_0351;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0004U)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint16_t)0x0000U);
    if (!CMN_SF(cpu)) goto L_0395;
    cpu->dx = (uint16_t)(cmn_neg16(cpu, cpu->dx));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, (uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2DU));
L_0395:;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0BAAU); /* sub_F8BE_0BAA */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_0345;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), cpu->ax)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), cpu->ax)));
    goto L_0a06;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_03cc;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    goto L_03cf;
L_03cc:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
L_03cf:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0004U)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03ed;
    goto L_04da;
L_03ed:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint16_t)0x0000U);
    if (!CMN_SF(cpu)) goto L_03f8;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_03fa;
L_03f8:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_03fa:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0414;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    cpu->dx = (uint16_t)(cmn_neg16(cpu, cpu->dx));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, (uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->dx));
L_0414:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0478;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0425;
    cpu->di = (uint16_t)((uint16_t)0x0008U);
    goto L_0428;
L_0425:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)));
L_0428:;
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC6AU)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0442;
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0478;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC68U)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0478;
L_0442:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0453;
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    goto L_0456;
L_0453:;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
L_0456:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0BAAU); /* sub_F8BE_0BAA */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    goto L_04ce;
L_0478:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0497;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    cpu->dx = (uint16_t)(cmn_neg16(cpu, cpu->dx));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, (uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF9CAU, 0x0041U); /* fpu_load_i32 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_049b;
L_0497:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild dword ptr [bp - 0x34]");
L_049b:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x80]");
    cpu->ax = (uint16_t)((uint16_t)0xFFEEU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x80]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x00C5U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF83AU, 0x0000U); /* sub_F83A_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ds = (uint16_t)(cpu->dx);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
L_04ce:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0003U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    goto L_0a06;
L_04da:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)), (uint16_t)0x0000U);
    if (!CMN_SF(cpu)) goto L_04e5;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_04e7;
L_04e5:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_04e7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0504;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    cpu->dx = (uint16_t)(cmn_neg16(cpu, cpu->dx));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, (uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)))));
L_0504:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0561;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0515;
    cpu->di = (uint16_t)((uint16_t)0x0008U);
    goto L_0518;
L_0515:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)));
L_0518:;
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC6AU)));
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0532;
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0561;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC68U)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0561;
L_0532:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0541;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2DU));
L_0541:;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0BAAU); /* sub_F8BE_0BAA */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    goto L_05b7;
L_0561:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0580;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    cpu->dx = (uint16_t)(cmn_neg16(cpu, cpu->dx));
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cpu->dx = (uint16_t)(cmn_sbb16(cpu, cpu->dx, (uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF9CAU, 0x0041U); /* fpu_load_i32 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_0584;
L_0580:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild dword ptr [bp - 0x34]");
L_0584:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x80]");
    cpu->ax = (uint16_t)((uint16_t)0xFFEEU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x80]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x0045U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF83AU, 0x0000U); /* sub_F83A_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ds = (uint16_t)(cpu->dx);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
L_05b7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0xFFFFU));
    goto L_0a06;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_05cd;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    goto L_05d0;
L_05cd:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
L_05d0:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [di]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0604;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldz");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_05fa;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
L_05fa:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0003U)));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, (uint16_t)0x0080U));
    goto L_0615;
L_0604:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldz");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0615;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7CU), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7CU)))));
L_0615:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7CU))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xF83AU, 0x0000U); /* sub_F83A_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ds = (uint16_t)(cpu->dx);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7EU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0650;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0652;
L_0650:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0652:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_065c;
    goto L_0736;
L_065c:;
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_far_call(cpu, 0xF98BU, 0x0102U); /* sub_F98B_0102 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_067b;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_067d;
L_067b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_067d:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0687;
    goto L_0736;
L_0687:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0695;
    goto L_0722;
L_0695:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x2EU);
    if (CMN_ZF(cpu)) goto L_0687;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x35U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0687;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)(cpu->dx));
L_06b1:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    if (CMN_CF(cpu)) goto L_06de;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x2EU);
    if (!CMN_ZF(cpu)) goto L_06c9;
L_06c4:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU)))));
    goto L_06b1;
L_06c9:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_inc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    cmn_misc_op(cpu, "cwde");
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0039U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_06de;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    goto L_06c4;
L_06de:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    if (!CMN_CF(cpu)) goto L_0687;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)(cpu->dx));
L_06f8:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    if (!CMN_ZF(cpu)) goto L_0708;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    if (CMN_ZF(cpu)) goto L_0719;
L_0708:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7AU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx - 0x1U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU)))));
    goto L_06f8;
L_0719:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    goto L_0687;
L_0722:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0736;
L_0728:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_0736;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_0728;
L_0736:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)), (uint8_t)0x2EU);
    if (!CMN_ZF(cpu)) goto L_0742;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
L_0742:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_076f;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) goto L_076f;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_076f;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x2DU);
    if (!CMN_ZF(cpu)) goto L_076f;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->di = (uint16_t)(cmn_inc16(cpu, cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
L_076f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0785;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0008U)));
L_0779:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0782;
    goto L_0a06;
L_0782:;
    goto L_05b7;
L_0785:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)((uint16_t)0x0045U);
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_07a2;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    goto L_07a5;
L_07a2:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
L_07a5:;
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_07b2;
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
L_07b2:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [di]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0008U)));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_07fc;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, (uint16_t)0x0080U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0003U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldz");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_07f5;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fchs");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    goto L_07f8;
L_07f5:;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
L_07f8:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_0843;
L_07fc:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldz");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0821;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fchs");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2DU));
L_0821:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr cs:[0xc62]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0840;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0004U); /* fpu_status_to_flags */
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0843;
L_0840:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)))));
L_0843:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0892;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9E6U, 0x0078U); /* sub_F9E6_0078 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fisub word ptr [bp - 0x1c]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xF9CAU, 0x0083U); /* fpu_trunc_to_int */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0897;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U)));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0897;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x76U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0897;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    goto L_0897;
L_0892:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)((uint16_t)0xFFEEU));
L_0897:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xF83AU, 0x0000U); /* sub_F83A_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ds = (uint16_t)(cpu->dx);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_08ea;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U))));
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_far_call(cpu, 0xF7DEU, 0x006FU); /* memset_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
    goto L_0916;
L_08ea:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_08f3;
    goto L_0779;
L_08f3:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x2DU);
    if (CMN_ZF(cpu)) goto L_08fe;
    goto L_0779;
L_08fe:;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint8_t)0x30U);
    if (CMN_ZF(cpu)) goto L_0907;
    goto L_0779;
L_0907:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
L_0916:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_0779;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
L_091f:;
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF8BEU, 0x0BAAU); /* sub_F8BE_0BAA */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_093c:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0004U)));
    goto L_0a06;
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    goto L_091f;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    goto L_091f;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0957;
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, (uint16_t)0x0080U));
L_0957:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [di]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0008U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xF83AU, 0x0000U); /* sub_F83A_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ds = (uint16_t)(cpu->dx);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ds));
L_098a:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_0a06;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (!CMN_ZF(cpu)) goto L_09a9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0C66U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->cs));
L_09a9:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0004U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_far_call(cpu, 0xF98BU, 0x0164U); /* sub_F98B_0164 */
    goto L_0342;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x34U))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    goto L_098a;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF8BEU, 0x008BU); /* vsprintf_core */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_093c;
L_09f9:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    goto L_00c3;
L_0a06:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0a22;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0xFFFFU);
    if (CMN_ZF(cpu)) goto L_0a22;
    cpu->ax = (uint16_t)((uint16_t)0x00F0U);
    goto L_0a29;
L_0a22:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U))));
    cmn_misc_op(cpu, "cwde");
L_0a29:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0a3e;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
L_0a3e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0a85;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA4FU)))); return cpu->ax;
    cmn_push(cpu, (uint16_t)(cpu->bp));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0xAU)))));
    cmn_misc_op(cpu, "insb byte ptr es:[di], dx");
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_or8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x21BAU)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0000U));
    goto L_0a85;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    goto L_0a82;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xC64U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xC64U)));
L_0a82:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
L_0a85:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0aa5;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF7DEU, 0x006FU); /* memset_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
L_0aa5:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)))));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0ad7;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF98BU, 0x00C1U); /* str_ncopy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
L_0ad7:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0ae0;
    goto L_00c3;
L_0ae0:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF7DEU, 0x006FU); /* memset_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), cpu->ax)));
    goto L_00c3;
L_0afd:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F8BE_0B03 @ F8BE:0B03 (phys 0xF96E3, 167 B, 69 insns)
 */
uint16_t sub_F8BE_0B03(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x00U));
L_0b22:;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_div16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0b5a;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_div16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->bx = (uint16_t)(cpu->dx);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + 0xC8CU))));
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(CMN_AL(cpu)));
    cpu->si = (uint16_t)(cpu->di);
    goto L_0b22;
L_0b5a:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + 0xC8CU))));
L_0b70:;
    cmn_misc_op(cpu, "cwde");
    cpu->cx = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_CL(cpu)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0b98;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->bx))));
    goto L_0b70;
L_0b98:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F8BE_0BAA @ F8BE:0BAA (phys 0xF978A, 246 B, 84 insns)
 * @calls sub_F9A4_0118(F9A4:0118), sub_F9A4_01A8(F9A4:01A8)
 */
uint16_t sub_F8BE_0BAA(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
L_0bc9:;
    cpu->ax = (uint16_t)(cpu->si);
    cmn_misc_op(cpu, "cdq");
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xF9A4U, 0x0118U); /* sub_F9A4_0118 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (CMN_ZF(cpu)) goto L_0c22;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_misc_op(cpu, "cdq");
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xF9A4U, 0x01A8U); /* sub_F9A4_01A8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bx = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + 0xC8CU))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(cpu->dx));
    goto L_0bc9;
L_0c22:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->bx = (uint16_t)(cpu->ax);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + 0xC8CU))));
L_0c32:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (CMN_ZF(cpu)) goto L_0c4d;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    goto L_0c32;
L_0c4d:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_CH(cpu))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_out16((uint16_t)((uint8_t)0x03U), cpu->ax);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_F988_0000 @ F988:0000 (phys 0xF9880, 48 B, 17 insns)
 */
uint16_t sub_F988_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0017;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0020U)));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    goto L_0020;
L_0017:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
L_0020:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F9EB_0000 @ F9EB:0000 (phys 0xF9EB0, 20 B, 12 insns)
 * @calls far_f9f4_0458(F9F4:0458)
 */
uint16_t sub_F9EB_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9F4U, 0x0458U); /* far_f9f4_0458 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_F9F4_000E @ F9F4:000E (phys 0xF9F4E, 3410 B, 415 insns)
 */
uint16_t sub_F9F4_000E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->ds));
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0076U));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)((uint16_t)0x006EU);
    cpu->ax = (uint16_t)((uint16_t)0xFA8AU);
    cpu->ds = (uint16_t)(cpu->ax);
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstcw word ptr [bp + 0x18]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldcw word ptr [0x1d0]");
L_0026:;
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    cpu->bx = (uint16_t)((uint16_t)0x004EU);
    cmn_near_call(cpu, 0xF9F4U, 0x058AU); /* near_f9f4_058a */
    CMN_SET_HI(cpu->ax, (uint8_t)(CMN_AL(cpu)));
    CMN_SET_HI(cpu->dx, (uint8_t)(CMN_DL(cpu)));
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_CF);
    cpu->bx = (uint16_t)((uint16_t)0x005EU);
    cmn_near_call(cpu, 0xF9F4U, 0x058AU); /* near_f9f4_058a */
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_AH(cpu))));
    cpu->bx = (uint16_t)(cpu->ax);
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_xor8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)))); return cpu->ax;
    cmn_near_call(cpu, 0xF9F4U, 0x01E3U); /* near_f9f4_01e3 */
    if (CMN_CF(cpu)) goto L_009c;
    goto L_0096;
    cmn_near_call(cpu, 0xF9F4U, 0x01E3U); /* near_f9f4_01e3 */
    if (CMN_CF(cpu)) goto L_00b0;
    goto L_00aa;
    cmn_near_call(cpu, 0xF9F4U, 0x01E3U); /* near_f9f4_01e3 */
    if (!CMN_CF(cpu)) goto L_00c8;
    goto L_00b0;
    cmn_near_call(cpu, 0xF9F4U, 0x01E3U); /* near_f9f4_01e3 */
    if (!CMN_CF(cpu)) goto L_00c8;
    goto L_009c;
    cmn_near_call(cpu, 0xF9F4U, 0x01E3U); /* near_f9f4_01e3 */
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_shr8(cpu, CMN_BH(cpu), (uint8_t)((uint8_t)0x01U))));
    if (CMN_CF(cpu)) goto L_0068;
    cmn_tail_jump(cpu, 0xF9F4U, 0x0862U); return cpu->ax;
L_0068:;
    cmn_tail_jump(cpu, 0xF9F4U, 0x0824U); return cpu->ax;
    cmn_near_call(cpu, 0xF9F4U, 0x01E3U); /* near_f9f4_01e3 */
    goto L_00b0;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp st(2)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U))));
    cmn_misc_op(cpu, "sahf");
    if (CMN_ZF(cpu)) goto L_00c8;
    if (CMN_CF(cpu)) goto L_0096;
    goto L_00aa;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fcomp st(2)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U))));
    cmn_misc_op(cpu, "sahf");
    if (CMN_ZF(cpu)) goto L_00c8;
    if (CMN_CF(cpu)) goto L_00aa;
L_0096:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x19U)), (uint8_t)0x10U);
    if (CMN_ZF(cpu)) goto L_00c8;
L_009c:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld xword ptr [0x1dc]");
    goto L_01d4;
L_00aa:;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x19U)), (uint8_t)0x10U);
    if (CMN_ZF(cpu)) goto L_00c8;
L_00b0:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldz");
    goto L_01d4;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    goto L_01d4;
L_00c8:;
    cmn_tail_jump(cpu, 0xF9F4U, 0x0632U); return cpu->ax;
    (void)cmn_and8(cpu, CMN_DH(cpu), (uint8_t)0x0DU);
    if (!CMN_ZF(cpu)) goto L_00e5;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "ftst");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U)), (uint8_t)0x40U);
    if (!CMN_ZF(cpu)) goto L_00e2;
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), (uint8_t)0x84U)));
    goto L_00e5;
L_00e2:;
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), (uint8_t)0x88U)));
L_00e5:;
    (void)cmn_and8(cpu, CMN_DL(cpu), (uint8_t)0x0DU);
    if (!CMN_ZF(cpu)) goto L_0105;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fincstp");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "ftst");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdecstp");
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U)), (uint8_t)0x40U);
    if (!CMN_ZF(cpu)) goto L_0102;
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), (uint8_t)0x84U)));
    goto L_0105;
L_0102:;
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), (uint8_t)0x88U)));
L_0105:;
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_DH(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x0FU)));
    cpu->bx = (uint16_t)((uint16_t)0x004EU);
    cmn_misc_op(cpu, "xlatb");
    CMN_SET_HI(cpu->ax, (uint8_t)(CMN_AL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(CMN_DL(cpu)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x0FU)));
    cpu->bx = (uint16_t)((uint16_t)0x005EU);
    cmn_misc_op(cpu, "xlatb");
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x24U);
    if (CMN_CF(cpu)) goto L_0120;
    (void)cmn_sub8(cpu, CMN_AH(cpu), (uint8_t)0x06U);
    if (!CMN_CF(cpu)) goto L_012a;
L_0120:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_AH(cpu))));
    cpu->bx = (uint16_t)(cpu->ax);
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_xor8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)))); return cpu->ax;
L_012a:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnclex");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fist dword ptr [bp + 4]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x2U))));
    (void)cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x01U);
    if (!CMN_ZF(cpu)) goto L_00c8;
    (void)cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x20U);
    if (!CMN_ZF(cpu)) goto L_00c8;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x6U)));
    goto L_0232;
    cmn_near_call(cpu, 0xF9F4U, 0x01E3U); /* near_f9f4_01e3 */
    if (CMN_CF(cpu)) goto L_0154;
    cmn_tail_jump(cpu, 0xF9F4U, 0x0632U); return cpu->ax;
L_0154:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp xword ptr [bp + 4]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld st(1)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fabs");
    cmn_near_call(cpu, 0xF9F4U, 0x04FAU); /* near_f9f4_04fa */
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "ficom word ptr [0x24a]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U))));
    cmn_misc_op(cpu, "sahf");
    if (CMN_CF(cpu)) goto L_01a8;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "ficom word ptr [0x24c]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U))));
    cmn_misc_op(cpu, "sahf");
    if (!CMN_CF(cpu)) goto L_01b2;
    cmn_near_call(cpu, 0xF9F4U, 0x08B4U); /* near_f9f4_08b4 */
    if (CMN_ZF(cpu)) goto L_019c;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x2U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x10U)));
    if (CMN_ZF(cpu)) goto L_01a2;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)), CMN_AL(cpu))));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x18U)), CMN_AL(cpu));
    if (!CMN_ZF(cpu)) goto L_01a2;
    goto L_01ca;
L_019c:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "faddp st(1)");
L_01a2:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(1)");
    goto L_01d4;
    /* nop */
L_01a8:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fldz");
    CMN_SET_LO(cpu->ax, (uint8_t)((uint8_t)0x10U));
    goto L_01bc;
L_01b2:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld xword ptr [0x1dc]");
    CMN_SET_LO(cpu->ax, (uint8_t)((uint8_t)0x08U));
L_01bc:;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)), CMN_AL(cpu))));
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x18U)), CMN_AL(cpu));
    if (CMN_ZF(cpu)) goto L_01ca;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(1)");
    goto L_01d4;
    /* nop */
L_01ca:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld xword ptr [bp + 4]");
    cmn_tail_jump(cpu, 0xF9F4U, 0x063EU); return cpu->ax;
L_01d4:;
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_shr8(cpu, CMN_BH(cpu), (uint8_t)((uint8_t)0x01U))));
    if (!CMN_CF(cpu)) goto L_01db;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fchs");
L_01db:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp), (uint16_t)((uint16_t)0xFFFFU));
    cmn_tail_jump(cpu, 0xF9F4U, 0x063EU); return cpu->ax;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld st(1)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fprem");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "ftst");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    (void)cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x04U);
    if (!CMN_ZF(cpu)) goto L_0215;
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x3U)), (uint8_t)0x40U);
    if (CMN_ZF(cpu)) goto L_0217;
    (void)cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x02U);
    if (CMN_ZF(cpu)) goto L_0215;
    (void)cmn_and8(cpu, CMN_DL(cpu), (uint8_t)0x02U);
    if (CMN_ZF(cpu)) goto L_0215;
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_inc8(cpu, CMN_BH(cpu))));
L_0215:;
    cpu->flags = (uint16_t)(cpu->flags | CMN_FLAG_CF);
    return cpu->ax;
L_0217:;
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_CF);
    return cpu->ax;
    cpu->si = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_misc_op(cpu, "cdq");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (!CMN_ZF(cpu)) goto L_022c;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    return cpu->ax;
L_022c:;
    cpu->si = (uint16_t)((uint16_t)0x0070U);
    cmn_tail_jump(cpu, 0xF9F4U, 0x086EU); return cpu->ax;
L_0232:;
    (void)cmn_and16(cpu, cpu->dx, cpu->dx);
    if (CMN_SF(cpu)) goto L_0240;
    cpu->ax = (uint16_t)(cpu->di);
    if (CMN_ZF(cpu)) goto L_023d;
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AH(cpu), (uint8_t)0x80U)));
L_023d:;
    goto L_02c8;
L_0240:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld st(0)");
    cmn_near_call(cpu, 0xF9F4U, 0x04D8U); /* near_f9f4_04d8 */
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fxtract");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fxch st(1)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fist word ptr [bp + 2]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fadd st(2)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fchs");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(2)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdivrp st(1)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fscale");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fst st(1)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp xword ptr [bp + 4]");
    cmn_misc_op(cpu, "wait");
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AH(cpu), (uint8_t)0x7FU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x2U))));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x7FFFU);
    if (!CMN_CF(cpu)) goto L_0292;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld xword ptr [bp + 4]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "faddp st(1)");
    goto L_02a0;
L_0292:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild word ptr [0x24c]");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fxch st(1)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fscale");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(1)");
L_02a0:;
    (void)cmn_sub16(cpu, cpu->dx, (uint16_t)0xFFFFU);
    cpu->ax = (uint16_t)(cpu->di);
    if (CMN_ZF(cpu)) goto L_02ad;
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AH(cpu), (uint8_t)0x80U)));
    goto L_02af;
L_02ad:;
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
L_02af:;
    cmn_near_call(cpu, 0xF9F4U, 0x0339U); /* near_f9f4_0339 */
    goto L_02cb;
    /* nop */
    (void)cmn_and16(cpu, cpu->dx, cpu->dx);
    if (CMN_ZF(cpu)) goto L_02c1;
    if (CMN_SF(cpu)) goto L_02f4;
L_02bb:;
    cmn_near_call(cpu, 0xF9F4U, 0x0352U); /* near_f9f4_0352 */
    goto L_0026;
L_02c1:;
    (void)cmn_sub16(cpu, cpu->di, (uint16_t)0x0040U);
    if (!CMN_CF(cpu)) goto L_02bb;
    cpu->ax = (uint16_t)(cpu->di);
L_02c8:;
    cmn_near_call(cpu, 0xF9F4U, 0x0331U); /* near_f9f4_0331 */
L_02cb:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x2U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_and8(cpu, CMN_AL(cpu), (uint8_t)0x3DU)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1AU)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x18U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_not8(cpu, CMN_AH(cpu))));
    (void)cmn_and8(cpu, CMN_AH(cpu), CMN_AL(cpu));
    if (!CMN_ZF(cpu)) goto L_02eb;
L_02e0:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(1)");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp), (uint16_t)((uint16_t)0xFFFFU));
    cmn_tail_jump(cpu, 0xF9F4U, 0x063EU); return cpu->ax;
L_02eb:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_near_call(cpu, 0xF9F4U, 0x0352U); /* near_f9f4_0352 */
    cmn_tail_jump(cpu, 0xF9F4U, 0x063EU); return cpu->ax;
L_02f4:;
    (void)cmn_sub16(cpu, cpu->dx, (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_02bb;
    (void)cmn_sub16(cpu, cpu->di, (uint16_t)0xFFC0U);
    if (!CMN_CF(cpu)) goto L_02bb;
    cpu->ax = (uint16_t)(cpu->di);
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnclex");
    cmn_near_call(cpu, 0xF9F4U, 0x0331U); /* near_f9f4_0331 */
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdivrp st(1)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnstsw word ptr [bp + 2]");
    (void)cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x2U)), (uint8_t)0x3FU);
    if (CMN_ZF(cpu)) goto L_02e0;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fnclex");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld st(0)");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld1");
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fdivrp st(1)");
    cpu->ax = (uint16_t)(cpu->di);
    cpu->ax = (uint16_t)(cmn_neg16(cpu, cpu->ax));
    cmn_near_call(cpu, 0xF9F4U, 0x0339U); /* near_f9f4_0339 */
    goto L_02cb;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld st(0)");
    goto L_0339;
L_0336:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fmul st(0), st(0)");
L_0339:;
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    if (!CMN_CF(cpu)) goto L_0336;
    if (CMN_ZF(cpu)) goto L_0351;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld st(0)");
L_0342:;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fmul st(0), st(0)");
    cpu->ax = (uint16_t)(cmn_shr16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    if (!CMN_CF(cpu)) goto L_0342;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fmul st(1), st(0)");
    if (!CMN_ZF(cpu)) goto L_0342;
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp st(0)");
L_0351:;
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x4U), (uint16_t)(cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x6U), (uint16_t)(cpu->dx));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fild dword ptr [bp + 4]");
    return cpu->ax;
}

/**
 * @brief sub_FACA_0000 @ FACA:0000 (phys 0xFACA0, 82 B, 40 insns)
 */
uint16_t sub_FACA_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->ds);
    cpu->bx = (uint16_t)(cmn_or16(cpu, cpu->bx, cpu->si));
    if (CMN_ZF(cpu)) goto L_0045;
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    (void)cmn_sub16(cpu, cpu->cx, (uint16_t)0x000FU);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_0045;
    cpu->dx = (uint16_t)((uint16_t)0x0001U);
    cpu->dx = (uint16_t)(cmn_shl16(cpu, cpu->dx, (uint8_t)(CMN_CL(cpu))));
    (void)cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x00FEU);
    if (!CMN_ZF(cpu)) goto L_0040;
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)((uint8_t)0x20U));
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_DF);
    cmn_str_op(cpu, "repe scasb al, byte ptr es:[di]");
    if (!CMN_ZF(cpu)) goto L_0040;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    (void)cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->dx);
    if (CMN_ZF(cpu)) goto L_0045;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->dx)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_0045;
    /* nop */
L_0040:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->dx)));
L_0045:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    return cpu->ax;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    return cpu->ax;
}

/**
 * @brief sub_FACA_0052 @ FACA:0052 (phys 0xFACF2, 46 B, 23 insns)
 */
uint16_t sub_FACA_0052(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->cx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    if ((cpu->cx == 0U)) goto L_0071;
L_0062:;
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_DF);
    cmn_str_op(cpu, "lodsb al, byte ptr [si]");
    (void)cmn_and8(cpu, CMN_AL(cpu), CMN_AL(cpu));
    cmn_str_op(cpu, "stosb byte ptr es:[di], al");
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0062;
    if (!CMN_ZF(cpu)) goto L_0071;
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    CMN_SET_LO(cpu->ax, (uint8_t)((uint8_t)0x20U));
    cmn_str_op(cpu, "rep stosb byte ptr es:[di], al");
L_0071:;
    cmn_wr8(cpu->es, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

