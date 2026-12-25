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

extern F32 lbl_8040641C[2];
}

// Script (i): push script float register i.
extern "C" void DinkyGames__GetScore(char* a, void* b) {
    ts_PushFloat(a, b, lbl_8040641C[ts_PopInt(a, b)]);
}
