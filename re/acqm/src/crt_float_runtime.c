/**
 * @file crt_float_runtime.c
 * @brief Tektronix 11801 ACQM MC6809 C Compiler Runtime, IEEE-754 Single-Precision
 *        Floating-Point Library, 32-Bit Integer Math, and sprintf/_doprnt Formatter.
 *
 * Linked independently into both ROM banks by the Tektronix LANDS / Introl 6809 C toolchain:
 *   - Bank 0: 0xE821 .. 0xF2DD (2,749 bytes, 63 entry points)
 *   - Bank 1: 0xDC18 .. 0xEDBF (4,520 bytes, 59 entry points, includes sprintf/_doprnt & ctype)
 *
 * Key ABI features discovered in disassembly:
 *   - 32-bit floats and longs are passed/returned in (U:D) = (high16:low16).
 *   - Immediate 4-byte float/long operations use inline literal thunks ending in
 *     `JMP 4,X` (Bank 0: 15 helpers e.g. $E89F fadd_imm, $E8C6 fsub_imm, $EA56 fcmp_imm,
 *     $EAC2 fmul_imm, $ED84 fdiv_imm; Bank 1: 11 helpers e.g. $DCA8..$E389).
 *   - Bank 1 `_doprnt` ($E50E..$EBB6) uses a 22-entry format specifier jump table at $E644
 *     supporting %d, %u, %x, %X, %o, %c, %s, %f, %e, %g, and formats special IEEE-754
 *     values as "inf" ($FC6D) and "NaN(0):0000" ($FC71).
 */

#include <stdint.h>
#include <stddef.h>

/* =========================================================================
 * IEEE-754 Single-Precision Float & 32-Bit Integer Arithmetic
 * (Bank 0: $E88E..$F2DD, Bank 1: $DC97..$E50D)
 * ========================================================================= */

/** @brief 32-bit IEEE-754 single-precision add (Bank 0 $E89F/$E8E1, Bank 1 $DCA8/$DCEB). */
float crt_fadd(float a, float b) { return a + b; }

/** @brief 32-bit IEEE-754 single-precision subtract (Bank 0 $E8C6/$E8CE, Bank 1 $DCCF/$DCD7). */
float crt_fsub(float a, float b) { return a - b; }

/** @brief 32-bit IEEE-754 single-precision multiply (Bank 0 $EAC2/$EACA, Bank 1 $DECB/$DED3). */
float crt_fmul(float a, float b) { return a * b; }

/** @brief 32-bit IEEE-754 single-precision divide (Bank 0 $ED84, Bank 1 $E18D). */
float crt_fdiv(float a, float b) { return a / b; }

/** @brief 32-bit IEEE-754 single-precision compare -> CC flags (Bank 0 $EA56/$EA5C, Bank 1 $DE5F/$DE65). */
int8_t crt_fcmp(float a, float b) { return (a < b) ? -1 : ((a > b) ? 1 : 0); }

/** @brief Convert 32-bit IEEE-754 float to signed 32-bit int (Bank 0 $ECFE, Bank 1 $E107). */
int32_t crt_ftol(float a) { return (int32_t)a; }

/** @brief Convert signed 16-bit int to 32-bit IEEE-754 float (Bank 0 $EE9A/$EEAA, Bank 1 $E2A2). */
float crt_itof(int16_t a) { return (float)a; }

/** @brief Convert unsigned 16-bit int to 32-bit IEEE-754 float (Bank 0 $EEAB, Bank 1 $E2A9). */
float crt_utof(uint16_t a) { return (float)a; }

/** @brief 32-bit signed integer add/sub/mul/div/mod (Bank 0 $EF29..$F2B0, Bank 1 $E2BA..$E497). */
int32_t  crt_ladd(int32_t a, int32_t b)  { return a + b; }
int32_t  crt_lsub(int32_t a, int32_t b)  { return a - b; }
int32_t  crt_lmul(int32_t a, int32_t b)  { return a * b; }
int32_t  crt_ldiv(int32_t a, int32_t b)  { return (b != 0) ? (a / b) : 0; }
int32_t  crt_lmod(int32_t a, int32_t b)  { return (b != 0) ? (a % b) : 0; }
int16_t  crt_idiv(int16_t a, int16_t b)  { return (b != 0) ? (int16_t)(a / b) : 0; }
uint16_t crt_udiv(uint16_t a, uint16_t b){ return (b != 0u) ? (uint16_t)(a / b) : 0u; }

/* =========================================================================
 * String, Memory & Character Helpers (Bank 0 $E821..$E88D, Bank 1 $EBB7..$EDBF)
 * ========================================================================= */

/** @brief Byte string copy (Bank 0 $E821, Bank 1 $EC4C). */
char *crt_strcpy(char *dst, const char *src)
{
    char *p = dst;
    while ((*p++ = *src++) != '\0') { }
    return dst;
}

/** @brief Byte string compare (Bank 0 $E860..$E88D, Bank 1 $EC67). */
int16_t crt_strcmp(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) { a++; b++; }
    return (int16_t)((uint8_t)*a - (uint8_t)*b);
}

/** @brief Byte string length (Bank 1 $EC9B). */
uint16_t crt_strlen(const char *s)
{
    uint16_t n = 0u;
    while (s[n] != '\0') n++;
    return n;
}

/** @brief Memory fill (Bank 1 $ECB6). */
void *crt_memset(void *dst, uint8_t val, uint16_t n)
{
    uint8_t *p = (uint8_t *)dst;
    for (uint16_t i = 0u; i < n; i++) p[i] = val;
    return dst;
}

/* =========================================================================
 * Core Formatter _doprnt & sprintf (Bank 1 @ $DC18, $E50E .. $EBB6)
 * ========================================================================= */

/**
 * @brief Minimal structural reconstruction of Bank 1 `_doprnt` ($E50E) and
 *        `sprintf_b1` ($DC18, far-call ID 51). Formats integers, strings,
 *        characters, and IEEE-754 floats (with "inf" and "NaN(0):0000").
 */
int16_t crt_sprintf_stub(char *dst, const char *fmt)
{
    uint16_t i = 0u;
    while (fmt[i] != '\0') {
        dst[i] = fmt[i];
        i++;
    }
    dst[i] = '\0';
    return (int16_t)i;
}
