// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=0,0x920001a8=0,0x920001a4=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000,0x920001a0=0x77,0x92302828=0x77,0x920001a8=0,0x920001a4=1 PPC_RET=fn_80119BE8=1,fn_801169A4=1,fn_802ABEEC=0x5700 PPC_AFTER=fn_801169A4:a4+0=0x77
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000,0x920001a0=0x77,0x92302828=0x78,0x920001a8=1,0x920001a4=1 PPC_RET=fn_80119BE8=1,fn_801169A4=1,fn_802ABEEC=0x5701 PPC_AFTER=fn_801169A4:a4+0=0x77
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000,0x920001a0=0x76,0x92302828=0x77,0x920001a8=1,0x920001a4=0 PPC_RET=fn_80119BE8=1,fn_801169A4=1,fn_802ABEEC=0x5700 PPC_AFTER=fn_801169A4:a4+0=0x77
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3f800000 PPC_RET=fn_80119BE8=1,fn_801169A4=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1,0x923027f8=0x3a83126f PPC_RET=fn_80119BE8=1,fn_801169A4=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1 PPC_RET=fn_80119BE8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92105bf8=0x92200000,0x922001b8=9,0x920000f0=0x92300000,0x92302824=1 PPC_RET=fn_80119BE8=1,fn_801169A4=1 PPC_CMPVALS=1
#include "port/types.h"
struct Control {
    char p0[0x27e4];
    S32 mode;                            // +0x27e4
    F32 scale, yaw, rate;
    S32 turnMode;                        // +0x27f4
    F32 speed, heading;
    char p2800[0x24];
    S32 ground;                          // +0x2824
    S32 groundObj;
};
struct Trail { char p0[0x1b8]; S32 mode; };
struct Actor {
    char p0[0x80];
    GP(char) anim;                       // +0x80
    char p84[0x2ac];
    GP(char) pad;                        // +0x330
    char p334[0x58c4];
    GP(Trail) trail;                     // +0x5bf8
};
struct Rider {
    GP(Actor) owner;
    char p4[0xec];
    GP(Control) ctl;                     // +0xf0
    char pf4[0x1c];
    char timer[0x8c];                    // +0x110
    S32 canPush;                         // +0x19c
    S32 target;
    S32 latchA, latchB;                  // +0x1a4
};
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
extern char lbl_803C5D4C[];              // class id / mask
int fn_801150F4(Actor*, const char*, int, int);
int fn_801169A4(Actor*, void*, int, S32*, int, float, float, float);   // out a4=1   nearest object of a type / kind in a cone
void fn_801187FC(Actor*, int, int, int, int, int);
int fn_80119BE8(char*, int);
void fn_80136478(Control*);
void fn_801550F8(char*, float);
void fn_80159F58(Rider* s);
int fn_802ABEEC(char*, int);           // current animation id
}
// Update of a player state (s; owner at +0, player state block at +0xf0): runs the weapon-change step and the
// timer at +0x110, and while the trail owner (+0x5bf8) is in mode 9: updates the target (fn_80159F58) and decides
// whether the interaction is possible (+0x19c): on a surface (+0x2824), button 5 held, moving (+0x27f8 above
// 0.01) and the object of kind 0xb0 found within 2.5 / 90 degrees is the tracked one (+0x1a0) but not the
// surface's own (+0x2828). The prompt "isPushing" follows +0x19c / +0x1a8, the two latches +0x1a4 / +0x1a8 drop when
// animation 0x5700 is over, and a possible interaction starts move 0x5700.
extern "C" void fn_80159730(Rider* s)
{
    fn_80136478(s->ctl);
    fn_801550F8(s->timer, 1.0f);
    if (s->owner->trail->mode == 9) {
        fn_80159F58(s);
        S32 found;
        if (s->ctl->ground && fn_80119BE8(s->owner->pad, 5) && s->ctl->speed > 0.01f &&
                     fn_801169A4(s->owner, lbl_803C5D4C, 0xb0, &found, 0, 2.5f, lbl_80406F88 * 90.0f, 1.0f) &&
                     found == s->target && s->ctl->groundObj != found)
            s->canPush = 1;
        else
            s->canPush = 0;
        fn_801150F4(s->owner, "isPushing", s->canPush || s->latchB, 0);
        if (s->latchA && (S16)fn_802ABEEC(s->owner->anim, 0) != 0x5700) s->latchA = 0;
        if (s->latchB && (S16)fn_802ABEEC(s->owner->anim, 0) != 0x5700) s->latchB = 0;
        if (s->canPush) fn_801187FC(s->owner, 0x5700, 0, 0, 0, 1);
    }
}
