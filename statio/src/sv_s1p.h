/* STATIO VNA firmware: names for saved Touchstone files.
 * A saved result is ANT-<tag>-<nnn>.s1p, or .s2p from Filter Check. The tag (a band or a cable name) is
 * made safe for the file system, and the number is one more than the highest
 * already on the disk, so a save never replaces an earlier one.
 * Copyright (c) 2026 Anthony "K4DIA" Pelfanio.
 */
#ifndef SV_S1P_H
#define SV_S1P_H

/* The number in a saved file's name (ANT-20M-007.s1p gives 7); -1 if the name
   is not one of ours. */
int sv_s1p_number(const char *fname);

/* The name for number k, without the extension: "ANT-" + tag + "-" + 3 digits.
   Characters a FAT name cannot hold, and spaces, become '-'. */
void sv_s1p_name(const char *tag, int k, char *out, int len);

/* Save under the first free number from `first` on. try_save writes the file
   and returns 0, 1 if that name is already taken, or -1 on any other error.
   Returns 0 and the name used, or -1. */
int sv_s1p_save(const char *tag, int first, int (*try_save)(const char *name), char *out, int len);

#endif
