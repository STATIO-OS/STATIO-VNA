# STATIO VNA on the DeepVNA 101 (HW3.2): flash, bench test, roll back

STATIO VNA is the NanoVNA-F firmware with the STATIO VNA interface and the
HW3.2 knob built in. It sweeps 50 kHz to 1350 MHz, with 101 or 201 points per sweep
on screen and up to 1001 over USB.
Above 810 MHz it works on the fifth harmonic, with less signal.

## Before flashing

1. Download the factory firmware for HW3.2 from deepelec.com and keep its
   `update.bin` somewhere safe. It is the way back.
2. STATIO VNA keeps its own settings, calibrations and the chosen language
   in flash below the factory firmware's (0x08053800 to 0x0805FFFF), so the
   factory settings and calibrations are left alone. STATIO VNA starts with defaults and no
   calibrations.
3. Charge the battery. A flash that dies halfway is recoverable (the
   bootloader is untouched), but it is a nuisance.

## Flash

1. Unit off. Connect USB-C to the computer.
2. Hold the knob pressed and switch on. The analyzer shows up on the computer
   as a disk.
3. Copy `update.bin` to the root of that disk. For a language other than
   English, copy `STATIO.LNG` there too (it stays on the disk; copy it again
   only when a new one comes out).
   From 1.4.1 a copy from Finder works. On 1.4.0 the file had to sit on the
   disk in one piece; if Settings, Language keeps saying to copy it, delete
   `STATIO.LNG` from the disk and copy it again with nothing else copying.
4. Wait for the copy to finish, eject the disk, switch off, switch on.

The application starts at 0x08010000, above the bootloader.

## First power on

- The STATIO VNA boot screen for about 2.5 s (a press skips it), then Home.
- Check the version: Home, Settings. The line under the settings reads
  FIRMWARE and STATIO VNA 1.5.0 in large type. If it is not there, the copy
  did not take (versions before 1.4.2 have no such line): flash again.
  The NanoVNA-F start screen may show for a moment before it.
- If the screen stays dark or shows noise, switch off and go straight to
  "Roll back" below.

## Bench test

Work down the list; each line is a pass or a fail.

| # | Do | Expect |
|---|---|---|
| 1 | Turn the knob on Home | Focus moves one tile per click. If it runs backward: Settings, Knob direction. |
| 2 | Press | Opens the tile. |
| 3 | Hold about 1 s, let go | Back. |
| 4 | Hold about 2.5 s, let go | Home. |
| 5 | Double press on Antenna Check | Sweep held (HOLD pill), double press again to run. |
| 6 | Tap a softkey and a tile | Touch lands where tapped. If it is off, run Settings, TOUCH, CALIBRATE; the knob does everything. |
| 7 | Antenna Check, 20 m, open port | SWR runs high, "CHECK SETUP" or no usable dip. |
| 8 | 50 ohm load on port 1 | SWR near 1 across the band (before calibration it can be off by a little). |
| 8a | Antenna Check, VIEW to TRIM, a known antenna | Too long or too short matches the dip against the target. ANTENNA steps Dipole, Vertical, Telescopic and the wording follows. Leg length and target are still there after a power cycle. |
| 8b | Calibrate 23CM, then a 23 cm or 33 cm antenna in Antenna Check, then the same antenna on the factory firmware | Dip within a few MHz of the factory reading; trace steady enough to read. Analyzer shows 5TH HARMONIC above 810 MHz. The factory firmware moves to the fifth harmonic only above 900 MHz, so between 810 and 900 MHz small differences are expected. |
| 9 | Calibrate, HF ALL: open, then leave the open on when it asks for the short | Refused: it names the open, with the raw reading under it. Then short. At the load step, leave the short on: refused, names the short. Then the load: accepted. |
| 10 | Back to Antenna Check with the load | NO CAL is gone, CAL HF ALL shows, SWR 1.0x. |
| 11 | Known antenna | Dip and SWR agree with the factory firmware on the same antenna and cable. |
| 12 | Cable Test on a known length of RG-58, far end open | The end lands within the RES shown. F1 to F3 on the plot match the list. |
| 13 | Analyzer, 100 to 200 MHz, S21 through a filter or attenuator | Trace and markers move as expected. |
| 13a | Analyzer, START: tap 1 4 . 2 then MHz, then 1 2 0 then MHz | START takes any value the unit covers and goes straight on to STOP; the sweep runs 14.200 to 120.000. A value out of range is refused with the range shown. Double press switches to the dial for fine nudges. |
| 13b | Calibrate, THIS SWEEP with the Analyzer at 14.2 to 120 MHz: open, short, load | Saved as THIS SWEEP; NEXT goes to the Analyzer, which shows CAL THIS SWEEP. |
| 13c | Calibrate, CUSTOM RANGE: type 100, MHz, then 200, MHz; open, short, load | Goes straight to the open. NEXT opens the Analyzer at 100 to 200 MHz with a CAL tag. |
| 13d | Calibrate, ADD ISOLATION to YES, VHF / UHF: open, short, load, isolation, thru | ADD THRU turns on too. Five steps, then CALIBRATION SAVED. At the isolation step, the thru cable is refused. |
| 13e | Home, FILTER CHECK, a cable between the ports, 100 to 200 MHz | NO EDGE, loss close to 0. No NO THRU CAL tag. |
| 13f | Filter Check, a filter between the ports | Its type, loss and edges agree with its data sheet. SAVE shows a name, and the disk has an .s2p file. |
| 13g | Settings, SWEEP POINTS to 201, then the Analyzer over a calibrated range | The title says 201 PTS. The trace has no step in the middle and agrees with the 101 point trace. |
| 13h | Settings, UNITS through METERS, CM, MM, FEET | Trim lengths and Cable Test follow. Cable Test shows cm when MM is chosen. |
| 14 | Settings, Colors through all eight palettes, then Light: Night, Sun, Normal | Every screen follows. Switch off and on: the choice is kept. |
| 15 | Save Result on Antenna Check | Toast with the file name. Log lists it. If it says it failed, note it: the S1P save uses the SPI flash the public tree uses. |
| 16 | Switch off and on | Settings and the HF ALL calibration are still there. |
| 17 | Battery gauge, top right | Tank and percent within a few seconds of start. Yellow under 20 %, red with CHARGE under 10 %. A dash means no reading: `vbat` on the USB shell shows what the ADC gives. |
| 17a | Settings, Language: press it through Español, Deutsch, Français, 中文, 日本語 and back to English | Every screen follows. The first pick of each takes about half a second. Switch off and on in one of them: it comes back in that language. Without `STATIO.LNG` on the disk it says to copy it and stays on English. |
| 18 | Settings, bottom line HARDWARE CHECK | CODEC around 1000/S or more, REF and SIG well above zero, SI5351 OK, AIC OK, ADC two nonzero numbers, LCD NT35510 or RM68120. Anything at zero or NO points at the part that is not running. |

## USB shell

Same commands as the public NanoVNA-F (`pause`, `resume`, `cal`, `save`,
`recall`, `data`, `frequencies`, `sweep`, ...), plus:

- `scan {start Hz} {stop Hz} [points] [outmask]` up to 1001 points, measured
  101 at a time on one grid. outmask 1 frequency, 2 S11, 4 S21.
- `info`, `version`, and `vbat` (battery in mV).

## Roll back

1. Unit off, USB-C connected.
2. Hold the knob pressed and switch on.
3. Copy the files from the factory HW3.2 firmware folder to the disk, as its
   readme says, eject, power cycle.

The factory settings and calibrations sit in flash STATIO VNA never writes,
so they should still be there. If the factory firmware comes back with
defaults, recalibrate.

## Known limits

- Above 810 MHz the fifth harmonic gives less signal: readings are noisier. Bands above that are
  listed greyed and the 23 cm cal range is marked "above this unit".
- 101 or 201 points per sweep on the screen, up to 1001 over USB.
- Touch starts on the default calibration. Settings, TOUCH, CALIBRATE sets it for one unit.
- No clock stamp on saved calibrations yet ("SAVED" only).
