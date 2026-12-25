#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;              // game globals
extern char* gGame;              // globals 2
extern int lbl_803D5298[];
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopString(void*, void*, int*);
int CGameMgr_FindLevel(void*, const char*);    // level index by name
extern char lbl_803468B4[];             // "EntryPoint%d"
int sprintf(char*, const char*, ...);   // sprintf
void fn_80054B70(void*, int, const char*);
}

// Script (level name, n): fn_80054B70(level table, level, "EntryPoint<n>").
extern "C" void Game__WarpToEntryPoint(char* a, void* b) {
    int own;
    char* level = ts_PopString(a, b, &own);
    char buf[0x20];
    sprintf(buf, lbl_803468B4, ts_PopInt(a, b));
    char* g = gGame;
    fn_80054B70(g + 0x15c, CGameMgr_FindLevel(g, level), buf);
    if (own && level) delete[] level;
}
