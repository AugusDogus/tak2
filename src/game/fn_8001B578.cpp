#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8020B34C(void*);
}

// Script (object, v): object +0x520 = (v == 1), then fn_8020B34C(object).
extern "C" void fn_8001B578(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(int, o, 0x520) = fn_802AB650(a, b) == 1;
    fn_8020B34C(o);
}
