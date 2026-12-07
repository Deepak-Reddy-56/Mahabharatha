# Performance

Target: **1080p, 60 FPS (16.6 ms)** on i5-12450HX / RTX 4050 Laptop 6 GB / 16 GB RAM, measured on **packaged** builds, laptop plugged in, Windows power mode *Best performance*.

## Budgets (initial, revise after first measurements)
| Area | Budget |
|---|---|
| Frame (GPU) | ≤ 14 ms (headroom for spikes) |
| Game thread | ≤ 8 ms with 8–12 active enemies |
| VRAM | ≤ 4.5 GB (leave room for the OS and browser) |
| Process RAM | ≤ 6 GB |
| Textures | Hero 2K, props 1K, debris 512 |
| Active combat AI | 8–12 |

## Settings applied in Milestone A (`Config/DefaultEngine.ini`)
| Setting | Value | Why |
|---|---|---|
| Hardware ray tracing | Off | Spec section 8; too expensive on a 6 GB laptop GPU |
| Lumen | Software, GI + reflections | Good look without RT hardware. First thing to drop (to SSGI) if GPU-bound |
| Virtual Shadow Maps | On | UE5 default; pairs with Nanite. Re-check cost in Milestone E |
| AA | TSR | Allows TSR upscaling (screen percentage < 100) if needed |
| Substrate | Off | Fewer shader permutations; faster compiles |

## How to measure
1. Package a Development build (Build Guide, step 7).
2. In the game console (` key): `stat fps`, `stat unit`, `stat gpu`, `stat memory`.
3. For a frame-time distribution: console `csvprofile start`, play for 60 s, `csvprofile stop`; the CSV lands in `Saved/Profiling/CSV`. Summarise avg/P95/P99 frame time.
4. For bottlenecks: **Unreal Insights** (`-trace=default,gpu`).

## Results log
| Date | Build | Map | Avg FPS | P95 ms | GPU ms | Game ms | VRAM | RAM | Notes |
|---|---|---|---|---|---|---|---|---|---|
| — | — | — | — | — | — | — | — | — | No measurements yet |
