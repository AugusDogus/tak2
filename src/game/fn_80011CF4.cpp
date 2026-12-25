#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
float fn_80206BD8(void*);
void ts_PushFloat(void*, void*, float);
}

// Script: returns fn_80206BD8 of the caller.
extern "C" void Simple__GetAlpha(char* a, void* b) { ts_PushFloat(a, b, fn_80206BD8(F(void*, a, 0xc8))); }
