#include "port/types.h"
#include "math/vec.h"
extern "C" F32 kFloatMax;
struct Cube { Vec3f c; F32 ext; };
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
// Exit point of the segment p..q from the cube grown by margin.
// out a4=3
extern "C" int fn_8021DF08(float margin, Cube* b, Vec3f* p, Vec3f* q, Vec3f* out)
{
    Vec3f d = *q - *p;
    float e = b->ext + margin;
    float bx, by, bz;
    if (d.x > 0.0f) bx = b->c.x + e;
    else bx = b->c.x - e;
    if (Y(d) > 0.0f) by = b->c.y + e;
    else by = b->c.y - e;
    if (Z(d) > 0.0f) bz = b->c.z + e;
    else bz = b->c.z - e;
    float tx, ty, tz;
    if (!(__builtin_fabsf(d.x) >= 1e-7f)) tx = kFloatMax;
    else tx = (bx - p->x) / d.x;
    if (!(__builtin_fabsf(Y(d)) >= 1e-7f)) ty = kFloatMax;
    else ty = (by - p->y) / Y(d);
    if (!(__builtin_fabsf(Z(d)) >= 1e-7f)) tz = kFloatMax;
    else tz = (bz - p->z) / Z(d);
    if (!(tx >= ty)) {
        if (!(tx >= tz)) {
            if (tx < 0.0f) return 0;
            *out = *p + d * tx;
            int r = 0;
            if (!(__builtin_fabsf(out->y - b->c.y) > b->ext)) r = __builtin_fabsf(out->z - b->c.z) <= b->ext;
            return r;
        }
    } else if (!(ty >= tz)) {
        if (ty < 0.0f) return 0;
        *out = *p + d * ty;
        int r = 0;
        if (!(__builtin_fabsf(out->x - b->c.x) > b->ext)) r = __builtin_fabsf(out->z - b->c.z) <= b->ext;
        return r;
    }
    if (tz < 0.0f) return 0;
    *out = *p + d * tz;
    int r = 0;
    if (!(__builtin_fabsf(out->x - b->c.x) > b->ext)) r = __builtin_fabsf(out->y - b->c.y) <= b->ext;
    return r;
}
