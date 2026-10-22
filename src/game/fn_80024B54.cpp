#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);
void fn_801BBA44(void*);
extern GP(char) lbl_80405780;
extern char lbl_80345F34[];
int fn_801CE3A8(void*, const char*, int);

extern F32 lbl_8034719C[];
extern char lbl_8036E788[], lbl_8036E768[];   // base and derived vtables
}

struct TimerVal {
    char d[0x4c];
    TimerVal(float v) {
        F(float, this, 0x0) = lbl_8034719C[0];
        F(void*, this, 0x4) = lbl_8036E788;
        F(float, this, 0x8) = v;
        F(int, this, 0x48) = fn_801CE3A8(lbl_80405780, lbl_80345F34, -1);
    }
};
struct RangedTimer : TimerVal {
    F32 lo, hi;
    RangedTimer(float v, float l, float h) : TimerVal(v) {
        F(void*, this, 0x4) = lbl_8036E768;
        lo = l;
        hi = h;
    }
};

// Script (value, lo, hi): push a new 0x54-byte ranged timer object (derived from the 0x4c one).
extern "C" void fn_80024B54(char* a, void* b) {
    float v = fn_802AB6B8(a, b);
    float lo = fn_802AB6B8(a, b);
    float hi = fn_802AB6B8(a, b);
    RangedTimer* n = new RangedTimer(v, lo, hi);
    fn_802AB564(a, b, (int)n);
}
