#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80405FA8;
struct Cube { Vec3f c; F32 ext; };
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
// Face of the cube through which the segment p..q leaves: 0..2 for +x, +y, +z, 3..5 for -x, -y, -z.
extern "C" int fn_8021E284(Cube* b, Vec3f* p, Vec3f* q)
{
    Vec3f d = *q - *p;
    int px = d.x > 0.0f;
    int py = Y(d) > 0.0f;
    int pz = Z(d) > 0.0f;
    float bx, by, bz;
    if (px) bx = b->c.x + b->ext;
    else bx = b->c.x - b->ext;
    if (py) by = b->c.y + b->ext;
    else by = b->c.y - b->ext;
    if (pz) bz = b->c.z + b->ext;
    else bz = b->c.z - b->ext;
    if (!(__builtin_fabsf(d.x) >= 1e-7f)) d.x = 0.0f;
    if (!(__builtin_fabsf(Y(d)) >= 1e-7f)) SetY(d, 0.0f);
    if (!(__builtin_fabsf(Z(d)) >= 1e-7f)) SetZ(d, 0.0f);
    float tx, ty, tz;
    if (d.x != 0.0f) tx = (bx - p->x) / d.x;
    else tx = lbl_80405FA8;
    if (Y(d) != 0.0f) ty = (by - p->y) / Y(d);
    else ty = lbl_80405FA8;
    if (Z(d) != 0.0f) tz = (bz - p->z) / Z(d);
    else tz = lbl_80405FA8;
    if (!(tx >= ty)) {
        if (!(tx >= tz)) { if (!px) return 3; return 0; }
    } else if (!(ty >= tz)) return py ? 1 : 4;
    return pz ? 2 : 5;
}
