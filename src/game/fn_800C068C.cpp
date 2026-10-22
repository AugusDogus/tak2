// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0,0x92000918=0x40a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0,0x92000918=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0,0x920008dc=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0,0x92000918=0x40000000,0x92000850=0x41200000,0x92300008=0x00000600,0x92000898=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0,0x92000918=0x40000000,0x92000850=0x41200000,0x92300008=0x00000500,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0x3f800000,0x92000918=0x40000000,0x92000850=0x41200000,0x92300008=0x00000600,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0x3f800000,0x92000918=0x43480000,0x92000850=0x41200000,0x92300008=0x00000600,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0x3f800000,0x92000918=0x42c80000,0x92000850=0x41200000,0x92300008=0x00000100,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5,0x9210021c=0,0x92000918=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5,0x9210021c=0x3f800000,0x92000918=0x43480000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5,0x9210021c=0x3f800000,0x92000918=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800939CC(char*, int);
void fn_800B5FAC(char*);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_80294BF0(void*);
}
static inline int Anim(char* s) { return F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa); }
// Phase step of a creature's melee attack (not while busy). Phase 0: the effect +0x8dc is stopped, turn values
// set, and by the target distance +0x918 either the far swing (0x500, damage kind 1) or the near one (0x600, kind
// 0xd with the hit shape 0x19) starts; action 1, busy. Phase 1: with the target dead (health <= 0) it wraps up
// (action 5); in reach it attacks again (action 0); otherwise it goes back to chasing (state 1 beyond 150, else 7);
// the near swing keeps it busy. Phase 5 plays 0xc00 and, while the target lives, returns to chasing.
extern "C" void fn_800C068C(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        if (F(GP(void), s, 0x8dc) != 0) {
            fn_80294BF0(F(GP(void), s, 0x8dc));
            F(GP(void), s, 0x8dc) = 0;
        }
        float dist = F(F32, s, 0x918);
        F(F32, s, 0xa34) = 0.05f;
        F(F32, s, 0xa30) = F(F32, s, 0x91c);
        F(S32, s, 0xa28) = 1;
        F(S32, s, 0xa24) = 1;
        if (!OLe(dist, 4.0f)) {
            F(S32, s, 0x77c) = 1;
            fn_8023B8C8(s, 0x500, 1, 0, 0);
        } else {
            F(S32, s, 0x77c) = 0xd;
            fn_800939CC(s, 0x19);
            fn_8023B8C8(s, 0x600, 1, 0, 0);
        }
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    }
    case 1:
        F(S32, s, 0xa24) = 1;
        F(S32, s, 0xa28) = 1;
        F(F32, s, 0xa30) = F(F32, s, 0x91c);
        F(F32, s, 0xa34) = 0.05f;
        fn_800B5FAC(s);
        if (!OGt(F(F32, F(GP(char), s, 0x908), 0x21c), 0.0f)) {
            if (F(S32, s, 0x898) != 0) fn_800B6A34(s, 0);
            fn_800B6808(s, 5);
        } else if (!OGt(F(F32, s, 0x918), F(F32, s, 0x850))) {
            fn_800B6808(s, 0);
            return;
        } else if (!OLe(F(F32, s, 0x918), 150.0f)) {
            fn_800B65C8(s, 1);
        } else {
            fn_800B65C8(s, 7);
        }
        if (Anim(s) == 0x600) {
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    case 5:
        fn_8023B8C8(s, 0xc00, 0, 0, 0);
        if (!OLe(F(F32, F(GP(char), s, 0x908), 0x21c), 0.0f)) {
            if (!OLe(F(F32, s, 0x918), 150.0f)) fn_800B65C8(s, 1);
            else fn_800B65C8(s, 7);
        }
        break;
    }
}
