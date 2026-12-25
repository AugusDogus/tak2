// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x40000000 PPC_ARGS=f1=-0.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x3f000000 PPC_ARGS=f1=0.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x40000000 PPC_ARGS=f1=-1.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0x40000000 PPC_ARGS=f1=-3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0xc0000000 PPC_ARGS=f1=1.5
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0xbf000000 PPC_ARGS=f1=3.0
// ppcdiff-run: --sane PPC_POKE=a1+0x33c=0,a1+0x150=0x3f800000,a1+0x25c=0x92100000,0x92100004=0xc0000000 PPC_ARGS=f1=0.5
#include "port/types.h"
#include "math/vec.h"
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Aabb {
    Vec3f lo, hi;
    void At(const Vec3f& p, Vec3f& a, Vec3f& b) const { a = p + lo; b = p + hi; }
};
// Collision box: symmetric bounds and the length of the half size.
struct Box {
    S32 kind;
    Aabb b;
    F32 radius;
    void UpdateRadius() { radius = b.hi.Length(); }
};
// Room the body has around the player's position.
struct Extents {
    F32 halfWidth, zMax, zMin, yMax, yMin;
};
struct Player {
    char p0[0x138];
    Box box;                             // +0x138
    char p158[0x25c - 0x158];
    GP(Extents) ext;                     // +0x25c
    char p260[0x334 - 0x260];
    Vec3f pos;                           // +0x334
    void Bounds(Vec3f& a, Vec3f& b) const { const Aabb& c = box.b; c.At(pos, a, b); }
    // recentres on the bounds
    void SetBounds(const Vec3f& a, const Vec3f& b) {
        pos = (a + b) * 0.5f;
        box.b.hi = (b - a) * 0.5f;
        box.b.lo = Neg(box.b.hi);
        box.UpdateRadius();
    }
};
// Moves the high z side of the player's bounds to k, limited by the body extents, and returns the resulting side.
extern "C" float fn_80110594(Player* s, float k)
{
    Vec3f lo, hi;
    s->Bounds(lo, hi);
    if (!(k >= Z(hi)) && !(k >= s->ext->zMax)) {
        if (Z(hi) < s->ext->zMax) return Z(hi);
        SetZ(hi, s->ext->zMax);
    } else {
        SetZ(hi, k);
    }
    s->SetBounds(lo, hi);
    return Z(hi);
}
