#include "port/types.h"
#include "math/vec.h"
inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
struct Capsule {
    F32 radius;
    Vec3f lo, hi;       // the two ends around the centre
    F32 half;           // half length
};
struct O {
    char pad[0x138];
    Capsule shape;      // 0x138
    char pad2[0x27c - 0x158];
    Vec3f mid;          // 0x27c
    char pad3[0x428 - 0x288];
    Vec3f a, b;         // 0x428, 0x434
    const Vec3f& B() const { return b; }
    const Vec3f& A() const { return a; }
};
// Fits the capsule between the two end points: centre, half axis (with a margin of 0.5) and half length.
extern "C" void fn_8020041C(O* o)
{
    o->mid = (o->A() + o->B()) * 0.5f;
    Capsule& s = o->shape;
    s.hi.Set(0.5f, 0.5f, 0.5f);
    s.hi += o->b - o->mid;
    s.lo = -s.hi;
    s.half = s.hi.Length();
}
