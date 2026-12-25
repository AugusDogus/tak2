#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
extern F32 lbl_803D5278[];  // frame time
float sinf(float);     // sinf

extern TypeId kClass_Simple[];
int ActorTypeIdFromName(const char*);
}

static inline int StateIs(char* o, const char* name) {
    int st = F(int, o, 0x1fc);
    return st == ActorTypeIdFromName(name);
}

// Script (object, name): 1 if the object is of type kClass_Simple in the state named name.
extern "C" void EnvActor__IsActorType(char* a, void* b) {
    int own = 0;
    char* o = ts_PopActor(a, b, 0);
    char* name = ts_PopString(a, b, &own);
    if ((F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value && StateIs(o, name))
        ts_PushInt(a, b, 1);
    else
        ts_PushInt(a, b, 0);
}
