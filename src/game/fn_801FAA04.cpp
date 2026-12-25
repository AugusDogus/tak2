// ppcdiff-run: PPC_POKE=a1+8=0,a1+0xc=0
// ppcdiff-run: PPC_POKE=a1+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=2 PPC_AFTER=fn_801FB248:a1+0x68=7 PPC_RET=fn_801FB248=0 PPC_POKE=a1+0x8c=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1 PPC_AFTER=fn_801FB248:a1+0x68=3 PPC_RET=fn_801FB248=0 PPC_POKE=a1+0x8c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=0 PPC_AFTER=fn_801FB248:a1+0x68=7 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=0 PPC_AFTER=fn_801FB248:a1+0x68=4 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=1 PPC_AFTER=fn_801FB248:a1+0x68=2 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=0 PPC_AFTER=fn_801FB248:a1+0x68=1 PPC_POKE=a1+0x8c=1,a1+0x9c=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_801FB248=1 PPC_AFTER=fn_801FB248:a1+0x68=7 PPC_POKE=a1+0x8c=1,a1+0x9c=1
#include "port/types.h"
#include "math/vec.h"
struct Actor {
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    char p70[0x2a0 - 0x70];
    Vec3f ang;
    char p2ac[0x4dc - 0x2ac];
    F32 speed;
    const Mtx33& Rot() const { return rot; }
};
struct Target {
    GP(Actor) owner;
    S32 state;
    GP(Actor) follow;
    GP(Vec3f) point;
    Vec3f dest;
    Vec3f base;
    Vec3f offset;
    F32 radius, radiusSq;
    S32 slots[2];
    char p44[0x50 - 0x44];
    F32 speed, turnSpeed;
    char p58[0x68 - 0x58];
    S32 blocked, f6c;
    char p70[0x7c - 0x70];
    S32 f7c, f80, f84, f88, avoid, changed, right, moved, lead, fa0;
};
extern "C" {
extern Vec3f lbl_803D5604;   // current goal
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F88;   // one degree
float fn_8018C24C(float, float);   // atan2f
float fn_801FCC18(Actor*, float, float);
int fn_801FB248(Target*, float, float, int);
void fn_801FBFEC(Target*, float, float, int);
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
    return fn_8018C24C(x, z);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
static inline float LenXZ(const Vec3f& d) { return fn_8018CF54(LenSqXZ(d)); }
static inline float Min(float a, float b) { if (a < b) return a; return b; }
// Updates the goal from the followed actor, point or placement, leads a moving target, and picks a side to walk around obstacles.
extern "C" void fn_801FAA04(Target* t)
{
    if (t->follow) lbl_803D5604 = t->follow->pos + t->offset * t->follow->Rot();
    else if (t->point) lbl_803D5604 = *t->point + t->offset;
    else lbl_803D5604 = t->base + t->offset;
    if (t->follow && t->lead && LenSqXZ(t->follow->vel) > 0.1f * 0.1f) {
        Vec3f v = t->follow->vel;
        SetY(v, 0.0f);
        float s = LenXZ(t->owner->pos - lbl_803D5604) / t->owner->speed;
        s = Min(s, 0.25f);
        lbl_803D5604 += v * s;
    }
    if (t->avoid) {
        Actor* o = t->owner;
        float sq = LenSqXZ(o->pos - lbl_803D5604);
        if (sq > 0.1f * 0.1f) {
            float dist = fn_801FCC18(o, fn_8018CF54(sq), t->radius);
            t->f6c = 0;
            t->blocked = 0;
            float a = Atan2(lbl_803D5604.x - t->owner->pos.x, lbl_803D5604.z - t->owner->pos.z);
            fn_801FB248(t, a, dist, 1);
            if (t->blocked & 7) {
                int left = WrapPi(t->owner->ang.y - a) <= 0.0f;
                if (__builtin_fabsf(WrapPi(t->owner->ang.y - a)) < lbl_80406F88 * 10.0f) {
                    if ((t->blocked & 6) == 2) left = 1;
                    else if ((t->blocked & 6) == 4) left = 0;
                }
                F32 ang[4];
                S32 bits[4];
                S32 masks[4];
                if (left) {
                    ang[0] = -(lbl_80406F88 * 45.0f);
                    ang[1] = lbl_80406F88 * 45.0f;
                    ang[2] = -(lbl_80406F88 * 90.0f);
                    ang[3] = lbl_80406F88 * 90.0f;
                    bits[0] = 0x200;
                    bits[1] = 8;
                    bits[2] = 0x1000;
                    bits[3] = 0x40;
                    masks[0] = 0xe00;
                    masks[1] = 0x38;
                    masks[2] = 0x7000;
                    masks[3] = 0x1c0;
                } else {
                    ang[0] = lbl_80406F88 * 45.0f;
                    ang[1] = -(lbl_80406F88 * 45.0f);
                    ang[2] = lbl_80406F88 * 90.0f;
                    ang[3] = -(lbl_80406F88 * 90.0f);
                    bits[0] = 8;
                    bits[1] = 0x200;
                    bits[2] = 0x40;
                    bits[3] = 0x1000;
                    masks[0] = 0x38;
                    masks[1] = 0xe00;
                    masks[2] = 0x1c0;
                    masks[3] = 0x7000;
                }
                for (int i = 0; i < 4; i++) {
                    if (fn_801FB248(t, a + ang[i], dist, bits[i])) {
                        fn_801FBFEC(t, a + ang[i], dist, bits[i]);
                        t->right = ang[i] > 0.0f;
                        return;
                    }
                }
                for (int i = 2; i < 4; i++) {
                    if ((t->blocked & masks[i]) != masks[i]) {
                        fn_801FBFEC(t, a + ang[i], dist, bits[i]);
                        t->right = ang[i] > 0.0f;
                        return;
                    }
                }
                fn_801FBFEC(t, a + ang[2], dist, bits[2]);
                t->right = ang[2] > 0.0f;
                return;
            }
        }
    }
    t->moved = 0;
    if (t->changed) t->moved = 1;
    t->changed = 0;
    if (t->owner->speed != t->speed) t->moved = 1;
    Vec3f d = lbl_803D5604 - t->dest;
    if ((d * d).Ref().Sum() > 0.0001f) t->moved = 1;
    t->dest = lbl_803D5604;
}
