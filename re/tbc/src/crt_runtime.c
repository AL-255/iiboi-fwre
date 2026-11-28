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

/** @brief tbc_ic86_strlen_lower @ c000:0c00 (phys 0xC0C00, 0xC0C00..0xC0C27, 40 B) */
char * tbc_ic86_strlen_lower(uint16_t param_1,char *param_2)
{
    char * pcVar1 = 0;
    char * pcVar2 = 0;
    char * pcVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)pcVar1;
    (void)pcVar2;
    (void)pcVar3;
  pcVar3 = (char *)(uintptr_t)(param_2);
  do {
    pcVar2 = param_2;
    pcVar1 = (char *)(uintptr_t)(param_2) + 1;
    param_2 = (char *)CONCAT22(TBC_HI16(param_2),pcVar1);
  } while (*pcVar2 != '\0');
  return pcVar1 + (-1 - (int)(uintptr_t)pcVar3);
}

/** @brief tbc_fn_c0c28 @ c000:0c28 (phys 0xC0C28, 0xC0C28..0xC0C49, 34 B) */
void tbc_fn_c0c28(char *param_1,char *param_2)
{
    char cVar1 = 0;
    char * pcVar2 = 0;
    char * pcVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)cVar1;
    (void)pcVar2;
    (void)pcVar3;
  do {
    pcVar3 = param_2;
    pcVar2 = param_1;
    param_1 = (char *)CONCAT22(TBC_HI16(param_1),(char *)(uintptr_t)(param_1) + 1);
    param_2 = (char *)CONCAT22(TBC_HI16(param_2),(char *)(uintptr_t)(param_2) + 1);
    cVar1 = *pcVar3;
    *pcVar2 = cVar1;
  } while (cVar1 != '\0');
  return;
}

/** @brief tbc_fn_c0c4a @ c000:0c4a (phys 0xC0C4A, 0xC0C4A..0xC0C80, 55 B) */
int tbc_fn_c0c4a(uint8_t *param_1,uint8_t *param_2)
{
    (void)param_1;
    (void)param_2;
  while( true ) {
    if ((*param_1 != *param_2) || (*param_1 == 0)) break;
    param_1 = (uint8_t *)CONCAT22(TBC_HI16(param_1),(uint8_t *)(uintptr_t)(param_1) + 1);
    param_2 = (uint8_t *)CONCAT22(TBC_HI16(param_2),(uint8_t *)(uintptr_t)(param_2) + 1);
  }
  return (uint16_t)*param_1 - (uint16_t)*param_2;
}

/** @brief tbc_fn_c0c82 @ c000:0c82 (phys 0xC0C82, 0xC0C82..0xC0CB2, 49 B) */
void tbc_fn_c0c82(uint16_t param_1,char *param_2,char *param_3)
{
    char cVar1 = 0;
    char * pcVar2 = 0;
    char * pcVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)cVar1;
    (void)pcVar2;
    (void)pcVar3;
  while (*param_2 != '\0') {
    param_2 = (char *)CONCAT22(TBC_HI16(param_2),(char *)(uintptr_t)(param_2) + 1);
  }
  do {
    pcVar3 = param_3;
    pcVar2 = param_2;
    param_2 = (char *)CONCAT22(TBC_HI16(param_2),(char *)(uintptr_t)(param_2) + 1);
    param_3 = (char *)CONCAT22(TBC_HI16(param_3),(char *)(uintptr_t)(param_3) + 1);
    cVar1 = *pcVar3;
    *pcVar2 = cVar1;
  } while (cVar1 != '\0');
  return;
}

/** @brief tbc_ic86_memcpy_lower @ c000:0cb4 (phys 0xC0CB4, 0xC0CB4..0xC0CD2, 31 B) */
void tbc_ic86_memcpy_lower(uint8_t *param_1,uint8_t *param_2,int param_3)
{
    uint8_t * puVar1 = 0;
    uint8_t * puVar2 = 0;
    uint8_t * puVar3 = 0;
    uint8_t * puVar4 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)puVar1;
    (void)puVar2;
    (void)puVar3;
    (void)puVar4;
  puVar3 = (uint8_t *)(uintptr_t)(param_1);
  puVar4 = (uint8_t *)(uintptr_t)(param_2);
  for (; param_3 != 0; param_3 = param_3 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  return;
}

/** @brief tbc_fn_c0cd3 @ c000:0cd3 (phys 0xC0CD3, 0xC0CD3..0xC0CE1, 15 B) */
uint32_t tbc_fn_c0cd3(uint16_t param_1,int param_2)
{
    uint16_t in_AX = 0;
    int in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22(in_DX + param_2 + (uint16_t)(uintptr_t)CARRY2(in_AX,param_1),in_AX + param_1);
}

/** @brief tbc_fn_c0ce2 @ c000:0ce2 (phys 0xC0CE2, 0xC0CE2..0xC0CF0, 15 B) */
uint32_t tbc_fn_c0ce2(uint16_t param_1,uint16_t param_2)
{
    uint16_t in_AX = 0;
    uint16_t in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22(in_DX & param_2,in_AX & param_1);
}

/** @brief tbc_fn_c0cf1 @ c000:0cf1 (phys 0xC0CF1, 0xC0CF1..0xC0D13, 35 B) */
void tbc_fn_c0cf1(void)
{
  return;
}

/** @brief tbc_fn_c0d1b @ c000:0d1b (phys 0xC0D1B, 0xC0D1B..0xC0D64, 74 B) */
int tbc_fn_c0d1b(int param_1,uint16_t param_2)
{
    int iVar1 = 0;
    uint16_t in_DX = 0;
    uint16_t uVar2 = 0;
    bool bVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)in_DX;
    (void)uVar2;
    (void)bVar3;
  uVar2 = in_DX ^ param_2;
  if ((int)(uintptr_t)param_2 < 0) {
    bVar3 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(uint16_t)(uintptr_t)bVar3 - param_2;
  }
  iVar1 = tbc_call((const void *)tbc_fn_c0e3c, param_1,param_2);
  if ((int)(uintptr_t)uVar2 < 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}

/** @brief tbc_fn_c0daa @ c000:0daa (phys 0xC0DAA, 0xC0DAA..0xC0DDA, 49 B) */
uint32_t tbc_fn_c0daa(uint16_t param_1,int param_2)
{
    uint16_t in_AX = 0;
    int in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)in_AX * (uint32_t)(uintptr_t)param_1 >> 0x10) + param_2 * in_AX + param_1 * in_DX,
                  (int)(uintptr_t)((uint32_t)(uintptr_t)in_AX * (uint32_t)(uintptr_t)param_1));
}

/** @brief tbc_fn_c0ddb @ c000:0ddb (phys 0xC0DDB, 0xC0DDB..0xC0DE9, 15 B) */
uint32_t tbc_fn_c0ddb(uint16_t param_1,uint16_t param_2)
{
    uint16_t in_AX = 0;
    uint16_t in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22(in_DX | param_2,in_AX | param_1);
}

/** @brief tbc_fn_c0dea @ c000:0dea (phys 0xC0DEA, 0xC0DEA..0xC0E02, 25 B) */
void tbc_fn_c0dea(int param_1)
{
    (void)param_1;
  if (0 < param_1) {
    do {
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  return;
}

/** @brief tbc_fn_c0e03 @ c000:0e03 (phys 0xC0E03, 0xC0E03..0xC0E1B, 25 B) */
void tbc_fn_c0e03(int param_1)
{
    (void)param_1;
  if (0 < param_1) {
    do {
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  return;
}

/** @brief tbc_fn_c0e1c @ c000:0e1c (phys 0xC0E1C, 0xC0E1C..0xC0E2A, 15 B) */
uint32_t tbc_fn_c0e1c(uint16_t param_1,int param_2)
{
    uint16_t in_AX = 0;
    int in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22((in_DX - param_2) - (uint16_t)(uintptr_t)(in_AX < param_1),in_AX - param_1);
}

/** @brief tbc_fn_c0e2b @ c000:0e2b (phys 0xC0E2B, 0xC0E2B..0xC0E3B, 17 B) */
void tbc_fn_c0e2b(void)
{
  return;
}

/** @brief tbc_fn_c0e3c @ c000:0e3c (phys 0xC0E3C, 0xC0E3C..0xC0E64, 41 B) */
uint32_t tbc_fn_c0e3c(uint16_t param_1,uint16_t param_2)
{
    (void)param_1;
    (void)param_2;
  tbc_call((const void *)tbc_fn_c0e8e);
  return CONCAT22(param_2,param_1);
}

/** @brief tbc_fn_c0e65 @ c000:0e65 (phys 0xC0E65, 0xC0E65..0xC0E8D, 41 B) */
uint32_t tbc_fn_c0e65(uint16_t param_1,uint16_t param_2,uint16_t param_3)
{
    (void)param_1;
    (void)param_2;
    (void)param_3;
  func_0x000c0e94();
  return CONCAT22(param_3,param_2);
}

/** @brief tbc_fn_c0e8e @ c000:0e8e (phys 0xC0E8E, 0xC0E8E..0xC0F0F, 123 B) */
uint32_t tbc_fn_c0e8e(void)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t in_AX = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t in_DX = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    int iVar7 = 0;
    uint16_t uVar8 = 0;
    int unaff_DI = 0;
    uint16_t uVar9 = 0;
    uint16_t unaff_ES = 0;
    bool bVar10 = 0;
    bool bVar11 = 0;
    (void)uVar1;
    (void)uVar2;
    (void)in_AX;
    (void)uVar3;
    (void)uVar4;
    (void)in_DX;
    (void)uVar5;
    (void)uVar6;
    (void)iVar7;
    (void)uVar8;
    (void)unaff_DI;
    (void)uVar9;
    (void)unaff_ES;
    (void)bVar10;
    (void)bVar11;
  uVar4 = *(uint16_t *)(uintptr_t)(unaff_DI + -4);
  if ((uVar4 != *(uint16_t *)(uintptr_t)(unaff_DI + -2)) || (uVar4 != 0)) {
    uVar6 = *(uint16_t *)(uintptr_t)(unaff_DI + -6);
    uVar3 = *(uint16_t *)(uintptr_t)(unaff_DI + -8);
    uVar9 = 0;
    uVar8 = 0;
    iVar7 = 0;
    uVar5 = *(uint16_t *)(uintptr_t)(unaff_DI + -2);
    while( true ) {
      if ((int)(uintptr_t)uVar4 < 0) break;
      iVar7 = iVar7 + 1;
      uVar4 = uVar4 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar5 < 0);
      uVar5 = uVar5 << 1;
    }
    uVar4 = uVar4 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar4 < 0) << 0xf;
    uVar5 = uVar5 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar5 < 0 != 0) << 0xf;
    do {
      bVar10 = uVar6 < uVar5;
      uVar6 = uVar6 - uVar5;
      uVar1 = (uint16_t)(uintptr_t)bVar10;
      bVar10 = uVar4 <= uVar3;
      uVar2 = uVar3 - uVar4;
      uVar3 = uVar2 - uVar1;
      if (!bVar10 || uVar1 > uVar2) {
        bVar11 = CARRY2(uVar6,uVar5);
        uVar6 = uVar6 + uVar5;
        uVar3 = uVar3 + uVar4 + (uint16_t)(uintptr_t)bVar11;
      }
      bVar11 = (int)(uintptr_t)uVar8 < 0;
      uVar8 = uVar8 << 1 | (uint16_t)(uintptr_t)(bVar10 && uVar1 <= uVar2);
      uVar9 = uVar9 << 1 | (uint16_t)(uintptr_t)bVar11;
      uVar1 = uVar4 & 1;
      uVar4 = uVar4 >> 1;
      uVar5 = uVar5 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
      bVar10 = 0 < iVar7;
      iVar7 = iVar7 + -1;
    } while (bVar10);
    *(uint16_t *)(uintptr_t)(unaff_DI + -6) = uVar8;
    *(uint16_t *)(uintptr_t)(unaff_DI + -8) = uVar9;
  }
  return CONCAT22(in_DX,in_AX);
}

/** @brief tbc_fn_c0f10 @ c000:0f10 (phys 0xC0F10, 0xC0F10..0xC0F28, 25 B) */
void tbc_fn_c0f10(int param_1)
{
    (void)param_1;
  if (0 < param_1) {
    do {
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  return;
}

/** @brief tbc_fn_c0f29 @ c000:0f29 (phys 0xC0F29, 0xC0F29..0xC0F3D, 21 B) */
int tbc_fn_c0f29(void)
{
    tbc_fn_t * pcVar1 = 0;
    char cVar2 = 0;
    (void)pcVar1;
    (void)cVar2;
  pcVar1 = (tbc_fn_t *)TBC_SWI(0x1f);
  cVar2 = (*pcVar1)();
  return (int)(uintptr_t)cVar2;
}

/** @brief tbc_fn_c0f3e @ c000:0f3e (phys 0xC0F3E, 0xC0F3E..0xC0F52, 21 B) */
int tbc_fn_c0f3e(void)
{
    tbc_fn_t * pcVar1 = 0;
    char cVar2 = 0;
    (void)pcVar1;
    (void)cVar2;
  pcVar1 = (tbc_fn_t *)TBC_SWI(0x1f);
  cVar2 = (*pcVar1)();
  return (int)(uintptr_t)cVar2;
}

/** @brief tbc_fn_c0f53 @ c000:0f53 (phys 0xC0F53, 0xC0F53..0xC0F67, 21 B) */
int tbc_fn_c0f53(void)
{
    tbc_fn_t * pcVar1 = 0;
    char cVar2 = 0;
    (void)pcVar1;
    (void)cVar2;
  pcVar1 = (tbc_fn_t *)TBC_SWI(0x1f);
  cVar2 = (*pcVar1)();
  return (int)(uintptr_t)cVar2;
}

/** @brief tbc_fn_c5ba9 @ c000:5ba9 (phys 0xC5BA9, 0xC5BA9..0xC5C15, 109 B) */
void tbc_fn_c5ba9(int *param_1)
{
    int iVar1 = 0;
    int * piVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint8_t * puStack_10 = 0;
    uint8_t * uStack_c = 0;
    (void)param_1;
    (void)iVar1;
    (void)piVar2;
    (void)iVar3;
    (void)uVar4;
    (void)puStack_10;
    (void)uStack_c;
  while (iVar1 = *param_1, iVar1 != 0) {
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    piVar2 = (int *)(uintptr_t)(param_1);
    puStack_10 = *(uint8_t **)(uintptr_t)(piVar2 + 1);
    uStack_c = (int *)CONCAT22(uVar4,piVar2 + 3);
    iVar3 = iVar1;
    while (iVar3 != 0) {
      *puStack_10 = (char)*uStack_c;
      puStack_10 = (uint8_t *)CONCAT22(TBC_HI16(puStack_10),(uint8_t *)(uintptr_t)(puStack_10) + 1);
      uStack_c = (int *)CONCAT22(TBC_HI16(uStack_c),(int *)(uintptr_t)((int)(uintptr_t)(int *)(uintptr_t)(uStack_c) + 1));
      iVar3 = iVar3 + -1;
    }
    param_1 = (int *)CONCAT22(uVar4,(int *)(uintptr_t)((int)(uintptr_t)piVar2 + (iVar1 + 1U & 0xfffe) + 6));
  }
  return;
}

/** @brief tbc_fn_eade2 @ e000:ade2 (phys 0xEADE2, 0xEADE2..0xEADF0, 15 B) */
uint32_t tbc_fn_eade2(uint16_t param_1,int param_2)
{
    uint16_t in_AX = 0;
    int in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22(in_DX + param_2 + (uint16_t)(uintptr_t)CARRY2(in_AX,param_1),in_AX + param_1);
}

/** @brief tbc_fn_eadf1 @ e000:adf1 (phys 0xEADF1, 0xEADF1..0xEADFF, 15 B) */
uint32_t tbc_fn_eadf1(uint16_t param_1,uint16_t param_2)
{
    uint16_t in_AX = 0;
    uint16_t in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22(in_DX & param_2,in_AX & param_1);
}

/** @brief tbc_fn_eae00 @ e000:ae00 (phys 0xEAE00, 0xEAE00..0xEAE22, 35 B) */
void tbc_fn_eae00(void)
{
  return;
}

/** @brief tbc_fn_eae23 @ e000:ae23 (phys 0xEAE23, 0xEAE23..0xEAE29, 7 B) */
void tbc_fn_eae23(void)
{
  return;
}

/** @brief tbc_fn_eae2a @ e000:ae2a (phys 0xEAE2A, 0xEAE2A..0xEAE73, 74 B) */
int tbc_fn_eae2a(int param_1,uint16_t param_2)
{
    int iVar1 = 0;
    uint16_t in_DX = 0;
    uint16_t uVar2 = 0;
    bool bVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)iVar1;
    (void)in_DX;
    (void)uVar2;
    (void)bVar3;
  uVar2 = in_DX ^ param_2;
  if ((int)(uintptr_t)param_2 < 0) {
    bVar3 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(uint16_t)(uintptr_t)bVar3 - param_2;
  }
  iVar1 = tbc_call((const void *)tbc_fn_eaf06, param_1,param_2);
  if ((int)(uintptr_t)uVar2 < 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}

/** @brief tbc_fn_eae74 @ e000:ae74 (phys 0xEAE74, 0xEAE74..0xEAEA4, 49 B) */
uint32_t tbc_fn_eae74(uint16_t param_1,int param_2)
{
    uint16_t in_AX = 0;
    int in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22((int)(uintptr_t)((uint32_t)(uintptr_t)in_AX * (uint32_t)(uintptr_t)param_1 >> 0x10) + param_2 * in_AX + param_1 * in_DX,
                  (int)(uintptr_t)((uint32_t)(uintptr_t)in_AX * (uint32_t)(uintptr_t)param_1));
}

/** @brief tbc_fn_eaea5 @ e000:aea5 (phys 0xEAEA5, 0xEAEA5..0xEAEB3, 15 B) */
uint32_t tbc_fn_eaea5(uint16_t param_1,uint16_t param_2)
{
    uint16_t in_AX = 0;
    uint16_t in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22(in_DX | param_2,in_AX | param_1);
}

/** @brief tbc_fn_eaeb4 @ e000:aeb4 (phys 0xEAEB4, 0xEAEB4..0xEAECC, 25 B) */
void tbc_fn_eaeb4(int param_1)
{
    (void)param_1;
  if (0 < param_1) {
    do {
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  return;
}

/** @brief tbc_fn_eaecd @ e000:aecd (phys 0xEAECD, 0xEAECD..0xEAEE5, 25 B) */
void tbc_fn_eaecd(int param_1)
{
    (void)param_1;
  if (0 < param_1) {
    do {
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  return;
}

/** @brief tbc_fn_eaee6 @ e000:aee6 (phys 0xEAEE6, 0xEAEE6..0xEAEF4, 15 B) */
uint32_t tbc_fn_eaee6(uint16_t param_1,int param_2)
{
    uint16_t in_AX = 0;
    int in_DX = 0;
    (void)param_1;
    (void)param_2;
    (void)in_AX;
    (void)in_DX;
  return CONCAT22((in_DX - param_2) - (uint16_t)(uintptr_t)(in_AX < param_1),in_AX - param_1);
}

/** @brief tbc_fn_eaef5 @ e000:aef5 (phys 0xEAEF5, 0xEAEF5..0xEAF05, 17 B) */
void tbc_fn_eaef5(void)
{
  return;
}

/** @brief tbc_fn_eaf06 @ e000:af06 (phys 0xEAF06, 0xEAF06..0xEAF2E, 41 B) */
uint32_t tbc_fn_eaf06(uint16_t param_1,uint16_t param_2)
{
    (void)param_1;
    (void)param_2;
  tbc_call((const void *)tbc_fn_eaf58);
  return CONCAT22(param_2,param_1);
}

/** @brief tbc_fn_eaf2f @ e000:af2f (phys 0xEAF2F, 0xEAF2F..0xEAF57, 41 B) */
uint32_t tbc_fn_eaf2f(uint16_t param_1,uint16_t param_2)
{
    (void)param_1;
    (void)param_2;
  tbc_call((const void *)tbc_fn_eaf5e);
  return CONCAT22(param_2,param_1);
}

/** @brief tbc_fn_eaf58 @ e000:af58 (phys 0xEAF58, 0xEAF58..0xEAF5C, 5 B) */
uint32_t tbc_fn_eaf58(void)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t in_AX = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t in_DX = 0;
    uint16_t uVar5 = 0;
    uint16_t uVar6 = 0;
    int iVar7 = 0;
    uint16_t uVar8 = 0;
    int unaff_DI = 0;
    uint16_t uVar9 = 0;
    uint16_t unaff_ES = 0;
    bool bVar10 = 0;
    bool bVar11 = 0;
    (void)uVar1;
    (void)uVar2;
    (void)in_AX;
    (void)uVar3;
    (void)uVar4;
    (void)in_DX;
    (void)uVar5;
    (void)uVar6;
    (void)iVar7;
    (void)uVar8;
    (void)unaff_DI;
    (void)uVar9;
    (void)unaff_ES;
    (void)bVar10;
    (void)bVar11;
  uVar4 = *(uint16_t *)(uintptr_t)(unaff_DI + -4);
  if ((uVar4 != *(uint16_t *)(uintptr_t)(unaff_DI + -2)) || (uVar4 != 0)) {
    uVar6 = *(uint16_t *)(uintptr_t)(unaff_DI + -6);
    uVar3 = *(uint16_t *)(uintptr_t)(unaff_DI + -8);
    uVar9 = 0;
    uVar8 = 0;
    iVar7 = 0;
    uVar5 = *(uint16_t *)(uintptr_t)(unaff_DI + -2);
    while( true ) {
      if ((int)(uintptr_t)uVar4 < 0) break;
      iVar7 = iVar7 + 1;
      uVar4 = uVar4 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar5 < 0);
      uVar5 = uVar5 << 1;
    }
    uVar4 = uVar4 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar4 < 0) << 0xf;
    uVar5 = uVar5 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar5 < 0 != 0) << 0xf;
    do {
      bVar10 = uVar6 < uVar5;
      uVar6 = uVar6 - uVar5;
      uVar1 = (uint16_t)(uintptr_t)bVar10;
      bVar10 = uVar4 <= uVar3;
      uVar2 = uVar3 - uVar4;
      uVar3 = uVar2 - uVar1;
      if (!bVar10 || uVar1 > uVar2) {
        bVar11 = CARRY2(uVar6,uVar5);
        uVar6 = uVar6 + uVar5;
        uVar3 = uVar3 + uVar4 + (uint16_t)(uintptr_t)bVar11;
      }
      bVar11 = (int)(uintptr_t)uVar8 < 0;
      uVar8 = uVar8 << 1 | (uint16_t)(uintptr_t)(bVar10 && uVar1 <= uVar2);
      uVar9 = uVar9 << 1 | (uint16_t)(uintptr_t)bVar11;
      uVar1 = uVar4 & 1;
      uVar4 = uVar4 >> 1;
      uVar5 = uVar5 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
      bVar10 = 0 < iVar7;
      iVar7 = iVar7 + -1;
    } while (bVar10);
    *(uint16_t *)(uintptr_t)(unaff_DI + -6) = uVar8;
    *(uint16_t *)(uintptr_t)(unaff_DI + -8) = uVar9;
  }
  return CONCAT22(in_DX,in_AX);
}

/** @brief tbc_fn_eaf5e @ e000:af5e (phys 0xEAF5E, 0xEAF5E..0xEAFD9, 122 B) */
uint32_t tbc_fn_eaf5e(void)
{
    uint16_t uVar1 = 0;
    uint16_t in_AX = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t in_DX = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    int unaff_DI = 0;
    uint16_t unaff_ES = 0;
    bool bVar7 = 0;
    bool bVar8 = 0;
    (void)uVar1;
    (void)in_AX;
    (void)uVar2;
    (void)uVar3;
    (void)in_DX;
    (void)uVar4;
    (void)uVar5;
    (void)iVar6;
    (void)unaff_DI;
    (void)unaff_ES;
    (void)bVar7;
    (void)bVar8;
  uVar3 = *(uint16_t *)(uintptr_t)(unaff_DI + -4);
  if ((uVar3 != *(uint16_t *)(uintptr_t)(unaff_DI + -2)) || (uVar3 != 0)) {
    uVar5 = *(uint16_t *)(uintptr_t)(unaff_DI + -6);
    uVar2 = *(uint16_t *)(uintptr_t)(unaff_DI + -8);
    iVar6 = 0;
    uVar4 = *(uint16_t *)(uintptr_t)(unaff_DI + -2);
    while( true ) {
      if ((int)(uintptr_t)uVar3 < 0) break;
      iVar6 = iVar6 + 1;
      uVar3 = uVar3 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar4 < 0);
      uVar4 = uVar4 << 1;
    }
    uVar3 = uVar3 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar3 < 0) << 0xf;
    uVar4 = uVar4 & 0x7fff | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar4 < 0 != 0) << 0xf;
    do {
      bVar7 = uVar5 < uVar4;
      uVar5 = uVar5 - uVar4;
      bVar8 = uVar2 < uVar3;
      uVar1 = uVar2 - uVar3;
      uVar2 = uVar1 - bVar7;
      if (bVar8 || uVar1 < bVar7) {
        bVar7 = CARRY2(uVar5,uVar4);
        uVar5 = uVar5 + uVar4;
        uVar2 = uVar2 + uVar3 + (uint16_t)(uintptr_t)bVar7;
      }
      uVar1 = uVar3 & 1;
      uVar3 = uVar3 >> 1;
      uVar4 = uVar4 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
      bVar7 = 0 < iVar6;
      iVar6 = iVar6 + -1;
    } while (bVar7);
    *(uint16_t *)(uintptr_t)(unaff_DI + -6) = uVar5;
    *(uint16_t *)(uintptr_t)(unaff_DI + -8) = uVar2;
  }
  return CONCAT22(in_DX,in_AX);
}

/** @brief tbc_fn_eafda @ e000:afda (phys 0xEAFDA, 0xEAFDA..0xEAFF2, 25 B) */
void tbc_fn_eafda(int param_1)
{
    (void)param_1;
  if (0 < param_1) {
    do {
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  return;
}

/** @brief tbc_fn_eaff3 @ e000:aff3 (phys 0xEAFF3, 0xEAFF3..0xEB01D, 43 B) */
void tbc_fn_eaff3(uint16_t param_1,uint16_t param_2)
{
    (void)param_1;
    (void)param_2;
  tbc_call((const void *)tbc_fn_eb01e, param_1,param_2);
  return;
}

/** @brief tbc_fn_eb01e @ e000:b01e (phys 0xEB01E, 0xEB01E..0xEB071, 84 B) */
void tbc_fn_eb01e(void)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint8_t bVar5 = 0;
    int iVar4 = 0;
    uint8_t bVar6 = 0;
    uint16_t uVar7 = 0;
    uint8_t * unaff_SI = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_DS = 0;
    bool bVar8 = 0;
    bool bVar9 = 0;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
    (void)bVar5;
    (void)iVar4;
    (void)bVar6;
    (void)uVar7;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_DS;
    (void)bVar8;
    (void)bVar9;
  bVar5 = *unaff_SI << 1;
  uVar3 = *(int *)(uintptr_t)(unaff_SI + 1) << 1;
  uVar7 = uVar3 | (int)(uintptr_t)((uint16_t)*unaff_SI << 8) < 0;
  iVar2 = (uint8_t)(unaff_SI[3] << 1 | *(int *)(uintptr_t)(unaff_SI + 1) < 0) - 0x7f;
  iVar4 = (uint16_t)(uintptr_t)bVar5 << 8;
  if (iVar2 == -0x7f) {
    iVar2 = -0x3ff;
  }
  else if (iVar2 == 0x80) {
    iVar2 = 0x400;
    iVar4 = CONCAT11(bVar5,(char)(uVar3 >> 8));
  }
  uVar3 = iVar2 + 0x3ff;
  iVar2 = 4;
  do {
    bVar8 = iVar4 < 0;
    bVar5 = (uint8_t)iVar4;
    bVar6 = (char)((uint16_t)(uintptr_t)iVar4 >> 8) << 1;
    iVar4 = CONCAT11(bVar6,bVar5);
    bVar9 = (int)(uintptr_t)uVar7 < 0;
    uVar7 = uVar7 << 1 | (uint16_t)(uintptr_t)bVar8;
    uVar1 = uVar3 << 1;
    uVar3 = uVar1 | bVar9;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  unaff_DI[3] = uVar1 & 0x7fff | (uint16_t)(uintptr_t)bVar9 | (uint16_t)(uintptr_t)((char)unaff_SI[3] < '\0') << 0xf;
  unaff_DI[2] = uVar7;
  *(uint8_t *)(uintptr_t)((int)(uintptr_t)unaff_DI + 3) = bVar6 | bVar5;
  *(uint8_t *)(uintptr_t)(unaff_DI + 1) = bVar5;
  *unaff_DI = CONCAT11(bVar5,bVar5);
  return;
}

/** @brief tbc_fn_eb072 @ e000:b072 (phys 0xEB072, 0xEB072..0xEB097, 38 B) */
void tbc_fn_eb072(void)
{
  tbc_call((const void *)tbc_fn_eb098);
  return;
}

/** @brief tbc_fn_eb098 @ e000:b098 (phys 0xEB098, 0xEB098..0xEB0E7, 80 B) */
void tbc_fn_eb098(void)
{
    uint16_t in_AX = 0;
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t in_DX = 0;
    uint16_t uVar3 = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_DS = 0;
    bool bVar4 = 0;
    bool bVar5 = 0;
    (void)in_AX;
    (void)uVar1;
    (void)iVar2;
    (void)in_DX;
    (void)uVar3;
    (void)unaff_DI;
    (void)unaff_DS;
    (void)bVar4;
    (void)bVar5;
  uVar3 = in_AX | in_DX;
  if (uVar3 != 0) {
    uVar3 = 0x41f;
    bVar5 = in_DX == 0;
    uVar1 = in_AX;
    if ((int)(uintptr_t)in_DX < 0) {
      uVar3 = 0xc1f;
      uVar1 = -in_AX;
      in_DX = (~in_DX + 1) - (uint16_t)(uintptr_t)(in_AX != 0);
      bVar5 = in_DX == 0;
    }
    in_AX = uVar1;
    if (bVar5) {
      in_AX = 0;
      uVar3 = uVar3 - 0x10;
      in_DX = uVar1;
    }
    if ((char)(in_DX >> 8) == '\0') {
      in_DX = CONCAT11((char)in_DX,(char)(in_AX >> 8));
      in_AX = in_AX << 8;
      uVar3 = uVar3 - 8;
    }
    do {
      uVar3 = uVar3 - 1;
      bVar5 = (int)(uintptr_t)in_AX < 0;
      in_AX = in_AX << 1;
      bVar4 = -1 < (int)(uintptr_t)in_DX;
      in_DX = in_DX << 1 | (uint16_t)(uintptr_t)bVar5;
    } while (bVar4);
    iVar2 = 4;
    do {
      bVar5 = (int)(uintptr_t)in_AX < 0;
      in_AX = in_AX << 1;
      bVar4 = (int)(uintptr_t)in_DX < 0;
      in_DX = in_DX << 1 | (uint16_t)(uintptr_t)bVar5;
      uVar3 = uVar3 << 1 | (uint16_t)(uintptr_t)bVar4;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  unaff_DI[3] = uVar3;
  unaff_DI[2] = in_DX;
  unaff_DI[1] = in_AX;
  *unaff_DI = 0;
  return;
}

/** @brief tbc_fn_eb0e8 @ e000:b0e8 (phys 0xEB0E8, 0xEB0E8..0xEB105, 30 B) */
void tbc_fn_eb0e8(void)
{
  tbc_call((const void *)tbc_fn_eb106);
  return;
}

/** @brief tbc_fn_eb106 @ e000:b106 (phys 0xEB106, 0xEB106..0xEB1B2, 173 B) */
void tbc_fn_eb106(void)
{
    uint8_t bVar1 = 0;
    int iVar2 = 0;
    int in_BX = 0;
    int unaff_SI = 0;
    int unaff_DI = 0;
    uint16_t unaff_DS = 0;
    (void)bVar1;
    (void)iVar2;
    (void)in_BX;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_DS;
  iVar2 = tbc_call((const void *)tbc_fn_eb3a6);
  if (iVar2 == 0x400) {
    bVar1 = *(uint8_t *)(uintptr_t)(unaff_SI + 6);
  }
  else {
    if (in_BX != 0x400) {
      if ((in_BX != -0x3ff) && (iVar2 != -0x3ff)) {
        tbc_call((const void *)tbc_fn_eb1d8);
        tbc_call((const void *)tbc_fn_eb1b3);
        tbc_call((const void *)tbc_fn_eb1b3);
        tbc_call((const void *)tbc_fn_eb1b3);
        tbc_call((const void *)tbc_fn_eb1b3);
        tbc_call((const void *)tbc_fn_eb3c6);
        return;
      }
      tbc_call((const void *)tbc_fn_eb456);
      return;
    }
    bVar1 = *(uint8_t *)(uintptr_t)(unaff_DI + 6);
    in_BX = iVar2;
  }
  if (((bVar1 & 0xf) == 0) && (in_BX != -0x3ff)) {
    tbc_call((const void *)tbc_fn_eb42c);
    return;
  }
  tbc_call((const void *)tbc_fn_eb44d);
  return;
}

/** @brief tbc_fn_eb1b3 @ e000:b1b3 (phys 0xEB1B3, 0xEB1B3..0xEB1D7, 37 B) */
void tbc_fn_eb1b3(void)
{
    uint16_t * puVar1 = 0;
    int * piVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    long lVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t in_CX = 0;
    uint16_t uVar7 = 0;
    int unaff_BP = 0;
    int iVar8 = 0;
    int unaff_DI = 0;
    uint16_t unaff_SS = 0;
    (void)puVar1;
    (void)piVar2;
    (void)uVar3;
    (void)uVar4;
    (void)lVar5;
    (void)uVar6;
    (void)in_CX;
    (void)uVar7;
    (void)unaff_BP;
    (void)iVar8;
    (void)unaff_DI;
    (void)unaff_SS;
  iVar8 = 0x10;
  do {
    lVar5 = (uint32_t)*(uint16_t *)(uintptr_t)(unaff_BP + unaff_DI) * (uint32_t)(uintptr_t)in_CX;
    uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)lVar5 >> 0x10);
    uVar6 = (uint16_t)(uintptr_t)lVar5;
    puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + iVar8);
    uVar3 = *puVar1;
    *puVar1 = *puVar1 + uVar6;
    puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + iVar8 + 2);
    uVar6 = (uint16_t)(uintptr_t)CARRY2(uVar3,uVar6);
    uVar3 = *puVar1;
    uVar4 = *puVar1 + uVar7;
    *puVar1 = uVar4 + uVar6;
    if (CARRY2(uVar3,uVar7) || CARRY2(uVar4,uVar6)) {
      piVar2 = (int *)(uintptr_t)(unaff_BP + iVar8 + 4);
      *piVar2 = *piVar2 + 1;
      if (*piVar2 == 0) {
        piVar2 = (int *)(uintptr_t)(unaff_BP + iVar8 + 6);
        *piVar2 = *piVar2 + 1;
        if (*piVar2 == 0) {
          piVar2 = (int *)(uintptr_t)(unaff_BP + iVar8 + 8);
          *piVar2 = *piVar2 + 1;
        }
      }
    }
    iVar8 = iVar8 + 2;
    unaff_DI = unaff_DI + 2;
  } while (unaff_DI != 0xc);
  return;
}

/** @brief tbc_fn_eb1d8 @ e000:b1d8 (phys 0xEB1D8, 0xEB1D8..0xEB208, 48 B) */
void tbc_fn_eb1d8(void)
{
    uint16_t uVar1 = 0;
    char cVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint8_t * in_BX = 0;
    uint16_t uVar5 = 0;
    uint16_t * unaff_BP = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar6 = 0;
    bool bVar7 = 0;
    (void)uVar1;
    (void)cVar2;
    (void)iVar3;
    (void)uVar4;
    (void)in_BX;
    (void)uVar5;
    (void)unaff_BP;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar6;
    (void)bVar7;
  uVar4 = *(uint16_t *)(uintptr_t)(in_BX + 1);
  uVar5 = *(uint16_t *)(uintptr_t)(in_BX + 3);
  iVar3 = CONCAT11(*in_BX,3);
  uVar1 = *(uint16_t *)(uintptr_t)(in_BX + 5) | 0x1000;
  do {
    bVar6 = (int)(uintptr_t)uVar4 < 0;
    uVar4 = uVar4 << 1 | (uint16_t)(uintptr_t)(iVar3 < 0);
    bVar7 = (int)(uintptr_t)uVar5 < 0;
    uVar5 = uVar5 << 1 | (uint16_t)(uintptr_t)bVar6;
    uVar1 = uVar1 << 1 | (uint16_t)(uintptr_t)bVar7;
    cVar2 = (char)iVar3 + -1;
    iVar3 = CONCAT11((char)((uint16_t)(uintptr_t)iVar3 >> 8) << 1,cVar2);
  } while (cVar2 != '\0');
  unaff_BP[5] = uVar1;
  unaff_BP[4] = uVar5;
  unaff_BP[3] = uVar4;
  unaff_BP[2] = iVar3;
  unaff_BP[1] = 0;
  *unaff_BP = 0;
  return;
}

/** @brief tbc_fn_eb209 @ e000:b209 (phys 0xEB209, 0xEB209..0xEB226, 30 B) */
void tbc_fn_eb209(void)
{
  tbc_call((const void *)tbc_fn_eb227);
  return;
}

/** @brief tbc_fn_eb227 @ e000:b227 (phys 0xEB227, 0xEB227..0xEB3A5, 382 B) */
uint16_t tbc_fn_eb227(void)
{
    uint16_t uVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t in_CX = 0;
    char cVar5 = 0;
    uint16_t uVar4 = 0;
    uint16_t uVar6 = 0;
    int iVar7 = 0;
    uint16_t in_BX = 0;
    uint16_t uVar8 = 0;
    uint16_t * unaff_SI = 0;
    uint16_t * puVar9 = 0;
    uint16_t uVar10 = 0;
    uint16_t uVar11 = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_DS = 0;
    bool bVar12 = 0;
    bool bVar13 = 0;
    uint8_t uStack_a = 0;
    uint8_t uStack_9 = 0;
    uint8_t uStack_8 = 0;
    uint8_t uStack_7 = 0;
    uint8_t uStack_6 = 0;
    (void)uVar1;
    (void)uVar2;
    (void)uVar3;
    (void)in_CX;
    (void)cVar5;
    (void)uVar4;
    (void)uVar6;
    (void)iVar7;
    (void)in_BX;
    (void)uVar8;
    (void)unaff_SI;
    (void)puVar9;
    (void)uVar10;
    (void)uVar11;
    (void)unaff_DI;
    (void)unaff_DS;
    (void)bVar12;
    (void)bVar13;
    (void)uStack_a;
    (void)uStack_9;
    (void)uStack_8;
    (void)uStack_7;
    (void)uStack_6;
  uVar2 = tbc_call((const void *)tbc_fn_eb3a6);
  cVar5 = (char)((uint16_t)(uintptr_t)in_CX >> 8);
  if (uVar2 == 0x400) {
    if (((unaff_SI[3] & 0xf) == 0) &&
       ((in_BX != 0x400 || (((unaff_DI[3] & 0xf) == 0 && (cVar5 == (char)in_CX)))))) {
LAB_e000_b254:
      uVar2 = tbc_call((const void *)tbc_fn_eb42c);
      return uVar2;
    }
  }
  else {
    if (in_BX != 0x400) {
      if (uVar2 != 0xfc01) {
        if (in_BX != 0xfc01) {
          uVar10 = uVar2;
          puVar9 = unaff_SI;
          if ((int)(uintptr_t)uVar2 < (int)(uintptr_t)in_BX) {
            in_CX = CONCAT11((char)in_CX,cVar5);
            uVar10 = in_BX;
            in_BX = uVar2;
            puVar9 = unaff_DI;
            unaff_DI = unaff_SI;
          }
          uStack_7 = (uint8_t)puVar9[2];
          uStack_6 = (uint8_t)(puVar9[2] >> 8);
          uStack_9 = (uint8_t)puVar9[1];
          uStack_8 = (uint8_t)(puVar9[1] >> 8);
          uVar2 = *puVar9;
          uStack_a = (uint8_t)(uVar2 >> 8);
          if (uVar10 - in_BX < 0x36) {
            uVar3 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)unaff_DI + 5) & 0xfff | 0x1000;
            uVar8 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)unaff_DI + 3);
            uVar4 = *(uint16_t *)(uintptr_t)((int)(uintptr_t)unaff_DI + 1);
            uVar6 = (uint16_t)(uintptr_t)(uint8_t)*unaff_DI << 8;
            uVar10 = uVar10 - in_BX;
            while (7 < uVar10) {
              uVar6 = CONCAT11((char)uVar4,(char)(uVar6 >> 8));
              uVar4 = CONCAT11((char)uVar8,(char)(uVar4 >> 8));
              uVar8 = CONCAT11((char)uVar3,(char)(uVar8 >> 8));
              uVar3 = uVar3 >> 8;
              uVar10 = uVar10 - 8;
            }
            for (; uVar10 != 0; uVar10 = uVar10 - 1) {
              uVar1 = uVar3 & 1;
              uVar3 = uVar3 >> 1;
              uVar11 = uVar8 & 1;
              uVar8 = uVar8 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
              uVar1 = uVar4 & 1;
              uVar4 = uVar4 >> 1 | (uint16_t)(uintptr_t)(uVar11 != 0) << 0xf;
              uVar6 = uVar6 >> 1 | (uint16_t)(uintptr_t)(uVar1 != 0) << 0xf;
            }
            if ((char)in_CX != (char)((uint16_t)(uintptr_t)in_CX >> 8)) {
              uVar11 = 0x36;
              iVar7 = uVar6 + (uVar2 & 0xff) * -0x100;
              uVar2 = (uint16_t)(uintptr_t)(uVar6 < uVar2 << 8);
              uVar10 = uVar4 - CONCAT11(uStack_9,uStack_a);
              uVar6 = uVar10 - uVar2;
              uVar2 = (uint16_t)(uintptr_t)(uVar4 < CONCAT11(uStack_9,uStack_a) || uVar10 < uVar2);
              uVar10 = uVar8 - CONCAT11(uStack_7,uStack_8);
              uVar4 = uVar10 - uVar2;
              uVar2 = (uint16_t)(uintptr_t)(uVar8 < CONCAT11(uStack_7,uStack_8) || uVar10 < uVar2);
              uVar10 = uVar3 - (CONCAT11((uint8_t)puVar9[3],uStack_6) & 0xfff | 0x1000);
              uVar8 = uVar10 - uVar2;
              if (uVar3 < (CONCAT11((uint8_t)puVar9[3],uStack_6) & 0xfff | 0x1000) || uVar10 < uVar2) {
                uVar3 = ~uVar4;
                uVar10 = ~uVar6;
                bVar12 = iVar7 != 0;
                iVar7 = -iVar7;
                uVar2 = uVar10 + 1;
                uVar6 = uVar2 - bVar12;
                uVar2 = (uint16_t)(uintptr_t)(uVar10 != 0xffff || uVar2 < bVar12);
                uVar10 = uVar3 + 1;
                uVar4 = uVar10 - uVar2;
                uVar8 = (~uVar8 + 1) - (uint16_t)(uintptr_t)(uVar3 != 0xffff || uVar10 < uVar2);
              }
              while ((uVar8 & 0x1fe0) == 0) {
                uVar8 = CONCAT11((char)uVar8,(char)(uVar4 >> 8));
                uVar4 = CONCAT11((char)uVar4,(char)(uVar6 >> 8));
                uVar6 = CONCAT11((char)uVar6,(char)((uint16_t)(uintptr_t)iVar7 >> 8));
                iVar7 = iVar7 << 8;
                bVar12 = uVar11 < 8;
                uVar11 = uVar11 - 8;
                if (bVar12) {
                  uVar2 = tbc_call((const void *)tbc_fn_eb456);
                  return uVar2;
                }
              }
              for (; (uVar8 & 0x1000) == 0; uVar8 = uVar8 << 1 | (uint16_t)(uintptr_t)bVar12) {
                bVar12 = iVar7 < 0;
                iVar7 = iVar7 << 1;
                bVar13 = (int)(uintptr_t)uVar6 < 0;
                uVar6 = uVar6 << 1 | (uint16_t)(uintptr_t)bVar12;
                bVar12 = (int)(uintptr_t)uVar4 < 0;
                uVar4 = uVar4 << 1 | (uint16_t)(uintptr_t)bVar13;
              }
            }
          }
          uVar2 = tbc_call((const void *)tbc_fn_eb3c6);
          return uVar2;
        }
        uVar2 = unaff_SI[3];
        uVar10 = unaff_SI[2];
        uVar8 = unaff_SI[1];
        uVar4 = *unaff_SI;
        unaff_DI[3] = uVar2;
        unaff_DI[2] = uVar10;
        unaff_DI[1] = uVar8;
        *unaff_DI = uVar4;
      }
      return uVar2 & 0xff00;
    }
    if ((unaff_DI[3] & 0xf) == 0) goto LAB_e000_b254;
  }
  uVar2 = tbc_call((const void *)tbc_fn_eb44d);
  return uVar2;
}

/** @brief tbc_fn_eb3a6 @ e000:b3a6 (phys 0xEB3A6, 0xEB3A6..0xEB3C5, 32 B) */
uint32_t tbc_fn_eb3a6(void)
{
    int unaff_SI = 0;
    uint16_t unaff_DS = 0;
    (void)unaff_SI;
    (void)unaff_DS;
  return CONCAT22((int)*(uint16_t *)(uintptr_t)(unaff_SI + 6) >> 0xf,(*(uint16_t *)(uintptr_t)(unaff_SI + 6) >> 4 & 0x7ff) - 0x3ff
                 );
}

/** @brief tbc_fn_eb3c6 @ e000:b3c6 (phys 0xEB3C6, 0xEB3C6..0xEB42A, 99 B) */
uint16_t tbc_fn_eb3c6(void)
{
    uint16_t * puVar1 = 0;
    int * piVar2 = 0;
    uint8_t * pbVar3 = 0;
    uint8_t bVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    int unaff_BP = 0;
    uint16_t * unaff_SI = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)puVar1;
    (void)piVar2;
    (void)pbVar3;
    (void)bVar4;
    (void)iVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uVar8;
    (void)unaff_BP;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_SS;
    (void)unaff_DS;
  puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + 0x12);
  uVar8 = *puVar1;
  *puVar1 = *puVar1 + 0x80;
  if (0xff7f < uVar8) {
    piVar2 = (int *)(uintptr_t)(unaff_BP + 0x14);
    *piVar2 = *piVar2 + 1;
    if (*piVar2 == 0) {
      piVar2 = (int *)(uintptr_t)(unaff_BP + 0x16);
      *piVar2 = *piVar2 + 1;
      if ((*piVar2 == 0) &&
         (*(int *)(uintptr_t)(unaff_BP + 0x18) = *(int *)(uintptr_t)(unaff_BP + 0x18) + 1,
         (*(uint8_t *)(uintptr_t)(unaff_BP + 0x19) & 0x20) != 0)) {
        *(int *)(uintptr_t)(unaff_BP + 0x1a) = *(int *)(uintptr_t)(unaff_BP + 0x1a) + 1;
        *(uint8_t *)(uintptr_t)(unaff_BP + 0x19) = 0x10;
      }
    }
  }
  iVar5 = *(int *)(uintptr_t)(unaff_BP + 0x1a);
  if (iVar5 < -0x3fe) {
    uVar8 = tbc_call((const void *)tbc_fn_eb45c);
    return uVar8;
  }
  if (0x3ff < iVar5) {
    uVar8 = tbc_call((const void *)tbc_fn_eb42c);
    return uVar8;
  }
  if (*(char *)(uintptr_t)(unaff_BP + 0xf) != '\0') {
    unaff_DI = unaff_SI;
  }
  uVar8 = (iVar5 + 0x3ff) * 0x20;
  pbVar3 = (uint8_t *)(uintptr_t)(unaff_BP + 0x1c);
  bVar4 = *pbVar3;
  *pbVar3 = *pbVar3 >> 1 | (bVar4 & 1) << 7;
  unaff_DI[3] = CONCAT11((uint8_t)(uVar8 >> 9) | (uint8_t)(((uint16_t)(uintptr_t)(bVar4 & 1) << 0xf) >> 8),
                         (uint8_t)(uVar8 >> 1) ^ *(uint8_t *)(uintptr_t)(unaff_BP + 0x19)) ^ 0x10;
  uVar8 = *(uint16_t *)(uintptr_t)(unaff_BP + 0x17);
  uVar6 = *(uint16_t *)(uintptr_t)(unaff_BP + 0x15);
  uVar7 = *(uint16_t *)(uintptr_t)(unaff_BP + 0x13);
  unaff_DI[2] = uVar8;
  unaff_DI[1] = uVar6;
  *unaff_DI = uVar7;
  return uVar8 & 0xff00;
}

/** @brief tbc_fn_eb42c @ e000:b42c (phys 0xEB42C, 0xEB42C..0xEB44C, 33 B) */
uint8_t tbc_fn_eb42c(void)
{
    int unaff_BP = 0;
    uint16_t * unaff_SI = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)unaff_BP;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_SS;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(unaff_BP + 0xf) != '\0') {
    unaff_DI = unaff_SI;
  }
  unaff_DI[3] = CONCAT11(*(uint8_t *)(uintptr_t)(unaff_BP + 0x1c) | 0x7f,0xf0);
  unaff_DI[2] = 0;
  unaff_DI[1] = 0;
  *unaff_DI = 0;
  return 2;
}

/** @brief tbc_fn_eb44d @ e000:b44d (phys 0xEB44D, 0xEB44D..0xEB455, 9 B) */
uint8_t tbc_fn_eb44d(void)
{
    int unaff_BP = 0;
    uint16_t * unaff_SI = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)unaff_BP;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_SS;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(unaff_BP + 0xf) != '\0') {
    unaff_DI = unaff_SI;
  }
  unaff_DI[3] = 0xffff;
  unaff_DI[2] = 0xffff;
  unaff_DI[1] = 0xffff;
  *unaff_DI = 0xffff;
  return 3;
}

/** @brief tbc_fn_eb456 @ e000:b456 (phys 0xEB456, 0xEB456..0xEB45B, 6 B) */
uint8_t tbc_fn_eb456(void)
{
    int unaff_BP = 0;
    uint16_t * unaff_SI = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)unaff_BP;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_SS;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(unaff_BP + 0xf) != '\0') {
    unaff_DI = unaff_SI;
  }
  unaff_DI[3] = 0;
  unaff_DI[2] = 0;
  unaff_DI[1] = 0;
  *unaff_DI = 0;
  return 0;
}

/** @brief tbc_fn_eb45c @ e000:b45c (phys 0xEB45C, 0xEB45C..0xEB45F, 4 B) */
uint8_t tbc_fn_eb45c(void)
{
    int unaff_BP = 0;
    uint16_t * unaff_SI = 0;
    uint16_t * unaff_DI = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    (void)unaff_BP;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_SS;
    (void)unaff_DS;
  if (*(char *)(uintptr_t)(unaff_BP + 0xf) != '\0') {
    unaff_DI = unaff_SI;
  }
  unaff_DI[3] = 0;
  unaff_DI[2] = 0;
  unaff_DI[1] = 0;
  *unaff_DI = 0;
  return 1;
}

/** @brief tbc_fn_eb460 @ e000:b460 (phys 0xEB460, 0xEB460..0xEB481, 34 B) */
uint32_t tbc_fn_eb460(void)
{
    uint16_t uStack_10 = 0;
    uint16_t uStack_e = 0;
    (void)uStack_10;
    (void)uStack_e;
  tbc_call((const void *)tbc_fn_eb482);
  return CONCAT22(uStack_e,uStack_10);
}

/** @brief tbc_fn_eb482 @ e000:b482 (phys 0xEB482, 0xEB482..0xEB499, 24 B) */
void tbc_fn_eb482(void)
{
    bool bVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint8_t bVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    uint8_t bVar7 = 0;
    uint16_t uVar8 = 0;
    int unaff_SI = 0;
    uint8_t * unaff_DI = 0;
    uint16_t unaff_DS = 0;
    bool bVar9 = 0;
    (void)bVar1;
    (void)uVar2;
    (void)uVar3;
    (void)bVar4;
    (void)uVar5;
    (void)iVar6;
    (void)bVar7;
    (void)uVar8;
    (void)unaff_SI;
    (void)unaff_DI;
    (void)unaff_DS;
    (void)bVar9;
  uVar5 = *(uint16_t *)(uintptr_t)(unaff_SI + 6) & 0x7fff;
  uVar8 = *(uint16_t *)(uintptr_t)(unaff_SI + 4);
  bVar7 = *(uint8_t *)(uintptr_t)(unaff_SI + 3);
  iVar6 = 4;
  do {
    uVar3 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar2 = uVar8 & 1;
    uVar8 = uVar8 >> 1 | (uint16_t)(uintptr_t)(uVar3 != 0) << 0xf;
    bVar7 = bVar7 >> 1 | (uVar2 != 0) << 7;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  iVar6 = uVar5 - 0x3ff;
  if (iVar6 == 0x400) {
LAB_e000_b4cf:
    iVar6 = 0x80;
  }
  else {
    if (iVar6 != -0x3ff) {
      bVar9 = 0xfe < bVar7;
      bVar7 = bVar7 + 1;
      bVar1 = CARRY2(uVar8,(uint16_t)(uintptr_t)bVar9);
      uVar8 = uVar8 + bVar9;
      iVar6 = iVar6 + (uint16_t)(uintptr_t)bVar1;
      if (0x7f < iVar6) {
        uVar8 = 0;
        bVar7 = 0;
        goto LAB_e000_b4cf;
      }
      if (-0x7f < iVar6) goto LAB_e000_b4bc;
      uVar8 = 0;
      bVar7 = 0;
    }
    iVar6 = 0x81;
  }
LAB_e000_b4bc:
  bVar4 = (char)iVar6 + 0x7f;
  unaff_DI[3] = bVar4 >> 1 | ((int)*(uint16_t *)(uintptr_t)(unaff_SI + 6) < 0) << 7;
  *(uint16_t *)(uintptr_t)(unaff_DI + 1) = uVar8 >> 1 | (uint16_t)(uintptr_t)((bVar4 & 1) != 0) << 0xf;
  *unaff_DI = bVar7 >> 1 | ((uVar8 & 1) != 0) << 7;
  return;
}

/** @brief tbc_fn_eb49a @ de00:d49a (phys 0xEB49A, 0xEB49A..0xEB4E4, 75 B) */
void tbc_fn_eb49a(void)
{
    bool bVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint8_t bVar4 = 0;
    uint16_t in_AX = 0;
    int iVar5 = 0;
    int in_CX = 0;
    char in_DL = 0;
    uint8_t in_DH = 0;
    uint16_t in_BX = 0;
    uint8_t * unaff_DI = 0;
    uint16_t unaff_DS = 0;
    bool bVar6 = 0;
    (void)bVar1;
    (void)uVar2;
    (void)uVar3;
    (void)bVar4;
    (void)in_AX;
    (void)iVar5;
    (void)in_CX;
    (void)in_DL;
    (void)in_DH;
    (void)in_BX;
    (void)unaff_DI;
    (void)unaff_DS;
    (void)bVar6;
  while (in_CX = in_CX + -1, in_CX != 0) {
    uVar3 = in_AX & 1;
    in_AX = in_AX >> 1;
    uVar2 = in_BX & 1;
    in_BX = in_BX >> 1 | (uint16_t)(uintptr_t)(uVar3 != 0) << 0xf;
    in_DH = in_DH >> 1 | (uVar2 != 0) << 7;
  }
  iVar5 = in_AX - 0x3ff;
  if (iVar5 == 0x400) {
LAB_e000_b4cf:
    iVar5 = 0x80;
  }
  else {
    if (iVar5 != -0x3ff) {
      bVar6 = 0xfe < in_DH;
      in_DH = in_DH + 1;
      bVar1 = CARRY2(in_BX,(uint16_t)(uintptr_t)bVar6);
      in_BX = in_BX + bVar6;
      iVar5 = iVar5 + (uint16_t)(uintptr_t)bVar1;
      if (0x7f < iVar5) {
        in_BX = 0;
        in_DH = 0;
        goto LAB_e000_b4cf;
      }
      if (-0x7f < iVar5) goto LAB_e000_b4bc;
      in_BX = 0;
      in_DH = 0;
    }
    iVar5 = 0x81;
  }
LAB_e000_b4bc:
  bVar4 = (char)iVar5 + 0x7f;
  unaff_DI[3] = bVar4 >> 1 | in_DL << 7;
  *(uint16_t *)(uintptr_t)(unaff_DI + 1) = in_BX >> 1 | (uint16_t)(uintptr_t)((bVar4 & 1) != 0) << 0xf;
  *unaff_DI = in_DH >> 1 | ((in_BX & 1) != 0) << 7;
  return;
}

/** @brief tbc_fn_eb4e5 @ e000:b4e5 (phys 0xEB4E5, 0xEB4E5..0xEB506, 34 B) */
void tbc_fn_eb4e5(void)
{
  tbc_call((const void *)tbc_fn_eb227);
  return;
}

/** @brief tbc_fn_eb507 @ e000:b507 (phys 0xEB507, 0xEB507..0xEB524, 30 B) */
void tbc_fn_eb507(void)
{
  tbc_call((const void *)tbc_fn_eb525);
  return;
}

/** @brief tbc_fn_eb525 @ e000:b525 (phys 0xEB525, 0xEB525..0xEB668, 315 B) */
void tbc_fn_eb525(void)
{
    uint8_t bVar1 = 0;
    uint16_t in_CX = 0;
    int in_BX = 0;
    int unaff_SI = 0;
    int iVar2 = 0;
    int unaff_DI = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar3 = 0;
    bool bVar4 = 0;
    uint16_t uStackY_1e = 0;
    int in_stack_0000ffe4 = 0;
    int in_stack_0000ffe6 = 0;
    uint16_t uVar5 = 0;
    int in_stack_0000ffe8 = 0;
    uint16_t uVar6 = 0;
    int in_stack_0000ffea = 0;
    uint16_t uVar7 = 0;
    int in_stack_0000ffec = 0;
    uint16_t uVar8 = 0;
    uint16_t uStack_12 = 0;
    uint8_t uStack_f = 0;
    uint16_t uStack_e = 0;
    int iStack_c = 0;
    uint16_t uStack_a = 0;
    uint16_t uStack_8 = 0;
    uint16_t uStack_6 = 0;
    int iStack_4 = 0;
    uint8_t bStack_2 = 0;
    (void)bVar1;
    (void)in_CX;
    (void)in_BX;
    (void)unaff_SI;
    (void)iVar2;
    (void)unaff_DI;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar3;
    (void)bVar4;
    (void)uStackY_1e;
    (void)in_stack_0000ffe4;
    (void)in_stack_0000ffe6;
    (void)uVar5;
    (void)in_stack_0000ffe8;
    (void)uVar6;
    (void)in_stack_0000ffea;
    (void)uVar7;
    (void)in_stack_0000ffec;
    (void)uVar8;
    (void)uStack_12;
    (void)uStack_f;
    (void)uStack_e;
    (void)iStack_c;
    (void)uStack_a;
    (void)uStack_8;
    (void)uStack_6;
    (void)iStack_4;
    (void)bStack_2;
  uStack_f = 1;
  iStack_4 = tbc_call((const void *)tbc_fn_eb3a6);
  bStack_2 = (uint8_t)((uint16_t)(uintptr_t)in_CX >> 8) ^ (uint8_t)in_CX;
  if (iStack_4 == 0x400) {
    if (((*(uint8_t *)(uintptr_t)(unaff_DI + 6) & 0xf) == 0) && (in_BX != 0x400)) {
      if (in_BX != -0x3ff) {
        tbc_call((const void *)tbc_fn_eb45c);
        return;
      }
LAB_e000_b57a:
      tbc_call((const void *)tbc_fn_eb456);
      return;
    }
  }
  else {
    if (iStack_4 == -0x3ff) {
      if (in_BX == -0x3ff) goto LAB_e000_b574;
      if (in_BX != 0x400) goto LAB_e000_b577;
      bVar1 = *(uint8_t *)(uintptr_t)(unaff_SI + 6);
    }
    else {
      if (in_BX != 0x400) {
        if (in_BX != -0x3ff) {
          iStack_4 = in_BX - iStack_4;
          tbc_call((const void *)tbc_fn_eb669);
          tbc_call((const void *)tbc_fn_eb69a);
          iVar2 = -10;
          bVar3 = 0xfffe < ~uStackY_1e;
          do {
            uVar5 = (uint16_t)(uintptr_t)bVar3;
            bVar3 = CARRY2(~*(uint16_t *)(uintptr_t)((int)(uintptr_t)&uStack_12 + iVar2),uVar5);
            *(int *)(uintptr_t)((int)(uintptr_t)&uStack_12 + iVar2) = ~*(uint16_t *)(uintptr_t)((int)(uintptr_t)&uStack_12 + iVar2) + uVar5;
            iVar2 = iVar2 + 2;
          } while (iVar2 != 0);
          tbc_call((const void *)tbc_fn_eb69a);
          iVar2 = in_stack_0000ffe4 << 1;
          uVar5 = in_stack_0000ffe6 << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffe4 < 0);
          uVar6 = in_stack_0000ffe8 << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffe6 < 0);
          uVar7 = in_stack_0000ffea << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffe8 < 0);
          uVar8 = in_stack_0000ffec << 1 | (uint16_t)(uintptr_t)(in_stack_0000ffea < 0);
          uStack_e = 0;
          iStack_c = 0;
          uStack_a = 0;
          uStack_8 = 0;
          uStack_6 = 0;
          tbc_call((const void *)tbc_fn_eb6c1);
          tbc_call((const void *)tbc_fn_eb6c1);
          tbc_call((const void *)tbc_fn_eb6c1);
          tbc_call((const void *)tbc_fn_eb6c1);
          if ((uStack_6 & 0x1000) == 0) {
            iStack_4 = iStack_4 + -1;
            bVar3 = iStack_c < 0;
            iStack_c = iStack_c << 1;
            bVar4 = (int)(uintptr_t)uStack_a < 0;
            uStack_a = uStack_a << 1 | (uint16_t)(uintptr_t)bVar3;
            bVar3 = (int)(uintptr_t)uStack_8 < 0;
            uStack_8 = uStack_8 << 1 | (uint16_t)(uintptr_t)bVar4;
            uStack_6 = uStack_6 << 1 | (uint16_t)(uintptr_t)bVar3;
          }
          tbc_call((const void *)tbc_fn_eb3c6, iVar2,uVar5,uVar6,uVar7,uVar8);
          return;
        }
        goto LAB_e000_b57a;
      }
      bVar1 = *(uint8_t *)(uintptr_t)(unaff_SI + 6);
    }
    if ((bVar1 & 0xf) == 0) {
LAB_e000_b577:
      tbc_call((const void *)tbc_fn_eb42c);
      return;
    }
  }
LAB_e000_b574:
  tbc_call((const void *)tbc_fn_eb44d);
  return;
}

/** @brief tbc_fn_eb669 @ e000:b669 (phys 0xEB669, 0xEB669..0xEB699, 49 B) */
void tbc_fn_eb669(void)
{
    uint16_t uVar1 = 0;
    char cVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint8_t * in_BX = 0;
    uint16_t uVar5 = 0;
    uint16_t * unaff_BP = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    bool bVar6 = 0;
    bool bVar7 = 0;
    (void)uVar1;
    (void)cVar2;
    (void)iVar3;
    (void)uVar4;
    (void)in_BX;
    (void)uVar5;
    (void)unaff_BP;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)bVar6;
    (void)bVar7;
  uVar4 = *(uint16_t *)(uintptr_t)(in_BX + 1);
  uVar5 = *(uint16_t *)(uintptr_t)(in_BX + 3);
  iVar3 = CONCAT11(*in_BX,3);
  uVar1 = *(uint16_t *)(uintptr_t)(in_BX + 5) | 0x1000;
  do {
    bVar6 = (int)(uintptr_t)uVar4 < 0;
    uVar4 = uVar4 << 1 | (uint16_t)(uintptr_t)(iVar3 < 0);
    bVar7 = (int)(uintptr_t)uVar5 < 0;
    uVar5 = uVar5 << 1 | (uint16_t)(uintptr_t)bVar6;
    uVar1 = uVar1 << 1 | (uint16_t)(uintptr_t)bVar7;
    cVar2 = (char)iVar3 + -1;
    iVar3 = CONCAT11((char)((uint16_t)(uintptr_t)iVar3 >> 8) << 1,cVar2);
  } while (cVar2 != '\0');
  unaff_BP[5] = uVar1;
  unaff_BP[4] = uVar5;
  unaff_BP[3] = uVar4;
  unaff_BP[2] = iVar3;
  unaff_BP[1] = 0;
  *unaff_BP = 0;
  return;
}

/** @brief tbc_fn_eb69a @ e000:b69a (phys 0xEB69A, 0xEB69A..0xEB6C0, 39 B) */
void tbc_fn_eb69a(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    long lVar4 = 0;
    long lVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    uint16_t uVar8 = 0;
    uint16_t in_CX = 0;
    uint16_t uVar9 = 0;
    uint16_t in_BX = 0;
    int unaff_BP = 0;
    int iVar10 = 0;
    uint16_t unaff_SS = 0;
    (void)puVar1;
    (void)uVar2;
    (void)uVar3;
    (void)lVar4;
    (void)lVar5;
    (void)uVar6;
    (void)uVar7;
    (void)uVar8;
    (void)in_CX;
    (void)uVar9;
    (void)in_BX;
    (void)unaff_BP;
    (void)iVar10;
    (void)unaff_SS;
  iVar10 = -8;
  do {
    lVar4 = (uint32_t)*(uint16_t *)(uintptr_t)(unaff_BP + iVar10 + 0xc) * (uint32_t)(uintptr_t)in_CX;
    uVar6 = (uint16_t)(uintptr_t)lVar4;
    lVar5 = (uint32_t)*(uint16_t *)(uintptr_t)(unaff_BP + iVar10 + 0xc) * (uint32_t)(uintptr_t)in_BX;
    uVar9 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)lVar5 >> 0x10);
    uVar7 = (uint16_t)(uintptr_t)lVar5;
    puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + iVar10 + 8);
    uVar2 = *puVar1;
    *puVar1 = *puVar1 + uVar7;
    uVar7 = (uint16_t)(uintptr_t)CARRY2(uVar2,uVar7);
    uVar3 = uVar6 + uVar9;
    uVar8 = uVar3 + uVar7;
    puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + iVar10 + 10);
    uVar2 = *puVar1;
    *puVar1 = *puVar1 + uVar8;
    *(int *)(uintptr_t)(unaff_BP + iVar10 + 0xc) =
         (int)(uintptr_t)((uint32_t)(uintptr_t)lVar4 >> 0x10) + (uint16_t)(uintptr_t)(CARRY2(uVar6,uVar9) || CARRY2(uVar3,uVar7)) +
         (uint16_t)(uintptr_t)CARRY2(uVar2,uVar8);
    iVar10 = iVar10 + 2;
  } while (iVar10 != 0);
  return;
}

/** @brief tbc_fn_eb6c1 @ e000:b6c1 (phys 0xEB6C1, 0xEB6C1..0xEB6E5, 37 B) */
void tbc_fn_eb6c1(void)
{
    uint16_t * puVar1 = 0;
    int * piVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    long lVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t in_CX = 0;
    uint16_t uVar7 = 0;
    int unaff_BP = 0;
    int iVar8 = 0;
    int unaff_DI = 0;
    uint16_t unaff_SS = 0;
    (void)puVar1;
    (void)piVar2;
    (void)uVar3;
    (void)uVar4;
    (void)lVar5;
    (void)uVar6;
    (void)in_CX;
    (void)uVar7;
    (void)unaff_BP;
    (void)iVar8;
    (void)unaff_DI;
    (void)unaff_SS;
  iVar8 = 0x10;
  do {
    lVar5 = (uint32_t)*(uint16_t *)(uintptr_t)(unaff_BP + unaff_DI) * (uint32_t)(uintptr_t)in_CX;
    uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)lVar5 >> 0x10);
    uVar6 = (uint16_t)(uintptr_t)lVar5;
    puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + iVar8);
    uVar3 = *puVar1;
    *puVar1 = *puVar1 + uVar6;
    puVar1 = (uint16_t *)(uintptr_t)(unaff_BP + iVar8 + 2);
    uVar6 = (uint16_t)(uintptr_t)CARRY2(uVar3,uVar6);
    uVar3 = *puVar1;
    uVar4 = *puVar1 + uVar7;
    *puVar1 = uVar4 + uVar6;
    if (CARRY2(uVar3,uVar7) || CARRY2(uVar4,uVar6)) {
      piVar2 = (int *)(uintptr_t)(unaff_BP + iVar8 + 4);
      *piVar2 = *piVar2 + 1;
      if (*piVar2 == 0) {
        piVar2 = (int *)(uintptr_t)(unaff_BP + iVar8 + 6);
        *piVar2 = *piVar2 + 1;
        if (*piVar2 == 0) {
          piVar2 = (int *)(uintptr_t)(unaff_BP + iVar8 + 8);
          *piVar2 = *piVar2 + 1;
        }
      }
    }
    iVar8 = iVar8 + 2;
    unaff_DI = unaff_DI + 2;
  } while (unaff_DI != 0xc);
  return;
}

/** @brief tbc_fn_eb6e6 @ e000:b6e6 (phys 0xEB6E6, 0xEB6E6..0xEB758, 113 B) */
uint32_t tbc_fn_eb6e6(void)
{
    char * pcVar1 = 0;
    uint8_t * pbVar2 = 0;
    char * pcVar3 = 0;
    uint8_t * pbVar4 = 0;
    uint16_t uVar5 = 0;
    int iVar6 = 0;
    uint16_t uVar7 = 0;
    char * pcVar8 = 0;
    uint8_t * pbVar9 = 0;
    char * pcVar10 = 0;
    uint8_t * pbVar11 = 0;
    uint16_t unaff_SS = 0;
    bool bVar12 = 0;
    uint8_t in_ZF = 0;
    uint16_t in_stack_0000000a = 0;
    uint16_t in_stack_00000012 = 0;
    uint8_t stack0x000c = 0;
    uint8_t stack0x0004 = 0;
    uint8_t stack0x0012 = 0;
    uint8_t stack0x000a = 0;
    (void)pcVar1;
    (void)pbVar2;
    (void)pcVar3;
    (void)pbVar4;
    (void)uVar5;
    (void)iVar6;
    (void)uVar7;
    (void)pcVar8;
    (void)pbVar9;
    (void)pcVar10;
    (void)pbVar11;
    (void)unaff_SS;
    (void)bVar12;
    (void)in_ZF;
    (void)in_stack_0000000a;
    (void)in_stack_00000012;
    (void)stack0x000c;
    (void)stack0x0004;
    (void)stack0x0012;
    (void)stack0x000a;
  pcVar8 = &stack0x000c;
  pcVar10 = &stack0x0004;
  iVar6 = 8;
  do {
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar3 = pcVar10;
    pcVar10 = pcVar10 + 1;
    pcVar1 = pcVar8;
    pcVar8 = pcVar8 + 1;
    in_ZF = *pcVar1 == *pcVar3;
  } while ((bool)in_ZF);
  if (((bool)in_ZF) || (((in_stack_00000012 | in_stack_0000000a) & 0x7ff0) == 0)) {
    uVar5 = 0;
    uVar7 = 0;
    goto LAB_e000_b74c;
  }
  if ((char)(TBC_HI8(in_stack_00000012) ^ TBC_HI8(in_stack_0000000a)) < '\0') {
    if (-1 < (int)(uintptr_t)in_stack_0000000a) {
      if (-1 >= (int)(uintptr_t)in_stack_0000000a) goto LAB_e000_b72a;
      goto LAB_e000_b740;
    }
  }
  else {
LAB_e000_b72a:
    bVar12 = false;
    pbVar9 = (uint8_t *)(uintptr_t)((int)(uintptr_t)&stack0x0012 + 1);
    pbVar11 = (uint8_t *)(uintptr_t)((int)(uintptr_t)&stack0x000a + 1);
    if ((int)(uintptr_t)in_stack_0000000a < 0) {
      pbVar9 = (uint8_t *)(uintptr_t)((int)(uintptr_t)&stack0x000a + 1);
      pbVar11 = (uint8_t *)(uintptr_t)((int)(uintptr_t)&stack0x0012 + 1);
    }
    iVar6 = 8;
    do {
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      pbVar4 = pbVar11;
      pbVar11 = pbVar11 + -1;
      pbVar2 = pbVar9;
      pbVar9 = pbVar9 + -1;
      bVar12 = *pbVar2 < *pbVar4;
    } while (*pbVar2 == *pbVar4);
    if (bVar12) {
LAB_e000_b740:
      uVar5 = 0xffff;
      uVar7 = 0xffff;
      goto LAB_e000_b74c;
    }
  }
  uVar5 = 1;
  uVar7 = 0;
LAB_e000_b74c:
  return CONCAT22(uVar7,uVar5);
}

/** @brief tbc_fn_eb759 @ e000:b759 (phys 0xEB759, 0xEB759..0xEB773, 27 B) */
void tbc_fn_eb759(void)
{
  tbc_call((const void *)tbc_fn_eb774);
  return;
}

/** @brief tbc_fn_eb774 @ e000:b774 (phys 0xEB774, 0xEB774..0xEB7F8, 133 B) */
uint32_t tbc_fn_eb774(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t uVar4 = 0;
    uint8_t bVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t uVar7 = 0;
    char cVar8 = 0;
    char cVar9 = 0;
    int iVar10 = 0;
    int unaff_SI = 0;
    uint16_t unaff_DS = 0;
    uint8_t bVar11 = 0;
    bool bVar12 = 0;
    (void)iVar1;
    (void)uVar2;
    (void)uVar3;
    (void)uVar4;
    (void)bVar5;
    (void)uVar6;
    (void)uVar7;
    (void)cVar8;
    (void)cVar9;
    (void)iVar10;
    (void)unaff_SI;
    (void)unaff_DS;
    (void)bVar11;
    (void)bVar12;
  iVar1 = *(int *)(uintptr_t)(unaff_SI + 6);
  iVar10 = ((uint16_t)(uintptr_t)(iVar1 << 1) >> 5) - 0x3ff;
  if (iVar10 < 0) {
    return 0;
  }
  if (0x1e < iVar10) {
    uVar7 = 0x7fff;
    uVar4 = 0xffff;
    if (iVar1 < 0) {
      uVar4 = 0;
      uVar7 = 0x8000;
    }
    return CONCAT22(uVar7,uVar4);
  }
  bVar5 = *(uint8_t *)(uintptr_t)(unaff_SI + 6) & 0xf | 0x10;
  uVar6 = *(uint16_t *)(uintptr_t)(unaff_SI + 4);
  uVar3 = *(uint16_t *)(uintptr_t)(unaff_SI + 2);
  cVar9 = (char)iVar10 + -0x24;
  while (cVar8 = cVar9 + '\b', cVar8 == '\0' || SCARRY1(cVar9,'\b') != cVar8 < '\0') {
    uVar3 = CONCAT11((char)uVar6,(char)(uVar3 >> 8));
    uVar6 = CONCAT11(bVar5,(char)(uVar6 >> 8));
    bVar5 = 0;
    cVar9 = cVar8;
  }
  for (; cVar9 != '\0'; cVar9 = cVar9 + '\x01') {
    bVar11 = bVar5 & 1;
    bVar5 = bVar5 >> 1;
    uVar2 = uVar6 & 1;
    uVar6 = uVar6 >> 1 | (uint16_t)(uintptr_t)bVar11 << 0xf;
    uVar3 = uVar3 >> 1 | (uint16_t)(uintptr_t)(uVar2 != 0) << 0xf;
  }
  if (iVar1 < 0) {
    bVar12 = uVar3 != 0;
    uVar3 = -uVar3;
    uVar6 = (~uVar6 + 1) - (uint16_t)(uintptr_t)bVar12;
  }
  return CONCAT22(uVar6,uVar3);
}

/** @brief tbc_fn_eb7f9 @ e000:b7f9 (phys 0xEB7F9, 0xEB7F9..0xEB81F, 39 B) */
void tbc_fn_eb7f9(void)
{
  tbc_call((const void *)tbc_fn_eb01e);
  tbc_call((const void *)tbc_fn_eb774);
  return;
}

/** @brief tbc_fn_eb820 @ e000:b820 (phys 0xEB820, 0xEB820..0xEB8AE, 143 B) */
void tbc_fn_eb820(uint8_t param_1)
{
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)unaff_DS;
    (void)uStack_a;
  if (*(int *)(uintptr_t)(0x1a26) != 0) {
    tbc_call((const void *)tbc_fn_ead60, 0x20);
    if (((*(uint16_t *)(uintptr_t)(0x15dc) & 1) == 0) && ((*(uint16_t *)(uintptr_t)(0x15dc) >> 1 & 1) != 0)) {
      *(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1bcc) = param_1;
      *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 1;
      tbc_call((const void *)tbc_fn_ead41, 0x20);
    }
    else {
      uStack_a = *(int *)(uintptr_t)(0x15e4) + 1;
      if (0x3ff < uStack_a) {
        uStack_a = 0;
      }
      while (uStack_a == *(uint16_t *)(uintptr_t)(0x15e2)) {
        tbc_call((const void *)tbc_fn_ead41, 0x20);
        tbc_call((const void *)tbc_fn_ead60, 0x20);
      }
      *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x15e4) + 0x1626) = param_1;
      *(uint16_t *)(uintptr_t)(0x15e4) = uStack_a;
      tbc_call((const void *)tbc_fn_ead41, 0x20);
    }
  }
  return;
}

/** @brief tbc_fn_eb8af @ e000:b8af (phys 0xEB8AF, 0xEB8AF..0xEB90C, 94 B) */
uint8_t tbc_fn_eb8af(void)
{
    int iVar1 = 0;
    uint8_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_DS;
  if (*(int *)(uintptr_t)(0x1a26) == 0) {
    uVar2 = 0x30;
  }
  else {
    tbc_call((const void *)tbc_fn_ead60, 0x20);
    while (*(int *)(uintptr_t)(0x15de) == *(int *)(uintptr_t)(0x15e0)) {
      tbc_call((const void *)tbc_fn_ead41, 0x20);
      tbc_call((const void *)tbc_fn_ead60, 0x20);
    }
    iVar1 = *(int *)(uintptr_t)(0x15de);
    *(int *)(uintptr_t)(0x15de) = *(int *)(uintptr_t)(0x15de) + 1;
    uVar2 = *(uint8_t *)(uintptr_t)(iVar1 + 0x15e6);
    if (0x3f < *(int *)(uintptr_t)(0x15de)) {
      *(uint16_t *)(uintptr_t)(0x15de) = 0;
    }
    tbc_call((const void *)tbc_fn_ead41, 0x20);
  }
  return uVar2;
}

/** @brief tbc_fn_eb90d @ e000:b90d (phys 0xEB90D, 0xEB90D..0xEB9F0, 228 B) */
void tbc_fn_eb90d(void)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_a = 0;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_DS;
    (void)uStack_a;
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
    for (uStack_a = 0; uStack_a < 5; uStack_a = uStack_a + 1) {
    }
    *(uint16_t *)(uintptr_t)(0x15e0) = 0;
    *(uint16_t *)(uintptr_t)(0x15de) = 0;
    *(uint16_t *)(uintptr_t)(0x15e4) = 0;
    *(uint16_t *)(uintptr_t)(0x15e2) = 0;
    *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) & 0xfffe;
    *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 2;
    uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
    iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
    *(uint16_t *)(uintptr_t)(iVar1 + 0x34) = 0x9a;
    *(uint16_t *)(uintptr_t)(iVar1 + 0x36) = 0xf06b;
    tbc_call((const void *)tbc_fn_ead41, 0x20);
  }
  else {
    *(uint16_t *)(uintptr_t)(0x1a26) = 0;
  }
  return;
}

/** @brief tbc_fn_eb9f1 @ e000:b9f1 (phys 0xEB9F1, 0xEB9F1..0xEBAC1, 209 B) */
void tbc_fn_eb9f1(void)
{
    int iVar1 = 0;
    uint8_t * puVar2 = 0;
    uint8_t bVar3 = 0;
    uint16_t unaff_DS = 0;
    uint16_t uStack_c = 0;
    uint8_t uStack_a = 0;
    (void)iVar1;
    (void)puVar2;
    (void)bVar3;
    (void)unaff_DS;
    (void)uStack_c;
    (void)uStack_a;
  uStack_a = *(uint8_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1bcc) + 4);
  if ((uStack_a & 4) == 4) {
    bVar3 = *(uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1bcc) & 0x7f;
    if (bVar3 == 0x13) {
      *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) & 0xfffd;
    }
    else if (bVar3 == 0x11) {
      *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 2;
      uStack_a = 2;
    }
    else {
      uStack_c = *(int *)(uintptr_t)(0x15e0) + 1;
      if (0x3f < uStack_c) {
        uStack_c = 0;
      }
      if (uStack_c != *(int *)(uintptr_t)(0x15de)) {
        *(uint8_t *)(uintptr_t)(*(int *)(uintptr_t)(0x15e0) + 0x15e6) = bVar3;
        *(int *)(uintptr_t)(0x15e0) = uStack_c;
      }
    }
  }
  if ((((uStack_a & 2) == 2) &&
      (*(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) & 0xfffe, *(int *)(uintptr_t)(0x15e4) != *(int *)(uintptr_t)(0x15e2))) &&
     ((*(uint16_t *)(uintptr_t)(0x15dc) >> 1 & 1) != 0)) {
    puVar2 = (uint8_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1bcc);
    iVar1 = *(int *)(uintptr_t)(0x15e2);
    *(int *)(uintptr_t)(0x15e2) = *(int *)(uintptr_t)(0x15e2) + 1;
    *puVar2 = *(uint8_t *)(uintptr_t)(iVar1 + 0x1626);
    *(uint16_t *)(uintptr_t)(0x15dc) = *(uint16_t *)(uintptr_t)(0x15dc) | 1;
    if (0x3ff < *(int *)(uintptr_t)(0x15e2)) {
      *(uint16_t *)(uintptr_t)(0x15e2) = 0;
    }
  }
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief tbc_rom_copy_init_data_upper @ f000:0644 (phys 0xF0644, 0xF0644..0xF06B0, 109 B) */
void tbc_rom_copy_init_data_upper(int *param_1)
{
    int iVar1 = 0;
    int * piVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint8_t * puStack_10 = 0;
    uint8_t * uStack_c = 0;
    (void)param_1;
    (void)iVar1;
    (void)piVar2;
    (void)iVar3;
    (void)uVar4;
    (void)puStack_10;
    (void)uStack_c;
  while (iVar1 = *param_1, iVar1 != 0) {
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
    piVar2 = (int *)(uintptr_t)(param_1);
    puStack_10 = *(uint8_t **)(uintptr_t)(piVar2 + 1);
    uStack_c = (int *)CONCAT22(uVar4,piVar2 + 3);
    iVar3 = iVar1;
    while (iVar3 != 0) {
      *puStack_10 = (char)*uStack_c;
      puStack_10 = (uint8_t *)CONCAT22(TBC_HI16(puStack_10),(uint8_t *)(uintptr_t)(puStack_10) + 1);
      uStack_c = (int *)CONCAT22(TBC_HI16(uStack_c),(int *)(uintptr_t)((int)(uintptr_t)(int *)(uintptr_t)(uStack_c) + 1));
      iVar3 = iVar3 + -1;
    }
    param_1 = (int *)CONCAT22(uVar4,(int *)(uintptr_t)((int)(uintptr_t)piVar2 + (iVar1 + 1U & 0xfffe) + 6));
  }
  return;
}

/** @brief tbc_fn_f075c @ f075:000c (phys 0xF075C, 0xF075C..0xF0773, 24 B) */
void tbc_fn_f075c(void)
{
    tbc_fn_t * pcVar1 = 0;
    (void)pcVar1;
  pcVar1 = (tbc_fn_t *)TBC_SWI(4);
  (*pcVar1)();
  pcVar1 = (tbc_fn_t *)TBC_SWI(3);
  (*pcVar1)();
  return;
}

/** @brief tbc_fn_f077a @ f000:077a (phys 0xF077A, 0xF077A..0xF079C, 35 B) */
void tbc_fn_f077a(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4)
{
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
  *param_1 = param_2;
  do {
    param_4 = param_4 + -1;
  } while (param_4 != 0);
  *param_1 = param_3;
  return;
}

/** @brief tbc_pipeline_shift_24bit @ f000:079d (phys 0xF079D, 0xF079D..0xF07EA, 78 B) */
void tbc_pipeline_shift_24bit(uint16_t *param_1,int param_2,uint16_t *param_3)
{
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)uVar1;
    (void)iVar2;
    (void)uVar3;
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  if (param_2 == 0x30) {
    uVar1 = ((uint16_t *)(uintptr_t)(param_1))[2];
    iVar2 = 0x10;
    do {
      uVar1 = uVar1 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar1 < 0);
      *param_3 = uVar1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  uVar1 = ((uint16_t *)(uintptr_t)(param_1))[1];
  if (param_2 == 0x30) {
    iVar2 = 0x10;
  }
  else {
    iVar2 = 8;
    uVar1 = uVar1 << 8 | uVar1 >> 8;
  }
  do {
    uVar1 = uVar1 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar1 < 0);
    *param_3 = uVar1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  uVar1 = *param_1;
  iVar2 = 0x10;
  do {
    uVar1 = uVar1 << 1 | (uint16_t)(uintptr_t)((int)(uintptr_t)uVar1 < 0);
    *param_3 = uVar1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

/** @brief tbc_fn_f07eb @ f000:07eb (phys 0xF07EB, 0xF07EB..0xF0843, 89 B) */
void tbc_fn_f07eb(uint16_t *param_1,int param_2,uint16_t *param_3)
{
    uint16_t in_AX = 0;
    uint16_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t uVar4 = 0;
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)in_AX;
    (void)uVar1;
    (void)iVar2;
    (void)puVar3;
    (void)uVar4;
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)param_1 >> 0x10);
  puVar3 = (uint16_t *)(uintptr_t)(param_1);
  puVar3[2] = 0;
  if (param_2 == 0x30) {
    iVar2 = 0x10;
    do {
      in_AX = in_AX << 1 | (uint16_t)(uintptr_t)((*param_3 & 1) != 0);
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    puVar3[2] = in_AX;
  }
  uVar1 = 0;
  if (param_2 == 0x30) {
    iVar2 = 0x10;
  }
  else {
    iVar2 = 8;
  }
  do {
    uVar1 = uVar1 << 1 | (uint16_t)(uintptr_t)((*param_3 & 1) != 0);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  puVar3[1] = uVar1;
  iVar2 = 0x10;
  do {
    uVar1 = uVar1 << 1 | (uint16_t)(uintptr_t)((*param_3 & 1) != 0);
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  *param_1 = uVar1;
  return;
}

