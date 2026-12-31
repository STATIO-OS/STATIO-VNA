/* STATIO VNA firmware: desktop simulator.
 *
 * Runs the real interface code (src/) against a framebuffer and a simulated
 * analyzer, steps through every screen with the same inputs the encoder and
 * toggle would send, and writes each frame as a PPM image to out/.
 *
 *   make -C sim && ./sim/statio-vna-sim
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "../src/sv_ui.h"
#include "../src/sv_port.h"
#include "../src/sv_gfx.h"
#include "../src/sv_theme.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* ---- framebuffer HAL ---- */
static uint16_t fb[SV_LCD_W * SV_LCD_H];
static long blits, blit_px;
void sv_hal_blit(int x, int y, int w, int h, const sv_color_t *px) {
  blits++; blit_px += (long)w * h;
  for (int j = 0; j < h; j++) memcpy(&fb[(y + j) * SV_LCD_W + x], &px[j * w], (size_t)w * 2);
}
static void save(const char *name) {
  const char *od = getenv("SV_OUT"); char p[256]; snprintf(p, sizeof p, "%s/%s.ppm", od ? od : "out", name);
  FILE *f = fopen(p, "wb"); if (!f) return;
  fprintf(f, "P6\n%d %d\n255\n", SV_LCD_W, SV_LCD_H);
  for (int i = 0; i < SV_LCD_W * SV_LCD_H; i++) {
    uint16_t c = fb[i]; unsigned char rgb[3] = {(unsigned char)(((c >> 11) & 31) * 255 / 31), (unsigned char)(((c >> 5) & 63) * 255 / 63), (unsigned char)((c & 31) * 255 / 31)};
    fwrite(rgb, 1, 3, f);
  }
  fclose(f);
  printf("  %-16s %4ld tiles, %7ld px sent\n", name, blits, blit_px);
  blits = blit_px = 0;
}

/* ---- simulated analyzer ---- */
static uint32_t ms;
static unsigned rng = 12345;
static float randn(void) { float s = 0; for (int i = 0; i < 6; i++) { rng = rng * 1103515245u + 12345u; s += (rng >> 8 & 0xFFFF) / 65536.f; } return (s - 3) * .7f; }
uint32_t sv_port_ms(void) { return ms; }
void sv_port_beep(int hz, int d) { (void)hz; (void)d; }
float sv_port_fmin_mhz(void) { return .05f; }
float sv_port_fmax_mhz(void) { return 1350; }
int sv_port_battery_mv(void) { return 3920; }
const char *sv_port_unit_id(void) { return "0D4F0B36A2E71C5904C83E17"; }
const char *sv_port_diag(void) { return "CODEC 1500/S  REF 18342  SIG 9120  SI5351 OK  AIC OK  ADC 1489/1902  LCD RM68120"; }
void sv_port_cal_raw(char *o, int n) { strncpy(o, "RAW 0.93 AT 178 DEG  MATCH +0.98", (size_t)n - 1); o[n - 1] = 0; }

static struct { float lo, hi; int n, s21, pending, paused; } req;
static uint32_t F[SV_MAX_POINTS]; static float S11[SV_MAX_POINTS][2], S21[SV_MAX_POINTS][2];
void sv_port_sweep(float lo, float hi, int n, int s21) { req.lo = lo; req.hi = hi; req.n = n > SV_MAX_POINTS ? SV_MAX_POINTS : n; req.s21 = s21; req.pending = 1; }
void sv_port_pause(int p) { req.paused = p; }

typedef struct { float f0, R, Q; } model_t;
static const model_t ANT[] = {   /* a multiband vertical: f0 MHz, R, Q */
  {1.69f, 9, 30}, {3.79f, 24, 22}, {5.53f, 15, 20}, {7.12f, 38, 16}, {10.33f, 30, 16}, {14.212f, 47, 24}, {18.08f, 52, 13}, {21.46f, 58, 12},
  {25.09f, 62, 12}, {28.5f, 55, 10}, {53.6f, 70, 8}, {146.6f, 48, 9}, {218.9f, 60, 9}, {438.6f, 44, 8}, {942.5f, 80, 7}, {1219, 110, 6},
  {27.24f, 46, 11}, {127.5f, 35, 4}, {151.7f, 52, 9}, {161, 49, 8}, {467, 47, 8}, {434.4f, 51, 10}, {861.4f, 46, 9}, {917.8f, 50, 9}};
static float ant_k = 1;          /* moves every resonance, to show the trim advice */
static void ant_gamma(float f, float *g) {
  f /= ant_k;
  float best = 9, br = 0, bi = 0;
  for (unsigned k = 0; k < sizeof ANT / sizeof ANT[0]; k++) {
    float R = ANT[k].R * (1 + .35f * (f / ANT[k].f0 - 1)), X = ANT[k].R * ANT[k].Q * (f / ANT[k].f0 - ANT[k].f0 / f);
    float a = R - 50, b = X, c = R + 50, d = X, den = c * c + d * d, gr = (a * c + b * d) / den, gi = (b * c - a * d) / den;
    float m = sqrtf(gr * gr + gi * gi); if (m < best) { best = m; br = gr; bi = gi; }
  }
  g[0] = br + randn() * .002f; g[1] = bi + randn() * .002f;
}
static void cable_gamma(float f, float *g) {    /* RG-58, VF .66: connector, barrel, antenna at 18.3 m */
  static const float D[3][2] = {{.11f, 31}, {4.2f, 24}, {18.3f, 5.2f}};
  float re = 0, im = 0;
  for (int k = 0; k < 3; k++) {
    float loss = 16.f / 100 * D[k][0] * sqrtf(f / 100) * 2, a = powf(10, (-D[k][1] - loss) / 20), ph = -4 * (float)M_PI * f * 1e6f * D[k][0] / (299792458.f * .66f);
    re += a * cosf(ph); im += a * sinf(ph);
  }
  g[0] = re + randn() * .0015f; g[1] = im + randn() * .0015f;
}
static int filt_kind = 0;          /* 0 the 2 m band pass, 1 low pass, 2 high pass, 3 notch, 4 a straight cable, 5 nothing */
static void filt(float f, float *t) {
  float c = 146, bw = 8, q = (f / c - c / f) / (bw / c), db = -1.2f - 10 * log10f(1 + powf(q * q, 5));
  if (filt_kind == 1) db = -.35f - 10 * log10f(1 + powf(f / 34.f, 14));
  if (filt_kind == 2) db = -.5f - 10 * log10f(1 + powf(3.f / f, 10));
  if (filt_kind == 3) { float z = (f / 98.f - 98.f / f) * 9; db = -.4f + 10 * log10f((z * z + 1e-5f) / (1 + z * z)); }
  if (filt_kind == 4) db = -.2f;
  if (filt_kind == 5) db = -90;
  if (db < -72) db = -72 + randn();
  float m = powf(10, db / 20), ph = -f / 20; t[0] = m * cosf(ph); t[1] = m * sinf(ph);
}
static void pump(void) {
  for (int guard = 0; guard < 40 && req.pending; guard++) {
    req.pending = 0;
    if (req.paused && sv_ui_screen() != SV_SCR_SCAN) return;
    int cable = sv_ui_screen() == SV_SCR_CABLE;
    for (int i = 0; i < req.n; i++) {
      float f = req.lo + (req.hi - req.lo) * i / (req.n - 1);
      F[i] = (uint32_t)(f * 1e6f);
      if (cable) cable_gamma(f, S11[i]); else ant_gamma(f, S11[i]);
      if (req.s21) filt(f, S21[i]);
      if (sv_ui_screen() == SV_SCR_FILT) {      /* what does not get through comes back, less a little */
        float t2 = S21[i][0] * S21[i][0] + S21[i][1] * S21[i][1], pk = powf(10, -(filt_kind == 0 ? .12f : filt_kind == 1 ? .035f : filt_kind == 2 ? .05f : filt_kind == 3 ? .04f : .02f)), rf = 1 - t2 / pk, g = sqrtf(.004f + .97f * (rf > 0 ? rf : 0)), a = -f / 9; S11[i][0] = g * cosf(a); S11[i][1] = g * sinf(a); }
    }
    sv_sweep_t s = {req.n, F, (const float (*)[2])S11, req.s21 ? (const float (*)[2])S21 : 0, sv_port_cal_slot_for(req.lo, req.hi) >= 0};
    sv_ui_on_sweep(&s);
  }
}

/* calibration slots */
static struct { int saved; float lo, hi; char when[24]; } slot[6] = {{1, 1, 60, ""}, {1, 100, 500, ""}};
static int attached = SV_STD_OPEN, cal_slot; static float cal_lo, cal_hi;
void sv_port_cal_begin(int s, float lo, float hi) { cal_slot = s; cal_lo = lo; cal_hi = hi; }
int sv_port_cal_measure(int std, int force) { (void)force; ms += 1300; return attached == std || (force && (std != SV_STD_LOAD || attached == SV_STD_LOADPART)) ? std : attached; }
static int thru_cal = 1;
int sv_port_cal_has_thru(void) { return thru_cal && sv_port_cal_slot_for(req.lo, req.hi) >= 0; }
void sv_port_cal_part(float *lo, float *hi) { *lo = 840; *hi = 950; }
int sv_port_cal_finish(int s) { slot[s].saved = 1; slot[s].lo = cal_lo; slot[s].hi = cal_hi; slot[s].when[0] = 0; return 0; }
int sv_port_cal_slot_for(float lo, float hi) {
  int best = -1;
  for (int i = 0; i < 6; i++) if (slot[i].saved && slot[i].lo <= lo + 1e-3f && slot[i].hi >= hi - 1e-3f && (best < 0 || slot[i].hi - slot[i].lo <= slot[best].hi - slot[best].lo + 1e-3f)) best = i;
  return best;
}
int sv_port_cal_slot_range(int s, float *lo, float *hi) { if (s < 0 || s > 5 || !slot[s].saved) return 0; *lo = slot[s].lo; *hi = slot[s].hi; return 1; }
int sv_port_cal_saved(int s, char *w, int len) { if (s < 0 || s > 5 || !slot[s].saved) return 0; if (w && len) { strncpy(w, slot[s].when, (size_t)len - 1); w[len - 1] = 0; } return 1; }

/* saved results */
static const char *LOGN[] = {"ANT-20M-001", "ANT-2M-002", "CBL-003"};
static const char *LOGS[] = {"SWR 1.06 AT 14.210", "SWR 1.12 AT 146.580", "RG-58 END 18.34 m"};
static int nlog = 3;
int sv_port_save(const char *tag, int ports, char *out, int len) { (void)ports; if (tag[0] == 'F') { snprintf(out, (size_t)len, "ANT-FILTER-%03d", ++nlog); return 0; } snprintf(out, (size_t)len, "ANT-20M-%03d", ++nlog); return 0; }
int sv_port_log_count(void) { return 3; }
int sv_port_log_name(int i, char *n, int nl, char *s, int sl) { snprintf(n, (size_t)nl, "%s", LOGN[i]); snprintf(s, (size_t)sl, "%s", LOGS[i]); return 0; }

static sv_settings_t stored = {0, 0, 1, 0, 0, 5, 2.0f, 0, 0, 0, 0, 0, 0};
void sv_port_load_settings(sv_settings_t *s) { *s = stored; }
void sv_port_save_settings(const sv_settings_t *s) { stored = *s; }

static int tr_x, tr_y; static int16_t tcal[4];
void sv_port_touch_raw(int *x, int *y) { *x = tr_x; *y = tr_y; }
void sv_port_touch_cal_save(const int16_t c[4]) { memcpy(tcal, c, sizeof tcal); }
void sv_port_touch_drop(void) {}

/* ---- scripted run ---- */
static void in(int ev, int a) { sv_ui_input(ev, a, 0); pump(); sv_ui_service(); ms += 50; }
static void turn(int n) { for (int i = 0; i < (n < 0 ? -n : n); i++) in(SV_IN_TURN, n < 0 ? -1 : 1); }
static void shot(const char *n) { ms += 2000; sv_ui_redraw_all(); pump(); sv_ui_service(); save(n); }

#define CALROW_Y(i) (34 + 10 + (i) * 47 + 20)
static void in2(int ev, int a, int b) { sv_ui_input(ev, a, b); ms += 50; sv_ui_service(); }

/* language file: STATIO.LNG in the working folder (or $SV_LNG), area in RAM */
static uint8_t lang_area[12288] __attribute__((aligned(4)));
static const char *pack_path(void) { const char *p = getenv("SV_LNG"); return p ? p : "STATIO.LNG"; }
uint32_t sv_port_pack_size(void) { FILE *f = fopen(pack_path(), "rb"); if (!f) return 0; fseek(f, 0, SEEK_END); long n = ftell(f); fclose(f); return (uint32_t)n; }
static int pack_reads;
int sv_port_pack_read(uint32_t off, void *buf, uint32_t len) {
  FILE *f = fopen(pack_path(), "rb"); if (!f) return -1;
  fseek(f, (long)off, SEEK_SET); size_t n = fread(buf, 1, len, f); fclose(f); pack_reads++;
  return n == len ? 0 : -1;
}
const uint8_t *sv_port_lang_area(void) { return lang_area; }
uint32_t sv_port_lang_area_size(void) { return sizeof lang_area; }
int sv_port_lang_area_erase(void) { memset(lang_area, 0xFF, sizeof lang_area); return 0; }
int sv_port_lang_area_write(uint32_t off, const void *buf, uint32_t len) { if (off + len > sizeof lang_area) return -1; memcpy(lang_area + off, buf, len); return 0; }

int main(void) {
  clock_t t0 = clock();
  { const char *l = getenv("SV_LANG_IDX"); if (l) stored.lang = (uint8_t)atoi(l); }
  sv_ui_init();
  sv_ui_service(); save("00_boot");
  in(SV_IN_PRESS, 0); shot("01_home");
  in(SV_IN_PRESS, 0); shot("02_antenna_swr");
  in(SV_IN_PRESS, 0); /* focus is BAND: opens list */ in(SV_IN_TURN, 1); ms -= 2000; sv_ui_redraw_all(); sv_ui_service(); save("03_band_list");
  in(SV_IN_BACK, 0);
  turn(1); in(SV_IN_PRESS, 0); in(SV_IN_TURN, 1); ms -= 2000; sv_ui_redraw_all(); sv_ui_service(); save("04_edit_target");
  in(SV_IN_BACK, 0);
  turn(2); in(SV_IN_PRESS, 0); shot("05_antenna_rl");
  in(SV_IN_PRESS, 0); shot("06_antenna_rjx");
  in(SV_IN_PRESS, 0); shot("07_antenna_smith");
  in(SV_IN_PRESS, 0); shot("07b_trim_good");
#define TAP(x, y) in2(SV_IN_TOUCH, x, y)
#define K1 TAP(299, 284)
#define K3 TAP(443, 284)
#define K4 TAP(299, 192)
#define K5 TAP(371, 192)
#define K0 TAP(371, 376)
#define KDOT TAP(443, 376)
#define KMHZ TAP(587, 192)
  ant_k = .985f; req.pending = 1; TAP(723, 139); K1; K4; KDOT; K3; K5; KMHZ; shot("07c_trim_long_dipole");
  TAP(723, 343); shot("07d_trim_long_vertical");
  TAP(723, 343); shot("07e_trim_long_telescopic");
  ant_k = 1.015f; req.pending = 1; TAP(723, 139); K1; K4; KDOT; K0; K5; KMHZ; shot("07f_trim_short_telescopic");
  TAP(723, 343); shot("07g_trim_short_dipole");
  ant_k = 1; req.pending = 1; TAP(723, 139); K1; K4; KDOT; TAP(371, 284); K5; KMHZ;
  TAP(723, 275);
  in(SV_IN_HOME, 0); turn(1); in(SV_IN_PRESS, 0); shot("08_cable_dtf");
  turn(2); in(SV_IN_PRESS, 0); shot("09_cable_loss");
  in(SV_IN_HOME, 0); turn(2); in(SV_IN_PRESS, 0); shot("10_band_scan");
  in(SV_IN_HOME, 0); turn(3); in(SV_IN_PRESS, 0); shot("11_analyzer_s11");
  sv_ui_set_view(0, 0, 2, 0); shot("11b_analyzer_smith"); sv_ui_set_view(0, 0, 0, 0);
  in2(SV_IN_TOUCH, 720, 210); shot("11c_keypad_open");
  in2(SV_IN_TOUCH, 299, 284); in2(SV_IN_TOUCH, 299, 192); in2(SV_IN_TOUCH, 443, 376); in2(SV_IN_TOUCH, 371, 284); shot("11d_keypad_typed");
  in2(SV_IN_TOUCH, 587, 192); shot("11e_keypad_stop_next");
  in2(SV_IN_TOUCH, 299, 284); in2(SV_IN_TOUCH, 371, 284); in2(SV_IN_TOUCH, 299, 376); in2(SV_IN_TOUCH, 587, 192); shot("11f_keypad_range_set");
  in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); shot("13b_cal_this_sweep");
  turn(5); in(SV_IN_PRESS, 0); attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); attached = SV_STD_SHORT; in(SV_IN_PRESS, 0); attached = SV_STD_LOAD; in(SV_IN_PRESS, 0); shot("13c_cal_this_sweep_done");
  in(SV_IN_PRESS, 0); shot("13d_analyzer_after_sweep_cal");
  /* the analyzer range is the same as another saved slot: THIS SWEEP must still read SAVED */
  slot[0].lo = slot[5].lo; slot[0].hi = slot[5].hi;
  in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); shot("13e_cal_list_after_sweep_cal");
  slot[0].lo = 1; slot[0].hi = 60;
  in(SV_IN_HOME, 0);
  in(SV_IN_HOME, 0); turn(3); in(SV_IN_PRESS, 0);
  /* above 810 MHz: the harmonic tag on the Analyzer */
  TAP(723, 207); TAP(299, 284); TAP(371, 284); TAP(371, 376); TAP(371, 376); TAP(587, 192); TAP(299, 284); TAP(443, 284); TAP(371, 376); TAP(371, 376); TAP(587, 192);
  req.pending = 1; shot("13f_analyzer_1300");
  in(SV_IN_PRESS, 0); shot("12_analyzer_s21");
  in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); shot("13_cal_ranges");
  turn(3); in(SV_IN_PRESS, 0); shot("14_cal_attach");      /* 23CM range */
  attached = SV_STD_SHORT; in(SV_IN_PRESS, 0); shot("15_cal_wrong_part");
  attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); attached = SV_STD_SHORT; in(SV_IN_PRESS, 0); attached = SV_STD_LOAD; in(SV_IN_PRESS, 0); shot("16_cal_done");
  in(SV_IN_HOME, 0); TAP(723, 207); shot("17_log");
  in(SV_IN_HOME, 0); turn(-1); in(SV_IN_PRESS, 0); shot("18_settings");
  turn(1); in(SV_IN_PRESS, 0); turn(-1); shot("19_settings_colors");      /* LIGHT row: NIGHT */
  in(SV_IN_PRESS, 0); in(SV_IN_PRESS, 0); in(SV_IN_PRESS, 0); turn(-1); in(SV_IN_PRESS, 0); /* light back to NORMAL; COLORS back to FIELD needs the rest */
  for (int i = 0; i < SV_PAL_COUNT - 2; i++) in(SV_IN_PRESS, 0);
  in(SV_IN_HOME, 0); in(SV_IN_PRESS, 0);
  for (int pal = 0; pal < SV_PAL_COUNT; pal++) {
    char n[40]; snprintf(n, sizeof n, "p%d_%s", pal, sv_pal_names[pal]);
    sv_theme_set(pal, SV_LIGHT_NORMAL); shot(n);
  }
  sv_theme_set(0, SV_LIGHT_NIGHT); shot("p_NIGHT");
  sv_theme_set(0, SV_LIGHT_SUN); shot("p_SUN");
  in(SV_IN_HOME, 0);
  for (int pal = 0; pal < SV_PAL_COUNT; pal++) {
    char n[40]; snprintf(n, sizeof n, "h%d_%s", pal, sv_pal_names[pal]);
    sv_theme_set(pal, SV_LIGHT_NORMAL); shot(n);
  }
  sv_theme_set(0, SV_LIGHT_NIGHT); shot("h_NIGHT");
  sv_theme_set(0, SV_LIGHT_SUN); shot("h_SUN");
  /* last, so the moved marker does not change the shots above */
  sv_theme_set(0, SV_LIGHT_NORMAL); in(SV_IN_HOME, 0); turn(3); in(SV_IN_PRESS, 0); shot("20_analyzer");
  in2(SV_IN_TOUCH, 723, 410); turn(-8); shot("20b_marker_move");
  /* THIS BAND ONLY: calibrate it, then Antenna Check must use it (CAL 20M) */
  in(SV_IN_BACK, 0); in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); turn(4); in(SV_IN_PRESS, 0);
  attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); attached = SV_STD_SHORT; in(SV_IN_PRESS, 0); attached = SV_STD_LOAD; in(SV_IN_PRESS, 0);
  shot("21_cal_band_done"); in(SV_IN_PRESS, 0); shot("21b_cal_list_band");
  in(SV_IN_HOME, 0); in(SV_IN_PRESS, 0); shot("21c_antenna_band_cal");
  /* the tag on Cable Test and Band Scan names the range those screens sweep */
  in(SV_IN_HOME, 0); turn(1); in(SV_IN_PRESS, 0); shot("22_cable_dtf_tag");
  in(SV_IN_HOME, 0); turn(2); in(SV_IN_PRESS, 0); shot("22b_scan_tag");
  /* 1.4.5: the sweep stops while a pop-up is open; keypad keys act when the finger lands */
  in(SV_IN_HOME, 0); turn(3); in(SV_IN_PRESS, 0); printf("analyzer paused=%d\n", req.paused);
  in2(SV_IN_TOUCH, 720, 210); printf("keypad open paused=%d\n", req.paused);
  in2(SV_IN_TOUCH_DOWN, 299, 284); shot("23_keypad_down_1"); in2(SV_IN_TOUCH, 299, 284);
  in2(SV_IN_TOUCH_DOWN, 371, 284); in2(SV_IN_TOUCH, 371, 284); shot("23b_keypad_down_12");
  in(SV_IN_BACK, 0); printf("keypad closed paused=%d\n", req.paused);
  /* Calibrate: the first tap picks a row, the second starts it; a range that misses the last sweep says so */
  in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0);
  in2(SV_IN_TOUCH, 300, CALROW_Y(2)); shot("24_cal_first_tap");
  in2(SV_IN_TOUCH, 300, CALROW_Y(2)); shot("24b_cal_second_tap");
  /* Calibrate: a load at the short step, a load at the open step, and a load bad in part of the range */
  in(SV_IN_BACK, 0); in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); turn(2); in(SV_IN_PRESS, 0);
  attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); attached = SV_STD_LOAD; in(SV_IN_PRESS, 0); shot("25_cal_load_at_short");
  attached = SV_STD_LOADFIRST; in(SV_IN_PRESS, 0); shot("25b_cal_load_was_open");
  in(SV_IN_PRESS, 0); shot("25c_cal_back_to_open");
  attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); attached = SV_STD_SHORT; in(SV_IN_PRESS, 0);
  attached = SV_STD_LOADPART; in(SV_IN_PRESS, 0); shot("25d_cal_load_part");
  attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); shot("25e_cal_open_at_load");
  attached = SV_STD_LOADPART; in(SV_IN_PRESS, 0); in2(SV_IN_TOUCH, 720, 142); shot("25f_cal_part_kept");
  /* 1.5.0: Filter Check, the isolation step, the typed range, CM and MM, 201 points */
  in(SV_IN_BACK, 0); in(SV_IN_HOME, 0); shot("30_home_filter"); TAP(532, 344); TAP(723, 139); K1; K0; K0; KMHZ; TAP(371, 284); K0; K0; KMHZ; shot("31_filter_wide");
  TAP(723, 275); shot("31b_filter_fit"); TAP(723, 343); turn(-14); shot("31c_filter_marker"); in(SV_IN_PRESS, 0); TAP(723, 410); ms -= 2000; sv_ui_redraw_all(); sv_ui_service(); save("31d_filter_saved");
  TAP(723, 275);
  TAP(723, 139); K1; KMHZ; TAP(371, 284); K0; K0; KMHZ;
  for (filt_kind = 1; filt_kind < 6; filt_kind++) { char n[32]; snprintf(n, sizeof n, "32_filter_kind%d", filt_kind); req.pending = 1; shot(n); if (filt_kind < 4) { TAP(723, 275); snprintf(n, sizeof n, "32_filter_kind%d_fit", filt_kind); shot(n); TAP(723, 275); } }
  filt_kind = 0; req.pending = 1; thru_cal = 0; shot("33_filter_no_thru"); thru_cal = 1;
  in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); TAP(723, 139); shot("34_cal_list_iso");
  turn(1); in(SV_IN_PRESS, 0);
  attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); attached = SV_STD_SHORT; in(SV_IN_PRESS, 0); attached = SV_STD_LOAD; in(SV_IN_PRESS, 0); shot("34b_cal_iso");
  attached = SV_STD_THRU; in(SV_IN_PRESS, 0); shot("34c_cal_iso_wrong");
  attached = SV_STD_ISOLN; in(SV_IN_PRESS, 0); shot("34d_cal_thru"); attached = SV_STD_THRU; in(SV_IN_PRESS, 0); shot("34e_cal_iso_done");
  in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); TAP(723, 71); in2(SV_IN_TOUCH, 300, CALROW_Y(6)); in2(SV_IN_TOUCH, 300, CALROW_Y(6)); shot("35_custom_start");
  K1; K4; K0; KMHZ; shot("35b_custom_stop"); K1; K5; K0; KMHZ; shot("35c_custom_open");
  attached = SV_STD_OPEN; in(SV_IN_PRESS, 0); attached = SV_STD_SHORT; in(SV_IN_PRESS, 0); attached = SV_STD_LOAD; in(SV_IN_PRESS, 0); shot("35d_custom_done");
  in(SV_IN_PRESS, 0); shot("35e_custom_analyzer"); in(SV_IN_HOME, 0); turn(4); in(SV_IN_PRESS, 0); shot("35f_cal_list");
  in(SV_IN_HOME, 0); TAP(723, 275); for (int u = 0; u < 3; u++) { char n[32]; in2(SV_IN_TOUCH, 300, 34 + 8 + 3 * 40 + 18); snprintf(n, sizeof n, "36_units%d_set", u); shot(n);
    in(SV_IN_HOME, 0); ant_k = 1.015f; in(SV_IN_PRESS, 0); snprintf(n, sizeof n, "36_units%d_trim", u); shot(n); in(SV_IN_HOME, 0); turn(1); in(SV_IN_PRESS, 0); snprintf(n, sizeof n, "36_units%d_cable", u); shot(n); in(SV_IN_HOME, 0); TAP(723, 275); }
  in2(SV_IN_TOUCH, 300, 34 + 8 + 7 * 40 + 18); shot("37_settings_201"); in(SV_IN_HOME, 0); turn(3); in(SV_IN_PRESS, 0); shot("37b_analyzer_201");
  /* touch calibration on a panel that reads 60 and 90 counts off */
#define TT(x, y) (tr_x = 500 + ((x) - 62) * 150 / 32, tr_y = 746 + ((y) - 62) * 250 / 32, TAP(400, 240))
  in(SV_IN_HOME, 0); TAP(723, 275); TAP(723, 139); shot("38_touch_1"); TT(62, 62); TT(734, 62); TT(300, 414); shot("38a_touch_missed"); TT(300, 414); shot("38b_touch_again");
  TT(62, 62); TT(734, 62); TT(620, 414); TT(734, 414); TT(62, 414); shot("38c_touch_check"); TT(400, 236); ms -= 2000; sv_ui_redraw_all(); sv_ui_service(); save("38d_touch_saved");
  printf("touch cal %d %d %d %d, screen %d\n", tcal[0], tcal[1], tcal[2], tcal[3], sv_ui_screen());
  printf("host time for the whole run: %.2f s\n", (double)(clock() - t0) / CLOCKS_PER_SEC);
  return 0;
}
