#include "port/types.h"
#include "math/vec.h"
// Transforms n points by the rotation and translation of the matrix.
extern "C" void fn_8020EF38(F32* m, Vec3f* s, Vec3f* d, int n)
{
    Vec3f t;
    for (int i = 0; i < n; i++) {
        *d = Vec3f(s->x * m[0] + s->y * m[4] + s->z * m[8] + m[12], s->x * m[1] + s->y * m[5] + s->z * m[9] + m[13], s->x * m[2] + s->y * m[6] + s->z * m[10] + m[14]);
        s++;
        t = *d;
        d++;
    }
}
