// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { F32 x, y, z; } V3;
float sqrtf(float);
void *OrientedBox__InitFromCenterExtents(char *self, V3 *in) {
    V3 sq;
    V3 t1;
    V3 t2;
    V3 *pc = (V3 *)(self + 4);
    *(S32 *)self = 2;
    if (in != 0) {
        V3 *ie = in + 1;
        V3 *pe = (V3 *)(self + 0x10);
        V3 *pq = &sq;
        float x;
        *pc = in[0];
        *pe = *ie;
        x = pe->x;
        {
            float y = pe->y;
            float z = pe->z;
            sq.y = y * y;
            sq.z = z * z;
        }
        sq.x = x * x;
        *(F32 *)(self + 0x1C) = sqrtf(sq.x + pq->y + pq->z);
    }
    return self;
}
}
