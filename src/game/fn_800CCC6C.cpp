#include "port/types.h"
#include "math/vec.h"
struct Anim { char p0[0xa]; S16 id; };
struct Model {
    char p0[0xf0];
    GP(Anim) anim;          // +0xf0
    char p1[0x104 - 0xf4];
    U32 flags;              // +0x104
};
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    Mtx33 rot;              // +0x40
    Vec3f vel;              // +0x64
    char p1[0x80 - 0x70];
    GP(Model) model;        // +0x80
    char p2[0x500 - 0x84];
    S32 landed;             // +0x500
    char p3[0x534 - 0x504];
    F32 gravity;            // +0x534
    char p4[0x928 - 0x538];
    S32 state;              // +0x928
    char p5[0x934 - 0x92c];
    S32 phase;              // +0x934
    char p6[0x944 - 0x938];
    S32 event;              // +0x944
    char p7[0x94c - 0x948];
    GP(Creature) carrier;   // +0x94c
    char p8[0x960 - 0x950];
    S32 busy;               // +0x960
    F32 busySince;          // +0x964
    char p9[0xa20 - 0x968];
    S32 moveOn, turnOn, headingOn;       // +0xa20
    F32 speed;              // +0xa2c
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
void CEnemy_SetState(Creature*, int);         // set state
void fn_800B6808(Creature*, int);         // set action
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void Copy(Mtx33& d, const Mtx33& o)
{
    d.m[0] = o.m[0]; d.m[1] = o.m[1]; d.m[2] = o.m[2];
    d.m[3] = o.m[3]; d.m[4] = o.m[4]; d.m[5] = o.m[5];
    d.m[6] = o.m[6]; d.m[7] = o.m[7]; d.m[8] = o.m[8];
}
// Enemy "joined attack with a partner" state (partner o+0x94c). Once the finishing animations 0x1500 / 0x1600 play
// it stops and goes to state 0x11. A stamped phase lasts at most 6 seconds (then state 1). Action 0 idles (0x100)
// and waits (action 4) until the partner is in state 0x10; action 1 snaps onto the partner's transform and plays
// 0xe00; action 5 starts the attack animation picked by o+0x944 (0xf00 / 0x1100 / 0x1300, gravity off) and, once one
// of those is playing, its follow-up (0x1000 / 0x1200 / 0x1400) with state 0x11.
extern "C" void fn_800CCC6C(Creature* s)
{
    Creature* carrier = s->carrier;
    Vec3f v;
    if (s->model->anim->id == 0x1500 || s->model->anim->id == 0x1600) {
        Zero(v);
        s->vel = v;
        s->moveOn = 0;
        CEnemy_SetState(s, 0x11);
        return;
    }
    if (s->busy) {
        if (!(lbl_803D527C[0] - s->busySince <= 6.0f)) CEnemy_SetState(s, 1);
        return;
    }
    switch (s->phase) {
    case 0:
        s->moveOn = 0;
        s->speed = 0.0f;
        CActor_StartAnimation(s, 0x100, 0, 0, 0);
        fn_800B6808(s, 4);
        break;
    case 4:
        if (carrier && carrier->state != 0x10) CEnemy_SetState(s, 1);
        break;
    case 1:
        Copy(s->rot, carrier->rot);
        s->pos = carrier->pos;
        CActor_StartAnimation(s, 0xe00, 0, 0, 0);
        fn_800B6808(s, 5);
        s->busy = 1;
        s->busySince = lbl_803D527C[0];
        break;
    case 5:
        if (s->model->anim->id == 0xf00 || s->model->anim->id == 0x1100 || s->model->anim->id == 0x1300) {
            switch (s->event) {
            case 1: CActor_StartAnimation(s, 0x1000, 1, 0, 0); break;
            case 2: CActor_StartAnimation(s, 0x1200, 1, 0, 0); break;
            case 3: CActor_StartAnimation(s, 0x1400, 1, 0, 0); break;
            }
            CEnemy_SetState(s, 0x11);
        } else {
            Zero(v);
            s->gravity = 0.0f;
            s->landed = 0;
            s->model->flags &= ~0x10000000;
            switch (s->event) {
            case 1: CActor_StartAnimation(s, 0xf00, 0, 0, 0); break;
            case 2: CActor_StartAnimation(s, 0x1100, 0, 0, 0); break;
            case 3: CActor_StartAnimation(s, 0x1300, 0, 0, 0); break;
            }
            s->busy = 1;
            s->busySince = lbl_803D527C[0];
        }
        break;
    }
}
