#include "port/types.h"
struct E { S32 a; GP(char) p; char r[0x14]; };
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void fn_801078C8(char* p, int k) { S32* l = (S32*)(p + 0x9c); delete ((E*)l[0])[k].p; int i = k; if (i < 0) i = l[1] - 1; else if (i >= l[1]) return; { E* d = (E*)l[0] + i; int j = i + 1; int n = l[1] - j; if (n > 0) Memmove(d, d + 1, n * 0x1c); } l[1]--; if (l[4]) Memset((E*)l[0] + l[1], 0, 0x1c); }
