#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
char* ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
void* Heap_New(int);                 // new

}

// Script (pointer): push *(F32*)pointer.
extern "C" void Pressure__GetFloat(char* a, void* b) {
    ts_PushFloat(a, b, *(F32*)ts_PopInt(a, b));
}
