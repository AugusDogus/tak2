#include "port/types.h"
#include "math/vec.h"
// Linear interpolation from p toward q by t.
extern "C" Vec3f fn_80215DEC(float t, Vec3f* p, Vec3f* q)
{
    Vec3f d = *q - *p;
    d *= t;
    d += *p;
    return d;
}
