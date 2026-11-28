#include "ipc_bus.h"
#include "emu_common.h"
#include <string.h>

emu_log_level_t g_emu_log_level = EMU_LOG_INFO;

void ipc_bus_init(ipc_bus_t *bus) {
    memset(bus, 0, sizeof(*bus));
}

void ipc_fifo_clear(ipc_fifo16_t *f) {
    f->head = 0;
    f->tail = 0;
    f->count = 0;
}

bool ipc_fifo_push(ipc_fifo16_t *f, uint16_t val) {
    if (f->count >= IPC_FIFO_CAP) {
        return false;
    }
    f->data[f->tail] = val;
    f->tail = (f->tail + 1) % IPC_FIFO_CAP;
    f->count++;
    f->total_pushed++;
    return true;
}

bool ipc_fifo_pop(ipc_fifo16_t *f, uint16_t *out) {
    if (f->count == 0) {
        return false;
    }
    if (out) {
        *out = f->data[f->head];
    }
    f->head = (f->head + 1) % IPC_FIFO_CAP;
    f->count--;
    return true;
}

uint32_t ipc_fifo_count(const ipc_fifo16_t *f) {
    return f->count;
}
