/**
 * @file bank1_internal.h
 * @brief Tektronix 11801 Executive Processor — Bank 1 Internal Prototypes,
 *        Segmented Memory/FPU Primitives & Common ROM Symbolic Calls.
 */
#ifndef TEK11801_EXP_BANK1_INTERNAL_H
#define TEK11801_EXP_BANK1_INTERNAL_H

#include <stdint.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* 80286 Real-Mode Segmented Memory & 80287 FPU Accessors */
extern uint8_t  mem_rd8(uint16_t seg, uint16_t off);
extern uint16_t mem_rd16(uint16_t seg, uint16_t off);
extern uint32_t mem_rd32(uint16_t seg, uint16_t off);
extern uint64_t mem_rd64(uint16_t seg, uint16_t off);
extern void     mem_wr8(uint16_t seg, uint16_t off, uint8_t val);
extern void     mem_wr16(uint16_t seg, uint16_t off, uint16_t val);
extern void     mem_wr32(uint16_t seg, uint16_t off, uint32_t val);
extern double   mem_fpu_rd32(uint16_t seg, uint16_t off);
extern double   mem_fpu_rd64(uint16_t seg, uint16_t off);
extern double   mem_fpu_rd32_bits(uint32_t bits);
extern double   mem_fpu_rd64_bits(uint64_t bits);
extern void     mem_fpu_wr32(uint16_t seg, uint16_t off, double val);
extern void     mem_fpu_wr64(uint16_t seg, uint16_t off, double val);
extern double   fpu_sqrt(double val);
extern uint16_t fpu_status_word(void);
extern uint16_t rot16(uint16_t val, uint8_t cnt);
extern void     mem_block_op(uint16_t dst_seg, uint16_t dst_off, uint16_t src_seg, uint16_t src_off, uint16_t count);
extern uint16_t call_far_rom(uint16_t seg, uint16_t off, uint16_t arg0, uint16_t arg1);
extern uint16_t call_bank1_api(uint16_t seg, uint16_t off, uint16_t a0, uint16_t a1, uint16_t a2, uint16_t a3);

/* Symbolic Common ROM (0xE0000..0xFFFFF) Entry Points */
extern uint16_t rom_aux_status_isr(uint16_t argc, ...);
extern uint16_t rom_beeper_alert(uint16_t argc, ...);
extern uint16_t rom_boot_entry(uint16_t argc, ...);
extern uint16_t rom_centronics_tx_isr(uint16_t argc, ...);
extern uint16_t rom_comm_read_with_abort(uint16_t argc, ...);
extern uint16_t rom_display_lock_update(uint16_t argc, ...);
extern uint16_t rom_display_unlock_update(uint16_t argc, ...);
extern uint16_t rom_dsy_ipc_ring_isr(uint16_t argc, ...);
extern uint16_t rom_duart_rs232_init(uint16_t argc, ...);
extern uint16_t rom_fatal_trap(uint16_t argc, ...);
extern uint16_t rom_fill_invalid_wfm(uint16_t argc, ...);
extern uint16_t rom_fletcher16_rom_chip(uint16_t argc, ...);
extern uint16_t rom_fpu_check_exception(uint16_t argc, ...);
extern uint16_t rom_fpu_init(uint16_t argc, ...);
extern uint16_t rom_fpu_load_i16(uint16_t argc, ...);
extern uint16_t rom_fpu_load_i32(uint16_t argc, ...);
extern uint16_t rom_fpu_load_u16(uint16_t argc, ...);
extern uint16_t rom_fpu_load_u32(uint16_t argc, ...);
extern uint16_t rom_fpu_round_f32(uint16_t argc, ...);
extern uint16_t rom_fpu_round_to_int16(uint16_t argc, ...);
extern uint16_t rom_fpu_status_to_flags(uint16_t argc, ...);
extern uint16_t rom_front_panel_knob_isr(uint16_t argc, ...);
extern uint16_t rom_gpib_9914_init(uint16_t argc, ...);
extern uint16_t rom_gpib_9914_isr(uint16_t argc, ...);
extern uint16_t rom_gpib_keyword_lookup(uint16_t argc, ...);
extern uint16_t rom_heap_init(uint16_t argc, ...);
extern uint16_t rom_inb(uint16_t argc, ...);
extern uint16_t rom_int_disable(uint16_t argc, ...);
extern uint16_t rom_int_enable(uint16_t argc, ...);
extern uint16_t rom_int_restore(uint16_t argc, ...);
extern uint16_t rom_inw(uint16_t argc, ...);
extern uint16_t rom_io_in16_ptr(uint16_t argc, ...);
extern uint16_t rom_io_in8_ptr(uint16_t argc, ...);
extern uint16_t rom_io_in8_u16ptr(uint16_t argc, ...);
extern uint16_t rom_io_out16(uint16_t argc, ...);
extern uint16_t rom_io_out8(uint16_t argc, ...);
extern uint16_t rom_ipc_master_isr(uint16_t argc, ...);
extern uint16_t rom_ipc_queue_create_a(uint16_t argc, ...);
extern uint16_t rom_ipc_queue_create_b(uint16_t argc, ...);
extern uint16_t rom_ipc_recv(uint16_t argc, ...);
extern uint16_t rom_ipc_send(uint16_t argc, ...);
extern uint16_t rom_isr_int22_sys_tick_50hz(uint16_t argc, ...);
extern uint16_t rom_isr_int24_ipc_master(uint16_t argc, ...);
extern uint16_t rom_isr_int26_centronics(uint16_t argc, ...);
extern uint16_t rom_isr_int27_spurious(uint16_t argc, ...);
extern uint16_t rom_isr_int28_wca_irq0(uint16_t argc, ...);
extern uint16_t rom_isr_int29_wca_irq1(uint16_t argc, ...);
extern uint16_t rom_isr_int2a_wca_irq2(uint16_t argc, ...);
extern uint16_t rom_isr_int2e_dsy_ipc(uint16_t argc, ...);
extern uint16_t rom_isr_int38_front_panel(uint16_t argc, ...);
extern uint16_t rom_isr_int3a_gpib_9914(uint16_t argc, ...);
extern uint16_t rom_isr_int3c_rs232_duart(uint16_t argc, ...);
extern uint16_t rom_isr_int3d_aux_diag(uint16_t argc, ...);
extern uint16_t rom_isr_int3e_aux_status(uint16_t argc, ...);
extern uint16_t rom_ivt_init(uint16_t argc, ...);
extern uint16_t rom_kbd_8279_init(uint16_t argc, ...);
extern uint16_t rom_kernel_cb_init(uint16_t argc, ...);
extern uint16_t rom_kernel_panic(uint16_t argc, ...);
extern uint16_t rom_kernel_start_vrtx(uint16_t argc, ...);
extern uint16_t rom_mem_pool_init(uint16_t argc, ...);
extern uint16_t rom_memcpy_bytes(uint16_t argc, ...);
extern uint16_t rom_memcpy_ds(uint16_t argc, ...);
extern uint16_t rom_memcpy_words(uint16_t argc, ...);
extern uint16_t rom_memset_bytes(uint16_t argc, ...);
extern uint16_t rom_mmu_pulse_strobe(uint16_t argc, ...);
extern uint16_t rom_outb(uint16_t argc, ...);
extern uint16_t rom_outw(uint16_t argc, ...);
extern uint16_t rom_pic_init_all(uint16_t argc, ...);
extern uint16_t rom_pit_init_50hz(uint16_t argc, ...);
extern uint16_t rom_post_bank_rom_cksum_hi(uint16_t argc, ...);
extern uint16_t rom_post_bank_rom_cksum_lo(uint16_t argc, ...);
extern uint16_t rom_post_bank_rom_loc_hi(uint16_t argc, ...);
extern uint16_t rom_post_bank_rom_loc_lo(uint16_t argc, ...);
extern uint16_t rom_post_display_led(uint16_t argc, ...);
extern uint16_t rom_post_fail_scope_loop(uint16_t argc, ...);
extern uint16_t rom_post_main(uint16_t argc, ...);
extern uint16_t rom_post_rom_cksum_hi(uint16_t argc, ...);
extern uint16_t rom_post_rom_cksum_lo(uint16_t argc, ...);
extern uint16_t rom_post_rom_loc_hi(uint16_t argc, ...);
extern uint16_t rom_post_rom_loc_lo(uint16_t argc, ...);
extern uint16_t rom_post_rom_wait_states(uint16_t argc, ...);
extern uint16_t rom_report_instrument_error(uint16_t argc, ...);
extern uint16_t rom_reset_vector(uint16_t argc, ...);
extern uint16_t rom_setjmp_exec(uint16_t argc, ...);
extern uint16_t rom_sprintf_b(uint16_t argc, ...);
extern uint16_t rom_sprintf_endptr(uint16_t argc, ...);
extern uint16_t rom_sprintf_fmt(uint16_t argc, ...);
extern uint16_t rom_sprintf_len(uint16_t argc, ...);
extern uint16_t rom_str_copy(uint16_t argc, ...);
extern uint16_t rom_str_len(uint16_t argc, ...);
extern uint16_t rom_str_ncopy(uint16_t argc, ...);
extern uint16_t rom_sub_E061_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E082_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E091_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E091_0127(uint16_t argc, ...);
extern uint16_t rom_sub_E0B7_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E0B7_005E(uint16_t argc, ...);
extern uint16_t rom_sub_E103_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E103_0037(uint16_t argc, ...);
extern uint16_t rom_sub_E125_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E125_009A(uint16_t argc, ...);
extern uint16_t rom_sub_E125_0136(uint16_t argc, ...);
extern uint16_t rom_sub_E125_01C3(uint16_t argc, ...);
extern uint16_t rom_sub_E14A_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E153_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E153_012F(uint16_t argc, ...);
extern uint16_t rom_sub_E18E_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E18E_0021(uint16_t argc, ...);
extern uint16_t rom_sub_E18E_02AD(uint16_t argc, ...);
extern uint16_t rom_sub_E18E_02CC(uint16_t argc, ...);
extern uint16_t rom_sub_E1D4_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E1D4_0092(uint16_t argc, ...);
extern uint16_t rom_sub_E1D4_012E(uint16_t argc, ...);
extern uint16_t rom_sub_E1D4_01E6(uint16_t argc, ...);
extern uint16_t rom_sub_E206_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E206_0067(uint16_t argc, ...);
extern uint16_t rom_sub_E206_009E(uint16_t argc, ...);
extern uint16_t rom_sub_E206_00EF(uint16_t argc, ...);
extern uint16_t rom_sub_E206_035B(uint16_t argc, ...);
extern uint16_t rom_sub_E206_0388(uint16_t argc, ...);
extern uint16_t rom_sub_E206_03C1(uint16_t argc, ...);
extern uint16_t rom_sub_E206_040D(uint16_t argc, ...);
extern uint16_t rom_sub_E206_0455(uint16_t argc, ...);
extern uint16_t rom_sub_E206_049D(uint16_t argc, ...);
extern uint16_t rom_sub_E206_04D5(uint16_t argc, ...);
extern uint16_t rom_sub_E206_051D(uint16_t argc, ...);
extern uint16_t rom_sub_E206_0579(uint16_t argc, ...);
extern uint16_t rom_sub_E206_05D5(uint16_t argc, ...);
extern uint16_t rom_sub_E206_060D(uint16_t argc, ...);
extern uint16_t rom_sub_E206_0659(uint16_t argc, ...);
extern uint16_t rom_sub_E206_06AA(uint16_t argc, ...);
extern uint16_t rom_sub_E206_06F2(uint16_t argc, ...);
extern uint16_t rom_sub_E206_073A(uint16_t argc, ...);
extern uint16_t rom_sub_E206_07A2(uint16_t argc, ...);
extern uint16_t rom_sub_E29D_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E29D_008A(uint16_t argc, ...);
extern uint16_t rom_sub_E2AC_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E2AC_00A2(uint16_t argc, ...);
extern uint16_t rom_sub_E2C3_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E2DA_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E50D_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E519_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E519_0069(uint16_t argc, ...);
extern uint16_t rom_sub_E519_00F7(uint16_t argc, ...);
extern uint16_t rom_sub_E519_0144(uint16_t argc, ...);
extern uint16_t rom_sub_E519_0196(uint16_t argc, ...);
extern uint16_t rom_sub_E539_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E539_0041(uint16_t argc, ...);
extern uint16_t rom_sub_E539_00A7(uint16_t argc, ...);
extern uint16_t rom_sub_E539_0131(uint16_t argc, ...);
extern uint16_t rom_sub_E55F_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E55F_00F5(uint16_t argc, ...);
extern uint16_t rom_sub_E55F_07A1(uint16_t argc, ...);
extern uint16_t rom_sub_E55F_0B73(uint16_t argc, ...);
extern uint16_t rom_sub_E55F_0BD4(uint16_t argc, ...);
extern uint16_t rom_sub_E55F_0C63(uint16_t argc, ...);
extern uint16_t rom_sub_E55F_0CE7(uint16_t argc, ...);
extern uint16_t rom_sub_E64C_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E64C_0023(uint16_t argc, ...);
extern uint16_t rom_sub_E673_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E673_0064(uint16_t argc, ...);
extern uint16_t rom_sub_E673_0123(uint16_t argc, ...);
extern uint16_t rom_sub_E6E8_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E6F9_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E70F_00A2(uint16_t argc, ...);
extern uint16_t rom_sub_E70F_039E(uint16_t argc, ...);
extern uint16_t rom_sub_E70F_044C(uint16_t argc, ...);
extern uint16_t rom_sub_E75E_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E769_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0044(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0353(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0506(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0645(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0858(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0946(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0AAD(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0BB5(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0CC0(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0D65(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_0F61(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1088(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1343(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1429(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_163A(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_17B1(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_18FA(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1918(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1950(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1967(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_199A(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_19EB(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1A7D(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1ABA(uint16_t argc, ...);
extern uint16_t rom_sub_E77C_1B84(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_001C(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_004C(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_00D7(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_018D(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_0219(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_0260(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_032B(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_07F3(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_08C9(uint16_t argc, ...);
extern uint16_t rom_sub_E93E_0AF1(uint16_t argc, ...);
extern uint16_t rom_sub_E9B8_0E50(uint16_t argc, ...);
extern uint16_t rom_sub_E9F5_0000(uint16_t argc, ...);
extern uint16_t rom_sub_E9F5_0C0D(uint16_t argc, ...);
extern uint16_t rom_sub_EAD2_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EAD2_0494(uint16_t argc, ...);
extern uint16_t rom_sub_EAD2_0757(uint16_t argc, ...);
extern uint16_t rom_sub_EAD2_079F(uint16_t argc, ...);
extern uint16_t rom_sub_EAD2_092D(uint16_t argc, ...);
extern uint16_t rom_sub_EAD2_09E1(uint16_t argc, ...);
extern uint16_t rom_sub_EAD2_0A26(uint16_t argc, ...);
extern uint16_t rom_sub_EB81_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EB81_00F4(uint16_t argc, ...);
extern uint16_t rom_sub_EB96_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EB96_0046(uint16_t argc, ...);
extern uint16_t rom_sub_EB96_0159(uint16_t argc, ...);
extern uint16_t rom_sub_EB96_026C(uint16_t argc, ...);
extern uint16_t rom_sub_EBBB_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EBD8_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EBD8_0277(uint16_t argc, ...);
extern uint16_t rom_sub_EBD8_03F6(uint16_t argc, ...);
extern uint16_t rom_sub_EC30_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EC39_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EC3E_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EC40_00AB(uint16_t argc, ...);
extern uint16_t rom_sub_EC40_011E(uint16_t argc, ...);
extern uint16_t rom_sub_EC40_023E(uint16_t argc, ...);
extern uint16_t rom_sub_EC40_02AC(uint16_t argc, ...);
extern uint16_t rom_sub_EC5D_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EC72_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EC72_0100(uint16_t argc, ...);
extern uint16_t rom_sub_EC72_027B(uint16_t argc, ...);
extern uint16_t rom_sub_EC72_02B9(uint16_t argc, ...);
extern uint16_t rom_sub_EC72_03D1(uint16_t argc, ...);
extern uint16_t rom_sub_EC72_03E8(uint16_t argc, ...);
extern uint16_t rom_sub_EC72_0417(uint16_t argc, ...);
extern uint16_t rom_sub_ECD2_011D(uint16_t argc, ...);
extern uint16_t rom_sub_ECEB_0000(uint16_t argc, ...);
extern uint16_t rom_sub_ECF2_0000(uint16_t argc, ...);
extern uint16_t rom_sub_ECF2_0029(uint16_t argc, ...);
extern uint16_t rom_sub_ECF2_006F(uint16_t argc, ...);
extern uint16_t rom_sub_ECF2_00AE(uint16_t argc, ...);
extern uint16_t rom_sub_ECF2_010F(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_003D(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_008B(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_00BE(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_00EF(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_0137(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_0174(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_01B1(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_022E(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_0267(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_02A0(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_02D3(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_04DF(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_0512(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_05D8(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_061C(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_06A4(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_06E8(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_072C(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_0770(uint16_t argc, ...);
extern uint16_t rom_sub_EEB5_07B2(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_02E4(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_0317(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_034A(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_037D(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_03E3(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_0416(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_0449(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_047C(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_0523(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_0564(uint16_t argc, ...);
extern uint16_t rom_sub_EEB8_0E50(uint16_t argc, ...);
extern uint16_t rom_sub_EEF3_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EF1B_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EF35_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EFAF_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EFBD_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EFC9_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EFD0_0000(uint16_t argc, ...);
extern uint16_t rom_sub_EFEB_0523(uint16_t argc, ...);
extern uint16_t rom_sub_EFEB_0565(uint16_t argc, ...);
extern uint16_t rom_sub_F069_0368(uint16_t argc, ...);
extern uint16_t rom_sub_F069_0426(uint16_t argc, ...);
extern uint16_t rom_sub_F0BB_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F0BB_0034(uint16_t argc, ...);
extern uint16_t rom_sub_F0BB_01A7(uint16_t argc, ...);
extern uint16_t rom_sub_F0BB_032A(uint16_t argc, ...);
extern uint16_t rom_sub_F0BB_0513(uint16_t argc, ...);
extern uint16_t rom_sub_F117_013D(uint16_t argc, ...);
extern uint16_t rom_sub_F117_018A(uint16_t argc, ...);
extern uint16_t rom_sub_F117_01D8(uint16_t argc, ...);
extern uint16_t rom_sub_F117_0233(uint16_t argc, ...);
extern uint16_t rom_sub_F117_028C(uint16_t argc, ...);
extern uint16_t rom_sub_F117_030A(uint16_t argc, ...);
extern uint16_t rom_sub_F117_0345(uint16_t argc, ...);
extern uint16_t rom_sub_F117_0367(uint16_t argc, ...);
extern uint16_t rom_sub_F117_04C8(uint16_t argc, ...);
extern uint16_t rom_sub_F117_05CB(uint16_t argc, ...);
extern uint16_t rom_sub_F117_0638(uint16_t argc, ...);
extern uint16_t rom_sub_F117_07FF(uint16_t argc, ...);
extern uint16_t rom_sub_F117_0997(uint16_t argc, ...);
extern uint16_t rom_sub_F1C8_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F1C8_0060(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0023(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_008B(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_00DD(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_052C(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0898(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_099B(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0A9B(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0B64(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0BAC(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0CA8(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0E1D(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0E2D(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0E40(uint16_t argc, ...);
extern uint16_t rom_sub_F1D1_0E53(uint16_t argc, ...);
extern uint16_t rom_sub_F2EB_014F(uint16_t argc, ...);
extern uint16_t rom_sub_F2EB_048E(uint16_t argc, ...);
extern uint16_t rom_sub_F2EB_059E(uint16_t argc, ...);
extern uint16_t rom_sub_F2EB_0612(uint16_t argc, ...);
extern uint16_t rom_sub_F2EB_061E(uint16_t argc, ...);
extern uint16_t rom_sub_F2EB_062A(uint16_t argc, ...);
extern uint16_t rom_sub_F2EB_0633(uint16_t argc, ...);
extern uint16_t rom_sub_F36F_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F487_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F487_005F(uint16_t argc, ...);
extern uint16_t rom_sub_F487_0084(uint16_t argc, ...);
extern uint16_t rom_sub_F487_01B7(uint16_t argc, ...);
extern uint16_t rom_sub_F487_01ED(uint16_t argc, ...);
extern uint16_t rom_sub_F4AC_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F4AC_0009(uint16_t argc, ...);
extern uint16_t rom_sub_F4AC_0012(uint16_t argc, ...);
extern uint16_t rom_sub_F4AC_0106(uint16_t argc, ...);
extern uint16_t rom_sub_F4AC_0126(uint16_t argc, ...);
extern uint16_t rom_sub_F4C5_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F4C5_0096(uint16_t argc, ...);
extern uint16_t rom_sub_F4C5_010A(uint16_t argc, ...);
extern uint16_t rom_sub_F4C5_0184(uint16_t argc, ...);
extern uint16_t rom_sub_F509_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F509_0039(uint16_t argc, ...);
extern uint16_t rom_sub_F509_012B(uint16_t argc, ...);
extern uint16_t rom_sub_F523_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F523_00B9(uint16_t argc, ...);
extern uint16_t rom_sub_F523_00F2(uint16_t argc, ...);
extern uint16_t rom_sub_F523_0112(uint16_t argc, ...);
extern uint16_t rom_sub_F523_025A(uint16_t argc, ...);
extern uint16_t rom_sub_F523_0352(uint16_t argc, ...);
extern uint16_t rom_sub_F523_03C6(uint16_t argc, ...);
extern uint16_t rom_sub_F523_049B(uint16_t argc, ...);
extern uint16_t rom_sub_F576_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F576_0046(uint16_t argc, ...);
extern uint16_t rom_sub_F576_00CC(uint16_t argc, ...);
extern uint16_t rom_sub_F576_01DC(uint16_t argc, ...);
extern uint16_t rom_sub_F576_023B(uint16_t argc, ...);
extern uint16_t rom_sub_F576_0273(uint16_t argc, ...);
extern uint16_t rom_sub_F576_0302(uint16_t argc, ...);
extern uint16_t rom_sub_F5CD_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F5D8_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F5D8_004F(uint16_t argc, ...);
extern uint16_t rom_sub_F5D8_00CA(uint16_t argc, ...);
extern uint16_t rom_sub_F5D8_0130(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0020(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0040(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0060(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0080(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_00A0(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_039A(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_05EB(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_06D1(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_078E(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_093C(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0A17(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0AB2(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0B4F(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0B61(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0B73(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0B83(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0C6E(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0DD8(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0E4A(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0E99(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0F0E(uint16_t argc, ...);
extern uint16_t rom_sub_F5F3_0F3C(uint16_t argc, ...);
extern uint16_t rom_sub_F706_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F706_0020(uint16_t argc, ...);
extern uint16_t rom_sub_F706_0179(uint16_t argc, ...);
extern uint16_t rom_sub_F74C_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F74C_0039(uint16_t argc, ...);
extern uint16_t rom_sub_F74C_0086(uint16_t argc, ...);
extern uint16_t rom_sub_F76E_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F778_00C9(uint16_t argc, ...);
extern uint16_t rom_sub_F778_00F1(uint16_t argc, ...);
extern uint16_t rom_sub_F778_011A(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_005E(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_0070(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_010E(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_02A5(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_02D8(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_030F(uint16_t argc, ...);
extern uint16_t rom_sub_F78E_0349(uint16_t argc, ...);
extern uint16_t rom_sub_F7C9_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F7C9_0009(uint16_t argc, ...);
extern uint16_t rom_sub_F7CB_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F7CB_0009(uint16_t argc, ...);
extern uint16_t rom_sub_F7CB_0019(uint16_t argc, ...);
extern uint16_t rom_sub_F7CB_002F(uint16_t argc, ...);
extern uint16_t rom_sub_F7D0_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F7D0_0031(uint16_t argc, ...);
extern uint16_t rom_sub_F7D0_006B(uint16_t argc, ...);
extern uint16_t rom_sub_F7DA_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F7DA_0028(uint16_t argc, ...);
extern uint16_t rom_sub_F7DE_00A7(uint16_t argc, ...);
extern uint16_t rom_sub_F7DE_00CB(uint16_t argc, ...);
extern uint16_t rom_sub_F7DE_00EF(uint16_t argc, ...);
extern uint16_t rom_sub_F7DE_0113(uint16_t argc, ...);
extern uint16_t rom_sub_F7F2_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F7F2_0029(uint16_t argc, ...);
extern uint16_t rom_sub_F7F8_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F7F8_0018(uint16_t argc, ...);
extern uint16_t rom_sub_F7FE_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F800_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F818_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F820_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F82B_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F83A_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F83A_0435(uint16_t argc, ...);
extern uint16_t rom_sub_F8B7_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F8BB_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F8BE_0B03(uint16_t argc, ...);
extern uint16_t rom_sub_F8BE_0BAA(uint16_t argc, ...);
extern uint16_t rom_sub_F988_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F98B_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F98B_0024(uint16_t argc, ...);
extern uint16_t rom_sub_F98B_0050(uint16_t argc, ...);
extern uint16_t rom_sub_F98B_0077(uint16_t argc, ...);
extern uint16_t rom_sub_F98B_0102(uint16_t argc, ...);
extern uint16_t rom_sub_F98B_0131(uint16_t argc, ...);
extern uint16_t rom_sub_F98B_0164(uint16_t argc, ...);
extern uint16_t rom_sub_F9A4_0030(uint16_t argc, ...);
extern uint16_t rom_sub_F9A4_0040(uint16_t argc, ...);
extern uint16_t rom_sub_F9A4_0118(uint16_t argc, ...);
extern uint16_t rom_sub_F9A4_01A8(uint16_t argc, ...);
extern uint16_t rom_sub_F9C3_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F9C6_0004(uint16_t argc, ...);
extern uint16_t rom_sub_F9CA_00A6(uint16_t argc, ...);
extern uint16_t rom_sub_F9CA_00C9(uint16_t argc, ...);
extern uint16_t rom_sub_F9CA_013E(uint16_t argc, ...);
extern uint16_t rom_sub_F9CA_016E(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_0014(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_0028(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_003C(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_0064(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_0078(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_008C(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_00A0(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_00B4(uint16_t argc, ...);
extern uint16_t rom_sub_F9E6_00D4(uint16_t argc, ...);
extern uint16_t rom_sub_F9EB_0000(uint16_t argc, ...);
extern uint16_t rom_sub_F9F4_000E(uint16_t argc, ...);
extern uint16_t rom_sub_FACA_0000(uint16_t argc, ...);
extern uint16_t rom_sub_FACA_0052(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0000(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0051(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0085(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_00D3(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_010C(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0149(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0182(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_01BB(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_01FD(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_023F(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_028D(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_02CF(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_030B(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_033F(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0373(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_03B0(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_03E9(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0422(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_045B(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0494(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_04C7(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0503(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_053C(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_057B(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_05CB(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_060A(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_06E9(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0728(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0B60(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0C28(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0C38(uint16_t argc, ...);
extern uint16_t rom_sub_FAD2_0D2E(uint16_t argc, ...);
extern uint16_t rom_sub_FBB0_0000(uint16_t argc, ...);
extern uint16_t rom_sub_FBB0_0024(uint16_t argc, ...);
extern uint16_t rom_sub_FBB0_0048(uint16_t argc, ...);
extern uint16_t rom_sub_FBB0_006C(uint16_t argc, ...);
extern uint16_t rom_sub_FBD8_0000(uint16_t argc, ...);
extern uint16_t rom_sub_FBD8_0330(uint16_t argc, ...);
extern uint16_t rom_sub_FBD8_062B(uint16_t argc, ...);
extern uint16_t rom_sub_FBD8_085E(uint16_t argc, ...);
extern uint16_t rom_sub_FBD8_0891(uint16_t argc, ...);
extern uint16_t rom_switch_ram_bank(uint16_t argc, ...);
extern uint16_t rom_switch_rom_bank(uint16_t argc, ...);
extern uint16_t rom_task01_sys_supervisor(uint16_t argc, ...);
extern uint16_t rom_task02_ipc_handler(uint16_t argc, ...);
extern uint16_t rom_task04_idle_main(uint16_t argc, ...);
extern uint16_t rom_task05_realtime_acq(uint16_t argc, ...);
extern uint16_t rom_task06_wca_manager(uint16_t argc, ...);
extern uint16_t rom_task08_dsy_manager(uint16_t argc, ...);
extern uint16_t rom_task10_comm_router_a(uint16_t argc, ...);
extern uint16_t rom_task11_gpib_protocol(uint16_t argc, ...);
extern uint16_t rom_task13_comm_router_b(uint16_t argc, ...);
extern uint16_t rom_task15_rs232_driver(uint16_t argc, ...);
extern uint16_t rom_timer_elapsed_ms(uint16_t argc, ...);
extern uint16_t rom_timer_get_hires_us(uint16_t argc, ...);
extern uint16_t rom_timer_get_uptime_ms(uint16_t argc, ...);
extern uint16_t rom_trampoline_b1_aae8_0009(uint16_t argc, ...);
extern uint16_t rom_vrtx_get_tid(uint16_t argc, ...);
extern uint16_t rom_vrtx_go(uint16_t argc, ...);
extern uint16_t rom_vrtx_gtime(uint16_t argc, ...);
extern uint16_t rom_vrtx_init(uint16_t argc, ...);
extern uint16_t rom_vrtx_lock(uint16_t argc, ...);
extern uint16_t rom_vrtx_qcreate(uint16_t argc, ...);
extern uint16_t rom_vrtx_qpost(uint16_t argc, ...);
extern uint16_t rom_vrtx_restart_task(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_accept(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_gblock(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_getc(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_gtime(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_lock(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_pcreate(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_pend(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_pextend(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_post(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_putc(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_qaccept(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_qcreate(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_qinquiry(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_qpend(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_qpost(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_rblock(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_stime(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tcreate(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tdelay(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tdelete(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tinquiry(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tpriority(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tresume(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tslice(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_tsuspend(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_unlock(uint16_t argc, ...);
extern uint16_t rom_vrtx_sc_waitc(uint16_t argc, ...);
extern uint16_t rom_vrtx_sem_pend(uint16_t argc, ...);
extern uint16_t rom_vrtx_sem_post(uint16_t argc, ...);
extern uint16_t rom_vrtx_syscall_entry(uint16_t argc, ...);
extern uint16_t rom_vrtx_task_barrier(uint16_t argc, ...);
extern uint16_t rom_vrtx_task_sleep(uint16_t argc, ...);
extern uint16_t rom_vrtx_task_yield(uint16_t argc, ...);
extern uint16_t rom_vrtx_tcreate_hook(uint16_t argc, ...);
extern uint16_t rom_vrtx_tdelete_self(uint16_t argc, ...);
extern uint16_t rom_vrtx_tpriority(uint16_t argc, ...);
extern uint16_t rom_vrtx_tresume(uint16_t argc, ...);
extern uint16_t rom_vrtx_tsuspend_self(uint16_t argc, ...);
extern uint16_t rom_vrtx_tswitch_hook(uint16_t argc, ...);
extern uint16_t rom_vrtx_ui_enter(uint16_t argc, ...);
extern uint16_t rom_vrtx_ui_exit(uint16_t argc, ...);
extern uint16_t rom_vrtx_ui_rxchr(uint16_t argc, ...);
extern uint16_t rom_vrtx_ui_timer(uint16_t argc, ...);
extern uint16_t rom_vrtx_ui_txrdy(uint16_t argc, ...);
extern uint16_t rom_vrtx_unlock(uint16_t argc, ...);
extern uint16_t rom_vrtx_wake_task(uint16_t argc, ...);
extern uint16_t rom_vsprintf_core(uint16_t argc, ...);
extern uint16_t rom_wca_driver_init(uint16_t argc, ...);
extern uint16_t rom_wca_hw_clear(uint16_t argc, ...);
extern uint16_t rom_wca_irq0_handler(uint16_t argc, ...);
extern uint16_t rom_wca_irq1_handler(uint16_t argc, ...);
extern uint16_t rom_wca_irq2_handler(uint16_t argc, ...);
extern uint16_t rom_wca_tick_50hz(uint16_t argc, ...);

/* Bank 1 Refactored Function Prototypes (1,433 lifted + 32 handcrafted = 1,465) */
uint16_t meas_global_init_fields(void); /* 8006:0000 (0x80060) */
uint16_t param_meas_global_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 8006:00D1 (0x80131) */
uint16_t param_meas_global_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 8006:01AB (0x8020B) */
uint16_t meas_global_set_state(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 8006:0378 (0x803D8) */
uint16_t meas_global_process(uint16_t meas_id, uint16_t chan_id); /* 8006:0393 (0x803F3) */
uint16_t meas_global_coord(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 8006:0416 (0x80476) */
uint16_t meas_global_process_2(void); /* 8006:0533 (0x80593) */
uint16_t meas_global_get_state(void); /* 8006:05AC (0x8060C) */
uint16_t meas_diag_task_entry(void); /* 8061:0000 (0x80610) */
uint16_t meas_aux3_fpu_calc(void); /* 8073:0000 (0x80730) */
uint16_t param_meas_aux3_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 8073:0275 (0x809A5) */
uint16_t param_meas_aux3_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 8073:048B (0x80BBB) */
uint16_t meas_aux3_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 8073:0521 (0x80C51) */
uint16_t meas_aux3_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 8073:0557 (0x80C87) */
uint16_t meas_aux1_process(void); /* 80EF:0000 (0x80EF0) */
uint16_t param_meas_aux1_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 80EF:004E (0x80F3E) */
uint16_t param_meas_aux1_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 80EF:0139 (0x81029) */
uint16_t meas_aux1_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 80EF:01EC (0x810DC) */
uint16_t meas_slot_set_state(void); /* 8112:0000 (0x81120) */
uint16_t meas_slot_eval(uint16_t meas_id); /* 8112:0027 (0x81147) */
uint16_t param_meas_slot_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 8112:006E (0x8118E) */
uint16_t meas_slot_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* 8112:00A2 (0x811C2) */
uint16_t param_meas_slot_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 8112:00F8 (0x81218) */
uint16_t meas_slot_process_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* 8112:012C (0x8124C) */
uint16_t meas_slot_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 8112:0197 (0x812B7) */
uint16_t meas_slot_copy_buf_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 8112:0229 (0x81349) */
uint16_t meas_slot_process_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 8112:02C8 (0x813E8) */
uint16_t meas_slot_process_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* 8112:0305 (0x81425) */
uint16_t meas_aux2_fpu_calc(void); /* 814C:0000 (0x814C0) */
uint16_t param_meas_aux2_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 814C:00A6 (0x81566) */
uint16_t param_meas_aux2_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 814C:01F6 (0x816B6) */
uint16_t meas_aux2_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 814C:0394 (0x81854) */
uint16_t meas_type_get_state(void); /* 8189:0000 (0x81890) */
uint16_t param_meas_type_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 8189:0009 (0x81899) */
uint16_t param_meas_type_set(void); /* 8189:00B5 (0x81945) */
uint16_t meas_type_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 8189:00BE (0x8194E) */
uint16_t meas_limit_fpu_calc(uint16_t meas_id); /* 81F6:0000 (0x81F60) */
uint16_t meas_limit_set_state(void); /* 81F6:0051 (0x81FB1) */
uint16_t param_meas_limit_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 81F6:0078 (0x81FD8) */
uint16_t meas_limit_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* 81F6:00AC (0x8200C) */
uint16_t param_meas_limit_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 81F6:010E (0x8206E) */
uint16_t meas_limit_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* 81F6:0142 (0x820A2) */
uint16_t meas_limit_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 81F6:01B2 (0x82112) */
uint16_t meas_limit_copy_buf_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 81F6:0252 (0x821B2) */
uint16_t meas_val_fpu_calc(void); /* 822B:0000 (0x822B0) */
uint16_t param_meas_val_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 822B:0070 (0x82320) */
uint16_t param_meas_val_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 822B:0134 (0x823E4) */
uint16_t meas_val_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 822B:02A5 (0x82555) */
uint16_t meas_val_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* 822B:02E0 (0x82590) */
uint16_t meas_val_coord(uint16_t meas_id); /* 822B:0365 (0x82615) */
uint16_t meas_val_coord_2(uint16_t meas_id); /* 822B:03E1 (0x82691) */
uint16_t meas_val_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 822B:045D (0x8270D) */
uint16_t meas_val_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* 822B:0579 (0x82829) */
uint16_t meas_desc_fpu_calc(void); /* 828F:0000 (0x828F0) */
uint16_t meas_desc_fpu_calc_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 828F:00E8 (0x829D8) */
uint16_t param_meas_desc_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 828F:01EE (0x82ADE) */
uint16_t param_meas_desc_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 828F:0560 (0x82E50) */
uint16_t meas_desc_get_record(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 828F:09DA (0x832CA) */
uint16_t meas_desc_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 828F:0B9C (0x8348C) */
uint16_t meas_desc_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 828F:0CF1 (0x835E1) */
uint16_t meas_desc_fpu_scale_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 828F:0DD2 (0x836C2) */
uint16_t meas_desc_fpu_scale_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 828F:0EB3 (0x837A3) */
uint16_t meas_desc_fpu_scale_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 828F:0F95 (0x83885) */
uint16_t meas_desc_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 828F:1077 (0x83967) */
uint16_t disp_sync_init_fields(void); /* 83AA:0000 (0x83AA0) */
void display_sync_state(void); /* 83AA:0211 (0x83CB1) */
uint16_t exec_cmd_020_disp_region_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 83E9:0000 (0x83E90) */
uint16_t exec_cmd_021_disp_region_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 83E9:00B3 (0x83F43) */
uint16_t disp_region_query_param(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 83E9:019E (0x8402E) */
uint16_t disp_cursor_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* 8412:0000 (0x84120) */
uint16_t disp_cursor_fpu_scale_2(uint16_t meas_id); /* 8412:0077 (0x84197) */
void trace_mgr_init(void); /* 8424:0000 (0x84240) */
uint16_t disp_attr_apply_param(uint16_t win_id, uint16_t elem_id); /* 8434:0000 (0x84340) */
uint16_t exec_cmd_261_disp_attr_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 8434:002C (0x8436C) */
uint16_t exec_cmd_023_disp_flag_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 843C:0000 (0x843C0) */
uint16_t exec_cmd_024_disp_flag_apply_param(void); /* 843C:002D (0x843ED) */
uint16_t exec_cmd_015_disp_mode_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 8443:0000 (0x84430) */
uint16_t exec_cmd_022_disp_clear_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 8448:0000 (0x84480) */
uint16_t exec_cmd_223_disp_ctrl_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 844B:0000 (0x844B0) */
uint16_t exec_cmd_222_disp_ctrl_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 844B:002D (0x844DD) */
uint16_t exec_cmd_078_disp_ctrl_dispatch(uint16_t msg_off, uint16_t msg_seg); /* 844B:005A (0x8450A) */
uint16_t exec_cmd_265_disp_frame_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 8460:0000 (0x84600) */
uint16_t exec_cmd_266_disp_frame_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 8460:0087 (0x84687) */
uint16_t disp_frame_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 8460:017C (0x8477C) */
uint16_t exec_cmd_168_panic_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 847E:0000 (0x847E0) */
uint16_t exec_cmd_169_panic_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 847E:0096 (0x84876) */
uint16_t exec_cmd_167_panic_dispatch(uint16_t msg_off, uint16_t msg_seg); /* 847E:016C (0x8494C) */
uint16_t exec_cmd_090_panic_fmt_ipc_send(uint16_t msg_off); /* 84D4:0000 (0x84D40) */
uint16_t exec_cmd_175_disp_query_a_get_state(uint16_t msg_off, uint16_t msg_seg); /* 84ED:0000 (0x84ED0) */
uint16_t exec_cmd_164_disp_query_b_process(uint16_t msg_off, uint16_t msg_seg); /* 84F0:0000 (0x84F00) */
uint16_t exec_cmd_321_disp_query_c_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 84F6:0000 (0x84F60) */
uint16_t exec_cmd_298_disp_query_d_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 84FC:0000 (0x84FC0) */
uint16_t disp_query_e_ipc_send(void); /* 8505:0000 (0x85050) */
uint16_t exec_cmd_055_disp_query_f_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 850E:0000 (0x850E0) */
uint16_t exec_cmd_144_disp_query_g_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* 8517:0000 (0x85170) */
uint16_t exec_cmd_134_disp_query_h_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 8522:0000 (0x85220) */
uint16_t exec_cmd_184_graticule_geom_dispatch(void); /* 8537:0000 (0x85370) */
uint16_t exec_cmd_185_graticule_geom_process(uint16_t msg_off, uint16_t msg_seg); /* 8537:004D (0x853BD) */
uint16_t exec_cmd_186_graticule_geom_process(uint16_t msg_off, uint16_t msg_seg); /* 8537:00A3 (0x85413) */
uint16_t exec_cmd_187_graticule_geom_process(void); /* 8537:00EC (0x8545C) */
uint16_t exec_cmd_188_graticule_geom_process(void); /* 8537:0124 (0x85494) */
uint16_t exec_cmd_191_graticule_geom_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8537:0158 (0x854C8) */
void graticule_init(void); /* 8537:017A (0x854EA) */
uint16_t graticule_grid_process(void); /* 8550:0000 (0x85500) */
uint16_t exec_cmd_118_graticule_tick_process(uint16_t msg_off, uint16_t msg_seg); /* 8557:0000 (0x85570) */
uint16_t exec_cmd_119_graticule_tick_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8557:0045 (0x855B5) */
uint16_t exec_cmd_120_graticule_tick_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8557:0067 (0x855D7) */
uint16_t exec_cmd_123_graticule_tick_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 8557:0089 (0x855F9) */
uint16_t exec_cmd_124_graticule_tick_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 8557:0119 (0x85689) */
uint16_t exec_cmd_034_disp_list_process(uint16_t msg_off, uint16_t msg_seg); /* 8579:0000 (0x85790) */
uint16_t exec_cmd_035_disp_list_process(uint16_t msg_off, uint16_t msg_seg); /* 8579:008B (0x8581B) */
uint16_t exec_cmd_036_disp_list_get_state(void); /* 8579:00F1 (0x85881) */
uint16_t exec_cmd_037_disp_list_get_state(void); /* 8579:00FA (0x8588A) */
uint16_t exec_cmd_038_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8579:0103 (0x85893) */
uint16_t exec_cmd_039_disp_list_process(void); /* 8579:0125 (0x858B5) */
uint16_t exec_cmd_040_disp_list_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8579:0159 (0x858E9) */
uint16_t exec_cmd_041_disp_list_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* 8579:01CC (0x8595C) */
uint16_t exec_cmd_042_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8579:0275 (0x85A05) */
uint16_t exec_cmd_043_disp_list_process(void); /* 8579:0297 (0x85A27) */
uint16_t exec_cmd_044_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8579:02CB (0x85A5B) */
uint16_t exec_cmd_045_disp_list_dispatch(void); /* 8579:02ED (0x85A7D) */
uint16_t exec_cmd_046_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8579:033B (0x85ACB) */
uint16_t exec_cmd_047_disp_list_dispatch(void); /* 8579:035D (0x85AED) */
uint16_t exec_cmd_048_disp_list_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8579:03AB (0x85B3B) */
uint16_t exec_cmd_049_disp_list_fpu_compare(void); /* 8579:04D1 (0x85C61) */
uint16_t exec_cmd_050_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8579:0537 (0x85CC7) */
uint16_t exec_cmd_051_disp_list_process(void); /* 8579:0559 (0x85CE9) */
uint16_t exec_cmd_063_disp_list_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8579:058F (0x85D1F) */
void display_list_init(void); /* 8579:05B1 (0x85D41) */
uint16_t exec_cmd_135_disp_elem_dispatch(uint16_t msg_off, uint16_t msg_seg); /* 85ED:0000 (0x85ED0) */
uint16_t exec_cmd_136_disp_elem_get_state(uint16_t msg_off, uint16_t msg_seg); /* 85ED:001F (0x85EEF) */
uint16_t exec_cmd_137_disp_elem_get_state(uint16_t msg_off, uint16_t msg_seg); /* 85ED:0041 (0x85F11) */
uint16_t exec_cmd_138_disp_elem_dispatch(uint16_t msg_off, uint16_t msg_seg); /* 85ED:0063 (0x85F33) */
uint16_t exec_cmd_139_disp_elem_process(uint16_t msg_off, uint16_t msg_seg); /* 85ED:00CC (0x85F9C) */
uint16_t exec_cmd_140_disp_elem_get_state(uint16_t msg_off, uint16_t msg_seg); /* 85ED:0100 (0x85FD0) */
uint16_t exec_cmd_141_disp_elem_process(uint16_t msg_off, uint16_t msg_seg); /* 85ED:0122 (0x85FF2) */
uint16_t exec_cmd_142_disp_elem_process(uint16_t msg_off, uint16_t msg_seg); /* 85ED:0206 (0x860D6) */
uint16_t exec_cmd_143_disp_elem_get_state(void); /* 85ED:0317 (0x861E7) */
uint16_t disp_elem_get_state(uint16_t win_id); /* 85ED:0342 (0x86212) */
uint16_t disp_elem_process(uint16_t win_id); /* 85ED:0360 (0x86230) */
uint16_t disp_elem_process_2(uint16_t win_id); /* 85ED:0381 (0x86251) */
uint16_t disp_elem_fpu_calc(uint16_t wfm_id); /* 85ED:03A2 (0x86272) */
uint16_t disp_elem_process_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y); /* 85ED:040A (0x862DA) */
uint16_t disp_elem_process_4(uint16_t win_id); /* 85ED:043D (0x8630D) */
uint16_t disp_elem_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 85ED:045E (0x8632E) */
uint16_t disp_elem_process_5(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val); /* 85ED:04B7 (0x86387) */
uint16_t disp_elem_eval(uint16_t win_id, uint16_t elem_id); /* 85ED:050D (0x863DD) */
uint16_t disp_elem_eval_2(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 85ED:05A0 (0x86470) */
uint16_t disp_elem_process_6(void); /* 85ED:05F5 (0x864C5) */
uint16_t disp_elem_process_7(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 85ED:0660 (0x86530) */
uint16_t disp_elem_eval_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 85ED:06BF (0x8658F) */
uint16_t disp_elem_eval_4(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 85ED:070A (0x865DA) */
uint16_t disp_elem_process_8(void); /* 85ED:0755 (0x86625) */
uint16_t disp_elem_process_9(void); /* 85ED:0818 (0x866E8) */
uint16_t disp_elem_process_10(void); /* 85ED:08C8 (0x86798) */
uint16_t disp_elem_fpu_calc_3(uint16_t wfm_id); /* 85ED:0978 (0x86848) */
uint16_t disp_elem_fpu_calc_4(uint16_t wfm_id); /* 85ED:09BA (0x8688A) */
uint16_t disp_elem_fpu_calc_5(uint16_t wfm_id); /* 85ED:09FC (0x868CC) */
uint16_t ui_timer_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 8694:0000 (0x86940) */
uint16_t ui_timer_process(void); /* 8694:0048 (0x86988) */
uint16_t ui_timer_fpu_calc(uint16_t wfm_id); /* 8694:00B1 (0x869F1) */
uint16_t ui_timer_fpu_calc_2(uint16_t wfm_id); /* 8694:00E0 (0x86A20) */
uint16_t ui_timer_process_2(void); /* 8694:0103 (0x86A43) */
uint16_t ui_timer_fpu_calc_3(uint16_t wfm_id); /* 8694:016E (0x86AAE) */
uint16_t ui_timer_process_3(void); /* 8694:0191 (0x86AD1) */
uint16_t ui_timer_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off); /* 8694:0202 (0x86B42) */
uint16_t ui_timer_process_4(void); /* 8694:0234 (0x86B74) */
uint16_t ui_timer_process_5(void); /* 8694:02A2 (0x86BE2) */
uint16_t ui_timer_process_6(void); /* 8694:0313 (0x86C53) */
uint16_t ui_timer_process_7(void); /* 8694:0384 (0x86CC4) */
uint16_t ui_timer_query_param(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val); /* 8694:03F5 (0x86D35) */
uint16_t ui_timer_process_8(void); /* 8694:0474 (0x86DB4) */
uint16_t ui_timer_process_9(uint16_t win_id, uint16_t elem_id); /* 8694:0518 (0x86E58) */
void ui_notify_change(void); /* 86EC:0000 (0x86EC0) */
uint16_t ui_notify_init_fields(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val); /* 86EC:02E7 (0x871A7) */
uint16_t ui_notify_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 86EC:039E (0x8725E) */
uint16_t ui_notify_eval_2(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 86EC:03F8 (0x872B8) */
uint16_t ui_notify_get_state(void); /* 86EC:0452 (0x87312) */
uint16_t exec_cmd_133_ui_notify_dispatch(uint16_t msg_off, uint16_t msg_seg); /* 86EC:0460 (0x87320) */
uint16_t ui_notify_eval_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 86EC:0567 (0x87427) */
uint16_t ui_notify_set_state(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 86EC:0595 (0x87455) */
uint16_t ui_readout_process(void); /* 878D:0000 (0x878D0) */
uint16_t ui_readout_process_2(void); /* 878D:0092 (0x87962) */
uint16_t ui_readout_process_3(void); /* 878D:0124 (0x879F4) */
uint16_t ui_readout_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* 878D:01B6 (0x87A86) */
uint16_t ui_readout_coord(void); /* 878D:01FE (0x87ACE) */
uint16_t ui_readout_process_4(void); /* 878D:02B1 (0x87B81) */
uint16_t ui_readout_process_5(void); /* 878D:0343 (0x87C13) */
uint16_t ui_readout_process_6(void); /* 878D:03D5 (0x87CA5) */
uint16_t ui_readout_process_7(void); /* 878D:0461 (0x87D31) */
uint16_t ui_readout_process_8(void); /* 878D:04F0 (0x87DC0) */
uint16_t ui_readout_process_9(void); /* 878D:0582 (0x87E52) */
uint16_t ui_readout_process_10(void); /* 878D:0614 (0x87EE4) */
uint16_t ui_readout_process_11(void); /* 878D:06A6 (0x87F76) */
uint16_t ui_readout_process_12(void); /* 878D:0738 (0x88008) */
uint16_t ui_readout_process_13(void); /* 878D:07CA (0x8809A) */
uint16_t ui_readout_process_14(void); /* 878D:085C (0x8812C) */
uint16_t ui_menu_update_param(void); /* 8821:0000 (0x88210) */
uint16_t ui_menu_coord(void); /* 8821:0201 (0x88411) */
uint16_t ui_menu_query_param(uint16_t win_id); /* 8821:031A (0x8852A) */
uint16_t ui_menu_dispatch(uint16_t win_id); /* 8821:0445 (0x88655) */
uint16_t ui_menu_process(void); /* 8821:05DF (0x887EF) */
uint16_t ui_menu_fpu_calc(uint16_t wfm_id); /* 8821:0650 (0x88860) */
uint16_t ui_menu_update_param_2(uint16_t win_id); /* 8821:0673 (0x88883) */
uint16_t ui_menu_get_state(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 8821:06D3 (0x888E3) */
uint16_t ui_menu_query_param_2(uint16_t win_id); /* 8821:06EC (0x888FC) */
uint16_t ui_menu_dispatch_2(uint16_t win_id); /* 8821:09A9 (0x88BB9) */
uint16_t ui_menu_dispatch_3(uint16_t win_id); /* 8821:0AA2 (0x88CB2) */
uint16_t ui_menu_process_2(void); /* 8821:0B98 (0x88DA8) */
uint16_t ui_menu_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off); /* 8821:0C07 (0x88E17) */
uint16_t ui_menu_process_3(void); /* 8821:0C67 (0x88E77) */
uint16_t ui_panel_eval(uint16_t win_id); /* 88F6:0000 (0x88F60) */
uint16_t ui_panel_fpu_scale(uint16_t wfm_id, uint16_t buf_off); /* 88F6:0027 (0x88F87) */
uint16_t ui_panel_fpu_calc(uint16_t wfm_id); /* 88F6:01C3 (0x89123) */
uint16_t ui_panel_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off); /* 88F6:0257 (0x891B7) */
uint16_t ui_panel_fpu_scale_3(uint16_t wfm_id); /* 88F6:0480 (0x893E0) */
uint16_t ui_panel_dispatch(uint16_t win_id); /* 88F6:0532 (0x89492) */
uint16_t ui_panel_dispatch_2(uint16_t win_id); /* 88F6:0887 (0x897E7) */
uint16_t ui_panel_ipc_send(void); /* 88F6:09CA (0x8992A) */
uint16_t ui_panel_ipc_send_2(uint16_t win_id, uint16_t elem_id); /* 88F6:09F1 (0x89951) */
uint16_t ui_panel_ipc_send_3(uint16_t win_id, uint16_t elem_id); /* 88F6:0A59 (0x899B9) */
uint16_t ui_panel_ipc_send_4(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags); /* 88F6:0AA2 (0x89A02) */
uint16_t ui_panel_dispatch_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id); /* 88F6:0BD4 (0x89B34) */
uint16_t ui_panel_ipc_send_5(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val); /* 88F6:0D5C (0x89CBC) */
uint16_t ui_panel_ipc_send_6(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val); /* 88F6:0E40 (0x89DA0) */
uint16_t ui_panel_ipc_send_7(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id); /* 88F6:0F2B (0x89E8B) */
uint16_t ui_panel_process(uint16_t win_id); /* 88F6:1103 (0x8A063) */
uint16_t ui_panel_process_2(void); /* 88F6:1158 (0x8A0B8) */
uint16_t ui_panel_ipc_send_8(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val, uint16_t color_id, uint16_t flags, uint16_t aux_val); /* 88F6:1194 (0x8A0F4) */
uint16_t ui_panel_ipc_send_9(void); /* 88F6:1312 (0x8A272) */
uint16_t exec_cmd_066_ui_status_update_param(uint16_t msg_off, uint16_t msg_seg); /* 8A6B:0000 (0x8A6B0) */
uint16_t ui_status_process(uint16_t win_id); /* 8A6B:0352 (0x8AA02) */
uint16_t exec_cmd_108_ui_status_query_param(void); /* 8A6B:03AB (0x8AA5B) */
uint16_t exec_cmd_009_disp_panel_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 8AAD:022E (0x8ACFE) */
uint16_t exec_cmd_064_disp_panel_process(void); /* 8AAD:03F6 (0x8AEC6) */
uint16_t exec_cmd_065_disp_panel_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8AAD:043C (0x8AF0C) */
uint16_t disp_panel_coord(uint16_t win_id, uint16_t elem_id); /* 8AAD:045B (0x8AF2B) */
uint16_t disp_panel_ipc_send(void); /* 8AAD:063D (0x8B10D) */
uint16_t exec_cmd_341_ui_refresh_process(uint16_t msg_off, uint16_t msg_seg); /* 8B27:0000 (0x8B270) */
uint16_t ui_refresh_all_primary(void); /* 8B27:002B (0x8B29B) */
uint16_t ui_refresh_all_secondary(void); /* 8B27:00E9 (0x8B359) */
void wfm_math_init(void); /* 8B51:0000 (0x8B510) */
uint16_t wfm_fpu_fpu_calc(uint16_t wfm_id); /* 8B51:0085 (0x8B595) */
uint16_t wfm_fpu_eval(void); /* 8B51:00FB (0x8B60B) */
uint16_t wfm_fpu_set_state(void); /* 8B51:0124 (0x8B634) */
uint16_t exec_cmd_089_wfm_fpu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 8B51:0148 (0x8B658) */
uint16_t wfm_fpu_dispatch(void); /* 8B51:01BC (0x8B6CC) */
uint16_t wfm_fpu_ipc_send(void); /* 8B51:02CA (0x8B7DA) */
uint16_t exec_cmd_091_wfm_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8B51:0300 (0x8B810) */
uint16_t exec_cmd_107_wfm_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8B51:03AC (0x8B8BC) */
uint16_t exec_cmd_058_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:04DA (0x8B9EA) */
uint16_t exec_cmd_082_wfm_fpu_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8B51:05DD (0x8BAED) */
uint16_t exec_cmd_083_wfm_fpu_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8B51:05F4 (0x8BB04) */
uint16_t wfm_fpu_dispatch_2(uint16_t wfm_id, uint16_t buf_off); /* 8B51:060B (0x8BB1B) */
uint16_t wfm_fpu_ipc_send_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 8B51:0801 (0x8BD11) */
uint16_t wfm_fpu_ipc_send_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 8B51:0915 (0x8BE25) */
uint16_t wfm_fpu_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* 8B51:0A46 (0x8BF56) */
uint16_t wfm_fpu_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* 8B51:0BBF (0x8C0CF) */
uint16_t wfm_fpu_dispatch_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* 8B51:0CBC (0x8C1CC) */
uint16_t wfm_fpu_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 8B51:12A6 (0x8C7B6) */
uint16_t wfm_fpu_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:12D8 (0x8C7E8) */
uint16_t wfm_fpu_fpu_calc_5(uint16_t wfm_id); /* 8B51:1308 (0x8C818) */
uint16_t wfm_fpu_fpu_calc_6(uint16_t wfm_id); /* 8B51:1358 (0x8C868) */
uint16_t exec_cmd_094_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:13A8 (0x8C8B8) */
uint16_t exec_cmd_095_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:1432 (0x8C942) */
uint16_t exec_cmd_111_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:14BD (0x8C9CD) */
uint16_t exec_cmd_112_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:1511 (0x8CA21) */
uint16_t wfm_fpu_dispatch_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* 8B51:1566 (0x8CA76) */
uint16_t exec_cmd_092_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:168E (0x8CB9E) */
uint16_t exec_cmd_093_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:1715 (0x8CC25) */
uint16_t exec_cmd_113_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:179F (0x8CCAF) */
uint16_t exec_cmd_114_wfm_fpu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 8B51:1804 (0x8CD14) */
uint16_t wfm_fpu_dispatch_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* 8B51:1867 (0x8CD77) */
uint16_t wfm_fpu_dispatch_6(void); /* 8B51:1A5C (0x8CF6C) */
uint16_t wfm_fpu_format_str(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 8B51:1C6B (0x8D17B) */
uint16_t wfm_fpu_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:1E59 (0x8D369) */
uint16_t wfm_fpu_get_state_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:1E76 (0x8D386) */
uint16_t wfm_fpu_format_str_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:1E94 (0x8D3A4) */
uint16_t wfm_fpu_dispatch_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 8B51:1F3D (0x8D44D) */
uint16_t wfm_fpu_fpu_calc_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:216B (0x8D67B) */
uint16_t wfm_fpu_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:225D (0x8D76D) */
uint16_t wfm_fpu_eval_2(void); /* 8B51:22F1 (0x8D801) */
uint16_t wfm_fpu_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* 8B51:233B (0x8D84B) */
uint16_t wfm_fpu_dispatch_8(uint16_t wfm_id); /* 8B51:241A (0x8D92A) */
uint16_t wfm_fpu_fpu_compare_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 8B51:24A9 (0x8D9B9) */
uint16_t wfm_fpu_eval_3(uint16_t wfm_id, uint16_t buf_off); /* 8B51:251D (0x8DA2D) */
uint16_t wfm_fpu_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:255E (0x8DA6E) */
uint16_t wfm_fpu_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:25DE (0x8DAEE) */
uint16_t wfm_fpu_dispatch_9(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 8B51:2682 (0x8DB92) */
uint16_t wfm_fpu_dispatch_10(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:27E4 (0x8DCF4) */
uint16_t wfm_fpu_dispatch_11(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 8B51:292E (0x8DE3E) */
uint16_t wfm_fpu_dispatch_12(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* 8B51:2AB5 (0x8DFC5) */
uint16_t unit_fmt_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* 8998:468B (0x8E00B) */
uint16_t wfm_fpu_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 8B51:2C41 (0x8E151) */
uint16_t exec_cmd_344_wfm_fpu_get_state(uint16_t msg_off, uint16_t msg_seg); /* 8B51:2CEE (0x8E1FE) */
uint16_t exec_cmd_126_wfm_interp_a_apply_param(uint16_t msg_off, uint16_t msg_seg); /* 8E3A:0000 (0x8E3A0) */
uint16_t exec_cmd_102_wfm_interp_update_param(uint16_t msg_off, uint16_t msg_seg); /* 8E3D:0000 (0x8E3D0) */
uint16_t exec_cmd_103_wfm_interp_update_param(void); /* 8E3D:00F9 (0x8E4C9) */
uint16_t exec_cmd_096_wfm_interp_query_param(uint16_t msg_off, uint16_t msg_seg); /* 8E3D:01B7 (0x8E587) */
uint16_t exec_cmd_097_wfm_interp_query_param(void); /* 8E3D:023E (0x8E60E) */
uint16_t exec_cmd_098_wfm_interp_query_param(uint16_t msg_off, uint16_t msg_seg); /* 8E3D:02BD (0x8E68D) */
uint16_t exec_cmd_105_wfm_interp_query_param(uint16_t msg_off, uint16_t msg_seg); /* 8E3D:0395 (0x8E765) */
uint16_t wfm_interp_query_param(uint16_t wfm_id); /* 8E3D:0417 (0x8E7E7) */
uint16_t exec_cmd_106_wfm_interp_query_param(void); /* 8E3D:04CE (0x8E89E) */
uint16_t exec_cmd_109_wfm_interp_process(uint16_t msg_off, uint16_t msg_seg); /* 8E3D:0590 (0x8E960) */
uint16_t exec_cmd_110_wfm_interp_process(uint16_t msg_off, uint16_t msg_seg); /* 8E3D:05D9 (0x8E9A9) */
uint16_t wfm_interp_query_param_2(uint16_t wfm_id); /* 8E3D:061A (0x8E9EA) */
uint16_t exec_cmd_160_wfm_cursor_fpu_dispatch(uint16_t msg_off, uint16_t msg_seg); /* 8EA9:0000 (0x8EA90) */
uint16_t wfm_cursor_fpu_eval(uint16_t meas_id, uint16_t chan_id); /* 8EA9:0151 (0x8EBE1) */
uint16_t exec_cmd_176_wfm_cursor_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8EA9:01B8 (0x8EC48) */
uint16_t exec_cmd_177_wfm_cursor_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8EA9:025C (0x8ECEC) */
uint16_t exec_cmd_178_wfm_cursor_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8EA9:0301 (0x8ED91) */
uint16_t exec_cmd_179_wfm_cursor_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8EA9:03A5 (0x8EE35) */
uint16_t exec_cmd_182_wfm_cursor_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8EA9:044A (0x8EEDA) */
uint16_t exec_cmd_181_wfm_cursor_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8EA9:0500 (0x8EF90) */
uint16_t wfm_scale_fpu_process(uint16_t wfm_id); /* 8F0E:0000 (0x8F0E0) */
uint16_t exec_cmd_267_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:008C (0x8F16C) */
uint16_t exec_cmd_268_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:0175 (0x8F255) */
uint16_t exec_cmd_269_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:020A (0x8F2EA) */
uint16_t exec_cmd_270_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:023D (0x8F31D) */
uint16_t exec_cmd_271_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:029B (0x8F37B) */
uint16_t exec_cmd_272_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:02D9 (0x8F3B9) */
uint16_t exec_cmd_273_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:030A (0x8F3EA) */
uint16_t exec_cmd_275_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:033D (0x8F41D) */
uint16_t exec_cmd_274_wfm_scale_fpu_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:042A (0x8F50A) */
uint16_t exec_cmd_276_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:05F8 (0x8F6D8) */
uint16_t exec_cmd_278_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:062B (0x8F70B) */
uint16_t exec_cmd_277_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:06B5 (0x8F795) */
uint16_t exec_cmd_291_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:072D (0x8F80D) */
uint16_t exec_cmd_293_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:0760 (0x8F840) */
uint16_t exec_cmd_292_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:07EA (0x8F8CA) */
uint16_t exec_cmd_279_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:0862 (0x8F942) */
uint16_t exec_cmd_280_wfm_scale_fpu_process(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:08A0 (0x8F980) */
uint16_t exec_cmd_345_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:08D1 (0x8F9B1) */
uint16_t exec_cmd_281_wfm_scale_fpu_coord(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:0A1D (0x8FAFD) */
uint16_t exec_cmd_282_wfm_scale_fpu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:0AB0 (0x8FB90) */
uint16_t exec_cmd_283_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:0B70 (0x8FC50) */
uint16_t exec_cmd_284_wfm_scale_fpu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 8F0E:0C5D (0x8FD3D) */
uint16_t exec_cmd_145_wfm_norm_fpu_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* 8FEC:0000 (0x8FEC0) */
uint16_t meas_t20_set_state(void); /* 901B:0024 (0x901D4) */
uint16_t meas_t20_eval(void); /* 901B:0044 (0x901F4) */
uint16_t meas_t20_set_state_2(void); /* 901B:006D (0x9021D) */
uint16_t meas_t20_set_state_3(void); /* 901B:0091 (0x90241) */
uint16_t meas_t20_set_state_4(void); /* 901B:00B5 (0x90265) */
uint16_t meas_t20_set_state_5(void); /* 901B:00D9 (0x90289) */
uint16_t meas_t20_set_state_6(void); /* 901B:00FD (0x902AD) */
uint16_t task_t20_meas_engine(void); /* 901B:0121 (0x902D1) */
uint16_t meas_t20_coord(void); /* 901B:0263 (0x90413) */
uint16_t wfm_stat_fpu_calc(uint16_t wfm_id); /* 90A4:0000 (0x90A40) */
uint16_t wfm_stat_fpu_calc_2(void); /* 90A4:01C7 (0x90C07) */
uint16_t wfm_stat_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* 90A4:0202 (0x90C42) */
uint16_t wfm_stat_process(void); /* 90A4:02FC (0x90D3C) */
uint16_t wfm_stat_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 90A4:0325 (0x90D65) */
uint16_t wfm_stat_process_2(void); /* 90A4:0513 (0x90F53) */
uint16_t wfm_stat_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* 90A4:056D (0x90FAD) */
uint16_t wfm_stat_process_3(void); /* 90A4:07F1 (0x91231) */
uint16_t wfm_stat_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* 90A4:081F (0x9125F) */
uint16_t wfm_stat_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 90A4:0A10 (0x91450) */
uint16_t wfm_stat_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* 90A4:0C1B (0x9165B) */
uint16_t wfm_stat_fpu_scale_5(void); /* 90A4:1028 (0x91A68) */
uint16_t wfm_stat_process_4(uint16_t wfm_id); /* 90A4:1403 (0x91E43) */
uint16_t wfm_stat_fpu_scale_6(void); /* 90A4:14E0 (0x91F20) */
uint16_t wfm_stat_fpu_scale_7(void); /* 90A4:18E8 (0x92328) */
uint16_t wfm_stat_fpu_scale_8(void); /* 90A4:19AE (0x923EE) */
uint16_t wfm_stat_fpu_scale_9(void); /* 90A4:1A8E (0x924CE) */
uint16_t wfm_stat_fpu_scale_10(void); /* 90A4:1B4A (0x9258A) */
uint16_t wfm_stat_fpu_scale_11(void); /* 90A4:1C34 (0x92674) */
uint16_t wfm_edge_dispatch(void); /* 9278:0000 (0x92780) */
uint16_t wfm_edge_dispatch_2(void); /* 9278:00B8 (0x92838) */
uint16_t wfm_edge_dispatch_3(void); /* 9278:0170 (0x928F0) */
uint16_t wfm_edge_dispatch_4(void); /* 9278:0228 (0x929A8) */
uint16_t wfm_edge_dispatch_5(void); /* 9278:02E4 (0x92A64) */
uint16_t wfm_edge_dispatch_6(void); /* 9278:0395 (0x92B15) */
uint16_t wfm_edge_dispatch_7(void); /* 9278:0454 (0x92BD4) */
uint16_t wfm_edge_dispatch_8(void); /* 9278:0505 (0x92C85) */
uint16_t wfm_edge_dispatch_9(void); /* 9278:0649 (0x92DC9) */
uint16_t wfm_edge_dispatch_10(void); /* 9278:07D3 (0x92F53) */
uint16_t wfm_edge_fpu_calc(void); /* 9278:095E (0x930DE) */
uint16_t wfm_pulse_coord(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 933E:0000 (0x933E0) */
uint16_t wfm_pulse_fpu_scale(uint16_t wfm_id, uint16_t buf_off); /* 933E:0119 (0x934F9) */
uint16_t wfm_pulse_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off); /* 933E:01EA (0x935CA) */
uint16_t wfm_pulse_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off); /* 933E:02BB (0x9369B) */
uint16_t wfm_pulse_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off); /* 933E:038C (0x9376C) */
uint16_t wfm_pulse_fpu_calc(uint16_t wfm_id, uint16_t buf_off); /* 933E:04CD (0x938AD) */
uint16_t wfm_pulse_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off); /* 933E:05BC (0x9399C) */
uint16_t wfm_pulse_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 933E:0919 (0x93CF9) */
uint16_t wfm_pulse_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off); /* 933E:0989 (0x93D69) */
uint16_t wfm_pulse_process(uint16_t wfm_id); /* 933E:0ADF (0x93EBF) */
uint16_t wfm_pulse_fpu_scale_7(uint16_t wfm_id); /* 933E:0B5D (0x93F3D) */
uint16_t wfm_pulse_get_state(uint16_t wfm_id, uint16_t buf_off); /* 933E:0E15 (0x941F5) */
uint16_t wfm_fault_a_process(uint16_t wfm_id, uint16_t buf_off); /* 9420:0000 (0x94200) */
uint16_t wfm_hist_fpu_calc(void); /* 942D:0000 (0x942D0) */
uint16_t wfm_hist_fpu_calc_2(void); /* 942D:0053 (0x94323) */
uint16_t wfm_hist_fpu_calc_3(void); /* 942D:011D (0x943ED) */
uint16_t wfm_hist_process(void); /* 942D:01E2 (0x944B2) */
uint16_t wfm_hist_process_2(void); /* 942D:0218 (0x944E8) */
uint16_t wfm_hist_fpu_scale(void); /* 942D:025E (0x9452E) */
uint16_t wfm_hist_fpu_scale_2(void); /* 942D:03A5 (0x94675) */
uint16_t wfm_hist_fpu_scale_3(void); /* 942D:045E (0x9472E) */
uint16_t wfm_fault_str_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9495:0000 (0x94950) */
uint16_t wfm_smooth_dispatch(uint16_t wfm_id); /* 951B:0000 (0x951B0) */
uint16_t wfm_smooth_dispatch_2(uint16_t wfm_id); /* 951B:0671 (0x95821) */
uint16_t wfm_smooth_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 951B:06FF (0x958AF) */
uint16_t wfm_smooth_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* 951B:076F (0x9591F) */
uint16_t wfm_smooth_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 951B:07C2 (0x95972) */
uint16_t exec_cmd_208_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0000 (0x95BE0) */
uint16_t exec_cmd_207_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:004C (0x95C2C) */
uint16_t exec_cmd_364_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0125 (0x95D05) */
uint16_t exec_cmd_363_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:016D (0x95D4D) */
uint16_t wfm_alu_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 95BE:021E (0x95DFE) */
uint16_t exec_cmd_204_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0311 (0x95EF1) */
uint16_t exec_cmd_203_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0349 (0x95F29) */
uint16_t exec_cmd_202_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:03E9 (0x95FC9) */
uint16_t exec_cmd_201_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0421 (0x96001) */
uint16_t wfm_alu_fpu_scale(uint16_t wfm_id, uint16_t buf_off); /* 95BE:04A8 (0x96088) */
uint16_t exec_cmd_205_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:05AA (0x9618A) */
uint16_t exec_cmd_357_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:065A (0x9623A) */
uint16_t exec_cmd_235_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:06F2 (0x962D2) */
uint16_t exec_cmd_233_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:081E (0x963FE) */
uint16_t exec_cmd_236_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:08D0 (0x964B0) */
uint16_t exec_cmd_237_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0A69 (0x96649) */
uint16_t exec_cmd_240_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0B24 (0x96704) */
uint16_t exec_cmd_238_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0C71 (0x96851) */
uint16_t exec_cmd_241_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0D23 (0x96903) */
uint16_t exec_cmd_242_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0F0D (0x96AED) */
uint16_t exec_cmd_358_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:0FC8 (0x96BA8) */
uint16_t exec_cmd_359_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:10AD (0x96C8D) */
uint16_t exec_cmd_230_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1144 (0x96D24) */
uint16_t exec_cmd_228_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1270 (0x96E50) */
uint16_t exec_cmd_231_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:12EC (0x96ECC) */
uint16_t exec_cmd_232_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1426 (0x97006) */
uint16_t exec_cmd_245_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:14A8 (0x97088) */
uint16_t exec_cmd_243_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:161A (0x971FA) */
uint16_t exec_cmd_246_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:164F (0x9722F) */
uint16_t exec_cmd_312_wfm_alu_get_state(void); /* 95BE:17AE (0x9738E) */
uint16_t exec_cmd_247_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:17CC (0x973AC) */
uint16_t wfm_alu_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off); /* 95BE:183F (0x9741F) */
uint16_t exec_cmd_209_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1944 (0x97524) */
uint16_t wfm_alu_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off); /* 95BE:19C0 (0x975A0) */
uint16_t exec_cmd_211_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1AC5 (0x976A5) */
uint16_t wfm_alu_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off); /* 95BE:1B67 (0x97747) */
uint16_t exec_cmd_213_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1C6C (0x9784C) */
uint16_t exec_cmd_250_wfm_alu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1D0E (0x978EE) */
uint16_t exec_cmd_248_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:1DA0 (0x97980) */
uint16_t wfm_alu_dispatch(uint16_t wfm_id, uint16_t buf_off); /* 95BE:1DD5 (0x979B5) */
uint16_t exec_cmd_257_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2050 (0x97C30) */
uint16_t exec_cmd_258_wfm_alu_get_state(uint16_t msg_off, uint16_t msg_seg); /* 95BE:20B5 (0x97C95) */
uint16_t wfm_alu_dispatch_2(uint16_t wfm_id, uint16_t buf_off); /* 95BE:20DE (0x97CBE) */
uint16_t exec_cmd_259_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:22BA (0x97E9A) */
uint16_t exec_cmd_260_wfm_alu_get_state(uint16_t msg_off, uint16_t msg_seg); /* 95BE:234C (0x97F2C) */
uint16_t exec_cmd_226_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2375 (0x97F55) */
uint16_t exec_cmd_227_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:23DE (0x97FBE) */
uint16_t exec_cmd_253_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2434 (0x98014) */
uint16_t exec_cmd_251_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:25AE (0x9818E) */
uint16_t exec_cmd_254_wfm_alu_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 95BE:262E (0x9820E) */
uint16_t exec_cmd_255_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:27CE (0x983AE) */
uint16_t exec_cmd_256_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2854 (0x98434) */
uint16_t wfm_alu_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off); /* 95BE:2919 (0x984F9) */
uint16_t exec_cmd_215_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2A1E (0x985FE) */
uint16_t wfm_alu_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off); /* 95BE:2AC4 (0x986A4) */
uint16_t exec_cmd_217_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2BC9 (0x987A9) */
uint16_t wfm_alu_fpu_scale_7(uint16_t wfm_id, uint16_t buf_off); /* 95BE:2C6B (0x9884B) */
uint16_t exec_cmd_219_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2D70 (0x98950) */
uint16_t exec_cmd_225_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2E12 (0x989F2) */
uint16_t exec_cmd_224_wfm_alu_process(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2E4A (0x98A2A) */
uint16_t exec_cmd_332_wfm_alu_get_state(void); /* 95BE:2EEC (0x98ACC) */
void tbc_wait_stop_ack(void); /* 95BE:2F0A (0x98AEA) */
uint16_t exec_cmd_189_wfm_alu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2F5B (0x98B3B) */
uint16_t exec_cmd_190_wfm_alu_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 95BE:2FD1 (0x98BB1) */
uint16_t wfm_alu_fpu_scale_8(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* 95BE:30D5 (0x98CB5) */
uint16_t exec_cmd_362_wfm_alu_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* 95BE:34F9 (0x990D9) */
uint16_t wfm_alu_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 95BE:352E (0x9910E) */
uint16_t step125_dispatch(uint16_t wfm_id, uint16_t buf_off); /* 991E:0000 (0x991E0) */
uint16_t step125_get_state(uint16_t wfm_id, uint16_t buf_off); /* 991E:0116 (0x992F6) */
uint16_t step125_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 991E:0174 (0x99354) */
uint16_t step125_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 991E:01B6 (0x99396) */
uint16_t step125_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* 991E:01E9 (0x993C9) */
uint16_t step125_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 991E:0216 (0x993F6) */
uint16_t step125_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off); /* 991E:0273 (0x99453) */
uint16_t param_step125_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 991E:02C7 (0x994A7) */
uint16_t param_step125_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 991E:0336 (0x99516) */
uint16_t step125_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 991E:037C (0x9955C) */
uint16_t step125_format_str(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 991E:03AB (0x9958B) */
uint16_t step125_format_str_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 991E:03F4 (0x995D4) */
uint16_t step125_format_str_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 991E:043C (0x9961C) */
uint16_t step125_format_str_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 991E:0474 (0x99654) */
uint16_t step125_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 991E:04AC (0x9968C) */
uint16_t step125_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 991E:0510 (0x996F0) */
uint16_t step125_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 991E:0558 (0x99738) */
uint16_t step125_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 991E:0598 (0x99778) */
uint16_t trace_cfg_fpu_scale(void); /* 9983:0000 (0x99830) */
uint16_t trace_cfg_fpu_scale_2(void); /* 9983:0105 (0x99935) */
uint16_t trace_cfg_fpu_scale_3(void); /* 9983:020A (0x99A3A) */
uint16_t trace_cfg_fpu_scale_4(void); /* 9983:030F (0x99B3F) */
uint16_t trace_cfg_get_state(void); /* 9983:0480 (0x99CB0) */
uint16_t trace_cfg_fpu_scale_5(void); /* 9983:048E (0x99CBE) */
uint16_t trace_cfg_fpu_scale_6(void); /* 9983:0593 (0x99DC3) */
uint16_t trace_cfg_get_state_2(void); /* 9983:0704 (0x99F34) */
uint16_t trace_cfg_fpu_scale_7(void); /* 9983:0712 (0x99F42) */
uint16_t trace_cfg_fpu_scale_8(void); /* 9983:0817 (0x9A047) */
uint16_t trace_cfg_fpu_scale_9(void); /* 9983:091C (0x9A14C) */
uint16_t trace_cfg_fpu_scale_10(void); /* 9983:0A66 (0x9A296) */
uint16_t trace_gain_get_state(void); /* 9A35:0045 (0x9A395) */
uint16_t trace_gain_fpu_scale(void); /* 9A35:0053 (0x9A3A3) */
uint16_t trace_gain_process(void); /* 9A35:018B (0x9A4DB) */
uint16_t trace_win_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9A5E:0000 (0x9A5E0) */
uint16_t exec_cmd_206_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:0255 (0x9A835) */
uint16_t exec_cmd_210_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:0270 (0x9A850) */
uint16_t exec_cmd_212_trace_win_process(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:028E (0x9A86E) */
uint16_t exec_cmd_214_trace_win_process(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:02E6 (0x9A8C6) */
uint16_t exec_cmd_216_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:033F (0x9A91F) */
uint16_t exec_cmd_218_trace_win_process(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:035D (0x9A93D) */
uint16_t exec_cmd_220_trace_win_process(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:03B5 (0x9A995) */
uint16_t exec_cmd_229_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:040E (0x9A9EE) */
uint16_t exec_cmd_234_trace_win_get_state(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:042C (0x9AA0C) */
uint16_t exec_cmd_239_trace_win_process(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:044A (0x9AA2A) */
uint16_t exec_cmd_244_trace_win_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:0493 (0x9AA73) */
uint16_t exec_cmd_249_trace_win_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:05C7 (0x9ABA7) */
uint16_t exec_cmd_252_trace_win_process(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:067E (0x9AC5E) */
uint16_t exec_cmd_360_trace_win_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:06CB (0x9ACAB) */
uint16_t exec_cmd_361_trace_win_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* 9A5E:07B0 (0x9AD90) */
uint16_t trace_win_eval(void); /* 9A5E:08F6 (0x9AED6) */
uint16_t trace_avg_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9AF1:0000 (0x9AF10) */
uint16_t trace_avg_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9AF1:00A4 (0x9AFB4) */
uint16_t trace_avg_process(void); /* 9AF1:012C (0x9B03C) */
uint16_t trace_avg_coord(uint16_t wfm_id, uint16_t buf_off); /* 9AF1:0189 (0x9B099) */
uint16_t trace_avg_get_state_2(void); /* 9AF1:02D7 (0x9B1E7) */
uint16_t trace_rs232_process(void); /* 9B20:0000 (0x9B200) */
uint16_t trace_rs232_get_state(void); /* 9B20:0044 (0x9B244) */
uint16_t exec_cmd_346_trace_avg_coord(uint16_t msg_off, uint16_t msg_seg); /* 9AF1:033D (0x9B24D) */
uint16_t exec_cmd_347_trace_avg_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* 9AF1:0388 (0x9B298) */
uint16_t exec_cmd_348_trace_avg_coord(uint16_t msg_off, uint16_t msg_seg); /* 9AF1:04AA (0x9B3BA) */
uint16_t param_trace_base_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9B4E:0000 (0x9B4E0) */
uint16_t trace_base_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9B4E:013B (0x9B61B) */
uint16_t param_trace_base_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9B4E:01A0 (0x9B680) */
uint16_t trace_base_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9B4E:0308 (0x9B7E8) */
uint16_t trace_base_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 9B4E:0352 (0x9B832) */
uint16_t trace_base_set_state(void); /* 9B4E:03EA (0x9B8CA) */
uint16_t trace_gpib_process(void); /* 9B8B:0044 (0x9B8F4) */
uint16_t trace_base_eval_2(uint16_t wfm_id); /* 9B4E:0499 (0x9B979) */
uint16_t trace_base_eval_3(void); /* 9B4E:04D7 (0x9B9B7) */
uint16_t trace_base_process_2(void); /* 9B4E:0539 (0x9BA19) */
uint16_t trace_base_process_3(uint16_t wfm_id); /* 9B4E:0580 (0x9BA60) */
uint16_t trace_base_process_4(void); /* 9B4E:05CA (0x9BAAA) */
uint16_t trace_base_process_5(void); /* 9B4E:05FC (0x9BADC) */
uint16_t trace_base_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 9B4E:062E (0x9BB0E) */
uint16_t trace_base_process_6(uint16_t wfm_id, uint16_t buf_off); /* 9B4E:07A0 (0x9BC80) */
uint16_t fpu_const_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9BCE:0000 (0x9BCE0) */
uint16_t fpu_const_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9BCE:000B (0x9BCEB) */
uint16_t fpu_const_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 9BCE:0046 (0x9BD26) */
uint16_t fpu_const_get_state_2(void); /* 9BCE:00EF (0x9BDCF) */
uint16_t param_trace_state_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9BE7:0000 (0x9BE70) */
uint16_t param_trace_state_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9BE7:010D (0x9BF7D) */
uint16_t trace_state_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9BE7:02E0 (0x9C150) */
uint16_t trace_state_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 9BE7:032A (0x9C19A) */
uint16_t trace_state_eval_2(uint16_t wfm_id, uint16_t buf_off); /* 9BE7:0585 (0x9C3F5) */
uint16_t trace_state_eval_3(void); /* 9BE7:05CD (0x9C43D) */
uint16_t trace_state_process(uint16_t wfm_id); /* 9BE7:0626 (0x9C496) */
uint16_t trace_state_process_2(uint16_t wfm_id); /* 9BE7:06BA (0x9C52A) */
uint16_t trace_state_coord(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9BE7:0706 (0x9C576) */
uint16_t trace_state_eval_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9BE7:099A (0x9C80A) */
uint16_t trace_state_eval_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9BE7:0A15 (0x9C885) */
uint16_t trace_state_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 9BE7:0A5A (0x9C8CA) */
uint16_t trace_state_dispatch_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9BE7:0B44 (0x9C9B4) */
uint16_t trace_state_dispatch_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9BE7:0C17 (0x9CA87) */
uint16_t trace_desc_process(uint16_t wfm_id, uint16_t buf_off); /* 9CBA:0000 (0x9CBA0) */
uint16_t param_trace_desc_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9CBA:0023 (0x9CBC3) */
uint16_t trace_desc_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9CBA:08EF (0x9D48F) */
uint16_t trace_desc_coord(uint16_t wfm_id); /* 9CBA:09FB (0x9D59B) */
uint16_t param_trace_desc_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9CBA:0A91 (0x9D631) */
uint16_t trace_desc_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9CBA:1110 (0x9DCB0) */
uint16_t trace_desc_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 9CBA:115A (0x9DCFA) */
uint16_t trace_desc_fpu_calc(uint16_t wfm_id, uint16_t buf_off); /* 9CBA:11B3 (0x9DD53) */
uint16_t trace_desc_init_fields(void); /* 9CBA:1313 (0x9DEB3) */
uint16_t trace_desc_fpu_scale(uint16_t wfm_id, uint16_t buf_off); /* 9CBA:136F (0x9DF0F) */
uint16_t trace_desc_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off); /* 9CBA:1426 (0x9DFC6) */
uint16_t trace_desc_ipc_send(uint16_t wfm_id); /* 9CBA:14DD (0x9E07D) */
uint16_t trace_link_ipc_send(uint16_t wfm_id); /* 9E1C:0000 (0x9E1C0) */
uint16_t trace_desc_fpu_calc_2(uint16_t wfm_id); /* 9CBA:16E9 (0x9E289) */
uint16_t trace_desc_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* 9CBA:1795 (0x9E335) */
uint16_t trace_link_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* 9E1C:01B0 (0x9E370) */
uint16_t trace_desc_coord_2(uint16_t wfm_id); /* 9CBA:192F (0x9E4CF) */
uint16_t trace_desc_coord_3(uint16_t wfm_id); /* 9CBA:1A4E (0x9E5EE) */
uint16_t trace_desc_coord_4(uint16_t wfm_id); /* 9CBA:1B1B (0x9E6BB) */
uint16_t trace_desc_process_3(uint16_t wfm_id, uint16_t buf_off); /* 9CBA:1C3D (0x9E7DD) */
uint16_t trace_desc_process_4(uint16_t wfm_id); /* 9CBA:1C99 (0x9E839) */
uint16_t trace_desc_coord_5(void); /* 9CBA:1CE2 (0x9E882) */
uint16_t param_wfm_attr_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9E98:0000 (0x9E980) */
uint16_t param_wfm_attr_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* 9E98:0186 (0x9EB06) */
uint16_t wfm_attr_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9E98:02F2 (0x9EC72) */
uint16_t wfm_attr_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* 9E98:033C (0x9ECBC) */
uint16_t wfm_attr_process_2(uint16_t wfm_id, uint16_t buf_off); /* 9E98:03D2 (0x9ED52) */
uint16_t wfm_attr_eval_2(void); /* 9E98:046E (0x9EDEE) */
uint16_t wfm_attr_ipc_send(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9E98:04B8 (0x9EE38) */
uint16_t wfm_attr_coord(uint16_t wfm_id); /* 9E98:0581 (0x9EF01) */
uint16_t wfm_attr_coord_2(uint16_t wfm_id, uint16_t buf_off); /* 9E98:06EF (0x9F06F) */
uint16_t wfm_attr_ipc_send_2(void); /* 9E98:0887 (0x9F207) */
uint16_t wfm_attr_eval_3(void); /* 9E98:08D7 (0x9F257) */
uint16_t wfm_attr_coord_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* 9E98:0908 (0x9F288) */
uint16_t wfm_attr_process_3(uint16_t wfm_id, uint16_t buf_off); /* 9E98:0A12 (0x9F392) */
uint16_t wfm_attr_apply_param(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* 9E98:0ABF (0x9F43F) */
uint16_t wfm_attr_eval_4(void); /* 9E98:0BB9 (0x9F539) */
uint16_t param_channel_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A006:0000 (0xA0060) */
uint16_t channel_cfg_process(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg); /* A006:0209 (0xA0269) */
uint16_t param_channel_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A006:0255 (0xA02B5) */
uint16_t channel_cfg_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A006:070A (0xA076A) */
uint16_t channel_cfg_process_2(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg, uint16_t mode); /* A006:0754 (0xA07B4) */
uint16_t channel_cfg_query_param(uint16_t chan_id, uint16_t item_idx); /* A006:07B2 (0xA0812) */
uint16_t channel_cfg_eval_2(void); /* A006:0952 (0xA09B2) */
uint16_t channel_cfg_eval_3(void); /* A006:09AA (0xA0A0A) */
uint16_t channel_cfg_process_3(uint16_t chan_id, uint16_t item_idx); /* A006:0A31 (0xA0A91) */
uint16_t channel_cfg_copy_buf(uint16_t chan_id); /* A006:0A58 (0xA0AB8) */
uint16_t channel_cfg_init_fields(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg, uint16_t mode); /* A006:0DCB (0xA0E2B) */
uint16_t channel_cfg_process_4(uint16_t chan_id); /* A006:0FF1 (0xA1051) */
uint16_t param_ro_info_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A10C:0000 (0xA10C0) */
uint16_t math_fn_info_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A10C:0140 (0xA1200) */
uint16_t math_fn_info_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y, uint16_t attr_val); /* A10C:0170 (0xA1230) */
uint16_t math_fn_info_get_state(void); /* A10C:029D (0xA135D) */
uint16_t param_math_expr_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A15F:0000 (0xA15F0) */
uint16_t param_math_expr_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A15F:00E9 (0xA16D9) */
uint16_t math_expr_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A15F:02CD (0xA18BD) */
uint16_t math_expr_init_fields(void); /* A15F:02FD (0xA18ED) */
uint16_t param_trig_source_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A196:0000 (0xA1960) */
uint16_t trig_src_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* A196:0123 (0xA1A83) */
uint16_t param_trig_source_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A196:016E (0xA1ACE) */
uint16_t trig_src_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* A196:029F (0xA1BFF) */
uint16_t trig_src_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* A196:02E9 (0xA1C49) */
uint16_t trig_src_process_2(void); /* A196:0385 (0xA1CE5) */
uint16_t trig_src_eval_2(uint16_t trig_id); /* A196:03E4 (0xA1D44) */
uint16_t trig_src_process_3(void); /* A196:0422 (0xA1D82) */
uint16_t trig_src_eval_3(void); /* A196:046B (0xA1DCB) */
uint16_t trig_src_init_fields(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* A196:04CC (0xA1E2C) */
uint16_t param_math_dep_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A1E9:0000 (0xA1E90) */
uint16_t math_dep_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y); /* A1E9:00D5 (0xA1F65) */
uint16_t param_math_dep_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A1E9:0138 (0xA1FC8) */
uint16_t math_dep_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A1E9:0220 (0xA20B0) */
uint16_t math_dep_find_stream(uint16_t chan_id, uint16_t item_idx, uint16_t val_off, uint16_t val_seg, uint16_t mode); /* A1E9:026A (0xA20FA) */
uint16_t math_dep_eval_2(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A1E9:02D3 (0xA2163) */
uint16_t math_dep_process(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A1E9:03C0 (0xA2250) */
uint16_t math_dep_eval_3(uint16_t chan_id, uint16_t item_idx); /* A1E9:0524 (0xA23B4) */
uint16_t math_dep_process_2(void); /* A1E9:05C4 (0xA2454) */
uint16_t math_dep_eval_4(uint16_t chan_id); /* A1E9:0623 (0xA24B3) */
uint16_t math_dep_process_3(void); /* A1E9:0661 (0xA24F1) */
uint16_t math_dep_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A1E9:06AB (0xA253B) */
uint16_t math_dep_process_4(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A1E9:06EB (0xA257B) */
uint16_t param_wfm_store_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A261:0000 (0xA2610) */
uint16_t wfm_store_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* A261:020B (0xA281B) */
uint16_t param_wfm_store_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A261:02E0 (0xA28F0) */
uint16_t wfm_store_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A261:0487 (0xA2A97) */
uint16_t wfm_store_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* A261:04D5 (0xA2AE5) */
uint16_t wfm_store_get_state(void); /* A261:05C2 (0xA2BD2) */
uint16_t wfm_store_process_2(uint16_t wfm_id); /* A261:05CE (0xA2BDE) */
uint16_t wfm_store_eval_2(void); /* A261:071F (0xA2D2F) */
uint16_t wfm_store_coord(uint16_t wfm_id, uint16_t buf_off); /* A261:0752 (0xA2D62) */
uint16_t wfm_store_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A261:07B5 (0xA2DC5) */
uint16_t wfm_store_eval_3(uint16_t wfm_id); /* A261:0842 (0xA2E52) */
uint16_t wfm_store_process_3(void); /* A261:0981 (0xA2F91) */
uint16_t wfm_store_eval_4(void); /* A261:0A01 (0xA3011) */
uint16_t wfm_store_fpu_scale(uint16_t wfm_id, uint16_t buf_off); /* A261:0A5D (0xA306D) */
uint16_t wfm_store_get_state_2(void); /* A261:0B1C (0xA312C) */
uint16_t exec_cmd_005_meas_db_get_state(void); /* A317:0000 (0xA3170) */
uint16_t exec_cmd_006_meas_db_get_state(void); /* A317:0009 (0xA3179) */
uint16_t exec_cmd_007_meas_db_get_state(void); /* A317:0012 (0xA3182) */
uint16_t meas_db_process(void); /* A317:001B (0xA318B) */
void meas_db_init(void); /* A317:0074 (0xA31E4) */
uint16_t exec_cmd_057_meas_db_set_state(uint16_t msg_off, uint16_t msg_seg); /* A317:01A7 (0xA3317) */
uint16_t meas_db_fpu_calc(uint16_t meas_id); /* A317:01BE (0xA332E) */
uint16_t meas_db_coord(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* A317:021F (0xA338F) */
uint16_t meas_db_process_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* A317:02B1 (0xA3421) */
uint16_t meas_db_coord_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* A317:02F3 (0xA3463) */
uint16_t exec_cmd_010_meas_db_get_state(uint16_t msg_off, uint16_t msg_seg); /* A317:07CE (0xA393E) */
uint16_t exec_cmd_011_meas_db_get_state(uint16_t msg_off, uint16_t msg_seg); /* A317:07E8 (0xA3958) */
uint16_t meas_db_ipc_send(uint16_t meas_id, uint16_t chan_id); /* A317:0803 (0xA3973) */
uint16_t exec_cmd_165_meas_db_coord(uint16_t msg_off, uint16_t msg_seg); /* A317:0C0D (0xA3D7D) */
void meas_db_recalc(void); /* A317:0DD9 (0xA3F49) */
uint16_t meas_db_needs_recalc_impl(uint16_t meas_id); /* A317:1044 (0xA41B4) */
void meas_slots_init(void); /* A317:1096 (0xA4206) */
uint16_t exec_cmd_056_meas_db_coord(uint16_t msg_off, uint16_t msg_seg); /* A317:10CA (0xA423A) */
uint16_t exec_cmd_054_meas_db_process(void); /* A317:11BA (0xA432A) */
uint16_t exec_cmd_053_meas_db_process(void); /* A317:1200 (0xA4370) */
uint16_t exec_cmd_100_meas_db_process(uint16_t msg_off, uint16_t msg_seg); /* A317:1225 (0xA4395) */
uint16_t meas_db_commit(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* A317:1260 (0xA43D0) */
uint16_t meas_db_coord_3(uint16_t meas_id); /* A317:15C2 (0xA4732) */
uint16_t meas_db_ipc_send_2(void); /* A317:16A1 (0xA4811) */
uint16_t meas_db_ipc_send_3(void); /* A317:16F2 (0xA4862) */
uint16_t meas_db_process_3(uint16_t meas_id); /* A317:175B (0xA48CB) */
uint16_t meas_db_fpu_calc_2(void); /* A317:17B6 (0xA4926) */
uint16_t meas_db_fpu_calc_3(void); /* A317:180E (0xA497E) */
uint16_t exec_cmd_335_exec_disp_eval(uint16_t msg_off, uint16_t msg_seg); /* A4AB:009F (0xA4B4F) */
uint16_t exec_disp_eval(void); /* A4AB:0273 (0xA4D23) */
uint16_t exec_disp_eval_2(void); /* A4AB:02D1 (0xA4D81) */
uint16_t exec_disp_eval_3(void); /* A4AB:02FA (0xA4DAA) */
uint16_t exec_disp_eval_4(void); /* A4AB:0323 (0xA4DD3) */
uint16_t exec_disp_eval_5(void); /* A4AB:034C (0xA4DFC) */
uint16_t exec_disp_eval_6(void); /* A4AB:0375 (0xA4E25) */
uint16_t exec_disp_eval_7(void); /* A4AB:039E (0xA4E4E) */
uint16_t exec_disp_eval_8(void); /* A4AB:03C7 (0xA4E77) */
uint16_t exec_disp_set_state(void); /* A4AB:03F0 (0xA4EA0) */
uint16_t exec_disp_set_state_2(void); /* A4AB:0414 (0xA4EC4) */
uint16_t exec_disp_set_state_3(void); /* A4AB:045D (0xA4F0D) */
uint16_t scale_eng_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A55E:0000 (0xA55E0) */
uint16_t scale_eng_copy_buf_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A55E:00CD (0xA56AD) */
uint16_t exec_cmd_343_scale_eng_process(void); /* A55E:01B0 (0xA5790) */
uint16_t scale_eng_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* A55E:0234 (0xA5814) */
uint16_t scale_eng_ipc_send(void); /* A55E:030A (0xA58EA) */
uint16_t scale_eng_ipc_send_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A55E:03A9 (0xA5989) */
uint16_t scale_eng_ipc_send_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* A55E:0627 (0xA5C07) */
uint16_t scale_eng_ipc_send_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* A55E:08ED (0xA5ECD) */
uint16_t param_scale_engine_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A55E:096B (0xA5F4B) */
uint16_t param_scale_engine_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A55E:0BE9 (0xA61C9) */
uint16_t scale_engine_commit_impl(uint16_t wfm_id); /* A55E:1446 (0xA6A26) */
uint16_t scale_eng_set_state(void); /* A55E:14B0 (0xA6A90) */
void scale_table_init(void); /* A55E:14D0 (0xA6AB0) */
uint16_t param_inst_master_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A6B6:0000 (0xA6B60) */
uint16_t param_inst_master_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A6B6:01D3 (0xA6D33) */
uint16_t inst_master_coord(uint16_t chan_id); /* A6B6:088F (0xA73EF) */
uint16_t inst_master_ipc_send(void); /* A6B6:0949 (0xA74A9) */
void inst_state_end_batch(void); /* A6B6:0AF5 (0xA7655) */
void inst_state_begin_batch(void); /* A6B6:0BC3 (0xA7723) */
uint16_t vertical_cfg_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A785:0000 (0xA7850) */
uint16_t vertical_cfg_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y); /* A785:00A1 (0xA78F1) */
uint16_t param_vertical_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A785:012B (0xA797B) */
uint16_t inst_const_dispatch(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y); /* A6B8:0E00 (0xA7980) */
uint16_t param_vertical_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A785:04E9 (0xA7D39) */
uint16_t vertical_cfg_fpu_scale_2(uint16_t wfm_id); /* A785:0B52 (0xA83A2) */
uint16_t vertical_cfg_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* A785:0B8F (0xA83DF) */
uint16_t vertical_cfg_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* A785:0BC1 (0xA8411) */
uint16_t vertical_cfg_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* A785:0C00 (0xA8450) */
uint16_t vertical_cfg_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* A785:0C2F (0xA847F) */
uint16_t vertical_cfg_process(uint16_t slot_id); /* A785:0C5E (0xA84AE) */
uint16_t vertical_cfg_get_state(void); /* A785:0CAD (0xA84FD) */
uint16_t probe_cfg_eval(uint16_t chan_id, uint16_t item_idx, uint16_t val_off); /* A85C:0000 (0xA85C0) */
uint16_t param_probe_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A85C:0036 (0xA85F6) */
uint16_t param_probe_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A85C:00F0 (0xA86B0) */
uint16_t probe_cfg_eval_2(uint16_t chan_id, uint16_t item_idx); /* A85C:07A4 (0xA8D64) */
uint16_t probe_cfg_eval_3(uint16_t chan_id, uint16_t item_idx); /* A85C:07E0 (0xA8DA0) */
uint16_t param_graticule_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A8E4:0000 (0xA8E40) */
uint16_t param_graticule_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A8E4:02BD (0xA90FD) */
uint16_t graticule_cfg_get_state(void); /* A8E4:03A2 (0xA91E2) */
uint16_t graticule_cfg_apply_param(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* A8E4:03AB (0xA91EB) */
uint16_t cursor_cfg_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* A927:0000 (0xA9270) */
uint16_t cursor_cfg_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* A927:0036 (0xA92A6) */
uint16_t param_cursor_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A927:00BC (0xA932C) */
uint16_t cursor_cfg_fpu_calc_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* A927:0434 (0xA96A4) */
uint16_t param_cursor_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A927:0489 (0xA96F9) */
uint16_t cursor_pos_fpu_calc(void); /* A9A2:0000 (0xA9A20) */
uint16_t param_cursor_pos_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A9A2:0070 (0xA9A90) */
uint16_t param_cursor_pos_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A9A2:01D8 (0xA9BF8) */
uint16_t scale_a_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* A9FF:0000 (0xA9FF0) */
uint16_t param_scale_a_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A9FF:0036 (0xAA026) */
uint16_t param_scale_a_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* A9FF:00DE (0xAA0CE) */
uint16_t trace_gain_coord(uint16_t wfm_id); /* 9A35:FF07 (0xAA257) */
uint16_t param_horiz_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA3D:0000 (0xAA3D0) */
uint16_t param_horiz_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA3D:00CA (0xAA49A) */
uint16_t param_horiz_ext_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA3D:0173 (0xAA543) */
uint16_t param_horiz_ext_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA3D:01C1 (0xAA591) */
uint16_t param_tdr_cal_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA60:0000 (0xAA600) */
uint16_t param_tdr_cal_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA60:00A6 (0xAA6A6) */
uint16_t scale_b_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AA85:0000 (0xAA850) */
uint16_t param_scale_b_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA85:0036 (0xAA886) */
uint16_t param_scale_b_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AA85:0110 (0xAA960) */
uint16_t param_tdr_units_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AAA6:0000 (0xAAA60) */
uint16_t param_tdr_units_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AAA6:0077 (0xAAAD7) */
uint16_t tdr_units_ipc_send(void); /* AAA6:00EA (0xAAB4A) */
uint16_t param_tdr_cfg_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AABF:0000 (0xAABF0) */
uint16_t param_tdr_cfg_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AABF:005C (0xAAC4C) */
uint16_t scale_c_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AAD3:0000 (0xAAD30) */
uint16_t param_scale_c_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AAD3:0035 (0xAAD65) */
uint16_t param_scale_c_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* AAD3:007F (0xAADAF) */
uint16_t param_db_noop(void); /* AAE8:0000 (0xAAE80) */
uint16_t param_db_dispatch(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg, uint16_t aux_arg, uint16_t flags); /* AAE8:0077 (0xAAEF7) */
uint16_t param_db_dispatch_2(uint16_t attr_id, uint16_t obj_id); /* AAE8:02C4 (0xAB144) */
uint16_t param_db_coord(uint16_t attr_id, uint16_t obj_id, uint16_t val_off); /* AAE8:0319 (0xAB199) */
uint16_t param_db_eval(void); /* AAE8:03B9 (0xAB239) */
uint16_t exec_cmd_067_histogram_coord(uint16_t msg_off, uint16_t msg_seg); /* AB45:0000 (0xAB450) */
uint16_t exec_cmd_068_histogram_process(uint16_t msg_off, uint16_t msg_seg); /* AB45:0238 (0xAB688) */
uint16_t meas_gate_coord(uint16_t meas_id, uint16_t chan_id); /* AB77:0000 (0xAB770) */
uint16_t exec_cmd_338_histogram_dispatch(uint16_t msg_off, uint16_t msg_seg); /* AB45:049D (0xAB8ED) */
uint16_t exec_cmd_069_histogram_coord(uint16_t msg_off, uint16_t msg_seg); /* AB45:064F (0xABA9F) */
uint16_t exec_cmd_309_histogram_get_state(uint16_t msg_off, uint16_t msg_seg); /* AB45:0782 (0xABBD2) */
uint16_t exec_cmd_079_histogram_process(void); /* AB45:07A4 (0xABBF4) */
uint16_t exec_cmd_070_histogram_get_state(uint16_t msg_off, uint16_t msg_seg); /* AB45:0837 (0xABC87) */
uint16_t exec_cmd_349_histogram_process(uint16_t msg_off, uint16_t msg_seg); /* AB45:0859 (0xABCA9) */
uint16_t exec_cmd_072_histogram_dispatch(uint16_t msg_off, uint16_t msg_seg); /* AB45:08CC (0xABD1C) */
uint16_t exec_cmd_074_histogram_coord(uint16_t msg_off, uint16_t msg_seg); /* AB45:09B1 (0xABE01) */
uint16_t exec_cmd_076_histogram_coord(void); /* AB45:0A5F (0xABEAF) */
uint16_t exec_cmd_075_histogram_process(uint16_t msg_off, uint16_t msg_seg); /* AB45:0ACB (0xABF1B) */
uint16_t exec_cmd_077_histogram_get_state(void); /* AB45:0B00 (0xABF50) */
uint16_t exec_cmd_115_histogram_process(uint16_t msg_off, uint16_t msg_seg); /* AB45:0B09 (0xABF59) */
uint16_t exec_cmd_192_histogram_get_state(void); /* AB45:0B4A (0xABF9A) */
uint16_t exec_cmd_116_histogram_process(uint16_t msg_off, uint16_t msg_seg); /* AB45:0B53 (0xABFA3) */
uint16_t exec_cmd_146_histogram_process(uint16_t msg_off, uint16_t msg_seg); /* AB45:0BAE (0xABFFE) */
uint16_t histogram_process(uint16_t meas_id); /* AB45:0BE1 (0xAC031) */
uint16_t histogram_coord(uint16_t meas_id); /* AB45:0C2B (0xAC07B) */
uint16_t exec_cmd_071_histogram_process(uint16_t msg_off, uint16_t msg_seg); /* AB45:0D3D (0xAC18D) */
uint16_t param_histogram_set(void); /* AB45:0DA8 (0xAC1F8) */
uint16_t param_histogram_get(void); /* AB45:0DB1 (0xAC201) */
uint16_t meas_gate_get_state(void); /* AB77:0A9A (0xAC20A) */
uint16_t meas_core_coord(uint16_t meas_id, uint16_t chan_id); /* AC25:0000 (0xAC250) */
uint16_t meas_core_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* AC25:0272 (0xAC4C2) */
uint16_t meas_core_fpu_compare(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* AC25:02EB (0xAC53B) */
uint16_t meas_core_process_2(void); /* AC25:0412 (0xAC662) */
uint16_t meas_core_dispatch(uint16_t meas_id, uint16_t chan_id); /* AC25:051A (0xAC76A) */
uint16_t meas_stat_fpu_calc(void); /* AC72:0246 (0xAC966) */
uint16_t meas_stat_get_state(void); /* AC72:0274 (0xAC994) */
uint16_t meas_core_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* AC25:0893 (0xACAE3) */
uint16_t fpu_fetch_scaled_sample_impl(uint16_t wfm_id); /* AC25:08CE (0xACB1E) */
uint16_t meas_core_get_state(uint16_t meas_id); /* AC25:0904 (0xACB54) */
uint16_t meas_core_get_state_2(uint16_t meas_id); /* AC25:0971 (0xACBC1) */
uint16_t meas_core_set_state(uint16_t meas_id); /* AC25:098E (0xACBDE) */
uint16_t meas_core_process_3(uint16_t meas_id); /* AC25:09B4 (0xACC04) */
uint16_t meas_param_set_state(uint16_t meas_id, uint16_t chan_id); /* ACC7:0000 (0xACC70) */
uint16_t meas_param_set_state_2(uint16_t meas_id, uint16_t chan_id); /* ACC7:0023 (0xACC93) */
uint16_t meas_param_set_state_3(uint16_t meas_id, uint16_t chan_id); /* ACC7:0046 (0xACCB6) */
uint16_t meas_param_set_state_4(uint16_t meas_id, uint16_t chan_id); /* ACC7:0069 (0xACCD9) */
uint16_t meas_param_set_state_5(uint16_t meas_id, uint16_t chan_id); /* ACC7:008C (0xACCFC) */
uint16_t meas_param_get_state(void); /* ACC7:00A2 (0xACD12) */
uint16_t meas_param_set_state_6(uint16_t meas_id, uint16_t chan_id); /* ACC7:00AF (0xACD1F) */
uint16_t meas_param_set_state_7(uint16_t meas_id, uint16_t chan_id); /* ACC7:00D2 (0xACD42) */
uint16_t meas_param_set_state_8(uint16_t meas_id, uint16_t chan_id); /* ACC7:00F5 (0xACD65) */
uint16_t meas_param_set_state_9(uint16_t meas_id, uint16_t chan_id); /* ACC7:0118 (0xACD88) */
uint16_t meas_param_set_state_10(uint16_t meas_id, uint16_t chan_id); /* ACC7:013B (0xACDAB) */
uint16_t meas_param_set_state_11(uint16_t meas_id, uint16_t chan_id); /* ACC7:015E (0xACDCE) */
uint16_t exec_cmd_157_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg); /* ACC7:0181 (0xACDF1) */
uint16_t exec_cmd_158_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg); /* ACC7:01A4 (0xACE14) */
uint16_t exec_cmd_297_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg); /* ACC7:01C7 (0xACE37) */
uint16_t exec_cmd_296_meas_param_set_state(uint16_t msg_off, uint16_t msg_seg); /* ACC7:01EA (0xACE5A) */
uint16_t meas_param_set_state_12(uint16_t meas_id, uint16_t chan_id); /* ACC7:020D (0xACE7D) */
uint16_t meas_param_set_state_13(uint16_t meas_id, uint16_t chan_id); /* ACC7:0230 (0xACEA0) */
uint16_t meas_param_set_state_14(uint16_t meas_id, uint16_t chan_id); /* ACC7:0253 (0xACEC3) */
uint16_t meas_param_set_state_15(uint16_t meas_id, uint16_t chan_id); /* ACC7:0276 (0xACEE6) */
uint16_t meas_param_set_state_16(uint16_t meas_id, uint16_t chan_id); /* ACC7:0299 (0xACF09) */
uint16_t meas_param_set_state_17(uint16_t meas_id, uint16_t chan_id); /* ACC7:02BC (0xACF2C) */
uint16_t meas_param_get_state_2(uint16_t meas_id, uint16_t chan_id); /* ACC7:02DF (0xACF4F) */
uint16_t meas_param_process(uint16_t meas_id, uint16_t chan_id); /* ACC7:0301 (0xACF71) */
uint16_t meas_param_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* ACC7:034C (0xACFBC) */
uint16_t meas_param_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* ACC7:03F3 (0xAD063) */
uint16_t meas_fmt_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* AD67:0620 (0xADC90) */
uint16_t meas_chan_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* ADDA:003D (0xADDDD) */
uint16_t meas_chan_fpu_compare(uint16_t meas_id, uint16_t chan_id); /* ADDA:0268 (0xAE008) */
uint16_t meas_chan_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* ADDA:02DD (0xAE07D) */
uint16_t meas_chan_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* ADDA:0500 (0xAE2A0) */
uint16_t meas_chan_fpu_scale(uint16_t meas_id); /* ADDA:0682 (0xAE422) */
uint16_t meas_chan_fpu_scale_2(uint16_t meas_id); /* ADDA:08AA (0xAE64A) */
uint16_t meas_chan_fpu_compare_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* ADDA:0AAF (0xAE84F) */
uint16_t meas_chan_fpu_calc(uint16_t meas_id); /* ADDA:0AE8 (0xAE888) */
uint16_t meas_chan_coord(uint16_t meas_id); /* ADDA:0C50 (0xAE9F0) */
uint16_t meas_chan_coord_2(uint16_t meas_id); /* ADDA:0CE9 (0xAEA89) */
uint16_t meas_chan_process_2(uint16_t meas_id); /* ADDA:0F72 (0xAED12) */
uint16_t meas_chan_coord_3(void); /* ADDA:0FD2 (0xAED72) */
uint16_t meas_chan_process_3(void); /* ADDA:10AB (0xAEE4B) */
uint16_t meas_chan_process_4(uint16_t meas_id); /* ADDA:10E3 (0xAEE83) */
uint16_t meas_chan_process_5(uint16_t meas_id, uint16_t chan_id); /* ADDA:1133 (0xAEED3) */
uint16_t meas_chan_process_6(uint16_t meas_id, uint16_t chan_id); /* ADDA:11C9 (0xAEF69) */
uint16_t fp_cmd_hw_io(void); /* AF03:0000 (0xAF030) */
uint16_t meas_lookup_channel_tag_impl(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* ADDA:1295 (0xAF035) */
uint16_t meas_chan_coord_4(uint16_t meas_id, uint16_t chan_id); /* ADDA:132C (0xAF0CC) */
uint16_t meas_chan_process_7(uint16_t meas_id); /* ADDA:13C5 (0xAF165) */
uint16_t meas_chan_process_8(uint16_t meas_id); /* ADDA:142D (0xAF1CD) */
uint16_t meas_chan_process_9(void); /* ADDA:1472 (0xAF212) */
uint16_t meas_chan_process_10(uint16_t meas_id); /* ADDA:14AA (0xAF24A) */
uint16_t meas_chan_fpu_calc_2(uint16_t meas_id); /* ADDA:14E3 (0xAF283) */
uint16_t meas_chan_get_state(uint16_t meas_id, uint16_t chan_id); /* ADDA:1610 (0xAF3B0) */
uint16_t fp_cmd_set_state(uint16_t chan_id, uint16_t item_idx); /* AF03:0385 (0xAF3B5) */
uint16_t fp_cmd_coord(void); /* AF03:03A9 (0xAF3D9) */
uint16_t meas_chan_coord_5(uint16_t meas_id, uint16_t chan_id); /* ADDA:1700 (0xAF4A0) */
uint16_t meas_chan_process_11(uint16_t meas_id, uint16_t chan_id); /* ADDA:1848 (0xAF5E8) */
uint16_t meas_chan_process_12(uint16_t meas_id); /* ADDA:18B1 (0xAF651) */
uint16_t meas_chan_process_13(uint16_t meas_id, uint16_t chan_id); /* ADDA:1907 (0xAF6A7) */
uint16_t meas_chan_process_14(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* ADDA:197F (0xAF71F) */
uint16_t exec_cmd_147_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:0000 (0xAF860) */
uint16_t exec_cmd_148_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:0023 (0xAF883) */
uint16_t exec_cmd_314_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:0046 (0xAF8A6) */
uint16_t exec_cmd_315_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:006A (0xAF8CA) */
uint16_t exec_wfm_cmd_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:008E (0xAF8EE) */
uint16_t exec_wfm_cmd_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:014E (0xAF9AE) */
uint16_t exec_cmd_155_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:016C (0xAF9CC) */
uint16_t exec_cmd_154_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:0190 (0xAF9F0) */
uint16_t exec_cmd_317_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:01B4 (0xAFA14) */
uint16_t exec_cmd_316_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:01D8 (0xAFA38) */
uint16_t exec_wfm_cmd_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:01FC (0xAFA5C) */
uint16_t exec_wfm_cmd_format_str(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:0322 (0xAFB82) */
uint16_t exec_cmd_149_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:0389 (0xAFBE9) */
uint16_t exec_cmd_150_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:03AC (0xAFC0C) */
uint16_t exec_cmd_151_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:03CF (0xAFC2F) */
uint16_t exec_cmd_320_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:03F2 (0xAFC52) */
uint16_t exec_cmd_153_exec_wfm_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* AF86:0416 (0xAFC76) */
uint16_t exec_wfm_cmd_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:043A (0xAFC9A) */
uint16_t exec_wfm_cmd_set_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:05E6 (0xAFE46) */
uint16_t exec_wfm_cmd_set_state_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:0610 (0xAFE70) */
uint16_t exec_wfm_cmd_set_state_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:063A (0xAFE9A) */
uint16_t exec_wfm_cmd_set_state_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:0664 (0xAFEC4) */
uint16_t exec_wfm_cmd_set_state_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:068E (0xAFEEE) */
uint16_t exec_wfm_cmd_format_str_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* AF86:06B8 (0xAFF18) */
uint16_t exec_cmd_152_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* AF86:07F7 (0xB0057) */
uint16_t exec_cmd_294_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* AF86:08C0 (0xB0120) */
uint16_t exec_cmd_318_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* AF86:09CD (0xB022D) */
uint16_t exec_cmd_295_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* AF86:0ADA (0xB033A) */
uint16_t exec_cmd_319_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* AF86:0BE7 (0xB0447) */
uint16_t exec_cmd_156_exec_wfm_cmd_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* AF86:0CF4 (0xB0554) */
uint16_t exec_wfm_cmd_format_str_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:0DEA (0xB064A) */
uint16_t exec_wfm_cmd_get_state_2(void); /* AF86:0EB4 (0xB0714) */
uint16_t exec_cmd_308_exec_wfm_cmd_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* AF86:0EBD (0xB071D) */
uint16_t hc_cmd_get_state(void); /* AF43:137E (0xB07AE) */
uint16_t exec_wfm_cmd_get_state_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* AF86:0F70 (0xB07D0) */
uint16_t hc_cmd_fpu_calc(uint16_t wfm_id, uint16_t buf_off); /* AF43:13C3 (0xB07F3) */
uint16_t exec_wfm_cmd_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* AF86:0FBA (0xB081A) */
uint16_t exec_wfm_cmd_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* AF86:10EB (0xB094B) */
uint16_t exec_wfm_cmd_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* AF86:11C3 (0xB0A23) */
uint16_t exec_wfm_cmd_eval_2(uint16_t wfm_id); /* AF86:1300 (0xB0B60) */
uint16_t exec_wfm_cmd_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* AF86:132D (0xB0B8D) */
uint16_t exec_wfm_cmd_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off); /* AF86:1372 (0xB0BD2) */
uint16_t exec_wfm_cmd_format_str_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* AF86:13B4 (0xB0C14) */
uint16_t exec_scale_cmd_fpu_scale(uint16_t wfm_id, uint16_t buf_off); /* B0CF:0000 (0xB0CF0) */
uint16_t exec_meas_cmd_fpu_scale(void); /* B0FE:0000 (0xB0FE0) */
uint16_t exec_cmd_073_exec_trace_cmd_dispatch(uint16_t msg_off, uint16_t msg_seg); /* B113:0000 (0xB1130) */
uint16_t exec_trace_cmd_coord(uint16_t wfm_id, uint16_t buf_off); /* B113:0303 (0xB1433) */
uint16_t exec_trace_cmd_coord_2(uint16_t wfm_id, uint16_t buf_off); /* B113:049A (0xB15CA) */
uint16_t exec_trace_cmd_fpu_calc(uint16_t wfm_id, uint16_t buf_off); /* B113:0519 (0xB1649) */
uint16_t exec_trace_cmd_coord_3(uint16_t wfm_id, uint16_t buf_off); /* B113:06F9 (0xB1829) */
uint16_t exec_meas_cmd_coord(uint16_t meas_id, uint16_t chan_id); /* B0FE:0B59 (0xB1B39) */
uint16_t exec_trace_cmd_process(void); /* B113:0AA1 (0xB1BD1) */
uint16_t exec_trace_cmd_coord_4(uint16_t wfm_id); /* B113:0B37 (0xB1C67) */
uint16_t exec_meas_cmd_process(uint16_t meas_id); /* B0FE:0CF8 (0xB1CD8) */
uint16_t exec_meas_cmd_process_2(uint16_t meas_id); /* B0FE:0D2E (0xB1D0E) */
uint16_t exec_trace_cmd_get_state(uint16_t wfm_id, uint16_t buf_off); /* B113:0C2B (0xB1D5B) */
uint16_t exec_meas_cmd_coord_2(uint16_t meas_id, uint16_t chan_id); /* B0FE:0D7E (0xB1D5E) */
uint16_t exec_trace_cmd_process_2(uint16_t wfm_id); /* B113:0CBF (0xB1DEF) */
uint16_t exec_trace_cmd_coord_5(uint16_t wfm_id, uint16_t buf_off); /* B113:0D14 (0xB1E44) */
uint16_t exec_trace_cmd_process_3(uint16_t wfm_id, uint16_t buf_off); /* B113:0DBA (0xB1EEA) */
uint16_t exec_trace_cmd_process_4(uint16_t wfm_id, uint16_t buf_off); /* B113:0EB6 (0xB1FE6) */
uint16_t exec_trace_cmd_coord_6(uint16_t wfm_id); /* B113:0F4B (0xB207B) */
void trig_ctrl_init(void); /* B225:0000 (0xB2250) */
uint16_t exec_cmd_002_trig_lvl_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* B251:0000 (0xB2510) */
uint16_t exec_cmd_013_trig_lvl_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* B251:012C (0xB263C) */
uint16_t trig_lvl_dispatch(uint16_t trig_id, uint16_t src_type); /* B251:0310 (0xB2820) */
uint16_t exec_cmd_003_trig_lvl_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* B251:0406 (0xB2916) */
uint16_t exec_cmd_200_trig_lvl_process(uint16_t msg_off, uint16_t msg_seg); /* B251:052E (0xB2A3E) */
uint16_t trig_lvl_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B251:0557 (0xB2A67) */
uint16_t trig_lvl_dispatch_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* B251:062C (0xB2B3C) */
uint16_t trig_lvl_fpu_compare_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* B251:06B9 (0xB2BC9) */
uint16_t exec_cmd_001_trig_step_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* B2C6:0000 (0xB2C60) */
uint16_t exec_cmd_012_trig_step_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* B2C6:015E (0xB2DBE) */
uint16_t trig_step_dispatch(uint16_t trig_id, uint16_t src_type); /* B2C6:02BB (0xB2F1B) */
uint16_t exec_cmd_000_trig_step_dispatch(uint16_t msg_off, uint16_t msg_seg); /* B2C6:044C (0xB30AC) */
uint16_t trig_step_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B2C6:0648 (0xB32A8) */
uint16_t trig_holdoff_fpu_scale(void); /* B34C:0000 (0xB34C0) */
uint16_t trig_holdoff_fpu_calc(void); /* B34C:00ED (0xB35AD) */
uint16_t trig_holdoff_dispatch(void); /* B34C:018D (0xB364D) */
uint16_t trig_holdoff_dispatch_2(void); /* B34C:025E (0xB371E) */
uint16_t trig_ext_fpu_scale(uint16_t trig_id); /* B38C:0000 (0xB38C0) */
uint16_t trig_ext_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B38C:0157 (0xB3A17) */
uint16_t trig_ext_fpu_calc(void); /* B38C:01BA (0xB3A7A) */
uint16_t trig_ext_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* B38C:026F (0xB3B2F) */
uint16_t trig_ext_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* B38C:032C (0xB3BEC) */
uint16_t trig_ext_fpu_compare_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* B38C:0372 (0xB3C32) */
uint16_t trig_ext_fpu_compare_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* B38C:03B8 (0xB3C78) */
uint16_t trig_ext_fpu_compare_4(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* B38C:03FE (0xB3CBE) */
uint16_t exec_cmd_131_trig_mode_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* B3D2:0000 (0xB3D20) */
uint16_t exec_cmd_127_trig_mode_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* B3D2:01BF (0xB3EDF) */
uint16_t exec_cmd_128_trig_mode_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* B3D2:02BC (0xB3FDC) */
uint16_t trig_cal_get_state(void); /* B401:0000 (0xB4010) */
uint16_t trig_mode_fpu_scale(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags); /* B3D2:0321 (0xB4041) */
uint16_t trig_mode_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* B3D2:054B (0xB426B) */
uint16_t trig_mode_process(uint16_t trig_id); /* B3D2:0737 (0xB4457) */
uint16_t trig_mode_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B3D2:075F (0xB447F) */
uint16_t exec_cmd_129_trig_mode_process(uint16_t msg_off, uint16_t msg_seg); /* B3D2:0802 (0xB4522) */
uint16_t trig_mode_dispatch_2(uint16_t trig_id); /* B3D2:08C5 (0xB45E5) */
uint16_t trig_cal_format_str(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B401:062D (0xB463D) */
uint16_t exec_cmd_130_trig_mode_process(uint16_t msg_off, uint16_t msg_seg); /* B3D2:0948 (0xB4668) */
uint16_t trig_cal_set_state(void); /* B401:06A2 (0xB46B2) */
uint16_t trig_mode_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B3D2:09AD (0xB46CD) */
uint16_t trig_cal_get_state_2(void); /* B401:0776 (0xB4786) */
uint16_t exec_cmd_017_trig_sync_coord(uint16_t msg_off, uint16_t msg_seg); /* B482:0000 (0xB4820) */
uint16_t exec_cmd_018_trig_sync_coord(uint16_t msg_off, uint16_t msg_seg); /* B482:01B4 (0xB49D4) */
uint16_t exec_cmd_019_trig_sync_process(uint16_t msg_off, uint16_t msg_seg); /* B482:036E (0xB4B8E) */
uint16_t exec_cmd_264_trig_sync_process(uint16_t msg_off, uint16_t msg_seg); /* B482:03EF (0xB4C0F) */
uint16_t trig_sync_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B482:0473 (0xB4C93) */
uint16_t meas_t17_set_state(void); /* B4CD:0000 (0xB4CD0) */
uint16_t meas_t17_set_state_2(void); /* B4CD:0024 (0xB4CF4) */
uint16_t task_t17_meas_calc(void); /* B4CD:0044 (0xB4D14) */
uint16_t exec_util_ipc_send(void); /* AB01:A401 (0xB5411) */
uint16_t cursor_t16_set_state(void); /* B592:0000 (0xB5920) */
uint16_t cursor_t16_set_state_2(void); /* B592:0024 (0xB5944) */
uint16_t cursor_t16_set_state_3(void); /* B592:0044 (0xB5964) */
uint16_t cursor_t16_set_state_4(void); /* B592:0064 (0xB5984) */
uint16_t cursor_t16_set_state_5(void); /* B592:0088 (0xB59A8) */
uint16_t cursor_t16_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* B592:00AC (0xB59CC) */
uint16_t task_t16_cursor_monitor(void); /* B592:0112 (0xB5A32) */
uint16_t cursor_t16_fpu_calc(uint16_t meas_id, uint16_t chan_id); /* B592:0C70 (0xB6590) */
uint16_t cursor_t16_fpu_calc_2(uint16_t meas_id, uint16_t chan_id); /* B592:0D39 (0xB6659) */
uint16_t cursor_t16_get_state(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* B592:0E7D (0xB679D) */
uint16_t cursor_t16_fpu_calc_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode, uint16_t limit_val, uint16_t flags); /* B592:0F3F (0xB685F) */
uint16_t cursor_t16_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode, uint16_t limit_val, uint16_t flags); /* B592:0FE6 (0xB6906) */
uint16_t cursor_t16_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* B592:1093 (0xB69B3) */
uint16_t cursor_t16_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* B592:114F (0xB6A6F) */
uint16_t cursor_t16_dispatch_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* B592:120C (0xB6B2C) */
uint16_t cursor_t16_dispatch_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B592:1301 (0xB6C21) */
uint16_t cursor_t16_copy_buf(uint16_t meas_id, uint16_t chan_id); /* B592:1450 (0xB6D70) */
uint16_t cursor_t16_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B592:1487 (0xB6DA7) */
uint16_t cursor_t16_fpu_scale_2(uint16_t meas_id, uint16_t chan_id); /* B592:164D (0xB6F6D) */
uint16_t cursor_t16_fpu_scale_3(uint16_t meas_id, uint16_t chan_id); /* B592:16FF (0xB701F) */
uint16_t cursor_t16_fpu_calc_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B592:17E2 (0xB7102) */
uint16_t cursor_t16_fpu_calc_5(uint16_t meas_id, uint16_t chan_id); /* B592:185D (0xB717D) */
uint16_t cursor_t16_fpu_calc_6(uint16_t meas_id, uint16_t chan_id); /* B592:18BA (0xB71DA) */
uint16_t cursor_t16_fpu_calc_7(uint16_t meas_id, uint16_t chan_id); /* B592:1971 (0xB7291) */
uint16_t cursor_t16_fpu_calc_8(uint16_t meas_id, uint16_t chan_id); /* B592:1A28 (0xB7348) */
uint16_t cursor_t16_get_state_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode); /* B592:1B3B (0xB745B) */
uint16_t cursor_track_get_state(uint16_t meas_id); /* B760:0000 (0xB7600) */
uint16_t cursor_track_process(uint16_t meas_id, uint16_t chan_id); /* B760:0013 (0xB7613) */
uint16_t cursor_track_process_2(uint16_t meas_id, uint16_t chan_id); /* B760:0057 (0xB7657) */
uint16_t cursor_track_process_3(uint16_t meas_id, uint16_t chan_id); /* B760:009B (0xB769B) */
uint16_t cursor_track_dispatch(uint16_t meas_id, uint16_t chan_id); /* B760:00DF (0xB76DF) */
uint16_t cursor_track_process_4(uint16_t meas_id, uint16_t chan_id); /* B760:01C1 (0xB77C1) */
uint16_t cursor_track_ipc_send(uint16_t meas_id, uint16_t chan_id); /* B760:0205 (0xB7805) */
uint16_t exec_cmd_084_cursor_mgr_dispatch(uint16_t msg_off, uint16_t msg_seg); /* B788:0000 (0xB7880) */
uint16_t exec_cmd_174_cursor_mgr_fpu_calc(void); /* B788:0CFF (0xB857F) */
uint16_t exec_cmd_289_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg); /* B788:1022 (0xB88A2) */
uint16_t exec_cmd_121_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg); /* B788:1044 (0xB88C4) */
uint16_t exec_cmd_122_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg); /* B788:1066 (0xB88E6) */
uint16_t exec_cmd_290_cursor_mgr_get_state(uint16_t msg_off, uint16_t msg_seg); /* B788:1088 (0xB8908) */
void cursor_mgr_init(void); /* B788:10AA (0xB892A) */
uint16_t exec_cmd_262_readout_fmt_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* B8AA:0000 (0xB8AA0) */
uint16_t exec_cmd_263_readout_fmt_get_state(void); /* B8AA:0093 (0xB8B33) */
uint16_t readout_fmt_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg); /* B8AA:009C (0xB8B3C) */
uint16_t readout_fmt_format_str(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B8AA:00DD (0xB8B7D) */
uint16_t readout_mgr_init_impl(uint16_t meas_id); /* B8E8:0000 (0xB8E80) */
uint16_t readout_mgr_get_state(void); /* B8E8:044D (0xB92CD) */
uint16_t readout_pos_copy_buf(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode, uint16_t limit_val, uint16_t flags); /* B92F:0000 (0xB92F0) */
uint16_t exec_cmd_031_readout_pos_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* B92F:006A (0xB935A) */
uint16_t exec_cmd_030_readout_pos_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* B92F:0199 (0xB9489) */
uint16_t readout_pos_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B92F:036B (0xB965B) */
uint16_t readout_pos_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B92F:03D6 (0xB96C6) */
uint16_t exec_cmd_033_readout_volt_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* B97C:0000 (0xB97C0) */
uint16_t readout_volt_dispatch(uint16_t meas_id, uint16_t chan_id); /* B97C:01A7 (0xB9967) */
uint16_t exec_cmd_032_readout_volt_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* B97C:0299 (0xB9A59) */
uint16_t readout_volt_format_str(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B97C:03BA (0xB9B7A) */
uint16_t readout_volt_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx); /* B97C:0468 (0xB9C28) */
void acq_ctrl_init(void); /* B9D7:0000 (0xB9D70) */
uint16_t acq_arm_ipc_send(uint16_t trig_id, uint16_t src_type); /* B9EC:0000 (0xB9EC0) */
uint16_t acq_arm_ipc_send_2(uint16_t trig_id, uint16_t src_type); /* B9EC:0056 (0xB9F16) */
uint16_t exec_cmd_300_acq_state_coord(uint16_t msg_off, uint16_t msg_seg); /* B9F8:0000 (0xB9F80) */
uint16_t acq_state_coord(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B9F8:0117 (0xBA097) */
uint16_t acq_state_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* B9F8:01C9 (0xBA149) */
uint16_t acq_state_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode); /* B9F8:02CC (0xBA24C) */
uint16_t exec_cmd_306_acq_reset_process(uint16_t msg_off, uint16_t msg_seg); /* BA5C:0000 (0xBA5C0) */
uint16_t exec_cmd_304_acq_buf_coord(uint16_t msg_off, uint16_t msg_seg); /* BA6F:0000 (0xBA6F0) */
uint16_t acq_buf_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BA6F:01CD (0xBA8BD) */
uint16_t acq_buf_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* BA6F:0325 (0xBAA15) */
uint16_t exec_cmd_299_acq_main_set_state(uint16_t msg_off, uint16_t msg_seg); /* BADA:0000 (0xBADA0) */
uint16_t exec_cmd_307_acq_main_eval(void); /* BADA:0017 (0xBADB7) */
uint16_t exec_cmd_301_acq_main_process(uint16_t msg_off, uint16_t msg_seg); /* BADA:00E6 (0xBAE86) */
uint16_t acq_main_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* BADA:0145 (0xBAEE5) */
uint16_t acq_main_copy_buf_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BADA:0211 (0xBAFB1) */
uint16_t acq_main_eval(uint16_t trig_id, uint16_t src_type); /* BADA:02C5 (0xBB065) */
uint16_t acq_main_get_state(uint16_t trig_id, uint16_t src_type); /* BADA:02F3 (0xBB093) */
uint16_t acq_main_get_state_2(uint16_t trig_id, uint16_t src_type); /* BADA:030E (0xBB0AE) */
uint16_t acq_main_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* BADA:031C (0xBB0BC) */
uint16_t acq_main_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BADA:0376 (0xBB116) */
uint16_t acq_main_coord(uint16_t trig_id, uint16_t src_type); /* BADA:0445 (0xBB1E5) */
uint16_t acq_main_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* BADA:0570 (0xBB310) */
uint16_t acq_main_fpu_calc(uint16_t trig_id, uint16_t src_type); /* BADA:0675 (0xBB415) */
uint16_t param_acq_ctrl_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BB67:0000 (0xBB670) */
uint16_t param_acq_ctrl_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BB67:0077 (0xBB6E7) */
uint16_t acq_unit_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* BB67:00E3 (0xBB753) */
uint16_t acq_unit_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BB67:018C (0xBB7FC) */
uint16_t acq_unit_set_state(void); /* BB67:01D4 (0xBB844) */
uint16_t param_timebase_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BB96:0000 (0xBB960) */
uint16_t param_timebase_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BB96:0314 (0xBBC74) */
uint16_t timebase_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BB96:07A5 (0xBC105) */
uint16_t timebase_process(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* BB96:07EF (0xBC14F) */
uint16_t timebase_process_2(uint16_t trig_id, uint16_t src_type); /* BB96:0877 (0xBC1D7) */
uint16_t timebase_eval_2(void); /* BB96:08FD (0xBC25D) */
uint16_t timebase_get_state(void); /* BB96:098D (0xBC2ED) */
uint16_t timebase_process_3(void); /* BB96:0996 (0xBC2F6) */
uint16_t timebase_process_4(void); /* BB96:0A00 (0xBC360) */
uint16_t timebase_process_5(void); /* BB96:0A3F (0xBC39F) */
uint16_t timebase_dispatch(uint16_t trig_id, uint16_t src_type); /* BB96:0AB6 (0xBC416) */
uint16_t param_acq_display_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BC66:0000 (0xBC660) */
uint16_t cursor_aux_fpu_calc(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off); /* B209:A609 (0xBC699) */
uint16_t param_acq_display_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BC66:0111 (0xBC771) */
uint16_t acq_disp_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BC66:020E (0xBC86E) */
uint16_t acq_disp_eval_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* BC66:0243 (0xBC8A3) */
uint16_t acq_disp_process(uint16_t trig_id, uint16_t src_type); /* BC66:02CE (0xBC92E) */
uint16_t acq_disp_init_fields(void); /* BC66:0438 (0xBCA98) */
uint16_t acq_disp_eval_3(uint16_t trig_id); /* BC66:052E (0xBCB8E) */
uint16_t acq_disp_ipc_send(void); /* BC66:055A (0xBCBBA) */
uint16_t acq_ext_process(void); /* BCC9:0000 (0xBCC90) */
uint16_t param_acq_ext_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BCC9:00AB (0xBCD3B) */
uint16_t param_acq_ext_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* BCC9:0131 (0xBCDC1) */
uint16_t acq_ext_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BCC9:01E2 (0xBCE72) */
uint16_t acq_ext_process_2(uint16_t trig_id, uint16_t src_type); /* BCC9:023C (0xBCECC) */
uint16_t acq_ext_dispatch_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BCC9:02A6 (0xBCF36) */
uint16_t acq_ext_dispatch_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BCC9:0566 (0xBD1F6) */
uint16_t acq_ext_dispatch_4(uint16_t trig_id); /* BCC9:0A48 (0xBD6D8) */
uint16_t acq_ext_dispatch_5(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BCC9:0AC3 (0xBD753) */
uint16_t acq_ext_ipc_send(void); /* BCC9:0CA0 (0xBD930) */
uint16_t acq_ext_eval(uint16_t trig_id); /* BCC9:0CC7 (0xBD957) */
uint16_t acq_ext_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* BCC9:0CFD (0xBD98D) */
uint16_t acq_ext_fpu_scale(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode); /* BCC9:0D9E (0xBDA2E) */
uint16_t acq_ext_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* BCC9:0EB5 (0xBDB45) */
uint16_t acq_ext_fpu_calc_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode); /* BCC9:0F1F (0xBDBAF) */
uint16_t acq_ext_ipc_send_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode); /* BCC9:1030 (0xBDCC0) */
uint16_t acq_ext_ipc_send_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* BCC9:10B1 (0xBDD41) */
uint16_t acq_ext_ipc_send_4(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg); /* BCC9:110C (0xBDD9C) */
uint16_t acq_ext_ipc_send_5(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg); /* BCC9:11A7 (0xBDE37) */
uint16_t acq_ext_get_state(void); /* BCC9:12C3 (0xBDF53) */
uint16_t acq_ext_query_param(uint16_t trig_id); /* BCC9:12F0 (0xBDF80) */
uint16_t readout_undef_a_get_state(uint16_t meas_id, uint16_t chan_id); /* BE37:0000 (0xBE370) */
uint16_t exec_cmd_088_readout_undef_process(uint16_t msg_off, uint16_t msg_seg); /* BE39:0000 (0xBE390) */
uint16_t exec_cmd_087_readout_undef_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* BE39:0112 (0xBE4A2) */
uint16_t readout_undef_process(void); /* BE39:035A (0xBE6EA) */
uint16_t exec_cmd_086_acq_record_ipc_send(uint16_t msg_off, uint16_t msg_seg); /* BE7A:0000 (0xBE7A0) */
uint16_t acq_record_process(void); /* BE7A:00FD (0xBE89D) */
uint16_t acq_record_query_param(void); /* BE7A:013D (0xBE8DD) */
uint16_t acq_record_ipc_send(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BE7A:0186 (0xBE926) */
uint16_t acq_record_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BE7A:0B09 (0xBF2A9) */
uint16_t acq_record_apply_param(uint16_t trig_id, uint16_t src_type); /* BE7A:0F08 (0xBF6A8) */
uint16_t acq_record_fpu_calc_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope); /* BE7A:11B5 (0xBF955) */
uint16_t acq_record_copy_buf(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BE7A:12F3 (0xBFA93) */
uint16_t acq_record_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* BE7A:13E8 (0xBFB88) */
uint16_t acq_record_process_3(uint16_t trig_id, uint16_t src_type); /* BE7A:1439 (0xBFBD9) */
uint16_t exec_cmd_085_wfm_label_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* C006:0000 (0xC0060) */
uint16_t exec_cmd_132_wfm_label_copy_buf(uint16_t msg_off, uint16_t msg_seg); /* C006:0256 (0xC02B6) */
uint16_t wfm_label_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* C006:04F7 (0xC0557) */
uint16_t tbc_msg_copy_buf(uint16_t trig_id, uint16_t src_type); /* B601:A801 (0xC0811) */
uint16_t wfm_label_copy_buf_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C006:0A22 (0xC0A82) */
uint16_t wfm_label_copy_buf_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C006:0AA2 (0xC0B02) */
uint16_t wfm_label_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C006:0CB0 (0xC0D10) */
uint16_t wfm_label_copy_buf_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C006:0F7D (0xC0FDD) */
uint16_t exec_cmd_125_wfm_expr_a_process(uint16_t msg_off, uint16_t msg_seg); /* C11B:0000 (0xC11B0) */
uint16_t wfm_expr_a_process(uint16_t wfm_id, uint16_t buf_off); /* C11B:006D (0xC121D) */
uint16_t wfm_expr_b_fpu_calc(void); /* C129:0000 (0xC1290) */
uint16_t wfm_expr_b_eval(void); /* C129:0183 (0xC1413) */
uint16_t wfm_expr_c_copy_buf(uint16_t wfm_id, uint16_t buf_off); /* C151:0000 (0xC1510) */
uint16_t wfm_expr_c_copy_buf_2(uint16_t wfm_id, uint16_t buf_off); /* C151:00A6 (0xC15B6) */
uint16_t exec_cmd_171_wfm_expr_d_process(void); /* C17B:0000 (0xC17B0) */
uint16_t exec_cmd_170_wfm_expr_d_process(uint16_t msg_off, uint16_t msg_seg); /* C17B:00ED (0xC189D) */
uint16_t ll1_parser_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C190:040C (0xC1D0C) */
uint16_t ll1_parser_process_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C190:043F (0xC1D3F) */
uint16_t ll1_parser_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C190:04A2 (0xC1DA2) */
uint16_t ll1_parser_dispatch(uint16_t wfm_id); /* C190:0505 (0xC1E05) */
uint16_t ll1_parser_process_4(void); /* C190:0721 (0xC2021) */
uint16_t ll1_parser_process_5(uint16_t wfm_id, uint16_t buf_off); /* C190:076A (0xC206A) */
uint16_t ll1_parser_get_state(void); /* C190:07E4 (0xC20E4) */
uint16_t ll1_parser_process_6(uint16_t wfm_id, uint16_t buf_off); /* C190:07ED (0xC20ED) */
uint16_t ll1_parser_dispatch_2(uint16_t wfm_id, uint16_t buf_off); /* C190:0814 (0xC2114) */
uint16_t ll1_parser_dispatch_3(uint16_t wfm_id, uint16_t buf_off); /* C190:08C9 (0xC21C9) */
uint16_t ll1_parser_eval(void); /* C190:0A91 (0xC2391) */
uint16_t ll1_parser_init_fields(void); /* C190:0AC3 (0xC23C3) */
uint16_t ll1_parser_eval_2(uint16_t wfm_id, uint16_t buf_off); /* C190:0B2B (0xC242B) */
uint16_t ll1_parser_copy_buf(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* C190:0B6C (0xC246C) */
uint16_t ll1_parser_process_7(uint16_t wfm_id, uint16_t buf_off); /* C190:0C44 (0xC2544) */
uint16_t ll1_parser_get_state_2(void); /* C190:0CDE (0xC25DE) */
uint16_t ll1_parser_eval_3(uint16_t wfm_id, uint16_t buf_off); /* C190:0CFA (0xC25FA) */
uint16_t ll1_parser_process_8(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* C190:0D39 (0xC2639) */
uint16_t ll1_parser_eval_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* C190:0D98 (0xC2698) */
uint16_t ll1_parser_set_state(uint16_t wfm_id, uint16_t buf_off); /* C190:0DFA (0xC26FA) */
uint16_t ll1_parser_copy_buf_2(uint16_t wfm_id, uint16_t buf_off); /* C190:0E1F (0xC271F) */
uint16_t ll1_parser_copy_buf_3(uint16_t wfm_id, uint16_t buf_off); /* C190:0EC8 (0xC27C8) */
uint16_t ll1_parser_eval_5(uint16_t wfm_id, uint16_t buf_off); /* C190:0F58 (0xC2858) */
uint16_t ll1_parser_eval_6(uint16_t wfm_id, uint16_t buf_off); /* C190:0FBD (0xC28BD) */
uint16_t ll1_parser_process_9(uint16_t wfm_id); /* C190:0FFF (0xC28FF) */
uint16_t ll1_parser_dispatch_4(uint16_t wfm_id, uint16_t buf_off); /* C190:104D (0xC294D) */
uint16_t ll1_parser_process_10(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* C190:10DA (0xC29DA) */
uint16_t ll1_parser_coord(void); /* C190:1160 (0xC2A60) */
uint16_t ll1_parser_process_11(void); /* C190:11F2 (0xC2AF2) */
uint16_t ll1_parser_process_12(void); /* C190:124B (0xC2B4B) */
uint16_t ll1_parser_process_13(void); /* C190:12AA (0xC2BAA) */
uint16_t ll1_parser_process_14(void); /* C190:1309 (0xC2C09) */
uint16_t ll1_parser_coord_2(void); /* C190:1368 (0xC2C68) */
uint16_t ll1_parser_fpu_calc(void); /* C190:13E6 (0xC2CE6) */
uint16_t ll1_parser_coord_3(void); /* C190:14D8 (0xC2DD8) */
uint16_t ll1_parser_coord_4(void); /* C190:153D (0xC2E3D) */
uint16_t ll1_parser_coord_5(uint16_t wfm_id); /* C190:1662 (0xC2F62) */
uint16_t ll1_parser_process_15(uint16_t wfm_id, uint16_t buf_off); /* C190:17A0 (0xC30A0) */
uint16_t ll1_parser_process_16(uint16_t wfm_id, uint16_t buf_off); /* C190:1840 (0xC3140) */
uint16_t ll1_parser_process_17(uint16_t wfm_id, uint16_t buf_off); /* C190:18E8 (0xC31E8) */
uint16_t trig_route_init_fields(void); /* C38A:0000 (0xC38A0) */
uint16_t trig_route_process(uint16_t trig_id); /* C38A:00C2 (0xC3962) */
uint16_t trig_apply_source_config_impl(uint16_t trig_id, uint16_t src_type); /* C38A:02B9 (0xC3B59) */
uint16_t trig_route_process_2(uint16_t trig_id); /* C38A:096E (0xC420E) */
uint16_t trig_route_get_state(uint16_t trig_id, uint16_t src_type); /* C38A:09B1 (0xC4251) */
uint16_t trig_route_get_state_2(uint16_t trig_id, uint16_t src_type); /* C38A:09CB (0xC426B) */
uint16_t trig_route_coord(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* C38A:09E6 (0xC4286) */
uint16_t trig_route_coord_2(uint16_t trig_id, uint16_t src_type); /* C38A:0A96 (0xC4336) */
uint16_t trig_route_fpu_calc(uint16_t trig_id, uint16_t src_type); /* C38A:0C36 (0xC44D6) */
uint16_t trig_route_coord_3(uint16_t trig_id, uint16_t src_type); /* C38A:0D29 (0xC45C9) */
uint16_t trig_route_fpu_compare(uint16_t trig_id, uint16_t src_type); /* C38A:0E19 (0xC46B9) */
uint16_t trig_route_eval(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* C38A:1290 (0xC4B30) */
uint16_t trig_route_dispatch(uint16_t trig_id, uint16_t src_type); /* C38A:133D (0xC4BDD) */
uint16_t trig_route_process_3(uint16_t trig_id); /* C38A:1675 (0xC4F15) */
uint16_t trig_route_process_4(uint16_t trig_id); /* C38A:16B8 (0xC4F58) */
uint16_t trig_route_fpu_calc_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg); /* C38A:16FB (0xC4F9B) */
uint16_t trig_route_fpu_calc_3(uint16_t trig_id); /* C38A:183F (0xC50DF) */
uint16_t trig_route_eval_2(uint16_t trig_id); /* C38A:1906 (0xC51A6) */
uint16_t trig_hw_coord(uint16_t trig_id); /* C52B:0000 (0xC52B0) */
uint16_t trig_hw_process(uint16_t trig_id, uint16_t src_type); /* C52B:04C6 (0xC5776) */
uint16_t trig_hw_coord_2(uint16_t trig_id); /* C52B:050B (0xC57BB) */
uint16_t trig_hw_coord_3(uint16_t trig_id); /* C52B:05C8 (0xC5878) */
uint16_t trig_hw_dispatch(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* C52B:087D (0xC5B2D) */
uint16_t trig_hw_process_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* C52B:0E9F (0xC614F) */
uint16_t trig_hw_dispatch_2(uint16_t trig_id); /* C52B:0FE6 (0xC6296) */
uint16_t trig_hw_coord_4(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* C52B:1339 (0xC65E9) */
uint16_t trig_hw_get_state(uint16_t trig_id); /* C52B:142E (0xC66DE) */
uint16_t trig_hw_process_3(uint16_t trig_id); /* C52B:1442 (0xC66F2) */
uint16_t trig_hw_process_4(uint16_t trig_id); /* C52B:14E5 (0xC6795) */
uint16_t trig_hw_coord_5(uint16_t trig_id, uint16_t src_type); /* C52B:1590 (0xC6840) */
uint16_t trig_tb_dispatch(uint16_t trig_id, uint16_t src_type); /* C691:0000 (0xC6910) */
uint16_t trig_tb_coord(uint16_t trig_id, uint16_t src_type); /* C691:011E (0xC6A2E) */
uint16_t trig_tb_coord_2(uint16_t trig_id, uint16_t src_type); /* C691:029A (0xC6BAA) */
uint16_t trig_tb_fpu_calc(uint16_t trig_id, uint16_t src_type); /* C691:04E1 (0xC6DF1) */
uint16_t trig_tb_process(uint16_t trig_id, uint16_t src_type); /* C691:058D (0xC6E9D) */
uint16_t trig_tb_dispatch_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* C691:061F (0xC6F2F) */
uint16_t trig_tb_dispatch_3(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode); /* C691:07B3 (0xC70C3) */
uint16_t trig_tb_dispatch_4(uint16_t trig_id, uint16_t src_type); /* C691:0963 (0xC7273) */
uint16_t trig_tb_dispatch_5(uint16_t trig_id, uint16_t src_type); /* C691:0E0B (0xC771B) */
uint16_t trig_tb_dispatch_6(uint16_t trig_id, uint16_t src_type); /* C691:0FA7 (0xC78B7) */
uint16_t trig_tb_eval(uint16_t trig_id); /* C691:1113 (0xC7A23) */
uint16_t wfm_router_subscribe_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* C7BF:0000 (0xC7BF0) */
uint16_t wfm_router_unsubscribe_all_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C7BF:06F7 (0xC82E7) */
uint16_t wfm_router_ipc_send(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C7BF:0A07 (0xC85F7) */
uint16_t wfm_router_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C7BF:0C44 (0xC8834) */
uint16_t wfm_router_find_stream_impl(uint16_t wfm_id, uint16_t buf_off); /* C7BF:0E34 (0xC8A24) */
uint16_t wfm_router_set_state(void); /* C7BF:0EBE (0xC8AAE) */
uint16_t wfm_router_set_state_2(void); /* C7BF:0EDE (0xC8ACE) */
void wfm_router_init(void); /* C7BF:0EFE (0xC8AEE) */
uint16_t wfm_router_ipc_send_2(uint16_t wfm_id, uint16_t buf_off); /* C7BF:102A (0xC8C1A) */
uint16_t wfm_router_process_2(uint16_t wfm_id); /* C7BF:107D (0xC8C6D) */
uint16_t wfm_router_ipc_send_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C7BF:10DD (0xC8CCD) */
uint16_t wfm_stream_dispatch(uint16_t wfm_id); /* C8D2:0000 (0xC8D20) */
uint16_t wfm_stream_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* C8D2:0449 (0xC9169) */
uint16_t wfm_stream_process(uint16_t wfm_id); /* C8D2:07A9 (0xC94C9) */
uint16_t wfm_stream_eval(uint16_t wfm_id, uint16_t buf_off); /* C8D2:0822 (0xC9542) */
uint16_t wfm_stream_process_2(uint16_t wfm_id); /* C8D2:0878 (0xC9598) */
uint16_t wfm_stream_dispatch_3(uint16_t wfm_id); /* C8D2:0946 (0xC9666) */
uint16_t wfm_stream_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* C8D2:0AA7 (0xC97C7) */
uint16_t wfm_stream_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* C8D2:0AEA (0xC980A) */
uint16_t wfm_stream_process_4(uint16_t wfm_id); /* C8D2:0B2C (0xC984C) */
uint16_t wfm_stream_fpu_calc_2(uint16_t wfm_id); /* C8D2:0BA7 (0xC98C7) */
uint16_t exec_cmd_328_cal_mgr_process(uint16_t msg_off, uint16_t msg_seg); /* C99A:0000 (0xC99A0) */
uint16_t cal_mgr_ipc_send(uint16_t slot_id, uint16_t mod_idx); /* C99A:00C2 (0xC9A62) */
uint16_t cal_mgr_ipc_send_2(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code); /* C99A:0212 (0xC9BB2) */
uint16_t cal_mgr_fpu_calc(uint16_t wfm_id, uint16_t buf_off); /* C99A:0796 (0xCA136) */
uint16_t cal_mgr_ipc_send_3(uint16_t slot_id, uint16_t mod_idx); /* C99A:081D (0xCA1BD) */
uint16_t cal_mgr_ipc_send_4(uint16_t slot_id, uint16_t mod_idx); /* C99A:08B2 (0xCA252) */
uint16_t cal_mgr_process(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code); /* C99A:0922 (0xCA2C2) */
uint16_t cal_mgr_eval(uint16_t slot_id, uint16_t mod_idx); /* C99A:0999 (0xCA339) */
void cal_mgr_init(void); /* C99A:09DA (0xCA37A) */
uint16_t cal_step_fpu_calc(void); /* CA44:0000 (0xCA440) */
uint16_t cal_step_process(void); /* CA44:003C (0xCA47C) */
uint16_t cal_step_fpu_scale(void); /* CA44:00A0 (0xCA4E0) */
uint16_t cal_step_fpu_scale_2(void); /* CA44:01EA (0xCA62A) */
uint16_t cal_step_process_2(void); /* CA44:0293 (0xCA6D3) */
uint16_t cal_step_fpu_compare(void); /* CA44:02FF (0xCA73F) */
uint16_t cal_step_fpu_calc_2(void); /* CA44:04E0 (0xCA920) */
uint16_t cal_step_fpu_scale_3(void); /* CA44:051C (0xCA95C) */
uint16_t cal_step_fpu_calc_3(void); /* CA44:069B (0xCAADB) */
uint16_t cal_step_fpu_calc_4(void); /* CA44:06D7 (0xCAB17) */
uint16_t cal_step_fpu_calc_5(void); /* CA44:0713 (0xCAB53) */
uint16_t cal_step_process_3(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg, uint16_t flags); /* CA44:0744 (0xCAB84) */
uint16_t cal_step_copy_buf(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg); /* CA44:077A (0xCABBA) */
uint16_t cal_step_fpu_calc_6(void); /* CA44:0836 (0xCAC76) */
uint16_t cal_step_get_state(void); /* CA44:0872 (0xCACB2) */
uint16_t wfm_sched_set_state(void); /* CAD3:0000 (0xCAD30) */
uint16_t wfm_sched_set_state_2(void); /* CAD3:0020 (0xCAD50) */
uint16_t wfm_sched_set_state_3(void); /* CAD3:0040 (0xCAD70) */
uint16_t wfm_sched_set_state_4(void); /* CAD3:0064 (0xCAD94) */
uint16_t task_t19_wfm_scheduler(void); /* CAD3:00A8 (0xCADD8) */
uint16_t wfm_sched_process(void); /* CAD3:03D9 (0xCB109) */
uint16_t wfm_sched_coord(uint16_t wfm_id); /* CAD3:0561 (0xCB291) */
uint16_t wfm_sched_slot_ipc_send(uint16_t wfm_id, uint16_t buf_off); /* CB88:0000 (0xCB880) */
uint16_t wfm_sched_slot_ipc_send_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* CB88:01D2 (0xCBA52) */
uint16_t wfm_sched_slot_ipc_send_3(uint16_t wfm_id, uint16_t buf_off); /* CB88:0338 (0xCBBB8) */
uint16_t wfm_sched_slot_process(uint16_t wfm_id, uint16_t buf_off); /* CB88:03EB (0xCBC6B) */
uint16_t wfm_sched_sync_dispatch(void); /* CBCF:0000 (0xCBCF0) */
uint16_t wfm_sched_sync_get_state(void); /* CBCF:0027 (0xCBD17) */
uint16_t wfm_sched_sync_eval(void); /* CBCF:0037 (0xCBD27) */
uint16_t wfm_sched_sync_eval_2(void); /* CBCF:0075 (0xCBD65) */
uint16_t wfm_sched_sync_process(uint16_t wfm_id, uint16_t buf_off); /* CBCF:00A9 (0xCBD99) */
uint16_t wfm_sched_sync_process_2(uint16_t wfm_id, uint16_t buf_off); /* CBCF:00F4 (0xCBDE4) */
uint16_t wfm_sched_sync_dispatch_2(uint16_t wfm_id, uint16_t buf_off); /* CBCF:0121 (0xCBE11) */
uint16_t wfm_sched_sync_coord(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CBCF:05D6 (0xCC2C6) */
uint16_t wfm_sched_q_process(uint16_t wfm_id, uint16_t buf_off); /* CC53:0000 (0xCC530) */
uint16_t wfm_sched_q_get_state(void); /* CC53:0043 (0xCC573) */
uint16_t wfm_sched_ctl_copy_buf(uint16_t wfm_id, uint16_t buf_off); /* CC5B:0000 (0xCC5B0) */
uint16_t wfm_sched_ctl_coord(uint16_t wfm_id); /* CC5B:0491 (0xCCA41) */
uint16_t wfm_sched_ctl_coord_2(uint16_t wfm_id); /* CC5B:053E (0xCCAEE) */
uint16_t wfm_sched_dsp_query_param(uint16_t wfm_id, uint16_t buf_off); /* CCBC:0000 (0xCCBC0) */
uint16_t wfm_sched_dsp_coord(uint16_t wfm_id, uint16_t buf_off); /* CCBC:023F (0xCCDFF) */
uint16_t wfm_sched_dsp_copy_buf(uint16_t wfm_id); /* CCBC:0306 (0xCCEC6) */
uint16_t wfm_sched_dsp_get_state(uint16_t wfm_id); /* CCBC:04A9 (0xCD069) */
uint16_t wfm_sched_dsp_process(uint16_t wfm_id); /* CCBC:04C2 (0xCD082) */
uint16_t wfm_sched_dsp_get_state_2(uint16_t wfm_id); /* CCBC:051B (0xCD0DB) */
uint16_t dsp_win_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* CD11:0000 (0xCD110) */
uint16_t dsp_win_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* CD11:038E (0xCD49E) */
uint16_t dsp_win_process_2(uint16_t wfm_id); /* CD11:048E (0xCD59E) */
uint16_t dsp_win_process_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* CD11:04FB (0xCD60B) */
uint16_t dsp_win_process_4(uint16_t wfm_id); /* CD11:05E8 (0xCD6F8) */
uint16_t dsp_win_get_state(uint16_t wfm_id); /* CD11:064B (0xCD75B) */
uint16_t dsp_win_get_state_2(uint16_t wfm_id); /* CD11:0670 (0xCD780) */
uint16_t dsp_win_get_state_3(uint16_t wfm_id); /* CD11:0695 (0xCD7A5) */
uint16_t dsp_win_get_state_4(uint16_t wfm_id); /* CD11:06A9 (0xCD7B9) */
uint16_t dsp_win_get_state_5(uint16_t wfm_id); /* CD11:06BD (0xCD7CD) */
uint16_t dsp_win_get_state_6(uint16_t wfm_id); /* CD11:06D9 (0xCD7E9) */
uint16_t dsp_win_get_state_7(uint16_t wfm_id); /* CD11:06F5 (0xCD805) */
uint16_t dsp_win_get_state_8(uint16_t wfm_id); /* CD11:0709 (0xCD819) */
uint16_t dsp_win_coord(uint16_t wfm_id); /* CD11:071D (0xCD82D) */
uint16_t dsp_win_coord_2(uint16_t wfm_id); /* CD11:075F (0xCD86F) */
uint16_t dsp_fir_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* CD8F:0040 (0xCD930) */
uint16_t dsp_fir_init_fields_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* CD8F:00D8 (0xCD9C8) */
uint16_t dsp_fir_eval(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CD8F:0171 (0xCDA61) */
uint16_t dsp_fir_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* CD8F:0197 (0xCDA87) */
uint16_t dsp_fir_eval_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CD8F:0216 (0xCDB06) */
uint16_t dsp_acc_eval(uint16_t wfm_id, uint16_t buf_off); /* CDB7:0040 (0xCDBB0) */
uint16_t dsp_acc_eval_2(uint16_t wfm_id, uint16_t buf_off); /* CDB7:009F (0xCDC0F) */
uint16_t dsp_acc_get_state(uint16_t wfm_id, uint16_t buf_off); /* CDB7:00FF (0xCDC6F) */
uint16_t dsp_acc_eval_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* CDB7:0113 (0xCDC83) */
uint16_t dsp_acc_eval_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* CDB7:017F (0xCDCEF) */
uint16_t dsp_acc_eval_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* CDB7:01E9 (0xCDD59) */
uint16_t dsp_scale_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* CDD8:006C (0xCDDEC) */
uint16_t dsp_scale_fpu_calc(uint16_t wfm_id); /* CDD8:00B1 (0xCDE31) */
uint16_t dsp_scale_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off); /* CDD8:00D6 (0xCDE56) */
uint16_t dsp_scale_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off); /* CDD8:0145 (0xCDEC5) */
uint16_t dsp_clip_get_state(void); /* CDCC:0222 (0xCDEE2) */
uint16_t dsp_scale_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off); /* CDD8:0197 (0xCDF17) */
uint16_t boxcar_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CDF5:005E (0xCDFAE) */
uint16_t boxcar_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* CDF5:0090 (0xCDFE0) */
uint16_t boxcar_eval(uint16_t wfm_id); /* CDF5:010E (0xCE05E) */
uint16_t boxcar_get_state(uint16_t wfm_id); /* CDF5:0145 (0xCE095) */
uint16_t boxcar_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CDF5:016A (0xCE0BA) */
uint16_t boxcar_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* CDF5:0196 (0xCE0E6) */
uint16_t boxcar_process(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* CDF5:01B3 (0xCE103) */
uint16_t boxcar_get_state_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* CDF5:0208 (0xCE158) */
uint16_t boxcar_eval_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* CDF5:0225 (0xCE175) */
uint16_t boxcar_slide_core_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* CDF5:0252 (0xCE1A2) */
uint16_t boxcar_init_edge_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* CDF5:02C8 (0xCE218) */
uint16_t boxcar_finish_edge_impl(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* CDF5:034B (0xCE29B) */
uint16_t boxcar_init_fields(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags); /* CDF5:03C3 (0xCE313) */
uint16_t dsp_zero_process(void); /* CE59:0000 (0xCE590) */
uint16_t dsp_zero_query_param(uint16_t wfm_id, uint16_t buf_off); /* CE59:003A (0xCE5CA) */
uint16_t dsp_copy_set_state(void); /* CE72:0000 (0xCE720) */
uint16_t dsp_copy_set_state_2(void); /* CE72:0020 (0xCE740) */
uint16_t dsp_copy_process(void); /* CE72:0040 (0xCE760) */
uint16_t dsp_min_process(uint16_t wfm_id); /* CE7D:0000 (0xCE7D0) */
uint16_t cal_stream_get_state(void); /* C7F0:6900 (0xCE800) */
uint16_t dsp_max_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* CE83:0000 (0xCE830) */
uint16_t exec_cmd_313_dsp_peak_coord(uint16_t msg_off, uint16_t msg_seg); /* CEB7:0000 (0xCEB70) */
uint16_t dsp_peak_ipc_send(uint16_t wfm_id, uint16_t buf_off); /* CEB7:0055 (0xCEBC5) */
uint16_t exec_cmd_336_dsp_peak_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* CEB7:00E3 (0xCEC53) */
uint16_t exec_cmd_326_dsp_env_process(uint16_t msg_off, uint16_t msg_seg); /* CED3:0000 (0xCED30) */
uint16_t exec_cmd_327_dsp_env_coord(uint16_t msg_off, uint16_t msg_seg); /* CED3:0027 (0xCED57) */
uint16_t dsp_env_get_state(uint16_t wfm_id); /* CED3:00F7 (0xCEE27) */
uint16_t exec_cmd_333_dsp_env_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* CED3:0114 (0xCEE44) */
uint16_t exec_cmd_334_dsp_env_fpu_compare(uint16_t msg_off, uint16_t msg_seg); /* CED3:01B2 (0xCEEE2) */
uint16_t exec_cmd_337_dsp_env_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* CED3:022F (0xCEF5F) */
uint16_t exec_cmd_025_dsp_env_dispatch(void); /* CED3:0292 (0xCEFC2) */
uint16_t cal_scale_dispatch(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:0000 (0xCF280) */
uint16_t cal_scale_dispatch_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:0070 (0xCF2F0) */
uint16_t cal_scale_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:00D8 (0xCF358) */
uint16_t cal_scale_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:0122 (0xCF3A2) */
uint16_t cal_scale_fpu_scale_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:016C (0xCF3EC) */
uint16_t cal_scale_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* CF28:01AE (0xCF42E) */
uint16_t cal_scale_fpu_scale_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:01DC (0xCF45C) */
uint16_t cal_scale_fpu_scale_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:023E (0xCF4BE) */
uint16_t cal_scale_fpu_scale_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:0278 (0xCF4F8) */
uint16_t cal_scale_fpu_scale_8(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:02DA (0xCF55A) */
uint16_t cal_scale_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:033C (0xCF5BC) */
uint16_t cal_scale_get_state(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:037E (0xCF5FE) */
uint16_t cal_aux_fpu_calc(uint16_t wfm_id); /* CEF6:06C2 (0xCF622) */
uint16_t cal_scale_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:03C0 (0xCF640) */
uint16_t cal_scale_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* CF28:0402 (0xCF682) */
uint16_t cal_scale_fpu_calc_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt); /* CF28:0444 (0xCF6C4) */
uint16_t cal_scale_fpu_calc_5(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:0486 (0xCF706) */
uint16_t cal_scale_fpu_calc_6(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:04C8 (0xCF748) */
uint16_t cal_scale_fpu_calc_7(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:050A (0xCF78A) */
uint16_t cal_scale_fpu_scale_9(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:054C (0xCF7CC) */
uint16_t cal_scale_fpu_scale_10(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CF28:05CE (0xCF84E) */
uint16_t exec_cmd_324_cal_offset_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* CF8F:0000 (0xCF8F0) */
uint16_t exec_cmd_322_cal_offset_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* CF8F:00F2 (0xCF9E2) */
uint16_t cal_offset_fpu_calc(void); /* CF8F:0200 (0xCFAF0) */
uint16_t cal_offset_fpu_calc_2(void); /* CF8F:029E (0xCFB8E) */
uint16_t cal_disp_fpu_scale(uint16_t wfm_id); /* CFC9:0000 (0xCFC90) */
uint16_t cal_disp_ipc_send(void); /* CFC9:0045 (0xCFCD5) */
uint16_t cal_disp_ipc_send_2(uint16_t win_id, uint16_t elem_id); /* CFC9:006F (0xCFCFF) */
uint16_t cal_disp_fpu_scale_2(uint16_t wfm_id, uint16_t buf_off); /* CFC9:0115 (0xCFDA5) */
uint16_t cal_disp_fpu_scale_3(uint16_t wfm_id); /* CFC9:018C (0xCFE1C) */
uint16_t cal_disp_process(void); /* CFC9:02A4 (0xCFF34) */
uint16_t cal_disp_coord(uint16_t win_id); /* CFC9:02E7 (0xCFF77) */
uint16_t cal_disp_process_2(uint16_t win_id); /* CFC9:037A (0xD000A) */
uint16_t cal_disp_process_3(uint16_t win_id, uint16_t elem_id, uint16_t pos_x, uint16_t pos_y); /* CFC9:03B6 (0xD0046) */
uint16_t cal_disp_process_4(void); /* CFC9:0418 (0xD00A8) */
uint16_t cal_disp_fpu_scale_4(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* CFC9:0470 (0xD0100) */
uint16_t param_cal_display_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* CFC9:055A (0xD01EA) */
uint16_t param_cal_display_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* CFC9:059A (0xD022A) */
uint16_t cal_disp_eval(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* CFC9:05E0 (0xD0270) */
uint16_t cal_disp_format_str(uint16_t win_id, uint16_t elem_id, uint16_t pos_x); /* CFC9:060F (0xD029F) */
uint16_t cal_disp_get_state(void); /* CFC9:06B0 (0xD0340) */
uint16_t tbc_sync_get_state(uint16_t trig_id); /* D035:004E (0xD039E) */
uint16_t tbc_sync_fpu_scale(uint16_t trig_id, uint16_t src_type); /* D035:006B (0xD03BB) */
uint16_t exec_cmd_004_tbc_sync_coord(uint16_t msg_off, uint16_t msg_seg); /* D035:037B (0xD06CB) */
uint16_t tbc_sync_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val); /* D035:056D (0xD08BD) */
uint16_t tbc_sync_fpu_scale_2(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode); /* D035:06CD (0xD0A1D) */
uint16_t tbc_sync_process(uint16_t trig_id); /* D035:07D5 (0xD0B25) */
uint16_t tbc_sync_coord(uint16_t trig_id); /* D035:082F (0xD0B7F) */
uint16_t exec_cmd_027_tbc_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* D0C2:0000 (0xD0C20) */
uint16_t exec_cmd_340_tbc_cmd_get_state(uint16_t msg_off, uint16_t msg_seg); /* D0C2:001A (0xD0C3A) */
uint16_t tbc_cmd_fpu_compare(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* D0C2:0035 (0xD0C55) */
uint16_t tbc_cmd_set_state(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx); /* D0C2:01D7 (0xD0DF7) */
uint16_t exec_cmd_026_tbc_cmd_fpu_calc(uint16_t msg_off, uint16_t msg_seg); /* D0C2:01F3 (0xD0E13) */
uint16_t tbc_cmd_fpu_calc(uint16_t trig_id, uint16_t src_type, uint16_t chan_idx, uint16_t level_val, uint16_t slope, uint16_t mode, uint16_t flags, uint16_t aux_cfg); /* D0C2:03A2 (0xD0FC2) */
uint16_t exec_cmd_029_cal_verify_get_state(uint16_t msg_off, uint16_t msg_seg); /* D107:0000 (0xD1070) */
uint16_t exec_cmd_339_cal_verify_get_state(uint16_t msg_off, uint16_t msg_seg); /* D107:001A (0xD108A) */
uint16_t cal_verify_fpu_compare(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* D107:0035 (0xD10A5) */
uint16_t cal_verify_fpu_calc(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx); /* D107:015D (0xD11CD) */
uint16_t cal_verify_fpu_scale(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode, uint16_t flags, uint16_t aux_val); /* D107:01B3 (0xD1223) */
uint16_t cal_verify_fpu_calc_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg); /* D107:02EF (0xD135F) */
uint16_t exec_cmd_028_cal_verify_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* D107:03C9 (0xD1439) */
uint16_t cal_verify_fpu_calc_3(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx, uint16_t mode); /* D107:0500 (0xD1570) */
uint16_t exec_cmd_104_cal_verify_process(uint16_t msg_off, uint16_t msg_seg); /* D107:0531 (0xD15A1) */
uint16_t exec_cmd_180_cal_verify_fpu_scale(uint16_t msg_off, uint16_t msg_seg); /* D107:05A1 (0xD1611) */
uint16_t hw_table_eval(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off); /* D17A:0000 (0xD17A0) */
uint16_t hw_table_get_state(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off); /* D17A:0031 (0xD17D1) */
uint16_t param_hw_table_set(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* D17A:0056 (0xD17F6) */
uint16_t hw_opt_process(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg); /* D18C:0000 (0xD18C0) */
uint16_t hw_opt_process_2(uint16_t slot_id, uint16_t mod_idx, uint16_t cal_code, uint16_t buf_off, uint16_t buf_seg); /* D18C:003E (0xD18FE) */
uint16_t param_hw_desc_a_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* D194:0031 (0xD1971) */
uint16_t param_hw_desc_c_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* D194:0080 (0xD19C0) */
uint16_t param_hw_table_get(uint16_t attr_id, uint16_t obj_id, uint16_t val_off, uint16_t val_seg); /* D194:00BA (0xD19FA) */
uint16_t cal_slot_copy_buf(void); /* D1ED:0000 (0xD1ED0) */
uint16_t cal_rev_fmt_ipc_send(void); /* D22E:0000 (0xD22E0) */
uint16_t cal_rev_fmt_dispatch(uint16_t win_id, uint16_t elem_id); /* D22E:0090 (0xD2370) */
uint16_t cal_rev_chk_ipc_send(void); /* D272:0000 (0xD2720) */

#endif /* TEK11801_EXP_BANK1_INTERNAL_H */
