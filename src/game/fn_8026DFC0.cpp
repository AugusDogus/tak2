#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O { char pad[0x18]; S32 n; GP(V3) pts; };
extern "C" {
extern F32 lbl_80382D54[];
extern F32 lbl_80382D58[];
void fn_8026BB30(O*, int);
float Path__DistanceSquared(O*, V3*, V3*);
float sqrtf(float);
int SplinePath__FindNearestControlPoint(O*, V3*);
}
extern "C" int fn_8026DFC0(O* o, V3* q, int mode, float lim)
{
    int best = 0;
    float bd = lbl_80382D54[0];
    for (int i = 0; i < o->n; i++) {
        float dd;
        switch (mode) {
        case 0:
            dd = __builtin_fabsf(o->pts[i].x - q->x);
            break;
        case 1:
            dd = __builtin_fabsf(o->pts[i].y - q->y);
            break;
        case 2:
            dd = __builtin_fabsf(o->pts[i].z - q->z);
            break;
        }
        fn_8026BB30(o, 1);
        float d = sqrtf(Path__DistanceSquared(o, &o->pts[i], q));
        if (d < bd && dd < lim) {
            bd = d;
            best = i;
        }
    }
    if (bd > lbl_80382D58[0]) {
        V3 c = *q;
        best = SplinePath__FindNearestControlPoint(o, &c);
    }
    return best;
}
