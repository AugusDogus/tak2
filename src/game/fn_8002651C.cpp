#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern TypeId kClass_Floater[];
}

// Script (object): 1 if the object is of type kClass_Floater in state 0x3c.
extern "C" void Nightmare__IsActorSrLac(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if ((F(unsigned, o, 0) & kClass_Floater[0].mask) == kClass_Floater[0].value && F(int, o, 0x1fc) == 0x3c)
        ts_PushInt(a, b, 1);
    else
        ts_PushInt(a, b, 0);
}
