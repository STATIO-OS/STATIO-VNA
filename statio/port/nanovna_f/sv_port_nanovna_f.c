/* STATIO VNA firmware: port to the NanoVNA-F code base (DeepVNA 101 HW3.2).
 *
 * Maps the interface's port calls onto the NanoVNA-F firmware: its sweep
 * arrays and frequency setter, its SOLT calibration (cal_collect / cal_done)
 * and save slots (caldata_save / caldata_recall), and the NT35510 panel's
 * block write. Written against the public NanoVNA-F tree (flyoob/NanoVNA-F);
 * names that changed in the 1.0.x tree the DeepVNA 101 ships with are marked
 * PORT: below. See docs/INTEGRATION.md for the three hook points.
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio. Links into NanoVNA-F, which is
 * GPL-3.0: a firmware image built with this file is covered by the GPL.
 */
#include <string.h>
#include <math.h>
#include "system.h"                /* NanoVNA-F: TRUE/FALSE, HAL, RTOS */
#include "nanovna.h"               /* NanoVNA-F: measured[], frequencies[], cal_*, caldata_* */
#include "sv_ui.h"
#include "sv_port.h"
#include "sv_gfx.h"
#include "sv_s1p.h"

/* ---------------------------------------------------------------- panel */
/* PORT: BANK1_LCD_D, set_block() and WriteComm() come from nt35510.c. */
extern void set_block(uint16_t xs, uint16_t xe, uint16_t ys, uint16_t ye);
extern void lcd_ramwr(void);
extern void WriteComm(uint16_t cmd);
extern void sweep(void);
#ifndef BANK1_LCD_D
#define BANK1_LCD_D ((uint32_t)0x60020000)   /* same as nt35510.c */
#endif
extern void sv_glue_touch_sample(void);
void sv_hal_blit(int x, int y, int w, int h, const sv_color_t *px) {
  sv_glue_touch_sample();                    /* a tap during a repaint is not lost */
  set_block((uint16_t)x, (uint16_t)(x + w - 1), (uint16_t)y, (uint16_t)(y + h - 1));
  lcd_ramwr();                               /* RAMWR, panel aware */
  for (int i = 0; i < w * h; i++) *(volatile uint16_t *)(BANK1_LCD_D) = px[i];
}

/* ---------------------------------------------------------------- time */
uint32_t sv_port_ms(void) { return (uint32_t)osKernelSysTick(); }
float sv_port_fmin_mhz(void) { return 0.05f; }      /* START_MIN, 50 kHz */
float sv_port_fmax_mhz(void) { return 1350.0f; }    /* STOP_MAX: 3rd harmonic above 270 MHz, 5th above 810 MHz */
extern int16_t vbat;                                /* appvna.c, read after each sweep */
int sv_port_battery_mv(void) { return vbat > 0 && vbat < 9000 ? vbat : 0; }   /* shown as read, so an odd divider is visible */

/* ---------------------------------------------------------------- sweep */
/* 201 points: sweep() runs twice, over the lower and the upper half, with the
   calibration interpolated for each half from its saved slot. The halves
   share the middle point, and every second point is the 101 point grid, which
   is what the USB data command gives. */
extern int8_t frequency_updated;
extern void cal_interpolate(int s);
static uint8_t want_parts;
static int meas_n = SWEEP_POINTS;            /* points in measured[] */
static uint32_t part_freq[MEAS_POINTS];
int sv_port_meas_step(void) { return meas_n > SWEEP_POINTS ? 2 : 1; }
void sv_port_meas_reset(void) { meas_n = SWEEP_POINTS; }
const uint32_t *sv_port_meas_freq(int *n) { *n = meas_n; return meas_n > SWEEP_POINTS ? part_freq : frequencies; }
static void whole_grid(int32_t lo, int32_t hi, int from, int step) {
  for (int i = 0; i < SWEEP_POINTS; i++)
    frequencies[i] = (uint32_t)(lo + (int64_t)(hi - lo) * (from + i * step) / (MEAS_POINTS - 1));
}
void sv_port_run_sweep(void) {
  int applied = (cal_status & CALSTAT_APPLY) != 0;
  /* a calibration done over USB and not saved has no slot to interpolate from */
  if (!want_parts || (applied && (!(cal_status & CALSTAT_INTERPOLATED) || lastsaveid < 0))) {
    meas_n = SWEEP_POINTS;
    sweep();
    return;
  }
  int32_t lo = (int32_t)get_sweep_frequency(ST_START), hi = (int32_t)get_sweep_frequency(ST_STOP);
  meas_n = MEAS_POINTS;
  sweep_in_parts = 1;
  for (int c = 0; c < MEAS_POINTS - 1 && !redraw_requested; c += SWEEP_POINTS - 1) {
    whole_grid(lo, hi, c, 1);
    for (int i = 0; i < SWEEP_POINTS; i++) part_freq[c + i] = frequencies[i];
    if (applied) cal_interpolate(lastsaveid);
    sweep_base = (int16_t)c;
    sweep();
  }
  sweep_base = 0;
  sweep_in_parts = 0;
  if (!frequency_updated) {                  /* back to the 101 grid, unless a new range was set meanwhile */
    whole_grid(lo, hi, 0, 2);
    if (applied) cal_interpolate(lastsaveid);
  }
}
int sv_port_cal_has_thru(void) { return (cal_status & CALSTAT_APPLY) && (cal_status & CALSTAT_ET); }

void sv_port_sweep(float start_mhz, float stop_mhz, int points, int want_s21) {
  (void)want_s21;                            /* this hardware measures S11 and S21 on every point */
  float lo = start_mhz, hi = stop_mhz;
  int slot = sv_port_cal_slot_for(lo, hi);
  if (slot >= 0) caldata_recall(slot);      /* the range change below interpolates from it */
  else lastsaveid = -1;
  /* The calibration tables are SWEEP_POINTS long, so one pass of sweep() is
     too; more points on screen are swept in two parts, see below. */
  want_parts = points > SWEEP_POINTS;
  sweep_points = SWEEP_POINTS;
  set_sweep_frequency(ST_START, (int)(lo * 1e6f));
  set_sweep_frequency(ST_STOP, (int)(hi * 1e6f));
  if (sweep_in_parts) frequency_updated = TRUE;  /* stop the parts under way: their grid was just replaced */
  if (slot < 0) cal_status &= ~CALSTAT_APPLY;   /* no saved calibration covers this: show it raw */
  sweep_enabled = TRUE;
}
void sv_port_pause(int paused) { sweep_enabled = paused ? FALSE : TRUE; }

/* Call at the end of every completed sweep (see INTEGRATION.md, hook 2). */
void sv_port_after_sweep(void) {
  sv_sweep_t s;
  s.freq_hz = sv_port_meas_freq(&s.n);
  s.s11 = (const float (*)[2])measured[0];
  s.s21 = (const float (*)[2])measured[1];
  s.calibrated = (cal_status & CALSTAT_APPLY) != 0;
  sv_ui_on_sweep(&s);
}

/* ---------------------------------------------------------- calibration */
static float cal_lo, cal_hi;
/* Which standard is on the port. The raw reflection carries the analyzer's
   own error terms: m = e00 + e01 G / (1 - e11 G). So a perfect load does not
   read near zero, it reads e00, and the open and short sit either side of it.
   Each standard is therefore judged against the ones already measured, point
   by point across the sweep (they all rotate together with frequency):
     short step: refused when it reads the same as the open. An open and a
                 short read about the same size and a load far smaller, so a
                 much smaller reading is a load, on now or in the open step
     load step:  must sit near the open/short midpoint, measured against
                 half their spread; otherwise it is whichever end it leans to.
                 Checked again in five parts of the range, so a load that is
                 only good over some of it is not hidden by the average
   The open and short steps are also checked on their own, see low_end(). */
#define LOAD_PARTS 5
static float part_lo, part_hi;             /* worst part of the range at the load step, MHz */
static float raw_mag, raw_ph, raw_val; static const char *raw_lbl = "";
static int classify(int std) {
  int n = sweep_points;
  float m = 0, t = 0;
  for (int i = 0; i < n; i++) {
    m += sqrtf(measured[0][i][0] * measured[0][i][0] + measured[0][i][1] * measured[0][i][1]);
    t += measured[1][i][0] * measured[1][i][0] + measured[1][i][1] * measured[1][i][1];
  }
  m /= n; t /= n;
  raw_mag = m; raw_ph = atan2f(measured[0][0][1], measured[0][0][0]) * 57.29578f; raw_val = 0; raw_lbl = "";
  if (std == SV_STD_THRU) return t > 0.06f ? SV_STD_THRU : SV_STD_NONE;
  int have_o = (cal_status & CALSTAT_OPEN) != 0, have_s = (cal_status & CALSTAT_SHORT) != 0;
  const float (*O)[2] = (const float (*)[2])cal_data[CAL_OPEN];
  const float (*S)[2] = (const float (*)[2])cal_data[CAL_SHORT];
  if (std == SV_STD_SHORT && have_o) {      /* same as the open? */
    float d = 0, r = 0, s = 0;
    for (int i = 0; i < n; i++) {
      float a = measured[0][i][0] - O[i][0], b = measured[0][i][1] - O[i][1];
      d += sqrtf(a * a + b * b); r += sqrtf(O[i][0] * O[i][0] + O[i][1] * O[i][1]);
      s += sqrtf(measured[0][i][0] * measured[0][i][0] + measured[0][i][1] * measured[0][i][1]);
    }
    raw_val = r > 0 ? d / r : 0; raw_lbl = "  APART FROM OPEN ";
    if (raw_val < 0.15f) return SV_STD_OPEN;
    if (s < 0.4f * r) { raw_val = s / r; raw_lbl = "  SIZE TO OPEN "; return SV_STD_LOAD; }
    if (r < 0.4f * s) { raw_val = r / s; raw_lbl = "  OPEN TO THIS "; return SV_STD_LOADFIRST; }
    return SV_STD_SHORT;
  }
  if (std == SV_STD_LOAD && have_o && have_s) {
    float off = 0, half = 0, lean = 0, po[LOAD_PARTS] = {0}, ph[LOAD_PARTS] = {0};
    for (int i = 0; i < n; i++) {
      float mr = (O[i][0] + S[i][0]) / 2, mi = (O[i][1] + S[i][1]) / 2;   /* about e00 */
      float hr = (O[i][0] - S[i][0]) / 2, hi = (O[i][1] - S[i][1]) / 2;   /* open side */
      float a = measured[0][i][0] - mr, b = measured[0][i][1] - mi;
      float e = sqrtf(a * a + b * b), h = sqrtf(hr * hr + hi * hi);
      int k = i * LOAD_PARTS / n;
      off += e; half += h; po[k] += e; ph[k] += h;
      lean += a * hr + b * hi;
    }
    raw_val = half > 0 ? off / half : 0; raw_lbl = "  LOAD FIT ";
    if (!(raw_val < 0.45f)) return lean > 0 ? SV_STD_OPEN : SV_STD_SHORT;
    int w = 0; float wv = 0;
    for (int k = 0; k < LOAD_PARTS; k++) { float v = ph[k] > 0 ? po[k] / ph[k] : 9; if (v > wv) { wv = v; w = k; } }
    if (wv < 0.6f) return SV_STD_LOAD;
    raw_val = wv > 9 ? 9 : wv;
    part_lo = cal_lo + (cal_hi - cal_lo) * w / LOAD_PARTS; part_hi = cal_lo + (cal_hi - cal_lo) * (w + 1) / LOAD_PARTS;
    return SV_STD_LOADPART;
  }
  return std;
}
void sv_port_cal_part(float *lo, float *hi) { *lo = part_lo; *hi = part_hi; }
void sv_port_cal_raw(char *out, int len) {
  /* "RAW 0.93 AT 178 DEG  LOAD FIT 0.82" */
  char t[56]; int k = 0;
  int mg = (int)(raw_mag * 100 + 0.5f), ph = (int)(raw_ph < 0 ? raw_ph - 0.5f : raw_ph + 0.5f), v = (int)(raw_val * 100 + 0.5f);
  t[k++] = 'R'; t[k++] = 'A'; t[k++] = 'W'; t[k++] = ' ';
  t[k++] = (char)('0' + mg / 100 % 10); t[k++] = '.'; t[k++] = (char)('0' + mg / 10 % 10); t[k++] = (char)('0' + mg % 10);
  const char *at = " AT "; while (*at) t[k++] = *at++;
  if (ph < 0) { t[k++] = '-'; ph = -ph; }
  if (ph >= 100) t[k++] = (char)('0' + ph / 100);
  if (ph >= 10) t[k++] = (char)('0' + ph / 10 % 10);
  t[k++] = (char)('0' + ph % 10);
  t[k++] = ' '; t[k++] = 'D'; t[k++] = 'E'; t[k++] = 'G';
  if (raw_lbl[0]) {
    const char *l = raw_lbl; while (*l) t[k++] = *l++;
    t[k++] = (char)('0' + v / 100 % 10); t[k++] = '.'; t[k++] = (char)('0' + v / 10 % 10); t[k++] = (char)('0' + v % 10);
  }
  t[k] = 0;
  strncpy(out, t, (size_t)len - 1); out[len - 1] = 0;
}
static void one_sweep(void) {               /* a fresh, uncorrected, complete sweep of the cal range */
  cal_status &= ~CALSTAT_APPLY;
  for (int k = 0; k < 3; k++) {             /* a stop flag left from an earlier sweep cut this short before */
    redraw_requested = FALSE;
    sweep();                                /* PORT: blocking sweep in appvna.c */
    if (!redraw_requested) break;
  }
  redraw_requested = FALSE;
}
/* What the open and short steps see at 1 and 2 MHz, whatever range is being
   calibrated. Down there the analyzer's own delay is nothing: an open reads
   near 0 degrees and a short near 180 (1 and -179 on the first unit checked),
   and a load reads small. A cable turns both, by an angle that grows with
   frequency, so the 1 and 2 MHz readings are run back to zero frequency.
   Returns SV_STD_*, or -1 when it is not clear enough to say. */
#define LOW_N 8
static int low_end(void) {
  uint32_t keep[LOW_N]; float z[2][2] = {{0, 0}, {0, 0}};
  int n = sweep_points;
  for (int i = 0; i < LOW_N; i++) { keep[i] = frequencies[i]; frequencies[i] = i < LOW_N / 2 ? 1000000 : 2000000; }
  sweep_points = LOW_N;
  one_sweep();
  if (sweep_points != LOW_N) return -1;     /* another sweep was asked for meanwhile: leave its settings alone */
  for (int i = 0; i < LOW_N; i++) frequencies[i] = keep[i];
  sweep_points = n;
  for (int k = 0; k < 2; k++) for (int i = 2; i < LOW_N / 2; i++) {   /* the first two at each frequency settle */
    z[k][0] += measured[0][k * LOW_N / 2 + i][0] / (LOW_N / 2 - 2);
    z[k][1] += measured[0][k * LOW_N / 2 + i][1] / (LOW_N / 2 - 2);
  }
  float m = sqrtf(z[0][0] * z[0][0] + z[0][1] * z[0][1]);
  float ph = 2 * atan2f(z[0][1], z[0][0]) - atan2f(z[1][1], z[1][0]), c = cosf(ph);
  raw_mag = m; raw_ph = atan2f(sinf(ph), c) * 57.29578f; raw_val = 1; raw_lbl = "  MHZ ";
  if (m < 0.5f) return SV_STD_LOAD;
  return c > 0.34f ? SV_STD_OPEN : c < -0.34f ? SV_STD_SHORT : -1;
}
void sv_port_cal_begin(int slot, float lo, float hi) {
  (void)slot;
  cal_lo = lo; cal_hi = hi;
  sv_port_meas_reset();                     /* the calibration sweeps are always 101 points */
  sweep_points = SWEEP_POINTS;
  set_sweep_frequency(ST_START, (int)(lo * 1e6f));
  set_sweep_frequency(ST_STOP, (int)(hi * 1e6f));
  cal_status = 0;                           /* same as CAL > RESET */
}
/* Isolation: a load on both ports, and what still gets from port 1 to port 2
   is the analyzer's own leakage. It is tiny, so ISO_AVG sweeps are averaged.
   Port 1 is checked against the load just measured; an empty port 2 reads
   almost the same as a load there, so that one is up to the operator. */
#define ISO_AVG 4
static int measure_isoln(int force) {
  for (int k = 0; k < ISO_AVG; k++) {
    one_sweep();
    if (!k) {
      int seen = classify(SV_STD_THRU) == SV_STD_THRU ? SV_STD_THRU : classify(SV_STD_LOAD);
      if (seen == SV_STD_LOADPART) seen = SV_STD_LOAD;      /* accepted at the load step */
      if (seen == SV_STD_THRU || (seen != SV_STD_LOAD && !force)) return seen;
    }
    for (int i = 0; i < SWEEP_POINTS; i++) for (int c = 0; c < 2; c++) {
      if (!k) cal_data[CAL_ISOLN][i][c] = 0;
      cal_data[CAL_ISOLN][i][c] += measured[1][i][c] / ISO_AVG;
    }
  }
  cal_status |= CALSTAT_ISOLN;
  return SV_STD_ISOLN;
}
int sv_port_cal_measure(int std, int force) {
  static const int MAP[4] = {CAL_OPEN, CAL_SHORT, CAL_LOAD, CAL_THRU};
  if (std == SV_STD_ISOLN) return measure_isoln(force);
  if (!force && (std == SV_STD_OPEN || std == SV_STD_SHORT)) {
    int low = low_end();
    if (low >= 0 && low != std) return low;
  }
  one_sweep();
  int seen = classify(std);
  if (seen != std && (!force || (std == SV_STD_LOAD && seen != SV_STD_LOADPART))) return seen;
  cal_collect(MAP[std]);
  if (std == SV_STD_LOAD) cal_collect(CAL_ISOLN);   /* replaced when the isolation step is on */
  return std;
}
static int8_t slot_ok[SAVEAREA_MAX] = {-1, -1, -1, -1, -1, -1};   /* -1 not read yet */
static float slot_lo[SAVEAREA_MAX], slot_hi[SAVEAREA_MAX];
static void slot_read(int i) {
  const properties_t *p = caldata_ref(i);   /* checks the slot's checksum: do it once */
  slot_ok[i] = p && (p->_cal_status & CALSTAT_APPLY);
  if (slot_ok[i]) {
    int32_t a = p->_frequency0, b = p->_frequency1;
    if (b < 0) { int32_t c = a, sp = -b; a = c - sp / 2; b = c + sp / 2; }   /* center/span form */
    slot_lo[i] = a / 1e6f; slot_hi[i] = b / 1e6f;
  }
}
int sv_port_cal_finish(int slot) {
  cal_done();
  int r = caldata_save(slot);               /* the slot keeps its frequency range with it */
  slot_ok[slot] = -1;
  return r;
}
int sv_port_cal_saved(int slot, char *when, int len) {
  if (slot < 0 || slot >= SAVEAREA_MAX) return 0;
  if (slot_ok[slot] < 0) slot_read(slot);
  if (!slot_ok[slot]) return 0;
  if (when && len) when[0] = 0;              /* no clock stamp yet (HW3.2 RTC is an open item) */
  return 1;
}
int sv_port_cal_slot_range(int slot, float *lo, float *hi) {
  if (slot < 0 || slot >= SAVEAREA_MAX) return 0;
  if (slot_ok[slot] < 0) slot_read(slot);
  if (!slot_ok[slot]) return 0;
  *lo = slot_lo[slot]; *hi = slot_hi[slot];
  return 1;
}
int sv_port_cal_slot_for(float lo, float hi) {
  int best = -1; float bw = 1e12f;
  for (int i = 0; i < SAVEAREA_MAX; i++) {
    if (slot_ok[i] < 0) slot_read(i);
    if (!slot_ok[i]) continue;
    float a = slot_lo[i], b = slot_hi[i];   /* start / stop of the slot */
    /* tightest fit wins; on a tie the later slot (this band, this sweep) wins */
    if (a <= lo + 1e-3f && b >= hi - 1e-3f && b - a <= bw + 1e-3f) { best = i; bw = b - a; }
  }
  return best;
}

/* ------------------------------------------------------------ results */
/* Touchstone files on the SPI flash: sv_glue_nanovna_f.c does the FatFs work.
   The file list is read once and kept until the next save. */
extern int sv_nanovna_save_s1p(const char *name);   /* 0 saved, 1 name taken, -1 error */
extern int sv_nanovna_save_s2p(const char *name);
extern int sv_nanovna_scan_dir(char (*names)[24], int max);
extern int sv_nanovna_max_s1p(void);
#define LOG_MAX 16
static char log_names[LOG_MAX][24];
static int log_n = -1;
/* Numbered after the highest number on the disk, whatever the file count,
   and saved only under a name not yet taken. */
int sv_port_save(const char *tag, int ports, char *out, int len) {
  int r = sv_s1p_save(tag, sv_nanovna_max_s1p() + 1, ports == 2 ? sv_nanovna_save_s2p : sv_nanovna_save_s1p, out, len);
  log_n = -1;
  return r;
}
int sv_port_log_count(void) {
  if (log_n < 0) log_n = sv_nanovna_scan_dir(log_names, LOG_MAX);
  return log_n;
}
int sv_port_log_name(int i, char *name, int nl, char *sum, int sl) {
  if (sl) sum[0] = 0;
  if (i < 0 || i >= sv_port_log_count()) return -1;
  strncpy(name, log_names[i], (size_t)nl - 1); name[nl - 1] = 0;
  return 0;
}

/* Settings: sv_glue_nanovna_f.c keeps them in the config page. */

/* Input: sv_knob_deepvna.c (knob) and sv_glue_nanovna_f.c (touch). */
