/* STATIO VNA firmware: what the analyzer firmware provides to the interface.
 *
 * The interface never touches hardware. The firmware (or the desktop
 * simulator) implements these calls; port/nanovna_f/sv_port_nanovna_f.c maps
 * them onto the NanoVNA-F code base the DeepVNA 101 runs.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#ifndef SV_PORT_H
#define SV_PORT_H
#include <stdint.h>
#include "sv_meas.h"

enum { SV_STD_OPEN, SV_STD_SHORT, SV_STD_LOAD, SV_STD_THRU, SV_STD_NONE,
       SV_STD_LOADPART,     /* load step: a load over most of the range, off in part of it */
       SV_STD_LOADFIRST,    /* short step: the open step was measured with the load on */
       SV_STD_ISOLN };      /* optional step: a load on both ports, for the leakage between them */

uint32_t sv_port_ms(void);
void  sv_port_beep(int hz, int ms);
float sv_port_fmin_mhz(void);
float sv_port_fmax_mhz(void);
int   sv_port_battery_mv(void);
void  sv_port_cal_raw(char *out, int len);
const char *sv_port_unit_id(void);           /* the processor's own ID as hex digits, "" when not known */
const char *sv_port_diag(void);              /* one-line hardware check, empty when not supported */   /* last cal reading, for the wrong-standard screen */   /* battery voltage in mV, 0 when not known */

/* Ask for a sweep. The firmware calls sv_ui_on_sweep() when it has one, and
   keeps sweeping the same range until asked for another or paused. */
void  sv_port_sweep(float start_mhz, float stop_mhz, int points, int want_s21);
void  sv_port_pause(int paused);

/* Calibration. slot 0..4 is a saved calibration; cal_begin() sets the sweep to
   the range and clears the working terms; cal_measure() returns what the port
   reads as before it keeps the standard (SV_STD_*), and keeps it only when it
   matches or force is set (an open or short is never kept as the load, forced
   or not); cal_finish() computes the terms and saves the slot.
   cal_slot_for() returns the saved slot covering a range, or -1. */
void  sv_port_cal_begin(int slot, float lo_mhz, float hi_mhz);
int   sv_port_cal_measure(int std, int force);
int   sv_port_cal_finish(int slot);
int   sv_port_cal_has_thru(void);            /* the sweep's calibration includes the thru, so S21 reads true loss */
void  sv_port_cal_part(float *lo, float *hi);   /* after SV_STD_LOADPART: the worst part of the range, MHz */
int   sv_port_cal_slot_for(float lo_mhz, float hi_mhz);
int   sv_port_cal_slot_range(int slot, float *lo, float *hi);   /* range a saved slot was calibrated over; 0 if empty */
int   sv_port_cal_saved(int slot, char *when, int len);   /* 1 when the slot holds a calibration */

/* Saved results (Touchstone files on the analyzer's own storage). */
int   sv_port_save(const char *tag, int ports, char *name_out, int len);   /* ports 1: S1P; 2: S2P with S11 and S21 */
int   sv_port_log_count(void);
int   sv_port_log_name(int i, char *name, int len, char *summary, int slen);

/* Settings live with the firmware's config. */
enum { SV_U_M, SV_U_FT, SV_U_CM, SV_U_MM, SV_UNITS };   /* stored: keep the numbers */
typedef struct {
  uint8_t mode, units, beep, enc_rev, cable, band; float limit;
  uint8_t light;                     /* normal, night, sun */
  uint8_t ant;                       /* trim wording: 0 dipole, 1 vertical or wire, 2 telescopic */
  uint32_t elem_mm;                  /* element length on the saved band, mm (0 = not set) */
  uint32_t target_khz;               /* target on the saved band, kHz (0 = not set) */
  uint8_t lang;                      /* SV_LANG_* */
  uint8_t pts201;                    /* 201 points on screen instead of 101 */
} sv_settings_t;                     /* mode: palette */
void  sv_port_load_settings(sv_settings_t *s);
void  sv_port_save_settings(const sv_settings_t *s);

/* Touch panel. A tap is x = 62 + (raw x - c[0]) * 32 / c[2], and y the same
   with c[1] and c[3]. */
void  sv_port_touch_raw(int *x, int *y);                           /* the last tap as the panel read it */
void  sv_port_touch_cal_save(const int16_t c[4]);
void  sv_port_touch_drop(void);                                    /* forget taps meant for the screen before this one */

/* Language file (STATIO.LNG on the unit's disk) and the reserved flash its
   chosen language is copied into. */
uint32_t sv_port_pack_size(void);                                  /* 0 when there is no file */
int      sv_port_pack_read(uint32_t off, void *buf, uint32_t len); /* 0 when read */
const uint8_t *sv_port_lang_area(void);
uint32_t sv_port_lang_area_size(void);
int      sv_port_lang_area_erase(void);                            /* 0 when done */
int      sv_port_lang_area_write(uint32_t off, const void *buf, uint32_t len);   /* len even */

#endif
