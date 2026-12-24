# Licenses

Copyright (c) 2026 Elijah Hansen (Makers Mastery), except where noted.

This project has several parts, and each has its own license. Full texts are in [`LICENSES/`](LICENSES/).

| Part | Files | License |
|---|---|---|
| Testing machine hardware, including my changes to it | described in `phase-1-tensile-tester/README.md`; the original CAD and PCB files are linked, not included | [CC BY-NC-SA 4.0](LICENSES/CC-BY-NC-SA-4.0.txt), inherited from CrazyBlackStone |
| Testing machine firmware (modified from CrazyBlackStone's) | `phase-1-tensile-tester/firmware/` | [GPL-3.0](LICENSES/GPL-3.0.txt), inherited from CrazyBlackStone's repository. The original sketch headers also name CC BY-NC-SA 4.0, and are kept as written |
| Blender track export script (based on CNC Kitchen's Open-Pull) | `strain-tracking/export_tracks.py`, and the same script in the tracking guide | [GPL-3.0](LICENSES/GPL-3.0.txt), inherited from Open-Pull |
| My software | `serial-logger/utm_logger.py`, `strain-tracking/strain_to_xlsx.py`, `test-sketches/` | [MIT](LICENSES/MIT.txt) |
| Test data, calibration log, Taguchi workbook, run table, print files | `test-data/`, `calibration/`, and the `.xlsx`, `.csv` and `.3mf` files in `phase-2-taguchi/` | [MIT](LICENSES/MIT.txt) |
| Guides, READMEs, literature review and photos (the two `prototype-3rd-thumb` photos are also in the MIT-licensed 3rd-Thumb repository) | all `.md` files (including `AGENTS.md`, `KNOWLEDGE.md` and the subagents in `.claude/agents/`), `images/` | [CC BY-SA 4.0](LICENSES/CC-BY-SA-4.0.txt) |
| Prosthetic finger design (Phases 3 and 4) | not published yet | Will be released under an open license, currently planned to be [CERN-OHL-W v2](LICENSES/CERN-OHL-W-2.0.txt) |

## Attribution for the machine and firmware

The files in `phase-1-tensile-tester/firmware/` are adapted from **Universal Tensile Testing Machine VERSION TWO** by **Xieshi, aka CrazyBlackStone**.

- Source: https://github.com/CrazyBlackStone/Universal-Tensile-Testing-Machine
- Write-up: https://www.instructables.com/Universal-Tensile-Testing-Machine-VERSION-TWO/
- Licenses: GPL-3.0 (repository) and CC BY-NC-SA 4.0 (sketch headers and project)
- Changes: listed in the header of each sketch, and summarised in the [Phase 1 README](phase-1-tensile-tester/README.md).

## Attribution for the track export script

`export_tracks.py` is based on `exportTrackingPoints.py` from **Open-Pull** by **CNC Kitchen**: https://github.com/CNCKitchen/Open-Pull (GPL-3.0). The changes are listed at the top of the script.

Neither author endorses this project.
