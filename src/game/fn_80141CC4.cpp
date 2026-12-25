#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Model { char p0[0x104]; U32 flags; };
struct Obj {
    U32 type; char p4[0x30]; Vec3f pos; char p40[0x40]; GP(Model) model; char p84[0x178]; S32 kind;
    char p200[0xa0]; Vec3f ang;
};
struct Player {
    char p0[0x34]; Vec3f pos; char p40[0x32c]; F32 yaw; char p370[0x5ff4]; GP(Obj) target; char p6368[0x10];
    GP(GP(Obj)) near; S32 count; char p6380[0x10]; U32 flags;
    const Vec3f& Pos() const { return pos; }
    GP(Obj)& Near(int i) { return near[i]; }
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees to radians
extern F32 lbl_80406F8C;                 // radians to degrees
extern TypeId kClass_Mover[];
int Camera__TryComputeHeadingBetweenXZPoints(Vec3f*, float, float, F32*);   // in a1=3 out a2=1   (heading in degrees from a point to (x, z))
}
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Looks through the player's nearby objects (pl+0x6378, count pl+0x637c; only with pl+0x6390 bit 1) for an object
// of type kClass_Mover and kind 0x27 (model flag 0x20 clear) at the player's height (within 0.25), within 1.15
// horizontally, within 90 degrees of the facing and itself facing within 90 degrees of the player's yaw. Stores it
// at pl+0x6364 and returns 1. Variant of fn_801234D0.
extern "C" S32 fn_80141CC4(Player* pl)
{
    if ((pl->flags & 1) == 0) return 0;
    int n = pl->count;
    for (int i = 0; i < n; i++) {
        Obj* o = pl->Near(i);
        if (IsType(o, kClass_Mover) && o->kind == 0x27 && !(o->model->flags & 0x20)) {
            Vec3f d;
            Vec3f p = pl->Pos();
            Vec3f q = o->pos;
            float yaw = WrapPi(pl->yaw);
            float oyaw = WrapPi(Y(o->ang));
            d = p - q;
            if (__builtin_fabsf(Y(d)) < 0.25f && LenSqXZ(d) < 1.3225f) {
                F32 ang;
                Camera__TryComputeHeadingBetweenXZPoints(&p, q.x, q.z, &ang);
                ang = WrapPi(ang * lbl_80406F88 - yaw) * lbl_80406F8C;
                if (__builtin_fabsf(ang) < 90.0f && __builtin_fabsf(yaw - oyaw) < 90.0f * lbl_80406F88) {
                    pl->target = o;
                    return 1;
                }
            }
        }
    }
    return 0;
}
