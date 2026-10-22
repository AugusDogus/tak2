#include "port/types.h"
struct E { S32 id; char r[0x2c]; };
struct L { GP(E) d; S32 n; S32 x, y, clr; };
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void fn_800B1938(char* p, int id) { L* l = (L*)(p + 0x5cc); int n = l->n; for (int i = 0; i < n; i++) { if (PORT_F(GP(E), p, 0x5cc)[i].id == id) { int k = i; if (k < 0) k = l->n - 1; else if (k >= l->n) continue; E* d = &l->d[k]; int c = l->n - (k + 1); if (c > 0) Memmove(d, d + 1, c * sizeof(E)); l->n--; if (l->clr) Memset(&l->d[l->n], 0, sizeof(E)); } } }
