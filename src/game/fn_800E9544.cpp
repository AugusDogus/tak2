#include "port/types.h"
struct Key { F32 a, b, c, d, e; };
struct Obj { char p0[0x2c]; GP(Key) keys; };
extern "C" void fn_800E9544(Obj* p, int n) {
    if (p->keys) delete[] (char*)p->keys;
    p->keys = (Key*)operator new[](n * sizeof(Key));
    for (int i = 0; i < n; i++) {
        p->keys[i].a = 1.0f;
        p->keys[i].b = 1.0f;
        p->keys[i].c = 1.0f;
        p->keys[i].d = 1.0f;
        p->keys[i].e = 0.0f;
    }
}
