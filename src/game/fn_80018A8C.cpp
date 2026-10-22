#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
int fn_8008640C(void*);
}

// Script (object): fn_8008640C(object +0x5c4c).
extern "C" void fn_80018A8C(char* a, void* b) {
    fn_802AB564(a, b, fn_8008640C(fn_801D5FBC(a, b, 0) + 0x5c4c));
}
