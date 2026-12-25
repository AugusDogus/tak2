// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=2
#include "port/types.h"
#include "math/vec.h"
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Aabb {
    Vec3f lo, hi;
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
struct Tuning {
    char p0[0x30];
    GP(Extents) ext;                     // +0x30
    char p34[0x74 - 0x34];
    GP(Extents) ext2;                    // +0x74
    void Bounds(Vec3f& a, Vec3f& b) const {
        a.Set(-ext->halfWidth, ext->yMin, ext->zMin);
        b.Set(ext->halfWidth, ext->yMax, ext->zMax);
    }
    void Bounds2(Vec3f& a, Vec3f& b) const {
        a.Set(-ext2->halfWidth, ext2->yMin, ext2->zMin);
        b.Set(ext2->halfWidth, ext2->yMax, ext2->zMax);
    }
};
struct Player {
    char p0[0x138];
    Box box;                             // +0x138
    char p158[0x22c - 0x158];
    Tuning tuning;                       // +0x22c
    char p2a4[0x334 - 0x2a4];
    Vec3f pos;                           // +0x334
    // recentres on the bounds
    void SetBounds(const Vec3f& a, const Vec3f& b) {
        pos = (a + b) * 0.5f;
        box.b.hi = (b - a) * 0.5f;
        box.b.lo = Neg(box.b.hi);
        box.UpdateRadius();
    }
};
// Bounds of a player that hold both of its body extents.
extern "C" void fn_8010FA04(Player* s)
{
    Vec3f lo1, hi1, lo2, hi2;
    s->tuning.Bounds2(lo1, hi1);
    s->tuning.Bounds(lo2, hi2);
    Vec3f lo = Min(lo1, lo2);
    Vec3f hi = Max(hi1, hi2);
    s->SetBounds(lo, hi);
}
