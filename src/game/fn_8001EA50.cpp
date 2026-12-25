#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new

void* fn_800F1964(void*);   // ctor
}

// Script: push a new 0x70-byte object (fn_800F1964).
extern "C" void DinkyGames__ShowProgressMeters(char* a, void* b) {
    ts_PushInt(a, b, (int)fn_800F1964(Heap_New(0x70)));
}
