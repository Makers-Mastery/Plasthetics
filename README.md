# Plasthetics

**A free, customizable, 3D-printed prosthetic finger, and the materials research it needs first.**

![All 27 two-material coupons, printed on a Snapmaker U1](images/all-27-coupons.jpg)

The end goal is a prosthetic finger that is more affordable, durable, accessible and useful than anything else on the market, with everything about it open source.

The idea is simple: print a stiff interior ("bones", such as PLA) and a soft exterior ("skin", such as TPU 95A) together, in one piece, on a multimaterial printer. It bends without hinges and needs little to no assembly. I've had a [working prototype](phase-3-finger/) of that structure, a wearable third thumb, since December 2023.

| Worn on a hand | Inside: PLA bones (yellow), TPU skin (red) |
|:---:|:---:|
| <img src="images/prototype-3rd-thumb.jpg" alt="The red 3rd thumb prototype worn on a hand" height="340"> | <img src="images/prototype-3rd-thumb-cross-section.jpg" alt="Slicer cross-section of the thumb" height="340"> |

Before designing the best version, I need to know how strongly a soft plastic holds onto a rigid one, and which print settings matter. I found very little published data on that, so I'm measuring it.

**Status (December 2026): foundation built, data next.** The test machine works, and all 27 coupons are printed. **None of the 27 has been tensile tested yet.**

## The four phases

| Phase | Goal | Status |
|---|---|---|
| [1. Buildout](phase-1-tensile-tester/) | Build a universal testing machine to research multimaterial prints | Built, upgraded, calibrated and shaken down |
| [2. Research](phase-2-taguchi/) | Run a 27-coupon Taguchi experiment on 13 material and print settings | All 27 coupons printed; testing next |
| [3. Application](phase-3-finger/) | Use the results to design a print-in-place prosthetic finger | Prototype of the concept; finger design planned |
| [4. Distribution](phase-4-distribution/) | Let anyone customize a finger to their body and print or order it | Concept |

## Phase 1: the machine

It pulls on a part until it breaks, and records how much force that took and how far the part stretched.

![A test bar being pulled in the tensile tester](images/tensile-test.gif)

*A shakedown test on a single-material bar. The red LED marks the start of the test, and the white dots are tracked to measure stretch.*

| Calibrating the load cell with gym weights | Camera and lighting for measuring stretch |
|:---:|:---:|
| <img src="images/load-cell-calibration.jpg" alt="Weight plates hanging from the load cell and a crane scale" height="380"> | <img src="images/camera-setup.jpg" alt="Tensile tester on a table with a camera, softbox and backdrop" height="380"> |

## Phase 2: the experiment

TPU and PLA don't bond well to each other. SnapmakerOrca's **interlocking beams** get around that by weaving the two materials together. How well that works, and which settings matter, is what the 27 coupons are for.

| Not bonding: PLA strands peel off the TPU | Interlocked: beams held in place |
|:---:|:---:|
| <img src="images/interface-not-bonding.jpg" alt="White PLA strands coming loose from black TPU" height="340"> | <img src="images/interface-interlocked.jpg" alt="White PLA beams held in a black TPU coupon" height="340"> |

![Slicer preview of three bars: no interlocking, depth 4, and depth 2](images/interlocking-depth-preview.png)

*Slicer preview, top to bottom: no interlocking, beam depth 4, beam depth 2.*

<img src="images/coupons-laid-out.jpg" alt="All 27 dog-bone coupons laid out on a table" width="420">

*All 27 coupons, each with a different mix of 13 settings.*

## Why a Snapmaker U1

Every coupon is two materials in one print. The U1 gives each material its own toolhead, so swapping between them on every layer is practical.

| My U1, with its four toolheads | A coupon partway through, with some loose PLA strands at the top |
|:---:|:---:|
| <img src="images/snapmaker-u1.jpg" alt="Snapmaker U1 with three parked toolheads and one in use" height="420"> | <img src="images/interlocking-beams-on-u1.jpg" alt="Interlocking beam layer of a coupon on the U1 print bed" height="420"> |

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
