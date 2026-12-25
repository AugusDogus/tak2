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
int fn_80119BE8(void*, int);
}

struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) {
    return ((PGlobals*)gWorld)->Get(i);
}

// Script (i): fn_80119BE8(player i +0x330, 2) when input is enabled, else 0.
extern "C" void Game__ActionButtonDown(char* a, void* b) {
    int r = fn_80119BE8(F(void*, Player(ts_PopInt(a, b)), 0x330), 2);
    if (!lbl_803D5298[0]) r = 0;
    ts_PushInt(a, b, r);
}
