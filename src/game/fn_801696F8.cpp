#include "port/types.h"
#include "math/vec.h"
struct Tuning { char pad0[4]; S32 kayak; char pad8[0x30]; F32 minTime; char pad3c[0x1c]; F32 jumpForce; };
struct Mtx44 { F32 m[16]; };
struct Hull {
    char pad[0xb8];
    F32 depth;        // +0xb8, positive in water
    char padbc[4];
    S32 airborne;     // +0xc0
};
struct Float {
    char pad[8];
    Hull hull;
    Mtx44 world;      // +0xcc
    char pad10c[0x118 - 0x10c];
    Vec3f force;
    char pad124[0x34c - 0x124];
    GP(Tuning) tuning;
    int IsKayak() { int r = 1; if (tuning->kayak == 0) r = 0; return r; }
    void AddImpulse(const Vec3f& v, float dt) { force += v * 0.03333f * (1.0f / dt); }
    // World point to the float's frame.
    Vec3f ToLocal(const Vec3f& p) const {
        const F32* m = world.m;
        float x = p.x - m[12], y = p.y - m[13], z = p.z - m[14];
        return Vec3f(x * m[0] + y * m[1] + z * m[2],
                     x * m[4] + y * m[5] + z * m[6],
                     x * m[8] + y * m[9] + z * m[10]);
    }
};
struct Rider { char pad[0x80]; GP(char) anim; };
struct FloatState {
    GP(Rider) owner;
    char pad4[0xec];
    GP(Float) flt;
    char padf4[0x88];
    S32 jumping;
    F32 hold;
    S32 ducking;
};
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
extern "C" {
extern Clock gTime;
void CActor_SetAnimScriptVarInt(Rider*, const char*, int, int);
int AvatarGetScriptVarInt(Rider*, const char*, int);
void fn_80167D8C(Float*, const char*, int, float);   // start an animation on the float
int ts_GetCurrentScript(char*, int);             // current animation id of a channel
}
// Jump input of the float-riding state: once the time since the last jump has reached the config's minimum and the
// float is in the water, a press makes a kayak jump at once (an impulse towards the config's upward speed in the
// float's frame, and the jump animation); any other float starts charging the jump.
extern "C" void fn_801696F8(FloatState* s)
{
    if (s->hold < s->flt->tuning->minTime) return;
    if (s->jumping || s->ducking) return;
    if (!AvatarGetScriptVarInt(s->owner, "RR_jump_enabled", 0)) return;
    Hull* h = &s->flt->hull;
    if (h->depth <= 0.0f) return;
    if (s->flt->IsKayak()) {
        float up = s->flt->tuning->jumpForce;
        h->airborne = 1;
        s->flt->AddImpulse(s->flt->ToLocal(Vec3f(0.0f, up, 0.0f)), gTime.dt);
        CActor_SetAnimScriptVarInt(s->owner, "jumpType", 1, 0);
        fn_80167D8C(s->flt, "Float_JumpTrigger", 0x4a00, 0.0f);
        s->hold = 0.0f;
    } else {
        ts_GetCurrentScript(s->owner->anim, 0);
        s->hold = 0.0f;
        s->jumping = 1;
        CActor_SetAnimScriptVarInt(s->owner, "jumpType", 0, 0);
        fn_80167D8C(s->flt, "Float_JumpCharge", 0x4a00, 0.0f);
    }
}
