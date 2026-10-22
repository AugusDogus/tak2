#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_80382B90[], lbl_80382B94[], lbl_80382B98[];
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
// out a5=1
extern "C" float fn_8026BBA8(char* o, Vec3f* p, Vec3f* a, Vec3f* b, F32* out)
{
    Vec3f ab(b->x - a->x, b->y - a->y, b->z - a->z);
    Vec3f ap(p->x - a->x, p->y - a->y, p->z - a->z);
    if (F(int, o, 0x10) == 0) {
        ab.y = lbl_80382B90[0];
        ap.y = lbl_80382B90[0];
    }
    Vec3f prod(ap.x * ab.x, ap.y * ab.y, ap.z * ab.z);
    float num = prod.x + prod.y + prod.z;
    float den = Len2(ab);
    float t;
    if (!(__builtin_fabs(den) >= lbl_80382B94[0]))
        t = lbl_80382B90[0];
    else
        t = num / den;
    if (!(t >= lbl_80382B90[0])) {
        if (out)
            *out = t;
        return Len2(ap);
    }
    if (t > lbl_80382B98[0]) {
        Vec3f v(p->x - b->x, p->y - b->y, p->z - b->z);
        if (F(int, o, 0x10) == 0)
            v.y = lbl_80382B90[0];
        if (out)
            *out = t;
        return Len2(v);
    }
    Vec3f q(ab.x * t + a->x, ab.y * t + a->y, ab.z * t + a->z);
    Vec3f d(p->x - q.x, p->y - q.y, p->z - q.z);
    if (F(int, o, 0x10) == 0)
        d.y = lbl_80382B90[0];
    if (out)
        *out = t;
    return Len2(d);
}
