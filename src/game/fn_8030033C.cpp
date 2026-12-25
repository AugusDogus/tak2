// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_RANDDATA=1
#include "port/types.h"
#include "math/vec.h"
struct Surface;
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clearOnFree;
    int Count() const { return count; }
    GP(T)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(T)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; Self(r).Set(a.y * b.z - b.y * a.z, -(a.x * b.z - b.x * a.z), a.x * b.y - b.x * a.y); return r; }
// One Ref() more than Length(): keeps the address of the squares in a register over the loop.
static inline float Len(const Vec3f& v) { return fn_8018CF54((v * v).Ref().Ref().Sum()); }
static inline Vec3f Rows(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
static inline bool Small(float v, float eps) { return __builtin_fabsf(v) < eps; }
struct Box {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    int Contains(const Vec3f& p) const
    {
        int r = 0;
        if (!(p.x < Lo().x) && !(p.x > Hi().x) && !(p.y < Lo().y) && !(p.y > Hi().y) && !(p.z < Lo().z) && p.z <= Hi().z) r = 1;
        return r;
    }
};
// Oriented box.
struct Obb {
    S32 type;
    Box box;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    int Contains(const Vec3f& w) const { Vec3f p = Rows(w - *pos, *rot); return box.Contains(p); }
};
struct Pool;
extern "C" char lbl_803736A8[], lbl_80344EA0[];
// Overlap query of two oriented boxes.
struct Pooled {
    GP(Pool) pool; S32 link[3]; GP(char) vt;
    Pooled() { vt = lbl_80344EA0; pool = 0; }
    ~Pooled() { vt = lbl_80344EA0; }
};
struct Pair : Pooled {
    S32 kind; GP(Obb) a; GP(Obb) b;
    Pair(int k, Obb* x, Obb* y) { vt = lbl_803736A8; kind = k; a = x; b = y; }
};
struct Pair3 : Pair {
    U32 flags; S32 hit; Vec3f pts[48]; char pad[0x3e0 - 0x28 - 48 * 12];
    Pair3(Obb* x, Obb* y) : Pair(3, x, y) { flags = 0; }
};
// Something that moves in the water.
struct Floater {
    char pad[0x10];
    F32 weight, topSpeed;
    virtual const Vec3f& Pos();
    virtual Obb* Shape();
    virtual const Vec3f& Vel();
};
struct Water {
    GP(Ring<Surface>) parts;
    char pad4[0x70 - 4];
    Obb obb;                   // +0x70
    char pad98[0x144 - 0x98];
    GP(Ring<Floater>) floaters;
    char pad148[0x158 - 0x148];
    F32 dt;
    char pad15c[0x28c - 0x15c];
    F32 push, lag;
    S32 wakes;                 // +0x294 first word of the wake list
    char pad298[0x2b4 - 0x298];
    F32 along, across, minSpeed, wakeLag;
};
extern "C" {
extern S32 lbl_80405980;
int fn_8022961C(Pair*);
void fn_802FC504(Surface*, Vec3f*, float);
void fn_802FFC48(Water*, Vec3f, Vec3f, float);
}
extern "C" void fn_8030033C(Water* o)
{
    int n = o->parts->count;
    int m = o->floaters->count;
    if (o->dt == 0.0f || n == 0) return;
    lbl_80405980 = lbl_80405980 ^ 1;
    for (int i = 0; i < m; i++) {
        Floater* f = o->floaters->At(i);
        if (f->weight == 0.0f) continue;
        Vec3f p = f->Pos();
        int inside = o->obb.Contains(p);
        Pair3 pair(&o->obb, f->Shape());
        int hit = fn_8022961C(&pair);
        if (!inside && !hit) continue;
        {
            Vec3f v = f->Vel();
            v.y *= 3.0f;
            float s = Clamp(Len(v) / f->topSpeed, 0.0f, 1.0f) * f->weight;
            p -= v * o->lag;
            float w = s * o->push;
            if (!Small(w, 1e-7f)) {
                for (int j = 0; j < n; j++) fn_802FC504(o->parts->At(j), &p, w);
            }
        }
        if (o->wakes && hit) {
            Vec3f dir = f->Vel();
            SetY(dir, 0.0f);
            float t = Clamp(dir.Length() / f->topSpeed, 0.0f, 1.0f);
            if (t > o->minSpeed) {
                p = f->Pos();
                p -= dir * o->wakeLag;
                Vec3f up; Self(up).Set(0.0f, 1.0f, 0.0f);
                Vec3f side = Cross(dir, up) * t * o->across;
                Vec3f ahead = dir * (1.0f - t) * o->along;
                fn_802FFC48(o, p, side + ahead, t);
                fn_802FFC48(o, p, -side + ahead, t);
            }
        }
    }
}
