#include "port/types.h"
struct E { S32 a; F32 b, c; };
extern "C" int fn_80256D58(void*, int, int);
struct S { GP(void) f; char pad[0x28]; GP(E) arr;
    void Get(int a, int b) {
        int i = fn_80256D58(f, a, b);
        if (i >= 0) { E e; e.a = arr[i].a; e.b = arr[i].b; e.c = arr[i].c; }
    }
};
extern "C" void fn_801B4FAC(S* s, int a, int b) { s->Get(a, b); }
