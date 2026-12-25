#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0xc4]; F32 fc4, fc8, fcc, fd0; };
extern "C" float lbl_8037F004[];
extern "C" float lbl_8037F008[];
extern "C" float lbl_803D5278[];
extern "C" float fn_8018D424(float);
static inline void Toward0(F32& a, float k) {
    float z = lbl_8037F004[0];
    if (a > z) {
        a = a - k;
        if (a < z) a = z;
    } else if (a < z) {
        a = a + k;
        if (a > z) a = z;
    }
}
extern "C" Vec3f fn_80215160(O* o, Vec3f* v) {
    Vec3f r = *v;
    float k = lbl_803D5278[0];
    Toward0(o->fcc, k);
    if (o->fcc == lbl_8037F004[0]) Toward0(o->fc4, k * lbl_8037F008[0]);
    if (o->fc4 > lbl_8037F004[0]) o->fd0 = o->fc8 * k + o->fd0;
    else o->fd0 = lbl_8037F004[0];
    Vec3f& q = r;
    float y = q.y;
    q.y = o->fc4 * fn_8018D424(o->fd0) + y;
    return r;
}
