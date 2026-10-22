#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);
int fn_80214620(void*, int);             // camera mode switch
char* fn_8021467C(void*, int);           // camera mode object
void fn_80102178(void*, void*);          // set look target
void fn_80102158(void*, Vec3f*);         // set look offset

void fn_80207E18(char*);
}

// Script (object, value): object float +0x3a0, then fn_80207E18.
extern "C" void fn_80029C30(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(float, o, 0x3a0) = fn_802AB6B8(a, b);
    fn_80207E18(o);
}
