// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=1 --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1 --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=0,a1+0x870=1,a1+0xac0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=0,a1+0x870=0 PPC_RET=fn_800D43A8=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1,a1+0x918=0x3f800000,a1+0x850=0x40000000,a1+0x910=0x40000000,a1+0x38=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=2,a1+0x934=1,a1+0x918=0x3f800000,a1+0x850=0x40000000,a1+0x910=0x40000000,a1+0x38=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=2,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=1 --sane
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1 --sane
// ppcdiff-run: PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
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
    const Vec3f& PosR() const { return pos; }
    int Anim() { return model->st->id; }
};
extern "C" {
void fn_800B5820(Npc*, Vec3f*);
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_800B6A34(Npc*, int);
int fn_800D34A0(Npc*);
int fn_800D43A8(Npc*, float);
int fn_801C0BA4(const char*, Npc*, S32*);
void fn_801C0E70(S32*);
void fn_801E8C54(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
extern "C" void fn_800B9FE4(Npc* s)
{
    if (s->busy != 0) return;
    if (s->carry != 0) {
        switch (s->phase) {
        case 0:
            if (s->carry == 4) {
                fn_801C0E70(&s->sound);
                fn_801C0BA4("angler_glow_loop", s, &s->sound);
                if (s->f870 != 0) {
                    PORT_TEMP0(Vec3f, p);
                    p = *s->way[s->wayIndex];
                    fn_800B5820(s, &p);
                    s->pos = s->aim;
                    fn_801E8C54(s, 0.0f);
                }
                if (fn_800D43A8(s, 6.0f) <= 9) fn_800D34A0(s);
                s->f374 = 0;
                s->f28 = 0;
                s->f378 = 0;
                fn_8023B8C8(s, 0x100, 0, 0, 0);
                fn_800B6808(s, 1);
            }
            break;
        case 1:
            if (!(s->dist >= s->f850) && !(__builtin_fabsf(s->targetY - s->PosR().y) >= 3.0f)) {
                if (s->carry == 4) {
                    PORT_TEMP(Vec3f, p)(s->pos);
                    Vec3f& q = p;
                    q.y += 0.8f;
                    fn_801C0E70(&s->sound);
                    fn_800B6A34(s, 0);
                    fn_8028D774("NMAnglerFadeIn", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                    fn_800B65C8(s, 0x10);
                } else {
                    fn_800B65C8(s, 7);
                }
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (s->phase) {
        case 0:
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
}
