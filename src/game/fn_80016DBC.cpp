#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;              // globals (+0x54a0 = music/sound manager)
extern GP(char) gCameraMgr;
char* ts_PopString(void*, void*, S32*);
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
int fn_8003AEE4(void*, const char*, int, int, int);
}
static inline char* Mgr() { return F(char*, gGame, 0x54a0); }

// Script (name): fn_8003AEE4(manager, name, 0, 0, 1).
extern "C" void Cutscene__Play(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    fn_8003AEE4(Mgr(), name, 0, 0, 1);
    if (own && name) delete[] name;
}
