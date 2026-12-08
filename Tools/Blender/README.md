# Blender tools (Milestone E)

`inspect_export.py` reports mesh bounds, geometry, materials, rigs, actions and images. It can export a new FBX without modifying the input. Usage and review steps are in [Asset Pipeline](../../Docs/ASSET_PIPELINE.md). Original modular art can use the same review process.

Export conventions (from `Docs/COMPATIBILITY_ASSESSMENT.md` §4): metric, unit scale 1.0, apply transforms, axis settings fixed after a test-cube round trip into UE 5.8, collision named `UCX_<mesh>`, LODs as `<mesh>_LOD1` etc.

Raw `.blend` sources stay off Git (D-009); commit only the scripts and import-ready exports.
