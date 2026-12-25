#include "port/types.h"
#include "math/vec.h"
struct Cam;
struct Rig { char p0[0x104]; U32 flags; U16 frame; };
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    Vec3f vel, acc;                      // +0x64
    char p7c[4];
    GP(Rig) rig;                         // +0x80
    char p84[0x110];
    char brain[0x1d8];                   // +0x194
    F32 yaw;                             // +0x36c
    char p370[0x5854];
    GP(Cam) cam;                         // +0x5bc4
};
struct Hook {
    char p0[0x34];
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;                           // +0x64
    char p70[0x10];
    GP(Rig) rig;                         // +0x80
    char p84[0x110];
    char brain[0x3a0];                   // +0x194
    F32 f534;
};
struct Control { char p0[0x27e4]; S32 mode; };
struct Links {
    GP(char) v[0x3a];
    void Set(int i, char* x) { v[i] = x; }
};
struct Swing {
    GP(Actor) owner;
    S32 f4;
    Links links;                         // +8
    GP(Control) ctl;                     // +0xf0
    char pf4[0x1c];
    char onA[0x10], onB[0x10], onC[0x10], onD[0x10];   // +0x110: event handlers
    S32 state;                           // +0x150
    GP(Hook) hook;                       // +0x154
    Vec3f dir;                           // +0x158
    GP(Actor) target;                    // +0x164
    Vec3f grip;                          // +0x168
    F32 timer;                           // +0x174
    S32 accepted;                        // +0x178
    F32 f17c, hintTime;
    S32 hints, hintOn, f18c;             // +0x184
    GP(char) reticle;                    // +0x190
    Vec3f aim;                           // +0x194
    S32 f1a0;
    char p1a4[0x10];
    Vec3f f1b4;
    F32 f1c0, f1c4, f1c8, yaw, f1d0, f1d4, roll, rollTo, rollRate, dist;   // +0x1c0
};
struct Clock { char p0[0x1c]; F32 dt, now; };
struct Mode { S32 f0; S32 level; };
struct World { char pad[0x3a0]; GP(Mode) mode; };
extern "C" void CGameMgr_ShowHint(char*, int, float, int);
struct Hint {
    char p0[0xfc];
    U8 depth;
    void Pop() { if (depth) depth--; }
};
struct Hud { char p0[0xf4]; S32 frame; char pf8[0x5074]; Hint hint; };
extern "C" {
extern GP(World) gWorld;           // game globals
extern GP(Hud) gGame;             // HUD / session
extern F32 lbl_8040641C;
extern Clock gTime;               // game clock
extern Vec3f lbl_803C63E8;               // carry offset
extern char lbl_803C63F4[];
extern char lbl_803D613C[];
extern char gEvents[];              // message hub
extern char gVoiceOver[];
extern char lbl_803E0370[];
void fn_80164D54(Swing*);
void fn_80163C28(Swing*);
void fn_80163DAC(Swing*);
void fn_80164F00(Swing*);
void fn_80205680(Hook*, float);
void fn_8003371C(void*, const char*, int);
float sinf(float);                // sin
float cosf(float);                // cos
char* CameraList_Find(char*, int);           // camera mode object by id
Vec3f* fn_80217588(char*);
void fn_802062E4(Hook*, const Vec3f&, float, float);
void fn_801CA8D4(char*, int, Hook*, int);
void CEventDispatcher_Send(char*, int, int, void*, char*);
void fn_802F3A24(char*, int, float, float);
int fn_80206B40(Hook*, char*, float, float, int);
void fn_80130734(Control*);
int ts_GetCurrentScript(Rig*, int);
}
struct Cam { char p0[0x70]; char modes[0x10]; };
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c;
    r.m[1] = 0.0f;
    r.m[2] = -s;
    r.m[3] = 0.0f;
    r.m[4] = 1.0f;
    r.m[5] = 0.0f;
    r.m[6] = s;
    r.m[7] = 0.0f;
    r.m[8] = c;
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

static inline Vec3f Row(const Mtx33& r, int i) { return Vec3f(r.m[i * 3], r.m[i * 3 + 1], r.m[i * 3 + 2]); }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline Vec3f Scale(Vec3f& v, float s) { v.x *= s; v.y *= s; v.z *= s; return v; }
static inline int Level() { return gWorld->mode->level; }
// Carried-object (flea) power state machine, per frame. States 0..2: the object (s+0x154) rides on the player
// (s+0), with a per-frame hand offset in level 0x29. 3: throw it along the camera direction. 4..7: wait, hand over to the
// target (s+0x164). 8..15: timed endings back to state 16.
extern "C" void fn_801627EC(Swing* s)
{
    fn_80164D54(s);
    if (Level() == 0x29 && lbl_8040641C == -1.0f) fn_80163C28(s);
    if (s->state <= 2) {
        Rig* rig = s->hook->rig;
        if (rig->flags & 2) rig->frame = s->owner->rig->frame;
        s->hook->pos = s->owner->pos;
        if (Level() == 0x29) {
            Vec3f ofs;
            Zero(ofs);
            Vec3f side = Row(s->owner->rot, 0);
            switch (gGame->frame) {
            case 3:
                ofs = side * -0.03f;
                SetY(ofs, -0.01f);
                break;
            case 2:
                ofs = side * -0.01f;
                SetY(ofs, -0.03f);
                break;
            case 4:
                Scale(ofs, 0.0f);
                SetY(ofs, -0.01f);
                break;
            case 5:
                ofs = side * 0.01f;
                SetY(ofs, -0.01f);
                break;
            case 6:
                Scale(ofs, 0.0f);
                SetY(ofs, -0.01f);
                break;
            case 7:
                ofs = side * -0.11f;
                SetY(ofs, 0.04f);
                break;
            case 8:
                {
                    Vec3f none;
                    Zero(none);
                    ofs = none;
                }
                SetY(ofs, 0.015f);
                break;
            }
            s->hook->pos += ofs;
        }
        fn_80205680(s->hook, s->owner->yaw);
    }
    switch (s->state) {
    case 0:
        if (gTime.now > s->hintTime) {
            if (s->hintOn) {
                CGameMgr_ShowHint((char*)&gGame->hint, 0x16, 3.0f, 0);
            } else {
                gGame->hint.Pop();
                CGameMgr_ShowHint((char*)&gGame->hint, 0x15, 3.0f, 0);
                const char* names[2] = { "JIB_840", "JIB_850" };
                if (++s->hints <= 4) fn_8003371C(gVoiceOver, names[s->hints & 1], 2);
            }
            s->hintOn = s->hintOn == 1 ? 0 : 1;
            s->hintTime = gTime.now + 10.0f;
        }
        break;
    case 3: {
        s->state = 4;
        Mtx33 rot;
        SetRotY(rot, s->yaw);
        s->hook->pos = s->owner->pos + lbl_803C63E8 * rot;
        Vec3f v = *fn_80217588(CameraList_Find(s->owner->cam->modes, 4));
        v.Normalize();
        s->dir = v;
        v *= 5.0f;
        s->hook->vel = v;
        fn_802062E4(s->hook, s->hook->pos + s->dir, 0.1f, 0.0f);
        fn_801CA8D4(gEvents, 0x200b2, s->hook, 0);
        break;
    }
    case 4:
        if (gTime.now > s->timer) {
            s->state = 5;
            s->dist = 0.0f;
            fn_802F3A24(lbl_803E0370, 2, 9999.0f, 1.0f);
        }
        break;
    case 6:
        s->accepted = 1;
        CEventDispatcher_Send(gEvents, 0x200b6, 0, s->hook, s->target ? s->target->brain : 0);
        if (s->accepted) {
            s->state = 7;
            s->timer = gTime.now + 3.0f;
            if (Level() == 0x29) {
                fn_80163DAC(s);
            } else if (s->target->rig->flags & 0x1000000) {
                CGameMgr_ShowHint((char*)&gGame->hint, 0x19, 0.0f, 0);
                s->links.Set(15, s->onC);
            } else {
                CGameMgr_ShowHint((char*)&gGame->hint, 0x18, 0.0f, 0);
            }
            fn_80206B40(s->hook, lbl_803D613C, 0.25f, 0.0f, 0);
        } else {
            s->state = 12;
        }
        break;
    case 7:
        if (gTime.now > s->timer) {
            CEventDispatcher_Send(gEvents, 0x200ba, 0, s->hook, s->target ? s->target->brain : 0);
            fn_80206B40(s->hook, lbl_803C63F4, 0.25f, 0.0f, 0);
            s->state = 12;
        }
        break;
    case 8:
    case 9:
        if (gTime.now > s->timer) {
            fn_80206B40(s->hook, lbl_803C63F4, 0.25f, 0.0f, 0);
            s->state = 16;
            CEventDispatcher_Send(gEvents, 0x2000e, 0, s->owner, s->hook ? s->hook->brain : 0);
            fn_80130734(s->ctl);
        }
        break;
    case 12:
        s->state = 13;
        s->timer = gTime.now + 0.5f;
        s->hook->vel = s->dir * -0.5f;
        s->hook->vel.y = 0.5f;
        CEventDispatcher_Send(gEvents, 0x200bb, 0, s->owner, s->hook ? s->hook->brain : 0);
        break;
    case 10:
    case 11:
    case 13:
    case 15:
        if (gTime.now > s->timer) {
            s->state = 16;
            CEventDispatcher_Send(gEvents, 0x2000e, 0, s->owner, s->hook ? s->hook->brain : 0);
            fn_80130734(s->ctl);
        }
        break;
    case 14:
        if (gTime.now > s->timer) {
            fn_80164F00(s);
            s->state = 13;
            s->timer = gTime.now + 0.25f;
        }
        break;
    case 1:
        if ((S16)ts_GetCurrentScript(s->owner->rig, 0) != 0x5f00) {
            s->state = 16;
            fn_80130734(s->ctl);
        }
        break;
    }
}
