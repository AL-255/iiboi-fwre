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
 * Decompiled Common ROM Functions (16 functions)
 * Reconstructed from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief fpu_format_float_ascii @ F83A:0000 (phys 0xF83A0, 1077 B, 397 insns)
 *        Format IEEE-754 double to ASCII decimal/scientific string
 */
uint16_t fpu_format_float_ascii(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h, uint16_t arg_i)
{
    (void)arg_c;
    (void)arg_d;
    (void)arg_e;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    double fpu_st[8] = { 0.0 };
    (void)slot_k;
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc & 0xFF80U);
    slot_g = (uint16_t)(acc);
    arg_a = (uint16_t)(arg_a & 0x007FU);
    fpu_push(fpu_st, (double)(int16_t)arg_b);
    fpu_push_double();
    acc = (uint16_t)fpu_classify_fp();
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xF83AU, (uint16_t)(dst + 0x722U)));
    data = (uint16_t)(mem_read16(0xF83AU, (uint16_t)(dst + 0x724U)));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) == 0U) { goto L_007E; }
    acc = (uint16_t)(arg_g);
    data = (uint16_t)(arg_h);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    if ((uint16_t)(arg_a) == (uint16_t)(0x0045U)) { goto L_0059; }
    if ((uint16_t)(arg_a) != (uint16_t)(0x0046U)) { goto L_0066; }
L_0059:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x55U));
    mem_write8(seg_ds, (uint16_t)(dst + 1U), (uint8_t)(0U));
    goto L_0429;
L_0066:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    base = (uint16_t)(slot_b);
    seg_es = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((lo8(acc)) != 0U) { goto L_0066; }
    goto L_0429;
L_007E:
    if ((int16_t)(arg_f) >= (int16_t)(0U)) { goto L_0089; }
    arg_f = (uint16_t)(6U);
L_0089:
    fpu_push(fpu_st, (double)(int16_t)arg_b);
    fpu_push_double();
    acc = (uint16_t)fpu_decompose_decimal_digits(slot_g, arg_a, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(arg_a) != (uint16_t)(0x0067U)) { goto L_011A; }
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
L_00C4:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_00D1; }
    slot_d = (uint16_t)(slot_d + 1U);
    goto L_00C4;
L_00D1:
    acc = (uint16_t)(slot_d);
    data = (uint16_t)(slot_c);
    if ((uint16_t)(data) != (uint16_t)(slot_a)) { goto L_00E1; }
    if ((uint16_t)(acc) == (uint16_t)(slot_b)) { goto L_00EF; }
L_00E1:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 1U))) != (uint8_t)(0x30U)) { goto L_00EF; }
    slot_d = (uint16_t)(slot_d - 1U);
    goto L_00D1;
L_00EF:
    acc = (uint16_t)(slot_d);
    acc = (uint16_t)(acc - slot_b);
    slot_i = (uint16_t)(acc);
    if ((int16_t)(slot_e) < (int16_t)(0xFFFDU)) { goto L_0106; }
    acc = (uint16_t)(acc + 5U);
    if ((int16_t)(acc) >= (int16_t)(slot_e)) { goto L_010D; }
L_0106:
    arg_a = (uint16_t)(0x0065U);
    goto L_011A;
L_010D:
    acc = (uint16_t)(slot_e);
    if ((int16_t)(acc) < (int16_t)(slot_i)) { goto L_011A; }
    arg_f = (uint16_t)(0U);
L_011A:
    acc = (uint16_t)(arg_g);
    data = (uint16_t)(arg_h);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    if ((uint16_t)(slot_f) == (uint16_t)(0U)) { goto L_0135; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2DU));
L_0135:
    acc = (uint16_t)(arg_a);
    base = (uint16_t)(0x014CU);
    cnt = (uint16_t)(4U);
L_013E:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_013E; }
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(0xF83AU, base))) { goto L_014A; }
    goto L_0429;
L_014A:
    return acc;
    frame_bp = (uint16_t)(frame_bp + 1U);
    mem_write8(seg_ss, frame_bp, (uint8_t)(mem_read8(seg_ss, frame_bp) + lo8(acc)));
    mem_write8(seg_ss, frame_bp, (uint8_t)(mem_read8(seg_ss, frame_bp) + hi8(acc)));
    mem_write16(seg_ds, (uint16_t)(src + 3U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(src + 3U)) + dst));
    if ((mem_read16(seg_ds, (uint16_t)(src + 3U))) == 0U) { goto L_015E; }
L_015E:
    if ((uint16_t)(slot_g) != (uint16_t)(0U)) { goto L_018C; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0x30U)) { goto L_0174; }
    acc = (uint16_t)(slot_e);
    if ((int16_t)(acc) >= (int16_t)(arg_i)) { goto L_018C; }
L_0174:
    dst = (uint16_t)(arg_g);
    seg_ds = seg_ds;
    arg_g = (uint16_t)(arg_g + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    dst = (uint16_t)(arg_g);
    slot_d = (uint16_t)(dst);
    slot_c = (uint16_t)(seg_ds);
L_0186:
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    goto L_0429;
L_018C:
    if ((int16_t)(slot_e) <= (int16_t)(0x0015U)) { goto L_0195; }
    goto L_0059;
L_0195:
    acc = (uint16_t)(slot_e);
    if ((int16_t)(acc) > (int16_t)(arg_i)) { goto L_01BE; }
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_l = (uint16_t)(acc);
    slot_k = (uint16_t)(data);
    slot_e = (uint16_t)(1U);
L_01AE:
    dst = (uint16_t)(slot_l);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_01BE; }
    slot_l = (uint16_t)(slot_l + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    goto L_01AE;
L_01BE:
    slot_e = (uint16_t)(slot_e - 0xFFEEU);
    acc = (uint16_t)(slot_e);
    if ((int16_t)(mem_read16(0xF83AU, 0x6FCU)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x6FCU))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x6FCU))); }
    slot_j = (uint16_t)(data);
    if ((int16_t)(slot_j) <= (int16_t)(0U)) { goto L_01D9; }
    acc = (uint16_t)(slot_j);
    goto L_01E0;
L_01D9:
    slot_e = (uint16_t)(slot_e - 3U);
    acc = (uint16_t)(3U);
L_01E0:
    slot_i = (uint16_t)(acc);
L_01E3:
    acc = (uint16_t)(slot_i);
    slot_i = (uint16_t)(slot_i - 1U);
    if ((int16_t)(acc) <= 0) { goto L_0213; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0208; }
    slot_b = (uint16_t)(slot_b + 1U);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    acc = (uint16_t)(src);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_01E3;
L_0208:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    goto L_01E3;
L_0213:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_023C; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2EU));
L_0224:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    base = (uint16_t)(slot_b);
    seg_es = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((lo8(acc)) != 0U) { goto L_0224; }
    slot_d = (uint16_t)(slot_d - 1U);
L_023C:
    acc = (uint16_t)(slot_e);
    if ((int16_t)(mem_read16(0xF83AU, 0x6FCU)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x6FCU))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x6FCU))); }
    base = (uint16_t)(acc);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF83AU, (uint16_t)(base + 0x762U))));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((lo8(acc)) != 0U) { goto L_026B; }
    if ((uint16_t)(slot_g) != (uint16_t)(0U)) { goto L_025E; }
    goto L_0429;
L_025E:
    acc = (uint16_t)(0x0020U);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    if ((acc) != 0U) { goto L_026B; }
    goto L_0429;
L_026B:
    slot_d = (uint16_t)(slot_d + 1U);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    goto L_0186;
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    base = (uint16_t)(slot_b);
    seg_es = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    slot_e = (uint16_t)(slot_e - 1U);
    dst = (uint16_t)(slot_d);
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2EU));
L_0291:
    acc = (uint16_t)(arg_f);
    arg_f = (uint16_t)(arg_f - 1U);
    if ((int16_t)(acc) <= 0) { goto L_02D8; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_02B6; }
    slot_b = (uint16_t)(slot_b + 1U);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    acc = (uint16_t)(src);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_0291;
L_02B6:
    if ((uint16_t)(slot_g) == (uint16_t)(0U)) { goto L_02CD; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 1U))) != (uint8_t)(0x2EU)) { goto L_02D8; }
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    goto L_02D8;
L_02CD:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    goto L_0291;
L_02D8:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x45U));
    if ((int16_t)(slot_e) < (int16_t)(0U)) { goto L_02F2; }
    dst = (uint16_t)(slot_d);
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2BU));
    goto L_0303;
L_02F2:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2DU));
    acc = (uint16_t)(slot_e);
    acc = (uint16_t)(0U - acc);
    slot_e = (uint16_t)(acc);
L_0303:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    acc = (uint16_t)(slot_e);
    if ((int16_t)(mem_read16(0xF83AU, 0x6FEU)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x6FEU))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x6FEU))); }
    acc = (uint16_t)(acc + 0x0030U);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(slot_e);
    if ((int16_t)(mem_read16(0xF83AU, 0x6FEU)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x6FEU))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x6FEU))); }
    slot_e = (uint16_t)(data);
    if ((uint16_t)(slot_g) == (uint16_t)(0U)) { goto L_034C; }
    dst = (uint16_t)(slot_d);
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 1U))) != (uint8_t)(0x30U)) { goto L_034C; }
    acc = (uint16_t)(slot_e);
    if ((int16_t)(mem_read16(0xF83AU, 0x700U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x700U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x700U))); }
    acc = (uint16_t)(acc + 0x0030U);
    mem_write8(seg_ds, (uint16_t)(dst - 1U), (uint8_t)(lo8(acc)));
    if ((uint16_t)(acc) != (uint16_t)(0x0030U)) { goto L_0360; }
    slot_d = (uint16_t)(slot_d - 1U);
    goto L_0360;
L_034C:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    acc = (uint16_t)(slot_e);
    if ((int16_t)(mem_read16(0xF83AU, 0x700U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x700U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x700U))); }
    acc = (uint16_t)(acc + 0x0030U);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
L_0360:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    acc = (uint16_t)(slot_e);
    if ((int16_t)(mem_read16(0xF83AU, 0x700U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x700U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x700U))); }
    acc = (uint16_t)(data);
    acc = (uint16_t)(acc + 0x0030U);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_d);
    goto L_0186;
    if ((uint16_t)(slot_g) != (uint16_t)(0U)) { goto L_038D; }
    if ((uint16_t)(arg_a) != (uint16_t)(0x0046U)) { goto L_038D; }
    acc = (uint16_t)(1U);
    goto L_038F;
L_038D:
    acc = (uint16_t)(acc - acc);
L_038F:
    slot_i = (uint16_t)(acc);
    if ((int16_t)(slot_e) > (int16_t)(0U)) { goto L_03A3; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    goto L_03CC;
L_03A3:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_03BE; }
    slot_b = (uint16_t)(slot_b + 1U);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    acc = (uint16_t)(src);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_03C7;
L_03BE:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
L_03C7:
    slot_e = (uint16_t)(slot_e - 1U);
    if ((slot_e) != 0U) { goto L_03A3; }
L_03CC:
    if ((uint16_t)(arg_f) == (uint16_t)(0U)) { goto L_0429; }
    if ((uint16_t)(slot_i) == (uint16_t)(0U)) { goto L_03E0; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_0429; }
L_03E0:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2EU));
L_03E9:
    acc = (uint16_t)(arg_f);
    arg_f = (uint16_t)(arg_f - 1U);
    if ((int16_t)(acc) <= 0) { goto L_0429; }
    acc = (uint16_t)(slot_e);
    slot_e = (uint16_t)(slot_e + 1U);
    if ((int16_t)(acc) >= 0) { goto L_0408; }
L_03FD:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    goto L_03E9;
L_0408:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0423; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 1U);
    acc = (uint16_t)(src);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_03E9;
L_0423:
    if ((uint16_t)(slot_i) == (uint16_t)(0U)) { goto L_03FD; }
L_0429:
    acc = (uint16_t)(slot_d);
    data = (uint16_t)(slot_c);
    return acc;
}

/**
 * @brief fpu_decompose_decimal_digits @ F83A:0435 (phys 0xF87D5, 923 B, 322 insns)
 *        Decompose 80287 floating-point value into base-10 mantissa & exponent
 */
uint16_t fpu_decompose_decimal_digits(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g, uint16_t arg_h, uint16_t arg_i, uint16_t arg_j, uint16_t arg_k, uint16_t arg_l, uint16_t arg_m)
{
    (void)arg_d;
    (void)arg_e;
    (void)arg_f;
    (void)arg_i;
    (void)arg_k;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    (void)slot_g;
    src = (uint16_t)(src - src);
    if ((uint16_t)(arg_b) == (uint16_t)(0x0045U)) { goto L_0016; }
    if ((uint16_t)(arg_b) != (uint16_t)(0x0046U)) { goto L_001B; }
L_0016:
    acc = (uint16_t)(1U);
    goto L_001D;
L_001B:
    acc = (uint16_t)(acc - acc);
L_001D:
    slot_d = (uint16_t)(acc);
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    (void)fpu_compare(fpu_st[0], mem_read_f64(0xF83AU, 0x702U)); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (!carry_flag) { goto L_0036; }
    acc = (uint16_t)(1U);
    goto L_0038;
L_0036:
    acc = (uint16_t)(acc - acc);
L_0038:
    base = (uint16_t)(arg_j);
    seg_ds = seg_ds;
    mem_write16(seg_ds, base, (uint16_t)(acc));
    if ((acc) != 0U) { goto L_0044; }
    goto L_0256;
L_0044:
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    fpu_st[0] = -fpu_st[0];
    arg_c = (uint16_t)(int16_t)(fpu_pop(fpu_st));
L_004F:
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    fpu_push_double();
    acc = (uint16_t)fpu_round_to_i32();
    slot_g = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    fpu_push(fpu_st, (double)(int16_t)slot_f);
    fpu_st[0] /= mem_read_f64(0xF83AU, 0x70AU);
    fpu_push_double();
    acc = (uint16_t)fpu_trunc_to_int();
    slot_c = (uint16_t)(acc);
    fpu_scale_exp10(acc);
    fpu_st[0] = (double)(int16_t)arg_c / fpu_st[0];
    arg_c = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    (void)fpu_compare(fpu_st[0], mem_read_f64(0xF83AU, 0x712U)); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (carry_flag) { goto L_00AA; }
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_00CA;
L_00AA:
    fpu_push(fpu_st, mem_read_f64(0xF83AU, 0x71AU));
    fpu_st[0] *= (double)(int16_t)arg_c;
    arg_c = (uint16_t)(int16_t)(fpu_st[0]);
    (void)fpu_compare(fpu_st[0], mem_read_f64(0xF83AU, 0x712U)); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (!carry_flag) { goto L_00CA; }
    slot_c = (uint16_t)(slot_c - 1U);
    goto L_00AA;
L_00CA:
    base = (uint16_t)(arg_h);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_c);
    mem_write16(seg_ds, base, (uint16_t)(acc));
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    fpu_push_double();
    acc = (uint16_t)fpu_trunc_to_int();
    src = (uint16_t)(acc);
    acc = (uint16_t)(arg_l);
    data = (uint16_t)(arg_m);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(arg_g);
    slot_e = (uint16_t)(acc);
    if ((uint16_t)(arg_b) == (uint16_t)(0x0066U)) { goto L_0114; }
    if ((uint16_t)(arg_b) != (uint16_t)(0x0067U)) { goto L_011F; }
    if ((int16_t)(slot_c) < (int16_t)(0U)) { goto L_011F; }
    acc = (uint16_t)(arg_g);
    acc = (uint16_t)(acc + 5U);
    if ((int16_t)(acc) < (int16_t)(slot_c)) { goto L_011F; }
L_0114:
    acc = (uint16_t)(slot_c);
    acc = (uint16_t)(acc + arg_g);
    slot_e = (uint16_t)(acc);
    goto L_0149;
L_011F:
    if ((uint16_t)(arg_b) != (uint16_t)(0x0045U)) { goto L_0146; }
    if ((uint16_t)(arg_a) != (uint16_t)(0U)) { goto L_0146; }
    if ((int16_t)(arg_g) > (int16_t)(3U)) { goto L_0149; }
    acc = (uint16_t)(slot_c);
    acc = (uint16_t)(acc - 0x0012U);
    if ((int16_t)(mem_read16(0xF83AU, 0x6FCU)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF83AU, 0x6FCU))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF83AU, 0x6FCU))); }
    cnt = (uint16_t)(data);
    acc = (uint16_t)(arg_g);
    acc = (uint16_t)(acc - cnt);
    if ((int16_t)(acc) >= 0) { goto L_0149; }
L_0146:
    slot_e = (uint16_t)(slot_e + 1U);
L_0149:
    if ((int16_t)(slot_e) >= (int16_t)(0U)) { goto L_0156; }
    slot_e = (uint16_t)(0U);
    goto L_0161;
L_0156:
    if ((int16_t)(slot_e) <= (int16_t)(0x0011U)) { goto L_0161; }
    slot_e = (uint16_t)(0x0011U);
L_0161:
    dst = (uint16_t)(dst - dst);
L_0163:
    if ((int16_t)(dst) >= (int16_t)(slot_e)) { goto L_01AA; }
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + 0x0030U);
    mem_write8(seg_ds, base, (uint8_t)(lo8(acc)));
    acc = (uint16_t)fpu_load_i16(src);
    slot_h = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    fpu_st[0] -= (double)(int16_t)slot_h;
    fpu_st[0] *= mem_read_f64(0xF83AU, 0x71AU);
    arg_c = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    fpu_push_double();
    acc = (uint16_t)fpu_trunc_to_int();
    src = (uint16_t)(acc);
    dst = (uint16_t)(dst + 1U);
    goto L_0163;
L_01AA:
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, base, (uint8_t)(0U));
    if ((int16_t)(src) < (int16_t)(5U)) { goto L_0205; }
L_01B5:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(arg_m)) { goto L_01C5; }
    if ((uint16_t)(acc) == (uint16_t)(arg_l)) { goto L_01DD; }
L_01C5:
    slot_b = (uint16_t)(slot_b - 1U);
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + 1U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, base)));
    if ((int16_t)(acc) <= (int16_t)(0x0039U)) { goto L_01DD; }
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, base, (uint8_t)(0x30U));
    goto L_01B5;
L_01DD:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(arg_m)) { goto L_0205; }
    if ((uint16_t)(acc) != (uint16_t)(arg_l)) { goto L_0205; }
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, base)) != (uint8_t)(0x30U)) { goto L_0205; }
    mem_write8(seg_ds, base, (uint8_t)(0x31U));
    base = (uint16_t)(slot_e);
    base = (uint16_t)(base + acc);
    mem_write8(seg_ds, base, (uint8_t)(0U));
    base = (uint16_t)(arg_h);
    seg_ds = seg_ds;
    mem_write16(seg_ds, base, (uint16_t)(mem_read16(seg_ds, base) + 1U));
L_0205:
    if ((uint16_t)(slot_d) == (uint16_t)(0U)) { goto L_0211; }
    if ((uint16_t)(arg_a) == (uint16_t)(0U)) { goto L_0223; }
L_0211:
    if ((uint16_t)(arg_b) == (uint16_t)(0x0065U)) { goto L_021A; }
    goto L_02BA;
L_021A:
    if ((uint16_t)(arg_a) != (uint16_t)(0U)) { goto L_0223; }
    goto L_02BA;
L_0223:
    acc = (uint16_t)(slot_e);
    acc = (uint16_t)(acc + arg_l);
    data = (uint16_t)(arg_m);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_0232:
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    if ((uint16_t)(data) != (uint16_t)(arg_m)) { goto L_0242; }
    if ((uint16_t)(acc) == (uint16_t)(arg_l)) { goto L_02BA; }
L_0242:
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(base - 1U))) != (uint8_t)(0x30U)) { goto L_02BA; }
    slot_b = (uint16_t)(slot_b - 1U);
    base = (uint16_t)(slot_b);
    mem_write8(seg_ds, base, (uint8_t)(0U));
    goto L_0232;
L_0256:
    fpu_push(fpu_st, (double)(int16_t)arg_c);
    (void)fpu_compare(fpu_st[0], mem_read_f64(0xF83AU, 0x702U)); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_026A; }
    goto L_004F;
L_026A:
    base = (uint16_t)(arg_h);
    seg_ds = seg_ds;
    mem_write16(seg_ds, base, (uint16_t)(1U));
    acc = (uint16_t)(arg_l);
    data = (uint16_t)(arg_m);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(slot_d) == (uint16_t)(0U)) { goto L_028E; }
    if ((uint16_t)(arg_a) == (uint16_t)(0U)) { goto L_029A; }
    arg_g = (uint16_t)(arg_g + 1U);
    goto L_029F;
L_028E:
    if ((uint16_t)(arg_b) != (uint16_t)(0x0065U)) { goto L_029F; }
    if ((uint16_t)(arg_a) == (uint16_t)(0U)) { goto L_029F; }
L_029A:
    arg_g = (uint16_t)(1U);
L_029F:
    acc = (uint16_t)(arg_g);
    arg_g = (uint16_t)(arg_g - 1U);
    if ((acc) == 0U) { goto L_02B4; }
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, base, (uint8_t)(0x30U));
    goto L_029F;
L_02B4:
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, base, (uint8_t)(0U));
L_02BA:
    acc = (uint16_t)(arg_l);
    data = (uint16_t)(arg_m);
    return acc;
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + 1U));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + hi8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    if ((int8_t)(mem_read8(seg_ds, (uint16_t)(base + src))) >= 0) { goto L_02E2; }
    dst = (uint16_t)(dst - 1U);
    { uint16_t swap_tmp = base; base = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    acc = set_lo8(acc, (uint8_t)(lo8(acc) | mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
L_02E2:
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 0x40U));
    if ((int8_t)(hi8(base)) >= (int8_t)(lo8(acc))) { goto L_02FA; }
    { uint16_t swap_tmp = data; data = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
L_02FA:
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = (uint16_t)banked_svc_helper_g();
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + 0x3A07U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x3A07U)) + hi8(acc)));
    carry_flag = false;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_hi8(acc, (uint8_t)(7U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write16(seg_ds, base, (uint16_t)(rotl16(mem_read16(seg_ds, base), (uint8_t)(0x3AU))));
    carry_flag = false;
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = sw_interrupt(0x6DU, acc, base, cnt, data);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x4DU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x4DU)) + hi8(cnt)));
    dst = (uint16_t)(dst + 1U);
    frame_bp = (uint16_t)(frame_bp + 1U);
    return acc;
}

/**
 * @brief fpu_compare_doubles @ F8B7:0000 (phys 0xF8B70, 64 B, 27 insns)
 *        Compare two 80287 IEEE-754 doubles and return signed ordering
 */
uint16_t fpu_compare_doubles(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    fpu_push(fpu_st, (double)(int16_t)arg_a);
    (void)fpu_compare(fpu_st[0], mem_read_f64(0xF8B7U, 0x2AU)); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (!carry_flag) { goto L_0021; }
    fpu_push(fpu_st, (double)(int16_t)arg_a);
    fpu_st[0] = -fpu_st[0];
    arg_a = (uint16_t)(int16_t)(fpu_pop(fpu_st));
L_0021:
    fpu_push(fpu_st, (double)(int16_t)arg_a);
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief fpu_scale_power10 @ F8BB:0000 (phys 0xF8BB0, 48 B, 22 insns)
 *        Scale 80287 double by integer power of 10
 */
uint16_t fpu_scale_power10(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t slot_a = 0U;
    double fpu_st[8] = { 0.0 };
    fpu_push(fpu_st, (double)(int16_t)arg_a);
    fpu_push_double();
    fpu_pow10_table_mul(0U);
    arg_a = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    fpu_push(fpu_st, (double)(int16_t)slot_a);
    return acc;
}

/**
 * @brief sprintf_ret_buf @ F8BE:0000 (phys 0xF8BE0, 37 B, 19 insns)
 *        Formatted string print returning destination buffer pointer
 */
uint16_t sprintf_ret_buf(uint16_t dst_off, uint16_t dst_seg, uint16_t fmt_off, uint16_t fmt_seg, ...)
{
    (void)fmt_seg;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t seg_ss = 0U;
    (void)data;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)vsprintf_core(dst_off, dst_seg, fmt_off, seg_ss, acc);
    acc = (uint16_t)(dst_off);
    data = (uint16_t)(dst_seg);
    return acc;
}

/**
 * @brief sprintf_fmt_buf @ F8BE:0025 (phys 0xF8C05, 37 B, 19 insns)
 *        Formatted string print variant B (Bank 0/1 UI formatting)
 */
uint16_t sprintf_fmt_buf(uint16_t dst_off, uint16_t dst_seg, uint16_t fmt_off, uint16_t fmt_seg, ...)
{
    (void)fmt_seg;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t seg_ss = 0U;
    (void)data;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)vsprintf_core(dst_off, dst_seg, fmt_off, seg_ss, acc);
    acc = (uint16_t)(dst_off);
    data = (uint16_t)(dst_seg);
    return acc;
}

/**
 * @brief sprintf_ret_len @ F8BE:004A (phys 0xF8C2A, 34 B, 18 insns)
 *        Formatted string print returning written character count
 */
uint16_t sprintf_ret_len(uint16_t dst_off, uint16_t dst_seg, uint16_t fmt_off, uint16_t fmt_seg, ...)
{
    (void)fmt_seg;
    uint16_t acc = 0U;
    uint16_t seg_ss = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)vsprintf_core(dst_off, dst_seg, fmt_off, seg_ss, acc);
    acc = (uint16_t)(acc - dst_off);
    return acc;
}

/**
 * @brief sprintf_to_stream @ F8BE:006C (phys 0xF8C4C, 31 B, 17 insns)
 *        Formatted string print dispatching via output stream callback
 */
uint16_t sprintf_to_stream(uint16_t dst_off, uint16_t dst_seg, uint16_t fmt_off, uint16_t fmt_seg, ...)
{
    (void)fmt_seg;
    uint16_t acc = 0U;
    uint16_t seg_ss = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)vsprintf_core(dst_off, dst_seg, fmt_off, seg_ss, acc);
    return acc;
}

/**
 * @brief vsprintf_core @ F8BE:008B (phys 0xF8C6B, 2680 B, 991 insns)
 *        Core printf/sprintf formatter with 80287 IEEE-754 float support
 */
uint16_t vsprintf_core(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xF8BEU;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    uint16_t slot_n = 0U;
    uint16_t slot_o = 0U;
    uint16_t slot_p = 0U;
    uint16_t slot_q = 0U;
    uint16_t slot_r = 0U;
    uint16_t slot_s = 0U;
    uint16_t slot_t = 0U;
    uint16_t slot_u = 0U;
    uint16_t slot_v = 0U;
    uint16_t slot_w = 0U;
    uint16_t slot_x = 0U;
    uint16_t slot_y = 0U;
    uint16_t slot_z = 0U;
    uint16_t tmp_a = 0U;
    uint16_t tmp_b = 0U;
    uint16_t tmp_c = 0U;
    uint16_t tmp_d = 0U;
    uint16_t tmp_e = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    (void)slot_c;
    (void)slot_f;
    (void)slot_h;
    (void)slot_u;
    (void)tmp_d;
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    slot_h = (uint16_t)(0U);
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(arg_d);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_v = (uint16_t)(acc);
    slot_u = (uint16_t)(data);
    slot_d = (uint16_t)(slot_d + 4U);
L_0038:
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    if ((uint16_t)(acc) == (uint16_t)(0x0025U)) { goto L_0061; }
    if ((src) != 0U) { goto L_005C; }
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    goto L_0A72;
L_005C:
    arg_a = (uint16_t)(arg_a + 1U);
    goto L_0038;
L_0061:
    acc = (uint16_t)(0xFFFFU);
    slot_n = (uint16_t)(acc);
    slot_p = (uint16_t)(acc);
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    if ((uint16_t)(src) != (uint16_t)(0x002DU)) { goto L_008C; }
    slot_k = (uint16_t)(1U);
    dst = (uint16_t)(slot_v);
L_0082:
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    goto L_00A0;
L_008C:
    if ((uint16_t)(src) != (uint16_t)(0x005EU)) { goto L_009B; }
    slot_k = (uint16_t)(2U);
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    goto L_0082;
L_009B:
    slot_k = (uint16_t)(0U);
L_00A0:
    if ((uint16_t)(src) != (uint16_t)(0x0023U)) { goto L_00AA; }
    acc = (uint16_t)(1U);
    goto L_00AC;
L_00AA:
    acc = (uint16_t)(acc - acc);
L_00AC:
    slot_m = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_00BE; }
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
L_00BE:
    if ((uint16_t)(src) != (uint16_t)(0x0030U)) { goto L_00D3; }
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    acc = (uint16_t)(0x0030U);
    goto L_00D6;
L_00D3:
    acc = (uint16_t)(0x0020U);
L_00D6:
    slot_l = (uint16_t)(acc);
    if ((uint16_t)(src) != (uint16_t)(0x002AU)) { goto L_0105; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 2U);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_p = (uint16_t)(acc);
    if ((int16_t)(acc) >= 0) { goto L_00F8; }
    slot_k = (uint16_t)(1U);
    acc = (uint16_t)(0U - acc);
    slot_p = (uint16_t)(acc);
L_00F8:
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    goto L_013A;
L_0105:
    if ((uint16_t)(src) == (uint16_t)(0x002EU)) { goto L_013A; }
    slot_p = (uint16_t)(0U);
L_010F:
    if ((int16_t)(src) < (int16_t)(0x0030U)) { goto L_013A; }
    if ((int16_t)(src) > (int16_t)(0x0039U)) { goto L_013A; }
    acc = (uint16_t)(slot_p);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF8BEU, 0xC60U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + dst);
    acc = (uint16_t)(acc - 0x0030U);
    slot_p = (uint16_t)(acc);
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    goto L_010F;
L_013A:
    if ((uint16_t)(src) != (uint16_t)(0x002EU)) { goto L_0144; }
    acc = (uint16_t)(1U);
    goto L_0146;
L_0144:
    acc = (uint16_t)(acc - acc);
L_0146:
    slot_o = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_01C9; }
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    if ((uint16_t)(src) != (uint16_t)(0x002AU)) { goto L_0176; }
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 2U);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_n = (uint16_t)(acc);
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    goto L_01C9;
L_0176:
    slot_z = (uint16_t)(1U);
    if ((uint16_t)(src) != (uint16_t)(0x002DU)) { goto L_0190; }
    slot_z = (uint16_t)(0xFFFFU);
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
L_0190:
    slot_n = (uint16_t)(0U);
L_0195:
    if ((int16_t)(src) < (int16_t)(0x0030U)) { goto L_01C0; }
    if ((int16_t)(src) > (int16_t)(0x0039U)) { goto L_01C0; }
    acc = (uint16_t)(slot_n);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xF8BEU, 0xC60U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc + dst);
    acc = (uint16_t)(acc - 0x0030U);
    slot_n = (uint16_t)(acc);
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    goto L_0195;
L_01C0:
    acc = (uint16_t)(slot_n);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(slot_z); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    slot_n = (uint16_t)(acc);
L_01C9:
    if ((uint16_t)(src) != (uint16_t)(0x006CU)) { goto L_01F4; }
    dst = (uint16_t)(slot_v);
    seg_ds = seg_ds;
    slot_v = (uint16_t)(slot_v + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    src = (uint16_t)(acc);
    if ((uint16_t)(src) == (uint16_t)(0x0064U)) { goto L_01ED; }
    if ((uint16_t)(src) == (uint16_t)(0x006FU)) { goto L_01ED; }
    if ((uint16_t)(src) == (uint16_t)(0x0075U)) { goto L_01ED; }
    if ((uint16_t)(src) != (uint16_t)(0x0078U)) { goto L_01F4; }
L_01ED:
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc & 0xFFDFU);
    src = (uint16_t)(acc);
L_01F4:
    acc = (uint16_t)(slot_y);
    slot_j = (uint16_t)(acc);
    slot_i = (uint16_t)(data);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc - 0x0044U);
    if ((uint16_t)(acc) <= (uint16_t)(0x0034U)) { goto L_0212; }
    goto L_096E;
L_0212:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    data = (uint16_t)(data + mem_read16(seg_ds, (uint16_t)(0U + 0U + 0x5BFU)));
    carry_flag = true;
    cnt = (uint16_t)(cnt | acc);
    dst = (uint16_t)(dst + cnt);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst + 9U), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst + 9U)) | acc));
    dst = (uint16_t)(dst + cnt);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) | base));
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    mem_write16(seg_ds, (uint16_t)(base + src + 9U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src + 9U)) | cnt));
    carry_flag = true;
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | acc);
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) | data));
    cnt = (uint16_t)(cnt + mem_read16(seg_ds, (uint16_t)(dst + 9U)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 9U)) | cnt));
    carry_flag = true;
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    cnt = (uint16_t)(cnt | dst);
    mem_write16(seg_ds, (uint16_t)(dst + 3U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 3U)) | base));
    carry_flag = true;
    cnt = (uint16_t)(cnt | dst);
    frame_bp = (uint16_t)(frame_bp | base);
    mem_write16(seg_ds, (uint16_t)(base - 0x6F7U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base - 0x6F7U)) | cnt));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 3U), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 3U)) | cnt));
    carry_flag = true;
    cnt = (uint16_t)(cnt | dst);
    mem_write16(seg_ss, (uint16_t)(frame_bp + src + 3U), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src + 3U)) | stk_sp));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 2U);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_x = (uint16_t)(acc);
    if ((int16_t)(slot_x) >= (int16_t)(0U)) { goto L_02A5; }
    acc = (uint16_t)(0U - acc);
    slot_x = (uint16_t)(acc);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2DU));
L_02A5:
L_02AC:
    acc = (uint16_t)vsprintf_emit_padded_field(slot_b, slot_a, 0U, 0U);
L_02B7:
    stk_sp = (uint16_t)(stk_sp + 8U);
L_02BA:
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    goto L_097B;
    acc = (uint16_t)(0x000AU);
L_02C6:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 2U);
    goto L_02AC;
    acc = (uint16_t)(8U);
    goto L_02C6;
    acc = (uint16_t)(0x0010U);
    goto L_02C6;
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_x = (uint16_t)(acc);
    slot_w = (uint16_t)(data);
    slot_d = (uint16_t)(slot_d + 4U);
    if ((int16_t)(slot_w - 0U) >= 0) { goto L_030A; }
    data = (uint16_t)(0U - data);
    acc = (uint16_t)(0U - acc);
    data = (uint16_t)(data - 0U - (uint16_t)carry_flag);
    slot_x = (uint16_t)(acc);
    slot_w = (uint16_t)(data);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2DU));
L_030A:
    acc = (uint16_t)vsprintf_format_integer(slot_b, slot_a, slot_x, slot_w, 0x000AU);
    goto L_02BA;
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc - slot_g);
    slot_p = (uint16_t)(slot_p - acc);
    acc = (uint16_t)(slot_p);
    slot_g = (uint16_t)(slot_g + acc);
    goto L_097B;
    if ((int16_t)(slot_p) >= (int16_t)(0U)) { goto L_0341; }
    acc = (uint16_t)(8U);
    goto L_0344;
L_0341:
    acc = (uint16_t)(slot_p);
L_0344:
    tmp_a = (uint16_t)(acc);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_x = (uint16_t)(acc);
    slot_w = (uint16_t)(data);
    slot_d = (uint16_t)(slot_d + 4U);
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_0362; }
    goto L_044F;
L_0362:
    if ((int16_t)(slot_w - 0U) >= 0) { goto L_036D; }
    acc = (uint16_t)(1U);
    goto L_036F;
L_036D:
    acc = (uint16_t)(acc - acc);
L_036F:
    slot_z = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0389; }
    acc = (uint16_t)(slot_x);
    data = (uint16_t)(slot_w);
    data = (uint16_t)(0U - data);
    acc = (uint16_t)(0U - acc);
    data = (uint16_t)(data - 0U - (uint16_t)carry_flag);
    slot_x = (uint16_t)(acc);
    slot_w = (uint16_t)(data);
L_0389:
    if ((int16_t)(slot_p) <= (int16_t)(0U)) { goto L_03ED; }
    if ((int16_t)(tmp_a) <= (int16_t)(8U)) { goto L_039A; }
    dst = (uint16_t)(8U);
    goto L_039D;
L_039A:
    dst = (uint16_t)(tmp_a);
L_039D:
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(slot_x);
    data = (uint16_t)(slot_w);
    if ((int16_t)(data) < (int16_t)(mem_read16(0xF8BEU, (uint16_t)(dst + 0xC6AU)))) { goto L_03B7; }
    if ((int16_t)(data) > (int16_t)(mem_read16(0xF8BEU, (uint16_t)(dst + 0xC6AU)))) { goto L_03ED; }
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(0xF8BEU, (uint16_t)(dst + 0xC68U)))) { goto L_03ED; }
L_03B7:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    if ((uint16_t)(slot_z) == (uint16_t)(0U)) { goto L_03C8; }
    acc = (uint16_t)(0x002DU);
    goto L_03CB;
L_03C8:
    acc = (uint16_t)(0x0020U);
L_03CB:
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)vsprintf_format_integer(slot_b, slot_a, slot_x, slot_w, 0x000AU);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    goto L_0443;
L_03ED:
    if ((uint16_t)(slot_z) == (uint16_t)(0U)) { goto L_040C; }
    acc = (uint16_t)(slot_x);
    data = (uint16_t)(slot_w);
    data = (uint16_t)(0U - data);
    acc = (uint16_t)(0U - acc);
    data = (uint16_t)(data - 0U - (uint16_t)carry_flag);
    fpu_load_i32(acc, data);
    goto L_0410;
L_040C:
    fpu_push(fpu_st, (double)(int16_t)slot_x);
L_0410:
    tmp_e = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    fpu_push(fpu_st, (double)(int16_t)tmp_e);
    fpu_push_double();
    acc = (uint16_t)fpu_format_float_ascii(0x00C5U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst = (uint16_t)(acc);
    seg_ds = (uint16_t)(data);
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
    mem_write8(seg_ds, dst, (uint8_t)(0U));
L_0443:
    acc = (uint16_t)(tmp_a);
    acc = (uint16_t)(acc + 3U);
    slot_p = (uint16_t)(acc);
    goto L_097B;
L_044F:
    if ((int16_t)(slot_w - 0U) >= 0) { goto L_045A; }
    acc = (uint16_t)(1U);
    goto L_045C;
L_045A:
    acc = (uint16_t)(acc - acc);
L_045C:
    slot_z = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0479; }
    acc = (uint16_t)(slot_x);
    data = (uint16_t)(slot_w);
    data = (uint16_t)(0U - data);
    acc = (uint16_t)(0U - acc);
    data = (uint16_t)(data - 0U - (uint16_t)carry_flag);
    slot_x = (uint16_t)(acc);
    slot_w = (uint16_t)(data);
    tmp_a = (uint16_t)(tmp_a - 1U);
L_0479:
    if ((int16_t)(slot_p) <= (int16_t)(0U)) { goto L_04D6; }
    if ((int16_t)(tmp_a) <= (int16_t)(8U)) { goto L_048A; }
    dst = (uint16_t)(8U);
    goto L_048D;
L_048A:
    dst = (uint16_t)(tmp_a);
L_048D:
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(slot_x);
    data = (uint16_t)(slot_w);
    if ((int16_t)(data) < (int16_t)(mem_read16(0xF8BEU, (uint16_t)(dst + 0xC6AU)))) { goto L_04A7; }
    if ((int16_t)(data) > (int16_t)(mem_read16(0xF8BEU, (uint16_t)(dst + 0xC6AU)))) { goto L_04D6; }
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(0xF8BEU, (uint16_t)(dst + 0xC68U)))) { goto L_04D6; }
L_04A7:
    if ((uint16_t)(slot_z) == (uint16_t)(0U)) { goto L_04B6; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2DU));
L_04B6:
    acc = (uint16_t)vsprintf_format_integer(slot_b, slot_a, slot_x, slot_w, 0x000AU);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    goto L_052C;
L_04D6:
    if ((uint16_t)(slot_z) == (uint16_t)(0U)) { goto L_04F5; }
    acc = (uint16_t)(slot_x);
    data = (uint16_t)(slot_w);
    data = (uint16_t)(0U - data);
    acc = (uint16_t)(0U - acc);
    data = (uint16_t)(data - 0U - (uint16_t)carry_flag);
    fpu_load_i32(acc, data);
    goto L_04F9;
L_04F5:
    fpu_push(fpu_st, (double)(int16_t)slot_x);
L_04F9:
    tmp_e = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    fpu_push(fpu_st, (double)(int16_t)tmp_e);
    fpu_push_double();
    acc = (uint16_t)fpu_format_float_ascii(0x0045U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst = (uint16_t)(acc);
    seg_ds = (uint16_t)(data);
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
    mem_write8(seg_ds, dst, (uint8_t)(0U));
L_052C:
    slot_p = (uint16_t)(0xFFFFU);
    goto L_097B;
    if ((uint16_t)(slot_p) != (uint16_t)(0xFFFFU)) { goto L_0542; }
    acc = (uint16_t)(8U);
    slot_p = (uint16_t)(acc);
    goto L_0545;
L_0542:
    acc = (uint16_t)(slot_p);
L_0545:
    tmp_c = (uint16_t)(acc);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    fpu_push(fpu_st, mem_read_f64(seg_ds, dst));
    slot_x = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    if ((uint16_t)(slot_m) == (uint16_t)(0U)) { goto L_0579; }
    fpu_push(fpu_st, 0.0);
    (void)fpu_compare(fpu_st[0], (double)(int16_t)slot_x); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_056F; }
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x20U));
L_056F:
    slot_p = (uint16_t)(slot_p + 3U);
    src = (uint16_t)(src | 0x0080U);
    goto L_058A;
L_0579:
    fpu_push(fpu_st, 0.0);
    (void)fpu_compare(fpu_st[0], (double)(int16_t)slot_x); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_058A; }
    tmp_c = (uint16_t)(tmp_c - 1U);
L_058A:
    fpu_push(fpu_st, (double)(int16_t)slot_x);
    fpu_push_double();
    acc = (uint16_t)fpu_format_float_ascii(src, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst = (uint16_t)(acc);
    seg_ds = (uint16_t)(data);
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - slot_j);
    tmp_d = (uint16_t)(acc);
    if ((int16_t)(acc) > (int16_t)(slot_p)) { goto L_05C5; }
    acc = (uint16_t)(1U);
    goto L_05C7;
L_05C5:
    acc = (uint16_t)(acc - acc);
L_05C7:
    slot_z = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_05D1; }
    goto L_06AB;
L_05D1:
    acc = (uint16_t)rt_common_helper_h(slot_j, slot_i, 0x002EU);
    acc = (uint16_t)(acc - slot_j);
    if ((int16_t)(acc) > (int16_t)(slot_p)) { goto L_05F0; }
    acc = (uint16_t)(1U);
    goto L_05F2;
L_05F0:
    acc = (uint16_t)(acc - acc);
L_05F2:
    slot_z = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_05FC; }
    goto L_06AB;
L_05FC:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - slot_j);
    if ((int16_t)(acc) > (int16_t)(slot_p)) { goto L_060A; }
    goto L_0697;
L_060A:
    slot_b = (uint16_t)(slot_b - 1U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0x2EU)) { goto L_05FC; }
    if ((int8_t)(mem_read8(seg_ds, dst)) < (int8_t)(0x35U)) { goto L_05FC; }
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    tmp_b = (uint16_t)(acc);
    tmp_a = (uint16_t)(data);
L_0626:
    acc = (uint16_t)(tmp_b);
    data = (uint16_t)(tmp_a);
    if ((uint16_t)(acc) < (uint16_t)(slot_j)) { goto L_0653; }
    dst = (uint16_t)(tmp_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x2EU)) { goto L_063E; }
L_0639:
    tmp_b = (uint16_t)(tmp_b - 1U);
    goto L_0626;
L_063E:
    dst = (uint16_t)(tmp_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + 1U));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    if ((int16_t)(acc) <= (int16_t)(0x0039U)) { goto L_0653; }
    dst = (uint16_t)(tmp_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    goto L_0639;
L_0653:
    acc = (uint16_t)(tmp_b);
    data = (uint16_t)(tmp_a);
    if ((uint16_t)(acc) >= (uint16_t)(slot_j)) { goto L_05FC; }
    slot_b = (uint16_t)(slot_b + 1U);
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    tmp_b = (uint16_t)(acc);
    tmp_a = (uint16_t)(data);
L_066D:
    acc = (uint16_t)(tmp_b);
    data = (uint16_t)(tmp_a);
    if ((uint16_t)(data) != (uint16_t)(slot_i)) { goto L_067D; }
    if ((uint16_t)(acc) == (uint16_t)(slot_j)) { goto L_068E; }
L_067D:
    base = (uint16_t)(tmp_b);
    seg_es = seg_ds;
    dst = (uint16_t)(tmp_b);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, (uint16_t)(base - 1U))));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    tmp_b = (uint16_t)(tmp_b - 1U);
    goto L_066D;
L_068E:
    dst = (uint16_t)(tmp_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x31U));
    goto L_05FC;
L_0697:
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_06AB; }
L_069D:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 1U))) != (uint8_t)(0x30U)) { goto L_06AB; }
    slot_b = (uint16_t)(slot_b - 1U);
    goto L_069D;
L_06AB:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 1U))) != (uint8_t)(0x2EU)) { goto L_06B7; }
    slot_b = (uint16_t)(slot_b - 1U);
L_06B7:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    if ((uint16_t)(slot_m) != (uint16_t)(0U)) { goto L_06E4; }
    dst = (uint16_t)(slot_j);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 2U))) != (uint8_t)(0U)) { goto L_06E4; }
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 1U))) != (uint8_t)(0x30U)) { goto L_06E4; }
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x2DU)) { goto L_06E4; }
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    dst = (uint16_t)(dst + 1U);
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
    mem_write8(seg_ds, dst, (uint8_t)(0U));
L_06E4:
    if ((uint16_t)(slot_z) == (uint16_t)(0U)) { goto L_06FA; }
    slot_d = (uint16_t)(slot_d + 8U);
L_06EE:
    if ((uint16_t)(slot_m) == (uint16_t)(0U)) { goto L_06F7; }
    goto L_097B;
L_06F7:
    goto L_052C;
L_06FA:
    acc = (uint16_t)(slot_j);
    data = (uint16_t)(slot_i);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    src = (uint16_t)(0x0045U);
    if ((uint16_t)(slot_p) != (uint16_t)(0xFFFFU)) { goto L_0717; }
    acc = (uint16_t)(8U);
    slot_p = (uint16_t)(acc);
    goto L_071A;
L_0717:
    acc = (uint16_t)(slot_p);
L_071A:
    acc = (uint16_t)(acc - 1U);
    slot_z = (uint16_t)(acc);
    if ((int16_t)(slot_z) >= (int16_t)(0U)) { goto L_0727; }
    acc = (uint16_t)(6U);
L_0727:
    tmp_a = (uint16_t)(acc);
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    fpu_push(fpu_st, mem_read_f64(seg_ds, dst));
    slot_x = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    slot_d = (uint16_t)(slot_d + 8U);
    if ((uint16_t)(slot_m) == (uint16_t)(0U)) { goto L_0771; }
    src = (uint16_t)(src | 0x0080U);
    slot_p = (uint16_t)(slot_p + 3U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    fpu_push(fpu_st, 0.0);
    (void)fpu_compare(fpu_st[0], (double)(int16_t)slot_x); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_076A; }
    fpu_push(fpu_st, (double)(int16_t)slot_x);
    fpu_st[0] = -fpu_st[0];
    slot_x = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    acc = (uint16_t)(0x002DU);
    goto L_076D;
L_076A:
    acc = (uint16_t)(0x0020U);
L_076D:
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_07B8;
L_0771:
    fpu_push(fpu_st, 0.0);
    (void)fpu_compare(fpu_st[0], (double)(int16_t)slot_x); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_0796; }
    fpu_push(fpu_st, (double)(int16_t)slot_x);
    fpu_st[0] = -fpu_st[0];
    slot_x = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    slot_z = (uint16_t)(slot_z - 1U);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x2DU));
L_0796:
    fpu_push(fpu_st, (double)(int16_t)mem_read16(0xF8BEU, 0xC62U));
    (void)fpu_compare(fpu_st[0], (double)(int16_t)slot_x); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_07B5; }
    fpu_push(fpu_st, 1.0);
    (void)fpu_compare(fpu_st[0], (double)(int16_t)slot_x); (void)fpu_pop(fpu_st);
    acc = (uint16_t)fpu_status_to_flags();
    if (true) { goto L_07B8; }
L_07B5:
    slot_z = (uint16_t)(slot_z - 1U);
L_07B8:
    if ((uint16_t)(slot_o) == (uint16_t)(0U)) { goto L_0807; }
    acc = (uint16_t)(slot_n);
    tmp_b = (uint16_t)(acc);
    fpu_push(fpu_st, (double)(int16_t)slot_x);
    fpu_push_double();
    acc = (uint16_t)rt_common_helper_i(0U, 0U, 0U, 0U);
    fpu_st[0] -= (double)(int16_t)slot_n;
    fpu_push_double();
    acc = (uint16_t)fpu_trunc_to_int();
    slot_n = (uint16_t)(acc);
    if ((int16_t)(slot_n) < (int16_t)(0U)) { goto L_080C; }
    if ((int16_t)(acc) >= (int16_t)(slot_z)) { goto L_080C; }
    slot_z = (uint16_t)(acc);
    if ((uint16_t)(slot_m) == (uint16_t)(0U)) { goto L_080C; }
    acc = (uint16_t)(slot_n);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)(acc + 1U);
    slot_p = (uint16_t)(acc);
    goto L_080C;
L_0807:
    tmp_b = (uint16_t)(0xFFEEU);
L_080C:
    fpu_push(fpu_st, (double)(int16_t)slot_x);
    fpu_push_double();
    acc = (uint16_t)fpu_format_float_ascii(src, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst = (uint16_t)(acc);
    seg_ds = (uint16_t)(data);
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_085F; }
    memset_far_bytes(slot_j, slot_i, 0x002DU, slot_p);
    dst = (uint16_t)(slot_p);
    dst = (uint16_t)(dst + slot_j);
    seg_ds = (uint16_t)(slot_i);
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
    goto L_088B;
L_085F:
    if ((uint16_t)(slot_m) == (uint16_t)(0U)) { goto L_0868; }
    goto L_06EE;
L_0868:
    dst = (uint16_t)(slot_j);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0x2DU)) { goto L_0873; }
    goto L_06EE;
L_0873:
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 1U))) == (uint8_t)(0x30U)) { goto L_087C; }
    goto L_06EE;
L_087C:
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    slot_b = (uint16_t)(slot_b + 1U);
    dst = (uint16_t)(slot_b);
L_088B:
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    goto L_06EE;
    acc = (uint16_t)(0x000AU);
L_0894:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)vsprintf_format_integer(slot_b, slot_a, mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), acc);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
L_08B1:
    slot_d = (uint16_t)(slot_d + 4U);
    goto L_097B;
    acc = (uint16_t)(8U);
    goto L_0894;
    acc = (uint16_t)(0x0010U);
    goto L_0894;
    if ((uint16_t)(slot_m) == (uint16_t)(0U)) { goto L_08CC; }
    src = (uint16_t)(src | 0x0080U);
L_08CC:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    fpu_push(fpu_st, mem_read_f64(seg_ds, dst));
    slot_x = (uint16_t)(int16_t)(fpu_pop(fpu_st));
    slot_d = (uint16_t)(slot_d + 8U);
    fpu_push(fpu_st, (double)(int16_t)slot_x);
    fpu_push_double();
    acc = (uint16_t)fpu_format_float_ascii(src, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
    dst = (uint16_t)(acc);
    seg_ds = (uint16_t)(data);
    slot_b = (uint16_t)(dst);
    slot_a = (uint16_t)(seg_ds);
L_08FF:
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    goto L_097B;
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_j = (uint16_t)(acc);
    slot_i = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) != 0U) { goto L_091E; }
    slot_j = (uint16_t)(0x0C66U);
    slot_i = (uint16_t)(seg_cs);
L_091E:
    slot_d = (uint16_t)(slot_d + 4U);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)rt_common_helper_j();
    goto L_02B7;
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    slot_d = (uint16_t)(slot_d + 2U);
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_x = set_lo8(slot_x, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_x)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_b);
    goto L_08FF;
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)vsprintf_core(arg_a, arg_b, mem_read16(seg_ds, dst), mem_read16(seg_ds, (uint16_t)(dst + 2U)), arg_e);
    goto L_08B1;
L_096E:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    arg_a = (uint16_t)(arg_a + 1U);
    acc = (uint16_t)(src);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    goto L_0038;
L_097B:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc - slot_j);
    slot_t = (uint16_t)(acc);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_0997; }
    if ((uint16_t)(slot_p) == (uint16_t)(0xFFFFU)) { goto L_0997; }
    acc = (uint16_t)(0x00F0U);
    goto L_099E;
L_0997:
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 1U))));
L_099E:
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)(slot_p);
    acc = (uint16_t)(acc - slot_t);
    slot_q = (uint16_t)(acc);
    if ((int16_t)(acc) >= 0) { goto L_09B3; }
    slot_q = (uint16_t)(0U);
L_09B3:
    acc = (uint16_t)(slot_k);
    if ((uint16_t)(acc) > (uint16_t)(2U)) { goto L_09FA; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    acc = set_hi8(acc, (uint8_t)(hi8(acc) | mem_read8(seg_ss, (uint16_t)(frame_bp + src + 10U))));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) | mem_read8(seg_ss, (uint16_t)(frame_bp + dst - 0x21BAU))));
    slot_r = (uint16_t)(acc);
    slot_s = (uint16_t)(0U);
    goto L_09FA;
    slot_r = (uint16_t)(0U);
    acc = (uint16_t)(slot_q);
    goto L_09F7;
    acc = (uint16_t)(slot_q);
    if ((int16_t)(mem_read16(0xF8BEU, 0xC64U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF8BEU, 0xC64U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF8BEU, 0xC64U))); }
    slot_r = (uint16_t)(acc);
    acc = (uint16_t)(slot_q);
    acc = (uint16_t)(acc + 1U);
    if ((int16_t)(mem_read16(0xF8BEU, 0xC64U)) != 0) { int32_t num = ((int32_t)(int16_t)data << 16) | acc; acc = (uint16_t)(num / (int16_t)(mem_read16(0xF8BEU, 0xC64U))); data = (uint16_t)(num % (int16_t)(mem_read16(0xF8BEU, 0xC64U))); }
L_09F7:
    slot_s = (uint16_t)(acc);
L_09FA:
    if ((uint16_t)(slot_r) == (uint16_t)(0U)) { goto L_0A1A; }
    memset_far_bytes(arg_a, arg_b, slot_l, slot_r);
    acc = (uint16_t)(slot_r);
    arg_a = (uint16_t)(arg_a + acc);
L_0A1A:
    acc = (uint16_t)(slot_t);
    slot_t = (uint16_t)(slot_t - 1U);
    if ((int16_t)(acc) <= 0) { goto L_0A4C; }
    acc = (uint16_t)str_ncopy_far(arg_a, arg_b, slot_j, slot_i, slot_t);
    acc = (uint16_t)(slot_t);
    arg_a = (uint16_t)(arg_a + acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    arg_a = (uint16_t)(arg_a + 1U);
    acc = (uint16_t)(slot_e);
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
L_0A4C:
    if ((uint16_t)(slot_s) != (uint16_t)(0U)) { goto L_0A55; }
    goto L_0038;
L_0A55:
    memset_far_bytes(arg_a, arg_b, slot_l, slot_s);
    acc = (uint16_t)(slot_s);
    arg_a = (uint16_t)(arg_a + acc);
    goto L_0038;
L_0A72:
    return acc;
}

/**
 * @brief vsprintf_emit_padded_field @ F8BE:0B03 (phys 0xF96E3, 167 B, 69 insns)
 *        Emit formatted field with width padding and alignment
 */
uint16_t vsprintf_emit_padded_field(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    (void)slot_c;
    src = (uint16_t)(arg_c);
    acc = (uint16_t)(slot_b);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    slot_b = (uint16_t)(slot_b - 1U);
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, base, (uint8_t)(0U));
L_001F:
    acc = (uint16_t)(src);
    data = (uint16_t)(data - data);
    if ((arg_d) != 0U) { uint32_t num = ((uint32_t)data << 16) | acc; acc = (uint16_t)(num / (arg_d)); data = (uint16_t)(num % (arg_d)); }
    dst = (uint16_t)(acc);
    if ((acc) == 0U) { goto L_0057; }
    slot_b = (uint16_t)(slot_b - 1U);
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    acc = (uint16_t)(src);
    data = (uint16_t)(data - data);
    if ((arg_d) != 0U) { uint32_t num = ((uint32_t)data << 16) | acc; acc = (uint16_t)(num / (arg_d)); data = (uint16_t)(num % (arg_d)); }
    base = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF8BEU, (uint16_t)(base + 0xC8CU))));
    cnt = (uint16_t)(acc);
    base = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    mem_write8(seg_ds, base, (uint8_t)(lo8(acc)));
    src = (uint16_t)(dst);
    goto L_001F;
L_0057:
    slot_b = (uint16_t)(slot_b - 1U);
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    base = (uint16_t)(src);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF8BEU, (uint16_t)(base + 0xC8CU))));
L_006D:
    cnt = (uint16_t)(acc);
    base = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(lo8(cnt)));
    mem_write8(seg_ds, base, (uint8_t)(lo8(acc)));
    base = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, base)) == (uint8_t)(0U)) { goto L_0095; }
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    arg_a = (uint16_t)(arg_a + 1U);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    slot_b = (uint16_t)(slot_b + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, base)));
    goto L_006D;
L_0095:
    base = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, base, (uint8_t)(0U));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    return acc;
}

/**
 * @brief vsprintf_format_integer @ F8BE:0BAA (phys 0xF978A, 246 B, 84 insns)
 *        Convert 16/32-bit integer to decimal/hex/octal ASCII digits
 */
uint16_t vsprintf_format_integer(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    (void)slot_f;
    src = (uint16_t)(arg_e);
    acc = (uint16_t)(slot_a);
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    slot_e = (uint16_t)(slot_e - 1U);
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0U));
L_001F:
    acc = (uint16_t)crt_udiv32(arg_c, arg_d, src, data);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = (uint16_t)(acc | data);
    if ((acc) == 0U) { goto L_0078; }
    slot_e = (uint16_t)(slot_e - 1U);
    acc = (uint16_t)(slot_e);
    data = (uint16_t)(slot_d);
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    acc = (uint16_t)crt_umod32(arg_c, arg_d, src, data);
    base = (uint16_t)(acc);
    dst = (uint16_t)(slot_g);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF8BEU, (uint16_t)(base + 0xC8CU))));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    arg_c = (uint16_t)(acc);
    arg_d = (uint16_t)(data);
    goto L_001F;
L_0078:
    slot_e = (uint16_t)(slot_e - 1U);
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_c);
    base = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xF8BEU, (uint16_t)(base + 0xC8CU))));
L_0088:
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0U)) { goto L_00A3; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    arg_a = (uint16_t)(arg_a + 1U);
    base = (uint16_t)(slot_e);
    seg_es = seg_ds;
    slot_e = (uint16_t)(slot_e + 1U);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, base)));
    goto L_0088;
L_00A3:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0U));
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(arg_b);
    return acc;
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) - 1U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(cnt)));
    acc = (uint16_t)(acc + mem_read16(seg_ss, (uint16_t)(frame_bp + src)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    outw(0x0003U, (uint16_t)(acc));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    return acc;
}

/**
 * @brief crt_parse_uint16 @ F988:0000 (phys 0xF9880, 48 B, 17 insns)
 *        Parse unsigned 16-bit integer from ASCII string
 */
uint16_t crt_parse_uint16(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U))) < (int16_t)(0U)) { goto L_0017; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) | 0x0020U));
    acc = (uint16_t)(0xFFFFU);
    goto L_0020;
L_0017:
    acc = (uint16_t)(arg_a);
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 4U), (uint16_t)(acc));
L_0020:
    return acc;
}

/**
 * @brief fpu_transcendental_entry @ F9EB:0000 (phys 0xF9EB0, 20 B, 12 insns)
 *        Entry wrapper into 80287 transcendental math library
 */
uint16_t fpu_transcendental_entry(uint16_t arg_a)
{
    uint16_t acc = 0U;
    double fpu_st[8] = { 0.0 };
    fpu_push(fpu_st, (double)(int16_t)arg_a);
    acc = (uint16_t)rt_common_helper_k();
    return acc;
}

/**
 * @brief fpu_math_library_core @ F9F4:000E (phys 0xF9F4E, 3410 B, 415 insns)
 *        80287 elementary & transcendental math library core
 */
uint16_t fpu_math_library_core(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    bool carry_flag = false;
    double fpu_st[8] = { 0.0 };
    (void)src;
    stk_sp = (uint16_t)(stk_sp - 0x0076U);
    frame_bp = (uint16_t)(stk_sp);
    src = (uint16_t)(0x006EU);
    acc = (uint16_t)(0xFA8AU);
    seg_ds = (uint16_t)(acc);
    fpu_transcendental(fpu_st, "fnstcw");
    fpu_transcendental(fpu_st, "fldcw");
L_0018:
    carry_flag = true;
    base = (uint16_t)(0x004EU);
    acc = (uint16_t)rt_common_helper_l();
    acc = set_hi8(acc, (uint8_t)(lo8(acc)));
    data = set_hi8(data, (uint8_t)(lo8(data)));
    carry_flag = false;
    base = (uint16_t)(0x005EU);
    acc = (uint16_t)rt_common_helper_l();
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(acc)));
    base = (uint16_t)(acc);
    base = set_hi8(base, (uint8_t)(0U));
    return acc;
    acc = (uint16_t)rt_common_helper_m();
    if (carry_flag) { goto L_008E; }
    goto L_0088;
    acc = (uint16_t)rt_common_helper_m();
    if (carry_flag) { goto L_00A2; }
    goto L_009C;
    acc = (uint16_t)rt_common_helper_m();
    if (!carry_flag) { goto L_00BA; }
    goto L_00A2;
    acc = (uint16_t)rt_common_helper_m();
    if (!carry_flag) { goto L_00BA; }
    goto L_008E;
    acc = (uint16_t)rt_common_helper_m();
    base = set_hi8(base, (uint8_t)(hi8(base) >> (1U & 0x1FU)));
    if (carry_flag) { goto L_005A; }
    return acc;
L_005A:
    return acc;
    acc = (uint16_t)rt_common_helper_m();
    goto L_00A2;
    fpu_push(fpu_st, 1.0);
    (void)fpu_compare(fpu_st[0], fpu_st[1]); (void)fpu_pop(fpu_st);
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_hi8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))));
    if (true) { goto L_00BA; }
    if (carry_flag) { goto L_0088; }
    goto L_009C;
    fpu_push(fpu_st, 1.0);
    (void)fpu_compare(fpu_st[0], fpu_st[1]); (void)fpu_pop(fpu_st);
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_hi8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))));
    if (true) { goto L_00BA; }
    if (carry_flag) { goto L_009C; }
L_0088:
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 0x19U))) & (0x10U)) == 0U) { goto L_00BA; }
L_008E:
    (void)fpu_pop(fpu_st);
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, (double)(int16_t)mem_read16(seg_ds, 0x1DCU));
    goto L_01C6;
L_009C:
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 0x19U))) & (0x10U)) == 0U) { goto L_00BA; }
L_00A2:
    (void)fpu_pop(fpu_st);
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, 0.0);
    goto L_01C6;
    (void)fpu_pop(fpu_st);
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, 1.0);
    goto L_01C6;
L_00BA:
    return acc;
    if (((hi8(data)) & (0x0DU)) != 0U) { goto L_00D7; }
    (void)fpu_compare(fpu_st[0], 0.0);
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))) & (0x40U)) != 0U) { goto L_00D4; }
    data = set_hi8(data, (uint8_t)(hi8(data) + 0x84U));
    goto L_00D7;
L_00D4:
    data = set_hi8(data, (uint8_t)(hi8(data) + 0x88U));
L_00D7:
    if (((lo8(data)) & (0x0DU)) != 0U) { goto L_00F7; }
    fpu_transcendental(fpu_st, "fincstp");
    (void)fpu_compare(fpu_st[0], 0.0);
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    fpu_transcendental(fpu_st, "fdecstp");
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))) & (0x40U)) != 0U) { goto L_00F4; }
    data = set_lo8(data, (uint8_t)(lo8(data) + 0x84U));
    goto L_00F7;
L_00F4:
    data = set_lo8(data, (uint8_t)(lo8(data) + 0x88U));
L_00F7:
    acc = set_lo8(acc, (uint8_t)(hi8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 0x0FU));
    base = (uint16_t)(0x004EU);
    acc = set_hi8(acc, (uint8_t)(lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 0x0FU));
    base = (uint16_t)(0x005EU);
    if ((uint8_t)(lo8(acc)) < (uint8_t)(0x24U)) { goto L_0112; }
    if ((uint8_t)(hi8(acc)) >= (uint8_t)(6U)) { goto L_011C; }
L_0112:
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + hi8(acc)));
    base = (uint16_t)(acc);
    base = set_hi8(base, (uint8_t)(0U));
    return acc;
L_011C:
    fpu_transcendental(fpu_st, "fnclex");
    mem_write_f32(seg_ss, (uint16_t)(frame_bp + 4U), (float)(fpu_st[0]));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 2U))));
    if (((lo8(acc)) & (1U)) != 0U) { goto L_00BA; }
    if (((lo8(acc)) & (0x20U)) != 0U) { goto L_00BA; }
    (void)fpu_pop(fpu_st);
    dst = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 4U)));
    data = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 6U)));
    goto L_0224;
    acc = (uint16_t)rt_common_helper_m();
    if (carry_flag) { goto L_0146; }
    return acc;
L_0146:
    fpu_push(fpu_st, fpu_st[0]);
    mem_write16(seg_ss, (uint16_t)(frame_bp + 4U), (uint16_t)(int16_t)(fpu_pop(fpu_st)));
    fpu_push(fpu_st, fpu_st[0]);
    fpu_st[0] = (fpu_st[0] < 0.0) ? -fpu_st[0] : fpu_st[0];
    acc = (uint16_t)rt_common_helper_n();
    (void)fpu_compare(fpu_st[0], (double)(int16_t)mem_read16(seg_ds, 0x24AU));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_hi8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))));
    if (carry_flag) { goto L_019A; }
    (void)fpu_compare(fpu_st[0], (double)(int16_t)mem_read16(seg_ds, 0x24CU));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_hi8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))));
    if (!carry_flag) { goto L_01A4; }
    acc = (uint16_t)rt_common_helper_o();
    if (true) { goto L_018E; }
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 2U))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 0x10U));
    if ((lo8(acc)) == 0U) { goto L_0194; }
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1AU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1AU)) | lo8(acc)));
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 0x18U))) & (lo8(acc))) != 0U) { goto L_0194; }
    goto L_01BC;
L_018E:
    fpu_push(fpu_st, 1.0);
    { double v = fpu_pop(fpu_st); fpu_st[0] += v; }
L_0194:
    (void)fpu_pop(fpu_st);
    goto L_01C6;
L_019A:
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, 0.0);
    acc = set_lo8(acc, (uint8_t)(0x10U));
    goto L_01AE;
L_01A4:
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, (double)(int16_t)mem_read16(seg_ds, 0x1DCU));
    acc = set_lo8(acc, (uint8_t)(8U));
L_01AE:
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1AU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1AU)) | lo8(acc)));
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 0x18U))) & (lo8(acc))) == 0U) { goto L_01BC; }
    (void)fpu_pop(fpu_st);
    goto L_01C6;
L_01BC:
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, (double)(int16_t)mem_read16(seg_ss, (uint16_t)(frame_bp + 4U)));
    return acc;
L_01C6:
    base = set_hi8(base, (uint8_t)(hi8(base) >> (1U & 0x1FU)));
    if (!carry_flag) { goto L_01CD; }
    fpu_st[0] = -fpu_st[0];
L_01CD:
    mem_write16(seg_ss, frame_bp, (uint16_t)(0xFFFFU));
    return acc;
    fpu_push(fpu_st, 1.0);
    fpu_push(fpu_st, fpu_st[0]);
    fpu_transcendental(fpu_st, "fprem");
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))));
    (void)fpu_compare(fpu_st[0], 0.0);
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    (void)fpu_pop(fpu_st);
    (void)fpu_pop(fpu_st);
    if (((lo8(acc)) & (4U)) != 0U) { goto L_0207; }
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 3U))) & (0x40U)) == 0U) { goto L_0209; }
    if (((lo8(acc)) & (2U)) == 0U) { goto L_0207; }
    if (((lo8(data)) & (2U)) == 0U) { goto L_0207; }
    base = set_hi8(base, (uint8_t)(hi8(base) + 1U));
L_0207:
    carry_flag = true;
    return acc;
L_0209:
    carry_flag = false;
    return acc;
    dst = (uint16_t)(acc);
    acc = (uint16_t)(acc | data);
    if ((acc) != 0U) { goto L_021E; }
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, 1.0);
    return acc;
L_021E:
    src = (uint16_t)(0x0070U);
    return acc;
L_0224:
    if ((int16_t)((data) & (data)) < 0) { goto L_0232; }
    acc = (uint16_t)(dst);
    if (((data) & (data)) == 0U) { goto L_022F; }
    acc = set_hi8(acc, (uint8_t)(hi8(acc) | 0x80U));
L_022F:
    goto L_02BA;
L_0232:
    fpu_push(fpu_st, fpu_st[0]);
    acc = (uint16_t)rt_common_helper_p();
    fpu_transcendental(fpu_st, "fxtract");
    { double t = fpu_st[0]; fpu_st[0] = fpu_st[1]; fpu_st[1] = t; }
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(int16_t)(fpu_st[0]));
    fpu_st[0] += fpu_st[1];
    fpu_st[0] = -fpu_st[0];
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, 1.0);
    { double v = fpu_pop(fpu_st); fpu_st[0] = v / fpu_st[0]; }
    fpu_transcendental(fpu_st, "fscale");
    fpu_transcendental(fpu_st, "fst");
    mem_write16(seg_ss, (uint16_t)(frame_bp + 4U), (uint16_t)(int16_t)(fpu_pop(fpu_st)));
    acc = (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + 12U)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) & 0x7FU));
    acc = (uint16_t)(acc - mem_read16(seg_ss, (uint16_t)(frame_bp + 2U)));
    if ((uint16_t)(acc) >= (uint16_t)(0x7FFFU)) { goto L_0284; }
    mem_write16(seg_ss, (uint16_t)(frame_bp + 12U), (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    mem_write16(seg_ss, (uint16_t)(frame_bp + 4U), (uint16_t)(acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 6U), (uint16_t)(acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 8U), (uint16_t)(acc));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 10U), (uint16_t)(acc));
    fpu_push(fpu_st, (double)(int16_t)mem_read16(seg_ss, (uint16_t)(frame_bp + 4U)));
    { double v = fpu_pop(fpu_st); fpu_st[0] += v; }
    goto L_0292;
L_0284:
    fpu_push(fpu_st, (double)(int16_t)mem_read16(seg_ds, 0x24CU));
    { double t = fpu_st[0]; fpu_st[0] = fpu_st[1]; fpu_st[1] = t; }
    fpu_transcendental(fpu_st, "fscale");
    (void)fpu_pop(fpu_st);
L_0292:
    acc = (uint16_t)(dst);
    if ((uint16_t)(data) == (uint16_t)(0xFFFFU)) { goto L_029F; }
    acc = set_hi8(acc, (uint8_t)(hi8(acc) | 0x80U));
    goto L_02A1;
L_029F:
    acc = (uint16_t)(0U - acc);
L_02A1:
    acc = (uint16_t)rt_common_helper_q();
    goto L_02BD;
    if (((data) & (data)) == 0U) { goto L_02B3; }
    if ((int16_t)((data) & (data)) < 0) { goto L_02E6; }
L_02AD:
    acc = (uint16_t)rt_common_helper_r();
    goto L_0018;
L_02B3:
    if ((uint16_t)(dst) >= (uint16_t)(0x0040U)) { goto L_02AD; }
    acc = (uint16_t)(dst);
L_02BA:
    acc = (uint16_t)rt_common_helper_s();
L_02BD:
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 2U))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) & 0x3DU));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1AU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1AU)) | lo8(acc)));
    acc = set_hi8(acc, (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x18U))));
    acc = set_hi8(acc, (uint8_t)(~(hi8(acc))));
    if (((hi8(acc)) & (lo8(acc))) != 0U) { goto L_02DD; }
L_02D2:
    (void)fpu_pop(fpu_st);
    mem_write16(seg_ss, frame_bp, (uint16_t)(0xFFFFU));
    return acc;
L_02DD:
    (void)fpu_pop(fpu_st);
    acc = (uint16_t)rt_common_helper_r();
    return acc;
L_02E6:
    if ((uint16_t)(data) != (uint16_t)(0xFFFFU)) { goto L_02AD; }
    if ((uint16_t)(dst) >= (uint16_t)(0xFFC0U)) { goto L_02AD; }
    acc = (uint16_t)(dst);
    acc = (uint16_t)(0U - acc);
    fpu_transcendental(fpu_st, "fnclex");
    acc = (uint16_t)rt_common_helper_s();
    fpu_push(fpu_st, 1.0);
    { double v = fpu_pop(fpu_st); fpu_st[0] = v / fpu_st[0]; }
    mem_write16(seg_ss, (uint16_t)(frame_bp + 2U), (uint16_t)(fpu_read_status(fpu_st)));
    if (((mem_read8(seg_ss, (uint16_t)(frame_bp + 2U))) & (0x3FU)) == 0U) { goto L_02D2; }
    fpu_transcendental(fpu_st, "fnclex");
    (void)fpu_pop(fpu_st);
    fpu_push(fpu_st, fpu_st[0]);
    fpu_push(fpu_st, 1.0);
    { double v = fpu_pop(fpu_st); fpu_st[0] = v / fpu_st[0]; }
    acc = (uint16_t)(dst);
    acc = (uint16_t)(0U - acc);
    acc = (uint16_t)rt_common_helper_q();
    goto L_02BD;
    fpu_push(fpu_st, fpu_st[0]);
    goto L_032B;
L_0328:
    fpu_st[0] *= fpu_st[1];
L_032B:
    acc = (uint16_t)(acc >> (1U & 0x1FU));
    if (!carry_flag) { goto L_0328; }
    if ((acc) == 0U) { goto L_0343; }
    fpu_push(fpu_st, fpu_st[0]);
L_0334:
    fpu_st[0] *= fpu_st[1];
    acc = (uint16_t)(acc >> (1U & 0x1FU));
    if (!carry_flag) { goto L_0334; }
    fpu_st[0] *= fpu_st[1];
    if ((acc) != 0U) { goto L_0334; }
    (void)fpu_pop(fpu_st);
L_0343:
    return acc;
    mem_write16(seg_ss, (uint16_t)(frame_bp + 4U), (uint16_t)(dst));
    mem_write16(seg_ss, (uint16_t)(frame_bp + 6U), (uint16_t)(data));
    fpu_push(fpu_st, (double)mem_read_f32(seg_ss, (uint16_t)(frame_bp + 4U)));
    return acc;
}

/**
 * @brief crt_muldiv_u32_helper @ FACA:0000 (phys 0xFACA0, 82 B, 40 insns)
 *        32-bit unsigned multiply/divide arithmetic helper
 */
uint16_t crt_muldiv_u32_helper(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g)
{
    (void)arg_c;
    (void)arg_f;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)(1U);
    src = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    base = (uint16_t)(seg_ds);
    base = (uint16_t)(base | src);
    if ((base) == 0U) { goto L_0045; }
    cnt = (uint16_t)(arg_d);
    if ((int16_t)(cnt) > (int16_t)(0x000FU)) { goto L_0045; }
    data = (uint16_t)(1U);
    data = (uint16_t)(data << (lo8(cnt) & 0x1FU));
    if (((arg_a) & (0x00FEU)) != 0U) { goto L_0040; }
    cnt = (uint16_t)(arg_g);
    dst = (uint16_t)(arg_e);
    seg_es = seg_ds;
    acc = set_lo8(acc, (uint8_t)(0x20U));
    rep_scasb_far(seg_es, &dst, lo8(acc), &cnt, false);
    if (((arg_a) & (0x00FEU)) != 0U) { goto L_0040; }
    acc = (uint16_t)(acc - acc);
    if (((mem_read16(seg_ds, src)) & (data)) == 0U) { goto L_0045; }
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) ^ data));
    acc = (uint16_t)(1U);
    goto L_0045;
L_0040:
    acc = (uint16_t)(1U);
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) | data));
L_0045:
    return acc;
    acc = (uint16_t)(1U);
    return acc;
    acc = (uint16_t)(acc - acc);
    return acc;
}

/**
 * @brief crt_shift_u32_helper @ FACA:0052 (phys 0xFACF2, 46 B, 23 insns)
 *        32-bit shift/normalize runtime helper
 */
uint16_t crt_shift_u32_helper(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_b;
    (void)arg_d;
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    dst = (uint16_t)(arg_a);
    seg_es = seg_ds;
    cnt = (uint16_t)(arg_e);
    if ((cnt == 0U)) { goto L_001F; }
L_0010:
    acc = set_lo8(acc, mem_read8(seg_ds, src)); src++;
    rep_stosb_far(seg_es, &dst, lo8(acc), &cnt, false);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0010; }
    if (((lo8(acc)) & (lo8(acc))) != 0U) { goto L_001F; }
    dst = (uint16_t)(dst - 1U);
    cnt = (uint16_t)(cnt + 1U);
    acc = set_lo8(acc, (uint8_t)(0x20U));
    rep_stosb_far(seg_es, &dst, lo8(acc), &cnt, false);
L_001F:
    mem_write8(seg_es, dst, (uint8_t)(0U));
    return acc;
}
