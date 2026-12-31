/* STATIO VNA firmware: the glue that runs the interface inside the NanoVNA-F
 * application task on the DeepVNA 101 HW3.2.
 *
 *   sv_glue_init()     once, after ui_init() in app_init()
 *   sv_glue_point()    from sweep(), once per measured point (was ui_process())
 *   sv_glue_service()  from app_loop(), between sweeps
 *
 * Also here: the buzzer, touch, settings kept in the config page, and
 * Touchstone files on the SPI flash through FatFs.
 *
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio. Links into NanoVNA-F, which is
 * GPL-3.0: a firmware image built with this file is covered by the GPL.
 */
#include <string.h>
#include "system.h"
#include "board.h"
#include "nanovna.h"
#include "ff.h"
#include "fatfs.h"
#include "touch_rtp.h"
#include "sv_touch.h"
#include "spi_flash.h"
#include "sv_ui.h"
#include "sv_port.h"
#include "sv_lang.h"
#include "sv_s1p.h"

extern volatile uint8_t lcd_statio_owns;
extern volatile uint8_t sv_shell_scan;
extern void sv_knob_init(void);
extern void sv_knob_poll(void);
extern void sv_spi_flash_mode(int on);
extern TIM_HandleTypeDef htim1;

/* ---------------------------------------------------------------- buzzer */
static uint32_t beep_off;
void sv_port_beep(int hz, int ms) {
  (void)hz;                                  /* the buzzer has one tone */
  BEEP_ON();
  beep_off = HAL_GetTick() + (uint32_t)ms;
  if (!beep_off) beep_off = 1;
}
static void beep_poll(void) {
  if (beep_off && (int32_t)(HAL_GetTick() - beep_off) >= 0) { BEEP_OFF(); beep_off = 0; }
}

/* ---------------------------------------------------------------- touch */
/* A pressure panel read over SPI1. The touch line (PB6) goes low on contact and
   raises g_TP_Irq; from then on the panel is sampled every few ms, between
   sweep points and between screen tiles, so a tap during a repaint counts too.
   sv_touch.c turns the samples into taps. */
#define TOUCH_NONE_X 4040                    /* no contact reads near 4095 */
static volatile uint8_t spi_busy;            /* SPI1 is on the flash chip */
static int raw_x, raw_y;                     /* the last tap as the panel read it */
static int mid5(uint16_t (*rd)(void), int *spread) {
  int v[5];
  for (int i = 0; i < 5; i++) { int t = rd(), k = i; while (k > 0 && v[k - 1] > t) { v[k] = v[k - 1]; k--; } v[k] = t; }
  *spread = v[3] - v[1];
  return v[2];
}
void sv_glue_touch_sample(void) {
  static uint32_t last;
  uint32_t now = HAL_GetTick();
  if (spi_busy || now - last < 4) return;
  if (!g_TP_Irq && !sv_touch_active() && CTP_INT_IN()) return;
  last = now; g_TP_Irq = 0;
  int dx, dy, d2, x = mid5(TPReadX, &dx), y = mid5(TPReadY, &dy), x2 = mid5(TPReadX, &d2);
  int on = x < TOUCH_NONE_X && x2 < TOUCH_NONE_X, d = x > x2 ? x - x2 : x2 - x;
  sv_touch_feed(now, on, dx < 80 && dy < 120 && d < 80, (x + x2) / 2, y);   /* 5 counts a pixel across, 8 down */
}
static int touch_px(int raw, int c0, int c1, int max) {
  int v = c1 ? 62 + (raw - c0) * 32 / c1 : 0;
  return v < 0 ? 0 : v > max ? max : v;
}
static void touch_poll(void) {
  int ev, x, y;
  sv_glue_touch_sample();
  while ((ev = sv_touch_next(&x, &y)) != SV_T_NONE) {
    raw_x = x; raw_y = y;
    sv_ui_input(ev == SV_T_DOWN ? SV_IN_TOUCH_DOWN : SV_IN_TOUCH,
                touch_px(x, config.touch_cal[0], config.touch_cal[2], 799), touch_px(y, config.touch_cal[1], config.touch_cal[3], 479));
  }
}
void sv_port_touch_raw(int *x, int *y) { *x = raw_x; *y = raw_y; }
void sv_port_touch_drop(void) { sv_touch_drop(); }
void sv_port_touch_cal_save(const int16_t c[4]) { for (int i = 0; i < 4; i++) config.touch_cal[i] = c[i]; config_save(); }

/* ------------------------------------------------------------ the loop */
void sv_glue_init(void) {
  lcd_statio_owns = 1;
  sv_knob_init();
  sv_ui_init();
  sv_ui_service();
}

void sv_glue_point(void) {
  if (sv_shell_scan) return;                 /* the USB shell owns this sweep */
  sv_knob_poll();
  touch_poll();
  beep_poll();
  if (sv_ui_needs_idle()) { redraw_requested = TRUE; return; }   /* stop the sweep; run it between sweeps */
  sv_ui_service();
}

void sv_glue_diag_update(void);
void sv_glue_service(void) {
  sv_glue_diag_update();
  sv_knob_poll();
  touch_poll();
  beep_poll();
  sv_ui_service();
}

/* ------------------------------------------------------------ settings */
#define SV_SET_MARK 0xA5
void sv_port_load_settings(sv_settings_t *s) {
  static const sv_settings_t def = {0, 0, 1, 0, 0, 5, 2.0f, 0, 0, 0, 0, 0, 0};
  *s = def;
  if (config.sv_set[15] != SV_SET_MARK) return;
  s->mode = config.sv_set[0]; s->units = config.sv_set[1] < SV_UNITS ? config.sv_set[1] : 0; s->beep = config.sv_set[2] & 1;
  s->enc_rev = config.sv_set[3] & 1; s->pts201 = config.sv_set[3] >> 1 & 1; s->cable = config.sv_set[4]; s->band = config.sv_set[5];
  s->limit = config.sv_set[6] / 10.0f;
  s->light = config.sv_set[7] < 3 ? config.sv_set[7] : 0;
  s->ant = config.sv_set[8] < 3 ? config.sv_set[8] : 0;
  s->elem_mm = (config.sv_set[9] | (uint32_t)config.sv_set[10] << 8) * 10 + (config.sv_set[2] >> 4 < 10 ? config.sv_set[2] >> 4 : 0);   /* cm, and the last mm digit beside the beep */
  s->target_khz = config.sv_set[11] | (uint32_t)config.sv_set[12] << 8 | (uint32_t)config.sv_set[13] << 16;
  s->lang = config.sv_set[14] < SV_LANG_COUNT ? config.sv_set[14] : 0;
}
void sv_port_save_settings(const sv_settings_t *s) {
  int l = (int)(s->limit * 10 + 0.5f);
  config.sv_set[0] = s->mode; config.sv_set[1] = s->units; config.sv_set[2] = (uint8_t)(s->beep | s->elem_mm % 10 << 4);
  config.sv_set[3] = (uint8_t)(s->enc_rev | s->pts201 << 1); config.sv_set[4] = s->cable; config.sv_set[5] = s->band;
  config.sv_set[6] = (uint8_t)(l < 11 ? 11 : l > 50 ? 50 : l);
  config.sv_set[7] = s->light;
  config.sv_set[8] = s->ant;
  config.sv_set[9] = (uint8_t)(s->elem_mm / 10); config.sv_set[10] = (uint8_t)(s->elem_mm / 10 >> 8);
  config.sv_set[11] = (uint8_t)s->target_khz; config.sv_set[12] = (uint8_t)(s->target_khz >> 8); config.sv_set[13] = (uint8_t)(s->target_khz >> 16);
  config.sv_set[14] = s->lang;
  config.sv_set[15] = SV_SET_MARK;
  config_save();
}

/* ------------------------------------------------- Touchstone on flash */
static FIL fil;                              /* static: keeps 600 bytes off the task stack */
static int fs_open(void) {
  spi_busy = 1; sv_spi_flash_mode(1);
  if (retUSER != 0 || f_mount(&USERFatFS, (TCHAR const *)USERPath, 1) != FR_OK) { sv_spi_flash_mode(0); spi_busy = 0; return -1; }
  return 0;
}
static void fs_close(void) {
  f_mount(NULL, (TCHAR const *)USERPath, 1);
  sv_spi_flash_mode(0); spi_busy = 0;
}
static char *put_u(char *o, uint32_t v) {
  char t[11]; int n = 0;
  do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v);
  while (n) *o++ = t[--n];
  return o;
}
static char *put_f(char *o, float f) {        /* sign, integer, 6 decimals */
  if (f != f) f = 0;
  if (f < 0) { *o++ = '-'; f = -f; }
  if (f > 4e9f) f = 4e9f;
  uint32_t ip = (uint32_t)f, fp = (uint32_t)((f - (float)ip) * 1e6f + 0.5f);
  if (fp >= 1000000u) { ip++; fp -= 1000000u; }
  o = put_u(o, ip); *o++ = '.';
  for (uint32_t d = 100000u; d; d /= 10) *o++ = (char)('0' + fp / d % 10);
  return o;
}

/* Writes the sweep on screen as an S1P or S2P (Hz, real/imaginary, 50 ohm).
   This analyzer drives port 1 only, so an S2P holds S11 and S21 and leaves
   S12 and S22 at zero. */
extern const uint32_t *sv_port_meas_freq(int *n);
static int save_snp(const char *name, int ports) {
  char path[32], line[96];
  int n; const uint32_t *hz = sv_port_meas_freq(&n);
  UINT bw;
  strcpy(path, name); strcat(path, ports == 2 ? ".s2p" : ".s1p");
  if (fs_open()) return -1;
  FRESULT fr = f_open(&fil, path, FA_CREATE_NEW | FA_WRITE);   /* never replace a saved file */
  if (fr == FR_EXIST) { fs_close(); return 1; }
  int err = fr != FR_OK;
  if (!err) {
    static const char head[] = "! STATIO VNA, DeepVNA 101\r\n# HZ S RI R 50\r\n";
    err |= f_write(&fil, head, sizeof head - 1, &bw) != FR_OK;
    for (int i = 0; i < n && !err; i++) {
      char *o = put_u(line, hz[i]); *o++ = ' ';
      o = put_f(o, measured[0][i][0]); *o++ = ' ';
      o = put_f(o, measured[0][i][1]);
      if (ports == 2) {
        *o++ = ' '; o = put_f(o, measured[1][i][0]); *o++ = ' '; o = put_f(o, measured[1][i][1]);
        for (const char *z = " 0 0 0 0"; *z; ) *o++ = *z++;
      }
      *o++ = '\r'; *o++ = '\n';
      err |= f_write(&fil, line, (UINT)(o - line), &bw) != FR_OK;
    }
    err |= f_close(&fil) != FR_OK;
  }
  fs_close();
  return err ? -1 : 0;
}
int sv_nanovna_save_s1p(const char *name) { return save_snp(name, 1); }
int sv_nanovna_save_s2p(const char *name) { return save_snp(name, 2); }

/* ------------------------------------------------------- language file */
/* STATIO.LNG sits on the same disk as the Touchstone files. It is found once
   through FatFs and its clusters are mapped; the glyphs are then read straight
   off the SPI flash, with no file system work per character. A copy from a
   computer can land in pieces (macOS writes its own small files while it
   copies), so up to LNG_RUNS pieces are followed. */
#define LNG_RUNS 16
static struct { uint32_t addr, len; } lng_run[LNG_RUNS];  /* SPI byte address and length of each piece */
static uint32_t lng_size;                    /* 0 = none */
static uint8_t lng_tried;
static void lng_locate(void) {
  static DWORD map[1 + 2 * LNG_RUNS + 1];     /* fast-seek map: size, then (clusters, first cluster) pairs, then 0 */
  lng_size = 0;
  if (fs_open()) return;
  if (f_open(&fil, "STATIO.LNG", FA_READ) == FR_OK) {
    DWORD sz = f_size(&fil);
    fil.cltbl = map; map[0] = sizeof map / sizeof map[0];
    if (sz >= 64 && fil.sclust >= 2 && f_lseek(&fil, CREATE_LINKMAP) == FR_OK) {
      FATFS *fs = fil.fs;
      uint32_t csz = (uint32_t)fs->csize * SPI_FLASH_SECTOR_SIZE, have = 0;
      int n = 0;
      for (const DWORD *m = map + 1; *m && n < LNG_RUNS; m += 2, n++) {
        lng_run[n].addr = (fs->database + (m[1] - 2) * fs->csize) * SPI_FLASH_SECTOR_SIZE;
        lng_run[n].len = m[0] * csz;
        have += lng_run[n].len;
      }
      if (n < LNG_RUNS) lng_run[n].len = 0;
      if (have >= sz) lng_size = sz;
    }
    fil.cltbl = 0;
    f_close(&fil);
  }
  fs_close();
}
uint32_t sv_port_pack_size(void) {
  if (!lng_size && lng_tried < 3) { lng_tried++; lng_locate(); }
  return lng_size;
}
int sv_port_pack_read(uint32_t off, void *buf, uint32_t len) {
  if (!lng_size || off > lng_size || len > lng_size - off) return -1;
  uint8_t *b = (uint8_t *)buf;
  int r = 0;
  spi_busy = 1; sv_spi_flash_mode(1);
  for (int i = 0; len && i < LNG_RUNS && lng_run[i].len; i++) {
    if (off >= lng_run[i].len) { off -= lng_run[i].len; continue; }
    while (len && off < lng_run[i].len) {
      uint32_t n = lng_run[i].len - off;
      if (n > len) n = len;
      if (n > 4096) n = 4096;
      W25QXX_Read(b, lng_run[i].addr + off, (uint16_t)n);
      b += n; off += n; len -= n;
    }
    off = 0;
  }
  if (len) r = -1;
  sv_spi_flash_mode(0); spi_busy = 0;
  return r;
}

/* The chosen language's strings and character lists live in internal flash,
   in the 12 KB just below the STATIO save area (the linker keeps code out). */
#define LANG_AREA_ADDR 0x08053800u
#define LANG_AREA_SIZE 0x3000u
#define LANG_PAGE 0x800u
extern int flash_erase_page(uint32_t page_address);
const uint8_t *sv_port_lang_area(void) { return (const uint8_t *)LANG_AREA_ADDR; }
uint32_t sv_port_lang_area_size(void) { return LANG_AREA_SIZE; }
int sv_port_lang_area_erase(void) {
  HAL_FLASH_Unlock();
  for (uint32_t a = LANG_AREA_ADDR; a < LANG_AREA_ADDR + LANG_AREA_SIZE; a += LANG_PAGE) flash_erase_page(a);
  HAL_FLASH_Lock();
  return 0;
}
int sv_port_lang_area_write(uint32_t off, const void *buf, uint32_t len) {
  if ((off | len) & 1 || off + len > LANG_AREA_SIZE) return -1;
  const uint8_t *b = (const uint8_t *)buf;
  HAL_FLASH_Unlock();
  for (uint32_t i = 0; i < len; i += 2) {
    uint16_t h = (uint16_t)(b[i] | b[i + 1] << 8);
    if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, LANG_AREA_ADDR + off + i, h) != HAL_OK) { HAL_FLASH_Lock(); return -1; }
  }
  HAL_FLASH_Lock();
  return 0;
}

/* Reads the names of the saved S1P files, up to max, in one pass. */
/* The highest number among all saved results on the disk (0 if none). */
/* One directory reader for both scans (a DIR is over 500 bytes). FatFs fills
   fname with the 8.3 short name; the long name needs a buffer, and our names
   are short, so a longer name falls back to its short form. */
static DIR dir;
static FILINFO fi;
static char lfn_buf[48];
static const char *long_name(FILINFO *f) { return f->lfname && f->lfname[0] ? f->lfname : f->fname; }
int sv_nanovna_max_s1p(void) {
  int hi = 0;
  fi.lfname = lfn_buf; fi.lfsize = sizeof lfn_buf;
  if (fs_open()) return 0;
  if (f_opendir(&dir, "") == FR_OK) {
    while (f_readdir(&dir, &fi) == FR_OK && fi.fname[0]) { int k = sv_s1p_number(long_name(&fi)); if (k > hi) hi = k; }
    f_closedir(&dir);
  }
  fs_close();
  return hi;
}

int sv_nanovna_scan_dir(char (*names)[24], int max) {
  int k = 0;
  fi.lfname = lfn_buf; fi.lfsize = sizeof lfn_buf;
  if (fs_open()) return 0;
  if (f_opendir(&dir, "") == FR_OK) {
    while (k < max && f_readdir(&dir, &fi) == FR_OK && fi.fname[0]) {
      const char *nm = long_name(&fi);
      int n = (int)strlen(nm);
      if (n < 5 || nm[n - 4] != '.' || (nm[n - 3] | 32) != 's' || (nm[n - 2] != '1' && nm[n - 2] != '2') || (nm[n - 1] | 32) != 'p') continue;
      strncpy(names[k], nm, 23); names[k][23] = 0; k++;
    }
    f_closedir(&dir);
  }
  fs_close();
  return k;
}

/* ---------------------------------------------------------- diagnostics */
/* One line, refreshed once a second, for the Settings screen and the
   wrong-standard screen: is codec data arriving, do the reference and signal
   channels carry anything, do the synthesizer and codec answer on I2C, and
   what does the battery ADC read. */
uint32_t sv_diag_vref, sv_diag_bat;
extern int sv_diag_callbacks(void);
extern int sv_diag_measure(void);
extern int32_t acc_ref_s, acc_ref_c, acc_samp_s, acc_samp_c;
extern uint8_t I2C_CheckDevice(uint8_t addr);
static char diag[112];
static char *dput(char *o, const char *t) { while (*t) *o++ = *t++; return o; }
static char *dnum(char *o, int32_t v) { if (v < 0) { *o++ = '-'; v = -v; } return put_u(o, (uint32_t)v); }
static int32_t iabs(int32_t v) { return v < 0 ? -v : v; }
void sv_glue_diag_update(void) {
  static uint32_t t0; static int cb0;
  uint32_t now = HAL_GetTick();
  if (t0 && now - t0 < 1000) return;
  int cb = sv_diag_callbacks();
  int rate = t0 ? (int)((cb - cb0) * 1000 / (int32_t)(now - t0 ? now - t0 : 1)) : 0;
  t0 = now; cb0 = cb;
  if (sweep_enabled) return;                /* only while the sweep is paused (Settings) */
  int got = sv_diag_measure();              /* one S11 block, with a timeout */
  int si = I2C_CheckDevice(0x60) == 0, cd = I2C_CheckDevice(0x18) == 0;
  char *o = diag;
  o = dput(o, "CODEC "); o = dnum(o, rate); o = dput(o, "/S");
  if (!got) o = dput(o, " NO DATA");
  o = dput(o, "  REF ");
  o = dnum(o, iabs(acc_ref_s) + iabs(acc_ref_c)); o = dput(o, "  SIG ");
  o = dnum(o, iabs(acc_samp_s) + iabs(acc_samp_c));
  o = dput(o, "  SI5351 "); o = dput(o, si ? "OK" : "NO");
  o = dput(o, "  AIC "); o = dput(o, cd ? "OK" : "NO");
  o = dput(o, "  ADC "); o = dnum(o, (int32_t)sv_diag_vref); o = dput(o, "/"); o = dnum(o, (int32_t)sv_diag_bat);
  { extern uint16_t lcd_panel; extern uint8_t lcd_no_table;     /* which screen this unit has */
    o = dput(o, "  LCD "); o = dput(o, lcd_panel == 0x77 ? "NT35510" : lcd_panel == 0x68 ? "RM68120" : lcd_panel == 8 ? "HX8369" : "?");
    if (lcd_no_table) o = dput(o, " NO INIT"); }
  *o = 0;
  sv_ui_diag_changed();
}
const char *sv_port_diag(void) { return diag; }
/* The STM32F103's 96-bit unique ID (reference manual RM0008, 30.2). */
const char *sv_port_unit_id(void) {
  static char s[25];
  if (!s[0]) { static const char H[] = "0123456789ABCDEF"; const volatile uint32_t *u = (const volatile uint32_t *)0x1FFFF7E8;
    for (int w = 0; w < 3; w++) for (int b = 0; b < 8; b++) s[w * 8 + b] = H[(u[2 - w] >> (28 - 4 * b)) & 15];
    s[24] = 0; }
  return s;
}
