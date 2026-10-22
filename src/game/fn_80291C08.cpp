#include "port/types.h"
#include "game/vtab.h"
extern "C" float lbl_80383BAC[];
#define VEC_ONE lbl_80383BAC[0]
#include "math/vec.h"
extern "C" { extern F32 lbl_80383BA8[]; }
// Reflects v about the axis n keeping its length (unchanged when the length is ~0).
extern "C" Vec3f fn_80291C08(Vec3f* v, Vec3f* n)
{
    Vec3f w = *v;
    float len = v->Length();
    if (!(__builtin_fabsf(len) < lbl_80383BA8[0])) {
        float k = VEC_ONE / -len;
        Vec3f u = *v * k;
        Vec3f nn = *n;
        float d = (nn * u).Ref().Sum();
        d = d + d;
        Vec3f m = nn * d;
        w = m - u;
        w *= len;
    }
    return w;
}
