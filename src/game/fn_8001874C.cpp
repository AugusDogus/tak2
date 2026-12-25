#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object, i, unused): actor short +0xa of the object's i-th actor record (+0x80 +0xf0).
extern "C" void Avatar__GetSecondaryAction(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int i = ts_PopInt(a, b);
    ts_PopInt(a, b);
    struct Actor { char pad[0xf0]; GP(char) rec[1]; };
    ts_PushInt(a, b, F(short, F(Actor*, o, 0x80)->rec[i], 0xa));
}
