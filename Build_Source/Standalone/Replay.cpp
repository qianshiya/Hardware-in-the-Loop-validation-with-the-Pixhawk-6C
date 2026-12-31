// Windows x64 / C++17. Local only RflySim3D(0 window) send visualization packets. 
// Input prepared by preview.py from SHA256 Validationverified measurements trace.csv converted to binary. 
// No serial access, flight controller or controlport. Display interpolation never changes recorded data. 
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
#include <io.h>
#include <fcntl.h>
#include <cstdint>
struct Frame { double t,x,y,z,roll,pitch,yaw,T; };
// Match local RflySimSDK/ue/UE4CtrlAPI.py of sendUE4PosNew alignment
struct Packet { int32_t magic,id,type,gps[3]; float speeds[8],v[3],angles[3]; double p[3],seconds; };
static_assert(sizeof(Packet)==112 && sizeof(Frame)==64,"incompatible ABI");
static Packet eval(const Frame&a,const Frame&b,double t,double lift){
 Packet p{}; p.magic=1234567891;p.id=1;p.type=3;
 const double dt=b.t-a.t,u=std::clamp((t-a.t)/dt,0.,1.);
 auto mix=[u](double x,double y){return x+(y-x)*u;};
 auto ang=[u](double x,double y){return float(x+u*std::remainder(y-x,6.283185307179586));};
 p.p[0]=mix(a.x,b.x);p.p[1]=-mix(a.y,b.y);p.p[2]=-mix(a.z,b.z)-lift;
 p.v[0]=float((b.x-a.x)/dt);p.v[1]=float((a.y-b.y)/dt);p.v[2]=float((a.z-b.z)/dt);
 p.angles[0]=ang(a.roll,b.roll);p.angles[1]=-ang(a.pitch,b.pitch);p.angles[2]=-ang(a.yaw,b.yaw);
 float rpm=float(std::sqrt(std::max(0.,mix(a.T,b.T))/(4*2.98e-5))*60/6.283185307179586);
 for(int i=0;i<4;++i)p.speeds[i]=rpm;
 p.seconds=t;return p;
}
static double wall(){
 LARGE_INTEGER v,q;QueryPerformanceFrequency(&q);QueryPerformanceCounter(&v);
 return double(v.QuadPart)/double(q.QuadPart);
}
int main(int argc,char**argv){
 _setmode(_fileno(stdin),_O_BINARY);
 uint32_t num=0;double args[2]={};
 if(fread(&num,4,1,stdin)!=1||num>1201||num<2||fread(args,8,2,stdin)!=2)return 2;
 Frame f[1201]{};if(fread(f,sizeof(Frame),num,stdin)!=num)return 3;
 double lift=args[0],rate=args[1];
 if(!(rate>=.5&&rate<=2.)||!(lift==0||lift==2))return 4;
 /* Grasslands viewer only: 8.25 m scene origin including visual clearance. */
 lift+=8.25;
 double maxGap=0;
 for(size_t i=1;i<num;++i){
  if(!(f[i].t>f[i-1].t && f[i].t<=100.001))return 5;
  Packet p=eval(f[i-1],f[i],f[i].t,lift);
  maxGap=std::max({maxGap,std::abs(p.p[0]-f[i].x),std::abs(-p.p[1]-f[i].y),std::abs(-p.p[2]-lift-f[i].z)});
 }
 if(maxGap>1e-10)return 6;
 if(argc==2&&std::strcmp(argv[1],"--check")==0){printf("knots=%u gap=%.4g\n",num,maxGap);return 0;}
 WSADATA ws;
 if(WSAStartup(MAKEWORD(2,2),&ws))return 7;
 SOCKET so=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);if(so==INVALID_SOCKET)return 8;
 sockaddr_in dest{};dest.sin_family=AF_INET;dest.sin_port=htons(20010);dest.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
 timeBeginPeriod(1);const double start=wall();double next=start,prev=start;
 size_t k=1;int sent=0,printSec=-1;double gaps[13000]{};size_t length=0;
 while(true){
    double now=wall();
    if(now<next){if(next-now>.0016)Sleep(1);else Sleep(0);continue;}
    const double t=std::min(f[num-1].t,(now-start)*rate);
    while(k+1<num && f[k].t<t)++k;
    Packet p=eval(f[k-1],f[k],t,lift);
    if(sendto(so,(const char*)&p,sizeof p,0,(sockaddr*)&dest,sizeof dest)!=sizeof p){timeEndPeriod(1);closesocket(so);WSACleanup();return 9;}
    if(sent>0 && length<13000)gaps[length++]=1000*(now-prev);
    ++sent;prev=now;
    if(int(t)!=printSec){printSec=int(t);printf("RflySim3D  %.1f / %.1f s\n",t,f[num-1].t);fflush(stdout);}
    if(t>=f[num-1].t)break;
    next+=1./60.;if(next<=now)next=now+1./60.;
 }
 timeEndPeriod(1);closesocket(so);WSACleanup();
 if(!length)return 10;
 std::sort(gaps,gaps+length);
 printf("sent=%d wall=%.4fs mean=%.3fHz p95=%.3fms max=%.3fms knot_error=%.4gm\n",sent,prev-start,(sent-1)/(prev-start),gaps[size_t(.95*(length-1))],gaps[length-1],maxGap);
 return 0;
}
