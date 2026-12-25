// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

struct Vec3 {
    F32 x, y, z;
    Vec3 Set(float ax, float ay, float az) { x = ax; y = ay; z = az; return *this; }   // by value, like the other setters
};
// Rotates n vectors by the 3x3 part of a 4x4 matrix (row vectors).
extern "C" void Matrix__RotateVectors(F32* m, Vec3* in, Vec3* out, int n) {
    for (int i = 0; i < n; i++) {
        float x = in->x, y = in->y, z = in->z;
        out->Set(x * m[0] + y * m[4] + z * m[8],
                 x * m[1] + y * m[5] + z * m[9],
                 x * m[2] + y * m[6] + z * m[10]);
        in++;
        out++;
    }
}
