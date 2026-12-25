// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x870=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x870=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=1,a1+0x968=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe1 PPC_RET=fn_802ABAD4=-1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe1,a1+0x968=0xc61c4000 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe1 PPC_RET=fn_802ABAD4=2 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    char p40[0x24]; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x1fc - 0x84]; S32 f1fc; char p200[0x2a4 - 0x200]; F32 yaw;
    char p2a8[0x374 - 0x2a8]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x77c - 0x538]; S32 damage; char p780[0x7e4 - 0x780]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 reach;
    char p854[0x868 - 0x854]; S32 f868; S32 f86c; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x908 - 0x8f0]; GP(Npc) target; Vec3f targetPos; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    F32 timeout; char p96c[0xc]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    S32 fa24; S32 fa28; F32 fa2c; F32 fa30; F32 fa34;
    char pa38[0xa7c - 0xa38]; GP(void) group;
    char pa80[0x10]; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    int Anim() { return model->st->id; }
};
extern "C" {
extern F32 lbl_803D527C[];             // game time, then the unscaled one
extern F32 lbl_803D5280[];
void fn_800B5820(Npc*, Vec3f*);
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
int fn_802ABAD4(void*, int, const char*);      // model int property
}
extern "C" void fn_800C0280(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0: {
        if (s->f870 != 0) s->timeout = lbl_803D5280[0] + 4.0f;
        else s->timeout = lbl_803D5280[0] + 3.0f;
        PORT_TEMP0(Vec3f, p);
        p = s->aim;
        fn_800B5820(s, &p);
        s->fa24 = 1;
        s->fa28 = 1;
        s->fa30 = s->aimYaw;
        s->fa34 = 0.1f;
        fn_8023B8C8(s, 0x200, 1, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    }
    case 1:
        if (s->f870 != 0) {
            if (!(s->timeout >= lbl_803D5280[0])) fn_800B65C8(s, 7);
        } else if (s->recruit != 0 && s->recruit->f1fc == 0xe1) {
            if (fn_802ABAD4(s->recruit->model, 3, "numGunkHit") < 0) {
                fn_800B65C8(s, 5);
                s->f868 = 0;
            } else if (!(s->timeout >= lbl_803D5280[0])) {
                fn_800B6808(s, 0);
            }
        } else {
            fn_800B65C8(s, 1);
        }
        break;
    case 2:
        break;
    }
}
