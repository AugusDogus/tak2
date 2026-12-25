#include "port/types.h"
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
struct E { S32 id; char r[0x2c]; };
struct L {
    GP(E) d; S32 n; S32 cap, grow, clr;
    E& operator[](int k) { return d[k]; }
    int Remove(int k, int m = 1) { if (k < 0) k = n - 1; else if (k >= n) return 0; E* q = &d[k]; int c = n - (k + m); if (c > 0) Memmove(q, q + m, c * sizeof(E)); n -= m; if (clr) Memset(&d[n], 0, m * sizeof(E)); return 1; }
};
struct Obj { char p0[0x5cc]; L list; };
extern "C" void fn_800B1938(Obj* p, int id) { L* l = &p->list; int n = l->n; for (int i = 0; i < n; i++) if (p->list[i].id == id) p->list.Remove(i); }
