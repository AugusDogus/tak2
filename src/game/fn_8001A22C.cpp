#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8010F578(void*, int, void*, float, float, float);
}

// Script (object, on, x, y, z): fn_8010F578(object, on != 0, script, x, y, z).
extern "C" void Avatar__SetGlideCameraParms(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int on = ts_PopInt(a, b);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    fn_8010F578(o, on ? 1 : 0, a, x, y, z);
}
