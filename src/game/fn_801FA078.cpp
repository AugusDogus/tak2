#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Base { char p0[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) virtual void MoveTo(Vec3f* p, float f); };   // slot 56
struct Actor : Base {
    Vec3f pos;
    char p40[0x64 - 0x40];
    Vec3f vel;
    Vec3f rate;
    char p7c[0x20c - 0x7c];
    S32 turnX, turnY, turnZ;
    char p218[0x2a0 - 0x218];
    Vec3f ang;
    char p2ac[0x4b8 - 0x2ac];
    S32 f4b8;
    char p4bc[0x4dc - 0x4bc];
    F32 speed;
    int Turning() { int r = 0; if (turnX || turnY || turnZ) r = 1; return r; }
};
struct Target {
    GP(Actor) owner;
    S32 state;
    S32 f8, fc;
    Vec3f dest;
    Vec3f f1c;
    Vec3f f28;
    F32 radius, radiusSq;
    S32 slots[2];
    char p44[0x50 - 0x44];
    F32 speed, turnSpeed;
    char p58[4];
    S32 animMove, animRight, animLeft;
    char p68[0x7c - 0x68];
    S32 f7c, f80, f84, f88, f8c;
    char p90[8];
    S32 f98, f9c, fa0;
};
extern "C" {
extern Vec3f lbl_803D5604;   // current goal
extern Vec3f lbl_803D613C;   // zero vector
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F70;   // pi/2
extern F32 lbl_80406F88;   // one degree
float atan2f(float, float);   // atan2f
float sinf(float);  // sinf
float cosf(float);  // cosf
void fn_801FAA04(Target*);
int fn_801FC19C(Target*);
int fn_801E2870(Actor*, int);
void fn_8020B4F8(Actor*);
void fn_80205680(Actor*, float);
void fn_80205D20(Actor*, float, float, float, float);
int CActor_StartAnimation(Actor*, int, int, int, int);
void CMover_MoveForward(Actor*, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
// Moves the owner towards its goal by one step: turn on the spot (0, 1), start (2), turn while moving (3), move straight (4), arrived (5).
// Returns 0 while under way, 1 when arrived, 2 when within the radius, 3 when blocked.
extern "C" int fn_801FA078(Target* t)
{
    fn_801FAA04(t);
    if (t->radiusSq != 0.0f) {
        Vec3f d = t->owner->pos - lbl_803D5604;
        float sq = LenSqXZ(d);
        if (sq <= t->radiusSq) {
            if (t->f84 && sq < t->radiusSq) {
                float a = Atan2(lbl_803D5604.x - t->owner->pos.x, lbl_803D5604.z - t->owner->pos.Ref().z);
                float s = sinf(a);
                float c = cosf(a);
                t->owner->pos.x = lbl_803D5604.x - s * t->radius;
                t->owner->pos.z = lbl_803D5604.z - c * t->radius;
            }
            if (t->f80) {
                fn_801E2870(t->owner, 0);
                fn_8020B4F8(t->owner);
            }
            return 2;
        }
    }
    if (LenSqXZ(t->owner->vel) != 0.0f && fn_801FC19C(t)) {
        fn_801E2870(t->owner, 0);
        fn_8020B4F8(t->owner);
        return 3;
    }
    float a;
    switch (t->state) {
    case 0: {
        a = Atan2(t->dest.x - t->owner->pos.x, t->dest.z - t->owner->pos.z);
        if (__builtin_fabsf(WrapPi(a - t->owner->ang.y)) < lbl_80406F88 * 5.0f) {
            fn_80205680(t->owner, a);
            fn_8020B4F8(t->owner);
            t->state = 2;
        } else {
            t->owner->vel = lbl_803D613C;
            fn_80205D20(t->owner, a, t->turnSpeed, 0.0f, 0.0f);
            int anim = t->animLeft;
            if (t->owner->rate.y > 0.0f) anim = t->animRight;
            if (anim != -1) CActor_StartAnimation(t->owner, (U16)anim, 1, 0, 0);
            if (t->f7c) {
                t->state = 2;
                CMover_MoveForward(t->owner, t->owner->speed);
                t->speed = t->owner->speed;
            } else {
                t->state = 1;
            }
        }
        break;
    }
    case 1:
        if (!t->owner->Turning()) t->state = 2;
        break;
    case 2:
        if (t->owner->Turning()) {
            CMover_MoveForward(t->owner, t->owner->speed);
            t->speed = t->owner->speed;
            t->state = 3;
        } else {
            t->owner->MoveTo(&t->dest, 0.0f);
            t->speed = t->owner->speed;
            t->state = 4;
        }
        if (t->animMove != -1) CActor_StartAnimation(t->owner, (U16)t->animMove, 1, 0, 0);
        break;
    case 3: {
        Vec3f& dest = t->dest;
        a = Atan2(dest.x - t->owner->pos.x, dest.z - t->owner->pos.z);
        if (__builtin_fabsf(WrapPi(a - t->owner->ang.y)) < lbl_80406F88 * 5.0f) {
            fn_80205680(t->owner, a);
            fn_8020B4F8(t->owner);
        } else if (t->f98) {
            fn_80205D20(t->owner, a, t->turnSpeed, 0.0f, 0.0f);
        } else {
            float r = t->owner->speed / t->turnSpeed;
            Vec3f d = t->owner->pos - t->dest;
            if (LenSqXZ(d) < (r * 4.0f) * r) {
                float h = t->owner->ang.y;
                if (t->owner->rate.y > 0.0f) h += lbl_80406F70;
                else h -= lbl_80406F70;
                d = t->owner->pos;
                d += Vec3f(sinf(h) * r, 0.0f, cosf(h) * r);
                if (LenSqXZ(d - t->dest) < r * r) {
                    t->owner->vel = lbl_803D613C;
                    t->state = 0;
                    t->f7c = 0;
                    return 0;
                }
            }
            fn_80205D20(t->owner, a, t->turnSpeed, 0.0f, 0.0f);
        }
        if (t->owner->Turning()) {
            CMover_MoveForward(t->owner, t->owner->speed);
            t->speed = t->owner->speed;
        } else {
            t->owner->MoveTo(&t->dest, 0.0f);
            t->speed = t->owner->speed;
            t->state = 4;
        }
        break;
    }
    case 4:
        if (t->f98) {
            t->state = 3;
        } else if (!t->owner->f4b8) {
            t->owner->vel = lbl_803D613C;
            fn_8020B4F8(t->owner);
            return 1;
        }
        break;
    case 5:
        t->owner->vel = lbl_803D613C;
        fn_8020B4F8(t->owner);
        return 1;
    }
    if (LenSqXZ(t->owner->vel) != 0.0f && fn_801FC19C(t)) {
        fn_801E2870(t->owner, 0);
        fn_8020B4F8(t->owner);
        return 3;
    }
    return 0;
}
