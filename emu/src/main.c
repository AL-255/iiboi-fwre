#include "machine.h"
#include "video_out.h"
#include "front_panel.h"
#include "emu_common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef HAVE_SDL2
#include <SDL.h>
#endif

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
        "  --fw-dir <dir>       Firmware directory (default: auto firmware or ../firmware)\n"
        "  --heads-dir <dir>    Sampling head EEPROM directory (default: auto raw/heads or ../raw/heads)\n"
        "  --head <bay>:<model> Insert sampling head in bay 1..4 (e.g. --head 1:SD-24)\n"
        "  --boards <list>      Comma-separated: all,exp,dsy,tbc,acqm (default: all)\n"
        "  --cycles <N>         Total x86 cycles to execute (default: 50000000)\n"
        "  --dump-ppm <file>    Dump native 560x704 DSY CRT framebuffer to PPM on exit\n"
        "  --panel-dump <file>  Dump full 1360x860 front-panel + live CRT PPM (headless)\n"
        "  --gui, --sdl         Open interactive Tektronix 11801 SDL2 front-panel GUI\n"
        "  --scale <N>          SDL2 window integer scale (default: 1)\n"
        "  --fast               Start GUI in unthrottled Fast Mode (full host CPU speed)\n"
        "  --mute               Mute audible EXP 0x3800 beeper audio in GUI mode\n"
        "  --rs232-cmd <str>    Queue ASCII command string into EXP RS-232 RX\n"
        "  --acqm-bypass        Set ACQM bypass-exec-handshake jumper (bit 0)\n"
        "  --exp-bypass         Set EXP POST bypass jumper (0x3900 = 0x00, optional)\n"
        "  --full-post          Keep EXP hardware POST/Self-Test jumpers removed (0x3900 = 0x7F, default)\n"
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

static bool probe_file_exists(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    fclose(f);
    return true;
}

static const char *default_fw_dir(void) {
    if (probe_file_exists("firmware/exp_bank0_80286.bin")) return "firmware";
    return "../firmware";
}

static const char *default_heads_dir(void) {
    if (probe_file_exists("raw/heads/SD-24.bin")) return "raw/heads";
    if (probe_file_exists("raw/heads/sd-24.bin")) return "raw/heads";
    if (probe_file_exists("firmware/exp_bank0_80286.bin")) return "raw/heads";
    return "../raw/heads";
}

int main(int argc, char **argv) {
    const char *fw_dir = default_fw_dir();
    const char *heads_dir = default_heads_dir();
    const char *ppm_path = NULL;
    const char *panel_dump_path = NULL;
    const char *rs232_cmd = NULL;
    head_model_t init_heads[4] = { HEAD_NONE, HEAD_NONE, HEAD_NONE, HEAD_NONE };
    uint32_t boards = TEK_BOARD_ALL;
    uint64_t total_cycles = 50000000ULL;
    bool use_gui = false;
    bool fast_mode = false;
    bool muted = false;
    bool trace = false;
    bool acqm_bypass = false;
    bool exp_bypass = false;
    bool full_post = false;
    int sdl_scale = 1;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--fw-dir") == 0 && i + 1 < argc) {
            fw_dir = argv[++i];
        } else if (strcmp(argv[i], "--heads-dir") == 0 && i + 1 < argc) {
            heads_dir = argv[++i];
        } else if (strcmp(argv[i], "--head") == 0 && i + 1 < argc) {
            const char *spec = argv[++i];
            const char *colon = strchr(spec, ':');
            if (!colon || colon == spec) {
                fprintf(stderr, "Invalid --head spec '%s' (expected <1..4>:<model>, e.g. 1:SD-24)\n", spec);
                return 1;
            }
            int bay = atoi(spec);
            if (bay < 1 || bay > 4) {
                fprintf(stderr, "Invalid --head bay %d (must be 1..4)\n", bay);
                return 1;
            }
            init_heads[bay - 1] = head_model_parse(colon + 1);
        } else if (strcmp(argv[i], "--boards") == 0 && i + 1 < argc) {
            boards = parse_boards(argv[++i]);
        } else if (strcmp(argv[i], "--cycles") == 0 && i + 1 < argc) {
            total_cycles = strtoull(argv[++i], NULL, 0);
        } else if (strcmp(argv[i], "--dump-ppm") == 0 && i + 1 < argc) {
            ppm_path = argv[++i];
        } else if (strcmp(argv[i], "--panel-dump") == 0 && i + 1 < argc) {
            panel_dump_path = argv[++i];
        } else if (strcmp(argv[i], "--rs232-cmd") == 0 && i + 1 < argc) {
            rs232_cmd = argv[++i];
        } else if (strcmp(argv[i], "--gui") == 0 || strcmp(argv[i], "--sdl") == 0) {
            use_gui = true;
        } else if (strcmp(argv[i], "--scale") == 0 && i + 1 < argc) {
            sdl_scale = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--fast") == 0) {
            fast_mode = true;
        } else if (strcmp(argv[i], "--mute") == 0) {
            muted = true;
        } else if (strcmp(argv[i], "--acqm-bypass") == 0) {
            acqm_bypass = true;
        } else if (strcmp(argv[i], "--exp-bypass") == 0) {
            exp_bypass = true;
        } else if (strcmp(argv[i], "--full-post") == 0) {
            full_post = true;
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

    if (full_post) {
        exp_bypass = false;
    }

    tek11801_t *m = (tek11801_t *)calloc(1, sizeof(*m));
    if (!m) return 1;

    tek11801_init(m, boards);
    tek11801_set_heads_dir(m, heads_dir);
    if (tek11801_load_firmware(m, fw_dir) != 0) {
        fprintf(stderr, "Failed to load firmware from '%s'\n", fw_dir);
        free(m);
        return 1;
    }

    for (int b = 0; b < 4; b++) {
        if (init_heads[b] != HEAD_NONE) {
            if (tek11801_insert_head(m, b, init_heads[b]) != 0) {
                fprintf(stderr, "Failed to insert %s in bay %d from '%s'\n",
                        head_model_name(init_heads[b]), b + 1, heads_dir);
                free(m);
                return 1;
            }
        }
    }

    m->exp.rs232_tx_cb = rs232_stdout_cb;
    if (acqm_bypass) {
        m->acqm.jumpers &= (uint8_t)~0x01U; /* active-low bit 0 = bypass handshake */
    }
    if (exp_bypass) {
        m->exp.diag_jumpers = 0x00U; /* bits[1:0] = 0 -> bypass POST to VRTX/86 */
    }

    tek11801_reset(m);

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

    front_panel_state_t fp;
    front_panel_init(&fp);
    fp.fast_mode = fast_mode;
    fp.muted = muted;
    front_panel_set_scale(&fp, sdl_scale);

    front_panel_sdl_t *sdl = NULL;
    if (use_gui) {
        sdl = front_panel_sdl_create("Tektronix 11801 Digital Sampling Oscilloscope", fp.ui_scale);
        if (!sdl) {
            use_gui = false;
        }
    }

    const int slice = 4000;
    uint64_t ran = 0;

    if (use_gui) {
        /* Interactive GUI loop:
         *  - Normal mode (!fp.fast_mode): paced to ~60 Hz (~133,333 cycles/frame = ~8 MHz real-time)
         *    with SDL_Delay() throttling so hardware runs at realistic wall-clock speed.
         *  - Fast mode (fp.fast_mode): disables throttling (no SDL_Delay) and runs continuous CPU
         *    slices at 100% host speed for up to ~16 ms between CRT redraws & event polls.
         */
        while (!front_panel_sdl_poll(sdl, &fp, m)) {
#ifdef HAVE_SDL2
            uint32_t frame_start = SDL_GetTicks();
            if (fp.fast_mode) {
                /* Unthrottled full-speed execution: run slices continuously for ~16 ms per redraw */
                do {
                    tek11801_step_slice(m, slice);
                    ran += (uint64_t)slice;
                } while ((SDL_GetTicks() - frame_start) < 16U);
            } else {
                /* Realistic ~8 MHz hardware pacing (~133,333 cycles per 16.67 ms frame) */
                const uint64_t frame_budget = 136000ULL;
                uint64_t done = 0;
                while (done < frame_budget) {
                    tek11801_step_slice(m, slice);
                    done += (uint64_t)slice;
                    ran  += (uint64_t)slice;
                }
            }
            front_panel_sdl_present(sdl, &fp, m);
            if (!fp.fast_mode) {
                uint32_t elapsed = SDL_GetTicks() - frame_start;
                if (elapsed < 16U) {
                    SDL_Delay(16U - elapsed);
                }
            }
#else
            tek11801_step_slice(m, slice);
            ran += (uint64_t)slice;
#endif
        }
    } else {
        while (ran < total_cycles) {
            tek11801_step_slice(m, slice);
            ran += (uint64_t)slice;
        }
    }

    if (ppm_path && (boards & TEK_BOARD_DSY)) {
        video_dump_ppm(&m->dsy, ppm_path);
    }
    if (panel_dump_path) {
        front_panel_dump_ppm(&fp, m, panel_dump_path);
    }

    tek11801_print_status(m);

    if (sdl) front_panel_sdl_destroy(sdl);
    free(m);
    return 0;
}
