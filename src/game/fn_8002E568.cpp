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

// Script: 1 in levels 13..22 and 48, and in level 23 unless lbl_80404E08 is set.
extern "C" void fn_8002E568(char* a, void* b) {
    int r;
    switch (F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)) {
    case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
    case 48:
        r = 1;
        break;
    case 23:
        r = lbl_80404E08 == 0;
        break;
    default:
        r = 0;
        break;
    }
    fn_802AB564(a, b, r);
}
