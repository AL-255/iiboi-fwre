/**
 * @file tbc_internal.h
 * @brief Shared 80186 Real-Mode Decompilation Helpers & Function Declarations
 */
#ifndef TBC_INTERNAL_H
#define TBC_INTERNAL_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "hw_regs.h"

typedef uintptr_t (*tbc_fn_t)();

/* 16-bit / 32-bit byte and word lane extractors & mutators (works on scalars, ptrs, arrays) */
#define TBC_LO8(x)          (*(uint8_t *)((uint8_t *)&(x) + 0))
#define TBC_HI8(x)          (*(uint8_t *)((uint8_t *)&(x) + 1))
#define TBC_LO16(x)         (*(uint16_t *)((uint8_t *)&(x) + 0))
#define TBC_HI16(x)         (*(uint16_t *)((uint8_t *)&(x) + 2))

/* Intel 80186 register-pair & ALU flag helpers */
#define CONCAT11(hi, lo)    ((uint16_t)((((uintptr_t)(hi) & 0xFFU) << 8) | ((uintptr_t)(lo) & 0xFFU)))
#define CONCAT22(hi, lo)    ((uint32_t)((((uintptr_t)(hi) & 0xFFFFUL) << 16) | ((uintptr_t)(lo) & 0xFFFFUL)))
#define CARRY2(a, b)        (((uint32_t)(uint16_t)(uintptr_t)(a) + (uint32_t)(uint16_t)(uintptr_t)(b)) > 0xFFFFUL)
#define SCARRY1(a, b)       (((int)(int8_t)(uintptr_t)(a) + (int)(int8_t)(uintptr_t)(b)) < -128 || ((int)(int8_t)(uintptr_t)(a) + (int)(int8_t)(uintptr_t)(b)) > 127)
#define SCARRY2(a, b)       (((int32_t)(int16_t)(uintptr_t)(a) + (int32_t)(int16_t)(uintptr_t)(b)) < -32768L || ((int32_t)(int16_t)(uintptr_t)(a) + (int32_t)(int16_t)(uintptr_t)(b)) > 32767L)
#define SBORROW1(a, b)      (((int)(int8_t)(uintptr_t)(a) - (int)(int8_t)(uintptr_t)(b)) < -128 || ((int)(int8_t)(uintptr_t)(a) - (int)(int8_t)(uintptr_t)(b)) > 127)
#define SBORROW2(a, b)      (((int32_t)(int16_t)(uintptr_t)(a) - (int32_t)(int16_t)(uintptr_t)(b)) < -32768L || ((int32_t)(int16_t)(uintptr_t)(a) - (int32_t)(int16_t)(uintptr_t)(b)) > 32767L)

/* 80186 CPU & I/O intrinsics */
extern uint16_t  TBC_IN(uint16_t port);
extern void      TBC_OUT(uint16_t port, uint16_t val);
extern uintptr_t TBC_SWI(uint8_t vec);
extern uintptr_t func_0x000c0e94(void);
extern uintptr_t tbc_ext_FUN_e000_0036(void);
extern void      TBC_HALT(void);
extern void      TBC_LOCK(void);
extern void      TBC_UNLOCK(void);
extern uintptr_t tbc_call(const void *fn, ...);

/* Suppress 16-bit Real-Mode to 64-bit host pointer-width & Ghidra style warnings */
#if defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wparentheses"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
#pragma GCC diagnostic ignored "-Wint-conversion"
#pragma GCC diagnostic ignored "-Wpointer-sign"
#pragma GCC diagnostic ignored "-Woverflow"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wincompatible-pointer-types"
#pragma GCC diagnostic ignored "-Wtautological-compare"
#endif

/* Referenced Data Symbols */
extern uint16_t DAT_0000_b980;
extern uint16_t _DAT_0000_bbe2;

/* Complete Function Prototypes (All 755 Ghidra-Discovered Functions) */
extern void tbc_rtos_cold_start(void); /* ASM: c000:0fb8 @ 0xC0FB8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1009(void); /* ASM: c000:1009 @ 0xC1009 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_00c8(void); /* ASM: c0f7:00c8 @ 0xC1038 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_00e7(void); /* ASM: c0f7:00e7 @ 0xC1057 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0170(void); /* ASM: c0f7:0170 @ 0xC10E0 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0191(void); /* ASM: c0f7:0191 @ 0xC1101 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_01d0(void); /* ASM: c0f7:01d0 @ 0xC1140 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_01f2(void); /* ASM: c0f7:01f2 @ 0xC1162 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_021f(void); /* ASM: c0f7:021f @ 0xC118F (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0254(void); /* ASM: c0f7:0254 @ 0xC11C4 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0258(void); /* ASM: c0f7:0258 @ 0xC11C8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_02a4(void); /* ASM: c0f7:02a4 @ 0xC1214 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_02d6(void); /* ASM: c0f7:02d6 @ 0xC1246 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_02fb(void); /* ASM: c0f7:02fb @ 0xC126B (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_030d(void); /* ASM: c0f7:030d @ 0xC127D (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_031b(void); /* ASM: c0f7:031b @ 0xC128B (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0344(void); /* ASM: c0f7:0344 @ 0xC12B4 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_036b(void); /* ASM: c0f7:036b @ 0xC12DB (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0386(void); /* ASM: c0f7:0386 @ 0xC12F6 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0395(void); /* ASM: c0f7:0395 @ 0xC1305 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_03b2(void); /* ASM: c0f7:03b2 @ 0xC1322 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_03d1(void); /* ASM: c0f7:03d1 @ 0xC1341 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_03e8(void); /* ASM: c0f7:03e8 @ 0xC1358 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0415(void); /* ASM: c0f7:0415 @ 0xC1385 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_043e(void); /* ASM: c0f7:043e @ 0xC13AE (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_048c(void); /* ASM: c0f7:048c @ 0xC13FC (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_04c4(void); /* ASM: c0f7:04c4 @ 0xC1434 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_04dc(void); /* ASM: c0f7:04dc @ 0xC144C (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_04e3(void); /* ASM: c0f7:04e3 @ 0xC1453 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_04ea(void); /* ASM: c0f7:04ea @ 0xC145A (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1538(void); /* ASM: c000:1538 @ 0xC1538 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_15aa(void); /* ASM: c000:15aa @ 0xC15AA (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_15d7(void); /* ASM: c000:15d7 @ 0xC15D7 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1618(void); /* ASM: c000:1618 @ 0xC1618 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_163d(void); /* ASM: c000:163d @ 0xC163D (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_16f2(void); /* ASM: c000:16f2 @ 0xC16F2 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_07ff(void); /* ASM: c0f7:07ff @ 0xC176F (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c0f7_0831(void); /* ASM: c0f7:0831 @ 0xC17A1 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_17cb(void); /* ASM: c000:17cb @ 0xC17CB (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_17e0(void); /* ASM: c000:17e0 @ 0xC17E0 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1801(void); /* ASM: c000:1801 @ 0xC1801 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1817(void); /* ASM: c000:1817 @ 0xC1817 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_182c(void); /* ASM: c000:182c @ 0xC182C (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1849(void); /* ASM: c000:1849 @ 0xC1849 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1856(void); /* ASM: c000:1856 @ 0xC1856 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1875(void); /* ASM: c000:1875 @ 0xC1875 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_188a(void); /* ASM: c000:188a @ 0xC188A (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_189e(void); /* ASM: c000:189e @ 0xC189E (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_18c3(void); /* ASM: c000:18c3 @ 0xC18C3 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_18d8(void); /* ASM: c000:18d8 @ 0xC18D8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_18ec(void); /* ASM: c000:18ec @ 0xC18EC (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1910(void); /* ASM: c000:1910 @ 0xC1910 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1928(void); /* ASM: c000:1928 @ 0xC1928 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_193d(void); /* ASM: c000:193d @ 0xC193D (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1951(void); /* ASM: c000:1951 @ 0xC1951 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1979(void); /* ASM: c000:1979 @ 0xC1979 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1980(void); /* ASM: c000:1980 @ 0xC1980 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_199d(void); /* ASM: c000:199d @ 0xC199D (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_19b2(void); /* ASM: c000:19b2 @ 0xC19B2 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_19c8(void); /* ASM: c000:19c8 @ 0xC19C8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_19e9(void); /* ASM: c000:19e9 @ 0xC19E9 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1a20(void); /* ASM: c000:1a20 @ 0xC1A20 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_c000_1a35(void); /* ASM: c000:1a35 @ 0xC1A35 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_oper_fw_prekernel(void); /* ASM: c000:5c19 @ 0xC5C19 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_oper_fw_app_init(void); /* ASM: c000:5c58 @ 0xC5C58 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_oper_ivt_pic_init(void); /* ASM: c000:a78c @ 0xCA78C (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_c000_a8b5(void); /* ASM: c000:a8b5 @ 0xCA8B5 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_c000_a8b7(void); /* ASM: c000:a8b7 @ 0xCA8B7 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_thunk_FUN_c000_a8be(void); /* ASM: c000:a8b9 @ 0xCA8B9 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_oper_debug_trap_handler(void); /* ASM: c000:a8be @ 0xCA8BE (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_01ce(void); /* ASM: ca77:01ce @ 0xCA93E (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0237(void); /* ASM: ca77:0237 @ 0xCA9A7 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_023f(void); /* ASM: ca77:023f @ 0xCA9AF (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0247(void); /* ASM: ca77:0247 @ 0xCA9B7 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_024f(void); /* ASM: ca77:024f @ 0xCA9BF (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0258(void); /* ASM: ca77:0258 @ 0xCA9C8 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0261(void); /* ASM: ca77:0261 @ 0xCA9D1 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_026a(void); /* ASM: ca77:026a @ 0xCA9DA (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0273(void); /* ASM: ca77:0273 @ 0xCA9E3 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_027c(void); /* ASM: ca77:027c @ 0xCA9EC (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0285(void); /* ASM: ca77:0285 @ 0xCA9F5 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_02a4(void); /* ASM: ca77:02a4 @ 0xCAA14 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0315(void); /* ASM: ca77:0315 @ 0xCAA85 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0391(void); /* ASM: ca77:0391 @ 0xCAB01 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_03b8(void); /* ASM: ca77:03b8 @ 0xCAB28 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_03e7(void); /* ASM: ca77:03e7 @ 0xCAB57 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_0400(void); /* ASM: ca77:0400 @ 0xCAB70 (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_FUN_ca77_041b(void); /* ASM: ca77:041b @ 0xCAB8B (re/tbc/disasm/isrs_ca77.asm) */
extern void tbc_oper_fw_stub(void); /* ASM: d000:fff0 @ 0xDFFF0 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_thunk_FUN_c000_a8be_dfff5(void); /* ASM: d000:fff5 @ 0xDFFF5 (re/tbc/disasm/rtos_c0f7.asm) */
extern void tbc_FUN_e000_42ee(void); /* ASM: e000:42ee @ 0xE42EE (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_FUN_e000_4315(void); /* ASM: e000:4315 @ 0xE4315 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_FUN_e000_43d1(void); /* ASM: e000:43d1 @ 0xE43D1 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_FUN_e000_43ea(void); /* ASM: e000:43ea @ 0xE43EA (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_rom_fletcher16_lane(void); /* ASM: e000:43ff @ 0xE43FF (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_sram_test_bus(void); /* ASM: e000:442c @ 0xE442C (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_sram_test_march(void); /* ASM: e000:44a4 @ 0xE44A4 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_FUN_f000_06b2(void); /* ASM: f000:06b2 @ 0xF06B2 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_FUN_f000_06b4(void); /* ASM: f000:06b4 @ 0xF06B4 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_boot_entry(void); /* ASM: ffc0:0000 @ 0xFFC00 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_warm_reentry_stub(void); /* ASM: f000:ffa0 @ 0xFFFA0 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_warm_reentry_vector(void); /* ASM: f000:ffe0 @ 0xFFFE0 (re/tbc/disasm/boot_ffc0.asm) */
extern void tbc_reset_vector(void); /* ASM: ffff:0000 @ 0xFFFF0 (re/tbc/disasm/boot_ffc0.asm) */
char * tbc_ic86_strlen_lower(uint16_t param_1,char *param_2);
void tbc_fn_c0c28(char *param_1,char *param_2);
int tbc_fn_c0c4a(uint8_t *param_1,uint8_t *param_2);
void tbc_fn_c0c82(uint16_t param_1,char *param_2,char *param_3);
void tbc_ic86_memcpy_lower(uint8_t *param_1,uint8_t *param_2,int param_3);
uint32_t tbc_fn_c0cd3(uint16_t param_1,int param_2);
uint32_t tbc_fn_c0ce2(uint16_t param_1,uint16_t param_2);
void tbc_fn_c0cf1(void);
int tbc_fn_c0d1b(int param_1,uint16_t param_2);
uint32_t tbc_fn_c0daa(uint16_t param_1,int param_2);
uint32_t tbc_fn_c0ddb(uint16_t param_1,uint16_t param_2);
void tbc_fn_c0dea(int param_1);
void tbc_fn_c0e03(int param_1);
uint32_t tbc_fn_c0e1c(uint16_t param_1,int param_2);
void tbc_fn_c0e2b(void);
uint32_t tbc_fn_c0e3c(uint16_t param_1,uint16_t param_2);
uint32_t tbc_fn_c0e65(uint16_t param_1,uint16_t param_2,uint16_t param_3);
uint32_t tbc_fn_c0e8e(void);
void tbc_fn_c0f10(int param_1);
int tbc_fn_c0f29(void);
int tbc_fn_c0f3e(void);
int tbc_fn_c0f53(void);
void tbc_fn_c5ba9(int *param_1);
uint32_t tbc_fn_eade2(uint16_t param_1,int param_2);
uint32_t tbc_fn_eadf1(uint16_t param_1,uint16_t param_2);
void tbc_fn_eae00(void);
void tbc_fn_eae23(void);
int tbc_fn_eae2a(int param_1,uint16_t param_2);
uint32_t tbc_fn_eae74(uint16_t param_1,int param_2);
uint32_t tbc_fn_eaea5(uint16_t param_1,uint16_t param_2);
void tbc_fn_eaeb4(int param_1);
void tbc_fn_eaecd(int param_1);
uint32_t tbc_fn_eaee6(uint16_t param_1,int param_2);
void tbc_fn_eaef5(void);
uint32_t tbc_fn_eaf06(uint16_t param_1,uint16_t param_2);
uint32_t tbc_fn_eaf2f(uint16_t param_1,uint16_t param_2);
uint32_t tbc_fn_eaf58(void);
uint32_t tbc_fn_eaf5e(void);
void tbc_fn_eafda(int param_1);
void tbc_fn_eaff3(uint16_t param_1,uint16_t param_2);
void tbc_fn_eb01e(void);
void tbc_fn_eb072(void);
void tbc_fn_eb098(void);
void tbc_fn_eb0e8(void);
void tbc_fn_eb106(void);
void tbc_fn_eb1b3(void);
void tbc_fn_eb1d8(void);
void tbc_fn_eb209(void);
uint16_t tbc_fn_eb227(void);
uint32_t tbc_fn_eb3a6(void);
uint16_t tbc_fn_eb3c6(void);
uint8_t tbc_fn_eb42c(void);
uint8_t tbc_fn_eb44d(void);
uint8_t tbc_fn_eb456(void);
uint8_t tbc_fn_eb45c(void);
uint32_t tbc_fn_eb460(void);
void tbc_fn_eb482(void);
void tbc_fn_eb49a(void);
void tbc_fn_eb4e5(void);
void tbc_fn_eb507(void);
void tbc_fn_eb525(void);
void tbc_fn_eb669(void);
void tbc_fn_eb69a(void);
void tbc_fn_eb6c1(void);
uint32_t tbc_fn_eb6e6(void);
void tbc_fn_eb759(void);
uint32_t tbc_fn_eb774(void);
void tbc_fn_eb7f9(void);
void tbc_fn_eb820(uint8_t param_1);
uint8_t tbc_fn_eb8af(void);
void tbc_fn_eb90d(void);
void tbc_fn_eb9f1(void);
void tbc_rom_copy_init_data_upper(int *param_1);
void tbc_fn_f075c(void);
void tbc_fn_f077a(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4);
void tbc_pipeline_shift_24bit(uint16_t *param_1,int param_2,uint16_t *param_3);
void tbc_fn_f07eb(uint16_t *param_1,int param_2,uint16_t *param_3);
uint16_t tbc_cal_vco_fine_converge(void);
void tbc_fn_c2089(void);
void tbc_fn_c20a7(void);
uint16_t tbc_cal_ramp_linearity_sweep(int param_1,int param_2,uint16_t param_3);
int tbc_fn_c2747(uint16_t param_1,uint16_t param_2,int param_3,int param_4);
uint32_t tbc_fn_c2867(uint16_t param_1,uint16_t param_2,uint16_t param_3);
uint16_t tbc_fn_c28bd(uint16_t param_1,int param_2);
uint16_t tbc_fn_c29a5(int param_1);
void tbc_fn_c2a0d(uint16_t param_1);
void tbc_fn_c2ac0(int param_1);
uint16_t tbc_ipc_op_22_c2a0_c2b83(uint32_t param_1);
void tbc_fn_c2c9f(int param_1);
void tbc_fn_c2d34(void);
void tbc_fn_c2e85(uint32_t param_1,uint32_t param_2,uint32_t param_3);
uint16_t tbc_fn_c2f91(uint16_t param_1,int param_2);
uint32_t tbc_timebase_program_and_gate(uint8_t param_1,int param_2,uint16_t param_3,uint8_t param_4,uint16_t param_5);
uint32_t tbc_fn_c3289(uint8_t param_1);
void tbc_fn_c33fd(void);
uint16_t tbc_fn_c35b3(uint16_t param_1);
void tbc_fn_c365e(void);
void tbc_fn_c36f3(uint16_t param_1);
void tbc_timebase_bg_calibration(uint16_t param_1);
void tbc_fn_c3e02(void);
uint16_t tbc_fn_c3f29(void);
void tbc_fn_c4084(void);
void tbc_fn_c40d0(void);
void tbc_fn_c4163(void);
uint16_t tbc_fn_c4227(int param_1);
void tbc_fn_c457b(void);
void tbc_fn_c4651(int *param_1);
void tbc_fn_c4692(int *param_1);
void tbc_fn_c46d4(uint16_t param_1,int param_2);
void tbc_fn_c48c0(void);
void tbc_fn_c49f7(void);
void tbc_fn_c4c7b(int param_1);
void tbc_fn_c4ca0(void);
void tbc_fn_c4d32(int param_1);
void tbc_fn_c4f34(void);
uint16_t tbc_fn_c5019(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4);
void tbc_fn_c50ce(int param_1);
void tbc_fn_c522f(uint16_t param_1,uint16_t param_2,int param_3);
int tbc_fn_c529e(void);
int tbc_fn_c52c4(void);
int tbc_fn_c5325(int param_1,int param_2,int param_3);
int tbc_fn_c537d(int param_1);
void tbc_fn_c5391(void);
uint16_t tbc_fn_c5435(uint16_t param_1);
int tbc_fn_c54b1(int param_1);
void tbc_fn_c54fa(int param_1,uint16_t param_2);
uint16_t tbc_fn_c5581(uint16_t param_1);
uint16_t tbc_fn_c5624(uint16_t param_1);
void tbc_fn_c56cf(void);
void tbc_fn_c5a61(uint16_t param_1,uint16_t param_2);
void tbc_fn_c5af5(void);
uint16_t tbc_fn_c5cc6(void);
int tbc_fn_c5ccc(void);
int tbc_fn_c5d99(void);
void tbc_fn_c5ef2(void);
void tbc_fn_c600a(uint16_t param_1,uint16_t param_2,int param_3,uint16_t param_4);
uint16_t tbc_fn_c6042(void);
void tbc_fn_c6073(void);
void tbc_fn_c611a(uint16_t param_1,uint16_t param_2,int param_3,int param_4);
uint32_t tbc_fn_c62ac(uint16_t param_1);
void tbc_fn_c6345(int param_1);
void tbc_fn_c6366(void);
int tbc_acq_channel_sweep_loop(void);
void tbc_fn_c664f(void);
int tbc_fn_c665c(int param_1,uint16_t *param_2,uint16_t param_3);
int tbc_fn_c66c2(void);
void tbc_fn_c6820(void);
void tbc_fn_c684e(uint16_t param_1);
void tbc_fn_c686d(uint16_t param_1);
void tbc_fn_c688a(uint16_t *param_1,uint16_t param_2,int param_3);
void tbc_fn_c68a3(uint16_t *param_1,uint16_t *param_2,int param_3);
void tbc_fn_c68c2(uint8_t *param_1,uint16_t param_2,uint16_t *param_3,uint16_t *param_4,uint16_t *param_5);
uint16_t tbc_fn_c6a04(uint8_t *param_1,uint16_t param_2,uint16_t *param_3);
uint16_t tbc_fn_c6ad0(uint8_t *param_1,int param_2,int param_3,uint16_t *param_4);
uint32_t tbc_fn_c6b41(uint8_t *param_1,uint16_t param_2,uint16_t *param_3,uint16_t param_4,int param_5, int param_6,uint16_t param_7,uint16_t param_8,int param_9);
uint32_t tbc_fn_c6b9b(int *param_1,uint16_t param_2,uint16_t *param_3,uint16_t param_4,int param_5, int param_6,uint16_t param_7,uint16_t param_8,int param_9);
void tbc_fn_c6bee(int param_1,uint8_t *param_2,uint16_t param_3,int param_4,uint16_t param_5, uint16_t param_6);
void tbc_fn_c6cba(uint32_t param_1);
void tbc_fn_c6d2b(uint32_t param_1);
void tbc_fn_c6f86(void);
void tbc_fn_c701b(void);
int tbc_fn_c708f(void);
int tbc_fn_c70a7(void);
void tbc_fn_c70f7(int param_1,uint32_t param_2);
uint16_t tbc_fn_c721a(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5,uint16_t param_6);
void tbc_fn_c724b(int *param_1,uint16_t param_2,uint16_t param_3,int param_4,uint16_t param_5,uint16_t param_6, int param_7);
void tbc_fn_c7272(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4);
void tbc_fn_c7290(int *param_1,uint16_t param_2,uint16_t param_3,int param_4,uint16_t param_5,uint16_t param_6, int param_7);
void tbc_fn_c72b7(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4);
uint32_t tbc_fn_c72d5(uint16_t param_1,uint16_t param_2);
void tbc_fn_c7309(int param_1,char param_2,uint16_t param_3,uint16_t param_4);
void tbc_fn_c7376(uint16_t *param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5);
uint32_t tbc_fn_c739f(uint16_t param_1,uint16_t param_2,uint16_t param_3);
uint32_t tbc_fn_c73b9(uint16_t param_1,uint16_t param_2,uint16_t param_3);
void tbc_fn_c740e(uint16_t *param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,int param_5);
void tbc_fn_c743b(uint16_t *param_1,uint16_t param_2,uint16_t param_3,int param_4,uint16_t param_5);
void tbc_fn_c746d(int *param_1);
uint16_t tbc_fn_c7494(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t param_5);
void tbc_fn_c74d4(uint8_t *param_1,uint32_t param_2);
void tbc_fn_c7514(void);
void tbc_fn_c7537(void);
bool tbc_fn_c756c(void);
void tbc_fn_c75f2(void);
void tbc_fn_c774a(uint32_t param_1,int param_2);
void tbc_fn_c7913(uint32_t param_1);
void tbc_fn_c7935(uint16_t param_1);
int tbc_fn_c794d(int param_1,int param_2,int param_3);
void tbc_fn_c7a6a(void);
void tbc_fn_c7ade(void);
void tbc_fn_c7b1b(void);
uint16_t tbc_fn_c7b6b(void);
void tbc_fn_c7cb0(void);
void tbc_fn_c7e81(uint32_t param_1,int param_2);
void tbc_fn_c7ede(uint32_t param_1,int param_2);
void tbc_fn_c7f10(uint32_t param_1,int param_2);
void tbc_fn_c7f42(int param_1);
void tbc_fn_c7f64(int param_1);
void tbc_fn_c7f86(int param_1);
void tbc_fn_c7fa8(uint32_t param_1,uint16_t param_2);
void tbc_fn_c816b(void);
void tbc_fn_c8338(void);
void tbc_fn_c837e(uint32_t param_1,char *param_2);
void tbc_fn_c8587(uint16_t param_1,uint32_t param_2,uint16_t param_3);
uint16_t tbc_fn_c8673(uint32_t param_1,uint16_t param_2,uint32_t param_3,uint16_t param_4, uint32_t param_5);
uint16_t tbc_fn_c8859(uint16_t param_1,uint32_t param_2,uint16_t param_3);
void tbc_fn_c892c(void);
void tbc_fn_c8a66(uint32_t param_1,uint16_t param_2);
void tbc_fn_c8ac0(void);
void tbc_fn_c8c1f(uint32_t param_1,char *param_2);
void tbc_fn_c8e4f(uint16_t param_1,uint32_t param_2,uint16_t param_3);
uint8_t tbc_fn_c8ec0(uint16_t param_1,uint16_t param_2,int *param_3,uint16_t param_4);
void tbc_fn_c8fac(uint32_t param_1,uint16_t param_2,int param_3);
void tbc_fn_c9172(void);
void tbc_fn_c9190(int param_1,int param_2,int param_3,uint16_t param_4,uint16_t param_5);
void tbc_fn_c91fd(int param_1,int param_2);
uint16_t tbc_fn_c927a(uint16_t param_1,uint16_t *param_2,uint16_t *param_3);
void tbc_fn_c93ad(uint16_t param_1,uint32_t param_2,uint32_t param_3);
void tbc_fn_c9522(void);
int tbc_fn_c955c(int param_1);
void tbc_fn_c95a7(uint16_t param_1,uint32_t param_2);
uint16_t tbc_fn_c997f(uint16_t param_1,uint16_t param_2,int param_3,int param_4,uint16_t *param_5);
uint16_t tbc_fn_c9aed(uint16_t param_1);
int tbc_fn_c9b17(uint16_t param_1,uint16_t *param_2);
uint16_t tbc_fn_c9b84(uint16_t param_1);
int tbc_fn_c9be5(int param_1);
void tbc_fn_c9c00(void);
uint16_t tbc_fn_c9c2b(uint16_t param_1);
uint16_t tbc_fn_c9d28(int param_1,int param_2,int param_3);
uint16_t tbc_fn_c9da1(int param_1);
void tbc_fn_c9e0a(int param_1);
void tbc_fn_c9e33(int param_1);
void tbc_fn_c9e5c(int param_1);
void tbc_fn_c9e84(void);
void tbc_fn_c9e94(void);
void tbc_fn_c9eb8(uint16_t param_1,uint16_t *param_2);
void tbc_fn_c9fd8(int param_1);
uint16_t tbc_fn_ca022(int *param_1,uint16_t param_2,int *param_3);
uint16_t tbc_exec_ipc_poll_and_apply(int param_1);
void tbc_main_task_ca14c(void);
void tbc_fn_ca45d(void);
void tbc_fn_ca4e8(void);
void tbc_fn_ca61f(void);
void tbc_fn_ca650(void);
void tbc_fn_ca68e(void);
void tbc_fn_ca6a0(void);
void tbc_fn_ca6b2(void);
void tbc_fn_ca6cd(void);
void tbc_fn_ca6e9(void);
void tbc_fn_ca708(int param_1);
void tbc_fn_ca74c(void);
int tbc_fn_cabb0(void);
uint32_t tbc_fn_cabce(uint16_t param_1,int param_2);
int tbc_fn_cabe9(int param_1,int param_2,int param_3);
void tbc_fn_cac05(void);
uint16_t tbc_fn_caf03(void);
void tbc_fn_cb1a1(int param_1);
void tbc_fn_cb3fa(void);
void tbc_fn_cb697(void);
void tbc_mcu_shm_init_banks(uint32_t param_1);
void tbc_fn_cba6b(uint32_t param_1,uint16_t param_2,int *param_3,int *param_4);
void tbc_fn_cbc80(void);
void tbc_fn_cbec5(uint8_t *param_1,uint16_t param_2,uint16_t param_3);
void tbc_fn_cc01f(int param_1);
void tbc_fn_cc083(uint16_t param_1,uint16_t param_2);
void tbc_fn_cc1b5(int param_1,int *param_2,int *param_3);
void tbc_fn_cc213(int param_1,int param_2,int param_3);
uint16_t tbc_fn_cc31b(int param_1);
void tbc_fn_cc3a1(uint8_t *param_1,int param_2,uint16_t *param_3,uint16_t *param_4);
void tbc_fn_cc3fd(void);
int tbc_fn_cc4da(void);
void tbc_fn_cc62c(int param_1);
void tbc_fn_cc6af(int param_1,uint32_t param_2);
void tbc_fn_cc71a(uint16_t param_1,int param_2,uint16_t param_3,uint16_t *param_4,uint16_t *param_5);
void tbc_fn_cc760(void);
void tbc_fn_cc7b6(uint16_t param_1,int param_2,uint16_t param_3,uint16_t *param_4,uint16_t *param_5);
uint16_t tbc_fn_cc84e(int param_1,uint16_t param_2,int param_3);
uint16_t tbc_fn_cc8e1(int param_1,uint16_t param_2,int param_3);
void tbc_fn_cc975(uint16_t param_1,int param_2,int param_3);
int tbc_fn_cc9ae(int param_1);
int tbc_fn_cc9d3(uint32_t param_1,int param_2,int *param_3);
uint16_t tbc_ipc_op_2f_d10f_d10fb(uint16_t param_1,uint32_t param_2);
void tbc_fn_d1644(void);
uint16_t tbc_fn_d167b(int param_1);
void tbc_fn_d16bd(int param_1);
uint16_t tbc_fn_d16db(int param_1,uint16_t param_2);
void tbc_fn_d1777(void);
uint16_t tbc_ipc_op_30_d19f_d19f7(uint16_t param_1,uint32_t param_2);
uint16_t tbc_ipc_op_68_d19f_d1e95(uint16_t param_1,uint32_t param_2);
uint16_t tbc_fn_d1f9c(uint16_t param_1,uint16_t param_2,uint16_t param_3);
void tbc_fn_d2292(uint16_t param_1);
void tbc_fn_d238d(uint16_t *param_1,uint16_t *param_2);
void tbc_fn_d2406(int param_1,int param_2,uint16_t *param_3,uint16_t *param_4);
void tbc_fn_d248a(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4, uint16_t param_5,uint16_t param_6);
bool tbc_fn_d24e8(void);
void tbc_fn_d252b(uint32_t param_1);
void tbc_fn_d2583(void);
uint16_t tbc_fn_d25d9(void);
uint16_t tbc_fn_d27f7(uint16_t param_1,uint32_t param_2,char *param_3);
uint16_t tbc_fn_d337f(void);
uint16_t tbc_fn_d34f0(void);
int tbc_fn_d35ac(int param_1);
int tbc_fn_d35d3(int param_1);
uint16_t tbc_ipc_op_21_d363_d3631(uint32_t param_1);
void tbc_fn_d37f3(uint16_t param_1,uint16_t param_2,char *param_3);
void tbc_mcu_bank_sync_task(void);
void tbc_fn_d38e6(void);
void tbc_fn_d39dc(int param_1);
void tbc_fn_d3aa0(uint16_t param_1);
void tbc_fn_d3ad7(uint16_t param_1);
void tbc_fn_d3ae7(void);
void tbc_fn_d3aef(uint16_t param_1,uint32_t param_2);
void tbc_fn_d3bf2(uint16_t param_1);
void tbc_fn_d3c52(void);
void tbc_fn_d3c7e(void);
void tbc_fn_d3c93(void);
void tbc_fn_d3ca8(uint16_t param_1,uint32_t param_2);
void tbc_fn_d3d7a(uint16_t param_1,uint32_t param_2);
void tbc_fn_d3dac(void);
void tbc_fn_d3db7(void);
void tbc_fn_d3e52(void);
void tbc_fn_d3e5f(void);
void tbc_fn_d3e70(void);
void tbc_fn_d3ec6(void);
void tbc_fn_d3efb(uint16_t param_1);
uint16_t tbc_fn_d3f19(uint16_t param_1,int param_2);
void tbc_fn_d3f4b(uint16_t param_1);
void tbc_fn_d3f72(uint16_t param_1);
void tbc_fn_d3f99(uint16_t param_1);
void tbc_fn_d3fc0(int param_1,uint16_t param_2);
void tbc_fn_d400b(uint16_t param_1);
void tbc_fn_d4028(uint16_t param_1);
void tbc_fn_d4045(void);
void tbc_fn_d405c(void);
int tbc_fn_d408e(uint16_t param_1);
void tbc_fn_d40c5(int param_1);
void tbc_fn_d411e(int param_1);
void tbc_fn_d4189(uint16_t param_1);
void tbc_fn_d41a6(uint16_t param_1);
void tbc_fn_d41c9(uint16_t param_1);
void tbc_fn_d41f0(uint16_t param_1);
void tbc_fn_d4217(uint16_t param_1);
void tbc_fn_d423e(uint16_t param_1);
void tbc_fn_d426b(uint16_t param_1);
void tbc_fn_d4292(uint16_t param_1);
void tbc_fn_d42b9(uint16_t param_1);
uint16_t tbc_fn_d42e0(int param_1);
void tbc_fn_d4338(uint16_t param_1);
void tbc_fn_d435f(uint16_t param_1);
void tbc_exec_ipc_arm_rx_dma(void);
void tbc_exec_ipc_send_msg(int param_1,int *param_2);
void tbc_fn_cb82d(void);
void tbc_fn_cb891(void);
void tbc_fn_cb8b1(void);
uint16_t tbc_exec_ipc_dispatch_one(void);
void tbc_fn_d08f7(void);
void tbc_exec_ipc_init_table(void);
void tbc_diag_exec_send(uint16_t *param_1,uint16_t param_2);
void tbc_fn_e60fa(void);
void tbc_diag_exec_recv(uint16_t *param_1,uint16_t param_2);
uint16_t tbc_fn_e62b0(void);
void tbc_fn_e62b9(void);
void tbc_fn_e67de(void);
void tbc_fn_e6d1d(void);
void tbc_diag_exec_init(uint16_t param_1);
uint16_t tbc_ipc_op_1e_ccc0_ccc0d(void);
uint16_t tbc_ipc_op_15_ccc0_ccc31(uint32_t param_1);
uint16_t tbc_ipc_op_16_ccc0_ccc7f(uint32_t param_1);
uint16_t tbc_fn_cccc9(void);
uint16_t tbc_ipc_op_1d_ccc0_ccda4(uint32_t param_1);
void tbc_fn_cce57(char param_1,uint16_t param_2,uint16_t param_3,char param_4);
void tbc_fn_ccf35(uint16_t param_1);
void tbc_fn_ccf65(uint16_t param_1);
uint16_t tbc_ipc_op_1f_ccc0_ccf8e(uint32_t param_1);
uint16_t tbc_ipc_op_20_ccc0_ccfa9(uint32_t param_1);
uint16_t tbc_ipc_op_44_ccfc_ccfc5(uint16_t param_1,uint32_t param_2);
uint16_t tbc_ipc_op_45_ccfc_ccfe8(uint32_t param_1);
uint16_t tbc_ipc_op_49_cd00_cd00b(uint32_t param_1);
uint16_t tbc_ipc_op_4e_cd00_cd2b9(uint32_t param_1);
void tbc_fn_cd2d0(uint16_t param_1);
uint16_t tbc_ipc_op_4a_cd00_cd339(void);
uint16_t tbc_ipc_op_4b_cd00_cd34f(void);
uint16_t tbc_ipc_op_4c_cd00_cd365(uint32_t param_1);
bool tbc_ipc_op_4d_cd00_cd3c9(uint32_t param_1);
bool tbc_ipc_op_52_cd00_cd42d(uint32_t param_1);
bool tbc_ipc_op_4f_cd00_cd491(uint32_t param_1);
bool tbc_ipc_op_51_cd00_cd4dd(uint32_t param_1);
void tbc_fn_cd529(void);
uint16_t tbc_ipc_op_50_cd00_cd551(uint32_t param_1);
void tbc_fn_cd57f(void);
uint16_t tbc_ipc_op_01_cd5a_cd5ab(void);
uint16_t tbc_ipc_op_04_cd5a_cd61a(void);
uint16_t tbc_ipc_op_02_cd5a_cd67e(void);
uint16_t tbc_fn_cd6d8(void);
uint16_t tbc_ipc_op_03_cd5a_cd6df(uint32_t param_1);
uint16_t tbc_ipc_op_05_cd5a_cd736(uint32_t param_1);
void tbc_ipc_op_41_cd77_cd77f(uint16_t param_1,uint32_t param_2);
void tbc_ipc_op_42_cd77_cd79a(uint32_t param_1);
uint16_t tbc_fn_cd7b6(uint16_t param_1,uint16_t param_2);
void tbc_fn_cd823(void);
uint16_t tbc_ipc_op_58_cd94_cd94f(uint16_t param_1,uint32_t param_2);
uint16_t tbc_ipc_op_5e_cd94_cd964(uint32_t param_1);
uint16_t tbc_ipc_op_5f_cd94_cd996(uint32_t param_1);
uint16_t tbc_ipc_op_60_cd94_cd9f0(uint32_t param_1);
uint16_t tbc_ipc_op_62_cd94_cda48(uint32_t param_1);
uint16_t tbc_ipc_op_63_cd94_cda70(uint32_t param_1);
uint16_t tbc_ipc_op_64_cd94_cdab7(uint32_t param_1);
uint16_t tbc_ipc_op_61_cd94_cdb3e(uint32_t param_1);
uint16_t tbc_ipc_op_65_cd94_cdb75(uint16_t param_1,uint32_t param_2);
uint16_t tbc_ipc_op_66_cd94_cdbe4(uint16_t param_1,uint32_t param_2);
int tbc_fn_cdc6d(int param_1,uint16_t param_2,int param_3);
uint16_t tbc_fn_cdd18(int param_1,uint32_t param_2);
uint16_t tbc_ipc_op_67_cd94_cddf2(uint32_t param_1);
uint16_t tbc_ipc_op_69_cd94_cde3a(uint32_t param_1);
uint16_t tbc_fn_cde6a(uint16_t param_1);
uint32_t tbc_fn_cde81(uint16_t param_1,int param_2);
uint16_t tbc_ipc_op_06_cdf4_cdf43(uint32_t param_1);
uint16_t tbc_ipc_op_07_cdf4_cdf73(uint32_t param_1);
uint16_t tbc_ipc_op_09_cdf4_cdfa1(uint32_t param_1);
uint16_t tbc_ipc_op_6a_cdf4_cdff4(uint32_t param_1);
uint16_t tbc_ipc_op_0a_cdf4_ce048(uint32_t param_1);
uint16_t tbc_ipc_op_0b_cdf4_ce0d0(uint32_t param_1);
uint16_t tbc_ipc_op_0d_cdf4_ce158(uint32_t param_1);
uint16_t tbc_ipc_op_0c_cdf4_ce1e0(uint32_t param_1);
uint16_t tbc_ipc_op_0e_cdf4_ce297(uint32_t param_1);
uint16_t tbc_ipc_op_0f_cdf4_ce2f6(uint32_t param_1);
void tbc_fn_ce355(uint32_t param_1);
void tbc_fn_ce382(uint32_t param_1);
uint16_t tbc_ipc_op_10_cdf4_ce3f1(uint32_t param_1);
uint16_t tbc_ipc_op_11_cdf4_ce460(uint32_t param_1);
uint16_t tbc_ipc_op_12_cdf4_ce4e8(uint32_t param_1);
uint16_t tbc_ipc_op_13_cdf4_ce539(uint32_t param_1);
uint16_t tbc_ipc_op_14_cdf4_ce55a(uint32_t param_1);
uint16_t tbc_ipc_op_08_ce59_ce59d(uint16_t param_1,uint32_t param_2);
uint16_t tbc_fn_ce60b(void);
uint16_t tbc_ipc_op_1b_ce59_ce62f(uint32_t param_1);
uint16_t tbc_fn_ce71c(int param_1,uint32_t param_2,uint32_t param_3,int param_4);
uint16_t tbc_ipc_op_1c_ce82_ce825(uint16_t param_1,uint32_t param_2);
uint16_t tbc_ipc_op_48_ce82_ce8bc(uint32_t param_1);
uint16_t tbc_ipc_op_46_ce82_ce922(uint32_t param_1);
uint16_t tbc_ipc_op_47_ce82_ce976(uint32_t param_1);
void tbc_fn_ce9d8(int param_1);
void tbc_fn_cea29(void);
uint16_t tbc_ipc_op_23_ceaa_ceaa3(uint16_t param_1,uint32_t param_2);
uint16_t tbc_fn_ceaaa(void);
uint16_t tbc_ipc_op_6b_ceaa_ceac0(uint32_t param_1);
uint16_t tbc_ipc_op_25_ceaa_ceb00(uint32_t param_1);
uint16_t tbc_ipc_op_29_ceaa_ceb1d(uint32_t param_1);
uint16_t tbc_ipc_op_27_ceaa_ceb3a(void);
uint16_t tbc_ipc_op_28_ceaa_ceb50(void);
uint16_t tbc_ipc_op_33_ceaa_ceb66(uint32_t param_1);
uint16_t tbc_ipc_op_34_ceaa_ceb94(uint32_t param_1);
uint16_t tbc_ipc_op_35_ceaa_cebc2(uint32_t param_1);
uint16_t tbc_ipc_op_36_ceaa_cebf2(uint32_t param_1);
uint16_t tbc_ipc_op_37_ceaa_cec22(uint32_t param_1);
uint16_t tbc_ipc_op_38_ceaa_cec52(uint32_t param_1);
uint16_t tbc_ipc_op_39_ceaa_cec82(uint32_t param_1);
uint16_t tbc_ipc_op_3a_ceaa_cecb2(uint32_t param_1);
uint16_t tbc_ipc_op_3b_ceaa_cecde(uint32_t param_1);
uint16_t tbc_ipc_op_43_ceaa_ced0a(uint32_t param_1);
uint16_t tbc_ipc_op_3c_ceaa_ced38(uint32_t param_1);
uint16_t tbc_ipc_op_40_ceaa_ced59(uint32_t param_1);
void tbc_ipc_op_3e_ceaa_ced76(uint32_t param_1);
void tbc_ipc_op_3f_ceaa_ced91(uint32_t param_1);
uint16_t tbc_fn_cedac(int param_1,uint16_t param_2,int param_3);
uint16_t tbc_ipc_op_24_cee1_cee11(uint16_t param_1,uint32_t param_2);
void tbc_fn_cf06f(uint32_t param_1,uint16_t param_2,uint32_t param_3);
uint16_t tbc_ipc_op_2a_cee1_cf0dd(uint16_t param_1,uint32_t param_2);
uint16_t tbc_fn_cf19a(void);
uint16_t tbc_fn_cf3d9(void);
void tbc_fn_cf5a0(uint32_t param_1,uint16_t param_2);
int tbc_fn_cf5fa(uint32_t param_1,uint16_t param_2,int param_3,uint32_t param_4);
void tbc_fn_cf648(uint16_t param_1,uint16_t param_2,uint16_t *param_3,uint16_t *param_4);
uint16_t tbc_ipc_op_26_cee1_cf743(uint16_t param_1,uint32_t param_2);
uint16_t tbc_ipc_op_3d_cee1_cfa08(uint16_t param_1,uint32_t param_2);
int tbc_fn_cfd3c(uint32_t param_1);
uint16_t tbc_fn_cfdd9(uint32_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4);
void tbc_fn_cfea0(uint16_t param_1,uint16_t param_2,uint8_t *param_3);
void tbc_fn_cff65(uint16_t param_1,uint16_t param_2,uint8_t *param_3);
void tbc_fn_cffe3(uint16_t param_1,uint16_t param_2,uint16_t param_3);
void tbc_fn_d001e(uint16_t param_1);
uint16_t tbc_fn_d0045(int param_1,int param_2,int param_3,int param_4,int param_5,int *param_6,int *param_7);
uint16_t tbc_ipc_op_5c_cee1_d00d9(void);
uint16_t tbc_ipc_op_5d_cee1_d00ea(uint32_t param_1);
int tbc_fn_d0180(void);
uint16_t tbc_fn_d0258(int param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,int *param_5);
int tbc_fn_d03a4(int param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,uint16_t *param_5, int param_6,uint16_t param_7,uint16_t param_8);
void tbc_fn_d04de(void);
void tbc_fn_d04e3(void);
bool tbc_ipc_op_2b_d059_d0591(uint32_t param_1);
uint16_t tbc_ipc_op_2e_d059_d06a1(uint32_t param_1);
void tbc_fn_d0702(int param_1,uint16_t param_2);
void tbc_fn_d0726(int param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4);
uint16_t tbc_fn_d07b4(uint16_t param_1);
uint16_t tbc_ipc_op_2c_d059_d081a(uint32_t param_1);
uint16_t tbc_ipc_op_2d_d059_d084c(uint32_t param_1);
uint16_t tbc_ipc_op_17_d0e5_d0e5d(uint16_t param_1,uint32_t param_2);
uint16_t tbc_ipc_op_18_d0e5_d0eeb(uint32_t param_1);
uint16_t tbc_ipc_op_19_d0e5_d0f4d(uint32_t param_1);
uint16_t tbc_ipc_op_1a_d0e5_d0f96(uint32_t param_1);
uint16_t tbc_ipc_op_55_d0fc_d0fcd(uint32_t param_1);
void tbc_fn_d1000(void);
uint16_t tbc_ipc_op_53_d0fc_d1021(void);
uint16_t tbc_ipc_op_54_d0fc_d1044(void);
void tbc_ipc_op_56_d0fc_d106e(uint32_t param_1);
void tbc_ipc_op_57_d0fc_d108c(uint32_t param_1);
uint16_t tbc_ipc_op_59_d0fc_d10aa(void);
uint16_t tbc_ipc_op_5a_d0fc_d10bb(void);
uint16_t tbc_ipc_op_5b_d0fc_d10cb(void);
uint16_t tbc_ipc_op_32_d10d_d10db(void);
uint16_t tbc_ipc_op_31_d10d_d10eb(void);
void tbc_diag_main(uint16_t param_1,int param_2,uint16_t param_3);
void tbc_fn_eef44(void);
void tbc_fn_ef037(uint32_t param_1);
void tbc_fn_ef2b7(uint32_t param_1);
void tbc_fn_ef3ea(void);
void tbc_fn_ef3f8(void);
void tbc_fn_ef6a7(void);
void tbc_diag_exerciser_enter(void);
void tbc_fn_ef6f2(void);
void tbc_fn_ef773(void);
void tbc_fn_ef7df(uint32_t param_1);
void tbc_fn_ef819(uint32_t param_1);
void tbc_fn_ef90c(void);
void tbc_fn_ef95c(void);
void tbc_fn_ef99d(void);
void tbc_diag_extended_enter(void);
void tbc_fn_ef9d6(void);
void tbc_fn_efb25(void);
void tbc_fn_efc8e(void);
void tbc_run_power_on_self_test(void);
void tbc_fn_efe53(void);
void tbc_fn_eff49(void);
uint16_t tbc_fn_f0038(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4);
uint16_t tbc_fn_f009f(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4,char *param_5);
uint16_t tbc_fn_f0147(uint16_t param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4, uint16_t param_5);
uint16_t tbc_fn_f01b4(uint16_t param_1,uint16_t param_2,uint16_t *param_3);
uint16_t tbc_fn_f0212(uint16_t param_1,uint16_t param_2,uint16_t *param_3);
uint16_t tbc_fn_f0270(uint16_t param_1,uint16_t param_2,uint16_t *param_3);
uint16_t tbc_fn_f02d6(void);
uint16_t tbc_fn_f031d(char *param_1);
uint16_t tbc_fn_f0338(void);
uint16_t tbc_fn_f038e(uint16_t param_1);
uint16_t tbc_fn_f03dd(uint8_t param_1);
uint16_t tbc_fn_f042e(void);
void tbc_fn_f045e(void);
void tbc_fn_f0497(void);
void tbc_fn_f04cc(void);
void tbc_fn_f04dc(void);
void tbc_diag_init_globals(void);
void tbc_fn_f0530(void);
void tbc_post_exec_if_messages(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e1b3a(int *param_1);
void tbc_post_pcb_extended(void);
void tbc_fn_e224d(void);
void tbc_fn_e225a(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e2656(uint16_t *param_1);
void tbc_fn_e2844(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e2ca7(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e2faa(void);
void tbc_fn_e3096(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e33ae(uint16_t *param_1);
void tbc_fn_e34f6(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e3ea4(uint16_t *param_1);
void tbc_fn_e3f0c(int *param_1,uint16_t *param_2,uint16_t *param_3);
void tbc_fn_e3f40(int *param_1,uint16_t *param_2,uint16_t *param_3);
void tbc_fn_e3f74(int *param_1,uint16_t *param_2,uint16_t *param_3);
void tbc_fn_e4007(uint16_t *param_1,uint16_t *param_2,uint16_t *param_3);
void tbc_fn_e4065(uint16_t *param_1);
void tbc_fn_e40f1(uint16_t *param_1);
void tbc_fn_e4172(uint16_t *param_1);
void tbc_post_interrupts_pcb(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e7abe(void);
void tbc_fn_e7bdc(void);
void tbc_fn_e7c20(void);
void tbc_fn_e7c64(void);
void tbc_fn_e7ca8(void);
void tbc_fn_e7cb2(void);
void tbc_fn_e7ccf(void);
void tbc_fn_e7cec(void);
void tbc_fn_e7d09(void);
void tbc_fn_e7d26(void);
void tbc_fn_e7d43(void);
void tbc_fn_e7d60(void);
void tbc_fn_e7d7d(void);
void tbc_fn_e7d9a(uint32_t param_1,int param_2,uint32_t param_3);
void tbc_fn_e7df0(uint32_t param_1,int param_2,uint16_t *param_3);
void tbc_fn_e7ef6(uint8_t *param_1,int param_2,uint16_t *param_3);
void tbc_fn_e800e(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e8273(uint16_t *param_1);
void tbc_post_timer0(uint16_t *param_1);
void tbc_post_timer1(uint16_t param_1,uint16_t *param_2);
void tbc_post_timer2(uint16_t param_1,uint16_t *param_2);
void tbc_post_exec_if_ctrl(uint16_t *param_1);
void tbc_post_exec_if_dma(uint16_t *param_1);
void tbc_post_exec_if_data_lines(uint16_t *param_1);
void tbc_fn_ec313(uint16_t *param_1);
void tbc_post_exec_if_handshake(uint16_t *param_1);
void tbc_fn_ec77a(uint16_t *param_1);
void tbc_fn_ec7ea(uint16_t *param_1);
void tbc_fn_ec983(uint16_t param_1,uint16_t *param_2);
int tbc_fn_ecd78(uint16_t param_1,uint16_t *param_2);
uint16_t tbc_diag_pipeline_shift_test(uint16_t *param_1,uint16_t *param_2,uint16_t param_3,uint16_t param_4);
uint16_t tbc_fn_ed54d(uint32_t param_1,uint16_t *param_2);
bool tbc_fn_ed652(uint32_t param_1,uint32_t param_2);
uint16_t tbc_fn_ed744(uint16_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8);
uint16_t tbc_fn_ed9d0(uint16_t *param_1,int *param_2,int *param_3,uint16_t param_4);
void tbc_fn_edaca(int *param_1);
void tbc_fn_edc48(uint16_t param_1,uint16_t *param_2);
void tbc_fn_ede77(int *param_1);
void tbc_fn_ee2e5(int *param_1);
void tbc_fn_ee524(uint16_t *param_1);
void tbc_fn_ee587(uint16_t param_1,uint16_t *param_2);
void tbc_fn_ee7a4(uint16_t *param_1);
void tbc_fn_ee7ee(uint16_t *param_1);
void tbc_fn_ee872(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e453f(int *param_1,int param_2,uint8_t *param_3);
void tbc_fn_e45af(uint16_t *param_1,uint16_t *param_2,int param_3);
bool tbc_fn_e45ce(uint16_t param_1,int param_2,uint16_t *param_3);
bool tbc_fn_e4722(int param_1,uint16_t param_2,uint16_t param_3,int param_4,int param_5, uint16_t *param_6,uint16_t param_7);
uint16_t tbc_fn_e4a41(uint16_t param_1,int param_2,int param_3,int param_4,uint32_t param_5);
void tbc_fn_e57bf(uint8_t param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4);
void tbc_fn_e5887(uint8_t *param_1,uint8_t *param_2,uint8_t *param_3,uint8_t *param_4);
void tbc_strobe_load_pipeline(uint32_t param_1,uint32_t param_2,uint16_t *param_3);
int tbc_cal_adc_read(void);
uint16_t tbc_fn_e5a96(int param_1,uint16_t *param_2,uint16_t *param_3);
uint16_t tbc_fn_e6f57(int param_1,uint16_t param_2,uint8_t *param_3);
void tbc_fn_e6fed(uint16_t *param_1,uint16_t *param_2,int param_3);
void tbc_fn_e7073(int *param_1);
void tbc_exerciser_sds_plot_sweep(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e8ad2(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e9015(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e98e2(uint16_t param_1,uint16_t *param_2);
void tbc_fn_e9bc1(uint16_t *param_1);
uint16_t tbc_fn_e9cdd(uint16_t param_1,uint16_t *param_2);
void tbc_fn_ea32c(void);
void tbc_corct_table_load_linear(void);
void tbc_fn_ea3dc(void);
void tbc_fn_ea40a(void);
void tbc_fn_ea43d(int param_1);
uint32_t tbc_fn_ea478(uint16_t param_1,uint16_t param_2);
void tbc_fn_ea53f(uint16_t *param_1,int param_2,uint16_t *param_3,uint16_t *param_4);
void tbc_fn_ea613(char *param_1,char *param_2);
void tbc_fn_ea635(char *param_1,char *param_2);
void tbc_fn_ea66b(void);
void tbc_fn_ea686(void);
void tbc_fn_ea6a2(int param_1,uint8_t *param_2,uint32_t *param_3);
int tbc_fn_eaa09(uint32_t *param_1);
void tbc_fn_eaa63(int *param_1,int param_2,int param_3,uint16_t param_4,uint32_t *param_5,int *param_6);
void tbc_fn_eac42(uint8_t *param_1,int param_2,int param_3,int param_4,uint8_t param_5,int param_6 ,int *param_7);
void tbc_fn_ead41(uint16_t param_1);
void tbc_fn_ead60(uint16_t param_1);
void tbc_fn_ead7d(void);

#endif /* TBC_INTERNAL_H */
