// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
// Refreshes the two world-space attachment points (+0x340, +0x34c) of a rider from their local offsets
// (+0x334, +0x358) through the owner's rotation (+0x40) and position (+0x34).
extern "C" void fn_80110AD8(char* o)
{
    F(Vec3f, o, 0x340) = F(Vec3f, o, 0x334) * F(Mtx33, o, 0x40) + F(Vec3f, o, 0x34);
    F(Vec3f, o, 0x34c) = F(Vec3f, o, 0x358) * F(Mtx33, o, 0x40) + F(Vec3f, o, 0x34);
}
