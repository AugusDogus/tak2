#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const U32 lbl_80406FB4, lbl_80406FB8, lbl_80406FBC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
}
struct RayBoxPair;
struct Rot : Mtx33 {
    Vec3f Row(int i) const
    {
        switch (i) {
        case 0:
        default: return Vec3f(m[0], m[1], m[2]);
        case 1: return Vec3f(m[3], m[4], m[5]);
        case 2: return Vec3f(m[6], m[7], m[8]);
        }
    }
};
static inline Vec3f Rows(const Vec3f& v, const Rot& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a)
{
    Vec3f v = a;
    float l = Self(v).Length();
    Self(v) *= 1.0f / l;
    return v;
}
// Clips [t0, t1] against one pair of box faces; f0 and f1 get the face numbers (axis * 2, + 1 for the positive side).
static inline void Put(S32& f, F32& t, int a, float v) { f = a; t = v; }
static inline int Slab(float d, float s, float h, int axis, S32& f0, F32& t0, S32& f1, F32& t1)
{
    if (!IsZero(d, __builtin_fabsf(s) + h)) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (!(lo > hi)) {
            if (lo > t1 || hi < t0) return 0;
            if (!(lo <= t0)) Put(f0, t0, axis * 2, lo);
            if (!(hi >= t1)) Put(f1, t1, axis * 2 + 1, hi);
        } else {
            if (hi > t1 || lo < t0) return 0;
            if (!(hi <= t0)) Put(f0, t0, axis * 2 + 1, hi);
            if (!(lo >= t1)) Put(f1, t1, axis * 2, lo);
        }
    } else {
        if (__builtin_fabsf(s) > h) return 0;
    }
    return 1;
}
struct Bounds {
    Vec3f lo, hi;
    const Vec3f& Hi() const { return hi; }
    int Clip(const Vec3f& o, const Vec3f& d, S32& f0, F32& t0, S32& f1, F32& t1) const
    {
        if (Slab(d.x, -o.x, Hi().x, 0, f0, t0, f1, t1) &&
            Slab(d.y, -o.y, Hi().y, 1, f0, t0, f1, t1) &&
            Slab(d.z, -o.z, Hi().z, 2, f0, t0, f1, t1)) return 1;
        return 0;
    }
};
struct Obb {
    S32 type;
    Bounds box;
    F32 radius;
    GP(Rot) rot;
    GP(Vec3f) pos;
    void FaceNormal(int face, Vec3f& n) const
    {
        if ((face & 1) == 0) n = -rot->Row((U32)face >> 1);
        else n = rot->Row((U32)face >> 1);
    }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(RayBoxPair) hits;
    int Has(U32 f) const { int r = 1; if (!(flags & f)) r = 0; return r; }
    Vec3f At(float s) const { return start + dir * s; }
    bool InRange(float s) const
    {
        switch (flags & lbl_80406FD0) {
        case 0: return false;
        case 1: return s >= t0;
        case 2: return s <= t1;
        default: return s >= t0 && s <= t1;
        }
    }
    bool Overlaps(float lo, float hi) const
    {
        if (!(lo <= hi)) { float t = lo; lo = hi; hi = t; }
        switch (flags & lbl_80406FD0) {
        case 0: return false;
        case 1: return hi >= t0;
        case 2: return lo <= t1;
        default: return hi >= t0 && lo <= t1 && t0 <= t1;
        }
    }
    int Nearer(float s) { if (!(s >= t1)) { t1 = s; return 1; } return 0; }
    int Farther(float s) { if (!(s <= t0)) { t0 = s; return 1; } return 0; }
};
struct Side { S32 face; F32 t; };
struct RayBoxPair {
    S32 p0[5];
    S32 kind;
    GP(Ray) ray;
    GP(Obb) box;
    U32 flags;
    S32 hit, in, out;
    Side enter, exit;   // box faces and ray parameters
    Vec3f pts[4];
    S32 linked;
    GP(RayBoxPair) next;
    F32 prevT;          // ray limit before this hit
    Vec3f point, normal;

    void SetPoint(float s) { point = ray->At(s); }
    void Clear() { hit = 0; in = 0; out = 0; }
    int Clip()
    {
        Vec3f o = Rows(ray->start - *box->pos, *box->rot);
        Vec3f d = Rows(ray->dir, *box->rot);
        enter.t = -3.39e38f;
        exit.t = 3.39e38f;
        return box->box.Clip(o, d, enter.face, enter.t, exit.face, exit.t);
    }
    void Link()
    {
        linked = 1;
        RayBoxPair* old = ray->hits;
        ray->hits = this;
        next = old;
    }
};
// Ray against oriented box: slab test in box space, range check by ray kind, then the hit record (point, normal, linked into the
// ray's hit list) for nearest (0x10), farthest (0x20) or any (0x30) queries.
extern "C" void fn_802250D8(RayBoxPair* p)
{
    p->flags |= 1;
    if (!p->Clip() || !p->ray->Overlaps(p->enter.t, p->exit.t)) {
        p->Clear();
        return;
    }
    p->hit = 1;
    p->in = p->ray->Has(lbl_80406FB4) && p->ray->InRange(p->enter.t);
    p->out = p->ray->Has(lbl_80406FB8) && p->ray->InRange(p->exit.t);
    switch (p->ray->flags & lbl_80406FD8) {
    case 0x10:
        p->prevT = p->ray->t1;
        if (p->in) {
            if (!p->ray->Nearer(p->enter.t)) return;
            p->SetPoint(p->enter.t);
            p->box->FaceNormal(p->enter.face, p->normal);
        } else if (p->out && p->ray->Nearer(p->exit.t)) {
            p->SetPoint(p->exit.t);
            p->box->FaceNormal(p->exit.face, p->normal);
        } else if ((p->ray->flags & lbl_80406FD4) == lbl_80406FBC && p->ray->Nearer(p->ray->t0)) {
            p->SetPoint(p->ray->t0);
            p->normal = -Unit(p->ray->dir);
        } else
            return;
        p->Link();
        break;
    case 0x20:
        p->prevT = p->ray->t0;
        if (p->out) {
            if (!p->ray->Farther(p->exit.t)) return;
            p->SetPoint(p->exit.t);
            p->box->FaceNormal(p->exit.face, p->normal);
        } else if (p->in && p->ray->Farther(p->enter.t)) {
            p->SetPoint(p->enter.t);
            p->box->FaceNormal(p->enter.face, p->normal);
        } else if ((p->ray->flags & lbl_80406FD4) == lbl_80406FBC && p->ray->Farther(p->ray->t1)) {
            p->SetPoint(p->ray->t1);
            p->normal = Unit(p->ray->dir);
        } else
            return;
        p->Link();
        break;
    case 0x30:
        if (!p->ray->hits) p->Link();
        return;
    case 0:
        return;
    default:
        p->Clear();
        return;
    }
}
