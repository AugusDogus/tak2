#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);                 // new

}

// Script (object): 1 if there is no object or its flag +0x5e0 is set.
extern "C" void Mummy__ShouldFollowDave(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    if (o) {
        if (F(int, o, 0x5e0)) ts_PushInt(a, b, 1);
        else ts_PushInt(a, b, 0);
    } else {
        ts_PushInt(a, b, 1);
    }
}
