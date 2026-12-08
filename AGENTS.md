# Mahabharata workspace guidance

## Scope and source of truth

- Use Unreal Engine 5.8 as pinned in Mahabharata.uproject.
- Keep Milestone B gated on Milestone A validation. Use Docs/TEST_PLAN.md for acceptance checks, Docs/BUILD_GUIDE.md for setup, and Docs/ARCHITECTURE.md for module ownership.
- Preserve the existing single Mahabharata runtime module and gameplay implementations. C++ owns gameplay rules. Blueprints wire assets.
- Use the installed router and relevant skills in .agents/skills. Keep skills-lock.json intact during milestone validation.
- Keep development files, temporary build files, caches, reports, and staged builds on D: wherever supported. Prefer Saved/Validation/MilestoneA for logs and reports, and Packaged/MilestoneA for the build archive. Configure cache paths per machine or process.
- Obtain approval before installing large software packages. Keep generated files and raw art sources out of version control according to .gitignore and Docs/DECISIONS.md. If Git metadata is missing, establish the intended repository history before creating a new baseline.
- Follow Docs/ASSET_PIPELINE.md for external files. Keep acquisitions free, selected downloads within 250 MiB, and total asset working storage within 1 GiB. Retain licence and inspection records before importing.

## Milestone A validation

1. Confirm the engine root contains Engine/Build/Build.version, Build.bat, RunUAT.bat, and UnrealEditor-Cmd.exe. Confirm the installed Visual Studio C++ toolset and Windows SDK meet the engine requirements.
2. With the editor closed, run Build.bat MahabharataEditor Win64 Development with the absolute -Project path and -WaitMutex. Review errors and project warnings.
3. Add the documented Third Person content pack and verify the soft paths in Config/DefaultGame.ini. Generate /Game/Maps/Dev/L_Dev_Movement using Tools/AssetPipeline/create_dev_movement_map.py inside Unreal Editor. Preserve an existing map. Confirm the output map matches the startup paths in Config/DefaultEngine.ini.
4. Run the Mahabharata.MilestoneA automation filter with UnrealEditor-Cmd in unattended mode and export the report. Check the result for each of the four named tests. Run the DataValidation commandlet and inspect its log.
5. Run the twelve manual checks from Docs/TEST_PLAN.md in PIE. Package Win64 Development with RunUAT BuildCookRun and confirm exit code zero and packaged content files.
6. Launch the packaged game, confirm it loads L_Dev_Movement without a fatal error, repeat the manual checklist, and record the 60-second 1080p performance smoke.
7. Record observed results with date, build, runner, and evidence. Use Blocked for unavailable checks and keep Milestone B gated until Milestone A passes.
