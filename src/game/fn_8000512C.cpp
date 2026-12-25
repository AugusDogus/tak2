#include "port/types.h"
extern "C" { extern char StickCamera__vtable[]; }   // vtable
struct V {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
    void SetY(float v) { y = v; }
};
struct O {
    S32 f0, f4, f8;
    GP(char) vt;
    S32 f10, f14;
    V v18, v24;
    F32 f30, f34, f38, f3c, f40;
    S32 f44;
    V v48;
};
// Constructor (vtable pointer at +0xc); one of these per player in the world object.
extern "C" O* StickCamera__ctor(O* o) {
    o->vt = StickCamera__vtable;
    o->f0 = 0; o->f4 = 0; o->f8 = 0;
    o->f10 = 0; o->f14 = 0;
    o->v48.Zero();
    o->v48.SetY(1.0f);
    o->v24.Zero();
    o->v18.Zero();
    o->f30 = 0.0f; o->f34 = 0.0f; o->f38 = 0.0f; o->f3c = 0.0f;
    o->f40 = 0.0f;
    o->f44 = 0;
    return o;
}
