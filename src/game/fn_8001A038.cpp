#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
int fn_8013D230(void*);
}

// Script (object): 1 if the object is in state 0xb and fn_8013D230(+0x438) == 1.
extern "C" void fn_8001A038(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    if (F(int, o, 0x32c) == 0xb && fn_8013D230(F(void*, o, 0x438)) == 1) fn_802AB564(a, b, 1);
    else fn_802AB564(a, b, 0);
}
