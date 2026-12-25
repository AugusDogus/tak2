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

void* fn_800EE720(void*, int, int);
}

// Script (n, on): push a new 0x2c-byte HUD element (fn_800EE720).
extern "C" void DinkyGames__ShowTimeLimit(char* a, void* b) {
    int n = ts_PopInt(a, b);
    int on = ts_PopInt(a, b) != 0;
    ts_PushInt(a, b, (int)fn_800EE720(Heap_New(0x2c), n, on));
}
