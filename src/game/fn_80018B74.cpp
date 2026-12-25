#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
extern float lbl_80406F88;              // degrees -> radians
void fn_80111894(void*, int, float);
}

// Script (object, n, deg): fn_80111894(object, n, deg in radians).
extern "C" void Avatar__PlaceInWorld(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int n = ts_PopInt(a, b);
    fn_80111894(o, n, ts_PopFloat(a, b) * lbl_80406F88);
}
