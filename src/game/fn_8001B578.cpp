#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void CSimple_UpdateCollisionMask(void*);
}

// Script (object, v): object +0x520 = (v == 1), then CSimple_UpdateCollisionMask(object).
extern "C" void TriggerBox__SetEnabled(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(int, o, 0x520) = ts_PopInt(a, b) == 1;
    CSimple_UpdateCollisionMask(o);
}
