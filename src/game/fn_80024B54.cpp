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

extern F32 lbl_8034719C[];
extern char FCB_CollisionSphere__vtable[], FCB_DoubleCollisionSphere__vtable[];   // base and derived vtables
}

struct TimerVal {
    char d[0x4c];
    TimerVal(float v) {
        F(float, this, 0x0) = lbl_8034719C[0];
        F(void*, this, 0x4) = FCB_CollisionSphere__vtable;
        F(float, this, 0x8) = v;
        F(int, this, 0x48) = CSurfaceTable_FindType(gSurfaces, lbl_80345F34, -1);
    }
};
struct RangedTimer : TimerVal {
    F32 lo, hi;
    RangedTimer(float v, float l, float h) : TimerVal(v) {
        F(void*, this, 0x4) = FCB_DoubleCollisionSphere__vtable;
        lo = l;
        hi = h;
    }
};

// Script (value, lo, hi): push a new 0x54-byte ranged timer object (derived from the 0x4c one).
extern "C" void FlexibleCamera__CreateFCB_DoubleCollisionSphere(char* a, void* b) {
    float v = ts_PopFloat(a, b);
    float lo = ts_PopFloat(a, b);
    float hi = ts_PopFloat(a, b);
    RangedTimer* n = new RangedTimer(v, lo, hi);
    ts_PushInt(a, b, (int)n);
}
