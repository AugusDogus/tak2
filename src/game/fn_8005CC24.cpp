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
#define F(T, p, off) PORT_F(T, p, off)
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void Clear(int); };
// Dinky game state (+0xdc of the save data), vptr at +0xc4.
struct Dinky { char pad[0xc4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void Exit(); virtual void w4(); virtual void w5(); virtual void w6(); virtual void w7(); virtual void w8(); virtual void w9(); virtual void Reset(); };
extern "C" {
extern char* const lbl_80404F64;
extern GP(char) lbl_80404EDC;               // save data
extern GP(Pads) lbl_804055C4;
extern GP(char) lbl_80405788;               // music
extern S32 lbl_80404E84;
extern char lbl_803D5340[];
extern char lbl_80399440[];              // level table (0x34-byte entries from +0x20)
extern char lbl_80350838[];              // "Restart Game?"
extern char lbl_80350848[];              // "Restart Game"
extern char lbl_8034CC24[];              // "Cancel"
extern char lbl_80350858[];              // "Restart the Temple"
extern char lbl_8035086C[];              // "Do you want to restart the temple? ..."
extern char lbl_803508C0[];              // "Restart Temple"
extern char lbl_803508D0[];              // "Return to Challenge"
extern char lbl_803508E4[];              // "Return to Free Mode"
extern char lbl_803508F8[];              // "Quit?"
extern char lbl_8034D118[];              // "Yes"
extern char lbl_8034D11C[];              // "No"
extern char lbl_80350900[];              // "Restart Level?"
extern char lbl_80350910[];              // "Quit the Challenge?"
extern char lbl_80350924[];              // "End Game?"
extern char lbl_80350930[];              // "bossFightRunning"
extern char lbl_80350944[];              // "Restart Boss Fight?"
extern char lbl_8034C660[];              // "menu_entry"
void fn_8005CBE4(void);                  // this handler, as a menu callback
void fn_802CDD90(char*, int, float);     // close menu
void fn_802CDA1C(char*, int, float);     // open menu
int fn_802CE0CC(char*);                  // menu busy
void fn_802CF0E8(char*, int);            // select item
void fn_800680E4(char*, int, int);
void fn_80070A80(char*);
void fn_80070AF0(char*);
void fn_80070C48(char*);
void fn_80070CB4(char*);
void fn_801C09A4(char*, int, float, float);   // play sound
void fn_801CA8D4(char*, int, int, char*);
void fn_801CA6EC(char*, int, int, char*, int);
void fn_801115B8(char*);
void fn_8006CBE0(char*, int);
void fn_80115A54(char*, float);
void fn_800682D0(char*, int, int, int);
void fn_801AB17C(void);
void fn_80055000(char*, char*, int);
void fn_802602B8(char*, float);
void fn_80260484(char*);
void fn_8004A4E4(char*);
void fn_8004C9D4(char*);
void fn_8006871C(char*, int);
void fn_80239D48(char*);
void fn_80071874(int);
char* fn_80066874(void);
void fn_800675BC(char*, int, int, int, int, int);
}
#define MENU (o + 0x118b0)
#define OPT (o + 0x1c558)
#define SUB F(S32, o, 0x6cf28)                   // a confirmation/submenu is up
#define PAUSED F(S32, o, 0x6cf1c)
#define G ((Globals*)lbl_80404F64)
static inline unsigned LevelFlags(char* lv) { return F(U32, lbl_80399440 + 0x20, F(S32, lv, 4) * 0x34); }
static inline void Resume(char* o)
{
    fn_800682D0(lbl_80404F64, 0, 0, 1);
    for (unsigned i = 0; i < F(U32, F(GP(char), lbl_80404F64, 0x3a0), 0x10); i++) {
        lbl_804055C4->Clear(i);
        fn_801AB17C();
    }
}
static inline void Ask(char* o, char* title, int yesId, int noId)
{
    ((Widget*)o)->Confirm(title, lbl_8034D118, lbl_8034D11C, yesId, noId, fn_8005CBE4, o);
}
static inline void Click() { fn_801C09A4(lbl_8034C660, 0, 1.0f, 0.0f); }
static inline void StopBossFight(char* o)
{
    fn_80055000(lbl_80404EDC + 0x15c, lbl_80350930, 0);
    fn_80070AF0(lbl_80404F64);
    fn_802602B8(lbl_80405788 + 0xcc, 0.0f);
    fn_80260484(lbl_80405788 + 0xcc);
}

// Pause menu item handler for menu o: continue, quit/restart/end-game confirmations and their
// answers, options, controls, potions, the boss fight and Dinky game restarts.
extern "C" void fn_8005CC24(char* o, int id)
{
    switch (id) {
    case 0x128:
    case 0x16a:
        if (id == 0x16a) lbl_80404E84 = 1;
        fn_802CDD90(OPT, 0, 0.2f);
        F(S32, lbl_80404EDC, 0x138) = 2;
        fn_800680E4(lbl_80404F64, -1, 0);
        break;
    case 0x129:
        fn_802CDD90(OPT, 0, 0.2f);
        F(S32, lbl_80404EDC, 0xac) = 0;
        F(S32, lbl_80404EDC, 0xe8) = 1;
        F(S32, lbl_80404F64, 0x3888) = 1;
        fn_80070A80(lbl_80404F64);
        break;
    case 0x17e:
        SUB = 1;
        fn_802CDD90(MENU, 0, 0.2f);
        ((Widget*)o)->Confirm(lbl_80350838, lbl_80350848, lbl_8034CC24, 0x16b, 0x106, fn_8005CBE4, o);
        fn_802CF0E8(OPT, 0x106);
        Click();
        break;
    case 0x16b: {
        fn_801CA8D4(lbl_803D5340, 0xa014e, 0, o);
        F(S32, lbl_80404EDC, 0xc0) = -1;
        PAUSED = 0;
        char* p = G->Get(0);
        fn_801115B8(p);
        fn_8006CBE0(lbl_80404F64, 0);
        fn_80115A54(p, 1.0f);
        if (F(S32, lbl_80404EDC, 0xf0)) {
            char* p2 = F(U32, lbl_80404F64, 0x3e4) > 1 ? F(GP(char), lbl_80404F64, 0x3e0) : 0;
            fn_801115B8(p2);
            fn_8006CBE0(lbl_80404F64, 1);
            fn_80115A54(p2, 1.0f);
        }
        ((Widget*)o)->Close();
        F(S32, lbl_80404EDC, 0xcc) = 0;
        fn_802CDD90(MENU, 0, 0.2f);
        SUB = 0;
        Resume(o);
        break;
    }
    case 0x16c:
        fn_802CDD90(OPT, 0, 0.2f);
        F(S32, lbl_80404EDC, 0xcc) = 0;
        fn_80070AF0(lbl_80404F64);
        break;
    case 0x16e:
    case 0x17d:
        fn_802CDD90(OPT, 0, 0.2f);
        SUB = 0;
        F(S32, o, 0x6cf2c) = 1;
        break;
    case 0x16d:
        fn_802CDD90(OPT, 0, 0.2f);
        F(GP(Dinky), lbl_80404EDC, 0xdc)->Reset();
        F(GP(Dinky), lbl_80404EDC, 0xdc)->Exit();
        break;
    case 0x17c:
        fn_802CDD90(OPT, 0, 0.2f);
        if (F(S32, F(GP(char), lbl_80404EDC, 0xdc), 0x84))
            ((Widget*)o)->Ask(lbl_80350858, lbl_8035086C, lbl_803508C0, lbl_803508D0, 0x181, 0x17d, fn_8005CBE4, (int)PORT_ADDR(o), 0);
        else
            ((Widget*)o)->Ask(lbl_80350858, lbl_8035086C, lbl_803508C0, lbl_803508E4, 0x181, 0x17d, fn_8005CBE4, (int)PORT_ADDR(o), 0);
        break;
    case 0x181:
        fn_802CDD90(OPT, 0, 0.2f);
        SUB = 0;
        fn_801CA6EC(lbl_803D5340, 0x8015c, 0, 0, 0);
        break;
    case 0x100:
        fn_802CDD90(MENU, 0, 0.2f);
        SUB = 0;
        F(S32, lbl_80404EDC, 0xc0) = -1;
        Resume(o);
        break;
    case 0x127:
        fn_802CDD90(o + 0x61f28, 0, 0.2f);
        SUB = 0;
        Resume(o);
        break;
    case 0x110:
        SUB = 1;
        fn_802CDD90(MENU, 0, 0.2f);
        Ask(o, lbl_803508F8, 0x111, 0x106);
        fn_802CF0E8(OPT, 0x106);
        Click();
        break;
    case 0x112:
        fn_802CDD90(MENU, 0, 0.2f);
        SUB = 1;
        Ask(o, lbl_80350900, 0x113, 0x114);
        fn_802CF0E8(OPT, 0x114);
        Click();
        break;
    case 0x104: {
        fn_802CDD90(MENU, 0, 0.2f);
        SUB = 1;
        char* lv = F(GP(char), lbl_80404F64, 0x3a0);
        if ((LevelFlags(lv) & 0x80) && F(S32, lv, 4) != 0x2a && F(S32, F(GP(char), lbl_80404EDC, 0xdc), 0x84) &&
            !F(S32, lbl_80404EDC, 0xf0))
            Ask(o, lbl_80350910, 0x102, 0x106);
        else
            Ask(o, lbl_803508F8, 0x102, 0x106);
        fn_802CF0E8(OPT, 0x106);
        Click();
        break;
    }
    case 0x101:
        fn_802CDD90(MENU, 0, 0.2f);
        SUB = 1;
        Ask(o, lbl_80350924, 0x102, 0x103);
        fn_802CF0E8(OPT, 0x103);
        break;
    case 0x152:
        PAUSED = 0;
        SUB = 0;
        F(S32, lbl_80404EDC, 0xac) = 0;
        StopBossFight(o);
        ((Widget*)o)->Close();
        break;
    case 0x103:
    case 0x106:
    case 0x114:
    case (int)0x80000002:
        if (!fn_802CE0CC(MENU)) {
            fn_802CDA1C(MENU, 0, 0.75f);
            ((Widget*)o)->Close();
            SUB = 1;
        }
        break;
    case 0x102:
        PAUSED = 0;
        SUB = 0;
        F(S32, lbl_80404EDC, 0xac) = 0;
        F(S32, lbl_80404EDC, 0xc0) = -1;
        StopBossFight(o);
        ((Widget*)o)->Close();
        break;
    case 0x111:
        PAUSED = 0;
        if (SUB) SUB = 0;
        fn_80070AF0(lbl_80404F64);
        ((Widget*)o)->Close();
        break;
    case 0x105:
        SUB = 0;
        PAUSED = 0;
        F(S32, lbl_80404EDC, 0xac) = 0;
        fn_80070C48(lbl_80404F64);
        ((Widget*)o)->Close();
        break;
    case 0x108:
        SUB = 1;
        fn_802CDD90(MENU, 0, 0.2f);
        fn_80070CB4(lbl_80404F64);
        break;
    case 0x107:
        fn_802CDD90(MENU, 0, 0.2f);
        SUB = 1;
        break;
    case 0x10d:
        SUB = 1;
        fn_802CDD90(MENU, 0, 0.2f);
        F(S32, lbl_80404EDC, 0xec) = 0;
        fn_8004A4E4(o + 0x31ca4);
        Click();
        break;
    case 0x116:
        SUB = 1;
        fn_802CDD90(MENU, 0, 0.2f);
        fn_8004C9D4(o + 0x4be8c);
        Click();
        break;
    case 0x169:
        fn_802CDD90(MENU, 0, 0.2f);
        fn_8006871C(lbl_80404F64, 1);
        break;
    case 0x115:
        fn_802CDD90(MENU, 0, 0.2f);
        SUB = 1;
        Ask(o, lbl_80350944, 0x12a, 0x114);
        fn_802CF0E8(OPT, 0x114);
        break;
    case 0x12a: {
        PAUSED = 0;
        fn_801CA6EC(lbl_803D5340, 0xffff008c, 0, o, 0);
        char* p = G->Get(0);
        F(F32, p, 0x6538) = 1.0f;
        fn_80239D48(F(GP(char), p, 0xa0));
        fn_802CDD90(MENU, 0, 0.2f);
        ((Widget*)o)->Close();
        SUB = 0;
        Resume(o);
        break;
    }
    case 0x113: {
        int t = F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4);
        if (t == 2 || t == 8 || t == 0x15) {
            fn_801CA6EC(lbl_803D5340, 0xffff008c, 0, o, 0);
            PAUSED = 0;
            char* p = G->Get(0);
            fn_801115B8(p);
            fn_8006CBE0(lbl_80404F64, 0);
            fn_80071874(F(S32, lbl_80404EDC, 0x54a4));
            F(F32, p, 0x114) = 0.0f;
            fn_80115A54(p, 1.0f);
            ((Widget*)o)->Close();
            fn_802CDD90(MENU, 0, 0.2f);
            SUB = 0;
            Resume(o);
        } else {
            SUB = 0;
            char* w = fn_80066874();
            fn_800675BC(w, 3, 0, 0, 0, 0);
            ((Widget*)o)->Close();
            fn_800680E4(w, F(S32, F(GP(char), w, 0x3a0), 4), -1);
        }
        break;
    }
    }
}
