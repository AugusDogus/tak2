#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Box { V3 c; F32 ext; };
extern "C" {
extern const F32 lbl_8037F778[];
extern const F32 lbl_8037F77C[];
extern F32 lbl_80405FA8;
}
extern "C" int fn_8021E284(Box* b, V3* p, V3* q)
{
    V3 d;
    d.x = q->x - p->x;
    d.y = q->y - p->y;
    d.z = q->z - p->z;
    float z0 = lbl_8037F778[0];
    int px = d.x > z0;
    int py = d.y > z0;
    int pz = d.z > z0;
    float e, planeX, planeY, planeZ;
    if (px) {
        e = b->ext;
        planeX = b->c.x + e;
    } else {
        e = b->ext;
        planeX = b->c.x - e;
    }
    if (py)
        planeY = b->c.y + e;
    else
        planeY = b->c.y - e;
    if (pz)
        planeZ = b->c.z + e;
    else
        planeZ = b->c.z - e;
    if (!(__builtin_fabsf(d.x) >= lbl_8037F77C[0]))
        d.x = lbl_8037F778[0];
    if (!(__builtin_fabsf(d.y) >= lbl_8037F77C[0]))
        d.y = lbl_8037F778[0];
    if (!(__builtin_fabsf(d.z) >= lbl_8037F77C[0]))
        d.z = lbl_8037F778[0];
    float tx, ty, tz;
    if (d.x != lbl_8037F778[0])
        tx = (planeX - p->x) / d.x;
    else
        tx = lbl_80405FA8;
    if (d.y != lbl_8037F778[0])
        ty = (planeY - p->y) / d.y;
    else
        ty = lbl_80405FA8;
    if (d.z != lbl_8037F778[0])
        tz = (planeZ - p->z) / d.z;
    else
        tz = lbl_80405FA8;
    if (!(tx >= ty)) {
        if (!(tx >= tz))
            return px ? 0 : 3;
        return pz ? 2 : 5;
    }
    if (!(ty >= tz))
        return py ? 1 : 4;
    return pz ? 2 : 5;
}
