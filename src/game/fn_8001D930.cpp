#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
extern char gEvents[];
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushFloat(void*, void*, float);
char* ts_PopString(void*, void*, int*);
void Heap_Delete(void*);
void Heap_DeleteArray(void*);

extern char* gConsole;     // animation manager
extern float lbl_80346998[];
int fn_80066874(void);
const char* CWorld_GetLevelDir(int);
int sprintf(char*, const char*, ...);     // sprintf
int fn_80068070(void*, char*, char*);
int fn_801C1D78(void*, char*);
int fn_801C211C(void*, char*, char*);
int CConsole_BindFloat(float, void*, char*, char*, float*, int, int, int, int);
int CConsole_ExecVarFile(void*, char*);
}

// Script (anim, clip): play clip on anim for the current level/area and return its length.
extern "C" void Get_LevelScriptValue(char* a, void* b) {
    char area[0x40];
    char path[0x80];
    int own1, own2;
    float len;
    sprintf(area, CWorld_GetLevelDir(fn_80066874()));
    char* anim = ts_PopString(a, b, &own1);
    char* clip = ts_PopString(a, b, &own2);
    fn_80068070(gWorld, path, area);
    fn_801C1D78(gConsole, anim);
    fn_801C211C(gConsole, anim, path);
    CConsole_BindFloat(lbl_80346998[0], gConsole, anim, clip, &len, 0, 0, -1, 0);
    CConsole_ExecVarFile(gConsole, anim);
    fn_801C1D78(gConsole, anim);
    if (own1 && anim) delete[] anim;
    if (own2 && clip) delete[] clip;
    ts_PushFloat(a, b, len);
}
