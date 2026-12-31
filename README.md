# Quadrotor trajectory tracking with a Pixhawk 6C and RflySim

This repository contains a Windows simulation panel, archived controller sources, recorded bench exchanges and analysis tools for sinusoidal tracking, circular climbs and a multistage inspection. The selected dataset contains **12 runs, 24 controller trajectories and 40 scores**.

[User guide](Pixhawk6C_HIL_User_Guide.pdf) · [Case and figure guide](Test_Cases_and_Paper_Figures.pdf) · [Summary CSV](Portable/Bundled_Runs/By_Duration/Summary.csv) · [Portable archive](Portable.zip)

![English trajectory tracking panel](Screenshots/Trajectory_Tracking_Panel_EN.png)

## First replay

1. On a Windows x64 PC with RflySim installed, extract [Portable.zip](Portable.zip) into a writable folder. Alternatively, use the complete [Portable](Portable) directory from a checkout. Keep its subdirectories together.
2. Point `PSP_PATH` to the toolchain root containing `CopterSim`, `RflySim3D` and `Python38`. Open `Verify.cmd`. It verifies the portable files and checks libraries without opening a serial port.
3. Open `StartPanel.cmd`. Select the 12 s series and **03 — Circular climb, nominal**. Close CopterSim, keep only one local viewer and choose **Replay bundled data**. The replay does not need a board.
4. For several turns, choose case 09 and clear **First 12 s only**. Change the displayed controller to compare the recorded branches. Playback speed and scene height offsets do not enter the scores.

The tested toolchain used CopterSim Free 5.0.2, RflySim3D UE4 Free 5.02 and 64-bit CPython 3.12.10 in the Python38 folder. If the bench dependencies are missing, `InstallOffline.cmd` installs the supplied packages locally for **CPython 3.12 x64 only**. See [dependency provenance](Portable/Offline_Packages/Source.txt).

## What ran on the board

The custom board modules integrate the control law and quadrotor dynamics with a 0.1 ms step. CopterSim updates position from block mean velocities and returns the position to the board. The exchange intervals are 0.05 s for paper49 and 0.10 s for paper410 in simulation time. RflySim3D visualizes the recorded poses. The C++ player interpolates for display.

This is a **non-real-time hardware-in-the-loop bench experiment**. Replay reads existing records. Only a completed bench run generates new measurements. The recorded validation does not demonstrate physical flight or a real-time sensor-to-motor loop.

For a bench run use the original configured, disarmed 6C with both custom modules. Remove the propellers, disconnect motor power and use USB power only. Close other serial clients and CopterSim. Check both module responses in the panel before selecting **Run selected case**. The tested firmware was a custom PX4 1.13.2 build. A stock build of the same version may lack both modules. The portable package has no firmware installer. Archived firmware files are preserved for provenance.

## Test matrix

| Cases | Reference | Conditions in case order | Computation | Score windows |
|---|---|---|---|---|
| 01 / 02 | Sine | Clean / noisy | FSMC–SCFO | 12 s |
| 03 / 04 | Circle | Nominal / 50% perturbation | FSMC–SCFO | 12 s |
| 05 / 06 | Circle with noise | Nominal / 50% perturbation | FSMC–SCFO | 12 s |
| 07 / 08 | Inspection | Clean / noisy | FSMC–SCFO | 60 s |
| 09 / 10 | Circle | Nominal / 50% perturbation | Four controllers | 12 and 100 s |
| 11 / 12 | Circle with noise | Nominal / 50% perturbation | Four controllers | 12 and 100 s |

Cases 01–08 use integral RMSE. Cases 09–12 use sample RMSE for FSMC–SCFO, PID, ADRC and SMC. The 12 s prefix and the full 100 s window share one recording per case. The short window includes the 12 s endpoint. In a four-branch trace, four rows with the same sequence number share one exchange.

- [12 s scores](Portable/Bundled_Runs/By_Duration/12s/Summary.csv) include six standalone runs and 16 prefix scores.
- [60 s scores](Portable/Bundled_Runs/By_Duration/60s/Summary.csv) cover both inspections. The source has no separate 60 s Metrics.csv.
- [100 s scores](Portable/Bundled_Runs/By_Duration/100s/Summary.csv) include 16 full trajectories.
- [Integrity](Portable/Bundled_Runs/By_Duration/Integrity.csv), [provenance](Portable/Bundled_Runs/By_Duration/Provenance.csv) and [consistency](Portable/Bundled_Runs/By_Duration/Consistency.csv) document the selected runs.

The model position and noisy measurements answer different questions. Keep the two RMSE columns separate. The clean perturbed comparison in Table 9, the source of Fig. 9 and the inspection window associated with Table 13 require special attention. The [figure guide](Test_Cases_and_Paper_Figures.pdf) details these differences. Do not pool aborted, repeated or historical runs with the selection.

## Offline verification

From the repository root, run the following commands in PowerShell with a compatible 64-bit Python interpreter. The temporary copy keeps the distributed reports unchanged. Python assertions must be enabled.

```powershell
$records = Join-Path $env:TEMP ("rfly-check-" + [guid]::NewGuid())
Copy-Item -LiteralPath .\Portable\Bundled_Runs -Destination $records -Recurse
python -B .\Portable\Core\process_results.py $records
if ($LASTEXITCODE) { throw "Scoring failed" }
python -B .\Portable\Core\preview.py test $records
if ($LASTEXITCODE) { throw "Replay validation failed" }
Get-FileHash -Algorithm SHA256 .\Portable.zip
Get-Content .\Portable.zip.sha256
```

The scoring command regenerates summary and per-case files in the working copy. Replay validation checks the C++ input for 40 case, controller and window combinations without starting a live test. The expected archive hash appears in [Portable.zip.sha256](Portable.zip.sha256). The [repository manifest](SHA256SUMS.txt) covers the initial snapshot except itself.

## Repository layout

| Directory | Contents |
|---|---|
| [Portable](Portable) | Current launcher, Python interface, plugins, offline packages and recordings. New captures go into New_Runs. |
| [Bench_Batches](Bench_Batches) | Both source batches, including evidence from an interrupted run. |
| [Build_Source](Build_Source) | Display DLL and C++ replay sources, standalone build and PowerShell build script. |
| [Version_Archive](Version_Archive) | Earlier 4.9 and 4.10 modules, firmware, generated model files and development scripts. |
| [Panel_Backup](Panel_Backup) | Earlier launcher, panel and environment checker retained separately. |
| [Screenshots](Screenshots) | English panel and historical simulator screenshots with an English reading guide. |
| [Run_Logs](Run_Logs) | Historic timing, verification and launch output. |
| [Validation](Validation) | Test, capture and document-building utilities and English page previews. |

The full tree retains historical logs and later runs. Portable.zip contains only the distributable runtime selection, excluding mutable logs and new captures. Earlier build and capture scripts can rely on external paper data, MATLAB, development paths and WSL. Review [the build notes](Version_Archive/4.10/Source/Build_and_Verification.md) before using them in a separate workspace. The archive alone does not provide those external inputs.

## English edition and provenance

File names, runtime paths, document text, labels, headers and project notes have been localized. The original controller identifiers and machine protocol fields remain stable. Source trace bytes, compiled binaries and numerical observations are retained. The portable archive was rebuilt from the current panel. Device identifiers in text logs are masked. Original application screenshots can contain localized interface text. The short feedback charts use the stored samples and original reference equations.

This collection includes third-party packages, archived firmware, application screenshots and paper illustrations. Respect the applicable notices and permissions. No blanket redistribution license is asserted here. Check new logs and recordings for identifiers before publishing additional runs.
