
typedef unsigned int u32;
static long sc1(long n,long a){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;__asm__ volatile("svc 0":"+r"(r0):"r"(r7):"memory");return r0;}
static long sc3(long n,long a,long b,long c){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;register long r1 __asm__("r1")=b;register long r2 __asm__("r2")=c;__asm__ volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r7):"memory");return r0;}
static long sc4(long n,long a,long b,long c,long d){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;register long r1 __asm__("r1")=b;register long r2 __asm__("r2")=c;register long r3 __asm__("r3")=d;__asm__ volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r3),"r"(r7):"memory");return r0;}
static long sc6(long n,long a,long b,long c,long d,long e,long f){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;register long r1 __asm__("r1")=b;register long r2 __asm__("r2")=c;register long r3 __asm__("r3")=d;register long r4 __asm__("r4")=e;register long r5 __asm__("r5")=f;__asm__ volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r3),"r"(r4),"r"(r5),"r"(r7):"memory");return r0;}
static char ob[256]; static int ol=0;
static void ps(const char*s){while(*s)ob[ol++]=*s++;}
static void ph(u32 v){char t[12];int i=0;if(!v){ps("0");return;}while(v){int d=v&15;t[i++]="0123456789abcdef"[d];v>>=4;}while(i)ob[ol++]=t[--i];}
static void pf(void){sc3(4,1,(long)ob,ol);ol=0;}
static void one(u32 pfn){
    long fd=sc3(5,(long)"/dev/sdp_mem",2,0);
    long m=(long)sc6(192,0,0x1000,3,1,fd,pfn);
    if(m<0&&m>-4096){ps("FAULT ");ph(pfn<<12);ps("\n");pf();return;}
    volatile u32 *p=(volatile u32*)m;
    u32 sum=0; int nz=0;
    for(u32 i=0;i<1024;i++){ u32 v=p[i]; sum^=v; if(v) nz++; }
    ps("P "); ph(pfn<<12); ps(" nz="); ph(nz); ps(" x="); ph(sum); ps("\n"); pf();
}
void _start(void){
    for(u32 pfn=0xfc190; pfn<=0xfc19f; pfn++){
        long pid=sc1(2,0);
        if(pid==0){ one(pfn); sc3(1,0,0,0); }
        int st=0; sc4(114,pid,(long)&st,0,0);
        if(st!=0){ ps("DIE "); ph(pfn<<12); ps(" st="); ph(st); ps("\n"); pf(); }
    }
    ps("ALLDONE\n"); pf();
    sc3(1,0,0,0);
}

