#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[16];
    void Set(float a0, float a1, float a2, float a3, float b0, float b1, float b2, float b3,
             float c0, float c1, float c2, float c3, float d0, float d1, float d2, float d3)
    {
        m[0] = a0; m[1] = a1; m[2] = a2; m[3] = a3;
        m[4] = b0; m[5] = b1; m[6] = b2; m[7] = b3;
        m[8] = c0; m[9] = c1; m[10] = c2; m[11] = c3;
        m[12] = d0; m[13] = d1; m[14] = d2; m[15] = d3;
    }
};
// Builds the 4x4 matrix whose rows are the four vectors (with the constants in the fourth column).
extern "C" void fn_802760F4(Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d, M4* m)
{
    m->Set(a->x, a->y, a->z, 0.0f, b->x, b->y, b->z, 0.0f, c->x, c->y, c->z, 0.0f, d->x, d->y, d->z, 1.0f);
}
