#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

extern GP(char) lbl_80404F7C;
}

// Script (object): remember the object in lbl_80404F7C.
extern "C" void Missile__OverrideNextIgnoreActor(char* a, void* b) {
    lbl_80404F7C = ts_PopActor(a, b, 0);
}
