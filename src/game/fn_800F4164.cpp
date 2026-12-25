// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=a1+0x4ac=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x4ac=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Motion { char pad[0xa0]; VS8(a) virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void SetSpeed(float); virtual void a13(); virtual void a14(); virtual void SetLean(float); virtual void SetTurn(float); };
static inline void SetRow(Mtx33& m, int r, const Vec3f& v) { m.m[r * 3] = v.x; m.m[r * 3 + 1] = v.y; m.m[r * 3 + 2] = v.z; }
static inline Vec3f GetRow(const Mtx33& m, int r) { return Vec3f(m.m[r * 3], m.m[r * 3 + 1], m.m[r * 3 + 2]); }
// Resets the vehicle: motion (+0x40c) speed, lean and turn to 0, the ride values (+0x67c..+0x6b4) cleared and the
// rotation (+0x40) restored row by row from the rest rotation (+0x6e0).
extern "C" void fn_800F4164(char* o)
{
    ((Motion*)(o + 0x40c))->SetSpeed(0.0f);
    F(F32, o, 0x4dc) = 0.0f;
    ((Motion*)(o + 0x40c))->SetTurn(0.0f);
    ((Motion*)(o + 0x40c))->SetLean(0.0f);
    F(S32, o, 0x67c) = 0;
    F(F32, o, 0x694) = 0.0f;
    F(F32, o, 0x698) = 0.0f;
    F(F32, o, 0x680) = 0.0f;
    F(F32, o, 0x6b4) = 0.0f;
    F(F32, o, 0x684) = 0.0f;
    SetRow(F(Mtx33, o, 0x40),0,GetRow(F(Mtx33, o, 0x6e0),0));
    SetRow(F(Mtx33, o, 0x40),1,GetRow(F(Mtx33, o, 0x6e0),1));
    SetRow(F(Mtx33, o, 0x40),2,GetRow(F(Mtx33, o, 0x6e0),2));
}
