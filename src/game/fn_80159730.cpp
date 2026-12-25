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
extern char kClass_Mover[];              // class id / mask
void CActor_SetAnimScriptVarInt(Actor*, const char*, int, int);
int fn_801169A4(Actor*, void*, int, S32*, float, float, int, float);   // out a4=1   nearest object of a type / kind in a cone
int CAvatar_StartAnimation(Actor*, int, int, int, int, int);
int fn_80119BE8(char*, int);
void fn_80136478(Control*);
void fn_801550F8(char*, float);
void fn_80159F58(Rider* s);
int ts_GetCurrentScript(char*, int);           // current animation id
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
                     fn_801169A4(s->owner, kClass_Mover, 0xb0, &found, 2.5f, lbl_80406F88 * 90.0f, 0, 1.0f) &&
                     found == s->target && s->ctl->groundObj != found)
            s->canPush = 1;
        else
            s->canPush = 0;
        CActor_SetAnimScriptVarInt(s->owner, "isPushing", s->canPush || s->latchB, 0);
        if (s->latchA && (S16)ts_GetCurrentScript(s->owner->anim, 0) != 0x5700) s->latchA = 0;
        if (s->latchB && (S16)ts_GetCurrentScript(s->owner->anim, 0) != 0x5700) s->latchB = 0;
        if (s->canPush) CAvatar_StartAnimation(s->owner, 0x5700, 0, 0, 0, 1);
    }
}
