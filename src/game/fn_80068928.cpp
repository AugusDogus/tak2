#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gCameraMgr;
extern char lbl_8034BD84[];
char* fn_80068070(void*, char*, const char*);
int fn_802F79BC(char*, char*, const char*, int);
void fn_802F7BEC(char*, int);
char* fn_8029A7A4(char*, int, int);
char* fn_8029ABE0(char*);
void View__SetViewportRect(char*, float, float, float, float);
char* dblFindSection(int, char*, int, int);
int fn_8029ACC0(char*, char*, int);
}
struct Cfg { char pad[0x10]; S32 lang; };
extern "C" Cfg gDataPath;
struct WorldDef { char pad[0x20]; U32 flags; char pad24[0x34 - 0x24]; };
extern "C" WorldDef gLevels[];
struct LevelInfo { S32 pad0; S32 world; char pad8[8]; S32 players; char pad14[4]; S32 views; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
// Load the two light sets and create one viewport, or two in split-screen worlds (owns its literals).
static inline bool Split(int w) { return (gLevels[w].flags & 0x20) || (gLevels[w].flags & 0x2000); }
extern "C" int fn_80068928(Game* g)
{
    char buf[0x80];
    fn_802F79BC((char*)g + 0x1684, fn_80068070(g, buf, "light"), "light", -1);
    fn_802F7BEC((char*)g + 0x1684, 0);
    F(int, g, 0x1adc) = 0;
    fn_802F79BC((char*)g + 0x18ac, fn_80068070(g, buf, "light2"), "light2", -1);
    if (g->info->players == 2 && Split(g->info->world)) {
        char* v = fn_8029A7A4(gCameraMgr, 0, 0);
        char* l = gCameraMgr;
        F(char*, g, 0x3d0) = v;
        F(char*, g, 0x3d4) = fn_8029A7A4(l + 0xe0, 0, 0);
        if (gLevels[g->info->world].flags & 0x2000) {
            View__SetViewportRect(fn_8029ABE0(F(char*, g, 0x3d0)) + 0xc, 0.0f, 0.0f, 0.5f, 1.0f);
            View__SetViewportRect(fn_8029ABE0(F(char*, g, 0x3d0)) + 0xc, 0.0f, 0.0f, 0.5f, 1.0f);
        } else {
            View__SetViewportRect(fn_8029ABE0(F(char*, g, 0x3d0)) + 0xc, 0.0f, 0.0f, 1.0f, 0.5f);
            View__SetViewportRect(fn_8029ABE0(F(char*, g, 0x3d4)) + 0xc, 0.0f, 0.5f, 1.0f, 0.5f);
        }
        F(int, g, 0x3d8) = 2;
        g->info->views = 2;
    } else {
        F(char*, g, 0x3d0) = fn_8029A7A4(gCameraMgr, 0, 0);
        F(int, g, 0x3d8) = 1;
        g->info->views = 1;
    }
    char* a = dblFindSection(0x68, lbl_8034BD84, gDataPath.lang, 0);
    char* b = dblFindSection(0x69, lbl_8034BD84, gDataPath.lang, 0);
    fn_8029ACC0(a, b, 0);
    return 1;
}
