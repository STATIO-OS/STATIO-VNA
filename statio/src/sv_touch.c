/* STATIO VNA firmware: finger taps from a pressure (resistive) panel.
 *
 * A finger is softer than a stylus: contact flickers, and the position runs
 * off while it lands and while it lifts. So a short gap does not end a tap,
 * and the tap is placed by the middle of its samples without the last ones.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include "sv_touch.h"

#define LIFT_MS 25                           /* no contact for this long is a lift */
#define NS 9                                 /* samples kept */
#define NQ 6

static int16_t sx[NS], sy[NS];
static uint8_t n, at;                        /* samples held; where the next goes */
static uint8_t open_, told, dead;            /* contact; landing given; ignore until lifted */
static uint32_t seen;
static struct { uint8_t ev; int16_t x, y; } q[NQ];
static uint8_t qn;

static void put(int ev, int x, int y) {
  if (qn >= NQ) return;
  q[qn].ev = (uint8_t)ev; q[qn].x = (int16_t)x; q[qn].y = (int16_t)y; qn++;
}
static int middle(const int16_t *s, int skip) {   /* median, leaving out the newest skip samples */
  int16_t t[NS]; int m = 0;
  for (int i = skip; i < n; i++) {
    int16_t v = s[(at + 2 * NS - 1 - i) % NS]; int k = m++;
    while (k > 0 && t[k - 1] > v) { t[k] = t[k - 1]; k--; }
    t[k] = v;
  }
  return t[m / 2];
}
void sv_touch_feed(uint32_t ms, int pressed, int steady, int rx, int ry) {
  if (pressed) {
    if (!open_) { open_ = 1; told = 0; n = 0; at = 0; }
    seen = ms;
    if (dead || !steady) return;
    sx[at] = (int16_t)rx; sy[at] = (int16_t)ry; at = (uint8_t)((at + 1) % NS); if (n < NS) n++;
    if (!told && n >= 3) { told = 1; put(SV_T_DOWN, middle(sx, 0), middle(sy, 0)); }
    return;
  }
  if (!open_ || ms - seen < LIFT_MS) return;
  open_ = 0;
  if (dead) { dead = 0; return; }
  if (n < 2) return;                         /* one lone sample is noise */
  int skip = n >= 6 ? 3 : n >= 4 ? 1 : 0, x = middle(sx, skip), y = middle(sy, skip);
  if (!told) put(SV_T_DOWN, x, y);
  put(SV_T_UP, x, y);
}
int sv_touch_active(void) { return open_; }
int sv_touch_next(int *rx, int *ry) {
  if (!qn) return SV_T_NONE;
  int ev = q[0].ev; *rx = q[0].x; *ry = q[0].y; qn--;
  for (int i = 0; i < qn; i++) q[i] = q[i + 1];
  return ev;
}
void sv_touch_drop(void) { qn = 0; if (open_) dead = 1; }
