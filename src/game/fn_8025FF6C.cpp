#include "port/types.h"
extern "C" {
extern const F32 lbl_80381AEC[];       // 1.0
extern const F32 lbl_80381AF0[];       // 0.0
extern char lbl_80382250[];              // vtable
extern char lbl_80382318[];              // parameter base vtable
extern char lbl_803822C8[];              // parameter A vtable
extern char lbl_803822F0[];              // parameter B vtable
}
// Animated parameter: value, rate, vptr (+8), ..., target.
struct Param { F32 value, rate; GP(char) vt; S32 pad; F32 target; };
struct Flags { S32 a, b, c, d; };
struct Obj {
    S32 w0, w4;
    unsigned char b8;
    char pad9[0x48 - 9];
    F32 f48, f4c;
    S32 w50;
    Param pa;                            // +0x54
    Param pb;                            // +0x68
    S32 w7c, w80, w84, w88, w8c, w90, w94, w98, w9c;
    Flags fl;                            // +0xa0
    GP(char) vt;                            // +0xb0
};
static inline void InitParam(Param* p, char* derived)
{
    p->vt = lbl_80382318;
    p->value = lbl_80381AEC[0];
    p->vt = derived;
    p->rate = lbl_80381AF0[0];
    p->target = lbl_80381AEC[0];
}
static inline void InitFlags(Flags* f) { f->b = 0; f->a = 0; f->c = 1; f->d = 0; }
// Base ctor: vtable (+0xb0), two animated parameters, flags record, zeroed state.
extern "C" Obj* fn_8025FF6C(Obj* o)
{
    o->vt = lbl_80382250;
    Param* pa = &o->pa;
    Param* pb = &o->pb;
    Flags* fl = &o->fl;
    InitParam(pa, lbl_803822C8);
    InitParam(pb, lbl_803822F0);
    InitFlags(fl);
    o->f4c = lbl_80381AEC[0];
    o->w50 = 2;
    o->w8c = 0; o->w0 = 0; o->w4 = 0; o->b8 = 0;
    o->f48 = lbl_80381AEC[0];
    o->w80 = 0; o->w90 = 0; o->w94 = 0; o->w98 = 0; o->w9c = 0; o->w7c = 0; o->w84 = 0; o->w88 = 0;
    return o;
}
