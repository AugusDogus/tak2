#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8021467C(void*, int);           // camera mode object by id

extern TypeId lbl_803C5D2C[];
}

// Script (object): 1 if the object is of type lbl_803C5D2C in state 0xc2.
extern "C" void fn_8002B5C0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    if ((F(unsigned, o, 0) & lbl_803C5D2C[0].mask) == lbl_803C5D2C[0].value && F(int, o, 0x1fc) == 0xc2)
        fn_802AB564(a, b, 1);
    else
        fn_802AB564(a, b, 0);
}
