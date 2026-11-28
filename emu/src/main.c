#include "machine.h"
#include "video_out.h"
#include "emu_common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void rs232_stdout_cb(void *ctx, uint8_t ch) {
    (void)ctx;
    fputc((int)ch, stdout);
    fflush(stdout);
}

static void print_usage(const char *prog) {
    fprintf(stderr,
        "Tektronix 11801 Multi-Processor Emulator\n"
        "Usage: %s [options]\n"
        "Options:\n"
        "  --fw-dir <dir>       Firmware directory (default: ../firmware)\n"
        "  --boards <list>      Comma-separated: all,exp,dsy,tbc,acqm (default: all)\n"
        "  --cycles <N>         Total x86 cycles to execute (default: 50000000)\n"
        "  --dump-ppm <file>    Dump DSY framebuffer to PPM image on exit\n"
        "  --sdl                Open interactive SDL2 window (if built with SDL2)\n"
        "  --scale <N>          SDL2 window integer scale (default: 1)\n"
        "  --rs232-cmd <str>    Queue ASCII command string into EXP RS-232 RX\n"
        "  --acqm-bypass        Set ACQM bypass-exec-handshake jumper (bit 0)\n"
        "  --exp-bypass         Set EXP POST bypass jumper (port 0x3900 = 0x00)\n"
        "  --trace              Enable verbose CPU instruction trace\n"
        "  --quiet              Suppress info logs\n"
        "  --help               Show this help\n",
        prog);
}

static uint32_t parse_boards(const char *s) {
    if (strcmp(s, "all") == 0) return TEK_BOARD_ALL;
    uint32_t mask = 0;
    if (strstr(s, "exp"))  mask |= TEK_BOARD_EXP;
    if (strstr(s, "dsy"))  mask |= TEK_BOARD_DSY;
    if (strstr(s, "tbc"))  mask |= TEK_BOARD_TBC;
    if (strstr(s, "acqm")) mask |= TEK_BOARD_ACQM;
    return mask ? mask : TEK_BOARD_ALL;
}

int main(int argc, char **argv) {
    const char *fw_dir = "../firmware";
    const char *ppm_path = NULL;
    const char *rs232_cmd = NULL;
    uint32_t boards = TEK_BOARD_ALL;
    uint64_t total_cycles = 50000000ULL;
    bool use_sdl = false;
    bool trace = false;
    bool acqm_bypass = false;
    bool exp_bypass = false;
    int sdl_scale = 1;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--fw-dir") == 0 && i + 1 < argc) {
            fw_dir = argv[++i];
        } else if (strcmp(argv[i], "--boards") == 0 && i + 1 < argc) {
            boards = parse_boards(argv[++i]);
        } else if (strcmp(argv[i], "--cycles") == 0 && i + 1 < argc) {
            total_cycles = strtoull(argv[++i], NULL, 0);
        } else if (strcmp(argv[i], "--dump-ppm") == 0 && i + 1 < argc) {
            ppm_path = argv[++i];
        } else if (strcmp(argv[i], "--rs232-cmd") == 0 && i + 1 < argc) {
            rs232_cmd = argv[++i];
        } else if (strcmp(argv[i], "--sdl") == 0) {
            use_sdl = true;
        } else if (strcmp(argv[i], "--scale") == 0 && i + 1 < argc) {
            sdl_scale = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--acqm-bypass") == 0) {
            acqm_bypass = true;
        } else if (strcmp(argv[i], "--exp-bypass") == 0) {
            exp_bypass = true;
        } else if (strcmp(argv[i], "--trace") == 0) {
            trace = true;
        } else if (strcmp(argv[i], "--quiet") == 0) {
            g_emu_log_level = EMU_LOG_WARN;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    if (!m) return 1;

    tek11801_init(m, boards);
    if (tek11801_load_firmware(m, fw_dir) != 0) {
        fprintf(stderr, "Failed to load firmware from '%s'\n", fw_dir);
        free(m);
        return 1;
    }

    m->exp.rs232_tx_cb = rs232_stdout_cb;
    if (acqm_bypass) {
        m->acqm.jumpers &= (uint8_t)~0x01U; /* active-low bit 0 = bypass handshake */
    }
    if (exp_bypass) {
        m->exp.diag_jumpers = 0x00U; /* bits[1:0] = 0 -> bypass POST to VRTX/86 */
    }

    tek11801_reset(m);
    if (exp_bypass) {
        m->exp.diag_jumpers = 0x00U;
    }

    if (trace) {
        m->exp.cpu.trace = true;
        m->dsy.cpu.trace = true;
        m->tbc.cpu.trace = true;
        m->acqm.cpu.trace = true;
    }

    if (rs232_cmd) {
        for (const char *p = rs232_cmd; *p; p++) {
            board_exp_rs232_rx(&m->exp, (uint8_t)*p);
        }
        board_exp_rs232_rx(&m->exp, '\r');
    }

    video_sdl_t *sdl = NULL;
    if (use_sdl) {
        sdl = video_sdl_create("Tektronix 11801 Digital Sampling Oscilloscope", sdl_scale);
    }

    const int slice = 4000;
    uint64_t ran = 0;
    uint64_t next_frame = 200000;

    while (use_sdl ? !video_sdl_poll_quit(sdl) : (ran < total_cycles)) {
        tek11801_step_slice(m, slice);
        ran += (uint64_t)slice;

        if (sdl && ran >= next_frame) {
            video_sdl_present(sdl, &m->dsy);
            next_frame = ran + 200000;
        }
    }

    if (ppm_path && (boards & TEK_BOARD_DSY)) {
        video_dump_ppm(&m->dsy, ppm_path);
    }

    tek11801_print_status(m);

    if (sdl) video_sdl_destroy(sdl);
    free(m);
    return 0;
}
