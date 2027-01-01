/* Four independent, simulation-only controller and plant pairs. */
#include "engine.h"
#include "model/R44circlenoise.h"
#include <math.h>
#include <string.h>
#define X R44circlenoise_X
#define M R44circlenoise_M
#define Y R44circlenoise_Y
#define IDX(s) (offsetof(X_R44circlenoise_T,s)/sizeof(real_T))
const size_t axes410[12]={IDX(Integrator7_CSTATE),IDX(Integrator9_CSTATE),IDX(Integrator11_CSTATE),
IDX(Integrator7_CSTATE_d),IDX(Integrator9_CSTATE_f),IDX(Integrator11_CSTATE_f),
IDX(Integrator7_CSTATE_k),IDX(Integrator9_CSTATE_a2),IDX(Integrator11_CSTATE_e),
IDX(Integrator7_CSTATE_h),IDX(Integrator9_CSTATE_a),IDX(Integrator11_CSTATE_a)};
static const size_t angles[12]={IDX(IntegratorLimited2_CSTATE),IDX(IntegratorLimited1_CSTATE),IDX(IntegratorLimited_CSTATE),
IDX(IntegratorLimited2_CSTATE_j),IDX(IntegratorLimited1_CSTATE_i),IDX(IntegratorLimited_CSTATE_a),
IDX(IntegratorLimited2_CSTATE_m),IDX(IntegratorLimited1_CSTATE_m),IDX(IntegratorLimited_CSTATE_h),
IDX(IntegratorLimited2_CSTATE_b),IDX(IntegratorLimited1_CSTATE_j),IDX(IntegratorLimited_CSTATE_o)};
int mode410;
double vel410[12];
static int count;
static double *record;
#define CLEAR(a) memset(&(a),0,sizeof(a))
void reset410(int mode){
    mode410=mode;
    CLEAR(X);CLEAR(Y);CLEAR(R44circlenoise_B);CLEAR(R44circlenoise_XDis);
    CLEAR(R44circlenoise_DW);CLEAR(*M);
    plantScale44=(mode&1)?.5:0.;
    R44circlenoise_initialize();count=0;
}
void observe410(void){
    const double *pos[4]={Y.LogOmega,Y.LogOmega_PID,Y.LogOmega_ADRC,Y.LogOmega_SMC};
    const double *u[4]={Y.LogU,Y.LogU_PID,Y.LogU_ADRC,Y.LogU_SMC};
    const double t=M->Timing.t[0],ref[3]={sin(.4*t),cos(.4*t),.1*t};
    const double *states=(const double *)&X;
    for(int k=0;k<4;k++){
        double *p=record+18*k;
        double e2=0,q2=0;
        for(int j=0;j<3;j++){
            const double e=pos[k][j]-ref[j],q=states[axes410[3*k+j]]-ref[j];
            e2+=e*e;q2+=q*q;
        }
        double norm=sqrt(e2);
        if(count==1000000){p[16]=norm;p[17]=q2;continue;}
        if(count%1000==0){p[13]=norm;p[14]=q2;}
        p[9]+=u[k][0]/1000.;
        p[10]+=e2;p[11]+=norm;
        if(p[12]<norm)p[12]=norm;
        p[15]+=q2;
    }
    count++;
}
int step410(int seq,const double input[12],double out[72]){
    if(seq<0 || seq>=1000 || count!=seq*1000)return -1;
    double *state=(double *)&X;
    for(int j=0;j<12;j++){
        if(!isfinite(input[j])||fabs(input[j])>200)return -2;
        state[axes410[j]]=input[j];
    }
    record=out;memset(record,0,72*sizeof(double));CLEAR(vel410);
    for(int i=0;i<1000;i++)R44circlenoise_step();
    for(int j=0;j<12;j++){
        double *p=record+18*(j/3)+j%3;
        p[0]=vel410[j]/1000.;p[3]=state[axes410[j]];p[6]=state[angles[j]];
    }
    if(seq==999)R44circlenoise_step();
    if(count!=(seq+1)*1000+(seq==999))return -3;
    for(int j=0;j<72;j++)if(!isfinite(record[j]))return -4;
    return 0;
}