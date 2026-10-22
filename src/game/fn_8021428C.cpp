#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037EFEC[];
float fn_8018CF54(float);
void fn_802141CC(Vec3f*, Vec3f*, Vec3f*, Vec3f*, void*);
}
static inline int Tiny(float x, float one)
{
    union { float f; int i; } u, k;
    u.f = x;
    k.f = one;
    unsigned e = ((unsigned)u.i >> 23) & 0xff;
    if (e != 0)
        return !((unsigned)(e + 0x7f) > (((unsigned)k.i >> 23) & 0xff));
    return 1;
}
static inline float Len2(const Vec3f& w)
{
    Vec3f sq(w.x * w.x, w.y * w.y, w.z * w.z);
    return sq.x + sq.y + sq.z;
}
extern "C" void fn_8021428C(Vec3f* a, Vec3f* b, Vec3f* c, void* extra)
{
    Vec3f dir = *a;
    Vec3f d0(dir.x - b->x, dir.y - b->y, dir.z - b->z);
    dir = d0;
    float len = fn_8018CF54(Len2(dir));
    if (!Tiny(len, lbl_8037EFEC[0])) {
        float inv = lbl_8037EFEC[0] / len;
        Vec3f n(dir.x * inv, dir.y * inv, dir.z * inv);
        dir = n;
    }
    Vec3f r = *c;
    Vec3f pr(c->x * dir.x, c->y * dir.y, c->z * dir.z);
    float dot = pr.x + pr.y + pr.z;
    Vec3f pj(dir.x * dot, dir.y * dot, dir.z * dot);
    Vec3f r0(r.x - pj.x, r.y - pj.y, r.z - pj.z);
    r = r0;
    float len2 = fn_8018CF54(Len2(r));
    if (!Tiny(len2, lbl_8037EFEC[0])) {
        float inv = lbl_8037EFEC[0] / len2;
        Vec3f n(r.x * inv, r.y * inv, r.z * inv);
        r = n;
    }
    Vec3f x(r.y * dir.z - dir.y * r.z, dir.x * r.z - r.x * dir.z, r.x * dir.y - dir.x * r.y);
    Vec3f xx = x;
    fn_802141CC(&xx, &r, &dir, a, extra);
}
