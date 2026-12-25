#include "port/types.h"
#include "math/vec.h"
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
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
// Moves the low y side of the player's bounds to k, limited by the body extents (never outwards), and returns the resulting side.
extern "C" float fn_801107DC(Player* s, float k)
{
    Vec3f lo, hi;
    s->Bounds(lo, hi);
    if (!(k <= Y(lo))) {
        if (!(k <= s->ext->yMin)) {
            if (Y(lo) > s->ext->yMin) return Y(lo);
            SetY(lo, s->ext->yMin);
        } else {
            SetY(lo, k);
        }
        s->SetBounds(lo, hi);
    }
    return Y(lo);
}
