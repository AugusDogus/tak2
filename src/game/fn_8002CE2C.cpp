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

// Script (object): set flag 2 (+0x2) on the object, or on the calling script when none.
extern "C" void Instance__SetClockwiseVertices(char* a, void* b) {
    char* o = (char*)ts_PopInt(a, b);
    if (!o) o = a;
    F(unsigned short, o, 0x2) |= 2;
}
