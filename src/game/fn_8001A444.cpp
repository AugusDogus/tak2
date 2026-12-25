#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) gCameraMgr;              // camera
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
char* ts_PopString(void*, void*, S32*);
void CActor_SetAnimScriptVarInt(void*, const char*, int, int);
}
static inline char* Player0() {
    char* g = gWorld;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}

// Script (name, v): CActor_SetAnimScriptVarInt(player 0, name, v, 0). The name is not freed, as in the original.
extern "C" void Avatar__SetAnimScriptVarInt(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    int v = ts_PopInt(a, b);
    CActor_SetAnimScriptVarInt(Player0(), name, v, 0);
}
