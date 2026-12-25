// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=1,a1+0x28bc=0,a1+0x2810=1 PPC_RET=fn_8011A730=1,fn_80119BE8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=1,a1+0x28bc=0,a1+0x2810=1 PPC_RET=fn_8011A730=0,fn_80119BE8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=0,a1+0x28bc=1,a1+0x2810=0
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=5,a1+0x28bc=5,a1+0x2810=1 PPC_RET=fn_80119BE8=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x2824=1,a1+0x28bc=0,a1+0x2810=1 PPC_RET=fn_80119BE8=1 PPC_FEWVALS=3
#include "port/types.h"
struct Trail { char p0[0x1b8]; S32 busy; int Busy() const { return busy != 0; } };
struct Rig { char p0[0x104]; S32 on; };
struct Player {
    char p0[0x2e8]; F32 drain; char p2ec[0x330 - 0x2ec]; GP(char) parts; char p334[0x3a8 - 0x334]; F32 velY;
    char p3ac[0x5bf8 - 0x3ac]; GP(Trail) trail;
};
struct State {
    GP(Player) pl; char p4[0x128 - 4]; char surf[0x638 - 0x128]; GP(Rig) rig; char p63c[0x2800 - 0x63c];
    F32 f2800; char p2804[0x2810 - 0x2804]; S32 swinging; F32 swingTime; char p2818[0x2824 - 0x2818];
    S32 want; char p2828[4]; S32 surface; char p2830[0x28bc - 0x2830];
    S32 current, draw, holster, c8, cc;
};
extern "C" {
extern F32 lbl_803D5278[];               // frame time
void fn_801150F4(Player*, const char*, int, int);
int fn_80119BE8(char*, int);
int fn_8011A730(Trail*);
void fn_8011B0F8(Trail*, float, int);
void fn_8013C960(State*, int, float);
int fn_80140F58(char*, int);
}
static inline void Clamp(float& v, float lo, float hi)
{
    if (!(v >= lo)) v = lo;
    else if (!(v <= hi)) v = hi;
}
// Weapon-change step of the player state (o; owner at +0): derives the draw (+0x28c0) / holster (+0x28c4) requests
// from the wanted (+0x2824) and current (+0x28bc) weapon, clears the pending pair +0x28c8 / +0x28cc and the rig's
// +0x104; a draw while falling faster than 2 (owner +0x3a8 negated) starts the weapon's blend with a weight of
// 0.2 + 0.1 * fall speed clamped to 0..1. While the swing timer runs (+0x2810, time +0x2814) the trail is advanced
// and the timer ends when the owner's part 4 is gone or the time is up. The idle animation restarts unless the
// trail owner (+0x5bf8) is busy (+0x1b8).
extern "C" void fn_80136478(State* o)
{
    if (o->current == o->want) {
        o->draw = 0;
        o->holster = 0;
    } else if (o->want) {
        o->draw = 1;
        o->holster = 0;
    } else {
        o->draw = 0;
        o->holster = 1;
    }
    o->c8 = 0;
    o->cc = 0;
    o->rig->on = 0;
    if (o->draw) {
        float f = -o->pl->velY;
        if (!(f <= 2.0f)) {
            f = f * 0.1f + 0.2f;
            Clamp(f, 0.0f, 1.0f);
            fn_8013C960(o, fn_80140F58(o->surf, o->surface), f);
        }
    }
    o->rig->on = 0;
    if (o->swinging) {
        float dt = lbl_803D5278[0];
        o->swingTime -= dt;
        if (fn_8011A730(o->pl->trail))
            fn_8011B0F8(o->pl->trail, o->pl->drain * dt, 0);
        if (!fn_80119BE8(o->pl->parts, 4) || !(o->swingTime >= 0.0f)) {
            o->swinging = 0;
            o->f2800 = 0.0f;
        }
    }
    if (!o->pl->trail->Busy())
        fn_801150F4(o->pl, "bIsMidAirDashing", o->swinging, 0);
}
