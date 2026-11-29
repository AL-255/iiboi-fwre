/**
 * @file ibcs_ipc.c
 * @brief Executive Inter-Board Communication System (IBCS) & DMA0/DMA1 Protocol
 *
 * Reconstructed from:
 *   - CS=0xE86D (0xE86D0): IBCS RX/TX state machine, command port (0x0200/0x0202),
 *                          waveform port (0x0280), DMA0/DMA1 orchestration
 *   - CS=0xE6F0 (0xE6F00): DMA0/DMA1 ISRs & dma0_start_io_to_mem()
 *
 * Architecture:
 *   The Executive Processor (EXP, 80286) communicates with the Display
 *   Subsystem (DSY, 80186) over PCS4..PCS6 parallel DMA-driven ports:
 *     - Raw Command Port (PCS4 A1=0: 0x0200):
 *         16-word (32-byte) base packet = [tag, ext_words, 14-word sm_msg_t].
 *         If ext_words > 0 (up to 136 words = 0x88), a continuation DMA0
 *         transfer reads the remaining words into the same ibcs_slot_t.
 *         Reading 0x0200 also disables diagnostic DRAM address mux readback.
 *     - Waveform Data Buffer (U622) + Attribute Encoder (U533D/U632/U635)
 *       (PCS4 A1=1: 0x0202):
 *         DMA0 reads signed 16-bit waveform samples from 0x0202 directly into
 *         the VRS Trace Plane (0x70000 + slot*0x1000) or staging buffer
 *         (0x78A00) using D0CON = 0xAF47 or 0xEF47. Hardware transforms each
 *         16-bit word on the fly:
 *           - 0x8000 -> 0x1000 (empty/blanking sentinel)
 *           - y = (w ^ 0x8000) >> ((DSY_CTRL1 & 0x40) ? 8 : 7)
 *           - 0x7FFF (+FS) -> bit 11 (0x0800); 0x8001 (-FS) -> bit 10 (0x0400)
 *           - DSY_CTRL1[2:0] -> bits [15:13] (color), DSY_CTRL1[3] -> bit 9
 *     - Local Loopback (DSY_CTRL2 bit 4 = LOOPBACKEN(L) == 0, U623A):
 *         Routes TX writes to a 64-word local DMA loopback FIFO (D1622) that
 *         drives DRQ0/DRQ1 for self-tests without EXP involvement; runtime
 *         keeps LOOPBACKEN(L) = 1 (DSY_CTRL2 = 0x90).
 *
 *   Fast-Path Optimization:
 *     In ibcs_rx_isr() (E86D:0073), if an incoming EXP WCA command has opcode
 *     0x1F (SM_OP_YT_WFM_UPDATE) and is not locked (tag != 0xF00A),
 *     yt_wfm_update() (E43F:0000) is invoked directly from the ISR for
 *     low-latency live VRS Trace Plane updates without waking the main loop.
 */

#include "hw_regs.h"

extern void    dsy_warning(const char *mod, const uint16_t *ctx); /* E84A:007D */
extern int16_t yt_wfm_update(sm_msg_t *msg);                      /* E43F:0000 */

/* 80186 DMA0 Control Word values used by IBCS */
#define D0CON_IO_TO_MEM_INC  0xAF47  /* Dst=Mem++, Src=IO(fixed), TC, INT, Sync=Src, Word, Start */
#define D0CON_IO_TO_MEM_HOLD 0xEF47  /* Dst=Mem(fixed/alt), Src=IO(fixed), TC, INT, Word, Start */

/* IBCS State Segment 0x0065 (0x00650..0x008FF) */
static volatile uint16_t g_dma0_busy;        /* 0065:0000 */
static volatile uint16_t g_dma1_busy;        /* 0065:0002 */
static uint16_t          g_dma0_dummy_word;  /* 0065:0004 */
static uint16_t          g_dma0_last_ctrl;   /* 0065:0006 */
static ibcs_slot_t       g_rx_ring[2];       /* 0065:0008 (stride 0x0120 = 288 bytes) */
static volatile uint16_t g_rx_dma_active;    /* 0065:0248 */
static volatile uint16_t g_rx_pending_cnt;   /* 0065:024A */
static uint16_t          g_rx_slot_idx;      /* 0065:024C */
static uint16_t          g_rx_expect_hdr;    /* 0065:024C/024E */
static uint16_t          g_tx_lock_pending;  /* 0065:024E */
static uint16_t          g_locked_wfm_id;    /* 0065:0250 (0xFFFF = none) */
static uint16_t         *g_lock_reply_ptr;   /* 0065:0252 */
static uint16_t          g_wfm_desc[2];      /* 0065:0256 */
static void             *g_wfm_cb_ptr;       /* 0065:025A */
static void             *g_wfm_alt_dst;      /* 0065:025E */
static int16_t           g_wfm_mode;         /* 0065:0262 */
static uint16_t          g_tx_hdr[2];        /* 0065:0264 ([0]=dest/tag, [1]=ext_len) */
static uint16_t          g_tx_body[14];      /* 0065:0268 */

/* Hardware shadow byte for DSY_CTRL1 (0x0010) at 00AE:0000 */
static uint8_t           g_ctrl1_shadow;     /* 00AE:0000 */
static int16_t           g_wfm_discard_flag; /* 0012:0000 */

/* Forward declarations within this file */
void ibcs_send_msg(uint16_t dest_tag, void *buf, uint16_t total_words);
void ibcs_dma1_tx(void *src, uint16_t words);

/* IVT entry for INT 10 (DMA0) at 0000:0028 */
extern void isr_dma0_cmd_rx(void);           /* E6F0:001C */
extern void isr_dma0_wfm_rx(void);           /* E6F0:002F */
extern void isr_dma1_tx_done(void);          /* E6F0:00A3 */

/**
 * @brief Arm DMA0 to receive the next 16-word IBCS command header from port 0x0200
 *        (E86D:0000).
 */
void ibcs_arm_cmd_rx(void)
{
    if (g_rx_dma_active != 0 || g_rx_pending_cnt != 0) {
        return;
    }

    /* Point IVT INT 10 (0x0028) to isr_dma0_cmd_rx (E6F0:001C) */
    *(void (**)(void))0x00000028UL = isr_dma0_cmd_rx;

    g_rx_expect_hdr = 1;
    dma0_start_io_to_mem(IBCS_CMD_PORT, &g_rx_ring[g_rx_slot_idx], 16,
                         D0CON_IO_TO_MEM_INC);
}

/**
 * @brief DMA0 Command RX interrupt handler (E86D:0073, called from E6F0:001C).
 *
 * Handles two-phase IBCS packet reception:
 *   Phase 1: 16-word header+msg arrived. If ext_words > 0, immediately arms a
 *            continuation DMA0 transfer for the remaining payload words.
 *   Phase 2: Complete packet ready. Either dispatches live YT waveform updates
 *            (opcode 0x1F) inline, or signals ibcs_get_msg() in dsymain().
 */
void ibcs_rx_isr(void)
{
    ibcs_slot_t *slot = &g_rx_ring[g_rx_slot_idx];
    uint16_t tag      = slot->tag;
    uint16_t ext_len  = slot->ext_words;
    sm_msg_t *msg     = &slot->msg;

    if (g_rx_expect_hdr && ext_len != 0) {
        /* Phase 1 -> Phase 2: receive extension payload words */
        g_rx_expect_hdr = 0;
        if (ext_len > IBCS_MAX_EXT_WORDS) {
            dsy_warning("EXP ibcs error", (uint16_t *)msg);
        }
        /* NULL dst keeps current D0DST incrementing directly into slot->ext_data */
        dma0_start_io_to_mem(IBCS_CMD_PORT, (void *)0, ext_len,
                             D0CON_IO_TO_MEM_INC);
        return;
    }

    /* Packet complete */
    g_rx_dma_active = 0;

    /* Fast-path: live YT waveform update (opcode 31 / 0x1F) */
    if (msg->opcode == 0x1F && (uint8_t)msg->param0 != g_locked_wfm_id) {
        if (tag == IBCS_TAG_DSY_LOCK) {
            dsy_warning("IBCS ERROR: YT -> DSY_LOCK", (uint16_t *)msg);
        } else {
            yt_wfm_update(msg);
            return;
        }
    }

    /* Queue for main loop (dsymain -> SM_dispatch) */
    g_rx_pending_cnt++;
}

/**
 * @brief Blocking dequeue of next Screen Manager message for dsymain() (E86D:0168).
 *
 * Also sends any deferred DSY_LOCK acknowledgment reply via ibcs_send_msg()
 * before polling for the next incoming IBCS message.
 */
sm_msg_t *ibcs_get_msg(void)
{
    ibcs_slot_t *slot = &g_rx_ring[g_rx_slot_idx];
    sm_msg_t *msg = &slot->msg;

    g_locked_wfm_id = 0xFFFF;

    /* If a locked command requires a reply, swap src/dst and transmit via DMA1 */
    if (g_tx_lock_pending != 0) {
        uint16_t orig = g_lock_reply_ptr[0];
        g_lock_reply_ptr[0] = g_lock_reply_ptr[1];
        g_lock_reply_ptr[1] = orig;
        ibcs_send_msg(orig, g_lock_reply_ptr, 14);
    }

    /* Wait until ibcs_rx_isr() signals a pending message */
    while (g_rx_pending_cnt == 0) {
        disable_irq();
        if (g_rx_dma_active == 0 && g_rx_pending_cnt == 0) {
            ibcs_arm_cmd_rx();
        }
        enable_irq();
    }

    g_rx_pending_cnt--;
    return msg;
}

/**
 * @brief Start DMA0 waveform transfer from 0x0202 (U622 + Attribute Encoder)
 *        into VRS Trace Plane (E86D:03CD).
 *
 * Programs DSY_CTRL1[2:0] (port 0x0010) with the target trace color attribute
 * (encoded into Trace Plane word bits [15:13] by U533D/U632/U635 on each read
 * of IBCS_WFM_ENC_PORT 0x0202), installs isr_dma0_wfm_rx (E6F0:002F) on INT 10,
 * and starts DMA0.
 */
void ibcs_start_wfm_dma(void *dst, uint16_t *wfm_desc, void *cb, int16_t mode)
{
    uint16_t d0con;
    uint16_t count = wfm_desc[1];

    g_wfm_desc[0] = wfm_desc[0];
    g_wfm_desc[1] = count;
    g_wfm_cb_ptr  = cb;
    g_wfm_mode    = mode;

    /* Point IVT INT 10 to waveform completion ISR */
    *(void (**)(void))0x00000028UL = isr_dma0_wfm_rx;

    /* Select waveform/trace color attribute in DSY_CTRL1 bits [2:0] */
    g_ctrl1_shadow = (uint8_t)((g_ctrl1_shadow & (uint8_t)~DSY_CTRL1_ATTR_MASK) |
                               (wfm_desc[0] & DSY_CTRL1_ATTR_MASK));
    outb(DSY_CTRL1, g_ctrl1_shadow);

    if (g_wfm_discard_flag == 0) {
        if (mode < 0) {
            g_wfm_alt_dst = dst;
            dst = (void *)0x78A00000UL; /* Trace Plane DMA staging buffer */
        }
        d0con = D0CON_IO_TO_MEM_INC;
    } else {
        d0con = D0CON_IO_TO_MEM_HOLD;
        dst   = &g_dma0_dummy_word;
    }

    g_dma0_last_ctrl = d0con;
    dma0_start_io_to_mem(IBCS_WFM_ENC_PORT, dst, count, d0con);
}

/**
 * @brief Transmit a 16-word (plus optional extension) IBCS reply to Executive
 *        over DMA Channel 1 (E86D:04CD).
 */
void ibcs_send_msg(uint16_t dest_tag, void *buf, uint16_t total_words)
{
    /* Wait for any previous DMA1 transmission to complete */
    while (g_dma1_busy != 0) {
        /* spin */
    }

    memcpy_w(g_tx_body, buf, 14);

    if (g_tx_lock_pending == 0) {
        g_tx_body[0] = IBCS_TAG_NORMAL;
    } else {
        g_tx_lock_pending = 0;
        g_tx_body[0] = IBCS_TAG_DSY_LOCK;
    }

    g_tx_hdr[0] = dest_tag;
    g_tx_hdr[1] = (total_words > 14) ? (uint16_t)(total_words - 14) : 0;

    /* Kick off 16-word DMA1 transfer (header + 14-word body) to port 0x0200 */
    ibcs_dma1_tx(g_tx_hdr, 16);

    /* If message has extension payload (> 14 words), send second DMA1 burst */
    if (g_tx_hdr[1] > 0) {
        while (g_dma1_busy != 0) {
            /* spin */
        }
        ibcs_dma1_tx((uint8_t *)buf + 28, g_tx_hdr[1]);
        while (g_dma1_busy != 0) {
            /* spin */
        }
    }
}

/**
 * @brief Program 80186 DMA Channel 1 (0xFFD0..0xFFDA) for Mem -> I/O TX (E86D:058B).
 */
void ibcs_dma1_tx(void *src, uint16_t words)
{
    uint32_t phys = far_to_phys(src);

    g_dma1_busy = 1;
    outw(I186_D1SRCL, (uint16_t)(phys & 0xFFFF));
    outw(I186_D1SRCH, (uint16_t)((phys >> 16) & 0x000F));
    outw(I186_D1DSTL, IBCS_CMD_PORT);
    outw(I186_D1DSTH, 0x0000);
    outw(I186_D1TC,   words);
    outw(I186_D1CON,  0xB747); /* Src=Mem++, Dst=IO(fixed), TC, INT, Word, Start */
    outw(I186_DMA1CON, 0x0004);
}
