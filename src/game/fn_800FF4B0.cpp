// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0x3f000000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0x40000000 PPC_ARGS=f1=1.0
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0x200,a1+0xf0=0x3f000000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0x3f000000,a1+0x3c=0x3f800000,a1+0x40=0x40000000,a1+0x44=0x40400000,a2+0=0x3f800000,a2+4=0x40000000,a2+8=0x40400000 PPC_ARGS=f1=0.5
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x92100080=0x92200000,0x92200104=0,a1+0xf0=0xbf000000 PPC_ARGS=f1=0.5
#include "port/types.h"
#include "math/vec.h"
static inline float Fabs(float x) { return __builtin_fabsf(x); }
static inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
struct Model { char pad[0x104]; S32 flags; };
struct Actor { char pad[0x80]; GP(Model) model; };
struct FollowCam {
    char p0[0x10];
    GP(Actor) target;
    char p14[0x28];
    Vec3f pos;
    char p48[0xa8];
    F32 rate;
};
// Limits how far a wanted point p may be from the follower's position this frame: unless the target's model has
// flag 0x200, p is pulled in to position + direction * (rate * dt * distance) when it is farther away than that.
extern "C" void fn_800FF4B0(FollowCam* s, Vec3f* p, float dt)
{
    Vec3f d, n;
    d = *p - s->pos;
    float len = d.Length();
    float dist = Fabs(len);
    n = *p - s->pos;
    if (Normalize(n) && !(s->target->model->flags & 0x200)) {
        float step = s->rate * dt * dist;
        if (!(Fabs(len) <= step)) {
            if (!(len >= 0.0f))
                *p = s->pos - n * step;
            else
                *p = s->pos + n * step;
        }
    }
}
