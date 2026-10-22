#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
struct TypeId { U32 value, mask; };
extern TypeId lbl_803C5CFC[];
void fn_80119478(void*, void*);
}

// Script (a, b): fn_80119478(a, b) when b is of type lbl_803C5CFC.
extern "C" void fn_8001B0E8(char* a, void* b) {
    char* o1 = fn_801D5FBC(a, b, 0);
    char* o2 = fn_801D5FBC(a, b, 0);
    if ((F(unsigned, o2, 0) & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) fn_80119478(o1, o2);
}
