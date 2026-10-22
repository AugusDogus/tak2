#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92500000,0x92500004=0,0x92500010=2,0x80399460=0x2000
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92500000,0x92500004=0,0x92500010=2,0x80399460=0x20
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92500000,0x92500004=0,0x92500010=2,0x80399460=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x3a0=0x92500000,0x92500004=0,0x92500010=1 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_8040572C;
extern char lbl_8034BD84[];
char* fn_80068070(void*, char*, const char*);
void fn_802F79BC(char*, char*, const char*, int);
void fn_802F7BEC(char*, int);
char* fn_8029A7A4(char*, int, int);
char* fn_8029ABE0(char*);
void fn_802B6F90(char*, float, float, float, float);
char* fn_80274F60(int, char*, int, int);
void fn_8029ACC0(char*, char*, int);
}
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg lbl_803D53E4;
struct WorldDef { char pad[0x20]; U32 flags; char pad24[0x34 - 0x24]; };
extern "C" WorldDef lbl_80399440[];
struct LevelInfo { S32 pad0; S32 world; char pad8[8]; S32 players; char pad14[4]; S32 views; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Load the two light sets and create one viewport, or two in split-screen worlds (owns its literals).
extern "C" int fn_80068928(Game* g)
{
    char buf[0x80];
    fn_802F79BC((char*)g + 0x1684, fn_80068070(g, buf, "light"), "light", -1);
    fn_802F7BEC((char*)g + 0x1684, 0);
    F(int, g, 0x1adc) = 0;
    fn_802F79BC((char*)g + 0x18ac, fn_80068070(g, buf, "light2"), "light2", -1);
    int split = 0;
    if (g->info->players == 2) {
        unsigned f = lbl_80399440[g->info->world].flags;
        if (f & 0x20) split = 1;
        else if (f & 0x2000) split = 1;
    }
    int n;
    if (split) {
        char* v = fn_8029A7A4(lbl_8040572C, 0, 0);
        char* l = lbl_8040572C;
        F(char*, g, 0x3d0) = v;
        F(char*, g, 0x3d4) = fn_8029A7A4(l + 0xe0, 0, 0);
        if (lbl_80399440[g->info->world].flags & 0x2000) {
            fn_802B6F90(fn_8029ABE0(F(char*, g, 0x3d0)) + 0xc, 0.0f, 0.0f, 0.5f, 1.0f);
            fn_802B6F90(fn_8029ABE0(F(char*, g, 0x3d0)) + 0xc, 0.0f, 0.0f, 0.5f, 1.0f);
        } else {
            fn_802B6F90(fn_8029ABE0(F(char*, g, 0x3d0)) + 0xc, 0.0f, 0.0f, 1.0f, 0.5f);
            fn_802B6F90(fn_8029ABE0(F(char*, g, 0x3d4)) + 0xc, 0.0f, 0.5f, 1.0f, 0.5f);
        }
        n = 2;
    } else {
        F(char*, g, 0x3d0) = fn_8029A7A4(lbl_8040572C, 0, 0);
        n = 1;
    }
    F(int, g, 0x3d8) = n;
    g->info->views = n;
    char* a = fn_80274F60(0x68, lbl_8034BD84, lbl_803D53E4.lang, 0);
    char* b = fn_80274F60(0x69, lbl_8034BD84, lbl_803D53E4.lang, 0);
    fn_8029ACC0(a, b, 0);
    return 1;
}
