#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern GP(char) gGame;
char* ts_PopString(void*, void*, S32*);
int CGameMgr_FindLevel(void*, const char*);
}

// Script (level name): 1 if the current level is the named one.
extern "C" void Game__IsCurrentLevel(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    int cur = F(int, F(char*, gWorld, 0x3a0), 0x4);
    if (cur == CGameMgr_FindLevel(gGame, name)) ts_PushInt(a, b, 1);
    else ts_PushInt(a, b, 0);
    if (own && name) delete[] name;
}
