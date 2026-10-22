#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern TypeId lbl_803C5D8C[];
}

// Script (object): 1 if the object is of type lbl_803C5D8C.
extern "C" void fn_800265A0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    if ((F(unsigned, o, 0) & lbl_803C5D8C[0].mask) == lbl_803C5D8C[0].value)
        fn_802AB564(a, b, 1);
    else
        fn_802AB564(a, b, 0);
}
