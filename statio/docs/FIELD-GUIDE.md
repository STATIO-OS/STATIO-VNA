# DeepVNA 101 Field Guide

English | [Español](es/FIELD-GUIDE.md) | [Deutsch](de/FIELD-GUIDE.md) | [Français](fr/FIELD-GUIDE.md) | [中文](zh/FIELD-GUIDE.md) | [日本語](ja/FIELD-GUIDE.md) | [Italiano](it/FIELD-GUIDE.md) | [Português](pt/FIELD-GUIDE.md)

What you should see, when you should see it, and what it means when you don't.

This guide is for anyone with a DeepVNA 101, on the **factory firmware** or on
**STATIO VNA**. The measurements are the same. Only the buttons differ, so each
job shows both.

**About the factory steps.** The menu names come from DeepElec's own manual and
from the published NanoVNA-F source that the DeepVNA 101 grew from. Factory
versions differ, so yours may word an item differently or keep it in another
menu. If something here does not match your screen, follow DeepElec's manual for
the button and this guide for the result.

STATIO VNA has its own full [User Manual](USER-MANUAL.md).

## Contents

1. [Which firmware do I have?](#1-which-firmware-do-i-have)
2. [The four pictures to know](#2-the-four-pictures-to-know)
3. [Find your way on the factory firmware](#3-find-your-way-on-the-factory-firmware)
4. [Before every measurement](#4-before-every-measurement)
5. [Calibrate and prove it](#5-calibrate-and-prove-it)
6. [Job: check an antenna](#6-job-check-an-antenna)
7. [Job: adjust an antenna](#7-job-adjust-an-antenna)
8. [Job: test a coax cable](#8-job-test-a-coax-cable)
9. [Job: test a dummy load](#9-job-test-a-dummy-load)
10. [Job: test a filter](#10-job-test-a-filter)
11. [When it looks wrong](#11-when-it-looks-wrong)
12. [Antenna record](#12-antenna-record)
13. [Pocket card](#13-pocket-card)

---

## 1. Which firmware do I have?

Switch it on and look at the first screen after the start.

| You see | You have |
|---|---|
| A graph with several traces, straight away | Factory firmware |
| Six large tiles: Antenna, Cable, Band Scan, Analyzer, Calibrate, Filter Check | STATIO VNA |

Both install the same way and you can switch between them. Neither one is needed
to follow this guide.

## 2. The four pictures to know

Learn these four and you can tell at a glance whether a reading makes sense. They
are true on any analyzer.

![Open, short, load and antenna](images/manual/known-pictures.png)

| Connected to port 1 | SWR | Return loss (LOGMAG) | Smith chart |
|---|---|---|---|
| **Nothing, or an open** | Off the top | Flat at 0 dB | A dot at the far **right** |
| **A short** | Off the top | Flat at 0 dB | A dot at the far **left** |
| **A 50 ohm load** | Flat, very close to 1 | Flat, far down, often -35 dB or lower | A dot in the **center** |
| **An antenna** | A valley | A notch | A curve that passes near the center |

Two things follow from this:

- **An open and a short look the same on an SWR plot.** Only the Smith chart, or
  the words on the STATIO screen, tell them apart.
- **With a length of cable in between, the open and short dots smear into an arc**
  around the outer edge. That is the cable, and it is normal.

## 3. Find your way on the factory firmware

### Open the menu

Press the knob, or tap the right side of the graph. Turn the knob to move
through the menu and press to choose, or tap the item. BACK goes up one level.

### What is where

| To do this | Look in | Items |
|---|---|---|
| Set the frequencies | STIMULUS | START, STOP, CENTER, SPAN |
| Freeze the sweep | STIMULUS | PAUSE SWEEP |
| Choose what a trace shows | DISPLAY, FORMAT | LOGMAG, PHASE, DELAY, SMITH, SWR, and more |
| Choose S11 or S21 for a trace | DISPLAY, CHANNEL | S11 REFLECT, S21 THROUGH |
| Turn traces on and off | DISPLAY, TRACE | TRACE 0 to TRACE 3 |
| Change the vertical scale | DISPLAY, SCALE | SCALE/DIV, REFERENCE POSITION |
| Turn markers on and off | MARKER | SELECT MARKER, 1 to 4 |
| Zoom to a marker | MARKER | START, STOP, CENTER, SPAN, each with an arrow |
| Calibrate | CAL | CALIBRATE, RESET, CORRECTION |
| Store and load a calibration | RECALL/SAVE, or inside CAL | SAVE 0 to 4, RECALL 0 to 4 |
| Correct the touch screen, change language | DISPLAY or CONFIG | TOUCH CAL, LANGSET |

FORMAT, SCALE and CHANNEL change the **active trace** only. In DeepElec's
manual, the active trace is the one whose name has a colored background. If the
wrong line changes, pick the trace first.

### The letters on the left edge

These small letters are the only sign that a calibration is in use.

| Letters | Meaning |
|---|---|
| **C0** to **C4** | The calibration from that slot is in use, on the range it was made for |
| **c0** to **c4**, small c | The slot is in use, but you changed the range. The values between points are estimated. |
| **C\*** | A calibration is in use but is changed or not saved yet |
| **D R S T X** | The corrections being applied. D, R and S come from open, short and load. T comes from the thru and X from isolation. |
| **Nothing** | No calibration. Do not trust the numbers. |

STATIO VNA shows the same thing in words at the top: CAL and the range name, or
NO CAL.

### A clean screen for antenna work

The factory start screen shows more than you need for an antenna. To simplify
it:

1. DISPLAY, TRACE: turn off all but one trace.
2. DISPLAY, CHANNEL: S11 REFLECT.
3. DISPLAY, FORMAT: SWR.

**You should see** one line. With nothing connected it sits at the top of the
screen.

## 4. Before every measurement

| Check | Why |
|---|---|
| The radio is off the feedline | Transmitting into the analyzer destroys it |
| You touched the feedline's center pin to its shield | Static can damage port 1 |
| No storm is near | Never connect to an outdoor antenna then |
| The connectors are finger tight. Turn the nut, not the part. | Loose connectors are the most common cause of strange readings |
| The battery has charge | |
| You know the frequency range you need | You calibrate for that range |

## 5. Calibrate and prove it

**Set the frequency range first, then calibrate.** Calibrate at the point where
the antenna or cable will connect: at the end of your jumper if you use one.

| Step | Factory firmware | STATIO VNA | What you should see |
|---|---|---|---|
| Choose the range | STIMULUS, START and STOP | CALIBRATE, pick a range | |
| Clear the old one | CAL, RESET | Not needed | Factory: the letters on the left go away |
| Start | CAL, CALIBRATE | Press the range, or tap it twice | STATIO warns you if the range does not cover your last sweep |
| Open on port 1 | Wait 3 seconds. OPEN. | Press | Factory: the highlight moves to the next item. STATIO: it asks for the next part. |
| Short on port 1 | Wait 3 seconds. SHORT. | Press | The same |
| Load on port 1 | Wait 3 seconds. LOAD. | Press | The same. STATIO finishes here with a green check. |
| Isolation, only for S21 | Load on port 1 and on port 2, or port 2 empty. ISOLN. | ADD ISOLATION set to YES before you start | |
| Thru, only for S21 | Cable from port 1 to port 2. THRU. | ADD THRU set to YES before you start | |
| Save | DONE, then SAVE 0 to 4 | Automatic | Factory: letters appear on the left, such as C0 D R S |

The factory firmware takes whatever is on the port, even the wrong part, and
gives no warning. STATIO VNA checks the short and the load. **Neither one can
check the open for you.**

### Prove it, every time

| Do this | You should see | If not |
|---|---|---|
| Leave the load on | SWR very close to 1.00. The Smith dot is in the center. | Calibrate again |
| Take the load off | SWR off the top. The dot jumps to the right. | Calibrate again |
| Put the short on | SWR off the top. The dot jumps to the left. | Calibrate again |

If all three are right, believe the analyzer. If any one is wrong, do not
measure anything yet.

## 6. Job: check an antenna

| Step | Factory firmware | STATIO VNA |
|---|---|---|
| 1 | Set START and STOP a little wider than the band. For 20 meters, 13.8 to 14.6 MHz. | ANTENNA, then BAND |
| 2 | Look for the C letters on the left | Look for CAL at the top |
| 3 | Connect the antenna to port 1 | The same |
| 4 | Turn on a marker. Turn the knob to move it to the lowest point. | The dip is marked for you |
| 5 | Read SWR and frequency at the marker | Read the big number and the PASS or FAIL tag |

![A good antenna on STATIO VNA](images/manual/callout-antenna.png)

*STATIO VNA. On the factory firmware you see the same valley, without the band
shading and the verdict.*

### What the shape tells you

| You see | It means |
|---|---|
| A valley inside the band, bottom under 1.5 | A good antenna, tuned where you want it |
| A valley, but too low in frequency | The antenna is too long |
| A valley, but too high in frequency | The antenna is too short |
| A valley in the right place, bottom above 2 | Right length, wrong impedance. Look at the feedpoint, the balun, the radials and the height. |
| A very narrow valley | Normal for a short or loaded antenna, such as a mobile whip |
| Several valleys | Normal for a multiband antenna |
| No valley, SWR high everywhere | Nothing connected, a break, a short, or the wrong band |
| No valley, SWR low everywhere | A dummy load, or a feedline so lossy that it hides the antenna |
| Regular ripples on the trace | A long feedline seen past a mismatch, or a poor connector in the line |

### Is that SWR good enough?

| SWR | Return loss | Power reflected | What to do |
|---|---|---|---|
| 1.5 or less | 14 dB or more | 4% or less | Stop. You are done. |
| 2.0 | 9.5 dB | 11% | Fine for most radios |
| 3.0 | 6.0 dB | 25% | Use a tuner, or work on the antenna |
| Above 5 | Under 3.5 dB | Over 44% | Find the fault first |

**Return loss: a bigger number is a better match.** It is how far the reflection
is below the signal sent.

**The feedline can fool you.** Loss in the coax makes SWR at the radio end look
better than it is at the antenna. If an antenna looks fine but does not work,
test the cable (section 8) or measure at the feedpoint.

## 7. Job: adjust an antenna

1. Measure the antenna as in section 6. Write down the dip.
2. Work out the change, for a simple wire or whip:

   **new length = old length x dip frequency / wanted frequency**

3. Make about half of that change. Put the antenna back where it was, step away
   and measure again.
4. Repeat until the dip is where you want it.

**Example.** Each leg of a dipole is 5.00 m. The dip is at 14.000 MHz and you
want 14.250. The new length is 5.00 x 14.000 / 14.250 = 4.91 m, so each leg is
about 9 cm too long. Cut 4 or 5 cm from each leg first, then measure.

On STATIO VNA, the TRIM view in Antenna Check does this sum for you.

| You should see | If not |
|---|---|
| The dip moves **up** when you shorten | You measured before it was back in position, or that part does not set this band |
| The dip moves **down** when you lengthen | The same |
| The dip moves about as far as you worked out | Loading coils and nearby metal change the sum. Work in smaller steps. |

Fold wire back on itself before you cut it. You can always unfold.

## 8. Job: test a coax cable

### Quick check

Calibrate, then connect the near end of the cable to port 1. Do these in turn at
the far end.

| At the far end | You should see | If not |
|---|---|---|
| A 50 ohm load | SWR close to 1 across the range | A bad connector, a damaged cable, or not 50 ohm cable |
| Nothing | SWR high. On the Smith chart, an arc or circles near the outer edge. | If the trace spirals well in toward the center, the cable is lossy |
| Wiggle each connector | The trace holds still | A bad connector. Remake it. |

### Find the length, or a break, on any firmware

This works because an open cable looks like a short at one exact frequency.

1. Calibrate at port 1. Start at the lowest frequency the analyzer offers, or 1
   MHz.
2. Connect the cable with the far end **open**.
3. Set FORMAT to SMITH. On STATIO VNA, that is in the ANALYZER.
4. Starting from the lowest frequency, find the **first** point where the trace
   reaches the far **left** of the chart. That is where resistance and reactance
   are both close to zero.
5. Read that frequency with a marker.

**Length in meters = 75 x velocity factor / frequency in MHz**

**Length in feet = 246 x velocity factor / frequency in MHz**

**Example.** An RG-58 cable, velocity factor 0.66, first reaches the left side at
2.70 MHz. 75 x 0.66 / 2.70 = 18.3 meters. If you know the cable is 30 meters
long, it is broken at about 18.

> **For reference only.** These are typical values. The true figure comes from the
> cable's manufacturer, for the exact part number printed on the jacket. Cables
> sold under the same type name can differ, RG-8X most of all.

| Cable | Velocity factor |
|---|---|
| RG-58, RG-213, solid dielectric | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

### Find the fault on STATIO VNA

CABLE shows distance along the bottom and draws a peak at each fault.

![A cable with a bad joint](images/manual/callout-cable.png)

*Mark 6 is a bad joint at 7.4 meters. Mark 7 is the open far end. A good cable
shows only the far end.*

### Measure the loss

1. Leave the far end open, or shorted.
2. **Factory:** FORMAT, LOGMAG on S11. Read the dB at your frequency and **halve
   it**. The signal went down the cable and back, so it lost twice.
3. **STATIO VNA:** CABLE, VIEW, LOSS. It is already halved.

**Example.** S11 reads -2.2 dB at 14 MHz. The loss is 1.1 dB.

Typical loss for a cable in good condition, 30 meters (100 feet) at 14 MHz:

| Cable | About |
|---|---|
| RG-316 | 3 dB |
| RG-58 | 1.7 dB |
| RG-8X | 1.2 dB |
| LMR-240 | 0.9 dB |
| RG-213 | 0.8 dB |
| LMR-400 | 0.5 dB |

*Rough figures to judge by. Use the maker's data sheet to accept or reject a
cable. Loss is higher at higher frequencies.*

If you read much more than this, the cable is wet, old or not what the label
says.

## 9. Job: test a dummy load

1. Calibrate over the range you will use it on.
2. Connect the dummy load to port 1.

| You should see | If not |
|---|---|
| A flat line, SWR under about 1.2 at HF | A dip or a slope means the load is not good at that frequency |
| It often climbs slowly at VHF and UHF | Normal. Use the load only where it stays low. |
| STATIO says FLAT RESPONSE when SWR is close to 1 | Correct for a dummy load |

Let the dummy load cool before you connect it.

## 10. Job: test a filter

1. Set the range to cover the filter, with room on both sides.
2. Calibrate with the thru step.
3. Connect the two cables straight together.
4. Put the filter between them.

| Step | Factory firmware | STATIO VNA |
|---|---|---|
| Show S21 | CHANNEL, S21 THROUGH. FORMAT, LOGMAG. | FILTER CHECK on Home, then START and STOP. It names the filter and gives its edges. Or ANALYZER, MEASURE. |

| When | You should see |
|---|---|
| Cables joined together | A flat line at 0 dB |
| Filter in place | Close to 0 dB where it should pass, and far down where it should block |

![A bandpass filter](images/manual/na-s21.png)

*A 2 meter bandpass filter on STATIO VNA. The top is flat and close to 0 dB, and
the sides fall away.*

The deepest reading you get with nothing between the ports is as low as the
analyzer can see. A filter that blocks better than that will not show it.

**Never connect a transmitter or an amplifier's output straight to port 2.**

## 11. When it looks wrong

Start at the top. Stop at the first one that fixes it.

1. **Is it frozen?** Factory: check PAUSE SWEEP. STATIO: look for HOLD.
2. **Is it calibrated for this range?** Factory: a large C and a number on the
   left. STATIO: CAL at the top.
3. **Does the load read close to 1?** Put it on and look. If not, calibrate
   again.
4. **Is every connector tight?** Watch the trace while you wiggle each one.
5. **Is it the right range?** The dip may be off the screen. Sweep wider.
6. **Is it the cable?** Connect the antenna with a different one.
7. **Is a transmitter near?** Broadcast stations and other radios get into a big
   antenna and make the trace jump.

| You see | Most likely |
|---|---|
| The trace moves when you touch the coax | Current on the outside of the coax. Add a choke at the feedpoint. |
| The trace is spiky or jumps | A strong signal nearby, or a loose connector |
| The trace gets rough at UHF | Normal. The analyzer has less signal the higher it goes. |
| The two firmwares differ a little between 810 and 900 MHz | Expected. They change over to a weaker signal at different points. |
| Return loss above 0 dB, or SWR that makes no sense | The calibration is bad or for another range |
| The wrong line changes on the factory screen | Another trace is active |

## 12. Antenna record

Take readings when an antenna is new and working. The next time it acts up you
will know what changed. Print this page.

| | |
|---|---|
| Station or site | |
| Antenna | |
| Height and direction | |
| Feedline type and length | |
| Date and weather | |
| Measured at (radio end or feedpoint) | |

| Band | Dip MHz | SWR at dip | SWR, low edge | SWR, high edge | File name |
|---|---|---|---|---|---|
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |

| Feedline | Reading |
|---|---|
| Length measured | |
| Loss, and at what frequency | |
| Faults, and at what distance | |

<div class="card">

## 13. Pocket card

**1. Safe.** Radio off the line. Static off. No storms.

**2. Calibrate.** Set the range. Open, short, load, at the end of the jumper.

**3. Prove it.**

| On the port | SWR | Smith dot |
|---|---|---|
| Load | Close to 1 | Center |
| Open | Off the top | Right |
| Short | Off the top | Left |

**4. Measure.**

| You see | It means |
|---|---|
| Dip too low in frequency | Too long |
| Dip too high in frequency | Too short |
| Right place, not deep | Feedpoint, balun or radials |
| High everywhere | Break, short or wrong band |
| Low everywhere | Dummy load or lossy line |

**5. Numbers.** SWR 1.5 is good. 2.0 is usable. 3.0 needs a tuner.

**Cable, far end open:** length in meters = 75 x VF / first MHz at the left of the
Smith chart. Loss = half of S11 in dB.

**Is it calibrated?** Factory: C and a number on the left. STATIO: CAL at the top.

</div>

---

Written for DeepVNA 101 owners by Anthony "K4DIA" Pelfanio. DeepVNA 101 is made by
DeepElec. This is not a DeepElec document.
