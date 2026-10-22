#include "port/types.h"
#include "math/vec.h"
struct Out { S32 i0; char pad[0x2c - 4]; Vec3f mn, mx; };
struct O { char pad[0x158]; GP(Mtx33) m; GP(Vec3f) c; };
struct O2 { char pad[0x148]; Vec3f s; };
extern "C" float fabsf(float);
extern "C" int fn_802524F4(char* o, Out* out) {
    out->i0 = 2;
    Mtx33* m = *(GP(Mtx33)*)(o + 0x158);
    Vec3f* s = (Vec3f*)(o + 0x148);
    float x = s->x * fabsf(m->m[0]) + s->y * fabsf(m->m[3]) + s->z * fabsf(m->m[6]);
    Vec3f e;
    e.x = x;
    m = *(GP(Mtx33)*)(o + 0x158);
    e.y = s->x * fabsf(m->m[1]) + s->y * fabsf(m->m[4]) + s->z * fabsf(m->m[7]);
    m = *(GP(Mtx33)*)(o + 0x158);
    e.z = s->x * fabsf(m->m[2]) + s->y * fabsf(m->m[5]) + s->z * fabsf(m->m[8]);
    Vec3f* c = *(GP(Vec3f)*)(o + 0x15c);
    Vec3f lo = *c - e;
    out->mn = lo;
    Vec3f hi = *c + e;
    out->mx = hi;
    return 1;
}
