/* STATIO VNA firmware: the interface. Screens, softkeys, overlays and the
 * calibration wizard, drawn tile by tile in the STATIO look: the STATIO
 * palettes and the night and sun modes.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include <math.h>
#include <string.h>
#include "sv_ui.h"
#include "sv_gfx.h"
#include "sv_theme.h"
#include "sv_fonts.h"
#include "sv_port.h"
#include "sv_lang.h"

#define OHM "\x7f"
#define DOT " \x80 "

/* ------------------------------------------------------------------ data */
enum { G_HF, G_VU, G_SVC, G_LORA };
typedef struct { const char *id; uint8_t g; float lo, hi; } band_t;
static const band_t BANDS[] = {
  {"160M",G_HF,1.8f,2.0f},{"80M",G_HF,3.5f,4.0f},{"60M",G_HF,5.3305f,5.4065f},{"40M",G_HF,7.0f,7.3f},{"30M",G_HF,10.1f,10.15f},
  {"20M",G_HF,14.0f,14.35f},{"17M",G_HF,18.068f,18.168f},{"15M",G_HF,21.0f,21.45f},{"12M",G_HF,24.89f,24.99f},{"10M",G_HF,28.0f,29.7f},{"6M",G_HF,50,54},
  {"2M",G_VU,144,148},{"1.25M",G_VU,222,225},{"70CM",G_VU,420,450},{"33CM",G_VU,902,928},{"23CM",G_VU,1240,1300},
  {"CB",G_SVC,26.965f,27.405f},{"AIR",G_SVC,118,137},{"MURS",G_SVC,151.82f,154.6f},{"MARINE",G_SVC,156,162.025f},{"GMRS",G_SVC,462.55f,467.725f},
  {"LORA 433",G_LORA,433.05f,434.79f},{"LORA 868",G_LORA,863,870},{"LORA 915",G_LORA,902,928},
};
#define NB ((int)(sizeof BANDS / sizeof BANDS[0]))
/* Bands and cal ranges past what this analyzer sweeps stay listed but greyed. */
#define HARM5_MHZ 810.0f                  /* above this the analyzer works on the 5th harmonic */
static int band_ok(int i) { return BANDS[i].hi <= sv_port_fmax_mhz() + 1e-3f; }
static const char *GROUP_N[] = {"HF", "VHF/UHF", "SERVICE", "LORA"};
typedef struct { const char *n; float lo, hi; } calr_t;
static const calr_t CALR[4] = {{"HF ALL",1,60},{"VHF / UHF",100,500},{"LORA / 33CM",400,950},{"23CM",1200,1350}};
static int calr_ok(int i) { return CALR[i].lo < sv_port_fmax_mhz(); }
static float calr_hi(int i) { return CALR[i].hi < sv_port_fmax_mhz() ? CALR[i].hi : sv_port_fmax_mhz(); }
typedef struct { const char *n; float vf; } cable_t;
static const cable_t CABLES[] = {{"RG-58",.66f},{"RG-8X",.78f},{"RG-213",.66f},{"RG-316",.695f},{"LMR-240",.84f},{"LMR-400",.85f},{"1/2 HELIAX",.88f}};
#define NCAB 7

static sv_settings_t set;
static float target[NB], elem[NB];

/* --------------------------------------------------------------- state */
enum { V_SWR, V_RL, V_RX, V_SMITH, V_TRIM, NVIEW };
enum { F_LOG, F_SWR, F_SMITH, F_PHASE, F_RX };
enum { CS_RANGE, CS_ATTACH, CS_MEASURE, CS_ERROR, CS_DONE };
enum { OV_NONE, OV_EDIT, OV_LIST, OV_KEYPAD };

static int scr = SV_SCR_BOOT, focus, hold;
static int stack[6], sp;
static sv_sweep_t sw;                     /* latest sweep (points into firmware arrays) */
static int have_sw;
static sv_ant_t ant; static int ant_view; static sv_trimplan_t tp;
static int cab_view, cab_span = 30; static float dtf_db[SV_DTF_BINS]; static sv_fault_t faults[4]; static int nfault; static float dtf_res;
static int scan_g, scan_i; static struct { float swr, f, pct; uint8_t done; } scan_r[NB];
static int fl_want, fl_back; static float fl_lo = 1, fl_hi = 60, fl_mk, fl_lo0, fl_hi0; static sv_filter_t fl;   /* Filter Check; fl_back: ZOOM goes back to fl_lo0..fl_hi0 */
static float cu_lo, cu_hi;                /* Calibrate: the typed range */
static int na_s21, na_fmt; static float na_lo = 1, na_hi = 60, na_mk[3]; static int na_amk;
static struct { int stage, range, thru, iso, steps[5], nsteps, i, seen, pending, force; float lo, hi; char when[24]; } cw;
static struct { int type; const char *title, *unit; float *v, orig, lo, hi, steps[3]; int nsteps, si, dec;
  char eb[12]; int kf; const char *un[3]; float um[3]; int chain; } ed;   /* chain: START goes on to STOP */   /* keypad: typed text, key in focus, unit keys */
enum { KP_PLAIN, KP_FREQ, KP_LEN };
static void keypad(const char *title, const char *unit, float *v, float lo, float hi, float s0, float s1, float s2, int dec, int kind);
static int ov, list_sel;
static int is_meas(void) { return scr == SV_SCR_ANT || scr == SV_SCR_CABLE || scr == SV_SCR_NA || scr == SV_SCR_FILT; }   /* sweeps over and over, can be held */
static char toast_s[96]; static uint32_t toast_until;
static uint8_t dirty_all;
static uint8_t dirty_some;            /* number of areas in dirty_r that need painting */
static sv_rect_t dirty_r[4];
static void r_union(sv_rect_t *d, sv_rect_t r) {
  int x0 = d->x < r.x ? d->x : r.x, y0 = d->y < r.y ? d->y : r.y;
  int x1 = d->x + d->w > r.x + r.w ? d->x + d->w : r.x + r.w;
  int y1 = d->y + d->h > r.y + r.h ? d->y + d->h : r.y + r.h;
  d->x = (int16_t)x0; d->y = (int16_t)y0; d->w = (int16_t)(x1 - x0); d->h = (int16_t)(y1 - y0);
}
static void dirty_add(sv_rect_t r) {
  /* Separate areas are painted separately; overlapping ones merge. */
  for (int i = 0; i < dirty_some; i++) {
    sv_rect_t d = dirty_r[i];
    if (r.x < d.x + d.w && d.x < r.x + r.w && r.y < d.y + d.h && d.y < r.y + r.h) { r_union(&dirty_r[i], r); return; }
  }
  if (dirty_some < 4) { dirty_r[dirty_some++] = r; return; }
  r_union(&dirty_r[3], r);
}
/* One point buffer shared by every trace (the UI paints one thing at a time). */
static float XY[2 * (SV_DTF_BINS > SV_MAX_POINTS ? SV_DTF_BINS : SV_MAX_POINTS)];

/* ------------------------------------------------------------ helpers */
static void fmtf(char *b, float v, int dec) {          /* no printf float needed */
  char t[24]; int n = 0, neg = v < 0; if (neg) v = -v;
  float m = 1; for (int i = 0; i < dec; i++) m *= 10;
  unsigned long u = (unsigned long)(v * m + .5f), ip = (unsigned long)(u / (unsigned long)m), fp = (unsigned long)(u % (unsigned long)m);
  for (int i = 0; i < dec; i++) { t[n++] = (char)('0' + fp % 10); fp /= 10; }
  if (dec) t[n++] = '.';
  do { t[n++] = (char)('0' + ip % 10); ip /= 10; } while (ip);
  if (neg) t[n++] = '-';
  for (int i = 0; i < n; i++) b[i] = t[n - 1 - i];
  b[n] = 0;
}
static char *cat(char *d, const char *s) { while (*d) d++; while (*s) *d++ = *s++; *d = 0; return d; }
static void fmhz(char *b, float f) { fmtf(b, f, f < 1000 ? 3 : 2); }
/* An impedance part: 1 decimal, k above 10 k, M above 10 M (an open reads huge). */
static void fohm(char *b, float v) {
  float a = fabsf(v);
  if (a >= 1e7f) { fmtf(b, v / 1e6f, 1); cat(b, "M"); }
  else if (a >= 1e4f) { fmtf(b, v / 1e3f, 1); cat(b, "k"); }
  else fmtf(b, v, 1);
}
static void fzj(char *b, float r, float x) { char t[16]; fohm(b, r); cat(b, x < 0 ? " -j" : " +j"); fohm(t, fabsf(x)); cat(b, t); }
static void fswr(char *b, float s) { if (s >= 10) strcpy(b, ">10"); else fmtf(b, s, 2); }
static const char *const UNIT_N[SV_UNITS] = {"METERS", "FEET", "CM", "MM"};   /* by SV_U_* */
static void next_units(void) { static const uint8_t N[SV_UNITS] = {SV_U_CM, SV_U_M, SV_U_MM, SV_U_FT}; set.units = N[set.units]; }
/* A length split into number and unit. */
static void flen2(char *n, char *unit, float m) {
  float a = fabsf(m);
  if (set.units == SV_U_FT) { if (a * 39.37f < 24) { fmtf(n, m * 39.37f, 1); strcpy(unit, "IN"); } else { fmtf(n, m * 3.281f, 2); strcpy(unit, "FT"); } }
  else if (set.units == SV_U_MM) { fmtf(n, m * 1000, 0); strcpy(unit, "MM"); }
  else if (set.units == SV_U_CM || a < 1) { fmtf(n, m * 100, a < 10 ? 1 : 0); strcpy(unit, "CM"); }
  else { fmtf(n, m, 2); strcpy(unit, "M"); }
}
static void flen(char *b, float m) { char u[4]; flen2(b, u, m); cat(b, " "); cat(b, u); }
/* Same, with lowercase units for running text. */
static void flenl(char *b, float m) { flen(b, m); for (char *c = b; *c; c++) if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + 32); }
static const char *const ANT_N[3] = {"DIPOLE", "VERTICAL", "TELESCOPIC"};
/* Cable Test: a fault is not known to the millimeter, so MM reads in cm there. */
static int cab_cm(void) { return set.units == SV_U_CM || set.units == SV_U_MM; }
static float cab_k(void) { return set.units == SV_U_FT ? 3.281f : cab_cm() ? 100 : 1; }
static const char *cab_unit(void) { return cab_cm() ? UNIT_N[SV_U_CM] : UNIT_N[set.units]; }
static void fdist(char *b, float m) { fmtf(b, m * cab_k(), set.units == SV_U_FT ? 1 : cab_cm() ? 0 : 2); cat(b, set.units == SV_U_FT ? " ft" : cab_cm() ? " cm" : " m"); }
static int grade(float s) { return s <= 1.5f ? 0 : s <= 2 ? 1 : 2; }
static sv_color_t gcol(int g) { return g == 0 ? sv_th->ok : g == 1 ? sv_th->cau : sv_th->bad; }
static sv_color_t bigcol(int g) { return g == 0 ? sv_th->acct : g == 1 ? sv_th->cau : sv_th->bad; }
static void beep(int hz, int ms) { if (set.beep) sv_port_beep(hz, ms); }
static void toast(const char *s) { strncpy(toast_s, _(s), sizeof toast_s - 1); toast_until = sv_port_ms() + 1800; dirty_all = 1; }
static void sweep_range(const band_t *b, float *lo, float *hi) {
  float w = b->hi - b->lo, c = (b->lo + b->hi) / 2, m = w * .3f > c * .012f ? w * .3f : c * .012f;
  *lo = b->lo - m; *hi = b->hi + m;
  if (*lo < sv_port_fmin_mhz()) *lo = sv_port_fmin_mhz();
  if (*hi > sv_port_fmax_mhz()) *hi = sv_port_fmax_mhz();
}
static int npts(void) { return set.pts201 ? 201 : 101; }    /* the calibrated grid is 101; 201 is swept in two parts */
static const band_t *curband(void) { return &BANDS[set.band]; }
/* Settings plus the element length and target of the band in use. */
static void save_set(void) {
  float e = elem[set.band] * 1000 + .5f, t = target[set.band] * 1000 + .5f;
  set.elem_mm = (uint32_t)(e < 1 ? 1 : e > 200000 ? 200000 : e);
  set.target_khz = (uint32_t)t;
  sv_port_save_settings(&set);
}
static void ant_update(void) {
  sv_ant_analyze(&sw, curband()->lo, curband()->hi, set.limit, &ant);
  sv_trim_plan(&sw, &ant, target[set.band], set.limit, elem[set.band], &tp);
}

/* --------------------------------------------------------- navigation */
static void request(void);
static char cal_warn[96]; static int cal_misses(void);
static int cal_armed = -1;              /* Calibrate list: a first tap only picks the row */
static float meas_lo, meas_hi; static int have_meas;   /* the range last swept on a measuring screen */
static void go(int s, int push) {
  if (push && scr != SV_SCR_BOOT && scr != s && sp < 6) stack[sp++] = scr;
  scr = s; focus = 0; ov = OV_NONE; have_sw = 0; cal_armed = -1;
  if (s == SV_SCR_CAL) { cw.stage = CS_RANGE;
    if (cu_hi <= 0 && !sv_port_cal_slot_range(5, &cu_lo, &cu_hi)) { cu_lo = na_lo; cu_hi = na_hi; } }
  if (s == SV_SCR_SCAN) { scan_i = 0; for (int i = 0; i < NB; i++) scan_r[i].done = 0; }
  request(); dirty_all = 1;
}
static void back(void) {
  if (ov) { if (ov == OV_EDIT) *ed.v = ed.orig; ov = OV_NONE; dirty_all = 1;
    if (ed.chain == 2) { ed.chain = 0; have_sw = 0; request(); }        /* START was already set */
    return; }
  if (scr == SV_SCR_CAL && cw.stage != CS_RANGE) { cw.stage = CS_RANGE; toast("CALIBRATION CANCELLED"); return; }
  if (scr == SV_SCR_HOME) return;
  go(sp ? stack[--sp] : SV_SCR_HOME, 0);
}
static void home(void) { sp = 0; go(SV_SCR_HOME, 0); }

/* Ask the firmware for the sweep the current screen needs. */
/* The range the current screen sweeps: request() uses it, and so does the
   CAL tag, so the tag always names the calibration this sweep gets. Band
   Scan, once done, reports the range of the whole group. 0 when nothing. */
static int screen_range(float *lo, float *hi) {
  switch (scr) {
  case SV_SCR_ANT: sweep_range(curband(), lo, hi); return 1;
  case SV_SCR_CABLE:
    if (cab_view == 0) { float vf = CABLES[set.cable].vf, df = 299.792458f * vf / (2 * cab_span * 1.2f);
      *lo = 1; *hi = *lo + df * (npts() - 1); if (*hi > sv_port_fmax_mhz()) *hi = sv_port_fmax_mhz(); }
    else { *lo = 1; *hi = sv_port_fmax_mhz() < 500 ? sv_port_fmax_mhz() : 500; }
    return 1;
  case SV_SCR_SCAN: {
    while (scan_i < NB && (BANDS[scan_i].g != scan_g || !band_ok(scan_i))) scan_i++;
    if (scan_i < NB) { sweep_range(&BANDS[scan_i], lo, hi); return 1; }
    int any = 0; float a, b;
    for (int i = 0; i < NB; i++) if (BANDS[i].g == scan_g && band_ok(i)) {
      sweep_range(&BANDS[i], &a, &b); if (!any || a < *lo) *lo = a; if (!any || b > *hi) *hi = b; any = 1; }
    return any; }
  case SV_SCR_NA: *lo = na_lo; *hi = na_hi; return 1;
  case SV_SCR_FILT: *lo = fl_lo; *hi = fl_hi; return 1;
  default: return 0;
  }
}
static void request(void) {
  float lo, hi;
  if (ov != OV_NONE) { sv_port_pause(1); return; }   /* a pop-up is open: the screen gets every touch */
  if (screen_range(&lo, &hi)) { meas_lo = lo; meas_hi = hi; have_meas = 1; }
  sv_port_pause(hold);
  switch (scr) {
  case SV_SCR_ANT: screen_range(&lo, &hi); sv_port_sweep(lo, hi, npts(), 0); break;
  case SV_SCR_CABLE: screen_range(&lo, &hi); sv_port_sweep(lo, hi, npts(), 0); break;
  case SV_SCR_SCAN: screen_range(&lo, &hi); if (scan_i < NB) sv_port_sweep(lo, hi, 101, 0); else sv_port_pause(1); break;
  case SV_SCR_NA: sv_port_sweep(na_lo, na_hi, npts(), na_s21); break;
  case SV_SCR_FILT: sv_port_sweep(fl_lo, fl_hi, npts(), 1); break;
  default: sv_port_pause(1); break;
  }
}
/* Calibrate row to save slot: the typed range and THIS SWEEP share slot 5. */
static int cal_slot(int row) { return row == 6 ? 5 : row; }
/* Name of a saved slot for the CAL tag. Slot 4 holds one band: name the band
   whose sweep it was calibrated over. */
static const char *slot_name(int sl) {
  if (sl < 4) return CALR[sl].n;
  float a, b;
  if (sl == 5) return sv_port_cal_slot_range(5, &a, &b) && fabsf(a - na_lo) < 1e-3f && fabsf(b - na_hi) < 1e-3f ? "THIS SWEEP" : "CUSTOM RANGE";
  if (sv_port_cal_slot_range(4, &a, &b))
    for (int i = 0; i < NB; i++) { float x, y; sweep_range(&BANDS[i], &x, &y);
      if (x > a - .01f && x < a + .01f && y > b - .01f && y < b + .01f) return BANDS[i].id; }
  return "THIS BAND ONLY";
}

/* ------------------------------------------------------- layout */
#define ST_H 34
#define MAIN_Y 34
#define MAIN_W 646
#define MAIN_H 418
#define HINT_Y 452
static sv_rect_t R(int x, int y, int w, int h) { sv_rect_t r = {(int16_t)x, (int16_t)y, (int16_t)w, (int16_t)h}; return r; }
static sv_rect_t sk_rect(int i) { return R(651, 40 + i * 68, 144, 63); }

typedef struct { const char *k; char v[18]; uint8_t on, dis, act; } sk_t;
static sk_t SK[6]; static int nsk;
static int main_count(void);
static sv_rect_t main_rect(int i);
static int nfocus(void) { return main_count() + nsk; }
/* The key under a tap: the one it is on, or the nearest within a few pixels,
   so a finger on the gap between two keys still counts. */
#define NEAR 12
static int hit(sv_rect_t (*rect)(int), int n, int x, int y, int *off) {
  int best = -1;
  for (int i = 0; i < n; i++) { sv_rect_t r = rect(i); if (r.w <= 0) continue;
    int dx = x < r.x ? r.x - x : x >= r.x + r.w ? x - r.x - r.w + 1 : 0, dy = y < r.y ? r.y - y : y >= r.y + r.h ? y - r.y - r.h + 1 : 0, d = dx > dy ? dx : dy;
    if (d < *off) { *off = d; best = i; } }
  return best;
}
static int focused_main(int i) { return !ov && focus == i; }
static int focused_sk(int i) { return !ov && focus == main_count() + i; }

/* ---------------------------------------------------- drawing pieces */
static void mark(int x, int y, int s) {          /* STATIO signal mark */
  float k = s / 1024.f;
  sv_ring(x + 514 * k, y + 511 * k, 421 * k, 80 * k, sv_th->c2, 255, 0, 0, 0);
  sv_disc(x + 513 * k, y + 511 * k, 347 * k, sv_th->c1, 255);
  static const float P[] = {51.6f,520.4f,281,520.7f,298.5f,555.8f,351.5f,408.2f,428.5f,743.3f,512.3f,221.4f,586,703.8f,661.1f,409.4f,707.5f,555.9f,726.1f,519.8f,975.8f,519.7f};
  float xy[22]; for (int i = 0; i < 11; i++) { xy[2 * i] = x + P[2 * i] * k; xy[2 * i + 1] = y + P[2 * i + 1] * k; }
  sv_polyline(xy, 11, 44 * k > 1.2f ? 44 * k : 1.2f, sv_th->c4, 0);
}
static void metal_bar(int y, int h) {
  if (!sv_tile_hit(0, y, SV_LCD_W, h)) return;
  sv_vgrad(0, y, SV_LCD_W, h, sv_th->bar_top, sv_th->bar_bot);
  if (sv_th->glass) { sv_hline(0, SV_LCD_W, y, 0xFFFF, 40); sv_hline(0, SV_LCD_W, y + h - 1, 0x0000, 140); }
  else sv_hline(0, SV_LCD_W, y == 0 ? y + h - 1 : y, sv_th->c2, 255);
}
static int pill(int xr, int y, const char *s, sv_color_t dot) {  /* right-aligned at xr, returns left x */
  int w = sv_text_w(&sv_pc12, s) + 28, x = xr - w;
  sv_rrect(x, y, w, 22, 6, sv_th->c0, 200, sv_th->c2, 255);
  sv_disc(x + 12, y + 11, 4, dot, 255);
  sv_text(&sv_pc12, x + 21, y + 3, s, sv_th->c5, 0);
  return x;
}
/* Battery: percent from the cell voltage (single Li-ion cell, light load). */
static int batt_pct(int mv) {
  static const int16_t V[] = {3300, 3500, 3620, 3680, 3720, 3760, 3800, 3850, 3920, 4000, 4100, 4180};
  static const int8_t P[] = {0, 5, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
  if (mv <= 0) return -1;
  if (mv <= V[0]) return 0;
  for (int i = 1; i < 12; i++)
    if (mv <= V[i]) return P[i - 1] + (P[i] - P[i - 1]) * (mv - V[i - 1]) / (V[i] - V[i - 1]);
  return 100;
}
#define BAT_R R(620, 2, 150, 30)
/* Right-aligned at xr: a tank that empties left to right of its fill, with the
   percent beside it. Green, yellow under 20 %, red under 10 % with CHARGE. */
static int batt_gauge(int xr, int y) {
  int p = batt_pct(sv_port_battery_mv());
  sv_color_t c = p < 0 ? sv_th->c3 : p < 10 ? sv_th->bad : p < 20 ? sv_th->cau : sv_th->ok;
  char t[10];
  if (p < 0) strcpy(t, "--");
  else if (p < 10) strcpy(t, "CHARGE");
  else { fmtf(t, (float)p, 0); cat(t, "%"); }
  int tw = sv_text_w(&sv_pc12, t), w = 14 + 30 + 4 + 6 + tw + 12, x = xr - w;
  sv_rrect(x, y, w, 22, 6, sv_th->c0, 200, sv_th->c2, 255);
  int bx = x + 12, by = y + 5;
  sv_rrect(bx, by, 30, 12, 3, sv_th->c0, 0, sv_th->c4, 255);        /* tank */
  sv_fill(bx + 30, by + 4, 3, 4, sv_th->c4);                          /* nub */
  if (p > 0) { int fw = (26 * p + 50) / 100; if (fw < 2) fw = 2; sv_rrect(bx + 2, by + 2, fw, 8, 2, c, 255, c, 255); }
  sv_text(&sv_pc12, bx + 30 + 10, y + 3, t, p < 0 ? sv_th->c3 : p < 20 ? c : sv_th->c5, 0);
  return x;
}
/* top: the plot's top edge. A label that would climb over the chart title
   goes beside the triangle instead of above it. */
static void tri_marker(float x, float y, sv_rect_t r, const char *lab, sv_color_t c) {
  if (y < 30) y = 30;
  sv_tri(x, y - 3, x - 6, y - 13, x + 6, y - 13, c);
  if ((int)y - 29 >= r.y) sv_text(&sv_pc12, (int)x, (int)y - 29, lab, c, 1);
  else if ((int)x + 9 + sv_text_w(&sv_pc12, lab) <= r.x + r.w) sv_text(&sv_pc12, (int)x + 9, (int)y - 16, lab, c, 0);
  else sv_text(&sv_pc12, (int)x - 9, (int)y - 16, lab, c, 2);
}

/* status bar */
static void title_s(char *b) {
  static const char *T[] = {"", "STATIO VNA", "ANTENNA CHECK", "CABLE TEST", "BAND SCAN", "ANALYZER", "CALIBRATE", "LOG", "SETTINGS", "FILTER CHECK", "TOUCH CALIBRATION"};
  strcpy(b, T[scr]);
}
static void paint_status(void) {
  if (!sv_tile_hit(0, 0, SV_LCD_W, ST_H)) return;
  metal_bar(0, ST_H);
  mark(8, 5, 24);
  char t[24]; title_s(t);
  sv_text(&sv_sb16, 40, 8, t, sv_th->acct, 0);
  int x = batt_gauge(764, 6);
  if (hold && (is_meas())) {
    int w = sv_text_w(&sv_pc12, "HOLD") + 18; x -= w + 8;
    sv_rrect(x, 6, w, 22, 6, sv_th->hot, 255, sv_th->hot, 255);
    sv_text(&sv_pc12, x + 9, 9, "HOLD", sv_th->onacc, 0);
  }
  char c[72] = "";
  if (scr == SV_SCR_SCAN || is_meas()) {
    float lo, hi; int sl = screen_range(&lo, &hi) ? sv_port_cal_slot_for(lo, hi) : -1;
    if (sl >= 0 && scr == SV_SCR_FILT && !sv_port_cal_has_thru()) pill(x - 8, 6, "NO THRU CAL", sv_th->cau);
    else if (sl >= 0) { TF(c, "CAL %1", _(slot_name(sl)), 0); pill(x - 8, 6, c, sv_th->ok); }
    else pill(x - 8, 6, "NO CAL", sv_th->cau);
  } else if (scr == SV_SCR_HOME || scr == SV_SCR_CAL) {
    int n = 0; for (int i = 0; i < 4; i++) n += sv_port_cal_saved(i, 0, 0);
    char nn[4]; fmtf(nn, (float)n, 0); { int m = 0; for (int k = 0; k < 4; k++) m += calr_ok(k); char mm[4]; fmtf(mm, (float)m, 0); TF(c, "CAL %1 OF %2 RANGES", nn, mm); }
    pill(x - 8, 6, c, n ? sv_th->ok : sv_th->cau);
  }
}

/* hint bar */
/* Touch calibration: four corners, then a check in the middle. The knob can
   always leave, and nothing is saved until the check tap lands. A finger is
   good to 20 pixels or so, so the limits are wide, a tap that is off is asked
   for again on its own, and only a second miss there starts over. */
static struct { int i, bad, miss; int16_t x[4], y[4], c[4]; } tc;   /* bad: 1 start over, 2 this cross again */
static const int16_t TCX[5] = {62, 734, 734, 62, 398}, TCY[5] = {62, 62, 414, 414, 238};
#define TC_X 5                               /* panel counts in a pixel, about */
#define TC_Y 8
static int apart(int a, int b) { return a > b ? a - b : b - a; }
static void back(void);
static void tcal_tap(void) {
  int x, y, k = tc.i, ok; sv_port_touch_raw(&x, &y);
  dirty_all = 1;
  if (k < 4) {                               /* corners on the same edge must agree */
    ok = k == 0 || (k == 1 ? apart(y, tc.y[0]) < 60 * TC_Y && x - tc.x[0] > 400 * TC_X : k == 2 ? apart(x, tc.x[1]) < 60 * TC_X && y - tc.y[1] > 200 * TC_Y :
         apart(x, tc.x[0]) < 60 * TC_X && apart(y, tc.y[2]) < 60 * TC_Y);
    if (ok) {
      tc.x[k] = (int16_t)x; tc.y[k] = (int16_t)y; tc.bad = tc.miss = 0; beep(3200, 4);
      if (++tc.i < 4) return;
      int l = (tc.x[0] + tc.x[3]) / 2, r = (tc.x[1] + tc.x[2]) / 2, t = (tc.y[0] + tc.y[1]) / 2, b = (tc.y[2] + tc.y[3]) / 2;
      tc.c[0] = (int16_t)l; tc.c[1] = (int16_t)t; tc.c[2] = (int16_t)((r - l) * 32 / (734 - 62)); tc.c[3] = (int16_t)((b - t) * 32 / (414 - 62));
      if (tc.c[2] > 100 && tc.c[2] < 220 && tc.c[3] > 165 && tc.c[3] < 375) return;   /* usual: 158 and 259 */
      tc.miss = 1;                           /* no panel reads like that: start over */
    }
  } else {
    int ex = x - tc.c[0] - (TCX[4] - 62) * tc.c[2] / 32, ey = y - tc.c[1] - (TCY[4] - 62) * tc.c[3] / 32;
    ok = apart(ex, 0) < 40 * TC_X && apart(ey, 0) < 40 * TC_Y;
    if (ok) {                                /* the fifth tap counts as much as the others */
      tc.c[0] = (int16_t)(tc.c[0] + ex / 5); tc.c[1] = (int16_t)(tc.c[1] + ey / 5);
      sv_port_touch_cal_save(tc.c); back(); toast("TOUCH CALIBRATION SAVED"); beep(2200, 120); return;
    }
  }
  beep(400, 220);
  if (tc.miss++) { tc.i = tc.miss = 0; tc.bad = 1; } else tc.bad = 2;
}
static void paint_tcal(void) {
  int x = TCX[tc.i], y = TCY[tc.i], ty = tc.i == 4 ? 330 : 190; char v[64], a[2] = {(char)('1' + tc.i), 0};
  sv_text(&sv_sb20, 400, ty, tc.bad == 2 ? "MISSED. TAP THIS ONE AGAIN." : tc.bad ? "THAT DID NOT FIT. START AGAIN." : tc.i == 4 ? "NOW TAP THIS ONE TO CHECK" : "TAP THE MIDDLE OF THE CROSS", tc.bad ? sv_th->bad : sv_th->acct, 1);
  if (tc.i < 4) { TF(v, "Cross %1 of 4", a, 0); sv_text(&sv_pc15, 400, ty + 34, v, sv_th->c5, 1); }
  sv_text(&sv_pr14, 400, ty + 60, "A stylus is best. A fingertip works too.", sv_th->c3, 1);
  if (!sv_tile_hit(x - 26, y - 26, 52, 52)) return;
  sv_ring(x, y, 14, 2, sv_th->c4, 255, 0, 0, 0);
  sv_hline(x - 24, x + 25, y, sv_th->acct, 255); sv_vline(x, y - 24, y + 25, sv_th->acct, 255);
}
static const char *hint_s(void) {
  if (ov == OV_EDIT) return "TURN TO CHANGE" DOT "SPIN FAST = BIG STEPS" DOT "PRESS TO SET" DOT "HOLD TO CANCEL";
  if (ov == OV_KEYPAD) return "TAP A KEY OR TURN AND PRESS" DOT "A UNIT KEY ENTERS" DOT "DOUBLE PRESS = DIAL" DOT "HOLD = CANCEL";
  if (ov == OV_LIST) return "TURN TO CHOOSE" DOT "PRESS TO SET" DOT "HOLD TO CANCEL";
  switch (scr) {
  case SV_SCR_TCAL: return "TAP THE CROSS" DOT "PRESS THE KNOB TO CANCEL";
  case SV_SCR_HOME: return "TURN TO CHOOSE A TASK" DOT "PRESS TO OPEN";
  case SV_SCR_ANT: case SV_SCR_NA: case SV_SCR_FILT: return "PRESS TO SELECT" DOT "HOLD = BACK" DOT "DOUBLE PRESS = HOLD SWEEP";
  case SV_SCR_CABLE: return "PORT 1 TO THE NEAR END" DOT "TURN TO MOVE" DOT "PRESS TO SELECT";
  case SV_SCR_SCAN: return "PRESS A BAND TO OPEN IT IN ANTENNA CHECK";
  case SV_SCR_CAL: return cw.stage == CS_RANGE ? "TAP OR TURN TO CHOOSE A RANGE" DOT "TAP AGAIN OR PRESS TO START" : "ATTACH THE PART" DOT "PRESS TO MEASURE" DOT "HOLD TO CANCEL";
  default: return "TURN TO MOVE" DOT "PRESS TO SELECT" DOT "HOLD = BACK";
  }
}
/* BACK, HOME and the last key of the bottom bar: the left edge of each word.
   The width of a word depends on the language, and some screens have no last
   key, so drawing and tapping both go by this. */
static const char *bar_keys(int x[3]) {
  const char *r = ov == OV_EDIT ? "STEP" : ov == OV_KEYPAD ? "DIAL" : is_meas() ? (hold ? "RUN" : "HOLD") : "";
  x[2] = *r ? 790 - sv_text_w(&sv_pc12, r) : 816;
  x[1] = x[2] - 26 - sv_text_w(&sv_pc12, "HOME");
  x[0] = x[1] - 26 - sv_text_w(&sv_pc12, "BACK");
  return r;
}
/* Which of them a tap is for, or -1. The bar is only 28 pixels high and lies
   against the bezel, where a finger lands high, so it also takes taps from a
   little above itself: BAR_UP. */
#define BAR_UP 18
static int bar_hit(int a, int b) {
  int x[3]; const char *r = bar_keys(x);
  if (b < HINT_Y - BAR_UP || a < x[0] - 50) return -1;
  return *r && a >= x[2] - 20 ? 2 : a >= x[1] - 21 ? 1 : 0;
}
static void paint_hint(void) {
  if (!sv_tile_hit(0, HINT_Y, SV_LCD_W, 28)) return;
  metal_bar(HINT_Y, 28);
  sv_text(&sv_pc12, 10, HINT_Y + 6, hint_s(), sv_th->c3, 0);
  if (scr == SV_SCR_TCAL) return;           /* every tap there is for the cross */
  int x[3]; const char *r = bar_keys(x);
  if (*r) { sv_text(&sv_pc12, x[2], HINT_Y + 6, r, sv_th->c5, 0); sv_tri(x[2] - 14, HINT_Y + 9, x[2] - 14, HINT_Y + 19, x[2] - 6, HINT_Y + 14, sv_th->c4); }
  sv_text(&sv_pc12, x[1], HINT_Y + 6, "HOME", sv_th->c5, 0); sv_disc(x[1] - 12, HINT_Y + 14, 4, sv_th->c4, 255);
  sv_text(&sv_pc12, x[0], HINT_Y + 6, "BACK", sv_th->c5, 0); sv_tri(x[0] - 4, HINT_Y + 9, x[0] - 4, HINT_Y + 19, x[0] - 12, HINT_Y + 14, sv_th->c4);
}

/* softkeys */
static void soft_fill(void);
static void paint_soft(void) {
  if (scr == SV_SCR_TCAL || !sv_tile_hit(646, MAIN_Y, 154, MAIN_H)) return;
  sv_vline(646, MAIN_Y, MAIN_Y + MAIN_H, sv_th->c2, 255);
  for (int i = 0; i < 6; i++) {
    sv_rect_t r = sk_rect(i);
    if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8)) continue;
    if (i >= nsk && scr == SV_SCR_SET) continue;          /* Settings: the unit panel sits there */
    if (i >= nsk) { sv_rrect(r.x, r.y, r.w, r.h, 10, 0xFFFF, 4, sv_th->c2, 70); continue; }
    int f = focused_sk(i);
    sv_glass(r.x, r.y, r.w, r.h, 10, f);
    if (SK[i].on) sv_fill(r.x + 4, r.y + 12, 3, r.h - 24, sv_th->hot);
    sv_text(&sv_pc12, r.x + 12, r.y + 8, SK[i].k, sv_th->c3, 0);
    sv_text(&sv_sb20, r.x + 12, r.y + 30, SK[i].v, SK[i].dis ? sv_th->c3 : f ? sv_th->acct : SK[i].on ? sv_th->hot : sv_th->c5, 0);
  }
  if (scr == SV_SCR_SET) {                /* this unit: the hardware it is built for, and the chip's own ID */
    sv_rect_t r = R(651, 176, 144, 267);
    if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8)) return;
    sv_glass(r.x, r.y, r.w, r.h, 10, 0);
    int x = r.x + 12, y = r.y + 9;
    sv_text(&sv_pc12, x, y, "HARDWARE", sv_th->c3, 0);
    sv_text(&sv_pc15, x, y + 18, "DEEPVNA 101", sv_th->c5, 0);
    sv_text(&sv_pc15, x, y + 36, "HW 3.2", sv_th->c5, 0);
    sv_text(&sv_pc12, x, y + 62, "UNIT ID", sv_th->c3, 0);
    const char *id = sv_port_unit_id();
    if (!id || !id[0]) sv_text(&sv_pc15, x, y + 78, "NOT KNOWN", sv_th->c5, 0);
    else for (int l = 0; l < 3 && (int)strlen(id) >= l * 8 + 8; l++) {    /* 24 digits: three lines of 4 + 4 */
      char g[10]; memcpy(g, id + l * 8, 4); g[4] = ' '; memcpy(g + 5, id + l * 8 + 4, 4); g[9] = 0;
      sv_text(&sv_pc15, x, y + 78 + l * 18, g, sv_th->acct, 0); }
    sv_lines(&sv_pr14, x, y + 140, 18, "The chip's own ID,\nfor support. It is\nnot the serial\nnumber on the box\nor the label.", sv_th->c3);
  }
}

/* plot frame: returns mapping */
typedef struct { float x0, x1, y0, y1; sv_rect_t r; } plot_t;
static float PX(const plot_t *p, float v) { return p->r.x + (v - p->x0) / (p->x1 - p->x0) * p->r.w; }
static float PY(const plot_t *p, float v) { return p->r.y + p->r.h - (v - p->y0) / (p->y1 - p->y0) * p->r.h; }
static float nice_step(float span, int n) {
  float raw = span / n, p = powf(10, floorf(log10f(raw))), m = raw / p;
  return (m < 1.5f ? 1 : m < 3 ? 2 : m < 7 ? 5 : 10) * p;
}
static void axes(const plot_t *p, int xdec, const float *yt, int nyt, int ydec, int ylabel_neg) {
  sv_rect_t r = p->r;
  sv_blend_rect(r.x - 40, r.y - 10, r.w + 50, r.h + 34, sv_th->plot, sv_th->plot_a);
  for (int i = 0; i < nyt; i++) {
    int y = (int)PY(p, yt[i]);
    sv_hline(r.x, r.x + r.w, y, sv_th->grid, 255);
    char b[12]; fmtf(b, ylabel_neg ? -yt[i] : yt[i], ydec);
    sv_text(&sv_pm11, r.x - 5, y - 7, b, sv_th->c3, 2);
  }
  float st = nice_step(p->x1 - p->x0, 4);
  for (float v = ceilf(p->x0 / st) * st; v <= p->x1 + 1e-6f; v += st) {
    int x = (int)PX(p, v);
    sv_vline(x, r.y, r.y + r.h, sv_th->grid, 255);
    char b[12]; fmtf(b, v, xdec);
    sv_text(&sv_pm11, x, r.y + r.h + 4, b, sv_th->c3, 1);
  }
  sv_rrect(r.x, r.y, r.w + 1, r.h + 1, 0, 0, 0, sv_th->c2, 255);
}
static void empty_plot(sv_rect_t r, const char *msg) {
  sv_blend_rect(r.x, r.y, r.w, r.h, sv_th->plot, sv_th->plot_a);
  sv_text(&sv_pc15, r.x + r.w / 2, r.y + r.h / 2 - 9, msg, sv_th->c3, 1);
}
static float smith_r;
static void smith(float cx, float cy, float r) {
  smith_r = r;
  sv_disc(cx, cy, r + 8, sv_th->plot, sv_th->plot_a);
  static const float K[] = {.2f, .5f, 1, 2, 5};
  for (int i = 0; i < 5; i++) sv_ring(cx + r * K[i] / (1 + K[i]), cy, r / (1 + K[i]), 1.1f, sv_th->grid, 255, 0, 0, 0);
  for (int i = 0; i < 5; i++) { sv_ring(cx + r, cy - r / K[i], r / K[i], 1.1f, sv_th->grid, 255, cx, cy, r); sv_ring(cx + r, cy + r / K[i], r / K[i], 1.1f, sv_th->grid, 255, cx, cy, r); }
  sv_hline((int)(cx - r), (int)(cx + r), (int)cy, sv_th->grid, 255);
  sv_ring(cx, cy, r, 1.4f, sv_th->c2, 255, 0, 0, 0);
  for (float a = 0; a < 6.283f; a += .26f) sv_line(cx + r / 3 * cosf(a), cy + r / 3 * sinf(a), cx + r / 3 * cosf(a + .13f), cy + r / 3 * sinf(a + .13f), 1.3f, sv_th->bad, 255);
  static const char *L[] = {"0", "10", "25", "50", "100", "250"}; static const float LK[] = {0, .2f, .5f, 1, 2, 5};
  for (int i = 0; i < 6; i++) sv_text(&sv_pm11, (int)(cx - r + 2 * r * LK[i] / (1 + LK[i])), (int)cy + 3, L[i], sv_th->c3, 1);
}

/* --------------------------------------------------------- screens */
/* home */
static const char *TILE_N[6] = {"ANTENNA", "CABLE", "BAND SCAN", "ANALYZER", "CALIBRATE", "FILTER CHECK"};
static void icon(int k, int x, int y) {
  sv_color_t c = sv_th->c4; float w = 2.4f;
#define L(a, b, cc, d) sv_line(x + (a), y + (b), x + (cc), y + (d), w, c, 255)
  switch (k) {
  case 0: L(24, 14, 24, 42); L(17, 42, 31, 42); L(24, 14, 18, 42); L(24, 14, 30, 42);
    for (int s = -1; s <= 1; s += 2) for (int rr = 0; rr < 2; rr++) { float R0 = 9 + rr * 7; for (float a = -.7f; a < .7f; a += .14f) L(24 + s * R0 * cosf(a), 15 + R0 * sinf(a), 24 + s * R0 * cosf(a + .14f), 15 + R0 * sinf(a + .14f)); }
    break;
  case 1: L(3, 19, 12, 19); L(12, 19, 12, 29); L(12, 29, 3, 29); L(3, 29, 3, 19);
    for (float t = 0; t < 1; t += .1f) L(12 + 24 * t, 24 - 8 * sinf(3.14f * t * 2), 12 + 24 * (t + .1f), 24 - 8 * sinf(3.14f * (t + .1f) * 2));
    L(39, 17, 45, 23); L(45, 17, 39, 23); break;
  case 2: L(6, 42, 42, 42); L(10, 42, 10, 30); L(17, 42, 17, 16); L(24, 42, 24, 34); L(31, 42, 31, 22); L(38, 42, 38, 10); break;
  case 3: sv_ring(x + 24.f, y + 24.f, 19, w, c, 255, 0, 0, 0); sv_ring(x + 33.f, y + 24.f, 10, w, c, 255, 0, 0, 0); L(5, 24, 43, 24); break;
  case 4: L(17, 6, 31, 6); L(31, 6, 38, 18); L(38, 18, 31, 30); L(31, 30, 17, 30); L(17, 30, 10, 18); L(10, 18, 17, 6);
    sv_ring(x + 24.f, y + 18.f, 5, w, c, 255, 0, 0, 0); L(24, 30, 24, 42); L(16, 42, 32, 42); break;
  case 5: L(5, 6, 5, 42); L(5, 42, 43, 42); L(9, 36, 14, 32); L(14, 32, 18, 14); L(18, 14, 30, 14); L(30, 14, 34, 32); L(34, 32, 39, 36); break;
  }
#undef L
}
static sv_rect_t tile_rect(int i) { return R(12 + (i % 3) * 210, MAIN_Y + 12 + (i / 3) * 202, 200, 192); }
static void paint_home(void) {
  for (int i = 0; i < 6; i++) {
    sv_rect_t r = tile_rect(i);
    if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8)) continue;
    int f = focused_main(i);
    sv_glass(r.x, r.y, r.w, r.h, 10, f);
    icon(i, r.x + 14, r.y + 14);
    sv_text(sv_text_w(&sv_sb20, _(TILE_N[i])) > r.w - 20 ? &sv_sb16 : &sv_sb20, r.x + 16, r.y + 74, TILE_N[i], f ? sv_th->acct : sv_th->c5, 0);
    static const char *S[] = {"", "Distance to fault and loss", "Best SWR on every band", "S11, S21, Smith, markers", "", "Its type, loss and edges"};
    char b[80] = "";
    if (i == 0) TF(b, "%1 \x80 ready", curband()->id, 0);
    else if (i == 4) { int n = 0; for (int k = 0; k < 4; k++) n += sv_port_cal_saved(k, 0, 0); char nn[4]; fmtf(nn, (float)n, 0); if (n) TF(b, "Ranges saved: %1", nn, 0); else strcpy(b, "No ranges saved"); }
    else strcpy(b, S[i]);
    sv_text(&sv_pr14, r.x + 16, r.y + 102, b, sv_th->c3, 0);
  }
}

/* antenna check */
static const sv_rect_t RO = {10, 44, 218, 398}, PW = {238, 44, 398, 398};
/* Trim wording, shared by the readout box and the TRIM view.
   Returns 1 shorten, -1 lengthen, 0 good, 2 check setup. */
/* What to do, as one phrase per antenna type and direction. */
static const char *trim_phrase(int st) {
  if (set.ant == 0) return st > 0 ? "CUT FROM EACH LEG" : "ADD TO EACH LEG";
  if (set.ant == 1) return st > 0 ? "CUT FROM THE END" : "ADD AT THE END";
  return st > 0 ? "PUSH IN THE TOP SECTION" : "PULL OUT THE TOP SECTION";
}
/* "CUT 12.2 CM" and friends; tmpl index: 0 short form (caps), 1 centering note */
static const char *trim_amount_t(int st, int note) {
  static const char *const T[2][4] = {
    {"CUT %1", "ADD %1", "PUSH IN %1", "PULL OUT %1"},
    {"To center the dip: cut %1", "To center the dip: add %1", "To center the dip: push in %1", "To center the dip: pull out %1"}};
  return T[note][(set.ant == 2 ? 2 : 0) + (st > 0 ? 0 : 1)];
}
static int trim_text(char *t1, int n1, char *t2, int n2) {
  if (tp.state == 2) { sv_tfmt(t1, n1, _("CHECK SETUP"), 0, 0); sv_tfmt(t2, n2, _("No usable dip"), 0, 0); return 2; }
  if (tp.state == 0) { char s[12]; fswr(s, tp.t_swr); sv_tfmt(t1, n1, _("GOOD TO GO"), 0, 0); sv_tfmt(t2, n2, _("SWR %1 at the target"), s, 0); return 0; }
  char l[16];
  flen(l, fabsf(tp.aim_m)); sv_tfmt(t1, n1, _(trim_amount_t(tp.state, 0)), l, 0);
  sv_tfmt(t2, n2, _("%1 \x80 %2"), _(tp.state > 0 ? "Too long" : "Too short"), _(set.ant == 0 ? "each leg" : set.ant == 1 ? "at the end" : "telescopic"));
  return tp.state;
}
static void paint_ant_readouts(void) {
  if (!sv_tile_hit(RO.x - 4, RO.y - 4, RO.w + 8, RO.h + 8)) return;
  sv_glass(RO.x, RO.y, RO.w, RO.h, 10, 0);
  int x = RO.x + 14, y = RO.y + 12;
  sv_text(&sv_pc12, x, y, "SWR AT DIP", sv_th->c3, 0);
  if (!have_sw) { sv_text(&sv_sb74, x, y + 18, "-", sv_th->c3, 0); return; }
  char b[32]; int g = grade(ant.dip_swr);
  fswr(b, ant.dip_swr);
  sv_text(&sv_sb74, x - 2, y + 16, b, bigcol(g), 0);
  sv_text(&sv_pc12, x, y + 100, g == 0 ? "GOOD MATCH" : g == 1 ? "USABLE" : "HIGH SWR", gcol(g), 0);
  const char *K[4] = {"DIP", "Z", "2:1 BW", "EDGES"};
  for (int i = 0; i < 4; i++) {
    int yy = y + 124 + i * 38;
    sv_hline(x, RO.x + RO.w - 14, yy, sv_th->c2, 160);
    sv_text(&sv_pc12, x, yy + 12, K[i], sv_th->c3, 0);
    char v[32] = "", u[8] = "";
    if (i == 0) { fmhz(v, tp.dip_mhz); strcpy(u, "MHz"); }   /* the refined dip, same as the TRIM view */
    else if (i == 1) { char t[12]; fmtf(v, ant.dip_r > 999 ? 999 : ant.dip_r, 1); cat(v, ant.dip_x < 0 ? " -j" : " +j"); fmtf(t, fabsf(ant.dip_x) > 999 ? 999 : fabsf(ant.dip_x), 1); cat(v, t); strcpy(u, OHM); }
    else if (i == 2) { if (ant.bw_ok) { float k = (ant.bw_hi - ant.bw_lo) * 1000; if (ant.bw_open) strcpy(v, "> "); char t[12]; fmtf(t, k, 0); cat(v, t); strcpy(u, "kHz"); } else strcpy(v, "NONE"); }
    else { char t[12]; fswr(v, ant.e1); cat(v, " / "); fswr(t, ant.e2); cat(v, t); }
    int w = sv_text(&sv_pm17, x + 64, yy + 8, v, sv_th->c5, 0);
    sv_text(&sv_pr14, x + 70 + w, yy + 11, u, sv_th->c3, 0);
  }
  /* trim advice */
  int ty = RO.y + RO.h - 70;
  sv_rrect(x - 2, ty, RO.w - 24, 58, 7, sv_th->c0, 160, sv_th->c2, 255);
  char t1[64] = "", t2[96] = "";
  int dir = trim_text(t1, sizeof t1, t2, sizeof t2);
  int ax = x + 8, ay = ty + 16;
  if (dir == 2 || dir == 0) sv_disc(ax + 6, ay + 13, 10, dir == 0 ? sv_th->ok : sv_th->cau, 255);
  else if (dir > 0) { sv_fill(ax + 3, ay, 7, 14, sv_th->c4); sv_tri(ax - 2, ay + 13, ax + 15, ay + 13, ax + 6.5f, ay + 25, sv_th->c4); }
  else { sv_fill(ax + 3, ay + 11, 7, 14, sv_th->c4); sv_tri(ax - 2, ay + 12, ax + 15, ay + 12, ax + 6.5f, ay, sv_th->c4); }
  sv_text(&sv_sb16, x + 32, ty + 9, t1, sv_th->acct, 0);
  sv_text(&sv_pr14, x + 32, ty + 31, t2, sv_th->c3, 0);
}
static void plot_panel_head(const char *t, const char *r, const char *tag, sv_color_t tag_bg, sv_color_t tag_fg) {
  sv_glass(PW.x, PW.y, PW.w, PW.h, 10, 0);
  int w = sv_text(&sv_sb16, PW.x + 10, PW.y + 7, t, sv_th->acct, 0);
  sv_text(&sv_pr14, PW.x + 18 + w, PW.y + 8, r, sv_th->c3, 0);
  if (tag && *tag) { int tw = sv_text_w(&sv_pc12, tag) + 16, tx = PW.x + PW.w - 10 - tw;
    sv_rrect(tx, PW.y + 6, tw, 22, 7, tag_bg, 255, tag_bg, 255); sv_text(&sv_pc12, tx + 8, PW.y + 9, tag, tag_fg, 0); }
}
/* The trace points are the same for every tile of a frame: work them out on
   the first tile that needs them and reuse them on the rest. */
static uint32_t xy_frame; static int xy_id;
static int xy_stale(int id) {
  if (xy_frame == sv_frame && xy_id == id) return 0;
  xy_frame = sv_frame; xy_id = id; return 1;
}
/* TRIM view: what to do to the antenna, how much, and the window of cuts that
   puts the target under the SWR limit, with a ruler from the dip to the target. */
static void paint_ant_trim(sv_rect_t pr) {
  int x = pr.x + 12, y = pr.y + 8, st = tp.state;
  char n[16], n2[16], un[8], s[128], l1[16], l2[16];
  if (st == 2) {
    sv_text(&sv_sb44, x, y, "CHECK SETUP", sv_th->cau, 0);
    sv_lines(&sv_pr14, x, y + 60, 20, _("No usable dip on this band. Check the cable,\nthe feedpoint and the band, then sweep again."), sv_th->c5);
    return;
  }
  sv_color_t hc = st == 0 ? sv_th->ok : sv_th->cau;
  sv_text(&sv_sb44, x, y, st == 0 ? "GOOD TO GO" : st > 0 ? "TOO LONG" : "TOO SHORT", hc, 0);
  int yy = y + 54;
  if (st == 0) {
    fswr(n, tp.t_swr); fmhz(n2, target[set.band]); TF(s, "SWR %1 AT %2 MHZ", n, n2);
    sv_text(&sv_sb20, x, yy, s, sv_th->c5, 0);
    float a = fabsf(tp.aim_m);
    if (a * 1000 >= elem[set.band] * 1.5f) {   /* worth a note when the dip is off by more than 0.15 % */
      flenl(l1, a); TF(s, trim_amount_t(tp.aim_m > 0 ? 1 : -1, 1), l1, 0);
      sv_text(&sv_pr14, x, yy + 34, s, sv_th->c3, 0);
      sv_text(&sv_pr14, x, yy + 54, "Optional. The match is already under your limit.", sv_th->c3, 0);
    }
  } else {
    sv_text(&sv_sb20, x, yy, trim_phrase(st), sv_th->c5, 0);
    flen2(n, un, fabsf(tp.aim_m));
    int w = sv_text(&sv_sb74, x - 2, yy + 22, n, sv_th->acct, 0);
    sv_text(&sv_sb20, x + w + 6, yy + 66, un, sv_th->c3, 0);
    int ly = yy + 108; char lim[8]; fmtf(lim, set.limit, 1);
    flenl(l1, fabsf(tp.near_m)); flenl(l2, fabsf(tp.far_m));
    if (tp.at_edge) {
      sv_lines(&sv_pr14, x, ly, 19, _(st > 0 ? "The dip is below the sweep, so this is\nthe least it needs. Change it, then sweep again."
                                           : "The dip is above the sweep, so this is\nthe least it needs. Change it, then sweep again."), sv_th->c5);
    } else if (tp.win_ok && tp.near_ok) {
      /* one template per antenna type, direction and whether the far end is known */
      static const char *const W[2][2][2] = {
        {{"SWR under %1 at %2 MHz for\na cut of %3 to %4.", "SWR under %1 at %2 MHz for\na cut of %3 or more."},
         {"SWR under %1 at %2 MHz for\nadding %3 to %4.", "SWR under %1 at %2 MHz for\nadding %3 or more."}},
        {{"SWR under %1 at %2 MHz for\npushing in %3 to %4.", "SWR under %1 at %2 MHz for\npushing in %3 or more."},
         {"SWR under %1 at %2 MHz for\npulling out %3 to %4.", "SWR under %1 at %2 MHz for\npulling out %3 or more."}}};
      fmhz(n, target[set.band]);
      sv_tfmt4(s, sizeof s, _(W[set.ant == 2][st < 0][!tp.far_ok]), lim, n, l1, l2);
      sv_lines(&sv_pr14, x, ly, 19, s, sv_th->c5);
      if (st > 0 && set.ant != 2) {
        TF(s, "Cut %1 first, then measure again.", l1, 0);
        sv_text(&sv_pc12, x, ly + 42, s, sv_th->acct, 0);
      }
    } else if (tp.win_ok) {
      sv_lines(&sv_pr14, x, ly, 19, _("Change it by this much to put the dip\non the target, then measure again."), sv_th->c5);
    } else {
      TF(s, "The dip is over SWR %1. Trimming moves it,\nthe match needs work at the feedpoint.", lim, 0);
      sv_lines(&sv_pr14, x, ly, 19, s, sv_th->c5);
      if (st > 0 && set.ant != 2) sv_text(&sv_pc12, x, ly + 42, "Cut a little less, then measure again.", sv_th->acct, 0);
    }
  }
  /* ruler: sweep span, the band, the window under the limit, the dip and the target */
  int rx0 = pr.x + 16, rx1 = pr.x + pr.w - 16, ry = pr.y + pr.h - 46;
  float f0 = sw.freq_hz[0] / 1e6f, f1 = sw.freq_hz[sw.n - 1] / 1e6f, tg = target[set.band];
  if (f1 <= f0) return;
#define RXF(f) (rx0 + ((f) - f0) / (f1 - f0) * (rx1 - rx0))
  const band_t *b = curband();
  sv_fill(rx0, ry - 1, rx1 - rx0, 2, sv_th->c2);
  float bl = b->lo < f0 ? f0 : b->lo, bh = b->hi > f1 ? f1 : b->hi;
  sv_fill((int)RXF(bl), ry - 3, (int)(RXF(bh) - RXF(bl)), 6, sv_th->c3);
  if (tp.win_ok) { int wx0 = (int)RXF(tp.w_lo), wx1 = (int)RXF(tp.w_hi); sv_rrect(wx0, ry - 9, wx1 - wx0 < 2 ? 2 : wx1 - wx0, 18, 0, sv_th->ok, 90, sv_th->ok, 200); }
  float dx = RXF(tp.dip_mhz < f0 ? f0 : tp.dip_mhz > f1 ? f1 : tp.dip_mhz), tx = RXF(tg);
  if (st == 1 || st == -1) {
    float ax0 = dx, ax1 = tx, sgn = ax1 > ax0 ? 1.f : -1.f;
    if (fabsf(ax1 - ax0) > 14) { sv_line(ax0, ry - 22, ax1 - sgn * 8, ry - 22, 2, sv_th->acct, 255); sv_tri(ax1, ry - 22, ax1 - sgn * 10, ry - 28, ax1 - sgn * 10, ry - 16, sv_th->acct); }
  }
  sv_vline((int)tx, ry - 34, ry + 12, sv_th->acct, 255);
  sv_text(&sv_pc12, (int)tx, ry - 50, "TARGET", sv_th->acct, 1);
  sv_tri(dx - 7, ry + 12, dx + 7, ry + 12, dx, ry + 3, sv_th->hot);
  fmhz(n, tp.dip_mhz); TF(s, "DIP %1", n, 0);
  int lx = (int)dx; int tw = sv_text_w(&sv_pc12, s) / 2;
  if (lx - tw < pr.x + 4) lx = pr.x + 4 + tw;
  if (lx + tw > pr.x + pr.w - 4) lx = pr.x + pr.w - 4 - tw;
  sv_text(&sv_pc12, lx, ry + 16, s, sv_th->hot, 1);
#undef RXF
}
static void paint_ant_plot(void) {
  if (!sv_tile_hit(PW.x - 4, PW.y - 4, PW.w + 8, PW.h + 8)) return;
  const band_t *b = curband();
  static const char *VN[] = {"SWR", "RL", "R+jX", "SMITH", "TRIM"};
  char r[64]; fmhz(r, b->lo); cat(r, "-"); char t[12]; fmhz(t, b->hi); cat(r, t); cat(r, DOT); cat(r, _(VN[ant_view]));
  char tag[48] = ""; sv_color_t tb = sv_th->c2, tf = sv_th->c5;
  if (have_sw) { int pc = (int)(ant.pct * 100 + .5f); char lim[8]; fmtf(lim, set.limit, 1);
    if (pc == 100) { TF(tag, "PASS <= %1", lim, 0); tb = sv_th->ok; }
    else if (pc > 0) { fmtf(tag, (float)pc, 0); cat(tag, "% <= "); cat(tag, lim); tb = pc >= 50 ? sv_th->cau : sv_th->bad; }
    else { TF(tag, "FAIL <= %1", lim, 0); tb = sv_th->bad; }
    tf = sv_th->ontag; }
  plot_panel_head(b->id, r, tag, tb, tf);
  sv_rect_t pr = R(PW.x + 8, PW.y + 34, PW.w - 16, PW.h - 42);
  if (!have_sw) { empty_plot(pr, "SWEEPING"); return; }
  if (ant_view == V_TRIM) { paint_ant_trim(pr); return; }
  int n = sw.n; float *xy = XY;
  if (ant_view == V_SMITH) {
    float cx = pr.x + pr.w / 2.f, cy = pr.y + pr.h / 2.f - 6, rr = pr.h / 2.f - 22;
    smith(cx, cy, rr);
    if (xy_stale(1)) for (int i = 0; i < n; i++) { xy[2 * i] = cx + sw.s11[i][0] * rr; xy[2 * i + 1] = cy - sw.s11[i][1] * rr; }
    sv_polyline(xy, n, 2.2f, sv_th->c4, 1);
    int lo = -1, hi = -1; for (int i = 0; i < n; i++) { float f = sw.freq_hz[i] / 1e6f; if (f >= b->lo && lo < 0) lo = i; if (f <= b->hi) hi = i; }
    if (lo >= 0 && hi > lo) sv_polyline(xy + 2 * lo, hi - lo + 1, 3.2f, sv_th->c5, 0);
    sv_disc(xy[2 * ant.dip_i], xy[2 * ant.dip_i + 1], 5, sv_th->c4, 255);
    sv_text(&sv_pc12, pr.x + 4, pr.y + pr.h - 16, "BAND SEGMENT BRIGHT" DOT "DASHED CIRCLE = SWR 2:1", sv_th->c3, 0);
    return;
  }
  plot_t p; p.r = R(pr.x + 40, pr.y + 10, pr.w - 50, pr.h - 34);
  p.x0 = sw.freq_hz[0] / 1e6f; p.x1 = sw.freq_hz[n - 1] / 1e6f;
  float yt[8]; int nyt = 0, dec = 0;
  if (ant_view == V_SWR) { p.y0 = 1; p.y1 = ant.dip_swr > 4 ? (ant.dip_swr * 1.6f > 25 ? 25 : ceilf(ant.dip_swr * 1.6f)) : 5; float st = p.y1 <= 5 ? 1 : nice_step(p.y1 - 1, 4); for (float v = 1; v <= p.y1 + .01f; v += st) yt[nyt++] = v; dec = p.y1 <= 5 ? 1 : 0; }
  else if (ant_view == V_RL) { p.y0 = -40; p.y1 = 0; for (int i = 0; i < 5; i++) yt[nyt++] = -10.f * i; }
  else { p.y0 = -150; p.y1 = 150; for (int i = 0; i < 7; i++) yt[nyt++] = -150 + 50.f * i; }
  axes(&p, 3, yt, nyt, dec, 0);
  sv_blend_rect((int)PX(&p, b->lo), p.r.y + 1, (int)(PX(&p, b->hi) - PX(&p, b->lo)), p.r.h - 1, sv_th->band, 18);
  sv_vdash((int)PX(&p, b->lo), p.r.y, p.r.y + p.r.h, sv_th->c3, 2, 3); sv_vdash((int)PX(&p, b->hi), p.r.y, p.r.y + p.r.h, sv_th->c3, 2, 3);
  if (ant_view == V_SWR) {
    int ly = (int)PY(&p, set.limit);
    sv_blend_rect(p.r.x, p.r.y, p.r.w, ly - p.r.y, sv_th->bad, 20);
    sv_hdash(p.r.x, p.r.x + p.r.w, ly, sv_th->bad, 6, 4);
    char l[48]; char v[8]; fmtf(v, set.limit, 1); TF(l, "LIMIT %1", v, 0); sv_text(&sv_pc12, p.r.x + 4, ly - 17, l, sv_th->bad, 0);
    if (ant.bw_ok && !ant.bw_open) { int y = (int)PY(&p, 2) + 10, x0 = (int)PX(&p, ant.bw_lo), x1 = (int)PX(&p, ant.bw_hi);
      sv_hline(x0, x1, y, sv_th->ok, 255); sv_vline(x0, y - 4, y, sv_th->ok, 255); sv_vline(x1, y - 4, y + 1, sv_th->ok, 255);
      char s[20] = "2:1 "; char k[10]; fmtf(k, (ant.bw_hi - ant.bw_lo) * 1000, 0); cat(s, k); cat(s, " kHz"); sv_text(&sv_pc12, (x0 + x1) / 2, y + 2, s, sv_th->ok, 1); }
  }
  if (ant_view == V_RL) { int y = (int)PY(&p, -9.54f); sv_hdash(p.r.x, p.r.x + p.r.w, y, sv_th->bad, 6, 4); sv_text(&sv_pc12, p.r.x + p.r.w - 4, y - 17, "SWR 2:1", sv_th->bad, 2); }
  if (ant_view == V_RX) { sv_hdash(p.r.x, p.r.x + p.r.w, (int)PY(&p, 50), sv_th->c3, 6, 4); sv_hdash(p.r.x, p.r.x + p.r.w, (int)PY(&p, 0), sv_th->c3, 2, 3); }
  float tg = target[set.band];
  if (tg >= p.x0 && tg <= p.x1) { int x = (int)PX(&p, tg); sv_vdash(x, p.r.y, p.r.y + p.r.h, sv_th->c4, 3, 3); char s[16] = "T "; char v[12]; fmhz(v, tg); cat(s, v); sv_text(&sv_pc12, x + 3, p.r.y + 2, s, sv_th->c4, 0); }
  if (ant_view == V_RX) {
    if (xy_stale(2)) for (int i = 0; i < n; i++) { float r_, x_; sv_z(sw.s11[i], &r_, &x_); xy[2 * i] = PX(&p, sw.freq_hz[i] / 1e6f); xy[2 * i + 1] = PY(&p, x_ < -150 ? -150 : x_ > 150 ? 150 : x_); }
    sv_polyline(xy, n, 2.2f, sv_th->vio, 0);
    sv_text(&sv_pc12, p.r.x + 6, p.r.y + 3, "R  RESISTANCE", sv_th->c4, 0); sv_text(&sv_pc12, p.r.x + 96, p.r.y + 3, "X  REACTANCE", sv_th->vio, 0);
  }
  if (xy_stale(3)) for (int i = 0; i < n; i++) {
    float v, r_, x_;
    if (ant_view == V_SWR) { v = sv_swr(sw.s11[i]); if (v > p.y1) v = p.y1; }
    else if (ant_view == V_RL) { v = sv_rl_db(sw.s11[i]); if (v < -40) v = -40; }
    else { sv_z(sw.s11[i], &r_, &x_); v = r_ > 150 ? 150 : r_; }
    xy[2 * i] = PX(&p, sw.freq_hz[i] / 1e6f); xy[2 * i + 1] = PY(&p, v);
  }
  sv_polyline(xy, n, 2.4f, sv_th->c4, 1);
  tri_marker(xy[2 * ant.dip_i], xy[2 * ant.dip_i + 1], p.r, "DIP", sv_th->c5);
}
static void paint_ant_warn(void) {
  const char *h = 0, *m = 0; sv_color_t c = sv_th->cau;
  if (!have_sw) return;
  if (ant.badcal) { h = "BAD CAL"; m = "Impossible reading. Redo the calibration."; c = sv_th->bad; }
  else if (ant.open) { h = "NO LOAD"; m = "Nothing is answering on port 1."; c = sv_th->bad; }
  else if (ant.shrt) { h = "SHORT"; m = "Port 1 sees a dead short."; c = sv_th->bad; }
  else if (ant.flat) { h = "FLAT RESPONSE"; m = "Dummy load or lossy feedline?"; }
  else if (!sw.calibrated) { h = "NO CAL"; m = "No saved calibration covers this band."; }
  if (!h) return;
  int x = PW.x + 50, y = PW.y + 48, w = PW.w - 64;
  if (!sv_tile_hit(x, y, w, 40)) return;
  sv_rrect(x, y, w, 40, 8, c, 255, c, 255);
  int tw = sv_text(&sv_sb16, x + 10, y + 11, h, sv_th->ontag, 0);
  sv_text(&sv_pc12, x + 18 + tw, y + 12, m, sv_th->ontag, 0);
}

/* cable */
/* The three strongest faults, numbered F1.. from the near end. The list and
   the plot both use this order. */
static int fault_order(int *ord) {
  int n = nfault < 3 ? nfault : 3;
  for (int i = 0; i < n; i++) ord[i] = i;
  for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++)
    if (faults[ord[b]].d_m < faults[ord[a]].d_m) { int t = ord[a]; ord[a] = ord[b]; ord[b] = t; }
  return n;
}
static void paint_cable(void) {
  if (sv_tile_hit(RO.x - 4, RO.y - 4, RO.w + 8, RO.h + 8)) {
    sv_glass(RO.x, RO.y, RO.w, RO.h, 10, 0);
    int x = RO.x + 14, y = RO.y + 12;
    sv_text(&sv_pc12, x, y, cab_view ? "CABLE LOSS" : "WORST FAULT", sv_th->c3, 0);
    if (have_sw && !cab_view && nfault) {
      char b[24]; fmtf(b, faults[0].d_m * cab_k(), cab_cm() ? 0 : 1);
      int wide = sv_text_w(&sv_sb74, b) > RO.w - 20;       /* centimeters down a long cable */
      sv_text(wide ? &sv_sb44 : &sv_sb74, x - 2, y + (wide ? 38 : 16), b, faults[0].rl_db < 10 ? sv_th->bad : faults[0].rl_db < 20 ? sv_th->cau : sv_th->acct, 0);
      char s[64]; strcpy(s, _(cab_unit())); cat(s, DOT "RL "); fmtf(b, faults[0].rl_db, 1); cat(s, b); cat(s, " dB");
      sv_text(&sv_pc12, x, y + 100, s, sv_th->c3, 0);
      int ord[3], nf = fault_order(ord);
      for (int i = 0; i < nf; i++) {               /* nearest first */
        int k = ord[i], yy = y + 124 + i * 38;
        sv_hline(x, RO.x + RO.w - 14, yy, sv_th->c2, 160);
        char l[4] = "F1"; l[1] = (char)('1' + i); sv_text(&sv_pc12, x, yy + 12, l, sv_th->c3, 0);
        fdist(b, faults[k].d_m); int w = sv_text(&sv_pm17, x + 40, yy + 8, b, sv_th->c5, 0);
        fmtf(b, faults[k].rl_db, 1); cat(b, " dB"); sv_text(&sv_pr14, x + 46 + w, yy + 11, b, sv_th->c3, 0);
      }
      int ty = RO.y + RO.h - 70; sv_rrect(x - 2, ty, RO.w - 24, 58, 7, sv_th->c0, 160, sv_th->c2, 255);
      char rs[20] = "RES "; fdist(b, dtf_res); cat(rs, b);
      sv_text(&sv_sb16, x + 10, ty + 9, rs, sv_th->acct, 0); sv_text(&sv_pr14, x + 10, ty + 31, "Pick the cable type", sv_th->c3, 0);
    } else if (have_sw && cab_view) {
      int i14 = 0; for (int i = 0; i < sw.n; i++) if (sw.freq_hz[i] <= 14.2e6) i14 = i;
      float L = sv_loss_db(sw.s11[i14]); char b[16]; fmtf(b, L, 2);
      sv_text(&sv_sb74, x - 2, y + 16, b, L > 3 ? sv_th->bad : L > 1.5f ? sv_th->cau : sv_th->acct, 0);
      sv_text(&sv_pc12, x, y + 100, "dB ONE WAY \x80 AT 14.2 MHz", sv_th->c3, 0);
    } else sv_text(&sv_sb74, x, y + 18, "-", sv_th->c3, 0);
  }
  if (!sv_tile_hit(PW.x - 4, PW.y - 4, PW.w + 8, PW.h + 8)) return;
  char r[32]; strcpy(r, CABLES[set.cable].n); cat(r, DOT "VF "); char v[8]; fmtf(v, CABLES[set.cable].vf, 3); cat(r, v);
  char tag[48]; { char d[16]; fdist(d, (float)cab_span); TF(tag, "SPAN %1", d, 0); }
  plot_panel_head(cab_view ? "LOSS" : "FAULTS", r, cab_view ? "ONE PORT" : tag, sv_th->c2, sv_th->c5);
  sv_rect_t pr = R(PW.x + 8, PW.y + 34, PW.w - 16, PW.h - 42);
  if (!have_sw) { empty_plot(pr, "SWEEPING"); return; }
  plot_t p; p.r = R(pr.x + 40, pr.y + 10, pr.w - 50, pr.h - 34);
  float *xy = XY, yt[8];
  if (!cab_view) {
    float u = cab_k(); p.x0 = 0; p.x1 = cab_span * u; p.y0 = -60; p.y1 = 0;
    for (int i = 0; i < 7; i++) yt[i] = -10.f * i;
    axes(&p, 0, yt, 7, 0, 1);
    int y20 = (int)PY(&p, -20); sv_hdash(p.r.x, p.r.x + p.r.w, y20, sv_th->cau, 6, 4); sv_text(&sv_pc12, p.r.x + p.r.w - 4, y20 - 17, "RL 20 dB", sv_th->cau, 2);
    if (xy_stale(4)) for (int j = 0; j < SV_DTF_BINS; j++) { xy[2 * j] = PX(&p, cab_span * u * j / (SV_DTF_BINS - 1)); xy[2 * j + 1] = PY(&p, dtf_db[j]); }
    sv_polyline(xy, SV_DTF_BINS, 2.2f, sv_th->c4, 1);
    { int ord[3], nf = fault_order(ord);
      for (int i = 0; i < nf; i++) { int k = ord[i]; char l[4] = "F1"; l[1] = (char)('1' + i); tri_marker(PX(&p, faults[k].d_m * u), PY(&p, -faults[k].rl_db), p.r, l, sv_th->c5); } }
    sv_text(&sv_pc12, p.r.x + 4, p.r.y + 3, cab_unit(), sv_th->c3, 0);
  } else {
    int n = sw.n; static uint32_t top_fr; static float top_c;
    if (top_fr != sv_frame) { top_fr = sv_frame; top_c = 2; for (int i = 0; i < n; i++) { float l = sv_loss_db(sw.s11[i]); if (l + .5f > top_c) top_c = ceilf(l + .5f); } }
    float top = top_c;
    p.x0 = sw.freq_hz[0] / 1e6f; p.x1 = sw.freq_hz[n - 1] / 1e6f; p.y0 = 0; p.y1 = top;
    float st = nice_step(top, 5); int ny = 0; for (float y = 0; y <= top + .01f; y += st) yt[ny++] = y;
    axes(&p, 0, yt, ny, 0, 0);
    if (xy_stale(5)) for (int i = 0; i < n; i++) { xy[2 * i] = PX(&p, sw.freq_hz[i] / 1e6f); xy[2 * i + 1] = PY(&p, sv_loss_db(sw.s11[i])); }
    sv_polyline(xy, n, 2.2f, sv_th->c4, 1);
    sv_text(&sv_pc12, p.r.x + 4, p.r.y + 3, "dB  vs  MHz", sv_th->c3, 0);
  }
}

/* band scan */
static int scan_rows(int *idx) { int n = 0; for (int i = 0; i < NB; i++) if (BANDS[i].g == scan_g && band_ok(i)) idx[n++] = i; return n; }
static sv_rect_t scan_rect(int k, int n) { int rh = n > 8 ? 29 : 34; return R(10, MAIN_Y + 32 + k * (rh + 5), 626, rh); }
static void paint_scan(void) {
  int idx[NB], n = scan_rows(idx);
  if (sv_tile_hit(10, MAIN_Y + 10, 626, 20)) {
    sv_text(&sv_pc12, 24, MAIN_Y + 12, "BAND", sv_th->c3, 0); sv_text(&sv_pc12, 120, MAIN_Y + 12, "BEST SWR" DOT "1 TO 5", sv_th->c3, 0);
    sv_text(&sv_pc12, 468, MAIN_Y + 12, "SWR", sv_th->c3, 2); sv_text(&sv_pc12, 556, MAIN_Y + 12, "AT MHz", sv_th->c3, 2);
    char l[12] = "<= "; char v[6]; fmtf(v, set.limit, 1); cat(l, v); sv_text(&sv_pc12, 622, MAIN_Y + 12, l, sv_th->c3, 2);
  }
  for (int k = 0; k < n; k++) {
    sv_rect_t r = scan_rect(k, n); int i = idx[k];
    if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8)) continue;
    sv_glass(r.x, r.y, r.w, r.h, 7, focused_main(k));
    int ty = r.y + (r.h - 18) / 2;
    sv_text(&sv_sb16, r.x + 14, ty + 1, BANDS[i].id, sv_th->c5, 0);
    int bx = 120, bw = 270, by = r.y + r.h / 2 - 5;
    sv_rrect(bx, by, bw, 10, 5, sv_th->c0, 200, 0, 0);
    if (scan_r[i].done) {
      float s = scan_r[i].swr, frac = (5 - (s > 5 ? 5 : s)) / 4; if (frac < .03f) frac = .03f;
      int g = grade(s), w = (int)(bw * frac);
      if (g == 0) { for (int xx = 0; xx < w; xx++) sv_fill(bx + xx, by, 1, 10, sv_mix(sv_th->c4, sv_th->vio, (uint8_t)(xx * 255 / bw))); }
      else sv_rrect(bx, by, w, 10, 5, gcol(g), 255, 0, 0);
      char b[16]; fswr(b, s); sv_text(&sv_pm17, 468, ty - 1, b, gcol(g), 2);
      fmhz(b, scan_r[i].f); sv_text(&sv_pm11, 556, ty + 3, b, sv_th->c3, 2);
      fmtf(b, scan_r[i].pct * 100, 0); cat(b, "%"); sv_text(&sv_pc12, 622, ty + 2, b, sv_th->c3, 2);
    } else sv_text(&sv_pm17, 468, ty - 1, i == scan_i ? "..." : "-", sv_th->c3, 2);
    sv_fill(bx + (int)(bw * (1 - (set.limit - 1) / 4)), by - 3, 2, 16, sv_th->c5);
  }
}

/* analyzer */
static float na_val(int i, int *clipped) {
  (void)clipped;
  if (na_s21) { const float *t = sw.s21[i]; float m = sqrtf(t[0] * t[0] + t[1] * t[1]); return 20 * log10f(m > 1e-5f ? m : 1e-5f); }
  const float *g = sw.s11[i]; float r_, x_;
  switch (na_fmt) { case F_LOG: return sv_rl_db(g); case F_SWR: return sv_swr(g); case F_PHASE: return atan2f(g[1], g[0]) * 57.2958f; default: sv_z(g, &r_, &x_); return r_; }
}
static int na_mk_idx(int k) {
  int n = sw.n;
  if (na_mk[k] > 0) { int bi = 0; for (int i = 0; i < n; i++) if (fabsf(sw.freq_hz[i] / 1e6f - na_mk[k]) < fabsf(sw.freq_hz[bi] / 1e6f - na_mk[k])) bi = i; return bi; }
  if (k == 0) { int bi = 0; for (int i = 1; i < n; i++) if (na_s21 ? na_val(i, 0) > na_val(bi, 0) : sv_swr(sw.s11[i]) < sv_swr(sw.s11[bi])) bi = i; return bi; }
  return k == 1 ? n / 4 : 3 * n / 4;
}
static void paint_na(void) {
  sv_rect_t P0 = R(10, 42, 626, 306);
  if (sv_tile_hit(P0.x - 4, P0.y - 4, P0.w + 8, P0.h + 8)) {
    sv_glass(P0.x, P0.y, P0.w, P0.h, 10, 0);
    static const char *FN[] = {"LOG MAG", "SWR", "SMITH", "PHASE", "R+jX"};
    char t[64]; strcpy(t, na_s21 ? "S21" DOT : "S11" DOT); cat(t, _(na_s21 ? "LOG MAG" : FN[na_fmt]));
    int w = sv_text(&sv_sb16, P0.x + 10, P0.y + 7, t, sv_th->acct, 0);
    char r[40]; fmhz(r, na_lo); cat(r, " - "); char v[12]; fmhz(v, na_hi); cat(r, v); cat(r, " MHz" DOT); { char np[8]; fmtf(np, (float)(have_sw ? sw.n : npts()), 0); cat(r, np); } cat(r, " PTS");
    sv_text(&sv_pr14, P0.x + 18 + w, P0.y + 8, r, sv_th->c3, 0);
    int harm = na_hi > HARM5_MHZ;            /* 5th harmonic: much less signal, readings get noisier */
    const char *tag = harm ? (na_s21 ? "PORT 1 > 2" DOT "5TH HARMONIC" : "PORT 1" DOT "5TH HARMONIC") : na_s21 ? "PORT 1 > PORT 2" : "PORT 1"; int tw = sv_text_w(&sv_pc12, tag) + 16;
    sv_rrect(P0.x + P0.w - 10 - tw, P0.y + 6, tw, 22, 7, harm ? sv_th->cau : sv_th->c2, 255, harm ? sv_th->cau : sv_th->c2, 255); sv_text(&sv_pc12, P0.x + P0.w - 2 - tw, P0.y + 9, tag, harm ? sv_th->ontag : sv_th->c5, 0);
    sv_rect_t pr = R(P0.x + 8, P0.y + 34, P0.w - 16, P0.h - 42);
    if (!have_sw) empty_plot(pr, "SWEEPING");
    else if (!na_s21 && na_fmt == F_SMITH) {
      /* chart as large as the panel height allows, on the left; the active
         marker in full beside it */
      float rr = pr.h / 2.f - 8, cx = pr.x + 26 + rr, cy = pr.y + pr.h / 2.f, *xy = XY;
      smith(cx, cy, rr);
      {
        int ix = (int)(cx + rr + 40), iw = pr.x + pr.w - ix - 6, iy = pr.y + 6;
        if (sv_tile_hit(ix - 4, iy - 4, iw + 8, pr.h)) {
          int i = na_mk_idx(na_amk); const float *g = sw.s11[i];
          float r_, x_; sv_z(g, &r_, &x_);
          float fhz = sw.freq_hz[i], mag = sqrtf(g[0] * g[0] + g[1] * g[1]), ang = atan2f(g[1], g[0]) * 57.29578f;
          char h[24] = "M1" DOT, f[16]; h[1] = (char)('1' + na_amk); fmhz(f, fhz / 1e6f); cat(h, f); cat(h, " MHz");
          sv_text(&sv_pc12, ix, iy, h, sv_th->acct, 0);
          char z[32]; fzj(z, r_, x_);
          sv_text(&sv_pc12, ix + sv_text_w(&sv_pc12, h) + 14, iy, "IMPEDANCE, " OHM, sv_th->c3, 0);
          sv_text(&sv_pm17, ix, iy + 22, z, sv_th->c5, 0);
          char v[24]; const char *K[4] = {"SWR", "RETURN LOSS", "REFLECTION", ""};
          char V[4][24];
          fswr(V[0], sv_swr(g));
          fmtf(V[1], -sv_rl_db(g), 1); cat(V[1], " dB");
          fmtf(V[2], mag, 3); cat(V[2], " AT "); fmtf(v, ang, 0); cat(V[2], v); cat(V[2], " DEG");
          /* series equivalent at this frequency */
          if (x_ >= 0) { K[3] = "SERIES L"; float l = x_ / (6.2832f * fhz);
            if (l >= 1e-6f) { fmtf(V[3], l * 1e6f, 3); cat(V[3], " uH"); } else { fmtf(V[3], l * 1e9f, 1); cat(V[3], " nH"); } }
          else { K[3] = "SERIES C"; float c = -1 / (6.2832f * fhz * x_);
            if (c >= 1e-9f) { fmtf(V[3], c * 1e9f, 2); cat(V[3], " nF"); } else { fmtf(V[3], c * 1e12f, 1); cat(V[3], " pF"); } }
          for (int k = 0; k < 4; k++) {
            int y = iy + 62 + k * 46;
            sv_hline(ix, ix + iw, y - 6, sv_th->c2, 255);
            sv_text(&sv_pc12, ix, y, K[k], sv_th->c3, 0);
            sv_text(&sv_pm17, ix, y + 16, V[k], sv_th->c5, 0);
          }
        }
      }
      if (xy_stale(7)) for (int i = 0; i < sw.n; i++) { xy[2 * i] = cx + sw.s11[i][0] * rr; xy[2 * i + 1] = cy - sw.s11[i][1] * rr; }
      sv_polyline(xy, sw.n, 2, sv_th->c4, 1);
      for (int k = 0; k < 3; k++) { int i = na_mk_idx(k); sv_disc(xy[2 * i], xy[2 * i + 1], 4.5f, k == na_amk ? sv_th->c5 : sv_th->c3, 255); }
    } else {
      plot_t p; p.r = R(pr.x + 44, pr.y + 8, pr.w - 54, pr.h - 30);
      p.x0 = sw.freq_hz[0] / 1e6f; p.x1 = sw.freq_hz[sw.n - 1] / 1e6f;
      float yt[8]; int ny = 0;
      if (na_s21) { p.y0 = -80; p.y1 = 0; for (int i = 0; i < 5; i++) yt[ny++] = -20.f * i; }
      else if (na_fmt == F_LOG) { p.y0 = -40; p.y1 = 0; for (int i = 0; i < 5; i++) yt[ny++] = -10.f * i; }
      else if (na_fmt == F_SWR) { p.y0 = 1; p.y1 = 10; float T[] = {1, 2, 4, 6, 8, 10}; for (int i = 0; i < 6; i++) yt[ny++] = T[i]; }
      else if (na_fmt == F_PHASE) { p.y0 = -180; p.y1 = 180; for (int i = 0; i < 5; i++) yt[ny++] = -180 + 90.f * i; }
      else { p.y0 = -150; p.y1 = 300; float T[] = {-150, -100, -50, 0, 50, 100, 200, 300}; for (int i = 0; i < 8; i++) yt[ny++] = T[i]; }
      axes(&p, p.x1 - p.x0 > 50 ? 0 : 1, yt, ny, 0, 0);
      if (!na_s21 && na_fmt == F_SWR) sv_hdash(p.r.x, p.r.x + p.r.w, (int)PY(&p, 2), sv_th->bad, 6, 4);
      float *xy = XY;
      if (!na_s21 && na_fmt == F_RX) {      /* X first, under R, with its own color */
        sv_hdash(p.r.x, p.r.x + p.r.w, (int)PY(&p, 0), sv_th->c3, 2, 3);
        if (xy_stale(9)) for (int i = 0; i < sw.n; i++) { float r_, x_; sv_z(sw.s11[i], &r_, &x_); x_ = x_ < p.y0 ? p.y0 : x_ > p.y1 ? p.y1 : x_; xy[2 * i] = PX(&p, sw.freq_hz[i] / 1e6f); xy[2 * i + 1] = PY(&p, x_); }
        sv_polyline(xy, sw.n, 2, sv_th->vio, 0);
        sv_text(&sv_pc12, p.r.x + 6, p.r.y + 3, "R  RESISTANCE", sv_th->c4, 0); sv_text(&sv_pc12, p.r.x + 96, p.r.y + 3, "X  REACTANCE", sv_th->vio, 0);
      }
      if (xy_stale(8)) for (int i = 0; i < sw.n; i++) { float v = na_val(i, 0); v = v < p.y0 ? p.y0 : v > p.y1 ? p.y1 : v; xy[2 * i] = PX(&p, sw.freq_hz[i] / 1e6f); xy[2 * i + 1] = PY(&p, v); }
      sv_polyline(xy, sw.n, 2, sv_th->c4, 1);
      for (int k = 0; k < 3; k++) { int i = na_mk_idx(k); char l[4] = "M1"; l[1] = (char)('1' + k); tri_marker(xy[2 * i], xy[2 * i + 1], p.r, l, k == na_amk ? sv_th->c5 : sv_th->c3); }
    }
  }
  for (int k = 0; k < 3; k++) {
    sv_rect_t r = R(10 + k * 210, 354, 202, 52);
    if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8) || !have_sw) continue;
    sv_glass(r.x, r.y, r.w, r.h, 8, 0);
    int i = na_mk_idx(k); char l[48] = "M1"; l[1] = (char)('1' + k); if (na_mk[k] <= 0) { cat(l, DOT); cat(l, _("AUTO")); }
    sv_text(&sv_pc12, r.x + 10, r.y + 6, l, k == na_amk ? sv_th->acct : sv_th->c3, 0);
    char f[12]; fmhz(f, sw.freq_hz[i] / 1e6f); sv_text(&sv_pm11, r.x + r.w - 10, r.y + 8, f, k == na_amk ? sv_th->acct : sv_th->c3, 2);
    char v[24]; float val = na_val(i, 0);
    if (na_s21 || na_fmt == F_LOG) { fmtf(v, val, 2); cat(v, " dB"); }
    else if (na_fmt == F_SWR) fswr(v, val);
    else if (na_fmt == F_PHASE) { fmtf(v, val, 1); cat(v, " DEG"); }
    else { float r_, x_; sv_z(sw.s11[i], &r_, &x_); fzj(v, r_, x_); }
    sv_text(&sv_pm17, r.x + 10, r.y + 24, v, sv_th->c5, 0);
  }
}

/* filter check */
static const char *const KIND_N[SV_F_KINDS] = {"NO SIGNAL", "NO EDGE", "LOW PASS", "HIGH PASS", "BAND PASS", "NOTCH"};   /* by SV_F_* */
static float filt_mark(void) { return fl_mk > 0 ? fl_mk : fl.kind == SV_F_NOTCH ? fl.min_mhz : fl.peak_mhz; }
/* FIT: sweep just the part that matters. Pressed again, back to the range before. */
static void filt_zoom(void) {
  float lo = 0, hi = 0;
  if (fl_back) { lo = fl_lo0; hi = fl_hi0; fl_back = 0; }
  else {
    if (have_sw) {
      float w = fl.lo > 0 && fl.hi > 0 ? fl.hi - fl.lo : 0;
      if ((fl.kind == SV_F_BP || fl.kind == SV_F_NOTCH) && w > 0) { lo = fl.lo - 2 * w; hi = fl.hi + 2 * w; }
      else if (fl.kind == SV_F_LP && fl.hi > 0) { lo = .001f; hi = fl.hi * 3; }
      else if (fl.kind == SV_F_HP && fl.lo > 0) { lo = fl.lo / 4; hi = fl.lo * 3; }
    }
    if (hi <= 0) { toast("NO FILTER EDGE TO ZOOM TO"); return; }
    if (hi - lo < .1f) hi = lo + .1f;
    fl_lo0 = fl_lo; fl_hi0 = fl_hi; fl_back = 1;
  }
  if (lo < sv_port_fmin_mhz()) lo = sv_port_fmin_mhz();
  if (hi > sv_port_fmax_mhz()) hi = sv_port_fmax_mhz();
  fl_lo = roundf(lo * 1000) / 1000; fl_hi = roundf(hi * 1000) / 1000; fl_mk = 0; have_sw = 0; request();
}
static int filt_y;                          /* next readout row */
static void filt_row(const char *k, float v, int dec, const char *unit) {
  int x = RO.x + 14, r = RO.x + RO.w - 12; char b[24];
  sv_hline(x, r, filt_y, sv_th->c2, 160);
  sv_text(&sv_pc12, x, filt_y + 9, k, sv_th->c3, 0);
  if (v <= 0) strcpy(b, "-"); else if (dec < 0) fmhz(b, v); else fmtf(b, v, dec);   /* a dash: outside the sweep */
  if (v > 0) cat(b, unit);
  sv_text(&sv_pm17, r, filt_y + 6, b, sv_th->c5, 2);
  filt_y += 31;
}
static void paint_filt(void) {
  if (sv_tile_hit(RO.x - 4, RO.y - 4, RO.w + 8, RO.h + 8)) {
    sv_glass(RO.x, RO.y, RO.w, RO.h, 10, 0);
    int x = RO.x + 14, y = RO.y + 10, k = fl.kind;
    if (!have_sw) sv_text(&sv_sb74, x, y + 18, "-", sv_th->c3, 0);
    else if (k == SV_F_NONE) {
      sv_text(&sv_sb20, x, y, KIND_N[k], sv_th->bad, 0);
      sv_lines(&sv_pr14, x, y + 34, 20, "Nothing gets from port 1\nto port 2. Connect the\nfilter between them.", sv_th->c5);
    } else {
      char b[16]; float il = -fl.peak_db; if (il < 0 && il > -.3f) il = 0;      /* a hair over 0 dB is noise, not gain */
      sv_text(&sv_sb20, x, y, KIND_N[k], sv_th->acct, 0);
      fmtf(b, il, 1); sv_text(&sv_sb44, x - 1, y + 28, b, il <= 1 ? sv_th->ok : il <= 3 ? sv_th->cau : sv_th->bad, 0);
      sv_text(&sv_pc12, x, y + 78, "dB LEAST LOSS", sv_th->c3, 0);
      filt_y = y + 100;
      if (k == SV_F_LP || k == SV_F_HP) {
        filt_row("CUTOFF MHz", k == SV_F_LP ? fl.hi : fl.lo, -1, "");
        filt_row("20 dB DOWN AT", k == SV_F_LP ? fl.hi20 : fl.lo20, -1, "");
        filt_row(k == SV_F_LP ? "AT 2X CUTOFF" : "AT HALF CUTOFF", fl.far_db, 1, " dB");
      } else if (k != SV_F_FLAT) {
        int both = fl.lo > 0 && fl.hi > 0;
        filt_row("LOW EDGE MHz", fl.lo, -1, ""); filt_row("HIGH EDGE MHz", fl.hi, -1, "");
        filt_row("WIDTH MHz", both ? fl.hi - fl.lo : 0, -1, "");
        if (k == SV_F_BP) { filt_row("CENTER MHz", both ? (fl.lo + fl.hi) / 2 : 0, -1, ""); filt_row("20 dB WIDTH", fl.lo20 > 0 && fl.hi20 > 0 ? fl.hi20 - fl.lo20 : 0, -1, ""); }
        else { filt_row("DEEPEST AT", fl.min_mhz, -1, ""); filt_row("DEPTH", fl.peak_db - fl.min_db, 1, " dB"); }
      } else { sv_lines(&sv_pr14, x, filt_y + 6, 20, "No filter edge in this\nsweep. Widen the start\nand stop frequencies.", sv_th->c5); filt_y += 76; }
      { float w = sv_swr_at(&sw, filt_mark()); filt_row("SWR AT MARKER", w, w < 10 ? 2 : 0, ""); }
      if (!sv_port_cal_has_thru()) sv_lines(&sv_pc12, x, RO.y + RO.h - 38, 16, "Loss is not exact until you\ncalibrate with ADD THRU.", sv_th->cau);
    }
  }
  if (!sv_tile_hit(PW.x - 4, PW.y - 4, PW.w + 8, PW.h + 8)) return;
  char r[40]; fmhz(r, fl_lo); cat(r, " - "); { char t[12]; fmhz(t, fl_hi); cat(r, t); } cat(r, " MHz");
  plot_panel_head("S21", r, fl_hi > HARM5_MHZ ? "5TH HARMONIC" : "PORT 1 > PORT 2", fl_hi > HARM5_MHZ ? sv_th->cau : sv_th->c2, fl_hi > HARM5_MHZ ? sv_th->ontag : sv_th->c5);
  sv_rect_t pr = R(PW.x + 8, PW.y + 34, PW.w - 16, PW.h - 42);
  if (!have_sw) { empty_plot(pr, "SWEEPING"); return; }
  plot_t p; p.r = R(pr.x + 40, pr.y + 10, pr.w - 50, pr.h - 56);
  p.x0 = sw.freq_hz[0] / 1e6f; p.x1 = sw.freq_hz[sw.n - 1] / 1e6f; p.y0 = -80; p.y1 = 0;
  static const float yt[5] = {0, -20, -40, -60, -80};
  axes(&p, p.x1 - p.x0 > 50 ? 0 : p.x1 - p.x0 > 4 ? 1 : 2, yt, 5, 0, 0);
  float *xy = XY;
  if (fl.kind > SV_F_FLAT) {                 /* the 3 dB line and the edges it finds */
    sv_hdash(p.r.x, p.r.x + p.r.w, (int)PY(&p, fl.peak_db - 3 < 0 ? fl.peak_db - 3 : 0), sv_th->cau, 6, 4);
    if (fl.lo > 0) sv_vdash((int)PX(&p, fl.lo), p.r.y, p.r.y + p.r.h, sv_th->cau, 4, 4);
    if (fl.hi > 0) sv_vdash((int)PX(&p, fl.hi), p.r.y, p.r.y + p.r.h, sv_th->cau, 4, 4);
  }
  for (int t = 0; t < 2; t++) {              /* S11 first, under S21 */
    if (xy_stale(10 + t)) for (int i = 0; i < sw.n; i++) {
      const float *g = t ? sw.s21[i] : sw.s11[i]; float m = g[0] * g[0] + g[1] * g[1], v = 10 * log10f(m > 1e-8f ? m : 1e-8f);
      xy[2 * i] = PX(&p, sw.freq_hz[i] / 1e6f); xy[2 * i + 1] = PY(&p, v > 0 ? 0 : v < -80 ? -80 : v); }
    sv_polyline(xy, sw.n, t ? 2.2f : 1.2f, t ? sv_th->c4 : sv_th->vio, t);
  }
  { float mk = filt_mark(), v = sv_s21_db(&sw, mk); char b[48], q[16];
    tri_marker(PX(&p, mk), PY(&p, v > 0 ? 0 : v < -80 ? -80 : v), p.r, "M", sv_th->c5);
    int ly = p.r.y + p.r.h + 24;
    strcpy(b, "M  "); fmhz(q, mk); cat(b, q); cat(b, " MHz  "); fmtf(q, v, 1); cat(b, q); cat(b, " dB");
    sv_text(&sv_pm11, p.r.x, ly, b, sv_th->c5, 0);
    int x = p.r.x + p.r.w - 2;
    x -= sv_text(&sv_pc12, x, ly - 1, "S11 MATCH", sv_th->vio, 2) + 12;
    sv_text(&sv_pc12, x, ly - 1, "S21", sv_th->c4, 2); }
}

/* calibration */
/* Every reading is measured against the load, so an open or a short is never
   kept as one. A load that is only off in part of the range is the operator's
   call. A short kept over a wrong open step is still refused at the load. */
static int cal_can_force(void) {
  if (cw.steps[cw.i] == SV_STD_ISOLN && cw.seen == SV_STD_THRU) return 0;     /* the ports are joined: nothing to isolate */
  return cw.stage == CS_ERROR && (cw.steps[cw.i] != SV_STD_LOAD || cw.seen == SV_STD_LOADPART);
}
static const char *STDN[] = {"OPEN", "SHORT", "LOAD", "THRU", "NOTHING", "LOAD", "LOAD", "ISOLATION"};   /* by SV_STD_* */
/* The part drawn on port 1 (or the thru cable), with its name beside it so the
   shapes need no legend. lift > 0 holds it above the port with an arrow down. */
static void cal_part(int px, int by, int std, int lift, sv_color_t nc) {
  if (std == SV_STD_NONE) return;            /* nothing found: leave the ports bare */
  if (std == SV_STD_ISOLN) {                 /* a load on each port, one name between them */
    cal_part(px, by, SV_STD_LOADPART, lift, nc); cal_part(px + 136, by, SV_STD_LOADPART, lift, nc);
    sv_text(&sv_pc12, px + 68, by - lift - 52, "LOAD", nc, 1); return; }
  const char *n = STDN[std];  /* sv_text translates it: once only */ int y = by - lift;
  if (std == SV_STD_THRU) {
    for (float t = 0; t < .99f; t += .05f) { float a = 3.14159f * t, a2 = 3.14159f * (t + .05f); sv_line(px + 68 - 68 * cosf(a), y - 28 - 70 * sinf(a), px + 68 - 68 * cosf(a2), y - 28 - 70 * sinf(a2), 8, sv_th->c4, 255); }
    sv_text(sv_text_w(&sv_sb20, n) <= 108 ? &sv_sb20 : &sv_pc12, px + 68, y - 60, n, nc, 1);
    if (lift) { sv_tri(px - 10, by - 48, px + 10, by - 48, px, by - 32, sv_th->c4); sv_tri(px + 126, by - 48, px + 146, by - 48, px + 136, by - 32, sv_th->c4); }
    return;
  }
  sv_fill(px - 13, y - 62, 26, 34, sv_th->c3);
  if (std == SV_STD_SHORT) sv_fill(px - 13, y - 74, 26, 12, sv_th->c5);
  else if (std == SV_STD_OPEN) sv_fill(px - 9, y - 74, 18, 12, sv_th->c2);
  else { sv_fill(px - 10, y - 92, 20, 30, sv_th->c2); sv_text(&sv_pc12, px, y - 85, "50", sv_th->c5, 1); }
  if (std != SV_STD_LOADPART) sv_text(sv_text_w(&sv_sb20, n) <= 172 ? &sv_sb20 : &sv_pc12, px + 26, y - 56, n, nc, 0);
  if (lift) sv_tri(px - 12, by - 52, px + 12, by - 52, px, by - 32, sv_th->c4);
}
static sv_rect_t cal_row(int i) { return R(10, MAIN_Y + 10 + i * 47, 626, 40); }
static void paint_cal(void) {
  if (cw.stage == CS_RANGE) {
    for (int i = 0; i < 7; i++) {
      sv_rect_t r = cal_row(i);
      if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8)) continue;
      sv_glass(r.x, r.y, r.w, r.h, 8, focused_main(i));
      char n[80], lr[32], when[24] = "";
      if (i < 4) { strcpy(n, _(CALR[i].n)); fmhz(lr, CALR[i].lo); cat(lr, " - "); char t[12]; fmhz(t, calr_ok(i) ? calr_hi(i) : CALR[i].hi); cat(lr, t); cat(lr, " MHz"); }
      else if (i == 4) { TF(n, "THIS BAND ONLY \x80 %1", curband()->id, 0); float a, b; sweep_range(curband(), &a, &b); fmhz(lr, a); cat(lr, " - "); char t[12]; fmhz(t, b); cat(lr, t); cat(lr, " MHz"); }
      else if (i == 6) { strcpy(n, "CUSTOM RANGE"); fmhz(lr, cu_lo); cat(lr, " - "); char t[12]; fmhz(t, cu_hi); cat(lr, t); cat(lr, " MHz"); }
      else { strcpy(n, "THIS SWEEP" DOT "ANALYZER"); fmhz(lr, na_lo); cat(lr, " - "); char t[12]; fmhz(t, na_hi); cat(lr, t); cat(lr, " MHz"); }
      int saved = sv_port_cal_saved(cal_slot(i), when, sizeof when);
      sv_text(&sv_pc15, r.x + 14, r.y + 11, n, focused_main(i) ? sv_th->acct : sv_th->c5, 0);
      sv_text(&sv_pr14, r.x + 300, r.y + 12, lr, sv_th->c3, 0);
      sv_disc(r.x + 470, r.y + 20, 4, saved ? sv_th->ok : sv_th->cau, 255);
      char s[32];
      float sl, sh;                      /* this sweep: the saved slot must cover the Analyzer's range now */
      if (i == 6) { saved = saved && sv_port_cal_slot_range(5, &sl, &sh) && fabsf(sl - cu_lo) < 1e-3f && fabsf(sh - cu_hi) < 1e-3f; strcpy(s, saved ? "SAVED" : "TYPE START AND STOP"); }
      else if (i == 5 && saved && sv_port_cal_slot_range(5, &sl, &sh) && (sl > na_lo + 1e-3f || sh < na_hi - 1e-3f)) { strcpy(s, "OLDER RANGE, REDO"); saved = 0; }
      else if (saved) { strcpy(s, "SAVED"); if (when[0]) { cat(s, " "); cat(s, when); } }
      else strcpy(s, i < 4 ? (calr_ok(i) ? "NOT CALIBRATED" : "ABOVE THIS UNIT") : i == 4 ? "TIGHTEST FIT" : "NOT CALIBRATED");
      sv_text(&sv_pr14, r.x + 482, r.y + 12, s, sv_th->c3, 0);
    }
    if (sv_tile_hit(14, MAIN_Y + 340, 620, 78)) {
      sv_lines(&sv_pr14, 16, MAIN_Y + 344, 20, "Each saved range is used for every sweep inside it. This band and this\nsweep fit tightest and are the most accurate. Use the kit's open, short\nand load on the end of the cable you will measure through.", sv_th->c3);
    }
    return;
  }
  sv_rect_t A = R(10, 44, 290, 398), T = R(310, 44, 326, 398);
  int st = cw.stage == CS_DONE ? -1 : cw.steps[cw.i], thru = st == SV_STD_THRU, iso = st == SV_STD_ISOLN;
  if (sv_tile_hit(A.x - 4, A.y - 4, A.w + 8, A.h + 8)) {
    sv_glass(A.x, A.y, A.w, A.h, 10, 0);
    int bx = A.x + 25, by = A.y + 190;
    sv_rrect(bx, by, 240, 140, 12, sv_th->c2, 255, 0, 0); sv_rrect(bx + 14, by + 18, 212, 108, 6, sv_th->c0, 255, 0, 0);
    sv_fill(bx + 38, by - 28, 28, 28, SV_HEX(0xb49b5a)); sv_fill(bx + 174, by - 28, 28, 28, SV_HEX(0xb49b5a));
    sv_text(&sv_pc12, bx + 52, by + 26, "PORT 1", sv_th->c3, 1); sv_text(&sv_pc12, bx + 188, by + 26, "PORT 2", sv_th->c3, 1);
    const char *lab = cw.stage == CS_MEASURE ? "MEASURING" : cw.stage == CS_ERROR ? "CHECK PART" : cw.stage == CS_DONE ? "SAVED" : thru ? "PORT 1 TO 2" : iso ? "BOTH PORTS" : "PORT 1";
    sv_text(&sv_sb20, bx + 120, by + 66, lab, cw.stage == CS_DONE ? sv_th->ok : sv_th->c4, 1);
    int px = bx + 52;
    if (cw.stage == CS_DONE) { sv_disc(A.x + 145, A.y + 90, 34, sv_th->ok, 255); sv_line(A.x + 127, A.y + 90, A.x + 139, A.y + 102, 7, sv_th->ontag, 255); sv_line(A.x + 139, A.y + 102, A.x + 161, A.y + 78, 7, sv_th->ontag, 255); }
    else if (cw.stage == CS_ATTACH) cal_part(px, by, st, 34, sv_th->acct);     /* the part to put on, above the port */
    else if (cw.stage == CS_ERROR) cal_part(px, by, cw.seen == SV_STD_LOADPART ? SV_STD_LOAD : cw.seen, 0, sv_th->bad);   /* what is on the port, as it reads */
    else cal_part(px, by, st, 0, sv_th->acct);
  }
  if (!sv_tile_hit(T.x - 4, T.y - 4, T.w + 8, T.h + 8)) return;
  sv_glass(T.x, T.y, T.w, T.h, 10, 0);
  int x = T.x + 18, y = T.y + 18; char a[96], b[64], c[80];
  char nm[48]; strcpy(nm, _(cw.range < 4 ? CALR[cw.range].n : cw.range == 5 ? "THIS SWEEP" : cw.range == 6 ? "CUSTOM RANGE" : curband()->id));
  char k[8]; fmtf(k, (float)(cw.i + 1), 0); char kk[8]; fmtf(kk, (float)cw.nsteps, 0);
  TF(a, "STEP %1 OF %2", k, kk); cat(a, DOT); cat(a, nm);
  sv_color_t bc = sv_th->acct, ac = sv_th->c3;
  const char *d1 = "", *d2 = ""; static char part[80];
  switch (cw.stage) {
  case CS_ATTACH: strcpy(b, STDN[st]); strcpy(c, _(thru ? "CABLE PORT 1 TO PORT 2" : iso ? "A LOAD ON BOTH PORTS" : "ON PORT 1")); d1 = thru ? "Connect the thru cable between the ports." : "Put the standard on port 1, finger tight."; d2 = "Press the knob when it is on.";
    if (iso) { d1 = "One load on port 1 and one on port 2."; d2 = "No second load? Leave port 2 empty."; } break;
  case CS_MEASURE: strcpy(b, STDN[st]); strcpy(c, _("MEASURING")); d1 = "Hold still. Do not touch the cable."; break;
  case CS_ERROR: strcpy(a, _("WRONG STANDARD")); ac = sv_th->bad; strcpy(b, STDN[cw.seen]); bc = sv_th->bad; TF(c, "EXPECTED %1", _(iso ? "LOAD" : STDN[st]), 0);
    d1 = "Swap in the right part and press the knob.";
    d2 = st == SV_STD_LOAD ? "Every reading depends on it. Try another load." : "If the part is right, choose Use anyway.";
    if (iso && cw.seen == SV_STD_THRU) d2 = "";
    if (cw.seen == SV_STD_LOADFIRST) {      /* the part at fault went on a step ago */
      TF(a, "WRONG STANDARD IN STEP %1", "1", 0); TF(c, "EXPECTED %1", _("OPEN"), 0);
      d1 = "Step 1 was measured with the load on."; d2 = "Press the knob to go back and redo it."; }
    else if (cw.seen == SV_STD_LOADPART) {
      strcpy(a, _("CHECK THE LOAD")); strcpy(c, _("NOT 50 OHMS EVERYWHERE"));
      float pl, ph; char l[12], h[12]; sv_port_cal_part(&pl, &ph); fmhz(l, pl); fmhz(h, ph);
      TF(part, "It is off near %1 - %2 MHz.", l, h); d1 = part; d2 = "Tighten it, or try another load."; }
    break;
  default: strcpy(a, _("CALIBRATION SAVED")); strcpy(b, nm); bc = sv_th->ok; fmhz(c, cw.lo); cat(c, " - "); char t[12]; fmhz(t, cw.hi); cat(c, t); cat(c, " MHz"); d1 = "Every band inside this range now uses it."; break;
  }
  sv_text(&sv_pc12, x, y, a, ac, 0);
  if (sv_text_w(&sv_sb44, b) <= 290) sv_text(&sv_sb44, x, y + 22, b, bc, 0);
  else sv_text(&sv_sb20, x, y + 34, b, bc, 0);          /* a long word in another language */
  sv_text(&sv_sb16, x, y + 80, c, sv_th->c5, 0);
  sv_text(&sv_pr14, x, y + 114, d1, sv_th->c3, 0);
  sv_text(&sv_pr14, x, y + 134, d2, sv_th->c3, 0);
  if (cw.stage == CS_ATTACH && cw.i == 0 && cal_misses()) {   /* this range leaves out what was just measured */
    sv_text(&sv_pc12, x, y + 166, "NOT YOUR LAST SWEEP", sv_th->cau, 0);
    sv_text(&sv_pr14, x, y + 186, cal_warn, sv_th->c3, 0);
  }
  if (cw.stage == CS_ERROR) { char rw[56]; sv_port_cal_raw(rw, sizeof rw); sv_text(&sv_pc12, x, y + 160, rw, sv_th->c3, 0); }
  if (cw.stage == CS_MEASURE) { sv_rrect(x, y + 166, T.w - 36, 10, 5, sv_th->c0, 200, 0, 0); sv_rrect(x, y + 166, (T.w - 36) / 2, 10, 5, sv_th->c4, 255, 0, 0); }
  int cwd = (T.w - 36 - (cw.nsteps - 1) * 6) / cw.nsteps, cx = x, spare = T.w - 36 - (cw.nsteps - 1) * 6;
  #define STEPN(i) (cw.steps[i] == SV_STD_ISOLN ? "ISOLN" : STDN[cw.steps[i]])
  for (int i = 0; i < cw.nsteps; i++) spare -= sv_text_w(&sv_pc12, STEPN(i));
  for (int i = 0; i < cw.nsteps; i++, cx += cwd + 6) {
    if (cw.nsteps > 4) cwd = sv_text_w(&sv_pc12, STEPN(i)) + spare / cw.nsteps;   /* five: as wide as each word needs */
    int cy = T.y + T.h - 48, done = i < cw.i || cw.stage == CS_DONE, now = i == cw.i && cw.stage != CS_DONE;
    sv_rrect(cx, cy, cwd, 30, 7, now ? sv_th->c4 : done ? sv_mix(sv_th->c4, sv_th->c0, 180) : sv_th->c0, 230, now ? sv_th->c4 : sv_th->c2, 255);
    sv_text(&sv_pc12, cx + cwd / 2, cy + 7, STEPN(i), now ? sv_th->onacc : done ? sv_th->c5 : sv_th->c3, 1);
  }
}

/* log */
static sv_rect_t log_row(int i) { return R(10, MAIN_Y + 10 + i * 41, 626, 36); }
static void paint_log(void) {
  int n = sv_port_log_count();
  if (!n) { if (sv_tile_hit(10, MAIN_Y + 10, 600, 30)) sv_text(&sv_pr14, 20, MAIN_Y + 18, "Nothing saved yet. Use Save on any measurement.", sv_th->c3, 0); return; }
  for (int i = 0; i < n && i < 9; i++) {
    sv_rect_t r = log_row(i);
    if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8)) continue;
    sv_glass(r.x, r.y, r.w, r.h, 8, focused_main(i));
    char nm[32], sm[48]; sv_port_log_name(i, nm, sizeof nm, sm, sizeof sm);
    sv_text(&sv_sb16, r.x + 14, r.y + 9, nm, focused_main(i) ? sv_th->acct : sv_th->c5, 0);
    sv_text(&sv_pr14, r.x + 230, r.y + 9, sm, sv_th->c5, 0);
  }
}

/* settings */
#define NSET 9
static sv_rect_t set_row(int i) { return R(10, MAIN_Y + 8 + i * 40, 626, 37); }
static void set_val(int i, char *v, const char **k, const char **d) {
  static const char *K[NSET] = {"LANGUAGE", "COLORS", "LIGHT", "UNITS", "DEFAULT CABLE", "KNOB DIRECTION", "KEY BEEP", "SWEEP POINTS", "SWR LIMIT"};
  static const char *D[NSET] = {"Other languages need STATIO.LNG", "Field, Desert, Woodland, Navy, Urban, Daylight, Nebula", "Night for night vision, Sun for glare", "Lengths, distance to fault, trim", "Velocity factor for distance to fault", "For a knob that runs backward", "", "201 shows finer detail, each sweep takes twice as long", "Pass/fail line on every screen"};
  *k = K[i]; *d = D[i];
  switch (i) {
  case 0: strcpy(v, sv_lang_name(sv_lang_current())); break;
  case 1: strcpy(v, sv_pal_names[set.mode < SV_PAL_COUNT ? set.mode : 0]); break;
  case 2: strcpy(v, sv_light_names[set.light < SV_LIGHT_COUNT ? set.light : 0]); break;
  case 3: strcpy(v, UNIT_N[set.units]); break;
  case 4: strcpy(v, CABLES[set.cable].n); break;
  case 5: strcpy(v, set.enc_rev ? "REVERSED" : "NORMAL"); break;
  case 6: strcpy(v, set.beep ? "ON" : "OFF"); break;
  case 7: strcpy(v, set.pts201 ? "201" : "101"); break;
  default: fmtf(v, set.limit, 1); break;
  }
}
#define VER_R  R(10, MAIN_Y + 8 + NSET * 40, 626, 26)   /* firmware version, big enough to read at arm's length */
#define DIAG_R R(10, MAIN_Y + 8 + NSET * 40 + 26, 626, 22)
static void paint_set(void) {
  { sv_rect_t r = VER_R;
    if (sv_tile_hit(r.x, r.y, r.w, r.h)) {
      sv_text(&sv_pc15, r.x + 14, r.y + 5, "FIRMWARE", sv_th->c3, 0);
      sv_text(&sv_sb20, r.x + r.w - 14, r.y + 3, "STATIO VNA " SV_FW_VERSION, sv_th->acct, 2); } }
  { sv_rect_t r = DIAG_R; const char *dg = sv_port_diag();
    if (dg && dg[0] && sv_tile_hit(r.x, r.y, r.w, r.h)) {
      sv_text(&sv_pc12, r.x + 4, r.y + 2, "HARDWARE CHECK", sv_th->c3, 0);
      sv_text(&sv_pc12, r.x + 130, r.y + 2, dg, sv_th->c5, 0); } }
  for (int i = 0; i < NSET; i++) {
    sv_rect_t r = set_row(i);
    if (!sv_tile_hit(r.x - 4, r.y - 4, r.w + 8, r.h + 8)) continue;
    sv_glass(r.x, r.y, r.w, r.h, 8, focused_main(i));
    char v[24]; const char *k, *d; set_val(i, v, &k, &d);
    sv_text(&sv_pc15, r.x + 14, r.y + 9, k, sv_th->c5, 0);
    sv_text(&sv_pr14, r.x + 200, r.y + 10, d, sv_th->c3, 0);
    sv_text(&sv_sb20, r.x + r.w - 14, r.y + 8, v, focused_main(i) ? sv_th->acct : sv_th->acct, 2);
  }
}

/* keypad: 4 rows x 5 columns; the 0 and ENTER keys are two wide */
#define KP_P R(14, MAIN_Y + 10, 618, MAIN_H - 20)
#define KP_D R(26, MAIN_Y + 44, 236, 150)       /* the typed value and what it replaces */
static const struct { char c; uint8_t col, row, span; } KP[] = {
  {'7',0,0,1},{'8',1,0,1},{'9',2,0,1},{'<',3,0,1},{'a',4,0,1},
  {'4',0,1,1},{'5',1,1,1},{'6',2,1,1},{'C',3,1,1},{'b',4,1,1},
  {'1',0,2,1},{'2',1,2,1},{'3',2,2,1},{'X',3,2,1},{'c',4,2,1},
  {'0',0,3,2},{'.',2,3,1},{'E',3,3,2}};
#define NKP ((int)(sizeof KP / sizeof KP[0]))
static int kp_vis(int k) { char c = KP[k].c; return !(c >= 'a' && c <= 'c') || ed.un[c - 'a']; }
static sv_rect_t kp_rect(int k) {
  sv_rect_t P = KP_P; int x0 = P.x + P.w - 12 - 5 * 72 + 6, y0 = P.y + 14;
  return R(x0 + KP[k].col * 72, y0 + KP[k].row * 92, KP[k].span * 72 - 6, 84);
}
static sv_rect_t kp_hit(int k) { return kp_vis(k) ? kp_rect(k) : R(0, 0, 0, 0); }
static void kp_label(int k, char *t) {
  char c = KP[k].c; t[0] = c; t[1] = 0;
  if (c == '<') strcpy(t, "DEL"); else if (c == 'C') strcpy(t, "CLEAR"); else if (c == 'X') strcpy(t, "CANCEL");
  else if (c == 'E') strcpy(t, "ENTER"); else if (c >= 'a' && c <= 'c') strcpy(t, ed.un[c - 'a'] ? ed.un[c - 'a'] : "");
}
static void paint_keypad(void) {
  sv_rect_t P = KP_P;
  if (!sv_tile_hit(P.x - 6, P.y - 6, P.w + 12, P.h + 12)) return;
  sv_glass(P.x, P.y, P.w, P.h, 14, 1);
  sv_text(&sv_sb16, P.x + 16, P.y + 14, ed.title, sv_th->acct, 0);
  sv_rect_t D = KP_D;
  if (sv_tile_hit(D.x, D.y, D.w, D.h)) {
    sv_rrect(D.x, D.y, D.w, 70, 10, sv_th->c0, 220, sv_th->c4, 255);
    char shown[16]; strcpy(shown, ed.eb[0] ? ed.eb : "");
    if (shown[0]) { int w = sv_text(&sv_sb44, D.x + 12, D.y + 10, shown, sv_th->acct, 0);
      sv_text(&sv_pr14, D.x + 18 + w, D.y + 34, ed.unit, sv_th->c3, 0); }
    else sv_text(&sv_pr14, D.x + 14, D.y + 26, "TYPE A VALUE", sv_th->c3, 0);
    char v[64], t[16], t2[40]; fmtf(t, *ed.v, ed.dec); strcpy(t2, t); cat(t2, " "); cat(t2, ed.unit); TF(v, "NOW %1", t2, 0);
    sv_text(&sv_pc12, D.x + 2, D.y + 84, v, sv_th->c5, 0);
    fmtf(t, ed.lo, ed.dec); strcpy(t2, t); cat(t2, " - "); fmtf(t, ed.hi, ed.dec); cat(t2, t); TF(v, "RANGE %1", t2, 0);
    sv_text(&sv_pc12, D.x + 2, D.y + 104, v, sv_th->c3, 0);
    sv_text(&sv_pc12, D.x + 2, D.y + 124, ed.un[0] ? "DIGITS, THEN A UNIT KEY" : "DIGITS, THEN ENTER", sv_th->c3, 0);
  }
  for (int k = 0; k < NKP; k++) {
    if (!kp_vis(k)) continue;
    sv_rect_t r = kp_rect(k);
    if (!sv_tile_hit(r.x - 6, r.y - 6, r.w + 12, r.h + 12)) continue;
    char c = KP[k].c; int unit = c >= 'a' && c <= 'c', act = unit || c == 'E', foc = k == ed.kf;
    sv_color_t fill = foc ? sv_th->c4 : act ? sv_th->c2 : sv_th->bar_top;
    sv_rrect(r.x, r.y, r.w, r.h, 10, fill, foc ? 255 : 230, foc ? sv_th->c5 : sv_th->c2, 255);
    char t[12]; kp_label(k, t);
    int digit = (c >= '0' && c <= '9') || c == '.';
    const sv_font_t *f = digit ? &sv_sb44 : unit ? &sv_pc15 : &sv_pc12;   /* pc15 has lowercase: kHz, MHz */
    int fh = digit ? 44 : unit ? 15 : 12;
    sv_text(f, r.x + r.w / 2, r.y + (r.h - fh) / 2 - (digit ? 4 : 0), t, foc ? sv_th->onacc : act ? sv_th->acct : sv_th->c5, 1);
  }
}

/* overlays */
static sv_rect_t list_row(int k) { return R(123, MAIN_Y + 56 + k * 34, 400, 30); }
static void paint_ov(void) {
  if (ov == OV_NONE) return;
  /* Analyzer: the dial edit is a low strip over the marker readouts, so the
     whole plot stays bright and uncovered while a marker is moved by hand. */
  int strip = ov == OV_EDIT && (scr == SV_SCR_NA || scr == SV_SCR_FILT);
  if (!strip && sv_tile_hit(0, MAIN_Y, MAIN_W, MAIN_H)) sv_blend_rect(0, MAIN_Y, MAIN_W, MAIN_H, SV_HEX(0x05080c), 130);
  if (ov == OV_KEYPAD) { paint_keypad(); return; }
  if (strip) {
    sv_rect_t r = R(10, 352, 626, 94);
    if (!sv_tile_hit(r.x - 6, r.y - 6, r.w + 12, r.h + 12)) return;
    sv_glass(r.x, r.y, r.w, r.h, 14, 1);
    sv_text(&sv_sb16, r.x + 16, r.y + 10, ed.title, sv_th->acct, 0);
    char v[20]; fmtf(v, *ed.v, ed.dec);
    int w = sv_text(&sv_sb44, r.x + 16, r.y + 36, v, sv_th->acct, 0);
    sv_text(&sv_pr14, r.x + 24 + w, r.y + 60, ed.unit, sv_th->c3, 0);
    int cw = 0; char s[3][12];
    for (int i = 0; i < ed.nsteps; i++) { fmtf(s[i], ed.steps[i], ed.dec); cw += sv_text_w(&sv_pc12, s[i]) + 18 + 6; }
    int x = r.x + r.w - 16 - cw + 6, cy = r.y + (r.h - 28) / 2 + 8;
    sv_text(&sv_pc12, x - 40, cy + 6, "STEP", sv_th->c3, 0);
    for (int i = 0; i < ed.nsteps; i++) {
      int sw_ = sv_text_w(&sv_pc12, s[i]) + 18;
      sv_rrect(x, cy, sw_, 28, 7, i == ed.si ? sv_th->c4 : sv_th->bar_top, 255, i == ed.si ? sv_th->c4 : sv_th->c2, 255);
      sv_text(&sv_pc12, x + 9, cy + 6, s[i], i == ed.si ? sv_th->onacc : sv_th->c5, 0); x += sw_ + 6;
    }
    return;
  }
  if (ov == OV_EDIT) {
    sv_rect_t r = R(14, MAIN_Y + 236, 400, 168);
    if (!sv_tile_hit(r.x - 6, r.y - 6, r.w + 12, r.h + 12)) return;
    sv_glass(r.x, r.y, r.w, r.h, 14, 1);
    sv_text(&sv_sb16, r.x + 16, r.y + 14, ed.title, sv_th->acct, 0);
    char v[20]; fmtf(v, *ed.v, ed.dec);
    int w = sv_text(&sv_sb44, r.x + 16, r.y + 40, v, sv_th->acct, 0);
    sv_text(&sv_pr14, r.x + 24 + w, r.y + 64, ed.unit, sv_th->c3, 0);
    sv_text(&sv_pc12, r.x + 16, r.y + 120, "STEP", sv_th->c3, 0);
    int x = r.x + 56;
    for (int i = 0; i < ed.nsteps; i++) {
      char s[12]; fmtf(s, ed.steps[i], ed.dec); int sw_ = sv_text_w(&sv_pc12, s) + 18;
      sv_rrect(x, r.y + 114, sw_, 28, 7, i == ed.si ? sv_th->c4 : sv_th->bar_top, 255, i == ed.si ? sv_th->c4 : sv_th->c2, 255);
      sv_text(&sv_pc12, x + 9, r.y + 120, s, i == ed.si ? sv_th->onacc : sv_th->c5, 0); x += sw_ + 6;
    }
    return;
  }
  sv_rect_t r = R(113, MAIN_Y + 14, 420, 390);
  if (!sv_tile_hit(r.x - 6, r.y - 6, r.w + 12, r.h + 12)) return;
  sv_glass(r.x, r.y, r.w, r.h, 14, 1);
  sv_text(&sv_sb16, r.x + 16, r.y + 14, "BAND", sv_th->acct, 0);
  int s = list_sel - 4; if (s > NB - 9) s = NB - 9; if (s < 0) s = 0;
  for (int k = 0; k < 9; k++) {
    int i = s + k; sv_rect_t q = list_row(k);
    if (i == list_sel) sv_rrect(q.x, q.y, q.w, q.h, 7, sv_th->c4, 60, sv_th->c4, 255);
    sv_text(&sv_pc15, q.x + 10, q.y + 6, BANDS[i].id, !band_ok(i) ? sv_th->c3 : i == list_sel ? sv_th->acct : sv_th->c5, 0);
    float lo, hi; sweep_range(&BANDS[i], &lo, &hi); int sl = sv_port_cal_slot_for(lo, hi);
    char rr[96]; fmhz(rr, BANDS[i].lo); cat(rr, "-"); char t[12]; fmhz(t, BANDS[i].hi); cat(rr, t); cat(rr, DOT); cat(rr, _(GROUP_N[BANDS[i].g])); cat(rr, DOT); cat(rr, _(!band_ok(i) ? "ABOVE UNIT" : sl >= 0 ? "CAL" : "NO CAL"));
    sv_text(&sv_pr14, q.x + q.w - 10, q.y + 7, rr, sv_th->c3, 2);
  }
}
static void paint_toast(void) {
  if (!toast_s[0] || sv_port_ms() > toast_until) return;
  int w = sv_text_w(&sv_pc15, toast_s) + 28;
  if (!sv_tile_hit(12, 46, w, 34)) return;
  sv_rrect(12, 46, w, 34, 8, sv_th->c4, 255, sv_th->c4, 255);
  sv_text(&sv_pc15, 26, 53, toast_s, sv_th->glass ? 0xFFFF : sv_th->ontag, 0);
}
static void paint_boot(void) {
  sv_backdrop();
  mark(325, 120, 150);
  int w = sv_text_w(&sv_sb44, "STATIO VNA");
  sv_text(&sv_sb44, 400 - w / 2, 290, "STATIO", sv_th->c5, 0);
  sv_text(&sv_sb44, 400 - w / 2 + sv_text_w(&sv_sb44, "STATIO "), 290, "VNA", sv_th->acct, 0);
  sv_text(&sv_pc12, 400, 350, "DEEPVNA 101" DOT "HW 3.2", sv_th->c3, 1);
  sv_text(&sv_pr14, 400, 450, "(c) 2026 Anthony \"K4DIA\" Pelfanio", sv_th->c3, 1);
}

static void paint_all(void) {
  if (scr == SV_SCR_BOOT) { paint_boot(); return; }
  sv_backdrop();
  if (sv_th->glass) sv_blend_rect(646, MAIN_Y, 154, MAIN_H, 0x0000, 30);
  switch (scr) {
  case SV_SCR_HOME: paint_home(); break;
  case SV_SCR_ANT: paint_ant_readouts(); paint_ant_plot(); paint_ant_warn(); break;
  case SV_SCR_CABLE: paint_cable(); break;
  case SV_SCR_SCAN: paint_scan(); break;
  case SV_SCR_NA: paint_na(); break;
  case SV_SCR_FILT: paint_filt(); break;
  case SV_SCR_CAL: paint_cal(); break;
  case SV_SCR_LOG: paint_log(); break;
  case SV_SCR_SET: paint_set(); break;
  case SV_SCR_TCAL: paint_tcal(); break;
  }
  paint_status(); paint_soft(); paint_hint(); paint_ov(); paint_toast();
}

/* ---------------------------------------------------------- softkeys */
enum { A_NONE, A_BAND, A_TARGET, A_ELEM, A_VIEW, A_LIMIT, A_SAVE, A_CABLE, A_SPAN, A_CVIEW, A_UNITS, A_GROUP, A_RESCAN,
  A_MEAS, A_FMT, A_START, A_STOP, A_MARKER, A_MOVE, A_THRU, A_MEASURE, A_FORCE, A_REDO, A_CANCEL, A_NEXT, A_ANOTHER,
  A_RESUME, A_DISPLAY, A_SETTINGS, A_DEFAULTS, A_ANT, A_ISO, A_LOG, A_KIND, A_FSTART, A_FSTOP, A_ZOOM, A_FMARK, A_TCAL };
static void sk(int i, const char *k, const char *v, int act) { SK[i].k = k; strncpy(SK[i].v, v, sizeof SK[i].v - 1); SK[i].v[sizeof SK[i].v - 1] = 0; SK[i].on = 0; SK[i].dis = 0; SK[i].act = (uint8_t)act; }
static void soft_fill(void) {
  char b[20]; nsk = 0;
  static const char *VN[] = {"SWR", "RL", "R+jX", "SMITH", "TRIM"};
  switch (scr) {
  case SV_SCR_HOME: sk(0, "RESUME", curband()->id, A_RESUME); sk(1, "DISPLAY", sv_th->name, A_DISPLAY); sk(2, "LOG", "\x1f" "go" "\x1f" "OPEN", A_LOG);
    sk(nsk = 3, "SETTINGS", "\x1f" "go" "\x1f" "OPEN", A_SETTINGS); nsk++; break;   /* new keys go above SETTINGS: it stays last */
  case SV_SCR_FILT: sk(0, "FILTER TYPE", fl_want ? KIND_N[fl_want] : "AUTO", A_KIND); fmhz(b, fl_lo); sk(1, "START MHZ", b, A_FSTART); fmhz(b, fl_hi); sk(2, "STOP MHZ", b, A_FSTOP);
    sk(3, "ZOOM", fl_back ? "BACK" : "FIT", A_ZOOM); if (fl_mk > 0) fmhz(b, fl_mk); else strcpy(b, "AUTO"); sk(4, "MARKER", b, A_FMARK); sk(5, "SAVE", "RESULT", A_SAVE); nsk = 6; break;
  case SV_SCR_ANT: sk(0, "BAND", curband()->id, A_BAND); fmhz(b, target[set.band]); sk(1, "TARGET MHZ", b, A_TARGET);
    flen(b, elem[set.band]); sk(2, set.ant == 0 ? "LEG LENGTH" : "ELEMENT", b, A_ELEM); sk(3, "VIEW", VN[ant_view], A_VIEW);
    if (ant_view == V_TRIM) sk(4, "ANTENNA", ANT_N[set.ant], A_ANT); else { fmtf(b, set.limit, 1); sk(4, "LIMIT", b, A_LIMIT); }
    sk(5, "SAVE", "RESULT", A_SAVE); nsk = 6; break;
  case SV_SCR_CABLE: sk(0, "CABLE", CABLES[set.cable].n, A_CABLE); fdist(b, (float)cab_span); sk(1, "SPAN", b, A_SPAN);
    sk(2, "VIEW", cab_view ? "LOSS" : "DTF", A_CVIEW); sk(3, "UNITS", UNIT_N[set.units], A_UNITS); sk(4, "SAVE", "RESULT", A_SAVE); nsk = 5; break;
  case SV_SCR_SCAN: sk(0, "GROUP", GROUP_N[scan_g], A_GROUP); sk(1, "RESCAN", scan_i < NB ? "SCANNING" : "START", A_RESCAN); fmtf(b, set.limit, 1); sk(2, "LIMIT", b, A_LIMIT); nsk = 3; break;
  case SV_SCR_NA: { static const char *FN[] = {"LOG MAG", "SWR", "SMITH", "PHASE", "R+jX"};
    sk(0, "MEASURE", na_s21 ? "S21" : "S11", A_MEAS); sk(1, "FORMAT", na_s21 ? "LOG MAG" : FN[na_fmt], A_FMT); SK[1].dis = (uint8_t)na_s21;
    fmhz(b, na_lo); sk(2, "START MHZ", b, A_START); fmhz(b, na_hi); sk(3, "STOP MHZ", b, A_STOP);
    char m[4] = "M1"; m[1] = (char)('1' + na_amk); sk(4, "MARKER", m, A_MARKER); if (na_mk[na_amk] > 0) fmhz(b, na_mk[na_amk]); else strcpy(b, "AUTO"); sk(5, "MOVE", b, A_MOVE); nsk = 6; break; }
  case SV_SCR_CAL:
    if (cw.stage == CS_RANGE) { sk(0, "ADD THRU", cw.thru ? "YES" : "NO", A_THRU); SK[0].on = (uint8_t)cw.thru; sk(1, "ADD ISOLATION", cw.iso ? "YES" : "NO", A_ISO); SK[1].on = (uint8_t)cw.iso; nsk = 2; }
    else if (cw.stage == CS_DONE) { sk(0, "NEXT", cw.range >= 5 ? "ANALYZER" : "ANTENNA", A_NEXT); sk(1, "ANOTHER", "RANGE", A_ANOTHER); nsk = 2; }
    else { sk(0, "MEASURE", cw.stage == CS_MEASURE ? "BUSY" : "PRESS", A_MEASURE); nsk = 1;
      if (cw.stage == CS_ERROR && cw.seen == SV_STD_LOADFIRST) { nsk = 0; sk(nsk++, "REDO", "PREV STEP", A_REDO); }   /* measuring again cannot help: go back first */
      if (cal_can_force()) sk(nsk++, "USE ANYWAY", "SAVE IT", A_FORCE);
      if (cw.stage != CS_ERROR || cw.seen != SV_STD_LOADFIRST) sk(nsk++, "REDO", "PREV STEP", A_REDO);
      sk(nsk++, "CANCEL", "EXIT", A_CANCEL); }
    break;
  case SV_SCR_SET: sk(0, "DEFAULTS", "RESTORE", A_DEFAULTS); sk(1, "TOUCH", "CALIBRATE", A_TCAL); nsk = 2; break;
  default: break;
  }
}

static int main_count(void) {
  switch (scr) {
  case SV_SCR_HOME: return 6;
  case SV_SCR_SCAN: { int idx[NB]; return scan_rows(idx); }
  case SV_SCR_CAL: return cw.stage == CS_RANGE ? 7 : 0;
  case SV_SCR_LOG: { int n = sv_port_log_count(); return n > 9 ? 9 : n; }
  case SV_SCR_SET: return NSET;
  default: return 0;
  }
}
static sv_rect_t main_rect(int i) {
  int idx[NB];
  switch (scr) {
  case SV_SCR_HOME: return tile_rect(i);
  case SV_SCR_SCAN: return scan_rect(i, scan_rows(idx));
  case SV_SCR_CAL: return cal_row(i);
  case SV_SCR_LOG: return log_row(i);
  default: return set_row(i);
  }
}

/* -------------------------------------------------------------- actions */
static void edit(const char *title, const char *unit, float *v, float lo, float hi, float s0, float s1, float s2, int dec) {
  ed.title = title; ed.unit = unit; ed.v = v; ed.orig = *v; ed.lo = lo; ed.hi = hi;
  ed.steps[0] = s0; ed.steps[1] = s1; ed.steps[2] = s2; ed.nsteps = s2 > 0 ? 3 : 2; ed.si = 0; ed.dec = dec; ov = OV_EDIT; dirty_all = 1;
}
static float span_f;
/* The range a Calibrate row covers, as cal_start() would save it. */
static void cal_lohi(int range, float *lo, float *hi) {
  float blo, bhi; sweep_range(curband(), &blo, &bhi);   /* the band as Antenna Check sweeps it */
  *lo = range < 4 ? CALR[range].lo : range == 5 ? na_lo : range == 6 ? cu_lo : blo;
  *hi = range < 4 ? calr_hi(range) : range == 5 ? na_hi : range == 6 ? cu_hi : bhi;
  if (*lo < sv_port_fmin_mhz()) *lo = sv_port_fmin_mhz();
  if (*hi > sv_port_fmax_mhz()) *hi = sv_port_fmax_mhz();
}
static int cal_row_misses(int range) {     /* does this row leave out what was just measured? */
  float lo, hi; if (!have_meas || range == 6) return 0; cal_lohi(range, &lo, &hi);
  return lo > meas_lo + 1e-3f || hi < meas_hi - 1e-3f;
}
static int cal_misses(void) {
  if (!cal_row_misses(cw.range)) return 0;
  char l[12], h[12]; fmhz(l, meas_lo); fmhz(h, meas_hi); TF(cal_warn, "%1 - %2 MHz is outside it.", l, h);
  return 1;
}
static void cal_start(int range) {
  cw.range = range; cw.nsteps = 0;
  cw.steps[cw.nsteps++] = SV_STD_OPEN; cw.steps[cw.nsteps++] = SV_STD_SHORT; cw.steps[cw.nsteps++] = SV_STD_LOAD;
  if (cw.iso) cw.steps[cw.nsteps++] = SV_STD_ISOLN;
  if (cw.thru) cw.steps[cw.nsteps++] = SV_STD_THRU;
  cal_lohi(range, &cw.lo, &cw.hi);
  cw.i = 0; cw.stage = CS_ATTACH; focus = 0;
  sv_port_cal_begin(cal_slot(range), cw.lo, cw.hi);
}
static void action(int a) {
  switch (a) {
  case A_RESUME: go(SV_SCR_ANT, 1); break;
  case A_DISPLAY:                       /* next palette; from night or sun, back to the palette */
    if (set.light != SV_LIGHT_NORMAL) set.light = SV_LIGHT_NORMAL; else set.mode = (uint8_t)((set.mode + 1) % SV_PAL_COUNT);
    sv_theme_set(set.mode, set.light); sv_port_save_settings(&set); break;
  case A_SETTINGS: go(SV_SCR_SET, 1); break;
  case A_TCAL: tc.i = tc.bad = tc.miss = 0; go(SV_SCR_TCAL, 1); break;
  case A_BAND: ov = OV_LIST; list_sel = set.band; break;
  case A_TARGET: { const band_t *b = curband(); keypad("TARGET FREQUENCY", "MHz", &target[set.band], b->lo, b->hi, .001f, .01f, .1f, 3, KP_FREQ); break; }
  case A_ELEM: keypad(set.ant == 0 ? "LENGTH OF ONE LEG" : "ELEMENT LENGTH", "m", &elem[set.band], .01f, 200, set.units == SV_U_MM ? .001f : .01f, .1f, 1, set.units == SV_U_MM ? 3 : 2, KP_LEN); break;
  case A_VIEW: ant_view = (ant_view + 1) % NVIEW; break;
  case A_ANT: set.ant = (uint8_t)((set.ant + 1) % 3); save_set(); break;
  case A_LIMIT: keypad("SWR LIMIT", ": 1", &set.limit, 1.1f, 5, .1f, .5f, 0, 1, KP_PLAIN); break;
  case A_SAVE: { char nm[24]; if (sv_port_save(scr == SV_SCR_ANT ? curband()->id : scr == SV_SCR_FILT ? "FILTER" : CABLES[set.cable].n, scr == SV_SCR_FILT ? 2 : 1, nm, sizeof nm) == 0) { char t[72]; TF(t, "SAVED %1", nm, 0); toast(t); beep(1800, 60); } else toast("SAVE FAILED"); break; }
  case A_CABLE: set.cable = (uint8_t)((set.cable + 1) % NCAB); request(); break;
  case A_SPAN: span_f = (float)cab_span; keypad("DISTANCE SPAN", "m", &span_f, 5, 200, 5, 25, 0, 0, KP_LEN); break;
  case A_CVIEW: cab_view = !cab_view; have_sw = 0; request(); break;
  case A_UNITS: next_units(); sv_port_save_settings(&set); break;
  case A_GROUP: scan_g = (scan_g + 1) % 4; go(SV_SCR_SCAN, 0); break;
  case A_RESCAN: go(SV_SCR_SCAN, 0); break;
  case A_MEAS: na_s21 = !na_s21; if (na_s21) { na_lo = 100; na_hi = 200; } else { na_lo = 1; na_hi = 60; } na_mk[0] = na_mk[1] = na_mk[2] = 0; have_sw = 0; request(); toast(na_s21 ? "CONNECT THE DEVICE PORT 1 TO PORT 2" : "PORT 1 ONLY"); break;
  case A_FMT: if (!na_s21) na_fmt = (na_fmt + 1) % 5; break;
  case A_START: keypad("START FREQUENCY", "MHz", &na_lo, sv_port_fmin_mhz(), sv_port_fmax_mhz() - .1f, .1f, 1, 10, 3, KP_FREQ); ed.chain = 1; break;
  case A_STOP: keypad("STOP FREQUENCY", "MHz", &na_hi, na_lo + .1f, sv_port_fmax_mhz(), .1f, 1, 10, 3, KP_FREQ); break;
  case A_MARKER: na_amk = (na_amk + 1) % 3; break;
  case A_MOVE: if (have_sw) { if (na_mk[na_amk] <= 0) na_mk[na_amk] = sw.freq_hz[na_mk_idx(na_amk)] / 1e6f; float st = (na_hi - na_lo) / 200; edit("MARKER", "MHz", &na_mk[na_amk], na_lo, na_hi, st, st * 10, 0, 3); } break;
  case A_THRU: cw.thru = !cw.thru; if (!cw.thru) cw.iso = 0; break;
  case A_ISO: cw.iso = !cw.iso; if (cw.iso) cw.thru = 1; break;          /* isolation only matters for S21, which needs the thru */
  case A_LOG: go(SV_SCR_LOG, 1); break;
  case A_KIND: fl_want = fl_want == 0 ? SV_F_LP : (fl_want + 1) % SV_F_KINDS; if (have_sw) sv_filter_analyze(&sw, fl_want, &fl); break;
  case A_FSTART: keypad("START FREQUENCY", "MHz", &fl_lo, sv_port_fmin_mhz(), sv_port_fmax_mhz() - .1f, .1f, 1, 10, 3, KP_FREQ); ed.chain = 1; break;
  case A_FSTOP: keypad("STOP FREQUENCY", "MHz", &fl_hi, fl_lo + .1f, sv_port_fmax_mhz(), .1f, 1, 10, 3, KP_FREQ); break;
  case A_ZOOM: filt_zoom(); break;
  case A_FMARK: if (have_sw) { if (fl_mk <= 0) fl_mk = filt_mark(); float st = (fl_hi - fl_lo) / 200; edit("MARKER", "MHz", &fl_mk, fl_lo, fl_hi, st, st * 10, 0, 3); } break;
  case A_MEASURE: if (cw.stage == CS_ATTACH || cw.stage == CS_ERROR) { cw.stage = CS_MEASURE; cw.pending = 1; cw.force = 0; } break;
  case A_FORCE: if (cal_can_force()) { cw.stage = CS_MEASURE; cw.pending = 1; cw.force = 1; } break;
  case A_REDO: if (cw.i > 0 && cw.stage != CS_MEASURE) { cw.i--; cw.stage = CS_ATTACH; } break;
  case A_CANCEL: back(); break;
  case A_NEXT: sp = 0; stack[sp++] = SV_SCR_HOME; if (cw.range == 6) { na_lo = cu_lo; na_hi = cu_hi; na_mk[0] = na_mk[1] = na_mk[2] = 0; }   /* straight onto what was calibrated */
    go(cw.range >= 5 ? SV_SCR_NA : SV_SCR_ANT, 0); break;
  case A_ANOTHER: cw.stage = CS_RANGE; break;
  case A_DEFAULTS: set.mode = 0; set.light = 0; set.units = 0; set.pts201 = 0; set.beep = 1; set.enc_rev = 0; set.cable = 0; set.limit = 2; sv_theme_set(0, 0); sv_port_save_settings(&set); toast("DEFAULTS RESTORED"); break;
  }
  dirty_all = 1;
}
static void main_act(int i) {
  switch (scr) {
  case SV_SCR_HOME: { static const int S[6] = {SV_SCR_ANT, SV_SCR_CABLE, SV_SCR_SCAN, SV_SCR_NA, SV_SCR_CAL, SV_SCR_FILT}; go(S[i], 1); break; }
  case SV_SCR_SCAN: { int idx[NB]; scan_rows(idx); set.band = (uint8_t)idx[i]; hold = 0; go(SV_SCR_ANT, 1); break; }
  case SV_SCR_CAL: if (i < 4 && !calr_ok(i)) toast("ABOVE THIS UNIT'S RANGE"); 
    else if (i == 6) { keypad("START FREQUENCY", "MHz", &cu_lo, sv_port_fmin_mhz(), sv_port_fmax_mhz() - .1f, .1f, 1, 10, 3, KP_FREQ); ed.chain = 1; }
    else cal_start(i);
    break;
  case SV_SCR_SET:
    switch (i) {
    case 0: {                            /* next language; skip any the file does not hold */
      int l = sv_lang_current(), r = -2;
      for (int k = 0; k < SV_LANG_COUNT && r != 0; k++) {
        l = (l + 1) % SV_LANG_COUNT;
        r = sv_lang_select(l);
        if (r == -1) { toast("COPY STATIO.LNG TO THE UNIT'S DISK"); l = SV_LANG_EN; sv_lang_select(l); break; }
      }
      set.lang = (uint8_t)sv_lang_current(); dirty_all = 1; break; }
    case 1: set.mode = (uint8_t)((set.mode + 1) % SV_PAL_COUNT); set.light = SV_LIGHT_NORMAL; sv_theme_set(set.mode, set.light); break;
    case 2: set.light = (uint8_t)((set.light + 1) % SV_LIGHT_COUNT); sv_theme_set(set.mode, set.light); break;
    case 3: next_units(); break;
    case 4: set.cable = (uint8_t)((set.cable + 1) % NCAB); break;
    case 5: set.enc_rev = !set.enc_rev; break;
    case 6: set.beep = !set.beep; break;
    case 7: set.pts201 = !set.pts201; break;
    default: keypad("SWR LIMIT", ": 1", &set.limit, 1.1f, 5, .1f, .5f, 0, 1, KP_PLAIN); break;
    }
    sv_port_save_settings(&set); break;
  default: break;
  }
  dirty_all = 1;
}
/* Keypad entry. Unit keys scale the typed number into the field's unit. */
static void keypad(const char *title, const char *unit, float *v, float lo, float hi, float s0, float s1, float s2, int dec, int kind) {
  edit(title, unit, v, lo, hi, s0, s1, s2, dec);      /* the dial settings stay ready for a double press */
  ed.eb[0] = 0; ed.kf = 10; ed.chain = 0;              /* focus on the 1 key */
  for (int i = 0; i < 3; i++) { ed.un[i] = 0; ed.um[i] = 1; }
  if (kind == KP_FREQ) { ed.un[0] = "kHz"; ed.um[0] = .001f; ed.un[1] = "MHz"; ed.um[1] = 1; }
  if (kind == KP_LEN) { ed.un[0] = "cm"; ed.um[0] = .01f; ed.un[1] = "m"; ed.um[1] = 1; ed.un[2] = "ft"; ed.um[2] = .3048f;
    if (set.units == SV_U_MM) { ed.un[2] = "mm"; ed.um[2] = .001f; } }
  ov = OV_KEYPAD; dirty_all = 1;
}
/* A start frequency goes straight on to its stop. */
static float *stop_of(const float *lo) { return lo == &na_lo ? &na_hi : lo == &fl_lo ? &fl_hi : lo == &cu_lo ? &cu_hi : 0; }
static void on_to_stop(float was) {
  float *lo = ed.v, *hi = stop_of(lo), span = was < *hi ? *hi - was : 10, fmax = sv_port_fmax_mhz();
  if (*hi <= *lo + .05f) *hi = *lo + span > fmax ? fmax : *lo + span;
  keypad("STOP FREQUENCY", "MHz", hi, *lo + .1f, fmax, .1f, 1, 10, 3, KP_FREQ);
  ed.chain = 2;                                        /* a cancel here still applies the new start */
}
static float kp_parse(const char *t) {
  float v = 0, d = 0;
  for (; *t; t++) { if (*t == '.') d = 1; else { v = v * 10 + (*t - '0'); if (d) d *= 10; } }
  return d > 1 ? v / d : v;
}
static void edit_done(void);
static void kp_press(int k) {
  char c = KP[k].c; int n = (int)strlen(ed.eb);
  sv_rect_t D = KP_D;
  if ((c >= '0' && c <= '9') || c == '.') {
    if (n < 9 && !(c == '.' && strchr(ed.eb, '.'))) { ed.eb[n] = c; ed.eb[n + 1] = 0; }
    dirty_add(D); return;
  }
  if (c == '<') { if (n) ed.eb[n - 1] = 0; dirty_add(D); return; }
  if (c == 'C') { ed.eb[0] = 0; dirty_add(D); return; }
  if (c == 'X') { ov = OV_NONE; dirty_all = 1; if (ed.chain == 2) { have_sw = 0; request(); } return; }
  float mul = c == 'E' ? 1 : ed.um[c - 'a'];
  if (!ed.eb[0] && (ed.v == &cu_lo || ed.v == &cu_hi)) { edit_done(); return; }           /* custom range: keep this one, go on */
  if (!ed.eb[0] || (n == 1 && ed.eb[0] == '.')) { ov = OV_NONE; dirty_all = 1; return; }   /* nothing typed: leave it as it was */
  float v = kp_parse(ed.eb) * mul;
  float eps = (ed.hi - ed.lo) * 1e-6f;
  if (v < ed.lo - eps || v > ed.hi + eps) {
    char m[64], t[16], t2[40]; fmtf(t, ed.lo, ed.dec); strcpy(t2, t); cat(t2, " - "); fmtf(t, ed.hi, ed.dec); cat(t2, t); cat(t2, " "); cat(t2, ed.unit); TF(m, "RANGE %1", t2, 0);
    toast(m); beep(400, 120); dirty_add(D); return;
  }
  float q = 1; for (int i = 0; i < ed.dec; i++) q *= 10;
  *ed.v = roundf(v * q) / q;
  if (ed.chain == 1) { on_to_stop(ed.orig); return; }
  edit_done();
}
static void kp_move(int a) {
  int was = ed.kf;
  do { ed.kf = (ed.kf + (a > 0 ? 1 : -1) + NKP) % NKP; } while (!kp_vis(ed.kf));
  dirty_add(kp_rect(was)); dirty_add(kp_rect(ed.kf));
}
static void edit_done(void) {
  if (ed.v == &cu_lo) { on_to_stop(ed.orig); return; }
  ov = OV_NONE;
  if (ed.v == &cu_hi) cal_start(6);
  if (ed.v == &fl_lo || ed.v == &fl_hi) { fl_back = 0; fl_mk = 0; have_sw = 0; request(); }
  if (ed.v == &span_f) cab_span = (int)span_f;
  if (ed.v == &na_lo || ed.v == &na_hi || ed.v == &span_f) { have_sw = 0; request(); }
  if (ed.v == &set.limit) sv_port_save_settings(&set);
  if (ed.v == &elem[set.band] || ed.v == &target[set.band]) save_set();
  if (have_sw && scr == SV_SCR_ANT) ant_update();
  dirty_all = 1;
}

/* Screen area of a focusable item, glow included. */
static void dirty_focus(int f) {
  int m = main_count();
  sv_rect_t r = f < m ? main_rect(f) : sk_rect(f - m);
  r.x -= 8; r.y -= 8; r.w += 16; r.h += 16;
  dirty_add(r);
}

/* ---------------------------------------------------------------- input */
void sv_ui_input(int ev, int a, int b) {
  if (scr == SV_SCR_BOOT) { go(SV_SCR_HOME, 0); return; }
  if (ev == SV_IN_TURN && set.enc_rev) a = -a;
  if (ev == SV_IN_TURN || ev == SV_IN_PRESS) beep(3200, 4);
  static int touch_used;                  /* the landing already pressed a key: drop its lift */
  if (ev == SV_IN_TOUCH_DOWN) {
    touch_used = 0;
    if (ov == OV_KEYPAD)
    { int d = NEAR, k = hit(kp_hit, NKP, a, b, &d);
      if (k >= 0) { int was = ed.kf; ed.kf = k; dirty_add(kp_rect(was)); dirty_add(kp_rect(k)); beep(3200, 4); touch_used = 1; kp_press(k); return; } }
    return;
  }
  if (ev == SV_IN_TOUCH && touch_used) { touch_used = 0; return; }
  if (scr == SV_SCR_TCAL) {
    if (ev == SV_IN_TOUCH) tcal_tap(); else if (ev == SV_IN_PRESS || ev == SV_IN_BACK) back(); else if (ev == SV_IN_HOME) home();
    return;
  }
  if (ov == OV_EDIT) {
    if (ev == SV_IN_TURN) { float v = *ed.v + a * ed.steps[ed.si]; v = v < ed.lo ? ed.lo : v > ed.hi ? ed.hi : v; *ed.v = roundf(v / ed.steps[ed.si]) * ed.steps[ed.si]; dirty_all = 1; return; }
    if (ev == SV_IN_RUN) { ed.si = (ed.si + 1) % ed.nsteps; dirty_all = 1; return; }
    if (ev == SV_IN_PRESS || ev == SV_IN_TOUCH) { edit_done(); return; }
  }
  if (ov == OV_KEYPAD) {
    if (ev == SV_IN_TURN) { kp_move(a); return; }
    if (ev == SV_IN_PRESS) { kp_press(ed.kf); return; }
    if (ev == SV_IN_RUN) { ov = OV_EDIT; dirty_all = 1; return; }          /* double press: the dial */
    if (ev == SV_IN_TOUCH) {
      int d = NEAR, k = hit(kp_hit, NKP, a, b, &d);
      if (k >= 0) { int was = ed.kf; ed.kf = k; dirty_add(kp_rect(was)); dirty_add(kp_rect(k)); kp_press(k); return; }
      k = bar_hit(a, b); if (k == 0) back(); else if (k == 1) home(); else if (k == 2) { ov = OV_EDIT; dirty_all = 1; }
      return;
    }
  }
  if (ov == OV_LIST) {
    if (ev == SV_IN_TURN) { list_sel += a > 0 ? 1 : -1; if (list_sel < 0) list_sel = 0; if (list_sel >= NB) list_sel = NB - 1; dirty_all = 1; return; }
    if (ev == SV_IN_TOUCH) { int s = list_sel - 4; if (s > NB - 9) s = NB - 9; if (s < 0) s = 0;
      int d = NEAR, k = hit(list_row, 9, a, b, &d); if (k >= 0) { list_sel = s + k; ev = SV_IN_PRESS; } }
    if (ev == SV_IN_PRESS && !band_ok(list_sel)) { toast("ABOVE THIS UNIT'S RANGE"); return; }
    if (ev == SV_IN_PRESS) { set.band = (uint8_t)list_sel; ov = OV_NONE; hold = 0; have_sw = 0; request(); save_set(); dirty_all = 1;
      if (BANDS[set.band].hi > HARM5_MHZ) toast("ABOVE 810 MHZ: 5TH HARMONIC, LESS SIGNAL");
      return; }
  }
  switch (ev) {
  case SV_IN_TURN: if (scr == SV_SCR_CAL && cw.stage != CS_RANGE && cw.stage != CS_DONE) return;
    cal_armed = -1;
    a = a > 0 ? 1 : -1;
    { int was = focus;
      focus = (focus + a) % nfocus(); if (focus < 0) focus += nfocus();
      dirty_focus(was); dirty_focus(focus); }
    break;
  case SV_IN_PRESS: { int m = main_count(); if (focus < m) main_act(focus); else if (focus - m < nsk) action(SK[focus - m].act); break; }
  case SV_IN_BACK: back(); break;
  case SV_IN_HOME: home(); break;
  case SV_IN_RUN: if (is_meas()) { hold = !hold; sv_port_pause(hold); toast(hold ? "SWEEP HELD" : "SWEEP RUNNING"); } break;
  case SV_IN_TOUCH: {
    int bar = bar_hit(a, b), on = 1;           /* a tap right on a tile or a row is for that */
    if (bar >= 0 && (b >= HINT_Y - 4 || hit(main_rect, main_count(), a, b, &on) < 0)) { if (bar == 0) back(); else if (bar == 1) home(); else sv_ui_input(SV_IN_RUN, 0, 0); return; }
    if (b >= HINT_Y - 4) return;
    int m = main_count(), d = NEAR, i = hit(main_rect, m, a, b, &d), k = hit(sk_rect, nsk, a, b, &d);   /* k only when it is nearer */
    if (k >= 0) { focus = m + k; action(SK[k].act); return; }
    if (i < 0) return;
    if (scr == SV_SCR_CAL && cw.stage == CS_RANGE && cal_armed != i) {   /* first tap picks the row, the second starts it */
      int was = focus; focus = i; cal_armed = i; dirty_focus(was); dirty_focus(i);
      if (cal_row_misses(i)) toast("DOES NOT COVER YOUR LAST SWEEP");
      return; }
    focus = i; main_act(i);
    break; }
  }
}

/* ---------------------------------------------------------------- data */
void sv_ui_on_sweep(const sv_sweep_t *s) {
  if (hold && scr != SV_SCR_SCAN) return;
  sw = *s; have_sw = 1;
  switch (scr) {
  case SV_SCR_ANT: ant_update(); break;
  case SV_SCR_FILT: sv_filter_analyze(&sw, fl_want, &fl); break;
  case SV_SCR_CABLE:
    if (!cab_view) { float vf = CABLES[set.cable].vf; sv_dtf(&sw, vf, (float)cab_span, dtf_db);
      dtf_res = 299.792458f * vf / (2 * (sw.freq_hz[sw.n - 1] - sw.freq_hz[0]) / 1e6f);
      nfault = sv_dtf_faults(dtf_db, (float)cab_span, dtf_res, faults, 4); }
    break;
  case SV_SCR_SCAN:
    if (scan_i < NB) { sv_ant_t a; sv_ant_analyze(&sw, BANDS[scan_i].lo, BANDS[scan_i].hi, set.limit, &a);
      scan_r[scan_i].swr = a.dip_swr; scan_r[scan_i].f = a.dip_mhz; scan_r[scan_i].pct = a.pct; scan_r[scan_i].done = 1;
      scan_i++; request(); if (scan_i >= NB) beep(1500, 80); }
    break;
  default: break;
  }
  /* A new sweep changes the measurement area; the softkeys and bars stay. */
  static int8_t was_cal = -1; static int8_t was_scr = -1;
  int same = was_cal == s->calibrated && was_scr == scr;   /* the status bar shows the cal state */
  was_cal = (int8_t)s->calibrated; was_scr = (int8_t)scr;
  if ((is_meas()) && !ov && same) dirty_add(R(0, MAIN_Y, 646, MAIN_H));
  else dirty_all = 1;
}

/* ------------------------------------------------------------- service */
void sv_ui_service(void) {
  static uint32_t boot_t;
  static int ov_was;                        /* a pop-up opened or closed: hold or restart the sweep */
  if ((ov != OV_NONE) != ov_was) { ov_was = ov != OV_NONE; if (ov_was) sv_port_pause(1); else request(); }
  if (scr == SV_SCR_BOOT) {                 /* boot screen: two and a half seconds, or a press */
    uint32_t now = sv_port_ms();
    if (!boot_t) boot_t = now ? now : 1;
    else if (now - boot_t > 2500) go(SV_SCR_HOME, 0);
  }
  if (scr == SV_SCR_CAL && cw.pending) {
    cw.pending = 0;
    soft_fill(); sv_paint_region(R(0, 0, SV_LCD_W, SV_LCD_H), paint_all);   /* show MEASURING first */
    int seen = sv_port_cal_measure(cw.steps[cw.i], cw.force);
    if (seen != cw.steps[cw.i]) { cw.stage = CS_ERROR; cw.seen = seen; beep(400, 220); }
    else { beep(1800, 40); cw.i++;
      if (cw.i >= cw.nsteps) { sv_port_cal_finish(cal_slot(cw.range)); cw.stage = CS_DONE; beep(2200, 120); }
      else cw.stage = CS_ATTACH; }
    dirty_all = 1;
  }
  {                                         /* battery gauge: look every 2 s, repaint it when the percent moves */
    static uint32_t bat_t; static int bat_shown = -2;
    uint32_t now = sv_port_ms();
    if (now - bat_t > 2000 && scr != SV_SCR_BOOT) {
      bat_t = now;
      int p = batt_pct(sv_port_battery_mv());
      if (p != bat_shown) { bat_shown = p; dirty_add(BAT_R); }
    }
  }
  static uint32_t last_toast;
  if (toast_s[0] && sv_port_ms() > toast_until && last_toast != toast_until) { last_toast = toast_until; dirty_all = 1; }
  if (!dirty_all && !dirty_some) return;
  soft_fill();
  if (focus >= nfocus()) focus = 0;
  static int view_was; int view = scr | ov << 5 | cw.stage << 9, moved = view != view_was; view_was = view;
  if (dirty_all) sv_paint_region(R(0, 0, SV_LCD_W, SV_LCD_H), paint_all);
  else for (int i = 0; i < dirty_some; i++) sv_paint_region(dirty_r[i], paint_all);
  dirty_all = 0; dirty_some = 0;
  if (moved) sv_port_touch_drop();          /* a second tap meant for the screen before must not press a key on this one */
}
void sv_ui_redraw_all(void) { dirty_all = 1; }
void sv_ui_diag_changed(void) { if (scr == SV_SCR_SET) dirty_add(DIAG_R); }
int sv_ui_needs_idle(void) { return (scr == SV_SCR_CAL && cw.pending) || ov != OV_NONE; }

void sv_ui_init(void) {
  sv_port_load_settings(&set);
  if (set.limit < 1.1f || set.limit > 5) set.limit = 2;
  if (set.band >= NB || !band_ok(set.band)) set.band = 5;
  if (set.mode >= SV_PAL_COUNT) set.mode = 0;
  if (set.light >= SV_LIGHT_COUNT) set.light = 0;
  if (set.lang >= SV_LANG_COUNT) set.lang = 0;
  sv_lang_boot(set.lang);
  sv_theme_set(set.mode, set.light);
  for (int i = 0; i < NB; i++) { float c = (BANDS[i].lo + BANDS[i].hi) / 2; target[i] = c; elem[i] = 71.3f / c; }
  target[5] = 14.25f; elem[5] = 5.0f;
  if (set.ant > 2) set.ant = 0;
  if (set.elem_mm >= 1 && set.elem_mm <= 200000) elem[set.band] = set.elem_mm / 1000.f;
  if (set.units >= SV_UNITS) set.units = 0;
  if (set.pts201 > 1) set.pts201 = 0;
  { float t = set.target_khz / 1000.f; if (t >= BANDS[set.band].lo && t <= BANDS[set.band].hi) target[set.band] = t; }
  scr = SV_SCR_BOOT; dirty_all = 1;
}
int sv_ui_screen(void) { return scr; }
void sv_ui_goto(int s) { if (s == SV_SCR_HOME) home(); else go(s, 1); }
void sv_ui_set_view(int av, int cv, int nf, int n21) { ant_view = av; cab_view = cv; na_fmt = nf; if (n21 != na_s21) action(A_MEAS); dirty_all = 1; (void)request; }
