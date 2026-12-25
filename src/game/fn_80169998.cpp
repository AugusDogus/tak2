// ppcdiff-run: --sane PPC_POKE=a1+0x17c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200017c=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92200004=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200017c=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92200004=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a1=0x92000000 PPC_POKE=0x9200017c=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92200004=0
#include "port/types.h"
#include "math/vec.h"
struct Tuning { char pad0[4]; S32 kayak; char pad8[0x28]; F32 maxHold; char pad34[0x24]; F32 jumpForce; };
struct Float {
    char pad[0xc8];
    S32 airborne;
    char padcc[0x118 - 0xcc];
    Vec3f force;
    char pad124[0x34c - 0x124];
    GP(Tuning) tuning;
    int IsKayak() { int r = 1; if (tuning->kayak == 0) r = 0; return r; }
    void AddImpulse(const Vec3f& v, float dt) { force += v * 0.03333f * (1.0f / dt); }
};
struct FloatState {
    GP(char) owner;
    char pad4[0xec];
    GP(Float) flt;
    char padf4[0x88];
    S32 jumping;
    F32 hold;
};
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
extern "C" {
extern Clock lbl_803D525C;
void fn_801150F4(char*, const char*, int, int);
void fn_80167D8C(Float*, const char*, int, float);   // start an animation on the float
}
// Releases a charged jump of the float: with a charge pending and the config allowing it, the float is marked and
// pushed up by the share of the charge time that was held; the prompt is set, animation 0x4a00 started and the
// charge cleared.
extern "C" void fn_80169998(FloatState* s)
{
    if (!s->jumping) return;
    if (s->flt->IsKayak()) return;
    float k = s->hold * s->flt->tuning->jumpForce / s->flt->tuning->maxHold;
    s->flt->airborne = 1;
    s->flt->AddImpulse(Vec3f(0.0f, k, 0.0f), lbl_803D525C.dt);
    fn_801150F4(s->owner, "jumpType", 1, 0);
    fn_80167D8C(s->flt, "Float_JumpTrigger", 0x4a00, 0.0f);
    s->hold = 0.0f;
    s->jumping = 0;
}
