#include "math/vec.h"
struct Npc {
    char p0[0x34 - 0x0];
    Vec3f pos;
    char p40[0x850 - 0x40];
    F32 reach;
    char p854[0x86c - 0x854];
    S32 follow;
    char p870[0x908 - 0x870];
    GP(Npc) target;
    Vec3f targetPos;
    F32 dist;
    char p91c[0x934 - 0x91c];
    S32 phase;
    char p938[0x94c - 0x938];
    GP(Npc) partner;
    char p950[0x960 - 0x950];
    S32 busy;
    char p964[0xa28 - 0x964];
    S32 fa28;
    F32 fa2c;
    F32 fa30;
    F32 fa34;
    char pa38[0xa7c - 0xa38];
    GP(char) group;
};
extern "C" {
extern S32 lbl_80405F88;               // RNG
void CEnemy_SetState(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
Npc* fn_800DA5B8(char*, Npc*, int);    // group: a partner in the given phase
float RandRange(S32* seed, float lo, float hi);
int CActor_StartAnimation(Npc*, int, int, int, int);   // play animation
}
// Phase step of a creature's wander state (not while busy): it drifts at speed 1.5 (0 with a follow-up, +0x86c)
// with a random turn. Phase 0 starts animation 0x100 (action 1). Phase 1 looks for something to do: a group
// partner in phase 5 is joined (state 0xa); with a follow-up, a target within reach +0x850 and no more than 5
// above starts state 3; without one, a target closer than 25 (squared) starts state 9 and one closer than 100
// state 7.
extern "C" void fn_800BAD50(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0:
        if (s->follow) s->fa2c = 0.0f;
        else s->fa2c = 1.5f;
        s->fa30 = RandRange(&lbl_80405F88, -1.0f, 1.0f);
        s->fa34 = 0.1f;
        s->fa28 = 0;
        CActor_StartAnimation(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1: {
        if (s->follow) s->fa2c = 0.0f;
        else s->fa2c = 1.5f;
        s->fa30 = RandRange(&lbl_80405F88, -1.0f, 1.0f);
        s->fa34 = 0.1f;
        s->fa28 = 0;
        Npc* m;
        if (s->group) m = fn_800DA5B8(s->group, s, 5);
        else m = 0;
        if (s->follow) {
            if (m && m->phase == 5) {
                s->partner = m;
                CEnemy_SetState(s, 0xa);
            }
            if (!(s->dist >= s->reach) && !(s->targetPos.y - s->pos.y > 5.0f)) CEnemy_SetState(s, 3);
        } else {
            
            if (!(s->dist >= 25.0f)) {
                CEnemy_SetState(s, 9);
            } else if (m && m->phase == 5) {
                s->partner = m;
                CEnemy_SetState(s, 0xa);
            } else if (!(s->dist >= 100.0f)) {
                CEnemy_SetState(s, 7);
            }
        }
        break;
    }
    case 2:
        break;
    }
}
