/* STATIO VNA firmware: the interface.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#ifndef SV_UI_H
#define SV_UI_H
#include <stdint.h>
#include "sv_meas.h"
#include "sv_version.h"

/* Inputs. On the DeepVNA 101 HW3.2 (knob and touch, no toggle) these come from
 * port/nanovna_f/sv_knob_deepvna.c:
 *   turn             SV_IN_TURN (+1 / -1; +10 / -10 when spun fast)
 *   press            SV_IN_PRESS
 *   hold 0.6 s       SV_IN_BACK
 *   hold 2 s         SV_IN_HOME
 *   double press     SV_IN_RUN   (run / hold, or step size while editing)
 *   touch release    SV_IN_TOUCH (x, y)
 *   touch lands      SV_IN_TOUCH_DOWN (x, y): keypad keys act on it
 */
enum { SV_IN_TURN, SV_IN_PRESS, SV_IN_BACK, SV_IN_HOME, SV_IN_RUN, SV_IN_TOUCH, SV_IN_TOUCH_DOWN };

void sv_ui_init(void);
void sv_ui_input(int ev, int a, int b);
void sv_ui_on_sweep(const sv_sweep_t *s);
void sv_ui_service(void);            /* repaint whatever changed; call from the UI task */
void sv_ui_redraw_all(void);
int  sv_ui_needs_idle(void);
void sv_ui_diag_changed(void);   /* the diagnostics line has new values */      /* 1: a calibration step waits for the sweep to stop */

/* For the simulator and tests */
int  sv_ui_screen(void);
void sv_ui_goto(int screen);
enum { SV_SCR_BOOT, SV_SCR_HOME, SV_SCR_ANT, SV_SCR_CABLE, SV_SCR_SCAN, SV_SCR_NA, SV_SCR_CAL, SV_SCR_LOG, SV_SCR_SET, SV_SCR_FILT, SV_SCR_TCAL };
void sv_ui_set_view(int ant_view, int cable_view, int na_fmt, int na_s21);

#endif
