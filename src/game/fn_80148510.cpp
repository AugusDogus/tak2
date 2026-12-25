// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000,a1+0x110=0x3f800000 PPC_RET=fn_802B0008=60
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000,a1+0x110=0x3e800000 PPC_RET=fn_802B0008=600
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000 PPC_RET=fn_802B0008=100
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000 PPC_RET=fn_802B0008=100
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" unsigned fn_802B0008(char*);        // current animation frame
struct Owner {
    char p0[0x30];
    VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void Moved();
};
struct Body : Owner { Vec3f pos; char p40[0x40]; GP(char) anim; char p84[0x2e8]; F32 yaw; };
struct Move { GP(Body) o; char p4[0xfc]; Vec3f vel; F32 turn, end, last; };
// Scripted move driven by the owner's animation: the animation time (frame / 300, capped at +0x110) advances from
// the last time (+0x114); the owner moves by the velocity (+0x100) and turns by the yaw rate (+0x10c) over that
// step, then its move hook runs.
extern "C" void fn_80148510(Move* c)
{
    float t = (float)fn_802B0008(c->o->anim + 0x108) * 0.0033333334f;
    if (!(t <= c->end)) t = c->end;
    float dt = t - c->last;
    c->last = t;
    c->o->pos += c->vel * dt;
    c->o->yaw += c->turn * dt;
    c->o->Moved();
}
