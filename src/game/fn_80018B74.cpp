#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern float lbl_80406F88;              // degrees -> radians
void fn_80111894(void*, int, float);
}

// Script (object, n, deg): fn_80111894(object, n, deg in radians).
extern "C" void fn_80018B74(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int n = fn_802AB650(a, b);
    fn_80111894(o, n, fn_802AB6B8(a, b) * lbl_80406F88);
}
