/**
 * @file bank0_internal.h
 * @brief Tektronix 11801 EXP Bank 0 ROM — Shared 80286/80287 Runtime Primitives
 *        and Cross-Module Function Declarations.
 */
#ifndef TEK11801_EXP_BANK0_INTERNAL_H
#define TEK11801_EXP_BANK0_INTERNAL_H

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
} b0_cpu_t;

/* 80286 FLAGS bit masks */
#define B0_FLAG_CF  0x0001U
#define B0_FLAG_PF  0x0004U
#define B0_FLAG_ZF  0x0040U
#define B0_FLAG_SF  0x0080U
#define B0_FLAG_IF  0x0200U
#define B0_FLAG_DF  0x0400U
#define B0_FLAG_OF  0x0800U

#define B0_CF(c) (((c)->flags & B0_FLAG_CF) != 0U)
#define B0_PF(c) (((c)->flags & B0_FLAG_PF) != 0U)
#define B0_ZF(c) (((c)->flags & B0_FLAG_ZF) != 0U)
#define B0_SF(c) (((c)->flags & B0_FLAG_SF) != 0U)
#define B0_OF(c) (((c)->flags & B0_FLAG_OF) != 0U)

/* 8-bit sub-register accessors */
#define B0_AL(c) ((uint8_t)((c)->ax & 0xFFU))
#define B0_AH(c) ((uint8_t)(((c)->ax >> 8) & 0xFFU))
#define B0_BL(c) ((uint8_t)((c)->bx & 0xFFU))
#define B0_BH(c) ((uint8_t)(((c)->bx >> 8) & 0xFFU))
#define B0_CL(c) ((uint8_t)((c)->cx & 0xFFU))
#define B0_CH(c) ((uint8_t)(((c)->cx >> 8) & 0xFFU))
#define B0_DL(c) ((uint8_t)((c)->dx & 0xFFU))
#define B0_DH(c) ((uint8_t)(((c)->dx >> 8) & 0xFFU))
#define B0_SET_LO(r, v) ((r) = (uint16_t)(((r) & 0xFF00U) | ((uint16_t)(v) & 0xFFU)))
#define B0_SET_HI(r, v) ((r) = (uint16_t)(((r) & 0x00FFU) | (((uint16_t)(v) & 0xFFU) << 8)))

/* Segmented Memory & Port I/O Primitives */
extern uint8_t  b0_rd8(uint16_t seg, uint16_t off);
extern uint16_t b0_rd16(uint16_t seg, uint16_t off);
extern uint32_t b0_rd32(uint16_t seg, uint16_t off);
extern void     b0_wr8(uint16_t seg, uint16_t off, uint8_t val);
extern void     b0_wr16(uint16_t seg, uint16_t off, uint16_t val);
extern void     b0_wr32(uint16_t seg, uint16_t off, uint32_t val);
extern uint8_t  b0_in8(uint16_t port);
extern uint16_t b0_in16(uint16_t port);
extern void     b0_out8(uint16_t port, uint8_t val);
extern void     b0_out16(uint16_t port, uint16_t val);

/* Stack, Call, String, Interrupt & 80287 FPU Helpers */
extern void     b0_push(b0_cpu_t *cpu, uint16_t val);
extern uint16_t b0_pop(b0_cpu_t *cpu);
extern void     b0_pusha(b0_cpu_t *cpu);
extern void     b0_popa(b0_cpu_t *cpu);
extern void     b0_far_call(b0_cpu_t *cpu, uint16_t seg, uint16_t off);
extern void     b0_near_call(b0_cpu_t *cpu, uint16_t seg, uint16_t off);
extern void     b0_indirect_call(b0_cpu_t *cpu, uint32_t target);
extern void     b0_indirect_jmp(b0_cpu_t *cpu, uint32_t target);
extern void     b0_tail_jump(b0_cpu_t *cpu, uint16_t seg, uint16_t off);
extern void     b0_sw_int(b0_cpu_t *cpu, uint8_t vec);
extern void     b0_str_op(b0_cpu_t *cpu, const char *op);
extern void     b0_fpu_op(b0_cpu_t *cpu, const char *op);
extern void     b0_misc_op(b0_cpu_t *cpu, const char *op);

/* 8/16-bit ALU & Shift Helpers (update cpu->flags accurately) */
extern uint8_t  b0_add8(b0_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t b0_add16(b0_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  b0_adc8(b0_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t b0_adc16(b0_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  b0_sub8(b0_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t b0_sub16(b0_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  b0_sbb8(b0_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t b0_sbb16(b0_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  b0_and8(b0_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t b0_and16(b0_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  b0_or8(b0_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t b0_or16(b0_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  b0_xor8(b0_cpu_t *c, uint8_t a, uint8_t b);
extern uint16_t b0_xor16(b0_cpu_t *c, uint16_t a, uint16_t b);
extern uint8_t  b0_inc8(b0_cpu_t *c, uint8_t a);
extern uint16_t b0_inc16(b0_cpu_t *c, uint16_t a);
extern uint8_t  b0_dec8(b0_cpu_t *c, uint8_t a);
extern uint16_t b0_dec16(b0_cpu_t *c, uint16_t a);
extern uint8_t  b0_neg8(b0_cpu_t *c, uint8_t a);
extern uint16_t b0_neg16(b0_cpu_t *c, uint16_t a);
extern uint8_t  b0_not8(b0_cpu_t *c, uint8_t a);
extern uint16_t b0_not16(b0_cpu_t *c, uint16_t a);
extern uint8_t  b0_shl8(b0_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t b0_shl16(b0_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  b0_shr8(b0_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t b0_shr16(b0_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  b0_sar8(b0_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t b0_sar16(b0_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  b0_rol8(b0_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t b0_rol16(b0_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  b0_ror8(b0_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t b0_ror16(b0_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  b0_rcl8(b0_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t b0_rcl16(b0_cpu_t *c, uint16_t a, uint8_t n);
extern uint8_t  b0_rcr8(b0_cpu_t *c, uint8_t a, uint8_t n);
extern uint16_t b0_rcr16(b0_cpu_t *c, uint16_t a, uint8_t n);
extern void     b0_mul8(b0_cpu_t *c, uint8_t v);
extern void     b0_mul16(b0_cpu_t *c, uint16_t v);
extern void     b0_imul8(b0_cpu_t *c, uint8_t v);
extern void     b0_imul16(b0_cpu_t *c, uint16_t v);
extern void     b0_div8(b0_cpu_t *c, uint8_t v);
extern void     b0_div16(b0_cpu_t *c, uint16_t v);
extern void     b0_idiv8(b0_cpu_t *c, uint8_t v);
extern void     b0_idiv16(b0_cpu_t *c, uint16_t v);

#endif /* TEK11801_EXP_BANK0_INTERNAL_H */
