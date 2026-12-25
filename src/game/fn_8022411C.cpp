#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const U32 lbl_80406FB4, lbl_80406FB8, lbl_80406FBC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
}
struct RayBox;
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }

struct Box {
    Vec3f pos, half;
    const Vec3f& Half() const { return half; }
};
struct BoxShape {
    S32 type;
    Box box;
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(RayBox) hit;
    static bool Has(U32 v, U32 f) { return (v & f) != 0; }
    void At(float s, Vec3f& out) const { out = start + dir * s; }
    bool InRange(float s) const
    {
        switch (flags & lbl_80406FD0) {
        case 0: return false;
        case 1: return s >= t0;
        case 2: return s <= t1;
        default: return s >= t0 && s <= t1;
        }
    }
    bool InRange(float a, float b) const
    {
        if (!(a <= b)) {
            float t = a;
            a = b;
            b = t;
        }
        switch (flags & lbl_80406FD0) {
        case 0: return false;
        case 1: return b >= t0;
        case 2: return a <= t1;
        default: return b >= t0 && a <= t1 && t0 <= t1;
        }
    }
    bool Hits(U32 side, const F32& s) const { return Has(flags, side) && InRange(s); }
    bool Solid() const { return (flags & lbl_80406FD4) == lbl_80406FBC; }
    bool Nearer(float s) { if (!(s >= t1)) { t1 = s; return true; } return false; }
    bool Farther(float s) { if (!(s <= t0)) { t0 = s; return true; } return false; }
};

// One axis of the box: clips [t0, t1] and records the faces (axis * 2: low side, axis * 2 + 1: high side).
static inline bool Slab(float s, float d, float h, int axis, U32& f0, F32& t0, U32& f1, F32& t1)
{
    float a = -s;
    if (!IsZero(d, __builtin_fabsf(a) + h)) {
        float tmin = (a - h) / d;
        float tmax = (a + h) / d;
        if (!(tmin > tmax)) {
            if (tmin > t1 || tmax < t0) return false;
            if (!(tmin <= t0)) { f0 = axis * 2; t0 = tmin; }
            if (!(tmax >= t1)) { f1 = axis * 2 + 1; t1 = tmax; }
        } else {
            if (tmax > t1 || !(tmin >= t0)) return false;
            if (!(tmax <= t0)) { f0 = axis * 2 + 1; t0 = tmax; }
            if (!(tmin >= t1)) { f1 = axis * 2; t1 = tmin; }
        }
    } else {
        if (__builtin_fabsf(a) > h) return false;
    }
    return true;
}
static inline bool Clip(const Vec3f& s, const Vec3f& d, const Box& b, U32& f0, F32& t0, U32& f1, F32& t1)
{
    t0 = -3.39e38f;
    t1 = 3.39e38f;
    if (Slab(s.x, d.x, b.Half().x, 0, f0, t0, f1, t1)
        && Slab(s.y, d.y, b.Half().y, 1, f0, t0, f1, t1)
        && Slab(s.z, d.z, b.Half().z, 2, f0, t0, f1, t1)) return true;
    return false;
}
static inline void FaceNormal(U32 face, Vec3f& out)
{
    Vec3f n;
    switch (face) {
    case 0: n.Set(-1.0f, 0.0f, 0.0f); break;
    case 1: n.Set(1.0f, 0.0f, 0.0f); break;
    case 2: n.Set(0.0f, -1.0f, 0.0f); break;
    case 4: n.Set(0.0f, 0.0f, -1.0f); break;
    case 5: n.Set(0.0f, 0.0f, 1.0f); break;
    case 3:
    default: n.Set(0.0f, 1.0f, 0.0f); break;
    }
    out = n;
}

struct RayBox {
    char p0[0x18];
    GP(Ray) ray;
    GP(BoxShape) shape;
    U32 flags;
    S32 hit, in0, in1;
    U32 face0;
    F32 t0;
    U32 face1;
    F32 t1;
    char p40[0x18];
    S32 best;
    GP(RayBox) prev;
    F32 oldT;
    Vec3f pos, nrm;
    void Clear() { hit = 0; in0 = 0; in1 = 0; }
    void Link() { best = 1; RayBox* p = ray->hit; ray->hit = this; prev = p; }
};

// Ray against an axis-aligned box centred on the ray's origin: entry and exit, then the nearest or farthest hit of the ray.
extern "C" void fn_8022411C(RayBox* o)
{
    o->flags |= 1;
    if (Clip(o->ray->start, o->ray->dir, o->shape->box, o->face0, o->t0, o->face1, o->t1) && o->ray->InRange(o->t0, o->t1)) {
        o->hit = 1;
        o->in0 = o->ray->Hits(lbl_80406FB4, o->t0);
        o->in1 = o->ray->Hits(lbl_80406FB8, o->t1);
        switch (o->ray->flags & lbl_80406FD8) {
        case 0:
            return;
        case 0x10:
            o->oldT = o->ray->t1;
            if (o->in0) {
                if (!o->ray->Nearer(o->t0)) return;
                o->ray->At(o->t0, o->pos);
                FaceNormal(o->face0, o->nrm);
            } else if (o->in1 && o->ray->Nearer(o->t1)) {
                o->ray->At(o->t1, o->pos);
                FaceNormal(o->face1, o->nrm);
            } else {
                if (!o->ray->Solid() || !o->ray->Nearer(o->ray->t0)) return;
                o->ray->At(o->ray->t0, o->pos);
                o->nrm = -Unit(o->ray->dir);
            }
            o->Link();
            return;
        case 0x20:
            o->oldT = o->ray->t0;
            if (o->in1) {
                if (!o->ray->Farther(o->t1)) return;
                o->ray->At(o->t1, o->pos);
                FaceNormal(o->face1, o->nrm);
            } else if (o->in0 && o->ray->Farther(o->t0)) {
                o->ray->At(o->t0, o->pos);
                FaceNormal(o->face0, o->nrm);
            } else {
                if (!o->ray->Solid() || !o->ray->Farther(o->ray->t1)) return;
                o->ray->At(o->ray->t1, o->pos);
                o->nrm = Unit(o->ray->dir);
            }
            o->Link();
            return;
        case 0x30:
            if (!o->ray->hit) o->Link();
            return;
        default:
            o->Clear();
            return;
        }
    } else
        o->Clear();
}
