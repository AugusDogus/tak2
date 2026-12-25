#include "port/types.h"
#include "math/vec.h"
// Collision box of the object (at +0x138): bounds and the length of the upper corner.
struct Aabb {
    Vec3f lo, hi;
    Aabb() {}
    void Set(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
};
struct Box {
    S32 kind;
    Aabb b;
    F32 radius;
    void Set(const Aabb& s) {
        b.Set(s.lo, s.hi);
        radius = b.hi.Length();
        Box unused;   // no code, only its stack slot remains
    }
};
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// The half size is reached through a checked pointer, as an upcast does.
static inline Vec3f& Deref(Vec3f* p) { return p ? *p : *(Vec3f*)0; }
struct Obj {
    char pad0[0x138];
    Box box;                // 0x138
    char pad158[0x394 - 0x158];
    Vec3f halfSize;         // 0x394
};
extern "C" void fn_80208090(Obj*);
// Sets the half size x and rebuilds the symmetric box.
extern "C" void fn_80205190(Obj* o, float a)
{
    Vec3f& h = Deref(&o->halfSize);
    h.x = a * 0.5f;
    Aabb b;
    b.hi = h;
    b.lo = Neg(h);
    o->box.Set(b);
    fn_80208090(o);
}
