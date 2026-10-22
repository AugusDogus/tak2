// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000,a1+0x110=0x3f800000 PPC_RET=fn_802B0008=60
// ppcdiff-run: --sane PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000,a1+0x110=0x3e800000 PPC_RET=fn_802B0008=600
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000 PPC_RET=fn_802B0008=100
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0=0x92000000,0x92000080=0x92100000,0x92000030=0x92200000 PPC_RET=fn_802B0008=100
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
unsigned short fn_802B0008(char*);        // current animation frame
}
struct Owner { char pad[0x30]; VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void Moved(); };
// Equivalent: the unsigned-to-float conversion brings the compiler's magic double into the pool.
// Scripted move driven by the owner's animation: the animation time (frame / 300, capped at +0x110) advances from
// the last time (+0x114); the owner moves by the velocity (+0x100) and turns by the yaw rate (+0x10c) over that
// step, then its move hook runs.
extern "C" void fn_80148510(char* c)
{
    float t = (float)(U32)fn_802B0008(F(GP(char), F(GP(char), c, 0), 0x80) + 0x108) * 0.0033333334f;
    if (!OLe(t, F(F32, c, 0x110))) t = F(F32, c, 0x110);
    float dt = t - F(F32, c, 0x114);
    F(F32, c, 0x114) = t;
    F(Vec3f, F(GP(char), c, 0), 0x34) += F(Vec3f, c, 0x100) * dt;
    F(F32, F(GP(char), c, 0), 0x36c) += F(F32, c, 0x10c) * dt;
    F(GP(Owner), c, 0)->Moved();
}
