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

// Script (name, flag, n, flag2): fn_8003AEE4(manager, name, flag != 0, n, flag2 != 0).
extern "C" void Cutscene__PlayParams(char* a, void* b) {
    int f1 = 1;
    int own;
    char* name = ts_PopString(a, b, &own);
    if (!ts_PopInt(a, b)) f1 = 0;
    int n = ts_PopInt(a, b);
    int f2 = ts_PopInt(a, b) ? 1 : 0;
    fn_8003AEE4(Mgr(), name, f1, n, f2);
    if (own && name) delete[] name;
}
