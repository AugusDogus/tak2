#include "port/types.h"
#include "math/vec.h"
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    char p64[0x308];
    F32 yaw;                             // +0x36c
};
struct Swing {
    char p0[0x4bc];
    F32 yaw;                             // +0x4bc: direction of the swing's axis
    char p4c0[0x44];
    S32 oneWay;                          // +0x504: the player may face both ways when negative
};
struct Hang {
    GP(Actor) pl;
    S32 f4;
    U32 flags;                           // +0x08: 0x40000000 = facing along the axis
    GP(Swing) swing;                     // +0x0c
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern Vec3f lbl_803C63D0;               // hand offset in body space
int fn_800AE304(Swing*, Vec3f*, float);  // is the point within reach of the swing
Vec3f* fn_800AE444(Swing*, Vec3f*, float);   // nearest point on the swing
int fn_80250BD4(Actor*, Swing*);        // attach to a carrier
float cosf(float);                // cos
float sinf(float);                // sin
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c;
    r.m[1] = 0.0f;
    r.m[2] = -s;
    r.m[3] = 0.0f;
    r.m[4] = 1.0f;
    r.m[5] = 0.0f;
    r.m[6] = s;
    r.m[7] = 0.0f;
    r.m[8] = c;
}
// Player grabs a swinging object (see fn_80153FC4): if the hands (offset lbl_803C63D0 through the player's matrix)
// are within 1 of it, the player snaps to its nearest point, attaches, and faces along the swing's axis (object
// angle +0x4bc), or the opposite way when that is closer to the current facing and the object allows it (+0x504 <
// 0); bit 0x40000000 of s+8 remembers the direction. Returns whether it grabbed.
extern "C" int fn_80153C80(Hang* s, Swing* obj)
{
    PORT_TEMP(Vec3f, hands)(lbl_803C63D0 * s->pl->rot + s->pl->pos);
    if (!fn_800AE304(obj, &hands, 1.0f)) return 0;
    Actor* pl = s->pl;
    s->swing = obj;
    pl->pos = *fn_800AE444(obj, &pl->pos, 20.0f);
    fn_80250BD4(s->pl, s->swing);
    float yaw = s->swing->yaw;
    s->flags |= 0x40000000;
    if (s->swing->oneWay < 0) {
        float back = __builtin_fabsf(WrapPi(s->pl->yaw - (yaw + lbl_80406F68)));
        float fwd = __builtin_fabsf(WrapPi(s->pl->yaw - yaw));
        if (!(back >= fwd)) {
            yaw = WrapPi(yaw + lbl_80406F68);
            s->flags &= ~0x40000000;
        }
    }
    s->pl->yaw = yaw;
    SetRotY(s->pl->rot, s->pl->yaw);
    return 1;
}
