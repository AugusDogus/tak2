#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037F75C[], lbl_8037F760[], lbl_8037F764[];
extern F32 lbl_80405FA8[1];
}
// out a4=3
extern "C" int fn_8021DB80(F32* box, Vec3f* o, Vec3f* e, Vec3f* out, float margin)
{
    Vec3f d(e->x - o->x, e->y - o->y, e->z - o->z);
    float ext = box[3] + margin;
    float bx, by, bz;
    if (d.x > lbl_8037F75C[0])
        bx = box[0] - ext;
    else
        bx = box[0] + ext;
    if (d.y > lbl_8037F75C[0])
        by = box[1] - ext;
    else
        by = box[1] + ext;
    if (d.z > lbl_8037F75C[0])
        bz = box[2] - ext;
    else
        bz = box[2] + ext;
    float tx, ty, tz;
    if (!(__builtin_fabs(d.x) >= lbl_8037F760[0]))
        tx = -lbl_80405FA8[0];
    else
        tx = (bx - o->x) / d.x;
    if (!(__builtin_fabs(d.y) >= lbl_8037F760[0]))
        ty = -lbl_80405FA8[0];
    else
        ty = (by - o->y) / d.y;
    if (!(__builtin_fabs(d.z) >= lbl_8037F760[0]))
        tz = -lbl_80405FA8[0];
    else
        tz = (bz - o->z) / d.z;
    int r = 0;
    int axis;
    float t;
    if (tx > ty) {
        if (tx > tz) {
            if (tx > lbl_8037F764[0])
                return 0;
            axis = 0;
            t = tx;
        } else
            goto zcase;
    } else if (ty > tz) {
        if (ty > lbl_8037F764[0])
            return 0;
        axis = 1;
        t = ty;
    } else {
    zcase:
        if (tz > lbl_8037F764[0])
            return 0;
        axis = 2;
        t = tz;
    }
    {
        Vec3f hit(o->x + d.x * t, o->y + d.y * t, o->z + d.z * t);
        Vec3f sc(d.x * t, d.y * t, d.z * t);
        *out = hit;
        float a, b, ca, cb;
        if (axis == 0) {
            a = out->y; ca = box[1]; b = out->z; cb = box[2];
        } else if (axis == 1) {
            a = out->x; ca = box[0]; b = out->z; cb = box[2];
        } else {
            a = out->x; ca = box[0]; b = out->y; cb = box[1];
        }
        if (!(__builtin_fabs(a - ca) > box[3]))
            r = __builtin_fabs(b - cb) <= box[3];
    }
    return r;
}
