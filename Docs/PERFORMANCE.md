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

For unattended editor checks on this machine, use `-DDC=InstalledNoZenLocalFallback -LocalDataCachePath=D:/Mahabharata/DerivedDataCache`. This is a per-run filesystem cache fallback. Keep Windows virtual memory enabled. On the packaged greybox, uncapped stationary GPU time was 8.10 ms with the default renderer, 4.91 ms with Lumen off and screen-space reflections, and 7.95 ms with Nanite off. These single-pass comparisons used 840 steady-state frames each. Software Lumen fit the 14 ms GPU budget in the greybox. Compare Nanite and conventional LODs on a representative set of static rocks before choosing. The corrected build completed an offscreen moving route with Enhanced Input. Mean render-thread time was 3.96 ms and P99 frame time was 16.69 ms. A human-driven session with display presentation and physical mouse input remains open. Raw CSV and summaries are in `Saved/Validation/MilestoneA/`.

Matched PIE screenshots in `Saved/Validation/MilestoneA/Jump/default.png` and `ssr.png` show readable Manny and obstacle silhouettes and ground shadows under both settings in the sunlit courtyard. This view has little reflective geometry. Keep software Lumen for the movement review and compare the SSR option again with dressed interiors and reflective props. The final route capture is `Saved/Validation/MilestoneA/Jump/retest-performance.json`.
