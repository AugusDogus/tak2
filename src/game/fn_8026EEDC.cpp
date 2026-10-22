#include "port/types.h"
extern "C" float lbl_80382D98[];
#define VEC_ONE lbl_80382D98[0]
#include "math/vec.h"
#include "game/vtab.h"
struct Ob { char pad[0x14]; VS8(a) virtual Vec3f S8(); };
extern "C" Vec3f fn_8026EEDC(Ob* x) {
    Vec3f v = x->S8();
    v.Normalize();
    return v;
}
