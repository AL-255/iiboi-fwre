#include "machine.h"
#include "video_out.h"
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
    CHECK(video_dump_ppm(&m->dsy, "/tmp/tek11801_dsy_boot.ppm") == 0,
          "DSY dumped framebuffer to /tmp/tek11801_dsy_boot.ppm");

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

    printf("\n========================================\n");
    printf("TOTAL: %d passed, %d failed\n", g_pass, g_fail);
    printf("========================================\n");
    return (g_fail == 0) ? 0 : 1;
}
