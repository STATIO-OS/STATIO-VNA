# STATIO VNA

A new interface for the DeepVNA 101 handheld vector network analyzer (HW3.2),
built on the open NanoVNA-F firmware. It turns the analyzer into a field
instrument: pick a job, read the answer, move on.

![STATIO VNA screens](statio/docs/images/screens.png)

## What it does

- **Antenna Check.** SWR at the dip, the dip frequency, R + jX, 2:1 bandwidth
  and SWR at both band edges. Pass or fail against your SWR limit. SWR,
  return loss, R + jX or Smith chart.
- **Trim.** Set the target frequency and the length of the element (one leg
  of a dipole). The TRIM view says whether the antenna is too long or too
  short and how much to cut or add: from each leg of a dipole, at the end of a
  vertical or wire, or how far to push in or pull out a telescopic whip. It
  also gives the range of cuts that puts the target under your SWR limit, so
  the first cut can be the safe one.
- **Cable Test.** Distance to fault, with the worst fault and up to three
  faults marked, or one-way cable loss.
- **Band Scan.** Every band in a group with its best SWR and how much of the
  band is under your limit. Press a band to open it.
- **Analyzer.** S11 and S21 with three markers, log magnitude, SWR, Smith,
  phase and R + jX.
- **Calibrate.** Open, short, load and an optional thru, by range or for the
  sweep on screen. It checks the part on the port before it keeps it.
- **Log.** Results saved as Touchstone (S1P) files.

Values are typed on a pop-up keypad with kHz, MHz, cm, m and ft keys, so the
knob is not worn out spinning in a frequency. The knob and touch both work
everywhere.

![Trim](statio/docs/images/trim.png)

## Colors

Seven palettes in Settings, Colors: Field (the default), Desert, Woodland,
Navy, Urban, Daylight and Nebula. Settings, Light adds Night (dim red, keeps
your night vision) and Sun (high contrast for glare) over any palette.

![The palettes](statio/docs/images/colors.png)

## Languages

English, Spanish, German, French, Simplified Chinese and Japanese. English is
built in. The other five come in one file, `STATIO.LNG`, copied to the
analyzer's disk next to `update.bin`; then pick one in Settings, Language.
Band names, cable types, units and the palette names stay as they are.

![Languages](statio/docs/images/languages.png)

## Range

50 kHz to 1350 MHz, 101 points per sweep on screen. The USB `scan` command
takes up to 1001 points. Above 270 MHz the analyzer works on the third
harmonic and above 810 MHz on the fifth, with less signal each step up, so
readings above 810 MHz (33 cm, LoRa 868/915, 23 cm) are noisier. The Analyzer
marks those sweeps 5TH HARMONIC. The range above 900 MHz is new in 1.3.0 and
still being checked against the factory firmware.

## Getting it on the analyzer

Flashing, the bench test and how to go back to the factory firmware are in
[statio/docs/FLASH-AND-TEST.md](statio/docs/FLASH-AND-TEST.md). Building from
source is in [statio/docs/BUILD.md](statio/docs/BUILD.md).

### Screens

The DeepVNA 101 is built with one of two display panels, an NT35510 or an
RM68120. The firmware tells them apart at start and runs the right start-up
for each, so one `update.bin` covers every unit. Settings, Hardware check
shows which panel yours has. The RM68120 start-up was provided by DeepElec
for this project.

## Where it comes from

STATIO VNA is built on the NanoVNA-F firmware by BH5HNU (hamelec), which is
the FreeRTOS version of edy555's NanoVNA. Credits and licenses are in
[NOTICE.md](NOTICE.md). The original NanoVNA-F README is kept as
[README-NanoVNA-F.md](README-NanoVNA-F.md).

## License

GPL-3.0, the same as NanoVNA-F. See [LICENSE](LICENSE).

Anthony "K4DIA" Pelfanio
