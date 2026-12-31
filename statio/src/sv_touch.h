/* STATIO VNA firmware: finger taps from a pressure (resistive) panel.
 *
 * Feed it raw panel samples as often as they can be had; it gives back one
 * landing and one lift for each tap, placed where the finger rested.
 * No hardware here, so it runs on a desktop too.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#ifndef SV_TOUCH_H
#define SV_TOUCH_H
#include <stdint.h>

enum { SV_T_NONE, SV_T_DOWN, SV_T_UP };
void sv_touch_feed(uint32_t ms, int pressed, int steady, int rx, int ry);   /* one sample; steady: its readings agreed */
int  sv_touch_active(void);                  /* a contact is open: keep sampling */
int  sv_touch_next(int *rx, int *ry);        /* SV_T_*, oldest first */
void sv_touch_drop(void);                    /* forget waiting taps, and the one in progress */
#endif
