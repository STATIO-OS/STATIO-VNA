/* STATIO VNA firmware: the DeepVNA 101 HW3.2 knob.
 *
 * The knob sits on the three pins the HW3.1 three-way toggle used.
 *   PC7  knob A    (pull-up, EXTI7 both edges)
 *   PC9  knob B    (pull-up, EXTI9 both edges)
 *   PC8  knob push (pull-down, reads high when pressed; both edges, and the
 *                   level is also sampled every poll so a missed edge cannot
 *                   stick)
 *   PB6  touch interrupt (EXTI6)
 * All four arrive through EXTI9_5_IRQHandler -> HAL_GPIO_EXTI_Callback(pin).
 * Full-cycle quadrature decoding: one count per click.
 *
 * There is no toggle on HW3.2, so the press carries the rest:
 *   turn              move / change a value (fast turning steps 10x in the editor)
 *   press             select
 *   hold 0.6 s        back
 *   hold 2 s          home
 *   double press      run / hold the sweep (step size in the editor)
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include <stdint.h>
#include "sv_ui.h"
#include "sv_port.h"

#ifndef SV_KNOB_IDR
#define SV_KNOB_IDR (*(volatile uint32_t *)0x40011008u)   /* GPIOC->IDR */
#endif
#define PIN_A 7
#define PIN_B 9
#define PIN_P 8
#ifndef SV_KNOB_PRESSED_LEVEL
#define SV_KNOB_PRESSED_LEVEL 1          /* pull-down, press pulls high (HW3.2) */
#endif
#define EDGES_PER_CLICK 4
#define SETTLE_MS 20
#define BACK_MS 600
#define HOME_MS 2000
#define DOUBLE_MS 350
#define FAST_MS 40

static const int8_t QDEC[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
static volatile uint8_t q_prev;
static volatile int8_t q_acc;
static volatile int16_t clicks;          /* written in the interrupt, read in the UI task */
static volatile uint8_t p_edge;
static volatile uint32_t p_t;

static uint8_t ab(void) { uint32_t r = SV_KNOB_IDR; return (uint8_t)(((r >> PIN_A) & 1) | (((r >> PIN_B) & 1) << 1)); }

/* Call from HAL_GPIO_EXTI_Callback(GPIO_Pin) for pins 7, 8 and 9 of port C. */
void sv_knob_exti(uint16_t pin) {
  if (pin == (1u << PIN_A) || pin == (1u << PIN_B)) {
    uint8_t s = ab();
    q_acc += QDEC[(q_prev << 2) | s];
    q_prev = s;
    if (q_acc >= EDGES_PER_CLICK) { clicks++; q_acc = 0; }
    else if (q_acc <= -EDGES_PER_CLICK) { clicks--; q_acc = 0; }
  } else if (pin == (1u << PIN_P)) {
    p_t = sv_port_ms();                           /* the level is read in sv_knob_poll once it settles */
    p_edge = 1;
  }
}

/* Call from the UI task every few milliseconds. Turns knob edges into STATIO inputs. */
void sv_knob_poll(void) {
  static uint32_t down_at, last_up, last_turn;
  static uint8_t held_back, held_home, pending_click, p_down;
  uint32_t now = sv_port_ms();

#if defined(__arm__)
  uint32_t pm;
  __asm volatile ("mrs %0, primask\n cpsid i" : "=r"(pm) :: "memory");
#endif
  int16_t c = clicks; clicks = 0;               /* taken with the interrupt held off */
#if defined(__arm__)
  __asm volatile ("msr primask, %0" :: "r"(pm) : "memory");
#endif
  if (c) {
    int fast = now - last_turn < FAST_MS;
    last_turn = now;
    while (c > 0) { sv_ui_input(SV_IN_TURN, fast ? 10 : 1, 0); c--; }
    while (c < 0) { sv_ui_input(SV_IN_TURN, fast ? -10 : -1, 0); c++; }
  }

  /* Press: sample the level every poll and accept it once it has held for
     SETTLE_MS. The interrupt only marks that something moved. */
  {
    static uint8_t raw_last; static uint32_t raw_t;
    uint8_t raw = (((SV_KNOB_IDR >> PIN_P) & 1) == SV_KNOB_PRESSED_LEVEL);
    if (p_edge) { p_edge = 0; raw_t = p_t; }
    if (raw != raw_last) { raw_last = raw; raw_t = now; }
    if (raw != p_down && now - raw_t >= SETTLE_MS) {
      p_down = raw;
      if (p_down) { down_at = now; held_back = held_home = 0; }
      else if (!held_back) {                      /* a short press ended */
        if (pending_click && now - last_up < DOUBLE_MS) { pending_click = 0; sv_ui_input(SV_IN_RUN, 0, 0); }
        else { pending_click = 1; last_up = now; }
      }
    }
  }
  if (p_down) {
    if (!held_back && now - down_at >= BACK_MS) { held_back = 1; pending_click = 0; sv_port_beep(1200, 30); }
    if (!held_home && now - down_at >= HOME_MS) { held_home = 1; sv_port_beep(900, 60); }
  } else if (held_back) {                         /* long press released: back, or home after 2 s */
    sv_ui_input(held_home ? SV_IN_HOME : SV_IN_BACK, 0, 0);
    held_back = held_home = 0;
  }
  if (pending_click && now - last_up >= DOUBLE_MS) { pending_click = 0; sv_ui_input(SV_IN_PRESS, 0, 0); }
}

void sv_knob_init(void) { q_prev = ab(); }
