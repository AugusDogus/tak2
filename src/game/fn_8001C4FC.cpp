#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(char) gGame;              // globals 2
extern GP(char) gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
int fn_80299860(int);
}

// Script: fn_80299860(0).
extern "C" void Game__IsFading(char* a, void* b) { ts_PushInt(a, b, fn_80299860(0)); }
