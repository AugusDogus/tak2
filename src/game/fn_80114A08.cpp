// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x926000a8=0x92700000 PPC_RETF=fn_800F647C=10.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=0x1a,0x926000a8=0 PPC_RETF=fn_800F647C=-100.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=7 PPC_RETF=fn_800F647C=10.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x9200036c=0x40400000 PPC_RETF=fn_800F647C=0.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x9200036c=0x44fa0000 PPC_RETF=fn_800F647C=400.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6,0x9200036c=0xc1200000 PPC_RETF=fn_800F647C=-400.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0x10000,0x92400000=0x92600000,0x92600000=6 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a3=0x92400000,a4=0x92500000 PPC_POKE=0x92000080=0x92100000,0x92100104=0,0x92400000=0x92600000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees to radians
extern F32 lbl_80406F8C;                 // radians to degrees
void fn_800F647C(Vec3f*, F32*, float, float);   // heading in degrees from a point to (x, z)
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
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
        fn_800F647C(&pl->pos, &ang, pos->x, pos->z);
        ang = WrapPi(ang * lbl_80406F88 - WrapPi(pl->facing)) * lbl_80406F8C;
        if (!(__builtin_fabsf(ang) > 160.0f) && (hit->from->kind == 6 || hit->from->kind == 0x1a)) {
            hit->blocked = 1;
            if (hit->from->blockFx) fn_8028D774(hit->from->blockFx, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            return 0;
        }
    }
    return pl->Damage(a, hit->from->kind, pos, c, f, g, d, e, h);
}
