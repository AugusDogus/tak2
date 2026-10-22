#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_80118F54(void*, void*, float);
}

// Script (a, b, f): fn_80118F54(a, b, f).
extern "C" void fn_8001B05C(char* a, void* b) {
    char* o1 = fn_801D5FBC(a, b, 0);
    char* o2 = fn_801D5FBC(a, b, 0);
    fn_80118F54(o1, o2, fn_802AB6B8(a, b));
}
