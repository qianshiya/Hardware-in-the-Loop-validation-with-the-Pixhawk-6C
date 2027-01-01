# Reading the screenshots

[Panel](Trajectory_Tracking_Panel_EN.png) shows the English launcher. The series selects the simulation duration. The case sets the reference and disturbance. The controller selector changes the displayed branch. Replay reads recorded states.

## Historical application views

The original simulator pixels are retained as evidence. Some CopterSim and operating-system controls appear in the language of the test machine.

- **49** identifies a single-controller run. **410** identifies a four-branch circular run.
- **sin** is the sinusoidal reference. **circle** is a nominal climbing circle. **circleNoise50** adds measurement noise and the 50% perturbation setting. **mission** and **missionNoise** are the clean and noisy inspections.
- A time in a filename indicates the capture checkpoint in simulation seconds. The interpolated display can lag behind the controller.
- In [CopterSim](49_mission_23.0s_CopterSim.png) the model selector identifies the StudyView plugin. The start and stop controls manage the simulator. The lower right area shows position and attitude. The interface uses a down-positive vertical axis. The PWM and sensor counts are separate from the USB block count.
- In [RflySim3D](49_mission_23.0s_RflySim3D.png) the vehicle and terrain illustrate the turn. The rotors are animated using estimated thrust. Read numerical results from the traces.
- **Corrected_Early** and **Corrected_Late** document the scene clearance adjustment. It affects display height only.

For the test matrix and the original paper figures, see the [case guide](../Test_Cases_and_Paper_Figures.pdf).
