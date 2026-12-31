# Building STATIO VNA

This repository is the NanoVNA-F tree (github.com/flyoob/NanoVNA-F, commit
`d572917`) with the STATIO VNA interface in `statio/` and a GCC build for the
DeepVNA 101 bootloader layout in `gcc/`.

## What you need

- `arm-none-eabi-gcc` (GNU Arm Embedded toolchain) and `make`. The 1.4.7
  release was built with Arm GNU Toolchain 14.2.Rel1 on macOS.
- STM32CubeF1 v1.8.0 from STMicroelectronics
  (github.com/STMicroelectronics/STM32CubeF1, tag `v1.8.0`). The build uses
  its HAL, USB device library, FatFs and FreeRTOS 10.0.1.
- Python 3 with Pillow and fontTools, only if you change the fonts or the
  language file.

## Build

    git clone https://github.com/STMicroelectronics/STM32CubeF1 -b v1.8.0
    make -C gcc CUBE=/path/to/STM32CubeF1

The result is `gcc/build/update.bin`. Flash it as described in
`FLASH-AND-TEST.md`.

| Setting | Value |
|---|---|
| Core | Cortex-M3 instruction set, soft float, `-Os` |
| Load address | 0x08010000 (vector table offset 0x10000), behind the 64 KB bootloader |
| Code limit | 270 KB, so it stops at 0x08053800 |
| Language area | 12 KB at 0x08053800: the chosen language's text, copied from `STATIO.LNG` |
| Save area | config 0x08058000, slots 0 to 4 at 0x08058800 to 0x0805FFFF, slot 5 (this sweep) at 0x08056800 |
| RAM | 64 KB; about 60 KB used, the rest is the interrupt stack |
| UI task stack | 4 KB (was 2 KB) for file saves |

## Display panels

The DeepVNA 101 is built with one of two 800 x 480 panels. At start the
firmware sends 0x3A00 (interface pixel format) and reads it back: 0x77 is the
NT35510, which NanoVNA-F already starts (`nt35510_init_a`); anything else is
the RM68120, started from `lcd_init_rm68120[]` in `Usr/lcd_rm68120.c`. That
sequence was provided by DeepElec for this project.

Stream format for `lcd_run_stream()`: 0xFFFE then a command word, data words
follow; 0xFFFD then a delay in ms; 0xFFFF ends the stream.

Before that, the NanoVNA-F check for an HX8369 (command 0x0A reads 8) is kept.
The DeepVNA 101 does not use that panel. Its stream is empty unless a
`Usr/lcd_panels.c` supplies `lcd_init_hx8369[]` (ignored by git); without one
the NT35510 start-up is tried and Settings, Hardware check shows `NO INIT`.

## What changed in the NanoVNA-F tree

| File | Change |
|---|---|
| `Usr/nt35510.c` | Panel ID at start (above). Window and memory-write commands follow the panel (8-bit on the HX8369). The NanoVNA-F drawing routines go quiet once STATIO starts (`lcd_statio_owns`). |
| `Usr/lcd_rm68120.c` | The RM68120 start-up stream (new file). |
| `Usr/appvna.c` | `app_loop` hands every full sweep to STATIO and services it between sweeps; `sweep()` calls `sv_glue_point()` per point where it called `ui_process()`. Calibration interpolation follows the slot in use (the tree always used slot 0). `scan`, `info`, `version` shell commands; `info` and `version` take the version from `statio/src/sv_version.h`. |
| `gcc/stm32f103xe_app.ld` | Code stops at 0x08053800, leaving the language area free. |
| `Usr/appvna.c` (battery) | ADC results masked to 16 bits (the upper half carries the paired ADC) and the HW3.2 divider: mV = (sum of 100 readings / 10) x 3663 / 4095. Read every 5 s. |
| `Usr/ui.c` | The knob pins go to `sv_knob_exti()`. |
| `Src/main.c` | HW3.2 board outputs the public tree does not set: PB0 high (the codec does not answer on I2C without it), PB1 low, PC5 low. PC7 and PC9 pulled up, both edges; PC8 pulled down, both edges (press reads high). `sv_spi_flash_mode()` for file saves. UI task stack 4 KB. |
| `Usr/flash.c` | Save area kept below 0x08060000; a sixth slot for the Analyzer's own range. |
| `Usr/nanovna.h` | 16 bytes in the config page for STATIO settings. `STOP_MAX` raised from 1 GHz to 1.35 GHz (5 x 270 MHz). |
| `Usr/dsp.c`, `Src/freertos.c`, `Usr/board.c`, `Usr/touch_rtp.c` | GCC fixes: no CMSIS-DSP header, `__weak` spelled for GCC, and the I2C and touch delay loops made volatile (GCC removes an empty loop, which ran I2C with no delay and left the codec unconfigured). |
| `FreeRTOS-Plus-CLI/` | New command shell with the same interface (the FreeRTOS+CLI V1.0.4 files were GPL-2.0 only). |
| `gcc/` | Makefile, startup file and linker script. |

## The STATIO layer (`statio/`)

| Path | What it is |
|---|---|
| `src/sv_gfx.*` | Tile renderer: anti-aliased lines, cut-corner plates, 4-bit text, Smith arcs. No frame buffer, integer math in the hot paths. |
| `src/sv_theme.*` | The STATIO palettes and the night and sun modes, built from six role colors. |
| `src/sv_meas.*` | Analysis: SWR, impedance, dip, 2:1 bandwidth, band edges, trim advice, distance to fault, cable loss. |
| `src/sv_ui.*` | The screens, softkeys, overlays and the calibration wizard. |
| `src/sv_port.h` | Everything the firmware has to provide. |
| `src/sv_fonts.*` | Generated fonts (Statio Block, IBM Plex). Rebuild with `tools/gen_fonts.py`. |
| `port/nanovna_f/` | The port and glue onto NanoVNA-F, and the HW3.2 knob decoder. |
| `src/sv_lang.*` | Languages: string lookup, sentence templates, and the glyphs for characters the built-in fonts lack, read from `STATIO.LNG`. |
| `sim/` | Desktop simulator: runs the same interface code and writes every screen to `sim/out/`. |
| `tools/lang/` | The translations (`strings.tsv`, written by `make_tsv.py`). |
| `tools/gen_lang.py` | Builds `STATIO.LNG`. |

### Try the screens on a desktop

    cd statio/sim && make && mkdir -p out && ./statio-vna-sim

Each screen is written to `out/` as a PPM image. With `STATIO.LNG` in the
folder (or `SV_LNG` pointing at it), `SV_LANG_IDX=1` to `7` runs the same
screens in Spanish, German, French, Chinese, Japanese, Italian or Portuguese.

## Languages

English is in the firmware. The other languages are one file on the
analyzer's disk:

    python3 statio/tools/lang/make_tsv.py     # writes strings.tsv
    python3 statio/tools/gen_lang.py          # writes statio/STATIO.LNG

`gen_lang.py` needs the Noto Sans SC and JP fonts in `statio/tools/cjk/` (see
the README there). `tools/lang_keys.py` lists every English string in the
interface, to check the table against the code.

How it runs on the analyzer:

- At start the firmware finds `STATIO.LNG` on the disk through FatFs and
  checks that the file sits in one piece. After that it reads the file
  straight off the SPI flash, with no file system work per character.
- Picking a language copies that language's part of the file (the strings and
  the character lists, 7 to 9 KB) into the 12 KB language area in internal
  flash, once. A restart in the same language finds it already there.
- Characters the built-in fonts do not have (accented letters, Chinese,
  Japanese) are read from the file when drawn, through a small cache in RAM.
  Each is drawn for each of the interface's fonts, so headings stay headings.
- A string with no translation is shown in English. Without the file, or if
  it is not in one piece, Settings, Language says to copy it and stays on
  English. A file copied onto a disk with room to spare is always in one
  piece.

### Knob

| Pin | Is | Set up as |
|---|---|---|
| PC7 | knob A | pull-up, EXTI both edges |
| PC9 | knob B | pull-up, EXTI both edges |
| PC8 | knob press | pull-down, EXTI both edges, high when pressed |
| PB6 | touch interrupt | pull-up, EXTI falling |

| Knob | Does |
|---|---|
| Turn | Move; on the keypad, move between keys; in the dial, change the value (fast turning steps 10x) |
| Press | Select |
| Hold 0.6 s | Back, cancel |
| Hold 2 s | Home |
| Double press | Run or hold the sweep; keypad to dial; step size in the dial |

## USB shell

The NanoVNA-F commands stay. Added:

- `scan {start Hz} {stop Hz} [points] [outmask]` up to 1001 points, measured
  101 at a time on one grid; outmask 1 frequency, 2 S11, 4 S21 (NanoVNA-H format).
- `info`, `version` (`STATIO-VNA-1.5.0`), `vbat` (battery in mV).
