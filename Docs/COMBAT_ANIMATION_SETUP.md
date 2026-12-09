# Milestone B combat animation

The combat training build uses Manny’s `SK_Mannequin` and the `DefaultSlot` already on the output pose path of `ABP_Unarmed`. The existing locomotion graph and grounded jump are used between montages. `bAllowUnanimatedPrototype=False` keeps attacks gated on valid montage playback.

| Montage in `/Game/Combat/Animations` | Manny sequence | In-place UAL1 source | Timing |
| --- | --- | --- | --- |
| `AM_PunchLight` | `AS_Punch_Jab` | `Punch_Jab`, 0.867 s | MB Hit Window from 5/30 to 11/30 seconds |
| `AM_PunchHeavy` | `AS_Punch_Cross` | `Punch_Cross`, 1.000 s | MB Hit Window from 7/30 to 16/30 seconds |
| `AM_Block` | `AS_Punch_Jab` | Preparation frames 0–1 | 0.45 s `Hold` section loops; RMB release blends out in 0.12 s |
| `AM_Dodge` | `AS_Roll` | `Roll`, 1.467 s | 1.55× play rate; displacement follows source frames 2–27 |
| `AM_HitReaction` | `AS_Hit_Chest` | `Hit_Chest`, 0.333 s | Character hit reaction |
| `AM_Death` | `AS_Death01` | `Death01`, 2.400 s | Holds the final pose |

The retarget reused the Milestone A scratch project and its imported Roll and Hit_Chest tracks. The scratch Manny mesh and skeleton were byte-identical to production. The remaining three tracks came from a filtered copy of `ExternalAssets/Raw/universalanimationlibrary/UAL1_Standard.glb`. The same auto-characterized rigs, exact chain mapping and target pose alignment produced the five sequences. The raw sources and generated evidence remain local. See `Saved/Validation/MilestoneB/retarget.log` and `poses.json`.

Manny’s lead hand advances from 27.1 to 66.4 cm in the forward axis from jab frame 4 to frame 5 and peaks at 76.6 cm on frame 6. The cross rear hand reaches 64.6 cm on frame 7, stays near 70 cm through frame 15 and begins retracting thereafter. The montage branching-point states cover the extension and contact portion. During the first two jab frames both feet are planted, the lead fist is elevated in front of the face and the rear fist is tucked. Lead-hand movement is about 0.52 cm over the held slice, giving the loop a small motion without a visible reset.

The in-place roll uses normal CharacterMovement collision. The montage position ramps planar speed through push-off and across the roll, then stops the capsule for the planted stand-up. The supplied training dummies are static meshes. Character hit reaction and death pose playback apply to the skeletal player.

## Launch and validate

```powershell
& 'D:\Mahabharata\Packaged\MilestoneB_Animated\Windows\Mahabharata.exe' -MBCombatTraining
```

LMB jabs, E crosses, RMB guards and Left Alt dodges. Use both attack distances against the two training dummies. For repeatable checks, run `Mahabharata.MilestoneB` in Unreal Automation. For `Tests/probe_combat_pie.py`, use the editor with `-MBCombatTraining -nullrhi -UseFixedTimeStep -FPS=60`, set `MB_COMBAT_REPORT` to an absolute JSON path and invoke the script through `-ExecCmds="py <absolute script path>"`. See [the test plan](TEST_PLAN.md).

For asset maintenance, `MB.AuthorCombatMontages` is an editor-only console command that checks the output slot and authors the montages from the five existing Manny sequences. It writes the montage assets to the production content folder.

## Guard and directional dodge refinement
Founder playtest, 2026-12-09: guard pose slid while moving and roll ignored intended input direction. The revised stationary guard suppresses movement/jump input and clears existing momentum. This is deliberately not a moving guard; an upper-body guard layer with defensive locomotion remains future work. Player input caches the current movement axes even during guard, clears them on completion/cancel, and resolves dodge after input dispatch using camera-relative axes. Neutral dodge follows actor facing. Existing montage travel profile and stamina rules are unchanged. The expanded PIE probe covers planted guard, resumed locomotion, four cardinal rolls, diagonal roll, neutral roll and roll from guard. Compilation, probe execution and founder acceptance of this revision remain pending.
