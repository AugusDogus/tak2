#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_80118F54(void*, void*, float);
}

// Script (a, b, f): fn_80118F54(a, b, f).
extern "C" void Avatar__StartDoorTimer(char* a, void* b) {
    char* o1 = ts_PopActor(a, b, 0);
    char* o2 = ts_PopActor(a, b, 0);
    fn_80118F54(o1, o2, ts_PopFloat(a, b));
}
