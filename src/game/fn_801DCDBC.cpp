#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802AB5A4(void* o, int ch, float v);
}
struct M33 { F32 m[9]; Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); } };
struct Block { char p0[0x40]; M33 rot; };
struct Owner { char p0[0xc8]; GP(Block) block; };
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
// Pushes the owner's forward direction (third row of the matrix at +0x40) normalised and scaled by the float argument.
extern "C" void fn_801DCDBC(Owner* o, int ch)
{
    Vec3f v;
    Block* b = o->block;
    float s = fn_802AB6B8(o, ch);
    v = Unit(b->rot.Row2()) * s;
    Vec3f& r = v;
    fn_802AB5A4(o, ch, v.x);
    fn_802AB5A4(o, ch, r.y);
    fn_802AB5A4(o, ch, r.z);
}
