#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo gLevels[];

void fn_80065968(void*, int);
}

// Script (on): in two-player levels, fn_80065968(globals, on != 0).
extern "C" void DinkyGames__SplitScreen(char* a, void* b) {
    int on = ts_PopInt(a, b);
    char* g = gWorld;
    char* g2 = gGame;
    unsigned f = gLevels[F(int, F(char*, g, 0x3a0), 0x4)].flags;
    int two = (f & 0x10) || (F(int, g2, 0xf0) && (f & 0x40));
    if (two) {
        if (on) fn_80065968(gWorld, 1);
        else fn_80065968(gWorld, 0);
    }
}
