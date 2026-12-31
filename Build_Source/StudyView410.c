/* Shared-memory position integrator inside CopterSim. Coordinates published
 * to the viewer use NED. The display lift never enters board feedback. */
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#define API __declspec(dllexport)
typedef struct {
    volatile LONG request,done;
    double velocity[12],angles[3],thrust,lift;
    double point[12],t;
} Bus49;
static Bus49 *bus;
static HANDLE mapping;
static double xyz[12],y[12],origin[3],gps[3]={40.1540302,116.2593683,50.}, lift, rpm;
static LONG seq;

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
        span=1.0;
    }else{
        drawAt(now,oldView);
        span=0.65*span+0.35*clamp(now-began,0.65*1.0,1.5*1.0);
    }
    for(int i=0;i<9;i++)newView[i]=y[i];
    newView[9]=rpm; newView[10]=seq*0.1;
    began=now;
}

API double DllGetStep0(void){return .001;}
API int DllReInitModel(void){memset(xyz,0,sizeof(xyz));memset(y,0,sizeof(y));seq=0;began=span=0;memset(newView,0,sizeof newView);memset(oldView,0,sizeof oldView);rpm=0;lift=0;return 0;}
API void DllInitGpsPos(const double *p){memcpy(gps,p,sizeof(gps));}
API void DllInitPosAngState(const double *p,const double *a){(void)a;memcpy(origin,p,sizeof(origin));}
API int Dllstep(void){
    if(!bus){
        const char *name=getenv("PAPER410_BUS");
        if(!name)return 0;
        mapping=OpenFileMappingA(FILE_MAP_ALL_ACCESS,FALSE,name);
        if(!mapping)return 0;
        bus=MapViewOfFile(mapping,FILE_MAP_ALL_ACCESS,0,0,sizeof(*bus));
        if(!bus){CloseHandle(mapping);mapping=NULL;return 0;}
    }
    LONG req=InterlockedCompareExchange(&bus->request,0,0);
    if(req!=seq+1)return 0;
    for(int i=0;i<12;i++)xyz[i]+=0.1*bus->velocity[i];
    int k=(int)bus->lift;if(k<0||k>3)return 0;
    for(int i=0;i<3;i++){
        y[i]=xyz[3*k+i];
        y[i+3]=bus->velocity[3*k+i];
        y[i+6]=bus->angles[i];
    }
    lift=0;
    /* Display only. Equal-speed animation based on positive collective. */
    rpm=bus->thrust>0?sqrt(bus->thrust/(4*2.98e-5))*60/(2*3.141592653589793):0;
    seq=req;
    snapshot();
    memcpy(bus->point,xyz,12*sizeof(double));
    bus->t=seq*.1;
    InterlockedExchange(&bus->done,seq);
    return 0;
}

API void DlloutVehileInfo60d(double *o,int n){
    if(n<33)return;
    double v[11]; drawAt(clock_s(),v);
    memset(o,0,(n<60?n:60)*sizeof(double));o[0]=1;o[1]=3;o[2]=v[10];
    o[3]=v[3];o[4]=-v[4];o[5]=-v[5];o[6]=origin[0]+v[0];o[7]=origin[1]-v[1];o[8]=origin[2]-v[2]-lift;
    o[9]=v[6];o[10]=-v[7];o[11]=-v[8];
    double a=o[9]/2,b=o[10]/2,c=o[11]/2;
    o[12]=cos(a)*cos(b)*cos(c)+sin(a)*sin(b)*sin(c);
    o[13]=sin(a)*cos(b)*cos(c)-cos(a)*sin(b)*sin(c);
    o[14]=cos(a)*sin(b)*cos(c)+sin(a)*cos(b)*sin(c);
    o[15]=cos(a)*cos(b)*sin(c)-sin(a)*sin(b)*cos(c);
    for(int k=0;k<4;k++){o[16+k]=v[9];} memcpy(o+30,gps,sizeof(gps));
}
API void DllOutCopterData(double *o){memset(o,0,32*sizeof(double));}
API void DllInputPWMs(const double *p){(void)p;}
API void DllInputSILs(const int *i,const float *v){(void)i;(void)v;}
API void DllInputColls(const float *p){(void)p;}
API void DllTerrainIn15d(const double *p){(void)p;}
API void DllDestroyModel(void){if(bus)UnmapViewOfFile(bus);if(mapping)CloseHandle(mapping);bus=NULL;mapping=NULL;}
API void paper410_request(volatile LONG *slot,LONG n){InterlockedExchange(slot,n);}
