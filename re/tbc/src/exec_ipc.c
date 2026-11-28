/**
 * @file exec_ipc.c
 * @brief Tektronix 11801 TBC <-> Executive Processor DMA0/DMA1 IPC Subsystem
 *
 * Reconstructed from:
 *   - Upper ROM (Boot/Diag): E609:000C (0xE609C), E609:015E (0xE61EE), E609:0CA3 (0xE6D33)
 *   - Lower ROM (Operational): CB70:0007 (0xCB707), CB70:005E (0xCB75E),
 *                              CA06:000E (0xCA06E), D087:000F (0xD087F), D090:000C (0xD090C)
 *
 * Hardware Architecture:
 *   The Executive Processor (80286) communicates with the TBC (80186) through a
 *   16-bit hardware FIFO / dual-port mailbox mapped at MCS0 (0x38000) with status
 *   and strobe control at PCS0+0x10 (0x30010):
 *     - RX (Exec -> TBC): 80186 DMA Channel 0 transfers 10 words (20 bytes) per
 *       message from fixed source 0x38000 into TBC RAM (source-synchronized,
 *       interrupt on terminal count -> ISR_DMA0 at CA77:0315).
 *     - TX (TBC -> Exec): 80186 DMA Channel 1 streams message words from TBC RAM
 *       to fixed destination 0x38000/0x38002 (dest-synchronized), followed by a
 *       hardware commit sequence: wait for (PCS0[0x10] & 0x0400), write 0x000F
 *       to PCS0[0x10], and write commit word to 0x38000.
 */

#include "hw_regs.h"
#include "tbc_internal.h"

/* ============================================================================
 * Shared / Global IPC State (DS = 0x0010)
 * ============================================================================ */

/* Operational FW 80-slot RX ring buffer (DS:0xA82A, 32 bytes/slot) */
typedef struct {
    uint16_t header;                     /* Word 0: status / error flag (0 = valid) */
    uint16_t opcode;                     /* Word 1: command opcode (0x00..0x6B) */
    uint16_t payload[14];                /* Words 2..15: command parameters */
} exec_rx_msg_t;

typedef uint16_t (*exec_cmd_handler_t)(exec_rx_msg_t *msg);

extern i80186_pcb_t     *g_pcb;          /* 37F0:0000 (DS:0x0156 / 0x1B60) */
extern tbc_pcs0_regs_t  *g_pcs0;         /* 3000:0000 (DS:0x0192 / 0x1B5C) */
extern volatile uint16_t *g_exec_fifo;   /* 3800:0000 (DS:0x013E / 0x1B64) */

extern exec_rx_msg_t     g_rx_ring[EXEC_RX_RING_SLOTS]; /* DS:0xA82A */
extern volatile uint16_t g_rx_rd_idx;                   /* DS:0xA824 (0..79) */
extern volatile uint16_t g_rx_wr_idx;                   /* DS:0xA826 (0..79) */
extern volatile uint16_t g_rx_count;                    /* DS:0xA828 (0..80) */

extern volatile uint16_t g_tx_state;                    /* DS:0x00F0 (0=idle, 1/2=busy) */
extern uint16_t          g_tx_header;                   /* DS:0xA7C8 */
extern int16_t           g_tx_neg_len;                  /* DS:0xA7CA */
extern uint16_t          g_tx_buf[32];                  /* DS:0xA7CC */
extern uint8_t           g_msg_word_len[32];            /* DS:0xBC70 (-0x4390) */

extern exec_cmd_handler_t g_exec_dispatch[EXEC_IPC_NUM_OPCODES]; /* DS:0x0894 */

/* Convert 16-bit segmented far pointer to 20-bit physical address for 80186 DMA */
extern uint32_t seg_to_phys20(const void *ptr);         /* C682:0000 / EA3D:000C */
extern void     diag_mask_irq(uint16_t mask);           /* EA3D:0990 */
extern void     tx_wait_complete(void);                 /* CB70:0191 (0xCB891) */
extern void     exec_unknown_opcode(exec_rx_msg_t *msg);/* D087:0087 (0xD08F7) */

/* ============================================================================
 * Upper ROM (Boot/Diagnostics) Executive IPC — Segment E609
 * ============================================================================ */

/* Upper ROM TX/RX staging buffers (DS:0x1A90, DS:0x1AE0) */
extern uint16_t g_diag_tx_buf[40];       /* DS:0x1A90: [0]=dest, [1]=wcnt, [2]=0xBEEF, [3..]=data */
extern uint16_t g_diag_rx_buf[40];       /* DS:0x1AE0: [1]=wcnt, [2]=src_id, [3..]=payload */
extern volatile uint16_t g_diag_rx_state;/* DS:0x1B30 (0=armed, 2=received) */
extern uint16_t g_diag_peer_id;          /* DS:0x1B32 */
extern volatile uint16_t g_diag_msg_flag;/* DS:0x0020 (set by DMA0 ISR when message arrives) */

/**
 * @brief Send a framed message to the Executive Processor (Upper ROM: E609:000C / 0xE609C)
 *
 * Frame layout in g_diag_tx_buf (DS:0x1A90):
 *   word[0] = g_diag_peer_id (Executive mailbox/sequence ID)
 *   word[1] = (byte_len / 2) + 1 (payload word count + 1)
 *   word[2] = 0xBEEF (sync magic)
 *   word[3..] = payload words
 */
void diag_exec_send(const uint16_t *payload, uint16_t byte_len)
{
    uint16_t saved_imask = g_pcb->imask & 0x0040U;
    uint16_t words = byte_len / 2;

    /* Mask DMA/Exec interrupt while setting up DMA1 */
    diag_mask_irq(0x0040U);

    /* Wait for any previous DMA1 transfer to finish */
    while (g_pcb->d1tc != 0) {
    }

    g_diag_tx_buf[0] = g_diag_peer_id;
    g_diag_tx_buf[1] = words + 1;
    g_diag_tx_buf[2] = EXEC_IPC_SYNC_MAGIC; /* 0xBEEF */

    for (uint16_t i = 0; i < words; i++) {
        g_diag_tx_buf[3 + i] = payload[i];
    }

    /* Program 80186 DMA Channel 1: g_diag_tx_buf[1..] -> 0x38000 */
    uint32_t src_phys = seg_to_phys20(&g_diag_tx_buf[1]);
    uint32_t dst_phys = seg_to_phys20((const void *)g_exec_fifo);
    g_pcb->d1srcl = (uint16_t)(src_phys & 0xFFFFU);
    g_pcb->d1srch = (uint16_t)(src_phys >> 16);
    g_pcb->d1dstl = (uint16_t)(dst_phys & 0xFFFFU);
    g_pcb->d1dsth = (uint16_t)(dst_phys >> 16);
    g_pcb->d1tc   = words + 2;
    g_pcb->d1con  = DMA_CON_EXEC_TX_DIAG; /* 0xB687 */

    /* Kick off transfer by writing header word[0] directly to Executive FIFO */
    *g_exec_fifo = g_diag_tx_buf[0];

    /* Poll until DMA1 completes and Executive FIFO signals TX ready (bit 10) */
    while (g_pcb->d1tc != 0) {
    }
    while ((g_pcs0->exec_ctrl_sts & EXEC_CTRL_TX_READY) == 0) {
    }

    /* Commit end-of-message strobe to Executive interface */
    g_pcs0->exec_ctrl_sts = EXEC_CTRL_CMD_TX_COMMIT; /* 0x000F */
    *g_exec_fifo = 0x0000U;

    /* Restore prior IMASK bit 6 */
    g_pcb->imask = (g_pcb->imask & 0xFFBFU) | saved_imask;
}

/**
 * @brief Receive a message from the Executive Processor (Upper ROM: E609:015E / 0xE61EE)
 *
 * Waits until DMA0 ISR sets g_diag_rx_state == 2, copies payload words out of
 * g_diag_rx_buf[3..], clears g_diag_msg_flag, and re-arms DMA Channel 0 for the
 * next 10-word incoming frame.
 */
void diag_exec_recv(uint16_t *dst_buf, uint16_t max_bytes)
{
    while (g_diag_rx_state != 2) {
    }

    g_diag_peer_id = g_diag_rx_buf[2];
    uint16_t words = g_diag_rx_buf[1] + 8;
    if (max_bytes / 2 < words) {
        words = max_bytes / 2;
    }

    for (uint16_t i = 0; i < words; i++) {
        dst_buf[i] = g_diag_rx_buf[3 + i];
    }

    g_diag_msg_flag = 0;
    g_diag_rx_state = 0;

    /* Re-arm DMA0: 0x38000 -> g_diag_rx_buf (10 words, 0xBF67) */
    uint32_t src_phys = seg_to_phys20((const void *)g_exec_fifo);
    uint32_t dst_phys = seg_to_phys20(g_diag_rx_buf);
    g_pcb->d0srcl = (uint16_t)(src_phys & 0xFFFFU);
    g_pcb->d0srch = (uint16_t)(src_phys >> 16);
    g_pcb->d0dstl = (uint16_t)(dst_phys & 0xFFFFU);
    g_pcb->d0dsth = (uint16_t)(dst_phys >> 16);
    g_pcb->d0tc   = EXEC_RX_DMA_WORDS;
    g_pcb->d0con  = DMA_CON_EXEC_RX_DIAG; /* 0xBF67 */
}

/* ============================================================================
 * Lower ROM (Operational Firmware) Executive IPC — Segments CB70 / D087 / CA06
 * ============================================================================ */

/**
 * @brief Arm DMA Channel 0 to receive next 10-word message into 80-slot RX ring
 *        (Operational FW: CB70:0007 / 0xCB707)
 */
void exec_ipc_arm_rx_dma(void)
{
    uint32_t dst_phys = seg_to_phys20(&g_rx_ring[g_rx_wr_idx]);

    g_pcb->d0tc   = EXEC_RX_DMA_WORDS;  /* 10 words */
    g_pcb->d0srcl = 0x8000U;            /* Physical 0x38000 (MCS0 Executive FIFO) */
    g_pcb->d0srch = 0x0003U;
    g_pcb->d0dstl = (uint16_t)(dst_phys & 0xFFFFU);
    g_pcb->d0dsth = (uint16_t)(dst_phys >> 16);
    g_pcb->d0con  = DMA_CON_EXEC_RX_OPER; /* 0xB747 */

    g_rx_wr_idx++;
    if (g_rx_wr_idx == EXEC_RX_RING_SLOTS) {
        g_rx_wr_idx = 0;
    }
}

/**
 * @brief Transmit a typed message to the Executive Processor via DMA1
 *        (Operational FW: CB70:005E / 0xCB75E)
 *
 * Message word length is looked up in g_msg_word_len[msg[0]] (initialized in
 * C5C1:00BC: e.g., type 1=7w, type 2=7w, type 3=5w, type 4..6=2w, type 7=3w,
 * type 8=10w, type 9=35w, type 10=2w, type 11=13w).
 * Completion is finalized asynchronously in ISR_DMA1 (CA77:02A4).
 */
void exec_ipc_send_msg(uint16_t dest_hdr, const uint16_t *msg)
{
    if (dest_hdr == 0) {
        return;
    }

    tx_wait_complete();
    g_tx_state  = 2;
    g_tx_header = dest_hdr;

    uint8_t word_len = g_msg_word_len[msg[0]];
    g_tx_neg_len = -(int16_t)word_len;

    /* Copy message payload into DMA1 TX buffer (DS:0xA7CC) */
    for (uint8_t i = 0; i < word_len; i++) {
        g_tx_buf[i] = msg[i];
    }

    /* Wait until Executive TX FIFO is ready (bit 10) */
    while ((g_pcs0->exec_ctrl_sts & EXEC_CTRL_TX_READY) == 0) {
    }

    /* Program DMA1: DS:0xA7CA.. -> 0x38002 (word_len + 1 words) */
    uint32_t src_phys = seg_to_phys20(&g_tx_neg_len);
    g_pcb->d1tc   = (uint16_t)word_len + 1;
    g_pcb->d1srcl = (uint16_t)(src_phys & 0xFFFFU);
    g_pcb->d1srch = (uint16_t)(src_phys >> 16);
    g_pcb->d1dstl = 0x8002U;            /* Physical 0x38002 */
    g_pcb->d1dsth = 0x0003U;

    g_pcs0->exec_ctrl_sts = EXEC_CTRL_CMD_TX_START; /* 0x000E */
    g_pcb->d1con  = DMA_CON_EXEC_TX_OPER;           /* 0xB787 (INT enabled) */

    /* Write destination header word to 0x38000 to trigger DMA1 burst */
    *g_exec_fifo = g_tx_header;
}

/**
 * @brief Pop and dispatch one Executive IPC command from the 80-slot RX ring
 *        (Operational FW: D087:000F / 0xD087F)
 *
 * @return Bitmask of state-change flags returned by the command handler
 *         (bit 1 = full reconfig, bit 2 = trigger/delay update, bit 3 = no-flush)
 */
uint16_t exec_ipc_dispatch_one(void)
{
    exec_rx_msg_t *slot = &g_rx_ring[g_rx_rd_idx];
    uint16_t opcode = slot->opcode;
    uint16_t flags  = 0;

    if (opcode < EXEC_IPC_NUM_OPCODES) {
        flags = g_exec_dispatch[opcode](slot);
    } else {
        exec_unknown_opcode(slot);
    }

    g_rx_rd_idx++;
    if (g_rx_rd_idx == EXEC_RX_RING_SLOTS) {
        g_rx_rd_idx = 0;
    }

    /* If ring had been full (80 -> 79), re-arm DMA0 now that a slot is free */
    g_rx_count--;
    if (g_rx_count == EXEC_RX_RING_SLOTS - 1) {
        exec_ipc_arm_rx_dma();
    }

    return flags;
}

/* ============================================================================
 * COMPLETE DECOMPILED MODULE FUNCTIONS (Ghidra 11.4.2 + 80186 Real-Mode)
 * ============================================================================ */

/** @brief tbc_exec_ipc_arm_rx_dma @ c000:b707 (phys 0xCB707, 0xCB707..0xCB75D, 87 B) */
void tbc_exec_ipc_arm_rx_dma(void)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar4 = 0;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uVar4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x17e) + 8) = 10;
  puVar1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x17e);
  *puVar1 = 0x8000;
  ((uint16_t *)(uintptr_t)(puVar1))[1] = 3;
  uVar4 = tbc_call((const void *)tbc_fn_c6820, *(int *)(uintptr_t)(0xa826) * 0x20 + -0x57d6,unaff_DS);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x17e) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x17e);
  *(uint16_t *)(uintptr_t)(iVar2 + 4) = (int)(uintptr_t)uVar4;
  *(uint16_t *)(uintptr_t)(iVar2 + 6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x17e) + 10) = 0xb747;
  *(int *)(uintptr_t)(0xa826) = *(int *)(uintptr_t)(0xa826) + 1;
  if (*(int *)(uintptr_t)(0xa826) == 0x50) {
    *(uint16_t *)(uintptr_t)(0xa826) = 0;
  }
  return;
}

/** @brief tbc_exec_ipc_send_msg @ c000:b75e (phys 0xCB75E, 0xCB75E..0xCB82C, 207 B) */
void tbc_exec_ipc_send_msg(int param_1,int *param_2)
{
    uint8_t bVar1 = 0;
    uint16_t * puVar2 = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_DS = 0;
    (void)param_1;
    (void)param_2;
    (void)bVar1;
    (void)puVar2;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_DS;
  if (param_1 != 0) {
    tbc_call((const void *)tbc_fn_cb891);
    *(uint16_t *)(uintptr_t)(0xf0) = 2;
    *(int *)(uintptr_t)(0xa7c8) = param_1;
    bVar1 = *(uint8_t *)(uintptr_t)(*param_2 + -0x4390);
    *(int *)(uintptr_t)(0xa7ca) = -(uint16_t)(uintptr_t)bVar1;
    tbc_call((const void *)tbc_fn_c68a3, 0xa7cc,unaff_DS);
    if ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x400) == 0) {
      tbc_call((const void *)tbc_oper_debug_trap_handler, 0xc688);
      do {
      } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) & 0x400) == 0);
    }
    *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 8) = bVar1 + 1;
    puVar2 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x182);
    uVar4 = *(uint16_t *)(uintptr_t)(0xa7c6);
    *puVar2 = *(uint16_t *)(uintptr_t)(0xa7c4);
    ((uint16_t *)(uintptr_t)(puVar2))[1] = uVar4;
    uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x182) >> 0x10);
    iVar3 = (int)*(uint32_t *)(uintptr_t)(0x182);
    *(uint16_t *)(uintptr_t)(iVar3 + 4) = 0x8002;
    *(uint16_t *)(uintptr_t)(iVar3 + 6) = 3;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) = 0xe;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 10) = 0xb787;
    *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13e) = *(uint16_t *)(uintptr_t)(0xa7c8);
  }
  return;
}

/** @brief tbc_fn_cb82d @ c000:b82d (phys 0xCB82D, 0xCB82D..0xCB890, 100 B) */
void tbc_fn_cb82d(void)
{
    uint16_t * puVar1 = 0;
    int iVar2 = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar4 = 0;
    (void)puVar1;
    (void)iVar2;
    (void)uVar3;
    (void)unaff_DS;
    (void)uVar4;
  tbc_call((const void *)tbc_fn_cb891);
  *(uint16_t *)(uintptr_t)(0xf0) = 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 8) = 5;
  uVar4 = tbc_call((const void *)tbc_fn_c6820, 0xa812,unaff_DS);
  puVar1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x182);
  *puVar1 = (int)(uintptr_t)uVar4;
  ((uint16_t *)(uintptr_t)(puVar1))[1] = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar4 >> 0x10);
  uVar3 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x182) >> 0x10);
  iVar2 = (int)*(uint32_t *)(uintptr_t)(0x182);
  *(uint16_t *)(uintptr_t)(iVar2 + 4) = 0x8000;
  *(uint16_t *)(uintptr_t)(iVar2 + 6) = 3;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x192) + 0x10) = 0xe;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x182) + 10) = 0xb787;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x13e) = *(uint16_t *)(uintptr_t)(0xa812);
  do {
  } while (*(int *)(uintptr_t)(0xf0) != 0);
  return;
}

/** @brief tbc_fn_cb891 @ c000:b891 (phys 0xCB891, 0xCB891..0xCB8B0, 32 B) */
void tbc_fn_cb891(void)
{
    int iVar1 = 0;
    uint16_t unaff_DS = 0;
    (void)iVar1;
    (void)unaff_DS;
  iVar1 = tbc_call((const void *)tbc_FUN_c000_193d, 1);
  if (iVar1 == 0x100) {
    do {
    } while (*(int *)(uintptr_t)(0xf0) != 0);
    tbc_call((const void *)tbc_FUN_c000_193d, 1);
  }
  return;
}

/** @brief tbc_fn_cb8b1 @ c000:b8b1 (phys 0xCB8B1, 0xCB8B1..0xCB8BD, 13 B) */
void tbc_fn_cb8b1(void)
{
  tbc_call((const void *)tbc_FUN_c000_18c3, 1);
  return;
}

/** @brief tbc_exec_ipc_dispatch_one @ d000:087f (phys 0xD087F, 0xD087F..0xD08F6, 120 B) */
uint16_t tbc_exec_ipc_dispatch_one(void)
{
    uint16_t * puVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SI = 0;
    int iVar3 = 0;
    uint16_t unaff_CS = 0;
    uint16_t unaff_DS = 0;
    (void)puVar1;
    (void)uVar2;
    (void)unaff_SI;
    (void)iVar3;
    (void)unaff_CS;
    (void)unaff_DS;
  iVar3 = *(int *)(uintptr_t)(0xa824) * 0x20;
  uVar2 = *(uint16_t *)(uintptr_t)(iVar3 + -0x57d2);
  if (*(int *)(uintptr_t)(iVar3 + -0x57d4) != 0) {
    unaff_CS = 0xca77;
    tbc_call((const void *)tbc_oper_debug_trap_handler);
  }
  if (uVar2 < 0x6c) {
    puVar1 = (uint16_t *)(uintptr_t)(uVar2 * 4 + 0x894);
    unaff_SI = (*(tbc_fn_t *)(uintptr_t)*puVar1)(unaff_CS,iVar3 + -0x57d2,unaff_DS);
  }
  else {
    tbc_call((const void *)tbc_fn_d08f7, iVar3 + -0x57d2,unaff_DS);
  }
  *(int *)(uintptr_t)(0xa824) = *(int *)(uintptr_t)(0xa824) + 1;
  if (*(int *)(uintptr_t)(0xa824) == 0x50) {
    *(uint16_t *)(uintptr_t)(0xa824) = 0;
  }
  *(int *)(uintptr_t)(0xa828) = *(int *)(uintptr_t)(0xa828) + -1;
  if (*(int *)(uintptr_t)(0xa828) == 0x4f) {
    tbc_call((const void *)tbc_exec_ipc_arm_rx_dma);
  }
  return unaff_SI;
}

/** @brief tbc_fn_d08f7 @ d000:08f7 (phys 0xD08F7, 0xD08F7..0xD090B, 21 B) */
void tbc_fn_d08f7(void)
{
  tbc_call((const void *)tbc_oper_debug_trap_handler);
  return;
}

/** @brief tbc_exec_ipc_init_table @ d000:090c (phys 0xD090C, 0xD090C..0xD0E5B, 1360 B) */
void tbc_exec_ipc_init_table(void)
{
    uint32_t uVar1 = 0;
    int iVar2 = 0;
    uint16_t unaff_CS = 0;
    uint16_t uVar3 = 0;
    uint16_t unaff_DS = 0;
    (void)uVar1;
    (void)iVar2;
    (void)unaff_CS;
    (void)uVar3;
    (void)unaff_DS;
  for (iVar2 = 0; iVar2 < 0x6c; iVar2 = iVar2 + 1) {
    *(uint16_t *)(uintptr_t)(iVar2 * 4 + 0x894) = 0x87;
    *(uint16_t *)(uintptr_t)(iVar2 * 4 + 0x896) = 0xd087;
  }
  *(uint16_t *)(uintptr_t)(0x898) = 0xb;
  *(uint16_t *)(uintptr_t)(0x89a) = 0xcd5a;
  *(uint16_t *)(uintptr_t)(0x89c) = 0xde;
  *(uint16_t *)(uintptr_t)(0x89e) = 0xcd5a;
  *(uint16_t *)(uintptr_t)(0x8a0) = 0x13f;
  *(uint16_t *)(uintptr_t)(0x8a2) = 0xcd5a;
  *(uint16_t *)(uintptr_t)(0x8a4) = 0x7a;
  *(uint16_t *)(uintptr_t)(0x8a6) = 0xcd5a;
  *(uint16_t *)(uintptr_t)(0x8a8) = 0x196;
  *(uint16_t *)(uintptr_t)(0x8aa) = 0xcd5a;
  *(uint16_t *)(uintptr_t)(0x8ac) = 3;
  *(uint16_t *)(uintptr_t)(0x8ae) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8b0) = 0x33;
  *(uint16_t *)(uintptr_t)(0x8b2) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8b4) = 0xd;
  *(uint16_t *)(uintptr_t)(0x8b6) = 0xce59;
  *(uint16_t *)(uintptr_t)(0x8b8) = 0x61;
  *(uint16_t *)(uintptr_t)(0x8ba) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0xa3c) = 0xb4;
  *(uint16_t *)(uintptr_t)(0xa3e) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8bc) = 0x108;
  *(uint16_t *)(uintptr_t)(0x8be) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8c0) = 400;
  *(uint16_t *)(uintptr_t)(0x8c2) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8c4) = 0x2a0;
  *(uint16_t *)(uintptr_t)(0x8c6) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8c8) = 0x218;
  *(uint16_t *)(uintptr_t)(0x8ca) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8cc) = 0x357;
  *(uint16_t *)(uintptr_t)(0x8ce) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8d0) = 0x3b6;
  *(uint16_t *)(uintptr_t)(0x8d2) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8d4) = 0x4b1;
  *(uint16_t *)(uintptr_t)(0x8d6) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8d8) = 0x520;
  *(uint16_t *)(uintptr_t)(0x8da) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8dc) = 0x5a8;
  *(uint16_t *)(uintptr_t)(0x8de) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8e0) = 0x5f9;
  *(uint16_t *)(uintptr_t)(0x8e2) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8e4) = 0x61a;
  *(uint16_t *)(uintptr_t)(0x8e6) = 0xcdf4;
  *(uint16_t *)(uintptr_t)(0x8e8) = 0x31;
  *(uint16_t *)(uintptr_t)(0x8ea) = 0xccc0;
  *(uint16_t *)(uintptr_t)(0x8ec) = 0x7f;
  *(uint16_t *)(uintptr_t)(0x8ee) = 0xccc0;
  *(uint16_t *)(uintptr_t)(0x8f0) = 0xd;
  *(uint16_t *)(uintptr_t)(0x8f2) = 0xd0e5;
  *(uint16_t *)(uintptr_t)(0x8f4) = 0x9b;
  *(uint16_t *)(uintptr_t)(0x8f6) = 0xd0e5;
  *(uint16_t *)(uintptr_t)(0x8f8) = 0xfd;
  *(uint16_t *)(uintptr_t)(0x8fa) = 0xd0e5;
  *(uint16_t *)(uintptr_t)(0x8fc) = 0x146;
  *(uint16_t *)(uintptr_t)(0x8fe) = 0xd0e5;
  *(uint16_t *)(uintptr_t)(0x900) = 0x9f;
  *(uint16_t *)(uintptr_t)(0x902) = 0xce59;
  *(uint16_t *)(uintptr_t)(0x904) = 5;
  *(uint16_t *)(uintptr_t)(0x906) = 0xce82;
  *(uint16_t *)(uintptr_t)(0x908) = 0x1a4;
  *(uint16_t *)(uintptr_t)(0x90a) = 0xccc0;
  *(uint16_t *)(uintptr_t)(0x90c) = 0xd;
  *(uint16_t *)(uintptr_t)(0x90e) = 0xccc0;
  *(uint16_t *)(uintptr_t)(0x910) = 0x38e;
  *(uint16_t *)(uintptr_t)(0x912) = 0xccc0;
  *(uint16_t *)(uintptr_t)(0x914) = 0x3a9;
  *(uint16_t *)(uintptr_t)(0x916) = 0xccc0;
  *(uint16_t *)(uintptr_t)(0x918) = 1;
  *(uint16_t *)(uintptr_t)(0x91a) = 0xd363;
  *(uint16_t *)(uintptr_t)(0x91c) = 0x183;
  *(uint16_t *)(uintptr_t)(0x91e) = 0xc2a0;
  *(uint16_t *)(uintptr_t)(0x920) = 3;
  *(uint16_t *)(uintptr_t)(0x922) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x924) = 1;
  *(uint16_t *)(uintptr_t)(0x926) = 0xcee1;
  *(uint16_t *)(uintptr_t)(0x928) = 0x60;
  *(uint16_t *)(uintptr_t)(0x92a) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x92c) = 0x933;
  *(uint16_t *)(uintptr_t)(0x92e) = 0xcee1;
  *(uint16_t *)(uintptr_t)(0x930) = 0x9a;
  *(uint16_t *)(uintptr_t)(0x932) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x934) = 0xb0;
  *(uint16_t *)(uintptr_t)(0x936) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x938) = 0x7d;
  *(uint16_t *)(uintptr_t)(0x93a) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x93c) = 0x2cd;
  *(uint16_t *)(uintptr_t)(0x93e) = 0xcee1;
  *(uint16_t *)(uintptr_t)(0x940) = 1;
  *(uint16_t *)(uintptr_t)(0x942) = 0xd059;
  *(uint16_t *)(uintptr_t)(0x944) = 0x28a;
  *(uint16_t *)(uintptr_t)(0x946) = 0xd059;
  *(uint16_t *)(uintptr_t)(0x948) = 700;
  *(uint16_t *)(uintptr_t)(0x94a) = 0xd059;
  *(uint16_t *)(uintptr_t)(0x94c) = 0x111;
  *(uint16_t *)(uintptr_t)(0x94e) = 0xd059;
  *(uint16_t *)(uintptr_t)(0x950) = 0xb;
  *(uint16_t *)(uintptr_t)(0x952) = 0xd10f;
  *(uint16_t *)(uintptr_t)(0x954) = 7;
  *(uint16_t *)(uintptr_t)(0x956) = 0xd19f;
  *(uint16_t *)(uintptr_t)(0x958) = 0x1b;
  *(uint16_t *)(uintptr_t)(0x95a) = 0xd10d;
  *(uint16_t *)(uintptr_t)(0x95c) = 0xb;
  *(uint16_t *)(uintptr_t)(0x95e) = 0xd10d;
  *(uint16_t *)(uintptr_t)(0x960) = 0xc6;
  *(uint16_t *)(uintptr_t)(0x962) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x964) = 0xf4;
  *(uint16_t *)(uintptr_t)(0x966) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x968) = 0x122;
  *(uint16_t *)(uintptr_t)(0x96a) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x96c) = 0x152;
  *(uint16_t *)(uintptr_t)(0x96e) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x970) = 0x182;
  *(uint16_t *)(uintptr_t)(0x972) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x974) = 0x1b2;
  *(uint16_t *)(uintptr_t)(0x976) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x978) = 0x1e2;
  *(uint16_t *)(uintptr_t)(0x97a) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x97c) = 0x212;
  *(uint16_t *)(uintptr_t)(0x97e) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x980) = 0x23e;
  *(uint16_t *)(uintptr_t)(0x982) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x984) = 0x298;
  *(uint16_t *)(uintptr_t)(0x986) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x988) = 0xbf8;
  *(uint16_t *)(uintptr_t)(0x98a) = 0xcee1;
  *(uint16_t *)(uintptr_t)(0x98c) = 0x2d6;
  *(uint16_t *)(uintptr_t)(0x98e) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x990) = 0x2f1;
  *(uint16_t *)(uintptr_t)(0x992) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x994) = 0x2b9;
  *(uint16_t *)(uintptr_t)(0x996) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x998) = 0xf;
  *(uint16_t *)(uintptr_t)(0x99a) = 0xcd77;
  *(uint16_t *)(uintptr_t)(0x99c) = 0x2a;
  *(uint16_t *)(uintptr_t)(0x99e) = 0xcd77;
  *(uint16_t *)(uintptr_t)(0x9a0) = 0x26a;
  *(uint16_t *)(uintptr_t)(0x9a2) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0xa40) = 0x20;
  *(uint16_t *)(uintptr_t)(0xa42) = 0xceaa;
  *(uint16_t *)(uintptr_t)(0x9a4) = 5;
  *(uint16_t *)(uintptr_t)(0x9a6) = 0xccfc;
  *(uint16_t *)(uintptr_t)(0x9a8) = 0x28;
  *(uint16_t *)(uintptr_t)(0x9aa) = 0xccfc;
  *(uint16_t *)(uintptr_t)(0x9ac) = 0x102;
  *(uint16_t *)(uintptr_t)(0x9ae) = 0xce82;
  *(uint16_t *)(uintptr_t)(0x9b0) = 0x156;
  *(uint16_t *)(uintptr_t)(0x9b2) = 0xce82;
  *(uint16_t *)(uintptr_t)(0x9b4) = 0x9c;
  *(uint16_t *)(uintptr_t)(0x9b6) = 0xce82;
  *(uint16_t *)(uintptr_t)(0x9b8) = 0xb;
  *(uint16_t *)(uintptr_t)(0x9ba) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9bc) = 0x339;
  *(uint16_t *)(uintptr_t)(0x9be) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9c0) = 0x34f;
  *(uint16_t *)(uintptr_t)(0x9c2) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9c4) = 0x365;
  *(uint16_t *)(uintptr_t)(0x9c6) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9c8) = 0x3c9;
  *(uint16_t *)(uintptr_t)(0x9ca) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9cc) = 0x2b9;
  *(uint16_t *)(uintptr_t)(0x9ce) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9d0) = 0x491;
  *(uint16_t *)(uintptr_t)(0x9d2) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9d4) = 0x551;
  *(uint16_t *)(uintptr_t)(0x9d6) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9d8) = 0x4dd;
  *(uint16_t *)(uintptr_t)(0x9da) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9dc) = 0x42d;
  *(uint16_t *)(uintptr_t)(0x9de) = 0xcd00;
  *(uint16_t *)(uintptr_t)(0x9e0) = 0x61;
  *(uint16_t *)(uintptr_t)(0x9e2) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0x9e4) = 0x84;
  *(uint16_t *)(uintptr_t)(0x9e6) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0x9e8) = 0xd;
  *(uint16_t *)(uintptr_t)(0x9ea) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0x9ec) = 0xae;
  *(uint16_t *)(uintptr_t)(0x9ee) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0x9f0) = 0xcc;
  *(uint16_t *)(uintptr_t)(0x9f2) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0x9f4) = 0xf;
  *(uint16_t *)(uintptr_t)(0x9f6) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0x9f8) = 0xea;
  *(uint16_t *)(uintptr_t)(0x9fa) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0x9fc) = 0xfb;
  *(uint16_t *)(uintptr_t)(0x9fe) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0xa00) = 0x10b;
  *(uint16_t *)(uintptr_t)(0xa02) = 0xd0fc;
  *(uint16_t *)(uintptr_t)(0xa04) = 0x12c9;
  *(uint16_t *)(uintptr_t)(0xa06) = 0xcee1;
  *(uint16_t *)(uintptr_t)(0xa08) = 0x12da;
  *(uint16_t *)(uintptr_t)(0xa0a) = 0xcee1;
  *(uint16_t *)(uintptr_t)(0xa0c) = 0x24;
  *(uint16_t *)(uintptr_t)(0xa0e) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa10) = 0x56;
  *(uint16_t *)(uintptr_t)(0xa12) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa14) = 0xb0;
  *(uint16_t *)(uintptr_t)(0xa16) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa18) = 0x1fe;
  *(uint16_t *)(uintptr_t)(0xa1a) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa1c) = 0x108;
  *(uint16_t *)(uintptr_t)(0xa1e) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa20) = 0x130;
  *(uint16_t *)(uintptr_t)(0xa22) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa24) = 0x177;
  *(uint16_t *)(uintptr_t)(0xa26) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa28) = 0x235;
  *(uint16_t *)(uintptr_t)(0xa2a) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa2c) = 0x2a4;
  *(uint16_t *)(uintptr_t)(0xa2e) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa30) = 0x4b2;
  *(uint16_t *)(uintptr_t)(0xa32) = 0xcd94;
  *(uint16_t *)(uintptr_t)(0xa34) = 0x4a5;
  *(uint16_t *)(uintptr_t)(0xa36) = 0xd19f;
  *(uint16_t *)(uintptr_t)(0xa38) = 0x4fa;
  *(uint16_t *)(uintptr_t)(0xa3a) = 0xcd94;
  for (iVar2 = 1; iVar2 < 0x6c; iVar2 = iVar2 + 1) {
    uVar1 = *(uint32_t *)(uintptr_t)(iVar2 * 4 + 0x894);
    uVar3 = unaff_CS;
    if (((int)(uintptr_t)uVar1 == 0x87) && ((int)(uintptr_t)((uint32_t)(uintptr_t)uVar1 >> 0x10) == -0x2f79)) {
      uVar3 = 0xca77;
      tbc_call((const void *)tbc_oper_debug_trap_handler, unaff_CS);
    }
    unaff_CS = uVar3;
  }
  return;
}

/** @brief tbc_diag_exec_send @ e000:609c (phys 0xE609C, 0xE609C..0xE60F9, 94 B) */
void tbc_diag_exec_send(uint16_t *param_1,uint16_t param_2)
{
    uint16_t uVar1 = 0;
    uint32_t uVar2 = 0;
    uint16_t * puVar3 = 0;
    uint16_t * puVar4 = 0;
    int iVar5 = 0;
    uint16_t uVar6 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar7 = 0;
    uint16_t * puStack_10 = 0;
    uint16_t uStack_a = 0;
    uint16_t * _puStack_10 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)uVar2;
    (void)puVar3;
    (void)puVar4;
    (void)iVar5;
    (void)uVar6;
    (void)unaff_DS;
    (void)uVar7;
    (void)puStack_10;
    (void)uStack_a;
    (void)_puStack_10;
  uVar1 = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28);
  tbc_call((const void *)tbc_fn_ead60, 0x40);
  do {
  } while (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 0);
  *(uint16_t *)(uintptr_t)(0x1a90) = *(uint16_t *)(uintptr_t)(0x1b32);
  *(uint16_t *)(uintptr_t)(0x1a94) = 0xbeef;
  _puStack_10 = (uint16_t *)CONCAT22(unaff_DS,(uint16_t *)(uintptr_t)(0x1a96));
  for (uStack_a = 0; puVar4 = _puStack_10, puVar3 = param_1, uStack_a < param_2 / 2;
      uStack_a = uStack_a + 1) {
    uVar2 = (uint32_t)(uintptr_t)_puStack_10 >> 0x10;
    _puStack_10 = (uint16_t *)CONCAT22((int)(uintptr_t)uVar2,puStack_10 + 1);
    param_1 = (uint16_t *)CONCAT22(TBC_HI16(param_1),(uint16_t *)(uintptr_t)(param_1) + 1);
    *puVar4 = *puVar3;
  }
  *(int *)(uintptr_t)(0x1a92) = param_2 / 2 + 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xe;
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
  uVar7 = tbc_call((const void *)tbc_fn_ea3dc, 0x1a92,unaff_DS);
  uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar5 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar5 + 0xd0) = (int)(uintptr_t)uVar7;
  *(uint16_t *)(uintptr_t)(iVar5 + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
  uVar7 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64) + 2,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar6 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar5 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar5 + 0xd4) = (int)(uintptr_t)uVar7;
  *(uint16_t *)(uintptr_t)(iVar5 + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar7 >> 0x10);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = param_2 / 2 + 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xb687;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = *(uint16_t *)(uintptr_t)(0x1a90);
  do {
  } while (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 0);
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xf;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) & 0xffbf | uVar1 & 0x40;
  return;
}

/** @brief tbc_fn_e60fa @ de06:809a (phys 0xE60FA, 0xE60FA..0xE61ED, 244 B) */
void tbc_fn_e60fa(void)
{
    uint16_t * puVar1 = 0;
    uint16_t * puVar2 = 0;
    int unaff_BP = 0;
    int iVar3 = 0;
    uint16_t uVar4 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar5 = 0;
    (void)puVar1;
    (void)puVar2;
    (void)unaff_BP;
    (void)iVar3;
    (void)uVar4;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar5;
  while (*(int *)(uintptr_t)(unaff_BP + -8) = *(int *)(uintptr_t)(unaff_BP + -8) + 1,
        *(uint16_t *)(uintptr_t)(unaff_BP + -8) < *(uint16_t *)(uintptr_t)(unaff_BP + 10) / 2) {
    puVar1 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + -0xe);
    *(int *)(uintptr_t)(unaff_BP + -0xe) = *(int *)(uintptr_t)(unaff_BP + -0xe) + 2;
    puVar2 = (uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(unaff_BP + 6);
    *(int *)(uintptr_t)(unaff_BP + 6) = *(int *)(uintptr_t)(unaff_BP + 6) + 2;
    *puVar1 = *puVar2;
  }
  *(int *)(uintptr_t)(0x1a92) = *(uint16_t *)(uintptr_t)(unaff_BP + 10) / 2 + 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xe;
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
  *(uint16_t *)(uintptr_t)(unaff_BP + -8) = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e);
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, 0x1a92,unaff_DS);
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd0) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  uVar5 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64) + 2,(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar4 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar3 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd4) = (int)(uintptr_t)uVar5;
  *(uint16_t *)(uintptr_t)(iVar3 + 0xd6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar5 >> 0x10);
  *(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = *(uint16_t *)(uintptr_t)(unaff_BP + 10) / 2 + 2;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 0xb687;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = *(uint16_t *)(uintptr_t)(0x1a90);
  do {
  } while (*(int *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) != 0);
  do {
  } while ((*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) & 0x400) == 0);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0xf;
  *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b64) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) =
       *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x28) & 0xffbf | *(uint16_t *)(uintptr_t)(unaff_BP + -10);
  return;
}

/** @brief tbc_diag_exec_recv @ e000:61ee (phys 0xE61EE, 0xE61EE..0xE62AF, 194 B) */
void tbc_diag_exec_recv(uint16_t *param_1,uint16_t param_2)
{
    uint32_t uVar1 = 0;
    uint16_t * puVar2 = 0;
    uint16_t * puVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar6 = 0;
    uint16_t * puStack_10 = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    uint16_t * _puStack_10 = 0;
    (void)param_1;
    (void)param_2;
    (void)uVar1;
    (void)puVar2;
    (void)puVar3;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_DS;
    (void)uVar6;
    (void)puStack_10;
    (void)uStack_c;
    (void)uStack_a;
    (void)_puStack_10;
  do {
  } while (*(int *)(uintptr_t)(0x1b30) != 2);
  *(uint16_t *)(uintptr_t)(0x1b32) = *(uint16_t *)(uintptr_t)(0x1ae4);
  uStack_c = *(int *)(uintptr_t)(0x1ae2) + 8;
  if (param_2 / 2 < uStack_c) {
    uStack_c = param_2 / 2;
  }
  _puStack_10 = (uint16_t *)CONCAT22(unaff_DS,(uint16_t *)(uintptr_t)(0x1ae6));
  for (uStack_a = 0; puVar3 = _puStack_10, puVar2 = param_1, uStack_a < uStack_c;
      uStack_a = uStack_a + 1) {
    param_1 = (uint16_t *)CONCAT22(TBC_HI16(param_1),(uint16_t *)(uintptr_t)(param_1) + 1);
    uVar1 = (uint32_t)(uintptr_t)_puStack_10 >> 0x10;
    _puStack_10 = (uint16_t *)CONCAT22((int)(uintptr_t)uVar1,puStack_10 + 1);
    *puVar2 = *puVar3;
  }
  *(uint16_t *)(uintptr_t)(0x20) = 0;
  *(uint16_t *)(uintptr_t)(0x1b30) = 0;
  uVar6 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc0) = (int)(uintptr_t)uVar6;
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
  uVar6 = tbc_call((const void *)tbc_fn_ea3dc, 0x1ae0,unaff_DS);
  uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc4) = (int)(uintptr_t)uVar6;
  *(uint16_t *)(uintptr_t)(iVar4 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 48999;
  return;
}

/** @brief tbc_fn_e62b0 @ e000:62b0 (phys 0xE62B0, 0xE62B0..0xE62B8, 9 B) */
uint16_t tbc_fn_e62b0(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  return *(uint16_t *)(uintptr_t)(0x1b32);
}

/** @brief tbc_fn_e62b9 @ e609:0229 (phys 0xE62B9, 0xE62B9..0xE67DD, 1317 B) */
void tbc_fn_e62b9(void)
{
    char * pcVar1 = 0;
    char * pcVar2 = 0;
    char cVar3 = 0;
    int iVar4 = 0;
    uint16_t uVar5 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar6 = 0;
    char * pcStack_40 = 0;
    char * pcStack_3c = 0;
    uint16_t uStack_38 = 0;
    uint16_t uStack_36 = 0;
    uint16_t uStack_34 = 0;
    uint16_t uStack_32 = 0;
    uint16_t uStack_30 = 0;
    uint8_t uStack_2e = 0;
    uint8_t uStack_2d = 0;
    char acStack_2c [22] = {0};
    uint16_t uStack_16 = 0;
    int * piStack_14 = 0;
    int * _piStack_14 = 0;
    char * _pcStack_40 = 0;
    (void)pcVar1;
    (void)pcVar2;
    (void)cVar3;
    (void)iVar4;
    (void)uVar5;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar6;
    (void)pcStack_40;
    (void)pcStack_3c;
    (void)uStack_38;
    (void)uStack_36;
    (void)uStack_34;
    (void)uStack_32;
    (void)uStack_30;
    (void)uStack_2e;
    (void)uStack_2d;
    (void)acStack_2c;
    (void)uStack_16;
    (void)piStack_14;
    (void)_piStack_14;
    (void)_pcStack_40;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  if ((*(int *)(uintptr_t)(0x1b30) == 0) || (*(int *)(uintptr_t)(0x1b30) == 1)) {
    if ((*(int *)(uintptr_t)(0x1b30) == 0) && (*(int *)(uintptr_t)(0x1ae2) != 0)) {
      *(uint16_t *)(uintptr_t)(0x1b30) = 1;
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = *(uint16_t *)(uintptr_t)(0x1ae2);
      *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 48999;
    }
    else {
      *(uint16_t *)(uintptr_t)(0x1b30) = 2;
      if (*(int *)(uintptr_t)(0x1ae0) == -0xff3) {
        *(uint16_t *)(uintptr_t)(0x20) = 1;
      }
      else {
        _piStack_14 = (int *)CONCAT22(unaff_DS,(int *)(uintptr_t)(0x1ae6));
        if (*(int *)(uintptr_t)(0x1b44) == 0) {
          if (*(int *)(uintptr_t)(0x1b34) == 0) {
            if (*(int *)(uintptr_t)(0x1b36) == 0) {
              if (*_piStack_14 == 0x3fc) {
                tbc_call((const void *)tbc_fn_e6fed, &uStack_38,unaff_SS);
                *(int *)(uintptr_t)(0x1b38) = uStack_38 + *(uint8_t *)(uintptr_t)(0x1ae8) + -1;
                tbc_call((const void *)tbc_fn_e7073, (int *)(uintptr_t)(_piStack_14),(int)(uintptr_t)((uint32_t)(uintptr_t)_piStack_14 >> 0x10));
                tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b38));
              }
              else if (*_piStack_14 == 0x516) {
                tbc_call((const void *)tbc_fn_e6fed, &uStack_38,unaff_SS);
                *(int *)(uintptr_t)(0x1b38) = uStack_38 + *(uint8_t *)(uintptr_t)(0x1ae8) + -1;
                *(uint16_t *)(uintptr_t)(0x1b34) = 1;
                tbc_call((const void *)tbc_fn_e7073, (int *)(uintptr_t)(_piStack_14),(int)(uintptr_t)((uint32_t)(uintptr_t)_piStack_14 >> 0x10));
                tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b38));
              }
              else if (*_piStack_14 == 0x2fc) {
                tbc_call((const void *)tbc_fn_e6fed, &uStack_38,unaff_SS);
                *(int *)(uintptr_t)(0x1b38) = uStack_38 + *(uint8_t *)(uintptr_t)(0x1ae9) + -1;
                *(uint16_t *)(uintptr_t)(0x1b36) = 1;
                *(uint16_t *)(uintptr_t)(0x1b4c) = 0;
                tbc_call((const void *)tbc_fn_e7073, (int *)(uintptr_t)(_piStack_14),(int)(uintptr_t)((uint32_t)(uintptr_t)_piStack_14 >> 0x10));
                tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b38));
              }
              else if ((((*_piStack_14 == 0x213) || (*_piStack_14 == 0x113)) ||
                       (*_piStack_14 == 0x413)) ||
                      ((*_piStack_14 == 0x116 || (*_piStack_14 == 0x216)))) {
                tbc_call((const void *)tbc_fn_e6fed, &uStack_38,unaff_SS);
                iVar4 = *(int *)(uintptr_t)(0x1ae0);
                if (iVar4 == -0xff2) {
                  *(uint16_t *)(uintptr_t)(0x1b3a) = *(uint16_t *)(uintptr_t)(0x178);
                }
                else if (iVar4 == -0xff1) {
                  *(uint16_t *)(uintptr_t)(0x1b3c) = *(uint16_t *)(uintptr_t)(0x17a);
                }
                else if (iVar4 == -0xff0) {
                  *(uint16_t *)(uintptr_t)(0x1b3e) = *(uint16_t *)(uintptr_t)(0x17c);
                }
                else if (iVar4 == -0xfef) {
                  *(uint16_t *)(uintptr_t)(0x1b40) = *(uint16_t *)(uintptr_t)(0x17e);
                }
                else if (iVar4 == -0xfee) {
                  *(uint16_t *)(uintptr_t)(0x1b42) = *(uint16_t *)(uintptr_t)(0x180);
                }
                for (uStack_34 = 0; uStack_34 < 8; uStack_34 = uStack_34 + 1) {
                  *(uint16_t *)(uintptr_t)(uStack_34 * 6 + 0x1a64) = 0x30;
                }
                for (uStack_32 = uStack_38; uStack_32 <= uStack_36; uStack_32 = uStack_32 + 1) {
                  if (*(int *)(uintptr_t)(uStack_32 * 2 + 0x24) != 0) {
                    tbc_call((const void *)tbc_fn_e7073, (int *)(uintptr_t)(_piStack_14),(int)(uintptr_t)((uint32_t)(uintptr_t)_piStack_14 >> 0x10));
                    tbc_call((const void *)tbc_fn_e6f57, uStack_32);
                  }
                }
              }
              else if (*_piStack_14 == 0x416) {
                tbc_call((const void *)tbc_fn_e6fed, 0x1b48,unaff_DS);
                *(uint16_t *)(uintptr_t)(0x1b46) = *(uint16_t *)(uintptr_t)(0x1b48);
                uStack_30 = 0x816;
                uStack_2e = 1;
                uStack_2d = 0x42;
                pcStack_3c = (char *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b88);
                _pcStack_40 = (char *)CONCAT22(unaff_SS,acStack_2c);
                while( true ) {
                  pcVar2 = pcStack_3c;
                  pcVar1 = _pcStack_40;
                  uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_40 >> 0x10);
                  if (*pcStack_3c == '\0') break;
                  _pcStack_40 = (char *)CONCAT22(uVar5,pcStack_40 + 1);
                  pcStack_3c = (char *)CONCAT22(TBC_HI16(pcStack_3c),(char *)(uintptr_t)(pcStack_3c) + 1);
                  *pcVar1 = *pcVar2;
                }
                if ((*(int *)(uintptr_t)(0x1b46) - *(int *)(uintptr_t)(0x1b48)) + 1U < 10) {
                  cVar3 = ((char)*(uint16_t *)(uintptr_t)(0x1b46) - (char)*(uint16_t *)(uintptr_t)(0x1b48)) + '1';
                }
                else {
                  cVar3 = ((char)*(uint16_t *)(uintptr_t)(0x1b46) - (char)*(uint16_t *)(uintptr_t)(0x1b48)) + '8';
                }
                _pcStack_40 = (char *)CONCAT22(uVar5,pcStack_40 + 1);
                *pcVar1 = cVar3;
                *_pcStack_40 = '\0';
                tbc_call((const void *)tbc_diag_exec_send, &uStack_30,unaff_SS);
                *(uint16_t *)(uintptr_t)(0x1b44) = 1;
                *(uint16_t *)(uintptr_t)(0x1b4c) = 2;
              }
            }
            else {
              if (*(int *)(uintptr_t)(0x1b4c) == 1) {
                *(uint16_t *)(uintptr_t)(0x1b36) = 0;
              }
              tbc_call((const void *)tbc_fn_e7073, 0x1ae6,unaff_DS);
              tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b38));
            }
          }
          else {
            tbc_call((const void *)tbc_fn_e7073, 0x1ae6,unaff_DS);
            tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b38));
          }
        }
        else if (*(int *)(uintptr_t)(0x1b4c) == 2) {
          if (*(int *)(uintptr_t)(*(int *)(uintptr_t)(0x1b46) * 2 + 0x24) == 0) {
            *(int *)(uintptr_t)(0x1b46) = *(int *)(uintptr_t)(0x1b46) + 1;
            if (*(uint16_t *)(uintptr_t)(0x1b4a) < *(uint16_t *)(uintptr_t)(0x1b46)) {
              uStack_30 = 0x816;
              uStack_2e = 2;
              uStack_2d = 0;
              tbc_call((const void *)tbc_diag_exec_send, &uStack_30,unaff_SS);
              *(uint16_t *)(uintptr_t)(0x1b4c) = 1;
            }
            else {
              uStack_30 = 0x816;
              uStack_2e = 1;
              uStack_2d = 0x42;
              pcStack_3c = (char *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b88);
              _pcStack_40 = (char *)CONCAT22(unaff_SS,acStack_2c);
              while( true ) {
                pcVar2 = pcStack_3c;
                pcVar1 = _pcStack_40;
                uVar5 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_40 >> 0x10);
                if (*pcStack_3c == '\0') break;
                _pcStack_40 = (char *)CONCAT22(uVar5,pcStack_40 + 1);
                pcStack_3c = (char *)CONCAT22(TBC_HI16(pcStack_3c),(char *)(uintptr_t)(pcStack_3c) + 1);
                *pcVar1 = *pcVar2;
              }
              if ((*(int *)(uintptr_t)(0x1b46) - *(int *)(uintptr_t)(0x1b48)) + 1U < 10) {
                cVar3 = ((char)*(uint16_t *)(uintptr_t)(0x1b46) - (char)*(uint16_t *)(uintptr_t)(0x1b48)) + '1';
              }
              else {
                cVar3 = ((char)*(uint16_t *)(uintptr_t)(0x1b46) - (char)*(uint16_t *)(uintptr_t)(0x1b48)) + '8';
              }
              _pcStack_40 = (char *)CONCAT22(uVar5,pcStack_40 + 1);
              *pcVar1 = cVar3;
              *_pcStack_40 = '\0';
              tbc_call((const void *)tbc_diag_exec_send, &uStack_30,unaff_SS);
            }
          }
          else {
            *(uint16_t *)(uintptr_t)(0x1b4c) = 0;
            uStack_16 = 0x416;
            tbc_call((const void *)tbc_fn_e7073, &uStack_16,unaff_SS);
            tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b46));
          }
        }
        else if (*(int *)(uintptr_t)(0x1b4c) == 1) {
          *(uint16_t *)(uintptr_t)(0x1b44) = 0;
        }
        else {
          tbc_call((const void *)tbc_fn_e7073, 0x1ae6,unaff_DS);
          tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b46));
        }
        *(uint16_t *)(uintptr_t)(0x1b30) = 0;
        uVar6 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
        uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
        iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
        *(uint16_t *)(uintptr_t)(iVar4 + 0xc0) = (int)(uintptr_t)uVar6;
        *(uint16_t *)(uintptr_t)(iVar4 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
        uVar6 = tbc_call((const void *)tbc_fn_ea3dc, 0x1ae0,unaff_DS);
        uVar5 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
        iVar4 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
        *(uint16_t *)(uintptr_t)(iVar4 + 0xc4) = (int)(uintptr_t)uVar6;
        *(uint16_t *)(uintptr_t)(iVar4 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar6 >> 0x10);
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 10;
        *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 48999;
      }
    }
  }
  return;
}

/** @brief tbc_fn_e67de @ e609:074e (phys 0xE67DE, 0xE67DE..0xE6D1C, 1342 B) */
void tbc_fn_e67de(void)
{
    uint16_t * puVar1 = 0;
    uint32_t uVar2 = 0;
    char * pcVar3 = 0;
    char * pcVar4 = 0;
    char cVar5 = 0;
    int iVar6 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    char * pcStack_38 = 0;
    uint16_t uVar7 = 0;
    char * pcStack_34 = 0;
    int iStack_30 = 0;
    int iStack_2e = 0;
    int iStack_2c = 0;
    uint16_t uStack_2a = 0;
    uint16_t uStack_28 = 0;
    uint16_t uStack_26 = 0;
    uint8_t uStack_24 = 0;
    uint8_t uStack_23 = 0;
    char acStack_22 [22] = {0};
    int iStack_c = 0;
    uint16_t uStack_a = 0;
    char * _pcStack_38 = 0;
    (void)puVar1;
    (void)uVar2;
    (void)pcVar3;
    (void)pcVar4;
    (void)cVar5;
    (void)iVar6;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)pcStack_38;
    (void)uVar7;
    (void)pcStack_34;
    (void)iStack_30;
    (void)iStack_2e;
    (void)iStack_2c;
    (void)uStack_2a;
    (void)uStack_28;
    (void)uStack_26;
    (void)uStack_24;
    (void)uStack_23;
    (void)acStack_22;
    (void)iStack_c;
    (void)uStack_a;
    (void)_pcStack_38;
  iStack_2c = 0;
  uStack_2a = ~*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xf0) + 2);
  if ((uStack_2a & 3) == 0) {
    uStack_2a = ~*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0xf8) + 2);
    if (uStack_2a == 0) {
      uStack_2a = ~*(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x138) + 2);
      if ((uStack_2a & 0xff) == 0) {
        iStack_2e = 0x1a;
        iStack_30 = 4;
        uStack_2a = uStack_2a >> 8;
      }
      else {
        iStack_2e = 0x12;
        iStack_30 = 3;
        uStack_2a = uStack_2a & 0xff;
      }
    }
    else if ((uStack_2a & 0xff) == 0) {
      iStack_2e = 10;
      iStack_30 = 2;
      uStack_2a = uStack_2a >> 8;
    }
    else {
      iStack_2e = 2;
      iStack_30 = 1;
      uStack_2a = uStack_2a & 0xff;
    }
  }
  else {
    iStack_2e = 0;
    iStack_30 = 0;
    uStack_2a = uStack_2a & 3;
  }
  if ((uStack_2a & 1) == 0) {
    if ((uStack_2a & 2) == 0) {
      if ((uStack_2a & 4) == 0) {
        if ((uStack_2a & 8) == 0) {
          if ((uStack_2a & 0x10) == 0) {
            if ((uStack_2a & 0x20) == 0) {
              if ((uStack_2a & 0x40) == 0) {
                if ((uStack_2a & 0x80) != 0) {
                  iStack_2e = iStack_2e + 7;
                  iStack_2c = 7;
                }
              }
              else {
                iStack_2e = iStack_2e + 6;
                iStack_2c = 6;
              }
            }
            else {
              iStack_2e = iStack_2e + 5;
              iStack_2c = 5;
            }
          }
          else {
            iStack_2e = iStack_2e + 4;
            iStack_2c = 4;
          }
        }
        else {
          iStack_2e = iStack_2e + 3;
          iStack_2c = 3;
        }
      }
      else {
        iStack_2e = iStack_2e + 2;
        iStack_2c = 2;
      }
    }
    else {
      iStack_2e = iStack_2e + 1;
      iStack_2c = 1;
    }
  }
  else {
    iStack_2c = 0;
  }
  if (iStack_30 == -1) {
    tbc_call((const void *)tbc_fn_f04cc);
  }
  if (*(int *)(uintptr_t)(iStack_2e * 2 + 0x24) == 0) {
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  }
  else {
    uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
    tbc_call((const void *)tbc_fn_e7073, (int)(uintptr_t)uVar2 + 0x2bc8,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10));
    if (*(int *)(uintptr_t)(0x1b34) == 0) {
      if (*(int *)(uintptr_t)(0x1b36) == 0) {
        if (*(int *)(uintptr_t)(0x1b44) == 0) {
          uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
          if ((*(int *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bc8) == 0x313) ||
             (uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68), *(int *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bc8) == 0x316)
             ) {
            uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
            if (*(int *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bc8) == 0x313) {
              uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
              *(char *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bcb) = (char)iStack_2c + '\x01';
              uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
              *(uint8_t *)(uintptr_t)(iStack_2c * 6 + 0x1a60) = *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bcb);
              uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
              *(uint8_t *)(uintptr_t)(iStack_2c * 6 + 0x1a61) = *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bcc);
              uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
              *(uint8_t *)(uintptr_t)(iStack_2c * 6 + 0x1a62) = *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bcd);
              uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
              *(int *)(uintptr_t)(iStack_2c * 6 + 0x1a64) = (int)*(char *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bce);
            }
            iStack_30 = iStack_30 * 2;
            if ((*(int *)(uintptr_t)(iStack_30 + 0x1b3a) != 0) &&
               (*(int *)(uintptr_t)(iStack_30 + 0x1b3a) = *(int *)(uintptr_t)(iStack_30 + 0x1b3a) + -1,
               *(int *)(uintptr_t)(iStack_30 + 0x1b3a) == 0)) {
              for (uStack_28 = 0; uStack_28 < 8; uStack_28 = uStack_28 + 1) {
                uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
                if ((*(int *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bc8) == 0x313) &&
                   (*(int *)(uintptr_t)(uStack_28 * 6 + 0x1a64) != 0x30)) {
                  uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
                  *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bcb) = *(uint8_t *)(uintptr_t)(uStack_28 * 6 + 0x1a60);
                  uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
                  *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bcc) = *(uint8_t *)(uintptr_t)(uStack_28 * 6 + 0x1a61);
                  uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
                  *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bcd) = *(uint8_t *)(uintptr_t)(uStack_28 * 6 + 0x1a62);
                  uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
                  *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bce) = *(uint8_t *)(uintptr_t)(uStack_28 * 6 + 0x1a64);
                  break;
                }
              }
              uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
              tbc_call((const void *)tbc_diag_exec_send, (int)(uintptr_t)uVar2 + 0x2bc8,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10));
            }
          }
          else {
            uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
            tbc_call((const void *)tbc_diag_exec_send, (int)(uintptr_t)uVar2 + 0x2bc8,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10));
          }
        }
        else {
          uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
          uStack_a = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10);
          iVar6 = (int)(uintptr_t)uVar2;
          iStack_c = iVar6 + 0x2bc8;
          if (*(char *)(uintptr_t)(iVar6 + 0x2bca) == '\x01') {
            tbc_call((const void *)tbc_diag_exec_send, iStack_c,uStack_a);
          }
          else {
            uStack_26 = 0x816;
            tbc_call((const void *)tbc_fn_e7073, &uStack_26,unaff_SS);
            tbc_call((const void *)tbc_fn_e6f57, *(uint16_t *)(uintptr_t)(0x1b46));
            *(int *)(uintptr_t)(0x1b46) = *(int *)(uintptr_t)(0x1b46) + 1;
            if (*(uint16_t *)(uintptr_t)(0x1b4a) < *(uint16_t *)(uintptr_t)(0x1b46)) {
              tbc_call((const void *)tbc_diag_exec_send, iStack_c,uStack_a);
              *(uint16_t *)(uintptr_t)(0x1b4c) = 1;
            }
            else {
              uStack_26 = 0x816;
              uStack_24 = 1;
              uStack_23 = 0x42;
              pcStack_34 = (char *)(uintptr_t)*(uint32_t *)(uintptr_t)(0x1b88);
              _pcStack_38 = (char *)CONCAT22(unaff_SS,acStack_22);
              while( true ) {
                pcVar4 = pcStack_34;
                pcVar3 = _pcStack_38;
                uVar7 = (uint16_t)(uintptr_t)((uint32_t)(uintptr_t)_pcStack_38 >> 0x10);
                if (*pcStack_34 == '\0') break;
                _pcStack_38 = (char *)CONCAT22(uVar7,pcStack_38 + 1);
                pcStack_34 = (char *)CONCAT22(TBC_HI16(pcStack_34),(char *)(uintptr_t)(pcStack_34) + 1);
                *pcVar3 = *pcVar4;
              }
              if ((*(int *)(uintptr_t)(0x1b46) - *(int *)(uintptr_t)(0x1b48)) + 1U < 10) {
                cVar5 = ((char)*(uint16_t *)(uintptr_t)(0x1b46) - (char)*(uint16_t *)(uintptr_t)(0x1b48)) + '1';
              }
              else {
                cVar5 = ((char)*(uint16_t *)(uintptr_t)(0x1b46) - (char)*(uint16_t *)(uintptr_t)(0x1b48)) + '8';
              }
              _pcStack_38 = (char *)CONCAT22(uVar7,pcStack_38 + 1);
              *pcVar3 = cVar5;
              *_pcStack_38 = '\0';
              tbc_call((const void *)tbc_diag_exec_send, &uStack_26,unaff_SS);
              *(uint16_t *)(uintptr_t)(0x1b4c) = 2;
            }
          }
        }
      }
      else {
        uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
        if ((*(int *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bc8) == 0x2fc) &&
           (uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68),
           (*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bca) & 0xff) == 2)) {
          *(uint16_t *)(uintptr_t)(0x1b4c) = 1;
        }
        uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
        tbc_call((const void *)tbc_diag_exec_send, (int)(uintptr_t)uVar2 + 0x2bc8,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10));
      }
    }
    else {
      uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
      if ((*(int *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bc8) == 0x316) &&
         (uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68),
         (*(uint16_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2bca) & 0xff) == 2)) {
        *(uint16_t *)(uintptr_t)(0x1b34) = 0;
      }
      uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
      tbc_call((const void *)tbc_diag_exec_send, (int)(uintptr_t)uVar2 + 0x2bc8,(int)(uintptr_t)((uint32_t)(uintptr_t)uVar2 >> 0x10));
    }
    uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
    *(uint8_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2ba6) = 0;
    uVar2 = *(uint32_t *)(uintptr_t)(iStack_2e * 4 + 0x68);
    puVar1 = (uint16_t *)(uintptr_t)((int)(uintptr_t)uVar2 + 0x2ba2);
    *puVar1 = *puVar1 & 0xfbff;
    *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  }
  return;
}

/** @brief tbc_fn_e6d1d @ e000:6d1d (phys 0xE6D1D, 0xE6D1D..0xE6D32, 22 B) */
void tbc_fn_e6d1d(void)
{
    uint16_t unaff_DS = 0;
    (void)unaff_DS;
  *(uint16_t *)(uintptr_t)(0x1a) = 1;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0x22) = 0x8000;
  return;
}

/** @brief tbc_diag_exec_init @ e000:6d33 (phys 0xE6D33, 0xE6D33..0xE6F56, 548 B) */
void tbc_diag_exec_init(uint16_t param_1)
{
    int iVar1 = 0;
    uint16_t uVar2 = 0;
    uint16_t unaff_SS = 0;
    uint16_t unaff_DS = 0;
    uint32_t uVar3 = 0;
    int iStack_12 = 0;
    uint16_t local_10 = 0;
    uint16_t local_e = 0;
    uint16_t uStack_c = 0;
    uint16_t uStack_a = 0;
    (void)param_1;
    (void)iVar1;
    (void)uVar2;
    (void)unaff_SS;
    (void)unaff_DS;
    (void)uVar3;
    (void)iStack_12;
    (void)local_10;
    (void)local_e;
    (void)uStack_c;
    (void)uStack_a;
  *(uint16_t *)(uintptr_t)(0x1b32) = param_1;
  uStack_a = *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x1e);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xda) = 4;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xd8) = 0;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b5c) + 0x10) = 0;
  *(uint16_t *)(uintptr_t)(0x1b30) = 2;
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar1 + 0x28) = 0x5b;
  *(uint16_t *)(uintptr_t)(iVar1 + 0x2a) = 0xf06b;
  tbc_call((const void *)tbc_fn_ead41, 4);
  uStack_a = 0;
  *(uint16_t *)(uintptr_t)(0x1b30) = 0;
  *(uint16_t *)(uintptr_t)(0x20) = 0;
  uVar3 = tbc_call((const void *)tbc_fn_ea3dc, (int)*(uint32_t *)(uintptr_t)(0x1b64),(int)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b64) >> 0x10));
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc0) = (int)(uintptr_t)uVar3;
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc2) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
  uVar3 = tbc_call((const void *)tbc_fn_ea3dc, 0x1ae0,unaff_DS);
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b60) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b60);
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc4) = (int)(uintptr_t)uVar3;
  *(uint16_t *)(uintptr_t)(iVar1 + 0xc6) = (int)(uintptr_t)((uint32_t)(uintptr_t)uVar3 >> 0x10);
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 200) = 10;
  *(uint16_t *)(uintptr_t)((int)*(uint32_t *)(uintptr_t)(0x1b60) + 0xca) = 48999;
  *(uint16_t *)(uintptr_t)(0x1b34) = 0;
  *(uint16_t *)(uintptr_t)(0x1b36) = 0;
  *(uint16_t *)(uintptr_t)(0x1b44) = 0;
  *(uint16_t *)(uintptr_t)(0x1b4c) = 0;
  *(uint16_t *)(uintptr_t)(0x1b3a) = 0;
  *(uint16_t *)(uintptr_t)(0x1b3c) = 0;
  *(uint16_t *)(uintptr_t)(0x1b3e) = 0;
  *(uint16_t *)(uintptr_t)(0x1b40) = 0;
  *(uint16_t *)(uintptr_t)(0x1b42) = 0;
  for (uStack_a = 0; uStack_a < 5; uStack_a = uStack_a + 1) {
    iStack_12 = 0;
    if (uStack_a == 0) {
      tbc_call((const void *)tbc_fn_e6fed, &local_e,unaff_SS);
    }
    else if (uStack_a == 1) {
      tbc_call((const void *)tbc_fn_e6fed, &local_e,unaff_SS);
    }
    else if (uStack_a == 2) {
      tbc_call((const void *)tbc_fn_e6fed, &local_e,unaff_SS);
    }
    else if (uStack_a == 3) {
      tbc_call((const void *)tbc_fn_e6fed, &local_e,unaff_SS);
    }
    else if (uStack_a == 4) {
      tbc_call((const void *)tbc_fn_e6fed, &local_e,unaff_SS);
    }
    for (; local_e <= local_10; local_e = local_e + 1) {
      if (*(int *)(uintptr_t)(local_e * 2 + 0x24) != 0) {
        tbc_call((const void *)tbc_fn_e6f57, local_e);
        uStack_c = *(uint16_t *)(uintptr_t)*(uint32_t *)(uintptr_t)(local_e * 4 + 0xf0);
        iStack_12 = iStack_12 + 1;
      }
    }
    *(int *)(uintptr_t)(uStack_a * 2 + 0x178) = iStack_12;
  }
  tbc_call((const void *)tbc_fn_ead60, 0x40);
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar1 + 0x38) = 0x6c;
  *(uint16_t *)(uintptr_t)(iVar1 + 0x3a) = 0xf06b;
  tbc_call((const void *)tbc_fn_ead41, 0x40);
  uVar2 = (uint16_t)(uintptr_t)((uint32_t)*(uint32_t *)(uintptr_t)(0x1b50) >> 0x10);
  iVar1 = (int)*(uint32_t *)(uintptr_t)(0x1b50);
  *(uint16_t *)(uintptr_t)(iVar1 + 0x3c) = 0x7d;
  *(uint16_t *)(uintptr_t)(iVar1 + 0x3e) = 0xf06b;
  return;
}

