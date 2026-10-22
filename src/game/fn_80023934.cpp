#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);                 // new

extern char lbl_80345F64[];   // "head"
extern char lbl_80347048[];   // "mumhead"
extern S32 lbl_80405BDC;
extern float lbl_80347050[], lbl_80347054[];
void fn_8023B958(void*, const char*, unsigned char*);
Vec3f fn_8023BF5C(void*, int);
char* fn_80099BA8(void*, const char*, Vec3f*);
}

static inline Vec3f NodePos(void* o, int i) { Vec3f r = fn_8023BF5C(o, i); return r; }

// Script: spawn a "mumhead" object at the caller's head node; push it.
extern "C" void fn_80023934(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    unsigned char idx;
    fn_8023B958(self, lbl_80345F64, &idx);
    Vec3f t = fn_8023BF5C(self, idx);
    Vec3f p = t;
    char* o = fn_80099BA8(fn_801BB8D8(0x648), lbl_80347048, &p);
    float z = lbl_80347050[0];
    float y = lbl_80347054[0];
    F(int, o, 0x10) |= lbl_80405BDC;
    F(int, o, 0x4fc) = 1;
    F(Vec3f, o, 0x64).Set(z, y, z);
    fn_802AB564(a, b, (int)o);
}
