/**
 * @file bank0_internal.h
 * @brief Tektronix 11801 EXP Bank 0 ROM — Idiomatic C99 Memory, FPU,
 *        Common-ROM Externs, and Cross-Module Function Declarations.
 */
#ifndef TEK11801_EXP_BANK0_INTERNAL_H
#define TEK11801_EXP_BANK0_INTERNAL_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* 80286 Real-Mode Far Pointer & Sub-Register Helpers */
#define FAR_PTR(seg, off)  ((((uint32_t)(uint16_t)(seg)) << 16) | (uint16_t)(off))
#define FAR_SEG(ptr)       ((uint16_t)(((uint32_t)(ptr)) >> 16))
#define FAR_OFF(ptr)       ((uint16_t)(((uint32_t)(ptr)) & 0xFFFFU))
#define LO_BYTE(r)         ((uint8_t)((uint16_t)(r) & 0xFFU))
#define HI_BYTE(r)         ((uint8_t)(((uint16_t)(r) >> 8) & 0xFFU))
#define SET_LO(r, v)       ((r) = (uint16_t)(((r) & 0xFF00U) | ((uint16_t)(v) & 0xFFU)))
#define SET_HI(r, v)       ((r) = (uint16_t)(((r) & 0x00FFU) | (((uint16_t)(v) & 0xFFU) << 8)))

static inline uint8_t rotl8(uint8_t v, uint8_t n) {
    n &= 7U; return n ? (uint8_t)((v << n) | (v >> (8U - n))) : v;
}
static inline uint8_t rotr8(uint8_t v, uint8_t n) {
    n &= 7U; return n ? (uint8_t)((v >> n) | (v << (8U - n))) : v;
}
static inline uint16_t rotl16(uint16_t v, uint8_t n) {
    n &= 15U; return n ? (uint16_t)((v << n) | (v >> (16U - n))) : v;
}
static inline uint16_t rotr16(uint16_t v, uint8_t n) {
    n &= 15U; return n ? (uint16_t)((v >> n) | (v << (16U - n))) : v;
}

/* Segmented 80286 Real-Mode Memory & Block Primitives */
extern uint8_t  mem_rd8(uint16_t seg, uint16_t off);
extern uint16_t mem_rd16(uint16_t seg, uint16_t off);
extern uint32_t mem_rd32(uint16_t seg, uint16_t off);
extern void     mem_wr8(uint16_t seg, uint16_t off, uint8_t val);
extern void     mem_wr16(uint16_t seg, uint16_t off, uint16_t val);
extern void     mem_wr32(uint16_t seg, uint16_t off, uint32_t val);
extern void     mem_copy8(uint16_t dst_seg, uint16_t dst_off, uint16_t src_seg, uint16_t src_off, uint16_t count);
extern void     mem_copy16(uint16_t dst_seg, uint16_t dst_off, uint16_t src_seg, uint16_t src_off, uint16_t count);
extern void     mem_fill8(uint16_t dst_seg, uint16_t dst_off, uint8_t val, uint16_t count);
extern void     mem_fill16(uint16_t dst_seg, uint16_t dst_off, uint16_t val, uint16_t count);
extern int16_t  mem_cmp8(uint16_t seg_a, uint16_t off_a, uint16_t seg_b, uint16_t off_b, uint16_t count);
extern uint16_t mem_scan8(uint16_t seg, uint16_t off, uint8_t needle, uint16_t count);

/* Intel 80287 FPU Stack & Memory Primitives */
extern double   fpu_rd_f32(uint16_t seg, uint16_t off);
extern double   fpu_rd_f64(uint16_t seg, uint16_t off);
extern void     fpu_wr_f32(uint16_t seg, uint16_t off, double val);
extern void     fpu_wr_f64(uint16_t seg, uint16_t off, double val);
extern void     fpu_push(double val);
extern double   fpu_pop(void);
extern double   fpu_top(void);
extern void     fpu_set_top(double val);
extern uint16_t fpu_cmp(double a, double b);
extern void     fpu_wait(void);
extern uint16_t fpu_status_word(void);
extern void     fpu_set_ctrl_word(uint16_t cw);
extern double   fpu_sqrt(double x);
extern double   fpu_abs(double x);

/* Software Interrupt & Indirect / Cross-Bank Dispatch Helpers */
extern void     sw_interrupt(uint8_t vec);
extern uint16_t rom_far_call(uint16_t seg, uint16_t off, ...);
extern uint16_t indirect_call_far(uint32_t fn_ptr, ...);
extern uint16_t indirect_call_near(uint16_t seg, uint16_t off, ...);

/* Common Fixed ROM (0xE0000..0xFFFFF) External Routines */
extern uint16_t beeper_alert();
extern uint16_t comm_read_with_abort();
extern uint16_t common_diag_check_abort();
extern uint16_t common_diag_report_status();
extern uint16_t common_dsy_send_packet();
extern uint16_t common_dsy_sync_frame();
extern uint16_t common_hc_set_spool_state();
extern uint16_t common_ipc_init_channel();
extern uint16_t common_ipc_post_cmd();
extern uint16_t common_ipc_recv_msg();
extern uint16_t common_ipc_wait_reply();
extern uint16_t common_nvram_read_word();
extern uint16_t common_post_log_result();
extern uint16_t common_post_step_status();
extern uint16_t common_rom_e061_0000_fn();
extern uint16_t common_rom_e082_0000_fn();
extern uint16_t common_rom_e091_0000_fn();
extern uint16_t common_rom_e125_0000_fn();
extern uint16_t common_rom_e125_009a_fn();
extern uint16_t common_rom_e125_0136_fn();
extern uint16_t common_rom_e125_01c3_fn();
extern uint16_t common_rom_e14a_0000_fn();
extern uint16_t common_rom_e153_012f_fn();
extern uint16_t common_rom_e1d4_0000_fn();
extern uint16_t common_rom_e1d4_01e6_fn();
extern uint16_t common_rom_e206_0000_fn();
extern uint16_t common_rom_e29d_0000_fn();
extern uint16_t common_rom_e29d_008a_fn();
extern uint16_t common_rom_e2ac_0000_fn();
extern uint16_t common_rom_e2ac_00a2_fn();
extern uint16_t common_rom_e519_0000_fn();
extern uint16_t common_rom_e55f_07a1_fn();
extern uint16_t common_rom_e55f_0c63_fn();
extern uint16_t common_rom_e673_0123_fn();
extern uint16_t common_rom_e77c_0000_fn();
extern uint16_t common_rom_e77c_0044_fn();
extern uint16_t common_rom_e77c_0353_fn();
extern uint16_t common_rom_e77c_0506_fn();
extern uint16_t common_rom_e77c_0645_fn();
extern uint16_t common_rom_e77c_0858_fn();
extern uint16_t common_rom_e77c_0946_fn();
extern uint16_t common_rom_e77c_0aad_fn();
extern uint16_t common_rom_e77c_0bb5_fn();
extern uint16_t common_rom_e77c_0cc0_fn();
extern uint16_t common_rom_e77c_0d65_fn();
extern uint16_t common_rom_e77c_0f61_fn();
extern uint16_t common_rom_e77c_1088_fn();
extern uint16_t common_rom_e77c_1343_fn();
extern uint16_t common_rom_e77c_1429_fn();
extern uint16_t common_rom_e77c_163a_fn();
extern uint16_t common_rom_e77c_17b1_fn();
extern uint16_t common_rom_e77c_18fa_fn();
extern uint16_t common_rom_e77c_1918_fn();
extern uint16_t common_rom_e77c_1950_fn();
extern uint16_t common_rom_e77c_1967_fn();
extern uint16_t common_rom_e77c_199a_fn();
extern uint16_t common_rom_e77c_19eb_fn();
extern uint16_t common_rom_e77c_1a7d_fn();
extern uint16_t common_rom_e77c_1aba_fn();
extern uint16_t common_rom_e77c_1b84_fn();
extern uint16_t common_rom_e93e_0000_fn();
extern uint16_t common_rom_e93e_004c_fn();
extern uint16_t common_rom_e93e_018d_fn();
extern uint16_t common_rom_e93e_07f3_fn();
extern uint16_t common_rom_e93e_0af1_fn();
extern uint16_t common_rom_e9f5_0000_fn();
extern uint16_t common_rom_ead2_0000_fn();
extern uint16_t common_rom_ead2_0494_fn();
extern uint16_t common_rom_eb96_026c_fn();
extern uint16_t common_rom_ec39_0000_fn();
extern uint16_t common_rom_ec3e_0000_fn();
extern uint16_t common_rom_ec72_0000_fn();
extern uint16_t common_rom_ec72_0100_fn();
extern uint16_t common_rom_ec72_03d1_fn();
extern uint16_t common_rom_ec72_0417_fn();
extern uint16_t common_rom_eceb_0000_fn();
extern uint16_t common_rom_ecf2_0000_fn();
extern uint16_t common_rom_ecf2_0029_fn();
extern uint16_t common_rom_ecf2_006f_fn();
extern uint16_t common_rom_eeb5_008b_fn();
extern uint16_t common_rom_eeb5_00be_fn();
extern uint16_t common_rom_eeb5_00ef_fn();
extern uint16_t common_rom_eeb5_0137_fn();
extern uint16_t common_rom_eeb5_0174_fn();
extern uint16_t common_rom_eeb5_0512_fn();
extern uint16_t common_rom_eeb5_05d8_fn();
extern uint16_t common_rom_eeb5_061c_fn();
extern uint16_t common_rom_eeb5_06a4_fn();
extern uint16_t common_rom_eeb5_06e8_fn();
extern uint16_t common_rom_eeb5_072c_fn();
extern uint16_t common_rom_eeb5_0770_fn();
extern uint16_t common_rom_eeb5_07b2_fn();
extern uint16_t common_rom_ef35_0000_fn();
extern uint16_t common_rom_efc9_0000_fn();
extern uint16_t common_rom_f0bb_0034_fn();
extern uint16_t common_rom_f117_0367_fn();
extern uint16_t common_rom_f117_04c8_fn();
extern uint16_t common_rom_f117_05cb_fn();
extern uint16_t common_rom_f1d1_0046_fn();
extern uint16_t common_rom_f1d1_006c_fn();
extern uint16_t common_rom_f1d1_00dd_fn();
extern uint16_t common_rom_f1d1_0e1d_fn();
extern uint16_t common_rom_f1d1_0e2d_fn();
extern uint16_t common_rom_f1d1_0e40_fn();
extern uint16_t common_rom_f1d1_0e53_fn();
extern uint16_t common_rom_f2eb_0549_fn();
extern uint16_t common_rom_f2eb_0575_fn();
extern uint16_t common_rom_f487_0000_fn();
extern uint16_t common_rom_f487_005f_fn();
extern uint16_t common_rom_f487_0084_fn();
extern uint16_t common_rom_f487_01b7_fn();
extern uint16_t common_rom_f576_0000_fn();
extern uint16_t common_rom_f576_0046_fn();
extern uint16_t common_rom_f576_00cc_fn();
extern uint16_t common_rom_f576_01dc_fn();
extern uint16_t common_rom_f576_023b_fn();
extern uint16_t common_rom_f576_0302_fn();
extern uint16_t common_rom_f5d8_004f_fn();
extern uint16_t common_rom_f5d8_00ca_fn();
extern uint16_t common_rom_f5d8_0130_fn();
extern uint16_t common_rom_f5f3_0a17_fn();
extern uint16_t common_rom_f5f3_0ab2_fn();
extern uint16_t common_rom_f5f3_0b4f_fn();
extern uint16_t common_rom_f5f3_0b61_fn();
extern uint16_t common_rom_f5f3_0b73_fn();
extern uint16_t common_rom_f5f3_0b83_fn();
extern uint16_t common_rom_f5f3_0c6e_fn();
extern uint16_t common_rom_f74c_0086_fn();
extern uint16_t common_rom_f78e_030f_fn();
extern uint16_t common_rom_f7d0_0031_fn();
extern uint16_t common_rom_f7de_00cb_fn();
extern uint16_t common_rom_f7de_0113_fn();
extern uint16_t common_rom_f7fe_0000_fn();
extern uint16_t common_rom_f800_0000_fn();
extern uint16_t common_rom_f818_0000_fn();
extern uint16_t common_rom_f820_0000_fn();
extern uint16_t common_rom_f98b_0000_fn();
extern uint16_t common_rom_f98b_0050_fn();
extern uint16_t common_rom_f98b_0077_fn();
extern uint16_t common_rom_f9ca_00a6_fn();
extern uint16_t common_rom_f9e6_0000_fn();
extern uint16_t common_rom_f9e6_0014_fn();
extern uint16_t common_rom_f9e6_0028_fn();
extern uint16_t common_rom_f9e6_0064_fn();
extern uint16_t common_rom_f9e6_0078_fn();
extern uint16_t common_rom_f9e6_008c_fn();
extern uint16_t common_rom_f9e6_00a0_fn();
extern uint16_t common_rom_f9e6_00b4_fn();
extern uint16_t common_rom_faca_0000_fn();
extern uint16_t common_rom_faca_0052_fn();
extern uint16_t common_rom_fad2_0051_fn();
extern uint16_t common_rom_fad2_0085_fn();
extern uint16_t common_rom_fad2_00d3_fn();
extern uint16_t common_rom_fad2_010c_fn();
extern uint16_t common_rom_fad2_0149_fn();
extern uint16_t common_rom_fad2_0182_fn();
extern uint16_t common_rom_fad2_01bb_fn();
extern uint16_t common_rom_fad2_01fd_fn();
extern uint16_t common_rom_fad2_023f_fn();
extern uint16_t common_rom_fad2_028d_fn();
extern uint16_t common_rom_fad2_02cf_fn();
extern uint16_t common_rom_fad2_030b_fn();
extern uint16_t common_rom_fad2_033f_fn();
extern uint16_t common_rom_fad2_0373_fn();
extern uint16_t common_rom_fad2_03b0_fn();
extern uint16_t common_rom_fad2_045b_fn();
extern uint16_t common_rom_fad2_0494_fn();
extern uint16_t common_rom_fad2_053c_fn();
extern uint16_t common_rom_fad2_057b_fn();
extern uint16_t common_rom_fad2_05cb_fn();
extern uint16_t common_rom_fad2_06e9_fn();
extern uint16_t common_rom_fad2_0b60_fn();
extern uint16_t common_rom_fad2_0d2e_fn();
extern uint16_t common_rom_fbd8_0891_fn();
extern uint16_t common_sprintf_fmt();
extern uint16_t common_sys_db_query();
extern uint16_t common_sys_db_update();
extern uint16_t common_ui_clear_field();
extern uint16_t common_ui_draw_field();
extern uint16_t fatal_panic_vector();
extern uint16_t fpu_load_i16();
extern uint16_t fpu_load_u16();
extern uint16_t fpu_push_double();
extern uint16_t fpu_status_to_flags();
extern uint16_t fpu_trunc_to_int();
extern uint16_t gpib_keyword_lookup();
extern uint16_t io_in16_ptr();
extern uint16_t io_in8_ptr();
extern uint16_t io_in8_u16ptr();
extern uint16_t io_out16();
extern uint16_t io_out8();
extern uint16_t ipc_send_msg();
extern uint16_t kernel_start_vrtx();
extern uint16_t memcpy_bytes();
extern uint16_t memcpy_ds();
extern uint16_t memcpy_words();
extern uint16_t memset_bytes();
extern uint16_t pit_init_50hz();
extern uint16_t post_display_led();
extern uint16_t report_instrument_error();
extern uint16_t sprintf_a();
extern uint16_t sprintf_b();
extern uint16_t sprintf_len();
extern uint16_t str_copy();
extern uint16_t str_len();
extern uint16_t str_ncopy();
extern uint16_t trampoline_b1_aae8_0009();
extern uint16_t vrtx_delay_ms();
extern uint16_t vrtx_get_tid();
extern uint16_t vrtx_lock();
extern uint16_t vrtx_qaccept_or_pend();
extern uint16_t vrtx_qsignal();
extern uint16_t vrtx_qwait();
extern uint16_t vrtx_sleep_80ms();
extern uint16_t vrtx_tdelete_self();
extern uint16_t vrtx_unlock();

/* Bank 0 Hand-Written Module Entry Points (called from lifted modules) */
extern uint16_t DMM_draw_table_header();
extern uint16_t DMM_find_next_failure();
extern uint16_t DSS_nonexpdb();
extern uint16_t DSS_sendall();
extern uint16_t chan_id_to_group();
extern uint16_t channel_selector_build_groups();
extern uint16_t dbg_copy_bytes();
extern uint16_t dbg_copy_words();
extern uint16_t dbg_delete_current_action();
extern uint16_t dbg_fill_bytes();
extern uint16_t dbg_fill_words();
extern uint16_t dbg_format_action_header();
extern uint16_t dbg_pad_line_spaces();
extern uint16_t dbg_poll_continue();
extern uint16_t dbg_recall_saved_list();
extern uint16_t delay_menu_set_param();
extern uint16_t diag_clear_screen();
extern uint16_t diag_delay_abortable();
extern uint16_t diag_delay_spin();
extern uint16_t diag_draw_polygons();
extern uint16_t diag_prepare_screen();
extern uint16_t dss_unpack_name();
extern uint16_t duart_diag_init_loopback();
extern uint16_t duart_diag_init_normal();
extern uint16_t duart_diag_wait_rx_ready();
extern uint16_t duart_diag_wait_tx_empty();
extern uint16_t fp_ctrl_pulse_reset();
extern uint16_t fp_diag_led_init();
extern uint16_t fp_diag_led_probe();
extern uint16_t fp_led_walk_sequence();
extern uint16_t gpib_build_alpha_index();
extern uint16_t gpib_format_fps_storage();
extern uint16_t gpib_free_cmd_pair();
extern uint16_t gpib_menu_set_param();
extern uint16_t gpib_query_channel_slot();
extern uint16_t gpib_report_event();
extern uint16_t gpib_send_id_query();
extern uint16_t gpib_uppercase_token();
extern uint16_t hc_append_filter();
extern uint16_t hc_emit_raster_line();
extern uint16_t hc_format_banner_timestamp();
extern uint16_t hc_init_page_buffer();
extern uint16_t hc_init_spool_queue();
extern uint16_t hc_run_filter_chain();
extern uint16_t hpgl_emit_label_string();
extern uint16_t hpgl_reset_plotter_state();
extern uint16_t meas_can_toggle_on_trace();
extern uint16_t meas_find_table_index();
extern uint16_t meas_get_nth_active_id();
extern uint16_t menu_free_dynamic_panel();
extern uint16_t post_init_dma_test_buffers();
extern uint16_t post_test_8279_fifo_drain();
extern uint16_t post_test_centronics_loopback();
extern uint16_t post_test_dsy_ipc_reg();
extern uint16_t rs232_process_rx_word();
extern uint16_t touch_grid_bind_region();
extern uint16_t touch_grid_clear_region();
extern uint16_t ui_strlcpy();
extern uint16_t wca_diag_clock_pulses();
extern uint16_t wca_diag_handshake_transfer();
extern uint16_t wca_diag_load_and_start();
extern uint16_t wca_diag_poll_irq_bit4();
extern uint16_t wca_diag_reset();
extern uint16_t wca_diag_run_transfer();
extern uint16_t wca_diag_set_ctrl_bit();
extern uint16_t wca_diag_wait_idle();

/* Bank 0 Cross-Module Forward Declarations (1,260 refactored functions) */
extern uint16_t dss_handle_operation(void); /* 800D:0000 */
extern uint16_t dss_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 802A:0000 */
extern uint16_t task03_ext_diagnostics(void); /* 8061:0000 */
extern uint16_t dss_dispatch_state_init(void); /* 809B:0000 */
extern uint16_t dss_handle_operation_init(void); /* 8173:0000 */
extern uint16_t dss_build_diag_table(void); /* 8188:0000 */
extern uint16_t dfw_process_entry(uint16_t mode_arg); /* 81A8:0000 */
extern uint16_t dfw_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 81AB:0000 */
extern uint16_t dfw_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 81B4:0000 */
extern uint16_t dfw_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 81BA:0000 */
extern uint16_t dfw_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 81C5:0000 */
extern uint16_t dfw_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 81D0:0000 */
extern uint16_t dfw_process_entry_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 81DB:0000 */
extern uint16_t dfw_set_param_word(uint16_t mode_arg); /* 81DF:0000 */
extern uint16_t dfw_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 81E2:0000 */
extern uint16_t dfw_process_subsystem(uint16_t mode_arg, uint16_t flags_arg); /* 81ED:0000 */
extern uint16_t dfw_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 81F4:0000 */
extern uint16_t dfw_digital_loopback(void); /* 81F9:0000 */
extern uint16_t dfw_set_param_word_init(uint16_t mode_arg); /* 820D:0000 */
extern uint16_t dfw_calc_fpu_value(uint16_t mode_arg); /* 8210:0000 */
extern uint16_t dfw_format_board_label(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8214:0000 */
extern uint16_t dtex_exec_routine(void); /* 8D24:0000 */
extern uint16_t dtex_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg); /* 8D4E:0000 */
extern uint16_t dtex_dstm_exesubsys(uint16_t mode_arg, uint16_t flags_arg); /* 8D67:0000 */
extern uint16_t dtex_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8D79:0000 */
extern uint16_t dtex_dtex_diaghalt_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 90F6:0000 */
extern uint16_t dtex_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9109:0000 */
extern uint16_t dtex_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg); /* 9112:0000 */
extern uint16_t dtex_dtex_execurou_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 911A:0000 */
extern uint16_t dtex_handle_operation_setup(uint16_t mode_arg); /* 9137:0000 */
extern uint16_t dtex_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 913F:0000 */
extern uint16_t dtex_exec_routine_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9157:0000 */
extern uint16_t dtex_dtex_exehuman_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 916D:0000 */
extern uint16_t dtex_send_ipc_msg(void); /* 919A:0000 */
extern uint16_t dtex_process_entry(void); /* 919A:00C1 */
extern uint16_t dtex_enter_yes_continue(void); /* 919A:0101 */
extern uint16_t dtex_process_entry_init(uint16_t mode_arg); /* 91B3:0000 */
extern uint16_t dtex_handle_operation_config(uint16_t mode_arg); /* 91B6:0000 */
extern uint16_t dtex_set_param_word(void); /* 91B6:0094 */
extern uint16_t dtex_set_param_word_init(void); /* 91B6:00A6 */
extern uint16_t dtex_handle_operation_open(void); /* 91B6:00B8 */
extern uint16_t dtex_process_entry_reset(void); /* 91B6:010C */
extern uint16_t dtex_process_entry_setup(void); /* 91B6:014B */
extern uint16_t dtex_handle_operation_close(void); /* 91B6:0189 */
extern uint16_t dtex_handle_operation_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 91B6:01DD */
extern uint16_t dtex_process_entry_config(void); /* 91B6:027B */
extern uint16_t dtex_input_value_out(void); /* 91B6:02A0 */
extern uint16_t dtex_process_entry_open(void); /* 91B6:036E */
extern uint16_t dtex_handle_operation_stop(void); /* 91B6:03BE */
extern uint16_t dtex_dispatch_state(uint16_t mode_arg); /* 91B6:0413 */
extern uint16_t dtex_copy_text_field(uint16_t mode_arg, uint16_t flags_arg); /* 91B6:04E3 */
extern uint16_t dtex_process_entry_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 91B6:0595 */
extern uint16_t dtex_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg); /* 91B6:05DF */
extern uint16_t dtex_process_entry_start(uint16_t mode_arg); /* 91B6:0697 */
extern uint16_t dtex_copy_text_field_init(void); /* 91B6:06C7 */
extern uint16_t dtex_handle_operation_update(uint16_t mode_arg); /* 91B6:0785 */
extern uint16_t dtex_process_entry_stop(uint16_t mode_arg); /* 91B6:080F */
extern uint16_t dtex_exec_routine_config(uint16_t mode_arg); /* 91B6:0842 */
extern uint16_t dtex_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 91B6:09A8 */
extern uint16_t dtex_copy_text_field_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 91B6:0E25 */
extern uint16_t dtex_handle_operation_refresh(uint16_t mode_arg, uint16_t flags_arg); /* 91B6:0E8C */
extern uint16_t dtex_dispatch_state_setup(void); /* 91B6:0EF0 */
extern uint16_t dtex_dispatch_state_config(void); /* 91B6:10C5 */
extern uint16_t dtex_call_sub_action(void); /* 91B6:1282 */
extern uint16_t dtex_dispatch_state_open(uint16_t mode_arg); /* 91B6:129C */
extern uint16_t dtex_dispatch_state_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 935F:0000 */
extern uint16_t dtex_dispatch_state_start(uint16_t mode_arg); /* 9369:0000 */
extern uint16_t dtex_handle_operation_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 9371:0000 */
extern uint16_t dtex_dispatch_state_stop(uint16_t mode_arg); /* 9378:0000 */
extern uint16_t dtex_dispatch_state_update(uint16_t mode_arg); /* 9386:0000 */
extern uint16_t dtex_dtex_procinteract_expected(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 938D:0000 */
extern uint16_t dtex_exec_routine_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 93BC:0000 */
extern uint16_t dtex_dispatch_state_refresh(void); /* 93D8:0000 */
extern uint16_t dtex_dispatch_state_apply(uint16_t mode_arg, uint16_t flags_arg); /* 93DE:0000 */
extern uint16_t dtex_process_entry_update(void); /* 93DE:00CC */
extern uint16_t dtex_handle_operation_commit(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 93DE:00FC */
extern uint16_t dtex_dispatch_state_commit(uint16_t mode_arg); /* 93FB:0000 */
extern uint16_t dtex_dispatch_state_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9420:0000 */
extern uint16_t dtex_handle_operation_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9420:01BF */
extern uint16_t dtex_process_entry_refresh(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9420:0214 */
extern uint16_t dtex_dispatch_state_flush(uint16_t mode_arg); /* 9420:0250 */
extern uint16_t dtex_sched_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* 9452:0000 */
extern uint16_t dtex_sched_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* 9452:0080 */
extern uint16_t dtex_sched_process_entry(uint16_t mode_arg, uint16_t flags_arg); /* 9452:00E8 */
extern uint16_t dtex_sched_process_entry_init(uint16_t mode_arg); /* 9452:0118 */
extern uint16_t dtex_sched_call_sub_action(void); /* 9452:014B */
extern uint16_t dtex_sched_process_entry_reset(void); /* 9452:0165 */
extern uint16_t dtex_sched_call_sub_action_init(uint16_t mode_arg); /* 9452:01B0 */
extern uint16_t dtex_sched_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg); /* 9452:01D1 */
extern uint16_t dtex_sched_process_entry_config(uint16_t mode_arg, uint16_t flags_arg); /* 9452:0216 */
extern uint16_t dtex_sched_process_entry_open(uint16_t mode_arg); /* 9452:025B */
extern uint16_t dtex_sched_process_entry_close(uint16_t mode_arg); /* 9452:0293 */
extern uint16_t dtex_sched_process_entry_start(uint16_t mode_arg); /* 9452:02CB */
extern uint16_t dtex_sched_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9452:0303 */
extern uint16_t dtex_sched_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9452:0351 */
extern uint16_t dtex_sched_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9452:03B6 */
extern uint16_t dtex_sched_process_entry_update(void); /* 9452:0427 */
extern uint16_t dtex_sched_handle_operation_config(uint16_t mode_arg); /* 9452:045E */
extern uint16_t dtex_sched_handle_operation_open(uint16_t mode_arg); /* 9452:04C8 */
extern uint16_t dtex_sched_process_entry_refresh(void); /* 9452:051B */
extern uint16_t dtex_sched_handle_operation_close(void); /* 9452:0554 */
extern uint16_t dtex_sched_handle_operation_start(void); /* 9452:05B7 */
extern uint16_t dtex_sched_process_entry_apply(void); /* 9452:060D */
extern uint16_t dtex_sched_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* 9452:0634 */
extern uint16_t dtex_sched_handle_operation_stop(uint16_t mode_arg); /* 9452:0708 */
extern uint16_t dtex_sched_copy_text_field(uint16_t mode_arg, uint16_t flags_arg); /* 9452:078F */
extern uint16_t dtex_sched_call_sub_action_reset(uint16_t mode_arg); /* 9452:07B5 */
extern uint16_t dtex_sched_exec_routine_init(void); /* 9452:07C9 */
extern uint16_t dtex_sched_handle_operation_update(void); /* 9452:090D */
extern uint16_t dtex_sched_process_entry_commit(void); /* 94EE:0000 */
extern uint16_t dtex_sched_exec_routine_reset(uint16_t mode_arg); /* 94F2:0000 */
extern uint16_t dtex_sched_process_entry_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9518:0000 */
extern uint16_t dtex_sched_process_entry_flush(uint16_t mode_arg, uint16_t flags_arg); /* 9518:0034 */
extern uint16_t dtex_sched_dispatch_state(uint16_t mode_arg); /* 9518:005C */
extern uint16_t dtex_sched_exec_routine_setup(void); /* 9544:0000 */
extern uint16_t dtex_sched_dispatch_state_init(void); /* 9544:010E */
extern uint16_t dtex_sched_set_param_word(uint16_t mode_arg); /* 956E:0000 */
extern uint16_t dtex_sched_set_param_word_init(uint16_t mode_arg); /* 9570:0000 */
extern uint16_t dtex_sched_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg); /* 9572:0000 */
extern uint16_t dtex_sched_dispatch_state_setup(uint16_t mode_arg); /* 959E:0000 */
extern uint16_t dtex_sched_off(uint16_t mode_arg); /* 95BD:0000 */
extern uint16_t dmm_dispatch_state(uint16_t mode_arg); /* 962B:0000 */
extern uint16_t dmm_dispatch_state_init(uint16_t mode_arg); /* 962B:002F */
extern uint16_t dmm_process_entry(void); /* 9642:0000 */
extern uint16_t dmm_running(uint16_t mode_arg, uint16_t flags_arg); /* 9646:0000 */
extern uint16_t dmm_infty(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9658:0000 */
extern uint16_t dmm_handle_operation(void); /* 967E:0000 */
extern uint16_t dmm_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9688:0000 */
extern uint16_t dmm_dispatch_state_setup(void); /* 96A8:0000 */
extern uint16_t dmm_dispatch_state_config(uint16_t mode_arg); /* 96B4:0000 */
extern uint16_t dmm_draw_diag_view(uint16_t mode_arg); /* 96CA:0000 */
extern uint16_t dmm_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* 9737:0000 */
extern uint16_t dmm_copy_text_field(uint16_t mode_arg, uint16_t flags_arg); /* 9737:00CC */
extern uint16_t dmm_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* 9737:019A */
extern uint16_t dmm_date_etime(void); /* 9737:0208 */
extern uint16_t dmm_handle_operation_reset(void); /* 9737:04DF */
extern uint16_t dmm_process_entry_init(void); /* 9737:0563 */
extern uint16_t dmm_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg); /* 9737:05AB */
extern uint16_t dmm_handle_operation_setup(uint16_t mode_arg); /* 9737:06AC */
extern uint16_t dmm_process_entry_reset(void); /* 97BC:0000 */
extern uint16_t dmm_test(void); /* 97C0:0000 */
extern uint16_t dmm_low_level(void); /* 97C4:0000 */
extern uint16_t dmm_process_entry_setup(void); /* 97C8:0000 */
extern uint16_t dmm_fru(void); /* 97CC:0000 */
extern uint16_t dmm_handle_operation_config(void); /* 97D0:0000 */
extern uint16_t dmm_handle_operation_open(void); /* 97DD:0000 */
extern uint16_t dmm_exec_routine_reset(uint16_t mode_arg); /* 97E3:0000 */
extern uint16_t dmm_process_entry_config(uint16_t mode_arg); /* 981F:0000 */
extern uint16_t dmm_diagnostic(void); /* 9825:0000 */
extern uint16_t dmm_copy_text_field_init(uint16_t mode_arg); /* 9829:0000 */
extern uint16_t dmm_pass(uint16_t mode_arg); /* 9847:0000 */
extern uint16_t dmm_handle_operation_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 9872:0000 */
extern uint16_t dmm_handle_operation_start(void); /* 9878:0000 */
extern uint16_t dmm_copy_text_field_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 987E:0000 */
extern uint16_t dmm_handle_operation_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 988D:0000 */
extern uint16_t dmm_exec_routine_setup(uint16_t mode_arg); /* 9896:0000 */
extern uint16_t dmm_handle_operation_update(void); /* 98A5:0000 */
extern uint16_t dmm_exec_routine_config(void); /* 98AC:0000 */
extern uint16_t dmm_exec_routine_open(void); /* 98CD:0000 */
extern uint16_t dmm_exec_routine_close(void); /* 98ED:0000 */
extern uint16_t dmm_log_exec_routine(void); /* 9920:0000 */
extern uint16_t dmm_log_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 993D:0000 */
extern uint16_t dmm_log_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 994D:0000 */
extern uint16_t dmm_log_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9973:0000 */
extern uint16_t dmm_log_send_ipc_msg(void); /* 9983:0000 */
extern uint16_t dmm_log_off(void); /* 99AB:0000 */
extern uint16_t dmm_log_process_entry(void); /* 9A05:0000 */
extern uint16_t dmm_log_set_param_word(uint16_t mode_arg); /* 9A05:002E */
extern uint16_t dmm_log_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9A05:0046 */
extern uint16_t dmm_log_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg); /* 9A11:0000 */
extern uint16_t dmm_log_dispatch_state_setup(uint16_t mode_arg); /* 9A1D:0000 */
extern uint16_t dmm_log_exec_routine_reset(void); /* 9A2A:0000 */
extern uint16_t dmm_log_failures_found_subsystems(void); /* 9A5A:00FF */
extern uint16_t dmm_log_dispatch_state_config(uint16_t mode_arg); /* 9ACA:0000 */
extern uint16_t dmm_log_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 9AE5:0000 */
extern uint16_t dmm_log_dispatch_state_close(void); /* 9AFC:0000 */
extern uint16_t dmm_log_calc_fpu_value(uint16_t mode_arg); /* 9B1A:0020 */
extern uint16_t diag_scr_copy_text_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 82B5:0104 */
extern uint16_t diag_scr_copy_text_field_init(uint16_t mode_arg, uint16_t flags_arg); /* 82B5:0141 */
extern uint16_t diag_scr_process_entry(uint16_t mode_arg, uint16_t flags_arg); /* 82B5:01B2 */
extern uint16_t diag_scr_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 82B5:01DA */
extern uint16_t diag_scr_process_entry_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 82B5:02AD */
extern uint16_t diag_scr_process_entry_reset(void); /* 82E5:0000 */
extern uint16_t diag_scr_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 82E9:0000 */
extern uint16_t diag_scr_set_param_word(uint16_t mode_arg, uint16_t flags_arg); /* 82E9:0120 */
extern uint16_t diag_scr_set_param_word_init(uint16_t mode_arg, uint16_t flags_arg); /* 82E9:0143 */
extern uint16_t diag_scr_set_param_word_reset(uint16_t mode_arg, uint16_t flags_arg); /* 82E9:0166 */
extern uint16_t diag_scr_set_param_word_setup(uint16_t mode_arg, uint16_t flags_arg); /* 82E9:0189 */
extern uint16_t diag_scr_set_param_word_config(uint16_t mode_arg, uint16_t flags_arg); /* 8302:001C */
extern uint16_t diag_scr_set_param_word_open(uint16_t mode_arg, uint16_t flags_arg); /* 8302:003F */
extern uint16_t diag_scr_set_param_word_close(uint16_t mode_arg, uint16_t flags_arg); /* 8302:0062 */
extern uint16_t diag_scr_set_param_word_start(uint16_t mode_arg, uint16_t flags_arg); /* 8302:0085 */
extern uint16_t diag_scr_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 830D:0000 */
extern uint16_t diag_tmr_handle_operation(void); /* 8326:0000 */
extern uint16_t diag_tmr_get_state_flag(void); /* 8331:000A */
extern uint16_t post_mem_get_state_flag(void); /* 8332:0006 */
extern uint16_t post_mem_process_entry(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0020 */
extern uint16_t post_mem_process_entry_init(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0063 */
extern uint16_t post_mem_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg); /* 8332:00A6 */
extern uint16_t post_mem_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg); /* 8332:00E9 */
extern uint16_t post_mem_process_entry_config(uint16_t mode_arg, uint16_t flags_arg); /* 8332:012A */
extern uint16_t post_mem_process_entry_open(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0170 */
extern uint16_t post_mem_process_entry_close(uint16_t mode_arg, uint16_t flags_arg); /* 8332:01B3 */
extern uint16_t post_mem_process_entry_start(uint16_t mode_arg, uint16_t flags_arg); /* 8332:01F6 */
extern uint16_t post_mem_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0239 */
extern uint16_t post_mem_process_entry_update(uint16_t mode_arg, uint16_t flags_arg); /* 8332:027A */
extern uint16_t post_mem_process_entry_refresh(uint16_t mode_arg, uint16_t flags_arg); /* 8332:02C0 */
extern uint16_t post_mem_process_entry_apply(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0307 */
extern uint16_t post_mem_process_entry_commit(uint16_t mode_arg, uint16_t flags_arg); /* 8332:034E */
extern uint16_t post_mem_process_entry_sync(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0395 */
extern uint16_t post_mem_process_entry_flush(uint16_t mode_arg, uint16_t flags_arg); /* 8332:03DA */
extern uint16_t post_mem_process_entry_clear(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0420 */
extern uint16_t post_mem_process_entry_drain(uint16_t mode_arg, uint16_t flags_arg); /* 8332:0467 */
extern uint16_t post_mem_process_entry_read(uint16_t mode_arg, uint16_t flags_arg); /* 8332:04AE */
extern uint16_t post_mem_process_entry_write(uint16_t mode_arg, uint16_t flags_arg); /* 8332:04F5 */
extern uint16_t post_mem_process_entry_load(uint16_t mode_arg, uint16_t flags_arg); /* 8332:053A */
extern uint16_t post_mem_handle_operation(uint16_t mode_arg); /* 838A:0000 */
extern uint16_t post_mem_call_sub_action(uint16_t mode_arg, uint16_t flags_arg); /* 838A:0086 */
extern uint16_t post_mem_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* 838A:00A7 */
extern uint16_t post_mem_handle_operation_reset(uint16_t mode_arg); /* 838A:0133 */
extern uint16_t post_mem_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 838A:01D5 */
extern uint16_t post_mem_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 838A:0294 */
extern uint16_t post_mem_process_entry_store(uint16_t mode_arg, uint16_t flags_arg); /* 838A:0319 */
extern uint16_t post_mem_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg); /* 838A:0356 */
extern uint16_t post_mem_call_sub_action_init(uint16_t mode_arg, uint16_t flags_arg); /* 838A:03F3 */
extern uint16_t post_mem_call_sub_action_reset(uint16_t mode_arg, uint16_t flags_arg); /* 838A:040D */
extern uint16_t bank0_enter_ext_diag(void); /* 838A:0428 */
extern uint16_t post_mem_exec_routine(uint16_t mode_arg); /* 838A:0550 */
extern uint16_t post_mem_handle_operation_close(uint16_t mode_arg); /* 83E1:00B0 */
extern uint16_t post_mem_handle_operation_start(uint16_t mode_arg); /* 83E1:0176 */
extern uint16_t post_ag_set_param_word(uint16_t mode_arg, uint16_t flags_arg); /* 8405:0000 */
extern uint16_t post_ag_poll_hw_timing(uint16_t mode_arg); /* 8405:0021 */
extern uint16_t post_ag_set_param_word_init(uint16_t mode_arg, uint16_t flags_arg); /* 8405:0103 */
extern uint16_t post_ag_poll_hw_timing_init(uint16_t mode_arg); /* 8405:0124 */
extern uint16_t post_ag_set_param_word_reset(uint16_t mode_arg, uint16_t flags_arg); /* 8405:0201 */
extern uint16_t post_ag_poll_hw_timing_reset(uint16_t mode_arg); /* 8405:0222 */
extern uint16_t post_ag_set_param_word_setup(uint16_t mode_arg, uint16_t flags_arg); /* 8405:032F */
extern uint16_t post_ag_exec_routine(uint16_t mode_arg); /* 8405:0350 */
extern uint16_t post_nvram_nobank(uint16_t mode_arg); /* 8405:0473 */
extern uint16_t post_nvram_banked(uint16_t mode_arg); /* 8405:0584 */
extern uint16_t post_ram_expansion(uint16_t mode_arg); /* 8405:06B8 */
extern uint16_t post_ag_exec_routine_init(uint16_t mode_arg); /* 8405:07F0 */
extern uint16_t post_ag_exec_routine_reset(uint16_t mode_arg); /* 8405:0904 */
extern uint16_t post_ag_exec_routine_setup(uint16_t mode_arg); /* 8405:0A19 */
extern uint16_t post_ag_exec_routine_config(uint16_t mode_arg); /* 8405:0B2E */
extern uint16_t post_ag_halt_diag(uint16_t mode_arg); /* 8405:0C50 */
extern uint16_t post_ag_calc_fpu_value(uint16_t mode_arg); /* 84DC:0000 */
extern uint16_t post_timer_irq_final(uint16_t mode_arg, uint16_t flags_arg); /* 84F4:0132 */
extern uint16_t post_dsy_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* 84F4:029C */
extern uint16_t post_dsy_set_param_word(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 8535:0000 */
extern uint16_t post_dsy_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8538:0000 */
extern uint16_t post_dsy_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8542:0000 */
extern uint16_t post_dsy_set_param_word_init(uint16_t mode_arg, uint16_t flags_arg); /* 854E:0000 */
extern uint16_t post_dsy_set_param_word_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8550:0000 */
extern uint16_t post_dsy_set_param_word_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8553:0000 */
extern uint16_t post_dsy_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8555:0000 */
extern uint16_t bank0_nvram_init(void); /* 8558:0099 */
extern uint16_t post_kbd_poll_hw_timing(uint16_t mode_arg); /* 8558:00FD */
extern uint16_t post_kbd_poll_hw_timing_init(uint16_t mode_arg); /* 8558:0339 */
extern uint16_t post_8279_front_panel(uint16_t mode_arg); /* 8558:0539 */
extern uint16_t bank0_check_diag_request(uint16_t mode_arg); /* 85BB:0000 */
extern uint16_t post_kbd_send_ipc_msg(uint16_t mode_arg); /* 85BB:00A2 */
extern uint16_t post_kbd_poll_hw_timing_reset(uint16_t mode_arg); /* 85BB:0620 */
extern uint16_t post_kbd_poll_hw_timing_setup(uint16_t mode_arg); /* 85BB:071D */
extern uint16_t post_kbd_poll_hw_timing_config(uint16_t mode_arg); /* 85BB:07F9 */
extern uint16_t post_kbd_poll_hw_timing_open(uint16_t mode_arg); /* 85BB:0901 */
extern uint16_t post_kbd_send_ipc_msg_init(uint16_t mode_arg); /* 85BB:09E2 */
extern uint16_t post_fp_handle_operation(uint16_t mode_arg); /* 8674:0099 */
extern uint16_t post_fp_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg); /* 8674:00FA */
extern uint16_t post_fp_call_sub_action(uint16_t mode_arg, uint16_t flags_arg); /* 8674:0247 */
extern uint16_t post_fp_call_sub_action_init(uint16_t mode_arg, uint16_t flags_arg); /* 8674:0262 */
extern uint16_t post_fp_calc_fpu_value(uint16_t mode_arg); /* 8674:027D */
extern uint16_t post_fp_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 8674:02B7 */
extern uint16_t post_fp_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8674:03C8 */
extern uint16_t post_fp_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 8674:04F7 */
extern uint16_t post_fp_process_entry_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 8674:0543 */
extern uint16_t post_fp_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* 8674:057A */
extern uint16_t post_fp_send_ipc_msg(uint16_t mode_arg); /* 8674:063A */
extern uint16_t post_fp_calc_fpu_value_config(uint16_t mode_arg); /* 8778:0000 */
extern uint16_t post_fp_calc_fpu_value_open(uint16_t mode_arg); /* 8778:006D */
extern uint16_t post_fp_handle_operation_init(uint16_t mode_arg); /* 8778:00A9 */
extern uint16_t post_fp_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 8778:0171 */
extern uint16_t post_fp_exec_routine(uint16_t mode_arg); /* 8778:022E */
extern uint16_t post_rs232_duart(uint16_t mode_arg); /* 87DF:00B9 */
extern uint16_t post_fp_poll_hw_timing_init(uint16_t mode_arg); /* 87FA:0000 */
extern uint16_t post_fp_exec_routine_init(uint16_t mode_arg); /* 87FA:009D */
extern uint16_t post_fp_send_ipc_msg_init(uint16_t mode_arg); /* 8800:016B */
extern uint16_t post_fp_handle_operation_reset(uint16_t mode_arg); /* 8800:0320 */
extern uint16_t post_fp_handle_operation_setup(uint16_t mode_arg); /* 8800:03D0 */
extern uint16_t post_centronics(uint16_t mode_arg); /* 8843:0000 */
extern uint16_t post_fp_exec_routine_reset(uint16_t mode_arg); /* 8843:00F6 */
extern uint16_t post_fp_exec_routine_setup(uint16_t mode_arg); /* 8843:01C0 */
extern uint16_t post_fp_exec_routine_config(uint16_t mode_arg); /* 8843:031F */
extern uint16_t post_par_poll_hw_timing(uint16_t mode_arg); /* 8887:0000 */
extern uint16_t post_tbc_acq_int(uint16_t mode_arg); /* 8887:00DD */
extern uint16_t post_par_exec_routine(uint16_t mode_arg); /* 8887:0290 */
extern uint16_t post_duart_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg); /* 88C9:02F1 */
extern uint16_t post_duart_call_sub_action(uint16_t mode_arg, uint16_t flags_arg); /* 88C9:03C7 */
extern uint16_t post_wca_control(uint16_t mode_arg); /* 88C9:03E2 */
extern uint16_t post_duart_test_duart_path(uint16_t mode_arg); /* 88C9:0512 */
extern uint16_t post_duart_poll_hw_timing_init(uint16_t mode_arg); /* 88C9:06F8 */
extern uint16_t post_duart_call_sub_action_init(uint16_t mode_arg, uint16_t flags_arg); /* 88C9:0800 */
extern uint16_t post_wca_process_entry(void); /* 894C:0038 */
extern uint16_t post_wca_process_entry_init(void); /* 894C:0071 */
extern uint16_t post_wca_process_entry_reset(uint16_t mode_arg); /* 894C:009A */
extern uint16_t post_wca_exec_routine(uint16_t mode_arg); /* 8963:0000 */
extern uint16_t post_wca_compressor(uint16_t mode_arg); /* 8963:00CE */
extern uint16_t post_wca_adder(uint16_t mode_arg); /* 8963:01CA */
extern uint16_t post_wca_memory(uint16_t mode_arg); /* 8963:02FF */
extern uint16_t post_wca_test_wca_path(uint16_t mode_arg); /* 8963:0420 */
extern uint16_t post_wca_test_wca_path_init(uint16_t mode_arg); /* 8963:059B */
extern uint16_t post_wca_test_wca_path_reset(uint16_t mode_arg); /* 8963:0860 */
extern uint16_t post_wca_test_wca_path_setup(uint16_t mode_arg); /* 8963:0A30 */
extern uint16_t post_wca_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 8A1F:0000 */
extern uint16_t post_wca_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 8A1F:0174 */
extern uint16_t post_wca_set_param_word(void); /* 8A1F:0203 */
extern uint16_t post_wca_test_wca_path_config(void); /* 8A1F:021C */
extern uint16_t post_wca_test_wca_path_open(void); /* 8A1F:0270 */
extern uint16_t post_wca_test_wca_path_close(void); /* 8A1F:02C4 */
extern uint16_t post_wca_test_wca_path_start(void); /* 8A1F:0311 */
extern uint16_t post_wca_test_wca_path_stop(void); /* 8A1F:0364 */
extern uint16_t post_wca_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 8A1F:03B8 */
extern uint16_t post_wca_test_wca_path_update(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 8A1F:0441 */
extern uint16_t post_wca_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg); /* 8A1F:05BF */
extern uint16_t post_wca_get_state_flag(void); /* 8AA1:0000 */
extern uint16_t post_wca_test_wca_path_refresh(uint16_t mode_arg); /* 8AA1:000C */
extern uint16_t post_wca_test_wca_path_apply(uint16_t mode_arg, uint16_t flags_arg); /* 8AA1:0145 */
extern uint16_t post_wca_test_wca_path_commit(uint16_t mode_arg, uint16_t flags_arg); /* 8AA1:019E */
extern uint16_t post_wca_handle_operation_init(uint16_t mode_arg); /* 8AA1:0230 */
extern uint16_t post_wca_test_wca_path_sync(uint16_t mode_arg); /* 8AA1:02AC */
extern uint16_t post_wca_test_wca_path_flush(uint16_t mode_arg); /* 8AA1:047D */
extern uint16_t post_wca_test_wca_path_clear(uint16_t mode_arg); /* 8AA1:0652 */
extern uint16_t post_wca_test_wca_path_drain(uint16_t mode_arg); /* 8AA1:07D1 */
extern uint16_t post_wca_test_wca_path_read(uint16_t mode_arg); /* 8AA1:08DF */
extern uint16_t post_wca_test_wca_path_write(uint16_t mode_arg); /* 8AA1:09ED */
extern uint16_t post_wca_test_wca_path_load(uint16_t mode_arg); /* 8AA1:0AFB */
extern uint16_t post_wca_test_wca_path_store(uint16_t mode_arg); /* 8AA1:0C09 */
extern uint16_t post_wca_test_wca_path_fetch(uint16_t mode_arg); /* 8AA1:0D17 */
extern uint16_t post_wca_test_wca_path_emit(uint16_t mode_arg); /* 8AA1:0E25 */
extern uint16_t post_wca_test_wca_path_send(uint16_t mode_arg); /* 8AA1:0F60 */
extern uint16_t post_wca_test_wca_path_recv(uint16_t mode_arg); /* 8AA1:10BC */
extern uint16_t post_wca_test_wca_path_parse(uint16_t mode_arg); /* 8AA1:11FD */
extern uint16_t post_wca_test_wca_path_scan(uint16_t mode_arg); /* 8AA1:134D */
extern uint16_t post_wca_test_wca_path_decode(uint16_t mode_arg); /* 8AA1:15C0 */
extern uint16_t post_wca_test_wca_path_encode(uint16_t mode_arg); /* 8AA1:1735 */
extern uint16_t post_wca_test_wca_path_pack(uint16_t mode_arg); /* 8AA1:18E1 */
extern uint16_t post_wca_test_wca_path_unpack(uint16_t mode_arg); /* 8AA1:19FC */
extern uint16_t post_wca_dma_test_wca_path(uint16_t mode_arg, uint16_t flags_arg); /* 8C55:00D0 */
extern uint16_t post_wca_dma_exec_routine(uint16_t mode_arg); /* 8C55:0456 */
extern uint16_t post_wca_dma_test_wca_path_init(uint16_t mode_arg, uint16_t flags_arg); /* 8C55:0680 */
extern uint16_t post_wca_dma_process_entry(void); /* 8CF6:00B2 */
extern uint16_t post_wca_dma_process_entry_init(void); /* 8CF6:00F8 */
extern uint16_t post_wca_dma_process_entry_reset(void); /* 8CF6:0253 */
extern uint16_t post_wca_dma_io_wca_reg(uint16_t mode_arg, uint16_t flags_arg); /* 8D1E:000E */
extern uint16_t dbg_io_get_state_flag(void); /* 8D86:00B0 */
extern uint16_t dbg_ed_process_entry(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:0000 */
extern uint16_t dbg_ed_process_entry_init(void); /* 8DEF:0046 */
extern uint16_t dbg_ed_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:01DC */
extern uint16_t dbg_ed_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:02A7 */
extern uint16_t dbg_dtex_editor_dispatch(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:0347 */
extern uint16_t dbg_ed_dtex_debuged_expected(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:0407 */
extern uint16_t dbg_ed_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:04C7 */
extern uint16_t dbg_ed_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:056A */
extern uint16_t dbg_ed_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:0607 */
extern uint16_t dbg_ed_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:06D3 */
extern uint16_t dbg_ed_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:07A0 */
extern uint16_t dbg_ed_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:0854 */
extern uint16_t dbg_ed_exec_routine_setup(void); /* 8DEF:0902 */
extern uint16_t dbg_ed_exec_routine_config(void); /* 8DEF:0A12 */
extern uint16_t dbg_ed_verify_failed_enter(void); /* 8DEF:0B64 */
extern uint16_t dbg_ed_dispatch_state(uint16_t mode_arg); /* 8DEF:0CDE */
extern uint16_t dbg_ed_handle_operation_open(void); /* 8DEF:0F5E */
extern uint16_t dbg_ed_handle_operation_close(uint16_t mode_arg); /* 8DEF:0FDA */
extern uint16_t dbg_ed_write(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 8DEF:1051 */
extern uint16_t dbg_ed_handle_operation_start(void); /* 8DEF:1513 */
extern uint16_t dbg_ed_process_entry_reset(void); /* 8DEF:156C */
extern uint16_t dbg_ed_process_entry_setup(void); /* 8DEF:15BB */
extern uint16_t dbg_ed_handle_operation_stop(void); /* 8DEF:1602 */
extern uint16_t dbg_ed_exec_routine_open(void); /* 8DEF:165D */
extern uint16_t dbg_ed_exec_routine_close(void); /* 8DEF:17B3 */
extern uint16_t dbg_ed_handle_operation_update(void); /* 8DEF:1909 */
extern uint16_t dbg_ed_dispatch_state_init(void); /* 8DEF:1964 */
extern uint16_t dbg_ed_handle_operation_refresh(void); /* 8DEF:19B8 */
extern uint16_t dbg_ed_handle_operation_apply(void); /* 8DEF:1A49 */
extern uint16_t dbg_ed_handle_operation_commit(void); /* 8DEF:1AA4 */
extern uint16_t dbg_ed_handle_operation_sync(void); /* 8DEF:1B61 */
extern uint16_t dbg_ed_handle_operation_flush(void); /* 8DEF:1D04 */
extern uint16_t dbg_ed_process_entry_config(void); /* 8DEF:1D95 */
extern uint16_t dbg_ed_process_entry_open(void); /* 8DEF:1DBD */
extern uint16_t dbg_ed_exec_routine_start(void); /* 8DEF:1DE5 */
extern uint16_t dbg_ed_exec_routine_stop(void); /* 8DEF:1EDC */
extern uint16_t dbg_ed_exec_routine_update(uint16_t mode_arg); /* 8DEF:2108 */
extern uint16_t dbg_ed_process_entry_close(void); /* 8DEF:21F8 */
extern uint16_t dbg_ed_dispatch_state_reset(void); /* 8DEF:222E */
extern uint16_t dbg_ed_set_param_word(void); /* 8DEF:2367 */
extern uint16_t dbg_ed_set_param_word_init(void); /* 8DEF:2386 */
extern uint16_t dbg_ed_set_param_word_reset(void); /* 8DEF:23A5 */
extern uint16_t dbg_ed_set_param_word_setup(void); /* 8DEF:23C4 */
extern uint16_t dbg_ed_process_entry_start(void); /* 8DEF:23E3 */
extern uint16_t dbg_ed_process_entry_stop(void); /* 8DEF:240E */
extern uint16_t dbg_ed_handle_operation_clear(void); /* 8DEF:2439 */
extern uint16_t dbg_ed_process_entry_update(void); /* 8DEF:24A7 */
extern uint16_t dbg_ed_process_entry_refresh(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:24D7 */
extern uint16_t dbg_ed_process_entry_apply(void); /* 8DEF:24FD */
extern uint16_t dbg_ed_handle_operation_drain(void); /* 8DEF:2539 */
extern uint16_t dbg_ed_process_entry_commit(void); /* 8DEF:259E */
extern uint16_t dbg_ed_process_entry_sync(void); /* 8DEF:25D6 */
extern uint16_t dbg_ed_process_entry_flush(void); /* 8DEF:2618 */
extern uint16_t dbg_ed_process_entry_clear(void); /* 8DEF:2642 */
extern uint16_t dbg_ed_process_entry_drain(void); /* 8DEF:2679 */
extern uint16_t dbg_ed_call_sub_action(void); /* 8DEF:26B5 */
extern uint16_t dbg_ed_call_sub_action_init(void); /* 8DEF:26C9 */
extern uint16_t dbg_ed_handle_operation_read(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:26DE */
extern uint16_t dbg_ed_dispatch_state_setup(uint16_t mode_arg); /* 8DEF:273A */
extern uint16_t dbg_ed_process_entry_read(uint16_t mode_arg, uint16_t flags_arg); /* 8DEF:297F */
extern uint16_t dbg_ed_exec_routine_refresh(void); /* 8DEF:29BB */
extern uint16_t acq_menu_format_hw_mode(void); /* 8DEF:2C73 */
extern uint16_t dbg_ed_process_entry_write(void); /* 8DEF:2D60 */
extern uint16_t dbg_exec_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 90F1:0000 */
extern uint16_t rs232_cfg_call_sub_action(void); /* 9B20:0000 */
extern uint16_t rs232_cfg_call_sub_action_init(void); /* 9B20:0024 */
extern uint16_t task14_rs232_parser(void); /* 9B20:0044 */
extern uint16_t gpib_tok_call_sub_action(void); /* 9B8B:0000 */
extern uint16_t gpib_tok_call_sub_action_init(void); /* 9B8B:0024 */
extern uint16_t task12_gpib_parser(void); /* 9B8B:0044 */
extern uint16_t gpib_tok_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* 9BC4:0000 */
extern uint16_t gpib_tok_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9BC4:0459 */
extern uint16_t gpib_tok_exec_routine_reset(void); /* 9BC4:0A89 */
extern uint16_t gpib_parse_dispatch_state(uint16_t mode_arg, uint16_t flags_arg); /* 9C7C:0000 */
extern uint16_t gpib_parse_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* 9C7C:048F */
extern uint16_t gpib_parse_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9CD2:0000 */
extern uint16_t gpib_parse_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* 9CD2:0577 */
extern uint16_t gpib_parse_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9D40:0000 */
extern uint16_t gpib_parse_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9D40:0221 */
extern uint16_t gpib_parse_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* 9D40:028C */
extern uint16_t gpib_parse_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 9D84:0000 */
extern uint16_t gpib_parse_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* 9DBE:0000 */
extern uint16_t gpib_evt_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* 9E1C:01B0 */
extern uint16_t gpib_evt_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* 9E1C:02B2 */
extern uint16_t gpib_evt_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* A619:0000 */
extern uint16_t gpib_evt_dispatch_state(uint16_t mode_arg, uint16_t flags_arg); /* A619:0055 */
extern uint16_t gpib_evt_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* A619:02E2 */
extern uint16_t gpib_evt_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* A619:034E */
extern uint16_t gpib_cmd_dispatch_ipc_event(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A655:0000 */
extern uint16_t gpib_cmd_copy_text_field(uint16_t mode_arg, uint16_t flags_arg); /* A78E:0000 */
extern uint16_t gpib_cmd_self_test_bypassed(uint16_t mode_arg); /* A7AF:0000 */
extern uint16_t rs232_rx_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* A7C1:0000 */
extern uint16_t rs232_rx_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A7C1:03C3 */
extern uint16_t rs232_rx_process_entry(void); /* A7C1:0794 */
extern uint16_t rs232_rx_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* A7C1:07CD */
extern uint16_t rs232_rx_handle_operation_init(uint16_t mode_arg); /* A7C1:0830 */
extern uint16_t gpib_qry_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:006F */
extern uint16_t gpib_qry_sto(uint16_t mode_arg, uint16_t flags_arg); /* A86B:00B3 */
extern uint16_t gpib_qry_format_label_text(uint16_t mode_arg, uint16_t flags_arg); /* A86B:00ED */
extern uint16_t gpib_qry_msb(uint16_t mode_arg, uint16_t flags_arg); /* A86B:0226 */
extern uint16_t gpib_qry_process_entry_init(uint16_t mode_arg, uint16_t flags_arg); /* A86B:0269 */
extern uint16_t gpib_qry_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:02A9 */
extern uint16_t gpib_qry_copy_text_field(uint16_t mode_arg, uint16_t flags_arg); /* A86B:0330 */
extern uint16_t gpib_qry_dispatch_state(uint16_t mode_arg); /* A86B:0663 */
extern uint16_t gpib_qry_dispatch_state_init(uint16_t mode_arg); /* A86B:0709 */
extern uint16_t gpib_qry_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* A86B:07AF */
extern uint16_t gpib_qry_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* A86B:084F */
extern uint16_t gpib_qry_copy_text_field_init(uint16_t mode_arg, uint16_t flags_arg); /* A86B:08BE */
extern uint16_t gpib_qry_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg); /* A86B:0917 */
extern uint16_t gpib_qry_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg); /* A86B:09A1 */
extern uint16_t gpib_qry_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:0A1A */
extern uint16_t gpib_qry_dispatch_state_reset(uint16_t mode_arg); /* A86B:0A98 */
extern uint16_t gpib_qry_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg); /* A86B:0B3D */
extern uint16_t gpib_qry_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg); /* A86B:0BDB */
extern uint16_t gpib_qry_handle_operation_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:0C15 */
extern uint16_t gpib_qry_process_entry_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:0D20 */
extern uint16_t gpib_qry_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:0D64 */
extern uint16_t gpib_qry_handle_operation_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:0E28 */
extern uint16_t gpib_qry_handle_operation_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:0E97 */
extern uint16_t gpib_qry_handle_operation_update(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:0F04 */
extern uint16_t gpib_qry_handle_operation_refresh(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:0F71 */
extern uint16_t gpib_qry_handle_operation_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:0FDD */
extern uint16_t gpib_qry_format_label_text_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:1082 */
extern uint16_t gpib_qry_handle_operation_commit(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:115A */
extern uint16_t gpib_qry_dispatch_state_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1210 */
extern uint16_t gpib_qry_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:13A0 */
extern uint16_t gpib_qry_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:1452 */
extern uint16_t gpib_qry_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* A86B:1520 */
extern uint16_t gpib_qry_handle_operation_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:18A9 */
extern uint16_t gpib_qry_process_entry_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1960 */
extern uint16_t gpib_qry_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* A86B:19A4 */
extern uint16_t gpib_qry_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg); /* A86B:1A99 */
extern uint16_t gpib_qry_dispatch_state_close(uint16_t mode_arg, uint16_t flags_arg); /* A86B:1BB0 */
extern uint16_t gpib_qry_handle_operation_flush(uint16_t mode_arg, uint16_t flags_arg); /* A86B:1C39 */
extern uint16_t gpib_qry_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg); /* A86B:1CAF */
extern uint16_t gpib_qry_process_entry_close(uint16_t mode_arg, uint16_t flags_arg); /* A86B:1D2B */
extern uint16_t gpib_qry_handle_operation_clear(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1D78 */
extern uint16_t gpib_qry_handle_operation_drain(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1DE2 */
extern uint16_t gpib_qry_process_entry_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1E4C */
extern uint16_t gpib_qry_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1E9A */
extern uint16_t gpib_qry_handle_operation_read(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1EE8 */
extern uint16_t gpib_qry_handle_operation_write(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1F55 */
extern uint16_t gpib_qry_handle_operation_load(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:1FBF */
extern uint16_t gpib_qry_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:2029 */
extern uint16_t gpib_qry_calc_fpu_value_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:2082 */
extern uint16_t gpib_qry_calc_fpu_value_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:20E0 */
extern uint16_t gpib_qry_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:213C */
extern uint16_t gpib_qry_dispatch_state_start(uint16_t mode_arg); /* A86B:2198 */
extern uint16_t gpib_qry_calc_fpu_value_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:2269 */
extern uint16_t gpib_qry_calc_fpu_value_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:22C8 */
extern uint16_t gpib_qry_calc_fpu_value_update(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:2324 */
extern uint16_t gpib_qry_calc_fpu_value_refresh(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:2381 */
extern uint16_t gpib_qry_calc_fpu_value_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* A86B:23E0 */
extern uint16_t gpib_qry_dispatch_state_stop(uint16_t mode_arg); /* A86B:2498 */
extern uint16_t gpib_qry_copy_text_field_reset(uint16_t mode_arg, uint16_t flags_arg); /* A86B:2640 */
extern uint16_t gpib_qry_handle_operation_store(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* A86B:2930 */
extern uint16_t gpib_qry_handle_operation_fetch(uint16_t mode_arg, uint16_t flags_arg); /* A86B:2991 */
extern uint16_t gpib_sto_process_entry(uint16_t mode_arg, uint16_t flags_arg); /* AB0B:0000 */
extern uint16_t gpib_sto_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* AB0B:003C */
extern uint16_t gpib_sto_process_entry_init(uint16_t mode_arg, uint16_t flags_arg); /* AB0B:0370 */
extern uint16_t gpib_sto_format_label_text(uint16_t mode_arg, uint16_t flags_arg); /* AB0B:03AD */
extern uint16_t gpib_sto_format_label_text_init(uint16_t mode_arg, uint16_t flags_arg); /* AB0B:04A6 */
extern uint16_t gpib_sto_improper_internal_enumeration(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AB77:0000 */
extern uint16_t gpib_sto_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AC72:0000 */
extern uint16_t gpib_sto_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AC72:0053 */
extern uint16_t gpib_sto_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg); /* AC72:00ED */
extern uint16_t gpib_sto_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AC72:0153 */
extern uint16_t gpib_sto_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg); /* AC72:0207 */
extern uint16_t gpib_sto_process_entry_setup(void); /* AC72:0246 */
extern uint16_t gpib_sto_dispatch_state(uint16_t mode_arg, uint16_t flags_arg); /* AC72:0274 */
extern uint16_t gpib_sto_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AC72:0350 */
extern uint16_t gpib_sto_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AC72:03F7 */
extern uint16_t gpib_sto_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg); /* ACC7:0000 */
extern uint16_t gpib_sto_handle_operation_close(uint16_t mode_arg, uint16_t flags_arg); /* ACC7:0051 */
extern uint16_t gpib_sto_process_entry_config(uint16_t mode_arg, uint16_t flags_arg); /* ACC7:00A2 */
extern uint16_t gpib_sto_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* ACC7:00F2 */
extern uint16_t gpib_sto_handle_operation_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* ACC7:01AA */
extern uint16_t gpib_sto_process_entry_open(uint16_t mode_arg, uint16_t flags_arg); /* ACC7:01FD */
extern uint16_t gpib_sto_handle_operation_stop(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* ACC7:0270 */
extern uint16_t gpib_sto_handle_operation_update(uint16_t mode_arg, uint16_t flags_arg); /* ACC7:02EE */
extern uint16_t gpib_sto_handle_operation_refresh(uint16_t mode_arg, uint16_t flags_arg); /* ACC7:035A */
extern uint16_t gpib_sto_handle_operation_apply(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* ACC7:03D0 */
extern uint16_t gpib_sto_handle_operation_commit(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AD2E:0000 */
extern uint16_t gpib_sto_handle_operation_sync(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD2E:0066 */
extern uint16_t gpib_sto_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg); /* AD2E:00D3 */
extern uint16_t gpib_sto_process_entry_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AD2E:0207 */
extern uint16_t gpib_sto_handle_operation_flush(uint16_t mode_arg, uint16_t flags_arg); /* AD2E:024B */
extern uint16_t gpib_sto_handle_operation_clear(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AD2E:0320 */
extern uint16_t gpib_sto_handle_operation_drain(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:0000 */
extern uint16_t gpib_sto_handle_operation_read(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:006E */
extern uint16_t gpib_sto_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:00C0 */
extern uint16_t gpib_sto_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:0137 */
extern uint16_t gpib_sto_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:01AB */
extern uint16_t gpib_sto_calc_fpu_value_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:0226 */
extern uint16_t gpib_sto_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg); /* AD67:029D */
extern uint16_t gpib_sto_handle_operation_write(uint16_t mode_arg, uint16_t flags_arg); /* AD67:03A7 */
extern uint16_t gpib_sto_process_entry_start(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AD67:040C */
extern uint16_t gpib_sto_handle_operation_load(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:0450 */
extern uint16_t gpib_sto_handle_operation_store(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AD67:04ED */
extern uint16_t gpib_sto_handle_operation_fetch(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:0540 */
extern uint16_t gpib_sto_calc_fpu_value_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AD67:05A9 */
extern uint16_t gpib_sto_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg); /* AD67:0620 */
extern uint16_t gpib_sto_handle_operation_emit(uint16_t mode_arg, uint16_t flags_arg); /* AD67:06E1 */
extern uint16_t gpib_sto_handle_operation_send(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AD67:0790 */
extern uint16_t gpib_sto_dispatch_state_config(uint16_t mode_arg); /* AD67:07E2 */
extern uint16_t gpib_sto_handle_operation_recv(uint16_t mode_arg, uint16_t flags_arg); /* AD67:0938 */
extern uint16_t gpib_sto_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg); /* AD67:09E0 */
extern uint16_t gpib_sto_process_entry_stop(uint16_t mode_arg, uint16_t flags_arg); /* AD67:0A20 */
extern uint16_t gpib_chan_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AE0E:0000 */
extern uint16_t gpib_chan_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0095 */
extern uint16_t gpib_chan_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* AE0E:0108 */
extern uint16_t gpib_chan_set_param_word(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AE0E:016F */
extern uint16_t gpib_chan_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0191 */
extern uint16_t gpib_chan_process_entry(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:023D */
extern uint16_t gpib_chan_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0279 */
extern uint16_t gpib_chan_calc_fpu_value_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0376 */
extern uint16_t gpib_chan_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:03F5 */
extern uint16_t gpib_chan_calc_fpu_value_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:04D4 */
extern uint16_t gpib_chan_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0630 */
extern uint16_t gpib_chan_calc_fpu_value_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:070C */
extern uint16_t gpib_chan_calc_fpu_value_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:086F */
extern uint16_t gpib_chan_dispatch_state_init(uint16_t mode_arg); /* AE0E:0A09 */
extern uint16_t gpib_chan_dispatch_state_reset(uint16_t mode_arg); /* AE0E:0A74 */
extern uint16_t gpib_chan_calc_fpu_value_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0AC8 */
extern uint16_t gpib_chan_calc_fpu_value_close(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0B42 */
extern uint16_t gpib_chan_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AE0E:0C50 */
extern uint16_t gpib_chan_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AE0E:0CAE */
extern uint16_t gpib_chan_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg); /* AE0E:0D6A */
extern uint16_t gpib_chan_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg); /* AE0E:0DEB */
extern uint16_t task09_fp_hardcopy_dispatch(void); /* AF03:0000 */
extern uint16_t hc_spool_call_sub_action(void); /* AF03:0361 */
extern uint16_t hc_spool_call_sub_action_init(void); /* AF03:0385 */
extern uint16_t hc_spool_call_sub_action_reset(void); /* AF03:03A9 */
extern uint16_t hc_fmt_copy_text_field(uint16_t mode_arg, uint16_t flags_arg); /* AF43:0093 */
extern uint16_t hc_fmt_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:0166 */
extern uint16_t hc_fmt_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:0373 */
extern uint16_t hpgl_emit_page_header(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:05BA */
extern uint16_t hc_fmt_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:069C */
extern uint16_t hc_fmt_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:0871 */
extern uint16_t pcl_emit_raster_header(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:0B1D */
extern uint16_t hc_fmt_dispatch_state_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:0CC8 */
extern uint16_t hc_fmt_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:0E76 */
extern uint16_t hc_fmt_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:0FBB */
extern uint16_t hc_fmt_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:1037 */
extern uint16_t hc_fmt_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* AF43:109B */
extern uint16_t hc_fmt_get_state_flag(void); /* AF43:111D */
extern uint16_t hc_fmt_poll_hw_timing(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AF43:112A */
extern uint16_t hc_fmt_poll_hw_timing_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AF43:1195 */
extern uint16_t hc_fmt_poll_hw_timing_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* AF43:1247 */
extern uint16_t task18_hardcopy_plotter(void); /* AF43:137E */
extern uint16_t hc_fmt_dispatch_state_close(void); /* AF43:13C3 */
extern uint16_t hc_fmt_call_sub_action(void); /* AF43:180C */
extern uint16_t hc_fmt_call_sub_action_init(void); /* AF43:182C */
extern uint16_t hc_page_call_sub_action(void); /* B0FE:0000 */
extern uint16_t hc_page_call_sub_action_init(void); /* B0FE:0020 */
extern uint16_t hc_page_call_sub_action_reset(void); /* B0FE:0040 */
extern uint16_t hc_page_call_sub_action_setup(void); /* B0FE:0060 */
extern uint16_t hc_page_send_ipc_msg(void); /* B0FE:0080 */
extern uint16_t hc_page_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0152 */
extern uint16_t hc_page_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:01E6 */
extern uint16_t hc_page_dispatch_ipc_event(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:024C */
extern uint16_t hc_page_dispatch_ipc_event_init(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0472 */
extern uint16_t hc_page_send_ipc_msg_reset(uint16_t mode_arg); /* B0FE:060A */
extern uint16_t hc_page_wait_queue_msg(uint16_t mode_arg); /* B0FE:08E8 */
extern uint16_t hc_page_handle_operation_init(uint16_t mode_arg); /* B0FE:0AB6 */
extern uint16_t hc_page_handle_operation_reset(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0B59 */
extern uint16_t hc_page_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:0BB4 */
extern uint16_t hc_page_call_sub_action_config(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0CDD */
extern uint16_t hc_page_call_sub_action_open(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0CF8 */
extern uint16_t hc_page_call_sub_action_close(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0D13 */
extern uint16_t hc_page_call_sub_action_start(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0D2E */
extern uint16_t hc_page_call_sub_action_stop(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0D48 */
extern uint16_t hc_page_call_sub_action_update(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0D63 */
extern uint16_t hc_page_call_sub_action_refresh(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0D7E */
extern uint16_t hc_page_call_sub_action_apply(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0E50 */
extern uint16_t hc_page_send_ipc_msg_setup(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0E72 */
extern uint16_t hc_page_set_param_word(uint16_t mode_arg); /* B0FE:0E99 */
extern uint16_t hc_page_process_entry(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0EBC */
extern uint16_t hc_page_process_entry_init(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:0EE5 */
extern uint16_t hc_page_handle_operation_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:0F34 */
extern uint16_t hc_page_handle_operation_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:0F8E */
extern uint16_t hc_page_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:1001 */
extern uint16_t hc_page_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:107A */
extern uint16_t hc_page_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:10EF */
extern uint16_t hc_page_process_entry_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B0FE:116E */
extern uint16_t hc_page_handle_operation_open(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:11A1 */
extern uint16_t hc_page_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg); /* B0FE:1207 */
extern uint16_t hpgl_process_entry(uint16_t mode_arg); /* B223:0000 */
extern uint16_t hpgl_select_pen_cmd(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* B223:003E */
extern uint16_t hpgl_format_float_val(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg); /* B223:015F */
extern uint16_t hpgl_pen_up_abs_cmd(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg); /* B223:0272 */
extern uint16_t hpgl_calc_fpu_value(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* B223:05B3 */
extern uint16_t hpgl_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* B223:06FA */
extern uint16_t hpgl_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* B223:09CB */
extern uint16_t hpgl_dispatch_state(uint16_t mode_arg); /* B223:0A7D */
extern uint16_t hpgl_pu48_pr0(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B223:0AAF */
extern uint16_t hpgl_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* B223:0E43 */
extern uint16_t hpgl_exec_routine_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* B223:0FCC */
extern uint16_t hpgl_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* B223:10F7 */
extern uint16_t hpgl_wait_queue_msg(uint16_t mode_arg); /* B223:12DB */
extern uint16_t menu_sk_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B401:0000 */
extern uint16_t menu_sk_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B401:019B */
extern uint16_t menu_sk_exec_routine(uint16_t mode_arg, uint16_t flags_arg); /* B401:05B5 */
extern uint16_t menu_sk_exec_routine_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* B401:06A2 */
extern uint16_t menu_sk_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* B401:0776 */
extern uint16_t vert_menu_dispatch_state(uint16_t mode_arg); /* B492:0000 */
extern uint16_t vert_menu_dispatch_state_init(uint16_t mode_arg); /* B492:00AA */
extern uint16_t vert_menu_process_entry(uint16_t mode_arg); /* B492:01D4 */
extern uint16_t vert_menu_set_param_word(void); /* B492:0510 */
extern uint16_t vert_menu_set_param_word_init(void); /* B492:052C */
extern uint16_t vert_menu_process_entry_init(uint16_t mode_arg); /* B492:0548 */
extern uint16_t vert_menu_update_touch_field(uint16_t mode_arg); /* B492:0570 */
extern uint16_t vert_menu_set_param_word_reset(void); /* B492:0626 */
extern uint16_t vert_menu_update_touch_field_init(void); /* B492:0640 */
extern uint16_t vert_menu_set_param_word_setup(void); /* B492:0660 */
extern uint16_t vert_menu_handle_operation(void); /* B492:067C */
extern uint16_t vert_menu_process_entry_reset(void); /* B492:06D6 */
extern uint16_t vert_menu_process_entry_setup(void); /* B492:0724 */
extern uint16_t vert_menu_process_entry_config(void); /* B492:0757 */
extern uint16_t vert_menu_process_entry_open(void); /* B492:07A5 */
extern uint16_t vert_menu_get_state_flag(void); /* B492:07D3 */
extern uint16_t vert_menu_update_touch_field_reset(void); /* B492:07E1 */
extern uint16_t vert_menu_update_touch_field_setup(void); /* B492:0806 */
extern uint16_t vert_menu_format_label_text(void); /* B492:0859 */
extern uint16_t vert_menu_update_touch_field_config(uint16_t mode_arg); /* B492:090D */
extern uint16_t vert_menu_update_touch_field_open(void); /* B492:0936 */
extern uint16_t vert_menu_update_touch_field_close(void); /* B492:095B */
extern uint16_t vert_menu_set_param_word_config(void); /* B492:0980 */
extern uint16_t vert_menu_call_sub_action(void); /* B492:0E80 */
extern uint16_t vert_menu_process_entry_close(uint16_t mode_arg); /* B492:0E9A */
extern uint16_t vert_menu_process_entry_start(uint16_t mode_arg); /* B492:0ED8 */
extern uint16_t vert_menu_get_state_flag_init(void); /* B492:0F15 */
extern uint16_t vert_menu_update_touch_field_start(uint16_t mode_arg); /* B492:0F25 */
extern uint16_t vert_menu_update_touch_field_stop(uint16_t mode_arg); /* B492:0F9A */
extern uint16_t vert_menu_call_sub_action_init(void); /* B492:0FF8 */
extern uint16_t vert_menu_set_param_word_open(void); /* B492:1012 */
extern uint16_t vert_menu_process_entry_stop(void); /* B492:102C */
extern uint16_t vert_menu_process_entry_update(void); /* B492:1058 */
extern uint16_t vert_menu_process_entry_refresh(void); /* B492:10A7 */
extern uint16_t vert_menu_process_entry_apply(void); /* B492:10DA */
extern uint16_t vert_menu_process_entry_commit(void); /* B492:1103 */
extern uint16_t vert_menu_process_entry_sync(void); /* B492:112C */
extern uint16_t vert_menu_process_entry_flush(void); /* B492:1155 */
extern uint16_t vert_menu_process_entry_clear(void); /* B492:117E */
extern uint16_t vert_menu_process_entry_drain(void); /* B492:11A7 */
extern uint16_t vert_menu_get_state_flag_reset(void); /* B492:11D0 */
extern uint16_t vert_menu_format_label_text_init(void); /* B492:11DC */
extern uint16_t vert_menu_format_mode_switch(void); /* B492:1297 */
extern uint16_t vert_menu_format_label_text_reset(void); /* B492:142B */
extern uint16_t vert_menu_format_label_text_setup(void); /* B492:153C */
extern uint16_t vert_menu_process_entry_read(void); /* B492:15EA */
extern uint16_t vert_menu_update_touch_field_update(void); /* B492:1621 */
extern uint16_t vert_menu_handle_operation_init(void); /* B492:163A */
extern uint16_t vert_menu_process_entry_write(void); /* B492:16A9 */
extern uint16_t vert_menu_process_entry_load(void); /* B492:16DA */
extern uint16_t vert_menu_update_touch_field_refresh(void); /* B492:171B */
extern uint16_t vert_menu_handle_operation_reset(uint16_t mode_arg); /* B492:175B */
extern uint16_t vert_menu_set_param_word_close(void); /* B492:17AF */
extern uint16_t vert_menu_set_param_word_start(void); /* B492:17CB */
extern uint16_t vert_menu_process_entry_store(void); /* B492:17E7 */
extern uint16_t vert_menu_process_entry_fetch(uint16_t mode_arg); /* B492:1818 */
extern uint16_t vert_menu_process_entry_emit(uint16_t mode_arg); /* B492:184B */
extern uint16_t vert_menu_process_entry_send(void); /* B492:187E */
extern uint16_t vert_menu_process_entry_recv(void); /* B492:18AC */
extern uint16_t vert_menu_update_touch_field_apply(void); /* B492:18DA */
extern uint16_t vert_menu_update_touch_field_commit(void); /* B492:18FA */
extern uint16_t vert_menu_update_touch_field_sync(void); /* B492:191A */
extern uint16_t vert_menu_update_touch_field_flush(uint16_t mode_arg); /* B492:193A */
extern uint16_t vert_menu_update_touch_field_clear(void); /* B492:1960 */
extern uint16_t vert_menu_update_touch_field_drain(uint16_t mode_arg); /* B492:1985 */
extern uint16_t vert_menu_update_touch_field_read(void); /* B492:19AB */
extern uint16_t vert_menu_update_touch_field_write(void); /* B492:19F3 */
extern uint16_t vert_menu_format_float_val(void); /* B492:1A18 */
extern uint16_t vert_menu_format_label_text_config(void); /* B492:1A7F */
extern uint16_t vert_menu_format_float_val_init(void); /* B492:1AE9 */
extern uint16_t vert_menu_call_sub_action_reset(void); /* B492:1B50 */
extern uint16_t trig_menu_call_sub_action(void); /* B6F5:0000 */
extern uint16_t trig_menu_handle_operation(void); /* B6F5:001A */
extern uint16_t trig_menu_update_touch_field(uint16_t mode_arg); /* B6F5:008B */
extern uint16_t trig_menu_process_entry(void); /* B6F5:00CA */
extern uint16_t trig_menu_process_entry_init(void); /* B6F5:00F8 */
extern uint16_t trig_menu_process_entry_reset(uint16_t mode_arg); /* B6F5:0121 */
extern uint16_t trig_menu_process_entry_setup(void); /* B6F5:0151 */
extern uint16_t trig_menu_handle_operation_init(void); /* B6F5:0182 */
extern uint16_t trig_menu_handle_menu_item(void); /* B6F5:01F3 */
extern uint16_t trig_menu_process_entry_config(void); /* B6F5:027B */
extern uint16_t trig_menu_update_touch_field_init(void); /* B6F5:02A9 */
extern uint16_t trig_menu_update_touch_field_reset(void); /* B6F5:031F */
extern uint16_t trig_menu_update_touch_field_setup(void); /* B6F5:0344 */
extern uint16_t trig_menu_get_state_flag(void); /* B6F5:0364 */
extern uint16_t trig_menu_update_touch_field_config(void); /* B6F5:036D */
extern uint16_t trig_menu_update_touch_field_open(uint16_t mode_arg); /* B6F5:03B7 */
extern uint16_t trig_menu_update_touch_field_close(uint16_t mode_arg); /* B6F5:0406 */
extern uint16_t trig_menu_format_coupling(void); /* B6F5:0475 */
extern uint16_t trig_menu_coupling(void); /* B6F5:04CB */
extern uint16_t trig_menu_format_external_src(void); /* B6F5:0521 */
extern uint16_t trig_menu_external(void); /* B6F5:05D3 */
extern uint16_t trig_menu_level(void); /* B6F5:06F6 */
extern uint16_t trig_menu_sync(void); /* B6F5:075B */
extern uint16_t trig_menu_slope(void); /* B6F5:0785 */
extern uint16_t trig_menu_auto(void); /* B6F5:07DE */
extern uint16_t trig_menu_call_sub_action_init(void); /* B6F5:0834 */
extern uint16_t meas_menu_call_sub_action(void); /* B7F7:0000 */
extern uint16_t meas_menu_update_touch_field(void); /* B7F7:001A */
extern uint16_t meas_menu_update_touch_field_init(void); /* B7F7:003F */
extern uint16_t meas_menu_call_sub_action_init(uint16_t mode_arg); /* B7F7:0064 */
extern uint16_t meas_menu_set_param_word(void); /* B7F7:0084 */
extern uint16_t meas_menu_process_entry(uint16_t mode_arg); /* B7F7:009E */
extern uint16_t meas_menu_process_entry_init(void); /* B7F7:00E3 */
extern uint16_t meas_menu_process_entry_reset(void); /* B7F7:0125 */
extern uint16_t meas_menu_process_entry_setup(uint16_t mode_arg); /* B7F7:014E */
extern uint16_t meas_menu_update_touch_field_reset(uint16_t mode_arg); /* B7F7:0190 */
extern uint16_t meas_menu_format_display_text(uint16_t mode_arg); /* B7F7:01CA */
extern uint16_t meas_menu_one_period(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* B7F7:0375 */
extern uint16_t meas_menu_vvs(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* B7F7:08CB */
extern uint16_t meas_menu_format_label_text(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* B7F7:0A26 */
extern uint16_t meas_menu_handle_operation(uint16_t mode_arg); /* B7F7:0BAB */
extern uint16_t acq_menu_format_sw_mode(uint16_t mode_arg); /* B7F7:0C11 */
extern uint16_t meas_menu_dispatch_state(uint16_t mode_arg); /* B7F7:0C92 */
extern uint16_t meas_menu_call_sub_action_reset(void); /* B7F7:12F0 */
extern uint16_t meas_menu_dispatch_state_init(uint16_t mode_arg); /* B7F7:130A */
extern uint16_t meas_menu_dispatch_state_reset(uint16_t mode_arg); /* B7F7:1444 */
extern uint16_t meas_menu_format_label_text_init(void); /* B7F7:1535 */
extern uint16_t probe_menu_dispatch_state(uint16_t mode_arg); /* B98B:0000 */
extern uint16_t probe_menu_dispatch_state_init(uint16_t mode_arg); /* B98B:00F1 */
extern uint16_t probe_menu_call_sub_action(void); /* B98B:014B */
extern uint16_t probe_menu_format_mode_switch(uint16_t mode_arg); /* B98B:0164 */
extern uint16_t probe_menu_call_sub_action_init(void); /* B98B:0241 */
extern uint16_t tb_menu_main(void); /* B9FD:0000 */
extern uint16_t tb_menu_format_acq_status(void); /* B9FD:02C3 */
extern uint16_t tb_menu_process_entry(void); /* B9FD:0321 */
extern uint16_t tb_menu_process_entry_init(void); /* B9FD:0347 */
extern uint16_t tb_menu_sample_interval_point(uint16_t mode_arg); /* B9FD:036D */
extern uint16_t tb_menu_update_touch_field(uint16_t mode_arg); /* B9FD:03C4 */
extern uint16_t tb_menu_update_touch_field_init(void); /* B9FD:03E4 */
extern uint16_t tb_menu_points(uint16_t mode_arg); /* B9FD:0409 */
extern uint16_t tb_menu_handle_operation(void); /* B9FD:047C */
extern uint16_t tb_menu_process_entry_reset(void); /* B9FD:04EC */
extern uint16_t tb_menu_format_label_text(void); /* B9FD:0521 */
extern uint16_t tb_menu_off(void); /* B9FD:061D */
extern uint16_t tb_menu_process_entry_setup(uint16_t mode_arg); /* B9FD:0690 */
extern uint16_t tb_menu_update_touch_field_reset(uint16_t mode_arg); /* B9FD:06C3 */
extern uint16_t tb_menu_process_entry_config(void); /* B9FD:06E9 */
extern uint16_t tb_menu_format_label_text_init(void); /* B9FD:0723 */
extern uint16_t tb_menu_update_touch_field_setup(uint16_t mode_arg); /* B9FD:07BD */
extern uint16_t tb_menu_handle_operation_init(uint16_t mode_arg); /* B9FD:087A */
extern uint16_t tb_menu_sto(uint16_t mode_arg); /* B9FD:0919 */
extern uint16_t tb_menu_get_state_flag(void); /* B9FD:0970 */
extern uint16_t tb_menu_update_touch_field_config(uint16_t mode_arg); /* B9FD:0980 */
extern uint16_t tb_menu_update_touch_field_open(uint16_t mode_arg); /* B9FD:09D2 */
extern uint16_t tb_menu_process_entry_open(void); /* B9FD:0A2D */
extern uint16_t tb_menu_process_entry_close(uint16_t mode_arg); /* B9FD:0A59 */
extern uint16_t tb_menu_stored(uint16_t mode_arg); /* B9FD:0A87 */
extern uint16_t tb_menu_format_display_text(uint16_t mode_arg, uint16_t flags_arg); /* B9FD:0ADB */
extern uint16_t expr_menu_process_entry(void); /* BB1F:0000 */
extern uint16_t expr_menu_process_entry_init(uint16_t mode_arg, uint16_t flags_arg); /* BB1F:003B */
extern uint16_t expr_menu_process_entry_reset(void); /* BB1F:0080 */
extern uint16_t expr_menu_process_entry_setup(void); /* BB1F:00CB */
extern uint16_t expr_menu_draw_vertical_desc(void); /* BB1F:00F6 */
extern uint16_t expr_menu_format_label_text(void); /* BB1F:016D */
extern uint16_t expr_menu_exec_routine(void); /* BB1F:020F */
extern uint16_t expr_menu_call_sub_action(void); /* BB1F:02D9 */
extern uint16_t expr_menu_process_entry_config(uint16_t mode_arg); /* BB1F:02F4 */
extern uint16_t expr_menu_process_entry_open(uint16_t mode_arg); /* BB1F:0334 */
extern uint16_t expr_menu_handle_operation(uint16_t mode_arg); /* BB1F:0363 */
extern uint16_t expr_menu_call_sub_action_init(void); /* BB1F:03B4 */
extern uint16_t expr_menu_call_sub_action_reset(void); /* BB1F:03CC */
extern uint16_t expr_menu_call_sub_action_setup(void); /* BB1F:03E4 */
extern uint16_t expr_menu_call_sub_action_config(void); /* BB1F:03FC */
extern uint16_t expr_menu_process_entry_close(void); /* BB1F:0414 */
extern uint16_t expr_menu_set_param_word(uint16_t mode_arg); /* BB1F:0445 */
extern uint16_t expr_menu_get_state_flag(void); /* BB1F:0461 */
extern uint16_t expr_menu_get_state_flag_init(void); /* BB1F:046D */
extern uint16_t expr_menu_process_entry_start(void); /* BB1F:0479 */
extern uint16_t expr_menu_copy_text_field(void); /* BB1F:04B7 */
extern uint16_t expr_menu_format_display_text(uint16_t mode_arg); /* BB1F:051C */
extern uint16_t expr_menu_set_param_word_init(uint16_t mode_arg); /* BB1F:0550 */
extern uint16_t expr_menu_format_stored_ref(uint16_t mode_arg); /* BB1F:056D */
extern uint16_t expr_menu_copy_text_field_init(uint16_t mode_arg); /* BB1F:05F6 */
extern uint16_t expr_menu_handle_operation_init(uint16_t mode_arg); /* BB1F:0656 */
extern uint16_t expr_menu_process_entry_stop(uint16_t mode_arg); /* BB1F:06BA */
extern uint16_t expr_menu_sto(uint16_t mode_arg); /* BB1F:06F9 */
extern uint16_t expr_menu_update_touch_field(void); /* BB1F:0774 */
extern uint16_t expr_menu_process_entry_update(void); /* BB1F:07A8 */
extern uint16_t expr_menu_process_entry_refresh(void); /* BB1F:07E3 */
extern uint16_t expr_menu_process_entry_apply(void); /* BB1F:081E */
extern uint16_t expr_menu_get_state_flag_reset(void); /* BB1F:0859 */
extern uint16_t math_menu_process_entry(void); /* BC14:0000 */
extern uint16_t math_menu_set_param_word(uint16_t mode_arg); /* BC14:0025 */
extern uint16_t math_menu_process_entry_init(void); /* BC14:003B */
extern uint16_t math_menu_process_entry_reset(void); /* BC14:0070 */
extern uint16_t math_menu_call_sub_action(uint16_t mode_arg); /* BC14:00B1 */
extern uint16_t math_menu_call_sub_action_init(uint16_t mode_arg); /* BC14:00CA */
extern uint16_t math_menu_call_sub_action_reset(uint16_t mode_arg); /* BC14:00E3 */
extern uint16_t math_menu_call_sub_action_setup(uint16_t mode_arg); /* BC14:0193 */
extern uint16_t math_menu_call_sub_action_config(uint16_t mode_arg); /* BC14:01AC */
extern uint16_t math_menu_call_sub_action_open(uint16_t mode_arg); /* BC14:01C5 */
extern uint16_t math_menu_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* BC14:01DE */
extern uint16_t math_menu_get_state_flag(void); /* BC14:0225 */
extern uint16_t math_menu_get_state_flag_init(void); /* BC14:0231 */
extern uint16_t math_menu_get_state_flag_reset(void); /* BC14:023D */
extern uint16_t math_menu_format_display_text(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* BC14:0249 */
extern uint16_t math_menu_call_sub_action_close(uint16_t mode_arg); /* BC14:02FC */
extern uint16_t math_menu_call_sub_action_start(uint16_t mode_arg); /* BC14:0315 */
extern uint16_t math_menu_call_sub_action_stop(uint16_t mode_arg); /* BC14:032E */
extern uint16_t math_menu_format_ieee_mode(void); /* BC14:0347 */
extern uint16_t math_menu_update_touch_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* BC14:03AC */
extern uint16_t math_menu_call_sub_action_update(uint16_t mode_arg); /* BC14:041A */
extern uint16_t math_menu_call_sub_action_refresh(uint16_t mode_arg); /* BC14:0433 */
extern uint16_t math_menu_call_sub_action_apply(uint16_t mode_arg); /* BC14:044C */
extern uint16_t math_menu_update_touch_field_init(void); /* BC14:0465 */
extern uint16_t math_menu_update_touch_field_reset(void); /* BC14:04AF */
extern uint16_t math_menu_process_entry_config(void); /* BC14:0900 */
extern uint16_t math_menu_handle_operation(uint16_t mode_arg); /* BC14:0936 */
extern uint16_t math_menu_format_label_text(void); /* BC14:09A4 */
extern uint16_t math_menu_format_float_val(uint16_t mode_arg); /* BC14:09F5 */
extern uint16_t math_menu_process_entry_open(void); /* BC14:0AC9 */
extern uint16_t math_menu_update_touch_field_setup(void); /* BC14:0AFE */
extern uint16_t math_menu_update_touch_field_config(void); /* BC14:0B63 */
extern uint16_t math_menu_update_touch_field_open(uint16_t mode_arg); /* BC14:0B88 */
extern uint16_t hc_menu_format_pen_assign(uint16_t mode_arg, uint16_t flags_arg); /* BCF4:0000 */
extern uint16_t ref_menu_update_touch_field(uint16_t mode_arg); /* BCF4:0729 */
extern uint16_t ref_menu_update_touch_field_init(void); /* BCF4:075F */
extern uint16_t ref_menu_handle_operation(void); /* BCF4:0789 */
extern uint16_t ref_menu_set_param_word(void); /* BCF4:07F3 */
extern uint16_t ref_menu_process_entry(uint16_t mode_arg); /* BCF4:080D */
extern uint16_t ref_menu_process_entry_init(void); /* BCF4:0842 */
extern uint16_t ref_menu_set_param_word_init(uint16_t mode_arg); /* BCF4:086B */
extern uint16_t ref_menu_dispatch_state(void); /* BCF4:087E */
extern uint16_t ref_menu_update_touch_field_reset(void); /* BCF4:095A */
extern uint16_t ref_menu_update_touch_field_setup(void); /* BCF4:0985 */
extern uint16_t ref_menu_set_param_word_reset(uint16_t mode_arg); /* BCF4:099B */
extern uint16_t ref_menu_chan_sel(void); /* BCF4:09B2 */
extern uint16_t ref_menu_off(void); /* BCF4:0A57 */
extern uint16_t ref_menu_remove_trace(void); /* BCF4:0B73 */
extern uint16_t ref_menu_format_display_text(uint16_t mode_arg); /* BCF4:0BDC */
extern uint16_t ref_menu_clear_trace(void); /* BCF4:0C91 */
extern uint16_t ref_menu_update_touch_field_config(void); /* BCF4:0D04 */
extern uint16_t ref_menu_update_touch_field_open(uint16_t mode_arg); /* BCF4:0D2F */
extern uint16_t ref_menu_dispatch_state_init(uint16_t mode_arg); /* BCF4:0D91 */
extern uint16_t ref_menu_exec_routine(void); /* BCF4:105B */
extern uint16_t ref_menu_call_sub_action(void); /* BCF4:11C2 */
extern uint16_t ref_menu_process_entry_reset(uint16_t mode_arg); /* BCF4:11D7 */
extern uint16_t ref_menu_set_param_word_setup(uint16_t mode_arg); /* BCF4:1202 */
extern uint16_t ref_menu_call_sub_action_init(uint16_t mode_arg); /* BCF4:121E */
extern uint16_t ref_menu_set_param_word_config(uint16_t mode_arg); /* BCF4:123D */
extern uint16_t ref_menu_process_entry_setup(uint16_t mode_arg); /* BCF4:1255 */
extern uint16_t ref_menu_get_state_flag(void); /* BCF4:1295 */
extern uint16_t ref_menu_set_param_word_open(uint16_t mode_arg); /* BCF4:12A1 */
extern uint16_t ref_menu_call_sub_action_reset(uint16_t mode_arg); /* BCF4:12BE */
extern uint16_t ref_menu_handle_operation_init(uint16_t mode_arg); /* BCF4:12E1 */
extern uint16_t ref_menu_handle_operation_reset(uint16_t mode_arg); /* BCF4:1337 */
extern uint16_t ref_menu_get_state_flag_init(void); /* BCF4:138F */
extern uint16_t ref_menu_format_display_text_init(uint16_t mode_arg); /* BCF4:139B */
extern uint16_t ref_menu_update_touch_field_close(uint16_t mode_arg); /* BCF4:13E6 */
extern uint16_t ref_menu_format_mode_switch(uint16_t mode_arg); /* BCF4:1422 */
extern uint16_t ref_menu_dispatch_state_reset(uint16_t mode_arg); /* BCF4:15E7 */
extern uint16_t acq_menu_exec_routine(void); /* C006:0000 */
extern uint16_t acq_menu_process_entry(void); /* C006:00F5 */
extern uint16_t acq_menu_process_entry_init(void); /* C006:012B */
extern uint16_t acq_menu_exec_routine_init(void); /* C006:0161 */
extern uint16_t acq_menu_process_entry_reset(void); /* C006:0275 */
extern uint16_t acq_menu_set_param_word(uint16_t mode_arg); /* C006:029E */
extern uint16_t acq_menu_dispatch_state(uint16_t mode_arg); /* C006:02B8 */
extern uint16_t acq_menu_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg); /* C006:03E9 */
extern uint16_t acq_menu_dispatch_state_init(uint16_t mode_arg); /* C006:0422 */
extern uint16_t acq_menu_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* C006:056C */
extern uint16_t acq_menu_get_state_flag(void); /* C006:05C0 */
extern uint16_t acq_menu_get_state_flag_init(void); /* C006:05D0 */
extern uint16_t acq_menu_format_label_text(void); /* C006:05E0 */
extern uint16_t acq_menu_format_label_text_init(uint16_t mode_arg); /* C006:06C3 */
extern uint16_t acq_menu_format_meas_mode(uint16_t mode_arg); /* C006:075C */
extern uint16_t win_menu_format_timebase_sel(uint16_t mode_arg); /* C006:0822 */
extern uint16_t acq_menu_trace(uint16_t mode_arg, uint16_t flags_arg); /* C006:0946 */
extern uint16_t acq_menu_dispatch_state_reset(uint16_t mode_arg); /* C006:0AA9 */
extern uint16_t acq_menu_update_touch_field(uint16_t mode_arg, uint16_t flags_arg); /* C006:0D41 */
extern uint16_t acq_menu_process_entry_config(uint16_t mode_arg); /* C006:0D86 */
extern uint16_t acq_menu_dispatch_state_setup(uint16_t mode_arg); /* C006:0DCC */
extern uint16_t acq_menu_process_entry_open(uint16_t mode_arg); /* C006:0E4E */
extern uint16_t acq_menu_update_touch_field_init(void); /* C006:2530 */
extern uint16_t acq_menu_set_param_word_init(uint16_t mode_arg); /* C006:2555 */
extern uint16_t acq_menu_handle_operation_init(uint16_t mode_arg); /* C006:256B */
extern uint16_t acq_menu_exec_routine_reset(uint16_t mode_arg); /* C006:25C3 */
extern uint16_t acq_menu_get_state_flag_reset(void); /* C006:26B6 */
extern uint16_t acq_menu_format_label_text_reset(uint16_t mode_arg); /* C006:26C2 */
extern uint16_t acq_menu_dispatch_state_config(uint16_t mode_arg); /* C006:277E */
extern uint16_t acq_menu_update_touch_field_reset(void); /* C006:291E */
extern uint16_t acq_menu_dispatch_state_open(uint16_t mode_arg); /* C006:2C30 */
extern uint16_t acq_menu_dispatch_state_close(uint16_t mode_arg); /* C006:2D1E */
extern uint16_t acq_menu_format_mode_switch(uint16_t mode_arg); /* C006:2E0A */
extern uint16_t tdr_menu_call_sub_action(void); /* C337:0000 */
extern uint16_t tdr_menu_update_touch_field(void); /* C337:0015 */
extern uint16_t tdr_menu_update_touch_field_init(void); /* C337:0071 */
extern uint16_t tdr_menu_update_touch_field_reset(void); /* C337:00CD */
extern uint16_t tdr_menu_update_touch_field_setup(void); /* C337:0129 */
extern uint16_t tdr_menu_format_step_mode(void); /* C337:01B3 */
extern uint16_t tdr_menu_update_touch_field_config(void); /* C337:024E */
extern uint16_t tdr_menu_polarity(void); /* C337:02D8 */
extern uint16_t tdr_menu_update_touch_field_open(void); /* C337:0378 */
extern uint16_t tdr_menu_off(void); /* C337:0402 */
extern uint16_t tdr_menu_termination_offset(void); /* C337:049D */
extern uint16_t tdr_menu_update_touch_field_close(uint16_t mode_arg); /* C337:0525 */
extern uint16_t tdr_menu_update_touch_field_start(uint16_t mode_arg); /* C337:053F */
extern uint16_t tdr_menu_tdr_head(void); /* C337:0593 */
extern uint16_t tdr_menu_update_touch_field_stop(void); /* C337:061D */
extern uint16_t tdr_menu_update_touch_field_update(uint16_t mode_arg); /* C337:0632 */
extern uint16_t tdr_menu_head_type(void); /* C337:0679 */
extern uint16_t tdr_menu_update_touch_field_refresh(void); /* C337:06C7 */
extern uint16_t tdr_menu_update_touch_field_apply(void); /* C337:071D */
extern uint16_t tdr_menu_format_display_text(void); /* C337:0799 */
extern uint16_t tdr_menu_update_touch_field_commit(uint16_t mode_arg); /* C337:0840 */
extern uint16_t tdr_menu_attenuation(void); /* C337:0854 */
extern uint16_t tdr_menu_update_touch_field_sync(void); /* C337:0917 */
extern uint16_t tdr_menu_data(void); /* C337:092C */
extern uint16_t tdr_menu_update_touch_field_flush(void); /* C337:098A */
extern uint16_t tdr_menu_process_entry(void); /* C337:1060 */
extern uint16_t tdr_menu_dispatch_state(uint16_t mode_arg); /* C337:109C */
extern uint16_t tdr_menu_dispatch_state_init(uint16_t mode_arg); /* C337:10D7 */
extern uint16_t tdr_menu_format_mode_switch(uint16_t mode_arg, uint16_t flags_arg); /* C337:1234 */
extern uint16_t tdr_menu_format_label_text(void); /* C337:1516 */
extern uint16_t tdr_menu_handle_operation(void); /* C337:157B */
extern uint16_t win_menu_handle_menu_item(void); /* C4D5:0000 */
extern uint16_t win_menu_dispatch_state(uint16_t mode_arg); /* C4D5:0071 */
extern uint16_t win_menu_process_entry(uint16_t mode_arg); /* C4D5:0231 */
extern uint16_t win_menu_set_param_word(uint16_t mode_arg); /* C4D5:0273 */
extern uint16_t win_menu_set_param_word_init(void); /* C4D5:028D */
extern uint16_t win_menu_main(uint16_t mode_arg); /* C4D5:02A0 */
extern uint16_t win_menu_tra(uint16_t mode_arg); /* C4D5:03A4 */
extern uint16_t win_menu_update_touch_field(void); /* C4D5:04A7 */
extern uint16_t win_menu_handle_menu_item_init(uint16_t mode_arg); /* C4D5:051B */
extern uint16_t win_menu_update_touch_field_init(uint16_t mode_arg); /* C4D5:0595 */
extern uint16_t win_menu_handle_menu_item_reset(void); /* C4D5:05E9 */
extern uint16_t win_menu_update_touch_field_reset(void); /* C4D5:0664 */
extern uint16_t win_menu_update_touch_field_setup(void); /* C4D5:06E0 */
extern uint16_t win_menu_handle_menu_item_setup(void); /* C4D5:075C */
extern uint16_t win_menu_update_touch_field_config(void); /* C4D5:0AA0 */
extern uint16_t win_menu_handle_operation(uint16_t mode_arg); /* C4D5:0AC0 */
extern uint16_t win_menu_process_entry_init(uint16_t mode_arg); /* C4D5:0B64 */
extern uint16_t win_menu_handle_operation_init(uint16_t mode_arg); /* C4D5:0BA0 */
extern uint16_t win_menu_update_touch_field_open(uint16_t mode_arg); /* C4D5:0C01 */
extern uint16_t win_menu_update_touch_field_close(void); /* C4D5:0C27 */
extern uint16_t win_menu_format_label_text(uint16_t mode_arg); /* C4D5:0C3B */
extern uint16_t win_menu_update_touch_field_start(uint16_t mode_arg); /* C4D5:0CAC */
extern uint16_t win_menu_update_touch_field_stop(uint16_t mode_arg); /* C4D5:0CE9 */
extern uint16_t win_menu_update_touch_field_update(void); /* C4D5:0D45 */
extern uint16_t win_menu_update_touch_field_refresh(void); /* C4D5:0D6A */
extern uint16_t win_menu_exec_routine(void); /* C4D5:0D8F */
extern uint16_t win_menu_set_param_word_reset(uint16_t mode_arg); /* C4D5:0F2B */
extern uint16_t win_menu_set_param_word_setup(void); /* C4D5:0F45 */
extern uint16_t win_menu_process_entry_reset(void); /* C4D5:0F5F */
extern uint16_t win_menu_handle_operation_reset(void); /* C4D5:0F88 */
extern uint16_t win_menu_format_mode_switch(uint16_t mode_arg); /* C4D5:100A */
extern uint16_t win_menu_process_entry_setup(void); /* C4D5:1285 */
extern uint16_t win_menu_process_entry_config(void); /* C4D5:12B3 */
extern uint16_t win_menu_handle_operation_setup(void); /* C4D5:12DC */
extern uint16_t sto_slot_process_entry(void); /* C695:0000 */
extern uint16_t sto_slot_process_entry_init(uint16_t mode_arg); /* C695:003B */
extern uint16_t sto_slot_process_entry_reset(uint16_t mode_arg); /* C695:0086 */
extern uint16_t sto_slot_update_touch_field(void); /* C695:00BD */
extern uint16_t sto_slot_update_touch_field_init(uint16_t mode_arg); /* C695:00D1 */
extern uint16_t sto_slot_format_next_slot(void); /* C695:0132 */
extern uint16_t sto_slot_update_touch_field_reset(uint16_t mode_arg); /* C695:0189 */
extern uint16_t sto_slot_update_touch_field_setup(void); /* C695:01CE */
extern uint16_t sto_slot_update_touch_field_config(void); /* C695:01EE */
extern uint16_t sto_slot_process_entry_setup(void); /* C695:022F */
extern uint16_t sto_slot_sto(uint16_t mode_arg); /* C695:0256 */
extern uint16_t sto_slot_copy_text_field(uint16_t mode_arg); /* C695:02AA */
extern uint16_t sto_slot_update_touch_field_open(void); /* C695:0330 */
extern uint16_t sto_slot_process_entry_config(uint16_t mode_arg); /* C695:03C3 */
extern uint16_t sto_slot_update_touch_field_close(void); /* C695:03EE */
extern uint16_t sto_slot_update_touch_field_start(uint16_t mode_arg); /* C695:0445 */
extern uint16_t sto_slot_update_touch_field_stop(uint16_t mode_arg); /* C695:047B */
extern uint16_t sto_slot_update_touch_field_update(void); /* C695:04B0 */
extern uint16_t sto_slot_update_touch_field_refresh(void); /* C695:04D0 */
extern uint16_t sto_slot_update_touch_field_apply(void); /* C695:058A */
extern uint16_t sto_slot_update_touch_field_commit(void); /* C695:05CA */
extern uint16_t sto_slot_process_entry_open(uint16_t mode_arg); /* C695:05E9 */
extern uint16_t sto_slot_handle_menu_item(uint16_t mode_arg); /* C695:060F */
extern uint16_t sto_slot_process_entry_close(void); /* C695:0667 */
extern uint16_t sto_slot_set_param_word(uint16_t mode_arg); /* C695:0698 */
extern uint16_t sto_slot_process_entry_start(uint16_t mode_arg); /* C695:06BC */
extern uint16_t sto_slot_handle_operation(uint16_t mode_arg); /* C695:06E2 */
extern uint16_t sto_slot_update_touch_field_sync(void); /* C695:0735 */
extern uint16_t sto_menu_update_touch_field(void); /* C70A:0117 */
extern uint16_t sto_slot_handle_menu_item_init(void); /* C695:08E5 */
extern uint16_t sto_slot_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg); /* C695:09B1 */
extern uint16_t sto_menu_set_param_word(void); /* C70A:02DA */
extern uint16_t sto_menu_get_state_flag(void); /* C70A:02EC */
extern uint16_t sto_menu_copy_text_field(uint16_t mode_arg); /* C70A:02F8 */
extern uint16_t sto_menu_update_touch_field_init(uint16_t mode_arg); /* C70A:0393 */
extern uint16_t sto_menu_dispatch_state(uint16_t mode_arg); /* C70A:03C4 */
extern uint16_t sto_menu_get_state_flag_init(void); /* C70A:0458 */
extern uint16_t sto_menu_copy_text_field_init(uint16_t mode_arg); /* C70A:0464 */
extern uint16_t sto_menu_dispatch_state_init(uint16_t mode_arg); /* C70A:04A3 */
extern uint16_t sto_menu_process_entry(uint16_t mode_arg); /* C70A:0523 */
extern uint16_t sto_menu_update_touch_field_reset(uint16_t mode_arg); /* C70A:0550 */
extern uint16_t sto_menu_update_touch_field_setup(void); /* C70A:0577 */
extern uint16_t sto_menu_set_param_word_init(void); /* C70A:05C1 */
extern uint16_t sto_menu_handle_operation(void); /* C70A:05DB */
extern uint16_t sto_menu_process_entry_init(uint16_t mode_arg); /* C70A:063C */
extern uint16_t sto_menu_handle_operation_init(uint16_t mode_arg); /* C70A:0662 */
extern uint16_t sto_menu_update_touch_field_config(void); /* C70A:06B5 */
extern uint16_t sto_menu_process_entry_reset(void); /* C70A:0702 */
extern uint16_t sto_menu_update_touch_field_open(uint16_t mode_arg); /* C70A:1300 */
extern uint16_t sto_menu_get_state_flag_reset(void); /* C70A:131F */
extern uint16_t sto_menu_format_mode_switch(uint16_t mode_arg); /* C70A:132B */
extern uint16_t sto_menu_dispatch_state_reset(uint16_t mode_arg); /* C70A:1461 */
extern uint16_t sto_menu_update_touch_field_close(void); /* C70A:1630 */
extern uint16_t sto_menu_format_mode_switch_init(void); /* C70A:1663 */
extern uint16_t sto_menu_format_mode_switch_reset(uint16_t mode_arg); /* C70A:16FE */
extern uint16_t sto_menu_format_mode_switch_setup(void); /* C70A:18D5 */
extern uint16_t sto_menu_format_mode_switch_config(uint16_t mode_arg); /* C70A:194F */
extern uint16_t sto_menu_update_touch_field_start(void); /* C70A:24A0 */
extern uint16_t sto_menu_format_label_text(void); /* C70A:24EA */
extern uint16_t sto_menu_update_touch_field_stop(void); /* C70A:2549 */
extern uint16_t sto_menu_format_label_text_init(void); /* C70A:2593 */
extern uint16_t sto_menu_update_touch_field_update(void); /* C70A:25F2 */
extern uint16_t sto_menu_format_label_text_reset(void); /* C70A:263C */
extern uint16_t sto_menu_update_touch_field_refresh(void); /* C70A:269B */
extern uint16_t sto_menu_get_state_flag_setup(void); /* C70A:26EE */
extern uint16_t sto_menu_update_touch_field_apply(void); /* C70A:26FE */
extern uint16_t sto_menu_process_entry_setup(uint16_t mode_arg); /* C70A:271E */
extern uint16_t sto_menu_update_touch_field_commit(uint16_t mode_arg); /* C70A:2751 */
extern uint16_t sto_menu_update_touch_field_sync(void); /* C70A:2777 */
extern uint16_t sto_menu_format_mode_switch_open(uint16_t mode_arg, uint16_t flags_arg); /* C70A:278C */
extern uint16_t sto_menu_dispatch_state_setup(uint16_t mode_arg); /* C70A:28C1 */
extern uint16_t sto_menu_update_touch_field_flush(uint16_t mode_arg); /* C70A:2EA0 */
extern uint16_t sto_menu_get_state_flag_config(void); /* C70A:2ED8 */
extern uint16_t sto_menu_format_mode_switch_close(uint16_t mode_arg); /* C70A:2EE4 */
extern uint16_t sto_menu_update_touch_field_clear(uint16_t mode_arg); /* C70A:30FC */
extern uint16_t sto_menu_get_state_flag_open(void); /* C70A:33F0 */
extern uint16_t sto_menu_call_sub_action(void); /* C70A:33F9 */
extern uint16_t sto_menu_update_touch_field_drain(uint16_t mode_arg); /* C70A:3419 */
extern uint16_t sto_menu_get_state_flag_close(void); /* C70A:3439 */
extern uint16_t sto_menu_get_state_flag_start(void); /* C70A:3445 */
extern uint16_t sto_menu_set_param_word_reset(uint16_t mode_arg); /* C70A:3451 */
extern uint16_t sto_menu_format_label_text_setup(void); /* C70A:346E */
extern uint16_t sto_menu_update_touch_field_read(uint16_t mode_arg); /* C70A:3495 */
extern uint16_t sto_menu_call_sub_action_init(void); /* C70A:3760 */
extern uint16_t sto_menu_dispatch_state_config(uint16_t mode_arg); /* C70A:377A */
extern uint16_t sto_menu_dispatch_state_open(uint16_t mode_arg); /* C70A:3869 */
extern uint16_t sto_menu_format_mode_switch_start(uint16_t mode_arg); /* C70A:39CB */
extern uint16_t sto_menu_update_touch_field_write(void); /* C70A:3AC2 */
extern uint16_t sto_menu_call_sub_action_reset(void); /* C70A:3E70 */
extern uint16_t sto_menu_call_sub_action_setup(void); /* C70A:4260 */
extern uint16_t sto_menu_call_sub_action_config(void); /* C70A:4690 */
extern uint16_t sto_menu_process_entry_config(void); /* C70A:4A90 */
extern uint16_t sto_menu_update_touch_field_load(void); /* C70A:4AC2 */
extern uint16_t sto_menu_format_label_text_config(void); /* C70A:4AD7 */
extern uint16_t sto_menu_format_float_val(uint16_t mode_arg); /* C70A:4B2C */
extern uint16_t sto_menu_call_sub_action_open(void); /* C70A:4BA2 */
extern uint16_t sto_menu_call_sub_action_close(void); /* C70A:4F80 */
extern uint16_t sto_menu_call_sub_action_start(void); /* C70A:53C0 */
extern uint16_t hc_menu_update_touch_field(void); /* CC85:0000 */
extern uint16_t hc_menu_set_param_word(uint16_t mode_arg); /* CC85:0059 */
extern uint16_t hc_menu_get_state_flag(void); /* CC85:0078 */
extern uint16_t hc_menu_process_entry(void); /* CC85:0084 */
extern uint16_t hc_menu_unknown(uint16_t mode_arg); /* CC85:00B5 */
extern uint16_t hc_menu_dispatch_state(void); /* CC85:00DC */
extern uint16_t hc_menu_dispatch_state_init(uint16_t mode_arg); /* CC85:0111 */
extern uint16_t hc_menu_pen(uint16_t mode_arg); /* CC85:0164 */
extern uint16_t hc_menu_process_entry_init(void); /* CC85:02AD */
extern uint16_t hc_menu_screen_format(void); /* CC85:02DE */
extern uint16_t hc_menu_dispatch_state_reset(void); /* CC85:031D */
extern uint16_t hc_menu_direction(void); /* CC85:0353 */
extern uint16_t hc_menu_set_param_word_init(void); /* CC85:03CE */
extern uint16_t hc_menu_binhex(void); /* CC85:03ED */
extern uint16_t hc_menu_output_port(void); /* CC85:0472 */
extern uint16_t hc_menu_set_param_word_reset(void); /* CC85:04B2 */
extern uint16_t hc_menu_process_entry_reset(void); /* CC85:04D0 */
extern uint16_t hc_menu_default_color_map(void); /* CC85:0503 */
extern uint16_t hc_menu_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg); /* CC85:0523 */
extern uint16_t hc_menu_update_touch_field_reset(uint16_t mode_arg); /* CC85:054F */
extern uint16_t hc_menu_dispatch_state_setup(uint16_t mode_arg); /* CC85:058F */
extern uint16_t hc_menu_handle_menu_item(void); /* CC85:0605 */
extern uint16_t hc_menu_handle_menu_item_init(void); /* CC85:061E */
extern uint16_t hc_menu_handle_menu_item_reset(void); /* CC85:064C */
extern uint16_t hc_menu_handle_menu_item_setup(void); /* CC85:0677 */
extern uint16_t hc_menu_handle_menu_item_config(void); /* CC85:06AA */
extern uint16_t hc_menu_handle_menu_item_open(void); /* CC85:06C2 */
extern uint16_t hc_ui_update_touch_field(uint16_t mode_arg); /* CC85:0E70 */
extern uint16_t hc_ui_process_entry(uint16_t mode_arg); /* CC85:0E96 */
extern uint16_t hc_ui_set_param_word(void); /* CC85:10D0 */
extern uint16_t hc_ui_set_param_word_init(void); /* CC85:10E2 */
extern uint16_t hc_ui_process_entry_init(void); /* CC85:10F4 */
extern uint16_t hc_ui_handle_operation(void); /* CC85:1129 */
extern uint16_t hc_ui_set_param_word_reset(void); /* CC85:1184 */
extern uint16_t hc_ui_set_param_word_setup(void); /* CC85:11A0 */
extern uint16_t hc_ui_update_touch_field_init(void); /* CC85:11BC */
extern uint16_t hc_ui_update_touch_field_reset(void); /* CC85:11F7 */
extern uint16_t hc_ui_update_touch_field_setup(uint16_t mode_arg); /* CC85:1220 */
extern uint16_t ui_fmt_update_touch_field(void); /* CDCC:004E */
extern uint16_t ui_fmt_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg); /* CDCC:00D3 */
extern uint16_t ui_fmt_set_param_word(uint16_t mode_arg); /* CDCC:00EF */
extern uint16_t ui_fmt_process_entry(uint16_t mode_arg); /* CDCC:0109 */
extern uint16_t ui_fmt_wait_queue_msg(uint16_t mode_arg, uint16_t flags_arg); /* CDCC:0137 */
extern uint16_t ui_fmt_process_entry_init(uint16_t mode_arg); /* CDCC:0222 */
extern uint16_t ui_fmt_handle_operation(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* CDCC:025D */
extern uint16_t ui_fmt_format_label_text(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* CDCC:031E */
extern uint16_t ui_fmt_format_mode_switch(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* CDCC:0380 */
extern uint16_t ui_fmt_format_mode_switch_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* CDCC:074F */
extern uint16_t ui_fmt_format_float_val(uint16_t mode_arg, uint16_t flags_arg); /* CDCC:08B7 */
extern uint16_t ui_fmt_format_float_val_init(uint16_t mode_arg, uint16_t flags_arg); /* CDCC:08FF */
extern uint16_t ui_fmt_format_float_val_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* CDCC:0947 */
extern uint16_t ui_fmt_dispatch_state(uint16_t mode_arg); /* CDCC:098E */
extern uint16_t ui_fmt_format_label_text_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg); /* CDCC:0A50 */
extern uint16_t ui_fmt_format_float_val_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* CDCC:0B78 */
extern uint16_t ui_fmt_trace(uint16_t mode_arg); /* CDCC:0E05 */
extern uint16_t ui_fmt_handle_operation_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* CDCC:0E53 */
extern uint16_t ui_fmt_set_param_word_init(void); /* CDCC:0EE2 */
extern uint16_t ui_fmt_process_entry_reset(uint16_t mode_arg); /* CDCC:0EF8 */
extern uint16_t ui_fmt_process_entry_setup(void); /* CDCC:0F47 */
extern uint16_t ui_fmt_format_label_text_reset(uint16_t mode_arg, uint16_t flags_arg); /* CDCC:0F80 */
extern uint16_t ui_fmt_handle_operation_reset(void); /* CDCC:0FF4 */
extern uint16_t chan_ui_set_param_word(void); /* CEF6:0000 */
extern uint16_t chan_ui_process_entry(void); /* CEF6:0024 */
extern uint16_t chan_ui_process_entry_init(void); /* CEF6:004B */
extern uint16_t chan_ui_process_entry_reset(void); /* CEF6:007D */
extern uint16_t chan_ui_set_param_word_init(void); /* CEF6:00A3 */
extern uint16_t chan_ui_handle_operation(void); /* CEF6:00B5 */
extern uint16_t chan_ui_handle_operation_init(uint16_t mode_arg); /* CEF6:0189 */
extern uint16_t chan_ui_handle_menu_item(void); /* CEF6:01E4 */
extern uint16_t chan_ui_dispatch_state(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:0235 */
extern uint16_t chan_ui_process_entry_setup(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:02A0 */
extern uint16_t chan_ui_update_touch_field(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:02D2 */
extern uint16_t chan_ui_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:0303 */
extern uint16_t chan_ui_dispatch_state_init(uint16_t mode_arg); /* CEF6:0374 */
extern uint16_t chan_ui_call_sub_action(void); /* CEF6:0490 */
extern uint16_t chan_ui_dispatch_state_reset(uint16_t mode_arg); /* CEF6:04B3 */
extern uint16_t chan_ui_dispatch_state_setup(uint16_t mode_arg); /* CEF6:051D */
extern uint16_t chan_ui_update_touch_field_reset(void); /* CEF6:05DE */
extern uint16_t chan_ui_update_touch_field_setup(uint16_t mode_arg); /* CEF6:0615 */
extern uint16_t chan_ui_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:067C */
extern uint16_t chan_ui_process_entry_config(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:06C2 */
extern uint16_t chan_ui_dispatch_state_config(uint16_t mode_arg); /* CEF6:06FB */
extern uint16_t chan_ui_set_param_word_reset(uint16_t mode_arg); /* CEF6:075D */
extern uint16_t chan_ui_update_touch_field_config(uint16_t mode_arg); /* CEF6:0781 */
extern uint16_t chan_ui_update_touch_field_open(uint16_t mode_arg); /* CEF6:07A9 */
extern uint16_t chan_ui_process_entry_open(void); /* CEF6:07EB */
extern uint16_t chan_ui_update_touch_field_close(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:0824 */
extern uint16_t chan_ui_update_touch_field_start(void); /* CEF6:08E4 */
extern uint16_t chan_ui_update_touch_field_stop(uint16_t mode_arg); /* CEF6:08F2 */
extern uint16_t chan_ui_handle_menu_item_init(void); /* CEF6:0920 */
extern uint16_t chan_ui_update_touch_field_update(uint16_t mode_arg); /* CEF6:0A45 */
extern uint16_t chan_ui_handle_menu_item_reset(uint16_t mode_arg); /* CEF6:0A83 */
extern uint16_t chan_ui_set_param_word_setup(uint16_t mode_arg); /* CEF6:0AD3 */
extern uint16_t chan_ui_process_entry_close(void); /* CEF6:0AEF */
extern uint16_t chan_ui_set_param_word_config(void); /* CEF6:0B1C */
extern uint16_t chan_ui_set_param_word_open(void); /* CEF6:0B38 */
extern uint16_t chan_ui_set_param_word_close(void); /* CEF6:0B54 */
extern uint16_t chan_ui_update_touch_field_refresh(uint16_t mode_arg); /* CEF6:0B70 */
extern uint16_t chan_ui_set_param_word_start(void); /* CEF6:0B8F */
extern uint16_t chan_ui_get_state_flag(void); /* CEF6:0BAD */
extern uint16_t chan_ui_format_display_text(uint16_t mode_arg); /* CEF6:0BB9 */
extern uint16_t chan_ui_format_label_text(uint16_t mode_arg); /* CEF6:0BF6 */
extern uint16_t chan_ui_format_display_text_init(uint16_t mode_arg); /* CEF6:0C7F */
extern uint16_t chan_ui_format_selected_channel(void); /* CEF6:0D9C */
extern uint16_t chan_ui_selected_channel(void); /* CEF6:0DF9 */
extern uint16_t chan_ui_off(void); /* CEF6:0E56 */
extern uint16_t chan_ui_update_touch_field_apply(uint16_t mode_arg, uint16_t flags_arg); /* CEF6:0FAD */
extern uint16_t chan_ui_update_touch_field_commit(uint16_t mode_arg); /* CEF6:0FE7 */
extern uint16_t chan_ui_set_param_word_stop(uint16_t mode_arg); /* CEF6:101E */
extern uint16_t chan_ui_format_display_text_reset(uint16_t mode_arg); /* CEF6:1031 */
extern uint16_t chan_ui_copy_text_field(uint16_t mode_arg); /* CEF6:10A4 */
extern uint16_t chan_ui_update_touch_field_sync(uint16_t mode_arg); /* CEF6:10FE */
extern uint16_t chan_ui_terminate_the_selected(uint16_t mode_arg); /* CEF6:1124 */
extern uint16_t chan_ui_connect_the_calibrator(void); /* CEF6:1164 */
extern uint16_t chan_ui_update_touch_field_flush(void); /* CEF6:118C */
extern uint16_t chan_ui_update_touch_field_clear(void); /* CEF6:11B4 */
extern uint16_t chan_ui_update_touch_field_drain(uint16_t mode_arg); /* CEF6:11DC */
extern uint16_t chan_ui_update_touch_field_read(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* CEF6:1214 */
extern uint16_t chan_ui_update_touch_field_write(uint16_t mode_arg); /* CEF6:12F9 */
extern uint16_t chan_ui_update_touch_field_load(uint16_t mode_arg); /* CEF6:1336 */
extern uint16_t chan_ui_update_touch_field_store(void); /* CEF6:1373 */
extern uint16_t chan_ui_update_touch_field_fetch(uint16_t mode_arg); /* CEF6:139F */
extern uint16_t chan_ui_dispatch_state_open(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* CEF6:13D7 */
extern uint16_t chan_ui_update_touch_field_emit(void); /* CEF6:1553 */
extern uint16_t panel_ui_dispatch_ipc_event(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* D09E:0000 */
extern uint16_t panel_ui_dispatch_ipc_event_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* D09E:0628 */
extern uint16_t panel_ui_copy_text_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* D09E:0B7F */
extern uint16_t panel_ui_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg); /* D09E:1113 */
extern uint16_t panel_ui_dispatch_ipc_event_reset(uint16_t mode_arg, uint16_t flags_arg); /* D09E:11CA */
extern uint16_t panel_ui_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg); /* D09E:1445 */
extern uint16_t panel_ui_send_ipc_msg_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg, uint16_t seg_arg, uint16_t row_arg, uint16_t col_arg); /* D09E:14DD */
extern uint16_t panel_ui_dispatch_state(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* D09E:1699 */
extern uint16_t dyn_panel_dispatch_ipc_event(uint16_t mode_arg); /* D222:0067 */
extern uint16_t dyn_panel_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* D222:0440 */
extern uint16_t dyn_panel_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg); /* D222:06CB */
extern uint16_t dyn_panel_send_ipc_msg_reset(uint16_t mode_arg, uint16_t flags_arg); /* D222:0913 */
extern uint16_t dyn_panel_send_ipc_msg_setup(uint16_t mode_arg, uint16_t flags_arg); /* D222:09D9 */
extern uint16_t dyn_panel_handle_operation(uint16_t mode_arg, uint16_t flags_arg); /* D222:0AC8 */
extern uint16_t softkey_ui_dispatch_ipc_event(void); /* D2D7:0000 */
extern uint16_t softkey_ui_send_ipc_msg(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* D2D7:021D */
extern uint16_t softkey_ui_update_touch_field(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* D2D7:0351 */
extern uint16_t softkey_ui_update_touch_field_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* D2D7:03D4 */
extern uint16_t softkey_ui_update_touch_field_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* D2D7:04A5 */
extern uint16_t softkey_ui_send_ipc_msg_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg); /* D2D7:053E */
extern uint16_t touch_grid_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg, uint16_t seg_arg); /* D336:0182 */
extern uint16_t touch_grid_handle_operation(uint16_t mode_arg); /* D336:0395 */
extern uint16_t touch_ui_dispatch_state(uint16_t mode_arg, uint16_t flags_arg); /* D379:0000 */
extern uint16_t touch_ui_dispatch_state_init(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg, uint16_t seg_arg); /* D379:045D */
extern uint16_t touch_ui_exec_routine(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg, uint16_t off_arg); /* D379:07D4 */
extern uint16_t touch_ui_dispatch_state_reset(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg, uint16_t status_arg, uint16_t mask_arg); /* D379:0A99 */
extern uint16_t touch_ui_dispatch_state_setup(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg, uint16_t slot_arg, uint16_t len_arg); /* D379:1CA1 */
extern uint16_t touch_ui_dispatch_state_config(uint16_t mode_arg, uint16_t flags_arg, uint16_t idx_arg, uint16_t val_arg, uint16_t cmd_arg, uint16_t chan_arg); /* D379:1E90 */

#endif /* TEK11801_EXP_BANK0_INTERNAL_H */
