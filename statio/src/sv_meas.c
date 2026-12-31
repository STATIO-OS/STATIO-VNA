/* STATIO VNA firmware: measurement analysis. See sv_meas.h.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include <math.h>
#include "sv_meas.h"

#define C0 299792458.0f
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float sv_swr(const float g[2]) {
  float m = sqrtf(g[0] * g[0] + g[1] * g[1]);
  if (m > .9999f) m = .9999f;
  float s = (1 + m) / (1 - m);
  return s > 99 ? 99 : s;
}
float sv_rl_db(const float g[2]) {
  float m = sqrtf(g[0] * g[0] + g[1] * g[1]);
  return 20 * log10f(m > 1e-4f ? m : 1e-4f);
}
void sv_z(const float g[2], float *r, float *x) {
  float d = (1 - g[0]) * (1 - g[0]) + g[1] * g[1];
  if (d < 1e-12f) { *r = 9999; *x = 0; return; }
  *r = 50 * (1 - g[0] * g[0] - g[1] * g[1]) / d;
  *x = 50 * 2 * g[1] / d;
}
float sv_loss_db(const float g[2]) {
  float m = sqrtf(g[0] * g[0] + g[1] * g[1]);
  float l = -10 * log10f(m > 1e-6f ? m : 1e-6f);
  return l < 0 ? 0 : l;
}

float sv_swr_at(const sv_sweep_t *s, float mhz) {
  int n = s->n;
  if (mhz <= s->freq_hz[0] / 1e6f) return sv_swr(s->s11[0]);
  if (mhz >= s->freq_hz[n - 1] / 1e6f) return sv_swr(s->s11[n - 1]);
  int i = 0;
  while (i < n - 2 && s->freq_hz[i + 1] / 1e6f < mhz) i++;
  float f0 = s->freq_hz[i] / 1e6f, f1 = s->freq_hz[i + 1] / 1e6f, u = (mhz - f0) / (f1 - f0);
  return sv_swr(s->s11[i]) * (1 - u) + sv_swr(s->s11[i + 1]) * u;
}

void sv_ant_analyze(const sv_sweep_t *s, float lo, float hi, float limit, sv_ant_t *a) {
  int n = s->n, di = 0, in = 0, cnt = 0;
  float mn = 1e9f, mx = 0;
  for (int i = 0; i < n; i++) {
    float w = sv_swr(s->s11[i]), f = s->freq_hz[i] / 1e6f;
    if (w < mn) { mn = w; di = i; }
    if (w > mx) mx = w;
    if (f >= lo && f <= hi) { cnt++; if (w <= limit) in++; }
  }
  a->dip_i = di; a->dip_swr = mn; a->dip_mhz = s->freq_hz[di] / 1e6f;
  sv_z(s->s11[di], &a->dip_r, &a->dip_x);
  a->bw_ok = 0; a->bw_open = 0;
  if (mn <= 2) {
    int l = di, r = di;
    while (l > 0 && sv_swr(s->s11[l - 1]) <= 2) l--;
    while (r < n - 1 && sv_swr(s->s11[r + 1]) <= 2) r++;
    a->bw_ok = 1; a->bw_open = (l == 0 || r == n - 1);
    a->bw_lo = s->freq_hz[l] / 1e6f; a->bw_hi = s->freq_hz[r] / 1e6f;
  }
  a->e1 = sv_swr_at(s, lo); a->e2 = sv_swr_at(s, hi);
  a->pct = cnt ? (float)in / cnt : 0;
  float zm = sqrtf(a->dip_r * a->dip_r + a->dip_x * a->dip_x);
  a->open = mn > 12 && zm > 400;
  a->shrt = mn > 12 && zm < 5;
  a->flat = (mx - mn) < .06f && mn < 1.2f;
  a->edge = di < 3 ? 1 : di > n - 4 ? 2 : 0;
  /* |S11| clearly over 1 means the correction is wrong (a standard was off
     or wrong during calibration), not that the antenna is bad. */
  int over = 0;
  for (int i = 0; i < n; i++) if (s->s11[i][0] * s->s11[i][0] + s->s11[i][1] * s->s11[i][1] > 1.05f * 1.05f) over++;
  a->badcal = s->calibrated && (over * 10 >= n || a->dip_r < -0.5f);
}

int sv_trim(float dip, float target, float elem_m, float *delta_m, float *pct) {
  float fr = 1 - dip / target;
  *pct = fabsf(fr) * 100;
  *delta_m = fabsf(elem_m * fr);
  if (fabsf(fr) < .001f) return 0;
  return fr > 0 ? 1 : -1;     /* resonance below target: element is long, shorten */
}

/* Frequency where SWR crosses lim between sweep points i and j. */
static float cross(const sv_sweep_t *s, int i, int j, float lim) {
  float a = sv_swr(s->s11[i]), b = sv_swr(s->s11[j]), fa = s->freq_hz[i] / 1e6f, fb = s->freq_hz[j] / 1e6f;
  if (fabsf(b - a) < 1e-6f) return fa;
  float u = (lim - a) / (b - a);
  return fa + (fb - fa) * (u < 0 ? 0 : u > 1 ? 1 : u);
}

/* Resonant frequency scales with 1/length, so a length L/k moves every
   frequency of the SWR curve up by k. The target sits under the limit for
   any k from target/w_hi to target/w_lo. */
void sv_trim_plan(const sv_sweep_t *s, const sv_ant_t *a, float target, float lim, float elem, sv_trimplan_t *p) {
  int n = s->n, d = a->dip_i;
  p->dip_mhz = a->dip_mhz;
  if (d > 0 && d < n - 1) {                 /* parabola through the three points at the dip */
    float y0 = sv_swr(s->s11[d - 1]), y1 = sv_swr(s->s11[d]), y2 = sv_swr(s->s11[d + 1]);
    float den = y0 - 2 * y1 + y2;
    if (den > 1e-6f) {
      float off = .5f * (y0 - y2) / den;
      if (off > -.5f && off < .5f) p->dip_mhz += off * (s->freq_hz[d + 1] - s->freq_hz[d - 1]) / 2e6f;
    }
  }
  p->t_swr = sv_swr_at(s, target);
  p->aim_m = elem * (1 - p->dip_mhz / target);
  p->win_ok = p->near_ok = p->far_ok = 0; p->at_edge = a->edge != 0;
  p->near_m = p->far_m = p->aim_m; p->w_lo = s->freq_hz[0] / 1e6f; p->w_hi = s->freq_hz[n - 1] / 1e6f;
  /* No dip worth the name (SWR over 10 at its best) or an impossible reading:
     no length advice, it would only be a guess. */
  if (a->open || a->shrt || a->flat || a->badcal || a->dip_swr > 10) { p->state = 2; return; }
  int lo_ok = 0, hi_ok = 0;
  if (a->dip_swr <= lim) {
    int l = d, r = d;
    while (l > 0 && sv_swr(s->s11[l - 1]) <= lim) l--;
    while (r < n - 1 && sv_swr(s->s11[r + 1]) <= lim) r++;
    p->win_ok = 1;
    if (l > 0) { p->w_lo = cross(s, l - 1, l, lim); lo_ok = 1; }
    if (r < n - 1) { p->w_hi = cross(s, r, r + 1, lim); hi_ok = 1; }
  }
  if (p->t_swr <= lim && p->win_ok && target >= p->w_lo && target <= p->w_hi) { p->state = 0; p->near_m = 0; return; }
  if (p->t_swr <= lim && !p->win_ok) { p->state = 0; p->near_m = 0; return; }
  p->state = a->edge ? (a->edge == 1 ? 1 : -1) : (p->aim_m > 0 ? 1 : -1);
  if (!p->win_ok || a->edge) return;
  float c1 = elem * (1 - p->w_hi / target), c2 = elem * (1 - p->w_lo / target);   /* c1 < c2 */
  if (p->state > 0) { p->near_m = c1; p->near_ok = hi_ok; p->far_m = c2; p->far_ok = lo_ok; }
  else { p->near_m = c2; p->near_ok = lo_ok; p->far_m = c1; p->far_ok = hi_ok; }
}

static float tdb(const sv_sweep_t *s, int i) {
  const float *t = s->s21[i]; float m = t[0] * t[0] + t[1] * t[1];
  return 10 * log10f(m > 1e-10f ? m : 1e-10f);
}
float sv_s21_db(const sv_sweep_t *s, float mhz) {
  float hz = mhz * 1e6f; int i = 0;
  if (hz <= s->freq_hz[0]) return tdb(s, 0);
  if (hz >= s->freq_hz[s->n - 1]) return tdb(s, s->n - 1);
  while (i < s->n - 2 && s->freq_hz[i + 1] < hz) i++;
  float a = (float)s->freq_hz[i], b = (float)s->freq_hz[i + 1], u = b > a ? (hz - a) / (b - a) : 0;
  return tdb(s, i) * (1 - u) + tdb(s, i + 1) * u;
}
/* From point i, step until the level is on the other side of lim (under it,
   or over it when up is set). The crossing in MHz, or 0 when the sweep ends first. */
static float walk(const sv_sweep_t *s, int i, int step, float lim, int up) {
  float a = tdb(s, i);
  for (int k = i + step; k >= 0 && k < s->n; k += step) {
    float b = tdb(s, k);
    if (up ? b >= lim : b < lim) {
      float fa = s->freq_hz[k - step] / 1e6f, fb = s->freq_hz[k] / 1e6f, d = b - a;
      return fa + (fb - fa) * (fabsf(d) > 1e-6f ? (lim - a) / d : 0);
    }
    a = b;
  }
  return 0;
}
void sv_filter_analyze(const sv_sweep_t *s, int want, sv_filter_t *f) {
  int n = s->n, p = 0, q = 0;
  float mx = -200, mn = 200;
  for (int i = 0; i < n; i++) { float d = tdb(s, i); if (d > mx) { mx = d; p = i; } if (d < mn) { mn = d; q = i; } }
  f->peak_db = mx; f->peak_mhz = s->freq_hz[p] / 1e6f; f->min_db = mn; f->min_mhz = s->freq_hz[q] / 1e6f;
  f->lo = f->hi = f->lo20 = f->hi20 = f->far_db = 0;
  float a = tdb(s, 0), b = tdb(s, n - 1), th = mx - 3;
  int k = want;
  if (mx < -45) k = SV_F_NONE;                              /* nothing gets through: not connected */
  else if (mn >= th) k = SV_F_FLAT;                         /* the sweep shows no edge */
  else if (k == SV_F_NONE) {
    /* A notch has signal at both ends and a hole between them; the ends are
       given 6 dB because a cable or a wide filter slopes a little. */
    if (a >= mx - 6 && b >= mx - 6 && mn < mx - 10) k = SV_F_NOTCH;
    else k = a >= th ? SV_F_LP : b >= th ? SV_F_HP : SV_F_BP;
  }
  f->kind = k;
  if (k == SV_F_NONE) return;
  if (k == SV_F_NOTCH) {
    f->lo = walk(s, q, -1, th, 1); f->hi = walk(s, q, 1, th, 1);
    f->lo20 = walk(s, q, -1, mx - 20, 1); f->hi20 = walk(s, q, 1, mx - 20, 1);
    if (mn > mx - 20) f->lo20 = f->hi20 = 0;                /* not that deep */
  } else if (k != SV_F_FLAT) {
    if (k != SV_F_LP) { f->lo = walk(s, p, -1, th, 0); f->lo20 = walk(s, p, -1, mx - 20, 0); }
    if (k != SV_F_HP) { f->hi = walk(s, p, 1, th, 0); f->hi20 = walk(s, p, 1, mx - 20, 0); }
    if (k == SV_F_LP && f->hi > 0 && f->hi * 2e6f <= s->freq_hz[n - 1]) f->far_db = mx - sv_s21_db(s, f->hi * 2);
    if (k == SV_F_HP && f->lo > 0 && f->lo / 2 * 1e6f >= s->freq_hz[0]) f->far_db = mx - sv_s21_db(s, f->lo / 2);
  }
}

/* Distance to fault: Hann-windowed inverse transform, evaluated at each
   distance bin. The sweep steps evenly in frequency, so the phase term for
   each point is the previous one turned by a fixed step: two sines per bin
   instead of two per point, which matters on a part with no FPU. */
void sv_dtf(const sv_sweep_t *s, float vf, float span_m, float *out) {
  static float win[(SV_MAX_POINTS + 1) / 2];      /* the window is the same from both ends */
#define WIN(k) win[(k) < n / 2 ? (k) : n - 1 - (k)]
  int n = s->n;
  float sw = 0;
  for (int k = 0; k < (n + 1) / 2; k++) win[k] = .5f - .5f * cosf(2 * (float)M_PI * (k + .5f) / n);
  for (int k = 0; k < n; k++) sw += WIN(k);
  float f0 = (float)s->freq_hz[0], df = n > 1 ? ((float)s->freq_hz[n - 1] - f0) / (n - 1) : 0;
  for (int j = 0; j < SV_DTF_BINS; j++) {
    float d = span_m * j / (SV_DTF_BINS - 1), t = 2 * d / (C0 * vf);
    float c = cosf(2 * (float)M_PI * f0 * t), si = sinf(2 * (float)M_PI * f0 * t);
    float sc = cosf(2 * (float)M_PI * df * t), ss = sinf(2 * (float)M_PI * df * t);
    float re = 0, im = 0;
    for (int k = 0; k < n; k++) {
      const float *g = s->s11[k];
      re += WIN(k) * (g[0] * c - g[1] * si);
      im += WIN(k) * (g[0] * si + g[1] * c);
      float nc = c * sc - si * ss; si = si * sc + c * ss; c = nc;
    }
    float m = sqrtf(re * re + im * im) / sw;
    float db = 20 * log10f(m > 1e-6f ? m : 1e-6f);
    out[j] = db < -60 ? -60 : db;
  }
}

int sv_dtf_faults(const float *db, float span_m, float res_m, sv_fault_t *f, int max) {
  sv_fault_t pk[32];
  int np = 0;
  for (int i = 1; i < SV_DTF_BINS - 1 && np < 32; i++)
    if (db[i] > db[i - 1] && db[i] >= db[i + 1] && db[i] > -38) { pk[np].d_m = span_m * i / (SV_DTF_BINS - 1); pk[np].rl_db = -db[i]; np++; }
  /* strongest first, drop peaks closer than 1.5 resolution cells to a stronger one */
  for (int i = 1; i < np; i++) for (int j = i; j > 0 && pk[j].rl_db < pk[j - 1].rl_db; j--) { sv_fault_t t = pk[j]; pk[j] = pk[j - 1]; pk[j - 1] = t; }
  int nf = 0;
  for (int i = 0; i < np && nf < max; i++) {
    int ok = 1;
    for (int k = 0; k < nf; k++) if (fabsf(f[k].d_m - pk[i].d_m) < res_m * 1.5f) ok = 0;
    if (ok) f[nf++] = pk[i];
  }
  return nf;
}
