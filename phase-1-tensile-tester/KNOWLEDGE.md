# Phase 1 Knowledge Base: Tensile Testing Machine

Verified facts, numbers and decisions for Phase 1, maintained by `phase-1-buildout-expert`. Each entry gives its source and date. **(unverified)** marks anything not yet confirmed. See `README.md` for scope and status.

> **Public snapshot, 2026-12-24.** These are working notes in date order, so older entries can be out of date. Where this file and `README.md` disagree on status, trust the README. Personal and unrelated entries were removed. "The owner" is Elijah Hansen (Makers Mastery). Paths starting with `UTM/` or `Open-Pull/`, and the original sketches such as `Main_Simplified_Code.ino`, refer to the upstream projects linked in `README.md`, which aren't copied here. `Camera_Mount_Research.md` and the numbered README issues aren't published.

## Owner decisions
- Strain will be measured with CNC Kitchen's **Blender marker-tracking script** (`Open-Pull/Documents/exportTrackingPoints.py`), not full-field DIC software. (owner, 2026-09-24)
- The camera is a **Canon EOS Rebel T5i (EOS 700D)**. (owner, 2026-09-24; model corrected from "T5" by the owner, 2026-10-25) It was first described as mounted above the machine. The owner now plans a **side view** from a tripod beside the machine. (owner, 2026-10-28) The Phase 1 agent's CAD analysis supports it, subject to checks on the machine (see "Machine geometry and camera view"). (2026-10-29)
- **Load cells (2026-10-28): moving to the 2000 kg (≈19.6 kN) cell as the installed cell; the 500 kg cell is now the spare.** Its calibration factor (pooled fit 2193.96 counts/kg, see "2000 kg cell calibration") must replace the 500 kg factor (8679.25) in `Main_Code_50mm.ino`. (owner, 2026-10-28) *Done in the sketch on 2026-11-01; not yet flashed.*
- *Superseded 2026-10-28:* Load cells: **500 kg (≈4.9 kN) installed**, with a **2000 kg (≈19.6 kN) spare**. The 2000 kg cell is being calibrated with gym plates up to 115.6 kg, checked against a crane scale, so it can replace the 500 kg cell. (owner, 2026-10-19; corrects the "2 kN installed, 5 kN spare" entry of 2026-09-24)
- Phase 2 coupons are **ASTM D638 Type III, 14 mm thick**. (owner, 2026-09-24)
- A 3-point bend fixture is planned, and wider grip blocks are to be reprinted. (owner to-do list, 2026-09-24)
- **Not yet decided:** whether a tensile test ends at core fracture or at skin rupture. (owner, 2026-09-24)
- The machine was built from the Instructables "VERSION TWO" guide and the CrazyBlackStone GitHub repo, but with the **linear rail, lead screw and aluminium extrusion each 200 mm longer** than documented: a 750 mm 2060 extrusion, a 500 mm MGNR12 rail and a 600 mm T12 screw. (owner, 2026-09-28)
- The stationary and moving grip bodies were modified and reprinted with a **16 mm slot opening** instead of the stock 6 mm. The printed grip screw heads (knobs) are **glued to the M12 bolts with E6000** and can't be removed. The frame **rests loose on the bench**, and can be bolted down if needed. (owner, 2026-10-29)
- **Phase 2 test speed: all 27 runs at 50 mm/min**, because the specimens contain non-rigid materials (D638 nonrigid: 50 or 500 mm/min). (owner decision, 2026-10-28)
- **New motor installed (Stage 3, 2026-10-28):** 17HS15-1584S-MG100, on a **spare A4988** with a heatsink and **Vref 0.795 V**. That is ≈0.99 A if the spare also has R100 sense resistors; its marking isn't recorded. All Stage 3 bench tests passed (owner report). The old 17HS13-0404S-MG100 and the first A4988 (Vref 0.323 V, set for 0.4 A) are spares. Never put the old motor on a driver set for ≈1 A. (owner, 2026-10-28)
- **Endstops fitted and working:** both switches on J2/J3 with red-white-black wiring trigger the E-stop when pressed or unplugged. (owner, 2026-10-28)
- The stepper driver is an **A4988** with **R100 (0.1 Ω) sense resistors**, read by the owner from the board markings. (owner, 2026-10-23)
  - Measured **Vref = 0.323 V** (trimpot to GND, powered, idle). With I = Vref/(8·0.1 Ω), that is a **0.40 A** current limit, matching the motor's 0.4 A rating. No adjustment is needed for 12 V or 24 V. (owner measurement, 2026-10-23; current derived)
- In the Arduino IDE, the ATtiny85's "Clock source (Only set on bootload)" menu is set to **8 MHz (Internal)**. That setting only changes the fuses when "Burn Bootloader" is run, so the chip's actual clock is **(unverified)**. The `_50mm` firmware had not been uploaded as of this date. (owner, 2026-10-23)
  - **Burn Bootloader was run with 8 MHz (Internal) selected**, so the fuses should now be at 8 MHz. A no-load speed test will confirm it. (owner, 2026-10-23)
- Capacitor C1 is rated **100 V**, which is fine for a 24 V supply. (owner, 2026-10-23)
- The power supply is **12 V**. (owner, 2026-10-16)
- **Ordered:** a 24 V power supply and a **17HS15-1584S-MG100** motor (1.58 A, 1.65 Ω, 3.2 mH, 100:1 MG gearbox) to replace the 17HS13-0404S-MG100. The LM7805 gets a heatsink the owner already has, instead of a switching regulator. Before the new motor is connected, the A4988 Vref must be raised to 0.80–0.96 V (1.0–1.2 A with R100 sense resistors), and the driver needs a heatsink or a DRV8825 swap. (owner, 2026-10-26)
- **Lead screw lead verified at 8 mm:** 2 screw turns gave 16 mm of travel (calipers). This settles the 7 vs 8 mm conflict. (owner, 2026-10-25)
- **`_50mm` firmware, first bench tests (1/4 step, 8 MHz):** jog measured **15 mm/min** with calipers, as designed, and moves smoothly in both directions. (owner, 2026-10-25)
  - Slow mode (Mode 1, 5 mm/min) passed the 120 s timing test. Serial commands need "No line ending"; `trim()` was added to `Main_Code_50mm` to remove that need. (owner, 2026-10-25)
  - **Fast mode (Mode 2, 50 mm/min) stalls at 12 V with no load.** The crosshead moves about 0.05 mm during the ramp, then the motor whirs without turning. 0.05 mm is about 500 microsteps, which puts the stall near 5,000 steps/s (≈30 mm/min, ≈375 motor rpm). This matches the predicted 12 V pull-out torque at speed (≈0.007 N·m at 625 rpm), which is below the no-load drag of the gearbox and screw. Next steps: a 12 V speed sweep to find the limit, then a 24 V supply. (owner observation, 2026-10-25; stall speed derived from the ramp constants)
  - **12 V no-load speed sweep:** 20 mm/min (multiplier 200) ran smoothly and moved ≈20 mm in 1 min; 30 mm/min (300) ran smoothly and moved 30 mm in 1 min. So the 12 V no-load limit is **between 30 and 50 mm/min**, and the ATtiny generates 5,000 steps/s accurately. In the inductance-limited regime the speed where torque collapses scales roughly with supply voltage, so at 24 V the no-load limit should be about ≥60 mm/min. (owner measurement, 2026-10-25; 24 V scaling derived)
  - **24 V supply (24 V 3 A, 72 W) with the old 17HS13 motor: Stage 2 tests 1–8b passed.** Fast mode (Mode 2) ran **50 mm/min** with no load. Also passed: startup readout, jog, slow mode, Mode 5 idle/jog/run, compression direction, E-stop and Start-button stop. Endstops are not yet fitted. (owner, 2026-10-26)
  - **Endstops:** HUAREW 3018 limit-switch modules (Amazon B0B38X86NY). The pinout is **verified by continuity test**: **white = COM** (signal), **black = NC** (GND), **red = NO** (5 V). White–black is closed when released and open when pressed. White–red is closed when pressed and open when released. This matches an Amazon reviewer's pinout (red 5 V, black GND, white signal). The owner's earlier white(+5 V)–black–red(GND) trial therefore **shorted the 5 V rail on every press**, and that "E-stop on press" was the rail collapsing. Never connect red to GND. The reviewer also says the included cables are not all pinned the same. (owner continuity test, 2026-10-26)
    - **Red must be connected to +5 V.** In an `Endstop_Test.ino` raw-pin test with red unconnected, both D9 and D10 read LOW when pressed, even though the switch opens. With red on pin 1 (+5 V), both read HIGH when pressed, and both read HIGH when unplugged and LOW when released. Something on the module, probably an indicator LED and resistor from signal to GND, pulls a floating signal below the Nano's HIGH threshold. The internal pull-up (~20–50 kΩ) can't overcome it. That is why J2 seemed to work and J3 didn't: the pressed voltage sat near the threshold. **The J3/D10 board channel is fine.** (owner test, 2026-10-26; LED explanation inferred)
    - **Final wiring on J2 and J3:** red → pin 1 (+5 V), white → pin 2 (signal), black → pin 3 (GND), with `endstopTriggeredLevel HIGH`. A press or an unplugged switch triggers the E-stop. A broken red wire would make a press go undetected. The switch is break-before-make, so it never joins +5 V and GND. They are wired on J2/J3 as red → pin 1 (+5 V), white → pin 2 (signal), black → pin 3 (GND); see the final-wiring note below. An earlier version left red unconnected, which does not work. `Main_Code_50mm` uses `#define endstopTriggeredLevel HIGH`, so a press or an unplugged switch triggers the E-stop. Both endstops must be connected. (owner tests, 2026-10-26)
  - **Heat soak (test 9) passed:** after 30 min powered at 24 V, the 7805 heatsink, A4988 heatsink and motor were all only slightly warm, with no stuttering or pauses. Stage 2 is complete with the old motor. (owner, 2026-10-26)

## Machine and drive
- Base design: CrazyBlackStone's Universal Tensile Testing Machine ("plastic specimens with loads under 2kN"), derived from CNC Kitchen's Open-Pull (rated "up to 5000N"). (repo READMEs / Printables PDFs)
  - *Correction (2026-09-28):* the primary sources don't call it a derivative. The Instructables credits "CNC Kitchen for inspiration", and its modulus mode is "inspired from CNC Kitchen". The design grew from the author's own Tinkercad v1. See "Build sources".
- The Printables v2 remix author used a 500 kg load cell but "wouldn't be comfortable running more than 150kg loads" on the unupgraded machine. (Printables v2 PDF)
- Drive: 200 steps/rev × 16 microsteps × 100:1 gearbox ÷ 8 mm lead = **40,000 steps/mm**. (`Main_Simplified_Code.ino` #defines) The 8 mm lead is **(unverified)** on the owner's screw, because the Instructables supplies list says 7 mm (see "Build sources").

  | Mode | Speed | Step rate |
  |---|---|---|
  | Modulus | 2.5 mm/min | 1,666 steps/s |
  | Slow | 5 mm/min | 3,333 steps/s |
  | Fast | 10 mm/min | 6,666 steps/s |
  | Jog | ≈15 mm/min | `stepperSpeed = 10000` |

  A 50 mm/min mode would need **33,333 steps/s**, with a step due every 30 µs. (derived)
- **50 mm/min change (2026-10-16, untested on hardware):** the firmware now uses **1/4 microstepping** (`microStep 4`, 10,000 steps/mm), and fast mode is 50 mm/min (8,333 steps/s, one step every 120 µs). Slow mode is 833 steps/s, modulus 417 and jog (15 mm/min) 2,500. The driver jumper block J1 must be set to match: **MS2 only** gives 1/4 step on both A4988 and DRV8825. The ATtiny now precomputes the step interval and accumulates `lastStep`, instead of doing a float divide on every loop pass. (PCB netlist `Red HX711 PCB/Tensile Test PCB.json`: STP1 pins 2/3/4 = MS1/MS2/MS3 go to J1 pins 1/3/5, and J1 pins 2/4/6 are +5 V)
- Motor: STEPPERONLINE **17HS13-0404S-MG100**. Bipolar, 1.8°, **0.4 A/phase, 27 Ω, 28.5 mH** per phase, 0.25 N·m holding torque (motor only), 100:1 planetary gearbox at 80 % efficiency. Gearbox output torque: 5 N·m max permissible, 10 N·m momentary. Motor shaft: 50 N max dynamic axial load. (`UTM/Arduino Code/Stepper Motor Documentation.pdf`, drawing dated 2025-04-24)
  - At 50 mm/min the motor turns at 625 rpm (2,083 full steps/s), whatever the microstep setting. Its L/R time constant is about 1.06 ms, longer than one full step (0.48 ms), so torque at that speed is well below holding torque. Use a 24 V supply rather than 12 V, and check for skipped steps under load. (derived)
  - **Published pull-out curve (17HS13-0404S1, the bare motor):** DM320T driver, **24 V**, 1/8 step, 0.35 A RMS. Read from the plot: ≈25 N·cm at 30 rpm, 23 at 60, 22 at 120, 16 at 210, 12.4 at 300, 9.2 at 420, **7.0 at 540, 5.8 at 660** (≈6.1 at 625), 4.4 at 780, 4.0 at 900. No 12 V curve is published. (omc-stepperonline.com/download/17HS13-0404S1_Torque_Curve.pdf, read 2026-10-16)
  - A phasor model (R 27 Ω, L 28.5 mH, 50 pole pairs, fitted Ke ≈ 0.48 V·s/rad, drive fundamental 0.85 × supply) fits that curve within ±7 %. It predicts pull-out at **12 V: ≈0.12 N·m at 62.5 rpm (5 mm/min) but only ≈0.007 N·m at 625 rpm (50 mm/min)**; at 24 V ≈0.058 N·m at 625 rpm; at 36 V ≈0.11. Gear ratio doesn't help: the motor is power-limited (≈4 W at 24 V), so 50:1 halves the speed but needs twice the torque. (derived, 2026-10-16)
  - Datasheet note: "TMBF 6000h OR MORE @ 24V/300RPM", i.e. the maker's reference condition is 24 V. (same PDF)
- **Force capacity of the drive (derived, 2026-10-16).** Assumptions: 8 mm lead **(unverified)**, Tr12 mean dia 11 mm (lead angle 13°), steel on brass/bronze nut μ 0.15–0.2 → screw efficiency ≈0.50–0.58 (use 0.55); gearbox 0.80. Motor torque needed = **≈0.029 N·m per kN**; screw torque ≈2.3 N·m per kN.
  - Gearbox 5 N·m continuous → **≈2.0–2.4 kN**; 10 N·m momentary → ≈4 kN. Together with the author's 2 kN coupler-slip limit, **the drivetrain caps the machine at ≈2 kN regardless of load cell or speed.**
  - Current motor, 12 V: 5 mm/min → gearbox-limited (≈2 kN). **50 mm/min → ≈0.25 kN theoretical, so effectively unusable.**
  - Current motor, 24 V: 50 mm/min → ≈2.1 kN theoretical, **≈1 kN with the usual 50 % stepper margin**. 5 mm/min → gearbox-limited.
  - Alternative motor **17HS15-1584S-MG100** (1.58 A, 1.65 Ω, 3.2 mH, 0.36 N·m, MG 100:1, 5 N·m, Ø8 keyed shaft, $42.54 at OzRobotics, 2026-10-16): model ≥0.13 N·m at 625 rpm even at 12 V, so gearbox-limited at both speeds. Needs ~1.0–1.2 A from the driver. Mounting compatibility with the printed motor mount is **(unverified)**.
- **No step ramp existed** in the ATtiny code; an instant start at 2,083 full steps/s exceeds this motor's start-stop rate (inertia estimate), so fast mode would stall. `ATTiny_Code_50mm` adds a 0.33 s ramp. (derived, 2026-10-16)
- **Driver current (Vref):** A4988 I = Vref/(8·Rs): Rs 0.068 Ω (Pololu) → 0.22 V for 0.4 A; Rs 0.1 (R100 clones) → 0.32 V; Rs 0.05 → 0.16 V. DRV8825 (Pololu, 0.1 Ω) I = 2·Vref → 0.20 V. At 12 V the 27 Ω coil limits itself to 0.44 A; **at 24 V the Vref setting is what protects the motor.** (Pololu formulas, general knowledge 2026-10-16, **(unverified)** against the owner's board)

## Build sources (upstream documentation)
Sources:
- **[I]** = Instructables, [Universal Tensile Testing Machine VERSION TWO](https://www.instructables.com/Universal-Tensile-Testing-Machine-VERSION-TWO/), by CrazyBlackStone (Xieshi). Published 2020-11-01, last modified 2021-06-22, 98 steps, license CC BY-NC-SA 4.0. Read in full through the site's `json-api/showInstructableModel` endpoint, because the HTML page renders client-side. **[I-c]** = its comment thread (`json-api/getComments`).
- **[G]** = GitHub, [CrazyBlackStone/Universal-Tensile-Testing-Machine](https://github.com/CrazyBlackStone/Universal-Tensile-Testing-Machine), branch `main`, last pushed 2020-12-22, repo `LICENSE` GPL-3.0.

All entries below were read on 2026-09-28.

**Scope, capacity and cost**
- Cost is about $180–200 from scratch. It handles "at least 1kN" in the author's testing, and has 5 modes (slow/fast tensile, slow/fast compression, modulus). [I step 0]
- [G] README: "plastic specimens with loads under 2kN". Build the Red PCB from scratch, or the Green one if you already own green HX711s.
- Max force is "not known", but "I recommend staying within 2kN, exceeding that number may cause the coupler to slip". A 4 mm lead needs a gear ratio under 50:1. [I-c, author, 2020-12-04]
- The author "did not calibrate the load cell", so the calibration method is left to bogde's HX711 instructions. [I-c, 2023-02-13; I step 94]
- The grip blocks have to be pushed back by hand after a test. [I-c, 2023-02-13]

**Mechanical bill of materials [I supplies]**

| Item | Documented | Owner's machine |
|---|---|---|
| 2060 "European Standard" aluminium extrusion | 1× **550 mm** | **750 mm** |
| MGNR12 rail + 2× MGN12H carriages | 1× **300 mm** | **500 mm** |
| T12 lead screw | 1× **400 mm**, "7mm Lead, 4 Starts" (see the lead conflict below) | **600 mm**, lead unconfirmed |

Owner's lengths: owner, 2026-09-28.

The other mechanical parts:
- 1× T12 flanged nut.
- 1 set (2×) 7201 single-row angular-contact bearings. The thicker outer rims face each other.
- 1× 6001 deep-groove bearing, at the stationary-fixture end.
- 2× 12 mm shaft collars.
- 1× D25 L40 8→12 mm rigid coupler.
- 1× S-type load cell rated 500 kg or 1 t, mounted with M16 bolts. The mounts have a 16.2 mm hole and a 54 × 29 mm cutout, sized for that cell.

Fasteners:
- M5×14 (20), M3×8 (20), M12×50 hex (4), M3×22 (4), M3×8 low-profile (4), M3 nyloc nuts (4), M5×50 (2) and M16×25 (2).
- M5 T-nuts (20) and M3 T-nuts (20).
- The assembly steps also use **M5×90** screws (steps 27 and 81–85) and **M12 low-profile nuts** (4), which the supplies list omits.

**Lead conflict (flag).** The supplies list says "7mm Lead, 4 Starts". Step 94 says "I'm using a 2mm pitch and 8mm lead lead screw", and the code has `leadScrewPitch 8`. 4 starts × 2 mm = 8 mm, so "7mm" is probably a typo **(unverified)**. Measure the owner's screw.

**Owner's longer frame (derived, 2026-09-28)**
- Carriage stroke gains about +200 mm. Neither source states the stock stroke, so the absolute usable travel is **(unverified)** until measured.
- The machine lies horizontally ("Place the 2060 aluminum extrusion on a flat surface", [I step 81]), so the extra travel is horizontal.
- Screw speed at test rates is under 2 rpm, so critical speed and whip are negligible.
- In compression and bend modes, the screw between the nut and the motor-end bearings is in compression. The rough Euler load (9.5 mm root diameter assumed, pinned ends, no safety factor) is about 8.8 kN at 300 mm and about 3.2 kN at 500 mm unsupported. In tension mode that segment is in tension.
- Extrusion bending compliance scales about linearly with span.
- The endstops ride on the moving parts and the firmware has no soft limits, so the frame length needs no firmware change.

**Electronics [I supplies, steps 70–79]**
- Main parts:
  - Custom PCB, Arduino Nano, ATTiny85-20PU (use a DIP-8 socket), 12/24 V PSU.
  - HX711 board: red type preferred with the Red PCB, XFW-HX711 with the Green PCB, and "avoid" the green MH-HX711.
  - A4988 or DRV8825 StepStick driver.
  - Planetary-geared NEMA 17. The supplies list says 51:1–100:1, and step 72 says any above 20:1. The author used a **42HS6015A4 100:1**.
  - SSD1306 128×64 I2C OLED.
  - LM7805 (about 0.9 W, needs a heatsink) or a 7805-footprint buck converter.
  - 6× B3F-4000 buttons.
- Passives and connectors:
  - 100 µF, >35 V electrolytic on the motor supply.
  - 1210 ceramic decoupling capacitors.
  - 1–10 kΩ resistors, and 330 Ω for the optional LED.
  - KF301 terminal blocks, XH-2.54 motor and endstop connectors.
- The HX711 is selectable at 10 or 80 SPS, and the red module defaults to 80 SPS. The author says to use `readAttempts 8` at 80 SPS and 1 otherwise. [I steps 70, 94]
- Supply voltage is 12–24 V, whatever drives the stepper. USB alone can't power the board. [I-c 2024-01-23; I step 92]
- On the newer PCB, either fit the diode or bridge it. If you bridge it, desolder the Nano's USB diode. The author also recommends a series Schottky for reverse-polarity protection. [I step 92]
- Microstepping is set with the U5 "MICROSTEP" jumpers (MS1, MS2, MS3, left to right). Join the top and bottom pins to pull a line HIGH. [I-c 2024-01-23; I step 95]

**Printing and assembly [I steps 68, 81–88]**
- Printed parts: 1 each of the stationary fixture, moving fixture, moving load-cell mount and stepper-motor mount, plus 2 alignment tools ("Tool 1"), 4 grip blocks and 4 grip screw heads.
- Print settings: 100 % rectilinear or >30 % gyroid infill, 6–8 perimeters, PLA or stiffer. "DO NOT use (regular) PETG".
- Rail: align it with the printed tool and the stationary-fixture cutout, and fix it with M3×8 bolts and T-nuts. A datum surface isn't needed.
- Load cell: M16×25 bolts, finger-tight.
- Grips: glue 40-grit sandpaper or grip tape to the grip blocks, and clamp them with M12×50 hex bolts turned by printed screw heads.
- Coupler: "Tighten down the coupler as hard as you can" with a long Allen key.
- Step 88 says "Slide in the load cell from the hole…", which is probably a typo for the lead screw **(unverified)**.
- The fixtures' alignment sides are drawn "for a 6mm gap in the middle", noting that ISO 527-2 1A specimens are 4 mm. [I steps 35, 52]
- The default specimens are ISO 527-2 1A or ASTM D638 Type II, under 6 mm thick. For thinner specimens, use an alignment jig 6 mm − t thick. [I step 96]

**Firmware setup and programming [I steps 93–95; G]**
- Sketches: `Main_Simplified_Code.ino` v2.1.1 rev 3 and `ATTiny_Code.ino` v2.1.1 rev 2.
- Libraries: Wire, bogde/HX711, olikraus/u8g2 (U8x8) and TinyWireS, plus the ATTinyCore board package.
  - Step 95 links nadavmatalon/TinyWireS, but the code calls `TinyWireS.receive()`, which exists in **rambo/TinyWire**. The nadavmatalon version needs `read()`. The code embedded in the Instructables already uses `read()`; GitHub and local use `receive()`. [I step 93 vs G; I-c 2020-12-19/21]
- Programming sequence:
  1. Load ArduinoISP onto the Nano.
  2. Join the ISP jumpers.
  3. Burn the bootloader to the ATtiny85. A builder found this essential.
  4. Upload the ATtiny sketch at a 1 MHz clock. A builder reports that 8 or 16 MHz also work.
  5. Set the parameters and upload the Nano sketch.
  6. **Remove the jumpers.** "I2C will not work until you disconnect the jumpers."
- If you get "Send failed (2)" errors, run an I2C scanner. The ATtiny should be at address 9 and the OLED at 0x3C, and the main board power must be on. [I-c 2020-12-20/21]
- Settable parameters: `plxdaq` (the author says "I have NOT tested this"), `calibrationFactor`, `stepsPerRev`, `microStep`, `gearRatio`, `leadScrewPitch`, the speed multipliers, `modulusThreshold` and `readAttempts`. [I step 94]

**Operation [I step 96]**
- Serial commands: `mode`, `start` (then "y" to confirm), `stop` (shows the max if a test was running), `up` and `down`. The code also accepts `tare` and `n`.
- The PCB buttons do the same without a confirmation step. The OLED shows the maximum value after a test.
- Modulus mode runs slow until a time threshold, then switches to fast. The author says "I have not tested the modulus mode".

**Upstream vs local firmware (diff, 2026-09-28)**
- Upstream speed macros use 16-bit `int` arithmetic: 200 × 16 × 100 = 320,000, which overflows on AVR. The owner's `(long)` cast plus `/10` fixes this. (derived from code reading)
- Upstream packet: 4 bytes `[speedHi, speedLo, dir, status]`, and the ATtiny divides the speed by 10. Owner: 6 bytes with a 32-bit speed and no divide on the ATtiny.
- Upstream ATtiny has `int dataArray[3]` but writes index 3 (out of bounds). Owner: `long dataArray[6]`.
- The owner's other edits: `plxdaq` on with the `Millis` column, jog `stepperSpeed = 10000`, and a new calibration factor.
- The CAD and Gerber files are byte-identical to [G]: git-LFS SHA-256 matched for all 9 LFS files, and git blob SHA-1 matched for the PCB JSON and `.pcbdoc`.

## Firmware (Arduino Code/)
- The Nano runs `Main_Simplified_Code.ino` (v2.1.1 rev 3). The ATtiny85 runs `ATTiny_Code.ino` (v2.1.1 rev 2), at I2C address 9, receiving the 6-byte packet `[speed ×4 bytes big-endian, dir, status]`. (source)
- Serial is 9600 baud. Commands: start (then y/n), stop, tare, up, down, mode. The PLX-DAQ output columns are `Time, Millis, Test Time (ms), Value (kg)`. (source)
- `ledPin` (pin 8) is initialized but never used. It could serve as a video sync marker. (source, 2026-09-24) *Superseded for `Main_Code_50mm` on 2026-11-01: it is now the sync LED, see "Pre-Phase-2 firmware update" below.*
- `dCalDTPin`/`dCalSCKPin` (A2/A3) are defined but unused, and the PCB has a dual-channel HX711. (source + BOM)
- Known issues:
  - Endstop condition precedence at `Main_Simplified_Code.ino:170`.
  - `delay(10000)` in `stopTest()` at line 401 blocks input.
  - `modulusThreshold` is a fixed 30 s timer.

  (review, 2026-09-24)
- *(Folder deleted 2026-10-28, replaced by `ATTiny_Code_50mm`; still in git history.)* `ATTiny_Code_Optimized.ino` (v2.2) was added on 2026-09-28. It computes the step interval once per command and uses direct PORTB writes with a 2 µs pulse. Open issue (still at line 83 on 2026-09-28): `lastStep = now` accumulates timing error. Use `lastStep += stepInterval`, **and** reset `lastStep = micros()` whenever `moveStepper` switches from false to true. Otherwise the stale timestamp after an idle period causes a burst of steps at motion start. `micros()` on an ATtiny85 at 8 MHz has 8 µs resolution, which is significant against the 30 µs interval at 50 mm/min. (review, 2026-09-28) The owner's ATtiny clock/fuse setting is **(unverified)**; the build guide's author used 1 MHz ([I-c], see "Build sources"). (2026-09-28)

- **50 mm/min firmware review (2026-10-16).** Fixed versions are `Arduino Code/ATTiny_Code_50mm/` and `Arduino Code/Main_Code_50mm/` (untested; not compiled). The main session's in-place edits to `ATTiny_Code/` and `Main_Simplified_Code/` are still uncommitted there and contain the two bugs below.
  - Packet format unchanged and consistent (Nano writes long bytes 3..0, ATtiny reassembles big-endian; `receive()` returns uint8_t, so no sign extension).
  - Bug: `lastStep` was only resynced on move start, so the mode-5 switch (417 → 8,333 steps/s) released up to ~20 catch-up steps at loop speed. Fixed by resyncing on every command and capping catch-up at one step.
  - Bug (upstream): the mode-5 threshold had no `testStart` guard, so with mode 5 selected the machine started a fast tensile move with no test running, and "stop" didn't stay stopped. Fixed.
  - `micros()` resolution is 8 µs at both 1 MHz (Timer0 /8) and 8 MHz (/64) on ATTinyCore, but at 1 MHz the loop itself (~100–150 µs) is longer than the 120 µs step interval, so **8 MHz is required**; the new sketch refuses to compile below 8 MHz. At 8 MHz the loop is ≈15–25 µs. (derived; ATTinyCore timer prescalers from general knowledge, **(unverified)** against the core source)
  - Implication: with the original float-divide loop at 1 MHz, real step rates were probably capped near ~1,000 steps/s (≈1.5 mm/min at 1/16), so **past runs may have been slower than their nominal speed** if the chip was at 1 MHz. **(unverified)**; time a jog to check.
  - TinyWireS `receive()` blocks until each byte arrives, so stepping pauses ~0.6 ms per packet (100 kHz) or less at 400 kHz (U8g2 sets the bus to 400 kHz). Harmless with the resync.
  - Integer overflow: none. `stepsPerMm` is long; the largest product is 10,000 × 500 = 5 × 10⁶ (2 × 10⁷ at 1/16).
  - Not fixed (recommendations): after an endstop trip the firmware re-trips on reset while the switch is still pressed, so it can't jog off it; `stopTest()` still blocks 10 s; no software load limit; fast compression (mode 4) is now 50 mm/min. *(The first three were fixed on 2026-11-01; see below.)*

- **Pre-Phase-2 firmware update to `Main_Code_50mm.ino` (2026-11-01).** It compiles for the Nano with the Arduino IDE's bundled arduino-cli (24,002 bytes of flash, 78 %; 869 bytes of RAM, 42 %). It is **not yet flashed or bench-tested**. The ATtiny sketch is unchanged: it already stops immediately on a status-0 packet, with no deceleration ramp.
  - **HX711 rate: the owner's red module runs at 80 SPS**, with the RATE pads open. Shorting them gives 10 SPS. (owner, 2026-11-01)
    - The old firmware still logged at only 10 Hz, because `fastMeasurementDelay` was 0.1 s. It now reads every conversion (`scale.is_ready()`) while the motor moves, and every 0.8 s when idle.
    - `readAttempts` stays 1. Averaging 8 readings at 80 SPS would cut the rate back to 10 per second.
    - Keep 80 SPS. The HX711's settling time is about 50 ms at 80 SPS against about 400 ms at 10 SPS (HX711 datasheet figures, general knowledge, **(unverified)** against the datasheet in the repo), so 10 SPS would worsen load-stop overshoot.
  - **Serial is now 115200 baud**, set by `serialBaud`. At 9600, about 960 B/s carries only ≈30 of the ≈34-byte `DATA` lines per second (derived). PLX-DAQ and the Serial Monitor must be set to match. `Serial.setTimeout(20)` stops `readString()` blocking the loop for 1 s per command.
  - **`#define plxdaq` turned back on.** It had been commented out, which left load values with no timestamps. Rows are now `DATA,TIME,<millis>,<test time ms>,<kg>,<crosshead mm>,<event>`, with Crosshead and Event columns (header `LABEL,Time,Millis,Test Time,Value,Crosshead mm,Event`). Whether PLX-DAQ v2.11 keeps up with ~80 rows/s is **(unverified)**. If it can't, the rows are plain CSV and any serial-capture tool will save them.
  - **Calibration factor:** 2193.96, for the 2000 kg cell, is now the active line. 8679.25 is commented out for the 500 kg spare.
  - **Software load stop:** `loadStopKg 150`, measured on the absolute value relative to the last tare, in either direction.
    - When it trips, the motor stops and a `LOAD_STOP` row is logged. The stop then latches: `start` is refused and only the unloading jog is allowed (Down after a trip in tension, Up after one in compression). It releases below `loadStopReleaseKg`, which is 25 % of the limit.
    - Setting rationale: the load cell isn't the limit, the drivetrain is. Gearbox 5 N·m continuous ≈ 220 kg, 10 N·m momentary ≈ 440 kg; coupler slip ≈ 200 kg; printed parts ≈ 150 kg (Printables v2 author). At full stall the 17HS15 motor could push ≈ 1270 kg (0.36 N·m × 100 × 0.8 ÷ 0.029 N·m/kN). That is under the cell's rating but well past the gearbox's. (derived, 2026-11-01)
    - Plan: 150 kg for the first loaded pulls, then 200 kg after inspecting the printed parts and the coupler. Never set it above ≈ 220 kg.
    - Expected overshoot at 80 SPS and 50 mm/min is ≈ 1–2 kg. (derived)
    - Extrapolating the 117 kg calibration to 150–200 kg should add < 1 % error. Typical S-type nonlinearity is 0.02–0.05 % FS, **(unverified)** for this cell.
    - **Caveat:** every reset re-tares (`setup()`), so a reset with load on the cell shifts the stop upward by that load. After an E-stop mid-test, loosen the grip bolts to unload the coupon before resetting.
  - **Sync LED (pin 8):** it switches on at test time 0 and logs an `LED_ON` row. It switches off when the test ends: `STOP_USER`, `LOAD_STOP`, `TRAVEL_STOP`, or `ESTOP`, the last also switched in the `stopNow()` ISR. The off row is the second sync point. An external LED with a 330 Ω resistor on long leads must be wired to pin 8, in the camera's view.
  - **The 10 s blocking `delay(10000)` after a test is removed.** The OLED keeps showing the result for `displayHoldTime` (10 s) without blocking anything.
  - **Endstop pressed at power-up:** that switch is ignored until it has read released for 200 ms (`endstopReleaseTime`), so the carriage can be jogged off it. Tests are refused meanwhile, and the other endstop stays active. An unplugged endstop never releases, so tests stay blocked.
  - **Crosshead displacement (added the same day, 2026-11-01):**
    - The Nano doesn't see the step pulses. It models the crosshead position from every accepted command, mirroring `ATTiny_Code_50mm`: a fresh start or reversal ramps from 400 steps/s at 25,000 steps/s²; speeding up mid-move ramps from the current speed; slowing down or stopping is immediate.
    - It is logged as the `Crosshead mm` column (3 decimals), from test start, positive in the test's direction.
    - **Check:** a step-by-step simulation of the ATtiny's integer step timing and 4 ms ramp ticks agrees with the model within ≈0.002 mm over 60 s at 50, 5 and 15 mm/min. The ramp costs ≈0.13 mm against ideal constant speed. (derived, 2026-11-01)
    - **Limits:**
      - It is open loop, so skipped steps under load aren't detected.
      - It is crosshead travel, not coupon extension: it includes frame, load-cell, grip compliance and grip slip.
      - The HX711 reading lags its timestamp by up to one conversion plus settling (≈12.5–50 ms, ≈0.01–0.04 mm at 50 mm/min).
    - `travelLimitMm 50` (0 = off) ends a test with a `TRAVEL_STOP` row. That is 1 min at 50 mm/min, the proposed end criterion, and it also protects the rail while the stroke is unmeasured.
    - Flash 82 %, RAM 43 % after this change.
  - **Bench tests to do before real coupons:**
    1. A 30 s dry run in mode 2: check for ≈80 rows/s with no Millis gaps, that the `LED_ON` and stop rows appear, and that the crosshead travel matches calipers.
    2. Set `loadStopKg` ≈ 20 temporarily and pull against a known load: check that it trips, refuses start and the loading jog, allows the unloading jog, and clears below the release level.
    3. Reset while holding an endstop, then jog off it.

## Calibration
- *(500 kg spare cell; the active factor is 2193.96, below.)* `calibrationFactor = 8679.25`, adjusted by hand from the crane-scale fit of **8916.4482** (21 points, 1–37.5 kg, intercept −3423.5 raw). A later fit with a bike included gave 9117.6748 (22 points, intercept −5340). (`calibration.txt`)
- The calibrated range tops out at **37.5 kg (about 368 N)**, far below the expected Type III peak loads. (review, 2026-09-24)
- Raising `calibrationFactor` lowers the kg reading. (source comment)
- The 8679.25 / 8916.4482 values above belong to the **500 kg cell**. The owner made the hand adjustment so the cell's readings matched the crane scale. (owner, 2026-10-19)
- **2000 kg cell calibration (2026-10-19, `calibration.txt` passes 1–3):** crane scale in series above the cell, gym plates, `Updated_HX711_Calibration.ino`, each reading taken after 20 s of settling.
  - Pass 1: 0–95.3 kg, re-hooking a strap at every point, so each point was loaded up from zero. Passes 2–3: 0–117.5 kg and back to 0 on a plank hung from a 4-strap bridle, with the load kept on the cell throughout (true loading and unloading).
  - Rising-load slopes per pass: 2189.49, 2196.35 and 2193.43 counts/kg (pass-to-pass SD 0.16 %). Pooled fit of all 42 rising points: **2193.96 counts/kg**. Fit of all 64 points: 2193.61. Point scatter is 0.04–0.07 kg SD per pass, about the crane scale's 0.05 kg resolution.
  - Hysteresis (unloading minus loading, 117 kg peak): pass 2 +0.12 to +0.17 kg from 11 to 64 kg, falling toward 0 at the peak; pass 3 up to about +0.09 kg. Back at zero the reading ended +0.06 to +0.09 kg above where it started.
  - The fit's accuracy is limited by the crane scale's own accuracy, which hasn't been checked independently. Verifying the factor in the main sketch against the crane scale is still to do. (derived, 2026-10-19)

## Electronics
- **Red PCB netlist facts** (`UTM/Red HX711 PCB/Tensile Test PCB.json`, read 2026-10-16):
  - Driver socket STP1: 1 EN (Nano D13), 2/3/4 MS1/MS2/MS3 → J1 pins 1/3/5 (J1 2/4/6 = +5 V), **5 RST and 6 SLP on the ESTOP net**, 7 STEP (ATtiny PB3), 8 DIR (PB4), 16 VMOT = VCC. MS2-only = jumper on J1 pins 3–4. A4988/DRV8825 have internal pull-downs, so open = low.
  - The ESTOP net also goes to Nano D2 and **ATtiny pin 1 (RESET)**: pressing E-stop sleeps the driver and resets the ATtiny in hardware.
  - LM7805 (U5) input is VCC (the motor supply). The Nano is fed from +5 V through D1 (SR240) or SJ1 to its 5V pin; **Nano VIN is unconnected**. C1 (100 µF) is on VCC.
  - Consequence for 24 V: fine for both drivers (A4988 8–35 V, DRV8825 8.2–45 V) and the LM7805 (35 V max input), but the 7805 then drops 19 V (≈1.3 W at an estimated 70 mA, **(unverified)** current), so it needs a heatsink or a 7805-pinout buck module. C1 must be rated ≥35 V (50 V preferred). **36 V or more is not possible** without replacing the LM7805.
- **Red HX711 module, seller sheet** (`UTM/Red HX711 PCB/red_HX711_technical_documentation.avif`, "HX711 Weighing Sensor Module Red", REALPOY listing; read 2026-11-01):
  - **Rate jumper:** "J1" on the back of the module. **Open = 80 Hz** (the owner's setting, 2026-11-01); **shorted = 10 Hz**. This is the module's own J1, not the main PCB's J1 microstep header.
  - HX711 24-bit ADC, two differential input channels, PGA gain 32, 64 or 128. Metal shield. On-chip regulator supplies the bridge excitation. Built-in pull-up resistors. Unpopulated footprint for an STC15F104 MCU.
  - Module supply 4.8–5.5 V, typical 1.6 mA; operating −20 to +85 °C.
  - The sheet claims "synchronous suppression of 50 Hz and 60 Hz power interference". In the HX711 chip datasheet, that rejection applies at the **10 SPS** rate (general knowledge, **(unverified)** against the datasheet), so at 80 SPS mains hum may add noise. If 80 SPS readings look noisy, smooth them in post-processing rather than switching to 10 SPS: 10 SPS settles more slowly and worsens load-stop overshoot.
  - Seller's quick check: power the module alone at 5 V and short CK to GND. OUT+ should read ≈4.5 V to GND and DO ≈0 V.
- The Red HX711 PCB BOM (2026-06-25) lists an HX711 dual channel, an **SH1106 1.3" 128×64 I2C OLED**, an ATTINY85-20PU, an LM7805, an Arduino Nano, a stepper driver socket, and 6× B3F-4000 buttons. The firmware uses the **SSD1306** U8x8 driver, which may be a mismatch (unverified whether it matters on this display). (BOM CSV)

## Standards quick reference (from the owner's comparison of standards, not published)
- ASTM D638 Type III: narrow section 19 mm wide, 7–14 mm thick, 246 mm overall, 57 mm narrow length, **50 mm gauge length**.
- Speeds for Types I–III: **5 mm/min ±25 %**, 50 mm/min ±10 % or 500 mm/min ±10 %. Use the lowest speed that gives a break in 0.5–5 min. Nonrigid materials: 50 or 500 mm/min.
- ISO 527 / GB/T 1040: Type 1A is 10 × 4 mm with a 75 mm gauge length. The modulus is the chord from 0.05 % to 0.25 % strain, at 1 mm/min. ISO and GB/T results are interchangeable; ASTM results are not.
- ASTM D790 (flexure): span-to-depth 16:1, 5 mm-radius nose and supports, crosshead rate `R = Z·L²/(6d)` with Z = 0.01, stop at 5 % outer-fibre strain or at break. (general knowledge, (unverified) against the purchased standard)
- ASTM D695 compression uses prism or cylinder specimens, not dog-bones. (general knowledge)
- ASTM D638 Type III **distance between grips D = 115 mm** and grip-section width 29 mm. (Shimadzu D638 spec table, secondary, 2026-10-16) With L0 = 246 mm, that leaves (246 − 115)/2 = **65.5 mm of tab beyond each grip line**. (derived)
- D638 discards specimens that break at a flaw or outside the narrow section and retests them, "unless such flaws constitute a variable being studied". (general knowledge; the wording is **(unverified)** against the purchased standard, and a 2026-10-16 search found no copy of the clause)
- ASTM D3039 (composites) records each failure as a **3-letter code: failure type, area, location**. It treats breaks in the jaws, in the transition area, or within one specimen width of the jaws as **invalid**. (zwickroell.com D3039 page, secondary, 2026-10-16) This is the model for the failure codes below. D3039's own letter table was not read, so its letters aren't reused.
- **None of these standards covers a soft-skin/rigid-core printed coupon.** Report results as "D638 Type III geometry and speed", with deviations: multimaterial FFF, gross-section stress and video extensometer. (review, 2026-10-16)

## Camera strain measurement
- **Rebel T5i (700D) video:** H.264 .MOV. 1920×1080 and 1280×720 at **330 MB/min**, and 640×480 at 82.5 MB/min.
  - **Maximum 29 min 59 s per clip**, after which recording stops. Pressing the movie button starts a new file.
  - **At 4 GB the camera keeps recording without interruption into a new file.** The elapsed time blinks for ~30 s before the split, and the files must be played back separately.
  - Recording may stop early if the internal temperature rises.
  - Use an SD card of Speed Class 6 or faster, because a slower card can end recording.
  - (Canon support "Number of Recordable Still Photos and Total Movie Recording Time on Memory Cards (EOS REBEL T5i / EOS 700D)", th.canon/th/support/8201768800, and the 700D manual p. 186 via manualslib.com; 2026-10-28)
  - Frame rates: 1080p at 30/25/24 fps, 720p at 60/50 fps. (Canon Community answer, secondary, 2026-10-28; Canon's page shows them only as icons)
  - *Superseded:* the 2026-09-28 entry recorded **T5/1200D** figures, where recording stopped at 4 GB (~12 min). That doesn't apply to the T5i.
- Manual movie exposure (shutter, aperture, ISO up to 6400), AE lock and exposure compensation are available. (photographyblog.com and the-digital-picture.com reviews, secondary, 2026-09-28) Focus is locked by setting the lens to MF (general practice, **(unverified)** for this model's movie AF behaviour).
- **ASTM D638 strain accuracy:** modulus requires ASTM E83 **Class B-2**: strain error ≤ 0.0002 (**10 µm at a 50 mm gauge length**) or ±0.5 % of reading. Yield and strains up to 20 % need **Class C** (50 µm at 50 mm, or ±1 %). Above 20 %, ±10 % of reading (Shimadzu); ZwickRoell says ±20 %, so this figure is **(unverified)** against the standard. (shimadzu.com and zwickroell.com D638 pages, secondary, 2026-09-28)
- Sub-pixel registration: correlation DIC reaches 0.01–0.02 px, and feature/marker recognition is less accurate. (ScienceDirect optical-extensometer abstracts, secondary, 2026-09-28) Blender's tracker accuracy is **(unverified)**; 0.1 px is an assumption.
- Derived scale: a 100 mm FOV over 1920 px gives 0.052 mm/px, with 50 mm gauge marks 960 px apart. Two-point distance noise = √2·σ·scale → strain noise 7.4e-4 at 0.5 px, 1.5e-4 at 0.1 px, 2.9e-5 at 0.02 px. So Class B-2 (2e-4) is met only if tracking is ≤ ~0.13 px. (derived, 2026-09-28)
- Out-of-plane motion Δz gives a false strain of ≈ Δz/Z (pinhole optics). At Z ≈ 300 mm (55 mm lens, 100 mm FOV), 0.06 mm of motion uses up the whole B-2 budget, and thickness Poisson contraction of a 14 mm coupon biases strain by about ν·t/(2Z) ≈ 0.8 % of reading. (derived, 2026-09-28)
- **Why 2-D video strain is sensitive to out-of-plane motion.** A single camera measures distances in the image, and those distances are converted to mm by the magnification, which depends on the working distance Z. If the coupon moves toward or away from the lens by Δz, every distance in the image scales by about Δz/Z. The tracker can't tell that from real stretch, so it reads as a uniform false strain of ≈ Δz/Z.
  - Sutton et al. measured this for 2-D DIC. With a standard 55 mm lens, they found about **1250 µε of false strain per mm of out-of-plane motion** at their working distance. That rate is 1/Z, so it implies Z ≈ 0.8 m. At this project's Z ≈ 300 mm it is about 3300 µε per mm.
  - A **telecentric lens** keeps the magnification constant with distance, and **stereo DIC** (two cameras) measures z directly. Both largely remove the error.
  - For a single standard lens, the remedies are: keep motion in the image plane (hence the side view), increase Z, or measure Δz and correct for it.
  - (Sutton, Yan, Tiwari, Schreier & Orteu, *Optics and Lasers in Engineering* 46(10):746–757, 2008, DOI 10.1016/j.optlaseng.2008.05.005. Read from the abstract and index listings only, so secondary; 2026-10-28)
- **Poisson bias by view** (bias ≈ ν·d/(2Z), where d is the depth of the filmed face, at Z = 300 mm): side view (d = 14 mm) 0.82 % at ν = 0.35 and 1.05 % at ν = 0.45; overhead (d = 19 mm) 1.11 % and 1.43 %.
  - Both exceed B-2's ±0.5 % of reading.
  - The camera **under-reads** strain, so the modulus reads high.
  - The bias is nearly the same from run to run, so Taguchi rankings are unaffected.
  - Correct with ε_true = ε_meas / (1 − ν·d/(2Z)), using the measured Z and d. A ±10 % error in Z leaves ~0.1 % residual. Or increase Z, for example with the 55-250 lens at Z ≈ 1.2 m (~0.2 %).
  - (derived, 2026-10-28)
- **Gravity sag** of a coupon clamped at both ends over 115 mm, with its 19 mm depth vertical (I ≈ 8,000 mm⁴): under 0.001 mm with the core intact, and ~0.02 mm for skin alone at 10 MPa. Negligible in either view, and a few newtons of preload removes it. (derived, 2026-10-28)
- **Where CNC Kitchen placed Open-Pull's camera: not found.** The README says only "a standard camera", and the description of the video "Fully OPEN SOURCE Universal Test Machine!" (youtu.be/uvn-J8CbtzM) wasn't retrieved. No source specific to video extensometers on horizontal machines was found. (Phase 1 agent search, 2026-10-28)
- **Open-Pull `DataAnalysis.xlsx`** has no timestamp or sync step. Force rows are pasted 1:1 against tracked-frame rows (StressStrain!I3 = Stress!B9/area). Distance = √((W·Δx)² + (H·Δy)²) from Blender's normalized 0–1 coordinates, with W and H in M2/M3 (3804 × 684 in his file; set these to your clip size). Strain = (d − d₀)/d₀, so the mm scale cancels. (file inspection, 2026-09-28)

### Fiducials vs dots for strain (research, 2026-12-23)
Not an owner decision yet. "Fiducial" means any deliberate, precisely located reference mark, so the current dots are already simple fiducials. Coded tags (ArUco, AprilTag) add an ID and a pose.

**Measured on the owner's existing footage** (MVI_2061 = 1A_mode5_ABS2, MVI_2060 = 1A_mode5_PETG1; tracking CSVs in `test-data/`; Phase 1 agent analysis):
- Clips are 1920×1080, 29.97 fps, H.264. **Actual scale is ≈5.5–6.3 px/mm**, against the guide's ≈20 target: the 10 mm coupon is 55–56 px wide, and caliper dot spacings give 6.0 (PETG1), 6.1 (PLA3) and 6.3 (PLA2). The frame spans ≈330 mm.
- So the guide's "3.9 px/mm" for ABS2 looks wrong. It assumes dots 50 mm apart; at 5.5 px/mm they were ≈35 mm apart, and the 6.7 px rise is ≈1.2 mm, not 1.7. Strain is unaffected.
- Dot-spacing scatter (Blender): unloaded SD 0.013 px (ABS2) and 0.012 px (PETG1). Loaded, after removing a quadratic load–strain trend: 0.013, 0.015, 0.031 (PLA3) and 0.092 px (PLA2, 50 mm/min; also 0.07 px unloaded, cause unknown, video not in the repo). H.264 can make static scatter look too good.
- OpenCV template tracking (ECC) of the same dots gave the same scatter as Blender (0.011–0.016 px); a simple centroid was slightly worse (0.015–0.024 px).
- The fitted modulus depends on the tracker: ABS2 2252–2324 MPa (3 %), PETG1 1969–2094 MPa (6 %), same video and load data.
- LED on/off frames can be found automatically: ABS2 gave 456 and 1839, matching the manual values. The same simple method failed on PETG1.

**Simulation** (synthetic targets with blur and noise, 6 and 16 px/mm, 0–100 % strain, default OpenCV 5.1 settings; derived, not a physical test):
- Filled-dot centroid: 0.003–0.010 px SD. ArUco/AprilTag centre with sub-pixel corners: ≈0.04–0.22 px, roughly 10× worse. Quadrant target: 0.04–0.07 px.
- Clean tags still decoded at 100 % stretch. With ≈10 % patchy ink loss, tags mostly failed to decode, while dots were always found.
- A ragged dot's centroid offset scaled with the stretch, so it stays a fixed material point and adds no strain error while the ink stays bonded and unchanged.

**Sourced:**
- ZwickRoell PI 888 (videoXtens marking methods, 12/2014): hand-drawn dots are "not recommended for high resolution measurements (e.g. determination of tensile modulus according to ISO 527)" because they are ragged. It offers self-adhesive printed dots, usable on any specimen colour and at high elongation. It warns that marker solvents may not suit some plastics, so test case by case.
- ISO 527-1:1993 §6.3 (superseded edition, law.resource.org): gauge marks must not be scratched, punched or impressed in a way that may damage the material, and the marking medium must have no detrimental effect.
- iDICs Good Practices Guide Ed. 2 (2025-11-04): speckle features 3–5 px; stereo-DIC "strongly recommended" over 2D; for a single camera, use a long focal length and stand-off; separate marks without a solid base coat debond less under large deformation (Tip 2.40).
- No published comparison of ArUco/AprilTag strain against a contact extensometer was found (one search, 2026-12-23).
- Sharpie permanent marker solvents: n-propanol, n-butanol, diacetone alcohol (third-party SDS copies, secondary). StazOn Opaque ink: 11 % organic solvents, contains benzyl alcohol (SDS, 2021-03-10).

**Software:** opencv-python-headless 5.1.0.95 (includes `cv2.aruco`), numpy 2.5.5 and scipy 1.18.1 install and run on Python 3.14.7. `pupil-apriltags` 1.0.4.post11 installs, but its DLL fails to load. (tested in a scratch venv, 2026-12-23)

**Error budget at a 50 mm gauge (derived):** the B-2 limit of 2×10⁻⁴ is 0.06 px at 6 px/mm (300 px) and 0.16 px at 16 px/mm (800 px, a ≈120 mm wide frame). Better marks do not fix out-of-plane motion: 0.1 mm gives 2.1×10⁻⁴ at Z = 470 mm and 2.8×10⁻⁴ at Z ≈ 350 mm.

## Grips (from the upstream STEP geometry, 2026-10-16)
Source: plane and cylinder positions read from `UTM/CAD Files/Grip Block v5.1.step`, `Stationary Grip Mk3 v37.1.step` and `Moving Grip v40.1.step` (mm). These are the **upstream** parts; the owner's printed blocks may differ, so measure them **(unverified on the machine)**.
- **Grip block:** 22 × 30 × 30 mm. The clamping face is **30 × 30 mm**, and the back has a Ø12.4 × 5 mm seat for the bolt tip.
- **Each grip has two opposed blocks.** M12 holes run through both side walls (y −15…0 and 60…75), each with a captured-nut pocket (y −7.8…−1.5 and 61.5…67.8). This matches the BOM: 4 blocks, 4 M12×50 bolts, 4 M12 low nuts and 4 screw heads.
- **The block pocket is 60 mm** between walls (y 0–60), so the **maximum jaw opening ≈ 60 − 2 × 22 = 16 mm**, less two layers of 40-grit abrasive. A 14 mm coupon fits with roughly 1 mm total clearance **(unverified until measured)**. Thinner blocks (e.g. 20 mm, giving a 20 mm opening) would make loading easier.
- **The pocket is 30.2 × 30.2 mm** along the pull axis × tab width (stationary X 20–50.2, Z 59.8–90; moving X 35–65.2, Z 46.8–77). So **the jaw contact length along the coupon is 30 mm**, and a longer jaw needs new grip bodies, not just new blocks. A 30 mm jaw height covers the 29 mm tab width.
- The pull axis is X: the load-cell M16 bore (r 8.1) runs along X.
- So a Type III coupon is gripped over **30 mm of its 65.5 mm tab** at each end, not 50 mm. (derived, 2026-10-16)
- These are screw-clamp (non-self-tightening) grips. Clamp force for a friction grip is N ≈ F/(2μ), and M12 torque is T ≈ 0.2·N·d. At μ ≈ 0.5 **(unverified for 40-grit on TPU/PEBA)**: 2 kN needs ≈ 4.8 N·m per bolt, and 4 kN needs ≈ 9.6 N·m. That is a 2.3–4.6 MPa clamp pressure on the 30 × 29 mm face. (derived, 2026-10-16)

## Machine geometry and camera view (assembly CAD, 2026-10-28)
Source: the Phase 1 agent parsed the part placements in `UTM/CAD Files/Tensile Testing Machine Assembly v50.step`, which is the **stock** build. Axes: x is the pull axis, y is across the machine, z is up, with the extrusion's underside at z = 0.

**Owner's build differs from the CAD:**
- The extrusion, rail and lead screw are **200 mm longer** (see "Owner decisions").
- The grip bodies' slots are **widened from 6 mm to 16 mm** (also under "Owner decisions").
- The extra length only shifts parts along x. The y and z positions below still apply.
- Anything that depends on span, such as frame bending, will be **larger** on the owner's machine than the stock figures.

**Layout:**
- The 2060 lies flat (z 0–20, y −10…50), with its 20 mm side vertical.
- The jaws close along y with a 16 mm gap (y 12–28), and the M12 bolts run along y.
- The coupon centreline is at y = 20, z = 95. So the coupon sits on edge, with its 19 mm face vertical and its 14 mm face up.
- The lead-screw axis is at y = 20, z = 63, and the load-cell centre at z ≈ 100. Everything on the load path is centred on y = 20, so nothing is designed to push the coupon sideways.
- **The load line is 85 mm above the extrusion's centroid** (75 mm above its top). This corrects README issue 19's "40–50 mm", which matches the lead screw.

**Grip-body slots:** on the stock bodies, a 6 mm channel (walls at y 12–17 and 23–28, z ≈ 75–115) runs ~27–28 mm inward from each jaw edge. That would block a 14 mm coupon. The owner's reprinted stationary and moving grips have **16 mm** slots, so the coupon fits (owner, 2026-10-29). Whether the widened slot walls still hide the transitions from the side is **(unverified)**: check line of sight.

**Knobs and lead screw:**
- The printed **Ø77 mm grip screw heads** stick out 55–75 mm past the coupon's side face, toward a side-view camera, at z 56–133.
- With the grips 115 mm apart, they frame the 57 mm narrow section with only ~5 mm clear each side.
- The owner's knobs are **glued to the bolts with E6000** and can't be removed (owner, 2026-10-29), so side-view lights must sit high enough to clear them.
- The **Ø12 lead screw** (top at z ≈ 70) runs ~15 mm below the coupon and is in frame. Its rotating thread looks like it's moving, so keep trackers off it.

**2060 section properties:** Ix 15.65 cm⁴, **Iy 2.029 cm⁴** (weak axis, 20 mm side vertical, the axis that bends here), Wy 2.029 cm³, 1.241 kg/m, AlMgSi0.5 F25. (myaluprofil.de "Aluminum profile 20x60 groove 5 I type", secondary; the owner's brand may differ; 2026-10-28)

**Frame bending (derived, order of magnitude, stock geometry, 2026-10-28):**
- The bending moment is about 85·F, in the vertical plane.
- EI is about 1.4×10⁹ N·mm² for the extrusion alone, or up to about 3.5×10⁹ if the bolted rail acts with it.
- With the frame resting on its ends, the coupon moves vertically by roughly **0.3–0.7 mm per 500 N** (about 4× that at 2 kN). The grips rotate relative to each other by about 2–6 mrad per 500 N, which bends the coupon by about 2–5×10⁻⁴ at its top face.
- At 2 kN, the extrusion-alone outer-fibre stress is about 84 MPa.
- The printed parts' compliance is excluded. The owner's longer frame and loose bench support (owner, 2026-10-29) would both increase these figures.
- Sideways (y) sources were not quantified: lead-screw torque rolling the carriage, uneven clamp creep, and bench sway. Bending about the strong axis from 1 mm of misalignment is ~2 µm, which is negligible.
- **(unverified until measured with a dial indicator)**

**Camera view decision: side view (19 mm face), owner-confirmed 2026-10-29, subject to the machine checks.** The reasons:
- **Out-of-plane motion.** From overhead, the vertical frame bending is toward the camera: about 1–2.5×10⁻³ false strain per 500 N at Z = 300 mm, which is 5–12× the whole B-2 budget. It rises with load, so it biases the modulus. From the side, it's in the image plane and both dots move together.
- **Grip-tilt bending.** Overhead dots on the top face read axial strain plus ~2–5×10⁻⁴ of bending. Side-view dots on the mid-width centreline sit on the neutral axis and read pure axial strain. Extra dots near the top and bottom edges measure the bending.
- **Mount.** The side view uses the tripod upright with the column down, its stiffest configuration. Overhead needs the transverse column cantilevered ~25–40 cm, and any sag or creep in it is out-of-plane. 0.02 mm of creep is 6.7×10⁻⁵ of false strain, a third of B-2.
- **Poisson bias** is slightly smaller from the side (d = 14 mm against 19 mm).
- **Surface.** The side view films a printed top or bed face. Overhead films the outer wall, whose layer-line ridges run along the pull axis, so trackers can slide along them and they glint.
- **Against the side view:**
  - The knobs frame a tight window and can shadow side lights, so use high lights.
  - The lead screw is in frame.
  - Sideways coupon motion must be small.
- **Machine checks:**
  - With dial indicators on a solid PLA coupon at 100–1000 N, the side view passes if sideways motion at mid-gauge is **≤ 0.02 mm**.
  - Line of sight past the knobs and slot walls must reach ≥ 3 mm beyond each gauge dot.
  - Gauge brightness must stay steady as the moving knob passes.
- (Phase 1 agent analysis, 2026-10-28; full write-up in `Camera_Mount_Research.md`, "Phase 1 agent verification")

**Filmed face: the bed (bottom) face toward the camera**, the same face on every coupon, and record it per coupon (owner, 2026-10-29). See the caveats in `Camera_Mount_Research.md`.

## Multimaterial (soft skin / rigid core) coupon testing (review, 2026-10-16)
Review of the Phase 2 interface note (Phase 2 `KNOWLEDGE.md` → "Soft/rigid bond strength", 2026-10-16). Inputs from Phase 2: the core is a uniform δ offset of the shell on every face (δ 3–5 mm); the skin's share of axial stiffness is ≈1–10 % in TPU runs and ≈8–36 % in PEBA runs; fusion-only interface shear is 0.37–0.63 MPa (literature).
- **The grips load the core only through the skin.** Accepted.
- **Corrected gripped length (30 mm, not 50).** The fusion-only interface capacity over the jaw becomes ≈ **0.69–1.17 kN at δ 3** (62 mm perimeter × 30 mm) and ≈ **0.51–0.87 kN at δ 5** (46 × 30), against Phase 2's 1.1–2.0 and 0.85–1.45 kN. (derived, 2026-10-16)
- **Shear lag.** With a soft skin (TPU G ≈ 7 MPa), the shear-lag length inside the jaw is ≈ 40 mm for TPU 95A and ≈ 20 mm for PEBA. So shear over a 30 mm jaw is roughly uniform for TPU, and concentrated at the inner jaw edge for PEBA. Outside the jaw, skin tension transfers into the core within ≈ 5–10 mm. So the jaw length really is the bond length. (derived order-of-magnitude, assumes a core EA ≈ 2 × 10⁵ N, 2026-10-16)
- **Clean pull-out is geometrically blocked.** Because the core is offset uniformly, it is a dog-bone too: its tab is 29 − 2δ wide (23 mm at δ 3) and its neck 19 − 2δ (13 mm). The core tab cannot slide through the skin's 13 mm inner neck, so the skin shoulder wedges against the core shoulder. A tab debond therefore moves the load path to **bearing through the skin at the fillets**, rather than ending the test. Expect a **stiffness knee or step in load**, then large skin stretch between the jaw and the shoulder, ending in skin tear at the transition, core-shoulder fracture or grip slip. So the fusion-only figure is a debond-onset estimate, not a capacity. The flare is in width only; thickness is constant. (derived, 2026-10-16, **(unverified)** until coupons are tested)
- **Clamp pressure adds friction at the interface** after debond (normal pressure on the two 30 mm-long core faces). So the post-debond load depends on clamp torque, and **clamp torque must be standardized and logged**. (derived, 2026-10-16)
- **Clamp crushing:** 2–5 MPa of clamp pressure may approach the compressive strength of low-infill cores **(unverified)**, causing breaks at the grip. TPU/PEBA under clamp also creeps and relaxes the clamp, so expect grip slip partway through a test. Standard practice is to clamp, wait a few minutes, then re-tighten. (general practice, 2026-10-16)
- **Camera modulus.** In the gauge section, while the interface holds and before the core cracks, surface markers on the skin measure the **common axial strain of skin and core**. Plane sections stay plane, since the skin and core share the shoulders. So F/(A_gross·ε) is an **apparent (composite, gross-section) tensile modulus**. It is a composite value **regardless of** the skin's share, which only sets how far it is from the core value. Don't call it the core or material modulus, and don't compare it directly with TDS moduli. Back-calculating a core modulus needs a measured skin modulus and core area, and amplifies errors; it is not recommended as a primary response. (review, 2026-10-16)
- **After the first core fracture,** gauge markers straddle a hidden crack and measure skin stretch plus crack opening. Take strain at failure from the **first load drop**, synchronized with the LED. Most skins are opaque, so the core-break location usually needs **post-test sectioning**. (review, 2026-10-16)
- **Proposed failure code** (two fields per coupon, **First event** and **Final event**, each written Mode-Area-End, e.g. `C-G-U` then `S-T-M`):
  - **Mode:** **C** core fracture; **D** interface debond in the gauge without core fracture; **P** tab debond or core pull-out (wedge or bearing at the shoulder); **S** skin tear or rupture; **G** grip slip (witness line moved); **K** crushing or break inside the jaw; **N** no failure (stopped at the end criterion); **X** print defect or other.
  - **Area:** **I** inside jaw; **A** at the jaw edge (within 19 mm); **T** transition or fillet; **G** between the gauge marks; **R** rest of the narrow section; **U** unknown or not yet sectioned.
  - **End:** **M** moving grip; **S** stationary grip; **C** centre; **U** unknown.

  (proposed, 2026-10-16; the structure follows D3039)
- **Validity.** Only first events of **C** or **S** in area **G** or **R** are gauge-valid strengths. All other first events give a **censored (≥) value**: real behaviour, but fixture-dependent, since it depends on the 30 mm jaw and the clamp torque. Because the interlocking settings are studied factors, the D638 "flaw is a studied variable" exception supports keeping these coupons. Report them, flag them, and don't discard them. (review, 2026-10-16)

## Reference files
- `Open-Pull/CAD/Tools/CompressionTestJig.stl` is a compression jig starting point.
- `exportTrackingPoints.py` writes one CSV per track to a hard-coded `C:/OpenPull/tr_<clip>_<track>.csv`, and needs Blender (`bpy`). (source)
