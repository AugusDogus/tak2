#include "port/types.h"
extern "C" { extern const F32 lbl_8037F1E4[]; extern char FixedCamera__vtable[]; }
struct Vec { F32 x, y, z; };
struct O { S32 a, b, c; GP(char) vt; Vec v; F32 f3, f4; };
extern "C" O* FixedCamera__ctor(O* o) {
    float z = lbl_8037F1E4[0];
    o->a = 0;
    o->b = 0;
    o->c = 0;
    o->vt = FixedCamera__vtable;
    o->f3 = z;
    o->f4 = z;
    o->v.x = z;
    Vec* p = &o->v;
    p->y = z;
    p->z = z;
    return o;
}
