// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0x3f800000,a1+0x48=0x40400000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3e000000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0xbf000000
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0xb8d1b717
// ppcdiff-run: --sane PPC_POKE=a1+0x6c=0,a1+0x48=0x3f800000,a1+0x70=0x40000000,a1+0x74=0x3f000000,a1+0x84=0x40000000,a1+0x88=0x3f000000,a1+0x8c=0x4d000000
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Ripple;
extern "C" void fn_803042FC(Ripple* o);                      // rebuild the source's matrix
struct Owner { char p0[0x14c]; F32 flowX, flowZ; };
struct Ripple {
    F32 mtx[16];
    U32 color;
    U16 id;
    F32 age;
    GP(Owner) owner;
    Vec3f pos;
    Vec3f offset;
    F32 angle, spin;
    F32 growEnd, shrinkStart;
    F32 size, growRate, shrinkRate;
    F32 fadeInEnd, fadeOutStart;
    F32 alpha, fadeInRate, fadeOutRate;
};
static inline float Abs(float x) { return __builtin_fabs(x); }
static inline unsigned Max(unsigned a, unsigned b) { if (a > b) return a; return b; }
static inline unsigned Min(unsigned a, unsigned b) { if (a < b) return a; return b; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
// Per-frame step of a water ripple source (o) over dt: turns by its rate, drifts with its owner's current on x / z,
// grows or shrinks its size with the rate of its life stage and fades its alpha. The colour becomes white with
// alpha * 255 clamped to a byte; the matrix is rebuilt when the angle or size changed.
extern "C" void fn_8030518C(Ripple* o, float dt)
{
    int dirty = 0;
    if (Abs(o->spin) >= 1e-7f) {
        o->angle += o->spin * dt;
        dirty = 1;
    }
    o->pos.Set(o->pos.x + dt * o->owner->flowX, Y(o->pos), Z(o->pos) + dt * o->owner->flowZ);
    if (o->age > o->growEnd) {
        o->size += o->growRate * dt;
        dirty = 1;
    } else if (o->age < o->shrinkStart) {
        o->size += o->shrinkRate * dt;
        dirty = 1;
    }
    if (o->age > o->fadeInEnd) o->alpha += o->fadeInRate * dt;
    else if (o->age < o->fadeOutStart) o->alpha += o->fadeOutRate * dt;
    unsigned a = (unsigned)(o->alpha * 255.0f);
    a = Max(a, 0u);
    a = Min(a, 255u);
    o->color = (a << 24) | 0xffffff;
    if (dirty) fn_803042FC(o);
}
