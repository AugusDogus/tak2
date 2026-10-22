#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
struct TypeId { U32 value, mask; };

extern TypeId lbl_803C5D4C[];
}

// Script (object): 1 if the object is of type lbl_803C5D4C with field 0x1fc == 0x27.
extern "C" void fn_8001C84C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    if ((F(unsigned, o, 0) & lbl_803C5D4C[0].mask) == lbl_803C5D4C[0].value && F(int, o, 0x1fc) == 0x27)
        fn_802AB564(a, b, 1);
    else
        fn_802AB564(a, b, 0);
}
