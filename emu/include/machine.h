#ifndef TEK11801_MACHINE_H
#define TEK11801_MACHINE_H

#include <stdint.h>
#include <stdbool.h>
#include "ipc_bus.h"
#include "board_exp.h"
#include "board_dsy.h"
#include "board_tbc.h"
#include "board_acqm.h"

/* Board enable bitmask */
#define TEK_BOARD_EXP   (1U << 0)
#define TEK_BOARD_DSY   (1U << 1)
#define TEK_BOARD_TBC   (1U << 2)
#define TEK_BOARD_ACQM  (1U << 3)
#define TEK_BOARD_ALL   (TEK_BOARD_EXP | TEK_BOARD_DSY | TEK_BOARD_TBC | TEK_BOARD_ACQM)

typedef struct {
    ipc_bus_t    ipc;
    board_exp_t  exp;
    board_dsy_t  dsy;
    board_tbc_t  tbc;
    board_acqm_t acqm;       /* Mainframe Acq 1 (Bank 0 @ 0x20000: Bays M1/M2 = CH 1/2, CH 3/4) */
    board_acqm_t acqm2;      /* Mainframe Acq 2 (Bank 1 @ 0x24000: Bays M3/M4 = CH 5/6, CH 7/8) */
    char         heads_dir[512];
    uint32_t     enabled_boards;
    uint64_t     total_slices;
} tek11801_t;

void         tek11801_init(tek11801_t *m, uint32_t enabled_boards);
int          tek11801_load_firmware(tek11801_t *m, const char *fw_dir);
void         tek11801_set_heads_dir(tek11801_t *m, const char *heads_dir);
int          tek11801_insert_head(tek11801_t *m, int bay, head_model_t model);
head_model_t tek11801_get_head(const tek11801_t *m, int bay);
head_model_t tek11801_cycle_head(tek11801_t *m, int bay);
void         tek11801_set_head_button(tek11801_t *m, int bay, int subch, bool pressed);
bool         tek11801_get_head_led(const tek11801_t *m, int bay, int subch);
void         tek11801_reset(tek11801_t *m);
/* Advance all enabled CPUs in lockstep by one time slice (e.g. 2000 x86 cycles) */
void tek11801_step_slice(tek11801_t *m, int x86_cycles_per_slice);
void tek11801_print_status(const tek11801_t *m);

#endif /* TEK11801_MACHINE_H */
