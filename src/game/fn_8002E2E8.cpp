#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

void fn_80057F5C(void*);
}

// Script: fn_80057F5C(globals + 0x1bf0).
extern "C" void FakeCredits__Roll(void) {
    fn_80057F5C(gWorld + 0x1bf0);
}
