#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0x101 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x102 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x103 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x104 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x105 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x106 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x107 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x108 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x10d PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x110 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x111 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x112 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x113 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x114 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x115 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x116 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x128 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x129 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x152 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x169 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x16a PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x16c PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x16d PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x16e PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x17c PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x17d PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x17e PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x181 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0x100 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x101 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x102 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x103 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x104 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x105 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x106 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x107 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x108 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x10d PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x110 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x111 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x112 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x113 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x114 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x115 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x116 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x127 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x128 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x129 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x12a PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x152 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x169 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x16a PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x16b PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x16c PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x16d PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x16e PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x17c PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x17d PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x17e PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x181 PPC_POKE=0x80404EDC=0x92300000,0x923000f0=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0x999
// ppcdiff-run: PPC_CMPVALS=1
#include "game/widget.h"
struct Pad;
struct Pads {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual Pad* Get(int);   // +0x58
};
// Dinky game state, vptr at +0xc4.
struct Dinky {
    char p0[0x84]; S32 challenge; char p88[0xc4 - 0x88];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void Exit(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void Reset();
};
struct Player { char p0[0xa0]; GP(char) weapon; char pa4[0x114 - 0xa4]; F32 f114; char p118[0x6538 - 0x118]; F32 f6538; };
struct LevelInfo { S32 w0; S32 level; S32 w8, wc; U32 players; };
struct Globals {
    char p0[0x3a0]; GP(LevelInfo) info; char p3a4[0x3dc - 0x3a4];
    GP(Player) players[2]; U32 count;
    char p3e8[0x3888 - 0x3e8]; S32 f3888;
    Player* Get(unsigned i) { return i < count ? players[i] : 0; }
};
struct Save {
    char p0[0xac]; S32 fac; char pb0[0xc0 - 0xb0]; S32 owner; char pc4[0xcc - 0xc4]; S32 fcc; char pd0[0xdc - 0xd0];
    GP(Dinky) dinky; S32 fe0, fe4, fe8, fec, split; char pf4[0x138 - 0xf4]; S32 f138; char p13c[0x15c - 0x13c];
    char flags[0x54a4 - 0x15c]; GP(char) f54a4;
};
struct Music { char p0[0xcc]; char player[4]; };
struct LevelRow { U32 flags; char p4[0x34 - 4]; };
struct LevelTable { char p0[0x20]; LevelRow rows[1]; };
struct PauseMenu : Widget {
    char p19c[0x118b0 - 0x19c];
    char menu[0x1c558 - 0x118b0];
    char box[0x31ca4 - 0x1c558];
    char f31ca4[0x4be8c - 0x31ca4];
    char f4be8c[0x61f28 - 0x4be8c];
    char card[0x6cf1c - 0x61f28];
    S32 paused; S32 f20, f24;
    S32 sub;                             // a confirmation/submenu is up
    S32 answered;
};
extern "C" {
extern GP(Globals) lbl_80404F64;
extern GP(Save) lbl_80404EDC;               // save data
extern GP(Pads) lbl_804055C4;
extern GP(Music) lbl_80405788;
extern S32 lbl_80404E84;
extern char lbl_803D5340[];
extern LevelTable lbl_80399440;
void fn_8005CBE4(void);                  // this handler, as a menu callback
void fn_802CDD90(void*, float, int);     // close menu
void fn_802CDA1C(void*, float, int);     // open menu
int fn_802CE0CC(void*);                  // menu busy
void fn_802CF0E8(void*, int);            // select item
void fn_800680E4(void*, int, int);
void fn_80070A80(Globals*);
void fn_80070AF0(Globals*);
void fn_80070C48(Globals*);
void fn_80070CB4(Globals*);
int fn_801C09A4(const char*, float, int, float);   // play sound
void fn_801CA8D4(void*, int, void*, void*);
void fn_801CA6EC(void*, int, void*, void*, void*);
void fn_801115B8(Player*);
void fn_8006CBE0(void*, int);
void fn_80115A54(Player*, float);
void fn_800682D0(void*, int, int, int);
void fn_801AB17C(Pad*);
void fn_80055000(void*, const char*, int);
void fn_802602B8(void*, float);
void fn_80260484(void*);
void fn_8004A4E4(char*);
void fn_8004C9D4(char*);
void fn_8006871C(Globals*, int);
void fn_80239D48(char*);
void fn_80071874(char*);
Globals* fn_80066874(void);
void fn_800675BC(Globals*, int, int, int, int, int);
}
#define RESUME() { \
    fn_800682D0(lbl_80404F64, 0, 0, 1); \
    for (i = 0; i < lbl_80404F64->info->players; i++) fn_801AB17C(lbl_804055C4->Get(i)); }

// Pause menu item handler for menu o: continue, quit/restart/end-game confirmations and their
// answers, options, controls, potions, the boss fight and Dinky game restarts.
extern "C" void fn_8005CC24(PauseMenu* o, int id)
{
    Player* p;
    unsigned i;
    switch (id) {
    case 0x128:
        fn_802CDD90(o->box, 0.2f, 0);
        lbl_80404EDC->f138 = 2;
        fn_800680E4(lbl_80404F64, -1, 0);
        break;
    case 0x16a:
        lbl_80404E84 = 1;
        fn_802CDD90(o->box, 0.2f, 0);
        lbl_80404EDC->f138 = 2;
        fn_800680E4(lbl_80404F64, -1, 0);
        break;
    case 0x129:
        fn_802CDD90(o->box, 0.2f, 0);
        lbl_80404EDC->fac = 0;
        lbl_80404EDC->fe8 = 1;
        lbl_80404F64->f3888 = 1;
        fn_80070A80(lbl_80404F64);
        break;
    case 0x17e:
        o->sub = 1;
        fn_802CDD90(o->menu, 0.2f, 0);
        o->Confirm("Restart Game?", "Restart Game", "Cancel", 0x16b, 0x106, fn_8005CBE4, o);
        fn_802CF0E8(o->box, 0x106);
        fn_801C09A4("menu_entry", 1.0f, 0, 0.0f);
        break;
    case 0x16b: {
        fn_801CA8D4(lbl_803D5340, 0xa014e, 0, o);
        lbl_80404EDC->owner = -1;
        o->paused = 0;
        p = lbl_80404F64->Get(0);
        fn_801115B8(p);
        fn_8006CBE0(lbl_80404F64, 0);
        fn_80115A54(p, 1.0f);
        if (lbl_80404EDC->split) {
            Player* p2 = lbl_80404F64->Get(1);
            fn_801115B8(p2);
            fn_8006CBE0(lbl_80404F64, 1);
            fn_80115A54(p2, 1.0f);
        }
        o->Close();
        lbl_80404EDC->fcc = 0;
        fn_802CDD90(o->menu, 0.2f, 0);
        o->sub = 0;
        RESUME();
        break;
    }
    case 0x16c:
        fn_802CDD90(o->box, 0.2f, 0);
        lbl_80404EDC->fcc = 0;
        fn_80070AF0(lbl_80404F64);
        break;
    case 0x16e:
    case 0x17d:
        fn_802CDD90(o->box, 0.2f, 0);
        o->sub = 0;
        o->answered = 1;
        break;
    case 0x16d:
        fn_802CDD90(o->box, 0.2f, 0);
        lbl_80404EDC->dinky->Reset();
        lbl_80404EDC->dinky->Exit();
        break;
    case 0x17c:
        fn_802CDD90(o->box, 0.2f, 0);
        if (lbl_80404EDC->dinky->challenge)
            o->Ask("Restart the Temple", "Do you want to restart the temple?  All current Dinky Game settings will be lost.", "Restart Temple", "Return to Challenge", 0x181, 0x17d, fn_8005CBE4, (int)PORT_ADDR(o), 0);
        else
            o->Ask("Restart the Temple", "Do you want to restart the temple?  All current Dinky Game settings will be lost.", "Restart Temple", "Return to Free Mode", 0x181, 0x17d, fn_8005CBE4, (int)PORT_ADDR(o), 0);
        break;
    case 0x181:
        fn_802CDD90(o->box, 0.2f, 0);
        o->sub = 0;
        fn_801CA6EC(lbl_803D5340, 0x8015c, 0, 0, 0);
        break;
    case 0x100:
        fn_802CDD90(o->menu, 0.2f, 0);
        o->sub = 0;
        lbl_80404EDC->owner = -1;
        RESUME();
        break;
    case 0x127:
        fn_802CDD90(o->card, 0.2f, 0);
        o->sub = 0;
        RESUME();
        break;
    case 0x110:
        o->sub = 1;
        fn_802CDD90(o->menu, 0.2f, 0);
        o->Confirm("Quit?", "Yes", "No", 0x111, 0x106, fn_8005CBE4, o);
        fn_802CF0E8(o->box, 0x106);
        fn_801C09A4("menu_entry", 1.0f, 0, 0.0f);
        break;
    case 0x112:
        fn_802CDD90(o->menu, 0.2f, 0);
        o->sub = 1;
        o->Confirm("Restart Level?", "Yes", "No", 0x113, 0x114, fn_8005CBE4, o);
        fn_802CF0E8(o->box, 0x114);
        fn_801C09A4("menu_entry", 1.0f, 0, 0.0f);
        break;
    case 0x104:
        fn_802CDD90(o->menu, 0.2f, 0);
        o->sub = 1;
        if ((lbl_80399440.rows[lbl_80404F64->info->level].flags & 0x80) && lbl_80404F64->info->level != 0x2a &&
            lbl_80404EDC->dinky->challenge && !lbl_80404EDC->split)
            o->Confirm("Quit the Challenge?", "Yes", "No", 0x102, 0x106, fn_8005CBE4, o);
        else
            o->Confirm("Quit?", "Yes", "No", 0x102, 0x106, fn_8005CBE4, o);
        fn_802CF0E8(o->box, 0x106);
        fn_801C09A4("menu_entry", 1.0f, 0, 0.0f);
        break;
    case 0x101:
        fn_802CDD90(o->menu, 0.2f, 0);
        o->sub = 1;
        o->Confirm("End Game?", "Yes", "No", 0x102, 0x103, fn_8005CBE4, o);
        fn_802CF0E8(o->box, 0x103);
        break;
    case 0x152:
        o->sub = 0;
        o->paused = 0;
        lbl_80404EDC->fac = 0;
        fn_80055000(lbl_80404EDC->flags, "bossFightRunning", 0);
        fn_80070AF0(lbl_80404F64);
        fn_802602B8(lbl_80405788->player, 0.0f);
        fn_80260484(lbl_80405788->player);
        o->Close();
        break;
    case 0x103:
    case 0x106:
    case 0x114:
    case (int)0x80000002:
        if (!fn_802CE0CC(o->menu)) {
            fn_802CDA1C(o->menu, 0.75f, 0);
            o->Close();
            o->sub = 1;
        }
        break;
    case 0x102:
        o->sub = 0;
        o->paused = 0;
        lbl_80404EDC->fac = 0;
        lbl_80404EDC->owner = -1;
        fn_80055000(lbl_80404EDC->flags, "bossFightRunning", 0);
        fn_80070AF0(lbl_80404F64);
        fn_802602B8(lbl_80405788->player, 0.0f);
        fn_80260484(lbl_80405788->player);
        o->Close();
        break;
    case 0x111:
        o->paused = 0;
        if (o->sub) o->sub = 0;
        fn_80070AF0(lbl_80404F64);
        o->Close();
        break;
    case 0x105:
        o->paused = 0;
        o->sub = 0;
        lbl_80404EDC->fac = 0;
        fn_80070C48(lbl_80404F64);
        o->Close();
        break;
    case 0x108:
        o->sub = 1;
        fn_802CDD90(o->menu, 0.2f, 0);
        fn_80070CB4(lbl_80404F64);
        break;
    case 0x107:
        o->sub = 1;
        fn_802CDD90(o->menu, 0.2f, 0);
        break;
    case 0x10d:
        o->sub = 1;
        fn_802CDD90(o->menu, 0.2f, 0);
        lbl_80404EDC->fec = 0;
        fn_8004A4E4(o->f31ca4);
        fn_801C09A4("menu_entry", 1.0f, 0, 0.0f);
        break;
    case 0x116:
        o->sub = 1;
        fn_802CDD90(o->menu, 0.2f, 0);
        fn_8004C9D4(o->f4be8c);
        fn_801C09A4("menu_entry", 1.0f, 0, 0.0f);
        break;
    case 0x169:
        fn_802CDD90(o->menu, 0.2f, 0);
        fn_8006871C(lbl_80404F64, 1);
        break;
    case 0x115:
        fn_802CDD90(o->menu, 0.2f, 0);
        o->sub = 1;
        o->Confirm("Restart Boss Fight?", "Yes", "No", 0x12a, 0x114, fn_8005CBE4, o);
        fn_802CF0E8(o->box, 0x114);
        break;
    case 0x12a: {
        o->paused = 0;
        fn_801CA6EC(lbl_803D5340, 0xffff008c, 0, o, 0);
        p = lbl_80404F64->Get(0);
        p->f6538 = 1.0f;
        fn_80239D48(p->weapon);
        fn_802CDD90(o->menu, 0.2f, 0);
        o->Close();
        o->sub = 0;
        RESUME();
        break;
    }
    case 0x113:
        if (lbl_80404F64->info->level == 2 || lbl_80404F64->info->level == 8 || lbl_80404F64->info->level == 0x15) {
            fn_801CA6EC(lbl_803D5340, 0xffff008c, 0, o, 0);
            o->paused = 0;
            p = lbl_80404F64->Get(0);
            fn_801115B8(p);
            fn_8006CBE0(lbl_80404F64, 0);
            fn_80071874(lbl_80404EDC->f54a4);
            p->f114 = 0.0f;
            fn_80115A54(p, 1.0f);
            o->Close();
            fn_802CDD90(o->menu, 0.2f, 0);
            o->sub = 0;
            RESUME();
        } else {
            o->sub = 0;
            Globals* w = fn_80066874();
            fn_800675BC(w, 3, 0, 0, 0, 0);
            o->Close();
            fn_800680E4(w, w->info->level, -1);
        }
        break;
    }
}
