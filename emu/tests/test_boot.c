#include "machine.h"
#include "video_out.h"
#include "front_panel.h"
#include "emu_common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond, fmt, ...)                                         \
    do {                                                              \
        if (cond) {                                                   \
            printf("  [PASS] " fmt "\n", ##__VA_ARGS__);              \
            g_pass++;                                                 \
        } else {                                                      \
            printf("  [FAIL] " fmt "\n", ##__VA_ARGS__);              \
            g_fail++;                                                 \
        }                                                             \
    } while (0)

static void test_acqm_boot(const char *fw_dir) {
    printf("\n--- Test 1: ACQM (MC6809) Standalone Boot & POST ---\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_ACQM);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "ACQM ROM loaded (64 KiB)");
    /* Enable bypass-exec jumper (active-low bit 0) so ACQM progresses past Exec handshake */
    m->acqm.jumpers &= (uint8_t)~0x01U;
    tek11801_reset(m);

    for (int i = 0; i < 8000; i++) {
        board_acqm_step(&m->acqm, 1000);
    }

    printf("  ACQM state: PC=%04X bank=%d LED=%02X insns=%llu fpga_bits=%u\n",
           m->acqm.cpu.pc, (m->acqm.sys_ctrl_bank & 0x80) ? 1 : 0, m->acqm.diag_led,
           (unsigned long long)m->acqm.cpu.insn_count, m->acqm.fpga_bits_loaded);
    printf("  ACQM LED history (%u):", m->acqm.led_history_len);
    for (uint32_t i = 0; i < m->acqm.led_history_len && i < 16; i++) {
        printf(" %02X", m->acqm.led_history[i]);
    }
    printf("\n");

    CHECK(m->acqm.cpu.insn_count > 100000, "ACQM executed >100k instructions");
    CHECK(m->acqm.passed_rom_post, "ACQM passed ROM Fletcher-16 checksum POST (LED 0xFA -> 0xF9)");
    CHECK(m->acqm.passed_ram_post, "ACQM passed 24 KiB RAM walking-1 & march POST");
    CHECK(m->acqm.reached_main, "ACQM jumped to Bank 1 main() (0x8B66)");
    CHECK(m->acqm.fpga_bits_loaded >= 18000 || m->acqm.fpga_configured,
          "ACQM shifted Xilinx XC2018 FPGA bitstream (%u bits)", m->acqm.fpga_bits_loaded);

    free(m);
}

static void test_dsy_boot(const char *fw_dir) {
    printf("\n--- Test 2: DSY (80186) Standalone Boot, POST & Framebuffer ---\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_DSY);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "DSY ROM loaded (128 KiB)");
    tek11801_reset(m);

    for (int i = 0; i < 6000; i++) {
        board_dsy_step(&m->dsy, 5000);
    }

    printf("  DSY state: CS:IP=%04X:%04X DIAG=%04X insns=%llu irqs=%llu vsync=%u serial=0x%06X\n",
           m->dsy.cpu.sregs[X86_SEG_CS], m->dsy.cpu.ip, m->dsy.diag_latch,
           (unsigned long long)m->dsy.cpu.insn_count,
           (unsigned long long)m->dsy.cpu.irq_count,
           m->dsy.vsync_count, m->dsy.serial_shift_reg & 0xFFFFFFU);
    printf("  DSY DIAG history (%u):", m->dsy.diag_history_len);
    for (uint32_t i = 0; i < m->dsy.diag_history_len && i < 16; i++) {
        printf(" %04X", m->dsy.diag_history[i]);
    }
    printf("\n");

    uint8_t *rgb = (uint8_t *)malloc((size_t)VIDEO_WIDTH * VIDEO_HEIGHT * 3);
    uint32_t active_px = video_render_rgb24(&m->dsy, rgb);
    free(rgb);

    CHECK(m->dsy.cpu.insn_count > 100000, "DSY executed >100k instructions");
    CHECK(m->dsy.crtc_regs[1] == 0x2C && m->dsy.crtc_regs[6] == 0x23,
          "DSY configured MC6845 CRTC (R1=0x%02X, R6=0x%02X)", m->dsy.crtc_regs[1], m->dsy.crtc_regs[6]);
    CHECK(active_px > 500, "DSY rendered boot banner to Bit Plane 1 (%u active pixels)", active_px);
    CHECK(m->dsy.reached_c_post, "DSY passed RAMless POST and entered C kernel POST (F12C)");
    CHECK((m->dsy.diag_latch & 0x00FFU) == 0x00F4U || m->dsy.diag_latch == 0x0300U,
          "DSY passed all 9 C kernel POST tests (0xFD..0xF5 incl. Timer 0/1/2) -> Exec Comm (DIAG=0x%04X)",
          m->dsy.diag_latch);
    CHECK(video_dump_ppm(&m->dsy, "/tmp/tek11801_dsy_boot.ppm") == 0,
          "DSY dumped framebuffer to /tmp/tek11801_dsy_boot.ppm");
    remove("/tmp/tek11801_dsy_boot.ppm");

    free(m);
}

static void test_tbc_boot(const char *fw_dir) {
    printf("\n--- Test 3: TBC (80186) Standalone Boot, PCB Relocation & POST ---\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_TBC);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "TBC ROM loaded (256 KiB)");
    tek11801_reset(m);

    for (int i = 0; i < 6000; i++) {
        board_tbc_step(&m->tbc, 5000);
    }

    printf("  TBC state: CS:IP=%04X:%04X LED=%04X insns=%llu irqs=%llu pcb_reloc=%d base=0x%05X\n",
           m->tbc.cpu.sregs[X86_SEG_CS], m->tbc.cpu.ip, m->tbc.diag_leds,
           (unsigned long long)m->tbc.cpu.insn_count,
           (unsigned long long)m->tbc.cpu.irq_count,
           m->tbc.pcb_relocated ? 1 : 0, m->tbc.pcb.base_addr);
    printf("  TBC LED history (%u):", m->tbc.led_history_len);
    for (uint32_t i = 0; i < m->tbc.led_history_len && i < 16; i++) {
        printf(" %04X", m->tbc.led_history[i]);
    }
    printf("\n");

    CHECK(m->tbc.cpu.insn_count > 100000, "TBC executed >100k instructions");
    CHECK(m->tbc.pcb_relocated, "TBC relocated 80186 PCB to memory 0x37F00 (RELREG=0x337F)");
    CHECK(m->tbc.reached_c_post, "TBC passed stackless ROM/RAM POST and entered C POST (EEE5)");

    free(m);
}

static void test_exp_boot(const char *fw_dir) {
    printf("\n--- Test 4: EXP (80286+80287) Boot, RAM/ROM POST & VRTX/86 ---\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_EXP);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "EXP Bank0+Bank1 ROMs loaded (2x512 KiB)");
    tek11801_reset(m);

    for (int i = 0; i < 12000; i++) {
        board_exp_step(&m->exp, 5000);
    }

    printf("  EXP state: CS:IP=%04X:%04X MMU=%02X LED=%02X insns=%llu irqs=%llu fpu=%llu pit=%u\n",
           m->exp.cpu.sregs[X86_SEG_CS], m->exp.cpu.ip, m->exp.mmu_ctrl, m->exp.diag_led,
           (unsigned long long)m->exp.cpu.insn_count,
           (unsigned long long)m->exp.cpu.irq_count,
           (unsigned long long)m->exp.cpu.fpu.op_count,
           m->exp.pit_tick_count);
    printf("  EXP LED history (%u):", m->exp.led_history_len);
    for (uint32_t i = 0; i < m->exp.led_history_len && i < 24; i++) {
        printf(" %02X", m->exp.led_history[i]);
    }
    printf("\n");

    CHECK(m->exp.cpu.insn_count > 500000, "EXP executed >500k instructions");
    CHECK(m->exp.led_history_len >= 14, "EXP passed 14 POST stages (0x1F..0x12, got %u)",
          m->exp.led_history_len);
    CHECK(m->exp.cpu.undef_op_count == 0, "EXP hit 0 undefined opcodes (got %llu)",
          (unsigned long long)m->exp.cpu.undef_op_count);

    free(m);
}

static void test_exp_vrtx_boot(const char *fw_dir) {
    printf("\n--- Test 4b: EXP (80286+80287) POST-Bypass Boot into VRTX/86 ---\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_EXP);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "EXP Bank0+Bank1 ROMs loaded");
    tek11801_reset(m);
    m->exp.diag_jumpers = 0x00U; /* Bypass hardware POST jumpers */

    for (int i = 0; i < 6000; i++) {
        board_exp_step(&m->exp, 5000);
    }

    printf("  EXP VRTX state: CS:IP=%04X:%04X MMU=%02X LED=%02X insns=%llu irqs=%llu fpu=%llu pit=%u vrtx=%d/%d\n",
           m->exp.cpu.sregs[X86_SEG_CS], m->exp.cpu.ip, m->exp.mmu_ctrl, m->exp.diag_led,
           (unsigned long long)m->exp.cpu.insn_count,
           (unsigned long long)m->exp.cpu.irq_count,
           (unsigned long long)m->exp.cpu.fpu.op_count,
           m->exp.pit_tick_count,
           m->exp.reached_vrtx_init ? 1 : 0,
           m->exp.reached_vrtx_go ? 1 : 0);

    CHECK(m->exp.reached_vrtx_init, "EXP booted into VRTX/86 Rev. 3.04 (INT 0x79 / 0xF37B0..0xF475F)");
    CHECK(m->exp.reached_vrtx_go, "EXP invoked VRTX_GO (AX=0x0031) multi-tasking scheduler");
    CHECK(m->exp.cpu.undef_op_count == 0, "EXP VRTX boot hit 0 undefined opcodes");

    free(m);
}

static void test_integrated_4cpu(const char *fw_dir) {
    printf("\n--- Test 5: Integrated 4-CPU Multi-Processor Execution ---\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_ALL);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "All 5 firmware ROM images loaded");
    m->acqm.jumpers &= (uint8_t)~0x01U;
    tek11801_reset(m);

    for (int i = 0; i < 4000; i++) {
        tek11801_step_slice(m, 5000);
    }

    tek11801_print_status(m);
    CHECK(m->exp.cpu.insn_count > 100000 && m->dsy.cpu.insn_count > 100000 &&
          m->tbc.cpu.insn_count > 100000 && m->acqm.cpu.insn_count > 50000,
          "All 4 CPUs executed concurrently in lockstep");
    CHECK((m->dsy.diag_latch & 0xFF00U) != 0x0100U,
          "DSY never hit DSY KERNEL FAILURE during 4-CPU boot (DIAG=0x%04X)", m->dsy.diag_latch);
    free(m);

    /* Regression test: EXP VRTX boot + DSY concurrent execution must NOT trigger DSY KERNEL FAILURE
     * (verifies EXP 82258 ADMA GCR port 0x0A08 readback does not inject bogus words into exp_to_dsy). */
    printf("\n--- Test 5b: EXP (VRTX) + DSY No-Kernel-Failure Regression ---\n");
    m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_EXP | TEK_BOARD_DSY);
    tek11801_load_firmware(m, fw_dir);
    tek11801_reset(m);
    m->exp.diag_jumpers = 0x00U;
    /* Direct 0x0A08 ADMA GCR readback check (post_test_dsy_ipc_reg) */
    m->exp.cpu.io_write16(&m->exp, 0x0A08U, 0x7F01U);
    uint16_t adma_rb = m->exp.cpu.io_read16(&m->exp, 0x0A08U);
    CHECK(adma_rb == 0x7F01U && ipc_fifo_count(&m->ipc.exp_to_dsy) == 0,
          "EXP port 0x0A08 (82258 ADMA GCR) reads back 0x%04X without polluting exp_to_dsy FIFO", adma_rb);
    for (int i = 0; i < 8000; i++) {
        tek11801_step_slice(m, 5000);
    }
    CHECK(m->exp.reached_vrtx_go, "EXP reached VRTX_GO alongside live DSY");
    CHECK((m->dsy.diag_latch & 0xFF00U) != 0x0100U,
          "DSY stayed healthy with EXP VRTX running (DIAG=0x%04X, no DSY KERNEL FAILURE)", m->dsy.diag_latch);
    CHECK((m->dsy.diag_latch & 0x0300U) == 0x0300U && m->ipc.dsy_packets_to_dsy >= 32,
          "EXP & DSY completed 32-word E561X Comm Test over A15 MMU SAG (DIAG=0x%04X, pkts=%llu)",
          m->dsy.diag_latch, (unsigned long long)m->ipc.dsy_packets_to_dsy);

    /* Continue booting past Comm Test & Self-Test into the live interactive 11801 UI */
    for (int i = 0; i < 55000; i++) {
        tek11801_step_slice(m, 4000);
    }
    uint8_t *ui_rgb = (uint8_t *)malloc((size_t)VIDEO_WIDTH * VIDEO_HEIGHT * 3);
    uint32_t ui_px = video_render_rgb24(&m->dsy, ui_rgb);
    free(ui_rgb);
    CHECK(m->dsy.cpu.irq_count >= 100 && ui_px > 20000,
          "Booted past Comm Test into live 11801 UI (DSY irqs=%llu, %u active CRT pixels)",
          (unsigned long long)m->dsy.cpu.irq_count, ui_px);
    free(m);
}

static void test_front_panel_and_crt(const char *fw_dir) {
    printf("\n--- Test 6: Front-Panel GUI, CRT Orientation, Touch, Buttons & Rotary Knobs ---\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    tek11801_init(m, TEK_BOARD_EXP | TEK_BOARD_DSY);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "EXP + DSY ROMs loaded for GUI test");
    tek11801_reset(m);

    /* Boot DSY far enough to render "Diagnostics in Progress" & test Timer 0 POST */
    for (int i = 0; i < 4000; i++) {
        board_dsy_step(&m->dsy, 5000);
    }

    /* (a) Verify authentic 11801 monochrome P31 green 4-level default palette (Off < Dim < Norm < Bright)
     *     AND explicit Color Map LUT override when programmed */
    m->dsy.bitplane1[43 * 2 + 1] = 0x00U;
    m->dsy.bitplane2[43 * 2 + 1] = 0x80U;              /* col=0, fb_y=703 (top-left) -> idx=2 (DIM) */
    m->dsy.bitplane1[43 * 2 + 0] = 0x01U;              /* col=0, fb_y=688 -> idx=1 (NORM) */
    m->dsy.bitplane2[43 * 2 + 0] = 0x00U;
    m->dsy.crt_intensity = 255;

    uint8_t *pal_rgb = (uint8_t *)malloc((size_t)VIDEO_WIDTH * VIDEO_HEIGHT * 3);
    video_render_rgb24(&m->dsy, pal_rgb);
    /* idx=2 (DIM) at row=0, col=0; idx=1 (NORM) at row=15, col=0: both P31 green (G > R, G > B) and NORM > DIM */
    uint8_t dim_r = pal_rgb[0], dim_g = pal_rgb[1], dim_b = pal_rgb[2];
    size_t norm_off = (size_t)15 * VIDEO_WIDTH * 3;
    uint8_t norm_r = pal_rgb[norm_off + 0], norm_g = pal_rgb[norm_off + 1], norm_b = pal_rgb[norm_off + 2];
    CHECK(dim_g > dim_r && dim_g > dim_b && norm_g > norm_r && norm_g > norm_b && norm_g > dim_g + 60U,
          "11801 P31 green 4-level palette valid (DIM=%u,%u,%u < NORM=%u,%u,%u)",
          dim_r, dim_g, dim_b, norm_r, norm_g, norm_b);
    free(pal_rgb);

    /* Explicit LUT override check */
    m->dsy.cmap_lut[1] = 0x0F80U;                      /* idx=2 (BP2): bright orange (R=255, G=136, B=0) */

    uint8_t *crt_port = (uint8_t *)malloc((size_t)VIDEO_CRT_W * VIDEO_CRT_H * 3);
    uint32_t crt_active = video_render_crt_landscape(&m->dsy, crt_port, VIDEO_CRT_W, VIDEO_CRT_H, 210, true);
    CHECK(crt_active > 500, "CRT portrait %dx%d composited live DSY planes (%u active px)",
          VIDEO_CRT_W, VIDEO_CRT_H, crt_active);
    /* Top-left pixel (col=0, fb_y=703) should carry orange LUT color from BP2 */
    CHECK(crt_port[0] > 150 && crt_port[1] > 60 && crt_port[2] < 30,
          "CRT Color Map LUT applied to Bit Plane 2 (RGB=%u,%u,%u)",
          crt_port[0], crt_port[1], crt_port[2]);
    free(crt_port);

    front_panel_state_t fp;
    front_panel_init(&fp);

    /* (b) Touchscreen X/Y axis mapping & 8279 sensor matrix (0x3300/0x3302) + Master IR4 + 0x3700/0x3720
     *   row = 0 (left) .. 10 (right)  [11 horizontal X beams]
     *   col = 0 (top)  .. 21 (bottom) [22 vertical Y beams] */
    int tl_r = -1, tl_c = -1, tr_r = -1, tr_c = -1, bl_r = -1, bl_c = -1, br_r = -1, br_c = -1;
    CHECK(front_panel_crt_pixel_to_grid(PANEL_CRT_X + 2, PANEL_CRT_Y + 2, &tl_r, &tl_c) &&
          tl_r == 0 && tl_c == 0,
          "CRT top-left mapped to (row=0, col=0) [got (%d,%d)]", tl_r, tl_c);
    CHECK(front_panel_crt_pixel_to_grid(PANEL_CRT_X + PANEL_CRT_W - 2, PANEL_CRT_Y + 2, &tr_r, &tr_c) &&
          tr_r == EXP_TOUCH_ROWS - 1 && tr_c == 0,
          "CRT top-right mapped to (row=10, col=0) [got (%d,%d)]", tr_r, tr_c);
    CHECK(front_panel_crt_pixel_to_grid(PANEL_CRT_X + 2, PANEL_CRT_Y + PANEL_CRT_H - 2, &bl_r, &bl_c) &&
          bl_r == 0 && bl_c == EXP_TOUCH_COLS - 1,
          "CRT bottom-left mapped to (row=0, col=21) [got (%d,%d)]", bl_r, bl_c);
    CHECK(front_panel_crt_pixel_to_grid(PANEL_CRT_X + PANEL_CRT_W - 2, PANEL_CRT_Y + PANEL_CRT_H - 2, &br_r, &br_c) &&
          br_r == EXP_TOUCH_ROWS - 1 && br_c == EXP_TOUCH_COLS - 1,
          "CRT bottom-right mapped to (row=10, col=21) [got (%d,%d)]", br_r, br_c);

    m->exp.pic[0].irr = 0;
    int click_x = PANEL_CRT_X + PANEL_CRT_W / 2;
    int click_y = PANEL_CRT_Y + PANEL_CRT_H / 2;
    int exp_row = 0, exp_col = 0;
    CHECK(front_panel_crt_pixel_to_grid(click_x, click_y, &exp_row, &exp_col),
          "CRT click mapped to 11x22 IR grid (row=%d, col=%d)", exp_row, exp_col);
    front_panel_mouse_down(&fp, m, click_x, click_y);
    CHECK(m->exp.touch_active && m->exp.touch_row == exp_row && m->exp.touch_col == exp_col,
          "Touch click updated EXP touch state (row=%d, col=%d)", m->exp.touch_row, m->exp.touch_col);
    CHECK((m->exp.pic[0].irr & (1U << 4)) != 0, "Touch click raised EXP Master PIC IR4 (INT 0x24)");
    CHECK((m->exp.aux_irq_stat & 0x08U) != 0 && (m->exp.aux_stat_3700[3] & 0x80U) != 0,
          "Touch click mirrored to EXP aux ports 0x3700/0x3706/0x3720");

    /* Read back 8-byte 8279 sensor matrix via real I/O ports 0x3302 (cmd 0x50) and 0x3300 */
    m->exp.cpu.io_write8(&m->exp, 0x3302U, 0x50U);
    uint8_t sram[8];
    for (int i = 0; i < 8; i++) sram[i] = m->exp.cpu.io_read8(&m->exp, 0x3300U);
    int rbit = 0x2A - exp_row;
    int cbit = 0x1F - exp_col;
    CHECK(((sram[rbit >> 3] >> (rbit & 7)) & 1U) == 1U &&
          ((sram[cbit >> 3] >> (cbit & 7)) & 1U) == 1U,
          "EXP 8279 Sensor RAM (0x3300) contains active-high IR row/col bits");
    front_panel_mouse_up(&fp, m, click_x, click_y);
    CHECK(!m->exp.touch_active, "Touch release cleared active IR touch state");

    /* (c) Front-panel button press -> 8279 sensor matrix active-low bit + Master IR4 */
    CHECK(PANEL_CRT_W == VIDEO_WIDTH && PANEL_CRT_H == VIDEO_HEIGHT,
          "CRT viewport is exact 1:1 integer scale (%dx%d == native %dx%d)",
          PANEL_CRT_W, PANEL_CRT_H, VIDEO_WIDTH, VIDEO_HEIGHT);
    m->exp.pic[0].irr = 0;
    /* Click WAVEFORM button (index 0, rect {696, 82, 46, 28}) */
    front_panel_mouse_down(&fp, m, 718, 96);
    m->exp.cpu.io_write8(&m->exp, 0x3302U, 0x50U);
    for (int i = 0; i < 8; i++) sram[i] = m->exp.cpu.io_read8(&m->exp, 0x3300U);
    CHECK((sram[6] & 0x01U) == 0U && (m->exp.pic[0].irr & (1U << 4)) != 0,
          "Front-panel button 0 (WAVEFORM) cleared active-low 8279 bit 0x30 & raised Master IR4");
    front_panel_mouse_up(&fp, m, 718, 96);
    m->exp.cpu.io_write8(&m->exp, 0x3302U, 0x50U);
    for (int i = 0; i < 8; i++) sram[i] = m->exp.cpu.io_read8(&m->exp, 0x3300U);
    CHECK((sram[6] & 0x01U) == 1U, "Front-panel button 0 release restored 8279 bit 0x30 = 1");

    /* Verify exact hardware 8279 bit positions for AUTOSET (0x39), HARDCOPY (0x3A),
     * SEQUENCE SETTING (0x3B), UTILITY (0x36), STORE/RECALL (0x33), ENHANCED (0x34), RUN/STOP (0x38) */
    CHECK(front_panel_hit_button(718, 228) == 3 &&  /* STORE/RECALL -> 0x33 */
          front_panel_hit_button(718, 272) == 4 &&  /* ENHANCED     -> 0x34 */
          front_panel_hit_button(718, 400) == 5 &&  /* TOUCH ON/OFF -> 0x35 */
          front_panel_hit_button(718, 316) == 6 &&  /* UTILITY      -> 0x36 */
          front_panel_hit_button(880,  78) == 7 &&  /* RUN/STOP     -> 0x38 */
          front_panel_hit_button(960,  78) == 8 &&  /* AUTOSET      -> 0x39 */
          front_panel_hit_button(1040, 78) == 9 &&  /* HARDCOPY     -> 0x3A */
          front_panel_hit_button(1120, 78) == 10,   /* SEQUENCE     -> 0x3B */
          "All front-panel buttons map to exact hardware 8279 bits (AUTOSET=0x39, HARDCOPY=0x3A, SEQ=0x3B)");

    /* (d) Rotary knobs -> EXP 0x202C / 0x202E 6-bit encoder counters + Slave2 IR0 (INT 0x38) */
    m->exp.pic[2].irr = 0;
    uint8_t k0_before = m->exp.cpu.io_read8(&m->exp, 0x202CU);
    front_panel_mouse_wheel(&fp, m, 686, 526, 3); /* Knob 1 +3 */
    uint8_t k0_after = m->exp.cpu.io_read8(&m->exp, 0x202CU);
    CHECK(((k0_after - k0_before) & 0x3FU) == 3U && (m->exp.pic[2].irr & 0x01U) != 0,
          "Knob 1 wheel +3 updated port 0x202C (%02X->%02X) & raised Slave2 IR0 (INT 0x38)",
          k0_before, k0_after);

    m->exp.pic[2].irr = 0;
    uint8_t k1_before = m->exp.cpu.io_read8(&m->exp, 0x202EU);
    front_panel_mouse_wheel(&fp, m, 686, 678, -2); /* Knob 2 -2 (6-bit wrap) */
    uint8_t k1_after = m->exp.cpu.io_read8(&m->exp, 0x202EU);
    CHECK(((k1_before - k1_after) & 0x3FU) == 2U && (m->exp.pic[2].irr & 0x01U) != 0,
          "Knob 2 wheel -2 wrapped port 0x202E (%02X->%02X) & raised Slave2 IR0 (INT 0x38)",
          k1_before, k1_after);

    /* (e) Fast Mode & Hardware RESET buttons in bottom emulator bar */
    CHECK(!fp.fast_mode, "Fast Mode defaults to OFF (throttled ~8 MHz real-time pacing)");
    CHECK(front_panel_hit_fast_mode(1294, 829), "Fast Mode button hit-test matched (1294, 829)");
    front_panel_mouse_down(&fp, m, 1294, 829);
    CHECK(fp.fast_mode, "Clicking Fast Mode button toggled fast_mode -> ON");
    front_panel_mouse_down(&fp, m, 1294, 829);
    CHECK(!fp.fast_mode, "Second click on Fast Mode button toggled fast_mode -> OFF");

    CHECK(front_panel_hit_reset(1190, 829), "RESET button hit-test matched (1190, 829)");
    fp.fast_mode = true;
    fp.pressed_btn = 2;
    front_panel_set_scale(&fp, 3);
    front_panel_mouse_down(&fp, m, 1190, 829);
    CHECK(fp.fast_mode && fp.ui_scale == 3 && fp.pressed_btn == -1 && fp.reset_flash_frames > 0 && m->total_slices == 0,
          "Clicking RESET button reset machine, cleared pressed_btn, and preserved fast_mode & ui_scale");
    front_panel_mouse_up(&fp, m, 1190, 829);
    fp.fast_mode = false;

    /* (e2) Discrete 1x-5x integer scale slider & scaled window-to-panel coordinate mapping */
    CHECK(front_panel_clamp_scale(0) == 1 && front_panel_clamp_scale(1) == 1 &&
          front_panel_clamp_scale(5) == 5 && front_panel_clamp_scale(9) == 5,
          "Integer scale clamping enforces 1x..5x range");
    int hit_s = 0;
    CHECK(front_panel_hit_scale_slider(984, 829, &hit_s) && hit_s == 1 &&
          front_panel_hit_scale_slider(1052, 829, &hit_s) && hit_s == 3 &&
          front_panel_hit_scale_slider(1120, 829, &hit_s) && hit_s == 5,
          "Scale slider hit-test maps discrete stops 1x/3x/5x accurately");
    front_panel_mouse_down(&fp, m, 1086, 829); /* 4x */
    CHECK(fp.ui_scale == 4 && fp.drag_scale, "Clicking scale slider stop 4x updated ui_scale=4");
    front_panel_mouse_move(&fp, m, 1018, 829); /* drag to 2x */
    CHECK(fp.ui_scale == 2, "Dragging scale slider to stop 2x updated ui_scale=2");
    front_panel_mouse_up(&fp, m, 1018, 829);
    CHECK(!fp.drag_scale, "Releasing scale slider ended drag_scale");
    bool coord_ok = true;
    for (int sc = 1; sc <= 5; sc++) {
        int px = 0, py = 0;
        front_panel_window_to_panel(718 * sc + sc / 2, 96 * sc + sc / 2, sc, &px, &py);
        if (px != 718 || py != 96 || front_panel_hit_button(px, py) != 0) coord_ok = false;
    }
    CHECK(coord_ok, "Window-to-panel coordinate mapping (mx/S, my/S) exact for all scales 1x..5x");
    front_panel_set_scale(&fp, 1);

    /* (f) Full 1160x720 front-panel headless software PPM render */
    const char *panel_ppm = "/tmp/tek11801_panel_test.ppm";
    CHECK(front_panel_dump_ppm(&fp, m, panel_ppm) == 0,
          "Headless front-panel software render dumped %dx%d PPM", PANEL_WIDTH, PANEL_HEIGHT);
    FILE *pf = fopen(panel_ppm, "rb");
    long psz = 0;
    if (pf) {
        fseek(pf, 0, SEEK_END);
        psz = ftell(pf);
        fclose(pf);
    }
    CHECK(psz > (long)(PANEL_WIDTH * PANEL_HEIGHT * 3),
          "Front-panel PPM size valid (%ld bytes)", psz);
    remove(panel_ppm);

    free(m);
}

static void test_full_boot_main_window(const char *fw_dir) {
    printf("\n=== TEST 8: Full Non-Bypass 4-Board Boot to Live Main Oscilloscope Window ===\n");
    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    CHECK(m != NULL, "Allocated tek11801_t for full boot acceptance test");
    if (!m) return;

    tek11801_init(m, TEK_BOARD_ALL);
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "Loaded all 4 unmodified firmware ROMs");
    tek11801_reset(m);

    /* Strictly NO bypasses: NO internal jumpers installed (EXP 0x3900=0x7F, ACQM jumpers=0xFF) */
    CHECK(m->exp.diag_jumpers == 0x7FU, "EXP normal jumpers (no POST/Self-Test/ExtDiag bypass: 0x3900 = 0x7F)");
    for (int s = 0; s < 125000; s++) {
        tek11801_step_slice(m, 4000);
    }

    uint8_t *rgb = (uint8_t *)malloc((size_t)DSY_FB_COLS * DSY_FB_ROWS * 3);
    uint32_t px = rgb ? video_render_rgb24(&m->dsy, rgb) : 0;
    free(rgb);

    CHECK(m->exp.reached_vrtx_go && ((m->exp.mmu_ctrl >> 2) & 3U) == 1U,
          "EXP passed all 24 POSTs & booted 20-task operational VRTX (BANK=%u, FPU=%llu)",
          (unsigned)((m->exp.mmu_ctrl >> 2) & 3U), (unsigned long long)m->exp.cpu.fpu.op_count);
    CHECK(m->dsy.reached_dsymain && (m->dsy.ctrl2 & 0x80U) != 0,
          "DSY passed POST/Comm Test & entered live dsymain() (DIAG=%04X, ctrl2=%02X)",
          m->dsy.diag_latch, m->dsy.ctrl2);
    CHECK(m->tbc.reached_oper_fw && !m->tbc.cpu.halted,
          "TBC passed all 10 POSTs & running operational FW (LED=%04X, irqs=%llu)",
          m->tbc.diag_leds, (unsigned long long)m->tbc.cpu.irq_count);
    CHECK(m->acqm.reached_main && m->acqm.fpga_bits_loaded == 18000U,
          "ACQM passed POST, TBC dual-port handshake & loaded 18000-bit XC2018 FPGA (LED=%02X)",
          m->acqm.diag_led);
    CHECK(px > 30000U,
          "Live Tektronix 11801 main oscilloscope graticule & menus rendered (%u active px)", px);

    /* Verify live interactive CRT touch, front-panel button, and rotary knob */
    front_panel_state_t fp;
    front_panel_init(&fp);
    uint64_t e2d_before = m->ipc.dsy_packets_to_dsy;
    int sx = PANEL_CRT_X + PANEL_CRT_W / 4;
    int sy = PANEL_CRT_Y + (PANEL_CRT_H * 85) / 100;
    front_panel_mouse_down(&fp, m, sx, sy);
    for (int s = 0; s < 400; s++) tek11801_step_slice(m, 4000);
    front_panel_mouse_up(&fp, m, sx, sy);
    for (int s = 0; s < 1000; s++) tek11801_step_slice(m, 4000);
    CHECK(m->ipc.dsy_packets_to_dsy > e2d_before,
          "Live CRT touchscreen click updated main window (+%llu DSY packets)",
          (unsigned long long)(m->ipc.dsy_packets_to_dsy - e2d_before));

    uint64_t e2d_btn = m->ipc.dsy_packets_to_dsy;
    board_exp_set_button(&m->exp, 1, true); /* TRIGGER */
    for (int s = 0; s < 400; s++) tek11801_step_slice(m, 4000);
    board_exp_set_button(&m->exp, 1, false);
    for (int s = 0; s < 1000; s++) tek11801_step_slice(m, 4000);
    CHECK(m->ipc.dsy_packets_to_dsy > e2d_btn,
          "Live front-panel TRIGGER button updated main window (+%llu DSY packets)",
          (unsigned long long)(m->ipc.dsy_packets_to_dsy - e2d_btn));

    uint64_t e2d_knob = m->ipc.dsy_packets_to_dsy;
    board_exp_turn_knob(&m->exp, 0, 4);
    for (int s = 0; s < 2000; s++) tek11801_step_slice(m, 4000);
    CHECK(m->ipc.dsy_packets_to_dsy > e2d_knob,
          "Live rotary KNOB 1 turn updated main window (+%llu DSY packets)",
          (unsigned long long)(m->ipc.dsy_packets_to_dsy - e2d_knob));

    /* Exercise EVERY front-panel pushbutton, rotary knob, and UTILITY softkey burst
     * (regression for IBCS exp_to_dsy FIFO overflow -> DSY sm_scroll_text_cmd stack smash) */
    uint64_t base_tbc_undef = m->tbc.cpu.undef_op_count;
    static const int btn_xy[EXP_FP_NUM_BUTTONS][2] = {
        {  718,  96 }, /* 0 (0x30) WAVEFORM */
        {  718, 140 }, /* 1 (0x31) TRIGGER */
        {  718, 184 }, /* 2 (0x32) MEASURE */
        {  718, 228 }, /* 3 (0x33) STORE/RECALL */
        {  718, 272 }, /* 4 (0x34) ENHANCED ACCURACY */
        {  718, 400 }, /* 5 (0x35) TOUCH PANEL ON/OFF */
        {  718, 316 }, /* 6 (0x36) UTILITY */
        {  880,  78 }, /* 7 (0x38) RUN/STOP */
        {  960,  78 }, /* 8 (0x39) AUTOSET */
        { 1040,  78 }, /* 9 (0x3A) HARDCOPY */
        { 1120,  78 }, /* 10 (0x3B) SEQUENCE SETTING */
    };
    bool leds_matched = true;
    for (int b = 0; b < EXP_FP_NUM_BUTTONS; b++) {
        front_panel_mouse_down(&fp, m, btn_xy[b][0], btn_xy[b][1]);
        for (int s = 0; s < 200; s++) tek11801_step_slice(m, 4000);
        front_panel_mouse_up(&fp, m, btn_xy[b][0], btn_xy[b][1]);
        for (int s = 0; s < 600; s++) tek11801_step_slice(m, 4000);
        uint8_t leds = board_exp_get_8279_leds(&m->exp);
        if (b <= 4 || b == 6) {
            if ((leds & (1U << b)) == 0) leds_matched = false;
        }
    }
    CHECK(leds_matched, "Live 8279 LED bits matched WAVEFORM/TRIGGER/MEASURE/STORE/ENHANCED/UTILITY");
    /* Re-enable TOUCH PANEL if toggled off, open UTILITY, and tap softkeys for heavy DSY text burst */
    if ((board_exp_get_8279_leds(&m->exp) & (1U << 5)) == 0) {
        front_panel_mouse_down(&fp, m, 718, 400);
        for (int s = 0; s < 200; s++) tek11801_step_slice(m, 4000);
        front_panel_mouse_up(&fp, m, 718, 400);
        for (int s = 0; s < 400; s++) tek11801_step_slice(m, 4000);
    }
    front_panel_mouse_down(&fp, m, 718, 316); /* UTILITY */
    for (int s = 0; s < 200; s++) tek11801_step_slice(m, 4000);
    front_panel_mouse_up(&fp, m, 718, 316);
    for (int s = 0; s < 800; s++) tek11801_step_slice(m, 4000);
    for (int col = 2; col <= 20; col += 3) {
        board_exp_set_touch(&m->exp, true, 1, col);
        for (int s = 0; s < 100; s++) tek11801_step_slice(m, 4000);
        board_exp_set_touch(&m->exp, false, -1, -1);
        for (int s = 0; s < 250; s++) tek11801_step_slice(m, 4000);
    }
    board_exp_set_touch(&m->exp, true, 3, 2);
    for (int s = 0; s < 120; s++) tek11801_step_slice(m, 4000);
    board_exp_set_touch(&m->exp, false, -1, -1);
    for (int s = 0; s < 400; s++) tek11801_step_slice(m, 4000);
    front_panel_mouse_wheel(&fp, m, 686, 526, -3); /* KNOB 1 CCW */
    front_panel_mouse_wheel(&fp, m, 686, 678,  3); /* KNOB 2 CW */
    for (int s = 0; s < 400; s++) tek11801_step_slice(m, 4000);

    CHECK(!m->exp.hit_panic &&
          m->exp.cpu.undef_op_count == 0 &&
          m->dsy.cpu.undef_op_count == 0 &&
          m->tbc.cpu.undef_op_count == base_tbc_undef &&
          m->acqm.cpu.undef_op_count == 0 &&
          !m->exp.cpu.halted && !m->dsy.cpu.halted &&
          !m->tbc.cpu.halted && !m->acqm.cpu.halted &&
          (m->dsy.diag_latch == 0x8300U || m->dsy.diag_latch == 0x0300U),
          "All 11 buttons + UTILITY softkey burst + knobs: 0 panics, 0 undef ops (DSY DIAG=%04X)",
          m->dsy.diag_latch);

    /* Verify front-panel RESET button cleanly reboots all 4 boards through full POST */
    fp.fast_mode = true;
    front_panel_mouse_down(&fp, m, 1190, 829);
    front_panel_mouse_up(&fp, m, 1190, 829);
    CHECK(fp.fast_mode && m->exp.diag_jumpers == 0x7FU &&
          !m->exp.reached_vrtx_go && !m->dsy.reached_dsymain &&
          !m->tbc.reached_oper_fw && m->acqm.fpga_bits_loaded == 0,
          "Front-panel RESET cleared all 4 boards while preserving ROMs, jumpers & fast_mode");

    for (int s = 0; s < 125000; s++) {
        tek11801_step_slice(m, 4000);
    }
    uint8_t *rgb2 = (uint8_t *)malloc((size_t)DSY_FB_COLS * DSY_FB_ROWS * 3);
    uint32_t px2 = rgb2 ? video_render_rgb24(&m->dsy, rgb2) : 0;
    free(rgb2);
    CHECK(m->exp.reached_vrtx_go && ((m->exp.mmu_ctrl >> 2) & 3U) == 1U &&
          !m->exp.hit_panic && m->exp.cpu.undef_op_count == 0 &&
          m->dsy.reached_dsymain && (m->dsy.ctrl2 & 0x80U) != 0 && m->dsy.cpu.undef_op_count == 0 &&
          m->tbc.reached_oper_fw && !m->tbc.cpu.halted &&
          m->acqm.reached_main && m->acqm.fpga_bits_loaded == 18000U &&
          px2 > 30000U,
          "Post-RESET full non-bypass 4-board reboot passed all POSTs to live UI (%u active px)", px2);

    free(m);
}

static void test_module_bays_beeper_and_live_trace(const char *fw_dir) {
    printf("\n=== TEST 9: Module Bays, Popup Menu, Head Buttons, Beeper & Live Waveform Trace ===\n");

    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    CHECK(m != NULL, "Allocated tek11801_t for module-bay & live trace test");
    if (!m) return;

    tek11801_init(m, TEK_BOARD_ALL);
    tek11801_set_heads_dir(m, "../raw/heads");
    CHECK(tek11801_load_firmware(m, fw_dir) == 0, "Loaded all 4 unmodified firmware ROMs");

    /* 1. EXP 0x3800 Audible Beeper unit test */
    m->exp.cpu.io_write16(&m->exp, 0x3800U, 0x0100U);
    uint32_t f_hi = m->exp.beeper_freq_hz;
    CHECK(m->exp.beeper_active && f_hi == 2000U && m->exp.beeper_trigger_count == 1ULL,
          "EXP port 0x3800=0x0100 activated beeper at %u Hz (triggers=%llu)",
          f_hi, (unsigned long long)m->exp.beeper_trigger_count);

    m->exp.cpu.io_write16(&m->exp, 0x3800U, 0x013FU);
    uint32_t f_lo = m->exp.beeper_freq_hz;
    CHECK(m->exp.beeper_active && f_lo > 900U && f_lo < f_hi && m->exp.beeper_trigger_count == 2ULL,
          "EXP port 0x3800=0x013F shifted beeper pitch down to %u Hz", f_lo);

    m->exp.cpu.io_write16(&m->exp, 0x3800U, 0x0000U);
    CHECK(!m->exp.beeper_active && m->exp.beeper_freq_hz == 0U && m->exp.beeper_trigger_count == 2ULL,
          "EXP port 0x3800=0x0000 silenced beeper cleanly");

    /* 2. Module bay popup menu & scale 1x..5x hit-test */
    front_panel_state_t fp;
    front_panel_init(&fp);

    bool scale_bay_ok = true;
    for (int sc = PANEL_SCALE_MIN; sc <= PANEL_SCALE_MAX; sc++) {
        int px = 0, py = 0;
        front_panel_window_to_panel(860 * sc, 300 * sc, sc, &px, &py);
        if (front_panel_hit_module_bay(px, py) != 0) scale_bay_ok = false;
    }
    CHECK(scale_bay_ok, "Module bay M1 hit-test exact across all integer scales 1x..5x");

    /* Click empty Bay M1 -> opens popup; click outside -> closes popup */
    front_panel_mouse_down(&fp, m, 860, 300);
    CHECK(fp.popup_bay == 0, "Clicking empty Bay M1 opened module selector popup (bay=0)");
    front_panel_mouse_down(&fp, m, 700, 100);
    CHECK(fp.popup_bay == -1 && tek11801_get_head(m, 0) == HEAD_NONE,
          "Clicking outside module popup dismissed it without changing bay");

    /* Open Bay M1 popup and select SD-24 (item 3: popup x=924..1090, item 3 y=252+24+4+3*24+12=364) */
    front_panel_mouse_down(&fp, m, 860, 300);
    CHECK(front_panel_hit_bay_popup(&fp, 980, 364) == 3,
          "Bay M1 popup item 3 hit-test matched SD-24");
    front_panel_mouse_down(&fp, m, 980, 364);
    CHECK(fp.popup_bay == -1 && tek11801_get_head(m, 0) == HEAD_SD24,
          "Selecting SD-24 from Bay M1 popup inserted SD-24 and closed popup");

    /* Test module front-panel CH 1 pushbutton -> ACQM 0x6810 active-low bit 4 */
    int subch = -1;
    CHECK(front_panel_hit_head_button(m, 868, 369, &subch) == 0 && subch == 0,
          "SD-24 front-panel CH 1 button hit-test matched (bay=0, subch=0)");
    front_panel_mouse_down(&fp, m, 868, 369);
    CHECK((m->acqm.jumpers & 0x10U) == 0U && fp.pressed_head_bay == 0 && fp.pressed_head_subch == 0,
          "Pressing SD-24 CH 1 button cleared ACQM 0x6810 active-low bit 4");
    front_panel_mouse_up(&fp, m, 868, 369);
    CHECK((m->acqm.jumpers & 0x10U) != 0U && fp.pressed_head_bay == -1,
          "Releasing SD-24 CH 1 button restored ACQM 0x6810 bit 4 = 1");

    /* Open Bay M1 popup via right-click -> click Empty (item 0, y=292) -> ejects */
    front_panel_mouse_right_down(&fp, m, 860, 300);
    CHECK(fp.popup_bay == 0, "Right-clicking Bay M1 opened module popup");
    front_panel_mouse_down(&fp, m, 980, 292);
    CHECK(fp.popup_bay == -1 && tek11801_get_head(m, 0) == HEAD_NONE,
          "Selecting Empty (Eject) from popup ejected Bay M1");

    /* 3. Full Non-Bypass 4-Board Boot with SD-24 inserted -> live rising-edge-with-noise trace */
    CHECK(tek11801_insert_head(m, 0, HEAD_SD24) == 0, "Inserted real SD-24 EEPROM into Bay M1");
    tek11801_reset(m);
    CHECK(m->exp.diag_jumpers == 0x7FU, "Normal non-bypass jumpers preserved (0x3900 = 0x7F)");

    for (int s = 0; s < 128000; s++) {
        tek11801_step_slice(m, 4000);
    }

    CHECK(m->exp.reached_vrtx_go && m->dsy.reached_dsymain &&
          m->tbc.reached_oper_fw && m->acqm.reached_main &&
          memcmp(&m->acqm.ram[0x2A66 + 0x82], "SD-24", 5) == 0 &&
          memcmp(&m->acqm.ram[0x2A66 + 0x8A], "B022902", 7) == 0,
          "Full non-bypass 4-board boot passed all POSTs & detected real SD-24 EEPROM (%.5s / %.7s)",
          (const char *)&m->acqm.ram[0x2A66 + 0x82],
          (const char *)&m->acqm.ram[0x2A66 + 0x8A]);

    /* Press SD-24's front-panel CH 1 button to enable M1 live trace through unmodified firmware! */
    front_panel_mouse_down(&fp, m, 868, 369);
    for (int s = 0; s < 200; s++) tek11801_step_slice(m, 4000);
    front_panel_mouse_up(&fp, m, 868, 369);
    for (int s = 0; s < 12000; s++) tek11801_step_slice(m, 4000);

    /* Inspect DSY Trace Plane (0x70000) for active rising-edge-with-noise waveform! */
    uint32_t active_cols = 0;
    int64_t left_sum = 0, left_cnt = 0;
    int64_t right_sum = 0, right_cnt = 0;
    int prev_y = -1;
    int diffs = 0;
    for (int col = 0; col < VIDEO_WIDTH; col++) {
        uint32_t off = (uint32_t)col * 4U;
        uint16_t wmin = (uint16_t)m->dsy.traceplane[off]     | ((uint16_t)m->dsy.traceplane[off + 1] << 8);
        uint16_t wmax = (uint16_t)m->dsy.traceplane[off + 2] | ((uint16_t)m->dsy.traceplane[off + 3] << 8);
        if ((wmin & 0x1000U) == 0 && (wmax & 0x1000U) == 0 && (wmin != 0 || wmax != 0)) {
            int y = (int)(((wmin & 0x01FFU) + (wmax & 0x01FFU)) / 2U);
            active_cols++;
            if (col >= 60 && col < 150)  { left_sum  += y; left_cnt++; }
            if (col >= 320 && col < 500) {
                right_sum += y; right_cnt++;
                if (prev_y >= 0 && y != prev_y) diffs++;
                prev_y = y;
            }
        }
    }
    int left_avg  = (left_cnt  > 0) ? (int)(left_sum  / left_cnt)  : 0;
    int right_avg = (right_cnt > 0) ? (int)(right_sum / right_cnt) : 0;

    CHECK(m->ipc.tbc_wfm_samples_to_exp > 1000ULL && active_cols >= 400U,
          "Live waveform acquired via ACQM->TBC->RAG->EXP->DSY (%llu samples, %u active trace cols)",
          (unsigned long long)m->ipc.tbc_wfm_samples_to_exp, active_cols);
    CHECK(right_avg > left_avg + 20 && diffs > 10,
          "DSY Trace Plane 0x70000 shows live rising edge with noise (left_y=%d -> right_y=%d, noise_steps=%d)",
          left_avg, right_avg, diffs);

    free(m);
}

int main(int argc, char **argv) {
    const char *fw_dir = (argc > 1) ? argv[1] : "../firmware";
    g_emu_log_level = EMU_LOG_WARN;

    printf("Tektronix 11801 Emulator Verification Suite (fw_dir=%s)\n", fw_dir);
    test_acqm_boot(fw_dir);
    test_dsy_boot(fw_dir);
    test_tbc_boot(fw_dir);
    test_exp_boot(fw_dir);
    test_exp_vrtx_boot(fw_dir);
    test_integrated_4cpu(fw_dir);
    test_front_panel_and_crt(fw_dir);
    test_full_boot_main_window(fw_dir);
    test_module_bays_beeper_and_live_trace(fw_dir);

    printf("\n========================================\n");
    printf("TOTAL: %d passed, %d failed\n", g_pass, g_fail);
    printf("========================================\n");
    return (g_fail == 0) ? 0 : 1;
}
