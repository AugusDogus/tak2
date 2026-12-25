#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
int fn_800862D4(void*, int);
}

// Script (object, id): fn_800862D4(object +0x5c4c, id).
extern "C" void Avatar__AddWeapon(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int id = ts_PopInt(a, b);
    fn_800862D4(o + 0x5c4c, id);
}
