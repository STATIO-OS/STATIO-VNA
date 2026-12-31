# Changes

## 1.5.0

- Filter Check, a new screen (a tile on Home). Put a filter between the two
  ports: it tells a low pass, high pass, band pass or notch, and gives the least
  loss, the edges, the width, the 20 dB points and the SWR at the marker. SAVE
  writes an S2P file.
- Calibrate: CUSTOM RANGE. Type a start and a stop and go straight to the open.
  It shares its saved place with THIS SWEEP.
- Calibrate: ADD ISOLATION, an optional step with a load on each port, for deep
  S21 readings.
- Units: centimeters and millimeters as well as meters and feet.
- Settings, SWEEP POINTS: 201 points on screen as well as 101. Each sweep takes
  twice as long. Over USB, `scan` gives up to 1001 points, as before.
- S21 with a thru calibration: the loss could read up to about 1 dB wrong,
  depending on the frequency. Fixed. **If you calibrate with ADD THRU, do that
  calibration again after updating.** S11 is not affected.
- Touch: finger taps are caught more reliably. A tap during a repaint is no
  longer lost, a light or flickering press counts as one tap, the position is
  taken while the finger rests and not as it lifts, and a tap on the gap between
  two keys goes to the nearer one. A held keypad key types once.
- Home: Filter Check takes the sixth tile. LOG is now a key on the right, above
  SETTINGS, which stays last.
- BACK and HOME in the bottom right corner now work where they are drawn. On
  screens without a RUN or HOLD key, a tap on HOME did nothing and a tap on BACK
  went Home. The row also takes taps from a little above itself.
- Settings, TOUCH, CALIBRATE: five taps match the touch panel to the screen.
- The calibration messages added in 1.4.9 are now translated.
- About 57 KB of program space is free, up from about 18 KB.
- New STATIO.LNG. Copy it to the analyzer along with update.bin.

## 1.4.9

- Calibrate: the LOAD step can no longer be saved with USE ANYWAY when the
  analyzer sees an open or a short. A wrong load makes every reading wrong.
- Calibrate: the OPEN step is now checked. A short or a load there is caught
  before it is kept, so an open and a short can no longer be swapped unnoticed.
  The check reads the part at 1 and 2 MHz whatever the range.
- Calibrate: a load at the SHORT step is now caught there. If the load was on
  at the OPEN step, the screen says so and REDO goes back to that step. Before,
  either one was accepted and the LOAD step then blamed the wrong part.
- Calibrate: the load is checked in five parts of the range as well as over all
  of it. A load that is good over most of the range and off in one part now
  shows CHECK THE LOAD and names the frequencies.
- Calibrate: the drawing of the part now has its name beside it. While waiting it
  shows the part to put on, and when the thru cable is not found it no longer
  draws one.
- French: the LOAD step reads CHARGE. It read CHARGER, the battery word.
- Antenna Check: a reading no antenna can give (negative resistance) now shows
  BAD CAL, Impossible reading, Redo the calibration.
- Antenna Check: no cut or add advice when the best SWR in the sweep is over
  10 or the reading is impossible. It shows CHECK SETUP instead.
- Analyzer R+jX now draws X (reactance) as well as R, on a -150 to 300 ohm
  scale.
- A DIP or marker label at the top of the chart no longer covers the chart
  title; it moves beside the marker.

## 1.4.8 (internal build, not released)

- Italian and Portuguese now stay selected after the analyzer is switched off
  and on. In 1.4.7 it came back in English.

## 1.4.7

- Languages: the text added in 1.4.5 and 1.4.6 is now translated. That covers
  the Calibrate hint, NOT YOUR LAST SWEEP and the line under it, the HARDWARE
  and UNIT ID panel and its note, FIRMWARE, THIS BAND ONLY and DOES NOT COVER
  YOUR LAST SWEEP.
- Two new languages: Italiano and Português (Brazilian). Pick them in
  Settings, Language.
- Chinese and Japanese: GOOD TO GO now reads 天线合格 and アンテナ良好, which
  say the antenna passed. The old wording could be read as permission to
  transmit.
- New STATIO.LNG. Copy it to the analyzer along with update.bin.
- The translations are machine made and have not been checked by native
  speakers. Corrections are welcome.

## 1.4.6

- Start-up: the stock NanoVNA-F screen no longer flashes before STATIO VNA.
  The screen stays dark until the STATIO start screen is drawn, then appears
  whole instead of drawing from the top down.
- Settings shows the hardware this firmware is built for (DeepVNA 101,
  HW 3.2) and a Unit ID read from the processor, for support. The Unit ID is
  the chip's own ID, not the serial number on the box or the label.

## 1.4.5

- The sweep stops while the keypad or any other pop-up is open, and starts
  again when it closes. Taps no longer wait behind the sweep or get lost.
- Keypad keys act the moment your finger lands, not when it lifts.
- Calibrate: the first tap on a range only picks it. Tap it again, or press
  the knob, to start. The knob still turns to choose and presses to start.
- Calibrate warns when the chosen range leaves out the range you last
  measured, on the list and on the first step: NOT YOUR LAST SWEEP.

## 1.4.4

- THIS BAND ONLY now works. It calibrated the band's own edges, but Antenna
  Check sweeps a little past them, so the calibration never applied. It now
  covers the same range Antenna Check sweeps, and the Calibrate list shows
  that range. A band calibration saved with an earlier version does not
  apply: do it again.
- The CAL tag on Cable Test and Band Scan names the calibration the sweep on
  screen really gets. It used to name the one for the band picked in Antenna
  Check. Cable Test sweeps a wide range, so it often reads NO CAL now, which is
  what it was really getting. Band Scan names the range of the band being
  scanned, and when the scan is done, the one that covers the whole group.
- Saving a result on Cable Test with 1/2 HELIAX failed: the slash in the name
  is not allowed in a file name. Characters a file name cannot hold become a
  dash (ANT-1-2-HELI-001).
- A saved result never replaces an earlier one. Numbers continue from the
  highest on the disk, even with more than 16 files or after switching off,
  and a name already in use is skipped.
- The Log list shows the full file names.

## 1.4.3

- Analyzer: moving a marker by hand opens a low strip over the marker
  readouts instead of a box over the plot, so the whole trace, dips
  included, stays in view and at full brightness while you turn the knob.
  Same type sizes as before.
- A new palette, Signal: the bright cyan of STATIO's Signal window style,
  with its own lime, amber and red for pass, caution and fail.
- First release on GitHub.

## 1.4.2

- Settings shows the firmware version in large type on its own line,
  FIRMWARE ... STATIO VNA 1.4.2, above the hardware check. The version is
  kept in one place (`statio/src/sv_version.h`), which the USB `info` and
  `version` commands also use.
- DeepElec gave written permission to publish their RM68120 start-up with
  the firmware (see NOTICE.md).

## 1.4.1

- Languages work after a copy from a Mac. `STATIO.LNG` was only read when it
  sat on the disk in one piece, and a Finder copy can store it in pieces;
  the analyzer then kept saying to copy the file. It is now read in up to
  16 pieces.
- Builds with current GCC (14) without relaxing any warning.

## 1.4.0

- Languages: Spanish, German, French, Simplified Chinese and Japanese, with
  English built in. The five come in one file, `STATIO.LNG`, copied to the
  analyzer's disk. Settings, Language picks one; the choice is kept.
- Accented capitals drawn in the Statio Block headings; Chinese and Japanese
  from Noto Sans SC and JP (SIL OFL 1.1).
- Settings has a new first row, Language.
- Code now stops at 0x08053800; the 12 KB above it holds the chosen
  language.
- The USB `info` command reports 1.4.0 and the 50 kHz to 1350 MHz range
  (it still said 1.3.1 and 900 MHz).

## 1.3.1

- New command shell for the USB console, in place of FreeRTOS+CLI V1.0.4,
  whose GPL-2.0-only license does not combine with GPL-3.0. Same commands,
  same output.
- Antenna Check shows the same refined dip frequency in the readout as in the
  TRIM view.

## 1.3.0

- Top end raised from 900 MHz to 1350 MHz, using the fifth-harmonic plan
  already in NanoVNA-F. 33 cm, LoRa 868 and 915 and 23 cm are open in
  Antenna Check, Band Scan and Calibrate. Being checked against the factory
  firmware.
- The Analyzer tags sweeps above 810 MHz 5TH HARMONIC; picking a band above
  810 MHz says so.

## 1.2.2

- Calibrate: THIS SWEEP no longer reads OLDER RANGE, REDO right after a
  calibration when the Analyzer's range is the same as another saved range.
  On a tie, the more specific calibration (this band, this sweep) is used.
- Calibrate: a saved range reads SAVED (it read SAVED SAVED).

## 1.2.1

- Both DeepVNA 101 display panels start from this repository: the NT35510
  and the RM68120. The RM68120 start-up was provided by DeepElec. One build
  now covers every unit.
- Settings, Hardware check names the panel: NT35510 or RM68120.

## 1.2.0

- TRIM view on Antenna Check: too long or too short, how much to cut or add,
  and the range of cuts that puts the target under the SWR limit, with a
  ruler from the dip to the target.
- Antenna type for the trim wording: dipole (each leg), vertical or wire (at
  the end), telescopic (push in or pull out).
- The dip is placed between sweep points for a finer trim figure.
- The element length and target of the band in use are kept after power off.

## 1.1.2

- Settings, Hardware check shows which display panel the unit has (LCD 77,
  08 or 0B).
- The firmware builds without `Usr/lcd_panels.c` and falls back to the public
  NT35510 start-up.

## 1.1.1

- The STATIO palettes: Field, Desert, Woodland, Navy, Urban, Daylight and
  Nebula, chosen in Settings, Colors.
- Settings, Light: Normal, Night and Sun over any palette.
- DISPLAY on Home steps through the palettes.

## 1.1.0

- The STATIO look: plates with cut corners, the STATIO signal mark, the
  Field palette.

## 1.0.9 and earlier

- Calibrate for the sweep on screen (THIS SWEEP), from the Analyzer's own
  start and stop.
- Pop-up keypad for every typed value, with kHz, MHz, cm, m and ft keys.
  START takes any frequency the unit covers and goes straight on to STOP.
- Smith chart drawn to the screen's proportions, with a marker readout.
- Battery gauge: tank and percent, yellow under 20 %, red with CHARGE under
  10 %.
- Calibration checks the part on the port against the analyzer's own error
  model before it keeps it.
- Codec start-up fixed for GCC builds (I2C delay loops kept by the compiler).
- HW3.2 knob, panel detection and board outputs.
