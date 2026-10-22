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

}

// Script: 1 if the current level index is 25..27.
extern "C" void fn_8001E134(char* a, void* b) {
    int n = F(int, F(char*, lbl_80404F64, 0x3a0), 0x4);
    int r = 0;
    if (n > 0x18) r = n <= 0x1b;
    fn_802AB564(a, b, r);
}
