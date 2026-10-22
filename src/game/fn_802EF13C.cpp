#include "port/types.h"
#include "math/vec.h"
struct Obj { char pad[0x34]; Vec3f c; };
struct O { GP(Obj) o; char pad[0x48]; F32 r; };
extern "C" int fn_802EF13C(void* u, O* o, Vec3f* p) {
    Vec3f d = o->o->c - *p;
    return (d * d).Ref().Sum() < o->r;
}
