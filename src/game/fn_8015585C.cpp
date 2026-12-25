// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0x21,0x80399ae4=0x80
// ppcdiff-run: PPC_POKE=0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0 PPC_RET=fn_8012A244=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92300000,0x92300098=0,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0x80
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92300000,0x92300098=0x92400000,0x80405708=0x100,0x80404F64=0x92100000,0x921003a0=0x92200000,0x92200004=0,0x80399460=0 PPC_VRET=0x92500000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92300000,0x92300098=0x92400000,0x80405708=0 PPC_VRET=0x92500000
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
extern GP(Game) lbl_80404F64;
extern GP(char) lbl_80404EDC;            // HUD
extern LevelTable lbl_80399440;          // level table (0x34 bytes per level, flags at +0x20)
void fn_8005559C(char*, int, int, float);       // HUD prompt
void fn_800DE194(Actor* p, char* v);
void fn_80103000(Cam*, int);
void fn_8010F194(Actor*, Timers*);
char* fn_8010F250(Actor* p);
void fn_801187FC(Actor*, int, int, int, int, int);   // start a move
Actor* fn_8012A244(char*);               // the mount of a ride handle
Cam* fn_8021467C(char*, int);            // camera mode object by id
void fn_80250BD4(Actor*, Actor*);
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
    if (lbl_80404F64->world[1] != 0x21) t->SetHandler(s->onA);
    fn_801187FC(s->pl, 0x6e00, 1, 0, 0, 1);
    fn_80250BD4(s->pl, fn_8012A244(s->handle));
    fn_800DE194(fn_8012A244(s->handle), fn_8010F250(s->pl));
    fn_8012A244(s->handle)->f8c0 = s->pl;
    fn_8012A244(s->handle)->f578 = s->pl;
    char* cams = s->pl->cams + 0x70;
    s->f110 = fn_8021467C(cams, 0xa)->f160;
    Cam* c = fn_8021467C(cams, 0xd);
    c->actor = s->pl;
    fn_80103000(c, 3);
    s->pl->SetCarrier(fn_8012A244(s->handle));
    fn_8012A244(s->handle)->Follow(s->pl->link);
    if (!(lbl_80399440.rows[lbl_80404F64->world[1]].flags & 0x80)) fn_8005559C(lbl_80404EDC + 0x516c, 0x3e, 1, 5.0f);
}
