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

}

// Script (unused name): returns 1.
extern "C" void Game__CheckLevelAllowed(char* a, void* b) {
    int own = 0;
    char* name = ts_PopString(a, b, &own);
    ts_PushInt(a, b, 1);
    if (own && name) delete[] name;
}
