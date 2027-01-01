"""Plot feedback positions and local RMSE from segment integrals without smoothing."""
from pathlib import Path
import sys,csv,math
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.lines import Line2D
from reference import reference
from verify_bench import SCENES,check
ROOT=Path(__file__).resolve().parents[1]
BLUE="#005387";ORANGE="#AA4800";INK="#142B40"
plt.rcParams.update({"font.sans-serif":["Microsoft YaHei","SimHei","DejaVu Sans"],"axes.unicode_minus":False,
                     "axes.spines.top":False,"axes.spines.right":False,"axes.labelcolor":INK,"font.size":11})
def chart(folder):
    info=check(folder)
    code=folder.name
    with (folder/"trace.csv").open() as f:
        rows=list(csv.DictReader(f))
    def vec(key):
        return np.array([float(r[key]) for r in rows])
    t=vec("time_s")
    q=np.column_stack([vec(k) for k in "xyz"])
    typ="sin" if code.startswith("sin") else "circle" if code.startswith("circle") else "inspection"
    ref=reference(t,typ)
    loc=np.sqrt(vec("interval_ise")/.05)
    loc_clean=np.sqrt(vec("measured_without_noise_ise")/.05)
    assert math.isclose(math.sqrt(np.mean(loc**2)),info["board_RMSE_m"],rel_tol=1e-10)
    # Save time comparison separately, Inspect in Excel for review. first record 0.05 sendpoint. 
    with (folder/"Per_frame.csv").open("w",newline="",encoding="utf-8-sig") as f:
        w=csv.writer(f)
        w.writerow(["instant_s","referenceX_m","referenceY_m","referenceZ_m","feedbackX_m","feedbackY_m","feedbackZ_m","endpoint_distance_m","segment_measuredRMSE_m","segment_model_positionRMSE_m"])
        for j in range(len(t)):
            w.writerow([t[j],*ref[j],*q[j],np.linalg.norm(q[j]-ref[j]),loc[j],loc_clean[j]])
    fig,axes=plt.subplots(2,2,figsize=(10.7,5.6),layout=None)
    fig.subplots_adjust(top=.77,bottom=.12,left=.08,right=.98,hspace=.40,wspace=.20)
    fig.text(.035,.924,info["condition"]+"   /   "+str(info["sim_seconds"])+" s",fontsize=17,weight="bold",color=INK)
    fig.text(.97,.928,f'full_measurement RMSE   {info["board_RMSE_m"]:.6f} m',ha="right",fontsize=14,color=INK)
    for i,ax in enumerate(axes.flat):
        if i<3:
            ax.plot(t,ref[:,i],color=BLUE,lw=2.5)
            ax.plot(t,q[:,i],color=ORANGE,lw=1.8,ls="--",marker="o",mfc="white",ms=4,markevery=len(t)//14)
            ax.set_ylabel("XYZ"[i]+" position (m)")
        else:
            if code in ("sin_noise","circleNoise","circleNoise50","missionNoise"):
                ax.plot(t,loc,color=BLUE,lw=1.3,label="observation")
                ax.plot(t,loc_clean,color=ORANGE,ls="--",lw=1.3,label="model_position")
            else:
                ax.plot(t,loc,color=INK,lw=1.5,label="measurement matches position")
            ax.legend(frameon=False,ncol=2,fontsize=9,loc="upper right")
            ax.set_ylabel("Segment RMSE (m)")
            ax.set_ylim(bottom=0,top=1.21*max(loc.max(),loc_clean.max()))
        ax.set_xlim(0,info["sim_seconds"])
        ax.set_xlabel("Simulation time (s)",labelpad=1)
        ax.grid(True,color="#D7E1EA",lw=.6)
        ax.tick_params(labelsize=9)
    fig.legend(handles=[Line2D([],[],color=BLUE,lw=2.5,label="Position / Paper reference"),
                        Line2D([],[],color=ORANGE,lw=1.8,ls="--",marker="o",mfc="white",label="CopterSim feedback")],
               loc="upper left",bbox_to_anchor=(.055,.907),frameon=False,ncol=2)
    fig.savefig(folder/"comparison.png",dpi=180)
    plt.close(fig)
    print(code,info["board_RMSE_m"])
if __name__=="__main__":
    record=Path(sys.argv[1]) if len(sys.argv)>1 else sorted((ROOT/"measured").glob("20*"))[-1]
    for code in SCENES:
        if (record/code/"result.json").is_file():
            chart(record/code)