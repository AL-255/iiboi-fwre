#ifndef TEK11801_EMU_COMMON_H
#define TEK11801_EMU_COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* Log verbosity levels */
typedef enum {
    EMU_LOG_ERROR = 0,
    EMU_LOG_WARN  = 1,
    EMU_LOG_INFO  = 2,
    EMU_LOG_DEBUG = 3,
    EMU_LOG_TRACE = 4
} emu_log_level_t;

extern emu_log_level_t g_emu_log_level;

#define EMU_LOG(lvl, tag, fmt, ...)                                      \
    do {                                                                 \
        if ((lvl) <= g_emu_log_level) {                                  \
            fprintf(stderr, "[%s] " fmt "\n", (tag), ##__VA_ARGS__);     \
        }                                                                \
    } while (0)

#define EMU_ERR(tag, fmt, ...)   EMU_LOG(EMU_LOG_ERROR, tag, fmt, ##__VA_ARGS__)
#define EMU_WARN(tag, fmt, ...)  EMU_LOG(EMU_LOG_WARN,  tag, fmt, ##__VA_ARGS__)
#define EMU_INFO(tag, fmt, ...)  EMU_LOG(EMU_LOG_INFO,  tag, fmt, ##__VA_ARGS__)
#define EMU_DBG(tag, fmt, ...)   EMU_LOG(EMU_LOG_DEBUG, tag, fmt, ##__VA_ARGS__)

/* Helper: load binary ROM image into dst buffer of exact or max size */
static inline int emu_load_bin(const char *path, uint8_t *dst, size_t max_len, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        EMU_ERR("ROM", "Failed to open '%s'", path);
        return -1;
    }
    size_t n = fread(dst, 1, max_len, f);
    fclose(f);
    if (out_len) *out_len = n;
    return (n > 0) ? 0 : -1;
}

#endif /* TEK11801_EMU_COMMON_H */
