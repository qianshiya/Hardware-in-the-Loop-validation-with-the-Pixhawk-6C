4.9 | Eight single-controller bench simulations

This archive describes the original 4.9 workflow. Use Portable for the current interface. The complete original workspace and its standalone documentation are external.
Use a disarmed 6C with paper49 and its SD card. Remove propellers, disconnect motor power and use USB only. Close QGroundControl, CopterSim and serial clients.
1. In the original workspace open Runtime/StartSimulation.cmd. Enter 0 and check for P49STATUS bench-v1.
2. Start again and enter 3 for circular climb or 9 for the full series.
3. Run Runtime/VerifyAndPlot.cmd. Check the number of accepted cases. Review Bench_Comparison.csv under the latest measurement timestamp and each case's plot and frame comparison.
4. Close the viewer after the demonstration. Ctrl+C stops a console run. Exclude partial records.

Menu
1 / 2    Sine, clean / noisy
3 / 4    Circular climb, nominal / 50% perturbation
5 / 6    Noisy climb, nominal / 50% perturbation
7 / 8    Inspection, clean / noisy
9        All eight in sequence
0        Check connection
q        Quit

The display estimates rotor speed. It does not drive physical motors. Use recorded coordinates to assess height.
Extract the entire Portable.zip on Windows x64. RFROOT must contain CopterSim, RflySim3D and Python38. The old Runtime/InstallDependencies.cmd handles serial packages. Plotting used NumPy 1.26.4 and Matplotlib 3.10.3. For example, use the toolchain Python with -m pip install numpy matplotlib.
Keep the configured board. Stock PX4 overwrites the custom module. The first launch needs write access to CopterSim/external/model and stops on a DLL conflict. Only relocation on the original PC was tested.

The initial eight runs were recorded under 20261213_161103_366329. Compare equal durations first. Sine and circle use 12 s, inspection uses 60 s. The author archive contains an extra 10 s after inspection. These samples were excluded.
The board evaluates FSMC-SCFO and the plant with the original gains. CopterSim integrates and returns position. This non-real-time test did not measure free flight, the full native PX4 sensor-to-actuator path or additional controllers. The portable kit omits firmware, backups and flashing tools. Initial hardware detection and installation were logged in the separate 4.9 development workspace.
