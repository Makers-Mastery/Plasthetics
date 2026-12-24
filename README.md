# Plasthetics

**A free, customizable, 3D-printed prosthetic finger, and the materials research it needs first.**

![All 27 two-material coupons, printed on a Snapmaker U1](images/all-27-coupons.jpg)

The end goal is a prosthetic finger that is more affordable, durable, accessible and useful than anything else on the market, with everything about it open source.

The idea is simple: print a stiff interior ("bones", such as PLA) and a soft exterior ("skin", such as TPU 95A) together, in one piece, on a multimaterial printer. It bends without hinges and needs little to no assembly. I've had a [working prototype](phase-3-finger/) of that structure, a wearable third thumb, since December 2023.

Before designing the best version, I need to know how strongly a soft plastic holds onto a rigid one, and which print settings matter. I found very little published data on that, so I'm measuring it.

**Status (December 2026): foundation built, data next.** The test machine works, and all 27 coupons are printed. **None of the 27 has been tensile tested yet.**

## The four phases

| Phase | Goal | Status |
|---|---|---|
| [1. Buildout](phase-1-tensile-tester/) | Build a universal testing machine to research multimaterial prints | Built, upgraded, calibrated and shaken down |
| [2. Research](phase-2-taguchi/) | Run a 27-coupon Taguchi experiment on 13 material and print settings | All 27 coupons printed; testing next |
| [3. Application](phase-3-finger/) | Use the results to design a print-in-place prosthetic finger | Prototype of the concept; finger design planned |
| [4. Distribution](phase-4-distribution/) | Let anyone customize a finger to their body and print or order it | Concept |

## Why a Snapmaker U1

Every coupon is two materials in one print, knitted together by SnapmakerOrca's interlocking beams. The U1 gives each material its own toolhead, so swapping between them on every layer is practical.

![Interlocking beams partway through a coupon on the U1](images/interlocking-beams-on-u1.jpg)

## Reproduce it on a U1

1. Open [`Plasthetics_L27_Coupons.3mf`](phase-2-taguchi/Plasthetics_L27_Coupons.3mf) in SnapmakerOrca. It has 27 plates, one per coupon, with the settings and filament presets for each run.
2. Pick a run from the [run table](phase-2-taguchi/L27_run_table.csv) and load its two materials.
3. Dry the flexible filaments, check that the presets match your spools, then slice and print that plate.
4. Read the [printing notes](phase-2-taguchi/README.md#printing-notes-from-27-coupons) first, especially for PEBA and ABS.

## Use your own AI on this project

The repo is set up so an AI assistant can help you understand it, reproduce it or build on it.

- **Claude Code:** clone the repo and run `claude` in it. My five project subagents load automatically: one expert per phase, plus a project manager.
- **Any other assistant:** point it at [`AGENTS.md`](AGENTS.md), which explains the project, the rules and how to use the same expert roles.

Each phase also has a `KNOWLEDGE.md`, a dated and sourced log of what I've learned. AI helped write these files, and entries marked *(unverified)* haven't been checked, so check anything important.

## Credits

- **CrazyBlackStone (Xieshi)**: the [Universal Tensile Testing Machine VERSION TWO](https://github.com/CrazyBlackStone/Universal-Tensile-Testing-Machine), which my machine is built from.
- **Stefan of CNC Kitchen**: [Open-Pull](https://github.com/CNCKitchen/Open-Pull) and the Blender marker-tracking method.
- **Dani Clode**: the [Third Thumb](https://www.daniclodedesign.com/thethirdthumb), which inspired my prototype. No files from it were used.
- **Knick**: [Knick's Finger](https://www.thingiverse.com/thing:1340624), a design reference for Phase 3. No files from it are used.

Some of the code and documentation here was written with AI assistance (Claude).

## License

Different parts have different licenses. See [LICENSE.md](LICENSE.md). The testing machine's hardware design is non-commercial (CC BY-NC-SA 4.0), because the original is.

This is a research project, not a medical device.
