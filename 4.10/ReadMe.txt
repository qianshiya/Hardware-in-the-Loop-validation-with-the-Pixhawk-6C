4.10 | Four-controller circular climbs over 100 s

Original release notes. Some paths describe the full development workspace outside this archive. Use Portable for the current demonstration.

Read the results
The original offline comparison page and guide describe four complete runs merged from two batches under 20261214_182259_Combined. Sixteen controller trajectories produce 32 windowed rows. The paired table compares 12 s with 100 s using current minus comparator. Per-metric results include peak, RMSE, MAE, SteadyMAE, ISE, IAE and integral RMSE.
In trace.csv group by control. Four rows share one exchange. Blue indicates reference or author data and orange dashes indicate feedback or a rerun. Use markers and labels as well as color.

Bench operation
Use the same disarmed 6C with paper410. Remove propellers, isolate motors and connect USB only. Close QGroundControl and CopterSim. Do not run 4.9 and 4.10 concurrently.
1. Open Runtime/StartSimulation.cmd and enter 0. Check P410STATUS v1 and the bench confirmation.
2. Select 1 for nominal, 2 for perturbed, 3 for noisy nominal, 4 for noisy perturbed or 9 for all.
3. Select 0 FSMC-SCFO, 1 PID, 2 ADRC or 3 SMC to display. Every run computes all four.
4. The 12 s statistic is a prefix. A 100 s run took 16 to 18 min, about 67 min for all four.
5. Wait for plots or use VerifyAndPlot.cmd to inspect saved runs offline. For later runs use their own timestamped CSVs and figures.
6. Ctrl+C stops a run. Keep incomplete evidence. A new run creates its own directory.

Transfer
Extract Portable.zip on Windows x64. The test used CopterSim Free 5.0.2, RflySim3D UE4 Free 5.02, custom PX4 1.13.2 and Python 3.12.10. Set PSP_PATH or select the root containing CopterSim, RflySim3D and Python38. The legacy dependency launcher is InstallDependencies.cmd. First use requires write access to CopterSim/external/model. Stock PX4 can overwrite the modules. Portable excludes firmware and flashing utilities. Transfer testing used a second folder on the same PC.

Scope and history
The 6C computes the controller and dynamics and CopterSim integrates position. The visualization does not command motors. No real-time native sensor-to-actuator validation was performed. In 4.10 the sine, inspection and methodology studies were separate host checks. Paper tables cover 12 s. The 100 s comparators came from author MAT data. PID, ADRC and SMC differ under clean 50% perturbation. Two noisy inspection branches diverged in supplementary simulations.
The original workspace contained runtime tools, measurements, author data, supplementary results, plots, sources, checks and board backups. The archive here is a subset.
On Dec 13 the fourth case received no first-frame confirmation. Only a header remained. The accepted case restarted from zero on Dec 14. The original startup recovery reopens CopterSim once only if the first frame is unconfirmed and the prior process has exited. It reuses the first frame. Offline fault injection exercised this condition. A later interruption stops the run and preserves it.
