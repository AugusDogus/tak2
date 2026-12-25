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
extern char lbl_80346914[];             // "last_fade"
void* CPersistentData_GetInt(void*, const char*);
void fn_80299610(void*, int, int);
}

// Script: fn_80299610(level value "last_fade", 0, 0).
extern "C" void Game__FadeIn(void) { fn_80299610(CPersistentData_GetInt(gGame + 0x15c, lbl_80346914), 0, 0); }
