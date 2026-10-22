#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

extern int lbl_80404E08;
}

// Script (on): lbl_80404E08 = on != 0.
extern "C" void fn_8002E5D0(char* a, void* b) {
    lbl_80404E08 = fn_802AB650(a, b) != 0;
}
