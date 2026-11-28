/**
 * @file hw_debugger.c
 * @brief Tektronix 11801 Executive Processor — Low-Level Hardware Debugger
 *        & Memory/I/O Action-List Monitor (ROM 0x8D860..0x90F60).
 *
 * Reconstructed from Ghidra headless decompilation of exp_bank0_80286.bin
 * (segment 8D86 + segment 8DEF, 47 functions).
 *
 * Overview:
 *  The 11801 includes a built-in interactive hardware debugger accessible from
 *  the diagnostic menu or RS-232 console. Technicians build a doubly-linked
 *  list of 42-byte (0x2A) "Action" nodes specifying Memory or I/O Read/Write
 *  operations (8-bit or 16-bit, with bank selection, length, fill value, and
 *  repeat count), save/recall named action lists, and execute them single-shot
 *  (T = Test) or continuously (L = Loop) until interrupted by RS-232 RX or
 *  Master PIC IR4 (IPC/Front-Panel).
 *
 * Menu Keys (ROM 0x8DDA0..0x8DEE2):
 *   (o) Operation   (r) Show Read   (w) Show Write  (m) Memory/IO
 *   (x) 8/16 Bits   (s) Address     (l) Length      (k) Bank
 *   (v) Value       (t) Times       (#) Action
 *   (I) Insert      (A) Add         (D) Delete      (C) Clear
 *   (P) Previous    (N) Next        (R) Recall      (S) Store
 *   (M) Remove      (U) Null        (T) Test        (L) Loop
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../include/hw_regs.h"

/* ============================================================================
 * External Common-ROM & Bank 0 Helpers
 * ============================================================================ */
extern void     diag_inb(uint16_t port, uint8_t *out_val);       /* E000:07E0 */
extern void     diag_outb(uint16_t port, uint8_t val);           /* E000:07F0 */
extern void    *dbg_heap_alloc(uint16_t pool_id, uint16_t size); /* F000:0D57 */
extern void     vrtx_qpost_msg(uint16_t q_id, const void *msg);  /* F000:314D */
extern int16_t  dbg_check_front_panel_abort(void);               /* F000:6AA3 */
extern void     dbg_sprintf(char *dst, const char *fmt, ...);    /* F000:8BE0 */
extern void     dbg_memcpy(void *dst, const void *src, uint16_t n); /* F000:9A40 */
extern uint8_t  dss_bank_to_char(uint16_t bank_id);              /* 81DF:0000 */

/* ============================================================================
 * Data Structures
 * ============================================================================ */

/**
 * @brief Debugger Action Node (42 bytes = 0x2A, doubly linked).
 *
 * Layout verified from debugger routines at 8DEF:0130, 8DEF:1C0E, and 8DEF:201F:
 *   +0x08: is_read     (0 = Write 'W', nonzero = Read 'R')
 *   +0x0A: is_memory   (0 = I/O 'I', nonzero = Memory 'M')
 *   +0x0E: bank_id     (mapped via 81DF:0000 to ASCII bank digit)
 *   +0x10: addr_lo     (16-bit offset or I/O port)
 *   +0x12: addr_hi     (16-bit segment / upper address)
 *   +0x14: count       (number of bytes/words to transfer)
 *   +0x22: prev        (far pointer to previous action node)
 *   +0x26: next        (far pointer to next action node)
 */
typedef struct dbg_action_node {
    uint16_t op_mode;               /* +0x00: operation flags / width */
    uint16_t show_read;             /* +0x02: display read data */
    uint16_t show_write;            /* +0x04: display written data */
    uint16_t width_bits;            /* +0x06: 8 or 16 bit access */
    int16_t  is_read;               /* +0x08: 0='W' Write, 1='R' Read */
    int16_t  is_memory;             /* +0x0A: 0='I' I/O, 1='M' Memory */
    uint16_t fill_value;            /* +0x0C: write pattern value */
    uint16_t bank_id;               /* +0x0E: MMU bank selector */
    uint16_t addr_lo;               /* +0x10: address low / port */
    uint16_t addr_hi;               /* +0x12: address high / segment */
    int16_t  length;                /* +0x14: transfer length */
    uint16_t repeat_times;          /* +0x16: loop iteration count */
    uint8_t  reserved[10];          /* +0x18..0x21 */
    struct dbg_action_node *prev;   /* +0x22 */
    struct dbg_action_node *next;   /* +0x26 */
} dbg_action_node_t;

/** Stored Action-List Directory Node (12 bytes = 0x0C, singly linked) */
typedef struct dbg_saved_list {
    dbg_action_node_t     *head;    /* +0x00: cloned action chain */
    void                  *subsys;  /* +0x04: target subsystem descriptor */
    struct dbg_saved_list *next;    /* +0x08: next saved list */
} dbg_saved_list_t;

/* Debugger State Globals (Segment 0x8000 data) */
static int16_t            g_dbg_stop_reason;    /* 8000:009C (2 = aborted) */
static int16_t            g_dbg_no_abort_poll;  /* 8000:00A0 */
static uint16_t           g_dbg_abort_qid;      /* 8000:00A4 */
static uint16_t           g_dbg_pool_id;        /* 8000:2E16 */
static uint16_t           g_dbg_action_idx;     /* 8000:2DAA */
static int16_t            g_dbg_action_count;   /* 8000:2DEA */
static dbg_action_node_t *g_dbg_cur_action;     /* 8000:2DBE */
static dbg_action_node_t *g_dbg_head_action;    /* 8000:2DCE */
static dbg_saved_list_t  *g_dbg_saved_head;     /* 8000:2E1A */
static dbg_saved_list_t  *g_dbg_saved_tail;     /* 8000:2E1E */

/** Debugger Menu Label Table (ROM 0x8DDA0..0x8DEE2) */
const char * const g_dbg_menu_labels[23] = {
    " (o) Operation ", " (r) Show Read ", " (w) Show Write", " (m) Memory/IO ",
    " (x) 8/16 Bits ", "  (s) Address  ", "  (l) Length   ", "  (k) Bank     ",
    "  (v) Value    ", "  (t) Times    ", " (#) Action",     "  (I) Insert   ",
    " (A) Add  ",      "  (D) Delete   ", " (C) Clear",      "  (P) Previous ",
    " (N) Next ",      "  (R) Recall   ", " (S) Store",      "  (M) Remove   ",
    " (U) Null ",      "  (T) Test     ", " (L) Loop "
};

/* ============================================================================
 * 1. Execution Abort Poll (8D86:0000)
 * ============================================================================ */

/**
 * @brief Poll hardware for operator abort during Loop/Test execution.
 * @address 8D86:0000 (phys 0x8D860, 9 callers)
 *
 * Checks:
 *  1. Master PIC IRR bit 4 (port 0x0900, OCW3=0x0A) + front-panel abort flag
 *  2. SCN2681 RS-232 DUART RxRDY (port 0x4202 bit 0 — any key pressed)
 *
 * @return 1 to continue looping, 0 if aborted (posts abort message to VRTX queue).
 */
uint16_t dbg_poll_continue(void)
{
    uint8_t pic_irr = 0;
    uint8_t duart_sra = 0;
    uint8_t abort_msg[2] = { 0, 0 };

    if (g_dbg_stop_reason != 0) {
        return 0;
    }
    if (g_dbg_no_abort_poll == 0) {
        diag_outb(IO_PIC_MASTER_CMD, 0x0AU); /* OCW3: Read IRR */
        diag_inb(IO_PIC_MASTER_CMD, &pic_irr);
        diag_inb(IO_DUART_SRA_CSRA, &duart_sra);

        bool fp_abort   = ((pic_irr & 0x10U) != 0) && (dbg_check_front_panel_abort() == 0);
        bool uart_abort = ((duart_sra & 0x01U) != 0);

        if (fp_abort || uart_abort) {
            vrtx_qpost_msg(g_dbg_abort_qid, abort_msg);
            g_dbg_stop_reason = 2;
            return 0;
        }
    }
    return 1;
}

/* ============================================================================
 * 2. Low-Level Memory/Block Primitives (8DEF:0076..010F)
 * ============================================================================ */

/** @brief Replace NUL bytes with spaces across a 55-char (0x37) display line.
 *  @address 8DEF:0076 (phys 0x8DF66, 2 callers) */
void dbg_pad_line_spaces(char *line)
{
    for (int16_t i = 0; i < 0x37; i++) {
        if (line[i] == '\0') {
            line[i] = ' ';
        }
    }
}

/** @brief 8-bit block copy (used for debugger Memory Read/Write operations).
 *  @address 8DEF:00A1 (phys 0x8DF91, 3 callers) */
void dbg_copy_bytes(volatile uint8_t *dst, const volatile uint8_t *src, int16_t count)
{
    while (count-- != 0) {
        *dst++ = *src++;
    }
}

/** @brief 16-bit word block copy (used for 16-bit Memory Read/Write operations).
 *  @address 8DEF:00C7 (phys 0x8DFB7, 3 callers) */
void dbg_copy_words(volatile uint16_t *dst, const volatile uint16_t *src, int16_t count)
{
    while (count-- != 0) {
        *dst++ = *src++;
    }
}

/** @brief 8-bit memory fill with constant pattern.
 *  @address 8DEF:00EF (phys 0x8DFDF, 2 callers) */
void dbg_fill_bytes(volatile uint8_t *dst, uint8_t val, int16_t count)
{
    while (count-- != 0) {
        *dst++ = val;
    }
}

/** @brief 16-bit memory fill with constant pattern.
 *  @address 8DEF:010F (phys 0x8DFFF, 2 callers) */
void dbg_fill_words(volatile uint16_t *dst, uint16_t val, int16_t count)
{
    while (count-- != 0) {
        *dst++ = val;
    }
}

/* ============================================================================
 * 3. Action-List Formatter & Doubly-Linked List Management (8DEF:0130..201F)
 * ============================================================================ */

/**
 * @brief Format a 1-line summary header for an action node (e.g. "01 RM1 004000").
 * @address 8DEF:0130 (phys 0x8E020, 2 callers)
 *
 * Sets column 3 to 'R' (Read) or 'W' (Write), column 4 to 'M' (Memory) or
 * 'I' (I/O), and column 5 to the ASCII bank character when multi-bank.
 */
void dbg_format_action_header(char *line_buf, const dbg_action_node_t *node,
                              int16_t subsys_bank_count)
{
    dbg_sprintf(line_buf,     "%2u",   g_dbg_action_idx);
    dbg_sprintf(line_buf + 7, "%04X%04X", node->addr_hi, node->addr_lo);

    if (node->is_memory == 0) {
        line_buf[4] = 'I';
    } else {
        line_buf[4] = 'M';
        if (subsys_bank_count > 1) {
            line_buf[5] = (char)dss_bank_to_char(node->bank_id);
        }
    }
    line_buf[3] = (node->is_read == 0) ? 'W' : 'R';
}

/**
 * @brief Delete the currently selected action node from the doubly-linked list.
 * @address 8DEF:1C0E (phys 0x8FAFE, 1 caller)
 */
void dbg_delete_current_action(void)
{
    dbg_action_node_t *cur = g_dbg_cur_action;
    if (!cur) {
        return;
    }

    if (cur->prev == NULL) {
        /* Deleting head node */
        g_dbg_cur_action  = cur->next;
        g_dbg_head_action = cur->next;
        if (g_dbg_cur_action != NULL) {
            g_dbg_cur_action->prev = NULL;
        }
    } else if (cur->next == NULL) {
        /* Deleting tail node */
        g_dbg_cur_action = cur->prev;
        g_dbg_cur_action->next = NULL;
    } else {
        /* Deleting middle node */
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
        g_dbg_cur_action = cur->next;
    }
}

/**
 * @brief Recall saved action list #list_index by cloning all nodes into active list.
 * @address 8DEF:201F (phys 0x8FF0F, 1 caller)
 */
void dbg_recall_saved_list(uint16_t list_index)
{
    dbg_saved_list_t *entry = g_dbg_saved_tail;
    for (uint16_t i = 1; i < list_index && entry != NULL; i++) {
        entry = entry->next;
    }
    if (entry == NULL || entry->head == NULL) {
        return;
    }

    dbg_action_node_t *src = entry->head;
    while (src != NULL) {
        dbg_action_node_t *clone =
            (dbg_action_node_t *)dbg_heap_alloc(g_dbg_pool_id, sizeof(dbg_action_node_t));
        dbg_memcpy(clone, src, sizeof(dbg_action_node_t));

        clone->prev = g_dbg_cur_action;
        clone->next = NULL;
        if (g_dbg_cur_action != NULL) {
            g_dbg_cur_action->next = clone;
        }
        g_dbg_cur_action = clone;
        g_dbg_action_count++;

        src = src->next;
    }
}
