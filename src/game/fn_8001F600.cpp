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
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void Run();      // +0x20
};

// Script (element): Run() it.
extern "C" void DinkyGames__StopTimer(char* a, void* b) {
    ((Elem*)ts_PopInt(a, b))->Run();
}
