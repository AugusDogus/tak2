// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { F32 x, y, z; } PVec3;

float Path__DistanceSquared(void *arg0, void *arg1, void *arg2) {
    PVec3 d;
    PVec3 *dp = &d;
    PVec3 *a = (PVec3 *)arg1;
    PVec3 *b = (PVec3 *)arg2;

    d.x = b->x - a->x;
    dp->y = b->y - a->y;
    dp->z = b->z - a->z;
    if (PORT_F(S32, arg0, 0x10) == 0) {
        dp->y = 0.0f;
    }
    {
        float y = dp->y;
        float z = dp->z;
        return d.x * d.x + y * y + z * z;
    }
}
}
