#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3,a1+0xa7c=0
// ppcdiff-run: PPC_ARGS=a2=5 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3
// ppcdiff-run: PPC_ARGS=a2=0x13 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3,a1+0xa7c=0
// ppcdiff-run: PPC_ARGS=a2=0x10 PPC_POKE=a1+0x96c=0,a1+0x824=6,a1+0x904=1,a1+0x928=3
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x96c=0,a1+0x824=6,a1+0x904=1,a1+0x928=4
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x96c=0,a1+0x824=1,a1+0x928=3
// ppcdiff-run: PPC_ARGS=a2=3 PPC_POKE=a1+0x96c=1
// ppcdiff-run: PPC_ARGS=a2=7 PPC_POKE=a1+0x96c=0,a1+0x824=6,a1+0x904=0,a1+0x928=3
extern "C" F32 lbl_803D527C[];
struct Creature {
    char pad0[0x824]; S32 kind;
    char pad828[8]; F32 speed;             // +0x830
    char pad834[0x904 - 0x834]; S32 m904;
    char pad908[0x20]; S32 state, prevState, m930;    // +0x928
    char pad934[0xc]; S32 count;           // +0x940
    char pad944[0xc]; F32 stateTime;       // +0x950
    char pad954[0xc]; S32 m960;
    char pad964[8]; S32 locked;            // +0x96c
    char pad970[4]; S32 m974;
    char pad978[0xa7c - 0x978]; GP(char) group;
};
extern "C" void fn_800B6808(Creature*, int);
extern "C" int fn_800DA568(char*, int, int);
extern "C" void fn_800B65C8(Creature* p, int s)
{
    if (p->locked) return;
    if (p->kind == 6 && p->m904 && s != 5 && s != 0x10) return;
    p->prevState = p->state;
    if (s == p->prevState) return;
    if (s == 0) {
        p->prevState = -1;
        p->m930 = -1;
    }
    p->m960 = 0;
    p->m974 = 0;
    fn_800B6808(p, 0);
    p->state = s;
    p->stateTime = lbl_803D527C[0];
    if (p->group) p->count = fn_800DA568(p->group, s, -1);
    else p->count = 0;
    switch (p->state) {
    case 0x13:
        p->locked = 1;
        break;
    case 5:
        p->speed = 0.0f;
        break;
    }
}
