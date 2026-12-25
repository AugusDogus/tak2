#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
int fn_8013D230(void*);
}

// Script (object): 1 if the object is in state 0xb and fn_8013D230(+0x438) == 1.
extern "C" void Avatar__IsCarryingSheep(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int r = 0;
    if (F(int, o, 0x32c) == 0xb) r = fn_8013D230(F(void*, o, 0x438)) == 1;
    ts_PushInt(a, b, r);
}
