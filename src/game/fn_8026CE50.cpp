// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void Profiler_Start(int);
int fn_8026DE20(int, float);
void Profiler_Stop(int);
extern S32 lbl_804057B0;
typedef struct { F32 x, y, z; } V3;
}
extern "C" V3 *SplinePath__EvaluateAtDistance(V3 *arg0, char *arg1, float dist) {
    V3 tmp;
    V3 pos;
    V3 scaled;
    char *seg;
    V3 *start;
    V3 *d;
    float dt;
    float dx, dy, dz;
    float sx, sy, sz;
    int idx;
    Profiler_Start(lbl_804057B0);
    if (*(F32*)(arg1 + 0x40) != dist) {
        idx = fn_8026DE20((int) arg1, dist);
        *(F32*)(arg1 + 0x40) = dist;
        *(S32*)(arg1 + 0x50) = idx;
        start = *(GP(V3)*)(*(GP(char)*)(arg1 + 0x24) + idx * 0x1C);
        seg = *(GP(char)*)(arg1 + 0x24) + idx * 0x1C;
        d = (V3*)(seg + 8);
        dt = dist - *(F32*)(seg + 0x18);
        dx = d->x;
        dy = d->y;
        dz = d->z;
        scaled.x = dx * dt;
        scaled.y = dy * dt;
        scaled.z = dz * dt;
        sx = start->x;
        sy = start->y;
        sz = start->z;
        pos.x = sx + scaled.x;
        pos.y = sy + scaled.y;
        pos.z = sz + scaled.z;
        tmp = pos;
        *(V3*)(arg1 + 0x30) = tmp;
    }
    Profiler_Stop(lbl_804057B0);
    *arg0 = *(V3*)(arg1 + 0x30);
    return arg0;
}
