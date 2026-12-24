# Phase 1: tensile tester firmware

The active code is in `firmware/`. The CAD, PCB files and original sketches (`Main_Simplified_Code.ino`, `ATTiny_Code.ino`) are upstream, linked from `README.md`. Open-Pull's `M10`/`M12`/`M13`/`M14` serial commands do **not** apply to this machine. A 3-point bend fixture does not exist yet.

**Safety:** the drivetrain limits this machine to about 2 kN, whatever the load cell's rating. Never set `loadStopKg` above about 220, and set `calibrationFactor` for your own cell first.

**Active firmware: `Main_Code_50mm/Main_Code_50mm.ino` (Nano) and `ATTiny_Code_50mm/ATTiny_Code_50mm.ino` (ATtiny, 8 MHz) (2026-10-28).**
- The changes from the original sketches are:
  - 1/4 microstepping (J1 jumper on MS2 only)
  - fast speed = 50 mm/min (`fastSpeedMultiplier 500`)
  - an acceleration ramp on the ATtiny
  - `endstopTriggeredLevel HIGH`, for the endstop modules wired red-white-black
  - see the sketch headers and Phase 1 `KNOWLEDGE.md` for the rest

**Two-MCU architecture (gotchas):**
- The Nano (`Main_*`) does **not** step the motor. The ATTiny85 (I2C address 9) does, from a **6-byte packet** `[speed(4 bytes, big-endian long, steps/s), dir, status]` sent by `sendCommand()`. The two sketches must agree on the packet format. A failed I2C send triggers an emergency stop.
- The `*SpeedMultiplier` values are tenths of mm/min: 25 = 2.5, 50 = 5, 100 = 10 mm/min.
- Serial is **115200** baud in `Main_Code_50mm` (9600 in the original sketches).
- With `#define plxdaq`, the output is PLX-DAQ v2 Excel-logging format. Load units are **kg**, set by `calibrationFactor`. Use `serial-logger/utm_logger.py` to record it: it writes every row to disk, and PLX-DAQ crashed during use.
  - `Main_Code_50mm` (plxdaq on, 2026-11-01): `LABEL,Time,Millis,Test Time,Value,Crosshead mm,Event`, logged at the HX711's 80 SPS while the motor moves.
    - The crosshead column is modelled from the commanded speeds, mirroring the ATtiny ramp.
    - Event rows: `LED_ON` (pin-8 sync LED on, test time 0), and `STOP_USER`, `LOAD_STOP`, `TRAVEL_STOP` or `ESTOP` (LED off).
    - It also has a latched software load stop (`loadStopKg`, 150) and a travel stop (`travelLimitMm`, 50).
    - See Phase 1 `KNOWLEDGE.md` → "Pre-Phase-2 firmware update".

**Calibration workflow:** Flash `test-sketches/Updated_HX711_Calibration/Updated_HX711_Calibration.ino`, the newer version of `HX711_Calibration.ino`. It supports `<kg>`, `<kg> <raw>`, `r` to remove or replace points, `t`, `p`, and `c`, and runs a least-squares fit. Copy the resulting slope into `#define calibrationFactor` in the main sketch. `calibration/calibration.txt` logs past runs. The active value in `Main_Code_50mm` is **2193.96**, the pooled fit for the installed 2000 kg cell (2026-10-19). 8679.25, a manually adjusted version of the 8916.4482 crane-scale fit, belongs to the 500 kg spare. Earlier values are kept as commented-out `#define`s. Raising the factor lowers the kg reading.
