#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1,a1+0x918=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1,a1+0x918=0x42000000,a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000 PPC_RET=fn_800DA5B8=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000,0x92300934=5 PPC_RET=fn_800DA5B8=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0,0x92000918=0x43480000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000,0x92000918=0x41200000,0x92000910=0x42c80000,0x92000038=0 PPC_RET=fn_800DA5B8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0,0x92000918=0x41200000,0x92000910=0,0x92000038=0,0x92000850=0x41a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000,0x92000918=0x41200000,0x92000910=0,0x92000038=0,0x92000850=0x40000000 PPC_RET=fn_800DA5B8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0,0x92000918=0x41200000,0x92000910=0,0x92000038=0,0x92000850=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x92000a7c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=4
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800DA1F0(char*, char*);          // group: release a member
char* fn_800DA5B8(char*, char*, int);    // group: a partner in the given phase
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
// Phase step of a creature's swipe attack. With +0x870 set and the target closer than 16 it switches to state 0x10
// (+0x944 = 3) at once. Otherwise, not while busy: phase 0 turns to the target point, raises +0x97c by 1, plays
// 0x900 (action 1, busy). Phase 1: a dead target plays 0xc00; a group partner in phase 5 is joined (state 0xa);
// a target beyond 150 or more than 5 above releases the group slot and returns to state 1; within reach +0x850 it
// attacks again (action 0); else it releases the slot and goes to state 7.
extern "C" void fn_800C14EC(char* s)
{
    if (F(S32, s, 0x870) != 0 && !OGe(F(F32, s, 0x918), 16.0f)) {
        F(S32, s, 0x944) = 3;
        fn_800B65C8(s, 0x10);
        return;
    }
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        F(F32, s, 0xa30) = F(F32, s, 0x91c);
        F(F32, s, 0xa34) = 0.05f;
        F(S32, s, 0xa28) = 1;
        F(S32, s, 0xa24) = 1;
        PORT_TEMP0(Vec3f, p);
        p.x = F(F32, s, 0x90c); p.y = F(F32, s, 0x910); p.z = F(F32, s, 0x914);
        fn_800B5820(s, &p);
        F(F32, s, 0x97c) = F(F32, s, 0x97c) + 1.0f;
        fn_8023B8C8(s, 0x900, 1, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    }
    case 1: {
        if (!OGt(F(F32, F(GP(char), s, 0x908), 0x21c), 0.0f)) {
            fn_8023B8C8(s, 0xc00, 0, 0, 0);
            return;
        }
        char* m = 0;
        if (F(GP(char), s, 0xa7c) != 0) m = fn_800DA5B8(F(GP(char), s, 0xa7c), s, 5);
        if (m != 0 && F(S32, m, 0x934) == 5) {
            F(GP(char), s, 0x94c) = m;
            fn_800B65C8(s, 0xa);
            return;
        }
        float d = F(F32, s, 0x918);
        if (OGt(d, 150.0f) || !OLe(F(F32, s, 0x910) - F(F32, s, 0x38), 5.0f)) {
            if (F(GP(char), s, 0xa7c) != 0) fn_800DA1F0(F(GP(char), s, 0xa7c), s);
            fn_800B65C8(s, 1);
            return;
        }
        if (!OGt(d, F(F32, s, 0x850))) {
            fn_800B6808(s, 0);
            return;
        }
        if (F(GP(char), s, 0xa7c) != 0) fn_800DA1F0(F(GP(char), s, 0xa7c), s);
        fn_800B65C8(s, 7);
        break;
    }
    }
}
