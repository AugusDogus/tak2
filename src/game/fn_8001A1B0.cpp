#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_801B6C00(float, float, float);
}

// Script (object, x, y): fn_801B6C00(x, y, -object +0x2d4).
extern "C" void fn_8001A1B0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    fn_802AB5A4(a, b, fn_801B6C00(x, y, -F(float, o, 0x2d4)));
}
