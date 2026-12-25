#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

}

// Script (object, value): object float +0x89c.
extern "C" void Planetarium__SetAllowedRotationAngle(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(float, o, 0x89c) = ts_PopFloat(a, b);
}
