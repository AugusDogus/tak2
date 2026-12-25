#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern TypeId kClass_Mover[];
}

// Script (object): 1 if the object is of type kClass_Mover in state 0xdb.
extern "C" void Planetarium__IsActorCharge(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    if (!o) ts_PushInt(a, b, 0);
    else if ((F(unsigned, o, 0) & kClass_Mover[0].mask) == kClass_Mover[0].value && F(int, o, 0x1fc) == 0xdb)
        ts_PushInt(a, b, 1);
    else
        ts_PushInt(a, b, 0);
}
