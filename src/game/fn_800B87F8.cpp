#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
extern "C" Clock gTime;           // game time at +0x20
struct Model;
// Slot classes: creature body (vptr +0x30) and its path mover at +0x40c (vptr +0xa0)
struct Body { char pad[0x30]; VS8(a) VS3(b) virtual void Show(int); };
struct MoverSlots { char pad[0xa0]; VS8(a) VS7(b) virtual void SetA(float); virtual void SetB(float); };
struct Mover {
    S32 f0; GP(void) path;                    // +0x04
    char p8[0x7c - 8]; S32 atEnd;             // +0x7c
    char p80[4]; S32 f84; char p88[8]; S32 f90; char p94[4]; S32 f98; char p9c[8];
    S32 active;                               // +0xa4
    char pa8[0xd0 - 0xa8]; F32 speed;         // +0xd0
    int HasPath() { int r = 0; if (path != 0) r = 1; return r; }
};
struct Creature {
    char p0[0x34];
    Vec3f pos;                                // +0x34
    char p40[0x24]; Vec3f vel;                // +0x64
    char p70[0x10]; GP(Model) model;
    char p84[0x1fc - 0x84]; S32 kind;
    char p200[0x24c - 0x200]; S32 hidden;
    char p250[0x40c - 0x250]; Mover mover;
    char p4e0[0x820 - 0x4e0]; GP(void) owner;
    char p824[0x838 - 0x824]; F32 range;
    char p83c[0x868 - 0x83c]; S32 f868; S32 f86c; S32 f870;
    char p874[0x8e8 - 0x874]; S32 sound;
    char p8ec[0x908 - 0x8ec]; GP(Creature) target;
    char p90c[0xc]; F32 dist;
    char p91c[0x934 - 0x91c]; S32 phase;
    char p938[0x94c - 0x938]; GP(Creature) rider;
    char p950[0x10]; S32 busy; F32 busyStart; F32 timeout;
    char p96c[0xa20 - 0x96c]; S32 moveOn; S32 fa24;
    char pa28[0xa84 - 0xa28]; Vec3f home;
    void SetSpeed(float v) { mover.speed = v; ((MoverSlots*)((char*)this + 0x40c))->SetB(v); ((MoverSlots*)((char*)this + 0x40c))->SetA(v); }
    void Hold(float t) { timeout = gTime.time + t; busy = 1; busyStart = gTime.time; }
};
extern "C" {
extern char gEvents[];              // message hub
void CEnemy_SetState(Creature*, int);            // set state
void fn_800B6808(Creature*, int);            // set action
int fn_800BA260(Creature*);
int Sfx_Play3D(const char*, Creature*, float, float, S32*);
void SfxLoop_Stop(S32*);
void CEventDispatcher_SendTo(void*, int, void*, void*, void*);
void fn_80205600(Creature*, float);
void fn_80205704(Creature*, float);
void fn_8020669C(Creature*, float);
void fn_80206714(Creature*, float);
void CActor_MarkForDeath(Creature*, float);
int ts_GetVarInt(Model*, int, const char*);      // model int property
}
// Enemy "float along a path" state (loop sound "happy_floating_loop"). Action 0: fn_800BA260 must find it a path
// (else removed); message 0x20086, then a 5 s hold. Action 1 starts the path mover (o+0x40c, speeds 3) and the loop
// sound. Action 3: at the end of the path (o+0x488) it stops and goes to action 5; if its target (o+0x94c) reports a
// negative "numGunkHit" property, state 5. Action 5 picks the next state from o+0x870 and the target's kind (0xe1).
extern "C" void fn_800B87F8(Creature* o)
{
    if (o->busy != 0) {
        if (!(o->timeout >= gTime.time)) {
            fn_800B6808(o, 0);
            o->busy = 0;
        }
        return;
    }
    switch (o->phase) {
    case 0:
        if (fn_800BA260(o)) {
            CEventDispatcher_SendTo(gEvents, 0x20086, 0, o, o->owner);
            fn_800B6808(o, 1);
            o->Hold(5.0f);
        } else {
            CActor_MarkForDeath(o, 0.0f);
        }
        break;
    case 1: {
        o->hidden = 0;
        ((Body*)o)->Show(0);
        Mover* m = &o->mover;
        o->SetSpeed(3.0f);
        o->mover.active = m->HasPath();
        m->f98 = 1;
        fn_800B6808(o, 3);
        m->f84 = 0;
        m->f90 = 0;
        SfxLoop_Stop(&o->sound);
        Sfx_Play3D("happy_floating_loop", o, 1.0f, 0.0f, &o->sound);
        break;
    }
    case 3:
        if (o->mover.atEnd != 0) {
            o->vel = Vec3f(0.0f, 0.0f, 0.0f);
            o->moveOn = 0;
            o->fa24 = 0;
            o->mover.active = 0;
            fn_800B6808(o, 5);
            o->f868 = 0;
            fn_80205600(o, 0.0f);
            fn_8020669C(o, 0.0f);
            fn_80205704(o, 0.0f);
            fn_80206714(o, 0.0f);
        }
        if (o->f870 == 0 && o->rider != 0) {
            if (ts_GetVarInt(o->rider->model, 3, "numGunkHit") < 0) {
                o->f868 = 0;
                CEnemy_SetState(o, 5);
            }
        }
        break;
    case 5:
        if (o->f870 != 0) {
            o->home = o->pos;
            if (!(o->dist >= o->range)) {
                o->rider = o->target;
                CEnemy_SetState(o, 7);
            } else {
                CEnemy_SetState(o, 1);
            }
        } else if (o->rider != 0 && o->rider->kind == 0xe1) {
            o->fa24 = 0;
            o->moveOn = 0;
            CEnemy_SetState(o, 3);
        } else {
            o->home = o->pos;
            CEnemy_SetState(o, 1);
        }
        break;
    }
}
