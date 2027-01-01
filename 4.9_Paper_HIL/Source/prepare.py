"""Preserve generated sources. Add reference selection, per-step observations and velocity integration."""
from pathlib import Path
import shutil

src=Path(__file__).resolve().parent
dest=src/"paper49/model"
for file in (src/"Generated_Source").iterdir():
    if file.suffix in [".c",".h"] and file.name!="ert_main.c":
        shutil.copy2(file,dest/file.name)
path=dest/"Bench49.c"
s=path.read_text(encoding="latin1")
def insert(at, fragment):
    global s
    assert s.count(at)==1, at
    s=s.replace(at,fragment+"\n"+at)
insert('#include "Bench49.h"', '#include "../engine.h"')
# Original sine feedforward -0.16*sin(4*t), preserved unchanged, position reference sin(0.4*t). 
insert("  if (rtmIsMajorTimeStep(Bench49_M) &&\n      Bench49_M->Timing.TaskCounters.TID[2] == 0) {\n    /* Gain:", """
  if (scenario49 < 6) {
    const double time = Bench49_M->Timing.t[0];
    const double sn = sin(0.4*time), cs = cos(0.4*time);
    rtb_x_hope_idx_0 = sn;
    rtb_dx_hope_idx_0 = 0.4*cs;
    if (scenario49 < 2) {
      rtb_x_hope_idx_1 = sn;
      rtb_x_hope_idx_2 = sn;
      rtb_dx_hope_idx_1 = rtb_dx_hope_idx_0;
      rtb_dx_hope_idx_2 = rtb_dx_hope_idx_0;
      rtb_ddx_hope_idx_0 = -0.16*sin(4.0*time);
      rtb_ddx_hope_idx_1 = rtb_ddx_hope_idx_0;
      rtb_ddx_hope_idx_2 = rtb_ddx_hope_idx_0;
    } else {
      rtb_x_hope_idx_1 = cs;
      rtb_x_hope_idx_2 = 0.1*time;
      rtb_dx_hope_idx_1 = -0.4*sn;
      rtb_dx_hope_idx_2 = 0.1;
      rtb_ddx_hope_idx_0 = -0.16000000000000003*sn;
      rtb_ddx_hope_idx_1 = -0.16000000000000003*cs;
      rtb_ddx_hope_idx_2 = 0;
    }
  }""")
insert("    rt_ertODEUpdateContinuousStates(&Bench49_M->solverInfo);","    observe49();")
insert("  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);", """
  /* Weighted velocities for the external position integrator. */
  const size_t axes[3] = {
      offsetof(X_Bench49_T,Integrator7_CSTATE)/sizeof(real_T),
      offsetof(X_Bench49_T,Integrator9_CSTATE)/sizeof(real_T),
      offsetof(X_Bench49_T,Integrator11_CSTATE)/sizeof(real_T)};
  for (int axis=0;axis<3;axis++){
      size_t idx=axes[axis];
      velocity49[axis]+=(f0[idx]+2*f1[idx]+2*f2[idx]+f3[idx])/6.0;
  }""")
path.write_text(s,encoding="latin1")
