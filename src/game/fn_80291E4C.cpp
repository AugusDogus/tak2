#include "port/types.h"
#include "math/vec.h"
// Reflects a about the axis b: a = 2 (b . -a) b + a.
extern "C" void fn_80291E4C(Vec3f* a, Vec3f* b)
{
    Vec3f A = *a;
    Vec3f B = *b;
    A *= -1.0f;
    float d = (B * A).Ref().Sum();
    B *= d + d;
    *a = B - A;
}
