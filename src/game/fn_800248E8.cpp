#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);

extern F32 lbl_8034718C[];
extern char FCB_MassMovement__vtable[];   // vtable
}

// Script (x, y, z): push a new 0x20-byte vector object (vptr at +4) holding (x, y, z).
extern "C" void FlexibleCamera__CreateFCB_MassMovement(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    char* n = (char*)Heap_New(0x20);
    F(float, n, 0x0) = lbl_8034718C[0];
    F(void*, n, 0x4) = FCB_MassMovement__vtable;
    F(float, n, 0x8) = x;
    F(float, n, 0xc) = y;
    F(float, n, 0x10) = z;
    ts_PushInt(a, b, (int)n);
}
