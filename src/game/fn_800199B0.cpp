#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8006CBE0(void*, int);
}

// Script (unused object): fn_8006CBE0(globals, 0).
extern "C" void fn_800199B0(char* a, void* b) {
    fn_801D5FBC(a, b, 0);
    fn_8006CBE0(lbl_80404F64, 0);
}
