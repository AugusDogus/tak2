#include "port/types.h"
extern "C" {
float fn_802AB6B8(void*, void*);
char* fn_802AB650(void*, void*);
float fn_8026BB1C(void*);
void fn_802AB5A4(void*, void*, float);
}

// Script (f, field): f * fn_8026BB1C(field).
extern "C" void fn_80013300(char* a, void* b) {
    float f = fn_802AB6B8(a, b);
    fn_802AB5A4(a, b, f * fn_8026BB1C((void*)fn_802AB650(a, b)));
}
