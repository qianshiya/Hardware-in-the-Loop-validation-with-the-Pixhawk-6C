# Build and verification notes for 4.10

Use the portable panel for routine work. The following is the historical development workflow. Full regeneration requires the external paper, MATLAB data, 4.6 and 3and4 workspaces, FOMCON and the ADRC toolbox. Work on copies to protect previous results.

## Inputs
- paper.py reads Tables 6–11 and 13 from the original TeX and checks the PDF against the 4.6 SHA-256.
- archive410.m processes the six full SimulationOutput MAT files and writes Author_Data/archive.csv. Small MAT extracts are for plotting only.
- diagnose.m checks initial thrust, common noise and structural checksums. single_factor.py tests the outer derivative coefficient on temporary copies.
- supplement.m uses the 4.6 model copies and init.m in MATLAB R2025b to run the sine pair, inspection pair and four climbs. halfstep.m retains a 60 s noisy inspection at half step size.

## Implementation
- prepare410.py copies generated R44circlenoise C files exported by export_models.m. The ARM port uses equivalent scalar operations for eight double-precision vector operations and adds noise selection, RK4 velocity weighting and major-step statistics.
- paper410/engine.c contains the numerical core. protocol.inc defines the protocol. Modes 0–3 encode perturbation in bit 0 and noise in bit 1. The older paper49 and paper47 modules are retained.
- build.sh targets the original WSL RflySim-20.04 and FMU_V6C 1.13.2 environment. Compilation and firmware installation are separate. Routine replay requires neither.
- host.py builds the same numerical core with MinGW and generates host0.csv through host3.csv. plant410.c and rebuild_plant.py implement the four-channel position integrator.
- Runtime/bench.py coordinates branches. menu.py selects the case and display. First-frame recovery concerns Windows startup only.
- metrics.py and plots.py accept a timestamped directory or select the latest one. A missing completion flag or hash mismatch prevents a complete comparison.

## Original release procedure
The original validation tools selected complete records from two batches, checked individual files, generated plots, independent comparisons, HTML and audit records, and created guides from recorded summaries. Word exported the PDF. The original packaging check covered documents, offline links and archives. Keep each additional experiment in a separate timestamped directory. The full historical maintenance workspace is external.
