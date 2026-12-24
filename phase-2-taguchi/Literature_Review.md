# Literature review: soft–rigid bonding and interlocking beams in multimaterial FFF

Written 2026-09-28 for the L27 experiment in this folder (a flexible skin over a rigid core, printed on a Snapmaker U1 with SnapmakerOrca's interlocking beams). It was prepared with AI research assistance, so check the original papers before relying on a number.

**Confidence legend.** Each source was read at one of four levels:
- **[F]** full text
- **[A]** abstract only (via Semantic Scholar or Crossref)
- **[S]** secondary: a search-engine summary or another paper's review of it. Numbers from [S] sources are **(unverified)**
- **[C]** source code or project file read directly

Several publishers (ScienceDirect, Springer, Nature, MDPI HTML, ResearchGate) blocked the fetch tool, so a number of key papers are [A] or [S] only.

## 1. How the interlocking beam actually works

### 1.1 The ITIL concept (Kuipers, Su, Wu & Wang, *Additive Manufacturing* 50:102495, 2022) [A + project page]
- The lattice is built from **interlaced horizontal beams whose direction alternates 90° between vertical levels**. The two materials interlock topologically, so it works "even for highly flexible materials" and needs no chemical adhesion.
- The design keeps extrusion continuous, unlike dovetails, which break the toolpath.
- The paper includes analytical models of ultimate tensile strength, checked by FEM and tests. The **diagonal orientation reached 82 % of the 8.6 MPa theoretical upper bound** on PP/PLA.
- Our "interlocking direction" factor is the in-plane rotation of this lattice. The paper found orientation matters, with diagonal best **(beam dimensions and cell sizes not extracted; the full PDF is 15.6 MB and exceeded the fetch limit)**.

### 1.2 The slicer implementation (OrcaSlicer `src/libslic3r/Feature/Interlocking/InterlockingGenerator.cpp`, header © 2022 Ultimaker, AGPLv3; identical logic in CuraEngine) [C, fetched 2026-09-28]

| Item | Code | Meaning for us |
|---|---|---|
| Cell size | `cell_width = beam_width + beam_width`; `cell_size(cell_width, cell_width, 2 * beam_layer_count)` | One cell is 2w × 2w in XY and 2N layers in Z. Each material gets one beam of width w per level, and beam direction flips every N layers. |
| Depth | `DilationKernel interface_dilation(GridPoint3(depth, depth, depth), PRISM)` | Depth is in **cells** and grows the lattice region from the interface into both the skin and the core, in X, Y **and Z**. The band is ≈ depth cells **wide in total**, centred on the interface. PRISM = diamond in XY, straight in Z. |
| Boundary avoidance | `air_dilation(GridPoint3(ba, ba, ba))`; air cells `erase`d from the lattice set | Lattice cells within ≈ ba/2 cells of the **outer surface of the combined part** are deleted (½–1½ cells with grid alignment), because the kernel size is a total width. The header comment says this keeps "the interlocking pattern … not visible from the outside". |
| Cell fill | `slices.set(union(diff(polys, areas_other), areas_here))` | Inside a lattice cell, both materials are forced into the 50/50 beam pattern, whatever was there before. Rigid beams enter the skin, and flexible beams enter the core. |
| Orientation | `expolygons_rotate(..., rotation)` then `unapply_rotation` | The grid is rotated in XY. All 27 coupons sit with the long axis along plate Y in the `.3mf`. |
| Beam width | a single `interlocking_beam_width` for both materials (Cura allows two) | Same w for skin and core beams. |
| Enabled | `interlocking_beam && layer_count ≥ 1 && depth ≥ 1 && width > 0` | — |

So one cell is **2 × the beam width**.

## 2. Soft–rigid bonding without interlocking (fusion/adhesion)

| Study | Pair, test | Key numbers | Relevance |
|---|---|---|---|
| Brancewicz-Steinmetz, Sawicki & Byczkowska 2021, *Materials* 14:6464 [F] | PLA (Ultimaker) + TPU 98A (Flexfill); coaxial cylinder shear; Ultimaker 3 dual nozzle; 7 replicas × 12 combinations | Mean shear **0.39 MPa (TPU on PLA), 0.37 MPa (PLA on TPU)**. Best: concentric/concentric, and TPU lines 0° / PLA lines 45° (≈ 0.63 MPa per a review [S]). One pattern pair (PLA 0° / TPU 90°) failed to print. Roughness did **not** correlate with strength | Sets the baseline chemical shear bond at ~0.4 MPa. Print order matters little, and TPU on PLA is slightly better or equal |
| Tamburrino, Graziosi & Bordegoni 2019, *Virtual Phys. Prototyping*, doi 10.1080/17452759.2019.1607758 [A; numbers S] | TPU–PLA, PLA–CPE, CPE–TPU butt-jointed bars, tension | Order, interface pattern and infill below the interface all matter. Mechanical interlocking raised peak stress **0.28 → 1.32 MPa** [S] | Infill **under** the interface changes bonding, so our infill % factor may act partly through the interface |
| Yin et al. 2018, *Materials & Design*, doi 10.1016/j.matdes.2018.04.029 [A] | TPU/ABS; nozzle temperature, bed temperature, speed | **Bed 30 → 68 °C: 0.86 → 1.66 MPa (+93 %), the most effective parameter.** Nozzle temperature and speed mattered less. Thermocouple-validated diffusion model | Our beds are 65 / 80 / 90 °C by rigid material (ABS runs 6, 12 and 27 at 100 °C), at or above the top of Yin's range. So a bed effect appears as a **rigid-material** effect. Our interfaces sit 3–5 mm above the bed, where the bed's influence is weaker than in thin specimens (inference) |
| Jafor et al. 2024, *Materials* 17:3953 [F] | CF-nylon + TPU 95A; DCB fracture toughness; 2³ factorial, 40 samples | Hot-air gun at the nozzle: toughness **12.3 → 33.4 kJ/m²** (significant). Best combination 42.1 against worst 8.3 kJ/m². Print order and ironing were not significant | Heat history at the interface matters more than print order. This also supports the enclosure/top cover |
| Lopes, Silva & Carneiro 2018, *Addit. Manuf.* 23:45 [A] | PLA, TPU, PET in "zebra" multi-section tensile bars | Even same-material boundaries weaken parts; poor chemical affinity makes it "more drastic" | Any skin/core boundary is a weak plane, and material affinity amplifies it |
| Tarrés, García-Romeu & Ferrer 2025, *IJAMT*, doi 10.1007/s00170-025-17099-x [A] | PLA–TPU lap shear | **Lower layer height and wider lines improve adhesion.** A temperature gradient improves consistency. TPU sometimes deformed before the bond was loaded, and rotation in the shear test made the bond hard to measure | Predicts the direction of our layer-height factor (0.16 mm best). It also warns that thick soft layers mask the interface, which is our geometry too |
| Riza, Mahardika & Arifvianto 2025, *Mfg. Letters* 45:21 [S] | PLA/TPU peel/shear | Bonding is mainly by surface contact, so shear is weak | Consistent with the above |
| Richter & Wu 2025, *Materials & Design* 252:113688 [S] | Dissimilar thermoplastic/TPE pairs | Bond strength peaks when the Hildebrand solubility parameters match | A route for ranking PLA/PETG/ABS × TPU/PEBA without testing. Values not extracted |
| Freund et al. 2019, *Appl. Sci.* 9:1782 [A] | Several rigid + flexible pairs, roll-peel | **Polarity** and mechanical interlocking (roughness, features) dominate interface strength | Same message. Pair values not extracted |
| Goh et al. 2024, *MSAM* 3:2672 [A] | Conductive PLA + TPU | Modifying the top infill at the interface gave ≥ 25 % more adhesion than the benchmark | Top/bottom layer count and pattern at the interface are real levers |
| Zatloukal et al. 2025, *Materials* 18:3846 [F] | PC, PETG, ASA, PLA pairs; Prusa XL toolchanger; n = 10 | Butt / tooth / interlayer: **PLA/PETG 1.6 / 4.0 / 25.4 MPa**; PC/PETG 15.2 / 28.2 / 29.9 MPa | A toolchanger study like ours. Geometry roughly triples butt strength. PLA/PETG is nearly non-bonding |

## 3. Mechanical interlocking and interface geometry

| Study | What was compared | Result | Relevance |
|---|---|---|---|
| Kuipers et al. 2022 (ITIL) [A] | Slicer-style interlaced beam lattice, PP/PLA | About 7 MPa (82 % of 8.6 MPa), diagonal orientation best | The mechanism behind our interlocking factors |
| Elhassan et al., *Polymers* 18(1):94 (2025/26) [F] | **Cura "Generate Interlocking Structure"**, beam width 0.8 mm, 2 beam layers (the same defaults as ours), TPU core with PLA/PET/PA skins, 3-point bend ASTM D7250, n = 3, 65 °C bed | Interlocked vs plain: **PLA/TPU peak load +15 % (197 → 227 N)**, PET/TPU +4 % load but +48 % deflection and +51 % energy, PA/TPU +9 %. Plain panels delaminated, while interlocked ones held ("shear-transfer connectors") | **The closest published analogue to our experiment**, and the only slicer-interlocking study found. Gains are moderate in bending, and it does not vary the settings, which our L27 does |
| Dairabayeva, Perveen & Talamona 2023, *RPJ* 29(11) [A] | Tough PLA + TPU: face-to-face, U, T, dovetail, encapsulation, interlocking, overlap | Multimaterial: **encapsulation gave the highest UTS**; overlap and T-shape bonded most robustly | Encapsulation is what our skin-over-core coupons are. Good for the finger |
| Frenkel, Ginsbury & Sharabi 2022, *Biomimetics* 7:170 [F] | PETG + TPU (eSUN), butt vs bioinspired overlap, DIC, 3 mm/min | Toughness **+1259 %**, strain +626 %, modulus +137 % (overlap 2 mm, 0.2 mm layers). Finer layers raised yield stress | Uses DIC like ours. Supports graded or overlapping interfaces for Phase 3 |
| Brancewicz-Steinmetz et al. 2023/24, *3DP&AM*, doi 10.1089/3dp.2023.0210 [A; numbers S] | **Hand prosthesis.** PLA and ABS × TPU85/TPU98, 3-point bend, then a "sandwich" interface | **PLA–TPU85 transferred force best** (≈ 90 N; PLA alone > 230 N, ABS < 150 N [S]). The sandwich interface prevented the delamination seen without it | Direct prosthetic precedent. Favours PLA with softer TPU, and interface structuring is essential |
| Farràs-Tasias et al. 2026, *npj Adv. Manuf.* 3:14 [S] | PLA/TPU, print orientation | Printing "on edge" gave up to **+389 % interfacial toughness** over flat; 19× pristine | Suggests printing the finger so the soft–rigid interfaces run vertically. Our coupons lie flat |
| Brancewicz-Steinmetz & Sawicki 2022 review, *Materials* 15:5563 [F] | Review of PLA bonding | T, U and dovetail geometries help. Lists PLA/TPU with interlocking at "64–68 MPa", which is **implausible for a TPU joint** (probably PLA-side data), so treat it as an error | Use with care |
| Schär et al. 2022, *Polymers* 14:5092 [F] | **PEBAX** flexible (35R53) + rigid (1100) grades, ISO 527 short bars, Z-direction | Joint **5.5 ± 0.18 MPa**, 10.5 % elongation. Pre-dry 4–6 h at 75 °C; bed 50 °C | Only PEBA–PEBA. **Nothing on PEBA to PLA/PETG/ABS** |

## 4. Gaps and follow-ups not pursued

- The ITIL full text (cell sizes, the strength-vs-beam-width model) is too large to fetch. It is on the project page (jun-wu.net).
- No peer-reviewed data on PEBA to PLA/PETG/ABS, or on Siraya-specific TPU bonding.
- No published sweep of the slicer interlocking settings (width, layers, depth, angle). I found none, so the L27 may be the first.
- Hildebrand solubility parameters for our six materials (Richter & Wu 2025) could predict the flexible × rigid ranking; not done.

## References

1. Kuipers T, Su R, Wu J, Wang CCL. ITIL: Interlaced Topologically Interlocking Lattice for continuous dual-material extrusion. *Additive Manufacturing* 50:102495 (2022). doi:10.1016/j.addma.2021.102495. [A] Project page: http://www.jun-wu.net/projects/2021-ITIL.html
2. OrcaSlicer `src/libslic3r/Feature/Interlocking/InterlockingGenerator.cpp/.hpp` (SoftFever/OrcaSlicer, main, © 2022 Ultimaker, AGPLv3); CuraEngine `src/InterlockingGenerator.cpp`. [C] Fetched 2026-09-28.
3. Brancewicz-Steinmetz E, Sawicki J, Byczkowska P. The Influence of 3D Printing Parameters on Adhesion between PLA and TPU. *Materials* 14(21):6464 (2021). doi:10.3390/ma14216464. [F]
4. Brancewicz-Steinmetz E, Sawicki J. Bonding and Strengthening the PLA Biopolymer in Multi-Material Additive Manufacturing. *Materials* 15(16):5563 (2022). doi:10.3390/ma15165563. [F]
5. Brancewicz-Steinmetz E, Słabęcka N, Śniarowski P, Wybrzak K, Sawicki J. Surface Structure Modification in FFF Multi-Material Printing for Medical Applications: Printing of a Hand Prosthesis. *3D Printing and Additive Manufacturing* (2023/24). doi:10.1089/3dp.2023.0210. [A]
6. Tamburrino F, Graziosi S, Bordegoni M. The influence of slicing parameters on the multi-material adhesion mechanisms of FDM printed parts: an exploratory study. *Virtual and Physical Prototyping* (2019). doi:10.1080/17452759.2019.1607758. [A]
7. Yin J, Lu C, Fu J, Huang Y, Zheng Y. Interfacial bonding during multi-material FDM process due to inter-molecular diffusion. *Materials & Design* (2018). doi:10.1016/j.matdes.2018.04.029. [A]
8. Jafor MA, Sayah N, Smith DE, Stano G, Fleck TJ. Systematic Evaluation of Adhesion and Fracture Toughness in Multi-Material Fused Deposition Material Extrusion. *Materials* 17:3953 (2024). doi:10.3390/ma17163953. [F]
9. Lopes LR, Silva AF, Carneiro OS. Multi-material 3D printing: the relevance of materials affinity on the boundary interface performance. *Additive Manufacturing* 23:45–52 (2018). doi:10.1016/j.addma.2018.06.027. [A]
10. Tarrés N, García-Romeu ML, Ferrer I. On the interlaminar bonding adhesion of the PLA-TPU printed multimaterial. *Int J Adv Manuf Technol* (2025). doi:10.1007/s00170-025-17099-x. [A]
11. Riza R, Mahardika M, Arifvianto B. Shear strength at the interface between PLA and TPU layers processed with multi-material AM. *Manufacturing Letters* 45:21–25 (2025). doi:10.1016/j.mfglet.2025.06.201. [S]
12. Richter F, Wu D. Interfacial adhesion of dissimilar thermoplastics fabricated via extrusion-based multi-material AM. *Materials & Design* 252:113688 (2025). doi:10.1016/j.matdes.2025.113688. [S]
13. Freund R, Watschke H, Heubach J, Vietor T. Determination of Influencing Factors on Interface Strength of Additively Manufactured Multi-Material Parts by Material Extrusion. *Applied Sciences* 9(9):1782 (2019). doi:10.3390/app9091782. [A]
14. Goh GL et al. Enhancing interlaminar adhesion in multi-material 3D printing: conductive PLA and TPU interfaces. *Mater Sci Addit Manuf* 3(1):2672 (2024). doi:10.36922/msam.2672. [A]
15. Zatloukal J et al. Optimizing Interfacial Adhesion and Mechanical Performance of Multimaterial Joints Fabricated by Material Extrusion. *Materials* 18(16):3846 (2025). doi:10.3390/ma18163846. [F]
16. Elhassan et al. Enhanced Energy Absorption and Flexural Performance of 3D Printed Sandwich Panels Using Slicer-Generated Interlocking Interfaces. *Polymers* 18(1):94. doi:10.3390/polym18010094. [F] (PMC12787935)
17. Dairabayeva D, Perveen A, Talamona D. Investigation on the mechanical performance of mono-material vs multi-material interface geometries using FFF. *Rapid Prototyping Journal* 29(11) (2023). doi:10.1108/RPJ-07-2022-0221. [A]
18. Frenkel D, Ginsbury E, Sharabi M. The Mechanics of Bioinspired Stiff-to-Compliant Multi-Material 3D-Printed Interfaces. *Biomimetics* 7(4):170 (2022). doi:10.3390/biomimetics7040170. [F]
19. Farràs-Tasias L, Topart J, De Baere I, Panier S, Gilabert F, Marchesini F. Printing orientation and interfacial mechanical design enable superior bonding in multimaterial AM. *npj Advanced Manufacturing* 3:14 (2026). doi:10.1038/s44334-026-00075-y. [S]
20. Schär M et al. Fused Filament Fabrication of Bio-Based Polyether-Block-Amide Polymers (PEBAX) and Their Related Properties. *Polymers* 14(23):5092 (2022). doi:10.3390/polym14235092. [F]
21. Dağlı S. Mechanical Characterization and Interface Evaluation of Multi-Material Composites Manufactured by Hybrid FDM. *Polymers* 17(12):1631 (2025). doi:10.3390/polym17121631. [F] (PLA/PETG/ABS rigid–rigid; PLA–PETG bonded better than PLA–ABS.)
22. Donoughue M et al. Material and surface roughness effects on adhesion of thermoplastic-elastomeric interfaces for dissimilar material 3D printing. *npj Advanced Manufacturing* (2025). doi:10.1038/s44334-025-00023-2. [A] (A cast elastomer, so peripheral.)
23. Grey literature: Tom's 3D, "Try these filament combinations for multi-material and supports" (2024-12-06), a qualitative peel test of flexible filaments (not TPU/PEBA) on PLA, PETG and ABS/ASA. [F, non-peer-reviewed]
