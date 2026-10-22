#include "port/types.h"
#include "math/vec.h"
struct O { char pad[8]; Vec3f c; F32 r; };
extern "C" int fn_802C3F24(O* o, Vec3f* p) {
    Vec3f d = *p - o->c;
    return (d * d).Ref().Sum() < o->r * o->r;
}
