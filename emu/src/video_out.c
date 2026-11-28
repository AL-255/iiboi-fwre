#include "video_out.h"
#include "emu_common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef HAVE_SDL2
#include <SDL.h>
#endif

/* Default Tektronix 11801 phosphor-inspired palette when LUT is uninitialized:
 *   0: Background (deep CRT charcoal/black)
 *   1: Bit Plane 1 (bright green / cyan UI text & graticule)
 *   2: Bit Plane 2 (amber / yellow menus & highlights)
 *   3: BP1 + BP2   (crisp white)
 *   4+: Trace Plane waveform (vivid Tek cyan/blue-green)
 */
static void default_palette_rgb(int idx, uint8_t *r, uint8_t *g, uint8_t *b) {
    static const uint8_t pal[8][3] = {
        {  8,  12,  16 }, /* 0: CRT background */
        { 48, 255, 160 }, /* 1: Bit Plane 1 (boot text / primary UI) */
        {255, 210,  64 }, /* 2: Bit Plane 2 (secondary UI / menus) */
        {240, 252, 255 }, /* 3: BP1 | BP2 (bright white) */
        { 64, 210, 255 }, /* 4: Trace Plane (waveform) */
        {128, 255, 220 }, /* 5: Trace + BP1 */
        {255, 235, 140 }, /* 6: Trace + BP2 */
        {255, 255, 255 }  /* 7: All planes */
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

    /* Vertical-scan CRT:
     *   Column col = 0..559 (horizontal X)
     *   Row    row = 0..703 (vertical Y)
     *   Each column occupies 0x60 (96) bytes = 768 bits in Bit Plane 1 & 2.
     *   Within each 16-bit little-endian word, MSB (bit 15) is the top-most pixel.
     */
    for (int col = 0; col < VIDEO_WIDTH; col++) {
        uint32_t col_off = (uint32_t)col * DSY_COL_STRIDE;
        for (int row = 0; row < VIDEO_HEIGHT; row++) {
            int word_idx = row >> 4;
            int bit_idx  = 15 - (row & 15);
            uint32_t addr = col_off + (uint32_t)(word_idx << 1);

            uint16_t w1 = (uint16_t)dsy->bitplane1[addr] | ((uint16_t)dsy->bitplane1[addr + 1] << 8);
            uint16_t w2 = (uint16_t)dsy->bitplane2[addr] | ((uint16_t)dsy->bitplane2[addr + 1] << 8);

            int p1 = (w1 >> bit_idx) & 1;
            int p2 = (w2 >> bit_idx) & 1;

            /* Trace plane stores waveform persistence words (idle sentinel = 0x1000) */
            int pt = 0;
            if (addr + 1 < DSY_MCS_BANK_SIZE) {
                uint16_t wt = (uint16_t)dsy->traceplane[addr] | ((uint16_t)dsy->traceplane[addr + 1] << 8);
                if (wt != 0 && wt != 0x1000 && ((wt >> bit_idx) & 1)) {
                    pt = 1;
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

            size_t out_pos = ((size_t)row * VIDEO_WIDTH + (size_t)col) * 3;
            rgb24[out_pos + 0] = r;
            rgb24[out_pos + 1] = g;
            rgb24[out_pos + 2] = b;
        }
    }

    return non_bg;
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
                              SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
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
