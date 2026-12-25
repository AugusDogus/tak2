// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=1,a1+0x774=2,a1+0x778=3,a1+0x77c=4,a1+0x780=5
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=6,a1+0x774=5,a1+0x778=4,a1+0x77c=3,a1+0x780=2
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=2,a1+0x774=1,a1+0x778=6,a1+0x77c=1,a1+0x780=3
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=3,a1+0x774=3,a1+0x778=3,a1+0x77c=3,a1+0x780=3
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=4,a1+0x774=5,a1+0x778=6,a1+0x77c=1,a1+0x780=2
// ppcdiff-run: PPC_RET=fn_80099780=0x92000000 PPC_POKE=a1+0x770=7,a1+0x774=0,a1+0x778=1,a1+0x77c=6,a1+0x780=6
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=1,a1+0x774=2,a1+0x778=3,a1+0x77c=4,a1+0x780=5
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=2,a1+0x774=3,a1+0x778=4,a1+0x77c=5,a1+0x780=6
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=3,a1+0x774=4,a1+0x778=5,a1+0x77c=6,a1+0x780=1
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=4,a1+0x774=5,a1+0x778=6,a1+0x77c=1,a1+0x780=2
// ppcdiff-run: PPC_RET=fn_80099780=0 PPC_POKE=a1+0x770=5,a1+0x774=6,a1+0x778=1,a1+0x77c=2,a1+0x780=3
#include "port/types.h"
#include "math/vec.h"
struct Floater;
struct Raft {
    char pad0[0x34]; Vec3f pos; char pad40[0x72c]; S32 group; S32 kind[5]; F32 speed;
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
Floater* fn_80099780(const char*, const char*, const char*, const char*, const Vec3f&, int, float);   // create an effect by name
int fn_800DF4AC(Floater*, float);
int fn_800DF4B4(Floater*, int);
}
// Spawns up to five river floaters around the object: kind[i] (1..6, else none) picks the model, the first at the
// object, the others on the diagonal at -1.25, 1.25, -2.5, 2.5; each gets the speed and the group.
// A failed creation ends the function.
#define SPAWN(name, at, t) { \
        f = fn_80099780("River Floater", name, "", "", at, -1, t); \
        if (!f) return; \
        fn_800DF4AC(f, p->speed); \
        fn_800DF4B4(f, p->group); \
    }
extern "C" void fn_80090034(Raft* p)
{
    Floater* f;
    if (p->kind[0] == 1) SPAWN("RR1_FloaterA", p->pos, 0.0f)
    else if (p->kind[0] == 2) SPAWN("RR1_FloaterADark", p->pos, 0.0f)
    else if (p->kind[0] == 3) SPAWN("RR1_FloaterB", p->pos, 0.0f)
    else if (p->kind[0] == 4) SPAWN("RR1_FloaterBDark", p->pos, 0.0f)
    else if (p->kind[0] == 5) SPAWN("RR1_FloaterC", p->pos, 0.0f)
    else if (p->kind[0] == 6) SPAWN("RR1_FloaterCDark", p->pos, 0.0f)
    if (p->kind[1] == 1) SPAWN("RR1_FloaterA", Vec3f(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    else if (p->kind[1] == 2) SPAWN("RR1_FloaterADark", Vec3f(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    else if (p->kind[1] == 3) SPAWN("RR1_FloaterB", Vec3f(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    else if (p->kind[1] == 4) SPAWN("RR1_FloaterBDark", Vec3f(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    else if (p->kind[1] == 5) SPAWN("RR1_FloaterC", Vec3f(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    else if (p->kind[1] == 6) SPAWN("RR1_FloaterCDark", Vec3f(p->Pos().x - 1.25f, p->Pos().y, p->Pos().z - 1.25f), 2.0f)
    if (p->kind[2] == 1) SPAWN("RR1_FloaterA", Vec3f(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    else if (p->kind[2] == 2) SPAWN("RR1_FloaterADark", Vec3f(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    else if (p->kind[2] == 3) SPAWN("RR1_FloaterB", Vec3f(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    else if (p->kind[2] == 4) SPAWN("RR1_FloaterBDark", Vec3f(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    else if (p->kind[2] == 5) SPAWN("RR1_FloaterC", Vec3f(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    else if (p->kind[2] == 6) SPAWN("RR1_FloaterCDark", Vec3f(p->Pos().x + 1.25f, p->Pos().y, p->Pos().z + 1.25f), 3.0f)
    if (p->kind[3] == 1) SPAWN("RR1_FloaterA", Vec3f(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    else if (p->kind[3] == 2) SPAWN("RR1_FloaterADark", Vec3f(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    else if (p->kind[3] == 3) SPAWN("RR1_FloaterB", Vec3f(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    else if (p->kind[3] == 4) SPAWN("RR1_FloaterBDark", Vec3f(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    else if (p->kind[3] == 5) SPAWN("RR1_FloaterC", Vec3f(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    else if (p->kind[3] == 6) SPAWN("RR1_FloaterCDark", Vec3f(p->Pos().x - 2.5f, p->Pos().y, p->Pos().z - 2.5f), 4.0f)
    if (p->kind[4] == 1) SPAWN("RR1_FloaterA", Vec3f(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
    else if (p->kind[4] == 2) SPAWN("RR1_FloaterADark", Vec3f(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
    else if (p->kind[4] == 3) SPAWN("RR1_FloaterB", Vec3f(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
    else if (p->kind[4] == 4) SPAWN("RR1_FloaterBDark", Vec3f(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
    else if (p->kind[4] == 5) SPAWN("RR1_FloaterC", Vec3f(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
    else if (p->kind[4] == 6) SPAWN("RR1_FloaterCDark", Vec3f(p->Pos().x + 2.5f, p->Pos().y, p->Pos().z + 2.5f), 5.0f)
}
