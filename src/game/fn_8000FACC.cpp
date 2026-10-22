#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_802AB73C(void*, void*, S32*);
int fn_80190D44(const char*, const char*);   // strcmp
void fn_802AB564(void*, void*, int);
}

// Script: 1 if the caller's name (+0x1d8) equals arg0.
extern "C" void fn_8000FACC(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int same = fn_80190D44(name, F(char*, a, 0xc8) + 0x1d8) == 0;
    if (own && name) delete[] name;
    fn_802AB564(a, b, same);
}
