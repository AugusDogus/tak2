#include "port/types.h"
#include "math/vec.h"
struct Out { S32 i0; char pad[0x2c - 4]; Vec3f mn, mx; };
struct X { char pad[0x10]; Vec3f s; char padx[4]; GP(Mtx33) m; GP(Vec3f) c; };
struct P { char pad[4]; GP(X) x; };
extern "C" float fabsf(float);
extern "C" int fn_8020C478(char* o, Out* out) {
    out->i0 = 2;
    X* x = (*(GP(P)*)(o + 0x5c))->x;
    float ex = x->s.x * fabsf(x->m->m[0]) + x->s.y * fabsf(x->m->m[3]) + x->s.z * fabsf(x->m->m[6]);
    Vec3f e;
    e.x = ex;
    e.y = x->s.x * fabsf(x->m->m[1]) + x->s.y * fabsf(x->m->m[4]) + x->s.z * fabsf(x->m->m[7]);
    e.z = x->s.x * fabsf(x->m->m[2]) + x->s.y * fabsf(x->m->m[5]) + x->s.z * fabsf(x->m->m[8]);
    Vec3f lo = *x->c - e;
    out->mn = lo;
    Vec3f hi = *x->c + e;
    out->mx = hi;
    return 1;
}
