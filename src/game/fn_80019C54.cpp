#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void* fn_8023B9F8(void*, const char*);
void fn_80286054(const char*, void*, void*, float, float);
}

// Script (object): fire the "Healed" effect at each of the object's nodes bigf!1 .. bigf!6.
extern "C" void fn_80019C54(char* a, void* b) {
    int i;
    char* o = fn_801D5FBC(a, b, 0);
    char name[16] = "bigf!x";
    for (i = 1; i <= 6; i++) {
        name[5] = '0' + i;
        void* n = fn_8023B9F8(o, name);
        if (n) fn_80286054("Healed", o, n, 1.5f, 0.0f);
    }
}
