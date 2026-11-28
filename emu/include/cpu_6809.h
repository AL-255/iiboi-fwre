#ifndef TEK11801_CPU_6809_H
#define TEK11801_CPU_6809_H

#include <stdint.h>
#include <stdbool.h>

/* ============================================================================
 * Motorola MC6809 CPU Core (for Tektronix 11801 ACQM Board A25)
 * ============================================================================ */

/* Condition Code (CC) register bits */
#define M6809_CC_C  0x01U   /* Carry */
#define M6809_CC_V  0x02U   /* Overflow */
#define M6809_CC_Z  0x04U   /* Zero */
#define M6809_CC_N  0x08U   /* Negative */
#define M6809_CC_I  0x10U   /* IRQ mask (1 = masked) */
#define M6809_CC_H  0x20U   /* Half-carry */
#define M6809_CC_F  0x40U   /* FIRQ mask (1 = masked) */
#define M6809_CC_E  0x80U   /* Entire state saved */

typedef uint8_t (*m6809_read8_fn)(void *ctx, uint16_t addr);
typedef void    (*m6809_write8_fn)(void *ctx, uint16_t addr, uint8_t val);

typedef struct {
    uint8_t  a;
    uint8_t  b;
    uint8_t  dp;
    uint8_t  cc;
    uint16_t x;
    uint16_t y;
    uint16_t u;
    uint16_t s;
    uint16_t pc;

    bool     irq_line;
    bool     firq_line;
    bool     nmi_pending;
    bool     nmi_armed;   /* Armed after first write to S */
    bool     sync_wait;
    bool     cwai_wait;
    bool     halted;
    bool     trace;

    uint64_t cycles;
    uint64_t insn_count;
    uint64_t irq_count;
    uint64_t firq_count;
    uint64_t undef_op_count;

    void            *bus_ctx;
    m6809_read8_fn   mem_read8;
    m6809_write8_fn  mem_write8;
} m6809_cpu_t;

void m6809_init(m6809_cpu_t *cpu);
void m6809_reset(m6809_cpu_t *cpu);
int  m6809_step(m6809_cpu_t *cpu); /* executes 1 instruction, returns cycles */
void m6809_set_irq(m6809_cpu_t *cpu, bool active);
void m6809_set_firq(m6809_cpu_t *cpu, bool active);
void m6809_trigger_nmi(m6809_cpu_t *cpu);

#endif /* TEK11801_CPU_6809_H */
