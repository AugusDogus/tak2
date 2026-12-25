#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8037F3A8[];
}
struct Obj {
    S32 f0, f4, f8;
    GP(char) vt;
    Vec3f v10, v1c, v28;
    S32 f34;
};
extern "C" void fn_80218B4C(Obj* o);
// Constructor: table pointer, zeroed header, defaults and the vector copies.
extern "C" Obj* fn_80218648(Obj* o)
{
    o->vt = lbl_8037F3A8;
    o->f0 = 0;
    o->f4 = 0;
    o->f8 = 0;
    o->f34 = 0;
    fn_80218B4C(o);
    o->v10.Set(0.0f, 10.0f, -10.0f);
    o->v1c = o->v10;
    o->v28.Set(0.0f, 10.0f, -7.0f);
    return o;
}
