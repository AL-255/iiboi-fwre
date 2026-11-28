/**
 * @file exec_tasks.c
 * @brief Tektronix 11801 Executive Processor — Bank 1 VRTX/86 Real-Time Tasks
 *        (T07 Executive Dispatcher, T16 Cursor/Readout Monitor, T17 Measurement
 *         Handler, T19 Waveform Scheduler, T20 Auto-Measurement Engine).
 *
 * Physical ROM Regions:
 *   Task T20 : 901B:0121 (phys 0x902D1, U620/U720) — Auto-Measurement Engine
 *   Task T07 : A4AB:00EF (phys 0xA4B9F, U612/U712) — Executive Command Dispatcher
 *   Task T17 : B4CD:0044 (phys 0xB4D14, U612/U712) — Measurement Msg/Scale Task
 *   Task T16 : B592:0112 (phys 0xB5A32, U612/U712) — Dual-Trace Cursor/Readout
 *   Task T19 : CAD3:00A8 (phys 0xCADD8, U600/U700) — Round-Robin Wfm Scheduler
 *
 * All five Bank 1 VRTX tasks are created at boot with MMU bank = 0x05
 * (RAM Bank 1, ROM Bank 1) from the EFDB task descriptor table in Common ROM.
 * They synchronize via VRTX/86 Rev. 3.04 semaphores (EFEB:04D7 / EFEB:0704),
 * startup barriers (EFEB:07A1), and inter-task IPC queues (F2EB:0000 / F2EB:029D).
 */

#include <stdint.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common ROM & Bank 1 Prototypes
 * ============================================================================ */
extern int16_t  vrtx_sem_pend(uint16_t sem_id, uint16_t wait);      /* EFEB:04D7 (F0387) */
extern void     vrtx_sem_post(uint16_t sem_id);                     /* EFEB:0704 (F05B4) */
extern void     vrtx_task_barrier(uint16_t barrier_id);             /* EFEB:07A1 (F0651) */
extern void     vrtx_task_yield(void);                              /* EFEB:060D */
extern void     vrtx_task_sleep(uint16_t ticks);                    /* EFEB:069E */
extern int16_t  ipc_recv(uint16_t qid, void *buf, ...);             /* F2EB:0000 (F2EB0) */
extern int16_t  ipc_send(uint16_t qid, const void *buf, ...);       /* F2EB:029D (F314D) */
extern uint16_t ipc_queue_create_a(uint8_t owner);                  /* F2EB:0549 (F33F9) */
extern uint16_t ipc_queue_create_b(uint8_t owner);                  /* F2EB:0575 (F3425) */
extern void     memcpy_words(void *dst, const void *src, uint16_t n); /* F7DE:0053 (F7E33) */
extern void     fpu_check_exception(void);                          /* F9CA:0011 (F9CB1) */
extern int16_t  setjmp_exec(void *env);                             /* F9B0:0000 (F9B00) */
extern void     fatal_trap(void);                                   /* FFFF:0005 (FFFF5) */

/* Cross-module Bank 1 prototypes */
extern void     wfm_router_subscribe(int16_t wfm_id, uint16_t qid, int16_t enable, int16_t mode); /* C7BF:0000 */
extern void     wfm_router_unsubscribe_all(int16_t wfm_id, uint16_t qid, int16_t mode); /* C7BF:06F7 */
extern void     wfm_router_publish(uint16_t src_id, uint16_t qid, uint16_t tag); /* C7BF:07EF */
extern void     wfm_router_init(void);                              /* C7BF:0EFE */
extern void     param_class28_get(uint16_t obj, uint16_t attr, void *out); /* A6B6:0000 */
extern void     param_class28_set(uint16_t obj, uint16_t attr, const void *in); /* A6B6:01D3 */
extern void     param_class35_get(uint16_t obj, uint16_t attr, void *out); /* A927:00BC */
extern void     param_class05_set(uint16_t obj, uint16_t attr, const void *in); /* 9CBA:0A91 */
extern void     param_class08_get(uint16_t obj, uint16_t attr, void *out); /* A1E9:0000 */
extern int16_t  param_class08_find_dep(uint16_t attr, const int16_t *wfm_id); /* A1E9:026A */
extern void     param_class12_set(uint16_t obj, uint16_t attr, const void *in); /* 822B:0134 */
extern void     param_class15_get(uint16_t obj, uint16_t attr, void *out); /* 828F:01EE */
extern void     param_class15_set(uint16_t obj, uint16_t attr, const void *in); /* 828F:0560 */
extern void     param_class15_get_desc(uint16_t meas_id, void *desc_out); /* 828F:09DA */
extern void     param_class23_set(uint16_t obj, uint16_t attr, const void *in); /* BC66:0111 */
extern void     param_class22_get(uint16_t obj, uint16_t attr, void *out); /* BB96:0000 */
extern double   fpu_fetch_scaled_sample(uint16_t src);              /* AC25:08CE */
extern void     meas_lookup_channel_tag(uint16_t meas_id, uint16_t idx, void *out); /* ADDA:1295 */

/* ============================================================================
 * 1. TASK T07 — Executive Command Dispatcher & Boot Subsystem Initializer
 *    Entry: A4AB:00EF (phys 0xA4B9F), Command Table: A4AB:0574 (365 entries)
 * ============================================================================ */
#define EXEC_MAX_CMD_ID         0x016CU /* 365 executive commands (0..364) */
#define EXEC_NO_QUEUE           (-0x1000) /* 0xF000 sentinel: no reply/sem */

typedef struct {
    int16_t  reply_queue;   /* +0x00: Destination IPC queue (or 0xF000 if none) */
    int16_t  done_sem;      /* +0x02: Completion semaphore ID (or 0xF000 if none) */
    uint16_t cmd_id;        /* +0x04: Executive command opcode (0 .. 0x16C) */
    uint16_t payload[29];   /* +0x06..+0x3F: Command-specific arguments */
} exec_cmd_msg_t;

typedef void (*exec_cmd_handler_t)(exec_cmd_msg_t *msg);

/* Far-pointer command dispatch table in ROM at A4AB:0574 (365 handlers) */
extern const exec_cmd_handler_t g_exec_cmd_vtable[EXEC_MAX_CMD_ID + 1U];

/* Executive dispatcher state (seg 0xA000 RAM) */
extern uint16_t g_exec_cur_cmd_id;      /* *puRam000a050e */
extern int16_t  g_exec_send_reply;      /* *piRam000a0512 */
extern uint16_t g_exec_cmd_queue;       /* *puRam000a0550 */
extern uint16_t g_exec_boot_done_flag;  /* *puRam000a0568 */
extern int16_t  g_exec_boot_count;      /* *piRam000a056c */
extern uint16_t g_exec_boot_barrier;    /* *puRam000a0570 */
extern uint8_t  g_exec_jmp_buf[32];     /* uRam000a0516.. */

/* A4AB:0000 (phys 0xA4AB0, calls=1) — Dispatch a single executive command */
void exec_dispatch_cmd(exec_cmd_msg_t *msg)
{
    uint16_t cmd_id = msg->cmd_id;

    g_exec_cur_cmd_id = cmd_id;
    g_exec_send_reply = 0;

    if (cmd_id > EXEC_MAX_CMD_ID) {
        fatal_trap();                   /* Unrecoverable invalid opcode */
    }

    /* Protected execution via setjmp so handlers can abort cleanly */
    if (setjmp_exec(g_exec_jmp_buf) == 0) {
        g_exec_cmd_vtable[cmd_id](msg);
    }

    /* Send 64-byte reply packet if handler requested one */
    if ((g_exec_send_reply != 0) && (msg->reply_queue != EXEC_NO_QUEUE)) {
        ipc_send((uint16_t)msg->reply_queue, &g_exec_cur_cmd_id, 0x40U, 0U);
    }

    /* Signal caller's completion semaphore if provided */
    if (msg->done_sem != EXEC_NO_QUEUE) {
        vrtx_sem_post((uint16_t)msg->done_sem);
    }
}

/* A4AB:02BF (phys 0xA4D6F, calls=5) — Suppress reply for current command */
void exec_suppress_reply(void)
{
    g_exec_send_reply = 0;
}

/* A4AB:0434 (phys 0xA4EE4, calls=1) — Allocate T07 Executive IPC Queue */
void exec_task_create_queue(void)
{
    g_exec_cmd_queue = ipc_queue_create_a(7U);
}

/* A4AB:047D (phys 0xA4F2D, calls=1) — Ordered Subsystem Boot Initializer */
extern void wfm_math_init(void);        /* 8B51:0000 */
extern void acq_ctrl_init(void);        /* B9D7:0000 */
extern void trig_ctrl_init(void);       /* B225:0000 */
extern void hw_fp_init(void);           /* F71D9 */
extern void meas_db_init(void);         /* A317:0074 */
extern void trace_mgr_init(void);       /* 8424:0000 */
extern void display_list_init(void);    /* 8579:05B1 */
extern void graticule_init(void);       /* 8537:017A */
extern void scale_table_init(void);     /* A55E:14D0 */
extern void meas_slots_init(void);      /* A317:1096 */
extern void cursor_mgr_init(void);      /* B788:10AA */
extern void readout_mgr_init(uint16_t enable); /* B8E8:0000 */
extern void cal_mgr_init(void);         /* C99A:09DA */
extern void ui_notify_ready(void *pkt); /* 86EC:0000 */
extern void sys_post_init_hook(void);   /* F74C0 */

void exec_subsystems_init(void)
{
    uint16_t notify_pkt[4];

    g_exec_boot_done_flag = 0U;

    /* 14-stage deterministic subsystem initialization sequence */
    wfm_math_init();
    acq_ctrl_init();
    trig_ctrl_init();
    hw_fp_init();
    meas_db_init();
    trace_mgr_init();
    display_list_init();
    graticule_init();
    scale_table_init();
    meas_slots_init();
    cursor_mgr_init();
    readout_mgr_init(1U);
    cal_mgr_init();

    g_exec_boot_count++;
    vrtx_task_barrier(g_exec_boot_barrier);

    notify_pkt[3] = 0U;
    ui_notify_ready(notify_pkt);
    sys_post_init_hook();
}

/* A4AB:00EF (phys 0xA4B9F) — VRTX Task T07 Main Entry Point */
extern int16_t nvram_config_is_valid(void); /* C129:0183 */
extern void    nvram_load_defaults(void);   /* C129:0000 */
extern void    ui_refresh_all_a(void);      /* 8B27:002B */
extern void    ui_refresh_all_b(void);      /* 8B27:00E9 */

void task_t07_exec_dispatcher(void)
{
    exec_cmd_msg_t msg;

    exec_subsystems_init();

    /* Restore persisted instrument setup from NVRAM or apply factory defaults */
    if (nvram_config_is_valid() == 1) {
        uint16_t restored = 1U;
        param_class28_set(0U, 0x15U, &restored);
    } else {
        nvram_load_defaults();
    }

    ui_refresh_all_a();
    ui_refresh_all_b();

    /* Infinite VRTX message loop */
    for (;;) {
        if (ipc_recv(g_exec_cmd_queue, &msg) == 1) {
            exec_dispatch_cmd(&msg);
        } else {
            vrtx_task_barrier(g_exec_boot_barrier);
        }
    }
}

/* ============================================================================
 * 2. TASK T16 — Dual-Trace Cursor & Readout Monitor
 *    Entry: B592:0112 (phys 0xB5A32), Control: B592:0A26 (start) / 0928 (stop)
 * ============================================================================ */
typedef struct {
    uint16_t mutex_sem;         /* *puRam000b1bee */
    uint16_t wake_sem;          /* *puRam000b1bea */
    uint16_t flags;             /* *puRam000b1bfa: bit0=active, bit1=running */
    uint16_t ch0_queue;         /* *puRam000b1bf2 */
    uint16_t ch1_queue;         /* *puRam000b1bf6 */
    int16_t  ch0_subscribed;    /* *piRam000b1bfe */
    int16_t  ch1_subscribed;    /* *piRam000b1c06 */
    uint16_t ch0_wfm_id;        /* *puRam000b1c26 */
    uint16_t ch0_mode;          /* *puRam000b1c2a */
    uint16_t ch1_wfm_id;        /* *puRam000b1c2e */
    uint16_t ch1_mode;          /* *puRam000b1c32 */
} cursor_monitor_t;

extern cursor_monitor_t g_cursor_mon;
extern int16_t cursor_resolve_wfm(uint16_t slot, uint16_t *wfm_out, uint16_t *mode_out); /* B592:00AC */

/* B592:0928 (phys 0xB6248, calls=2) — Stop cursor monitor & drain queues */
void cursor_monitor_stop(void)
{
    uint8_t  drain_buf[6];
    uint16_t inactive = 0U;

    vrtx_sem_pend(g_cursor_mon.mutex_sem, 1U);
    g_cursor_mon.flags &= (uint16_t)~0x0001U;

    if (g_cursor_mon.ch0_subscribed != 0) {
        wfm_router_subscribe((int16_t)g_cursor_mon.ch0_wfm_id,
                             g_cursor_mon.ch0_queue, 0, (int16_t)g_cursor_mon.ch0_mode);
        g_cursor_mon.ch0_subscribed = 0;
    }
    if (g_cursor_mon.ch1_subscribed != 0) {
        wfm_router_subscribe((int16_t)g_cursor_mon.ch1_wfm_id,
                             g_cursor_mon.ch1_queue, 0, (int16_t)g_cursor_mon.ch1_mode);
        g_cursor_mon.ch1_subscribed = 0;
    }

    while (ipc_recv(g_cursor_mon.ch0_queue, drain_buf) != 0) { /* drain */ }
    while (ipc_recv(g_cursor_mon.ch1_queue, drain_buf) != 0) { /* drain */ }

    param_class28_set(0U, 0x0DU, &inactive);
    vrtx_sem_post(g_cursor_mon.mutex_sem);
}

/* B592:0A26 (phys 0xB6346, calls=1) — Start cursor monitor on 1 or 2 traces */
void cursor_monitor_start(void)
{
    uint16_t active_slot = 0U;
    int16_t  paired_mode = 0;
    int16_t  second_slot = 0;
    uint16_t active_flag = 1U;
    int      need_wake;

    vrtx_sem_pend(g_cursor_mon.mutex_sem, 1U);
    g_cursor_mon.flags |= 0x0001U;
    need_wake = ((g_cursor_mon.flags & 0x0002U) == 0U);
    if (need_wake) {
        g_cursor_mon.flags |= 0x0002U;
    }

    param_class28_get(0U, 0x0BU, &active_slot);
    param_class35_get(active_slot, 0x12U, &paired_mode);
    param_class35_get(active_slot, 0x05U, &second_slot);

    if (g_cursor_mon.ch0_subscribed == 0) {
        if (cursor_resolve_wfm(active_slot, &g_cursor_mon.ch0_wfm_id, &g_cursor_mon.ch0_mode) == 0) {
            wfm_router_subscribe((int16_t)g_cursor_mon.ch0_wfm_id,
                                 g_cursor_mon.ch0_queue, 1, (int16_t)g_cursor_mon.ch0_mode);
            g_cursor_mon.ch0_subscribed = 1;
        }
    }

    if ((g_cursor_mon.ch1_subscribed == 0) && (paired_mode == 1) &&
        ((int16_t)active_slot != second_slot)) {
        if (cursor_resolve_wfm((uint16_t)second_slot, &g_cursor_mon.ch1_wfm_id, &g_cursor_mon.ch1_mode) == 0) {
            wfm_router_subscribe((int16_t)g_cursor_mon.ch1_wfm_id,
                                 g_cursor_mon.ch1_queue, 1, (int16_t)g_cursor_mon.ch1_mode);
            g_cursor_mon.ch1_subscribed = 1;
        }
    }

    param_class28_set(0U, 0x0DU, &active_flag);
    vrtx_sem_post(g_cursor_mon.mutex_sem);

    if (need_wake) {
        vrtx_sem_post(g_cursor_mon.wake_sem);
    }
}

/* ============================================================================
 * 3. TASK T17 — Interactive Measurement Scaling & Comparison Handler
 *    Entry: B4CD:0044 (phys 0xB4D14), Message Handler: B4CD:07EF (phys 0xB54BF)
 * ============================================================================ */
typedef struct {
    uint16_t reserved[2];
    uint16_t opcode;        /* +0x04: 0=scale FPU pair, 1=banked copy, 2=compare */
    uint8_t  cmp_char;      /* +0x05: '=' (0x3D) or '>' (0x3E) */
} meas_t17_msg_t;

/* B4CD:07EF (phys 0xB54BF, calls=2) — Handle T17 measurement request */
uint16_t meas_t17_handle_msg(meas_t17_msg_t *msg, char *out_buf,
                             uint16_t meas_id, float gain, float offset,
                             uint16_t mode, uint16_t ram_bank,
                             int16_t cmp_a, int16_t cmp_b)
{
    double val_lo, val_hi;

    switch (msg->opcode) {
    case 0U:
        /* Scale two 80287 FPU samples: y = x * gain + offset */
        val_lo = fpu_fetch_scaled_sample(0U) * (double)gain + (double)offset;
        val_hi = fpu_fetch_scaled_sample(1U) * (double)gain + (double)offset;
        param_class15_set(meas_id, 0x1CU, &val_lo);
        param_class15_set(meas_id, 0x1DU, &val_hi);
        param_class12_set(0x12FU, 5U, &val_lo);
        param_class12_set(0x130U, 5U, &val_hi);
        if (mode == 0x014CU) {
            /* Dual-cursor / histogram extended readout pair */
            param_class12_set(0x138U, 5U, &val_lo);
            param_class12_set(0x139U, 5U, &val_hi);
        }
        return 0U;

    case 1U:
        /* Copy banked measurement string and restore RAM bank */
        memcpy_words(out_buf, msg, 16U);
        switch_ram_bank(ram_bank);
        return (out_buf[0] != '\0') ? 1U : 0U;

    case 2U:
        /* Emit '=' or '>' limit-comparison indicator */
        msg->cmp_char = (cmp_b < cmp_a) ? '=' : '>';
        return 0U;

    default:
        return 0U;
    }
}

/* ============================================================================
 * 4. TASK T19 — Round-Robin Multi-Waveform Acquisition Scheduler
 *    Entry: CAD3:00A8 (phys 0xCADD8)
 *    Helpers: CAD3:0772 (remove), CAD3:0987 (advance), CAD3:0A22 (pause/resume)
 * ============================================================================ */
#define WFM_SCHED_MAX_SLOTS     8

typedef struct {
    int16_t  wfm_id;        /* +0x00: -1 if slot unused */
    int16_t  state;         /* +0x02: acquisition state */
    int16_t  aux_id;        /* +0x04: -1 if none */
    int16_t  dirty;         /* +0x06: 1 = needs immediate re-acquisition */
} wfm_sched_slot_t;

typedef struct {
    uint16_t         mutex_sem;     /* *puRam000c0b3c */
    uint16_t         sched_queue;   /* *puRam000c0b08 */
    int16_t          rr_cursor;     /* *piRam000c0b24: current round-robin idx */
    int16_t          last_index;    /* *piRam000c0b28: active_count - 1 (-1=empty) */
    uint16_t         all_paused;    /* *puRam000c0b2c: 1 if all active slots paused */
    int16_t          active_ids[WFM_SCHED_MAX_SLOTS];    /* puRam000c0b30 */
    int16_t          active_paused[WFM_SCHED_MAX_SLOTS]; /* puRam000c0b34 */
    wfm_sched_slot_t slots[WFM_SCHED_MAX_SLOTS];         /* iRam000c0b18 */
} wfm_scheduler_t;

extern wfm_scheduler_t g_wfm_sched;

/* CAD3:0088 (phys 0xCADB8, calls=1) — Allocate T19 scheduler IPC queue */
void wfm_sched_create_queue(void)
{
    g_wfm_sched.sched_queue = ipc_queue_create_b(19U);
}

/* CAD3:0772 (phys 0xCB4A2, calls=1) — Remove waveform from round-robin list */
void wfm_sched_remove(int16_t wfm_id)
{
    int16_t  i = 0;
    int16_t  dep_idx;
    int16_t  dep_state;
    uint16_t dep_wfm;
    uint16_t resync = 1U;

    vrtx_sem_pend(g_wfm_sched.mutex_sem, 1U);

    while ((i < g_wfm_sched.last_index) && (g_wfm_sched.active_ids[i] != wfm_id)) {
        i++;
    }

    if ((g_wfm_sched.last_index != -1) && (g_wfm_sched.active_ids[i] == wfm_id)) {
        /* Compact active arrays */
        while (i < g_wfm_sched.last_index) {
            g_wfm_sched.active_ids[i]    = g_wfm_sched.active_ids[i + 1];
            g_wfm_sched.active_paused[i] = g_wfm_sched.active_paused[i + 1];
            i++;
        }

        if (g_wfm_sched.last_index == g_wfm_sched.rr_cursor) {
            g_wfm_sched.rr_cursor = 0;
        }
        g_wfm_sched.last_index--;

        if (g_wfm_sched.last_index == -1) {
            g_wfm_sched.active_ids[0]    = -1;
            g_wfm_sched.active_paused[0] = 1;
            g_wfm_sched.all_paused       = 1U;
        }

        /* Unsubscribe any dependent math/derived waveforms (Class 8) */
        while ((dep_idx = param_class08_find_dep(7U, &wfm_id)) >= 0) {
            param_class08_get((uint16_t)dep_idx, 1U, &dep_state);
            if (dep_state == 0) {
                param_class08_get((uint16_t)dep_idx, 2U, &dep_wfm);
                wfm_router_subscribe((int16_t)dep_wfm, g_wfm_sched.sched_queue, 0, 1);
            }
        }

        wfm_router_unsubscribe_all(wfm_id, g_wfm_sched.sched_queue, 0);

        /* Reset slot descriptor */
        g_wfm_sched.slots[wfm_id].wfm_id = -1;
        g_wfm_sched.slots[wfm_id].state  = 0;
        g_wfm_sched.slots[wfm_id].aux_id = -1;
        g_wfm_sched.slots[wfm_id].dirty  = 0;

        /* Notify remaining active waveforms to re-synchronize (Class 5 attr 0x24) */
        for (i = 0; i <= g_wfm_sched.last_index; i++) {
            param_class05_set((uint16_t)g_wfm_sched.active_ids[i], 0x24U, &resync);
        }
    }

    vrtx_sem_post(g_wfm_sched.mutex_sem);
}

/* CAD3:0987 (phys 0xCB6B7, calls=2) — Advance round-robin cursor to next unpaused slot */
void wfm_sched_advance(void)
{
    vrtx_sem_pend(g_wfm_sched.mutex_sem, 1U);

    if (g_wfm_sched.last_index >= 0) {
        int16_t start = g_wfm_sched.rr_cursor;
        int16_t count = g_wfm_sched.last_index + 1;

        do {
            g_wfm_sched.rr_cursor = (int16_t)((g_wfm_sched.rr_cursor + 1) % count);
            if (g_wfm_sched.active_paused[g_wfm_sched.rr_cursor] != 1) {
                break;
            }
        } while (g_wfm_sched.rr_cursor != start);

        if ((g_wfm_sched.rr_cursor == start) &&
            (g_wfm_sched.active_paused[start] == 1)) {
            g_wfm_sched.all_paused = 1U;
        }
    }

    vrtx_sem_post(g_wfm_sched.mutex_sem);
}

/* CAD3:0A22 (phys 0xCB752, calls=1) — Pause or resume a waveform in the scheduler */
void wfm_sched_set_paused(int16_t wfm_id, int16_t paused)
{
    int16_t i = 0;

    vrtx_sem_pend(g_wfm_sched.mutex_sem, 1U);

    while ((i < g_wfm_sched.last_index) && (g_wfm_sched.active_ids[i] != wfm_id)) {
        i++;
    }

    if ((g_wfm_sched.last_index != -1) && (g_wfm_sched.active_ids[i] == wfm_id)) {
        g_wfm_sched.active_paused[i] = paused;
        if ((paused == 1) && (i == g_wfm_sched.rr_cursor)) {
            if (g_wfm_sched.last_index >= 0) {
                g_wfm_sched.rr_cursor =
                    (int16_t)((g_wfm_sched.rr_cursor + 1) % (g_wfm_sched.last_index + 1));
            }
        } else if (paused == 0) {
            g_wfm_sched.rr_cursor           = i;
            g_wfm_sched.slots[wfm_id].dirty = 1;
            g_wfm_sched.all_paused          = 0U;
        }
    }

    vrtx_sem_post(g_wfm_sched.mutex_sem);
}

/* ============================================================================
 * 5. TASK T20 — Automatic Measurement Engine & Readout Visibility Controller
 *    Entry: 901B:0121 (phys 0x902D1), Eval: 901B:0263, Visibility: 901B:067D
 * ============================================================================ */
typedef struct {
    int16_t  reserved0;
    int16_t  pending_publish;   /* +0x02 */
    int16_t  pad[5];
    int16_t  auto_readout_en;   /* +0x0E */
    int16_t  pad2[5];
    uint16_t active_meas_id;    /* +0x1A */
    int16_t  pad3[3];
    int16_t  publish_enabled;   /* +0x22 */
    int16_t  pad4;
    uint16_t cycle_dirty;       /* +0x26 */
} meas_engine_ctx_t;

extern meas_engine_ctx_t *g_meas_ctx;           /* *puRam0009087e */
extern uint16_t           g_meas_queue;         /* *puRam00090838 */
extern uint16_t           g_meas_pub_queue;     /* *puRam00090844 */
extern uint16_t           g_meas_mutex;         /* *puRam00090840 */

/* 901B:0000 (phys 0x901B0, calls=1) — Allocate T20 measurement IPC queue */
void meas_engine_create_queue(void)
{
    g_meas_queue = ipc_queue_create_a(20U);
}

/* 901B:067D (phys 0x9082D, calls=2) — Update Display Readout Visibility Flags */
extern void meas_type_lookup(int16_t type_id, void **meta_out);     /* 8189:00BE */
extern void meas_slot_get_type(uint16_t meas_id, int16_t slot, int16_t *out); /* 8112:0197 */

void meas_update_readout_visibility(int16_t visible)
{
    uint16_t vis_flag = (visible == 1) ? 1U : 0U;
    int16_t  meas_type = 0;
    int16_t  slot_idx;

    if (g_meas_ctx->auto_readout_en == 1) {
        param_class15_get(g_meas_ctx->active_meas_id, 0x14U, &meas_type);

        /* Enable/disable measurement readout fields (0x1B..0x1F) via Class 23 */
        param_class23_set(0x1BU, 3U, &vis_flag);
        if (meas_type == 0x014CU) {
            param_class23_set(0x1EU, 3U, &vis_flag);
            param_class23_set(0x1FU, 3U, &vis_flag);
        } else {
            param_class23_set(0x1CU, 3U, &vis_flag);
            param_class23_set(0x1DU, 3U, &vis_flag);
        }
    }

    /* Update up to 6 auxiliary measurement readout slots */
    for (slot_idx = 0; slot_idx < 6; slot_idx++) {
        int16_t slot_meas_type = -1;
        meas_slot_get_type(g_meas_ctx->active_meas_id, slot_idx, &slot_meas_type);
        if (slot_meas_type != -1) {
            void *meta = NULL;
            meas_type_lookup(slot_meas_type, &meta);
            if (meta != NULL) {
                int16_t readout_id = ((const int16_t *)meta)[0x0D]; /* +0x1A */
                if (readout_id != -1) {
                    param_class23_set((uint16_t)readout_id, 3U, &vis_flag);
                }
            }
        }
    }
}

/* ==================== FULL-COVERAGE BANK 1 DECOMPILATION ==================== */
#include "bank1_internal.h"

/* ============================================================================
 * 901B:0024 (phys 0x901D4..0x901F3, size=32B)
 * Task T20 auto-measurement & visibility engine: set_state
 * ============================================================================ */
uint16_t meas_t20_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x31U, 0x1U);
    mem_wr16(0x1EE2U, 0x0004U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 901B:0044 (phys 0x901F4..0x9021C, size=41B)
 * Task T20 auto-measurement & visibility engine: eval
 * ============================================================================ */
uint16_t meas_t20_eval(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x32U, 0x1U);
    mem_wr16(0x1EE2U, 0x0002U, (uint16_t)(acc));
    acc = rom_vrtx_sem_post(1U, acc);
    return acc;
}

/* ============================================================================
 * 901B:006D (phys 0x9021D..0x90240, size=36B)
 * Task T20 auto-measurement & visibility engine: set_state
 * ============================================================================ */
uint16_t meas_t20_set_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x33U, 0x1U, 0x6U);
    mem_wr16(0x1EE2U, 0x0006U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 901B:0091 (phys 0x90241..0x90264, size=36B)
 * Task T20 auto-measurement & visibility engine: set_state
 * ============================================================================ */
uint16_t meas_t20_set_state_3(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x34U, 0x1U, 0x6U);
    mem_wr16(0x1EE2U, 0x0008U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 901B:00B5 (phys 0x90265..0x90288, size=36B)
 * Task T20 auto-measurement & visibility engine: set_state
 * ============================================================================ */
uint16_t meas_t20_set_state_4(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x35U, 0x18U, 0xEU);
    mem_wr16(0x1EE2U, 0x000AU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 901B:00D9 (phys 0x90289..0x902AC, size=36B)
 * Task T20 auto-measurement & visibility engine: set_state
 * ============================================================================ */
uint16_t meas_t20_set_state_5(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x36U, 0x18U, 0xEU);
    mem_wr16(0x1EE2U, 0x000CU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 901B:00FD (phys 0x902AD..0x902D0, size=36B)
 * Task T20 auto-measurement & visibility engine: set_state
 * ============================================================================ */
uint16_t meas_t20_set_state_6(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x48U, 0x5U, 0xEU);
    mem_wr16(0x1EE2U, 0x000EU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * 901B:0121 (phys 0x902D1..0x9040C, size=316B)
 * VRTX Task T20 background auto-measurement and readout visibility loop
 * ============================================================================ */
uint16_t task_t20_meas_engine(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x901BU, ext_seg = 0x901BU;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cur_val; (void)limit_val; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    attr_val = (uint16_t)(0x1U);
    mem_wr16(0x1897U, 0x048AU, (uint16_t)((mem_rd16(0x1897U, 0x048AU)) + 1U));
    acc = rom_vrtx_task_barrier(1U, mem_rd16(0x1897U, 0x048CU));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x901BU, (uint16_t)(0x866)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x901BU, (uint16_t)(0x866))) - mem_fpu_rd64_bits(mem_rd64(0x901BU, (uint16_t)(0x86e))));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0x901BU, (uint16_t)(0x864)));
    fp_acc = ((double)(int16_t)(mem_rd16(0x901BU, (uint16_t)(0x864))) / fp_val);
    dst_reg = (uint16_t)(0x0010U);
    data_seg = 0x1EE2U;
    mem_fpu_wr64(0x1EE2U, 0x0010U, (fp_acc));
    acc = meas_core_process_2();
    tmp_val = (uint16_t)(0x5EU);
    acc = (uint16_t)(mem_rd16(0x1EE2U, 0x000AU));
    cur_val = (uint16_t)(acc);
    slot_idx = (uint16_t)(0x18U);
    status = (uint16_t)(0x0U);
    step_cnt = (uint16_t)(0x6AU);
    limit_val = (uint16_t)(0x1U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2822U, 0x0000U), 0x1U);
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 8, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    acc = call_bank1_api(0xAC25U, 0x0870U, frame_bp - 0xc, 0x1130U, 0U, 0U); /* meas_ipc_notify */
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2822U, 0x0000U));
    acc = wfm_hist_fpu_calc();
    mem_wr16(0x1EE2U, 0x0018U, (uint16_t)(0x0U));
L_01d8:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0246; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    if ((acc) == (0xFFFFU)) { goto L_0235; }
    acc = wfm_stat_fpu_calc(acc);
    acc = acq_ext_get_state();
    acc = meas_t20_coord();
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0235; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26))) != (0x0U)) { goto L_0235; }
    acc = call_bank1_api(0x901BU, 0x067DU, attr_val, 0U, 0U, 0U); /* meas_update_readout_visibility */
L_0235:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    goto L_01d8;
L_0246:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    acc = rom_vrtx_task_yield(0U);
    goto L_01d8;
    return acc;
}

/* ============================================================================
 * 901B:0263 (phys 0x90413..0x9082C, size=1050B)
 * Task T20 auto-measurement & visibility engine: coord
 * ============================================================================ */
uint16_t meas_t20_coord(void)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0x901BU, ext_seg = 0x901BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_idx; (void)err_code; (void)mode_val;
    err_code = (uint16_t)(0x0U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = meas_desc_get_record(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), frame_bp - 0x86, 0x1130U);
    acc = (uint16_t)(frame_bp - 0x86);
    data_reg = (uint16_t)(0x1130U);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(data_reg);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3a)));
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0319; }
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    if ((acc) == (0x1U)) { goto L_02ba; }
    goto L_0677;
L_02ba:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x0006U), mem_rd16(0x901BU, (uint16_t)(0x882)), mem_rd16(0x901BU, (uint16_t)(0x884)), 0x6U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_02e1; }
    goto L_0677;
L_02e1:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = meas_lookup_channel_tag_impl(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)), 0U, frame_bp - 0x18, 0x1130U, frame_bp - 0x16, 0x1130U);
    acc = call_bank1_api(0xC7BFU, 0x07EFU, attr_val, mem_rd16(0x1EE2U, 0x0006U), step_cnt, 0U); /* wfm_router_publish */
    goto L_0677;
L_0319:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 0x26), (uint16_t)(acc));
    range_lo = (uint16_t)(acc);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a)));
    cur_val = (uint16_t)(acc);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x38)));
    if ((acc) == (0x1U)) { goto L_033f; }
    goto L_0416;
L_033f:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3c)));
    if ((acc) != (0x2U)) { goto L_034a; }
    status = (uint16_t)((status) - 1U);
L_034a:;
    slot_idx = (uint16_t)(0x0U);
L_034f:;
    acc = (uint16_t)(slot_idx);
    if ((int16_t)(acc) >= (int16_t)(status)) { goto L_03d1; }
    acc = wfm_pulse_get_state(frame_bp - 0x14, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_036d; }
L_0368:;
    slot_idx = (uint16_t)((slot_idx) - 1U);
    goto L_0399;
L_036d:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8a) + 2U));
    acc = (uint16_t)(tmp_val);
    if ((acc) != (mem_rd16(data_seg, (uint16_t)(dst_reg + 2)))) { goto L_0368; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    tmp_val = (uint16_t)(acc);
    range_hi = (uint16_t)(0x1U);
    acc = wfm_pulse_coord(frame_bp - 0x14, 0x1130U, range_hi);
    range_lo = (uint16_t)((range_lo) | (acc));
L_0399:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26)));
    if ((acc) == (0x1U)) { goto L_03d1; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_034f;
L_03d1:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26))) == (0x0U)) { goto L_03e2; }
    goto L_065d;
L_03e2:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) != (0xFFFFU)) { goto L_03f1; }
    goto L_065d;
L_03f1:;
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x40))) != (0x0U)) { goto L_0408; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x1a))) != (0x0U)) { goto L_0408; }
    acc = wfm_pulse_process(cur_val);
L_0408:;
    acc = wfm_pulse_fpu_scale_7(cur_val);
    goto L_065d;
L_0416:;
    acc = param_meas_global_set(0U, 0x1U, frame_bp - 0x90, 0x1130U);
    acc = param_meas_global_set(0U, 0x2U, frame_bp - 0x90, 0x1130U);
L_0440:;
    slot_idx = (uint16_t)(0x12CU);
L_0445:;
    if ((int16_t)(slot_idx) <= (int16_t)(0x14CU)) { goto L_044f; }
    goto L_059e;
L_044f:;
    acc = meas_val_eval(slot_idx, frame_bp - 0x1c, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) > (int16_t)(0x0U)) { goto L_046b; }
    goto L_0566;
L_046b:;
    acc = meas_type_eval(slot_idx, frame_bp - 0x20, 0x1130U);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x20)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x20) + 2U));
    acc = call_far_rom(0x901BU, (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 4))), acc, 0U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_04d7; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) != (0x0U)) { goto L_04d7; }
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x0008U), mem_rd16(0x901BU, (uint16_t)(0x886)), mem_rd16(0x901BU, (uint16_t)(0x888)), 0x6U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_04d7; }
    err_code = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, 0x2U, frame_bp - 0x90, 0x1130U);
L_04d7:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    if ((acc) != (0x1U)) { goto L_0566; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 2))) != (0x0U)) { goto L_0566; }
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24))) == (0x0U)) { goto L_0503; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_0566; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x1U)) { goto L_0566; }
L_0503:;
    acc = rom_ipc_recv(5U, mem_rd16(0x1EE2U, 0x0006U), mem_rd16(0x901BU, (uint16_t)(0x882)), mem_rd16(0x901BU, (uint16_t)(0x884)), 0x6U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0566; }
    err_code = (uint16_t)(0x1U);
    acc = param_meas_global_set(0U, 0x1U, frame_bp - 0x90, 0x1130U);
    acc = wfm_stat_fpu_calc(0xFFFFU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) != (0xFFFFU)) { goto L_055d; }
    goto L_0440;
L_055d:;
    range_lo = (uint16_t)(0x1U);
    goto L_0440;
L_0566:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x1EE2U, 0x0002U));
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x1EE2U, 0x0002U), 0x1U);
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26)));
    if ((acc) == (0x1U)) { goto L_059e; }
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_0445;
L_059e:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x22)));
    if ((acc) != (0x1U)) { goto L_05f0; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) != (0x1U)) { goto L_05f0; }
    acc = meas_lookup_channel_tag_impl(cur_val, 0U, frame_bp - 0x18, 0x1130U, frame_bp - 0x16, 0x1130U);
    acc = call_bank1_api(0xC7BFU, 0x07EFU, attr_val, mem_rd16(0x1EE2U, 0x0006U), step_cnt, 0U); /* wfm_router_publish */
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
L_05f0:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x24)));
    if ((acc) != (0x1U)) { goto L_0643; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x1U)) { goto L_0643; }
    acc = meas_lookup_channel_tag_impl(cur_val, 0x1U, frame_bp - 0x18, 0x1130U, frame_bp - 0x16, 0x1130U);
    acc = call_bank1_api(0xC7BFU, 0x07EFU, attr_val, mem_rd16(0x1EE2U, 0x0008U), step_cnt, 0U); /* wfm_router_publish */
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
L_0643:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x8a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x8a) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4)));
    if ((acc) != (0x2U)) { goto L_065d; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x3e)));
    if ((acc) == (0xFFFFU)) { goto L_065d; }
    range_lo = (uint16_t)(0x1U);
L_065d:;
    dst_reg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(src_reg)));
    data_seg = mem_rd16(ext_seg, (uint16_t)((src_reg) + 2U));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x26))) != (0x0U)) { goto L_0677; }
    if ((range_lo) != (0x1U)) { goto L_0677; }
    acc = wfm_hist_process();
L_0677:;
    return acc;
}

/* ============================================================================
 * A4AB:009F (phys 0xA4B4F..0xA4B9E, size=80B)
 * Executive command opcode 335 handler: Task T07 executive command dispatcher (eval)
 * ============================================================================ */
uint16_t exec_cmd_335_exec_disp_eval(uint16_t msg_off, uint16_t msg_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xA4ABU;
    (void)msg_off; (void)msg_seg; (void)data_reg;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 6)));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xA4ABU, (uint16_t)(0x51e))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xA4ABU, (uint16_t)(0x51a))));
    data_seg = (uint16_t)(mem_rd16(0xA4ABU, (uint16_t)(0x51c)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(acc));
    status = (uint16_t)(acc);
    if ((uint16_t)(status) < (uint16_t)(0x16DU)) { goto L_00d4; }
    acc = rom_fatal_trap(1U, acc);
L_00d4:;
    base_reg = (uint16_t)(status);
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(((uint16_t)(base_reg) << ((0x1U) & 15U)));
    acc = call_far_rom(0xA4ABU, (uint16_t)(mem_rd16(0xA4ABU, (uint16_t)(base_reg + 0x574))), acc, 0U);
    return acc;
}

/* ============================================================================
 * A4AB:0273 (phys 0xA4D23..0xA4D6E, size=76B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval(void)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U;
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0034U));
    cnt_reg = (uint16_t)(0x18U);
L_0286:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    data_reg = (uint16_t)(rot16(data_reg, (uint8_t)(0x1U)));
    if (--cnt_reg != 0U) { goto L_0286; }
    slot_idx = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x001AU));
    cnt_reg = (uint16_t)(0x10U);
L_029d:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    data_reg = (uint16_t)(rot16(data_reg, (uint8_t)(0x1U)));
    if (--cnt_reg != 0U) { goto L_029d; }
    base_reg = (uint16_t)(acc);
    cnt_reg = (uint16_t)(data_reg);
    acc = (uint16_t)(mem_rd16(0x264BU, 0x0032U));
    acc = (uint16_t)((acc) | (base_reg));
    data_reg = (uint16_t)((data_reg) | (cnt_reg));
    acc = (uint16_t)((acc) | (slot_idx));
    data_reg = (uint16_t)((data_reg) | (status));
    return acc;
}

/* ============================================================================
 * A4AB:02D1 (phys 0xA4D81..0xA4DA9, size=41B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x2U, 0xAU, 0x22U);
    mem_wr16(0x264BU, 0x0002U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:02FA (phys 0xA4DAA..0xA4DD2, size=41B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval_3(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x3U, 0x2U, 0x22U);
    mem_wr16(0x264BU, 0x0004U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:0323 (phys 0xA4DD3..0xA4DFB, size=41B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval_4(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x4U, 0x2U, 0x22U);
    mem_wr16(0x264BU, 0x0006U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:034C (phys 0xA4DFC..0xA4E24, size=41B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval_5(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x5U, 0x2U, 0x22U);
    mem_wr16(0x264BU, 0x0008U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:0375 (phys 0xA4E25..0xA4E4D, size=41B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval_6(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x6U, 0x8U, 0x22U);
    mem_wr16(0x264BU, 0x000AU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:039E (phys 0xA4E4E..0xA4E76, size=41B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval_7(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x9U, 0x2U, 0x22U);
    mem_wr16(0x264BU, 0x000CU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:03C7 (phys 0xA4E77..0xA4E9F, size=41B)
 * Task T07 executive command dispatcher: eval
 * ============================================================================ */
uint16_t exec_disp_eval_8(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x4BU, 0x2U, 0x22U);
    mem_wr16(0x264BU, 0x000EU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:03F0 (phys 0xA4EA0..0xA4EC3, size=36B)
 * Task T07 executive command dispatcher: set_state
 * ============================================================================ */
uint16_t exec_disp_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0xAU, 0x2U, 0x46U);
    mem_wr16(0x264BU, 0x0010U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:0414 (phys 0xA4EC4..0xA4EE3, size=32B)
 * Task T07 executive command dispatcher: set_state
 * ============================================================================ */
uint16_t exec_disp_set_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0xDU, 0x1U);
    mem_wr16(0x1897U, 0x048EU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * A4AB:045D (phys 0xA4F0D..0xA4F2C, size=32B)
 * Task T07 executive command dispatcher: set_state
 * ============================================================================ */
uint16_t exec_disp_set_state_3(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x4FU, 0x1U);
    mem_wr16(0x264BU, 0x0018U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B4CD:0000 (phys 0xB4CD0..0xB4CF3, size=36B)
 * Task T17 measurement calculation engine: set_state
 * ============================================================================ */
uint16_t meas_t17_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x3CU, 0x1U, 0x18U);
    mem_wr16(0x26BDU, 0x0000U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B4CD:0024 (phys 0xB4CF4..0xB4D13, size=32B)
 * Task T17 measurement calculation engine: set_state
 * ============================================================================ */
uint16_t meas_t17_set_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x3DU, 0x1U);
    mem_wr16(0x26BDU, 0x0002U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B4CD:0044 (phys 0xB4D14..0xB5410, size=1789B)
 * VRTX Task T17 80287 FPU measurement calculation engine loop
 * ============================================================================ */
uint16_t task_t17_meas_calc(void)
{
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t field_a = 0U;
    uint16_t field_b = 0U;
    uint16_t flags = 0U;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t state_a = 0U;
    uint16_t state_b = 0U;
    uint16_t state_c = 0U;
    uint16_t state_d = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB4CDU, ext_seg = 0xB4CDU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)buf_len; (void)chk_val; (void)col_idx; (void)dst_idx; (void)field_a; (void)flags; (void)hdr_word; (void)mask_bits; (void)rec_off; (void)state_a; (void)state_b; (void)state_c; (void)state_d; (void)status; (void)tag_val; (void)fp_acc; (void)fp_tmp;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x26BDU, 0x0002U));
    mem_wr16(0x1897U, 0x048AU, (uint16_t)((mem_rd16(0x1897U, 0x048AU)) + 1U));
    acc = rom_vrtx_task_barrier(1U, mem_rd16(0x1897U, 0x048CU));
    flags = (uint16_t)(0x1U);
    rec_off = (uint16_t)(0x0U);
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26C3U, 0x0000U, (uint16_t)(acc));
    tmp_val = (uint16_t)(acc);
    display_sync_state();
    acc = (uint16_t)(mem_rd16(0x26BDU, 0x0000U));
    field_a = (uint16_t)(acc);
    state_d = (uint16_t)(0xF004U);
    state_c = (uint16_t)(0x11U);
    state_b = (uint16_t)(0xFEU);
    state_a = (uint16_t)(0x2U);
    base_reg = (uint16_t)(0x0000U);
    ext_seg = 0x26BDU;
    dst_reg = (uint16_t)(0x0004U);
    data_seg = 0x26BDU;
    acc = (uint16_t)(mem_rd16(0x26BDU, 0x0000U));
    mem_wr16(0x26BDU, 0x0004U, (uint16_t)(acc));
    mem_wr16(0x26BDU, 0x0006U, (uint16_t)(0xF004U));
    mem_wr16(0x26BDU, 0x0008U, (uint16_t)(0x7U));
    acc = (uint16_t)(mem_rd16(0x26C3U, 0x0000U));
    if ((acc) == (tmp_val)) { goto L_00e5; }
    tmp_val = (uint16_t)(acc);
    display_sync_state();
L_00e5:;
    acc = rom_ipc_recv(5U, mem_rd16(0x26BDU, 0x0000U), frame_bp - 0x22, 0x1130U, 0x18U, 0U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_0113; }
    acc = call_bank1_api(0xB4CDU, 0x07EFU, frame_bp - 0x22, 0x1130U, 0U, 0U); /* meas_t17_handle_msg */
    goto L_00e5;
L_0113:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x26BDU, 0x0002U), 0x1U);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x264BU, 0x0018U), 0U);
    if ((acc) != (0x1U)) { goto L_016d; }
    acc = param_timebase_get(0U, 0xDU, frame_bp - 0x152, 0x1130U);
    if ((field_b) != (0x2U)) { goto L_015e; }
    acc = scale_eng_ipc_send();
L_015e:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x264BU, 0x0018U));
L_016d:;
    acc = (uint16_t)(mem_rd16(0x26FEU, 0x0000U));
    status = (uint16_t)(acc);
    acc = acq_disp_eval_2(0x3U, frame_bp - 0x24, 0x1130U, frame_bp - 2, 0x1130U);
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0196; }
L_0196:;
    slot_idx = (uint16_t)(0x1U);
    acc = (uint16_t)(src_reg);
    if ((uint16_t)(acc) <= (uint16_t)(0x43U)) { goto L_01a5; }
    goto L_066d;
L_01a5:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0236;
    case 1U: goto L_024b;
    case 2U: goto L_026c;
    case 3U: goto L_0277;
    case 4U: goto L_0282;
    case 5U: goto L_02a3;
    case 6U: goto L_02ae;
    case 7U: goto L_02b9;
    case 8U: goto L_02d1;
    case 9U: goto L_02dd;
    case 10U: goto L_02e9;
    case 11U: goto L_02f5;
    case 12U: goto L_0301;
    case 13U: goto L_030d;
    case 14U: goto L_0319;
    case 15U: goto L_0325;
    case 16U: goto L_0331;
    case 17U: goto L_033d;
    case 18U: goto L_0349;
    case 19U: goto L_0355;
    case 20U: goto L_036d;
    case 21U: goto L_066d;
    case 22U: goto L_0361;
    case 23U: goto L_039d;
    case 24U: goto L_0379;
    case 25U: goto L_0385;
    case 26U: goto L_0391;
    case 27U: goto L_03a9;
    case 28U: goto L_03b5;
    case 29U: goto L_03c1;
    case 30U: goto L_03b5;
    case 31U: goto L_03c1;
    case 32U: goto L_03de;
    case 33U: goto L_03eb;
    case 34U: goto L_03f8;
    case 35U: goto L_03cd;
    case 36U: goto L_0507;
    case 37U: goto L_0599;
    case 38U: goto L_0523;
    case 39U: goto L_0551;
    case 40U: goto L_0575;
    case 41U: goto L_05a8;
    case 42U: goto L_05cd;
    case 43U: goto L_0601;
    case 44U: goto L_0507;
    case 45U: goto L_0599;
    case 46U: goto L_060f;
    case 47U: goto L_047b;
    case 48U: goto L_0489;
    case 49U: goto L_0497;
    case 50U: goto L_04a5;
    case 51U: goto L_04b6;
    case 52U: goto L_04c1;
    case 53U: goto L_0256;
    case 54U: goto L_0261;
    case 55U: goto L_028d;
    case 56U: goto L_0298;
    case 57U: goto L_02c5;
    case 58U: goto L_04cf;
    case 59U: goto L_0405;
    case 60U: goto L_0421;
    case 61U: goto L_0439;
    case 62U: goto L_04dd;
    case 63U: goto L_04ee;
    case 64U: goto L_04f9;
    case 65U: goto L_0451;
    case 66U: goto L_045f;
    case 67U: goto L_046d;
    default: break;
    }
L_0236:;
    acc = (uint16_t)(0x12CU);
L_023f:;
    acc = wfm_fault_str_dispatch(acc, 0U, 0U);
L_0245:;
    goto L_0672;
L_024b:;
    acc = (uint16_t)(0x12DU);
    goto L_023f;
L_0256:;
    acc = (uint16_t)(0x13AU);
    goto L_023f;
L_0261:;
    acc = (uint16_t)(0x13BU);
    goto L_023f;
L_026c:;
    acc = (uint16_t)(0x12EU);
    goto L_023f;
L_0277:;
    acc = (uint16_t)(0x12FU);
    goto L_023f;
L_0282:;
    acc = (uint16_t)(0x130U);
    goto L_023f;
L_028d:;
    acc = (uint16_t)(0x138U);
    goto L_023f;
L_0298:;
    acc = (uint16_t)(0x139U);
    goto L_023f;
L_02a3:;
    acc = (uint16_t)(0x131U);
    goto L_023f;
L_02ae:;
    acc = (uint16_t)(0x132U);
    goto L_023f;
L_02b9:;
    acc = (uint16_t)(0x133U);
    goto L_023f;
L_02c5:;
    acc = (uint16_t)(0x13CU);
    goto L_023f;
L_02d1:;
    acc = (uint16_t)(0x134U);
    goto L_023f;
L_02dd:;
    acc = (uint16_t)(0x135U);
    goto L_023f;
L_02e9:;
    acc = (uint16_t)(0x13DU);
    goto L_023f;
L_02f5:;
    acc = (uint16_t)(0x13EU);
    goto L_023f;
L_0301:;
    acc = (uint16_t)(0x13FU);
    goto L_023f;
L_030d:;
    acc = (uint16_t)(0x140U);
    goto L_023f;
L_0319:;
    acc = (uint16_t)(0x141U);
    goto L_023f;
L_0325:;
    acc = (uint16_t)(0x142U);
    goto L_023f;
L_0331:;
    acc = (uint16_t)(0x143U);
    goto L_023f;
L_033d:;
    acc = (uint16_t)(0x144U);
    goto L_023f;
L_0349:;
    acc = (uint16_t)(0x145U);
    goto L_023f;
L_0355:;
    acc = (uint16_t)(0x146U);
    goto L_023f;
L_0361:;
    acc = (uint16_t)(0x148U);
    goto L_023f;
L_036d:;
    acc = (uint16_t)(0x147U);
    goto L_023f;
L_0379:;
    acc = (uint16_t)(0x149U);
    goto L_023f;
L_0385:;
    acc = (uint16_t)(0x14AU);
    goto L_023f;
L_0391:;
    acc = (uint16_t)(0x14BU);
    goto L_023f;
L_039d:;
    acc = (uint16_t)(0x14CU);
    goto L_023f;
L_03a9:;
    acc = (uint16_t)(0x150U);
    goto L_023f;
L_03b5:;
    acc = (uint16_t)(0x14EU);
    goto L_023f;
L_03c1:;
    acc = (uint16_t)(0x14FU);
    goto L_023f;
L_03cd:;
    acc = timebase_dispatch(frame_bp - 0x138, 0x1130U);
L_03d8:;
    goto L_0672;
L_03de:;
    acc = call_bank1_api(0xB592U, 0x0BA7U, frame_bp - 0x138, 0x1130U, 0U, 0U); /* meas_compute_cursor_readout */
    goto L_03d8;
L_03eb:;
    acc = cursor_t16_fpu_calc(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_03f8:;
    acc = cursor_t16_fpu_calc_2(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_0405:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB4CDU, (uint16_t)(0xc24)));
L_0411:;
    acc = rom_fpu_check_exception(0U);
    acc = cursor_t16_dispatch(0U, 0U, 0U, 0U, 0U, 0U);
L_041b:;
    goto L_0672;
L_0421:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB4CDU, (uint16_t)(0xc24)));
L_042d:;
    acc = rom_fpu_check_exception(0U);
    acc = cursor_t16_dispatch_2(0U, 0U, 0U, 0U, 0U, 0U);
    goto L_041b;
L_0439:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB4CDU, (uint16_t)(0xc24)));
L_0445:;
    acc = rom_fpu_check_exception(0U);
    acc = cursor_t16_dispatch_3(0U, 0U, 0U, 0U, 0U, 0U);
    goto L_041b;
L_0451:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB4CDU, (uint16_t)(0xc2c)));
    goto L_0411;
L_045f:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB4CDU, (uint16_t)(0xc2c)));
    goto L_042d;
L_046d:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xB4CDU, (uint16_t)(0xc2c)));
    goto L_0445;
L_047b:;
    acc = cursor_t16_fpu_calc_6(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_0489:;
    acc = cursor_t16_fpu_calc_7(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_0497:;
    acc = cursor_t16_fpu_calc_8(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_04a5:;
    acc = (uint16_t)((acc) - (acc));
L_04ad:;
    acc = cursor_t16_fpu_scale(acc, 0U, 0U);
    goto L_0245;
L_04b6:;
    acc = (uint16_t)(0x1U);
    goto L_04ad;
L_04c1:;
    acc = cursor_t16_fpu_scale_2(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_04cf:;
    acc = cursor_t16_fpu_scale_3(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_04dd:;
    acc = (uint16_t)((acc) - (acc));
L_04e5:;
    acc = cursor_t16_fpu_calc_4(acc, 0U, 0U);
    goto L_0245;
L_04ee:;
    acc = (uint16_t)(0x1U);
    goto L_04e5;
L_04f9:;
    acc = cursor_t16_fpu_calc_5(frame_bp - 0x138, 0x1130U);
    goto L_03d8;
L_0507:;
    acc = (uint16_t)(0x6U);
L_0513:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x27U, acc, 0U, 0U); /* param_db_get */
    goto L_0672;
L_0523:;
    acc = (uint16_t)(0x6U);
L_052e:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x27U, acc, 0U, 0U); /* param_db_get */
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(cfg_word) & 0xFFU));
    buf_len = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(entry_id) & 0xFFU));
L_0545:;
    hdr_word = (uint16_t)((uint8_t)(acc & 0xFFU));
    tag_val = (uint16_t)(0x0U);
    goto L_0672;
L_0551:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x27U, 0x6U, 0U, frame_bp - 0x30); /* param_db_get */
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(err_code) & 0xFFU));
    buf_len = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(range_hi) & 0xFFU));
    goto L_0545;
L_0575:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x27U, 0x6U, 0U, frame_bp - 0x30); /* param_db_get */
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mode_val) & 0xFFU));
    buf_len = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(chan_idx) & 0xFFU));
    goto L_0545;
L_0599:;
    acc = (uint16_t)(0x7U);
    goto L_0513;
L_05a8:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x27U, 0x7U, 0U, frame_bp - 0x30); /* param_db_get */
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(chan_idx) & 0xFFU));
    buf_len = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(rec_seg) & 0xFFU));
    goto L_0545;
L_05cd:;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x27U, 0x7U, 0U, frame_bp - 0x30); /* param_db_get */
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(err_code) & 0xFFU));
    buf_len = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(range_hi) & 0xFFU));
    hdr_word = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(range_lo) & 0xFFU));
    tag_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    col_idx = (uint16_t)(0x0U);
    goto L_0672;
L_0601:;
    acc = (uint16_t)(0x7U);
    goto L_052e;
L_060f:;
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x1896U;
    fp_acc = mem_fpu_rd32(0x1896U, 0x0002U);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_fmt(4U, frame_bp - 0x30, 0x1130U, 0xC3CU, 0xB4CDU);
    acc = (uint16_t)(frame_bp - 0x30);
    data_reg = (uint16_t)(0x1130U);
    src_idx = (uint16_t)(acc);
    mask_bits = (uint16_t)(data_reg);
    acc = (uint16_t)(frame_bp - 0x138);
    data_reg = (uint16_t)(0x1130U);
    row_idx = (uint16_t)(acc);
    dst_idx = (uint16_t)(data_reg);
L_0645:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_0665; }
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg))) == (0x20U)) { goto L_0660; }
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x38)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x38) + 2U));
    row_idx = (uint16_t)((row_idx) + 1U);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x34)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x34) + 2U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(ext_seg, (uint16_t)(base_reg))) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
L_0660:;
    src_idx = (uint16_t)((src_idx) + 1U);
    goto L_0645;
L_0665:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x38)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x38) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    goto L_0672;
L_066d:;
    slot_idx = (uint16_t)(0x0U);
L_0672:;
    if ((slot_idx) != (0x0U)) { goto L_067b; }
L_067b:;
    acc = rom_str_len(2U, frame_bp - 0x138, 0x1130U);
    limit_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    chk_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = param_acq_display_get(src_reg, 0xBU, frame_bp - 0xa, 0x1130U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(limit_val) & 0xFFU));
    if ((int16_t)((uint8_t)(acc & 0xFFU)) <= (int16_t)(step_cnt)) { goto L_06bf; }
    acc = param_acq_display_set(src_reg, 0xBU, frame_bp - 9, 0x1130U);
    goto L_06ef;
L_06bf:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(limit_val) & 0xFFU));
    if ((int16_t)((uint8_t)(acc & 0xFFU)) >= (int16_t)(step_cnt)) { goto L_06ef; }
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(step_cnt) & 0xFFU));
    chk_val = (uint16_t)((uint8_t)(acc & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(limit_val) & 0xFFU));
    cur_val = (uint16_t)(acc);
L_06d5:;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(step_cnt) & 0xFFU));
    if ((int16_t)(acc) <= (int16_t)(cur_val)) { goto L_06ef; }
    dst_reg = (uint16_t)(frame_bp);
    data_seg = (uint16_t)(0x1130U);
    dst_reg = (uint16_t)((dst_reg) + (cur_val));
    mem_wr8(data_seg, (uint16_t)(dst_reg - 0x138), (uint8_t)(0x20U));
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_06d5;
L_06ef:;
    acc = param_acq_display_set(src_reg, 0x3U, frame_bp - 0x26, 0x1130U);
    acc = param_acq_display_get(src_reg, 0x1U, frame_bp - 0x142, 0x1130U);
    acc = param_acq_display_get(src_reg, 0x2U, frame_bp - 0x140, 0x1130U);
    acc = param_acq_display_get(src_reg, 0x5U, frame_bp - 0x13e, 0x1130U);
    acc = (uint16_t)(0x6U);
    return acc;
}

/* ============================================================================
 * AB01:A401 (phys 0xB5411..0xB549A, size=138B)
 * Executive task utility: ipc_send
 * ============================================================================ */
uint16_t exec_util_ipc_send(void)
{
    uint16_t slot_idx = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, src_reg = 0U, frame_bp = 0U, data_seg = 0xAB01U, ext_seg = 0xAB01U;
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg + 0x56), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg + 0x56))) + ((uint8_t)(data_reg & 0xFFU))));
    acc = param_acq_display_get(ext_seg, 0U, 0U, 0U);
    acc = param_acq_display_get(src_reg, 0x7U, frame_bp - 0x148, 0x1130U);
    acc = param_acq_display_get(src_reg, 0x8U, frame_bp - 0x14a, 0x1130U);
    acc = param_acq_display_get(src_reg, 0xAU, frame_bp - 0x139, 0x1130U);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(slot_idx) & 0xFFU));
    acc = (uint16_t)((acc & 0x00FFU) | (((uint16_t)(((uint8_t)((acc >> 8) & 0xFFU)) - ((uint8_t)((acc >> 8) & 0xFFU))) & 0xFFU) << 8));
    acc = (uint16_t)((acc) + (0x18U));
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x150, 0x1130U, acc, 0x1U);
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x75FFU, 0x5000U));
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x75FFU, 0x5000U), 0x1U);
    return acc;
}

/* ============================================================================
 * B592:0000 (phys 0xB5920..0xB5943, size=36B)
 * Task T16 dual-trace cursor monitor: set_state
 * ============================================================================ */
uint16_t cursor_t16_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x39U, 0x1U, 0x20U);
    mem_wr16(0x26BEU, 0x0000U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B592:0024 (phys 0xB5944..0xB5963, size=32B)
 * Task T16 dual-trace cursor monitor: set_state
 * ============================================================================ */
uint16_t cursor_t16_set_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x3AU, 0x1U);
    mem_wr16(0x26BEU, 0x0006U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B592:0044 (phys 0xB5964..0xB5983, size=32B)
 * Task T16 dual-trace cursor monitor: set_state
 * ============================================================================ */
uint16_t cursor_t16_set_state_3(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x3BU, 0x1U);
    mem_wr16(0x26BEU, 0x0008U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B592:0064 (phys 0xB5984..0xB59A7, size=36B)
 * Task T16 dual-trace cursor monitor: set_state
 * ============================================================================ */
uint16_t cursor_t16_set_state_4(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x4DU, 0x3U, 0x6U);
    mem_wr16(0x26BEU, 0x0002U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B592:0088 (phys 0xB59A8..0xB59CB, size=36B)
 * Task T16 dual-trace cursor monitor: set_state
 * ============================================================================ */
uint16_t cursor_t16_set_state_5(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x50U, 0x3U, 0x6U);
    mem_wr16(0x26BEU, 0x0004U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B592:00AC (phys 0xB59CC..0xB5A31, size=102B)
 * Task T16 dual-trace cursor monitor: process
 * ============================================================================ */
uint16_t cursor_t16_process(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)out_seg;
    status = (uint16_t)(0x0U);
    acc = param_wfm_attr_get(meas_id, 0x8U, frame_bp - 2, 0x1130U);
    if ((status) == (0x2U)) { goto L_00d7; }
    if ((status) != (0x0U)) { goto L_00dc; }
L_00d7:;
    acc = (uint16_t)(0x1U);
    goto L_010c;
L_00dc:;
    if ((status) != (0x1U)) { goto L_00fb; }
    acc = wfm_router_process_2(meas_id);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_010a;
L_00fb:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    acc = (uint16_t)(meas_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_010a:;
    acc = (uint16_t)((acc) - (acc));
L_010c:;
    return acc;
}

/* ============================================================================
 * B592:0112 (phys 0xB5A32..0xB6241, size=2064B)
 * VRTX Task T16 dual-trace cursor and periodic status monitor loop
 * ============================================================================ */
uint16_t task_t16_cursor_monitor(void)
{
    uint16_t attr_val = 0U;
    uint16_t aux_word = 0U;
    uint16_t buf_len = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t chk_val = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t delta_val = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t field_a = 0U;
    uint16_t field_b = 0U;
    uint16_t field_d = 0U;
    uint16_t hdr_word = 0U;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t offset_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_seg = 0U;
    uint16_t row_idx = 0U;
    uint16_t scale_word = 0U;
    uint16_t slot_idx = 0U;
    uint16_t slot_w42 = 0U;
    uint16_t slot_w43 = 0U;
    uint16_t slot_w44 = 0U;
    uint16_t state_a = 0U;
    uint16_t state_b = 0U;
    uint16_t state_c = 0U;
    uint16_t state_d = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tag_val = 0U;
    uint16_t tmp_val = 0U;
    uint16_t work_a = 0U;
    uint16_t work_b = 0U;
    uint16_t work_c = 0U;
    uint16_t work_d = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U, ext_seg = 0xB592U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)buf_len; (void)cfg_word; (void)chan_idx; (void)col_idx; (void)err_code; (void)hdr_word; (void)mask_bits; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_seg; (void)row_idx; (void)step_cnt; (void)tag_val; (void)tmp_val; (void)src_reg; (void)ext_seg;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x26BEU, 0x0008U));
    mem_wr16(0x26BEU, 0x0048U, (uint16_t)(0x0U));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26BEU, 0x001AU, (uint16_t)(acc));
    mem_wr16(0x26BEU, 0x0016U, (uint16_t)(acc));
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x26BEU, 0x001CU, (uint16_t)(acc));
    mem_wr16(0x26BEU, 0x0018U, (uint16_t)(acc));
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0000U));
    range_hi = (uint16_t)(acc);
    range_lo = (uint16_t)(0xF004U);
    mode_val = (uint16_t)(0xDU);
    chan_idx = (uint16_t)(0x7U);
    rec_seg = (uint16_t)(0xFU);
    attr_val = (uint16_t)(0xEU);
    step_cnt = (uint16_t)(0x0U);
    tmp_val = (uint16_t)(0xFFFFU);
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0000U));
    buf_len = (uint16_t)(acc);
    hdr_word = (uint16_t)(0xF004U);
    tag_val = (uint16_t)(0xDU);
    col_idx = (uint16_t)(0x7U);
    row_idx = (uint16_t)(0x10U);
    mask_bits = (uint16_t)(0xEU);
    cfg_word = (uint16_t)(0x0U);
    err_code = (uint16_t)(0xFFFFU);
    mem_wr16(0x1897U, 0x048AU, (uint16_t)((mem_rd16(0x1897U, 0x048AU)) + 1U));
    acc = rom_vrtx_task_barrier(1U, mem_rd16(0x1897U, 0x048CU));
L_01ba:;
    acc = rom_vrtx_task_sleep(1U, 0x3CU);
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x26BEU, 0x0008U), 0x1U);
L_01dc:;
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0048U));
    if ((acc) != (0x1U)) { goto L_01eb; }
    goto L_028e;
L_01eb:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x26BEU, 0x0008U));
    acc = rom_vrtx_task_barrier(1U, mem_rd16(0x26BEU, 0x0006U));
    mem_wr16(0x26BEU, 0x0048U, (uint16_t)((mem_rd16(0x26BEU, 0x0048U)) & (0xFFFDU)));
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x26BEU, 0x0008U), 0x1U);
    acc = param_inst_master_get(0U, 0xBU, mem_rd16(0xB592U, (uint16_t)(0x1c16)), mem_rd16(0xB592U, (uint16_t)(0x1c18)));
    acc = param_cursor_cfg_get(mem_rd16(0x26BEU, 0x0044U), 0x12U, frame_bp - 2, 0x1130U);
    if ((status) != (0x0U)) { goto L_026e; }
    src_reg = (uint16_t)(0x0044U);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(0x0046U);
    data_seg = 0x26BEU;
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0044U));
    mem_wr16(0x26BEU, 0x0046U, (uint16_t)(acc));
    goto L_01dc;
L_026e:;
    acc = param_cursor_cfg_get(mem_rd16(0x26BEU, 0x0044U), 0x5U, mem_rd16(0xB592U, (uint16_t)(0x1c1a)), mem_rd16(0xB592U, (uint16_t)(0x1c1c)));
    goto L_01dc;
L_028e:;
    acc = param_timebase_get(mem_rd16(0x26BEU, 0x0044U), 0xDU, frame_bp - 0x50, 0x1130U);
    src_reg = (uint16_t)(0x0046U);
    ext_seg = 0x26BEU;
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0044U));
    if ((acc) != (mem_rd16(0x26BEU, 0x0046U))) { goto L_02c0; }
    mem_wr16(0x26BEU, 0x001CU, (uint16_t)(0x1U));
L_02c0:;
    if ((field_d) == (0x1U)) { goto L_0340; }
    if ((mem_rd16(0x26BEU, 0x000EU)) != (0x0U)) { goto L_0303; }
    if ((mem_rd16(0x26BEU, 0x001AU)) != (0x0U)) { goto L_0303; }
    acc = rom_ipc_recv(5U, mem_rd16(0x26BEU, 0x0002U), frame_bp - 0x4e, 0x1130U, 0x6U, 0U);
    mem_wr16(0x26BEU, 0x001AU, (uint16_t)(acc));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0303; }
    goto L_0417;
L_0303:;
    if ((mem_rd16(0x26BEU, 0x0014U)) != (0x0U)) { goto L_0340; }
    if ((mem_rd16(0x26BEU, 0x001CU)) != (0x0U)) { goto L_0340; }
    acc = rom_ipc_recv(5U, mem_rd16(0x26BEU, 0x0004U), frame_bp - 0x4e, 0x1130U, 0x6U, 0U);
    mem_wr16(0x26BEU, 0x001CU, (uint16_t)(acc));
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0340; }
    goto L_0417;
L_0340:;
    slot_w43 = (uint16_t)(0x1U);
    slot_w44 = (uint16_t)(0x1U);
    src_reg = (uint16_t)(0x0046U);
    ext_seg = 0x26BEU;
    acc = (uint16_t)(mem_rd16(0x26BEU, 0x0044U));
    if ((acc) != (mem_rd16(0x26BEU, 0x0046U))) { goto L_0364; }
    mem_wr16(0x26BEU, 0x001CU, (uint16_t)(0x0U));
L_0364:;
    acc = param_wfm_attr_get(mem_rd16(0x26BEU, 0x0044U), 0x1U, frame_bp - 0x5c, 0x1130U);
    acc = param_wfm_attr_get(mem_rd16(0x26BEU, 0x0046U), 0x1U, frame_bp - 0x5e, 0x1130U);
    if ((slot_w43) == (0x1U)) { goto L_03a3; }
    if ((slot_w44) == (0x1U)) { goto L_03a3; }
    goto L_0426;
L_03a3:;
    if ((mem_rd16(0x26BEU, 0x001AU)) == (0x0U)) { goto L_03dd; }
    if ((mem_rd16(0x26BEU, 0x0016U)) == (0x0U)) { goto L_03dd; }
    acc = call_bank1_api(0xC7BFU, 0x07EFU, mem_rd16(0x26BEU, 0x000AU), mem_rd16(0x26BEU, 0x0002U), mem_rd16(0x26BEU, 0x000CU), 0U); /* wfm_router_publish */
    mem_wr16(0x26BEU, 0x001AU, (uint16_t)(0x0U));
L_03dd:;
    if ((mem_rd16(0x26BEU, 0x001CU)) == (0x0U)) { goto L_0417; }
    if ((mem_rd16(0x26BEU, 0x0018U)) == (0x0U)) { goto L_0417; }
    acc = call_bank1_api(0xC7BFU, 0x07EFU, mem_rd16(0x26BEU, 0x0010U), mem_rd16(0x26BEU, 0x0004U), mem_rd16(0x26BEU, 0x0012U), 0U); /* wfm_router_publish */
    mem_wr16(0x26BEU, 0x001CU, (uint16_t)(0x0U));
L_0417:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x26BEU, 0x0008U));
    goto L_01ba;
L_0426:;
    acc = param_channel_cfg_get(mem_rd16(0x26BEU, 0x0044U), 0x1U, frame_bp - 0x56, 0x1130U);
    acc = param_channel_cfg_get(mem_rd16(0x26BEU, 0x0046U), 0x1U, frame_bp - 0x5a, 0x1130U);
    acc = param_cursor_cfg_get(mem_rd16(0x26BEU, 0x0044U), 0x3U, frame_bp - 0x44, 0x1130U);
    acc = param_cursor_cfg_get(mem_rd16(0x26BEU, 0x0044U), 0x4U, frame_bp - 0x46, 0x1130U);
    acc = param_trace_desc_get(mem_rd16(0x26BEU, 0x0044U), 0x1U, frame_bp - 6, 0x1130U);
    if ((cur_val) == (0x1U)) { goto L_04a7; }
    goto L_053d;
L_04a7:;
    src_reg = (uint16_t)(0x0040U);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(state_d);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (work_c));
    data_seg = (uint16_t)(work_b);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    aux_word = (uint16_t)(acc);
    if ((acc) == (mem_rd16(0x26BEU, 0x0040U))) { goto L_04c6; }
    acc = (uint16_t)(0x1U);
    goto L_04c8;
L_04c6:;
    acc = (uint16_t)((acc) - (acc));
L_04c8:;
    chk_val = (uint16_t)(acc);
    src_reg = (uint16_t)(0x0042U);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(field_a);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (work_c));
    data_seg = (uint16_t)(work_b);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    state_a = (uint16_t)(acc);
    if ((acc) == (mem_rd16(0x26BEU, 0x0042U))) { goto L_04ea; }
    acc = (uint16_t)(0x1U);
    goto L_04ec;
L_04ea:;
    acc = (uint16_t)((acc) - (acc));
L_04ec:;
    delta_val = (uint16_t)(acc);
    src_reg = (uint16_t)(0x003CU);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(state_d);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (work_c));
    data_seg = (uint16_t)(work_b);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    state_b = (uint16_t)(acc);
    if ((acc) == (mem_rd16(0x26BEU, 0x003CU))) { goto L_0510; }
    acc = (uint16_t)(0x1U);
    goto L_0512;
L_0510:;
    acc = (uint16_t)((acc) - (acc));
L_0512:;
    offset_val = (uint16_t)(acc);
    src_reg = (uint16_t)(0x003EU);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(field_a);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + 1U);
    dst_reg = (uint16_t)((dst_reg) + (slot_w42));
    data_seg = (uint16_t)(work_d);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    state_c = (uint16_t)(acc);
    if ((acc) == (mem_rd16(0x26BEU, 0x003EU))) { goto L_0536; }
    acc = (uint16_t)(0x1U);
    goto L_0538;
L_0536:;
    acc = (uint16_t)((acc) - (acc));
L_0538:;
    scale_word = (uint16_t)(acc);
    goto L_058d;
L_053d:;
    src_reg = (uint16_t)(0x003CU);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(state_d);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (work_c));
    data_seg = (uint16_t)(work_b);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    state_b = (uint16_t)(acc);
    if ((acc) == (mem_rd16(0x26BEU, 0x003CU))) { goto L_055c; }
    acc = (uint16_t)(0x1U);
    goto L_055e;
L_055c:;
    acc = (uint16_t)((acc) - (acc));
L_055e:;
    offset_val = (uint16_t)(acc);
    src_reg = (uint16_t)(0x003EU);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(field_a);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (slot_w42));
    data_seg = (uint16_t)(work_d);
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    state_c = (uint16_t)(acc);
    if ((acc) == (mem_rd16(0x26BEU, 0x003EU))) { goto L_0580; }
    acc = (uint16_t)(0x1U);
    goto L_0582;
L_0580:;
    acc = (uint16_t)((acc) - (acc));
L_0582:;
    scale_word = (uint16_t)(acc);
    acc = (uint16_t)((acc) - (acc));
    delta_val = (uint16_t)(acc);
    chk_val = (uint16_t)(acc);
L_058d:;
    dst_reg = (uint16_t)(0x0040U);
    data_seg = 0x26BEU;
    acc = (uint16_t)(aux_word);
    mem_wr16(0x26BEU, 0x0040U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x0042U);
    data_seg = 0x26BEU;
    acc = (uint16_t)(state_a);
    mem_wr16(0x26BEU, 0x0042U, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x003CU);
    data_seg = 0x26BEU;
    acc = (uint16_t)(state_b);
    mem_wr16(0x26BEU, 0x003CU, (uint16_t)(acc));
    dst_reg = (uint16_t)(0x003EU);
    data_seg = 0x26BEU;
    acc = (uint16_t)(state_c);
    mem_wr16(0x26BEU, 0x003EU, (uint16_t)(acc));
    acc = wfm_fpu_fpu_calc_2(mem_rd16(0x26BEU, 0x0044U), state_d, frame_bp - 0x12, 0x1130U, frame_bp - 0x10, 0x1130U, frame_bp - 0x48, 0x1130U);
    slot_idx = (uint16_t)(acc);
    if ((acc) != (mem_rd16(0x1EDFU, 0x002AU))) { goto L_05ea; }
    acc = (uint16_t)(field_b);
    if ((acc) == (limit_val)) { goto L_0632; }
L_05ea:;
    if ((slot_idx) == (0x0U)) { goto L_05f5; }
    acc = (uint16_t)(0xDU);
    goto L_05f8;
L_05f5:;
    acc = (uint16_t)(0x7U);
L_05f8:;
    mode_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    tmp_val = (uint16_t)(acc);
    mem_wr16(0x1EDFU, 0x002AU, (uint16_t)(acc));
    acc = (uint16_t)(field_b);
    limit_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x1c, 0x1130U, 0x16U, 0x1U);
    acc = (uint16_t)(0x1U);
    offset_val = (uint16_t)(acc);
    chk_val = (uint16_t)(acc);
    goto L_0678;
L_0632:;
    if ((slot_idx) == (0x0U)) { goto L_0678; }
    if ((chk_val) != (0x0U)) { goto L_0644; }
    if ((offset_val) == (0x0U)) { goto L_0678; }
L_0644:;
    mode_val = (uint16_t)(0x8U);
    if ((mem_rd16(0x1EDFU, 0x0028U)) != (0x0U)) { goto L_066c; }
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x1c, 0x1130U, 0xEU, 0x1U);
L_066c:;
    if ((int16_t)(mem_rd16(0x1EDFU, 0x0028U)) <= (int16_t)(0x0U)) { goto L_0678; }
    mem_wr16(0x1EDFU, 0x0028U, (uint16_t)((mem_rd16(0x1EDFU, 0x0028U)) - 1U));
L_0678:;
    if ((offset_val) == (0x0U)) { goto L_0693; }
    acc = param_acq_display_set(0x20U, 0x3U, 0x1C6EU, 0xB592U);
L_0693:;
    acc = wfm_fpu_fpu_calc_2(mem_rd16(0x26BEU, 0x0046U), field_a, frame_bp - 0x28, 0x1130U, frame_bp - 0x26, 0x1130U, frame_bp - 0x48, 0x1130U);
    slot_idx = (uint16_t)(acc);
    if ((mem_rd16(0x26BEU, 0x001AU)) == (0x0U)) { goto L_06f1; }
    if ((mem_rd16(0x26BEU, 0x0016U)) == (0x0U)) { goto L_06f1; }
    acc = call_bank1_api(0xC7BFU, 0x07EFU, mem_rd16(0x26BEU, 0x000AU), mem_rd16(0x26BEU, 0x0002U), mem_rd16(0x26BEU, 0x000CU), 0U); /* wfm_router_publish */
    mem_wr16(0x26BEU, 0x001AU, (uint16_t)(0x0U));
L_06f1:;
    if ((mem_rd16(0x26BEU, 0x001CU)) == (0x0U)) { goto L_072b; }
    if ((mem_rd16(0x26BEU, 0x0018U)) == (0x0U)) { goto L_072b; }
    acc = call_bank1_api(0xC7BFU, 0x07EFU, mem_rd16(0x26BEU, 0x0010U), mem_rd16(0x26BEU, 0x0004U), mem_rd16(0x26BEU, 0x0012U), 0U); /* wfm_router_publish */
    mem_wr16(0x26BEU, 0x001CU, (uint16_t)(0x0U));
L_072b:;
    dst_reg = (uint16_t)(0x002CU);
    data_seg = 0x1EDFU;
    acc = (uint16_t)(slot_idx);
    if ((acc) != (mem_rd16(0x1EDFU, 0x002CU))) { goto L_073f; }
    acc = (uint16_t)(field_b);
    if ((acc) == (entry_id)) { goto L_0787; }
L_073f:;
    if ((slot_idx) == (0x0U)) { goto L_074a; }
    acc = (uint16_t)(0xDU);
    goto L_074d;
L_074a:;
    acc = (uint16_t)(0x7U);
L_074d:;
    tag_val = (uint16_t)(acc);
    acc = (uint16_t)(slot_idx);
    err_code = (uint16_t)(acc);
    mem_wr16(0x1EDFU, 0x002CU, (uint16_t)(acc));
    acc = (uint16_t)(field_b);
    entry_id = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x32, 0x1130U, 0x16U, 0x1U);
    acc = (uint16_t)(0x1U);
    scale_word = (uint16_t)(acc);
    delta_val = (uint16_t)(acc);
    goto L_07cd;
L_0787:;
    if ((slot_idx) == (0x0U)) { goto L_07cd; }
    if ((delta_val) != (0x0U)) { goto L_0799; }
    if ((scale_word) == (0x0U)) { goto L_07cd; }
L_0799:;
    tag_val = (uint16_t)(0x8U);
    if ((mem_rd16(0x1EDFU, 0x0028U)) != (0x0U)) { goto L_07c1; }
    acc = rom_ipc_send(5U, 0xF004U, frame_bp - 0x32, 0x1130U, 0xEU, 0x1U);
L_07c1:;
    if ((int16_t)(mem_rd16(0x1EDFU, 0x0028U)) <= (int16_t)(0x0U)) { goto L_07cd; }
    mem_wr16(0x1EDFU, 0x0028U, (uint16_t)((mem_rd16(0x1EDFU, 0x0028U)) - 1U));
L_07cd:;
    if ((scale_word) == (0x0U)) { goto L_07e8; }
    acc = param_acq_display_set(0x21U, 0x3U, 0x1C6EU, 0xB592U);
L_07e8:;
    if ((offset_val) != (0x0U)) { goto L_07f4; }
    if ((scale_word) == (0x0U)) { goto L_0809; }
L_07f4:;
    acc = param_acq_display_set(0x22U, 0x3U, 0x1C6EU, 0xB592U);
L_0809:;
    acc = param_inst_master_get(0U, 0x29U, frame_bp - 0x52, 0x1130U);
    if ((work_a) == (0x3U)) { goto L_0826; }
    goto L_08bc;
L_0826:;
    if ((offset_val) == (0x0U)) { goto L_0856; }
    acc = param_acq_display_set(0x3BU, 0x3U, 0x1C6EU, 0xB592U);
    acc = param_acq_display_set(0x41U, 0x3U, 0x1C6EU, 0xB592U);
L_0856:;
    if ((scale_word) == (0x0U)) { goto L_0886; }
    acc = param_acq_display_set(0x3CU, 0x3U, 0x1C6EU, 0xB592U);
    acc = param_acq_display_set(0x42U, 0x3U, 0x1C6EU, 0xB592U);
L_0886:;
    if ((offset_val) != (0x0U)) { goto L_0892; }
    if ((scale_word) == (0x0U)) { goto L_08bc; }
L_0892:;
    acc = param_acq_display_set(0x3DU, 0x3U, 0x1C6EU, 0xB592U);
    acc = param_acq_display_set(0x43U, 0x3U, 0x1C6EU, 0xB592U);
L_08bc:;
    if ((cur_val) == (0x1U)) { goto L_08c5; }
    goto L_0417;
L_08c5:;
    if ((chk_val) != (0x0U)) { goto L_08d4; }
    if ((delta_val) != (0x0U)) { goto L_08d4; }
    goto L_0417;
L_08d4:;
    if ((chk_val) == (0x0U)) { goto L_08ef; }
    acc = param_acq_display_set(0x2FU, 0x3U, 0x1C6EU, 0xB592U);
L_08ef:;
    if ((delta_val) == (0x0U)) { goto L_090a; }
    acc = param_acq_display_set(0x30U, 0x3U, 0x1C6EU, 0xB592U);
L_090a:;
    acc = param_acq_display_set(0x31U, 0x3U, 0x1C6EU, 0xB592U);
    goto L_0417;
    return acc;
}

/* ============================================================================
 * B592:0C70 (phys 0xB6590..0xB6658, size=201B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    limit_val = (uint16_t)(0x8U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xc, 0x1130U);
    acc = param_cursor_cfg_get(slot_idx, 0x12U, frame_bp - 0x10, 0x1130U);
    if ((tmp_val) != (0x2U)) { goto L_0cf3; }
    acc = param_cursor_cfg_get(slot_idx, 0x2U, frame_bp - 0xe, 0x1130U);
    acc = wfm_fpu_dispatch_11(slot_idx, limit_val, cur_val, frame_bp - 2, 0x1130U);
    step_cnt = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(step_cnt);
    acc = rom_fpu_check_exception(1U, slot_idx);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    fp_val = ((double)(int16_t)(step_cnt));
    goto L_0d16;
L_0cf3:;
    acc = cursor_t16_get_state(mem_rd16(0x26BEU, 0x003EU), mem_rd16(0x26BEU, 0x0046U), frame_bp - 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    cur_val = (uint16_t)(acc);
L_0d16:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, status);
    acc = cursor_t16_eval(meas_id, chan_id, cur_val, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * B592:0D39 (phys 0xB6659..0xB679C, size=324B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc_2(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp;
    flags = (uint16_t)(0x8U);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0x1a, 0x1130U);
    acc = param_cursor_cfg_get(tmp_val, 0x12U, frame_bp - 0x20, 0x1130U);
    if ((attr_val) == (0x2U)) { goto L_0d77; }
    goto L_0e05;
L_0d77:;
    acc = param_cursor_cfg_get(tmp_val, 0x1U, frame_bp - 0x1c, 0x1130U);
    acc = param_cursor_cfg_get(tmp_val, 0x2U, frame_bp - 0x1e, 0x1130U);
    acc = wfm_fpu_dispatch_11(tmp_val, flags, limit_val, frame_bp - 0x16, 0x1130U);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(1U, tmp_val);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    fp_val = ((double)(int16_t)(status));
    acc = wfm_fpu_dispatch_11(tmp_val, flags, step_cnt, frame_bp - 0x18, 0x1130U);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(1U, tmp_val);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    fp_scale = ((double)(int16_t)(status));
    goto L_0e4b;
L_0e05:;
    acc = cursor_t16_get_state(mem_rd16(0x26BEU, 0x003CU), mem_rd16(0x26BEU, 0x0044U), frame_bp - 8, 0x1130U, frame_bp - 0x16, 0x1130U);
    limit_val = (uint16_t)(acc);
    acc = cursor_t16_get_state(mem_rd16(0x26BEU, 0x003EU), mem_rd16(0x26BEU, 0x0046U), frame_bp - 0x10, 0x1130U, frame_bp - 0x18, 0x1130U);
    step_cnt = (uint16_t)(acc);
L_0e4b:;
    fp_acc = fp_scale;
    acc = rom_fpu_check_exception(2U, slot_idx, cur_val);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, step_cnt);
    acc = cursor_t16_fpu_calc_3(meas_id, chan_id, limit_val, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * B592:0E7D (phys 0xB679D..0xB685E, size=194B)
 * Task T16 dual-trace cursor monitor: get_state
 * ============================================================================ */
uint16_t cursor_t16_get_state(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)slot_idx; (void)out_off; (void)fp_tmp;
    acc = (uint16_t)(meas_id);
    base_reg = (uint16_t)(0xE99U);
    cnt_reg = (uint16_t)(0x3U);
L_0e8e:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xB592U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_0e8e; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0ec7; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff))) + ((uint8_t)(acc & 0xFFU))));
    acc = (uint16_t)(0xDU);
L_0eaf:;
    acc = param_trace_desc_get(chan_id, acc, 0U, 0U);
    goto L_0f17;
    acc = (uint16_t)(0xBU);
    goto L_0eaf;
L_0ec7:;
    acc = param_trace_desc_get(chan_id, 0x8U, frame_bp - 4, 0x1130U);
    acc = param_trace_desc_get(chan_id, 0x6U, frame_bp - 0xc, 0x1130U);
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) * (double)(int16_t)(meas_id));
    fp_acc = (fp_acc + (double)(int16_t)(tmp_val));
    cur_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(cur_val);
    acc = rom_fpu_check_exception(1U, chan_id);
    acc = cal_scale_fpu_calc_6(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(int16_t)((double)(int16_t)(cur_val));
L_0f17:;
    acc = param_trace_desc_get(chan_id, 0x1CU, out_seg, mode);
    fp_acc = (double)(int16_t)(cur_val);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xe)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xe) + 2U));
    mem_fpu_wr64(data_seg, (uint16_t)(dst_reg), ((double)(int16_t)(cur_val)));
    acc = (uint16_t)(meas_id);
    return acc;
}

/* ============================================================================
 * B592:0F3F (phys 0xB685F..0xB6905, size=167B)
 * Task T16 dual-trace cursor monitor: fpu_calc (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_calc_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode, uint16_t limit_val, uint16_t flags)
{
    double fp_val = 0.0;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)out_seg; (void)mode; (void)limit_val; (void)fp_tmp;
    if ((slot_idx) == (0x8000U)) { goto L_0f79; }
    if ((flags) == (0x8000U)) { goto L_0f79; }
    if ((slot_idx) != (0x7FFFU)) { goto L_0f63; }
    if ((flags) == (0x7FFFU)) { goto L_0f79; }
L_0f63:;
    if ((slot_idx) != (0x8001U)) { goto L_0f71; }
    if ((flags) == (0x8001U)) { goto L_0f79; }
L_0f71:;
    acc = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x22)));
    if ((acc) == (mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x24)))) { goto L_0f80; }
L_0f79:;
    status = (uint16_t)(0x8000U);
    goto L_0fc3;
L_0f80:;
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0x1130U, (uint16_t)(frame_bp + 0x1a))) - (double)(int16_t)(out_off));
    fp_val = (fp_acc);
    if ((slot_idx) != (0x7FFFU)) { goto L_0f9a; }
    status = (uint16_t)(0x8001U);
    goto L_0fc3;
L_0f9a:;
    if ((slot_idx) != (0x8001U)) { goto L_0fa8; }
    status = (uint16_t)(0x7FFFU);
    goto L_0fc3;
L_0fa8:;
    if ((flags) == (0x7FFFU)) { goto L_0fb6; }
    if ((flags) != (0x8001U)) { goto L_0fbe; }
L_0fb6:;
    acc = (uint16_t)(flags);
    status = (uint16_t)(acc);
    goto L_0fc3;
L_0fbe:;
    status = (uint16_t)(0x0U);
L_0fc3:;
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(1U, mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x22)));
    acc = cursor_t16_eval(meas_id, chan_id, status, 0U, 0U, 0U, 0U, 0U);
    return acc;
}

/* ============================================================================
 * B592:0FE6 (phys 0xB6906..0xB69B2, size=173B)
 * Task T16 dual-trace cursor monitor: eval
 * ============================================================================ */
uint16_t cursor_t16_eval(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode, uint16_t limit_val, uint16_t flags)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)out_seg; (void)mode; (void)limit_val; (void)fp_acc; (void)fp_tmp;
    acc = (uint16_t)(meas_id);
    data_reg = (uint16_t)(chan_id);
    cur_val = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
    acc = (uint16_t)(slot_idx);
    base_reg = (uint16_t)(0x100EU);
    cnt_reg = (uint16_t)(0x3U);
L_1003:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xB592U, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_1003; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_103e; }
    mem_wr8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg + src_reg - 0x7fff))) + ((uint8_t)(acc & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(0x2e10), (uint8_t)((mem_rd8(data_seg, (uint16_t)(0x2e10))) + ((uint8_t)((data_reg >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(0x70b8), (uint8_t)((mem_rd8(data_seg, (uint16_t)(0x70b8))) + ((uint8_t)(cnt_reg & 0xFFU))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) - (0x50U)) & 0xFFU));
    acc = rom_sprintf_fmt(2U, cur_val, status);
    goto L_108a;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x3EU));
    goto L_1044;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x3CU));
    goto L_1044;
L_103e:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x20U));
L_1044:;
    fp_acc = (double)(int16_t)(out_off);
    acc = rom_fpu_check_exception(0U);
    acc = (uint16_t)(cur_val);
    acc = (uint16_t)((acc) + (0x1U));
    acc = rom_sprintf_endptr(4U, acc, status, 0x1C7BU, 0xB592U);
    cur_val = (uint16_t)(acc);
    status = (uint16_t)(data_reg);
L_106a:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 4)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 4) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_1078; }
    cur_val = (uint16_t)((cur_val) - 1U);
    goto L_106a;
L_1078:;
    acc = param_acq_ctrl_get(flags, 0x3U, cur_val, status);
L_108a:;
    return acc;
}

/* ============================================================================
 * B592:1093 (phys 0xB69B3..0xB6A6E, size=188B)
 * Task T16 dual-trace cursor monitor: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t cursor_t16_dispatch(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_tmp;
    acc = cursor_t16_dispatch_4(0U, frame_bp - 4, 0x1130U);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_10b3; }
    goto L_1144;
L_10b3:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_10c2;
    case 1U: goto L_1122;
    case 2U: goto L_1132;
    default: break;
    }
L_10c2:;
    acc = (uint16_t)(out_seg);
    data_reg = (uint16_t)(mode);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    fp_acc = (double)(int16_t)(meas_id);
    fp_acc = ((double)(int16_t)(meas_id) * (double)(int16_t)(status));
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, tmp_val, cur_val, 0x1C80U, 0xB592U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
L_10fc:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_110a; }
    tmp_val = (uint16_t)((tmp_val) - 1U);
    goto L_10fc;
L_110a:;
    acc = param_acq_ctrl_get(0xAU, 0x3U, tmp_val, cur_val);
L_111d:;
    goto L_1149;
L_1122:;
    acc = cursor_t16_copy_buf(out_seg, mode);
    goto L_1149;
L_1132:;
    acc = rom_sprintf_fmt(4U, out_seg, mode, 0x1C85U, 0xB592U);
    goto L_111d;
L_1144:;
    acc = rom_fatal_trap(0U);
L_1149:;
    return acc;
}

/* ============================================================================
 * B592:114F (phys 0xB6A6F..0xB6B2B, size=189B)
 * Task T16 dual-trace cursor monitor: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t cursor_t16_dispatch_2(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_tmp;
    acc = cursor_t16_dispatch_4(0x1U, frame_bp - 4, 0x1130U);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_1170; }
    goto L_1201;
L_1170:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_117f;
    case 1U: goto L_11df;
    case 2U: goto L_11ef;
    default: break;
    }
L_117f:;
    acc = (uint16_t)(out_seg);
    data_reg = (uint16_t)(mode);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
    fp_acc = (double)(int16_t)(meas_id);
    fp_acc = ((double)(int16_t)(meas_id) * (double)(int16_t)(status));
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, tmp_val, cur_val, 0x1C8EU, 0xB592U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
L_11b9:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 8)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 8) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_11c7; }
    tmp_val = (uint16_t)((tmp_val) - 1U);
    goto L_11b9;
L_11c7:;
    acc = param_acq_ctrl_get(0xAU, 0x3U, tmp_val, cur_val);
L_11da:;
    goto L_1206;
L_11df:;
    acc = cursor_t16_copy_buf(out_seg, mode);
    goto L_1206;
L_11ef:;
    acc = rom_sprintf_fmt(4U, out_seg, mode, 0x1C93U, 0xB592U);
    goto L_11da;
L_1201:;
    acc = rom_fatal_trap(0U);
L_1206:;
    return acc;
}

/* ============================================================================
 * B592:120C (phys 0xB6B2C..0xB6C20, size=245B)
 * Task T16 dual-trace cursor monitor: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t cursor_t16_dispatch_3(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx, uint16_t out_off, uint16_t out_seg, uint16_t mode)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)out_off; (void)fp_tmp;
    acc = (uint16_t)(out_seg);
    data_reg = (uint16_t)(mode);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
    acc = cursor_t16_dispatch_4(0U, frame_bp - 4, 0x1130U);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_1238; }
    goto L_12f6;
L_1238:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1247;
    case 1U: goto L_12c7;
    case 2U: goto L_12e4;
    default: break;
    }
L_1247:;
    acc = cursor_t16_dispatch_4(0x1U, frame_bp - 8, 0x1130U);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_1260; }
    goto L_12f6;
L_1260:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_126f;
    case 1U: goto L_12c7;
    case 2U: goto L_12d7;
    default: break;
    }
L_126f:;
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(cur_val) - (double)(int16_t)(status));
    fp_acc = (fp_acc * (double)(int16_t)(meas_id));
    tmp_val = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(tmp_val);
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, step_cnt, limit_val, 0x1C9CU, 0xB592U);
    step_cnt = (uint16_t)(acc);
    limit_val = (uint16_t)(data_reg);
L_12a1:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_12af; }
    step_cnt = (uint16_t)((step_cnt) - 1U);
    goto L_12a1;
L_12af:;
    acc = param_acq_ctrl_get(0xAU, 0x3U, step_cnt, limit_val);
L_12c2:;
    goto L_12fb;
L_12c7:;
    acc = cursor_t16_copy_buf(out_seg, mode);
    goto L_12fb;
L_12d7:;
    goto L_12ef;
L_12e4:;
L_12ef:;
    acc = rom_sprintf_fmt(0U);
    goto L_12c2;
L_12f6:;
    acc = rom_fatal_trap(0U);
L_12fb:;
    return acc;
}

/* ============================================================================
 * B592:1301 (phys 0xB6C21..0xB6D6F, size=335B)
 * Task T16 dual-trace cursor monitor: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t cursor_t16_dispatch_4(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_id; (void)slot_idx; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xa, 0x1130U);
    acc = param_cursor_cfg_get(tmp_val, 0x12U, frame_bp - 0xc, 0x1130U);
    acc = (uint16_t)(limit_val);
    if ((uint16_t)(acc) <= (uint16_t)(0x2U)) { goto L_133c; }
    goto L_1447;
L_133c:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_1428;
    case 1U: goto L_140e;
    case 2U: goto L_13e2;
    default: break;
    }
L_134b:;
    if ((attr_val) != (0x8000U)) { goto L_1355; }
    goto L_1447;
L_1355:;
    acc = wfm_fpu_dispatch_11(tmp_val, rec_off, attr_val, frame_bp - 0xe, 0x1130U);
    status = (uint16_t)(int16_t)(fp_acc);
    fp_acc = (double)(int16_t)(status);
    acc = rom_fpu_check_exception(1U, tmp_val);
    acc = cal_scale_fpu_scale_7(0U, 0U, 0U, 0U, 0U);
    cur_val = (uint16_t)(int16_t)((double)(int16_t)(status));
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xB592U, (uint16_t)(0x1c52))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xB592U, (uint16_t)(0x1c52))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) <= (uint16_t)(cmp_rhs)) { goto L_139e; }
    acc = (uint16_t)(0x1U);
    goto L_144a;
L_139e:;
    fp_acc = (double)(int16_t)(cur_val);
    cmp_lhs = (((double)(int16_t)(cur_val)) < (mem_fpu_rd64_bits(mem_rd64(0xB592U, (uint16_t)(0x1c5a))))) ? 0U : ((((double)(int16_t)(cur_val)) > (mem_fpu_rd64_bits(mem_rd64(0xB592U, (uint16_t)(0x1c5a))))) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((uint16_t)(cmp_lhs) >= (uint16_t)(cmp_rhs)) { goto L_13b4; }
    fp_acc = 0.0;
    goto L_13d8;
L_13b4:;
    fp_acc = 1.0;
    fp_acc = (1.0 - (double)(int16_t)(cur_val));
    fp_scale = (fp_acc);
    fp_acc = 1.0;
    fp_acc = (1.0 + (double)(int16_t)(cur_val));
    fp_val = (fp_acc);
    fp_acc = (double)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c62)));
    fp_acc = ((double)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c62))) * fp_val);
    fp_acc = (fp_acc / fp_scale);
L_13d8:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xc)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xc) + 2U));
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), (fp_acc));
    acc = (uint16_t)((acc) - (acc));
    goto L_144a;
L_13e2:;
    rec_off = (uint16_t)(0x8U);
    if ((meas_id) != (0x0U)) { goto L_13f2; }
    acc = (uint16_t)(0x1U);
    goto L_13f5;
L_13f2:;
    acc = (uint16_t)(0x2U);
L_13f5:;
    flags = (uint16_t)(acc);
    acc = param_cursor_cfg_get(tmp_val, flags, frame_bp - 0x10, 0x1130U);
    goto L_134b;
L_140e:;
    if ((meas_id) != (0x1U)) { goto L_1428; }
    acc = param_cursor_cfg_get(tmp_val, 0x5U, frame_bp - 0xa, 0x1130U);
L_1428:;
    rec_off = (uint16_t)(0x6U);
    if ((meas_id) != (0x0U)) { goto L_143a; }
    dst_reg = (uint16_t)(0x003CU);
    data_seg = 0x26BEU;
    goto L_143f;
L_143a:;
    dst_reg = (uint16_t)(0x003EU);
    data_seg = 0x26BEU;
L_143f:;
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    attr_val = (uint16_t)(acc);
    goto L_134b;
L_1447:;
    acc = (uint16_t)(0x2U);
L_144a:;
    return acc;
}

/* ============================================================================
 * B592:1450 (phys 0xB6D70..0xB6DA6, size=55B)
 * Task T16 dual-trace cursor monitor: copy_buf
 * ============================================================================ */
uint16_t cursor_t16_copy_buf(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t acc = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    acc = rom_memset_bytes(4U, meas_id, chan_id, 0x20U, 0xAU);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0xa)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0xa) + 2U));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x20U));
    meas_id = (uint16_t)((meas_id) + 1U);
    dst_reg = (uint16_t)(meas_id);
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x9FU));
    meas_id = (uint16_t)((meas_id) + 1U);
    dst_reg = (uint16_t)(meas_id);
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    return acc;
}

/* ============================================================================
 * B592:1487 (phys 0xB6DA7..0xB6F6C, size=454B)
 * Task T16 dual-trace cursor monitor: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_scale(uint16_t meas_id, uint16_t chan_id, uint16_t slot_idx)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_seg = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)chan_idx; (void)fp_tmp;
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xc, 0x1130U);
    acc = param_cursor_cfg_get(limit_val, 0x12U, frame_bp - 0x16, 0x1130U);
    if ((rec_seg) != (0x3U)) { goto L_14d5; }
    if ((meas_id) != (0x0U)) { goto L_14c8; }
    acc = (uint16_t)(0x6U);
    goto L_14cb;
L_14c8:;
    acc = (uint16_t)(0x7U);
L_14cb:;
    attr_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(0x4U);
    goto L_14f1;
L_14d5:;
    if ((int16_t)(rec_seg) > (int16_t)(0x1U)) { goto L_14f1; }
    if ((meas_id) != (0x0U)) { goto L_14e6; }
    acc = (uint16_t)(0x3U);
    goto L_14e9;
L_14e6:;
    acc = (uint16_t)(0x4U);
L_14e9:;
    attr_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(0x2U);
L_14f1:;
    acc = param_cursor_cfg_get(limit_val, attr_val, frame_bp - 0x14, 0x1130U);
    if ((rec_seg) != (0x1U)) { goto L_1534; }
    if ((meas_id) != (0x1U)) { goto L_1534; }
    acc = param_cursor_cfg_get(limit_val, 0x5U, frame_bp - 0xe, 0x1130U);
    goto L_1542;
L_1534:;
L_1542:;
    acc = wfm_fpu_dispatch_11(0U, 0U, 0U, 0U, 0U);
    status = (uint16_t)(int16_t)(fp_acc);
    acc = param_cursor_cfg_get(limit_val, 0x2FU, frame_bp - 0x12, 0x1130U);
    if ((flags) != (0x1U)) { goto L_1588; }
    acc = param_cursor_cfg_get(limit_val, 0x30U, frame_bp - 8, 0x1130U);
    fp_acc = (double)(int16_t)(cur_val);
    fp_acc = ((double)(int16_t)(status) - (double)(int16_t)(cur_val));
    status = (uint16_t)(int16_t)(fp_acc);
L_1588:;
    fp_acc = (double)(int16_t)(status);
    fp_val = ((double)(int16_t)(status));
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = cal_scale_fpu_calc_4(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, chan_id, slot_idx, 0x1CB3U, 0xB592U);
    range_lo = (uint16_t)(acc);
    mode_val = (uint16_t)(data_reg);
L_15c7:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x1c)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x1c) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_15d5; }
    range_lo = (uint16_t)((range_lo) - 1U);
    goto L_15c7;
L_15d5:;
    acc = param_acq_ctrl_get(tmp_val, 0x3U, range_lo, mode_val);
    fp_acc = fp_val;
    status = (uint16_t)(int16_t)(fp_val);
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c68))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB592U, (uint16_t)(0x1c64))));
    data_seg = (uint16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c66)));
    fp_acc = (double)(int16_t)(status);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg), ((double)(int16_t)(status)));
    fp_acc = (double)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c6a)));
    fp_scale = ((double)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c6a))));
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c68))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB592U, (uint16_t)(0x1c64))));
    fp_acc = (double)(int16_t)(status);
    fp_acc = ((double)(int16_t)(status) / fp_scale);
    mem_fpu_wr32(data_seg, (uint16_t)(dst_reg + 4), (fp_acc));
    acc = (uint16_t)(meas_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c68))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xB592U, (uint16_t)(0x1c64))));
    acc = (uint16_t)(tmp_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg + 8), (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * B592:164D (phys 0xB6F6D..0xB701E, size=178B)
 * Task T16 dual-trace cursor monitor: fpu_scale (80287 FPU)
 * ============================================================================ */
uint16_t cursor_t16_fpu_scale_2(uint16_t meas_id, uint16_t chan_id)
{
    uint16_t cur_val = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xB592U, ext_seg = 0xB592U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)fp_tmp; (void)src_reg; (void)ext_seg;
    src_reg = (uint16_t)(0x001EU);
    ext_seg = 0x26BEU;
    dst_reg = (uint16_t)(0x001EU);
    data_seg = 0x26BEU;
    fp_acc = mem_fpu_rd32(0x26BEU, 0x0028U);
    fp_acc = (mem_fpu_rd32(0x26BEU, 0x0028U) - mem_fpu_rd32(0x26BEU, 0x001EU));
    fp_val = (fp_acc);
    acc = param_inst_master_get(0U, 0xBU, frame_bp - 0xc, 0x1130U);
    acc = param_cursor_cfg_get(slot_idx, 0x2EU, frame_bp - 0xa, 0x1130U);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sprintf_endptr(4U, meas_id, chan_id, 0x1CB9U, 0xB592U);
    tmp_val = (uint16_t)(acc);
    cur_val = (uint16_t)(data_reg);
L_16b5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x10) + 2U));
    if ((mem_rd8(data_seg, (uint16_t)(dst_reg - 1))) != (0x20U)) { goto L_16c3; }
    tmp_val = (uint16_t)((tmp_val) - 1U);
    goto L_16b5;
L_16c3:;
    acc = param_acq_ctrl_get(status, 0x3U, tmp_val, cur_val);
    fp_acc = (double)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c6a)));
    fp_scale = ((double)(int16_t)(mem_rd16(0xB592U, (uint16_t)(0x1c6a))));
    fp_acc = fp_val;
    fp_acc = (fp_val / fp_scale);
    dst_reg = (uint16_t)(0x001EU);
    data_seg = 0x26BEU;
    mem_fpu_wr32(0x26BEU, 0x0036U, (fp_acc));
    acc = (uint16_t)(status);
    mem_wr16(0x26BEU, 0x003AU, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CAD3:0000 (phys 0xCAD30..0xCAD4F, size=32B)
 * Task T19 round-robin waveform scheduler: set_state
 * ============================================================================ */
uint16_t wfm_sched_set_state(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x40U, 0x1U);
    mem_wr16(0x2878U, 0x0000U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CAD3:0020 (phys 0xCAD50..0xCAD6F, size=32B)
 * Task T19 round-robin waveform scheduler: set_state
 * ============================================================================ */
uint16_t wfm_sched_set_state_2(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_b(2U, 0x41U, 0x1U);
    mem_wr16(0x2878U, 0x0002U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CAD3:0040 (phys 0xCAD70..0xCAD93, size=36B)
 * Task T19 round-robin waveform scheduler: set_state
 * ============================================================================ */
uint16_t wfm_sched_set_state_3(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x42U, 0x8U, 0x1CU);
    mem_wr16(0x2878U, 0x0004U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CAD3:0064 (phys 0xCAD94..0xCADB7, size=36B)
 * Task T19 round-robin waveform scheduler: set_state
 * ============================================================================ */
uint16_t wfm_sched_set_state_4(void)
{
    uint16_t acc = 0U;
    acc = rom_ipc_queue_create_a(3U, 0x43U, 0x18U, 0x6U);
    mem_wr16(0x2878U, 0x0006U, (uint16_t)(acc));
    return acc;
}

/* ============================================================================
 * CAD3:00A8 (phys 0xCADD8..0xCB102, size=811B)
 * VRTX Task T19 8-slot round-robin waveform display/math scheduler loop
 * ============================================================================ */
uint16_t task_t19_wfm_scheduler(void)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCAD3U, ext_seg = 0xCAD3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)cur_val; (void)rec_off; (void)rec_seg;
    acc = dsp_copy_process();
    mem_wr16(0x2878U, 0x000AU, (uint16_t)(0x0U));
    mem_wr16(0x2878U, 0x000CU, (uint16_t)(0x0U));
    wfm_router_init();
    slot_idx = (uint16_t)(0x0U);
L_00d1:;
    if ((int16_t)(slot_idx) >= (int16_t)(0x8U)) { goto L_0124; }
    dst_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0xFFFFU));
    dst_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0xFFFFU));
    dst_reg = (uint16_t)(slot_idx);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
    slot_idx = (uint16_t)((slot_idx) + 1U);
    goto L_00d1;
L_0124:;
    mem_wr16(0x1897U, 0x048AU, (uint16_t)((mem_rd16(0x1897U, 0x048AU)) + 1U));
    acc = rom_vrtx_task_barrier(1U, mem_rd16(0x1897U, 0x048CU));
    mem_wr16(0x2878U, 0x0012U, (uint16_t)(0x0U));
    mem_wr16(0x2878U, 0x0010U, (uint16_t)(0xFFFFU));
    mem_wr16(0x2878U, 0x000EU, (uint16_t)(0x1U));
    mem_wr16(0x2878U, 0x0014U, (uint16_t)(0xFFFFU));
    mem_wr16(0x2878U, 0x0024U, (uint16_t)(0x1U));
L_0167:;
    acc = wfm_sched_process();
    if ((int16_t)(mem_rd16(0x2878U, 0x0010U)) >= (int16_t)(0x0U)) { goto L_0179; }
    goto L_034a;
L_0179:;
    dst_reg = (uint16_t)(mem_rd16(0x2878U, 0x0012U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb30))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb32)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb26)));
    dst_reg = (uint16_t)(mem_rd16(0x2878U, 0x0012U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb36)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg))) == (0x0U)) { goto L_01ad; }
    goto L_0345;
L_01ad:;
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    if ((acc) == (0x1U)) { goto L_01c9; }
    goto L_0345;
L_01c9:;
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) == (0x0U)) { goto L_01de; }
    goto L_0345;
L_01de:;
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 6))) != (0x0U)) { goto L_0240; }
    acc = wfm_stream_dispatch(status);
    acc = (uint16_t)(mem_rd16(0x2878U, 0x000AU));
    if ((acc) != (0x2U)) { goto L_022b; }
    mem_wr16(0x1FB5U, 0x0006U, (uint16_t)((mem_rd16(0x1FB5U, 0x0006U)) - 1U));
    if ((mem_rd16(0x1FB5U, 0x0006U)) != (0x0U)) { goto L_022b; }
    mem_wr16(0x2878U, 0x000AU, (uint16_t)(0x0U));
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2878U, 0x0008U));
L_022b:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2887U, 0x0004U), 0x1U);
    goto L_0269;
L_0240:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2887U, 0x0004U), 0x1U);
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x0U));
L_0269:;
    acc = wfm_router_process(status, acc, 0U);
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    cur_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
L_0298:;
    acc = math_dep_find_stream(0x7U, frame_bp - 2, 0x1130U, frame_bp - 6, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_031e; }
    acc = param_math_dep_get(slot_idx, 0x1U, frame_bp - 0x22, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_0298; }
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0xFFFFU)) { goto L_0298; }
    acc = (uint16_t)(limit_val);
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    acc = (uint16_t)((acc) + (frame_bp));
    data_reg = (uint16_t)(0x1130U);
    acc = (uint16_t)((acc) - (0x1EU));
    acc = param_math_dep_get(slot_idx, 0x2U, acc, data_reg);
    limit_val = (uint16_t)((limit_val) + 1U);
    dst_reg = (uint16_t)(status);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) + 1U));
    goto L_0298;
L_031e:;
    if ((int16_t)(limit_val) <= (int16_t)(0x0U)) { goto L_0334; }
    acc = wfm_router_ipc_send(limit_val, frame_bp - 0x1e, 0x1130U);
L_0334:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2887U, 0x0004U));
    goto L_034a;
L_0345:;
    acc = call_bank1_api(0xCAD3U, 0x0987U, 0U, 0U, 0U, 0U); /* wfm_sched_advance */
L_034a:;
    acc = (uint16_t)(mem_rd16(0x2878U, 0x000AU));
    if ((acc) == (0x1U)) { goto L_0359; }
    goto L_0167;
L_0359:;
    attr_val = (uint16_t)(0x0U);
    flags = (uint16_t)(0x0U);
L_0363:;
    if ((int16_t)(flags) >= (int16_t)(0xCU)) { goto L_03be; }
    dst_reg = (uint16_t)(flags);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb40))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb42)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_03b9; }
    acc = (uint16_t)(flags);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb48))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)((acc) + (mem_rd16(0xCAD3U, (uint16_t)(0xb44))));
    data_reg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb46)));
    rec_seg = (uint16_t)(acc);
    rec_off = (uint16_t)(data_reg);
    base_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2a)));
    ext_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2a) + 2U));
    src_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x2a)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x2a) + 2U));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg + 6)));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(ext_seg, (uint16_t)(base_reg + 0x10))));
    data_seg = (uint16_t)(mem_rd16(ext_seg, (uint16_t)(base_reg + 0x12)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg - 2)));
    if ((acc) != (0x8000U)) { goto L_03b9; }
    attr_val = (uint16_t)(0x1U);
    goto L_03be;
L_03b9:;
    flags = (uint16_t)((flags) + 1U);
    goto L_0363;
L_03be:;
    if ((attr_val) == (0x0U)) { goto L_03c7; }
    goto L_0167;
L_03c7:;
    mem_wr16(0x2878U, 0x000AU, (uint16_t)(0x2U));
    goto L_0167;
    return acc;
}

/* ============================================================================
 * CAD3:03D9 (phys 0xCB109..0xCB290, size=392B)
 * Task T19 round-robin waveform scheduler: process
 * ============================================================================ */
uint16_t wfm_sched_process(void)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCAD3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)limit_val;
L_03e1:;
    acc = rom_ipc_recv(5U, mem_rd16(0x2878U, 0x0004U), frame_bp - 6, 0x1130U, 0x6U, mem_rd16(0x2878U, 0x000EU));
    flags = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) == (cmp_rhs)) { goto L_042b; }
    if ((status) != (0x1U)) { goto L_042b; }
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2878U, 0x0000U));
    acc = rom_vrtx_task_barrier(1U, mem_rd16(0x2878U, 0x0002U));
L_042b:;
    acc = rom_ipc_recv(5U, mem_rd16(0x2878U, 0x0006U), frame_bp - 0xc, 0x1130U, 0x6U, 0U);
    rec_off = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0450; }
    goto L_0549;
L_0450:;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2887U, 0x0004U), 0x1U);
    if ((tmp_val) != (0x1U)) { goto L_049e; }
    acc = (uint16_t)(cur_val);
    rec_seg = (uint16_t)(acc);
    dst_reg = (uint16_t)(rec_seg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (rec_seg)) { goto L_048a; }
    goto L_053a;
L_048a:;
    dst_reg = (uint16_t)(rec_seg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x1U));
    goto L_053a;
L_049e:;
    if ((tmp_val) == (0x2U)) { goto L_04a7; }
    goto L_053a;
L_04a7:;
    attr_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x0U);
L_04b1:;
    acc = math_dep_find_stream(0x1U, frame_bp - 0xe, 0x1130U, frame_bp - 0x12, 0x1130U);
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_053a; }
    acc = param_math_dep_get(step_cnt, 0x7U, frame_bp - 0x18, 0x1130U);
    acc = param_math_dep_get(step_cnt, 0x2U, frame_bp - 0x1a, 0x1130U);
    acc = (uint16_t)(cur_val);
    if ((acc) != (chan_idx)) { goto L_04b1; }
    dst_reg = (uint16_t)(rec_seg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (rec_seg)) { goto L_04b1; }
    dst_reg = (uint16_t)(rec_seg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    if ((int16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) <= (int16_t)(0x0U)) { goto L_04b1; }
    dst_reg = (uint16_t)(rec_seg);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) - 1U));
    goto L_04b1;
L_053a:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2887U, 0x0004U));
L_0549:;
    if ((flags) == (0x0U)) { goto L_0552; }
    goto L_03e1;
L_0552:;
    if ((rec_off) == (0x0U)) { goto L_055b; }
    goto L_03e1;
L_055b:;
    return acc;
}

/* ============================================================================
 * CAD3:0561 (phys 0xCB291..0xCB4A1, size=529B)
 * Task T19 round-robin waveform scheduler: coord
 * ============================================================================ */
uint16_t wfm_sched_coord(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, cnt_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCAD3U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)slot_idx;
    acc = rom_vrtx_sem_pend(2U, mem_rd16(0x2887U, 0x0004U), 0x1U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_057e:;
    if ((int16_t)(src_reg) > (int16_t)(mem_rd16(0x2878U, 0x0010U))) { goto L_05a2; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb30))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb32)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (wfm_id)) { goto L_059f; }
    goto L_075d;
L_059f:;
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_057e;
L_05a2:;
    mem_wr16(0x2878U, 0x0010U, (uint16_t)((mem_rd16(0x2878U, 0x0010U)) + 1U));
    mem_wr16(0x2878U, 0x000EU, (uint16_t)(0x0U));
    dst_reg = (uint16_t)(mem_rd16(0x2878U, 0x0010U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb30))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb32)));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    acc = param_wfm_attr_get(wfm_id, 0x8U, frame_bp - 0xa, 0x1130U);
    if ((limit_val) != (0x3U)) { goto L_05fd; }
    dst_reg = (uint16_t)(mem_rd16(0x2878U, 0x0010U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb36)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x1U));
    goto L_0614;
L_05fd:;
    dst_reg = (uint16_t)(mem_rd16(0x2878U, 0x0010U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb36)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(0x0U));
L_0614:;
    dst_reg = (uint16_t)(wfm_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    acc = (uint16_t)(wfm_id);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    dst_reg = (uint16_t)(wfm_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(wfm_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)(0x0U));
    dst_reg = (uint16_t)(wfm_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 6), (uint16_t)(0x1U));
    acc = wfm_router_unsubscribe_all_impl(wfm_id, mem_rd16(0x2878U, 0x0006U), 0x1U);
    slot_idx = (uint16_t)(0x0U);
L_0678:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 4, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_06f3; }
    acc = param_math_dep_get(status, 0x1U, frame_bp - 8, 0x1130U);
    if ((tmp_val) != (0x0U)) { goto L_0678; }
    acc = param_math_dep_get(status, 0x2U, frame_bp - 6, 0x1130U);
    acc = wfm_router_subscribe_impl(cur_val, mem_rd16(0x2878U, 0x0006U), 0x2U, 0x1U);
    dst_reg = (uint16_t)(wfm_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 4), (uint16_t)((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) + 1U));
    goto L_0678;
L_06f3:;
    dst_reg = (uint16_t)(wfm_id);
    cnt_reg = (uint16_t)((cnt_reg & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << (((uint8_t)(cnt_reg & 0xFFU)) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb18))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb1a)));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 4))) != (0x0U)) { goto L_0729; }
    dst_reg = (uint16_t)(mem_rd16(0x2878U, 0x0010U));
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb34))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb36)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x1U)) { goto L_0729; }
    acc = rom_fatal_trap(0U);
L_0729:;
    slot_idx = (uint16_t)(0x1U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0730:;
    if ((int16_t)(src_reg) > (int16_t)(mem_rd16(0x2878U, 0x0010U))) { goto L_075d; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCAD3U, (uint16_t)(0xb30))));
    data_seg = (uint16_t)(mem_rd16(0xCAD3U, (uint16_t)(0xb32)));
    acc = param_trace_desc_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x24U, frame_bp - 4, 0x1130U);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0730;
L_075d:;
    acc = rom_vrtx_sem_post(1U, mem_rd16(0x2887U, 0x0004U));
    return acc;
}

/* ============================================================================
 * CB88:0000 (phys 0xCB880..0xCBA51, size=466B)
 * Waveform scheduler slot manager: ipc_send
 * ============================================================================ */
uint16_t wfm_sched_slot_ipc_send(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)chan_idx; (void)cur_val; (void)err_code; (void)mode_val; (void)range_hi; (void)range_lo; (void)rec_off; (void)slot_idx; (void)tmp_val;
    cur_val = (uint16_t)(0x0U);
L_000d:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 8, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_002d; }
    goto L_01ca;
L_002d:;
    acc = param_math_dep_get(status, 0x1U, frame_bp - 0xe, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_000d; }
    acc = param_math_dep_get(status, 0x2U, frame_bp - 0x10, 0x1130U);
    acc = param_trace_base_get(attr_val, 0x3U, frame_bp - 0x12, 0x1130U);
    if ((buf_off) == (0x1U)) { goto L_0078; }
    goto L_0105;
L_0078:;
    acc = wfm_sched_slot_process(wfm_id, attr_val);
    if ((acc) != (0x1U)) { goto L_000d; }
    acc = param_trace_base_get(attr_val, 0x9U, frame_bp - 0x16, 0x1130U);
    acc = wfm_sched_slot_ipc_send_2(attr_val, rec_seg, flags, 0U);
    mem_wr16(0x2880U, 0x0000U, (uint16_t)((mem_rd16(0x2880U, 0x0000U)) + 1U));
    acc = (uint16_t)(mem_rd16(0x2880U, 0x0000U));
    if ((acc) != (0x1U)) { goto L_00da; }
    rec_off = (uint16_t)(0x2U);
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0x14, 0x1130U);
L_00da:;
    range_lo = (uint16_t)(0x43U);
    acc = (uint16_t)(flags);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(0x2U);
L_00ea:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x1c, 0x1130U, 0x6U, 0U);
    goto L_000d;
L_0105:;
    acc = wfm_sched_slot_process(wfm_id, attr_val);
    if ((acc) == (0x1U)) { goto L_011b; }
    goto L_01b7;
L_011b:;
    acc = (uint16_t)(mem_rd16(0x2880U, 0x0000U));
    if ((acc) != (0x1U)) { goto L_0140; }
    rec_off = (uint16_t)(0x1U);
    acc = param_timebase_set(0U, 0xDU, frame_bp - 0x14, 0x1130U);
L_0140:;
    err_code = (uint16_t)(0x1DU);
    acc = (uint16_t)(attr_val);
    range_hi = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x20, 0x1130U, 0x4U, 0U);
    mem_wr16(0x2880U, 0x0000U, (uint16_t)((mem_rd16(0x2880U, 0x0000U)) - 1U));
    tmp_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x1U);
L_0174:;
    acc = trace_base_process(0x3U, frame_bp - 0x12, 0x1130U, frame_bp - 0xa, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_019b; }
    if ((acc) == (attr_val)) { goto L_0174; }
    limit_val = (uint16_t)(0x0U);
L_019b:;
    if ((limit_val) != (0x0U)) { goto L_01a4; }
    goto L_000d;
L_01a4:;
    range_lo = (uint16_t)(0x43U);
    acc = (uint16_t)(flags);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(0x0U);
    goto L_00ea;
L_01b7:;
    range_lo = (uint16_t)(0x43U);
    acc = (uint16_t)(flags);
    mode_val = (uint16_t)(acc);
    chan_idx = (uint16_t)(0x1U);
    goto L_00ea;
L_01ca:;
    acc = (uint16_t)((acc) - (acc));
    return acc;
}

/* ============================================================================
 * CB88:01D2 (phys 0xCBA52..0xCBBB7, size=358B)
 * Waveform scheduler slot manager: ipc_send (80287 FPU)
 * ============================================================================ */
uint16_t wfm_sched_slot_ipc_send_2(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)chan_idx; (void)cur_val; (void)flags; (void)limit_val; (void)rec_seg; (void)slot_idx; (void)status; (void)step_cnt; (void)tmp_val; (void)fp_tmp;
    if ((sample_cnt) == (0x0U)) { goto L_01e8; }
    acc = (uint16_t)(wfm_id);
    acc = (uint16_t)((acc) + (0x4U));
    goto L_01eb;
L_01e8:;
    acc = (uint16_t)(wfm_id);
L_01eb:;
    range_lo = (uint16_t)(acc);
    if ((sample_cnt) == (0x0U)) { goto L_01f9; }
    acc = (uint16_t)(0xFFU);
    goto L_01fc;
L_01f9:;
    acc = (uint16_t)(wfm_id);
L_01fc:;
    range_hi = (uint16_t)(acc);
    if ((buf_off) != (0x0U)) { goto L_0234; }
    tmp_val = (uint16_t)(0x1EU);
    acc = (uint16_t)(range_lo);
    cur_val = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)(range_hi);
    status = (uint16_t)(acc);
    acc = (uint16_t)(frame_bp - 8);
L_0227:;
    acc = rom_ipc_send(2U, 0xF00DU, acc);
    goto L_032f;
L_0234:;
    if ((sample_cnt) != (0x0U)) { goto L_0253; }
    acc = param_trace_base_get(wfm_id, 0xAU, frame_bp - 0x5a, 0x1130U);
    err_code = (uint16_t)((err_code) - 1U);
    goto L_0259;
L_0253:;
    acc = (uint16_t)(wfm_id);
    err_code = (uint16_t)(acc);
L_0259:;
    acc = scale_eng_copy_buf(err_code, frame_bp - 0x54, 0x1130U);
    acc = (uint16_t)((acc) | (acc));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0275; }
    acc = rom_fatal_trap(0U);
    goto L_0332;
L_0275:;
    if ((mode_val) == (0x1U)) { goto L_027e; }
    goto L_031c;
L_027e:;
    flags = (uint16_t)(0x15U);
    acc = (uint16_t)(range_lo);
    attr_val = (uint16_t)(acc);
    acc = (uint16_t)(buf_seg);
    step_cnt = (uint16_t)(acc);
    acc = (uint16_t)(range_hi);
    limit_val = (uint16_t)(acc);
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 0x10, 0x1130U, 0x8U, 0U);
    if ((sample_cnt) == (0x0U)) { goto L_0332; }
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = trig_lvl_fpu_compare_2(0U, 0U, 0U, 0U);
    fp_val = (fp_val);
    chan_idx = (uint16_t)(0x1CU);
    acc = (uint16_t)(range_lo);
    rec_seg = (uint16_t)(acc);
    fp_acc = mem_fpu_rd64_bits(mem_rd64(0xCB88U, (uint16_t)(0x464)));
    fp_acc = (mem_fpu_rd64_bits(mem_rd64(0xCB88U, (uint16_t)(0x464))) * fp_val);
    fp_val = (fp_acc);
    fp_acc = fp_val;
    acc = rom_fpu_check_exception(0U);
    acc = rom_sub_F7CB_0009(2U, frame_bp - 0x18, 0x1130U);
    if ((mem_rd16(0xA85CU, 0x0872U)) == (0x0U)) { goto L_030e; }
    acc = probe_cfg_eval_3(frame_bp - 0x18, 0x1130U);
L_030e:;
    acc = (uint16_t)(frame_bp - 0x1c);
    goto L_0227;
L_031c:;
    acc = scale_eng_ipc_send_3(frame_bp - 0x54, 0x1130U, range_lo, buf_seg, range_hi);
L_032f:;
L_0332:;
    return acc;
}

/* ============================================================================
 * CB88:0338 (phys 0xCBBB8..0xCBC6A, size=179B)
 * Waveform scheduler slot manager: ipc_send
 * ============================================================================ */
uint16_t wfm_sched_slot_ipc_send_3(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)wfm_id; (void)cur_val; (void)limit_val; (void)slot_idx; (void)status;
    limit_val = (uint16_t)(0x0U);
L_0345:;
    acc = math_dep_find_stream(0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 0xa, 0x1130U);
    tmp_val = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0365; }
    goto L_03e5;
L_0365:;
    acc = param_math_dep_get(tmp_val, 0x1U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_0345; }
    acc = param_math_dep_get(tmp_val, 0x2U, frame_bp - 0xe, 0x1130U);
    acc = param_trace_base_get(attr_val, 0x3U, frame_bp - 0x10, 0x1130U);
    cur_val = (uint16_t)(0x43U);
    acc = (uint16_t)(flags);
    slot_idx = (uint16_t)(acc);
    if ((buf_off) != (0x4U)) { goto L_03bf; }
    status = (uint16_t)(0x1U);
    goto L_03ca;
L_03bf:;
    if ((buf_off) != (0x8U)) { goto L_03ca; }
    status = (uint16_t)(0x2U);
L_03ca:;
    acc = rom_ipc_send(5U, 0xF00DU, frame_bp - 6, 0x1130U, 0x6U, 0U);
    goto L_0345;
L_03e5:;
    return acc;
}

/* ============================================================================
 * CB88:03EB (phys 0xCBC6B..0xCBCDE, size=116B)
 * Waveform scheduler slot manager: process
 * ============================================================================ */
uint16_t wfm_sched_slot_process(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)limit_val; (void)slot_idx;
    src_reg = (uint16_t)(wfm_id);
    dst_reg = (uint16_t)(buf_off);
    limit_val = (uint16_t)(0x0U);
    slot_idx = (uint16_t)(0x0U);
L_0403:;
    acc = math_dep_find_stream(0x1U, frame_bp - 4, 0x1130U, frame_bp - 0xa, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0456; }
    acc = param_math_dep_get(status, 0x2U, frame_bp - 6, 0x1130U);
    if ((dst_reg) != (cur_val)) { goto L_0403; }
    acc = param_math_dep_get(status, 0x7U, frame_bp - 8, 0x1130U);
    if ((src_reg) == (tmp_val)) { goto L_0403; }
    acc = (uint16_t)((acc) - (acc));
    goto L_0459;
L_0456:;
    acc = (uint16_t)(0x1U);
L_0459:;
    return acc;
}

/* ============================================================================
 * CBCF:0000 (phys 0xCBCF0..0xCBD16, size=39B)
 * Waveform scheduler synchronization: dispatch (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_sched_sync_dispatch(void)
{
    uint16_t acc = 0U, base_reg = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xCBCFU, ext_seg = 0xCBCFU;
    (void)base_reg; (void)ext_seg;
    dst_reg = (uint16_t)(0x000AU);
    data_seg = 0x2881U;
    base_reg = (uint16_t)(0x0004U);
    ext_seg = 0x2881U;
    src_reg = (uint16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x692)));
    dst_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(src_reg)));
    dst_reg = (uint16_t)((dst_reg) - 1U);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2881U, 0x0004U)));
    data_seg = (uint16_t)(mem_rd16(0x2881U, 0x0006U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(data_seg, (uint16_t)(dst_reg))) & 0xFFU));
    return acc;
}

/* ============================================================================
 * CBCF:0027 (phys 0xCBD17..0xCBD26, size=16B)
 * Waveform scheduler synchronization: get_state
 * ============================================================================ */
uint16_t wfm_sched_sync_get_state(void)
{
    uint16_t acc = 0U;
    mem_wr16(0x2881U, 0x000AU, (uint16_t)((mem_rd16(0x2881U, 0x000AU)) - 1U));
    return acc;
}

/* ============================================================================
 * CBCF:0037 (phys 0xCBD27..0xCBD64, size=62B)
 * Waveform scheduler synchronization: eval
 * ============================================================================ */
uint16_t wfm_sched_sync_eval(void)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, data_seg = 0xCBCFU, ext_seg = 0xCBCFU;
    (void)status; (void)src_reg; (void)ext_seg;
    acc = (uint16_t)(mem_rd16(0x2881U, 0x000CU));
    status = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x2881U;
    dst_reg = (uint16_t)((dst_reg) + (acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x2881U, 0x000EU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    mem_wr16(0x2881U, 0x000CU, (uint16_t)((mem_rd16(0x2881U, 0x000CU)) + 1U));
    src_reg = (uint16_t)(0x000CU);
    ext_seg = 0x2881U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x2881U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2881U, 0x000CU)));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    return acc;
}

/* ============================================================================
 * CBCF:0075 (phys 0xCBD65..0xCBD98, size=52B)
 * Waveform scheduler synchronization: eval
 * ============================================================================ */
uint16_t wfm_sched_sync_eval_2(void)
{
    uint16_t acc = 0U;
    acc = (uint16_t)((acc) - (acc));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0002U, (uint16_t)(0xFFFFU));
    mem_wr16(0x2881U, 0x000AU, (uint16_t)(0x0U));
    mem_wr16(0x2881U, 0x0012U, (uint16_t)(0x0U));
    return acc;
}

/* ============================================================================
 * CBCF:00A9 (phys 0xCBD99..0xCBDE3, size=75B)
 * Waveform scheduler synchronization: process
 * ============================================================================ */
uint16_t wfm_sched_sync_process(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx;
    slot_idx = (uint16_t)(0x0U);
    acc = math_fn_info_dispatch(0x1U, wfm_id, buf_off, frame_bp - 4, 0x1130U);
    status = (uint16_t)(acc);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_00eb; }
    acc = param_ro_info_get(status, 0x1U, wfm_id, buf_off);
L_00eb:;
    acc = (uint16_t)(status);
    return acc;
}

/* ============================================================================
 * CBCF:00F4 (phys 0xCBDE4..0xCBE10, size=45B)
 * Waveform scheduler synchronization: process
 * ============================================================================ */
uint16_t wfm_sched_sync_process_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    (void)slot_idx; (void)status;
    slot_idx = (uint16_t)(0x0U);
    acc = fpu_const_process_2(0x1U, wfm_id, buf_off, frame_bp - 4, 0x1130U);
    status = (uint16_t)(acc);
    return acc;
}

/* ============================================================================
 * CBCF:0121 (phys 0xCBE11..0xCC2C5, size=1205B)
 * Waveform scheduler synchronization: dispatch (80287 FPU) (jump-table dispatch)
 * ============================================================================ */
uint16_t wfm_sched_sync_dispatch_2(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, base_reg = 0U, cnt_reg = 0U, data_reg = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCBCFU, ext_seg = 0xCBCFU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)attr_val; (void)flags; (void)rec_off; (void)fp_acc; (void)fp_tmp; (void)ext_seg;
    src_reg = (uint16_t)((src_reg) - (src_reg));
    mem_wr16(0x2881U, 0x000CU, (uint16_t)(0x0U));
    mem_wr8(0x2881U, 0x001CU, (uint8_t)(0x0U));
    mem_wr16(0x2881U, 0x0014U, (uint16_t)(0x0U));
    mem_wr16(0x2881U, 0x0016U, (uint16_t)(0x0U));
    fp_acc = 0.0;
    mem_fpu_wr32(0x2881U, 0x0018U, (0.0));
L_0151:;
    acc = wfm_sched_sync_dispatch();
    mem_wr8(0x2881U, 0x000EU, (uint8_t)((uint8_t)(acc & 0xFFU)));
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    acc = (uint16_t)(mem_rd16(0xCBCFU, (uint16_t)(dst_reg + 0x6c2)));
    cur_val = (uint16_t)(acc);
    tmp_val = (uint16_t)(0x0U);
L_016e:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xCBCFU, (uint16_t)(base_reg + 0x6da))) & 0xFFU));
    dst_reg = (uint16_t)(acc);
    if ((src_reg) != (dst_reg)) { goto L_01bb; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x000EU);
    data_seg = 0x2881U;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xCBCFU, (uint16_t)(base_reg + 0x6db))) & 0xFFU));
    if ((int16_t)((uint8_t)(acc & 0xFFU)) > (int16_t)(mem_rd8(0x2881U, 0x000EU))) { goto L_01b6; }
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    base_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xCBCFU, (uint16_t)(base_reg + 0x6dc))) & 0xFFU));
    if ((int16_t)((uint8_t)(acc & 0xFFU)) < (int16_t)(mem_rd8(0x2881U, 0x000EU))) { goto L_01b6; }
    tmp_val = (uint16_t)(0x1U);
    goto L_01bb;
L_01b6:;
    cur_val = (uint16_t)((cur_val) + 1U);
    goto L_016e;
L_01bb:;
    if ((tmp_val) != (0x0U)) { goto L_01eb; }
    mem_wr16(0x2881U, 0x0012U, (uint16_t)(0x11U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x2881U, 0x000EU)) & 0xFFU));
    mem_wr16(0x2881U, 0x0014U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0x1U));
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0x9CU));
L_01eb:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xCBCFU, (uint16_t)(dst_reg + 0x6de))) & 0xFFU));
    mem_wr16(0x2881U, 0x0012U, (uint16_t)(acc));
    if ((uint16_t)(acc) <= (uint16_t)(0x11U)) { goto L_020a; }
    goto L_0495;
L_020a:;
    acc = (uint16_t)(((uint16_t)(acc) << ((0x1U) & 15U)));
    base_reg = (uint16_t)(acc);
    switch (base_reg >> 1) {
    case 0U: goto L_0473;
    case 1U: goto L_0468;
    case 2U: goto L_0495;
    case 3U: goto L_0495;
    case 4U: goto L_0281;
    case 5U: goto L_0495;
    case 6U: goto L_0334;
    case 7U: goto L_040f;
    case 8U: goto L_035b;
    case 9U: goto L_0495;
    case 10U: goto L_0495;
    case 11U: goto L_02c4;
    case 12U: goto L_0495;
    case 13U: goto L_03ca;
    case 14U: goto L_0495;
    case 15U: goto L_0353;
    case 16U: goto L_0495;
    case 17U: goto L_044e;
    default: break;
    }
L_0237:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0254; }
    mem_wr16(0x2881U, 0x000CU, (uint16_t)(0x0U));
    base_reg = (uint16_t)(0x000CU);
    ext_seg = 0x2881U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x2881U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2881U, 0x000CU)));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
L_0254:;
    acc = (uint16_t)(mem_rd16(0x2881U, 0x000CU));
    if ((acc) == (0xAU)) { goto L_0263; }
    goto L_0151;
L_0263:;
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0x4U));
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0x9DU));
    mem_wr16(0x2881U, 0x0012U, (uint16_t)(0x11U));
    goto L_05d0;
L_0281:;
    acc = wfm_sched_sync_get_state();
    acc = wfm_sched_sync_process_2(mem_rd16(0xCBCFU, (uint16_t)(0x69e)), mem_rd16(0xCBCFU, (uint16_t)(0x6a0)));
    mem_wr16(0x2881U, 0x0014U, (uint16_t)(acc));
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_02a6; }
    goto L_05d0;
L_02a6:;
    mem_wr16(0x2881U, 0x0012U, (uint16_t)(0x11U));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0x2U));
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0x9DU));
    goto L_05d0;
L_02c4:;
    acc = (uint16_t)(mem_rd16(0x2881U, 0x000CU));
    rec_off = (uint16_t)(acc);
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x2881U;
    dst_reg = (uint16_t)((dst_reg) + (acc));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x2881U, 0x000EU)) & 0xFFU));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)((uint8_t)(acc & 0xFFU)));
    mem_wr16(0x2881U, 0x000CU, (uint16_t)((mem_rd16(0x2881U, 0x000CU)) + 1U));
    base_reg = (uint16_t)(0x000CU);
    ext_seg = 0x2881U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x2881U;
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0x2881U, 0x000CU)));
    mem_wr8(data_seg, (uint16_t)(dst_reg), (uint8_t)(0x0U));
    acc = wfm_sched_sync_process(mem_rd16(0xCBCFU, (uint16_t)(0x69e)), mem_rd16(0xCBCFU, (uint16_t)(0x6a0)));
    mem_wr16(0x2881U, 0x0014U, (uint16_t)(acc));
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0316; }
    goto L_05d0;
L_0316:;
    mem_wr16(0x2881U, 0x0012U, (uint16_t)(0x11U));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0x3U));
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0xA9U));
    goto L_05d0;
L_0334:;
    acc = wfm_sched_sync_get_state();
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xCBCFU, (uint16_t)(dst_reg + 0x6df))) & 0xFFU));
L_0349:;
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x2881U;
L_034e:;
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    goto L_05d0;
L_0353:;
    acc = wfm_sched_sync_get_state();
    goto L_05d0;
L_035b:;
    acc = wfm_sched_sync_get_state();
    acc = (uint16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x69e)));
    acc = (uint16_t)((acc) + (0x3U));
    acc = rom_sub_F818_0000(2U, acc, mem_rd16(0xCBCFU, (uint16_t)(0x6a0)));
    limit_val = (uint16_t)(acc);
    if ((int16_t)(limit_val) < (int16_t)(0x1U)) { goto L_03bf; }
    if ((int16_t)(limit_val) > (int16_t)(0x100U)) { goto L_03bf; }
    acc = param_wfm_store_get(limit_val, 0xDU, frame_bp - 0xe, 0x1130U);
    if ((step_cnt) != (0x0U)) { goto L_03b5; }
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0x10EU));
L_03a9:;
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0xAU));
    goto L_05d0;
L_03b5:;
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x2881U;
    acc = (uint16_t)(limit_val);
    goto L_034e;
L_03bf:;
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0x101U));
    goto L_03a9;
L_03ca:;
    acc = ll1_parser_eval_2(wfm_id, buf_off);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    acc = (uint16_t)((acc) | (data_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_03e5; }
    goto L_04b4;
L_03e5:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) == (0x6U)) { goto L_03f2; }
    goto L_04b4;
L_03f2:;
    acc = wfm_sched_sync_get_state();
    cur_val = (uint16_t)((cur_val) + 1U);
L_03fa:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xCBCFU, (uint16_t)(dst_reg + 0x6dd))) & 0xFFU));
    src_reg = (uint16_t)(acc);
    goto L_0237;
L_040f:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp - 0x12)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp - 0x12) + 2U));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    if ((acc) != (0x6U)) { goto L_044e; }
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    status = (uint16_t)(acc);
    acc = wfm_sched_sync_get_state();
    acc = (uint16_t)(status);
    base_reg = (uint16_t)(0x438U);
    cnt_reg = (uint16_t)(0x5U);
L_042d:;
    base_reg = (uint16_t)((base_reg) + 1U);
    base_reg = (uint16_t)((base_reg) + 1U);
    cmp_lhs = (uint16_t)(acc); cmp_rhs = (uint16_t)(mem_rd16(0xCBCFU, (uint16_t)(base_reg)));
    if (--cnt_reg != 0U) { goto L_042d; }
    if ((cmp_lhs) != (cmp_rhs)) { goto L_044e; }
    mem_wr16(data_seg, (uint16_t)(base_reg), (uint16_t)((mem_rd16(data_seg, (uint16_t)(base_reg))) + 1U));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)((acc >> 8) & 0xFFU))));
    mem_wr8(data_seg, (uint16_t)(base_reg), (uint8_t)((mem_rd8(data_seg, (uint16_t)(base_reg))) + ((uint8_t)(acc & 0xFFU))));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + ((uint8_t)(data_reg & 0xFFU))) & 0xFFU));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(((uint8_t)(acc & 0xFFU)) + (0x55U)) & 0xFFU));
    acc = (uint16_t)((acc) + (0x555U));
    acc = (uint16_t)((acc) + (0x555U));
L_044e:;
    acc = wfm_sched_sync_eval();
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0x4U));
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0x9CU));
    goto L_05d0;
L_0468:;
    mem_wr8(0x2881U, 0x001CU, (uint8_t)(0x0U));
    goto L_05d0;
L_0473:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    if ((mem_rd8(0xCBCFU, (uint16_t)(dst_reg + 0x6df))) != (0x2U)) { goto L_048d; }
    acc = wfm_sched_sync_get_state();
    goto L_03fa;
L_048d:;
    acc = wfm_sched_sync_eval();
    goto L_03fa;
L_0495:;
    acc = (uint16_t)(cur_val);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6ba))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0xCBCFU, (uint16_t)(dst_reg + 0x6df))) & 0xFFU));
    mem_wr16(0x2881U, 0x0014U, (uint16_t)(acc));
    acc = wfm_sched_sync_eval();
    goto L_05d0;
L_04b4:;
    base_reg = (uint16_t)(0x000EU);
    ext_seg = 0x2881U;
    dst_reg = (uint16_t)(0x001CU);
    data_seg = 0x2881U;
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x2881U, 0x000EU)) & 0xFFU));
    mem_wr8(0x2881U, 0x001CU, (uint8_t)((uint8_t)(acc & 0xFFU)));
    mem_wr8(0x2881U, 0x001DU, (uint8_t)(0x0U));
    acc = (uint16_t)((acc & 0xFF00U) | ((uint16_t)(mem_rd8(0x2881U, 0x001CU)) & 0xFFU));
    acc = (uint16_t)((acc) - (0x30U));
    goto L_0349;
    acc = (uint16_t)(mem_rd16(0x2881U, 0x000CU));
    if ((int16_t)(acc) <= (int16_t)(0x1U)) { goto L_04f2; }
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2881U;
    acc = (uint16_t)(status);
    mem_wr16(0x2881U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0xFFU));
    goto L_05c7;
L_04f2:;
    acc = rom_sub_F818_0000(2U, mem_rd16(0xCBCFU, (uint16_t)(0x69e)), mem_rd16(0xCBCFU, (uint16_t)(0x6a0)));
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(slot_idx) < (int16_t)(0x1U)) { goto L_0540; }
    if ((int16_t)(slot_idx) > (int16_t)(0x8U)) { goto L_0540; }
    acc = (uint16_t)((acc) + (status));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6c0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCBCFU, (uint16_t)(0x6bc))));
    data_seg = (uint16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6be)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_0540; }
L_052d:;
    dst_reg = (uint16_t)(0x0014U);
    data_seg = 0x2881U;
    acc = (uint16_t)(status);
    mem_wr16(0x2881U, 0x0014U, (uint16_t)(acc));
    acc = (uint16_t)(slot_idx);
    mem_wr16(0x2881U, 0x0016U, (uint16_t)(acc));
    goto L_05d0;
L_0540:;
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2881U;
    acc = (uint16_t)(status);
    mem_wr16(0x2881U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0xFEU));
    goto L_05c7;
    acc = (uint16_t)(mem_rd16(0x2881U, 0x000CU));
    if ((int16_t)(acc) <= (int16_t)(0x2U)) { goto L_0576; }
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2881U;
    acc = (uint16_t)(status);
    mem_wr16(0x2881U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0xFDU));
    goto L_05c7;
L_0576:;
    acc = rom_sub_F818_0000(2U, mem_rd16(0xCBCFU, (uint16_t)(0x69e)), mem_rd16(0xCBCFU, (uint16_t)(0x6a0)));
    slot_idx = (uint16_t)(acc);
    if ((int16_t)(slot_idx) < (int16_t)(0x1U)) { goto L_05b4; }
    if ((int16_t)(slot_idx) > (int16_t)(0x20U)) { goto L_05b4; }
    acc = (uint16_t)((acc) + (status));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6c0))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCBCFU, (uint16_t)(0x6bc))));
    data_seg = (uint16_t)(mem_rd16(0xCBCFU, (uint16_t)(0x6be)));
    if (((mem_rd16(data_seg, (uint16_t)(dst_reg))) & (0x100U)) == (0U)) { goto L_05b4; }
    goto L_052d;
L_05b4:;
    dst_reg = (uint16_t)(0x0002U);
    data_seg = 0x2881U;
    acc = (uint16_t)(status);
    mem_wr16(0x2881U, 0x0002U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0000U, (uint16_t)(0xFCU));
L_05c7:;
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0x107U));
L_05d0:;
    return acc;
}

/* ============================================================================
 * CBCF:05D6 (phys 0xCC2C6..0xCC381, size=188B)
 * Waveform scheduler synchronization: coord
 * ============================================================================ */
uint16_t wfm_sched_sync_coord(uint16_t wfm_id, uint16_t buf_off, uint16_t buf_seg, uint16_t sample_cnt, uint16_t scale_idx)
{
    uint16_t status = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCBCFU;
    (void)wfm_id;
    acc = wfm_sched_sync_eval_2();
    acc = ll1_parser_set_state(sample_cnt, scale_idx);
    acc = (uint16_t)(buf_off);
    data_reg = (uint16_t)(buf_seg);
    mem_wr16(0x2881U, 0x0004U, (uint16_t)(acc));
    mem_wr16(0x2881U, 0x0006U, (uint16_t)(data_reg));
L_0601:;
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = wfm_sched_sync_dispatch_2(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)));
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    acc = ll1_parser_copy_buf(mem_rd16(data_seg, (uint16_t)(dst_reg)), mem_rd16(data_seg, (uint16_t)(dst_reg + 2)), mem_rd16(0xCBCFU, (uint16_t)(0x6b2)), mem_rd16(0xCBCFU, (uint16_t)(0x6b4)), frame_bp - 8, 0x1130U);
    dst_reg = (uint16_t)(mem_rd16(0x1130U, (uint16_t)(frame_bp + 0x10)));
    data_seg = mem_rd16(0x1130U, (uint16_t)((frame_bp + 0x10) + 2U));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    mem_wr16(data_seg, (uint16_t)(dst_reg + 2), (uint16_t)(data_reg));
    if ((status) == (0x0U)) { goto L_0657; }
    mem_wr16(0x2881U, 0x0008U, (uint16_t)(0xA0U));
    acc = ll1_parser_set_state(sample_cnt, scale_idx);
    goto L_066d;
L_0657:;
    acc = (uint16_t)(mem_rd16(0x2881U, 0x0012U));
    if ((acc) == (0x10U)) { goto L_066d; }
    if ((acc) == (0x11U)) { goto L_066d; }
    if ((acc) != (0x1U)) { goto L_0601; }
L_066d:;
    if ((mem_rd16(0x2881U, 0x0008U)) == (0x0U)) { goto L_0685; }
    acc = ll1_parser_set_state(sample_cnt, scale_idx);
L_0685:;
    acc = (uint16_t)(mem_rd16(0x2881U, 0x0008U));
    return acc;
}

/* ============================================================================
 * CC53:0000 (phys 0xCC530..0xCC572, size=67B)
 * Waveform scheduler queue helper: process
 * ============================================================================ */
uint16_t wfm_sched_q_process(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t status = 0U;
    uint16_t acc = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    acc = rom_sub_F117_0367(2U, wfm_id, buf_off);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_003a; }
    acc = wfm_sched_q_get_state();
    acc = rom_sub_F117_0367(2U, wfm_id, buf_off);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_003a; }
    acc = (uint16_t)(0xFFFFU);
    goto L_003d;
L_003a:;
    acc = (uint16_t)(status);
L_003d:;
    return acc;
}

/* ============================================================================
 * CC53:0043 (phys 0xCC573..0xCC5A8, size=54B)
 * Waveform scheduler queue helper: get_state
 * ============================================================================ */
uint16_t wfm_sched_q_get_state(void)
{
    uint16_t acc = 0U;
    acc = wfm_attr_ipc_send_2();
    acc = rom_display_lock_update(0U);
    acc = rom_sub_F117_0997(0U);
    acc = trace_base_process_2();
    acc = wfm_store_eval_4();
    acc = trig_src_eval_3();
    acc = channel_cfg_eval_3();
    acc = wfm_attr_eval_3();
    acc = rom_display_unlock_update(0U);
    return acc;
}

/* ============================================================================
 * CC5B:0000 (phys 0xCC5B0..0xCCA40, size=1169B)
 * Waveform scheduler control helper: copy_buf (80287 FPU)
 * ============================================================================ */
uint16_t wfm_sched_ctl_copy_buf(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cfg_word = 0U;
    uint16_t chan_idx = 0U;
    uint16_t col_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t dst_idx = 0U;
    uint16_t entry_id = 0U;
    uint16_t err_code = 0U;
    uint16_t flags = 0U;
    double fp_scale = 0.0;
    double fp_val = 0.0;
    uint16_t limit_val = 0U;
    uint16_t mask_bits = 0U;
    uint16_t mode_val = 0U;
    uint16_t range_hi = 0U;
    uint16_t range_lo = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t src_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, data_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCC5BU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    double fp_acc = 0.0, fp_tmp = 0.0;
    (void)cfg_word; (void)col_idx; (void)cur_val; (void)dst_idx; (void)fp_val; (void)mask_bits; (void)src_idx; (void)fp_tmp;
    rec_seg = (uint16_t)(0x0U);
    mask_bits = (uint16_t)(0x0U);
    acc = wfm_store_process_2(buf_off);
    tmp_val = (uint16_t)(acc);
    if ((tmp_val) != (0xFFFFU)) { goto L_0029; }
    goto L_048b;
L_0029:;
    acc = param_trace_desc_get(wfm_id, 0x27U, frame_bp - 0x12, 0x1130U);
    if ((buf_off) != (0xFFFFU)) { goto L_0046; }
    goto L_0462;
L_0046:;
    if ((tmp_val) == (0xFFFEU)) { goto L_004f; }
    goto L_0462;
L_004f:;
    acc = param_wfm_store_get(buf_off, 0x1U, frame_bp - 0x26, 0x1130U);
    acc = (uint16_t)(rec_off);
    if ((acc) == (chan_idx)) { goto L_0071; }
    acc = (uint16_t)(0xFFFEU);
    goto L_048b;
L_0071:;
    cur_val = (uint16_t)(0x0U);
    cfg_word = (uint16_t)(0x1U);
L_007b:;
    acc = math_dep_find_stream(0x1U, frame_bp - 0x42, 0x1130U, frame_bp - 6, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_00f6; }
    acc = param_math_dep_get(status, 0x2U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((acc) != (buf_off)) { goto L_007b; }
    acc = param_math_dep_get(status, 0x7U, frame_bp - 0x28, 0x1130U);
    acc = param_wfm_attr_get(mode_val, 0x8U, frame_bp - 0x40, 0x1130U);
    if ((entry_id) != (0x2U)) { goto L_007b; }
    dst_reg = (uint16_t)(rec_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = (uint16_t)(mode_val);
    mem_wr16(data_seg, (uint16_t)(dst_reg - 0x24), (uint16_t)(acc));
    rec_seg = (uint16_t)((rec_seg) + 1U);
    goto L_007b;
L_00f6:;
    acc = param_wfm_store_get(buf_off, 0x3U, frame_bp - 0x3e, 0x1130U);
    acc = (uint16_t)(buf_off);
    tmp_val = (uint16_t)(acc);
L_0110:;
    acc = param_wfm_attr_get(wfm_id, 0x8U, frame_bp - 0x40, 0x1130U);
    acc = param_channel_cfg_get(wfm_id, 0x1U, frame_bp - 0xc, 0x1130U);
    acc = rom_sub_F117_05CB(1U, err_code);
    flags = (uint16_t)(acc);
    attr_val = (uint16_t)(data_reg);
    if ((entry_id) == (0x1U)) { goto L_0155; }
    if ((entry_id) != (0x3U)) { goto L_015d; }
L_0155:;
    acc = call_bank1_api(0xD035U, 0x0000U, 0U, 0U, 0U, 0U); /* tbc_stop_and_sync */
    col_idx = (uint16_t)(acc);
L_015d:;
    acc = rom_memcpy_words(5U, flags, attr_val, step_cnt, limit_val, rec_off);
    if ((entry_id) == (0x1U)) { goto L_0180; }
    if ((entry_id) != (0x3U)) { goto L_0198; }
L_0180:;
    acc = call_bank1_api(0xAAE8U, 0x0040U, 0x16U, 0xDU, 0U, frame_bp - 0x50); /* param_db_set */
L_0198:;
    acc = param_wfm_store_set(tmp_val, 0x3U, frame_bp - 0x3e, 0x1130U);
    acc = param_wfm_store_set(tmp_val, 0x1U, frame_bp - 0x12, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x4U, frame_bp - 0x34, 0x1130U);
    acc = param_wfm_store_set(tmp_val, 0x4U, frame_bp - 0x34, 0x1130U);
    fp_acc = (double)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fa)));
    fp_scale = ((double)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fa))));
    fp_acc = (double)(int16_t)(range_hi);
    cmp_lhs = (((double)(int16_t)(range_hi)) < (fp_scale)) ? 0U : ((((double)(int16_t)(range_hi)) > (fp_scale)) ? 2U : 1U); cmp_rhs = 1U;
    acc = rom_fpu_status_to_flags(0U);
    if ((cmp_lhs) != (cmp_rhs)) { goto L_0226; }
    src_idx = (uint16_t)(0x0U);
    cur_val = (uint16_t)(0x0U);
    acc = acq_unit_process(0x2U, frame_bp - 0x4a, 0x1130U, frame_bp - 6, 0x1130U);
    chan_idx = (uint16_t)(acc);
    goto L_023a;
L_0226:;
    acc = param_trace_desc_get(wfm_id, 0x1BU, frame_bp - 0x26, 0x1130U);
L_023a:;
    acc = param_wfm_store_set(tmp_val, 0xBU, frame_bp - 0x26, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    data_seg = (uint16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fe)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x4a)));
    dst_idx = (uint16_t)(acc);
    acc = param_wfm_store_set(tmp_val, 0xCU, frame_bp - 0x4c, 0x1130U);
    acc = param_trace_desc_get(wfm_id, 0x6U, frame_bp - 0x34, 0x1130U);
    acc = param_wfm_store_set(tmp_val, 0x5U, frame_bp - 0x34, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    data_seg = (uint16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fe)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x3a))));
    acc = param_wfm_store_set(tmp_val, 0xFU, frame_bp - 0x3c, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    data_seg = (uint16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fe)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32)));
    range_hi = (uint16_t)(int16_t)(mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x32))));
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    if ((mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2a))) == (0x0U)) { goto L_0321; }
    acc = trig_mode_fpu_scale_2(wfm_id, frame_bp - 0x2c, 0x1130U);
    fp_acc = (double)(int16_t)(range_lo);
    fp_acc = ((double)(int16_t)(range_lo) * (double)(int16_t)(range_hi));
    range_hi = (uint16_t)(int16_t)(fp_acc);
L_0321:;
    acc = param_wfm_store_set(tmp_val, 0x6U, frame_bp - 0x34, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    data_seg = (uint16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fe)));
    fp_acc = mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42)));
    fp_val = (mem_fpu_rd64_bits(mem_rd64(data_seg, (uint16_t)(dst_reg + 0x42))));
    acc = param_wfm_store_set(tmp_val, 0x10U, frame_bp - 0x3c, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    data_seg = (uint16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fe)));
    acc = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg + 0x2e)));
    chan_idx = (uint16_t)(acc);
    acc = param_wfm_store_set(tmp_val, 0x12U, frame_bp - 0x26, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    data_seg = (uint16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fe)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x50)));
    range_hi = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x50))));
    acc = param_wfm_store_set(tmp_val, 0x13U, frame_bp - 0x34, 0x1130U);
    acc = (uint16_t)(wfm_id);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x600))); acc = (uint16_t)prod; data_reg = (uint16_t)((uint32_t)prod >> 16); }
    dst_reg = (uint16_t)(acc);
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCC5BU, (uint16_t)(0x5fc))));
    data_seg = (uint16_t)(mem_rd16(0xCC5BU, (uint16_t)(0x5fe)));
    fp_acc = mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58)));
    range_hi = (uint16_t)(int16_t)(mem_fpu_rd32_bits(mem_rd32(data_seg, (uint16_t)(dst_reg + 0x58))));
    acc = param_wfm_store_set(tmp_val, 0x14U, frame_bp - 0x34, 0x1130U);
    acc = param_wfm_attr_get(wfm_id, 0x13U, frame_bp - 0x4e, 0x1130U);
    acc = param_wfm_store_set(tmp_val, 0x15U, frame_bp - 0x4e, 0x1130U);
L_0418:;
    if ((rec_seg) == (0x0U)) { goto L_045d; }
    rec_seg = (uint16_t)((rec_seg) - 1U);
    dst_reg = (uint16_t)(rec_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = param_wfm_attr_set(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x24)), 0x4U, frame_bp - 0x44, 0x1130U);
    dst_reg = (uint16_t)(rec_seg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (frame_bp));
    data_seg = (uint16_t)(0x1130U);
    acc = param_wfm_attr_set(mem_rd16(data_seg, (uint16_t)(dst_reg - 0x24)), 0x2U, frame_bp - 0x44, 0x1130U);
    goto L_0418;
L_045d:;
    acc = (uint16_t)(tmp_val);
    goto L_048b;
L_0462:;
    acc = wfm_sched_q_process(rec_off, 0xFFFFU);
    err_code = (uint16_t)(acc);
    if ((int16_t)(err_code) < (int16_t)(0x0U)) { goto L_047d; }
    goto L_0110;
L_047d:;
    acc = wfm_store_eval_3(tmp_val);
    acc = (uint16_t)(0xFFFFU);
L_048b:;
    return acc;
}

/* ============================================================================
 * CC5B:0491 (phys 0xCCA41..0xCCAED, size=173B)
 * Waveform scheduler control helper: coord
 * ============================================================================ */
uint16_t wfm_sched_ctl_coord(uint16_t wfm_id)
{
    uint16_t cur_val = 0U;
    uint16_t status = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)tmp_val;
    tmp_val = (uint16_t)(0x0U);
    acc = param_db_dispatch(0x8U, 0x7U, frame_bp + 0xa, 0x1130U, frame_bp - 0xa, 0x1130U);
    src_reg = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0538; }
    acc = param_math_dep_get(src_reg, 0x1U, frame_bp - 8, 0x1130U);
    if ((cur_val) != (0x1U)) { goto L_0538; }
    acc = param_math_dep_get(src_reg, 0x2U, frame_bp - 2, 0x1130U);
    acc = param_wfm_store_get(status, 0x5U, frame_bp - 6, 0x1130U);
    acc = param_trace_desc_set(wfm_id, 0x6U, frame_bp - 6, 0x1130U);
    acc = param_wfm_store_get(status, 0x4U, frame_bp - 6, 0x1130U);
    acc = param_trace_desc_set(wfm_id, 0x4U, frame_bp - 6, 0x1130U);
L_0538:;
    return acc;
}

/* ============================================================================
 * CC5B:053E (phys 0xCCAEE..0xCCBA9, size=188B)
 * Waveform scheduler control helper: coord
 * ============================================================================ */
uint16_t wfm_sched_ctl_coord_2(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, frame_bp = 0U;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)attr_val; (void)cur_val; (void)limit_val;
    cur_val = (uint16_t)(0x0U);
    limit_val = (uint16_t)(0x1U);
L_0550:;
    acc = math_dep_find_stream(0x1U, frame_bp - 0xa, 0x1130U, frame_bp - 6, 0x1130U);
    status = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) >= (int16_t)(cmp_rhs)) { goto L_0570; }
    goto L_05f4;
L_0570:;
    acc = param_math_dep_get(status, 0x2U, frame_bp - 4, 0x1130U);
    acc = (uint16_t)(slot_idx);
    if ((acc) != (wfm_id)) { goto L_0550; }
    acc = param_math_dep_get(status, 0x7U, frame_bp - 8, 0x1130U);
    acc = param_wfm_attr_get(tmp_val, 0x8U, frame_bp - 0xc, 0x1130U);
    if ((step_cnt) != (0x2U)) { goto L_0550; }
    attr_val = (uint16_t)(0x2U);
    acc = param_wfm_attr_set(tmp_val, 0x4U, frame_bp - 0xe, 0x1130U);
    attr_val = (uint16_t)(0x0U);
    acc = param_wfm_attr_set(tmp_val, 0x2U, frame_bp - 0xe, 0x1130U);
    acc = ui_refresh_all_primary();
    goto L_0550;
L_05f4:;
    return acc;
}

/* ============================================================================
 * CCBC:0000 (phys 0xCCBC0..0xCCDFE, size=575B)
 * Waveform scheduler DSP dispatch: query_param
 * ============================================================================ */
uint16_t wfm_sched_dsp_query_param(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t attr_val = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCCBCU;
    uint16_t cmp_lhs = 0U, cmp_rhs = 0U;
    (void)status;
    acc = call_bank1_api(0xAAE8U, 0x0009U, 0x1FU, 0U, wfm_id, frame_bp - 0xa); /* param_db_get */
    acc = (uint16_t)(limit_val);
    if ((acc) != (buf_off)) { goto L_002a; }
    goto L_0237;
L_002a:;
    status = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0031:;
    acc = param_db_dispatch(0U, 0x9U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_0064; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0031;
L_0064:;
    src_reg = (uint16_t)((src_reg) | (src_reg));
    if ((cmp_lhs) != (cmp_rhs)) { goto L_006b; }
    goto L_0237;
L_006b:;
    cur_val = (uint16_t)(src_reg);
    acc = wfm_sched_dsp_get_state(buf_off);
    tmp_val = (uint16_t)(acc);
    status = (uint16_t)(0x0U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0083:;
    acc = param_db_dispatch(0xAU, 0x3U, frame_bp + 0xa, 0x1130U, frame_bp - 2, 0x1130U);
    slot_idx = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_00ee; }
    acc = param_wfm_attr_get(slot_idx, 0x1U, frame_bp - 0x12, 0x1130U);
    if ((attr_val) != (0x0U)) { goto L_0083; }
    acc = param_wfm_attr_get(slot_idx, 0x8U, frame_bp - 0x10, 0x1130U);
    if ((step_cnt) == (0x2U)) { goto L_0083; }
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x544))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x546)));
    acc = (uint16_t)(slot_idx);
    mem_wr16(data_seg, (uint16_t)(dst_reg), (uint16_t)(acc));
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0083;
L_00ee:;
    mem_wr16(0x2884U, 0x002CU, (uint16_t)(src_reg));
    acc = wfm_sched_dsp_process(0x1U);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0103:;
    if ((int16_t)(src_reg) < (int16_t)(cur_val)) { goto L_010b; }
    goto L_01ed;
L_010b:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = param_trace_base_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x7U, frame_bp - 0x14, 0x1130U);
    if ((int16_t)(flags) < (int16_t)(0x0U)) { goto L_0163; }
    acc = rom_sub_F117_04C8(1U, flags);
    flags = (uint16_t)(0xFFFFU);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = param_trace_base_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x7U, frame_bp - 0x14, 0x1130U);
L_0163:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = wfm_sched_q_process(tmp_val, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    flags = (uint16_t)(acc);
    if ((int16_t)(flags) >= (int16_t)(0x0U)) { goto L_01a7; }
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    acc = wfm_sched_dsp_coord(acc, limit_val);
L_0196:;
    acc = wfm_sched_dsp_get_state_2(wfm_id);
    acc = (uint16_t)(0xFFFFU);
    goto L_0239;
L_01a7:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = param_trace_base_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x4U, frame_bp + 0xc, 0x1130U);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = param_trace_base_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x7U, frame_bp - 0x14, 0x1130U);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0103;
L_01ed:;
    acc = wfm_sched_dsp_copy_buf(mem_rd16(0x2884U, 0x002CU));
    src_reg = (uint16_t)(acc);
    acc = (uint16_t)((acc) | (acc));
    if ((int16_t)(cmp_lhs) < (int16_t)(cmp_rhs)) { goto L_022c; }
    acc = wfm_sched_dsp_coord(cur_val, limit_val);
    acc = (uint16_t)(src_reg);
    acc = (uint16_t)((acc) + 1U);
    acc = wfm_sched_dsp_copy_buf(acc);
    if ((acc) != (0xFFFFU)) { goto L_0224; }
    goto L_0196;
L_0224:;
    acc = rom_fatal_trap(0U);
    goto L_0196;
L_022c:;
    acc = wfm_sched_dsp_get_state_2(wfm_id);
L_0237:;
    acc = (uint16_t)((acc) - (acc));
L_0239:;
    return acc;
}

/* ============================================================================
 * CCBC:023F (phys 0xCCDFF..0xCCEC5, size=199B)
 * Waveform scheduler DSP dispatch: coord
 * ============================================================================ */
uint16_t wfm_sched_dsp_coord(uint16_t wfm_id, uint16_t buf_off)
{
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCCBCU;
    acc = wfm_sched_dsp_get_state(buf_off);
    slot_idx = (uint16_t)(acc);
    src_reg = (uint16_t)((src_reg) - (src_reg));
L_0257:;
    if ((int16_t)(src_reg) < (int16_t)(wfm_id)) { goto L_025f; }
    goto L_0300;
L_025f:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = param_trace_base_get(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x7U, frame_bp - 2, 0x1130U);
    if ((int16_t)(status) < (int16_t)(0x0U)) { goto L_0291; }
    acc = rom_sub_F117_04C8(1U, status);
L_0291:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = wfm_sched_q_process(slot_idx, mem_rd16(data_seg, (uint16_t)(dst_reg)));
    status = (uint16_t)(acc);
    if ((int16_t)(status) >= (int16_t)(0x0U)) { goto L_02ba; }
    acc = rom_fatal_trap(0U);
L_02ba:;
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = param_trace_base_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x7U, frame_bp - 2, 0x1130U);
    dst_reg = (uint16_t)(src_reg);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x540))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x542)));
    acc = param_trace_base_set(mem_rd16(data_seg, (uint16_t)(dst_reg)), 0x4U, frame_bp + 0xc, 0x1130U);
    src_reg = (uint16_t)((src_reg) + 1U);
    goto L_0257;
L_0300:;
    return acc;
}

/* ============================================================================
 * CCBC:0306 (phys 0xCCEC6..0xCD068, size=419B)
 * Waveform scheduler DSP dispatch: copy_buf
 * ============================================================================ */
uint16_t wfm_sched_dsp_copy_buf(uint16_t wfm_id)
{
    uint16_t attr_val = 0U;
    uint16_t chan_idx = 0U;
    uint16_t cur_val = 0U;
    uint16_t flags = 0U;
    uint16_t limit_val = 0U;
    uint16_t rec_off = 0U;
    uint16_t rec_seg = 0U;
    uint16_t slot_idx = 0U;
    uint16_t status = 0U;
    uint16_t step_cnt = 0U;
    uint16_t tmp_val = 0U;
    uint16_t acc = 0U, src_reg = 0U, dst_reg = 0U, frame_bp = 0U, data_seg = 0xCCBCU;
    (void)chan_idx;
    attr_val = (uint16_t)(0x0U);
L_0313:;
    acc = (uint16_t)(attr_val);
    if ((int16_t)(acc) < (int16_t)(wfm_id)) { goto L_031e; }
    goto L_040a;
L_031e:;
    dst_reg = (uint16_t)(attr_val);
    dst_reg = (uint16_t)(((uint16_t)(dst_reg) << ((0x1U) & 15U)));
    dst_reg = (uint16_t)((dst_reg) + (mem_rd16(0xCCBCU, (uint16_t)(0x544))));
    data_seg = (uint16_t)(mem_rd16(0xCCBCU, (uint16_t)(0x546)));
    src_reg = (uint16_t)(mem_rd16(data_seg, (uint16_t)(dst_reg)));
    chan_idx = (uint16_t)(0x0U);
    acc = param_channel_cfg_set(src_reg, 0x2DU, frame_bp - 0x18, 0x1130U);
    acc = param_trace_desc_get(src_reg, 0x1U, frame_bp - 0x16, 0x1130U);
    acc = trig_tb_coord(src_reg, rec_seg);
    acc = param_wfm_attr_get(src_reg, 0x8U, frame_bp - 0x12, 0x1130U);
    if ((flags) == (0x1U)) { goto L_037f; }
    goto L_0410;
L_037f:;
    acc = param_trace_desc_get(src_reg, 0x2U, frame_bp - 0xc, 0x1130U);
    acc = param_math_dep_get(step_cnt, 0x2U, frame_bp - 8, 0x1130U);
    acc = trace_base_dispatch(tmp_val, 0x6U, frame_bp - 6, 0x1130U);
    acc = param_channel_cfg_set(src_reg, 0x2CU, frame_bp - 6, 0x1130U);
L_03cb:;
    acc = param_channel_cfg_get(src_reg, 0x4U, frame_bp - 2, 0x1130U);
    acc = param_channel_cfg_get(src_reg, 0x1U, frame_bp - 6, 0x1130U);
    acc = rom_fill_invalid_wfm(4U, cur_val, slot_idx, 0x8000U, status);
    attr_val = (uint16_t)((attr_val) + 1U);
    goto L_0313;
L_040a:;
    acc = (uint16_t)(0xFFFFU);
    goto L_04a3;
L_0410:;
    acc = param_channel_cfg_get(src_reg, 0x3U, frame_bp - 0x14, 0x1130U);
    if ((int16_t)(rec_off) < (int16_t)(0x0U)) { goto L_044a; }
    acc = rom_sub_F117_04C8(1U, rec_off);
    rec_off = (uint16_t)(0xFFFFU);
    acc = param_channel_cfg_set(src_reg, 0x3U, frame_bp - 0x14, 0x1130U);
L_044a:;
    acc = param_channel_cfg_get(src_reg, 0x4U, frame_bp - 0xa, 0x1130U);
    acc = wfm_sched_q_process(limit_val, 0xFFFFU);
    rec_off = (uint16_t)(acc);
    if ((int16_t)(rec_off) < (int16_t)(0x0U)) { goto L_04a0; }
    acc = param_channel_cfg_set(src_reg, 0x3U, frame_bp - 0x14, 0x1130U);
    acc = trig_hw_coord_2(src_reg);
    acc = trig_hw_coord_3(src_reg);
    if ((acc) == (0xFFFFU)) { goto L_04a0; }
    goto L_03cb;
L_04a0:;
    acc = (uint16_t)(attr_val);
L_04a3:;
    return acc;
}
