// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=6,a1+0x774=6,a1+0x778=6,a1+0x77c=6,a1+0x780=6
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=7,a1+0x774=7,a1+0x778=7,a1+0x77c=7,a1+0x780=7
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=8,a1+0x774=8,a1+0x778=8,a1+0x77c=8,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=10,a1+0x774=10,a1+0x778=10,a1+0x77c=10,a1+0x780=10
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=11,a1+0x774=11,a1+0x778=11,a1+0x77c=11,a1+0x780=11
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=12,a1+0x774=12,a1+0x778=12,a1+0x77c=12,a1+0x780=12
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=13,a1+0x778=13,a1+0x77c=13,a1+0x780=13
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=7,a1+0x774=8,a1+0x778=9,a1+0x77c=10,a1+0x780=11
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=12,a1+0x774=11,a1+0x778=10,a1+0x77c=9,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=8,a1+0x774=7,a1+0x778=12,a1+0x77c=7,a1+0x780=9
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=9,a1+0x774=9,a1+0x778=9,a1+0x77c=9,a1+0x780=9
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=10,a1+0x774=11,a1+0x778=12,a1+0x77c=7,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=6,a1+0x778=7,a1+0x77c=12,a1+0x780=12
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=7,a1+0x774=8,a1+0x778=9,a1+0x77c=10,a1+0x780=11
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=8,a1+0x774=9,a1+0x778=10,a1+0x77c=11,a1+0x780=12
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=9,a1+0x774=10,a1+0x778=11,a1+0x77c=12,a1+0x780=7
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=10,a1+0x774=11,a1+0x778=12,a1+0x77c=7,a1+0x780=8
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=11,a1+0x774=12,a1+0x778=7,a1+0x77c=8,a1+0x780=9
#include "port/types.h"
#include "math/vec.h"
struct Floater;
extern "C" {
Floater* fn_80099780(const char* type, const char* model, const char*, const char*, const Vec3f& pos, int, float yaw);   // create an actor
void fn_800DF4AC(Floater*, float);
void fn_800DF4B4(Floater*, int);
}
struct River {
    char p0[0x34];
    Vec3f pos;                  // 0x34
    char p40[0x76c - 0x40];
    S32 id;                     // 0x76c
    S32 mode[5];                // 0x770
    F32 speed;                  // 0x784
    const Vec3f& Pos() const { return pos; }
};
// Spawns up to five floaters around the actor: each mode[] picks one of six models, the first floater is at the actor,
// the others at (+-K, 0, +-K) from it; each gets the actor's speed and id. A failed creation ends the function.
// `at` declares the position v in the arm that uses it.
#define SPAWN(name, at, yaw) { \
        at; \
        f = fn_80099780("River Floater", name, "", "", v, -1, yaw); \
        if (!f) return; \
        fn_800DF4AC(f, p->speed); \
        fn_800DF4B4(f, p->id); \
    }
#define GROUP(m, at, yaw) \
    if (m == 7) SPAWN("RR2_FloaterA", at, yaw) \
    else if (m == 8) SPAWN("RR2_FloaterADark", at, yaw) \
    else if (m == 9) SPAWN("RR2_FloaterB", at, yaw) \
    else if (m == 10) SPAWN("RR2_FloaterBDark", at, yaw) \
    else if (m == 11) SPAWN("RR2_FloaterC", at, yaw) \
    else if (m == 12) SPAWN("RR2_FloaterCDark", at, yaw)
extern "C" void fn_80090BC4(River* p)
{
    Floater* f;
    GROUP(p->mode[0], const Vec3f& v = p->pos, 0.0f)
    GROUP(p->mode[1], PORT_TEMP(Vec3f, v)(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    GROUP(p->mode[2], PORT_TEMP(Vec3f, v)(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    GROUP(p->mode[3], PORT_TEMP(Vec3f, v)(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    GROUP(p->mode[4], PORT_TEMP(Vec3f, v)(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
}
