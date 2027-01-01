"""Verify segment integrals, platform feedback and file hashes for the eight cases using the standard library."""
from pathlib import Path
import csv
import hashlib
import json
import math
import sys

ROOT=Path(__file__).resolve().parents[1]
SCENES=["sin","sin_noise","circle","circle50","circleNoise","circleNoise50","mission","missionNoise"]
# Table6to11and Table13. Inspection_NoisyFigure only in the Chinese paper, Blank means unreported. 
PUBLISHED=[.030794,.26299,.15743,.15732,.30324,.30343,.0799,None]
ARCHIVE=[.030793956337009407,.26299343253971824,.15741269588351225,.15731004064940213,
         .3032352919142143,.30342219861126557,.08619309928363479,.27175501767419213]

def digest(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()

def check(folder):
    meta=json.loads((folder/"result.json").read_text(encoding="utf8"))
    code=folder.name
    idx=SCENES.index(code)
    seconds=60 if idx>=6 else 12
    assert meta["case"]==code and meta["complete"] and meta["port"]!="PC test only"
    assert meta["plant_sha256"]==digest(ROOT/"Runtime/Paper49BenchPlant.dll")
    trace=folder/"trace.csv"
    assert meta["trace_sha256"]==digest(trace)
    with trace.open(newline="") as f:
        rows=[{k:float(v) for k,v in row.items()} for row in csv.DictReader(f)]
    assert len(rows)==seconds*20==meta["blocks"]
    xyz=[0.,0.,0.]
    gap=0.
    for j,row in enumerate(rows):
        assert all(math.isfinite(x) for x in row.values())
        assert row["sequence"]==j and row["case_id"]==idx and row["compute_us"]>0
        assert abs(row["time_s"]-(j+1)/20)<1e-9
        assert row["count"]==(j+1)*500+int(j==len(rows)-1)
        for axis,k in enumerate("xyz"):
            xyz[axis]+=.05*row["v"+k+"_mean"]
            assert abs(xyz[axis]-row[k])<1e-9
            gap=max(gap,abs(row[k]-row["board_"+k]))
        assert row["interval_ise"]>=0 and row["measured_without_noise_ise"]>=0
    assert gap<1e-7
    def rms(k):
        return math.sqrt(math.fsum(row[k] for row in rows)/seconds)
    rmse=rms("interval_ise")
    truth=rms("measured_without_noise_ise")
    moment=rms("interval_torque_sq")
    for k,value in [("rmse_m",rmse),("true_position_rmse_m",truth),("torque_rms_Nm",moment)]:
        assert math.isclose(meta[k],value,rel_tol=1e-11)
    original=PUBLISHED[idx]
    archived=ARCHIVE[idx]
    return dict(case=code,condition=meta["title"],sim_seconds=seconds,wall_time_s=meta["wall_s"],
                paper_table_m=original,author_same_window_m=archived,board_RMSE_m=rmse,
                minus_paper_mm=(rmse-original)*1000 if original is not None else None,
                minus_archive_mm=(rmse-archived)*1000,model_RMSE_m=truth,moment_command_RMS_Nm=moment,
                peak_m=max(v["peak_error"] for v in rows),frames=len(rows),samples=int(rows[-1]["count"]),
                max_axis_integration_error_m=gap,retry_count=sum(int(v["retries"]) for v in rows),
                board_seconds=meta["board_compute_s"],port=meta["port"],SHA256=meta["trace_sha256"])

def main():
    if not __debug__:
        raise RuntimeError("Verification requires Python assertions, Remove -O option")
    record=Path(sys.argv[1]) if len(sys.argv)>1 else sorted((ROOT/"measured").glob("20*"))[-1]
    stats=[]
    for code in SCENES:
        folder=record/code
        if folder.is_dir():
            row=check(folder)
            print(row["condition"],"RMSE(m)",row["board_RMSE_m"],"frames",row["frames"])
            stats.append(row)
    if not stats:
        raise FileNotFoundError("No measurements found")
    with (record/"Bench_Comparison.csv").open("w",newline="",encoding="utf-8-sig") as f:
        writer=csv.DictWriter(f,fieldnames=list(stats[0]))
        writer.writeheader()
        writer.writerows(stats)
    print(f"Checks passed {len(stats)} cases. ",record)

if __name__=="__main__":
    main()
