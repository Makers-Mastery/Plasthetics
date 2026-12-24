# Guide for AI assistants

This file is for any AI coding assistant (Claude Code, Codex, Cursor, Copilot, Gemini and others) and for people who want to point one at this repo. If your tool doesn't load it automatically, ask it to read `AGENTS.md` first.

## The project

Plasthetics aims to make a free, customizable, multimaterial 3D-printed prosthetic finger: a soft skin over rigid bones, printed in one piece. It has four phases, one folder each.

| Phase | Folder | Status (2026-12-24) |
|---|---|---|
| 1. Testing machine | `phase-1-tensile-tester/` | Built and shaken down |
| 2. Materials research | `phase-2-taguchi/` | 27 coupons printed, **none tensile tested yet** |
| 3. Finger design | `phase-3-finger/` | Planned, no design files yet |
| 4. Distribution | `phase-4-distribution/` | Concept |

## Where to look

1. The phase's `README.md`: scope and current status.
2. The phase's `KNOWLEDGE.md`: sourced, dated facts, decisions and open questions. It is a working log, so later entries override earlier ones, and **(unverified)** means exactly that.
3. The phase's `AGENTS.md` (Phases 1 and 2): details about the firmware and the workbook.

## Expert roles

`.claude/agents/` holds five role prompts. Claude Code loads them as subagents. With any other tool, ask it to read the matching file and take on that role; ignore the `tools` and `model` lines at the top.

| Role | Use it for |
|---|---|
| `phase-1-buildout-expert` | Testing machine, firmware, calibration, strain from video |
| `phase-2-research-expert` | Taguchi design, analysis, U1 multimaterial printing |
| `phase-3-application-expert` | Finger design, sockets, flexures, skin contact |
| `phase-4-distribution-expert` | Onshape, website, measurement guides, licensing |
| `project-manager` | Planning and priorities across phases |

In those files, "the owner" means the person you are working for. In `KNOWLEDGE.md`, it means Elijah Hansen, whose machine, printer and decisions are described. Your own setup may differ, so check before you reuse a number.

## Rules

- **Don't invent results.** Blank means not tested. Label estimates as estimates.
- **Machine safety.** The testing machine is limited to about 2 kN by its drivetrain, not its load cell. Never raise `loadStopKg` above about 220.
- **Firmware.** The Nano and ATtiny85 sketches must agree on the 6-byte I2C packet.
- **Privacy.** Never commit names, measurements, photos, health details or consent forms of anyone who tests a finger. Never commit API keys or tokens.
- **Licenses.** Parts of this repo have different licenses. Check `LICENSE.md` before reusing or combining them. Don't copy geometry or code from Knick's Finger.
- **Not a medical device.** Don't give medical advice or make medical claims. For pain, skin damage or fit problems, point people to a clinician.
- Add new facts to the phase's `KNOWLEDGE.md` with a source and a date.

## Practical notes

- There is no build system or test suite. Read the `.xlsx` files with Python and `openpyxl`: `data_only=True` gives cached values, and without it you get formulas.
- The firmware is built in the Arduino IDE.
- `export_tracks.py` runs inside Blender.
