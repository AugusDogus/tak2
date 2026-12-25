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

extern F32 lbl_80346A30[];
void* fn_800F0158(void*, int, int, unsigned, float);
}

// Script (player): push a new 0x18-byte label for the player (fn_800F0158).
extern "C" void DinkyGames__ShowGoingWrongWay(char* a, void* b) {
    int i = ts_PopInt(a, b);
    ts_PushInt(a, b, (int)fn_800F0158(Heap_New(0x18), 0x140, i * 0xf0 + 0x78, 0xff2020ff, lbl_80346A30[0]));
}
