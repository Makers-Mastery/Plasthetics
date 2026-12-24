# Phase 4 Knowledge Base: Distribution

Verified facts, numbers and decisions for Phase 4, maintained by `phase-4-distribution-expert`. Each entry gives its source and date. **(unverified)** marks anything not yet confirmed. **Re-verify pricing, API limits and terms older than 3 months.** See `README.md` for scope and status.

> **Public snapshot, 2026-12-24.** These are working notes in date order, so older entries can be out of date. Where this file and `README.md` disagree on status, trust the README. Personal and unrelated entries were removed. "The owner" is Elijah Hansen (Makers Mastery). Prices, API limits and terms change, so re-check them.

## Owner decisions
- The owner is **primarily committed to Onshape** (Configurations plus the API) and marginally open to alternatives that meet the mission requirements. (owner, 2026-09-24)
- Mission requirements:
  - Free for end users.
  - Usable with no CAD or 3D-printing knowledge.
  - Inputs from a fabric tape measure or other common tools.
  - Downloadable STEP.
  - Printable at home or orderable from services such as PCBWay or JLCPCB.

  (owner, 2026-09-24)
- The finger reuses Knick's concept only, not his files.
- The finger design will be released under an open license, currently planned to be CERN-OHL-W v2. See `LICENSE.md`. (owner, 2026-12)

## Onshape API limits (onshape-public.github.io/docs/auth/limits, fetched 2026-09-24, re-verified unchanged 2026-09-28; the Enterprise row also covers Enterprise GOV)

| Plan | Annual API calls |
|---|---|
| Free / Standard / EDU Student | 2,500 per user |
| Professional | 5,000 per user in the company |
| Enterprise | 10,000 per full user |
| EDU Enterprise | 10,000 per enterprise |
| EDU Educator / Pro Discovery | 2,500 per company |

- Only 2xx and 3xx responses count. Counted: calls with API keys, private OAuth2 apps, and the API Explorer when authenticated.
- **Not counted:** public App Store apps using OAuth2, browser and mobile clients, webhooks, and 4xx/5xx responses.
- Private OAuth apps count against the **app owner's** limit, however many people use the app. Company-owned apps count against the company.
- Exceeding a rate threshold returns HTTP 429. Extra calls can be purchased (pricing not public).
- STEP export is asynchronous: request a translation, poll it, then download. (Onshape docs, general)

## Onshape STEP export (onshape-public.github.io/docs/api-adv/translation/ and /docs/api-adv/configs/)
- Export: `POST /api/v11/partstudios/d/{did}/{wv}/{wvid}/e/{eid}/export/step`. The generic alternative is `POST /partstudios/d/{did}/{wv}/{wvid}/e/{eid}/translations` with `"formatName": "STEP"`. (translation docs, 2026-09-28)
- The response gives the translation `id`, with `requestState` starting as `ACTIVE`. (translation docs, 2026-09-28)
- Poll: `GET /translations/{translationId}` until `requestState` changes from `ACTIVE` to `DONE` or `FAILED`. The docs ask for a reasonable interval (not several times a second; exponential backoff). Registering a webhook is an alternative to polling. (translation docs, 2026-09-28)
- `storeInDocument` defaults to `false`, which exports a single data file (or a zip of several). Download it with `GET /documents/d/{did}/externaldata/{fid}`, where `fid` comes from `resultExternalDataIds`. (translation docs, 2026-09-28)
- With `storeInDocument: true`, the result is a blob element in the document. Download it with `GET /blobelements/d/{did}/{wv}/{wvid}/e/{resulteid}`, using `resultElementIds`. (translation docs, 2026-09-28)
- Configurations: get the parameters with `GET /api/v6/elements/d/{did}/wvm/{wvmid}/e/{eid}/configuration`. Encode them with `POST /api/v6/elements/d/{did}/e/{eid}/configurationencodings`, which returns `encodedId` and `queryParam`. The docs' examples show `?configuration=...` on a synchronous Part Studio export, and a `"configuration": "{encodedId}"` body field on an async **assembly** translation. (configs docs, 2026-09-28)
- **(inferred, unverified)** A configured async Part Studio STEP export takes the same `configuration` body field. The docs have no Part Studio example of this, so test it in the API Explorer.
- **(inferred)** One finger costs at least 3 counted calls: export, at least one poll, and a download. Each extra poll and each encoding call adds one more. (derived from the steps above, 2026-09-28)

## Fulfilment
- No evidence was found that JLC3DP or PCBWay print multimaterial FDM (TPU plus a rigid plastic) as one part. PCBWay's TPU is SLS. (web search, 2026-09-24; needs direct confirmation) **Update 2026-09-28:** the "TPU is SLS only" part was wrong; PCBWay also lists TPU by FDM (below). Still no multimaterial FDM on either site.
- **JLC3DP FDM** materials: TPU, PLA, ABS, ASA, PA12-CF, PEEK, ABS-ESD, PEBA. No multi-colour or multi-material option on the page. Min. part 30×30×10 mm, ±0.3 mm or 0.4%. (jlc3dp.com/3d-printing/fused-deposition-modeling, 2026-09-28)
- JLC3DP upload formats: STL, STP, STEP, OBJ, 3MF. (jlc3dp.com/3d-printing-quote, 2026-09-28)
- **PCBWay FDM** materials: PLA, PLA-CF, ABS, ABS-ESD, PETG, PETG-CF, PC, ASA, PEEK, PPS-CF, TPU. No multi-material/multi-colour option on its FDM or TPU pages. Min. wall 1.5 mm. (pcbway.com/rapid-prototyping/3D-Printing/ and /3D-Printing-FDM.html, 2026-09-28)
- PCBWay TPU (FDM) is 95A; 7 colours; 2–3 business days. (pcbway.com/.../TPU/TPU-FDM/, 2026-09-28). Formats not stated on the pages read.
- PCBWay "cheapest option for multi-color FDM" claim is **secondary** (3dprintbeginner.com / 3dprinting.com via search, 2026-09-28) and not confirmed on PCBWay's own pages. PCBWay offering **PolyJet** (can do rigid+flexible in one part, not FDM) is **secondary** (fabbaloo.com, 2026-09-28), **(unverified)**.
- **Craftcloud** lists FDM TPU, TPE and PEBA, and "Multicolor PLA" / "Multicolor ASA" (same base material only). No flexible+rigid combination. (craftcloud3d.com/en/material-guide, 2026-09-28)
- Treatstock, Xometry, Protolabs/Hubs: offer FDM TPU, but no flexible+rigid single-part FDM option found (search snippets only, 2026-09-28; own pages not fetched). Shapeways, Sculpteo, Prusa/Bambu print services: not checked (budget).
- **Conclusion (2026-09-28):** no mainstream order-online service confirmed for flexible+rigid FDM in one part. Ordering the skin and bone as separate single-material parts is possible at JLC3DP/PCBWay/Craftcloud, but they would not be bonded.
- **e-NABLE:** volunteer network; free Web Central account matches recipients with Expert, Fabricator and Assembler volunteers (enablingthefuture.org/enablewebcentral/, 2026-09-28, secondary summary via search). Hub has a "Submit a New or Revised Design" form for the Devices Catalog, and a "Prosthetic Finger Development" wiki page (hub.e-nable.org/s/e-nable-devices, via search 2026-09-28). Review criteria and multimaterial acceptance: **(unverified)**.

## Skin contact and biocompatibility (relayed from Phase 3 via project-manager, owner-approved 2026-09-29)
- **Siraya Tech Flex TPU 95A** is currently the only candidate socket filament with ISO 10993-5/-10/-23 (cytotoxicity, sensitization, irritation) skin-contact documentation. The page names no lab, report number or colours, so treat the coverage of specific colours as **(unverified)**. (siraya.tech/pages/certification, read by Phase 3 2026-09-29)
- **Requirement (owner-approved 2026-09-29):** the measurement/print guide and the download page must name one documented socket filament and colour, or else tell users to wear a cotton finger sock under the socket.
- The TPU brand used by PCBWay and JLCPCB, and its ISO 10993 documentation, are **unknown**. The pending PCBWay email now also asks which TPU brand they print and whether it has ISO 10993 documentation. (project-manager relay, 2026-09-29)
- ISO 22523 (external limb prostheses and orthoses: requirements and test methods) has section headings usable as a template for the eventual disclaimer. No work needed yet. (project-manager relay, 2026-09-29)

## Measurement precedent
- Knick's guide measures with medical tape and ideally digital calipers. It calls socket width the most important measurement for comfort. It uses 9 parameters (see the Phase 3 KNOWLEDGE.md for defaults). The Phase 4 goal is tape-measure-only inputs, which needs validating against fitted results. (guide rev 0.4)

## Regulatory
- US FDA: external limb prosthetic components are Class I, exempt from premarket notification (21 CFR 890.3420). How this applies to free distribution of designs, or to shipped printed parts, is unresolved. (eCFR, 2026-09-24)
