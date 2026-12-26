
static long sc3(long n,long a,long b,long c){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;register long r1 __asm__("r1")=b;register long r2 __asm__("r2")=c;__asm__ volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r7):"memory");return r0;}
static long sc6(long n,long a,long b,long c,long d,long e,long f){register long r7 __asm__("r7")=n;register long r0 __asm__("r0")=a;register long r1 __asm__("r1")=b;register long r2 __asm__("r2")=c;register long r3 __asm__("r3")=d;register long r4 __asm__("r4")=e;register long r5 __asm__("r5")=f;__asm__ volatile("svc 0":"+r"(r0):"r"(r1),"r"(r2),"r"(r3),"r"(r4),"r"(r5),"r"(r7):"memory");return r0;}
static const char p[]="/tmp/ro/rd1.ko";
void _start(void){
    long fd=sc3(5,(long)p,0,0);
    if(fd<0) sc3(1,2,0,0);
    long m=sc6(192,0,0x21000,5,2,fd,0);   /* PROT_READ|PROT_EXEC, MAP_PRIVATE */
    if(m<0&&m>-4096) sc3(1,3,0,0);
    sc3(1,0,0,0);
}

