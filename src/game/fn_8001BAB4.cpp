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
void fn_80054A80(void*, int, const char*, int);
}

// Script (level name, entry name): fn_80054A80(level table, level, entry, 2).
extern "C" void Game__WarpToShrine(char* a, void* b) {
    int own1, own2;
    char* level = ts_PopString(a, b, &own1);
    char* entry = ts_PopString(a, b, &own2);
    char* g = gGame;
    fn_80054A80(g + 0x15c, CGameMgr_FindLevel(g, level), entry, 2);
    if (own1 && level) delete[] level;
    if (own2 && entry) delete[] entry;
}
