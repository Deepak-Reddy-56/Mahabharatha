# Decision Log

Format: ID — date — status — decision — reason. Status: **Accepted**, **Proposed** (needs founder approval), **Superseded**.

### D-001 — 2026-11-28 — Accepted — Pin Unreal Engine 5.8 (latest hotfix)
UE 5.8 is the current and last planned major UE5 release; it will keep getting hotfixes. UE6 Early Access is targeted for end of 2027 — too late and too risky for Phase 1.
*Update 2026-11-29:* a **UE 5.9 Preview** shipped in November 2026 (assembled in about a week for Epic's AI MegaJam, with a short QA pass). Preview builds aren't for production. Stay on 5.8; revisit when 5.9 is fully released.

### D-002 — 2026-11-28 — Accepted — C++ core, thin Blueprints, no Lyra/GAS base
Gameplay logic lives in C++ so it can be diffed, reviewed and documented. Blueprints only for asset wiring (meshes, anim BPs, VFX). Lyra and the Gameplay Ability System are powerful but add layers a solo developer must maintain; the spec says to avoid excessive abstraction. Revisit only if combat ability count grows past ~15.

### D-003 — 2026-11-28 — Accepted — Default key bindings built in C++ from Project Settings
Input Actions and the Mapping Context are created at runtime from `UMBInputSettings` (Project Settings → Game → Mahabharata Input; saved to `Config/DefaultInput.ini`). Reasons: bindings are plain text in Git, reviewable and diffable, and no binary `.uasset` is needed for a playable build. If designers later need input assets (e.g. for complex triggers), switch `MBDefaultInput::Build` to load them; nothing else changes. Player-facing rebinding ships with the pause menu (Milestone D) and will write to the same key lists.

### D-004 — 2026-11-28 — Accepted — Clean-room AI coordination
CombatAI is all-rights-reserved. We do not open its source files. Our attack-token / encounter director is designed from general published game-AI concepts and documented in `ARCHITECTURE.md` before coding.

### D-005 — 2026-11-28 — Proposed — Nanite for static rocks and ruins, classic LODs for everything else
The inspected Boulder 01 glTF has 66,122 triangles. Compare Nanite plus Virtual Shadow Maps against conventional LODs on the RTX 4050 using a representative scene in Milestone E. Choose the approach using GPU frame time, VRAM and visual quality.

### D-006 — 2026-11-28 — **Proposed — FOUNDER DECISION NEEDED** — AI-generated third-party assets
Packs A1 and (probably) A2 are AI-generated. Using them means a public AI-content disclosure on Steam, and some publishers and players react negatively. Options: (a) allow, disclose; (b) allow only for greybox/internal builds, replace before the public demo; (c) disallow. **Recommended: (b).**

### D-007 — 2026-11-28 — **Proposed — FOUNDER DECISION NEEDED** — Temple ruins pack (A2) licence
The only licence evidence is a sentence in a forum post. Before importing: ask the creator for a licence file or written confirmation, or use the Fab listing and record its licence. Until then, A2 stays out of `Content/`.

### D-008 — 2026-11-28 — Proposed — Project source licence
Source stays private/proprietary until the founder decides otherwise. Do not push to a public repository.

### D-009 — 2026-11-28 — Accepted — Git LFS on GitHub Free with a $0 budget
GitHub Free includes 10 GiB LFS storage and 10 GiB/month bandwidth. With the LFS budget at $0, overages are blocked rather than charged. Keep raw sources (`.blend`, 8K textures) **out** of Git. Store them on a local external drive, and commit only import-ready files.

### D-010 — 2026-11-28 — Accepted — Camera collision now, target lock in Milestone C
Target locking needs enemies to target. It ships with the first functional enemy rather than as an untested stub.

### D-011 — 2026-11-29 — Accepted — Third-party agent skills used as reference only
`gamedev-skills/awesome-gamedev-agent-skills` (Apache-2.0, commit c6ca6c4, last updated 2026-11-12) was reviewed: unreal-cpp-gameplay, unreal-enhanced-input, unreal-packaging, camera-systems. All markdown, no scripts. Used to check the Milestone A code and add build/test steps. No code was copied into the project.
Changes it led to: input context now also registered from `ReceivedPlayer()` (robust when a controller spawns mid-game); command-line build, UAT packaging, DataValidation and smoke-run steps in BUILD_GUIDE/TEST_PLAN; UE 5.8 toolchain minimums.

### D-012 — 2026-12-07 — Accepted — Local staging for third-party assets
Use the workspace's ignored asset working directories and track provenance in `ExternalAssets/LicenseRecords`. See [Asset Pipeline](ASSET_PIPELINE.md) for storage limits and promotion steps. Third-party gameplay code stays outside Milestone A. See [Reuse Strategy](REUSE_STRATEGY.md) for candidates.
