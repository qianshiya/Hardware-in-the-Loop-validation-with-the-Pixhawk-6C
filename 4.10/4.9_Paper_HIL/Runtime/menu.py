"""Portable menu. Select a number to run one case."""
from pathlib import Path
import os
import subprocess
import sys
import importlib.util

def menu():
    here=Path(__file__).resolve().parent
    # Python38 Possible junction to another location, Keep launcher toolchain root. 
    packages=["serial","pymavlink"]
    missing=[name for name in packages if importlib.util.find_spec(name) is None]
    if missing:
        raise RuntimeError("RflySim Python Missing "+", ".join(missing)+". Run InstallDependencies.cmd in this folder first.")
    from run import CASES,TITLES,Board,toolchain
    root=toolchain(os.environ.get("RFROOT"))
    print("\nPixhawk 6C  Original parameters  |  Bench only")
    print("USB power only. Remove propellers and disconnect motor power. Close QGC and CopterSim.")
    print("Simulation only. Keep disarmed. Press Ctrl+C to stop.")
    for idx,name in enumerate(TITLES,1):
        print(f"  {idx}   {name:<13}  {12 if idx<=6 else 60:2} s")
    print("  9   Run all eight cases in order")
    print("  0   Check connection and onboard module")
    print("  q   Exit\n")
    if len(sys.argv)>1:
        choice=sys.argv[1]
    else:
        choice=input("Type a number and press Enter: ").strip()
    if choice.lower()=="q":
        return 0
    if choice not in [str(j) for j in range(10)]:
        raise ValueError("Choose 0 to 9 one number")
    if choice=="0":
        board=Board()
        try:
            board.command("",rb"nsh> ",5)
            status=board.command("paper49 status",rb"P49STATUS bench-v1",5)
            print(board.port,"Quadrotor HITL disarmed. Onboard module detected.")
            print(status.strip())
            print("RflySim",root)
            for item in ("CopterSim/CopterSim.exe","RflySim3D/RflySim3D/Binaries/Win64/RflySim3D.exe"):
                if not (root/item).is_file():
                    raise FileNotFoundError(root/item)
            print("Simulator and serial checks passed.")
        finally:
            board.close()
        return 0
    case="all" if choice=="9" else CASES[int(choice)-1]
    return subprocess.call([sys.executable,"-X","utf8","-u",str(here/"run.py"),case,"--rfly",str(root)])

if __name__=="__main__":
    try:
        sys.exit(menu())
    except KeyboardInterrupt:
        print("Stop requested. ")
        sys.exit(130)
    except Exception as exc:
        print("Start failed. ",exc)
        sys.exit(1)
