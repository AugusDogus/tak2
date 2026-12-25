// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
extern "C" int fn_802FAB84(void* o, const void* seg, Vec3f* out);
struct Seg { Vec3f a, b;  const Vec3f& B() const { return b; } };
struct Item;
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clearOnFree;
    int Count() const { return count; }
    GP(T)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(T)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f Rows(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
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
    int Clip(const Vec3f& d, S32& f0, F32& t0, S32& f1, F32& t1, const Vec3f& o) const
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
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    int Hits(const Vec3f& start, const Vec3f& dir) const
    {
        Vec3f o = Rows(start - *pos, *rot);
        Vec3f d = Rows(dir, *rot);
        S32 f0, f1; F32 t0 = -3.39e38f, t1 = 3.39e38f;

        return box.Clip(d, f0, t0, f1, t1, o);
    }
};
struct Host { GP(Ring<Item>) parts; char pad4[0x70 - 4]; Obb obb; };
extern "C" int fn_802FEFA4(Host* h, const Seg* seg, Vec3f* out)
{
    Vec3f d = seg->b - seg->a;
    if (h->obb.Hits(seg->a, d)) {
        int n = h->parts->count;
        for (int i = 0; i < n; i++) {
            if (fn_802FAB84(h->parts->At(i), seg, &d)) {
                if (out) *out = d;
                return 1;
            }
        }
    }
    return 0;
}
