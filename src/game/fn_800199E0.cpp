#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_80110C5C(void*, int);
}

// Script (object): fn_80110C5C(object, 1).
extern "C" void fn_800199E0(char* a, void* b) { fn_80110C5C(fn_801D5FBC(a, b, 0), 1); }
