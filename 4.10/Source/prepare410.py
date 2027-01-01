"""Port generated Simulink code for four controllers. Adapt SIMD, noise selection and sampling only."""
from pathlib import Path
import shutil
src=Path(__file__).resolve().parent
d=src/"paper410"
g=src.parent.parent/"4.6/04_Model_and_Source/generated/R44circlenoise"
for f in g.iterdir():
    if f.suffix in (".c",".h") and f.name!="ert_main.c":
        shutil.copy2(f,d/"model"/f.name)
p=d/"model/R44circlenoise.c"
s=p.read_text(encoding="latin1")
def edit(old,new):
    global s
    assert s.count(old)==1,old
    s=s.replace(old,new)
edit('#include <emmintrin.h>', '''#include "../engine.h"
typedef struct { double x,y; } __m128d;
static inline __m128d _mm_set1_pd(double a){return (__m128d){a,a};}
static inline __m128d _mm_set_pd(double a,double b){return (__m128d){b,a};}
static inline __m128d _mm_loadu_pd(const double *a){return (__m128d){a[0],a[1]};}
static inline void _mm_storeu_pd(double *a,__m128d b){a[0]=b.x;a[1]=b.y;}
''' + ''.join('static inline __m128d _mm_'+name+'_pd(__m128d a,__m128d b){return (__m128d){a.x'+op+'b.x,a.y'+op+'b.y};}\n' for name,op in zip(['add','sub','mul','div'],'+-*/')))
edit('0.1414213562373095 * R44circlenoise_DW.NextOutput;', '(mode410&2) ? 0.1414213562373095 * R44circlenoise_DW.NextOutput : 0.0;')
edit('    rt_ertODEUpdateContinuousStates(&R44circlenoise_M->solverInfo);','    observe410();\n    rt_ertODEUpdateContinuousStates(&R44circlenoise_M->solverInfo);')
edit('  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);','''  for (int axis=0;axis<12;axis++){
    size_t i410=axes410[axis];
    vel410[axis]+=(f0[i410]+2*f1[i410]+2*f2[i410]+f3[i410])/6.0;
  }
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);''')
p.write_text(s,encoding='latin1')
cm=(src/'paper49/CMakeLists.txt').read_text().replace('paper49','paper410').replace('Bench49','R44circlenoise').replace('p49_','p410_').replace('14800','20000').replace('-Wno-error','-Wno-error -fno-strict-aliasing -Drt_urand_Upu32_Yd_f_pw_snf=p410_urand -Drt_nrand_Upu32_Yd_f_pw_snf=p410_nrand -DplantScale44=scale410 -Dc_Theta_2=theta410')
(d/'CMakeLists.txt').write_text(cm)
orig=(src/'paper49/paper49.c').read_text()
prefix=orig[orig.index('#include'):orig.index('static int sequence49')]
prefix+=orig[orig.index('static int bench_ok'):orig.index('static int fail49')]
(d/'paper410.c').write_text(prefix.replace('paper49','paper410').replace('digit49','digit410')+(src/'protocol.inc').read_text())