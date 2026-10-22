#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float fn_80206BD8(void*);
void fn_802AB5A4(void*, void*, float);
}

// Script: returns fn_80206BD8 of the caller.
extern "C" void fn_80011CF4(char* a, void* b) { fn_802AB5A4(a, b, fn_80206BD8(F(void*, a, 0xc8))); }
