# STATIO VNA on the analyzer: firmware specification

Rev C, December 2026. Anthony "K4DIA" Pelfanio.

## 1. Target

| | |
|---|---|
| Unit | DeepVNA 101, HW3.2 (DeepElec) |
| Code base | NanoVNA-F by BH5HNU |
| Panel | 4.3 in, 800 x 480 on the parallel bus: NT35510 or RM68120, told apart at start |
| Controls | Knob with press (PC7 / PC9 / PC8), touch (interrupt on PB6) |
| Range | 50 kHz to 1350 MHz on the public NanoVNA-F frequency plan: fundamental to 270 MHz, third harmonic to 810 MHz, fifth harmonic to 1350 MHz (5 x 270 MHz, `STOP_MAX`). S11 and S21 on every point. |

## 2. Screens


| Screen | Contents |
|---|---|
| Home | Six tiles: Antenna, Cable, Band Scan, Analyzer, Calibrate, Filter Check. Keys: Resume, Display (steps through the palettes), Log, Settings. New keys go above Settings, which stays last. |
| Antenna Check | SWR at the dip, grade, dip frequency, R+jX, 2:1 bandwidth, band-edge SWR, trim advice. Plot in SWR, RL, R+jX, Smith or Trim. Pass/fail tag against the SWR limit. Keys: Band, Target, Leg length or Element, View, Limit (Antenna type in the Trim view), Save. |
| Trim view | Too long, too short or good to go; how much to cut or add (dipole: each leg; vertical or wire: at the end; telescopic: push in or pull out); the range of changes that puts the target under the SWR limit; a ruler with the sweep, the band, the window under the limit, the dip and the target. The change is the element length times (1 - dip / target), with the dip placed between sweep points by a parabola through the three lowest points. The window edges are where SWR crosses the limit, and a length L/k moves every frequency up by k, so the target is under the limit for any k from target / upper edge to target / lower edge. |
| Cable Test | Distance to fault (Hann-windowed, band-pass) with the worst fault, length and three faults; or one-way loss 1 to 500 MHz. Keys: Cable, Span, View, Units, Save. |
| Band Scan | Every band in a group (HF, VHF/UHF, service, LoRa): best SWR bar, where, and how much of the band is under the limit. Press a band to open it. |
| Analyzer | S11 (log mag, SWR, Smith, phase, R+jX) or S21, start and stop, three markers. |
| Filter Check | S21 with S11 behind it. Tells a low pass, high pass, band pass or notch from the shape, and gives the least loss, the 3 dB edges, the 20 dB points and the SWR at the marker. Keys: Filter type, Start, Stop, Zoom, Marker, Save (S2P). |
| Calibrate | Range list (HF ALL, VHF/UHF, LoRa/33 cm, 23 cm, this band only, this sweep, a typed custom range), then open, short, load, and optional isolation and thru with a picture of the port. Checks the part before it keeps it; Use anyway overrides. |
| Log | Saved Touchstone results. |
| Settings | Colors, light, units, default cable, knob direction, key beep, sweep points, SWR limit, and a hardware check line (codec, Si5351, battery ADC, display panel). |

Overlays: a keypad for every typed value (digits, then a unit key: kHz or MHz,
mm, cm, m or ft; ENTER for plain numbers; tap or turn and press), the dial editor
for the marker and for fine nudges (double press from the keypad), and the
band list.

## 3. Controls

HW3.2 has a knob and touch, no toggle. The knob is on PC7 (A), PC9 (B) and
PC8 (press), the pins HW3.1 used for its toggle.

| Control | Does |
|---|---|
| Turn | Move through tiles, rows and keys; change a value (fast turning steps 10x) |
| Press | Select |
| Hold 0.6 s | Back, cancel |
| Hold 2 s | Home |
| Double press | Run or hold the sweep; keypad to dial; step size in the dial |
| Touch | Any key, tile or row; BACK, HOME and HOLD on the bottom bar |

## 4. Rendering

There is no frame buffer: 800 x 480 x 2 bytes is 768 KB against 64 KB of RAM.
The screen is painted in 80 x 40 tiles. For each tile the paint routine runs
the whole screen description; every primitive clips itself to the tile and
returns at once when it misses. The finished tile goes to the panel in one
`RAMWR` block. A full screen is 120 tiles.

- Colors: every color comes from six role colors (carbon, graphite, deep
  olive, field olive, sand, light sand) of the chosen palette: Field, Desert,
  Woodland, Navy, Urban, Daylight, Nebula or Signal. Night and Sun replace the six with
  fixed dim red and high-contrast sets. Pass, caution and fail keep their
  meaning in every palette.
- Backdrop: flat carbon.
- Plates: solid fill with an edge, the top-left and bottom-right corners cut
  at 45 degrees; the focused plate takes the sand edge and a lighter fill.
- Lines: anti-aliased by distance to the segment.
- Text: 4-bit anti-aliased glyphs, blended into the tile.
- Blends: RGB565 spread into one 32-bit word, one multiply per pixel, alpha in
  1/32 steps.
- Repaint only what changed: a knob step repaints the old and new focus, a new
  sweep repaints the measurement area. Trace points are worked out on the first
  tile of a frame and reused, as fixed point, on the rest.

## 5. Budget

Cortex-M3, soft float, `-Os`, linked into the public NanoVNA-F tree:

| | Flash | RAM |
|---|---|---|
| Whole image (NanoVNA-F, STATIO, fonts, HAL, USB, FatFs, FreeRTOS) | 215 KB of 270 KB | 59 KB of 64 KB |
| STATIO part (renderer, palettes, analysis, screens, fonts, languages, glue) | about 104 KB | about 14 KB |
| Tile buffer | 0 | reuses `lcd_buffer[3200]` |
| Languages: text of the chosen language | 12 KB area in flash, outside the image | glyph cache 6.2 KB, in the STATIO part |

Timing, counted at 72 MHz: knob step about 25 ms, new sweep on screen about
0.35 s, full screen change about 0.3 s.
Deepest stack use about 1.5 KB painting or finding the language file, 1.3 KB
saving a file; the UI task has 4 KB.

## 6. Calibration

The wizard drives the firmware's own SOLT routine: `cal_begin` sets the sweep
to the range and resets the terms, each step takes a fresh, complete,
uncorrected sweep and judges the part on the port before `cal_collect` keeps
it. The raw reading carries the analyzer's own error terms,
m = e00 + e01 G / (1 - e11 G), so a perfect load reads e00, not zero, and the
open and short sit either side of it. Each part is judged against the ones
already measured, point by point across the sweep: the short is refused only
when it reads the same as the open; the load must sit near the open/short
midpoint, within 0.45 of half their spread, or it is whichever end it leans
to. The first part has nothing to compare with and is taken as given. A thru
needs |S21| over 0.25. A refusal shows the raw reading (size, phase at the
bottom of the range, and the fit) under the message. Finishing calls
`cal_done` and `caldata_save` into slots 0 to 5 (0 HF ALL, 1 VHF/UHF, 2 LoRa,
3 23 cm, 4 this band, 5 this sweep, or a typed range). Each slot
keeps its start and stop, so the interface picks the narrowest saved slot
that covers a sweep and recalls it (on a tie the later slot wins), and the
firmware interpolates inside it.

The calibration tables hold 101 points. A 201 point sweep is taken as two
halves of 101, each with the terms interpolated from the saved slot, and
joined; every second point is the 101 point grid. The large digits of the fonts
are stored run-length packed.

## 7. Touch

The panel is resistive, read over SPI1 (XPT2046 type). It is sampled every
4 ms or so while touched, between sweep points and between screen tiles.
`sv_touch.c` turns the samples into one landing and one lift: 25 ms without
contact ends a tap, and its place is the median of the samples without the last
few. `config.touch_cal` holds the offset and scale; Settings, TOUCH, CALIBRATE sets
them.

## 8. Open items

- Clock stamp on saved calibrations (HW3.2 RTC).
- Above 810 MHz: compare with the factory firmware on known loads and antennas.
