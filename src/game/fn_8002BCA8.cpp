#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);

void fn_8008AB2C(char*, int);
}

// Script (object, value): fn_8008AB2C(object, value).
extern "C" void fn_8002BCA8(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_8008AB2C(o, fn_802AB650(a, b));
}
