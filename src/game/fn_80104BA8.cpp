// ppcdiff-run: --sane PPC_POKE=a1+0x10=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x10=0x92000000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
// Owns .rodata 0x8035F32C-0x8035F33C: the -1000 of fn_80104B8C (defined here so the 4-byte gap between the pools of
// fn_80104A24 and this unit stays split) followed by the literals 0, -4, 0.5 used only here.
extern "C" const float lbl_8035F32C[1] __attribute__((section(".rodata"))) = { -1000.0f };
// Behind camera setup: the target (+0x2c) is 4 units behind the owner (+0x10) in its frame, raised by 0.5; the eye
// (+0x20) is the owner's position.
extern "C" void fn_80104BA8(char* c)
{
    Vec3f v(0.0f, 0.0f, -4.0f);
    Vec3f* pv = &v;
    char* ow = F(GP(char), c, 0x10);
    *pv = *pv * F(Mtx33, ow, 0x40);
    *pv = *pv + F(Vec3f, ow, 0x34);
    pv->y += 0.5f;
    F(Vec3f, c, 0x2c) = *pv;
    F(Vec3f, c, 0x20) = F(Vec3f, F(GP(char), c, 0x10), 0x34);
}
