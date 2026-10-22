#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

// Script (object, v): object +0x1e0 = v, with bit 8 added when the actor flag 0x40000 is set.
extern "C" void fn_8001B15C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    if (F(unsigned, F(char*, o, 0x80), 0x104) & 0x40000) v |= 8;
    F(int, o, 0x1e0) = v;
}
