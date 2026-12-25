#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
struct TypeId { U32 value, mask; };
extern TypeId kClass_Protagonist[];
void fn_80119478(void*, void*);
}

// Script (a, b): fn_80119478(a, b) when b is of type kClass_Protagonist.
extern "C" void Avatar__MountRide(char* a, void* b) {
    char* o1 = ts_PopActor(a, b, 0);
    char* o2 = ts_PopActor(a, b, 0);
    if ((F(unsigned, o2, 0) & kClass_Protagonist[0].mask) == kClass_Protagonist[0].value) fn_80119478(o1, o2);
}
