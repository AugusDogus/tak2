#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
extern char* lbl_80404E04;   // meters HUD
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

void fn_800F09C4(void*, int);           // meters dtor
}

// Script: destroy the meters HUD.
extern "C" void fn_8001E1E0(void) {
    if (lbl_80404E04) {
        fn_800F09C4(lbl_80404E04, 3);
        lbl_80404E04 = 0;
    }
}
