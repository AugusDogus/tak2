#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
// Reflects a about the axis b: a = 2 (b . -a) b + a.
extern "C" void fn_80291E4C(Vec3f* a, Vec3f* b)
{
    Vec3f A = *a;
    Vec3f B = *b;
    Vec3f na = Vec3f(-A.x, -A.y, -A.z);
    A = na;
    Vec3f t = A;
    float d = (B * A).Ref().Sum();
    d = d + d;
    Vec3f c = B * d;
    *a = c - A;
}
