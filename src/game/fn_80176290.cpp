#include "port/types.h"
#include "math/vec.h"
struct Skin { char pad0[0xb]; U8 surface; };
struct Model { char pad0[0xf0]; GP(Skin) skin; };
struct Player {
    char pad0[0x80];
    GP(Model) model;                     // +0x80
    char pad84[0x210 - 0x84];
    S32 state;                           // +0x210
    int Surface() { return model->skin->surface; }
};
struct Tracker { char pad0[0x180]; GP(GP(char)) lanes; };
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded;                        // +0x954
    char pad958[0x964 - 0x958];
    S32 banked, crashOn;                 // +0x964
    char pad96c[0x998 - 0x96c];
    U32 boostAxes;                       // +0x998
    char pad99c[0x9b8 - 0x99c];
    F32 boostScale;                      // +0x9b8
    char pad9bc[0x9c4 - 0x9bc];
    F32 gravity, slope;                  // +0x9c4
    char pad9cc[0x9e4 - 0x9cc];
    F32 friction, maxSpeed;              // +0x9e4
    char pad9ec[0x9f4 - 0x9ec];
    F32 pitch, roll;                     // +0x9f4
    char pad9fc[0xa18 - 0x9fc];
    F32 boost;                           // +0xa18
    char pada1c[0xa5c - 0xa1c];
    Tracker tracker;                     // +0xa5c
    char padbe0[0xbec - 0xbe0];
    Vec3f vel;                           // +0xbec
};
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
extern GP(char) lbl_803A367C[];          // lane table
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
void fn_80177154(Ride*, float);
void fn_801782CC(Tracker*);
void fn_801782D8(Tracker*, GP(char)*);
float sinf(float);                // sinf
}
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline void AddZ(Vec3f& v, float z) { v.z += z; }
static inline void MulZ(Vec3f& v, float k) { v.z *= k; }
static inline void Drag(F32& v, float rate, float dt)
{
    if (v == 0.0f) return;
    if (!(v >= 0.0f)) {
        v += rate * dt;
        if (!(v <= 0.0f)) v = 0.0f;
    } else {
        v -= rate * dt;
        if (!(v >= 0.0f)) v = 0.0f;
    }
}
static inline void DragZ(Vec3f& v, float rate, float dt)
{
    if (v.z == 0.0f) return;
    if (!(v.z >= 0.0f)) {
        v.z += rate * dt;
        if (!(v.z <= 0.0f)) v.z = 0.0f;
    } else {
        v.z -= rate * dt;
        if (!(v.z >= 0.0f)) v.z = 0.0f;
    }
}
// Board ride, grounded: slope acceleration of the forward (vel.x) and side (vel.z) speeds from the pitch / roll angles
// (degrees, dead zone 8), friction, braking while the rider slides or is in state 3, the speed limit, the crash above
// speed 10 and the lane table once the boost is over.
extern "C" void fn_80176290(Ride* s, float dt)
{
    if (!s->grounded) return;
    if (s->player->Surface() == 6 || s->player->state == 3) {
        s->vel.x *= 0.9f;
        MulZ(s->vel, 0.9f);
        s->maxSpeed -= dt * 20.0f;
        if (!(s->maxSpeed >= 0.5f)) s->maxSpeed = 0.5f;
    }
    float g = s->gravity;
    if (!(s->vel.x <= 0.0f) && (s->boostAxes & 1)) g *= s->boostScale;
    float k = dt * sinf(s->pitch * lbl_80406F88) * -g * (1.0f / 150.0f);
    float a = k * s->slope;
    if (__builtin_fabsf(s->pitch) > 8.0f || !(__builtin_fabsf(s->vel.x) <= 5.0f)) s->vel.x += a;
    if (s->banked) {
        if (!(__builtin_fabsf(s->roll) <= 8.0f)) {
            g = s->gravity;
            if (!(Z(s->vel) <= 0.0f) && (s->boostAxes & 2)) g *= s->boostScale;
            float z = Z(s->vel);
            float a = dt * sinf(s->roll * lbl_80406F88) * -g * (1.0f / 150.0f);
            SetZ(s->vel, z + a * s->slope);
        }
    } else MulZ(s->vel, 0.9f);
    float fr = s->friction;
    if (s->grounded) DragZ(s->vel, fr, dt);
    if (s->grounded) Drag(s->vel.x, fr, dt);
    if (s->crashOn && !(__builtin_fabsf(s->vel.x) <= 10.0f)) {
        if (s->player->Surface() != 6) {
            if (s->player->state != 3) CAvatar_StartAnimation(s->player, 0x1006, 0, 0, 0, 1);
            float r = __builtin_fabsf(s->vel.x) / s->maxSpeed;
            if (!(r <= 1.0f)) r = 1.0f;
            fn_80177154(s, r * 6.0f);
        }
    }
    if (!(__builtin_fabsf(s->vel.x) <= s->maxSpeed)) {
        if (!(s->vel.x <= 0.0f)) s->vel.x = s->maxSpeed;
        else s->vel.x = -s->maxSpeed;
    }
    if (!(s->boost > 0.0f) && s->grounded && s->tracker.lanes != lbl_803A367C) {
        fn_801782CC(&s->tracker);
        fn_801782D8(&s->tracker, lbl_803A367C);
        s->tracker.lanes = lbl_803A367C;
    }
}
