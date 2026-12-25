#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument
void* fn_80086358(void*, int);
}

// Script (object, id): fn_80086358(object +0x5c4c, id) and set +0x5bfc +0x3a4.
extern "C" void Avatar__SelectWeapon(char* a, void* b) {
    int one = 1;
    char* o = ts_PopActor(a, b, 0);
    char* s = o + 0x5bfc;
    int id = ts_PopInt(a, b);
    fn_80086358(o + 0x5c4c, id);
    F(int, s, 0x3a4) = one;
}
