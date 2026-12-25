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

void* fn_800EE08C(void*, int, int);
}

// Script (n): create a 0x1c-byte HUD element (fn_800EE08C, flag 1).
extern "C" void DinkyGames__ShowCountDownNumberPaused(char* a, void* b) {
    int n = ts_PopInt(a, b);
    fn_800EE08C(Heap_New(0x1c), n, 1);
}
