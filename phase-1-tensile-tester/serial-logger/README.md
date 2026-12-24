# UTM serial logger

`utm_logger.py` replaces PLX-DAQ for recording tests with `Main_Code_50mm`. PLX-DAQ crashed during the first ISO 527-2 1A test (2026-11-07) and took all the data with it, because Excel keeps everything unsaved in memory. This logger writes every line to disk as soon as it arrives, so if anything crashes you lose at most the last line.

## What it records

All files go into `logs/` next to the script, unless you choose another folder with `--out`.

| File | Contents |
|---|---|
| `session_<date>_<time>_raw.txt` | Every line the Nano sent during this session, each with a PC timestamp. This includes messages, warnings and data rows. It is the backup if anything goes wrong. |
| `<name>_<NNN>_<date>_<time>.csv` | One file per test. It opens on the `LED_ON` row and closes on the stop row (`STOP_USER`, `LOAD_STOP`, `TRAVEL_STOP` or `ESTOP`). |

Test CSV columns:

```
PC Time, Millis, Test Time (ms), Load (kg), Crosshead (mm), Event
```

These are the same columns as the PLX-DAQ sheet. `Millis` is the Nano's own clock, which is what you use to sync with the video (the LED on and off rows). `PC Time` is only there for reference.

When a test ends, the logger prints a summary like this:

```
[logger] TEST END (LOAD_STOP) saved 1A_mode5_001_20261108_101500.csv
         rows 401, 5.2 s, 76.2 rows/s, gaps >30 ms: 1 (largest 60 ms), max load 120.00 kg
```

Expect about **80 rows/s** and **0 gaps**. If you get gaps, the data is still fine for most uses, but write down how many there were.

## One-time setup

1. Install pyserial for the Python that has openpyxl:
   ```
   py -3 -m pip install pyserial
   ```
2. Find the Nano's COM port: Arduino IDE → Tools → Port, or Device Manager → Ports. If the Nano is the only serial device plugged in, the logger finds it automatically.

## Running a test session

1. **Close PLX-DAQ and the Arduino Serial Monitor.** Only one program can use the COM port at a time.
2. Open a terminal in this folder and start the logger:
   ```
   cd path/to/phase-1-tensile-tester/serial-logger
   py -3 utm_logger.py --name 1A_mode5 --port COM7
   ```
   Add `--port COM5` (or whichever port it is) if you have more than one serial device.
3. **Opening the port resets the Nano, and it re-tares.** Start the logger *before* clamping the coupon, and wait for `[nano] (re)started` and the boot messages.
4. Type the firmware commands at the prompt and press Enter. They work exactly as in the Serial Monitor:

   | Type | Does |
   |---|---|
   | `mode` | Cycle the test mode (check the OLED) |
   | `tare` | Tare the load cell |
   | `up` / `down` | Jog |
   | `start`, then `y` | Start the test (`n` cancels) |
   | `stop` | Stop the test (gives a `STOP_USER` row) |

   The buttons on the machine still work too. The logger records whatever the Nano sends, however the test was started or stopped.
5. While a test runs, the console shows the load, crosshead position, row count and maximum load about twice a second. The full 80 rows/s go to the file.
6. Before the next coupon, set a new file name prefix if you want one:
   ```
   :name 1A_mode2
   ```
   Test numbers (`_001`, `_002`, …) keep counting up for the whole session.
7. When you've finished, stop the machine, then type `:quit` (or press Ctrl+C). Files are closed cleanly either way. If you try to quit during a test, it asks you to confirm.

### Logger commands

Anything that starts with `:` stays in the logger and is not sent to the Nano.

| Command | Does |
|---|---|
| `:name <text>` | Sets the prefix for the next test's CSV |
| `:status` | Shows the current file, row count, maximum load and gaps |
| `:help` | Lists the commands |
| `:quit` | Closes the files and exits |

## Things to know

- **The firmware tares at every `start`** (`scale.tare(20)` in `startTest()`). Any load from clamping the second grip is zeroed at start and won't be in the data. Before pressing start, jog the clamping load back to about 0 kg, or write down the OLED reading so you can add it back afterwards.
- **Load is logged to 0.01 kg** (about 0.1 N), because `Serial.print(value)` prints 2 decimal places by default. That's fine for 1A coupons. If you need finer resolution, change `logRow()` in the firmware to `Serial.print(value, 3)`.
- **Nothing is logged between tests.** The firmware only sends `DATA` rows while a test is running. To check idle noise or the return to zero, run a short mode-2 test with no coupon.
- **If the logger starts in the middle of a test**, it opens a CSV at the first data row it sees. The file just won't have an `LED_ON` row.
- **If the USB cable is pulled or the port drops**, the logger reports a serial error. Everything received before that is already saved. Press Enter to exit, then restart it. Restarting resets the Nano, so unload the coupon first.
- **Opening a CSV in Excel while the logger is writing to it is OK** for a finished test. For a test in progress, wait for `TEST END`.
- After an E-stop, the Nano has to be reset. The logger keeps running; it sees the reboot as `[nano] (re)started`.

## Analysing in Excel

Open the test CSV, or use Data → From Text/CSV. Then:

- Force (N) = `Load (kg)` × 9.80665
- Stress = force ÷ measured area
- Sync to video: the `LED_ON` row is the first frame with the LED lit, and the stop row is the first frame with it dark. Fit video frame number against `Millis` using those two points.

See [the strain tracking guide](../strain-tracking/Blender_Strain_Tracking_Guide.md) for the full analysis steps.
