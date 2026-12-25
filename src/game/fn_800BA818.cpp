// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=1 --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1 --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=0,a1+0x870=1,a1+0xac0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=0,a1+0x870=0 PPC_RET=fn_800D43A8=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1,a1+0x918=0x3f800000,a1+0x838=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=2,a1+0x934=1,a1+0x918=0x3f800000,a1+0x838=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=2,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=0,a1+0x934=1 --sane
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x898=4,a1+0x934=1 --sane
// ppcdiff-run: PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
#include "math/vec.h"
struct Npc {
    char p0[0x28 - 0x0];
    S32 f28;
    char p2c[0x34 - 0x2c];
    Vec3f pos;
    char p40[0x374 - 0x40];
    S32 f374;
    S32 f378;
    char p37c[0x838 - 0x37c];
    F32 range;
    char p83c[0x870 - 0x83c];
    S32 f870;
    char p874[0x898 - 0x874];
    S32 carry;
    char p89c[0x8e8 - 0x89c];
    S32 sound;
    char p8ec[0x918 - 0x8ec];
    F32 dist;
    char p91c[0x934 - 0x91c];
    S32 phase;
    char p938[0x944 - 0x938];
    S32 drop;
    F32 volume;
    char p94c[0x960 - 0x94c];
    S32 busy;
    char p964[0x978 - 0x964];
    Vec3f f978;
    char p984[0xaac - 0x984];
    GP(Vec3f) way[5];
    S32 wayIndex;
};
extern "C" {
void fn_800B5820(Npc*, Vec3f*);         // in a2=3
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_800B6A34(Npc*, int);
int fn_800D34A0(Npc*);
int fn_800D43A8(Npc*, float);
int fn_801C0BD0(const char*, Npc*, float, float, S32*);
void fn_801C0E70(S32*);
void fn_801E8C54(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
int fn_8028D774(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);   // in a2=3
}
// Variant of fn_800B9FE4 (appear state of another creature kind): phase 0 with mode 4 starts a looping sound
// (volume 1, +0x948 = 1) and calls for help below 5 neighbours; phase 1 only waits for the timer +0x918 to drop
// under +0x838 before the effect / state change.
extern "C" void fn_800BA818(Npc* s)
{
    if (s->busy != 0) return;
    if (s->carry != 0) {
        switch (s->phase) {
        case 0:
            if (s->carry == 4) {
                fn_801C0E70(&s->sound);
                fn_801C0BD0("spiderAngler_glow_loop", s, 1.0f, 0.0f, &s->sound);
                s->volume = 1.0f;
                if (s->f870 != 0) {
                    PORT_TEMP0(Vec3f, p);
                    p = *s->way[s->wayIndex];
                    fn_800B5820(s, &p);
                    s->pos = s->f978;
                    fn_801E8C54(s, 0.0f);
                }
                if (fn_800D43A8(s, 6.0f) <= 4) fn_800D34A0(s);
                s->f374 = 0;
                s->f28 = 0;
                s->f378 = 0;
                fn_8023B8C8(s, 0x100, 0, 0, 0);
                fn_800B6808(s, 1);
            }
            break;
        case 1:
            if (!(s->dist >= s->range)) {
                if (s->carry == 4) {
                    fn_801C0E70(&s->sound);
                    PORT_TEMP0(Vec3f, p);
                    Vec3f& q = p;
                    p = s->pos;
                    q.y += 0.8f;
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
