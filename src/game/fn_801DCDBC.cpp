#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
struct M33 { F32 m[9]; Vec3f Row2() const { return Vec3f(m[6], m[7], m[8]); } };
struct Block { char p0[0x40]; M33 rot; };
struct Owner { char p0[0xc8]; GP(Block) block; };
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
// Pushes the owner's forward direction (third row of the matrix at +0x40) normalised and scaled by the float argument.
extern "C" void Actor__GetForwardVector(Owner* o, int ch)
{
    Vec3f v;
    Block* b = o->block;
    float s = ts_PopFloat(o, ch);
    v = Unit(b->rot.Row2()) * s;
    Vec3f& r = v;
    ts_PushFloat(o, ch, v.x);
    ts_PushFloat(o, ch, r.y);
    ts_PushFloat(o, ch, r.z);
}
