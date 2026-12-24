# Phase 2: Taguchi experiment

The master workbook is `Plasthetics_L27_Workbook.xlsx`. Array sheet names follow `<experiments>.<parameters>.<levels per parameter>.<power level>`, so `27.13.3.2` means 27 runs, 13 parameters, 3 levels each and a power level of 2.

**27-run specimens are ASTM D638 Type III dog-bones, 14 mm thick:** 19 mm narrow width, 57 mm narrow length, 50 mm gauge length, 246 mm overall. The **4.3.2.2 specimens are different**: rectangular prisms of 127 × 25.4 × 15 mm, tested in 3-point bend on a 4 in span. Strain for the 27-run tests will come from video: a camera films marked coupons, and Blender tracks the marks (see `../phase-1-tensile-tester/strain-tracking/`). Much of the published TDS and literature data is ISO 527. That data is not directly comparable (see the standards comparison below).

## What each tab is, and whether its data is real

| Tab | Role | Data status |
|---|---|---|
| `27.13.3.2 Array` | **Current experiment.** Its design is final | Experiment table (rows 9–35) is **accurate**. Measured results (rows 40–66) and the analysis below them are **blank**: all 27 coupons are printed, but none has been tensile tested. Print-quality columns are real |
| `Sheet7` | Plain-value copy of the 27-run experiment table, with no formulas | Accurate, and matches the formula table. Use it when you need the run list without evaluating formulas |
| `4.3.2.2 Array` | Completed proof of concept: a 4-run 3-point-bend Taguchi experiment from an earlier, smaller study | **Real data.** Its analysis section is the most complete and correct one in the workbook |
| `Spec1Data`–`Spec4Data` | Raw 3-point-bend machine exports for the 4 specimens of the 4.3.2.2 experiment | Real data |
| `Collated Data` | All 4 specimens side by side, with stress/strain columns and flexural modulus per specimen | Real data. Feeds `4.3.2.2 Array` column E |
| `Control 9.4.3.2 Array` | Planned follow-up **control** experiment, printed with interlocking beams **disabled** in the slicer, to compare against the 27-run array (in which every specimen has them enabled) | Setup only. Measured results are blank. The `Interlocking beam depth` parameter and its levels are **also placeholders**, and will be replaced by the next most impactful parameter found in the 27-run experiment |

## How the array sheets work (the 27.13.3.2 layout)
- **Rows 2–5, master table:** three levels for each of 13 factors. The factors are infill type, infill %, interlocking beam depth, interlocking beam layers, flexible material (95A TPU / 85A TPU / 95A PEBA), rigid material (PLA / PETG / ABS), layer height, beam width, beam angle, wall count, top/bottom layers, volumetric speed, and inner material delta.
- **Rows 9–35, experiment table:** `INDEX/MATCH` formulas map the L27 orthogonal-array level codes (columns AC onward) onto the master-table values. Column O `Printed` tracks which coupons exist. To change a level, edit the master table, not the experiment rows. If you do, keep `Sheet7` in sync.
- **Rows 40–66, measured results:** print-quality metrics (slow slice, artifacting, failed prints) plus tensile, 3-point-bend and compression properties. The bend and compression columns exist because the array may be repeated in those loading modes, which needs a machine modification for bending. The mechanical columns are blank until coupons are tested.
- **Row 67 onward:** a "pending" note. The main-effects analysis was removed because it was built on placeholder values. Build it from the `4.3.2.2 Array` template once coupons are tested.

## Use `4.3.2.2 Array` as the template for analysis
When building or fixing analysis on the 27-run or control sheet, port the 4.3.2.2 formulas:
- **S/N ratios** use the larger-the-better form `20*LOG10(x)`, with one column per response plus a totaled S/N.
- **The S/N main-effects tables** average per level: `SUMPRODUCT(level match × S/N) / SUMPRODUCT(level match × 1)`. The raw-response tables only *sum* per level. Sums are only equivalent to averages when every level appears equally often.
- **Level lookup** uses `INDEX(<array-code block>, 0, MATCH(<factor name>, <master header>, 0))`, so each table is keyed by factor name, not by column position.
- **Flexural modulus** (`Collated Data!G`) comes from the 3-point-bend formula `E = L³/(48·I) · slope(load vs. deflection)`. Here L = 4 in span, I = b·h³/12 with b = 1 in and h = 0.591 in (15 mm), in imperial units. The 27-run experiment is **tensile** on Type III coupons, so this formula does not carry over. Tensile modulus comes from load divided by the measured Type III cross-section, against video strain. The formula does apply to a future bend repeat, updated with that experiment's span and dimensions.

ISO 527 and GB/T 1040 results are interchangeable. ASTM results are not, because the specimen, speed and modulus method differ. This project tests to ASTM D638 (Type III). When comparing against datasheet values, check which standard and gauge length the datasheet used, and record print settings (FFF is not covered by any of the standards).

Never invent, estimate or fill in test results. A blank result means the coupon hasn't been tested.
