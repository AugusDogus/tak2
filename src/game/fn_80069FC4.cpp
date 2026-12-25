#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gTracks;
extern GP(char) gShadows;
extern GP(char) gWorldFx40;
extern GP(char) gWorldFx612;
extern GP(char) gWater;
extern GP(char) gSplashes;
extern S32 gLevelDbl[];
char* fn_802F6A88(void*);
void fn_802F6E3C(char*, float, float, float, int);
void fn_802F6E98(char*, int);
int fn_802F6EB4(char*, char*, float);
int fn_802EC59C(char*, char*);
int fn_802EC5F4(char*, int, int);
int LevelObjectList__Add(char*, char*);
char* fn_80067FA8(void*, char*);
char* fn_80068070(void*, char*, const char*);
char* CWorld_GetLevelDir(void*);
char* strcat(char*, const char*);
int strcasecmp(const char*, const char*);
int fn_8028C864(const char*);
int dblLoad(char*, int, int);
void fn_8028D3B8(void (*)());
void fn_801832AC();
int fn_802F55DC(float, float, float, float);
int fn_801B8BE8(char*);
int fn_802F2118(char*, const char*);
int LensFlare__ExecuteScript(char*, char*, int, int);
void fn_8006A448(void*);
void fn_8006A560(void*);
char* Render__Construct(void*);
int fn_802E8038(char*);
int Render__CreateObjectFromDbl(char*, void*, const char*);
char* GroundDecalMgr__Construct(void*);
int fn_802EC010(char*);
char* LeafSystem__Construct(void*);
int fn_802EE720(char*);
char* fn_802DC628(void*);
char* Water__Construct(void*);
void fn_8006DB70(int);
}
struct WorldDef { S32 id; GP(char) name; char pad8[0x1c - 8]; S32 music; U32 flags; char pad24[0x34 - 0x24]; };
extern "C" WorldDef gLevels[];
struct View { char pad[0x10]; F32 nearz; F32 farz; F32 fov; };
extern "C" View gScreenWidth;
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg gDataPath;
struct LevelInfo { S32 pad0; S32 world; char pad8[8]; U32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; char pad3a4[0x1ae0 - 0x3a4]; char flare[0x1b58 - 0x1ae0]; char flares[0x1bac - 0x1b58]; char fx[0x1be8 - 0x1bac]; S32 shadow; S32 sqarshad; };
// Level start-up: snow (snow worlds), flares, the world's particle sets, projection, flare object,
// level objects, shadows and the global managers. Literals are mostly game-wide merged strings.
extern "C" int CWorld_LoadEffects(Game* g)
{
    char buf[0x100];
    gTracks = 0;
    int w = g->info->world;
    int snow = (gLevels[w].flags >> 10) & 1;
    switch (w) {
    case 0x19:
    case 0x1a:
    case 0x1b:
        snow = 1;
    }
    if (snow) {
        gTracks = fn_802F6A88(::operator new(0x2c));
        fn_802F6E3C(gTracks, 0.025f, 0.07f, 8.0f, 2);
        fn_802F6E98(gTracks, 30);
        char* s = gTracks;
        F(float, s, 0x24) = 40.0f;
        fn_802F6EB4(s, "miscobj\\snowtrak.dbl", 1.0f);
    }
    fn_802EC59C(g->flares, "Flares\\flares.dbl");
    fn_80067FA8(g, buf);
    strcat(buf, CWorld_GetLevelDir(g));
    fn_802EC5F4(g->flares, gLevelDbl[0], 0);
    LevelObjectList__Add(g->fx, g->flares);
    char* name = gLevels[g->info->world].name;
    if (strcasecmp(name, "none")) {
        char path[0x40];
        __builtin_strcpy(path, "particles\\");
        strcat(path, name);
        strcat(path, "Particles");
        strcat(path, ".dbl");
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
            dblLoad("worlds\\d_phnx\\meters.dbl", 0, 0);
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
    fn_802F55DC(gScreenWidth.fov, 1.3333334f, gScreenWidth.nearz, gScreenWidth.farz);
    fn_80068070(g, buf, "flare");
    strcat(buf, ".var");
    if (fn_801B8BE8(buf)) fn_802F2118(g->flare, "miscobj\\flare.dbl");
    LensFlare__ExecuteScript(g->flare, fn_80068070(g, buf, "flare"), 0, 0);
    LevelObjectList__Add(g->fx, g->flare);
    fn_8006A448(g);
    fn_8006A560(g);
    char* m = Render__Construct(::operator new(0x20));
    gShadows = m;
    fn_802E8038(m);
    g->sqarshad = Render__CreateObjectFromDbl(gShadows, &gDataPath, "miscobj\\sqarshad");
    g->shadow = Render__CreateObjectFromDbl(gShadows, &gDataPath, "miscobj\\shadow");
    m = GroundDecalMgr__Construct(::operator new(0x28));
    gWorldFx40 = m;
    fn_802EC010(m);
    m = LeafSystem__Construct(::operator new(0x264));
    gWorldFx612 = m;
    fn_802EE720(m);
    gWater = fn_802DC628(::operator new(0x38));
    gSplashes = Water__Construct(::operator new(0x14));
    fn_8006DB70(gLevels[g->info->world].music);
    return 1;
}
