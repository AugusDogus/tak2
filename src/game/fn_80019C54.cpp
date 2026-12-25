#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* gWorld;              // game globals
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
void* fn_8023B9F8(void*, const char*);
int fn_80286054(const char*, void*, void*, float, float);
}

// Script (object): fire the "Healed" effect at each of the object's nodes bigf!1 .. bigf!6.
extern "C" void Avatar__HealingFeathers(char* a, void* b) {
    int i;
    char* o = ts_PopActor(a, b, 0);
    char name[16] = "bigf!x";
    for (i = 1; i <= 6; i++) {
        name[5] = '0' + i;
        void* n = fn_8023B9F8(o, name);
        if (n) fn_80286054("Healed", o, n, 1.5f, 0.0f);
    }
}
