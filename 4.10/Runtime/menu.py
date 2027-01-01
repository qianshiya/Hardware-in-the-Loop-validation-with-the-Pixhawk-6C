"""Open StartSimulation.cmd and select a case. Only options 0, 1, 2, 3, 4 and 9 access the board."""
from pathlib import Path
import os,sys,subprocess
def main():
    here=Path(__file__).resolve().parent
    print('\n4.10   Circular climb, 100 s / Four controllers')
    print('Bench only. Remove propellers, isolate motor power, use USB only and keep disarmed. Close QGC and CopterSim.')
    print('  0   Check Pixhawk 6C, firmware and RflySim')
    print('  1   nominal, clean      Figure 8a')
    print('  2   50% perturbation, clean  Figure 8b')
    print('  3   nominal, noisy      Figure 9 Top row')
    print('  4   50% perturbation, noisy  Figure 9 Bottom row')
    print('  9   Run all four cases, total 16 trajectories')
    print('  5   Verify and plot the latest results offline')
    print('  q   Exit')
    key=sys.argv[1] if len(sys.argv)>1 else input('Enter a case number: ').strip()
    if key.lower()=='q':return 0
    def launch(script,*args):
        subprocess.run([sys.executable,'-X','utf8','-u',str(here/script),*args],check=True)
    if key=='5':
        launch('plots.py');return 0
    if key not in ['0','1','2','3','4','9']:raise ValueError('Select 0 to 5, 9 or q')
    from bench import Board,toolchain,CTRL
    root=toolchain(os.environ.get("RFROOT"))
    for p in [root/'CopterSim/CopterSim.exe',root/'RflySim3D/RflySim3D/Binaries/Win64/RflySim3D.exe',here/'Paper410BenchPlant.dll']:
        if not p.is_file():raise FileNotFoundError(p)
    if key=='0':
        b=Board()
        try:
            b.command('',rb'nsh> ',5)
            print(b.command('paper410 status',rb'P410STATUS v1',5))
            print(b.port,root,'Bench and software verified. ')
        finally:b.close()
        return 0
    print('Which controller should be displayed? Each case records all four controllers.')
    for i,name in enumerate(CTRL):print(i,name)
    show=sys.argv[2] if len(sys.argv)>2 else input('Display index [0]: ').strip() or '0'
    launch('bench.py','all' if key=='9' else str(int(key)-1),'--show',show)
    launch('plots.py')
    return 0
if __name__=='__main__':
    try:sys.exit(main())
    except KeyboardInterrupt:print('Stop requested. Keep the partial record for diagnosis.');sys.exit(130)
    except Exception as exc:print('Run failed.',exc);sys.exit(1)