#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_80110C5C(void*, int);
}

// Script (object): fn_80110C5C(object, 1).
extern "C" void Avatar__Kill(char* a, void* b) { fn_80110C5C(ts_PopActor(a, b, 0), 1); }
