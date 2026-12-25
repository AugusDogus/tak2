#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object): 1 if the object's +0x210 is above 2.
extern "C" void Avatar__Dying(char* a, void* b) {
    ts_PushInt(a, b, F(int, ts_PopActor(a, b, 0), 0x210) > 2);
}
