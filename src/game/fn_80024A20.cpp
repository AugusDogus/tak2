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

extern F32 lbl_80347194[];
extern char FCB_SplineBased__vtable[];   // vtable
}

struct NamedVal {
    char d[0x10];
    NamedVal(char* name, float v) {
        F(float, this, 0x0) = lbl_80347194[0];
        F(void*, this, 0x4) = FCB_SplineBased__vtable;
        F(char*, this, 0x8) = name;
        F(float, this, 0xc) = v;
    }
};

// Script (name, value): push a new 0x10-byte named-value object (vptr +4). Note: an owned
// name is freed while the object still points at it.
extern "C" void FlexibleCamera__CreateFCB_SplineBased(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    float v = ts_PopFloat(a, b);
    NamedVal* n = new NamedVal(name, v);
    if (own && name) delete[] name;
    ts_PushInt(a, b, (int)n);
}
