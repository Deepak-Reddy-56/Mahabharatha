# Combat animation integration (Milestone B)

The runtime now rejects invisible attacks by default. Source changes alone do not produce animation assets. Keep the original ABP_Unarmed locomotion and grounded jump.

## Local asset work
1. Run `python Tools/AssetPipeline/inventory_combat_clips.py` from the project. Identify actual unarmed punch and guard clips; do not rename a sword swing to a punch. Roll and Hit_Chest were previously retargeted in a scratch project, but their production assets are not verified. If suitable punch/guard clips are absent, report the gap before sourcing alternatives.
2. In UE 5.8.4, use the existing IK rig and retargeting approach in REUSE_STRATEGY.md. Retarget selected in-place sequences to the actual Manny skeleton. Preview hand contact, foot planting, root translation and pose. Do not mix root-motion travel with the current movement-driven dodge.
3. Save montages under /Game/Combat/Animations with exact names AM_PunchLight, AM_PunchHeavy, AM_Block, AM_Dodge, AM_HitReaction, AM_Death. Set the montage slot to DefaultSlot (or update both montage and graph consistently). Ensure ABP_Unarmed has a matching full-body Slot node on the final locomotion pose path. Compile and save the animation blueprint.
4. Add exactly one MB Hit Window notify **state on each attack montage itself**, not the underlying sequence. Align its begin and end with the reviewed fist contact portion. Damage is disabled outside that window. Preview both fists; the current implementation samples hand bones, not a sword. A true alternating combo clip and a per-hand strike selection remain future work.
5. For AM_Block create a section named Hold spanning a stable guard pose segment. Set the montage next section to itself; runtime also requests this. Release should blend back to locomotion. Guard costs stamina on successful impact, not continuously.
6. Use the in-place Roll for AM_Dodge and tune speed/animation rate by visual inspection. Current dodge uses a collision-aware movement impulse and ignores normal move input during the action; distance and foot sliding need playtesting. No invulnerability is implemented.
7. If Hit_Chest and Death01 are suitable, use them for optional character hit/death montages. The cube dummy still has no skeletal animation.
8. Save all approved assets and update the asset register with actual derived paths and provenance. Verify configured soft paths in DefaultGame.ini; the combat directory is listed for cooking. Do not enable bAllowUnanimatedPrototype to conceal missing assets.

## Acceptance
- Build and run Mahabharata.MilestoneB automation. Existing stamina tests include 11 versus 12, exact payment and zero balance. These are vitals unit tests, not end-to-end animation tests.
- Package and launch with -MBCombatTraining. Verify each input plays its montage, no action or damage when unaffordable, exact-cost attack can complete, one target takes damage once per paid attack, no hit outside notify window, no hit when fists miss, guard releases correctly, dodge returns to locomotion and jump remains accepted.
- In the editor interrupt an attack before contact and during contact; confirm authorization/window clear, and no stale hit on next action. Verify montage notifies on the actual runtime mannequin and inspect low-frame-rate contact sampling.
- Record actual evidence. UE compilation, asset import and gameplay remain unverified until performed locally.

## Founder-confirmed source inventory
The local inventory confirms UAL1_Standard.glb contains Punch_Jab (0.867 s), Punch_Cross (1.000 s), Roll (1.467 s), Hit_Chest (0.333 s), Death01 (2.400 s). Map these to AM_PunchLight, AM_PunchHeavy, AM_Dodge, AM_HitReaction and AM_Death respectively. UAL2_Standard.glb includes Melee_Hook and Melee_Hook_Rec for later combos and Sword_Block; no dedicated unarmed guard appears in either inventory. Inspect a stable guard pose from the jab/cross preparation or adapt Sword_Block only if visually appropriate without a weapon. Author AM_Block with a looping Hold section. Do not claim a suitable guard until previewed. Use actual in-place files, not the _RM variants. Local editor asset authoring remains required.
