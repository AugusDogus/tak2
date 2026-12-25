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
float fn_8025BC04(void*);
}

// Script: fn_8025BC04(gSound).
extern "C" void Game__GetMusicVolume(char* a, void* b) { ts_PushFloat(a, b, fn_8025BC04(gSound)); }
