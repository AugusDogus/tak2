#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
struct TypeId { U32 value, mask; };

extern TypeId kClass_Mover[];
}

// Script (object): 1 if the object is of type kClass_Mover with field 0x1fc == 0x27.
extern "C" void Sheep__IsActorSheep(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    if ((F(unsigned, o, 0) & kClass_Mover[0].mask) == kClass_Mover[0].value && F(int, o, 0x1fc) == 0x27)
        ts_PushInt(a, b, 1);
    else
        ts_PushInt(a, b, 0);
}
