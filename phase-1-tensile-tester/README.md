# Phase 1: tensile testing machine

![The tensile tester during setup, with its camera](../images/tensile-tester.jpg)

A home-built machine that pulls a coupon until it breaks, while logging the load and filming the strain.

![A test bar being pulled in the tensile tester](../images/tensile-test.gif)

*A shakedown pull on a single-material bar. The LED marks the start of the test, and the white dots are tracked for strain.*

It is CrazyBlackStone's **Universal Tensile Testing Machine VERSION TWO** with my modifications. **Get the CAD, PCB files and build instructions from the original:** [GitHub](https://github.com/CrazyBlackStone/Universal-Tensile-Testing-Machine), [Instructables](https://www.instructables.com/Universal-Tensile-Testing-Machine-VERSION-TWO/). They aren't copied here.

<img src="../images/tensile-tester-labelled.jpg" alt="The finished machine with its motor, load cell and grip blocks labelled, and the control board" width="420">

*The machine when I first finished it, with CrazyBlackStone's control board. It has since been given a 2000 kg load cell and a stronger motor.*

## What's in this folder

| Folder | Contents |
|---|---|
| `firmware/` | My modified Arduino Nano and ATtiny85 sketches |
| `serial-logger/` | Python logger that writes every row to disk as it arrives |
| `strain-tracking/` | Guide and scripts for getting strain from video with Blender |
| `test-sketches/` | Endstop test and HX711 load cell calibration sketches |
| `calibration/` | Raw calibration log |
| `test-data/` | Shakedown pulls: load logs, dot tracks and strain workbooks |

## What I changed

| Area | Original | Mine | Why |
|---|---|---|---|
| Frame | 550 mm extrusion, 300 mm rail, 400 mm screw | 750 / 500 / 600 mm | Room for 246 mm coupons and flexible stretch |
| Grips | 6 mm slot | 16 mm slot | 14 mm thick coupons |
| Drive | 12–24 V, geared NEMA 17 | 24 V, 17HS15-1584S-MG100 (100:1) | My first motor stalled at 50 mm/min on 12 V |
| Speeds | 2.5 / 5 / 10 mm/min | Fast mode is now 50 mm/min, with an acceleration ramp | The test speed for the Phase 2 coupons |
| Firmware bugs | 16-bit speed overflow; array write out of bounds | Fixed, with a 32-bit speed packet over I2C | Speeds were silently wrong |
| Safety | No software limits | Latched load stop and travel stop | The drivetrain limits the machine to about 2 kN |
| Logging | About 10 rows/s into Excel | About 80 rows/s at 115200 baud, to disk | Enough points on a fast break, and a crash can't lose the test |
| Video sync | None | An LED that lights at test start | Lines up video frames with load rows |

**Before you flash the firmware:** set `calibrationFactor` for your own load cell, and check `loadStopKg` (150 kg here) against your own machine's limits. A wrong calibration factor also makes the load stop trip at the wrong load. Wear eye protection. Bolt the frame down: mine lifted about 2 mm off the bench at 165 kg.

## Calibration

The 2000 kg load cell was calibrated in three passes, up to 117.5 kg, against a crane scale. The slopes agreed to 0.16 % (standard deviation), and the pooled factor is 2193.96 counts/kg. **Loads above 117.5 kg are extrapolated.**

<img src="../images/load-cell-calibration.jpg" alt="Weight plates hanging from the load cell, with a crane scale above it" width="420">

*Calibration: the load cell hangs in line with a crane scale, so both carry the same weight.*

## Shakedown pulls

There are ten test logs from single-material bars (ISO 527-2 1A style, nominal 10 × 4 mm).

| Material | Logs | Peak load |
|---|---|---|
| PETG | 3 | 1.91–2.08 kN |
| ABS | 4 | 1.47–1.65 kN |
| PLA | 3 | 1.17–1.22 kN |

These check the machine. They don't rank the materials: there are few coupons (`ABS1` and `ABS1.1` may be the same one), the dimensions are nominal, and test speeds differ. `ABS1` was ended by the 150 kg load stop, so 1.47 kN is not its breaking load. Pulls that went past 150 kg used a higher stop. All of these peaks are above the 117.5 kg calibrated range. The PLA values look low and may include grip slip. File names give the test mode: `mode2` is 50 mm/min throughout, and `mode5` starts slow for the modulus, then switches to 50 mm/min.

![Camera, softbox and backdrop set up around the tensile tester](../images/camera-setup.jpg)

*The camera setup. It keeps the view and lighting the same from test to test.*

**Why use a camera for strain?** On one ABS pull, crosshead travel implied about 16 % strain at peak load. The video showed about 2 %. The rest was frame flex and grip slip.

The `_strain.xlsx` files use live formulas, so open them in Excel to see the values and charts. They won't show in GitHub's preview.
