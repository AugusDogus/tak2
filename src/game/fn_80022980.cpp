#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

extern int lbl_80390B34[][12];
}

// Script (i, row): push table[row][i - 1].
extern "C" void fn_80022980(char* a, void* b) {
    int i = fn_802AB650(a, b);
    int row = fn_802AB650(a, b);
    fn_802AB564(a, b, lbl_80390B34[row][i - 1]);
}
