#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

}

// Script (object): store the object in the caller's field 0x7a8.
extern "C" void Exploder__SetActorSpawnedFromScript(char* a, void* b) {
    F(char*, F(char*, a, 0xc8), 0x7a8) = ts_PopActor(a, b, 0);
}
