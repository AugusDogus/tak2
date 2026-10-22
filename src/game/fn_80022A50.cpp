#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);

void fn_8016BA98(void*);
void fn_80176698(void*);
}

// Script (object): fn_8016BA98 and fn_80176698 on the object's component at +0x444.
extern "C" void fn_80022A50(char* a, void* b) {
    char* c = fn_801D5FBC(a, b, 0) + 0x444;
    fn_8016BA98(c);
    fn_80176698(c);
}
