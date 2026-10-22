#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8010F578(void*, int, void*, float, float, float);
}

// Script (object, on, x, y, z): fn_8010F578(object, on != 0, script, x, y, z).
extern "C" void fn_8001A22C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int on = fn_802AB650(a, b);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    fn_8010F578(o, on ? 1 : 0, a, x, y, z);
}
