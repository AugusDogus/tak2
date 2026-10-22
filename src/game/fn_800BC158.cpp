#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x918=0x41200000,a1+0x838=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x918=0x3f800000,a1+0x838=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0,a1+0x918=0x3f800000,a1+0x850=0x40000000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0,a1+0x918=0x40a00000,a1+0x850=0x40000000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0,a1+0x918=0x42c80000,a1+0x850=0x40000000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1,a1+0x920=0x3f800000,a1+0x918=0x3f800000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1,a1+0x920=0x3dcccccd,a1+0x918=0x3f800000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1,a1+0x920=0x3dcccccd,a1+0x918=0x42c80000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B5E50(char*);
void fn_800B5F04(char* p);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
static inline void Face(char* s)
{
    PORT_TEMP0(Vec3f, p);
    p.x = F(F32, s, 0x90c); p.y = F(F32, s, 0x910); p.z = F(F32, s, 0x914);
    fn_800B5820(s, &p);
}
// Phase step of a creature's ranged attack (not while busy). Phase 0: out of range (+0x918 > +0x838) it returns
// to state 1; else it faces the target point, turns (time |+0x988| / 8) and plays the wind-up 0x600 (action 1,
// busy). Phase 1 fires (fn_800B5E50), plays 0xf00, action 5. Phase 5: without a follow-up (+0x86c) it keeps facing
// and goes to state 7 when the target is within reach +0x850, or, beyond range + 3, plays 0x1200 and returns to
// state 1 (busy); with a follow-up it repeats (action 0) when not aligned (|+0x920| > 0.5) or out of range.
extern "C" void fn_800BC158(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        if (!OLe(F(F32, s, 0x918), F(F32, s, 0x838))) {
            fn_800B65C8(s, 1);
            return;
        }
        Face(s);
        F(S32, s, 0xa28) = 1;
        F(F32, s, 0xa34) = Fabs(F(F32, s, 0x988)) * 0.125f;
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        fn_8023B8C8(s, 0x600, 0, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    case 1:
        fn_800B5E50(s);
        fn_8023B8C8(s, 0xf00, 0, 0, 0);
        fn_800B6808(s, 5);
        break;
    case 5:
        if (F(S32, s, 0x86c) == 0) {
            Face(s);
            float d = F(F32, s, 0x918);
            float reach = F(F32, s, 0x850);
            F(F32, s, 0xa30) = F(F32, s, 0x984);
            F(F32, s, 0xa34) = 0.0f;
            F(S32, s, 0xa28) = 1;
            F(S32, s, 0xa24) = 1;
            if (!OGt(d, reach)) {
                fn_800B65C8(s, 7);
                return;
            }
            if (!OLe(d, F(F32, s, 0x838) + 3.0f)) {
                fn_800B5F04(s);
                fn_8023B8C8(s, 0x1200, 0, 0, 0);
                fn_800B65C8(s, 1);
                F(S32, s, 0x960) = 1;
                F(F32, s, 0x964) = lbl_803D527C[0];
            }
        } else {
            if (OGt(Fabs(F(F32, s, 0x920)), 0.5f) || !OLe(F(F32, s, 0x918), F(F32, s, 0x838))) fn_800B6808(s, 0);
        }
        break;
    }
}
