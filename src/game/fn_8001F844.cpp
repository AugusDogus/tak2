#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern GP(char) gActorMgr;
extern S32 lbl_803A150C[];   // player colours
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* Heap_New(int);                 // new
int sprintf(char*, const char*, ...);     // sprintf

void fn_800F0090(int, int);
}

// Script (element, value): fn_800F0090(element, value).
extern "C" void DinkyGames__SetLap(char* a, void* b) {
    int e = ts_PopInt(a, b);
    fn_800F0090(e, ts_PopInt(a, b));
}
