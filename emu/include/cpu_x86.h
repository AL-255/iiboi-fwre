#ifndef TEK11801_CPU_X86_H
#define TEK11801_CPU_X86_H

#include <stdint.h>
#include <stdbool.h>

/* ============================================================================
 * Intel 80186 / 80286 (Real Mode) + Intel 80287 FPU CPU Core
 * ============================================================================ */

typedef enum {
    X86_MODEL_80186 = 0,
    X86_MODEL_80286 = 1
} x86_model_t;

/* x86 FLAGS bits */
#define X86_FLAG_CF  0x0001U
#define X86_FLAG_PF  0x0004U
#define X86_FLAG_AF  0x0010U
#define X86_FLAG_ZF  0x0040U
#define X86_FLAG_SF  0x0080U
#define X86_FLAG_TF  0x0100U
#define X86_FLAG_IF  0x0200U
#define X86_FLAG_DF  0x0400U
#define X86_FLAG_OF  0x0800U

/* Register indices (standard Intel encoding) */
enum {
    X86_REG_AX = 0, X86_REG_CX = 1, X86_REG_DX = 2, X86_REG_BX = 3,
    X86_REG_SP = 4, X86_REG_BP = 5, X86_REG_SI = 6, X86_REG_DI = 7
};

enum {
    X86_SEG_ES = 0, X86_SEG_CS = 1, X86_SEG_SS = 2, X86_SEG_DS = 3
};

/* Intel 80287 FPU state */
typedef struct {
    bool     present;
    double   st[8];      /* Physical FP register stack */
    uint16_t cw;         /* Control Word (reset: 0x037F) */
    uint16_t sw;         /* Status Word (bits 13:11 = TOP) */
    uint16_t tw;         /* Tag Word (reset: 0xFFFF = all empty) */
    uint32_t fip;        /* Last FPU instruction physical address */
    uint32_t fdp;        /* Last FPU data operand physical address */
    uint16_t fop;        /* Last FPU opcode */
    uint64_t op_count;   /* Total FPU instructions executed */
} x87_fpu_t;

typedef struct x86_cpu x86_cpu_t;

typedef uint8_t  (*x86_mem_read8_fn)(void *ctx, uint32_t addr);
typedef void     (*x86_mem_write8_fn)(void *ctx, uint32_t addr, uint8_t val);
typedef uint16_t (*x86_mem_read16_fn)(void *ctx, uint32_t addr);
typedef void     (*x86_mem_write16_fn)(void *ctx, uint32_t addr, uint16_t val);
typedef uint8_t  (*x86_io_read8_fn)(void *ctx, uint16_t port);
typedef void     (*x86_io_write8_fn)(void *ctx, uint16_t port, uint8_t val);
typedef uint16_t (*x86_io_read16_fn)(void *ctx, uint16_t port);
typedef void     (*x86_io_write16_fn)(void *ctx, uint16_t port, uint16_t val);
typedef int      (*x86_irq_ack_fn)(void *ctx); /* returns vector 0..255 or -1 if none */

struct x86_cpu {
    x86_model_t model;
    uint16_t    regs[8];     /* AX, CX, DX, BX, SP, BP, SI, DI */
    uint16_t    sregs[4];    /* ES, CS, SS, DS */
    uint16_t    ip;
    uint16_t    flags;
    uint16_t    msw;         /* 80286 Machine Status Word (real mode) */

    x87_fpu_t   fpu;

    bool        halted;
    bool        inhibit_irq; /* Suppress IRQ for 1 instruction after STI/MOV SS */
    bool        nmi_pending;
    bool        trace;
    const char *name;

    uint64_t    cycles;
    uint64_t    insn_count;
    uint64_t    irq_count;
    uint64_t    undef_op_count;
    uint32_t    last_undef_pc;
    uint8_t     last_undef_op;

    /* Bus callbacks */
    void               *bus_ctx;
    x86_mem_read8_fn    mem_read8;
    x86_mem_write8_fn   mem_write8;
    x86_mem_read16_fn   mem_read16;
    x86_mem_write16_fn  mem_write16;
    x86_io_read8_fn     io_read8;
    x86_io_write8_fn    io_write8;
    x86_io_read16_fn    io_read16;
    x86_io_write16_fn   io_write16;
    x86_irq_ack_fn      irq_ack;
};

void x86_init(x86_cpu_t *cpu, x86_model_t model, bool has_fpu, const char *name);
void x86_reset(x86_cpu_t *cpu);
int  x86_step(x86_cpu_t *cpu); /* executes 1 instruction, returns cycles consumed */
void x86_trigger_nmi(x86_cpu_t *cpu);
void x86_raise_int(x86_cpu_t *cpu, uint8_t vec);

/* ============================================================================
 * Intel 80186 Integrated Peripheral Control Block (PCB)
 * Covers: RELREG, Chip-Select Unit, 3 Timers, 2 DMA Channels, Internal PIC
 * ============================================================================ */

typedef struct {
    uint16_t cnt;
    uint16_t cmpa;
    uint16_t cmpb;
    uint16_t con;
    uint32_t prescale_acc;
    bool     use_cmpb;
    bool     irq_pending;
} i186_timer_t;

typedef struct {
    uint16_t srcl;
    uint16_t srch;
    uint16_t dstl;
    uint16_t dsth;
    uint16_t tc;
    uint16_t con;
    bool     drq;
    bool     irq_pending;
    uint64_t xfer_count;
} i186_dma_t;

/* 80186 Internal Interrupt Sources (bit indices for IMASK / REQST / INSERV) */
#define I186_INT_BIT_TMR   0  /* Timers 0/1/2 (vectors 8, 18, 19) */
#define I186_INT_BIT_DMA0  2  /* DMA0 (vector 10) */
#define I186_INT_BIT_DMA1  3  /* DMA1 (vector 11) */
#define I186_INT_BIT_INT0  4  /* External INT0 (vector 12) */
#define I186_INT_BIT_INT1  5  /* External INT1 (vector 13) */
#define I186_INT_BIT_INT2  6  /* External INT2 (vector 14) */
#define I186_INT_BIT_INT3  7  /* External INT3 (vector 15) */

typedef struct {
    /* Relocation register (offset 0xFE) */
    uint16_t relreg;
    bool     mem_mapped;     /* true if RELREG bit 12 (M/IO) == 1 */
    uint32_t base_addr;      /* I/O or physical memory base (256-byte aligned) */

    /* Chip-Select Unit (0xA0..0xA8) */
    uint16_t umcs;
    uint16_t lmcs;
    uint16_t pacs;
    uint16_t mmcs;
    uint16_t mpcs;

    /* Interrupt Controller (0x22..0x3E) */
    uint16_t eoi;
    uint16_t poll;
    uint16_t pollsts;
    uint16_t imask;
    uint16_t primsk;
    uint16_t inserv;
    uint16_t reqst;
    uint16_t insts;          /* Timer 0/1/2 individual pending bits [2:0] */
    uint16_t tcucon;
    uint16_t dma0con;
    uint16_t dma1con;
    uint16_t intcon[4];      /* INT0..INT3 control regs */

    /* Timers 0, 1, 2 (0x50..0x66) */
    i186_timer_t timers[3];

    /* DMA Channels 0, 1 (0xC0..0xDA) */
    i186_dma_t   dma[2];

    /* Bus callbacks for DMA memory/IO transfers */
    void               *bus_ctx;
    x86_mem_read8_fn    mem_read8;
    x86_mem_write8_fn   mem_write8;
    x86_mem_read16_fn   mem_read16;
    x86_mem_write16_fn  mem_write16;
    x86_io_read8_fn     io_read8;
    x86_io_write8_fn    io_write8;
    x86_io_read16_fn    io_read16;
    x86_io_write16_fn   io_write16;
} i186_pcb_t;

void     i186_pcb_init(i186_pcb_t *pcb);
void     i186_pcb_reset(i186_pcb_t *pcb);
bool     i186_pcb_match_io(const i186_pcb_t *pcb, uint16_t port, uint8_t *out_off);
bool     i186_pcb_match_mem(const i186_pcb_t *pcb, uint32_t addr, uint8_t *out_off);
uint16_t i186_pcb_read16(i186_pcb_t *pcb, uint8_t off);
void     i186_pcb_write16(i186_pcb_t *pcb, uint8_t off, uint16_t val);
uint8_t  i186_pcb_read8(i186_pcb_t *pcb, uint8_t off);
void     i186_pcb_write8(i186_pcb_t *pcb, uint8_t off, uint8_t val);
void     i186_pcb_step(i186_pcb_t *pcb, int cycles);
void     i186_pcb_set_drq(i186_pcb_t *pcb, int ch, bool active);
void     i186_pcb_raise_ext_int(i186_pcb_t *pcb, int ext_idx); /* ext_idx 0..3 -> INT0..INT3 */
int      i186_pcb_irq_ack(i186_pcb_t *pcb); /* returns vector or -1 */

#endif /* TEK11801_CPU_X86_H */
