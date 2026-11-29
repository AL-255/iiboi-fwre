#include "machine.h"
#include "emu_common.h"
#include <stdio.h>
#include <string.h>

void tek11801_init(tek11801_t *m, uint32_t enabled_boards) {
    memset(m, 0, sizeof(*m));
    m->enabled_boards = enabled_boards;
    snprintf(m->heads_dir, sizeof(m->heads_dir), "../raw/heads");
    ipc_bus_init(&m->ipc);

    board_exp_init(&m->exp, &m->ipc);
    board_dsy_init(&m->dsy, &m->ipc);
    board_tbc_init(&m->tbc, &m->ipc);
    board_acqm_init_bank(&m->acqm,  &m->ipc, 0);
    board_acqm_init_bank(&m->acqm2, &m->ipc, 1);
}

void tek11801_set_heads_dir(tek11801_t *m, const char *heads_dir) {
    if (!m || !heads_dir || !*heads_dir) return;
    snprintf(m->heads_dir, sizeof(m->heads_dir), "%s", heads_dir);
}

int tek11801_insert_head(tek11801_t *m, int bay, head_model_t model) {
    if (!m || bay < 0 || bay > 3) return -1;
    board_acqm_t *acqm = (bay < 2) ? &m->acqm : &m->acqm2;
    return board_acqm_insert_head(acqm, bay & 1, model, m->heads_dir);
}

head_model_t tek11801_get_head(const tek11801_t *m, int bay) {
    if (!m || bay < 0 || bay > 3) return HEAD_NONE;
    const board_acqm_t *acqm = (bay < 2) ? &m->acqm : &m->acqm2;
    return acqm->head_model[bay & 1];
}

head_model_t tek11801_cycle_head(tek11801_t *m, int bay) {
    if (!m || bay < 0 || bay > 3) return HEAD_NONE;
    head_model_t cur = tek11801_get_head(m, bay);
    head_model_t next = (head_model_t)(((int)cur + 1) % (int)HEAD_MODEL_COUNT);
    if (tek11801_insert_head(m, bay, next) != 0) {
        return cur;
    }
    return next;
}

void tek11801_set_head_button(tek11801_t *m, int bay, int subch, bool pressed) {
    if (!m || bay < 0 || bay > 3) return;
    board_acqm_t *acqm = (bay < 2) ? &m->acqm : &m->acqm2;
    board_acqm_set_head_button(acqm, bay & 1, subch, pressed);
}

bool tek11801_get_head_led(const tek11801_t *m, int bay, int subch) {
    if (!m || bay < 0 || bay > 3) return false;
    const board_acqm_t *acqm = (bay < 2) ? &m->acqm : &m->acqm2;
    return board_acqm_get_head_led(acqm, bay & 1, subch);
}

int tek11801_load_firmware(tek11801_t *m, const char *fw_dir) {
    char p0[512], p1[512];

    if (m->enabled_boards & TEK_BOARD_EXP) {
        snprintf(p0, sizeof(p0), "%s/exp_bank0_80286.bin", fw_dir);
        snprintf(p1, sizeof(p1), "%s/exp_bank1_80286.bin", fw_dir);
        if (board_exp_load_roms(&m->exp, p0, p1) != 0) return -1;
    }
    if (m->enabled_boards & TEK_BOARD_DSY) {
        snprintf(p0, sizeof(p0), "%s/dsy_80186.bin", fw_dir);
        if (board_dsy_load_rom(&m->dsy, p0) != 0) return -1;
    }
    if (m->enabled_boards & TEK_BOARD_TBC) {
        snprintf(p0, sizeof(p0), "%s/tbc_80186.bin", fw_dir);
        if (board_tbc_load_rom(&m->tbc, p0) != 0) return -1;
    }
    if (m->enabled_boards & TEK_BOARD_ACQM) {
        snprintf(p0, sizeof(p0), "%s/acqm_6809.bin", fw_dir);
        if (board_acqm_load_rom(&m->acqm, p0) != 0) return -1;
        if (board_acqm_load_rom(&m->acqm2, p0) != 0) return -1;
    }
    return 0;
}

void tek11801_reset(tek11801_t *m) {
    uint8_t *acqm_dpram0 = m->ipc.acqm_dpram[0];
    uint8_t *acqm_dpram1 = m->ipc.acqm_dpram[1];
    void    *acqm_ctx0   = m->ipc.acqm_ctx[0];
    void    *acqm_ctx1   = m->ipc.acqm_ctx[1];
    void   (*strobe_fn)(void *, double) = m->ipc.acqm_strobe_fn;
    uint8_t  *exp_wfm    = m->ipc.exp_wfm_ram;
    uint16_t *exp_wca    = m->ipc.exp_wca_regs;
    ipc_bus_init(&m->ipc);
    m->ipc.acqm_dpram[0] = acqm_dpram0;
    m->ipc.acqm_dpram[1] = acqm_dpram1;
    m->ipc.acqm_ctx[0]   = acqm_ctx0;
    m->ipc.acqm_ctx[1]   = acqm_ctx1;
    m->ipc.acqm_strobe_fn = strobe_fn;
    m->ipc.exp_wfm_ram   = exp_wfm;
    m->ipc.exp_wca_regs  = exp_wca;

    m->total_slices = 0;
    if (m->enabled_boards & TEK_BOARD_EXP)  board_exp_reset(&m->exp);
    if (m->enabled_boards & TEK_BOARD_DSY)  board_dsy_reset(&m->dsy);
    if (m->enabled_boards & TEK_BOARD_TBC)  board_tbc_reset(&m->tbc);
    if (m->enabled_boards & TEK_BOARD_ACQM) {
        board_acqm_reset(&m->acqm);
        board_acqm_reset(&m->acqm2);
    }
}

void tek11801_step_slice(tek11801_t *m, int x86_cycles_per_slice) {
    /* Clock ratios: EXP/DSY/TBC ~8-10 MHz, ACQM 6809 ~2 MHz (~1/4 x86 cycles) */
    int acqm_cycles = x86_cycles_per_slice / 4;
    if (acqm_cycles < 1) acqm_cycles = 1;

    if (m->enabled_boards & TEK_BOARD_EXP) {
        board_exp_step(&m->exp, x86_cycles_per_slice);
    }
    if (m->enabled_boards & TEK_BOARD_DSY) {
        board_dsy_step(&m->dsy, x86_cycles_per_slice);
    }
    if (m->enabled_boards & TEK_BOARD_TBC) {
        board_tbc_step(&m->tbc, x86_cycles_per_slice);
    }
    if (m->enabled_boards & TEK_BOARD_ACQM) {
        board_acqm_step(&m->acqm, acqm_cycles);
        board_acqm_step(&m->acqm2, acqm_cycles);
    }
    m->total_slices++;
}

void tek11801_print_status(const tek11801_t *m) {
    printf("=== Tektronix 11801 Multi-Processor Status (slices=%llu) ===\n",
           (unsigned long long)m->total_slices);
    if (m->enabled_boards & TEK_BOARD_EXP) {
        printf("  EXP  (80286+287): CS:IP=%04X:%04X MMU=%02X LED=%02X insns=%llu irqs=%llu fpu=%llu pit=%u vrtx=%d/%d\n",
               m->exp.cpu.sregs[X86_SEG_CS], m->exp.cpu.ip, m->exp.mmu_ctrl, m->exp.diag_led,
               (unsigned long long)m->exp.cpu.insn_count,
               (unsigned long long)m->exp.cpu.irq_count,
               (unsigned long long)m->exp.cpu.fpu.op_count,
               m->exp.pit_tick_count,
               m->exp.reached_vrtx_init ? 1 : 0,
               m->exp.reached_vrtx_go ? 1 : 0);
    }
    if (m->enabled_boards & TEK_BOARD_DSY) {
        printf("  DSY  (80186)    : CS:IP=%04X:%04X DIAG=%04X insns=%llu irqs=%llu vsync=%u c_post=%d main=%d\n",
               m->dsy.cpu.sregs[X86_SEG_CS], m->dsy.cpu.ip, m->dsy.diag_latch,
               (unsigned long long)m->dsy.cpu.insn_count,
               (unsigned long long)m->dsy.cpu.irq_count,
               m->dsy.vsync_count,
               m->dsy.reached_c_post ? 1 : 0,
               m->dsy.reached_dsymain ? 1 : 0);
    }
    if (m->enabled_boards & TEK_BOARD_TBC) {
        printf("  TBC  (80186)    : CS:IP=%04X:%04X LED=%04X insns=%llu irqs=%llu pcb_reloc=%d c_post=%d oper=%d\n",
               m->tbc.cpu.sregs[X86_SEG_CS], m->tbc.cpu.ip, m->tbc.diag_leds,
               (unsigned long long)m->tbc.cpu.insn_count,
               (unsigned long long)m->tbc.cpu.irq_count,
               m->tbc.pcb_relocated ? 1 : 0,
               m->tbc.reached_c_post ? 1 : 0,
               m->tbc.reached_oper_fw ? 1 : 0);
    }
    if (m->enabled_boards & TEK_BOARD_ACQM) {
        printf("  ACQM (MC6809)   : PC=%04X BANK=%d LED=%02X insns=%llu irqs=%llu rom_ok=%d ram_ok=%d main=%d fpga=%u\n",
               m->acqm.cpu.pc, (m->acqm.sys_ctrl_bank & 0x80) ? 1 : 0, m->acqm.diag_led,
               (unsigned long long)m->acqm.cpu.insn_count,
               (unsigned long long)m->acqm.cpu.irq_count,
               m->acqm.passed_rom_post ? 1 : 0,
               m->acqm.passed_ram_post ? 1 : 0,
               m->acqm.reached_main ? 1 : 0,
               m->acqm.fpga_bits_loaded);
    }
}
