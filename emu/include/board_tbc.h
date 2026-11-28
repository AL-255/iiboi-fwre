#ifndef TEK11801_BOARD_TBC_H
#define TEK11801_BOARD_TBC_H

#include <stdint.h>
#include <stdbool.h>
#include "cpu_x86.h"
#include "ipc_bus.h"

/* ============================================================================
 * Time Base Controller (TBC) Board — Intel 80186
 * Dual ROM: Lower (0xC0000..0xDFFFF Operational) + Upper (0xE0000..0xFFFFF Boot/Diag)
 * PCB relocated via RELREG=0x337F to Memory Space 0x37F00..0x37FFF
 * ============================================================================ */

#define TBC_SRAM_SIZE     (128 * 1024)  /* 0x00000..0x1FFFF */
#define TBC_RAM20_SIZE    (64 * 1024)   /* 0x20000..0x2FFFF (Bank0/1 + Pipeline/Corct) */
#define TBC_MCS_SIZE      (32 * 1024)   /* 0x38000..0x3FFFF (Exec FIFO + Aux) */
#define TBC_MCU_SHM_SIZE  (512 * 1024)  /* 0x40000..0xBFFFF (32 x 16 KiB MCU A-D banks) */
#define TBC_ROM_SIZE      (256 * 1024)  /* 0xC0000..0xFFFFF */

typedef struct {
    x86_cpu_t   cpu;
    i186_pcb_t  pcb;

    uint8_t     sram[TBC_SRAM_SIZE];
    uint8_t     ram20[TBC_RAM20_SIZE];
    uint8_t     mcs_ram[TBC_MCS_SIZE];
    uint8_t     mcu_shm[TBC_MCU_SHM_SIZE];
    uint8_t     rom[TBC_ROM_SIZE];
    bool        rom_loaded;

    /* PCS0 (0x30000..0x3007F): TBC Control / Strobe / Trigger / DAC / ADC / LEDs */
    uint16_t    pcs0[64];
    uint16_t    corct_table[256]; /* 256 x 12-bit ramp correction table */
    uint16_t    diag_leds;        /* 0x3001A */
    uint16_t    led_history[64];
    uint32_t    led_history_len;

    /* PCS4/PCS5 (0x30200..0x302FF): 34-bank MCU Shared-Memory Arbiter */
    uint16_t    arb_regs[128];

    /* Boot milestone tracking */
    bool        pcb_relocated;
    bool        reached_c_post;
    bool        reached_oper_fw;

    ipc_bus_t  *ipc;
} board_tbc_t;

void board_tbc_init(board_tbc_t *tbc, ipc_bus_t *ipc);
int  board_tbc_load_rom(board_tbc_t *tbc, const char *rom_path);
void board_tbc_reset(board_tbc_t *tbc);
int  board_tbc_step(board_tbc_t *tbc, int max_cycles);

#endif /* TEK11801_BOARD_TBC_H */
