#include "port/types.h"
#include "math/vec.h"
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    char p1[0x64 - 0x40];
    Vec3f vel;              // +0x64
    char p2[0x500 - 0x70];
    S32 landed;             // +0x500
    char p3[0x534 - 0x504];
    F32 f534;
    char f538[0x824 - 0x538];
    S32 kind;               // +0x824
    char p4[0x934 - 0x828];
    S32 phase;              // +0x934
    char p5[0x954 - 0x938];
    Vec3f target;           // +0x954
    S32 busy;               // +0x960
    F32 busySince;          // +0x964
    char p6[0x96c - 0x968];
    S32 f96c;
    char p7[0x984 - 0x970];
    F32 f984, f988;
    char p8[0xa24 - 0x98c];
    S32 fa24, fa28, fa2c;
    F32 fa30, fa34;
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
extern Vec3f lbl_803D613C;               // zero vector
extern S32 lbl_80405F88;                 // RNG
void CEnemy_TurnToward(Creature*, Vec3f*);
void CEnemy_SetState(Creature*, int);         // set state
void fn_800B6808(Creature*, int);         // set action
Creature* fn_80118788(Vec3f*);           // nearest player
int fn_801B6534(void* a, Vec3f* b, Vec3f* c, Vec3f* d, int e, int g, float f);
float RandRange(S32* seed, float lo, float hi);
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
}
// Phase step of a creature's leap attack (not while busy). Phase 0 (kind 0 plays 0x1600) jumps: vertical speed
// 4..6, the landing point predicted into +0x954 and faced, turn values set, phase 1. Phase 1, once landed:
// velocity zeroed, the nearest player faced, the strike animation of its kind played (busy since now, turn time
// |+0x988| / 9 or / 8), action 5. Phase 5 clears +0x96c and returns to state 1.
extern "C" void fn_800CD45C(Creature* s)
{
    if (s->busy) return;
    switch (s->phase) {
    case 0: {
        if (s->kind == 0) CActor_StartAnimation(s, 0x1600, 0, 0, 0);
        Vec3f* v = &s->vel;
        float up = RandRange(&lbl_80405F88, 4.0f, 6.0f);
        v->Set(0.0f, up, 0.0f);
        fn_801B6534(s->f538, &s->pos, &s->target, v, 0, 0, s->f534);
        Vec3f p = s->target;
        CEnemy_TurnToward(s, &p);
        s->fa30 = s->f984;
        s->fa34 = 0.25f;
        s->fa28 = 1;
        s->fa24 = 1;
        s->phase = 1;
        break;
    }
    case 1: {
        if (!s->landed) return;
        s->vel = lbl_803D613C;
        Vec3f p = s->pos;
        p = fn_80118788(&p)->pos;
        CEnemy_TurnToward(s, &p);
        s->fa30 = s->f984;
        s->fa28 = 1;
        s->fa24 = 1;
        switch (s->kind) {
        case 0:
            CActor_StartAnimation(s, 0x400, 1, 0, 0);
            s->busy = 1;
            s->busySince = lbl_803D527C[0];
            s->fa34 = __builtin_fabsf(s->f988) * (1.0f / 9.0f);
            break;
        case 1:
            CActor_StartAnimation(s, 0x600, 1, 0, 0);
            s->busy = 1;
            s->busySince = lbl_803D527C[0];
            s->fa34 = __builtin_fabsf(s->f988) * (1.0f / 8.0f);
            break;
        }
        fn_800B6808(s, 5);
        break;
    }
    case 5:
        s->f96c = 0;
        CEnemy_SetState(s, 1);
        break;
    }
}
