#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
void* Heap_New(int);                 // new

extern char lbl_80345F64[];   // "head"
extern char lbl_80347048[];   // "mumhead"
extern S32 lbl_80405BDC;
extern float lbl_80347050[], lbl_80347054[];
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);
Vec3f fn_8023BF5C(void*, int);
char* fn_80099BA8(void*, const char*, Vec3f*);
}

static inline Vec3f NodePos(void* o, int i) { Vec3f r = fn_8023BF5C(o, i); return r; }

// Script: spawn a "mumhead" object at the caller's head node; push it.
extern "C" void Mummy__HeadFallOff(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    unsigned char idx;
    CActor_GetBoneMatrix(self, lbl_80345F64, &idx);
    Vec3f t = fn_8023BF5C(self, idx);
    Vec3f p = t;
    char* o = fn_80099BA8(Heap_New(0x648), lbl_80347048, &p);
    float z = lbl_80347050[0];
    float y = lbl_80347054[0];
    F(int, o, 0x10) |= lbl_80405BDC;
    F(int, o, 0x4fc) = 1;
    F(Vec3f, o, 0x64).Set(z, y, z);
    ts_PushInt(a, b, (int)o);
}
