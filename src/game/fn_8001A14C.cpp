#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object, v): 1 if the object's +0x5bf8 component's second state is v.
extern "C" void Avatar__IsCurrentGuise(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    ts_PushInt(a, b, F(int, F(char*, o, 0x5bf8), 0x1b8) == v);
}
