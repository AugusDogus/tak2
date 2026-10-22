// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=7,a1+0x830=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=8,a1+0x830=0x3e000000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x830=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x824=9,a1+0x830=0x3e000000
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
}
// Self-inflicted hit of the creature (s), e.g. from its own hazard: fills the hit record as a hazard hit of kind
// 0x55 and strength 0x10 by its target (+0x908) from one unit below its own position, direction straight up,
// takes 0.25 (stances 7 / 8) or 0.2 off +0x830 and goes to state 5 when that is used up, else to state 4 /
// action 0. (The original also computes a point one unit behind the creature and discards it.)
extern "C" void fn_800B7238(char* s)
{
    F(S32, s, 0xa40) = 0;
    F(S32, s, 0xa44) = 1;
    F(S32, s, 0xa4c) = 0x10;
    F(S32, s, 0xa50) = 0x55;
    F(S32, s, 0xa3c) = 1;
    F(U32, s, 0xa38) = F(U32, s, 0x908);
    F(Vec3f, s, 0xa54) = F(Vec3f, s, 0x34);
    F(F32, s, 0xa58) = F(F32, s, 0xa58) - 1.0f;
    F(F32, s, 0xa60) = 0.0f;
    F(F32, s, 0xa64) = 1.0f;
    F(F32, s, 0xa68) = 0.0f;
    F(Vec3f, s, 0xa6c) = F(Vec3f, s, 0x34);
    S32 st = F(S32, s, 0x824);
    if (st == 7 || st == 8) F(F32, s, 0x830) = F(F32, s, 0x830) - 0.25f;
    else F(F32, s, 0x830) = F(F32, s, 0x830) - 0.2f;
    if (!OGt(F(F32, s, 0x830), 0.0f)) {
        fn_800B65C8(s, 5);
    } else {
        fn_800B65C8(s, 4);
        fn_800B6808(s, 0);
    }
}
