#include "port/types.h"
#include "game/vtab.h"
struct Actor;
struct Link { VS5(a) virtual Actor* Owner(); };
extern "C" U32 lbl_80405708;             // flag bits given to linked targets
struct Actor {
    char p0[0x28];
    GP(Actor) carrier;
    char p2c[0x6c];
    GP(Link) link;
    char p9c[0x70];
    U32 flags;
    char p110[0x264];
    GP(Link) follow;
    GP(Actor) target;
    char p37c[0x1fc];
    GP(Actor) f578;
    char p57c[0x344];
    GP(Actor) f8c0;
    char p8c4[0x5300];
    GP(char) cams;
    void SetCarrier(Actor* m)
    {
        carrier = m;
        if (m) m->flags |= 0x10000;
    }
    void Follow(Link* w)
    {
        follow = w;
        if (w) {
            carrier = w->Owner();
            target = follow->Owner();
            if (lbl_80405708) target->flags |= lbl_80405708;
        } else {
            carrier = 0;
            target = 0;
        }
    }
};
struct Timers {
    char p0[0x3c];
    GP(char) handler;
    char p40[0xa8];
    void SetHandler(char* h) { handler = h; }
};
struct Game { char p0[0x3a0]; GP(S32) world; };
struct Level { U32 flags; char p4[0x30]; };
struct LevelTable { char p0[0x20]; Level rows[1]; };
struct Cam { char p0[0x10]; GP(Actor) actor; char p14[0x14c]; F32 f160; };
struct Ride {
    GP(Actor) pl;
    char p4[4];
    Timers timers;
    GP(char) handle;
    char pf4[0x1c];
    F32 f110;
    char onA[0x10];
};
extern "C" {
extern GP(Game) gWorld;
extern GP(char) gGame;            // HUD
extern LevelTable gLevels;          // level table (0x34 bytes per level, flags at +0x20)
void CGameMgr_ShowHint(char*, int, float, int);       // HUD prompt
void fn_800DE194(Actor* p, char* v);
void fn_80103000(Cam*, int);
void fn_8010F194(Actor*, Timers*);
char* fn_8010F250(Actor* p);
int CAvatar_StartAnimation(Actor*, int, int, int, int, int);   // start a move
Actor* CAvatar_GetMount(char*);               // the mount of a ride handle
Cam* CameraList_Find(char*, int);            // camera mode object by id
int fn_80250BD4(Actor*, Actor*);
}
// Start riding a mount (s: player component, *s = player, ride handle +0xf0): the component is hooked up (its
// state object is s+0x114 except in level 0x21), move 0x6e00 started, the player attached to the mount, the mount
// told about the player (fn_800DE194, +0x8c0, +0x578), the camera's mode-10 value +0x160 saved (+0x110) and mode 13
// given the player and set to 3; the mount becomes the player's carrier (+0x28, flag 0x10000) and follows the
// player's link (+0x98); outside levels with flag 0x80 the ride prompt 0x3e is shown for 5 s.
extern "C" void fn_8015585C(Ride* s)
{
    Timers* t = &s->timers;
    fn_8010F194(s->pl, t);
    if (gWorld->world[1] != 0x21) t->SetHandler(s->onA);
    CAvatar_StartAnimation(s->pl, 0x6e00, 1, 0, 0, 1);
    fn_80250BD4(s->pl, CAvatar_GetMount(s->handle));
    fn_800DE194(CAvatar_GetMount(s->handle), fn_8010F250(s->pl));
    CAvatar_GetMount(s->handle)->f8c0 = s->pl;
    CAvatar_GetMount(s->handle)->f578 = s->pl;
    char* cams = s->pl->cams + 0x70;
    s->f110 = CameraList_Find(cams, 0xa)->f160;
    Cam* c = CameraList_Find(cams, 0xd);
    c->actor = s->pl;
    fn_80103000(c, 3);
    s->pl->SetCarrier(CAvatar_GetMount(s->handle));
    CAvatar_GetMount(s->handle)->Follow(s->pl->link);
    if (!(gLevels.rows[gWorld->world[1]].flags & 0x80)) CGameMgr_ShowHint(gGame + 0x516c, 0x3e, 5.0f, 1);
}
