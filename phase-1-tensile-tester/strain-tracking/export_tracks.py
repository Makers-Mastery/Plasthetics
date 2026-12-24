# Export every tracked marker to CSV, one file per track, next to the saved .blend.
# Run it in Blender: Scripting workspace > Open > Run Script.
# Columns: clip_frame, scene_frame, x_norm, y_norm, x_px, y_px, muted
#
# Based on exportTrackingPoints.py from CNC Kitchen's Open-Pull:
#   https://github.com/CNCKitchen/Open-Pull
# Rewritten in 2026 by Elijah Hansen (Makers Mastery): handles gaps, adds frame numbers,
# pixel coordinates and the muted flag, and writes next to the .blend.
#
# SPDX-License-Identifier: GPL-3.0-only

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
