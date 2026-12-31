/* STATIO VNA firmware: tile renderer. See sv_gfx.h.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include <math.h>
#include "sv_gfx.h"
#include "sv_lang.h"
#include "sv_theme.h"

sv_tile_t sv_tile;
/* Build with -DSV_TILE_BUFFER=lcd_buffer to paint into the firmware's existing
   panel buffer (NanoVNA-F has uint16_t lcd_buffer[]) instead of adding
   6.4 KB of RAM. */
#ifdef SV_TILE_BUFFER
extern uint16_t SV_TILE_BUFFER[];
#define tile_px SV_TILE_BUFFER
#else
static sv_color_t tile_px[SV_TILE_W * SV_TILE_H];
#endif

uint32_t sv_frame;
void sv_paint_region(sv_rect_t r, void (*paint)(void)) {
  sv_frame++;
  if (r.x < 0) { r.w += r.x; r.x = 0; }
  if (r.y < 0) { r.h += r.y; r.y = 0; }
  if (r.x + r.w > SV_LCD_W) r.w = SV_LCD_W - r.x;
  if (r.y + r.h > SV_LCD_H) r.h = SV_LCD_H - r.y;
  for (int ty = r.y; ty < r.y + r.h; ty += SV_TILE_H) {
    for (int tx = r.x; tx < r.x + r.w; tx += SV_TILE_W) {
      sv_tile.x = tx; sv_tile.y = ty;
      sv_tile.w = (r.x + r.w - tx) < SV_TILE_W ? (r.x + r.w - tx) : SV_TILE_W;
      sv_tile.h = (r.y + r.h - ty) < SV_TILE_H ? (r.y + r.h - ty) : SV_TILE_H;
      sv_tile.px = tile_px;
      paint();
      sv_hal_blit(sv_tile.x, sv_tile.y, sv_tile.w, sv_tile.h, sv_tile.px);
    }
  }
}

void sv_blend_run(sv_color_t *p, int n, sv_color_t c, uint8_t a) {
  if (n <= 0 || a == 0) return;
  if (a >= 252) { while (n--) *p++ = c; return; }
  uint32_t k = ((uint32_t)a + 4) >> 3, ik = 32 - k;
  if (!k) return;
  uint32_t Bk = ((c | ((uint32_t)c << 16)) & SV_MASK565) * k;
  while (n--) {
    uint32_t A = (*p | ((uint32_t)*p << 16)) & SV_MASK565;
    uint32_t r = ((A * ik + Bk) >> 5) & SV_MASK565;
    *p++ = (sv_color_t)(r | (r >> 16));
  }
}

static inline sv_color_t *P(int x, int y) { return &sv_tile.px[(y - sv_tile.y) * sv_tile.w + (x - sv_tile.x)]; }
static inline void put(int x, int y, sv_color_t c, uint8_t a) {
  if (x < sv_tile.x || y < sv_tile.y || x >= sv_tile.x + sv_tile.w || y >= sv_tile.y + sv_tile.h) return;
  sv_color_t *p = P(x, y); *p = sv_mix(*p, c, a);
}
/* clip a box to the tile; returns 0 when nothing is left */
static int clip(int *x0, int *y0, int *x1, int *y1) {
  if (*x0 < sv_tile.x) *x0 = sv_tile.x;
  if (*y0 < sv_tile.y) *y0 = sv_tile.y;
  if (*x1 > sv_tile.x + sv_tile.w) *x1 = sv_tile.x + sv_tile.w;
  if (*y1 > sv_tile.y + sv_tile.h) *y1 = sv_tile.y + sv_tile.h;
  return *x0 < *x1 && *y0 < *y1;
}

void sv_fill(int x, int y, int w, int h, sv_color_t c) {
  int x0 = x, y0 = y, x1 = x + w, y1 = y + h;
  if (!clip(&x0, &y0, &x1, &y1)) return;
  for (int j = y0; j < y1; j++) { sv_color_t *p = P(x0, j); for (int i = x0; i < x1; i++) *p++ = c; }
}

void sv_blend_rect(int x, int y, int w, int h, sv_color_t c, uint8_t a) {
  int x0 = x, y0 = y, x1 = x + w, y1 = y + h;
  if (!clip(&x0, &y0, &x1, &y1)) return;
  for (int j = y0; j < y1; j++) sv_blend_run(P(x0, j), x1 - x0, c, a);
}

void sv_vgrad(int x, int y, int w, int h, sv_color_t top, sv_color_t bot) {
  int x0 = x, y0 = y, x1 = x + w, y1 = y + h;
  if (!clip(&x0, &y0, &x1, &y1)) return;
  for (int j = y0; j < y1; j++) {
    sv_color_t c = sv_mix(top, bot, (uint8_t)((j - y) * 255 / (h > 1 ? h - 1 : 1)));
    sv_color_t *p = P(x0, j); for (int i = x0; i < x1; i++) *p++ = c;
  }
}

/* Rounded rectangles are drawn row by row: one square root per corner row
   gives the row's left and right edge, the inside of the row is plain integer
   fills, and only the two end pixels are blended for anti-aliasing. This keeps
   the panels fast on a Cortex-M3 with no FPU. */
static int isqrt32(uint32_t v) {
  uint32_t r = 0, b = 1u << 30;
  while (b > v) b >>= 2;
  while (b) { if (v >= r + b) { v -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; }
  return (int)r;
}
/* Edge of a rounded rect on row j, in 1/16 px from x: returns inset (Q4). */
static int rr_inset_q4(int j, int y, int h, int r) {
  int yc = (j - y) * 16 + 8, hq = h * 16, rq = r * 16, dy;
  if (yc < rq) dy = rq - yc; else if (yc > hq - rq) dy = yc - (hq - rq); else return 0;
  if (dy >= rq) return rq;
  return rq - isqrt32((uint32_t)(rq * rq - dy * dy));
}
/* Blend a horizontal span [xl, xr) given in Q4, with soft ends. */
static void span_q4(int j, int xl, int xr, sv_color_t c, uint8_t a) {
  if (xr <= xl || j < sv_tile.y || j >= sv_tile.y + sv_tile.h) return;
  int tx0 = sv_tile.x, tx1 = sv_tile.x + sv_tile.w;
  int fl = (xl + 15) >> 4, fr = xr >> 4;          /* pixels [fl, fr) are fully covered */
  if (fl > fr) {                                  /* the span sits inside one pixel */
    int i = xl >> 4;
    if (i >= tx0 && i < tx1) { sv_color_t *p = P(i, j); *p = sv_mix(*p, c, (uint8_t)((xr - xl) * a >> 4)); }
    return;
  }
  if ((xl & 15) && fl - 1 >= tx0 && fl - 1 < tx1) { sv_color_t *p = P(fl - 1, j); *p = sv_mix(*p, c, (uint8_t)((16 - (xl & 15)) * a >> 4)); }
  if ((xr & 15) && fr >= tx0 && fr < tx1) { sv_color_t *p = P(fr, j); *p = sv_mix(*p, c, (uint8_t)((xr & 15) * a >> 4)); }
  int i0 = fl < tx0 ? tx0 : fl, i1 = fr > tx1 ? tx1 : fr;
  if (i1 > i0) sv_blend_run(P(i0, j), i1 - i0, c, a);
}

void sv_rrect(int x, int y, int w, int h, int r, sv_color_t fill, uint8_t fa, sv_color_t edge, uint8_t ea) {
  int j0 = y, j1 = y + h;
  if (j0 < sv_tile.y) j0 = sv_tile.y;
  if (j1 > sv_tile.y + sv_tile.h) j1 = sv_tile.y + sv_tile.h;
  if (j0 >= j1 || x >= sv_tile.x + sv_tile.w || x + w <= sv_tile.x) return;
  if (sv_th->cut && r > 0) {               /* STATIO plate: top-left and bottom-right corners cut at 45 degrees */
    int c = r < h / 2 ? r : h / 2, cq = c * 16;
    for (int j = j0; j < j1; j++) {
      int yt = (j - y) * 16 + 8, yb = (y + h - j) * 16 - 8;
      int cl = yt < cq ? cq - yt : 0, cr = yb < cq ? cq - yb : 0;
      int xl = x * 16 + cl, xr = (x + w) * 16 - cr;
      if (!ea) { if (fa) span_q4(j, xl, xr, fill, fa); continue; }
      if (j == y || j == y + h - 1) { span_q4(j, xl, xr, edge, ea); continue; }
      int il = cl ? xl + 22 : (x + 1) * 16, ir = cr ? xr - 22 : (x + w - 1) * 16;
      if (fa) span_q4(j, il, ir, fill, fa);
      span_q4(j, xl, il, edge, ea);
      span_q4(j, ir, xr, edge, ea);
    }
    return;
  }
  for (int j = j0; j < j1; j++) {
    int io = rr_inset_q4(j, y, h, r), xl = x * 16 + io, xr = (x + w) * 16 - io;
    if (!ea) { if (fa) span_q4(j, xl, xr, fill, fa); continue; }
    if (j == y || j == y + h - 1) { span_q4(j, xl, xr, edge, ea); continue; }
    int ii = r > 1 ? rr_inset_q4(j, y + 1, h - 2, r - 1) : 0;
    int il = (x + 1) * 16 + ii, ir = (x + w - 1) * 16 - ii;
    if (fa) span_q4(j, il, ir, fill, fa);
    span_q4(j, xl, il, edge, ea);
    span_q4(j, ir, xr, edge, ea);
  }
}

/* Panel: solid plate with an edge in the STATIO palettes; with a glass theme a
   frosted fill, top sheen and hairline edge.
   Focused: cyan-tinted fill and a cyan edge with a soft outer glow. */
void sv_glass(int x, int y, int w, int h, int r, int focused) {
  const sv_theme_t *t = sv_th;
  if (!sv_tile_hit(x - 4, y - 4, w + 8, h + 8)) return;
  if (focused && t->glass)
    for (int g = 3; g >= 1; g--) sv_rrect(x - g, y - g, w + 2 * g, h + 2 * g, r + g, 0, 0, t->c4, (uint8_t)(34 - g * 9));
  sv_rrect(x, y, w, h, r, focused ? t->focus_fill : t->panel, focused ? 255 : t->panel_a, 0, 0);
  if (t->glass) {
    int sh = h / 4 > 2 ? h / 4 : 2;
    for (int j = y + 1; j < y + 1 + sh; j++) {
      int io = rr_inset_q4(j, y, h, r);
      span_q4(j, x * 16 + io + 16, (x + w) * 16 - io - 16, 0xFFFF, (uint8_t)(12 - 12 * (j - y) / sh));
    }
    sv_hline(x + r, x + w - r, y + 1, 0xFFFF, 22);
  }
  sv_rrect(x, y, w, h, r, 0, 0, focused ? t->c4 : t->edge, 255);
}

void sv_hline(int x0, int x1, int y, sv_color_t c, uint8_t a) {
  if (y < sv_tile.y || y >= sv_tile.y + sv_tile.h) return;
  int ya = y, yb = y + 1;
  if (!clip(&x0, &ya, &x1, &yb)) return;
  for (int i = x0; i < x1; i++) { sv_color_t *p = P(i, y); *p = sv_mix(*p, c, a); }
}
void sv_vline(int x, int y0, int y1, sv_color_t c, uint8_t a) {
  if (x < sv_tile.x || x >= sv_tile.x + sv_tile.w) return;
  int xa = x, xb = x + 1;
  if (!clip(&xa, &y0, &xb, &y1)) return;
  for (int j = y0; j < y1; j++) { sv_color_t *p = P(x, j); *p = sv_mix(*p, c, a); }
}
void sv_hdash(int x0, int x1, int y, sv_color_t c, int on, int off) {
  for (int i = x0; i < x1; i += on + off) sv_hline(i, i + on < x1 ? i + on : x1, y, c, 255);
}
void sv_vdash(int x, int y0, int y1, sv_color_t c, int on, int off) {
  for (int j = y0; j < y1; j += on + off) sv_vline(x, j, j + on < y1 ? j + on : y1, c, 255);
}

/* Anti-aliased thick segment, fixed point (1/16 px). Distance to the line is
   a cross product times a per-segment reciprocal; only pixels past the ends
   need a square root. Integer math throughout, so it is quick without an FPU. */
static void line_q4(int x0, int y0, int x1, int y1, int hw, sv_color_t c, uint8_t a) {
  int ext = (hw >> 4) + 2;
  int bx0 = (x0 < x1 ? x0 : x1) / 16 - ext, bx1 = (x0 > x1 ? x0 : x1) / 16 + ext + 1;
  int by0 = (y0 < y1 ? y0 : y1) / 16 - ext, by1 = (y0 > y1 ? y0 : y1) / 16 + ext + 1;
  if (!clip(&bx0, &by0, &bx1, &by1)) return;
  int dx = x1 - x0, dy = y1 - y0;
  int32_t L2 = dx * dx + dy * dy;                          /* Q8 */
  int L = isqrt32((uint32_t)L2);                            /* Q4 */
  uint32_t inv = L ? (1u << 24) / (uint32_t)L : 0;          /* Q20 of 1/L(Q4) */
  uint32_t far2 = (uint32_t)((hw + 8) * (hw + 8));
  uint32_t near2 = hw > 8 ? (uint32_t)((hw - 8) * (hw - 8)) : 0;
  for (int j = by0; j < by1; j++) {
    int py = j * 16 + 8 - y0;
    sv_color_t *p = P(bx0, j);
    for (int i = bx0; i < bx1; i++, p++) {
      int px = i * 16 + 8 - x0, d;
      int32_t s = px * dx + py * dy;                       /* projection, Q8 */
      if (!L || s <= 0 || s >= L2) {                      /* past an end: round cap */
        int ex = px, ey = py;
        if (L && s >= L2) { ex = px - dx; ey = py - dy; }
        uint32_t q = (uint32_t)(ex * ex + ey * ey);
        if (q >= far2) continue;                            /* outside the cap */
        d = q <= near2 ? 0 : isqrt32(q);                    /* root only on the soft edge */
      }
      else { int32_t cr = px * dy - py * dx; if (cr < 0) cr = -cr; d = (int)(((int64_t)cr * inv) >> 24); }
      int cov = hw + 8 - d;                                 /* Q4 */
      if (cov <= 0) continue;
      *p = sv_mix(*p, c, cov >= 16 ? a : (uint8_t)(cov * a >> 4));
    }
  }
}

void sv_line(float fx0, float fy0, float fx1, float fy1, float wd, sv_color_t c, uint8_t a) {
  line_q4((int)(fx0 * 16), (int)(fy0 * 16), (int)(fx1 * 16), (int)(fy1 * 16), (int)(wd * 8), c, a);
}

/* A trace. glow adds the soft halo of the Shack look underneath. */
/* Trace points in 1/16 px, converted once and reused on every tile while the
   points are unchanged; segments that miss the tile are skipped with integer
   compares, so a long trace costs little on tiles it does not cross. */
#define PL_MAX 320
static int16_t pl_q[2 * PL_MAX];
static const float *pl_src; static int pl_n; static uint32_t pl_sum;
static void pl_segments(int n, int hw, sv_color_t c, uint8_t a) {
  int ext = ((hw >> 4) + 2) * 16;
  int tx0 = sv_tile.x * 16 - ext, tx1 = (sv_tile.x + sv_tile.w) * 16 + ext;
  int ty0 = sv_tile.y * 16 - ext, ty1 = (sv_tile.y + sv_tile.h) * 16 + ext;
  for (int k = 1; k < n; k++) {
    int x0 = pl_q[2 * k - 2], y0 = pl_q[2 * k - 1], x1 = pl_q[2 * k], y1 = pl_q[2 * k + 1];
    if ((x0 < tx0 && x1 < tx0) || (x0 > tx1 && x1 > tx1) || (y0 < ty0 && y1 < ty0) || (y0 > ty1 && y1 > ty1)) continue;
    line_q4(x0, y0, x1, y1, hw, c, a);
  }
}
void sv_polyline(const float *xy, int n, float wd, sv_color_t c, int glow) {
  if (n > PL_MAX) n = PL_MAX;
  uint32_t sum = 0;
  const uint32_t *w = (const uint32_t *)(const void *)xy;
  for (int i = 0; i < 2 * n; i++) sum = (sum << 1 | sum >> 31) ^ w[i];
  if (xy != pl_src || n != pl_n || sum != pl_sum) {
    for (int i = 0; i < 2 * n; i++) { float v = xy[i] * 16; pl_q[i] = (int16_t)(v < -32000 ? -32000 : v > 32000 ? 32000 : v); }
    pl_src = xy; pl_n = n; pl_sum = sum;
  }
  if (glow && sv_th->glass) pl_segments(n, (int)((wd + 6) * 8), c, 34);
  pl_segments(n, (int)(wd * 8), c, 255);
}

/* Ring of radius r, optionally only inside a clip circle. Each row costs two
   square roots to find where the ring crosses it; only those pixels are
   tested, so large Smith chart circles stay cheap. */
void sv_ring(float fcx, float fcy, float fr, float wd, sv_color_t c, uint8_t a, float kx, float ky, float kr) {
  int cx = (int)(fcx * 16), cy = (int)(fcy * 16), r = (int)(fr * 16), hw = (int)(wd * 8);
  int ro = r + hw + 16, ri = r - hw - 16;
  int by0 = (cy - ro) / 16 - 1, by1 = (cy + ro) / 16 + 2, bx0 = (cx - ro) / 16 - 1, bx1 = (cx + ro) / 16 + 2;
  int kcx = (int)(kx * 16), kcy = (int)(ky * 16), kr2 = kr > 0 ? (int)(kr * 16) : 0;
  if (kr2) {
    if (by0 < (kcy - kr2) / 16 - 1) by0 = (kcy - kr2) / 16 - 1;
    if (by1 > (kcy + kr2) / 16 + 2) by1 = (kcy + kr2) / 16 + 2;
    if (bx0 < (kcx - kr2) / 16 - 1) bx0 = (kcx - kr2) / 16 - 1;
    if (bx1 > (kcx + kr2) / 16 + 2) bx1 = (kcx + kr2) / 16 + 2;
  }
  if (!clip(&bx0, &by0, &bx1, &by1)) return;
  for (int j = by0; j < by1; j++) {
    int dy = j * 16 + 8 - cy, ady = dy < 0 ? -dy : dy;
    if (ady >= ro) continue;
    int xo = isqrt32((uint32_t)(ro * ro - dy * dy)), xi = (ri > 0 && ady < ri) ? isqrt32((uint32_t)(ri * ri - dy * dy)) : -1;
    for (int side = -1; side <= 1; side += 2) {
      int a0, a1;                                           /* pixel range for this side */
      if (side < 0) { a0 = (cx - xo) / 16 - 1; a1 = xi >= 0 ? (cx - xi) / 16 + 1 : (cx + xo) / 16 + 1; }
      else { if (xi < 0) break; a0 = (cx + xi) / 16 - 1; a1 = (cx + xo) / 16 + 1; }
      if (a0 < bx0) a0 = bx0;
      if (a1 > bx1) a1 = bx1;
      for (int i = a0; i < a1; i++) {
        int dx = i * 16 + 8 - cx;
        int d = isqrt32((uint32_t)(dx * dx + dy * dy)) - r; if (d < 0) d = -d;
        int cov = hw + 8 - d;
        if (cov <= 0) continue;
        if (kr2) { int ex = i * 16 + 8 - kcx, ey = j * 16 + 8 - kcy; if ((uint32_t)(ex * ex + ey * ey) > (uint32_t)(kr2 * kr2)) continue; }
        sv_color_t *p = P(i, j); *p = sv_mix(*p, c, cov >= 16 ? a : (uint8_t)(cov * a >> 4));
      }
    }
  }
}

void sv_disc(float cx, float cy, float r, sv_color_t c, uint8_t a) {
  int bx0 = (int)floorf(cx - r - 1), bx1 = (int)ceilf(cx + r + 1), by0 = (int)floorf(cy - r - 1), by1 = (int)ceilf(cy + r + 1);
  if (!clip(&bx0, &by0, &bx1, &by1)) return;
  for (int j = by0; j < by1; j++) for (int i = bx0; i < bx1; i++) {
    float dx = i + .5f - cx, dy = j + .5f - cy, cov = r + .5f - sqrtf(dx * dx + dy * dy);
    if (cov <= 0) continue;
    sv_color_t *p = P(i, j); *p = sv_mix(*p, c, cov >= 1 ? a : (uint8_t)(cov * a));
  }
}

void sv_tri(float x0, float y0, float x1, float y1, float x2, float y2, sv_color_t c) {
  int bx0 = (int)floorf(fminf(x0, fminf(x1, x2))), bx1 = (int)ceilf(fmaxf(x0, fmaxf(x1, x2)));
  int by0 = (int)floorf(fminf(y0, fminf(y1, y2))), by1 = (int)ceilf(fmaxf(y0, fmaxf(y1, y2)));
  if (!clip(&bx0, &by0, &bx1, &by1)) return;
  float A = (x1 - x0) * (y2 - y0) - (x2 - x0) * (y1 - y0);
  if (A == 0) return;
  for (int j = by0; j < by1; j++) for (int i = bx0; i < bx1; i++) {
    int in = 0;
    for (int s = 0; s < 4; s++) {   /* 4 sub-samples for smooth edges */
      float px = i + .25f + .5f * (s & 1), py = j + .25f + .5f * (s >> 1);
      float w0 = ((x1 - px) * (y2 - py) - (x2 - px) * (y1 - py)) / A;
      float w1 = ((x2 - px) * (y0 - py) - (x0 - px) * (y2 - py)) / A;
      if (w0 >= 0 && w1 >= 0 && w0 + w1 <= 1) in++;
    }
    if (in) { sv_color_t *p = P(i, j); *p = sv_mix(*p, c, (uint8_t)(in * 64 - 1)); }
  }
}

/* ---- text ---- */
/* Next character of a string: plain ASCII, the two built-in extras (0x7f ohm,
   0x80 middle dot) as single bytes, or a UTF-8 sequence. */
static uint32_t next_cp(const char **ps) {
  const unsigned char *p = (const unsigned char *)*ps;
  uint32_t c = *p++;
  if (c >= 0xC0) {
    int n = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : 1;
    c &= n == 3 ? 0x07 : n == 2 ? 0x0F : 0x1F;
    while (n-- && (*p & 0xC0) == 0x80) c = (c << 6) | (*p++ & 0x3F);
    if (c == 0xB7) c = 0x80;                /* middle dot: the built-in one */
    else if (c == 0x3A9) c = 0x7F;          /* ohm */
  }
  *ps = (const char *)p;
  return c;
}
/* The glyph for a character, and where its pixels are. */
/* bits == 0 asks for the advance only (no file read for language glyphs). */
static const sv_glyph_t *glyph(const sv_font_t *f, uint32_t ch, const uint8_t **bits) {
  if (ch >= 0x81) {                          /* not in the built-in fonts: the language file */
    const sv_glyph_t *g = sv_lang_glyph(f, ch, bits);
    if (g) return g;
    ch = '?';
  }
  if (ch >= 'a' && ch <= 'z' && f->last < 'a') ch -= 32;   /* Statio Block is capitals only */
  if (ch < f->first || ch > f->last) ch = ' ';
  if (ch < f->first) return 0;
  const sv_glyph_t *g = &f->glyphs[ch - f->first];
  if (bits) *bits = f->bits + g->off;
  return g;
}
int sv_text_w(const sv_font_t *f, const char *s) {
  int w = 0;
  s = sv_tr(s);
  while (*s && *s != '\n') { const sv_glyph_t *g = glyph(f, next_cp(&s), 0); if (g) w += g->adv; }
  return w;
}
int sv_text(const sv_font_t *f, int x, int y, const char *s, sv_color_t c, int align) {
  s = sv_tr(s);
  int w = sv_text_w(f, s);
  if (align == 1) x -= w / 2; else if (align == 2) x -= w;
  if (!sv_tile_hit(x - 4, y - 14, w + 8, f->height + 22)) return w;   /* room for accents and descenders */
  while (*s && *s != '\n') {
    const uint8_t *b = 0;
    uint32_t cp = next_cp(&s);
    const sv_glyph_t *g = glyph(f, cp, 0);
    if (!g) continue;
    int adv = g->adv;
    if (cp >= 0x81) {                        /* fetch the pixels only where the cell meets the tile */
      if (!sv_tile_hit(x - 2, y - 14, adv + 4, f->height + 22)) { x += adv; continue; }
      g = glyph(f, cp, &b);
      if (!g) { x += adv; continue; }
    } else glyph(f, cp, &b);
    if (g->w && sv_tile_hit(x + g->x, y + g->y, g->w, g->h)) {
      int rle = f->rle && g >= f->glyphs && g <= f->glyphs + (f->last - f->first), run = 0, v = 0;   /* the language file's glyphs are never runs */
      for (int j = 0; j < g->h; j++) for (int i = 0; i < g->w; i++) {
        if (rle) {
          if (!run) { v = *b >> 4; run = *b++ & 15; if (!run) run = *b++ + 16; }
          run--;
        } else { int k = j * g->w + i; v = (b[k >> 1] >> ((k & 1) ? 0 : 4)) & 15; }
        if (v) put(x + g->x + i, y + g->y + j, c, (uint8_t)(v * 17));
      }
    }
    x += adv;
  }
  return w;
}
/* Text over several lines, split at "\n" after translation. Returns the lines drawn. */
int sv_lines(const sv_font_t *f, int x, int y, int lh, const char *s, sv_color_t c) {
  int n = 0;
  s = sv_tr(s);
  for (;;) {
    sv_text(f, x, y + n * lh, s, c, 0);
    n++;
    while (*s && *s != '\n') s++;
    if (!*s) break;
    s++;
  }
  return n;
}
