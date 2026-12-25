// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=2
// ppcdiff-sweep: prange=0x9210001c:0:63 PPC_POKE=a1+0x18=0x92100000,a1+0x1c=0x92100400 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-sweep: prange=0x9210001c:0:63 PPC_POKE=a1+0x18=0x92100000,a1+0x1c=0x92100400 PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const U32 lbl_80406FB4, lbl_80406FB8, lbl_80406FBC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct RayHit;
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(RayHit) owner;
    static bool Has(U32 v, U32 f) { return (v & f) != 0; }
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
    // Does the parameter interval a..b (any order) meet the window t0..t1?
    bool Overlaps(float a, float b) const
    {
        if (a > b) {
            float s = a;
            a = b;
            b = s;
        }
        switch (flags & lbl_80406FD0) {
        case 0: return false;
        case 1: return b >= t0;
        case 2: return a <= t1;
        default: return b >= t0 && a <= t1 && t0 <= t1;
        }
    }
    bool Nearer(float s) { if (!(s >= t1)) { t1 = s; return true; } return false; }
    bool Farther(float s) { if (!(s <= t0)) { t0 = s; return true; } return false; }
};
struct Sphere {
    S32 type;
    Vec3f c;
    F32 radius;
};
// Ray against sphere: both roots, and the contact kept for the ray's mode.
struct RayHit {
    char p0[0x18];
    GP(Ray) ray;
    GP(Sphere) sphere;
    U32 state;
    S32 hit;
    S32 farOk, nearOk;      // each root allowed by the flags and inside the window
    F32 tFar, tNear;
    char p38[0x68 - 0x38];
    S32 found;
    GP(RayHit) prevOwner;
    F32 prevT;
    Vec3f pos, normal;

    void Clear() { hit = 0; farOk = 0; nearOk = 0; }
    void Link()
    {
        found = 1;
        RayHit* prev = ray->owner;
        ray->owner = this;
        prevOwner = prev;
    }
    void SetPos(float t) { pos = ray->At(t); }
    void SetNormal() { normal = ((pos - sphere->c) * (1.0f / sphere->radius)).Ref(); }
};
// Clips the ray with the sphere. Mode 0x10 keeps the nearest contact, 0x20 the farthest, 0x30 only links the record.
extern "C" void fn_8022615C(RayHit* o)
{
    o->state |= 1;
    Vec3f d = o->ray->start - o->sphere->c;
    float a = Dot(o->ray->dir, o->ray->dir);
    float b = Dot(d.Ref(), o->ray->dir);
    float r = o->sphere->radius;
    float c = Dot(d.Ref(), d.Ref());
    float disc = b * b + r * r - a * c;
    if (disc < 0.0f) goto fail;
    disc = fn_8018CF54(disc);
    o->tFar = disc - b;
    o->tNear = -disc - b;
    if (IsZero(a, o->tFar)) goto fail;
    o->tFar = o->tFar / a;
    if (IsZero(a, o->tNear)) goto fail;
    o->tNear = o->tNear / a;
    if (!o->ray->Overlaps(o->tFar, o->tNear)) goto fail;
    o->hit = 1;
    o->farOk = Ray::Has(o->ray->flags, lbl_80406FB4) && o->ray->InRange(o->tFar);
    o->nearOk = Ray::Has(o->ray->flags, lbl_80406FB8) && o->ray->InRange(o->tNear);
    switch (o->ray->flags & lbl_80406FD8) {
    case 0:
        return;
    case 0x10:
        o->prevT = o->ray->t1;
        if (o->farOk) {
            if (!o->ray->Nearer(o->tFar)) return;
            o->SetPos(o->tFar);
        } else if (o->nearOk && o->ray->Nearer(o->tNear)) o->SetPos(o->tNear);
        else {
            if ((o->ray->flags & lbl_80406FD4) != lbl_80406FBC || !o->ray->Nearer(o->ray->t0)) return;
            o->SetPos(o->ray->t0);
        }
        o->SetNormal();
        o->Link();
        break;
    case 0x20:
        o->prevT = o->ray->t0;
        if (o->nearOk) {
            if (!o->ray->Farther(o->tNear)) return;
            o->SetPos(o->tNear);
        } else if (o->farOk && o->ray->Farther(o->tFar)) o->SetPos(o->tFar);
        else {
            if ((o->ray->flags & lbl_80406FD4) != lbl_80406FBC || !o->ray->Farther(o->ray->t1)) return;
            o->SetPos(o->ray->t1);
        }
        o->SetNormal();
        o->Link();
        break;
    case 0x30:
        if (!o->ray->owner) o->Link();
        break;
    default:
        goto fail;
    }
    return;
fail:
    o->Clear();
}
