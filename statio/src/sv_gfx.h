/* STATIO VNA firmware: tile renderer.
 *
 * The analyzer has 64 KB of RAM and an 800 x 480 panel, so there is no frame
 * buffer. The screen is drawn one small tile at a time: a region is split into
 * tiles of SV_TILE_W x SV_TILE_H pixels, each tile is painted in RAM by the
 * screen's paint function (every primitive clips itself to the tile), then the
 * tile is sent to the panel in one block write. Blending, anti-aliasing and the
 * glass look all happen inside the tile, so they cost RAM for one tile only.
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#ifndef SV_GFX_H
#define SV_GFX_H
#include <stdint.h>

#define SV_LCD_W 800
#define SV_LCD_H 480
#define SV_TILE_W 80
#define SV_TILE_H 40          /* 80 x 40 x 2 bytes = 6400 bytes of RAM */

typedef uint16_t sv_color_t;  /* RGB565 */
#define SV_RGB(r, g, b) ((sv_color_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))
#define SV_HEX(h) SV_RGB(((h) >> 16) & 0xFF, ((h) >> 8) & 0xFF, (h) & 0xFF)

typedef struct { int16_t x, y, w, h; } sv_rect_t;

typedef struct {
  uint16_t off;               /* first byte of the glyph's pixels */
  uint8_t w, h;               /* ink box */
  int8_t x, y;                /* ink box offset from the pen (y from the line top) */
  uint8_t adv;                /* pen advance */
} sv_glyph_t;

typedef struct {
  uint8_t first, last, height, ascent;
  uint8_t id;                 /* index in the language file's font list */
  uint8_t rle;                /* 1: the pixels are stored as runs, see tools/gen_fonts.py */
  const sv_glyph_t *glyphs;
  const uint8_t *bits;
} sv_font_t;

/* The tile being painted. Primitives draw only where they meet it. */
typedef struct { int16_t x, y, w, h; sv_color_t *px; } sv_tile_t;
extern sv_tile_t sv_tile;
extern uint32_t sv_frame;      /* counts sv_paint_region calls: lets painters compute once per frame */

/* Platform: send a painted tile to the panel (row-major, stride = w). */
void sv_hal_blit(int x, int y, int w, int h, const sv_color_t *px);

/* Paint a screen region: calls paint() once per tile, then blits the tile. */
void sv_paint_region(sv_rect_t r, void (*paint)(void));

/* Colour helpers */
/* Blend b over a. RGB565 spread into one 32-bit word (green high, red and
   blue low) so one multiply blends all three channels; alpha in 1/32 steps. */
#define SV_MASK565 0x07E0F81Fu
static inline sv_color_t sv_mix(sv_color_t a, sv_color_t b, uint8_t alpha_b) {
  if (alpha_b == 0) return a;
  if (alpha_b >= 252) return b;
  uint32_t k = ((uint32_t)alpha_b + 4) >> 3;
  uint32_t A = (a | ((uint32_t)a << 16)) & SV_MASK565, B = (b | ((uint32_t)b << 16)) & SV_MASK565;
  uint32_t r = ((A * (32 - k) + B * k) >> 5) & SV_MASK565;
  return (sv_color_t)(r | (r >> 16));
}
/* Blend one colour over n pixels at p. */
void sv_blend_run(sv_color_t *p, int n, sv_color_t c, uint8_t a);
static inline int sv_tile_hit(int x, int y, int w, int h) {
  return x < sv_tile.x + sv_tile.w && x + w > sv_tile.x && y < sv_tile.y + sv_tile.h && y + h > sv_tile.y;
}

/* Primitives (coordinates are screen pixels) */
void sv_fill(int x, int y, int w, int h, sv_color_t c);
void sv_blend_rect(int x, int y, int w, int h, sv_color_t c, uint8_t a);
void sv_vgrad(int x, int y, int w, int h, sv_color_t top, sv_color_t bot);
void sv_rrect(int x, int y, int w, int h, int r, sv_color_t fill, uint8_t fill_a, sv_color_t edge, uint8_t edge_a);
void sv_glass(int x, int y, int w, int h, int r, int focused);
void sv_hline(int x0, int x1, int y, sv_color_t c, uint8_t a);
void sv_vline(int x, int y0, int y1, sv_color_t c, uint8_t a);
void sv_hdash(int x0, int x1, int y, sv_color_t c, int on, int off);
void sv_vdash(int x, int y0, int y1, sv_color_t c, int on, int off);
void sv_line(float x0, float y0, float x1, float y1, float width, sv_color_t c, uint8_t a);
void sv_polyline(const float *xy, int n, float width, sv_color_t c, int glow);
void sv_ring(float cx, float cy, float r, float width, sv_color_t c, uint8_t a,
             float clip_cx, float clip_cy, float clip_r);
void sv_disc(float cx, float cy, float r, sv_color_t c, uint8_t a);
void sv_tri(float x0, float y0, float x1, float y1, float x2, float y2, sv_color_t c);

/* Text. y is the top of the line box. align: 0 left, 1 centre, 2 right of x. */
int sv_text_w(const sv_font_t *f, const char *s);
int sv_text(const sv_font_t *f, int x, int y, const char *s, sv_color_t c, int align);
int sv_lines(const sv_font_t *f, int x, int y, int lh, const char *s, sv_color_t c);

#endif
