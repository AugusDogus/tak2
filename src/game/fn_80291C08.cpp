#include "port/types.h"
#include "math/vec.h"
// Reflects v about the axis n keeping its length (unchanged when the length is ~0).
extern "C" Vec3f fn_80291C08(Vec3f* v, Vec3f* n)
{
    float len = v->Length();
    Vec3f w = *v;
    if (!(__builtin_fabsf(len) < 1e-7f)) {
        Vec3f u = *v;
        Vec3f nn = *n;
        u *= 1.0f / -len;
        float d = (nn * u).Ref().Sum();
        nn *= d + d;
        w = nn - u;
        w *= len;
    }
    return w;
}
