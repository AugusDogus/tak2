// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x4ac=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x4ac=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Motion { char pad[0xa0]; VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void SetSpeed(float); virtual void a13(); virtual void a14(); virtual void SetLean(float); virtual void SetTurn(float); };
static inline void SetRow(Mtx33& m, int r, Vec3f v) { m.m[r * 3] = v.x; m.m[r * 3 + 1] = v.y; m.m[r * 3 + 2] = v.z; }
// Equivalent (53%): the original forwards each row's x through a register and reloads y/z from the by-value temporary; literal pool 0x8035EBCC is private.
// Resets the vehicle: motion (+0x40c) speed, lean and turn to 0, the ride values (+0x67c..+0x6b4) cleared and the
// rotation (+0x40) restored row by row from the rest rotation (+0x6e0).
extern "C" void fn_800F4164(char* o)
{
    ((Motion*)(o + 0x40c))->SetSpeed(0.0f);
    F(F32, o, 0x4dc) = 0.0f;
    ((Motion*)(o + 0x40c))->SetTurn(0.0f);
    ((Motion*)(o + 0x40c))->SetLean(0.0f);
    float zero = 0.0f;
    F(F32, o, 0x684) = zero;
    F(S32, o, 0x67c) = 0;
    F(F32, o, 0x694) = zero;
    F(F32, o, 0x698) = zero;
    F(F32, o, 0x680) = zero;
    F(F32, o, 0x6b4) = zero;
    Mtx33& dst = F(Mtx33, o, 0x40);
    Mtx33& src = F(Mtx33, o, 0x6e0);
    SetRow(dst, 0, Vec3f(src.m[0], src.m[1], src.m[2]));
    SetRow(dst, 1, Vec3f(src.m[3], src.m[4], src.m[5]));
    SetRow(dst, 2, Vec3f(src.m[6], src.m[7], src.m[8]));
}
