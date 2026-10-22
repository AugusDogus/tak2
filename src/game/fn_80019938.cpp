#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

// Script (object, v): 1 if the object's +0x5bf8 component is in state v.
extern "C" void fn_80019938(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    if (F(int, F(char*, o, 0x5bf8), 0x1b0) == v) fn_802AB564(a, b, 1);
    else fn_802AB564(a, b, 0);
}
