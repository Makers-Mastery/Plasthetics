# Blender strain tracking guide

This guide takes you from a test video to a stress-strain curve. It uses Blender's marker tracker on the two gauge dots, and syncs the result with the logger CSV through the sync LED. It is written for the ISO 527-2 1A shakedown coupons. The same steps work for the Phase 2 Type III coupons, with a different gauge length and area.

Written 2026-11-17. Blender steps checked against the Blender 4.x/5.x manual and Python API (sources at the end). **Not yet run end-to-end on a real test video.** Items marked **(unverified)** still need checking on your machine.

Updated 2026-11-17 with CNC Kitchen's own description of the method, from the original Open-Pull video (https://www.youtube.com/watch?v=uvn-J8CbtzM, about 11:00–17:40). Points taken from it are marked **[CNCK mm:ss]**.

## Overview

1. **Film the test.** The two gauge dots and the sync LED must be in frame.
2. **Find the sync frames in Blender.** These are the first frame with the LED lit (`f_on`) and the first frame with it dark again (`f_off`).
3. **Track the two gauge dots** (and any reference dots) frame by frame.
4. **Export the tracks to CSV** with the script in this guide.
5. **Match frames to the logger's `Millis` clock** using the two sync frames, and interpolate the load onto each frame.
6. **Calculate strain from the dot spacing, then stress, then modulus.**

## What you need

- **Blender 4.2 LTS or newer** (free, blender.org).
- **The test video** from the T5i (`.MOV`, 1080p).
- **The logger CSV for the same test**, for example `1A_mode5_ABS2_001_….csv`.
- **The coupon's measured width and thickness** in the gauge section.
- **The camera-to-coupon distance Z**, measured once per camera setup. It's used for the depth correction.

## Before you film


- **Two matte dots 50.0 mm apart,** centred on the coupon's mid-width line, about 2 mm across. Use white on dark coupons and black on light ones. Optionally add two spare dots at ±15 mm. CNC Kitchen used very small dots from an ink marker **[CNCK 11:50]**. He also noted that the metal flakes in a sparkle filament would work as tracking features **[CNCK 13:45]**. Still use deliberate dots, because they give a known 50 mm gauge length.
- **The sync LED in frame,** close to the coupon. That's LED1 on the PCB, or an LED on leads wired to it. CNC Kitchen's LED blinked on every load sample **[CNCK 8:00, 12:50]**. Ours stays lit for the whole test (`LED_ON` to the stop row), so only its on and off edges are used.
- **Grips aligned before filming.** The upper and lower grips must be parallel and in line, and the coupon must be clamped straight. Otherwise the coupon bends or twists, so the stress isn't purely axial and the results are invalid **[CNCK 5:50]**. Bending also moves the dots toward or away from the camera, which the 2D tracking can't see. CNC Kitchen checks that the grips are parallel with a gauge block, and uses a jig to insert the coupon straight **[CNCK 6:01]**.
- **Matte black backdrop,** softboxes at ±45°, room lights off. CNC Kitchen's only lighting advice is "make sure that everything is well lit" **[CNCK 12:00]**.
- **Camera square to the coupon.** The method assumes the dots move only in the plane of the image, so the sensor must be parallel to the coupon face and the lens axis perpendicular to it **[CNCK 11:55]**. Level the camera, centre the gauge section, and check that the coupon's edges look parallel in the frame.
- **Camera in portrait orientation** **[CNCK 11:55]**, so the frame's long side (1920 px) runs along the coupon. Fill about 90–100 mm of that long side, which gives about 20 px/mm along the gauge length. That means a macro lens or a close-focusing lens. CNC Kitchen uses a dedicated macro lens, and started with cheap macro adapter lenses **[CNCK 12:00]**.
- **Keep the dots near the centre of the frame.** Lens distortion is worst at the edges. It's small with a good macro lens and can be worse with cheap adapters. Because only small displacements are measured, a little distortion has only a minor effect **[CNCK 12:10]**.
- **Camera settings:** manual focus, image stabilisation off, 1080p at 30 fps, 1/60 s shutter, f/5.6, white balance fixed. CNC Kitchen filmed in 4K at 24 fps and said any frame rate works **[CNCK 12:32]**. The T5i tops out at 1080p, so the 20 px/mm comes from filling the frame, not from resolution.
- **Start recording before you type `start`.** Keep recording for 2 s after the LED goes off.

## Part 1: Set up the clip in Blender

1. **New file:** File → New → **VFX**. This opens the Motion Tracking workspace with the Movie Clip Editor.
2. **Open the clip:** in the Movie Clip Editor click **Open** (or Clip → Open Clip) and choose the `.MOV`.
3. **Match the timeline to the clip:** Clip → **Set Scene Frames**. This sets the scene's end frame to the clip's length.
4. **Leave the clip's Start Frame at 1** (sidebar **N** → Footage). The export script then gives frame numbers that match the timeline.
5. **Give Blender enough RAM:** Edit → Preferences → System → Memory & Limits → **Memory Cache Limit**. Raise it to about 4096–8192 MB. Press **P** (Clip → Prefetch) to load frames into memory so scrubbing and tracking are smooth.
6. **Make sure Blender lands on the right frame.** Camera files often store a wrong frame rate in their header, which can make Blender show the wrong frame when it jumps around the video. What you can do about it depends on your Blender version. Check the sidebar (N) → Footage tab → **Proxy / Timecode** panel:
   - **If the panel has a "Timecode Index" dropdown** (it's in Blender 4.2 LTS): click **Build Proxy / Timecode** (you don't need any proxy sizes), then set **Timecode Index** to **Record Run**. Blender then finds frames by the timestamps stored in the video.
   - **If there's no Timecode Index and no Record Run option** (newer versions; neither is in the Blender 5.3 manual or the current Python API, checked 2026-11-17): there's nothing to set here. Skip it and just do the check below. The panel now has only proxy sizes, Quality, Proxy Custom Directory, a **Build Proxy** button (labelled "Build Proxy/Timecode" in some versions) and Proxy Render Size. None of these is needed. Build Proxy only makes smaller preview copies of the video and doesn't affect which frame Blender shows.

   **Check, whatever your version:** near the start of the test, press **→** about 30 times. The frame number should go up by exactly 1 each press, and the image should change slightly every time, never repeating or jumping back. Do the same near the end. If it does, the clip is fine.

   **If frames repeat or jump,** convert the video to a numbered image sequence and track that instead. Every image is one exact frame, so seeking can't go wrong. With ffmpeg: `ffmpeg -i test.MOV -start_number 1 frames/f_%05d.png` (make the `frames` folder first). Then open the first PNG in the Movie Clip Editor; Blender loads the whole numbered sequence. `-start_number 1` keeps image numbers equal to Blender's frame numbers. The sync in Part 5d uses only the LED frames, so it works the same on an image sequence.
7. **Save the `.blend`** next to the video, for example `1A_mode5_ABS2.blend`. The export script saves its CSVs in the same folder.

**CNC Kitchen's preprocessing, and why this guide skips it.** He loaded only every 12th frame (one per 0.5 s load sample at 24 fps) into Photoshop, cropped to the coupon, and rendered a new video before tracking. He did this to cut tracking time and said it can be skipped **[CNCK 12:50]**. Don't use the frame thinning here: Part 5 gives every frame a time and interpolates the load onto it, so every frame is usable, and the modulus fit needs as many frames as possible. Cropping only saves time. If tracking is too slow, prefetching (step 5) usually fixes it.

## Part 2: Find the sync frames

1. Step frame by frame with **← / →** near the start of the test.
2. Write down **`f_on`**: the **first frame with the LED visibly lit**. This matches the `LED_ON` row in the logger CSV.
3. Do the same at the end. **`f_off`** is the **first frame with the LED dark again**, which matches the stop row (`STOP_USER`, `LOAD_STOP`, `TRAVEL_STOP` or `ESTOP`).
4. Use the frame number shown in Blender's timeline (the current-frame box).

Each of these is accurate to about ±1 frame (±33 ms), because the LED can switch partway through an exposure. Over a 40-second test, that error is negligible.

## Part 3: Track the dots

### 3a. Tracking settings

Set these **before** placing markers. In the Movie Clip Editor's **Toolbar (T)** → Track tab → **Tracking Settings**:

| Setting | Value | Why |
|---|---|---|
| Pattern size | About **1.5× the dot diameter in pixels** (about 60 px for a 2 mm dot at 20 px/mm) | Covers the whole dot plus a ring of background |
| Search size | About **2× the pattern size** (about 120 px) | Each dot moves less than 1 px per frame at 50 mm/min, so this is generous |
| Motion model | **Loc** (Location) | The dots only move. They don't rotate or scale noticeably |
| Match | **Keyframe** | Compares every frame to the keyframed frame, so errors don't build up from frame to frame (the drift you'd get with "Previous Frame"). The manual warns it can jump or fail if the feature deforms. A round dot stretching by a few percent is normally fine. If tracks fail, switch to Previous Frame |
| Prepass | **On** | A rough location-only pass first, then a refined pass |
| Normalize | **On** | Makes tracking insensitive to small brightness changes |
| Correlation min | **0.85** | The tracker stops instead of drifting if the match gets poor. Lower it if tracks stop too early; raise it if they slide |
| R / G / B channels | All on, or **only the channel with the most dot-to-coupon contrast** | Helps on coloured coupons |

These settings only apply to markers created after you set them. For markers you've already placed:
- change motion model, match, normalize and correlation in the sidebar (N) → Track tab → **Tracking Settings**;
- resize the pattern and search boxes by dragging their corners in the clip view.

### 3b. Place the markers

1. **Go to the first frame of the clip** (frame 1), before `f_on`. Track from the start of the clip, so every frame you'll analyse has a marker.
2. **Ctrl + left-click on the centre of each gauge dot.** That places one marker per click.
3. **Name the tracks.** Sidebar (N) → Track → name field. Use **`top`** and **`bot`** for the gauge dots. If you use them, name the spare dots `top15`/`bot15` and the reference bar dots `ref1`/`ref2`.
4. Zoom in (scroll wheel) and check that each marker's centre sits on the dot's centre. **Make the pattern box big enough to hold the whole dot,** as CNC Kitchen does **[CNCK 14:01]**. A box smaller than the dot tracks the dot's edge texture, not its centre.
5. **Optional: find the break frame first.** Scrub to the frame where the coupon breaks and note it. This tells you how far the tracks must run. Then go back to frame 1 and check that both markers are still on their dots before tracking **[CNCK 14:31]**.

(CNC Kitchen used Blender 2.7, with an **Add** button for markers and **A** pressed twice to select all **[CNCK 13:30, 14:31]**. In Blender 4.x and newer, Ctrl + left-click and a single **A** do the same.)

### 3c. Track

1. Press **A** to select all tracks.
2. Press **Ctrl + T** to track forward through the whole clip. **Alt + →** tracks one frame at a time.
3. **If a track stops** (tracking halts and the marker becomes disabled on the frame where it lost the dot), go to that frame, drag the marker back onto the dot, and press Ctrl + T again. Repeated failures usually mean poor contrast, motion blur, or a pattern size that's too small.
4. **Track to a few frames past the break.** After the coupon breaks, the dots jump and the tracks will stop. That's fine.
5. **Check the result:** scrub through. The marker centres should stay on the dot centres the whole way, especially near the peak load.
6. **Save the `.blend`.**

## Part 4: Export the tracks

Use this script instead of `Open-Pull/Documents/exportTrackingPoints.py`. The original has four problems:
- **It starts reading at frame 0.** In current Blender, clip frames start at 1, so its loop most likely ends immediately and writes **empty files** **(unverified)**.
- **It stops at the first frame without a marker,** silently dropping everything after any gap.
- **It writes no frame numbers,** so you have to assume line 1 is a particular frame.
- **It writes to a hard-coded `C:/OpenPull/` folder.** In the video, CNC Kitchen edits that path before each run and warns that it must use forward slashes **[CNCK 15:32]**. The script below writes next to the `.blend` instead, so there's no path to edit.

### The script

It's also saved as [`export_tracks.py`](export_tracks.py). It is based on CNC Kitchen's original, so it is licensed under GPL-3.0.

In Blender, switch to the **Scripting** workspace. Text → **New**, paste the script below, then press **Run Script** (the ▶ button, or Alt + P).

```python
# Export every tracked marker to CSV, one file per track, next to the saved .blend.
# Columns: clip_frame, scene_frame, x_norm, y_norm, x_px, y_px, muted
import bpy, csv, os

if not bpy.data.filepath:
    raise RuntimeError("Save the .blend first - the CSVs are written next to it.")
out_dir = os.path.dirname(bpy.data.filepath)

for clip in bpy.data.movieclips:
    w, h = clip.size
    if w == 0 or h == 0:
        print(f"Skipping {clip.name}: footage not loaded (size 0)")
        continue
    for track in clip.tracking.tracks:
        markers = sorted(track.markers, key=lambda m: m.frame)
        fname = f"tr_{bpy.path.clean_name(clip.name)}_{bpy.path.clean_name(track.name)}.csv"
        path = os.path.join(out_dir, fname)
        with open(path, "w", newline="") as f:
            wr = csv.writer(f)
            wr.writerow(["clip_frame", "scene_frame", "x_norm", "y_norm", "x_px", "y_px", "muted"])
            for m in markers:
                x, y = m.co
                wr.writerow([m.frame, m.frame + clip.frame_start - 1,
                             f"{x:.7f}", f"{y:.7f}", f"{x * w:.3f}", f"{y * h:.3f}", int(m.mute)])
        print(f"Wrote {path}: {len(markers)} markers ({w}x{h})")
```

Blender's System Console (Window → Toggle System Console) shows where each file went.

### Check the export

- **There is one CSV per track,** and each has as many rows as the frames you tracked.
- **Frame numbers match the timeline.** Pick a frame in Blender, read the marker position in the sidebar, and find the same row in the CSV. If `scene_frame` is off by one, use `clip_frame` instead and write that down. The conversion from clip frame to scene frame (`clip_frame + frame_start − 1`) is **(unverified)**.
- **`muted` = 1 rows are disabled markers.** Blender usually adds one where a track was lost. Skip them in the analysis.
- **`y` is measured up from the bottom of the frame** in Blender's coordinates. That doesn't matter for distances.

## Part 5: From tracks to stress and strain

You can do this in Excel or Python. Every frame gets one row.

### Automatic: `strain_to_xlsx.py`

`strain_to_xlsx.py` in this folder does all of 5a–5g and the Part 6 checks. It writes a workbook with charts. You need the tracking CSVs from Part 4, the logger test CSV, `f_on` and `f_off` from Part 2, and the coupon measurements.

```
cd path/to/phase-1-tensile-tester/strain-tracking
py -3 strain_to_xlsx.py --tracks "<folder with the tr_*.csv files>" --logger "<logger test CSV>" --f-on 212 --f-off 1880 --width 10.02 10.01 9.98 --thickness 4.01 4.00 4.02 --z 300 --material PLA
```

- **Anything required that you leave out, it asks for.** Run `py -3 strain_to_xlsx.py` with no options and answer the prompts.
- **Width and thickness, "up to 3 measurements":** measure the narrow section with calipers in 1–3 places along its length (near each dot and in the middle), and type them on one line separated by spaces, e.g. `10.02 10.01 9.98`. The workbook averages them. Printed coupons are rarely exactly nominal, and stress and E scale directly with the area.
- **Dot spacing (optional, Enter to skip):** strain, stress, E, σ_m, ε_m and ε_b don't need it. The script asks for the distance between the dots' **outer edges** (calipers), then optionally their **inner edges**.
  - With both, the centre spacing (gauge length L0) is their average, with no assumption about dot size.
  - Without the inner edges, L0 = outer − dot diameter (it asks; Enter = 2 mm).
  - Command-line options: `--dot-outer`, `--dot-inner`, `--dot-dia`.
  - Strain doesn't depend on L0, because the pixel ratio cancels it. L0 gives the image scale (px/mm) and the elongation in mm (ΔL = ε × L0).
- **Tracks are found by name:** `top` and `bot` are required. `top15`/`bot15` (uniformity check) and `ref1`/`ref2` (noise check) are used if present.
- **Options:**
  - `--frame-col clip_frame` if the Part 4 check showed `scene_frame` is off by one.
  - `--break-outside` if the coupon broke outside the gauge dots (ε_b is then not reported).
  - `--preload <kg>` to add back load tared out at start.
  - `--material PLA|PETG|ABS` to compare with the Overture datasheet.
  - `--standard iso|astm` sets the workbook's title, labels and notes for ISO 527 (the 1A shakedown coupons) or ASTM D638 (the Phase 2 Type III coupons). If you leave it out, the script asks (Enter = iso).
    - **The calculations are the same either way.** Only the wording changes: "Tensile modulus E_t" and the ISO chord window, or "Modulus of elasticity E", "initial linear portion" and "Elongation at break".
    - **With `astm`, the datasheet check is labelled approximate,** because the Overture datasheets are ISO 527 data.
    - **For D638,** check the stress–strain chart and set `--eps-lo`/`--eps-hi` to the straight part of the curve if it differs from 0.05–0.25 %.
  - **Test mode** is read from `_mode1` … `_mode5` in the logger file name. The logger's `:name` prefix sets this, e.g. `1A_mode5`.
    - **Tensile modes 1, 2 and 5 are supported.** In mode 5 only frames before 30 s (the speed switch) are fitted. Override with `--slow-ms`.
    - **Compression modes 3 and 4 get a warning** and a "Continue anyway? (y/N)" prompt, which stops by default. The firmware logs compression as negative load, so the tensile maths would give meaningless numbers.
    - The same warning appears for a file whose load is mostly negative, even if its name has no mode.
    - With no mode in the name, the script assumes a tensile test and prints a note. Add `--slow-ms 30000` if it was mode 5.
  - `py -3 strain_to_xlsx.py -h` lists everything.
- **Output:** `<logger name>_strain.xlsx` in the tracks folder (or `--out`).
  - **Summary:** inputs, results, checks, and 5 charts: stress–strain, the modulus fit with its trendline, load against time at every logger row and at each video frame (shows the sync is right), strain against time, and stress against crosshead travel.
  - **Frames:** one row per video frame inside the test.
  - **Logger:** every logger row.
- **The workbook uses live formulas.** Change any blue cell on the Summary sheet (width, thickness, Z, ν, preload, fit window, break time, datasheet E) and Excel recalculates strain, stress, E and the charts. If you change `f_on`, `f_off` or the tracks, re-run the script instead, because the frame times and the d0 are set by it.
- **Break time** is the last logger row before the load falls below 50 % of the peak (`--break-frac` changes the fraction). Check it on the load–time chart and edit the cell if it's wrong.
- **Sync checks:**
  - **Break timing is the main one.** It compares the frame where the video strain collapses (or the tracks end) with the frame of the logger's load drop. Within ±2 frames means the sync is good. 1A_mode5_ABS2 gave −1.2 frames.
  - **The fitted-fps check is looser.** It allows ±2 frames plus 0.5 % clock difference. The Nano's clock doesn't run exactly in step with the camera's: 1A_mode5_ABS2 fitted 30.025 fps against 29.97, a 0.18 % difference. The two-point sync corrects this, so a fitted fps slightly off 29.97 isn't an error. The check only catches a badly misread `f_on` or `f_off`.
- **Tested 2026-11-17** on synthetic tracks built from the real `1A_mode5_PLA1` and `1A_mode2_ABS1.1` logger files with a known E of 2,600 MPa. It recovered 2,596 MPa (mode 5) and 2,656 MPa (mode 2, only 39 frames). The workbook formulas matched the script's own values exactly. **First real run 2026-11-17 on 1A_mode5_ABS2.** It found the ε_b and sync-check problems fixed above.

The manual steps below are what the script does.

### 5a. Gauge distance in pixels

For each frame where both `top` and `bot` have a marker that isn't muted:

> d = √((x_px,top − x_px,bot)² + (y_px,top − y_px,bot)²)

This is the same formula as CNC Kitchen's `DataAnalysis.xlsx`, √((W·Δx)² + (H·Δy)²), written with pixel columns. The T5i's pixels are square, so the x and y pixel scales are equal.

### 5b. Engineering strain

> ε_meas = (d − d₀) / d₀

Here d₀ is the distance at frame `f_on`, or the average over the last few frames before `f_on`, which is less noisy. Because both distances are in pixels, the scale cancels: you never need to convert pixels to mm. CNC Kitchen makes the same point **[CNCK 15:55]**. He also notes that the video stress-strain curve differs noticeably from the crosshead-based one, especially in the plastic region **[CNCK 17:01]**. That's why crosshead displacement isn't used for strain.

### 5c. Depth (Poisson) correction

As the coupon stretches it also gets thinner, so the face with the dots moves slightly away from the camera and looks smaller. That makes the measured strain read slightly low. Correct for it with:

> ε = ε_meas / (1 − ν·t / (2·Z))

- ν is Poisson's ratio, about 0.35–0.38 for PLA, PETG and ABS (general knowledge, **unverified**).
- t is the coupon dimension facing toward the camera: **4 mm** for 1A.
- Z is the distance from the lens's entrance pupil to the coupon face. Measuring to the front of the lens is close enough at this distance.

At Z ≈ 300 mm this is about a **0.23 %** correction (multiply the strain by about 1.0023). It's small, but it's a consistent bias, so apply it.

### 5d. Time sync

Use the two sync frames to give every frame a time on the Nano's clock:

> Millis(f) = M_on + (f − f_on) × (M_off − M_on) / (f_off − f_on)

- M_on is the `Millis` value of the `LED_ON` row in the logger CSV.
- M_off is the `Millis` value of the stop row.

This uses no assumed frame rate. It also corrects for any drift between the camera clock and the Nano's clock. The fitted frames per second is (f_off − f_on) / ((M_off − M_on)/1000). It should be close to 29.97. If it isn't, one of the sync frames is wrong.

Then **interpolate the load** from the logger CSV (about 89 rows/s) onto each frame's `Millis`. Linear interpolation is fine.

### 5e. Stress

> σ (MPa) = load (kg) × 9.80665 / (b × h)

Use the measured gauge-section width b and thickness h in mm (mean of 3 places). Add back the preload if the zero after the break wasn't 0 kg. That offset is the load that was tared out at `start`.

### 5f. Modulus (ISO 527-1)

- Take the frames where **0.0005 ≤ ε ≤ 0.0025** (0.05 % to 0.25 % strain).
- **In mode 5, use only frames before the speed switch:** test time < `modulusThreshold`, currently 30 s.
- Fit σ against ε with a **least-squares straight line**. E is the slope in MPa.
- Report R² and the number of frames.
- ISO 527-1 also allows a chord between the two strain points. Whether it allows the regression is **unverified** against your copy of the standard. The regression is the better choice for video data because it averages the tracking noise.
- **Don't copy CNC Kitchen's modulus range.** In the video he takes the slope from the first points up to about **1.5 % strain** and gets about 3,100 MPa for PLA **[CNCK 17:32]**. That's an informal fit, not the ISO 0.05–0.25 % window. A wide window can include the start of nonlinearity, so his moduli aren't directly comparable with values from this guide.

With the current 30 s switch, PLA and PETG coupons leave the slow phase before 0.25 % strain. At the datasheet moduli (2.64 and 2.31 GPa) and the about 23 kg reached at 30 s, that's about 0.22 % for PLA and 0.24 % for PETG. Fit whatever range you have, and note it, until `modulusThreshold` is raised to 60 s.

### 5g. Strength and strain at break

- **Tensile strength σ_m** is the peak stress. **Strain at peak ε_m** is the video strain at that frame.
- **Strain at break ε_b** is the last good video strain before the break. At the break the dot spacing **jumps**, either way. It drops if the halves spring back: on 1A_mode5_ABS2 it went from 4.81 % to 0.83 %. It rises if they fly apart: on 1A_mode5_PETG1 it went from 7.3 % to 28.4 %. Take the strain at the **last frame before the jump**. `strain_to_xlsx.py` finds the jump automatically: the first frame-to-frame change larger than 0.3 % strain and 30 % of the current strain, from 1 s before the peak on. It sets the break-time cell to that frame. Don't use the logger's break time alone, because the video and logger agree only to about ±1 frame. It's only valid if the coupon broke **between the gauge dots**. A break at the fillet or shoulder (like ABS1.1) happened outside the gauge, so don't report ε_b for it.

## Part 6: Checks before you trust the numbers

| Check | How | Good result |
|---|---|---|
| Tracking noise floor | Strain on the reference bar (it doesn't stretch), or on the coupon before `f_on` | Standard deviation ≤ 2×10⁻⁴ |
| Sync | Fitted fps from 5d | Close to 29.97. Allow ±2 frames' worth plus about 0.5 % for the Nano's clock (30.025 was measured on ABS2 with a good sync). Break timing (next row) is the better test |
| Break timing | The frame where the dots jump, against the time of the sudden load drop | Within 1–2 frames |
| Uniform strain | Strain from `top15`/`bot15` (30 mm) against `top`/`bot` (50 mm) before the peak | Agree within a few percent |
| Modulus fit | R² of the 5f regression | ≥ 0.99 (mode 5). Lower at 50 mm/min, which has fewer frames |
| Against the datasheet | Overture datasheets (ISO 527, printed at 100 % infill, X-Y): PLA 2,641 ± 328 MPa, PETG 2,311 ± 92 MPa, ABS 1,685 ± 81 MPa | Within about ±15 %. The ABS datasheet's print conditions look copied from the PLA sheet, so treat it with caution |

### Frame flex

On 1A_mode5_ABS2 the frame lifted about 2 mm off the bench before the coupon broke at 165 kg (owner, 2026-11-17).

**Geometry** (owner, 2026-11-17): the rig pulls along X, the camera looks along Y at the side of the coupon, and the frame flexes along Z. So the flex shows in the video as the rig moving **up within the picture**, not toward or away from the camera.

**Effect on strain: none.** Movement within the image plane, whether a shift or a tilt, doesn't change the distance between the dots.

**What the ABS2 tracks show:**
- The gauge section rose about 6.7 px (about 1.7 mm at 3.9 px/mm).
- It tilted in the picture plane from 0.74° to 1.49°, mostly after the speed switch.
- Both dots also slid about 6–8 mm along the pull axis.
- None of this changes the dot spacing, so the ABS2 strain, E and ε values stand.

**What the flex does affect:**
- **The crosshead column.** Crosshead travel includes the frame flex and the grip slip, so crosshead-based strain was about 15.8 % at the peak against 2.2 % from the video. Use only the video strain.
- **Possible small bending.** A 0.75° tilt is a rigid rotation of the load line, and the force along the coupon changes by under 0.01 %. If the grips hold their angle while the frame flexes, though, the coupon is bent slightly near the grips. Keep the dots centred across the visible face, where bending adds no strain.
- **Machine capacity.** It flexed this much at 1.6 kN, and the Phase 2 Type III runs are expected near the ~2 kN cap. Bolting the frame to the bench reduces the flex and the stored energy released at the break.

**Out-of-plane motion would matter.** If a future setup lets the coupon move toward or away from the camera, the magnification change reads as false strain of Δz/Z. To check for it, track two dots on the stationary grip body as `ref1`/`ref2`: their spacing should stay constant.

## Troubleshooting

| Problem | Likely cause | Fix |
|---|---|---|
| The export writes empty or one-line files | The original `exportTrackingPoints.py` | Use the script in Part 4 |
| A track keeps stopping | Low contrast, motion blur, or a pattern that's too small | Raise the pattern size, use the single best colour channel, lower Correlation min a little, or check focus and lighting |
| A track slides off the dot | Correlation min too low, or matching Previous Frame | Use Keyframe matching and raise Correlation min |
| Frames jump or repeat when scrubbing | H.264 seeking | Use the Record Run timecode index if your Blender has it; otherwise convert the clip to an image sequence (Part 1, step 6) |
| Strain is noisy (σ > 2×10⁻⁴ on the reference bar) | Dots too small or soft, high ISO noise, vibration | Bigger, sharper dots; lower ISO with more light; check the tripod and the backdrop |
| Strain drifts upward with no load | The camera or tripod is creeping, or the focus is breathing | Lock everything, use manual focus, and check the reference bar |
| The machine frame visibly lifts or bows under load (about 2 mm off the bench at 165 kg on 1A_mode5_ABS2, owner 2026-11-17) | The frame rests loose on the bench and flexes under load | In this setup the flex is **within the image plane** (the rig moves up in the video), so the dot spacing and the strain are unaffected. On ABS2 the gauge rose about 1.7 mm and tilted 0.75°. It still invalidates crosshead strain and loads the frame. Bolt the frame down. See "Frame flex" above |
| Fitted fps is far from 29.97 (more than about 0.2 fps), or break timing is more than 2 frames off | A sync frame was misread | Recheck `f_on` and `f_off` frame by frame |
| Modulus is much lower than the datasheet | Dots sliding, the gauge distance including grip seating, bending | Check the reference bar and the spare-dot uniformity; check alignment |
| Strain differs between the left and right side, or the coupon visibly bows | Grips not parallel, or coupon clamped crooked | Check the grips with a gauge block and use an insertion jig **[CNCK 5:50]** |
| Strain changes across the frame or looks scaled | Camera not square to the coupon, or lens distortion near the frame edge | Square the camera to the coupon face; keep the dots near the frame centre **[CNCK 11:55, 12:10]** |
| Modulus is higher than the datasheet | No depth correction, area too small, or the coupon moving toward the camera | Apply 5c, measure the area, check alignment |

## Things still to verify

- Which Blender version removed the clip's Timecode Index / Record Run option. It's in the 4.2 LTS manual but not the 5.3 manual or the current API. Also whether recent versions still seek accurately in the T5i's `.MOV` files (the frame-step check in Part 1, step 6).

- That the original `exportTrackingPoints.py` really writes empty files in current Blender (frame 0 with clip frames starting at 1).
- The conversion from clip frame to scene frame in the export script. Check it against the timeline once (Part 4).
- The tracking noise floor of this camera setup at the ISO you'll use.
- Whether ISO 527-1 allows a regression modulus (it does allow a chord).
- Poisson's ratios for the printed materials. A small error here barely changes the 0.23 % correction.

## Sources

- Blender Manual, Movie Clip Editor → Tracking Settings (pattern and search size, motion model, Match: Keyframe vs Previous Frame, Prepass, Normalize, Correlation min): https://docs.blender.org/manual/en/latest/movie_clip/tracking/clip/toolbar/track.html and https://docs.blender.org/manual/en/2.91/movie_clip/tracking/clip/editing/track.html
- Blender Manual, Track editing (Ctrl + T track forward, Shift + Ctrl + T backward, Alt + → one frame, Ctrl + left-click to add a marker): https://docs.blender.org/manual/en/latest/movie_clip/tracking/clip/editing/track.html and https://docs.blender.org/manual/en/2.90/movie_clip/tracking/clip/editing/track.html
- Blender Manual, Clip menu (Set Scene Frames, Prefetch P): https://docs.blender.org/manual/en/dev/movie_clip/tracking/clip/editing/clip.html
- Blender Manual, Preferences → System → Memory Cache Limit: https://docs.blender.org/manual/en/4.2/editors/preferences/system.html
- Blender Manual, Proxy / Timecode (Record Run): https://docs.blender.org/manual/en/2.79/editors/movie_clip_editor/properties/proxy.html and https://docs.blender.org/manual/en/4.2/editors/clip/sidebar.html (Timecode Index: None / Record Run / Record Run No Gaps). Absent from https://docs.blender.org/manual/en/latest/editors/clip/sidebar.html (5.3) and from https://docs.blender.org/api/current/bpy.types.MovieClipProxy.html (checked 2026-11-17)
- Blender Python API: `MovieTrackingMarkers.find_frame(frame, exact=True)`, `MovieTrackingMarker.co` (normalised), `.frame`, `.mute`: https://docs.blender.org/api/current/bpy.types.MovieTrackingMarkers.html and https://docs.blender.org/api/current/bpy.types.MovieTrackingMarker.html
- Blender Python API: `MovieClip.frame_start` (default 1), `MovieClip.size`: https://docs.blender.org/api/current/bpy.types.MovieClip.html
- Overture PLA, PETG and ABS datasheets: available from Overture (not redistributed here)
- CNC Kitchen, "Fully OPEN SOURCE Universal Test Machine!" (2019-02-16), https://www.youtube.com/watch?v=uvn-J8CbtzM. Auto-captions read 2026-11-17. Source of all **[CNCK mm:ss]** points.
- CNC Kitchen Open-Pull, `Documents/exportTrackingPoints.py` and `DataAnalysis.xlsx` (gauge distance formula): https://github.com/CNCKitchen/Open-Pull
