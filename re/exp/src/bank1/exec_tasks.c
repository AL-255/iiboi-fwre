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
 * 901B:0024 (phys 0x901D4..0x901F3, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_901b_0024(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x31U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x83c)));
    ds = b1_rd16(cs, (uint16_t)((0x83c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 901B:0044 (phys 0x901F4..0x9021C, size=41B, 19 insns)
 * ============================================================================ */
uint16_t b1_901b_0044(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x32U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 901B:006D (phys 0x9021D..0x90240, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_901b_006d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x33U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x844)));
    ds = b1_rd16(cs, (uint16_t)((0x844) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 901B:0091 (phys 0x90241..0x90264, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_901b_0091(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x34U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x848)));
    ds = b1_rd16(cs, (uint16_t)((0x848) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 901B:00B5 (phys 0x90265..0x90288, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_901b_00b5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x18U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x35U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x84c)));
    ds = b1_rd16(cs, (uint16_t)((0x84c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 901B:00D9 (phys 0x90289..0x902AC, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_901b_00d9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x18U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x36U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x850)));
    ds = b1_rd16(cs, (uint16_t)((0x850) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 901B:00FD (phys 0x902AD..0x902D0, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_901b_00fd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x48U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x854)));
    ds = b1_rd16(cs, (uint16_t)((0x854) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 901B:0121 (phys 0x902D1..0x9040C, size=316B, 97 insns)
 * VRTX Task 20 (prio 100, Bank 1, FPU): Background math & auto-measurement readout visibility
 * ============================================================================ */
uint16_t task20_bg_math_readout(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x858)));
    ds = b1_rd16(cs, (uint16_t)((0x858) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x85c)));
    ds = b1_rd16(cs, (uint16_t)((0x85c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x07A1U, ax, dx); /* ext_vrtx_qwait */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x866)))); /* fld qword ptr cs:[0x866] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x86e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x864)))); /* fild word ptr cs:[0x864] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x16] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x860)));
    ds = b1_rd16(cs, (uint16_t)((0x860) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    ax = b1_ac25_0412(); /* AC25:0412 */
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x5EU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x84c)));
    ds = b1_rd16(cs, (uint16_t)((0x84c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x18U));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x6AU));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x1U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x876)));
    ds = b1_rd16(cs, (uint16_t)((0x876) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x876)));
    ds = b1_rd16(cs, (uint16_t)((0x876) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_942d_0000(); /* 942D:0000 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87a)));
    ds = b1_rd16(cs, (uint16_t)((0x87a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_01d8:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0246;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0235;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_90a4_0000(); /* 90A4:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_bcc9_12c3(); /* BCC9:12C3 */
    ax = b1_901b_0263(); /* 901B:0263 */
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0235;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0235;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_call_far(0x901BU, 0x067DU, ax, dx); /* meas_update_readout_visibility */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0235:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_01d8;
L_0246:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xEFEBU, 0x060DU, ax, dx); /* ext_vrtx_sleep_80ms */
    goto L_01d8;
    return ax;
}

/* ============================================================================
 * 901B:0263 (phys 0x90413..0x9082C, size=1050B, 354 insns)
 * ============================================================================ */
uint16_t b1_901b_0263(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x901BU, es = 0x901BU, ss = 0x1130U, cs = 0x901BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x90U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x90), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x86);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x86);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x8a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x88), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x8a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3a)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0319;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02ba;
    goto L_0677;
L_02ba:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x884))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x882))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x844)));
    ds = b1_rd16(cs, (uint16_t)((0x844) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_02e1;
    goto L_0677;
L_02e1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))));
    ax = b1_adda_1295(); /* ADDA:1295 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x844)));
    ds = b1_rd16(cs, (uint16_t)((0x844) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0677;
L_0319:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x8c), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x8a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_033f;
    goto L_0416;
L_033f:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3c)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_034a;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
L_034a:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_034f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03d1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_933e_0e15(); /* 933E:0E15 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_036d;
L_0368:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0399;
L_036d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x8a) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    if ((cmp_a) != (cmp_b)) goto L_0368;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x8e), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_933e_0000(); /* 933E:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x8c))) | (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x8c), (uint16_t)(cmp_a));
L_0399:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_03d1;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_034f;
L_03d1:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_03e2;
    goto L_065d;
L_03e2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x8a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_03f1;
    goto L_065d;
L_03f1:;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0408;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0408;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_933e_0adf(); /* 933E:0ADF */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0408:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_933e_0b5d(); /* 933E:0B5D */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_065d;
L_0416:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x90);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x90);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0440:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x12CU));
L_0445:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x14CU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_044f;
    goto L_059e;
L_044f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_046b;
    goto L_0566;
L_046b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8189_00be(); /* 8189:00BE */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    ax = b1_call_far(cs, (uint16_t)(b1_rd16(es, (uint16_t)(bx + 4))), ax, dx); /* indirect lcall */
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x24)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_04d7;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_04d7;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x888))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x886))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x848)));
    ds = b1_rd16(cs, (uint16_t)((0x848) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_04d7;
    b1_wr16(ss, (uint16_t)(bp - 0x90), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x90);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_04d7:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0566;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0566;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x24))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0503;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x24)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0566;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0566;
L_0503:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x884))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x882))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x844)));
    ds = b1_rd16(cs, (uint16_t)((0x844) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0566;
    b1_wr16(ss, (uint16_t)(bp - 0x90), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x90);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_90a4_0000(); /* 90A4:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x8a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_055d;
    goto L_0440;
L_055d:;
    b1_wr16(ss, (uint16_t)(bp - 0x8c), (uint16_t)(0x1U));
    goto L_0440;
L_0566:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x840)));
    ds = b1_rd16(cs, (uint16_t)((0x840) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_059e;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0445;
L_059e:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_05f0;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_05f0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_adda_1295(); /* ADDA:1295 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x844)));
    ds = b1_rd16(cs, (uint16_t)((0x844) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
L_05f0:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x24)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0643;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0643;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_adda_1295(); /* ADDA:1295 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x848)));
    ds = b1_rd16(cs, (uint16_t)((0x848) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
L_0643:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x8a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_065d;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_065d;
    b1_wr16(ss, (uint16_t)(bp - 0x8c), (uint16_t)(0x1U));
L_065d:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87e)));
    es = b1_rd16(cs, (uint16_t)((0x87e) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0677;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x8c))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0677;
    ax = b1_942d_01e2(); /* 942D:01E2 */
L_0677:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:009F (phys 0xA4B4F..0xA4B9E, size=80B, 30 insns)
 * ============================================================================ */
uint16_t b1_a4ab_009f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x51e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x51a)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51c)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x16DU);
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_00d4;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_00d4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    ax = b1_call_far(cs, (uint16_t)(b1_rd16(cs, (uint16_t)(bx + 0x574))), ax, dx); /* indirect lcall */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:0273 (phys 0xA4D23..0xA4D6E, size=76B, 35 insns)
 * ============================================================================ */
uint16_t b1_a4ab_0273(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x512)));
    ds = b1_rd16(cs, (uint16_t)((0x512) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    /* cdq  */
    cx = (uint16_t)(0x18U);
L_0286:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    dx = (uint16_t)(b1_rot16(dx, 0x1U));
    if (--cx != 0U) goto L_0286;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x558)));
    ds = b1_rd16(cs, (uint16_t)((0x558) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    /* cdq  */
    cx = (uint16_t)(0x10U);
L_029d:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    dx = (uint16_t)(b1_rot16(dx, 0x1U));
    if (--cx != 0U) goto L_029d;
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x50e)));
    ds = b1_rd16(cs, (uint16_t)((0x50e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    /* cdq  */
    cmp_a = (uint16_t)((ax) | (bx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((dx) | (cx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((dx) | (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:02D1 (phys 0xA4D81..0xA4DA9, size=41B, 20 insns)
 * ============================================================================ */
uint16_t b1_a4ab_02d1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x540)));
    ds = b1_rd16(cs, (uint16_t)((0x540) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:02FA (phys 0xA4DAA..0xA4DD2, size=41B, 20 insns)
 * ============================================================================ */
uint16_t b1_a4ab_02fa(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x54c)));
    ds = b1_rd16(cs, (uint16_t)((0x54c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:0323 (phys 0xA4DD3..0xA4DFB, size=41B, 20 insns)
 * ============================================================================ */
uint16_t b1_a4ab_0323(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x544)));
    ds = b1_rd16(cs, (uint16_t)((0x544) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:034C (phys 0xA4DFC..0xA4E24, size=41B, 20 insns)
 * ============================================================================ */
uint16_t b1_a4ab_034c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x538)));
    ds = b1_rd16(cs, (uint16_t)((0x538) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:0375 (phys 0xA4E25..0xA4E4D, size=41B, 20 insns)
 * ============================================================================ */
uint16_t b1_a4ab_0375(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x53c)));
    ds = b1_rd16(cs, (uint16_t)((0x53c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:039E (phys 0xA4E4E..0xA4E76, size=41B, 20 insns)
 * ============================================================================ */
uint16_t b1_a4ab_039e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x548)));
    ds = b1_rd16(cs, (uint16_t)((0x548) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:03C7 (phys 0xA4E77..0xA4E9F, size=41B, 20 insns)
 * ============================================================================ */
uint16_t b1_a4ab_03c7(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x554)));
    ds = b1_rd16(cs, (uint16_t)((0x554) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:03F0 (phys 0xA4EA0..0xA4EC3, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_a4ab_03f0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x46U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x560)));
    ds = b1_rd16(cs, (uint16_t)((0x560) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:0414 (phys 0xA4EC4..0xA4EE3, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_a4ab_0414(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x55c)));
    ds = b1_rd16(cs, (uint16_t)((0x55c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A4AB:045D (phys 0xA4F0D..0xA4F2C, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_a4ab_045d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA4ABU, es = 0xA4ABU, ss = 0x1130U, cs = 0xA4ABU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x564)));
    ds = b1_rd16(cs, (uint16_t)((0x564) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B4CD:0000 (phys 0xB4CD0..0xB4CF3, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_b4cd_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB4CDU, es = 0xB4CDU, ss = 0x1130U, cs = 0xB4CDU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x18U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xbfc)));
    ds = b1_rd16(cs, (uint16_t)((0xbfc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B4CD:0024 (phys 0xB4CF4..0xB4D13, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_b4cd_0024(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB4CDU, es = 0xB4CDU, ss = 0x1130U, cs = 0xB4CDU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc00)));
    ds = b1_rd16(cs, (uint16_t)((0xc00) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B4CD:0044 (phys 0xB4D14..0xB5410, size=1789B, 639 insns)
 * VRTX Task 17 (prio 90, Bank 1, FPU): Measurement calculation engine
 * ============================================================================ */
uint16_t task17_meas_engine(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB4CDU, es = 0xB4CDU, ss = 0x1130U, cs = 0xB4CDU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x152U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc00)));
    ds = b1_rd16(cs, (uint16_t)((0xc00) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc04)));
    ds = b1_rd16(cs, (uint16_t)((0xc04) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc08)));
    ds = b1_rd16(cs, (uint16_t)((0xc08) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x07A1U, ax, dx); /* ext_vrtx_qwait */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc0c)));
    ds = b1_rd16(cs, (uint16_t)((0xc0c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = b1_83aa_0211(); /* 83AA:0211 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xbfc)));
    ds = b1_rd16(cs, (uint16_t)((0xbfc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x150), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x14e), (uint16_t)(0xF004U));
    b1_wr16(ss, (uint16_t)(bp - 0x14c), (uint16_t)(0x11U));
    b1_wr16(ss, (uint16_t)(bp - 0x146), (uint16_t)(0xFEU));
    b1_wr16(ss, (uint16_t)(bp - 0x144), (uint16_t)(0x2U));
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xbfc)));
    es = b1_rd16(cs, (uint16_t)((0xbfc) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc10)));
    ds = b1_rd16(cs, (uint16_t)((0xc10) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc14)));
    ds = b1_rd16(cs, (uint16_t)((0xc14) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xF004U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x7U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc0c)));
    ds = b1_rd16(cs, (uint16_t)((0xc0c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    if ((cmp_a) == (cmp_b)) goto L_00e5;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = b1_83aa_0211(); /* 83AA:0211 */
L_00e5:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x18U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xbfc)));
    ds = b1_rd16(cs, (uint16_t)((0xbfc) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0113;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xB4CDU, 0x07EFU, ax, dx); /* meas_t17_handle_msg */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_00e5;
L_0113:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc00)));
    ds = b1_rd16(cs, (uint16_t)((0xc00) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc1c)));
    ds = b1_rd16(cs, (uint16_t)((0xc1c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_016d;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x152);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0000(); /* BB96:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x152))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_015e;
    ax = b1_a55e_030a(); /* A55E:030A */
L_015e:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc1c)));
    ds = b1_rd16(cs, (uint16_t)((0xc1c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_016d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc20)));
    ds = b1_rd16(cs, (uint16_t)((0xc20) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0243(); /* BC66:0243 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0196;
L_0196:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x43U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_01a5;
    goto L_066d;
L_01a5:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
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
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12CU);
L_023f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9495_0000(); /* 9495:0000 */
L_0245:;
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0672;
L_024b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12DU);
    goto L_023f;
L_0256:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13AU);
    goto L_023f;
L_0261:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13BU);
    goto L_023f;
L_026c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12EU);
    goto L_023f;
L_0277:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12FU);
    goto L_023f;
L_0282:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x130U);
    goto L_023f;
L_028d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x138U);
    goto L_023f;
L_0298:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x139U);
    goto L_023f;
L_02a3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x131U);
    goto L_023f;
L_02ae:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x132U);
    goto L_023f;
L_02b9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x133U);
    goto L_023f;
L_02c5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13CU);
    goto L_023f;
L_02d1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x134U);
    goto L_023f;
L_02dd:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x135U);
    goto L_023f;
L_02e9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13DU);
    goto L_023f;
L_02f5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13EU);
    goto L_023f;
L_0301:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13FU);
    goto L_023f;
L_030d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x140U);
    goto L_023f;
L_0319:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x141U);
    goto L_023f;
L_0325:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x142U);
    goto L_023f;
L_0331:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x143U);
    goto L_023f;
L_033d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x144U);
    goto L_023f;
L_0349:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x145U);
    goto L_023f;
L_0355:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x146U);
    goto L_023f;
L_0361:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x148U);
    goto L_023f;
L_036d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x147U);
    goto L_023f;
L_0379:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x149U);
    goto L_023f;
L_0385:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14AU);
    goto L_023f;
L_0391:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14BU);
    goto L_023f;
L_039d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14CU);
    goto L_023f;
L_03a9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x150U);
    goto L_023f;
L_03b5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14EU);
    goto L_023f;
L_03c1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14FU);
    goto L_023f;
L_03cd:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0ab6(); /* BB96:0AB6 */
L_03d8:;
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0672;
L_03de:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xB592U, 0x0BA7U, ax, dx); /* meas_compute_cursor_readout */
    goto L_03d8;
L_03eb:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_0c70(); /* B592:0C70 */
    goto L_03d8;
L_03f8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_0d39(); /* B592:0D39 */
    goto L_03d8;
L_0405:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc24)))); /* fld qword ptr cs:[0xc24] */
L_0411:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b592_1093(); /* B592:1093 */
L_041b:;
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0672;
L_0421:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc24)))); /* fld qword ptr cs:[0xc24] */
L_042d:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b592_114f(); /* B592:114F */
    goto L_041b;
L_0439:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc24)))); /* fld qword ptr cs:[0xc24] */
L_0445:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b592_120c(); /* B592:120C */
    goto L_041b;
L_0451:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc2c)))); /* fld qword ptr cs:[0xc2c] */
    goto L_0411;
L_045f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc2c)))); /* fld qword ptr cs:[0xc2c] */
    goto L_042d;
L_046d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc2c)))); /* fld qword ptr cs:[0xc2c] */
    goto L_0445;
L_047b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_18ba(); /* B592:18BA */
    goto L_03d8;
L_0489:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_1971(); /* B592:1971 */
    goto L_03d8;
L_0497:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_1a28(); /* B592:1A28 */
    goto L_03d8;
L_04a5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_04ad:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_1487(); /* B592:1487 */
    goto L_0245;
L_04b6:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    goto L_04ad;
L_04c1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_164d(); /* B592:164D */
    goto L_03d8;
L_04cf:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_16ff(); /* B592:16FF */
    goto L_03d8;
L_04dd:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_04e5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_17e2(); /* B592:17E2 */
    goto L_0245;
L_04ee:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    goto L_04e5;
L_04f9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_185d(); /* B592:185D */
    goto L_03d8;
L_0507:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
L_0513:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0672;
L_0523:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
L_052e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x30))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x138), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x2f))) & 0xFFU));
L_0545:;
    b1_wr8(ss, (uint16_t)(bp - 0x137), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    b1_wr8(ss, (uint16_t)(bp - 0x136), (uint8_t)(0x0U));
    goto L_0672;
L_0551:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x2d))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x138), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x2c))) & 0xFFU));
    goto L_0545;
L_0575:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x2a))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x138), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x29))) & 0xFFU));
    goto L_0545;
L_0599:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    goto L_0513;
L_05a8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x29))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x138), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x28))) & 0xFFU));
    goto L_0545;
L_05cd:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x2d))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x138), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x2c))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x137), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x2b))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x136), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    b1_wr8(ss, (uint16_t)(bp - 0x135), (uint8_t)(0x0U));
    goto L_0672;
L_0601:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    goto L_052e;
L_060f:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc34)));
    ds = b1_rd16(cs, (uint16_t)((0xc34) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0xC3CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)(dx));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(dx));
L_0645:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x34) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0665;
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) == (cmp_b)) goto L_0660;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x38) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x38))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(cmp_a));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x34) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(es, (uint16_t)(bx))) & 0xFFU));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
L_0660:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x34))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(cmp_a));
    goto L_0645;
L_0665:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x38) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    goto L_0672;
L_066d:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_0672:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_067b;
L_067b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x138);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x00E6U, ax, dx); /* ext_str_len */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr8(ss, (uint16_t)(bp - 9), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    /* cwde  */
    b1_wr8(ss, (uint16_t)(bp - 0x13a), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 9))) & 0xFFU));
    cmp_a = (uint16_t)(((uint8_t)(ax & 0xFFU))); cmp_b = (uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_06bf;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 9);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_06ef;
L_06bf:;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 9))) & 0xFFU));
    cmp_a = (uint16_t)(((uint8_t)(ax & 0xFFU))); cmp_b = (uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_06ef;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xa))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x13a), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 9))) & 0xFFU));
    /* cwde  */
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
L_06d5:;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xa))) & 0xFFU));
    /* cwde  */
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_06ef;
    di = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 6)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr8(ds, (uint16_t)(di - 0x138), (uint8_t)(0x20U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_06d5;
L_06ef:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x142);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x140);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x13e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x13c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    return ax;
}

/* ============================================================================
 * AB01:A401 (phys 0xB5411..0xB549A, size=138B, 52 insns)
 * ============================================================================ */
uint16_t b1_ab01_a401(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAB01U, es = 0xAB01U, ss = 0x1130U, cs = 0xAB01U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(es));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si + 0x56))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si + 0x56), (uint8_t)(cmp_a));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x148);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x139);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_bc66_0000(); /* BC66:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x13a))) & 0xFFU));
    cmp_a = (uint16_t)((((uint8_t)((ax >> 8) & 0xFFU))) - (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    cmp_a = (uint16_t)((ax) + (0x18U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x150);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc00)));
    ds = b1_rd16(cs, (uint16_t)((0xc00) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc00)));
    ds = b1_rd16(cs, (uint16_t)((0xc00) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    return ax;
}

/* ============================================================================
 * B592:0000 (phys 0xB5920..0xB5943, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_b592_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x39U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1be6)));
    ds = b1_rd16(cs, (uint16_t)((0x1be6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0024 (phys 0xB5944..0xB5963, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_b592_0024(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bea)));
    ds = b1_rd16(cs, (uint16_t)((0x1bea) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0044 (phys 0xB5964..0xB5983, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_b592_0044(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bee)));
    ds = b1_rd16(cs, (uint16_t)((0x1bee) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0064 (phys 0xB5984..0xB59A7, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_b592_0064(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf2)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0088 (phys 0xB59A8..0xB59CB, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_b592_0088(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x50U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf6)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:00AC (phys 0xB59CC..0xB5A31, size=102B, 41 insns)
 * ============================================================================ */
uint16_t b1_b592_00ac(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_00d7;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00dc;
L_00d7:;
    ax = (uint16_t)(0x1U);
    goto L_010c;
L_00dc:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00fb;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c7bf_107d(); /* C7BF:107D */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_010a;
L_00fb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_010a:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_010c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0112 (phys 0xB5A32..0xB6241, size=2064B, 714 insns)
 * VRTX Task 16 (prio 90, Bank 1, FPU): Dual-trace cursor & periodic status monitor
 * ============================================================================ */
uint16_t task16_cursor_monitor(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x5EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bee)));
    ds = b1_rd16(cs, (uint16_t)((0x1bee) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bfa)));
    ds = b1_rd16(cs, (uint16_t)((0x1bfa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c02)));
    ds = b1_rd16(cs, (uint16_t)((0x1c02) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bfe)));
    ds = b1_rd16(cs, (uint16_t)((0x1bfe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c06)));
    ds = b1_rd16(cs, (uint16_t)((0x1c06) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1be6)));
    ds = b1_rd16(cs, (uint16_t)((0x1be6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0xF004U));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0xDU));
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(0x7U));
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0xFU));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0xEU));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0xFFFFU));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x30), (uint16_t)(0xF004U));
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(0xDU));
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)(0x7U));
    b1_wr16(ss, (uint16_t)(bp - 0x2a), (uint16_t)(0x10U));
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0xEU));
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0e) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c12)));
    ds = b1_rd16(cs, (uint16_t)((0x1c12) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x07A1U, ax, dx); /* ext_vrtx_qwait */
L_01ba:;
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x3CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xEFEBU, 0x069EU, ax, dx); /* ext_vrtx_delay_ms */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bee)));
    ds = b1_rd16(cs, (uint16_t)((0x1bee) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01dc:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bfa)));
    ds = b1_rd16(cs, (uint16_t)((0x1bfa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01eb;
    goto L_028e;
L_01eb:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bee)));
    ds = b1_rd16(cs, (uint16_t)((0x1bee) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bea)));
    ds = b1_rd16(cs, (uint16_t)((0x1bea) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x07A1U, ax, dx); /* ext_vrtx_qwait */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bfa)));
    ds = b1_rd16(cs, (uint16_t)((0x1bfa) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0xFFFDU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bee)));
    ds = b1_rd16(cs, (uint16_t)((0x1bee) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16))));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_026e;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    es = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_01dc;
L_026e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a))));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_01dc;
L_028e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x50);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_bb96_0000(); /* BB96:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    es = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) != (cmp_b)) goto L_02c0;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
L_02c0:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x50))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0340;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c1e) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0303;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c02)));
    ds = b1_rd16(cs, (uint16_t)((0x1c02) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0303;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf2)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf2) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c02)));
    ds = b1_rd16(cs, (uint16_t)((0x1c02) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0303;
    goto L_0417;
L_0303:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c22)));
    ds = b1_rd16(cs, (uint16_t)((0x1c22) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0340;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0340;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf6)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf6) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0340;
    goto L_0417;
L_0340:;
    b1_wr16(ss, (uint16_t)(bp - 0x5c), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 0x5e), (uint16_t)(0x1U));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    es = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) != (cmp_b)) goto L_0364;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0364:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x5c))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_03a3;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x5e))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_03a3;
    goto L_0426;
L_03a3:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c02)));
    ds = b1_rd16(cs, (uint16_t)((0x1c02) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_03dd;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bfe)));
    ds = b1_rd16(cs, (uint16_t)((0x1bfe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_03dd;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c2a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c2a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf2)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf2) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c26)));
    ds = b1_rd16(cs, (uint16_t)((0x1c26) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c02)));
    ds = b1_rd16(cs, (uint16_t)((0x1c02) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_03dd:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0417;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c06)));
    ds = b1_rd16(cs, (uint16_t)((0x1c06) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0417;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c32)));
    ds = b1_rd16(cs, (uint16_t)((0x1c32) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf6)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf6) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c2e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c2e) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0417:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bee)));
    ds = b1_rd16(cs, (uint16_t)((0x1bee) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    goto L_01ba;
L_0426:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x56);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_04a7;
    goto L_053d;
L_04a7:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c36)));
    es = b1_rd16(cs, (uint16_t)((0x1c36) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x56)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x54)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_04c6;
    ax = (uint16_t)(0x1U);
    goto L_04c8;
L_04c6:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_04c8:;
    b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c3a)));
    es = b1_rd16(cs, (uint16_t)((0x1c3a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x56)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x54)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_04ea;
    ax = (uint16_t)(0x1U);
    goto L_04ec;
L_04ea:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_04ec:;
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c3e)));
    es = b1_rd16(cs, (uint16_t)((0x1c3e) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x56)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x54)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_0510;
    ax = (uint16_t)(0x1U);
    goto L_0512;
L_0510:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0512:;
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c42)));
    es = b1_rd16(cs, (uint16_t)((0x1c42) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x5a)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x58)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_0536;
    ax = (uint16_t)(0x1U);
    goto L_0538;
L_0536:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0538:;
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(ax));
    goto L_058d;
L_053d:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c3e)));
    es = b1_rd16(cs, (uint16_t)((0x1c3e) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x56)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x54)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_055c;
    ax = (uint16_t)(0x1U);
    goto L_055e;
L_055c:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_055e:;
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c42)));
    es = b1_rd16(cs, (uint16_t)((0x1c42) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x5a)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x58)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_0580;
    ax = (uint16_t)(0x1U);
    goto L_0582;
L_0580:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0582:;
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(ax));
L_058d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c36)));
    ds = b1_rd16(cs, (uint16_t)((0x1c36) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c3a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c3a) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3e)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c3e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c3e) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c42)));
    ds = b1_rd16(cs, (uint16_t)((0x1c42) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_8b51_0a46(); /* 8B51:0A46 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c46)));
    ds = b1_rd16(cs, (uint16_t)((0x1c46) + 2U));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) != (cmp_b)) goto L_05ea;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x48)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((cmp_a) == (cmp_b)) goto L_0632;
L_05ea:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_05f5;
    ax = (uint16_t)(0xDU);
    goto L_05f8;
L_05f5:;
    ax = (uint16_t)(0x7U);
L_05f8:;
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c46)));
    ds = b1_rd16(cs, (uint16_t)((0x1c46) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x48)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(ax));
    goto L_0678;
L_0632:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0678;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0644;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0678;
L_0644:;
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0x8U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c4a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c4a) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_066c;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_066c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c4a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c4a) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0678;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
L_0678:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0693;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0693:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_8b51_0a46(); /* 8B51:0A46 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c02)));
    ds = b1_rd16(cs, (uint16_t)((0x1c02) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_06f1;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bfe)));
    ds = b1_rd16(cs, (uint16_t)((0x1bfe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_06f1;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c2a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c2a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf2)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf2) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c26)));
    ds = b1_rd16(cs, (uint16_t)((0x1c26) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c02)));
    ds = b1_rd16(cs, (uint16_t)((0x1c02) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_06f1:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_072b;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c06)));
    ds = b1_rd16(cs, (uint16_t)((0x1c06) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_072b;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c32)));
    ds = b1_rd16(cs, (uint16_t)((0x1c32) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1bf6)));
    ds = b1_rd16(cs, (uint16_t)((0x1bf6) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c2e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c2e) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c0a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c0a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_072b:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c4e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c4e) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) != (cmp_b)) goto L_073f;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x48)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    if ((cmp_a) == (cmp_b)) goto L_0787;
L_073f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_074a;
    ax = (uint16_t)(0xDU);
    goto L_074d;
L_074a:;
    ax = (uint16_t)(0x7U);
L_074d:;
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c4e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c4e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x48)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x32);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(ax));
    goto L_07cd;
L_0787:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_07cd;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x36))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0799;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_07cd;
L_0799:;
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(0x8U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c4a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c4a) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_07c1;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x32);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07c1:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c4a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c4a) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_07cd;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
L_07cd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_07e8;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x21U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07e8:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_07f4;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0809;
L_07f4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0809:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x52);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x52))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0826;
    goto L_08bc;
L_0826:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0856;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x41U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0856:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0886;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x42U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0886:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0892;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_08bc;
L_0892:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x43U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08bc:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_08c5;
    goto L_0417;
L_08c5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_08d4;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x36))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_08d4;
    goto L_0417;
L_08d4:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_08ef;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08ef:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x36))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_090a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x30U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_090a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C6EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x31U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0417;
    return ax;
}

/* ============================================================================
 * B592:0C70 (phys 0xB6590..0xB6658, size=201B, 79 insns)
 * ============================================================================ */
uint16_t b1_b592_0c70(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x8U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0cf3;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_8b51_292e(); /* 8B51:292E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x16)))); /* fld dword ptr [bp - 0x16] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_04c8(); /* CF28:04C8 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    goto L_0d16;
L_0cf3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c42)));
    ds = b1_rd16(cs, (uint16_t)((0x1c42) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_b592_0e7d(); /* B592:0E7D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
L_0d16:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b592_0fe6(); /* B592:0FE6 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0D39 (phys 0xB6659..0xB679C, size=324B, 124 insns)
 * ============================================================================ */
uint16_t b1_b592_0d39(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(0x8U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0d77;
    goto L_0e05;
L_0d77:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    ax = b1_8b51_292e(); /* 8B51:292E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x14)))); /* fld dword ptr [bp - 0x14] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_04c8(); /* CF28:04C8 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    ax = b1_8b51_292e(); /* 8B51:292E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x14)))); /* fld dword ptr [bp - 0x14] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_04c8(); /* CF28:04C8 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    goto L_0e4b;
L_0e05:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c16)));
    ds = b1_rd16(cs, (uint16_t)((0x1c16) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c3e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c3e) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_b592_0e7d(); /* B592:0E7D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c1a)));
    ds = b1_rd16(cs, (uint16_t)((0x1c1a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c42)));
    ds = b1_rd16(cs, (uint16_t)((0x1c42) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_b592_0e7d(); /* B592:0E7D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
L_0e4b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b592_0f3f(); /* B592:0F3F */
    cmp_a = (uint16_t)((sp) + (0x1CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0E7D (phys 0xB679D..0xB685E, size=194B, 64 insns)
 * ============================================================================ */
uint16_t b1_b592_0e7d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    bx = (uint16_t)(0xE99U);
    cx = (uint16_t)(0x3U);
L_0e8e:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_0e8e;
    if ((cmp_a) != (cmp_b)) goto L_0ec7;
    /* indirect cs jump: word ptr cs:[bx + 6] */
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si - 0x7fff))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si - 0x7fff), (uint8_t)(cmp_a));
    /* bsr cx, word ptr [0xea7] */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
L_0eaf:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0f17;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    goto L_0eaf;
L_0ec7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fimul word ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_04c8(); /* CF28:04C8 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_0f17:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0F3F (phys 0xB685F..0xB6905, size=167B, 58 insns)
 * ============================================================================ */
uint16_t b1_b592_0f3f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0f79;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0f79;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x7FFFU);
    if ((cmp_a) != (cmp_b)) goto L_0f63;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))); cmp_b = (uint16_t)(0x7FFFU);
    if ((cmp_a) == (cmp_b)) goto L_0f79;
L_0f63:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x8001U);
    if ((cmp_a) != (cmp_b)) goto L_0f71;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))); cmp_b = (uint16_t)(0x8001U);
    if ((cmp_a) == (cmp_b)) goto L_0f79;
L_0f71:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x22)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x24)));
    if ((cmp_a) == (cmp_b)) goto L_0f80;
L_0f79:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x8000U));
    goto L_0fc3;
L_0f80:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x1a)))); /* fld qword ptr [bp + 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x7FFFU);
    if ((cmp_a) != (cmp_b)) goto L_0f9a;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x8001U));
    goto L_0fc3;
L_0f9a:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x8001U);
    if ((cmp_a) != (cmp_b)) goto L_0fa8;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x7FFFU));
    goto L_0fc3;
L_0fa8:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))); cmp_b = (uint16_t)(0x7FFFU);
    if ((cmp_a) == (cmp_b)) goto L_0fb6;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))); cmp_b = (uint16_t)(0x8001U);
    if ((cmp_a) != (cmp_b)) goto L_0fbe;
L_0fb6:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    goto L_0fc3;
L_0fbe:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
L_0fc3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x22))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b592_0fe6(); /* B592:0FE6 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:0FE6 (phys 0xB6906..0xB69B2, size=173B, 51 insns)
 * ============================================================================ */
uint16_t b1_b592_0fe6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    bx = (uint16_t)(0x100EU);
    cx = (uint16_t)(0x3U);
L_1003:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_1003;
    if ((cmp_a) != (cmp_b)) goto L_103e;
    /* indirect cs jump: word ptr cs:[bx + 6] */
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si - 0x7fff))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si - 0x7fff), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(0x2e10))) + (((uint8_t)((dx >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(0x2e10), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(0x70b8))) + (((uint8_t)(cx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(0x70b8), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((((uint8_t)(ax & 0xFFU))) - (0x50U)); cmp_b = 0U; ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    goto L_108a;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x3EU));
    goto L_1044;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x3CU));
    goto L_1044;
L_103e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x20U));
L_1044:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x10)))); /* fld qword ptr [bp + 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C7BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (0x1U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
L_106a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di - 1))); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) != (cmp_b)) goto L_1078;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_106a;
L_1078:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))));
    ax = b1_bb67_0000(); /* BB67:0000 */
L_108a:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:1093 (phys 0xB69B3..0xB6A6E, size=188B, 72 insns)
 * ============================================================================ */
uint16_t b1_b592_1093(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_1301(); /* B592:1301 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_10b3;
    goto L_1144;
L_10b3:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_10c2;
    case 1U: goto L_1122;
    case 2U: goto L_1132;
    default: break;
    }
L_10c2:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 4] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C80U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
L_10fc:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di - 1))); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) != (cmp_b)) goto L_110a;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    goto L_10fc;
L_110a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb67_0000(); /* BB67:0000 */
L_111d:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_1149;
L_1122:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_b592_1450(); /* B592:1450 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_1149;
L_1132:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C85U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    goto L_111d;
L_1144:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_1149:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:114F (phys 0xB6A6F..0xB6B2B, size=189B, 72 insns)
 * ============================================================================ */
uint16_t b1_b592_114f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_1301(); /* B592:1301 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_1170;
    goto L_1201;
L_1170:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_117f;
    case 1U: goto L_11df;
    case 2U: goto L_11ef;
    default: break;
    }
L_117f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 4] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C8EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
L_11b9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di - 1))); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) != (cmp_b)) goto L_11c7;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    goto L_11b9;
L_11c7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb67_0000(); /* BB67:0000 */
L_11da:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_1206;
L_11df:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_b592_1450(); /* B592:1450 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_1206;
L_11ef:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C93U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    goto L_11da;
L_1201:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_1206:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:120C (phys 0xB6B2C..0xB6C20, size=245B, 93 insns)
 * ============================================================================ */
uint16_t b1_b592_120c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_1301(); /* B592:1301 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_1238;
    goto L_12f6;
L_1238:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_1247;
    case 1U: goto L_12c7;
    case 2U: goto L_12e4;
    default: break;
    }
L_1247:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b592_1301(); /* B592:1301 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_1260;
    goto L_12f6;
L_1260:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_126f;
    case 1U: goto L_12c7;
    case 2U: goto L_12d7;
    default: break;
    }
L_126f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1C9CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(dx));
L_12a1:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x10) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di - 1))); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) != (cmp_b)) goto L_12af;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x10))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(cmp_a));
    goto L_12a1;
L_12af:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb67_0000(); /* BB67:0000 */
L_12c2:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_12fb;
L_12c7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    ax = b1_b592_1450(); /* B592:1450 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_12fb;
L_12d7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1CA1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    goto L_12ef;
L_12e4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1CAAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
L_12ef:;
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    goto L_12c2;
L_12f6:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_12fb:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:1301 (phys 0xB6C21..0xB6D6F, size=335B, 130 insns)
 * ============================================================================ */
uint16_t b1_b592_1301(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x24U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_133c;
    goto L_1447;
L_133c:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_1428;
    case 1U: goto L_140e;
    case 2U: goto L_13e2;
    default: break;
    }
L_134b:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_1355;
    goto L_1447;
L_1355:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_8b51_292e(); /* 8B51:292E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 4] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0278(); /* CF28:0278 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1c52] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_139e;
    ax = (uint16_t)(0x1U);
    goto L_144a;
L_139e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1c5a] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_13b4;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_13d8;
L_13b4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x24] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1c62)))); /* fild word ptr cs:[0x1c62] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x24] */
L_13d8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_144a;
L_13e2:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x8U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_13f2;
    ax = (uint16_t)(0x1U);
    goto L_13f5;
L_13f2:;
    ax = (uint16_t)(0x2U);
L_13f5:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_134b;
L_140e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1428;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_1428:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x6U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_143a;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c3e)));
    ds = b1_rd16(cs, (uint16_t)((0x1c3e) + 2U));
    goto L_143f;
L_143a:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c42)));
    ds = b1_rd16(cs, (uint16_t)((0x1c42) + 2U));
L_143f:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    goto L_134b;
L_1447:;
    ax = (uint16_t)(0x2U);
L_144a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:1450 (phys 0xB6D70..0xB6DA6, size=55B, 24 insns)
 * ============================================================================ */
uint16_t b1_b592_1450(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF7DEU, 0x006FU, ax, dx); /* ext_memset_bytes */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x20U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x9FU));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:1487 (phys 0xB6DA7..0xB6F6C, size=454B, 174 insns)
 * ============================================================================ */
uint16_t b1_b592_1487(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_14d5;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_14c8;
    ax = (uint16_t)(0x6U);
    goto L_14cb;
L_14c8:;
    ax = (uint16_t)(0x7U);
L_14cb:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0x4U));
    goto L_14f1;
L_14d5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_14f1;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_14e6;
    ax = (uint16_t)(0x3U);
    goto L_14e9;
L_14e6:;
    ax = (uint16_t)(0x4U);
L_14e9:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0x2U));
L_14f1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1534;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1534;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    goto L_1542;
L_1534:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
L_1542:;
    ax = b1_8b51_292e(); /* 8B51:292E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 4] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1588;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x30U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsubr dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 4] */
    (void)b1_fpu_pop();
L_1588:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x24] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x24)))); /* fld qword ptr [bp - 0x24] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x24] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x24)))); /* fld qword ptr [bp - 0x24] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1CB3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(dx));
L_15c7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1c) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di - 1))); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) != (cmp_b)) goto L_15d5;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x1c))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(cmp_a));
    goto L_15c7;
L_15d5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_bb67_0000(); /* BB67:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x24)))); /* fld qword ptr [bp - 0x24] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 4] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1c68))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1c64)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c66)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1c6a)))); /* fild word ptr cs:[0x1c6a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x2c] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1c68))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1c64)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x2c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 4] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1c68))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1c64)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B592:164D (phys 0xB6F6D..0xB701E, size=178B, 72 insns)
 * ============================================================================ */
uint16_t b1_b592_164d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB592U, es = 0xB592U, ss = 0x1130U, cs = 0xB592U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c64)));
    es = b1_rd16(cs, (uint16_t)((0x1c64) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c64)));
    ds = b1_rd16(cs, (uint16_t)((0x1c64) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr es:[si] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1CB9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(dx));
L_16b5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x10) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di - 1))); cmp_b = (uint16_t)(0x20U);
    if ((cmp_a) != (cmp_b)) goto L_16c3;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x10))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(cmp_a));
    goto L_16b5;
L_16c3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_bb67_0000(); /* BB67:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1c6a)))); /* fild word ptr cs:[0x1c6a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x18] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1c64)));
    ds = b1_rd16(cs, (uint16_t)((0x1c64) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x18), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x18] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CAD3:0000 (phys 0xCAD30..0xCAD4F, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_cad3_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCAD3U, es = 0xCAD3U, ss = 0x1130U, cs = 0xCAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x40U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xafc)));
    ds = b1_rd16(cs, (uint16_t)((0xafc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CAD3:0020 (phys 0xCAD50..0xCAD6F, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_cad3_0020(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCAD3U, es = 0xCAD3U, ss = 0x1130U, cs = 0xCAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x41U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb00)));
    ds = b1_rd16(cs, (uint16_t)((0xb00) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CAD3:0040 (phys 0xCAD70..0xCAD93, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_cad3_0040(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCAD3U, es = 0xCAD3U, ss = 0x1130U, cs = 0xCAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x42U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb04)));
    ds = b1_rd16(cs, (uint16_t)((0xb04) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CAD3:0064 (phys 0xCAD94..0xCADB7, size=36B, 18 insns)
 * ============================================================================ */
uint16_t b1_cad3_0064(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCAD3U, es = 0xCAD3U, ss = 0x1130U, cs = 0xCAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x18U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x43U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0549U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb08)));
    ds = b1_rd16(cs, (uint16_t)((0xb08) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CAD3:00A8 (phys 0xCADD8..0xCB102, size=811B, 251 insns)
 * VRTX Task 19 (prio 100, Bank 1, FPU): 8-slot round-robin waveform display/math scheduler
 * ============================================================================ */
uint16_t task19_wfm_scheduler(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCAD3U, es = 0xCAD3U, ss = 0x1130U, cs = 0xCAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_ce72_0040(); /* CE72:0040 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb10)));
    ds = b1_rd16(cs, (uint16_t)((0xb10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb14)));
    ds = b1_rd16(cs, (uint16_t)((0xb14) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = b1_c7bf_0efe(); /* C7BF:0EFE */
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_00d1:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0124;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_00d1;
L_0124:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1c)));
    ds = b1_rd16(cs, (uint16_t)((0xb1c) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb20)));
    ds = b1_rd16(cs, (uint16_t)((0xb20) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x07A1U, ax, dx); /* ext_vrtx_qwait */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb24)));
    ds = b1_rd16(cs, (uint16_t)((0xb24) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    ds = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb34)));
    ds = b1_rd16(cs, (uint16_t)((0xb34) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
L_0167:;
    ax = b1_cad3_03d9(); /* CAD3:03D9 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0179;
    goto L_034a;
L_0179:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb24)));
    es = b1_rd16(cs, (uint16_t)((0xb24) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb30)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb32)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb26)));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_01ad;
    goto L_0345;
L_01ad:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_01c9;
    goto L_0345;
L_01c9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_01de;
    goto L_0345;
L_01de:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0240;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_c8d2_0000(); /* C8D2:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb10)));
    ds = b1_rd16(cs, (uint16_t)((0xb10) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_022b;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb38)));
    ds = b1_rd16(cs, (uint16_t)((0xb38) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_022b;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb10)));
    ds = b1_rd16(cs, (uint16_t)((0xb10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb0c)));
    ds = b1_rd16(cs, (uint16_t)((0xb0c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_022b:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3c)));
    ds = b1_rd16(cs, (uint16_t)((0xb3c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0269;
L_0240:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3c)));
    ds = b1_rd16(cs, (uint16_t)((0xb3c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
L_0269:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_c7bf_0c44(); /* C7BF:0C44 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(0x0U));
L_0298:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_031e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0298;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0298;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (bp)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(ss);
    cmp_a = (uint16_t)((ax) - (0x1EU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x20))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 4))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(cmp_a));
    goto L_0298;
L_031e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0334;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20))));
    ax = b1_c7bf_0a07(); /* C7BF:0A07 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0334:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3c)));
    ds = b1_rd16(cs, (uint16_t)((0xb3c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_034a;
L_0345:;
    ax = b1_call_far(0xCAD3U, 0x0987U, ax, dx); /* wfm_sched_advance */
L_034a:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb10)));
    ds = b1_rd16(cs, (uint16_t)((0xb10) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0359;
    goto L_0167;
L_0359:;
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0x0U));
L_0363:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26))); cmp_b = (uint16_t)(0xCU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03be;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb40)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb42)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_03b9;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xb48))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xb44)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb46)));
    b1_wr16(ss, (uint16_t)(bp - 0x2a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x2a) + 2U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x2a) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 6)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(es, (uint16_t)(bx + 0x10)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 0x12)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_03b9;
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0x1U));
    goto L_03be;
L_03b9:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x26))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(cmp_a));
    goto L_0363;
L_03be:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x24))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_03c7;
    goto L_0167;
L_03c7:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb10)));
    ds = b1_rd16(cs, (uint16_t)((0xb10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    goto L_0167;
    return ax;
}

/* ============================================================================
 * CAD3:03D9 (phys 0xCB109..0xCB290, size=392B, 141 insns)
 * ============================================================================ */
uint16_t b1_cad3_03d9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCAD3U, es = 0xCAD3U, ss = 0x1130U, cs = 0xCAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_03e1:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb04)));
    ds = b1_rd16(cs, (uint16_t)((0xb04) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_042b;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_042b;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xafc)));
    ds = b1_rd16(cs, (uint16_t)((0xafc) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb00)));
    ds = b1_rd16(cs, (uint16_t)((0xb00) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x07A1U, ax, dx); /* ext_vrtx_qwait */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_042b:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb08)));
    ds = b1_rd16(cs, (uint16_t)((0xb08) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0450;
    goto L_0549;
L_0450:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3c)));
    ds = b1_rd16(cs, (uint16_t)((0xb3c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_049e;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    if ((cmp_a) == (cmp_b)) goto L_048a;
    goto L_053a;
L_048a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x1U));
    goto L_053a;
L_049e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_04a7;
    goto L_053a;
L_04a7:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
L_04b1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_053a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    if ((cmp_a) != (cmp_b)) goto L_04b1;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    if ((cmp_a) != (cmp_b)) goto L_04b1;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_04b1;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 4))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(cmp_a));
    goto L_04b1;
L_053a:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3c)));
    ds = b1_rd16(cs, (uint16_t)((0xb3c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0549:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0552;
    goto L_03e1;
L_0552:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_055b;
    goto L_03e1;
L_055b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CAD3:0561 (phys 0xCB291..0xCB4A1, size=529B, 180 insns)
 * ============================================================================ */
uint16_t b1_cad3_0561(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCAD3U, es = 0xCAD3U, ss = 0x1130U, cs = 0xCAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3c)));
    ds = b1_rd16(cs, (uint16_t)((0xb3c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_057e:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_05a2;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb30)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb32)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) != (cmp_b)) goto L_059f;
    goto L_075d;
L_059f:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_057e;
L_05a2:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb30)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb32)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_05fd;
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_0614;
L_05fd:;
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0614:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x1U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb08)));
    ds = b1_rd16(cs, (uint16_t)((0xb08) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c7bf_06f7(); /* C7BF:06F7 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_0678:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_06f3;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0678;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb08)));
    ds = b1_rd16(cs, (uint16_t)((0xb08) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_c7bf_0000(); /* C7BF:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 4))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(cmp_a));
    goto L_0678;
L_06f3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb18)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb1a)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0729;
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0729;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_0729:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0730:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb28)));
    ds = b1_rd16(cs, (uint16_t)((0xb28) + 2U));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_075d;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb30)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb32)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0730;
L_075d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3c)));
    ds = b1_rd16(cs, (uint16_t)((0xb3c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CB88:0000 (phys 0xCB880..0xCBA51, size=466B, 175 insns)
 * ============================================================================ */
uint16_t b1_cb88_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCB88U, es = 0xCB88U, ss = 0x1130U, cs = 0xCB88U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
L_000d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_002d;
    goto L_01ca;
L_002d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_000d;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0078;
    goto L_0105;
L_0078:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cb88_03eb(); /* CB88:03EB */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_000d;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_cb88_01d2(); /* CB88:01D2 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x460)));
    ds = b1_rd16(cs, (uint16_t)((0x460) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00da;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00da:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x43U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0x2U));
L_00ea:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_000d;
L_0105:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cb88_03eb(); /* CB88:03EB */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_011b;
    goto L_01b7;
L_011b:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x460)));
    ds = b1_rd16(cs, (uint16_t)((0x460) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0140;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0140:;
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(0x1DU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x460)));
    ds = b1_rd16(cs, (uint16_t)((0x460) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x1U));
L_0174:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9b4e_0352(); /* 9B4E:0352 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_019b;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    if ((cmp_a) == (cmp_b)) goto L_0174;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
L_019b:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_01a4;
    goto L_000d;
L_01a4:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x43U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0x0U));
    goto L_00ea;
L_01b7:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x43U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0x1U));
    goto L_00ea;
L_01ca:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CB88:01D2 (phys 0xCBA52..0xCBBB7, size=358B, 136 insns)
 * ============================================================================ */
uint16_t b1_cb88_01d2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCB88U, es = 0xCB88U, ss = 0x1130U, cs = 0xCB88U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x5AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_01e8;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_01eb;
L_01e8:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_01eb:;
    b1_wr16(ss, (uint16_t)(bp - 0x56), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_01f9;
    ax = (uint16_t)(0xFFU);
    goto L_01fc;
L_01f9:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_01fc:;
    b1_wr16(ss, (uint16_t)(bp - 0x58), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0234;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1EU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x56)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x58)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
L_0227:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    goto L_032f;
L_0234:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0253;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x5a))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x5a), (uint16_t)(cmp_a));
    goto L_0259;
L_0253:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 0x5a), (uint16_t)(ax));
L_0259:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x54);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x5a))));
    ax = b1_a55e_0000(); /* A55E:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0275;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
    goto L_0332;
L_0275:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4a))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_027e;
    goto L_031c;
L_027e:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x15U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x56)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x58)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0332;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x54)))); /* fld qword ptr [bp - 0x54] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b251_06b9(); /* B251:06B9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x54), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x54] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x1CU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x56)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x464)))); /* fld qword ptr cs:[0x464] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x54] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x54), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x54] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x54)))); /* fld qword ptr [bp - 0x54] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x46c)));
    ds = b1_rd16(cs, (uint16_t)((0x46c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_030e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_07e0(); /* A85C:07E0 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_030e:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    goto L_0227;
L_031c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x58))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x56))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x54);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a55e_0627(); /* A55E:0627 */
L_032f:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0332:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CB88:0338 (phys 0xCBBB8..0xCBC6A, size=179B, 73 insns)
 * ============================================================================ */
uint16_t b1_cb88_0338(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCB88U, es = 0xCB88U, ss = 0x1130U, cs = 0xCB88U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
L_0345:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0365;
    goto L_03e5;
L_0365:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0345;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x43U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x4U);
    if ((cmp_a) != (cmp_b)) goto L_03bf;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    goto L_03ca;
L_03bf:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x8U);
    if ((cmp_a) != (cmp_b)) goto L_03ca;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x2U));
L_03ca:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0345;
L_03e5:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CB88:03EB (phys 0xCBC6B..0xCBCDE, size=116B, 50 insns)
 * ============================================================================ */
uint16_t b1_cb88_03eb(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCB88U, es = 0xCB88U, ss = 0x1130U, cs = 0xCB88U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_0403:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0456;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(di); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((cmp_a) != (cmp_b)) goto L_0403;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    if ((cmp_a) == (cmp_b)) goto L_0403;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0459;
L_0456:;
    ax = (uint16_t)(0x1U);
L_0459:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:0000 (phys 0xCBCF0..0xCBD16, size=39B, 18 insns)
 * ============================================================================ */
uint16_t b1_cbcf_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x696)));
    es = b1_rd16(cs, (uint16_t)((0x696) + 2U));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    cmp_a = (uint16_t)((di) - 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (b1_rd16(es, (uint16_t)(bx)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 2)));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di))) & 0xFFU));
    /* cwde  */
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:0027 (phys 0xCBD17..0xCBD26, size=16B, 10 insns)
 * ============================================================================ */
uint16_t b1_cbcf_0027(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:0037 (phys 0xCBD27..0xCBD64, size=62B, 24 insns)
 * ============================================================================ */
uint16_t b1_cbcf_0037(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    cmp_a = (uint16_t)((di) + (ax)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    es = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(es, (uint16_t)(si))) & 0xFFU));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    es = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    cmp_a = (uint16_t)((di) + (b1_rd16(es, (uint16_t)(si)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:0075 (phys 0xCBD65..0xCBD98, size=52B, 19 insns)
 * ============================================================================ */
uint16_t b1_cbcf_0075(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    ds = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:00A9 (phys 0xCBD99..0xCBDE3, size=75B, 31 insns)
 * ============================================================================ */
uint16_t b1_cbcf_00a9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a10c_0170(); /* A10C:0170 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00eb;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a10c_0000(); /* A10C:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00eb:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:00F4 (phys 0xCBDE4..0xCBE10, size=45B, 21 insns)
 * ============================================================================ */
uint16_t b1_cbcf_00f4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9bce_0046(); /* 9BCE:0046 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:0121 (phys 0xCBE11..0xCC2C5, size=1205B, 267 insns)
 * ============================================================================ */
uint16_t b1_cbcf_0121(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 4] */
    (void)b1_fpu_pop();
L_0151:;
    ax = b1_cbcf_0000(); /* CBCF:0000 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    ds = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x6c2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
L_016e:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(cs, (uint16_t)(bx + 0x6da))) & 0xFFU));
    /* cwde  */
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(di);
    if ((cmp_a) != (cmp_b)) goto L_01bb;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    ds = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(cs, (uint16_t)(bx + 0x6db))) & 0xFFU));
    cmp_a = (uint16_t)(((uint8_t)(ax & 0xFFU))); cmp_b = (uint16_t)(b1_rd8(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_01b6;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(cs, (uint16_t)(bx + 0x6dc))) & 0xFFU));
    cmp_a = (uint16_t)(((uint8_t)(ax & 0xFFU))); cmp_b = (uint16_t)(b1_rd8(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01b6;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
    goto L_01bb;
L_01b6:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_016e;
L_01bb:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_01eb;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x11U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    ds = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di))) & 0xFFU));
    /* cwde  */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x9CU));
L_01eb:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(cs, (uint16_t)(di + 0x6de))) & 0xFFU));
    /* cwde  */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x11U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_020a;
    goto L_0495;
L_020a:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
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
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0254;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    es = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    cmp_a = (uint16_t)((di) + (b1_rd16(es, (uint16_t)(bx)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
L_0254:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((cmp_a) == (cmp_b)) goto L_0263;
    goto L_0151;
L_0263:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x4U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x9DU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x11U));
    goto L_05d0;
L_0281:;
    ax = b1_cbcf_0027(); /* CBCF:0027 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a0))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e))));
    ax = b1_cbcf_00f4(); /* CBCF:00F4 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02a6;
    goto L_05d0;
L_02a6:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x11U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x9DU));
    goto L_05d0;
L_02c4:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    cmp_a = (uint16_t)((di) + (ax)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    es = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(es, (uint16_t)(bx))) & 0xFFU));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    es = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    cmp_a = (uint16_t)((di) + (b1_rd16(es, (uint16_t)(bx)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a0))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e))));
    ax = b1_cbcf_00a9(); /* CBCF:00A9 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0316;
    goto L_05d0;
L_0316:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x11U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x3U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xA9U));
    goto L_05d0;
L_0334:;
    ax = b1_cbcf_0027(); /* CBCF:0027 */
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(cs, (uint16_t)(di + 0x6df))) & 0xFFU));
    /* cwde  */
L_0349:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
L_034e:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_05d0;
L_0353:;
    ax = b1_cbcf_0027(); /* CBCF:0027 */
    goto L_05d0;
L_035b:;
    ax = b1_cbcf_0027(); /* CBCF:0027 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a0))));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    cmp_a = (uint16_t)((ax) + (0x3U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF818U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_03bf;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x100U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_03bf;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03b5;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x10EU));
L_03a9:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xAU));
    goto L_05d0;
L_03b5:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    goto L_034e;
L_03bf:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x101U));
    goto L_03a9;
L_03ca:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c190_0b2b(); /* C190:0B2B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(dx));
    cmp_a = (uint16_t)((ax) | (dx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_03e5;
    goto L_04b4;
L_03e5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x6U);
    if ((cmp_a) == (cmp_b)) goto L_03f2;
    goto L_04b4;
L_03f2:;
    ax = b1_cbcf_0027(); /* CBCF:0027 */
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
L_03fa:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(cs, (uint16_t)(di + 0x6dd))) & 0xFFU));
    /* cwde  */
    si = (uint16_t)(ax);
    goto L_0237;
L_040f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x6U);
    if ((cmp_a) != (cmp_b)) goto L_044e;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = b1_cbcf_0027(); /* CBCF:0027 */
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)(0x438U);
    cx = (uint16_t)(0x5U);
L_042d:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_042d;
    if ((cmp_a) != (cmp_b)) goto L_044e;
    /* indirect cs jump: word ptr cs:[bx + 0xa] */
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(bx))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(bx), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx))) + (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((((uint8_t)(ax & 0xFFU))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    cmp_a = (uint16_t)((((uint8_t)(ax & 0xFFU))) + (0x55U)); cmp_b = 0U; ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    cmp_a = (uint16_t)((ax) + (0x555U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    cmp_a = (uint16_t)((ax) + (0x555U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_044e:;
    ax = b1_cbcf_0037(); /* CBCF:0037 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x4U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x9CU));
    goto L_05d0;
L_0468:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    goto L_05d0;
L_0473:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)(b1_rd8(cs, (uint16_t)(di + 0x6df))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_048d;
    ax = b1_cbcf_0027(); /* CBCF:0027 */
    goto L_03fa;
L_048d:;
    ax = b1_cbcf_0037(); /* CBCF:0037 */
    goto L_03fa;
L_0495:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6ba))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(cs, (uint16_t)(di + 0x6df))) & 0xFFU));
    /* cwde  */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = b1_cbcf_0037(); /* CBCF:0037 */
    goto L_05d0;
L_04b4:;
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    es = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(es, (uint16_t)(bx))) & 0xFFU));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    b1_wr8(ds, (uint16_t)(di + 1), (uint8_t)(0x0U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di))) & 0xFFU));
    /* cwde  */
    cmp_a = (uint16_t)((ax) - (0x30U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0349;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_04f2;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    ds = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFU));
    goto L_05c7;
L_04f2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a0))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e))));
    ax = b1_call_far(0xF818U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0540;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0540;
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6c0))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6bc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6be)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x100U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_0540;
L_052d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_05d0;
L_0540:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    ds = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFEU));
    goto L_05c7;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0576;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    ds = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFDU));
    goto L_05c7;
L_0576:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a0))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e))));
    ax = b1_call_far(0xF818U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_05b4;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x20U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_05b4;
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x6c0))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x6bc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6be)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x100U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_05b4;
    goto L_052d;
L_05b4:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    ds = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFCU));
L_05c7:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x107U));
L_05d0:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CBCF:05D6 (phys 0xCC2C6..0xCC381, size=188B, 64 insns)
 * ============================================================================ */
uint16_t b1_cbcf_05d6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCBCFU, es = 0xCBCFU, ss = 0x1130U, cs = 0xCBCFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_cbcf_0075(); /* CBCF:0075 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = b1_c190_0dfa(); /* C190:0DFA */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x696)));
    ds = b1_rd16(cs, (uint16_t)((0x696) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_0601:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cbcf_0121(); /* CBCF:0121 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_c190_0b6c(); /* C190:0B6C */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0657;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xA0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = b1_c190_0dfa(); /* C190:0DFA */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_066d;
L_0657:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x10U);
    if ((cmp_a) == (cmp_b)) goto L_066d;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x11U);
    if ((cmp_a) == (cmp_b)) goto L_066d;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0601;
L_066d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0685;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = b1_c190_0dfa(); /* C190:0DFA */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0685:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CC53:0000 (phys 0xCC530..0xCC572, size=67B, 28 insns)
 * ============================================================================ */
uint16_t b1_cc53_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCC53U, es = 0xCC53U, ss = 0x1130U, cs = 0xCC53U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF117U, 0x0367U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_003a;
    ax = b1_cc53_0043(); /* CC53:0043 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF117U, 0x0367U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_003a;
    ax = (uint16_t)(0xFFFFU);
    goto L_003d;
L_003a:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
L_003d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CC53:0043 (phys 0xCC573..0xCC5A8, size=54B, 17 insns)
 * ============================================================================ */
uint16_t b1_cc53_0043(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCC53U, es = 0xCC53U, ss = 0x1130U, cs = 0xCC53U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = b1_9e98_0887(); /* 9E98:0887 */
    ax = b1_call_far(0xF1D1U, 0x0046U, ax, dx);
    ax = b1_call_far(0xF117U, 0x0997U, ax, dx);
    ax = b1_9b4e_0539(); /* 9B4E:0539 */
    ax = b1_a261_0a01(); /* A261:0A01 */
    ax = b1_a196_046b(); /* A196:046B */
    ax = b1_a006_09aa(); /* A006:09AA */
    ax = b1_9e98_08d7(); /* 9E98:08D7 */
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CC5B:0000 (phys 0xCC5B0..0xCCA40, size=1169B, 439 insns)
 * ============================================================================ */
uint16_t b1_cc5b_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCC5BU, es = 0xCC5BU, ss = 0x1130U, cs = 0xCC5BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x58U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x44), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_a261_05ce(); /* A261:05CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0029;
    goto L_048b;
L_0029:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0046;
    goto L_0462;
L_0046:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) == (cmp_b)) goto L_004f;
    goto L_0462;
L_004f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    if ((cmp_a) == (cmp_b)) goto L_0071;
    ax = (uint16_t)(0xFFFEU);
    goto L_048b;
L_0071:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(0x1U));
L_007b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00f6;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    if ((cmp_a) != (cmp_b)) goto L_007b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x40);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x28))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_007b;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x28)));
    b1_wr16(ds, (uint16_t)(di - 0x24), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x14))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(cmp_a));
    goto L_007b;
L_00f6:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
L_0110:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x40);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3e))));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(dx));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0155;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_015d;
L_0155:;
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x50), (uint16_t)(ax));
L_015d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_call_far(0xF7DEU, 0x0053U, ax, dx); /* ext_memcpy_words */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0180;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0198;
L_0180:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x50);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0040U, ax, dx); /* param_db_set */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0198:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x5fa)))); /* fild word ptr cs:[0x5fa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x58), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x58] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x34)))); /* fld dword ptr [bp - 0x34] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x58] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_0226;
    b1_wr16(ss, (uint16_t)(bp - 0x4a), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb67_00e3(); /* BB67:00E3 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(ax));
    goto L_023a;
L_0226:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_023a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5fe)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x4a)));
    b1_wr16(ss, (uint16_t)(bp - 0x4c), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5fe)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x3a)))); /* fld qword ptr [di + 0x3a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3c] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5fe)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x32)))); /* fld qword ptr [di + 0x32] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x34), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x34] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0321;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b3d2_075f(); /* B3D2:075F */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x2c)))); /* fld dword ptr [bp - 0x2c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0x34] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x34), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x34] */
    (void)b1_fpu_pop();
L_0321:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5fe)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x42)))); /* fld qword ptr [di + 0x42] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3c] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5fe)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2e)));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5fe)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x50)))); /* fld dword ptr [di + 0x50] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x34), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x34] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x600))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x5fc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5fe)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x58)))); /* fld dword ptr [di + 0x58] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x34), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x34] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x15U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_02e0(); /* A261:02E0 */
L_0418:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_045d;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x14))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di - 0x24))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di - 0x24))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    goto L_0418;
L_045d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    goto L_048b;
L_0462:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3e))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_047d;
    goto L_0110;
L_047d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a261_0842(); /* A261:0842 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xFFFFU);
L_048b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CC5B:0491 (phys 0xCCA41..0xCCAED, size=173B, 76 insns)
 * ============================================================================ */
uint16_t b1_cc5b_0491(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCC5BU, es = 0xCC5BU, ss = 0x1130U, cs = 0xCC5BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aae8_0077(); /* AAE8:0077 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0538;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0538;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0538:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CC5B:053E (phys 0xCCAEE..0xCCBA9, size=188B, 75 insns)
 * ============================================================================ */
uint16_t b1_cc5b_053e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCC5BU, es = 0xCC5BU, ss = 0x1130U, cs = 0xCC5BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x1U));
L_0550:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0570;
    goto L_05f4;
L_0570:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) != (cmp_b)) goto L_0550;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0550;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
    goto L_0550;
L_05f4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CCBC:0000 (phys 0xCCBC0..0xCCDFE, size=575B, 213 insns)
 * ============================================================================ */
uint16_t b1_ccbc_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCCBCU, es = 0xCCBCU, ss = 0x1130U, cs = 0xCCBCU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    if ((cmp_a) != (cmp_b)) goto L_002a;
    goto L_0237;
L_002a:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0031:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aae8_0077(); /* AAE8:0077 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0064;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0031;
L_0064:;
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_006b;
    goto L_0237;
L_006b:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_ccbc_04a9(); /* CCBC:04A9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0083:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aae8_0077(); /* AAE8:0077 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00ee;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0083;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0083;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x544)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x546)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0083;
L_00ee:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x548)));
    ds = b1_rd16(cs, (uint16_t)((0x548) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(si));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ccbc_04c2(); /* CCBC:04C2 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0103:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_010b;
    goto L_01ed;
L_010b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0163;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9b4e_01a0(); /* 9B4E:01A0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0163:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01a7;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ccbc_023f(); /* CCBC:023F */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0196:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_ccbc_051b(); /* CCBC:051B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xFFFFU);
    goto L_0239;
L_01a7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9b4e_01a0(); /* 9B4E:01A0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9b4e_01a0(); /* 9B4E:01A0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0103;
L_01ed:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x548)));
    ds = b1_rd16(cs, (uint16_t)((0x548) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_ccbc_0306(); /* CCBC:0306 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_022c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_ccbc_023f(); /* CCBC:023F */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ccbc_0306(); /* CCBC:0306 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0224;
    goto L_0196;
L_0224:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
    goto L_0196;
L_022c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_ccbc_051b(); /* CCBC:051B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0237:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0239:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CCBC:023F (phys 0xCCDFF..0xCCEC5, size=199B, 73 insns)
 * ============================================================================ */
uint16_t b1_ccbc_023f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCCBCU, es = 0xCCBCU, ss = 0x1130U, cs = 0xCCBCU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_ccbc_04a9(); /* CCBC:04A9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0257:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_025f;
    goto L_0300;
L_025f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0291;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0291:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02ba;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_02ba:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9b4e_01a0(); /* 9B4E:01A0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x540)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x542)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9b4e_01a0(); /* 9B4E:01A0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0257;
L_0300:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CCBC:0306 (phys 0xCCEC6..0xCD068, size=419B, 167 insns)
 * ============================================================================ */
uint16_t b1_ccbc_0306(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCCBCU, es = 0xCCBCU, ss = 0x1130U, cs = 0xCCBCU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x0U));
L_0313:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_031e;
    goto L_040a;
L_031e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x544)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x546)));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_c691_011e(); /* C691:011E */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_037f;
    goto L_0410;
L_037f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_9b4e_013b(); /* 9B4E:013B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_03cb:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = (uint16_t)(0x8000U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_call_far(0xF7DEU, 0x008BU, ax, dx); /* ext_memset_words */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x10))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(cmp_a));
    goto L_0313;
L_040a:;
    ax = (uint16_t)(0xFFFFU);
    goto L_04a3;
L_0410:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_044a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_044a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_04a0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_c52b_050b(); /* C52B:050B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_c52b_05c8(); /* C52B:05C8 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_04a0;
    goto L_03cb;
L_04a0:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
L_04a3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}
