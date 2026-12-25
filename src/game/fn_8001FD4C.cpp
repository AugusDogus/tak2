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

}

// Script: arena id (200..202) of the current level, or 0.
extern "C" void DinkySnow__GetGameMode(char* a, void* b) {
    switch (F(int, F(char*, gWorld, 0x3a0), 0x4)) {
    case 0x19: ts_PushInt(a, b, 0xc8); break;
    case 0x1b: ts_PushInt(a, b, 0xc9); break;
    case 0x1a: ts_PushInt(a, b, 0xca); break;
    default: ts_PushInt(a, b, 0); break;
    }
}
