#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gWorld;              // game globals
extern char* gGame;              // globals 2
extern int lbl_803D5298[];
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopString(void*, void*, int*);
int CGameMgr_FindLevel(void*, const char*);    // level index by name
int fn_80119C38(void*, int);
}

static inline char* Player0() {
    char* g = gWorld;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script: fn_80119C38(player 0 +0x330, 2) when input is enabled, else 0.
extern "C" void Game__ActionButtonPressed(char* a, void* b) {
    int r = fn_80119C38(F(void*, Player0(), 0x330), 2);
    if (!lbl_803D5298[0]) r = 0;
    ts_PushInt(a, b, r);
}
