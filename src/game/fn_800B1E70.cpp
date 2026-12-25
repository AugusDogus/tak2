#include "port/types.h"
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" int fn_80291AE4(char*, int);
struct E { GP(char) o; char r[0x2c]; };
struct L {
    GP(E) d; S32 n; S32 cap, grow, clr;
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    E& At(int k) { k = Wrap(k); return d[k]; }
    int Remove(int k, int m = 1) { if (k < 0) k = n - 1; else if (k >= n) return 0; E* q = &d[k]; int c = n - (k + m); if (c > 0) Memmove(q, q + m, c * sizeof(E)); n -= m; if (clr) Memset(&d[n], 0, m * sizeof(E)); return 1; }
};
struct Obj { char p0[0x5cc]; L list; };
extern "C" int fn_800B1E70(Obj* p, int i)
{
    L* l = &p->list; int r = 1; if (i >= l->n) r = 0; else {
        E& e = l->At(i); fn_80291AE4(e.o, 0); e.o = 0;
        p->list.Remove(i);
    }
    return r;
}
// ppcdiff-run: PPC_ARGS=a2=0xfffffffe PPC_POKE=a1+0x5d0=3,a1+0x5dc=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x5d0=3,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0x5d0=3
