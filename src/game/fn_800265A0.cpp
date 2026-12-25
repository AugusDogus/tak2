#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern TypeId kClass_Catapult[];
}

// Script (object): 1 if the object is of type kClass_Catapult.
extern "C" void Nightmare__IsActorCatapult(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if ((F(unsigned, o, 0) & kClass_Catapult[0].mask) == kClass_Catapult[0].value)
        ts_PushInt(a, b, 1);
    else
        ts_PushInt(a, b, 0);
}
