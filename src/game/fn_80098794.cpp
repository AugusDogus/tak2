#include "port/types.h"
struct L { GP(S32) d; S32 n; S32 x, y, clr; void Remove(int k, int m = 1) { S32* d0 = &d[k]; int c = n - (k + m); if (c > 0) Memmove(d0, d0 + m, c * 4); n -= m; if (clr) Memset(&d[n], 0, m * 4); } static void* Memmove(void*, const void*, U32) asm("memmove"); static void* Memset(void*, int, U32) asm("memset"); };
extern "C" int fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80098794(char* p, int i) { int k = fn_802AB650(p, i); int r = 0; L* l = PORT_PTR(L, fn_802AB650(p, i)); if (l && k >= 0 && k < l->n) { l->Remove(k); r = 1; } fn_802AB564(p, i, r); }
