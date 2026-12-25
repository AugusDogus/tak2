#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object): object +0x21c / +0x220.
extern "C" void Avatar__GetHealth(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    ts_PushFloat(a, b, F(float, o, 0x21c) / F(float, o, 0x220));
}
