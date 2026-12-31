# STATIO VNA: alternative firmware for the DeepVNA 101 (HW3.2)
STATIO VNA is free, open source firmware for the DeepVNA 101 handheld antenna
analyzer and vector network analyzer (HW3.2), built on the open NanoVNA-F
firmware. It turns the analyzer into a field instrument: pick a job, read the
answer, move on.

![STATIO VNA on a DeepVNA 101](statio/docs/images/photo-home.jpg)

*STATIO VNA running on a DeepVNA 101, Urban palette.*

![STATIO VNA screens](statio/docs/images/screens.png)

**Version 1.5.0** for the DeepVNA 101, hardware 3.2.

| | |
|---|---|
| Hardware | DeepVNA 101 (HW3.2), STM32F103, Si5351, either display panel |
| Range | 50 kHz to 1350 MHz |
| Points per sweep | 101 or 201 on screen, up to 1001 over USB |
| Languages | English, Español, Deutsch, Français, 中文, 日本語, Italiano, Português |
| Base | NanoVNA-F by BH5HNU, commit `d572917` |
| License | GPL-3.0 |

A special thank you to Leon Huang at DeepElec. His help made STATIO VNA
possible, and he gave his blessing to publish it as open source.

## Install it (how to update the DeepVNA 101 firmware)

STATIO VNA installs exactly the way DeepElec designed the DeepVNA 101 to take
firmware: a file copied to the analyzer's own USB disk. No extra software, no
drivers, no flashing tool, no tricks.

1. Download `update.bin` and `STATIO.LNG` from [Releases](../../releases).
   Check them against `SHA256SUMS.txt` if you like.
2. Keep the factory firmware from deepelec.com. It goes on the same way, so
   it is your way back.
3. Switch the analyzer off and plug it into the computer with USB-C.
4. Hold the knob in and switch it on. It shows up as a disk.
5. Copy `update.bin` to that disk. Copy `STATIO.LNG` too for a language other
   than English.
6. Eject the disk, switch off, switch on.
7. Open Settings. The line at the bottom reads FIRMWARE and the version.

The bench test and how to go back to the factory firmware are in
[statio/docs/FLASH-AND-TEST.md](statio/docs/FLASH-AND-TEST.md).

## Manuals

- [Quick Start Guide](statio/docs/QUICK-START.pdf): one page to print, with every menu
  and key on a map.
- [STATIO VNA User Manual](statio/docs/USER-MANUAL.md): every screen, what you
  should see at each step, and what to do when you see something else.
- [DeepVNA 101 Field Guide](statio/docs/FIELD-GUIDE.md): the common jobs, step by
  step, for the factory firmware and STATIO VNA side by side.

In other languages:

| | User Manual | Field Guide | Quick Start |
|---|---|---|---|
| Español | [open](statio/docs/es/USER-MANUAL.md) | [open](statio/docs/es/FIELD-GUIDE.md) | [PDF](statio/docs/es/QUICK-START.pdf) |
| Deutsch | [open](statio/docs/de/USER-MANUAL.md) | [open](statio/docs/de/FIELD-GUIDE.md) | [PDF](statio/docs/de/QUICK-START.pdf) |
| Français | [open](statio/docs/fr/USER-MANUAL.md) | [open](statio/docs/fr/FIELD-GUIDE.md) | [PDF](statio/docs/fr/QUICK-START.pdf) |
| 中文 | [open](statio/docs/zh/USER-MANUAL.md) | [open](statio/docs/zh/FIELD-GUIDE.md) | [PDF](statio/docs/zh/QUICK-START.pdf) |
| 日本語 | [open](statio/docs/ja/USER-MANUAL.md) | [open](statio/docs/ja/FIELD-GUIDE.md) | [PDF](statio/docs/ja/QUICK-START.pdf) |
| Italiano | [open](statio/docs/it/USER-MANUAL.md) | [open](statio/docs/it/FIELD-GUIDE.md) | [PDF](statio/docs/it/QUICK-START.pdf) |
| Português | [open](statio/docs/pt/USER-MANUAL.md) | [open](statio/docs/pt/FIELD-GUIDE.md) | [PDF](statio/docs/pt/QUICK-START.pdf) |

The English guides are the master copies. The others are translations that have not
yet been checked by native speakers. Corrections are welcome in Issues.

## What it does

- **Antenna Check.** SWR at the dip, the dip frequency, R + jX, 2:1 bandwidth
  and SWR at both band edges. Pass or fail against your SWR limit. SWR,
  return loss, R + jX or Smith chart, plus a TRIM view that
  estimates how much to lengthen or shorten the element to reach a target
  frequency.
- **Cable Test.** Distance to fault, with the worst fault and up to three
  faults marked, or one-way cable loss.
- **Band Scan.** Every band in a group with its best SWR and how much of the
  band is under your limit. Press a band to open it.
- **Analyzer.** S11 and S21 with three markers, log magnitude, SWR, Smith,
  phase and R + jX.
- **Filter Check.** Put a filter between the two ports. It names the type and
  gives the loss, the edges, the width and how well it blocks.
- **Calibrate.** Open, short, load, and an optional thru and isolation step, by
  range, for the sweep on screen, or for a range you type. It checks the part on the port before it keeps it.
- **Log.** Results saved as Touchstone files (S1P, and S2P from Filter Check).

Values are typed on a pop-up keypad with kHz, MHz, mm, cm, m and ft keys, so the
knob is not worn out spinning in a frequency. The knob and touch both work
everywhere.

## Screens

| | |
|---|---|
| ![Home](statio/docs/images/screens/home.png) | ![Antenna Check](statio/docs/images/screens/antenna-check.png) |
| **Home.** Pick a job with the knob or a tap. | **Antenna Check.** SWR at the dip, impedance, bandwidth, pass or fail. |
| ![Smith chart](statio/docs/images/screens/smith.png) | ![Band Scan](statio/docs/images/screens/band-scan.png) |
| **Smith chart** with the band segment and the 2:1 circle. | **Band Scan.** Best SWR and how much of each band is under your limit. |
| ![Cable Test](statio/docs/images/screens/cable-test.png) | ![Analyzer](statio/docs/images/screens/analyzer.png) |
| **Cable Test.** Distance to fault with the three worst faults marked. | **Analyzer.** S11 and S21 with three markers. |
| ![Analyzer at 23 cm](statio/docs/images/screens/analyzer-23cm.png) | ![Keypad](statio/docs/images/screens/keypad.png) |
| **Analyzer, 1200 to 1300 MHz,** on the fifth harmonic. | **Keypad** with unit keys for every typed value. |
| ![Trim, too long](statio/docs/images/screens/trim-too-long.png) | ![Trim, too short](statio/docs/images/screens/trim-too-short.png) |
| **Trim, too long.** How much to cut from each leg of a dipole. | **Trim, too short.** How far to pull out a telescopic whip. |
| ![Calibrate](statio/docs/images/screens/calibrate.png) | ![Settings](statio/docs/images/screens/settings.png) |
| **Calibrate** by range, with a check of each standard. | **Settings,** with the hardware check on the bottom line. |
| ![Filter Check](statio/docs/images/screens/filter-check.png) | |
| **Filter Check.** The type of filter, its loss and its edges. | |

![Analyzer screen on a DeepVNA 101](statio/docs/images/photo-analyzer.jpg)

*The Analyzer on the DeepVNA 101: S11 SWR from 1 to 500 MHz with three
markers. This was a quick look with no calibration loaded (NO CAL on the
status bar), so the trace shows the screen, not a measurement to trust.*

The screens in the table above are drawn by the firmware's own interface code, run in the
desktop simulator in `statio/sim/`, so they match the analyzer pixel for pixel.

## Colors

Eight palettes in Settings, Colors: Field (the default), Desert, Woodland,
Navy, Urban, Daylight, Nebula and Signal (the bright cyan of STATIO's Signal
window style). Settings, Light adds Night (dim red, keeps
your night vision) and Sun (high contrast for glare) over any palette.

![The palettes](statio/docs/images/colors.png)

## Languages

English, Spanish, German, French, Simplified Chinese, Japanese, Italian and
Brazilian Portuguese. English is built in. The other seven come in one file, `STATIO.LNG`, copied to the
analyzer's disk next to `update.bin`; then pick one in Settings, Language.
Band names, cable types, units and the palette names stay as they are.

![Languages](statio/docs/images/languages.png)

## Range

50 kHz to 1350 MHz, with 101 or 201 points per sweep on screen (Settings, Sweep
points). The USB `scan` command takes up to 1001 points. Above 270 MHz the analyzer works on the third
harmonic and above 810 MHz on the fifth, with less signal each step up, so
readings above 810 MHz (33 cm, LoRa 868/915, 23 cm) are noisier. The Analyzer
marks those sweeps 5TH HARMONIC. The factory DeepVNA 101 firmware moves to
the fifth harmonic higher, above 900 MHz (DeepElec confirmed this), so
between 810 and 900 MHz the two read on different harmonics and can differ a
little. The range above 900 MHz is new in 1.3.0 and still being checked
against the factory firmware.

## Building from source

See [statio/docs/BUILD.md](statio/docs/BUILD.md). Installing is covered in
[Install it](#install-it-how-to-update-the-deepvna-101-firmware) above.

## Display panels

The DeepVNA 101 is built with one of two display panels, an NT35510 or an
RM68120. The firmware tells them apart at start and runs the right start-up
for each, so one `update.bin` covers every unit. Settings, Hardware check
shows which panel yours has. The RM68120 start-up was provided by DeepElec
for this project and is published with their written permission.

## Which version is on my analyzer?

Open Settings. The line under the settings reads FIRMWARE, then the version
in large type (STATIO VNA 1.5.0). Over USB, the `version` command answers
`STATIO-VNA-1.5.0`. Versions before 1.4.2 show it only over USB.

## USB commands

The USB console keeps the NanoVNA-F commands (`pause`, `resume`, `cal`,
`save`, `recall`, `data`, `frequencies`, `sweep` and the rest) and adds:

- `scan {start Hz} {stop Hz} [points] [outmask]`, up to 1001 points.
  outmask 1 frequency, 2 S11, 4 S21.
- `info`, `version` and `vbat` (battery in mV).

Programs that drive a NanoVNA with `scan`, such as SIGNUM on STATIO, use the
same commands.

## Source layout

| Path | What it is |
|---|---|
| `statio/` | The STATIO VNA interface, the NanoVNA-F port, the simulator, fonts and docs. See [statio/README.md](statio/README.md). |
| `Usr/`, `Src/`, `Inc/` | The NanoVNA-F firmware, with the changes listed in [statio/docs/BUILD.md](statio/docs/BUILD.md). |
| `Usr/lcd_rm68120.c` | The RM68120 panel start-up, provided by DeepElec. |
| `FreeRTOS-Plus-CLI/` | The USB command shell (new code, GPL-3.0). |
| `gcc/` | The GCC build for the DeepVNA 101 bootloader. |

What changed in each version is in [CHANGELOG.md](CHANGELOG.md).

## Where it comes from

STATIO VNA is built on the NanoVNA-F firmware by BH5HNU (hamelec), which is
the FreeRTOS version of edy555's NanoVNA. Credits and licenses are in
[NOTICE.md](NOTICE.md). The original NanoVNA-F README is kept as
[README-NanoVNA-F.md](README-NanoVNA-F.md).

## Thanks

- edy555 for the NanoVNA, and hugen for the harmonic idea that took it past 300 MHz.
- BH5HNU (hamelec) for NanoVNA-F.
- DeepElec (Leon Huang) for the DeepVNA 101 and the RM68120 start-up.

## License

The firmware is GPL-3.0, the same as NanoVNA-F. See [LICENSE](LICENSE). The
Statio Block font is CC BY-SA 4.0
([statio/tools/LICENSE-StatioBlock.txt](statio/tools/LICENSE-StatioBlock.txt)).
Every third-party part and its license is in [NOTICE.md](NOTICE.md).

Anthony "K4DIA" Pelfanio
