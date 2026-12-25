#include "port/types.h"
#include "math/vec.h"
struct Anim { char p0[0xa]; S16 id; };
struct Model {
    char p0[0xf0];
    GP(Anim) anim;          // +0xf0
    char p1[0x108 - 0xf4];
    char player[4];         // +0x108
};
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    char p1[0x80 - 0x40];
    GP(Model) model;        // +0x80
    char p2[0x77c - 0x84];
    S32 damage;             // +0x77c
    char p3[0x850 - 0x780];
    F32 reach;              // +0x850
    char p4[0x934 - 0x854];
    S32 phase;              // +0x934
    char p5[0x944 - 0x938];
    S32 step;               // +0x944
    char p6[0x94c - 0x948];
    GP(Creature) target;    // +0x94c
    char p7[0x960 - 0x950];
    S32 busy;               // +0x960
    F32 busySince;          // +0x964
    char p8[0x984 - 0x968];
    F32 heading;            // +0x984
    char p9[0x98c - 0x988];
    F32 dist;               // +0x98c
    char pa[0xa20 - 0x990];
    S32 moveOn, turnOn, headingOn;   // +0xa20
    F32 speed, wantHeading, turnTime;    // +0xa2c
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
void CEnemy_TurnToward(Creature*, Vec3f*);      // face a point
void fn_800B6808(Creature*, int);         // set action
void CMover_MoveForward(Creature*, float);
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
U32 fn_802AFFB4(char*);                  // current animation frame
}
// Variant of fn_800CDC4C (charge attack of another creature kind): the hit flag +0x77c is on during the first 15
// frames of the strike animation 0x300; wind-up 0xb00, run speed 3, strike 0x300.
extern "C" void fn_800CD7D8(Creature* s)
{
    Model* m = s->model;
    if (m->anim->id == 0x300) {
        if (fn_802AFFB4(m->player) > 14) s->damage = 0;
        else s->damage = 1;
    }
    if (s->busy) return;
    switch (s->phase) {
    case 0: {
        s->step = 0;
        Vec3f p = s->target->pos;
        CEnemy_TurnToward(s, &p);
        fn_800B6808(s, 1);
        break;
    }
    case 1:
        if (!s->step) {
            s->headingOn = 1;
            s->turnOn = 1;
            s->wantHeading = s->heading;
            s->turnTime = 0.25f;
            CActor_StartAnimation(s, 0xb00, 1, 0, 0);
            s->step = 1;
        } else {
            Vec3f p = s->target->pos;
            CEnemy_TurnToward(s, &p);
            s->speed = 3.0f;
            s->wantHeading = s->heading;
            s->moveOn = 1;
            s->headingOn = 1;
            s->turnOn = 1;
            s->turnTime = 0.0f;
            if (s->dist <= s->reach) {
                s->moveOn = 0;
                CMover_MoveForward(s, 0.0f);
                fn_800B6808(s, 5);
                s->step = 2;
            }
        }
        break;
    case 5: {
        Vec3f p = s->target->pos;
        CEnemy_TurnToward(s, &p);
        s->wantHeading = s->heading;
        s->turnTime = 0.0f;
        s->headingOn = 1;
        s->turnOn = 1;
        if (!(s->dist <= s->reach + 1.5f)) {
            fn_800B6808(s, 0);
        } else {
            CActor_StartAnimation(s, 0x300, 1, 0, 0);
            s->busy = 1;
            s->busySince = lbl_803D527C[0];
        }
        break;
    }
    }
}
