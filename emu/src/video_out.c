#include "video_out.h"
#include "emu_common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef HAVE_SDL2
#include <SDL.h>
#endif

/* Authentic Tektronix 11801 9" Panasonic M22JPT3GH/M-ITC monochrome P31 green
 * phosphor CRT palette (4-level Z-axis amplifier: Off, Dim, Norm, Bright;
 * 070-7041-00 p. 4-18 & Fig. 4-8).
 *
 * Bitplane index = p1 | (p2 << 1) | (pt << 2), where:
 *   0 (p2=0, p1=0): OFF    — deep dark P31 CRT phosphor background
 *   1 (p2=0, p1=1): NORM   — medium-bright P31 green (normal text, borders,
 *                            active readouts, text inside DIM boxes, selected box fill)
 *   2 (p2=1, p1=0): DIM    — low-intensity P31 green (graticule dots, unselected
 *                            menu/banner box fills, secondary labels)
 *   3 (p2=1, p1=1): BRIGHT — peak-intensity P31 phosphor green-white (text inside
 *                            selected NORM highlight boxes, bright markers)
 *   4..7 (pt=1)   : BRIGHT — waveform trace plane (vivid P31 phosphor green)
 */
static void default_palette_rgb(int idx, uint8_t *r, uint8_t *g, uint8_t *b) {
    static const uint8_t pal[8][3] = {
        {   6,  12,   8 }, /* 0: OFF    — CRT phosphor background */
        {  36, 196,  86 }, /* 1: NORM   — Bit Plane 1 (text, borders, text on DIM box) */
        {  14,  88,  36 }, /* 2: DIM    — Bit Plane 2 (graticule, DIM box fills, secondary) */
        { 150, 255, 178 }, /* 3: BRIGHT — BP1 | BP2 (peak text on NORM highlight box) */
        {  88, 255, 136 }, /* 4: Trace Plane (vivid P31 waveform) */
        { 120, 255, 158 }, /* 5: Trace + BP1 */
        { 140, 255, 172 }, /* 6: Trace + BP2 */
        { 180, 255, 200 }  /* 7: All planes */
    };
    idx &= 7;
    *r = pal[idx][0];
    *g = pal[idx][1];
    *b = pal[idx][2];
}

uint32_t video_render_rgb24(const board_dsy_t *dsy, uint8_t *rgb24) {
    uint32_t non_bg = 0;

    /* Check if firmware has programmed non-zero Color Map LUT entries */
    bool lut_active = false;
    for (int i = 0; i < 7; i++) {
        if (dsy->cmap_lut[i] != 0) {
            lut_active = true;
            break;
        }
    }

    /* CRT Intensity DAC scaling from DSY_CTRL2 serial shift DAC (0x0012):
     * Keep a gentle visible floor (55%..100%) so early boot banners are always legible. */
    uint32_t dac_scale = 140U + ((uint32_t)dsy->crt_intensity * 115U) / 255U;

    /* Vertical-scan CRT (Cartesian Y-up: beam sweeps bottom-to-top per 070-7041-00 p. 4-18):
     *   Column col = 0..559 (horizontal X, left-to-right)
     *   Screen row = 0..703 (top-to-bottom) maps to framebuffer y = 703 - row (bottom-to-top)
     *   Each column occupies 0x60 (96) bytes = 768 bits in Bit Plane 1 & 2.
     *   Within each 16-bit little-endian word, bit 15 is the highest Y pixel and bit 0 is lowest Y.
     */
    /* Pre-decode hardware VRS Trace Plane (0x70000..0x7FFFF, 8 waveform slots x 0x1000 B):
     * Each column col (0..559) holds a 4-byte (min, max) pair at slot*0x1000 + col*4:
     *   bit 12 (0x1000): blanking/empty sentinel (1 = hidden)
     *   bits [8:0]     : 9-bit Y coordinate within the 512-px graticule (fb_y = 144 + y)
     *   bits [15:13]   : 3-bit trace attribute / color (0 = blank/erased, 1..7 = active)
     * Slot 8 (0x8000 + col*4) holds hardware clip bounds (clip_min, clip_max) if non-zero. */
    for (int col = 0; col < VIDEO_WIDTH; col++) {
        uint32_t col_off = (uint32_t)col * DSY_COL_STRIDE;

        /* Extract active trace intervals for this column across all 8 VRS slots */
        int tr_y0[8], tr_y1[8], tr_cnt = 0;
        uint32_t clip_off = 0x8000U + (uint32_t)col * 4U;
        uint16_t clip_w0 = (uint16_t)dsy->traceplane[clip_off]     | ((uint16_t)dsy->traceplane[clip_off + 1] << 8);
        uint16_t clip_w1 = (uint16_t)dsy->traceplane[clip_off + 2] | ((uint16_t)dsy->traceplane[clip_off + 3] << 8);
        bool has_clip = ((clip_w0 & 0x1000U) == 0 && (clip_w1 & 0x1000U) == 0 && (clip_w0 != 0 || clip_w1 != 0));
        int c_min = has_clip ? (int)(clip_w0 & 0x01FFU) : 0;
        int c_max = has_clip ? (int)(clip_w1 & 0x01FFU) : 511;
        if (c_min > c_max) { int tmp = c_min; c_min = c_max; c_max = tmp; }

        for (int t = 0; t < 8; t++) {
            uint32_t toff = (uint32_t)t * 0x1000U + (uint32_t)col * 4U;
            uint16_t wmin = (uint16_t)dsy->traceplane[toff]     | ((uint16_t)dsy->traceplane[toff + 1] << 8);
            uint16_t wmax = (uint16_t)dsy->traceplane[toff + 2] | ((uint16_t)dsy->traceplane[toff + 3] << 8);
            if ((wmin & 0x1000U) != 0 || (wmax & 0x1000U) != 0) continue;
            if (wmin == 0U && wmax == 0U) continue;
            int y0 = (int)(wmin & 0x01FFU);
            int y1 = (int)(wmax & 0x01FFU);
            if (y0 > y1) { int tmp = y0; y0 = y1; y1 = tmp; }
            if (has_clip) {
                if (y1 < c_min || y0 > c_max) continue;
                if (y0 < c_min) y0 = c_min;
                if (y1 > c_max) y1 = c_max;
            }
            tr_y0[tr_cnt] = 144 + y0;
            tr_y1[tr_cnt] = 144 + y1;
            tr_cnt++;
        }

        for (int row = 0; row < VIDEO_HEIGHT; row++) {
            int fb_y     = (VIDEO_HEIGHT - 1) - row;
            int word_idx = fb_y >> 4;
            int bit_idx  = fb_y & 15;
            uint32_t addr = col_off + (uint32_t)(word_idx << 1);

            uint16_t w1 = (uint16_t)dsy->bitplane1[addr] | ((uint16_t)dsy->bitplane1[addr + 1] << 8);
            uint16_t w2 = (uint16_t)dsy->bitplane2[addr] | ((uint16_t)dsy->bitplane2[addr + 1] << 8);

            int p1 = (w1 >> bit_idx) & 1;
            int p2 = (w2 >> bit_idx) & 1;

            int pt = 0;
            for (int k = 0; k < tr_cnt; k++) {
                if (fb_y >= tr_y0[k] && fb_y <= tr_y1[k]) {
                    pt = 1;
                    break;
                }
            }

            int idx = p1 | (p2 << 1) | (pt << 2);
            if (idx != 0) non_bg++;

            uint8_t r, g, b;
            if (lut_active && idx > 0 && idx <= 7) {
                uint16_t lut = dsy->cmap_lut[idx - 1];
                /* 12-bit RGB (4 bits/channel) or fallback if dark */
                r = (uint8_t)(((lut >> 8) & 0x0F) * 17);
                g = (uint8_t)(((lut >> 4) & 0x0F) * 17);
                b = (uint8_t)((lut & 0x0F) * 17);
                if ((r | g | b) == 0) {
                    default_palette_rgb(idx, &r, &g, &b);
                }
            } else {
                default_palette_rgb(idx, &r, &g, &b);
            }

            if (idx != 0) {
                r = (uint8_t)(((uint32_t)r * dac_scale) >> 8);
                g = (uint8_t)(((uint32_t)g * dac_scale) >> 8);
                b = (uint8_t)(((uint32_t)b * dac_scale) >> 8);
            }

            size_t out_pos = ((size_t)row * VIDEO_WIDTH + (size_t)col) * 3;
            rgb24[out_pos + 0] = r;
            rgb24[out_pos + 1] = g;
            rgb24[out_pos + 2] = b;
        }
    }

    return non_bg;
}

uint32_t video_render_crt_landscape(const board_dsy_t *dsy, uint8_t *rgb24,
                                    int dst_w, int dst_h,
                                    uint8_t user_brightness, bool show_graticule) {
    if (!dsy || !rgb24 || dst_w <= 0 || dst_h <= 0) return 0;

    static uint8_t native_rgb[VIDEO_WIDTH * VIDEO_HEIGHT * 3];
    uint32_t active = video_render_rgb24(dsy, native_rgb);

    /* User brightness knob multiplier: [0.35 .. 1.20] in 8.8 fixed point */
    uint32_t bright_fp = 90U + ((uint32_t)user_brightness * 218U) / 255U;

    /* Resample 560x704 upright native framebuffer into dst_w x dst_h (e.g. 448x564 portrait)
     * using 2D max-preserving area sampling so thin 1-pixel strokes never drop. */
    /* Exact 1:1 integer pixel copy path (560x704 -> 560x704): zero fractional resampling */
    if (dst_w == VIDEO_WIDTH && dst_h == VIDEO_HEIGHT) {
        for (int dy = 0; dy < dst_h; dy++) {
            bool grat_h = show_graticule && (dy == dst_h / 2 || (dy % (dst_h / 8)) == 0);
            for (int dx = 0; dx < dst_w; dx++) {
                size_t p = ((size_t)dy * (size_t)dst_w + (size_t)dx) * 3;
                uint32_t r = native_rgb[p + 0];
                uint32_t g = native_rgb[p + 1];
                uint32_t b = native_rgb[p + 2];

                bool is_bg = (r <= 14U && g <= 18U && b <= 22U);
                if (is_bg) {
                    bool grat_v = show_graticule && (dx == dst_w / 2 || (dx % (dst_w / 10)) == 0);
                    if (grat_h || grat_v) {
                        bool major = (dx == dst_w / 2 || dy == dst_h / 2);
                        r = major ? 12U :  9U;
                        g = major ? 32U : 22U;
                        b = major ? 16U : 11U;
                    } else {
                        r = 6U; g = 13U; b = 8U;
                    }
                } else {
                    r = (r * bright_fp) >> 8;
                    g = (g * bright_fp) >> 8;
                    b = (b * bright_fp) >> 8;
                }

                if (r > 255U) r = 255U;
                if (g > 255U) g = 255U;
                if (b > 255U) b = 255U;

                rgb24[p + 0] = (uint8_t)r;
                rgb24[p + 1] = (uint8_t)g;
                rgb24[p + 2] = (uint8_t)b;
            }
        }
        return active;
    }

    for (int dy = 0; dy < dst_h; dy++) {
        int sy0 = (dy * VIDEO_HEIGHT) / dst_h;
        int sy1 = ((dy + 1) * VIDEO_HEIGHT + dst_h - 1) / dst_h;
        if (sy1 <= sy0) sy1 = sy0 + 1;
        if (sy1 > VIDEO_HEIGHT) sy1 = VIDEO_HEIGHT;

        /* Subtle CRT scanline modulation (very light so text remains razor sharp) */
        uint32_t scan_fp = (dy & 1) ? 246U : 256U;

        /* Subtle graticule horizontal division lines (8 vertical divisions) */
        bool grat_h = show_graticule && (dy == dst_h / 2 || (dy % (dst_h / 8)) == 0);

        for (int dx = 0; dx < dst_w; dx++) {
            int sx0 = (dx * VIDEO_WIDTH) / dst_w;
            int sx1 = ((dx + 1) * VIDEO_WIDTH + dst_w - 1) / dst_w;
            if (sx1 <= sx0) sx1 = sx0 + 1;
            if (sx1 > VIDEO_WIDTH) sx1 = VIDEO_WIDTH;

            /* 2D peak-blend across source footprint so 1px horizontal & vertical strokes stay crisp */
            uint32_t r_max = 0, g_max = 0, b_max = 0;
            uint32_t r_sum = 0, g_sum = 0, b_sum = 0;
            uint32_t cnt = 0;
            for (int sy = sy0; sy < sy1; sy++) {
                for (int sx = sx0; sx < sx1; sx++) {
                    size_t sp = ((size_t)sy * VIDEO_WIDTH + (size_t)sx) * 3;
                    uint32_t sr = native_rgb[sp + 0];
                    uint32_t sg = native_rgb[sp + 1];
                    uint32_t sb = native_rgb[sp + 2];
                    if (sr > r_max) r_max = sr;
                    if (sg > g_max) g_max = sg;
                    if (sb > b_max) b_max = sb;
                    r_sum += sr; g_sum += sg; b_sum += sb;
                    cnt++;
                }
            }
            /* 75% peak + 25% average gives crisp, legible phosphor text */
            uint32_t r = (r_max * 3U + (r_sum / cnt)) / 4U;
            uint32_t g = (g_max * 3U + (g_sum / cnt)) / 4U;
            uint32_t b = (b_max * 3U + (b_sum / cnt)) / 4U;

            bool is_bg = (r <= 14U && g <= 18U && b <= 22U);

            if (is_bg) {
                /* Subtle Tektronix P31 dark green phosphor background with faint graticule */
                bool grat_v = show_graticule && (dx == dst_w / 2 || (dx % (dst_w / 10)) == 0);
                if (grat_h || grat_v) {
                    bool major = (dx == dst_w / 2 || dy == dst_h / 2);
                    r = major ? 12U :  9U;
                    g = major ? 32U : 22U;
                    b = major ? 16U : 11U;
                } else {
                    r = 6U; g = 13U; b = 8U;
                }
            } else {
                r = (r * bright_fp) >> 8;
                g = (g * bright_fp) >> 8;
                b = (b * bright_fp) >> 8;
            }

            r = (r * scan_fp) >> 8;
            g = (g * scan_fp) >> 8;
            b = (b * scan_fp) >> 8;

            if (r > 255U) r = 255U;
            if (g > 255U) g = 255U;
            if (b > 255U) b = 255U;

            size_t dp = ((size_t)dy * (size_t)dst_w + (size_t)dx) * 3;
            rgb24[dp + 0] = (uint8_t)r;
            rgb24[dp + 1] = (uint8_t)g;
            rgb24[dp + 2] = (uint8_t)b;
        }
    }

    return active;
}

int video_dump_ppm(const board_dsy_t *dsy, const char *path) {
    size_t sz = (size_t)VIDEO_WIDTH * VIDEO_HEIGHT * 3;
    uint8_t *rgb = (uint8_t *)malloc(sz);
    if (!rgb) return -1;

    uint32_t non_bg = video_render_rgb24(dsy, rgb);

    FILE *f = fopen(path, "wb");
    if (!f) {
        free(rgb);
        return -1;
    }
    fprintf(f, "P6\n%d %d\n255\n", VIDEO_WIDTH, VIDEO_HEIGHT);
    size_t written = fwrite(rgb, 1, sz, f);
    fclose(f);
    free(rgb);

    if (written != sz) return -1;
    EMU_INFO("VIDEO", "Dumped %dx%d PPM to '%s' (%u active pixels)",
             VIDEO_WIDTH, VIDEO_HEIGHT, path, non_bg);
    return 0;
}

#ifdef HAVE_SDL2

struct video_sdl {
    SDL_Window   *win;
    SDL_Renderer *ren;
    SDL_Texture  *tex;
    uint8_t      *rgb24;
};

video_sdl_t *video_sdl_create(const char *title, int scale) {
    if (scale < 1) scale = 1;
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        EMU_ERR("SDL2", "SDL_Init failed: %s", SDL_GetError());
        return NULL;
    }
    video_sdl_t *s = (video_sdl_t *)calloc(1, sizeof(*s));
    if (!s) return NULL;

    s->win = SDL_CreateWindow(title,
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              VIDEO_WIDTH * scale, VIDEO_HEIGHT * scale,
                              SDL_WINDOW_SHOWN);
    if (!s->win) {
        EMU_ERR("SDL2", "SDL_CreateWindow failed: %s", SDL_GetError());
        free(s);
        return NULL;
    }
    s->ren = SDL_CreateRenderer(s->win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!s->ren) {
        s->ren = SDL_CreateRenderer(s->win, -1, SDL_RENDERER_SOFTWARE);
    }
    s->tex = SDL_CreateTexture(s->ren, SDL_PIXELFORMAT_RGB24,
                               SDL_TEXTUREACCESS_STREAMING,
                               VIDEO_WIDTH, VIDEO_HEIGHT);
    s->rgb24 = (uint8_t *)malloc((size_t)VIDEO_WIDTH * VIDEO_HEIGHT * 3);
    return s;
}

void video_sdl_present(video_sdl_t *sdl, const board_dsy_t *dsy) {
    if (!sdl || !sdl->tex || !sdl->rgb24) return;
    video_render_rgb24(dsy, sdl->rgb24);
    SDL_UpdateTexture(sdl->tex, NULL, sdl->rgb24, VIDEO_WIDTH * 3);
    SDL_RenderClear(sdl->ren);
    SDL_RenderCopy(sdl->ren, sdl->tex, NULL, NULL);
    SDL_RenderPresent(sdl->ren);
}

bool video_sdl_poll_quit(video_sdl_t *sdl) {
    (void)sdl;
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) return true;
        if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) return true;
    }
    return false;
}

void video_sdl_destroy(video_sdl_t *sdl) {
    if (!sdl) return;
    free(sdl->rgb24);
    if (sdl->tex) SDL_DestroyTexture(sdl->tex);
    if (sdl->ren) SDL_DestroyRenderer(sdl->ren);
    if (sdl->win) SDL_DestroyWindow(sdl->win);
    free(sdl);
    SDL_Quit();
}

#else

video_sdl_t *video_sdl_create(const char *title, int scale) {
    (void)title; (void)scale;
    EMU_WARN("SDL2", "Built without SDL2 support; use --dump-ppm for headless output.");
    return NULL;
}
void video_sdl_present(video_sdl_t *sdl, const board_dsy_t *dsy) { (void)sdl; (void)dsy; }
bool video_sdl_poll_quit(video_sdl_t *sdl) { (void)sdl; return false; }
void video_sdl_destroy(video_sdl_t *sdl) { (void)sdl; }

#endif
