# Architecture

Living document. Updated at the end of each milestone. Status as of **Milestone A**.

## Principles
- C++ owns gameplay rules. Blueprints only wire assets (meshes, anim BPs, VFX, sounds). (D-002)
- One module (`Mahabharata`), folders by feature. Split into more modules only when build times demand it.
- Tunable numbers live in data assets (combat, enemies) or `UDeveloperSettings` (project-wide), never as magic numbers in logic.
- No dependency is added until a milestone needs it.

## Module layout
```
Source/Mahabharata/
  Mahabharata.h/.cpp        module + LogMahabharata
  Core/                     game mode, player controller, settings, input
  Characters/               player character (enemies arrive in C)
  Combat/   (B)             damage interface, hit windows, weapons
  AI/       (C–D)           AI controllers, BT tasks/services, perception
  Encounters/ (D)           encounter director, attack-token scheduler
  UI/       (D)             HUD, pause menu, settings menu
  Save/     (D)             checkpoints
  Tests/                    automation tests (compiled only in dev builds)
```

## Milestone A classes

| Class | Role |
|---|---|
| `AMBGameMode` | Default game mode. Spawns `AMBPlayerCharacter` with `AMBPlayerController`. |
| `AMBPlayerController` | Builds the Enhanced Input actions once (`GetInputActions()`), adds the mapping context, clamps camera pitch. |
| `UMBInputSettings` | Project Settings page listing default keys per action. |
| `MBDefaultInput::Build` | Pure function: settings → actions + mapping context with the right modifiers. Unit-tested. |
| `UMBGameUserSettings` | Player settings saved to `GameUserSettings.ini` (mouse sensitivity, invert Y). |
| `UMBPlaceholderSettings` | Soft paths to the placeholder mannequin mesh/anim BP. |
| `AMBPlayerCharacter` | Movement and camera. Gait (walk/jog/sprint), spring-arm camera with collision probe and lag, hides the mesh when the camera is inside it. |

### Input flow
```
UMBInputSettings (ini) ──Build()──▶ FMBInputActions (owned by AMBPlayerController)
                                         │
     EnhancedInputLocalPlayerSubsystem ◀─┤ AddMappingContext (ReceivedPlayer / BeginPlay, once)
                                         │
     AMBPlayerCharacter::SetupPlayerInputComponent ── BindAction(Move/Look/Jump/Sprint/ToggleWalk)
```
`GetInputActions()` builds lazily, so it doesn't matter whether pawn input setup or controller `BeginPlay` runs first. The context is added from `ReceivedPlayer()` (after the local player is assigned) and from `BeginPlay`, guarded by `HasMappingContext`, so it is added exactly once whatever the spawn order. Because the controller owns it, it survives pawn death and respawn (Milestone D checkpoints).

**Rebinding plan (Milestone D):** enable Enhanced Input *User Settings*; when building each mapping in `MBDefaultInput::Build`, give it Player Mappable Key Settings with a stable name (e.g. `MB.MoveForward`); register the context with the user settings; the menu calls `MapPlayerKey` / `UnMapPlayerKey` and `SaveSettings`. Editing the mapping context directly would not save per player.

### Camera collision
`USpringArmComponent` sweeps a 12 cm sphere on the **Camera** trace channel from the pivot to the desired camera position, and shortens the arm on hit. Geometry that should not block the camera (foliage, banners, small debris) must set *Camera* collision to *Ignore* — this goes in the asset import checklist for Milestone E.

## Milestone B initial prototype (source only, compilation pending)

UMBVitalsComponent owns health, stamina and recovery; UMBCombatComponent owns provisional timed combat states and one-hit-per-target tracking. UMBCombatSettings exposes initial balance values. AMBTrainingDummy provides an opt-in damageable cube target, and AMBCombatHUD draws a minimal Canvas HUD without a new UI module. Native Enhanced Input now exposes four combat actions. The current forward overlap volume and timed states are temporary: replace with montage notify windows and blade sweeps when actual sword and animations are integrated. The combined vitals component avoids extra components for this first pass; split only if requirements justify it.

## Planned (not yet implemented)
- **B — Combat core:** `IMBDamageable` interface; `UMBCombatComponent` with light/heavy attacks; `UAnimNotifyState_MBHitWindow` opens a hit window and keeps a per-swing `TSet` of actors already hit (no duplicate damage); `UMBHealthComponent`, `UMBStaminaComponent`; `UMBAttackData` / `UMBWeaponData` data assets; directional block and dodge.
- **C — First enemy + target lock:** `AMBEnemyCharacter`; `AMBAIController` with AIPerception (sight, damage); Behavior Tree + Blackboard; target lock switches the player to strafe mode and drives the camera toward the target.
- **D — Coordination (clean-room, D-004):** `UMBEncounterDirector` (world subsystem) holds a fixed number of attack tokens per target. Enemies request a token before attacking; the director grants by distance, time since last attack and archetype weight, so 8–12 enemies circle but only 1–3 strike at once. Archers request ranged tokens on a separate budget. EQS picks circling and flanking spots.
