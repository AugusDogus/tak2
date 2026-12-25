#include "port/types.h"
#include "math/vec.h"
struct Box {
    Vec3f lo, hi;
};
struct Emitter {
    U32 id;
    U32 flags;
    S32 kind;
    U16 tex;
    GP(Vec3f) anchor;
    Vec3f pos;
    Vec3f boxPos;
    char pad2c[0xc8 - 0x2c];
    F32 margin;
    F32 maxY;
    Box box;
    Vec3f carry;
};
extern "C" float fn_802955AC(Emitter* e, int side, Box* b, float carry);  // fills a box with particles
inline bool operator==(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline float Min(float a, float b) { if (b < a) return b; return a; } static inline float Max(float a, float b) { if (b > a) return b; return a; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

// Rain-like emitter: fills a box around the anchor with particles. When the anchor moved, only the slabs that are new
// since the last frame are filled; the unused fraction of a particle is carried over per axis.
extern "C" void fn_80295050(Emitter* e, int side)
{
    if (*e->anchor == e->boxPos) return;
    Vec3f ext(e->margin, e->margin, e->margin);
    Box now;
    e->flags |= 0x400;
    now.hi = *e->anchor + ext;
    now.lo = *e->anchor - ext;
    now.hi.y = Min(now.hi.y, e->maxY);
    now.lo.y = Min(now.lo.y, e->maxY);
    if (e->flags & 0x800) {
        fn_802955AC(e, side, &now, 0.0f);
        e->flags &= ~0x800;
        Zero(e->carry);
    } else {
        Box rest = now;
        if (Y(now.hi) > Y(e->box.hi)) {
            Box b = rest;
            b.lo.y = Max(Y(e->box.hi), b.lo.y);
            SetY(e->carry, fn_802955AC(e, side, &b, Y(e->carry)));
            rest.hi.y = Y(e->box.hi);
        }
        if (Y(now.lo) < Y(e->box.lo)) {
            Box b = rest;
            b.hi.y = Min(Y(e->box.lo), b.hi.y);
            SetY(e->carry, fn_802955AC(e, side, &b, Y(e->carry)));
            rest.lo.y = Y(e->box.lo);
        }
        if (now.hi.x > e->box.hi.x) {
            Box b = rest;
            b.lo.x = Max(e->box.hi.x, b.lo.x);
            e->carry.x = fn_802955AC(e, side, &b, e->carry.x);
            rest.hi.x = e->box.hi.x;
        }
        if (now.lo.x < e->box.lo.x) {
            Box b = rest;
            b.hi.x = Min(b.hi.x, e->box.lo.x);
            e->carry.x = fn_802955AC(e, side, &b, e->carry.x);
            rest.lo.x = e->box.lo.x;
        }
        if (Z(now.hi) > Z(e->box.hi)) {
            Box b = rest;
            b.lo.z = Max(b.lo.z, Z(e->box.hi));
            SetZ(e->carry, fn_802955AC(e, side, &b, Z(e->carry)));
            rest.hi.z = Z(e->box.hi);
        }
        if (Z(now.lo) < Z(e->box.lo)) {
            Box b = rest;
            b.hi.z = Min(b.hi.z, Z(e->box.lo));
            SetZ(e->carry, fn_802955AC(e, side, &b, Z(e->carry)));
            rest.lo.z = Z(e->box.lo);
        }
    }
    e->box = now;
    e->boxPos = *e->anchor;
}
