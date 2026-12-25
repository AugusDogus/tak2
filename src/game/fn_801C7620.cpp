// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
// Direction of the segment a -> b, copied member by member (d.y and d.z are used from registers).
static inline void Dir(Vec3f& d, const Vec3f& s) { d.x = s.x; d.y = s.y; d.z = s.z; }
// Points where the line a + t * d crosses the plane x = k / z = k.
static inline void HitX(const Vec3f& d, const Vec3f* a, float k, Vec3f* o)
{
    float t = (k - a->x) / d.x;
    o->Set(k, d.y * t + a->y, d.z * t + a->z);
}
static inline void HitZ(const Vec3f& d, const Vec3f* a, float k, Vec3f* o)
{
    float t = (k - a->z) / d.z;
    o->Set(d.x * t + a->x, d.y * t + a->y, k);
}
// p is a rectangle x0, z0, x1, z1.
static inline bool InX(const F32* p, float x) { return x >= p[0] && x <= p[2]; }
static inline bool InZ(const F32* p, float z) { return z >= p[1] && z <= p[3]; }
// The crossing of x = kx or z = kz that comes later / earlier on the line.
static inline void HitMax(const Vec3f& d, const Vec3f* a, float kx, float kz, Vec3f* o)
{
    float tx = (kx - a->x) / d.x;
    float tz = (kz - a->z) / d.z;
    if (tx > tz) o->Set(kx, d.y * tx + a->y, d.z * tx + a->z);
    else o->Set(d.x * tz + a->x, d.y * tz + a->y, kz);
}
static inline void HitMin(const Vec3f& d, const Vec3f* a, float kx, float kz, Vec3f* o)
{
    float tx = (kx - a->x) / d.x;
    float tz = (kz - a->z) / d.z;
    if (tx < tz) o->Set(kx, d.y * tx + a->y, d.z * tx + a->z);
    else o->Set(d.x * tz + a->x, d.y * tz + a->y, kz);
}
// Ray (a -> b) against the plane z = p[1] bounded by x in [p[0], p[2]]: o1 = hit on that plane; when it lies inside
// the x range, o2 = hit on the x = p[0] edge.
extern "C" int fn_801C7620(const F32* p, const Vec3f* a, const Vec3f* b, Vec3f* o1, Vec3f* o2)
{
    Vec3f d;
    Dir(d, *b - *a);
    int hit;
    HitZ(d, a, p[1], o1);
    if (InX(p, o1->x)) {
        HitX(d, a, p[0], o2);
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}
