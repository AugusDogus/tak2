#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object, v): object +0x1e0 = v, with bit 8 added when the actor flag 0x40000 is set.
extern "C" void Avatar__SetHitFlags(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int v = ts_PopInt(a, b);
    if (F(unsigned, F(char*, o, 0x80), 0x104) & 0x40000) v |= 8;
    F(int, o, 0x1e0) = v;
}
