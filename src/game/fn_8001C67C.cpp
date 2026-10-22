#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern GP(char) lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
int fn_80099938(S32*, int, int);
}

// Script (unused, x, n, m): r = fn_80099938(&x, n, m); returns (r, x).
extern "C" void fn_8001C67C(char* a, void* b) {
    fn_802AB650(a, b);
    int x = fn_802AB650(a, b);
    int n = fn_802AB650(a, b);
    int m = fn_802AB650(a, b);
    fn_802AB564(a, b, fn_80099938(&x, n, m));
    fn_802AB564(a, b, x);
}
