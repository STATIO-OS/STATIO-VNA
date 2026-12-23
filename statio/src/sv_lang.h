/* STATIO VNA firmware: languages.
 *
 * English is built in. Other languages come from STATIO.LNG on the unit's
 * disk: choosing one copies its text into a reserved area of the MCU's own
 * flash, and the letters English does not need (accents, Chinese, Japanese)
 * are read from the file as they are drawn, through a small cache.
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio. GPL-3.0.
 */
#ifndef SV_LANG_H
#define SV_LANG_H

#include <stdint.h>
#include "sv_gfx.h"

enum { SV_LANG_EN, SV_LANG_ES, SV_LANG_DE, SV_LANG_FR, SV_LANG_ZH, SV_LANG_JA, SV_LANG_IT, SV_LANG_PT, SV_LANG_COUNT };

/* The text in the current language for an English string; the English
   string itself when there is no translation. */
const char *sv_tr(const char *en);
#define _(s) sv_tr(s)

/* A template with %1 and %2 filled in, cut to fit n bytes. */
void sv_tfmt(char *d, int n, const char *tmpl, const char *a1, const char *a2);
void sv_tfmt4(char *d, int n, const char *tmpl, const char *a1, const char *a2, const char *a3, const char *a4);
#define TF(buf, tmpl, a1, a2) sv_tfmt((buf), (int)sizeof(buf), sv_tr(tmpl), (a1), (a2))

int         sv_lang_current(void);
const char *sv_lang_name(int lang);          /* each language's own name, UTF-8 */
int         sv_lang_available(void);         /* 1 when STATIO.LNG is on the disk */

/* Switch language. 0 done; -1 no language file; -2 the file does not hold
   this language or could not be installed (English stays). */
int  sv_lang_select(int lang);
/* At start: reopen the language file and keep the chosen language. */
void sv_lang_boot(int lang);

/* Glyphs the built-in fonts do not have. Returns 0 when there is none. */
const sv_glyph_t *sv_lang_glyph(const sv_font_t *f, uint32_t cp, const uint8_t **bits);

#endif
