
static int sequence=-1,mask;
static double input[12],reply[72],last[12];
static unsigned elapsed;
static int fail(const char *why){ printf("P410ERR %s\n",why);return 1; }
static void report(int seq){
    static const char hex[]="0123456789abcdef";
    const unsigned char *p=(const unsigned char*)reply;
    for(int i=0;i<18;i++){
        char s[65];
        for(int j=0;j<32;j++){unsigned v=*p++;s[2*j]=hex[v>>4];s[2*j+1]=hex[v&15];}
        s[64]=0;
        printf("V410 %d %d %s\n",seq,i,s);
    }
    printf("D410 %d %d %u\n",seq,mode410,elapsed);
}
int paper410_main(int argc,char *argv[]){
    if(!bench_ok())return fail("bench");
    if(argc==2 && !strcmp(argv[1],"status")){
        printf("P410STATUS v1 %d %d\n",mode410,sequence);return 0;
    }
    if(argc==3 && !strcmp(argv[1],"init") && strlen(argv[2])==1){
        int id=digit410(argv[2][0]);
        if(id<0||id>3)return fail("id");
        reset410(id);sequence=0;mask=0;printf("P410READY %d v1\n",id);return 0;
    }
    if(argc!=4||strlen(argv[1])!=1||strlen(argv[3])!=48||sequence<0)return fail("format");
    int k=digit410(argv[1][0]);char *end;
    int n=(int)strtol(argv[2],&end,10);
    if(*end||k<0||k>3||n<0||n>=1000||(n!=sequence&&n!=sequence-1))return fail("order");
    if(k==0)mask=0;
    if(mask!=((1<<k)-1))return fail("chunk");
    for(int j=0;j<24;j++){
        int a=digit410(argv[3][2*j]),b=digit410(argv[3][2*j+1]);
        if(a<0||b<0)return fail("hex");
        ((unsigned char*)input)[k*24+j]=(unsigned char)(a*16+b);
    }
    mask|=1<<k;
    if(k!=3)return 0;
    if(n==sequence-1){
        if(memcmp(input,last,sizeof(last)))return fail("mismatch");
        report(n);return 0;
    }
    uint64_t now=hrt_absolute_time();
    if(step410(n,input,reply)){sequence=-1;return fail("model");}
    elapsed=(unsigned)(hrt_absolute_time()-now);
    memcpy(last,input,sizeof(last));sequence++;report(n);return 0;
}