"""UTM serial logger: crash-safe replacement for PLX-DAQ for Main_Code_50mm.

Reads the Nano's serial output and writes it straight to disk, one line at a time:
  - a raw session log of every line received (PC timestamped), and
  - one CSV per test, opened at the LED_ON row and closed at the stop row
    (STOP_USER, LOAD_STOP, TRAVEL_STOP or ESTOP).
Firmware commands typed at the prompt (start, y, n, stop, tare, up, down, mode)
are sent to the Nano. Lines starting with ':' are logger commands (:help).

Needs pyserial:  py -3 -m pip install pyserial
Run:             py -3 utm_logger.py            (auto-picks the port if only one)
                 py -3 utm_logger.py --port COM5 --name 1A
"""

import argparse
import datetime as dt
import os
import sys
import threading
import time
from pathlib import Path

try:
    import serial
    import serial.tools.list_ports
except ImportError:  # pragma: no cover
    serial = None

STOP_EVENTS = {"STOP_USER", "LOAD_STOP", "TRAVEL_STOP", "ESTOP"}
CSV_HEADER = "PC Time,Millis,Test Time (ms),Load (kg),Crosshead (mm),Event\n"
GAP_MS = 30          # Millis gap counted as a dropped/late sample (80 SPS -> 12.5 ms nominal)
STATUS_EVERY_S = 0.5  # console status refresh during a test
FSYNC_EVERY_S = 1.0   # force data to the physical disk at least this often


def now_iso():
    return dt.datetime.now().isoformat(timespec="milliseconds")


def stamp():
    return dt.datetime.now().strftime("%Y%m%d_%H%M%S")


class TestLogger:
    """Turns serial lines into files. Independent of the serial port so it can be tested."""

    def __init__(self, out_dir, name="test", echo=print):
        self.out_dir = Path(out_dir)
        self.out_dir.mkdir(parents=True, exist_ok=True)
        self.name = name
        self.echo = echo
        self.lock = threading.Lock()
        self.raw = open(self.out_dir / f"session_{stamp()}_raw.txt", "a", encoding="utf-8", newline="")
        self.test_file = None
        self.test_path = None
        self.test_count = 0
        self._last_sync = time.monotonic()
        self._reset_stats()

    def _reset_stats(self):
        self.rows = 0
        self.max_kg = None
        self.last_kg = None
        self.last_mm = None
        self.last_millis = None
        self.first_millis = None
        self.gaps = 0
        self.max_gap = 0
        self._last_status = 0.0

    @property
    def in_test(self):
        return self.test_file is not None

    def _sync(self, f, force=False):
        f.flush()
        if force or time.monotonic() - self._last_sync >= FSYNC_EVERY_S:
            os.fsync(f.fileno())
            if f is not self.raw:
                os.fsync(self.raw.fileno())
            self._last_sync = time.monotonic()

    def handle_line(self, line):
        line = line.rstrip("\r\n")
        if not line:
            return
        t = now_iso()
        with self.lock:
            self.raw.write(f"{t}\t{line}\n")
            self._sync(self.raw)

            if not line.startswith("DATA,"):
                if line not in ("CLEARDATA",) and not line.startswith("LABEL,"):
                    self._print(f"[nano] {line}")
                elif line == "CLEARDATA":
                    self._print("[nano] (re)started - it re-tares on reset")
                return

            parts = line.split(",")
            # DATA,TIME,<millis>,<test ms>,<kg>,<crosshead mm>,<event>
            if len(parts) < 7:
                self._print(f"[logger] malformed row kept in raw log only: {line}")
                return
            millis, test_ms, kg, mm, event = parts[2], parts[3], parts[4], parts[5], parts[6].strip()

            if event == "LED_ON" or (not self.in_test and event == ""):
                if self.in_test:  # LED_ON while a file is open: close the old one first
                    self._close_test("(no stop row - new LED_ON)")
                self._open_test()

            self.test_file.write(f"{t},{millis},{test_ms},{kg},{mm},{event}\n")
            self._update_stats(millis, kg, mm)
            self._sync(self.test_file)

            if event == "LED_ON":
                self._print(f"[logger] TEST START -> {self.test_path.name}")
            elif event in STOP_EVENTS:
                self._close_test(event)
            elif event:
                self._print(f"[logger] event {event}")
            elif time.monotonic() - self._last_status >= STATUS_EVERY_S:
                self._last_status = time.monotonic()
                self._print(f"  {self.last_kg:8.2f} kg  {self.last_mm:7.3f} mm  rows {self.rows}"
                            f"  max {self.max_kg:.2f} kg", status=True)

    def _update_stats(self, millis, kg, mm):
        try:
            m, k, x = int(millis), float(kg), float(mm)
        except ValueError:
            return
        if self.last_millis is not None:
            gap = m - self.last_millis
            if gap > GAP_MS:
                self.gaps += 1
            self.max_gap = max(self.max_gap, gap)
        else:
            self.first_millis = m
        self.last_millis, self.last_kg, self.last_mm = m, k, x
        self.max_kg = k if self.max_kg is None else max(self.max_kg, k)
        self.rows += 1

    def _open_test(self):
        self.test_count += 1
        self.test_path = self.out_dir / f"{self.name}_{self.test_count:03d}_{stamp()}.csv"
        while self.test_path.exists():
            self.test_path = self.test_path.with_stem(self.test_path.stem + "_b")
        self.test_file = open(self.test_path, "w", encoding="utf-8", newline="")
        self.test_file.write(CSV_HEADER)
        self._reset_stats()

    def _close_test(self, reason):
        self._sync(self.test_file, force=True)
        self.test_file.close()
        span_s = ((self.last_millis or 0) - (self.first_millis or 0)) / 1000
        rate = (self.rows - 1) / span_s if span_s > 0 else 0
        self._print(
            f"[logger] TEST END ({reason}) saved {self.test_path.name}\n"
            f"         rows {self.rows}, {span_s:.1f} s, {rate:.1f} rows/s, "
            f"gaps >{GAP_MS} ms: {self.gaps} (largest {self.max_gap} ms), "
            f"max load {self.max_kg if self.max_kg is not None else float('nan'):.2f} kg")
        self.test_file = None

    def _print(self, msg, status=False):
        self.echo(msg)

    def close(self, reason="logger closed"):
        with self.lock:
            if self.in_test:
                self._close_test(f"{reason} - no stop row, test may still be running")
            self._sync(self.raw, force=True)
            self.raw.close()


def pick_port(requested):
    if requested:
        return requested
    ports = list(serial.tools.list_ports.comports())
    if len(ports) == 1:
        return ports[0].device
    if not ports:
        sys.exit("No serial ports found. Is the Nano plugged in?")
    print("Several serial ports found, choose one with --port:")
    for p in ports:
        print(f"  {p.device}  {p.description}")
    sys.exit(1)


def reader(ser, logger, stop_flag):
    buf = b""
    while not stop_flag.is_set():
        try:
            chunk = ser.read(ser.in_waiting or 1)
        except serial.SerialException as e:
            print(f"\n[logger] serial error: {e}. Files are saved. Press Enter to exit.")
            stop_flag.set()
            break
        if not chunk:
            continue
        buf += chunk
        while b"\n" in buf:
            raw, buf = buf.split(b"\n", 1)
            logger.handle_line(raw.decode("ascii", errors="replace"))


HELP = """Firmware commands (sent to the Nano): start, y, n, stop, tare, up, down, mode
Logger commands:
  :name <text>   prefix for the next test files (e.g. :name 1A_mode5)
  :status        show the current file and counts
  :help          this text
  :quit          close files and exit (stop the machine first)"""


def main():
    ap = argparse.ArgumentParser(description="Crash-safe serial logger for the UTM (Main_Code_50mm).")
    ap.add_argument("--port", help="COM port, e.g. COM5 (auto if only one port)")
    ap.add_argument("--baud", type=int, default=115200, help="must match serialBaud (115200)")
    ap.add_argument("--out", default=str(Path(__file__).resolve().parent / "logs"),
                    help="output folder (default: logs next to this script)")
    ap.add_argument("--name", default="test", help="file name prefix for test CSVs")
    args = ap.parse_args()

    if serial is None:
        sys.exit("pyserial is missing. Install it with:  py -3 -m pip install pyserial")

    port = pick_port(args.port)
    try:
        ser = serial.Serial(port, args.baud, timeout=0.1)
    except serial.SerialException as e:
        sys.exit(f"Can't open {port}: {e}\nClose PLX-DAQ, the Arduino Serial Monitor and any other program using it.")

    logger = TestLogger(args.out, args.name)
    print(f"[logger] {port} @ {args.baud}. Writing to {Path(args.out).resolve()}")
    print("[logger] Opening the port resets the Nano (it re-tares). Wait for it to boot.")
    print(HELP)

    stop_flag = threading.Event()
    t = threading.Thread(target=reader, args=(ser, logger, stop_flag), daemon=True)
    t.start()

    try:
        while not stop_flag.is_set():
            try:
                cmd = input().strip()
            except EOFError:
                break
            if not cmd:
                continue
            if cmd.startswith(":"):
                word, _, arg = cmd[1:].partition(" ")
                word = word.lower()
                if word in ("quit", "q", "exit"):
                    if logger.in_test:
                        print("[logger] A test is running. Type stop first, or :quit again within 5 s to exit anyway.")
                        t0 = time.monotonic()
                        again = input().strip().lower()
                        if again not in (":quit", ":q") or time.monotonic() - t0 > 5:
                            continue
                    break
                elif word == "name" and arg.strip():
                    logger.name = "".join(c if c.isalnum() or c in "-_." else "_" for c in arg.strip())
                    print(f"[logger] next test files: {logger.name}_NNN_<time>.csv")
                elif word == "status":
                    if logger.in_test:
                        print(f"[logger] recording {logger.test_path.name}: {logger.rows} rows, "
                              f"max {logger.max_kg} kg, gaps {logger.gaps}")
                    else:
                        print(f"[logger] idle, {logger.test_count} test(s) saved this session, prefix '{logger.name}'")
                else:
                    print(HELP)
                continue
            try:
                ser.write((cmd + "\n").encode("ascii", errors="replace"))
            except serial.SerialException as e:
                print(f"[logger] send failed: {e}")
    except KeyboardInterrupt:
        print("\n[logger] Ctrl+C")
    finally:
        stop_flag.set()
        t.join(timeout=1)
        logger.close()
        ser.close()
        print("[logger] files closed.")


if __name__ == "__main__":
    main()
