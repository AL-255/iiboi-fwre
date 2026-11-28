/**
 * @file common_internal.h
 * @brief Tektronix 11801 EXP Common ROM (0xE0000..0xFFFFF) — Shared 80286/80287
 *        Runtime Primitives for Lifted Common ROM Functions.
 */
#ifndef TEK11801_EXP_COMMON_INTERNAL_H
#define TEK11801_EXP_COMMON_INTERNAL_H

#include <stdint.h>
#include <stdbool.h>
#include "../include/hw_regs.h"

/* 80286 Real-Mode CPU + 80287 FPU Execution Context */
typedef struct {
    uint16_t ax, bx, cx, dx;
    uint16_t si, di, bp, sp;
    uint16_t ds, es, cs, ss;
    uint16_t flags;
    double   fpu_st[8];
    uint16_t fpu_sw;
    uint16_t fpu_cw;
} cmn_cpu_t;

/* 80286 FLAGS bit masks */
#define CMN_FLAG_CF  0x0001U
#define CMN_FLAG_PF  0x0004U
#define CMN_FLAG_ZF  0x0040U
#define CMN_FLAG_SF  0x0080U
#define CMN_FLAG_IF  0x0200U
#define CMN_FLAG_DF  0x0400U
#define CMN_FLAG_OF  0x0800U

#define CMN_CF(c) (((c)->flags & CMN_FLAG_CF) != 0U)
#define CMN_PF(c) (((c)->flags & CMN_FLAG_PF) != 0U)
#define CMN_ZF(c) (((c)->flags & CMN_FLAG_ZF) != 0U)
#define CMN_SF(c) (((c)->flags & CMN_FLAG_SF) != 0U)
#define CMN_OF(c) (((c)->flags & CMN_FLAG_OF) != 0U)

/* 8-bit sub-register accessors */
#define CMN_AL(c) ((uint8_t)((c)->ax & 0xFFU))
#define CMN_AH(c) ((uint8_t)(((c)->ax >> 8) & 0xFFU))
#define CMN_BL(c) ((uint8_t)((c)->bx & 0xFFU))
#define CMN_BH(c) ((uint8_t)(((c)->bx >> 8) & 0xFFU))
#define CMN_CL(c) ((uint8_t)((c)->cx & 0xFFU))
#define CMN_CH(c) ((uint8_t)(((c)->cx >> 8) & 0xFFU))
#define CMN_DL(c) ((uint8_t)((c)->dx & 0xFFU))
#define CMN_DH(c) ((uint8_t)(((c)->dx >> 8) & 0xFFU))
#define CMN_SET_LO(r, v) ((r) = (uint16_t)(((r) & 0xFF00U) | ((uint16_t)(v) & 0xFFU)))
#define CMN_SET_HI(r, v) ((r) = (uint16_t)(((r) & 0x00FFU) | (((uint16_t)(v) & 0xFFU) << 8)))

/* Segmented Memory & Port I/O Primitives */
extern uint8_t  cmn_rd8(uint16_t seg, uint16_t off);
extern uint16_t cmn_rd16(uint16_t seg, uint16_t off);
extern uint32_t cmn_rd32(uint16_t seg, uint16_t off);
extern void     cmn_wr8(uint16_t seg, uint16_t off, uint8_t val);
extern void     cmn_wr16(uint16_t seg, uint16_t off, uint16_t val);
extern void     cmn_wr32(uint16_t seg, uint16_t off, uint32_t val);
extern uint8_t  cmn_in8(uint16_t port);
extern uint16_t cmn_in16(uint16_t port);
extern void     cmn_out8(uint16_t port, uint8_t val);
extern void     cmn_out16(uint16_t port, uint16_t val);

/* Stack, Call, String, Interrupt & 80287 FPU Helpers */
extern void     cmn_push(cmn_cpu_t *cpu, uint16_t val);
extern uint16_t cmn_pop(cmn_cpu_t *cpu);
extern void     cmn_pusha(cmn_cpu_t *cpu);
extern void     cmn_popa(cmn_cpu_t *cpu);
extern void     cmn_far_call(cmn_cpu_t *cpu, uint16_t seg, uint16_t off);
extern void     cmn_near_call(cmn_cpu_t *cpu, uint16_t seg, uint16_t off);
extern void     cmn_indirect_call(cmn_cpu_t *cpu, uint32_t target);
extern void     cmn_indirect_jmp(cmn_cpu_t *cpu, uint32_t target);
extern void     cmn_tail_jump(cmn_cpu_t *cpu, uint16_t seg, uint16_t off);
extern void     cmn_sw_int(cmn_cpu_t *cpu, uint8_t vec);
extern void     cmn_str_op(cmn_cpu_t *cpu, const char *op);
extern void     cmn_fpu_op(cmn_cpu_t *cpu, const char *op);
extern void     cmn_misc_op(cmn_cpu_t *cpu, const char *op);

/* 8/16-bit ALU & Shift Helpers (update cpu->flags accurately) */
extern uint8_t  cmn_add8(cmn_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t cmn_add16(cmn_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  cmn_adc8(cmn_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t cmn_adc16(cmn_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  cmn_sub8(cmn_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t cmn_sub16(cmn_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  cmn_sbb8(cmn_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t cmn_sbb16(cmn_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  cmn_and8(cmn_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t cmn_and16(cmn_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  cmn_or8(cmn_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t cmn_or16(cmn_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  cmn_xor8(cmn_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t cmn_xor16(cmn_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  cmn_inc8(cmn_cpu_t *c, uint8_t a);
extern uint16_t cmn_inc16(cmn_cpu_t *c, uint16_t a);
extern uint8_t  cmn_dec8(cmn_cpu_t *c, uint8_t a);
extern uint16_t cmn_dec16(cmn_cpu_t *c, uint16_t a);
extern uint8_t  cmn_neg8(cmn_cpu_t *c, uint8_t a);
extern uint16_t cmn_neg16(cmn_cpu_t *c, uint16_t a);
extern uint8_t  cmn_not8(cmn_cpu_t *c, uint8_t a);
extern uint16_t cmn_not16(cmn_cpu_t *c, uint16_t a);
extern uint8_t  cmn_shl8(cmn_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t cmn_shl16(cmn_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  cmn_shr8(cmn_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t cmn_shr16(cmn_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  cmn_sar8(cmn_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t cmn_sar16(cmn_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  cmn_rol8(cmn_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t cmn_rol16(cmn_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  cmn_ror8(cmn_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t cmn_ror16(cmn_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  cmn_rcl8(cmn_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t cmn_rcl16(cmn_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  cmn_rcr8(cmn_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t cmn_rcr16(cmn_cpu_t *c, uint16_t a, uint8_t n);
extern void     cmn_mul8(cmn_cpu_t *c, uint8_t v);
extern void     cmn_mul16(cmn_cpu_t *c, uint16_t v);
extern void     cmn_imul8(cmn_cpu_t *c, uint8_t v);
extern void     cmn_imul16(cmn_cpu_t *c, uint16_t v);
extern uint16_t cmn_imul16_imm(cmn_cpu_t *c, uint16_t a, int16_t b);
extern void     cmn_div8(cmn_cpu_t *c, uint8_t v);
extern void     cmn_div16(cmn_cpu_t *c, uint16_t v);
extern void     cmn_idiv8(cmn_cpu_t *c, uint8_t v);
extern void     cmn_idiv16(cmn_cpu_t *c, uint16_t v);

#endif /* TEK11801_EXP_COMMON_INTERNAL_H */
