#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
struct TypeId { U32 value, mask; };
extern TypeId kClass_Avatar[];
}

// Script (object): 1 if the object is of type kClass_Avatar.
extern "C" void Avatar__IsActorAvatar(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    if (o) ts_PushInt(a, b, (F(unsigned, o, 0) & kClass_Avatar[0].mask) == kClass_Avatar[0].value);
    else ts_PushInt(a, b, 0);
}
