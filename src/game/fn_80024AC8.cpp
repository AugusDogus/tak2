#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* Heap_New(int);
void Heap_DeleteArray(void*);
extern GP(char) gSurfaces;
extern char lbl_80345F34[];
int CSurfaceTable_FindType(void*, const char*, int);

extern F32 lbl_80347198[];
extern char FCB_LineOfSite__vtable[];   // vtable
}

// Script (a, b): push a new 0x10-byte pair object (vptr +4).
extern "C" void FlexibleCamera__CreateFCB_LineOfSite(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    char* n = (char*)Heap_New(0x10);
    F(float, n, 0x0) = lbl_80347198[0];
    F(void*, n, 0x4) = FCB_LineOfSite__vtable;
    F(float, n, 0x8) = x;
    F(float, n, 0xc) = y;
    ts_PushInt(a, b, (int)n);
}
