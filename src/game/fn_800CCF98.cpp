#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Anim { char p0[0xa]; S16 id; };
struct Model { char p0[0xf0]; GP(Anim) anim; };
struct Actor;
struct Link { VS5(a) virtual Actor* Owner(); };
struct Actor {
    char p0[0x28];
    GP(Actor) carrier;      // +0x28
    char p1[0x34 - 0x2c];
    Vec3f pos;              // +0x34
    char p2[0x80 - 0x40];
    GP(Model) model;        // +0x80
    char p3[0x10c - 0x84];
    U32 flags;              // +0x10c
    char p4[0x190 - 0x110];
    char link[4];           // +0x190
    char p5[0x374 - 0x194];
    GP(Link) follow;        // +0x374
    GP(Actor) owner;        // +0x378
    char p6[0x870 - 0x37c];
    S32 perched;            // +0x870
    char p7[0x894 - 0x874];
    S32 numHeld;            // +0x894
    S32 f898;
    GP(Actor) held[38];     // +0x89c
    S32 phase;              // +0x934
    char p8[0x94c - 0x938];
    GP(Actor) target;       // +0x94c
    char p9[0x960 - 0x950];
    S32 busy;               // +0x960
    F32 busySince;          // +0x964
    char pa[0x984 - 0x968];
    F32 heading, turn;      // +0x984
    char pb[0x990 - 0x98c];
    GP(char) grips[36];     // +0x990
    S32 moveOn, turnOn, headingOn;       // +0xa20
    F32 speed, wantHeading, turnTime;    // +0xa2c
    const Vec3f& Pos() const { return pos; }
    int AnimId() const { return model->anim->id; }
    void Follow(Link* w);
};
struct Pad { char p0[0x4c]; U32 pressed; };
struct Session { char p0[0x54a0]; GP(Pad) pad; };
extern "C" {
extern GP(Session) gGame;
extern U32 lbl_80405708;                 // flag bits given to linked targets
extern F32 lbl_803D527C[];               // game time
void CEnemy_TurnToward(Actor*, Vec3f*);         // face a point
void CEnemy_SetState(Actor*, int);            // set state
void fn_800B6808(Actor*, int);            // set action
void fn_800B6830(Actor*, Actor*);         // set +0x94c
void fn_800B6838(Actor*, int);            // set +0x944
int fn_800D5BC8(Actor*, float);
void CMover_MoveForward(Actor*, float);
int CActor_StartAnimation(Actor*, int, int, int, int);   // play animation
int CActor_GetBoneMatrix(Actor*, const char*, U8*);
void* fn_8023B9D0(Actor*, int);
int fn_80250BD4(Actor*, Actor*);
char* fn_8028646C(Actor*, Actor*, void*, int, float, float);
}
inline void Actor::Follow(Link* w)
{
    follow = w;
    if (w) {
        carrier = w->Owner();
        owner = follow->Owner();
        if (lbl_80405708) owner->flags |= lbl_80405708;
    } else {
        carrier = 0;
        owner = 0;
    }
}
// Enemy "fetch" state: go to the item (s+0x94c), play the pick-up animation (0xa00) when within 2, then take the item
// over (it becomes a held child, registered in the enemy's list at s+0x89c) and attach it to the hand bone.
extern "C" void fn_800CCF98(Actor* s)
{
    if (s->busy) {
        if (gGame->pad->pressed & 0x800) {
            s->busy = 0;
            CEnemy_SetState(s, 1);
        }
        return;
    }
    {
        Vec3f p = s->target->pos;
        CEnemy_TurnToward(s, &p);
    }
    switch (s->phase) {
    case 0:
        s->wantHeading = s->heading;
        s->turnTime = __builtin_fabsf(s->turn) * 0.125f;
        s->headingOn = 1;
        CActor_StartAnimation(s, 0x600, 0, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->busySince = lbl_803D527C[0];
        break;
    case 1: {
        Vec3f d = s->Pos() - s->target->pos;
        float d2 = (d * d).Ref().Sum();
        if (d2 > 4.0f) {
            if (s->AnimId() != 0x200 && s->AnimId() != 0xa00) CActor_StartAnimation(s, 0x200, 1, 0, 0);
            s->moveOn = 1;
            s->speed = 2.5f;
        }
        s->wantHeading = s->heading;
        s->turnTime = 0.0f;
        s->headingOn = 1;
        s->turnOn = 1;
        if (fn_800D5BC8(s, 1.5f)) {
            s->perched = 0;
            s->moveOn = 0;
            CMover_MoveForward(s, 0.0f);
            CEnemy_SetState(s, 1);
            break;
        }
        if (d2 > 100.0f) {
            CEnemy_SetState(s, 1);
            break;
        }
        if (d2 < 4.0f || s->AnimId() == 0xa00) {
            if (s->AnimId() != 0xa00) {
                CMover_MoveForward(s, 0.0f);
                s->moveOn = 0;
                CActor_StartAnimation(s, 0xa00, 1, 0, 0);
                s->busy = 1;
                s->busySince = lbl_803D527C[0];
            } else {
                Actor* it = s->target;
                it->Follow((Link*)s->link);
                it->pos = s->pos;
                fn_80250BD4(it, s);
                fn_800B6808(it, 1);
                s->held[s->numHeld] = it;
                s->numHeld++;
                fn_800B6830(it, s);
                fn_800B6838(it, s->numHeld);
                CMover_MoveForward(s, 0.0f);
                s->moveOn = 0;
                fn_800B6808(s, 5);
                s->busy = 1;
                s->busySince = lbl_803D527C[0];
            }
        }
        break;
    }
    case 5:
        if (!s->grips[s->numHeld - 1]) {
            U8 bone;
            CActor_GetBoneMatrix(s, "riderbone", &bone);
            s->grips[s->numHeld - 1] = fn_8028646C(s->target, s, fn_8023B9D0(s, bone), 0, 0.0f, 0.0f);
            s->busy = 1;
            s->busySince = lbl_803D527C[0];
        } else {
            CEnemy_SetState(s, 1);
        }
        break;
    }
}
