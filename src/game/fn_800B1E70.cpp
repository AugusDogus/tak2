#include "port/types.h"
struct E { GP(char) o; char r[0x2c]; };
struct L { GP(E) d; S32 n; S32 x, y, clr; };
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void fn_80291AE4(char*, int);
extern "C" int fn_800B1E70(char* p, int i) { L* l = (L*)(p + 0x5cc); int r = 1; if (i >= l->n) return 0; E* d = l->d; int j = i; while (j < 0) j += l->n; while (j >= l->n) j -= l->n; fn_80291AE4(d[j].o, 0); d[j].o = 0; int k = i; if (k < 0) k = l->n - 1; else if (k >= l->n) return r; E* e = &l->d[k]; int c = l->n - (k + 1); if (c > 0) Memmove(e, e + 1, c * sizeof(E)); l->n--; if (l->clr) Memset(&l->d[l->n], 0, sizeof(E)); return r; }
// ppcdiff-run: PPC_ARGS=a2=0xfffffffe PPC_POKE=a1+0x5d0=3,a1+0x5dc=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x5d0=3,a1+0x5dc=0
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0x5d0=3
