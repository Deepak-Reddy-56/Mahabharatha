# Compatibility and Licensing Assessment — Phase 1

Assessed: 2026-11-28. Prepared for the founder. Not legal advice.

Method: I read each listed web page and public repository on 2026-11-28. **I downloaded and opened no asset files.** Every polygon count, texture size and file-content claim below comes from the publisher's page. Each row in `ASSET_REGISTER.csv` stays at `Pending inspection` until the founder imports the files and checks them in Blender/Unreal.

Status key: **Approved-candidate** = licence allows commercial use; still needs file inspection. **Conditional** = usable only with stated limits. **Reject** = do not use.

---

## 1. Engine

| Item | Finding | Impact |
|---|---|---|
| Version | Unreal Engine 5.8 was released on 23 June 2026. Epic says it is the last *planned* major UE5 release; a 5.9 is possible. Hotfixes continue (5.8.4 exists). UE6 Early Access is targeted for end of 2027. | **Pin UE 5.8 (latest hotfix).** Do not plan a UE6 migration during Phase 1. *Update 2026-11-29:* a 5.9 Preview exists (rushed, short QA) — not for production; stay on 5.8. |
| IDE / toolchain | 5.8.4 added support for Visual Studio 2026's `.slnx` solutions. 5.8 minimums: VS 2022 17.14+, MSVC 14.38, Windows SDK 10.0.22621.0. | VS 2026 Community recommended (free). |
| Licence cost | Free. A 5% royalty applies only to lifetime gross revenue above US$1M per product. The EULA counts **advance payments from a publisher** as royalty-bearing revenue. The $1M exclusion depends on filing a Notice of Distribution / Release Form. | ₹0 for the vertical slice. Put the publisher-advance clause in `PITCH_PLAN.md` so funding talks account for it. |
| Epic content (Manny/Quinn, Third Person pack, Lyra) | The Epic Content License allows commercial distribution as an inseparable part of a project. Some content is **UE-Only**. | Placeholder mannequins are allowed in the packaged demo. Do not export them to Blender for use outside UE. |
| Hardware fit (i5-12450HX / RTX 4050 6 GB / 16 GB) | Above the minimum for UE5 development. The real limits are **16 GB RAM** (compiling C++ while the editor is open, plus shader compiles) and **6 GB VRAM**. | Disable hardware ray tracing. Keep textures at 2K or below. Close the editor when doing full C++ builds if RAM runs out. Profile packaged builds, not PIE. |
| AI-content disclosure | Steam requires disclosure of AI-generated content that players see or hear. "Pre-generated" content is shown in a public note on the store page. | **Two of the listed packs are labelled AI-generated** (see §2). Using them means the store page will carry an AI disclosure, and publishers may ask about it. This is the founder's decision — see D-006. |

## 2. Asset sources

| # | Source | Licence (as published) | Format / technical notes | Suitability for an ancient battlefield | Status |
|---|---|---|---|---|---|
| A1 | **3DAssets.dev — Indian Bazaar Street & Temple** (pack + demo scene) | CC0 1.0. Commercial use and redistribution allowed, no attribution required. | GLB with embedded textures. Uses `KHR_mesh_quantization` and `EXT_texture_webp`. Per-model counts of 60–5.0k tris. Texture sizes not stated. The manifest lists 61 models but says `assetCount: 62` — inconsistent. | **Poor.** The visible models are a *modern* street: satellite dish, rooftop water tank, roll-shutter shopfront, wall cable bundle. Only a few props (e.g. the garland stall, some colonnade/jali elements) might fit after editing. | **Conditional** — cherry-pick props only. All assets are flagged `aiGenerated: true` (`aiModel: "Claude Opus 5"`), so the AI disclosure applies. UE's handling of WebP-in-glTF is **unverified**: import through Blender and re-export with PNG textures. |
| A2 | **SrushtiLabs / Maheshchandra — 100+ Ancient South Indian Temple Ruins** (Epic forum post) | The forum post says "CC0 / Free Commercial Use" but includes **no licence file text** and no attribution/redistribution terms. A Fab listing for related temple content exists; its licence was not visible to me. | ZIP attached to the forum post. No UE version, format, polycount, texture size or Nanite information given. | **Good thematically.** Modular walls, pillars, shrines and debris suit a courtyard. The styling is described as Hampi-inspired (Vijayanagara period), which is historically much later than the epic; acceptable for stylised fantasy, but note it. | **Conditional.** Before use: (1) get the licence in writing or from a licence file inside the ZIP, or use the Fab listing and record its licence; (2) the post promotes an AI tool ("Powered by Voxelforge AI"), so treat it as AI-generated for disclosure unless the creator confirms otherwise; (3) a forum ZIP is an untrusted download — scan it and import only mesh/texture files. |
| A3 | **Quaternius — Modular/Medieval Weapons** (Sept 2018) | CC0. "Free to use in personal and commercial projects." | FBX / OBJ / Blend, 24 models. Polycount not stated (Quaternius style is low-poly). | Medium. The generic medieval swords and axes are stylised low-poly and need reshaping toward Indian forms (khadga, gada, chakra, dhanush). | **Approved-candidate.** Good for greybox and placeholder weapons. |
| A4 | **Quaternius — Universal Animation Library** (Mar 2025) | CC0 — but **only the Standard tier is free**. The Pro/Source tiers (full 120+ animations, .blend rig) are sold through Patreon credits ($10–$50/month). | FBX / GLB / Blend. Universal humanoid rig marketed for UE5 retargeting. The page does not say whether it matches the UE Mannequin skeleton. | High for locomotion and deaths; light on melee and archery. | **Approved-candidate (Standard tier only).** Pro/Source tiers cost money → not allowed without founder approval. Verify the IK Retargeter to Manny in Milestone B/C. |
| A5 | **Poly Haven — Dry Ground Rocks** (Rob Tuytel) | CC0. Poly Haven's licence page covers all its HDRIs, textures and models. | 1K–8K. ARM, diffuse, normal (DX and GL), displacement. | High — dusty battlefield ground. | **Approved-candidate.** Use the **2K, Normal DX, ARM** set. Do not ship 8K. |
| A6 | **Poly Haven — Boulder 01** (Rico Cilliers) | CC0. | **124K triangles**, 1.8 m wide, 1K–8K maps. | High. | **Approved-candidate.** Too heavy as-is: enable Nanite **or** decimate to ~5–10K tris with LODs (see D-005). Use 2K maps. |
| A7 | **3D Valley library** | The site says "Everything in the library is CC0." It rehosts Kenney, Quaternius, KayKit, Poly Haven and ambientCG, plus some in-house models. Terms of Service not reviewed. | Mixed. | Search tool only. | **Conditional.** Always trace an asset to its **original** creator page and record that URL and licence. Do not rely on a re-host's CC0 label alone. Skip its AI Image/Text-to-3D outputs unless D-006 allows AI assets. |
| A8 | **Jpalmer95/cc0-asset-index** (GitHub) | Tooling is MIT. Records are metadata pointing to CC0 assets from Poly Haven, Kenney and Quaternius. It claims records are licence-validated but does not explain how. 4 stars, 4 commits. | — | Search tool only. | **Conditional** — use for discovery only; verify at the original source. |

### Licence-risk summary
- **Low risk:** Poly Haven (A5, A6) and Quaternius free tier (A3, A4). Established CC0 publishers with clear licence pages.
- **Medium risk:** A1 (clear CC0, but AI-generated and mostly the wrong era) and A7/A8 (re-hosts/indexes).
- **Highest risk:** A2 — the licence exists only as a sentence in a forum post. Resolve it before committing those files.

## 3. Reference implementations

| Reference | Licence | Use |
|---|---|---|
| **dahlgrenmartin/ActionRPGV5** | The LICENSE file is MIT (© 2024 Martin Dahlgren). The README also says it follows "the same terms as the original ActionRPG sample", which is Epic content under the Epic Content License. Its art and Blueprints derive from Epic's sample. UE 5.5+, GAS-based. | **Study only.** MIT code could legally be reused with its notice, but the mixed provenance and the Gameplay Ability System's complexity argue against it (spec: avoid excessive abstraction). Write our own code. |
| **Lyra Starter Game** | Epic sample. Usable in UE projects, including commercial ones, under the EULA/Epic Content License. | Study its input, camera and animation-layer patterns. **Do not base the project on Lyra** — it is a large modular framework (GameFeatures, Experiences, GAS), far beyond a solo 5–10 minute slice. |
| **UE Behavior Trees, AI Perception, Navigation, EQS** | Engine features — no extra licence. | Milestones C–D. BT + Blackboard for decisions, AIPerception (sight/hearing/damage) for awareness, NavMesh for movement, EQS for positioning (flanking, archer cover). |
| **michael-gambardella/CombatAI** | **"Portfolio project. All rights reserved."** No LICENSE file. UE 5.4. | **Architecture concepts only.** The publicly described ideas — an attack-token system to stop dog-piling, sector-based flanking, utility scoring feeding Behavior Trees — are general game-AI patterns. We will implement our own token/scheduling system without opening its source files, to keep a clean-room record (see D-004). |

## 4. Asset pipeline compatibility

| Concern | Finding |
|---|---|
| glTF/GLB into UE 5.8 | UE imports glTF through Interchange. WebP textures and mesh quantisation (A1) are untested → route through **Blender 4.x**, apply transforms, re-export FBX or glTF with PNG. |
| Skeleton | Use **UE5 Manny** (from the Third Person content pack) as the standard humanoid skeleton for Phase 1. Retarget Quaternius animations with the IK Retargeter. Original characters (Milestone E) will be rigged to a Manny-compatible skeleton, or retargeted. |
| Scale/axes | Blender: metric, unit scale 1.0, apply transforms. Fix FBX/glTF axis and scale export settings once, using a 1 m test cube imported into UE 5.8 (Milestone E), then script them. |
| Texture budget | 2K maximum for hero props, 1K for small props, 512 for debris. Use ARM packing where available. |
| Executables | None of A1/A3–A6 list executables. A2 is a ZIP of unknown contents → inspect before extracting into the project. |

## 5. Recommendation

1. Proceed with **UE 5.8, C++ plus thin Blueprints, no Lyra/GAS base**.
2. First-wave assets: Poly Haven (A5, A6) and Quaternius free tiers (A3, A4). Collect A2 only after its licence is confirmed. Use A1 only for a handful of props, and only if the founder accepts AI-asset disclosure.
3. Placeholder character: Epic's Manny from the Third Person content pack (UE-only, fine for a UE demo).
4. Founder decisions needed: **D-006 (AI-generated assets)** and **D-007 (A2 licence follow-up)**.

## Sources
- [UE 5.8 release](https://www.unrealengine.com/news/unreal-engine-5-8-is-now-available), [State of Unreal 2026](https://www.unrealengine.com/news/state-of-unreal-2026-top-news-from-the-show), [5.8.4 hotfix](https://forums.unrealengine.com/t/5-8-4-hotfix-released/2842775)
- [UE EULA](https://www.unrealengine.com/en-US/eula), [EULA change log](https://www.unrealengine.com/eula-change-log/unreal), [Licensing](https://www.unrealengine.com/license), [Epic Content License](https://www.unrealengine.com/en-US/eula/content)
- Asset pages as linked in the spec; [Poly Haven licence](https://polyhaven.com/license); [ActionRPGV5 LICENSE](https://raw.githubusercontent.com/dahlgrenmartin/ActionRPGV5/main/LICENSE)
- [Steam AI disclosure coverage (VGC)](https://www.videogameschronicle.com/news/valve-has-significantly-rewritten-steams-rules-for-how-developers-much-disclose-ai-use)
- [GitHub Git LFS billing](https://docs.github.com/en/billing/concepts/product-billing/git-lfs)
