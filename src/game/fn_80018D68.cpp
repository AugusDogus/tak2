#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void* fn_80086358(void*, int);
}

// Script (object, id): fn_80086358(object +0x5c4c, id) and set +0x5bfc +0x3a4.
extern "C" void fn_80018D68(char* a, void* b) {
    int one = 1;
    char* o = fn_801D5FBC(a, b, 0);
    char* s = o + 0x5bfc;
    int id = fn_802AB650(a, b);
    fn_80086358(o + 0x5c4c, id);
    F(int, s, 0x3a4) = one;
}
