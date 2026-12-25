#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees to radians
extern F32 lbl_80406F8C;                 // radians to degrees
int Camera__TryComputeHeadingBetweenXZPoints(Vec3f*, float, float, F32*);   // heading in degrees from a point to (x, z)
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
struct Model { char pad[0x104]; U32 flags; };
struct Attacker { S32 kind; char p4[0xa8 - 4]; GP(const char) blockFx; };
struct Hit { GP(Attacker) from; char p4[8]; S32 blocked; };
struct Entity {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS5(f)
    virtual int Damage(int a, int kind, Vec3f* pos, int c, float f, float g, int d, int e, int h);   // 45
};
struct Player : Entity {
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Model) model;
    char p84[0x36c - 0x84];
    F32 facing;
};
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Hit filter of a player with the block flag (0x10000 of its model's +0x104): a hit of kind 6 or 0x1a coming from
// within 160 degrees of the facing is blocked: the hit is marked (+0xc = 1), the attacker's block effect (+0xa8)
// spawned at the hit position, and 0 returned. Everything else goes to the hit virtual (slot 45).
extern "C" int fn_80114A08(Player* pl, int a, Hit* hit, Vec3f* pos, int c, float f, float g, int d, int e, int h)
{
    if (pl->model->flags & 0x10000) {
        Vec3f dir;                       // unused, but it has its stack slot
        PORT_TEMP0(F32, ang);
        Camera__TryComputeHeadingBetweenXZPoints(&pl->pos, pos->x, pos->z, &ang);
        ang = WrapPi(ang * lbl_80406F88 - WrapPi(pl->facing)) * lbl_80406F8C;
        if (!(__builtin_fabsf(ang) > 160.0f) && (hit->from->kind == 6 || hit->from->kind == 0x1a)) {
            hit->blocked = 1;
            if (hit->from->blockFx) ParticleEffect_Spawn(hit->from->blockFx, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            return 0;
        }
    }
    return pl->Damage(a, hit->from->kind, pos, c, f, g, d, e, h);
}
