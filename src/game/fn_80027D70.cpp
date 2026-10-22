#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern TypeId lbl_803C5D4C[];
}

// Script (object): 1 if the object is of type lbl_803C5D4C in state 0x1d.
extern "C" void fn_80027D70(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    if (!o) fn_802AB564(a, b, 0);
    else if ((F(unsigned, o, 0) & lbl_803C5D4C[0].mask) == lbl_803C5D4C[0].value && F(int, o, 0x1fc) == 0x1d)
        fn_802AB564(a, b, 1);
    else
        fn_802AB564(a, b, 0);
}
