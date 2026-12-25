#include "port/types.h"
struct Fx {
    char pad[0x60]; F32 attack, hold, decay; char pad2[8]; F32 time, age, level; char pad3[0x20]; S32 looping;
};
extern "C" void fn_80309E04(Fx*, char* M);   // M (r4) passes through untouched (retlive --args 2026-10-07)

// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x3f800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x3f800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3fc00000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x40200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x00000000,0x92000068=0x40400000,0x92000074=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0x00000000,0x92000064=0x00000000,0x92000068=0x40400000,0x92000074=0x40600000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=1,0x92000060=0x3f800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,f1=0.25 PPC_POKE=0x920000a0=0,0x92000060=0xbf800000,0x92000064=0x40000000,0x92000068=0x40400000,0x92000074=0x3f000000
// Envelope step (attack +0x60, hold +0x64, decay +0x68, phase time +0x74, age +0x78, level +0x7c, +0xa0 looping):
// consume the finished attack/hold phase, set the level, update; 0 once the decay is over.
extern "C" int fn_80309CCC(Fx* p, float dt, char* M) {
    p->time += dt;
    p->age += dt;
    if (p->looping) {
        fn_80309E04(p, M);
        return 1;
    }
    if (p->time > p->attack && p->attack > 0.0f) {
        p->time -= p->attack;
        p->attack = 0.0f;
    } else if (p->attack == 0.0f && p->time > p->hold && p->hold > 0.0f) {
        p->time -= p->hold;
        p->hold = 0.0f;
    }
    if (p->attack > 0.0f) {
        p->level = 1.0f - (p->attack - p->time) / p->attack;
    } else if (p->hold > 0.0f) {
        p->level = 1.0f;
    } else {
        p->level = (p->decay - p->time) / p->decay;
        if (p->time > p->decay) return 0;
    }
    fn_80309E04(p, M);
    return 1;
}
