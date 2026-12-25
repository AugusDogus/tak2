#include "port/types.h"
#include "math/vec.h"
struct Range { Vec3f lo, hi; };
struct Bound {
    S32 type;
    Vec3f lo, hi;
    F32 radius;
    static void Copy(Vec3f& d, const Vec3f& s) { d = s; }
    void Set(const Range& r)
    {
        { Vec3f a, b, c; }                  // unused; the original frame has 48 bytes here that nothing touches
        Copy(lo, r.lo);
        Copy(hi, r.hi);
        radius = hi.Length();
    }
};
struct Mat3 : Mtx33 {
    // Diagonal scale matrix.
    Mat3(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
struct O {
    char p0[0x34];
    Vec3f pos;          // 0x34
    Mtx33 rot;          // 0x40
    char p64[0x138 - 0x64];
    Bound bound;        // 0x138
    char p158[0x270 - 0x158];
    S32 f270;
    char p274[0x27c - 0x274];
    Vec3f world;        // 0x27c
    Vec3f local;        // 0x288
    Vec3f offset;       // 0x294
    char p2a0[0x2c4 - 0x2a0];
    Vec3f scale;        // 0x2c4
    char p2d0[0x394 - 0x2d0];
    Vec3f size;         // 0x394, half size
    void Xf(Vec3f& d, const Vec3f& v) const { d = v * rot + pos; }
};
inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
inline void Mul(Vec3f& d, const Vec3f& a, const Vec3f& b) { d.Set(a.x * b.x, a.y * b.y, a.z * b.z); }
extern "C" void fn_80207E18(O*);
// Rebuilds the bounds and the centre from the scale.
extern "C" void fn_80208090(O* o)
{
    Range r;
    Mul(r.hi, o->size, o->scale);
    r.lo = Neg(r.hi);
    o->bound.Set(r);
    o->local = o->offset * Mat3(o->scale);
    if (o->f270 == 0) o->Xf(o->world, o->local);
    fn_80207E18(o);
}
