#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);

void fn_8008AB2C(char*, int);
}

// Script (object, value): fn_8008AB2C(object, value).
extern "C" void Exploder__SetSpecialAttack(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    fn_8008AB2C(o, ts_PopInt(a, b));
}
