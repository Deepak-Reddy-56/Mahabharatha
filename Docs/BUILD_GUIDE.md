# Build Guide — Milestone A

Target machine: Windows 11, i5-12450HX, RTX 4050 Laptop 6 GB, 16 GB RAM. Everything below is free.

## 1. One-time installs
1. **Epic Games Launcher** → Unreal Engine tab → Library → install **5.8** (latest hotfix). In *Options*, untick target platforms you don't need (Android, iOS, Linux) to save ~20 GB.
2. **Visual Studio 2026 (recommended) or 2022 version 17.14+, Community edition**. Select *Game development with C++*, MSVC x64/x86 (UE minimum 14.38, recommended 14.50), Windows SDK (UE-supported minimum 10.0.22621.0, choose 10.0.26100.0), and *.NET Framework 4.8 SDK* for SwarmInterface. The C++ workload includes MSBuild. Build.bat and RunUAT automatically select Unreal's bundled .NET SDK 10.0. Under Installation locations, use `D:/VisualStudio/2026/Community` for the IDE, `D:/VisualStudio/PackageCache` for downloads, and `D:/VisualStudio/Shared` for shared components if selectable. Some shared prerequisites still occupy C:.
3. **Git for Windows** and `git lfs install` (once per machine).
4. Optional: **Rider** (free for non-commercial use — check the licence before relying on it for a commercial project) or VS Code + the C/C++ extension.

## 2. First open
1. Put this repository at a short path without spaces, e.g. `D:\Mahabharata` (long paths break some UE tools).
2. Right-click `Mahabharata.uproject` → **Generate Visual Studio project files**. (If the option is missing, open the `.uproject` with the launcher once to associate it.)
3. Open the generated solution, set configuration **Development Editor | Win64**, startup project **Mahabharata**, and **Build** (Ctrl+Shift+B). Expect 5–15 minutes for the first build.
   - If RAM runs out (16 GB), close Chrome and the editor during builds. You can also limit parallel compile jobs: `%APPDATA%\Unreal Engine\UnrealBuildTool\BuildConfiguration.xml` → `<ParallelExecutor><MaxProcessorCount>6</MaxProcessorCount></ParallelExecutor>`.
4. Run (F5) or double-click the `.uproject`. The first editor launch compiles shaders (can take 20–40 minutes; later launches are fast).
   - The editor will warn that `L_Dev_Movement` doesn't exist yet. That's expected — step 4 creates it.

### Command-line build (same result, reproducible; editor must be closed)
```
"D:\UE_5.8\Engine\Build\BatchFiles\Build.bat" MahabharataEditor Win64 Development ^
  -Project="D:\Mahabharata\Mahabharata.uproject" -WaitMutex
```
Fix every error, and every warning in our files. Paste the full output if you need help.

To keep the Unreal Build Accelerator cache on D:, add `-UBARootDir=D:/Mahabharata/DerivedDataCache/UBA`. For unattended editor checks, use the per-run cache flags in [Performance](PERFORMANCE.md).

## 3. Verify the placeholder mannequin (Epic content, UE-only)
The installed 5.8.4 Third Person template declares the High Characters resource. The placeholder set in this workspace comes from `D:/UE_5.8/Templates/TemplateResources/High/Characters/Content/Mannequins`. Its package paths match `Config/DefaultGame.ini`. The steps below are the editor fallback if these files are missing.

Content Drawer → **+ Add** → **Add Feature or Content Pack** → **Blueprint Feature** tab → **Third Person** → *Add to Project*.

Then check that these assets exist (search in the Content Drawer):
- `SKM_Manny_Simple` (skeletal mesh)
- `ABP_Unarmed` (animation Blueprint)

If either has a different path or name in your 5.8 install, update **Edit → Project Settings → Game → Mahabharata Placeholders**. The pack also adds its own Blueprints and a map; leave them — we don't use them, and they will be deleted when original characters arrive (Milestone E).

## 4. Create the test map when missing
**Tools → Execute Python Script…** → `Tools/AssetPipeline/create_dev_movement_map.py`.
It creates and saves `/Game/Maps/Dev/L_Dev_Movement`. If the script errors, copy the Output Log text and send it back. Manual fallback: File → New Level → *Basic*, add some cubes, save as `Content/Maps/Dev/L_Dev_Movement`.

## 5. Play
Open `L_Dev_Movement` and press **Play** (Alt+P). Controls:

| Action | Default key |
|---|---|
| Move | W A S D (or arrow keys) |
| Look | Mouse |
| Jump | Space |
| Sprint (hold) | Left Shift |
| Walk toggle | Left Ctrl |

Rebind defaults under **Project Settings → Game → Mahabharata Input**.

## 6. Run the automation tests
Editor: **Tools → Session Frontend → Automation** → filter `Mahabharata` → tick all → *Start Tests*.

Headless (from a terminal; adjust paths):
```
"D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" ^
  "D:\Mahabharata\Mahabharata.uproject" ^
  -ExecCmds="Automation RunTests Mahabharata.MilestoneA" -TestExit="Automation Test Queue Empty" -unattended -nullrhi -nosplash ^
  -ReportExportPath="D:\Mahabharata\Saved\Validation\MilestoneA\Automation"
```
Check the JSON report (or `Test Completed` lines in `Saved/Logs/Mahabharata.log`) and **confirm the four original tests and the new LandingFeedback editor test ran (five editor tests total)**. The CourtyardRoute test additionally requires a possessed game client. A wrong filter runs nothing and still looks clean.

Content check (run before every package):
```
UnrealEditor-Cmd.exe "D:\Mahabharata\Mahabharata.uproject" -run=DataValidation -unattended
```

## 7. Package a Windows build
Use the command line, so every build is reproducible (the editor's *Platforms → Windows → Package Project* runs the same steps):
```
"D:\UE_5.8\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun ^
  -project="D:\Mahabharata\Mahabharata.uproject" -noP4 -platform=Win64 -clientconfig=Development ^
  -build -cook -stage -pak -archive -archivedirectory="D:\Mahabharata\Packaged\MilestoneA" -utf8output
```
- Success = `BUILD SUCCESSFUL`, exit code 0, and `.pak/.utoc/.ucas` files under `...\Windows\Mahabharata\Content\Paks`.
- On failure, UAT prints the path to `Log.txt` and the cook log (`Cook-*.txt`). Search for the **first** `Error:`.
- In 5.8, `Saved/Cooked` no longer holds the cooked assets (Zen store). **Always ship the archived folder built with `-pak`**, never loose files.
- The first cook is slow (all shaders). It is not hung if the cook log keeps growing.

Smoke run with a log:
```
D:\Mahabharata\Packaged\MilestoneA\Windows\Mahabharata.exe -log -windowed -ResX=1280 -ResY=720 -abslog="D:\Mahabharata\Packaged\MilestoneA\smoke.log"
```
`smoke.log` should contain `LoadMap` with `/Game/Maps/Dev/L_Dev_Movement` and no `Fatal error`. Then work through the manual checklist in `Docs/TEST_PLAN.md`.

## 8. Git

This workspace has an existing baseline at `fce821d`. Review status and the LFS rules before staging any files. Use `git lfs install` if the local client still needs its LFS filters configured.
Before pushing to GitHub: make the repository **private** (D-008). In GitHub billing, set the **Git LFS budget to $0** so overages are blocked rather than charged (D-009).
