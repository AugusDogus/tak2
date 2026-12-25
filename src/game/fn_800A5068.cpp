// ppcdiff-run: PPC_POKE=a1+0x410=0
// ppcdiff-run: PPC_POKE=a1+0x410=1
// ppcdiff-run: PPC_POKE=a1+0x410=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x410=0,a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a2+0=0x40a00000,a2+4=0x3f800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x410=0,a1+0x418=0,a1+0x41c=0,a1+0x420=0,a1+0x424=0x41200000,a1+0x428=0,a1+0x42c=0,a2+0=0x40a00000,a2+4=0xbf800000,a2+8=0,a1+0x430=0,a1+0x434=0x3f800000,a1+0x438=0 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
// One end of a dangling prop. Every F32 pair holds the values of the two sides.
struct Joint {
    Vec3f a, b, c, d;
    F32 swingRest[2], twistRest[2];
    F32 swing[2], swingVel[2], twist[2], twistVel[2];
    F32 swingGoal[2], twistGoal[2];
    F32 oldSwing[2], oldSwingVel[2], oldTwist[2], oldTwistVel[2];
};
struct Actor { char p0[0x34]; Vec3f pos; };
struct Dangle {
    char p0[0x410];
    GP(Actor) user;
    GP(Actor) lastUser;
    Vec3f from, to, side;            // 0x418
    char p43c[0x448 - 0x43c];
    Joint joints[2];
    F32 sway, swayVel, oldSway, oldSwayVel;
    char p578[0x764 - 0x578];
    F32 windScale;
    S32 flags;
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
float fn_801CDFCC(S32* seed, float lo, float hi);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Closest(const Vec3f& p, const Vec3f& a, const Vec3f& d)
{
    Vec3f r = a + d.Ref() * (Dot(p - a, d.Ref()) / Dot(d.Ref(), d.Ref()));
    return r;
}
// A hit on the prop at point p: the four swings get random jolts and, unless somebody holds it, the sway speed a
// random kick of 0.5..1.5 whose sign depends on the side of the rail (from..to, side normal) the point lies on.
extern "C" void fn_800A5068(Dangle* s, Vec3f* p)
{
    s->joints[0].swingVel[0] += fn_801CDFCC(&lbl_80405F88, -3.0f, 2.0f);
    s->joints[0].swingVel[1] += fn_801CDFCC(&lbl_80405F88, -2.0f, 3.0f);
    s->joints[1].swingVel[0] += fn_801CDFCC(&lbl_80405F88, -3.0f, 2.0f);
    s->joints[1].swingVel[1] += fn_801CDFCC(&lbl_80405F88, -2.0f, 3.0f);
    if (!s->user) {
        float kick = fn_801CDFCC(&lbl_80405F88, 0.5f, 1.5f);
        Vec3f c = Closest(*p, s->from, s->to - s->from);
        if (!(Dot(s->side, *p - c) < 0.0f))
            kick = -kick;
        s->swayVel += kick;
    }
    s->flags |= 0x80000000;
}
