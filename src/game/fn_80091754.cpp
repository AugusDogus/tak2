// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=14,a1+0x778=15,a1+0x77c=16,a1+0x780=17
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=14,a1+0x774=15,a1+0x778=16,a1+0x77c=17,a1+0x780=18
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=15,a1+0x774=16,a1+0x778=17,a1+0x77c=18,a1+0x780=13
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=16,a1+0x774=17,a1+0x778=18,a1+0x77c=13,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=17,a1+0x774=18,a1+0x778=13,a1+0x77c=14,a1+0x780=15
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=18,a1+0x774=13,a1+0x778=14,a1+0x77c=15,a1+0x780=16
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=13,a1+0x774=14,a1+0x778=15,a1+0x77c=16,a1+0x780=17
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=18,a1+0x774=17,a1+0x778=16,a1+0x77c=15,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=14,a1+0x774=13,a1+0x778=18,a1+0x77c=13,a1+0x780=15
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=15,a1+0x774=15,a1+0x778=15,a1+0x77c=15,a1+0x780=15
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=16,a1+0x774=17,a1+0x778=18,a1+0x77c=13,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=19,a1+0x774=12,a1+0x778=13,a1+0x77c=18,a1+0x780=18
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=13,a1+0x774=14,a1+0x778=15,a1+0x77c=16,a1+0x780=17
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=14,a1+0x774=15,a1+0x778=16,a1+0x77c=17,a1+0x780=18
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=15,a1+0x774=16,a1+0x778=17,a1+0x77c=18,a1+0x780=13
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=16,a1+0x774=17,a1+0x778=18,a1+0x77c=13,a1+0x780=14
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=17,a1+0x774=18,a1+0x778=13,a1+0x77c=14,a1+0x780=15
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
    if (m == 13) SPAWN("RR3_FloaterA", at, yaw) \
    else if (m == 14) SPAWN("RR3_FloaterADark", at, yaw) \
    else if (m == 15) SPAWN("RR3_FloaterB", at, yaw) \
    else if (m == 16) SPAWN("RR3_FloaterBDark", at, yaw) \
    else if (m == 17) SPAWN("RR3_FloaterC", at, yaw) \
    else if (m == 18) SPAWN("RR3_FloaterCDark", at, yaw)
extern "C" void fn_80091754(River* p)
{
    Floater* f;
    GROUP(p->mode[0], const Vec3f& v = p->pos, 0.0f)
    GROUP(p->mode[1], PORT_TEMP(Vec3f, v)(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    GROUP(p->mode[2], PORT_TEMP(Vec3f, v)(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    GROUP(p->mode[3], PORT_TEMP(Vec3f, v)(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    GROUP(p->mode[4], PORT_TEMP(Vec3f, v)(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
}
