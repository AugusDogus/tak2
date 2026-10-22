#include "port/types.h"
struct E { GP(char) o; char r[0x14]; };
struct L { GP(E) d; S32 n; S32 x, y, clr; };
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void fn_800DA480(char* p, char* o) { L* l = (L*)(p + 4); for (int i = 0; i < l->n; i++) { if (PORT_F(GP(E), p, 4)[i].o == o) { int k = i; if (k < 0) k = l->n - 1; else if (k >= l->n) return; E* d = &l->d[k]; int c = l->n - (k + 1); if (c > 0) Memmove(d, d + 1, c * sizeof(E)); l->n--; if (l->clr) Memset(&l->d[l->n], 0, sizeof(E)); return; } } }
