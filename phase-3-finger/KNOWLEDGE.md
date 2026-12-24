# Phase 3 Knowledge Base: Finger Development

Verified facts, numbers and decisions for Phase 3, maintained by `phase-3-application-expert`. Each entry gives its source and date. **(unverified)** marks anything not yet confirmed. **Never record volunteer-identifying information here.** See `README.md` for scope and status.

> **Public snapshot, 2026-12-24.** These are working notes in date order, so older entries can be out of date. Where this file and `README.md` disagree on status, trust the README. Personal and unrelated entries were removed. "The owner" is Elijah Hansen (Makers Mastery). Everything here is a design idea, literature note or estimate. No finger has been designed or tested yet. The full reports in `Research Reports/` aren't published. `D` and `T` numbers are the owner's internal decision and test labels.

## Owner decisions
- Design principles: multimaterial print-in-place with a flexible skin over a rigid bone; no moving parts; bending through compliance; cord (tendon) driven. (owner, 2026-09-24)
- The new finger reuses **Knick's concept only** (a wrist-linked tendon), not his geometry or code. (owner, 2026-09-24)
- Printer: **Snapmaker U1**. The earlier 3rd-Thumb was printed on a Snapmaker A350 dual extruder with TPU over PLA. (owner / 3rd-Thumb README)
- The finger design will be released under an open license, currently planned to be CERN-OHL-W v2. See `LICENSE.md`. (owner, 2026-12)
- **Deferred until the first finger CAD exists:** finger socks, the silicone–TPU patch test, the ISO 8548-3 purchase, the coatings work and socket tests T1–T5. **Still active:** the Siraya email (test reports, TPU ether/ester chemistry, PEBA data) and picking one documented filament/color for skin contact. (owner via PM review, 2026-09-29)
- **D10 skin material policy: decided 2026-09-30, to be chosen from the Phase 2 results.** PM note to weigh at that point: only TPU 95A has documented ISO 10993-5/-10/-23 and official U1 support, and the flexible-material effect is confounded with print blocks (D5). The original recommendation was TPU 95A on every skin-contact surface, with PEBA or 85A only given a large, clear Phase 2 advantage. A "PEBA skin + TPU 95A socket lining" split adds an untested TPU–PEBA bond. (Its earlier 45 vs 60 °C bed-conflict argument is obsolete now that D8 uses the slicer-default hottest-material rule.) (PM review 2026-09-29; owner 2026-09-30)
- The owner's to-do list includes a "design applied taguchi array" covering wire tubes, wire types, socket designs and tolerances, wire tip and bend enclosures, socket materials, and textures. (README)

## Knick's Finger v3.5.5 (reference only, CC BY-NC-SA 4.0)
- About 1,400 lines of OpenSCAD. Parts: socket, base, middle, tip, tip cover, bumper, plugs, wrist linkage. Mechanism: hinge pins plus a fishing-line tendon to a wrist bracelet. (`finger_v3.5.5.scad`, measurement guide)
- Measurement worksheet parameters (guide defaults, mm):

  | Parameter | Default (mm) |
  |---|---|
  | socket_width_top | 18 |
  | socket_width_bottom | 21.5 |
  | socket_depth_scallop | 21 |
  | socket_depth_top | 35 |
  | socket_depth_bottom | 27 |
  | middle_section_length | 31 |
  | tip_length | 24.5 |
  | base_extra_length | 0.5 |
  | linkage_length | 62 |

  (guide rev 0.4, p7)
- Guide findings:
  - Socket width is "the single most important measurement for comfort". Too small never works; too large can be fixed with tape.
  - Circumference is measured with medical tape, which is cut off, flattened and measured, then divided by π.
  - The socket top is typically a couple of mm smaller than the bottom, for a snug fit.

  (guide p3)
- Finger lengths come from the matching finger on the other hand, marking mid-knuckle creases with the fist closed. (guide p5)
- Knick's daily-use notes:
  - It's useful for everyday tasks and typing, but not for guitar, fine tasks, or heavy work (limited by how firmly it attaches to the stump).
  - Stump size varies with healing and swelling through the day, so he prints multiple sockets. Varying socket depth avoids repeated pressure points.
  - He cleans with hand sanitizer every couple of days and with soap and water weekly.
  - It protects sensitive nerve endings.

  (guide p4, p8)
- The guide asks people to attribute Knick and "not charge more than cost". (guide p1)

## Materials and skin contact
- Siraya Tech announced **ISO 10993-5, -10 and -23** (cytotoxicity, sensitization, irritation) certification for Flex TPU **85A, 95A**, 64D and Air. The announcement doesn't specify colors or contact duration. (siraya.tech blog, fetched 2026-09-24)
- The Flex TPU 95A TDS lists ISO 10993-5/10/23. The **85A TDS says "Not Test"**, which conflicts with the announcement, so get the certificate. (TDS files, 2026-09-24)
- No skin-contact certification was found for Siraya PEBA 95A or for Overture PLA/PETG/ABS. (review, 2026-09-24)
- Minimum for intact-skin contact: ISO 10993-5 plus ISO 10993-10 (and -23 for irritation). Colorants and additives can change the result, so the certification applies to the tested material and color. (Polymaker wiki / industry sources, 2026-09-24)
- Full report: `Research Reports/2026-09-28 Skin Safety and Socket Design/` (summary, material selection, socket design). (2026-09-28)
- **ISO 10993-1:2025** (6th ed., Nov 2025) replaced 2018. It categorizes by contact type (intact skin, mucosa, tissue, blood). Durations: limited ≤ 24 h, prolonged > 24 h–30 d, long-term > 30 d. For repeated use, duration = **calendar days from first to last use**. Genotoxicity is required for prolonged/long-term contact except with intact skin. **So a daily-worn finger is intact-skin, long-term.** (NSAI; MED Institute blog; Measurlabs; secondary, 2026-09-28)
- Siraya certification page: lists Flex TPU 85A and 95A as passing ISO 10993-5/-10/-23 "for skin contact". It gives **no lab, report number, date, colors or contact duration** (documents are in a linked Google Drive). **PEBA is not listed.** (siraya.tech/pages/certification, 2026-09-28)
- **Error in Siraya's announcement blog:** it calls ISO 10993-23 "systemic toxicity". -23 is **irritation** (systemic toxicity is -11). Rely on the reports, not the blog. The blog lists "prosthetics" among intended uses. (siraya.tech blog, 2026-09-28)
- None of the three Overture TDSs (PLA v5.1, PETG v5.2, ABS v5.1) makes any biocompatibility claim; each says "Each user is responsible for determining the safety… of OVERTURE materials". The PEBA TDS makes none either; water absorption 1.69 % (ISO 62). (TDS files, 2026-09-28)
- **Formulation matters more than polymer family.** Dejmek & Jedlička, *Sci Rep* 2026 (doi 10.1038/s41598-026-56283-1): 16 commercial filaments, 8 polymers, primary human dermal fibroblasts, 24 h and 7 d, ISO 10993-5 plus respirometry.
  - The tested FLEX/TPU was the most toxic; the tested PETG, PC and PP showed "hidden" metabolic toxicity.
  - The tested ABS, CPE, PLA and ASA were robust. A "medical-grade" ABS underperformed standard ABS.
  - The authors argue the ISO 10993-5 ≥ 70 % viability threshold is too insensitive.
  - Brands and colors are **not in the abstract**, so it can't be mapped to Siraya or Overture. (abstract via Europe PMC, 2026-09-28)
- FDA *Technical Considerations for Additive Manufactured Medical Devices* (2017): biocompatibility should reflect the **final finished device**, including post-processing. (FDA PDF via search summary, secondary, 2026-09-28)
- TPU and cleaning: IPA and ethanol cause **slight swelling**, so a brief wipe is OK but don't soak. Acetone/MEK are unsuitable. Polyether TPU resists hydrolysis (sweat) better; polyester TPU resists oils better. **Whether Siraya Flex TPU is ether- or ester-based: not found.** (Siraya chemical-resistance and oil-resistance blogs; Geosynthetics Mag.; secondary, 2026-09-28)
- On 3D-printed splint materials, surface roughness correlated with viable bacteria (r = 0.69, p = 0.04). (Clin Oral Investig study via search summary, PMC10264496, secondary, 2026-09-28)
- colorFabb varioShore TPU Prosthetic: contains silver, foams 92A→55A, 210–250 °C, skin-tone colors. **No ISO 10993 claim on its product page.** (colorfabb.us, 2026-09-28)
- Smooth-On Dragon Skin: the product page says "skin safe and certified by an independent laboratory to the **OECD TG 439**" (in-vitro skin irritation). A search summary claims ISO 10993-10 instead, which conflicts **(unverified)**. Dragon Skin 10 AF is an anti-fungal grade (pot life 20 min, cure 5 h). (smooth-on.com, 2026-09-28)
- "TPU inhibits platinum-silicone cure; PLA does not": forum/blog level **(unverified)**. Patch-test before casting silicone against TPU. (search, 2026-09-28)
- Parylene C: "conforms to USP Class VI and ISO 10993" (vendor, secondary). Menzel et al. 2024 (doi 10.1021/acsabm.4c00561) showed it reduces cytotoxic leachables from a **vat-photopolymer** PU, with barrier decline after aging. Vendors claim ~200 % elongation, but other data report cracking when folded. **No FFF data.** (Europe PMC abstract; SCS blog; 2026-09-28)
- Dymax 2000-MW light-cure adhesives/coatings passed ISO 10993-5/-10/-23 and contain no IBOA or TPO; MD 1901-M is a flexible coating with ISO 10993-5. (Dymax/Intertronics via search summary, secondary, 2026-09-28)
- Decision guidance (not an owner decision yet): socket inner surface = certified TPU 95A; rigid bone never on a skin-contact face (starting rule ≥ 2 perimeters of skin, **unverified**). Barrier fallbacks in order: textile sock → removable silicone liner → coatings (rigid parts only). (derived, 2026-09-28)
- **Interlocking beams vs thin skin (unverified in slicer):** SnapmakerOrca adds no interlocking beams within `interlocking_boundary_avoidance` cells of the outer surface (default 2; cell width = 2 × beam width). A ~1 mm finger skin therefore probably gets **no interlocking beams** at default settings. Setting avoidance to 0 may push rigid material to the surface, conflicting with the "no bone on skin-contact faces" rule. **No skin-thickness rule until Phase 2's per-run table and minimum-skin-thickness result exist**; include a thin-skin variant in the joint coupons (D4). (Phase 2 / PM slicer source reading, 2026-09-29) *Refined 2026-10-16: the keep-out is ≈ ½–1½ cells, not 2; see "Soft–rigid interfaces" below for the thresholds and the Phase 3 position.*

## Printability findings relayed from Phase 2
Source for every entry in this section: Phase 2 run-7 print-failure diagnosis, 2026-10-07 (relayed by the main session; not re-verified by Phase 3).
- **Run-7 context (observation, owner-reported):** a 246 mm long, 14 mm thick ASTM D638 Type III coupon with a 3 mm Siraya Rebound PEBA 95A skin around an Overture ABS core, printed on the Snapmaker U1 on textured PEI at a 90 °C bed, enclosed. The coupon ends peel up off the build plate about halfway through the print. (2026-10-07)
- **PEBA skin does not restrain ABS warp on a hot bed (Phase 2's judgement, not yet confirmed by a successful fix):** the ABS core shrinks and the soft PEBA foot yields and peels; Siraya gives PEBA a Vicat softening point of 92 °C, close to the 90 °C bed. Phase 2 judges **PEBA + ABS the hardest of the nine material pairs to print for long parts**. A finger is much shorter, so the effect scales down. (2026-10-07)
- **The skin, not the bone, touches the bed (observation from the run-7 geometry):** the first 15 of 70 layers are all PEBA. Build plate and adhesive choices should therefore be made for the skin material. (2026-10-07)
- **Print orientation sets the interlocking beam angle relative to the part (Phase 2's reading of the slicer behaviour, unverified by test):** interlocking direction is laid out in plate coordinates, so the finger's print orientation has to be fixed as part of the design. (2026-10-07)

Source for the entries below: Phase 2 PEBA-jamming diagnosis, 2026-10-07 (relayed by the main session; not re-verified by Phase 3).
- **U1 default toolchange retraction is 10 mm, and the owner's PEBA presets inherit it.** Siraya Tech's U1 article names that default as the usual cause of flexible-filament jams on this printer and recommends 0 to 4 mm. (Verified by Phase 2 against the Siraya article: https://siraya.tech/blogs/news/fixing-tpu-jams-on-snapmaker-u1-professional-settings-for-stable-24h-flexible-printing; 2026-10-07)
- **Repeated PEBA jams in the toolhead (observation, owner-reported).** That the 10 mm toolchange retraction is the cause on this machine is **Phase 2's judgement, not yet confirmed by a fix**. (2026-10-07)
- **Implication for Phase 3 (Phase 2's judgement):** any PEBA or TPU skin printed on the U1 gets the same 10 mm toolchange retraction unless overridden, so the finger print profile should carry a reduced value (`filament_retract_length_toolchange`, about 2 mm) from the start. (2026-10-07)

## Soft–rigid interfaces (Phase 2 literature review, reviewed 2026-10-16)
Source review: `phase-2-taguchi/Literature_Review.md` (2026-09-28, integrated 2026-10-16) and Phase 2 `KNOWLEDGE.md` → "Soft/rigid bond strength" and → Slicer.

**Relayed facts (Phase 2, relayed 2026-10-16, not re-verified by Phase 3):**
- Fusion-only PLA + TPU 98A shear ≈ **0.37–0.39 MPa** (Brancewicz-Steinmetz, Sawicki & Byczkowska, *Materials* 14:6464, 2021; full text per Phase 2). No equivalent data for Siraya TPU or for PETG/ABS × TPU.
- Encapsulation (one material fully surrounding the other) gave the highest UTS of the joint types tested for Tough PLA + TPU; overlap and T-shapes bonded most robustly (Dairabayeva, Perveen & Talamona, *RPJ* 29(11), 2023; abstract only).
- Slicer interlocking (Cura, 0.8 mm × 2 layers) in 3-point bend: PLA/TPU peak load only **+15 %**, but plain panels delaminated and interlocked ones did not (Elhassan et al., *Polymers* 18(1):94; full text per Phase 2).
- Hand-prosthesis study (PLA and ABS × TPU 85A/98A, 3-point bend): PLA–TPU 85A transferred force best; a structured "sandwich" interface stopped delamination (Brancewicz-Steinmetz et al., *3DP&AM*, doi 10.1089/3dp.2023.0210; abstract only). Its ≈ 90 N figures are secondary **(unverified)**. Static bend only, no fatigue, brands unknown.
- **No data on PEBA bonding to PLA, PETG or ABS**; the L27 PEBA runs will be the first.
- "On edge" printing (interface plane vertical) gave up to **+389 % interfacial toughness** over flat for PLA/TPU (Farràs-Tasias et al., *npj Adv. Manuf.* 3:14, 2026, doi 10.1038/s44334-026-00075-y). Secondary **(unverified)**: Phase 3 confirmed on 2026-10-16 that the DOI resolves to nature.com, but the article is behind a login and was not read.
- SnapmakerOrca thresholds from Phase 2's Python port of the interlocking voxel logic (**unverified until a slicer preview**). Continuous side beams need a skin of about:
  - **3.5–4.0 × beam width at boundary avoidance 2** (≈ 2.8–3.2 mm at 0.8 mm),
  - 2.5–2.75 × beam width at avoidance 1,
  - any thickness at avoidance 0. At 0, though, rigid beams reach the outer surface unless the skin is thicker than ≈ 2.5 / 4 / 4.25 × beam width (interlocking depth 1 / 2 / 3), i.e. ≈ 2.0 / 3.2 / 3.4 mm at 0.8 mm.
- The interlocking band is ≈ `interlocking_depth` cells wide, centred on the interface (cell = 2 × beam width), and is a 50/50 mix of the two materials. (Phase 2 `KNOWLEDGE.md` → Slicer, from slicer source)

**Phase 3 assessment (derived 2026-10-16; engineering judgement, untested):**
- **Load path.** The bone is interrupted at each knuckle, so every pinch, grip and tendon load crosses from bone to skin to bone through the interface at the **bone ends**. The critical failure mode is cyclic **peel** starting at the bone-end edge on the tension side (dorsal when flexed). That is a peel/fatigue problem, not the uniform shear the coupons measure.
- **Order of magnitude.** Assume a 10 N pinch 25 mm from the joint and a ≈ 5 mm tendon moment arm. The tendon then pulls ≈ 50 N. Spread over a ≈ 450 mm² distal-bone interface (≈ 30 mm perimeter × 15 mm), that is ≈ 0.1 MPa mean shear, against 0.37 MPa fusion-only. A static factor of ≈ 3 before peel, stress concentration and fatigue is **not enough to rely on fusion alone**. (All inputs assumed.)
- **What "encapsulated" means for this finger.** Every bone segment is wrapped by skin on all faces, including its ends and the walls of the tendon channel where it meets a skin surface. The skin is one continuous body that runs across the knuckles and forms the flexures.
  - This **does not conflict** with the compliant joint (skin-only flexures need continuous skin anyway). It is the same rule as "no bone on skin-contact faces".
  - It has to be broken deliberately in only two places: where the tendon is anchored to the tip bone, and on any rigid socket shell that is not lined.
  - Encapsulation alone does not stop bone-end peel.
- **Don't rely on slicer interlocking at finger scale.**
  - Over a ~1 mm skin it is absent at avoidance 1–2, and at avoidance 0 it puts bone on the surface.
  - Even where it fits, its band replaces ≈ 1 cell (≈ 1.6 mm at 0.8 mm beam width, depth 2) of a ~8–10 mm bone with a 50/50 lattice. Rough estimate: that costs ≈ 40 % of the segment's bending stiffness (8–10 mm round bone, lattice taken as half-stiff, which is generous because half of it is TPU).
  - Its coverage also depends on print orientation, and its measured benefit in bending is modest (+15 %).
  - **Primary retention should be CAD-designed form-locks**: transverse through-holes in each bone that the skin fills ("skin rivets"), undercut or flanged bone ends, and filleted bone-end edges to reduce peel concentration. Slicer interlocking is an optional extra where the skin is ≥ ~3 mm and a preview confirms it. Keep boundary avoidance ≥ 1 on skin-contact parts.
- **Skin thickness.** "~1 mm skin" was an early assumption, not an owner decision.
  - Assuming adult phalanx widths of ~15–18 mm, a 2–3 mm skin over each segment still leaves an 8–12 mm bone. A 10 N load at 50 mm on an 8 mm round PLA/PETG bone gives ≈ 10 MPa bending stress, against roughly 40–50 MPa strength.
  - So a thicker skin over the segments is geometrically feasible and gives a softer grip pad.
  - The **socket** is where the skin has to stay thin (≈ 1–1.2 mm liner, because wall thickness adds to the fit circumference), so form-locks matter most there.
  - The skin-thickness rule still waits for Phase 2 data.
- **PLA + TPU 85A precedent vs D10.** This is weak evidence: one study, read at abstract level, static loading, brands unknown. It does not override D10. TPU 95A remains the only skin material with documented ISO 10993-5/-10/-23 and official U1 support (85A: the TDS says "Not Test", and it is < 90A, so unofficial on the U1). 85A is already an L27 level, so Phase 2's data decides.
- **Bone material and heat.** PLA's Tg (55–60 °C) is within reach of hot cars and hot washing water. Sustained tendon preload would also make it creep. For a worn device, prefer PETG for the bone unless Phase 2 shows that PLA bonds clearly better. (Engineering judgement; the car-interior temperatures are general knowledge, **(unverified)**.)
- **Print orientation (proposal, untested).** Print the finger **on its side**, with the long axis in XY and the flexion plane parallel to the bed:
  - Flexure bending strain then runs along the extrusions, never across layer lines.
  - The bone-end faces and the dorsal/volar interfaces are vertical, i.e. the "on edge" case.
  - The flexure profile (notches, thickness) is drawn by perimeters, with no supports.
  - The part has fewer layers, so fewer toolchanges than printing upright.

  The costs:
  - The horizontal tendon channel needs a teardrop or diamond section.
  - One lateral face is the bed face, which may need a small flat.
  - The interlocking direction is fixed relative to the plate (see 2026-10-07).

  **Don't print a flexure with its long axis vertical**, because the bending strain would then pull layers apart.

## Tendon and joint ideas from earlier Phase 2 sheets (not yet tested)
- Wire type: Nitinol vs Dyneema cord. Bend thickness: 2–5 mm. Hole distance from bend: 1–4 mm. Annealing: off / 100 / 150 / 200 °C. Also Varioshore Prosthetic and E-Flesh as candidate soft materials. (earlier Phase 2 workbook sheets, since deprecated and removed; owner, 2026-09-28)

## Joint targets and flexure design (literature)
- **Functional ROM (Bain et al. 2015, J Hand Surg Eur, doi 10.1177/1753193414533754):** range needed for 90 % of 20 Sollerman ADL tasks, 10 volunteers, electrogoniometer: MCP 19–71°, **PIP 23–87°**, **DIP 10–64°** (48/59/60 % of active ROM). (abstract via search summary, 2026-09-28)
- **Functional flexion (Hume et al. 1990, J Hand Surg Am 15(2)):** mean functional postures over 11 ADLs: MCP 61°, **PIP 60°**, **DIP 39°**. (abstract via search summary, secondary; publisher page 403, 2026-09-28)
- Design target from the two: PIP-level flexure ~0–90°, DIP-level flexure ~0–65°. Full active ROM is not needed. (derived, 2026-09-28)
- **ADL pinch forces (Smaby et al. 2004, J Rehabil Res Dev 41(2):215):** key-pinch force needed ranged from **1.4 N (push a button) to 31.4 N (insert a plug)**, measured with an instrumented robot arm. (abstract via search summary, 2026-09-28) Per-task table not retrieved (VA site certificate expired).
- Normative max pinch strength: Mathiowetz et al. 1985 (Arch Phys Med Rehabil 66:69), 638 adults, tip/key/palmar pinch stable from age 20–59. Mean kg values **not retrieved**.
- Published pinch/grip force of a body-powered partial-finger prosthesis: **not found** (2019 case study page redirected to login).
- Fatigue of FFF TPU flexures: **no primary cycles-to-failure data found.** Leads: "Effect of flexure hinge type on a 3D printed fully compliant prosthetic finger" (IEEE Xplore doc 7222634, ~2015, FDM TPU; abstract not retrievable, authors **(unverified)**); Penn State EDOG lab (Frecker/Butler) prosthetic-finger fatigue project, no numbers published on its page. Blog claims (0.8 mm min, 1.2–1.6 mm hinges; 95A fatigues sooner than 90A) are **(unverified)**. (2026-09-28)
- Flexure strain rule (beam theory / Howell PRBM, small-length flexure with uniform curvature): surface strain **ε ≈ t·θ / (2L)**, so for θ = 90° (1.571 rad), **ε ≈ 0.785 · t/L**. At ε ≤ 10 % you need L ≥ ~8 t (t = 1.5 mm → L ≥ 12 mm). The 10 % limit is an engineering assumption, **not a published TPU fatigue allowable (unverified)**. Note: the earlier "bend thickness 2–5 mm" idea gives 16–39 % strain at L = 10 mm. (derived, 2026-09-28)
- Finger flexion cycles per day: **no published figure for unimpaired people found.** Wrist-IMU/Manumeter studies count hand movements (stroke feedback group gained ~2,000 counts/day; PMC9505054) but give no healthy baseline in the abstracts retrieved. (2026-09-28)

## Evaluation methods from the literature
- A 3D-printed body-powered partial finger prosthesis case study (72-year-old, PIP-level amputation) used the **Box and Block Test**, the **Jebsen–Taylor Hand Function Test**, **QUEST** and **OPUS**. Box and Block scores: 22 blocks/min with the prosthesis, 18 without, 30 with the intact hand. (3D Printing in Medicine 2019, doi 10.1186/s41205-019-0044-0, 2026-09-24)

## Socket design (literature and derived)
- **No standard specifying partial-finger socket fit or interface pressure was found.** (search, 2026-09-28)
- **ISO 22523:2006** (external limb prostheses and orthoses): covers "strength, materials, restrictions on use, risk and the provision of information", ISO 9999 classes 06 18–06 27, with test methods in Annexes A–D. A 2nd edition is at **FDIS**. Annex contents are **(unverified)** because the standard wasn't purchased. (iso.org / ANSI webstore via search, 2026-09-28)
- **ISO 8548-3:2025** replaced the 1993 edition. It specifies how to describe and measure the upper-limb residual limb, including "the measurements required for the provision of a prosthesis". It's relevant to Phase 4 inputs. (iso.org 84954, 2026-09-28)
- **WHO Standards for Prosthetics and Orthotics (2017)**, with ISPO and USAID: 60 standards in 4 areas (policy, products, personnel, provision). (who.int, 2026-09-28)
- **Point Digit II** (Segil et al., *Mil Med* 2021, doi 10.1093/milmed/usaa258): tests were static load, static **mounting tear-out**, dynamic load and dynamic cycle. It held > 300 lbf at the distal phalanx and passed > 250,000 cycles "representing 3 years of use". That implies an **assumed ~230 cycles/day** (derived, not measured usage). (Europe PMC abstract, 2026-09-28)
- **Arazpour et al. 2013** (*Prosthet Orthot Int*, doi 10.1177/0309364612465428): the silicone finger socket was made "2 mm less than the original value", with a 4 × 4 mm central tunnel, for suction suspension. They note residua atrophy, which loses suspension. (Europe PMC abstract, 2026-09-28)
- **Young et al. 2019** (the PIP-level case study already cited): PLA (Copper3D PLACTIVE, 1 % Cu nanoparticles), 35 % infill, 0.15 mm layers. A rear tab was "thermoformed around the finger during fitting" as a retention ring, with a soft neoprene palm cast as the anchor, "medical-grade padded foam as a soft socket", and "a protective skin sock". Skin-contact areas were filed smooth. **Safety note (derived): don't thermoform PLA (Tg 55–60 °C) on a person; form it on a positive model.** (full text via Europe PMC PMC6743133, 2026-09-28)
- **Naked Prosthetics PIPDriver:** 3D-printed medical-grade nylon 12; a bespoke ring sized to the residual digit; interchangeable suspension rings; **shims** for volume fluctuation; self-suspended. (npdevices.com, Össur via search, 2026-09-28)
- **Socket materials in O&P:** PETG (Vivak) is the standard check-socket thermoplastic, stronger and more impact-resistant than Thermolyn Rigid and Orfitrans Stiff. Copolymer PP is used for definitive sockets (more impact-resistant, lower tensile strength than PETG). Heat molding reduces strength and elongation. (Gerschutz et al., JRRD 2011, doi 10.1682/jrrd.2010.10.0204, abstract, 2026-09-28)
- **Hand volume, daily cycle:** 36 healthy adults: −2.7 % from morning to afternoon, −1.6 % from afternoon to evening, **+4.3 % overnight**, with no age, sex or BMI effect. (ASSH 2018 e-poster HSEP43 via search summary, **secondary**, 2026-09-28) Derived: ≈ 2.2 % circumference ≈ **0.4 mm diameter** on an 18 mm digit. Whole hands, not residual digits.
- **Capillary pressure reference:** Landis (1930) measured ~32 mmHg (4.3 kPa) at the nail-fold. It's widely used as an ischemia threshold, but Landis said it isn't generalizable. (Wounds UK; PMC5641974; secondary, 2026-09-28)
- **Derived socket mechanics** (TDS moduli, thin-wall p = E·t·ε/r; order of magnitude, untested):
  - A 1.2 mm TPU 85A/95A wall at r = 9 mm reaches 4.3 kPa at only 0.25 %/0.16 % hoop strain (≈ 0.02 mm radial interference). A printed TPU socket is effectively rigid next to tissue.
  - Friction retention at 4.3 kPa over 57 × 20 mm is ≈ 1.5–4 N (with μ 0.3–0.8, **unverified**).
  - A 10 N fingertip force at 50 mm, reacted over 25 mm of engagement, gives ≈ 20 N at the rims.
  - Implications: swappable liners, a proximal anchor for tendon loads, long engagement, flared rims. (derived, 2026-09-28)
- **Skin health:** residual-limb skin problems affect 15–73 % of prosthesis users (mostly lower-limb data; search summary, secondary); a 2026 review gives 34–77 % for lower-limb users (Aabedi et al., abstract). There is no standard assessment for residual-limb hyperhidrosis (Lannan et al., POI 2021, doi 10.1097/pxr.0000000000000040). (2026-09-28)
- Proposed Phase 4 socket variables (not yet in CAD): `res_circ_prox`, `res_circ_dist`, `res_length` (measured); `fit_allowance`, `socket_wall_t`, `liner_t` (design). (derived, 2026-09-28)

## Regulatory context
- US FDA: external limb prosthetic components are **Class I**, exempt from premarket notification (21 CFR 890.3420), subject to the limitations in §890.9. Whether this applies to distributing free designs isn't settled. (eCFR, 2026-09-24)
