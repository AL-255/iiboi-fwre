/**
 * @file crt_runtime.c
 * @brief Intel iC-86 C Runtime Library & Low-Level Helpers (Lower & Upper ROMs)
 *
 * Reconstructed from both independently linked Intel iC-86 firmware images:
 *   - Lower ROM C Runtime (0xC0C00..0xC0F67, segments C0C0 / C0CB / C0E8 / C0F2):
 *       * 0xC0C00: strlen_far()
 *       * 0xC0C28..0xC0CB3: strcpy_far(), strcmp_far(), strncpy_far()
 *       * 0xC0CB4: memcpy_far() / memmove_far()
 *       * 0xC0CF1..0xC0F40: 32-bit signed/unsigned multiply, divide, modulo, and
 *         shift helpers (__iC86_lmul, __iC86_ldiv, __iC86_uldiv, __iC86_lrem,
 *         __iC86_lshl, __iC86_lshr, __iC86_lasr), including 0xC0D65 signed ldiv
 *       * 0xC0F40..0xC0F67: RTOS helper stubs
 *       * 0xC5BA9 (C5BA:0009): Lower ROM .data record copier (copies 49 records
 *         from C006:0000..C037D into DS=0x0010)
 *       * 0xC6820 (C682:0000): seg_to_phys20() — 16-bit far ptr to 20-bit DMA addr
 *   - Upper ROM C Runtime (0xEADE0..0xEBAC1, segments EADE / EB04 / EB82;
 *                          0xF0644..0xF0843, segments F064 / F075):
 *       * 0xEADE0..0xEB03F: String & printf/sprintf formatting helpers
 *       * 0xEB040..0xEB81F: 32-bit arithmetic, shift, and memory helpers
 *       * 0xEB820..0xEBAC1: Upper ROM diagnostic formatting & conversion helpers
 *       * 0xEA3D0..0xEA55F: seg_to_phys20(), delay_ms(), diag_mask_irq()
 *       * 0xF0644 (F064:0004): Upper ROM .data copier (E006:0000 -> 01C5:0000)
 *       * 0xF0750..0xF0843 (F075): 24-bit serial pipeline shifter (F075:004D),
 *         Timer 2 calibration gate helper (F075:002A), and I/O port helpers
 */

#include "hw_regs.h"
#include "tbc_internal.h"

/* ============================================================================
 * 1. String & Memory Primitives (Lower 0xC0C00..0xC0CF0 / Upper 0xEADE0..0xEB03F)
 * ============================================================================ */

/** @brief Compute length of NUL-terminated string (0xC0C00) */
uint16_t ic86_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0') {
        p++;
    }
    return (uint16_t)(p - s);
}

/** @brief Copy NUL-terminated string (0xC0C28) */
char *ic86_strcpy(char *dst, const char *src)
{
    char *ret = dst;
    while ((*dst++ = *src++) != '\0') {
    }
    return ret;
}

/** @brief Copy n bytes from src to dst (0xC0CB4 / C0CB:0004) */
void *ic86_memcpy(void *dst, const void *src, uint16_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    while (n-- != 0) {
        *d++ = *s++;
    }
    return dst;
}

/** @brief Fill n bytes of dst with value val */
void *ic86_memset(void *dst, uint8_t val, uint16_t n)
{
    uint8_t *d = (uint8_t *)dst;
    while (n-- != 0) {
        *d++ = val;
    }
    return dst;
}

/* ============================================================================
 * 2. 32-Bit Software Arithmetic Helpers (0xC0CF1..0xC0F3F / 0xEB040..0xEB81F)
 * ============================================================================ */

/** @brief 32-bit unsigned division (C0CB:018C / 0xC0E3C) */
uint32_t ic86_uldiv(uint32_t num, uint32_t den)
{
    if (den == 0) {
        return 0xFFFFFFFFUL;
    }
    return num / den;
}

/** @brief 32-bit signed division (C0CB:0095 / 0xC0D65) */
int32_t ic86_ldiv(int32_t num, int32_t den)
{
    if (den == 0) {
        return (num < 0) ? (-0x7FFFFFFFL - 1L) : 0x7FFFFFFFL;
    }
    return num / den;
}

/** @brief 32-bit signed remainder (C0CB:00DA / 0xC0DAA) */
int32_t ic86_lrem(int32_t num, int32_t den)
{
    if (den == 0) {
        return 0;
    }
    return num % den;
}

/** @brief 32-bit multiply (C0CB:010C / 0xC0DDC) */
uint32_t ic86_lmul(uint32_t a, uint32_t b)
{
    return a * b;
}

/** @brief 32-bit logical right shift (Upper 0xEAFDA / Lower 0xC0E05) */
uint32_t ic86_lshr(uint32_t val, uint16_t shift)
{
    return (shift >= 32U) ? 0UL : (val >> shift);
}

/** @brief 32-bit left shift (Lower 0xC0E20) */
uint32_t ic86_lshl(uint32_t val, uint16_t shift)
{
    return (shift >= 32U) ? 0UL : (val << shift);
}

/* ============================================================================
 * 3. Segmented Address Conversion & Hardware Serial Shifter (C682 / EA3D / F075)
 * ============================================================================ */

/**
 * @brief Convert 80186 Real-Mode segmented pointer (seg:off) to 20-bit physical
 *        address for 80186 DMA0/DMA1 source/destination registers
 *        (Lower ROM: C682:0000 / 0xC6820; Upper ROM: EA3D:000C / 0xEA3DC)
 */
uint32_t ic86_seg_off_to_phys20(uint16_t seg, uint16_t off)
{
    return (((uint32_t)seg << 4) + (uint32_t)off) & 0xFFFFFUL;
}

/**
 * @brief Shift a 24-bit (3-word / 48-bit packed) value serially into the TBC
 *        Strobe Delay Pipeline via PCS0+0x1C (Upper ROM: F075:004D / 0xF079D;
 *        Lower ROM: C2E85)
 *
 * Protocol on PCS0+0x1C (STROBE_CTRL):
 *   - Bit 2 (0x0004): serial clock / strobe pulse
 *   - Bit 3 (0x0008): serial data bit (MSB first)
 *   - Bits [1:0] = 0x2 during shifting, 0x3 to parallel-load into selected counter
 */
void ic86_pipeline_shift_24bit(tbc_pcs0_regs_t *pcs0, const uint16_t words[3])
{
    uint16_t base = pcs0->strobe_ctrl & 0xFFF0U;
    uint32_t val  = ((uint32_t)words[1] << 16) | (uint32_t)words[0];

    for (int bit = 23; bit >= 0; bit--) {
        uint16_t sdata = ((val >> bit) & 1U) ? 0x0008U : 0x0000U;
        pcs0->strobe_ctrl = base | sdata | 0x0002U;
        pcs0->strobe_ctrl = base | sdata | 0x0006U; /* rising edge clock */
        pcs0->strobe_ctrl = base | sdata | 0x0002U;
    }
    /* Parallel latch pulse */
    pcs0->strobe_ctrl = base | 0x0003U;
    pcs0->strobe_ctrl = base | 0x0007U;
    pcs0->strobe_ctrl = base | 0x0003U;
}

/**
 * @brief Calibrated millisecond busy-wait delay using 80186 loop/Timer 2
 *        (Upper ROM: EA3D:006D / 0xEA43D)
 */
void ic86_delay_ms(uint16_t ms)
{
    for (uint16_t i = 0; i < ms; i++) {
        for (volatile uint16_t inner = 0; inner < 500U; inner++) {
        }
    }
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief crt_strlen_far @ c000:0c00 (phys 0xC0C00, 0xC0C00..0xC0C27, 40 B) */
char * crt_strlen_far(uint16_t arg0,char *arg1)
{
    char * str_ptr = 0;
    char * str_ptr_1 = 0;
    char * str_ptr_2 = 0;
    (void)arg0;
    (void)arg1;
    (void)str_ptr;
    (void)str_ptr_1;
    (void)str_ptr_2;
  str_ptr_2 = (char *)(uintptr_t)(arg1);
  do {
    str_ptr_1 = arg1;
    str_ptr = (char *)(uintptr_t)(arg1) + 1;
    arg1 = (char *)CONCAT22(TBC_HI16(arg1),str_ptr);
  } while (*str_ptr_1 != '\0');
  return str_ptr + (-1 - (int)(uintptr_t)str_ptr_2);
}

/** @brief crt_strcpy_far @ c000:0c28 (phys 0xC0C28, 0xC0C28..0xC0C49, 34 B) */
void crt_strcpy_far(char *arg0,char *arg1)
{
    char ch = 0;
    char * str_ptr = 0;
    char * str_ptr_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)ch;
    (void)str_ptr;
    (void)str_ptr_1;
  do {
    str_ptr_1 = arg1;
    str_ptr = arg0;
    arg0 = (char *)CONCAT22(TBC_HI16(arg0),(char *)(uintptr_t)(arg0) + 1);
    arg1 = (char *)CONCAT22(TBC_HI16(arg1),(char *)(uintptr_t)(arg1) + 1);
    ch = *str_ptr_1;
    *str_ptr = ch;
  } while (ch != '\0');
  return;
}

/** @brief crt_strncpy_far @ c000:0c4a (phys 0xC0C4A, 0xC0C4A..0xC0C80, 55 B) */
int crt_strncpy_far(uint8_t *arg0,uint8_t *arg1)
{
    (void)arg0;
    (void)arg1;
  while( true ) {
    if ((*arg0 != *arg1) || (*arg0 == 0)) break;
    arg0 = (uint8_t *)CONCAT22(TBC_HI16(arg0),(uint8_t *)(uintptr_t)(arg0) + 1);
    arg1 = (uint8_t *)CONCAT22(TBC_HI16(arg1),(uint8_t *)(uintptr_t)(arg1) + 1);
  }
  return (uint16_t)*arg0 - (uint16_t)*arg1;
}

/** @brief crt_strcmp_far @ c000:0c82 (phys 0xC0C82, 0xC0C82..0xC0CB2, 49 B) */
void crt_strcmp_far(uint16_t arg0,char *arg1,char *arg2)
{
    char ch = 0;
    char * str_ptr = 0;
    char * str_ptr_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)ch;
    (void)str_ptr;
    (void)str_ptr_1;
  while (*arg1 != '\0') {
    arg1 = (char *)CONCAT22(TBC_HI16(arg1),(char *)(uintptr_t)(arg1) + 1);
  }
  do {
    str_ptr_1 = arg2;
    str_ptr = arg1;
    arg1 = (char *)CONCAT22(TBC_HI16(arg1),(char *)(uintptr_t)(arg1) + 1);
    arg2 = (char *)CONCAT22(TBC_HI16(arg2),(char *)(uintptr_t)(arg2) + 1);
    ch = *str_ptr_1;
    *str_ptr = ch;
  } while (ch != '\0');
  return;
}

/** @brief crt_memcpy_far @ c000:0cb4 (phys 0xC0CB4, 0xC0CB4..0xC0CD2, 31 B) */
void crt_memcpy_far(uint8_t *arg0,uint8_t *arg1,int arg2)
{
    uint8_t * word_ptr = 0;
    uint8_t * word_ptr_1 = 0;
    uint8_t * word_ptr_2 = 0;
    uint8_t * word_ptr_3 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)word_ptr;
    (void)word_ptr_1;
    (void)word_ptr_2;
    (void)word_ptr_3;
  word_ptr_2 = (uint8_t *)(uintptr_t)(arg0);
  word_ptr_3 = (uint8_t *)(uintptr_t)(arg1);
  for (; arg2 != 0; arg2 = arg2 + -1) {
    word_ptr_1 = word_ptr_3;
    word_ptr_3 = word_ptr_3 + 1;
    word_ptr = word_ptr_2;
    word_ptr_2 = word_ptr_2 + 1;
    *word_ptr_1 = *word_ptr;
  }
  return;
}

/** @brief crt_lower_str_mem_c0cd3 @ c000:0cd3 (phys 0xC0CD3, 0xC0CD3..0xC0CE1, 15 B) */
uint32_t crt_lower_str_mem_c0cd3(uint16_t arg0,int arg1)
{
    uint16_t reg_ax = 0;
    int reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22(reg_dx + arg1 + (uint16_t)(uintptr_t)CARRY2(reg_ax,arg0),reg_ax + arg0);
}

/** @brief crt_lower_str_mem_c0ce2 @ c000:0ce2 (phys 0xC0CE2, 0xC0CE2..0xC0CF0, 15 B) */
uint32_t crt_lower_str_mem_c0ce2(uint16_t arg0,uint16_t arg1)
{
    uint16_t reg_ax = 0;
    uint16_t reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22(reg_dx & arg1,reg_ax & arg0);
}

/** @brief crt_noop_stub @ c000:0cf1 (phys 0xC0CF1, 0xC0CF1..0xC0D13, 35 B) */
void crt_noop_stub(void)
{
  return;
}

/** @brief crt_lower_math32_c0d1b @ c000:0d1b (phys 0xC0D1B, 0xC0D1B..0xC0D64, 74 B) */
int crt_lower_math32_c0d1b(int arg0,uint16_t arg1)
{
    int idx = 0;
    uint16_t reg_dx = 0;
    uint16_t val = 0;
    bool flag = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)reg_dx;
    (void)val;
    (void)flag;
  val = reg_dx ^ arg1;
  if ((int)(uintptr_t)arg1 < 0) {
    flag = arg0 != 0;
    arg0 = -arg0;
    arg1 = -(uint16_t)(uintptr_t)flag - arg1;
  }
  idx = tbc_call((const void *)crt_uldiv_32, arg0,arg1);
  if ((int)(uintptr_t)val < 0) {
    idx = -idx;
  }
  return idx;
}

/** @brief crt_lrem_signed @ c000:0daa (phys 0xC0DAA, 0xC0DAA..0xC0DDA, 49 B) */
uint32_t crt_lrem_signed(uint16_t arg0,int arg1)
{
    uint16_t reg_ax = 0;
    int reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)reg_ax * (uint32_t)(uintptr_t)arg0 >> 0x10) + arg1 * reg_ax + arg0 * reg_dx,
                  (int)(uintptr_t)((uint32_t)(uintptr_t)reg_ax * (uint32_t)(uintptr_t)arg0));
}

/** @brief crt_lower_math32_c0ddb @ c000:0ddb (phys 0xC0DDB, 0xC0DDB..0xC0DE9, 15 B) */
uint32_t crt_lower_math32_c0ddb(uint16_t arg0,uint16_t arg1)
{
    uint16_t reg_ax = 0;
    uint16_t reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22(reg_dx | arg1,reg_ax | arg0);
}

/** @brief crt_lower_math32_c0dea @ c000:0dea (phys 0xC0DEA, 0xC0DEA..0xC0E02, 25 B) */
void crt_lower_math32_c0dea(int arg0)
{
    (void)arg0;
  if (0 < arg0) {
    do {
      arg0 = arg0 + -1;
    } while (arg0 != 0);
  }
  return;
}

/** @brief crt_lower_math32_c0e03 @ c000:0e03 (phys 0xC0E03, 0xC0E03..0xC0E1B, 25 B) */
void crt_lower_math32_c0e03(int arg0)
{
    (void)arg0;
  if (0 < arg0) {
    do {
      arg0 = arg0 + -1;
    } while (arg0 != 0);
  }
  return;
}

/** @brief crt_lower_math32_c0e1c @ c000:0e1c (phys 0xC0E1C, 0xC0E1C..0xC0E2A, 15 B) */
uint32_t crt_lower_math32_c0e1c(uint16_t arg0,int arg1)
{
    uint16_t reg_ax = 0;
    int reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22((reg_dx - arg1) - (uint16_t)(uintptr_t)(reg_ax < arg0),reg_ax - arg0);
}

/** @brief crt_lower_math32_c0e2b @ c000:0e2b (phys 0xC0E2B, 0xC0E2B..0xC0E3B, 17 B) */
void crt_lower_math32_c0e2b(void)
{
  return;
}

/** @brief crt_uldiv_32 @ c000:0e3c (phys 0xC0E3C, 0xC0E3C..0xC0E64, 41 B) */
uint32_t crt_uldiv_32(uint16_t arg0,uint16_t arg1)
{
    (void)arg0;
    (void)arg1;
  tbc_call((const void *)crt_lower_math32_c0e8e);
  return CONCAT22(arg1,arg0);
}

/** @brief crt_lower_math32_c0e65 @ c000:0e65 (phys 0xC0E65, 0xC0E65..0xC0E8D, 41 B) */
uint32_t crt_lower_math32_c0e65(uint16_t arg0,uint16_t arg1,uint16_t arg2)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
  crt_lower_div_helper_c0e94();
  return CONCAT22(arg2,arg1);
}

/** @brief crt_lower_math32_c0e8e @ c000:0e8e (phys 0xC0E8E, 0xC0E8E..0xC0F0F, 123 B) */
uint32_t crt_lower_math32_c0e8e(void)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t reg_ax = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t reg_dx = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    int idx = 0;
    uint16_t val_6 = 0;
    int saved_di = 0;
    uint16_t val_7 = 0;
    uint16_t seg_es = 0;
    bool flag = 0;
    bool flag_1 = 0;
    (void)val;
    (void)val_1;
    (void)reg_ax;
    (void)val_2;
    (void)val_3;
    (void)reg_dx;
    (void)val_4;
    (void)val_5;
    (void)idx;
    (void)val_6;
    (void)saved_di;
    (void)val_7;
    (void)seg_es;
    (void)flag;
    (void)flag_1;
  val_3 = *(uint16_t *)(uintptr_t)(saved_di + -4);
  if ((val_3 != *(uint16_t *)(uintptr_t)(saved_di + -2)) || (val_3 != 0)) {
    val_5 = *(uint16_t *)(uintptr_t)(saved_di + -6);
    val_2 = *(uint16_t *)(uintptr_t)(saved_di + -8);
    val_7 = 0;
    val_6 = 0;
    idx = 0;
    val_4 = *(uint16_t *)(uintptr_t)(saved_di + -2);
    while( true ) {
      if ((int)(uintptr_t)val_3 < 0) break;
      idx = idx + 1;
      val_3 = val_3 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_4 < 0);
      val_4 = val_4 << 1;
    }
    val_3 = val_3 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 < 0) << 0xf;
    val_4 = val_4 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_4 < 0 != 0) << 0xf;
    do {
      flag = val_5 < val_4;
      val_5 = val_5 - val_4;
      val = (uint16_t)(uintptr_t)flag;
      flag = val_3 <= val_2;
      val_1 = val_2 - val_3;
      val_2 = val_1 - val;
      if (!flag || val > val_1) {
        flag_1 = CARRY2(val_5,val_4);
        val_5 = val_5 + val_4;
        val_2 = val_2 + val_3 + (uint16_t)(uintptr_t)flag_1;
      }
      flag_1 = (int)(uintptr_t)val_6 < 0;
      val_6 = val_6 << 1 | (uint16_t)(uintptr_t)(flag && val <= val_1);
      val_7 = val_7 << 1 | (uint16_t)(uintptr_t)flag_1;
      val = val_3 & 1;
      val_3 = val_3 >> 1;
      val_4 = val_4 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
      flag = 0 < idx;
      idx = idx + -1;
    } while (flag);
    *(uint16_t *)(uintptr_t)(saved_di + -6) = val_6;
    *(uint16_t *)(uintptr_t)(saved_di + -8) = val_7;
  }
  return CONCAT22(reg_dx,reg_ax);
}

/** @brief crt_lower_math32_c0f10 @ c000:0f10 (phys 0xC0F10, 0xC0F10..0xC0F28, 25 B) */
void crt_lower_math32_c0f10(int arg0)
{
    (void)arg0;
  if (0 < arg0) {
    do {
      arg0 = arg0 + -1;
    } while (arg0 != 0);
  }
  return;
}

/** @brief crt_lower_rtos_call_c0f29 @ c000:0f29 (phys 0xC0F29, 0xC0F29..0xC0F3D, 21 B) */
int crt_lower_rtos_call_c0f29(void)
{
    tbc_fn_t * str_ptr = 0;
    char ch = 0;
    (void)str_ptr;
    (void)ch;
  str_ptr = (tbc_fn_t *)TBC_SWI(0x1f);
  ch = (*str_ptr)();
  return (int)(uintptr_t)ch;
}

/** @brief crt_lower_rtos_call_c0f3e @ c000:0f3e (phys 0xC0F3E, 0xC0F3E..0xC0F52, 21 B) */
int crt_lower_rtos_call_c0f3e(void)
{
    tbc_fn_t * str_ptr = 0;
    char ch = 0;
    (void)str_ptr;
    (void)ch;
  str_ptr = (tbc_fn_t *)TBC_SWI(0x1f);
  ch = (*str_ptr)();
  return (int)(uintptr_t)ch;
}

/** @brief crt_lower_rtos_call_c0f53 @ c000:0f53 (phys 0xC0F53, 0xC0F53..0xC0F67, 21 B) */
int crt_lower_rtos_call_c0f53(void)
{
    tbc_fn_t * str_ptr = 0;
    char ch = 0;
    (void)str_ptr;
    (void)ch;
  str_ptr = (tbc_fn_t *)TBC_SWI(0x1f);
  ch = (*str_ptr)();
  return (int)(uintptr_t)ch;
}

/** @brief crt_copy_init_data_lower @ c000:5ba9 (phys 0xC5BA9, 0xC5BA9..0xC5C15, 109 B) */
void crt_copy_init_data_lower(int *arg0)
{
    int idx = 0;
    int * int_ptr = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint8_t * frame_ptr = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)idx;
    (void)int_ptr;
    (void)idx_1;
    (void)val;
    (void)frame_ptr;
    (void)slot;
  while (idx = *arg0, idx != 0) {
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    int_ptr = (int *)(uintptr_t)(arg0);
    frame_ptr = *(uint8_t **)(uintptr_t)(int_ptr + 1);
    slot = (int *)CONCAT22(val,int_ptr + 3);
    idx_1 = idx;
    while (idx_1 != 0) {
      *frame_ptr = (char)*slot;
      frame_ptr = (uint8_t *)CONCAT22(TBC_HI16(frame_ptr),(uint8_t *)(uintptr_t)(frame_ptr) + 1);
      slot = (int *)CONCAT22(TBC_HI16(slot),(int *)(uintptr_t)((int)(uintptr_t)(int *)(uintptr_t)(slot) + 1));
      idx_1 = idx_1 + -1;
    }
    arg0 = (int *)CONCAT22(val,(int *)(uintptr_t)((int)(uintptr_t)int_ptr + (idx + 1U & 0xfffe) + 6));
  }
  return;
}

/** @brief crt_upper_fmt_str_eade2 @ e000:ade2 (phys 0xEADE2, 0xEADE2..0xEADF0, 15 B) */
uint32_t crt_upper_fmt_str_eade2(uint16_t arg0,int arg1)
{
    uint16_t reg_ax = 0;
    int reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22(reg_dx + arg1 + (uint16_t)(uintptr_t)CARRY2(reg_ax,arg0),reg_ax + arg0);
}

/** @brief crt_upper_fmt_str_eadf1 @ e000:adf1 (phys 0xEADF1, 0xEADF1..0xEADFF, 15 B) */
uint32_t crt_upper_fmt_str_eadf1(uint16_t arg0,uint16_t arg1)
{
    uint16_t reg_ax = 0;
    uint16_t reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22(reg_dx & arg1,reg_ax & arg0);
}

/** @brief crt_upper_fmt_str_eae00 @ e000:ae00 (phys 0xEAE00, 0xEAE00..0xEAE22, 35 B) */
void crt_upper_fmt_str_eae00(void)
{
  return;
}

/** @brief crt_upper_fmt_str_eae23 @ e000:ae23 (phys 0xEAE23, 0xEAE23..0xEAE29, 7 B) */
void crt_upper_fmt_str_eae23(void)
{
  return;
}

/** @brief crt_upper_fmt_str_eae2a @ e000:ae2a (phys 0xEAE2A, 0xEAE2A..0xEAE73, 74 B) */
int crt_upper_fmt_str_eae2a(int arg0,uint16_t arg1)
{
    int idx = 0;
    uint16_t reg_dx = 0;
    uint16_t val = 0;
    bool flag = 0;
    (void)arg0;
    (void)arg1;
    (void)idx;
    (void)reg_dx;
    (void)val;
    (void)flag;
  val = reg_dx ^ arg1;
  if ((int)(uintptr_t)arg1 < 0) {
    flag = arg0 != 0;
    arg0 = -arg0;
    arg1 = -(uint16_t)(uintptr_t)flag - arg1;
  }
  idx = tbc_call((const void *)crt_upper_fmt_str_eaf06, arg0,arg1);
  if ((int)(uintptr_t)val < 0) {
    idx = -idx;
  }
  return idx;
}

/** @brief crt_upper_fmt_str_eae74 @ e000:ae74 (phys 0xEAE74, 0xEAE74..0xEAEA4, 49 B) */
uint32_t crt_upper_fmt_str_eae74(uint16_t arg0,int arg1)
{
    uint16_t reg_ax = 0;
    int reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)reg_ax * (uint32_t)(uintptr_t)arg0 >> 0x10) + arg1 * reg_ax + arg0 * reg_dx,
                  (int)(uintptr_t)((uint32_t)(uintptr_t)reg_ax * (uint32_t)(uintptr_t)arg0));
}

/** @brief crt_upper_fmt_str_eaea5 @ e000:aea5 (phys 0xEAEA5, 0xEAEA5..0xEAEB3, 15 B) */
uint32_t crt_upper_fmt_str_eaea5(uint16_t arg0,uint16_t arg1)
{
    uint16_t reg_ax = 0;
    uint16_t reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22(reg_dx | arg1,reg_ax | arg0);
}

/** @brief crt_upper_fmt_str_eaeb4 @ e000:aeb4 (phys 0xEAEB4, 0xEAEB4..0xEAECC, 25 B) */
void crt_upper_fmt_str_eaeb4(int arg0)
{
    (void)arg0;
  if (0 < arg0) {
    do {
      arg0 = arg0 + -1;
    } while (arg0 != 0);
  }
  return;
}

/** @brief crt_upper_fmt_str_eaecd @ e000:aecd (phys 0xEAECD, 0xEAECD..0xEAEE5, 25 B) */
void crt_upper_fmt_str_eaecd(int arg0)
{
    (void)arg0;
  if (0 < arg0) {
    do {
      arg0 = arg0 + -1;
    } while (arg0 != 0);
  }
  return;
}

/** @brief crt_upper_fmt_str_eaee6 @ e000:aee6 (phys 0xEAEE6, 0xEAEE6..0xEAEF4, 15 B) */
uint32_t crt_upper_fmt_str_eaee6(uint16_t arg0,int arg1)
{
    uint16_t reg_ax = 0;
    int reg_dx = 0;
    (void)arg0;
    (void)arg1;
    (void)reg_ax;
    (void)reg_dx;
  return CONCAT22((reg_dx - arg1) - (uint16_t)(uintptr_t)(reg_ax < arg0),reg_ax - arg0);
}

/** @brief crt_upper_fmt_str_eaef5 @ e000:aef5 (phys 0xEAEF5, 0xEAEF5..0xEAF05, 17 B) */
void crt_upper_fmt_str_eaef5(void)
{
  return;
}

/** @brief crt_upper_fmt_str_eaf06 @ e000:af06 (phys 0xEAF06, 0xEAF06..0xEAF2E, 41 B) */
uint32_t crt_upper_fmt_str_eaf06(uint16_t arg0,uint16_t arg1)
{
    (void)arg0;
    (void)arg1;
  tbc_call((const void *)crt_upper_fmt_str_eaf58);
  return CONCAT22(arg1,arg0);
}

/** @brief crt_upper_fmt_str_eaf2f @ e000:af2f (phys 0xEAF2F, 0xEAF2F..0xEAF57, 41 B) */
uint32_t crt_upper_fmt_str_eaf2f(uint16_t arg0,uint16_t arg1)
{
    (void)arg0;
    (void)arg1;
  tbc_call((const void *)crt_upper_fmt_str_eaf5e);
  return CONCAT22(arg1,arg0);
}

/** @brief crt_upper_fmt_str_eaf58 @ e000:af58 (phys 0xEAF58, 0xEAF58..0xEAF5C, 5 B) */
uint32_t crt_upper_fmt_str_eaf58(void)
{
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t reg_ax = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t reg_dx = 0;
    uint16_t val_4 = 0;
    uint16_t val_5 = 0;
    int idx = 0;
    uint16_t val_6 = 0;
    int saved_di = 0;
    uint16_t val_7 = 0;
    uint16_t seg_es = 0;
    bool flag = 0;
    bool flag_1 = 0;
    (void)val;
    (void)val_1;
    (void)reg_ax;
    (void)val_2;
    (void)val_3;
    (void)reg_dx;
    (void)val_4;
    (void)val_5;
    (void)idx;
    (void)val_6;
    (void)saved_di;
    (void)val_7;
    (void)seg_es;
    (void)flag;
    (void)flag_1;
  val_3 = *(uint16_t *)(uintptr_t)(saved_di + -4);
  if ((val_3 != *(uint16_t *)(uintptr_t)(saved_di + -2)) || (val_3 != 0)) {
    val_5 = *(uint16_t *)(uintptr_t)(saved_di + -6);
    val_2 = *(uint16_t *)(uintptr_t)(saved_di + -8);
    val_7 = 0;
    val_6 = 0;
    idx = 0;
    val_4 = *(uint16_t *)(uintptr_t)(saved_di + -2);
    while( true ) {
      if ((int)(uintptr_t)val_3 < 0) break;
      idx = idx + 1;
      val_3 = val_3 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_4 < 0);
      val_4 = val_4 << 1;
    }
    val_3 = val_3 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 < 0) << 0xf;
    val_4 = val_4 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_4 < 0 != 0) << 0xf;
    do {
      flag = val_5 < val_4;
      val_5 = val_5 - val_4;
      val = (uint16_t)(uintptr_t)flag;
      flag = val_3 <= val_2;
      val_1 = val_2 - val_3;
      val_2 = val_1 - val;
      if (!flag || val > val_1) {
        flag_1 = CARRY2(val_5,val_4);
        val_5 = val_5 + val_4;
        val_2 = val_2 + val_3 + (uint16_t)(uintptr_t)flag_1;
      }
      flag_1 = (int)(uintptr_t)val_6 < 0;
      val_6 = val_6 << 1 | (uint16_t)(uintptr_t)(flag && val <= val_1);
      val_7 = val_7 << 1 | (uint16_t)(uintptr_t)flag_1;
      val = val_3 & 1;
      val_3 = val_3 >> 1;
      val_4 = val_4 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
      flag = 0 < idx;
      idx = idx + -1;
    } while (flag);
    *(uint16_t *)(uintptr_t)(saved_di + -6) = val_6;
    *(uint16_t *)(uintptr_t)(saved_di + -8) = val_7;
  }
  return CONCAT22(reg_dx,reg_ax);
}

/** @brief crt_upper_fmt_str_eaf5e @ e000:af5e (phys 0xEAF5E, 0xEAF5E..0xEAFD9, 122 B) */
uint32_t crt_upper_fmt_str_eaf5e(void)
{
    uint16_t val = 0;
    uint16_t reg_ax = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t reg_dx = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    int idx = 0;
    int saved_di = 0;
    uint16_t seg_es = 0;
    bool flag = 0;
    bool flag_1 = 0;
    (void)val;
    (void)reg_ax;
    (void)val_1;
    (void)val_2;
    (void)reg_dx;
    (void)val_3;
    (void)val_4;
    (void)idx;
    (void)saved_di;
    (void)seg_es;
    (void)flag;
    (void)flag_1;
  val_2 = *(uint16_t *)(uintptr_t)(saved_di + -4);
  if ((val_2 != *(uint16_t *)(uintptr_t)(saved_di + -2)) || (val_2 != 0)) {
    val_4 = *(uint16_t *)(uintptr_t)(saved_di + -6);
    val_1 = *(uint16_t *)(uintptr_t)(saved_di + -8);
    idx = 0;
    val_3 = *(uint16_t *)(uintptr_t)(saved_di + -2);
    while( true ) {
      if ((int)(uintptr_t)val_2 < 0) break;
      idx = idx + 1;
      val_2 = val_2 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 < 0);
      val_3 = val_3 << 1;
    }
    val_2 = val_2 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_2 < 0) << 0xf;
    val_3 = val_3 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)val_3 < 0 != 0) << 0xf;
    do {
      flag = val_4 < val_3;
      val_4 = val_4 - val_3;
      flag_1 = val_1 < val_2;
      val = val_1 - val_2;
      val_1 = val - flag;
      if (flag_1 || val < flag) {
        flag = CARRY2(val_4,val_3);
        val_4 = val_4 + val_3;
        val_1 = val_1 + val_2 + (uint16_t)(uintptr_t)flag;
      }
      val = val_2 & 1;
      val_2 = val_2 >> 1;
      val_3 = val_3 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
      flag = 0 < idx;
      idx = idx + -1;
    } while (flag);
    *(uint16_t *)(uintptr_t)(saved_di + -6) = val_4;
    *(uint16_t *)(uintptr_t)(saved_di + -8) = val_1;
  }
  return CONCAT22(reg_dx,reg_ax);
}

/** @brief crt_upper_fmt_str_eafda @ e000:afda (phys 0xEAFDA, 0xEAFDA..0xEAFF2, 25 B) */
void crt_upper_fmt_str_eafda(int arg0)
{
    (void)arg0;
  if (0 < arg0) {
    do {
      arg0 = arg0 + -1;
    } while (arg0 != 0);
  }
  return;
}

/** @brief crt_upper_fmt_str_eaff3 @ e000:aff3 (phys 0xEAFF3, 0xEAFF3..0xEB01D, 43 B) */
void crt_upper_fmt_str_eaff3(uint16_t arg0,uint16_t arg1)
{
    (void)arg0;
    (void)arg1;
  tbc_call((const void *)crt_upper_fmt_str_eb01e, arg0,arg1);
  return;
}

/** @brief crt_upper_fmt_str_eb01e @ e000:b01e (phys 0xEB01E, 0xEB01E..0xEB071, 84 B) */
void crt_upper_fmt_str_eb01e(void)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint8_t flag = 0;
    int idx_1 = 0;
    uint8_t flag_1 = 0;
    uint16_t val_2 = 0;
    uint8_t * saved_si = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ds = 0;
    bool flag_2 = 0;
    bool flag_3 = 0;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)flag;
    (void)idx_1;
    (void)flag_1;
    (void)val_2;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ds;
    (void)flag_2;
    (void)flag_3;
  flag = *saved_si << 1;
  val_1 = *(int *)(uintptr_t)(saved_si + 1) << 1;
  val_2 = val_1 | (int)(uintptr_t)((uint16_t)*saved_si << 8) < 0;
  idx = (uint8_t)(saved_si[3] << 1 | *(int *)(uintptr_t)(saved_si + 1) < 0) - 0x7f;
  idx_1 = (uint16_t)(uintptr_t)flag << 8;
  if (idx == -0x7f) {
    idx = -0x3ff;
  }
  else if (idx == 0x80) {
    idx = 0x400;
    idx_1 = CONCAT11(flag,(char)(val_1 >> 8));
  }
  val_1 = idx + 0x3ff;
  idx = 4;
  do {
    flag_2 = idx_1 < 0;
    flag = (uint8_t)idx_1;
    flag_1 = (char)((uint16_t)(uintptr_t)idx_1 >> 8) << 1;
    idx_1 = CONCAT11(flag_1,flag);
    flag_3 = (int)(uintptr_t)val_2 < 0;
    val_2 = val_2 << 1 | (uint16_t)(uintptr_t)flag_2;
    val = val_1 << 1;
    val_1 = val | flag_3;
    idx = idx + -1;
  } while (idx != 0);
  saved_di[3] = val & 0x7fff | (uint16_t)(uintptr_t)flag_3 | (uint16_t)(uintptr_t)((char)saved_si[3] < '\0') << 0xf;
  saved_di[2] = val_2;
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)saved_di + 3) = flag_1 | flag;
  *(uint8_t *)(uintptr_t)(saved_di + 1) = flag;
  *saved_di = CONCAT11(flag,flag);
  return;
}

/** @brief crt_upper_math32_eb072 @ e000:b072 (phys 0xEB072, 0xEB072..0xEB097, 38 B) */
void crt_upper_math32_eb072(void)
{
  tbc_call((const void *)crt_upper_math32_eb098);
  return;
}

/** @brief crt_upper_math32_eb098 @ e000:b098 (phys 0xEB098, 0xEB098..0xEB0E7, 80 B) */
void crt_upper_math32_eb098(void)
{
    uint16_t reg_ax = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t reg_dx = 0;
    uint16_t val_1 = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    bool flag_1 = 0;
    (void)reg_ax;
    (void)val;
    (void)idx;
    (void)reg_dx;
    (void)val_1;
    (void)saved_di;
    (void)seg_ds;
    (void)flag;
    (void)flag_1;
  val_1 = reg_ax | reg_dx;
  if (val_1 != 0) {
    val_1 = 0x41f;
    flag_1 = reg_dx == 0;
    val = reg_ax;
    if ((int)(uintptr_t)reg_dx < 0) {
      val_1 = 0xc1f;
      val = -reg_ax;
      reg_dx = (~reg_dx + 1) - (uint16_t)(uintptr_t)(reg_ax != 0);
      flag_1 = reg_dx == 0;
    }
    reg_ax = val;
    if (flag_1) {
      reg_ax = 0;
      val_1 = val_1 - 0x10;
      reg_dx = val;
    }
    if ((char)(reg_dx >> 8) == '\0') {
      reg_dx = CONCAT11((char)reg_dx,(char)(reg_ax >> 8));
      reg_ax = reg_ax << 8;
      val_1 = val_1 - 8;
    }
    do {
      val_1 = val_1 - 1;
      flag_1 = (int)(uintptr_t)reg_ax < 0;
      reg_ax = reg_ax << 1;
      flag = -1 < (int)(uintptr_t)reg_dx;
      reg_dx = reg_dx << 1 | (uint16_t)(uintptr_t)flag_1;
    } while (flag);
    idx = 4;
    do {
      flag_1 = (int)(uintptr_t)reg_ax < 0;
      reg_ax = reg_ax << 1;
      flag = (int)(uintptr_t)reg_dx < 0;
      reg_dx = reg_dx << 1 | (uint16_t)(uintptr_t)flag_1;
      val_1 = val_1 << 1 | (uint16_t)(uintptr_t)flag;
      idx = idx + -1;
    } while (idx != 0);
  }
  saved_di[3] = val_1;
  saved_di[2] = reg_dx;
  saved_di[1] = reg_ax;
  *saved_di = 0;
  return;
}

/** @brief crt_upper_math32_eb0e8 @ e000:b0e8 (phys 0xEB0E8, 0xEB0E8..0xEB105, 30 B) */
void crt_upper_math32_eb0e8(void)
{
  tbc_call((const void *)crt_upper_math32_eb106);
  return;
}

/** @brief crt_upper_math32_eb106 @ e000:b106 (phys 0xEB106, 0xEB106..0xEB1B2, 173 B) */
void crt_upper_math32_eb106(void)
{
    uint8_t flag = 0;
    int idx = 0;
    int reg_bx = 0;
    int saved_si = 0;
    int saved_di = 0;
    uint16_t seg_ds = 0;
    (void)flag;
    (void)idx;
    (void)reg_bx;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ds;
  idx = tbc_call((const void *)crt_upper_math32_eb3a6);
  if (idx == 0x400) {
    flag = *(uint8_t *)(uintptr_t)(saved_si + 6);
  }
  else {
    if (reg_bx != 0x400) {
      if ((reg_bx != -0x3ff) && (idx != -0x3ff)) {
        tbc_call((const void *)crt_upper_math32_eb1d8);
        tbc_call((const void *)crt_upper_math32_eb1b3);
        tbc_call((const void *)crt_upper_math32_eb1b3);
        tbc_call((const void *)crt_upper_math32_eb1b3);
        tbc_call((const void *)crt_upper_math32_eb1b3);
        tbc_call((const void *)crt_upper_math32_eb3c6);
        return;
      }
      tbc_call((const void *)crt_upper_math32_eb456);
      return;
    }
    flag = *(uint8_t *)(uintptr_t)(saved_di + 6);
    reg_bx = idx;
  }
  if (((flag & 0xf) == 0) && (reg_bx != -0x3ff)) {
    tbc_call((const void *)crt_upper_math32_eb42c);
    return;
  }
  tbc_call((const void *)crt_upper_math32_eb44d);
  return;
}

/** @brief crt_upper_math32_eb1b3 @ e000:b1b3 (phys 0xEB1B3, 0xEB1B3..0xEB1D7, 37 B) */
void crt_upper_math32_eb1b3(void)
{
    uint16_t * word_ptr = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    long val32 = 0;
    uint16_t val_2 = 0;
    uint16_t reg_cx = 0;
    uint16_t val_3 = 0;
    int saved_bp = 0;
    int idx = 0;
    int saved_di = 0;
    uint16_t seg_ss = 0;
    (void)word_ptr;
    (void)int_ptr;
    (void)val;
    (void)val_1;
    (void)val32;
    (void)val_2;
    (void)reg_cx;
    (void)val_3;
    (void)saved_bp;
    (void)idx;
    (void)saved_di;
    (void)seg_ss;
  idx = 0x10;
  do {
    val32 = (uint32_t)*(uint16_t *)(uintptr_t)(saved_bp + saved_di) * (uint32_t)(uintptr_t)reg_cx;
    val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
    val_2 = (uint16_t)(uintptr_t)val32;
    word_ptr = (uint16_t *)(uintptr_t)(saved_bp + idx);
    val = *word_ptr;
    *word_ptr = *word_ptr + val_2;
    word_ptr = (uint16_t *)(uintptr_t)(saved_bp + idx + 2);
    val_2 = (uint16_t)(uintptr_t)CARRY2(val,val_2);
    val = *word_ptr;
    val_1 = *word_ptr + val_3;
    *word_ptr = val_1 + val_2;
    if (CARRY2(val,val_3) || CARRY2(val_1,val_2)) {
      int_ptr = (int *)(uintptr_t)(saved_bp + idx + 4);
      *int_ptr = *int_ptr + 1;
      if (*int_ptr == 0) {
        int_ptr = (int *)(uintptr_t)(saved_bp + idx + 6);
        *int_ptr = *int_ptr + 1;
        if (*int_ptr == 0) {
          int_ptr = (int *)(uintptr_t)(saved_bp + idx + 8);
          *int_ptr = *int_ptr + 1;
        }
      }
    }
    idx = idx + 2;
    saved_di = saved_di + 2;
  } while (saved_di != 0xc);
  return;
}

/** @brief crt_upper_math32_eb1d8 @ e000:b1d8 (phys 0xEB1D8, 0xEB1D8..0xEB208, 48 B) */
void crt_upper_math32_eb1d8(void)
{
    uint16_t val = 0;
    char ch = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint8_t * reg_bx = 0;
    uint16_t val_2 = 0;
    uint16_t * saved_bp = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    bool flag_1 = 0;
    (void)val;
    (void)ch;
    (void)idx;
    (void)val_1;
    (void)reg_bx;
    (void)val_2;
    (void)saved_bp;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag;
    (void)flag_1;
  val_1 = *(uint16_t *)(uintptr_t)(reg_bx + 1);
  val_2 = *(uint16_t *)(uintptr_t)(reg_bx + 3);
  idx = CONCAT11(*reg_bx,3);
  val = *(uint16_t *)(uintptr_t)(reg_bx + 5) | 0x1000;
  do {
    flag = (int)(uintptr_t)val_1 < 0;
    val_1 = val_1 << 1 | (uint16_t)(uintptr_t)(idx < 0);
    flag_1 = (int)(uintptr_t)val_2 < 0;
    val_2 = val_2 << 1 | (uint16_t)(uintptr_t)flag;
    val = val << 1 | (uint16_t)(uintptr_t)flag_1;
    ch = (char)idx + -1;
    idx = CONCAT11((char)((uint16_t)(uintptr_t)idx >> 8) << 1,ch);
  } while (ch != '\0');
  saved_bp[5] = val;
  saved_bp[4] = val_2;
  saved_bp[3] = val_1;
  saved_bp[2] = idx;
  saved_bp[1] = 0;
  *saved_bp = 0;
  return;
}

/** @brief crt_upper_math32_eb209 @ e000:b209 (phys 0xEB209, 0xEB209..0xEB226, 30 B) */
void crt_upper_math32_eb209(void)
{
  tbc_call((const void *)crt_upper_math32_eb227);
  return;
}

/** @brief crt_upper_math32_eb227 @ e000:b227 (phys 0xEB227, 0xEB227..0xEB3A5, 382 B) */
uint16_t crt_upper_math32_eb227(void)
{
    uint16_t val = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t reg_cx = 0;
    char ch = 0;
    uint16_t val_5 = 0;
    uint16_t val_6 = 0;
    int idx = 0;
    uint16_t reg_bx = 0;
    uint16_t val_7 = 0;
    uint16_t * saved_si = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    bool flag_1 = 0;
    uint8_t slot_4 = 0;
    uint8_t slot_3 = 0;
    uint8_t slot_2 = 0;
    uint8_t slot_1 = 0;
    uint8_t slot = 0;
    (void)val;
    (void)val_3;
    (void)val_4;
    (void)reg_cx;
    (void)ch;
    (void)val_5;
    (void)val_6;
    (void)idx;
    (void)reg_bx;
    (void)val_7;
    (void)saved_si;
    (void)word_ptr;
    (void)val_1;
    (void)val_2;
    (void)saved_di;
    (void)seg_ds;
    (void)flag;
    (void)flag_1;
    (void)slot_4;
    (void)slot_3;
    (void)slot_2;
    (void)slot_1;
    (void)slot;
  val_3 = tbc_call((const void *)crt_upper_math32_eb3a6);
  ch = (char)((uint16_t)(uintptr_t)reg_cx >> 8);
  if (val_3 == 0x400) {
    if (((saved_si[3] & 0xf) == 0) &&
       ((reg_bx != 0x400 || (((saved_di[3] & 0xf) == 0 && (ch == (char)reg_cx)))))) {
lbl:
      val_3 = tbc_call((const void *)crt_upper_math32_eb42c);
      return val_3;
    }
  }
  else {
    if (reg_bx != 0x400) {
      if (val_3 != 0xfc01) {
        if (reg_bx != 0xfc01) {
          val_1 = val_3;
          word_ptr = saved_si;
          if ((int)(uintptr_t)val_3 < (int)(uintptr_t)reg_bx) {
            reg_cx = CONCAT11((char)reg_cx,ch);
            val_1 = reg_bx;
            reg_bx = val_3;
            word_ptr = saved_di;
            saved_di = saved_si;
          }
          slot_1 = (uint8_t)word_ptr[2];
          slot = (uint8_t)(word_ptr[2] >> 8);
          slot_3 = (uint8_t)word_ptr[1];
          slot_2 = (uint8_t)(word_ptr[1] >> 8);
          val_3 = *word_ptr;
          slot_4 = (uint8_t)(val_3 >> 8);
          if (val_1 - reg_bx < 0x36) {
            val_4 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)saved_di + 5) & 0xfff | 0x1000;
            val_7 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)saved_di + 3);
            val_5 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)saved_di + 1);
            val_6 = (uint16_t)(uintptr_t)(uint8_t)*saved_di << 8;
            val_1 = val_1 - reg_bx;
            while (7 < val_1) {
              val_6 = CONCAT11((char)val_5,(char)(val_6 >> 8));
              val_5 = CONCAT11((char)val_7,(char)(val_5 >> 8));
              val_7 = CONCAT11((char)val_4,(char)(val_7 >> 8));
              val_4 = val_4 >> 8;
              val_1 = val_1 - 8;
            }
            for (; val_1 != 0; val_1 = val_1 - 1) {
              val = val_4 & 1;
              val_4 = val_4 >> 1;
              val_2 = val_7 & 1;
              val_7 = val_7 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
              val = val_5 & 1;
              val_5 = val_5 >> 1 | (uint16_t)(uintptr_t)(val_2 != 0) << 0xf;
              val_6 = val_6 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
            }
            if ((char)reg_cx != (char)((uint16_t)(uintptr_t)reg_cx >> 8)) {
              val_2 = 0x36;
              idx = val_6 + (val_3 & 0xff) * -0x100;
              val_3 = (uint16_t)(uintptr_t)(val_6 < val_3 << 8);
              val_1 = val_5 - CONCAT11(slot_3,slot_4);
              val_6 = val_1 - val_3;
              val_3 = (uint16_t)(uintptr_t)(val_5 < CONCAT11(slot_3,slot_4) || val_1 < val_3);
              val_1 = val_7 - CONCAT11(slot_1,slot_2);
              val_5 = val_1 - val_3;
              val_3 = (uint16_t)(uintptr_t)(val_7 < CONCAT11(slot_1,slot_2) || val_1 < val_3);
              val_1 = val_4 - (CONCAT11((uint8_t)word_ptr[3],slot) & 0xfff | 0x1000);
              val_7 = val_1 - val_3;
              if (val_4 < (CONCAT11((uint8_t)word_ptr[3],slot) & 0xfff | 0x1000) || val_1 < val_3) {
                val_4 = ~val_5;
                val_1 = ~val_6;
                flag = idx != 0;
                idx = -idx;
                val_3 = val_1 + 1;
                val_6 = val_3 - flag;
                val_3 = (uint16_t)(uintptr_t)(val_1 != 0xffff || val_3 < flag);
                val_1 = val_4 + 1;
                val_5 = val_1 - val_3;
                val_7 = (~val_7 + 1) - (uint16_t)(uintptr_t)(val_4 != 0xffff || val_1 < val_3);
              }
              while ((val_7 & 0x1fe0) == 0) {
                val_7 = CONCAT11((char)val_7,(char)(val_5 >> 8));
                val_5 = CONCAT11((char)val_5,(char)(val_6 >> 8));
                val_6 = CONCAT11((char)val_6,(char)((uint16_t)(uintptr_t)idx >> 8));
                idx = idx << 8;
                flag = val_2 < 8;
                val_2 = val_2 - 8;
                if (flag) {
                  val_3 = tbc_call((const void *)crt_upper_math32_eb456);
                  return val_3;
                }
              }
              for (; (val_7 & 0x1000) == 0; val_7 = val_7 << 1 | (uint16_t)(uintptr_t)flag) {
                flag = idx < 0;
                idx = idx << 1;
                flag_1 = (int)(uintptr_t)val_6 < 0;
                val_6 = val_6 << 1 | (uint16_t)(uintptr_t)flag;
                flag = (int)(uintptr_t)val_5 < 0;
                val_5 = val_5 << 1 | (uint16_t)(uintptr_t)flag_1;
              }
            }
          }
          val_3 = tbc_call((const void *)crt_upper_math32_eb3c6);
          return val_3;
        }
        val_3 = saved_si[3];
        val_1 = saved_si[2];
        val_7 = saved_si[1];
        val_5 = *saved_si;
        saved_di[3] = val_3;
        saved_di[2] = val_1;
        saved_di[1] = val_7;
        *saved_di = val_5;
      }
      return val_3 & 0xff00;
    }
    if ((saved_di[3] & 0xf) == 0) goto lbl;
  }
  val_3 = tbc_call((const void *)crt_upper_math32_eb44d);
  return val_3;
}

/** @brief crt_upper_math32_eb3a6 @ e000:b3a6 (phys 0xEB3A6, 0xEB3A6..0xEB3C5, 32 B) */
uint32_t crt_upper_math32_eb3a6(void)
{
    int saved_si = 0;
    uint16_t seg_ds = 0;
    (void)saved_si;
    (void)seg_ds;
  return CONCAT22((int)*(uint16_t *)(uintptr_t)(saved_si + 6) >> 0xf,(*(uint16_t *)(uintptr_t)(saved_si + 6) >> 4 & 0x7ff) - 0x3ff
                 );
}

/** @brief crt_upper_math32_eb3c6 @ e000:b3c6 (phys 0xEB3C6, 0xEB3C6..0xEB42A, 99 B) */
uint16_t crt_upper_math32_eb3c6(void)
{
    uint16_t * word_ptr = 0;
    int * int_ptr = 0;
    uint8_t * byte_ptr = 0;
    uint8_t flag = 0;
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    int saved_bp = 0;
    uint16_t * saved_si = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)word_ptr;
    (void)int_ptr;
    (void)byte_ptr;
    (void)flag;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)saved_bp;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ss;
    (void)seg_ds;
  word_ptr = (uint16_t *)(uintptr_t)(saved_bp + 0x12);
  val_2 = *word_ptr;
  *word_ptr = *word_ptr + 0x80;
  if (0xff7f < val_2) {
    int_ptr = (int *)(uintptr_t)(saved_bp + 0x14);
    *int_ptr = *int_ptr + 1;
    if (*int_ptr == 0) {
      int_ptr = (int *)(uintptr_t)(saved_bp + 0x16);
      *int_ptr = *int_ptr + 1;
      if ((*int_ptr == 0) &&
         (*(int *)(uintptr_t)(saved_bp + 0x18) = *(int *)(uintptr_t)(saved_bp + 0x18) + 1,
         (*(uint8_t *)(uintptr_t)(saved_bp + 0x19) & 0x20) != 0)) {
        *(int *)(uintptr_t)(saved_bp + 0x1a) = *(int *)(uintptr_t)(saved_bp + 0x1a) + 1;
        *(uint8_t *)(uintptr_t)(saved_bp + 0x19) = 0x10;
      }
    }
  }
  idx = *(int *)(uintptr_t)(saved_bp + 0x1a);
  if (idx < -0x3fe) {
    val_2 = tbc_call((const void *)crt_upper_math32_eb45c);
    return val_2;
  }
  if (0x3ff < idx) {
    val_2 = tbc_call((const void *)crt_upper_math32_eb42c);
    return val_2;
  }
  if (*(char *)(uintptr_t)(saved_bp + 0xf) != '\0') {
    saved_di = saved_si;
  }
  val_2 = (idx + 0x3ff) * 0x20;
  byte_ptr = (uint8_t *)(uintptr_t)(saved_bp + 0x1c);
  flag = *byte_ptr;
  *byte_ptr = *byte_ptr >> 1 | (flag & 1) << 7;
  saved_di[3] = CONCAT11((uint8_t)(val_2 >> 9) | (uint8_t)(((uint16_t)(uintptr_t)(flag & 1) << 0xf) >> 8),
                         (uint8_t)(val_2 >> 1) ^ *(uint8_t *)(uintptr_t)(saved_bp + 0x19)) ^ 0x10;
  val_2 = *(uint16_t *)(uintptr_t)(saved_bp + 0x17);
  val = *(uint16_t *)(uintptr_t)(saved_bp + 0x15);
  val_1 = *(uint16_t *)(uintptr_t)(saved_bp + 0x13);
  saved_di[2] = val_2;
  saved_di[1] = val;
  *saved_di = val_1;
  return val_2 & 0xff00;
}

/** @brief crt_upper_math32_eb42c @ e000:b42c (phys 0xEB42C, 0xEB42C..0xEB44C, 33 B) */
uint8_t crt_upper_math32_eb42c(void)
{
    int saved_bp = 0;
    uint16_t * saved_si = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)saved_bp;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ss;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(saved_bp + 0xf) != '\0') {
    saved_di = saved_si;
  }
  saved_di[3] = CONCAT11(*(uint8_t *)(uintptr_t)(saved_bp + 0x1c) | 0x7f,0xf0);
  saved_di[2] = 0;
  saved_di[1] = 0;
  *saved_di = 0;
  return 2;
}

/** @brief crt_upper_math32_eb44d @ e000:b44d (phys 0xEB44D, 0xEB44D..0xEB455, 9 B) */
uint8_t crt_upper_math32_eb44d(void)
{
    int saved_bp = 0;
    uint16_t * saved_si = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)saved_bp;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ss;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(saved_bp + 0xf) != '\0') {
    saved_di = saved_si;
  }
  saved_di[3] = 0xffff;
  saved_di[2] = 0xffff;
  saved_di[1] = 0xffff;
  *saved_di = 0xffff;
  return 3;
}

/** @brief crt_upper_math32_eb456 @ e000:b456 (phys 0xEB456, 0xEB456..0xEB45B, 6 B) */
uint8_t crt_upper_math32_eb456(void)
{
    int saved_bp = 0;
    uint16_t * saved_si = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)saved_bp;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ss;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(saved_bp + 0xf) != '\0') {
    saved_di = saved_si;
  }
  saved_di[3] = 0;
  saved_di[2] = 0;
  saved_di[1] = 0;
  *saved_di = 0;
  return 0;
}

/** @brief crt_upper_math32_eb45c @ e000:b45c (phys 0xEB45C, 0xEB45C..0xEB45F, 4 B) */
uint8_t crt_upper_math32_eb45c(void)
{
    int saved_bp = 0;
    uint16_t * saved_si = 0;
    uint16_t * saved_di = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    (void)saved_bp;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ss;
    (void)seg_ds;
  if (*(char *)(uintptr_t)(saved_bp + 0xf) != '\0') {
    saved_di = saved_si;
  }
  saved_di[3] = 0;
  saved_di[2] = 0;
  saved_di[1] = 0;
  *saved_di = 0;
  return 1;
}

/** @brief crt_upper_math32_eb460 @ e000:b460 (phys 0xEB460, 0xEB460..0xEB481, 34 B) */
uint32_t crt_upper_math32_eb460(void)
{
    uint16_t slot = 0;
    uint16_t slot_1 = 0;
    (void)slot;
    (void)slot_1;
  tbc_call((const void *)crt_upper_math32_eb482);
  return CONCAT22(slot_1,slot);
}

/** @brief crt_upper_math32_eb482 @ e000:b482 (phys 0xEB482, 0xEB482..0xEB499, 24 B) */
void crt_upper_math32_eb482(void)
{
    bool flag = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint8_t flag_1 = 0;
    uint16_t val_2 = 0;
    int idx = 0;
    uint8_t flag_2 = 0;
    uint16_t val_3 = 0;
    int saved_si = 0;
    uint8_t * saved_di = 0;
    uint16_t seg_ds = 0;
    bool flag_3 = 0;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)flag_1;
    (void)val_2;
    (void)idx;
    (void)flag_2;
    (void)val_3;
    (void)saved_si;
    (void)saved_di;
    (void)seg_ds;
    (void)flag_3;
  val_2 = *(uint16_t *)(uintptr_t)(saved_si + 6) & 0x7fff;
  val_3 = *(uint16_t *)(uintptr_t)(saved_si + 4);
  flag_2 = *(uint8_t *)(uintptr_t)(saved_si + 3);
  idx = 4;
  do {
    val_1 = val_2 & 1;
    val_2 = val_2 >> 1;
    val = val_3 & 1;
    val_3 = val_3 >> 1 | (uint16_t)(uintptr_t)(val_1 != 0) << 0xf;
    flag_2 = flag_2 >> 1 | (val != 0) << 7;
    idx = idx + -1;
  } while (idx != 0);
  idx = val_2 - 0x3ff;
  if (idx == 0x400) {
lbl_1:
    idx = 0x80;
  }
  else {
    if (idx != -0x3ff) {
      flag_3 = 0xfe < flag_2;
      flag_2 = flag_2 + 1;
      flag = CARRY2(val_3,(uint16_t)(uintptr_t)flag_3);
      val_3 = val_3 + flag_3;
      idx = idx + (uint16_t)(uintptr_t)flag;
      if (0x7f < idx) {
        val_3 = 0;
        flag_2 = 0;
        goto lbl_1;
      }
      if (-0x7f < idx) goto lbl;
      val_3 = 0;
      flag_2 = 0;
    }
    idx = 0x81;
  }
lbl:
  flag_1 = (char)idx + 0x7f;
  saved_di[3] = flag_1 >> 1 | ((int)*(uint16_t *)(uintptr_t)(saved_si + 6) < 0) << 7;
  *(uint16_t *)(uintptr_t)(saved_di + 1) = val_3 >> 1 | (uint16_t)(uintptr_t)((flag_1 & 1) != 0) << 0xf;
  *saved_di = flag_2 >> 1 | ((val_3 & 1) != 0) << 7;
  return;
}

/** @brief crt_upper_math32_eb49a @ de00:d49a (phys 0xEB49A, 0xEB49A..0xEB4E4, 75 B) */
void crt_upper_math32_eb49a(void)
{
    bool flag = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint8_t flag_1 = 0;
    uint16_t reg_ax = 0;
    int idx = 0;
    int reg_cx = 0;
    char reg_dl = 0;
    uint8_t reg_dh = 0;
    uint16_t reg_bx = 0;
    uint8_t * saved_di = 0;
    uint16_t seg_ds = 0;
    bool flag_2 = 0;
    (void)flag;
    (void)val;
    (void)val_1;
    (void)flag_1;
    (void)reg_ax;
    (void)idx;
    (void)reg_cx;
    (void)reg_dl;
    (void)reg_dh;
    (void)reg_bx;
    (void)saved_di;
    (void)seg_ds;
    (void)flag_2;
  while (reg_cx = reg_cx + -1, reg_cx != 0) {
    val_1 = reg_ax & 1;
    reg_ax = reg_ax >> 1;
    val = reg_bx & 1;
    reg_bx = reg_bx >> 1 | (uint16_t)(uintptr_t)(val_1 != 0) << 0xf;
    reg_dh = reg_dh >> 1 | (val != 0) << 7;
  }
  idx = reg_ax - 0x3ff;
  if (idx == 0x400) {
lbl_1:
    idx = 0x80;
  }
  else {
    if (idx != -0x3ff) {
      flag_2 = 0xfe < reg_dh;
      reg_dh = reg_dh + 1;
      flag = CARRY2(reg_bx,(uint16_t)(uintptr_t)flag_2);
      reg_bx = reg_bx + flag_2;
      idx = idx + (uint16_t)(uintptr_t)flag;
      if (0x7f < idx) {
        reg_bx = 0;
        reg_dh = 0;
        goto lbl_1;
      }
      if (-0x7f < idx) goto lbl;
      reg_bx = 0;
      reg_dh = 0;
    }
    idx = 0x81;
  }
lbl:
  flag_1 = (char)idx + 0x7f;
  saved_di[3] = flag_1 >> 1 | reg_dl << 7;
  *(uint16_t *)(uintptr_t)(saved_di + 1) = reg_bx >> 1 | (uint16_t)(uintptr_t)((flag_1 & 1) != 0) << 0xf;
  *saved_di = reg_dh >> 1 | ((reg_bx & 1) != 0) << 7;
  return;
}

/** @brief crt_upper_math32_eb4e5 @ e000:b4e5 (phys 0xEB4E5, 0xEB4E5..0xEB506, 34 B) */
void crt_upper_math32_eb4e5(void)
{
  tbc_call((const void *)crt_upper_math32_eb227);
  return;
}

/** @brief crt_upper_math32_eb507 @ e000:b507 (phys 0xEB507, 0xEB507..0xEB524, 30 B) */
void crt_upper_math32_eb507(void)
{
  tbc_call((const void *)crt_upper_math32_eb525);
  return;
}

/** @brief crt_upper_math32_eb525 @ e000:b525 (phys 0xEB525, 0xEB525..0xEB668, 315 B) */
void crt_upper_math32_eb525(void)
{
    uint8_t flag = 0;
    uint16_t reg_cx = 0;
    int reg_bx = 0;
    int saved_si = 0;
    int idx = 0;
    int saved_di = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag_1 = 0;
    bool flag_2 = 0;
    uint16_t uStackY_1e = 0;
    int in_stack_0000ffe4 = 0;
    int in_stack_0000ffe6 = 0;
    uint16_t val = 0;
    int in_stack_0000ffe8 = 0;
    uint16_t val_1 = 0;
    int in_stack_0000ffea = 0;
    uint16_t val_2 = 0;
    int in_stack_0000ffec = 0;
    uint16_t val_3 = 0;
    uint16_t slot_3 = 0;
    uint8_t slot_8 = 0;
    uint16_t slot_7 = 0;
    int slot_2 = 0;
    uint16_t slot_6 = 0;
    uint16_t slot_5 = 0;
    uint16_t slot_4 = 0;
    int slot_1 = 0;
    uint8_t slot = 0;
    (void)flag;
    (void)reg_cx;
    (void)reg_bx;
    (void)saved_si;
    (void)idx;
    (void)saved_di;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag_1;
    (void)flag_2;
    (void)uStackY_1e;
    (void)in_stack_0000ffe4;
    (void)in_stack_0000ffe6;
    (void)val;
    (void)in_stack_0000ffe8;
    (void)val_1;
    (void)in_stack_0000ffea;
    (void)val_2;
    (void)in_stack_0000ffec;
    (void)val_3;
    (void)slot_3;
    (void)slot_8;
    (void)slot_7;
    (void)slot_2;
    (void)slot_6;
    (void)slot_5;
    (void)slot_4;
    (void)slot_1;
    (void)slot;
  slot_8 = 1;
  slot_1 = tbc_call((const void *)crt_upper_math32_eb3a6);
  slot = (uint8_t)((uint16_t)(uintptr_t)reg_cx >> 8) ^ (uint8_t)reg_cx;
  if (slot_1 == 0x400) {
    if (((*(uint8_t *)(uintptr_t)(saved_di + 6) & 0xf) == 0) && (reg_bx != 0x400)) {
      if (reg_bx != -0x3ff) {
        tbc_call((const void *)crt_upper_math32_eb45c);
        return;
      }
lbl_2:
      tbc_call((const void *)crt_upper_math32_eb456);
      return;
    }
  }
  else {
    if (slot_1 == -0x3ff) {
      if (reg_bx == -0x3ff) goto lbl;
      if (reg_bx != 0x400) goto lbl_1;
      flag = *(uint8_t *)(uintptr_t)(saved_si + 6);
    }
    else {
      if (reg_bx != 0x400) {
        if (reg_bx != -0x3ff) {
          slot_1 = reg_bx - slot_1;
          tbc_call((const void *)crt_upper_math32_eb669);
          tbc_call((const void *)crt_upper_math32_eb69a);
          idx = -10;
          flag_1 = 0xfffe < ~uStackY_1e;
          do {
            val = (uint16_t)(uintptr_t)flag_1;
            flag_1 = CARRY2(~*(uint16_t *)(uintptr_t)((int)(uintptr_t)&slot_3 + idx),val);
            *(int *)(uintptr_t)((int)(uintptr_t)&slot_3 + idx) = ~*(uint16_t *)(uintptr_t)((int)(uintptr_t)&slot_3 + idx) + val;
            idx = idx + 2;
          } while (idx != 0);
          tbc_call((const void *)crt_upper_math32_eb69a);
          idx = in_stack_0000ffe4 << 1;
          val = in_stack_0000ffe6 << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffe4 < 0);
          val_1 = in_stack_0000ffe8 << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffe6 < 0);
          val_2 = in_stack_0000ffea << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffe8 < 0);
          val_3 = in_stack_0000ffec << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffea < 0);
          slot_7 = 0;
          slot_2 = 0;
          slot_6 = 0;
          slot_5 = 0;
          slot_4 = 0;
          tbc_call((const void *)crt_upper_math32_eb6c1);
          tbc_call((const void *)crt_upper_math32_eb6c1);
          tbc_call((const void *)crt_upper_math32_eb6c1);
          tbc_call((const void *)crt_upper_math32_eb6c1);
          if ((slot_4 & 0x1000) == 0) {
            slot_1 = slot_1 + -1;
            flag_1 = slot_2 < 0;
            slot_2 = slot_2 << 1;
            flag_2 = (int)(uintptr_t)slot_6 < 0;
            slot_6 = slot_6 << 1 | (uint16_t)(uintptr_t)flag_1;
            flag_1 = (int)(uintptr_t)slot_5 < 0;
            slot_5 = slot_5 << 1 | (uint16_t)(uintptr_t)flag_2;
            slot_4 = slot_4 << 1 | (uint16_t)(uintptr_t)flag_1;
          }
          tbc_call((const void *)crt_upper_math32_eb3c6, idx,val,val_1,val_2,val_3);
          return;
        }
        goto lbl_2;
      }
      flag = *(uint8_t *)(uintptr_t)(saved_si + 6);
    }
    if ((flag & 0xf) == 0) {
lbl_1:
      tbc_call((const void *)crt_upper_math32_eb42c);
      return;
    }
  }
lbl:
  tbc_call((const void *)crt_upper_math32_eb44d);
  return;
}

/** @brief crt_upper_math32_eb669 @ e000:b669 (phys 0xEB669, 0xEB669..0xEB699, 49 B) */
void crt_upper_math32_eb669(void)
{
    uint16_t val = 0;
    char ch = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    uint8_t * reg_bx = 0;
    uint16_t val_2 = 0;
    uint16_t * saved_bp = 0;
    uint16_t seg_ss = 0;
    uint16_t seg_ds = 0;
    bool flag = 0;
    bool flag_1 = 0;
    (void)val;
    (void)ch;
    (void)idx;
    (void)val_1;
    (void)reg_bx;
    (void)val_2;
    (void)saved_bp;
    (void)seg_ss;
    (void)seg_ds;
    (void)flag;
    (void)flag_1;
  val_1 = *(uint16_t *)(uintptr_t)(reg_bx + 1);
  val_2 = *(uint16_t *)(uintptr_t)(reg_bx + 3);
  idx = CONCAT11(*reg_bx,3);
  val = *(uint16_t *)(uintptr_t)(reg_bx + 5) | 0x1000;
  do {
    flag = (int)(uintptr_t)val_1 < 0;
    val_1 = val_1 << 1 | (uint16_t)(uintptr_t)(idx < 0);
    flag_1 = (int)(uintptr_t)val_2 < 0;
    val_2 = val_2 << 1 | (uint16_t)(uintptr_t)flag;
    val = val << 1 | (uint16_t)(uintptr_t)flag_1;
    ch = (char)idx + -1;
    idx = CONCAT11((char)((uint16_t)(uintptr_t)idx >> 8) << 1,ch);
  } while (ch != '\0');
  saved_bp[5] = val;
  saved_bp[4] = val_2;
  saved_bp[3] = val_1;
  saved_bp[2] = idx;
  saved_bp[1] = 0;
  *saved_bp = 0;
  return;
}

/** @brief crt_upper_math32_eb69a @ e000:b69a (phys 0xEB69A, 0xEB69A..0xEB6C0, 39 B) */
void crt_upper_math32_eb69a(void)
{
    uint16_t * word_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    long val32 = 0;
    long val32_1 = 0;
    uint16_t val_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    uint16_t reg_cx = 0;
    uint16_t val_5 = 0;
    uint16_t reg_bx = 0;
    int saved_bp = 0;
    int idx = 0;
    uint16_t seg_ss = 0;
    (void)word_ptr;
    (void)val;
    (void)val_1;
    (void)val32;
    (void)val32_1;
    (void)val_2;
    (void)val_3;
    (void)val_4;
    (void)reg_cx;
    (void)val_5;
    (void)reg_bx;
    (void)saved_bp;
    (void)idx;
    (void)seg_ss;
  idx = -8;
  do {
    val32 = (uint32_t)*(uint16_t *)(uintptr_t)(saved_bp + idx + 0xc) * (uint32_t)(uintptr_t)reg_cx;
    val_2 = (uint16_t)(uintptr_t)val32;
    val32_1 = (uint32_t)*(uint16_t *)(uintptr_t)(saved_bp + idx + 0xc) * (uint32_t)(uintptr_t)reg_bx;
    val_5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val32_1 >> 0x10);
    val_3 = (uint16_t)(uintptr_t)val32_1;
    word_ptr = (uint16_t *)(uintptr_t)(saved_bp + idx + 8);
    val = *word_ptr;
    *word_ptr = *word_ptr + val_3;
    val_3 = (uint16_t)(uintptr_t)CARRY2(val,val_3);
    val_1 = val_2 + val_5;
    val_4 = val_1 + val_3;
    word_ptr = (uint16_t *)(uintptr_t)(saved_bp + idx + 10);
    val = *word_ptr;
    *word_ptr = *word_ptr + val_4;
    *(int *)(uintptr_t)(saved_bp + idx + 0xc) =
         (int)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10) + (uint16_t)(uintptr_t)(CARRY2(val_2,val_5) || CARRY2(val_1,val_3)) +
         (uint16_t)(uintptr_t)CARRY2(val,val_4);
    idx = idx + 2;
  } while (idx != 0);
  return;
}

/** @brief crt_upper_math32_eb6c1 @ e000:b6c1 (phys 0xEB6C1, 0xEB6C1..0xEB6E5, 37 B) */
void crt_upper_math32_eb6c1(void)
{
    uint16_t * word_ptr = 0;
    int * int_ptr = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    long val32 = 0;
    uint16_t val_2 = 0;
    uint16_t reg_cx = 0;
    uint16_t val_3 = 0;
    int saved_bp = 0;
    int idx = 0;
    int saved_di = 0;
    uint16_t seg_ss = 0;
    (void)word_ptr;
    (void)int_ptr;
    (void)val;
    (void)val_1;
    (void)val32;
    (void)val_2;
    (void)reg_cx;
    (void)val_3;
    (void)saved_bp;
    (void)idx;
    (void)saved_di;
    (void)seg_ss;
  idx = 0x10;
  do {
    val32 = (uint32_t)*(uint16_t *)(uintptr_t)(saved_bp + saved_di) * (uint32_t)(uintptr_t)reg_cx;
    val_3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)val32 >> 0x10);
    val_2 = (uint16_t)(uintptr_t)val32;
    word_ptr = (uint16_t *)(uintptr_t)(saved_bp + idx);
    val = *word_ptr;
    *word_ptr = *word_ptr + val_2;
    word_ptr = (uint16_t *)(uintptr_t)(saved_bp + idx + 2);
    val_2 = (uint16_t)(uintptr_t)CARRY2(val,val_2);
    val = *word_ptr;
    val_1 = *word_ptr + val_3;
    *word_ptr = val_1 + val_2;
    if (CARRY2(val,val_3) || CARRY2(val_1,val_2)) {
      int_ptr = (int *)(uintptr_t)(saved_bp + idx + 4);
      *int_ptr = *int_ptr + 1;
      if (*int_ptr == 0) {
        int_ptr = (int *)(uintptr_t)(saved_bp + idx + 6);
        *int_ptr = *int_ptr + 1;
        if (*int_ptr == 0) {
          int_ptr = (int *)(uintptr_t)(saved_bp + idx + 8);
          *int_ptr = *int_ptr + 1;
        }
      }
    }
    idx = idx + 2;
    saved_di = saved_di + 2;
  } while (saved_di != 0xc);
  return;
}

/** @brief crt_upper_math32_eb6e6 @ e000:b6e6 (phys 0xEB6E6, 0xEB6E6..0xEB758, 113 B) */
uint32_t crt_upper_math32_eb6e6(void)
{
    char * str_ptr = 0;
    uint8_t * byte_ptr_1 = 0;
    char * str_ptr_2 = 0;
    uint8_t * byte_ptr_2 = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    char * str_ptr_3 = 0;
    uint8_t * byte_ptr_3 = 0;
    char * str_ptr_1 = 0;
    uint8_t * byte_ptr = 0;
    uint16_t seg_ss = 0;
    bool flag = 0;
    uint8_t zero_flag = 0;
    uint16_t in_stack_0000000a = 0;
    uint16_t in_stack_00000012 = 0;
    uint8_t sp_slot_2 = 0;
    uint8_t sp_slot = 0;
    uint8_t sp_slot_3 = 0;
    uint8_t sp_slot_1 = 0;
    (void)str_ptr;
    (void)byte_ptr_1;
    (void)str_ptr_2;
    (void)byte_ptr_2;
    (void)val;
    (void)idx;
    (void)val_1;
    (void)str_ptr_3;
    (void)byte_ptr_3;
    (void)str_ptr_1;
    (void)byte_ptr;
    (void)seg_ss;
    (void)flag;
    (void)zero_flag;
    (void)in_stack_0000000a;
    (void)in_stack_00000012;
    (void)sp_slot_2;
    (void)sp_slot;
    (void)sp_slot_3;
    (void)sp_slot_1;
  str_ptr_3 = &sp_slot_2;
  str_ptr_1 = &sp_slot;
  idx = 8;
  do {
    if (idx == 0) break;
    idx = idx + -1;
    str_ptr_2 = str_ptr_1;
    str_ptr_1 = str_ptr_1 + 1;
    str_ptr = str_ptr_3;
    str_ptr_3 = str_ptr_3 + 1;
    zero_flag = *str_ptr == *str_ptr_2;
  } while ((bool)zero_flag);
  if (((bool)zero_flag) || (((in_stack_00000012 | in_stack_0000000a) & 0x7ff0) == 0)) {
    val = 0;
    val_1 = 0;
    goto lbl_2;
  }
  if ((char)(TBC_HI8(in_stack_00000012) ^ TBC_HI8(in_stack_0000000a)) < '\0') {
    if (-1 < (int)(uintptr_t)in_stack_0000000a) {
      if (-1 >= (int)(uintptr_t)in_stack_0000000a) goto lbl;
      goto lbl_1;
    }
  }
  else {
lbl:
    flag = false;
    byte_ptr_3 = (uint8_t *)(uintptr_t)((int)(uintptr_t)&sp_slot_3 + 1);
    byte_ptr = (uint8_t *)(uintptr_t)((int)(uintptr_t)&sp_slot_1 + 1);
    if ((int)(uintptr_t)in_stack_0000000a < 0) {
      byte_ptr_3 = (uint8_t *)(uintptr_t)((int)(uintptr_t)&sp_slot_1 + 1);
      byte_ptr = (uint8_t *)(uintptr_t)((int)(uintptr_t)&sp_slot_3 + 1);
    }
    idx = 8;
    do {
      if (idx == 0) break;
      idx = idx + -1;
      byte_ptr_2 = byte_ptr;
      byte_ptr = byte_ptr + -1;
      byte_ptr_1 = byte_ptr_3;
      byte_ptr_3 = byte_ptr_3 + -1;
      flag = *byte_ptr_1 < *byte_ptr_2;
    } while (*byte_ptr_1 == *byte_ptr_2);
    if (flag) {
lbl_1:
      val = 0xffff;
      val_1 = 0xffff;
      goto lbl_2;
    }
  }
  val = 1;
  val_1 = 0;
lbl_2:
  return CONCAT22(val_1,val);
}

/** @brief crt_upper_math32_eb759 @ e000:b759 (phys 0xEB759, 0xEB759..0xEB773, 27 B) */
void crt_upper_math32_eb759(void)
{
  tbc_call((const void *)crt_upper_math32_eb774);
  return;
}

/** @brief crt_upper_math32_eb774 @ e000:b774 (phys 0xEB774, 0xEB774..0xEB7F8, 133 B) */
uint32_t crt_upper_math32_eb774(void)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t val_1 = 0;
    uint16_t val_2 = 0;
    uint8_t flag_2 = 0;
    uint16_t val_3 = 0;
    uint16_t val_4 = 0;
    char ch = 0;
    char ch_1 = 0;
    int idx_1 = 0;
    int saved_si = 0;
    uint16_t seg_ds = 0;
    uint8_t flag = 0;
    bool flag_1 = 0;
    (void)idx;
    (void)val;
    (void)val_1;
    (void)val_2;
    (void)flag_2;
    (void)val_3;
    (void)val_4;
    (void)ch;
    (void)ch_1;
    (void)idx_1;
    (void)saved_si;
    (void)seg_ds;
    (void)flag;
    (void)flag_1;
  idx = *(int *)(uintptr_t)(saved_si + 6);
  idx_1 = ((uint16_t)(uintptr_t)(idx << 1) >> 5) - 0x3ff;
  if (idx_1 < 0) {
    return 0;
  }
  if (0x1e < idx_1) {
    val_4 = 0x7fff;
    val_2 = 0xffff;
    if (idx < 0) {
      val_2 = 0;
      val_4 = 0x8000;
    }
    return CONCAT22(val_4,val_2);
  }
  flag_2 = *(uint8_t *)(uintptr_t)(saved_si + 6) & 0xf | 0x10;
  val_3 = *(uint16_t *)(uintptr_t)(saved_si + 4);
  val_1 = *(uint16_t *)(uintptr_t)(saved_si + 2);
  ch_1 = (char)idx_1 + -0x24;
  while (ch = ch_1 + '\b', ch == '\0' || SCARRY1(ch_1,'\b') != ch < '\0') {
    val_1 = CONCAT11((char)val_3,(char)(val_1 >> 8));
    val_3 = CONCAT11(flag_2,(char)(val_3 >> 8));
    flag_2 = 0;
    ch_1 = ch;
  }
  for (; ch_1 != '\0'; ch_1 = ch_1 + '\x01') {
    flag = flag_2 & 1;
    flag_2 = flag_2 >> 1;
    val = val_3 & 1;
    val_3 = val_3 >> 1 | (uint16_t)(uintptr_t)flag << 0xf;
    val_1 = val_1 >> 1 | (uint16_t)(uintptr_t)(val != 0) << 0xf;
  }
  if (idx < 0) {
    flag_1 = val_1 != 0;
    val_1 = -val_1;
    val_3 = (~val_3 + 1) - (uint16_t)(uintptr_t)flag_1;
  }
  return CONCAT22(val_3,val_1);
}

/** @brief crt_upper_math32_eb7f9 @ e000:b7f9 (phys 0xEB7F9, 0xEB7F9..0xEB81F, 39 B) */
void crt_upper_math32_eb7f9(void)
{
  tbc_call((const void *)crt_upper_fmt_str_eb01e);
  tbc_call((const void *)crt_upper_math32_eb774);
  return;
}

/** @brief crt_upper_hw_io_eb820 @ e000:b820 (phys 0xEB820, 0xEB820..0xEB8AE, 143 B) */
void crt_upper_hw_io_eb820(uint8_t arg0)
{
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)arg0;
    (void)seg_ds;
    (void)slot;
  if (*(int *)(uintptr_t)(0x1a26) != 0) {
    tbc_call((const void *)diag_mask_irq_upper, 0x20);
    if (((*(uint16_t *)(uintptr_t)(0x15dc) & 1) == 0) && ((*(uint16_t *)(uintptr_t)(0x15dc) >> 1 & 1) != 0)) {
      *(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1bcc) = arg0;
      *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 1;
      tbc_call((const void *)ex_menu_plot_ead41, 0x20);
    }
    else {
      slot = *(int *)(uintptr_t)(0x15e4) + 1;
      if (0x3ff < slot) {
        slot = 0;
      }
      while (slot == *(uint16_t *)(uintptr_t)(0x15e2)) {
        tbc_call((const void *)ex_menu_plot_ead41, 0x20);
        tbc_call((const void *)diag_mask_irq_upper, 0x20);
      }
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x15e4) + 0x1626) = arg0;
      *(uint16_t *)(uintptr_t)(0x15e4) = slot;
      tbc_call((const void *)ex_menu_plot_ead41, 0x20);
    }
  }
  return;
}

/** @brief crt_upper_hw_io_eb8af @ e000:b8af (phys 0xEB8AF, 0xEB8AF..0xEB90C, 94 B) */
uint8_t crt_upper_hw_io_eb8af(void)
{
    int idx = 0;
    uint8_t val = 0;
    uint16_t seg_ds = 0;
    (void)idx;
    (void)val;
    (void)seg_ds;
  if (*(int *)(uintptr_t)(0x1a26) == 0) {
    val = 0x30;
  }
  else {
    tbc_call((const void *)diag_mask_irq_upper, 0x20);
    while (*(int *)(uintptr_t)(0x15de) == *(int *)(uintptr_t)(0x15e0)) {
      tbc_call((const void *)ex_menu_plot_ead41, 0x20);
      tbc_call((const void *)diag_mask_irq_upper, 0x20);
    }
    idx = *(int *)(uintptr_t)(0x15de);
    *(int *)(uintptr_t)(0x15de) = *(int *)(uintptr_t)(0x15de) + 1;
    val = *(uint8_t *)(uintptr_t)(idx + 0x15e6);
    if (0x3f < *(int *)(uintptr_t)(0x15de)) {
      *(uint16_t *)(uintptr_t)(0x15de) = 0;
    }
    tbc_call((const void *)ex_menu_plot_ead41, 0x20);
  }
  return val;
}

/** @brief crt_upper_hw_io_eb90d @ e000:b90d (phys 0xEB90D, 0xEB90D..0xEB9F0, 228 B) */
void crt_upper_hw_io_eb90d(void)
{
    int idx = 0;
    uint16_t val = 0;
    uint16_t seg_ds = 0;
    uint16_t slot = 0;
    (void)idx;
    (void)val;
    (void)seg_ds;
    (void)slot;
  *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 6) = 0x55;
  *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 8) = 0xaa;
  if ((*(char *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 6) == 'U') &&
     (*(char *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 8) == '\n')) {
    *(uint16_t *)(uintptr_t)(0x1a26) = 1;
    *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 6) = 0x80;
    *(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1bcc) = 0xc;
    *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 2) = 0;
    *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 6) = 3;
    *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 8) = 0xb;
    *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 2) = 3;
    for (slot = 0; slot < 5; slot = slot + 1) {
    }
    *(uint16_t *)(uintptr_t)(0x15e0) = 0;
    *(uint16_t *)(uintptr_t)(0x15de) = 0;
    *(uint16_t *)(uintptr_t)(0x15e4) = 0;
    *(uint16_t *)(uintptr_t)(0x15e2) = 0;
    *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) & 0xfffe;
    *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 2;
    val = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    idx = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(idx + 0x34) = 0x9a;
    *(uint16_t *)(uintptr_t)(idx + 0x36) = 0xf06b;
    tbc_call((const void *)ex_menu_plot_ead41, 0x20);
  }
  else {
    *(uint16_t *)(uintptr_t)(0x1a26) = 0;
  }
  return;
}

/** @brief crt_upper_hw_io_eb9f1 @ e000:b9f1 (phys 0xEB9F1, 0xEB9F1..0xEBAC1, 209 B) */
void crt_upper_hw_io_eb9f1(void)
{
    int idx = 0;
    uint8_t * word_ptr = 0;
    uint8_t flag = 0;
    uint16_t seg_ds = 0;
    uint16_t slot_1 = 0;
    uint8_t slot = 0;
    (void)idx;
    (void)word_ptr;
    (void)flag;
    (void)seg_ds;
    (void)slot_1;
    (void)slot;
  slot = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 4);
  if ((slot & 4) == 4) {
    flag = *(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1bcc) & 0x7f;
    if (flag == 0x13) {
      *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) & 0xfffd;
    }
    else if (flag == 0x11) {
      *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 2;
      slot = 2;
    }
    else {
      slot_1 = *(int *)(uintptr_t)(0x15e0) + 1;
      if (0x3f < slot_1) {
        slot_1 = 0;
      }
      if (slot_1 != *(int *)(uintptr_t)(0x15de)) {
        *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x15e0) + 0x15e6) = flag;
        *(int *)(uintptr_t)(0x15e0) = slot_1;
      }
    }
  }
  if ((((slot & 2) == 2) &&
      (*(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) & 0xfffe, *(int *)(uintptr_t)(0x15e4) != *(int *)(uintptr_t)(0x15e2))) &&
     ((*(uint16_t *)(uintptr_t)(0x15dc) >> 1 & 1) != 0)) {
    word_ptr = (uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1bcc);
    idx = *(int *)(uintptr_t)(0x15e2);
    *(int *)(uintptr_t)(0x15e2) = *(int *)(uintptr_t)(0x15e2) + 1;
    *word_ptr = *(uint8_t *)(uintptr_t)(idx + 0x1626);
    *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 1;
    if (0x3ff < *(int *)(uintptr_t)(0x15e2)) {
      *(uint16_t *)(uintptr_t)(0x15e2) = 0;
    }
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief crt_copy_init_data_upper @ f000:0644 (phys 0xF0644, 0xF0644..0xF06B0, 109 B) */
void crt_copy_init_data_upper(int *arg0)
{
    int idx = 0;
    int * int_ptr = 0;
    int idx_1 = 0;
    uint16_t val = 0;
    uint8_t * frame_ptr = 0;
    uint8_t * slot = 0;
    (void)arg0;
    (void)idx;
    (void)int_ptr;
    (void)idx_1;
    (void)val;
    (void)frame_ptr;
    (void)slot;
  while (idx = *arg0, idx != 0) {
    val = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
    int_ptr = (int *)(uintptr_t)(arg0);
    frame_ptr = *(uint8_t **)(uintptr_t)(int_ptr + 1);
    slot = (int *)CONCAT22(val,int_ptr + 3);
    idx_1 = idx;
    while (idx_1 != 0) {
      *frame_ptr = (char)*slot;
      frame_ptr = (uint8_t *)CONCAT22(TBC_HI16(frame_ptr),(uint8_t *)(uintptr_t)(frame_ptr) + 1);
      slot = (int *)CONCAT22(TBC_HI16(slot),(int *)(uintptr_t)((int)(uintptr_t)(int *)(uintptr_t)(slot) + 1));
      idx_1 = idx_1 + -1;
    }
    arg0 = (int *)CONCAT22(val,(int *)(uintptr_t)((int)(uintptr_t)int_ptr + (idx + 1U & 0xfffe) + 6));
  }
  return;
}

/** @brief crt_upper_hw_io_f075c @ f075:000c (phys 0xF075C, 0xF075C..0xF0773, 24 B) */
void crt_upper_hw_io_f075c(void)
{
    tbc_fn_t * str_ptr = 0;
    (void)str_ptr;
  str_ptr = (tbc_fn_t *)TBC_SWI(4);
  (*str_ptr)();
  str_ptr = (tbc_fn_t *)TBC_SWI(3);
  (*str_ptr)();
  return;
}

/** @brief crt_timer2_gate_run_upper @ f000:077a (phys 0xF077A, 0xF077A..0xF079C, 35 B) */
void crt_timer2_gate_run_upper(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3)
{
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)arg3;
  *arg0 = arg1;
  do {
    arg3 = arg3 + -1;
  } while (arg3 != 0);
  *arg0 = arg2;
  return;
}

/** @brief crt_pipeline_shift_24bit_upper @ f000:079d (phys 0xF079D, 0xF079D..0xF07EA, 78 B) */
void crt_pipeline_shift_24bit_upper(uint16_t *arg0,int arg1,uint16_t *arg2)
{
    uint16_t val = 0;
    int idx = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)val;
    (void)idx;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  if (arg1 == 0x30) {
    val = ((uint16_t *)(uintptr_t)(arg0))[2];
    idx = 0x10;
    do {
      val = val << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val < 0);
      *arg2 = val;
      idx = idx + -1;
    } while (idx != 0);
  }
  val = ((uint16_t *)(uintptr_t)(arg0))[1];
  if (arg1 == 0x30) {
    idx = 0x10;
  }
  else {
    idx = 8;
    val = val << 8 | val >> 8;
  }
  do {
    val = val << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val < 0);
    *arg2 = val;
    idx = idx + -1;
  } while (idx != 0);
  val = *arg0;
  idx = 0x10;
  do {
    val = val << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)val < 0);
    *arg2 = val;
    idx = idx + -1;
  } while (idx != 0);
  return;
}

/** @brief crt_upper_hw_io_f07eb @ f000:07eb (phys 0xF07EB, 0xF07EB..0xF0843, 89 B) */
void crt_upper_hw_io_f07eb(uint16_t *arg0,int arg1,uint16_t *arg2)
{
    uint16_t reg_ax = 0;
    uint16_t val = 0;
    int idx = 0;
    uint16_t * word_ptr = 0;
    uint16_t val_1 = 0;
    (void)arg0;
    (void)arg1;
    (void)arg2;
    (void)reg_ax;
    (void)val;
    (void)idx;
    (void)word_ptr;
    (void)val_1;
  val_1 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)arg0 >> 0x10);
  word_ptr = (uint16_t *)(uintptr_t)(arg0);
  word_ptr[2] = 0;
  if (arg1 == 0x30) {
    idx = 0x10;
    do {
      reg_ax = reg_ax << 1 | (uint16_t)(uintptr_t)((*arg2 & 1) != 0);
      idx = idx + -1;
    } while (idx != 0);
    word_ptr[2] = reg_ax;
  }
  val = 0;
  if (arg1 == 0x30) {
    idx = 0x10;
  }
  else {
    idx = 8;
  }
  do {
    val = val << 1 | (uint16_t)(uintptr_t)((*arg2 & 1) != 0);
    idx = idx + -1;
  } while (idx != 0);
  word_ptr[1] = val;
  idx = 0x10;
  do {
    val = val << 1 | (uint16_t)(uintptr_t)((*arg2 & 1) != 0);
    idx = idx + -1;
  } while (idx != 0);
  *arg0 = val;
  return;
}

