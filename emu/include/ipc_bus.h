#ifndef TEK11801_IPC_BUS_H
#define TEK11801_IPC_BUS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* ============================================================================
 * Inter-Processor Communication (IPC) Bus
 * Connects EXP (80286) <-> DSY (80186), TBC (80186), and ACQM (6809)
 * ============================================================================ */

#define IPC_FIFO_CAP 1024

typedef struct {
    uint16_t data[IPC_FIFO_CAP];
    uint32_t head;
    uint32_t tail;
    uint32_t count;
    uint64_t total_pushed;
} ipc_fifo16_t;

typedef struct {
    /* EXP <-> DSY IBCS link */
    ipc_fifo16_t exp_to_dsy;
    ipc_fifo16_t dsy_to_exp;
    bool         dsy_irq_to_exp;
    bool         exp_irq_to_dsy;

    /* EXP <-> TBC IBCS link (tbc_to_exp_addr carries 9-bit word offset for A15 MMU RAG) */
    ipc_fifo16_t exp_to_tbc;
    ipc_fifo16_t tbc_to_exp;
    ipc_fifo16_t tbc_to_exp_addr;
    bool         tbc_irq_to_exp;
    bool         exp_irq_to_tbc;
    bool         exp_gpsig_to_tbc; /* EXP port 0x0000 bit 5 (GPSIG) strobe -> TBC INT3 */

    /* EXP <-> ACQM dual-port shared RAM / IRQ link */
    uint8_t     *acqm_dpram;      /* Points to ACQM 24 KiB RAM (mailbox at 0x2BA2..0x2C47) */
    bool         acqm_irq_to_exp;
    bool         exp_irq_to_acqm;

    /* Statistics */
    uint64_t     dsy_packets_to_dsy;
    uint64_t     dsy_packets_to_exp;
    uint64_t     tbc_packets_to_tbc;
    uint64_t     tbc_packets_to_exp;
    uint64_t     acqm_irqs_to_exp;
    uint64_t     acqm_irqs_to_acqm;
} ipc_bus_t;

void     ipc_bus_init(ipc_bus_t *bus);
void     ipc_fifo_clear(ipc_fifo16_t *f);
bool     ipc_fifo_push(ipc_fifo16_t *f, uint16_t val);
bool     ipc_fifo_pop(ipc_fifo16_t *f, uint16_t *out);
uint32_t ipc_fifo_count(const ipc_fifo16_t *f);

#endif /* TEK11801_IPC_BUS_H */
