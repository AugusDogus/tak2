// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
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
// As HitMax: 1 if the point is on z = kz, 0 if it is on x = kx.
static inline int HitFar(const Vec3f& d, const Vec3f* a, float kx, float kz, Vec3f* o)
{
    float tx = (kx - a->x) / d.x;
    float tz = (kz - a->z) / d.z;
    if (tx > tz) {
        o->Set(kx, d.y * tx + a->y, d.z * tx + a->z);
        return 0;
    }
    o->Set(d.x * tz + a->x, d.y * tz + a->y, kz);
    return 1;
}
static inline bool On(const F32* p, const Vec3f* v, int onZ)
{
    if (!onZ) return InZ(p, v->z);
    return InX(p, v->x);
}
// Clip the segment P->Q to the rectangle lim (x0, z0, x1, z1): hit = entry through the low planes
// (0 if outside the other axis' range), end = exit through the high planes.
extern "C" int fn_801C74A0(const F32* p, const Vec3f* a, const Vec3f* b, Vec3f* o1, Vec3f* o2)
{
    Vec3f d;
    Dir(d, *b - *a);
    int onZ = HitFar(d, a, p[0], p[1], o1);
    if (!On(p, o1, onZ)) return 0;
    HitMin(d, a, p[2], p[3], o2);
    return 1;
}
