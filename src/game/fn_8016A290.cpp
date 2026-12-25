#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Tuning {
    char pad0[0x30];
    F32 maxJump, maxDuck, minJumpGap, minDuckGap;   // +0x30
    char pad40[0x68 - 0x40];
    F32 landHardSpeed;                       // +0x68
    char pad6c[0xa4 - 0x6c];
    F32 minAttackGap;                        // +0xa4
};
struct Vel : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Hull {
    char pad[0x58];
    F32 lastDepth;                           // +0x58
    char pad5c[0xb4 - 0x5c];
    F32 scale;                               // +0xb4
    F32 depth;                               // +0xb8, share of the hull below the water line
    char padbc[4];
    S32 airborne;                            // +0xc0
};
struct Float {
    char pad[8];
    Hull hull;
    char padcc[0x118 - 0xcc];
    Vel force;                               // +0x118
    char pad124[0x34c - 0x124];
    GP(Tuning) tuning;
};
// Result of a ground query: surface kind +0x22 (0xff: none), velocity +0x38.
struct Ground {
    S32 f0;
    S32 f4;
    char pad8[0x1a];
    U8 kind;
    char pad23[0x15];
    Vec3f vel;
    char pad44[4];
    Ground() { f4 = 0; }
};
struct Body { char pad[4]; VS1(a) virtual void GetGround(Ground*); };
struct Rider { char pad[0x64]; Vec3f vel; char pad70[0x3f0 - 0x70]; GP(Body) body; };
struct Sound { char d[8]; };
struct FloatState {
    GP(Rider) owner;
    char pad4[0xec];
    GP(Float) flt;
    Sound snd[3];
    char on[0x70];
    S32 jumping;                             // +0x17c
    F32 jumpTime;
    S32 ducking;
    F32 duckTime;
    F32 attackTime;
    char pad190[4];
    Vel push;                                // +0x194
};
extern "C" {
void fn_80167D8C(Float*, const char*, int, float);   // start an animation on the float
void fn_801681E8(FloatState*);
void fn_8016AA0C(Sound*);
void fn_8016AA50(Sound*);
}
static inline Vec3f Subtract(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
// Frame update of the float-riding state. The jump, duck and attack clocks run up to the limits of the tuning, the
// float's thrust is cleared, then the common update runs. When the float has just touched the water the landing
// animation is picked by the rider's speed relative to what it landed on, and when it has just left the water the
// take-off animation starts.
extern "C" void fn_8016A290(FloatState* s, float dt)
{
    s->push.Zero();
    float lim;
    if (s->jumping) lim = s->flt->tuning->maxJump;
    else lim = s->flt->tuning->minJumpGap;
    if (!(s->jumpTime >= lim)) {
        s->jumpTime += dt;
        if (s->jumpTime >= lim) {
            s->jumpTime = lim;
            if (!s->jumping) {
                Hull* h = &s->flt->hull;
                if (h->depth > 0.0f) h->airborne = 0;
            }
        }
    }
    if (s->ducking) lim = s->flt->tuning->maxDuck;
    else lim = s->flt->tuning->minDuckGap;
    if (!(s->duckTime >= lim)) {
        s->duckTime += dt;
        if (s->duckTime >= lim) s->duckTime = lim;
    }
    if (!(s->attackTime >= s->flt->tuning->minAttackGap)) s->attackTime += dt;
    s->flt->force.Zero();
    s->flt->hull.scale = 1.0f;
    fn_801681E8(s);
    Hull* h = &s->flt->hull;
    if (h->lastDepth == 0.0f && h->depth != 0.0f) {
        h->airborne = 0;
        PORT_TEMP0(Ground, g);
        s->owner->body->GetGround(&g);
        Vec3f v = s->owner->vel;
        if (g.kind != 0xff) Subtract(v, g.vel);
        float hard = s->flt->tuning->landHardSpeed;
        if ((v * v).Ref().Sum() > hard * hard) fn_80167D8C(s->flt, "Float_LandedHard", 0x4b00, 0.0f);
        else fn_80167D8C(s->flt, "Float_Landed", 0x4b00, 0.0f);
        fn_8016AA0C(&s->snd[2]);
    } else {
        h = &s->flt->hull;
        if (h->lastDepth != 0.0f && h->depth == 0.0f) {
            fn_80167D8C(s->flt, "Float_Catch_Air", -1, 0.0f);
            fn_8016AA50(&s->snd[2]);
        }
    }
}
