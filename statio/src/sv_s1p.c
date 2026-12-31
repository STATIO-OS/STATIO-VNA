/* STATIO VNA firmware: names for saved Touchstone files. See sv_s1p.h.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#include <string.h>
#include "sv_s1p.h"

int sv_s1p_number(const char *f) {
  int n = (int)strlen(f);
  if (n < 9 || strncmp(f, "ANT-", 4) != 0) return -1;
  if (f[n - 4] != '.' || (f[n - 3] != 's' && f[n - 3] != 'S') || (f[n - 2] != '1' && f[n - 2] != '2') || (f[n - 1] != 'p' && f[n - 1] != 'P')) return -1;
  const char *d = f + n - 7;
  if (d[-1] != '-') return -1;
  for (int i = 0; i < 3; i++) if (d[i] < '0' || d[i] > '9') return -1;
  return (d[0] - '0') * 100 + (d[1] - '0') * 10 + (d[2] - '0');
}

void sv_s1p_name(const char *tag, int k, char *out, int len) {
  char nm[24] = "ANT-";
  int o = 4;
  for (int i = 0; tag[i] && i < 8; i++) {
    char c = tag[i];
    int ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '.';
    nm[o++] = ok ? c : '-';
  }
  nm[o++] = '-';
  nm[o++] = (char)('0' + k / 100 % 10); nm[o++] = (char)('0' + k / 10 % 10); nm[o++] = (char)('0' + k % 10);
  nm[o] = 0;
  strncpy(out, nm, (size_t)len - 1); out[len - 1] = 0;
}

int sv_s1p_save(const char *tag, int first, int (*try_save)(const char *), char *out, int len) {
  if (first < 1) first = 1;
  for (int k = first; k <= 999; k++) {
    char nm[24]; sv_s1p_name(tag, k, nm, sizeof nm);
    int r = try_save(nm);
    if (r == 0) { strncpy(out, nm, (size_t)len - 1); out[len - 1] = 0; return 0; }
    if (r < 0) return -1;
  }
  return -1;                                   /* all 999 numbers taken */
}
