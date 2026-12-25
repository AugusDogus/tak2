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

}

// Script (object): push bit 2 of the object's model flags (+0x80 -> +0x104).
extern "C" void DinkPhoenix__IsPhoenixOnFire(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    ts_PushInt(a, b, (F(unsigned, F(char*, o, 0x80), 0x104) >> 2) & 1);
}
