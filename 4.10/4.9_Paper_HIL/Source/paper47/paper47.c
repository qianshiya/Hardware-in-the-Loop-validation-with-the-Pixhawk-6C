/* RflySim bench command. The four generalized forces are returned on the
 * console only. No actuator topic, mixer, PWM output, arm or mode command. */
#include <px4_platform_common/px4_config.h>
#include <drivers/drv_hrt.h>
#include <parameters/param.h>
#include <uORB/uORB.h>
#include <uORB/topics/vehicle_status.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "model/cpp_code.h"

__EXPORT int paper47_main(int argc, char *argv[]);
static unsigned next_sequence;
static int initialized;
static float last_commands[10][4];
static unsigned last_elapsed;
static double control_sum[4];

/* One observation at each original 0.1 ms major step. */
void paper47_capture(const double *u);
void paper47_capture(const double *u)
{
    for (int i=0;i<4;i++) control_sum[i]+=u[i];
}

static int bench_ok(void)
{
    int hil=0, airframe=0;
    struct vehicle_status_s status;
    int sub=orb_subscribe(ORB_ID(vehicle_status));
    if(sub<0) return 0;
    int ok=orb_copy(ORB_ID(vehicle_status),sub,&status)==0;
    orb_unsubscribe(sub);
    return ok && hrt_elapsed_time(&status.timestamp)<3000000 &&
        status.arming_state!=VEHICLE_STATUS_ARMING_STATE_ARMED &&
        status.hil_state==VEHICLE_STATUS_HIL_STATE_ON &&
        param_get(param_find("SYS_HITL"),&hil)==0 && hil==1 &&
        param_get(param_find("SYS_AUTOSTART"),&airframe)==0 && airframe==1001;
}

static int unhex(char c)
{
    if(c>='0' && c<='9') return c-'0';
    if(c>='a' && c<='f') return c-'a'+10;
    return -1;
}

static void report(unsigned seq)
{
    for (int j=0;j<10;j++) {
        char hex[33];
        const unsigned char *data=(const unsigned char *)last_commands[j];
        const char alphabet[]="0123456789abcdef";
        for(int k=0;k<16;k++){hex[2*k]=alphabet[data[k]>>4]; hex[2*k+1]=alphabet[data[k]&15];}
        hex[32]=0;
        printf("P47U %u %d %s\n",seq,j,hex);
    }
    printf("P47DONE %u %u\n",seq,last_elapsed);
}

int paper47_main(int argc, char *argv[])
{
    if(!bench_ok()){initialized=0;puts("P47ERR require unarmed HIL 1001");return 1;}
    if(argc==2 && !strcmp(argv[1],"init")){
        memset(&cpp_code_X,0,sizeof(cpp_code_X));memset(&cpp_code_B,0,sizeof(cpp_code_B));
        memset(cpp_code_M,0,sizeof(*cpp_code_M));cpp_code_initialize();
        initialized=1;next_sequence=0;puts("P47READY circle-v1");return 0;
    }
    if(argc!=4 || strcmp(argv[1],"s") || !initialized || strlen(argv[3])!=96){puts("P47ERR input");return 1;}
    unsigned n=(unsigned)strtoul(argv[2],NULL,10);
    if(next_sequence && n==next_sequence-1){report(n);return 0;}
    if(n!=next_sequence || n>=2000){puts("P47ERR sequence");return 1;}
    float state[12];
    for(int k=0;k<48;k++){
        int hi=unhex(argv[3][2*k]),lo=unhex(argv[3][2*k+1]);
        if(hi<0 || lo<0){puts("P47ERR hex");return 1;}
        ((uint8_t *)state)[k]=(uint8_t)(hi*16+lo);
    }
    for(int i=0;i<12;i++){if(!isfinite(state[i]) || fabsf(state[i])>1000){puts("P47ERR state");return 1;}}
    /* State at the communication boundary is authoritative on the PC. */
    double *slots[12]={&cpp_code_X.Integrator7_CSTATE,&cpp_code_X.Integrator9_CSTATE,&cpp_code_X.Integrator11_CSTATE,
        &cpp_code_X.Integrator6_CSTATE,&cpp_code_X.Integrator8_CSTATE,&cpp_code_X.Integrator10_CSTATE,
        &cpp_code_X.IntegratorLimited2_CSTATE,&cpp_code_X.IntegratorLimited1_CSTATE,&cpp_code_X.IntegratorLimited_CSTATE,
        &cpp_code_X.Integrator6_CSTATE_p,&cpp_code_X.Integrator8_CSTATE_e,&cpp_code_X.Integrator10_CSTATE_e};
    for(int i=0;i<12;i++) *slots[i]=state[i];
    uint64_t start=hrt_absolute_time();
    for(int j=0;j<10;j++){
        memset(control_sum,0,sizeof(control_sum));
        for(int k=0;k<50;k++) cpp_code_step();
        for(int k=0;k<4;k++){
            last_commands[j][k]=(float)(control_sum[k]/50);
            if(!isfinite(last_commands[j][k])){initialized=0;puts("P47ERR numeric");return 1;}
        }
    }
    last_elapsed=(unsigned)(hrt_absolute_time()-start);
    next_sequence++;
    report(n);return 0;
}
