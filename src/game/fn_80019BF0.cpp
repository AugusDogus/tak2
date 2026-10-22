#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
int fn_8013D230(void*);
}

// Script (object): 1 if the object is in state 0xb and fn_8013D230(+0x438) == 1.
extern "C" void fn_80019BF0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int r = 0;
    if (F(int, o, 0x32c) == 0xb) r = fn_8013D230(F(void*, o, 0x438)) == 1;
    fn_802AB564(a, b, r);
}
