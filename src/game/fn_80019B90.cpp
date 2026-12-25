#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void CAvatar_StartAnimation(void*, unsigned short, int, int, int, int);
}

// Script (object, id): CAvatar_StartAnimation(object, id, 0, 0, 0, 1).
extern "C" void Avatar__StartAnimation(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    CAvatar_StartAnimation(o, ts_PopInt(a, b), 0, 0, 0, 1);
}
