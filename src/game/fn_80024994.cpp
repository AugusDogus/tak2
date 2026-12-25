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

extern F32 lbl_80347190[];
extern char FCB_CollisionSphere__vtable[];   // vtable
}

struct TimerVal {
    char d[0x4c];
    TimerVal(float v) {
        F(float, this, 0x0) = lbl_80347190[0];
        F(void*, this, 0x4) = FCB_CollisionSphere__vtable;
        F(float, this, 0x8) = v;
        F(int, this, 0x48) = CSurfaceTable_FindType(gSurfaces, lbl_80345F34, -1);
    }
};

// Script (value): push a new 0x4c-byte timer object (vptr +4) for value.
extern "C" void FlexibleCamera__CreateFCB_CollisionSphere(char* a, void* b) {
    float v = ts_PopFloat(a, b);
    TimerVal* n = new TimerVal(v);
    ts_PushInt(a, b, (int)n);
}
