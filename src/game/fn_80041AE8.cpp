#include "port/types.h"
#include "game/vtab.h"
struct Screen {
    char pad[0x8];
    VS8(a)
    virtual void Click();               // vtable +0x48
    VS8(b) VS8(c) VS8(d) VS5(e)
    virtual void Say(const char* movie);   // vtable +0x138
};
#define LIST(s) ((char*)(s) + 0x10)     // the item list of a screen
struct Page {
    char pad[0x8];
    VS1(a)
    virtual void Open();                // vtable +0x10
};
struct Backdrop {
    char pad[0xc4];
    VS1(a)
    virtual void Stop();                // vtable +0x10
};
struct Mode { char p0[0x20]; S32 type; };
struct Globals {
    char p0[0x28];
    S32 quit;                           // +0x28
    char p2c[0x3a0 - 0x2c];
    GP(Mode) mode;                      // +0x3a0
    char p3a4[0x3878 - 0x3a4];
    GP(Page) game;                      // +0x3878
    char p387c[0x3888 - 0x387c];
    S32 newGame;                        // +0x3888
    GP(char) save;                      // +0x388c
};
struct Hud {
    char p0[0xac];
    S32 screen;                         // +0xac
    char pb0[0xc0 - 0xb0];
    S32 fc0, fc4, fc8;                  // +0xc0
    char pcc[0xdc - 0xcc];
    GP(Backdrop) backdrop;              // +0xdc
    char pe0[0xe8 - 0xe0];
    S32 fe8, fec, ff0;                  // +0xe8
    char pf4[0x140 - 0xf4];
    F32 volume;                         // +0x140
};
struct Player {
    char p0[0x7c];
    S32 f7c;                            // +0x7c
    char p80[0x88 - 0x80];
    S32 f88;                            // +0x88
};
struct Selection { S32 f0, level, f8, next, item[3], extra; };   // current ids
struct Option { GP(const char) name; GP(const char) sound; };
struct LevelInfo { S32 p0[8]; U32 flags; S32 p24[4]; };         // 0x34 bytes
extern "C" {
// gptr=gGame
extern GP(Hud) gGame;            // front-end state
extern GP(Globals) gWorld;        // game globals
extern GP(Player) gSound;         // music player
extern Selection lbl_803C64B4;
extern GP(const char) lbl_8039117C[][4];   // movies of screens 3..
extern GP(const char) lbl_803911FC[][4];   // movies of screens 0xb..
extern Option lbl_80390F8C[], lbl_80391094[], lbl_803910CC[];
extern LevelInfo gLevels[];
char* fn_8003DB30(char*);               // current item widget
int fn_8003DB9C(char*, char*);          // item index
void fn_800680E4(Globals*, int, int);   // switch the level
void fn_80070A80(Globals*);
void fn_8004A4E4(char*);
int Sfx_Play2D(const char*, float, int, float);   // play a sound
int fn_802602B8(Player*, float);
int fn_802605D0(Player*, float);
void StreamQueue__ClearPending(Player*);
void fn_8025DC20(Player*, const char*, int, float, float);
}

// Menu input event: id is the activated command; changes the screen (+0xac), plays feedback and
// starts a mode change (fn_800680E4).
extern "C" void fn_80041AE8(Screen* s, int id) {
    char* cur = fn_8003DB30(LIST(s));
    switch (id) {
    case 0x110:
        gGame->screen = 0;
        lbl_803C64B4.level = lbl_803C64B4.next;
        gWorld->mode->type = 7;
        fn_800680E4(gWorld, lbl_803C64B4.level, 0);
        s->Click();
        break;
    case 0x100:
    case 0x223:
    case 0x224:
    case 0x226:
        if (id != 0x100) {
            if (id == 0x223) lbl_803C64B4.next = 1;
            if (id == 0x224) lbl_803C64B4.next = 2;
            if (id == 0x226) lbl_803C64B4.next = 0;
        }
        if (lbl_803C64B4.next == -1) {
            gGame->screen = 0;
            gGame->fe8 = 1;
            gWorld->newGame = 1;
            fn_80070A80(gWorld);
        } else if (lbl_803C64B4.next >= 0x18 && lbl_803C64B4.next <= 0x2a) {
            s->Click();
            lbl_803C64B4.level = lbl_803C64B4.next;
            gGame->screen = 7;
            gWorld->game->Open();
        } else {
            gGame->screen = 0;
            lbl_803C64B4.level = lbl_803C64B4.next;
            gWorld->mode->type = 7;
            fn_800680E4(gWorld, lbl_803C64B4.level, 0);
        }
        if (!(lbl_803C64B4.level >= 0x18 && lbl_803C64B4.level <= 0x2a)) s->Click();
        break;
    case 0x15d:
        s->Click();
        if (lbl_803C64B4.extra == 0x2a) {
            gGame->fc0 = -1;
            gGame->fc4 = 1;
            gGame->fc8 = 0;
            lbl_803C64B4.level = 0x2a;
            gWorld->mode->type = 7;
            fn_800680E4(gWorld, lbl_803C64B4.level, 0);
        } else {
            gGame->fc8 = 1;
            int boss = (gLevels[lbl_803C64B4.extra].flags >> 6) & 1;
            if (boss) {
                gGame->screen = 1;
                gWorld->game->Open();
            } else {
                gGame->backdrop->Stop();
                gGame->screen = 0;
                gWorld->mode->type = 7;
                fn_800680E4(gWorld, lbl_803C64B4.extra, 0);
            }
        }
        break;
    case 0x101:
        gGame->screen = 0;
        gGame->fe8 = 1;
        gWorld->newGame = 0;
        fn_80070A80(gWorld);
        s->Click();
        break;
    case 0x12d:
        s->Click();
        gGame->screen = 1;
        gWorld->game->Open();
        break;
    case 0x152:
        s->Click();
        gWorld->quit = 1;
        break;
    case 0x10d:
        s->Click();
        gGame->fec = 1;
        fn_8004A4E4(gWorld->save + 0x31ca4);
        Sfx_Play2D("menu_entry", 1.0f, 0, 0.0f);
        break;
    case 0x225:
        gGame->screen = 0;
        s->Say("E3_Spot");
        break;
    case 0x122:
        gGame->screen = 2;
        s->Say("SBSP_HomeVideo");
        break;
    case 0x124:
        gGame->screen = 2;
        s->Say("FOP_GCN");
        break;
    case 0x125:
        gGame->screen = 2;
        s->Say("Jimmy_GBA");
        break;
    case 0x126:
        gGame->screen = 2;
        s->Say("SBSP_GCN");
        break;
    case 0x123:
        gGame->screen = 2;
        s->Say("Avatar_Trailer");
        break;
    case 0x135:
        s->Say("Tak2GCcredits");
        break;
    case 0x130:
        gGame->screen = 2;
        s->Say("Tak2Intro");
        break;
    case 0x151:
        gGame->screen = 1;
        s->Say("SonyMagDemo");
        break;
    case 0x174:
        s->Click();
        gGame->screen++;
        gWorld->game->Open();
        break;
    case 0x170:
        s->Click();
        gGame->screen = 2;
        gWorld->game->Open();
        break;
    case 0x171:
        s->Click();
        gGame->screen = 3;
        gWorld->game->Open();
        break;
    case 0x172:
        s->Click();
        gGame->screen = 0xb;
        gWorld->game->Open();
        break;
    case 0x173:
        s->Click();
        gGame->screen = 0xd;
        gWorld->game->Open();
        lbl_803C64B4.item[0] = -1;
        lbl_803C64B4.item[1] = -1;
        lbl_803C64B4.item[2] = -1;
        break;
    case 0x12e:
        s->Say("Tak2unlockableart");
        break;
    case 0x17b:
        s->Say("Animal_Spirits");
        break;
    case 0x175:
        s->Say(lbl_8039117C[gGame->screen - 3][fn_8003DB9C(LIST(s), cur)]);
        break;
    case 0x176:
        s->Say(lbl_803911FC[gGame->screen - 0xb][fn_8003DB9C(LIST(s), cur)]);
        break;
    case 0x177:
        if (lbl_803C64B4.item[0] == -1) {
            Sfx_Play2D("menu_error", 1.0f, 0, 2.0f);
        } else {
            fn_802602B8(gSound, 1.0f);
            gSound->f7c = 0;
            gSound->f88 = 3;
            fn_802605D0(gSound, gGame->volume);
            StreamQueue__ClearPending(gSound);
            fn_8025DC20(gSound, lbl_80390F8C[lbl_803C64B4.item[0]].sound, 1, 4.0f, 0.0f);
        }
        break;
    case 0x178:
        if (lbl_803C64B4.item[1] == -1) Sfx_Play2D("menu_error", 1.0f, 0, 2.0f);
        else Sfx_Play2D(lbl_80391094[lbl_803C64B4.item[1]].sound, 1.0f, 0, 0.0f);
        break;
    case 0x179:
        if (lbl_803C64B4.item[2] == -1) Sfx_Play2D("menu_error", 1.0f, 0, 2.0f);
        else Sfx_Play2D(lbl_803910CC[lbl_803C64B4.item[2]].sound, 1.0f, 0, 0.0f);
        break;
    case 0x17a:
        break;
    case 0x15b:
        gGame->screen = 0;
        gGame->backdrop->Stop();
        gGame->ff0 = 0;
        gWorld->mode->type = 7;
        fn_800680E4(gWorld, lbl_803C64B4.extra, 0);
        break;
    case 0x15c:
        gGame->screen = 0;
        gGame->backdrop->Stop();
        gGame->ff0 = 1;
        gWorld->mode->type = 7;
        fn_800680E4(gWorld, lbl_803C64B4.extra, 0);
        break;
    }
}
