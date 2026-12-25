#include "port/types.h"
struct A { GP(void) data; S32 count, cap, grow, clr, f14; };
struct X { A a0; A a18; S32 a30[8]; S16 h50[8]; char pad[0x80 - 0x60]; S32 i80; };
struct O { char pad[0xc]; S32 i0c; S32 padx; GP(X) p14; };
extern "C" {
void* __builtin_new(unsigned);
void* __builtin_vec_new(unsigned);
}
extern "C" int ProcModel__AllocateGeometry(O* o, int a) {
    int z = 0;
    o->i0c = a;
    X* x = (X*)__builtin_new(0x88);
    int k1e = 0x1e;
    int k64 = 0x64;
    A* a1 = &x->a18;
    x->a0.data = __builtin_vec_new(0xf0);
    x->a0.count = z;
    x->a0.cap = k1e;
    x->a0.clr = z;
    x->a0.f14 = z;
    x->a0.grow = k1e;
    x->a18.data = __builtin_vec_new(0xc8);
    a1->count = z;
    a1->cap = k64;
    a1->clr = z;
    a1->grow = k64;
    a1->f14 = z;
    x->i80 = z;
    for (int i = 0; i < 8; i++) {
        x->a30[i] = 0;
        x->h50[i] = 0;
    }
    o->p14 = x;
    return x != 0;
}
