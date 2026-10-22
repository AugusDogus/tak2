#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern GP(char) lbl_80404EDC;
char* fn_802AB73C(void*, void*, S32*);
int fn_8005383C(void*, const char*);
}

// Script (level name): 1 if the current level is the named one.
extern "C" void fn_8001B8A8(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int cur = F(int, F(char*, lbl_80404F64, 0x3a0), 0x4);
    if (cur == fn_8005383C(lbl_80404EDC, name)) fn_802AB564(a, b, 1);
    else fn_802AB564(a, b, 0);
    if (own && name) delete[] name;
}
