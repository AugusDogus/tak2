// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x3f800000,a1+0x838=0x40000000
#include "port/types.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Npc {
    char p0[0x80]; GP(AnimCtl) model;
    char p84[0x7e4 - 0x84]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[0x880 - 0x83c]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[0x898 - 0x88c]; S32 carry;
    char p89c[0x918 - 0x89c]; F32 dist;
    char p91c[0x934 - 0x91c]; S32 phase;
    char p938[0x960 - 0x938]; S32 busy; F32 busyStart;
    char p968[0xa20 - 0x968]; S32 fa20;
    char pa24[8]; F32 fa2c;
    int Anim() { return model->st->id; }
};
extern "C" {
extern float lbl_803D527C[];             // game time
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);            // set action
int fn_800D5BC8(Npc*, float);
void fn_800D6B70(Npc*);
void fn_800B6A34(Npc*, int);
void fn_801E8AE8(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
void fn_802AB940(void*, int, const char*, int);   // show / hide a model part
}
static inline int B(int f) { int v = 0; if (f) v = 1; return v; }
extern "C" void fn_800BAA84(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0:
        fn_800B6A34(s, 0);
        fn_8023B8C8(s, 0x100, 0, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (!(s->dist >= s->range)) fn_800B65C8(s, 2);
        break;
    case 2:
        break;
    }
}
