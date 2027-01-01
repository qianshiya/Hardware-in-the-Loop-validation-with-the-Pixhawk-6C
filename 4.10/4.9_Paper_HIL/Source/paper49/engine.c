/* Software-only simulation in a disarmed HITL session. SI units. */
#include "engine.h"
#include "model/Bench49.h"
#include <math.h>
#include <string.h>
int scenario49;
double velocity49[3];
static double sq_error, sq_true, sum_force[4], peak, sq_moment;
static unsigned count;
static double sample_weight;

void reset49(int id)
{
    scenario49=id;
    memset(&Bench49_X,0,sizeof(Bench49_X));
    memset(&Bench49_B,0,sizeof(Bench49_B));
    memset(&Bench49_DW,0,sizeof(Bench49_DW));
    memset(&Bench49_Y,0,sizeof(Bench49_Y));
    memset(&Bench49_XDis,0,sizeof(Bench49_XDis));
    memset(Bench49_M,0,sizeof(*Bench49_M));
    dist49=id<2 ? 1.0 : 0.0;
    noise49=(id==1 || id==4 || id==5 || id==7) ? 1.0 : 0.0;
    plantScale44=(id==3 || id==5) ? 0.5 : 0.0;
    power_mu=id<2 ? 6.0 : 5.0;
    Bench49_initialize();
    count=0;
}

void observe49(void)
{
    double e2=0, t2=0;
    for (int axis=0;axis<3;axis++) {
        const double e=Bench49_B.e[axis];
        const double truth=e-Bench49_B.noise49_scale;
        e2+=e*e;
        t2+=truth*truth;
    }
    const double w=count==0 ? 0.5 : sample_weight;
    sq_error+=w*e2;
    sq_true+=w*t2;
    if (e2>peak) peak=e2;
    for(int k=0;k<4;k++){
        double u=Bench49_Y.LogU[k];
        if (k) sq_moment+=w*u*u;
        if (sample_weight==1.0) sum_force[k]+=u;
    }
    count++;
}

int advance49(int sequence,const double position[3],double reply[20])
{
    if (sequence<0 || sequence>=(scenario49>=6 ? 1200 : 240) || count!=(unsigned)sequence*500U) return -1;
    for(int i=0;i<3;i++) if(!isfinite(position[i]) || fabs(position[i])>200) return -2;
    Bench49_X.Integrator7_CSTATE=position[0];
    Bench49_X.Integrator9_CSTATE=position[1];
    Bench49_X.Integrator11_CSTATE=position[2];
    memset(sum_force,0,sizeof(sum_force));
    memset(velocity49,0,sizeof(velocity49));
    sq_error=sq_true=sq_moment=peak=0;
    sample_weight=1.0;
    for(int j=0;j<500;j++) Bench49_step();
    for(int i=0;i<3;i++) reply[i]=velocity49[i]/500.0;
    reply[3]=Bench49_X.IntegratorLimited2_CSTATE;
    reply[4]=Bench49_X.IntegratorLimited1_CSTATE;
    reply[5]=Bench49_X.IntegratorLimited_CSTATE;
    for(int i=0;i<4;i++) reply[i+6]=sum_force[i]/500.0;
    reply[10]=Bench49_X.Integrator7_CSTATE;
    reply[11]=Bench49_X.Integrator9_CSTATE;
    reply[12]=Bench49_X.Integrator11_CSTATE;
    reply[13]=Bench49_B.noise49_scale;
    if (sequence+1==(scenario49>=6 ? 1200 : 240)) {
        /* Only the final major-step observation has half weight. */
        sample_weight=0.5;
        Bench49_step();
    }
    reply[14]=sq_error*0.0001;
    reply[15]=sq_true*0.0001;
    reply[16]=sqrt(peak);
    reply[17]=sq_moment*0.0001;
    reply[18]=count;
    reply[19]=scenario49;
    for(int i=0;i<20;i++) if(!isfinite(reply[i])) return -3;
    return 0;
}
