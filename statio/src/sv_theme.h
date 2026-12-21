/* STATIO VNA firmware: display colors (the STATIO palettes and light modes).
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#ifndef SV_THEME_H
#define SV_THEME_H
#include "sv_gfx.h"

typedef struct {
  const char *name;
  sv_color_t c0, c1, c2, c3, c4, c5;   /* recess, panel, hairline, text 2, accent, text */
  sv_color_t acct, hot, vio, ok, cau, bad, ontag;
  sv_color_t panel, edge, focus_fill, plot, grid, band, bar_top, bar_bot;
  uint8_t panel_a, plot_a, glass;
  uint8_t cut;                         /* 1: plates with the top-left and bottom-right corners cut at 45 degrees */
  sv_color_t onacc;                    /* text on an accent fill */
} sv_theme_t;

/* The STATIO palettes, the same six role colors the station's desktop uses:
   carbon, graphite, deep olive, field olive, sand, light sand. */
enum { SV_PAL_FIELD, SV_PAL_DESERT, SV_PAL_WOODLAND, SV_PAL_NAVY, SV_PAL_URBAN, SV_PAL_DAYLIGHT, SV_PAL_NEBULA, SV_PAL_SIGNAL, SV_PAL_COUNT };
/* The light it is used in: the palette as it is, dim red for night vision, or high contrast for sun. */
enum { SV_LIGHT_NORMAL, SV_LIGHT_NIGHT, SV_LIGHT_SUN, SV_LIGHT_COUNT };
extern const char *const sv_pal_names[SV_PAL_COUNT];
extern const char *const sv_light_names[SV_LIGHT_COUNT];
extern const sv_theme_t *sv_th;
void sv_theme_set(int palette, int light);

/* Paint the backdrop behind everything (gradient with the cyan and violet glows in Shack). */
void sv_backdrop(void);

#endif
