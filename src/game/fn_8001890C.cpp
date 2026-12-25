#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_80115880(void*, float);
}

// Script (object, f): fn_80115880(object, -f).
extern "C" void Avatar__ReduceHealth(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    fn_80115880(o, -ts_PopFloat(a, b));
}
