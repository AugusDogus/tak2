#include "port/types.h"
#include "game/vtab.h"
// ppcdiff-sweep: args=a2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x224 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=0xffffffff,0x803C64B8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=0x20,0x803C64B8=0x20
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=5,0x803C64B8=5
// ppcdiff-run: PPC_ARGS=a2=0x226 PPC_POKE=0x803C64C0=0x2a,0x803C64B8=0x2a
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=0x2a,0x80399494=0
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=3,0x80399494=0x40
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=3,0x80399494=0
// ppcdiff-run: PPC_ARGS=a2=0x15d PPC_POKE=0x803C64D0=3,0x80399494=0xffffffbf
// ppcdiff-run: PPC_ARGS=a2=0x177 PPC_POKE=0x803C64C4=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x177 PPC_POKE=0x803C64C4=2
// ppcdiff-run: PPC_ARGS=a2=0x178 PPC_POKE=0x803C64C8=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x179 PPC_POKE=0x803C64CC=0xffffffff
// ppcdiff-run: PPC_ARGS=a2=0x178 PPC_POKE=0x803C64C8=1
// ppcdiff-run: PPC_ARGS=a2=0x179 PPC_POKE=0x803C64CC=1
// ppcdiff-run: PPC_ARGS=a2=0x175 PPC_POKE=0x803C64D0=1
// ppcdiff-run: PPC_ARGS=a2=0x176 PPC_POKE=0x803C64D0=1
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x18
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x18,0x803C64B8=0x18
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x17
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x17,0x803C64B8=0x17
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x2b
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x2b,0x803C64B8=0x2b
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x803C64C0=0x2e
// ppcdiff-run: PPC_ARGS=a2=0x223 PPC_POKE=0x803C64C0=0x2e,0x803C64B8=0x2e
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
// gptr=lbl_80404EDC
extern GP(Hud) lbl_80404EDC;            // front-end state
extern GP(Globals) lbl_80404F64;        // game globals
extern GP(Player) lbl_80405788;         // music player
extern Selection lbl_803C64B4;
extern GP(const char) lbl_8039117C[][4];   // movies of screens 3..
extern GP(const char) lbl_803911FC[][4];   // movies of screens 0xb..
extern Option lbl_80390F8C[], lbl_80391094[], lbl_803910CC[];
extern LevelInfo lbl_80399440[];
char* fn_8003DB30(char*);               // current item widget
int fn_8003DB9C(char*, char*);          // item index
void fn_800680E4(Globals*, int, int);   // switch the level
void fn_80070A80(Globals*);
void fn_8004A4E4(char*);
int fn_801C09A4(const char*, int, float, float);   // play a sound
void fn_802602B8(Player*, float);
int fn_802605D0(Player*, float);
void fn_80260538(Player*);
void fn_8025DC20(Player*, const char*, int, float, float);
}

// Menu input event: id is the activated command; changes the screen (+0xac), plays feedback and
// starts a mode change (fn_800680E4).
extern "C" void fn_80041AE8(Screen* s, int id) {
    char* cur = fn_8003DB30(LIST(s));
    switch (id) {
    case 0x110:
        lbl_80404EDC->screen = 0;
        lbl_803C64B4.level = lbl_803C64B4.next;
        lbl_80404F64->mode->type = 7;
        fn_800680E4(lbl_80404F64, lbl_803C64B4.level, 0);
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
            lbl_80404EDC->screen = 0;
            lbl_80404EDC->fe8 = 1;
            lbl_80404F64->newGame = 1;
            fn_80070A80(lbl_80404F64);
        } else if (lbl_803C64B4.next >= 0x18 && lbl_803C64B4.next <= 0x2a) {
            s->Click();
            lbl_803C64B4.level = lbl_803C64B4.next;
            lbl_80404EDC->screen = 7;
            lbl_80404F64->game->Open();
        } else {
            lbl_80404EDC->screen = 0;
            lbl_803C64B4.level = lbl_803C64B4.next;
            lbl_80404F64->mode->type = 7;
            fn_800680E4(lbl_80404F64, lbl_803C64B4.level, 0);
        }
        if (!(lbl_803C64B4.level >= 0x18 && lbl_803C64B4.level <= 0x2a)) s->Click();
        break;
    case 0x15d:
        s->Click();
        if (lbl_803C64B4.extra == 0x2a) {
            lbl_80404EDC->fc0 = -1;
            lbl_80404EDC->fc4 = 1;
            lbl_80404EDC->fc8 = 0;
            lbl_803C64B4.level = 0x2a;
            lbl_80404F64->mode->type = 7;
            fn_800680E4(lbl_80404F64, lbl_803C64B4.level, 0);
        } else {
            lbl_80404EDC->fc8 = 1;
            int boss = (lbl_80399440[lbl_803C64B4.extra].flags >> 6) & 1;
            if (boss) {
                lbl_80404EDC->screen = 1;
                lbl_80404F64->game->Open();
            } else {
                lbl_80404EDC->backdrop->Stop();
                lbl_80404EDC->screen = 0;
                lbl_80404F64->mode->type = 7;
                fn_800680E4(lbl_80404F64, lbl_803C64B4.extra, 0);
            }
        }
        break;
    case 0x101:
        lbl_80404EDC->screen = 0;
        lbl_80404EDC->fe8 = 1;
        lbl_80404F64->newGame = 0;
        fn_80070A80(lbl_80404F64);
        s->Click();
        break;
    case 0x12d:
        s->Click();
        lbl_80404EDC->screen = 1;
        lbl_80404F64->game->Open();
        break;
    case 0x152:
        s->Click();
        lbl_80404F64->quit = 1;
        break;
    case 0x10d:
        s->Click();
        lbl_80404EDC->fec = 1;
        fn_8004A4E4(lbl_80404F64->save + 0x31ca4);
        fn_801C09A4("menu_entry", 0, 1.0f, 0.0f);
        break;
    case 0x225:
        lbl_80404EDC->screen = 0;
        s->Say("E3_Spot");
        break;
    case 0x122:
        lbl_80404EDC->screen = 2;
        s->Say("SBSP_HomeVideo");
        break;
    case 0x124:
        lbl_80404EDC->screen = 2;
        s->Say("FOP_GCN");
        break;
    case 0x125:
        lbl_80404EDC->screen = 2;
        s->Say("Jimmy_GBA");
        break;
    case 0x126:
        lbl_80404EDC->screen = 2;
        s->Say("SBSP_GCN");
        break;
    case 0x123:
        lbl_80404EDC->screen = 2;
        s->Say("Avatar_Trailer");
        break;
    case 0x135:
        s->Say("Tak2GCcredits");
        break;
    case 0x130:
        lbl_80404EDC->screen = 2;
        s->Say("Tak2Intro");
        break;
    case 0x151:
        lbl_80404EDC->screen = 1;
        s->Say("SonyMagDemo");
        break;
    case 0x174:
        s->Click();
        lbl_80404EDC->screen++;
        lbl_80404F64->game->Open();
        break;
    case 0x170:
        s->Click();
        lbl_80404EDC->screen = 2;
        lbl_80404F64->game->Open();
        break;
    case 0x171:
        s->Click();
        lbl_80404EDC->screen = 3;
        lbl_80404F64->game->Open();
        break;
    case 0x172:
        s->Click();
        lbl_80404EDC->screen = 0xb;
        lbl_80404F64->game->Open();
        break;
    case 0x173:
        s->Click();
        lbl_80404EDC->screen = 0xd;
        lbl_80404F64->game->Open();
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
        s->Say(lbl_8039117C[lbl_80404EDC->screen - 3][fn_8003DB9C(LIST(s), cur)]);
        break;
    case 0x176:
        s->Say(lbl_803911FC[lbl_80404EDC->screen - 0xb][fn_8003DB9C(LIST(s), cur)]);
        break;
    case 0x177:
        if (lbl_803C64B4.item[0] == -1) {
            fn_801C09A4("menu_error", 0, 1.0f, 2.0f);
        } else {
            fn_802602B8(lbl_80405788, 1.0f);
            lbl_80405788->f7c = 0;
            lbl_80405788->f88 = 3;
            fn_802605D0(lbl_80405788, lbl_80404EDC->volume);
            fn_80260538(lbl_80405788);
            fn_8025DC20(lbl_80405788, lbl_80390F8C[lbl_803C64B4.item[0]].sound, 1, 4.0f, 0.0f);
        }
        break;
    case 0x178:
        if (lbl_803C64B4.item[1] == -1) fn_801C09A4("menu_error", 0, 1.0f, 2.0f);
        else fn_801C09A4(lbl_80391094[lbl_803C64B4.item[1]].sound, 0, 1.0f, 0.0f);
        break;
    case 0x179:
        if (lbl_803C64B4.item[2] == -1) fn_801C09A4("menu_error", 0, 1.0f, 2.0f);
        else fn_801C09A4(lbl_803910CC[lbl_803C64B4.item[2]].sound, 0, 1.0f, 0.0f);
        break;
    case 0x17a:
        break;
    case 0x15b:
        lbl_80404EDC->screen = 0;
        lbl_80404EDC->backdrop->Stop();
        lbl_80404EDC->ff0 = 0;
        lbl_80404F64->mode->type = 7;
        fn_800680E4(lbl_80404F64, lbl_803C64B4.extra, 0);
        break;
    case 0x15c:
        lbl_80404EDC->screen = 0;
        lbl_80404EDC->backdrop->Stop();
        lbl_80404EDC->ff0 = 1;
        lbl_80404F64->mode->type = 7;
        fn_800680E4(lbl_80404F64, lbl_803C64B4.extra, 0);
        break;
    }
}
