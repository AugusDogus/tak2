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

extern F32 lbl_80347198[];
extern char lbl_8036E7A8[];   // vtable
}

// Script (a, b): push a new 0x10-byte pair object (vptr +4).
extern "C" void fn_80024AC8(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    char* n = (char*)fn_801BB8D8(0x10);
    F(float, n, 0x0) = lbl_80347198[0];
    F(void*, n, 0x4) = lbl_8036E7A8;
    F(float, n, 0x8) = x;
    F(float, n, 0xc) = y;
    fn_802AB564(a, b, (int)n);
}
