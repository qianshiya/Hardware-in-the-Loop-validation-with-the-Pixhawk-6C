/* Bench-only cooperative simulation. No actuator publication or arming. */
#include <px4_platform_common/px4_config.h>
#include <drivers/drv_hrt.h>
#include <parameters/param.h>
#include <uORB/uORB.h>
#include <uORB/topics/vehicle_status.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine.h"

__EXPORT int paper49_main(int argc, char *argv[]);
static int sequence49 = -1;
static double last_reply[20];
static double last_input[3];
static unsigned elapsed49;

static int bench_ok(void)
{
    int hil=0,airframe=0;
    struct vehicle_status_s s;
    int fd=orb_subscribe(ORB_ID(vehicle_status));
    if(fd<0) return 0;
    int ok=orb_copy(ORB_ID(vehicle_status),fd,&s)==0;
    orb_unsubscribe(fd);
    return ok && hrt_elapsed_time(&s.timestamp)<3000000 &&
        s.arming_state!=VEHICLE_STATUS_ARMING_STATE_ARMED &&
        s.hil_state==VEHICLE_STATUS_HIL_STATE_ON &&
        param_get(param_find("SYS_HITL"),&hil)==0 && hil==1 &&
        param_get(param_find("SYS_AUTOSTART"),&airframe)==0 && airframe==1001;
}

static int digit49(char c)
{
    if(c>='0' && c<='9')return c-'0';
    if(c>='a' && c<='f')return c-'a'+10;
    return -1;
}

static int fail49(const char *reason)
{
    sequence49=-1;
    printf("P49ERR %s\n",reason);
    return 1;
}

static void report49(int n)
{
    static const char digits[]="0123456789abcdef";
    const unsigned char *bytes=(const unsigned char *)last_reply;
    for (int row=0;row<5;row++) {
        char hex[65];
        for (int j=0;j<32;j++) {
            unsigned char v=bytes[row*32+j];
            hex[2*j]=digits[v>>4];
            hex[2*j+1]=digits[v&15];
        }
        hex[64]=0;
        printf("P49R %d %d %s\n",n,row,hex);
    }
    printf("P49DONE %d %u\n",n,elapsed49);
}

int paper49_main(int argc,char *argv[])
{
    if(!bench_ok())return fail49("requires disarmed HIL 1001");
    if(argc==2 && !strcmp(argv[1],"status")){
        printf("P49STATUS bench-v1 %d\n",sequence49);
        return 0;
    }
    if(argc==3 && !strcmp(argv[1],"init") && strlen(argv[2])==1){
        int id=digit49(argv[2][0]);
        if(id<0 || id>7)return fail49("case");
        reset49(id);
        sequence49=0;
        printf("P49READY %d bench-v1\n",id);
        return 0;
    }
    if(argc!=4 || strcmp(argv[1],"s") || sequence49<0 || strlen(argv[3])!=48)return fail49("format");
    char *end;
    int seq=(int)strtol(argv[2],&end,10);
    if(*end || seq<0 || seq>1199)return fail49("sequence");
    double input[3];
    for (int j=0;j<24;j++){
        int a=digit49(argv[3][j*2]), b=digit49(argv[3][j*2+1]);
        if(a<0 || b<0)return fail49("hex");
        ((unsigned char *)input)[j]=(unsigned char)(a*16+b);
    }
    if(seq==sequence49-1 && !memcmp(input,last_input,sizeof(input))){
        report49(seq);
        return 0;
    }
    if(seq!=sequence49)return fail49("order");
    uint64_t start=hrt_absolute_time();
    if(advance49(seq,input,last_reply))return fail49("model");
    elapsed49=(unsigned)(hrt_absolute_time()-start);
    memcpy(last_input,input,sizeof(input));
    sequence49++;
    report49(seq);
    return 0;
}
