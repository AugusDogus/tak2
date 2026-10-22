#include "port/types.h"
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
struct A { GP(S32) d; S32 n; S32 cap; S32 grow; S32 clr; int Remove(int k) { if (k < 0) k = n - 1; else if (k >= n) return 0; S32* q = &d[k]; int c = n - (k + 1); if (c > 0) Memmove(q, q + 1, c * 4); n--; if (clr) Memset(&d[n], 0, 4); return 1; } };
extern "C" S32 fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_80098674(char* p, int i) { S32 v = fn_802AB650(p, i); int r = -1; A* a = PORT_PTR(A, fn_802AB650(p, i)); if (a) { for (int j = 0; j < a->n; j++) { if (v == a->d[j]) { if (a->Remove(j)) r = j; break; } } } fn_802AB564(p, i, r); }
