#include "port/types.h"
#include "math/vec.h"
struct A { char pad[0x34]; Vec3f p; };
struct O { char pad[0x10]; GP(A) a; GP(A) b; Vec3f c; char pad2[0x34 - 0x24]; F32 f34; };
extern "C" float lbl_8037F24C[];
extern "C" void fn_80217BAC(O* o, Vec3f* out) {
    Vec3f v1 = o->a->p;
    Vec3f v2;
    if (o->b) v2 = o->b->p;
    else v2 = o->c;
    Vec3f h = (v1 + v2) * lbl_8037F24C[0];
    *out = h;
    out->y = out->y + o->f34;
}
