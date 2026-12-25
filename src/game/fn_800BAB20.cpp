// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=0,0x92000880=1,0x920008dc=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=0,0x92000880=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1,0x92000918=0x3f800000,0x92000838=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000101
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000100
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x3f800000,0x92000838=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000102
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000100 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000100 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=2
#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    char p40[0x24]; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x2a4 - 0x84]; F32 yaw;
    char p2a8[0x374 - 0x2a8]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x7e4 - 0x538]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 f850;
    char p854[0x870 - 0x854]; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x910 - 0x8f0]; F32 targetY;
    char p914[4]; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    char p968[0x10]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    char pa24[0xa7c - 0xa24]; GP(void) group;
    char pa80[0x10]; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    int Anim() { return model->st->id; }
};
extern "C" {
extern float lbl_803D527C[];             // game time
void fn_800B5FAC(Npc*);
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);            // set action
int fn_800D5BC8(Npc*, float);
void fn_800D6B70(Npc*);
int fn_800D7AF4(Npc*, float, float, float, float);
void fn_801C0E70(S32*);
void fn_801E8AE8(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
int fn_80294BF0(void*);
void fn_802AB940(void*, int, const char*, int);   // show / hide a model part
}
static inline int B(int f) { int v = 0; if (f) v = 1; return v; }
extern "C" void fn_800BAB20(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0:
        s->f7e4 = 0;
        fn_802AB940(s->model, 0, "doWander", B(s->armed));
        if (s->armed != 0) fn_800D6B70(s);
        s->vel = Vec3f(0.0f, 0.0f, 0.0f);
        s->f534 = -9.0f;
        fn_800B5FAC(s);
        fn_801C0E70(&s->sound);
        fn_801C0E70(&s->sound2);
        if (s->effect != 0) {
            fn_80294BF0(s->effect);
            s->effect = 0;
        }
        fn_800D7AF4(s, 0.9f, 1.0f, 0.9f, 0.3f);
        fn_8023B8C8(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (s->dist < s->range) fn_800B65C8(s, 2);
        else if (s->Anim() == 0x101) fn_800B6808(s, 3);
        break;
    case 3:
        if (!(s->dist >= s->range)) {
            fn_800B65C8(s, 2);
        } else if (s->Anim() == 0x102) {
            fn_800B6808(s, 0);
        } else if (fn_800D5BC8(s, s->stopDist) != 0) {
            s->fa20 = 0;
            fn_801E8AE8(s, 0.0f);
            fn_800B6808(s, 0);
            fn_8023B8C8(s, 0xe00, 1, 0, 0);
            s->busy = 1;
            s->busyStart = lbl_803D527C[0];
        }
        break;
    }
}
