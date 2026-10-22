#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

void fn_80057F5C(void*);
}

// Script: fn_80057F5C(globals + 0x1bf0).
extern "C" void fn_8002E2E8(void) {
    fn_80057F5C(lbl_80404F64 + 0x1bf0);
}
