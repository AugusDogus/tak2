#include "port/types.h"
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
struct E { S32 a; GP(char) p; char r[0x14]; };
struct List {
  GP(E) d; S32 n; S32 cap; S32 grow; S32 clear;
  E& operator[](int i) { return d[i]; }
  void Remove(int i) {
    if (i < 0) i = n - 1; else if (i >= n) return;
    E* e = d + i; int j = i + 1; int c = n - j;
    if (c > 0) Memmove(e, e + 1, c * sizeof(E));
    n--;
    if (clear) Memset(d + n, 0, sizeof(E));
  }
};
extern "C" void fn_801078C8(char* p, int k) { List& l = *(List*)(p + 0x9c); delete l[k].p; l.Remove(k); }
