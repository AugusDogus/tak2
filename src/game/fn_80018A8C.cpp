#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
int fn_8008640C(void*);
}

// Script (object): fn_8008640C(object +0x5c4c).
extern "C" void Avatar__GetSelectedWeaponID(char* a, void* b) {
    ts_PushInt(a, b, fn_8008640C(ts_PopActor(a, b, 0) + 0x5c4c));
}
