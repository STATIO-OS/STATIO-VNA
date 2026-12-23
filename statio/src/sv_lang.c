/* STATIO VNA firmware: languages.
 *
 * STATIO.LNG holds, for each language, an "area" (header, string table,
 * character lists, advances, text) and the glyph slabs for the characters
 * the built-in fonts do not have, one fixed-size slot per character per font.
 * Choosing a language copies its area into the reserved flash the port
 * provides; glyphs stay in the file and are read through a small cache.
 * A separate "names" set carries the glyphs for each language's own name, so
 * the language list can always be shown.
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio. GPL-3.0.
 */
#include <string.h>
#include "sv_lang.h"
#include "sv_port.h"

#define NF 9                                   /* built-in fonts, by sv_font_t.id */
#define MAGIC_PACK 0x504C5653u                 /* "SVLP" */
#define MAGIC_AREA 0x414C5653u                 /* "SVLA" */

typedef struct {
  uint32_t magic, pack_id;
  uint8_t lang, nfonts; uint16_t nstr;
  uint16_t nlat, ncjk;
  uint32_t glyph_base;                         /* absolute offset of this set's slabs in the file */
  uint32_t total;                              /* bytes in this area */
  uint32_t hash_off, soff_off, latcp_off, cjkcp_off, latadv_off, blob_off;
  uint16_t slot[NF]; uint8_t cjk_adv[NF]; uint8_t pad;
  uint32_t font_off[NF];                       /* from glyph_base */
} area_t;

typedef struct {
  uint32_t magic, pack_id;
  uint16_t version, nlang;
  uint32_t names_off, names_len;
  struct { char code[4]; uint32_t off, len; } lang[8];
} pack_t;

static const char *const NAMES[SV_LANG_COUNT] = {
  "ENGLISH", "ESPA\xC3\x91OL", "DEUTSCH", "FRAN\xC3\x87" "AIS", "\xE4\xB8\xAD\xE6\x96\x87", "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E",
  "ITALIANO", "PORTUGU\xC3\x8AS"
};

static int cur;                                /* SV_LANG_* in use */
static const area_t *A;                        /* the installed area, when cur != EN */
static uint32_t pack_id;
static int have_pack;
static uint8_t names_buf[320] __attribute__((aligned(4)));
static const area_t *N;                        /* names set, in RAM */

/* ------------------------------------------------------------ text */
static uint32_t fnv(const char *s) {
  uint32_t h = 2166136261u;
  while (*s) { h ^= (uint8_t)*s++; h *= 16777619u; }
  return h;
}
/* A key may carry a context, "\x1f" ctx "\x1f" text, where one English word
   needs two translations (OPEN the screen, OPEN the standard). */
const char *sv_tr(const char *en) {
  if (!en || !*en) return en;
  const char *plain = en;
  if (*en == '\x1f') { const char *q = strchr(en + 1, '\x1f'); if (q) plain = q + 1; }
  if (!A) return plain;
  const uint32_t *hs = (const uint32_t *)((const uint8_t *)A + A->hash_off);
  uint32_t h = fnv(en);
  int lo = 0, hi = A->nstr - 1;
  while (lo <= hi) {
    int m = (lo + hi) >> 1;
    if (hs[m] == h) {
      const uint16_t *so = (const uint16_t *)((const uint8_t *)A + A->soff_off);
      return (const char *)A + A->blob_off + so[m];
    }
    if (hs[m] < h) lo = m + 1; else hi = m - 1;
  }
  return plain;
}
static void put_s(char **d, char *e, const char *s) { while (s && *s && *d < e) *(*d)++ = *s++; }
/* Cut a string that was filled to the brim back to a whole UTF-8 character. */
static void trim_utf8(char *d, char *p) {
  char *q = p;
  while (q > d && ((uint8_t)q[-1] & 0xC0) == 0x80) q--;      /* continuation bytes */
  if (q > d && (uint8_t)q[-1] >= 0xC0) {                      /* the lead byte of a sequence */
    uint8_t c = (uint8_t)q[-1]; int need = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : 1;
    if (p - q < need) *(q - 1) = 0;                           /* incomplete: drop it */
  }
}
void sv_tfmt(char *d, int n, const char *t, const char *a1, const char *a2) {
  sv_tfmt4(d, n, t, a1, a2, 0, 0);
}
void sv_tfmt4(char *d, int n, const char *t, const char *a1, const char *a2, const char *a3, const char *a4) {
  char *p = d, *e = d + n - 1;
  while (*t && p < e) {
    if (t[0] == '%' && t[1] >= '1' && t[1] <= '4') {
      const char *a = t[1] == '1' ? a1 : t[1] == '2' ? a2 : t[1] == '3' ? a3 : a4;
      put_s(&p, e, a); t += 2;
    } else *p++ = *t++;
  }
  *p = 0;
  if (p == e) trim_utf8(d, p);
}

int sv_lang_current(void) { return cur; }
const char *sv_lang_name(int l) { return l >= 0 && l < SV_LANG_COUNT ? NAMES[l] : ""; }
int sv_lang_available(void) { return have_pack; }

/* ------------------------------------------------------------ install */
static int read_pack(pack_t *p) {
  if (sv_port_pack_size() < sizeof(pack_t)) return -1;
  if (sv_port_pack_read(0, p, sizeof *p) != 0 || p->magic != MAGIC_PACK) return -1;
  return 0;
}
static int area_ok(const area_t *a, int lang) {
  return a->magic == MAGIC_AREA && a->pack_id == pack_id && a->lang == lang && a->nfonts == NF &&
         a->total <= sv_port_lang_area_size();
}
static int install(const pack_t *p, int lang) {
  uint32_t off = p->lang[lang].off, len = p->lang[lang].len;
  if (!len || len > sv_port_lang_area_size()) return -2;
  if (sv_port_lang_area_erase() != 0) return -2;
  uint8_t buf[256] __attribute__((aligned(4)));
  for (uint32_t o = 0; o < len; o += sizeof buf) {
    uint32_t n = len - o < sizeof buf ? len - o : sizeof buf;
    if (sv_port_pack_read(off + o, buf, n) != 0) return -2;
    if (n & 1) buf[n++] = 0xFF;
    if (sv_port_lang_area_write(o, buf, n) != 0) return -2;
  }
  return area_ok((const area_t *)sv_port_lang_area(), lang) ? 0 : -2;
}
static void cache_clear(void);
int sv_lang_select(int lang) {
  if (lang < 0 || lang >= SV_LANG_COUNT) return -2;
  cache_clear();
  if (lang == SV_LANG_EN) { cur = SV_LANG_EN; A = 0; return 0; }
  pack_t p;
  if (read_pack(&p) != 0) { have_pack = 0; cur = SV_LANG_EN; A = 0; return -1; }
  pack_id = p.pack_id;
  const area_t *a = (const area_t *)sv_port_lang_area();
  if (!area_ok(a, lang)) {
    A = 0;                                     /* the area is about to change under us */
    if (install(&p, lang) != 0) { cur = SV_LANG_EN; return -2; }
  }
  A = (const area_t *)sv_port_lang_area(); cur = lang;
  return 0;
}
void sv_lang_boot(int lang) {
  pack_t p;
  have_pack = read_pack(&p) == 0;
  N = 0; A = 0; cur = SV_LANG_EN;
  if (!have_pack) return;
  pack_id = p.pack_id;
  if (p.names_len && p.names_len <= sizeof names_buf && sv_port_pack_read(p.names_off, names_buf, p.names_len) == 0 &&
      ((const area_t *)names_buf)->magic == MAGIC_AREA)
    N = (const area_t *)names_buf;
  if (lang != SV_LANG_EN) sv_lang_select(lang);
}

/* ------------------------------------------------------------ glyphs */
/* Direct-mapped caches by slot size. A slot holds the 8-byte record (w, h,
   x, y, adv) and the 4-bit pixels, exactly as it sits in the file. */
#define PA_N 20
#define PA_SZ 152
#define PB_N 6
#define PB_SZ 216
#define PC_N 2
#define PC_SZ 992
static uint8_t pa[PA_N][PA_SZ] __attribute__((aligned(4)));
static uint8_t pb[PB_N][PB_SZ] __attribute__((aligned(4)));
static uint8_t pc[PC_N][PC_SZ] __attribute__((aligned(4)));
static uint32_t ka[PA_N], kb[PB_N], kc[PC_N];
static void cache_clear(void) { memset(ka, 0, sizeof ka); memset(kb, 0, sizeof kb); memset(kc, 0, sizeof kc); }

static int find(const uint16_t *t, int n, uint32_t cp) {
  int lo = 0, hi = n - 1;
  while (lo <= hi) { int m = (lo + hi) >> 1; if (t[m] == cp) return m; if (t[m] < cp) lo = m + 1; else hi = m - 1; }
  return -1;
}
/* Index of cp in a set (Latin-type first, then CJK), or -1. */
static int lookup(const area_t *a, uint32_t cp, int *is_cjk) {
  if (!a || cp > 0xFFFF) return -1;
  int i = find((const uint16_t *)((const uint8_t *)a + a->latcp_off), a->nlat, cp);
  if (i >= 0) { *is_cjk = 0; return i; }
  i = find((const uint16_t *)((const uint8_t *)a + a->cjkcp_off), a->ncjk, cp);
  if (i >= 0) { *is_cjk = 1; return a->nlat + i; }
  return -1;
}

const sv_glyph_t *sv_lang_glyph(const sv_font_t *f, uint32_t cp, const uint8_t **bits) {
  static sv_glyph_t g;
  int fid = f->id, cjk = 0, src = 0, idx = -1;
  const area_t *a = 0;
  if (fid >= NF) return 0;
  if (A) { idx = lookup(A, cp, &cjk); a = A; }
  if (idx < 0 && N) { idx = lookup(N, cp, &cjk); a = N; src = 1; }
  if (idx < 0 || !a->slot[fid]) return 0;
  memset(&g, 0, sizeof g);
  g.adv = cjk ? a->cjk_adv[fid] : ((const uint8_t *)a + a->latadv_off)[fid * a->nlat + idx];
  if (!bits) return &g;                        /* width only */

  uint32_t sz = a->slot[fid], key = 0x80000000u | (uint32_t)src << 30 | (uint32_t)fid << 24 | (uint32_t)idx;
  uint8_t *slot; uint32_t *k;
  if (sz <= PA_SZ) { int e = (idx * 7 + fid * 5) % PA_N; slot = pa[e]; k = &ka[e]; }
  else if (sz <= PB_SZ) { int e = (idx * 5 + fid) % PB_N; slot = pb[e]; k = &kb[e]; }
  else if (sz <= PC_SZ) { int e = (idx + fid) % PC_N; slot = pc[e]; k = &kc[e]; }
  else return 0;
  if (*k != key) {
    if (sv_port_pack_read(a->glyph_base + a->font_off[fid] + (uint32_t)idx * sz, slot, sz) != 0) return 0;
    *k = key;
  }
  g.w = slot[0]; g.h = slot[1]; g.x = (int8_t)slot[2]; g.y = (int8_t)slot[3]; g.adv = slot[4];
  *bits = slot + 8;
  return &g;
}
