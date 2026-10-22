#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_803803CC[]; extern "C" const float lbl_803803D0[];
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS1(f2)
    virtual void s17();
    VS2(f3)
    virtual void s20();
};
struct V { F32 x, y, z; };
struct Ob2 : Ob { char pad[0x34 - 0x34]; F32 f34, f38, f3c; F32 f40, f44, f48, f4c, f50, f54, f58, f5c, f60; F32 f64, f68, f6c; F32 f70, f74, f78; };
extern "C" void fn_8023AFB8(Ob2* o) {
    float z = lbl_803803CC[0];
    float one = lbl_803803D0[0];
    F32* a = &o->f34; F32* b = &o->f40; F32* c = &o->f64; F32* d = &o->f70;
    o->f34 = z; a[2] = z; a[1] = z;
    o->f40 = one;
    b[8] = one;
    b[1] = z; b[2] = z; b[3] = z; b[4] = one; b[5] = z; b[6] = z; b[7] = z;
    o->f64 = z; c[2] = z; c[1] = z;
    o->f70 = z; d[2] = z; d[1] = z;
    o->s17();
    o->s20();
}
