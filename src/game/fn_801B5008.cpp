#include "port/types.h"
struct E { S32 a; F32 b, c; };
extern "C" int fn_80256D58(void*, int, int);   // the caller's own arguments pass through (protoscan PASS, 2026-10-07)
struct S { GP(void) f; char pad[0x28]; GP(E) arr;
    void Set(E* v, int a, int b) {
        int i = fn_80256D58(f, a, b);
        if (i >= 0) { arr[i].a = v->a; arr[i].b = v->b; arr[i].c = v->c; }
    }
};
extern "C" void fn_801B5008(S* s, int a, int b, E* v) { s->Set(v, a, b); }
