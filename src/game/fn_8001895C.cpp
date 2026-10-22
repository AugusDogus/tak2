#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

// Script (object): object +0x21c / +0x220.
extern "C" void fn_8001895C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_802AB5A4(a, b, F(float, o, 0x21c) / F(float, o, 0x220));
}
