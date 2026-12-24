# Phase 2: Taguchi study of soft-over-rigid prints

**Status: all 27 coupons are printed. No tensile results yet.** Results will be added here as coupons are tested.

<img src="../images/coupons-laid-out.jpg" alt="All 27 coupons laid out on a table" width="480">

## Why test this?

TPU and PLA don't bond well to each other. SnapmakerOrca can weave them together with **interlocking beams**, but I found very little published data on how well that works.

| Not bonding: PLA strands peel off the TPU | Interlocked: beams held in place |
|:---:|:---:|
| <img src="../images/interface-not-bonding.jpg" alt="White PLA strands coming loose from black TPU" height="340"> | <img src="../images/interface-interlocked.jpg" alt="White PLA beams held in a black TPU coupon" height="340"> |

![Slicer preview of three bars: no interlocking, depth 4, and depth 2](../images/interlocking-depth-preview.png)

*Slicer preview, top to bottom: no interlocking, beam depth 4, beam depth 2.*

## The experiment

13 settings at 3 levels each would take 3^13 = 1,594,323 combinations to test in full. A Taguchi L27 array screens the main effect of each setting in 27 runs.

Each coupon uses ASTM D638 Type III geometry, 14 mm thick: a rigid core sealed inside a flexible skin, with interlocking beams between them.

| Factor | Level 1 | Level 2 | Level 3 |
|---|---|---|---|
| Flexible skin | TPU 95A | TPU 85A | PEBA 95A |
| Rigid core | PLA | PETG | ABS |
| Skin thickness (inner material delta) | 3 mm | 4 mm | 5 mm |
| Infill type | Gyroid | Cubic | Trihexagonal |
| Infill | 25 % | 50 % | 75 % |
| Beam depth (cells) | 1 | 2 | 3 |
| Beam layers | 1 | 2 | 3 |
| Beam width | 1.2 mm | 0.8 mm | 1.0 mm |
| Beam angle | 15° | 22.5° | 30° |
| Layer height | 0.16 mm | 0.20 mm | 0.24 mm |
| Wall count | 1 | 2 | 3 |
| Top/bottom layers | 1 | 2 | 3 |
| Max volumetric speed | 0.9× | 1.0× | 1.1× preset |

![The run table for all 27 coupons](../images/l27-run-table.png)

*All 27 runs. The same table is in `L27_run_table.csv`.*

Materials: Overture PLA, PETG and ABS; Siraya Tech Flex TPU 95A, Flex TPU 85A and Rebound PEBA 95A.

## Files

| File | Contents |
|---|---|
| `Plasthetics_L27_Coupons.3mf` | SnapmakerOrca project with all 27 coupons and their settings |
| `L27_run_table.csv` | The settings and print-quality record for every run |
| `Plasthetics_L27_Workbook.xlsx` | Array design, print data, and the completed 4-run experiment. Columns for mechanical results are blank until testing |
| `Literature_Review.md` | Published work on soft–rigid bonding and interlocking beams |

## Printing notes from 27 coupons

- **Artifacts follow a pattern.** Artifacts in fixed layer bands were recorded in 8 of 27 runs (2, 9, 11, 13, 14, 16, 21, 25). All eight have beam depth ≥ 2, beam layers ≥ 2, and a 0.16 or 0.24 mm layer height. No 0.20 mm run has them. The cause isn't proven.
- **PEBA can jam** late in a print, mostly with an ABS core. Slowing the first multimaterial layers to 10 % (`M220 S10`, then back to `S100`) made PEBA prints reliable. Those commands are in the `.3mf`.
- **PEBA over ABS peeled on a 90 °C bed.** Coupons printed at 100 °C stayed flat. In the `.3mf`, the ABS ×1.1 preset (runs 7, 12 and 23) is still saved at 90 °C, so set it to 100 °C before slicing.
- **SnapmakerOrca uses the hottest filament's bed temperature** for a mixed print.
- **Beam depth is counted in cells, not millimetres.** One cell is 2 × the beam width.

## Proof of concept: a 4-run experiment

![Load curves from the 4-run bend experiment](../images/mini-experiment-load-curves.jpg)

Before the L27, I ran a 4-run array in 3-point bending as an earlier, smaller study. It varied the inner material, infill type and beam depth. Inner material had the largest effect on peak load, and beam depth and infill type had much smaller ones. With one specimen per run, treat this as a check of the method, not as a finding. The data is in the workbook.

| The four coupons before testing | After testing, with a permanent bend |
|:---:|:---:|
| <img src="../images/mini-experiment-coupons.jpg" alt="Four red rectangular bars side by side" height="300"> | <img src="../images/mini-experiment-after-test.jpg" alt="Four red bars left bent after testing" height="300"> |

### How a Taguchi array works, using this experiment

Three settings with two options each would normally take 2^3 = 8 tests. The array picks 4 that still cover every option equally.

![The two options for each setting, and the four experiments](../images/mini-experiment-array.png)

Each coupon then gives a result, here a load in pounds-force:

![Result for each of the four experiments](../images/mini-experiment-loads.png)

Add up the results for each option of each setting. The bigger the difference between the two totals, the more that setting mattered:

![Summed results, difference and rank for each setting](../images/mini-experiment-main-effects.png)

This saves work, but it assumes the settings don't strongly affect each other.

## Limits

- This is a screening study. Interactions between settings are mixed in with the main effects.
- With one coupon per run, there is no direct measure of scatter. A second replicate is planned if material allows.
- Bed temperature follows the core material, so the two can't be separated.
- The machine tops out near 2 kN. Runs that reach it will be reported as "at least 2 kN".
- A straight pull isn't a finger. Bending tests come later.
