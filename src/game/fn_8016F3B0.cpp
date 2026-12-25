#include "port/types.h"
#include "math/vec.h"
struct Meter;
struct Player { char pad0[0x5bf8]; GP(Meter) meter; };
struct Result { U32 flags; S32 anim, points; F32 bounce; S32 power; };   // contact result record (fn_801791CC)
struct Tracker { char pad0[0x4c]; S32 m4c; };
struct Ride {
    GP(Player) player;
    char pad4[0x9e8 - 4];
    F32 maxSpeed;                        // +0x9e8
    char pad9ec[0xa04 - 0x9ec];
    S32 ma04;
    char pada08[0xa28 - 0xa08];
    F32 boost;                           // +0xa28
    char pada2c[0xa30 - 0xa2c];
    S32 boostMax;                        // +0xa30
    char pada34[0xa5c - 0xa34];
    Tracker tracker;                     // +0xa5c
};
extern "C" {
extern const U32 lbl_8040516C, lbl_80405170, lbl_80405174, lbl_80405178, lbl_8040517C, lbl_80405180;   // zone side flags
extern const U32 lbl_80405188, lbl_8040518C, lbl_80405190;   // wall hit / sound / landing flags
extern F32 lbl_80405160, lbl_80405164, lbl_80405168;   // lean rates per zone kind
int fn_80115E5C(Player*, const char*, float);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
int fn_8011B9B8(Meter*, int, int, float);
Vec3f fn_80171310(Ride*, int);
void fn_80177154(Ride*, float);
void fn_80177E10(Tracker*, float, int);
int Sfx_Play3D(const char*, Player*, float, float, S32*);
}
// Board ride: act on the contact result record (see fn_801791CC / fn_80178BB0): {flags, animation (u16 at +6),
// trick points, bounce factor, power gain}. Zone side flags lean the rider's pose (three channels of s+0xa5c),
// an animation request is started, trick points fill the boost meter (s+0xa28, scale s+0xa30, at most 1), a wall
// hit shakes by speed (fn_80177154), a power gain is granted unless it was a wall hit, plus a sound and an event.
extern "C" void fn_8016F3B0(Ride* s, Result* res, float dt)
{
    U32 fl = res->flags;
    if (fl & lbl_8040516C) fn_80177E10(&s->tracker, lbl_80405164 * dt, 0);
    if (fl & lbl_80405178) fn_80177E10(&s->tracker, -lbl_80405164 * dt, 0);
    if (fl & lbl_80405170) fn_80177E10(&s->tracker, lbl_80405160 * dt, 1);
    if (fl & lbl_8040517C) fn_80177E10(&s->tracker, -lbl_80405160 * dt, 1);
    if (s->ma04) {
        if (fl & lbl_80405174) fn_80177E10(&s->tracker, lbl_80405168 * dt, 2);
        if (fl & lbl_80405180) fn_80177E10(&s->tracker, -lbl_80405168 * dt, 2);
    }
    if (res->anim) CAvatar_StartAnimation(s->player, (U16)res->anim, 0, 0, 0, 1);
    if (res->points) {
        s->boost += (float)res->points / (float)s->boostMax;
        if (s->boost > 1.0f) s->boost = 1.0f;
    }
    if (res->flags & lbl_80405188) {
        float bounce = res->bounce;
        Vec3f vel = fn_80171310(s, 0);
        float r = vel.Length() / s->maxSpeed;
        if (r > 1.0f) r = 1.0f;
        if (r < 0.1f) r = 0.1f;
        r *= 4.0f; fn_80177154(s, bounce * r);
    }
    if (res->power && !(res->flags & lbl_80405188)) {
        fn_8011B9B8(s->player->meter, 3, 0, (float)res->power);
        s->tracker.m4c = 0;
    }
    if (res->flags & lbl_8040518C) Sfx_Play3D("rotation_air", s->player, 1.0f, 0.0f, 0);
    if (res->flags & lbl_80405190) fn_80115E5C(s->player, "successful_grunt", 1.0f);
}
