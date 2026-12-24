"""Blender tracking CSVs + UTM logger CSV -> stress-strain workbook (.xlsx with charts).

Implements Part 5 (5a-5g) and the Part 6 checks of Blender_Strain_Tracking_Guide.md.

The script does the parts that need the raw files:
  - reads the per-track CSVs written by the guide's Part 4 export script
    (tr_<clip>_<track>.csv: clip_frame, scene_frame, x_norm, y_norm, x_px, y_px, muted),
  - reads the logger CSV (PC Time, Millis, Test Time (ms), Load (kg), Crosshead (mm), Event),
  - syncs video frames to the Nano's Millis clock with the LED frames (5d),
  - interpolates load, test time and crosshead onto every frame,
  - works out d0, the noise floor and the break time.
The workbook does the rest with live formulas (strain, depth correction, stress, modulus fit,
strength, strain at peak/break, checks). Change the blue input cells on the Summary sheet and
Excel recalculates everything, including the charts.

Needs openpyxl (already installed for py -3).

Example:
  py -3 strain_to_xlsx.py --tracks "D:\\Tests\\PLA1" --logger "...\\logs\\1A_mode5_PLA1_001_20261111_141155.csv"
        --f-on 212 --f-off 1880 --width 10.02 10.01 9.98 --thickness 4.01 4.00 4.02 --z 300 --material PLA
Anything required that you leave out is asked for at the prompt.
"""

import argparse
import csv
import glob
import math
import os
import re
import statistics
import sys
from pathlib import Path

try:
    from openpyxl import Workbook
    from openpyxl.chart import Reference, ScatterChart, Series
    from openpyxl.chart.trendline import Trendline
    from openpyxl.comments import Comment
    from openpyxl.styles import Alignment, Font, PatternFill
    from openpyxl.utils import get_column_letter
except ImportError:
    sys.exit("openpyxl is missing. Run this with  py -3  (the Python that has openpyxl).")

G = 9.80665
STOP_EVENTS = {"STOP_USER", "LOAD_STOP", "TRAVEL_STOP", "ESTOP"}
# Overture datasheets (ISO 527, 100 % infill, X-Y), from the guide's Part 6 table.
DATASHEET_E = {"PLA": 2641, "PETG": 2311, "ABS": 1685}
MODULUS_THRESHOLD_MS = 30000  # Main_Code_50mm: #define modulusThreshold 30000

# Workbook wording per test standard. The calculations are identical; only labels and notes change.
# Standard differences from Phase 2 Testing_Comparison_Summary.md.
STD_TEXT = {
    "iso": {
        "name": "ISO 527",
        "L0": "ISO 527-2 1A: 75 mm preferred (50 mm allowed for QC); 1B: 50 mm.",
        "elo": "ISO 527-1 chord window: 0.05 %.",
        "ehi": "ISO 527-1 chord window: 0.25 %.",
        "E": ("Tensile modulus E_t (5f)",
              "ISO 527-1: chord from 0.05 % to 0.25 %. Here a least-squares fit over the window (averages tracking noise)."),
        "sig": ("Tensile strength σ_m (5g)", "ISO 527: maximum stress. Peak of the logger's load (every row, not just video frames)."),
        "epsm": ("Strain at tensile strength ε_m", "Video (extensometric) strain at the last frame at or before the peak."),
        "epsb": ("Strain at break ε_b", "Video (extensometric) strain at the last frame before the dots jump at the break."),
        "ds": "Overture datasheets, ISO 527, 100 % infill, X-Y: PLA 2641, PETG 2311, ABS 1685 (ABS sheet doubtful). Blank = skip.",
        "chk": "Within ±15 % of datasheet",
    },
    "astm": {
        "name": "ASTM D638",
        "L0": "ASTM D638 Type I and Type III: 50 mm gauge length.",
        "elo": "ASTM D638: fit the initial straight part. 0.05 % by default; check the stress-strain chart.",
        "ehi": "End of the initial straight part. 0.25 % by default; edit to suit the curve.",
        "E": ("Modulus of elasticity E (5f)",
              "ASTM D638: slope of the initial linear portion. Here a least-squares fit over the window above."),
        "sig": ("Tensile strength (5g)", "ASTM D638: maximum load ÷ original minimum cross-section. Peak of the logger's load (every row)."),
        "epsm": ("Elongation at tensile strength ε_m", "Extensometer (video) strain at the last frame at or before the peak."),
        "epsb": ("Elongation at break ε_b", "Extensometer (video) strain over the gauge length, last frame before the dots jump at the break."),
        "ds": ("Overture datasheets are ISO 527, NOT ASTM D638: expect roughly 5-15 % difference in modulus "
               "(rough rule, Phase 2 Testing_Comparison_Summary.md). PLA 2641, PETG 2311, ABS 1685. Blank = skip."),
        "chk": "Within ±15 % of datasheet (ISO data: approximate)",
    },
}
NOMINAL_FPS = 29.97           # T5i 1080p "30 fps"

FONT = "Arial"
F_NORMAL = Font(name=FONT, size=10)
F_BOLD = Font(name=FONT, size=10, bold=True)
F_TITLE = Font(name=FONT, size=14, bold=True)
F_HEAD = Font(name=FONT, size=11, bold=True)
F_INPUT = Font(name=FONT, size=10, color="0000FF")
F_LINK = Font(name=FONT, size=10, color="008000")
F_NOTE = Font(name=FONT, size=9, italic=True, color="595959")
FILL_KEY = PatternFill("solid", fgColor="FFFF00")
FILL_HEAD = PatternFill("solid", fgColor="D9E1F2")


# --------------------------------------------------------------------------- input files

def read_logger(path):
    rows = []
    with open(path, newline="", encoding="utf-8-sig") as f:
        for r in csv.DictReader(f):
            try:
                rows.append({
                    "millis": int(r["Millis"]),
                    "test_ms": float(r["Test Time (ms)"]),
                    "kg": float(r["Load (kg)"]),
                    "mm": float(r["Crosshead (mm)"]),
                    "event": (r.get("Event") or "").strip(),
                })
            except (KeyError, ValueError):
                continue
    if not rows:
        sys.exit(f"No data rows in {path}. Is it a utm_logger.py test CSV?")
    on = [r for r in rows if r["event"] == "LED_ON"]
    off = [r for r in rows if r["event"] in STOP_EVENTS]
    if not on:
        sys.exit("The logger CSV has no LED_ON row (the logger started mid-test?), so the video can't be synced.")
    if not off:
        sys.exit("The logger CSV has no stop row (STOP_USER/LOAD_STOP/TRAVEL_STOP/ESTOP), so the video can't be synced.")
    return rows, on[0], off[-1]


def find_tracks(folder, clip=None):
    """Map track name -> CSV path for tr_<clip>_<track>.csv files."""
    files = glob.glob(os.path.join(folder, "tr_*.csv"))
    if not files:
        sys.exit(f"No tr_*.csv tracking files in {folder}. Run the export script in Part 4 of the guide first.")
    wanted = ["top", "bot", "top15", "bot15", "ref1", "ref2"]
    found, clips = {}, set()
    for p in files:
        stem = Path(p).stem[3:]  # drop "tr_"
        for name in wanted:
            if stem.endswith("_" + name):
                c = stem[: -len(name) - 1]
                if clip and c != clip:
                    continue
                clips.add(c)
                found.setdefault(name, []).append(p)
    if len(clips) > 1:
        sys.exit(f"Tracking files from several clips in this folder: {sorted(clips)}. Pick one with --clip.")
    found = {k: v[0] for k, v in found.items()}
    for need in ("top", "bot"):
        if need not in found:
            sys.exit(f"No '{need}' track found (expected a file ending _{need}.csv). Name the gauge tracks 'top' and 'bot' in Blender.")
    return found, (clips.pop() if clips else "")


def read_track(path, frame_col):
    pts = {}
    with open(path, newline="", encoding="utf-8-sig") as f:
        for r in csv.DictReader(f):
            try:
                if int(r.get("muted", 0) or 0):
                    continue
                pts[int(r[frame_col])] = (float(r["x_px"]), float(r["y_px"]))
            except (KeyError, ValueError):
                continue
    return pts


def dist(a, b):
    return math.hypot(a[0] - b[0], a[1] - b[1])


def pair_distance(tracks, n1, n2):
    if n1 not in tracks or n2 not in tracks:
        return {}
    a, b = tracks[n1], tracks[n2]
    return {f: dist(a[f], b[f]) for f in sorted(set(a) & set(b))}


def interp(xs, ys, x):
    """Linear interpolation on sorted xs; None outside the range."""
    import bisect
    if x < xs[0] or x > xs[-1]:
        return None
    i = bisect.bisect_left(xs, x)
    if xs[i] == x:
        return ys[i]
    x0, x1, y0, y1 = xs[i - 1], xs[i], ys[i - 1], ys[i]
    return y0 + (y1 - y0) * (x - x0) / (x1 - x0)


def d0_from(d, f_on, n):
    pre = [d[f] for f in range(f_on - n, f_on) if f in d]
    if pre:
        return statistics.fmean(pre), f"mean of {len(pre)} frame(s) {f_on - n}..{f_on - 1} (before f_on)"
    if f_on in d:
        return d[f_on], f"frame f_on ({f_on})"
    later = [f for f in sorted(d) if f >= f_on]
    if not later:
        sys.exit("Neither gauge track has a marker at or after f_on. Check f_on and the frame column.")
    return d[later[0]], f"first tracked frame after f_on ({later[0]})"


# --------------------------------------------------------------------------- prompts

def ask_number(prompt, cast=float, allow_blank=False):
    while True:
        s = input(prompt).strip()
        if not s and allow_blank:
            return None
        try:
            return cast(s)
        except ValueError:
            print("  Please type a number.")


def ask_list(prompt):
    while True:
        s = input(prompt).replace(",", " ").split()
        try:
            v = [float(x) for x in s]
            if v:
                return v
        except ValueError:
            pass
        print("  Type 1 to 3 measurements separated by spaces, e.g. 10.02 10.01 9.98")


# --------------------------------------------------------------------------- workbook helpers

def style_range(ws, ref, font=None, fill=None, fmt=None):
    for row in ws[ref]:
        for c in row:
            if font: c.font = font
            if fill: c.fill = fill
            if fmt: c.number_format = fmt


def finish_chart(ch, title, xt, yt):
    ch.title = title
    ch.x_axis.title = xt
    ch.y_axis.title = yt
    ch.roundedCorners = False
    # Without an explicit varyColors=0, Excel treats a one-series chart as "vary colours by point"
    # and lists every point in the legend (seen as an 8x13 grid of "0.0%" entries).
    ch.varyColors = False
    ch.x_axis.axPos = "b"
    ch.x_axis.delete = False
    ch.y_axis.delete = False
    ch.legend.position = "b"
    ch.legend.overlay = False
    ch.height, ch.width = 9, 16
    ch.x_axis.majorGridlines = None
    return ch


def line_series(ws, xcol, ycol, r1, r2, title, color, width=15000, marker=None):
    s = Series(Reference(ws, min_col=ycol, min_row=r1, max_row=r2),
               Reference(ws, min_col=xcol, min_row=r1, max_row=r2), title=title)
    s.smooth = False
    if marker:
        s.marker.symbol = marker
        s.marker.size = 4
        s.marker.graphicalProperties.solidFill = color
        s.marker.graphicalProperties.line.solidFill = color
        s.graphicalProperties.line.noFill = True
    else:
        s.marker.symbol = "none"
        s.graphicalProperties.line.solidFill = color
        s.graphicalProperties.line.width = width
    return s


# --------------------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description="Turn Blender tracking CSVs + a UTM logger CSV into a stress-strain workbook.")
    ap.add_argument("--tracks", help="folder with the tr_*.csv files (default: ask)")
    ap.add_argument("--clip", help="clip name, only if the folder has tracks from several clips")
    ap.add_argument("--logger", help="logger test CSV from utm_logger.py (default: ask)")
    ap.add_argument("--f-on", type=int, help="first video frame with the sync LED lit")
    ap.add_argument("--f-off", type=int, help="first video frame with the sync LED dark again")
    ap.add_argument("--frame-col", default="scene_frame", choices=["scene_frame", "clip_frame"],
                    help="which frame column of the track CSVs matches your f_on/f_off (default scene_frame)")
    ap.add_argument("--width", type=float, nargs="+", help="gauge-section width b in mm (1-3 measurements)")
    ap.add_argument("--thickness", type=float, nargs="+", help="gauge-section thickness h in mm (1-3 measurements)")
    ap.add_argument("--z", type=float, help="camera-to-coupon distance Z in mm (blank = no depth correction)")
    ap.add_argument("--nu", type=float, default=0.36, help="Poisson's ratio for the depth correction (default 0.36)")
    ap.add_argument("--depth", type=float, help="coupon dimension facing the camera, mm (default = thickness)")
    ap.add_argument("--dot-outer", type=float,
                    help="distance between the gauge dots' OUTER edges, mm (calipers). Default: ask")
    ap.add_argument("--dot-inner", type=float,
                    help="distance between the gauge dots' INNER edges, mm (optional; with --dot-outer gives the centre spacing exactly)")
    ap.add_argument("--dot-dia", type=float,
                    help="dot diameter, mm (used only when --dot-inner isn't given: centre spacing = outer - diameter)")
    ap.add_argument("--d0-frames", type=int, default=5, help="frames before f_on averaged for d0 (default 5)")
    ap.add_argument("--preload", type=float, default=0.0, help="preload tared out at start, kg (default 0)")
    ap.add_argument("--eps-lo", type=float, default=0.0005, help="modulus window start strain (default 0.0005)")
    ap.add_argument("--eps-hi", type=float, default=0.0025, help="modulus window end strain (default 0.0025)")
    ap.add_argument("--slow-ms", type=float,
                    help="only fit frames before this test time (ms). Default 30000 if the logger file name has '_mode5', else no limit")
    ap.add_argument("--break-frac", type=float, default=0.5,
                    help="break = first row after the peak where load falls below this fraction of peak (default 0.5)")
    ap.add_argument("--break-outside", action="store_true",
                    help="the coupon broke outside the gauge dots: don't report strain at break")
    ap.add_argument("--material", choices=sorted(DATASHEET_E), help="compare the modulus with the Overture datasheet")
    ap.add_argument("--standard", choices=["iso", "astm"],
                    help="test standard for the workbook's labels and notes: iso (ISO 527) or astm (ASTM D638). Default: ask (Enter = iso)")
    ap.add_argument("--out", help="output .xlsx (default: <logger name>_strain.xlsx in the tracks folder)")
    a = ap.parse_args()

    # ---- inputs, prompting for anything required that's missing
    if not a.tracks:
        a.tracks = input("Folder with the tr_*.csv tracking files: ").strip().strip('"')
    if not a.logger:
        a.logger = input("Logger test CSV: ").strip().strip('"')

    # ---- test-mode safety check (before any other prompts)
    # Modes 1, 2, 5 are tensile and supported. Modes 3, 4 are compression: the firmware logs compression
    # as negative load (Main_Code_50mm: "+ tension, - compression") and the dots move together, so the
    # tensile-only maths (max load, positive strain window, break detection) would give meaningless results.
    log, on_row, off_row = read_logger(a.logger)
    m = re.search(r"_mode(\d)", Path(a.logger).name, re.IGNORECASE)
    mode = int(m.group(1)) if m else None
    kg_all = [r["kg"] for r in log]
    looks_compression = min(kg_all) < -1.0 and abs(min(kg_all)) > 2 * max(max(kg_all), 0.0)
    warn = None
    if mode in (3, 4):
        warn = (f"The logger file name says _mode{mode}, a COMPRESSION test. This script only handles tensile tests "
                f"(modes 1, 2 and 5).")
    elif mode not in (1, 2, 5) and mode is not None:
        warn = f"The logger file name says _mode{mode}, which isn't a known test mode (1-5)."
    elif looks_compression:
        warn = (f"The load in this file is mostly negative (min {min(kg_all):.1f} kg, max {max(kg_all):.1f} kg), "
                f"which is how the firmware logs COMPRESSION. This script only handles tensile tests.")
    if warn:
        print("\n  WARNING: " + warn)
        print("  The results (strength, modulus, strain at break) would be meaningless for compression.")
        try:
            go = input("  Continue anyway? (y/N): ").strip().lower()
        except EOFError:
            go = ""
        if go not in ("y", "yes"):
            sys.exit("Stopped: not a tensile test.")
        print("  Continuing at your request. Treat the workbook as invalid.\n")
    elif mode is None:
        print("  Note: no _mode1/_mode2/_mode5 in the logger file name. Assuming a tensile test; "
              "for mode 5 add --slow-ms 30000.")

    while a.standard is None:
        s = input("Test standard: iso (ISO 527) or astm (ASTM D638) (Enter = iso): ").strip().lower()
        if s in ("", "iso", "i"):
            a.standard = "iso"
        elif s in ("astm", "a", "d638"):
            a.standard = "astm"
        else:
            print("  Type iso or astm.")
    T = STD_TEXT[a.standard]
    if a.f_on is None:
        a.f_on = ask_number("f_on (first frame with the LED lit): ", int)
    if a.f_off is None:
        a.f_off = ask_number("f_off (first frame with the LED dark again): ", int)
    if not a.width or not a.thickness:
        print("Coupon size: measure the narrow (gauge) section with calipers in 1 to 3 places along its length,\n"
              "e.g. near each dot and in the middle. Type the readings on one line separated by spaces;\n"
              "the workbook averages them.")
    if not a.width:
        a.width = ask_list("  Width b across the narrow section, mm (e.g. 10.02 10.01 9.98): ")
    if not a.thickness:
        a.thickness = ask_list("  Thickness h of the narrow section, mm (e.g. 4.01 4.00 4.02): ")
    if a.dot_outer is None:
        print("Gauge dots (optional: strain, stress and E don't need it; it only adds px/mm and elongation in mm).")
        a.dot_outer = ask_number("  Distance between the dots' OUTER edges, mm (Enter to skip): ", float, True)
        if a.dot_outer is not None and a.dot_inner is None:
            a.dot_inner = ask_number("  Distance between the dots' INNER edges, mm (Enter to skip): ", float, True)
        if a.dot_outer is not None and a.dot_inner is None and a.dot_dia is None:
            a.dot_dia = ask_number("  Dot diameter, mm (Enter = 2): ", float, True)
    gauge_len = None
    if a.dot_outer is not None:
        if a.dot_inner is None and a.dot_dia is None:
            a.dot_dia = 2.0
        if a.dot_inner is not None and a.dot_inner >= a.dot_outer:
            sys.exit("The inner-edge distance must be smaller than the outer-edge distance.")
        gauge_len = (a.dot_outer + a.dot_inner) / 2 if a.dot_inner is not None else a.dot_outer - a.dot_dia
        if gauge_len < 10:
            print(f"  WARNING: dot centre spacing {gauge_len:.2f} mm is very short. Were the distances typed in cm? "
                  f"They must be in mm (e.g. 41 not 4.1). It only affects px/mm and elongation in mm.")
    if a.z is None:
        a.z = ask_number("Camera-to-coupon distance Z, mm (Enter to skip the depth correction): ", float, True)
    if a.f_off <= a.f_on:
        sys.exit("f_off must be after f_on.")
    if a.slow_ms is None and mode == 5:
        a.slow_ms = MODULUS_THRESHOLD_MS
    for v, n in ((a.width, "width"), (a.thickness, "thickness")):
        if len(v) > 3:
            sys.exit(f"Give at most 3 {n} measurements.")

    # ---- read files (the logger was read for the mode check above)
    track_paths, clip = find_tracks(a.tracks, a.clip)
    tracks = {k: read_track(p, a.frame_col) for k, p in track_paths.items()}
    d = pair_distance(tracks, "top", "bot")
    if not d:
        sys.exit(f"The top and bot tracks share no frames in column '{a.frame_col}'.")

    m_on, m_off = on_row["millis"], off_row["millis"]
    span = (m_off - m_on) / (a.f_off - a.f_on)  # ms per frame

    def frame_ms(f):
        return m_on + (f - a.f_on) * span

    fitted_fps = 1000 / span
    d0, d0_how = d0_from(d, a.f_on, a.d0_frames)

    # logger arrays (keep only rows with strictly increasing Millis for interpolation)
    lx, lkg, lt, lmm = [], [], [], []
    for r in log:
        if lx and r["millis"] <= lx[-1]:
            continue
        lx.append(r["millis"]); lkg.append(r["kg"]); lt.append(r["test_ms"]); lmm.append(r["mm"])

    # frames inside the logged test
    frames = []
    for f in sorted(d):
        ms = frame_ms(f)
        if ms < m_on or ms > m_off:
            continue
        t = tracks
        frames.append({"f": f, "ms": ms, "test_ms": interp(lx, lt, ms), "kg": interp(lx, lkg, ms),
                       "mm": interp(lx, lmm, ms), "top": t["top"][f], "bot": t["bot"][f], "d": d[f]})
    if len(frames) < 3:
        sys.exit("Fewer than 3 tracked frames fall between f_on and f_off. Check f_on/f_off and --frame-col.")

    # break time: first row after the peak below break_frac * peak
    ipk = max(range(len(lkg)), key=lambda i: lkg[i])
    peak_kg, peak_ms = lkg[ipk], lx[ipk]
    brk_ms, brk_how, brk_drop_ms = lx[-1], "no drop found: last logger row used", None
    for i in range(ipk + 1, len(lkg)):
        if lkg[i] < a.break_frac * peak_kg:
            brk_ms, brk_how = lx[i - 1], f"last row before load fell below {a.break_frac:.0%} of peak"
            brk_drop_ms = (lx[i - 1] + lx[i]) / 2
            break

    # ---- Python results (the cross-check for the workbook formulas)
    b, h = statistics.fmean(a.width), statistics.fmean(a.thickness)
    depth = a.depth if a.depth else h
    corr = 1 / (1 - a.nu * depth / (2 * a.z)) if a.z else 1.0
    for fr in frames:
        fr["eps"] = (fr["d"] - d0) / d0 * corr
        fr["sig"] = (fr["kg"] + a.preload) * G / (b * h)
    fit = [fr for fr in frames if a.eps_lo <= fr["eps"] <= a.eps_hi
           and (a.slow_ms is None or fr["test_ms"] < a.slow_ms)]
    E = r2 = None
    if len(fit) >= 3:
        xs, ys = [fr["eps"] for fr in fit], [fr["sig"] for fr in fit]
        mx, my = statistics.fmean(xs), statistics.fmean(ys)
        sxx = sum((x - mx) ** 2 for x in xs)
        sxy = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
        syy = sum((y - my) ** 2 for y in ys)
        if sxx > 0 and syy > 0:
            E, r2 = sxy / sxx, sxy * sxy / (sxx * syy)
    sig_m = (peak_kg + a.preload) * G / (b * h)
    before_pk = [fr for fr in frames if fr["ms"] <= peak_ms]
    eps_m = before_pk[-1]["eps"] if before_pk else None
    # Video break: the first sudden jump in strain (either way) from 1 s before the load peak on.
    # At the break the dot spacing jumps: down if the halves spring back (1A_mode5_ABS2: 4.81 -> 0.83 %),
    # up if they fly apart (1A_mode5_PETG1: 6.8 -> 28.4 %). Normal frame-to-frame steps are ~0.1 %.
    vid_jump = None
    for p, q in zip(frames, frames[1:]):
        if p["ms"] >= peak_ms - 1000 and abs(q["eps"] - p["eps"]) > max(0.003, 0.3 * abs(p["eps"])):
            vid_jump = (p, q)
            break
    logger_brk_ms, logger_brk_how = brk_ms, brk_how
    if vid_jump:
        # strain at break = last frame before the jump; the break time cell is set to that frame
        brk_ms = vid_jump[0]["ms"]
        brk_how = (f"last video frame before the dots jumped at the break (frame {vid_jump[0]['f']}); "
                   f"logger: {logger_brk_how} at Millis {logger_brk_ms}")
    before_brk = [fr for fr in frames if fr["ms"] <= brk_ms]
    # Highest strain up to the break time (robust to the +-1-frame video/logger offset).
    eps_b = max(fr["eps"] for fr in before_brk) if before_brk else None

    # noise floor: coupon strain before f_on, and reference-bar strain
    pre = [(d[f] - d0) / d0 for f in sorted(d) if frame_ms(f) < m_on]
    noise_pre = statistics.stdev(pre) if len(pre) >= 5 else None
    dref = pair_distance(tracks, "ref1", "ref2")
    noise_ref = None
    if len(dref) >= 5:
        r0 = statistics.fmean([dref[f] for f in sorted(dref)[:10]])
        noise_ref = statistics.stdev([(v - r0) / r0 for v in dref.values()])
    # uniformity: 30 mm dots vs 50 mm dots, frames before the peak above half the peak strain
    # (low-strain frames would amplify the noise in d0)
    d15 = pair_distance(tracks, "top15", "bot15")
    unif = None
    if d15 and eps_m:
        d15_0, _ = d0_from(d15, a.f_on, a.d0_frames)
        ratios = [((d15[fr["f"]] - d15_0) / d15_0 * corr) / fr["eps"]
                  for fr in before_pk if fr["f"] in d15 and fr["eps"] > 0.5 * eps_m]
        unif = statistics.fmean(ratios) if ratios else None
    # break timing: frame where the video strain jumps (or the tracks end) vs the logger's load drop
    brk_gap, brk_gap_how = None, "no load drop found in the logger"
    if brk_drop_ms is not None:
        logger_brk_frame = a.f_on + (brk_drop_ms - m_on) / span
        vid_brk = None
        if vid_jump:
            vid_brk, vid_how = (vid_jump[0]["f"] + vid_jump[1]["f"]) / 2, "video strain jumped"
        if vid_brk is None and frames[-1]["ms"] < m_off - 2 * span:
            vid_brk, vid_how = frames[-1]["f"] + 0.5, "tracks ended"
        if vid_brk is not None:
            brk_gap = vid_brk - logger_brk_frame
            brk_gap_how = f"{vid_how} at frame {vid_brk:.1f}; load dropped at frame {logger_brk_frame:.1f}"
        else:
            brk_gap_how = "no strain collapse or track end found in the video"
    slow_max_eps = max((fr["eps"] for fr in frames if a.slow_ms is None or fr["test_ms"] < a.slow_ms), default=None)

    # ---- workbook
    out = Path(a.out) if a.out else Path(a.tracks) / (Path(a.logger).stem + "_strain.xlsx")
    wb = Workbook()
    ws = wb.active
    ws.title = "Summary"
    wf = wb.create_sheet("Frames")
    wl = wb.create_sheet("Logger")

    # Logger sheet
    lhead = ["Millis (ms)", "Test time (s)", "Load (kg)", "Crosshead (mm)", "Event", "Stress (MPa)"]
    wl.append(lhead)
    for r in log:
        wl.append([r["millis"], r["test_ms"] / 1000, r["kg"], r["mm"], r["event"] or None, None])
    nl = len(log) + 1
    style_range(wl, f"A1:F1", F_BOLD, FILL_HEAD)
    for c in "ABCDEF":
        wl.column_dimensions[c].width = 14
    wl.freeze_panes = "A2"

    # Summary layout
    S = {}
    ws.column_dimensions["A"].width = 38
    ws.column_dimensions["B"].width = 16
    ws.column_dimensions["C"].width = 12
    ws.column_dimensions["D"].width = 70
    ws["A1"] = f"Stress-strain from video tracking ({T['name']})"
    ws["A1"].font = F_TITLE
    ws["A2"] = (f"Standard: {T['name']} (re-run with --standard to change)   |   Logger: {Path(a.logger).name}   |   "
                f"Tracks: {Path(a.tracks).name} (clip '{clip}', {a.frame_col})")
    ws["A2"].font = F_NOTE
    ws["A3"] = ("Blue cells are inputs: edit them and everything below recalculates. Black = formulas. "
                "Steps follow Blender_Strain_Tracking_Guide.md, Part 5. Re-run the script if f_on, f_off or the tracks change.")
    ws["A3"].font = F_NOTE
    row = [5]

    def section(title):
        r = row[0]
        ws.cell(r, 1, title).font = F_HEAD
        for c in range(1, 5):
            ws.cell(r, c).fill = FILL_HEAD
        row[0] += 1

    def put(key, label, value, unit="", note="", kind="formula", fmt=None, key_cell=False):
        r = row[0]
        ws.cell(r, 1, label).font = F_NORMAL
        c = ws.cell(r, 2, value)
        c.font = {"input": F_INPUT, "formula": F_NORMAL, "link": F_LINK}[kind]
        if fmt:
            c.number_format = fmt
        if key_cell:
            c.fill = FILL_KEY
        ws.cell(r, 3, unit).font = F_NORMAL
        ws.cell(r, 4, note).font = F_NOTE
        ws.cell(r, 4).alignment = Alignment(wrap_text=False)
        S[key] = f"Summary!$B${r}"
        S[key + "_local"] = f"$B${r}"
        row[0] += 1
        return r

    section("Coupon (5e)")
    for i in range(3):
        v = a.width[i] if i < len(a.width) else None
        put(f"b{i}", f"Width b, measurement {i + 1}", v, "mm", "Gauge section. Leave blank if fewer than 3." if i == 0 else "", "input", "0.000")
    put("b", "Width b (mean)", f"=AVERAGE({S['b0_local']}:{S['b2_local']})", "mm", "", "formula", "0.000")
    for i in range(3):
        v = a.thickness[i] if i < len(a.thickness) else None
        put(f"h{i}", f"Thickness h, measurement {i + 1}", v, "mm", "", "input", "0.000")
    put("h", "Thickness h (mean)", f"=AVERAGE({S['h0_local']}:{S['h2_local']})", "mm", "", "formula", "0.000")
    put("area", "Area b × h", f"={S['b_local']}*{S['h_local']}", "mm²", "", "formula", "0.000")
    put("pre", "Preload tared out at start", a.preload, "kg", "Added back to every load (5e). From the user; 0 if the zero after the break was 0 kg.", "input", "0.00")
    put("g", "g", G, "m/s²", "Standard gravity: kg × g = N.", "input", "0.00000")

    row[0] += 1
    section("Strain and depth correction (5b, 5c)")
    put("d0", "d0, gauge distance at start", round(d0, 4), "px", f"From the script: {d0_how}. Re-run the script to change it.", "input", "0.000")
    put("nu", "Poisson's ratio ν", a.nu, "", "0.35-0.38 for PLA/PETG/ABS (general knowledge, unverified).", "input", "0.000")
    put("t", "Depth t (dimension facing the camera)", depth, "mm", "Defaults to the thickness h.", "input", "0.000")
    put("z", "Camera distance Z", a.z, "mm", "Lens front to coupon face. Blank = no depth correction.", "input", "0.0")
    put("corr", "Depth correction factor", f"=IF(N({S['z_local']})>0,1/(1-{S['nu_local']}*{S['t_local']}/(2*{S['z_local']})),1)",
        "×", "ε = ε_meas / (1 − ν·t/(2·Z)).", "formula", "0.00000")
    put("dout", "Dot distance, outer edges", a.dot_outer, "mm",
        "Optional. Calipers, outer edge to outer edge. Blank = no px/mm or elongation in mm.", "input", "0.00")
    put("din", "Dot distance, inner edges", a.dot_inner, "mm", "Optional. If given, L0 = average of outer and inner.", "input", "0.00")
    put("ddia", "Dot diameter", a.dot_dia, "mm", "Used only when the inner distance is blank: L0 = outer − diameter.", "input", "0.00")
    put("gauge", "Gauge length L0 (dot centres)",
        f"=IF(N({S['dout_local']})=0,\"\",IF(N({S['din_local']})>0,({S['dout_local']}+{S['din_local']})/2,{S['dout_local']}-N({S['ddia_local']})))",
        "mm", f"{T['L0']} Strain doesn't need it (pixel ratios cancel); used for px/mm and elongation in mm.", "formula", "0.00")
    put("pxmm", "Image scale", f"=IF(ISNUMBER({S['gauge_local']}),{S['d0_local']}/{S['gauge_local']},\"\")",
        "px/mm", "d0 ÷ L0. Guide target ≈ 20 px/mm.", "formula", "0.0")

    row[0] += 1
    section("Video sync (5d)")
    put("fon", "f_on (first frame LED lit)", a.f_on, "frame", "From the user.", "input", "0")
    put("foff", "f_off (first frame LED dark)", a.f_off, "frame", "From the user.", "input", "0")
    put("mon", "M_on (LED_ON Millis)", m_on, "ms", "From the logger CSV.", "input", "0")
    put("moff", "M_off (stop-row Millis)", m_off, "ms", f"From the logger CSV ({off_row['event']}).", "input", "0")
    put("fps", "Fitted frame rate", f"=({S['foff_local']}-{S['fon_local']})/(({S['moff_local']}-{S['mon_local']})/1000)",
        "fps", "Frame times in Frames!B were set by the script from these four values; re-run it if they change.",
        "formula", "0.000")
    put("fpsnom", "Camera frame rate", NOMINAL_FPS, "fps", "T5i 1080p '30 fps' = 29.97.", "input", "0.00")
    put("fpstol", "Allowed difference (±2 frames + 0.5 % clock)",
        f"={S['fpsnom_local']}*(2/({S['foff_local']}-{S['fon_local']})+0.005)", "fps",
        "f_on/f_off are each ±1 frame, and the Nano's clock can run off the camera's "
        "(0.18 % on 1A_mode5_ABS2). The sync corrects both; this only catches misread frames.", "formula", "0.000")

    row[0] += 1
    section("Modulus fit settings (5f)")
    put("elo", "Strain window start", a.eps_lo, "", T["elo"], "input", "0.00%")
    put("ehi", "Strain window end", a.eps_hi, "", T["ehi"], "input", "0.00%")
    put("slow", "Only frames before test time", (a.slow_ms / 1000) if a.slow_ms else None, "s",
        "Mode 5: modulusThreshold (30 s) when the speed switches. Blank = no limit.", "input", "0.0")

    # Frames sheet (needs input addresses)
    fhead = ["Frame", "Millis (ms)", "Test time (s)", "top x (px)", "top y (px)", "bot x (px)", "bot y (px)",
             "d (px)", "ε meas", "ε", "Load (kg)", "Force (N)", "Stress (MPa)", "Crosshead (mm)",
             "In fit (1/0)", "Fit ε", "Fit stress (MPa)"]
    wf.append(fhead)
    nf = len(frames) + 1
    for i, fr in enumerate(frames, start=2):
        wf.append([fr["f"], round(fr["ms"], 2), round(fr["test_ms"] / 1000, 4),
                   fr["top"][0], fr["top"][1], fr["bot"][0], fr["bot"][1],
                   f"=SQRT((D{i}-F{i})^2+(E{i}-G{i})^2)",
                   f"=(H{i}-{S['d0']})/{S['d0']}",
                   f"=I{i}*{S['corr']}",
                   round(fr["kg"], 4),
                   f"=(K{i}+{S['pre']})*{S['g']}",
                   f"=L{i}/{S['area']}",
                   round(fr["mm"], 4),
                   f"=IF(AND(J{i}>={S['elo']},J{i}<={S['ehi']},OR(N({S['slow']})=0,C{i}<{S['slow']})),1,0)",
                   f"=IF(O{i}=1,J{i},NA())",
                   f"=IF(O{i}=1,M{i},NA())"])
    style_range(wf, "A1:Q1", F_BOLD, FILL_HEAD)
    style_range(wf, f"I2:J{nf}", fmt="0.0000%")
    style_range(wf, f"P2:P{nf}", fmt="0.0000%")
    style_range(wf, f"H2:H{nf}", fmt="0.000")
    style_range(wf, f"L2:M{nf}", fmt="0.000")
    style_range(wf, f"Q2:Q{nf}", fmt="0.000")
    for i in range(1, 18):
        wf.column_dimensions[get_column_letter(i)].width = 13
    wf.freeze_panes = "B2"
    wf["S1"] = "Columns A-G and K, N are data from the script (frame times synced with f_on/f_off, load interpolated from the logger). The rest are formulas."
    wf["S1"].font = F_NOTE

    # Logger stress formula
    for i in range(2, nl + 1):
        wl.cell(i, 6, f"=(C{i}+{S['pre']})*{S['g']}/{S['area']}").number_format = "0.000"

    FR = lambda col: f"Frames!${col}$2:${col}${nf}"
    LR = lambda col: f"Logger!${col}$2:${col}${nl}"
    n_, x_, y_ = FR("O"), FR("J"), FR("M")

    row[0] += 1
    section("Results")
    put("n", "Frames in modulus fit", f"=SUM({n_})", "", "Report this with E.", "formula", "0")
    sums = (f"SUMPRODUCT({n_},{x_})", f"SUMPRODUCT({n_},{y_})", f"SUMPRODUCT({n_},{x_},{x_})",
            f"SUMPRODUCT({n_},{x_},{y_})", f"SUMPRODUCT({n_},{y_},{y_})")
    n = S["n_local"]
    sx, sy, sxx, sxy, syy = sums
    put("E", T["E"][0],
        f"=IF({n}<3,\"too few frames\",({n}*{sxy}-{sx}*{sy})/({n}*{sxx}-{sx}^2))",
        "MPa", T["E"][1], "formula", "#,##0", key_cell=True)
    put("r2", "R² of the fit",
        f"=IF({n}<3,\"\",({n}*{sxy}-{sx}*{sy})^2/(({n}*{sxx}-{sx}^2)*({n}*{syy}-{sy}^2)))",
        "", "≥ 0.99 expected in mode 5.", "formula", "0.0000")
    put("fitmax", "Highest strain in the fit", f"=SUMPRODUCT(MAX({n_}*{x_}))", "", "Less than the window end = the slow phase ended first (see guide 5f).", "formula", "0.000%")
    put("sigm", T["sig"][0], f"=MAX({LR('F')})", "MPa", T["sig"][1], "formula", "0.00", key_cell=True)
    put("pkkg", "Peak load", f"=MAX({LR('C')})", "kg", "", "formula", "0.00")
    put("pkms", "Peak time (Millis)", f"=INDEX({LR('A')},MATCH({S['pkkg_local']},{LR('C')},0))", "ms", "", "formula", "0")
    put("epsm", T["epsm"][0], f"=IFERROR(INDEX({FR('J')},MATCH({S['pkms_local']},{FR('B')},1)),\"no frame\")",
        "", T["epsm"][1], "formula", "0.00%", key_cell=True)
    put("brkms", "Break time (Millis)", brk_ms, "ms", f"From the script: {brk_how}. Edit if wrong.", "input", "0")
    put("inside", "Broke between the gauge dots?", "no" if a.break_outside else "yes", "",
        "yes / no. ε_b is only valid for a break between the dots.", "input")
    put("epsb", T["epsb"][0], f"=IF({S['inside_local']}=\"no\",\"not valid: broke outside gauge\","
        f"SUMPRODUCT(MAX(({FR('B')}<={S['brkms_local']})*{FR('J')})))",
        "", T["epsb"][1],
        "formula", "0.00%", key_cell=True)
    put("dlm", "Elongation at peak ΔL_m",
        f"=IF(AND(ISNUMBER({S['epsm_local']}),ISNUMBER({S['gauge_local']})),{S['epsm_local']}*{S['gauge_local']},\"\")",
        "mm", "ε_m × L0: stretch between the dot centres.", "formula", "0.000")
    put("dlb", "Elongation at break ΔL_b",
        f"=IF(AND(ISNUMBER({S['epsb_local']}),ISNUMBER({S['gauge_local']})),{S['epsb_local']}*{S['gauge_local']},\"\")",
        "mm", "ε_b × L0.", "formula", "0.000")

    row[0] += 1
    section("Checks (Part 6)")
    put("fpschk", "Sync: fitted fps matches the camera",
        f"=IF(ABS({S['fps_local']}-{S['fpsnom_local']})<={S['fpstol_local']},\"OK\",\"CHECK f_on/f_off\")", "",
        "Fitted fps within the allowed difference of the camera rate.", "formula")
    put("r2chk", "Modulus fit R² ≥ 0.99", f"=IF(N({S['r2_local']})>=0.99,\"OK\",\"CHECK\")", "", "Lower is normal at 50 mm/min (fewer frames).", "formula")
    put("eds", "Datasheet modulus", DATASHEET_E.get(a.material) if a.material else None, "MPa",
        T["ds"], "input", "#,##0")
    put("edsd", "E vs datasheet", f"=IF(OR(N({S['eds_local']})=0,ISTEXT({S['E_local']})),\"\",{S['E_local']}/{S['eds_local']}-1)",
        "", "", "formula", "+0.0%;-0.0%")
    put("edschk", T["chk"], f"=IF({S['edsd_local']}=\"\",\"\",IF(ABS({S['edsd_local']})<=0.15,\"OK\",\"CHECK\"))", "", "", "formula")
    put("npre", "Noise floor: coupon before f_on (SD)", round(noise_pre, 7) if noise_pre is not None else "not enough frames",
        "strain", "From the script. Target ≤ 2×10⁻⁴.", "input", "0.0E+00")
    put("nref", "Noise floor: reference bar (SD)", round(noise_ref, 7) if noise_ref is not None else "no ref1/ref2 tracks",
        "strain", "From the script. Target ≤ 2×10⁻⁴.", "input", "0.0E+00")
    put("unif", "Uniformity: ε(30 mm dots) ÷ ε(50 mm dots)", round(unif, 4) if unif is not None else "no top15/bot15 tracks",
        "", "From the script, before the peak. Should be within a few % of 1.", "input", "0.000")
    put("brkgap", "Break timing: video break − load drop", round(brk_gap, 1) if brk_gap is not None else "n/a", "frames",
        f"From the script ({brk_gap_how}). Within ±2 frames = sync is good. The best sync check.", "input", "0.0")
    put("brkchk", "Break timing within ±2 frames",
        f"=IF(ISNUMBER({S['brkgap_local']}),IF(ABS({S['brkgap_local']})<=2,\"OK\",\"CHECK f_on/f_off\"),\"\")", "", "", "formula")

    row[0] += 1
    section("Script cross-check (values computed in Python when the workbook was made)")
    put("pyE", "E", round(E, 1) if E is not None else "too few frames", "MPa", "Should equal the formula result above unless you changed inputs.", "input", "#,##0")
    put("pyr2", "R²", round(r2, 5) if r2 is not None else "", "", "", "input", "0.0000")
    put("pyn", "Frames in fit", len(fit), "", "", "input", "0")
    put("pysig", "σ_m", round(sig_m, 3), "MPa", "", "input", "0.00")
    put("pyem", "ε_m", round(eps_m, 6) if eps_m is not None else "", "", "", "input", "0.00%")
    put("pyeb", "ε_b", ("not valid" if a.break_outside else (round(eps_b, 6) if eps_b is not None else "")), "", "", "input", "0.00%")
    put("pyslow", "Highest strain before the speed switch", round(slow_max_eps, 6) if slow_max_eps is not None else "", "", "", "input", "0.000%")

    # ---- charts (Summary, column F onward)
    fr1, fr2 = 2, nf
    ch = ScatterChart()
    ch.style = 13
    ch.series.append(line_series(wf, 10, 13, fr1, fr2, "Video strain", "1F4E79"))
    finish_chart(ch, "Stress vs strain", "Strain ε", "Stress (MPa)")
    ch.x_axis.number_format = "0.0%"
    ws.add_chart(ch, "F5")

    ch = ScatterChart()
    s = line_series(wf, 16, 17, fr1, fr2, "Frames in fit", "1F4E79", marker="circle")
    s.trendline = Trendline(trendlineType="linear", dispEq=True, dispRSqr=True)
    ch.series.append(s)
    finish_chart(ch, "Modulus fit window", "Strain ε", "Stress (MPa)")
    ch.x_axis.number_format = "0.00%"
    ws.add_chart(ch, "F24")

    ch = ScatterChart()
    ch.series.append(line_series(wl, 2, 3, 2, nl, "Logger (every row)", "A6A6A6"))
    ch.series.append(line_series(wf, 3, 11, fr1, fr2, "At video frames", "C00000", marker="circle"))
    finish_chart(ch, "Load vs time (sync check)", "Test time (s)", "Load (kg)")
    ws.add_chart(ch, "F43")

    ch = ScatterChart()
    ch.series.append(line_series(wf, 3, 10, fr1, fr2, "Video strain", "548235"))
    finish_chart(ch, "Strain vs time", "Test time (s)", "Strain ε")
    ch.y_axis.number_format = "0.0%"
    ws.add_chart(ch, "F62")

    ch = ScatterChart()
    ch.series.append(line_series(wl, 4, 6, 2, nl, "Crosshead", "7F6000"))
    finish_chart(ch, "Stress vs crosshead travel (for comparison only)", "Crosshead (mm)", "Stress (MPa)")
    ws.add_chart(ch, "F81")

    ws.freeze_panes = "A5"
    wb.save(out)

    # ---- console report
    print(f"Saved {out}")
    print(f"  standard: {T['name']}; clip '{clip}', tracks: {', '.join(sorted(track_paths))}")
    print(f"  frames in test: {len(frames)}, fitted fps {fitted_fps:.3f}, d0 {d0:.2f} px ({d0_how})")
    if gauge_len:
        print(f"  gauge length L0 {gauge_len:.2f} mm -> image scale {d0 / gauge_len:.1f} px/mm (guide target ~20)")
    print(f"  E = {E:.0f} MPa, R2 {r2:.4f}, {len(fit)} frames" if E is not None else "  E: too few frames in the fit window")
    print(f"  sigma_m = {sig_m:.2f} MPa, eps_m = {eps_m:.4%}" if eps_m is not None else f"  sigma_m = {sig_m:.2f} MPa")
    if not a.break_outside and eps_b is not None:
        print(f"  eps_b = {eps_b:.4%} (break at Millis {brk_ms}: {brk_how})")
    if a.slow_ms and slow_max_eps is not None and slow_max_eps < a.eps_hi:
        print(f"  NOTE: the slow phase ended at eps = {slow_max_eps:.3%}, before the window end {a.eps_hi:.3%}.")
    fps_tol = NOMINAL_FPS * (2 / (a.f_off - a.f_on) + 0.005)
    if abs(fitted_fps - NOMINAL_FPS) > fps_tol:
        print(f"  WARNING: fitted fps {fitted_fps:.3f} is more than {fps_tol:.3f} from {NOMINAL_FPS}. Recheck f_on/f_off.")
    if brk_gap is not None:
        flag = "" if abs(brk_gap) <= 2 else "  <-- CHECK f_on/f_off"
        print(f"  break timing: video - logger = {brk_gap:+.1f} frames ({brk_gap_how}){flag}")
    print("Open it in Excel: formulas calculate on open.")


if __name__ == "__main__":
    main()
