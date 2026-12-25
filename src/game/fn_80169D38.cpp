#include "port/types.h"
#include "math/vec.h"
struct Tuning {
    char pad0[0x5c];
    F32 controlOutOfWater, controlInWater;   // +0x5c
    F32 turnScale;                           // +0x64
    char pad68[4];
    F32 accelInWater, accelOutOfWater, brakeInWater, brakeOutOfWater;   // +0x6c
    char pad7c[0xa0 - 0x7c];
    F32 leanScale;                           // +0xa0
};
struct Float {
    char pad[0xc0];
    F32 depth;                               // +0xc0, share of the float below the water line
    char padc4[0x10c - 0xc4];
    Vec3f torque;
    Vec3f force;                             // +0x118
    char pad124[0x34c - 0x124];
    GP(Tuning) tuning;
    void AddForce(const Vec3f& v) { force += v; }
};
struct Rider { char pad[0x80]; GP(char) anim; };
struct FloatState { GP(Rider) owner; char pad4[0xec]; GP(Float) flt; };
struct Level { char pad[4]; S32 id; };
struct Globals { char pad[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(Globals) gWorld;
void fn_80167D8C(Float*, const char*, int, float);   // start an animation on the float
void fn_8023BDC4(Rider*, int, float);         // animation blend position
int ts_GetCurrentScript(char*, int);                 // current animation id
}
// Steering of the float with the stick (sx, sy). Outside levels 2 and 0x26 the rider's lean animation follows
// sx (0x4900 centre, 0x4e00 left, 0x4f00 right, with 0x51 / 0x52 transitions) and its blend position follows the
// lean. The float gets a yaw torque and a thrust (sideways from sx, forward / backward from sy) with separate
// gains in and out of the water.
extern "C" void fn_80169D38(FloatState* s, float sx, float sy)
{
    int level = gWorld->level->id;
    char* model = s->owner->anim;
    if (level != 2 && level != 0x26) {
        int anim = (S16)ts_GetCurrentScript(model, 0);
        if (!(__builtin_fabsf(sx) < 0.1f)) {
            if (!(sx <= 0.0f)) {
                if (anim == 0x4900) {
                    fn_80167D8C(s->flt, 0, 0x4f00, 0.0f);
                    anim = 0x4f00;
                } else if (anim == 0x4e00) {
                    fn_80167D8C(s->flt, 0, 0x5200, 0.0f);
                    anim = 0x4f00;
                }
            } else {
                if (anim == 0x4900) {
                    fn_80167D8C(s->flt, 0, 0x4e00, 0.0f);
                    anim = 0x4e00;
                } else if (anim == 0x4f00) {
                    fn_80167D8C(s->flt, 0, 0x5100, 0.0f);
                    anim = 0x4e00;
                }
            }
        } else if (anim == 0x4e00 || anim == 0x4f00) {
            fn_80167D8C(s->flt, 0, 0x4900, 0.0f);
            anim = 0x4900;
        }
        if (anim == 0x4e00 || anim == 0x4f00)
            fn_8023BDC4(s->owner, 0, (-sx * s->flt->tuning->leanScale + 1.0f) * 0.5f);
    }
    s->flt->torque = Vec3f(0.0f, -sx * s->flt->tuning->turnScale, 0.0f);
    float gain;
    if (!(s->flt->depth >= 0.2f)) gain = s->flt->tuning->controlOutOfWater;
    else gain = s->flt->tuning->controlInWater;
    s->flt->AddForce(Vec3f(sx * gain, 0.0f, 0.0f));
    if (!(sy >= 0.0f)) {
        if (!(s->flt->depth >= 0.2f)) gain = s->flt->tuning->brakeOutOfWater;
        else gain = s->flt->tuning->brakeInWater;
    } else {
        if (!(s->flt->depth >= 0.2f)) gain = s->flt->tuning->accelOutOfWater;
        else gain = s->flt->tuning->accelInWater;
    }
    s->flt->AddForce(Vec3f(0.0f, 0.0f, sy * -gain));
}
