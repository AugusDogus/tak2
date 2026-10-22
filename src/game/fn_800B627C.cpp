#include "port/types.h"
struct L { GP(S32)* d; S32 n; S32 x, y, clr; };
extern "C" L lbl_803C6080;
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void fn_800B627C(char* p, int id) { L* l = &lbl_803C6080; if (!l->n) return; for (int i = 0; i < l->n; i++) { if (*lbl_803C6080.d[i] == id) { int k = i; if (k < 0) k = l->n - 1; else if (k >= l->n) return; GP(S32)* d = &l->d[k]; int c = l->n - (k + 1); if (c > 0) Memmove(d, d + 1, c * 4); l->n--; if (l->clr) Memset(&l->d[l->n], 0, 4); return; } } }
