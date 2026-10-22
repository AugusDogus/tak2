// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=0,0x9200086c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=0,0x9200086c=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=1,0x92000a7c=0x92100000,0x92200934=5,0x92000918=0x3f800000,0x92000850=0x40000000,0x92000910=0,0x92000038=0 PPC_RET=fn_800DA5B8=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=1,0x92000a7c=0,0x92000918=0x3f800000,0x92000850=0x40000000,0x92000910=0x42c80000,0x92000038=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=1,0x92000a7c=0x92100000,0x92000918=0x41200000,0x92000850=0x40000000 PPC_RET=fn_800DA5B8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=0,0x92000a7c=0,0x92000918=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=0,0x92000a7c=0x92100000,0x92200934=5,0x92000918=0x42200000 PPC_RET=fn_800DA5B8=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=0,0x92000a7c=0x92100000,0x92200934=4,0x92000918=0x42200000 PPC_RET=fn_800DA5B8=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=0,0x92000a7c=0,0x92000918=0x43480000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=0,0x92000a7c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x9200086c=1,0x92000a7c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_80405F88[4];             // RNG
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
char* fn_800DA5B8(char*, char*, int);    // group: a partner in the given phase
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline void Wander(char* s)
{
    F(F32, s, 0xa2c) = F(S32, s, 0x86c) != 0 ? 0.0f : 1.5f;
    F(F32, s, 0xa30) = fn_801CDFCC((S32*)lbl_80405F88, -1.0f, 1.0f);
    F(F32, s, 0xa34) = 0.1f;
    F(S32, s, 0xa28) = 0;
}
// Phase step of a creature's wander state (not while busy): it drifts at speed 1.5 (0 with a follow-up, +0x86c)
// with a random turn. Phase 0 starts animation 0x100 (action 1). Phase 1 looks for something to do: a group
// partner in phase 5 is joined (state 0xa); with a follow-up, a target within reach +0x850 and no more than 5
// above starts state 3; without one, a target closer than 25 (squared) starts state 9 and one closer than 100
// state 7.
extern "C" void fn_800BAD50(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        Wander(s);
        fn_8023B8C8(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1: {
        Wander(s);
        char* m = 0;
        if (F(GP(char), s, 0xa7c) != 0) m = fn_800DA5B8(F(GP(char), s, 0xa7c), s, 5);
        if (F(S32, s, 0x86c) != 0) {
            if (m != 0 && F(S32, m, 0x934) == 5) {
                F(GP(char), s, 0x94c) = m;
                fn_800B65C8(s, 0xa);
            }
            if (!OGe(F(F32, s, 0x918), F(F32, s, 0x850)) && !OGt(F(F32, s, 0x910) - F(F32, s, 0x38), 5.0f))
                fn_800B65C8(s, 3);
        } else {
            float d = F(F32, s, 0x918);
            if (!OGe(d, 25.0f)) {
                fn_800B65C8(s, 9);
                return;
            }
            if (m != 0 && F(S32, m, 0x934) == 5) {
                F(GP(char), s, 0x94c) = m;
                fn_800B65C8(s, 0xa);
                return;
            }
            if (!OGe(d, 100.0f)) fn_800B65C8(s, 7);
        }
        break;
    }
    }
}
