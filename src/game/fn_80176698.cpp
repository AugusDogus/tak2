// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_RET=fn_802AF10C=1,fn_801C0D14=0
// ppcdiff-run: PPC_RET=fn_802AF10C=0,fn_801C0D14=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106340=0
// ppcdiff-run: --sane
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Model { char pad0[0xc]; GP(void) nodes; };
struct Player {
    char pad0[0x80];
    GP(Model) model;                     // +0x80
    char pad84[0x364 - 0x84];
    S32 m364;                            // +0x364
    char pad368[0x6324 - 0x368];
    U8 node;                             // +0x6324
    char pad6325[0x6340 - 0x6325];
    GP(char) effect;                     // +0x6340
};
struct Tracker {                         // lane tracker
    char pad0[0x28];
    F32 speed;                           // +0x28
    char pad2c[0x48 - 0x2c];
    S32 restart;                         // +0x48
    S32 m4c;
    S32 m50, m54, m58;                   // +0x50
    char pad5c[0x180 - 0x5c];
    GP(char) lanes;                      // +0x180
    void Restart(int a, int b, int c) { restart = 1; m50 = a; m54 = b; m58 = c; }
};
struct State { S32 player; VS8(a) VS8(b) VS8(c) VS7(d) virtual void Setup(); };
struct Ride {
    GP(Player) player;
    GP(char) vt;
    char slots[0x944 - 8];               // +8
    S32 m944;
    char pad948[0x954 - 0x948];
    S32 m954, m958, m95c;
    char pad960[0x96c - 0x960];
    S32 m96c, m970;
    char pad974[0x98c - 0x974];
    S32 wind, wind2, engine;             // +0x98c sound handles
    char pad998[0x9e4 - 0x998];
    F32 m9e4, m9e8;
    char pad9ec[0xa0c - 0x9ec];
    F32 ma0c, ma10;
    S32 ma14;
    F32 ma18, ma1c, ma20, ma24, ma28;
    char pada2c[0xa40 - 0xa2c];
    S32 ma40, ma44, ma48;
    char pada4c[0xa54 - 0xa4c];
    F32 maxLean, lean;                   // +0xa54
    Tracker tracker;                     // +0xa5c
};
extern "C" {
extern F32 lbl_80406F88;           // degrees to radians
extern GP(char) lbl_80405120;
extern char lbl_803E0370[];
extern GP(char) lbl_803A367C[];          // lane table
void fn_8010F194(Player*, char*);
void fn_801150F4(Player*, const char*, int, int);
int fn_801187FC(Player*, int, int, int, int, int);   // start a move
void fn_80177BD4(Tracker*);
void fn_80177C6C(Tracker*, int);
void fn_801782D8(Tracker*, GP(char)*);
void fn_801C0974(const char*, S32*);     // start a looping sound into a handle
int fn_801C0D14(S32);                    // sound handle is playing
void fn_801C0E70(S32*);
int fn_801CE3A8(void*, const char*, int);
void fn_8023BD50(Player*, int, int);
void fn_80293654(char*);
int fn_802AF10C(void* tbl, GP(char)* out, const char* name);   // out a2=1
void fn_802F3C6C(char*);
}
// Enter the ride state (s; *s = player): counters and blend values cleared, the engine sound stopped, +0x970 set
// when the model has the named node, lean limit 60 degrees, the lane tracker +0xa5c restarted (with the start
// values +0xa40..+0xa48), the player's effect +0x6340 stopped, a resource looked up (+0x958), the two loop sounds
// started if silent, the input consumed, the component hooked up, the setup virtual run, move 0x101 started, the
// tracker given the lane table lbl_803A367C (speed 1) and the player's node +0x6324 hidden.
extern "C" void fn_80176698(Ride* s)
{
    s->m944 = 0;
    s->m95c = 0;
    s->m954 = 0;
    fn_802F3C6C(lbl_803E0370);
    s->ma14 = 0;
    s->ma18 = 0.0f;
    s->ma1c = 0.0f;
    s->ma20 = 0.0f;
    s->ma24 = 0.0f;
    s->ma28 = 0.0f;
    fn_801C0E70(&s->engine);
    s->m970 = 0;
    PORT_TEMP0(GP(char), node);
    if (fn_802AF10C(s->player->model->nodes, &node, "jujujuniorsnowb")) s->m970 = 1;
    s->lean = 0.0f;
    s->maxLean = lbl_80406F88 * 60.0f;
    s->m9e4 = 0.25f;
    s->m9e8 = 20.0f;
    Tracker* t = &s->tracker;
    fn_80177C6C(t, 0);
    t->restart = 1;
    int x = s->ma40, y = s->ma44, z = s->ma48;
    t->m50 = x;
    t->m54 = y;
    t->m58 = z;
    s->ma0c = 0.0f;
    if (s->player->effect) fn_80293654(s->player->effect);
    s->m958 = fn_801CE3A8(lbl_80405120, "DaveSnow", -1);
    if (!fn_801C0D14(s->wind)) fn_801C0974("icywind_l", &s->wind);
    if (!fn_801C0D14(s->wind2)) fn_801C0974("icywind2_l", &s->wind2);
    fn_801150F4(s->player, "onGround", 0, 0);
    fn_8010F194(s->player, s->slots);
    ((State*)s)->Setup();
    fn_801187FC(s->player, 0x101, 1, 1, 0, 1);
    s->m96c = 1;
    s->player->m364 = 1;
    fn_80177BD4(t);
    t->speed = 1.0f;
    fn_801782D8(t, lbl_803A367C);
    s->tracker.lanes = (GP(char))lbl_803A367C;
    fn_8023BD50(s->player, s->player->node, 0);
}
