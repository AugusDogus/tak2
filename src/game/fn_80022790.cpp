#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

}

// Script (-): push 1.
extern "C" void DinkyTemple__CheckForTwoControllers(char* a, void* b) {
    ts_PopInt(a, b);
    ts_PushInt(a, b, 1);
}
