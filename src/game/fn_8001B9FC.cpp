#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(char) gGame;              // globals 2
extern S32 lbl_803D5298[];
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
int CGameMgr_FindLevel(void*, const char*);    // level index by name
extern F32 lbl_803468B0[];
void fn_80071A1C(void*, int);
void* fn_80066874(void);
void fn_80067674(void*, int, float);
void fn_800680E4(void*, int, int);
int Fade__IsFadingOut(int);
int fn_80299838(int);
}

// Script (level name): switch to the named level (fade 0.75); with Fade__IsFadingOut/fn_80299838
// active, also set globals +0x3910 to INT_MAX. The name is freed with scalar delete, as in the
// original.
extern "C" void Game__SwitchToLevel(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    int lvl = CGameMgr_FindLevel(gGame, name);
    if (own) delete name;
    fn_80071A1C(F(void*, gGame, 0x54a4), lvl);
    fn_80067674(fn_80066874(), 1, lbl_803468B0[0]);
    fn_800680E4(fn_80066874(), lvl, 0);
    if (Fade__IsFadingOut(0) || fn_80299838(0)) F(int, gWorld, 0x3910) = 0x7fffffff;
}
