/* STATIO VNA firmware: display colors. The STATIO palettes (Field is the
   default) and the night and sun modes, built from six role colors.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include "sv_theme.h"

/* Role colors per palette, the same values as the station's display settings. */
static const uint32_t PAL[SV_PAL_COUNT][6] = {
  {0x080A08, 0x2E3128, 0x55583B, 0x85895A, 0xC6B184, 0xE8D3A5},   /* Field */
  {0x120F0A, 0x3A3124, 0x6E5C40, 0xA88E66, 0xD8C39B, 0xF2E6CC},   /* Desert */
  {0x060906, 0x1F2B1F, 0x354A31, 0x5F7A4A, 0xA9B87F, 0xD8E2B8},   /* Woodland */
  {0x05080C, 0x1D2731, 0x34475A, 0x5F7A92, 0xA9BFD0, 0xDCE7EF},   /* Navy */
  {0x0A0A0B, 0x28292B, 0x46494C, 0x7A7E82, 0xC2C4C2, 0xE8E9E6},   /* Urban */
  {0xFAFAFC, 0xECECF0, 0xD6D6DC, 0x8E8E96, 0x1F6FD1, 0x1C1C1E},   /* Daylight */
  {0x07060F, 0x1C1830, 0x3A2F63, 0x6B5BA8, 0xB79CF2, 0xE6DBFF},   /* Nebula */
  {0x0E1014, 0x1F232B, 0x0B6F94, 0x5E6A80, 0x2BD9FE, 0xEEF1F6},   /* Signal: the STATIO bright window style */
};
/* Night and sun are the same whatever the palette. */
static const uint32_t NIGHT[6] = {0x000000, 0x1A0705, 0x38100B, 0x6E1A12, 0xA3281C, 0xC23324};
static const uint32_t SUN[6]   = {0xFFFFFF, 0xE6E3D8, 0xC9CBAF, 0x4A4D30, 0x1E1C12, 0x000000};
const char *const sv_pal_names[SV_PAL_COUNT] = {"FIELD", "DESERT", "WOODLAND", "NAVY", "URBAN", "DAYLIGHT", "NEBULA", "SIGNAL"};
const char *const sv_light_names[SV_LIGHT_COUNT] = {"NORMAL", "NIGHT", "SUN"};

static sv_theme_t cur;
const sv_theme_t *sv_th = &cur;

/* Every color on screen comes from the six roles, so a palette changes only
   colors, never shapes. Pass, caution and fail keep their meaning in every
   palette: darker on a light palette, red-shifted at night. */
void sv_theme_set(int palette, int light) {
  if (palette < 0 || palette >= SV_PAL_COUNT) palette = SV_PAL_FIELD;
  if (light < 0 || light >= SV_LIGHT_COUNT) light = SV_LIGHT_NORMAL;
  const uint32_t *p = light == SV_LIGHT_NIGHT ? NIGHT : light == SV_LIGHT_SUN ? SUN : PAL[palette];
  sv_color_t K = SV_HEX(p[0]), G = SV_HEX(p[1]), D = SV_HEX(p[2]), F = SV_HEX(p[3]), S = SV_HEX(p[4]), L = SV_HEX(p[5]);
  uint32_t k = p[0];
  int lite = (((k >> 16) & 0xFF) * 54 + ((k >> 8) & 0xFF) * 183 + (k & 0xFF) * 19) >> 8 > 128;
  sv_theme_t *t = &cur;
  t->name = light == SV_LIGHT_NORMAL ? sv_pal_names[palette] : sv_light_names[light];
  t->c0 = K; t->c1 = G; t->c2 = D; t->c3 = sv_mix(F, L, 100); t->c4 = S; t->c5 = L;
  t->acct = L; t->vio = sv_mix(F, L, 77); t->ontag = K; t->onacc = K;
  if (light == SV_LIGHT_NIGHT) {
    t->hot = SV_HEX(0xd85a4e); t->ok = SV_HEX(0xa86a5c); t->cau = SV_HEX(0xc98d84); t->bad = SV_HEX(0xd85a4e);
  } else if (lite) {
    t->hot = SV_HEX(0xc2410c); t->ok = SV_HEX(0x157f45); t->cau = SV_HEX(0x9a6a05); t->bad = SV_HEX(0xc62f22);
  } else if (palette == SV_PAL_SIGNAL) {     /* Signal's own status colors */
    t->hot = SV_HEX(0xff8a3d); t->ok = SV_HEX(0xb8f250); t->cau = SV_HEX(0xffc53d); t->bad = SV_HEX(0xff5252);
  } else {
    t->hot = SV_HEX(0xd9822b); t->ok = SV_HEX(0x9db35e); t->cau = SV_HEX(0xd9a441); t->bad = SV_HEX(0xc9533e);
  }
  t->panel = sv_mix(K, G, 140);
  t->edge = lite ? sv_mix(D, F, 128) : D;
  t->focus_fill = sv_mix(G, D, 77);
  t->plot = sv_mix(K, G, 26);
  t->grid = lite ? D : sv_mix(K, G, 180);
  t->band = S;
  t->bar_top = sv_mix(K, G, 128);
  t->bar_bot = sv_mix(K, G, 64);
  t->panel_a = 255; t->plot_a = 255; t->glass = 0; t->cut = 1;
}

/* Glass backdrop (kept for a glass theme; the STATIO palettes paint a flat
   carbon): vertical gunmetal gradient, a cyan glow from the top right and
   a violet glow from the bottom left. Computed per
   pixel with a squared-distance falloff (no square roots). */
static int isqrt_u32(uint32_t v) {
  uint32_t r = 0, b = 1u << 30;
  while (b > v) b >>= 2;
  while (b) { if (v >= r + b) { v -= r + b; r = (r >> 1) + b; } else r >>= 1; b >>= 2; }
  return (int)r;
}
void sv_backdrop(void) {
  const sv_theme_t *t = sv_th;
  if (!t->glass) { sv_fill(sv_tile.x, sv_tile.y, sv_tile.w, sv_tile.h, t->c0); return; }
  const sv_color_t top = SV_HEX(0x12161d), bot = SV_HEX(0x0b0e13), cy = SV_HEX(0x34cbe8), vi = SV_HEX(0xb98bff);
  /* Two faint radial glows on a vertical gradient. In RGB565 each glow only
     has four visible steps, so each row is a few solid runs: the run edges
     come from one square root per step per row, then plain fills. */
  static const int32_t D1[4] = {79411, 58235, 37058, 15882};   /* cyan: 34 * (1 - d / 90000), steps of 8 */
  static const int32_t D2[4] = {69333, 48000, 26666, 5333};    /* violet: 30 * (1 - d / 80000) */
  const int C1 = 700, C2 = -60;                                /* glow centres in x */
  int tx0 = sv_tile.x, tx1 = sv_tile.x + sv_tile.w;
  for (int j = 0; j < sv_tile.h; j++) {
    int y = sv_tile.y + j;
    sv_color_t row = sv_mix(top, bot, (uint8_t)(y * 255 / (SV_LCD_H - 1)));
    int32_t r1 = (int32_t)(y + 50) * (y + 50), r2 = (int32_t)(y - 540) * (y - 540);
    int w1[4], w2[4];                                          /* half widths, -1 when the step is absent */
    for (int m = 0; m < 4; m++) {
      w1[m] = D1[m] > r1 ? isqrt_u32((uint32_t)(4 * (D1[m] - r1))) : -1;
      w2[m] = D2[m] > r2 ? isqrt_u32((uint32_t)(4 * (D2[m] - r2))) : -1;
    }
    sv_color_t *p = sv_tile.px + j * sv_tile.w;
    int x = tx0;
    while (x < tx1) {
      int k1 = 0, k2 = 0, nx = tx1, d1 = x - C1, d2 = x - C2;
      for (int m = 0; m < 4; m++) {
        if (w1[m] >= 0) { if (d1 >= -w1[m] && d1 <= w1[m]) { k1++; if (C1 + w1[m] + 1 < nx) nx = C1 + w1[m] + 1; } else if (d1 < -w1[m] && C1 - w1[m] < nx) nx = C1 - w1[m]; }
        if (w2[m] >= 0) { if (d2 >= -w2[m] && d2 <= w2[m]) { k2++; if (C2 + w2[m] + 1 < nx) nx = C2 + w2[m] + 1; } else if (d2 < -w2[m] && C2 - w2[m] < nx) nx = C2 - w2[m]; }
      }
      sv_color_t c = sv_mix(sv_mix(row, cy, (uint8_t)(k1 * 8)), vi, (uint8_t)(k2 * 8));
      if (nx > tx1) nx = tx1;
      for (int i = x; i < nx; i++) *p++ = c;
      x = nx;
    }
  }
}
