# Reuse Strategy

Milestone A uses native Character Movement, Spring Arm, Enhanced Input, game user settings and Engine Automation. For later milestones, prefer native Behavior Trees, Blackboard, AI Perception, NavMesh and EQS. Use the existing Mahabharata module and thin Blueprint wiring as specified in D-002.

| Reference | Licence and integration evidence | Decision |
| --- | --- | --- |
| [ActionRPGV5](https://github.com/dahlgrenmartin/ActionRPGV5) | MIT code notice, with Epic sample-derived content governed separately. GAS and sample architecture add scope. UE 5.8 untested here. | Study only |
| [Target System](https://github.com/mklabs/ue4-targetsystemplugin) | MIT, UE4-oriented C++ plugin with target-selection and camera integration. UE 5.8 untested here. | Reference camera behavior when target lock enters scope |
| [CombatAI](https://github.com/michael-gambardella/CombatAI) | All rights reserved. Public architecture descriptions cover general attack coordination. | Independently design coordination under D-004 |
| [DlgSystem](https://github.com/NotYetGames/DlgSystem) | MIT, upstream lists UE 5.8, includes runtime and editor modules with dialogue graphs and participant contracts. | Revisit if branching dialogue needs authoring tools |
| [SUQS](https://github.com/sinbad/SUQS) | MIT, plugin couples quest state to Data Tables, a quest API and editor setup. UE 5.8 untested here. | Revisit if quest requirements exceed the native data and save path |
| [Lyra](https://dev.epicgames.com/documentation/en-us/unreal-engine/lyra-sample-game-in-unreal-engine) | Epic sample terms. Game Features, Experiences and GAS add dependencies. | Study input, camera and animation patterns |

Before copying any eligible code, pin the exact revision, verify its licence and module dependencies, and compile it in an isolated UE 5.8 project. Carry required notices with any code adopted.

## Training courtyard implementation after founder approval

The existing asset register and licence records cover the CC0 Quaternius and Kenney files and the UE-only Manny placeholder. The inspection rechecked all 141 download hashes, all four selected GLBs and the 24 OBJ models. The 1K Poly Haven surfaces and boulder remain scenery candidates. The movement revision uses the existing Manny, unarmed animation blueprint and greybox.

| Role | Selected source and inspection result |
| --- | --- |
| Sword | Start with `Sword.obj`, 438 vertices and 872 triangles. Its tip points along source +Y. The wooden grip spans Y -0.544 to +0.506 around the origin. Overall length is 5.453 unitless OBJ units. At a provisional 85 cm in game, use 15.59 cm per source unit, then fit to Manny's right-hand socket in a posed preview. `Sword_2.obj` is a 942-triangle alternative. Both use five flat-colour MTL slots and have zero UV coordinates. Use shared plain materials or bake the colours to vertex colour during conversion. |
| Light attacks | UAL2 in-place `Sword_Regular_A` (0.43 s) and `Sword_Regular_B` (0.53 s) have separate recovery clips of 0.97 s and 1.03 s. Author two montage sections with one input buffer and animation-reviewed hit windows. |
| Heavy and guard | Inspect one readable strike from UAL2 `Sword_Heavy_Combo` (4.33 s) and the hold pose in `Sword_Block` (1.23 s). UAL1 `Sword_Idle` (1.67 s) supplies a neutral pose. Preview the weapon through the complete montage before setting notify times. |
| Dodge, hit and death | UAL1 `Roll` (1.47 s), `Hit_Chest` (0.33 s), `Hit_Head` (0.43 s), `Death01` (2.40 s) and UAL2 `Hit_Knockback` (0.83 s). Compare distance and foot planting in the root-motion and in-place variants before choosing dodge travel. |
| Contact audio | Audition `impactWood_light_000.ogg` for a dummy strike and `impactMetal_light_000.ogg` for a successful guard, with adjacent numbered variations. Import only the selected sounds at matched perceived loudness. |

**Manny retarget check, 2026-12-07.** Each source skin has 65 joints. Of these, 53 names match the 89-bone runtime Manny mesh case-insensitively. A scratch UE 5.8.4 project imported selected in-place tracks from the actual GLBs via Interchange. Both IK rigs auto-characterized. Exact chain mapping and target pose alignment produced Manny `SK_Mannequin` sequences for `Sword_Regular_A`, `Sword_Block`, `Roll` and `Hit_Chest`. Sampling the right-hand component-space translation at five times per output confirmed motion. Interchange warned that the source skinned mesh ignores parent transforms, and compression reported loading import-data dependencies. Check grip, foot planting, root travel and silhouette in a posed preview before promoting any clip. Evidence is in `Saved/Validation/MilestoneA/Jump/retarget-results.json` and `retarget.log`.

Milestone B reused the scratch import and IK retarget settings for the in-place unarmed set. See [Combat animation setup](COMBAT_ANIMATION_SETUP.md) for the production paths and the contact, guard and roll timing.

1. Add a separate greybox training map, the dummy, a right-hand weapon socket, a weapon data asset and thin montage wiring. Verify grip, pose, contact and orientation in Manny's frame. Keep the movement course available for regression.
2. Add health, stamina and combat components to the existing runtime module. Expose health and stamina changes to a minimal HUD. Let a damageable interface handle both dummy and future characters. Keep damage, stamina costs, block angle, recovery and buffer timings in data.
3. The current default input context uses WASD/arrows, mouse motion, Space, Left Shift and Left Ctrl. LMB, RMB and Left Alt are available. Try one LMB action that begins a shared attack anticipation immediately on press. Release before the commitment threshold selects light, holding through it commits heavy once. Measure tap latency and guard against release firing a second attack. If the shared anticipation makes light attacks feel slow, give heavy its own configurable key. RMB starts directional guard while held and Left Alt requests dodge.
4. Make active montage notifies own the hit window. Sweep the moving blade between the previous and current sampled poses. Track actors hit once per swing and clear the set on a new swing. Close windows and clear buffers on interruption, montage end and death. Permit guard/dodge cancellation only in authored recovery windows. Resolve incoming direction against guard facing and check stamina before committing an action.
5. Cover damage and death, stamina cost, regeneration and insufficient stamina, front/back guard, duplicate contacts, active-window boundaries, legal transitions, interruption and invalid inputs. Exercise the dummy, HUD and all locomotion regressions in the courtyard and packaged build. Profile at 1080p. Founder approval of the corrected movement build precedes gameplay implementation.
