#include "port/types.h"
#include "math/vec.h"
struct Rot33 : Mtx33 { Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    Rot33 rot;                           // +0x40
    const Vec3f& Pos() const { return pos; }
};
struct Control {
    char p0[0x2824];
    S32 ground;                          // +0x2824
    GP(Actor) groundObj;
};
struct Action { S32 w[4]; };
struct Rider {
    GP(Actor) owner;
    char p4[0x40];
    GP(Action) action;                   // +0x44
    char p48[0xa8];
    GP(Control) ctl;                     // +0xf0
    char pf4[0x5c];
    Action push, climb, talk;            // +0x150, +0x160, +0x170
    char p180[0x1c];
    S32 canPush;                         // +0x19c
    GP(Actor) target;                    // +0x1a0
    S32 latchA, latchB;                  // +0x1a4, +0x1a8
    GP(Actor) other;                     // +0x1ac
    GP(Actor) used;                      // +0x1b0
};
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
extern GP(char) gGame;            // HUD
extern char kClass_Mover[], kClass_Simple[];   // type ids
int fn_801169A4(Actor*, void*, int, GP(Actor)*, float, float, int, float);   // nearest object of a type / kind in a cone
void CGameMgr_ShowHint(char*, int, float, int);       // show a button hint
float cosf(float);                // cos
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Player state: which context action is on offer (s+0x44 = its handler record) and its button hint. In order: an
// object of type kClass_Mover / kind 0xb0 within 2.5 and 90 degrees that is not the one stood on (hint 0x12); a kind
// 0x9d object within 3 and 45 degrees that the player approaches from its front (within 22 degrees of its forward
// axis; hint 0x2b); a kind 0xbc object within 2 (hint 0x2c). All need the grounded flag (state machine +0x2824) and
// their own latch (s+0x19c / +0x1a4 / +0x1a8) clear.
extern "C" void fn_80159F58(Rider* s)
{
    int hint = 0;
    float fade = 0.0f;
    if (fn_801169A4(s->owner, kClass_Mover, 0xb0, &s->target, 2.5f, lbl_80406F88 * 90.0f, 0, 1.4f) &&
        s->ctl->ground && !s->canPush && s->ctl->groundObj != s->target) {
        hint = 0x12;
        s->action = &s->push;
    } else if (fn_801169A4(s->owner, kClass_Simple, 0x9d, &s->other, 3.0f, lbl_80406F88 * 45.0f, 0, 1.5f) &&
               !s->latchA && s->used != s->other && s->ctl->ground) {
        Vec3f fwd = s->other->rot.Fwd();
        Vec3f d = s->other->Pos() - s->owner->Pos();
        SetY(d, 0.0f);
        NormFast(d);
        if (Dot(d, fwd) > cosf(lbl_80406F88 * 22.0f)) {
            hint = 0x2b;
            s->action = &s->climb;
        }
    } else if (fn_801169A4(s->owner, kClass_Simple, 0xbc, &s->other, 2.0f, lbl_80406F88 * 45.0f, 0, 1.5f) &&
               !s->latchB && s->ctl->ground) {
        hint = 0x2c;
        s->action = &s->talk;
    }
    if (hint) CGameMgr_ShowHint(gGame + 0x516c, hint, fade, 0);
}
