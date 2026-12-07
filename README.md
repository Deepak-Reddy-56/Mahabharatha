# Blender tools (Milestone E)

Python scripts here will generate original modular assets (tents, banners, shields, barricades, wooden structures, armour pieces) and handle export to Unreal.

Export conventions (from `Docs/COMPATIBILITY_ASSESSMENT.md` §4): metric, unit scale 1.0, apply transforms, axis settings fixed after a test-cube round trip into UE 5.8, collision named `UCX_<mesh>`, LODs as `<mesh>_LOD1` etc.

Raw `.blend` sources stay off Git (D-009); commit only the scripts and import-ready exports.
