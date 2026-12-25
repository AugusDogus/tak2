// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct Vec3f {
    F32 x, y, z;
    Vec3f Set(float ax, float ay, float az) { x = ax; y = ay; z = az; return *this; }   // by value, as Vec3f::operator*= in math/vec.h
};
// Transforms n points by the rotation and translation of the matrix.
extern "C" void Matrix__TransformPoints(F32* m, Vec3f* in, Vec3f* out, int n)
{
    for (int i = 0; i < n; i++) {
        float x = in->x, y = in->y, z = in->z;
        in++;
        out->Set(x * m[0] + y * m[4] + z * m[8] + m[12], x * m[1] + y * m[5] + z * m[9] + m[13], x * m[2] + y * m[6] + z * m[10] + m[14]);
        out++;
    }
}
