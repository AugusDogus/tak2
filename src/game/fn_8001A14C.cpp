#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

// Script (object, v): 1 if the object's +0x5bf8 component's second state is v.
extern "C" void fn_8001A14C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    fn_802AB564(a, b, F(int, F(char*, o, 0x5bf8), 0x1b8) == v);
}
