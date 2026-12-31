# STATIO VNA User Manual

English | [Español](es/USER-MANUAL.md) | [Deutsch](de/USER-MANUAL.md) | [Français](fr/USER-MANUAL.md) | [中文](zh/USER-MANUAL.md) | [日本語](ja/USER-MANUAL.md) | [Italiano](it/USER-MANUAL.md) | [Português](pt/USER-MANUAL.md)

For STATIO VNA 1.5.0 on the DeepVNA 101 (hardware 3.2).

> **How many points?** The screen shows 101 points in each sweep, or 201 if you
> choose it in Settings. Over USB, a computer can ask for **up to 1001 points** in
> one sweep with the `scan` command. See section 15.

This manual tells you what to do, what you should see when you do it, and what
it means when you see something else. Work through sections 1 to 5 once. After
that, go to the job you need.

If you are new to analyzers, or you run the factory firmware, read the
companion [DeepVNA 101 Field Guide](FIELD-GUIDE.md) as well. It covers the same
jobs on both firmwares.

The screens in this manual are drawn by the firmware's own interface code,
running in the desktop simulator with example antennas and cables. The layout
matches your analyzer. Your numbers will differ. The blue numbered dots are
added for this manual.

## Contents

1. [Know the analyzer](#1-know-the-analyzer)
2. [Install, check and go back](#2-install-check-and-go-back)
3. [First power on](#3-first-power-on)
4. [Getting around](#4-getting-around)
5. [Calibrate](#5-calibrate)
6. [Antenna Check](#6-antenna-check)
7. [Cable Test](#7-cable-test)
8. [Band Scan](#8-band-scan)
9. [Analyzer](#9-analyzer), [Filter Check](#filter-check)
10. [Save results and get them off](#10-save-results-and-get-them-off)
11. [Settings](#11-settings)
12. [Every message and what to do](#12-every-message-and-what-to-do)
13. [Troubleshooting](#13-troubleshooting)
14. [Known limits in 1.5.0](#14-known-limits-in-150)
15. [Reference](#15-reference)
16. [Quick card](#16-quick-card)

---

## 1. Know the analyzer

![STATIO VNA on a DeepVNA 101](images/photo-home.jpg)

*Hold it like this: ports on the left, knob on the right.*

| Part | What it is for |
|---|---|
| PORT 1 | Sends the test signal and listens for what comes back. Every antenna and cable job uses this port alone. |
| PORT 2 | Listens to what comes through. Only used for S21, in Filter Check and the Analyzer: filters, attenuators, amplifiers with enough attenuation. |
| Knob | Turn, press, hold. It does everything the touch screen does. |
| Touch screen | Tap a tile, a row or a key. Keypad keys answer as soon as you touch them. Everything else answers when you lift your finger. |
| Power switch | On and off. |
| USB-C | Charging, the analyzer's disk (section 2) and the USB console (section 15). |

### Protect the ports

- **Never transmit into the analyzer.** Take the radio off the feedline first.
- **Keep away from other transmitters.** An antenna next to a transmitting
  antenna can put enough power into port 1 to damage it.
- **Bleed off static.** Touch the center conductor of a feedline to its shield
  before you connect it, above all with a long wire or in dry, windy weather.
- **Never connect to an outdoor antenna with a storm near.**
- **Turn the nut, not the part.** SMA connectors wear out when the center pin
  spins. Finger tight is enough.

## 2. Install, check and go back

### Before you start

Download the factory firmware for hardware 3.2 from deepelec.com and keep it.
It is your way back. Charge the battery.

STATIO VNA keeps its settings and calibrations in its own part of the memory.
It does not write over the factory ones.

### Install or update

| Step | Do this | You should see |
|---|---|---|
| 1 | Download `update.bin` and `STATIO.LNG` from [Releases](https://github.com/STATIO-OS/STATIO-VNA/releases). | Two files. You only need `STATIO.LNG` for a language other than English. |
| 2 | Switch the analyzer off. Connect USB-C to the computer. | Nothing on the analyzer screen. |
| 3 | Press and hold the knob, and switch on. | A new disk on the computer. The analyzer shows its loader screen, not the normal start. |
| 4 | Copy `update.bin` to the top level of that disk. If you use a language other than English, copy `STATIO.LNG` too, at every update. | The copy finishes. |
| 5 | Eject the disk on the computer. | The disk goes away. |
| 6 | Switch off, then on. | A dark screen for a moment, the STATIO mark for about 2.5 seconds, then Home. |
| 7 | Turn to SETTINGS and press. | The line at the bottom reads FIRMWARE, STATIO VNA 1.5.0. |

**If no disk appears:** the knob was not held down before the power came on, or
the cable only charges. Try again with another cable.

**If the version line shows the old number:** the copy did not finish before the
power went off. Do it again and wait for the eject.

**If the screen stays dark for more than a few seconds, or shows noise:** go back to the factory firmware.
The loader is a separate program and is not touched by an update.

### Go back to the factory firmware

Do the same steps with the files from the factory package, as its own
instructions say. Your factory settings and calibrations should still be there.
Recalibrate if they are not.

## 3. First power on

This is what you see, in order.

| When | You see | What it means |
|---|---|---|
| First moment | A dark screen | Normal. The screen lights when the start picture is ready. |
| About 2.5 s | The STATIO mark and "DEEPVNA 101 · HW 3.2", all at once | Starting. Press the knob to skip it. |
| Then | Home, with the ANTENNA tile lit | Ready. |
| Top right | An amber dot and CAL 0 OF 4 RANGES | Normal on a new install. Nothing is calibrated yet. |
| Far right | A battery and a percent | Yellow under 20 percent. Red with the word CHARGE under 10 percent. Two dashes mean it has no reading. |

![Home on a new install](images/manual/home-fresh.png)

*Home on a new install. The CALIBRATE tile says No ranges saved.*

Do these three things before anything else:

1. Turn the knob one click. The lit tile should move one place to the right. If
   it moves to the left, open Settings and change KNOB DIRECTION.
2. Open Settings. Pick your units and your colors.
3. Calibrate HF ALL, or the range you use most (section 5).

## 4. Getting around

![Home with callouts](images/manual/callout-home.png)

| Mark | What it is |
|---|---|
| 1 | **Calibration.** On Home and Calibrate it counts the ranges you have saved, out of four. On a measuring screen it names the calibration in use, or says NO CAL. |
| 2 | **The lit tile.** This is where a press goes. |
| 3 | A tile that is not selected. Tap it to open it straight away. |
| 4 | **RESUME.** Opens Antenna Check on the last band you used. |
| 5 | **DISPLAY.** Each press steps to the next palette. From Night or Sun, the first press goes back to normal light. |
| 6 | **LOG.** The names of your saved files (section 10). |
| 7 | **The hint line.** It always says what the knob does right now. |
| 8 | **BACK, HOME and HOLD.** Tap them. HOLD appears only on the measuring screens. |
| 9 | **SETTINGS.** Always the last key (section 11). |

### The knob

| Do this | It does this |
|---|---|
| Turn | Moves the highlight: through the tiles or rows first, then the keys on the right |
| Press | Opens or changes the highlighted item |
| Hold about 1 second, let go | Back, or cancel |
| Hold about 2.5 seconds, let go | Home |
| Double press | Freezes the sweep. Double press again to run it |

The analyzer waits about a third of a second after a press, in case a second
press is coming. A short pause before a key acts is normal. With KEY BEEP on,
you hear one beep when a hold is long enough for Back and a second, lower beep
when it is long enough for Home.

### Freeze the sweep

Double press on Antenna Check, Cable Test or the Analyzer. You see SWEEP HELD,
then an orange HOLD tag at the top. The reading stays put while you write it
down or climb down from the tower. Double press again and you see SWEEP
RUNNING.

**If a reading will not change when you move the antenna, look for the HOLD
tag first.**

The sweep also waits while the keypad, the band list or any other box is open on
the screen. That is normal, and no HOLD tag shows. It starts again when the box
closes.

### Type a number

![The keypad](images/manual/keypad.png)

Any key with a number on it opens this keypad.

1. Read NOW (the value in use) and RANGE (what it will accept) on the left.
2. Type the digits.
3. Press a unit key: **kHz** or **MHz**, or **cm**, **m** or **ft**. That enters
   the value. There is nothing else to press.

ENTER takes the number in the unit printed after NOW. DEL removes one digit and
CLEAR removes them all. CANCEL leaves the old value alone.

If the value is out of range you hear a low beep and see RANGE with the limits.
The keypad stays open so you can correct it.

**To nudge a value instead:** double press while the keypad is open. A small box
opens with the value and its STEP sizes. Turn to change it, double press for the
next step size, press to set it, hold to cancel.

### Pick a band

![The band list](images/manual/band-list.png)

BAND in Antenna Check opens this list. Turn to a band and press, or tap it. The
right side shows CAL or NO CAL for each band, so you can see before you go
outside whether you still need to calibrate.

## 5. Calibrate

Calibration teaches the analyzer what open, short and 50 ohms look like at the
end of your cable. Everything you measure after that starts from that point.
Without it, a reading can be badly wrong and still look believable.

### Which range to choose

| Range | Covers | Use it for |
|---|---|---|
| HF ALL | 1 to 60 MHz | 160 through 6 meters, and CB |
| VHF / UHF | 100 to 500 MHz | 2 m, 1.25 m, 70 cm, air, MURS, marine, GMRS, LoRa 433 |
| LORA / 33CM | 400 to 950 MHz | 33 cm, LoRa 868 and 915 |
| 23CM | 1200 to 1350 MHz | 23 cm |
| THIS BAND ONLY | The band chosen in Antenna Check, plus the margin it sweeps on each side | The tightest antenna reading on one band |
| THIS SWEEP | The Analyzer's own START and STOP | Cable Test, and anything the other ranges do not fit |
| CUSTOM RANGE | A start and stop you type | Any range the others do not fit |

Each saved range is used for every sweep that fits inside it. When more than one
fits, the analyzer picks the narrowest. You do not have to choose.

**THIS BAND ONLY** follows the band chosen in Antenna Check. Pick the band there
first, then calibrate. The row shows the range it will cover: for 20M, 13.830 to
14.520 MHz. Afterward the top of Antenna Check reads CAL 20M. It holds one band
at a time, so doing it on another band replaces the first.

**CUSTOM RANGE** asks for the start, then the stop, then goes straight to the
open. Put the numbers a little outside what you will measure. When it is saved,
NEXT opens the Analyzer on that range. CUSTOM RANGE and THIS SWEEP share one
saved place, so doing one replaces the other.

> **Coming from 1.4.3 or earlier?** A THIS BAND ONLY calibration made with an
> older version stops at the band edges and does not cover the sweep. Do it
> again once. Your other saved ranges are not affected by this change.

> **Updating from 1.4.9 or earlier?** If you calibrated with ADD THRU on YES, do
> that calibration again once. Older versions could show the loss through a
> device up to about 1 dB wrong. Antenna and cable readings are not affected.

### Where to calibrate

Calibrate at the point where the thing you are testing will connect.

- Testing an antenna at its feedpoint through a short jumper: put the open,
  short and load on the **far end of the jumper**.
- Testing the whole system, feedline and antenna together: put them **straight
  on port 1**, or on the end of the short jumper that goes to the feedline.

If the calibration part and the cable will not mate, use the female to female
adapter from the kit, and leave as little changed as you can for the
measurement.

### Step by step

Open CALIBRATE from Home. Leave ADD THRU and ADD ISOLATION on NO unless you will
measure S21 (see below). Then start a range:

- **With the knob:** turn to the range and press.
- **By touch:** tap the range once to highlight it, check that it is the one you
  want, then tap it again to start.

![Choosing a range](images/manual/cal-fresh.png)

| Step | You see | You do | Then you see |
|---|---|---|---|
| 1 | OPEN, ON PORT 1 | Screw on the open. Press. | MEASURING, then a short beep and SHORT |
| 2 | SHORT, ON PORT 1 | Swap to the short. Press. | MEASURING, then a short beep and LOAD |
| 3 | LOAD, ON PORT 1 | Swap to the 50 ohm load. Press. | MEASURING, then a longer beep and a green check |
| 4 | CALIBRATION SAVED, with the range and its limits | Press NEXT for Antenna Check, or ANOTHER for the next range. | The top bar now reads CAL and the range name |

![Asking for the open](images/manual/cal-attach-open.png)

*Step 1. The picture shows the part to put on, and the arrow shows which port. The
three boxes at the bottom show how far along you are.*

![Calibration saved](images/manual/cal-done.png)

*Finished. If you do not see the green check, nothing was saved.*

While it says MEASURING, keep your hands off the cable. A calibration is saved
in the analyzer and is still there after you switch off.

### What the part pictures mean

![What the part pictures mean](images/manual/cal-parts.png)

| Picture | Part |
|---|---|
| Narrow dark cap | OPEN |
| Wide bright cap, as wide as the connector | SHORT |
| Tall dark block with 50 on it | LOAD, 50 ohms |
| Curved cable between the two ports | THRU |

The name is printed beside each picture. The colors change with the palette. The
shapes do not.

| Screen | The picture shows |
|---|---|
| Waiting for you | The part to put on, held above the port with an arrow |
| MEASURING | The part you were asked for |
| WRONG STANDARD, name in red | The part the analyzer thinks is on the port. The one it wants is after EXPECTED. |
| WRONG STANDARD, NOTHING | Bare ports. The thru cable was not found. |

The picture is not a photo of your kit. **Check the marking on the part itself.**

### When it says the range does not match

The analyzer remembers the last sweep you made on a measuring screen. If the
range you choose does not cover it, you are warned:

| You see | When |
|---|---|
| DOES NOT COVER YOUR LAST SWEEP | On the first tap on the range |
| NOT YOUR LAST SWEEP, and the frequencies that are outside it | On step 1, before you attach the open |

![The range does not cover the last sweep](images/manual/cal-warn-step.png)

*20 meters was measured last, and VHF / UHF was chosen. That calibration would
not help on 20 meters.*

It is only a warning. If you are about to measure something else, carry on. If you meant to calibrate
for what you just measured, hold the knob to cancel and choose a range that
covers it. After Cable Test, expect the warning on the standard ranges, and use
THIS SWEEP (section 7).

### When it refuses a part

The analyzer compares each part with the ones before it. If the wrong part is on
the port, it tells you.

![Wrong standard](images/manual/callout-calibrate.png)

| Mark | What it is |
|---|---|
| 1 | A picture of the part it thinks is on the port |
| 2 | WRONG STANDARD in red |
| 3 | What it sees: here, an open |
| 4 | What it wanted, and what to do |
| 5 | The raw reading. Useful if you report a problem. |
| 6 | The step you are on |
| 7 | **MEASURE.** Swap the part, then press this to try again. |
| 8 | **USE ANYWAY.** Keeps the reading as it is. Not offered at the LOAD step when it sees an open or a short. |
| 9 | **REDO.** Goes back one step. |

A refusal almost always means the old part is still on, the part is loose, or
the part is damaged. Tighten it and try again before you choose USE ANYWAY. If
your load is refused every time, suspect the load.

The first part is checked too. A short or a load at the OPEN step is refused. An
open port with nothing on it looks almost the same as the open, so the analyzer
cannot tell you if you forgot to put the open on. **Look before you press.**

Two other messages can appear here:

- **CHECK THE LOAD, NOT 50 OHMS EVERYWHERE.** The load is good over most of the
  range and off near the frequencies shown. Tighten it, or try another load. If
  you choose USE ANYWAY, do not trust readings near those frequencies.
- **WRONG STANDARD IN STEP 1.** The load was on at the OPEN step. Press the knob to
  go back and do that step again.

### Prove it worked

Do this every time. It takes ten seconds.

1. Leave the load on. Press NEXT. In Antenna Check the big number should be very
   close to 1.00, with a yellow FLAT RESPONSE note. For a load, that note is
   correct.
2. Take the load off. The number should go to >10 and a red NO LOAD note should
   appear.

If the load does not read close to 1.00, calibrate again.

### Calibrate for S21

Turn ADD THRU to YES before you pick the range. You get a fourth step, THRU,
CABLE PORT 1 TO PORT 2: connect the two ports with the cables and adapters you
will use for the test. If you have a second 50 ohm load, put it on port 2 during
the LOAD step. If not, leave port 2 empty.

**ADD ISOLATION** is for deep readings, such as how well a filter blocks. It
measures the small signal that leaks from port 1 to port 2 inside the analyzer
and takes it out of every S21 reading. Turning it on turns ADD THRU on too, and
you get one more step, ISOLATION, after LOAD: put a 50 ohm load on each port. If
you have only one, keep it on port 1 and leave port 2 empty. For a quick look at
a filter you can leave it off.

![ISOLATION](images/manual/cal-isolation.png)

*The isolation step, with a load on each port.*

### When to do it again

- You changed the jumper or added an adapter.
- The analyzer moved between a hot car and a cold field.
- The load no longer reads close to 1.00.
- You need a frequency none of your saved ranges cover.

## 6. Antenna Check

Use it to answer one question: is this antenna good on this band?

1. Take the radio off the feedline. Connect the feedline to port 1.
2. Open ANTENNA and pick the BAND.
3. Check that the top bar says CAL, not NO CAL.
4. Read the tag at the top right of the plot, then the big number.

![Antenna Check with callouts](images/manual/callout-antenna.png)

| Mark | What it is | What you want to see |
|---|---|---|
| 1 | The calibration in use | CAL and a range name |
| 2 | **SWR at the dip.** The lowest SWR in the sweep, with a word under it. | GOOD MATCH at 1.5 or less, USABLE to 2.0, HIGH SWR above 2.0 |
| 3 | **DIP.** The frequency of the lowest SWR. | Close to where you operate |
| 4 | **Z.** The impedance at the dip, resistance then reactance. | Near 50 and +j0 |
| 5 | **2:1 BW.** How much spectrum is under 2:1. | Wide enough for the part of the band you use |
| 6 | **EDGES.** SWR at the bottom and top of the band. | Under your limit |
| 7 | Advice for your target frequency | GOOD TO GO |
| 8 | **The verdict,** against your SWR limit | PASS |
| 9 | Your SWR limit, as a red dashed line | The trace under it |
| 10 | The dip on the trace | |
| 11 | T, your target frequency | The dip near this line |
| 12 | The band edges. The band is the shaded part between the two dotted lines. | |
| 13 | The keys | |

### Read the verdict

| Tag | Meaning |
|---|---|
| Green, PASS <= 2.0 | Every point in the band is at or under your limit |
| Yellow, 61% <= 2.0 | Half or more of the band is under your limit |
| Red, 27% <= 2.0 | Less than half of the band is under your limit |
| Red, FAIL <= 2.0 | None of the band is under your limit |

A great dip can still fail. The big number is the best spot in the sweep. The
tag is the whole band. An antenna that reads 1.06 at 14.000 MHz can be over 2.0
at the top of the band.

A 2:1 BW figure that starts with > runs off the edge of the sweep, so the real
figure is larger.

### The four plots

Press VIEW to step through them.

| View | What it shows | What good looks like |
|---|---|---|
| SWR | SWR against frequency. The scale grows by itself when SWR is high. | A valley inside the band, under the red line |
| RL | Return loss in dB. The red dashed line is SWR 2:1. | A deep notch, well under the red line |
| R+JX | Resistance and reactance, from -150 to 150 ohms | At the dip, resistance near 50 and reactance crossing zero |
| SMITH | The Smith chart. The bright part of the trace is your band and the dashed circle is SWR 2:1. | The bright part inside the dashed circle |

| | |
|---|---|
| ![Return loss](images/manual/ant-rl.png) | ![Smith chart](images/manual/ant-smith.png) |
| *RL view. The notch lines up with the dip.* | *SMITH view. The band sits inside the 2:1 circle.* |

### Notes across the plot

| Note | You are looking at | Do this |
|---|---|---|
| NO LOAD, red | Port 1 is open | Check the connector, the feedline and the feedpoint. Normal with nothing connected. |
| SHORT, red | Center and shield are touching | Look for a stray strand in a connector or water in the line. Some antennas are a short at DC by design, but should not read as a short on their own band. |
| FLAT RESPONSE, yellow | Almost the same low SWR everywhere | Normal with a dummy load. With an antenna, suspect a very lossy feedline. |
| NO CAL, yellow | No saved calibration covers this sweep | Calibrate the range that holds this band |
| BAD CAL, red | A reading no antenna can give | Do the calibration again, and check each part as you go |

| | |
|---|---|
| ![No load](images/manual/ant-open.png) | ![Flat response](images/manual/ant-load.png) |
| *Nothing connected.* | *A 50 ohm load. This is the picture you want right after you calibrate.* |

### Adjust the antenna

The last VIEW, TRIM, turns the dip into a length. Set these first:

- **TARGET MHZ:** where you want the lowest SWR. It must be inside the band.
- **LEG LENGTH** or **ELEMENT:** measure the real element, one leg for a dipole.
  The analyzer only starts with an estimate. The advice is worked out from this
  number, so a wrong length gives wrong advice.
- **ANTENNA:** DIPOLE, VERTICAL (or a wire cut at the end) or TELESCOPIC. This
  key replaces LIMIT while you are in this view.

![Trim view with callouts](images/manual/callout-trim.png)

| Mark | What it is |
|---|---|
| 1 | The answer: TOO LONG, TOO SHORT, GOOD TO GO or CHECK SETUP |
| 2 | Where to make the change. For a dipole it is **each** leg. |
| 3 | How much puts the dip on the target |
| 4 | The smallest change that gets the target under your limit |
| 5 | Your target |
| 6 | The green window: where SWR is under your limit now |
| 7 | The dip now |
| 8 | The antenna type |

**Work in small steps.** Make the smaller change it offers, put the antenna back
where it was, measure again, and repeat. You can always cut more. The advice
assumes the frequency follows the length exactly. Loading coils, nearby metal
and height above ground all bend that, so later cuts may move the dip more or
less than the first one did.

If it says the match needs work at the feedpoint, the dip itself is over your
limit. Changing the length moves the dip but will not make it deeper.

The length and target are remembered after power off for the band in use.

## 7. Cable Test

Two jobs: find where a cable is bad, and find how much signal it loses.

### Find a fault

1. Disconnect the far end of the cable from the antenna or radio. Leave it open.
2. Connect the near end to port 1.
3. Open CABLE. Press CABLE until it shows your cable type.
4. Press SPAN and enter a distance a little longer than the cable.
5. Read the plot from left to right.

![Cable Test with callouts](images/manual/callout-cable.png)

*An 18.3 meter RG-58 with a bad joint at 7.4 meters. The far end is open.*

| Mark | What it is |
|---|---|
| 1 | **WORST FAULT.** The distance to the strongest reflection. **With the far end open, this is normally the end of the cable, not a fault.** |
| 2 | How strong it is, as return loss. A **smaller** number is a **bigger** reflection. |
| 3 | The three strongest reflections, nearest first |
| 4 | **RES.** Two faults closer together than this look like one. It is about 1.2 percent of the span. |
| 5 | The connector at the analyzer |
| 6 | The bad joint |
| 7 | The open far end |
| 8 | The 20 dB line. A peak above it deserves a look. |
| 9 | The keys |

What you should see on a **good** cable is one tall peak, at the length of the
cable, and nothing above the yellow line before it.

![A good cable](images/manual/cable-dtf.png)

*A good cable. F2 is the open end. F1 and F3, hugging the big peak at 37 dB, are
a side effect of the math and not faults. Ignore marks tight against a much
taller peak.*

| What you see | What it means |
|---|---|
| One peak at the right length | The cable is good |
| One peak, shorter than the cable | The cable is broken or shorted at that distance |
| A peak part way along, plus the end | A splice, connector, crushed spot or water at that distance |
| A peak right at zero | The connector at the analyzer end |
| The end is at the wrong distance on a cable you know is good | The wrong CABLE type is chosen |
| No end at all | SPAN is shorter than the cable, or something is still connected at the far end |

**Not sure of the cable type?** Measure a known length of the same cable and pick
the type that puts the end in the right place. The type sets the velocity
factor, which turns time into distance.

### Measure loss

1. Leave the far end **open** or put a **short** on it. Nothing else.
2. Press VIEW until it says LOSS.

![Cable loss](images/manual/cable-loss.png)

The big number is the loss one way, near 14.2 MHz. It turns yellow above 1.5 dB
and red above 3 dB. The plot shows the loss from 1 to 500 MHz. A good cable
climbs in a smooth curve.

| What you see | What it means |
|---|---|
| A smooth curve that climbs with frequency | Normal |
| Strong ripple | A connector or splice is reflecting, or the calibration does not cover this sweep |
| Much more loss than the maker's figure | Old, wet or wrong cable |
| A huge loss with a load or antenna on the end | Not a cable reading. The far end must be open or shorted. |

### Calibrate for cable work

The standard ranges do not cover the Cable Test sweeps. Use THIS SWEEP. The one
exception is FAULTS at a very long span: from about 190 meters, HF ALL covers it
on any cable in the list.

1. In the Analyzer, set START to 1 MHz and STOP to 500 MHz.
2. Open CALIBRATE, choose THIS SWEEP, and do open, short and load.

CUSTOM RANGE does the same without a trip to the Analyzer: choose it in CALIBRATE
and type 1 MHz, then 500 MHz.

That covers LOSS, and it covers FAULTS at a span of 25 meters or more on any
cable in the list. For shorter spans the sweep goes higher. Set STOP to at least
the figure here:

| Span | RG-58, RG-213 | RG-316 | RG-8X | LMR-240 | LMR-400 | 1/2 Heliax |
|---|---|---|---|---|---|---|
| 10 m (33 ft) | 830 | 870 | 980 | 1050 | 1070 | 1100 |
| 15 m (49 ft) | 555 | 580 | 655 | 705 | 710 | 735 |
| 25 m (82 ft) | 335 | 350 | 395 | 425 | 430 | 445 |
| 50 m (164 ft) | 170 | 180 | 200 | 215 | 215 | 225 |
| 100 m (328 ft) | 85 | 90 | 100 | 110 | 110 | 115 |

*STOP frequency in MHz.*

**Expect NO CAL here until you do this.** The tag at the top follows the cable
sweep on the screen, and at normal spans no standard range covers it. When THIS
SWEEP covers it, the tag reads CAL THIS SWEEP. If it goes back to NO CAL after
you change SPAN, CABLE or VIEW, the new sweep runs higher than your calibration.
The tag reads CAL CUSTOM RANGE instead when you typed the range, or
when START or STOP in the Analyzer has changed since.

Distance to a fault is still useful with no calibration. Loss is not.

## 8. Band Scan

One look at every band in a group. Good for a multiband antenna, or for an
antenna you know nothing about.

![Band Scan with callouts](images/manual/callout-scan.png)

| Mark | What it is |
|---|---|
| 1 | The band. Press a row to open it in Antenna Check. |
| 2 | A bar for the best SWR. Longer is better. |
| 3 | The best SWR. Green to 1.5, yellow to 2.0, red above. |
| 4 | Where it found it |
| 5 | How much of the band is under your limit |
| 6 | The small upright line on each bar is your limit |
| 7 | The keys: GROUP (HF, VHF/UHF, SERVICE, LORA), RESCAN and LIMIT |

The rows fill in from the top and you hear a beep at the end. RESCAN reads
SCANNING while it works. It scans once and stops, so press RESCAN after you
change something.

**Read both numbers.** The scan looks a little past each band edge. In the
picture, 60M shows its best SWR at 5.471 MHz, which is above the band. The 0%
beside it tells you the band itself is no good.

**The tag at the top.** While it scans, the tag shows the calibration for the band
being measured. When it finishes, it shows a calibration only if one saved range
covers the whole group, such as CAL HF ALL. The VHF/UHF and SERVICE groups are too
wide for any one standard range, so they end on NO CAL even when every band was
calibrated. For one band, press its row and read the tag in Antenna Check.

## 9. Analyzer

The general purpose screen: any start, any stop, three markers.

![Analyzer with callouts](images/manual/callout-analyzer.png)

| Mark | What it is |
|---|---|
| 1 | What is measured, the format, the range and the number of points |
| 2 | In SWR, the dashed line is 2:1 |
| 3 | A marker on the trace |
| 4 | The marker readouts. The frequency is on the right. The one in use is brighter. |
| 5 | **MEASURE.** S11 or S21 |
| 6 | **FORMAT.** LOG MAG, SWR, SMITH, PHASE or R+JX |
| 7 | **START** and **STOP.** After START, the keypad goes straight on to STOP. |
| 8 | **MARKER** picks M1, M2 or M3. **MOVE** moves it. |

### S11: what comes back

| Format | Scale | What good looks like |
|---|---|---|
| LOG MAG | 0 to -40 dB | A deep notch. 0 dB means everything came back. |
| SWR | 1 to 10 | A valley under the dashed line |
| SMITH | The chart, with the marker's impedance, SWR, return loss, reflection and series L or C | The marker near the center |
| PHASE | -180 to 180 degrees | It swings through the dip. A jump from -180 to 180 is the scale wrapping round, not a fault. |
| R+JX | Resistance and reactance, from -150 to 300 ohms. The dotted line is zero. | At the dip, resistance near 50 and reactance crossing zero |

![Smith chart in the Analyzer](images/manual/na-smith.png)

*SMITH. The panel on the right belongs to the marker in use. SERIES L or SERIES C
is the part you would cancel to bring the reactance to zero.*

### S21: what goes through

1. Press MEASURE. You see CONNECT THE DEVICE PORT 1 TO PORT 2.
2. **The range jumps to 100 to 200 MHz.** Set START and STOP again for your
   device.
3. Connect the device between the ports.

![A bandpass filter in S21](images/manual/na-s21.png)

*A 2 meter bandpass filter. M1 finds the highest point by itself: 1.2 dB of loss
at 146 MHz. The noise near -70 dB on both sides is as deep as this example
goes.*

The top of the plot, 0 dB, means nothing is lost. Before you trust a number,
connect the two cables straight together: the trace should lie on 0 dB. If it
does not, calibrate with ADD THRU on YES.

Do not connect an amplifier's output to port 2 without enough attenuation in
between. Going back to S11 sets the range to 1 to 60 MHz.

### Markers

- M1 starts on AUTO and follows the best SWR, or the highest point in S21. M2
  and M3 start at one quarter and three quarters of the sweep.
- To move one: press MARKER to pick it, press MOVE, then turn. The value shows in
  a strip under the plot so the trace stays in view. The trace stands still while
  you turn. Press to set, and the sweep starts again.
- Once moved, a marker stays at that frequency. To put all three back on AUTO,
  press MEASURE twice. That also resets the range.

![Moving a marker](images/manual/na-marker.png)

### Above 810 MHz

A yellow tag reads 5TH HARMONIC. The analyzer is working with a much weaker
signal, so the trace is rougher. Trust the shape, and be careful with small
differences.

START, STOP and the markers go back to their defaults when you switch off.

### Filter Check

It answers one question: what does this filter pass, and what does it block? Open
it from its tile on Home.

1. Calibrate a range that holds the filter, with ADD THRU on YES (section 5).
2. Connect the filter between port 1 and port 2.
3. Set START and STOP wide enough to show the part it passes and the part it
   blocks. It starts at 1 to 60 MHz.
4. Read the name of the filter, then the numbers under it.
5. Press ZOOM to fit the plot around the filter. Press again to go back.

![Filter Check](images/manual/filter-check.png)

*A 2 meter band pass filter. The bright trace is S21, what gets through. The thin
one is S11, what comes back.*

| Reading | What it tells you |
|---|---|
| dB LEAST LOSS | The loss where it passes best. Green to 1 dB, yellow to 3 dB, red above. |
| LOW EDGE, HIGH EDGE, CUTOFF | Where it has lost 3 dB more than its best |
| WIDTH, CENTER | The distance between the two edges, and the middle |
| 20 dB DOWN AT, 20 dB WIDTH | Where it blocks 99 percent of the power |
| AT 2X CUTOFF, AT HALF CUTOFF | How far down it is at twice the cutoff (low pass) or half of it (high pass) |
| DEEPEST AT, DEPTH | For a notch: where it blocks most, and by how much |
| SWR AT MARKER | The match your radio sees. Turn MARKER to read any frequency. |

It works out by itself whether the filter is LOW PASS, HIGH PASS, BAND PASS or
NOTCH. If it picks the wrong one, usually because the sweep shows only part of
the filter, set FILTER TYPE yourself.

SAVE writes an `.s2p` file with S11 and S21. The analyzer measures one direction
only, so S12 and S22 in the file are zeros.

## 10. Save results and get them off

Antenna Check, Cable Test and Filter Check have a SAVE key. The Analyzer does not.

1. Press SAVE. You see SAVED and a name, such as SAVED ANT-20M-004. Cable
   results also start with ANT, then the cable type. Characters a file name
   cannot hold become a dash, so 1/2 HELIAX saves as ANT-1-2-HELI-005.
2. Open LOG from Home to see the names of the saved files. The list shows the
   first nine. It is a list only. Pressing a row does nothing.

![The saved message](images/manual/saved.png)

To copy the files to a computer, use the same steps as an update: switch off,
connect USB-C, hold the knob, switch on. The `.s1p` files are on the disk. They
are standard Touchstone files, which most analyzer and antenna programs open,
and they hold the full sweep: 101 or 201 points of S11.

**Write down what you measured.** The analyzer does not put a date, a time or a
note in the file.

**Copy them off often.** Each new file gets the number after the highest one on
the disk, and a save never replaces a file that is already there. You can delete
any of them in any order.

## 11. Settings

![Settings](images/manual/settings.png)

Press a row to change it. Every change is saved at once.

| Row | Choices | Notes |
|---|---|---|
| LANGUAGE | English, Español, Deutsch, Français, 中文, 日本語, Italiano, Português | All but English need `STATIO.LNG` on the disk |
| COLORS | Field, Desert, Woodland, Navy, Urban, Daylight, Nebula, Signal | Looks only |
| LIGHT | Normal, Night, Sun | Night is dim red and keeps your night vision. Sun is black on white for glare. |
| UNITS | Meters, CM, MM, Feet | Lengths and distances. With MM, Cable Test shows centimeters, since it cannot see finer than that. |
| DEFAULT CABLE | Seven types | The same choice as CABLE in Cable Test |
| KNOB DIRECTION | Normal, Reversed | If the highlight moves the wrong way |
| KEY BEEP | On, Off | |
| SWEEP POINTS | 101, 201 | 201 shows finer detail and each sweep takes twice as long. Band Scan always uses 101. Over USB you can have up to 1001 (section 15). |
| SWR LIMIT | 1.1 to 5.0 | The pass and fail line. The same limit is used on every screen. |

DEFAULTS puts back the colors, light, units, cable, knob, beep, points and limit. It does
not touch your language or your calibrations.

| | |
|---|---|
| ![Night](images/manual/night.png) | ![Sun](images/manual/sun.png) |
| *Night* | *Sun* |

### Touch calibration

Do this if a tap lands beside the key you meant. Open Settings, press TOUCH,
CALIBRATE, and tap the middle of each of the four crosses with a stylus, or with
a fingertip if you have none. A stylus is more exact. Then tap a fifth cross to
check it. If a tap misses, the screen asks for that cross again. Nothing changes
until the last tap lands in the right place. Press the knob to leave without
saving. You can also reach TOUCH, CALIBRATE with the knob if touch is far off.

![Touch calibration](images/manual/touch-calibration.png)

### The panel on the right

| Item | What it is |
|---|---|
| **HARDWARE** | The analyzer this firmware is made for: DeepVNA 101, HW 3.2. It is not read from your unit, so it does not prove which board you have. |
| **UNIT ID** | 24 letters and digits that belong to the processor inside. No two are the same. |

The Unit ID is there so you can tell one analyzer from another when you ask for
help. It is **not** the serial number on the box or the label. The ID in the
picture is made up.

### The two lines at the bottom

**FIRMWARE** is the version you are running.

**HARDWARE CHECK** is a self test that updates about once a second. You want to
see:

| Item | Good |
|---|---|
| CODEC | A number around 1000/S or more, and not NO DATA |
| REF, SIG | Both well above zero |
| SI5351, AIC | OK |
| ADC | Two numbers that are not zero |
| LCD | NT35510 or RM68120. Both are normal. It is the display panel your unit was built with. |

If one is wrong, write the whole line down and include it when you report a
problem.

## 12. Every message and what to do

| Message | Meaning | Do this |
|---|---|---|
| SWEEPING | Waiting for the first sweep | Wait. If it stays, check for the HOLD tag. |
| SWEEP HELD / SWEEP RUNNING | You double pressed | Double press again to change it back |
| NO CAL | No saved calibration covers this sweep | Calibrate a range that holds it |
| DOES NOT COVER YOUR LAST SWEEP / NOT YOUR LAST SWEEP | The range you chose to calibrate does not hold what you last measured | Choose a range that does, or carry on if you will measure something else (section 5) |
| NO LOAD | Port 1 sees an open | Check the connections |
| SHORT | Port 1 sees a short | Check the connectors for a stray strand |
| FLAT RESPONSE | Low SWR everywhere | Normal for a dummy load |
| CHECK SETUP, No usable dip | Open, short, flat, a best SWR over 10, or an impossible reading, so there is nothing to advise on | Check the cable, the feedpoint and the band |
| CUT, ADD, PUSH IN or PULL OUT and a length | The change that puts the dip on your target | See Adjust the antenna in section 6 |
| NO THRU CAL | Filter Check: this range was calibrated without a thru, so the loss is not exact | Calibrate the range with ADD THRU on YES (section 5) |
| NO SIGNAL | Filter Check: nothing gets from port 1 to port 2 | Connect the filter, or widen the sweep to the part it passes |
| NO EDGE | Filter Check: the whole sweep passes about the same | Set START and STOP wider. Normal with only a cable between the ports. |
| BAD CAL, Impossible reading | A reading no antenna can give | Do the calibration again (section 5) |
| WRONG STANDARD, EXPECTED ... | The part on the port does not look right | Swap or tighten it, then MEASURE |
| CHECK THE LOAD, NOT 50 OHMS EVERYWHERE | The load is off in part of the range | Tighten it or try another load (section 5) |
| CALIBRATION CANCELLED | You left before the end | Nothing was saved. Start again. |
| CALIBRATION SAVED | Done | Prove it with the load (section 5) |
| OLDER RANGE, REDO | THIS SWEEP was saved for a range that does not cover the Analyzer now | Normal after you change START or STOP, or switch off and on. The old one still works for sweeps inside it. |
| RANGE and two numbers | The value typed is out of range | Type one inside it |
| CONNECT THE DEVICE PORT 1 TO PORT 2 | You chose S21 | Connect it, then set START and STOP |
| PORT 1 ONLY | You went back to S11 | Nothing |
| ABOVE 810 MHZ: 5TH HARMONIC, LESS SIGNAL | A reminder | Expect a rougher trace |
| SAVED and a name | The file is on the analyzer | Nothing |
| SAVE FAILED | The file was not written | See section 13 |
| COPY STATIO.LNG TO THE UNIT'S DISK | The language file is not there | Copy it as in section 2 |
| DEFAULTS RESTORED | You pressed DEFAULTS | Nothing |

## 13. Troubleshooting

| Problem | Try this, in order |
|---|---|
| The reading does not change | Look for the HOLD tag. Double press. If a keypad or list is open, close it. |
| A tap on a range in Calibrate does not start it | Tap it again. The first tap only highlights it. |
| SWR looks wrong | Look for NO CAL. Then put the load on: it must read close to 1.00. If it does not, calibrate again. |
| SWR changes when you touch or move the cable | Tighten the connectors. If it still moves, the outside of the coax is part of the antenna. Add a choke at the feedpoint and measure again. |
| The dip is nowhere near the band | Try Band Scan, or a wide sweep in the Analyzer, to find where the antenna really is |
| SWR is good but the antenna hears nothing | Loss in a long or wet feedline makes any SWR look better. Measure the loss in Cable Test, or measure at the feedpoint. |
| The reading jumps around | A strong transmitter nearby can get into port 1. Move, or wait for it to stop. |
| Calibration refuses a part | Tighten the part. Check you removed the last one. Use REDO to measure the open again. |
| SAVE FAILED | The disk may be full. Copy the files off and delete them, then save again. |
| The language will not change | Copy `STATIO.LNG` again, eject, and restart |
| Touch lands in the wrong place | Settings, TOUCH, CALIBRATE (section 11). Until then use the knob. It does everything. |
| The knob works backward | Settings, KNOB DIRECTION |
| The battery shows two dashes | It has no reading. The analyzer still works. Restart it. |
| The analyzer will not start after an update | Copy the file again as in section 2, or go back to the factory firmware |

Still stuck? Open an [issue](https://github.com/STATIO-OS/STATIO-VNA/issues).
Include the version, the HARDWARE CHECK line, what you connected, what you did
and what you saw. A photo of the screen helps most.

## 14. Known limits in 1.5.0

| Limit | What to do about it |
|---|---|
| The standard ranges do not cover Cable Test, except at very long spans | Calibrate THIS SWEEP (section 7) |
| The tag at the end of a VHF/UHF or SERVICE scan reads NO CAL | Open the band in Antenna Check and read the tag there |
| THIS BAND ONLY holds one band at a time | Use HF ALL or another full range to cover several |
| The Log shows nine names and no details | Read the files on a computer |
| CUSTOM RANGE and THIS SWEEP share one saved place | The last one you did is the one that is kept |
| 101 or 201 points on screen | Narrow the sweep to see detail, or read up to 1001 points over USB (section 15) |
| Above 810 MHz there is less signal, and readings are still being checked against the factory firmware | Treat them as a guide |
| No date on saved calibrations or files | Keep a note |

## 15. Reference

### SWR in plain numbers

| SWR | Return loss | Power reflected | In practice |
|---|---|---|---|
| 1.0 | Over 40 dB | 0% | A perfect match. Only a load does this. |
| 1.2 | 20.8 dB | 0.8% | Excellent |
| 1.5 | 14.0 dB | 4% | Good. No reason to keep adjusting. |
| 2.0 | 9.5 dB | 11% | Usable. Some radios begin to reduce power near here. |
| 3.0 | 6.0 dB | 25% | Use a tuner or fix the antenna |
| 5.0 | 3.5 dB | 44% | Fix the antenna |
| 10 | 1.7 dB | 67% | Something is wrong |

**Return loss: a bigger number is a better match.** It is how far the reflection
is below the signal sent. At 20 dB very little comes back. At 2 dB most of it does.

### Bands

| Group | Bands |
|---|---|
| HF | 160M 1.8 to 2.0, 80M 3.5 to 4.0, 60M 5.3305 to 5.4065, 40M 7.0 to 7.3, 30M 10.1 to 10.15, 20M 14.0 to 14.35, 17M 18.068 to 18.168, 15M 21.0 to 21.45, 12M 24.89 to 24.99, 10M 28.0 to 29.7, 6M 50 to 54 |
| VHF/UHF | 2M 144 to 148, 1.25M 222 to 225, 70CM 420 to 450, 33CM 902 to 928, 23CM 1240 to 1300 |
| SERVICE | CB 26.965 to 27.405, AIR 118 to 137, MURS 151.82 to 154.6, MARINE 156 to 162.025, GMRS 462.55 to 467.725 |
| LORA | 433.05 to 434.79, 863 to 870, 902 to 928 |

*In MHz. These are measuring ranges, not permission to transmit. Check the rules
where you are.*

### Cable types

> **For reference only.** These are typical values. The true figure comes from the
> cable's manufacturer, for the exact part number printed on the jacket. Cables
> sold under the same type name can differ, RG-8X most of all.

| Type | Velocity factor |
|---|---|
| RG-58, RG-213 | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

The analyzer uses these same values for the CABLE setting. If the maker's figure
is different, the correct distance is the reading x the maker's figure / the
value in this table.

### Limits

| | |
|---|---|
| Frequency | 50 kHz to 1350 MHz |
| Points | 101 or 201 on screen, up to **1001** with the USB `scan` command |
| Cable Test span | 5 to 200 m |
| Element length | 1 cm to 200 m |
| Saved calibrations | Six: four ranges, this band, and this sweep or a custom range |

### USB console

With the analyzer on normally and USB connected, it answers as a serial port.
The commands that are most useful:

| Command | Answer |
|---|---|
| `version` | The firmware version |
| `info` | The unit and its range |
| `vbat` | Battery in millivolts |
| `scan {start Hz} {stop Hz} [points] [outmask]` | One sweep. Add the outmask numbers together: 1 frequency, 2 S11, 4 S21. For all three, use 7. Without an outmask it sweeps but sends no readings. |

For example, `scan 14000000 14350000 101 3` sends 101 lines of frequency and S11
for 20 meters.

For the finest detail, ask for 1001: `scan 14000000 14350000 1001 3`. Any number from
1 to 1001 works, whatever SWEEP POINTS is set to. The analyzer sweeps 101 points at
a time, so 1001 points take about ten times as long as 101.

### Words

| Word | Meaning |
|---|---|
| S11 | The part of the signal that comes back out of port 1 |
| S21 | The part that goes through from port 1 to port 2 |
| SWR | How well the match is. 1 is perfect. |
| Return loss | The same thing in dB. Bigger is better. |
| R, X | Resistance and reactance. Together they are the impedance. +j is inductive, -j is capacitive. |
| Dip | The frequency with the lowest SWR |
| Standard | An open, short or load used to calibrate |
| Thru | A direct connection from port 1 to port 2 |
| Velocity factor | How fast a signal travels in the cable, compared with light |
| Harmonic | A multiple of the signal the analyzer makes. It uses them to reach higher frequencies. |

<div class="card">

## 16. Quick card

**Knob:** turn to move · press to select · hold 1 s back · hold 2.5 s Home ·
double press to freeze

**Every time**

1. Radio off the feedline. Bleed off static.
2. Calibrate at the end of the cable: open, short, load.
3. Prove it: the load reads close to 1.00.
4. Connect and measure. Look for CAL at the top, and no HOLD tag.

| Job | Open | Good looks like |
|---|---|---|
| Is this antenna good? | ANTENNA, pick BAND | Green PASS, dip near the target |
| What is it good on? | BAND SCAN | Long bars, high percent |
| Where is the cable bad? | CABLE, view DTF, far end open | One peak, at the cable's length |
| How much does it lose? | CABLE, view LOSS, far end open | A smooth curve near the maker's figure |
| Does the filter work? | HOME, FILTER CHECK | Near 0 dB where it should pass |

| If you see | Think |
|---|---|
| NO CAL | Calibrate |
| NO LOAD | Not connected, or broken |
| SHORT | Stray strand or water |
| FLAT RESPONSE | Dummy load, or a very lossy line |
| HOLD | Frozen. Double press. |

</div>

---

STATIO VNA is free software under GPL-3.0, built on NanoVNA-F by BH5HNU, with
thanks to Leon Huang at DeepElec. Anthony "K4DIA" Pelfanio.
