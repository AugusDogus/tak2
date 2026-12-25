#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_8006CBE0(void*, int);
}

// Script (unused object): fn_8006CBE0(globals, 0).
extern "C" void Avatar__Respawn(char* a, void* b) {
    ts_PopActor(a, b, 0);
    fn_8006CBE0(gWorld, 0);
}
