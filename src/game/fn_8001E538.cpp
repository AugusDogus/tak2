#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gDinkMeters;   // meters HUD
extern GP(char) gActorMgr;   // object lists
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

extern TypeId kClass_Simple[];
}

// Script (object): 1 if the object is of type kClass_Simple in state 0x5c.
extern "C" void DinkPhoenix__IsActorSunSprite(char* a, void* b) {
    int r = 0;
    char* o = ts_PopActor(a, b, 1);
    if (o && (F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value)
        r = F(int, o, 0x1fc) == 0x5c;
    ts_PushInt(a, b, r);
}
