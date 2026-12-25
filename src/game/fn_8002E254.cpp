#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;
extern char* gGame;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

void fn_80206BE4(char*, float, float, int);
}

// Script (object, a, b, on): fn_80206BE4(object, on != 0, a, b).
extern "C" void Simple__OtherSimpleAlphaToTarget(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    int on = ts_PopInt(a, b) != 0;
    fn_80206BE4(o, x, y, on);
}
