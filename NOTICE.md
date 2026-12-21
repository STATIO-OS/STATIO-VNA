# Credits and licenses

STATIO VNA stands on other people's work. Credit where it is due:

| Work | By | License |
|---|---|---|
| NanoVNA, the original design and firmware | edy555, [ttrftech/NanoVNA](https://github.com/ttrftech/NanoVNA) | GPL-3.0 |
| NanoVNA-H, the Si5351 harmonics idea NanoVNA-F builds on | hugen79, [hugen79/NanoVNA-H](https://github.com/hugen79/NanoVNA-H) | GPL-3.0 |
| NanoVNA-F, the FreeRTOS firmware this repository is built on | BH5HNU (huanglong, hamelec), [flyoob/NanoVNA-F](https://github.com/flyoob/NanoVNA-F) | GPL-3.0 |
| DeepVNA 101 hardware | DeepElec, Hangzhou Minghong Electronic Technology Co., Ltd. | Hardware, not part of this repository |
| RM68120 display start-up (`Usr/lcd_rm68120.c`) | DeepElec (Leon Huang, hamelec), provided for this project in December 2026 | Released under GPL-3.0 with DeepElec's written permission (below) |
| Neep bitmap fonts (`Usr/Fontneep-*.c`), from NanoVNA-F | Jim Knoble, with glyphs from public-domain misc-fixed and GNU Unifont | GPL-2.0-or-later |
| STM32F1 HAL, USB device library, startup and system files | STMicroelectronics | BSD-3-Clause and ST's license terms in each file |
| FreeRTOS kernel (from STM32CubeF1) | Amazon / Real Time Engineers Ltd. | MIT |
| FatFs | ChaN | FatFs license (BSD-style) |
| IBM Plex Mono and IBM Plex Sans Condensed | IBM | SIL Open Font License 1.1, `statio/tools/OFL.txt` |
| Noto Sans SC and Noto Sans JP, drawn into the Chinese and Japanese characters of `STATIO.LNG` | Adobe, published by Google as part of Noto | SIL Open Font License 1.1, `statio/tools/cjk/OFL.txt` |
| STATIO VNA interface (`statio/`), the command shell (`FreeRTOS-Plus-CLI/`) and the changes to the NanoVNA-F tree | Anthony "K4DIA" Pelfanio | GPL-3.0 |
| Statio Block typeface (`statio/tools/StatioBlock-Regular.ttf`) | Anthony "K4DIA" Pelfanio | CC BY-SA 4.0, `statio/tools/LICENSE-StatioBlock.txt` |

## Permission from DeepElec

DeepElec gave written permission to publish STATIO VNA and their RM68120
start-up code as open source. Leon Huang of DeepElec wrote to Anthony
Pelfanio on 20 December 2026 (22:02 US Eastern), in reply to "DeepVNA 101
check in":

> Q1: Yes, you may make the STATIO VNA and our start-up code fully
> open-source; we are in complete agreement with this.

The same message confirmed that the DeepVNA 101 works on the fifth harmonic
above 900 MHz, like other NanoVNA designs, and that DeepElec had no
corrections to STATIO VNA. Anthony Pelfanio keeps the original email.

## Not part of the build

NanoVNA-F also carries `Lib/` (a prebuilt Arm CMSIS-DSP library), `MDK-ARM/`
(its Keil project), `Img/` and its schematic. The GCC build in `gcc/` uses none
of them, so they are removed from the current tree. They remain in this
repository's history, which starts with the NanoVNA-F history from
[flyoob/NanoVNA-F](https://github.com/flyoob/NanoVNA-F) up to commit `d572917`.

The firmware holds the Statio Block letters in `statio/src/sv_fonts.c`; the
font file is needed only to regenerate them with `statio/tools/gen_fonts.py`.

The command shell in `FreeRTOS-Plus-CLI/` replaces FreeRTOS+CLI V1.0.4, which
is GPL-2.0 only and cannot be combined with GPL-3.0 code. See the README in
that folder.

## What changed from NanoVNA-F

Every change to the NanoVNA-F tree is listed in
[statio/docs/BUILD.md](statio/docs/BUILD.md), and the full history is in this
repository's commits on top of NanoVNA-F commit `d572917`.

## Names

DeepVNA, DeepElec and NanoVNA-F are the names of their owners' products.
STATIO VNA is an independent project. It is not made, endorsed or supported by
DeepElec or BH5HNU. Please send questions about STATIO VNA here, not to them.
