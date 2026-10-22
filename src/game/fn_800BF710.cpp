// ppcdiff-run: --sane PPC_POKE=a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=2
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1 PPC_RET=fn_800D5BC8=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1 PPC_RET=fn_800D5BC8=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x41200000,a1+0x838=0x3f800000 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3f000000,a1+0x838=0x3f800000,a1+0x920=0x40000000 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3f000000,a1+0x838=0x3f800000,a1+0x920=0x3dcccccd PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3f000000,a1+0x850=0x3f800000,a1+0x838=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x41200000,a1+0x850=0x3f800000,a1+0x838=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3fc00000,a1+0x850=0x3f800000,a1+0x838=0x40000000 PPC_RET=fn_800D5BC8=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B5F04(char* p);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_800D5BC8(char*, float);
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Phase step of a creature's chase (always facing the target point +0x90c). Phase 0 sets speed 2.5, plays 0xb00
// and goes to action 1. Phase 1 keeps running; when blocked (fn_800D5BC8, 2.0) it stops: back to state 1 if the
// target is beyond +0x838, to state 2 if it is more than 30 degrees off (+0x920), else animation 0x100. Unblocked
// it attacks (state 3) within reach +0x850 and gives up (state 1) beyond +0x838.
extern "C" void fn_800BF710(char* s)
{
    Vec3f p = F(Vec3f, s, 0x90c);
    fn_800B5820(s, &p);
    switch (F(S32, s, 0x934)) {
    case 0:
        F(F32, s, 0xa2c) = 2.5f;
        fn_8023B8C8(s, 0xb00, 0, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(F32, s, 0xa34) = 0.0f;
        F(S32, s, 0xa24) = 1;
        F(S32, s, 0xa28) = 1;
        if (fn_800D5BC8(s, 2.0f) != 0) {
            if (!OLe(F(F32, s, 0x918), F(F32, s, 0x838))) {
                fn_800B65C8(s, 1);
            } else if (!OLe(Fabs(F(F32, s, 0x920)), lbl_80406F88 * 30.0f)) {
                fn_800B5F04(s);
                fn_800B65C8(s, 2);
            } else {
                fn_800B5F04(s);
                fn_8023B8C8(s, 0x100, 0, 0, 0);
            }
            F(S32, s, 0xa20) = 0;
            fn_801E8AE8(s, 0.0f);
        } else {
            float d = F(F32, s, 0x918);
            if (!OGt(d, F(F32, s, 0x850))) fn_800B65C8(s, 3);
            else if (!OLe(d, F(F32, s, 0x838))) fn_800B65C8(s, 1);
        }
        break;
    }
}
