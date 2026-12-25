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

void* fn_800EF000(void*, const char*, int, int, int, float, float);
}

// Script (round): show the "Round N" banner.
extern "C" void DinkyGames__ArenaShowRound(char* a, void* b) {
    char buf[0x40];
    sprintf(buf, "Round %d", ts_PopInt(a, b) + 1);
    fn_800EF000(Heap_New(0x18), buf, 0x140, 0xdc, 0xff1010ff, 2.0f, 2.0f);
}
