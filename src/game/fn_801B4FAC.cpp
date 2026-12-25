#include "port/types.h"
struct E { S32 a; F32 b, c; };
extern "C" int SurfacePairMap__GetCompactPairIndex(void*, int, int);
struct S { GP(void) f; char pad[0x28]; GP(E) arr;
    void Get(int a, int b) {
        int i = SurfacePairMap__GetCompactPairIndex(f, a, b);
        if (i >= 0) { E e; e.a = arr[i].a; e.b = arr[i].b; e.c = arr[i].c; }
    }
};
extern "C" void SurfSurf__GetPairProperties(S* s, int a, int b) { s->Get(a, b); }
