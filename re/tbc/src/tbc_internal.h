/**
 * @file tbc_internal.h
 * @brief Shared 80186 Real-Mode Helpers & Complete Function Prototypes
 */
#ifndef TBC_INTERNAL_H
#define TBC_INTERNAL_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "hw_regs.h"

typedef uintptr_t (*tbc_fn_t)();

/* 16-bit / 32-bit byte and word lane accessors (lvalue & rvalue safe) */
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
extern void      TBC_HALT(void);
extern void      TBC_LOCK(void);
extern void      TBC_UNLOCK(void);
extern uintptr_t tbc_call(const void *fn, ...);
extern uintptr_t crt_lower_div_helper_c0e94(void);
extern uintptr_t upper_rom_header_stub(void);

/* Suppress 16-bit Real-Mode to 64-bit host pointer-width warnings */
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

/* Referenced RAM Data Symbols (DS=0x0010) */
extern uint16_t g_ram_b980;
extern uint16_t g_ram_bbe2;

/* Complete Semantically Named Function Prototypes (All 755 Ghidra Functions) */
extern void rtos_kernel_routine_c0fb8(void); /* ASM: c000:0fb8 @ 0xC0FB8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1009(void); /* ASM: c000:1009 @ 0xC1009 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1038(void); /* ASM: c0f7:00c8 @ 0xC1038 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1057(void); /* ASM: c0f7:00e7 @ 0xC1057 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c10e0(void); /* ASM: c0f7:0170 @ 0xC10E0 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1101(void); /* ASM: c0f7:0191 @ 0xC1101 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1140(void); /* ASM: c0f7:01d0 @ 0xC1140 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1162(void); /* ASM: c0f7:01f2 @ 0xC1162 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c118f(void); /* ASM: c0f7:021f @ 0xC118F (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c11c4(void); /* ASM: c0f7:0254 @ 0xC11C4 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c11c8(void); /* ASM: c0f7:0258 @ 0xC11C8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1214(void); /* ASM: c0f7:02a4 @ 0xC1214 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1246(void); /* ASM: c0f7:02d6 @ 0xC1246 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c126b(void); /* ASM: c0f7:02fb @ 0xC126B (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c127d(void); /* ASM: c0f7:030d @ 0xC127D (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c128b(void); /* ASM: c0f7:031b @ 0xC128B (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c12b4(void); /* ASM: c0f7:0344 @ 0xC12B4 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c12db(void); /* ASM: c0f7:036b @ 0xC12DB (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c12f6(void); /* ASM: c0f7:0386 @ 0xC12F6 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1305(void); /* ASM: c0f7:0395 @ 0xC1305 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1322(void); /* ASM: c0f7:03b2 @ 0xC1322 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1341(void); /* ASM: c0f7:03d1 @ 0xC1341 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1358(void); /* ASM: c0f7:03e8 @ 0xC1358 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1385(void); /* ASM: c0f7:0415 @ 0xC1385 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c13ae(void); /* ASM: c0f7:043e @ 0xC13AE (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c13fc(void); /* ASM: c0f7:048c @ 0xC13FC (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1434(void); /* ASM: c0f7:04c4 @ 0xC1434 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c144c(void); /* ASM: c0f7:04dc @ 0xC144C (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1453(void); /* ASM: c0f7:04e3 @ 0xC1453 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c145a(void); /* ASM: c0f7:04ea @ 0xC145A (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1538(void); /* ASM: c000:1538 @ 0xC1538 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c15aa(void); /* ASM: c000:15aa @ 0xC15AA (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c15d7(void); /* ASM: c000:15d7 @ 0xC15D7 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c1618(void); /* ASM: c000:1618 @ 0xC1618 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c163d(void); /* ASM: c000:163d @ 0xC163D (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c16f2(void); /* ASM: c000:16f2 @ 0xC16F2 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c176f(void); /* ASM: c0f7:07ff @ 0xC176F (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_kernel_routine_c17a1(void); /* ASM: c0f7:0831 @ 0xC17A1 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c17cb(void); /* ASM: c000:17cb @ 0xC17CB (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c17e0(void); /* ASM: c000:17e0 @ 0xC17E0 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1801(void); /* ASM: c000:1801 @ 0xC1801 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1817(void); /* ASM: c000:1817 @ 0xC1817 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c182c(void); /* ASM: c000:182c @ 0xC182C (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1849(void); /* ASM: c000:1849 @ 0xC1849 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1856(void); /* ASM: c000:1856 @ 0xC1856 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1875(void); /* ASM: c000:1875 @ 0xC1875 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c188a(void); /* ASM: c000:188a @ 0xC188A (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c189e(void); /* ASM: c000:189e @ 0xC189E (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c18c3(void); /* ASM: c000:18c3 @ 0xC18C3 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c18d8(void); /* ASM: c000:18d8 @ 0xC18D8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c18ec(void); /* ASM: c000:18ec @ 0xC18EC (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1910(void); /* ASM: c000:1910 @ 0xC1910 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1928(void); /* ASM: c000:1928 @ 0xC1928 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c193d(void); /* ASM: c000:193d @ 0xC193D (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1951(void); /* ASM: c000:1951 @ 0xC1951 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1979(void); /* ASM: c000:1979 @ 0xC1979 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1980(void); /* ASM: c000:1980 @ 0xC1980 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c199d(void); /* ASM: c000:199d @ 0xC199D (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c19b2(void); /* ASM: c000:19b2 @ 0xC19B2 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c19c8(void); /* ASM: c000:19c8 @ 0xC19C8 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c19e9(void); /* ASM: c000:19e9 @ 0xC19E9 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1a20(void); /* ASM: c000:1a20 @ 0xC1A20 (re/tbc/disasm/rtos_c0f7.asm) */
extern void rtos_int1f_wrapper_c1a35(void); /* ASM: c000:1a35 @ 0xC1A35 (re/tbc/disasm/rtos_c0f7.asm) */
extern void oper_boot_startup_c5c19(void); /* ASM: c000:5c19 @ 0xC5C19 (re/tbc/disasm/rtos_c0f7.asm) */
extern void oper_boot_startup_c5c58(void); /* ASM: c000:5c58 @ 0xC5C58 (re/tbc/disasm/rtos_c0f7.asm) */
extern void oper_isr_handler_ca78c(void); /* ASM: c000:a78c @ 0xCA78C (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca8b5(void); /* ASM: c000:a8b5 @ 0xCA8B5 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca8b7(void); /* ASM: c000:a8b7 @ 0xCA8B7 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca8b9(void); /* ASM: c000:a8b9 @ 0xCA8B9 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca8be(void); /* ASM: c000:a8be @ 0xCA8BE (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca93e(void); /* ASM: ca77:01ce @ 0xCA93E (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9a7(void); /* ASM: ca77:0237 @ 0xCA9A7 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9af(void); /* ASM: ca77:023f @ 0xCA9AF (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9b7(void); /* ASM: ca77:0247 @ 0xCA9B7 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9bf(void); /* ASM: ca77:024f @ 0xCA9BF (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9c8(void); /* ASM: ca77:0258 @ 0xCA9C8 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9d1(void); /* ASM: ca77:0261 @ 0xCA9D1 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9da(void); /* ASM: ca77:026a @ 0xCA9DA (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9e3(void); /* ASM: ca77:0273 @ 0xCA9E3 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9ec(void); /* ASM: ca77:027c @ 0xCA9EC (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_ca9f5(void); /* ASM: ca77:0285 @ 0xCA9F5 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_caa14(void); /* ASM: ca77:02a4 @ 0xCAA14 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_caa85(void); /* ASM: ca77:0315 @ 0xCAA85 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_cab01(void); /* ASM: ca77:0391 @ 0xCAB01 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_cab28(void); /* ASM: ca77:03b8 @ 0xCAB28 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_cab57(void); /* ASM: ca77:03e7 @ 0xCAB57 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_cab70(void); /* ASM: ca77:0400 @ 0xCAB70 (re/tbc/disasm/isrs_ca77.asm) */
extern void oper_isr_handler_cab8b(void); /* ASM: ca77:041b @ 0xCAB8B (re/tbc/disasm/isrs_ca77.asm) */
extern void boot_asm_entry_dfff0(void); /* ASM: d000:fff0 @ 0xDFFF0 (re/tbc/disasm/rtos_c0f7.asm) */
extern void boot_asm_entry_dfff5(void); /* ASM: d000:fff5 @ 0xDFFF5 (re/tbc/disasm/rtos_c0f7.asm) */
extern void preram_rom_sram_asm_e42ee(void); /* ASM: e000:42ee @ 0xE42EE (re/tbc/disasm/boot_ffc0.asm) */
extern void preram_rom_sram_asm_e4315(void); /* ASM: e000:4315 @ 0xE4315 (re/tbc/disasm/boot_ffc0.asm) */
extern void preram_rom_sram_asm_e43d1(void); /* ASM: e000:43d1 @ 0xE43D1 (re/tbc/disasm/boot_ffc0.asm) */
extern void preram_rom_sram_asm_e43ea(void); /* ASM: e000:43ea @ 0xE43EA (re/tbc/disasm/boot_ffc0.asm) */
extern void preram_rom_sram_asm_e43ff(void); /* ASM: e000:43ff @ 0xE43FF (re/tbc/disasm/boot_ffc0.asm) */
extern void preram_rom_sram_asm_e442c(void); /* ASM: e000:442c @ 0xE442C (re/tbc/disasm/boot_ffc0.asm) */
extern void preram_rom_sram_asm_e44a4(void); /* ASM: e000:44a4 @ 0xE44A4 (re/tbc/disasm/boot_ffc0.asm) */
extern void upper_isr_trampoline_f06b2(void); /* ASM: f000:06b2 @ 0xF06B2 (re/tbc/disasm/boot_ffc0.asm) */
extern void upper_isr_trampoline_f06b4(void); /* ASM: f000:06b4 @ 0xF06B4 (re/tbc/disasm/boot_ffc0.asm) */
extern void boot_asm_entry_ffc00(void); /* ASM: ffc0:0000 @ 0xFFC00 (re/tbc/disasm/boot_ffc0.asm) */
extern void boot_asm_entry_fffa0(void); /* ASM: f000:ffa0 @ 0xFFFA0 (re/tbc/disasm/boot_ffc0.asm) */
extern void boot_asm_entry_fffe0(void); /* ASM: f000:ffe0 @ 0xFFFE0 (re/tbc/disasm/boot_ffc0.asm) */
extern void boot_asm_entry_ffff0(void); /* ASM: ffff:0000 @ 0xFFFF0 (re/tbc/disasm/boot_ffc0.asm) */
char * crt_strlen_far(uint16_t arg0,char *arg1);
void crt_strcpy_far(char *arg0,char *arg1);
int crt_strncpy_far(uint8_t *arg0,uint8_t *arg1);
void crt_strcmp_far(uint16_t arg0,char *arg1,char *arg2);
void crt_memcpy_far(uint8_t *arg0,uint8_t *arg1,int arg2);
uint32_t crt_lower_str_mem_c0cd3(uint16_t arg0,int arg1);
uint32_t crt_lower_str_mem_c0ce2(uint16_t arg0,uint16_t arg1);
void crt_noop_stub(void);
int crt_lower_math32_c0d1b(int arg0,uint16_t arg1);
uint32_t crt_lrem_signed(uint16_t arg0,int arg1);
uint32_t crt_lower_math32_c0ddb(uint16_t arg0,uint16_t arg1);
void crt_lower_math32_c0dea(int arg0);
void crt_lower_math32_c0e03(int arg0);
uint32_t crt_lower_math32_c0e1c(uint16_t arg0,int arg1);
void crt_lower_math32_c0e2b(void);
uint32_t crt_uldiv_32(uint16_t arg0,uint16_t arg1);
uint32_t crt_lower_math32_c0e65(uint16_t arg0,uint16_t arg1,uint16_t arg2);
uint32_t crt_lower_math32_c0e8e(void);
void crt_lower_math32_c0f10(int arg0);
int crt_lower_rtos_call_c0f29(void);
int crt_lower_rtos_call_c0f3e(void);
int crt_lower_rtos_call_c0f53(void);
void crt_copy_init_data_lower(int *arg0);
uint32_t crt_upper_fmt_str_eade2(uint16_t arg0,int arg1);
uint32_t crt_upper_fmt_str_eadf1(uint16_t arg0,uint16_t arg1);
void crt_upper_fmt_str_eae00(void);
void crt_upper_fmt_str_eae23(void);
int crt_upper_fmt_str_eae2a(int arg0,uint16_t arg1);
uint32_t crt_upper_fmt_str_eae74(uint16_t arg0,int arg1);
uint32_t crt_upper_fmt_str_eaea5(uint16_t arg0,uint16_t arg1);
void crt_upper_fmt_str_eaeb4(int arg0);
void crt_upper_fmt_str_eaecd(int arg0);
uint32_t crt_upper_fmt_str_eaee6(uint16_t arg0,int arg1);
void crt_upper_fmt_str_eaef5(void);
uint32_t crt_upper_fmt_str_eaf06(uint16_t arg0,uint16_t arg1);
uint32_t crt_upper_fmt_str_eaf2f(uint16_t arg0,uint16_t arg1);
uint32_t crt_upper_fmt_str_eaf58(void);
uint32_t crt_upper_fmt_str_eaf5e(void);
void crt_upper_fmt_str_eafda(int arg0);
void crt_upper_fmt_str_eaff3(uint16_t arg0,uint16_t arg1);
void crt_upper_fmt_str_eb01e(void);
void crt_upper_math32_eb072(void);
void crt_upper_math32_eb098(void);
void crt_upper_math32_eb0e8(void);
void crt_upper_math32_eb106(void);
void crt_upper_math32_eb1b3(void);
void crt_upper_math32_eb1d8(void);
void crt_upper_math32_eb209(void);
uint16_t crt_upper_math32_eb227(void);
uint32_t crt_upper_math32_eb3a6(void);
uint16_t crt_upper_math32_eb3c6(void);
uint8_t crt_upper_math32_eb42c(void);
uint8_t crt_upper_math32_eb44d(void);
uint8_t crt_upper_math32_eb456(void);
uint8_t crt_upper_math32_eb45c(void);
uint32_t crt_upper_math32_eb460(void);
void crt_upper_math32_eb482(void);
void crt_upper_math32_eb49a(void);
void crt_upper_math32_eb4e5(void);
void crt_upper_math32_eb507(void);
void crt_upper_math32_eb525(void);
void crt_upper_math32_eb669(void);
void crt_upper_math32_eb69a(void);
void crt_upper_math32_eb6c1(void);
uint32_t crt_upper_math32_eb6e6(void);
void crt_upper_math32_eb759(void);
uint32_t crt_upper_math32_eb774(void);
void crt_upper_math32_eb7f9(void);
void crt_upper_hw_io_eb820(uint8_t arg0);
uint8_t crt_upper_hw_io_eb8af(void);
void crt_upper_hw_io_eb90d(void);
void crt_upper_hw_io_eb9f1(void);
void crt_copy_init_data_upper(int *arg0);
void crt_upper_hw_io_f075c(void);
void crt_timer2_gate_run_upper(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3);
void crt_pipeline_shift_24bit_upper(uint16_t *arg0,int arg1,uint16_t *arg2);
void crt_upper_hw_io_f07eb(uint16_t *arg0,int arg1,uint16_t *arg2);
uint16_t cal_vco_fine_converge_impl(void);
void tb_vco_ramp_cal_c2089(void);
void tb_vco_ramp_cal_c20a7(void);
uint16_t cal_ramp_linearity_sweep_impl(int arg0,int arg1,uint16_t arg2);
int tb_vco_ramp_cal_c2747(uint16_t arg0,uint16_t arg1,int arg2,int arg3);
uint32_t tb_cal_state_c2867(uint16_t arg0,uint16_t arg1,uint16_t arg2);
uint16_t tb_cal_state_c28bd(uint16_t arg0,int arg1);
uint16_t tb_strobe_delay_c29a5(int arg0);
void tb_strobe_delay_c2a0d(uint16_t arg0);
void tb_strobe_delay_c2ac0(int arg0);
uint16_t ipc_op22_strobe_delay_update(uint32_t arg0);
void tb_cal_state_c2c9f(int arg0);
void tb_strobe_delay_c2d34(void);
void strobe_pipeline_shift_24bit_oper(uint32_t arg0,uint32_t arg1,uint32_t arg2);
uint16_t tb_strobe_delay_c2f91(uint16_t arg0,int arg1);
uint32_t timebase_program_and_gate_impl(uint8_t arg0,int arg1,uint16_t arg2,uint8_t arg3,uint16_t arg4);
uint32_t tb_cal_state_c3289(uint8_t arg0);
void cal_vco_frequency_step(void);
uint16_t tb_strobe_delay_c35b3(uint16_t arg0);
void tb_strobe_delay_c365e(void);
void tb_cal_state_c36f3(uint16_t arg0);
void timebase_bg_calibration_impl(uint16_t arg0);
void tb_bg_cal_solver_c3e02(void);
uint16_t tb_bg_cal_solver_c3f29(void);
void tb_bg_cal_solver_c4084(void);
void tb_bg_cal_solver_c40d0(void);
void cal_compute_slope_offset_coeffs(void);
uint16_t tb_cal_state_c4227(int arg0);
void tb_cal_state_c457b(void);
void tb_bg_cal_solver_c4651(int *arg0);
void tb_bg_cal_solver_c4692(int *arg0);
void tb_bg_cal_solver_c46d4(uint16_t arg0,int arg1);
void tb_bg_cal_solver_c48c0(void);
void cal_ramp_linearity_step(void);
void tb_cal_state_c4c7b(int arg0);
void tb_holdoff_trig_c4ca0(void);
void tb_cal_state_c4d32(int arg0);
void tb_cal_state_c4f34(void);
uint16_t tb_holdoff_trig_c5019(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3);
void tb_holdoff_trig_c50ce(int arg0);
void tb_cal_state_c522f(uint16_t arg0,uint16_t arg1,int arg2);
int tb_holdoff_trig_c529e(void);
int tb_holdoff_trig_c52c4(void);
int tb_holdoff_trig_c5325(int arg0,int arg1,int arg2);
int tb_holdoff_trig_c537d(int arg0);
void tb_holdoff_trig_c5391(void);
uint16_t tb_holdoff_trig_c5435(uint16_t arg0);
int tb_holdoff_trig_c54b1(int arg0);
void tb_holdoff_trig_c54fa(int arg0,uint16_t arg1);
uint16_t tb_holdoff_trig_c5581(uint16_t arg0);
uint16_t tb_holdoff_trig_c5624(uint16_t arg0);
void tb_holdoff_trig_c56cf(void);
void tb_holdoff_trig_c5a61(uint16_t arg0,uint16_t arg1);
void tb_holdoff_trig_c5af5(void);
uint16_t acq_init_cfg_c5cc6(void);
int acq_init_cfg_c5ccc(void);
int acq_init_cfg_c5d99(void);
void oper_subsystem_init(void);
void acq_init_cfg_c600a(uint16_t arg0,uint16_t arg1,int arg2,uint16_t arg3);
uint16_t acq_init_cfg_c6042(void);
void oper_hw_shadow_init(void);
void acq_init_cfg_c611a(uint16_t arg0,uint16_t arg1,int arg2,int arg3);
uint32_t acq_mcu_bank_c62ac(uint16_t arg0);
void acq_init_cfg_c6345(int arg0);
void acq_init_cfg_c6366(void);
int acq_channel_sweep_loop_impl(void);
void acq_acq_sweep_c664f(void);
int acq_ipc_ring_c665c(int arg0,uint16_t *arg1,uint16_t arg2);
int acq_ipc_ring_c66c2(void);
void crt_seg_to_phys20_lower(void);
void acq_acq_sweep_c684e(uint16_t arg0);
void acq_acq_sweep_c686d(uint16_t arg0);
void acq_acq_sweep_c688a(uint16_t *arg0,uint16_t arg1,int arg2);
void acq_acq_sweep_c68a3(uint16_t *arg0,uint16_t *arg1,int arg2);
void acq_acq_sweep_c68c2(uint8_t *arg0,uint16_t arg1,uint16_t *arg2,uint16_t *arg3,uint16_t *arg4);
uint16_t acq_acq_sweep_c6a04(uint8_t *arg0,uint16_t arg1,uint16_t *arg2);
uint16_t acq_acq_sweep_c6ad0(uint8_t *arg0,int arg1,int arg2,uint16_t *arg3);
uint32_t acq_acq_sweep_c6b41(uint8_t *arg0,uint16_t arg1,uint16_t *arg2,uint16_t arg3,int arg4, int arg5,uint16_t arg6,uint16_t arg7,int arg8);
uint32_t acq_acq_sweep_c6b9b(int *arg0,uint16_t arg1,uint16_t *arg2,uint16_t arg3,int arg4, int arg5,uint16_t arg6,uint16_t arg7,int arg8);
void acq_acq_sweep_c6bee(int arg0,uint8_t *arg1,uint16_t arg2,int arg3,uint16_t arg4, uint16_t arg5);
void acq_acq_sweep_c6cba(uint32_t arg0);
void acq_acq_sweep_c6d2b(uint32_t arg0);
void acq_acq_sweep_c6f86(void);
void acq_acq_sweep_c701b(void);
int acq_acq_sweep_c708f(void);
int acq_acq_sweep_c70a7(void);
void acq_acq_sweep_c70f7(int arg0,uint32_t arg1);
uint16_t acq_acq_sweep_c721a(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t arg4,uint16_t arg5);
void acq_acq_sweep_c724b(int *arg0,uint16_t arg1,uint16_t arg2,int arg3,uint16_t arg4,uint16_t arg5, int arg6);
void acq_acq_sweep_c7272(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3);
void acq_acq_sweep_c7290(int *arg0,uint16_t arg1,uint16_t arg2,int arg3,uint16_t arg4,uint16_t arg5, int arg6);
void acq_acq_sweep_c72b7(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3);
uint32_t acq_acq_sweep_c72d5(uint16_t arg0,uint16_t arg1);
void acq_acq_sweep_c7309(int arg0,char arg1,uint16_t arg2,uint16_t arg3);
void acq_acq_sweep_c7376(uint16_t *arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t arg4);
uint32_t acq_acq_sweep_c739f(uint16_t arg0,uint16_t arg1,uint16_t arg2);
uint32_t acq_acq_sweep_c73b9(uint16_t arg0,uint16_t arg1,uint16_t arg2);
void acq_acq_sweep_c740e(uint16_t *arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,int arg4);
void acq_acq_sweep_c743b(uint16_t *arg0,uint16_t arg1,uint16_t arg2,int arg3,uint16_t arg4);
void acq_acq_sweep_c746d(int *arg0);
uint16_t acq_acq_sweep_c7494(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t arg4);
void acq_acq_sweep_c74d4(uint8_t *arg0,uint32_t arg1);
void acq_acq_sweep_c7514(void);
void cal_service_check_impl(void);
bool acq_acq_sweep_c756c(void);
void acq_cal_state_c75f2(void);
void acq_cal_state_c774a(uint32_t arg0,int arg1);
void acq_acq_sweep_c7913(uint32_t arg0);
void acq_acq_sweep_c7935(uint16_t arg0);
int acq_ipc_ring_c794d(int arg0,int arg1,int arg2);
void acq_ipc_ring_c7a6a(void);
void acq_ipc_ring_c7ade(void);
void acq_mcu_bank_c7b1b(void);
uint16_t acq_mcu_bank_c7b6b(void);
void acq_mcu_bank_c7cb0(void);
void acq_acq_sweep_c7e81(uint32_t arg0,int arg1);
void acq_acq_sweep_c7ede(uint32_t arg0,int arg1);
void acq_acq_sweep_c7f10(uint32_t arg0,int arg1);
void acq_acq_sweep_c7f42(int arg0);
void acq_acq_sweep_c7f64(int arg0);
void acq_acq_sweep_c7f86(int arg0);
void acq_acq_sweep_c7fa8(uint32_t arg0,uint16_t arg1);
void acq_acq_sweep_c816b(void);
void acq_mcu_bank_c8338(void);
void acq_acq_sweep_c837e(uint32_t arg0,char *arg1);
void acq_acq_sweep_c8587(uint16_t arg0,uint32_t arg1,uint16_t arg2);
uint16_t acq_acq_sweep_c8673(uint32_t arg0,uint16_t arg1,uint32_t arg2,uint16_t arg3, uint32_t arg4);
uint16_t acq_acq_sweep_c8859(uint16_t arg0,uint32_t arg1,uint16_t arg2);
void acq_acq_sweep_c892c(void);
void acq_acq_sweep_c8a66(uint32_t arg0,uint16_t arg1);
void acq_acq_sweep_c8ac0(void);
void acq_acq_sweep_c8c1f(uint32_t arg0,char *arg1);
void acq_acq_sweep_c8e4f(uint16_t arg0,uint32_t arg1,uint16_t arg2);
uint8_t acq_acq_sweep_c8ec0(uint16_t arg0,uint16_t arg1,int *arg2,uint16_t arg3);
void acq_mcu_bank_c8fac(uint32_t arg0,uint16_t arg1,int arg2);
void acq_acq_sweep_c9172(void);
void acq_acq_sweep_c9190(int arg0,int arg1,int arg2,uint16_t arg3,uint16_t arg4);
void acq_acq_sweep_c91fd(int arg0,int arg1);
uint16_t acq_acq_sweep_c927a(uint16_t arg0,uint16_t *arg1,uint16_t *arg2);
void acq_acq_sweep_c93ad(uint16_t arg0,uint32_t arg1,uint32_t arg2);
void acq_acq_sweep_c9522(void);
int acq_acq_sweep_c955c(int arg0);
void acq_acq_sweep_c95a7(uint16_t arg0,uint32_t arg1);
uint16_t acq_acq_sweep_c997f(uint16_t arg0,uint16_t arg1,int arg2,int arg3,uint16_t *arg4);
uint16_t acq_acq_sweep_c9aed(uint16_t arg0);
int acq_acq_sweep_c9b17(uint16_t arg0,uint16_t *arg1);
uint16_t acq_acq_sweep_c9b84(uint16_t arg0);
int acq_acq_sweep_c9be5(int arg0);
void acq_acq_sweep_c9c00(void);
uint16_t acq_acq_sweep_c9c2b(uint16_t arg0);
uint16_t acq_acq_sweep_c9d28(int arg0,int arg1,int arg2);
uint16_t acq_acq_sweep_c9da1(int arg0);
void acq_acq_sweep_c9e0a(int arg0);
void acq_acq_sweep_c9e33(int arg0);
void acq_acq_sweep_c9e5c(int arg0);
void acq_acq_sweep_c9e84(void);
void acq_acq_sweep_c9e94(void);
void acq_mcu_bank_c9eb8(uint16_t arg0,uint16_t *arg1);
void acq_acq_sweep_c9fd8(int arg0);
uint16_t acq_task_service_ca022(int *arg0,uint16_t arg1,int *arg2);
uint16_t exec_ipc_poll_and_apply_impl(int arg0);
void oper_main_rtos_task_impl(void);
void acq_start_sweep_impl(void);
void acq_task_service_ca4e8(void);
void acq_task_service_ca61f(void);
void acq_task_service_ca650(void);
void acq_idle_service_impl(void);
void acq_task_service_ca6a0(void);
void mcu_sync_all_impl(void);
void acq_task_service_ca6cd(void);
void acq_task_service_ca6e9(void);
void acq_mcu_bank_ca708(int arg0);
void mcu_post_init_impl(void);
int acq_task_service_cabb0(void);
uint32_t acq_task_service_cabce(uint16_t arg0,int arg1);
int acq_task_service_cabe9(int arg0,int arg1,int arg2);
void acq_task_service_cac05(void);
uint16_t acq_task_service_caf03(void);
void acq_task_service_cb1a1(int arg0);
void acq_task_service_cb3fa(void);
void acq_task_service_cb697(void);
void mcu_shm_init_banks_impl(uint32_t arg0);
void acq_shm_arbiter_cba6b(uint32_t arg0,uint16_t arg1,int *arg2,int *arg3);
void acq_shm_arbiter_cbc80(void);
void acq_shm_arbiter_cbec5(uint8_t *arg0,uint16_t arg1,uint16_t arg2);
void acq_shm_arbiter_cc01f(int arg0);
void acq_shm_arbiter_cc083(uint16_t arg0,uint16_t arg1);
void acq_shm_arbiter_cc1b5(int arg0,int *arg1,int *arg2);
void acq_shm_arbiter_cc213(int arg0,int arg1,int arg2);
uint16_t acq_shm_arbiter_cc31b(int arg0);
void acq_shm_arbiter_cc3a1(uint8_t *arg0,int arg1,uint16_t *arg2,uint16_t *arg3);
void acq_shm_arbiter_cc3fd(void);
int acq_ipc_ring_cc4da(void);
void acq_shm_arbiter_cc62c(int arg0);
void acq_shm_arbiter_cc6af(int arg0,uint32_t arg1);
void acq_shm_arbiter_cc71a(uint16_t arg0,int arg1,uint16_t arg2,uint16_t *arg3,uint16_t *arg4);
void acq_shm_arbiter_cc760(void);
void acq_shm_arbiter_cc7b6(uint16_t arg0,int arg1,uint16_t arg2,uint16_t *arg3,uint16_t *arg4);
uint16_t acq_shm_arbiter_cc84e(int arg0,uint16_t arg1,int arg2);
uint16_t acq_shm_arbiter_cc8e1(int arg0,uint16_t arg1,int arg2);
void acq_shm_arbiter_cc975(uint16_t arg0,int arg1,int arg2);
int acq_shm_arbiter_cc9ae(int arg0);
int acq_ipc_ring_cc9d3(uint32_t arg0,int arg1,int *arg2);
uint16_t ipc_op2f_acq_upload_table(uint16_t arg0,uint32_t arg1);
void acq_acq_table_d1644(void);
uint16_t acq_acq_table_d167b(int arg0);
void acq_acq_table_d16bd(int arg0);
uint16_t acq_acq_table_d16db(int arg0,uint16_t arg1);
void acq_mcu_bank_d1777(void);
uint16_t ipc_op30_tb_load_param_block(uint16_t arg0,uint32_t arg1);
uint16_t ipc_op68_tb_update_cal_table(uint16_t arg0,uint32_t arg1);
uint16_t acq_acq_table_d1f9c(uint16_t arg0,uint16_t arg1,uint16_t arg2);
void acq_acq_table_d2292(uint16_t arg0);
void acq_acq_table_d238d(uint16_t *arg0,uint16_t *arg1);
void acq_acq_table_d2406(int arg0,int arg1,uint16_t *arg2,uint16_t *arg3);
void acq_acq_table_d248a(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3, uint16_t arg4,uint16_t arg5);
bool acq_acq_table_d24e8(void);
void acq_acq_table_d252b(uint32_t arg0);
void acq_acq_table_d2583(void);
uint16_t acq_acq_table_d25d9(void);
uint16_t acq_acq_table_d27f7(uint16_t arg0,uint32_t arg1,char *arg2);
uint16_t acq_acq_table_d337f(void);
uint16_t acq_acq_table_d34f0(void);
int acq_acq_table_d35ac(int arg0);
int acq_acq_table_d35d3(int arg0);
uint16_t ipc_op21_head_descriptor_sync(uint32_t arg0);
void acq_acq_table_d37f3(uint16_t arg0,uint16_t arg1,char *arg2);
void mcu_bank_sync_rtos_task(void);
void acq_mcu_bank_d38e6(void);
void acq_mcu_sync_d39dc(int arg0);
void acq_mcu_sync_d3aa0(uint16_t arg0);
void acq_mcu_sync_d3ad7(uint16_t arg0);
void acq_mcu_sync_d3ae7(void);
void acq_mcu_sync_d3aef(uint16_t arg0,uint32_t arg1);
void acq_mcu_sync_d3bf2(uint16_t arg0);
void acq_mcu_sync_d3c52(void);
void acq_mcu_sync_d3c7e(void);
void acq_mcu_sync_d3c93(void);
void acq_mcu_sync_d3ca8(uint16_t arg0,uint32_t arg1);
void acq_mcu_sync_d3d7a(uint16_t arg0,uint32_t arg1);
void acq_mcu_sync_d3dac(void);
void acq_mcu_sync_d3db7(void);
void isr_int2_signal_sem_hook(void);
void acq_mcu_sync_d3e5f(void);
void acq_mcu_sync_d3e70(void);
void acq_mcu_sync_d3ec6(void);
void acq_mcu_sync_d3efb(uint16_t arg0);
uint16_t acq_mcu_sync_d3f19(uint16_t arg0,int arg1);
void acq_mcu_sync_d3f4b(uint16_t arg0);
void acq_mcu_sync_d3f72(uint16_t arg0);
void acq_mcu_sync_d3f99(uint16_t arg0);
void acq_mcu_sync_d3fc0(int arg0,uint16_t arg1);
void acq_mcu_sync_d400b(uint16_t arg0);
void acq_mcu_sync_d4028(uint16_t arg0);
void acq_mcu_sync_d4045(void);
void acq_mcu_bank_d405c(void);
int acq_mcu_sync_d408e(uint16_t arg0);
void acq_mcu_sync_d40c5(int arg0);
void acq_mcu_sync_d411e(int arg0);
void acq_mcu_sync_d4189(uint16_t arg0);
void acq_mcu_sync_d41a6(uint16_t arg0);
void acq_mcu_sync_d41c9(uint16_t arg0);
void acq_mcu_sync_d41f0(uint16_t arg0);
void acq_mcu_sync_d4217(uint16_t arg0);
void acq_mcu_sync_d423e(uint16_t arg0);
void acq_mcu_sync_d426b(uint16_t arg0);
void acq_mcu_sync_d4292(uint16_t arg0);
void acq_mcu_sync_d42b9(uint16_t arg0);
uint16_t acq_mcu_sync_d42e0(int arg0);
void acq_mcu_sync_d4338(uint16_t arg0);
void acq_mcu_sync_d435f(uint16_t arg0);
void exec_ipc_arm_rx_dma_impl(void);
void exec_ipc_send_msg_impl(int arg0,int *arg1);
void exec_ipc_lower_transport_cb82d(void);
void exec_ipc_tx_wait_complete(void);
void exec_ipc_lower_transport_cb8b1(void);
uint16_t exec_ipc_dispatch_one_impl(void);
void exec_ipc_unknown_opcode_impl(void);
void exec_ipc_init_table_impl(void);
void diag_exec_send_impl(uint16_t *arg0,uint16_t arg1);
void exec_ipc_upper_transport_e60fa(void);
void diag_exec_recv_impl(uint16_t *arg0,uint16_t arg1);
uint16_t exec_ipc_upper_transport_e62b0(void);
void exec_ipc_upper_transport_e62b9(void);
void exec_ipc_upper_transport_e67de(void);
void exec_ipc_upper_transport_e6d1d(void);
void diag_exec_init_impl(uint16_t arg0);
uint16_t ipc_op1e_acq_halt_immediate(void);
uint16_t ipc_op15_acq_set_run_mode(uint32_t arg0);
uint16_t ipc_op16_acq_set_stop_mode(uint32_t arg0);
uint16_t ipc_acq_ctrl_cccc9(void);
uint16_t ipc_op1d_acq_force_trigger(uint32_t arg0);
void ipc_acq_ctrl_cce57(char arg0,uint16_t arg1,uint16_t arg2,char arg3);
void ipc_acq_ctrl_ccf35(uint16_t arg0);
void ipc_acq_ctrl_ccf65(uint16_t arg0);
uint16_t ipc_op1f_acq_arm_single(uint32_t arg0);
uint16_t ipc_op20_acq_resume_sweep(uint32_t arg0);
uint16_t ipc_op44_cal_set_inhibit(uint16_t arg0,uint32_t arg1);
uint16_t ipc_op45_cal_trigger_now(uint32_t arg0);
uint16_t ipc_op49_trig_set_source(uint32_t arg0);
uint16_t ipc_op4e_trig_set_holdoff(uint32_t arg0);
void ipc_trig_cfg_cd2d0(uint16_t arg0);
uint16_t ipc_op4a_trig_set_slope(void);
uint16_t ipc_op4b_trig_set_coupling(void);
uint16_t ipc_op4c_trig_set_atten(uint32_t arg0);
bool ipc_op4d_trig_set_level_dac(uint32_t arg0);
bool ipc_trig_cfg_cd42d(uint32_t arg0);
bool ipc_op4f_trig_set_dly_adj(uint32_t arg0);
bool ipc_trig_cfg_cd4dd(uint32_t arg0);
void ipc_trig_cfg_cd529(void);
uint16_t ipc_op50_trig_set_prescale(uint32_t arg0);
void ipc_op51_trig_apply_hw(void);
uint16_t ipc_op01_exec_handshake_init(void);
uint16_t ipc_op04_exec_set_peer_id(void);
uint16_t ipc_op02_exec_query_status(void);
uint16_t ipc_sys_hs_cd6d8(void);
uint16_t ipc_op03_exec_config_system(uint32_t arg0);
uint16_t ipc_op05_exec_sync_ack(uint32_t arg0);
void ipc_op41_tb_set_window_mode(uint16_t arg0,uint32_t arg1);
void ipc_op42_tb_set_delay_ref(uint32_t arg0);
uint16_t ipc_sys_hs_cd7b6(uint16_t arg0,uint16_t arg1);
void ipc_sys_hs_cd823(void);
uint16_t ipc_op58_head_select_slot(uint16_t arg0,uint32_t arg1);
uint16_t ipc_op5e_head_set_strobe_drv(uint32_t arg0);
uint16_t ipc_op5f_head_set_tdr_polarity(uint32_t arg0);
uint16_t ipc_op60_head_set_tdr_amp(uint32_t arg0);
uint16_t ipc_op62_head_cal_offset(uint32_t arg0);
uint16_t ipc_op63_head_cal_gain(uint32_t arg0);
uint16_t ipc_op64_head_between_adj(uint32_t arg0);
uint16_t ipc_op61_head_read_id_eeprom(uint32_t arg0);
uint16_t ipc_op65_head_cal_strobe_skew(uint16_t arg0,uint32_t arg1);
uint16_t ipc_op66_head_cal_ramp_corr(uint16_t arg0,uint32_t arg1);
int ipc_mcu_bank_cdc6d(int arg0,uint16_t arg1,int arg2);
uint16_t ipc_head_cal_cdd18(int arg0,uint32_t arg1);
uint16_t ipc_op67_head_cal_commit(uint32_t arg0);
uint16_t ipc_op69_head_query_temp(uint32_t arg0);
uint16_t ipc_head_cal_cde6a(uint16_t arg0);
uint32_t ipc_head_cal_cde81(uint16_t arg0,int arg1);
uint16_t ipc_op06_chan_clear_mask(uint32_t arg0);
uint16_t ipc_op07_chan_set_mask(uint32_t arg0);
uint16_t ipc_op09_chan_enable_bank(uint32_t arg0);
uint16_t ipc_op6a_chan_set_aux_flags(uint32_t arg0);
uint16_t ipc_op0a_chan_disable_bank(uint32_t arg0);
uint16_t ipc_op0b_chan_set_coupling(uint32_t arg0);
uint16_t ipc_op0d_chan_set_gain(uint32_t arg0);
uint16_t ipc_op0c_chan_set_offset(uint32_t arg0);
uint16_t ipc_op0e_chan_set_head_cal(uint32_t arg0);
uint16_t ipc_chan_mask_ce2f6(uint32_t arg0);
void ipc_chan_mask_ce355(uint32_t arg0);
void ipc_chan_mask_ce382(uint32_t arg0);
uint16_t ipc_chan_mask_ce3f1(uint32_t arg0);
uint16_t ipc_chan_mask_ce460(uint32_t arg0);
uint16_t ipc_chan_mask_ce4e8(uint32_t arg0);
uint16_t ipc_chan_mask_ce539(uint32_t arg0);
uint16_t ipc_chan_mask_ce55a(uint32_t arg0);
uint16_t ipc_op08_acq_set_record_len(uint16_t arg0,uint32_t arg1);
uint16_t ipc_sweep_cfg_ce60b(void);
uint16_t ipc_op1b_acq_set_avg_weight(uint32_t arg0);
uint16_t ipc_sweep_cfg_ce71c(int arg0,uint32_t arg1,uint32_t arg2,int arg3);
uint16_t ipc_op1c_tb_set_sweep_mode(uint16_t arg0,uint32_t arg1);
uint16_t ipc_op48_tb_set_equiv_time(uint32_t arg0);
uint16_t ipc_op46_tb_set_dual_mode(uint32_t arg0);
uint16_t ipc_op47_tb_set_tdr_clock(uint32_t arg0);
void ipc_sweep_cfg_ce9d8(int arg0);
void ipc_sweep_cfg_cea29(void);
uint16_t ipc_op23_mcu_bank_release(uint16_t arg0,uint32_t arg1);
uint16_t ipc_mcu_route_ceaaa(void);
uint16_t ipc_op6b_mcu_release_all(uint32_t arg0);
uint16_t ipc_op25_mcu_bank_select(uint32_t arg0);
uint16_t ipc_op29_mcu_bank_query(uint32_t arg0);
uint16_t ipc_op27_mcu_bank_clear(void);
uint16_t ipc_op28_mcu_bank_arm(void);
uint16_t ipc_op33_mcu_route_chan_a(uint32_t arg0);
uint16_t ipc_op34_mcu_route_chan_b(uint32_t arg0);
uint16_t ipc_op35_mcu_route_chan_c(uint32_t arg0);
uint16_t ipc_mcu_route_cebf2(uint32_t arg0);
uint16_t ipc_mcu_route_cec22(uint32_t arg0);
uint16_t ipc_mcu_route_cec52(uint32_t arg0);
uint16_t ipc_mcu_route_cec82(uint32_t arg0);
uint16_t ipc_mcu_route_cecb2(uint32_t arg0);
uint16_t ipc_mcu_route_cecde(uint32_t arg0);
uint16_t ipc_mcu_route_ced0a(uint32_t arg0);
uint16_t ipc_mcu_route_ced38(uint32_t arg0);
uint16_t ipc_mcu_route_ced59(uint32_t arg0);
void ipc_mcu_route_ced76(uint32_t arg0);
void ipc_mcu_route_ced91(uint32_t arg0);
uint16_t ipc_mcu_route_cedac(int arg0,uint16_t arg1,int arg2);
uint16_t ipc_op24_tb_set_main_rate(uint16_t arg0,uint32_t arg1);
void ipc_tb_solver_cf06f(uint32_t arg0,uint16_t arg1,uint32_t arg2);
uint16_t ipc_op2a_tb_solve_dot_spacing(uint16_t arg0,uint32_t arg1);
uint16_t ipc_tb_solver_cf19a(void);
uint16_t ipc_tb_solver_cf3d9(void);
void ipc_tb_solver_cf5a0(uint32_t arg0,uint16_t arg1);
int ipc_tb_solver_cf5fa(uint32_t arg0,uint16_t arg1,int arg2,uint32_t arg3);
void ipc_tb_solver_cf648(uint16_t arg0,uint16_t arg1,uint16_t *arg2,uint16_t *arg3);
uint16_t ipc_op26_tb_set_delayed_rate(uint16_t arg0,uint32_t arg1);
uint16_t ipc_op3d_tb_set_holdoff_time(uint16_t arg0,uint32_t arg1);
int ipc_tb_solver_cfd3c(uint32_t arg0);
uint16_t ipc_tb_solver_cfdd9(uint32_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3);
void ipc_tb_solver_cfea0(uint16_t arg0,uint16_t arg1,uint8_t *arg2);
void ipc_tb_solver_cff65(uint16_t arg0,uint16_t arg1,uint8_t *arg2);
void ipc_tb_solver_cffe3(uint16_t arg0,uint16_t arg1,uint16_t arg2);
void ipc_tb_solver_d001e(uint16_t arg0);
uint16_t ipc_tb_solver_d0045(int arg0,int arg1,int arg2,int arg3,int arg4,int *arg5,int *arg6);
uint16_t ipc_op5c_tb_set_fine_delay(void);
uint16_t ipc_op5d_tb_set_coarse_delay(uint32_t arg0);
int ipc_tb_solver_d0180(void);
uint16_t ipc_tb_solver_d0258(int arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,int *arg4);
int ipc_tb_solver_d03a4(int arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,uint16_t *arg4, int arg5,uint16_t arg6,uint16_t arg7);
void ipc_tb_solver_d04de(void);
void ipc_tb_solver_d04e3(void);
bool ipc_op2b_shm_alloc_record(uint32_t arg0);
uint16_t ipc_op2e_shm_swap_record(uint32_t arg0);
void ipc_shm_rec_d0702(int arg0,uint16_t arg1);
void ipc_shm_rec_d0726(int arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3);
uint16_t ipc_shm_rec_d07b4(uint16_t arg0);
uint16_t ipc_op2c_shm_free_record(uint32_t arg0);
uint16_t ipc_op2d_shm_lock_record(uint32_t arg0);
uint16_t ipc_op17_mcu_chan_activate(uint16_t arg0,uint32_t arg1);
uint16_t ipc_op18_mcu_chan_deactivate(uint32_t arg0);
uint16_t ipc_op19_mcu_chan_reset(uint32_t arg0);
uint16_t ipc_op1a_mcu_chan_commit(uint32_t arg0);
uint16_t ipc_op55_state_start_acq(uint32_t arg0);
void ipc_run_state_d1000(void);
uint16_t ipc_op53_state_pause_acq(void);
uint16_t ipc_op54_state_resume_acq(void);
void ipc_op56_state_stop_acq(uint32_t arg0);
void ipc_op57_state_reset_acq(uint32_t arg0);
uint16_t ipc_op59_state_single_shot(void);
uint16_t ipc_op5a_state_continuous(void);
uint16_t ipc_op5b_state_query_run(void);
uint16_t ipc_op32_diag_enter_extended(void);
uint16_t ipc_op31_diag_enter_exerciser(void);
void diag_main_impl(uint16_t arg0,int arg1,uint16_t arg2);
void diag_exec_cmd_dispatch_impl(void);
void diag_mon_monitor_dispatch_ef037(uint32_t arg0);
void diag_mon_monitor_dispatch_ef2b7(uint32_t arg0);
void diag_mon_monitor_dispatch_ef3ea(void);
void diag_mon_monitor_dispatch_ef3f8(void);
void diag_mon_monitor_dispatch_ef6a7(void);
void diag_exerciser_enter_impl(void);
void diag_mon_monitor_dispatch_ef6f2(void);
void diag_mon_monitor_dispatch_ef773(void);
void diag_mon_monitor_dispatch_ef7df(uint32_t arg0);
void diag_mon_monitor_dispatch_ef819(uint32_t arg0);
void diag_mon_monitor_dispatch_ef90c(void);
void diag_mon_monitor_dispatch_ef95c(void);
void diag_mon_monitor_dispatch_ef99d(void);
void diag_extended_enter_impl(void);
void diag_mon_monitor_dispatch_ef9d6(void);
void diag_mon_monitor_dispatch_efb25(void);
void diag_mon_monitor_dispatch_efc8e(void);
void run_power_on_self_test_impl(void);
void diag_mon_monitor_dispatch_efe53(void);
void diag_mon_monitor_dispatch_eff49(void);
uint16_t diag_mon_monitor_dispatch_f0038(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3);
uint16_t diag_mon_monitor_dispatch_f009f(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3,char *arg4);
uint16_t diag_mon_monitor_dispatch_f0147(uint16_t arg0,uint16_t arg1,uint16_t arg2,uint16_t arg3, uint16_t arg4);
uint16_t diag_mon_monitor_dispatch_f01b4(uint16_t arg0,uint16_t arg1,uint16_t *arg2);
uint16_t diag_mon_monitor_dispatch_f0212(uint16_t arg0,uint16_t arg1,uint16_t *arg2);
uint16_t diag_mon_monitor_dispatch_f0270(uint16_t arg0,uint16_t arg1,uint16_t *arg2);
uint16_t diag_mon_monitor_dispatch_f02d6(void);
uint16_t diag_mon_monitor_dispatch_f031d(char *arg0);
uint16_t diag_mon_monitor_dispatch_f0338(void);
uint16_t diag_mon_monitor_dispatch_f038e(uint16_t arg0);
uint16_t diag_mon_monitor_dispatch_f03dd(uint8_t arg0);
uint16_t diag_mon_monitor_dispatch_f042e(void);
void diag_mon_monitor_dispatch_f045e(void);
void diag_mon_monitor_dispatch_f0497(void);
void diag_mon_monitor_dispatch_f04cc(void);
void diag_mon_monitor_dispatch_f04dc(void);
void diag_init_globals_impl(void);
void diag_mon_monitor_dispatch_f0530(void);
void post_exec_if_messages_impl(uint16_t arg0,uint16_t *arg1);
void post_diag_rom_ram_shm_e1b3a(int *arg0);
void post_pcb_34bank_probe_impl(void);
void post_diag_rom_ram_shm_e224d(void);
void post_diag_rom_ram_shm_e225a(uint16_t arg0,uint16_t *arg1);
void post_diag_rom_ram_shm_e2656(uint16_t *arg0);
void post_diag_rom_ram_shm_e2844(uint16_t arg0,uint16_t *arg1);
void post_diag_ram28_head_e2ca7(uint16_t arg0,uint16_t *arg1);
void post_diag_rom_ram_shm_e2faa(void);
void post_diag_rom_ram_shm_e3096(uint16_t arg0,uint16_t *arg1);
void post_diag_rom_ram_shm_e33ae(uint16_t *arg0);
void post_diag_rom_ram_shm_e34f6(uint16_t arg0,uint16_t *arg1);
void post_diag_rom_ram_shm_e3ea4(uint16_t *arg0);
void post_diag_rom_ram_shm_e3f0c(int *arg0,uint16_t *arg1,uint16_t *arg2);
void post_diag_rom_ram_shm_e3f40(int *arg0,uint16_t *arg1,uint16_t *arg2);
void post_diag_rom_ram_shm_e3f74(int *arg0,uint16_t *arg1,uint16_t *arg2);
void post_diag_rom_ram_shm_e4007(uint16_t *arg0,uint16_t *arg1,uint16_t *arg2);
void post_diag_rom_ram_shm_e4065(uint16_t *arg0);
void post_diag_rom_ram_shm_e40f1(uint16_t *arg0);
void post_diag_rom_ram_shm_e4172(uint16_t *arg0);
void post_interrupts_pcb_impl(uint16_t arg0,uint16_t *arg1);
void post_diag_pic_timer_e7abe(void);
void post_diag_pic_timer_e7bdc(void);
void post_diag_pic_timer_e7c20(void);
void post_diag_pic_timer_e7c64(void);
void post_diag_pic_timer_e7ca8(void);
void post_diag_pic_timer_e7cb2(void);
void post_diag_pic_timer_e7ccf(void);
void post_diag_pic_timer_e7cec(void);
void post_diag_pic_timer_e7d09(void);
void post_diag_pic_timer_e7d26(void);
void post_diag_pic_timer_e7d43(void);
void post_diag_pic_timer_e7d60(void);
void post_diag_pic_timer_e7d7d(void);
void post_diag_pic_timer_e7d9a(uint32_t arg0,int arg1,uint32_t arg2);
void post_diag_pic_timer_e7df0(uint32_t arg0,int arg1,uint16_t *arg2);
void post_diag_pic_timer_e7ef6(uint8_t *arg0,int arg1,uint16_t *arg2);
void post_diag_pic_timer_e800e(uint16_t arg0,uint16_t *arg1);
void post_diag_pic_timer_e8273(uint16_t *arg0);
void post_timer0_impl(uint16_t *arg0);
void post_timer1_impl(uint16_t arg0,uint16_t *arg1);
void post_timer2_impl(uint16_t arg0,uint16_t *arg1);
void post_exec_if_ctrl_impl(uint16_t *arg0);
void post_exec_if_dma_impl(uint16_t *arg0);
void post_exec_if_data_lines_impl(uint16_t *arg0);
void post_diag_exec_if_ec313(uint16_t *arg0);
void post_exec_if_handshake_impl(uint16_t *arg0);
void post_diag_pipe_shm_ec77a(uint16_t *arg0);
void post_diag_pipe_shm_ec7ea(uint16_t *arg0);
void post_diag_pipe_shm_ec983(uint16_t arg0,uint16_t *arg1);
int post_diag_pipe_shm_ecd78(uint16_t arg0,uint16_t *arg1);
uint16_t diag_pipeline_shift_test_impl(uint16_t *arg0,uint16_t *arg1,uint16_t arg2,uint16_t arg3);
uint16_t post_diag_pipe_shm_ed54d(uint32_t arg0,uint16_t *arg1);
bool post_diag_pipe_shm_ed652(uint32_t arg0,uint32_t arg1);
uint16_t post_diag_pipe_shm_ed744(uint16_t arg0,uint32_t arg1,uint32_t arg2,uint32_t arg3, uint32_t arg4,uint32_t arg5,uint32_t arg6,uint32_t arg7);
uint16_t post_diag_pipe_shm_ed9d0(uint16_t *arg0,int *arg1,int *arg2,uint16_t arg3);
void post_diag_pipe_shm_edaca(int *arg0);
void post_diag_pipe_shm_edc48(uint16_t arg0,uint16_t *arg1);
void post_diag_pipe_shm_ede77(int *arg0);
void post_diag_pipe_shm_ee2e5(int *arg0);
void post_diag_pipe_shm_ee524(uint16_t *arg0);
void post_diag_pipe_shm_ee587(uint16_t arg0,uint16_t *arg1);
void post_diag_pipe_shm_ee7a4(uint16_t *arg0);
void post_diag_ram28_head_ee7ee(uint16_t *arg0);
void post_diag_pipe_shm_ee872(uint16_t arg0,uint16_t *arg1);
void ex_strobe_vco_e453f(int *arg0,int arg1,uint8_t *arg2);
void ex_strobe_vco_e45af(uint16_t *arg0,uint16_t *arg1,int arg2);
bool exerciser_measure_vco_freq(uint16_t arg0,int arg1,uint16_t *arg2);
bool exerciser_strobe_delay_apply(int arg0,uint16_t arg1,uint16_t arg2,int arg3,int arg4, uint16_t *arg5,uint16_t arg6);
uint16_t ex_strobe_vco_e4a41(uint16_t arg0,int arg1,int arg2,int arg3,uint32_t arg4);
void exerciser_shift_4bytes_impl(uint8_t arg0,uint8_t arg1,uint8_t arg2,uint8_t arg3);
void ex_strobe_vco_e5887(uint8_t *arg0,uint8_t *arg1,uint8_t *arg2,uint8_t *arg3);
void strobe_load_pipeline_impl(uint32_t arg0,uint32_t arg1,uint16_t *arg2);
int cal_adc_read_impl(void);
uint16_t ex_strobe_vco_e5a96(int arg0,uint16_t *arg1,uint16_t *arg2);
uint16_t ex_trig_head_e6f57(int arg0,uint16_t arg1,uint8_t *arg2);
void ex_trig_head_e6fed(uint16_t *arg0,uint16_t *arg1,int arg2);
void ex_trig_head_e7073(int *arg0);
void exerciser_sds_plot_impl(uint16_t arg0,uint16_t *arg1);
void ex_menu_plot_e8ad2(uint16_t arg0,uint16_t *arg1);
void ex_menu_plot_e9015(uint16_t arg0,uint16_t *arg1);
void ex_menu_plot_e98e2(uint16_t arg0,uint16_t *arg1);
void ex_menu_plot_e9bc1(uint16_t *arg0);
uint16_t ex_ram28_head_e9cdd(uint16_t arg0,uint16_t *arg1);
void ex_menu_plot_ea32c(void);
void corct_table_load_linear_impl(void);
void crt_seg_to_phys20_upper(void);
void ex_menu_plot_ea40a(void);
void crt_delay_ms_upper(int arg0);
uint32_t ex_menu_plot_ea478(uint16_t arg0,uint16_t arg1);
void ex_menu_plot_ea53f(uint16_t *arg0,int arg1,uint16_t *arg2,uint16_t *arg3);
void ex_menu_plot_ea613(char *arg0,char *arg1);
void ex_menu_plot_ea635(char *arg0,char *arg1);
void ex_menu_plot_ea66b(void);
void ex_menu_plot_ea686(void);
void ex_menu_plot_ea6a2(int arg0,uint8_t *arg1,uint32_t *arg2);
int ex_menu_plot_eaa09(uint32_t *arg0);
void ex_menu_plot_eaa63(int *arg0,int arg1,int arg2,uint16_t arg3,uint32_t *arg4,int *arg5);
void ex_menu_plot_eac42(uint8_t *arg0,int arg1,int arg2,int arg3,uint8_t arg4,int arg5 ,int *arg6);
void ex_menu_plot_ead41(uint16_t arg0);
void diag_mask_irq_upper(uint16_t arg0);
void ex_menu_plot_ead7d(void);

#endif /* TBC_INTERNAL_H */
