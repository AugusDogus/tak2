#include "port/types.h"
#include "math/vec.h"
struct O {
    char pad[0x60];
    Vec3f start;
    Vec3f dir;
    char pad2[0x7c - 0x78];
    F32 t0, t1;
};
struct R { S32 ok; char pad[0x10]; Vec3f p; Vec3f e; };
extern "C" int fn_802C3544(O* o, R* r) {
    r->ok = 1;
    Vec3f d = o->dir * o->t0;
    Vec3f s = o->start + d;
    Vec3f c = s;
    r->p = s;
    r->ok = 1;
    Vec3f e = o->dir * (o->t1 - o->t0);
    r->e = e;
    return 1;
}
