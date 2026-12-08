# Test Plan

**Rule (spec section 9):** never record a result that was not observed. Each row says *Planned*, *Pass*, *Fail* or *Blocked*, with date, build and who ran it.

## Milestone A playtest record

Founder subsequently reported that the grounded-jump packaged revision feels realistic and explicitly requested progression to combat. Jump feel accepted by founder; detailed PIE checks, current automation report and interactive profiling are still unverified. Start Milestone B source prototype on a separate branch without marking those checks passed.

On 2026-12-08, the founder reported that the revised jump still felt floaty, too high and weightless on landing. The grounded-jump branch proposes 340 cm/s takeoff velocity, gravity scale 1.50, air control 0.15 and unchanged falling braking. At 980 cm/s² world gravity, ideal continuous-motion height is 39.3 cm and airtime 0.463 s. These are estimates, not measured results. A short impact-dependent camera dip and Blueprint-readable landing compression were added; no animation asset has been changed.

New checks (Planned, not executed): verify standing, jogging and sprinting jumps on flat ground; measure height (target 35–45 cm, route tolerance 30–50 cm), airtime, horizontal momentum and landing compression with `Tests/probe_jump_pie.py`; check camera recovery and no input lock, including repeated jumps and wall/tunnel camera collision. Preview Manny's actual landing pose and inspect available landing clips locally; a skeletal animation change is still pending. Run `Mahabharata.MilestoneA.Movement.LandingFeedback` in the editor and `Mahabharata.MilestoneA.Movement.CourtyardRoute` in a possessed game on the development map. The latter is a ClientContext test, not a headless editor-only test. Do not mark Milestone A complete until the founder accepts the revised build and remaining checks are recorded.


On 2026-12-07 the founder reported 12 passes on the original Win64 Development package in `Packaged/MilestoneA/Windows`. The report covers launch, visible character, WASD, mouse camera rotation, walk, jog, sprint, jump, wall collision, camera obstacle handling, generally natural animation and clean exit. The founder accepted the greybox and Manny for this stage and flagged the jump as unrealistic. The report supplied no editor observations or frame timings.

The detailed checklist below includes additional conditions such as the precise pitch limits, ramp angles, mouse recapture and sensitivity persistence. The founder's report applies to the original package. The jump revision has a separate executable and acceptance record.

### Automated (UE Automation, `Source/Mahabharata/Tests/MBMilestoneATests.cpp`)
| ID | Test | Checks | Status |
|---|---|---|---|
| A-AUTO-1 | `Mahabharata.MilestoneA.Input.BuildsAllActions` | All 5 actions + context created; value types; one mapping per key | Pass |
| A-AUTO-2 | `Mahabharata.MilestoneA.Input.MoveDirections` | W/S/A/D produce (0,1)/(0,−1)/(−1,0)/(1,0) through their modifiers | Pass |
| A-AUTO-3 | `Mahabharata.MilestoneA.Input.SkipsInvalidKeys` | `None` keys are ignored | Pass |
| A-AUTO-4 | `Mahabharata.MilestoneA.Settings.SensitivityClamp` | Sensitivity clamps to [0.1, 5]; SetToDefaults restores | Pass |

### Manual (in PIE, then repeated in the packaged build)
| ID | Steps (map `L_Dev_Movement`) | Expected | Status |
|---|---|---|---|
| A-MAN-1 | Hold W, then W+D | Moves forward, then diagonally; diagonal speed not faster than straight | Blocked ? interactive run pending |
| A-MAN-2 | Move mouse right / up | Camera turns right / looks up (not inverted) | Blocked ? interactive run pending |
| A-MAN-3 | Look fully up and down | Pitch stops at about +40° / −65° | Blocked ? interactive run pending |
| A-MAN-4 | Tap Ctrl, move; tap Ctrl again | Walk speed (~1.8 m/s), then back to jog (~4.2 m/s) | Blocked ? interactive run pending |
| A-MAN-5 | Hold Shift while moving, release | Sprint (~6.4 m/s), then back to previous gait | Blocked ? interactive run pending |
| A-MAN-6 | Space on flat ground; at the 2 m ledge | Jumps; cannot reach the top of the 2 m ledge | Blocked ? interactive run pending |
| A-MAN-7 | Walk up the 15° and 30° ramps, then the 45° ramp | First two walkable; 45° is not (walkable limit ~44.8°) | Blocked ? interactive run pending |
| A-MAN-8 | Climb the 20 cm stairs | Steps up smoothly without jumping | Blocked ? interactive run pending |
| A-MAN-9 | Walk into the tunnel and turn the camera | Camera pulls in under the roof; never shows through the walls | Blocked ? interactive run pending |
| A-MAN-10 | Back into the wall corner, swing camera into the wall | Camera stays in front of the wall; when very close the mesh hides instead of clipping | Blocked ? interactive run pending |
| A-MAN-11 | Alt+Tab out and back in the packaged build | Mouse recaptured; input still works | Blocked ? interactive run pending |
| A-MAN-12 | Quit; in `Saved/Config/Windows/GameUserSettings.ini` add `MouseSensitivity=2.0` under `[/Script/Mahabharata.MBGameUserSettings]`; relaunch | Look speed doubles | Blocked ? interactive run pending |

### Build and content checks
| ID | Check | Expected | Status |
|---|---|---|---|
| A-BUILD-1 | Command-line `Build.bat` of `MahabharataEditor` | 0 errors; no warnings in project files | Pass |
| A-BUILD-2 | `-run=DataValidation` | No errors | Pass, 130 assets checked |
| A-BUILD-3 | `RunUAT BuildCookRun` (Development) | `BUILD SUCCESSFUL`, exit 0, pak files present | Pass |
| A-BUILD-4 | Smoke run with `-abslog` | `LoadMap(/Game/Maps/Dev/L_Dev_Movement)`, no `Fatal error` | Pass |

### Input debugging (when any input test fails)
In PIE, open the console (`), run `showdebug enhancedinput`, press the keys and note: is `IMC_MBDefault` listed as active, at what priority, and what values the actions show. `Input.+key W` injects a key press without a keyboard event.

### Performance smoke (packaged Development build, 1080p)
| ID | Steps | Record | Status |
|---|---|---|---|
| A-PERF-1 | `stat fps`, `stat unit` in `L_Dev_Movement`, 60 s run-around | Avg FPS, Game/Draw/GPU ms (into PERFORMANCE.md) | Blocked ? run-around pending. Stationary capture recorded. |

## Milestone B animated combat

Runner: Codex, 2026-12-08, UE 5.8.4 (`58902052`), `feature/milestone-b-combat`, Win64 Development. The founder authorized this integration based on acceptance of the grounded-jump build. The outstanding Milestone A manual checklist remains open.

| Check | Result and observation |
| --- | --- |
| Editor compilation | Pass. MSVC 14.50 and Windows SDK 10.0.26100.0. |
| Unreal automation | Pass. `Mahabharata.MilestoneB.Vitals` and `Mahabharata.MilestoneB.GuardAngle`. |
| Content validation | Pass. Data Validation exited with zero errors and warnings. |
| Insufficient stamina and exact payment | Pass. 11 stamina produced no montage or damage. At exactly 12 and 24 stamina, respectively, both actions committed and reduced stamina to zero. |
| Manny punch poses and contact | Pass. Lead and rear hands moved 79.8 and 88.1 cm from idle during their montages. Each dummy health change occurred once while `Active`, at 0.167 s for 25 damage and 0.233 s for 45 damage. |
| Range and interruption | Pass. No damage to an out-of-range dummy. Interruptions before and during contact cleared paid authorization and returned to idle. |
| RMB guard | Pass. Held across three loop crossings with 0.37 cm maximum hand drift. Release returned the hand to its locomotion pose. |
| Left Alt dodge | Pass. Roll displaced 89.8 cm on flat ground, with 0 cm travel during stand-up. An obstacle limited travel to 26.4 cm. |
| Locomotion and jump | Pass. The pawn covered 361.3 cm during the forward and jump input sequence. Jump height was 39.3 cm. |
| Win64 Development archive and training launch | Pass. RunUAT exited 0 and archived `.pak`, `.utoc` and `.ucas`. The executable loaded `L_Dev_Movement` with `-MBCombatTraining`, two live dummies and all six montages. |
| Packaged courtyard movement regression | Pass. The normal courtyard run at a 60 FPS cap covered 244.4 m in 60.01 s with eight takeoffs and jump heights of 39.29–39.32 cm. |
| 1080p offscreen courtyard route with training enabled | Fail. The Intel UHD run averaged 4.23 FPS and captured six takeoffs out of eight. Each observed jump rose about 39.3 cm. A fixed-step NullRHI training run produced eight jumps in range and two extra falling transitions over course geometry. |

Evidence is under `Saved/Validation/MilestoneB/`, including `editor-build.log`, `Automation/index.json`, `data-validation.log`, `poses.json`, `combat-pie.json`, `package-console.log`, `packaged-smoke.log`, `packaged-headless.log` and `packaged-movement.log`. The rendered PIE run confirmed both punch poses and timed damage. The full probe used evaluated bones with NullRHI and a 60 Hz fixed simulation. Launch and controls are in [Combat animation setup](COMBAT_ANIMATION_SETUP.md).

## Later milestones (summary from spec)
B: attack timing, duplicate-damage prevention, block and stamina. C: arrow collision, AI navigation, unreachable targets. D: enemy death, encounter progression, checkpoint recovery, pause and restart. E: asset licensing completeness. G: packaged stability, full performance pass.
