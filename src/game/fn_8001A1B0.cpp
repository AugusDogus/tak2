#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
float fn_801B6C00(float, float, float);
}

// Script (object, x, y): fn_801B6C00(x, y, -object +0x2d4).
extern "C" void Avatar__YVelocityToReachHeight(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    ts_PushFloat(a, b, fn_801B6C00(x, y, -F(float, o, 0x2d4)));
}
