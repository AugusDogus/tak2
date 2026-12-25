#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;           // pi
extern F32 lbl_80406F6C;           // 2 pi
extern F32 lbl_80406F88;           // degrees to radians
extern F32 lbl_80406F8C;           // radians to degrees
extern GP(char) gGame;            // HUD
void CGameMgr_ShowHint(char*, int, float, int);
int Camera__TryComputeHeadingBetweenXZPoints(Vec3f*, float, float, F32*);   // in a1=3 out a2=1   (heading in degrees from a point to (x, z))
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float LenSqXZ(const Vec3f& d) { return d.x * d.x + d.z * d.z; }
struct TypeId { U32 value, mask; };
extern "C" TypeId kClass_Mover[];        // class id of the mounts
struct Obj {
    U32 type;
    char p4[0x30];
    Vec3f pos;
    char p40[0x1fc - 0x40];
    S32 kind;
    char p200[0xa0];
    Vec3f ang;
};
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
struct ObjList {
    GP(GP(Obj)) data;
    S32 count;
    GP(Obj)& operator[](int i) { return data[i]; }
    int Count() const { return count; }
};
struct Player {
    char p0[0x34];
    Vec3f pos;
    const Vec3f& Pos() const { return pos; }
    char p40[0x36c - 0x40];
    F32 yaw;
    char p370[0x6378 - 0x370];
    ObjList nearby;
};
// Looks through the player's nearby objects for a mountable one (type kClass_Mover,
// kinds 0x26, 0xf, 0x1a, 0x24) at the player's height (within 0.25), within 1.15 horizontally and within 45
// degrees of the facing; kind 0x26 also pokes the HUD. Returns 1 with its position in `out`.
extern "C" S32 fn_801234D0(Player* pl, Vec3f* out)
{
    int n = pl->nearby.Count();
    for (int i = 0; i < n; i++) {
        Obj* o = pl->nearby[i];
        if (o && IsType(o, kClass_Mover) && (o->kind == 0x26 || o->kind == 0xf || o->kind == 0x1a || o->kind == 0x24)) {
            Vec3f d;
            PORT_TEMP(Vec3f, p)(pl->Pos());
            Vec3f q = o->pos;
            float yaw = WrapPi(pl->yaw);
            float oyaw = WrapPi(Y(o->ang));
            d = p - q;
            if (__builtin_fabsf(Y(d)) < 0.25f && LenSqXZ(d) < 1.15f * 1.15f) {
                PORT_TEMP0(F32, ang);
                Camera__TryComputeHeadingBetweenXZPoints(&p, q.x, q.z, &ang);
                ang = WrapPi(ang * lbl_80406F88 - yaw) * lbl_80406F8C;
                if (__builtin_fabsf(ang) < 45.0f) {
                    if (o->kind == 0x26) CGameMgr_ShowHint(gGame + 0x516c, 1, 0.0f, 0);
                    *out = o->pos;
                    return 1;
                }
            }
        }
    }
    return 0;
}
