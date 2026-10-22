#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_8038323C[], lbl_80383240[]; }
// Builds the 4x4 matrix whose rows are the four vectors (with the constants in the fourth column).
extern "C" void fn_802760F4(Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d, F32* m)
{
    float k0 = lbl_8038323C[0];
    float k1 = lbl_80383240[0];
    m[0] = a->x;
    m[15] = k1;
    m[1] = a->y;
    m[2] = a->z;
    m[4] = b->x;
    m[5] = b->y;
    m[6] = b->z;
    m[8] = c->x;
    m[9] = c->y;
    m[10] = c->z;
    m[11] = k0;
    m[12] = d->x;
    m[13] = d->y;
    m[14] = d->z;
    m[3] = k0;
    m[7] = k0;
}
