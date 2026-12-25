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

extern F32 lbl_80346A2C[];
void* fn_800EFE64(void*, int, int, int, int, float);
}

// Script (player, n): push a new 0x18-byte counter for the player (fn_800EFE64).
extern "C" void DinkyGames__ShowLap(char* a, void* b) {
    int i = ts_PopInt(a, b);
    int n = ts_PopInt(a, b);
    ts_PushInt(a, b, (int)fn_800EFE64(Heap_New(0x18), 0x20, i * 0xf0 + 0xbe, lbl_803A150C[i], n, lbl_80346A2C[0]));
}
