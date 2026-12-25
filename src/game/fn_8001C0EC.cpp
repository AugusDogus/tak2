#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(char) gGame;              // globals 2
extern GP(char) gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void fn_8006CBE0(void*, int);
void fn_80071874(void*);
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo gLevels[];
}

static inline int LevelA(char* g, char* g2) {
    int ok = 0;
    unsigned fl = gLevels[F(int, F(char*, g, 0x3a0), 0x4)].flags;
    if ((fl & 0x10) || (F(int, g2, 0xf0) && (fl & 0x40))) ok = 1;
    return ok;
}

// Script: fn_8006CBE0(globals, 0), again with 1 when the level allows it; fn_80071874.
extern "C" void Game__RestoreOnTaksDeath(void) {
    fn_8006CBE0(gWorld, 0);
    if (LevelA(gWorld, gGame)) fn_8006CBE0(gWorld, 1);
    fn_80071874(F(void*, gGame, 0x54a4));
}
