# Test Plan

**Rule (spec section 9):** never record a result that was not observed. Each row says *Planned*, *Pass*, *Fail* or *Blocked*, with date, build and who ran it.

## Milestone A — status on 2026-11-28

> **No test has been executed yet.** The code was written in an environment without Unreal Engine or Windows. It has **not been compiled**. The first action for the founder is to build it and run the tests below.

### Automated (UE Automation, `Source/Mahabharata/Tests/MBMilestoneATests.cpp`)
| ID | Test | Checks | Status |
|---|---|---|---|
| A-AUTO-1 | `Mahabharata.MilestoneA.Input.BuildsAllActions` | All 5 actions + context created; value types; one mapping per key | Planned |
| A-AUTO-2 | `Mahabharata.MilestoneA.Input.MoveDirections` | W/S/A/D produce (0,1)/(0,−1)/(−1,0)/(1,0) through their modifiers | Planned |
| A-AUTO-3 | `Mahabharata.MilestoneA.Input.SkipsInvalidKeys` | `None` keys are ignored | Planned |
| A-AUTO-4 | `Mahabharata.MilestoneA.Settings.SensitivityClamp` | Sensitivity clamps to [0.1, 5]; SetToDefaults restores | Planned |

### Manual (in PIE, then repeated in the packaged build)
| ID | Steps (map `L_Dev_Movement`) | Expected | Status |
|---|---|---|---|
| A-MAN-1 | Hold W, then W+D | Moves forward, then diagonally; diagonal speed not faster than straight | Planned |
| A-MAN-2 | Move mouse right / up | Camera turns right / looks up (not inverted) | Planned |
| A-MAN-3 | Look fully up and down | Pitch stops at about +40° / −65° | Planned |
| A-MAN-4 | Tap Ctrl, move; tap Ctrl again | Walk speed (~1.8 m/s), then back to jog (~4.2 m/s) | Planned |
| A-MAN-5 | Hold Shift while moving, release | Sprint (~6.4 m/s), then back to previous gait | Planned |
| A-MAN-6 | Space on flat ground; at the 2 m ledge | Jumps; cannot reach the top of the 2 m ledge | Planned |
| A-MAN-7 | Walk up the 15° and 30° ramps, then the 45° ramp | First two walkable; 45° is not (walkable limit ~44.8°) | Planned |
| A-MAN-8 | Climb the 20 cm stairs | Steps up smoothly without jumping | Planned |
| A-MAN-9 | Walk into the tunnel and turn the camera | Camera pulls in under the roof; never shows through the walls | Planned |
| A-MAN-10 | Back into the wall corner, swing camera into the wall | Camera stays in front of the wall; when very close the mesh hides instead of clipping | Planned |
| A-MAN-11 | Alt+Tab out and back in the packaged build | Mouse recaptured; input still works | Planned |
| A-MAN-12 | Quit; in `Saved/Config/Windows/GameUserSettings.ini` add `MouseSensitivity=2.0` under `[/Script/Mahabharata.MBGameUserSettings]`; relaunch | Look speed doubles | Planned |

### Build and content checks
| ID | Check | Expected | Status |
|---|---|---|---|
| A-BUILD-1 | Command-line `Build.bat` of `MahabharataEditor` | 0 errors; no warnings in project files | Planned |
| A-BUILD-2 | `-run=DataValidation` | No errors | Planned |
| A-BUILD-3 | `RunUAT BuildCookRun` (Development) | `BUILD SUCCESSFUL`, exit 0, pak files present | Planned |
| A-BUILD-4 | Smoke run with `-abslog` | `LoadMap(/Game/Maps/Dev/L_Dev_Movement)`, no `Fatal error` | Planned |

### Input debugging (when any input test fails)
In PIE, open the console (`), run `showdebug enhancedinput`, press the keys and note: is `IMC_MBDefault` listed as active, at what priority, and what values the actions show. `Input.+key W` injects a key press without a keyboard event.

### Performance smoke (packaged Development build, 1080p)
| ID | Steps | Record | Status |
|---|---|---|---|
| A-PERF-1 | `stat fps`, `stat unit` in `L_Dev_Movement`, 60 s run-around | Avg FPS, Game/Draw/GPU ms (into PERFORMANCE.md) | Planned |

## Later milestones (summary from spec)
B: attack timing, duplicate-damage prevention, block and stamina. C: arrow collision, AI navigation, unreachable targets. D: enemy death, encounter progression, checkpoint recovery, pause and restart. E: asset licensing completeness. G: packaged stability, full performance pass.
