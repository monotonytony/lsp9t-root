
typedef unsigned int u32;
static long sc3(long n,long a,long b,long c){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;register long r1 __asm__("r1")=b;register long r2 __asm__("r2")=c;__asm__ volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r7):"memory");return r0;}
static long sc6(long n,long a,long b,long c,long d,long e,long f){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;register long r1 __asm__("r1")=b;register long r2 __asm__("r2")=c;register long r3 __asm__("r3")=d;register long r4 __asm__("r4")=e;register long r5 __asm__("r5")=f;__asm__ volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r3),"r"(r4),"r"(r5),"r"(r7):"memory");return r0;}
static char ob[512]; static int ol=0;
static void ps(const char*s){while(*s)ob[ol++]=*s++;}
static void ph(u32 v){char t[12];int i=0;if(!v){ps("0");return;}while(v){int d=v&15;t[i++]="0123456789abcdef"[d];v>>=4;}while(i)ob[ol++]=t[--i];}
static void pb(unsigned char b){ps(" ");ph(b);}
static void pf(void){sc3(4,1,(long)ob,ol);ol=0;}
void _start(void){
    long fd=sc3(5,(long)"/dev/sdp_mem",2,0);
    long m=(long)sc6(192,0,0x1000,3,1,fd,0xfc1f0);
    if(m<0&&m>-4096){ps("mapfail1\n");pf();sc3(1,1,0,0);}
    volatile u32 *q=(volatile u32*)m;
    u32 addr=q[0x28>>2];
    u32 base=addr&~0xfffu;
    ps("ptr=");ph(addr);ps(" base=");ph(base);ps("\n");pf();
    long m2=(long)sc6(192,0,0x1000,3,1,fd,base>>12);
    if(m2<0&&m2>-4096){ps("mapfail2\n");pf();sc3(1,1,0,0);}
    volatile unsigned char *b=(volatile unsigned char*)m2;
    u32 nz=0; for(u32 i=0;i<0x1000;i++) if(b[i]) nz++;
    ps("nz=");ph(nz);ps("\n");pf();
    for(u32 i=0;i<0x100;i++){
        pb(b[i]); if((i&15)==15){ps("\n");pf();}
    }
    sc3(1,0,0,0);
}

