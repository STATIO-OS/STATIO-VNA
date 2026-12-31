/* STATIO VNA firmware: measurement analysis.
 * Works on the sweep the analyzer already holds (frequencies and complex S11 /
 * S21), so nothing is copied: a sweep is a set of pointers into the firmware's
 * own arrays.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#ifndef SV_MEAS_H
#define SV_MEAS_H
#include <stdint.h>

#ifndef SV_MAX_POINTS
#define SV_MAX_POINTS 201     /* on screen: 101, or 201 when set */
#endif
#define SV_DTF_BINS 320

typedef struct {
  int n;
  const uint32_t *freq_hz;      /* n frequencies */
  const float (*s11)[2];        /* n complex reflection values */
  const float (*s21)[2];        /* n complex transmission values, or 0 */
  int calibrated;               /* a calibration covers this sweep */
} sv_sweep_t;

typedef struct {
  int dip_i;
  float dip_mhz, dip_swr, dip_r, dip_x;
  int bw_ok, bw_open;
  float bw_lo, bw_hi;           /* MHz */
  float e1, e2;                 /* SWR at the band edges */
  float pct;                    /* fraction of the band at or under the limit */
  uint8_t open, shrt, flat, edge;   /* edge: 0 none, 1 dip at the low end, 2 high end */
  uint8_t badcal;               /* reflection over 1 (negative resistance): no passive antenna does that */
} sv_ant_t;

typedef struct { float d_m, rl_db; } sv_fault_t;

float sv_swr(const float g[2]);
float sv_swr_at(const sv_sweep_t *s, float mhz);
float sv_rl_db(const float g[2]);           /* S11 in dB, negative */
void  sv_z(const float g[2], float *r, float *x);
void  sv_ant_analyze(const sv_sweep_t *s, float band_lo, float band_hi, float limit, sv_ant_t *a);
/* Trim advice: returns +1 shorten, -1 lengthen, 0 on target (within 0.1%). */
int   sv_trim(float dip_mhz, float target_mhz, float elem_m, float *delta_m, float *pct);
/* Trim plan: how far the element is from the target, and the range of cuts
   (or additions) that puts the target under the SWR limit. Lengths in meters,
   positive = cut, negative = add. */
typedef struct {
  int state;                    /* 0 target already under the limit, 1 too long, -1 too short, 2 check setup */
  float dip_mhz;                /* dip, refined between sweep points */
  float t_swr;                  /* SWR at the target now */
  float aim_m;                  /* change that puts the dip on the target */
  int win_ok;                   /* the dip is under the limit */
  int near_ok, far_ok;          /* that edge of the window is inside the sweep */
  int at_edge;                  /* the dip is at the end of the sweep: aim_m is the least change */
  float near_m, far_m;          /* smallest and largest change that put the target under the limit */
  float w_lo, w_hi;             /* MHz where SWR crosses the limit around the dip */
} sv_trimplan_t;
void  sv_trim_plan(const sv_sweep_t *s, const sv_ant_t *a, float target_mhz, float limit, float elem_m, sv_trimplan_t *p);
/* Filter check, from S21: what kind of filter the sweep shows and its figures.
   Levels are in dB, edges are 3 dB under the best point and 0 when the sweep
   does not reach them. */
enum { SV_F_NONE, SV_F_FLAT, SV_F_LP, SV_F_HP, SV_F_BP, SV_F_NOTCH, SV_F_KINDS };
typedef struct {
  int kind;
  float peak_db, peak_mhz;      /* best transmission */
  float lo, hi;                 /* 3 dB edges, MHz */
  float lo20, hi20;             /* 20 dB under the best point, MHz */
  float far_db;                 /* low pass: rejection at twice the cutoff; high pass: at half of it. 0 when out of the sweep */
  float min_db, min_mhz;        /* deepest point */
} sv_filter_t;
/* want: SV_F_NONE works the kind out from the curve, or name one. */
void  sv_filter_analyze(const sv_sweep_t *s, int want, sv_filter_t *f);
float sv_s21_db(const sv_sweep_t *s, float mhz);   /* S21 at a frequency, between points too */
/* Distance to fault (Hann window, band-pass). out_db[SV_DTF_BINS] spans 0..span_m. */
void  sv_dtf(const sv_sweep_t *s, float vf, float span_m, float *out_db);
int   sv_dtf_faults(const float *db, float span_m, float res_m, sv_fault_t *f, int max);
/* One-way cable loss in dB at sweep point i, far end open or shorted. */
float sv_loss_db(const float g[2]);

#endif
