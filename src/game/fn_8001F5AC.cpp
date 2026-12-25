#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern LevelInfo gLevels[];

}
struct Elem {
    char pad[0xc];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual float Value();   // +0x28
};

// Script (element): push its Value().
extern "C" void DinkyGames__GetTime(char* a, void* b) {
    Elem* e = (Elem*)ts_PopInt(a, b);
    ts_PushFloat(a, b, e->Value());
}
