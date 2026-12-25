#include "port/types.h"
#include "math/vec.h"
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& r, float g) { r.y = g; }
struct Tune { char pad0[0x3c]; F32 lives; };
struct Player {
    char pad0[0x5bf8];
    GP(Tune) tune;                       // +0x5bf8
    char pad5bfc[0x60fc - 0x5bfc];
    U32 hud;                             // +0x60fc
    char pad6100[0x6360 - 0x6100];
    GP(char) board;                      // +0x6360
};
struct Text { char data[0x1ec]; };
struct Tracker { char pad0[0xbe0 - 0xa5c]; };
struct Ride {
    GP(Player) player;
    char pad4[0x370 - 4];
    Text warn;                           // +0x370
    Text timer;                          // +0x55c
    Text score;                          // +0x748
    F32 m934, m938; S32 m93c;
    char pad940[0x960 - 0x940];
    S32 m960;
    char pad964[0x998 - 0x964];
    S32 m998;
    F32 m99c, m9a0, m9a4, m9a8, m9ac, m9b0, m9b4, m9b8, m9bc, m9c0, m9c4, m9c8, m9cc, m9d0, m9d4;
    char pad9d8[0x9f4 - 0x9d8];
    F32 m9f4, m9f8, m9fc, ma00, ma04; S32 ma08, ma0c; F32 ma10;
    char pada14[0xa4c - 0xa14];
    S32 lives;                           // +0xa4c
    char pada50[0xa5c - 0xa50];
    Tracker tracker;                     // +0xa5c
    Vec3f accel;                         // +0xbe0
    Vec3f gravity;                       // +0xbec
};
struct Level { S32 m0, id; char pad8[8]; S32 active; };
struct World { char pad0[0x3a0]; GP(Level) level; };
struct Hud { char pad0[0xf0]; S32 split; };
struct LevelInfo { char pad0[0x20]; U32 flags; char pad24[0x34 - 0x24]; };
extern "C" {
extern GP(World) gWorld;
extern GP(Hud) gGame;
extern GP(char) gTracks;
extern LevelInfo gLevels[];         // level table
extern U32 lbl_803A150C[];               // player colours
void fn_802D3ED8(void*, int, int, int, int);
void fn_802D3300(void*, int, int, int, int);       // colour
void fn_802D30C8(void*, float, float);             // scale
void CMenuItem_SetSize(void*, float, float);             // anchor
void CMenuItem_SetPos(void*, float, float);             // position
void CTextItem_SetText(void*, const char*);              // text
void fn_802D3E3C(void*);                           // hide
void CMenuItem_Draw(void*);                           // update
void fn_802D33CC(void*, unsigned);
void fn_802D8B20(void*, float);
void fn_80177BC0(Tracker*);
void fn_80177BD4(Tracker*);
void fn_802F59D4(char*);
void fn_802F7158(char*);
}
static inline bool Split(Hud* h)
{
    U32 f = gLevels[gWorld->level->id].flags;
    bool r = false;
    if ((f & 0x10) || (h->split && (f & 0x40))) r = true;
    return r;
}
// Board ride: reset the ride state and physics tuning and lay out the three HUD texts (warning, timer, score) in the
// player's half of the screen (240 pixels per player).
extern "C" void fn_8016BA98(Ride* s)
{
    s->m9c8 = 150.0f;
    s->m998 = 0;
    s->m9d0 = 0.0f;
    s->m9d4 = 0.0f;
    Zero(s->gravity);
    SetY(s->gravity, -9.8f);
    s->m99c = 0.0f;
    Zero(s->accel);
    s->m9c4 = -11.8f;
    s->m9bc = 0.25f;
    float one = 1.0f;
    s->m9a8 = 3.0f;
    s->m9b0 = 1.05f;
    s->m9a4 = 0.05f;
    s->m99c = 0.0f;
    s->m9f4 = 0.0f;
    s->m9f8 = 0.0f;
    s->m9ac = one;
    s->m9b8 = one;
    s->m9a0 = 0.0f;
    s->m9b4 = 0.0f;
    s->m9fc = 0.1f;
    s->lives = (int)s->player->tune->lives;
    fn_802D3ED8(&s->warn, 1, 0xff, 2, 2);
    fn_802D3300(&s->warn, 0xff, 0x20, 0x20, 0xff);
    fn_802D30C8(&s->warn, 1.5f, 1.5f);
    CMenuItem_SetSize(&s->warn, 0.5f, 0.5f);
    CMenuItem_SetPos(&s->warn, 320.0f, (float)s->player->hud * 240.0f + 120.0f);
    CTextItem_SetText(&s->warn, "Wrong Way");
    fn_802D3E3C(&s->warn);
    CMenuItem_Draw(&s->warn);
    s->ma10 = 0.0f;
    float y = (float)s->player->hud * 240.0f + 44.0f;
    fn_802D3ED8(&s->timer, 1, 0xff, 2, 2);
    fn_802D33CC(&s->timer, lbl_803A150C[s->player->hud]);
    fn_802D30C8(&s->timer, 1.0f, 1.0f);
    CMenuItem_SetSize(&s->timer, 0.0f, 0.5f);
    CMenuItem_SetPos(&s->timer, 32.0f, y);
    CTextItem_SetText(&s->timer, "");
    CMenuItem_Draw(&s->timer);
    fn_802D3ED8(&s->score, 1, 0xff, 2, 2);
    fn_802D3300(&s->score, 0xff, 0xff, 0x20, 0xff);
    fn_802D30C8(&s->score, 0.75f, 0.75f);
    CMenuItem_SetSize(&s->score, 0.5f, 0.5f);
    fn_802D8B20(&s->score, 0.5f);
    if (Split(gGame))
        CMenuItem_SetPos(&s->score, 157.0f, (float)s->player->hud * 240.0f + 125.0f);
    else
        CMenuItem_SetPos(&s->score, 317.0f, (float)s->player->hud * 240.0f + 125.0f);
    CTextItem_SetText(&s->score, "");
    CMenuItem_Draw(&s->score);
    fn_80177BC0(&s->tracker);
    s->m934 = 0.0f;
    s->m938 = 10.0f;
    s->ma00 = 0.0f;
    s->m93c = 0;
    fn_80177BD4(&s->tracker);
    if (s->player->board) {
        fn_802F59D4(s->player->board);
        if (s->player->hud + 1 == gWorld->level->active)
            fn_802F7158(gTracks);
    }
    s->m960 = 0;
}
