#include "port/types.h"
extern "C" const float lbl_8038AC98[]; extern "C" const float lbl_8038AC9C[];
struct V2 { F32 x, y; };
struct E { F32 x, y, p8, pc, w, f14; };
struct O { char pad[0x294]; GP(E) arr; S32 pad4; S32 n; F32 r; char pad2[0x20]; F32 s; S32 on; };
extern "C" float fn_802FFDD4(O* o, float a, float x, float y) {
    if (o->on == 0) return lbl_8038AC98[0];
    V2 p; V2* pp = &p; V2 d; V2* pd = &d; V2 q; V2* pq = &q;
    pp->x = x; pp->y = y;
    float best = lbl_8038AC98[0];
    int found = 0;
    for (int i = 0; i < o->n; i++) {
        E* e = &o->arr[i];
        if (e->w < lbl_8038AC98[0]) continue;
        found = 1;
        pd->x = e->x - pp->x; pd->y = e->y - pp->y;
        *pq = *pd;
        float dd = pq->x * pq->x + pq->y * pq->y;
        if (dd >= o->r) continue;
        float inv = lbl_8038AC9C[0] / o->r;
        float t = o->arr[i].w * (o->s + lbl_8038AC9C[0]);
        float k = (o->r - dd) * inv;
        if (t > lbl_8038AC9C[0]) t = lbl_8038AC9C[0] - (t - lbl_8038AC9C[0]);
        float v = k * t * o->arr[i].f14;
        if (!(best <= v)) v = best;
        best = v;
    }
    o->on = found;
    return best;
}
