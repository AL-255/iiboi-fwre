#include "cpu_x86.h"
#include "emu_common.h"
#include <string.h>

/* ============================================================================
 * Intel 80186 Integrated Peripheral Control Block (PCB)
 *
 * Register Map (offsets from PCB base):
 *   0x22  EOI       End-of-Interrupt Register
 *   0x24  POLL      Poll Register (acknowledge on read)
 *   0x26  POLLSTS   Poll Status Register (peek on read)
 *   0x28  IMASK     Interrupt Mask Register (1 = masked)
 *   0x2A  PRIMSK    Priority Mask Register (bits 2:0)
 *   0x2C  INSERV    In-Service Register
 *   0x2E  REQST     Interrupt Request Register
 *   0x30  INSTS     Interrupt Status Register (bits 2:0 = T0..T2 pending)
 *   0x32  TCUCON    Timer Control Unit Interrupt Control
 *   0x34  DMA0CON   DMA 0 Interrupt Control
 *   0x36  DMA1CON   DMA 1 Interrupt Control
 *   0x38  I0CON     INT0 Control
 *   0x3A  I1CON     INT1 Control
 *   0x3C  I2CON     INT2 Control
 *   0x3E  I3CON     INT3 Control
 *   0x50..0x56  Timer 0 (CNT, CMPA, CMPB, CON)
 *   0x58..0x5E  Timer 1 (CNT, CMPA, CMPB, CON)
 *   0x60..0x66  Timer 2 (CNT, CMPA, ----, CON)
 *   0xA0  UMCS      Upper Memory Chip Select
 *   0xA2  LMCS      Lower Memory Chip Select
 *   0xA4  PACS      Peripheral Chip Select
 *   0xA6  MMCS      Midrange Memory Chip Select
 *   0xA8  MPCS      MMCS & PCS Configuration
 *   0xC0..0xCA  DMA 0 (SRCL, SRCH, DSTL, DSTH, TC, CON)
 *   0xD0..0xDA  DMA 1 (SRCL, SRCH, DSTL, DSTH, TC, CON)
 *   0xFE  RELREG    PCB Relocation Register
 * ============================================================================ */

/* Timer CON bits */
#define TMR_CON_CONT   0x0001U
#define TMR_CON_ALT    0x0002U
#define TMR_CON_EXT    0x0004U
#define TMR_CON_P      0x0008U
#define TMR_CON_RTG    0x0010U
#define TMR_CON_MC     0x0020U
#define TMR_CON_RIU    0x1000U
#define TMR_CON_INT    0x2000U
#define TMR_CON_INH    0x4000U
#define TMR_CON_EN     0x8000U

/* DMA CON bits (Intel 80186 silicon layout) */
#define DMA_CON_BW     0x0001U  /* 0=byte, 1=word */
#define DMA_CON_START  0x0002U  /* ST/STOP */
#define DMA_CON_CHG    0x0004U  /* Change ST/STOP */
#define DMA_CON_TDRQ   0x0010U  /* Timer 2 DRQ enable */
#define DMA_CON_SYN_M  0x00C0U  /* 00=unsync, 01=src-sync, 10=dst-sync */
#define DMA_CON_INT    0x0100U  /* Interrupt on TC */
#define DMA_CON_TC     0x0200U  /* Stop on TC (bit 9; also accept bit 3) */
#define DMA_CON_SINC   0x0400U  /* Source increment */
#define DMA_CON_SDEC   0x0800U  /* Source decrement */
#define DMA_CON_SMEM   0x1000U  /* Source 1=Mem, 0=I/O */
#define DMA_CON_DINC   0x2000U  /* Dest increment */
#define DMA_CON_DDEC   0x4000U  /* Dest decrement */
#define DMA_CON_DMEM   0x8000U  /* Dest 1=Mem, 0=I/O */

/* Interrupt source table ordered by fixed tie-break priority */
typedef struct {
    uint8_t bit;
    uint8_t vec;
} i186_irq_src_t;

static const i186_irq_src_t k_irq_sources[] = {
    { I186_INT_BIT_TMR,  8  },
    { I186_INT_BIT_DMA0, 10 },
    { I186_INT_BIT_DMA1, 11 },
    { I186_INT_BIT_INT0, 12 },
    { I186_INT_BIT_INT1, 13 },
    { I186_INT_BIT_INT2, 14 },
    { I186_INT_BIT_INT3, 15 },
};

static uint16_t *pcb_get_intcon_ptr(i186_pcb_t *pcb, uint8_t bit) {
    switch (bit) {
        case I186_INT_BIT_TMR:  return &pcb->tcucon;
        case I186_INT_BIT_DMA0: return &pcb->dma0con;
        case I186_INT_BIT_DMA1: return &pcb->dma1con;
        case I186_INT_BIT_INT0: return &pcb->intcon[0];
        case I186_INT_BIT_INT1: return &pcb->intcon[1];
        case I186_INT_BIT_INT2: return &pcb->intcon[2];
        case I186_INT_BIT_INT3: return &pcb->intcon[3];
        default: return NULL;
    }
}

static uint16_t pcb_get_intcon_val(const i186_pcb_t *pcb, uint8_t bit) {
    switch (bit) {
        case I186_INT_BIT_TMR:  return pcb->tcucon;
        case I186_INT_BIT_DMA0: return pcb->dma0con;
        case I186_INT_BIT_DMA1: return pcb->dma1con;
        case I186_INT_BIT_INT0: return pcb->intcon[0];
        case I186_INT_BIT_INT1: return pcb->intcon[1];
        case I186_INT_BIT_INT2: return pcb->intcon[2];
        case I186_INT_BIT_INT3: return pcb->intcon[3];
        default: return 0x000FU;
    }
}

static void pcb_sync_imask_to_cons(i186_pcb_t *pcb) {
    for (size_t i = 0; i < sizeof(k_irq_sources) / sizeof(k_irq_sources[0]); i++) {
        uint8_t bit = k_irq_sources[i].bit;
        uint16_t *con = pcb_get_intcon_ptr(pcb, bit);
        if (con) {
            if (pcb->imask & (1U << bit))
                *con |= 0x0008U;
            else
                *con &= (uint16_t)~0x0008U;
        }
    }
}

static void pcb_sync_con_to_imask(i186_pcb_t *pcb, uint8_t bit, uint16_t con) {
    if (con & 0x0008U)
        pcb->imask |= (uint16_t)(1U << bit);
    else
        pcb->imask &= (uint16_t)~(1U << bit);
}

static void pcb_update_relreg(i186_pcb_t *pcb, uint16_t val) {
    pcb->relreg = val;
    pcb->mem_mapped = (val & 0x1000U) != 0;
    pcb->base_addr = pcb->mem_mapped
        ? ((uint32_t)(val & 0x0FFFU) << 8)
        : ((uint32_t)(val & 0x00FFU) << 8);
}

void i186_pcb_init(i186_pcb_t *pcb) {
    memset(pcb, 0, sizeof(*pcb));
    i186_pcb_reset(pcb);
}

void i186_pcb_reset(i186_pcb_t *pcb) {
    /* Preserve bus callbacks */
    void               *bus_ctx     = pcb->bus_ctx;
    x86_mem_read8_fn    mem_read8   = pcb->mem_read8;
    x86_mem_write8_fn   mem_write8  = pcb->mem_write8;
    x86_mem_read16_fn   mem_read16  = pcb->mem_read16;
    x86_mem_write16_fn  mem_write16 = pcb->mem_write16;
    x86_io_read8_fn     io_read8    = pcb->io_read8;
    x86_io_write8_fn    io_write8   = pcb->io_write8;
    x86_io_read16_fn    io_read16   = pcb->io_read16;
    x86_io_write16_fn   io_write16  = pcb->io_write16;

    memset(pcb, 0, sizeof(*pcb));

    pcb->bus_ctx     = bus_ctx;
    pcb->mem_read8   = mem_read8;
    pcb->mem_write8  = mem_write8;
    pcb->mem_read16  = mem_read16;
    pcb->mem_write16 = mem_write16;
    pcb->io_read8    = io_read8;
    pcb->io_write8   = io_write8;
    pcb->io_read16   = io_read16;
    pcb->io_write16  = io_write16;

    /* Hardware reset values */
    pcb_update_relreg(pcb, 0x20FFU);
    pcb->umcs   = 0xFFFBU;
    pcb->lmcs   = 0x0000U;
    pcb->pacs   = 0x0000U;
    pcb->mmcs   = 0x0000U;
    pcb->mpcs   = 0x0000U;

    pcb->imask  = 0x00FDU;
    pcb->primsk = 0x0007U;
    pcb->inserv = 0x0000U;
    pcb->reqst  = 0x0000U;
    pcb->insts  = 0x0000U;

    pcb->tcucon    = 0x000FU;
    pcb->dma0con   = 0x000FU;
    pcb->dma1con   = 0x000FU;
    pcb->intcon[0] = 0x000FU;
    pcb->intcon[1] = 0x000FU;
    pcb->intcon[2] = 0x000FU;
    pcb->intcon[3] = 0x000FU;
}

bool i186_pcb_match_io(const i186_pcb_t *pcb, uint16_t port, uint8_t *out_off) {
    if (pcb->mem_mapped) return false;
    if ((uint32_t)(port & 0xFF00U) == (pcb->base_addr & 0xFF00U)) {
        if (out_off) *out_off = (uint8_t)(port & 0xFFU);
        return true;
    }
    return false;
}

bool i186_pcb_match_mem(const i186_pcb_t *pcb, uint32_t addr, uint8_t *out_off) {
    if (!pcb->mem_mapped) return false;
    if (((addr & 0xFFFFFU) & 0xFFF00U) == (pcb->base_addr & 0xFFF00U)) {
        if (out_off) *out_off = (uint8_t)(addr & 0xFFU);
        return true;
    }
    return false;
}

/* Find highest-priority eligible pending interrupt.
 * Returns vector (0..255) and sets *out_bit / *out_tmr_idx, or returns -1 if none. */
static int pcb_select_irq(const i186_pcb_t *pcb, uint8_t *out_bit, int *out_tmr_idx) {
    /* Determine highest priority currently in service */
    int min_inserv_prio = 8;
    int min_inserv_idx  = 99;
    for (size_t i = 0; i < sizeof(k_irq_sources) / sizeof(k_irq_sources[0]); i++) {
        uint8_t bit = k_irq_sources[i].bit;
        if (pcb->inserv & (1U << bit)) {
            int p = (int)(pcb_get_intcon_val(pcb, bit) & 7U);
            if (p < min_inserv_prio || (p == min_inserv_prio && (int)i < min_inserv_idx)) {
                min_inserv_prio = p;
                min_inserv_idx  = (int)i;
            }
        }
    }

    int max_allowed_prio = (int)(pcb->primsk & 7U);
    int best_prio = 8;
    int best_idx  = -1;

    for (size_t i = 0; i < sizeof(k_irq_sources) / sizeof(k_irq_sources[0]); i++) {
        uint8_t bit = k_irq_sources[i].bit;
        uint16_t mask = (uint16_t)(1U << bit);
        if (!(pcb->reqst & mask)) continue;
        if (bit == I186_INT_BIT_TMR && (pcb->insts & 7U) == 0) continue;
        if (pcb->imask & mask) continue;
        if (pcb->inserv & mask) continue;

        int prio = (int)(pcb_get_intcon_val(pcb, bit) & 7U);
        if (prio > max_allowed_prio) continue;
        /* Must have strictly higher priority than any in-service interrupt */
        if (prio > min_inserv_prio) continue;
        if (prio == min_inserv_prio && (int)i >= min_inserv_idx) continue;

        if (prio < best_prio) {
            best_prio = prio;
            best_idx  = (int)i;
        }
    }

    if (best_idx < 0) return -1;

    uint8_t bit = k_irq_sources[best_idx].bit;
    if (out_bit) *out_bit = bit;
    if (out_tmr_idx) *out_tmr_idx = -1;

    if (bit == I186_INT_BIT_TMR) {
        static const int tmr_vecs[3] = { 8, 18, 19 };
        for (int t = 0; t < 3; t++) {
            if (pcb->insts & (1U << t)) {
                if (out_tmr_idx) *out_tmr_idx = t;
                return tmr_vecs[t];
            }
        }
        return -1;
    }

    return k_irq_sources[best_idx].vec;
}

int i186_pcb_irq_ack(i186_pcb_t *pcb) {
    uint8_t bit = 0;
    int tmr_idx = -1;
    int vec = pcb_select_irq(pcb, &bit, &tmr_idx);
    if (vec < 0) return -1;

    pcb->inserv |= (uint16_t)(1U << bit);

    if (bit == I186_INT_BIT_TMR && tmr_idx >= 0) {
        pcb->insts &= (uint16_t)~(1U << tmr_idx);
        pcb->timers[tmr_idx].irq_pending = false;
        if ((pcb->insts & 7U) == 0) {
            pcb->reqst &= (uint16_t)~(1U << I186_INT_BIT_TMR);
        }
    } else if (bit == I186_INT_BIT_DMA0) {
        pcb->reqst &= (uint16_t)~(1U << I186_INT_BIT_DMA0);
        pcb->dma[0].irq_pending = false;
    } else if (bit == I186_INT_BIT_DMA1) {
        pcb->reqst &= (uint16_t)~(1U << I186_INT_BIT_DMA1);
        pcb->dma[1].irq_pending = false;
    } else {
        pcb->reqst &= (uint16_t)~(1U << bit);
    }

    return vec;
}

static void pcb_handle_eoi(i186_pcb_t *pcb, uint16_t val) {
    pcb->eoi = val;
    if (val & 0x8000U) {
        /* Non-specific EOI: clear highest-priority in-service bit */
        int best_prio = 8;
        int best_bit  = -1;
        for (size_t i = 0; i < sizeof(k_irq_sources) / sizeof(k_irq_sources[0]); i++) {
            uint8_t bit = k_irq_sources[i].bit;
            if (pcb->inserv & (1U << bit)) {
                int p = (int)(pcb_get_intcon_val(pcb, bit) & 7U);
                if (p < best_prio) {
                    best_prio = p;
                    best_bit  = bit;
                }
            }
        }
        if (best_bit >= 0) {
            pcb->inserv &= (uint16_t)~(1U << best_bit);
        }
    } else {
        /* Specific EOI: bits 4:0 = interrupt type */
        uint8_t type = (uint8_t)(val & 0x1FU);
        int bit = -1;
        switch (type) {
            case 8:  case 18: case 19: bit = I186_INT_BIT_TMR;  break;
            case 10: bit = I186_INT_BIT_DMA0; break;
            case 11: bit = I186_INT_BIT_DMA1; break;
            case 12: bit = I186_INT_BIT_INT0; break;
            case 13: bit = I186_INT_BIT_INT1; break;
            case 14: bit = I186_INT_BIT_INT2; break;
            case 15: bit = I186_INT_BIT_INT3; break;
            default: break;
        }
        if (bit >= 0) {
            pcb->inserv &= (uint16_t)~(1U << bit);
        }
    }
}

static void pcb_write_timer_con(i186_timer_t *t, int idx, uint16_t val) {
    bool en = (t->con & TMR_CON_EN) != 0;
    if (val & TMR_CON_INH) {
        en = (val & TMR_CON_EN) != 0;
    }
    uint16_t new_con = val & (uint16_t)~(TMR_CON_INH | TMR_CON_RIU | TMR_CON_EN);
    if (idx == 2) {
        /* Timer 2 does not support ALT, EXT, P, RTG */
        new_con &= (uint16_t)~(TMR_CON_ALT | TMR_CON_EXT | TMR_CON_P | TMR_CON_RTG);
    }
    if (en) new_con |= TMR_CON_EN;
    if (t->use_cmpb && idx < 2) new_con |= TMR_CON_RIU;
    t->con = new_con;
}

static void pcb_write_dma_con(i186_dma_t *d, uint16_t val) {
    bool running = (d->con & DMA_CON_START) != 0;
    if (val & DMA_CON_CHG) {
        running = (val & DMA_CON_START) != 0;
    }
    uint16_t new_con = val & (uint16_t)~(DMA_CON_CHG | DMA_CON_START);
    if (running) new_con |= DMA_CON_START;
    d->con = new_con;
}

uint16_t i186_pcb_read16(i186_pcb_t *pcb, uint8_t off) {
    off &= 0xFEU;
    switch (off) {
        /* Interrupt Controller */
        case 0x22: return pcb->eoi;
        case 0x24: {
            int vec = i186_pcb_irq_ack(pcb);
            pcb->poll = (vec >= 0) ? (uint16_t)(0x8000U | (uint16_t)vec) : 0x0000U;
            return pcb->poll;
        }
        case 0x26: {
            int vec = pcb_select_irq(pcb, NULL, NULL);
            pcb->pollsts = (vec >= 0) ? (uint16_t)(0x8000U | (uint16_t)vec) : 0x0000U;
            return pcb->pollsts;
        }
        case 0x28: return pcb->imask;
        case 0x2A: return pcb->primsk;
        case 0x2C: return pcb->inserv;
        case 0x2E: return pcb->reqst;
        case 0x30: return pcb->insts;
        case 0x32: return pcb->tcucon;
        case 0x34: return pcb->dma0con;
        case 0x36: return pcb->dma1con;
        case 0x38: return pcb->intcon[0];
        case 0x3A: return pcb->intcon[1];
        case 0x3C: return pcb->intcon[2];
        case 0x3E: return pcb->intcon[3];

        /* Timer 0 */
        case 0x50: return pcb->timers[0].cnt;
        case 0x52: return pcb->timers[0].cmpa;
        case 0x54: return pcb->timers[0].cmpb;
        case 0x56: return pcb->timers[0].con;

        /* Timer 1 */
        case 0x58: return pcb->timers[1].cnt;
        case 0x5A: return pcb->timers[1].cmpa;
        case 0x5C: return pcb->timers[1].cmpb;
        case 0x5E: return pcb->timers[1].con;

        /* Timer 2 */
        case 0x60: return pcb->timers[2].cnt;
        case 0x62: return pcb->timers[2].cmpa;
        case 0x64: return pcb->timers[2].cmpb;
        case 0x66: return pcb->timers[2].con;

        /* Chip-Select Unit */
        case 0xA0: return pcb->umcs;
        case 0xA2: return pcb->lmcs;
        case 0xA4: return pcb->pacs;
        case 0xA6: return pcb->mmcs;
        case 0xA8: return pcb->mpcs;

        /* DMA Channel 0 */
        case 0xC0: return pcb->dma[0].srcl;
        case 0xC2: return pcb->dma[0].srch;
        case 0xC4: return pcb->dma[0].dstl;
        case 0xC6: return pcb->dma[0].dsth;
        case 0xC8: return pcb->dma[0].tc;
        case 0xCA: return pcb->dma[0].con;

        /* DMA Channel 1 */
        case 0xD0: return pcb->dma[1].srcl;
        case 0xD2: return pcb->dma[1].srch;
        case 0xD4: return pcb->dma[1].dstl;
        case 0xD6: return pcb->dma[1].dsth;
        case 0xD8: return pcb->dma[1].tc;
        case 0xDA: return pcb->dma[1].con;

        /* Relocation Register */
        case 0xFE: return pcb->relreg;

        default:   return 0x0000U;
    }
}

void i186_pcb_write16(i186_pcb_t *pcb, uint8_t off, uint16_t val) {
    off &= 0xFEU;
    switch (off) {
        /* Interrupt Controller */
        case 0x22: pcb_handle_eoi(pcb, val); break;
        case 0x28:
            pcb->imask = val & 0x00FDU;
            pcb_sync_imask_to_cons(pcb);
            break;
        case 0x2A: pcb->primsk = val & 0x0007U; break;
        case 0x2C: pcb->inserv = val & 0x00FDU; break;
        case 0x2E: pcb->reqst  = val & 0x00FDU; break;
        case 0x30:
            pcb->insts = val & 0x8007U;
            if (pcb->insts & 7U)
                pcb->reqst |= (uint16_t)(1U << I186_INT_BIT_TMR);
            else
                pcb->reqst &= (uint16_t)~(1U << I186_INT_BIT_TMR);
            break;
        case 0x32:
            pcb->tcucon = val & 0x000FU;
            pcb_sync_con_to_imask(pcb, I186_INT_BIT_TMR, pcb->tcucon);
            break;
        case 0x34:
            pcb->dma0con = val & 0x000FU;
            pcb_sync_con_to_imask(pcb, I186_INT_BIT_DMA0, pcb->dma0con);
            break;
        case 0x36:
            pcb->dma1con = val & 0x000FU;
            pcb_sync_con_to_imask(pcb, I186_INT_BIT_DMA1, pcb->dma1con);
            break;
        case 0x38:
            pcb->intcon[0] = val & 0x007FU;
            pcb_sync_con_to_imask(pcb, I186_INT_BIT_INT0, pcb->intcon[0]);
            break;
        case 0x3A:
            pcb->intcon[1] = val & 0x007FU;
            pcb_sync_con_to_imask(pcb, I186_INT_BIT_INT1, pcb->intcon[1]);
            break;
        case 0x3C:
            pcb->intcon[2] = val & 0x001FU;
            pcb_sync_con_to_imask(pcb, I186_INT_BIT_INT2, pcb->intcon[2]);
            break;
        case 0x3E:
            pcb->intcon[3] = val & 0x001FU;
            pcb_sync_con_to_imask(pcb, I186_INT_BIT_INT3, pcb->intcon[3]);
            break;

        /* Timer 0 */
        case 0x50: pcb->timers[0].cnt  = val; break;
        case 0x52: pcb->timers[0].cmpa = val; break;
        case 0x54: pcb->timers[0].cmpb = val; break;
        case 0x56: pcb_write_timer_con(&pcb->timers[0], 0, val); break;

        /* Timer 1 */
        case 0x58: pcb->timers[1].cnt  = val; break;
        case 0x5A: pcb->timers[1].cmpa = val; break;
        case 0x5C: pcb->timers[1].cmpb = val; break;
        case 0x5E: pcb_write_timer_con(&pcb->timers[1], 1, val); break;

        /* Timer 2 */
        case 0x60: pcb->timers[2].cnt  = val; break;
        case 0x62: pcb->timers[2].cmpa = val; break;
        case 0x64: pcb->timers[2].cmpb = val; break;
        case 0x66: pcb_write_timer_con(&pcb->timers[2], 2, val); break;

        /* Chip-Select Unit (preserve exact written values for POST readback) */
        case 0xA0: pcb->umcs = val; break;
        case 0xA2: pcb->lmcs = val; break;
        case 0xA4: pcb->pacs = val; break;
        case 0xA6: pcb->mmcs = val; break;
        case 0xA8: pcb->mpcs = val; break;

        /* DMA Channel 0 */
        case 0xC0: pcb->dma[0].srcl = val; break;
        case 0xC2: pcb->dma[0].srch = val & 0x000FU; break;
        case 0xC4: pcb->dma[0].dstl = val; break;
        case 0xC6: pcb->dma[0].dsth = val & 0x000FU; break;
        case 0xC8: pcb->dma[0].tc   = val; break;
        case 0xCA: pcb_write_dma_con(&pcb->dma[0], val); break;

        /* DMA Channel 1 */
        case 0xD0: pcb->dma[1].srcl = val; break;
        case 0xD2: pcb->dma[1].srch = val & 0x000FU; break;
        case 0xD4: pcb->dma[1].dstl = val; break;
        case 0xD6: pcb->dma[1].dsth = val & 0x000FU; break;
        case 0xD8: pcb->dma[1].tc   = val; break;
        case 0xDA: pcb_write_dma_con(&pcb->dma[1], val); break;

        /* Relocation Register */
        case 0xFE: pcb_update_relreg(pcb, val); break;

        default: break;
    }
}

uint8_t i186_pcb_read8(i186_pcb_t *pcb, uint8_t off) {
    uint16_t w = i186_pcb_read16(pcb, (uint8_t)(off & 0xFEU));
    return (off & 1U) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xFFU);
}

void i186_pcb_write8(i186_pcb_t *pcb, uint8_t off, uint8_t val) {
    uint8_t aligned = (uint8_t)(off & 0xFEU);
    uint16_t w = i186_pcb_read16(pcb, aligned);
    if (off & 1U)
        w = (uint16_t)((w & 0x00FFU) | ((uint16_t)val << 8));
    else
        w = (uint16_t)((w & 0xFF00U) | (uint16_t)val);
    i186_pcb_write16(pcb, aligned, w);
}

static uint32_t pcb_step_timer(i186_pcb_t *pcb, int idx, uint32_t ticks) {
    i186_timer_t *t = &pcb->timers[idx];
    if (!(t->con & TMR_CON_EN) || ticks == 0) return 0;

    uint32_t matches = 0;
    while (ticks > 0 && (t->con & TMR_CON_EN)) {
        uint16_t cmp = (idx < 2 && (t->con & TMR_CON_ALT) && t->use_cmpb)
            ? t->cmpb : t->cmpa;

        /* Compute ticks needed to hit cmp (cmp == 0 means 65536 ticks from 0) */
        uint32_t dist = (uint16_t)(cmp - t->cnt);
        if (dist == 0) dist = 65536U;

        if (ticks < dist) {
            t->cnt = (uint16_t)(t->cnt + ticks);
            ticks = 0;
        } else {
            ticks -= dist;
            t->cnt = 0;
            matches++;
            t->con |= TMR_CON_MC;

            if (idx < 2 && (t->con & TMR_CON_ALT)) {
                t->use_cmpb = !t->use_cmpb;
                if (t->use_cmpb)
                    t->con |= TMR_CON_RIU;
                else
                    t->con &= (uint16_t)~TMR_CON_RIU;

                /* In ALT mode with CONT=0, stop after CMPB match (back to CMPA) */
                if (!t->use_cmpb && !(t->con & TMR_CON_CONT)) {
                    t->con &= (uint16_t)~TMR_CON_EN;
                }
            } else {
                if (!(t->con & TMR_CON_CONT)) {
                    t->con &= (uint16_t)~TMR_CON_EN;
                }
            }

            if (t->con & TMR_CON_INT) {
                t->irq_pending = true;
                pcb->insts |= (uint16_t)(1U << idx);
                pcb->reqst |= (uint16_t)(1U << I186_INT_BIT_TMR);
            }
        }
    }
    return matches;
}

static void pcb_step_dma_ch(i186_pcb_t *pcb, int ch, bool t2_drq) {
    i186_dma_t *d = &pcb->dma[ch];
    if (!(d->con & DMA_CON_START)) return;

    uint16_t syn = (d->con & DMA_CON_SYN_M) >> 6;
    bool drq_ok = (syn == 0) || d->drq || ((d->con & DMA_CON_TDRQ) && t2_drq);
    if (!drq_ok) return;

    bool is_word = (d->con & DMA_CON_BW) != 0;
    uint32_t step = is_word ? 2U : 1U;
    uint32_t src = (((uint32_t)(d->srch & 0x0FU) << 16) | d->srcl) & 0xFFFFFU;
    uint32_t dst = (((uint32_t)(d->dsth & 0x0FU) << 16) | d->dstl) & 0xFFFFFU;

    /* Perform 1 transfer per step (or up to a small burst for unsync) */
    int max_xfers = (syn == 0) ? 16 : 1;
    for (int n = 0; n < max_xfers && (d->con & DMA_CON_START); n++) {
        uint16_t data = 0;
        if (is_word) {
            if (d->con & DMA_CON_SMEM) {
                if (pcb->mem_read16) data = pcb->mem_read16(pcb->bus_ctx, src);
            } else {
                if (pcb->io_read16) data = pcb->io_read16(pcb->bus_ctx, (uint16_t)(src & 0xFFFFU));
            }
            if (d->con & DMA_CON_DMEM) {
                if (pcb->mem_write16) pcb->mem_write16(pcb->bus_ctx, dst, data);
            } else {
                if (pcb->io_write16) pcb->io_write16(pcb->bus_ctx, (uint16_t)(dst & 0xFFFFU), data);
            }
        } else {
            uint8_t b = 0;
            if (d->con & DMA_CON_SMEM) {
                if (pcb->mem_read8) b = pcb->mem_read8(pcb->bus_ctx, src);
            } else {
                if (pcb->io_read8) b = pcb->io_read8(pcb->bus_ctx, (uint16_t)(src & 0xFFFFU));
            }
            if (d->con & DMA_CON_DMEM) {
                if (pcb->mem_write8) pcb->mem_write8(pcb->bus_ctx, dst, b);
            } else {
                if (pcb->io_write8) pcb->io_write8(pcb->bus_ctx, (uint16_t)(dst & 0xFFFFU), b);
            }
        }

        /* Update source pointer */
        bool sinc = (d->con & DMA_CON_SINC) != 0;
        bool sdec = (d->con & DMA_CON_SDEC) != 0;
        if (sinc && !sdec)      src = (src + step) & 0xFFFFFU;
        else if (sdec && !sinc) src = (src - step) & 0xFFFFFU;

        /* Update destination pointer */
        bool dinc = (d->con & DMA_CON_DINC) != 0;
        bool ddec = (d->con & DMA_CON_DDEC) != 0;
        if (dinc && !ddec)      dst = (dst + step) & 0xFFFFFU;
        else if (ddec && !dinc) dst = (dst - step) & 0xFFFFFU;

        d->srcl = (uint16_t)(src & 0xFFFFU);
        d->srch = (uint16_t)((src >> 16) & 0x0FU);
        d->dstl = (uint16_t)(dst & 0xFFFFU);
        d->dsth = (uint16_t)((dst >> 16) & 0x0FU);
        d->xfer_count++;

        d->tc--;
        if (d->tc == 0) {
            /* Stop on TC if TC bit is set (bit 9 in 80186 silicon; bit 3 also accepted) */
            if (d->con & (DMA_CON_TC | 0x0008U)) {
                d->con &= (uint16_t)~DMA_CON_START;
            }
            if (d->con & DMA_CON_INT) {
                d->irq_pending = true;
                uint8_t bit = (ch == 0) ? I186_INT_BIT_DMA0 : I186_INT_BIT_DMA1;
                pcb->reqst |= (uint16_t)(1U << bit);
            }
        }
    }
}

void i186_pcb_step(i186_pcb_t *pcb, int cycles) {
    if (cycles <= 0) return;

    /* Timer 2 clocks at CPU_cycles / 4 and can prescale Timer 0 and Timer 1 */
    uint32_t t2_acc = pcb->timers[2].prescale_acc + (uint32_t)cycles;
    uint32_t t2_ticks = t2_acc >> 2;
    pcb->timers[2].prescale_acc = t2_acc & 3U;
    uint32_t t2_matches = pcb_step_timer(pcb, 2, t2_ticks);

    /* Timers 0 and 1 */
    for (int i = 0; i < 2; i++) {
        i186_timer_t *t = &pcb->timers[i];
        if (t->con & TMR_CON_P) {
            if (t2_matches > 0) {
                pcb_step_timer(pcb, i, t2_matches);
            }
        } else if (!(t->con & TMR_CON_EXT)) {
            uint32_t acc = t->prescale_acc + (uint32_t)cycles;
            uint32_t ticks = acc >> 2;
            t->prescale_acc = acc & 3U;
            if (ticks > 0) {
                pcb_step_timer(pcb, i, ticks);
            }
        }
    }

    /* DMA channels */
    bool t2_drq = (t2_matches > 0);
    pcb_step_dma_ch(pcb, 0, t2_drq);
    pcb_step_dma_ch(pcb, 1, t2_drq);
}

void i186_pcb_set_drq(i186_pcb_t *pcb, int ch, bool active) {
    if (ch >= 0 && ch < 2) {
        pcb->dma[ch].drq = active;
    }
}

void i186_pcb_raise_ext_int(i186_pcb_t *pcb, int ext_idx) {
    if (ext_idx >= 0 && ext_idx < 4) {
        pcb->reqst |= (uint16_t)(1U << (I186_INT_BIT_INT0 + ext_idx));
    }
}
