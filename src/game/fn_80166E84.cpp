// ppcdiff-run: --sane PPC_ARGS=a4=0x3f PPC_RET=fn_802ABEEC=0x5000
// ppcdiff-run: --sane PPC_ARGS=a4=0x3f PPC_RET=fn_802ABEEC=0x5300
// ppcdiff-run: --sane PPC_ARGS=a4=0x3e
// ppcdiff-run: PPC_ARGS=a4=0x3f PPC_RET=fn_802ABEEC=0 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_803D5278[];                     // frame time
struct M44 {
    F32 m[16];
    // world point into this frame
    Vec3f Local(const Vec3f& p) const {
        float x = p.x - m[12], y = p.y - m[13], z = p.z - m[14];
        return Vec3f(x * m[0] + y * m[1] + z * m[2],
                     x * m[4] + y * m[5] + z * m[6],
                     x * m[8] + y * m[9] + z * m[10]);
    }
};
struct Actor {
    char p0[0x80];
    GP(char) model;
};
struct Tuning {
    char p0[0xa8];
    F32 hitBlend;
};
struct FloatRide {
    GP(Actor) actor;
    char p4[0xcc - 4];
    M44 mtx;
    char p10c[0x118 - 0x10c];
    Vec3f push;
    char p124[0x34c - 0x124];
    GP(Tuning) tuning;
    // adds an impulse that was tuned for 30 frames per second
    void Push(const Vec3f& v) { push += v * 0.03333f * (1.0f / lbl_803D5278[0]); }
};
extern "C" {
void fn_80167D8C(FloatRide*, const char*, int, float);   // start an animation on the float
int fn_802ABEEC(char*, int);                       // current animation id
}
// Hit reaction of the float (s) to a hit of kind 0x3f at point p, unless animation 0x5000 plays: the offset of p
// from the float (+0xfc), turned into its frame (rows of +0xcc), times 5 * 0.03333 / frame time is added to the
// push +0x118, and the bump animation 0x5300 starts with the config's blend time (+0x34c -> +0xa8).
extern "C" void fn_80166E84(FloatRide* s, void* unused, Vec3f* p, int kind)
{
    if (kind != 0x3f) return;
    if (fn_802ABEEC(s->actor->model, 0) == 0x5000) return;
    const M44& m = s->mtx;
    s->Push(m.Local(*p) * 5.0f);
    fn_80167D8C(s, "Float_WoodyHit", 0x5300, s->tuning->hitBlend);
}
