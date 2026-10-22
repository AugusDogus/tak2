#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);

extern F32 lbl_8034718C[];
extern char lbl_8036E7C8[];   // vtable
}

// Script (x, y, z): push a new 0x20-byte vector object (vptr at +4) holding (x, y, z).
extern "C" void fn_800248E8(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    char* n = (char*)fn_801BB8D8(0x20);
    F(float, n, 0x0) = lbl_8034718C[0];
    F(void*, n, 0x4) = lbl_8036E7C8;
    F(float, n, 0x8) = x;
    F(float, n, 0xc) = y;
    F(float, n, 0x10) = z;
    fn_802AB564(a, b, (int)n);
}
