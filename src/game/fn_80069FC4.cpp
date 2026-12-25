#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_8040596C;
extern GP(char) lbl_8040594C;
extern GP(char) lbl_80405950;
extern GP(char) lbl_80405954;
extern GP(char) lbl_80405948;
extern GP(char) lbl_804060DC;
extern S32 lbl_803D53F4[];
char* fn_802F6A88(void*);
void fn_802F6E3C(char*, float, float, float, int);
void fn_802F6E98(char*, int);
void fn_802F6EB4(char*, char*, float);
void fn_802EC59C(char*, char*);
void fn_802EC5F4(char*, int, int);
void fn_802F583C(char*, char*);
char* fn_80067FA8(void*, char*);
char* fn_80068070(void*, char*, const char*);
char* fn_80068908(void*);
char* fn_80190CB4(char*, const char*);
int fn_80190C20(const char*, const char*);
void fn_8028C864(const char*);
void fn_80273AA0(char*, int, int);
void fn_8028D3B8(void (*)());
void fn_801832AC();
void fn_802F55DC(float, float, float, float);
int fn_801B8BE8(char*);
void fn_802F2118(char*, const char*);
void fn_802F2170(char*, char*, int, int);
void fn_8006A448(void*);
void fn_8006A560(void*);
char* fn_802E7ECC(void*);
void fn_802E8038(char*);
int fn_802E81AC(char*, void*, const char*);
char* fn_802EBEB8(void*);
void fn_802EC010(char*);
char* fn_802EE4C4(void*);
void fn_802EE720(char*);
char* fn_802DC628(void*);
char* fn_802FB98C(void*);
void fn_8006DB70(int);
}
struct WorldDef { S32 id; GP(char) name; char pad8[0x1c - 8]; S32 music; U32 flags; char pad24[0x34 - 0x24]; };
extern "C" WorldDef lbl_80399440[];
struct View { char pad[0x10]; F32 nearz; F32 farz; F32 fov; };
extern "C" View lbl_803A9380;
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg lbl_803D53E4;
struct LevelInfo { S32 pad0; S32 world; char pad8[8]; U32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x1ae0 - 0x3a4]; char flare[0x1b58 - 0x1ae0]; char flares[0x1bac - 0x1b58]; char fx[0x1be8 - 0x1bac]; S32 shadow; S32 sqarshad; };
// Level start-up: snow (snow worlds), flares, the world's particle sets, projection, flare object,
// level objects, shadows and the global managers. Literals are mostly game-wide merged strings.
extern "C" int fn_80069FC4(Game* g)
{
    char buf[0x100];
    lbl_8040596C = 0;
    int w = g->info->world;
    int snow = (lbl_80399440[w].flags >> 10) & 1;
    switch (w) {
    case 0x19:
    case 0x1a:
    case 0x1b:
        snow = 1;
    }
    if (snow) {
        lbl_8040596C = fn_802F6A88(::operator new(0x2c));
        fn_802F6E3C(lbl_8040596C, 0.025f, 0.07f, 8.0f, 2);
        fn_802F6E98(lbl_8040596C, 30);
        char* s = lbl_8040596C;
        F(float, s, 0x24) = 40.0f;
        fn_802F6EB4(s, "miscobj\\snowtrak.dbl", 1.0f);
    }
    fn_802EC59C(g->flares, "Flares\\flares.dbl");
    fn_80067FA8(g, buf);
    fn_80190CB4(buf, fn_80068908(g));
    fn_802EC5F4(g->flares, lbl_803D53F4[0], 0);
    fn_802F583C(g->fx, g->flares);
    char* name = lbl_80399440[g->info->world].name;
    if (fn_80190C20(name, "none")) {
        char path[0x40];
        __builtin_strcpy(path, "particles\\");
        fn_80190CB4(path, name);
        fn_80190CB4(path, "Particles");
        fn_80190CB4(path, ".dbl");
        fn_8028C864(path);
        switch (g->info->world) {
        case 0x1e:
        case 0x20:
        case 0x21:
        case 0x29:
            fn_8028C864("particles\\Tak2DinkyGame.dbl");
            break;
        case 0x1d:
            fn_8028C864("particles\\D_MummyParticles.dbl");
            break;
        case 0x2a:
            fn_8028C864("particles\\Tak2DinkyTempParticles.dbl");
            break;
        case 0x26:
            fn_8028C864("particles\\St1RR1Particles.dbl");
            break;
        case 0x27:
            fn_8028C864("particles\\St1RR2Particles.dbl");
            break;
        case 0x17:
            fn_8028C864("particles\\Tak2FFFFightParticles.dbl");
        case 0x24:
            fn_8028C864("particles\\Tak2Nights.dbl");
            break;
        case 5:
            fn_80273AA0("worlds\\d_phnx\\meters.dbl", 0, 0);
        case 0:
        case 3:
        case 9:
        case 0xc:
        case 0x13:
        case 0x16:
            fn_8028C864("particles\\Tak2Nights.dbl");
            break;
        }
    }
    fn_8028D3B8(fn_801832AC);
    fn_802F55DC(lbl_803A9380.fov, 1.3333334f, lbl_803A9380.nearz, lbl_803A9380.farz);
    fn_80068070(g, buf, "flare");
    fn_80190CB4(buf, ".var");
    if (fn_801B8BE8(buf)) fn_802F2118(g->flare, "miscobj\\flare.dbl");
    fn_802F2170(g->flare, fn_80068070(g, buf, "flare"), 0, 0);
    fn_802F583C(g->fx, g->flare);
    fn_8006A448(g);
    fn_8006A560(g);
    char* m = fn_802E7ECC(::operator new(0x20));
    lbl_8040594C = m;
    fn_802E8038(m);
    g->sqarshad = fn_802E81AC(lbl_8040594C, &lbl_803D53E4, "miscobj\\sqarshad");
    g->shadow = fn_802E81AC(lbl_8040594C, &lbl_803D53E4, "miscobj\\shadow");
    m = fn_802EBEB8(::operator new(0x28));
    lbl_80405950 = m;
    fn_802EC010(m);
    m = fn_802EE4C4(::operator new(0x264));
    lbl_80405954 = m;
    fn_802EE720(m);
    lbl_80405948 = fn_802DC628(::operator new(0x38));
    lbl_804060DC = fn_802FB98C(::operator new(0x14));
    fn_8006DB70(lbl_80399440[g->info->world].music);
    return 1;
}
