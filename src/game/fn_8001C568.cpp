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
float fn_8025BC04(void*);
}

// Script: fn_8025BC04(lbl_80405788).
extern "C" void fn_8001C568(char* a, void* b) { fn_802AB5A4(a, b, fn_8025BC04(lbl_80405788)); }
