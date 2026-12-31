"""Add display interpolation without changing the feedback bus or position integration."""
from pathlib import Path
import sys,subprocess,os
where=Path(__file__).resolve().parent
cc=Path(sys.argv[1]).resolve()
for ver,wall,step in [('49',.20,.05),('410',1.,.1)]:
 src=(where/('plant'+ver+'.c')).read_text(encoding='utf8')
 prefix=r'''
/* Keep a separate display clock. y, xyz, seq and shared memory retain segment values. 
 * Interpolate only DlloutVehileInfo60d on the local display copy.  */
static double oldView[11], newView[11], began, span;
static double clock_s(void){
    LARGE_INTEGER f,n;QueryPerformanceFrequency(&f);QueryPerformanceCounter(&n);
    return (double)n.QuadPart/(double)f.QuadPart;
}
static double clamp(double x,double lo,double hi){return x<lo?lo:(x>hi?hi:x);}
static void drawAt(double t, double *v){
    double u=span>0?clamp((t-began)/span,0,1):1;
    for(int j=0;j<11;j++){
        double d=newView[j]-oldView[j];
        if(j>=6&&j<9)d=remainder(d,6.283185307179586);
        v[j]=oldView[j]+u*d;
    }
}
static void snapshot(void){
    double now=clock_s();
    if(seq==1){
        memset(oldView,0,sizeof oldView);oldView[9]=rpm;
        span=WALL;
    }else{
        drawAt(now,oldView);
        span=0.65*span+0.35*clamp(now-began,0.65*WALL,1.5*WALL);
    }
    for(int i=0;i<9;i++)newView[i]=y[i];
    newView[9]=rpm; newView[10]=seq*STEP;
    began=now;
}
'''.replace('WALL',str(wall)).replace('STEP',str(step))
 src=src.replace('static LONG seq;','static LONG seq;\n'+prefix).replace('seq=0;rpm=0;', 'seq=0;began=span=0;memset(newView,0,sizeof newView);memset(oldView,0,sizeof oldView);rpm=0;')
 src=src.replace('seq=req;','seq=req;\n    snapshot();')
 i=src.index('    memset(o,0,(n<60?')
 j=src.index('API void DllOutCopterData')
 import re
 view=src[i:j].replace('y[','v[').replace('=rpm;', '=v[9];')
 view=re.sub(r'o\[2\]=seq\*\.0?([15]);','o[2]=v[10];',view)
 assert 'o[2]=v[10];' in view
 src=src[:i]+'    double v[11]; drawAt(clock_s(),v);\n'+view+src[j:]
 src=src.replace('for(int k=0;k<4;k++)o[16+k]=v[9]; memcpy','for(int k=0;k<4;k++){o[16+k]=v[9];} memcpy')
 out=where/('StudyView'+ver+'.c')
 out.write_text(src,encoding='utf8')
 subprocess.run([str(cc),'-Wall','-Wextra','-Werror','-O2','-std=c11','-ffp-contract=off','-fno-fast-math','-shared','-static-libgcc',out.name,'-o',str(where.parent/'Portable/Core'/('StudyView'+ver+'.dll'))],cwd=where,env=dict(os.environ,PATH=str(cc.parent)+os.pathsep+os.environ['PATH']),check=True)
 print('built',out.name)