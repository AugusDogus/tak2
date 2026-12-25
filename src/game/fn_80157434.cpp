// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_POKE=0x80406F70=0xbf800000
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x28
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x27
#include "port/types.h"
struct V3 {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct Probe { char pad[4]; virtual void Set(S32* v); };
struct Player { char p0[0x3e0]; GP(Probe) probe; };
struct Game { char p0[0x3a0]; GP(S32) world; };
extern "C" {
extern GP(Game) lbl_80404F64;
extern F32 lbl_80406F70;                 // pi / 2
void fn_8010F194(Player*, void*);
void fn_801150F4(Player*, const char*, int, int);
void fn_801187FC(Player*, int, int, int, int, int);
void fn_80155080(char*, const char*);
}
struct Vehicle {
    char p0[0x6b8];
    S32 f6b8;
    F32 f6bc, f6c0;
    char p6c4[0x1c];
    S32 f6e0;
    V3 push;
    void SetSteer(float v, float e)
    {
        f6b8 = 1;
        if (!(v >= -lbl_80406F70)) f6bc = -lbl_80406F70;
        else if (!(v <= lbl_80406F70)) f6bc = lbl_80406F70;
        else f6bc = v;
        f6c0 = e;
    }
    void ClearPush() { f6e0 = 0; push.Zero(); }
};
struct Ride {
    GP(Player) pl;
    char p4[4];
    char timers[0xe8];
    GP(Vehicle) veh;
    char set[0x40];
    F32 f134;
    char p138[0x1c];
    F32 f154;
    char p158[8];
    F32 f160;
    char p164[0x1c];
    F32 f180;
};
// Start of a slide-like player state (s; owner at +0, state block at +0xf0): loads its set (+0xf4), links the
// state data, sets the prompts, starts moves 0x1d00 and 0x5400, enables the owner's probe +0x3e0, resets the
// block's turn (+0x6b8 = 1, +0x6bc = 0 clamped to +-lbl_80406F70, +0x6c0 = 0) and its push (+0x6e0, +0x6e4). In
// level 0x28 the tuning is overridden: +0x134 = 40, +0x154 = 0.22, +0x160 = 0.12, +0x180 = 0.
extern "C" void fn_80157434(Ride* s)
{
    fn_80155080(s->set, "AnmlBoundSq");
    fn_8010F194(s->pl, s->timers);
    fn_801150F4(s->pl, "underControl", 1, 0);
    fn_801187FC(s->pl, 0x1d00, 1, 1, 0, 1);
    S32 on = 1;
    s->pl->probe->Set(&on);
    fn_801150F4(s->pl, "onGround", 0, 0);
    fn_801150F4(s->pl, "squirrelFlap", 1, 0);
    fn_801187FC(s->pl, 0x5400, 0, 0, 0, 1);
    s->veh->SetSteer(0.0f, 0.0f);
    s->veh->ClearPush();
    if (lbl_80404F64->world[1] == 0x28) {
        s->f134 = 40.0f;
        s->f180 = 0.0f;
        s->f160 = 0.12f;
        s->f154 = 0.22f;
    }
}
