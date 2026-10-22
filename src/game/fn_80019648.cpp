#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5D5C[];
}

// Script (object): 1 if the object is of type lbl_803C5D5C.
extern "C" void fn_80019648(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    if (o) fn_802AB564(a, b, (F(unsigned, o, 0) & lbl_803C5D5C[0].mask) == lbl_803C5D5C[0].value);
    else fn_802AB564(a, b, 0);
}
